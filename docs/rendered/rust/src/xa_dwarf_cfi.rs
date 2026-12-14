// [Alien pure view (rust) | 143 fns, 0 structs | 0 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// One-byte opcode map. Immediate kinds: 0 none, 1 imm8, 2 imm16/32 (`66` selects 16), 3 imm16, 4 imm16/32/64
/// (`B8`-`BF`), 5 moffs (8 bytes, 4 with `67`), 6 imm16+imm8 (`enter`), 7 group (`F6`/`F7` /0 and /1 only).
pub fn xa_dwc_op1_tbl() -> Val {
    "1111240011112400111124001111240011112400111124001111240011112400000000000000000000000000000000000001000045230000222222222222222235331111111111110000000000000000::::000024000000222222228888888833600035<060020011112200111111112222222244020000000000??00000011"
}

/// Two-byte (`0F xx`) opcode map with the same encoding; `0F 38` and `0F 3A` are escapes handled by the decoder.
pub fn xa_dwc_op2_tbl() -> Val {
    "1111100000101103111111111111111111111111111111110000000011111111111111111111111111111111111111111111111111111111333311101111111144444444444444441111111111111111000131110001311111111111113111111131333100000000111111111111111111111111111111111111111111111111"
}

/// Pack a decoded instruction; 0 is reserved for an undecodable byte sequence.
pub fn xa_dwc_pk(len_2: Val, kind: Val, arg: Val) -> Val {
    al_wrap((al_wrap((len_2 + al_wrap((kind << 5)))) + al_wrap((al_wrap((arg + 1099511627776)) << 10))))
}

/// Byte length of a packed instruction record.
pub fn xa_dwc_pk_len(pk: Val) -> Val {
    (pk & 31)
}

/// Kind code of a packed instruction record.
pub fn xa_dwc_pk_kind(pk: Val) -> Val {
    ((pk >> 5) & 31)
}

/// Signed argument of a packed instruction record.
pub fn xa_dwc_pk_arg(pk: Val) -> Val {
    al_wrap(((pk >> 10) - 1099511627776))
}

/// Call argument of an indirect call: a displacement no function can have, so it never names an internal target.
pub fn xa_dwc_no_target() -> Val {
    549755813888
}

/// Read the little-endian signed immediate of `n` bytes (1, 2 or 4) at `i`.
pub fn xa_dwc_simm(s: Val, i: Val, n: Val) -> Val {
    if (n == 1) {
        let b = al_at(s, i);
        if (b >= 128) {
            al_wrap((b - 256))
        } else {
            b
        }
    } else if (n == 2) {
        let v = (al_at(s, i) | al_wrap((al_at(s, al_wrap((i + 1))) << 8)));
        if (v >= 32768) {
            al_wrap((v - 65536))
        } else {
            v
        }
    } else if (n == 4) {
        let v = ((al_at(s, i) | al_wrap((al_at(s, al_wrap((i + 1))) << 8))) | (al_wrap((al_at(s, al_wrap((i + 2))) << 16)) | al_wrap((al_at(s, al_wrap((i + 3))) << 24))));
        if (v >= 2147483648) {
            al_wrap((v - 4294967296))
        } else {
            v
        }
    } else {
        0
    }
}

/// Byte count of a ModRM byte at `j` plus its SIB byte and displacement, or -1 when they run past `end`.
pub fn xa_dwc_modrm_size(s: Val, j: Val, end: Val) -> Val {
    if (j >= end) {
        -1
    } else {
        let m = al_at(s, j);
        let md = (m >> 6);
        let rm = (m & 7);
        if (md == 3) {
            1
        } else {
            let sib_p = (rm == 4);
            let base = if (al_truthy(&(sib_p)) && (al_wrap((j + 1)) < end)) {
                (al_at(s, al_wrap((j + 1))) & 7)
            } else {
                -1
            };
            let disp = (if (md == 1) { 1 } else { (if (md == 2) { 4 } else { (if (rm == 5) { 4 } else { (if (al_truthy(&(sib_p)) && (base == 5)) { 4 } else { 0 }) }) }) });
            let n = al_wrap((1 + al_wrap(((if al_truthy(&(sib_p)) { 1 } else { 0 }) + disp))));
            if (al_wrap((j + n)) > end) {
                -1
            } else {
                n
            }
        }
    }
}

/// Immediate byte count for immediate kind `ik` under prefix flags `fl` (1 = `66`, 2 = `67`), REX byte `rex` and
/// ModRM reg field `reg` (only the `F6`/`F7` group depends on it).
pub fn xa_dwc_imm_size(ik: Val, op: Val, fl: Val, rex: Val, reg: Val) -> Val {
    if (ik == 0) {
        0
    } else if (ik == 1) {
        1
    } else if (ik == 2) {
        if ((fl & 1) == 0) {
            4
        } else {
            2
        }
    } else if (ik == 3) {
        2
    } else if (ik == 4) {
        if (!((rex & 8) == 0)) {
            8
        } else if (!((fl & 1) == 0)) {
            2
        } else {
            4
        }
    } else if (ik == 5) {
        if ((fl & 2) == 0) {
            8
        } else {
            4
        }
    } else if (ik == 6) {
        3
    } else if (reg >= 2) {
        0
    } else if (op == 246) {
        1
    } else if ((fl & 1) == 0) {
        4
    } else {
        2
    }
}

/// ModRM reg field extended by REX.R.
pub fn xa_dwc_mreg(m: Val, rex: Val) -> Val {
    (((m >> 3) & 7) | (if ((rex & 4) == 0) { 0 } else { 8 }))
}

/// ModRM rm field extended by REX.B.
pub fn xa_dwc_mrm(m: Val, rex: Val) -> Val {
    ((m & 7) | (if ((rex & 1) == 0) { 0 } else { 8 }))
}

/// Clobber mask (1 = rsp, 2 = rbp) of a write to register `r`; an 8-bit write without any REX prefix names
/// AH/CH rather than SPL/BPL and clobbers neither.
pub fn xa_dwc_dest_mask(r: Val, is8: Val, rex: Val) -> Val {
    if (al_truthy(&(is8)) && (rex == 0)) {
        0
    } else if (r == 4) {
        1
    } else if (r == 5) {
        2
    } else {
        0
    }
}

/// Clobber mask of a write to the ModRM rm operand: only a register operand (mod 3) is a register write.
pub fn xa_dwc_rm_dest_mask(m: Val, rex: Val, is8: Val) -> Val {
    if ((m >> 6) == 3) {
        xa_dwc_dest_mask(xa_dwc_mrm(m, rex), is8, rex)
    } else {
        0
    }
}

/// Packed record for an instruction whose only frame effect is the clobber `mask`.
pub fn xa_dwc_clobber(len_2: Val, mask: Val) -> Val {
    if (mask == 0) {
        xa_dwc_pk(len_2, 0, 0)
    } else {
        xa_dwc_pk(len_2, al_wrap((12 + mask)), 0)
    }
}

/// Classify the `81`/`83` group (and `80`/`82` on byte registers): 64-bit `sub`/`add rsp, imm` are tracked (the
/// immediate at `k` has `isz` bytes), a compare writes nothing and every other register write to rsp or rbp is a
/// clobber.
pub fn xa_dwc_cls_grp1(s: Val, k: Val, isz: Val, len_2: Val, op: Val, m: Val, rex: Val) -> Val {
    let reg = ((m >> 3) & 7);
    let is8 = ((op == 128) || (op == 130));
    let rsp64 = (((m >> 6) == 3) && ((xa_dwc_mrm(m, rex) == 4) && (!((rex & 8) == 0))));
    if (reg == 7) {
        xa_dwc_pk(len_2, 0, 0)
    } else if (al_truthy(&(rsp64)) && (!al_truthy(&(is8))) && (reg == 5)) {
        xa_dwc_pk(len_2, 3, xa_dwc_simm(s, k, isz))
    } else if (al_truthy(&(rsp64)) && (!al_truthy(&(is8))) && (reg == 0)) {
        xa_dwc_pk(len_2, 4, xa_dwc_simm(s, k, isz))
    } else {
        xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, is8))
    }
}

/// Classify `89`/`8B` register moves: `mov rbp, rsp` and `mov rsp, rbp` (64-bit) are tracked; any other write to
/// rsp or rbp is a clobber. `dst` and `src` are the REX-extended destination and source registers.
pub fn xa_dwc_cls_mov(len_2: Val, m: Val, rex: Val, dst: Val, src: Val) -> Val {
    if (((m >> 6) == 3) && (!((rex & 8) == 0)) && (dst == 5) && (src == 4)) {
        xa_dwc_pk(len_2, 5, 0)
    } else if (((m >> 6) == 3) && (!((rex & 8) == 0)) && (dst == 4) && (src == 5)) {
        xa_dwc_pk(len_2, 6, 0)
    } else {
        xa_dwc_clobber(len_2, xa_dwc_dest_mask(dst, None, rex))
    }
}

/// Classify an `89` store to memory: a 64-bit `mov [rbp-d], reg` of a callee-saved register to an 8-byte slot (a raw
/// frame's save, kind 23 with arg `reg + 32 * d`) is tracked; any other store writes no register.
pub fn xa_dwc_cls_store(s: Val, j: Val, len_2: Val, m: Val, rex: Val) -> Val {
    let src = xa_dwc_mreg(m, rex);
    let d = al_wrap((0 - xa_dwc_mem_disp(s, j)));
    if ((!((rex & 8) == 0)) &&
        al_truthy(&(xa_dwc_mem_rbp_p(s, j, rex))) &&
        al_truthy(&(xa_dwc_cs_reg_p(src))) &&
        (d > 0) &&
        ((d & 7) == 0)) {
        xa_dwc_pk(len_2, 23, al_wrap((src + al_wrap((32 * d)))))
    } else {
        xa_dwc_pk(len_2, 0, 0)
    }
}

/// Displacement of the memory operand whose ModRM byte is at `j` (0 when it has none).
pub fn xa_dwc_mem_disp(s: Val, j: Val) -> Val {
    let m = al_at(s, j);
    let md = (m >> 6);
    let at = (if ((m & 7) == 4) { al_wrap((j + 2)) } else { al_wrap((j + 1)) });
    if (md == 1) {
        xa_dwc_simm(s, at, 1)
    } else if (md == 2) {
        xa_dwc_simm(s, at, 4)
    } else {
        0
    }
}

/// True when the ModRM memory operand at `j` is exactly `[rsp + disp]` (SIB base rsp, no index, no REX.B/X).
pub fn xa_dwc_mem_rsp_p(s: Val, j: Val, rex: Val) -> Val {
    let m = al_at(s, j);
    if (!((m >> 6) == 3)) {
        if ((m & 7) == 4) {
            if ((rex & 3) == 0) {
                {
                    let sib = al_at(s, al_wrap((j + 1)));
                    (((sib & 7) == 4) && (((sib >> 3) & 7) == 4))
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

/// True when the ModRM memory operand at `j` is exactly `[rbp + disp8/32]` (no SIB, no REX.B).
pub fn xa_dwc_mem_rbp_p(s: Val, j: Val, rex: Val) -> Val {
    let m = al_at(s, j);
    let md = (m >> 6);
    (((md == 1) || (md == 2)) && (((m & 7) == 5) && ((rex & 1) == 0)))
}

/// Classify `lea`: `lea rsp, [rbp+d]`, `lea rsp, [rsp+d]` and `lea rbp, [rsp+d]` (64-bit) are tracked; any other
/// `lea` into rsp or rbp is a clobber.
pub fn xa_dwc_cls_lea(s: Val, j: Val, len_2: Val, m: Val, rex: Val) -> Val {
    let dst = xa_dwc_mreg(m, rex);
    let w = (!((rex & 8) == 0));
    if (al_truthy(&(w)) && (dst == 4) && al_truthy(&(xa_dwc_mem_rbp_p(s, j, rex)))) {
        xa_dwc_pk(len_2, 16, xa_dwc_mem_disp(s, j))
    } else if (al_truthy(&(w)) && (dst == 4) && al_truthy(&(xa_dwc_mem_rsp_p(s, j, rex)))) {
        let d = xa_dwc_mem_disp(s, j);
        if (d < 0) {
            xa_dwc_pk(len_2, 3, al_wrap((0 - d)))
        } else {
            xa_dwc_pk(len_2, 4, d)
        }
    } else if (al_truthy(&(w)) && (dst == 5) && al_truthy(&(xa_dwc_mem_rsp_p(s, j, rex)))) {
        xa_dwc_pk(len_2, 17, xa_dwc_mem_disp(s, j))
    } else {
        xa_dwc_clobber(len_2, xa_dwc_dest_mask(dst, None, rex))
    }
}

/// Classify the one-byte ALU block `00`-`3F` (low three bits: 0/1 store to r/m, 2/3 load into reg, 4/5 AL/eAX
/// immediate); `cmp` (row 7) writes nothing.
pub fn xa_dwc_cls_alu(len_2: Val, op: Val, m: Val, rex: Val) -> Val {
    let lo = (op & 7);
    if ((op >> 3) == 7) {
        xa_dwc_pk(len_2, 0, 0)
    } else if (lo == 0) {
        xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, true))
    } else if (lo == 1) {
        xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, None))
    } else if (lo == 2) {
        xa_dwc_clobber(len_2, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), true, rex))
    } else if (lo == 3) {
        xa_dwc_clobber(len_2, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), None, rex))
    } else {
        xa_dwc_pk(len_2, 0, 0)
    }
}

