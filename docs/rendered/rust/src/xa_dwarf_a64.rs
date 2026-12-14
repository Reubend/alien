// [Alien pure view (rust) | 33 fns, 0 structs | 1 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// The 32-bit word at offset `i` of `s`.
pub fn xa_dwa_word(s: Val, i: Val) -> Val {
    (al_at(s, i) | (al_wrap((al_at(s, al_wrap((i + 1))) << 8)) | (al_wrap((al_at(s, al_wrap((i + 2))) << 16)) | al_wrap((al_at(s, al_wrap((i + 3))) << 24)))))
}

/// Sign-extend the low `n` bits of `v`.
pub fn xa_dwa_sext(v: Val, n: Val) -> Val {
    let m = al_wrap((1 << (al_wrap((n - 1)) & 63)));
    if ((v & m) == 0) {
        v
    } else {
        al_wrap((v - al_wrap((m << 1))))
    }
}

/// Branch record of kind `k` whose `n`-bit word offset field starts at bit `lo` of `w`.
pub fn xa_dwa_branch(w: Val, k: Val, lo: Val, n: Val) -> Val {
    xa_dwc_pk(
        4,
        k,
        al_wrap((al_wrap((4 * xa_dwa_sext(((w >> (lo & 63)) & al_wrap((al_wrap((1 << (n & 63))) - 1))), n))) - 4))
    )
}

/// Amount of an `add`/`sub` (immediate) word: imm12, shifted left 12 when bit 22 is set.
pub fn xa_dwa_addsub_imm(w: Val) -> Val {
    let imm = ((w >> 10) & 4095);
    if ((w & 4194304) == 0) {
        imm
    } else {
        al_wrap((imm << 12))
    }
}

/// Classify a branch, exception or system word, or nil when it is none of them.
pub fn xa_dwa_cls_branch(w: Val) -> Val {
    if ((w & 4227858432) == 335544320) {
        xa_dwa_branch(w, 9, 0, 26)
    } else if ((w & 4227858432) == 2483027968) {
        xa_dwa_branch(w, 18, 0, 26)
    } else if ((w & 4278190096) == 1409286144) {
        xa_dwa_branch(w, 10, 5, 19)
    } else if ((w & 2113929216) == 872415232) {
        xa_dwa_branch(w, 10, 5, 19)
    } else if ((w & 2113929216) == 905969664) {
        xa_dwa_branch(w, 10, 5, 14)
    } else if ((w & 4294966303) == 3592355840) {
        xa_dwc_pk(4, 11, 0)
    } else if ((w & 4294966303) == 3594452992) {
        xa_dwc_pk(4, 18, xa_dwc_no_target())
    } else if ((w & 4294966303) == 3596550144) {
        xa_dwc_pk(4, 8, 0)
    } else if ((w & 4292870175) == 3558866944) {
        xa_dwc_pk(4, 12, 0)
    } else if ((w >> 16) == 0) {
        xa_dwc_pk(4, 12, 0)
    } else {
        None
    }
}

/// Classify an `add`/`sub` (immediate) or logical (immediate) word that may name sp: the tracked frame forms, any
/// other write to sp (kind 13) or to x29 (kind 14), or nil.
pub fn xa_dwa_cls_imm(w: Val) -> Val {
    let rd = (w & 31);
    if (w == 2432697341) {
        xa_dwc_pk(4, 5, 0)
    } else if (w == 2432697279) {
        xa_dwc_pk(4, 6, 0)
    } else if ((w & 4286579711) == 3506439167) {
        xa_dwc_pk(4, 3, xa_dwa_addsub_imm(w))
    } else if ((w & 4286579711) == 2432697343) {
        xa_dwc_pk(4, 4, xa_dwa_addsub_imm(w))
    } else if (((w & 520093696) == 285212672) && ((w & 536870912) == 0) && (rd == 31)) {
        xa_dwc_pk(4, 13, 0)
    } else if (((w & 528482304) == 301989888) && (!((w & 1610612736) == 1610612736)) && (rd == 31)) {
        xa_dwc_pk(4, 13, 0)
    } else if (((w & 469762048) == 268435456) && (rd == 29)) {
        xa_dwc_pk(4, 14, 0)
    } else {
        None
    }
}

/// True when load/store word `w` (paired when `pair`) writes back to its base register `Rn` (GPR, FP, or `ldraa!`).
pub fn xa_dwa_ldst_wb_p(w: Val, pair: Val) -> Val {
    if al_truthy(&(pair)) {
        ((!((w & 25165824) == 16777216)) && (!((w & 25165824) == 0)))
    } else {
        (
            (((w & 989855744) == 939524096) && (((w & 2097152) == 0) && ((w & 1024) == 1024))) ||
            ((w & 991955968) == 941624320)
        )
    }
}

