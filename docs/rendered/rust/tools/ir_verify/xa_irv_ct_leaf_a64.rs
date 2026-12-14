// [Alien pure view (rust) | 21 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Unsigned bit field w[lo, lo + n).
pub fn xcl_ab(w: i64, lo: i64, n: i64) -> i64 {
    ((w >> (lo & 63)) & al_wrap((al_wrap((1 << (n & 63))) - 1)))
}

/// Sign extension of the n-bit value v.
pub fn xcl_asx(v: i64, n: i64) -> i64 {
    if (v >= al_wrap((1 << (al_wrap((n - 1)) & 63)))) {
        al_wrap((v - al_wrap((1 << (n & 63)))))
    } else {
        v
    }
}

/// Source key list of a zero-register-capable GPR field.
pub fn xcl_az(r: i64) -> Val {
    if (r == 31) {
        None
    } else {
        vec![r]
    }
}

/// Key of vector register n.
pub fn xcl_avk(n: i64) -> i64 {
    al_wrap((32 + n))
}

/// Generic 4-byte data instruction.
pub fn xcl_a4(ds: Val, ss: Val, txt: String) -> Val {
    xcl_ins(4, 0, ds, ss, None, -1, txt)
}

/// Decode the A64 word at p (address addr) into an instruction record.
pub fn xcl_a64_dec(code: String, p: i64, end: i64, addr: i64) -> Val {
    if (al_wrap((p + 4)) > end) {
        xcl_bad(0, "truncated")
    } else {
        let w = bytes_u32_at(code, p);
        let op0 = xcl_ab(w, 25, 4);
        if ((op0 == 8) || (op0 == 9)) {
            xcl_a64_dpi(w)
        } else if ((op0 == 10) || (op0 == 11)) {
            xcl_a64_br(w, addr)
        } else if ((op0 & 5) == 4) {
            xcl_a64_ls(w)
        } else if ((op0 & 7) == 5) {
            xcl_a64_dpr(w)
        } else if ((op0 & 7) == 7) {
            xcl_a64_simd(w)
        } else {
            xcl_bad(4, concat("unknown A64 word 0x", xcl_hex(w)))
        }
    }
}

/// Branches, returns and hints.
pub fn xcl_a64_br(w: i64, addr: i64) -> Val {
    if (w == 3573751839) {
        xcl_ins(4, 14, None, None, None, -1, "nop")
    } else if (w == 3596551104) {
        xcl_ins(4, 6, None, None, None, -1, "ret")
    } else if ((w & 4227858432) == 335544320) {
        xcl_ins(4, 5, None, None, None, al_wrap((addr + al_wrap((4 * xcl_asx(xcl_ab(w, 0, 26), 26))))), "b")
    } else if ((w & 4278190096) == 1409286144) {
        let cc = (w & 15);
        let tgt = al_wrap((addr + al_wrap((4 * xcl_asx(xcl_ab(w, 5, 19), 19)))));
        if (cc >= 14) {
            xcl_ins(4, 5, None, None, None, tgt, "b.al")
        } else {
            xcl_jcc(
                4,
                tgt,
                (if (cc == 3) { 1 } else { (if (cc == 2) { 2 } else { (if (cc == 9) { 3 } else { (if (cc == 8) { 4 } else { 0 }) }) }) }),
                "b.cond"
            )
        }
    } else if (((w & 2113929216) == 872415232) && (!((w & 31) == 31))) {
        vec_set(
            xcl_ins(
                4,
                4,
                None,
                vec![(w & 31)],
                None,
                al_wrap((addr + al_wrap((4 * xcl_asx(xcl_ab(w, 5, 19), 19))))),
                "cbz/cbnz"
            ),
            9,
            al_wrap((al_wrap((10 + xcl_ab(w, 24, 1))) + (if (xcl_ab(w, 31, 1) == 1) { 0 } else { 2 })))
        )
    } else if (((w & 2113929216) == 905969664) && (!((w & 31) == 31))) {
        xcl_ins(
            4,
            4,
            None,
            vec![(w & 31)],
            None,
            al_wrap((addr + al_wrap((4 * xcl_asx(xcl_ab(w, 5, 14), 14))))),
            "tbz/tbnz"
        )
    } else if ((w & 4227858432) == 2483027968) {
        xcl_ins(
            4,
            18,
            None,
            None,
            None,
            al_wrap((addr + al_wrap((4 * xcl_asx(xcl_ab(w, 0, 26), 26))))),
            "bl"
        )
    } else {
        xcl_bad(4, concat("unmodeled branch/system word 0x", xcl_hex(w)))
    }
}

