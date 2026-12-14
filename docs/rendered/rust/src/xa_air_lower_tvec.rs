// [Alien pure view (rust) | 270 fns, 0 structs | 0 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Element kind name string for packed vector kind tag ('f64 'f32 'i64 'i32 'u8).
pub fn xa_air_h2l_tvec_kind_str(ek: Val) -> Val {
    if al_eq(ek, sym("f64")) {
        "f64-vec"
    } else if al_eq(ek, sym("f32")) {
        "f32-vec"
    } else if al_eq(ek, sym("i64")) {
        "i64-vec"
    } else if al_eq(ek, sym("i32")) {
        "i32-vec"
    } else if al_eq(ek, sym("u8")) {
        "u8-vec"
    } else {
        None
    }
}

/// Packed vector runtime subtag for element kind tag ('f64 'f32 'i64 'i32 'u8).
pub fn xa_air_h2l_tvec_subtag(ek: Val) -> Val {
    if al_eq(ek, sym("f64")) {
        56
    } else if al_eq(ek, sym("f32")) {
        88
    } else if al_eq(ek, sym("i64")) {
        136
    } else if al_eq(ek, sym("i32")) {
        184
    } else if al_eq(ek, sym("u8")) {
        248
    } else {
        0
    }
}

/// Packed vector element byte stride for element kind tag ('f64 'f32 'i64 'i32 'u8).
pub fn xa_air_h2l_tvec_scale(ek: Val) -> Val {
    if (al_eq(ek, sym("f64")) || al_eq(ek, sym("i64"))) {
        8
    } else if (al_eq(ek, sym("f32")) || al_eq(ek, sym("i32"))) {
        4
    } else {
        1
    }
}

/// Packed vector raw AIR element type string for element kind tag ('f64 'f32 'i64 'i32 'u8).
pub fn xa_air_h2l_tvec_ety(ek: Val) -> Val {
    if al_eq(ek, sym("f64")) {
        "f64"
    } else if al_eq(ek, sym("f32")) {
        "f32"
    } else if al_eq(ek, sym("i64")) {
        "i64"
    } else if al_eq(ek, sym("i32")) {
        "i32"
    } else {
        "i8"
    }
}

/// True when element kind tag produces a boxed/unboxed f64 result ('f64 or 'f32).
pub fn xa_air_h2l_tvec_float_p(ek: Val) -> Val {
    (al_eq(ek, sym("f64")) || al_eq(ek, sym("f32")))
}

/// Packed vector kind tag for certified affine FBIP setter routine name, else nil.
pub fn xa_air_h2l_packed_set_kind(cname: Val) -> Val {
    if (cname == "rt_fbip_i64_vec_set") {
        sym("i64")
    } else if (cname == "rt_fbip_f64_vec_set") {
        sym("f64")
    } else if (cname == "rt_fbip_i32_vec_set") {
        sym("i32")
    } else if (cname == "rt_fbip_f32_vec_set") {
        sym("f32")
    } else if (cname == "rt_fbip_u8_vec_set") {
        sym("u8")
    } else {
        None
    }
}

/// Packed vector kind name for explicit `rt_b_*_vec_len` routine name, else nil.
pub fn xa_air_h2l_tvec_len_kind(cname: Val) -> Val {
    if (cname == "rt_b_i64_vec_len") {
        "i64-vec"
    } else if (cname == "rt_b_f64_vec_len") {
        "f64-vec"
    } else if (cname == "rt_b_i32_vec_len") {
        "i32-vec"
    } else if (cname == "rt_b_f32_vec_len") {
        "f32-vec"
    } else if (cname == "rt_b_u8_vec_len") {
        "u8-vec"
    } else {
        None
    }
}

/// Typed element read lowered by `xa-air-h2l-emit-tvec-ref`: 'f64/'f32/'i64/'i32/'u8 for an explicit
/// typed vector reader or `at` on a vector of known typed-vector kind, else nil.
pub fn xa_air_h2l_tvec_ref_kind(cname: Val, args: Val, orig_args: Val, dsts: Val, attrs: Val, kmap: Val, valtbl: Val) -> Val {
    if (!(((cname == "rt_b_at") ||
            (cname == "rt_b_f64_vec_ref") ||
            (cname == "rt_b_i64_vec_ref") ||
            (cname == "rt_b_i32_vec_ref") ||
            (cname == "rt_b_f32_vec_ref") ||
            (cname == "rt_b_u8_vec_ref")) &&
        (xa_list_len(args) == 3) &&
        pairp(dsts) &&
        tail(dsts).is_none() &&
        (!((nth(0, head(dsts))).is_none())) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
        (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
        (xa_air_v_op_type(nth(2, args), valtbl) == "val"))) {
        None
    } else if (cname == "rt_b_f64_vec_ref") {
        sym("f64")
    } else if (cname == "rt_b_f32_vec_ref") {
        sym("f32")
    } else if (cname == "rt_b_i64_vec_ref") {
        sym("i64")
    } else if (cname == "rt_b_i32_vec_ref") {
        sym("i32")
    } else if (cname == "rt_b_u8_vec_ref") {
        sym("u8")
    } else {
        let ak1h = xa_air_v_get_attr(attrs, "k1");
        let ak1 = (if ak1h.is_none() { None } else { tail(ak1h) });
        if al_truthy(&(xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "f64-vec"))) {
            sym("f64")
        } else if al_truthy(&(xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "f32-vec"))) {
            sym("f32")
        } else if al_truthy(&(xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "i64-vec"))) {
            sym("i64")
        } else if al_truthy(&(xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "i32-vec"))) {
            sym("i32")
        } else if al_truthy(&(xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "u8-vec"))) {
            sym("u8")
        } else {
            None
        }
    }
}

/// True for 8-byte lanes (f64/i64 and boxed `vec` slots): a tagged fixnum index's raw bits (`i << 3`) are already the
/// lane's byte offset, so the read indexes with scale 1 and needs no untagging `l.sar`.
pub fn xa_air_h2l_tvec_bits_idx_p(ek: Val) -> Val {
    (xa_air_h2l_tvec_scale(ek) == 8)
}

/// Emit the raw element load (constant offset or indexed SIB) for a packed typed vector read; an 8-byte lane takes
/// `ui-op` as the tagged index bits (byte offset, scale 1), narrower lanes the untagged index.
// local
fn xa_air_h2l_tvec_load_raw(ek: Val, x_op: Val, ui_op: Val, const_k: Val, st: Val) -> Val {
    let ety = xa_air_h2l_tvec_ety(ek);
    let sc = xa_air_h2l_tvec_scale(ek);
    if (!const_k.is_none()) {
        xa_air_h2l_emit_fresh(
            ety,
            "l.load",
            vec![vec![sym("imm-type"), ety], x_op, vec![sym("imm-i"), al_wrap((11 + al_wrap((sc * const_k))))]],
            st
        )
    } else {
        xa_air_h2l_emit_fresh(
            ety,
            "l.loadx",
            vec![
                vec![sym("imm-type"), ety],
                x_op,
                ui_op,
                vec![sym("imm-i"), (if (sc == 8) { 1 } else { sc })],
                vec![sym("imm-i"), 11]
            ],
            st
        )
    }
}

/// Lower an element read of a packed typed vector inline: fixnum index, unsigned bounds check
/// against count at +3, raw element load at +11. Float elements ('f64/'f32) join unboxed into
/// `f64-unbox-map`; narrow integers ('i32/'u8) sign/zero-extend directly to fixnums without an
/// overflow branch.
pub fn xa_air_h2l_emit_tvec_ref(ek: Val, rtn: Val, x_op: Val, i_op: Val, known: Val, const_k: Val, known_fix: Val, inb: Val, dst: Val, facts: Val, attrs: Val, st: Val) -> Val {
    if (al_truthy(&(inb)) &&
        al_truthy(&(known)) &&
        (!const_k.is_none()) &&
        ((!(al_eq(ek, sym("i64")))) || al_truthy(&(xa_sb_has_p(dst, xa_air_h2l_st_elideu64(st)))))) {
        let er = xa_air_h2l_tvec_load_raw(ek, x_op, None, const_k, st);
        if al_eq(ek, sym("i64")) {
            xa_word_u64_put_map(dst, head(er), true, tail(er))
        } else if al_eq(ek, sym("f64")) {
            tail(xa_air_h2l_box_f64_to(head(er), dst, facts, attrs, tail(er)))
        } else if al_eq(ek, sym("f32")) {
            let wr = xa_air_h2l_emit_fresh("f64", "l.cvt.f64.f32", vec![vec![sym("var"), head(er)]], tail(er));
            tail(xa_air_h2l_box_f64_to(head(wr), dst, facts, attrs, tail(wr)))
        } else {
            let extop = (if al_eq(ek, sym("u8")) { "l.zext" } else { "l.sext" });
            let xr = xa_air_h2l_emit_fresh(
                "i64",
                extop,
                vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(er)]],
                tail(er)
            );
            let sr = xa_air_h2l_emit_fresh(
                "i64",
                "l.shl",
                vec![vec![sym("var"), head(xr)], vec![sym("imm-i"), 3]],
                tail(xr)
            );
            xa_air_h2l_emit_dst(
                dst,
                "val",
                "l.fix.word",
                vec![vec![sym("var"), head(sr)]],
                vec![vec!["tag0", true]],
                tail(sr)
            )
        }
    } else {
        xa_air_h2l_emit_tvec_ref_chk(ek, rtn, x_op, i_op, known, const_k, known_fix, inb, dst, facts, attrs, st)
    }
}

/// Finish the checked element read once the raw lane value `er` has been loaded.
// local
fn xa_air_h2l_tvec_ref_finish(ek: Val, rtn: Val, x_op: Val, i_op: Val, er: Val, sblk: Val, jblk: Val, src: Val, dst: Val, facts: Val, attrs: Val, st: Val) -> Val {
    if al_truthy(&(xa_air_h2l_tvec_float_p(ek))) {
        let fr = if al_eq(ek, sym("f32")) {
            xa_air_h2l_emit_fresh("f64", "l.cvt.f64.f32", vec![vec![sym("var"), head(er)]], st)
        } else {
            cons(head(er), st)
        };
        let st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(fr)], src), tail(fr));
        let st5 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st4);
        let svr = xa_air_h2l_emit_fresh("val", "call.rt", vec![vec![sym("imm-sym"), rtn], x_op, i_op], st5);
        let uvr = xa_air_h2l_emit_fresh(
            "f64",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_f64_unbox"], vec![sym("var"), head(svr)]],
            tail(svr)
        );
        let st6 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(uvr)], src), tail(uvr));
        let fvr = xa_air_h2l_fresh_val(st6);
        let st7 = xa_air_h2l_open_blk(jblk, vec![vec![head(fvr), "f64", None]], None, tail(fvr));
        tail(xa_air_h2l_box_f64_to(head(fvr), dst, facts, attrs, st7))
    } else if (al_eq(ek, sym("i32")) || al_eq(ek, sym("u8"))) {
        let extop = (if al_eq(ek, sym("u8")) { "l.zext" } else { "l.sext" });
        let xr = xa_air_h2l_emit_fresh(
            "i64",
            extop,
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(er)]],
            st
        );
        let sxr = xa_air_h2l_emit_fresh(
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(xr)], vec![sym("imm-i"), 3]],
            tail(xr)
        );
        let fwr = xa_air_h2l_emit_fresh_attrs(
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(sxr)]],
            vec![vec!["tag0", true]],
            tail(sxr)
        );
        let st5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(fwr)], src), tail(fwr));
        let st6 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st5);
        let svr = xa_air_h2l_emit_fresh("val", "call.rt", vec![vec![sym("imm-sym"), rtn], x_op, i_op], st6);
        let st7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(svr)], src), tail(svr));
        xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, st7)
    } else {
        let sxv = xa_air_h2l_fresh_val(st);
        let ovv = xa_air_h2l_fresh_val(tail(sxv));
        let s1 = xa_air_h2l_emit(
            vec![vec![head(sxv), "i64"], vec![head(ovv), "b1"]],
            "l.mul.ovf",
            vec![vec![sym("var"), head(er)], vec![sym("imm-i"), 8]],
            None,
            tail(ovv)
        );
        let bro = xa_air_h2l_fresh_blk(s1);
        let st4 = {
            let __th_1 = tail(bro);
            let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ovv), sblk, None, head(bro), None, src), __th_1);
            xa_air_h2l_open_blk(head(bro), None, None, __th_2)
        };
        let fwr = xa_air_h2l_emit_fresh_attrs(
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(sxv)]],
            vec![vec!["tag0", true]],
            st4
        );
        let st5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(fwr)], src), tail(fwr));
        let st6 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st5);
        let svr = xa_air_h2l_emit_fresh("val", "call.rt", vec![vec![sym("imm-sym"), rtn], x_op, i_op], st6);
        let st7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(svr)], src), tail(svr));
        xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, st7)
    }
}

/// Emit the checked form of a typed element read (`xa-air-h2l-emit-tvec-ref`), skipping the bounds comparison when
/// `inb` proves the constant index in range; a read whose every failing check raises takes the call-free trap form.
pub fn xa_air_h2l_emit_tvec_ref_chk(ek: Val, rtn: Val, x_op: Val, i_op: Val, known: Val, const_k: Val, known_fix: Val, inb: Val, dst: Val, facts: Val, attrs: Val, st: Val) -> Val {
    if al_truthy(&(xa_air_h2l_tvec_trap_p(ek, rtn, known, attrs, dst, st))) {
        xa_air_h2l_emit_tvec_ref_trap(ek, rtn, x_op, i_op, known, const_k, known_fix, inb, dst, facts, attrs, st)
    } else {
        xa_air_h2l_emit_tvec_ref_join(ek, rtn, x_op, i_op, known, const_k, known_fix, inb, dst, facts, attrs, st)
    }
}

/// True when every failing check of a typed element read raises (an explicit `rt_b_*_vec_ref`, or `at` on a proven
/// receiver) and no lane needs a returning call: an i64 lane outside the fixnum range boxes through `rtn` unless
/// `fxuse` proves an `h.fx.*` consumer or `elide-u64` elides the box for a `u64` consumer.
// local
fn xa_air_h2l_tvec_trap_p(ek: Val, rtn: Val, known: Val, attrs: Val, dst: Val, st: Val) -> Val {
    if al_truthy(&(if (!(al_eq(ek, sym("i64")))) {
            true
        } else {
            if (!((xa_air_v_get_attr(attrs, "fxuse")).is_none())) {
                true
            } else {
                xa_sb_has_p(dst, xa_air_h2l_st_elideu64(st))
            }
        })) {
        (if al_truthy(&(known)) { known } else { (!(rtn == "rt_b_at")) })
    } else {
        None
    }
}

/// Typed element read whose slow path only raises: a bad index reaches the shared `bounds` trap (the readers' own
/// error), a negative one is rebased in a cold block, and a wrong receiver re-runs `rtn` in a never-returning block.
/// An `inb` of `'var` (a variable index the vector shape facts proved within `[0, count)`) drops only the bounds
/// comparison: the receiver and fixnum index checks stay.
pub fn xa_air_h2l_emit_tvec_ref_trap(ek: Val, rtn: Val, x_op: Val, i_op: Val, known: Val, const_k: Val, known_fix: Val, inb: Val, dst: Val, facts: Val, attrs: Val, st: Val) -> Val {
    let src = xa_air_h2l_st_src(st);
    let brg = xa_air_h2l_fresh_blk(st);
    let gblk = head(brg);
    let bce = al_or(
        (if al_truthy(&(inb)) { (!const_k.is_none()) } else { None }),
        || (if al_eq(inb, sym("var")) { known_fix } else { None })
    );
    let brt = if al_truthy(&(bce)) {
        cons(None, tail(brg))
    } else {
        xa_air_h2l_ensure_type_trap_blk("bounds", src, tail(brg))
    };
    let tblk = head(brt);
    let st1 = if al_truthy(&(known)) {
        tail(brt)
    } else {
        xa_air_h2l_emit_subtag_guard(x_op, xa_air_h2l_tvec_subtag(ek), gblk, src, tail(brt))
    };
    let st2 = if ((!const_k.is_none()) || al_truthy(&(known_fix))) {
        st1
    } else {
        xa_air_h2l_emit_fix_guard(i_op, tblk, src, st1)
    };
    let cr = (if (const_k.is_none() && al_eq(inb, sym("var"))) { xa_air_h2l_tvec_vidx_inb(ek, i_op, src, st2) } else { (if const_k.is_none() { xa_air_h2l_tvec_vidx_chk(ek, x_op, i_op, tblk, src, st2) } else { (if (!al_truthy(&(inb))) { xa_air_h2l_tvec_cidx_chk(const_k, x_op, tblk, src, st2) } else { (if al_truthy(&(known)) { None } else { {
        let brl = xa_air_h2l_fresh_blk(st2);
        cons(
            head(brl),
            cons(None, xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(brl), None, src), tail(brl)))
        )
    } }) }) }) });
    let st3 = if cr.is_none() {
        st2
    } else {
        {
            let s0 = if al_truthy(&(bce)) {
                tail(tail(cr))
            } else {
                xa_air_h2l_finish_local_trap_blk("bounds", tblk, src, tail(tail(cr)))
            };
            let s1 = if al_truthy(&(known)) {
                s0
            } else {
                xa_air_h2l_tvec_emit_trap_blk(gblk, rtn, x_op, i_op, src, s0)
            };
            xa_air_h2l_open_blk(
                head(cr),
                (if (nth(1, cr)).is_none() { None } else { vec![vec![nth(1, cr), "i64", None]] }),
                None,
                s1
            )
        }
    };
    let ui_op = if ((!cr.is_none()) && (!((nth(1, cr)).is_none()))) {
        vec![sym("var"), nth(1, cr)]
    } else {
        None
    };
    let er = xa_air_h2l_tvec_load_raw(ek, x_op, ui_op, const_k, st3);
    xa_air_h2l_tvec_ref_finish_tr(ek, er, dst, facts, attrs, tail(er))
}

/// Bounds check of a variable fixnum index: below the count, or negative and rebased by `+ n` in a cold block, it
/// enters the load block, else the `bounds` trap `tblk`. An 8-byte lane compares the tagged bits against `n << 3` and
/// passes them on as the byte offset. Leaves no block open; returns `(load-blk index-param . st)`.
// local
fn xa_air_h2l_tvec_vidx_chk(ek: Val, x_op: Val, i_op: Val, tblk: Val, src: Val, st: Val) -> Val {
    let bits_p = xa_air_h2l_tvec_bits_idx_p(ek);
    let wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![i_op], st);
    let sr = if al_truthy(&(bits_p)) {
        wir
    } else {
        xa_air_h2l_emit_fresh(
            "i64",
            "l.sar",
            vec![vec![sym("var"), head(wir)], vec![sym("imm-i"), 3]],
            tail(wir)
        )
    };
    let lr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], x_op, vec![sym("imm-i"), 3]],
        tail(sr)
    );
    let l8r = if al_truthy(&(bits_p)) {
        xa_air_h2l_emit_fresh(
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(lr)], vec![sym("imm-i"), 3]],
            tail(lr)
        )
    } else {
        lr
    };
    let cr = xa_air_h2l_emit_fresh(
        "b1",
        "l.ult",
        vec![vec![sym("var"), head(sr)], vec![sym("var"), head(l8r)]],
        tail(l8r)
    );
    let brl = xa_air_h2l_fresh_blk(tail(cr));
    let brn = xa_air_h2l_fresh_blk(tail(brl));
    let st1 = {
        let __th_1 = tail(brn);
        let __th_2 = xa_air_h2l_close_blk(
            xa_air_h2l_br_term(head(cr), head(brl), vec![head(sr)], head(brn), None, src),
            __th_1
        );
        xa_air_h2l_open_blk(head(brn), None, vec!["cold"], __th_2)
    };
    let ur = if al_truthy(&(bits_p)) {
        xa_air_h2l_emit_fresh("i64", "l.sar", vec![vec![sym("var"), head(wir)], vec![sym("imm-i"), 3]], st1)
    } else {
        cons(head(sr), st1)
    };
    let ar = xa_air_h2l_emit_fresh(
        "i64",
        "l.add",
        vec![vec![sym("var"), head(ur)], vec![sym("var"), head(lr)]],
        tail(ur)
    );
    let c2r = xa_air_h2l_emit_fresh(
        "b1",
        "l.ult",
        vec![vec![sym("var"), head(ar)], vec![sym("var"), head(lr)]],
        tail(ar)
    );
    let pxr = if al_truthy(&(bits_p)) {
        xa_air_h2l_emit_fresh(
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(ar)], vec![sym("imm-i"), 3]],
            tail(c2r)
        )
    } else {
        cons(head(ar), tail(c2r))
    };
    let st2 = xa_air_h2l_close_blk(
        xa_air_h2l_br_term(head(c2r), head(brl), vec![head(pxr)], tblk, None, src),
        tail(pxr)
    );
    let pr = xa_air_h2l_fresh_val(st2);
    cons(head(brl), cons(head(pr), tail(pr)))
}

/// Variable fixnum index proven within `[0, count)`: enter the load block with no comparison, passing the tagged bits
/// for an 8-byte lane (already the byte offset) or the untagged index otherwise. Leaves no block open; returns
/// `(load-blk index-param . st)` like `xa-air-h2l-tvec-vidx-chk`.
// local
fn xa_air_h2l_tvec_vidx_inb(ek: Val, i_op: Val, src: Val, st: Val) -> Val {
    let wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![i_op], st);
    let sr = if al_truthy(&(xa_air_h2l_tvec_bits_idx_p(ek))) {
        wir
    } else {
        xa_air_h2l_emit_fresh(
            "i64",
            "l.sar",
            vec![vec![sym("var"), head(wir)], vec![sym("imm-i"), 3]],
            tail(wir)
        )
    };
    let brl = xa_air_h2l_fresh_blk(tail(sr));
    let st1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(brl), vec![head(sr)], src), tail(brl));
    let pr = xa_air_h2l_fresh_val(st1);
    cons(head(brl), cons(head(pr), tail(pr)))
}

/// Bounds check of a constant non-negative index (past the count it branches to `tblk`). Leaves no block open;
/// returns `(load-blk nil . st)`.
// local
fn xa_air_h2l_tvec_cidx_chk(const_k: Val, x_op: Val, tblk: Val, src: Val, st: Val) -> Val {
    let lr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], x_op, vec![sym("imm-i"), 3]],
        st
    );
    let cr = xa_air_h2l_emit_fresh(
        "b1",
        "l.ult",
        vec![vec![sym("imm-i"), const_k], vec![sym("var"), head(lr)]],
        tail(lr)
    );
    let brl = xa_air_h2l_fresh_blk(tail(cr));
    cons(
        head(brl),
        cons(
            None,
            xa_air_h2l_close_blk(xa_air_h2l_br_term(head(cr), head(brl), None, tblk, None, src), tail(brl))
        )
    )
}

/// Cold block `tblk` of a failed receiver guard: `rtn` on the original operands raises the exact type error.
// local
fn xa_air_h2l_tvec_emit_trap_blk(tblk: Val, rtn: Val, x_op: Val, i_op: Val, src: Val, st: Val) -> Val {
    xa_air_h2l_close_trap_call(rtn, x_op, i_op, src, xa_air_h2l_open_blk(tblk, None, vec!["cold"], st))
}

/// Close the open cold block with `rtn x i`, a runtime reader call on operands it rejects (it raises and never
/// returns), then `unreachable`. Shared by the typed-vector and string reads.
pub fn xa_air_h2l_close_trap_call(rtn: Val, x_op: Val, i_op: Val, src: Val, st: Val) -> Val {
    let cr = xa_air_h2l_emit_fresh("val", "call.rt", vec![vec![sym("imm-sym"), rtn], x_op, i_op], st);
    xa_air_h2l_close_blk(xa_air_mk_term("unreachable", None, src, None), tail(cr))
}

/// Finish a trap-form read in its load block: floats join the unboxed-f64 map, i32/u8 lanes become `tag0`
/// fixnums directly in `dst`, and fixnum-consumed i64 lanes check 61-bit range with `l.mul.ovf` and trap `int`.
// local
fn xa_air_h2l_tvec_ref_finish_tr(ek: Val, er: Val, dst: Val, facts: Val, attrs: Val, st: Val) -> Val {
    if al_eq(ek, sym("f64")) {
        tail(xa_air_h2l_box_f64_to(head(er), dst, facts, attrs, st))
    } else if al_eq(ek, sym("f32")) {
        let wr = xa_air_h2l_emit_fresh("f64", "l.cvt.f64.f32", vec![vec![sym("var"), head(er)]], st);
        tail(xa_air_h2l_box_f64_to(head(wr), dst, facts, attrs, tail(wr)))
    } else if (al_eq(ek, sym("i64")) && al_truthy(&(xa_sb_has_p(dst, xa_air_h2l_st_elideu64(st))))) {
        xa_word_u64_put_map(dst, head(er), true, st)
    } else if al_eq(ek, sym("i64")) {
        let src = xa_air_h2l_st_src(st);
        let brt = xa_air_h2l_ensure_type_trap_blk("int", src, st);
        let itblk = head(brt);
        let sxv = xa_air_h2l_fresh_val(tail(brt));
        let ovv = xa_air_h2l_fresh_val(tail(sxv));
        let s1 = xa_air_h2l_emit(
            vec![vec![head(sxv), "i64"], vec![head(ovv), "b1"]],
            "l.mul.ovf",
            vec![vec![sym("var"), head(er)], vec![sym("imm-i"), 8]],
            None,
            tail(ovv)
        );
        let bro = xa_air_h2l_fresh_blk(s1);
        let s2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ovv), itblk, None, head(bro), None, src), tail(bro));
        let s3 = xa_air_h2l_finish_local_trap_blk("int", itblk, src, s2);
        let s4 = xa_air_h2l_open_blk(head(bro), None, None, s3);
        let s5 = xa_air_h2l_emit_dst(
            dst,
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(sxv)]],
            vec![vec!["tag0", true]],
            s4
        );
        xa_air_h2l_st_set_kinds(s5, xa_sb_put(dst, "fix", xa_air_h2l_st_kmap(s5)), xa_air_h2l_st_dkmap(s5))
    } else {
        let xr = xa_air_h2l_emit_fresh(
            "i64",
            (if al_eq(ek, sym("u8")) { "l.zext" } else { "l.sext" }),
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(er)]],
            st
        );
        let sr = xa_air_h2l_emit_fresh(
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(xr)], vec![sym("imm-i"), 3]],
            tail(xr)
        );
        xa_air_h2l_emit_dst(
            dst,
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(sr)]],
            vec![vec!["tag0", true]],
            tail(sr)
        )
    }
}

