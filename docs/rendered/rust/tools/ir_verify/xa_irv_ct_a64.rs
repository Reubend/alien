// [Alien pure view (rust) | 84 fns, 0 structs | 0 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// True when r is an encodable AArch64 register index in 0..31.
pub fn xca_reg_ok_p(r: Val) -> bool {
    (if al_truthy(&(fixnump(r))) { ((r >= 0) && (r <= 31)) } else { None })
}

/// True when k is a fixnum in [lo, hi].
pub fn xca_imm_ok_p(k: Val, lo: i64, hi: i64) -> bool {
    (if al_truthy(&(fixnump(k))) { ((k >= lo) && (k <= hi)) } else { None })
}

/// Value of operand register r where 31 encodes xzr.
pub fn xca_rz(st: Val, r: i64) -> Val {
    if (r == 31) {
        xct_const(0)
    } else {
        xcb_reg(st, r)
    }
}

/// Write register r (31 = xzr, discarded) with a value number.
pub fn xca_wz(st: Val, r: i64, av: Val, vn: Val) -> Val {
    if (r == 31) {
        st
    } else {
        xcb_set_vn(st, r, av, vn)
    }
}

/// Current sp offset relative to the entry sp, or nil when untracked.
pub fn xca_sp(st: Val) -> Val {
    xct_so(xcb_reg(st, 31))
}

/// Key of vector register n.
pub fn xca_v(n: i64) -> i64 {
    al_wrap((32 + n))
}

/// Abstract value of the thread control block pointer held in x28 (position 0 tracks offsets added to it).
pub fn xca_tc_av() -> Val {
    xct_with_po(xct_mk(None, 0, 0, None, None, map_put(HashMap::new(), "tcb", true), None), 0)
}

/// Exact thread-control-block byte offset of base value b plus disp, or nil when b is not the TCB pointer.
pub fn xca_tc_off(b: Val, disp: i64) -> Val {
    let rs = xct_rs(b);
    if ((!rs.is_none()) &&
        rs.contains_key("tcb") &&
        (xav_list_len(map_keys(rs)) == 1) &&
        numberp(xct_po(b)) &&
        xct_so(b).is_none()) {
        xcb_fx_add(xct_po(b), disp)
    } else {
        None
    }
}

/// Canonical x86-64 condition name for an AArch64 condition after a compare (al is kept as "al").
pub fn xca_cc(cc: String) -> String {
    if (cc == "eq") {
        "e"
    } else if ((cc == "cs") || (cc == "hs")) {
        "ae"
    } else if ((cc == "cc") || (cc == "lo")) {
        "b"
    } else if (cc == "mi") {
        "s"
    } else if (cc == "pl") {
        "ns"
    } else if (cc == "vs") {
        "o"
    } else if (cc == "vc") {
        "no"
    } else if (cc == "hi") {
        "a"
    } else if (cc == "ls") {
        "be"
    } else if (cc == "lt") {
        "l"
    } else if (cc == "gt") {
        "g"
    } else {
        cc
    }
}

/// Decide AArch64 condition cc from the current flags source: 1 always, 0 never, -1 data dependent.
pub fn xca_decide(cc: String, src: Val) -> i64 {
    let k = xca_cc(cc);
    if ((k == "al") || (k == "nv")) {
        1
    } else if (pairp(src) && (head(src) == "nzcv")) {
        xca_nzcv_decide(cc, nth(1, src))
    } else {
        xcb_decide(k, src)
    }
}

/// Flags source of a logical result r (ands/tst set C = V = 0, so only Z is decided).
pub fn xca_logic_src(r: Val) -> Val {
    if (al_truthy(&(xct_known_p(r))) && (xct_ko(r) == 0)) {
        vec!["zf", 1]
    } else if (!(xct_ko(r) == 0)) {
        vec!["zf", 0]
    } else {
        None
    }
}

/// Element size of a logical immediate (N, imms): 64 when N = 1, else 32/16/8/4/2 from the leading ones of imms.
pub fn xca_bm_esize(n: i64, imms: i64) -> i64 {
    if (n == 1) {
        64
    } else if ((imms & 32) == 0) {
        32
    } else if ((imms & 16) == 0) {
        16
    } else if ((imms & 8) == 0) {
        8
    } else if ((imms & 4) == 0) {
        4
    } else {
        2
    }
}

/// Bit i (0..63) of the decoded logical immediate (N, immr, imms): an element of S+1 ones rotated right by R.
pub fn xca_bm_bit(n: i64, immr: i64, imms: i64, i: i64) -> bool {
    let e = xca_bm_esize(n, imms);
    let m = al_wrap((e - 1));
    let j = (i & m);
    ((al_wrap((j + (immr & m))) & m) <= (imms & m))
}

/// Low-16-bit pattern of the logical immediate from bit i (accumulated into acc).
pub fn xca_bm_lo(n: i64, immr: i64, imms: i64, i: i64, acc: i64) -> i64 {
    if (i >= 16) {
        acc
    } else {
        xca_bm_lo(n, immr, imms, al_wrap((i + 1)), if al_truthy(&(xca_bm_bit(n, immr, imms, i))) {
            (acc | al_wrap((1 << (i & 63))))
        } else {
            acc
        })
    }
}

/// True when any bit i..hi of the logical immediate is set.
pub fn xca_bm_any(n: i64, immr: i64, imms: i64, i: i64, hi: i64) -> bool {
    if (i > hi) {
        None
    } else if al_truthy(&(xca_bm_bit(n, immr, imms, i))) {
        true
    } else {
        xca_bm_any(n, immr, imms, al_wrap((i + 1)), hi)
    }
}

/// Public abstract value of a logical immediate: exact low 16 bits, hz when bits 16..63 are clear, a fixnum when bits
/// 60..63 agree, nn when bit 63 is clear.
pub fn xca_bm_av(n: i64, immr: i64, imms: i64) -> Val {
    let lo = xca_bm_lo(n, immr, imms, 0, 0);
    let hz = (!(al_truthy(&(xca_bm_any(n, immr, imms, 16, 63)))));
    let top = xca_bm_bit(n, immr, imms, 63);
    let fx = if al_truthy(&(hz)) {
        hz
    } else {
        (
            al_eq(top, xca_bm_bit(n, immr, imms, 62)) &&
            (al_eq(top, xca_bm_bit(n, immr, imms, 61)) && al_eq(top, xca_bm_bit(n, immr, imms, 60)))
        )
    };
    let v = xct_mk(None, (lo ^ 65535), lo, hz, fx, None, None);
    if (al_truthy(&(hz)) || (!(al_truthy(&(xca_bm_bit(n, immr, imms, 63)))))) {
        xct_with_nn(v)
    } else {
        v
    }
}

/// 2^(16*hw) for a wide-move halfword index.
pub fn xca_pow16(hw: i64) -> i64 {
    if (hw == 0) {
        1
    } else if (hw == 1) {
        65536
    } else if (hw == 2) {
        4294967296
    } else {
        281474976710656
    }
}

/// movk into bits 48..63 with imm: the low 16 bits of old are kept, and imm alone fixes the sign and magnitude class, so
/// the result is a fixnum when bits 60..63 all agree (imm <= 0x0fff or imm >= 0xf000) and non-negative when bit 63
/// is clear.
pub fn xca_movk_top(old: Val, imm: i64) -> Val {
    let r = xct_mk(xct_s(old), xct_kz(old), xct_ko(old), None, ((imm <= 4095) || (imm >= 61440)), None, None);
    if (imm <= 32767) {
        xct_with_nn(r)
    } else {
        r
    }
}

/// Public value of a wide constant u (any integer, read as the signed 64-bit register value it denotes): exact when
/// that value is a fixnum, else only its low 16 bits lo.
pub fn xca_wide_av(u: Val, lo: i64) -> Val {
    let w = xca_wrap64(u);
    if al_truthy(&(xct_fix_p(w))) {
        xct_const(w)
    } else {
        xct_mk(None, (lo ^ 65535), lo, None, None, None, None)
    }
}

/// The signed 64-bit two's-complement value of the integer u (e.g. a movn result -1 - imm * 2^(16 hw)).
pub fn xca_wrap64(u: Val) -> Val {
    let m = al_mod(u, 18446744073709551616i128);
    if (m >= 9223372036854775808i128) {
        (m - 18446744073709551616i128)
    } else {
        m
    }
}

/// Carry the pointer provenance of source a onto a partial rewrite r (movk, sbfm): a stack pointer whose offset is
/// lost becomes unattributed, and the exact offset positions are dropped (a TCB pointer then fails closed).
pub fn xca_keep_rs(r: Val, a: Val) -> Val {
    let rs = xct_mem_rs(a);
    if rs.is_none() {
        r
    } else {
        xct_with_po(xct_with_rs(r, rs, None), None)
    }
}

/// movz / movn / movk rd, imm, lsl #16*hw.
pub fn xca_step_movw(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = head(ins);
    let d = nth(1, ins);
    let imm = nth(2, ins);
    let hw = nth(3, ins);
    if (!((xav_list_len(ins) == 4) &&
        al_truthy(&(xca_reg_ok_p(d))) &&
        al_truthy(&(xca_imm_ok_p(imm, 0, 65535))) &&
        al_truthy(&(xca_imm_ok_p(hw, 0, 3))))) {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": invalid AArch64 register or wide-move operand in ", op.to_string(), " (fail closed)")
        ), st, 3, None)
    } else {
        let u = (imm * xca_pow16(hw));
        let old = xca_rz(st, d);
        let r = (if al_eq(op, sym("movz")) { xca_wide_av(u, (if (hw == 0) { imm } else { 0 })) } else { (if al_eq(op, sym("movn")) { xca_wide_av((-1 - u), (if (hw == 0) { (imm ^ 65535) } else { 65535 })) } else { (if ((hw == 0) && al_truthy(&(xct_hz(old)))) { xca_keep_rs(xct_const(imm), old) } else { (if (hw == 0) { xca_keep_rs(xct_mk(xct_s(old), (imm ^ 65535), imm, None, None, None, None), old) } else { (if al_truthy(&(xct_known_p(old))) { xca_keep_rs(xca_wide_av((xct_ko(old) + u), xct_ko(old)), old) } else { (if (hw == 3) { xca_keep_rs(xca_movk_top(old, imm), old) } else { xca_keep_rs(xct_mk(xct_s(old), xct_kz(old), xct_ko(old), None, None, None, None), old) }) }) }) }) }) });
        (c, xca_wz(st, d, r, xcb_fresh(idx)), 0, None)
    }
}

/// Apply a constant shift kind ("lsl" / "lsr" / "asr") by k to av; a known small constant stays an exact constant. A
/// shifted stack address loses its offset, so its region set becomes unattributed (xct-mem-rs).
pub fn xca_shift_av(av: Val, kind: String, k: i64) -> Val {
    if (k == 0) {
        av
    } else if (al_truthy(&(xct_known_p(av))) && (kind == "lsl") && (al_wrap((k + 16)) < 60)) {
        xct_with_rs(xct_const(al_wrap((xct_ko(av) << (k & 63)))), xct_mem_rs(av), None)
    } else if (al_truthy(&(xct_known_p(av))) && (!(kind == "lsl"))) {
        xct_with_rs(xct_const((xct_ko(av) >> (k & 63))), xct_mem_rs(av), None)
    } else if (kind == "lsl") {
        xct_shl_k(av, k)
    } else if (kind == "lsr") {
        xct_with_nn(xct_shr_k(av, k, None))
    } else {
        xct_shr_k(av, k, true)
    }
}

/// Shift kind of a shifted-register mnemonic suffix, or nil for the plain register form.
pub fn xca_sh_kind(op: Val) -> Val {
    let s = op.to_string();
    if al_truthy(&(xav_str_ends_with_p(s, "-lsl"))) {
        "lsl"
    } else if al_truthy(&(xav_str_ends_with_p(s, "-lsr"))) {
        "lsr"
    } else if al_truthy(&(xav_str_ends_with_p(s, "-asr"))) {
        "asr"
    } else {
        None
    }
}

/// Result of a two-operand integer op family (add/sub/and/bic/orr/orn/eor) on abstract values a and b.
pub fn xca_alu2(fam: String, a: Val, b: Val) -> Val {
    if (fam == "add") {
        xct_addsub(a, b, None)
    } else if (fam == "sub") {
        xct_addsub(a, b, true)
    } else if (fam == "and") {
        xct_and(a, b)
    } else if (fam == "bic") {
        xct_and(a, xct_not(b))
    } else if (fam == "orr") {
        xct_or(a, b)
    } else if (fam == "orn") {
        xct_or(a, xct_not(b))
    } else {
        xct_xor(a, b)
    }
}

/// Operation family of a register ALU mnemonic.
pub fn xca_alu_fam(op: Val) -> String {
    let s = op.to_string();
    if al_truthy(&(xav_str_starts_with_p(s, "adds"))) {
        "add"
    } else if al_truthy(&(xav_str_starts_with_p(s, "add"))) {
        "add"
    } else if al_truthy(&(xav_str_starts_with_p(s, "subs"))) {
        "sub"
    } else if al_truthy(&(xav_str_starts_with_p(s, "sub"))) {
        "sub"
    } else if al_truthy(&(xav_str_starts_with_p(s, "and"))) {
        "and"
    } else if al_truthy(&(xav_str_starts_with_p(s, "bic"))) {
        "bic"
    } else if al_truthy(&(xav_str_starts_with_p(s, "orr"))) {
        "orr"
    } else if al_truthy(&(xav_str_starts_with_p(s, "orn"))) {
        "orn"
    } else {
        "eor"
    }
}