/// True when AArch64 load/store word `w` (`pair` for paired forms) writes GPR `x29` (excludes FP/SIMD `V=1`
/// accesses, covers unsigned/signed single-reg loads, PC-relative literals, `ldraa`/`ldrab`, and exclusive/atomic ops).
pub fn xa_dwa_ldst_writes_x29_p(w: Val, pair: Val) -> Val {
    let rt = (w & 31);
    let rt2 = ((w >> 10) & 31);
    let rs = ((w >> 16) & 31);
    let v = (!((w & 67108864) == 0));
    let load = (!((w & 4194304) == 0));
    if al_truthy(&(v)) {
        None
    } else if al_truthy(&(pair)) {
        (if al_truthy(&(load)) { ((rt == 29) || (rt2 == 29)) } else { None })
    } else if ((w & 1056964608) == 134217728) {
        if ((w & 10485760) == 10485760) {
            (rs == 29)
        } else if ((w & 2157969408) == 2097152) {
            ((rs & 30) == 28)
        } else if al_truthy(&(load)) {
            ((rt == 29) || ((!((w & 2097152) == 0)) && (rt2 == 29)))
        } else {
            (rs == 29)
        }
    } else if (!(rt == 29)) {
        None
    } else if ((w & 1006632960) == 939524096) {
        ((!((w & 12582912) == 0)) || (((w & 991955968) == 941621248) || ((w & 991953920) == 941622272)))
    } else if ((w & 1056964608) == 419430400) {
        (!((w & 12582912) == 0))
    } else if ((w & 1006632960) == 402653184) {
        (!((w >> 30) == 3))
    } else {
        None
    }
}

/// True when FP/SIMD data-processing word `w` writes a general register: FP-to-integer and FP-to-fixed-point
/// conversions, `fmov` to a general register, `fjcvtzs`, and Advanced SIMD `smov`/`umov` (all other forms write V regs).
pub fn xa_dwa_fp_writes_gpr_p(w: Val) -> Val {
    let opc = ((w >> 16) & 7);
    if ((w & 1595997184) == 505413632) {
        ((opc < 2) || ((opc == 4) || ((opc == 5) || (opc == 6))))
    } else if ((w & 1595932672) == 503316480) {
        (opc < 2)
    } else {
        (((w & 3219192832) == 234892288) || ((w & 3219192832) == 234896384))
    }
}

/// Classify a load/store word: the frame-record pair forms, simultaneous x29 + sp writes (kind 15), any load or
/// write-back into x29 (kind 14), any write-back to sp (kind 13), or nil (plain).
pub fn xa_dwa_cls_ldst(w: Val) -> Val {
    let rt = (w & 31);
    let rn = ((w >> 5) & 31);
    let rt2 = ((w >> 10) & 31);
    let rs = ((w >> 16) & 31);
    if ((!(rn == 31)) && (!(rn == 29)) && (!(rt == 29)) && (!(rt2 == 29)) && (!((rs & 30) == 28))) {
        None
    } else {
        let pair = ((w & 973078528) == 671088640);
        let wb = (if ((rn == 29) || (rn == 31)) { xa_dwa_ldst_wb_p(w, pair) } else { None });
        let w_fp = al_or(
            (if (rn == 29) { wb } else { None }),
            || if ((rt == 29) || (rt2 == 29) || ((rs & 30) == 28)) {
                xa_dwa_ldst_writes_x29_p(w, pair)
            } else {
                None
            }
        );
        let w_sp = (if (rn == 31) { wb } else { None });
        if ((w & 4290805759) == 2843769853) {
            xa_dwc_pk(4, 19, al_wrap((-8 * xa_dwa_sext(((w >> 15) & 127), 7))))
        } else if ((w & 4290805759) == 2831186941) {
            xa_dwc_pk(4, 20, al_wrap((8 * xa_dwa_sext(((w >> 15) & 127), 7))))
        } else if (al_truthy(&(w_fp)) && al_truthy(&(w_sp))) {
            xa_dwc_pk(4, 15, 0)
        } else if al_truthy(&(w_fp)) {
            xa_dwc_pk(4, 14, 0)
        } else if al_truthy(&(w_sp)) {
            xa_dwc_pk(4, 13, 0)
        } else {
            None
        }
    }
}