/// Data processing (immediate): add/sub (stack and bound tracking), logical, move wide, bitfield, extract, adr.
pub fn xcl_a64_dpi(w: i64) -> Val {
    let rd = (w & 31);
    let rn = xcl_ab(w, 5, 5);
    let k = xcl_ab(w, 23, 3);
    let s = (xcl_ab(w, 29, 1) == 1);
    if (k < 2) {
        xcl_ins(4, 12, xcl_az(rd), None, vec![-2, -1, 0, 0, 0, 1], -1, "adr")
    } else if (k == 2) {
        let imm = al_wrap((xcl_ab(w, 10, 12) << ((if (xcl_ab(w, 22, 1) == 1) { 12 } else { 0 }) & 63)));
        let sub = (xcl_ab(w, 30, 1) == 1);
        let sf = (xcl_ab(w, 31, 1) == 1);
        let ds = (if al_truthy(&(s)) { cons(80, xcl_az(rd)) } else { vec![rd] });
        let ins = if al_truthy(&(sf)) {
            vec_set(
                xcl_ins(4, 11, ds, vec![rn], None, -1, (if al_truthy(&(sub)) { "sub" } else { "add" })),
                9,
                (if al_truthy(&(sub)) { al_wrap((0 - imm)) } else { imm })
            )
        } else {
            xcl_a4(ds, vec![rn], (if al_truthy(&(sub)) { "sub" } else { "add" }))
        };
        if (al_truthy(&(s)) && al_truthy(&(sub)) && (rd == 31) && (!(rn == 31)) && al_truthy(&(sf))) {
            vec_set(ins, 10, vec![rn, -1, imm])
        } else {
            ins
        }
    } else if (k == 4) {
        let opc = xcl_ab(w, 29, 2);
        if ((opc == 1) && (rn == 31)) {
            xcl_pub(4, vec![rd], -1, "mov")
        } else if (opc == 3) {
            xcl_a4(cons(80, xcl_az(rd)), xcl_az(rn), "ands")
        } else {
            xcl_a4(vec![rd], xcl_az(rn), "logic-imm")
        }
    } else if (k == 5) {
        let opc = xcl_ab(w, 29, 2);
        let hw = xcl_ab(w, 21, 2);
        let i16 = xcl_ab(w, 5, 16);
        if (opc == 2) {
            xcl_pub(
                4,
                xcl_az(rd),
                (if (hw < 2) { al_wrap((i16 << (al_wrap((16 * hw)) & 63))) } else { -1 }),
                "movz"
            )
        } else if (opc == 0) {
            xcl_pub(4, xcl_az(rd), -1, "movn")
        } else if (opc == 3) {
            xcl_a4(xcl_az(rd), xcl_az(rd), "movk")
        } else {
            xcl_bad(4, "unallocated move wide")
        }
    } else if (k == 3) {
        xcl_bad(4, "add/sub immediate with tags")
    } else if ((k == 6) && (xcl_ab(w, 29, 3) == 6) && (xcl_ab(w, 16, 7) == 64) && (xcl_ab(w, 10, 6) <= 30)) {
        vec_set(
            xcl_ins(4, 16, xcl_az(rd), xcl_az(rn), None, -1, "ubfx lo"),
            9,
            al_wrap((al_wrap((2 << (xcl_ab(w, 10, 6) & 63))) - 1))
        )
    } else if (k == 6) {
        xcl_a4(xcl_az(rd), xav_append_fast(xcl_az(rn), (if (xcl_ab(w, 29, 2) == 1) { xcl_az(rd) } else { None })), "bitfield")
    } else {
        xcl_a4(xcl_az(rd), xav_append_fast(xcl_az(rn), xcl_az(xcl_ab(w, 16, 5))), "extr")
    }
}

/// Data processing (register): logical / add / sub shifted, add/sub extended, adc, csel, ccmp, 1/2/3-source.
pub fn xcl_a64_dpr(w: i64) -> Val {
    let rd = (w & 31);
    let rn = xcl_ab(w, 5, 5);
    let rm = xcl_ab(w, 16, 5);
    let s = (xcl_ab(w, 29, 1) == 1);
    let sh0 = (xcl_ab(w, 10, 6) == 0);
    if ((w & 520093696) == 167772160) {
        let opc = xcl_ab(w, 29, 2);
        let nb = xcl_ab(w, 21, 1);
        if ((opc == 2) && (nb == 0) && (rn == rm) && al_truthy(&(sh0)) && (!(rn == 31))) {
            xcl_pub(4, xcl_az(rd), 0, "eor zero")
        } else if ((opc == 1) && (nb == 0) && (rn == 31) && al_truthy(&(sh0))) {
            if (rm == 31) {
                xcl_pub(4, xcl_az(rd), 0, "mov")
            } else if (xcl_ab(w, 31, 1) == 1) {
                xcl_ins(4, 1, xcl_az(rd), vec![rm], None, -1, "mov")
            } else {
                xcl_a4(xcl_az(rd), vec![rm], "mov")
            }
        } else if (opc == 3) {
            xcl_a4(cons(80, xcl_az(rd)), xav_append_fast(xcl_az(rn), xcl_az(rm)), "ands")
        } else if ((opc == 1) &&
            (nb == 0) &&
            al_truthy(&(sh0)) &&
            (xcl_ab(w, 31, 1) == 1) &&
            (!(rn == rm)) &&
            (!(rn == 31)) &&
            (!(rm == 31))) {
            xcl_vd(xcl_a4(xcl_az(rd), vec![rn, rm], "orr"))
        } else {
            xcl_a4(xcl_az(rd), xav_append_fast(xcl_az(rn), xcl_az(rm)), "logic")
        }
    } else if ((w & 522190848) == 184549376) {
        let sub = (xcl_ab(w, 30, 1) == 1);
        let ds = (if al_truthy(&(s)) { cons(80, xcl_az(rd)) } else { xcl_az(rd) });
        let ss = xav_append_fast(xcl_az(rn), xcl_az(rm));
        if (al_truthy(&(sub)) && (!al_truthy(&(s))) && (rn == rm) && al_truthy(&(sh0)) && (!(rn == 31))) {
            xcl_pub(4, xcl_az(rd), 0, "sub zero")
        } else if ((!al_truthy(&(sub))) &&
            (!al_truthy(&(s))) &&
            al_truthy(&(sh0)) &&
            (!(rn == 31)) &&
            (!(rm == 31)) &&
            (xcl_ab(w, 31, 1) == 1)) {
            xcl_ins(4, 15, ds, vec![rn, rm], None, -1, "add")
        } else if (al_truthy(&(sub)) &&
            al_truthy(&(s)) &&
            (rd == 31) &&
            al_truthy(&(sh0)) &&
            (!(rn == 31)) &&
            (!(rm == 31)) &&
            (xcl_ab(w, 31, 1) == 1)) {
            vec_set(xcl_a4(vec![80], ss, "cmp"), 10, vec![rn, rm, 0])
        } else {
            xcl_a4(ds, ss, (if al_truthy(&(sub)) { "sub" } else { "add" }))
        }
    } else if ((w & 522190848) == 186646528) {
        let ds = (if al_truthy(&(s)) { cons(80, xcl_az(rd)) } else { vec![rd] });
        if ((!al_truthy(&(s))) &&
            (xcl_ab(w, 30, 1) == 0) &&
            (xcl_ab(w, 10, 3) == 0) &&
            ((xcl_ab(w, 13, 3) & 3) == 3) &&
            (!(rm == 31)) &&
            (xcl_ab(w, 31, 1) == 1)) {
            xcl_ins(4, 15, ds, vec![rn, rm], None, -1, "add")
        } else {
            xcl_a4(ds, cons(rn, xcl_az(rm)), "addsub-ext")
        }
    } else if ((w & 534838272) == 436207616) {
        xcl_a4((if al_truthy(&(s)) { cons(80, xcl_az(rd)) } else { xcl_az(rd) }), cons(80, xav_append_fast(xcl_az(rn), xcl_az(rm))), (if al_truthy(&(s)) { "adcs/sbcs" } else { "adc/sbc" }))
    } else if ((w & 534773760) == 440401920) {
        xcl_a4(vec![80], cons(80, xav_append_fast(xcl_az(rn), (if (xcl_ab(w, 11, 1) == 0) { xcl_az(rm) } else { None }))), "ccmp")
    } else if ((w & 534773760) == 444596224) {
        xcl_a4(xcl_az(rd), cons(80, xav_append_fast(xcl_az(rn), xcl_az(rm))), "csel")
    } else {
        xcl_a64_dpr2(w, rd, rn, rm)
    }
}