/// Classify the `FF` group: inc/dec, near/far call, near/far indirect jump and push.
pub fn xa_dwc_cls_ff(len_2: Val, m: Val, rex: Val) -> Val {
    let reg = ((m >> 3) & 7);
    if (reg <= 1) {
        xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, None))
    } else if (reg <= 3) {
        xa_dwc_pk(len_2, 18, xa_dwc_no_target())
    } else if (reg <= 5) {
        xa_dwc_pk(len_2, 11, 0)
    } else if (reg == 6) {
        xa_dwc_pk(len_2, 1, 16)
    } else {
        xa_dwc_pk(len_2, 0, 0)
    }
}

/// Classify one-byte opcodes `40`-`9F` that need special handling (push/pop, jcc, group 1, moves, lea, xchg).
pub fn xa_dwc_cls_1b_mid(s: Val, j: Val, k: Val, isz: Val, len_2: Val, op: Val, m: Val, rex: Val) -> Val {
    if ((op >= 80) && (op <= 87)) {
        xa_dwc_pk(len_2, 1, ((op & 7) | (if ((rex & 1) == 0) { 0 } else { 8 })))
    } else if ((op >= 88) && (op <= 95)) {
        xa_dwc_pk(len_2, 2, ((op & 7) | (if ((rex & 1) == 0) { 0 } else { 8 })))
    } else if ((op == 99) || (op == 105) || (op == 107)) {
        xa_dwc_clobber(len_2, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), None, rex))
    } else if ((op == 104) || (op == 106)) {
        xa_dwc_pk(len_2, 1, 16)
    } else if ((op >= 112) && (op <= 127)) {
        xa_dwc_pk(len_2, 10, xa_dwc_simm(s, k, isz))
    } else if ((op >= 128) && (op <= 131)) {
        xa_dwc_cls_grp1(s, k, isz, len_2, op, m, rex)
    } else if ((op == 134) || (op == 135)) {
        xa_dwc_clobber(len_2, (xa_dwc_dest_mask(xa_dwc_mreg(m, rex), (op == 134), rex) | xa_dwc_rm_dest_mask(m, rex, (op == 134))))
    } else if (op == 136) {
        xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, true))
    } else if (op == 137) {
        if ((m >> 6) == 3) {
            xa_dwc_cls_mov(len_2, m, rex, xa_dwc_mrm(m, rex), xa_dwc_mreg(m, rex))
        } else {
            xa_dwc_cls_store(s, j, len_2, m, rex)
        }
    } else if (op == 138) {
        xa_dwc_clobber(len_2, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), true, rex))
    } else if (op == 139) {
        xa_dwc_cls_mov(len_2, m, rex, xa_dwc_mreg(m, rex), (if ((m >> 6) == 3) { xa_dwc_mrm(m, rex) } else { -1 }))
    } else if (op == 140) {
        xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, None))
    } else if (op == 141) {
        xa_dwc_cls_lea(s, j, len_2, m, rex)
    } else if (op == 143) {
        if ((m >> 6) == 3) {
            xa_dwc_pk(len_2, 2, xa_dwc_mrm(m, rex))
        } else {
            xa_dwc_pk(len_2, 2, 16)
        }
    } else if ((op >= 145) && (op <= 151)) {
        xa_dwc_clobber(len_2, xa_dwc_dest_mask(((op & 7) | (if ((rex & 1) == 0) { 0 } else { 8 })), None, rex))
    } else if (op == 144) {
        xa_dwc_clobber(len_2, (if ((rex & 1) == 0) { 0 } else { xa_dwc_dest_mask(8, None, rex) }))
    } else if (op == 156) {
        xa_dwc_pk(len_2, 1, 16)
    } else if (op == 157) {
        xa_dwc_pk(len_2, 2, 16)
    } else {
        xa_dwc_pk(len_2, 0, 0)
    }
}

/// Classify one-byte opcodes `A0`-`FF`: moves of immediates, shifts, returns, `leave`, traps, relative
/// calls/jumps and the `F6`/`F7`/`FE`/`FF` groups.
pub fn xa_dwc_cls_1b_hi(s: Val, k: Val, isz: Val, len_2: Val, op: Val, m: Val, rex: Val) -> Val {
    if ((op >= 176) && (op <= 183)) {
        xa_dwc_clobber(len_2, xa_dwc_dest_mask(((op & 7) | (if ((rex & 1) == 0) { 0 } else { 8 })), true, rex))
    } else if ((op >= 184) && (op <= 191)) {
        xa_dwc_clobber(len_2, xa_dwc_dest_mask(((op & 7) | (if ((rex & 1) == 0) { 0 } else { 8 })), None, rex))
    } else if ((op == 192) || (op == 208) || (op == 210) || (op == 198)) {
        xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, true))
    } else if ((op == 193) || (op == 209) || (op == 211) || (op == 199)) {
        xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, None))
    } else if ((op == 194) || (op == 195) || (op == 202) || (op == 203)) {
        xa_dwc_pk(len_2, 8, 0)
    } else if (op == 200) {
        xa_dwc_pk(len_2, 15, 0)
    } else if (op == 201) {
        xa_dwc_pk(len_2, 7, 0)
    } else if ((op == 204) || (op == 244)) {
        xa_dwc_pk(len_2, 12, 0)
    } else if ((op >= 224) && (op <= 227)) {
        xa_dwc_pk(len_2, 10, xa_dwc_simm(s, k, isz))
    } else if (op == 232) {
        xa_dwc_pk(len_2, 18, xa_dwc_simm(s, k, isz))
    } else if ((op == 233) || (op == 235)) {
        xa_dwc_pk(len_2, 9, xa_dwc_simm(s, k, isz))
    } else if ((op == 246) || (op == 247)) {
        let reg = ((m >> 3) & 7);
        if ((reg == 2) || (reg == 3)) {
            xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, (op == 246)))
        } else {
            xa_dwc_pk(len_2, 0, 0)
        }
    } else if (op == 254) {
        if (((m >> 3) & 7) <= 1) {
            xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, true))
        } else {
            xa_dwc_pk(len_2, 0, 0)
        }
    } else if (op == 255) {
        xa_dwc_cls_ff(len_2, m, rex)
    } else {
        xa_dwc_pk(len_2, 0, 0)
    }
}

/// Classify a decoded one-byte-map instruction: `j` is the ModRM offset (or -1), `k` the offset of its `isz`-byte
/// immediate.
pub fn xa_dwc_cls_1b(s: Val, j: Val, k: Val, isz: Val, len_2: Val, op: Val, rex: Val) -> Val {
    let m = (if (j < 0) { 0 } else { al_at(s, j) });
    if (op < 64) {
        if (j < 0) {
            xa_dwc_pk(len_2, 0, 0)
        } else {
            xa_dwc_cls_alu(len_2, op, m, rex)
        }
    } else if (op < 160) {
        xa_dwc_cls_1b_mid(s, j, k, isz, len_2, op, m, rex)
    } else {
        xa_dwc_cls_1b_hi(s, k, isz, len_2, op, m, rex)
    }
}

/// Classify a two-byte (`0F xx`) instruction whose immediate (if any) has `isz` bytes at `k`; vector operations never
/// write a general-purpose register except the listed move-mask, extract and convert-to-integer forms.
pub fn xa_dwc_cls_0f(s: Val, k: Val, isz: Val, len_2: Val, op: Val, m: Val, rex: Val, fl: Val) -> Val {
    if (op == 11) {
        xa_dwc_pk(len_2, 12, 0)
    } else if ((op >= 128) && (op <= 143)) {
        xa_dwc_pk(len_2, 10, xa_dwc_simm(s, k, isz))
    } else if ((op == 160) || (op == 168)) {
        xa_dwc_pk(len_2, 1, 16)
    } else if ((op == 161) || (op == 169)) {
        xa_dwc_pk(len_2, 2, 16)
    } else if ((op >= 200) && (op <= 207)) {
        xa_dwc_clobber(len_2, xa_dwc_dest_mask(((op & 7) | (if ((rex & 1) == 0) { 0 } else { 8 })), None, rex))
    } else if ((op >= 144) && (op <= 159)) {
        xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, true))
    } else if (((op >= 64) && (op <= 79)) ||
        (op == 175) ||
        (op == 182) ||
        (op == 183) ||
        (op == 190) ||
        (op == 191) ||
        (op == 184) ||
        (op == 188) ||
        (op == 189) ||
        (op == 80) ||
        (op == 197) ||
        (op == 215) ||
        (op == 44) ||
        (op == 45)) {
        xa_dwc_clobber(len_2, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), None, rex))
    } else if ((op == 171) ||
        (op == 179) ||
        (op == 187) ||
        (op == 164) ||
        (op == 165) ||
        (op == 172) ||
        (op == 173) ||
        (op == 176) ||
        (op == 177)) {
        xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, (op == 176)))
    } else if (op == 186) {
        if (((m >> 3) & 7) >= 5) {
            xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, None))
        } else {
            xa_dwc_pk(len_2, 0, 0)
        }
    } else if ((op == 192) || (op == 193)) {
        xa_dwc_clobber(len_2, (xa_dwc_dest_mask(xa_dwc_mreg(m, rex), (op == 192), rex) | xa_dwc_rm_dest_mask(m, rex, (op == 192))))
    } else if (op == 126) {
        if ((fl & 4) == 0) {
            xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, None))
        } else {
            xa_dwc_pk(len_2, 0, 0)
        }
    } else {
        xa_dwc_pk(len_2, 0, 0)
    }
}

/// Classify a VEX/EVEX-encoded instruction of opcode map `mp` (1 = 0F, 2 = 0F38, 3 = 0F3A): the move-mask,
/// extract and BMI forms write general-purpose registers (`vv` is the decoded VEX.vvvv register).
pub fn xa_dwc_cls_vex(len_2: Val, mp: Val, op: Val, m: Val, rex: Val, pp: Val, vv: Val) -> Val {
    if ((mp == 1) && (op == 126) && (!(pp == 2))) {
        xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, None))
    } else if ((mp == 1) && ((op == 80) || (op == 197) || (op == 215) || (op == 147))) {
        xa_dwc_clobber(len_2, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), None, rex))
    } else if ((mp == 2) && (op == 243)) {
        xa_dwc_clobber(len_2, xa_dwc_dest_mask(vv, None, rex))
    } else if ((mp == 2) && (op == 246)) {
        xa_dwc_clobber(len_2, (xa_dwc_dest_mask(xa_dwc_mreg(m, rex), None, rex) | xa_dwc_dest_mask(vv, None, rex)))
    } else if ((mp == 2) && ((op == 242) || (op == 245) || (op == 247))) {
        xa_dwc_clobber(len_2, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), None, rex))
    } else if ((mp == 3) && (op >= 20) && (op <= 23)) {
        xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, None))
    } else if ((mp == 3) && (op == 240)) {
        xa_dwc_clobber(len_2, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), None, rex))
    } else {
        xa_dwc_pk(len_2, 0, 0)
    }
}

/// Decode a one-byte-map instruction whose opcode is at `i` (instruction start `st`).
pub fn xa_dwc_dec_1b(s: Val, st: Val, i: Val, end: Val, fl: Val, rex: Val) -> Val {
    let op = al_at(s, i);
    let code = al_wrap((al_at(xa_dwc_op1_tbl(), op) - 48));
    let j = al_wrap((i + 1));
    if ((code & 1) == 0) {
        let isz = xa_dwc_imm_size((code >> 1), op, fl, rex, 0);
        let e = al_wrap((j + isz));
        if (e > end) {
            0
        } else {
            xa_dwc_cls_1b(s, -1, j, isz, al_wrap((e - st)), op, rex)
        }
    } else {
        let msz = xa_dwc_modrm_size(s, j, end);
        if (msz < 0) {
            0
        } else {
            let k = al_wrap((j + msz));
            let isz = xa_dwc_imm_size((code >> 1), op, fl, rex, ((al_at(s, j) >> 3) & 7));
            let e = al_wrap((k + isz));
            if (e > end) {
                0
            } else {
                xa_dwc_cls_1b(s, j, k, isz, al_wrap((e - st)), op, rex)
            }
        }
    }
}

/// Decode a `0F 38` (no immediate) or `0F 3A` (imm8) instruction whose third opcode byte is at `i`.
pub fn xa_dwc_dec_0f3(s: Val, st: Val, i: Val, end: Val, rex: Val, imm: Val) -> Val {
    let msz = xa_dwc_modrm_size(s, al_wrap((i + 1)), end);
    if ((i >= end) || (msz < 0)) {
        0
    } else {
        let op = al_at(s, i);
        let j = al_wrap((i + 1));
        let m = al_at(s, j);
        let e = al_wrap((al_wrap((j + msz)) + imm));
        if (e > end) {
            0
        } else if ((imm == 0) && ((op == 240) || (op == 241))) {
            xa_dwc_clobber(al_wrap((e - st)), xa_dwc_dest_mask(xa_dwc_mreg(m, rex), None, rex))
        } else if ((imm == 1) && (op >= 20) && (op <= 23)) {
            xa_dwc_clobber(al_wrap((e - st)), xa_dwc_rm_dest_mask(m, rex, None))
        } else {
            xa_dwc_pk(al_wrap((e - st)), 0, 0)
        }
    }
}