/// Decode the AArch64 instruction at offset `i` of `s` into a packed record (0 when it runs past `end`).
pub fn xa_dwa_decode(s: Val, i: Val, end: Val) -> Val {
    if (al_wrap((i + 4)) > end) {
        0
    } else {
        let w = xa_dwa_word(s, i);
        let op0 = ((w >> 25) & 15);
        if ((op0 & 14) == 10) {
            let b = xa_dwa_cls_branch(w);
            if b.is_none() {
                xa_dwc_pk(4, 0, 0)
            } else {
                b
            }
        } else if ((op0 & 14) == 8) {
            let b = xa_dwa_cls_imm(w);
            if b.is_none() {
                xa_dwc_pk(4, 0, 0)
            } else {
                b
            }
        } else if ((op0 & 5) == 4) {
            let b = xa_dwa_cls_ldst(w);
            if b.is_none() {
                xa_dwc_pk(4, 0, 0)
            } else {
                b
            }
        } else if (((op0 & 7) == 5) && ((w & 31) == 29)) {
            xa_dwc_pk(4, 14, 0)
        } else if (((op0 & 7) == 7) && ((w & 31) == 29) && al_truthy(&(xa_dwa_fp_writes_gpr_p(w)))) {
            xa_dwc_pk(4, 14, 0)
        } else {
            if ((w >> 16) == 0) {
                xa_dwc_pk(4, 12, 0)
            } else {
                xa_dwc_pk(4, 0, 0)
            }
        }
    }
}

/// Rewrite `ldp x29, x30, [sp], #16` (kind 20) to kind 22 when it immediately closes a straight-line
/// `stp x29, x30, [sp, #-16]!; bl <ext>; ldp x29, x30, [sp], #16` call bracket (such as `qs-chk`) with no internal
/// branch landing on the `bl` or `ldp`.
pub fn xa_dwa_mark_call_brackets(evs: Val, fnlen: Val, tgts: Val, acc: Val) -> Val {
    if evs.is_none() {
        reverse(acc)
    } else {
        let e0 = head(evs);
        let r1 = tail(evs);
        let e1 = (if pairp(r1) { head(r1) } else { None });
        let r2 = (if pairp(r1) { tail(r1) } else { None });
        let e2 = (if pairp(r2) { head(r2) } else { None });
        let p0 = head(e0);
        let pk0 = tail(e0);
        if (pairp(e1) &&
            pairp(e2) &&
            (xa_dwc_pk_kind(pk0) == 19) &&
            (xa_dwc_pk_arg(pk0) == 16) &&
            (head(e1) == al_wrap((p0 + 4))) &&
            (xa_dwc_pk_kind(tail(e1)) == 18) &&
            (xa_dwc_ev_target(e1, fnlen, true) < 0) &&
            (!(al_truthy(&(xa_dwc_cs_target_in_p(tgts, al_wrap((p0 + 4))))))) &&
            (head(e2) == al_wrap((p0 + 8))) &&
            (xa_dwc_pk_kind(tail(e2)) == 20) &&
            (xa_dwc_pk_arg(tail(e2)) == 16) &&
            (!(al_truthy(&(xa_dwc_cs_target_in_p(tgts, al_wrap((p0 + 8)))))))) {
            xa_dwa_mark_call_brackets(tail(r2), fnlen, tgts, cons(cons(head(e2), xa_dwc_pk(4, 22, 16)), cons(e1, cons(e0, acc))))
        } else {
            xa_dwa_mark_call_brackets(r1, fnlen, tgts, cons(e0, acc))
        }
    }
}

/// True for an AArch64 callee-saved GPR tracked in `.debug_frame` (x19..x28).
pub fn xa_dwa_cs_reg_p(r: Val) -> Val {
    ((r >= 19) && (r <= 28))
}

/// True when every instruction in `[off, off + end)` leaves x19..x28 untouched and makes no calls (safe for
/// shrink-wrapped fast paths before `stp x29, x30, [sp, #-N]!`).
pub fn xa_dwa_pre_clean_p(s: Val, off: Val, i: Val, end: Val) -> Val {
    if (i >= end) {
        true
    } else {
        let eff = xa_dwl_effect_a64(xa_dwa_word(s, al_wrap((off + i))));
        let k = head(eff);
        if ((k == 3) || (k == 4)) {
            None
        } else if ((k == 1) && (!((head(tail(eff)) & 536346624) == 0))) {
            None
        } else if ((k == 2) && al_truthy(&(xa_dwa_cs_reg_p(head(tail(eff)))))) {
            None
        } else {
            xa_dwa_pre_clean_p(s, off, al_wrap((i + 4)), end)
        }
    }
}

/// First prologue `stp x29, x30, [sp, #-N]!` event in `evs` with positive 8-byte-aligned frame push `N`
/// (skipping closed `stp; bl; ldp` call brackets marked with kind 22), or nil.
pub fn xa_dwa_find_stp(evs: Val) -> Val {
    if evs.is_none() {
        None
    } else if al_truthy(&({
        let pk = tail(head(evs));
        ((xa_dwc_pk_kind(pk) == 19) && ((xa_dwc_pk_arg(pk) > 0) && ((xa_dwc_pk_arg(pk) & 7) == 0)))
    })) {
        let r1 = tail(evs);
        let r2 = (if pairp(r1) { tail(r1) } else { None });
        if (pairp(r2) &&
            (xa_dwc_pk_kind(tail(head(r2))) == 22) &&
            (head(head(r2)) == al_wrap((head(head(evs)) + 8)))) {
            xa_dwa_find_stp(tail(r2))
        } else {
            head(evs)
        }
    } else {
        xa_dwa_find_stp(tail(evs))
    }
}