/// Data processing (register), remaining groups: 2-source (divides forbidden), 1-source (clz/cls are bit scans;
/// pointer authentication fails closed), 3-source multiplies.
pub fn xcl_a64_dpr2(w: i64, rd: i64, rn: i64, rm: i64) -> Val {
    if ((w & 1608515584) == 448790528) {
        let o = xcl_ab(w, 10, 6);
        if ((o == 2) || (o == 3)) {
            xcl_bad(
                4,
                (if (o == 2) { "udiv (variable-latency divide)" } else { "sdiv (variable-latency divide)" })
            )
        } else if ((o >= 8) && (o <= 11)) {
            if (rm == 31) {
                xcl_a4(xcl_az(rd), xcl_az(rn), "shiftv")
            } else {
                vec_set(
                    xcl_ins(4, 17, xcl_az(rd), xav_append_fast(xcl_az(rn), vec![rm]), None, -1, "shiftv"),
                    9,
                    rm
                )
            }
        } else if ((o >= 16) && (o <= 23)) {
            xcl_a4(xcl_az(rd), xav_append_fast(xcl_az(rn), xcl_az(rm)), "crc32")
        } else {
            xcl_bad(4, "unmodeled 2-source")
        }
    } else if ((w & 1608515584) == 1522532352) {
        let o = xcl_ab(w, 10, 6);
        if ((!(xcl_ab(w, 16, 5) == 0)) || (xcl_ab(w, 29, 1) == 1)) {
            xcl_bad(4, "unmodeled 1-source (pointer authentication)")
        } else if (o <= 3) {
            xcl_a4(xcl_az(rd), xcl_az(rn), "rbit/rev")
        } else if (o <= 5) {
            xcl_ins(4, 13, xcl_az(rd), xcl_az(rn), None, -1, "clz/cls")
        } else {
            xcl_bad(4, "unmodeled 1-source")
        }
    } else if ((w & 4292934656) == 2613083136) {
        xcl_a4(xcl_az(rd), xav_append_fast(xcl_az(rn), xcl_az(rm)), "umulh")
    } else if ((w & 520093696) == 452984832) {
        xcl_a4(xcl_az(rd), xav_append_fast(xcl_az(rn), xav_append_fast(xcl_az(rm), xcl_az(xcl_ab(w, 10, 5)))), "mul")
    } else {
        xcl_bad(4, concat("unmodeled data-processing word 0x", xcl_hex(w)))
    }
}

/// Load/store record for register(s) keys with mem (vec base index disp width dir scale); stores of one register
/// keep its exact value (mov), other stores join their sources; sign-extending loads (sx) drop bounds (gen).
pub fn xcl_als(ld: bool, keys: Val, mem: Val, txt: String, sx: bool) -> Val {
    if (al_truthy(&(ld)) && al_truthy(&(sx))) {
        xcl_ins(4, 0, keys, None, mem, -1, txt)
    } else if al_truthy(&(ld)) {
        xcl_ins(4, 1, keys, None, mem, -1, txt)
    } else if keys.is_none() {
        vec_set(xcl_ins(4, 2, None, None, mem, -1, txt), 9, 0)
    } else if (xav_list_len(keys) == 1) {
        xcl_ins(4, 1, None, keys, mem, -1, txt)
    } else {
        xcl_ins(4, 0, None, keys, mem, -1, txt)
    }
}

/// Memory width, load flag and sign-extend flag of a single-register load/store (size, V, opc):
/// (vec width load-p sx-p) or nil (unmodeled); ldrsb/ldrsh/ldrsw access 1 << size bytes whatever the target width.
pub fn xcl_als_wl(size: i64, v: i64, opc: i64) -> Val {
    if (v == 1) {
        if ((size == 0) && (opc >= 2)) {
            vec![16, (opc == 3), None]
        } else if (opc < 2) {
            vec![al_wrap((1 << (size & 63))), (opc == 1), None]
        } else {
            None
        }
    } else if (opc == 0) {
        vec![al_wrap((1 << (size & 63))), None, None]
    } else if (opc == 1) {
        vec![al_wrap((1 << (size & 63))), true, None]
    } else if ((opc == 2) && (size < 3)) {
        vec![al_wrap((1 << (size & 63))), true, true]
    } else if ((opc == 3) && (size < 2)) {
        vec![al_wrap((1 << (size & 63))), true, true]
    } else {
        None
    }
}