/// Register ALU forms (add/sub/adds/subs/and/bic/orr/orn/eor, shifted forms, add-ext/sub-ext, mvn, neg). x - x and
/// x ^ x are public zeros; adds/subs set the flags (subs with compare semantics).
pub fn xca_step_alu(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = head(ins);
    let d = nth(1, ins);
    let unary = (al_eq(op, sym("mvn-r")) || al_eq(op, sym("neg-r")));
    let ext = (al_eq(op, sym("add-ext")) || al_eq(op, sym("sub-ext")));
    let n = (if al_truthy(&(unary)) { 31 } else { nth(2, ins) });
    let m = (if al_truthy(&(unary)) { nth(2, ins) } else { nth(3, ins) });
    let kind = xca_sh_kind(op);
    let ok = if (xav_list_len(ins) == (if al_truthy(&(unary)) { 3 } else { (if (!kind.is_none()) { 5 } else { 4 }) })) {
        if al_truthy(&(xca_reg_ok_p(d))) {
            if al_truthy(&(xca_reg_ok_p(n))) {
                if al_truthy(&(xca_reg_ok_p(m))) {
                    (if kind.is_none() { true } else { xca_imm_ok_p(nth(4, ins), 0, 63) })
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
    if (!al_truthy(&(ok))) {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": invalid AArch64 register or shift operand in ", op.to_string(), " (fail closed)")
        ), st, 3, None)
    } else {
        let fam = (if al_eq(op, sym("mvn-r")) { "orn" } else { (if al_eq(op, sym("neg-r")) { "sub" } else { xca_alu_fam(op) }) });
        let a = (if al_truthy(&(ext)) { xcb_reg(st, n) } else { xca_rz(st, n) });
        let b = (if kind.is_none() { xca_rz(st, m) } else { xca_shift_av(xca_rz(st, m), kind, nth(4, ins)) });
        let same = (
            kind.is_none() &&
            (
                (!al_truthy(&(ext))) &&
                ((!al_truthy(&(unary))) && ((n == m) && ((!(n == 31)) && ((fam == "sub") || (fam == "eor")))))
            )
        );
        let r = (if al_truthy(&(same)) { xct_const(0) } else { xca_alu2(fam, a, b) });
        let st1 = if (al_truthy(&(ext)) && (d == 31)) {
            xcb_set(st, 31, r)
        } else {
            xca_wz(st, d, r, xcb_fresh(idx))
        };
        if al_eq(op, sym("subs-r")) {
            let va0 = (if ((n == 31) || (d == n)) { None } else { xcb_vn(st, n) });
            let need_vn = ((!(n == 31)) && ((!(d == n)) && va0.is_none()));
            let va = (if al_truthy(&(need_vn)) { concat("n", idx.to_string()) } else { va0 });
            let st2 = (if al_truthy(&(need_vn)) { xcb_set_vn(st1, n, a, va) } else { st1 });
            (c, xcb_set_flags_xk(
                st2,
                al_or(xct_s(a), || xct_s(b)),
                xcb_cmp_src(a, b, same),
                (if va.is_none() { None } else { cons(va, xcb_bnd(b)) }),
                xcb_small_k(b)
            ), 0, None)
        } else if al_eq(op, sym("adds-r")) {
            (c, xcb_set_flags(st1, al_or(xct_s(a), || xct_s(b)), xcb_arith_src(r)), 0, None)
        } else {
            (c, st1, 0, None)
        }
    }
}

/// Immediate add/sub (rn and rd 31 = sp; the flag-setting forms write xzr), with exact stack-offset tracking
/// and strict AArch64 0..4095 imm12 and 0..31 register validation before scaling or negation.
pub fn xca_step_addi(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = head(ins);
    let s = op.to_string();
    let d = nth(1, ins);
    let rn = nth(2, ins);
    let imm = nth(3, ins);
    if (!((xav_list_len(ins) == 4) &&
        al_truthy(&(xca_reg_ok_p(d))) &&
        al_truthy(&(xca_reg_ok_p(rn))) &&
        al_truthy(&(xca_imm_ok_p(imm, 0, 4095))))) {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": invalid register or imm12 out of AArch64 0..4095 range in ", s, " (fail closed)")
        ), st, 3, None)
    } else {
        let fl = (
            al_eq(op, sym("adds-i")) ||
            (al_eq(op, sym("adds-i12")) || (al_eq(op, sym("subs-i")) || al_eq(op, sym("subs-i12"))))
        );
        let sub_p = xav_str_starts_with_p(s, "sub");
        let k0 = (if al_truthy(&(xav_str_ends_with_p(s, "12"))) { al_wrap((imm * 4096)) } else { imm });
        let k = (if al_truthy(&(sub_p)) { al_wrap((0 - k0)) } else { k0 });
        let a = xcb_reg(st, rn);
        let b = xct_const(k0);
        let iv = c.get("iv");
        let nx = (if (al_wrap((idx + 1)) < iv.len()) { al_at(iv, al_wrap((idx + 1))) } else { None });
        let defer_al = if al_truthy(&(xav_str_ends_with_p(s, "12"))) {
            if pairp(nx) {
                if (xav_list_len(nx) == 4) {
                    if al_truthy(&(al_or(
                            (if al_truthy(&(sub_p)) { al_eq(head(nx), sym("sub-i")) } else { None }),
                            || ((!al_truthy(&(sub_p))) && al_eq(head(nx), sym("add-i")))
                        ))) {
                        ((nth(1, nx) == d) && (nth(2, nx) == d))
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
        let (c2, alv) = if (al_truthy(&(fl)) || (d == 31) || al_truthy(&(defer_al))) {
    (c, None)
} else {
    xcb_try_alloca_mat(c, a, k)
};
        if (!alv.is_none()) {
            (c2, xcb_set_vn(st, d, alv, xcb_fresh(idx)), 0, None)
        } else {
            let r = xcb_so_imm(xct_addsub(a, b, sub_p), a, k);
            if ((!al_truthy(&(fl))) && (d == 31) && (!xct_so(a).is_none()) && xct_so(r).is_none()) {
                (xct_viol(c, concat(xcb_where(c, idx), ": sp arithmetic offset overflow (fail closed)")), st, 3, None)
            } else {
                let st1 = (if al_truthy(&(fl)) { xca_wz(st, d, r, xcb_fresh(idx)) } else { (if (d == 31) { xcb_set(st, 31, r) } else { xcb_off_vn(
                    xcb_set_vn(st, d, r, xcb_fresh(idx)),
                    (if (rn == 31) { None } else { xcb_vn(st, rn) }),
                    k,
                    idx
                ) }) });
                if al_truthy(&(fl)) {
                    let va0 = (if ((rn == 31) || (d == rn)) { None } else { xcb_vn(st, rn) });
                    let need_vn = (if al_truthy(&(sub_p)) { ((!(rn == 31)) && ((!(d == rn)) && va0.is_none())) } else { None });
                    let va = (if al_truthy(&(need_vn)) { concat("n", idx.to_string()) } else { va0 });
                    let st2 = (if al_truthy(&(need_vn)) { xcb_set_vn(st1, rn, a, va) } else { st1 });
                    (c, xcb_set_flags_xk(
                        st2,
                        xct_s(a),
                        (if al_truthy(&(sub_p)) { xcb_cmp_src(a, b, None) } else { xcb_arith_src(r) }),
                        (if (al_truthy(&(sub_p)) && (!va.is_none())) { cons(va, xcb_bnd(b)) } else { None }),
                        (if al_truthy(&(sub_p)) { xcb_small_k(b) } else { None })
                    ), 0, None)
                } else {
                    (c, st1, 0, None)
                }
            }
        }
    }
}

/// Logical immediates (and/orr/eor with N = 1 or the replicated N = 0 forms). Rd = 31 encodes sp here, so such a
/// write replaces the stack pointer with an untracked value (fail closed on later stack accesses).
pub fn xca_step_bm(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = head(ins);
    let s = op.to_string();
    let d = nth(1, ins);
    let rn = nth(2, ins);
    let immr = nth(3, ins);
    let imms = nth(4, ins);
    if (!((xav_list_len(ins) == 5) &&
        al_truthy(&(xca_reg_ok_p(d))) &&
        al_truthy(&(xca_reg_ok_p(rn))) &&
        al_truthy(&(xca_imm_ok_p(immr, 0, 63))) &&
        al_truthy(&(xca_imm_ok_p(imms, 0, 63))))) {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": invalid AArch64 logical bitmask operand in ", s, " (fail closed)")
        ), st, 3, None)
    } else {
        let n = (if al_truthy(&(xav_str_ends_with_p(s, "0"))) { 0 } else { 1 });
        let mask = xca_bm_av(n, immr, imms);
        let a = xca_rz(st, rn);
        let r = (if al_truthy(&(xav_str_starts_with_p(s, "and"))) { xct_and(a, mask) } else { (if al_truthy(&(xav_str_starts_with_p(s, "orr"))) { xct_or(a, mask) } else { xct_xor(a, mask) }) });
        (c, if (d == 31) {
            xcb_set(st, 31, xct_with_rs(r, xct_rs(r), None))
        } else {
            xcb_set_vn(st, d, r, xcb_fresh(idx))
        }, 0, None)
    }
}