/// True when CFA slot `slot` already holds a recorded callee-saved register in `acc`.
pub fn xa_dwa_cs_slot_used_p(acc: Val, slot: Val) -> Val {
    if acc.is_none() {
        None
    } else if (tail(head(acc)) == slot) {
        true
    } else {
        xa_dwa_cs_slot_used_p(tail(acc), slot)
    }
}

/// Record `(r . slot)` into `#(seen acc last-p)` when `r` is an unseen, unmodified x19..x28 register at a positive
/// 8-aligned slot; returns `'clobber` if the store overwrites an already-recorded save slot.
pub fn xa_dwa_cs_rec(r: Val, slot: Val, p: Val, dirty: Val, st: Val) -> Val {
    if al_eq(st, sym("clobber")) {
        sym("clobber")
    } else {
        let seen = al_at(st, 0);
        let acc = al_at(st, 1);
        if al_truthy(&(xa_dwa_cs_slot_used_p(acc, slot))) {
            sym("clobber")
        } else if (al_truthy(&(xa_dwa_cs_reg_p(r))) &&
            (slot > 0) &&
            ((slot & 7) == 0) &&
            ((seen & al_wrap((1 << (r & 63)))) == 0) &&
            ((dirty & al_wrap((1 << (r & 63)))) == 0)) {
            vec![(seen | al_wrap((1 << (r & 63)))), cons(cons(r, slot), acc), p]
        } else {
            st
        }
    }
}

/// Try to record callee-saved GPR stores from one non-writeback `[x29]` or `[sp]` GPR store `w` at offset `p`
/// (including mixed pairs such as `stp x1, x25, [x29, #-48]`), returning updated state, `'clobber`, or nil.
pub fn xa_dwa_cs_store(w: Val, p: Val, fp_d: Val, sp_d: Val, dirty: Val, st: Val) -> Val {
    let rt = (w & 31);
    let rt2 = ((w >> 10) & 31);
    if ((fp_d > 0) && ((w & 4290773984) == 2835350432)) {
        let doff = al_wrap((8 * xa_dwa_sext(((w >> 15) & 127), 7)));
        xa_dwa_cs_rec(rt2, al_wrap((fp_d - al_wrap((doff + 8)))), p, dirty, xa_dwa_cs_rec(rt, al_wrap((fp_d - doff)), p, dirty, st))
    } else if ((fp_d > 0) && ((w & 4292874208) == 4160750496)) {
        xa_dwa_cs_rec(rt, al_wrap((fp_d - xa_dwa_sext(((w >> 12) & 511), 9))), p, dirty, st)
    } else if ((fp_d > 0) && ((w & 4290773984) == 4177527712)) {
        xa_dwa_cs_rec(rt, al_wrap((fp_d - al_wrap((8 * ((w >> 10) & 4095))))), p, dirty, st)
    } else if ((sp_d > 0) && ((w & 4290773984) == 2835350496)) {
        let doff = al_wrap((8 * xa_dwa_sext(((w >> 15) & 127), 7)));
        xa_dwa_cs_rec(rt2, al_wrap((sp_d - al_wrap((doff + 8)))), p, dirty, xa_dwa_cs_rec(rt, al_wrap((sp_d - doff)), p, dirty, st))
    } else if ((sp_d > 0) && ((w & 4290773984) == 4177527776)) {
        xa_dwa_cs_rec(rt, al_wrap((sp_d - al_wrap((8 * ((w >> 10) & 4095))))), p, dirty, st)
    } else if ((sp_d > 0) && ((w & 4292874208) == 4160750560)) {
        xa_dwa_cs_rec(rt, al_wrap((sp_d - xa_dwa_sext(((w >> 12) & 511), 9))), p, dirty, st)
    } else {
        None
    }
}