/// Loads and stores: unsigned offset, unscaled immediate and register offset single registers, and signed-offset
/// pairs; literal loads, writeback forms, exclusives and structure loads fail closed.
pub fn xcl_a64_ls(w: i64) -> Val {
    let rt = (w & 31);
    let rn = xcl_ab(w, 5, 5);
    let v = xcl_ab(w, 26, 1);
    let size = xcl_ab(w, 30, 2);
    let opc = xcl_ab(w, 22, 2);
    let key = (if (v == 1) { xcl_avk(rt) } else { rt });
    let keys = (if ((v == 0) && (rt == 31)) { None } else { vec![key] });
    if (((w & 1073740800) == 148896768) && ((size == 0) || (size == 3))) {
        xcl_ins(4, 24, keys, None, vec![rn, -1, 0, al_wrap((1 << (size & 63))), 1, 1], -1, "ldar")
    } else if ((w & 4294966272) == 3361733632) {
        xcl_ins(4, 23, keys, vec![rn], None, -1, "ldaxr")
    } else if ((w & 4292934656) == 3355507712) {
        xcl_ins(4, 23, xcl_az(xcl_ab(w, 16, 5)), cons(rn, keys), None, -1, "stlxr")
    } else if ((w & 989855744) == 402653184) {
        xcl_bad(4, "pc-relative literal load (inline data in .text)")
    } else if ((w & 989855744) == 956301312) {
        let wl = xcl_als_wl(size, v, opc);
        if wl.is_none() {
            xcl_bad(4, "unmodeled load/store")
        } else {
            xcl_als(al_at(wl, 1), keys, vec![
                rn,
                -1,
                al_wrap((xcl_ab(w, 10, 12) * al_at(wl, 0))),
                al_at(wl, 0),
                (if al_truthy(&(al_at(wl, 1))) { 1 } else { 2 }),
                1
            ], "ldr/str", al_at(wl, 2))
        }
    } else if ((w & 991952896) == 939524096) {
        let wl = xcl_als_wl(size, v, opc);
        let m = xcl_ab(w, 10, 2);
        if (wl.is_none() || (!(m == 0))) {
            xcl_bad(4, "unmodeled load/store (writeback or unprivileged)")
        } else {
            xcl_als(al_at(wl, 1), keys, vec![
                rn,
                -1,
                xcl_asx(xcl_ab(w, 12, 9), 9),
                al_at(wl, 0),
                (if al_truthy(&(al_at(wl, 1))) { 1 } else { 2 }),
                1
            ], "ldur/stur", al_at(wl, 2))
        }
    } else if ((w & 991955968) == 941623296) {
        let wl = xcl_als_wl(size, v, opc);
        let rm = xcl_ab(w, 16, 5);
        let opt = xcl_ab(w, 13, 3);
        if (wl.is_none() || (rm == 31) || (!((opt == 2) || (opt == 3)))) {
            xcl_bad(4, "unmodeled register-offset load/store (only uxtw/lsl index)")
        } else {
            xcl_als(al_at(wl, 1), keys, vec![
                rn,
                rm,
                0,
                al_at(wl, 0),
                (if al_truthy(&(al_at(wl, 1))) { 1 } else { 2 }),
                (if (xcl_ab(w, 12, 1) == 1) { al_at(wl, 0) } else { 1 })
            ], "ldr/str reg", al_at(wl, 2))
        }
    } else if ((w & 973078528) == 671088640) {
        let m = xcl_ab(w, 23, 2);
        let ld = (xcl_ab(w, 22, 1) == 1);
        let o2 = xcl_ab(w, 30, 2);
        let wd = (if (v == 1) { al_wrap((4 << (o2 & 63))) } else { (if (o2 == 2) { 8 } else { 4 }) });
        let rt2 = xcl_ab(w, 10, 5);
        let k2 = (if (v == 1) { xcl_avk(rt2) } else { rt2 });
        let ks = xav_append_fast(keys, (if ((v == 0) && (rt2 == 31)) { None } else { vec![k2] }));
        if ((v == 0) &&
            (o2 == 2) &&
            (((m == 3) && (!al_truthy(&(ld)))) || ((m == 1) && al_truthy(&(ld)))) &&
            (rn == 31)) {
            vec_set(
                vec_set(
                    xcl_ins(
                        4,
                        22,
                        (if al_truthy(&(ld)) { ks } else { None }),
                        (if al_truthy(&(ld)) { None } else { ks }),
                        vec![rn, -1, 0, 16, (if al_truthy(&(ld)) { 1 } else { 2 }), 1],
                        -1,
                        "ldp/stp-wb"
                    ),
                    9,
                    al_wrap((xcl_asx(xcl_ab(w, 15, 7), 7) * wd))
                ),
                10,
                vec![rt, rt2]
            )
        } else if ((m == 1) || (m == 3) || (o2 == 3) || ((v == 0) && (o2 == 1))) {
            xcl_bad(4, "unmodeled load/store pair (writeback)")
        } else {
            xcl_ins(
                4,
                0,
                (if al_truthy(&(ld)) { ks } else { None }),
                (if al_truthy(&(ld)) { None } else { ks }),
                vec![
                    rn,
                    -1,
                    al_wrap((xcl_asx(xcl_ab(w, 15, 7), 7) * wd)),
                    al_wrap((2 * wd)),
                    (if al_truthy(&(ld)) { 1 } else { 2 }),
                    1
                ],
                -1,
                "ldp/stp"
            )
        }
    } else {
        xcl_bad(4, concat("unmodeled load/store word 0x", xcl_hex(w)))
    }
}