/// Checked typed element read whose slow path may return (an i64 lane, or `at` on an unproven receiver): every
/// failing check calls `rtn` in one cold block that rejoins the fast path's result.
pub fn xa_air_h2l_emit_tvec_ref_join(ek: Val, rtn: Val, x_op: Val, i_op: Val, known: Val, const_k: Val, known_fix: Val, inb: Val, dst: Val, facts: Val, attrs: Val, st: Val) -> Val {
    let src = xa_air_h2l_st_src(st);
    let brs = xa_air_h2l_fresh_blk(st);
    let sblk = head(brs);
    let brj = xa_air_h2l_fresh_blk(tail(brs));
    let jblk = head(brj);
    let st1 = if al_truthy(&(known)) {
        tail(brj)
    } else {
        xa_air_h2l_emit_subtag_guard(x_op, xa_air_h2l_tvec_subtag(ek), sblk, src, tail(brj))
    };
    let st2 = if ((!const_k.is_none()) || al_truthy(&(known_fix))) {
        st1
    } else {
        xa_air_h2l_emit_fix_guard(i_op, sblk, src, st1)
    };
    let bits_p = (if const_k.is_none() { xa_air_h2l_tvec_bits_idx_p(ek) } else { None });
    let uir = if (!const_k.is_none()) {
        cons(vec![sym("imm-i"), const_k], st2)
    } else {
        {
            let wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![i_op], st2);
            let sr = if al_truthy(&(bits_p)) {
                wir
            } else {
                xa_air_h2l_emit_fresh(
                    "i64",
                    "l.sar",
                    vec![vec![sym("var"), head(wir)], vec![sym("imm-i"), 3]],
                    tail(wir)
                )
            };
            cons(vec![sym("var"), head(sr)], tail(sr))
        }
    };
    let ui_op = head(uir);
    let bce = al_or((if al_truthy(&(inb)) { (!const_k.is_none()) } else { None }), || al_eq(inb, sym("var")));
    let st3 = if al_truthy(&(bce)) {
        tail(uir)
    } else {
        {
            let lr0 = xa_air_h2l_emit_fresh(
                "i64",
                "l.load",
                vec![vec![sym("imm-type"), "i64"], x_op, vec![sym("imm-i"), 3]],
                tail(uir)
            );
            let lr = if al_truthy(&(bits_p)) {
                xa_air_h2l_emit_fresh(
                    "i64",
                    "l.shl",
                    vec![vec![sym("var"), head(lr0)], vec![sym("imm-i"), 3]],
                    tail(lr0)
                )
            } else {
                lr0
            };
            let bndr = xa_air_h2l_emit_fresh("b1", "l.ult", vec![ui_op, vec![sym("var"), head(lr)]], tail(lr));
            let brf = xa_air_h2l_fresh_blk(tail(bndr));
            let __th_1 = tail(brf);
            let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(bndr), head(brf), None, sblk, None, src), __th_1);
            xa_air_h2l_open_blk(head(brf), None, None, __th_2)
        }
    };
    let er = xa_air_h2l_tvec_load_raw(ek, x_op, ui_op, const_k, st3);
    xa_air_h2l_tvec_ref_finish(ek, rtn, x_op, i_op, er, sblk, jblk, src, dst, facts, attrs, tail(er))
}

/// Unbox/validate lane value `x` for packed setter of kind `ek` and emit `l.storex`. For 8-byte lanes (`f64`/`i64`),
/// `i-var` holds the tagged fixnum bits (byte offset, scale 1) matching `xa-air-h2l-tvec-load-raw`.
// local
fn xa_air_h2l_emit_packed_set_store(ek: Val, v: Val, i_var: Val, x: Val, known_x: Val, fail: Val, src: Val, st: Val) -> Val {
    let ty = xa_air_h2l_tvec_ety(ek);
    let sc0 = xa_air_h2l_tvec_scale(ek);
    let sc = (if (sc0 == 8) { 1 } else { sc0 });
    if al_truthy(&(xa_air_h2l_tvec_float_p(ek))) {
        let fr = xa_air_h2l_unbox_f64_chk(x, known_x, fail, src, st);
        let lane = if al_eq(ek, sym("f32")) {
            xa_air_h2l_emit_fresh("f32", "l.cvt.f32.f64", vec![vec![sym("var"), head(fr)]], tail(fr))
        } else {
            fr
        };
        xa_air_h2l_emit_facts(
            None,
            "l.storex",
            vec![
                vec![sym("imm-type"), ty],
                v,
                vec![sym("var"), i_var],
                vec![sym("imm-i"), sc],
                vec![sym("imm-i"), 11],
                vec![sym("var"), head(lane)]
            ],
            None,
            None,
            tail(lane)
        )
    } else if (al_eq(ek, sym("i64")) &&
        al_eq(xa_air_v_op_tag(x), sym("var")) &&
        al_truthy(&(xa_sb_has_p(xa_air_v_op_arg1(x), xa_air_h2l_st_elideu64(st)))) &&
        (!((xa_word_u64_lookup_signed(x, st)).is_none()))) {
        xa_air_h2l_emit_facts(
            None,
            "l.storex",
            vec![
                vec![sym("imm-type"), ty],
                v,
                vec![sym("var"), i_var],
                vec![sym("imm-i"), sc],
                vec![sym("imm-i"), 11],
                vec![sym("var"), xa_word_u64_lookup_signed(x, st)]
            ],
            None,
            None,
            st
        )
    } else {
        let s6 = (if al_truthy(&(known_x)) { st } else { xa_air_h2l_emit_fix_guard(x, fail, src, st) });
        let xw = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![x], s6);
        let raw = xa_air_h2l_emit_fresh(
            "i64",
            "l.sar",
            vec![vec![sym("var"), head(xw)], vec![sym("imm-i"), 3]],
            tail(xw)
        );
        let lane = (if al_eq(ek, sym("u8")) { {
            let ok = xa_air_h2l_guard(
                "l.ule",
                vec![vec![sym("var"), head(raw)], vec![sym("imm-i"), 255]],
                fail,
                src,
                tail(raw)
            );
            xa_air_h2l_emit_fresh(
                "i8",
                "l.trunc",
                vec![vec![sym("imm-type"), "i8"], vec![sym("var"), head(raw)]],
                ok
            )
        } } else { (if al_eq(ek, sym("i32")) { {
            let __th_1 = xa_air_h2l_guard(
                "l.ge",
                vec![vec![sym("var"), head(raw)], vec![sym("imm-i"), -2147483648]],
                fail,
                src,
                tail(raw)
            );
            let __th_2 = xa_air_h2l_guard(
                "l.le",
                vec![vec![sym("var"), head(raw)], vec![sym("imm-i"), 2147483647]],
                fail,
                src,
                __th_1
            );
            xa_air_h2l_emit_fresh(
                "i32",
                "l.trunc",
                vec![vec![sym("imm-type"), "i32"], vec![sym("var"), head(raw)]],
                __th_2
            )
        } } else { raw }) });
        xa_air_h2l_emit_facts(
            None,
            "l.storex",
            vec![
                vec![sym("imm-type"), ty],
                v,
                vec![sym("var"), i_var],
                vec![sym("imm-i"), sc],
                vec![sym("imm-i"), 11],
                vec![sym("var"), head(lane)]
            ],
            None,
            None,
            tail(lane)
        )
    }
}

/// Inline certified affine packed vector setters (`rt_fbip_{i64,f64,i32,f32,u8}_vec_set`).
/// Checks sandbox != 2, subtag (skipped if `known-v`), in-place ownership via `rt_w1d_vec_writable` (the nursery or
/// current arena, or old space outside arenas: the exact test the FBIP routines apply, so large vectors stay inline;
/// expanded inline on x86-64, zero privileged TC slot reads in user AIR!), non-negative in-bounds fixnum index, and raw
/// lane value (consuming `f64-unbox-map` directly for f64/f32 so box allocation is elided). For 8-byte lanes (`i64`/`f64`),
/// checks the tagged fixnum bits directly against `len << 3` and stores with scale 1, sharing the exact bounds expression
/// and byte offset with `i64-vec-ref`/`f64-vec-ref`. Cold slow path re-boxes elided f64 if needed and delegates to the
/// full FBIP routine for frozen/sandboxed/negative-index/fixnum-to-f64/error cases.
pub fn xa_air_h2l_emit_packed_set(ek: Val, args: Val, known_v: Val, known_i: Val, known_x: Val, dst: Val, st: Val) -> Val {
    let v = nth(1, args);
    let idx = nth(2, args);
    let x = nth(3, args);
    let uv_x = if al_truthy(&(xa_air_h2l_tvec_float_p(ek))) {
        xa_air_h2l_lookup_unboxed_f64(x, st)
    } else {
        None
    };
    let u64_x = if (al_eq(ek, sym("i64")) &&
            al_eq(xa_air_v_op_tag(x), sym("var")) &&
            al_truthy(&(xa_sb_has_p(xa_air_v_op_arg1(x), xa_air_h2l_st_elideu64(st))))) {
        xa_word_u64_lookup_signed(x, st)
    } else {
        None
    };
    let bits_p = xa_air_h2l_tvec_bits_idx_p(ek);
    let src = xa_air_h2l_st_src(st);
    let slow = xa_air_h2l_fresh_blk(st);
    let fail = head(slow);
    let join = xa_air_h2l_fresh_blk(tail(slow));
    let sb = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        vec![vec![sym("imm-type"), "i64"], vec![sym("imm-sym"), "sandbox"]],
        tail(join)
    );
    let s0 = xa_air_h2l_guard(
        "l.ne",
        vec![vec![sym("var"), head(sb)], vec![sym("imm-i"), 2]],
        fail,
        src,
        tail(sb)
    );
    let s1 = if al_truthy(&(known_v)) {
        s0
    } else {
        xa_air_h2l_emit_subtag_guard(v, xa_air_h2l_tvec_subtag(ek), fail, src, s0)
    };
    let vw = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![v], s1);
    let obj = xa_air_h2l_emit_fresh(
        "i64",
        "l.sub",
        vec![vec![sym("var"), head(vw)], vec![sym("imm-i"), 5]],
        tail(vw)
    );
    let owner = xa_air_h2l_emit_fresh(
        "i64",
        "call.rt",
        vec![vec![sym("imm-sym"), "rt_w1d_vec_writable"], vec![sym("var"), head(obj)]],
        tail(obj)
    );
    let s3 = xa_air_h2l_guard(
        "l.ne",
        vec![vec![sym("var"), head(owner)], vec![sym("imm-i"), 0]],
        fail,
        src,
        tail(owner)
    );
    let s4 = (if al_truthy(&(known_i)) { s3 } else { xa_air_h2l_emit_fix_guard(idx, fail, src, s3) });
    let iw = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![idx], s4);
    let i = if al_truthy(&(bits_p)) {
        iw
    } else {
        xa_air_h2l_emit_fresh(
            "i64",
            "l.sar",
            vec![vec![sym("var"), head(iw)], vec![sym("imm-i"), 3]],
            tail(iw)
        )
    };
    let lenr0 = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], v, vec![sym("imm-i"), 3]],
        tail(i)
    );
    let lenr = if al_truthy(&(bits_p)) {
        xa_air_h2l_emit_fresh(
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(lenr0)], vec![sym("imm-i"), 3]],
            tail(lenr0)
        )
    } else {
        lenr0
    };
    let s5 = xa_air_h2l_guard(
        "l.ult",
        vec![vec![sym("var"), head(i)], vec![sym("var"), head(lenr)]],
        fail,
        src,
        tail(lenr)
    );
    let s7 = xa_air_h2l_emit_packed_set_store(ek, v, head(i), x, (if al_truthy(&(known_x)) { known_x } else { (!uv_x.is_none()) }), fail, src, s5);
    let s8 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), vec![xa_air_v_op_arg1(v)], src), s7);
    let s9 = xa_air_h2l_open_blk(fail, None, vec!["cold"], s8);
    let ret = (if (!uv_x.is_none()) { {
        let bx = xa_air_h2l_box_f64_to(uv_x, None, None, None, s9);
        xa_air_h2l_emit_fresh(
            "val",
            "call.rt",
            vec![nth(0, args), v, idx, vec![sym("var"), head(bx)]],
            tail(bx)
        )
    } } else { (if (!u64_x.is_none()) { {
        let bx = xa_air_h2l_emit_fresh(
            "val",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_w1d_i64_to_val"], vec![sym("var"), u64_x]],
            s9
        );
        xa_air_h2l_emit_fresh(
            "val",
            "call.rt",
            vec![nth(0, args), v, idx, vec![sym("var"), head(bx)]],
            tail(bx)
        )
    } } else { xa_air_h2l_emit_fresh("val", "call.rt", args, s9) }) });
    let s10 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), vec![head(ret)], src), tail(ret));
    xa_air_h2l_open_blk(head(join), vec![vec![dst, "val", None]], None, s10)
}

/// Reserved data-kinds key of the certificate table (a leading space keeps it apart from every legal data name).
pub fn xa_air_wproof_tbl_key() -> Val {
    " wproof"
}

/// Certificate table (function name -> entry) that `data-kinds` carries, or nil when the module has none.
pub fn xa_air_wproof_tbl(dk: Val) -> Val {
    if dk.is_none() {
        None
    } else {
        xa_sb_get_val(xa_air_wproof_tbl_key(), dk)
    }
}

/// Name of the guard-free twin of function `nm`.
pub fn xa_air_wproof_twin_name(nm: Val) -> Val {
    concat("__air_u_", nm)
}

/// True for a worker symbol only a certified direct call may name: a twin (`__air_u_`) or an unchecked f64 worker.
pub fn xa_air_wproof_worker_sym_p(s: Val) -> Val {
    if stringp(s) {
        al_or(string_eq_at(s, 0, "__air_u_"), || string_eq_at(s, 0, "__air_lamu_"))
    } else {
        None
    }
}

/// Checked same-rep partner of worker symbol `s` (a twin's `<name>`, the raw-only `__air_lam_<name>_f64` of an
/// unchecked f64 worker), else nil.
pub fn xa_air_wproof_partner(s: Val) -> Val {
    if (!stringp(s)) {
        None
    } else if al_truthy(&(string_eq_at(s, 0, "__air_u_"))) {
        (&s[8..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else if al_truthy(&(string_eq_at(s, 0, "__air_lamu_"))) {
        concat("__air_lam_", (&s[11..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        None
    }
}

/// True when `n` is a canonical constant `K` the schema and the Pillar C arithmetic bound both accept.
pub fn xa_air_wproof_k_ok_p(n: Val) -> Val {
    xa_air_lin_ok_p(n)
}

/// True when `c` is a peer coefficient `1 <= C <= 2^16`.
pub fn xa_air_wproof_c_ok_p(c: Val) -> Val {
    (if al_truthy(&(xa_air_lin_ok_p(c))) { ((c >= 1) && (c <= 65536)) } else { None })
}

/// Insert `(k . c)` into the index-sorted term list `ts` (merging an equal index, dropping a zero sum); `acc` holds
/// the passed smaller terms in reverse.
pub fn xa_air_wproof_ins_term(k: Val, c: Val, ts: Val, acc: Val) -> Val {
    if ts.is_none() {
        xa_rev_prepend(acc, vec![cons(k, c)])
    } else if (head(head(ts)) == k) {
        let nc = (c + tail(head(ts)));
        if (nc == 0) {
            xa_rev_prepend(acc, tail(ts))
        } else {
            xa_rev_prepend(acc, cons(cons(k, nc), tail(ts)))
        }
    } else if (k < head(head(ts))) {
        xa_rev_prepend(acc, cons(cons(k, c), ts))
    } else {
        xa_air_wproof_ins_term(k, c, tail(ts), cons(head(ts), acc))
    }
}

/// Terms `ts` renamed through `ren` (root -> index; nil keeps indices) and sorted, or 'bad for an unmapped root or a
/// coefficient outside the Pillar C bound.
pub fn xa_air_wproof_canon_loop(ts: Val, ren: Val, acc: Val) -> Val {
    if ts.is_none() {
        acc
    } else {
        let k0 = head(head(ts));
        let k = (if ren.is_none() { k0 } else { xa_sb_get_val(k0, ren) });
        let c = tail(head(ts));
        if ((!numberp(k)) || (!al_truthy(&(xa_air_lin_ok_p(c))))) {
            sym("bad")
        } else {
            xa_air_wproof_canon_loop(tail(ts), ren, xa_air_wproof_ins_term(k, c, acc, None))
        }
    }
}

/// Pillar C canonical form of normal form `e` (`(c0 . ((root . c) ...))`) after renaming roots through the peer map
/// `ren` and sorting the terms by index: nil when a root has no peer or a constant or coefficient leaves the
/// xa-air-lin-ok-p bound. Two facts are equal exactly when their canonical forms are `equal`.
pub fn xa_air_wproof_lin_canon(e: Val, ren: Val) -> Val {
    if (e.is_none() || (!al_truthy(&(xa_air_lin_ok_p(head(e)))))) {
        None
    } else {
        let ts = xa_air_wproof_canon_loop(tail(e), ren, None);
        if al_eq(ts, sym("bad")) {
            None
        } else {
            cons(head(e), ts)
        }
    }
}

/// Coefficient of `root` in the Pillar C term list `ts`, 0 when absent.
pub fn xa_air_wproof_coef(root: Val, ts: Val) -> Val {
    if ts.is_none() {
        0
    } else if (head(head(ts)) == root) {
        tail(head(ts))
    } else {
        xa_air_wproof_coef(root, tail(ts))
    }
}

/// Peer terms of `len(r) = sign*(rest)` for the solved position `i`: each other root of `ts` mapped to its argument
/// position through `pos` with coefficient `sign*c` (which must be a valid peer coefficient), sorted; 'bad otherwise.
pub fn xa_air_wproof_solve_terms(ts: Val, r: Val, sign: Val, pos: Val, i: Val, acc: Val) -> Val {
    if ts.is_none() {
        acc
    } else if (head(head(ts)) == r) {
        xa_air_wproof_solve_terms(tail(ts), r, sign, pos, i, acc)
    } else {
        let j = xa_sb_get_val(head(head(ts)), pos);
        let c = (sign * tail(head(ts)));
        if ((!numberp(j)) || (j == i) || (!al_truthy(&(xa_air_wproof_c_ok_p(c))))) {
            sym("bad")
        } else {
            xa_air_wproof_solve_terms(tail(ts), r, sign, pos, i, xa_air_wproof_ins_term(j, c, acc, None))
        }
    }
}

/// Fact `(i . (K . terms))` the exact relation `d = 0` (a normal form over length roots) gives the parameter at
/// position `i` whose argument root is `r`, peers mapped through `pos` (root -> first position): solvable only when
/// `r` has coefficient +-1, every peer coefficient is in `1 .. 2^16`, at most 4 peers, and `K >= 0` without peers.
pub fn xa_air_wproof_solve_at(d: Val, r: Val, i: Val, pos: Val) -> Val {
    let a = xa_air_wproof_coef(r, tail(d));
    if (!((a == 1) || (a == -1))) {
        None
    } else {
        let sign = (if (a == 1) { -1 } else { 1 });
        let k = (sign * head(d));
        let cn = xa_air_wproof_solve_terms(tail(d), r, sign, pos, i, None);
        if al_eq(cn, sym("bad")) {
            None
        } else if (!al_truthy(&(xa_air_wproof_k_ok_p(k)))) {
            None
        } else if (cn.is_none() && (k < 0)) {
            None
        } else if (xa_list_len(cn) > 4) {
            None
        } else {
            cons(i, cons(k, cn))
        }
    }
}

/// Member test of a canonical `(I . canon)` fact in `fs`.
pub fn xa_air_wproof_fact_mem_p(f: Val, fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if (head(fs) == f) {
        true
    } else {
        xa_air_wproof_fact_mem_p(f, tail(fs))
    }
}

/// Facts of `a` that `b` also holds, in `a`'s order.
pub fn xa_air_wproof_facts_and(a: Val, b: Val, acc: Val) -> Val {
    if a.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_air_wproof_fact_mem_p(head(a), b))) {
        xa_air_wproof_facts_and(tail(a), b, cons(head(a), acc))
    } else {
        xa_air_wproof_facts_and(tail(a), b, acc)
    }
}

/// True when every fact of `need` is in `have`.
pub fn xa_air_wproof_facts_sub_p(need: Val, have: Val) -> Val {
    if need.is_none() {
        true
    } else if al_truthy(&(xa_air_wproof_fact_mem_p(head(need), have))) {
        xa_air_wproof_facts_sub_p(tail(need), have)
    } else {
        None
    }
}

/// `fs` with each fact of `xs` it lacks appended (at most 16 facts are kept).
pub fn xa_air_wproof_facts_union(fs: Val, xs: Val) -> Val {
    if (xs.is_none() || (xa_list_len(fs) >= 16)) {
        fs
    } else if al_truthy(&(xa_air_wproof_fact_mem_p(head(xs), fs))) {
        xa_air_wproof_facts_union(fs, tail(xs))
    } else {
        xa_air_wproof_facts_union(xa_append_fast(fs, vec![head(xs)]), tail(xs))
    }
}

/// Map from each argument root of `roots` (a list, position order) to its first position.
pub fn xa_air_wproof_pos_map(roots: Val, i: Val, acc: Val) -> Val {
    if roots.is_none() {
        acc
    } else if (stringp(head(roots)) && (!(al_truthy(&(xa_sb_has_p(head(roots), acc)))))) {
        xa_air_wproof_pos_map(tail(roots), al_wrap((i + 1)), xa_sb_put(head(roots), i, acc))
    } else {
        xa_air_wproof_pos_map(tail(roots), al_wrap((i + 1)), acc)
    }
}

/// Facts the relation `d = 0` gives every argument position `i..` of `rs` (remaining roots), consed onto `acc`.
pub fn xa_air_wproof_solve_rel(d: Val, rs: Val, i: Val, pos: Val, acc: Val) -> Val {
    if rs.is_none() {
        acc
    } else {
        let f = (if stringp(head(rs)) { xa_air_wproof_solve_at(d, head(rs), i, pos) } else { None });
        xa_air_wproof_solve_rel(d, tail(rs), al_wrap((i + 1)), pos, if (f.is_none() || al_truthy(&(xa_air_wproof_fact_mem_p(f, acc)))) {
            acc
        } else {
            cons(f, acc)
        })
    }
}

/// Facts every relation of `rels` gives the argument roots `roots` of one site.
pub fn xa_air_wproof_solve_rels(rels: Val, roots: Val, pos: Val, acc: Val) -> Val {
    if rels.is_none() {
        reverse(acc)
    } else {
        xa_air_wproof_solve_rels(tail(rels), roots, pos, xa_air_wproof_solve_rel(head(rels), roots, 0, pos, acc))
    }
}

/// True when the relations `d1 = 0` and `d2 = 0` are the same equation (`d1 = d2` or `d1 = -d2` exactly).
pub fn xa_air_wproof_rel_eq_p(d1: Val, d2: Val) -> Val {
    if (d1.is_none() || d2.is_none()) {
        None
    } else {
        let a = xa_air_lin_sub(d1, d2, 0);
        let b = xa_air_lin_sub(d1, xa_air_lin_sub(cons(0, None), d2, 0), 0);
        (
            (pairp(a) && ((head(a) == 0) && tail(a).is_none())) ||
            (pairp(b) && ((head(b) == 0) && tail(b).is_none()))
        )
    }
}

/// Member test of relation `d` in `ds` (as the same equation).
pub fn xa_air_wproof_rel_mem_p(d: Val, ds: Val) -> Val {
    if ds.is_none() {
        None
    } else if al_truthy(&(xa_air_wproof_rel_eq_p(d, head(ds)))) {
        true
    } else {
        xa_air_wproof_rel_mem_p(d, tail(ds))
    }
}

/// Relations of `a` that `b` also holds.
pub fn xa_air_wproof_rels_and(a: Val, b: Val, acc: Val) -> Val {
    if a.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_air_wproof_rel_mem_p(head(a), b))) {
        xa_air_wproof_rels_and(tail(a), b, cons(head(a), acc))
    } else {
        xa_air_wproof_rels_and(tail(a), b, acc)
    }
}

/// `a` with each relation of `xs` it lacks appended, keeping at most 16 relations.
pub fn xa_air_wproof_rels_union(a: Val, xs: Val) -> Val {
    if (xs.is_none() || (xa_list_len(a) >= 16)) {
        a
    } else if (head(xs).is_none() ||
        tail(head(xs)).is_none() ||
        al_truthy(&(xa_air_wproof_rel_mem_p(head(xs), a)))) {
        xa_air_wproof_rels_union(a, tail(xs))
    } else {
        xa_air_wproof_rels_union(xa_append_fast(a, vec![head(xs)]), tail(xs))
    }
}

/// Named fact of canonical form `cn`: `("len-lin" K (C peer) ...)`, peers named through parameter list `ps`, or
/// `("shape" S)` for a `shape` fact.
pub fn xa_air_wproof_named_fact(cn: Val, ps: Val) -> Val {
    if al_truthy(&(xa_air_wproof_shape_p(cn))) {
        vec!["shape", nth(1, cn)]
    } else {
        cons("len-lin", cons(head(cn), xa_air_wproof_named_terms(tail(cn), ps, None)))
    }
}

/// `(C name)` peer terms of canonical terms `ts`, named through parameter list `ps`.
pub fn xa_air_wproof_named_terms(ts: Val, ps: Val, acc: Val) -> Val {
    if ts.is_none() {
        reverse(acc)
    } else {
        xa_air_wproof_named_terms(tail(ts), ps, cons(vec![tail(head(ts)), xa_air_v_param_name(nth(head(head(ts)), ps))], acc))
    }
}

/// Refine/check substitution of the instructions `i..n-1` (`h.refine` and `h.check` results map to their source).
pub fn xa_air_wproof_subst_insts(insts: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        let src = (if ((op == "h.refine") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("var"))) { xa_air_v_op_arg1(head(args)) } else { (if ((op == "h.check") &&
            pairp(args) &&
            pairp(tail(args)) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))) { xa_air_v_op_arg1(nth(1, args)) } else { None }) });
        xa_air_wproof_subst_insts(insts, al_wrap((i + 1)), n, if (stringp(src) && pairp(dsts) && tail(dsts).is_none()) {
            xa_sb_put(head(head(dsts)), src, acc)
        } else {
            acc
        })
    }
}

/// Length-read map of the instructions `i..n-1`: result name -> `(root . kind)` by H2L's own read classification.
pub fn xa_air_wproof_lenof_insts(insts: Val, i: Val, n: Val, subst: Val, valtbl: Val, blocks: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        let desc = xa_air_h2l_vs_desc(xa_air_inst_op(ins).to_string(), ins, subst, valtbl, blocks);
        let kt = (if desc.is_none() { None } else { xa_air_h2l_vs_tag_kt(head(desc)) });
        xa_air_wproof_lenof_insts(insts, al_wrap((i + 1)), n, subst, valtbl, blocks, if kt.is_none() {
            acc
        } else {
            xa_sb_put(head(head(xa_air_inst_dsts(ins))), cons(nth(1, desc), kt), acc)
        })
    }
}

/// `subst` over every block of `blocks` from index `b` (no length-read scan).
// local
fn xa_air_wproof_scan_subst_blks(blocks: Val, b: Val, nb: Val, subst: Val) -> Val {
    if (b >= nb) {
        subst
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_wproof_scan_subst_blks(blocks, al_wrap((b + 1)), nb, xa_air_wproof_subst_insts(insts, 0, insts.len(), subst))
    }
}

/// `lenof` over every block of `blocks` from index `b` using precomputed substitution `subst`.
// local
fn xa_air_wproof_scan_lenof_blks(blocks: Val, b: Val, nb: Val, valtbl: Val, subst: Val, lenof: Val) -> Val {
    if (b >= nb) {
        lenof
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_wproof_scan_lenof_blks(blocks, al_wrap((b + 1)), nb, valtbl, subst, xa_air_wproof_lenof_insts(insts, 0, insts.len(), subst, valtbl, blocks, lenof))
    }
}

/// Analysis record `(vec fn blocks valtbl subst lenof preds rpo idom ctx ws succs dag-rnv)` of an AIR-H function; the
/// substitution, length map, dense successor vector, and DAG rank vector are computed once before any query.
pub fn xa_air_wproof_h_info(fn_: Val) -> Val {
    xa_air_wproof_h_info_opts(fn_, true, true)
}

/// Exact Pillar C normal form of AIR-H operand `op` in the function of analysis record `fi`, or nil.
pub fn xa_air_wproof_h_eval(fi: Val, op: Val) -> Val {
    xa_air_lin_eval_stk(vec![vec![1, op, 0]], 0, None, 0, fi[3], fi[2], fi[1], fi[4])
}

