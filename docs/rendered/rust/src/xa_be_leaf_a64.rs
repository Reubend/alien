// [Alien pure view (rust) | 88 fns, 0 structs | 0 effectful]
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

/// Allowed GPR mask: x0..x17 always, x19..x27 when cs-p; never x18 (platform), x28 (TC), x29/x30, sp.
pub fn xa_be_a64_leaf_gmask(cs_p: Val) -> Val {
    (262143 | (if al_truthy(&(cs_p)) { 267911168 } else { 0 }))
}

/// Allowed FPR mask: the AAPCS64 volatile d0..d7 and d16..d31 (d8..d15 strictly forbidden).
pub fn xa_be_a64_leaf_fmask() -> Val {
    4294902015
}

/// NZCV bits a condition code observes (4-bit form of `xa-be-a64-leaf-cc-mask`), -1 for an unsupported code.
pub fn xa_be_a64_leaf_cc4(cc: Val) -> Val {
    let m = xa_be_a64_leaf_cc_mask(cc);
    if (m < 0) {
        -1
    } else {
        (m >> 20)
    }
}

/// True when GPR read r is defined in g (x31 only where zr-p: the encoding field means XZR, never SP).
pub fn xa_be_a64_leaf_gread_p(r: Val, g: Val, zr_p: Val) -> Val {
    al_or(
        (if al_truthy(&(zr_p)) { (r == 31) } else { None }),
        || (numberp(r) && ((r >= 0) && ((r <= 30) && (!((g & al_wrap((1 << (r & 63)))) == 0)))))
    )
}

/// True when every GPR read of ins at positions ps is defined.
pub fn xa_be_a64_leaf_greads_p(ins: Val, ps: Val, g: Val, zr_p: Val) -> Val {
    if ps.is_none() {
        true
    } else {
        if al_truthy(&(xa_be_a64_leaf_gread_p(nth(head(ps), ins), g, zr_p))) {
            xa_be_a64_leaf_greads_p(ins, tail(ps), g, zr_p)
        } else {
            None
        }
    }
}

/// True when every FPR read of ins at positions ps is an allowed, defined register.
pub fn xa_be_a64_leaf_freads_ok_p(ins: Val, ps: Val, f: Val) -> Val {
    if ps.is_none() {
        true
    } else {
        {
            let r = nth(head(ps), ins);
            if numberp(r) {
                if (r >= 0) {
                    if (r <= 31) {
                        if (!((f & al_wrap((1 << (r & 63)))) == 0)) {
                            if (!((xa_be_a64_leaf_fmask() & al_wrap((1 << (r & 63)))) == 0)) {
                                xa_be_a64_leaf_freads_ok_p(ins, tail(ps), f)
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
}

/// One checked transfer: exact arity, reads defined (gr GPR positions, fr FPR positions), condition code at cc-pos
/// reading only defined NZCV bits, then the writes: wk 'g (GPR at position 1, allowed by amask), 'f (FPR at 1),
/// 'gg (GPRs at 1 and 2, distinct), or nil; flags-def sets NZCV bits. Returns the new state or 'fail.
pub fn xa_be_a64_leaf_xfer(ins: Val, s: Val, arity: Val, gr: Val, fr: Val, zr_p: Val, wk: Val, cc_pos: Val, flags_def: Val, amask: Val) -> Val {
    let g = s[0];
    let f = s[1];
    let n = s[2];
    let cc = (if al_truthy(&(cc_pos)) { xa_be_a64_leaf_cc4(nth(cc_pos, ins)) } else { 0 });
    let d1 = nth(1, ins);
    let d2 = nth(2, ins);
    let gok = xa_be_a64_leaf_gw_ok_p(d1, amask);
    if ((xa_list_len(ins) == arity) &&
        (cc >= 0) &&
        ((cc & n) == cc) &&
        al_truthy(&(xa_be_a64_leaf_greads_p(ins, gr, g, zr_p))) &&
        al_truthy(&(xa_be_a64_leaf_freads_ok_p(ins, fr, f))) &&
        al_truthy(&((if wk.is_none() { true } else { (if al_eq(wk, sym("g")) { gok } else { (if al_eq(wk, sym("f")) { (
            numberp(d1) &&
            ((d1 >= 0) && ((d1 <= 31) && (!((xa_be_a64_leaf_fmask() & al_wrap((1 << (d1 & 63)))) == 0))))
        ) } else { if al_truthy(&(gok)) {
            (if al_truthy(&(xa_be_a64_leaf_gw_ok_p(d2, amask))) { (!(d1 == d2)) } else { None })
        } else {
            None
        } }) }) })))) {
        vec![
            (if al_eq(wk, sym("g")) { (g | al_wrap((1 << (d1 & 63)))) } else { (if al_eq(wk, sym("gg")) { ((g | al_wrap((1 << (d1 & 63)))) | al_wrap((1 << (d2 & 63)))) } else { g }) }),
            (if al_eq(wk, sym("f")) { (f | al_wrap((1 << (d1 & 63)))) } else { f }),
            (n | flags_def)
        ]
    } else {
        sym("fail")
    }
}

/// True when r is an allowed GPR destination under amask.
pub fn xa_be_a64_leaf_gw_ok_p(r: Val, amask: Val) -> Val {
    (numberp(r) && ((r >= 0) && ((r <= 30) && (!((amask & al_wrap((1 << (r & 63)))) == 0)))))
}

/// True when base register r of a memory form is an allowed, defined GPR (never sp / x29 / xzr).
pub fn xa_be_a64_leaf_base_ok_p(r: Val, s: Val, amask: Val) -> Val {
    if al_truthy(&(xa_be_a64_leaf_gw_ok_p(r, amask))) {
        xa_be_a64_leaf_gread_p(r, s[0], None)
    } else {
        None
    }
}

/// Transfer of ins under the leaf allowlist (register-only integer / scalar FP forms of `xa-be-a64-leaf-mins`, plus
/// sdiv/udiv, plus private negative `[x29, #off]` RA spills and Wave 4A-3 read-only `[x29, #16+slot]` caller-stack
/// loads when carried in mode mo `#(mem-p spill-lo spill-hi stk-desc)`, plus foreign memory when mem-p); 'fail closes.
pub fn xa_be_a64_leaf_u_mins(ins: Val, s: Val, amask: Val, mo: Val) -> Val {
    let mem_p = (if vecp(mo) { mo[0] } else { mo });
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("lbl") {
        s
    } else if __xar_case_k == sym("nop") || __xar_case_k == sym("ret") {
        xa_be_a64_leaf_xfer(ins, s, 1, None, None, None, None, None, 0, amask)
    } else if __xar_case_k == sym("b") {
        xa_be_a64_leaf_xfer(ins, s, 2, None, None, None, None, None, 0, amask)
    } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") {
        xa_be_a64_leaf_xfer(ins, s, 3, None, None, None, None, 1, 0, amask)
    } else if __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") {
        xa_be_a64_leaf_xfer(ins, s, 3, vec![1], None, None, None, None, 0, amask)
    } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") {
        xa_be_a64_leaf_xfer(ins, s, 4, vec![1], None, None, None, None, 0, amask)
    } else if __xar_case_k == sym("movz") || __xar_case_k == sym("movn") {
        xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("g"), None, 0, amask)
    } else if __xar_case_k == sym("movk") {
        xa_be_a64_leaf_xfer(ins, s, 4, vec![1], None, None, sym("g"), None, 0, amask)
    } else if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") {
        xa_be_a64_leaf_xfer(ins, s, 3, vec![2], None, None, sym("g"), None, 0, amask)
    } else if __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") {
        xa_be_a64_leaf_xfer(ins, s, 4, vec![2], None, None, sym("g"), None, 0, amask)
    } else if __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") {
        xa_be_a64_leaf_xfer(ins, s, 5, vec![2], None, None, sym("g"), None, 0, amask)
    } else if __xar_case_k == sym("and-bm") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm0") {
        xa_be_a64_leaf_xfer(ins, s, 5, vec![2], None, true, sym("g"), None, 0, amask)
    } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") {
        xa_be_a64_leaf_xfer(ins, s, 4, vec![2, 3], None, true, sym("g"), None, 0, amask)
    } else if __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") {
        xa_be_a64_leaf_xfer(ins, s, (if al_truthy(&(xa_be_leaf_div_tag_p(nth(4, ins)))) { 5 } else { 4 }), vec![2, 3], None, true, sym("g"), None, 0, amask)
    } else if __xar_case_k == sym("madd") || __xar_case_k == sym("msub") {
        xa_be_a64_leaf_xfer(ins, s, 5, vec![2, 3, 4], None, true, sym("g"), None, 0, amask)
    } else if __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") {
        xa_be_a64_leaf_xfer(ins, s, 5, vec![2, 3], None, true, sym("g"), None, 0, amask)
    } else if __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") {
        xa_be_a64_leaf_xfer(ins, s, 4, vec![2, 3], None, true, sym("g"), None, 15, amask)
    } else if __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") {
        xa_be_a64_leaf_xfer(ins, s, 4, vec![2], None, None, sym("g"), None, 15, amask)
    } else if __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i12") {
        xa_be_a64_leaf_xfer(ins, s, 3, vec![1], None, None, None, None, 15, amask)
    } else if __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") {
        xa_be_a64_leaf_xfer(ins, s, 4, vec![1], None, None, None, None, 15, amask)
    } else if __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("tst-r") {
        xa_be_a64_leaf_xfer(ins, s, 3, vec![1, 2], None, true, None, None, 15, amask)
    } else if __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") {
        xa_be_a64_leaf_xfer(ins, s, 4, vec![1, 2], None, true, None, None, 15, amask)
    } else if __xar_case_k == sym("ccmp-i") {
        xa_be_a64_leaf_xfer(ins, s, 5, vec![1], None, true, None, 4, 15, amask)
    } else if __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") {
        xa_be_a64_leaf_xfer(ins, s, 5, vec![2, 3], None, true, sym("g"), 4, 0, amask)
    } else if __xar_case_k == sym("cset") {
        xa_be_a64_leaf_xfer(ins, s, 3, None, None, None, sym("g"), 2, 0, amask)
    } else if __xar_case_k == sym("adr-ldr-x") {
        if (nth(2, ins) == "rt_val_t") {
            xa_be_a64_leaf_xfer(ins, s, 3, None, None, None, sym("g"), None, 0, amask)
        } else {
            sym("fail")
        }
    } else if __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") {
        xa_be_a64_leaf_xfer(ins, s, 4, None, vec![2, 3], None, sym("f"), None, 0, amask)
    } else if __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fcvt-ds") || __xar_case_k == sym("fcvt-sd") {
        xa_be_a64_leaf_xfer(ins, s, 3, None, vec![2], None, sym("f"), None, 0, amask)
    } else if __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmsub-d") {
        xa_be_a64_leaf_xfer(ins, s, 5, None, vec![2, 3, 4], None, sym("f"), None, 0, amask)
    } else if __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("scvtf-dx") {
        xa_be_a64_leaf_xfer(ins, s, 3, vec![2], None, true, sym("f"), None, 0, amask)
    } else if __xar_case_k == sym("fmov-xd") {
        xa_be_a64_leaf_xfer(ins, s, 3, None, vec![2], None, sym("g"), None, 0, amask)
    } else if __xar_case_k == sym("fcmp-d") {
        xa_be_a64_leaf_xfer(ins, s, 3, None, vec![1, 2], None, None, None, 15, amask)
    } else if __xar_case_k == sym("fcsel-d") {
        xa_be_a64_leaf_xfer(ins, s, 5, None, vec![2, 3], None, sym("f"), 4, 0, amask)
    } else {
        let fpx = xa_be_a64_leaf_fp_xfer(ins, s, amask, mo);
        if (!(al_eq(fpx, sym("none")))) {
            fpx
        } else if al_truthy(&(mem_p)) {
            xa_be_a64_leaf_u_mem(ins, s, amask)
        } else {
            sym("fail")
        }
    }
}

/// Handle `[x29, #off]` private RA spill slots (negative, inside `[lo, hi)`) and Wave 4A-3 read-only caller-stack loads
/// `[x29, #16 + slot]` (positive, declared in `stk-desc`); returns `'none` when ins does not use base x29.
pub fn xa_be_a64_leaf_fp_xfer(ins: Val, s: Val, amask: Val, mo: Val) -> Val {
    let op = head(ins);
    if (!(vecp(mo) && (xa_list_len(ins) == 4) && (nth(2, ins) == 29) && numberp(nth(3, ins)))) {
        sym("none")
    } else {
        let off = nth(3, ins);
        if (off < 0) {
            if (((off & 7) == 0) && (off >= mo[1]) && (al_wrap((off + 8)) <= mo[2])) {
                let __xar_case_k = op;
                if __xar_case_k == sym("ldur-x") {
                    xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("g"), None, 0, amask)
                } else if __xar_case_k == sym("stur-x") {
                    xa_be_a64_leaf_xfer(ins, s, 4, vec![1], None, true, None, None, 0, amask)
                } else if __xar_case_k == sym("ldur-d") {
                    xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("f"), None, 0, amask)
                } else if __xar_case_k == sym("stur-d") {
                    xa_be_a64_leaf_xfer(ins, s, 4, None, vec![1], None, None, None, 0, amask)
                } else {
                    sym("fail")
                }
            } else {
                sym("fail")
            }
        } else if ((off >= 16) && (mo.len() > 3) && pairp(mo[3])) {
            let e = xa_be_leaf_stk_entry(mo[3], off);
            if (e.is_none() ||
                al_eq(nth(3, e), sym("dead")) ||
                (!(al_truthy(&(xa_be_a64_leaf_scaled_ok_p(off, nth(2, e))))))) {
                sym("fail")
            } else {
                let tg = nth(1, e);
                let h = nth(3, e);
                if (tg == "raw-f64") {
                    if (pairp(h) && al_eq(head(h), sym("mem"))) {
                        if (al_eq(op, sym("ldr-x")) && (nth(1, ins) == 16)) {
                            xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("g"), None, 0, amask)
                        } else {
                            sym("fail")
                        }
                    } else if al_eq(op, sym("ldr-d")) {
                        xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("f"), None, 0, amask)
                    } else {
                        sym("fail")
                    }
                } else if ((tg == "raw-i32") && al_eq(op, sym("ldrsw-x"))) {
                    xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("g"), None, 0, amask)
                } else if ((tg == "raw-u32") && al_eq(op, sym("ldr-w"))) {
                    xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("g"), None, 0, amask)
                } else if ((tg == "raw-bool") && al_eq(op, sym("ldr-b"))) {
                    xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("g"), None, 0, amask)
                } else if (al_truthy(&(member(
                        tg,
                        vec!["raw-u64-mod", "tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-ptr56"]
                    ))) &&
                    al_eq(op, sym("ldr-x"))) {
                    xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("g"), None, 0, amask)
                } else {
                    sym("fail")
                }
            }
        } else {
            sym("fail")
        }
    }
}

/// Byte width of a scaled / unscaled load or store opcode, or 0.
pub fn xa_be_a64_leaf_ldst_size(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("ldr-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("str-d") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("str-rd") {
        8
    } else if __xar_case_k == sym("ldr-w") || __xar_case_k == sym("str-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("str-s") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("str-rs") {
        4
    } else if __xar_case_k == sym("ldr-h") || __xar_case_k == sym("str-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("ldrsh-rx") {
        2
    } else if __xar_case_k == sym("ldr-b") || __xar_case_k == sym("str-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("ldrsb-rx") {
        1
    } else {
        0
    }
}