/// Decode a two-byte (`0F xx`) instruction whose second opcode byte is at `i`.
pub fn xa_dwc_dec_0f(s: Val, st: Val, i: Val, end: Val, fl: Val, rex: Val) -> Val {
    if (i >= end) {
        0
    } else {
        let op = al_at(s, i);
        if (op == 56) {
            xa_dwc_dec_0f3(s, st, al_wrap((i + 1)), end, rex, 0)
        } else if (op == 58) {
            xa_dwc_dec_0f3(s, st, al_wrap((i + 1)), end, rex, 1)
        } else {
            let code = al_wrap((al_at(xa_dwc_op2_tbl(), op) - 48));
            let j = al_wrap((i + 1));
            if ((code & 1) == 0) {
                let isz = xa_dwc_imm_size((code >> 1), op, fl, rex, 0);
                let e = al_wrap((j + isz));
                if (e > end) {
                    0
                } else {
                    xa_dwc_cls_0f(s, j, isz, al_wrap((e - st)), op, 0, rex, fl)
                }
            } else {
                let msz = xa_dwc_modrm_size(s, j, end);
                if (msz < 0) {
                    0
                } else {
                    let k = al_wrap((j + msz));
                    let isz = (if ((code >> 1) == 1) { 1 } else { 0 });
                    let e = al_wrap((k + isz));
                    if (e > end) {
                        0
                    } else {
                        xa_dwc_cls_0f(s, k, isz, al_wrap((e - st)), op, al_at(s, j), rex, fl)
                    }
                }
            }
        }
    }
}

/// True for a VEX/EVEX map-1 opcode that carries an imm8 (`pshuf*`/shift groups, `cmpps`, `pinsrw`, `pextrw`,
/// `shufps`).
pub fn xa_dwc_vex_imm_p(mp: Val, op: Val) -> Val {
    (
        (mp == 3) ||
        (
            (mp == 1) &&
            (((op >= 112) && (op <= 115)) || ((op == 194) || ((op == 196) || ((op == 197) || (op == 198)))))
        )
    )
}

/// Decode the opcode, ModRM and immediate of a VEX/EVEX instruction once its prefix bytes end at `i`.
pub fn xa_dwc_dec_vex_body(s: Val, st: Val, i: Val, end: Val, rex: Val, mp: Val, pp: Val, vv: Val) -> Val {
    if (i >= end) {
        0
    } else {
        let op = al_at(s, i);
        let j = al_wrap((i + 1));
        if ((mp == 1) && (op == 119)) {
            xa_dwc_pk(al_wrap((j - st)), 0, 0)
        } else {
            let msz = xa_dwc_modrm_size(s, j, end);
            if (msz < 0) {
                0
            } else {
                let e = al_wrap((al_wrap((j + msz)) + (if al_truthy(&(xa_dwc_vex_imm_p(mp, op))) { 1 } else { 0 })));
                if (e > end) {
                    0
                } else {
                    xa_dwc_cls_vex(al_wrap((e - st)), mp, op, al_at(s, j), rex, pp, vv)
                }
            }
        }
    }
}

/// Decode a `C5` (2-byte VEX), `C4` (3-byte VEX) or `62` (EVEX) prefixed instruction whose escape byte is at `i`.
pub fn xa_dwc_dec_vex(s: Val, st: Val, i: Val, end: Val, b: Val) -> Val {
    if ((b == 197) && (al_wrap((i + 1)) < end)) {
        let p = al_at(s, al_wrap((i + 1)));
        xa_dwc_dec_vex_body(s, st, al_wrap((i + 2)), end, (if (p >= 128) { 64 } else { 68 }), 1, (p & 3), (((p >> 3) & 15) ^ 15))
    } else if ((b == 196) && (al_wrap((i + 2)) < end)) {
        let p0 = al_at(s, al_wrap((i + 1)));
        let p1 = al_at(s, al_wrap((i + 2)));
        let rex = (64 | ((((p0 >> 5) & 7) ^ 7) | (if (p1 >= 128) { 8 } else { 0 })));
        xa_dwc_dec_vex_body(s, st, al_wrap((i + 3)), end, rex, (p0 & 31), (p1 & 3), (((p1 >> 3) & 15) ^ 15))
    } else if ((b == 98) && (al_wrap((i + 3)) < end)) {
        let p0 = al_at(s, al_wrap((i + 1)));
        let p1 = al_at(s, al_wrap((i + 2)));
        let rex = (64 | ((((p0 >> 5) & 7) ^ 7) | (if (p1 >= 128) { 8 } else { 0 })));
        xa_dwc_dec_vex_body(s, st, al_wrap((i + 4)), end, rex, (p0 & 7), (p1 & 3), (((p1 >> 3) & 15) ^ 15))
    } else {
        0
    }
}

/// True for a legacy prefix byte (lock, rep/repne, segment overrides, operand/address size).
pub fn xa_dwc_legacy_pfx_p(b: Val) -> Val {
    (
        (b == 102) ||
        (
            (b == 103) ||
            (
                (b == 240) ||
                (
                    (b == 242) ||
                    (
                        (b == 243) ||
                        ((b == 38) || ((b == 46) || ((b == 54) || ((b == 62) || ((b == 100) || (b == 101))))))
                    )
                )
            )
        )
    )
}

/// Consume legacy prefixes and an optional REX byte at `i`, then dispatch on the opcode map. Prefix flags `fl`:
/// 1 = `66`, 2 = `67`, 4 = `F3`, 8 = `F2`; a legacy prefix after REX voids the REX, as the processor does.
pub fn xa_dwc_dec_pfx(s: Val, st: Val, i: Val, end: Val, fl: Val, rex: Val) -> Val {
    if ((i >= end) || (al_wrap((i - st)) > 14)) {
        0
    } else {
        let b = al_at(s, i);
        if al_truthy(&(xa_dwc_legacy_pfx_p(b))) {
            xa_dwc_dec_pfx(s, st, al_wrap((i + 1)), end, (fl | (if (b == 102) { 1 } else { (if (b == 103) { 2 } else { (if (b == 243) { 4 } else { (if (b == 242) { 8 } else { 0 }) }) }) })), 0)
        } else if ((b >= 64) && (b <= 79)) {
            xa_dwc_dec_pfx(s, st, al_wrap((i + 1)), end, fl, b)
        } else if (b == 15) {
            xa_dwc_dec_0f(s, st, al_wrap((i + 1)), end, fl, rex)
        } else if ((b == 196) || (b == 197) || (b == 98)) {
            if (rex == 0) {
                xa_dwc_dec_vex(s, st, i, end, b)
            } else {
                0
            }
        } else {
            xa_dwc_dec_1b(s, st, i, end, fl, rex)
        }
    }
}

/// Decode the instruction at offset `i` of `s` (never reading at or past `end`) into a packed record, or 0 when the
/// bytes are not a complete instruction.
pub fn xa_dwc_decode(s: Val, i: Val, end: Val) -> Val {
    xa_dwc_dec_pfx(s, i, i, end, 0, 0)
}

/// Clamp a stack/frame offset field to its 18-bit range (up to 256 KiB), mapping out-of-range to -1 (unknown).
pub fn xa_dwc_st_fld(x: Val) -> Val {
    if ((x < -1) || (x > 262142)) {
        -1
    } else {
        x
    }
}

/// Clamp a caller-rbp save-slot field to its 16-bit range (up to 64 KiB), mapping out-of-range to -1 (unknown).
pub fn xa_dwc_st_sv_fld(x: Val) -> Val {
    if ((x < -1) || (x > 65534)) {
        -1
    } else {
        x
    }
}

/// Pack a strong frame state (`sp`: bits 0..17, `fp`: 18..35, `sv`: 36..51, `csm`: 52..57, `weak`: 58).
pub fn xa_dwc_st(sp: Val, fp: Val, sv: Val) -> Val {
    al_wrap((al_wrap((al_wrap((xa_dwc_st_fld(sp) + 1)) + al_wrap((al_wrap((xa_dwc_st_fld(fp) + 1)) << 18)))) + al_wrap((al_wrap((xa_dwc_st_sv_fld(sv) + 1)) << 36))))
}

/// CFA - rsp of a state, or -1.
pub fn xa_dwc_st_sp(st: Val) -> Val {
    al_wrap(((st & 262143) - 1))
}

/// CFA - rbp of a state, or -1 when rbp is not the frame pointer.
pub fn xa_dwc_st_fp(st: Val) -> Val {
    al_wrap((((st >> 18) & 262143) - 1))
}

/// Caller-rbp save slot of a state (0 = in rbp, -1 = lost).
pub fn xa_dwc_st_sv(st: Val) -> Val {
    al_wrap((((st >> 36) & 65535) - 1))
}

/// True when a state reached its block only through a call's fall-through.
pub fn xa_dwc_st_weak_p(st: Val) -> Val {
    (!((st & 288230376151711744) == 0))
}

/// State without its weak bit (the saved callee-saved bitmask stays).
pub fn xa_dwc_st_strip(st: Val) -> Val {
    (st & 288230376151711743)
}

/// 6-bit saved callee-saved register bitmask of state `st` (bits 0..4: rbx, r12..r15; bit 5: aggregate/AArch64).
pub fn xa_dwc_st_csm(st: Val) -> Val {
    ((st >> 52) & 63)
}

/// True when any callee-saved register of the function is in its save slot.
pub fn xa_dwc_st_cs_p(st: Val) -> Val {
    (!(xa_dwc_st_csm(st) == 0))
}

/// State `st` with callee-saved bitmask `m` (0..63).
pub fn xa_dwc_st_with_csm(st: Val, m: Val) -> Val {
    ((st & 292733975779082239) | al_wrap(((m & 63) << 52)))
}

/// State `st` with all callee-saved registers marked saved (`on`) or cleared.
pub fn xa_dwc_st_with_cs(st: Val, on: Val) -> Val {
    xa_dwc_st_with_csm(st, (if al_truthy(&(on)) { 63 } else { 0 }))
}

/// Weak copy of a state.
pub fn xa_dwc_st_weak(st: Val) -> Val {
    (st | 288230376151711744)
}

/// Bit (1, 2, 4, 8, 16) for x86-64 callee-saved register `r` (rbx=3, r12..r15), or 0.
pub fn xa_dwc_cs_bit(r: Val) -> Val {
    if (r == 3) {
        1
    } else if ((r >= 12) && (r <= 15)) {
        al_wrap((1 << (al_wrap((r - 11)) & 63)))
    } else {
        0
    }
}

/// Function-entry state: CFA = rsp + 8 (return address on top), caller's rbp still in rbp.
pub fn xa_dwc_st_entry() -> Val {
    xa_dwc_st(8, -1, 0)
}

/// State inside an established `push rbp; mov rbp, rsp` frame (continuation labels entered with that frame live).
pub fn xa_dwc_st_frame() -> Val {
    xa_dwc_st(-1, 16, 16)
}

/// State after a push: the return address moves 8 bytes further from rsp; a push of rbp while it still holds the
/// caller's value saves it in the new slot.
pub fn xa_dwc_st_push(sp: Val, fp: Val, sv: Val, r: Val) -> Val {
    let sp2 = (if (sp < 0) { -1 } else { al_wrap((sp + 8)) });
    xa_dwc_st(sp2, fp, (if ((r == 5) && (sv == 0) && (sp2 > 0)) { sp2 } else { sv }))
}

/// State after a pop into register `r` (16 = memory/flags): popping the caller-rbp slot into rbp restores it;
/// any other pop into rbp ends the frame pointer, and a pop into rsp loses rsp.
pub fn xa_dwc_st_pop(sp: Val, fp: Val, sv: Val, r: Val) -> Val {
    let sp2 = (if ((sp < 8) || (r == 4)) { -1 } else { al_wrap((sp - 8)) });
    if (!(r == 5)) {
        xa_dwc_st(sp2, fp, sv)
    } else if ((sp >= 8) && (sv == sp)) {
        xa_dwc_st(sp2, -1, 0)
    } else {
        xa_dwc_st(sp2, -1, (if (sv == 0) { -1 } else { sv }))
    }
}

/// Transfer one decoded instruction `pk` over a state; a weak state stays weak, so a path that only exists if a call
/// returns (such as the jump after a call to an error trap) never overrides a real edge. `a64` selects AArch64.
pub fn xa_dwc_step(st0: Val, pk: Val, a64: Val) -> Val {
    let r = xa_dwc_step_strong(xa_dwc_st_strip(st0), pk, a64);
    if al_truthy(&(xa_dwc_st_weak_p(st0))) {
        xa_dwc_st_weak(r)
    } else {
        r
    }
}

/// AArch64 frame-record push `stp x29, x30, [sp, #-n]!`: sp moves `n` bytes further from the CFA and, while x29 still
/// holds the caller's value, the pair is saved at the new top (x29 there, x30 above it).
pub fn xa_dwc_st_pair_push(sp: Val, fp: Val, sv: Val, n: Val) -> Val {
    let sp2 = (if (sp < 0) { -1 } else { al_wrap((sp + n)) });
    xa_dwc_st(sp2, fp, (if ((sv == 0) && (sp2 > 0)) { sp2 } else { sv }))
}

/// AArch64 frame-record pop `ldp x29, x30, [sp], #n`: reloading the pair from its save slot restores it; any other
/// reload of x29 ends the frame pointer.
pub fn xa_dwc_st_pair_pop(sp: Val, fp: Val, sv: Val, n: Val) -> Val {
    let sp2 = (if (sp < n) { -1 } else { al_wrap((sp - n)) });
    if ((sp >= n) && (sv == sp)) {
        xa_dwc_st(sp2, -1, 0)
    } else {
        xa_dwc_st(sp2, -1, (if (sv == 0) { -1 } else { sv }))
    }
}