/// True for a runtime routine that writes no heap memory a witness depends on (the ACR poll `rt_acr_poll` only yields).
pub fn xa_air_wproof_safe_rt_p(cn: Val) -> Val {
    if (cn == "rt_b_len") {
        true
    } else {
        al_or(
            xa_air_h2l_vs_tlen_rt_p(cn),
            || if (cn == "rt_b_add") {
                true
            } else {
                if (cn == "rt_b_sub") {
                    true
                } else {
                    if (cn == "rt_b_mul") {
                        true
                    } else {
                        if (cn == "rt_b_num_eq") {
                            true
                        } else {
                            if (cn == "rt_b_lt") {
                                true
                            } else {
                                if (cn == "rt_b_le") {
                                    true
                                } else {
                                    if (cn == "rt_b_gt") {
                                        true
                                    } else {
                                        if (cn == "rt_b_ge") {
                                            true
                                        } else {
                                            if (cn == "rt_b_at") {
                                                true
                                            } else {
                                                al_or(
                                                    xa_air_h2l_vs_tref_rt_p(cn),
                                                    || al_or(
                                                        xa_air_wproof_make_rt_p(cn),
                                                        || (
                                                            (cn == "rt_add2") ||
                                                            (
                                                                (cn == "rt_sub2") ||
                                                                (
                                                                    (cn == "rt_mul2") ||
                                                                    (
                                                                        (cn == "rt_b_vec_ref") ||
                                                                        (
                                                                            (cn == "rt_b_f64_add") ||
                                                                            (
                                                                                (cn == "rt_b_f64_sub") ||
                                                                                ((cn == "rt_b_f64_mul") || ((cn == "rt_b_f64_div") || (cn == "rt_acr_poll")))
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        )
    }
}

/// True for a packed or plain vector constructor routine whose result has exactly its first argument's length.
pub fn xa_air_wproof_make_rt_p(cn: Val) -> Val {
    (
        (cn == "rt_b_f64_vec_make") ||
        (
            (cn == "rt_b_i64_vec_make") ||
            ((cn == "rt_b_f32_vec_make") || ((cn == "rt_b_i32_vec_make") || (cn == "rt_b_u8_vec_make")))
        )
    )
}

/// True when AIR-H or AIR-L instruction `ins` cannot invalidate a length relation: no direct, closure or unknown
/// runtime call, no FBIP reuse, and no heap `write` in its op-table effect mask.
pub fn xa_air_wproof_safe_inst_p(ins: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    let info = xa_air_op_info(op);
    if (op == "call.rt") {
        if pairp(args) {
            if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) {
                xa_air_wproof_safe_rt_p(xa_air_v_op_arg1(head(args)).to_string())
            } else {
                None
            }
        } else {
            None
        }
    } else if ((op == "call") ||
        (op == "call.u") ||
        (op == "call.clo") ||
        (op == "call.ext") ||
        (op == "h.mv.call")) {
        None
    } else if info.is_none() {
        None
    } else if (!(numberp(nth(4, info)))) {
        None
    } else {
        ((nth(4, info) & 2) == 0)
    }
}

/// True when instructions `i..n-1` are all kill-free.
pub fn xa_air_wproof_safe_insts_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else if al_truthy(&(xa_air_wproof_safe_inst_p(al_vec_ref(insts, i)))) {
        xa_air_wproof_safe_insts_p(insts, al_wrap((i + 1)), n)
    } else {
        None
    }
}

/// Relations that `br` condition `c-op` having value `truth` establishes on AIR-H: a true `h.num.eq A B` gives the
/// exact `eval(A) - eval(B) = 0` when both sides normalize (exact promoting arithmetic only; `h.fx.*`, `h.eq` and
/// ordered comparisons give none).
pub fn xa_air_wproof_h_cond_rels(fi: Val, c_op: Val, truth: Val) -> Val {
    let ins = if (al_truthy(&(truth)) && al_eq(xa_air_v_op_tag(c_op), sym("var"))) {
        xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(c_op), fi[2], fi[1])
    } else {
        None
    };
    if (ins.is_none() ||
        (!(xa_air_inst_op(ins).to_string() == "h.num.eq")) ||
        (!(xa_list_len(xa_air_inst_args(ins)) == 2))) {
        None
    } else {
        let ea = xa_air_wproof_h_eval(fi, nth(0, xa_air_inst_args(ins)));
        let eb = (if ea.is_none() { None } else { xa_air_wproof_h_eval(fi, nth(1, xa_air_inst_args(ins))) });
        let d = (if eb.is_none() { None } else { xa_air_lin_sub(ea, eb, 0) });
        if (pairp(d) && pairp(tail(d))) {
            vec![d]
        } else {
            None
        }
    }
}

/// Truth value the edge from `br` terminator arguments `targs` into the block named `bname` gives the condition:
/// 't on the true target only, 'f on the false target only, else nil.
pub fn xa_air_wproof_edge_truth(targs: Val, bname: Val) -> Val {
    if ((!(xa_list_len(targs) == 3)) ||
        (!(al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref")))) ||
        (!(al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref"))))) {
        None
    } else {
        let tn = nth(1, nth(1, targs));
        let fname = nth(1, nth(2, targs));
        if ((tn == bname) && (!(fname == bname))) {
            true
        } else if ((fname == bname) && (!(tn == bname))) {
            sym("f")
        } else {
            None
        }
    }
}

/// Relations the edge from block `p` into block `x` establishes (its `br` condition), read by the AIR-L patterns when
/// `lvl` is set and by the AIR-H `h.num.eq` reader otherwise; none unless every witness origin of the condition (its
/// length reads and their operands) reaches the branch kill-free, so a length read before a kill is never current.
pub fn xa_air_wproof_edge_rels(fi: Val, p: Val, x: Val, lvl: Val) -> Val {
    let blocks = fi[1];
    let term = xa_air_blk_term(al_vec_ref(blocks, p));
    let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
    let tr = if ((!term.is_none()) && (xa_air_term_op(term).to_string() == "br")) {
        xa_air_wproof_edge_truth(targs, xa_air_blk_name(al_vec_ref(blocks, x)))
    } else {
        None
    };
    let rs = (if tr.is_none() { None } else { (if al_truthy(&(lvl)) { xa_air_wproof_l_cond_rels(fi, nth(0, targs), al_eq(tr, true)) } else { xa_air_wproof_h_cond_rels(fi, nth(0, targs), al_eq(tr, true)) }) });
    if (pairp(rs) && al_truthy(&(xa_air_wproof_ops_kf_p(fi, lvl, vec![nth(0, targs)], p, -1)))) {
        rs
    } else {
        None
    }
}

/// Entry relations of block `x` from its predecessors `ps` given the entry relations `ins` (block -> list) of the
/// blocks already walked; 'none when a predecessor is not walked yet (a back edge), else the intersection over every
/// predecessor edge of `in(p)` plus the relation its branch establishes, both dropped when `p` holds a kill (the
/// compared lengths may change before the branch).
pub fn xa_air_wproof_preds_rels(fi: Val, ps: Val, x: Val, ins: Val, lvl: Val, acc: Val, first: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        let p = head(ps);
        if (!ins.contains_key(p)) {
            sym("none")
        } else {
            let blk = al_vec_ref(fi[1], p);
            let insts = xa_air_blk_insts(blk);
            let safe = xa_air_wproof_safe_insts_p(insts, 0, insts.len());
            let out = if al_truthy(&(safe)) {
                xa_air_wproof_rels_union(ins.get(p), xa_air_wproof_edge_rels(fi, p, x, lvl))
            } else {
                None
            };
            xa_air_wproof_preds_rels(fi, tail(ps), x, ins, lvl, (if al_truthy(&(first)) { out } else { xa_air_wproof_rels_and(acc, out, None) }), None)
        }
    }
}

/// Forward dataflow over the reverse postorder `rpo`: entry relations of every reached block (`in`, block -> list);
/// the entry block and a block entered by an unwalked back edge start with none.
pub fn xa_air_wproof_rels_walk(fi: Val, rpo: Val, lvl: Val, ins: Val) -> Val {
    if rpo.is_none() {
        ins
    } else {
        let x = head(rpo);
        let ps = fi[5].get(x);
        let r = if ((x == 0) || ps.is_none()) {
            None
        } else {
            xa_air_wproof_preds_rels(fi, ps, x, ins, lvl, None, true)
        };
        xa_air_wproof_rels_walk(fi, tail(rpo), lvl, map_put(ins, x, (if al_eq(r, sym("none")) { None } else { r })))
    }
}

/// W1 relation of the value `r` an AIR-H constructor defines: `len(r) = eval(N)` for `*-vec-make N fill`, `len(r) = k`
/// for a `k`-element `h.vec.new`; nil otherwise.
pub fn xa_air_wproof_h_ctor_rel(fi: Val, r: Val) -> Val {
    let ins = xa_air_h2l_vs_def_inst(r, fi[2], fi[1]);
    let op = (if ins.is_none() { "" } else { xa_air_inst_op(ins).to_string() });
    let args = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
    if (op == "h.vec.new") {
        cons((0 - xa_list_len(args)), vec![cons(r, 1)])
    } else if ((op == "call.rt") &&
        (xa_list_len(args) == 3) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
        al_truthy(&(xa_air_wproof_make_rt_p(xa_air_v_op_arg1(head(args)).to_string())))) {
        let en = xa_air_wproof_h_eval(fi, nth(1, args));
        if en.is_none() {
            None
        } else {
            xa_air_lin_sub(cons(0, vec![cons(r, 1)]), en, 0)
        }
    } else {
        None
    }
}

/// W1 relations of every argument root of `roots` whose constructor and length operands reach the site before
/// instruction `i` of block `b` kill-free.
pub fn xa_air_wproof_ctor_rels(fi: Val, roots: Val, lvl: Val, b: Val, i: Val, acc: Val) -> Val {
    if roots.is_none() {
        acc
    } else {
        let d0 = (if (!stringp(head(roots))) { None } else { (if al_truthy(&(lvl)) { xa_air_wproof_l_ctor_rel(fi, head(roots)) } else { xa_air_wproof_h_ctor_rel(fi, head(roots)) }) });
        let d = if (pairp(d0) &&
                al_truthy(&(xa_air_wproof_ops_kf_p(fi, lvl, vec![vec![sym("var"), head(roots)]], b, i)))) {
            d0
        } else {
            None
        };
        xa_air_wproof_ctor_rels(fi, tail(roots), lvl, b, i, (if d.is_none() { acc } else { xa_air_wproof_rels_union(acc, vec![d]) }))
    }
}

/// Argument roots of call operands `args` (position order): the substituted SSA name of a `var`, else nil.
pub fn xa_air_wproof_arg_roots(args: Val, subst: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        xa_air_wproof_arg_roots(tail(args), subst, cons(xa_air_h2l_vs_root(head(args), subst), acc))
    }
}

/// W1/W2 facts at the call in block `b` before instruction `i` (`-1` for terminator), skipping `shape-raw` when
/// `need-shape-p` is nil (the callee has no struct shape needs).
// local
fn xa_air_wproof_site_facts_opt(fi: Val, b: Val, i: Val, args: Val, ins: Val, lvl: Val, need_shape_p: Val) -> Val {
    let insts = xa_air_blk_insts(al_vec_ref(fi[1], b));
    let upto = (if (i < 0) { insts.len() } else { i });
    let roots = xa_air_wproof_arg_roots(args, fi[3], None);
    let pos = xa_air_wproof_pos_map(roots, 0, HashMap::new());
    let r0 = (if al_truthy(&(xa_air_wproof_safe_insts_p(insts, 0, upto))) { ins.get(b) } else { None });
    let rels = xa_air_wproof_ctor_rels(fi, roots, lvl, b, i, r0);
    let base = xa_air_wproof_solve_rels(rels, roots, pos, None);
    if al_truthy(&(need_shape_p)) {
        xa_air_wproof_shape_raw(fi, roots, lvl, b, i, 0, base)
    } else {
        base
    }
}

/// W1/W2 facts at the call in block `b` whose instructions before position `i` (all of them for a terminator, `i` =
/// -1) must be kill-free, with argument operands `args`, given the entry relations `ins` of the walk: the solved
/// `len-lin` facts and, per argument, the raw `shape` atoms its constructor and dominating guards establish.
pub fn xa_air_wproof_site_facts(fi: Val, b: Val, i: Val, args: Val, ins: Val, lvl: Val) -> Val {
    xa_air_wproof_site_facts_opt(fi, b, i, args, ins, lvl, true)
}

/// Scan `insts[i..n)` collecting module call sites and witness-source bitmask (1: `h.num.eq`, 2: len ctor, 4: callee in `nm`).
// local
fn xa_air_wproof_inst_sites_fl(insts: Val, i: i64, n: i64, b: i64, names: Val, nm: Val, acc: Val, fl: i64) -> Val {
    if (i >= n) {
        cons(acc, fl)
    } else {
        let ins = al_vec_ref(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let args = xa_air_inst_args(ins);
        let cn = (if ((op == "call") || (op == "call.u")) { xa_air_v_callee_name(args) } else { None });
        let hit = if stringp(cn) {
            if al_truthy(&(xa_sb_has_p(cn, names))) {
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))
            } else {
                None
            }
        } else {
            None
        };
        let f1 = (if (op == "h.num.eq") { (fl | 1) } else { (if ((op == "h.vec.new") ||
            ((op == "call.rt") &&
                pairp(args) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
                al_truthy(&(xa_air_wproof_make_rt_p(xa_air_v_op_arg1(head(args)).to_string()))))) { (fl | 2) } else { fl }) });
        let f2 = (if (al_truthy(&(hit)) && ((f1 & 4) == 0) && (!nm.get(cn).is_none())) { (f1 | 4) } else { f1 });
        xa_air_wproof_inst_sites_fl(insts, al_wrap((i + 1)), n, b, names, nm, (if al_truthy(&(hit)) { cons(vec![b, i, cn, tail(args)], acc) } else { acc }), f2)
    }
}

/// Scan blocks `b..nb-1` collecting `(sites . flags)` in one pass for `xa-air-wproof-fn-sites`.
// local
fn xa_air_wproof_blk_sites_fl(blocks: Val, b: i64, nb: i64, names: Val, nm: Val, acc: Val, fl: i64) -> Val {
    if (b >= nb) {
        cons(reverse(acc), fl)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let r = xa_air_wproof_inst_sites_fl(insts, 0, insts.len(), b, names, nm, acc, fl);
        let a1 = head(r);
        let f1 = tail(r);
        let term = xa_air_blk_term(blk);
        let top = if term.is_none() {
            ""
        } else {
            {
                let o = xa_air_term_op(term);
                if stringp(o) {
                    o
                } else {
                    o.to_string()
                }
            }
        };
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        let cn = if ((top == "tailcall") || (top == "tailcall.u")) {
            xa_air_v_callee_name(targs)
        } else {
            None
        };
        let hit = if stringp(cn) {
            if al_truthy(&(xa_sb_has_p(cn, names))) {
                al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))
            } else {
                None
            }
        } else {
            None
        };
        let f2 = (if (al_truthy(&(hit)) && ((f1 & 4) == 0) && (!nm.get(cn).is_none())) { (f1 | 4) } else { f1 });
        xa_air_wproof_blk_sites_fl(blocks, al_wrap((b + 1)), nb, names, nm, (if al_truthy(&(hit)) { cons(vec![b, -1, cn, tail(targs)], a1) } else { a1 }), f2)
    }
}

/// Attach nil facts to every site in `ss` when the caller has neither W1/W2 length sources nor any shape-needing callee.
// local
fn xa_air_wproof_nil_sites(ss: Val, acc: Val) -> Val {
    if ss.is_none() {
        reverse(acc)
    } else {
        let s = head(ss);
        xa_air_wproof_nil_sites(tail(ss), cons(vec![s[0], s[1], s[2], s[3], None], acc))
    }
}

/// Sites of one function with their W1/W2 facts: `(vec b i callee args facts)`; `nm` maps a callee to the `shape`
/// facts its struct guards need (xa-air-wproof-shape-needs).
pub fn xa_air_wproof_fn_sites(fn_: Val, names: Val, nm: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let sr = xa_air_wproof_blk_sites_fl(blocks, 0, blocks.len(), names, nm, None, 0);
    let ss = head(sr);
    let fl = tail(sr);
    if ss.is_none() {
        None
    } else if (fl == 0) {
        xa_air_wproof_nil_sites(ss, None)
    } else {
        let has_eq = (!((fl & 1) == 0));
        let has_len = (!((fl & 3) == 0));
        let has_sh = (!((fl & 4) == 0));
        let fi = xa_air_wproof_h_info_opts(fn_, has_eq, has_sh);
        let ins = if al_truthy(&(has_eq)) {
            xa_air_wproof_rels_walk(fi, fi[6], None, HashMap::new())
        } else {
            HashMap::new()
        };
        xa_air_wproof_sites_facts_fl(fi, ss, ins, nm, has_len, None)
    }
}

/// Attach the W1/W2 facts of each site of `ss`, skipping length solving when `has-len` is nil and skipping `shape-raw`
/// when the callee declares no struct shape needs in `nm`.
// local
fn xa_air_wproof_sites_facts_fl(fi: Val, ss: Val, ins: Val, nm: Val, has_len: Val, acc: Val) -> Val {
    if ss.is_none() {
        reverse(acc)
    } else {
        let s = head(ss);
        let cneeds = nm.get(s[2]);
        let fs = (if al_truthy(&(has_len)) { xa_air_wproof_site_facts_opt(fi, s[0], s[1], s[3], ins, None, (!cneeds.is_none())) } else { (if cneeds.is_none() { None } else { xa_air_wproof_shape_raw(fi, xa_air_wproof_arg_roots(s[3], fi[3], None), None, s[0], s[1], 0, None) }) });
        xa_air_wproof_sites_facts_fl(fi, tail(ss), ins, nm, has_len, cons(
            vec![
                s[0],
                s[1],
                s[2],
                s[3],
                if cneeds.is_none() {
                    fs
                } else {
                    xa_air_wproof_facts_union(fs, xa_air_wproof_shape_up(cneeds, fs, None))
                }
            ],
            acc
        ))
    }
}

/// Candidate entry facts per callee: the intersection of the facts of every site that witnesses at least one, over
/// the site lists `sl` (`(caller . sites)`), into `em` (callee -> facts).
pub fn xa_air_wproof_entry_facts(sl: Val, em: Val) -> Val {
    if sl.is_none() {
        em
    } else {
        xa_air_wproof_entry_facts(tail(sl), xa_air_wproof_entry_sites(tail(head(sl)), em))
    }
}

/// Fold the sites `ss` of one caller into the candidate entry-fact map `em`.
pub fn xa_air_wproof_entry_sites(ss: Val, em: Val) -> Val {
    if ss.is_none() {
        em
    } else {
        let s = head(ss);
        let f = s[2];
        let fs = xa_air_wproof_cooked(s[4], None);
        let cur = em.get(f);
        xa_air_wproof_entry_sites(tail(ss), (if fs.is_none() { em } else { (if cur.is_none() { map_put(em, f, cons(sym("set"), fs)) } else { map_put(em, f, cons(sym("set"), xa_air_wproof_facts_and(tail(cur), fs, None))) }) }))
    }
}

/// True when argument `j` of every edge into block 0 (the loop back edges of a self-tail-recursive body) is the
/// block-0 parameter `pn` itself, so an entry fact on it holds on every iteration.
pub fn xa_air_wproof_back_id_p(blocks: Val, b: Val, nb: Val, bname: Val, j: Val, pn: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let term = xa_air_blk_term(al_vec_ref(blocks, b));
        let eds = if term.is_none() {
            None
        } else {
            xa_air_wproof_edges_to(xa_air_term_args(term), bname, None)
        };
        if al_truthy(&(xa_air_wproof_args_id_p(eds, j, pn))) {
            xa_air_wproof_back_id_p(blocks, al_wrap((b + 1)), nb, bname, j, pn)
        } else {
            None
        }
    }
}

/// Argument lists of the `blk-ref` operands of `ops` (switch arms included) that target the block named `bname`.
pub fn xa_air_wproof_edges_to(ops: Val, bname: Val, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else {
        let o = head(ops);
        if (al_eq(xa_air_v_op_tag(o), sym("blk-ref")) && (nth(1, o) == bname)) {
            xa_air_wproof_edges_to(tail(ops), bname, cons(nth(2, o), acc))
        } else if (pairp(o) && al_eq(head(o), sym("sw-arm"))) {
            xa_air_wproof_edges_to(cons(nth(2, o), tail(ops)), bname, acc)
        } else {
            xa_air_wproof_edges_to(tail(ops), bname, acc)
        }
    }
}

/// True when argument `j` of every argument list of `eds` is the variable `pn`.
pub fn xa_air_wproof_args_id_p(eds: Val, j: Val, pn: Val) -> Val {
    if eds.is_none() {
        true
    } else if ((j < xa_list_len(head(eds))) &&
        al_eq(xa_air_v_op_tag(nth(j, head(eds))), sym("var")) &&
        (xa_air_v_op_arg1(nth(j, head(eds))) == pn)) {
        xa_air_wproof_args_id_p(tail(eds), j, pn)
    } else {
        None
    }
}

/// True when fact `(I . (K . terms))` (or a `shape` fact on `I`) fits callee `fn`: every named position is a `val`
/// entry parameter that each back edge into block 0 passes unchanged.
pub fn xa_air_wproof_fact_fits_p(f: Val, fn_: Val) -> Val {
    xa_air_wproof_idxs_fit_p(if al_truthy(&(xa_air_wproof_shape_p(tail(f)))) {
        vec![head(f)]
    } else {
        cons(head(f), xa_air_wproof_term_idxs(tail(tail(f)), None))
    }, fn_)
}

/// Indices of canonical terms `ts`.
pub fn xa_air_wproof_term_idxs(ts: Val, acc: Val) -> Val {
    if ts.is_none() {
        reverse(acc)
    } else {
        xa_air_wproof_term_idxs(tail(ts), cons(head(head(ts)), acc))
    }
}

/// True when every index of `js` names a `val` block-0 parameter of `fn` that block 0's back edges keep.
pub fn xa_air_wproof_idxs_fit_p(js: Val, fn_: Val) -> Val {
    if js.is_none() {
        true
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let b0 = blocks[0];
        let ps = xa_air_blk_params(b0);
        let j = head(js);
        let p = (if (j < xa_list_len(ps)) { nth(j, ps) } else { None });
        if (!p.is_none()) {
            if (xa_list_len(ps) == xa_list_len(xa_air_fn_params(fn_))) {
                if (xa_air_v_param_type(p).to_string() == "val") {
                    if (xa_air_v_param_name(p) == xa_air_v_param_name(nth(j, xa_air_fn_params(fn_)))) {
                        if al_truthy(&(xa_air_wproof_back_id_p(blocks, 0, blocks.len(), xa_air_blk_name(b0), j, xa_air_v_param_name(p)))) {
                            xa_air_wproof_idxs_fit_p(tail(js), fn_)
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
}

/// Facts of `fs` that fit callee `fn`.
pub fn xa_air_wproof_fit_facts(fs: Val, fn_: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_air_wproof_fact_fits_p(head(fs), fn_))) {
        xa_air_wproof_fit_facts(tail(fs), fn_, cons(head(fs), acc))
    } else {
        xa_air_wproof_fit_facts(tail(fs), fn_, acc)
    }
}

/// Twin of AIR-H function `fn` with entry facts `efs`: `__air_u_<name>`, the same body, parameters and reps, no external
/// entry attributes, the `ipa-owner` of `<name>` (backtraces) and `(wproof-body twin (entry (I . canon) ...))`.
pub fn xa_air_wproof_mk_twin(fn_: Val, efs: Val) -> Val {
    let attrs = xa_air_ipa_twin_attrs(xa_air_fn_attrs(fn_));
    xa_air_mk_fn(
        xa_air_wproof_twin_name(xa_air_fn_name(fn_)),
        xa_air_fn_params(fn_),
        xa_air_fn_rets(fn_),
        xa_air_fn_effects(fn_),
        xa_air_fn_caps(fn_),
        xa_air_fn_blocks(fn_),
        xa_air_fn_valtbl(fn_),
        xa_air_fn_valord(fn_),
        xa_air_fn_blkidx(fn_),
        cons(
            vec!["wproof-body", vec!["twin", cons("entry", efs)]],
            cons(vec!["ipa-owner", xa_air_ipa_origin_name(fn_)], attrs)
        )
    )
}

/// Entry facts `(I . canon)` of a twin function (its `wproof-body` attribute), nil for any other function.
pub fn xa_air_wproof_twin_facts(fn_: Val) -> Val {
    let a = xa_air_v_get_attr(xa_air_fn_attrs(fn_), "wproof-body");
    if (pairp(a) && pairp(tail(a)) && (head(tail(a)) == "twin") && pairp(tail(tail(a)))) {
        tail(nth(1, tail(a)))
    } else {
        None
    }
}

/// Total instruction count of a lowered function (the twin trial metric).
pub fn xa_air_wproof_ninsts(fn_: Val) -> Val {
    xa_air_wproof_ninsts_loop(xa_air_fn_blocks(fn_), 0, 0)
}

/// Instruction count of blocks `b..`.
pub fn xa_air_wproof_ninsts_loop(blocks: Val, b: Val, acc: Val) -> Val {
    if (b >= blocks.len()) {
        acc
    } else {
        xa_air_wproof_ninsts_loop(blocks, al_wrap((b + 1)), al_wrap((acc + (xa_air_blk_insts(al_vec_ref(blocks, b))).len())))
    }
}

/// Table entry `(vec role fp facts sites owner)`: `role` 'twin, 'base or 'seen, `fp` the pinned AIR-H text (nil when
/// nothing relies on the body), `facts` a twin's entry facts, `sites` (`"b:i"` -> `(target wits)`), `owner` the twin
/// of a base or the base of a twin.
pub fn xa_air_wproof_entry(role: Val, fn_: Val, facts: Val, sites: Val, owner: Val) -> Val {
    vec![
        role,
        if (al_eq(role, sym("twin")) || pairp(sites) || stringp(owner)) {
            xa_air_print_fn(fn_)
        } else {
            None
        },
        facts,
        sites,
        owner
    ]
}

/// True when the guard-free twin of callee `fn` (entry facts `efs`) lowers to fewer AIR-L instructions than `fn` (after
/// the AIR-L cleanup core when a `shape` fact folds guard branches, whose dead blocks only that cleanup removes).
pub fn xa_air_wproof_trial_p(fn_: Val, efs: Val, dk: Val) -> Val {
    let tw = xa_air_wproof_mk_twin(fn_, efs);
    let tbl = xa_sb_put(
        xa_air_fn_name(tw),
        xa_air_wproof_entry(sym("twin"), tw, efs, None, xa_air_fn_name(fn_)),
        xa_sb_put(
            xa_air_fn_name(fn_),
            xa_air_wproof_entry(sym("seen"), fn_, None, None, None),
            HashMap::new()
        )
    );
    let dk1 = xa_sb_put(xa_air_wproof_tbl_key(), tbl, dk);
    let sh = xa_air_wproof_any_shape_p(efs);
    let l0 = xa_air_h2l_fn_with_data(fn_, dk1);
    let l1 = xa_air_h2l_fn_with_data(tw, dk1);
    if al_truthy(&(sh)) {
        (xa_air_wproof_ninsts(xa_air_opt_l_fn_core(l1)) < xa_air_wproof_ninsts(xa_air_opt_l_fn_core(l0)))
    } else {
        (xa_air_wproof_ninsts(l1) < xa_air_wproof_ninsts(l0))
    }
}

/// True for a twin candidate: an `-O2` (`loop-opt`) function with a loop header or a direct user call (a recursion),
/// the kernels whose repeated checks a certified entry fact can remove (straight-line leaves and `-O1` code keep a
/// single checked body).
pub fn xa_air_wproof_loop_kernel_p(fn_: Val) -> Val {
    if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn_), "loop-opt"))) {
        xa_air_wproof_has_loop_p(xa_air_fn_blocks(fn_), 0)
    } else {
        None
    }
}

/// True when a block of `blocks` from index `b` carries the `loop-header` attribute or a direct `call`.
pub fn xa_air_wproof_has_loop_p(blocks: Val, b: Val) -> Val {
    if (b >= blocks.len()) {
        None
    } else if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "loop-header"))) {
        true
    } else if al_truthy(&(xa_air_wproof_has_call_p(xa_air_blk_insts(al_vec_ref(blocks, b)), 0))) {
        true
    } else {
        xa_air_wproof_has_loop_p(blocks, al_wrap((b + 1)))
    }
}

/// True when an instruction of `insts` from index `i` is a direct `call`.
pub fn xa_air_wproof_has_call_p(insts: Val, i: Val) -> Val {
    if (i >= insts.len()) {
        None
    } else if ((xa_air_inst_op(al_vec_ref(insts, i))).to_string() == "call") {
        true
    } else {
        xa_air_wproof_has_call_p(insts, al_wrap((i + 1)))
    }
}

/// Twins worth building: callee -> entry facts, for each loop-kernel candidate of `ks` whose fitting facts are
/// non-empty, whose twin name is free, and whose trial removes code.
pub fn xa_air_wproof_pick_twins(ks: Val, em: Val, fm: Val, dk: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let f = head(ks);
        let fn_ = fm.get(f);
        let efs = if (fn_.is_none() ||
                al_truthy(&(xa_sb_has_p(xa_air_wproof_twin_name(f), fm))) ||
                (!al_truthy(&(xa_air_wproof_loop_kernel_p(fn_))))) {
            None
        } else {
            xa_air_wproof_fit_facts(tail(em.get(f)), fn_, None)
        };
        xa_air_wproof_pick_twins(tail(ks), em, fm, dk, if (pairp(efs) && al_truthy(&(xa_air_wproof_trial_p(fn_, efs, dk)))) {
            map_put(acc, f, efs)
        } else {
            acc
        })
    }
}

/// W3 facts a twin body with entry facts `gefs` forwards at a site: for each entry fact of a caller parameter passed
/// unchanged at callee position `I`, the same relation with every caller peer mapped to the callee position that
/// receives it (`pos`), and a `shape` fact as it is; a fact whose peer reaches no position is not forwarded.
pub fn xa_air_wproof_w3_facts(gefs: Val, cps: Val, roots: Val, pos: Val, acc: Val) -> Val {
    if gefs.is_none() {
        acc
    } else {
        let gf = head(gefs);
        let pn = xa_air_v_param_name(nth(head(gf), cps));
        let i = (if stringp(pn) { xa_sb_get_val(pn, pos) } else { None });
        let sh = xa_air_wproof_shape_p(tail(gf));
        let ren = if (numberp(i) && (!al_truthy(&(sh)))) {
            xa_air_wproof_peer_ren(tail(tail(gf)), cps, pos, HashMap::new())
        } else {
            None
        };
        let cn = if ren.is_none() {
            None
        } else {
            xa_air_wproof_lin_canon(cons(head(tail(gf)), tail(tail(gf))), ren)
        };
        let f = (if (al_truthy(&(sh)) && numberp(i)) { cons(i, tail(gf)) } else { (if (pairp(cn) && al_truthy(&(xa_air_wproof_term_idx_free_p(tail(cn), i)))) { cons(i, cn) } else { None }) });
        xa_air_wproof_w3_facts(tail(gefs), cps, roots, pos, if (f.is_none() || al_truthy(&(xa_air_wproof_fact_mem_p(f, acc)))) {
            acc
        } else {
            cons(f, acc)
        })
    }
}

/// Peer renaming (caller parameter index -> callee position) of canonical terms `ts`, nil when a peer is not passed.
pub fn xa_air_wproof_peer_ren(ts: Val, cps: Val, pos: Val, acc: Val) -> Val {
    if ts.is_none() {
        acc
    } else {
        let pn = xa_air_v_param_name(nth(head(head(ts)), cps));
        let j = (if stringp(pn) { xa_sb_get_val(pn, pos) } else { None });
        if numberp(j) {
            xa_air_wproof_peer_ren(tail(ts), cps, pos, map_put(acc, head(head(ts)), j))
        } else {
            None
        }
    }
}

/// True when no term of `ts` names position `i`.
pub fn xa_air_wproof_term_idx_free_p(ts: Val, i: Val) -> Val {
    if ts.is_none() {
        true
    } else if (head(head(ts)) == i) {
        None
    } else {
        xa_air_wproof_term_idx_free_p(tail(ts), i)
    }
}

/// Site key of block `b` and instruction index `i` (-1 for the terminator).
pub fn xa_air_wproof_site_key(b: Val, i: Val) -> Val {
    concat(b.to_string(), concat(":", i.to_string()))
}

/// True when `fs` already holds at least one raw `("shape" "*" ...)` site atom set.
// local
fn xa_air_wproof_has_raw_shape_p(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if (al_truthy(&(xa_air_wproof_shape_p(tail(head(fs))))) && (nth(1, tail(head(fs))) == "*")) {
        true
    } else {
        xa_air_wproof_has_raw_shape_p(tail(fs))
    }
}

/// True when any site in `ss` calls a callee present in twin map `tw`.
// local
fn xa_air_wproof_sites_hit_tw_p(ss: Val, tw: Val) -> Val {
    if ss.is_none() {
        None
    } else if tw.contains_key(head(ss)[2]) {
        true
    } else {
        xa_air_wproof_sites_hit_tw_p(tail(ss), tw)
    }
}

/// Retargeted sites of one body: map `"b:i"` -> `(twin wits)` for each site of `ss` whose callee has a twin
/// (`tw`: callee -> entry facts) and whose witnessed facts (W1/W2, plus the W3 facts of a twin body with entry facts
/// `gefs` and parameters `cps`, only when the entry reaches the site kill-free in the twin's record `fi`) contain every entry fact of that
/// twin, a `shape` entry fact by containment of its atoms.
pub fn xa_air_wproof_retarget(ss: Val, tw: Val, gefs: Val, cps: Val, subst: Val, fi: Val, acc: Val) -> Val {
    xa_air_wproof_retarget_fn_opt(ss, tw, gefs, cps, subst, fi, None, acc)
}

/// `xa-air-wproof-retarget` with lazy `shape-raw` fallback via `fn` if a W3 twin carries a shape fact for a non-`nm` callee.
// local
fn xa_air_wproof_retarget_fn_opt(ss: Val, tw: Val, gefs: Val, cps: Val, subst: Val, fi: Val, fn_: Val, acc: Val) -> Val {
    if ss.is_none() {
        acc
    } else {
        let s = head(ss);
        let efs = tw.get(s[2]);
        if efs.is_none() {
            xa_air_wproof_retarget_fn_opt(tail(ss), tw, gefs, cps, subst, fi, fn_, acc)
        } else {
            let roots = xa_air_wproof_arg_roots(s[3], subst, None);
            let w3 = if (gefs.is_none() || (!(al_truthy(&(xa_air_wproof_kf_p(fi, HashMap::new(), 0, -1, s[0], s[1])))))) {
                None
            } else {
                xa_air_wproof_w3_facts(gefs, cps, roots, xa_air_wproof_pos_map(roots, 0, HashMap::new()), None)
            };
            let sfs0 = s[4];
            let sfs = if ((!fn_.is_none()) &&
                    al_truthy(&(xa_air_wproof_any_shape_p(efs))) &&
                    (!al_truthy(&(xa_air_wproof_has_raw_shape_p(sfs0))))) {
                xa_air_wproof_shape_raw(
                    (if fi.is_none() { xa_air_wproof_h_info(fn_) } else { fi }),
                    roots,
                    None,
                    s[0],
                    s[1],
                    0,
                    sfs0
                )
            } else {
                sfs0
            };
            let sfs1 = if (gefs.is_none() && al_truthy(&(xa_air_wproof_any_shape_p(efs)))) {
                xa_air_wproof_facts_union(sfs, xa_air_wproof_shape_up(efs, sfs, None))
            } else {
                sfs
            };
            let have0 = xa_air_wproof_facts_union(sfs1, w3);
            let have = xa_air_wproof_facts_union(have0, xa_air_wproof_shape_up(efs, have0, None));
            xa_air_wproof_retarget_fn_opt(tail(ss), tw, gefs, cps, subst, fi, fn_, if al_truthy(&(xa_air_wproof_facts_sub_p(efs, have))) {
                map_put(acc, xa_air_wproof_site_key(s[0], s[1]), vec![xa_air_wproof_twin_name(s[2]), xa_air_wproof_wits(efs, sfs1, None)])
            } else {
                acc
            })
        }
    }
}

/// Witness entries `(I KIND FACT)` of entry facts `efs` (`w12` when a constructor or guard proved it, else `w3`).
pub fn xa_air_wproof_wits(efs: Val, w12: Val, acc: Val) -> Val {
    if efs.is_none() {
        reverse(acc)
    } else {
        xa_air_wproof_wits(tail(efs), w12, cons(
            vec![
                head(head(efs)),
                (if al_truthy(&(xa_air_wproof_fact_mem_p(head(efs), w12))) { "w12" } else { "w3" }),
                tail(head(efs))
            ],
            acc
        ))
    }
}

/// Retarget maps of every body: base `f` -> map, and twin `__air_u_f` -> map for the twins in `tw`, skipping callers with
/// no call targeting `tw`.
pub fn xa_air_wproof_all_sites(sl: Val, fm: Val, tw: Val, acc: Val) -> Val {
    if sl.is_none() {
        acc
    } else {
        let f = head(head(sl));
        let ss = tail(head(sl));
        if (!(al_truthy(&(xa_air_wproof_sites_hit_tw_p(ss, tw))))) {
            xa_air_wproof_all_sites(tail(sl), fm, tw, acc)
        } else {
            let fn_ = fm.get(f);
            let subst = xa_air_wproof_subst_of(fn_);
            let gefs = tw.get(f);
            let bm = xa_air_wproof_retarget_fn_opt(ss, tw, None, None, subst, None, fn_, HashMap::new());
            let a1 = (if (bm.len() > 0) { map_put(acc, f, bm) } else { acc });
            xa_air_wproof_all_sites(tail(sl), fm, tw, if gefs.is_none() {
                a1
            } else {
                {
                    let tm = xa_air_wproof_retarget_fn_opt(ss, tw, gefs, xa_air_fn_params(fn_), subst, xa_air_wproof_h_info(fn_), fn_, HashMap::new());
                    if (tm.len() > 0) {
                        map_put(a1, xa_air_wproof_twin_name(f), tm)
                    } else {
                        a1
                    }
                }
            })
        }
    }
}

/// Refine/check substitution of AIR-H or AIR-L function `fn`, extended with its copy parameters
/// (xa-air-wproof-param-alias).
pub fn xa_air_wproof_subst_of(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let s0 = xa_air_wproof_scan_subst_blks(blocks, 0, nb, HashMap::new());
    xa_air_wproof_param_alias(blocks, 1, nb, xa_air_wproof_l_edges(blocks, 0, nb, HashMap::new()), s0)
}

/// `subst` extended, for blocks `b..nb-1` in order, with every parameter that each incoming edge binds to one same
/// root (edges passing the parameter itself, the back edges of a loop that keeps it, are ignored): such a parameter
/// always holds that root's value (a `body_0` copy of an entry parameter, say).
pub fn xa_air_wproof_param_alias(blocks: Val, b: Val, nb: Val, eds: Val, subst: Val) -> Val {
    if (b >= nb) {
        subst
    } else {
        let blk = al_vec_ref(blocks, b);
        let es = xa_sb_get_val(xa_air_blk_name(blk), eds);
        xa_air_wproof_param_alias(blocks, al_wrap((b + 1)), nb, eds, if es.is_none() {
            subst
        } else {
            xa_air_wproof_alias_ps(xa_air_blk_params(blk), 0, es, subst)
        })
    }
}

/// Alias the parameters `ps` (position `j` on) whose incoming arguments over edges `es` resolve to one root.
pub fn xa_air_wproof_alias_ps(ps: Val, j: Val, es: Val, subst: Val) -> Val {
    if ps.is_none() {
        subst
    } else {
        let pn = xa_air_v_param_name(head(ps));
        let r = (if stringp(pn) { xa_air_wproof_alias_root(es, j, pn, subst, None) } else { None });
        xa_air_wproof_alias_ps(tail(ps), al_wrap((j + 1)), es, (if stringp(r) { xa_sb_put(pn, r, subst) } else { subst }))
    }
}

/// The one root argument `j` of every edge of `es` resolves to (ignoring edges that pass `pn` itself), else nil.
pub fn xa_air_wproof_alias_root(es: Val, j: Val, pn: Val, subst: Val, acc: Val) -> Val {
    if es.is_none() {
        acc
    } else {
        let args = tail(head(es));
        let a = (if (j < xa_list_len(args)) { nth(j, args) } else { None });
        let r = if al_eq(xa_air_v_op_tag(a), sym("var")) {
            xa_air_h2l_resolve_var(xa_air_v_op_arg1(a), subst, 0)
        } else {
            None
        };
        if (!stringp(r)) {
            None
        } else if (r == pn) {
            xa_air_wproof_alias_root(tail(es), j, pn, subst, acc)
        } else if (acc.is_none() || (r == acc)) {
            xa_air_wproof_alias_root(tail(es), j, pn, subst, r)
        } else {
            None
        }
    }
}

/// Twins (callee names) that retargeted sites of the bodies `ks` (`sm`: body -> retarget map) enter, added to `acc`.
pub fn xa_air_wproof_targets(ks: Val, sm: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let m = sm.get(head(ks));
        xa_air_wproof_targets(tail(ks), sm, (if m.is_none() { acc } else { xa_air_wproof_map_targets(map_keys(m), m, acc) }))
    }
}

/// Twin targets of the retarget map `m` (keys `ks`), added to `acc`.
pub fn xa_air_wproof_map_targets(ks: Val, m: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_air_wproof_map_targets(tail(ks), m, map_put(acc, head(m.get(head(ks))), true))
    }
}

/// Least set of live twins: those a checked body enters, then those a live twin's body enters, until stable.
pub fn xa_air_wproof_live(base_ks: Val, sm: Val, live: Val) -> Val {
    let nl = xa_air_wproof_targets(xa_air_wproof_live_bodies(map_keys(live), None), sm, xa_air_wproof_targets(base_ks, sm, HashMap::new()));
    if (nl.len() == live.len()) {
        live
    } else {
        xa_air_wproof_live(base_ks, sm, nl)
    }
}

/// Twin names of `ks` as body keys.
pub fn xa_air_wproof_live_bodies(ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_air_wproof_live_bodies(tail(ks), cons(head(ks), acc))
    }
}

/// Output function list (the live twins after every original function) and certificate table over `fns`.
pub fn xa_air_wproof_assemble(fns: Val, tw: Val, sm: Val, live: Val, accf: Val, tbl: Val) -> Val {
    if fns.is_none() {
        cons(xa_append_fast(reverse(accf), xa_air_wproof_twins_of(reverse(accf), tw, live, None)), tbl)
    } else {
        let fn_ = head(fns);
        let f = xa_air_fn_name(fn_);
        let tn = xa_air_wproof_twin_name(f);
        let has_tw = xa_sb_has_p(tn, live);
        let bs = sm.get(f);
        let role = if (al_truthy(&(has_tw)) || ((!bs.is_none()) && (bs.len() > 0))) {
            sym("base")
        } else {
            sym("seen")
        };
        let t1 = xa_sb_put(
            f,
            xa_air_wproof_entry(role, fn_, None, (if ((!bs.is_none()) && (bs.len() > 0)) { bs } else { None }), (if al_truthy(&(has_tw)) { tn } else { None })),
            tbl
        );
        if (!al_truthy(&(has_tw))) {
            xa_air_wproof_assemble(tail(fns), tw, sm, live, cons(fn_, accf), t1)
        } else {
            let twn = xa_air_wproof_mk_twin(fn_, tw.get(f));
            let ts = sm.get(tn);
            xa_air_wproof_assemble(tail(fns), tw, sm, live, cons(fn_, accf), xa_sb_put(
                tn,
                xa_air_wproof_entry(sym("twin"), twn, tw.get(f), (if ((!ts.is_none()) && (ts.len() > 0)) { ts } else { None }), f),
                t1
            ))
        }
    }
}

/// Candidate entry facts (callee -> `('set . facts)`) of callees without a twin, from the sites of the caller bodies
/// in `sl` that have a twin in `tw` (facts witnessed there by W1/W2 or forwarded by W3).
pub fn xa_air_wproof_w3_cands(sl: Val, fm: Val, tw: Val, em: Val, nm: Val) -> Val {
    if sl.is_none() {
        em
    } else {
        let g = head(head(sl));
        let gefs = tw.get(g);
        let fn_ = fm.get(g);
        xa_air_wproof_w3_cands(tail(sl), fm, tw, if gefs.is_none() {
            em
        } else {
            xa_air_wproof_w3_cand_sites(tail(head(sl)), tw, gefs, xa_air_fn_params(fn_), xa_air_wproof_h_info(fn_), em, nm)
        }, nm)
    }
}

/// Fold the sites `ss` of one twin body (entry facts `gefs`, parameters `cps`, analysis record `fi`) into the W3
/// candidate map `em`; W3 counts only at a site the entry reaches kill-free, and `shape` facts are matched against the
/// callee's needs (`nm`).
pub fn xa_air_wproof_w3_cand_sites(ss: Val, tw: Val, gefs: Val, cps: Val, fi: Val, em: Val, nm: Val) -> Val {
    if ss.is_none() {
        em
    } else {
        let s = head(ss);
        let f = s[2];
        let roots = xa_air_wproof_arg_roots(s[3], fi[3], None);
        let w3 = if al_truthy(&(xa_air_wproof_kf_p(fi, HashMap::new(), 0, -1, s[0], s[1]))) {
            xa_air_wproof_w3_facts(gefs, cps, roots, xa_air_wproof_pos_map(roots, 0, HashMap::new()), None)
        } else {
            None
        };
        let h0 = xa_air_wproof_facts_union(s[4], w3);
        let have = if tw.get(f).is_none() {
            xa_air_wproof_cooked(xa_air_wproof_facts_union(h0, xa_air_wproof_shape_up(nm.get(f), h0, None)), None)
        } else {
            None
        };
        let cur = em.get(f);
        xa_air_wproof_w3_cand_sites(tail(ss), tw, gefs, cps, fi, (if have.is_none() { em } else { (if cur.is_none() { map_put(em, f, cons(sym("set"), have)) } else { map_put(em, f, cons(sym("set"), xa_air_wproof_facts_and(tail(cur), have, None))) }) }), nm)
    }
}

/// Live twins of the bases among `fns`, in module order (appended after every original function, so lifted-lambda
/// numbering and `-g` names of the original functions do not move).
pub fn xa_air_wproof_twins_of(fns: Val, tw: Val, live: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_sb_has_p(xa_air_wproof_twin_name(xa_air_fn_name(head(fns))), live))) {
        xa_air_wproof_twins_of(tail(fns), tw, live, cons(xa_air_wproof_mk_twin(head(fns), tw.get(xa_air_fn_name(head(fns)))), acc))
    } else {
        xa_air_wproof_twins_of(tail(fns), tw, live, acc)
    }
}

/// Site lists `(caller . sites-with-facts)` of every function of `fns` (module function names `names`, callee `shape`
/// needs `nm`).
pub fn xa_air_wproof_site_lists(fns: Val, names: Val, nm: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_wproof_site_lists(tail(fns), names, nm, cons(cons(xa_air_fn_name(head(fns)), xa_air_wproof_fn_sites(head(fns), names, nm)), acc))
    }
}

/// Mark an optimized AIR-H function final (`h-final`), so the per-function pipeline lowers exactly the certified text.
pub fn xa_air_wproof_mark_final(fn_: Val) -> Val {
    if al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "h-final"))) {
        fn_
    } else {
        xa_air_mk_fn(
            xa_air_fn_name(fn_),
            xa_air_fn_params(fn_),
            xa_air_fn_rets(fn_),
            xa_air_fn_effects(fn_),
            xa_air_fn_caps(fn_),
            xa_air_fn_blocks(fn_),
            xa_air_fn_valtbl(fn_),
            xa_air_fn_valord(fn_),
            xa_air_fn_blkidx(fn_),
            cons("h-final", xa_air_fn_attrs(fn_))
        )
    }
}