/// Foreign-memory half of the catalogue: scaled unsigned-offset, unscaled simm9 and register-offset GPR / D / S loads
/// and stores, ldp-off / stp-off pair copies, with the base an allowed defined GPR (never sp / x29 / xzr).
pub fn xa_be_a64_leaf_u_mem(ins: Val, s: Val, amask: Val) -> Val {
    let op = head(ins);
    let sz = xa_be_a64_leaf_ldst_size(op);
    let off = nth(3, ins);
    if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
            sym("ldr-x"),
            sym("ldr-w"),
            sym("ldrsw-x"),
            sym("ldr-h"),
            sym("ldrsh-x"),
            sym("ldr-b"),
            sym("ldrsb-x")
        ]
    ))) {
        if (al_truthy(&(xa_be_a64_leaf_base_ok_p(nth(2, ins), s, amask))) &&
            al_truthy(&(xa_be_a64_leaf_scaled_ok_p(off, sz)))) {
            xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("g"), None, 0, amask)
        } else {
            sym("fail")
        }
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
            sym("ldur-x"),
            sym("ldur-w"),
            sym("ldursw-x"),
            sym("ldur-h"),
            sym("ldursh-x"),
            sym("ldur-b"),
            sym("ldursb-x")
        ]
    ))) {
        if (al_truthy(&(xa_be_a64_leaf_base_ok_p(nth(2, ins), s, amask))) &&
            al_truthy(&(xa_be_a64_leaf_simm9_p(off)))) {
            xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("g"), None, 0, amask)
        } else {
            sym("fail")
        }
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("str-x"), sym("str-w"), sym("str-h"), sym("str-b")]))) {
        if (al_truthy(&(xa_be_a64_leaf_base_ok_p(nth(2, ins), s, amask))) &&
            al_truthy(&(xa_be_a64_leaf_scaled_ok_p(off, sz)))) {
            xa_be_a64_leaf_xfer(ins, s, 4, vec![1], None, true, None, None, 0, amask)
        } else {
            sym("fail")
        }
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("stur-x"), sym("stur-w"), sym("stur-h"), sym("stur-b")]))) {
        if (al_truthy(&(xa_be_a64_leaf_base_ok_p(nth(2, ins), s, amask))) &&
            al_truthy(&(xa_be_a64_leaf_simm9_p(off)))) {
            xa_be_a64_leaf_xfer(ins, s, 4, vec![1], None, true, None, None, 0, amask)
        } else {
            sym("fail")
        }
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("ldr-d"), sym("ldr-s"), sym("ldur-d"), sym("ldur-s")]))) {
        if (al_truthy(&(xa_be_a64_leaf_base_ok_p(nth(2, ins), s, amask))) &&
            al_truthy(&(if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("ldr-d"), sym("ldr-s")]))) {
                xa_be_a64_leaf_scaled_ok_p(off, sz)
            } else {
                xa_be_a64_leaf_simm9_p(off)
            }))) {
            xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("f"), None, 0, amask)
        } else {
            sym("fail")
        }
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("str-d"), sym("str-s"), sym("stur-d"), sym("stur-s")]))) {
        if (al_truthy(&(xa_be_a64_leaf_base_ok_p(nth(2, ins), s, amask))) &&
            al_truthy(&(if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("str-d"), sym("str-s")]))) {
                xa_be_a64_leaf_scaled_ok_p(off, sz)
            } else {
                xa_be_a64_leaf_simm9_p(off)
            }))) {
            xa_be_a64_leaf_xfer(ins, s, 4, None, vec![1], None, None, None, 0, amask)
        } else {
            sym("fail")
        }
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
            sym("ldr-rx"),
            sym("ldr-rw"),
            sym("ldr-rh"),
            sym("ldr-rb"),
            sym("ldrsw-rx"),
            sym("ldrsh-rx"),
            sym("ldrsb-rx")
        ]
    ))) {
        if (al_truthy(&(xa_be_a64_leaf_base_ok_p(nth(2, ins), s, amask))) &&
            al_truthy(&(xa_be_a64_leaf_base_ok_p(nth(3, ins), s, amask))) &&
            al_truthy(&(xa_be_x64_leaf_in_p(nth(4, ins), vec![0, 1])))) {
            xa_be_a64_leaf_xfer(ins, s, 5, None, None, None, sym("g"), None, 0, amask)
        } else {
            sym("fail")
        }
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("str-rx"), sym("str-rw"), sym("str-rh"), sym("str-rb")]))) {
        if (al_truthy(&(xa_be_a64_leaf_base_ok_p(nth(2, ins), s, amask))) &&
            al_truthy(&(xa_be_a64_leaf_base_ok_p(nth(3, ins), s, amask))) &&
            al_truthy(&(xa_be_x64_leaf_in_p(nth(4, ins), vec![0, 1])))) {
            xa_be_a64_leaf_xfer(ins, s, 5, vec![1], None, true, None, None, 0, amask)
        } else {
            sym("fail")
        }
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("ldr-rd"), sym("ldr-rs")]))) {
        if (al_truthy(&(xa_be_a64_leaf_base_ok_p(nth(2, ins), s, amask))) &&
            al_truthy(&(xa_be_a64_leaf_base_ok_p(nth(3, ins), s, amask))) &&
            al_truthy(&(xa_be_x64_leaf_in_p(nth(4, ins), vec![0, 1])))) {
            xa_be_a64_leaf_xfer(ins, s, 5, None, None, None, sym("f"), None, 0, amask)
        } else {
            sym("fail")
        }
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("str-rd"), sym("str-rs")]))) {
        if (al_truthy(&(xa_be_a64_leaf_base_ok_p(nth(2, ins), s, amask))) &&
            al_truthy(&(xa_be_a64_leaf_base_ok_p(nth(3, ins), s, amask))) &&
            al_truthy(&(xa_be_x64_leaf_in_p(nth(4, ins), vec![0, 1])))) {
            xa_be_a64_leaf_xfer(ins, s, 5, None, vec![1], None, None, None, 0, amask)
        } else {
            sym("fail")
        }
    } else if al_eq(op, sym("ldp-off")) {
        if (al_truthy(&(xa_be_a64_leaf_base_ok_p(nth(3, ins), s, amask))) &&
            al_truthy(&(xa_be_a64_leaf_imm7_p(nth(4, ins))))) {
            xa_be_a64_leaf_xfer(ins, s, 5, None, None, None, sym("gg"), None, 0, amask)
        } else {
            sym("fail")
        }
    } else if al_eq(op, sym("stp-off")) {
        if (al_truthy(&(xa_be_a64_leaf_base_ok_p(nth(3, ins), s, amask))) &&
            al_truthy(&(xa_be_a64_leaf_imm7_p(nth(4, ins))))) {
            xa_be_a64_leaf_xfer(ins, s, 5, vec![1, 2], None, true, None, None, 0, amask)
        } else {
            sym("fail")
        }
    } else {
        sym("fail")
    }
}

/// True when off is an aligned scaled unsigned imm12 byte offset for an access of sz bytes.
pub fn xa_be_a64_leaf_scaled_ok_p(off: Val, sz: Val) -> Val {
    (
        numberp(off) &&
        ((sz > 0) && ((off >= 0) && ((al_mod(off, sz) == 0) && (off <= al_wrap((4095 * sz))))))
    )
}

/// True when off fits the unscaled simm9 range [-256, 255].
pub fn xa_be_a64_leaf_simm9_p(off: Val) -> Val {
    (numberp(off) && ((off >= -256) && (off <= 255)))
}

/// True when k fits a pair simm7 (scaled by 8): [-64, 63].
pub fn xa_be_a64_leaf_imm7_p(k: Val) -> Val {
    (numberp(k) && ((k >= -64) && (k <= 63)))
}

/// True when two split states are equal component by component.
pub fn xa_be_a64_leaf_st_eq_p(a: Val, b: Val) -> Val {
    ((a[0] == b[0]) && ((a[1] == b[1]) && (a[2] == b[2])))
}

/// Join two states by intersection (a value or flag is defined only when defined on every incoming path).
pub fn xa_be_a64_leaf_meet(a: Val, b: Val) -> Val {
    vec![(a[0] & b[0]), (a[1] & b[1]), (a[2] & b[2])]
}

/// Prove every reachable instruction (worklist of (pc . state), seen: pc -> joined state). A branch to bail is an
/// exit; any other branch must name a clone label; `ret` needs the return register defined (d0 for an `f64`
/// clone, x0 otherwise); a reachable fall-off fails. Returns seen or 'fail.
pub fn xa_be_a64_leaf_u_walk(code: Val, labels: Val, wl: Val, seen: Val, ret_ty: Val, bail: Val, amask: Val, mem_p: Val) -> Val {
    if wl.is_none() {
        seen
    } else {
        let pc = head(head(wl));
        let incoming = tail(head(wl));
        let old = seen.get(pc);
        let s = (if old.is_none() { incoming } else { xa_be_a64_leaf_meet(old, incoming) });
        if (pc.is_none() || (pc >= code.len())) {
            sym("fail")
        } else if ((!old.is_none()) && al_truthy(&(xa_be_a64_leaf_st_eq_p(s, old)))) {
            xa_be_a64_leaf_u_walk(code, labels, tail(wl), seen, ret_ty, bail, amask, mem_p)
        } else {
            let ins = al_at(code, pc);
            let op = head(ins);
            let bp = xa_be_a64_leaf_branch_pos(op);
            let lbl = (if al_truthy(&(bp)) { nth(bp, ins) } else { None });
            let bail_p = (if al_truthy(&(bp)) { (lbl == bail) } else { None });
            let next = xa_be_a64_leaf_u_mins(ins, s, amask, mem_p);
            let target = (if (al_truthy(&(bp)) && (!al_truthy(&(bail_p)))) { labels.get(lbl) } else { None });
            let seen1 = map_put(seen, pc, s);
            if (al_eq(next, sym("fail")) || (al_truthy(&(bp)) && (!al_truthy(&(bail_p))) && target.is_none())) {
                sym("fail")
            } else if al_eq(op, sym("ret")) {
                if al_truthy(&(if (ret_ty == "f64") {
                    xa_be_a64_leaf_freads_ok_p(vec![sym("ret"), 0], vec![1], s[1])
                } else {
                    xa_be_a64_leaf_gread_p(0, s[0], None)
                })) {
                    xa_be_a64_leaf_u_walk(code, labels, tail(wl), seen1, ret_ty, bail, amask, mem_p)
                } else {
                    sym("fail")
                }
            } else {
                xa_be_a64_leaf_u_walk(code, labels, {
                    let fall = (if al_eq(op, sym("b")) { tail(wl) } else { cons(cons(al_wrap((pc + 1)), next), tail(wl)) });
                    if (al_truthy(&(bp)) && (!al_truthy(&(bail_p)))) {
                        cons(cons(target, next), fall)
                    } else {
                        fall
                    }
                }, seen1, ret_ty, bail, amask, mem_p)
            }
        }
    }
}

/// Copy the swept (reachable) instructions with private index labels; far branch forms become near (the clone is
/// capped at 2048 instructions), a branch to the bailout label keeps it.
pub fn xa_be_a64_leaf_u_emit(code: Val, i: Val, labels: Val, seen: Val, pfx: Val, bail: Val, acc: Val) -> Val {
    if (i >= code.len()) {
        reverse(acc)
    } else {
        let ins = al_at(code, i);
        let op = head(ins);
        let pos = xa_be_a64_leaf_branch_pos(op);
        let raw = (if al_truthy(&(pos)) { nth(pos, ins) } else { None });
        let l = (if pos.is_none() { None } else { (if (raw == bail) { bail } else { xa_be_a64_leaf_label(pfx, labels.get(raw)) }) });
        let a = (if (!seen.contains_key(i)) { acc } else { (if al_eq(op, sym("lbl")) { cons(vec![sym("lbl"), xa_be_a64_leaf_label(pfx, i)], acc) } else { (if al_eq(op, sym("b")) { cons(vec![sym("b"), l], acc) } else { (if al_truthy(&(xa_be_a64_in_list_p(
            op,
            vec![sym("bcond"), sym("bcond-far"), sym("cbz"), sym("cbnz"), sym("cbz-far"), sym("cbnz-far")]
        ))) { cons(
            vec![
                {
                    let __xar_case_k = op;
                    if __xar_case_k == sym("bcond-far") {
                        sym("bcond")
                    } else if __xar_case_k == sym("cbz-far") {
                        sym("cbz")
                    } else if __xar_case_k == sym("cbnz-far") {
                        sym("cbnz")
                    } else {
                        op
                    }
                },
                nth(1, ins),
                l
            ],
            acc
        ) } else { (if (!pos.is_none()) { cons(
            vec![
                if al_truthy(&(xa_be_a64_in_list_p(op, vec![sym("tbz"), sym("tbz-far")]))) {
                    sym("tbz")
                } else {
                    sym("tbnz")
                },
                nth(1, ins),
                nth(2, ins),
                l
            ],
            acc
        ) } else { cons(ins, acc) }) }) }) }) });
        xa_be_a64_leaf_u_emit(code, al_wrap((i + 1)), labels, seen, pfx, bail, a)
    }
}

/// GPRs instruction ins writes (position 1 for every GPR-writing catalogue form, positions 1 and 2 for ldp-off).
pub fn xa_be_a64_leaf_gw(ins: Val) -> Val {
    let op = head(ins);
    if al_eq(op, sym("ldp-off")) {
        vec![nth(1, ins), nth(2, ins)]
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
            sym("movz"),
            sym("movn"),
            sym("movk"),
            sym("mov-rr"),
            sym("neg-r"),
            sym("mvn-r"),
            sym("clz"),
            sym("rbit"),
            sym("rev"),
            sym("rev32"),
            sym("add-i"),
            sym("sub-i"),
            sym("add-i12"),
            sym("sub-i12"),
            sym("ror-i32"),
            sym("ror-i64"),
            sym("ubfm"),
            sym("sbfm"),
            sym("and-bm"),
            sym("orr-bm"),
            sym("eor-bm"),
            sym("and-bm0"),
            sym("orr-bm0"),
            sym("eor-bm0"),
            sym("add-r"),
            sym("sub-r"),
            sym("and-r"),
            sym("bic-r"),
            sym("orr-r"),
            sym("orn-r"),
            sym("eor-r"),
            sym("mul"),
            sym("smulh"),
            sym("umulh"),
            sym("lslv"),
            sym("lsrv"),
            sym("asrv"),
            sym("rorv"),
            sym("rorv32"),
            sym("sdiv"),
            sym("udiv"),
            sym("madd"),
            sym("msub"),
            sym("add-r-lsl"),
            sym("add-r-lsr"),
            sym("add-r-asr"),
            sym("sub-r-lsl"),
            sym("sub-r-lsr"),
            sym("sub-r-asr"),
            sym("and-r-lsl"),
            sym("and-r-lsr"),
            sym("and-r-asr"),
            sym("orr-r-lsl"),
            sym("orr-r-lsr"),
            sym("orr-r-asr"),
            sym("eor-r-lsl"),
            sym("eor-r-lsr"),
            sym("eor-r-asr"),
            sym("adds-r"),
            sym("subs-r"),
            sym("adds-i"),
            sym("subs-i"),
            sym("adds-i12"),
            sym("subs-i12"),
            sym("csel"),
            sym("csinc"),
            sym("csinv"),
            sym("csneg"),
            sym("cset"),
            sym("adr-ldr-x"),
            sym("fmov-xd"),
            sym("ldr-x"),
            sym("ldr-w"),
            sym("ldrsw-x"),
            sym("ldr-h"),
            sym("ldrsh-x"),
            sym("ldr-b"),
            sym("ldrsb-x"),
            sym("ldur-x"),
            sym("ldur-w"),
            sym("ldursw-x"),
            sym("ldur-h"),
            sym("ldursh-x"),
            sym("ldur-b"),
            sym("ldursb-x"),
            sym("ldr-rx"),
            sym("ldr-rw"),
            sym("ldr-rh"),
            sym("ldr-rb"),
            sym("ldrsw-rx"),
            sym("ldrsh-rx"),
            sym("ldrsb-rx")
        ]
    ))) {
        vec![nth(1, ins)]
    } else {
        None
    }
}