/// Walk up to `left` straight-line prologue instructions from offset `p` collecting callee-saved x19..x28 slot saves,
/// tracking `dirty` (x19..x28 bits overwritten so far) and stopping at any branch, call, unknown op, or frame change.
pub fn xa_dwa_cs_walk(s: Val, off: Val, fnlen: Val, p: Val, fp_d: Val, sp_d: Val, tgts: Val, left: Val, dirty: Val, st: Val) -> Val {
    if ((p >= fnlen) || (left <= 0) || al_truthy(&(xa_dwc_cs_target_in_p(tgts, p)))) {
        if (al_at(st, 1)).is_none() {
            None
        } else {
            cons(reverse(al_at(st, 1)), al_at(st, 2))
        }
    } else {
        let w = xa_dwa_word(s, al_wrap((off + p)));
        let st1 = xa_dwa_cs_store(w, p, fp_d, sp_d, dirty, st);
        if al_eq(st1, sym("clobber")) {
            None
        } else if (!st1.is_none()) {
            xa_dwa_cs_walk(s, off, fnlen, al_wrap((p + 4)), fp_d, sp_d, tgts, al_wrap((left - 1)), dirty, st1)
        } else if ((w & 4286579711) == 3506439167) {
            xa_dwa_cs_walk(s, off, fnlen, al_wrap((p + 4)), fp_d, (if (sp_d < 0) { -1 } else { al_wrap((sp_d + xa_dwa_addsub_imm(w))) }), tgts, al_wrap((left - 1)), dirty, st)
        } else if ((w & 4286579711) == 2432697343) {
            let imm = xa_dwa_addsub_imm(w);
            xa_dwa_cs_walk(s, off, fnlen, al_wrap((p + 4)), fp_d, (if (sp_d < imm) { -1 } else { al_wrap((sp_d - imm)) }), tgts, al_wrap((left - 1)), dirty, st)
        } else if ((w & 4292871167) == 3407873023) {
            xa_dwa_cs_walk(s, off, fnlen, al_wrap((p + 4)), fp_d, -1, tgts, al_wrap((left - 1)), dirty, st)
        } else {
            let pk = xa_dwa_decode(s, al_wrap((off + p)), al_wrap((off + fnlen)));
            let eff = (if (xa_dwc_pk_kind(pk) == 0) { xa_dwl_effect_a64(w) } else { vec![4] });
            let ek = head(eff);
            if ((ek == 0) || (ek == 3) || (ek == 4)) {
                if (al_at(st, 1)).is_none() {
                    None
                } else {
                    cons(reverse(al_at(st, 1)), al_at(st, 2))
                }
            } else {
                let wmask = (if (ek == 1) { head(tail(eff)) } else { xa_dwl_a64_bit(head(tail(eff))) });
                if (!((wmask & 536870912) == 0)) {
                    if (al_at(st, 1)).is_none() {
                        None
                    } else {
                        cons(reverse(al_at(st, 1)), al_at(st, 2))
                    }
                } else {
                    xa_dwa_cs_walk(s, off, fnlen, al_wrap((p + 4)), fp_d, sp_d, tgts, al_wrap((left - 1)), (dirty | (wmask & 536346624)), st)
                }
            }
        }
    }
}

/// Scan an AArch64 function `[off, off+fnlen)` for prologue callee-saved x19..x28 saves: `(saves . completing-offset)`
/// or nil when none exist or the prologue is unsafe.
pub fn xa_dwa_cs_scan(s: Val, off: Val, fnlen: Val, evs: Val, tgts: Val) -> Val {
    let stp = xa_dwa_find_stp(evs);
    if stp.is_none() {
        None
    } else {
        let p0 = head(stp);
        let n = xa_dwc_pk_arg(tail(stp));
        if (!(al_truthy(&(xa_dwa_pre_clean_p(s, off, 0, p0))))) {
            None
        } else {
            let p1 = al_wrap((p0 + 4));
            let has_fp = (
                (p1 < fnlen) &&
                (
                    (!(al_truthy(&(xa_dwc_cs_target_in_p(tgts, p1))))) &&
                    (xa_dwa_word(s, al_wrap((off + p1))) == 2432697341)
                )
            );
            xa_dwa_cs_walk(s, off, fnlen, (if al_truthy(&(has_fp)) { al_wrap((p0 + 8)) } else { p1 }), (if al_truthy(&(has_fp)) { n } else { -1 }), n, tgts, 48, 0, vec![0, None, -1])
        }
    }
}

/// Insert the synthetic kind-21 event at offset `p` (completing the AArch64 callee-saved set) in ascending offset order.
pub fn xa_dwa_cs_mark(evs: Val, p: Val, acc: Val) -> Val {
    if evs.is_none() {
        reverse(cons(cons(p, xa_dwc_pk(4, 21, 0)), acc))
    } else if (head(head(evs)) == p) {
        xa_obj_wasm_bs(cons(cons(p, xa_dwc_pk(4, 21, 0)), acc), tail(evs))
    } else if (head(head(evs)) > p) {
        xa_obj_wasm_bs(cons(cons(p, xa_dwc_pk(4, 21, 0)), acc), evs)
    } else {
        xa_dwa_cs_mark(tail(evs), p, cons(head(evs), acc))
    }
}