/// AArch64 nested call-bracket pop `ldp x29, x30, [sp], #n` closing a verified `stp x29, x30, [sp, #-n]!; bl; ldp`:
/// when it closes the outermost frame push (`sv == sp`), restore as a normal epilogue pop; inside an existing frame
/// (`sv != sp`), pop `sp` back by `n` while preserving `fp` and `sv` (the pushed `x29` was restored unchanged).
pub fn xa_dwc_st_pair_pop_nested(sp: Val, fp: Val, sv: Val, n: Val) -> Val {
    let sp2 = (if (sp < n) { -1 } else { al_wrap((sp - n)) });
    if ((sp >= n) && (sv == sp)) {
        xa_dwc_st(sp2, -1, 0)
    } else {
        xa_dwc_st(sp2, fp, sv)
    }
}

/// Transfer one decoded instruction `pk` over a strong state: the frame fields, then the saved callee-saved bitmask
/// (`k=21/25` sets all, `k=26` sets the pushed register's bit, rsp-frame `pop cs-reg` clears only that register's bit,
/// and frame teardowns clear all).
pub fn xa_dwc_step_strong(st: Val, pk: Val, a64: Val) -> Val {
    let k = xa_dwc_pk_kind(pk);
    let a = xa_dwc_pk_arg(pk);
    let r = xa_dwc_step_frame(st, pk, a64);
    let cm = xa_dwc_st_csm(st);
    if (k == 26) {
        xa_dwc_st_with_csm(r, (cm | xa_dwc_cs_bit(a)))
    } else if ((k == 21) || (k == 25)) {
        xa_dwc_st_with_csm(r, 63)
    } else if ((k == 6) ||
        (k == 7) ||
        (k == 14) ||
        (k == 15) ||
        (k == 20) ||
        ((k == 22) && (xa_dwc_st_sv(r) == 0)) ||
        ((k == 2) && (a == 5))) {
        xa_dwc_st_with_csm(r, 0)
    } else if ((!al_truthy(&(a64))) && (xa_dwc_st_fp(st) < 0) && (k == 2) && (!(xa_dwc_cs_bit(a) == 0))) {
        xa_dwc_st_with_csm(r, (cm & al_wrap((63 - xa_dwc_cs_bit(a)))))
    } else {
        xa_dwc_st_with_csm(r, cm)
    }
}

/// Frame fields after one decoded instruction `pk`. On AArch64 a call while x30 still holds the return address
/// overwrites it, so the pair's rule is lost; kind 21 on AArch64 is a frame-slot store (sp unchanged).
pub fn xa_dwc_step_frame(st: Val, pk: Val, a64: Val) -> Val {
    let a = xa_dwc_pk_arg(pk);
    let sp = xa_dwc_st_sp(st);
    let fp = xa_dwc_st_fp(st);
    let sv = xa_dwc_st_sv(st);
    let lost = (if (sv == 0) { -1 } else { sv });
    match xa_dwc_pk_kind(pk) {
        1 => {
            xa_dwc_st_push(sp, fp, sv, a)
        }
        21 => {
            if al_truthy(&(a64)) {
                st
            } else {
                xa_dwc_st_push(sp, fp, sv, a)
            }
        }
        26 => {
            xa_dwc_st_push(sp, fp, sv, a)
        }
        2 => {
            xa_dwc_st_pop(sp, fp, sv, a)
        }
        3 => {
            xa_dwc_st((if (sp < 0) { -1 } else { al_wrap((sp + a)) }), fp, sv)
        }
        4 => {
            xa_dwc_st((if ((sp < 0) || (sp < a)) { -1 } else { al_wrap((sp - a)) }), fp, sv)
        }
        5 => {
            xa_dwc_st(sp, sp, lost)
        }
        6 => {
            xa_dwc_st(fp, fp, sv)
        }
        7 => {
            xa_dwc_st_pop(fp, fp, sv, 5)
        }
        13 => {
            xa_dwc_st(-1, fp, sv)
        }
        14 => {
            xa_dwc_st(sp, -1, lost)
        }
        15 => {
            xa_dwc_st(-1, -1, lost)
        }
        16 => {
            xa_dwc_st((if (fp < 0) { -1 } else { al_wrap((fp - a)) }), fp, sv)
        }
        17 => {
            xa_dwc_st(sp, (if (sp < 0) { -1 } else { al_wrap((sp - a)) }), lost)
        }
        18 => {
            if (al_truthy(&(a64)) && (sv == 0)) {
                xa_dwc_st(sp, fp, -1)
            } else {
                st
            }
        }
        19 => {
            xa_dwc_st_pair_push(sp, fp, sv, a)
        }
        20 => {
            xa_dwc_st_pair_pop(sp, fp, sv, a)
        }
        22 => {
            xa_dwc_st_pair_pop_nested(sp, fp, sv, a)
        }
        _ => {
            st
        }
    }
}

/// True for an instruction kind after which execution never falls through (return, jump, trap).
pub fn xa_dwc_path_end_p(kind: Val) -> Val {
    ((kind == 8) || ((kind == 9) || ((kind == 11) || (kind == 12))))
}

/// Field-wise meet of two strong states: each of sp, fp and the rbp save slot survives only where both agree, so
/// two paths that differ only in a hidden rsp offset still share an rbp-based CFA.
pub fn xa_dwc_meet(a: Val, b: Val) -> Val {
    let sp = xa_dwc_st_sp(a);
    let fp = xa_dwc_st_fp(a);
    let sv = xa_dwc_st_sv(a);
    xa_dwc_st_with_csm(xa_dwc_st((if (sp == xa_dwc_st_sp(b)) { sp } else { -1 }), (if (fp == xa_dwc_st_fp(b)) { fp } else { -1 }), (if (sv == xa_dwc_st_sv(b)) { sv } else { -1 })), (xa_dwc_st_csm(a) & xa_dwc_st_csm(b)))
}

/// Join an incoming state into a block's state (-1 = none yet): a weak state never overrides a strong one, a strong
/// one replaces a weak one, and two states of equal strength meet field-wise.
pub fn xa_dwc_merge(old: Val, new: Val) -> Val {
    let ow = xa_dwc_st_weak_p(old);
    let nw = xa_dwc_st_weak_p(new);
    if (old < 0) {
        new
    } else if (al_truthy(&(nw)) && (!al_truthy(&(ow)))) {
        old
    } else if (al_truthy(&(ow)) && (!al_truthy(&(nw)))) {
        new
    } else if al_truthy(&(ow)) {
        xa_dwc_st_weak(xa_dwc_meet(xa_dwc_st_strip(old), xa_dwc_st_strip(new)))
    } else {
        xa_dwc_meet(old, new)
    }
}

/// Decode `[i, end)` of `s`, collecting the non-plain instructions as reversed `(rel . pk)` events (offsets
/// relative to `base`). Returns `(ok . events)`: ok is false when a byte sequence does not decode or the last
/// instruction overruns `end`.
pub fn xa_dwc_fn_decode(s: Val, i: Val, end: Val, base: Val, evs: Val, a64: Val) -> Val {
    if (i >= end) {
        cons((i == end), evs)
    } else {
        let pk = (if al_truthy(&(a64)) { xa_dwa_decode(s, i, end) } else { xa_dwc_decode(s, i, end) });
        if (pk == 0) {
            cons(None, evs)
        } else {
            xa_dwc_fn_decode(s, al_wrap((i + xa_dwc_pk_len(pk))), end, base, (if (xa_dwc_pk_kind(pk) == 0) { evs } else { cons(cons(al_wrap((i - base)), pk), evs) }), a64)
        }
    }
}

/// True when every offset of the ascending list `tgts` (relative to `base`) is the start of an instruction of
/// `[i, end)`: re-decodes the function, so a branch into the middle of an instruction (a desynchronised decode)
/// is caught.
pub fn xa_dwc_fn_check_targets(s: Val, i: Val, end: Val, base: Val, tgts: Val, a64: Val) -> Val {
    if tgts.is_none() {
        true
    } else if (head(tgts) < al_wrap((i - base))) {
        None
    } else if (head(tgts) == al_wrap((i - base))) {
        xa_dwc_fn_check_targets(s, i, end, base, tail(tgts), a64)
    } else if (i >= end) {
        None
    } else {
        let pk = (if al_truthy(&(a64)) { xa_dwa_decode(s, i, end) } else { xa_dwc_decode(s, i, end) });
        if (pk == 0) {
            None
        } else {
            xa_dwc_fn_check_targets(s, al_wrap((i + xa_dwc_pk_len(pk))), end, base, tgts, a64)
        }
    }
}

/// Internal target of a jump, conditional jump or direct call event, or -1 for any other event or a target outside
/// `[0, fnlen)`. A call with displacement 0 (or -4 on AArch64, where unrelocated `bl`/`b` has imm26 = 0) is an
/// unrelocated reference to another section or symbol in an object file, never a local subroutine.
pub fn xa_dwc_ev_target(ev: Val, fnlen: Val, a64: Val) -> Val {
    let k = xa_dwc_pk_kind(tail(ev));
    let a = xa_dwc_pk_arg(tail(ev));
    if (((k == 9) && (!(al_truthy(&(a64)) && (a == -4)))) ||
        (k == 10) ||
        ((k == 18) && (!(a == 0)) && (!(al_truthy(&(a64)) && (a == -4))))) {
        let t2 = al_wrap((al_wrap((head(ev) + xa_dwc_pk_len(tail(ev)))) + a));
        if ((t2 >= 0) && (t2 < fnlen)) {
            t2
        } else {
            -1
        }
    } else {
        -1
    }
}

/// Internal targets of the (forward) events, unsorted.
pub fn xa_dwc_fn_targets(evs: Val, fnlen: Val, acc: Val, a64: Val) -> Val {
    if evs.is_none() {
        acc
    } else {
        let tg = xa_dwc_ev_target(head(evs), fnlen, a64);
        xa_dwc_fn_targets(tail(evs), fnlen, (if (tg < 0) { acc } else { cons(tg, acc) }), a64)
    }
}

/// Ascending block-start offsets contributed by the (forward) events: each event and the instruction after it.
pub fn xa_dwc_ev_points(evs: Val, fnlen: Val, acc: Val) -> Val {
    if evs.is_none() {
        reverse(acc)
    } else {
        let ev = head(evs);
        let nxt = al_wrap((head(ev) + xa_dwc_pk_len(tail(ev))));
        xa_dwc_ev_points(tail(evs), fnlen, (if (nxt < fnlen) { cons(nxt, cons(head(ev), acc)) } else { cons(head(ev), acc) }))
    }
}

/// Merge two ascending integer lists onto a reversed accumulator, returning the merged ascending list.
pub fn xa_dwc_merge_asc(a: Val, b: Val, acc: Val) -> Val {
    if a.is_none() {
        xa_dwc_rev_onto(acc, b)
    } else if b.is_none() {
        xa_dwc_rev_onto(acc, a)
    } else if (head(b) < head(a)) {
        xa_dwc_merge_asc(a, tail(b), cons(head(b), acc))
    } else {
        xa_dwc_merge_asc(tail(a), b, cons(head(a), acc))
    }
}

/// Prepend the reverse of `rev` onto `tail`.
pub fn xa_dwc_rev_onto(rev: Val, tail_2: Val) -> Val {
    if rev.is_none() {
        tail_2
    } else {
        xa_dwc_rev_onto(tail(rev), cons(head(rev), tail_2))
    }
}

/// One pairwise merge pass over a list of ascending runs.
pub fn xa_dwc_merge_pass(runs: Val, acc: Val) -> Val {
    if runs.is_none() {
        reverse(acc)
    } else if tail(runs).is_none() {
        reverse(cons(head(runs), acc))
    } else {
        xa_dwc_merge_pass(tail(tail(runs)), cons(xa_dwc_merge_asc(head(runs), head(tail(runs)), None), acc))
    }
}

/// Merge passes until one run remains.
pub fn xa_dwc_merge_runs(runs: Val) -> Val {
    if tail(runs).is_none() {
        head(runs)
    } else {
        xa_dwc_merge_runs(xa_dwc_merge_pass(runs, None))
    }
}

/// Split an integer list into ascending runs (one element each when out of order), in order.
pub fn xa_dwc_runs(xs: Val, cur: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse((if cur.is_none() { acc } else { cons(reverse(cur), acc) }))
    } else if (cur.is_none() || (head(xs) >= head(cur))) {
        xa_dwc_runs(tail(xs), cons(head(xs), cur), acc)
    } else {
        xa_dwc_runs(tail(xs), vec![head(xs)], cons(reverse(cur), acc))
    }
}

/// Ascending merge sort of an integer list (bottom-up over natural runs, tail-recursive throughout).
pub fn xa_dwc_isort(xs: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none()) {
        xs
    } else {
        xa_dwc_merge_runs(xa_dwc_runs(xs, None, None))
    }
}

/// Drop adjacent duplicates of an ascending integer list.
pub fn xa_dwc_dedup(xs: Val, prev: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (head(xs) == prev) {
        xa_dwc_dedup(tail(xs), prev, acc)
    } else {
        xa_dwc_dedup(tail(xs), head(xs), cons(head(xs), acc))
    }
}

/// Join a block's fall-through state `cur` (-1 after a path end) with the state branches recorded for it (`pd`,
/// or nil); -1 when neither exists.
pub fn xa_dwc_join_in(cur: Val, pd: Val) -> Val {
    if ((cur < 0) && pd.is_none()) {
        -1
    } else if (cur < 0) {
        pd
    } else if pd.is_none() {
        cur
    } else {
        xa_dwc_merge(cur, pd)
    }
}