/// Union mask of the GPRs written by xs.
pub fn xa_be_a64_leaf_gw_mask(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_be_a64_leaf_gw_mask(tail(xs), xa_be_a64_leaf_or_regs(xa_be_a64_leaf_gw(head(xs)), acc))
    }
}

pub fn xa_be_a64_leaf_or_regs(rs: Val, acc: Val) -> Val {
    if rs.is_none() {
        acc
    } else {
        xa_be_a64_leaf_or_regs(tail(rs), (if numberp(head(rs)) { (acc | al_wrap((1 << (head(rs) & 63)))) } else { acc }))
    }
}

/// Strip the RA-emitted frame of a framed AArch64 clone body: `stp-pre 29 30 31 -2; mov-rr 29 31; [sub-i 31 31 S];
/// [stur-x 31 29 -8]` at entry and `mov-rr 31 29; ldp-post 29 30 31 2; ret` -> `ret` at every exit. Scans actual
/// negative `[x29, #off]` spill accesses to compute `#(body h spill-bytes)` (`h = 8`, `spill-bytes = -8 - min-neg`
/// when negative slots exist, else `h = 0, spill-bytes = 0`), or `'fail`.
pub fn xa_be_a64_leaf_ra_unframe(xs: Val) -> Val {
    if (!(pairp(xs) && (head(xs) == vec![sym("stp-pre"), 29, 30, 31, -2]))) {
        vec![xs, 0, 0]
    } else if (!(pairp(tail(xs)) && (nth(1, xs) == vec![sym("mov-rr"), 29, 31]))) {
        sym("fail")
    } else {
        let r1 = tail(tail(xs));
        let s = if (pairp(r1) &&
                pairp(head(r1)) &&
                al_eq(head(head(r1)), sym("sub-i")) &&
                (nth(1, head(r1)) == 31) &&
                (nth(2, head(r1)) == 31) &&
                numberp(nth(3, head(r1)))) {
            nth(3, head(r1))
        } else {
            0
        };
        let r2 = (if (s > 0) { tail(r1) } else { r1 });
        let r3 = (if (pairp(r2) && (head(r2) == vec![sym("stur-x"), 31, 29, -8])) { tail(r2) } else { r2 });
        let body = xa_be_a64_leaf_unframe_exits(r3, None);
        let mneg = xa_be_a64_leaf_min_neg_fp(body, 0);
        if ((!((s & 15) == 0)) || (s > 2048) || al_eq(mneg, sym("bad"))) {
            sym("fail")
        } else if (mneg < 0) {
            vec![body, 8, al_wrap((-8 - mneg))]
        } else {
            vec![body, 0, 0]
        }
    }
}

/// Replace every `mov-rr 31 29; ldp-post 29 30 31 2; ret` exit with plain `(ret)`.
pub fn xa_be_a64_leaf_unframe_exits(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if ((head(xs) == vec![sym("mov-rr"), 31, 29]) &&
        pairp(tail(xs)) &&
        (nth(1, xs) == vec![sym("ldp-post"), 29, 30, 31, 2]) &&
        pairp(tail(tail(xs))) &&
        (nth(2, xs) == vec![sym("ret")])) {
        xa_be_a64_leaf_unframe_exits(tail(tail(tail(xs))), cons(vec![sym("ret")], acc))
    } else {
        xa_be_a64_leaf_unframe_exits(tail(xs), cons(head(xs), acc))
    }
}

/// Minimum negative `[x29, #off]` offset used in xs (0 if none, `'bad` on misaligned or header slot `-8`).
pub fn xa_be_a64_leaf_min_neg_fp(xs: Val, mn: Val) -> Val {
    if xs.is_none() {
        mn
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { None });
        if (al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("ldur-x"), sym("stur-x"), sym("ldur-d"), sym("stur-d")]))) &&
            (nth(2, ins) == 29) &&
            numberp(nth(3, ins)) &&
            (nth(3, ins) < 0)) {
            let off = nth(3, ins);
            if ((!((off & 7) == 0)) || (off > -16) || (off < -256)) {
                sym("bad")
            } else {
                xa_be_a64_leaf_min_neg_fp(tail(xs), (if (off < mn) { off } else { mn }))
            }
        } else {
            xa_be_a64_leaf_min_neg_fp(tail(xs), mn)
        }
    }
}

/// Remap ONLY negative private `[x29, #off]` RA spill slots by `delta`; positive `[x29, #16+slot]` loads stay intact.
pub fn xa_be_a64_leaf_remap_spills(xs: Val, delta: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { None });
        xa_be_a64_leaf_remap_spills(tail(xs), delta, cons(
            if (al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("ldur-x"), sym("stur-x"), sym("ldur-d"), sym("stur-d")]))) &&
                    (nth(2, ins) == 29) &&
                    numberp(nth(3, ins)) &&
                    (nth(3, ins) < 0)) {
                vec![op, nth(1, ins), 29, al_wrap((nth(3, ins) + delta))]
            } else {
                ins
            },
            acc
        ))
    }
}

/// True when AArch64 MIR list xs references private slot `[x29, #off]`.
pub fn xa_be_a64_leaf_uses_fp_off_p(xs: Val, off: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&({
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { None });
        if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("ldur-x"), sym("stur-x"), sym("ldur-d"), sym("stur-d")]))) {
            ((nth(2, ins) == 29) && (nth(3, ins) == off))
        } else {
            None
        }
    })) {
        true
    } else {
        xa_be_a64_leaf_uses_fp_off_p(tail(xs), off)
    }
}

/// AArch64 MIR clone of a unified leaf body with optional RA spill unframing and Wave 4A-3 `stk-desc`:
/// returns `#(body tier used-cs spill h)` or nil.
pub fn xa_be_a64_leaf_clone_u_ex(ir: Val, flbl: Val, c_sym: Val, fixr: Val, ngpr: Val, nfpr: Val, ret_ty: Val, cs_p: Val, mem_p: Val, spill_p: Val, stk_desc: Val) -> Val {
    let bail = xa_be_leaf_bail_lbl(c_sym);
    let stk_p = pairp(stk_desc);
    let rest0 = if (pairp(ir) && (head(ir) == vec![sym("lbl"), flbl])) {
        xa_be_a64_leaf_strip_dbg(tail(ir), None)
    } else {
        sym("fail")
    };
    let body_raw = if (al_eq(rest0, sym("fail")) || (xa_list_len(rest0) > 2048)) {
        sym("fail")
    } else {
        xa_be_a64_leaf_strip_mv(xa_be_a64_leaf_stack_tail(rest0), None)
    };
    let uf = (if al_eq(body_raw, sym("fail")) { sym("fail") } else { (if (al_truthy(&(spill_p)) || al_truthy(&(stk_p))) { xa_be_a64_leaf_ra_unframe(body_raw) } else { vec![body_raw, 0, 0] }) });
    let rest = (if al_eq(uf, sym("fail")) { sym("fail") } else { uf[0] });
    if al_eq(rest, sym("fail")) {
        None
    } else {
        let body = xa_be_a64_leaf_strip_head(rest, fixr, None);
        let labels = xa_be_a64_leaf_labels(
            body,
            0,
            HashMap::new(),
            map_put(map_put(HashMap::new(), flbl.to_string(), true), bail, true)
        );
        let code = xa_air_list_to_vec(body);
        let amask = xa_be_a64_leaf_gmask(cs_p);
        let mo = if ((uf[2] > 0) || al_truthy(&(stk_p))) {
            vec![mem_p, al_wrap((0 - al_wrap((uf[1] + uf[2])))), al_wrap((0 - uf[1])), stk_desc]
        } else {
            mem_p
        };
        let init = vec![al_wrap((al_wrap((1 << (ngpr & 63))) - 1)), al_wrap((al_wrap((1 << (nfpr & 63))) - 1)), 0];
        let seen = if al_eq(labels, sym("fail")) {
            sym("fail")
        } else {
            xa_be_a64_leaf_u_walk(code, labels, vec![cons(0, init)], HashMap::new(), ret_ty, bail, amask, mo)
        };
        if al_eq(seen, sym("fail")) {
            None
        } else {
            let out = xa_be_a64_leaf_u_emit(code, 0, labels, seen, concat(".Llf_a64_", c_sym.len().to_string(), "_", c_sym, "_"), bail, vec![vec![sym("lbl"), concat(".Lleaf_a64_", c_sym)]]);
            let mneg = (if al_truthy(&(stk_p)) { xa_be_a64_leaf_min_neg_fp(out, 0) } else { 0 });
            let spill1 = (if (!al_truthy(&(stk_p))) { uf[2] } else { (if (numberp(mneg) && (mneg < 0)) { al_wrap((-8 - mneg)) } else { 0 }) });
            let h1 = (if (!al_truthy(&(stk_p))) { uf[1] } else { (if (numberp(mneg) && (mneg < 0)) { 8 } else { 0 }) });
            if (al_eq(mneg, sym("bad")) || ((!al_truthy(&(spill_p))) && (spill1 > 0))) {
                None
            } else {
                vec![
                    out,
                    (if (xa_be_a64_leaf_bail_refs(out, bail, 0) > 0) { 2 } else { 1 }),
                    xa_be_leaf_used_cs(vec![19, 20, 21, 22, 23, 24, 25, 26, 27], xa_be_a64_leaf_gw_mask(out, 0), None),
                    spill1,
                    h1
                ]
            }
        }
    }
}

/// Number of branches to the bailout label left in an AArch64 swept stream.
pub fn xa_be_a64_leaf_bail_refs(xs: Val, bail: Val, n: Val) -> Val {
    if xs.is_none() {
        n
    } else if (xa_be_leaf_mir_br_lbl(head(xs), "aarch64") == bail) {
        xa_be_a64_leaf_bail_refs(tail(xs), bail, al_wrap((n + 1)))
    } else {
        xa_be_a64_leaf_bail_refs(tail(xs), bail, n)
    }
}

/// True when AArch64 MIR ins may write GPR r (unknown opcodes write everything).
pub fn xa_be_a64_leaf_writes_p(ins: Val, r: Val) -> Val {
    let op = head(ins);
    if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
            sym("lbl"),
            sym("nop"),
            sym("ret"),
            sym("b"),
            sym("bcond"),
            sym("cbz"),
            sym("cbnz"),
            sym("tbz"),
            sym("tbnz"),
            sym("cmp-i"),
            sym("cmn-i"),
            sym("cmp-i12"),
            sym("cmn-i12"),
            sym("tst-bm"),
            sym("tst-bm0"),
            sym("cmp-r"),
            sym("cmp-r-asr63"),
            sym("tst-r"),
            sym("cmp-r-lsl"),
            sym("cmp-r-lsr"),
            sym("cmp-r-asr"),
            sym("tst-r-lsl"),
            sym("tst-r-lsr"),
            sym("tst-r-asr"),
            sym("ccmp-i"),
            sym("fcmp-d"),
            sym("str-x"),
            sym("str-w"),
            sym("str-h"),
            sym("str-b"),
            sym("stur-x"),
            sym("stur-w"),
            sym("stur-h"),
            sym("stur-b"),
            sym("str-d"),
            sym("str-s"),
            sym("stur-d"),
            sym("stur-s"),
            sym("str-rx"),
            sym("str-rw"),
            sym("str-rh"),
            sym("str-rb"),
            sym("str-rd"),
            sym("str-rs"),
            sym("stp-off"),
            sym("fadd-d"),
            sym("fsub-d"),
            sym("fmul-d"),
            sym("fdiv-d"),
            sym("fsqrt-d"),
            sym("frintm-d"),
            sym("frintp-d"),
            sym("frintz-d"),
            sym("fmov-dd"),
            sym("fcvt-ds"),
            sym("fcvt-sd"),
            sym("fmadd-d"),
            sym("fmsub-d"),
            sym("fmov-dx"),
            sym("scvtf-dx"),
            sym("fcsel-d"),
            sym("ldr-d"),
            sym("ldr-s"),
            sym("ldur-d"),
            sym("ldur-s"),
            sym("ldr-rd"),
            sym("ldr-rs")
        ]
    ))) {
        None
    } else if pairp(xa_be_a64_leaf_gw(ins)) {
        xa_be_x64_leaf_in_p(r, xa_be_a64_leaf_gw(ins))
    } else {
        true
    }
}

/// The 64-bit word the materialization chain ending at index p leaves in cur: a `movz` / `movn` followed by `movk`
/// writes evaluated exactly in program order (each `movk` replaces its whole halfword, so `movz x2, #1; movk x2, #0`
/// is 0; Sol R1 B1), or the decoded logical immediate of `orr cur, xzr, #bitmask`. nil when the chain is broken by any
/// other write to cur, a label, or the clone entry.
pub fn xa_be_a64_leaf_imm_word(code: Val, p: Val, cur: Val, ks: Val) -> Val {
    if (p < 0) {
        None
    } else {
        let ins = al_vec_ref(code, p);
        let op = head(ins);
        if al_eq(op, sym("lbl")) {
            None
        } else if (!(al_truthy(&(xa_be_a64_leaf_writes_p(ins, cur))))) {
            xa_be_a64_leaf_imm_word(code, al_wrap((p - 1)), cur, ks)
        } else if (al_eq(op, sym("movk")) && (nth(1, ins) == cur) && al_truthy(&(xa_be_a64_leaf_hw_ok_p(ins)))) {
            xa_be_a64_leaf_imm_word(code, al_wrap((p - 1)), cur, cons(ins, ks))
        } else if (al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("movz"), sym("movn")]))) &&
            (nth(1, ins) == cur) &&
            al_truthy(&(xa_be_a64_leaf_hw_ok_p(ins)))) {
            xa_be_a64_leaf_movk_apply(ks, {
                let v = (nth(2, ins) * xa_be_leaf_iv_pow2(al_wrap((16 * nth(3, ins)))));
                if al_eq(op, sym("movz")) {
                    v
                } else {
                    (xa_be_leaf_iv_umax() - v)
                }
            })
        } else if (ks.is_none() &&
            al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("orr-bm"), sym("orr-bm0")]))) &&
            (nth(1, ins) == cur) &&
            (nth(2, ins) == 31)) {
            xa_be_a64_leaf_bm_word((if al_eq(op, sym("orr-bm")) { 1 } else { 0 }), nth(3, ins), nth(4, ins))
        } else {
            None
        }
    }
}

pub fn xa_be_a64_leaf_hw_ok_p(ins: Val) -> Val {
    (
        (xa_list_len(ins) == 4) &&
        (
            numberp(nth(2, ins)) &&
            (
                (nth(2, ins) >= 0) &&
                ((nth(2, ins) <= 65535) && (numberp(nth(3, ins)) && ((nth(3, ins) >= 0) && (nth(3, ins) <= 3))))
            )
        )
    )
}

pub fn xa_be_a64_leaf_movk_apply(ks: Val, v: Val) -> Val {
    if ks.is_none() {
        v
    } else {
        let sc = xa_be_leaf_iv_pow2(al_wrap((16 * nth(3, head(ks)))));
        let old = al_mod(xa_be_leaf_iv_fdiv(v, sc), 65536);
        xa_be_a64_leaf_movk_apply(tail(ks), ((v - (old * sc)) + (nth(2, head(ks)) * sc)))
    }
}