/// Optimize and finalize the functions of one task `(fns . data-kinds)` in order.
pub fn xa_air_wproof_final_chunk(task: Val) -> Val {
    xa_air_wproof_final_loop(head(task), tail(task), None)
}

/// Final AIR-H of each function of `fns` (`xa-air-opt-h-fn-dk`, then `h-final`), in order.
pub fn xa_air_wproof_final_loop(fns: Val, dk: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_wproof_final_loop(tail(fns), dk, cons(xa_air_wproof_mark_final(xa_air_opt_h_fn_dk(head(fns), dk)), acc))
    }
}

/// W3 rounds starting from Stage-A `sl-w` and `tw0`, computing site lists only for twins not already in `sl-w`.
/// When `k` hits 0, still populate `sl` for any twins newly picked in the final round so their call sites retarget.
// local
fn xa_air_wproof_w3_rounds_inc(sl: Val, sl_m: Val, fm: Val, dk: Val, tw: Val, k: Val, nm: Val) -> Val {
    let sl1 = xa_air_wproof_sl_add_twins(map_keys(tw), fm, nm, sl_m, sl);
    if (k <= 0) {
        cons(tw, sl1)
    } else {
        let sl_m1 = xa_air_wproof_sl_keys(sl1, HashMap::new());
        let em = xa_air_wproof_w3_cands(sl1, fm, tw, HashMap::new(), nm);
        let ntw = (if (em.len() == 0) { tw } else { xa_air_wproof_pick_twins(map_keys(em), em, fm, dk, tw) });
        if (ntw.len() == tw.len()) {
            cons(tw, sl1)
        } else {
            xa_air_wproof_w3_rounds_inc(sl1, sl_m1, fm, dk, ntw, al_wrap((k - 1)), nm)
        }
    }
}

/// Two-stage lazy certifier: finalizes only potential witness callers and struct-guard functions first, then only
/// candidate loop-kernel callees in `em`, reusing Stage-A `nm`, `sl-w`, and `tw0` if any twin survives trial.
// local
fn xa_air_wproof_certify_core(fns: Val, data_kinds: Val, keep_fin: Val) -> Val {
    let fm0 = xa_air_wproof_fn_map_u(fns, HashMap::new());
    let sfs_m = xa_air_wproof_struct_set(fns, HashMap::new());
    let has_st = (sfs_m.len() > 0);
    let sp = xa_air_wproof_stage_a_split(fns, fm0, sfs_m, has_st, None, None, None);
    let stg = nth(0, sp);
    let wcs = nth(1, sp);
    let sfs = nth(2, sp);
    if wcs.is_none() {
        cons(fns, data_kinds)
    } else {
        let fin_m0 = xa_air_wproof_final_h_map(stg, data_kinds, HashMap::new());
        let nm = if sfs.is_none() {
            HashMap::new()
        } else {
            xa_air_wproof_needs_map(xa_air_wproof_lookup_fns(sfs, fin_m0, None), HashMap::new())
        };
        let sl_w = xa_air_wproof_site_lists(xa_air_wproof_lookup_fns(wcs, fin_m0, None), fm0, nm, None);
        let em = xa_air_wproof_entry_facts(sl_w, HashMap::new());
        if (em.len() == 0) {
            cons(
                (if al_truthy(&(keep_fin)) { xa_air_wproof_merge_final(fns, fin_m0, None) } else { fns }),
                data_kinds
            )
        } else {
            let eks = xa_air_wproof_free_keys(map_keys(em), fm0, None);
            let pc = xa_air_wproof_pick_cands(eks, fm0, fin_m0, None);
            let fin_m1 = (if pc.is_none() { fin_m0 } else { xa_air_wproof_final_h_map(pc, data_kinds, fin_m0) });
            let tw0 = xa_air_wproof_pick_twins(eks, em, fin_m1, data_kinds, HashMap::new());
            if (tw0.len() == 0) {
                cons(
                    (if al_truthy(&(keep_fin)) { xa_air_wproof_merge_final(fns, fin_m1, None) } else { fns }),
                    data_kinds
                )
            } else {
                let rest = xa_air_wproof_unfinalized(fns, fin_m1, None);
                let fin_m2 = (if rest.is_none() { fin_m1 } else { xa_air_wproof_final_h_map(rest, data_kinds, fin_m1) });
                let fns1 = xa_air_wproof_merge_final(fns, fin_m2, None);
                let wr = xa_air_wproof_w3_rounds_inc(sl_w, xa_air_wproof_sl_keys(sl_w, HashMap::new()), fin_m2, data_kinds, tw0, 4, nm);
                let tw = head(wr);
                let sl = xa_air_wproof_sl_add_extra_shape(fns1, fin_m2, nm, tw, sfs_m, tail(wr));
                let sm = xa_air_wproof_all_sites(sl, fin_m2, tw, HashMap::new());
                let live = xa_air_wproof_live(map_keys(fin_m2), sm, HashMap::new());
                if (live.len() == 0) {
                    cons((if al_truthy(&(keep_fin)) { fns1 } else { fns }), data_kinds)
                } else {
                    let r = xa_air_wproof_assemble(fns1, tw, sm, live, None, HashMap::new());
                    cons(head(r), xa_sb_put(xa_air_wproof_tbl_key(), tail(r), data_kinds))
                }
            }
        }
    }
}

/// Module-wide certifier on final AIR-H, run before any chunk split, slice split or LPT partition: `(fns . data-kinds)`
/// with the live twins inserted and the certificate table under the reserved data-kinds key. A module without a
/// certifiable site, or whose analysis keeps no twin, comes back unchanged (byte identity).
pub fn xa_air_wproof_certify_fns(fns: Val, data_kinds: Val) -> Val {
    xa_air_wproof_certify_core(fns, data_kinds, None)
}

/// Optimizing-pipeline certifier: identical to xa-air-wproof-certify-fns, except when no twin survives it retains any
/// already-finalized `h-final` functions so the caller skips re-running `xa-air-opt-h-fn-dk` on them.
pub fn xa_air_wproof_certify_fns_opt(fns: Val, data_kinds: Val) -> Val {
    xa_air_wproof_certify_core(fns, data_kinds, true)
}

/// True for a W13-C claim fact the gate strips from parameters (`len-lin`, `shape`, the internal `cert` wrapper).
pub fn xa_air_wproof_claim_p(f: Val) -> Val {
    if pairp(f) {
        {
            let h = head(f).to_string();
            ((h == "len-lin") || ((h == "shape") || (h == "cert")))
        }
    } else {
        None
    }
}

/// True when some parameter of `ps` carries a claim fact.
pub fn xa_air_wproof_params_claim_p(ps: Val) -> Val {
    if ps.is_none() {
        None
    } else if al_truthy(&(xa_air_wproof_facts_claim_p(xa_air_v_param_facts(head(ps))))) {
        true
    } else {
        xa_air_wproof_params_claim_p(tail(ps))
    }
}

/// True when the fact list `fs` holds a claim fact.
pub fn xa_air_wproof_facts_claim_p(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if al_truthy(&(xa_air_wproof_claim_p(head(fs)))) {
        true
    } else {
        xa_air_wproof_facts_claim_p(tail(fs))
    }
}

/// Fact list `fs` without claim facts.
pub fn xa_air_wproof_strip_facts(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_air_wproof_claim_p(head(fs)))) {
        xa_air_wproof_strip_facts(tail(fs), acc)
    } else {
        xa_air_wproof_strip_facts(tail(fs), cons(head(fs), acc))
    }
}

/// Parameters `ps` (index `i` on) without claim facts, each `(I . canon)` of `efs` at its index added as a
/// `("cert" FACT)` wrapper named through the parameter list `all`.
pub fn xa_air_wproof_reparam(ps: Val, i: Val, efs: Val, all: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        let fs0 = xa_air_wproof_strip_facts(xa_air_v_param_facts(p), None);
        let fs = xa_air_wproof_cert_facts(efs, i, all, fs0);
        xa_air_wproof_reparam(tail(ps), al_wrap((i + 1)), efs, all, cons((if fs.is_none() { vec![nth(0, p), nth(1, p)] } else { vec![nth(0, p), nth(1, p), fs] }), acc))
    }
}

/// Fact list `fs` plus the `cert` wrapper of every entry fact of `efs` on parameter index `i`.
pub fn xa_air_wproof_cert_facts(efs: Val, i: Val, all: Val, fs: Val) -> Val {
    if efs.is_none() {
        fs
    } else if (head(head(efs)) == i) {
        xa_air_wproof_cert_facts(tail(efs), i, all, xa_append_fast(fs, vec![vec!["cert", xa_air_wproof_named_fact(tail(head(efs)), all)]]))
    } else {
        xa_air_wproof_cert_facts(tail(efs), i, all, fs)
    }
}