/// Record the state flowing along an event's internal edge into `pending` (target -> joined state); returns
/// `(pending . changed-behind)`, where changed-behind is true when a target at or before `p` (already visited in
/// this sweep) received new information. An internal call's edge carries the callee's entry state, x86-64's
/// (return address pushed) or AArch64's (`a64`: return address in x30, nothing pushed).
pub fn xa_dwc_record_edge(pending: Val, ev: Val, fnlen: Val, p: Val, out: Val, a64: Val) -> Val {
    let tg = xa_dwc_ev_target(ev, fnlen, a64);
    if (tg < 0) {
        cons(pending, None)
    } else {
        let st = if (xa_dwc_pk_kind(tail(ev)) == 18) {
            (if al_truthy(&(a64)) { xa_dwc_st_entry_a64() } else { xa_dwc_st_entry() })
        } else {
            out
        };
        let old = pending.get(tg);
        let nw = (if old.is_none() { st } else { xa_dwc_merge(old, st) });
        if ((!old.is_none()) && (old == nw)) {
            cons(pending, None)
        } else {
            cons(map_put(pending, tg, nw), (tg <= p))
        }
    }
}

/// Stack depth (bytes below the CFA) right after an instruction that overwrites rsp from another register (such as
/// `mov %r10,%rsp` restoring a saved stack pointer), recovered from the stack arithmetic that follows on the way to
/// a return or an external tail jump, where the depth must be 8. `evs` are the events after the overwrite, `all`
/// every event of the function, `d` the depth change so far and `fuel` an event budget shared by all paths. Internal
/// jumps are followed, both arms of a conditional jump are explored (any path that reaches a return fixes the depth
/// at the shared start; paths that disagree give -1), and calls keep the depth. -1 when nothing decides it.
pub fn xa_dwc_sp_lookahead(evs: Val, all: Val, fnlen: Val, d: Val, fuel: Val) -> Val {
    xa_dwc_sp_walk(vec![cons(evs, d)], all, fnlen, fuel, -1)
}

/// Worklist walk of `xa-dwc-sp-lookahead`: `work` holds `(events . depth-change)` paths, `res` the depth found so far
/// (-1 none yet, -2 two paths disagree).
pub fn xa_dwc_sp_walk(work: Val, all: Val, fnlen: Val, fuel: Val, res: Val) -> Val {
    if (res == -2) {
        -1
    } else if (work.is_none() || (fuel <= 0)) {
        if (res < 0) {
            -1
        } else {
            res
        }
    } else if head(head(work)).is_none() {
        xa_dwc_sp_walk(tail(work), all, fnlen, al_wrap((fuel - 1)), res)
    } else {
        let es = head(head(work));
        let d = tail(head(work));
        let rest = tail(work);
        let pk = tail(head(es));
        let k = xa_dwc_pk_kind(pk);
        let a = xa_dwc_pk_arg(pk);
        let tg = xa_dwc_ev_target(head(es), fnlen, None);
        let f = al_wrap((fuel - 1));
        if ((k == 1) || (k == 21) || (k == 26)) {
            xa_dwc_sp_walk(cons(cons(tail(es), al_wrap((d + 8))), rest), all, fnlen, f, res)
        } else if (k == 2) {
            xa_dwc_sp_walk(cons(cons(tail(es), al_wrap((d - 8))), rest), all, fnlen, f, res)
        } else if (k == 3) {
            xa_dwc_sp_walk(cons(cons(tail(es), al_wrap((d + a))), rest), all, fnlen, f, res)
        } else if (k == 4) {
            xa_dwc_sp_walk(cons(cons(tail(es), al_wrap((d - a))), rest), all, fnlen, f, res)
        } else if ((k == 18) || (k == 23) || (k == 25)) {
            xa_dwc_sp_walk(cons(cons(tail(es), d), rest), all, fnlen, f, res)
        } else if ((k == 8) || ((k == 9) && (tg < 0))) {
            xa_dwc_sp_walk(rest, all, fnlen, f, xa_dwc_sp_merge(res, (if (al_wrap((8 - d)) >= 8) { al_wrap((8 - d)) } else { -1 })))
        } else if (k == 9) {
            xa_dwc_sp_walk(cons(cons(xa_dwc_evs_from(all, tg), d), rest), all, fnlen, f, res)
        } else if (k == 10) {
            xa_dwc_sp_walk(cons(
                cons(tail(es), d),
                (if (tg < 0) { rest } else { cons(cons(xa_dwc_evs_from(all, tg), d), rest) })
            ), all, fnlen, f, res)
        } else {
            xa_dwc_sp_walk(rest, all, fnlen, f, res)
        }
    }
}

/// Fold one path's depth `v` (-1 when the path decided nothing) into the walk result `res`.
pub fn xa_dwc_sp_merge(res: Val, v: Val) -> Val {
    if (v < 0) {
        res
    } else if (res == -1) {
        v
    } else if (res == v) {
        res
    } else {
        -2
    }
}

/// The events of `all` from code offset `t2` on (the first event at or after it, and the rest).
pub fn xa_dwc_evs_from(all: Val, t2: Val) -> Val {
    if all.is_none() {
        None
    } else if (head(head(all)) >= t2) {
        all
    } else {
        xa_dwc_evs_from(tail(all), t2)
    }
}

/// State after event `pk` of kind `kind` from state `in`: `xa-dwc-step`, except that an x86-64 rsp overwrite whose
/// depth `xa-dwc-sp-lookahead` recovers from the following events `rest` (of the function's events `all`) keeps a
/// known stack depth (weakness preserved).
pub fn xa_dwc_step_ev(in_: Val, pk: Val, kind: Val, rest: Val, all: Val, fnlen: Val, a64: Val) -> Val {
    let out = xa_dwc_step(in_, pk, a64);
    if (al_truthy(&(a64)) || (!(kind == 13))) {
        out
    } else {
        let v = xa_dwc_sp_lookahead(rest, all, fnlen, 0, 64);
        if (v < 0) {
            out
        } else if al_truthy(&(xa_dwc_st_weak_p(out))) {
            xa_dwc_st_weak(xa_dwc_st(v, xa_dwc_st_fp(out), xa_dwc_st_sv(out)))
        } else {
            xa_dwc_st(v, xa_dwc_st_fp(out), xa_dwc_st_sv(out))
        }
    }
}

/// The fallback state for blocks no edge reaches, updated from the state `in` entering a block: the latest strong
/// frame-pointer state, or the first weak one while no frame-pointer state is known (code after a call that runs
/// before the frame is built, such as `rt_lib_enter` in the `export-c` wrappers, is all weak). A state whose
/// callee-saved registers are back in place (an epilogue between `mov %rbp,%rsp` and `pop %rbp`) never replaces one
/// that has them saved: blocks entered only by an indirect jump (`case` jump-table arms) run inside the frame body.
pub fn xa_dwc_body_next(in_: Val, body: Val) -> Val {
    if (xa_dwc_st_fp(in_) < 0) {
        body
    } else if (al_truthy(&(xa_dwc_st_cs_p(body))) && (!al_truthy(&(xa_dwc_st_cs_p(in_))))) {
        body
    } else if (!al_truthy(&(xa_dwc_st_weak_p(in_)))) {
        xa_dwc_st_strip(in_)
    } else if (xa_dwc_st_fp(body) < 0) {
        xa_dwc_st_strip(in_)
    } else {
        body
    }
}

/// Prune any x86-64 rsp-frame callee-saved bit whose save slot lies below the current stack pointer (`slot > sp`).
pub fn xa_dwc_prune_csm_loop(cs: Val, sp: Val, cm: Val) -> Val {
    if (cs.is_none() || (cm == 0)) {
        cm
    } else {
        let e = head(cs);
        let b = xa_dwc_cs_bit(head(e));
        xa_dwc_prune_csm_loop(tail(cs), sp, (if ((!(b == 0)) && (tail(e) > sp)) { (cm & al_wrap((63 - b))) } else { cm }))
    }
}

pub fn xa_dwc_prune_csm(st: Val, cs: Val) -> Val {
    let cm = xa_dwc_st_csm(st);
    if ((cm == 0) || cs.is_none()) {
        st
    } else {
        xa_dwc_st_with_csm(st, xa_dwc_prune_csm_loop(cs, xa_dwc_st_sp(st), cm))
    }
}

/// One forward sweep over the ascending block starts `pts`, consuming the (forward) events in step. Each block's
/// state joins its fall-through and the edges recorded so far; a block with neither (entered only through an
/// indirect jump, such as a catch handler, or dead) gets the fallback frame-pointer state of `xa-dwc-body-next`,
/// weakly. Rows for every change of the visible rule are pushed onto `ops`. Returns `#(ops pending changed)`;
/// changed means a backward edge brought new information.
pub fn xa_dwc_sweep(pts: Val, evs: Val, all: Val, pending: Val, fnlen: Val, cur: Val, prev: Val, loc: Val, body: Val, changed: Val, ops: Val, a64: Val, cs: Val) -> Val {
    if pts.is_none() {
        vec![ops, pending, changed]
    } else {
        let p = head(pts);
        let in0 = xa_dwc_join_in(cur, pending.get(p));
        let in_ = (if (in0 < 0) { xa_dwc_st_weak(body) } else { in0 });
        let rule = xa_dwc_rule(in_);
        let moved = (!(rule == prev));
        let ops2 = if al_truthy(&(moved)) {
            xa_dwc_emit_rule(prev, rule, xa_dwc_emit_advance((if al_truthy(&(a64)) { (al_wrap((p - loc)) >> 2) } else { al_wrap((p - loc)) }), ops), a64, cs)
        } else {
            ops
        };
        let body2 = xa_dwc_body_next(in_, body);
        if (!(pairp(evs) && (head(head(evs)) == p))) {
            xa_dwc_sweep(tail(pts), evs, all, pending, fnlen, in_, rule, (if al_truthy(&(moved)) { p } else { loc }), body2, changed, ops2, a64, cs)
        } else {
            let pk = tail(head(evs));
            let kind = xa_dwc_pk_kind(pk);
            let out0 = xa_dwc_step_ev(in_, pk, kind, tail(evs), all, fnlen, a64);
            let out = if ((!al_truthy(&(a64))) && (xa_dwc_st_fp(out0) < 0)) {
                xa_dwc_prune_csm(out0, cs)
            } else {
                out0
            };
            let rec = xa_dwc_record_edge(pending, head(evs), fnlen, p, out, a64);
            let cur2 = (if al_truthy(&(xa_dwc_path_end_p(kind))) { -1 } else { (if (kind == 18) { xa_dwc_st_weak(out) } else { out }) });
            xa_dwc_sweep(tail(pts), tail(evs), all, head(rec), fnlen, cur2, rule, (if al_truthy(&(moved)) { p } else { loc }), body2, (if al_truthy(&(changed)) { changed } else { tail(rec) }), ops2, a64, cs)
        }
    }
}

/// Sweep until no backward edge changes a state (at most `left` more times); returns the reversed call-frame
/// instructions (a single nop when the rule never changes), or nil when the states do not settle.
pub fn xa_dwc_sweep_fix(pts: Val, evs: Val, pending: Val, fnlen: Val, seed: Val, left: Val, a64: Val, cs: Val) -> Val {
    let r = xa_dwc_sweep(pts, evs, evs, pending, fnlen, seed, xa_dwc_rule_entry(a64), 0, xa_dwc_st_strip(seed), None, None, a64, cs);
    if (!(al_truthy(&(al_at(r, 2))))) {
        if (al_at(r, 0)).is_none() {
            vec![0]
        } else {
            al_at(r, 0)
        }
    } else if (left <= 0) {
        None
    } else {
        xa_dwc_sweep_fix(pts, evs, al_at(r, 1), fnlen, seed, al_wrap((left - 1)), a64, cs)
    }
}

/// Reversed call-frame instructions of the function `[off, off+fnlen)` of `s` from entry state `seed`, or nil when
/// its decode is not trustworthy (undecodable bytes, an overrun of its end, or a branch into an instruction).
pub fn xa_dwc_fn_rows(s: Val, off: Val, fnlen: Val, seed: Val, a64: Val) -> Val {
    let dec = xa_dwc_fn_decode(s, off, al_wrap((off + fnlen)), off, None, a64);
    let evs0 = reverse(tail(dec));
    let tgts = if al_truthy(&(head(dec))) {
        xa_dwc_dedup(xa_dwc_isort(xa_dwc_fn_targets(evs0, fnlen, None, a64)), -1, None)
    } else {
        None
    };
    let evs1 = if (al_truthy(&(a64)) && al_truthy(&(head(dec)))) {
        xa_dwa_mark_call_brackets(evs0, fnlen, tgts, None)
    } else {
        evs0
    };
    let csr = (if (!al_truthy(&(head(dec)))) { None } else { (if al_truthy(&(a64)) { (if (seed == xa_dwc_st_entry_a64()) { xa_dwa_cs_scan(s, off, fnlen, evs1, tgts) } else { None }) } else { (if (seed == xa_dwc_st_entry()) { xa_dwc_cs_scan_checked(s, off, fnlen, evs1, tgts) } else { None }) }) });
    let evs = (if csr.is_none() { evs1 } else { (if al_truthy(&(a64)) { xa_dwa_cs_mark(evs1, tail(csr), None) } else { xa_dwc_cs_mark(evs1, tail(csr), None) }) });
    if ((!al_truthy(&(head(dec)))) ||
        (!(al_truthy(&(xa_dwc_fn_check_targets(s, off, al_wrap((off + fnlen)), off, tgts, a64)))))) {
        None
    } else {
        let pts = xa_dwc_dedup(xa_dwc_merge_asc(cons(0, xa_dwc_ev_points(evs, fnlen, None)), tgts, None), -1, None);
        xa_dwc_sweep_fix(pts, evs, HashMap::new(), fnlen, seed, 8, a64, (if csr.is_none() { None } else { head(csr) }))
    }
}