/// ubfm/sbfm: lsr/asr/lsl aliases are exact shifts (with the block-local (asr (lsl x 3) 3) == x identity and
/// non-wrapping public pure-scalar source VN minting for lsl #3 UB back-propagation), ubfx and ubfiz are masks plus
/// shifts, sign extensions keep their low known bits, and other bitfields are plain data flow.
pub fn xca_step_bfm(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let sg = al_eq(head(ins), sym("sbfm"));
    let d = nth(1, ins);
    let s = nth(2, ins);
    let immr = nth(3, ins);
    let imms = nth(4, ins);
    if (!((xav_list_len(ins) == 5) &&
        al_truthy(&(xca_reg_ok_p(d))) &&
        al_truthy(&(xca_reg_ok_p(s))) &&
        al_truthy(&(xca_imm_ok_p(immr, 0, 63))) &&
        al_truthy(&(xca_imm_ok_p(imms, 0, 63))))) {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": invalid AArch64 bitfield operand in ", head(ins).to_string(), " (fail closed)")
        ), st, 3, None)
    } else {
        let a = xca_rz(st, s);
        let vn0 = (if (s == 31) { None } else { xcb_vn(st, s) });
        let lsl_k = if ((!al_truthy(&(sg))) && (imms < 63) && (al_wrap((imms + 1)) == immr)) {
            al_wrap((64 - immr))
        } else {
            -1
        };
        let mint = if (lsl_k == 3) {
            if vn0.is_none() {
                if (!(s == 31)) {
                    if (!(d == 31)) {
                        if (!(d == s)) {
                            if al_truthy(&(xct_nn(a))) {
                                if al_truthy(&(xct_fx(a))) {
                                    (if (!al_truthy(&(xct_s(a)))) { xct_scalar_p(a) } else { None })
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
        let vn = (if al_truthy(&(mint)) { concat("s", idx.to_string()) } else { vn0 });
        let st0 = (if al_truthy(&(mint)) { xcb_set_vn(st, s, a, vn) } else { st });
        let orig = if (al_truthy(&(sg)) && (imms == 63) && (immr == 3) && (!vn.is_none())) {
            (al_at(st0, 3)).get(concat("h", vn.to_string()))
        } else {
            None
        };
        let nvn = (if orig.is_none() { xcb_fresh(idx) } else { orig });
        let r = (if ((imms == 63) && al_truthy(&(sg))) { xct_shr_k(a, immr, true) } else { (if (imms == 63) { xca_shift_av(a, "lsr", immr) } else { (if (lsl_k >= 0) { xct_shl_k(a, lsl_k) } else { (if al_truthy(&(sg)) { xca_sext(a, immr, imms) } else { (if (imms >= immr) { xca_ubfx(xca_shift_av(a, "lsr", immr), al_wrap((al_wrap((imms - immr)) + 1))) } else { xct_shl_k(xca_ubfx(a, al_wrap((imms + 1))), al_wrap((64 - immr))) }) }) }) }) });
        let st1 = xca_wz(st0, d, r, nvn);
        (c, if ((lsl_k == 3) && al_truthy(&(xct_fx(a))) && (!vn.is_none()) && (!(d == 31))) {
            xcb_set_sh3(st1, nvn, vn)
        } else {
            st1
        }, 0, None)
    }
}

/// Keep the low w bits of a (ubfx / uxtb / uxth / uxtw): non-negative, and a fixnum when w <= 60; a stack address
/// loses its offset (xct-mem-rs).
pub fn xca_ubfx(a: Val, w: i64) -> Val {
    let r = (if (w <= 16) { xct_and(a, xct_const(al_wrap((al_wrap((1 << (w & 63))) - 1)))) } else { xct_mk(xct_s(a), xct_kz(a), xct_ko(a), None, (w <= 60), xct_mem_rs(a), None) });
    xct_with_nn(r)
}

/// Signed bitfield extract: sxtb/sxth/sxtw (immr = 0) keep the low imms+1 known bits; the result of a field no wider
/// than 61 bits is a fixnum (a signed 61-bit field spans exactly the fixnum range).
pub fn xca_sext(a: Val, immr: i64, imms: i64) -> Val {
    let w = al_wrap((al_wrap((imms - immr)) + 1));
    let fx = ((imms >= immr) && (w <= 61));
    if (immr == 0) {
        let m = (if (w >= 16) { 65535 } else { al_wrap((al_wrap((1 << (w & 63))) - 1)) });
        xca_keep_rs(xct_mk(xct_s(a), (xct_kz(a) & m), (xct_ko(a) & m), None, fx, None, None), a)
    } else {
        xca_keep_rs(xct_mk(xct_s(a), 0, 0, None, fx, None, None), a)
    }
}

/// Constant rotates (ror-i32 zero-extends), bit reversal, byte reversal and count-leading-zeros: data flow.
pub fn xca_step_bits(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = head(ins);
    let d = nth(1, ins);
    let s = nth(2, ins);
    let rot = (al_eq(op, sym("ror-i32")) || al_eq(op, sym("ror-i64")));
    let lim = (if al_eq(op, sym("ror-i32")) { 31 } else { 63 });
    if (!(al_truthy(&(xca_reg_ok_p(d))) &&
        al_truthy(&(xca_reg_ok_p(s))) &&
        al_truthy(&(if al_truthy(&(rot)) {
            (if (xav_list_len(ins) == 4) { xca_imm_ok_p(nth(3, ins), 0, lim) } else { None })
        } else {
            (xav_list_len(ins) == 3)
        })))) {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": invalid AArch64 register or rotate operand in ", op.to_string(), " (fail closed)")
        ), st, 3, None)
    } else {
        let a = xca_rz(st, s);
        let r = (if al_eq(op, sym("clz")) { xct_mk(xct_s(a), 65408, 0, true, true, None, None) } else { (if (al_eq(op, sym("ror-i32")) || al_eq(op, sym("rev32"))) { xct_zext(xct_data(vec![a]), 32) } else { xct_data(vec![a]) }) });
        (c, xca_wz(st, d, r, xcb_fresh(idx)), 0, None)
    }
}

/// Record block-local fixnum*k (0..8) multiply tag so smulh+mul+cmp-r-asr63 proves no signed 64-bit overflow.
pub fn xca_mul_fix_tag(st: Val, rn: i64, a: Val, rm: i64, b: Val) -> Val {
    let vn = (if (rn == 31) { None } else { xcb_vn(st, rn) });
    let vm = (if (rm == 31) { None } else { xcb_vn(st, rm) });
    if ((!vn.is_none()) && al_truthy(&(xct_fix_mul_no_ovf_p(a, b)))) {
        vec![vn, xct_ko(b)]
    } else if ((!vm.is_none()) && al_truthy(&(xct_fix_mul_no_ovf_p(b, a)))) {
        vec![vm, xct_ko(a)]
    } else {
        None
    }
}

/// Multiply, multiply-add/sub, high multiplies (constant time on AArch64), divisions (a sink on secrets), variable
/// shifts and rotates (a secret count is a sink, matching the x86-64 cl rule) and CRC32C (data flow).
pub fn xca_step_mul(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = head(ins);
    let d = nth(1, ins);
    let rn = nth(2, ins);
    let rm = nth(3, ins);
    let m4 = (al_eq(op, sym("madd")) || al_eq(op, sym("msub")));
    if (!(al_truthy(&(xca_reg_ok_p(d))) &&
        al_truthy(&(xca_reg_ok_p(rn))) &&
        al_truthy(&(xca_reg_ok_p(rm))) &&
        al_truthy(&(if al_truthy(&(m4)) {
            (if (xav_list_len(ins) == 5) { xca_reg_ok_p(nth(4, ins)) } else { None })
        } else {
            (xav_list_len(ins) == 4)
        })))) {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": invalid AArch64 register operand in ", op.to_string(), " (fail closed)")
        ), st, 3, None)
    } else {
        let a = xca_rz(st, rn);
        let b = xca_rz(st, rm);
        let acc = (if al_truthy(&(m4)) { xca_rz(st, nth(4, ins)) } else { None });
        let div = (al_eq(op, sym("sdiv")) || (al_eq(op, sym("udiv")) || al_eq(op, sym("udiv32"))));
        let vsh = (
            al_eq(op, sym("lslv")) ||
            (
                al_eq(op, sym("lsrv")) ||
                (al_eq(op, sym("asrv")) || (al_eq(op, sym("rorv")) || al_eq(op, sym("rorv32"))))
            )
        );
        let c1 = (if (al_truthy(&(div)) && (al_truthy(&(xct_s(a))) || al_truthy(&(xct_s(b))))) { xct_viol(c, concat(xcb_where(c, idx), ": secret operand to variable-latency ", op.to_string())) } else { (if (al_truthy(&(vsh)) && al_truthy(&(xct_s(b)))) { xct_viol(c, concat(xcb_where(c, idx), ": secret variable shift count in ", op.to_string())) } else { c }) });
        let ftag = if (al_eq(op, sym("mul")) || al_eq(op, sym("smulh"))) {
            xca_mul_fix_tag(st, rn, a, rm, b)
        } else {
            None
        };
        let r = (if al_eq(op, sym("mul")) { (if (al_truthy(&(xct_known_p(b))) && (xct_ko(b) == 8)) { xct_shl_k(a, 3) } else { (if (al_truthy(&(xct_known_p(a))) && (xct_ko(a) == 8)) { xct_shl_k(b, 3) } else { xct_mul(a, b) }) }) } else { (if al_eq(op, sym("madd")) { xct_addsub(acc, xct_mul(a, b), None) } else { (if al_eq(op, sym("msub")) { xct_addsub(acc, xct_mul(a, b), true) } else { (if (al_truthy(&(vsh)) && al_truthy(&(xct_known_p(b)))) { xca_vshift_k(op, a, (xct_ko(b) & (if al_eq(op, sym("rorv32")) { 31 } else { 63 }))) } else { (if (al_eq(op, sym("asrv")) && al_truthy(&(xct_fx(a)))) { map_put(xct_data(vec![a, b]), 4, true) } else { (if (al_eq(op, sym("udiv32")) ||
            al_eq(op, sym("rorv32")) ||
            al_truthy(&(xav_str_starts_with_p(op.to_string(), "crc32c")))) { xct_zext(xct_data(vec![a, b]), 32) } else { xct_data(vec![a, b]) }) }) }) }) }) });
        let nvn = xcb_fresh(idx);
        let st1 = xca_wz(st, d, r, nvn);
        let st2 = if ((!ftag.is_none()) && (!(d == 31))) {
            vec![
                al_at(st1, 0),
                al_at(st1, 1),
                al_at(st1, 2),
                map_put(al_at(st1, 3), concat((if al_eq(op, sym("smulh")) { "mh" } else { "ml" }), nvn.to_string()), ftag)
            ]
        } else {
            st1
        };
        (c1, st2, 0, None)
    }
}

/// A variable shift whose count is a known constant k.
pub fn xca_vshift_k(op: Val, a: Val, k: i64) -> Val {
    if al_eq(op, sym("lslv")) {
        xca_shift_av(a, "lsl", k)
    } else if al_eq(op, sym("lsrv")) {
        xca_shift_av(a, "lsr", k)
    } else if al_eq(op, sym("asrv")) {
        xca_shift_av(a, "asr", k)
    } else if al_eq(op, sym("rorv32")) {
        xct_zext(xct_data(vec![a]), 32)
    } else {
        xct_data(vec![a])
    }
}