/// Advanced SIMD and crypto extension instructions.
pub fn xcl_a64_simd(w: i64) -> Val {
    let rd = xcl_avk((w & 31));
    let rn = xcl_avk(xcl_ab(w, 5, 5));
    let rm = xcl_avk(xcl_ab(w, 16, 5));
    if (((w & 4294904832) == 1311246336) && (xcl_ab(w, 12, 5) >= 4) && (xcl_ab(w, 12, 5) <= 7)) {
        xcl_a4(vec![rd], (if (xcl_ab(w, 12, 5) < 6) { vec![rd, rn] } else { vec![rn] }), "aes")
    } else if (((w & 4292905984) == 1577058304) && (xcl_ab(w, 12, 3) <= 6)) {
        xcl_a4(vec![rd], vec![rd, rn, rm], "sha 3-reg")
    } else if ((w & 4294966272) == 1579681792) {
        xcl_a4(vec![rd], vec![rn], "sha1h")
    } else if (((w & 4294966272) == 1579685888) || ((w & 4294966272) == 1579689984)) {
        xcl_a4(vec![rd], vec![rd, rn], "sha1su1/sha256su0")
    } else if ((w & 4292934656) == 3462433792) {
        xcl_a4(vec![rd], vec![rn, rm], "rax1")
    } else if (((w & 4292931584) == 3462430720) && (xcl_ab(w, 10, 2) <= 2)) {
        xcl_a4(vec![rd], vec![rd, rn, rm], "sha512 3-reg")
    } else if ((w & 4294963200) == 3468722176) {
        xcl_a4(vec![rd], vec![rd, rn], "sha512su0")
    } else if ((w & 4290805760) == 3456106496) {
        xcl_a4(vec![rd], vec![rn, rm, xcl_avk(xcl_ab(w, 10, 5))], "eor3/bcax")
    } else if ((w & 4292870144) == 3464495104) {
        xcl_a4(vec![rd], vec![rn, rm], "xar")
    } else if ((w & 2669675520) == 236979200) {
        xcl_a64_3same(w, rd, rn, rm)
    } else if ((w & 2669677568) == 236978176) {
        let o = xcl_ab(w, 12, 4);
        xcl_a4(vec![rd], if (al_truthy(&(member(o, vec![5, 8, 9, 10, 11]))) ||
                (al_truthy(&(member(o, vec![4, 6]))) && (xcl_ab(w, 30, 1) == 1))) {
            vec![rd, rn, rm]
        } else {
            vec![rn, rm]
        }, "simd 3-diff")
    } else if (((w & 2671643648) == 236980224) &&
        (xcl_ab(w, 12, 5) == 31) &&
        (xcl_ab(w, 29, 1) == 1) &&
        (xcl_ab(w, 22, 2) >= 2)) {
        xcl_bad(4, "fsqrt (variable latency)")
    } else if ((w & 2671643648) == 236980224) {
        let o = xcl_ab(w, 12, 5);
        xcl_a4(vec![rd], if ((o == 3) || (o == 6) || (al_truthy(&(member(o, vec![18, 20, 22]))) && (xcl_ab(w, 30, 1) == 1))) {
            vec![rd, rn]
        } else {
            vec![rn]
        }, "simd 2-misc")
    } else if ((w & 2671643648) == 238028800) {
        xcl_a4(vec![rd], vec![rn], "simd across")
    } else if ((w & 2682291200) == 234882048) {
        xcl_a64_copy(w, rd, rn)
    } else if ((w & 3219162112) == 771751936) {
        xcl_a4(vec![rd], vec![rn, rm], "ext")
    } else if ((w & 3206581248) == 234883072) {
        xcl_a4(vec![rd], vec![rn, rm], "zip/uzp/trn")
    } else if ((w & 3206585344) == 234881024) {
        xcl_a4(vec![rd], cons(
            rm,
            xav_append_fast(
                (if (xcl_ab(w, 12, 1) == 1) { vec![rd] } else { None }),
                xcl_mapl(
                    (|i| {
                        xcl_avk((al_wrap((xcl_ab(w, 5, 5) + i)) & 31))
                    }),
                    xcl_range(0, al_wrap((1 + xcl_ab(w, 13, 2))), None)
                )
            )
        ), "tbl/tbx")
    } else if (((w & 2675966976) == 251659264) && (xcl_ab(w, 19, 4) == 0)) {
        xcl_a64_modimm(w, rd)
    } else if ((w & 2675966976) == 251659264) {
        let o = xcl_ab(w, 11, 5);
        let u = xcl_ab(w, 29, 1);
        let q = xcl_ab(w, 30, 1);
        xcl_a4(vec![rd], if (al_truthy(&(member(o, vec![2, 6, 8]))) ||
                ((o == 10) && (u == 1)) ||
                ((o >= 16) && (o <= 19) && (q == 1))) {
            vec![rd, rn]
        } else {
            vec![rn]
        }, "simd shift-imm")
    } else {
        xcl_bad(4, concat("unmodeled SIMD/FP word 0x", xcl_hex(w)))
    }
}

/// Advanced SIMD three-same: eor v, v (same register) is a zero idiom, orr v, v a move; bsl/bit/bif, mla/mls,
/// saba/uaba, fmla/fmls, fmlal/fmlsl (opcode 29, U = 0) and fmlal2/fmlsl2 also read the destination.
pub fn xcl_a64_3same(w: i64, rd: i64, rn: i64, rm: i64) -> Val {
    let o = xcl_ab(w, 11, 5);
    let u = xcl_ab(w, 29, 1);
    let sz = xcl_ab(w, 22, 2);
    if ((o == 31) && (u == 1) && (sz < 2)) {
        xcl_bad(4, "fdiv (variable-latency divide)")
    } else if ((o == 3) && (u == 1) && (sz == 0) && (rn == rm)) {
        xcl_pub(4, vec![rd], 0, "eor zero")
    } else if ((o == 3) && (u == 0) && (sz == 2) && (rn == rm)) {
        xcl_ins(4, 1, vec![rd], vec![rn], None, -1, "mov")
    } else if (((o == 3) && (u == 1) && (sz > 0)) ||
        (o == 15) ||
        (o == 18) ||
        (o == 25) ||
        ((o == 29) && (u == 0))) {
        xcl_a4(vec![rd], vec![rd, rn, rm], "simd 3-same acc")
    } else {
        xcl_a4(vec![rd], vec![rn, rm], "simd 3-same")
    }
}

/// Advanced SIMD copy: dup (element / general), ins (general / element), smov, umov.
pub fn xcl_a64_copy(w: i64, rd: i64, rn: i64) -> Val {
    let op = xcl_ab(w, 29, 1);
    let i4 = xcl_ab(w, 11, 4);
    let gd = (w & 31);
    let gn = xcl_ab(w, 5, 5);
    if (op == 1) {
        if (xcl_ab(w, 30, 1) == 1) {
            xcl_a4(vec![rd], vec![rd, rn], "ins element")
        } else {
            xcl_bad(4, "unallocated copy")
        }
    } else if (i4 == 0) {
        xcl_a4(vec![rd], vec![rn], "dup element")
    } else if (i4 == 1) {
        xcl_a4(vec![rd], xcl_az(gn), "dup general")
    } else if (i4 == 3) {
        xcl_a4(vec![rd], cons(rd, xcl_az(gn)), "ins general")
    } else if ((i4 == 5) || (i4 == 7)) {
        xcl_a4(xcl_az(gd), vec![rn], "umov/smov")
    } else {
        xcl_bad(4, "unmodeled SIMD copy")
    }
}