/// True for a register a prologue push may save: rbx (3) or r12-r15.
pub fn xa_dwc_cs_reg_p(r: Val) -> Val {
    ((r == 3) || ((r >= 12) && (r <= 15)))
}

/// True when `evs` contains any rbp-frame instruction (`push rbp`, `mov rbp, rsp`, `lea rbp, [rsp+d]`).
pub fn xa_dwc_evs_has_rbp_p(evs: Val) -> Val {
    if evs.is_none() {
        None
    } else {
        let pk = tail(head(evs));
        let k = xa_dwc_pk_kind(pk);
        if (((k == 1) && (xa_dwc_pk_arg(pk) == 5)) || (k == 5) || (k == 17)) {
            true
        } else {
            xa_dwc_evs_has_rbp_p(tail(evs))
        }
    }
}

/// Tag returned by `xa-dwc-cs-scan-acc` for completed `phase`: `'rsp` for frameless rsp push/pop (`phase == 6`),
/// `t` for raw-frame `mov [rbp-d], reg` saves (`phase` 4..5), `nil` for rbp push saves (`phase` 3).
pub fn xa_dwc_cs_phase_tag(phase: Val) -> Val {
    if (phase == 6) {
        sym("rsp")
    } else if (phase >= 4) {
        true
    } else {
        None
    }
}

/// Scan the leading events of a function for the frame prologue: `phase` 0 before `push rbp`, 1 after it, 2 after
/// `mov rbp, rsp` (no header push yet), 3 after the optional slot-count/header push or among register pushes, 4 among
/// raw-frame `mov [rbp-d], reg` saves without a header push (`slot >= 24`), 5 after a header push (`slot >= 32`,
/// never `[rbp-8]`), 6 among a frameless rsp-based compacted prologue's distinct `push cs-reg` saves; `sp` = CFA - rsp
/// after the previous event, `end` = offset just past it (-1 before the prologue), `acc` the reversed
/// `#(dwarf-reg slot offset)` saves, `tgts` the internal branch targets. Returns `(tag . acc)` or nil.
pub fn xa_dwc_cs_scan_acc(evs: Val, phase: Val, sp: Val, end: Val, acc: Val, tgts: Val) -> Val {
    if evs.is_none() {
        if acc.is_none() {
            None
        } else {
            cons(xa_dwc_cs_phase_tag(phase), acc)
        }
    } else {
        let ev = head(evs);
        let k = xa_dwc_pk_kind(tail(ev));
        let a = xa_dwc_pk_arg(tail(ev));
        let adj = (head(ev) == end);
        let nend = al_wrap((head(ev) + xa_dwc_pk_len(tail(ev))));
        if ((phase == 0) && ((k == 10) || (k == 23))) {
            xa_dwc_cs_scan_acc(tail(evs), 0, 8, -1, None, tgts)
        } else if ((phase == 0) && (k == 1) && (a == 5)) {
            xa_dwc_cs_scan_acc(tail(evs), 1, 16, nend, None, tgts)
        } else if ((phase == 0) &&
            (k == 1) &&
            al_truthy(&(xa_dwc_cs_reg_p(a))) &&
            ((head(ev) == 0) || (!(al_truthy(&(xa_dwc_cs_target_in_p(tgts, head(ev))))))) &&
            (!al_truthy(&(xa_dwc_evs_has_rbp_p(tail(evs)))))) {
            xa_dwc_cs_scan_acc(tail(evs), 6, 16, nend, vec![vec![a, 16, head(ev)]], tgts)
        } else if (phase == 0) {
            None
        } else if (!al_truthy(&(adj))) {
            if acc.is_none() {
                None
            } else {
                cons(xa_dwc_cs_phase_tag(phase), acc)
            }
        } else if al_truthy(&(xa_dwc_cs_target_in_p(tgts, head(ev)))) {
            if ((phase >= 4) && (phase <= 5)) {
                if acc.is_none() {
                    None
                } else {
                    cons(true, acc)
                }
            } else if al_truthy(&(xa_dwc_cs_consumes_p(phase, k, a, sp, acc))) {
                None
            } else {
                if acc.is_none() {
                    None
                } else {
                    cons(xa_dwc_cs_phase_tag(phase), acc)
                }
            }
        } else if ((phase == 1) && (k == 5)) {
            xa_dwc_cs_scan_acc(tail(evs), 2, sp, nend, None, tgts)
        } else if ((phase == 2) && (k == 1) && (a == 16)) {
            xa_dwc_cs_scan_acc(tail(evs), 3, al_wrap((sp + 8)), nend, None, tgts)
        } else if ((phase >= 2) && (phase <= 3) && (k == 1) && al_truthy(&(xa_dwc_cs_reg_p(a)))) {
            xa_dwc_cs_scan_acc(tail(evs), 3, al_wrap((sp + 8)), nend, cons(vec![a, al_wrap((sp + 8)), head(ev)], acc), tgts)
        } else if ((phase >= 2) && (phase <= 3) && (k == 3) && acc.is_none()) {
            xa_dwc_cs_scan_acc(tail(evs), (if (phase == 3) { 5 } else { 4 }), al_wrap((sp + a)), nend, None, tgts)
        } else if ((phase >= 4) &&
            (phase <= 5) &&
            (k == 23) &&
            al_truthy(&({
                let slot = al_wrap((16 + (a >> 5)));
                let r = (a & 31);
                (
                    (slot >= (if (phase == 5) { 32 } else { 24 })) &&
                    (
                        (slot <= sp) &&
                        (
                            (!(al_truthy(&(xa_dwc_cs_has_reg_p(acc, r))))) &&
                            (!(al_truthy(&(xa_dwc_cs_has_slot_p(acc, slot)))))
                        )
                    )
                )
            }))) {
            xa_dwc_cs_scan_acc(tail(evs), phase, sp, nend, cons(vec![(a & 31), al_wrap((16 + (a >> 5))), head(ev)], acc), tgts)
        } else if ((phase == 6) &&
            (k == 1) &&
            al_truthy(&(xa_dwc_cs_reg_p(a))) &&
            (!(al_truthy(&(xa_dwc_cs_has_reg_p(acc, a)))))) {
            xa_dwc_cs_scan_acc(tail(evs), 6, al_wrap((sp + 8)), nend, cons(vec![a, al_wrap((sp + 8)), head(ev)], acc), tgts)
        } else {
            if acc.is_none() {
                None
            } else {
                cons(xa_dwc_cs_phase_tag(phase), acc)
            }
        }
    }
}

/// Scan the leading events of a function for its callee-saved prologue; returns `(saves . mark-spec)` or nil.
pub fn xa_dwc_cs_scan(evs: Val, phase: Val, sp: Val, end: Val, acc: Val, tgts: Val) -> Val {
    let r = xa_dwc_cs_scan_acc(evs, phase, sp, end, acc, tgts);
    if r.is_none() {
        None
    } else if al_eq(head(r), sym("rsp")) {
        xa_dwc_cs_result_rsp(tail(r))
    } else {
        xa_dwc_cs_result(tail(r))
    }
}

/// Scan the prologue of `[off, off+fnlen)` and, for raw-frame `mov [rbp-d], reg` saves, drop any trailing candidate
/// whose `[rbp-d]` slot is written or address-taken later in the body (such as `l.cpu.has`'s `tmp0` scratch save).
pub fn xa_dwc_cs_scan_checked(s: Val, off: Val, fnlen: Val, evs: Val, tgts: Val) -> Val {
    let r = xa_dwc_cs_scan_acc(evs, 0, 0, -1, None, tgts);
    if r.is_none() {
        None
    } else if al_eq(head(r), sym("rsp")) {
        xa_dwc_cs_result_rsp(tail(r))
    } else if (!al_truthy(&(head(r)))) {
        xa_dwc_cs_result(tail(r))
    } else {
        let acc = tail(r);
        let last_off = al_at(head(acc), 2);
        let pk = xa_dwc_decode(s, al_wrap((off + last_off)), al_wrap((off + fnlen)));
        let start = al_wrap((al_wrap((off + last_off)) + xa_dwc_pk_len(pk)));
        let saves = xa_dwc_cs_saves(acc, None);
        let bad = xa_dwc_cs_raw_clobbers(s, start, al_wrap((off + fnlen)), saves, 0, None);
        if al_eq(bad, sym("all")) {
            None
        } else {
            xa_dwc_cs_result(xa_dwc_cs_keep_clean(reverse(acc), bad, None))
        }
    }
}

/// True when `saves` (`(reg . slot)` list) contains the exact `(r . slot)` pair.
pub fn xa_dwc_cs_match_save_p(saves: Val, r: Val, slot: Val) -> Val {
    if saves.is_none() {
        None
    } else if ((head(head(saves)) == r) && (tail(head(saves)) == slot)) {
        true
    } else {
        xa_dwc_cs_match_save_p(tail(saves), r, slot)
    }
}

/// True when a write/lea covering `[disp, disp+w)` relative to `rbp` overlaps CFA slot `slot` (`[rbp-(slot-16), +8)`).
pub fn xa_dwc_cs_slot_hit_p(slot: Val, disp: Val, w: Val) -> Val {
    let lo = al_wrap((16 - slot));
    ((disp < al_wrap((lo + 8))) && (al_wrap((disp + w)) > lo))
}

/// True when any `(disp . w)` entry in `bad` overlaps CFA slot `slot`.
pub fn xa_dwc_cs_slot_clob_p(slot: Val, bad: Val) -> Val {
    if bad.is_none() {
        None
    } else if al_truthy(&(xa_dwc_cs_slot_hit_p(slot, head(head(bad)), tail(head(bad))))) {
        true
    } else {
        xa_dwc_cs_slot_clob_p(slot, tail(bad))
    }
}

/// Keep the longest forward prefix of raw-frame save records `fwd` whose slots are never clobbered in `bad`, returned
/// reversed (matching `xa-dwc-cs-result`).
pub fn xa_dwc_cs_keep_clean(fwd: Val, bad: Val, acc: Val) -> Val {
    if fwd.is_none() {
        acc
    } else if al_truthy(&(xa_dwc_cs_slot_clob_p(al_at(head(fwd), 1), bad))) {
        acc
    } else {
        xa_dwc_cs_keep_clean(tail(fwd), bad, cons(head(fwd), acc))
    }
}

/// True when the ModRM memory operand at `j` is SIB-indexed with base `rbp` (`mod` 1 or 2, `rm=4`, `base=5`, no REX.B).
pub fn xa_dwc_mem_rbp_sib_p(s: Val, j: Val, rex: Val, end: Val) -> Val {
    let m = al_at(s, j);
    let md = (m >> 6);
    (
        ((md == 1) || (md == 2)) &&
        (
            ((m & 7) == 4) &&
            (((rex & 1) == 0) && ((al_wrap((j + 1)) < end) && ((al_at(s, al_wrap((j + 1))) & 7) == 5)))
        )
    )
}

/// Classify the `[rbp + disp]` write/lea range of a memory ModRM at `j` of width `w`: `(disp . w)`, `'all` for an
/// indexed `rbp` SIB write, or nil when the operand does not address `rbp`.
pub fn xa_dwc_rbp_wr_modrm(s: Val, j: Val, rex: Val, end: Val, w: Val) -> Val {
    if ((w <= 0) || (j >= end) || ((al_at(s, j) >> 6) == 3)) {
        None
    } else if al_truthy(&(xa_dwc_mem_rbp_p(s, j, rex))) {
        cons(xa_dwc_mem_disp(s, j), w)
    } else if al_truthy(&(xa_dwc_mem_rbp_sib_p(s, j, rex, end))) {
        sym("all")
    } else {
        None
    }
}

/// Write width (bytes) of a 1-byte opcode `op` whose ModRM reg field is `reg` when writing to memory (or `lea`), else 0.
pub fn xa_dwc_wr_w_1b(op: Val, reg: Val) -> Val {
    if ((op < 56) && ((op & 7) <= 1)) {
        8
    } else if ((op >= 128) && (op <= 131) && (!(reg == 7))) {
        8
    } else if ((op == 134) ||
        (op == 135) ||
        (op == 136) ||
        (op == 137) ||
        (op == 140) ||
        (op == 141) ||
        (op == 143) ||
        (op == 192) ||
        (op == 193) ||
        (op == 198) ||
        (op == 199) ||
        ((op >= 208) && (op <= 211))) {
        8
    } else if (((op == 246) || (op == 247)) && ((reg == 2) || (reg == 3))) {
        8
    } else if (((op == 254) || (op == 255)) && (reg <= 1)) {
        8
    } else {
        0
    }
}

/// Write width (bytes) of a `0F xx` opcode `op` with prefix flags `fl` and ModRM reg field `reg`, else 0.
pub fn xa_dwc_wr_w_0f(op: Val, reg: Val, fl: Val) -> Val {
    if ((op == 17) ||
        (op == 19) ||
        (op == 23) ||
        (op == 41) ||
        (op == 43) ||
        (op == 127) ||
        (op == 214) ||
        (op == 231) ||
        ((op == 126) && ((fl & 4) == 0))) {
        16
    } else if (((op >= 144) && (op <= 159)) ||
        (op == 164) ||
        (op == 165) ||
        (op == 171) ||
        (op == 172) ||
        (op == 173) ||
        (op == 176) ||
        (op == 177) ||
        (op == 179) ||
        (op == 187) ||
        (op == 192) ||
        (op == 193) ||
        ((op == 186) && (reg >= 5))) {
        8
    } else {
        0
    }
}