/// Attribute list `attrs` without the internal `h-final` marker.
pub fn xa_air_wproof_drop_final(attrs: Val, acc: Val) -> Val {
    if attrs.is_none() {
        reverse(acc)
    } else if (head(attrs).to_string() == "h-final") {
        xa_air_wproof_drop_final(tail(attrs), acc)
    } else {
        xa_air_wproof_drop_final(tail(attrs), cons(head(attrs), acc))
    }
}

/// `fn` with parameter claims removed (and `efs` seeded as `cert` facts on the function and block-0 parameters) and
/// without `h-final`; `fn` itself when nothing changes.
pub fn xa_air_wproof_reshape(fn_: Val, efs: Val) -> Val {
    let attrs = xa_air_fn_attrs(fn_);
    let hf = xa_air_v_has_attr_p(attrs, "h-final");
    let blocks = xa_air_fn_blocks(fn_);
    let b0 = (if (blocks.len() > 0) { blocks[0] } else { None });
    let cp = if pairp(efs) {
        true
    } else {
        al_or(
            xa_air_wproof_params_claim_p(xa_air_fn_params(fn_)),
            || (if (!b0.is_none()) { xa_air_wproof_params_claim_p(xa_air_blk_params(b0)) } else { None })
        )
    };
    if (!(al_truthy(&(hf)) || al_truthy(&(cp)))) {
        fn_
    } else {
        let ps = xa_air_fn_params(fn_);
        let nps = (if al_truthy(&(cp)) { xa_air_wproof_reparam(ps, 0, efs, ps, None) } else { ps });
        let nb0 = if ((!al_truthy(&(cp))) || b0.is_none()) {
            b0
        } else {
            xa_air_mk_blk(
                xa_air_blk_id(b0),
                xa_air_blk_name(b0),
                xa_air_wproof_reparam(xa_air_blk_params(b0), 0, efs, ps, None),
                xa_air_blk_insts(b0),
                xa_air_blk_term(b0),
                xa_air_blk_attrs(b0)
            )
        };
        let nblocks = (if al_eq(nb0, b0) { blocks } else { xa_air_wproof_vec_with(blocks, 0, nb0) });
        xa_air_mk_fn(
            xa_air_fn_name(fn_),
            nps,
            xa_air_fn_rets(fn_),
            xa_air_fn_effects(fn_),
            xa_air_fn_caps(fn_),
            nblocks,
            xa_air_fn_valtbl(fn_),
            xa_air_fn_valord(fn_),
            xa_air_fn_blkidx(fn_),
            xa_air_wproof_drop_final(attrs, None)
        )
    }
}

/// Parameters `ps` without W13-C claim facts (C-F2: no `cert`, `len-lin` or `shape` fact reaches AIR-L); `ps` itself
/// when none carries one.
pub fn xa_air_wproof_strip_ps(ps: Val) -> Val {
    if al_truthy(&(xa_air_wproof_params_claim_p(ps))) {
        xa_air_wproof_reparam(ps, 0, None, ps, None)
    } else {
        ps
    }
}

/// Raw H2L blocks `(name params insts term attrs)` with claim facts (C-F2) stripped from their parameters and from
/// their instructions' facts.
pub fn xa_air_wproof_strip_raw(blks: Val) -> Val {
    if al_truthy(&(xa_air_wproof_raw_claim_p(blks))) {
        xa_air_wproof_strip_raw_loop(blks, None)
    } else {
        blks
    }
}

/// True when a raw block of `blks` has a parameter or an instruction with a claim fact.
pub fn xa_air_wproof_raw_claim_p(blks: Val) -> Val {
    if blks.is_none() {
        None
    } else if (al_truthy(&(xa_air_wproof_params_claim_p(nth(1, head(blks))))) ||
        al_truthy(&(xa_air_wproof_insts_claim_p(nth(2, head(blks)))))) {
        true
    } else {
        xa_air_wproof_raw_claim_p(tail(blks))
    }
}

/// True when an instruction of the list `xs` carries a claim fact.
pub fn xa_air_wproof_insts_claim_p(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xa_air_wproof_facts_claim_p(xa_air_inst_facts(head(xs))))) {
        true
    } else {
        xa_air_wproof_insts_claim_p(tail(xs))
    }
}

/// Instruction list `xs` with claim facts removed from every instruction.
pub fn xa_air_wproof_strip_insts(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        let x = head(xs);
        xa_air_wproof_strip_insts(tail(xs), cons(
            if al_truthy(&(xa_air_wproof_facts_claim_p(xa_air_inst_facts(x)))) {
                xa_air_mk_inst(
                    xa_air_inst_dsts(x),
                    xa_air_inst_op(x),
                    xa_air_inst_args(x),
                    xa_air_wproof_strip_facts(xa_air_inst_facts(x), None),
                    xa_air_inst_src(x),
                    xa_air_inst_attrs(x)
                )
            } else {
                x
            },
            acc
        ))
    }
}

/// Strip loop of xa-air-wproof-strip-raw.
pub fn xa_air_wproof_strip_raw_loop(blks: Val, acc: Val) -> Val {
    if blks.is_none() {
        reverse(acc)
    } else {
        let b = head(blks);
        xa_air_wproof_strip_raw_loop(tail(blks), cons(
            vec![
                nth(0, b),
                xa_air_wproof_strip_ps(nth(1, b)),
                if al_truthy(&(xa_air_wproof_insts_claim_p(nth(2, b)))) {
                    xa_air_wproof_strip_insts(nth(2, b), None)
                } else {
                    nth(2, b)
                },
                nth(3, b),
                nth(4, b)
            ],
            acc
        ))
    }
}

/// Copy of vector `v` with slot `i` replaced by `x`.
pub fn xa_air_wproof_vec_with(v: Val, i: Val, x: Val) -> Val {
    xa_air_list_to_vec(xa_air_wproof_vec_with_loop(v, al_wrap((v.len() - 1)), i, x, None))
}

/// Slots `0..k` of `v` as a list, slot `i` replaced by `x`.
pub fn xa_air_wproof_vec_with_loop(v: Val, k: Val, i: Val, x: Val, acc: Val) -> Val {
    if (k < 0) {
        acc
    } else {
        xa_air_wproof_vec_with_loop(v, al_wrap((k - 1)), i, x, cons((if (k == i) { x } else { al_vec_ref(v, k) }), acc))
    }
}

/// True when a call or tailcall of `fn` names a twin of `tbl` or, with `bases`, a function the table gave a twin.
pub fn xa_air_wproof_refs_cert_p(fn_: Val, tbl: Val, bases: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    xa_air_wproof_refs_blks(blocks, 0, blocks.len(), tbl, bases)
}

/// Scan of blocks `b..nb-1` for `xa-air-wproof-refs-cert-p`.
pub fn xa_air_wproof_refs_blks(blocks: Val, b: Val, nb: Val, tbl: Val, bases: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let insts = xa_air_blk_insts(blk);
        al_or(
            if (!term.is_none()) {
                xa_air_wproof_cert_callee_p(xa_air_v_callee_name(xa_air_term_args(term)), tbl, bases)
            } else {
                None
            },
            || al_or(
                xa_air_wproof_refs_insts(insts, 0, insts.len(), tbl, bases),
                || xa_air_wproof_refs_blks(blocks, al_wrap((b + 1)), nb, tbl, bases)
            )
        )
    }
}

/// Scan of instructions `i..n-1` for `xa-air-wproof-refs-cert-p`.
pub fn xa_air_wproof_refs_insts(insts: Val, i: Val, n: Val, tbl: Val, bases: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let isv = vecp(ins);
        let o0 = (if al_truthy(&(isv)) { ins[2] } else { xa_air_inst_op(ins) });
        let o = (if stringp(o0) { o0 } else { o0.to_string() });
        if (((o == "call") || (o == "call.u")) &&
            al_truthy(&(xa_air_wproof_cert_callee_p(xa_air_v_callee_name((if al_truthy(&(isv)) { ins[3] } else { xa_air_inst_args(ins) })), tbl, bases)))) {
            true
        } else {
            xa_air_wproof_refs_insts(insts, al_wrap((i + 1)), n, tbl, bases)
        }
    }
}

/// True when callee name `cn` is a twin of the table `tbl` or, with `bases`, a base the table gave a twin. A user
/// function whose name merely looks like a worker (`__air_u_x`) is an ordinary table entry and neither.
pub fn xa_air_wproof_cert_callee_p(cn: Val, tbl: Val, bases: Val) -> Val {
    if ((!stringp(cn)) ||
        (bases.is_none() &&
            (!((cn.len() >= 8) && (al_at(cn, 0) == 95) && al_truthy(&(string_eq_at(cn, 0, "__air_u_"))))))) {
        None
    } else {
        let e = xa_sb_get_val(cn, tbl);
        if (!e.is_none()) {
            if al_eq(e[0], sym("twin")) {
                true
            } else {
                (if al_truthy(&(bases)) { (al_eq(e[0], sym("base")) && stringp(e[4])) } else { None })
            }
        } else {
            None
        }
    }
}

/// First step of the H2L funnel (xa-air-h2l-fn-with-data): with no certificate table every claim is inert and no site
/// is retargeted; with an entry whose pinned text differs from `fn`, or with no entry while `fn` calls a certified
/// function or a twin (or a body certified with no retargeted site now names a twin), compilation stops (`wproof: <fn>
/// changed after certification`); otherwise a twin gets its entry facts as `cert` facts and its certified struct
/// guards folded (xa-air-l-worker-drop-guards), and every certified site of `fn` is retargeted with its clause.
pub fn xa_air_wproof_gate(fn_: Val, data_map: Val) -> Val {
    let tbl = xa_air_wproof_tbl(data_map);
    if tbl.is_none() {
        xa_air_wproof_reshape(fn_, None)
    } else {
        let nm = xa_air_fn_name(fn_);
        let e = xa_sb_get_val(nm, tbl);
        if ((e.is_none() && al_truthy(&(xa_air_wproof_refs_cert_p(fn_, tbl, true)))) ||
            ((!e.is_none()) && stringp(e[1]) && (!(e[1] == xa_air_print_fn(fn_)))) ||
            ((!e.is_none()) &&
                al_eq(e[0], sym("seen")) &&
                al_truthy(&(xa_air_wproof_refs_cert_p(fn_, tbl, None))))) {
            panic!("{}", concat("wproof: ", concat(nm, " changed after certification")));
        } else if e.is_none() {
            xa_air_wproof_reshape(fn_, None)
        } else {
            let tw_p = al_eq(e[0], sym("twin"));
            let f0 = xa_air_wproof_reshape(fn_, (if al_truthy(&(tw_p)) { e[2] } else { None }));
            let f1 = (if al_truthy(&(tw_p)) { xa_air_l_worker_drop_guards(f0) } else { f0 });
            if e[3].is_none() {
                f1
            } else {
                xa_air_wproof_retarget_fn(f1, e[3])
            }
        }
    }
}

/// `fn` with every site of the retarget map `sm` calling its twin and carrying the `(wproof ID (ops ...) (wit ...))`
/// clause (an in-memory `wproof` attribute; no parser accepts it), and the function attribute `(wproof-calls T ...)`
/// naming those twins, so AIR-L revalidation knows which callees are workers.
pub fn xa_air_wproof_retarget_fn(fn_: Val, sm: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    xa_air_mk_fn(
        xa_air_fn_name(fn_),
        xa_air_fn_params(fn_),
        xa_air_fn_rets(fn_),
        xa_air_fn_effects(fn_),
        xa_air_fn_caps(fn_),
        xa_air_list_to_vec(xa_air_wproof_rt_blks(blocks, 0, blocks.len(), xa_air_fn_name(fn_), sm, None)),
        xa_air_fn_valtbl(fn_),
        xa_air_fn_valord(fn_),
        xa_air_fn_blkidx(fn_),
        cons(
            cons("wproof-calls", map_keys(xa_air_wproof_map_targets(map_keys(sm), sm, HashMap::new()))),
            xa_air_fn_attrs(fn_)
        )
    )
}

/// Retargeted copies of blocks `b..nb-1`.
pub fn xa_air_wproof_rt_blks(blocks: Val, b: Val, nb: Val, fname: Val, sm: Val, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let te = (if term.is_none() { None } else { sm.get(xa_air_wproof_site_key(b, -1)) });
        let nterm = if te.is_none() {
            term
        } else {
            xa_air_mk_term(
                xa_air_term_op(term),
                xa_air_wproof_rt_args(xa_air_term_args(term), te),
                xa_air_term_src(term),
                xa_append_fast(
                    xa_air_term_attrs(term),
                    vec![xa_air_wproof_clause(fname, xa_air_wproof_site_key(b, -1), xa_air_term_args(term), te)]
                )
            )
        };
        xa_air_wproof_rt_blks(blocks, al_wrap((b + 1)), nb, fname, sm, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_list_to_vec(xa_air_wproof_rt_insts(insts, 0, insts.len(), b, fname, sm, None)),
                nterm,
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

/// Retargeted copies of instructions `i..n-1` of block `b`.
pub fn xa_air_wproof_rt_insts(insts: Val, i: Val, n: Val, b: Val, fname: Val, sm: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let ins = al_vec_ref(insts, i);
        let k = xa_air_wproof_site_key(b, i);
        let se = sm.get(k);
        xa_air_wproof_rt_insts(insts, al_wrap((i + 1)), n, b, fname, sm, cons(
            if se.is_none() {
                ins
            } else {
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    xa_air_inst_op(ins),
                    xa_air_wproof_rt_args(xa_air_inst_args(ins), se),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_append_fast(
                        xa_air_inst_attrs(ins),
                        vec![xa_air_wproof_clause(fname, k, xa_air_inst_args(ins), se)]
                    )
                )
            },
            acc
        ))
    }
}

/// Call operands `args` with the callee replaced by the twin of site entry `se`.
pub fn xa_air_wproof_rt_args(args: Val, se: Val) -> Val {
    cons(vec![xa_air_v_op_tag(head(args)), head(se)], tail(args))
}

/// The `("wproof" (ID ("ops" V ...) ("wit" (I KIND FACT) ...)))` attribute of a retargeted site.
pub fn xa_air_wproof_clause(fname: Val, key: Val, args: Val, se: Val) -> Val {
    vec![
        "wproof",
        vec![
            concat(fname, concat("@", key)),
            cons("ops", xa_air_wproof_op_names(tail(args), None)),
            cons("wit", nth(1, se))
        ]
    ]
}

/// SSA names of the `var` operands of `args` (nil for any other operand).
pub fn xa_air_wproof_op_names(args: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        xa_air_wproof_op_names(tail(args), cons(
            if al_eq(xa_air_v_op_tag(head(args)), sym("var")) {
                xa_air_v_op_arg1(head(args))
            } else {
                None
            },
            acc
        ))
    }
}

/// `(C name)` peer terms of a named `len-lin` fact as a Pillar C term list over parameter names, starting from `ts`.
pub fn xa_air_wproof_seed_terms(xs: Val, ts: Val) -> Val {
    if al_eq(ts, sym("bad")) {
        sym("bad")
    } else if xs.is_none() {
        ts
    } else if (!(pairp(head(xs)) && numberp(nth(0, head(xs))) && stringp(nth(1, head(xs))))) {
        sym("bad")
    } else {
        xa_air_wproof_seed_terms(tail(xs), xa_air_lin_add_term(nth(1, head(xs)), (0 - nth(0, head(xs))), ts, None))
    }
}

/// H2L consumer of a certified entry fact (`(cert FACT)` on parameter `pn`): seeds the H2L-local Pillar C bound state
/// exactly as a true `h.num.eq` guard does (both differences through xa-air-lin-record-ge), and an exact length for a
/// peer-free fact; anything else leaves `ml` unchanged.
pub fn xa_air_wproof_seed_cert(pn: Val, f: Val, ml: Val) -> Val {
    if (!(pairp(f) && (head(f) == "len-lin") && pairp(tail(f)) && numberp(nth(1, f)) && stringp(pn))) {
        ml
    } else {
        let k = nth(1, f);
        let ts = xa_air_wproof_seed_terms(tail(tail(f)), vec![cons(pn, 1)]);
        let d1 = (if al_eq(ts, sym("bad")) { None } else { cons((0 - k), ts) });
        let d2 = (if d1.is_none() { None } else { xa_air_lin_sub(cons(0, None), d1, 0) });
        let ml1 = (if d2.is_none() { ml } else { xa_air_lin_record_ge(d2, xa_air_lin_record_ge(d1, ml)) });
        if (tail(tail(f)).is_none() && (k >= 0) && al_truthy(&(xa_air_lin_ok_p(k)))) {
            xa_air_h2l_vs_set_exact(pn, "gen", k, xa_air_h2l_vs_raise(pn, k, ml1))
        } else {
            ml1
        }
    }
}

/// Value paired with `k` in the association list `al`, else nil.
pub fn xa_air_wproof_assoc(k: Val, al: Val) -> Val {
    if al.is_none() {
        None
    } else if (head(head(al)) == k) {
        tail(head(al))
    } else {
        xa_air_wproof_assoc(k, tail(al))
    }
}

/// Record `len(p) >= len(q) + c` (`c >= 1`) under ` lin+:q` for the offset-aware bound of xa-air-wproof-lin-add-off.
pub fn xa_air_wproof_lin_put_off(p: Val, q: Val, c: Val, ml: Val) -> Val {
    if (p.is_none() || q.is_none() || (p == q) || (!al_truthy(&(xa_air_lin_ok_p(c)))) || (c < 1)) {
        ml
    } else {
        let k = concat(" lin+:", q);
        let cur = xa_sb_get_val(k, ml);
        let old = xa_air_wproof_assoc(p, cur);
        if ((numberp(old) && (old >= c)) || (xa_list_len(cur) >= 16)) {
            ml
        } else {
            xa_sb_put(k, cons(cons(p, c), cur), ml)
        }
    }
}

/// Offset-aware bound of `d = x + k` (`1 <= k <= 1024`, either operand order): for every `s` with `x < len(s)` and
/// every recorded `len(p) >= len(s) + c` with `c >= k`, record `d < len(p)`; the sum neither wraps nor goes negative.
pub fn xa_air_wproof_lin_add_off(op: Val, ins: Val, subst: Val, valtbl: Val, blocks: Val, ml: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let dsts = xa_air_inst_dsts(ins);
    if (!(((op == "h.fx.add") || (op == "h.add")) &&
        (xa_list_len(args) == 2) &&
        pairp(dsts) &&
        tail(dsts).is_none())) {
        ml
    } else {
        let kb = xa_air_h2l_bce_const(nth(1, args), valtbl, blocks);
        let k = (if kb.is_none() { xa_air_h2l_bce_const(nth(0, args), valtbl, blocks) } else { kb });
        let x = (if kb.is_none() { nth(1, args) } else { nth(0, args) });
        let xr = xa_air_h2l_vs_root(x, subst);
        let bs = (if xr.is_none() { None } else { xa_sb_get_val(concat("B|", xr), ml) });
        if (k.is_none() ||
            (k < 1) ||
            (k > 1024) ||
            bs.is_none() ||
            (xa_sb_get_val(concat("Z|", head(head(dsts))), ml)).is_none()) {
            ml
        } else {
            xa_air_wproof_off_ub(head(head(dsts)), k, bs, ml)
        }
    }
}

/// Record `d < len(p)` for each `len(p) >= len(s) + c` (`c >= k`) of every `s` of `bs`.
pub fn xa_air_wproof_off_ub(d: Val, k: Val, bs: Val, ml: Val) -> Val {
    if bs.is_none() {
        ml
    } else {
        xa_air_wproof_off_ub(d, k, tail(bs), xa_air_wproof_off_ub_one(d, k, xa_sb_get_val(concat(" lin+:", head(bs)), ml), ml))
    }
}

/// Record `d < len(p)` for each `(p . c)` of `ents` with `c >= k`.
pub fn xa_air_wproof_off_ub_one(d: Val, k: Val, ents: Val, ml: Val) -> Val {
    if ents.is_none() {
        ml
    } else if (tail(head(ents)) >= k) {
        xa_air_wproof_off_ub_one(d, k, tail(ents), xa_air_h2l_bce_add_ub(d, head(head(ents)), ml))
    } else {
        xa_air_wproof_off_ub_one(d, k, tail(ents), ml)
    }
}

/// Vector-family header subtags (plain vector and the packed families), whose count word sits at +3.
pub fn xa_air_wproof_vec_subtag_p(k: Val) -> Val {
    (
        numberp(k) &&
        ((k == 104) || ((k == 56) || ((k == 88) || ((k == 136) || ((k == 184) || (k == 248))))))
    )
}

/// Block-parameter definitions (name -> `(block . position)`) of blocks `b..nb-1` using in-place `!map`.
// !unique: acc: !map, -> !map
pub fn xa_air_wproof_l_pdefs(blocks: Val, b: Val, nb: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (b >= nb) {
        acc
    } else {
        xa_air_wproof_l_pdefs(blocks, al_wrap((b + 1)), nb, xa_air_wproof_l_pdef_ps(xa_air_blk_params(al_vec_ref(blocks, b)), b, 0, acc))
    }
}

/// Definitions of the parameters `ps` (position `j` on) of block `b`.
// !unique: acc: !map, -> !map
pub fn xa_air_wproof_l_pdef_ps(ps: Val, b: Val, j: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ps.is_none() {
        acc
    } else {
        xa_air_wproof_l_pdef_ps(tail(ps), b, al_wrap((j + 1)), map_put(acc, xa_air_v_param_name(head(ps)), cons(b, j)))
    }
}

/// Incoming edges (block name -> list of `(pred . args)`) of blocks `b..nb-1` using in-place `!map`.
// !unique: acc: !map, -> !map
pub fn xa_air_wproof_l_edges(blocks: Val, b: Val, nb: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (b >= nb) {
        acc
    } else {
        let term = xa_air_blk_term(al_vec_ref(blocks, b));
        xa_air_wproof_l_edges(blocks, al_wrap((b + 1)), nb, (if term.is_none() { acc } else { xa_air_wproof_l_edge_ops(xa_air_term_args(term), b, acc) }))
    }
}

/// Record the `blk-ref` operands of `ops` (switch arms included) as incoming edges from block `b`.
// !unique: acc: !map, -> !map
pub fn xa_air_wproof_l_edge_ops(ops: Val, b: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ops.is_none() {
        acc
    } else {
        let o = head(ops);
        if al_eq(xa_air_v_op_tag(o), sym("blk-ref")) {
            let k = nth(1, o);
            xa_air_wproof_l_edge_ops(tail(ops), b, map_put(acc, k, cons(cons(b, nth(2, o)), acc.get(k))))
        } else if (pairp(o) && al_eq(head(o), sym("sw-arm"))) {
            xa_air_wproof_l_edge_ops(cons(nth(2, o), tail(ops)), b, acc)
        } else {
            xa_air_wproof_l_edge_ops(tail(ops), b, acc)
        }
    }
}

/// AIR-L analysis record: as xa-air-wproof-h-info, with slot 4 holding `(pdefs . edges)` instead of a length map.
pub fn xa_air_wproof_l_info(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let cr = xa_air_opt_blks_pri(blocks, xa_air_fn_blkidx(fn_));
    let preds = nth(0, cr);
    let rpo = nth(1, cr);
    let sm = xa_air_wproof_succs_v(preds, 0, nb, xa_air_mk_vec_fill(nb, None));
    let dag_rnv = if (nb <= xa_air_opt_dense_cap()) {
        {
            let rnv = xa_air_opt_rpo_rank(rpo, nb);
            if al_truthy(&(xa_air_wproof_dag_p(sm, rnv, 0, nb))) {
                rnv
            } else {
                None
            }
        }
    } else {
        None
    };
    vec![
        fn_,
        blocks,
        xa_air_fn_valtbl(fn_),
        xa_air_wproof_subst_of(fn_),
        cons(
            xa_air_wproof_l_pdefs(blocks, 0, nb, HashMap::new()),
            xa_air_wproof_l_edges(blocks, 0, nb, HashMap::new())
        ),
        preds,
        rpo,
        nth(2, cr),
        -1,
        HashMap::new(),
        sm,
        dag_rnv
    ]
}

/// Copy of AIR-L analysis record `fi` whose context block (slot 8, where a value word is used) is `b`.
pub fn xa_air_wproof_fi_at(fi: Val, b: Val) -> Val {
    vec![
        fi[0],
        fi[1],
        fi[2],
        fi[3],
        fi[4],
        fi[5],
        fi[6],
        fi[7],
        b,
        fi[9],
        (if (fi.len() > 10) { fi[10] } else { None }),
        (if (fi.len() > 11) { fi[11] } else { None })
    ]
}

/// Copy of AIR-L analysis record `fi` with the worker set (slot 9) `ws`.
pub fn xa_air_wproof_fi_ws(fi: Val, ws: Val) -> Val {
    vec![
        fi[0],
        fi[1],
        fi[2],
        fi[3],
        fi[4],
        fi[5],
        fi[6],
        fi[7],
        fi[8],
        ws,
        (if (fi.len() > 10) { fi[10] } else { None }),
        (if (fi.len() > 11) { fi[11] } else { None })
    ]
}

/// True when the value `v` is a fixnum on entry to block `b`: some block on its dominator chain is entered only
/// through the true edge of `l.eq (l.and W 7) 0` where `W` is `v`'s value word (or an `l.or` of it with another word).
pub fn xa_air_wproof_l_tag0_p(fi: Val, v: Val, b: Val, steps: Val) -> Val {
    if ((!numberp(b)) || (b < 0) || (steps <= 0)) {
        None
    } else {
        let ps = fi[5].get(b);
        if (pairp(ps) &&
            tail(ps).is_none() &&
            al_truthy(&(xa_air_wproof_l_tag0_edge_p(fi, head(ps), b, v)))) {
            true
        } else if (b == 0) {
            None
        } else {
            let d = fi[7].get(b);
            if (d.is_none() || (d == b)) {
                None
            } else {
                xa_air_wproof_l_tag0_p(fi, v, d, al_wrap((steps - 1)))
            }
        }
    }
}

/// True when the edge `p -> b` is the true edge of a fixnum tag test of `v`'s value word.
pub fn xa_air_wproof_l_tag0_edge_p(fi: Val, p: Val, b: Val, v: Val) -> Val {
    let term = xa_air_blk_term(al_vec_ref(fi[1], p));
    let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
    let tr = if ((!term.is_none()) && (xa_air_term_op(term).to_string() == "br")) {
        xa_air_wproof_edge_truth(targs, xa_air_blk_name(al_vec_ref(fi[1], b)))
    } else {
        None
    };
    let c = (if al_eq(tr, true) { xa_air_wproof_l_def(fi, nth(0, targs)) } else { None });
    let ca = (if c.is_none() { None } else { xa_air_inst_args(c) });
    let a = if ((!c.is_none()) &&
            (xa_air_inst_op(c).to_string() == "l.eq") &&
            (xa_list_len(ca) == 2) &&
            al_truthy(&(xa_air_wproof_imm_p(nth(1, ca), 0)))) {
        xa_air_wproof_l_def(fi, nth(0, ca))
    } else {
        None
    };
    let w = if ((!a.is_none()) &&
            (xa_air_inst_op(a).to_string() == "l.and") &&
            al_truthy(&(xa_air_wproof_imm_p(nth(1, xa_air_inst_args(a)), 7)))) {
        xa_air_wproof_l_def(fi, nth(0, xa_air_inst_args(a)))
    } else {
        None
    };
    let vr = xa_air_h2l_vs_root(v, fi[3]);
    if w.is_none() {
        None
    } else if (xa_air_inst_op(w).to_string() == "l.val.bits") {
        (xa_air_h2l_vs_root(head(xa_air_inst_args(w)), fi[3]) == vr)
    } else if (xa_air_inst_op(w).to_string() == "l.or") {
        xa_air_wproof_l_bits_of_p(fi, xa_air_inst_args(w), vr)
    } else {
        None
    }
}