/// Register moves: mov-rr with operand 31 moves to or from sp; pure public scalar copies mint a block-local VN if absent.
pub fn xca_step_mov(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let d = nth(1, ins);
    let s = nth(2, ins);
    if (!((xav_list_len(ins) == 3) && al_truthy(&(xca_reg_ok_p(d))) && al_truthy(&(xca_reg_ok_p(s))))) {
        (xct_viol(c, concat(xcb_where(c, idx), ": invalid AArch64 register operand in mov-rr (fail closed)")), st, 3, None)
    } else if (d == 31) {
        (c, xcb_set(st, 31, xcb_reg(st, s)), 0, None)
    } else if ((s == 27) && al_truthy(&(xct_hp_reg_p(xcb_reg(st, 27))))) {
        let (c2, st2) = xcb_hp_copy(c, st, d, 27, idx);
        (c2, st2, 0, None)
    } else {
        let v = xcb_reg(st, s);
        let vn0 = xcb_vn(st, s);
        let mint = if vn0.is_none() {
            if (!(d == s)) {
                if (!(s == 31)) {
                    if (!al_truthy(&(xct_hp_reg_p(v)))) {
                        (if (!al_truthy(&(xct_s(v)))) { xct_scalar_p(v) } else { None })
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
        let vn = (if al_truthy(&(mint)) { xcb_fresh(idx) } else { vn0 });
        let st0 = (if al_truthy(&(mint)) { xcb_set_vn(st, s, v, vn) } else { st });
        (c, xcb_set_vn(st0, d, v, vn), 0, None)
    }
}

/// Validate AArch64 cmp/cmn/tst/ccmp operand registers and encodable immediate ranges; returns nil or diagnostic suffix.
pub fn xca_cmp_op_err(op: Val, ins: Vec<Val>) -> Option<String> {
    let al = xav_list_len(ins);
    let n = nth(1, ins);
    let kind = xca_sh_kind(op);
    if (!al_truthy(&(xca_reg_ok_p(n)))) {
        "invalid AArch64 register in compare (fail closed)"
    } else if (al_eq(op, sym("cmp-i")) ||
        al_eq(op, sym("cmp-i12")) ||
        al_eq(op, sym("cmn-i")) ||
        al_eq(op, sym("cmn-i12"))) {
        if ((al == 3) && al_truthy(&(xca_imm_ok_p(nth(2, ins), 0, 4095)))) {
            None
        } else {
            "compare immediate out of AArch64 0..4095 range (fail closed)"
        }
    } else if al_eq(op, sym("ccmp-i")) {
        if ((al == 5) &&
            al_truthy(&(xca_imm_ok_p(nth(2, ins), 0, 31))) &&
            al_truthy(&(xca_imm_ok_p(nth(3, ins), 0, 15))) &&
            stringp(nth(4, ins))) {
            None
        } else {
            "invalid AArch64 ccmp-i operand (fail closed)"
        }
    } else if (al_eq(op, sym("tst-bm")) || al_eq(op, sym("tst-bm0"))) {
        if ((al == 4) &&
            al_truthy(&(xca_imm_ok_p(nth(2, ins), 0, 63))) &&
            al_truthy(&(xca_imm_ok_p(nth(3, ins), 0, 63)))) {
            None
        } else {
            "invalid AArch64 tst-bm operand (fail closed)"
        }
    } else if (!kind.is_none()) {
        if ((al == 4) &&
            al_truthy(&(xca_reg_ok_p(nth(2, ins)))) &&
            al_truthy(&(xca_imm_ok_p(nth(3, ins), 0, 63)))) {
            None
        } else {
            "invalid AArch64 shifted compare operand (fail closed)"
        }
    } else if (!((al == 3) && al_truthy(&(xca_reg_ok_p(nth(2, ins)))))) {
        "invalid AArch64 register in compare (fail closed)"
    } else {
        None
    }
}

/// cmp/cmn/tst (register, shifted, immediate, sp, bitmask) and ccmp: flags only. The compare (asr (lsl x 3) 3)
/// == x of a fixnum range check is decided through the block-local identity map.
pub fn xca_step_cmp(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = head(ins);
    let cerr = xca_cmp_op_err(op, ins);
    if (!cerr.is_none()) {
        (xct_viol(c, concat(xcb_where(c, idx), ": ", cerr)), st, 3, None)
    } else {
        let s = op.to_string();
        let imm_p = (
            al_eq(op, sym("cmp-i")) ||
            (
                al_eq(op, sym("cmp-i12")) ||
                (al_eq(op, sym("cmn-i")) || (al_eq(op, sym("cmn-i12")) || al_eq(op, sym("ccmp-i"))))
            )
        );
        let bm_p = (al_eq(op, sym("tst-bm")) || al_eq(op, sym("tst-bm0")));
        let n = nth(1, ins);
        let sp_n = if al_truthy(&((if al_truthy(&(imm_p)) { imm_p } else { al_eq(op, sym("cmp-sp")) }))) {
            (!(al_eq(op, sym("ccmp-i"))))
        } else {
            None
        };
        let a = (if al_truthy(&(sp_n)) { xcb_reg(st, n) } else { xca_rz(st, n) });
        let kind = (if al_eq(op, sym("cmp-r-asr63")) { "asr" } else { xca_sh_kind(op) });
        let k = (if al_eq(op, sym("cmp-r-asr63")) { 63 } else { (if kind.is_none() { 0 } else { nth(3, ins) }) });
        let b = (if al_truthy(&(xav_str_ends_with_p(s, "12"))) { xct_const(al_wrap((nth(2, ins) * 4096))) } else { (if al_truthy(&(imm_p)) { xct_const(nth(2, ins)) } else { (if al_truthy(&(bm_p)) { xca_bm_av((if al_eq(op, sym("tst-bm0")) { 0 } else { 1 }), nth(2, ins), nth(3, ins)) } else { xca_shift_av(xca_rz(st, nth(2, ins)), (if kind.is_none() { "lsl" } else { kind }), k) }) }) });
        let va = (if ((n == 31) && (!al_truthy(&(sp_n)))) { None } else { xcb_vn(st, n) });
        let vm = if (al_truthy(&(imm_p)) || al_truthy(&(bm_p)) || (nth(2, ins) == 31)) {
            None
        } else {
            xcb_vn(st, nth(2, ins))
        };
        let sh3 = (
            (kind == "asr") &&
            (
                (k == 3) &&
                (
                    (!vm.is_none()) &&
                    ((!va.is_none()) && ((al_at(st, 3)).get(concat("h", vm.to_string())) == va))
                )
            )
        );
        let mh = if (al_eq(op, sym("cmp-r-asr63")) && (!va.is_none())) {
            (al_at(st, 3)).get(concat("mh", va.to_string()))
        } else {
            None
        };
        let ml = if (al_eq(op, sym("cmp-r-asr63")) && (!vm.is_none())) {
            (al_at(st, 3)).get(concat("ml", vm.to_string()))
        } else {
            None
        };
        let movf = ((!mh.is_none()) && (mh == ml));
        let same = if al_truthy(&(sh3)) {
            sh3
        } else {
            if al_truthy(&(movf)) {
                movf
            } else {
                (
                    (
                        (!al_truthy(&(imm_p))) &&
                        ((!al_truthy(&(bm_p))) && (kind.is_none() && ((n == nth(2, ins)) && (!(n == 31)))))
                    ) ||
                    (kind.is_none() && ((!va.is_none()) && (va == vm)))
                )
            }
        };
        let fs = al_or(xct_s(a), || xct_s(b));
        if al_eq(op, sym("ccmp-i")) {
            xca_step_ccmp(c, st, ins, a, b, same, fs)
        } else if (al_eq(op, sym("cmn-i")) || al_eq(op, sym("cmn-i12"))) {
            (c, xcb_set_flags(st, fs, xcb_arith_src(xct_addsub(a, b, None))), 0, None)
        } else if al_truthy(&(xav_str_starts_with_p(s, "tst"))) {
            (c, xcb_set_flags(st, fs, xca_logic_src((if al_truthy(&(same)) { a } else { xct_and(a, b) }))), 0, None)
        } else {
            let need_vn = (va.is_none() && (!(n == 31)));
            let va1 = (if al_truthy(&(need_vn)) { xcb_fresh(idx) } else { va });
            let st1 = (if al_truthy(&(need_vn)) { xcb_set_vn(st, n, a, va1) } else { st });
            (c, xcb_set_flags_xk(
                st1,
                fs,
                xcb_cmp_src(a, b, same),
                (if va1.is_none() { None } else { cons(va1, xcb_bnd(b)) }),
                xcb_small_k(b)
            ), 0, None)
        }
    }
}

/// ccmp-i rn #imm #nzcv cond: when cond is decided on the current flags the result is either the compare of rn with
/// imm or the constant NZCV nibble (both carry only their own taint); an undecided cond joins both and the flags taint.
pub fn xca_step_ccmp(c: XaiCfgMap, st: Val, ins: Val, a: Val, b: Val, same: bool, fs: bool) -> Val {
    let fl = xcb_flags(st);
    let dec = xca_decide(nth(4, ins), al_at(fl, 1));
    if (dec == 1) {
        (c, xcb_set_flags(st, fs, xcb_cmp_src(a, b, same)), 0, None)
    } else if (dec == 0) {
        (c, xcb_set_flags(st, None, vec!["nzcv", nth(3, ins)]), 0, None)
    } else {
        (c, xcb_set_flags(st, (if al_truthy(&(fs)) { fs } else { al_at(fl, 0) }), None), 0, None)
    }
}

/// Decision of AArch64 condition cc on the constant flags nibble nz (N = 8, Z = 4, C = 2, V = 1): 1, 0, or -1 when
/// cc is not a condition name.
pub fn xca_nzcv_decide(cc: String, nz: i64) -> i64 {
    let n = ((nz & 8) == 8);
    let z = ((nz & 4) == 4);
    let cf = ((nz & 2) == 2);
    let v = ((nz & 1) == 1);
    let r = (if (cc == "eq") { z } else { (if (cc == "ne") { (!al_truthy(&(z))) } else { (if ((cc == "cs") || (cc == "hs")) { cf } else { (if ((cc == "cc") || (cc == "lo")) { (!al_truthy(&(cf))) } else { (if (cc == "mi") { n } else { (if (cc == "pl") { (!al_truthy(&(n))) } else { (if (cc == "vs") { v } else { (if (cc == "vc") { (!al_truthy(&(v))) } else { (if (cc == "hi") { (if al_truthy(&(cf)) { (!al_truthy(&(z))) } else { None }) } else { (if (cc == "ls") { (if (!al_truthy(&(cf))) { true } else { z }) } else { (if (cc == "ge") { al_eq(n, v) } else { (if (cc == "lt") { (!(al_eq(n, v))) } else { (if (cc == "gt") { ((!al_truthy(&(z))) && al_eq(n, v)) } else { (if (cc == "le") { (if al_truthy(&(z)) { z } else { (!(al_eq(n, v))) }) } else { (if ((cc == "al") || (cc == "nv")) { true } else { sym("unk") }) }) }) }) }) }) }) }) }) }) }) }) }) }) });
    if al_eq(r, sym("unk")) {
        -1
    } else if al_truthy(&(r)) {
        1
    } else {
        0
    }
}

/// csel/csinc/csinv/csneg and cset: constant-time selects whose result joins both arms and the flags taint.
pub fn xca_step_csel(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = head(ins);
    let d = nth(1, ins);
    let cset_p = al_eq(op, sym("cset"));
    let cc = (if al_truthy(&(cset_p)) { nth(2, ins) } else { nth(4, ins) });
    let ok = if al_truthy(&(xca_reg_ok_p(d))) {
        if stringp(cc) {
            if al_truthy(&(cset_p)) {
                (xav_list_len(ins) == 3)
            } else {
                if (xav_list_len(ins) == 5) {
                    (if al_truthy(&(xca_reg_ok_p(nth(2, ins)))) { xca_reg_ok_p(nth(3, ins)) } else { None })
                } else {
                    None
                }
            }
        } else {
            None
        }
    } else {
        None
    };
    if (!al_truthy(&(ok))) {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": invalid AArch64 select operand in ", op.to_string(), " (fail closed)")
        ), st, 3, None)
    } else {
        let fl = xcb_flags(st);
        let fs = al_at(fl, 0);
        let dec = xca_decide(cc, al_at(fl, 1));
        let a = (if al_truthy(&(cset_p)) { xct_const(1) } else { xca_rz(st, nth(2, ins)) });
        let m = (if al_truthy(&(cset_p)) { xct_const(0) } else { xca_rz(st, nth(3, ins)) });
        let b = (if al_eq(op, sym("csinc")) { xct_addsub(m, xct_const(1), None) } else { (if al_eq(op, sym("csinv")) { xct_not(m) } else { (if al_eq(op, sym("csneg")) { xct_addsub(xct_const(0), m, true) } else { m }) }) });
        let r = (if (dec == 1) { a } else { (if (dec == 0) { b } else { (if al_truthy(&(cset_p)) { xct_mk(fs, 65534, 0, true, true, None, None) } else { {
            let j = xct_join(a, b);
            xct_with_s(j, al_or(xct_s(j), || fs))
        } }) }) });
        (c, xca_wz(st, d, r, xcb_fresh(idx)), 0, None)
    }
}

/// Access shape of a single-register load/store mnemonic: (list width signed-p vector-p) or nil.
pub fn xca_mem_shape(op: Val) -> Val {
    let s = op.to_string();
    if (al_truthy(&(xav_str_ends_with_p(s, "sw-x"))) || al_truthy(&(xav_str_ends_with_p(s, "sw-rx")))) {
        vec![4, true, None]
    } else if (al_truthy(&(xav_str_ends_with_p(s, "sh-x"))) || al_truthy(&(xav_str_ends_with_p(s, "sh-rx")))) {
        vec![2, true, None]
    } else if (al_truthy(&(xav_str_ends_with_p(s, "sb-x"))) || al_truthy(&(xav_str_ends_with_p(s, "sb-rx")))) {
        vec![1, true, None]
    } else if (al_truthy(&(xav_str_ends_with_p(s, "-x"))) || al_truthy(&(xav_str_ends_with_p(s, "-rx")))) {
        vec![8, None, None]
    } else if (al_truthy(&(xav_str_ends_with_p(s, "-w"))) || al_truthy(&(xav_str_ends_with_p(s, "-rw")))) {
        vec![4, None, None]
    } else if (al_truthy(&(xav_str_ends_with_p(s, "-h"))) || al_truthy(&(xav_str_ends_with_p(s, "-rh")))) {
        vec![2, None, None]
    } else if (al_truthy(&(xav_str_ends_with_p(s, "-b"))) || al_truthy(&(xav_str_ends_with_p(s, "-rb")))) {
        vec![1, None, None]
    } else if (al_truthy(&(xav_str_ends_with_p(s, "-d"))) || al_truthy(&(xav_str_ends_with_p(s, "-rd")))) {
        vec![8, None, true]
    } else if (al_truthy(&(xav_str_ends_with_p(s, "-s"))) || al_truthy(&(xav_str_ends_with_p(s, "-rs")))) {
        vec![4, None, true]
    } else if (al_truthy(&(xav_str_ends_with_p(s, "-q"))) || al_truthy(&(xav_str_ends_with_p(s, "-rq")))) {
        vec![16, None, true]
    } else {
        None
    }
}

/// Register key of transfer register rt for a GPR (31 = xzr) or vector access.
pub fn xca_rt_key(rt: i64, vec_p: bool) -> i64 {
    if al_truthy(&(vec_p)) {
        xca_v(rt)
    } else {
        rt
    }
}

/// Value stored from transfer register rt.
pub fn xca_st_val(st: Val, rt: i64, vec_p: bool) -> Val {
    if al_truthy(&(vec_p)) {
        xcb_reg(st, xca_v(rt))
    } else {
        xca_rz(st, rt)
    }
}

/// Load w bytes into key dst from [b + ix*sc + disp] (ix -1 = none) as dynamic value number vn, routing x28-relative
/// accesses to the TCB map.
pub fn xca_ld(c: XaiCfgMap, st: Val, idx: i64, dst: i64, b: i64, ix: i64, sc: i64, disp: i64, w: i64, signed_p: bool, vn: String) -> Val {
    let tco = (if (ix < 0) { xca_tc_off(xcb_reg(st, b), disp) } else { None });
    if (!tco.is_none()) {
        let (c1, v) = xcb_tc_load_w(c, st, tco, w, signed_p, xcb_where(c, idx));
        (xcb_addr_check(c1, st, b, ix, idx), (if (dst == 31) { st } else { xcb_set_vn(st, dst, v, vn) }), 0, None)
    } else {
        let (c2, av) = xcb_load_sc(c, st, b, ix, sc, disp, w, signed_p, idx);
        (c2, (if (dst == 31) { st } else { (if (dst < 31) { xcb_bind_stack_ld_vn(c2, st, dst, b, ix, disp, w, av, vn) } else { xcb_set_vn(st, dst, av, vn) }) }), 0, None)
    }
}

/// An exact TCB slot value joined with the taint the "tcb" region record collected from stores through TCB pointers
/// (read raw here: xct-rg-get reads the region as fully secret) and with sticky "unkst" for unattributed secret
/// stores, so the "gs" map and region store never disagree or launder an unattributed secret store through TCB.
pub fn xca_tc_region_join(c: XaiCfgMap, v: Val) -> Val {
    let r = c.get("store").get("tcb");
    if (al_truthy(&(c.get("unkst"))) ||
        ((!r.is_none()) && (!((al_or(al_at(r, 0), || al_at(r, 1))).is_none())))) {
        xct_join(v, xct_mk(true, 0, 0, None, None, None, None))
    } else {
        v
    }
}

/// True when base value b may point into the thread control block.
pub fn xca_tc_p(b: Val) -> bool {
    let rs = xct_rs(b);
    ((!rs.is_none()) && rs.contains_key("tcb"))
}

/// Store w bytes of v to [b + ix*sc + disp]. Any store through a pointer that may reach the thread control block
/// (exact, indexed via either base or index reg, computed or joined) passes the TCB sink check (xcb-tc-store-check: a
/// secret value is a sink unless it is an exact 8-byte write of a tagged fixnum or of a public pointer into a GC-scanned
/// value slot, whose region taint the slot carries back to its reader as a GC frame slot would; a stack address only
/// as the multi-value marker; never over the self-pointer word); exact offsets update "gs" and the path-tracked slots,
/// and any other offset may land anywhere, so xcb-store treats it as an unattributed store.
pub fn xca_st(c: XaiCfgMap, st: Val, idx: i64, b: i64, ix: i64, sc: i64, disp: i64, w: i64, v: Val) -> Val {
    let base = xcb_reg(st, b);
    let tco = (if (ix < 0) { xca_tc_off(base, disp) } else { None });
    let tc_p = al_or(xca_tc_p(base), || (if (ix >= 0) { xca_tc_p(xcb_reg(st, ix)) } else { None }));
    let c1 = (if al_truthy(&(tc_p)) { xcb_tc_store_check(c, tco, w, v, xcb_where(c, idx)) } else { c });
    if (!tco.is_none()) {
        let c2 = xcb_addr_check(c1, st, b, ix, idx);
        (xcb_tc_gs_store(c2, tco, w, v), xcb_tc_store_path(st, tco, w, v), 0, None)
    } else {
        let (c2, st2) = xcb_store_sc(c1, st, b, ix, sc, disp, w, v, idx);
        (c2, (if al_truthy(&(tc_p)) { xcb_drop_tc(st2) } else { st2 }), 0, None)
    }
}

/// True when single-register AArch64 memory mnemonic string s is a register-offset form (ldr-r* / str-r*).
pub fn xca_reg_mem_p(s: String) -> bool {
    al_or(
        xav_str_ends_with_p(s, "-rx"),
        || al_or(
            xav_str_ends_with_p(s, "-rw"),
            || al_or(
                xav_str_ends_with_p(s, "-rh"),
                || al_or(
                    xav_str_ends_with_p(s, "-rb"),
                    || al_or(
                        xav_str_ends_with_p(s, "-rd"),
                        || al_or(xav_str_ends_with_p(s, "-rs"), || xav_str_ends_with_p(s, "-rq"))
                    )
                )
            )
        )
    )
}

/// Validate AArch64 single-register memory operands (registers 0..31 and encodable offset/shift); nil or diagnostic suffix.
pub fn xca_mem_op_err(s: String, w: i64, ins: Vec<Val>) -> Option<String> {
    let al = xav_list_len(ins);
    let rt = nth(1, ins);
    let b = nth(2, ins);
    let reg_p = xca_reg_mem_p(s);
    let acq = al_or(xav_str_starts_with_p(s, "ldar"), || xav_str_starts_with_p(s, "stlr"));
    let unsc = al_or(xav_str_starts_with_p(s, "ldur"), || xav_str_starts_with_p(s, "stur"));
    if ((!al_truthy(&(xca_reg_ok_p(rt)))) || (!al_truthy(&(xca_reg_ok_p(b))))) {
        "invalid AArch64 register in memory operand (fail closed)"
    } else if al_truthy(&(acq)) {
        if (al == 3) {
            None
        } else {
            "malformed AArch64 acquire/release memory operand (fail closed)"
        }
    } else if al_truthy(&(reg_p)) {
        if ((al == 5) &&
            al_truthy(&(xca_reg_ok_p(nth(3, ins)))) &&
            al_truthy(&(xca_imm_ok_p(nth(4, ins), 0, 1)))) {
            None
        } else {
            "invalid AArch64 register-offset memory operand (fail closed)"
        }
    } else if al_truthy(&(unsc)) {
        if ((al == 4) && al_truthy(&(xca_imm_ok_p(nth(3, ins), -256, 255)))) {
            None
        } else {
            "unscaled memory offset out of AArch64 -256..255 simm9 range (fail closed)"
        }
    } else if (!((al == 4) &&
        al_truthy(&(xca_imm_ok_p(nth(3, ins), 0, al_wrap((4095 * w))))) &&
        (al_mod(nth(3, ins), w) == 0))) {
        "scaled memory offset out of AArch64 range or unaligned (fail closed)"
    } else {
        None
    }
}

/// Single-register loads and stores: unscaled (ldur/stur), scaled (ldr/str byte offset), register offset
/// (ldr-r*/str-r*, index 31 = xzr, shift 1 scales index by access width w) and acquire/release (ldar/stlr at [rn]).
pub fn xca_step_mem(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = head(ins);
    let s = op.to_string();
    let sh = xca_mem_shape(op);
    let w = nth(0, sh);
    let merr = xca_mem_op_err(s, w, ins);
    if (!merr.is_none()) {
        (xct_viol(c, concat(xcb_where(c, idx), ": ", merr)), xcb_drop_sv(st), 3, None)
    } else {
        let vec_p = nth(2, sh);
        let rt = nth(1, ins);
        let b = nth(2, ins);
        let reg_p = xca_reg_mem_p(s);
        let acq = al_or(xav_str_starts_with_p(s, "ldar"), || xav_str_starts_with_p(s, "stlr"));
        let ix = (if (al_truthy(&(reg_p)) && (!(nth(3, ins) == 31))) { nth(3, ins) } else { -1 });
        let sc = (if (al_truthy(&(reg_p)) && (ix >= 0) && (nth(4, ins) == 1)) { w } else { 1 });
        let disp = (if al_truthy(&(reg_p)) { 0 } else { (if al_truthy(&(acq)) { 0 } else { nth(3, ins) }) });
        let load_p = xav_str_starts_with_p(s, "ld");
        if al_truthy(&(load_p)) {
            let jtlbl = if (al_eq(op, sym("ldr-rx")) && (sc == 8) && (ix >= 0) && (!(rt == 31))) {
                xcb_jtbl_load_lbl(c, st, b, ix)
            } else {
                None
            };
            let (c2, st2, ctl, tgt) = xca_ld(c, st, idx, xca_rt_key(rt, vec_p), b, ix, sc, disp, w, nth(1, sh), xcb_fresh(idx));
            (c2, (if jtlbl.is_none() { st2 } else { xcb_mark_jtt(st2, rt, jtlbl) }), ctl, tgt)
        } else {
            xca_st(c, st, idx, b, ix, sc, disp, w, xca_st_val(st, rt, vec_p))
        }
    }
}

/// Register pairs: ldp/stp with signed imm7 (-64..63) scaled by register size, stp-pre / ldp-post with writeback.
pub fn xca_step_pair(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = head(ins);
    let s = op.to_string();
    let w = (if al_truthy(&(xav_str_starts_with_p(s, "ldp-q"))) { 16 } else { (if al_truthy(&(xav_str_starts_with_p(s, "stp-q"))) { 16 } else { 8 }) });
    let vec_p = al_or(xav_str_ends_with_p(s, "-d-off"), || xav_str_ends_with_p(s, "-q-off"));
    let r1 = nth(1, ins);
    let r2 = nth(2, ins);
    let b = nth(3, ins);
    let imm7 = nth(4, ins);
    let ldp_p = xav_str_starts_with_p(s, "ldp");
    if (!((xav_list_len(ins) == 5) &&
        al_truthy(&(xca_reg_ok_p(r1))) &&
        al_truthy(&(xca_reg_ok_p(r2))) &&
        al_truthy(&(xca_reg_ok_p(b))) &&
        al_truthy(&(xca_imm_ok_p(imm7, -64, 63))))) {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": invalid register or imm7 out of AArch64 -64..63 range in ", s, " (fail closed)")
        ), xcb_drop_sv(st), 3, None)
    } else if (al_truthy(&(ldp_p)) && (r1 == r2)) {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": AArch64 ldp destination registers must differ (fail closed)")
        ), st, 3, None)
    } else if (al_eq(op, sym("ldp-post")) && (!(b == 31)) && ((r1 == b) || (r2 == b))) {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": AArch64 ldp-post writeback base cannot alias destination (fail closed)")
        ), st, 3, None)
    } else {
        let off = al_wrap((imm7 * w));
        if al_eq(op, sym("stp-pre")) {
            let bv = xcb_reg(st, b);
            let nbv = xcb_so_imm(xct_addsub(bv, xct_const(off), None), bv, off);
            if ((!xct_so(bv).is_none()) && xct_so(nbv).is_none()) {
                (xct_viol(c, concat(xcb_where(c, idx), ": stp-pre stack offset overflow (fail closed)")), xcb_drop_sv(st), 3, None)
            } else {
                let st1 = xcb_set(st, b, nbv);
                let (c1, st2, k1, t1) = xca_st(c, st1, idx, b, -1, 1, 0, 8, xca_rz(st, r1));
                xca_st(c1, st2, idx, b, -1, 1, 8, 8, xca_rz(st, r2))
            }
        } else if al_eq(op, sym("ldp-post")) {
            let (c1, st1) = xca_ld_pair(c, st, idx, r1, r2, b, 0, 8);
            let bv = xcb_reg(st1, b);
            let nbv = xcb_so_imm(xct_addsub(bv, xct_const(off), None), bv, off);
            if ((!xct_so(bv).is_none()) && xct_so(nbv).is_none()) {
                (xct_viol(c1, concat(xcb_where(c, idx), ": ldp-post stack offset overflow (fail closed)")), xcb_drop_sv(st1), 3, None)
            } else {
                (c1, xcb_set(st1, b, nbv), 0, None)
            }
        } else if al_truthy(&(xav_str_starts_with_p(s, "stp"))) {
            let (c1, st1, k1, t1) = xca_st(c, st, idx, b, -1, 1, off, w, xca_st_val(st, r1, vec_p));
            xca_st(c1, st1, idx, b, -1, 1, al_wrap((off + w)), w, xca_st_val(st, r2, vec_p))
        } else {
            let (c1, st1) = xca_ld_pair(c, st, idx, xca_rt_key(r1, vec_p), xca_rt_key(r2, vec_p), b, off, w);
            (c1, st1, 0, None)
        }
    }
}