/// Decoded 64-bit AArch64 logical immediate (DecodeBitMasks with sf = 1) of fields n, immr, imms, or nil when reserved.
pub fn xa_be_a64_leaf_bm_word(n: Val, immr: Val, imms: Val) -> Val {
    if (!(numberp(immr) && numberp(imms) && (immr >= 0) && (immr <= 63) && (imms >= 0) && (imms <= 63))) {
        None
    } else {
        let len_2 = xa_be_a64_leaf_hibit((al_wrap((n << 6)) | (imms ^ 63)), 6);
        if (len_2 < 1) {
            None
        } else {
            let es = al_wrap((1 << (len_2 & 63)));
            let lv = al_wrap((es - 1));
            let sv = (imms & lv);
            let r = (immr & lv);
            if (sv == lv) {
                None
            } else {
                let w = (xa_be_leaf_iv_pow2(al_wrap((sv + 1))) - 1);
                let m = (xa_be_leaf_iv_pow2(es) - 1);
                let e = al_mod((xa_be_leaf_iv_fdiv(w, xa_be_leaf_iv_pow2(r)) + (w * xa_be_leaf_iv_pow2(al_wrap((es - r))))), (m + 1));
                xa_be_a64_leaf_bm_rep(e, es, 0, 0)
            }
        }
    }
}

pub fn xa_be_a64_leaf_hibit(v: Val, k: Val) -> Val {
    if (k < 0) {
        -1
    } else if (!((v & al_wrap((1 << (k & 63)))) == 0)) {
        k
    } else {
        xa_be_a64_leaf_hibit(v, al_wrap((k - 1)))
    }
}

pub fn xa_be_a64_leaf_bm_rep(e: Val, es: Val, sh: Val, acc: Val) -> Val {
    if (sh >= 64) {
        acc
    } else {
        xa_be_a64_leaf_bm_rep(e, es, al_wrap((sh + es)), (acc + (e * xa_be_leaf_iv_pow2(sh))))
    }
}

/// True when x names an ordinary AArch64 GPR x0..x30 (register 31 is SP or XZR by encoding: never a chain link).
pub fn xa_be_a64_leaf_gpr_p(x: Val) -> Val {
    (numberp(x) && ((x >= 0) && (x <= 30)))
}

/// Inverse AArch64 condition code ("" for unknown).
pub fn xa_be_a64_leaf_inv_cc(cc: Val) -> Val {
    if (cc == "eq") {
        "ne"
    } else if (cc == "ne") {
        "eq"
    } else if (cc == "gt") {
        "le"
    } else if (cc == "le") {
        "gt"
    } else if (cc == "ge") {
        "lt"
    } else if (cc == "lt") {
        "ge"
    } else if (cc == "hi") {
        "ls"
    } else if (cc == "ls") {
        "hi"
    } else if (cc == "hs") {
        "lo"
    } else if (cc == "lo") {
        "hs"
    } else if (cc == "cs") {
        "cc"
    } else if (cc == "cc") {
        "cs"
    } else {
        ""
    }
}

/// True when AArch64 ordinary GPRs a and b (x0..x30, never reg 31 SP/XZR) hold the same value just after index p:
/// equal, or a straight-line `mov-rr a b` / `mov-rr b a` reached with zero intervening labels or writes to either.
pub fn xa_be_a64_leaf_same_val_p(code: Val, p: Val, a: Val, b: Val) -> Val {
    if (!(al_truthy(&(xa_be_a64_leaf_gpr_p(a))) && al_truthy(&(xa_be_a64_leaf_gpr_p(b))))) {
        None
    } else if (a == b) {
        true
    } else if (p < 0) {
        None
    } else {
        let ins = al_vec_ref(code, p);
        if al_eq(head(ins), sym("lbl")) {
            None
        } else if ((ins == vec![sym("mov-rr"), a, b]) || (ins == vec![sym("mov-rr"), b, a])) {
            true
        } else if (al_truthy(&(xa_be_a64_leaf_writes_p(ins, a))) || al_truthy(&(xa_be_a64_leaf_writes_p(ins, b)))) {
            None
        } else {
            xa_be_a64_leaf_same_val_p(code, al_wrap((p - 1)), a, b)
        }
    }
}

/// True when no instruction in index range [lo, hi) writes AArch64 GPR r.
pub fn xa_be_a64_leaf_no_write_in(code: Val, lo: Val, hi: Val, r: Val) -> Val {
    if (lo >= hi) {
        true
    } else if al_truthy(&(xa_be_a64_leaf_writes_p(al_vec_ref(code, lo), r))) {
        None
    } else {
        xa_be_a64_leaf_no_write_in(code, al_wrap((lo + 1)), hi, r)
    }
}

/// Reaching straight-line NZCV-defining instruction `(q . ins)` strictly before index p with ZERO intervening labels,
/// branches, or NZCV writers, or nil.
pub fn xa_be_a64_leaf_reach_nzcv_any(code: Val, p: Val) -> Val {
    xa_be_a64_leaf_rna_loop(code, al_wrap((p - 1)))
}

pub fn xa_be_a64_leaf_rna_loop(code: Val, q: Val) -> Val {
    if (q < 0) {
        None
    } else {
        let ins = al_vec_ref(code, q);
        let op = head(ins);
        if (al_eq(op, sym("lbl")) ||
            al_eq(op, sym("ret")) ||
            (!((xa_be_leaf_mir_br_lbl(ins, "aarch64")).is_none()))) {
            None
        } else if al_truthy(&(xa_be_a64_leaf_nzcv_may_write_p(ins))) {
            cons(q, ins)
        } else {
            xa_be_a64_leaf_rna_loop(code, al_wrap((q - 1)))
        }
    }
}

/// True when 4-bit NZCV immediate `nzcv` (N=8, Z=4, C=2, V=1) satisfies AArch64 condition code `cc`.
pub fn xa_be_a64_leaf_nzcv_sat_p(nzcv: Val, cc: Val) -> Val {
    let n = (!((nzcv & 8) == 0));
    let z = (!((nzcv & 4) == 0));
    let c = (!((nzcv & 2) == 0));
    let v = (!((nzcv & 1) == 0));
    if (cc == "eq") {
        z
    } else if (cc == "ne") {
        (!al_truthy(&(z)))
    } else if (cc == "le") {
        (if al_truthy(&(z)) { z } else { (!(al_eq(n, v))) })
    } else if (cc == "gt") {
        ((!al_truthy(&(z))) && al_eq(n, v))
    } else if (cc == "lt") {
        (!(al_eq(n, v)))
    } else if (cc == "ge") {
        al_eq(n, v)
    } else if (cc == "ls") {
        (if (!al_truthy(&(c))) { true } else { z })
    } else if (cc == "hi") {
        (if al_truthy(&(c)) { (!al_truthy(&(z))) } else { None })
    } else if ((cc == "lo") || (cc == "cc")) {
        (!al_truthy(&(c)))
    } else if ((cc == "hs") || (cc == "cs")) {
        c
    } else {
        None
    }
}

/// Extract the tested ordinary GPR (x0..x30, never reg 31 SP/XZR) of an AArch64 compare instruction `ti` (or nil).
pub fn xa_be_a64_leaf_cmp_reg(ti: Val) -> Val {
    let op = (if pairp(ti) { head(ti) } else { None });
    let r = (if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![sym("cmp-i"), sym("cmp-i12"), sym("cmn-i"), sym("cmn-i12"), sym("ccmp-i")]
    ))) { nth(1, ti) } else { (if (al_eq(op, sym("cmp-r")) && (nth(2, ti) == 31)) { nth(1, ti) } else { (if (al_eq(op, sym("cmp-r")) && (nth(1, ti) == 31)) { nth(2, ti) } else { None }) }) });
    if al_truthy(&(xa_be_a64_leaf_gpr_p(r))) {
        r
    } else {
        None
    }
}

/// True when reaching NZCV chain ending before `p` under condition `cc` (satisfied when `taken-p`, else falsified)
/// proves 64-bit `cur != 0` at `p`: handles direct `cmp-i`/`cmn-i`/`cmp-r xzr` (with straight-line copy alias via
/// `same-val-p`) AND peephole-fused `ccmp-i` chains (`cmp x0, #0; ccmp x1, #0, #4, gt; b.le exit` -> on fallthrough,
/// `nzcv=4` satisfies `"le"`, proving BOTH `x1 > 0` AND `gt` held on `cmp x0, #0` -> `x0 > 0`).
pub fn xa_be_a64_leaf_nz_at_p(code: Val, p: Val, cc: Val, taken_p: Val, cur: Val, fuel: Val) -> Val {
    if (fuel <= 0) {
        None
    } else {
        let rf = xa_be_a64_leaf_reach_nzcv_any(code, p);
        let q = (if al_truthy(&(rf)) { head(rf) } else { -1 });
        let ti = (if al_truthy(&(rf)) { tail(rf) } else { None });
        let op = (if al_truthy(&(ti)) { head(ti) } else { None });
        if ti.is_none() {
            None
        } else if (al_eq(op, sym("ccmp-i")) &&
            (xa_list_len(ti) == 5) &&
            al_truthy(&(xa_be_a64_leaf_gpr_p(nth(1, ti)))) &&
            numberp(nth(2, ti)) &&
            (nth(2, ti) >= 0) &&
            (nth(2, ti) <= 31) &&
            numberp(nth(3, ti)) &&
            (nth(3, ti) >= 0) &&
            (nth(3, ti) <= 15) &&
            stringp(nth(4, ti))) {
            let r2 = nth(1, ti);
            let imm2 = nth(2, ti);
            let nzcv = nth(3, ti);
            let cc1 = nth(4, ti);
            let sat = xa_be_a64_leaf_nzcv_sat_p(nzcv, cc);
            if (al_truthy(&(xa_be_x64_leaf_in_p(
                    cc,
                    vec!["eq", "ne", "le", "gt", "lt", "ge", "ls", "hi", "lo", "cc", "hs", "cs"]
                ))) &&
                al_eq(sat, (!al_truthy(&(taken_p))))) {
                al_or(
                    if al_truthy(&(xa_be_a64_leaf_no_write_in(code, al_wrap((q + 1)), p, r2))) {
                        if al_truthy(&(xa_be_a64_leaf_nz_bcond_p(vec![sym("cmp-i"), r2, imm2], cc, taken_p, r2))) {
                            xa_be_a64_leaf_same_val_p(code, al_wrap((p - 1)), r2, cur)
                        } else {
                            None
                        }
                    } else {
                        None
                    },
                    || if al_truthy(&(xa_be_a64_leaf_no_write_in(code, al_wrap((q + 1)), p, cur))) {
                        xa_be_a64_leaf_nz_at_p(code, q, cc1, true, cur, al_wrap((fuel - 1)))
                    } else {
                        None
                    }
                )
            } else {
                None
            }
        } else {
            let tr = xa_be_a64_leaf_cmp_reg(ti);
            if al_truthy(&(tr)) {
                if al_truthy(&(xa_be_a64_leaf_no_write_in(code, al_wrap((q + 1)), p, tr))) {
                    if al_truthy(&(xa_be_a64_leaf_nz_bcond_p(ti, cc, taken_p, tr))) {
                        xa_be_a64_leaf_same_val_p(code, al_wrap((p - 1)), tr, cur)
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
}

/// True when AArch64 `test-ins` feeding `bcond cc` (taken when `taken-p`, else fallthrough) proves 64-bit `cur != 0`:
/// `cmp-i`/`cmp-i12`/`cmp-r cur xzr`, `cmn-i`/`cmn-i12` (comparing against negative immediate), or `cmp-r xzr cur`.
pub fn xa_be_a64_leaf_nz_bcond_p(test_ins: Val, cc: Val, taken_p: Val, cur: Val) -> Val {
    if test_ins.is_none() {
        None
    } else {
        let ecc = (if al_truthy(&(taken_p)) { cc } else { xa_be_a64_leaf_inv_cc(cc) });
        let op = head(test_ins);
        if ((al_eq(op, sym("cmp-i")) &&
                (nth(1, test_ins) == cur) &&
                numberp(nth(2, test_ins)) &&
                (nth(2, test_ins) >= 0) &&
                (nth(2, test_ins) <= 4095)) ||
            (al_eq(op, sym("cmp-i12")) &&
                (nth(1, test_ins) == cur) &&
                numberp(nth(2, test_ins)) &&
                (nth(2, test_ins) >= 1) &&
                (nth(2, test_ins) <= 4095)) ||
            (al_eq(op, sym("cmp-r")) && (nth(1, test_ins) == cur) && (nth(2, test_ins) == 31))) {
            let c = (if al_eq(op, sym("cmp-r")) { 0 } else { (if al_eq(op, sym("cmp-i12")) { al_wrap((nth(2, test_ins) * 4096)) } else { nth(2, test_ins) }) });
            if (ecc == "ne") {
                (c == 0)
            } else if ((ecc == "gt") || (ecc == "hi")) {
                (c >= 0)
            } else if ((ecc == "ge") || (ecc == "hs") || (ecc == "cs")) {
                (c >= 1)
            } else if (ecc == "lt") {
                (c == 0)
            } else {
                None
            }
        } else if (al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("cmn-i"), sym("cmn-i12")]))) &&
            (nth(1, test_ins) == cur) &&
            numberp(nth(2, test_ins)) &&
            (nth(2, test_ins) >= 1) &&
            (nth(2, test_ins) <= 4095)) {
            ((ecc == "le") || (ecc == "lt"))
        } else if (al_eq(op, sym("cmp-r")) && (nth(1, test_ins) == 31) && (nth(2, test_ins) == cur)) {
            xa_be_x64_leaf_in_p(ecc, vec!["ne", "gt", "lt", "lo", "cc"])
        } else {
            None
        }
    }
}

/// W1/W2 backward walk for the divisor of ONE AArch64 MIR division under that division's own witness w (Section 3.4
/// (a)/(d); Sol R2-H1). W1 `('w1 . u)`: every path must reach a materialization whose exact 64-bit word is u (a
/// `movz`/`movn` + `movk` chain or an `orr` bitmask with xzr; copy links only), never a zero test. W2: every path must
/// reach a zero or ordered nonzero test whose nonzero edge leads to the division (`cbz`/`cbnz`, `tbz`/`tbnz` bit 63,
/// or reaching `cmp-i`/`cmn-i`/`cmp-r xzr`/`ccmp-i` chain + `bcond`, with straight-line copy alias), never a constant.
/// True when AArch64 instruction ins writes private frame slot `[x29 + off]` (or an unknown x29/sp store).
pub fn xa_be_a64_leaf_slot_written_p(ins: Val, off: Val) -> Val {
    let op = head(ins);
    if al_truthy(&(xa_be_x64_leaf_in_p(
            op,
            vec![
                sym("stur-x"),
                sym("stur-w"),
                sym("stur-h"),
                sym("stur-b"),
                sym("stur-d"),
                sym("stur-s"),
                sym("str-x"),
                sym("str-w"),
                sym("str-h"),
                sym("str-b"),
                sym("str-d"),
                sym("str-s"),
                sym("stp-off")
            ]
        ))) {
        (
            (
                (nth(2, ins) == 29) &&
                (
                    numberp(nth(3, ins)) &&
                    ((nth(3, ins) < al_wrap((off + 8))) && (off < al_wrap((nth(3, ins) + 8))))
                )
            ) ||
            (!(al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("stur-x"), sym("stur-d")])))))
        )
    } else {
        None
    }
}