/// True when one of the operands `ops` is the value word of root `vr`.
pub fn xa_air_wproof_l_bits_of_p(fi: Val, ops: Val, vr: Val) -> Val {
    if ops.is_none() {
        None
    } else if al_truthy(&({
        let d = xa_air_wproof_l_def(fi, head(ops));
        (
            (!d.is_none()) &&
            (
                (xa_air_inst_op(d).to_string() == "l.val.bits") &&
                (xa_air_h2l_vs_root(head(xa_air_inst_args(d)), fi[3]) == vr)
            )
        )
    })) {
        true
    } else {
        xa_air_wproof_l_bits_of_p(fi, tail(ops), vr)
    }
}

/// Defining instruction of the root of AIR-L operand `op`, or nil (parameters, immediates).
pub fn xa_air_wproof_l_def(fi: Val, op: Val) -> Val {
    let r = xa_air_h2l_vs_root(op, fi[3]);
    if r.is_none() {
        None
    } else {
        xa_air_h2l_vs_def_inst(r, fi[2], fi[1])
    }
}

/// Call target of `call.rt` instruction `ins`, else nil.
pub fn xa_air_wproof_rt_name(ins: Val) -> Val {
    let args = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
    if ((!ins.is_none()) &&
        (xa_air_inst_op(ins).to_string() == "call.rt") &&
        pairp(args) &&
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
        xa_air_v_op_arg1(head(args)).to_string()
    } else {
        None
    }
}

/// True for an immediate operand `(i k)` with value `k`.
pub fn xa_air_wproof_imm_p(op: Val, k: Val) -> Val {
    (
        al_eq(xa_air_v_op_tag(op), sym("imm-i")) &&
        (numberp(xa_air_v_op_arg1(op)) && (xa_air_v_op_arg1(op) == k))
    )
}

/// Index of the block that defines root `r` of an AIR-L value, else -1.
pub fn xa_air_wproof_l_def_blk(fi: Val, r: Val) -> Val {
    let ve = xa_air_v_val_entry(r, fi[2]);
    let vb = (if pairp(ve) { nth(3, ve) } else { None });
    if numberp(vb) {
        vb
    } else {
        -1
    }
}

/// True when the value `x` is proven a vector-family object on entry to block `b`: some block on its dominator chain
/// is entered only through the true edge of `l.eq (l.and (l.load X -5) 248) SUB` with a vector subtag `SUB`.
pub fn xa_air_wproof_l_vec_p(fi: Val, x: Val, b: Val, steps: Val) -> Val {
    if ((b < 0) || (steps <= 0)) {
        None
    } else {
        let ps = fi[5].get(b);
        let hit = if pairp(ps) {
            (if tail(ps).is_none() { xa_air_wproof_l_subtag_edge_p(fi, head(ps), b, x) } else { None })
        } else {
            None
        };
        if al_truthy(&(hit)) {
            true
        } else if (b == 0) {
            None
        } else {
            let d = fi[7].get(b);
            if (d.is_none() || (d == b)) {
                None
            } else {
                xa_air_wproof_l_vec_p(fi, x, d, al_wrap((steps - 1)))
            }
        }
    }
}

/// True when root `x` carries a compiler-proven vector-family kind fact (a parameter or value fact H2L and the
/// closed-world analysis maintain; no AIR-L pass weakens it), so its count word at +3 is its length.
pub fn xa_air_wproof_l_vec_kind_p(fi: Val, x: Val) -> Val {
    let fs = xa_air_v_val_facts(x, fi[2]);
    al_or(
        xa_air_h2l_bce_mem_fact_p(vec!["kind", "vec"], fs),
        || al_or(
            xa_air_h2l_bce_mem_fact_p(vec!["kind", "f64-vec"], fs),
            || al_or(
                xa_air_h2l_bce_mem_fact_p(vec!["kind", "i64-vec"], fs),
                || al_or(
                    xa_air_h2l_bce_mem_fact_p(vec!["kind", "f32-vec"], fs),
                    || al_or(
                        xa_air_h2l_bce_mem_fact_p(vec!["kind", "i32-vec"], fs),
                        || xa_air_h2l_bce_mem_fact_p(vec!["kind", "u8-vec"], fs)
                    )
                )
            )
        )
    )
}

/// True when the edge `p -> b` is the true edge of a vector subtag test of `x`.
pub fn xa_air_wproof_l_subtag_edge_p(fi: Val, p: Val, b: Val, x: Val) -> Val {
    let term = xa_air_blk_term(al_vec_ref(fi[1], p));
    let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
    let tr = if ((!term.is_none()) && (xa_air_term_op(term).to_string() == "br")) {
        xa_air_wproof_edge_truth(targs, xa_air_blk_name(al_vec_ref(fi[1], b)))
    } else {
        None
    };
    let c = (if al_eq(tr, true) { xa_air_wproof_l_def(fi, nth(0, targs)) } else { None });
    let ca = (if c.is_none() { None } else { xa_air_inst_args(c) });
    let a = if ((!c.is_none()) &&
            (xa_air_inst_op(c).to_string() == "l.eq") &&
            (xa_list_len(ca) == 2) &&
            al_eq(xa_air_v_op_tag(nth(1, ca)), sym("imm-i")) &&
            al_truthy(&(xa_air_wproof_vec_subtag_p(xa_air_v_op_arg1(nth(1, ca)))))) {
        xa_air_wproof_l_def(fi, nth(0, ca))
    } else {
        None
    };
    let h = if ((!a.is_none()) &&
            (xa_air_inst_op(a).to_string() == "l.and") &&
            al_truthy(&(xa_air_wproof_imm_p(nth(1, xa_air_inst_args(a)), 248)))) {
        xa_air_wproof_l_def(fi, nth(0, xa_air_inst_args(a)))
    } else {
        None
    };
    if (!h.is_none()) {
        if (xa_air_inst_op(h).to_string() == "l.load") {
            if (xa_list_len(xa_air_inst_args(h)) == 3) {
                if al_truthy(&(xa_air_wproof_imm_p(nth(2, xa_air_inst_args(h)), -5))) {
                    (xa_air_h2l_vs_root(nth(1, xa_air_inst_args(h)), fi[3]) == x)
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

/// True when AIR-L value operand `op` is a fixnum by construction: a length routine result, an integer constant, an
/// `l.fix.word`, a value H2L tagged `fix`, or a join parameter every incoming argument of which is one of those.
pub fn xa_air_wproof_l_fix_p(fi: Val, op: Val) -> Val {
    let ins = xa_air_wproof_l_def(fi, op);
    let r = xa_air_h2l_vs_root(op, fi[3]);
    if (!ins.is_none()) {
        xa_air_wproof_l_fix_def_p(ins)
    } else {
        let pd = (if r.is_none() { None } else { xa_sb_get_val(r, head(fi[4])) });
        let eds = if pd.is_none() {
            None
        } else {
            xa_sb_get_val(xa_air_blk_name(al_vec_ref(fi[1], head(pd))), tail(fi[4]))
        };
        if pairp(eds) {
            (if (!(head(pd) == 0)) { xa_air_wproof_l_fix_eds_p(fi, eds, tail(pd)) } else { None })
        } else {
            None
        }
    }
}

/// True when argument `j` of every incoming edge of `eds` has a fixnum-producing definition.
pub fn xa_air_wproof_l_fix_eds_p(fi: Val, eds: Val, j: Val) -> Val {
    if eds.is_none() {
        true
    } else if al_truthy(&({
        let args = tail(head(eds));
        if (j < xa_list_len(args)) {
            {
                let d = xa_air_wproof_l_def(fi, nth(j, args));
                (if (!d.is_none()) { xa_air_wproof_l_fix_def_p(d) } else { None })
            }
        } else {
            None
        }
    })) {
        xa_air_wproof_l_fix_eds_p(fi, tail(eds), j)
    } else {
        None
    }
}

/// True when AIR-L instruction `ins` always defines a fixnum (see xa-air-wproof-l-fix-p).
pub fn xa_air_wproof_l_fix_def_p(ins: Val) -> Val {
    let o = xa_air_inst_op(ins).to_string();
    let cn = xa_air_wproof_rt_name(ins);
    if (o == "l.fix.word") {
        true
    } else {
        if ((o == "h.const") && al_eq(xa_air_v_op_tag(head(xa_air_inst_args(ins))), sym("imm-i"))) {
            true
        } else {
            al_or(
                if stringp(cn) {
                    (if (cn == "rt_b_len") { true } else { xa_air_h2l_vs_tlen_rt_p(cn) })
                } else {
                    None
                },
                || xa_air_v_has_fact_p(xa_air_inst_facts(ins), "fix")
            )
        }
    }
}

/// True when block `b` (where the result of the checked `l.{add,sub,mul}.ovf` instruction `ovf` is used) is dominated
/// by that operation's no-overflow (false) flag edge: some block on `b`'s dominator chain is entered only through it.
pub fn xa_air_wproof_l_noovf_p(fi: Val, ovf: Val, b: Val) -> Val {
    let fl = nth(1, xa_air_inst_dsts(ovf));
    (if pairp(fl) { xa_air_wproof_l_noovf_at(fi, head(fl), b, 64) } else { None })
}

/// Dominator walk of xa-air-wproof-l-noovf-p for flag name `flag` from block `b`.
pub fn xa_air_wproof_l_noovf_at(fi: Val, flag: Val, b: Val, steps: Val) -> Val {
    if ((!numberp(b)) || (b < 0) || (steps <= 0)) {
        None
    } else {
        let ps = fi[5].get(b);
        if (pairp(ps) &&
            tail(ps).is_none() &&
            al_truthy(&(xa_air_wproof_l_false_edge_p(fi, head(ps), b, flag)))) {
            true
        } else if (b == 0) {
            None
        } else {
            let d = fi[7].get(b);
            if (d.is_none() || (d == b)) {
                None
            } else {
                xa_air_wproof_l_noovf_at(fi, flag, d, al_wrap((steps - 1)))
            }
        }
    }
}

/// True when the edge `p -> b` is the false edge of a `br` on the variable `flag`.
pub fn xa_air_wproof_l_false_edge_p(fi: Val, p: Val, b: Val, flag: Val) -> Val {
    let term = xa_air_blk_term(al_vec_ref(fi[1], p));
    let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
    (
        (!term.is_none()) &&
        (
            (xa_air_term_op(term).to_string() == "br") &&
            (
                al_eq(xa_air_wproof_edge_truth(targs, xa_air_blk_name(al_vec_ref(fi[1], b))), sym("f")) &&
                (al_eq(xa_air_v_op_tag(nth(0, targs)), sym("var")) && (xa_air_v_op_arg1(nth(0, targs)) == flag))
            )
        )
    )
}

/// Linear sum `ea + s*eb` of two normal forms (`s` = 1 or -1), nil past the Pillar C bound.
pub fn xa_air_wproof_nf_add(ea: Val, eb: Val, s: Val) -> Val {
    if (ea.is_none() || eb.is_none()) {
        None
    } else if (s == 1) {
        xa_air_lin_sub(ea, xa_air_lin_sub(cons(0, None), eb, 0), 0)
    } else {
        xa_air_lin_sub(ea, eb, 0)
    }
}

/// Normal form `k * e`, nil past the bound.
pub fn xa_air_wproof_nf_scale(e: Val, k: Val, acc: Val) -> Val {
    if e.is_none() {
        None
    } else {
        xa_air_wproof_nf_scale_ts(tail(e), k, (k * head(e)), None)
    }
}

/// Scale loop of xa-air-wproof-nf-scale over terms `ts`.
pub fn xa_air_wproof_nf_scale_ts(ts: Val, k: Val, c0: Val, acc: Val) -> Val {
    if (!al_truthy(&(xa_air_lin_ok_p(c0)))) {
        None
    } else if ts.is_none() {
        cons(c0, reverse(acc))
    } else if (!(al_truthy(&(xa_air_lin_ok_p((k * tail(head(ts)))))))) {
        None
    } else {
        xa_air_wproof_nf_scale_ts(tail(ts), k, c0, cons(cons(head(head(ts)), (k * tail(head(ts)))), acc))
    }
}

/// Exact normal form of the AIR-L `val` operand `op` (a fixnum value over length roots), or nil; `fuel` bounds the
/// definition chain (joins evaluate every incoming argument and must agree).
pub fn xa_air_wproof_l_eval(fi: Val, op: Val, fuel: Val) -> Val {
    let r = xa_air_h2l_vs_root(op, fi[3]);
    let ins = (if (r.is_none() || (fuel <= 0)) { None } else { xa_air_h2l_vs_def_inst(r, fi[2], fi[1]) });
    let o = (if ins.is_none() { "" } else { xa_air_inst_op(ins).to_string() });
    let args = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
    let cn = xa_air_wproof_rt_name(ins);
    if (r.is_none() || (fuel <= 0)) {
        None
    } else if ins.is_none() {
        xa_air_wproof_l_eval_param(fi, r, fuel)
    } else if ((o == "h.const") &&
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) &&
        al_truthy(&(xa_air_lin_ok_p(xa_air_v_op_arg1(head(args)))))) {
        cons(xa_air_v_op_arg1(head(args)), None)
    } else if (stringp(cn) &&
        ((cn == "rt_b_len") || al_truthy(&(xa_air_h2l_vs_tlen_rt_p(cn)))) &&
        (xa_list_len(args) == 2)) {
        let x = xa_air_h2l_vs_root(nth(1, args), fi[3]);
        if x.is_none() {
            None
        } else {
            cons(0, vec![cons(x, 1)])
        }
    } else if (stringp(cn) && (xa_list_len(args) == 3) && ((cn == "rt_add2") || (cn == "rt_b_add"))) {
        xa_air_wproof_nf_add(xa_air_wproof_l_ev(fi, nth(1, args), fuel), xa_air_wproof_l_ev(fi, nth(2, args), fuel), 1)
    } else if (stringp(cn) && (xa_list_len(args) == 3) && ((cn == "rt_sub2") || (cn == "rt_b_sub"))) {
        xa_air_wproof_nf_add(xa_air_wproof_l_ev(fi, nth(1, args), fuel), xa_air_wproof_l_ev(fi, nth(2, args), fuel), -1)
    } else if (stringp(cn) && (xa_list_len(args) == 3) && ((cn == "rt_mul2") || (cn == "rt_b_mul"))) {
        xa_air_wproof_l_eval_mul(fi, nth(1, args), nth(2, args), fuel)
    } else if ((o == "h.refine") && pairp(args)) {
        xa_air_wproof_l_ev(fi, head(args), fuel)
    } else if (o == "l.fix.word") {
        let e = xa_air_wproof_l_ieval(xa_air_wproof_fi_at(fi, xa_air_wproof_l_def_blk(fi, r)), head(args), al_wrap((fuel - 1)));
        if (pairp(e) && (head(e) == 8)) {
            tail(e)
        } else {
            None
        }
    } else {
        None
    }
}

/// Sub-evaluation step of xa-air-wproof-l-eval with one unit of fuel spent (keeps the walk tail-call shaped).
pub fn xa_air_wproof_l_ev(fi: Val, op: Val, fuel: Val) -> Val {
    xa_air_wproof_l_eval(fi, op, al_wrap((fuel - 1)))
}

/// Sub-evaluation step of xa-air-wproof-l-ieval with one unit of fuel spent.
pub fn xa_air_wproof_l_iev(fi: Val, op: Val, fuel: Val) -> Val {
    xa_air_wproof_l_ieval(fi, op, al_wrap((fuel - 1)))
}

/// Normal form of a multiplication by an integer constant (either operand order), or nil.
pub fn xa_air_wproof_l_eval_mul(fi: Val, a: Val, b: Val, fuel: Val) -> Val {
    let ea = xa_air_wproof_l_eval(fi, a, al_wrap((fuel - 1)));
    let eb = xa_air_wproof_l_eval(fi, b, al_wrap((fuel - 1)));
    if (ea.is_none() || eb.is_none()) {
        None
    } else if tail(ea).is_none() {
        xa_air_wproof_nf_scale(eb, head(ea), None)
    } else if tail(eb).is_none() {
        xa_air_wproof_nf_scale(ea, head(eb), None)
    } else {
        None
    }
}

/// Normal form of block parameter `r`: every incoming edge's argument at its position evaluates to one equal form.
pub fn xa_air_wproof_l_eval_param(fi: Val, r: Val, fuel: Val) -> Val {
    let pd = xa_sb_get_val(r, head(fi[4]));
    let eds = if pd.is_none() {
        None
    } else {
        xa_sb_get_val(xa_air_blk_name(al_vec_ref(fi[1], head(pd))), tail(fi[4]))
    };
    if (eds.is_none() || (head(pd) == 0)) {
        None
    } else {
        xa_air_wproof_l_eval_eds(fi, eds, tail(pd), fuel, None, true)
    }
}

/// Common normal form of argument `j` over incoming edges `eds`, or nil when one differs or does not evaluate.
pub fn xa_air_wproof_l_eval_eds(fi: Val, eds: Val, j: Val, fuel: Val, acc: Val, first: Val) -> Val {
    if eds.is_none() {
        acc
    } else {
        let args = tail(head(eds));
        let e = if (j < xa_list_len(args)) {
            xa_air_wproof_l_eval(fi, nth(j, args), al_wrap((fuel - 1)))
        } else {
            None
        };
        if e.is_none() {
            None
        } else if (al_truthy(&(first)) || (e == acc)) {
            xa_air_wproof_l_eval_eds(fi, tail(eds), j, fuel, e, None)
        } else if al_truthy(&({
            let d = xa_air_lin_sub(e, acc, 0);
            (pairp(d) && ((head(d) == 0) && tail(d).is_none()))
        })) {
            xa_air_wproof_l_eval_eds(fi, tail(eds), j, fuel, acc, None)
        } else {
            None
        }
    }
}

/// `(scale . form)` of the raw AIR-L `i64` operand `op`, whose value is `scale * form` (scale 8 for fixnum value words,
/// 1 for raw counts), or nil. A checked `*.ovf` result counts only where its no-overflow edge dominates the context
/// block (slot 8), and `l.shl 3` only over a small form that cannot wrap.
pub fn xa_air_wproof_l_ieval(fi: Val, op: Val, fuel: Val) -> Val {
    let ins = (if (fuel <= 0) { None } else { xa_air_wproof_l_def(fi, op) });
    let o = (if ins.is_none() { "" } else { xa_air_inst_op(ins).to_string() });
    let args = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
    if ins.is_none() {
        None
    } else if (((o == "l.add.ovf") || (o == "l.sub.ovf") || (o == "l.mul.ovf")) &&
        (!(al_truthy(&(xa_air_wproof_l_noovf_p(fi, ins, fi[8])))))) {
        None
    } else if (o == "l.val.bits") {
        if (al_truthy(&(xa_air_wproof_l_fix_p(fi, head(args)))) ||
            al_truthy(&(xa_air_wproof_l_tag0_p(fi, head(args), fi[8], 64)))) {
            let e = xa_air_wproof_l_eval(fi, head(args), al_wrap((fuel - 1)));
            if e.is_none() {
                None
            } else {
                cons(8, e)
            }
        } else {
            None
        }
    } else if ((o == "l.load") &&
        (xa_list_len(args) == 3) &&
        al_truthy(&(xa_air_wproof_imm_p(nth(2, args), 3)))) {
        let x = xa_air_h2l_vs_root(nth(1, args), fi[3]);
        if ((!x.is_none()) &&
            (al_truthy(&(xa_air_wproof_l_vec_kind_p(fi, x))) ||
                al_truthy(&(xa_air_wproof_l_vec_p(fi, x, xa_air_wproof_l_def_blk(fi, head(head(xa_air_inst_dsts(ins)))), 64))))) {
            cons(1, cons(0, vec![cons(x, 1)]))
        } else {
            None
        }
    } else if ((o == "l.shl") && al_truthy(&(xa_air_wproof_imm_p(nth(1, args), 3)))) {
        let e = xa_air_wproof_l_iev(fi, head(args), fuel);
        if (pairp(e) && (head(e) == 1) && al_truthy(&(xa_air_wproof_small_nf_p(tail(e))))) {
            cons(8, tail(e))
        } else {
            None
        }
    } else if ((o == "l.sar") && al_truthy(&(xa_air_wproof_imm_p(nth(1, args), 3)))) {
        let e = xa_air_wproof_l_iev(fi, head(args), fuel);
        if (pairp(e) && (head(e) == 8)) {
            cons(1, tail(e))
        } else {
            None
        }
    } else if ((o == "l.add.ovf") || (o == "l.sub.ovf") || (o == "l.add")) {
        xa_air_wproof_l_ieval_add(fi, o, args, fuel)
    } else if (o == "l.mul.ovf") {
        xa_air_wproof_l_ieval_mul(fi, args, fuel)
    } else {
        None
    }
}

/// `(scale . form)` of an AIR-L integer add or subtract: both operands at one scale, or an immediate (either order for
/// an add) divisible by the scale; a wrapping `l.add` only over small length forms (no `i64` wrap is possible).
pub fn xa_air_wproof_l_ieval_add(fi: Val, o: Val, args0: Val, fuel: Val) -> Val {
    let args = if ((!(o == "l.sub.ovf")) && al_eq(xa_air_v_op_tag(nth(0, args0)), sym("imm-i"))) {
        vec![nth(1, args0), nth(0, args0)]
    } else {
        args0
    };
    let ea = xa_air_wproof_l_ieval(fi, nth(0, args), al_wrap((fuel - 1)));
    let b = nth(1, args);
    let eb = (if ea.is_none() { None } else { (if al_eq(xa_air_v_op_tag(b), sym("imm-i")) { {
        let m = xa_air_v_op_arg1(b);
        if (numberp(m) &&
            (al_mod(m, head(ea)) == 0) &&
            al_truthy(&(xa_air_lin_ok_p(al_wrap(al_div(m, head(ea))))))) {
            cons(head(ea), cons(al_wrap(al_div(m, head(ea))), None))
        } else {
            None
        }
    } } else { xa_air_wproof_l_ieval(fi, b, al_wrap((fuel - 1))) }) });
    let s = (if (o == "l.sub.ovf") { -1 } else { 1 });
    let sum_2 = if (eb.is_none() || (!(head(ea) == head(eb)))) {
        None
    } else {
        xa_air_wproof_nf_add(tail(ea), tail(eb), s)
    };
    if sum_2.is_none() {
        None
    } else if ((o == "l.add") && (!al_truthy(&(xa_air_wproof_small_nf_p(sum_2))))) {
        None
    } else {
        cons(head(ea), sum_2)
    }
}

/// `(scale . form)` of a checked AIR-L multiply by an immediate (either order): `m * scale * form`, at scale 8 when that
/// factor is a multiple of 8, else at scale 1.
pub fn xa_air_wproof_l_ieval_mul(fi: Val, args: Val, fuel: Val) -> Val {
    let a = nth(0, args);
    let b = nth(1, args);
    let imm_a = al_eq(xa_air_v_op_tag(a), sym("imm-i"));
    let m = (if al_truthy(&(imm_a)) { xa_air_v_op_arg1(a) } else { (if al_eq(xa_air_v_op_tag(b), sym("imm-i")) { xa_air_v_op_arg1(b) } else { None }) });
    let e = if numberp(m) {
        xa_air_wproof_l_iev(fi, (if al_truthy(&(imm_a)) { b } else { a }), fuel)
    } else {
        None
    };
    let f = (if e.is_none() { 0 } else { (m * head(e)) });
    if (e.is_none() || (!al_truthy(&(xa_air_lin_ok_p(f))))) {
        None
    } else if (al_mod(f, 8) == 0) {
        let x = xa_air_wproof_nf_scale(tail(e), al_wrap(al_div(f, 8)), None);
        if x.is_none() {
            None
        } else {
            cons(8, x)
        }
    } else {
        let x = xa_air_wproof_nf_scale(tail(e), f, None);
        if x.is_none() {
            None
        } else {
            cons(1, x)
        }
    }
}

/// True for a normal form whose raw `i64` sum of two or `l.shl 3` scaling cannot wrap: at most 4 terms, coefficient
/// magnitudes summing to at most 1024, and a Pillar C bounded constant (lengths stay below 2^48, value below 2^59).
pub fn xa_air_wproof_small_nf_p(e: Val) -> Val {
    if (xa_list_len(tail(e)) <= 4) {
        if al_truthy(&(xa_air_lin_ok_p(head(e)))) {
            (xa_air_wproof_small_ts_p(tail(e), 0) <= 1024)
        } else {
            None
        }
    } else {
        None
    }
}

/// Sum of the coefficient magnitudes of `ts` (from `acc`).
pub fn xa_air_wproof_small_ts_p(ts: Val, acc: Val) -> Val {
    if ts.is_none() {
        acc
    } else {
        xa_air_wproof_small_ts_p(tail(ts), (acc + (if (tail(head(ts)) < 0) { (0 - tail(head(ts))) } else { tail(head(ts)) })))
    }
}

/// Relations the AIR-L condition `c-op` having value `truth` establishes (the H2L lowering patterns of `h.num.eq`).
pub fn xa_air_wproof_l_cond_rels(fi: Val, c_op: Val, truth: Val) -> Val {
    let ins = xa_air_wproof_l_def(fi, c_op);
    let r = (if ins.is_none() { xa_air_h2l_vs_root(c_op, fi[3]) } else { None });
    if (ins.is_none() && stringp(r)) {
        xa_air_wproof_l_join_rels(fi, r, truth)
    } else {
        xa_air_wproof_l_cmp_rels(fi, ins, truth)
    }
}

/// Relations of a `b1` join parameter `r`: those every incoming argument establishes with value `truth`.
pub fn xa_air_wproof_l_join_rels(fi: Val, r: Val, truth: Val) -> Val {
    let pd = xa_sb_get_val(r, head(fi[4]));
    let eds = if pd.is_none() {
        None
    } else {
        xa_sb_get_val(xa_air_blk_name(al_vec_ref(fi[1], head(pd))), tail(fi[4]))
    };
    if eds.is_none() {
        None
    } else {
        xa_air_wproof_l_join_eds(fi, eds, tail(pd), truth, None, true)
    }
}

/// Intersection over incoming edges `eds` of the relations their argument `j` establishes.
pub fn xa_air_wproof_l_join_eds(fi: Val, eds: Val, j: Val, truth: Val, acc: Val, first: Val) -> Val {
    if eds.is_none() {
        acc
    } else {
        let args = tail(head(eds));
        let rs = if (j < xa_list_len(args)) {
            xa_air_wproof_l_cmp_rels(fi, xa_air_wproof_l_def(fi, nth(j, args)), truth)
        } else {
            None
        };
        if rs.is_none() {
            None
        } else {
            xa_air_wproof_l_join_eds(fi, tail(eds), j, truth, (if al_truthy(&(first)) { rs } else { xa_air_wproof_rels_and(acc, rs, None) }), None)
        }
    }
}

/// Relations of one AIR-L comparison instruction `ins` with value `truth`.
pub fn xa_air_wproof_l_cmp_rels(fi0: Val, ins: Val, truth: Val) -> Val {
    let fi = if ins.is_none() {
        fi0
    } else {
        xa_air_wproof_fi_at(fi0, xa_air_wproof_l_def_blk(fi0, head(head(xa_air_inst_dsts(ins)))))
    };
    let o = (if ins.is_none() { "" } else { xa_air_inst_op(ins).to_string() });
    let args = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
    let a = (if (xa_list_len(args) == 2) { xa_air_wproof_l_def(fi, nth(0, args)) } else { None });
    let b = (if (xa_list_len(args) == 2) { xa_air_wproof_l_def(fi, nth(1, args)) } else { None });
    if (!(xa_list_len(args) == 2)) {
        None
    } else if ((o == "l.eq") &&
        al_truthy(&(truth)) &&
        (!a.is_none()) &&
        (!b.is_none()) &&
        (xa_air_inst_op(a).to_string() == "l.val.bits") &&
        (xa_air_inst_op(b).to_string() == "l.val.bits")) {
        xa_air_wproof_l_diff_rel(xa_air_wproof_l_eval(fi, head(xa_air_inst_args(a)), 32), xa_air_wproof_l_eval(fi, head(xa_air_inst_args(b)), 32))
    } else if ((o == "l.eq") && al_truthy(&(truth))) {
        let ea = xa_air_wproof_l_ieval(fi, nth(0, args), 32);
        let eb = xa_air_wproof_l_ieval(fi, nth(1, args), 32);
        if (pairp(ea) && pairp(eb) && (head(ea) == head(eb))) {
            xa_air_wproof_l_diff_rel(tail(ea), tail(eb))
        } else {
            None
        }
    } else if ((((o == "l.ne") && al_truthy(&(truth))) || ((o == "l.eq") && (!al_truthy(&(truth))))) &&
        al_truthy(&(xa_air_wproof_imm_p(nth(1, args), 7))) &&
        (!a.is_none()) &&
        (xa_air_inst_op(a).to_string() == "l.val.bits")) {
        let q = xa_air_wproof_l_def(fi, head(xa_air_inst_args(a)));
        let qa = (if q.is_none() { None } else { xa_air_inst_args(q) });
        if ((xa_air_wproof_rt_name(q) == "rt_b_num_eq") && (xa_list_len(qa) == 3)) {
            xa_air_wproof_l_diff_rel(xa_air_wproof_l_eval(fi, nth(1, qa), 32), xa_air_wproof_l_eval(fi, nth(2, qa), 32))
        } else {
            None
        }
    } else {
        None
    }
}

/// `(list ea - eb)` when both forms exist and the difference has a length term, else nil.
pub fn xa_air_wproof_l_diff_rel(ea: Val, eb: Val) -> Val {
    let d = (if (ea.is_none() || eb.is_none()) { None } else { xa_air_lin_sub(ea, eb, 0) });
    if (pairp(d) && pairp(tail(d))) {
        vec![d]
    } else {
        None
    }
}

/// W1 relation of the AIR-L value `r` defined by a surviving `*-vec-make N fill` (`len(r) = eval(N)`), or by the
/// lowered `h.vec.new` (a plain vector `l.alloc` with subtag 104 whose count word holds `k`: `len(r) = k`), else nil.
pub fn xa_air_wproof_l_ctor_rel(fi: Val, r: Val) -> Val {
    let ins = xa_air_h2l_vs_def_inst(r, fi[2], fi[1]);
    let cn = xa_air_wproof_rt_name(ins);
    let args = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
    let k = if ((!ins.is_none()) && (xa_air_inst_op(ins).to_string() == "l.tag")) {
        xa_air_wproof_vec_count(xa_air_wproof_obj_atoms(fi, r))
    } else {
        None
    };
    if numberp(k) {
        cons((0 - k), vec![cons(r, 1)])
    } else if (stringp(cn) && al_truthy(&(xa_air_wproof_make_rt_p(cn))) && (xa_list_len(args) == 3)) {
        let en = xa_air_wproof_l_eval(fi, nth(1, args), 32);
        if en.is_none() {
            None
        } else {
            xa_air_lin_sub(cons(0, vec![cons(r, 1)]), en, 0)
        }
    } else {
        None
    }
}

/// `(t . clause)` of the `wproof` attribute in an instruction or terminator attribute list, else nil.
pub fn xa_air_wproof_clause_of(attrs: Val) -> Val {
    xa_air_v_get_attr(attrs, "wproof")
}

/// Attribute list `attrs` without its `wproof` clause.
pub fn xa_air_wproof_drop_clause(attrs: Val, acc: Val) -> Val {
    if attrs.is_none() {
        reverse(acc)
    } else if (pairp(head(attrs)) && (head(head(attrs)).to_string() == "wproof")) {
        xa_air_wproof_drop_clause(tail(attrs), acc)
    } else {
        xa_air_wproof_drop_clause(tail(attrs), cons(head(attrs), acc))
    }
}

/// Entry facts `(I . canon)` that the witness list `wits` (`(I KIND FACT)`) claims.
pub fn xa_air_wproof_wit_facts(wits: Val, acc: Val) -> Val {
    if wits.is_none() {
        reverse(acc)
    } else {
        let w = head(wits);
        if (pairp(w) && numberp(nth(0, w)) && pairp(tail(w)) && pairp(tail(tail(w))) && pairp(nth(2, w))) {
            xa_air_wproof_wit_facts(tail(wits), cons(cons(nth(0, w), nth(2, w)), acc))
        } else {
            xa_air_wproof_wit_facts(tail(wits), cons(sym("bad"), acc))
        }
    }
}

/// True when the site in block `b` (instruction `i`, -1 for the terminator) of the AIR-L function of record `fi`, with
/// call operands `args` and `wproof` clause `cl`, re-derives every claimed fact from the final AIR-L: W1/W2 relations
/// through xa-air-wproof-site-facts (a `shape` fact by containment of its atoms), and W3 only from the entry facts of a
/// `(wproof-body twin ...)` function whose parameters block 0 never rebinds and whose entry reaches the site kill-free.
pub fn xa_air_wproof_l_site_ok_p(fi: Val, b: Val, i: Val, args: Val, cl: Val, ins: Val) -> Val {
    let wits = (if (pairp(cl) && pairp(tail(cl)) && pairp(nth(2, cl))) { tail(nth(2, cl)) } else { None });
    let need = xa_air_wproof_wit_facts(wits, None);
    let fn_ = fi[0];
    if (need.is_none() || al_truthy(&(xa_air_wproof_fact_mem_p(sym("bad"), need)))) {
        None
    } else {
        let w12 = xa_air_wproof_site_facts(fi, b, i, args, ins, true);
        let gefs = xa_air_wproof_fit_facts(xa_air_wproof_twin_facts(fn_), fn_, None);
        let roots = (if gefs.is_none() { None } else { xa_air_wproof_arg_roots(args, fi[3], None) });
        let w3 = if (gefs.is_none() || (!(al_truthy(&(xa_air_wproof_kf_p(fi, HashMap::new(), 0, -1, b, i)))))) {
            None
        } else {
            xa_air_wproof_w3_facts(gefs, xa_air_fn_params(fn_), roots, xa_air_wproof_pos_map(roots, 0, HashMap::new()), None)
        };
        let have = xa_air_wproof_facts_union(w12, w3);
        xa_air_wproof_facts_sub_p(need, xa_air_wproof_facts_union(have, xa_air_wproof_shape_up(need, have, None)))
    }
}

/// Checked operands, callee and attributes of one AIR-L call site `(callee-op args attrs)`: unchanged when its clause
/// re-derives (operand names refreshed in `ops`), else demoted to the checked same-rep partner without a clause;
/// `strict` collects an error instead of demoting. Returns `(vec args attrs err)`.
pub fn xa_air_wproof_l_site(fi: Val, b: Val, i: Val, args: Val, attrs: Val, ins: Val, strict: Val) -> Val {
    let cn = xa_air_v_callee_name(args);
    let cl = xa_air_wproof_clause_of(attrs);
    let fname = xa_air_fn_name(fi[0]);
    let ok = (if pairp(cl) { xa_air_wproof_l_site_ok_p(fi, b, i, tail(args), tail(cl), ins) } else { None });
    let pt = xa_air_wproof_partner(cn);
    if al_truthy(&(ok)) {
        vec![
            args,
            xa_append_fast(
                xa_air_wproof_drop_clause(attrs, None),
                vec![
                    vec![
                        "wproof",
                        vec![head(tail(cl)), cons("ops", xa_air_wproof_op_names(tail(args), None)), nth(2, tail(cl))]
                    ]
                ]
            ),
            None
        ]
    } else if al_truthy(&(strict)) {
        vec![
            args,
            attrs,
            concat("[AIR verify] ", concat(fname, concat(": call of worker ", concat(cn, " without a valid (wproof ...) witness (C-U1/C-U2)"))))
        ]
    } else if pt.is_none() {
        panic!("{}", concat("wproof: no same-rep demotion target for ", fname));
    } else {
        vec![
            cons(vec![xa_air_v_op_tag(head(args)), pt], tail(args)),
            xa_air_wproof_drop_clause(attrs, None),
            None
        ]
    }
}

/// True when operands `args` of opcode `op` are a direct call of a worker in `ws` (the twins the gate retargeted this
/// function to, plus every module twin for the backstop); a merely worker-named user function is never a worker.
pub fn xa_air_wproof_worker_call_p(op: Val, args: Val, ws: Val) -> Val {
    if ((op == "call") || (op == "call.u") || (op == "tailcall") || (op == "tailcall.u")) {
        if pairp(args) {
            if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) {
                xa_sb_has_p(xa_air_v_callee_name(args), ws)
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

/// Worker set of function `fn`: the targets its `wproof-calls` attribute names, added to `acc`.
pub fn xa_air_wproof_fn_workers(fn_: Val, acc: Val) -> Val {
    xa_air_wproof_names_set(xa_air_wproof_calls_of(fn_), acc)
}

/// Names of the `wproof-calls` attribute of `fn`.
pub fn xa_air_wproof_calls_of(fn_: Val) -> Val {
    xa_air_wproof_attr_tail(xa_air_fn_attrs(fn_), "wproof-calls")
}

/// Tail (after the key) of the first list attribute `(key ...)` of `attrs`, else nil.
pub fn xa_air_wproof_attr_tail(attrs: Val, k: Val) -> Val {
    if attrs.is_none() {
        None
    } else if (pairp(head(attrs)) && (head(head(attrs)).to_string() == k)) {
        tail(head(attrs))
    } else {
        xa_air_wproof_attr_tail(tail(attrs), k)
    }
}

/// Set `acc` with every string of `xs` added.
pub fn xa_air_wproof_names_set(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_air_wproof_names_set(tail(xs), (if stringp(head(xs)) { xa_sb_put(head(xs), true, acc) } else { acc }))
    }
}

/// True when some instruction or terminator of `fn` calls a worker of `ws` or carries a `wproof` clause.
pub fn xa_air_wproof_l_has_sites_p(fn_: Val, ws: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    xa_air_wproof_l_has_blks(blocks, 0, blocks.len(), ws)
}

/// Scan of blocks `b..nb-1` for xa-air-wproof-l-has-sites-p.
pub fn xa_air_wproof_l_has_blks(blocks: Val, b: Val, nb: Val, ws: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let insts = xa_air_blk_insts(blk);
        al_or(
            if (!term.is_none()) {
                al_or(
                    xa_air_wproof_worker_call_p(xa_air_term_op(term).to_string(), xa_air_term_args(term), ws),
                    || pairp(xa_air_wproof_clause_of(xa_air_term_attrs(term)))
                )
            } else {
                None
            },
            || al_or(
                xa_air_wproof_l_has_insts(insts, 0, insts.len(), ws),
                || xa_air_wproof_l_has_blks(blocks, al_wrap((b + 1)), nb, ws)
            )
        )
    }
}

/// Scan of instructions `i..n-1` for xa-air-wproof-l-has-sites-p.
pub fn xa_air_wproof_l_has_insts(insts: Val, i: Val, n: Val, ws: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let ins = al_vec_ref(insts, i);
        al_or(
            xa_air_wproof_worker_call_p(xa_air_inst_op(ins).to_string(), xa_air_inst_args(ins), ws),
            || pairp(xa_air_wproof_clause_of(xa_air_inst_attrs(ins)))
        )
    })) {
        true
    } else {
        xa_air_wproof_l_has_insts(insts, al_wrap((i + 1)), n, ws)
    }
}

/// Checked copies of instructions `i..n-1` of block `b`: `(insts . errs)`.
pub fn xa_air_wproof_l_insts(fi: Val, insts: Val, i: Val, n: Val, b: Val, ins: Val, strict: Val, acc: Val, errs: Val) -> Val {
    if (i >= n) {
        cons(reverse(acc), errs)
    } else {
        let x = al_vec_ref(insts, i);
        let op = xa_air_inst_op(x).to_string();
        let args = xa_air_inst_args(x);
        let site = al_or(
            xa_air_wproof_worker_call_p(op, args, fi[9]),
            || pairp(xa_air_wproof_clause_of(xa_air_inst_attrs(x)))
        );
        let r = if al_truthy(&(site)) {
            xa_air_wproof_l_site(fi, b, i, args, xa_air_inst_attrs(x), ins, strict)
        } else {
            None
        };
        xa_air_wproof_l_insts(fi, insts, al_wrap((i + 1)), n, b, ins, strict, cons(
            if r.is_none() {
                x
            } else {
                xa_air_mk_inst(
                    xa_air_inst_dsts(x),
                    xa_air_inst_op(x),
                    r[0],
                    xa_air_inst_facts(x),
                    xa_air_inst_src(x),
                    r[1]
                )
            },
            acc
        ), (if ((!r.is_none()) && stringp(r[2])) { cons(r[2], errs) } else { errs }))
    }
}

/// Checked copies of blocks `b..nb-1`: `(blocks . errs)`.
pub fn xa_air_wproof_l_blks(fi: Val, b: Val, nb: Val, ins: Val, strict: Val, acc: Val, errs: Val) -> Val {
    if (b >= nb) {
        cons(reverse(acc), errs)
    } else {
        let blk = al_vec_ref(fi[1], b);
        let insts = xa_air_blk_insts(blk);
        let ir = xa_air_wproof_l_insts(fi, insts, 0, insts.len(), b, ins, strict, None, errs);
        let term = xa_air_blk_term(blk);
        let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
        let tsite = if (!term.is_none()) {
            al_or(
                xa_air_wproof_worker_call_p(top, xa_air_term_args(term), fi[9]),
                || pairp(xa_air_wproof_clause_of(xa_air_term_attrs(term)))
            )
        } else {
            None
        };
        let tr = if al_truthy(&(tsite)) {
            xa_air_wproof_l_site(fi, b, -1, xa_air_term_args(term), xa_air_term_attrs(term), ins, strict)
        } else {
            None
        };
        let nterm = if tr.is_none() {
            term
        } else {
            xa_air_mk_term(xa_air_term_op(term), tr[0], xa_air_term_src(term), tr[1])
        };
        xa_air_wproof_l_blks(fi, al_wrap((b + 1)), nb, ins, strict, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_list_to_vec(head(ir)),
                nterm,
                xa_air_blk_attrs(blk)
            ),
            acc
        ), (if ((!tr.is_none()) && stringp(tr[2])) { cons(tr[2], tail(ir)) } else { tail(ir) }))
    }
}