/// Load a register pair from [b + off] and [b + off + w], both addressed through the base value before the pair
/// writes it, with distinct value numbers for the two loaded words: (values c st).
pub fn xca_ld_pair(c: XaiCfgMap, st: Val, idx: i64, k1: i64, k2: i64, b: i64, off: i64, w: i64) -> Val {
    let (c1, st1, x1, y1) = xca_ld(c, st, idx, k1, b, -1, 1, off, w, None, xcb_fresh(idx));
    let (c2, st2, x2, y2) = xca_ld(c1, st, idx, k2, b, -1, 1, al_wrap((off + w)), w, None, concat(xcb_fresh(idx), "p"));
    (c2, (if (k1 == 31) { st2 } else { xcb_set_vn(st2, k1, xcb_reg(st1, k1), xcb_vn(st1, k1)) }))
}

/// PC-relative address materialization and literal-pool style global loads/stores.
pub fn xca_step_adr(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = head(ins);
    let al = xav_list_len(ins);
    let r1 = nth(1, ins);
    let lbl = nth(2, ins);
    let ok = (if (al_eq(op, sym("adr-lbl")) || al_eq(op, sym("adr-ldr-x"))) { if (al == 3) {
        (if al_truthy(&(xca_reg_ok_p(r1))) { (!lbl.is_none()) } else { None })
    } else {
        None
    } } else { (if al_eq(op, sym("adr-lbl-add")) { if (al == 4) {
        if al_truthy(&(xca_reg_ok_p(r1))) {
            (if (!lbl.is_none()) { xca_imm_ok_p(nth(3, ins), 0, 7) } else { None })
        } else {
            None
        }
    } else {
        None
    } } else { if (al == 4) {
        if al_truthy(&(xca_reg_ok_p(r1))) {
            (if al_truthy(&(xca_reg_ok_p(nth(2, ins)))) { (!((nth(3, ins)).is_none())) } else { None })
        } else {
            None
        }
    } else {
        None
    } }) });
    if (!al_truthy(&(ok))) {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": invalid AArch64 operand in ", op.to_string(), " (fail closed)")
        ), st, 3, None)
    } else {
        let code_p = al_or(xav_a64_local_lbl_p(lbl), || (!stringp(lbl)));
        let p = if al_truthy(&(code_p)) {
            xct_pub()
        } else {
            xct_ptr_av(concat("g:", lbl.to_string()), "obj")
        };
        if al_eq(op, sym("adr-lbl")) {
            let st1 = xca_wz(st, r1, p, xcb_fresh(idx));
            (c, if ((!(r1 == 31)) && al_truthy(&(xcb_fn_has_jtbl_p(c, lbl)))) {
                xcb_mark_jtb(st1, r1, lbl)
            } else {
                st1
            }, 0, None)
        } else if al_eq(op, sym("adr-lbl-add")) {
            (c, xca_wz(st, r1, xct_addsub(p, xct_const(nth(3, ins)), None), xcb_fresh(idx)), 0, None)
        } else if al_eq(op, sym("adr-ldr-x")) {
            (c, xca_wz(st, r1, xct_cell_load_av(c, lbl), xcb_fresh(idx)), 0, None)
        } else {
            let lbl3 = nth(3, ins);
            (xct_rg_write_loop(
                c,
                vec![concat("g:", lbl3.to_string())],
                None,
                xct_store_taint(c, xca_rz(st, r1)),
                None
            ), xca_wz(st, nth(2, ins), xct_ptr_av(concat("g:", lbl3.to_string()), "obj"), None), 0, None)
        }
    }
}

/// Floating-point scalar/vector mnemonics (variable latency on subnormals and division: a sink on secrets).
pub fn xca_float_op_p(op: Val) -> bool {
    let __xar_case_k = op;
    if __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmsub-d") || __xar_case_k == sym("fcmp-d") || __xar_case_k == sym("scvtf-dx") || __xar_case_k == sym("fcvtzs-xd") || __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") || __xar_case_k == sym("fsqrt-s") || __xar_case_k == sym("fmadd-s") || __xar_case_k == sym("fmsub-s") || __xar_case_k == sym("fcmp-s") || __xar_case_k == sym("fcvt-ds") || __xar_case_k == sym("fcvt-sd") || __xar_case_k == sym("fcvt-sh") || __xar_case_k == sym("fcvt-hs") || __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fsqrt") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fmls") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") || __xar_case_k == sym("v-fcvtl") || __xar_case_k == sym("v-fcvtl2") || __xar_case_k == sym("v-fcvtl-h") || __xar_case_k == sym("v-fcvtl2-h") || __xar_case_k == sym("v-fcvtn-h") || __xar_case_k == sym("v-fcvtn2-h") || __xar_case_k == sym("v-faddp-d") {
        true
    } else {
        None
    }
}

/// True when arr is an encodable AArch64 NEON arrangement for opcode op.
pub fn xca_v_arr_p(op: Val, arr: Val) -> bool {
    let __xar_case_k = op;
    if __xar_case_k == sym("v-fmls") {
        (al_eq(arr, sym("s4")) || al_eq(arr, sym("d2")))
    } else if __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fsqrt") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") {
        (al_eq(arr, sym("s2")) || (al_eq(arr, sym("s4")) || al_eq(arr, sym("d2"))))
    } else if __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") {
        (
            al_eq(arr, sym("b8")) ||
            (
                al_eq(arr, sym("b16")) ||
                (
                    al_eq(arr, sym("h4")) ||
                    (al_eq(arr, sym("h8")) || (al_eq(arr, sym("s2")) || al_eq(arr, sym("s4"))))
                )
            )
        )
    } else if __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") {
        (
            al_eq(arr, sym("b8")) ||
            (
                al_eq(arr, sym("b16")) ||
                (al_eq(arr, sym("h4")) || (al_eq(arr, sym("h8")) || al_eq(arr, sym("s4"))))
            )
        )
    } else if __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") || __xar_case_k == sym("v-eor") || __xar_case_k == sym("v-bsl") {
        (al_eq(arr, sym("b8")) || al_eq(arr, sym("b16")))
    } else {
        (
            al_eq(arr, sym("b8")) ||
            (
                al_eq(arr, sym("b16")) ||
                (
                    al_eq(arr, sym("h4")) ||
                    (
                        al_eq(arr, sym("h8")) ||
                        (al_eq(arr, sym("s2")) || (al_eq(arr, sym("s4")) || al_eq(arr, sym("d2"))))
                    )
                )
            )
        )
    }
}

/// Element bit-width of a NEON arrangement symbol, or 0 if invalid.
pub fn xca_v_ebits(arr: Val) -> i64 {
    let __xar_case_k = arr;
    if __xar_case_k == sym("b8") || __xar_case_k == sym("b16") {
        8
    } else if __xar_case_k == sym("h4") || __xar_case_k == sym("h8") {
        16
    } else if __xar_case_k == sym("s2") || __xar_case_k == sym("s4") {
        32
    } else if __xar_case_k == sym("d2") {
        64
    } else {
        0
    }
}

/// True when idx is a valid lane index for an ebits-bit element in a 128-bit NEON register.
pub fn xca_v_lane_p(ebits: i64, idx: Val) -> bool {
    xca_imm_ok_p(idx, 0, {
        match ebits {
            8 => {
                15
            }
            16 => {
                7
            }
            32 => {
                3
            }
            64 => {
                1
            }
            _ => {
                -1
            }
        }
    })
}