pub fn xa_be_a64_leaf_wwalk(code: Val, preds: Val, p: Val, cur: Val, sar_p: Val, w: Val, zin: Val, seen: Val, fuel: Val) -> Val {
    if ((p < 0) || (fuel <= 0)) {
        None
    } else {
        let ins = al_vec_ref(code, p);
        let op = head(ins);
        if al_eq(op, sym("lbl")) {
            let l = nth(1, ins);
            let prev = (if seen.contains_key(l) { seen.get(l) } else { None });
            let st = cons(cur, sar_p);
            if al_truthy(&(member(st, prev))) {
                true
            } else if ((p == 0) || ((!preds.contains_key(l)) && (xa_be_leaf_mir_fall_pred(code, p, "aarch64") < 0))) {
                None
            } else {
                xa_be_a64_leaf_wpreds(code, preds, (if preds.contains_key(l) { preds.get(l) } else { None }), xa_be_leaf_mir_fall_pred(code, p, "aarch64"), cur, sar_p, w, zin, map_put(seen, l, cons(st, prev)), al_wrap((fuel - 1)))
            }
        } else if (cur < 0) {
            if (al_eq(op, sym("stur-x")) &&
                (nth(2, ins) == 29) &&
                (nth(3, ins) == cur) &&
                al_truthy(&(xa_be_a64_leaf_gpr_p(nth(1, ins))))) {
                xa_be_a64_leaf_wwalk(code, preds, al_wrap((p - 1)), nth(1, ins), sar_p, w, zin, seen, al_wrap((fuel - 1)))
            } else if al_truthy(&(xa_be_a64_leaf_slot_written_p(ins, cur))) {
                None
            } else {
                xa_be_a64_leaf_wwalk(code, preds, al_wrap((p - 1)), cur, sar_p, w, zin, seen, al_wrap((fuel - 1)))
            }
        } else if (al_truthy(&(xa_be_leaf_w2_p(w))) &&
            al_eq(op, sym("cbz")) &&
            al_truthy(&(xa_be_a64_leaf_same_val_p(code, al_wrap((p - 1)), nth(1, ins), cur)))) {
            true
        } else if (al_truthy(&(xa_be_leaf_w2_p(w))) &&
            al_eq(op, sym("tbz")) &&
            (nth(2, ins) == 63) &&
            al_truthy(&(xa_be_a64_leaf_same_val_p(code, al_wrap((p - 1)), nth(1, ins), cur)))) {
            true
        } else if (al_truthy(&(xa_be_leaf_w2_p(w))) &&
            al_eq(op, sym("bcond")) &&
            al_truthy(&(xa_be_a64_leaf_nz_at_p(code, p, nth(1, ins), None, cur, 8)))) {
            true
        } else if (al_eq(op, sym("cbnz")) && (nth(1, ins) == cur)) {
            None
        } else if (!(al_truthy(&(xa_be_a64_leaf_writes_p(ins, cur))))) {
            xa_be_a64_leaf_wwalk(code, preds, al_wrap((p - 1)), cur, sar_p, w, zin, seen, al_wrap((fuel - 1)))
        } else if (al_eq(op, sym("mov-rr")) && al_truthy(&(xa_be_a64_leaf_gpr_p(nth(2, ins))))) {
            xa_be_a64_leaf_wwalk(code, preds, al_wrap((p - 1)), nth(2, ins), sar_p, w, zin, seen, al_wrap((fuel - 1)))
        } else if (al_eq(op, sym("ldur-x")) && (nth(2, ins) == 29) && numberp(nth(3, ins)) && (nth(3, ins) < 0)) {
            xa_be_a64_leaf_wwalk(code, preds, al_wrap((p - 1)), nth(3, ins), sar_p, w, zin, seen, al_wrap((fuel - 1)))
        } else if (al_eq(op, sym("sbfm")) &&
            (nth(3, ins) == 3) &&
            (nth(4, ins) == 63) &&
            (!al_truthy(&(sar_p))) &&
            al_truthy(&(xa_be_leaf_sar_ok_p(w))) &&
            al_truthy(&(xa_be_a64_leaf_gpr_p(nth(2, ins)))) &&
            al_truthy(&(xa_be_a64_leaf_zwalk(code, preds, al_wrap((p - 1)), nth(2, ins), zin, HashMap::new(), 256)))) {
            xa_be_a64_leaf_wwalk(code, preds, al_wrap((p - 1)), nth(2, ins), true, w, zin, seen, al_wrap((fuel - 1)))
        } else if al_truthy(&(sar_p)) {
            None
        } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("movz"), sym("movn"), sym("movk"), sym("orr-bm"), sym("orr-bm0")]))) {
            xa_be_leaf_w1_word_ok_p(xa_be_a64_leaf_imm_word(code, p, cur, None), w)
        } else {
            None
        }
    }
}

/// Every predecessor of a label must reach a witness: under W2 a `cbnz cur`, `tbnz cur #63`, or reaching nonzero
/// `bcond` / `ccmp-i` chain edge is one; a `cbz cur` or zero-test `b.eq` edge into the label is rejected; other
/// branches (and, under W1, every zero-test edge) and the fallthrough continue the walk.
pub fn xa_be_a64_leaf_wpreds(code: Val, preds: Val, js: Val, fp: Val, cur: Val, sar_p: Val, w: Val, zin: Val, seen: Val, fuel: Val) -> Val {
    if js.is_none() {
        if (fp >= 0) {
            xa_be_a64_leaf_wwalk(code, preds, fp, cur, sar_p, w, zin, seen, fuel)
        } else {
            true
        }
    } else {
        let j = head(js);
        let b = al_vec_ref(code, j);
        let rf = if ((cur >= 0) && al_eq(head(b), sym("bcond"))) {
            xa_be_a64_leaf_reach_nzcv_any(code, j)
        } else {
            None
        };
        let ti = (if al_truthy(&(rf)) { tail(rf) } else { None });
        if al_truthy(&((if ((cur >= 0) &&
                al_truthy(&(xa_be_leaf_w2_p(w))) &&
                al_eq(head(b), sym("cbnz")) &&
                al_truthy(&(xa_be_a64_leaf_same_val_p(code, al_wrap((j - 1)), nth(1, b), cur)))) { true } else { (if ((cur >= 0) &&
                al_truthy(&(xa_be_leaf_w2_p(w))) &&
                al_eq(head(b), sym("tbnz")) &&
                (nth(2, b) == 63) &&
                al_truthy(&(xa_be_a64_leaf_same_val_p(code, al_wrap((j - 1)), nth(1, b), cur)))) { true } else { (if ((cur >= 0) &&
                al_truthy(&(xa_be_leaf_w2_p(w))) &&
                al_eq(head(b), sym("bcond")) &&
                al_truthy(&(xa_be_a64_leaf_nz_at_p(code, j, nth(1, b), true, cur, 8)))) { true } else { (if ((cur >= 0) && al_eq(head(b), sym("cbz")) && (nth(1, b) == cur)) { None } else { (if ((cur >= 0) &&
                al_eq(head(b), sym("bcond")) &&
                (nth(1, b) == "eq") &&
                (ti.is_none() ||
                    al_eq(head(ti), sym("ccmp-i")) ||
                    (ti == vec![sym("cmp-i"), cur, 0]) ||
                    (ti == vec![sym("cmp-r"), cur, 31]) ||
                    (ti == vec![sym("cmp-r"), 31, cur]))) { None } else { xa_be_a64_leaf_wwalk(code, preds, al_wrap((j - 1)), cur, sar_p, w, zin, seen, fuel) }) }) }) }) }))) {
            xa_be_a64_leaf_wpreds(code, preds, tail(js), fp, cur, sar_p, w, zin, seen, fuel)
        } else {
            None
        }
    }
}

/// MIR low3-zero proof for the AArch64 `asr #3` link (Sol R2-H1): true when GPR r holds a word whose low 3 bits are zero
/// just after index p on EVERY path. Seeds: the clone entry (index 0, never a branch target) holds a tagged word in exactly
/// the entry registers zin (packed by `lsl #3`), `lsl #sh` (`ubfm d, s, (imms + 1) mod 64, imms`) with sh = 63 - imms >= 3,
/// and a materialized word divisible by 8. Transfers: `mov-rr`, `lsl` by a smaller count, `neg`, `and` with a Z operand or a
/// bitmask divisible by 8, `add`/`sub` of an immediate divisible by 8 (any `add-i12`/`sub-i12`), `add`/`sub`/`orr`/`eor` of Z
/// operands (a shifted second operand counts as Z for a shift >= 3), `mul` with a Z factor. Anything else fails closed.
pub fn xa_be_a64_leaf_zwalk(code: Val, preds: Val, p: Val, r: Val, zin: Val, seen: Val, fuel: Val) -> Val {
    if ((p < 0) || (fuel <= 0) || (!al_truthy(&(xa_be_a64_leaf_gpr_p(r))))) {
        None
    } else {
        let ins = al_vec_ref(code, p);
        let op = head(ins);
        if al_eq(op, sym("lbl")) {
            let l = nth(1, ins);
            let prev = (if seen.contains_key(l) { seen.get(l) } else { None });
            let fp = xa_be_leaf_mir_fall_pred(code, p, "aarch64");
            if al_truthy(&(member(r, prev))) {
                true
            } else if (p == 0) {
                (if (!preds.contains_key(l)) { xa_be_x64_leaf_in_p(r, zin) } else { None })
            } else if ((!preds.contains_key(l)) && (fp < 0)) {
                None
            } else {
                xa_be_a64_leaf_zpreds(code, preds, (if preds.contains_key(l) { preds.get(l) } else { None }), fp, r, zin, map_put(seen, l, cons(r, prev)), al_wrap((fuel - 1)))
            }
        } else if (!(al_truthy(&(xa_be_a64_leaf_writes_p(ins, r))))) {
            xa_be_a64_leaf_zwalk(code, preds, al_wrap((p - 1)), r, zin, seen, al_wrap((fuel - 1)))
        } else if (!(nth(1, ins) == r)) {
            None
        } else {
            xa_be_a64_leaf_zdef(code, preds, p, ins, op, r, zin, seen, al_wrap((fuel - 1)), (fuel >> 1))
        }
    }
}

pub fn xa_be_a64_leaf_zpreds(code: Val, preds: Val, js: Val, fp: Val, r: Val, zin: Val, seen: Val, fuel: Val) -> Val {
    if js.is_none() {
        (if (fp < 0) { true } else { xa_be_a64_leaf_zwalk(code, preds, fp, r, zin, seen, fuel) })
    } else {
        if al_truthy(&(xa_be_a64_leaf_zwalk(code, preds, head(js), r, zin, seen, fuel))) {
            xa_be_a64_leaf_zpreds(code, preds, tail(js), fp, r, zin, seen, fuel)
        } else {
            None
        }
    }
}