/// Advanced SIMD modified immediate: orr/bic immediate read the destination; movi/mvni/fmov write a public constant
/// (zero when every immediate bit is clear and the form is movi).
pub fn xcl_a64_modimm(w: i64, rd: i64) -> Val {
    let op = xcl_ab(w, 29, 1);
    let cm = xcl_ab(w, 12, 4);
    let imm = (al_wrap((xcl_ab(w, 16, 3) << 5)) | xcl_ab(w, 5, 5));
    if (((cm & 1) == 1) && (cm < 12)) {
        xcl_a4(vec![rd], vec![rd], "orr/bic imm")
    } else {
        xcl_pub(4, vec![rd], (if ((imm == 0) && ((op == 0) || (cm == 14))) { 0 } else { -1 }), "movi")
    }
}

/// Synthetic machine-code units (arch hex expect-pass needle): secret branches, secret addresses, divides, missing
/// register / stack zeroization, unknown opcodes, calls, literal pools, partial-width writes, verdict loops and their
/// zeroized or public twins (an optional fifth element names the leaf policy).
pub fn xcl_unit_cases() -> Val {
    vec![
        vec!["x86-64", "488b07 4885c0 7400 c3", None, "conditional branch on secret data"],
        vec!["x86-64", "488b07 488b1c06 c3", None, "secret-indexed memory access"],
        vec!["x86-64", "48f7f9 c3", None, "variable-latency divide"],
        vec!["x86-64", "f30f6f07 c3", None, "secret left in xmm0"],
        vec!["x86-64", "4883ec10 f30f6f07 f30f7f0424 660fefc0 4883c410 c3", None, "stack cells hold secret"],
        vec!["x86-64", "4883ec10 f30f6f07 f30f7f0424 660fefc0 f30f7f0424 4883c410 c3", true, ""],
        vec!["x86-64", "c5fe6f07 660fefc0 c3", None, "ymm0.hi"],
        vec!["x86-64", "c5fe6f07 c5f877 660fefc0 c3", true, ""],
        vec!["x86-64", "0f0b c3", None, "unknown opcode"],
        vec!["x86-64", "488b07 b005 4885c0 7400 c3", None, "conditional branch on secret data"],
        vec!["x86-64", "c3 0000", None, "possible inline data"],
        vec!["aarch64", "010040f9 410000b4 c0035fd6 c0035fd6", None, "conditional branch on secret data"],
        vec!["aarch64", "010040f9 626861f8 c0035fd6", None, "secret-indexed memory access"],
        vec!["aarch64", "2008c29a c0035fd6", None, "variable-latency divide"],
        vec!["aarch64", "0000c03d c0035fd6", None, "secret left in v0"],
        vec![
            "aarch64",
            "ff4300d1 0000c03d e003803d 00e4006f ff430091 c0035fd6",
            None,
            "stack cells hold secret"
        ],
        vec!["aarch64", "ff4300d1 0000c03d e003803d 00e4006f e003803d ff430091 c0035fd6", true, ""],
        vec!["aarch64", "41000058 c0035fd6", None, "literal load"],
        vec!["x86-64", "488b07 30c0 4885c0 7400 c3", None, "conditional branch on secret data"],
        vec!["x86-64", "488b07 30e4 4885c0 7400 c3", None, "conditional branch on secret data"],
        vec!["x86-64", "488b07 6631c0 4885c0 7400 c3", None, "conditional branch on secret data"],
        vec!["x86-64", "488b07 28c0 4885c0 7400 c3", None, "conditional branch on secret data"],
        vec!["x86-64", "488b07 31c0 4885c0 7400 c3", true, ""],
        vec![
            "x86-64",
            "4881ec00010000 31c9 6681c18000 f30f6f07 f30f7f040c 660fefc0 f30f7f0424 4881c400010000 c3",
            None,
            "unbounded offset"
        ],
        vec!["x86-64", "488b07 660fb6c1 4885c0 7400 c3", None, "conditional branch on secret data"],
        vec!["x86-64", "488b07 668d4101 4885c0 7400 c3", None, "conditional branch on secret data"],
        vec![
            "x86-64",
            "4883ec10 48896740 488b4740 488b7708 f30f6f06 f30f7f00 660fefc0 4883c410 c3",
            None,
            "stack pointer stored outside",
            "rt_aead_aes128_gcm_hw"
        ],
        vec![
            "x86-64",
            "4883ec20 c7042405000000 c744240405000000 488b0c24 f30f6f07 f30f7f040c 660fefc0 f30f7f0424 f30f7f442410 4883c420 c3",
            None,
            "unbounded offset"
        ],
        vec![
            "x86-64",
            "4883ec20 48c7042405000000 488b0c24 f30f6f07 f30f7f040c 660fefc0 f30f7f0424 f30f7f442410 4883c420 c3",
            true,
            ""
        ],
        vec![
            "x86-64",
            "488b7708 488b5710 31c9 4531c9 0fb6040e 440fb6040a 4431c0 4c09c8 750d 4883c101 4883f910 72e5 31c0 c3 b801000000 c3",
            None,
            "verdict branch inside a loop",
            "rt_aead_aes128_gcm_hw"
        ],
        vec!["x86-64", "488b7708 488b06 488b4e08 4809c8 7400 c3", true, "", "rt_aead_aes128_gcm_hw"],
        vec!["x86-64", "488b442408 4885c0 7400 c3", None, "stack load above the entry stack pointer"],
        vec!["x86-64", "488b4424c0 4885c0 7400 c3", None, "conditional branch on secret data"],
        vec![
            "aarch64",
            "ff4300d1 e10340f9 610000b4 ff430091 c0035fd6 ff430091 c0035fd6",
            None,
            "conditional branch on secret data"
        ],
        vec![
            "x86-64",
            "488b7708 488b06 488b4e08 08c8 7a00 c3",
            None,
            "conditional branch on secret data",
            "rt_aead_aes128_gcm_hw"
        ],
        vec![
            "x86-64",
            "488b7708 488b06 488b4e08 09c8 7800 c3",
            None,
            "conditional branch on secret data",
            "rt_aead_aes128_gcm_hw"
        ],
        vec![
            "x86-64",
            "4883ec10 4885ff 740a 48c7042400000000 eb02 eb00 488b0424 4885c0 7400 4883c410 c3",
            None,
            "conditional branch on secret data"
        ],
        vec![
            "x86-64",
            "4883ec10 4885ff 7408 48c7042400000000 488b0424 4885c0 7400 4883c410 c3",
            None,
            "conditional branch on secret data"
        ],
        vec![
            "x86-64",
            "4883ec10 4885ff 7416 48c7042400000000 488b0424 4885c0 7400 4883c410 c3 48c7042401000000 ebe8",
            true,
            ""
        ],
        vec![
            "aarch64",
            "ff4300d1 610000b4 ff0300f9 02000014 01000014 e20340f9 220000b4 ff430091 c0035fd6",
            None,
            "conditional branch on secret data"
        ],
        vec![
            "x86-64",
            "4883ec10 4885ff 740d f30f6f07 f30f7f0424 660fefc0 eb00 4883c410 c3",
            None,
            "stack cells hold secret"
        ],
        vec![
            "aarch64",
            "010440f9 020840f9 030080d2 24686338 45686338 8400054a 840007aa a40000b5 63040091 7f4000f1 23ffff54 c0035fd6 c0035fd6",
            None,
            "verdict branch inside a loop",
            "rt_aead_aes128_gcm_hw"
        ],
        vec![
            "aarch64",
            "010440f9 240040f9 250440f9 840005aa 240000b4 c0035fd6",
            true,
            "",
            "rt_aead_aes128_gcm_hw"
        ],
        vec![
            "aarch64",
            "010440f9 240040f9 250440f9 8400052a 240000b4 c0035fd6",
            None,
            "conditional branch on secret data",
            "rt_aead_aes128_gcm_hw"
        ],
        vec![
            "aarch64",
            "010440f9 240040f9 250440f9 84fc45aa 240000b4 c0035fd6",
            None,
            "conditional branch on secret data",
            "rt_aead_aes128_gcm_hw"
        ],
        vec![
            "aarch64",
            "010440f9 240040f9 250440f9 840005aa 24000034 c0035fd6",
            None,
            "conditional branch on secret data",
            "rt_aead_aes128_gcm_hw"
        ],
        vec![
            "aarch64",
            "010440f9 240040f9 250440f9 840005aa 24000036 c0035fd6",
            None,
            "conditional branch on secret data",
            "rt_aead_aes128_gcm_hw"
        ],
        vec![
            "aarch64",
            "010440f9 240040f9 250440f9 400000b4 840005aa 240000b4 c0035fd6",
            None,
            "conditional branch on secret data",
            "rt_aead_aes128_gcm_hw"
        ],
        vec!["aarch64", "0000c03d 2028a14e c0035fd6", None, "secret left in v0"],
        vec!["aarch64", "0000c03d 2040a14e c0035fd6", None, "secret left in v0"],
        vec!["aarch64", "0000c03d 038c65ce 00e4006f c0035fd6", None, "secret left in v3"],
        vec!["aarch64", "0000c03d 038c65ce 00e4006f 03e4006f c0035fd6", true, ""],
        vec!["aarch64", "0000c03d 808c65ce c0035fd6", true, ""],
        vec!["aarch64", "ff831ff8 c0035fd6", None, "outside the allocated frame"],
        vec!["aarch64", "e10340f9 c0035fd6", None, "outside the allocated frame"],
        vec!["aarch64", "ff4308d1 212040d3 e06ba13c 00e4006f ff430891 c0035fd6", true, ""],
        vec![
            "aarch64",
            "010040f9 212040d3 410000b4 c0035fd6 c0035fd6",
            None,
            "conditional branch on secret data"
        ],
        vec!["aarch64", "0b0040f9 610140b9 c0035fd6", None, "secret left in x1", "rt_aead_aes128_ecb_hw"],
        vec!["aarch64", "0b0040f9 610140b9 010080d2 c0035fd6", true, "", "rt_aead_aes128_ecb_hw"],
        vec![
            "aarch64",
            "ef0300aa ee1d40f9 c60140f9 c70540f9 080106ca 290107ca 080109aa 280000b4 c0035fd6",
            true,
            "",
            "rt_aead_chacha20_avx2"
        ],
        vec![
            "aarch64",
            "ef0300aa ee1d40f9 c60140f9 c70540f9 080106ca 1f2003d5 080109aa 280000b4 c0035fd6",
            None,
            "conditional branch on secret data",
            "rt_aead_chacha20_avx2"
        ],
        vec![
            "aarch64",
            "ff8300d1 0000c03d e003803d e10b8039 00e4006f e003803d ff830091 410000b4 c0035fd6 c0035fd6",
            None,
            "conditional branch on secret data"
        ],
        vec![
            "aarch64",
            "ff0304d1 021080d2 e20300f9 e1038039 0000c03d e06ba13c 00e4006f e003803d e007803d e00b803d e00f803d e013803d e017803d e01b803d e01f803d e023803d ff030491 c0035fd6",
            None,
            "unbounded offset"
        ],
        vec![
            "aarch64",
            "ff4300d1 0000c03d e003803d 00e4006f e003803d e10b8039 ff430091 410000b4 c0035fd6 c0035fd6",
            true,
            ""
        ],
        vec![
            "x86-64",
            "4883ec20 48c744240200001000 8b4c2404 f30f6f07 f30f7f040c 660fefc0 f30f7f0424 4883c420 c3",
            None,
            "unbounded offset"
        ],
        vec![
            "x86-64",
            "4883ec20 488b4f08 31c0 4889f7 aa f30f6f07 f30f7f040c 660fefc0 f30f7f0424 4883c420 c3",
            None,
            "stos without rep",
            "rt_aead_aes128_gcm_hw"
        ],
        vec!["x86-64", "488b07 6651 6658 4885c0 7400 c3", None, "16-bit push"],
        vec!["x86-64", "488b07 51 6658 4885c0 7400 c3", None, "16-bit pop"],
        vec!["x86-64", "488b07 50 5c c3", None, "unbalanced stack pointer"],
        vec!["x86-64", "62e1fe486f07 c5f877 c3", None, "secret left in xmm16"],
        vec!["x86-64", "62e1fe486f07 62a17d40efc0 c3", true, ""],
        vec!["x86-64", "62e1fe496f07 c3", None, "unmodeled EVEX"],
        vec![
            "x86-64",
            "4881ec80000000 62f1fe486f07 62f1fe487f442401 c5fc77 4881c480000000 c3",
            None,
            "stack cells hold secret"
        ],
        vec![
            "x86-64",
            "4881ec80000000 62f1fe486f07 62f1fe487f442401 c5fc77 62f1fe487f842440000000 4881c480000000 c3",
            true,
            ""
        ],
        vec!["aarch64", "010040f9 20005fd6", None, "unmodeled branch"],
        vec!["aarch64", "1e0040f9 c0035fd6", None, "secret link register x30"],
        vec![
            "x86-64",
            "4883ec10 f30f6f07 f30f7f0424 660fefc0 89e0 f30f7f00 4883c410 c3",
            None,
            "missing zeroization"
        ],
        vec![
            "aarch64",
            "ff4300d1 0000c03d e003803d 00e4006f e1030011 2000803d ff430091 c0035fd6",
            None,
            "missing zeroization"
        ],
        vec![
            "x86-64",
            "4883ec20 4889642410 4889642418 488b442414 f30f6f07 f30f7f0424 660fefc0 f30f7f00 4883c420 c3",
            None,
            "missing zeroization"
        ],
        vec![
            "aarch64",
            "ff8300d1 e1030091 e10b00f9 e2434039 0000c03d e003803d 00e4006f 4000803d ff830091 c0035fd6",
            None,
            "missing zeroization"
        ],
        vec![
            "aarch64",
            "ff8300d1 e1030091 e17f01a9 e20f40f9 0000c03d e003803d 00e4006f 4000803d ff830091 c0035fd6",
            None,
            "missing zeroization"
        ],
        vec!["aarch64", "200040f9 4000c1da 400000b4 c0035fd6 c0035fd6", None, "pointer authentication"],
        vec!["aarch64", "200040f9 4010c1da 400000b4 c0035fd6 c0035fd6", None, "pointer authentication"],
        vec!["aarch64", "0000c03d 01e4006f 2068204e 01e4006f c0035fd6", None, "secret left in v0"],
        vec!["aarch64", "0000c03d 01e4006f 2068204e 00e4006f 01e4006f c0035fd6", true, ""],
        vec![
            "aarch64",
            "0000c03d 01e4006f 02e4006f 20ec220e 01e4006f 02e4006f c0035fd6",
            None,
            "secret left in v0"
        ],
        vec![
            "aarch64",
            "0000c03d 01e4006f 02e4006f 20eca20e 01e4006f 02e4006f c0035fd6",
            None,
            "secret left in v0"
        ],
        vec!["x86-64", "488b07 31c9 660f8500000000 c3", None, "operand-size prefixed"],
        vec!["x86-64", "66eb00 c3", None, "operand-size prefixed"],
        vec!["x86-64", "66c3", None, "operand-size prefixed"],
        vec!["x86-64", "f3c3", true, ""],
        vec!["x86-64", "31c9 480f8500000000 c3", true, ""],
        vec!["x86-64", "488b0f 48d3e0 c3", None, "secret variable shift count"],
        vec!["x86-64", "b903000000 488b07 48d3e0 c3", true, ""],
        vec!["aarch64", "020040f9 2020c29a c0035fd6", None, "secret variable shift count"],
        vec!["aarch64", "010040f9 620080d2 2020c29a c0035fd6", true, ""]
    ]
}