/// Validate exact arity, 0..31 vector/GPR register indices, arrangements, and shift/lane bounds for every FP/SIMD op.
pub fn xca_simd_op_err(op: Val, ins: Vec<Val>) -> Option<String> {
    let al = xav_list_len(ins);
    let a1 = nth(1, ins);
    let a2 = nth(2, ins);
    let a3 = nth(3, ins);
    let a4 = nth(4, ins);
    let ok = {
        let __xar_case_k = op;
        if __xar_case_k == sym("v-movi0") {
            (if (al == 2) { xca_reg_ok_p(a1) } else { None })
        } else if __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fmov-ss") || __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("fmov-sx") || __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("fmov-xs") || __xar_case_k == sym("scvtf-dx") || __xar_case_k == sym("fcvtzs-xd") || __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fsqrt-s") || __xar_case_k == sym("fcvt-ds") || __xar_case_k == sym("fcvt-sd") || __xar_case_k == sym("fcvt-sh") || __xar_case_k == sym("fcvt-hs") || __xar_case_k == sym("fcmp-d") || __xar_case_k == sym("fcmp-s") || __xar_case_k == sym("cnt-8b") || __xar_case_k == sym("addv-8b") || __xar_case_k == sym("v-mov") || __xar_case_k == sym("v-fcvtl") || __xar_case_k == sym("v-fcvtl2") || __xar_case_k == sym("v-fcvtl-h") || __xar_case_k == sym("v-fcvtl2-h") || __xar_case_k == sym("v-fcvtn-h") || __xar_case_k == sym("v-fcvtn2-h") || __xar_case_k == sym("v-sxtl") || __xar_case_k == sym("v-addp-d") || __xar_case_k == sym("v-faddp-d") || __xar_case_k == sym("v-rev32") || __xar_case_k == sym("v-sha1h") || __xar_case_k == sym("v-sha1su1") || __xar_case_k == sym("v-sha256su0") || __xar_case_k == sym("v-saddlp-s4") {
            if (al == 3) {
                (if al_truthy(&(xca_reg_ok_p(a1))) { xca_reg_ok_p(a2) } else { None })
            } else {
                None
            }
        } else if __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") || __xar_case_k == sym("v-sha1c") || __xar_case_k == sym("v-sha1p") || __xar_case_k == sym("v-sha1m") || __xar_case_k == sym("v-sha1su0") || __xar_case_k == sym("v-sha256h") || __xar_case_k == sym("v-sha256h2") || __xar_case_k == sym("v-sha256su1") || __xar_case_k == sym("v-sdot-s4") || __xar_case_k == sym("v-smull-h8") || __xar_case_k == sym("v-smull2-h8") || __xar_case_k == sym("v-smull-s4") || __xar_case_k == sym("v-smull2-s4") || __xar_case_k == sym("v-addp-s4") || __xar_case_k == sym("v-zip1-d") {
            if (al == 4) {
                if al_truthy(&(xca_reg_ok_p(a1))) {
                    (if al_truthy(&(xca_reg_ok_p(a2))) { xca_reg_ok_p(a3) } else { None })
                } else {
                    None
                }
            } else {
                None
            }
        } else if __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmsub-d") || __xar_case_k == sym("fmadd-s") || __xar_case_k == sym("fmsub-s") {
            if (al == 5) {
                if al_truthy(&(xca_reg_ok_p(a1))) {
                    if al_truthy(&(xca_reg_ok_p(a2))) {
                        (if al_truthy(&(xca_reg_ok_p(a3))) { xca_reg_ok_p(a4) } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else if __xar_case_k == sym("v-eor") {
            al_or(
                if (al == 4) {
                    if al_truthy(&(xca_reg_ok_p(a1))) {
                        (if al_truthy(&(xca_reg_ok_p(a2))) { xca_reg_ok_p(a3) } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                },
                || if (al == 5) {
                    if al_truthy(&(xca_v_arr_p(op, a1))) {
                        if al_truthy(&(xca_reg_ok_p(a2))) {
                            (if al_truthy(&(xca_reg_ok_p(a3))) { xca_reg_ok_p(a4) } else { None })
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
        } else if __xar_case_k == sym("v-add") || __xar_case_k == sym("v-sub") || __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") || __xar_case_k == sym("v-cmeq") || __xar_case_k == sym("v-cmgt") || __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") || __xar_case_k == sym("v-bsl") || __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fmls") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") {
            if (al == 5) {
                if al_truthy(&(xca_v_arr_p(op, a1))) {
                    if al_truthy(&(xca_reg_ok_p(a2))) {
                        (if al_truthy(&(xca_reg_ok_p(a3))) { xca_reg_ok_p(a4) } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else if __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") || __xar_case_k == sym("v-dup-gpr") || __xar_case_k == sym("v-fsqrt") {
            if (al == 4) {
                if al_truthy(&(xca_v_arr_p(op, a1))) {
                    (if al_truthy(&(xca_reg_ok_p(a2))) { xca_reg_ok_p(a3) } else { None })
                } else {
                    None
                }
            } else {
                None
            }
        } else if __xar_case_k == sym("v-ushr") || __xar_case_k == sym("v-usra") {
            if (al == 5) {
                if al_truthy(&(xca_v_arr_p(op, a1))) {
                    if al_truthy(&(xca_reg_ok_p(a2))) {
                        (if al_truthy(&(xca_reg_ok_p(a3))) { xca_imm_ok_p(a4, 1, xca_v_ebits(a1)) } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else if __xar_case_k == sym("v-dup-elt") {
            if (al == 5) {
                if al_truthy(&(xca_v_arr_p(op, a1))) {
                    if al_truthy(&(xca_reg_ok_p(a2))) {
                        (if al_truthy(&(xca_reg_ok_p(a3))) { xca_v_lane_p(xca_v_ebits(a1), a4) } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else if __xar_case_k == sym("v-dup-s") || __xar_case_k == sym("v-dup-d") || __xar_case_k == sym("v-umov-b") || __xar_case_k == sym("v-umov-h") || __xar_case_k == sym("v-umov-s") || __xar_case_k == sym("v-umov-d") || __xar_case_k == sym("v-smov-b") || __xar_case_k == sym("v-smov-h") || __xar_case_k == sym("v-smov-s") {
            let eb = {
                let __xar_case_k_2 = op;
                if __xar_case_k_2 == sym("v-umov-b") || __xar_case_k_2 == sym("v-smov-b") {
                    8
                } else if __xar_case_k_2 == sym("v-umov-h") || __xar_case_k_2 == sym("v-smov-h") {
                    16
                } else if __xar_case_k_2 == sym("v-dup-s") || __xar_case_k_2 == sym("v-umov-s") || __xar_case_k_2 == sym("v-smov-s") {
                    32
                } else {
                    64
                }
            };
            if (al == 4) {
                if al_truthy(&(xca_reg_ok_p(a1))) {
                    (if al_truthy(&(xca_reg_ok_p(a2))) { xca_v_lane_p(eb, a3) } else { None })
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    };
    if al_truthy(&(ok)) {
        None
    } else {
        concat("invalid AArch64 FP/SIMD operand in ", op.to_string(), " (fail closed)")
    }
}

/// Source register keys read by an FP/SIMD instruction (destination included when it accumulates or `v-fcvtn2-h`
/// inserts into it). v-eor has 5-operand (arr vd vn vm) and 4-operand 16B forms; either reads exactly vn and vm.
pub fn xca_simd_srcs(ins: Vec<Val>) -> Vec<Val> {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("v-eor") {
        if (xav_list_len(ins) == 4) {
            vec![xca_v(nth(2, ins)), xca_v(nth(3, ins))]
        } else {
            vec![xca_v(nth(3, ins)), xca_v(nth(4, ins))]
        }
    } else if __xar_case_k == sym("v-add") || __xar_case_k == sym("v-sub") || __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") || __xar_case_k == sym("v-cmeq") || __xar_case_k == sym("v-cmgt") || __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") || __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") {
        vec![xca_v(nth(3, ins)), xca_v(nth(4, ins))]
    } else if __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fmls") || __xar_case_k == sym("v-bsl") {
        vec![xca_v(nth(2, ins)), xca_v(nth(3, ins)), xca_v(nth(4, ins))]
    } else if __xar_case_k == sym("v-ushr") || __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") || __xar_case_k == sym("v-dup-elt") || __xar_case_k == sym("v-fsqrt") {
        vec![xca_v(nth(3, ins))]
    } else if __xar_case_k == sym("v-usra") {
        vec![xca_v(nth(2, ins)), xca_v(nth(3, ins))]
    } else if __xar_case_k == sym("v-dup-gpr") {
        vec![nth(3, ins)]
    } else if __xar_case_k == sym("v-sha1c") || __xar_case_k == sym("v-sha1p") || __xar_case_k == sym("v-sha1m") || __xar_case_k == sym("v-sha1su0") || __xar_case_k == sym("v-sha256h") || __xar_case_k == sym("v-sha256h2") || __xar_case_k == sym("v-sha256su1") || __xar_case_k == sym("v-sdot-s4") {
        vec![xca_v(nth(1, ins)), xca_v(nth(2, ins)), xca_v(nth(3, ins))]
    } else if __xar_case_k == sym("v-sha1su1") || __xar_case_k == sym("v-sha256su0") || __xar_case_k == sym("v-fcvtn2-h") {
        vec![xca_v(nth(1, ins)), xca_v(nth(2, ins))]
    } else if __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") || __xar_case_k == sym("v-smull-h8") || __xar_case_k == sym("v-smull2-h8") || __xar_case_k == sym("v-smull-s4") || __xar_case_k == sym("v-smull2-s4") || __xar_case_k == sym("v-addp-s4") || __xar_case_k == sym("v-zip1-d") {
        vec![xca_v(nth(2, ins)), xca_v(nth(3, ins))]
    } else if __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmsub-d") || __xar_case_k == sym("fmadd-s") || __xar_case_k == sym("fmsub-s") {
        vec![xca_v(nth(2, ins)), xca_v(nth(3, ins)), xca_v(nth(4, ins))]
    } else if __xar_case_k == sym("fcmp-d") || __xar_case_k == sym("fcmp-s") {
        vec![xca_v(nth(1, ins)), xca_v(nth(2, ins))]
    } else if __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("fmov-sx") || __xar_case_k == sym("scvtf-dx") {
        vec![nth(2, ins)]
    } else if __xar_case_k == sym("v-movi0") {
        None
    } else {
        vec![xca_v(nth(2, ins))]
    }
}

/// Destination key of an FP/SIMD instruction (GPR for fmov-xd/fmov-xs/fcvtzs-xd/umov/smov), or -1 for fcmp.
pub fn xca_simd_dst(ins: Vec<Val>) -> i64 {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("v-eor") {
        xca_v(nth((if (xav_list_len(ins) == 4) { 1 } else { 2 }), ins))
    } else if __xar_case_k == sym("fcmp-d") || __xar_case_k == sym("fcmp-s") {
        -1
    } else if __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("fmov-xs") || __xar_case_k == sym("fcvtzs-xd") || __xar_case_k == sym("v-umov-b") || __xar_case_k == sym("v-umov-h") || __xar_case_k == sym("v-umov-s") || __xar_case_k == sym("v-umov-d") || __xar_case_k == sym("v-smov-b") || __xar_case_k == sym("v-smov-h") || __xar_case_k == sym("v-smov-s") {
        nth(1, ins)
    } else if __xar_case_k == sym("v-add") || __xar_case_k == sym("v-sub") || __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") || __xar_case_k == sym("v-cmeq") || __xar_case_k == sym("v-cmgt") || __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") || __xar_case_k == sym("v-bsl") || __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fmls") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") || __xar_case_k == sym("v-ushr") || __xar_case_k == sym("v-usra") || __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") || __xar_case_k == sym("v-dup-gpr") || __xar_case_k == sym("v-dup-elt") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fsqrt") {
        xca_v(nth(2, ins))
    } else {
        xca_v(nth(1, ins))
    }
}

/// FP/SIMD transfer: integer SIMD and register moves are data flow (xzr reads as zero for fmov from a GPR);
/// floating-point arithmetic, compares and conversions on secrets are sinks; fcmp writes the flags.
pub fn xca_step_simd(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = head(ins);
    let serr = xca_simd_op_err(op, ins);
    if (!serr.is_none()) {
        (xct_viol(c, concat(xcb_where(c, idx), ": ", serr)), st, 3, None)
    } else {
        let avs = xav_list_fold(
            (|acc: Vec<Val>, k: i64| -> Vec<Val> {
                cons((if (k < 32) { xca_rz(st, k) } else { xcb_reg(st, k) }), acc)
            }),
            None,
            xca_simd_srcs(ins)
        );
        let r0 = (if avs.is_none() { xct_const(0) } else { xct_data(avs) });
        let r = (if (al_eq(op, sym("v-mov")) ||
            al_eq(op, sym("fmov-dd")) ||
            al_eq(op, sym("fmov-dx")) ||
            al_eq(op, sym("fmov-xd"))) { (if avs.is_none() { r0 } else { head(avs) }) } else { (if (al_eq(op, sym("fmov-xs")) ||
            al_eq(op, sym("v-umov-b")) ||
            al_eq(op, sym("v-umov-h")) ||
            al_eq(op, sym("v-umov-s"))) { xct_zext(r0, 32) } else { r0 }) });
        let c1 = if (al_truthy(&(xca_float_op_p(op))) && al_truthy(&(xct_s(r0)))) {
            xct_viol(
                c,
                concat(xcb_where(c, idx), ": secret operand to floating-point MIR opcode ", op.to_string())
            )
        } else {
            c
        };
        let d = xca_simd_dst(ins);
        if (d < 0) {
            (c1, xcb_set_flags(st, xct_s(r0), None), 0, None)
        } else {
            (c1, xca_wz(st, d, r, xcb_fresh(idx)), 0, None)
        }
    }
}

/// Argument registers of the AArch64 runtime helper ABI (x0..x7).
pub fn xca_arg_avs(st: Val) -> Vec<Val> {
    vec![
        xcb_reg(st, 0),
        xcb_reg(st, 1),
        xcb_reg(st, 2),
        xcb_reg(st, 3),
        xcb_reg(st, 4),
        xcb_reg(st, 5),
        xcb_reg(st, 6),
        xcb_reg(st, 7)
    ]
}

/// State after a runtime helper call: x0..x17, x30 and every vector register become fail-closed top.
pub fn xca_clobber(st: Val, k: i64) -> Val {
    if (k >= 64) {
        st
    } else if ((k <= 17) || (k == 30) || (k >= 32)) {
        xca_clobber(xcb_set(st, k, xct_top()), al_wrap((k + 1)))
    } else {
        xca_clobber(st, al_wrap((k + 1)))
    }
}

/// Audited runtime helper call: (values c st-after-or-nil). Unaudited helpers fail closed (no blind whitelist).
pub fn xca_rt_call(c: XaiCfgMap, st: Val, name: String, idx: i64) -> Val {
    let where_ = xcb_where(c, idx);
    let base_args = xca_arg_avs(st);
    let site = concat(c.get("fn"), "@", idx.to_string());
    let (c1, args) = {
    let nex = xcb_rt_extra_arg_n(name, "a64");
    if (nex > 0) {
        xcb_rt_load_extra(c, st, 0, nex, where_, base_args)
    } else {
        (c, base_args)
    }
};
    let (c2, r, handled) = xct_rt_apply(c1, name, args, site, where_);
    if (!al_truthy(&(handled))) {
        (xct_viol(c2, concat(where_, ": call to unaudited runtime helper ", name, " (fail closed)")), None)
    } else if r.is_none() {
        (c2, None)
    } else {
        let (c3, st3) = xcb_rt_unk_write(c2, xca_clobber(st, 0), name, args, where_);
        let (c4, st4, r4) = xcb_rt_consume(c3, st3, name, args, r, site, where_);
        (c4, xcb_drop_sv(
            xcb_kill_below_sp(
                xcb_drop_tc_words(xcb_set_flags(xcb_set(xcb_set(st4, 0, r4), 30, xct_pub()), true, None)),
                xca_sp(st4)
            )
        ))
    }
}

/// bl: module function (callee entry sp = caller sp, x30 = public return address), audited helper, or fail closed.
pub fn xca_step_call(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let tgt = nth(1, ins);
    let sp = xca_sp(st);
    if sp.is_none() {
        (xct_viol(c, concat(xcb_where(c, idx), ": call with untracked stack pointer")), st, 3, None)
    } else if (sp > 0) {
        (xct_viol(c, concat(xcb_where(c, idx), ": call with stack pointer above entry frame (fail closed)")), st, 3, None)
    } else if (stringp(tgt) && c.get("mfns").contains_key(tgt)) {
        let (c2, st2) = xcb_user_call(c, xcb_set(st, 30, xct_pub()), tgt, sp, None, idx);
        if st2.is_none() {
            (c2, st, 3, None)
        } else {
            (c2, xcb_set(st2, 30, xct_pub()), 0, None)
        }
    } else if (stringp(tgt) && al_truthy(&(xcb_rt_target_p(c, tgt)))) {
        let (c2, st2) = xca_rt_call(c, st, tgt, idx);
        if st2.is_none() {
            (c2, st, 3, None)
        } else {
            (c2, st2, 0, None)
        }
    } else if (stringp(tgt) && al_truthy(&(c.get("rt-mode"))) && ((tgt == "getenv") || (tgt == "getauxval"))) {
        let (c2, st2) = xcb_rt_ext_call(c, st, tgt, idx, true);
        if st2.is_none() {
            (c2, st, 3, None)
        } else {
            (c2, st2, 0, None)
        }
    } else {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": call to unknown target ", tgt.to_string(), " (fail closed)")
        ), st, 3, None)
    }
}

/// Tail transfer to an external label (b / conditional branch to xfn_N or rt_x): the callee's exit is this function's
/// exit. Returning transfers require a public balanced stack pointer (sp == 0) and a public link register x30
/// (matching ret); noreturn abort traps permit an active private frame (sp <= 0) while still rejecting an untracked,
/// secret, or above-entry stack pointer.
pub fn xca_tail(c: XaiCfgMap, st: Val, tgt: String, idx: i64) -> Val {
    let spv = xcb_reg(st, 31);
    let sp = xct_so(spv);
    let mfn_p = c.get("mfns").contains_key(tgt);
    let abort_p = xcb_rt_abort_tgt_p(c, tgt);
    if (sp.is_none() || al_truthy(&(xct_s(spv)))) {
        xct_viol(
            c,
            concat(xcb_where(c, idx), ": tail transfer with untracked or secret stack pointer (fail closed)")
        )
    } else if (sp > 0) {
        xct_viol(
            c,
            concat(xcb_where(c, idx), ": tail transfer with stack pointer above entry frame (fail closed)")
        )
    } else if ((!al_truthy(&(abort_p))) && (!(sp == 0))) {
        xct_viol(
            c,
            concat(xcb_where(c, idx), ": tail transfer with unbalanced stack pointer (fail closed)")
        )
    } else if ((!al_truthy(&(abort_p))) && al_truthy(&(xct_s(xca_rz(st, 30))))) {
        xct_viol(c, concat(xcb_where(c, idx), ": tail transfer on secret link register x30"))
    } else if al_truthy(&(mfn_p)) {
        let (c2, ex) = xcb_user_call(c, st, tgt, sp, true, idx);
        xcb_add_exit(c2, ex)
    } else if al_truthy(&(xcb_rt_target_p(c, tgt))) {
        let (c2, st2) = xca_rt_call(c, st, tgt, idx);
        xcb_add_exit(c2, st2)
    } else {
        xct_viol(
            c,
            concat(xcb_where(c, idx), ": jump to unknown target ", tgt.to_string(), " (fail closed)")
        )
    }
}

/// True when the instructions from i form a declassified result-selection tail: constant/register/stack moves, constant
/// data loads, frame teardown, public TCB zero stores and a ret (following local jumps), with no data-dependent access (depth-bounded).
pub fn xca_pure_tail_p(c: XaiCfgMap, i: i64, n: i64) -> bool {
    let iv = c.get("iv");
    let ins = (if (i < iv.len()) { al_at(iv, i) } else { None });
    let al = (if ins.is_none() { -1 } else { xav_list_len(ins) });
    let op = (if (al >= 1) { head(ins) } else { None });
    if (ins.is_none() || (al < 1) || (n > 32)) {
        None
    } else if al_eq(op, sym("ret")) {
        (al == 1)
    } else if al_truthy(&({
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") || __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("mov-rr") || __xar_case_k == sym("ldp-post") || __xar_case_k == sym("nop") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") {
            true
        } else {
            None
        }
    })) {
        xca_pure_tail_p(c, al_wrap((i + 1)), al_wrap((n + 1)))
    } else if ((al_eq(op, sym("ldur-x")) || al_eq(op, sym("ldr-x"))) &&
        (al == 4) &&
        ((nth(2, ins) == 29) || (nth(2, ins) == 31))) {
        xca_pure_tail_p(c, al_wrap((i + 1)), al_wrap((n + 1)))
    } else if (al_eq(op, sym("ldp-off")) && (al == 5) && ((nth(3, ins) == 29) || (nth(3, ins) == 31))) {
        xca_pure_tail_p(c, al_wrap((i + 1)), al_wrap((n + 1)))
    } else if (al_eq(op, sym("str-x")) && (al == 4) && (nth(1, ins) == 31) && (nth(2, ins) == 28)) {
        xca_pure_tail_p(c, al_wrap((i + 1)), al_wrap((n + 1)))
    } else if (al_eq(op, sym("b")) && (al == 2) && al_truthy(&(xcb_local_tgt_p(c, nth(1, ins))))) {
        xca_pure_tail_p(c, c.get("lmap").get(nth(1, ins)), al_wrap((n + 1)))
    } else {
        None
    }
}

/// Control result of a conditional branch given its decision (local edge or external tail/trap via xca-tail).
pub fn xca_cond_out(c: XaiCfgMap, sts: Val, idx: i64, dec: i64, tgt: Val) -> Val {
    let local = xcb_local_tgt_p(c, tgt);
    let st = head(sts);
    if (dec == 0) {
        (c, st, 0, None)
    } else if (al_truthy(&(local)) && (dec == 1)) {
        (c, tail(sts), 2, c.get("lmap").get(tgt))
    } else if al_truthy(&(local)) {
        (xcb_propagate(c, c.get("lmap").get(tgt), tail(sts)), st, 0, None)
    } else if stringp(tgt) {
        (xca_tail(c, tail(sts), tgt, idx), st, (if (dec == 1) { 3 } else { 0 }), None)
    } else {
        (xct_viol(c, concat(xcb_where(c, idx), ": branch to unknown label ", tgt.to_string())), st, 3, None)
    }
}

/// Decision of cbz/cbnz (zero test) or tbz/tbnz (bit test) on abstract value v: 1 taken, 0 not taken, -1 unknown.
pub fn xca_test_decide(op: Val, v: Val, bit: i64) -> i64 {
    let z = (if (al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz"))) { (if (al_truthy(&(xct_known_p(v))) && (xct_ko(v) == 0)) { 1 } else { (if (!(xct_ko(v) == 0)) { 0 } else { -1 }) }) } else { (if (bit < 16) { (if (((xct_kz(v) >> (bit & 63)) & 1) == 1) { 1 } else { (if (((xct_ko(v) >> (bit & 63)) & 1) == 1) { 0 } else { -1 }) }) } else { (if al_truthy(&(xct_hz(v))) { 1 } else { -1 }) }) });
    if (z < 0) {
        -1
    } else if (al_eq(op, sym("cbz")) || al_eq(op, sym("tbz"))) {
        z
    } else {
        al_wrap((1 - z))
    }
}

/// Conditional branches (b.cond, cbz/cbnz, tbz/tbnz): decided conditions prune an edge; an undecided secret condition
/// is a sink unless the function result is declassified and both successors are pure result-selection tails.
pub fn xca_step_cond(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = head(ins);
    let al = xav_list_len(ins);
    let bc = al_eq(op, sym("bcond"));
    let tb = (al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz")));
    let ok = (if al_truthy(&(bc)) { ((al == 3) && (stringp(nth(1, ins)) && (!((nth(2, ins)).is_none())))) } else { (if al_truthy(&(tb)) { if (al == 4) {
        if al_truthy(&(xca_reg_ok_p(nth(1, ins)))) {
            if al_truthy(&(xca_imm_ok_p(nth(2, ins), 0, 63))) {
                (!((nth(3, ins)).is_none()))
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    } } else { if (al == 3) {
        (if al_truthy(&(xca_reg_ok_p(nth(1, ins)))) { (!((nth(2, ins)).is_none())) } else { None })
    } else {
        None
    } }) });
    if (!al_truthy(&(ok))) {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": invalid AArch64 branch operand in ", op.to_string(), " (fail closed)")
        ), st, 3, None)
    } else {
        let fl = xcb_flags(st);
        let v = (if al_truthy(&(bc)) { None } else { xca_rz(st, nth(1, ins)) });
        let dec = if al_truthy(&(bc)) {
            xca_decide(nth(1, ins), al_at(fl, 1))
        } else {
            xca_test_decide(op, v, (if al_truthy(&(tb)) { nth(2, ins) } else { 0 }))
        };
        let tgt = nth((if al_truthy(&(tb)) { 3 } else { 2 }), ins);
        let secret = (if al_truthy(&(bc)) { al_at(fl, 0) } else { xct_s(v) });
        let local = xcb_local_tgt_p(c, tgt);
        let sel = if al_truthy(&(local)) {
            if al_truthy(&(xct_declass_p(c, c.get("fnname")))) {
                if al_truthy(&(xca_pure_tail_p(c, c.get("lmap").get(tgt), 0))) {
                    xca_pure_tail_p(c, al_wrap((idx + 1)), 0)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let c1 = (if ((dec >= 0) || (!al_truthy(&(secret))) || al_truthy(&(sel))) { c } else { (if al_truthy(&(bc)) { xct_viol(
            c,
            concat(xcb_where(c, idx), ": b.", (nth(1, ins)).to_string(), " on secret NZCV flags (secret branch)")
        ) } else { xct_viol(
            c,
            concat(xcb_where(c, idx), ": ", op.to_string(), " on secret register x", (nth(1, ins)).to_string(), " (secret branch)")
        ) }) });
        let sg = if (!al_truthy(&(secret))) {
            if al_truthy(&(tb)) {
                ((nth(2, ins) == 63) && (!((xcb_vn(st, nth(1, ins))).is_none())))
            } else {
                None
            }
        } else {
            None
        };
        let sp = xca_sp(st);
        let sts = (if al_truthy(&(bc)) { xcb_edge_states(st, sp, xca_cc(nth(1, ins)), fl) } else { (if (al_truthy(&(sg)) && al_eq(op, sym("tbnz"))) { cons(xcb_sgn_refine(st, sp, xcb_vn(st, nth(1, ins))), st) } else { (if al_truthy(&(sg)) { cons(st, xcb_sgn_refine(st, sp, xcb_vn(st, nth(1, ins)))) } else { cons(st, st) }) }) });
        xca_cond_out(c1, sts, idx, dec, tgt)
    }
}

/// Unconditional and indirect transfers: b (local or tail), ret (balanced sp), br through a public register to every
/// target of the function's jump-table manifest, blr and secret targets (fail closed), brk (trap stop).
pub fn xca_step_jmp(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = head(ins);
    let al = xav_list_len(ins);
    if al_eq(op, sym("ret")) {
        if (!(al == 1)) {
            (xct_viol(c, concat(xcb_where(c, idx), ": malformed AArch64 ret instruction (fail closed)")), st, 3, None)
        } else if al_truthy(&(xct_s(xca_rz(st, 30)))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": ret on secret link register x30")), st, 3, None)
        } else if ((!xca_sp(st).is_none()) && (xca_sp(st) == 0)) {
            (xcb_add_exit(c, st), st, 3, None)
        } else {
            (xct_viol(c, concat(xcb_where(c, idx), ": ret with unbalanced or untracked stack (fail closed)")), st, 3, None)
        }
    } else if al_eq(op, sym("b")) {
        let tgt = nth(1, ins);
        if (!((al == 2) && (!tgt.is_none()))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": malformed AArch64 b instruction (fail closed)")), st, 3, None)
        } else if al_truthy(&(xcb_local_tgt_p(c, tgt))) {
            (c, st, 2, c.get("lmap").get(tgt))
        } else if stringp(tgt) {
            (xca_tail(c, st, tgt, idx), st, 3, None)
        } else {
            (xct_viol(
                c,
                concat(xcb_where(c, idx), ": jump to unknown target ", tgt.to_string(), " (fail closed)")
            ), st, 3, None)
        }
    } else if al_eq(op, sym("brk")) {
        if ((al == 2) && al_truthy(&(xca_imm_ok_p(nth(1, ins), 0, 65535)))) {
            (c, st, 3, None)
        } else {
            (xct_viol(c, concat(xcb_where(c, idx), ": malformed AArch64 brk instruction (fail closed)")), st, 3, None)
        }
    } else if (al_eq(op, sym("br")) || al_eq(op, sym("blr"))) {
        if (!((al == 2) && al_truthy(&(xca_reg_ok_p(nth(1, ins)))))) {
            (xct_viol(
                c,
                concat(xcb_where(c, idx), ": invalid AArch64 target register in ", op.to_string(), " (fail closed)")
            ), st, 3, None)
        } else if al_truthy(&(xct_s(xca_rz(st, nth(1, ins))))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": indirect ", op.to_string(), " on secret target register")), st, 3, None)
        } else if al_eq(op, sym("blr")) {
            (xct_viol(c, concat(xcb_where(c, idx), ": indirect blr (unaudited control transfer, fail closed)")), st, 3, None)
        } else {
            let tlbl = xcb_jtt_of(st, nth(1, ins));
            let js = if (tlbl.is_none() ||
                    al_truthy(&(c.get("unkwr"))) ||
                    c.get("store").contains_key(concat("g:", tlbl))) {
                None
            } else {
                xcb_jtbl_idxs_for(c, tlbl)
            };
            if (al_eq(js, sym("bad")) || js.is_none()) {
                (xct_viol(c, concat(xcb_where(c, idx), ": indirect br without audited jump table (fail closed)")), st, 3, None)
            } else {
                (xav_list_fold(
                    (|acc: XaiCfgMap, j: i64| -> XaiCfgMap {
                        xcb_propagate(acc, j, st)
                    }),
                    c,
                    js
                ), st, 3, None)
            }
        }
    } else {
        (xct_viol(c, concat(xcb_where(c, idx), ": malformed branch")), st, 3, None)
    }
}

/// Dispatch one AArch64 MIR instruction: (values c st ctl tgt) as in xcb-step. Unmodeled opcodes fail closed, and so
/// does any write that changes x28: the runtime reaches its thread control block through x28 (compiled code never
/// writes it), so a helper called after a rewrite would read and write thread state the model never sees.
pub fn xca_step(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let (c2, st2, ctl, tgt) = xca_step_op(c, st, ins, idx);
    if (st2.is_none() || al_truthy(&(xct_same_p(xcb_reg(st, 28), xcb_reg(st2, 28))))) {
        (c2, st2, ctl, tgt)
    } else {
        (xct_viol(c2, concat(xcb_where(c, idx), ": write to the TCB register x28 (fail closed)")), st2, ctl, tgt)
    }
}

/// Per-opcode dispatch of xca-step.
pub fn xca_step_op(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = (if (xav_list_len(ins) >= 1) { head(ins) } else { None });
    if (!symbolp(op)) {
        (xct_viol(c, concat(xcb_where(c, idx), ": malformed AArch64 MIR instruction")), st, 3, None)
    } else if al_eq(op, sym("align32")) {
        if ((idx == 0) && (xav_list_len(ins) == 1)) {
            (c, st, 0, None)
        } else {
            (xct_viol(c, concat(xcb_where(c, idx), ": invalid AArch64 align32 placement or arity (fail closed)")), st, 3, None)
        }
    } else if al_truthy(&(xca_nop_p(op))) {
        (c, st, 0, None)
    } else if al_truthy(&(xca_alu_op_p(op))) {
        xca_step_alu(c, st, ins, idx)
    } else if al_truthy(&(xca_addi_op_p(op))) {
        xca_step_addi(c, st, ins, idx)
    } else if al_truthy(&({
        let __xar_case_k = op;
        if __xar_case_k == sym("and-bm") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm0") {
            true
        } else {
            None
        }
    })) {
        xca_step_bm(c, st, ins, idx)
    } else if al_truthy(&({
        let __xar_case_k = op;
        if __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("movk") {
            true
        } else {
            None
        }
    })) {
        xca_step_movw(c, st, ins, idx)
    } else if al_eq(op, sym("mov-rr")) {
        xca_step_mov(c, st, ins, idx)
    } else if (al_eq(op, sym("ubfm")) || al_eq(op, sym("sbfm"))) {
        xca_step_bfm(c, st, ins, idx)
    } else if al_truthy(&({
        let __xar_case_k = op;
        if __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") {
            true
        } else {
            None
        }
    })) {
        xca_step_bits(c, st, ins, idx)
    } else if al_truthy(&(xca_mul_op_p(op))) {
        xca_step_mul(c, st, ins, idx)
    } else if al_truthy(&(xca_cmp_op_p(op))) {
        xca_step_cmp(c, st, ins, idx)
    } else if al_truthy(&({
        let __xar_case_k = op;
        if __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("cset") {
            true
        } else {
            None
        }
    })) {
        xca_step_csel(c, st, ins, idx)
    } else if al_truthy(&(xca_mem_op_p(op))) {
        xca_step_mem(c, st, ins, idx)
    } else if al_truthy(&({
        let __xar_case_k = op;
        if __xar_case_k == sym("stp-pre") || __xar_case_k == sym("ldp-post") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("ldp-off") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("ldp-q-off") {
            true
        } else {
            None
        }
    })) {
        xca_step_pair(c, st, ins, idx)
    } else if al_truthy(&({
        let __xar_case_k = op;
        if __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("adr-str-x") {
            true
        } else {
            None
        }
    })) {
        xca_step_adr(c, st, ins, idx)
    } else if al_eq(op, sym("bl")) {
        xca_step_call(c, st, ins, idx)
    } else if al_truthy(&({
        let __xar_case_k = op;
        if __xar_case_k == sym("bcond") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
            true
        } else {
            None
        }
    })) {
        xca_step_cond(c, st, ins, idx)
    } else if al_truthy(&({
        let __xar_case_k = op;
        if __xar_case_k == sym("b") || __xar_case_k == sym("ret") || __xar_case_k == sym("br") || __xar_case_k == sym("blr") || __xar_case_k == sym("brk") {
            true
        } else {
            None
        }
    })) {
        xca_step_jmp(c, st, ins, idx)
    } else if al_truthy(&(xca_simd_op_p(op))) {
        xca_step_simd(c, st, ins, idx)
    } else {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": unmodeled AArch64 MIR opcode ", op.to_string(), " (fail closed)")
        ), st, 3, None)
    }
}