/// Scan AArch64 `[off + p, off + fnlen)` for the C-ABI trampoline prologue `sub sp, sp, #frame_sz` (`frame_sz >= 416`)
/// followed by sequential `stp`/`str` saves of x29, x30, x19..x28 and d8..d15. Returns `#(p frame-sz saves)` or nil.
pub fn xa_dwa_ffi_find_pro(s: Val, off: Val, fnlen: Val, p: Val) -> Val {
    if (al_wrap((p + 44)) > fnlen) {
        None
    } else {
        let w = xa_dwa_word(s, al_wrap((off + p)));
        if ((w & 4286579711) == 3506439167) {
            let fsz = xa_dwa_addsub_imm(w);
            if ((fsz >= 416) && ((fsz & 15) == 0)) {
                let sv = xa_dwa_ffi_scan_saves(s, off, fnlen, al_wrap((p + 4)), fsz, 0, 0, None);
                if (!sv.is_none()) {
                    vec![p, fsz, sv]
                } else {
                    xa_dwa_ffi_find_pro(s, off, fnlen, al_wrap((p + 4)))
                }
            } else {
                xa_dwa_ffi_find_pro(s, off, fnlen, al_wrap((p + 4)))
            }
        } else {
            xa_dwa_ffi_find_pro(s, off, fnlen, al_wrap((p + 4)))
        }
    }
}

/// True when `r` is a C callee-saved AArch64 GPR (`x19..x28`, `x29`, `x30`).
pub fn xa_dwa_ffi_gpr_p(r: Val) -> Val {
    ((r >= 19) && (r <= 30))
}

/// True when `r` is a C callee-saved AArch64 FPR (`d8..d15`).
pub fn xa_dwa_ffi_fpr_p(r: Val) -> Val {
    ((r >= 8) && (r <= 15))
}