/// True when some message of errs contains needle.
pub fn xcl_errs_has(errs: Val, needle: String) -> bool {
    if errs.is_none() {
        None
    } else if (string_find(head(errs), needle, 0) >= 0) {
        true
    } else {
        xcl_errs_has(tail(errs), needle)
    }
}

/// Run the units: (pair ok-p "<passed>/<total>" or the failing unit).
pub fn xcl_selftest_loop(cases: Val, n: i64) -> Val {
    if cases.is_none() {
        cons(true, concat(n.to_string(), "/", n.to_string()))
    } else {
        let c = head(cases);
        let code = xcl_unhex(nth(1, c), 0, None);
        let pol = (if (xav_list_len(c) > 4) { xcl_policy(nth(0, c), nth(4, c)) } else { vec![2, 0] });
        let r = xcl_audit(code, 0, code.len(), 4194304, nth(0, c), "unit", pol);
        let ok = if al_truthy(&(nth(2, c))) {
            al_at(r, 0)
        } else {
            (if (!(al_truthy(&(al_at(r, 0))))) { xcl_errs_has(al_at(r, 1), nth(3, c)) } else { None })
        };
        if al_truthy(&(ok)) {
            xcl_selftest_loop(tail(cases), al_wrap((n + 1)))
        } else {
            cons(None, concat(nth(0, c), " ", nth(1, c)))
        }
    }
}

/// Leaf auditor and CT jump-table overflow regression self-test entry used by `alien-ir-verify --self-test`.
pub fn xcl_selftest() -> Val {
    let jtbl_ok = (
        (xcb_digits("1152921504606846975", 0, 0) == 1152921504606846975) &&
        (
            (xcb_digits("1152921504606846976", 0, 0)).is_none() &&
            (
                (xcb_digits("2305843009213693953", 0, 0)).is_none() &&
                al_eq(xcb_jtbl_idxs(map_put(map_put(HashMap::new(), "lmap", map_put(HashMap::new(), 1, 10)), "jtbls", vec![cons("t", vec!["2305843009213693953"])])), sym("bad"))
            )
        )
    );
    if (!al_truthy(&(jtbl_ok))) {
        cons(None, "xcb-digits 61-bit overflow wraparound regression")
    } else if (!al_truthy(&(xcb_coord_selftest_ok_p()))) {
        cons(None, "xcb 61-bit checked stack-coordinate regression")
    } else {
        xcl_selftest_loop(xcl_unit_cases(), 0)
    }
}