/// Barriers, hints, entry alignment and labels: no data or control effect on the taint state.
pub fn xca_nop_p(op: Val) -> bool {
    let __xar_case_k = op;
    if __xar_case_k == sym("lbl") || __xar_case_k == sym("nop") || __xar_case_k == sym("align32") || __xar_case_k == sym("dmb-ish") || __xar_case_k == sym("dmb-ishld") || __xar_case_k == sym("dmb-oshld") || __xar_case_k == sym("dmb-osh") || __xar_case_k == sym("dsb-ish") || __xar_case_k == sym("dsb-sy") || __xar_case_k == sym("isb") || __xar_case_k == sym("yield") || __xar_case_k == sym("clrex") {
        true
    } else {
        None
    }
}

/// Register ALU mnemonics handled by xca-step-alu.
pub fn xca_alu_op_p(op: Val) -> bool {
    let __xar_case_k = op;
    if __xar_case_k == sym("add-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("add-ext") || __xar_case_k == sym("sub-ext") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") {
        true
    } else {
        None
    }
}

/// Immediate add/sub mnemonics handled by xca-step-addi.
pub fn xca_addi_op_p(op: Val) -> bool {
    let __xar_case_k = op;
    if __xar_case_k == sym("add-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("subs-i12") {
        true
    } else {
        None
    }
}