/// `(fn' . errs)` after re-deriving every `wproof` site of AIR-L function `fn` whose callee is in the worker set `ws`
/// or that carries a clause (demoting, or with `strict` reporting).
pub fn xa_air_wproof_l_run(fn_: Val, strict: Val, ws: Val) -> Val {
    if (!(al_truthy(&(xa_air_wproof_l_has_sites_p(fn_, ws))))) {
        cons(fn_, None)
    } else {
        let fi = xa_air_wproof_fi_ws(xa_air_wproof_l_info(fn_), ws);
        let ins = xa_air_wproof_rels_walk(fi, fi[6], true, HashMap::new());
        let r = xa_air_wproof_l_blks(fi, 0, fi[1].len(), ins, strict, None, None);
        cons(
            xa_air_mk_fn(
                xa_air_fn_name(fn_),
                xa_air_fn_params(fn_),
                xa_air_fn_rets(fn_),
                xa_air_fn_effects(fn_),
                xa_air_fn_caps(fn_),
                xa_air_list_to_vec(head(r)),
                xa_air_fn_valtbl(fn_),
                xa_air_fn_valord(fn_),
                xa_air_fn_blkidx(fn_),
                xa_air_fn_attrs(fn_)
            ),
            tail(r)
        )
    }
}

/// AIR-L revalidation, the last step of `xa-air-opt-l-fn`: a `wproof` site whose witness no longer re-derives is
/// demoted to its checked same-rep partner (`<name>` for `__air_u_<name>`); a function without sites is unchanged.
pub fn xa_air_wproof_l_check(lfn: Val) -> Val {
    head(xa_air_wproof_l_run(lfn, None, xa_air_wproof_fn_workers(lfn, HashMap::new())))
}

/// Symbol operands of `ops` naming a worker of `ws` outside the callee position (C-U2), as errors consed onto `acc`.
pub fn xa_air_wproof_u2_ops(ops: Val, fname: Val, ws: Val, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else {
        let o = head(ops);
        xa_air_wproof_u2_ops(tail(ops), fname, ws, if (pairp(o) &&
                (al_eq(head(o), sym("imm-sym")) || al_eq(head(o), sym("imm-str"))) &&
                al_truthy(&(xa_sb_has_p((nth(1, o)).to_string(), ws)))) {
            cons(
                concat("[AIR verify] ", concat(fname, concat(": worker ", concat((nth(1, o)).to_string(), " referenced outside a direct call (C-U2)")))),
                acc
            )
        } else {
            acc
        })
    }
}

/// C-U2 errors of blocks `b..nb-1`: a worker of `ws` named by any operand other than a direct call's callee.
pub fn xa_air_wproof_u2_blks(blocks: Val, b: Val, nb: Val, fname: Val, ws: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let a1 = if term.is_none() {
            acc
        } else {
            xa_air_wproof_u2_ops(if al_truthy(&(xa_air_wproof_worker_call_p(xa_air_term_op(term).to_string(), xa_air_term_args(term), ws))) {
                tail(xa_air_term_args(term))
            } else {
                xa_air_term_args(term)
            }, fname, ws, acc)
        };
        xa_air_wproof_u2_blks(blocks, al_wrap((b + 1)), nb, fname, ws, xa_air_wproof_u2_insts(xa_air_blk_insts(blk), 0, fname, ws, a1))
    }
}

/// C-U2 errors of instructions `i..`.
pub fn xa_air_wproof_u2_insts(insts: Val, i: Val, fname: Val, ws: Val, acc: Val) -> Val {
    if (i >= insts.len()) {
        acc
    } else {
        let x = al_vec_ref(insts, i);
        let args = xa_air_inst_args(x);
        xa_air_wproof_u2_insts(insts, al_wrap((i + 1)), fname, ws, xa_air_wproof_u2_ops(if al_truthy(&(xa_air_wproof_worker_call_p(xa_air_inst_op(x).to_string(), args, ws))) {
            tail(args)
        } else {
            args
        }, fname, ws, acc))
    }
}

/// Verifier backstop over a module's functions `fns` (C-U1, C-U2, C-F1..C-F3, C-N1) given the module's twins `tm`:
/// every call of a worker (a module twin or a target the function's `wproof-calls` names) must re-derive its `wproof`
/// clause (rejecting instead of demoting), no operand names a worker outside a direct call, and the claim facts obey
/// xa-air-wproof-fact-errs; errors are consed onto `errs`.
pub fn xa_air_wproof_verify_fns(fns: Val, tm: Val, errs: Val) -> Val {
    if fns.is_none() {
        errs
    } else {
        let fn_ = head(fns);
        let blocks = xa_air_fn_blocks(fn_);
        let fname = xa_air_fn_name(fn_).to_string();
        let ws = xa_air_wproof_fn_workers(fn_, tm);
        let e1 = if (vecp(blocks) && al_truthy(&(xa_air_wproof_l_has_sites_p(fn_, ws)))) {
            xa_append_fast(tail(xa_air_wproof_l_run(fn_, true, ws)), errs)
        } else {
            errs
        };
        let e2 = (if vecp(blocks) { xa_air_wproof_u2_blks(blocks, 0, blocks.len(), fname, ws, e1) } else { e1 });
        let e3 = if al_truthy(&(xa_air_wproof_cert_left_p(xa_air_fn_params(fn_)))) {
            cons(concat("[AIR verify] ", concat(fname, ": internal (cert ...) fact on a parameter (C-F2)")), e2)
        } else {
            e2
        };
        let e4 = (if vecp(blocks) { xa_air_wproof_fact_errs(fn_, fname, e3) } else { e3 });
        xa_air_wproof_verify_fns(tail(fns), tm, e4)
    }
}

/// Map of every twin of `fns` (name -> its `wproof-body` entry facts).
pub fn xa_air_wproof_twin_map(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let efs = xa_air_wproof_twin_facts(head(fns));
        xa_air_wproof_twin_map(tail(fns), (if efs.is_none() { acc } else { xa_sb_put(xa_air_fn_name(head(fns)), efs, acc) }))
    }
}

/// Errors for the sites among `ops`-carrying instructions `xs` (instructions or terminators as `(op args attrs)`)
/// whose clause facts differ from the entry list of the twin they enter (`tm`).
pub fn xa_air_wproof_xchk(xs: Val, tm: Val, fname: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let x = head(xs);
        let cl = xa_air_wproof_clause_of(nth(2, x));
        let cn = xa_air_v_callee_name(nth(1, x));
        let want = (if stringp(cn) { xa_sb_get_val(cn, tm) } else { None });
        let have = if (pairp(cl) && pairp(tail(cl)) && pairp(tail(tail(cl))) && pairp(nth(2, tail(cl)))) {
            xa_air_wproof_wit_facts(tail(nth(2, tail(cl))), None)
        } else {
            None
        };
        xa_air_wproof_xchk(tail(xs), tm, fname, if (pairp(cl) &&
                pairp(want) &&
                (!(al_truthy(&(xa_air_wproof_facts_sub_p(want, have))) &&
                    al_truthy(&(xa_air_wproof_facts_sub_p(have, want)))))) {
            cons(
                concat("[AIR verify] ", concat(fname, concat(": wproof site of ", concat(cn, " does not match its twin entry facts")))),
                acc
            )
        } else {
            acc
        })
    }
}

/// `(op args attrs)` triples of every instruction and terminator of blocks `b..nb-1`.
pub fn xa_air_wproof_triples(blocks: Val, b: Val, nb: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let a1 = if term.is_none() {
            acc
        } else {
            cons(vec![xa_air_term_op(term), xa_air_term_args(term), xa_air_term_attrs(term)], acc)
        };
        xa_air_wproof_triples(blocks, al_wrap((b + 1)), nb, xa_air_wproof_triples_insts(xa_air_blk_insts(blk), 0, a1))
    }
}

/// Triples of instructions `i..`.
pub fn xa_air_wproof_triples_insts(insts: Val, i: Val, acc: Val) -> Val {
    if (i >= insts.len()) {
        acc
    } else {
        let x = al_vec_ref(insts, i);
        xa_air_wproof_triples_insts(insts, al_wrap((i + 1)), cons(vec![xa_air_inst_op(x), xa_air_inst_args(x), xa_air_inst_attrs(x)], acc))
    }
}

/// Module backstop: xa-air-wproof-verify-fns over `fns`, plus every `wproof` site's facts against the entry list of the
/// twin it enters (a twin whose entry list claims a fact one of its sites does not witness is rejected).
pub fn xa_air_wproof_verify_mod(fns: Val, errs: Val) -> Val {
    let tm = xa_air_wproof_twin_map(fns, HashMap::new());
    xa_air_wproof_verify_xmod(fns, tm, xa_air_wproof_verify_fns(fns, tm, errs))
}

/// Cross-check loop of xa-air-wproof-verify-mod.
pub fn xa_air_wproof_verify_xmod(fns: Val, tm: Val, errs: Val) -> Val {
    if (fns.is_none() || (tm.len() == 0)) {
        errs
    } else {
        let blocks = xa_air_fn_blocks(head(fns));
        xa_air_wproof_verify_xmod(tail(fns), tm, if vecp(blocks) {
            xa_air_wproof_xchk(xa_air_wproof_triples(blocks, 0, blocks.len(), None), tm, xa_air_fn_name(head(fns)).to_string(), errs)
        } else {
            errs
        })
    }
}

/// True when a parameter of `ps` carries an internal `cert` wrapper.
pub fn xa_air_wproof_cert_left_p(ps: Val) -> Val {
    if ps.is_none() {
        None
    } else if al_truthy(&(xa_air_wproof_cert_in_p(xa_air_v_param_facts(head(ps))))) {
        true
    } else {
        xa_air_wproof_cert_left_p(tail(ps))
    }
}

/// True when the fact list `fs` holds a `cert` wrapper.
pub fn xa_air_wproof_cert_in_p(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if (pairp(head(fs)) && (head(head(fs)).to_string() == "cert")) {
        true
    } else {
        xa_air_wproof_cert_in_p(tail(fs))
    }
}