/// Collect sequential 64-bit `stp`/`str` saves of C callee-saved regs (`x19..x30`, `d8..d15`) into `[sp, #off]`.
/// Returns ascending `(after-off . (dwreg . cfa-slot))` list once all 12 GPRs and 8 FPRs are seen, else nil.
pub fn xa_dwa_ffi_scan_saves(s: Val, off: Val, fnlen: Val, p: Val, fsz: Val, gmask: Val, fmask: Val, acc: Val) -> Val {
    if ((gmask == 4095) && (fmask == 255)) {
        reverse(acc)
    } else if (al_wrap((p + 4)) >= fnlen) {
        None
    } else {
        let w = xa_dwa_word(s, al_wrap((off + p)));
        let hi = (w & 4290773984);
        let rt = (w & 31);
        let rt2 = ((w >> 10) & 31);
        let p1 = al_wrap((p + 4));
        if ((hi == 2835350496) &&
            al_truthy(&(xa_dwa_ffi_gpr_p(rt))) &&
            al_truthy(&(xa_dwa_ffi_gpr_p(rt2)))) {
            let so = al_wrap((8 * xa_dwa_sext(((w >> 15) & 127), 7)));
            let s1 = al_wrap((fsz - so));
            let s2 = al_wrap((fsz - al_wrap((so + 8))));
            if ((so >= 0) && (s2 > 0) && ((s1 & 7) == 0)) {
                xa_dwa_ffi_scan_saves(s, off, fnlen, p1, fsz, (gmask | (al_wrap((1 << (al_wrap((rt - 19)) & 63))) | al_wrap((1 << (al_wrap((rt2 - 19)) & 63))))), fmask, cons(cons(p1, cons(rt2, s2)), cons(cons(p1, cons(rt, s1)), acc)))
            } else {
                None
            }
        } else if ((hi == 1828717536) &&
            al_truthy(&(xa_dwa_ffi_fpr_p(rt))) &&
            al_truthy(&(xa_dwa_ffi_fpr_p(rt2)))) {
            let so = al_wrap((8 * xa_dwa_sext(((w >> 15) & 127), 7)));
            let s1 = al_wrap((fsz - so));
            let s2 = al_wrap((fsz - al_wrap((so + 8))));
            if ((so >= 0) && (s2 > 0) && ((s1 & 7) == 0)) {
                xa_dwa_ffi_scan_saves(s, off, fnlen, p1, fsz, gmask, (fmask | (al_wrap((1 << (al_wrap((rt - 8)) & 63))) | al_wrap((1 << (al_wrap((rt2 - 8)) & 63))))), cons(cons(p1, cons(al_wrap((64 + rt2)), s2)), cons(cons(p1, cons(al_wrap((64 + rt)), s1)), acc)))
            } else {
                None
            }
        } else if ((hi == 4177527776) && al_truthy(&(xa_dwa_ffi_gpr_p(rt)))) {
            let slot = al_wrap((fsz - al_wrap((8 * ((w >> 10) & 4095)))));
            if ((slot > 0) && ((slot & 7) == 0)) {
                xa_dwa_ffi_scan_saves(s, off, fnlen, p1, fsz, (gmask | al_wrap((1 << (al_wrap((rt - 19)) & 63)))), fmask, cons(cons(p1, cons(rt, slot)), acc))
            } else {
                None
            }
        } else if ((hi == 4244636640) && al_truthy(&(xa_dwa_ffi_fpr_p(rt)))) {
            let slot = al_wrap((fsz - al_wrap((8 * ((w >> 10) & 4095)))));
            if ((slot > 0) && ((slot & 7) == 0)) {
                xa_dwa_ffi_scan_saves(s, off, fnlen, p1, fsz, gmask, (fmask | al_wrap((1 << (al_wrap((rt - 8)) & 63)))), cons(cons(p1, cons(al_wrap((64 + rt)), slot)), acc))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Scan backward from `p` (just before `add sp, sp, #fsz; ret`) for sequential `ldp`/`ldr` restores from `[sp, #off]`.
/// Returns ascending `(after-off . dwreg)` list or nil.
pub fn xa_dwa_ffi_scan_loads(s: Val, off: Val, p: Val, acc: Val) -> Val {
    if (p < 0) {
        acc
    } else {
        let w = xa_dwa_word(s, al_wrap((off + p)));
        let hi = (w & 4290773984);
        let rt = (w & 31);
        let rt2 = ((w >> 10) & 31);
        let p1 = al_wrap((p + 4));
        if ((hi == 2839544800) &&
            al_truthy(&(xa_dwa_ffi_gpr_p(rt))) &&
            al_truthy(&(xa_dwa_ffi_gpr_p(rt2)))) {
            xa_dwa_ffi_scan_loads(s, off, al_wrap((p - 4)), cons(cons(p1, rt), cons(cons(p1, rt2), acc)))
        } else if ((hi == 1832911840) &&
            al_truthy(&(xa_dwa_ffi_fpr_p(rt))) &&
            al_truthy(&(xa_dwa_ffi_fpr_p(rt2)))) {
            xa_dwa_ffi_scan_loads(s, off, al_wrap((p - 4)), cons(cons(p1, al_wrap((64 + rt))), cons(cons(p1, al_wrap((64 + rt2))), acc)))
        } else if ((hi == 4181722080) && al_truthy(&(xa_dwa_ffi_gpr_p(rt)))) {
            xa_dwa_ffi_scan_loads(s, off, al_wrap((p - 4)), cons(cons(p1, rt), acc))
        } else if ((hi == 4248830944) && al_truthy(&(xa_dwa_ffi_fpr_p(rt)))) {
            xa_dwa_ffi_scan_loads(s, off, al_wrap((p - 4)), cons(cons(p1, al_wrap((64 + rt))), acc))
        } else {
            acc
        }
    }
}

/// Emit `DW_CFA_offset` (reg < 64) or `DW_CFA_offset_extended` (reg >= 64) onto reversed `ops`.
pub fn xa_dwa_ffi_emit_off(r: Val, slot: Val, ops: Val) -> Val {
    let f = al_wrap(al_div(slot, 8));
    if (r < 64) {
        xa_dwc_uleb(f, cons((128 | r), ops))
    } else {
        xa_dwc_uleb(f, xa_dwc_uleb(r, cons(5, ops)))
    }
}

/// Emit `DW_CFA_restore` (reg < 64) or `DW_CFA_restore_extended` (reg >= 64) onto reversed `ops`.
pub fn xa_dwa_ffi_emit_res(r: Val, ops: Val) -> Val {
    if (r < 64) {
        cons((192 | r), ops)
    } else {
        xa_dwc_uleb(r, cons(6, ops))
    }
}

/// Emit save rows `(off . (dwreg . slot))` onto `(loc . ops)`.
pub fn xa_dwa_ffi_emit_saves(saves: Val, loc: Val, ops: Val) -> Val {
    if saves.is_none() {
        cons(loc, ops)
    } else {
        let sv = head(saves);
        let p = head(sv);
        let ops1 = xa_dwa_ffi_emit_off(head(tail(sv)), tail(tail(sv)), xa_dwc_emit_advance((al_wrap((p - loc)) >> 2), ops));
        xa_dwa_ffi_emit_saves(tail(saves), p, ops1)
    }
}

/// Emit restore rows `(off . dwreg)` onto `(loc . ops)`.
pub fn xa_dwa_ffi_emit_loads(loads: Val, loc: Val, ops: Val) -> Val {
    if loads.is_none() {
        cons(loc, ops)
    } else {
        let ld = head(loads);
        let p = head(ld);
        let ops1 = xa_dwa_ffi_emit_res(tail(ld), xa_dwc_emit_advance((al_wrap((p - loc)) >> 2), ops));
        xa_dwa_ffi_emit_loads(tail(loads), p, ops1)
    }
}

/// Reversed CFI instructions for an AArch64 `export-c` / `ffi-callback` wrapper `[off, off+fnlen)`, or nil if not one.
pub fn xa_dwa_ffi_fn_ops(s: Val, off: Val, fnlen: Val) -> Val {
    if ((fnlen < 96) || (!((fnlen & 3) == 0))) {
        None
    } else {
        let pro = xa_dwa_ffi_find_pro(s, off, fnlen, 0);
        if pro.is_none() {
            None
        } else {
            let p0 = al_at(pro, 0);
            let fsz = al_at(pro, 1);
            let saves = al_at(pro, 2);
            let add_p = al_wrap((fnlen - 8));
            let w_add = xa_dwa_word(s, al_wrap((off + add_p)));
            let w_ret = xa_dwa_word(s, al_wrap((off + al_wrap((fnlen - 4)))));
            let epi_ok = (
                (w_ret == 3596551104) &&
                (((w_add & 4286579711) == 2432697343) && (xa_dwa_addsub_imm(w_add) == fsz))
            );
            let loads = if al_truthy(&(epi_ok)) {
                xa_dwa_ffi_scan_loads(s, off, al_wrap((add_p - 4)), None)
            } else {
                None
            };
            if loads.is_none() {
                None
            } else {
                let p1 = al_wrap((p0 + 4));
                let o0 = xa_dwc_uleb(fsz, cons(14, xa_dwc_emit_advance((p1 >> 2), None)));
                let r1 = xa_dwa_ffi_emit_saves(saves, p1, o0);
                let p_end = al_wrap((add_p + 4));
                if (head(head(loads)) < head(r1)) {
                    None
                } else {
                    let r2 = xa_dwa_ffi_emit_loads(loads, head(r1), tail(r1));
                    if (p_end < head(r2)) {
                        None
                    } else {
                        xa_dwc_uleb(0, cons(14, xa_dwc_emit_advance((al_wrap((p_end - head(r2))) >> 2), tail(r2))))
                    }
                }
            }
        }
    }
}

/// Final link of every AArch64 static ELF: an ordinary build gets `xa-be-a64-link-runtime-packed` unchanged; a module
/// flagged `:dbg` gets `#(xa-dwarf-capture parts funs ftypes dbg-ctx)` instead, matching the x86-64 finisher's shape.
pub fn xa_dwarf_a64_link(cmod: Val, code_chunks: Val, rt_data: Val, udata: Val, jit_note_p: Val) -> Val {
    if xa_cmod_xcmdbg(cmod).is_none() {
        xa_be_a64_link_runtime_packed(code_chunks, rt_data, udata, jit_note_p)
    } else {
        vec![
            sym("xa-dwarf-capture"),
            xa_be_a64_link_runtime_parts(code_chunks, rt_data, udata, jit_note_p),
            xa_cmod_xcmfuns(cmod),
            {
                let tt = xa_cmod_typtbl(cmod);
                if pairp(tt) {
                    head(tt)
                } else {
                    None
                }
            },
            xa_cmod_xcmdbg(cmod)
        ]
    }
}

/// `-g` twin of `xa-compile-air-a64-to-elf-full-prof`: compiles exactly as it does with the module flagged `:dbg`, then
/// appends DWARF 4 debug info, statement lines, formal parameters, AArch64 CFI (including callee-saved x19..x28) and a
/// symbol table to the unchanged image (`dbg` as for `xa-compile-air-m4b-elf-dbg`). Returns the finished ELF bytes.
// !caps: (!jit !io !fs-ro !try)
pub fn xa_compile_air_a64_elf_dbg(forms: Val, caps_str: Val, shk: Val, prof: Val, pure: Val, o2: Val, contracts: Val, trace_fn: Val, dbg: Val) -> Val {
    let cmod0 = xa_be_a64_cmod_with_dotprod(
        xa_be_a64_cmod_with_lse(
            xa_air_prep_cmod_opts(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, true),
            xa_be_a64_cli_lse_p()
        ),
        xa_be_a64_cli_dotprod_p()
    );
    let cap = xa_be_a64_build_elf_from_cmod(xa_cmod_upd(cmod0, _dbg, xa_dws_ctx(nth(1, dbg))), prof);
    if (vecp(cap) && al_eq(al_at(cap, 0), sym("xa-dwarf-capture"))) {
        xa_dwarf_elf_from_capture(cap, dbg, true)
    } else {
        panic!("{}", "-g: internal error: the AArch64 pipeline dropped the debug-info request");
    }
}