/// Multiply/divide/variable-shift/CRC mnemonics handled by xca-step-mul.
pub fn xca_mul_op_p(op: Val) -> bool {
    let __xar_case_k = op;
    if __xar_case_k == sym("mul") || __xar_case_k == sym("madd") || __xar_case_k == sym("msub") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("udiv32") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("crc32cb") || __xar_case_k == sym("crc32ch") || __xar_case_k == sym("crc32cw") || __xar_case_k == sym("crc32cx") {
        true
    } else {
        None
    }
}

/// Compare/test mnemonics handled by xca-step-cmp.
pub fn xca_cmp_op_p(op: Val) -> bool {
    let __xar_case_k = op;
    if __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-sp") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") || __xar_case_k == sym("ccmp-i") {
        true
    } else {
        None
    }
}

/// Single-register load/store mnemonics handled by xca-step-mem (exclusive and LSE atomics are not modeled).
pub fn xca_mem_op_p(op: Val) -> bool {
    let __xar_case_k = op;
    if __xar_case_k == sym("ldur-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("str-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("str-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("str-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("str-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("str-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("str-q") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("str-rq") || __xar_case_k == sym("ldar-x") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("ldar-w") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("ldar-h") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("ldar-b") || __xar_case_k == sym("stlr-b") {
        true
    } else {
        None
    }
}

/// FP/SIMD mnemonics handled by xca-step-simd.
pub fn xca_simd_op_p(op: Val) -> bool {
    al_or(
        xca_float_op_p(op),
        || {
            let __xar_case_k = op;
            if __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("fmov-ss") || __xar_case_k == sym("fmov-sx") || __xar_case_k == sym("fmov-xs") || __xar_case_k == sym("cnt-8b") || __xar_case_k == sym("addv-8b") || __xar_case_k == sym("v-add") || __xar_case_k == sym("v-sub") || __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") || __xar_case_k == sym("v-cmeq") || __xar_case_k == sym("v-cmgt") || __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") || __xar_case_k == sym("v-eor") || __xar_case_k == sym("v-bsl") || __xar_case_k == sym("v-mov") || __xar_case_k == sym("v-sxtl") || __xar_case_k == sym("v-ushr") || __xar_case_k == sym("v-usra") || __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") || __xar_case_k == sym("v-addp-d") || __xar_case_k == sym("v-dup-gpr") || __xar_case_k == sym("v-dup-elt") || __xar_case_k == sym("v-dup-s") || __xar_case_k == sym("v-dup-d") || __xar_case_k == sym("v-movi0") || __xar_case_k == sym("v-umov-b") || __xar_case_k == sym("v-umov-h") || __xar_case_k == sym("v-umov-s") || __xar_case_k == sym("v-umov-d") || __xar_case_k == sym("v-smov-b") || __xar_case_k == sym("v-smov-h") || __xar_case_k == sym("v-smov-s") || __xar_case_k == sym("v-rev32") || __xar_case_k == sym("v-sha1c") || __xar_case_k == sym("v-sha1p") || __xar_case_k == sym("v-sha1m") || __xar_case_k == sym("v-sha1su0") || __xar_case_k == sym("v-sha1h") || __xar_case_k == sym("v-sha1su1") || __xar_case_k == sym("v-sha256h") || __xar_case_k == sym("v-sha256h2") || __xar_case_k == sym("v-sha256su0") || __xar_case_k == sym("v-sha256su1") || __xar_case_k == sym("v-sdot-s4") || __xar_case_k == sym("v-smull-h8") || __xar_case_k == sym("v-smull2-h8") || __xar_case_k == sym("v-smull-s4") || __xar_case_k == sym("v-smull2-s4") || __xar_case_k == sym("v-addp-s4") || __xar_case_k == sym("v-saddlp-s4") || __xar_case_k == sym("v-zip1-d") {
                true
            } else {
                None
            }
        }
    )
}

/// Entry register file: integer arguments in x0..x7 and FP arguments in v0..v7 (keys 32..39) according to AIR-L
/// parameter types (positional GPRs when ps is nil); x28 is TC, x27 is pinned heap, sp at offset 0, caller-owned
/// NZCV flags start secret/undefined, "tcself" ([x28, #0] holds the TCB address) and an empty "sbfree" set.
pub fn xca_entry_state(avs: Vec<Val>, ps: Val) -> Val {
    let regs = xca_entry_pub_loop(0, HashMap::new());
    let regs2 = xcb_bind_typed_args(
        regs,
        vec![0, 1, 2, 3, 4, 5, 6, 7],
        vec![32, 33, 34, 35, 36, 37, 38, 39],
        ps,
        avs
    );
    vec![
        map_put(map_put(map_put(map_put(map_put(regs2, 27, xct_hp_entry_av()), 28, xca_tc_av()), 31, xct_mk(None, 0, 0, None, None, None, 0)), "tcself", xca_tc_av()), "sbfree", xcb_sbfree0()),
        vec![true, None, None],
        HashMap::new(),
        HashMap::new()
    ]
}

/// Public values for register keys k..63.
pub fn xca_entry_pub_loop(k: i64, m: XctAmap) -> XctAmap {
    if (k >= 64) {
        m
    } else {
        xca_entry_pub_loop(al_wrap((k + 1)), map_put(m, k, xct_pub()))
    }
}