/// True when instruction `i` of `insts` cannot kill a witness whose operand chain holds the roots of `own`: a safe
/// instruction (xa-air-wproof-safe-inst-p), or a store into a still-unescaped fresh allocation outside that chain.
pub fn xa_air_wproof_kf_inst_p(fi: Val, own: Val, insts: Val, i: Val) -> Val {
    let ins = al_vec_ref(insts, i);
    let args = xa_air_inst_args(ins);
    let b = if ((xa_air_inst_op(ins).to_string() == "l.store") && pairp(args) && pairp(tail(args))) {
        xa_air_h2l_vs_root(nth(1, args), fi[3])
    } else {
        None
    };
    let ve = (if (b.is_none() || own.contains_key(b)) { None } else { xa_air_v_val_entry(b, fi[2]) });
    let d = (if pairp(ve) { xa_air_h2l_vs_def_inst(b, fi[2], fi[1]) } else { None });
    let o = (if d.is_none() { "" } else { xa_air_inst_op(d).to_string() });
    al_or(
        xa_air_wproof_safe_inst_p(ins),
        || if ((o == "l.alloc") || (o == "l.alloc.fill")) {
            if al_truthy(&(xa_air_wproof_dsts_have_p(xa_air_inst_dsts(d), b))) {
                if al_eq(xa_air_blk_insts(al_vec_ref(fi[1], nth(3, ve))), insts) {
                    if (nth(4, ve) < i) {
                        xa_air_wproof_noesc_p(fi, b, insts, al_wrap((nth(4, ve) + 1)), i)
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
}

/// True when instructions `k..i` of `insts` use the allocation `b` only as an `l.store` base: no tag, call, stored
/// value, address arithmetic or other alias of it exists yet, so a store into it cannot reach a witnessed value.
pub fn xa_air_wproof_noesc_p(fi: Val, b: Val, insts: Val, k: Val, i: Val) -> Val {
    let x = (if (k > i) { None } else { al_vec_ref(insts, k) });
    let as_ = (if x.is_none() { None } else { xa_air_inst_args(x) });
    let st = (
        (!x.is_none()) &&
        ((xa_air_inst_op(x).to_string() == "l.store") && (pairp(as_) && pairp(tail(as_))))
    );
    if x.is_none() {
        true
    } else if al_truthy(&(xa_air_wproof_esc_p((if al_truthy(&(st)) { cons(head(as_), tail(tail(as_))) } else { as_ }), b, fi[3]))) {
        None
    } else {
        xa_air_wproof_noesc_p(fi, b, insts, al_wrap((k + 1)), i)
    }
}

/// True when an operand of `ops` (nested lists included) is a variable whose root is `b`.
pub fn xa_air_wproof_esc_p(ops: Val, b: Val, subst: Val) -> Val {
    if (!pairp(ops)) {
        None
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) && (xa_air_h2l_vs_root(head(ops), subst) == b)) {
        true
    } else if (pairp(head(ops)) && (!(al_eq(xa_air_v_op_tag(head(ops)), sym("var"))))) {
        xa_air_wproof_esc_p(append(head(ops), tail(ops)), b, subst)
    } else {
        xa_air_wproof_esc_p(tail(ops), b, subst)
    }
}

/// True when instructions `i..n-1` of `insts` are kill-free for the chain `own`.
pub fn xa_air_wproof_kf_insts_p(fi: Val, own: Val, insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else if al_truthy(&(xa_air_wproof_kf_inst_p(fi, own, insts, i))) {
        xa_air_wproof_kf_insts_p(fi, own, insts, al_wrap((i + 1)), n)
    } else {
        None
    }
}

/// Adds block `x` as a successor of each predecessor in `ps` inside dense `!vec` `sm`.
// local
// !unique: sm: !vec, -> !vec
fn xa_air_wproof_succ_add_v(ps: Val, x: i64, sm: Vec<Val>) -> Vec<Val> {
    if ps.is_none() {
        sm
    } else {
        let p = head(ps);
        xa_air_wproof_succ_add_v(tail(ps), x, vec_set(sm, p, cons(x, al_vec_ref(sm, p))))
    }
}

/// Builds a dense successor vector (length `nb`) once from predecessor map `preds`.
// local
// !unique: sm: !vec, -> !vec
fn xa_air_wproof_succs_v(preds: Val, b: i64, nb: i64, sm: Vec<Val>) -> Vec<Val> {
    if (b >= nb) {
        sm
    } else {
        xa_air_wproof_succs_v(preds, al_wrap((b + 1)), nb, xa_air_wproof_succ_add_v(preds.get(b), b, sm))
    }
}

/// Dense `!i64-vec` forward reachability marking `seen` on push so each block enters `work` at most once.
// local
// !unique: seen: !i64-vec
fn xa_air_wproof_reach_v_push(ns: Val, work: Val, nbr: Vec<Val>, seen: Vec<i64>, acc: Val) -> Val {
    if pairp(ns) {
        let y = head(ns);
        if (al_vec_ref(seen, y) == 0) {
            xa_air_wproof_reach_v_push(tail(ns), cons(y, work), nbr, i64_vec_set(seen, y, 1), cons(y, acc))
        } else {
            xa_air_wproof_reach_v_push(tail(ns), work, nbr, seen, acc)
        }
    } else if work.is_none() {
        cons(seen, acc)
    } else {
        xa_air_wproof_reach_v_push(al_vec_ref(nbr, head(work)), tail(work), nbr, seen, acc)
    }
}

/// Dense `!i64-vec` forward reachability from `work` through neighbor vector `nbr`; returns `(seen-vec . visited-list)`.
// local
// !unique: seen: !i64-vec
fn xa_air_wproof_reach_v(work: Val, nbr: Vec<Val>, seen: Vec<i64>, acc: Val) -> Val {
    xa_air_wproof_reach_v_push(work, None, nbr, seen, acc)
}

/// Dense `!i64-vec` backward reachability marking `seen` on push through predecessor map `nbr`.
// local
// !unique: seen: !i64-vec, -> !i64-vec
fn xa_air_wproof_reach_m_push(ns: Val, work: Val, nbr: Val, seen: Vec<i64>) -> Vec<i64> {
    if pairp(ns) {
        let y = head(ns);
        if (al_vec_ref(seen, y) == 0) {
            xa_air_wproof_reach_m_push(tail(ns), cons(y, work), nbr, i64_vec_set(seen, y, 1))
        } else {
            xa_air_wproof_reach_m_push(tail(ns), work, nbr, seen)
        }
    } else if work.is_none() {
        seen
    } else {
        xa_air_wproof_reach_m_push(nbr.get(head(work)), tail(work), nbr, seen)
    }
}

/// Dense `!i64-vec` backward reachability from `work` through predecessor map `nbr`.
// local
// !unique: seen: !i64-vec, -> !i64-vec
fn xa_air_wproof_reach_m(work: Val, nbr: Val, seen: Vec<i64>) -> Vec<i64> {
    xa_air_wproof_reach_m_push(work, None, nbr, seen)
}

/// True when every block of `ks` that can also reach the target (dense `bk` vector) is kill-free as a whole.
// local
fn xa_air_wproof_mid_kf_v(fi: Val, own: Val, ks: Val, bk: Vec<i64>) -> Val {
    if ks.is_none() {
        true
    } else if ((!(al_vec_ref(bk, head(ks)) == 0)) &&
        al_truthy(&({
            let is = xa_air_blk_insts(al_vec_ref(fi[1], head(ks)));
            (!(al_truthy(&(xa_air_wproof_kf_insts_p(fi, own, is, 0, is.len())))))
        }))) {
        None
    } else {
        xa_air_wproof_mid_kf_v(fi, own, tail(ks), bk)
    }
}

/// True when no instruction that may kill a witness with chain `own` lies on any path from just after instruction `j`
/// of block `q` (-1: the block start) to just before instruction `upto` of block `p` (-1: its terminator); false when
/// no such path exists. Blocks on a path through a cycle are checked whole.
pub fn xa_air_wproof_kf_p(fi: Val, own: Val, q: Val, j: Val, p: Val, upto: Val) -> Val {
    let blocks = fi[1];
    let nb = blocks.len();
    let qis = xa_air_blk_insts(al_vec_ref(blocks, q));
    let pis = xa_air_blk_insts(al_vec_ref(blocks, p));
    let pn = (if (upto < 0) { pis.len() } else { upto });
    let direct = ((q == p) && (j < pn));
    if (al_truthy(&(direct)) &&
        (!(al_truthy(&(xa_air_wproof_kf_insts_p(fi, own, qis, al_wrap((j + 1)), pn)))))) {
        None
    } else {
        let dr = (if (fi.len() > 11) { fi[11] } else { None });
        if ((!dr.is_none()) && (al_vec_ref(dr, q) >= 0) && (al_vec_ref(dr, q) >= al_vec_ref(dr, p))) {
            direct
        } else {
            let sm = if ((fi.len() > 10) && vecp(fi[10])) {
                fi[10]
            } else {
                xa_air_wproof_succs_v(fi[5], 0, nb, xa_air_mk_vec_fill(nb, None))
            };
            let qsuccs = al_vec_ref(sm, q);
            if qsuccs.is_none() {
                direct
            } else {
                let fwr = xa_air_wproof_reach_v(qsuccs, sm, vec![0; (nb) as usize], None);
                let around = (!(al_vec_ref(head(fwr), p) == 0));
                if (!al_truthy(&(around))) {
                    direct
                } else {
                    if al_truthy(&(xa_air_wproof_kf_insts_p(fi, own, qis, al_wrap((j + 1)), qis.len()))) {
                        if al_truthy(&(xa_air_wproof_kf_insts_p(fi, own, pis, 0, pn))) {
                            xa_air_wproof_mid_kf_v(fi, own, tail(fwr), xa_air_wproof_reach_m(fi[5].get(p), fi[5], vec![0; (nb) as usize]))
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                }
            }
        }
    }
}

/// `(positions . own)` of the witness origins in the operand chains of `ops`: the `(b . i)` of every defining
/// non-`h.const` instruction (through refine/check substitution, operands and AIR-L join arguments), `own` the roots
/// seen; `l.tag X 5` owns `X` without walking its construction stores. 'bad past `fuel` or for an unknown position.
pub fn xa_air_wproof_anchors(fi: Val, lvl: Val, ops: Val, fuel: Val, own: Val, acc: Val) -> Val {
    if ops.is_none() {
        cons(acc, own)
    } else if (fuel <= 0) {
        sym("bad")
    } else {
        let r = if al_eq(xa_air_v_op_tag(head(ops)), sym("var")) {
            xa_air_h2l_vs_root(head(ops), fi[3])
        } else {
            None
        };
        if (r.is_none() || own.contains_key(r)) {
            xa_air_wproof_anchors(fi, lvl, tail(ops), fuel, own, acc)
        } else {
            let ins = xa_air_h2l_vs_def_inst(r, fi[2], fi[1]);
            let o = (if ins.is_none() { "" } else { xa_air_inst_op(ins).to_string() });
            let pos = (if (ins.is_none() || (o == "h.const")) { None } else { xa_air_wproof_def_pos(fi, r) });
            let tag_x = (if (o == "l.tag") { xa_air_h2l_vs_root(head(xa_air_inst_args(ins)), fi[3]) } else { None });
            let more = (if stringp(tag_x) { None } else { (if (!ins.is_none()) { xa_air_inst_args(ins) } else { (if al_truthy(&(lvl)) { xa_air_wproof_join_args(fi, r) } else { None }) }) });
            if ((!ins.is_none()) && (!(o == "h.const")) && pos.is_none()) {
                sym("bad")
            } else {
                xa_air_wproof_anchors(fi, lvl, xa_append_fast(more, tail(ops)), al_wrap((fuel - 1)), map_put((if stringp(tag_x) { map_put(own, tag_x, true) } else { own }), r, true), (if pos.is_none() { acc } else { cons(pos, acc) }))
            }
        }
    }
}

/// Incoming arguments of AIR-L join parameter `r` over every edge (none for an entry or unknown parameter).
pub fn xa_air_wproof_join_args(fi: Val, r: Val) -> Val {
    let pd = xa_sb_get_val(r, head(fi[4]));
    let eds = if (pd.is_none() || (head(pd) == 0)) {
        None
    } else {
        xa_sb_get_val(xa_air_blk_name(al_vec_ref(fi[1], head(pd))), tail(fi[4]))
    };
    xa_air_wproof_nth_args(eds, tail(pd), None)
}

/// Argument `j` of each edge `(pred . args)` of `eds`.
pub fn xa_air_wproof_nth_args(eds: Val, j: Val, acc: Val) -> Val {
    if eds.is_none() {
        acc
    } else if (j < xa_list_len(tail(head(eds)))) {
        xa_air_wproof_nth_args(tail(eds), j, cons(nth(j, tail(head(eds))), acc))
    } else {
        xa_air_wproof_nth_args(tail(eds), j, acc)
    }
}

/// `(b . i)` of the instruction defining root `r`, else nil (O(1) via `valtbl` index with scan fallback).
pub fn xa_air_wproof_def_pos(fi: Val, r: Val) -> Val {
    let ve = xa_air_v_val_entry(r, fi[2]);
    let blocks = fi[1];
    let b = (if (pairp(ve) && numberp(nth(3, ve))) { nth(3, ve) } else { -1 });
    if ((b < 0) || (b >= blocks.len())) {
        None
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        let vi = (if pairp(ve) { nth(3, (if pairp(ve) { tail(ve) } else { None })) } else { None });
        if (numberp(vi) &&
            (vi >= 0) &&
            (vi < insts.len()) &&
            al_truthy(&(xa_air_wproof_dsts_have_p(xa_air_inst_dsts(al_vec_ref(insts, vi)), r)))) {
            cons(b, vi)
        } else {
            let i = xa_air_wproof_dst_idx(insts, 0, r);
            if (i < 0) {
                None
            } else {
                cons(b, i)
            }
        }
    }
}

/// Index of the instruction of `insts` (from `i`) that defines `r`, else -1.
pub fn xa_air_wproof_dst_idx(insts: Val, i: Val, r: Val) -> Val {
    if (i >= insts.len()) {
        -1
    } else if al_truthy(&(xa_air_wproof_dsts_have_p(xa_air_inst_dsts(al_vec_ref(insts, i)), r))) {
        i
    } else {
        xa_air_wproof_dst_idx(insts, al_wrap((i + 1)), r)
    }
}

/// True when the destination list `ds` names `r`.
pub fn xa_air_wproof_dsts_have_p(ds: Val, r: Val) -> Val {
    if ds.is_none() {
        None
    } else if (pairp(head(ds)) && (head(head(ds)) == r)) {
        true
    } else {
        xa_air_wproof_dsts_have_p(tail(ds), r)
    }
}

/// True when every witness origin of the operand chains of `ops` reaches the point before instruction `i` of block `b`
/// (-1: its terminator) along kill-free paths only.
pub fn xa_air_wproof_ops_kf_p(fi: Val, lvl: Val, ops: Val, b: Val, i: Val) -> Val {
    let a = xa_air_wproof_anchors(fi, lvl, ops, 64, HashMap::new(), None);
    if (!(al_eq(a, sym("bad")))) {
        xa_air_wproof_poss_kf_p(fi, tail(a), head(a), b, i)
    } else {
        None
    }
}

/// True when each origin `(q . j)` of `as` reaches the target kill-free.
pub fn xa_air_wproof_poss_kf_p(fi: Val, own: Val, as_: Val, b: Val, i: Val) -> Val {
    if as_.is_none() {
        true
    } else if al_truthy(&(xa_air_wproof_kf_p(fi, own, head(head(as_)), tail(head(as_)), b, i))) {
        xa_air_wproof_poss_kf_p(fi, own, tail(as_), b, i)
    } else {
        None
    }
}

/// True for a canonical `shape` fact (the other canonical facts are `len-lin` forms `(K . terms)`).
pub fn xa_air_wproof_shape_p(cn: Val) -> Val {
    (pairp(cn) && (head(cn) == "shape"))
}

/// True when one fact `(I . canon)` of `fs` is a `shape` fact.
pub fn xa_air_wproof_any_shape_p(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if al_truthy(&(xa_air_wproof_shape_p(tail(head(fs))))) {
        true
    } else {
        xa_air_wproof_any_shape_p(tail(fs))
    }
}

/// Facts of `fs` without the raw `("shape" "*" ...)` site atom sets.
pub fn xa_air_wproof_cooked(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else if (al_truthy(&(xa_air_wproof_shape_p(tail(head(fs))))) && (nth(1, tail(head(fs))) == "*")) {
        xa_air_wproof_cooked(tail(fs), acc)
    } else {
        xa_air_wproof_cooked(tail(fs), cons(head(fs), acc))
    }
}

/// Atom `"w:O:K:V"` of the word at tagged offset `o`.
pub fn xa_air_wproof_w_atom(o: Val, k: Val, v: Val) -> Val {
    concat("w:", concat(o.to_string(), concat(":", concat(k, concat(":", v)))))
}

/// Struct symbol a constant operand names (`h.const (sym S)`, through `l.val.bits` on AIR-L), else nil.
pub fn xa_air_wproof_sym_of(fi: Val, op: Val) -> Val {
    let d = (if al_eq(xa_air_v_op_tag(op), sym("var")) { xa_air_wproof_l_def(fi, op) } else { None });
    let o = (if d.is_none() { "" } else { xa_air_inst_op(d).to_string() });
    let a = (if d.is_none() { None } else { head(xa_air_inst_args(d)) });
    if ((o == "h.const") && al_eq(xa_air_v_op_tag(a), sym("imm-sym"))) {
        xa_air_v_op_arg1(a).to_string()
    } else if (o == "l.val.bits") {
        xa_air_wproof_sym_of(fi, a)
    } else {
        None
    }
}

/// Integer a constant operand names (an immediate or `h.const (i K)`), else nil.
pub fn xa_air_wproof_int_of(fi: Val, op: Val) -> Val {
    let d = (if al_eq(xa_air_v_op_tag(op), sym("var")) { xa_air_wproof_l_def(fi, op) } else { None });
    let a = if ((!d.is_none()) && (xa_air_inst_op(d).to_string() == "h.const")) {
        head(xa_air_inst_args(d))
    } else {
        op
    };
    if (al_eq(xa_air_v_op_tag(a), sym("imm-i")) && numberp(xa_air_v_op_arg1(a))) {
        xa_air_v_op_arg1(a)
    } else {
        None
    }
}

/// Layout atoms the constructor of root `r` establishes: an AIR-H `h.vec.new` (a struct is a vector whose slot 0 is its
/// symbol) or a fresh `l.alloc` that `l.tag X 5` tags, with its header word and the constant words stored into it
/// before tagging; nil otherwise.
pub fn xa_air_wproof_obj_atoms(fi: Val, r: Val) -> Val {
    let ins = xa_air_h2l_vs_def_inst(r, fi[2], fi[1]);
    let o = (if ins.is_none() { "" } else { xa_air_inst_op(ins).to_string() });
    let args = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
    if (o == "h.vec.new") {
        let s = (if pairp(args) { xa_air_wproof_sym_of(fi, head(args)) } else { None });
        cons(
            "tag5",
            cons(
                "sub:104",
                cons(
                    xa_air_wproof_w_atom(3, "i", xa_list_len(args).to_string()),
                    (if stringp(s) { vec![xa_air_wproof_w_atom(11, "s", s)] } else { None })
                )
            )
        )
    } else if ((o == "l.tag") &&
        (xa_list_len(args) == 2) &&
        al_truthy(&(xa_air_wproof_imm_p(nth(1, args), 5)))) {
        xa_air_wproof_alloc_atoms(fi, r, head(args))
    } else {
        None
    }
}

/// Atoms of the tagged allocation `xop` that `l.tag` defines as `r`: the `l.alloc (i SIZE) (i HDR)` in the same block
/// and every store into it between the allocation and the tag; nil when the pointer escapes before the tag.
pub fn xa_air_wproof_alloc_atoms(fi: Val, r: Val, xop: Val) -> Val {
    let x = (if al_eq(xa_air_v_op_tag(xop), sym("var")) { xa_air_v_op_arg1(xop) } else { None });
    let ap = (if x.is_none() { None } else { xa_air_wproof_def_pos(fi, x) });
    let tp = xa_air_wproof_def_pos(fi, r);
    let insts = (if ap.is_none() { None } else { xa_air_blk_insts(al_vec_ref(fi[1], head(ap))) });
    let a = (if ap.is_none() { None } else { al_vec_ref(insts, tail(ap)) });
    let aa = (if a.is_none() { None } else { xa_air_inst_args(a) });
    if (a.is_none() ||
        tp.is_none() ||
        (!(head(ap) == head(tp))) ||
        (!(xa_air_inst_op(a).to_string() == "l.alloc")) ||
        (!(xa_list_len(aa) == 2)) ||
        (!(al_eq(xa_air_v_op_tag(nth(1, aa)), sym("imm-i"))))) {
        None
    } else {
        let h = xa_air_v_op_arg1(nth(1, aa));
        xa_air_wproof_store_atoms(fi, insts, al_wrap((tail(ap) + 1)), tail(tp), x, vec!["tag5", concat("sub:", (h & 248).to_string()), concat("hsz:", (h >> 8).to_string())])
    }
}

/// Atoms `acc` updated by the instructions `i..n-1` before the tag of allocation `x`: a constant store at a fixed
/// offset sets that word's atom, any other store there clears it, and any other use of `x` (an escape) gives nil.
pub fn xa_air_wproof_store_atoms(fi: Val, insts: Val, i: Val, n: Val, x: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        let args = xa_air_inst_args(ins);
        let st = (
            (xa_air_inst_op(ins).to_string() == "l.store") &&
            (
                (xa_list_len(args) == 4) &&
                (al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) && (xa_air_v_op_arg1(nth(1, args)) == x))
            )
        );
        if (al_truthy(&(st)) && al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i"))) {
            let o = al_wrap((xa_air_v_op_arg1(nth(2, args)) - 5));
            let kept = xa_air_wproof_drop_pfx(acc, concat("w:", concat(o.to_string(), ":")), None);
            let iv = xa_air_wproof_int_of(fi, nth(3, args));
            let sv = xa_air_wproof_sym_of(fi, nth(3, args));
            let at = (if (numberp(iv) && al_eq(xa_air_v_op_tag(nth(3, args)), sym("imm-i"))) { xa_air_wproof_w_atom(o, "i", iv.to_string()) } else { (if stringp(sv) { xa_air_wproof_w_atom(o, "s", sv) } else { None }) });
            xa_air_wproof_store_atoms(fi, insts, al_wrap((i + 1)), n, x, (if at.is_none() { kept } else { cons(at, kept) }))
        } else if al_truthy(&(xa_air_wproof_uses_p(args, x))) {
            None
        } else {
            xa_air_wproof_store_atoms(fi, insts, al_wrap((i + 1)), n, x, acc)
        }
    }
}

/// Atoms of `as` that do not start with `pfx`.
pub fn xa_air_wproof_drop_pfx(as_: Val, pfx: Val, acc: Val) -> Val {
    if as_.is_none() {
        reverse(acc)
    } else if al_truthy(&(string_eq_at(head(as_), 0, pfx))) {
        xa_air_wproof_drop_pfx(tail(as_), pfx, acc)
    } else {
        xa_air_wproof_drop_pfx(tail(as_), pfx, cons(head(as_), acc))
    }
}

/// True when an operand of `args` is the variable `x`.
pub fn xa_air_wproof_uses_p(args: Val, x: Val) -> Val {
    if args.is_none() {
        None
    } else if (al_eq(xa_air_v_op_tag(head(args)), sym("var")) && (xa_air_v_op_arg1(head(args)) == x)) {
        true
    } else {
        xa_air_wproof_uses_p(tail(args), x)
    }
}

/// Element count `k` of a plain vector whose atoms `as` hold subtag 104 and the count word `w:3:i:k`, else nil.
pub fn xa_air_wproof_vec_count(as_: Val) -> Val {
    let c = xa_air_wproof_atom_tail(as_, "w:3:i:");
    let n = if (stringp(c) && al_truthy(&(xa_air_wproof_atom_mem_p("sub:104", as_)))) {
        string_to_number(c)
    } else {
        None
    };
    if (numberp(n) && (!f64p(n)) && (n >= 0) && al_truthy(&(xa_air_lin_ok_p(n)))) {
        n
    } else {
        None
    }
}

/// Tail after `pfx` of the first atom of `as` starting with it, else nil.
pub fn xa_air_wproof_atom_tail(as_: Val, pfx: Val) -> Val {
    if as_.is_none() {
        None
    } else if al_truthy(&(string_eq_at(head(as_), 0, pfx))) {
        (&head(as_)[pfx.len()..head(as_).len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        xa_air_wproof_atom_tail(tail(as_), pfx)
    }
}

/// Member test of atom `a` in `as`.
pub fn xa_air_wproof_atom_mem_p(a: Val, as_: Val) -> Val {
    if as_.is_none() {
        None
    } else if (head(as_) == a) {
        true
    } else {
        xa_air_wproof_atom_mem_p(a, tail(as_))
    }
}

/// True when every atom of `as` is in `bs`.
pub fn xa_air_wproof_atoms_sub_p(as_: Val, bs: Val) -> Val {
    if as_.is_none() {
        true
    } else if al_truthy(&(xa_air_wproof_atom_mem_p(head(as_), bs))) {
        xa_air_wproof_atoms_sub_p(tail(as_), bs)
    } else {
        None
    }
}

/// `acc` with every atom of `as` it lacks appended.
pub fn xa_air_wproof_atoms_union(acc: Val, as_: Val) -> Val {
    if as_.is_none() {
        acc
    } else if al_truthy(&(xa_air_wproof_atom_mem_p(head(as_), acc))) {
        xa_air_wproof_atoms_union(acc, tail(as_))
    } else {
        xa_air_wproof_atoms_union(xa_append_fast(acc, vec![head(as_)]), tail(as_))
    }
}

/// Atoms of branch condition `c-op` on root `r` when true (AIR-H and AIR-L guards: `h.is` kinds, the tag, header subtag
/// and size tests, the vector count, a slot word against a struct symbol); nil otherwise. `h.is (kind vec)` also admits
/// raw structs (subtags 120, 152), so as a witness (`wit`) it gives only `tag5`; to fold or as a need it adds `sub:104`.
pub fn xa_air_wproof_cond_atoms(fi: Val, c_op: Val, r: Val, wit: Val) -> Val {
    let ins = xa_air_wproof_l_def(fi, c_op);
    let o = (if ins.is_none() { "" } else { xa_air_inst_op(ins).to_string() });
    let args = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
    if (!(xa_list_len(args) == 2)) {
        None
    } else if (o == "h.is") {
        let k = if al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-kind")) {
            (xa_air_v_op_arg1(nth(0, args))).to_string()
        } else {
            ""
        };
        if (!(xa_air_h2l_vs_root(nth(1, args), fi[3]) == r)) {
            None
        } else if (k == "vec") {
            if al_truthy(&(wit)) {
                vec!["tag5"]
            } else {
                vec!["tag5", "sub:104"]
            }
        } else if (k == "raw-f64-struct") {
            vec!["tag5", "sub:120"]
        } else {
            None
        }
    } else if ((o == "l.eq") || (o == "h.fx.eq") || (o == "h.eq")) {
        let a = xa_air_wproof_eq_atom(fi, nth(0, args), nth(1, args), r);
        if stringp(a) {
            vec![a]
        } else if stringp(xa_air_wproof_eq_atom(fi, nth(1, args), nth(0, args), r)) {
            vec![xa_air_wproof_eq_atom(fi, nth(1, args), nth(0, args), r)]
        } else {
            None
        }
    } else {
        None
    }
}

/// Atom of the equality `probe = konst` on root `r` (see xa-air-wproof-cond-atoms), else nil.
pub fn xa_air_wproof_eq_atom(fi: Val, probe: Val, konst: Val, r: Val) -> Val {
    let pr = xa_air_wproof_probe(fi, probe, r);
    let k = (if pr.is_none() { None } else { xa_air_wproof_int_of(fi, konst) });
    let sy = (if pr.is_none() { None } else { xa_air_wproof_sym_of(fi, konst) });
    if pr.is_none() {
        None
    } else if ((head(pr) == "tag") && numberp(k) && (k == 5)) {
        "tag5"
    } else if ((head(pr) == "sub") && numberp(k)) {
        concat("sub:", k.to_string())
    } else if ((head(pr) == "hsz") && numberp(k)) {
        concat("hsz:", k.to_string())
    } else if ((head(pr) == "cnt8") && numberp(k) && ((k & 7) == 0)) {
        xa_air_wproof_w_atom(3, "i", (k >> 3).to_string())
    } else if ((head(pr) == "cnt") && numberp(k)) {
        xa_air_wproof_w_atom(3, "i", k.to_string())
    } else if ((head(pr) == "w") && stringp(sy)) {
        xa_air_wproof_w_atom(nth(1, pr), "s", sy)
    } else {
        None
    }
}

/// Probe shape of operand `op` on root `r`: `("tag")`, `("sub")`, `("hsz")`, `("cnt8")`, `("cnt")` or `("w" O)`.
pub fn xa_air_wproof_probe(fi: Val, op: Val, r: Val) -> Val {
    let d = xa_air_wproof_l_def(fi, op);
    let o = (if d.is_none() { "" } else { xa_air_inst_op(d).to_string() });
    let as_ = (if d.is_none() { None } else { xa_air_inst_args(d) });
    let h = (if (xa_list_len(as_) == 2) { xa_air_wproof_l_def(fi, nth(0, as_)) } else { None });
    let ho = (if h.is_none() { "" } else { xa_air_inst_op(h).to_string() });
    if d.is_none() {
        None
    } else if ((o == "h.vec.len") && (xa_air_h2l_vs_root(head(as_), fi[3]) == r)) {
        vec!["cnt"]
    } else if ((o == "h.vec.ref") &&
        (xa_list_len(as_) == 2) &&
        (xa_air_h2l_vs_root(head(as_), fi[3]) == r) &&
        (xa_air_wproof_int_of(fi, nth(1, as_)) == 0)) {
        vec!["w", 11]
    } else if (o == "l.load") {
        if al_truthy(&(xa_air_wproof_load_of_p(fi, d, r))) {
            vec!["w", xa_air_v_op_arg1(nth(2, as_))]
        } else {
            None
        }
    } else if (o == "l.val.bits") {
        let q = xa_air_wproof_l_def(fi, head(as_));
        if ((!q.is_none()) && al_truthy(&(xa_air_wproof_load_of_p(fi, q, r)))) {
            vec!["w", xa_air_v_op_arg1(nth(2, xa_air_inst_args(q)))]
        } else {
            None
        }
    } else if h.is_none() {
        None
    } else if ((o == "l.and") &&
        al_truthy(&(xa_air_wproof_imm_p(nth(1, as_), 7))) &&
        (ho == "l.val.bits") &&
        (xa_air_h2l_vs_root(head(xa_air_inst_args(h)), fi[3]) == r)) {
        vec!["tag"]
    } else if (!((ho == "l.load") && al_truthy(&(xa_air_wproof_load_of_p(fi, h, r))))) {
        None
    } else if ((o == "l.and") &&
        al_truthy(&(xa_air_wproof_imm_p(nth(1, as_), 248))) &&
        al_truthy(&(xa_air_wproof_imm_p(nth(2, xa_air_inst_args(h)), -5)))) {
        vec!["sub"]
    } else if ((o == "l.shr") &&
        al_truthy(&(xa_air_wproof_imm_p(nth(1, as_), 8))) &&
        al_truthy(&(xa_air_wproof_imm_p(nth(2, xa_air_inst_args(h)), -5)))) {
        vec!["hsz"]
    } else if ((o == "l.shl") &&
        al_truthy(&(xa_air_wproof_imm_p(nth(1, as_), 3))) &&
        al_truthy(&(xa_air_wproof_imm_p(nth(2, xa_air_inst_args(h)), 3)))) {
        vec!["cnt8"]
    } else {
        None
    }
}