/// Write width (bytes) of a VEX/EVEX opcode `op` in map `mp` with pp field `pp`, else 0.
pub fn xa_dwc_wr_w_vex(mp: Val, op: Val, pp: Val) -> Val {
    if ((mp == 1) &&
        ((op == 17) ||
            (op == 19) ||
            (op == 23) ||
            (op == 41) ||
            (op == 43) ||
            (op == 127) ||
            (op == 214) ||
            (op == 231) ||
            ((op == 126) && (!(pp == 2))))) {
        32
    } else if ((mp == 3) && (((op >= 20) && (op <= 23)) || (op == 25) || (op == 29) || (op == 57))) {
        16
    } else {
        0
    }
}

/// `[rbp + disp]` write/lea range `(disp . w)` or `'all` of the instruction starting at `i` (after prefixes `fl`/`rex`),
/// or nil when it does not write or take the address of an `rbp`-relative stack slot.
pub fn xa_dwc_rbp_wr_pfx(s: Val, st: Val, i: Val, end: Val, fl: Val, rex: Val) -> Val {
    if ((i >= end) || (al_wrap((i - st)) > 14)) {
        None
    } else {
        let b = al_at(s, i);
        if al_truthy(&(xa_dwc_legacy_pfx_p(b))) {
            xa_dwc_rbp_wr_pfx(s, st, al_wrap((i + 1)), end, (fl | (if (b == 102) { 1 } else { (if (b == 103) { 2 } else { (if (b == 243) { 4 } else { (if (b == 242) { 8 } else { 0 }) }) }) })), 0)
        } else if ((b >= 64) && (b <= 79)) {
            xa_dwc_rbp_wr_pfx(s, st, al_wrap((i + 1)), end, fl, b)
        } else if (b == 15) {
            xa_dwc_rbp_wr_0f(s, al_wrap((i + 1)), end, fl, rex)
        } else if ((rex == 0) && ((b == 196) || (b == 197) || (b == 98))) {
            xa_dwc_rbp_wr_vex(s, i, end, b)
        } else {
            let code = al_wrap((al_at(xa_dwc_op1_tbl(), b) - 48));
            let j = al_wrap((i + 1));
            if (((code & 1) == 0) || (j >= end)) {
                None
            } else {
                xa_dwc_rbp_wr_modrm(s, j, rex, end, xa_dwc_wr_w_1b(b, ((al_at(s, j) >> 3) & 7)))
            }
        }
    }
}

/// `[rbp + disp]` write/lea range of a `0F` instruction whose second opcode byte is at `i`.
pub fn xa_dwc_rbp_wr_0f(s: Val, i: Val, end: Val, fl: Val, rex: Val) -> Val {
    if (i >= end) {
        None
    } else {
        let op = al_at(s, i);
        if ((op == 56) || (op == 58)) {
            if (al_wrap((i + 2)) >= end) {
                None
            } else {
                let op3 = al_at(s, al_wrap((i + 1)));
                let j = al_wrap((i + 2));
                xa_dwc_rbp_wr_modrm(s, j, rex, end, if (((op == 56) && (op3 == 241)) || ((op == 58) && (op3 >= 20) && (op3 <= 23))) {
                    8
                } else {
                    0
                })
            }
        } else {
            let code = al_wrap((al_at(xa_dwc_op2_tbl(), op) - 48));
            let j = al_wrap((i + 1));
            if (((code & 1) == 0) || (j >= end)) {
                None
            } else {
                xa_dwc_rbp_wr_modrm(s, j, rex, end, xa_dwc_wr_w_0f(op, ((al_at(s, j) >> 3) & 7), fl))
            }
        }
    }
}

/// `[rbp + disp]` write/lea range of a VEX/EVEX instruction whose escape byte `b` is at `i`.
pub fn xa_dwc_rbp_wr_vex(s: Val, i: Val, end: Val, b: Val) -> Val {
    if ((b == 197) && (al_wrap((i + 3)) < end)) {
        let p = al_at(s, al_wrap((i + 1)));
        xa_dwc_rbp_wr_modrm(s, al_wrap((i + 3)), (if (p >= 128) { 64 } else { 68 }), end, xa_dwc_wr_w_vex(1, al_at(s, al_wrap((i + 2))), (p & 3)))
    } else if ((b == 196) && (al_wrap((i + 4)) < end)) {
        let p0 = al_at(s, al_wrap((i + 1)));
        let p1 = al_at(s, al_wrap((i + 2)));
        let rex = (64 | ((((p0 >> 5) & 7) ^ 7) | (if (p1 >= 128) { 8 } else { 0 })));
        xa_dwc_rbp_wr_modrm(s, al_wrap((i + 4)), rex, end, xa_dwc_wr_w_vex((p0 & 31), al_at(s, al_wrap((i + 3))), (p1 & 3)))
    } else if ((b == 98) && (al_wrap((i + 5)) < end)) {
        let p0 = al_at(s, al_wrap((i + 1)));
        let p1 = al_at(s, al_wrap((i + 2)));
        let rex = (64 | ((((p0 >> 5) & 7) ^ 7) | (if (p1 >= 128) { 8 } else { 0 })));
        xa_dwc_rbp_wr_modrm(s, al_wrap((i + 5)), rex, end, xa_dwc_wr_w_vex((p0 & 7), al_at(s, al_wrap((i + 4))), (p1 & 3)))
    } else {
        None
    }
}

/// Scan `[i, end)` after the candidate raw-frame prologue saves and collect every `[rbp + disp]` write/lea `(disp . w)`
/// (or `'all` on an indexed `rbp` write), exempting identical saves inside a shrink-wrapped duplicate prologue (`dup`).
pub fn xa_dwc_cs_raw_clobbers(s: Val, i: Val, end: Val, saves: Val, dup: Val, acc: Val) -> Val {
    if (i >= end) {
        acc
    } else {
        let pk = xa_dwc_decode(s, i, end);
        if (pk == 0) {
            sym("all")
        } else {
            let len_2 = xa_dwc_pk_len(pk);
            let k = xa_dwc_pk_kind(pk);
            let a = xa_dwc_pk_arg(pk);
            let ni = al_wrap((i + len_2));
            let dup_save = if (dup == 4) {
                if (k == 23) {
                    xa_dwc_cs_match_save_p(saves, (a & 31), al_wrap((16 + (a >> 5))))
                } else {
                    None
                }
            } else {
                None
            };
            let ndup = (if al_truthy(&(dup_save)) { 4 } else { (if ((k == 1) && (a == 5)) { 1 } else { (if ((dup == 1) && (k == 5)) { 2 } else { (if ((dup == 2) && (k == 1) && (a == 16)) { 3 } else { (if (((dup == 2) || (dup == 3)) && (k == 3)) { 4 } else { 0 }) }) }) }) });
            if al_truthy(&(dup_save)) {
                xa_dwc_cs_raw_clobbers(s, ni, end, saves, 4, acc)
            } else {
                let wr = xa_dwc_rbp_wr_pfx(s, i, i, end, 0, 0);
                if al_eq(wr, sym("all")) {
                    sym("all")
                } else if wr.is_none() {
                    xa_dwc_cs_raw_clobbers(s, ni, end, saves, ndup, acc)
                } else {
                    xa_dwc_cs_raw_clobbers(s, ni, end, saves, ndup, cons(wr, acc))
                }
            }
        }
    }
}