/// Low3-zero transfer of the AArch64 instruction ins at index p writing r (its destination); a binary operation splits
/// the fuel h between its two operand walks.
pub fn xa_be_a64_leaf_zdef(code: Val, preds: Val, p: Val, ins: Val, op: Val, r: Val, zin: Val, seen: Val, f1: Val, h: Val) -> Val {
    let a = nth(2, ins);
    let b = nth(3, ins);
    let q = al_wrap((p - 1));
    if al_eq(op, sym("mov-rr")) {
        xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, f1)
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("movz"), sym("movn"), sym("movk"), sym("orr-bm"), sym("orr-bm0")]))) {
        let v = xa_be_a64_leaf_imm_word(code, p, r, None);
        (numberp(v) && (al_mod(v, 8) == 0))
    } else if al_eq(op, sym("ubfm")) {
        if numberp(b) {
            if numberp(nth(4, ins)) {
                if (b == (al_wrap((nth(4, ins) + 1)) & 63)) {
                    if (al_wrap((63 - nth(4, ins))) >= 3) {
                        true
                    } else {
                        xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, f1)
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
    } else if al_eq(op, sym("neg-r")) {
        xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, f1)
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("and-bm"), sym("and-bm0")]))) {
        let v = xa_be_a64_leaf_bm_word((if al_eq(op, sym("and-bm")) { 1 } else { 0 }), b, nth(4, ins));
        if (numberp(v) && (al_mod(v, 8) == 0)) {
            true
        } else {
            xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, f1)
        }
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("add-i"), sym("sub-i")]))) {
        if numberp(b) {
            if (al_mod(b, 8) == 0) {
                xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, f1)
            } else {
                None
            }
        } else {
            None
        }
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("add-i12"), sym("sub-i12")]))) {
        xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, f1)
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("and-r"), sym("mul")]))) {
        al_or(
            xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, h),
            || xa_be_a64_leaf_zwalk(code, preds, q, b, zin, seen, h)
        )
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("add-r"), sym("sub-r"), sym("orr-r"), sym("eor-r")]))) {
        if al_truthy(&(xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, h))) {
            xa_be_a64_leaf_zwalk(code, preds, q, b, zin, seen, h)
        } else {
            None
        }
    } else if al_eq(op, sym("csel")) {
        if al_truthy(&((if (a == 31) { true } else { xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, h) }))) {
            (if (b == 31) { true } else { xa_be_a64_leaf_zwalk(code, preds, q, b, zin, seen, h) })
        } else {
            None
        }
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![sym("add-r-lsl"), sym("sub-r-lsl"), sym("orr-r-lsl"), sym("eor-r-lsl")]
    ))) {
        if numberp(nth(4, ins)) {
            if al_truthy(&(xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, h))) {
                (if (nth(4, ins) >= 3) { true } else { xa_be_a64_leaf_zwalk(code, preds, q, b, zin, seen, h) })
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

/// Operand binding (Section 3.4 (a); Sol R2-H1): true when register r holds, just after index p on EVERY path, the value
/// of the AIR operand location loc recorded in the division's identity tag: `(imm . u)` a materialization of the exact
/// word u reached through `mov-rr` copies; `(gpr . g)` a `mov-rr` copy chain that reads g, or copies its value into g, at a
/// point after which g is never rewritten on the way to the division. Any other write of the chain, a revisited label, or
/// the entry fails.
pub fn xa_be_a64_leaf_bind_p(code: Val, preds: Val, p: Val, r: Val, loc: Val) -> Val {
    if pairp(loc) {
        if al_truthy(&(xa_be_x64_leaf_in_p(head(loc), vec![sym("imm"), sym("gpr")]))) {
            if numberp(tail(loc)) {
                if al_truthy(&(xa_be_a64_leaf_gpr_p(r))) {
                    xa_be_a64_leaf_bwalk(code, preds, p, r, loc, None, HashMap::new(), 512)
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

pub fn xa_be_a64_leaf_bwalk(code: Val, preds: Val, p: Val, cur: Val, loc: Val, dirty: Val, seen: Val, fuel: Val) -> Val {
    if (al_eq(head(loc), sym("gpr")) && (cur == tail(loc)) && (!al_truthy(&(dirty)))) {
        true
    } else if ((p < 0) || (fuel <= 0)) {
        None
    } else {
        let ins = al_vec_ref(code, p);
        let op = head(ins);
        if al_eq(op, sym("lbl")) {
            let l = nth(1, ins);
            let fp = xa_be_leaf_mir_fall_pred(code, p, "aarch64");
            if (seen.contains_key(l) || (p == 0) || ((!preds.contains_key(l)) && (fp < 0))) {
                None
            } else {
                xa_be_a64_leaf_bpreds(code, preds, (if preds.contains_key(l) { preds.get(l) } else { None }), fp, cur, loc, dirty, map_put(seen, l, true), al_wrap((fuel - 1)))
            }
        } else if ((!al_truthy(&(dirty))) &&
            al_eq(head(loc), sym("gpr")) &&
            (ins == vec![sym("mov-rr"), tail(loc), cur])) {
            true
        } else if (!(al_truthy(&(xa_be_a64_leaf_writes_p(ins, cur))))) {
            xa_be_a64_leaf_bwalk(code, preds, al_wrap((p - 1)), cur, loc, if al_truthy(&(dirty)) {
                dirty
            } else {
                (if al_eq(head(loc), sym("gpr")) { xa_be_a64_leaf_writes_p(ins, tail(loc)) } else { None })
            }, seen, al_wrap((fuel - 1)))
        } else if (al_eq(op, sym("mov-rr")) && al_truthy(&(xa_be_a64_leaf_gpr_p(nth(2, ins))))) {
            xa_be_a64_leaf_bwalk(code, preds, al_wrap((p - 1)), nth(2, ins), loc, dirty, seen, al_wrap((fuel - 1)))
        } else if (al_eq(head(loc), sym("imm")) &&
            al_truthy(&(xa_be_x64_leaf_in_p(op, vec![sym("movz"), sym("movn"), sym("movk"), sym("orr-bm"), sym("orr-bm0")])))) {
            let v = xa_be_a64_leaf_imm_word(code, p, cur, None);
            (numberp(v) && (v == tail(loc)))
        } else {
            None
        }
    }
}

pub fn xa_be_a64_leaf_bpreds(code: Val, preds: Val, js: Val, fp: Val, cur: Val, loc: Val, dirty: Val, seen: Val, fuel: Val) -> Val {
    if js.is_none() {
        if (fp < 0) {
            true
        } else {
            xa_be_a64_leaf_bwalk(code, preds, fp, cur, loc, dirty, seen, fuel)
        }
    } else {
        if al_truthy(&(xa_be_a64_leaf_bwalk(code, preds, head(js), cur, loc, dirty, seen, fuel))) {
            xa_be_a64_leaf_bpreds(code, preds, tail(js), fp, cur, loc, dirty, seen, fuel)
        } else {
            None
        }
    }
}

/// Check every sdiv/udiv of the swept AArch64 clone (Sol R2-H1) against the validator's per-division witness table wits
/// (`(name kind . val)` records), with zin the tagged entry registers: every division must carry the identity tag
/// `(xa-div name aloc bloc)` and name a distinct AIR division whose own record is W1 or W2 (never `'none`); its dividend
/// and divisor registers must be bound to that division's AIR operand locations; and the divisor must satisfy exactly
/// that witness. `udiv32` and `bl rt_div_zero` never pass the allowlist.
pub fn xa_be_a64_leaf_div_ok_p(body: Val, wits: Val, zin: Val) -> Val {
    let code = xa_air_list_to_vec(body);
    xa_be_a64_leaf_div_scan(code, xa_be_leaf_mir_preds(code, 0, "aarch64", HashMap::new()), 0, wits, zin, HashMap::new())
}

pub fn xa_be_a64_leaf_div_scan(code: Val, preds: Val, i: Val, wits: Val, zin: Val, done: Val) -> Val {
    if (i >= code.len()) {
        true
    } else {
        let ins = al_vec_ref(code, i);
        if al_eq(head(ins), sym("udiv32")) {
            None
        } else if al_truthy(&(xa_be_x64_leaf_in_p(head(ins), vec![sym("sdiv"), sym("udiv")]))) {
            let tag = (if (xa_list_len(ins) == 5) { nth(4, ins) } else { None });
            let nm = (if al_truthy(&(xa_be_leaf_div_tag_p(tag))) { nth(1, tag) } else { None });
            let w = if (al_truthy(&(nm)) && (!done.contains_key(nm))) {
                xa_be_leaf_wit_of(wits, nm)
            } else {
                None
            };
            if al_truthy(&(w)) {
                if al_truthy(&(xa_be_a64_leaf_gpr_p(nth(2, ins)))) {
                    if al_truthy(&(xa_be_a64_leaf_gpr_p(nth(3, ins)))) {
                        if al_truthy(&(xa_be_a64_leaf_bind_p(code, preds, al_wrap((i - 1)), nth(2, ins), nth(2, tag)))) {
                            if al_truthy(&(xa_be_a64_leaf_bind_p(code, preds, al_wrap((i - 1)), nth(3, ins), nth(3, tag)))) {
                                if al_truthy(&(xa_be_a64_leaf_wwalk(code, preds, al_wrap((i - 1)), nth(3, ins), None, w, zin, HashMap::new(), 512))) {
                                    xa_be_a64_leaf_div_scan(code, preds, al_wrap((i + 1)), wits, zin, map_put(done, nm, true))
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
            xa_be_a64_leaf_div_scan(code, preds, al_wrap((i + 1)), wits, zin, done)
        }
    }
}

/// Raw-argument registers `(kind . reg)` of params on AArch64: x0..x7 and d0..d7 in classification order.
pub fn xa_be_a64_leaf_arg_regs(params: Val, gi: Val, fi: Val, acc: Val) -> Val {
    if params.is_none() {
        reverse(acc)
    } else if (xa_be_x64_param_fty(head(params)) == "f64") {
        xa_be_a64_leaf_arg_regs(tail(params), gi, al_wrap((fi + 1)), cons(cons(sym("f"), fi), acc))
    } else {
        xa_be_a64_leaf_arg_regs(tail(params), al_wrap((gi + 1)), fi, cons(cons(sym("g"), gi), acc))
    }
}

/// Callee-saved pair stores (store-p) or loads via [x29, #-16*(i+1)]: `stp/ldp <cs_2i>, <cs_2i+1>`, the trailing odd
/// register paired with xzr (MIR register 31).
pub fn xa_be_a64_leaf_cs_pairs(cs: Val, store_p: Val, off: Val, acc: Val) -> Val {
    if cs.is_none() {
        reverse(acc)
    } else {
        let r2 = (if pairp(tail(cs)) { head(tail(cs)) } else { 31 });
        xa_be_a64_leaf_cs_pairs((if pairp(tail(cs)) { tail(tail(cs)) } else { None }), store_p, al_wrap((off - 16)), cons(
            vec![
                (if al_truthy(&(store_p)) { sym("stp-off") } else { sym("ldp-off") }),
                head(cs),
                r2,
                29,
                al_div(al_wrap((off - 16)), 8)
            ],
            acc
        ))
    }
}

/// Raw-argument slot stores (`stur-x`/`stur-d`) or reloads (`ldur-x`/`ldur-d`) via [x29, #off].
pub fn xa_be_a64_leaf_slot_moves(saves: Val, store_p: Val, acc: Val) -> Val {
    if saves.is_none() {
        reverse(acc)
    } else {
        let s = head(saves);
        let g_p = al_eq(nth(0, s), sym("g"));
        xa_be_a64_leaf_slot_moves(tail(saves), store_p, cons(
            vec![
                (if (al_truthy(&(store_p)) && al_truthy(&(g_p))) { sym("stur-x") } else { (if al_truthy(&(store_p)) { sym("stur-d") } else { (if al_truthy(&(g_p)) { sym("ldur-x") } else { sym("ldur-d") }) }) }),
                nth(1, s),
                29,
                nth(2, s)
            ],
            acc
        ))
    }
}

/// Framed prologue: allocate first when N > 0 (omit redundant `sub sp, sp, #0`), then save every callee-saved pair
/// and the Tier-2 raw arguments above the new sp.
pub fn xa_be_a64_leaf_prologue(d: Val) -> Val {
    let n = xa_be_leaf_desc_n(d);
    xa_append_fast(
        if (n > 0) {
            vec![
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, n]
            ]
        } else {
            vec![vec![sym("stp-pre"), 29, 30, 31, -2], vec![sym("mov-rr"), 29, 31]]
        },
        xa_append_fast(
            xa_be_a64_leaf_cs_pairs(xa_be_leaf_desc_cs(d), true, 0, None),
            if al_truthy(&(xa_be_leaf_desc_raw_p(d))) {
                xa_be_a64_leaf_slot_moves(xa_be_leaf_desc_saves(d), true, None)
            } else {
                None
            }
        )
    )
}

/// Framed epilogue ending in tail: `ldp <cs>` pairs, `mov sp, x29; ldp x29, x30, [sp], #16; tail`.
pub fn xa_be_a64_leaf_epilogue(d: Val, tail_2: Val) -> Val {
    xa_append_fast(
        xa_be_a64_leaf_cs_pairs(xa_be_leaf_desc_cs(d), None, 0, None),
        vec![vec![sym("mov-rr"), 31, 29], vec![sym("ldp-post"), 29, 30, 31, 2], tail_2]
    )
}

/// Tier-2 bailout stub: restore the raw arguments (all above sp), the epilogue, `b xa_lf_slow_<c-sym>`.
pub fn xa_be_a64_leaf_bail_stub(d: Val, c_sym: Val) -> Val {
    cons(
        vec![sym("lbl"), xa_be_leaf_bail_lbl(c_sym)],
        xa_append_fast(
            xa_be_a64_leaf_slot_moves(xa_be_leaf_desc_saves(d), None, None),
            xa_be_a64_leaf_epilogue(d, vec![sym("b"), xa_be_leaf_slow_lbl(c_sym)])
        )
    )
}

/// Replace every `ret` of a framed clone body with the epilogue.
pub fn xa_be_a64_leaf_frame_rets(body: Val, d: Val, acc: Val) -> Val {
    if body.is_none() {
        reverse(acc)
    } else if (al_truthy(&(xa_be_leaf_desc_framed_p(d))) && (head(body) == vec![sym("ret")])) {
        xa_be_a64_leaf_frame_rets(tail(body), d, xa_rev_prepend(xa_be_a64_leaf_epilogue(d, vec![sym("ret")]), acc))
    } else {
        xa_be_a64_leaf_frame_rets(tail(body), d, cons(head(body), acc))
    }
}

/// The complete `xa_lf_fast_<c-sym>` body (label, prologue, raw-entry packing, clone, Tier-2 stub).
pub fn xa_be_a64_leaf_fast_body(c_sym: Val, body: Val, d: Val, tier: Val, pack: Val) -> Val {
    cons(
        vec![sym("lbl"), xa_be_leaf_fast_lbl(c_sym)],
        xa_append_fast(
            (if al_truthy(&(xa_be_leaf_desc_framed_p(d))) { xa_be_a64_leaf_prologue(d) } else { None }),
            xa_append_fast(
                pack,
                xa_append_fast(
                    xa_be_a64_leaf_frame_rets(body, d, None),
                    (if (tier == 2) { xa_be_a64_leaf_bail_stub(d, c_sym) } else { None })
                )
            )
        )
    )
}

/// Final-stream structural check: exact prologue; every `ret` / `b xa_lf_slow_<c-sym>` right after the exact
/// epilogue; bailout label defined iff Tier 2; branches resolve; every restore reads above sp (all [x29, #-off]).
pub fn xa_be_a64_leaf_final_ok_p(fast: Val, d: Val, tier: Val, c_sym: Val) -> Val {
    let code = xa_air_list_to_vec(fast);
    let lbls = xa_be_leaf_mir_labels(code, 0, sym("lbl"), HashMap::new());
    let slow = xa_be_leaf_slow_lbl(c_sym);
    let epi_n = al_wrap(((al_wrap((xa_list_len(xa_be_leaf_desc_cs(d)) + 1)) >> 1) + 2));
    if (code[0] == vec![sym("lbl"), xa_be_leaf_fast_lbl(c_sym)]) {
        if al_truthy(&(xa_be_leaf_mir_cap_ok_p(fast, 0))) {
            if al_truthy(&(xa_be_leaf_prefix_eq_p(
                    code,
                    1,
                    (if al_truthy(&(xa_be_leaf_desc_framed_p(d))) { xa_be_a64_leaf_prologue(d) } else { None })
                ))) {
                if al_truthy(&(if (tier == 2) {
                        lbls.contains_key(xa_be_leaf_bail_lbl(c_sym))
                    } else {
                        (!lbls.contains_key(xa_be_leaf_bail_lbl(c_sym)))
                    })) {
                    xa_be_a64_leaf_final_scan(code, 0, lbls, d, epi_n, slow)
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

pub fn xa_be_a64_leaf_final_scan(code: Val, i: Val, lbls: Val, d: Val, epi_n: Val, slow: Val) -> Val {
    if (i >= code.len()) {
        true
    } else {
        let ins = al_vec_ref(code, i);
        let l = xa_be_leaf_mir_br_lbl(ins, "aarch64");
        let tail_p = (al_eq(head(ins), sym("ret")) || (al_eq(head(ins), sym("b")) && (l == slow)));
        if (l.is_none() || lbls.contains_key(l) || ((l == slow) && al_eq(head(ins), sym("b")))) {
            if al_truthy(&(if (al_truthy(&(xa_be_leaf_desc_framed_p(d))) && al_truthy(&(tail_p))) {
                    if (i >= epi_n) {
                        xa_be_leaf_prefix_eq_p(code, al_wrap((i - epi_n)), xa_be_a64_leaf_epilogue(d, ins))
                    } else {
                        None
                    }
                } else {
                    (!(al_eq(head(ins), sym("b")) && (l == slow)))
                })) {
                xa_be_a64_leaf_final_scan(code, al_wrap((i + 1)), lbls, d, epi_n, slow)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Wave 4A-3 `"leaf-c-abi"` entry parameter split on AArch64 driven by `xa-be-a64-classify-args`:
/// returns `(list reg-pairs stk-loads)` where each `stk-loads` item is `(list slot sz tag loc)`.
pub fn xa_be_a64_leaf_cabi_split(params: Val, cls_list: Val, tags: Val, loc_map: Val, vmap: Val, live_m: Val, reg_pairs: Val, stk_loads: Val) -> Val {
    if (params.is_none() || cls_list.is_none() || tags.is_none()) {
        vec![reverse(reg_pairs), reverse(stk_loads)]
    } else {
        let p = head(params);
        let e = head(cls_list);
        let tg = head(tags);
        let cls = nth(1, e);
        let slot = nth(2, e);
        let sz = nth(3, e);
        let vh = xa_air_ra_vmap_get(vmap, xa_air_v_param_name(p));
        let vid = (if vh.is_none() { -1 } else { vh });
        let loc = (if ((vid >= 0) && live_m.contains_key(vid)) { xa_be_a64_ra_loc(loc_map, vid) } else { None });
        if (cls == "gpr") {
            xa_be_a64_leaf_cabi_split(tail(params), tail(cls_list), tail(tags), loc_map, vmap, live_m, if loc.is_none() {
                reg_pairs
            } else {
                cons(cons(loc, nth(slot, vec!["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"])), reg_pairs)
            }, stk_loads)
        } else if (cls == "fpr") {
            xa_be_a64_leaf_cabi_split(tail(params), tail(cls_list), tail(tags), loc_map, vmap, live_m, if loc.is_none() {
                reg_pairs
            } else {
                cons(cons(loc, nth(slot, vec!["d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"])), reg_pairs)
            }, stk_loads)
        } else if (cls == "stack") {
            xa_be_a64_leaf_cabi_split(tail(params), tail(cls_list), tail(tags), loc_map, vmap, live_m, reg_pairs, (if loc.is_none() { stk_loads } else { cons(vec![slot, sz, tg, loc], stk_loads) }))
        } else {
            panic!("{}", concat("A64 leaf-c-abi: unexpected arg class: ", cls.to_string()));
        }
    }
}

/// Emit read-only per-tag caller-stack loads `[x29, #16 + slot]` for Wave 4A-3 `"leaf-c-abi"` (Sections 3.4, 3.8).
pub fn xa_be_a64_leaf_cabi_load_stk(stk_loads: Val, fr: Val, st: Val) -> Val {
    if stk_loads.is_none() {
        st
    } else {
        let it = head(stk_loads);
        let slot = nth(0, it);
        let tg = nth(2, it);
        let xloc = xa_be_a64_resolve_loc(nth(3, it), fr);
        let disp = al_wrap((16 + slot));
        let gpr_p = al_eq(head(xloc), sym("gpr"));
        let fpr_p = al_eq(head(xloc), sym("fpr"));
        let r = (if al_truthy(&(gpr_p)) { tail(xloc) } else { 16 });
        let st1 = (if (tg == "raw-f64") { if al_truthy(&(fpr_p)) {
            xa_be_a64_emit(vec![sym("ldr-d"), tail(xloc), 29, disp], st)
        } else {
            {
                let __th_1 = st;
                let __th_2 = xa_be_a64_emit(vec![sym("ldr-x"), 16, 29, disp], __th_1);
                xa_be_a64_store_gpr(xloc, 16, __th_2)
            }
        } } else { (if (tg == "raw-i32") { {
            let s0 = {
                let __th_1 = st;
                let __th_2 = xa_be_a64_emit(vec![sym("ldrsw-x"), r, 29, disp], __th_1);
                xa_be_a64_emit(vec![sym("ubfm"), r, r, 61, 60], __th_2)
            };
            if al_truthy(&(gpr_p)) {
                s0
            } else {
                xa_be_a64_store_gpr(xloc, 16, s0)
            }
        } } else { (if (tg == "raw-u32") { {
            let s0 = {
                let __th_1 = st;
                let __th_2 = xa_be_a64_emit(vec![sym("ldr-w"), r, 29, disp], __th_1);
                xa_be_a64_emit(vec![sym("ubfm"), r, r, 61, 60], __th_2)
            };
            if al_truthy(&(gpr_p)) {
                s0
            } else {
                xa_be_a64_store_gpr(xloc, 16, s0)
            }
        } } else { (if (tg == "raw-bool") { {
            let s0 = {
                let __th_1 = st;
                let __th_2 = xa_be_a64_emit(vec![sym("ldr-b"), r, 29, disp], __th_1);
                let __th_3 = xa_be_a64_emit(vec![sym("tst-bm"), r, 0, 7], __th_2);
                xa_be_a64_emit(vec![sym("cset"), r, "ne"], __th_3)
            };
            if al_truthy(&(gpr_p)) {
                s0
            } else {
                xa_be_a64_store_gpr(xloc, 16, s0)
            }
        } } else { (if ((tg == "raw-u64-mod") || (tg == "raw-ptr56")) { {
            let s0 = xa_be_a64_emit(vec![sym("ldr-x"), r, 29, disp], st);
            if al_truthy(&(gpr_p)) {
                s0
            } else {
                xa_be_a64_store_gpr(xloc, 16, s0)
            }
        } } else { {
            let s0 = {
                let __th_1 = st;
                let __th_2 = xa_be_a64_emit(vec![sym("ldr-x"), r, 29, disp], __th_1);
                xa_be_a64_emit(vec![sym("ubfm"), r, r, 61, 60], __th_2)
            };
            if al_truthy(&(gpr_p)) {
                s0
            } else {
                xa_be_a64_store_gpr(xloc, 16, s0)
            }
        } }) }) }) }) });
        xa_be_a64_leaf_cabi_load_stk(tail(stk_loads), fr, st1)
    }
}

/// Emit AArch64 `"leaf-c-abi"` entry parameter copies: register parcopy first, then read-only `[x29, #16 + slot]` loads.
pub fn xa_be_a64_emit_entry_params_leaf_c_abi(air_fn: Val, ra_res: Val, loc_map: Val, vmap: Val, fr: Val, target: Val, clo_self_vids: Val, plan: Val, st: Val) -> Val {
    let params = xa_air_fn_params(air_fn);
    let live_m = xa_be_a64_fr_live_m(fr);
    let sp = xa_be_a64_leaf_cabi_split(params, plan[1], plan[2], loc_map, vmap, live_m, None, None);
    let reg_pairs = xa_append_fast(nth(0, sp), xa_be_a64_clo_self_pairs(clo_self_vids, loc_map, live_m, None));
    let movs = xa_be_a64_resolve_parcopy_fast(reg_pairs);
    if (pairp(movs) && al_eq(head(movs), sym("err"))) {
        panic!("{}", concat("A64 leaf-c-abi parcopy error: ", nth(1, movs)));
    } else {
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit_parcopy_movs(movs, fr, __th_1);
        xa_be_a64_leaf_cabi_load_stk(nth(1, sp), fr, __th_2)
    }
}

/// Build the initial AArch64 caller-stack descriptor `(disp tag sz home)` from exact RA locations
/// (`'dead`, `(gpr . id)`, `(fpr . id)`, or `(mem . ra-off)`; never erased to `'reg`).
pub fn xa_be_a64_leaf_param_homes(air_fn: Val, plan: Val, loc_map: Val, vmap: Val, fr: Val) -> Val {
    xa_be_a64_leaf_param_homes_loop(xa_air_fn_params(air_fn), plan[1], plan[2], loc_map, vmap, xa_be_a64_fr_live_m(fr), fr, None)
}

pub fn xa_be_a64_leaf_param_homes_loop(params: Val, cls_list: Val, tags: Val, loc_map: Val, vmap: Val, live_m: Val, fr: Val, acc: Val) -> Val {
    if (params.is_none() || cls_list.is_none() || tags.is_none()) {
        reverse(acc)
    } else {
        let e = head(cls_list);
        let tg = head(tags);
        if (!(nth(1, e) == "stack")) {
            xa_be_a64_leaf_param_homes_loop(tail(params), tail(cls_list), tail(tags), loc_map, vmap, live_m, fr, acc)
        } else {
            let vh = xa_air_ra_vmap_get(vmap, xa_air_v_param_name(head(params)));
            let vid = (if vh.is_none() { -1 } else { vh });
            let loc = (if ((vid >= 0) && live_m.contains_key(vid)) { xa_be_a64_ra_loc(loc_map, vid) } else { None });
            let xloc = (if loc.is_none() { None } else { xa_be_a64_resolve_loc(loc, fr) });
            let home = (if xloc.is_none() { sym("dead") } else { (if al_eq(head(xloc), sym("mem")) { cons(sym("mem"), tail(xloc)) } else { (if al_eq(head(xloc), sym("gpr")) { cons(sym("gpr"), tail(xloc)) } else { (if al_eq(head(xloc), sym("fpr")) { cons(sym("fpr"), tail(xloc)) } else { sym("bad") }) }) }) });
            xa_be_a64_leaf_param_homes_loop(tail(params), tail(cls_list), tail(tags), loc_map, vmap, live_m, fr, cons(vec![al_wrap((16 + nth(2, e))), tg, nth(3, e), home], acc))
        }
    }
}

/// Raw-argument register list `(kind . reg)` for AArch64 Tier-2 `arg_save`, driven by `cls-list` (skips `"stack"`).
pub fn xa_be_a64_leaf_arg_regs_cls(cls_list: Val, acc: Val) -> Val {
    if cls_list.is_none() {
        reverse(acc)
    } else {
        let e = head(cls_list);
        let cls = nth(1, e);
        let slot = nth(2, e);
        xa_be_a64_leaf_arg_regs_cls(tail(cls_list), (if (cls == "gpr") { cons(cons(sym("g"), slot), acc) } else { (if (cls == "fpr") { cons(cons(sym("f"), slot), acc) } else { acc }) }))
    }
}

/// Register-passed tagged fixnum GPRs from `cls-list` and `tags` on AArch64 (skips `"fpr"` and `"stack"`).
pub fn xa_be_a64_leaf_fix_regs_cls(cls_list: Val, tags: Val, acc: Val) -> Val {
    if (cls_list.is_none() || tags.is_none()) {
        acc
    } else {
        let e = head(cls_list);
        let tg = head(tags);
        xa_be_a64_leaf_fix_regs_cls(tail(cls_list), tail(tags), if ((nth(1, e) == "gpr") &&
                al_truthy(&(member(tg, vec!["tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-i32", "raw-u32"])))) {
            cons(nth(2, e), acc)
        } else {
            acc
        })
    }
}

/// Classifier-driven AArch64 `c-sym` entry checks (register GPRs and read-only `[sp, #slot]` stack args) onto
/// reversed `acc`, branching to `slow` before touching any C argument register or `sp`.
pub fn xa_be_a64_leaf_check_cls(cls_list: Val, tags: Val, slow: Val, acc: Val) -> Val {
    if (cls_list.is_none() || tags.is_none()) {
        acc
    } else {
        let e = head(cls_list);
        let cls = nth(1, e);
        let slot = nth(2, e);
        let tg = head(tags);
        let a1 = (if (cls == "gpr") { (if (tg == "tagged-61-signed") { {
            let __th_1 = acc;
            let __th_2 = cons(vec![sym("sbfm"), 9, slot, 0, 60], __th_1);
            let __th_3 = cons(vec![sym("cmp-r"), slot, 9], __th_2);
            cons(vec![sym("bcond"), "ne", slow], __th_3)
        } } else { (if ((tg == "tagged-60-unsigned") || (tg == "tagged-56-ptr") || (tg == "raw-ptr56")) { {
            let __th_1 = acc;
            let __th_2 = cons(vec![sym("ubfm"), 9, slot, (if (tg == "tagged-60-unsigned") { 60 } else { 56 }), 63], __th_1);
            cons(vec![sym("cbnz"), 9, slow], __th_2)
        } } else { acc }) }) } else { (if (cls == "stack") { (if (tg == "tagged-61-signed") { {
            let __th_1 = acc;
            let __th_2 = cons(vec![sym("ldr-x"), 9, 31, slot], __th_1);
            let __th_3 = cons(vec![sym("sbfm"), 10, 9, 0, 60], __th_2);
            let __th_4 = cons(vec![sym("cmp-r"), 9, 10], __th_3);
            cons(vec![sym("bcond"), "ne", slow], __th_4)
        } } else { (if ((tg == "tagged-60-unsigned") || (tg == "tagged-56-ptr") || (tg == "raw-ptr56")) { {
            let __th_1 = acc;
            let __th_2 = cons(vec![sym("ldr-x"), 9, 31, slot], __th_1);
            let __th_3 = cons(vec![sym("ubfm"), 9, 9, (if (tg == "tagged-60-unsigned") { 60 } else { 56 }), 63], __th_2);
            cons(vec![sym("cbnz"), 9, slow], __th_3)
        } } else { acc }) }) } else { acc }) });
        xa_be_a64_leaf_check_cls(tail(cls_list), tail(tags), slow, a1)
    }
}

/// Classifier-driven in-place register tagging on AArch64 (tags `"gpr"` regs in place; `"fpr"` and `"stack"` untouched).
pub fn xa_be_a64_leaf_tag_cls(cls_list: Val, tags: Val, acc: Val) -> Val {
    if (cls_list.is_none() || tags.is_none()) {
        acc
    } else {
        let e = head(cls_list);
        let tg = head(tags);
        let a1 = if (!(nth(1, e) == "gpr")) {
            acc
        } else {
            {
                let i = nth(2, e);
                if ((tg == "tagged-61-signed") || (tg == "tagged-60-unsigned") || (tg == "tagged-56-ptr")) {
                    cons(vec![sym("ubfm"), i, i, 61, 60], acc)
                } else if ((tg == "raw-u64-mod") || (tg == "raw-ptr56")) {
                    acc
                } else if (tg == "raw-i32") {
                    let __th_1 = acc;
                    let __th_2 = cons(vec![sym("sbfm"), i, i, 0, 31], __th_1);
                    cons(vec![sym("ubfm"), i, i, 61, 60], __th_2)
                } else if (tg == "raw-u32") {
                    cons(vec![sym("ubfm"), i, i, 61, 31], acc)
                } else if (tg == "raw-bool") {
                    let __th_1 = acc;
                    let __th_2 = cons(vec![sym("tst-bm"), i, 0, 7], __th_1);
                    cons(vec![sym("cset"), i, "ne"], __th_2)
                } else {
                    acc
                }
            }
        };
        xa_be_a64_leaf_tag_cls(tail(cls_list), tail(tags), a1)
    }
}

/// Framed AArch64 RA target: x0..x15 first, then x19..x27 as allocatable scratch (the template saves the ones used).
pub fn xa_be_a64_leaf_ra_tgt_cs() -> Val {
    xa_air_ra_mk_target(
        "aarch64",
        None,
        None,
        vec![
            "x0",
            "x1",
            "x2",
            "x3",
            "x4",
            "x5",
            "x6",
            "x7",
            "x8",
            "x9",
            "x10",
            "x11",
            "x12",
            "x13",
            "x14",
            "x15",
            "x19",
            "x20",
            "x21",
            "x22",
            "x23",
            "x24",
            "x25",
            "x26",
            "x27"
        ],
        vec![
            "d0",
            "d1",
            "d2",
            "d3",
            "d4",
            "d5",
            "d6",
            "d7",
            "d16",
            "d17",
            "d18",
            "d19",
            "d20",
            "d21",
            "d22",
            "d23",
            "d24",
            "d25",
            "d26",
            "d27",
            "d28",
            "d29"
        ],
        None,
        vec!["x18", "x28", "x29", "x30", "sp", "d8", "d9", "d10", "d11", "d12", "d13", "d14", "d15"],
        vec!["x16", "x17"],
        16,
        vec!["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"],
        vec!["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"]
    )
}

/// Compile lfn for AArch64 under the explicit clone context of c-sym with optional `"leaf-c-abi"` plan: `(cons ir homes)` or nil.
pub fn xa_be_a64_leaf_u_compile_plan(lfn: Val, flbl: Val, c_sym: Val, ra_tgt: Val, plan: Val) -> Val {
    let fm = map_put(HashMap::new(), xa_air_fn_name(lfn), vec![flbl, ""]);
    let cr = xa_be_a64_compile_fn_with_tgt_sv_nhr(
        xa_be_leaf_nojt_fn(lfn, true),
        fm,
        xa_be_leaf_ctx_data_map(c_sym, plan),
        xa_cmod_new(),
        None,
        true,
        ra_tgt,
        HashMap::new(),
        None
    );
    if (al_truthy(&(xa_air_err_p(cr))) || (!((xa_cmod_xcmdata(nth(1, tail(cr)))).is_none()))) {
        None
    } else {
        let meta = nth(2, tail(cr));
        let homes = (if (pairp(meta) && (xa_list_len(meta) > 4)) { nth(4, meta) } else { None });
        cons(nth(0, tail(cr)), homes)
    }
}

/// Clone + independent MIR checks: division witness proof FIRST (proving zero divide-by-zero), then prefix
/// classification for Tier 2 (verified non-trapping sdiv/udiv stay replayable in PRE).
/// Returns `#(body tier used-cs spill h stk-desc div-ok)` with every division identity tag stripped, or nil.
pub fn xa_be_a64_leaf_u_clone_checked_ex(ir_h: Val, flbl: Val, c_sym: Val, fixr: Val, ngpr: Val, nfpr: Val, ret_ty: Val, cs_p: Val, mem_p: Val, spill_p: Val, wits: Val) -> Val {
    let ir = (if pairp(ir_h) { head(ir_h) } else { None });
    let homes = (if pairp(ir_h) { tail(ir_h) } else { None });
    let r = if ir.is_none() {
        None
    } else {
        xa_be_a64_leaf_clone_u_ex(ir, flbl, c_sym, fixr, ngpr, nfpr, ret_ty, cs_p, mem_p, spill_p, homes)
    };
    let div_ok = (if (!r.is_none()) { xa_be_a64_leaf_div_ok_p(r[0], wits, fixr) } else { None });
    if (al_truthy(&(div_ok)) &&
        (pairp(homes) ||
            (r[1] == 1) ||
            al_truthy(&(xa_be_leaf_prefix_ok_ex2_p(
                xa_air_list_to_vec(r[0]),
                "aarch64",
                xa_be_leaf_bail_lbl(c_sym),
                None,
                -256,
                0,
                None,
                true
            ))))) {
        vec![xa_be_leaf_strip_div_tags(r[0], None), r[1], r[2], r[3], r[4], homes, true]
    } else {
        None
    }
}

/// Unified AArch64 signature gate (Sections 3.1, 3.8): admits register-only signatures AND framed C-stack
/// signatures up to 16 total parameters via `xa-be-a64-classify-args`.
pub fn xa_be_a64_leaf_u_sig_p(ps: Val, rt: Val) -> Val {
    if al_truthy(&(xa_be_x64_leaf_in_p(rt, vec!["i64", "int", "u64", "i32", "u32", "bool", "void", "f64"]))) {
        if al_truthy(&(xa_be_leaf_c_params_ok_p(ps))) {
            al_or(xa_be_a64_leaf_sig_ok_2(ps, "i64", 0, 0), || (xa_list_len(ps) <= 16))
        } else {
            None
        }
    } else {
        None
    }
}

/// Unified AArch64 leaf of export d for target td (Linux, Android, Apple Darwin/iOS): `#(leaf-clone fast desc tier tags cls-list)` or nil.
pub fn xa_be_a64_leaf_u_try_td(d: Val, flbl: Val, idx: Val, td: Val) -> Val {
    let r = xa_be_a64_leaf_u_try_td_opt(d, flbl, idx, td, true);
    if (head(r).is_none() && al_truthy(&(tail(r)))) {
        head(xa_be_a64_leaf_u_try_td_opt(d, flbl, idx, td, None))
    } else {
        head(r)
    }
}

/// One driver attempt with the untagging passes enabled only when untag-p: `(clone-or-nil . retry-p)`, retry-p true
/// when the unified clone carries untagging steps (`xa-be-leaf-unbox-air-wits-mod-data-opt`), so any backend decline of
/// such a clone is retried without the untagging passes.
pub fn xa_be_a64_leaf_u_try_td_opt(d: Val, flbl: Val, idx: Val, td: Val, untag_p: Val) -> Val {
    let hit = (if idx.is_none() { None } else { idx.get(flbl) });
    let c_sym = xa_ffi_exp_c_sym(d);
    let ps = xa_ffi_exp_params(d);
    let rt = xa_ffi_exp_ret(d).to_string();
    let ok = if pairp(hit) {
        if al_truthy(&(xa_be_a64_leaf_u_sig_p(ps, rt))) {
            (string_downcase(xa_air_fn_name(head(hit)).to_string()) == string_downcase(xa_ffi_exp_alien_fn(d).to_string()))
        } else {
            None
        }
    } else {
        None
    };
    let cls_list = (if al_truthy(&(ok)) { xa_be_a64_classify_args(ps, td, 0) } else { None });
    let has_stk_p = (if al_truthy(&(ok)) { xa_be_leaf_cls_has_stack_p(cls_list) } else { None });
    let u = if (al_truthy(&(ok)) && ((!al_truthy(&(has_stk_p))) || (xa_list_len(ps) <= 16))) {
        xa_be_leaf_unbox_air_wits_mod_data_opt(
            head(hit),
            if al_truthy(&(xa_be_leaf_fn_has_calls_p(head(hit)))) {
                xa_be_leaf_idx_fn_map(idx)
            } else {
                None
            },
            ps,
            rt,
            xa_be_leaf_idx_mod_data(idx),
            untag_p
        )
    } else {
        None
    };
    cons(
        if u.is_none() {
            None
        } else {
            {
                let lfn = nth(0, u);
                let tags = nth(1, u);
                let wits = nth(2, u);
                let fplan = vec![
                    sym("leaf-c-abi"),
                    cls_list,
                    tags,
                    (if td.is_none() { xa_tgt_lookup("aarch64-linux") } else { td })
                ];
                let plan = (if al_truthy(&(has_stk_p)) { fplan } else { None });
                let eps = xa_be_leaf_entry_params(ps, tags);
                let fixr = if al_truthy(&(has_stk_p)) {
                    xa_be_a64_leaf_fix_regs_cls(cls_list, tags, None)
                } else {
                    xa_be_a64_leaf_fix_regs(eps, 0, None)
                };
                let rc = if al_truthy(&(has_stk_p)) {
                    xa_be_leaf_cls_reg_counts(cls_list, 0, 0)
                } else {
                    xa_be_leaf_count_regs(ps, 0, 0)
                };
                let rty = xa_be_leaf_clone_ret_ty(lfn);
                let mem_p = xa_be_leaf_mem_ok_p(lfn, tags);
                let r0 = xa_be_a64_leaf_u_clone_checked_ex(xa_be_a64_leaf_u_compile_plan(lfn, flbl, c_sym, xa_be_a64_leaf_ra_tgt(), plan), flbl, c_sym, fixr, head(rc), tail(rc), rty, None, mem_p, None, wits);
                let r1 = if r0.is_none() {
                    xa_be_a64_leaf_u_clone_checked_ex(xa_be_a64_leaf_u_compile_plan(lfn, flbl, c_sym, xa_be_a64_leaf_ra_tgt_cs(), fplan), flbl, c_sym, fixr, head(rc), tail(rc), rty, true, mem_p, true, wits)
                } else {
                    r0
                };
                let r = if r1.is_none() {
                    xa_be_a64_leaf_u_clone_checked_ex(xa_be_a64_leaf_u_compile_plan(lfn, flbl, c_sym, xa_be_a64_leaf_ra_tgt(), fplan), flbl, c_sym, fixr, head(rc), tail(rc), rty, None, mem_p, true, wits)
                } else {
                    r1
                };
                if r.is_none() {
                    None
                } else {
                    xa_be_a64_leaf_u_assemble(c_sym, ps, r, tags, (if al_truthy(&(has_stk_p)) { cls_list } else { None }))
                }
            }
        },
        (if pairp(u) { nth(3, u) } else { None })
    )
}

/// Build the AArch64 descriptor, remap negative spills, verify caller-stack prefix rules, and check the final stream.
pub fn xa_be_a64_leaf_u_assemble(c_sym: Val, ps: Val, r: Val, tags: Val, stk_cls: Val) -> Val {
    let tier = r[1];
    let raw_p = (tier == 2);
    let has_stk_p = (!stk_cls.is_none());
    let eps = xa_be_leaf_entry_params(ps, tags);
    let args = if al_truthy(&(has_stk_p)) {
        xa_be_a64_leaf_arg_regs_cls(stk_cls, None)
    } else {
        xa_be_a64_leaf_arg_regs(ps, 0, 0, None)
    };
    let cs = r[2];
    let spill = r[3];
    let h = r[4];
    let desc = xa_be_a64_leaf_mk_desc_ex(cs, raw_p, args, spill, has_stk_p);
    let cs_bytes = al_wrap((16 * (al_wrap((xa_list_len(cs) + 1)) >> 1)));
    let ns = xa_list_len(xa_be_leaf_desc_saves(desc));
    let delta = al_wrap((h - al_wrap((cs_bytes + al_wrap((8 * ns))))));
    let body0 = r[0];
    let body1 = (if (spill > 0) { xa_be_a64_leaf_remap_spills(body0, delta, None) } else { body0 });
    let stk_desc = if al_truthy(&(has_stk_p)) {
        xa_be_leaf_remap_stk_desc_body_ex(
            r[5],
            delta,
            body0,
            "aarch64",
            16,
            (if al_truthy(&(raw_p)) { xa_be_leaf_bail_lbl(c_sym) } else { None })
        )
    } else {
        None
    };
    let flo = al_wrap((0 - xa_be_leaf_desc_n(desc)));
    let fhi = al_wrap((0 - al_wrap((cs_bytes + al_wrap((8 * ns))))));
    let div_ok = (if (r.len() > 6) { r[6] } else { None });
    let stk_ok = if (!al_truthy(&(has_stk_p))) {
        true
    } else {
        if al_truthy(&(xa_be_leaf_desc_framed_p(desc))) {
            if al_truthy(&(xa_be_leaf_stk_desc_matches_cls_p(stk_desc, stk_cls, tags))) {
                xa_be_leaf_prefix_ok_ex2_p(
                    xa_air_list_to_vec(body1),
                    "aarch64",
                    (if al_truthy(&(raw_p)) { xa_be_leaf_bail_lbl(c_sym) } else { None }),
                    stk_desc,
                    flo,
                    fhi,
                    None,
                    div_ok
                )
            } else {
                None
            }
        } else {
            None
        }
    };
    let pack = (if (!al_truthy(&(raw_p))) { None } else { (if al_truthy(&(has_stk_p)) { reverse(xa_be_a64_leaf_tag_cls(stk_cls, tags, None)) } else { reverse(xa_be_a64_leaf_tag_args(eps, 0, None)) }) });
    let fast = xa_be_a64_leaf_fast_body(c_sym, body1, desc, tier, pack);
    if (al_truthy(&(stk_ok)) &&
        al_truthy(&(xa_be_leaf_desc_ok_p(desc, tier))) &&
        al_truthy(&(xa_be_a64_leaf_final_ok_p(fast, desc, tier, c_sym))) &&
        (al_wrap((0 - xa_be_leaf_desc_n(desc))) >= -256)) {
        vec![sym("leaf-clone"), fast, desc, tier, tags, stk_cls]
    } else {
        None
    }
}

/// Three-symbol AArch64 leaf (Section 3.6): `c-sym` (acquire loads of the lifecycle globals and the per-tag entry
/// checks branching to `xa_lf_slow_<c-sym>` before touching any argument register; Tier 1 then packs), the fast body,
/// and the general trampoline relabelled `xa_lf_slow_<c-sym>`.
pub fn xa_be_a64_leaf_emit_tramp3(c_sym: Val, params0: Val, cl: Val, general: Val) -> Val {
    let tags = cl[4];
    let stk_cls = (if (cl.len() > 5) { cl[5] } else { None });
    let params = xa_be_leaf_entry_params(params0, tags);
    let slow = xa_be_leaf_slow_lbl(c_sym);
    let guards = {
        let __th_1 = vec![vec![sym("lbl"), c_sym]];
        let __th_2 = cons(vec![sym("adr-lbl"), 9, "rt_lib_init_state"], __th_1);
        let __th_3 = cons(vec![sym("ldar-x"), 9, 9], __th_2);
        let __th_4 = cons(vec![sym("cmp-i"), 9, 1], __th_3);
        let __th_5 = cons(vec![sym("bcond"), "ne", slow], __th_4);
        let __th_6 = cons(vec![sym("adr-lbl"), 9, "rt_lib_err_active"], __th_5);
        let __th_7 = cons(vec![sym("ldar-x"), 9, 9], __th_6);
        let __th_8 = cons(vec![sym("cbnz"), 9, slow], __th_7);
        let __th_9 = cons(vec![sym("adr-lbl"), 9, "rt_lib_init_errbuf"], __th_8);
        let __th_10 = cons(vec![sym("ldar-b"), 9, 9], __th_9);
        cons(vec![sym("cbnz"), 9, slow], __th_10)
    };
    let chk = if (!stk_cls.is_none()) {
        xa_be_a64_leaf_check_cls(stk_cls, tags, slow, guards)
    } else {
        xa_be_a64_leaf_check_args(params, 0, slow, guards)
    };
    let entry = (if al_truthy(&(xa_be_leaf_desc_raw_p(cl[2]))) { chk } else { (if (!stk_cls.is_none()) { xa_be_a64_leaf_tag_cls(stk_cls, tags, chk) } else { xa_be_a64_leaf_tag_args(params, 0, chk) }) });
    xa_rev_prepend(entry, xa_append_fast(cl[1], cons(vec![sym("lbl"), slow], tail(general))))
}

/// Build the AArch64 `xa_lf_fast_<c-sym>` MIR body for a zero-copy crypto leaf (`rt-zc-sym`, `nparams` 4/6/12):
/// frameless 1-instruction tail branch for 4/6-arg hashes; canonical 96B framed stack-arg packer for 12-arg AEAD.
// local
fn xa_be_a64_leaf_zc_fast_body(c_sym: Val, rt_zc_sym: Val, nparams: Val) -> Val {
    if (nparams <= 6) {
        vec![vec![sym("lbl"), xa_be_leaf_fast_lbl(c_sym)], vec![sym("b"), rt_zc_sym]]
    } else {
        let d = xa_be_leaf_mk_desc("aarch64", "aapcs64", true, None, None, 96, None);
        cons(
            vec![sym("lbl"), xa_be_leaf_fast_lbl(c_sym)],
            xa_append_fast(
                xa_be_a64_leaf_prologue(d),
                xa_append_fast(
                    vec![
                        vec![sym("stp-off"), 0, 1, 31, 0],
                        vec![sym("stp-off"), 2, 3, 31, 2],
                        vec![sym("stp-off"), 4, 5, 31, 4],
                        vec![sym("stp-off"), 6, 7, 31, 6],
                        vec![sym("ldp-off"), 9, 10, 29, 2],
                        vec![sym("ldp-off"), 11, 12, 29, 4],
                        vec![sym("stp-off"), 9, 10, 31, 8],
                        vec![sym("stp-off"), 11, 12, 31, 10],
                        vec![sym("mov-rr"), 0, 31],
                        vec![sym("bl"), rt_zc_sym]
                    ],
                    xa_be_a64_leaf_epilogue(d, vec![sym("ret")])
                )
            )
        )
    }
}

/// Emit the 3-symbol TC-free AArch64 leaf trampoline (Linux/Android/Apple) for a zero-copy crypto forwarder export `d`,
/// or keep `general` unchanged when `d` does not match.
// local
fn xa_be_a64_leaf_zc_tramp_try(d: Val, flbl: Val, idx: Val, general: Val) -> Val {
    let m = xa_be_leaf_zc_crypto_match(d, flbl, idx);
    if m.is_none() {
        general
    } else {
        let c_sym = xa_ffi_exp_c_sym(d);
        let slow = xa_be_leaf_slow_lbl(c_sym);
        let guards = {
            let __th_1 = vec![vec![sym("lbl"), c_sym]];
            let __th_2 = cons(vec![sym("adr-lbl"), 9, "rt_lib_init_state"], __th_1);
            let __th_3 = cons(vec![sym("ldar-x"), 9, 9], __th_2);
            let __th_4 = cons(vec![sym("cmp-i"), 9, 1], __th_3);
            let __th_5 = cons(vec![sym("bcond"), "ne", slow], __th_4);
            let __th_6 = cons(vec![sym("adr-lbl"), 9, "rt_lib_err_active"], __th_5);
            let __th_7 = cons(vec![sym("ldar-x"), 9, 9], __th_6);
            let __th_8 = cons(vec![sym("cbnz"), 9, slow], __th_7);
            let __th_9 = cons(vec![sym("adr-lbl"), 9, "rt_lib_init_errbuf"], __th_8);
            let __th_10 = cons(vec![sym("ldar-b"), 9, 9], __th_9);
            cons(vec![sym("cbnz"), 9, slow], __th_10)
        };
        let fast = xa_be_a64_leaf_zc_fast_body(c_sym, head(m), tail(m));
        xa_rev_prepend(guards, xa_append_fast(fast, cons(vec![sym("lbl"), slow], tail(general))))
    }
}

/// Target-aware AArch64 leaf dispatcher (Wave 4A-3: passes td to `xa-be-a64-classify-args` for Apple packed slots).
pub fn xa_be_a64_leaf_tramp3_try_td(d: Val, flbl: Val, idx: Val, general: Val, td: Val) -> Val {
    let ok = (pairp(general) && (head(general) == vec![sym("lbl"), xa_ffi_exp_c_sym(d)]));
    let u = if (pairp(general) && (head(general) == vec![sym("lbl"), xa_ffi_exp_c_sym(d)])) {
        xa_be_a64_leaf_u_try_td(d, flbl, idx, td)
    } else {
        None
    };
    if (!u.is_none()) {
        xa_be_a64_leaf_emit_tramp3(xa_ffi_exp_c_sym(d), xa_ffi_exp_params(d), u, general)
    } else if al_truthy(&(ok)) {
        xa_be_a64_leaf_zc_tramp_try(d, flbl, idx, general)
    } else {
        general
    }
}