/// True when xa-dwc-cs-scan-acc would take event kind `k` (arg `a`) into the frame setup at `phase` (1..3): a branch
/// target there enters the prologue midway (no rules), while one on the first body instruction keeps completed saves.
pub fn xa_dwc_cs_consumes_p(phase: Val, k: Val, a: Val, sp: Val, acc: Val) -> Val {
    if ((phase == 1) && (k == 5)) {
        true
    } else {
        if ((phase == 2) && (k == 1) && (a == 16)) {
            true
        } else {
            al_or(
                if (phase >= 2) {
                    if (phase <= 3) {
                        al_or((if (k == 1) { xa_dwc_cs_reg_p(a) } else { None }), || ((k == 3) && acc.is_none()))
                    } else {
                        None
                    }
                } else {
                    None
                },
                || if (phase == 6) {
                    if (k == 1) {
                        if al_truthy(&(xa_dwc_cs_reg_p(a))) {
                            (!(al_truthy(&(xa_dwc_cs_has_reg_p(acc, a)))))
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
    }
}

/// True when the reversed save records `acc` already hold register `r` (a second store is not a prologue save).
pub fn xa_dwc_cs_has_reg_p(acc: Val, r: Val) -> Val {
    if acc.is_none() {
        None
    } else if (al_at(head(acc), 0) == r) {
        true
    } else {
        xa_dwc_cs_has_reg_p(tail(acc), r)
    }
}

/// True when the reversed save records `acc` already use CFA slot `slot` (overlapping saves are not a prologue).
pub fn xa_dwc_cs_has_slot_p(acc: Val, slot: Val) -> Val {
    if acc.is_none() {
        None
    } else if (al_at(head(acc), 1) == slot) {
        true
    } else {
        xa_dwc_cs_has_slot_p(tail(acc), slot)
    }
}

/// True when an internal branch target equals offset `p`.
pub fn xa_dwc_cs_target_in_p(tgts: Val, p: Val) -> Val {
    if tgts.is_none() {
        None
    } else if (head(tgts) == p) {
        true
    } else {
        xa_dwc_cs_target_in_p(tail(tgts), p)
    }
}

/// `(saves . completing-offset)` from the reversed `#(reg slot offset)` pushes, or nil when there are none.
pub fn xa_dwc_cs_result(acc: Val) -> Val {
    if acc.is_none() {
        None
    } else {
        cons(xa_dwc_cs_saves(acc, None), al_at(head(acc), 2))
    }
}

/// `(saves . push-offsets)` for frameless rsp-based push/pop frames (each push marked kind 26 for per-register rules).
pub fn xa_dwc_cs_result_rsp(acc: Val) -> Val {
    if acc.is_none() {
        None
    } else {
        cons(xa_dwc_cs_saves(acc, None), xa_dwc_cs_offs(acc, None))
    }
}

/// Ascending offset list of the reversed `#(reg slot offset)` pushes.
pub fn xa_dwc_cs_offs(acc: Val, out: Val) -> Val {
    if acc.is_none() {
        out
    } else {
        xa_dwc_cs_offs(tail(acc), cons(al_at(head(acc), 2), out))
    }
}

/// `(dwarf-reg . slot)` of the pushes (DWARF numbers equal hardware numbers for rbx and r12-r15).
pub fn xa_dwc_cs_saves(acc: Val, out: Val) -> Val {
    if acc.is_none() {
        out
    } else {
        xa_dwc_cs_saves(tail(acc), cons(cons(al_at(head(acc), 0), al_at(head(acc), 1)), out))
    }
}

/// Re-kind every push at an offset in ascending list `ps` as kind 26 (per-register rsp-frame callee-saved push).
pub fn xa_dwc_cs_mark_rsp(evs: Val, ps: Val, acc: Val) -> Val {
    if (evs.is_none() || ps.is_none()) {
        xa_dwc_rev_onto(acc, evs)
    } else if (head(head(evs)) == head(ps)) {
        let pk = tail(head(evs));
        xa_dwc_cs_mark_rsp(tail(evs), tail(ps), cons(cons(head(ps), xa_dwc_pk(xa_dwc_pk_len(pk), 26, xa_dwc_pk_arg(pk))), acc))
    } else {
        xa_dwc_cs_mark_rsp(tail(evs), ps, cons(head(evs), acc))
    }
}

/// Events with the push (or raw-frame store) at offset `p` re-kinded 21 (or 25), or each offset in list `p` re-kinded 26.
pub fn xa_dwc_cs_mark(evs: Val, p: Val, acc: Val) -> Val {
    if pairp(p) {
        xa_dwc_cs_mark_rsp(evs, p, acc)
    } else if evs.is_none() {
        reverse(acc)
    } else if (head(head(evs)) == p) {
        let pk = tail(head(evs));
        let k2 = (if (xa_dwc_pk_kind(pk) == 23) { 25 } else { 21 });
        xa_dwc_rev_onto(cons(cons(p, xa_dwc_pk(xa_dwc_pk_len(pk), k2, xa_dwc_pk_arg(pk))), acc), tail(evs))
    } else {
        xa_dwc_cs_mark(tail(evs), p, cons(head(evs), acc))
    }
}

/// Push the ULEB128 encoding of a non-negative integer onto a reversed byte list.
pub fn xa_dwc_uleb(v: Val, acc: Val) -> Val {
    let lo = (v & 127);
    let hi = (v >> 7);
    if (hi == 0) {
        cons(lo, acc)
    } else {
        xa_dwc_uleb(hi, cons((lo | 128), acc))
    }
}

/// Push a little-endian unsigned integer of `n` bytes onto a reversed byte list.
pub fn xa_dwc_uint(v: Val, n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_dwc_uint((v >> 8), al_wrap((n - 1)), cons((v & 255), acc))
    }
}

/// Visible CFA rule of a state: 0 when the CFA is unknown, else `reg | off << 3 | (sv-rule + 1) << 24 | csm << 44`,
/// where reg is 6 (rbp) or 7 (rsp), the rbp rule is its save slot, 0 (same value) or -1 (undefined), and `csm` is
/// the 6-bit saved callee-saved register mask.
pub fn xa_dwc_rule(st0: Val) -> Val {
    let st = xa_dwc_st_strip(st0);
    let sp = xa_dwc_st_sp(st);
    let fp = xa_dwc_st_fp(st);
    let sv = xa_dwc_st_sv(st);
    let svr = (if ((sv > 0) && (!((sv & 7) == 0))) { -1 } else { sv });
    let csm = al_wrap((xa_dwc_st_csm(st) << 44));
    if (fp >= 0) {
        al_wrap((al_wrap((al_wrap((6 + al_wrap((fp << 3)))) + al_wrap((al_wrap((svr + 1)) << 24)))) + csm))
    } else if (sp >= 0) {
        al_wrap((al_wrap((al_wrap((7 + al_wrap((sp << 3)))) + al_wrap((al_wrap((svr + 1)) << 24)))) + csm))
    } else {
        0
    }
}

/// 6-bit callee-saved register bitmask of rule `r`.
pub fn xa_dwc_rule_csm(r: Val) -> Val {
    ((r >> 44) & 63)
}

/// True when rule `r` has any callee-saved register in its save slot.
pub fn xa_dwc_rule_cs_p(r: Val) -> Val {
    (!(xa_dwc_rule_csm(r) == 0))
}

/// Frame-pointer rule field of rule `r` (save slot + 1).
pub fn xa_dwc_rule_sv(r: Val) -> Val {
    ((r >> 24) & 524287)
}

/// Push the rules of the callee-saved registers `cs` (`(dwarf-reg . slot)`): in their slots, or restored.
pub fn xa_dwc_emit_cs(cs: Val, on: Val, acc: Val) -> Val {
    if cs.is_none() {
        acc
    } else {
        xa_dwc_emit_cs(tail(cs), on, if al_truthy(&(on)) {
            xa_dwc_uleb(al_wrap(al_div(tail(head(cs)), 8)), cons((128 | head(head(cs))), acc))
        } else {
            cons((192 | head(head(cs))), acc)
        })
    }
}

/// Emit per-register `DW_CFA_offset` / `DW_CFA_restore` transitions between masks `pm` and `cm`.
pub fn xa_dwc_emit_cs_diff_x64(cs: Val, pm: Val, cm: Val, acc: Val) -> Val {
    if cs.is_none() {
        acc
    } else {
        let e = head(cs);
        let r = head(e);
        let b = xa_dwc_cs_bit(r);
        let on0 = (!((pm & b) == 0));
        let on1 = (!((cm & b) == 0));
        xa_dwc_emit_cs_diff_x64(tail(cs), pm, cm, (if al_eq(on0, on1) { acc } else { (if al_truthy(&(on1)) { xa_dwc_uleb(al_wrap(al_div(tail(e), 8)), cons((128 | r), acc)) } else { cons((192 | r), acc) }) }))
    }
}

pub fn xa_dwc_emit_cs_diff(cs: Val, pm: Val, cm: Val, a64: Val, acc: Val) -> Val {
    if (cs.is_none() || (pm == cm)) {
        acc
    } else if al_truthy(&(a64)) {
        let on0 = (!(pm == 0));
        let on1 = (!(cm == 0));
        if al_eq(on0, on1) {
            acc
        } else {
            xa_dwc_emit_cs(cs, on1, acc)
        }
    } else {
        xa_dwc_emit_cs_diff_x64(cs, pm, cm, acc)
    }
}

/// Rule of the CIE's initial instructions: CFA = rsp + 8 (x86-64) or sp + 0 (AArch64), frame pointer unchanged.
pub fn xa_dwc_rule_entry(a64: Val) -> Val {
    xa_dwc_rule((if al_truthy(&(a64)) { xa_dwc_st_entry_a64() } else { xa_dwc_st_entry() }))
}

/// AArch64 function-entry state: CFA = sp (the return address is in x30), caller's x29 still in x29.
pub fn xa_dwc_st_entry_a64() -> Val {
    xa_dwc_st(0, -1, 0)
}

/// Push the AArch64 rule of DWARF register `r` for save slot `slot` (0 = same value, -1 = undefined).
pub fn xa_dwc_emit_a64_reg(r: Val, slot: Val, acc: Val) -> Val {
    if (slot > 0) {
        xa_dwc_uleb(al_wrap(al_div(slot, 8)), cons((128 | r), acc))
    } else if (slot == 0) {
        cons((192 | r), acc)
    } else {
        cons(r, cons(7, acc))
    }
}

/// Push the AArch64 rules of the frame record for x29 save slot `svr`: x29 there and x30 eight bytes above it.
pub fn xa_dwc_emit_a64_pair(svr: Val, acc: Val) -> Val {
    xa_dwc_emit_a64_reg(30, (if (svr > 0) { al_wrap((svr - 8)) } else { svr }), xa_dwc_emit_a64_reg(29, svr, acc))
}

/// Push the rbp rule `svr` (save slot, 0 = same value, -1 = undefined).
pub fn xa_dwc_emit_rbp(svr: Val, acc: Val) -> Val {
    if (svr > 0) {
        xa_dwc_uleb(al_wrap(al_div(svr, 8)), cons(134, acc))
    } else if (svr == 0) {
        cons(198, acc)
    } else {
        cons(6, cons(7, acc))
    }
}

/// Push the call-frame instructions that change rule `prev` into rule `cur` (AArch64 when `a64`: the CFA register is
/// x29 or sp, and the frame-record rules cover x29 and the return-address register x30), including the rules of the
/// function's callee-saved registers `cs` when their saved state changes. An unknown CFA also restores them, so a
/// `prev` of 0 always means that none are described.
pub fn xa_dwc_emit_rule(prev: Val, cur: Val, acc: Val, a64: Val, cs: Val) -> Val {
    if (cur == 0) {
        if (prev == 0) {
            acc
        } else if al_truthy(&(xa_dwc_rule_cs_p(prev))) {
            xa_dwc_emit_cs_diff(cs, xa_dwc_rule_csm(prev), 0, a64, cons((if al_truthy(&(a64)) { 30 } else { 16 }), cons(7, acc)))
        } else {
            cons((if al_truthy(&(a64)) { 30 } else { 16 }), cons(7, acc))
        }
    } else {
        let a1 = (if ((prev == 0) && (!al_truthy(&(a64)))) { cons(1, cons(144, acc)) } else { acc });
        let cfa_same = ((!(prev == 0)) && ((prev & 16777215) == (cur & 16777215)));
        let reg = (if al_truthy(&(a64)) { (if ((cur & 7) == 6) { 29 } else { 31 }) } else { (cur & 7) });
        let a2 = if al_truthy(&(cfa_same)) {
            a1
        } else {
            xa_dwc_uleb(((cur >> 3) & 2097151), xa_dwc_uleb(reg, cons(12, a1)))
        };
        let svr = al_wrap((xa_dwc_rule_sv(cur) - 1));
        let a3 = (if ((!(prev == 0)) && (xa_dwc_rule_sv(prev) == xa_dwc_rule_sv(cur))) { a2 } else { (if al_truthy(&(a64)) { xa_dwc_emit_a64_pair(svr, a2) } else { xa_dwc_emit_rbp(svr, a2) }) });
        let pm = (if (prev == 0) { 0 } else { xa_dwc_rule_csm(prev) });
        xa_dwc_emit_cs_diff(cs, pm, xa_dwc_rule_csm(cur), a64, a3)
    }
}

/// Push a `DW_CFA_advance_loc*` moving the location forward by `d` code-alignment units (bytes on x86-64, 4-byte
/// instructions on AArch64).
pub fn xa_dwc_emit_advance(d: Val, acc: Val) -> Val {
    if (d <= 0) {
        acc
    } else if (d < 64) {
        cons((64 | d), acc)
    } else if (d < 256) {
        cons(d, cons(2, acc))
    } else if (d < 65536) {
        xa_dwc_uint(d, 2, cons(3, acc))
    } else {
        xa_dwc_uint(d, 4, cons(4, acc))
    }
}

/// Reversed call-frame instructions of one function at offset `off` of `s`, or nil when it cannot be described.
/// Seed kinds: 0 ordinary entry, 1 continuation label inside an established frame, 2 outermost (the process entry:
/// there is no return address, so unwinding stops here).
pub fn xa_dwc_fn_ops(s: Val, off: Val, fnlen: Val, seed_kind: Val, a64: Val) -> Val {
    if (seed_kind == 2) {
        vec![(if al_truthy(&(a64)) { 30 } else { 16 }), 7]
    } else if (seed_kind == 1) {
        xa_dwc_fn_rows(s, off, fnlen, xa_dwc_st_frame(), a64)
    } else {
        xa_dwc_fn_rows(s, off, fnlen, (if al_truthy(&(a64)) { xa_dwc_st_entry_a64() } else { xa_dwc_st_entry() }), a64)
    }
}

/// Byte string of a reversed byte list (head = last byte).
pub fn xa_dwc_bytes(rev: Val) -> Val {
    if rev.is_none() {
        ""
    } else {
        bytes_concat(xa_dwc_bytes_loop(rev, None))
    }
}

/// Turn a reversed list of byte values into the forward list of their one-byte strings.
pub fn xa_dwc_bytes_loop(rev: Val, acc: Val) -> Val {
    if rev.is_none() {
        acc
    } else {
        xa_dwc_bytes_loop(tail(rev), cons(bytes_byte(head(rev)), acc))
    }
}

/// Push `DW_CFA_nop` padding so a record of `n` bytes grows to a multiple of 8.
pub fn xa_dwc_pad8(n: Val, acc: Val) -> Val {
    if ((n & 7) == 0) {
        acc
    } else {
        xa_dwc_pad8(al_wrap((n + 1)), cons(0, acc))
    }
}

/// The CIE: version 1, empty augmentation, data alignment -8; x86-64: code alignment 1, return address column 16,
/// initial rule CFA = rsp + 8 with the return address at CFA - 8; AArch64: code alignment 4, return address column
/// 30 (x30), initial rule CFA = sp with x30 unchanged (24 bytes with the padding).
pub fn xa_dwc_cie(a64: Val) -> Val {
    let body = reverse(
        if al_truthy(&(a64)) {
            vec![255, 255, 255, 255, 1, 0, 4, 120, 30, 12, 31, 0, 8, 30]
        } else {
            vec![255, 255, 255, 255, 1, 0, 1, 120, 16, 12, 7, 8, 144, 1]
        }
    );
    let n = al_wrap((4 + body.len()));
    let padded = xa_dwc_pad8(n, body);
    let total = al_wrap((n + al_wrap((padded.len() - body.len()))));
    xa_dwc_bytes(append(padded, xa_dwc_uint(al_wrap((total - 4)), 4, None)))
}

/// One FDE (CIE pointer 0) covering `flen` bytes at address `addr` with reversed instructions `ops`.
pub fn xa_dwc_fde(addr: Val, flen: Val, ops: Val) -> Val {
    let n = al_wrap((24 + ops.len()));
    let pad = (al_wrap((8 - (n & 7))) & 7);
    let hdr = xa_dwc_uint(flen, 8, xa_dwc_uint(addr, 8, xa_dwc_uint(0, 4, xa_dwc_uint(al_wrap((al_wrap((n + pad)) - 4)), 4, None))));
    xa_dwc_bytes(xa_dwc_pad8(n, append(ops, hdr)))
}

/// Build the FDEs of `funcs` (each `(off len seed-kind)`, `off` into `s`, address `base + off`); returns
/// `#(fde-bytes count failed relocs)` where relocs lists `(field-offset . code-offset)` for every initial-location
/// field, measured from the start of the FDE list (the CIE precedes it).
pub fn xa_dwc_frames_loop(s: Val, base: Val, funcs: Val, pos: Val, acc: Val, rel: Val, nf: Val, nbad: Val, a64: Val) -> Val {
    if funcs.is_none() {
        vec![(if acc.is_none() { "" } else { bytes_concat(reverse(acc)) }), nf, nbad, reverse(rel)]
    } else {
        let f = head(funcs);
        let off = nth(0, f);
        let flen = nth(1, f);
        let ops = (if (flen <= 0) { None } else { xa_dwc_fn_ops(s, off, flen, nth(2, f), a64) });
        if ops.is_none() {
            xa_dwc_frames_loop(s, base, tail(funcs), pos, acc, rel, nf, (if (flen <= 0) { nbad } else { al_wrap((nbad + 1)) }), a64)
        } else {
            let fde = xa_dwc_fde(al_wrap((base + off)), flen, ops);
            xa_dwc_frames_loop(s, base, tail(funcs), al_wrap((pos + fde.len())), cons(fde, acc), cons(cons(al_wrap((pos + 8)), off), rel), al_wrap((nf + 1)), nbad, a64)
        }
    }
}

/// Assemble `.debug_frame` for `funcs` over the code string `s` mapped at address `base` (AArch64 code when `a64`):
/// the CIE followed by one FDE per describable function. Returns `#(section fde-count failed-count loc-relocs)` with
/// relocation field offsets relative to the section start.
pub fn xa_dwc_debug_frame(s: Val, base: Val, funcs: Val, a64: Val) -> Val {
    let cie = xa_dwc_cie(a64);
    let r = xa_dwc_frames_loop(s, base, funcs, cie.len(), None, None, 0, 0, a64);
    vec![bytes_concat(vec![cie, al_at(r, 0)]), al_at(r, 1), al_at(r, 2), al_at(r, 3)]
}

