// [Alien pure view (rust) | 247 fns, 0 structs | 0 effectful]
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Verifies a signed 32-bit relocation fits in `i32`, formatting the label name only on overflow to keep the hot path allocation-free.
// local
fn xa_chk_i32_lbl(n: i64, lbl: Val) -> Val {
    if ((n >= -2147483648) && (n <= 2147483647)) {
        n
    } else {
        panic!("{}", concat("32-bit immediate/disp/rel out of range: ", xa_gas_lbl(lbl)));
    }
}

/// Compute the encoded byte length of ModR/M + optional SIB (rsp/r12) + disp0/8/32 tail.
pub fn xa_mem_tail_len(base: i64, disp: i64) -> i64 {
    let bl = (base & 7);
    let sib = (if (bl == 4) { 1 } else { 0 });
    if ((disp == 0) && (!(bl == 5))) {
        al_wrap((1 + sib))
    } else if ((disp >= -128) && (disp <= 127)) {
        al_wrap((2 + sib))
    } else {
        al_wrap((5 + sib))
    }
}

/// Extract the optional 5th-element displacement from an indexed SIB IR instruction (default 0).
pub fn xa_idx_disp(ins: Vec<Val>) -> i64 {
    let t4 = tail(tail(tail(tail(ins))));
    if pairp(t4) {
        head(t4)
    } else {
        0
    }
}

/// Compute ModR/M + SIB + disp0/8/32 tail length for indexed SIB instructions (handling rbp/r13 disp0).
pub fn xa_idx_disp_tail_len(base: i64, disp: i64) -> i64 {
    let bl = (base & 7);
    if ((disp == 0) && (!(bl == 5))) {
        2
    } else if ((disp >= -128) && (disp <= 127)) {
        3
    } else {
        6
    }
}

/// Compute bytes (0..7) needed to align an offset or vaddr up to an 8-byte boundary.
pub fn xa_align8_pad(n: i64) -> i64 {
    (al_wrap((0 - n)) & 7)
}

/// Compute bytes (0..15) needed to align an offset or vaddr up to a 16-byte boundary.
pub fn xa_align16_pad(n: i64) -> i64 {
    (al_wrap((0 - n)) & 15)
}

/// Compute bytes (0..31) needed to align an offset up to a 32-byte boundary.
pub fn xa_align32_pad(n: i64) -> i64 {
    (al_wrap((0 - n)) & 31)
}

/// Compute bytes (0..63) needed to align an offset up to a 64-byte L1I/op-cache line boundary.
pub fn xa_align64_pad(n: i64) -> i64 {
    (al_wrap((0 - n)) & 63)
}

/// Padding of an `align32` (191) or `align64` (267): explicit byte count `(op n)` from a relaxer, else pad of pos.
pub fn xa_align_op_pad(ins: Val, pos: i64, mask: i64) -> i64 {
    if pairp(tail(ins)) {
        nth(1, ins)
    } else {
        (al_wrap((0 - pos)) & mask)
    }
}

/// Return exact encoded x86-64 machine-code byte length of any IR instruction (must match xa-enc-inst-raw).
pub fn xa_inst_size(ins: Val, pos: Val) -> Val {
    match head(ins) {
        0 => {
            0
        }
        2 | 14 | 261 => {
            al_wrap((2 + xa_mem_tail_len(nth(2, ins), nth(3, ins))))
        }
        3 | 39 => {
            al_wrap((2 + xa_mem_tail_len(nth(1, ins), nth(2, ins))))
        }
        135 => {
            al_wrap(((if ((nth(1, ins) >= 8) || (nth(2, ins) >= 8)) { 2 } else { 1 }) + xa_mem_tail_len(nth(2, ins), nth(3, ins))))
        }
        136 => {
            al_wrap(((if ((nth(3, ins) >= 8) || (nth(1, ins) >= 8)) { 2 } else { 1 }) + xa_mem_tail_len(nth(1, ins), nth(2, ins))))
        }
        137 => {
            if (nth(1, ins) >= 8) {
                4
            } else {
                3
            }
        }
        183 | 263 => {
            4
        }
        138 => {
            if (nth(1, ins) >= 8) {
                3
            } else {
                2
            }
        }
        207 => {
            3
        }
        4 => {
            xa_movri_size(nth(1, ins), nth(2, ins))
        }
        5 => {
            6
        }
        6 | 8 | 52 | 53 | 54 | 68 | 75 | 228 | 231 | 233 | 234 | 243 => {
            2
        }
        7 | 9 | 69 | 79 | 80 | 92 | 93 => {
            5
        }
        10 | 11 | 12 | 31 | 32 | 33 => {
            xa_aluri_size(nth(1, ins), nth(2, ins))
        }
        266 => {
            xa_add32ri_size(nth(1, ins), nth(2, ins))
        }
        13 => {
            xa_testri_size(nth(1, ins), nth(2, ins))
        }
        15 | 16 | 17 => {
            7
        }
        18 | 19 => {
            al_wrap((1 + xa_reg_hi(nth(1, ins))))
        }
        20 => {
            xa_pushi_size(nth(1, ins))
        }
        21 | 227 | 229 | 230 | 232 | 237 => {
            1
        }
        34 | 35 | 36 => {
            xa_shiftri_size(nth(2, ins))
        }
        37 | 76 | 78 | 139 | 235 | 236 => {
            4
        }
        189 => {
            5
        }
        38 | 143 | 245 => {
            al_wrap((3 + xa_mem_tail_len(nth(2, ins), nth(3, ins))))
        }
        40 | 246 => {
            al_wrap((3 + xa_idx_disp_tail_len(nth(2, ins), xa_idx_disp(ins))))
        }
        41 | 43 | 45 | 188 | 190 | 248 => {
            al_wrap((2 + xa_idx_disp_tail_len(nth(1, ins), xa_idx_disp(ins))))
        }
        42 | 44 | 187 | 247 => {
            al_wrap((2 + xa_idx_disp_tail_len(nth(2, ins), xa_idx_disp(ins))))
        }
        196 | 197 | 210 | 211 => {
            xa_xidx_size(ins)
        }
        215 | 216 | 225 => {
            5
        }
        226 => {
            6
        }
        217 | 218 | 219 | 222 | 224 | 221 | 223 => {
            if ((nth(1, ins) >= 8) || (nth(2, ins) >= 8)) {
                5
            } else {
                4
            }
        }
        220 => {
            if (nth(1, ins) >= 8) {
                6
            } else {
                5
            }
        }
        46 | 47 => {
            8
        }
        48 => {
            (nth(1, ins)).len()
        }
        49 => {
            nth(1, ins)
        }
        50 => {
            xa_align8_pad(pos)
        }
        51 => {
            xa_align16_pad(pos)
        }
        191 => {
            xa_align_op_pad(ins, pos, 31)
        }
        267 => {
            xa_align_op_pad(ins, pos, 63)
        }
        59 | 60 => {
            al_wrap((2 + xa_reg_hi(nth(1, ins))))
        }
        70 | 71 => {
            9
        }
        72 | 74 => {
            al_wrap((4 + xa_mem_tail_len(nth(1, ins), nth(2, ins))))
        }
        73 => {
            al_wrap((3 + xa_mem_tail_len(nth(1, ins), nth(2, ins))))
        }
        77 => {
            xa_imm8_or32_size(nth(3, ins))
        }
        82 | 83 | 84 | 85 | 86 | 87 | 88 | 89 | 90 | 91 | 94 | 99 | 100 | 101 | 102 | 116 | 117 | 118 | 119 | 168 => {
            if ((nth(1, ins) >= 8) || (nth(2, ins) >= 8)) {
                5
            } else {
                4
            }
        }
        81 | 95 | 97 | 114 => {
            let tl = xa_mem_tail_len(nth(2, ins), nth(3, ins));
            if ((nth(1, ins) >= 8) || (nth(2, ins) >= 8)) {
                al_wrap((4 + tl))
            } else {
                al_wrap((3 + tl))
            }
        }
        96 | 98 | 115 | 151 => {
            let tl = xa_mem_tail_len(nth(1, ins), nth(2, ins));
            if ((nth(1, ins) >= 8) || (nth(3, ins) >= 8)) {
                al_wrap((4 + tl))
            } else {
                al_wrap((3 + tl))
            }
        }
        103 => {
            2
        }
        104 | 105 | 186 => {
            3
        }
        106 | 111 | 121 | 126 | 127 | 134 => {
            al_wrap((4 + xa_mem_tail_len(nth(2, ins), nth(3, ins))))
        }
        107 | 122 | 128 => {
            al_wrap((4 + xa_mem_tail_len(nth(1, ins), nth(2, ins))))
        }
        108 | 109 | 110 | 113 | 123 | 124 | 125 | 129 | 130 | 131 | 132 | 133 | 161 | 162 => {
            5
        }
        112 | 253 | 254 | 255 | 257 | 258 | 264 | 270 => {
            6
        }
        265 => {
            7
        }
        120 => {
            al_wrap((2 + xa_idx_disp_tail_len(nth(2, ins), xa_idx_disp(ins))))
        }
        140 => {
            if (nth(2, ins) >= 4) {
                4
            } else {
                3
            }
        }
        141 => {
            if (nth(1, ins) >= 4) {
                4
            } else {
                3
            }
        }
        142 => {
            al_wrap((6 + xa_mem_tail_len(nth(1, ins), nth(2, ins))))
        }
        144 => {
            al_wrap(((if ((nth(1, ins) >= 8) || (nth(3, ins) >= 8)) { 3 } else { 2 }) + xa_mem_tail_len(nth(1, ins), nth(2, ins))))
        }
        145 => {
            if (nth(1, ins) == 32) {
                3
            } else {
                4
            }
        }
        148 => {
            al_wrap((2 + xa_idx_disp_tail_len(nth(2, ins), nth(5, ins))))
        }
        150 => {
            13
        }
        152 | 153 | 154 | 158 | 159 | 160 | 179 | 181 | 184 | 185 | 192 | 193 | 194 | 195 | 199 | 201 | 203 | 204 | 205 | 206 | 208 | 209 | 240 | 241 | 242 => {
            if ((nth(1, ins) >= 8) || (nth(2, ins) >= 8)) {
                5
            } else {
                4
            }
        }
        180 => {
            if (nth(1, ins) >= 8) {
                9
            } else {
                8
            }
        }
        164 | 165 | 166 | 167 | 172 | 173 | 174 | 175 | 176 | 177 | 178 | 212 | 213 | 214 | 249 | 250 | 251 | 252 | 256 | 259 | 260 | 268 | 269 | 271 | 272 => {
            5
        }
        169 | 170 | 198 | 200 | 202 => {
            if ((nth(1, ins) >= 8) || (nth(2, ins) >= 8)) {
                4
            } else {
                3
            }
        }
        171 => {
            al_wrap((4 + xa_mem_tail_len(nth(2, ins), nth(3, ins))))
        }
        155 | 156 | 239 => {
            if ((nth(1, ins) >= 8) || (nth(2, ins) >= 8)) {
                6
            } else {
                5
            }
        }
        157 | 262 => {
            if ((nth(1, ins) >= 8) || (nth(2, ins) >= 8)) {
                7
            } else {
                6
            }
        }
        163 => {
            if ((nth(1, ins) >= 8) || (nth(2, ins) >= 8)) {
                3
            } else {
                2
            }
        }
        238 => {
            if (nth(1, ins) >= 8) {
                3
            } else {
                2
            }
        }
        1 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 29 | 30 | 55 | 56 | 57 | 58 | 61 | 62 | 63 | 64 | 65 | 66 | 67 | 182 | 244 => {
            3
        }
        _ => {
            xa_x64_mir_unknown_err(head(ins))
        }
    }
}

/// Return encoded byte size of push imm (2 bytes for i8, 5 bytes for i32).
pub fn xa_pushi_size(imm: Val) -> Val {
    if al_truthy(&(xa_i8_fits(imm))) {
        2
    } else {
        5
    }
}

/// Return exact byte size of mov-ri: 5/6 (u32 zero-ext), 7 (sign-ext i32), or 10 (full movabs i64).
pub fn xa_movri_size(dst: Val, imm: Val) -> Val {
    if al_truthy(&(xa_u32_fits(imm))) {
        al_wrap((5 + xa_reg_hi(dst)))
    } else if al_truthy(&(xa_i32_fits(imm))) {
        7
    } else {
        10
    }
}

/// Return exact byte size of test-ri: compact 8-bit test for 0..127, else 7-byte REX.W test imm32.
pub fn xa_testri_size(dst: Val, imm: Val) -> Val {
    if ((imm >= 0) && (imm <= 127)) {
        xa_testri8_size(dst)
    } else {
        7
    }
}

/// Return exact byte size of compact 8-bit test r8, imm8 (2 for al, 3 for cl/dl/bl, 4 with REX).
pub fn xa_testri8_size(dst: Val) -> Val {
    if (dst == 0) {
        2
    } else if (dst <= 3) {
        3
    } else {
        4
    }
}

/// Size immediate encodings with ModR/M and either a sign-extended byte or a full imm32.
pub fn xa_imm8_or32_size(imm: Val) -> Val {
    if al_truthy(&(xa_i8_fits(imm))) {
        4
    } else {
        7
    }
}

/// Wide immediates targeting RAX can use the accumulator opcode without a ModR/M byte.
pub fn xa_aluri_size(dst: Val, imm: Val) -> Val {
    if al_truthy(&(xa_i8_fits(imm))) {
        4
    } else if (dst == 0) {
        6
    } else {
        7
    }
}

/// x86 has an implicit-one immediate shift encoding that omits the count byte.
pub fn xa_shiftri_size(cnt: Val) -> Val {
    if (cnt == 1) {
        3
    } else {
        4
    }
}

/// Map register-register ALU/compare/test IR opcodes to their primary x86-64 opcode byte.
pub fn xa_alu_rr_opcode(op: Val) -> Val {
    match op {
        23 => {
            1
        }
        25 => {
            9
        }
        29 => {
            17
        }
        30 => {
            25
        }
        26 => {
            33
        }
        24 => {
            41
        }
        27 => {
            49
        }
        22 => {
            57
        }
        28 => {
            133
        }
        _ => {
            137
        }
    }
}

/// Map register-immediate ALU IR opcodes to their ModR/M /reg opcode extension (0..7).
pub fn xa_alu_ri_ext(op: Val) -> Val {
    match op {
        11 => {
            0
        }
        32 => {
            1
        }
        31 => {
            4
        }
        12 => {
            5
        }
        33 => {
            6
        }
        _ => {
            7
        }
    }
}

/// Map unary/wide-mul/div IR opcodes (61..66) to their 0xF7 ModR/M /reg extension (2..7).
pub fn xa_unary_ext(op: Val) -> Val {
    match op {
        62 => {
            2
        }
        61 => {
            3
        }
        63 => {
            4
        }
        64 => {
            5
        }
        65 => {
            6
        }
        _ => {
            7
        }
    }
}

/// Map shift IR opcodes (shl/shr/sar) to their 0xC1/0xD3 ModR/M /reg extension (4/5/7).
pub fn xa_shift_ext(op: Val) -> Val {
    match op {
        34 => {
            4
        }
        35 => {
            5
        }
        _ => {
            7
        }
    }
}

/// Linearly looks up a key in a small `(key . val)` alist (returning `nil` if absent) so small functions avoid hash-map allocation.
pub fn xa_alist_get_val(k: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let e = head(xs);
        if (head(e) == k) {
            tail(e)
        } else {
            xa_alist_get_val(k, tail(xs))
        }
    }
}

/// Looks up a label in a polymorphic table (`nil`, small alist, or hash map), returning its bound value or `nil`.
pub fn xa_lbl_get_val(lbl: Val, tbl: Val) -> Val {
    if tbl.is_none() {
        None
    } else if pairp(tbl) {
        xa_alist_get_val(lbl, tbl)
    } else {
        tbl.get(lbl)
    }
}

/// Resolve a label's virtual address from the symbol table or abort on an undefined label.
pub fn xa_lookup_label(lbl: Val, tbl: Val) -> Val {
    let dst = xa_lbl_get_val(lbl, tbl);
    if dst.is_none() {
        panic!("{}", concat("Unknown x86 label: ", xa_gas_lbl(lbl)));
    } else {
        dst
    }
}

/// Represent cnt zero-padding bytes compactly as a negative integer run-length chunk.
pub fn xa_push_zeros_raw(cnt: Val, acc: Val) -> Val {
    if (cnt <= 0) {
        acc
    } else {
        cons(al_wrap((0 - cnt)), acc)
    }
}

/// Push a non-empty raw byte string directly onto the packed machine-code chunk list.
pub fn xa_push_ascii_raw(s: Val, acc: Val) -> Val {
    if (s.len() == 0) {
        acc
    } else {
        cons(s, acc)
    }
}

/// Pack a REX.W register-register encoding directly, without dispatching each REX and ModR/M field separately.
pub fn xa_enc_rr_word(opc: i64, dst: i64, src: i64) -> i64 {
    (216172782126366792 | ((if (src >= 8) { 4 } else { 0 }) | ((if (dst >= 8) { 1 } else { 0 }) | (al_wrap((opc << 8)) | (al_wrap(((src & 7) << 19)) | al_wrap(((dst & 7) << 16)))))))
}

/// Encode 64-bit register-to-register mov (REX.W 0x89 ModRM) into a packed 3-byte chunk.
pub fn xa_enc_movrr_raw(dst: Val, src: Val, acc: Val) -> Val {
    cons(xa_enc_rr_word(137, dst, src), acc)
}

/// Encodes low opcodes (moves, branches, ALU and indexed memory ops) into packed byte chunks.
// local
fn xa_enc_inst_raw_low(ins: Val, vaddr: Val, lbls: Val, acc: Val) -> Val {
    let op = head(ins);
    match op {
        0 => {
            acc
        }
        1 => {
            xa_enc_movrr_raw(nth(1, ins), nth(2, ins), acc)
        }
        2 => {
            xa_enc_memop_raw(1, 139, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        3 => {
            xa_enc_memop_raw(1, 137, nth(3, ins), nth(1, ins), nth(2, ins), acc)
        }
        4 => {
            xa_enc_movri_raw(nth(1, ins), nth(2, ins), acc)
        }
        5 => {
            xa_enc_jcc_raw(nth(1, ins), nth(2, ins), vaddr, lbls, acc)
        }
        6 => {
            xa_enc_jccs_raw(nth(1, ins), nth(2, ins), vaddr, lbls, acc)
        }
        7 => {
            xa_enc_rel5_raw(233, nth(1, ins), vaddr, lbls, acc)
        }
        8 => {
            xa_enc_jmps_raw_to(nth(1, ins), vaddr, lbls, acc)
        }
        9 => {
            xa_enc_rel5_raw(232, nth(1, ins), vaddr, lbls, acc)
        }
        10 | 11 | 12 | 31 | 32 | 33 => {
            xa_enc_aluri_raw(op, nth(1, ins), nth(2, ins), acc)
        }
        13 => {
            xa_enc_testri_raw(nth(1, ins), nth(2, ins), acc)
        }
        14 => {
            xa_enc_memop_raw(1, 141, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        15 => {
            xa_enc_ripop_raw(141, nth(1, ins), nth(2, ins), vaddr, lbls, acc)
        }
        16 => {
            xa_enc_ripop_raw(139, nth(1, ins), nth(2, ins), vaddr, lbls, acc)
        }
        17 => {
            xa_enc_ripop_raw(137, nth(2, ins), nth(1, ins), vaddr, lbls, acc)
        }
        18 => {
            xa_enc_pushpop_raw(80, nth(1, ins), acc)
        }
        19 => {
            xa_enc_pushpop_raw(88, nth(1, ins), acc)
        }
        20 => {
            xa_enc_pushi_raw(nth(1, ins), acc)
        }
        21 => {
            cons(xa_pk1(195), acc)
        }
        22 | 23 | 24 | 25 | 26 | 27 | 28 | 29 | 30 => {
            xa_enc_alurr_raw(ins, op, acc)
        }
        34 | 35 | 36 => {
            xa_enc_shiftr_raw(op, nth(1, ins), nth(2, ins), acc)
        }
        37 => {
            xa_enc_imulrr_raw(nth(1, ins), nth(2, ins), acc)
        }
        38 => {
            xa_enc_movx_rm_raw(182, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        39 => {
            xa_enc_memop_raw(0, 136, nth(3, ins), nth(1, ins), nth(2, ins), acc)
        }
        40 => {
            xa_enc_movzx_idx_disp_raw(182, nth(1, ins), nth(2, ins), nth(3, ins), xa_idx_disp(ins), acc)
        }
        41 => {
            xa_enc_idxop_disp_raw(0, 136, nth(3, ins), nth(1, ins), nth(2, ins), 0, xa_idx_disp(ins), acc)
        }
        42 => {
            xa_enc_idxop_disp_raw(0, 139, nth(1, ins), nth(2, ins), nth(3, ins), 2, xa_idx_disp(ins), acc)
        }
        43 => {
            xa_enc_idxop_disp_raw(0, 137, nth(3, ins), nth(1, ins), nth(2, ins), 2, xa_idx_disp(ins), acc)
        }
        44 => {
            xa_enc_idxop_disp_raw(1, 139, nth(1, ins), nth(2, ins), nth(3, ins), 3, xa_idx_disp(ins), acc)
        }
        45 => {
            xa_enc_idxop_disp_raw(1, 137, nth(3, ins), nth(1, ins), nth(2, ins), 3, xa_idx_disp(ins), acc)
        }
        46 => {
            xa_push_u64_raw(nth(1, ins), acc)
        }
        47 => {
            xa_push_u64_raw(xa_lookup_label(nth(1, ins), lbls), acc)
        }
        48 => {
            xa_push_ascii_raw(nth(1, ins), acc)
        }
        49 => {
            xa_push_zeros_raw(nth(1, ins), acc)
        }
        50 => {
            xa_push_zeros_raw(xa_align8_pad(vaddr), acc)
        }
        51 => {
            xa_push_nops_raw(xa_align16_pad(vaddr), acc)
        }
        52 => {
            cons(xa_pk2(72, 153), acc)
        }
        53 => {
            cons(xa_pk2(15, 5), acc)
        }
        54 => {
            cons(xa_pk2(243, 164), acc)
        }
        55 => {
            cons(xa_pk3(243, 72, 165), acc)
        }
        56 => {
            xa_enc_movrr32_raw(nth(1, ins), nth(2, ins), acc)
        }
        57 => {
            xa_enc_shiftcl_raw(4, nth(1, ins), acc)
        }
        58 => {
            xa_enc_shiftcl_raw(5, nth(1, ins), acc)
        }
        59 => {
            xa_enc_regff_raw(2, nth(1, ins), acc)
        }
        60 => {
            xa_enc_regff_raw(4, nth(1, ins), acc)
        }
        67 => {
            xa_enc_shiftcl_raw(7, nth(1, ins), acc)
        }
        68 => {
            cons(xa_pk2(15, 49), acc)
        }
        69 => {
            xa_enc_popcnt_raw(nth(1, ins), nth(2, ins), acc)
        }
        70 => {
            xa_enc_gsop_raw(139, nth(1, ins), nth(2, ins), acc)
        }
        71 => {
            xa_enc_gsop_raw(137, nth(2, ins), nth(1, ins), acc)
        }
        72 => {
            xa_enc_lock0f_raw(193, nth(3, ins), nth(1, ins), nth(2, ins), acc)
        }
        73 => {
            xa_enc_lockxchg_raw(nth(3, ins), nth(1, ins), nth(2, ins), acc)
        }
        74 => {
            xa_enc_lock0f_raw(177, nth(3, ins), nth(1, ins), nth(2, ins), acc)
        }
        75 => {
            cons(xa_pk2(243, 144), acc)
        }
        76 => {
            xa_enc_cmovcc_raw(nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        77 => {
            xa_enc_imulrri_raw(nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        78 => {
            xa_enc_bsf_raw(nth(1, ins), nth(2, ins), acc)
        }
        79 => {
            xa_enc_pfx_rexw_xr_raw(102, 110, nth(1, ins), nth(2, ins), acc)
        }
        61 | 62 | 63 | 64 | 65 | 66 => {
            xa_enc_unary_raw(op, nth(1, ins), acc)
        }
        _ => {
            xa_x64_mir_unknown_err(op)
        }
    }
}

/// Encodes mid opcodes (GS, locks, SSE2 scalar, VEX and indexed ops) into packed byte chunks.
// local
fn xa_enc_inst_raw_mid(ins: Val, vaddr: Val, lbls: Val, acc: Val) -> Val {
    let op = head(ins);
    match op {
        80 => {
            xa_enc_pfx_rexw_xr_raw(102, 126, nth(2, ins), nth(1, ins), acc)
        }
        81 => {
            xa_enc_movdquxm_raw(nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        82 | 83 | 85 | 91 | 99 | 100 | 101 | 102 => {
            xa_enc_xx_raw(102, {
                match op {
                    82 => {
                        116
                    }
                    83 => {
                        235
                    }
                    85 => {
                        108
                    }
                    91 => {
                        46
                    }
                    99 => {
                        88
                    }
                    100 => {
                        89
                    }
                    101 => {
                        20
                    }
                    _ => {
                        21
                    }
                }
            }, nth(1, ins), nth(2, ins), acc)
        }
        84 => {
            xa_enc_pmovmskb_raw(nth(1, ins), nth(2, ins), acc)
        }
        86 | 87 | 88 | 89 | 90 | 94 | 117 => {
            xa_enc_xx_raw(242, {
                match op {
                    86 => {
                        88
                    }
                    87 => {
                        92
                    }
                    88 => {
                        89
                    }
                    89 => {
                        94
                    }
                    90 => {
                        81
                    }
                    94 => {
                        16
                    }
                    _ => {
                        90
                    }
                }
            }, nth(1, ins), nth(2, ins), acc)
        }
        92 => {
            xa_enc_pfx_rexw_xr_raw(242, 42, nth(1, ins), nth(2, ins), acc)
        }
        93 => {
            xa_enc_cvttsd2si_raw(nth(1, ins), nth(2, ins), acc)
        }
        95 | 97 | 114 => {
            xa_enc_pfx_xmem_raw({
                match op {
                    95 => {
                        242
                    }
                    97 => {
                        102
                    }
                    _ => {
                        243
                    }
                }
            }, 16, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        96 | 98 | 115 => {
            xa_enc_pfx_xmem_raw({
                match op {
                    96 => {
                        242
                    }
                    98 => {
                        102
                    }
                    _ => {
                        243
                    }
                }
            }, 17, nth(3, ins), nth(1, ins), nth(2, ins), acc)
        }
        103 => {
            cons(xa_pk2(15, 162), acc)
        }
        104 => {
            cons(xa_pk3(15, 1, 208), acc)
        }
        105 => {
            cons(xa_pk3(197, 248, 119), acc)
        }
        106 => {
            xa_enc_vex_ymem_raw(1, 16, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        107 => {
            xa_enc_vex_ymem_raw(1, 17, nth(3, ins), nth(1, ins), nth(2, ins), acc)
        }
        108 | 109 | 113 => {
            xa_enc_vex_yyy_raw(1, 0, {
                match op {
                    108 => {
                        88
                    }
                    109 => {
                        89
                    }
                    _ => {
                        239
                    }
                }
            }, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        110 => {
            xa_enc_vex_rrr_pp_raw(2, 1, 1, (if (nth(4, ins) == 0) { 0 } else { 1 }), 184, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        111 => {
            xa_enc_vex_ymem_raw(2, 25, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        112 => {
            xa_enc_vextractf128_raw(nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        116 | 118 | 119 => {
            xa_enc_xx_raw(243, {
                match op {
                    116 => {
                        90
                    }
                    118 => {
                        88
                    }
                    _ => {
                        89
                    }
                }
            }, nth(1, ins), nth(2, ins), acc)
        }
        120 => {
            xa_enc_idxop_disp_raw(1, 99, nth(1, ins), nth(2, ins), nth(3, ins), 2, xa_idx_disp(ins), acc)
        }
        121 => {
            xa_enc_vex_ymem_pp_raw(1, 0, 16, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        122 => {
            xa_enc_vex_ymem_pp_raw(1, 0, 17, nth(3, ins), nth(1, ins), nth(2, ins), acc)
        }
        123 => {
            xa_enc_vex_yyy_pp_raw(1, 0, 0, 88, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        124 => {
            xa_enc_vex_yyy_pp_raw(1, 0, 0, 89, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        125 => {
            xa_enc_vex_rrr_pp_raw(2, 1, 0, (if (nth(4, ins) == 0) { 0 } else { 1 }), 184, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        126 => {
            xa_enc_vex_ymem_pp_raw(2, 1, 24, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        127 => {
            xa_enc_vex_ymem_pp_raw(1, 2, 111, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        128 => {
            xa_enc_vex_ymem_pp_raw(1, 2, 127, nth(3, ins), nth(1, ins), nth(2, ins), acc)
        }
        129 => {
            xa_enc_vex_yyy_pp_raw(1, 1, 0, 254, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        _ => {
            xa_x64_mir_unknown_err(op)
        }
    }
}

/// Encodes high opcodes (32-bit, AVX, SHA-NI and GS-base ops) into packed byte chunks.
// local
fn xa_enc_inst_raw_high(ins: Val, vaddr: Val, lbls: Val, acc: Val) -> Val {
    let op = head(ins);
    match op {
        135 => {
            xa_enc_memop32_raw(139, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        261 => {
            xa_enc_memop_raw(1, 99, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        263 => {
            let b = nth(1, ins);
            let k = nth(2, ins);
            cons(
                xa_pk4(xa_rex(1, xa_reg_hi(k), 0, xa_reg_hi(b)), 15, 163, xa_modrm(3, xa_reg_lo(k), xa_reg_lo(b))),
                acc
            )
        }
        266 => {
            xa_enc_add32ri_raw(nth(1, ins), nth(2, ins), acc)
        }
        136 => {
            xa_enc_memop32_raw(137, nth(3, ins), nth(1, ins), nth(2, ins), acc)
        }
        137 => {
            xa_enc_ror32_raw(nth(1, ins), nth(2, ins), acc)
        }
        183 => {
            xa_enc_ror64_raw(nth(1, ins), nth(2, ins), acc)
        }
        182 => {
            panic!("{}", "xa-enc-inst-raw: op 182 is the Win64 page-probe pseudo-op, valid only in a Win64 object");
        }
        138 => {
            xa_enc_bswap32_raw(nth(1, ins), acc)
        }
        207 => {
            xa_enc_bswap64_raw(nth(1, ins), acc)
        }
        139 => {
            xa_enc_bsr_raw(nth(1, ins), nth(2, ins), acc)
        }
        134 => {
            xa_enc_vex_ymem_pp_raw(1, 0, 90, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        130 => {
            xa_enc_vex_yyy_pp_raw(2, 1, 0, 64, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        131 => {
            xa_enc_vex_yyy_pp_raw(1, 1, 0, 116, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        132 => {
            xa_enc_vex_yy_pp_raw(1, 1, 215, nth(1, ins), nth(2, ins), acc)
        }
        133 => {
            xa_enc_vex_yy_pp_raw(2, 1, 120, nth(1, ins), nth(2, ins), acc)
        }
        140 => {
            xa_enc_setcc_raw(nth(1, ins), nth(2, ins), acc)
        }
        141 => {
            xa_enc_movzx_rb_raw(nth(1, ins), acc)
        }
        142 => {
            xa_enc_mov_mi64_raw(nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        143 => {
            xa_enc_movx_rm_raw(191, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        144 => {
            xa_enc_mov_mr16_raw(nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        145 => {
            xa_enc_movsx_rr_raw(nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        148 => {
            xa_enc_idxop_disp_raw(1, 141, nth(1, ins), nth(2, ins), nth(3, ins), nth(4, ins), nth(5, ins), acc)
        }
        150 => {
            xa_enc_mov_gsi64_raw(nth(1, ins), nth(2, ins), acc)
        }
        151 => {
            xa_enc_pfx_xmem_raw(243, 127, nth(3, ins), nth(1, ins), nth(2, ins), acc)
        }
        152 | 153 | 154 | 168 | 179 | 181 | 192 | 193 | 194 | 195 | 199 | 201 | 203 | 204 | 205 | 206 | 208 | 209 => {
            xa_enc_xx_raw(102, {
                match op {
                    152 => {
                        111
                    }
                    153 => {
                        109
                    }
                    154 => {
                        254
                    }
                    168 => {
                        239
                    }
                    179 => {
                        252
                    }
                    181 => {
                        100
                    }
                    192 => {
                        212
                    }
                    193 => {
                        251
                    }
                    194 => {
                        92
                    }
                    195 => {
                        219
                    }
                    199 => {
                        250
                    }
                    201 => {
                        93
                    }
                    203 => {
                        95
                    }
                    204 => {
                        102
                    }
                    205 => {
                        244
                    }
                    206 => {
                        98
                    }
                    208 => {
                        94
                    }
                    _ => {
                        81
                    }
                }
            }, nth(1, ins), nth(2, ins), acc)
        }
        169 | 170 | 198 | 200 | 202 => {
            xa_enc_0f_xx_raw({
                match op {
                    169 => {
                        88
                    }
                    170 => {
                        89
                    }
                    198 => {
                        92
                    }
                    200 => {
                        93
                    }
                    _ => {
                        95
                    }
                }
            }, nth(1, ins), nth(2, ins), acc)
        }
        158 | 159 | 160 | 240 | 241 | 242 => {
            xa_enc_0f38_xx_raw({
                match op {
                    158 => {
                        203
                    }
                    159 => {
                        204
                    }
                    160 => {
                        205
                    }
                    240 => {
                        200
                    }
                    241 => {
                        201
                    }
                    _ => {
                        202
                    }
                }
            }, nth(1, ins), nth(2, ins), acc)
        }
        155 => {
            xa_enc_xxi_raw(102, 112, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        156 => {
            xa_enc_pfx_0f38_xx_raw(102, 0, nth(1, ins), nth(2, ins), acc)
        }
        157 => {
            xa_enc_pfx_0f3a_xxi_raw(102, 15, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        262 => {
            xa_enc_pfx_0f3a_xxi_raw(102, 11, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        239 => {
            xa_enc_0f3a_xxi_raw(204, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        243 => {
            cons(xa_pk2(243, 170), acc)
        }
        244 => {
            cons(xa_pk3(243, 72, 171), acc)
        }
        245 => {
            xa_enc_movx_rm_raw(183, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        246 => {
            xa_enc_movzx_idx_disp_raw(183, nth(1, ins), nth(2, ins), nth(3, ins), xa_idx_disp(ins), acc)
        }
        247 => {
            xa_enc_idxop_disp_raw(0, 139, nth(1, ins), nth(2, ins), nth(3, ins), 0, xa_idx_disp(ins), acc)
        }
        248 => {
            xa_enc_idxop_disp_raw(0, 137, nth(3, ins), nth(1, ins), nth(2, ins), 0, xa_idx_disp(ins), acc)
        }
        161 => {
            xa_enc_vex_rrr_pp_raw(2, 1, 1, 0, 185, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        162 => {
            xa_enc_vex_rrr_pp_raw(2, 1, 0, 0, 185, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        163 => {
            xa_enc_xorrr32_raw(nth(1, ins), nth(2, ins), acc)
        }
        164 => {
            xa_enc_vex_yy_pp_raw(1, 1, 40, nth(1, ins), nth(2, ins), acc)
        }
        165 => {
            xa_enc_vex_yy_pp_raw(2, 1, 25, nth(1, ins), nth(2, ins), acc)
        }
        166 => {
            xa_enc_vex_yy_pp_raw(2, 1, 24, nth(1, ins), nth(2, ins), acc)
        }
        167 => {
            xa_enc_vex_yy_pp_raw(1, 0, 90, nth(1, ins), nth(2, ins), acc)
        }
        171 => {
            xa_enc_vex_ymem_pp_raw(2, 1, 37, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        172 => {
            xa_enc_vex_yyy_pp_raw(1, 1, 0, 212, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        173 => {
            xa_enc_vex_yy_pp_raw(2, 1, 37, nth(1, ins), nth(2, ins), acc)
        }
        174 => {
            xa_enc_vex_yyy_pp_raw(1, 1, 0, 235, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        175 => {
            xa_enc_vex_yyy_raw(2, 1, 168, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        176 => {
            xa_enc_vex_yyy_pp_raw(2, 1, 0, 168, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        177 => {
            xa_enc_gsbase_raw(1, nth(1, ins), acc)
        }
        178 => {
            xa_enc_gsbase_raw(3, nth(1, ins), acc)
        }
        180 => {
            xa_enc_movdqu_xrip_raw(nth(1, ins), nth(2, ins), vaddr, lbls, acc)
        }
        184 => {
            xa_enc_xx_raw(242, 93, nth(1, ins), nth(2, ins), acc)
        }
        185 => {
            xa_enc_xx_raw(242, 95, nth(1, ins), nth(2, ins), acc)
        }
        212 => {
            xa_enc_vex_yyy_raw(1, 0, 92, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        213 => {
            xa_enc_vex_yyy_raw(1, 0, 94, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        214 => {
            xa_enc_vex_yy_pp_raw(1, 1, 81, nth(1, ins), nth(2, ins), acc)
        }
        186 => {
            xa_enc_fence_raw(nth(1, ins), acc)
        }
        187 => {
            xa_enc_idxop_disp_raw(1, 139, nth(1, ins), nth(2, ins), nth(3, ins), 0, xa_idx_disp(ins), acc)
        }
        188 => {
            xa_enc_idxop_disp_raw(1, 137, nth(3, ins), nth(1, ins), nth(2, ins), 0, xa_idx_disp(ins), acc)
        }
        196 => {
            xa_enc_pfx_xidx_raw(242, 16, nth(1, ins), nth(2, ins), nth(3, ins), nth(5, ins), nth(4, ins), acc)
        }
        197 => {
            xa_enc_pfx_xidx_raw(243, 16, nth(1, ins), nth(2, ins), nth(3, ins), nth(5, ins), nth(4, ins), acc)
        }
        210 | 211 => {
            xa_enc_vsib_raw(ins, acc)
        }
        215 | 216 | 217 | 218 | 219 | 220 | 221 | 222 | 223 | 224 | 225 | 226 => {
            xa_enc_fpx_raw(op, ins, acc)
        }
        227 | 229 | 230 | 232 | 237 => {
            cons(
                xa_pk1(
                    {
                        match op {
                            227 => {
                                236
                            }
                            229 => {
                                237
                            }
                            230 => {
                                238
                            }
                            232 => {
                                239
                            }
                            _ => {
                                244
                            }
                        }
                    }
                ),
                acc
            )
        }
        228 | 231 | 233 | 234 => {
            cons(
                {
                    match op {
                        228 => {
                            xa_pk2(102, 237)
                        }
                        231 => {
                            xa_pk2(102, 239)
                        }
                        233 => {
                            xa_pk2(15, 50)
                        }
                        _ => {
                            xa_pk2(15, 48)
                        }
                    }
                },
                acc
            )
        }
        235 => {
            let r = xa_chk_reg16(nth(1, ins), "rdrand");
            cons(xa_pk4((72 | xa_reg_hi(r)), 15, 199, (240 | (r & 7))), acc)
        }
        236 => {
            let r = xa_chk_reg16(nth(1, ins), "rdseed");
            cons(xa_pk4((72 | xa_reg_hi(r)), 15, 199, (248 | (r & 7))), acc)
        }
        238 => {
            xa_enc_div32_raw(nth(1, ins), acc)
        }
        189 => {
            xa_enc_tzcnt_raw(nth(1, ins), nth(2, ins), acc)
        }
        191 => {
            xa_push_nops_raw(xa_align_op_pad(ins, vaddr, 31), acc)
        }
        267 => {
            xa_push_nops_raw(xa_align_op_pad(ins, vaddr, 63), acc)
        }
        190 => {
            xa_enc_idxop_disp_raw(1, xa_alu_rr_opcode(nth(5, ins)), nth(3, ins), nth(1, ins), nth(2, ins), 0, nth(4, ins), acc)
        }
        _ => {
            xa_x64_mir_unknown_err(op)
        }
    }
}

/// Encode x86-64 hardware fence opcode 186: 0=lfence (0F AE E8), 1=sfence (0F AE F8), 2=mfence (0F AE F0).
/// Note: x86-64 sfence orders stores only (not a full release fence on loads); mfence is the full fence.
pub fn xa_enc_fence_raw(k: Val, acc: Val) -> Val {
    if (k == 0) {
        cons(xa_pk3(15, 174, 232), acc)
    } else if (k == 1) {
        cons(xa_pk3(15, 174, 248), acc)
    } else if (k == 2) {
        cons(xa_pk3(15, 174, 240), acc)
    } else {
        panic!("{}", concat("xa-enc-fence-raw: invalid fence kind (expected 0=lfence, 1=sfence, 2=mfence): ", k.to_string()));
    }
}

/// Direct x86-64/SSE/AVX2/SHA-NI binary encoder emitting packed byte chunks.
pub fn xa_enc_inst_raw(ins: Val, vaddr: Val, lbls: Val, acc: Val) -> Val {
    let op = head(ins);
    if (op < 80) {
        xa_enc_inst_raw_low(ins, vaddr, lbls, acc)
    } else if (op < 130) {
        xa_enc_inst_raw_mid(ins, vaddr, lbls, acc)
    } else if (((op >= 249) && (op <= 260)) || (op == 264) || (op == 265) || ((op >= 268) && (op <= 272))) {
        xa_enc_avx2_int_raw(op, ins, acc)
    } else {
        xa_enc_inst_raw_high(ins, vaddr, lbls, acc)
    }
}

/// Validate a 1-bit AVX2 128-bit lane selector immediate (0 or 1).
// local
fn xa_chk_u1(n: Val, what: Val) -> Val {
    if (numberp(n) && (!f64p(n)) && ((n == 0) || (n == 1))) {
        n
    } else {
        panic!("{}", concat("Invalid 0..1 lane immediate in ", what, ": ", n.to_string()));
    }
}

/// Encode first-class 256-bit AVX/AVX2/AVX-512VL+DQ & VEX.128 vmovq opcodes 249..260, 264..265, 268..272.
pub fn xa_enc_avx2_int_raw(op: Val, ins: Val, acc: Val) -> Val {
    let d = xa_chk_reg16(nth(1, ins), "avx2-int");
    let s = xa_chk_reg16(nth(2, ins), "avx2-int");
    match op {
        249 | 250 | 251 | 252 | 268 | 269 => {
            xa_enc_vex_yyy_pp_raw(1, 1, 0, {
                match op {
                    249 => {
                        251
                    }
                    250 => {
                        219
                    }
                    251 => {
                        244
                    }
                    268 => {
                        100
                    }
                    269 => {
                        102
                    }
                    _ => {
                        108
                    }
                }
            }, d, s, xa_chk_reg16(nth(3, ins), "avx2-int"), acc)
        }
        253 | 254 => {
            let b1 = xa_vex_b1(0, xa_reg_hi(s), 1);
            let b2 = xa_vex_b2_pp(0, d, 1, 1);
            let mrm = xa_modrm(3, (if (op == 253) { 2 } else { 6 }), xa_reg_lo(s));
            let ib = xa_chk_u8(nth(3, ins), "vpsrlq/vpsllq");
            cons(xa_pk6(196, b1, b2, 115, mrm, ib), acc)
        }
        255 => {
            let b1 = xa_vex_b1(xa_reg_hi(d), xa_reg_hi(s), 1);
            let b2 = xa_vex_b2_pp(0, 0, 1, 1);
            let mrm = xa_modrm(3, xa_reg_lo(d), xa_reg_lo(s));
            let ib = xa_chk_u8(nth(3, ins), "vpshufd");
            cons(xa_pk6(196, b1, b2, 112, mrm, ib), acc)
        }
        256 => {
            xa_enc_vex_yy_pp_raw(2, 1, 89, d, s, acc)
        }
        257 => {
            let s2 = xa_chk_reg16(nth(3, ins), "vinserti128");
            let ib = xa_chk_u1(nth(4, ins), "vinserti128");
            let b1 = xa_vex_b1(xa_reg_hi(d), xa_reg_hi(s2), 3);
            let b2 = xa_vex_b2_pp(0, s, 1, 1);
            let mrm = xa_modrm(3, xa_reg_lo(d), xa_reg_lo(s2));
            cons(xa_pk6(196, b1, b2, 56, mrm, ib), acc)
        }
        258 => {
            let ib = xa_chk_u1(nth(3, ins), "vextracti128");
            let b1 = xa_vex_b1(xa_reg_hi(s), xa_reg_hi(d), 3);
            let b2 = xa_vex_b2_pp(0, 0, 1, 1);
            let mrm = xa_modrm(3, xa_reg_lo(s), xa_reg_lo(d));
            cons(xa_pk6(196, b1, b2, 57, mrm, ib), acc)
        }
        259 => {
            xa_enc_vex_rrr_pp_raw(1, 1, 1, 0, 110, d, 0, s, acc)
        }
        260 => {
            xa_enc_vex_rrr_pp_raw(1, 1, 1, 0, 126, s, 0, d, acc)
        }
        264 => {
            let s2 = xa_chk_reg16(nth(3, ins), "vpmullq");
            let b1 = (82 | (al_wrap((al_wrap((1 - xa_reg_hi(d))) << 7)) | al_wrap((al_wrap((1 - xa_reg_hi(s2))) << 5))));
            cons(
                xa_pk6(
                    98,
                    b1,
                    (133 | al_wrap((al_wrap((15 - s)) << 3))),
                    40,
                    64,
                    xa_modrm(3, xa_reg_lo(d), xa_reg_lo(s2))
                ),
                acc
            )
        }
        265 => {
            let ib = xa_chk_u8(nth(3, ins), "vprolq");
            let b1 = (209 | al_wrap((al_wrap((1 - xa_reg_hi(s))) << 5)));
            cons(
                xa_pk1(ib),
                cons(
                    xa_pk6(98, b1, (133 | al_wrap((al_wrap((15 - d)) << 3))), 40, 114, xa_modrm(3, 1, xa_reg_lo(s))),
                    acc
                )
            )
        }
        270 => {
            let s2 = xa_chk_reg16(nth(3, ins), "vcmppd");
            let ib = nth(4, ins);
            if (numberp(ib) && (!f64p(ib)) && (ib >= 0) && (ib <= 31)) {
                cons(
                    xa_pk6(
                        196,
                        xa_vex_b1(xa_reg_hi(d), xa_reg_hi(s2), 1),
                        xa_vex_b2_pp(0, s, 1, 1),
                        194,
                        xa_modrm(3, xa_reg_lo(d), xa_reg_lo(s2)),
                        ib
                    ),
                    acc
                )
            } else {
                panic!("{}", concat("vcmppd: predicate imm8 out of range 0..31: ", ib.to_string()));
            }
        }
        271 | 272 => {
            xa_enc_vex_yy_pp_raw(1, (if (op == 271) { 0 } else { 1 }), 80, d, s, acc)
        }
        _ => {
            xa_x64_mir_unknown_err(op)
        }
    }
}

/// Render first-class 256-bit AVX/AVX2/AVX-512VL+DQ & VEX.128 vmovq opcodes 249..260, 264..265, 268..272 in Intel-syntax GAS.
pub fn xa_gas_avx2_int(op: Val, ins: Val) -> Val {
    let d = xa_chk_reg16(nth(1, ins), "avx2-int");
    let s = xa_chk_reg16(nth(2, ins), "avx2-int");
    match op {
        249 | 250 | 251 | 252 | 264 | 268 | 269 => {
            xa_gas_yyy(
                {
                    match op {
                        249 => {
                            "  vpsubq "
                        }
                        250 => {
                            "  vpand "
                        }
                        251 => {
                            "  vpmuludq "
                        }
                        264 => {
                            "  vpmullq "
                        }
                        268 => {
                            "  vpcmpgtb "
                        }
                        269 => {
                            "  vpcmpgtd "
                        }
                        _ => {
                            "  vpunpcklqdq "
                        }
                    }
                },
                d,
                s,
                xa_chk_reg16(nth(3, ins), "avx2-int")
            )
        }
        253 | 254 | 255 | 265 => {
            xa_cat5(
                {
                    match op {
                        253 => {
                            "  vpsrlq "
                        }
                        254 => {
                            "  vpsllq "
                        }
                        265 => {
                            "  vprolq "
                        }
                        _ => {
                            "  vpshufd "
                        }
                    }
                },
                xa_ymm_name(d),
                ", ",
                xa_ymm_name(s),
                xa_cat3(", ", (xa_chk_u8(nth(3, ins), "avx2-int")).to_string(), "\n")
            )
        }
        256 => {
            xa_cat5("  vpbroadcastq ", xa_ymm_name(d), ", ", xa_xmm_name(s), "\n")
        }
        257 => {
            xa_cat5(
                "  vinserti128 ",
                xa_ymm_name(d),
                ", ",
                xa_ymm_name(s),
                xa_cat5(
                    ", ",
                    xa_xmm_name(xa_chk_reg16(nth(3, ins), "vinserti128")),
                    ", ",
                    (xa_chk_u1(nth(4, ins), "vinserti128")).to_string(),
                    "\n"
                )
            )
        }
        258 => {
            xa_cat5(
                "  vextracti128 ",
                xa_xmm_name(d),
                ", ",
                xa_ymm_name(s),
                xa_cat3(", ", (xa_chk_u1(nth(3, ins), "vextracti128")).to_string(), "\n")
            )
        }
        259 => {
            xa_cat5("  vmovq ", xa_xmm_name(d), ", ", xa_reg_name(s), "\n")
        }
        260 => {
            xa_cat5("  vmovq ", xa_reg_name(d), ", ", xa_xmm_name(s), "\n")
        }
        270 => {
            let ib = nth(4, ins);
            if (numberp(ib) && (!f64p(ib)) && (ib >= 0) && (ib <= 31)) {
                xa_cat5(
                    "  vcmppd ",
                    xa_ymm_name(d),
                    ", ",
                    xa_ymm_name(s),
                    xa_cat5(", ", xa_ymm_name(xa_chk_reg16(nth(3, ins), "vcmppd")), ", ", ib.to_string(), "\n")
                )
            } else {
                panic!("{}", concat("vcmppd: predicate imm8 out of range 0..31: ", ib.to_string()));
            }
        }
        271 | 272 => {
            xa_cat5(
                (if (op == 271) { "  vmovmskps " } else { "  vmovmskpd " }),
                xa_reg32_name(d),
                ", ",
                xa_ymm_name(s),
                "\n"
            )
        }
        _ => {
            xa_x64_mir_unknown_err(op)
        }
    }
}

/// Encode rdgsbase (ext=1: F3 REX.W 0F AE /1) or wrgsbase (ext=3: F3 REX.W 0F AE /3) for 64-bit GPR r.
pub fn xa_enc_gsbase_raw(ext: Val, r: Val, acc: Val) -> Val {
    cons(xa_pk5(243, xa_rex_b(xa_reg_hi(r)), 15, 174, xa_modrm(3, ext, xa_reg_lo(r))), acc)
}

/// Encode a 2-byte short unconditional jump (0xEB rel8), failing closed if target exceeds i8.
pub fn xa_enc_jmps_raw_to(lbl: Val, vaddr: Val, lbls: Val, acc: Val) -> Val {
    let dst = xa_lookup_label(lbl, lbls);
    let nxt = al_wrap((vaddr + 2));
    let rel = al_wrap((dst - nxt));
    if xa_i8_fits(rel).is_none() {
        panic!("{}", concat("Short jmp out of range: ", xa_gas_lbl(lbl)));
    } else {
        cons(xa_pk2(235, rel), acc)
    }
}

/// Encode a 2-byte short conditional jump (0x70+cc rel8), failing closed if target exceeds i8.
pub fn xa_enc_jccs_raw(cc: Val, lbl: Val, vaddr: Val, lbls: Val, acc: Val) -> Val {
    let ccnum = xa_cc_code(cc);
    let dst = xa_lookup_label(lbl, lbls);
    let nxt = al_wrap((vaddr + 2));
    let rel = al_wrap((dst - nxt));
    if xa_i8_fits(rel).is_none() {
        panic!("{}", concat("Short jcc out of range: ", xa_gas_lbl(lbl)));
    } else {
        let opc = al_wrap((112 + ccnum));
        cons(xa_pk2(opc, rel), acc)
    }
}

/// Encodes a 5-byte PC-relative `jmp`/`call` (`opc` + checked `rel32` from `vaddr+5`) using a pre-resolved target address.
pub fn xa_enc_rel5_dst(opc: Val, lbl: Val, dst: Val, vaddr: Val, acc: Val) -> Val {
    let nxt = al_wrap((vaddr + 5));
    let rel = xa_chk_i32_lbl(al_wrap((dst - nxt)), lbl);
    cons((360287970189639680 | (opc | al_wrap(((rel & 4294967295) << 8)))), acc)
}

/// Encode a 5-byte rel32 direct jmp (0xE9) or call (0xE8) relative to the next instruction vaddr.
pub fn xa_enc_rel5_raw(opc: Val, lbl: Val, vaddr: Val, lbls: Val, acc: Val) -> Val {
    xa_enc_rel5_dst(opc, lbl, xa_lookup_label(lbl, lbls), vaddr, acc)
}

/// Encodes a 6-byte near `jcc` (`0F 80+cc` + checked `rel32` from `vaddr+6`) using a pre-resolved target address.
pub fn xa_enc_jcc_dst(cc: Val, lbl: Val, dst: Val, vaddr: Val, acc: Val) -> Val {
    let ccnum = xa_cc_code(cc);
    let nxt = al_wrap((vaddr + 6));
    let rel = xa_chk_i32_lbl(al_wrap((dst - nxt)), lbl);
    cons(
        (432345564227567631 | (al_wrap((al_wrap((128 + ccnum)) << 8)) | al_wrap(((rel & 4294967295) << 16)))),
        acc
    )
}

/// Encode a 6-byte near conditional jump (0x0F 0x80+cc rel32) relative to the next instruction vaddr.
pub fn xa_enc_jcc_raw(cc: Val, lbl: Val, vaddr: Val, lbls: Val, acc: Val) -> Val {
    xa_enc_jcc_dst(cc, lbl, xa_lookup_label(lbl, lbls), vaddr, acc)
}

/// Encode a 32-bit zero-extending mov r32, r32 (REX 0x89 ModRM).
pub fn xa_enc_movrr32_raw(dst: Val, src: Val, acc: Val) -> Val {
    let rex = xa_rex(0, xa_reg_hi(src), 0, xa_reg_hi(dst));
    let mrm = xa_modrm(3, xa_reg_lo(src), xa_reg_lo(dst));
    cons(xa_pk3(rex, 137, mrm), acc)
}

/// Emit a 32-bit XOR with only the REX bits needed to address extended registers.
pub fn xa_enc_xorrr32_raw(dst: Val, src: Val, acc: Val) -> Val {
    let r = xa_reg_hi(src);
    let b = xa_reg_hi(dst);
    let mrm = xa_modrm(3, xa_reg_lo(src), xa_reg_lo(dst));
    if ((r | b) == 0) {
        cons(xa_pk2(49, mrm), acc)
    } else {
        cons(xa_pk3(xa_rex(0, r, 0, b), 49, mrm), acc)
    }
}

/// Assert that a register number lies in 0..15 (exact integer, never f64) before emitting REX/ModRM bits.
pub fn xa_chk_reg16(r: Val, what: Val) -> Val {
    if (numberp(r) && (!f64p(r)) && (r >= 0) && (r <= 15)) {
        r
    } else {
        panic!("{}", concat(what, ": register out of range 0..15: ", r.to_string()));
    }
}

/// 32-bit forms: the REX prefix (0x40|R<<2|B) is emitted only when an extension bit is needed
/// Encode 32-bit immediate rotate-right (optional REX.B 0xC1 /1 imm8) with range checks.
pub fn xa_enc_ror32_raw(dst: Val, cnt: Val, acc: Val) -> Val {
    let d = xa_chk_reg16(dst, "ror-ri32");
    let mrm = xa_modrm(3, 1, xa_reg_lo(d));
    let c = xa_chk_shift(cnt);
    if (xa_reg_hi(d) == 1) {
        cons(xa_pk4(65, 193, mrm, c), acc)
    } else {
        cons(xa_pk3(193, mrm, c), acc)
    }
}

/// Encode the 64-bit rotate `ror r64, imm8` (REX.W 0xC1 /1 ib, always 4 bytes) emitted for the AIR-L rotate idiom.
pub fn xa_enc_ror64_raw(dst: Val, cnt: Val, acc: Val) -> Val {
    let d = xa_chk_reg16(dst, "ror-ri64");
    let mrm = xa_modrm(3, 1, xa_reg_lo(d));
    if ((cnt >= 0) && (cnt <= 63)) {
        cons(xa_pk4(xa_rex(1, 0, 0, xa_reg_hi(d)), 193, mrm, cnt), acc)
    } else {
        panic!("{}", concat("ror-ri64: rotate count out of range 0..63: ", cnt.to_string()));
    }
}

/// Encode 32-bit byte-swap (optional REX.B 0x0F 0xC8+rd) for big-endian/hash conversions.
pub fn xa_enc_bswap32_raw(dst: Val, acc: Val) -> Val {
    let d = xa_chk_reg16(dst, "bswap32");
    if (xa_reg_hi(d) == 1) {
        cons(xa_pk3(65, 15, al_wrap((200 + xa_reg_lo(d)))), acc)
    } else {
        cons(xa_pk2(15, al_wrap((200 + xa_reg_lo(d)))), acc)
    }
}

/// Encode 64-bit byte-swap (REX.W [+ REX.B] 0x0F 0xC8+rd) for big-endian/hash conversions.
pub fn xa_enc_bswap64_raw(dst: Val, acc: Val) -> Val {
    let d = xa_chk_reg16(dst, "bswap64");
    cons(xa_pk3(al_wrap((72 + xa_reg_hi(d))), 15, al_wrap((200 + xa_reg_lo(d)))), acc)
}

/// mov r32,[m] (opc 139) / mov [m],r32 (opc 137): REX only for r8-r15
pub fn xa_enc_memop32_raw(opc: Val, r: Val, base: Val, disp: Val, acc: Val) -> Val {
    let rr = xa_chk_reg16(r, "mov r32,[m]");
    let bb = xa_chk_reg16(base, "mov r32,[m]");
    if ((xa_reg_hi(rr) == 0) && (xa_reg_hi(bb) == 0)) {
        xa_enc_memop32_nr(opc, rr, bb, disp, acc)
    } else {
        xa_enc_memop_raw(0, opc, rr, bb, disp, acc)
    }
}

/// Encode 32-bit memory load/store without a REX prefix when both registers are in rax..rdi.
pub fn xa_enc_memop32_nr(opc: Val, r: Val, base: Val, disp: Val, acc: Val) -> Val {
    let rl = xa_reg_lo(r);
    let bl = xa_reg_lo(base);
    let hassib = (bl == 4);
    if ((disp == 0) && (!(bl == 5))) {
        if al_truthy(&(hassib)) {
            cons(xa_pk3(opc, xa_modrm(0, rl, bl), 36), acc)
        } else {
            cons(xa_pk2(opc, xa_modrm(0, rl, bl)), acc)
        }
    } else if al_truthy(&(xa_i8_fits(disp))) {
        if al_truthy(&(hassib)) {
            cons(xa_pk4(opc, xa_modrm(1, rl, bl), 36, disp), acc)
        } else {
            cons(xa_pk3(opc, xa_modrm(1, rl, bl), disp), acc)
        }
    } else {
        let d32 = xa_chk_i32(disp, "mem32");
        if al_truthy(&(hassib)) {
            cons(xa_pk1_u32(36, d32), cons(xa_pk2(opc, xa_modrm(2, rl, bl)), acc))
        } else {
            cons(xa_pk2_u32(opc, xa_modrm(2, rl, bl), d32), acc)
        }
    }
}

/// Validate that a 32-bit rotate immediate lies in 0..31 before encoding.
pub fn xa_chk_shift(n: Val) -> Val {
    if ((n >= 0) && (n <= 31)) {
        n
    } else {
        panic!("{}", concat("ror-ri32: rotate count out of range 0..31: ", n.to_string()));
    }
}

/// Encode 64-bit variable shift by cl (REX.W 0xD3 /ext).
pub fn xa_enc_shiftcl_raw(ext: Val, dst: Val, acc: Val) -> Val {
    let rex = xa_rex(1, 0, 0, xa_reg_hi(dst));
    let mrm = xa_modrm(3, ext, xa_reg_lo(dst));
    cons(xa_pk3(rex, 211, mrm), acc)
}

/// Encode 64-bit push (0x50+rd) or pop (0x58+rd), prepending REX.B (0x41) for r8..r15.
pub fn xa_enc_pushpop_raw(baseop: Val, r: Val, acc: Val) -> Val {
    let opb = al_wrap((baseop + xa_reg_lo(r)));
    if (xa_reg_hi(r) == 1) {
        cons(xa_pk2(65, opb), acc)
    } else {
        cons(xa_pk1(opb), acc)
    }
}

/// Encode push immediate using 2-byte sign-extended 0x6A for i8 or 5-byte 0x68 for i32.
pub fn xa_enc_pushi_raw(imm: Val, acc: Val) -> Val {
    if al_truthy(&(xa_i8_fits(imm))) {
        cons(xa_pk2(106, imm), acc)
    } else {
        cons(xa_pk1_u32(104, xa_chk_i32(imm, "push-i")), acc)
    }
}

/// Encode indirect register call (0xFF /2) or jmp (0xFF /4) with optional REX.B for r8..r15.
pub fn xa_enc_regff_raw(ext: Val, r: Val, acc: Val) -> Val {
    let mrm = xa_modrm(3, ext, xa_reg_lo(r));
    if (xa_reg_hi(r) == 1) {
        cons(xa_pk3(65, 255, mrm), acc)
    } else {
        cons(xa_pk2(255, mrm), acc)
    }
}

/// Encode 64-bit conditional move (REX.W 0x0F 0x40+cc ModRM).
pub fn xa_enc_cmovcc_raw(cc: Val, dst: Val, src: Val, acc: Val) -> Val {
    let rex = xa_rex(1, xa_reg_hi(dst), 0, xa_reg_hi(src));
    let opc2 = (64 + xa_cc_code(cc));
    let mrm = xa_modrm(3, xa_reg_lo(dst), xa_reg_lo(src));
    cons(xa_pk4(rex, 15, opc2, mrm), acc)
}

/// Encode 3-operand 64-bit imul r64, r64, imm using 0x6B (i8) or 0x69 (i32).
pub fn xa_enc_imulrri_raw(dst: Val, src: Val, imm: Val, acc: Val) -> Val {
    let rex = xa_rex(1, xa_reg_hi(dst), 0, xa_reg_hi(src));
    let mrm = xa_modrm(3, xa_reg_lo(dst), xa_reg_lo(src));
    if al_truthy(&(xa_i8_fits(imm))) {
        cons(xa_pk4(rex, 107, mrm, imm), acc)
    } else {
        cons(xa_pk3_u32(rex, 105, mrm, xa_chk_i32(imm, "imul-rri")), acc)
    }
}

/// Encode 64-bit bit-scan-forward (REX.W 0x0F 0xBC ModRM) for trailing-zero counts.
pub fn xa_enc_bsf_raw(dst: Val, src: Val, acc: Val) -> Val {
    let rex = xa_rex(1, xa_reg_hi(dst), 0, xa_reg_hi(src));
    let mrm = xa_modrm(3, xa_reg_lo(dst), xa_reg_lo(src));
    cons(xa_pk4(rex, 15, 188, mrm), acc)
}

/// Encode 64-bit tzcnt (F3 REX.W 0x0F 0xBC ModRM). Pre-BMI1 CPUs run it as bsf, which agrees for a nonzero source,
/// so the backend only selects it for an `l.ctz` operand proven nonzero.
pub fn xa_enc_tzcnt_raw(dst: Val, src: Val, acc: Val) -> Val {
    let rex = xa_rex(1, xa_reg_hi(dst), 0, xa_reg_hi(src));
    let mrm = xa_modrm(3, xa_reg_lo(dst), xa_reg_lo(src));
    cons(xa_pk5(243, rex, 15, 188, mrm), acc)
}

/// Encode 64-bit bit-scan-reverse (REX.W 0x0F 0xBD ModRM) for highest-set-bit/CLZ.
pub fn xa_enc_bsr_raw(dst: Val, src: Val, acc: Val) -> Val {
    let rex = xa_rex(1, xa_reg_hi(dst), 0, xa_reg_hi(src));
    let mrm = xa_modrm(3, xa_reg_lo(dst), xa_reg_lo(src));
    cons(xa_pk4(rex, 15, 189, mrm), acc)
}

/// Encode prefixed REX.W 0x0F XMM/GPR transfer or conversion ops (movq, cvtsi2sd).
pub fn xa_enc_pfx_rexw_xr_raw(pfx: Val, opc2: Val, xmm: Val, gpr: Val, acc: Val) -> Val {
    let rex = xa_rex(1, xa_reg_hi(xmm), 0, xa_reg_hi(gpr));
    let mrm = xa_modrm(3, xa_reg_lo(xmm), xa_reg_lo(gpr));
    cons(xa_pk5(pfx, rex, 15, opc2, mrm), acc)
}

/// Encode prefixed 0x0F XMM memory load/store (movsd/movss/movupd/movdqu) with optional REX.
pub fn xa_enc_pfx_xmem_raw(pfx: Val, opc2: Val, xmm: Val, base: Val, disp: Val, acc: Val) -> Val {
    let x = xa_chk_reg16(xmm, "pfx-xmem");
    let b = xa_chk_reg16(base, "pfx-xmem");
    let xhi = xa_reg_hi(x);
    let bhi = xa_reg_hi(b);
    let xlo = xa_reg_lo(x);
    let blo = xa_reg_lo(b);
    let a1 = if ((xhi == 1) || (bhi == 1)) {
        cons(xa_pk4(pfx, xa_rex(0, xhi, 0, bhi), 15, opc2), acc)
    } else {
        cons(xa_pk3(pfx, 15, opc2), acc)
    };
    xa_enc_mem_tail_raw(xlo, blo, disp, a1)
}

/// Encode unaligned 128-bit XMM load (0xF3 [REX] 0x0F 0x6F [base+disp]).
pub fn xa_enc_movdquxm_raw(xmm: Val, base: Val, disp: Val, acc: Val) -> Val {
    xa_enc_pfx_xmem_raw(243, 111, xmm, base, disp, acc)
}

/// Encode prefixed 0x0F XMM-to-XMM SSE2 ops (arithmetic, compare, unpack, move) with optional REX.
pub fn xa_enc_xx_raw(pfx: Val, opc2: Val, xdst: Val, xsrc: Val, acc: Val) -> Val {
    let d = xa_chk_reg16(xdst, "xx");
    let s = xa_chk_reg16(xsrc, "xx");
    let dhi = xa_reg_hi(d);
    let shi = xa_reg_hi(s);
    let mrm = xa_modrm(3, xa_reg_lo(d), xa_reg_lo(s));
    if ((dhi == 1) || (shi == 1)) {
        cons(xa_pk5(pfx, xa_rex(0, dhi, 0, shi), 15, opc2, mrm), acc)
    } else {
        cons(xa_pk4(pfx, 15, opc2, mrm), acc)
    }
}

/// Validate an unsigned 8-bit immediate (0..255) for SSE/SSSE3 immediate instructions.
pub fn xa_chk_u8(n: Val, what: Val) -> Val {
    if (numberp(n) && (!f64p(n)) && (n >= 0) && (n <= 255)) {
        n
    } else {
        panic!("{}", concat("Invalid u8 immediate in ", what, ": ", n.to_string()));
    }
}

/// Encode prefixed 0x0F XMM-to-XMM immediate ops (e.g. pshufd: 0x66 [REX] 0x0F opc2 ModRM imm8).
pub fn xa_enc_xxi_raw(pfx: Val, opc2: Val, xdst: Val, xsrc: Val, imm8: Val, acc: Val) -> Val {
    let d = xa_chk_reg16(xdst, "xxi");
    let s = xa_chk_reg16(xsrc, "xxi");
    let ib = xa_chk_u8(imm8, "xxi");
    let dhi = xa_reg_hi(d);
    let shi = xa_reg_hi(s);
    let mrm = xa_modrm(3, xa_reg_lo(d), xa_reg_lo(s));
    if ((dhi == 1) || (shi == 1)) {
        cons(xa_pk6(pfx, xa_rex(0, dhi, 0, shi), 15, opc2, mrm, ib), acc)
    } else {
        cons(xa_pk5(pfx, 15, opc2, mrm, ib), acc)
    }
}

/// Encode prefixed 3-byte 0x0F 0x38 XMM-to-XMM ops (e.g. pshufb: 0x66 [REX] 0x0F 0x38 opc3 ModRM).
pub fn xa_enc_pfx_0f38_xx_raw(pfx: Val, opc3: Val, xdst: Val, xsrc: Val, acc: Val) -> Val {
    let d = xa_chk_reg16(xdst, "pfx-0f38");
    let s = xa_chk_reg16(xsrc, "pfx-0f38");
    let dhi = xa_reg_hi(d);
    let shi = xa_reg_hi(s);
    let mrm = xa_modrm(3, xa_reg_lo(d), xa_reg_lo(s));
    if ((dhi == 1) || (shi == 1)) {
        cons(xa_pk6(pfx, xa_rex(0, dhi, 0, shi), 15, 56, opc3, mrm), acc)
    } else {
        cons(xa_pk5(pfx, 15, 56, opc3, mrm), acc)
    }
}

/// Encode prefixed 3-byte 0x0F 0x3A XMM-to-XMM immediate ops (e.g. palignr: 0x66 [REX] 0x0F 0x3A opc3 ModRM imm8).
pub fn xa_enc_pfx_0f3a_xxi_raw(pfx: Val, opc3: Val, xdst: Val, xsrc: Val, imm8: Val, acc: Val) -> Val {
    let d = xa_chk_reg16(xdst, "pfx-0f3a");
    let s = xa_chk_reg16(xsrc, "pfx-0f3a");
    let ib = xa_chk_u8(imm8, "pfx-0f3a");
    let dhi = xa_reg_hi(d);
    let shi = xa_reg_hi(s);
    let mrm = xa_modrm(3, xa_reg_lo(d), xa_reg_lo(s));
    if ((dhi == 1) || (shi == 1)) {
        cons(xa_pk1(ib), cons(xa_pk6(pfx, xa_rex(0, dhi, 0, shi), 15, 58, opc3, mrm), acc))
    } else {
        cons(xa_pk6(pfx, 15, 58, opc3, mrm, ib), acc)
    }
}

/// Encode unprefixed 3-byte 0x0F 0x38 XMM-to-XMM SHA-NI ops ([REX] 0x0F 0x38 opc3 ModRM: sha1nexte/msg1/msg2, sha256rnds2/msg1/msg2).
pub fn xa_enc_0f38_xx_raw(opc3: Val, xdst: Val, xsrc: Val, acc: Val) -> Val {
    let d = xa_chk_reg16(xdst, "0f38-xx");
    let s = xa_chk_reg16(xsrc, "0f38-xx");
    let dhi = xa_reg_hi(d);
    let shi = xa_reg_hi(s);
    let mrm = xa_modrm(3, xa_reg_lo(d), xa_reg_lo(s));
    if ((dhi == 1) || (shi == 1)) {
        cons(xa_pk5(xa_rex(0, dhi, 0, shi), 15, 56, opc3, mrm), acc)
    } else {
        cons(xa_pk4(15, 56, opc3, mrm), acc)
    }
}

/// Encode unprefixed 3-byte 0x0F 0x3A XMM-to-XMM immediate SHA-NI ops ([REX] 0x0F 0x3A opc3 ModRM imm8: sha1rnds4).
pub fn xa_enc_0f3a_xxi_raw(opc3: Val, xdst: Val, xsrc: Val, imm8: Val, acc: Val) -> Val {
    let d = xa_chk_reg16(xdst, "0f3a-xxi");
    let s = xa_chk_reg16(xsrc, "0f3a-xxi");
    let ib = xa_chk_u8(imm8, "0f3a-xxi");
    let dhi = xa_reg_hi(d);
    let shi = xa_reg_hi(s);
    let mrm = xa_modrm(3, xa_reg_lo(d), xa_reg_lo(s));
    if ((dhi == 1) || (shi == 1)) {
        cons(xa_pk6(xa_rex(0, dhi, 0, shi), 15, 58, opc3, mrm, ib), acc)
    } else {
        cons(xa_pk5(15, 58, opc3, mrm, ib), acc)
    }
}

/// Encode unprefixed 2-byte 0x0F XMM-to-XMM packed-single SSE ops ([REX] 0x0F opc2 ModRM: addps/mulps).
pub fn xa_enc_0f_xx_raw(opc2: Val, xdst: Val, xsrc: Val, acc: Val) -> Val {
    let d = xa_chk_reg16(xdst, "0f-xx");
    let s = xa_chk_reg16(xsrc, "0f-xx");
    let dhi = xa_reg_hi(d);
    let shi = xa_reg_hi(s);
    let mrm = xa_modrm(3, xa_reg_lo(d), xa_reg_lo(s));
    if ((dhi == 1) || (shi == 1)) {
        cons(xa_pk4(xa_rex(0, dhi, 0, shi), 15, opc2, mrm), acc)
    } else {
        cons(xa_pk3(15, opc2, mrm), acc)
    }
}

/// Encode SSE2 pmovmskb r32, xmm (0x66 [REX] 0x0F 0xD7) extracting 16 byte sign bits.
pub fn xa_enc_pmovmskb_raw(gpr: Val, xsrc: Val, acc: Val) -> Val {
    let ghi = xa_reg_hi(gpr);
    let xhi = xa_reg_hi(xsrc);
    let mrm = xa_modrm(3, xa_reg_lo(gpr), xa_reg_lo(xsrc));
    if ((ghi == 1) || (xhi == 1)) {
        cons(xa_pk5(102, xa_rex(0, ghi, 0, xhi), 15, 215, mrm), acc)
    } else {
        cons(xa_pk4(102, 15, 215, mrm), acc)
    }
}

/// Encode truncating f64-to-i64 conversion (0xF2 REX.W 0x0F 0x2C ModRM).
pub fn xa_enc_cvttsd2si_raw(gpr: Val, xmm: Val, acc: Val) -> Val {
    let rex = xa_rex(1, xa_reg_hi(gpr), 0, xa_reg_hi(xmm));
    let mrm = xa_modrm(3, xa_reg_lo(gpr), xa_reg_lo(xmm));
    cons(xa_pk5(242, rex, 15, 44, mrm), acc)
}

/// Compose 3-byte VEX byte 1 (~R<<7 | ~X=1<<6 | ~B<<5 | mmmmm) with no SIB index extension.
pub fn xa_vex_b1(r: Val, b: Val, m5: Val) -> Val {
    ((al_wrap((al_wrap((1 - r)) << 7)) | 64) | (al_wrap((al_wrap((1 - b)) << 5)) | m5))
}

/// Compose 3-byte VEX byte 2 (W<<7 | ~vvvv<<3 | L<<2 | pp) for AVX/AVX2/FMA.
pub fn xa_vex_b2_pp(w: Val, vreg: Val, l: Val, pp: Val) -> Val {
    (al_wrap((w << 7)) | (al_wrap((al_wrap((15 - (vreg & 15))) << 3)) | (al_wrap((l << 2)) | pp)))
}

/// Compose 3-byte VEX byte 2 with fixed pp=0x66 (1) for double-precision AVX/FMA ops.
pub fn xa_vex_b2(w: Val, vreg: Val) -> Val {
    xa_vex_b2_pp(w, vreg, 1, 1)
}

/// Encode a 3-operand VEX register instruction with the selected vector length.
pub fn xa_enc_vex_rrr_pp_raw(m5: Val, pp: Val, w: Val, l: Val, opc: Val, dst: Val, src1: Val, src2: Val, acc: Val) -> Val {
    let b1 = xa_vex_b1(xa_reg_hi(dst), xa_reg_hi(src2), m5);
    let b2 = xa_vex_b2_pp(w, src1, l, pp);
    let mrm = xa_modrm(3, xa_reg_lo(dst), xa_reg_lo(src2));
    cons(xa_pk5(196, b1, b2, opc, mrm), acc)
}

/// Encode a 3-operand 256-bit VEX register-register instruction (0xC4 b1 b2 opc ModRM).
pub fn xa_enc_vex_yyy_pp_raw(m5: Val, pp: Val, w: Val, opc: Val, ydst: Val, ysrc1: Val, ysrc2: Val, acc: Val) -> Val {
    xa_enc_vex_rrr_pp_raw(m5, pp, w, 1, opc, ydst, ysrc1, ysrc2, acc)
}

/// Encode a 3-operand 256-bit VEX instruction with mandatory 0x66 prefix (pp=1).
pub fn xa_enc_vex_yyy_raw(m5: Val, w: Val, opc: Val, ydst: Val, ysrc1: Val, ysrc2: Val, acc: Val) -> Val {
    xa_enc_vex_yyy_pp_raw(m5, 1, w, opc, ydst, ysrc1, ysrc2, acc)
}

/// Encode a 256-bit VEX YMM memory load/store/broadcast with base+disp tail.
pub fn xa_enc_vex_ymem_pp_raw(m5: Val, pp: Val, opc: Val, yreg: Val, base: Val, disp: Val, acc: Val) -> Val {
    let b1 = xa_vex_b1(xa_reg_hi(yreg), xa_reg_hi(base), m5);
    let b2 = xa_vex_b2_pp(0, 0, 1, pp);
    let a1 = cons(xa_pk4(196, b1, b2, opc), acc);
    xa_enc_mem_tail_raw(xa_reg_lo(yreg), xa_reg_lo(base), disp, a1)
}

/// Encode a 256-bit VEX YMM memory op with mandatory 0x66 prefix (pp=1).
pub fn xa_enc_vex_ymem_raw(m5: Val, opc: Val, yreg: Val, base: Val, disp: Val, acc: Val) -> Val {
    xa_enc_vex_ymem_pp_raw(m5, 1, opc, yreg, base, disp, acc)
}

/// Encode a 2-operand 256-bit VEX register-register op (vpmovmskb, vpbroadcastb) with vvvv=0.
pub fn xa_enc_vex_yy_pp_raw(m5: Val, pp: Val, opc: Val, dst: Val, src: Val, acc: Val) -> Val {
    let b1 = xa_vex_b1(xa_reg_hi(dst), xa_reg_hi(src), m5);
    let b2 = xa_vex_b2_pp(0, 0, 1, pp);
    let mrm = xa_modrm(3, xa_reg_lo(dst), xa_reg_lo(src));
    cons(xa_pk5(196, b1, b2, opc, mrm), acc)
}

/// Encode the W13-D SSE2 dot/mask and VEX scalar FMA / F16C forms, with no implicit operands.
pub fn xa_enc_fpx_raw(op: Val, ins: Val, acc: Val) -> Val {
    let d = xa_chk_reg16(nth(1, ins), "fpx");
    let s = nth(2, ins);
    let u = nth(3, ins);
    match op {
        215 | 216 => {
            xa_enc_vex_rrr_pp_raw(2, 1, (if (op == 215) { 1 } else { 0 }), 0, 189, d, xa_chk_reg16(s, "vfnmadd231"), xa_chk_reg16(u, "vfnmadd231"), acc)
        }
        217 | 218 | 219 | 222 | 224 => {
            xa_enc_xx_raw(102, {
                match op {
                    217 => {
                        245
                    }
                    218 => {
                        96
                    }
                    219 => {
                        104
                    }
                    222 => {
                        107
                    }
                    _ => {
                        223
                    }
                }
            }, d, s, acc)
        }
        220 => {
            let imm = xa_chk_u8(s, "psraw");
            let m = xa_modrm(3, 4, xa_reg_lo(d));
            if (d >= 8) {
                cons(xa_pk6(102, 65, 15, 113, m, imm), acc)
            } else {
                cons(xa_pk5(102, 15, 113, m, imm), acc)
            }
        }
        221 | 223 => {
            let r = xa_chk_reg16(s, "shufps/cmpps");
            let imm = xa_chk_u8(u, "shufps/cmpps");
            let opc = (if (op == 221) { 198 } else { 194 });
            let m = xa_modrm(3, xa_reg_lo(d), xa_reg_lo(r));
            if ((d >= 8) || (r >= 8)) {
                cons(xa_pk5(xa_rex(0, xa_reg_hi(d), 0, xa_reg_hi(r)), 15, opc, m, imm), acc)
            } else {
                cons(xa_pk4(15, opc, m, imm), acc)
            }
        }
        225 => {
            xa_enc_vex_rrr_pp_raw(2, 1, 0, 0, 19, d, 0, xa_chk_reg16(s, "vcvtph2ps"), acc)
        }
        _ => {
            let r = xa_chk_reg16(s, "vcvtps2ph");
            let b1 = xa_vex_b1(xa_reg_hi(r), xa_reg_hi(d), 3);
            let m = xa_modrm(3, xa_reg_lo(r), xa_reg_lo(d));
            if (u == 0) {
                cons(xa_pk6(196, b1, 121, 29, m, 0), acc)
            } else {
                panic!("{}", "vcvtps2ph requires the RNE immediate 0");
            }
        }
    }
}

/// Encode AVX vextractf128 xmm, ymm, imm8 (3-byte VEX map 0F3A, opcode 0x19).
pub fn xa_enc_vextractf128_raw(xdst: Val, ysrc: Val, imm8: Val, acc: Val) -> Val {
    let b1 = xa_vex_b1(xa_reg_hi(ysrc), xa_reg_hi(xdst), 3);
    let b2 = xa_vex_b2(0, 0);
    let mrm = xa_modrm(3, xa_reg_lo(ysrc), xa_reg_lo(xdst));
    cons(xa_pk6(196, b1, b2, 25, mrm, (imm8 & 255)), acc)
}

/// Encode a register-register ALU/compare/test operation using its opcode and the shared REX.W register fields.
pub fn xa_enc_alurr_raw(ins: Val, op: Val, acc: Val) -> Val {
    let operands = tail(ins);
    cons(xa_enc_rr_word(xa_alu_rr_opcode(op), head(operands), head(tail(operands))), acc)
}

/// Encodes a 7-byte REX.W RIP-relative instruction (`lea`/`mov` from `vaddr+7`) using a pre-resolved target address.
pub fn xa_enc_ripop_dst(opc: Val, r: Val, lbl: Val, dst: Val, vaddr: Val, acc: Val) -> Val {
    let rex = xa_rex_w1(xa_reg_hi(r), 0);
    let mrm = xa_modrm(0, xa_reg_lo(r), 5);
    let nxt = al_wrap((vaddr + 7));
    let rel = xa_chk_i32_lbl(al_wrap((dst - nxt)), lbl);
    cons(
        (504403158265495552 | (rex | (al_wrap((opc << 8)) | (al_wrap((mrm << 16)) | al_wrap(((rel & 4294967295) << 24)))))),
        acc
    )
}

/// Encode a 7-byte RIP-relative 64-bit lea/load/store (REX.W opc ModRM(0,r,5) rel32).
pub fn xa_enc_ripop_raw(opc: Val, r: Val, lbl: Val, vaddr: Val, lbls: Val, acc: Val) -> Val {
    xa_enc_ripop_dst(opc, r, lbl, xa_lookup_label(lbl, lbls), vaddr, acc)
}

/// Encodes an 8/9-byte RIP-relative 128-bit XMM load (`F3 [44] 0F 6F ModRM(0,xmm&7,5) rel32`) using a resolved target.
pub fn xa_enc_movdqu_xrip_dst(xmm: Val, lbl: Val, dst: Val, vaddr: Val, acc: Val) -> Val {
    let x = xa_chk_reg16(xmm, "movdqu-xrip");
    let hi = xa_reg_hi(x);
    let mrm = xa_modrm(0, xa_reg_lo(x), 5);
    let sz = (if (hi == 1) { 9 } else { 8 });
    let rel = xa_chk_i32_lbl(al_wrap((dst - al_wrap((vaddr + sz)))), lbl);
    let pfx = (if (hi == 1) { xa_pk5(243, 68, 15, 111, mrm) } else { xa_pk4(243, 15, 111, mrm) });
    cons(xa_pk_u32(rel), cons(pfx, acc))
}

/// Encode an 8/9-byte RIP-relative 128-bit XMM load (`movdqu xmm, [rip + lbl]`).
pub fn xa_enc_movdqu_xrip_raw(xmm: Val, lbl: Val, vaddr: Val, lbls: Val, acc: Val) -> Val {
    xa_enc_movdqu_xrip_dst(xmm, lbl, xa_lookup_label(lbl, lbls), vaddr, acc)
}

/// Encode a placeholder 8/9-byte RIP-relative `movdqu` (`rel32` zeroed at `+4` for xmm0..7, `+5` for xmm8..15).
pub fn xa_enc_movdqu_xrip_ext(xmm: Val, acc: Val) -> Val {
    let x = xa_chk_reg16(xmm, "movdqu-xrip");
    let hi = xa_reg_hi(x);
    let mrm = xa_modrm(0, xa_reg_lo(x), 5);
    let pfx = (if (hi == 1) { xa_pk5(243, 68, 15, 111, mrm) } else { xa_pk4(243, 15, 111, mrm) });
    cons(xa_pk_u32(0), cons(pfx, acc))
}

/// Encode 64-bit immediate load using shortest form: 32-bit zero-ext, sign-ext i32, or 10-byte movabs.
pub fn xa_enc_movri_raw(dst: Val, imm: Val, acc: Val) -> Val {
    let hi = xa_reg_hi(dst);
    let dlo = xa_reg_lo(dst);
    if al_truthy(&(xa_u32_fits(imm))) {
        xa_enc_movri_u32(hi, dlo, imm, acc)
    } else {
        let rex = xa_rex(1, 0, 0, hi);
        if al_truthy(&(xa_i32_fits(imm))) {
            cons(xa_pk3_u32(rex, 199, xa_modrm(3, 0, dlo), imm), acc)
        } else {
            let opb = (184 + dlo);
            let a1 = cons(xa_pk2(rex, opb), acc);
            xa_push_u64_raw(imm, a1)
        }
    }
}

/// Encode 5/6-byte mov r32, imm32 which implicitly zero-extends to the full 64-bit GPR.
pub fn xa_enc_movri_u32(hi: Val, dlo: Val, imm: Val, acc: Val) -> Val {
    let opb = (184 + dlo);
    if (hi == 1) {
        cons(xa_pk2_u32(65, opb, imm), acc)
    } else {
        cons(xa_pk1_u32(opb, imm), acc)
    }
}

/// Encode base+disp memory load/store/lea with REX and automatic rsp/r12 SIB and rbp/r13 disp8 handling.
pub fn xa_enc_memop_raw(w: Val, opc: Val, r: Val, base: Val, disp: Val, acc: Val) -> Val {
    let rex = xa_rex(w, xa_reg_hi(r), 0, xa_reg_hi(base));
    let rl = xa_reg_lo(r);
    let bl = xa_reg_lo(base);
    let hassib = (bl == 4);
    if ((disp == 0) && (!(bl == 5))) {
        xa_enc_mem0_raw(rex, opc, xa_modrm(0, rl, bl), hassib, acc)
    } else if al_truthy(&(xa_i8_fits(disp))) {
        xa_enc_mem8_raw(rex, opc, xa_modrm(1, rl, bl), hassib, disp, acc)
    } else {
        xa_enc_mem32_raw(rex, opc, xa_modrm(2, rl, bl), hassib, disp, acc)
    }
}

/// Emit mod=00 memory encoding bytes with optional 0x24 SIB byte when base is rsp/r12.
pub fn xa_enc_mem0_raw(rex: Val, opc: Val, mrm: Val, hassib: Val, acc: Val) -> Val {
    if al_truthy(&(hassib)) {
        cons(xa_pk4(rex, opc, mrm, 36), acc)
    } else {
        cons(xa_pk3(rex, opc, mrm), acc)
    }
}

/// Emit mod=01 disp8 memory encoding bytes with optional 0x24 SIB byte.
pub fn xa_enc_mem8_raw(rex: Val, opc: Val, mrm: Val, hassib: Val, disp: Val, acc: Val) -> Val {
    if al_truthy(&(hassib)) {
        cons(xa_pk5(rex, opc, mrm, 36, disp), acc)
    } else {
        cons(xa_pk4(rex, opc, mrm, disp), acc)
    }
}

/// Emit mod=10 disp32 memory encoding bytes with optional 0x24 SIB byte.
pub fn xa_enc_mem32_raw(rex: Val, opc: Val, mrm: Val, hassib: Val, disp: Val, acc: Val) -> Val {
    let d32 = xa_chk_i32(disp, "mem32");
    if al_truthy(&(hassib)) {
        cons(xa_pk1_u32(36, d32), cons(xa_pk3(rex, opc, mrm), acc))
    } else {
        cons(xa_pk3_u32(rex, opc, mrm, d32), acc)
    }
}

/// Encode 64-bit population count (0xF3 REX.W 0x0F 0xB8 ModRM).
pub fn xa_enc_popcnt_raw(dst: Val, src: Val, acc: Val) -> Val {
    let rex = xa_rex(1, xa_reg_hi(dst), 0, xa_reg_hi(src));
    let mrm = xa_modrm(3, xa_reg_lo(dst), xa_reg_lo(src));
    cons(xa_pk5(243, rex, 15, 184, mrm), acc)
}

/// Encode 9-byte GS-segment TLS load/store (0x65 REX.W opc ModRM(0,r,4) SIB(0x25) disp32).
pub fn xa_enc_gsop_raw(opc: Val, r: Val, off: Val, acc: Val) -> Val {
    let rex = xa_rex(1, xa_reg_hi(r), 0, 0);
    let mrm = xa_modrm(0, xa_reg_lo(r), 4);
    let a1 = cons(xa_pk5(101, rex, opc, mrm, 37), acc);
    cons(xa_pk_u32(xa_chk_i32(off, "gs-offset")), a1)
}

/// Emit mod=00 ModRM(+SIB) tail bytes after a multi-byte prefix/opcode.
pub fn xa_enc_mem_tail0_raw(rl: Val, bl: Val, hassib: Val, acc: Val) -> Val {
    let mrm = xa_modrm(0, rl, bl);
    if al_truthy(&(hassib)) {
        cons(xa_pk2(mrm, 36), acc)
    } else {
        cons(xa_pk1(mrm), acc)
    }
}

/// Emit mod=01 ModRM(+SIB)+disp8 tail bytes after a multi-byte prefix/opcode.
pub fn xa_enc_mem_tail8_raw(rl: Val, bl: Val, hassib: Val, disp: Val, acc: Val) -> Val {
    let mrm = xa_modrm(1, rl, bl);
    if al_truthy(&(hassib)) {
        cons(xa_pk3(mrm, 36, disp), acc)
    } else {
        cons(xa_pk2(mrm, disp), acc)
    }
}

/// Emit mod=10 ModRM(+SIB)+disp32 tail bytes after a multi-byte prefix/opcode.
pub fn xa_enc_mem_tail32_raw(rl: Val, bl: Val, hassib: Val, disp: Val, acc: Val) -> Val {
    let d32 = xa_chk_i32(disp, "mem-tail32");
    let mrm = xa_modrm(2, rl, bl);
    if al_truthy(&(hassib)) {
        cons(xa_pk2_u32(mrm, 36, d32), acc)
    } else {
        cons(xa_pk1_u32(mrm, d32), acc)
    }
}

/// Emit ModRM + optional rsp/r12 SIB + disp0/8/32 tail for SSE, VEX, LOCK, and 16-bit memory ops.
pub fn xa_enc_mem_tail_raw(rl: Val, bl: Val, disp: Val, acc: Val) -> Val {
    let hassib = (bl == 4);
    if ((disp == 0) && (!(bl == 5))) {
        xa_enc_mem_tail0_raw(rl, bl, hassib, acc)
    } else if al_truthy(&(xa_i8_fits(disp))) {
        xa_enc_mem_tail8_raw(rl, bl, hassib, disp, acc)
    } else {
        xa_enc_mem_tail32_raw(rl, bl, hassib, disp, acc)
    }
}

/// Encode 64-bit LOCK 0x0F atomic memory ops (lock xadd 0xC1, lock cmpxchg 0xB1).
pub fn xa_enc_lock0f_raw(opc2: Val, r: Val, base: Val, disp: Val, acc: Val) -> Val {
    let rex = xa_rex(1, xa_reg_hi(r), 0, xa_reg_hi(base));
    let rl = xa_reg_lo(r);
    let bl = xa_reg_lo(base);
    let a1 = cons(xa_pk4(240, rex, 15, opc2), acc);
    xa_enc_mem_tail_raw(rl, bl, disp, a1)
}

/// Encode 64-bit LOCK XCHG [base+disp], r64 (0xF0 REX.W 0x87 + memory tail).
pub fn xa_enc_lockxchg_raw(r: Val, base: Val, disp: Val, acc: Val) -> Val {
    let rex = xa_rex(1, xa_reg_hi(r), 0, xa_reg_hi(base));
    let rl = xa_reg_lo(r);
    let bl = xa_reg_lo(base);
    let a1 = cons(xa_pk3(240, rex, 135), acc);
    xa_enc_mem_tail_raw(rl, bl, disp, a1)
}

/// Encode 64-bit extending memory load (REX.W 0x0F opc2 [base+disp]): 0xB6 movzbq, 0xB7 movzwq, 0xBF movswq.
pub fn xa_enc_movx_rm_raw(opc2: Val, rd: Val, base: Val, disp: Val, acc: Val) -> Val {
    let r = xa_chk_reg16(rd, "movx-rm");
    let b = xa_chk_reg16(base, "movx-rm");
    let rex = xa_rex(1, xa_reg_hi(r), 0, xa_reg_hi(b));
    let a1 = cons(xa_pk3(rex, 15, opc2), acc);
    xa_enc_mem_tail_raw(xa_reg_lo(r), xa_reg_lo(b), disp, a1)
}

/// Encode indexed zero-extending load movzx r64, byte/word ptr [base + idx + disp] (opc2 0xB6/0xB7), rejecting rsp index.
pub fn xa_enc_movzx_idx_disp_raw(opc2: Val, r: Val, base: Val, idx: Val, disp: Val, acc: Val) -> Val {
    if (idx == 4) {
        panic!("{}", "x86-64 SIB index cannot be rsp (reg 4)");
    } else {
        let rex = xa_rex(1, xa_reg_hi(r), xa_reg_hi(idx), xa_reg_hi(base));
        let rl = xa_reg_lo(r);
        let bl = xa_reg_lo(base);
        let il = xa_reg_lo(idx);
        let sib = ((il * 8) + bl);
        if ((disp == 0) && (!(bl == 5))) {
            cons(xa_pk5(rex, 15, opc2, xa_modrm(0, rl, 4), sib), acc)
        } else if al_truthy(&(xa_i8_fits(disp))) {
            cons(xa_pk3(xa_modrm(1, rl, 4), sib, disp), cons(xa_pk3(rex, 15, opc2), acc))
        } else {
            let d32 = xa_chk_i32(disp, "mz-idx32");
            cons(xa_pk_u32(d32), cons(xa_pk5(rex, 15, opc2, xa_modrm(2, rl, 4), sib), acc))
        }
    }
}

/// Encode scaled SIB indexed load/store/lea [base + idx*(1<<sc) + disp], validating index != rsp and scale 0..3.
pub fn xa_enc_idxop_disp_raw(w: Val, opc: Val, r: Val, base: Val, idx: Val, sc: Val, disp: Val, acc: Val) -> Val {
    if (idx == 4) {
        panic!("{}", "x86-64 SIB index cannot be rsp (reg 4)");
    } else {
        let _sc = if ((sc >= 0) && (sc <= 3)) {
            sc
        } else {
            panic!("{}", concat("Invalid SIB scale log2: ", sc.to_string()))
        };
        let rex = xa_rex(w, xa_reg_hi(r), xa_reg_hi(idx), xa_reg_hi(base));
        let rl = xa_reg_lo(r);
        let bl = xa_reg_lo(base);
        let il = xa_reg_lo(idx);
        let sib = (((_sc * 64) + (il * 8)) + bl);
        if ((disp == 0) && (!(bl == 5))) {
            cons(xa_pk4(rex, opc, xa_modrm(0, rl, 4), sib), acc)
        } else if al_truthy(&(xa_i8_fits(disp))) {
            cons(xa_pk5(rex, opc, xa_modrm(1, rl, 4), sib, disp), acc)
        } else {
            let d32 = xa_chk_i32(disp, "idxop-disp32");
            cons(xa_pk_u32(d32), cons(xa_pk4(rex, opc, xa_modrm(2, rl, 4), sib), acc))
        }
    }
}

/// Exact byte length of an XMM SIB memory op, the movsd / movss loads (196 / 197) and the vector moves (210 load, 211
/// store): `pfx [REX] 0F opc` (REX only for an extended XMM, base or index register) or, for kinds 2 / 3 of 210 / 211,
/// a 3-byte VEX + opc, then ModR/M, SIB and disp0/8/32.
pub fn xa_xidx_size(ins: Val) -> Val {
    al_wrap((if (((head(ins) >= 210) && (nth(6, ins) >= 2)) ||
            (nth(1, ins) >= 8) ||
            (nth(2, ins) >= 8) ||
            (nth(3, ins) >= 8)) {
        4
    } else {
        3
    } + xa_idx_disp_tail_len((if (head(ins) == 211) { nth(1, ins) } else { nth(2, ins) }), nth(4, ins))))
}

/// Encode an XMM SIB memory op `pfx [REX] 0F opc2 /r` of xmm and [base + idx*2^sc + disp] (movsd / movss loads 196 /
/// 197, the movupd / movdqu kinds of 210 / 211): rbp/r13 bases keep a disp8 0, rsp/r12 bases need no extra SIB, an
/// rsp index is rejected and r12 is a legal index.
pub fn xa_enc_pfx_xidx_raw(pfx: Val, opc2: Val, xmm: Val, base: Val, idx: Val, sc: Val, disp: Val, acc: Val) -> Val {
    let x = xa_chk_reg16(xmm, "pfx-xidx");
    let b = xa_chk_reg16(base, "pfx-xidx");
    let i = xa_chk_sib_idx(idx, sc);
    let rex = xa_rex(0, xa_reg_hi(x), xa_reg_hi(i), xa_reg_hi(b));
    xa_enc_sib_tail_raw(xa_reg_lo(x), b, i, sc, disp, if (rex == 64) {
        cons(xa_pk3(pfx, 15, opc2), acc)
    } else {
        cons(xa_pk4(pfx, rex, 15, opc2), acc)
    })
}

/// Validate a SIB index register (reg 4 is the no-index encoding, so rsp is never an index) and scale log2 0..3.
pub fn xa_chk_sib_idx(idx: Val, sc: Val) -> Val {
    let i = xa_chk_reg16(idx, "sib-index");
    if (i == 4) {
        panic!("{}", "x86-64 SIB index cannot be rsp (reg 4)");
    } else if ((sc >= 0) && (sc <= 3)) {
        i
    } else {
        panic!("{}", concat("Invalid SIB scale log2: ", sc.to_string()));
    }
}

/// Emit the ModR/M (rm = 100) + SIB + disp0/8/32 tail of [base + idx*2^sc + disp] with `rl` in ModR/M.reg; an
/// rbp/r13 base has no disp0 form, so it keeps a disp8 of 0.
pub fn xa_enc_sib_tail_raw(rl: Val, b: Val, i: Val, sc: Val, disp: Val, acc: Val) -> Val {
    let bl = xa_reg_lo(b);
    let sib = al_wrap((al_wrap((al_wrap((sc * 64)) + al_wrap((xa_reg_lo(i) * 8)))) + xa_reg_lo(b)));
    if ((disp == 0) && (!(bl == 5))) {
        cons(xa_pk2(xa_modrm(0, rl, 4), sib), acc)
    } else if al_truthy(&(xa_i8_fits(disp))) {
        cons(xa_pk3(xa_modrm(1, rl, 4), sib, disp), acc)
    } else {
        cons(xa_pk_u32(xa_chk_i32(disp, "sib-disp32")), cons(xa_pk2(xa_modrm(2, rl, 4), sib), acc))
    }
}

/// Encode a SIB vector move, load `(210 x base idx disp sc kind)` or store `(211 base idx x disp sc kind)`: kind 0
/// movupd (66 0F 10/11), 1 movdqu (F3 0F 6F/7F), 2 vmovupd ymm and 3 vmovdqu ymm (3-byte VEX.256 66/F3 0F carrying
/// ~R, ~X and ~B; vvvv unused).
pub fn xa_enc_vsib_raw(ins: Val, acc: Val) -> Val {
    let st_p = (head(ins) == 211);
    let x = (if al_truthy(&(st_p)) { nth(3, ins) } else { nth(1, ins) });
    let b = (if al_truthy(&(st_p)) { nth(1, ins) } else { nth(2, ins) });
    let i = (if al_truthy(&(st_p)) { nth(2, ins) } else { nth(3, ins) });
    let k = nth(6, ins);
    let opc = (if ((k & 1) == 0) { (if al_truthy(&(st_p)) { 17 } else { 16 }) } else { (if al_truthy(&(st_p)) { 127 } else { 111 }) });
    if (!((k >= 0) && (k <= 3))) {
        panic!("{}", concat("Invalid SIB vector move kind (0..3): ", k.to_string()));
    } else if (k < 2) {
        xa_enc_pfx_xidx_raw((if (k == 0) { 102 } else { 243 }), opc, x, b, i, nth(5, ins), nth(4, ins), acc)
    } else {
        let xc = xa_chk_reg16(x, "vsib");
        let bc = xa_chk_reg16(b, "vsib");
        let ic = xa_chk_sib_idx(i, nth(5, ins));
        xa_enc_sib_tail_raw(xa_reg_lo(xc), bc, ic, nth(5, ins), nth(4, ins), cons(
            xa_pk4(
                196,
                (xa_vex_b1(xa_reg_hi(xc), xa_reg_hi(bc), 1) ^ al_wrap((xa_reg_hi(ic) << 6))),
                xa_vex_b2_pp(0, 0, 1, al_wrap((k - 1))),
                opc
            ),
            acc
        ))
    }
}

/// Encode byte conditional set (0x0F 0x90+cc r8), inserting REX=0x40 for spl/bpl/sil/dil and 0x41 for r8b..r15b.
pub fn xa_enc_setcc_raw(cc: Val, dst: Val, acc: Val) -> Val {
    let d = xa_chk_reg16(dst, "setcc");
    let opc2 = al_wrap((144 + xa_cc_code(cc)));
    let mrm = xa_modrm(3, 0, xa_reg_lo(d));
    if (d <= 3) {
        cons(xa_pk3(15, opc2, mrm), acc)
    } else if (d <= 7) {
        cons(xa_pk4(64, 15, opc2, mrm), acc)
    } else {
        cons(xa_pk4(65, 15, opc2, mrm), acc)
    }
}

/// Encode in-place byte-to-64-bit zero-extension movzx r32, r8 with proper REX for regs 4..15.
pub fn xa_enc_movzx_rb_raw(dst: Val, acc: Val) -> Val {
    let d = xa_chk_reg16(dst, "movzx-rb");
    let dl = xa_reg_lo(d);
    let mrm = xa_modrm(3, dl, dl);
    if (d <= 3) {
        cons(xa_pk3(15, 182, mrm), acc)
    } else if (d <= 7) {
        cons(xa_pk4(64, 15, 182, mrm), acc)
    } else {
        cons(xa_pk4(69, 15, 182, mrm), acc)
    }
}

/// Encode sign-extended 32-bit immediate store to 64-bit memory (REX.W 0xC7 /0 [base+disp], imm32).
pub fn xa_enc_mov_mi64_raw(base: Val, disp: Val, imm: Val, acc: Val) -> Val {
    let b = xa_chk_reg16(base, "mov-mi64");
    let i32 = xa_chk_i32(imm, "mov-mi64");
    let rex = xa_rex(1, 0, 0, xa_reg_hi(b));
    let __th_1 = acc;
    let __th_2 = cons(xa_pk2(rex, 199), __th_1);
    let __th_3 = xa_enc_mem_tail_raw(0, xa_reg_lo(b), disp, __th_2);
    cons(xa_pk_u32(i32), __th_3)
}

/// Encode 16-bit register store to memory (0x66 [REX] 0x89 [base+disp], r16).
pub fn xa_enc_mov_mr16_raw(base: Val, disp: Val, rs: Val, acc: Val) -> Val {
    let b = xa_chk_reg16(base, "mov-mr16");
    let r = xa_chk_reg16(rs, "mov-mr16");
    let rhi = xa_reg_hi(r);
    let bhi = xa_reg_hi(b);
    let a1 = if ((rhi == 1) || (bhi == 1)) {
        cons(xa_pk3(102, xa_rex(0, rhi, 0, bhi), 137), acc)
    } else {
        cons(xa_pk2(102, 137), acc)
    };
    xa_enc_mem_tail_raw(xa_reg_lo(r), xa_reg_lo(b), disp, a1)
}

/// Encode 8/16/32-to-64-bit sign-extending register move (0x0F 0xBE / 0x0F 0xBF / 0x63).
pub fn xa_enc_movsx_rr_raw(wty: Val, rd: Val, rs: Val, acc: Val) -> Val {
    let r = xa_chk_reg16(rd, "movsx-rr");
    let s = xa_chk_reg16(rs, "movsx-rr");
    let rex = xa_rex(1, xa_reg_hi(r), 0, xa_reg_hi(s));
    let mrm = xa_modrm(3, xa_reg_lo(r), xa_reg_lo(s));
    match wty {
        32 => {
            cons(xa_pk3(rex, 99, mrm), acc)
        }
        16 => {
            cons(xa_pk4(rex, 15, 191, mrm), acc)
        }
        8 => {
            cons(xa_pk4(rex, 15, 190, mrm), acc)
        }
        _ => {
            panic!("{}", concat("movsx-rr: invalid width: ", wty.to_string()));
        }
    }
}

/// Encode 13-byte GS-segment 64-bit immediate store (0x65 0x48 0xC7 0x04 0x25 off32 imm32).
pub fn xa_enc_mov_gsi64_raw(off: Val, imm: Val, acc: Val) -> Val {
    let o32 = xa_chk_i32(off, "mov-gsi64-off");
    let i32 = xa_chk_i32(imm, "mov-gsi64-imm");
    let __th_1 = acc;
    let __th_2 = cons(xa_pk5(101, 72, 199, 4, 37), __th_1);
    let __th_3 = cons(xa_pk_u32(o32), __th_2);
    cons(xa_pk_u32(i32), __th_3)
}

/// Encode 2-operand 64-bit signed multiply (REX.W 0x0F 0xAF ModRM).
pub fn xa_enc_imulrr_raw(dst: Val, src: Val, acc: Val) -> Val {
    let rex = xa_rex(1, xa_reg_hi(dst), 0, xa_reg_hi(src));
    let mrm = xa_modrm(3, xa_reg_lo(dst), xa_reg_lo(src));
    cons(xa_pk4(rex, 15, 175, mrm), acc)
}

/// Encode 64-bit immediate shift, using 0xD1 with an implicit count of one.
pub fn xa_enc_shiftr_raw(op: Val, dst: Val, cnt: Val, acc: Val) -> Val {
    let rex = xa_rex(1, 0, 0, xa_reg_hi(dst));
    let mrm = xa_modrm(3, xa_shift_ext(op), xa_reg_lo(dst));
    if (cnt == 1) {
        cons(xa_pk3(rex, 209, mrm), acc)
    } else {
        cons(xa_pk4(rex, 193, mrm, cnt), acc)
    }
}

/// Encode 64-bit 0xF7 unary/wide-mul/div ops (not, neg, mul, imul, div, idiv).
pub fn xa_enc_unary_raw(op: Val, dst: Val, acc: Val) -> Val {
    let rex = xa_rex(1, 0, 0, xa_reg_hi(dst));
    let mrm = xa_modrm(3, xa_unary_ext(op), xa_reg_lo(dst));
    cons(xa_pk3(rex, 247, mrm), acc)
}

/// Encode 32-bit unsigned `div r32` ([REX.B] 0xF7 /6), zero-extending quotient EAX -> RAX.
pub fn xa_enc_div32_raw(dst: Val, acc: Val) -> Val {
    let mrm = xa_modrm(3, 6, xa_reg_lo(dst));
    if (dst >= 8) {
        cons(xa_pk3(65, 247, mrm), acc)
    } else {
        cons(xa_pk2(247, mrm), acc)
    }
}

/// Encode test r64, imm using compact 8-bit test for 0..127 or REX.W 0xF7 /0 imm32 otherwise.
pub fn xa_enc_testri_raw(dst: Val, imm: Val, acc: Val) -> Val {
    if ((imm >= 0) && (imm <= 127)) {
        xa_enc_testri8_raw(dst, imm, acc)
    } else {
        let rex = xa_rex(1, 0, 0, xa_reg_hi(dst));
        let mrm = xa_modrm(3, 0, xa_reg_lo(dst));
        cons(xa_pk3_u32(rex, 247, mrm, xa_chk_i32(imm, "test-ri")), acc)
    }
}

/// Encode compact 8-bit test r8, imm8 (0xA8 for al, 0xF6 /0 with REX for spl..r15b).
pub fn xa_enc_testri8_raw(dst: Val, imm: Val, acc: Val) -> Val {
    if (dst == 0) {
        cons(xa_pk2(168, imm), acc)
    } else if (dst <= 3) {
        cons(xa_pk3(246, xa_modrm(3, 0, dst), imm), acc)
    } else if (dst <= 7) {
        cons(xa_pk4(64, 246, xa_modrm(3, 0, dst), imm), acc)
    } else {
        cons(xa_pk4(65, 246, xa_modrm(3, 0, xa_reg_lo(dst)), imm), acc)
    }
}

/// Prefer the sign-extended imm8 form, then the shorter accumulator imm32 form when available.
pub fn xa_enc_aluri_raw(op: Val, dst: Val, imm: Val, acc: Val) -> Val {
    let rex = xa_rex(1, 0, 0, xa_reg_hi(dst));
    let ext = xa_alu_ri_ext(op);
    let mrm = xa_modrm(3, ext, xa_reg_lo(dst));
    if al_truthy(&(xa_i8_fits(imm))) {
        cons(xa_pk4(rex, 131, mrm, imm), acc)
    } else if (dst == 0) {
        cons(xa_pk2_u32(rex, al_wrap((5 + al_wrap((ext << 3)))), xa_chk_i32(imm, "alu-ri")), acc)
    } else {
        cons(xa_pk3_u32(rex, 129, mrm, xa_chk_i32(imm, "alu-ri")), acc)
    }
}

/// Assembler pass 1: walk numeric IR computing exact section size and recording label addresses.
/// Return nil on a symbolic opcode so callers with mixed input can normalize and retry.
pub fn xa_pass1_loop(insts: Val, pos: Val, vbase: Val, tbl: Val) -> Val {
    if insts.is_none() {
        cons(pos, tbl)
    } else {
        let ins = head(insts);
        let rest = tail(insts);
        let op = head(ins);
        match op {
            0 => {
                xa_pass1_loop(rest, pos, vbase, xa_lbl_put(head(tail(ins)), al_wrap((vbase + pos)), tbl))
            }
            46 | 47 => {
                xa_pass1_loop(rest, al_wrap((pos + 8)), vbase, tbl)
            }
            48 => {
                xa_pass1_loop(rest, al_wrap((pos + head(tail(ins)).len())), vbase, tbl)
            }
            49 => {
                xa_pass1_loop(rest, al_wrap((pos + head(tail(ins)))), vbase, tbl)
            }
            50 => {
                xa_pass1_loop(rest, al_wrap((pos + xa_align8_pad(pos))), vbase, tbl)
            }
            _ => {
                if numberp(op) {
                    xa_pass1_loop(rest, al_wrap((pos + xa_inst_size(ins, pos))), vbase, tbl)
                } else {
                    None
                }
            }
        }
    }
}

/// Fuse the all-numeric check into sizing when emitting data. A mixed stream retries from the original
/// position and label table, returning `(numeric-insts size . labels)` for pass 2. Public: src/xa_comp_mod_mir.aln
/// sizes its data the same way, so a per-module XAO build must link it.
pub fn xa_pass1_data(insts: Val, pos: Val, vbase: Val, tbl: Val) -> Val {
    let p1 = xa_pass1_loop(insts, pos, vbase, tbl);
    if p1.is_none() {
        let norm = xa_norm_insts_loop(insts, None);
        cons(norm, xa_pass1_loop(norm, pos, vbase, tbl))
    } else {
        cons(insts, p1)
    }
}

/// Use one chunk for common data words. The generic encoder handles arbitrary-precision integers.
pub fn xa_push_data_u64_raw(n: Val, acc: Val) -> Val {
    if al_eq(n, 0) {
        cons(-8, acc)
    } else if ((n >= -1152921504606846976) && (n <= 1152921504606846975)) {
        cons(bytes_u64(n), acc)
    } else {
        xa_push_u64_raw(n, acc)
    }
}

/// Assembler pass 2: encode IR at its resolved vaddr, using one byte chunk per data word.
pub fn xa_pass2_raw_loop(insts: Val, pos: Val, vbase: Val, lbls: Val, acc: Val) -> Val {
    if insts.is_none() {
        acc
    } else {
        let ins = head(insts);
        let rest = tail(insts);
        let op = head(ins);
        match op {
            0 => {
                xa_pass2_raw_loop(rest, pos, vbase, lbls, acc)
            }
            46 => {
                xa_pass2_raw_loop(rest, al_wrap((pos + 8)), vbase, lbls, xa_push_data_u64_raw(head(tail(ins)), acc))
            }
            47 => {
                xa_pass2_raw_loop(rest, al_wrap((pos + 8)), vbase, lbls, xa_push_data_u64_raw(xa_lookup_label(head(tail(ins)), lbls), acc))
            }
            48 => {
                let s = head(tail(ins));
                let n = s.len();
                xa_pass2_raw_loop(rest, al_wrap((pos + n)), vbase, lbls, (if (n == 0) { acc } else { cons(s, acc) }))
            }
            49 => {
                let n = head(tail(ins));
                xa_pass2_raw_loop(rest, al_wrap((pos + n)), vbase, lbls, xa_push_zeros_raw(n, acc))
            }
            50 => {
                let pad = xa_align8_pad(pos);
                xa_pass2_raw_loop(rest, al_wrap((pos + pad)), vbase, lbls, xa_push_zeros_raw(xa_align8_pad(al_wrap((vbase + pos))), acc))
            }
            _ => {
                let sz = xa_inst_size(ins, pos);
                let va = al_wrap((vbase + pos));
                let nacc = xa_enc_inst_raw(ins, va, lbls, acc);
                xa_pass2_raw_loop(rest, al_wrap((pos + sz)), vbase, lbls, nacc)
            }
        }
    }
}

/// Round a byte offset up to the next 4096-byte Linux ELF page boundary.
pub fn xa_page_align(n: Val) -> Val {
    let rem = al_mod(n, 4096);
    if (rem == 0) {
        n
    } else {
        let diff = (4096 - rem);
        (n + diff)
    }
}

/// Emit the 64-byte static Linux x86-64 ELF64 executable header (ET_EXEC, EM_X86_64) declaring `phnum` PHDRs at offset 64.
pub fn xa_push_elf_ehdr_phnum_raw(entry: Val, phnum: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(xa_pk4(127, 69, 76, 70), __th_1);
    let __th_3 = cons(xa_pk4(2, 1, 1, 0), __th_2);
    let __th_4 = cons(-8, __th_3);
    let __th_5 = cons(xa_pk4(2, 0, 62, 0), __th_4);
    let __th_6 = cons(xa_pk4(1, 0, 0, 0), __th_5);
    let __th_7 = xa_push_u64_raw(entry, __th_6);
    let __th_8 = xa_push_u64_raw(64, __th_7);
    let __th_9 = cons(-12, __th_8);
    let __th_10 = cons(xa_pk4(64, 0, 56, 0), __th_9);
    let __th_11 = cons(xa_pk_u32(phnum), __th_10);
    cons(-4, __th_11)
}

/// Emit the 64-byte static Linux x86-64 ELF64 executable header (ET_EXEC, EM_X86_64, 2 PHDRs).
pub fn xa_push_elf_ehdr_raw(entry: Val, acc: Val) -> Val {
    xa_push_elf_ehdr_phnum_raw(entry, 2, acc)
}

/// First code byte offset of a standard 2-PHDR ELF64 image: 64B header + 2x56B PHDRs (176B) padded to 32B (192B = 0xc0).
pub fn xa_elf_code_off() -> Val {
    192
}

/// First code byte offset of a 3-PHDR AIR ELF image: 64-byte header + 3 x 56-byte PHDRs + 40-byte JIT note (272B)
/// padded to a 32-byte boundary (288B = 0x120).
pub fn xa_elf_air_jit_code_off() -> Val {
    288
}

/// Validate that `code-off` is 32-byte aligned and >= `hdr-bytes`, returning the zero-pad byte count.
pub fn xa_elf_hdr_pad(code_off: Val, hdr_bytes: Val) -> Val {
    let pad = (code_off - hdr_bytes);
    if ((!((code_off & 31) == 0)) || (pad < 0)) {
        panic!("{}", concat("ELF code-off not 32-byte aligned or < headers: ", code_off.to_string()));
    } else {
        pad
    }
}

/// Emit the PT_NOTE PHDR (file offset 232, inside the first PT_LOAD) followed by the 40-byte `ALIEN_AIR_1` note
/// (type 0x41495201) whose NUL-terminated 15-char `desc` (`M4B_X64_JIT_V01`, `A64_AIR_JIT_V01`) tags JIT-capable
/// AIR compiler binaries; it must be the last PHDR so the note bytes land at 232..272.
pub fn xa_push_air_jit_note_raw(vbase: Val, desc: Val, acc: Val) -> Val {
    if (!(stringp(desc) && (desc.len() == 15))) {
        panic!("{}", "AIR JIT ELF note descriptor must be a 15-byte string");
    } else {
        let nva = (vbase + 232);
        let __th_1 = acc;
        let __th_2 = cons(xa_pk_u32(4), __th_1);
        let __th_3 = cons(xa_pk_u32(4), __th_2);
        let __th_4 = xa_push_u64_raw(232, __th_3);
        let __th_5 = xa_push_u64_raw(nva, __th_4);
        let __th_6 = xa_push_u64_raw(nva, __th_5);
        let __th_7 = xa_push_u64_raw(40, __th_6);
        let __th_8 = xa_push_u64_raw(40, __th_7);
        let __th_9 = xa_push_u64_raw(4, __th_8);
        let __th_10 = cons(xa_pk_u32(12), __th_9);
        let __th_11 = cons(xa_pk_u32(16), __th_10);
        let __th_12 = cons(xa_pk_u32(1095324161), __th_11);
        let __th_13 = cons(concat("ALIEN_", "AIR_1"), __th_12);
        let __th_14 = cons(-1, __th_13);
        let __th_15 = cons(desc, __th_14);
        cons(-1, __th_15)
    }
}

/// Emit one 56-byte PT_LOAD ELF64 program header with 4096-byte page alignment.
pub fn xa_push_elf_phdr_raw(flags: Val, off: Val, vaddr: Val, filesz: Val, memsz: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(xa_pk_u32(1), __th_1);
    let __th_3 = cons(xa_pk_u32(flags), __th_2);
    let __th_4 = xa_push_u64_raw(off, __th_3);
    let __th_5 = xa_push_u64_raw(vaddr, __th_4);
    let __th_6 = xa_push_u64_raw(vaddr, __th_5);
    let __th_7 = xa_push_u64_raw(filesz, __th_6);
    let __th_8 = xa_push_u64_raw(memsz, __th_7);
    xa_push_u64_raw(4096, __th_8)
}

/// Return the non-negative magnitude of an integer for branch-relaxation distance bounds.
pub fn xa_abs_val(n: Val) -> Val {
    if (n < 0) {
        (0 - n)
    } else {
        n
    }
}

/// Pre-relaxation pass recording each label's initial vaddr and cumulative alignment-directive count.
pub fn xa_pass1_align_loop(insts: Val, pos: Val, vbase: Val, acnt: Val, tbl: Val) -> Val {
    if insts.is_none() {
        cons(pos, tbl)
    } else {
        let ins = head(insts);
        let op = head(ins);
        if (op == 0) {
            xa_pass1_align_loop(tail(insts), pos, vbase, acnt, xa_lbl_put(nth(1, ins), cons(al_wrap((vbase + pos)), acnt), tbl))
        } else {
            let sz = xa_inst_size(ins, pos);
            if ((op == 51) || (op == 50)) {
                xa_pass1_align_loop(tail(insts), al_wrap((pos + sz)), vbase, al_wrap((acnt + 1)), tbl)
            } else if (((op == 191) || (op == 267)) && tail(ins).is_none()) {
                xa_pass1_align_loop(tail(insts), al_wrap((pos + sz)), vbase, al_wrap((acnt + (if (op == 267) { 5 } else { 3 }))), tbl)
            } else {
                xa_pass1_align_loop(tail(insts), al_wrap((pos + sz)), vbase, acnt, tbl)
            }
        }
    }
}

/// Bound rel8 using the full signed range, accounting for the branch's own shrink on forward edges.
/// Intervening instructions never grow; each alignment directive adds <= 15B (align32 counts as 3, align64 as 5).
// local
fn xa_rel8_span_p(dst: Val, pos: Val, aligns: Val, near_size: Val) -> Val {
    let gap = al_wrap((dst - pos));
    let pad = al_wrap((xa_abs_val(aligns) * 15));
    if (gap > 0) {
        (al_wrap((al_wrap((gap - near_size)) + pad)) <= 127)
    } else {
        (al_wrap((al_wrap((2 - gap)) + pad)) <= 128)
    }
}

/// Test a branch's short displacement against the pre-relaxation label table.
pub fn xa_can_short_br_p(lbl: Val, va: Val, acnt: Val, tbl: Val, near_size: Val) -> Val {
    let info = xa_sb_get_val(lbl, tbl);
    if (!info.is_none()) {
        xa_rel8_span_p(head(info), va, al_wrap((tail(info) - acnt)), near_size)
    } else {
        None
    }
}

/// Single-pass branch relaxation: shrink qualifying jmp/jcc to 2-byte short forms while recording final label vaddrs.
pub fn xa_relax_pass1_loop(insts: Val, oldp: Val, newp: Val, vbase: Val, acnt: Val, tbla: Val, tbl1: Val, acc: Val) -> Val {
    if insts.is_none() {
        vec![newp, tbl1, reverse(acc)]
    } else {
        let ins = head(insts);
        let op = head(ins);
        if (op == 0) {
            xa_relax_pass1_loop(tail(insts), oldp, newp, vbase, acnt, tbla, xa_lbl_put(nth(1, ins), al_wrap((vbase + newp)), tbl1), cons(ins, acc))
        } else if (op == 51) {
            xa_relax_p1_align16(ins, tail(insts), oldp, newp, vbase, acnt, tbla, tbl1, acc)
        } else if (op == 50) {
            xa_relax_p1_align8(ins, tail(insts), oldp, newp, vbase, acnt, tbla, tbl1, acc)
        } else if (((op == 191) || (op == 267)) && tail(ins).is_none()) {
            let m = (if (op == 267) { 63 } else { 31 });
            let osz = (al_wrap((0 - oldp)) & m);
            let nsz = (al_wrap((0 - newp)) & m);
            xa_relax_pass1_loop(tail(insts), al_wrap((oldp + osz)), al_wrap((newp + nsz)), vbase, al_wrap((acnt + (if (op == 267) { 5 } else { 3 }))), tbla, tbl1, cons(vec![op, nsz], acc))
        } else {
            let va = al_wrap((vbase + oldp));
            if ((op == 5) && al_truthy(&(xa_can_short_br_p(nth(2, ins), va, acnt, tbla, 6)))) {
                xa_relax_pass1_loop(tail(insts), al_wrap((oldp + 6)), al_wrap((newp + 2)), vbase, acnt, tbla, tbl1, cons(vec![6, nth(1, ins), nth(2, ins)], acc))
            } else if ((op == 7) && al_truthy(&(xa_can_short_br_p(nth(1, ins), va, acnt, tbla, 5)))) {
                xa_relax_pass1_loop(tail(insts), al_wrap((oldp + 5)), al_wrap((newp + 2)), vbase, acnt, tbla, tbl1, cons(vec![8, nth(1, ins)], acc))
            } else {
                let sz = xa_inst_size(ins, oldp);
                xa_relax_pass1_loop(tail(insts), al_wrap((oldp + sz)), al_wrap((newp + sz)), vbase, acnt, tbla, tbl1, cons(ins, acc))
            }
        }
    }
}

/// Track old vs relaxed 16-byte alignment padding deltas during branch relaxation.
pub fn xa_relax_p1_align16(ins: Val, rem: Val, oldp: Val, newp: Val, vbase: Val, acnt: Val, tbla: Val, tbl1: Val, acc: Val) -> Val {
    let osz = xa_align16_pad(oldp);
    let nsz = xa_align16_pad(newp);
    xa_relax_pass1_loop(rem, al_wrap((oldp + osz)), al_wrap((newp + nsz)), vbase, al_wrap((acnt + 1)), tbla, tbl1, cons(ins, acc))
}

/// Track old vs relaxed 8-byte alignment padding deltas during branch relaxation.
pub fn xa_relax_p1_align8(ins: Val, rem: Val, oldp: Val, newp: Val, vbase: Val, acnt: Val, tbla: Val, tbl1: Val, acc: Val) -> Val {
    let osz = xa_align8_pad(oldp);
    let nsz = xa_align8_pad(newp);
    xa_relax_pass1_loop(rem, al_wrap((oldp + osz)), al_wrap((newp + nsz)), vbase, al_wrap((acnt + 1)), tbla, tbl1, cons(ins, acc))
}

/// A straight-line immediate load or self-XOR already supplies the exact qword for a TC store.
/// Never look past a label (alternate entry), nor change an out-of-range immediate diagnostic.
// local
fn xa_x64_tc_store_src(prev: Val, ins: Val) -> Val {
    let imm = nth(2, ins);
    let op = head(prev);
    if (al_eq(op, 4) && (nth(2, prev) == imm) && al_truthy(&(xa_i32_fits(imm)))) {
        head(tail(prev))
    } else if ((al_eq(op, 27) || al_eq(op, 163)) && al_eq(imm, 0) && al_eq(head(tail(prev)), nth(2, prev))) {
        head(tail(prev))
    } else {
        None
    }
}

/// Copy just the prefix leading up to a rewrite. The unchanged tail can be shared with the original IR.
pub fn xa_x64_compact_tc_prefix(xs: Val, end: Val, acc: Val) -> Val {
    if al_eq(xs, end) {
        acc
    } else {
        xa_x64_compact_tc_prefix(tail(xs), end, cons(head(xs), acc))
    }
}

/// Replace immediate TC stores after existing producers, saving four bytes without new instructions or clobbers.
// local
fn xa_x64_compact_tc_loop(xs: Val, prev: Val, start: Val, acc: Val) -> Val {
    if xs.is_none() {
        xa_rev_prepend(acc, start)
    } else if al_eq(caar(xs), 150) {
        let reg = xa_x64_tc_store_src(prev, head(xs));
        if reg.is_none() {
            xa_x64_compact_tc_loop(tail(xs), head(xs), start, acc)
        } else {
            xa_x64_compact_tc_loop(tail(xs), head(xs), tail(xs), cons(vec![71, head(tail(head(xs))), reg], xa_x64_compact_tc_prefix(start, xs, acc)))
        }
    } else {
        xa_x64_compact_tc_loop(tail(xs), head(xs), start, acc)
    }
}

/// Compact numeric x86 code after the IR optimizers and ABI checks, before sizing and relocations.
pub fn xa_x64_compact_tc_stores(insts: Val) -> Val {
    xa_x64_compact_tc_loop(insts, None, insts, None)
}

/// Normalize, pre-measure, and relax a code IR chunk into final size, label table, and shrunk IR.
pub fn xa_relax_code_chunk(insts: Val, startpos: Val, vbase: Val, seedtbl: Val) -> Val {
    let ninsts = xa_x64_compact_tc_stores(xa_norm_insts(insts));
    let p1a = xa_pass1_align_loop(ninsts, startpos, vbase, 0, None);
    xa_relax_pass1_loop(ninsts, startpos, startpos, vbase, 0, tail(p1a), seedtbl, None)
}

/// Assemble code/data/bss into a 2-segment (RX text + RW data/bss) static ELF64 image at vbase 0x400000.
pub fn xa_emit_elf_core(codeinsts: Val, datainsts: Val, bsssize: Val) -> Val {
    let vbase = 4194304;
    let codeoff = xa_elf_code_off();
    let rel = xa_relax_code_chunk(codeinsts, codeoff, vbase, None);
    let codeend = head(rel);
    let tbl1 = nth(1, rel);
    let rcode = nth(2, rel);
    let dnorm = xa_norm_insts(datainsts);
    let dataoff = xa_page_align(codeend);
    let datavaddr = (vbase + dataoff);
    let p1d = xa_pass1_loop(dnorm, 0, datavaddr, tbl1);
    let datasz = head(p1d);
    let tbl2 = tail(p1d);
    let bsspad = xa_align8_pad(datasz);
    let bssvaddr = ((datavaddr + datasz) + bsspad);
    let tbl3 = xa_lbl_put("xa_bss_base", bssvaddr, tbl2);
    let entry = xa_lookup_label("_start", tbl3);
    let dmemsz = ((datasz + bsspad) + bsssize);
    let r0 = xa_push_elf_ehdr_raw(entry, None);
    let r1 = xa_push_elf_phdr_raw(5, 0, vbase, codeend, codeend, r0);
    let r2 = xa_push_elf_phdr_raw(6, dataoff, datavaddr, datasz, dmemsz, r1);
    let r2p = xa_push_zeros_raw(xa_elf_hdr_pad(codeoff, 176), r2);
    let r3 = xa_pass2_raw_loop(rcode, codeoff, vbase, tbl3, r2p);
    let padlen = (dataoff - codeend);
    let r4 = xa_push_zeros_raw(padlen, r3);
    let r5 = xa_pass2_raw_loop(dnorm, 0, datavaddr, tbl3, r4);
    let chunks = reverse(r5);
    let totbytes = (dataoff + datasz);
    let codesz = (codeend - codeoff);
    vec![chunks, totbytes, codesz, datasz, tbl3]
}

/// Assemble code/data/bss into (totbytes . packed-chunks) ready for direct binary ELF output.
pub fn xa_emit_elf_packed(codeinsts: Val, datainsts: Val, bsssize: Val) -> Val {
    let core = xa_emit_elf_core(codeinsts, datainsts, bsssize);
    cons(nth(1, core), head(core))
}

/// Initialize a streaming incremental assembler state (current-pos global-label-map reverse-chunk-acc).
pub fn xa_stream_new(startpos: Val, seedtbl: Val) -> Val {
    vec![startpos, seedtbl, None]
}

/// Emit a rel32 jmp/call opcode byte plus an unresolved (label . next-vaddr) patch placeholder.
pub fn xa_stream_push_rel5(opc: Val, lbl: Val, vaddr: Val, acc: Val) -> Val {
    let pfx = xa_pk1(opc);
    let a1 = cons(pfx, acc);
    let nxt = al_wrap((vaddr + 5));
    let ref_ = cons(lbl, nxt);
    cons(ref_, a1)
}

/// Emit a resolved rel32 jmp/call immediately if target is known, else emit a streaming patch ref.
pub fn xa_stream_enc_rel5(opc: Val, lbl: Val, vaddr: Val, lbls: Val, acc: Val) -> Val {
    let dst = xa_lbl_get_val(lbl, lbls);
    if dst.is_none() {
        xa_stream_push_rel5(opc, lbl, vaddr, acc)
    } else {
        xa_enc_rel5_dst(opc, lbl, dst, vaddr, acc)
    }
}

/// Emit a near jcc 2-byte opcode plus an unresolved (label . next-vaddr) patch placeholder.
pub fn xa_stream_push_jcc(cc: Val, lbl: Val, vaddr: Val, acc: Val) -> Val {
    let ccnum = xa_cc_code(cc);
    let opc2 = al_wrap((128 + ccnum));
    let pfx = xa_pk2(15, opc2);
    let a1 = cons(pfx, acc);
    let nxt = al_wrap((vaddr + 6));
    let ref_ = cons(lbl, nxt);
    cons(ref_, a1)
}

/// Emit a resolved near jcc immediately if target is known, else emit a streaming patch ref.
pub fn xa_stream_enc_jcc(cc: Val, lbl: Val, vaddr: Val, lbls: Val, acc: Val) -> Val {
    let dst = xa_lbl_get_val(lbl, lbls);
    if dst.is_none() {
        xa_stream_push_jcc(cc, lbl, vaddr, acc)
    } else {
        xa_enc_jcc_dst(cc, lbl, dst, vaddr, acc)
    }
}

/// Emit a RIP-relative op's REX+opcode+ModRM prefix plus an unresolved (label . next-vaddr) placeholder.
pub fn xa_stream_push_ripop(opc: Val, r: Val, lbl: Val, vaddr: Val, acc: Val) -> Val {
    let rex = xa_rex_w1(xa_reg_hi(r), 0);
    let mrm = xa_modrm(0, xa_reg_lo(r), 5);
    let pfx = (216172782113783808 | (rex | (al_wrap((opc << 8)) | al_wrap((mrm << 16)))));
    let a1 = cons(pfx, acc);
    let nxt = al_wrap((vaddr + 7));
    let ref_ = cons(lbl, nxt);
    cons(ref_, a1)
}

/// Emit a resolved RIP-relative op immediately if target is known, else emit a streaming patch ref.
pub fn xa_stream_enc_ripop(opc: Val, r: Val, lbl: Val, vaddr: Val, lbls: Val, acc: Val) -> Val {
    let dst = xa_lbl_get_val(lbl, lbls);
    if dst.is_none() {
        xa_stream_push_ripop(opc, r, lbl, vaddr, acc)
    } else {
        xa_enc_ripop_dst(opc, r, lbl, dst, vaddr, acc)
    }
}

/// Emit a resolved RIP-relative movdqu load if target is known, else emit prefix + streaming rel32 patch ref.
pub fn xa_stream_enc_movdqu_xrip(xmm: Val, lbl: Val, vaddr: Val, lbls: Val, acc: Val) -> Val {
    let dst = xa_lbl_get_val(lbl, lbls);
    if dst.is_none() {
        let x = xa_chk_reg16(xmm, "movdqu-xrip");
        let hi = xa_reg_hi(x);
        let mrm = xa_modrm(0, xa_reg_lo(x), 5);
        let sz = (if (hi == 1) { 9 } else { 8 });
        let pfx = (if (hi == 1) { xa_pk5(243, 68, 15, 111, mrm) } else { xa_pk4(243, 15, 111, mrm) });
        cons(cons(lbl, al_wrap((vaddr + sz))), cons(pfx, acc))
    } else {
        xa_enc_movdqu_xrip_dst(xmm, lbl, dst, vaddr, acc)
    }
}

/// Packs a pass-1 byte offset and alignment count into one fixnum `(pos << 20) | acnt` (falling back to a
/// cons pair) for allocation-free short-branch checks.
pub fn xa_pack_pos_acnt(pos: Val, acnt: Val) -> Val {
    if ((pos >= 0) && (pos < 1099511627776) && (acnt >= 0) && (acnt < 1048576)) {
        (al_wrap((pos << 20)) | acnt)
    } else {
        cons(pos, acnt)
    }
}

/// Apply the same rel8 bound to the compact streaming label table.
pub fn xa_can_short_br_pos_p(lbl: Val, pos: Val, acnt: Val, tbl: Val, near_size: Val) -> Val {
    let info = xa_lbl_get_val(lbl, tbl);
    if info.is_none() {
        None
    } else {
        let dstp = (if pairp(info) { head(info) } else { (info >> 20) });
        let dstac = (if pairp(info) { tail(info) } else { (info & 1048575) });
        xa_rel8_span_p(dstp, pos, al_wrap((dstac - acnt)), near_size)
    }
}

/// Fused pass-1 scan over one function's numeric IR. The public cursor is a byte run since the last event;
/// the inner loop keeps the run's origin fixed and only computes its length when it records an event.
pub fn xa_stream_pass1_align_fn(insts: Val, pos: Val, run: Val, evts: Val, meta: Val) -> Val {
    xa_stream_pass1_align_cursor(insts, pos, al_wrap((pos - run)), evts, meta)
}

/// Sizes instructions and records compact label, branch and alignment events. `meta` packs
/// hasbr|acnt<<1|nlbls<<21. Returns nil if symbolic opcodes require normalization.
// local
fn xa_stream_pass1_align_cursor(insts: Val, pos: Val, origin: Val, evts: Val, meta: Val) -> Val {
    if insts.is_none() {
        vec![pos, al_wrap((pos - origin)), evts, (meta >> 21), (!((meta & 1) == 0))]
    } else {
        let ins = head(insts);
        let rest = tail(insts);
        let op = head(ins);
        match op {
            0 => {
                let lbl = head(tail(ins));
                let pa = xa_pack_pos_acnt(pos, ((meta >> 1) & 1048575));
                xa_stream_pass1_align_cursor(rest, pos, pos, cons(cons(al_wrap((al_wrap((pos - origin)) << 6)), cons(pa, lbl)), evts), al_wrap((meta + 2097152)))
            }
            1 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 29 | 30 => {
                xa_stream_pass1_align_cursor(rest, al_wrap((pos + 3)), origin, evts, meta)
            }
            2 | 14 => {
                let t1 = tail(ins);
                let t2 = tail(t1);
                let bl = (head(t2) & 7);
                let disp = head(tail(t2));
                let sib = (if (bl == 4) { 1 } else { 0 });
                let sz = (if ((disp == 0) && (!(bl == 5))) { al_wrap((3 + sib)) } else { (if ((disp >= -128) && (disp <= 127)) { al_wrap((4 + sib)) } else { al_wrap((7 + sib)) }) });
                xa_stream_pass1_align_cursor(rest, al_wrap((pos + sz)), origin, evts, meta)
            }
            3 | 39 => {
                let t1 = tail(ins);
                let bl = (head(t1) & 7);
                let disp = head(tail(t1));
                let sib = (if (bl == 4) { 1 } else { 0 });
                let sz = (if ((disp == 0) && (!(bl == 5))) { al_wrap((3 + sib)) } else { (if ((disp >= -128) && (disp <= 127)) { al_wrap((4 + sib)) } else { al_wrap((7 + sib)) }) });
                xa_stream_pass1_align_cursor(rest, al_wrap((pos + sz)), origin, evts, meta)
            }
            4 => {
                let t1 = tail(ins);
                let sz = xa_movri_size(head(t1), head(tail(t1)));
                xa_stream_pass1_align_cursor(rest, al_wrap((pos + sz)), origin, evts, meta)
            }
            5 => {
                let lbl = head(tail(tail(ins)));
                let pa = xa_pack_pos_acnt(pos, ((meta >> 1) & 1048575));
                let next = al_wrap((pos + 6));
                xa_stream_pass1_align_cursor(rest, next, next, cons(cons((al_wrap((al_wrap((pos - origin)) << 6)) | 5), cons(pa, lbl)), evts), (meta | 1))
            }
            6 | 8 => {
                xa_stream_pass1_align_cursor(rest, al_wrap((pos + 2)), origin, evts, meta)
            }
            7 => {
                let lbl = head(tail(ins));
                let pa = xa_pack_pos_acnt(pos, ((meta >> 1) & 1048575));
                let next = al_wrap((pos + 5));
                xa_stream_pass1_align_cursor(rest, next, next, cons(cons((al_wrap((al_wrap((pos - origin)) << 6)) | 7), cons(pa, lbl)), evts), (meta | 1))
            }
            9 => {
                xa_stream_pass1_align_cursor(rest, al_wrap((pos + 5)), origin, evts, meta)
            }
            10 | 11 | 12 | 31 | 32 | 33 | 266 => {
                let args = tail(ins);
                let sz = if (op == 266) {
                    xa_add32ri_size(head(args), head(tail(args)))
                } else {
                    xa_aluri_size(head(args), head(tail(args)))
                };
                xa_stream_pass1_align_cursor(rest, al_wrap((pos + sz)), origin, evts, meta)
            }
            13 => {
                let t1 = tail(ins);
                let sz = xa_testri_size(head(t1), head(tail(t1)));
                xa_stream_pass1_align_cursor(rest, al_wrap((pos + sz)), origin, evts, meta)
            }
            15 | 16 | 17 => {
                xa_stream_pass1_align_cursor(rest, al_wrap((pos + 7)), origin, evts, meta)
            }
            18 | 19 => {
                let sz = (if (head(tail(ins)) >= 8) { 2 } else { 1 });
                xa_stream_pass1_align_cursor(rest, al_wrap((pos + sz)), origin, evts, meta)
            }
            21 => {
                xa_stream_pass1_align_cursor(rest, al_wrap((pos + 1)), origin, evts, meta)
            }
            34 | 35 | 36 => {
                xa_stream_pass1_align_cursor(rest, al_wrap((pos + xa_shiftri_size(nth(2, ins)))), origin, evts, meta)
            }
            37 => {
                xa_stream_pass1_align_cursor(rest, al_wrap((pos + 4)), origin, evts, meta)
            }
            50 | 51 => {
                let next = al_wrap((pos + (if (op == 51) { xa_align16_pad(pos) } else { xa_align8_pad(pos) })));
                xa_stream_pass1_align_cursor(rest, next, next, cons((al_wrap((al_wrap((pos - origin)) << 6)) | op), evts), al_wrap((meta + 2)))
            }
            _ => {
                if (((op == 191) || (op == 267)) && tail(ins).is_none()) {
                    let m = (if (op == 267) { 63 } else { 31 });
                    let next = al_wrap((pos + (al_wrap((0 - pos)) & m)));
                    xa_stream_pass1_align_cursor(rest, next, next, cons((al_wrap((al_wrap((pos - origin)) << 6)) | m), evts), al_wrap((meta + (if (op == 267) { 10 } else { 6 }))))
                } else if numberp(op) {
                    xa_stream_pass1_align_cursor(rest, al_wrap((pos + xa_inst_size(ins, pos))), origin, evts, meta)
                } else {
                    None
                }
            }
        }
    }
}

/// Populates a hash map of label -> packed `(pos, acnt)` from compact pass-1 events for branch-relaxation lookup (>8 labels).
pub fn xa_build_tbla_map(fevts: Val, tbl: Val) -> Val {
    if fevts.is_none() {
        tbl
    } else {
        let ev = head(fevts);
        if (pairp(ev) && ((head(ev) & 63) == 0)) {
            let pl = tail(ev);
            xa_build_tbla_map(tail(fevts), map_put(tbl, tail(pl), head(pl)))
        } else {
            xa_build_tbla_map(tail(fevts), tbl)
        }
    }
}

/// Builds an alist of `(lbl . packed (pos, acnt))` from compact pass-1 events for branch relaxation (<=8 labels).
pub fn xa_build_tbla_alist(fevts: Val, tbl: Val) -> Val {
    if fevts.is_none() {
        tbl
    } else {
        let ev = head(fevts);
        if (pairp(ev) && ((head(ev) & 63) == 0)) {
            let pl = tail(ev);
            xa_build_tbla_alist(tail(fevts), cons(cons(tail(pl), head(pl)), tbl))
        } else {
            xa_build_tbla_alist(tail(fevts), tbl)
        }
    }
}

/// Commits final global and local label virtual addresses directly from compact pass-1 events when a function has no relaxable branches.
pub fn xa_apply_evts_nobr(fevts: Val, vbase: Val, usemap: Val, gtbl: Val, ltbl: Val) -> Val {
    if fevts.is_none() {
        cons(gtbl, ltbl)
    } else {
        let ev = head(fevts);
        if (pairp(ev) && ((head(ev) & 63) == 0)) {
            let pl = tail(ev);
            let pa = head(pl);
            let lbl = tail(pl);
            let pos = (if pairp(pa) { head(pa) } else { (pa >> 20) });
            let addr = al_wrap((vbase + pos));
            if numberp(lbl) {
                xa_apply_evts_nobr(tail(fevts), vbase, usemap, gtbl, (if al_truthy(&(usemap)) { map_put(ltbl, lbl, addr) } else { cons(cons(lbl, addr), ltbl) }))
            } else {
                xa_apply_evts_nobr(tail(fevts), vbase, usemap, map_put((if gtbl.is_none() { HashMap::new() } else { gtbl }), lbl, addr), ltbl)
            }
        } else {
            xa_apply_evts_nobr(tail(fevts), vbase, usemap, gtbl, ltbl)
        }
    }
}

/// Relax and stream-encode a top-level IR chunk, updating position, global labels, and chunk accumulator.
pub fn xa_stream_add_ir(insts: Val, vbase: Val, sst: Val) -> Val {
    xa_stream_add_fn_ir(insts, vbase, sst)
}

/// Walks compact pass-1 events in one pass to relax eligible `jcc`/`jmp` branches to 2-byte `rel8` form, recompute
/// align padding and label addresses, and record per-branch short flags.
pub fn xa_relax_fn_events(evts: Val, newp: Val, vbase: Val, tbla: Val, usemap: Val, gtbl: Val, ltbl: Val, brflags: Val) -> Val {
    if evts.is_none() {
        vec![newp, gtbl, ltbl, reverse(brflags)]
    } else {
        let ev = head(evts);
        let rest = tail(evts);
        if pairp(ev) {
            let hdr = head(ev);
            let op = (hdr & 63);
            let p0 = al_wrap((newp + (hdr >> 6)));
            let pl = tail(ev);
            let pa = head(pl);
            let lbl = tail(pl);
            match op {
                0 => {
                    let addr = al_wrap((vbase + p0));
                    if numberp(lbl) {
                        xa_relax_fn_events(rest, p0, vbase, tbla, usemap, gtbl, (if al_truthy(&(usemap)) { map_put(ltbl, lbl, addr) } else { cons(cons(lbl, addr), ltbl) }), brflags)
                    } else {
                        xa_relax_fn_events(rest, p0, vbase, tbla, usemap, map_put((if gtbl.is_none() { HashMap::new() } else { gtbl }), lbl, addr), ltbl, brflags)
                    }
                }
                5 => {
                    let oldp = (if pairp(pa) { head(pa) } else { (pa >> 20) });
                    let acnt = (if pairp(pa) { tail(pa) } else { (pa & 1048575) });
                    if al_truthy(&(xa_can_short_br_pos_p(lbl, oldp, acnt, tbla, 6))) {
                        xa_relax_fn_events(rest, al_wrap((p0 + 2)), vbase, tbla, usemap, gtbl, ltbl, cons(true, brflags))
                    } else {
                        xa_relax_fn_events(rest, al_wrap((p0 + 6)), vbase, tbla, usemap, gtbl, ltbl, cons(None, brflags))
                    }
                }
                _ => {
                    let oldp = (if pairp(pa) { head(pa) } else { (pa >> 20) });
                    let acnt = (if pairp(pa) { tail(pa) } else { (pa & 1048575) });
                    if al_truthy(&(xa_can_short_br_pos_p(lbl, oldp, acnt, tbla, 5))) {
                        xa_relax_fn_events(rest, al_wrap((p0 + 2)), vbase, tbla, usemap, gtbl, ltbl, cons(true, brflags))
                    } else {
                        xa_relax_fn_events(rest, al_wrap((p0 + 5)), vbase, tbla, usemap, gtbl, ltbl, cons(None, brflags))
                    }
                }
            }
        } else {
            let op = (ev & 63);
            let p0 = al_wrap((newp + (ev >> 6)));
            if (op == 51) {
                xa_relax_fn_events(rest, al_wrap((p0 + xa_align16_pad(p0))), vbase, tbla, usemap, gtbl, ltbl, brflags)
            } else if (op == 31) {
                xa_relax_fn_events(rest, al_wrap((p0 + xa_align32_pad(p0))), vbase, tbla, usemap, gtbl, ltbl, brflags)
            } else if (op == 63) {
                xa_relax_fn_events(rest, al_wrap((p0 + xa_align64_pad(p0))), vbase, tbla, usemap, gtbl, ltbl, brflags)
            } else {
                xa_relax_fn_events(rest, al_wrap((p0 + xa_align8_pad(p0))), vbase, tbla, usemap, gtbl, ltbl, brflags)
            }
        }
    }
}

/// Per-function streaming encoder routing numeric local labels to ltbl and named labels to gtbl.
pub fn xa_stream_fn_enc_inst(ins: Val, vaddr: Val, gtbl: Val, ltbl: Val, acc: Val) -> Val {
    let op = head(ins);
    match op {
        7 => {
            let lbl = nth(1, ins);
            xa_stream_enc_rel5(233, lbl, vaddr, (if numberp(lbl) { ltbl } else { gtbl }), acc)
        }
        9 => {
            let lbl = nth(1, ins);
            xa_stream_enc_rel5(232, lbl, vaddr, (if numberp(lbl) { ltbl } else { gtbl }), acc)
        }
        5 => {
            let lbl = nth(2, ins);
            xa_stream_enc_jcc(nth(1, ins), lbl, vaddr, (if numberp(lbl) { ltbl } else { gtbl }), acc)
        }
        15 => {
            let lbl = nth(2, ins);
            xa_stream_enc_ripop(141, nth(1, ins), lbl, vaddr, (if numberp(lbl) { ltbl } else { gtbl }), acc)
        }
        16 => {
            let lbl = nth(2, ins);
            xa_stream_enc_ripop(139, nth(1, ins), lbl, vaddr, (if numberp(lbl) { ltbl } else { gtbl }), acc)
        }
        17 => {
            let lbl = nth(1, ins);
            xa_stream_enc_ripop(137, nth(2, ins), lbl, vaddr, (if numberp(lbl) { ltbl } else { gtbl }), acc)
        }
        180 => {
            let lbl = nth(2, ins);
            xa_stream_enc_movdqu_xrip(nth(1, ins), lbl, vaddr, (if numberp(lbl) { ltbl } else { gtbl }), acc)
        }
        6 => {
            let lbl = nth(2, ins);
            xa_enc_jccs_raw(nth(1, ins), lbl, vaddr, (if numberp(lbl) { ltbl } else { gtbl }), acc)
        }
        8 => {
            let lbl = nth(1, ins);
            xa_enc_jmps_raw_to(lbl, vaddr, (if numberp(lbl) { ltbl } else { gtbl }), acc)
        }
        47 => {
            let lbl = nth(1, ins);
            xa_enc_inst_raw(ins, vaddr, (if numberp(lbl) { ltbl } else { gtbl }), acc)
        }
        _ => {
            xa_enc_inst_raw(ins, vaddr, gtbl, acc)
        }
    }
}

/// 6-register direct self-TCO pass-2 encoder for one function's relaxed IR (valid whenever `vbase` is 16-byte aligned).
/// Inlines the hot `memop`/`movri`/`aluri`/`testri` encoders to eliminate mutual tail-call frame churn.
pub fn xa_stream_fn_pass2_loop(insts: Val, va: Val, gtbl: Val, ltbl: Val, brflags: Val, acc: Val) -> Val {
    if insts.is_none() {
        acc
    } else {
        let ins = head(insts);
        let rest = tail(insts);
        let op = head(ins);
        match op {
            0 => {
                xa_stream_fn_pass2_loop(rest, va, gtbl, ltbl, brflags, acc)
            }
            1 => {
                let fields = tail(ins);
                xa_stream_fn_pass2_loop(rest, al_wrap((va + 3)), gtbl, ltbl, brflags, cons(xa_enc_rr_word(137, head(fields), head(tail(fields))), acc))
            }
            2 | 14 => {
                let t1 = tail(ins);
                let t2 = tail(t1);
                let r = head(t1);
                let base = head(t2);
                let disp = head(tail(t2));
                let opc8 = (if (op == 2) { 35584 } else { 36096 });
                let bl = (base & 7);
                let hassib = (bl == 4);
                let rex = ((if (r >= 8) { 76 } else { 72 }) | (if (base >= 8) { 1 } else { 0 }));
                let hdr = ((rex | opc8) | al_wrap(((al_wrap(((r & 7) << 3)) | bl) << 16)));
                if ((disp == 0) && (!(bl == 5))) {
                    if al_truthy(&(hassib)) {
                        xa_stream_fn_pass2_loop(rest, al_wrap((va + 4)), gtbl, ltbl, brflags, cons((288230376755691520 | hdr), acc))
                    } else {
                        xa_stream_fn_pass2_loop(rest, al_wrap((va + 3)), gtbl, ltbl, brflags, cons((216172782113783808 | hdr), acc))
                    }
                } else if ((disp >= -128) && (disp <= 127)) {
                    let h3 = (hdr | 4194304);
                    if al_truthy(&(hassib)) {
                        xa_stream_fn_pass2_loop(rest, al_wrap((va + 5)), gtbl, ltbl, brflags, cons((360287970793619456 | (h3 | al_wrap(((disp & 255) << 32)))), acc))
                    } else {
                        xa_stream_fn_pass2_loop(rest, al_wrap((va + 4)), gtbl, ltbl, brflags, cons((288230376151711744 | (h3 | al_wrap(((disp & 255) << 24)))), acc))
                    }
                } else {
                    let d32 = (xa_chk_i32(disp, "mem32") & 4294967295);
                    let h3 = (hdr | 8388608);
                    if al_truthy(&(hassib)) {
                        xa_stream_fn_pass2_loop(rest, al_wrap((va + 8)), gtbl, ltbl, brflags, cons((360287970189639716 | al_wrap((d32 << 8))), cons((216172782113783808 | h3), acc)))
                    } else {
                        xa_stream_fn_pass2_loop(rest, al_wrap((va + 7)), gtbl, ltbl, brflags, cons((504403158265495552 | (h3 | al_wrap((d32 << 24)))), acc))
                    }
                }
            }
            3 | 39 => {
                let t1 = tail(ins);
                let t2 = tail(t1);
                let base = head(t1);
                let disp = head(t2);
                let r = head(tail(t2));
                let is3 = (op == 3);
                let opc8 = (if al_truthy(&(is3)) { 35072 } else { 34816 });
                let bl = (base & 7);
                let hassib = (bl == 4);
                let rex = ((if al_truthy(&(is3)) { 72 } else { 64 }) | ((if (r >= 8) { 4 } else { 0 }) | (if (base >= 8) { 1 } else { 0 })));
                let hdr = ((rex | opc8) | al_wrap(((al_wrap(((r & 7) << 3)) | bl) << 16)));
                if ((disp == 0) && (!(bl == 5))) {
                    if al_truthy(&(hassib)) {
                        xa_stream_fn_pass2_loop(rest, al_wrap((va + 4)), gtbl, ltbl, brflags, cons((288230376755691520 | hdr), acc))
                    } else {
                        xa_stream_fn_pass2_loop(rest, al_wrap((va + 3)), gtbl, ltbl, brflags, cons((216172782113783808 | hdr), acc))
                    }
                } else if ((disp >= -128) && (disp <= 127)) {
                    let h3 = (hdr | 4194304);
                    if al_truthy(&(hassib)) {
                        xa_stream_fn_pass2_loop(rest, al_wrap((va + 5)), gtbl, ltbl, brflags, cons((360287970793619456 | (h3 | al_wrap(((disp & 255) << 32)))), acc))
                    } else {
                        xa_stream_fn_pass2_loop(rest, al_wrap((va + 4)), gtbl, ltbl, brflags, cons((288230376151711744 | (h3 | al_wrap(((disp & 255) << 24)))), acc))
                    }
                } else {
                    let d32 = (xa_chk_i32(disp, "mem32") & 4294967295);
                    let h3 = (hdr | 8388608);
                    if al_truthy(&(hassib)) {
                        xa_stream_fn_pass2_loop(rest, al_wrap((va + 8)), gtbl, ltbl, brflags, cons((360287970189639716 | al_wrap((d32 << 8))), cons((216172782113783808 | h3), acc)))
                    } else {
                        xa_stream_fn_pass2_loop(rest, al_wrap((va + 7)), gtbl, ltbl, brflags, cons((504403158265495552 | (h3 | al_wrap((d32 << 24)))), acc))
                    }
                }
            }
            4 => {
                let t1 = tail(ins);
                let dst = head(t1);
                let imm = head(tail(t1));
                let hi = xa_reg_hi(dst);
                let dlo = xa_reg_lo(dst);
                if al_truthy(&(xa_u32_fits(imm))) {
                    let opb = al_wrap((184 + dlo));
                    if (hi == 1) {
                        xa_stream_fn_pass2_loop(rest, al_wrap((va + 6)), gtbl, ltbl, brflags, cons((432345564227567681 | (al_wrap((opb << 8)) | al_wrap((imm << 16)))), acc))
                    } else {
                        xa_stream_fn_pass2_loop(rest, al_wrap((va + 5)), gtbl, ltbl, brflags, cons((360287970189639680 | (opb | al_wrap((imm << 8)))), acc))
                    }
                } else {
                    let rex = xa_rex_b(hi);
                    if al_truthy(&(xa_i32_fits(imm))) {
                        xa_stream_fn_pass2_loop(rest, al_wrap((va + 7)), gtbl, ltbl, brflags, cons(
                            (504403158265546496 | (rex | (al_wrap((xa_modrm(3, 0, dlo) << 16)) | al_wrap(((imm & 4294967295) << 24))))),
                            acc
                        ))
                    } else {
                        xa_stream_fn_pass2_loop(rest, al_wrap((va + 10)), gtbl, ltbl, brflags, xa_push_u64_raw(imm, cons(xa_pk2(rex, al_wrap((184 + dlo))), acc)))
                    }
                }
            }
            5 => {
                let t1 = tail(ins);
                let cc = head(t1);
                let lbl = head(tail(t1));
                let issh = (if pairp(brflags) { head(brflags) } else { None });
                let nbr = (if pairp(brflags) { tail(brflags) } else { None });
                if al_truthy(&(issh)) {
                    xa_stream_fn_pass2_loop(rest, al_wrap((va + 2)), gtbl, ltbl, nbr, xa_enc_jccs_raw(cc, lbl, va, (if numberp(lbl) { ltbl } else { gtbl }), acc))
                } else {
                    xa_stream_fn_pass2_loop(rest, al_wrap((va + 6)), gtbl, ltbl, nbr, xa_stream_enc_jcc(cc, lbl, va, (if numberp(lbl) { ltbl } else { gtbl }), acc))
                }
            }
            6 => {
                let t1 = tail(ins);
                let cc = head(t1);
                let lbl = head(tail(t1));
                xa_stream_fn_pass2_loop(rest, al_wrap((va + 2)), gtbl, ltbl, brflags, xa_enc_jccs_raw(cc, lbl, va, (if numberp(lbl) { ltbl } else { gtbl }), acc))
            }
            7 => {
                let lbl = head(tail(ins));
                let issh = (if pairp(brflags) { head(brflags) } else { None });
                let nbr = (if pairp(brflags) { tail(brflags) } else { None });
                if al_truthy(&(issh)) {
                    xa_stream_fn_pass2_loop(rest, al_wrap((va + 2)), gtbl, ltbl, nbr, xa_enc_jmps_raw_to(lbl, va, (if numberp(lbl) { ltbl } else { gtbl }), acc))
                } else {
                    xa_stream_fn_pass2_loop(rest, al_wrap((va + 5)), gtbl, ltbl, nbr, xa_stream_enc_rel5(233, lbl, va, (if numberp(lbl) { ltbl } else { gtbl }), acc))
                }
            }
            8 => {
                let lbl = head(tail(ins));
                xa_stream_fn_pass2_loop(rest, al_wrap((va + 2)), gtbl, ltbl, brflags, xa_enc_jmps_raw_to(lbl, va, (if numberp(lbl) { ltbl } else { gtbl }), acc))
            }
            9 => {
                let lbl = head(tail(ins));
                xa_stream_fn_pass2_loop(rest, al_wrap((va + 5)), gtbl, ltbl, brflags, xa_stream_enc_rel5(232, lbl, va, (if numberp(lbl) { ltbl } else { gtbl }), acc))
            }
            10 | 11 | 12 | 31 | 32 | 33 | 266 => {
                let args = tail(ins);
                let dst = head(args);
                let imm = head(tail(args));
                xa_stream_fn_pass2_loop(rest, al_wrap((va + (if (op == 266) { xa_add32ri_size(dst, imm) } else { xa_aluri_size(dst, imm) }))), gtbl, ltbl, brflags, if (op == 266) {
                    xa_enc_add32ri_raw(dst, imm, acc)
                } else {
                    xa_enc_aluri_raw(op, dst, imm, acc)
                })
            }
            13 => {
                let t1 = tail(ins);
                let dst = head(t1);
                let imm = head(tail(t1));
                if ((imm >= 0) && (imm <= 127)) {
                    if (dst == 0) {
                        xa_stream_fn_pass2_loop(rest, al_wrap((va + 2)), gtbl, ltbl, brflags, cons(xa_pk2(168, imm), acc))
                    } else if (dst <= 3) {
                        xa_stream_fn_pass2_loop(rest, al_wrap((va + 3)), gtbl, ltbl, brflags, cons((216172782113784054 | (al_wrap((xa_modrm(3, 0, dst) << 8)) | al_wrap((imm << 16)))), acc))
                    } else if (dst <= 7) {
                        xa_stream_fn_pass2_loop(rest, al_wrap((va + 4)), gtbl, ltbl, brflags, cons((288230376151774784 | (al_wrap((xa_modrm(3, 0, dst) << 16)) | al_wrap((imm << 24)))), acc))
                    } else {
                        xa_stream_fn_pass2_loop(rest, al_wrap((va + 4)), gtbl, ltbl, brflags, cons(
                            (288230376151774785 | (al_wrap((xa_modrm(3, 0, xa_reg_lo(dst)) << 16)) | al_wrap((imm << 24)))),
                            acc
                        ))
                    }
                } else {
                    let rex = xa_rex_b(xa_reg_hi(dst));
                    let mrm = xa_modrm(3, 0, xa_reg_lo(dst));
                    xa_stream_fn_pass2_loop(rest, al_wrap((va + 7)), gtbl, ltbl, brflags, cons(
                        (504403158265558784 | (rex | (al_wrap((mrm << 16)) | al_wrap(((xa_chk_i32(imm, "test-ri") & 4294967295) << 24))))),
                        acc
                    ))
                }
            }
            15 => {
                let t1 = tail(ins);
                let r = head(t1);
                let lbl = head(tail(t1));
                xa_stream_fn_pass2_loop(rest, al_wrap((va + 7)), gtbl, ltbl, brflags, xa_stream_enc_ripop(141, r, lbl, va, (if numberp(lbl) { ltbl } else { gtbl }), acc))
            }
            16 => {
                let t1 = tail(ins);
                let r = head(t1);
                let lbl = head(tail(t1));
                xa_stream_fn_pass2_loop(rest, al_wrap((va + 7)), gtbl, ltbl, brflags, xa_stream_enc_ripop(139, r, lbl, va, (if numberp(lbl) { ltbl } else { gtbl }), acc))
            }
            17 => {
                let t1 = tail(ins);
                let lbl = head(t1);
                let r = head(tail(t1));
                xa_stream_fn_pass2_loop(rest, al_wrap((va + 7)), gtbl, ltbl, brflags, xa_stream_enc_ripop(137, r, lbl, va, (if numberp(lbl) { ltbl } else { gtbl }), acc))
            }
            18 => {
                let r = head(tail(ins));
                let hi = xa_reg_hi(r);
                let opb = al_wrap((80 + xa_reg_lo(r)));
                if (hi == 1) {
                    xa_stream_fn_pass2_loop(rest, al_wrap((va + 2)), gtbl, ltbl, brflags, cons((144115188075855937 | al_wrap((opb << 8))), acc))
                } else {
                    xa_stream_fn_pass2_loop(rest, al_wrap((va + 1)), gtbl, ltbl, brflags, cons((72057594037927936 | opb), acc))
                }
            }
            19 => {
                let r = head(tail(ins));
                let hi = xa_reg_hi(r);
                let opb = al_wrap((88 + xa_reg_lo(r)));
                if (hi == 1) {
                    xa_stream_fn_pass2_loop(rest, al_wrap((va + 2)), gtbl, ltbl, brflags, cons((144115188075855937 | al_wrap((opb << 8))), acc))
                } else {
                    xa_stream_fn_pass2_loop(rest, al_wrap((va + 1)), gtbl, ltbl, brflags, cons((72057594037927936 | opb), acc))
                }
            }
            21 => {
                xa_stream_fn_pass2_loop(rest, al_wrap((va + 1)), gtbl, ltbl, brflags, cons(72057594037928131, acc))
            }
            22 | 23 | 24 | 25 | 26 | 27 | 28 | 29 | 30 => {
                let fields = tail(ins);
                xa_stream_fn_pass2_loop(rest, al_wrap((va + 3)), gtbl, ltbl, brflags, cons(xa_enc_rr_word(xa_alu_rr_opcode(op), head(fields), head(tail(fields))), acc))
            }
            34 | 35 | 36 => {
                let args = tail(ins);
                let dst = head(args);
                let cnt = head(tail(args));
                xa_stream_fn_pass2_loop(rest, al_wrap((va + xa_shiftri_size(cnt))), gtbl, ltbl, brflags, xa_enc_shiftr_raw(op, dst, cnt, acc))
            }
            37 => {
                let t1 = tail(ins);
                xa_stream_fn_pass2_loop(rest, al_wrap((va + 4)), gtbl, ltbl, brflags, xa_enc_imulrr_raw(head(t1), head(tail(t1)), acc))
            }
            _ => {
                let sz = xa_inst_size(ins, va);
                let nacc = xa_stream_fn_enc_inst(ins, va, gtbl, ltbl, acc);
                xa_stream_fn_pass2_loop(rest, al_wrap((va + sz)), gtbl, ltbl, brflags, nacc)
            }
        }
    }
}

/// Fallback pass-2 loop for rare unaligned `vbase` values where `align8`/`align16` padding depends on `pos` rather than `vbase + pos`.
pub fn xa_stream_fn_pass2_unaligned(insts: Val, pos: Val, vbase: Val, gtbl: Val, ltbl: Val, brflags: Val, acc: Val) -> Val {
    if insts.is_none() {
        acc
    } else {
        let ins = head(insts);
        let rest = tail(insts);
        let op = head(ins);
        let va = al_wrap((vbase + pos));
        match op {
            50 => {
                let pad = xa_align8_pad(pos);
                xa_stream_fn_pass2_unaligned(rest, al_wrap((pos + pad)), vbase, gtbl, ltbl, brflags, xa_push_zeros_raw(pad, acc))
            }
            51 | 191 | 267 => {
                let pad = if (op == 51) {
                    xa_align16_pad(pos)
                } else {
                    xa_align_op_pad(ins, pos, (if (op == 267) { 63 } else { 31 }))
                };
                xa_stream_fn_pass2_unaligned(rest, al_wrap((pos + pad)), vbase, gtbl, ltbl, brflags, xa_push_nops_raw(pad, acc))
            }
            5 => {
                let t1 = tail(ins);
                let cc = head(t1);
                let lbl = head(tail(t1));
                let issh = (if pairp(brflags) { head(brflags) } else { None });
                let nbr = (if pairp(brflags) { tail(brflags) } else { None });
                if al_truthy(&(issh)) {
                    xa_stream_fn_pass2_unaligned(rest, al_wrap((pos + 2)), vbase, gtbl, ltbl, nbr, xa_enc_jccs_raw(cc, lbl, va, (if numberp(lbl) { ltbl } else { gtbl }), acc))
                } else {
                    xa_stream_fn_pass2_unaligned(rest, al_wrap((pos + 6)), vbase, gtbl, ltbl, nbr, xa_stream_enc_jcc(cc, lbl, va, (if numberp(lbl) { ltbl } else { gtbl }), acc))
                }
            }
            7 => {
                let lbl = head(tail(ins));
                let issh = (if pairp(brflags) { head(brflags) } else { None });
                let nbr = (if pairp(brflags) { tail(brflags) } else { None });
                if al_truthy(&(issh)) {
                    xa_stream_fn_pass2_unaligned(rest, al_wrap((pos + 2)), vbase, gtbl, ltbl, nbr, xa_enc_jmps_raw_to(lbl, va, (if numberp(lbl) { ltbl } else { gtbl }), acc))
                } else {
                    xa_stream_fn_pass2_unaligned(rest, al_wrap((pos + 5)), vbase, gtbl, ltbl, nbr, xa_stream_enc_rel5(233, lbl, va, (if numberp(lbl) { ltbl } else { gtbl }), acc))
                }
            }
            _ => {
                let sz = xa_inst_size(ins, pos);
                let nacc = xa_stream_fn_enc_inst(ins, va, gtbl, ltbl, acc);
                xa_stream_fn_pass2_unaligned(rest, al_wrap((pos + sz)), vbase, gtbl, ltbl, brflags, nacc)
            }
        }
    }
}

/// Return the required base-alignment mask (`15`, `31`, or `63`) for `insts` to use the vaddr-aligned pass-2 fast path.
pub fn xa_align_req_mask(insts: Val, m: i64) -> i64 {
    if insts.is_none() {
        m
    } else {
        let op = head(head(insts));
        if (op == 267) {
            63
        } else if (op == 191) {
            xa_align_req_mask(tail(insts), 31)
        } else {
            xa_align_req_mask(tail(insts), m)
        }
    }
}

/// Dispatch pass-2 encoding to the aligned fast path (when `vbase` satisfies `xa-align-req-mask`) or unaligned fallback.
pub fn xa_stream_fn_pass2(insts: Val, pos: Val, vbase: Val, gtbl: Val, ltbl: Val, brflags: Val, acc: Val) -> Val {
    if (((vbase & 63) == 0) || ((vbase & xa_align_req_mask(insts, 15)) == 0)) {
        xa_stream_fn_pass2_loop(insts, al_wrap((vbase + pos)), gtbl, ltbl, brflags, acc)
    } else {
        xa_stream_fn_pass2_unaligned(insts, pos, vbase, gtbl, ltbl, brflags, acc)
    }
}

/// Per-function streaming assembler: runs pass-1 sizing (normalizing symbolic IR on demand), applies fast-path
/// or relaxed label layout, and encodes pass-2 bytes.
pub fn xa_stream_add_fn_ir_norm(ninsts: Val, pos: Val, vbase: Val, gtbl: Val, acc: Val) -> Val {
    let p1 = xa_stream_pass1_align_fn(ninsts, pos, 0, None, 0);
    if p1.is_none() {
        xa_stream_add_fn_ir_norm(xa_norm_insts_loop(ninsts, None), pos, vbase, gtbl, acc)
    } else {
        let endpos = nth(0, p1);
        let tailrun = nth(1, p1);
        let evts = nth(2, p1);
        let nlbls = nth(3, p1);
        let hasbr = nth(4, p1);
        if (nlbls == 0) {
            vec![endpos, gtbl, xa_stream_fn_pass2(ninsts, pos, vbase, gtbl, None, None, acc)]
        } else if hasbr.is_none() {
            let fevts = reverse(evts);
            let usemap = (nlbls > 8);
            let tp = xa_apply_evts_nobr(fevts, vbase, usemap, gtbl, (if al_truthy(&(usemap)) { HashMap::new() } else { None }));
            let gtbl1 = head(tp);
            let ltbl1 = tail(tp);
            let nacc = xa_stream_fn_pass2(ninsts, pos, vbase, gtbl1, ltbl1, None, acc);
            vec![endpos, gtbl1, nacc]
        } else {
            let fevts = reverse(evts);
            let usemap = (nlbls > 8);
            let tbla = if al_truthy(&(usemap)) {
                xa_build_tbla_map(fevts, HashMap::new())
            } else {
                xa_build_tbla_alist(fevts, None)
            };
            let rel = xa_relax_fn_events(fevts, pos, vbase, tbla, usemap, gtbl, (if al_truthy(&(usemap)) { HashMap::new() } else { None }), None);
            let newpos = al_wrap((head(rel) + tailrun));
            let gtbl1 = nth(1, rel);
            let ltbl1 = nth(2, rel);
            let brflags = nth(3, rel);
            let nacc = xa_stream_fn_pass2(ninsts, pos, vbase, gtbl1, ltbl1, brflags, acc);
            vec![newpos, gtbl1, nacc]
        }
    }
}

/// Relax and stream-encode one function's IR without polluting the global label table with numeric local labels.
pub fn xa_stream_add_fn_ir(insts: Val, vbase: Val, sst: Val) -> Val {
    xa_stream_add_fn_ir_norm(xa_x64_compact_tc_stores(xa_norm_insts(insts)), head(sst), vbase, nth(1, sst), nth(2, sst))
}

/// Resolves reversed XAO chunk relocations against the final label table into an `i64-vec` of
/// `(fwd-idx, packed-rel32)` patches, failing on unknown labels or `i32` overflow.
pub fn xa_stream_resolve_rels_rev(rrels: Val, last: Val, cvbase: Val, tbl: Val, acc: Val) -> Val {
    if rrels.is_none() {
        acc.clone()
    } else {
        let rent = head(rrels);
        let fwd_idx = al_wrap((last - head(rent)));
        let el = tail(rent);
        let lbl = head(el);
        let dst = tbl.get(lbl);
        if dst.is_none() {
            panic!("{}", concat("Unknown x86 label: ", xa_gas_lbl(lbl)));
        } else {
            let nxt = al_wrap((cvbase + tail(el)));
            let rel = al_wrap((dst - nxt));
            if ((rel >= -2147483648) && (rel <= 2147483647)) {
                let pk = (288230376151711744 | (rel & 4294967295));
                xa_stream_resolve_rels_rev(tail(rrels), last, cvbase, tbl, cons(fwd_idx, cons(pk, acc)))
            } else {
                panic!("{}", concat("32-bit immediate/disp/rel out of range: ", xa_gas_lbl(lbl)));
            }
        }
    }
}

/// Resolve deferred relocations for a pre-assembled XAO cache chunk into an i64-vec of (idx, packed-rel32) patches.
pub fn xa_stream_resolve_rels(rels: Val, last: Val, cvbase: Val, tbl: Val, acc: Val) -> Val {
    if rels.is_none() {
        None.clone()
    } else if tbl.is_none() {
        panic!("{}", concat("Unknown x86 label: ", xa_gas_lbl(head(tail(head(rels))))));
    } else {
        xa_stream_resolve_rels_rev(reverse(rels), last, cvbase, tbl, None)
    }
}

/// Produce a patched (pvec rvec) pair for an XAO cached code chunk against the final global label map.
pub fn xa_stream_resolve_chunk(el: Val, tbl: Val) -> Val {
    let pvec = al_at(el, 0);
    let plen = al_at(el, 1);
    let rels = al_at(el, 2);
    let cvbase = al_at(el, 3);
    let rvec = xa_stream_resolve_rels(rels, al_wrap((plen - 1)), cvbase, tbl, None);
    vec![pvec, rvec]
}

/// Resolve one deferred streaming (label . next-vaddr) pair into a packed 4-byte rel32 chunk.
pub fn xa_stream_resolve_ref(el: Val, rem: Val, tbl: Val, out: Val) -> Val {
    let lbl = head(el);
    let dst = xa_lookup_label(lbl, tbl);
    let nxt = tail(el);
    let rel = xa_chk_i32_lbl(al_wrap((dst - nxt)), lbl);
    let pk = xa_pk_u32(rel);
    xa_stream_resolve_loop(rem, tbl, cons(pk, out))
}

/// Worker resolving one `(el . tbl)` chunk-relocation task in parallel. It returns only the patch `i64-vec`: the code
/// `pvec` stays in the parent heap (the parent pairs them), so the worker result transfer never copies chunk code.
pub fn xa_stream_resolve_chunk_task(task: Val) -> Val {
    let el = head(task);
    xa_stream_resolve_rels(al_at(el, 2), al_wrap((al_at(el, 1) - 1)), al_at(el, 3), tail(task), None)
}

/// Collect all deferred XAO/parallel chunk vectors from `revacc` into a reverse task list for parallel resolution.
pub fn xa_stream_collect_vec_tasks(revacc: Val, tbl: Val, cnt: Val, acc: Val) -> Val {
    if revacc.is_none() {
        cons(cnt, acc)
    } else {
        let el = head(revacc);
        if vecp(el) {
            xa_stream_collect_vec_tasks(tail(revacc), tbl, al_wrap((cnt + 1)), cons(cons(el, tbl), acc))
        } else {
            xa_stream_collect_vec_tasks(tail(revacc), tbl, cnt, acc)
        }
    }
}

/// Convert a list of tasks into a vector for `pmap-vec`.
pub fn xa_stream_tasks_to_vec(xs: Val) -> Val {
    if xs.is_none() {
        vec![]
    } else {
        apply(vec, xs)
    }
}

/// Reverse the streaming chunk accumulator while pairing each chunk's code with its pre-resolved patch vector and
/// patching scalar rel32 refs.
pub fn xa_stream_resolve_par_loop(revacc: Val, tbl: Val, res_vec: Val, vidx: Val, out: Val) -> Val {
    if revacc.is_none() {
        out
    } else {
        let el = head(revacc);
        if pairp(el) {
            let lbl = head(el);
            let dst = xa_lookup_label(lbl, tbl);
            let nxt = tail(el);
            let rel = xa_chk_i32_lbl(al_wrap((dst - nxt)), lbl);
            let pk = xa_pk_u32(rel);
            xa_stream_resolve_par_loop(tail(revacc), tbl, res_vec, vidx, cons(pk, out))
        } else if vecp(el) {
            xa_stream_resolve_par_loop(tail(revacc), tbl, res_vec, al_wrap((vidx + 1)), cons(vec![al_at(el, 0), al_at(res_vec, vidx)], out))
        } else {
            xa_stream_resolve_par_loop(tail(revacc), tbl, res_vec, vidx, cons(el, out))
        }
    }
}

/// Resolve code chunks into the existing forward data tail, parallelizing when at least four vectors exist.
pub fn xa_stream_resolve_all(revacc: Val, tbl: Val, out: Val) -> Val {
    let vc = xa_stream_collect_vec_tasks(revacc, tbl, 0, None);
    let cnt = head(vc);
    if (cnt >= 4) {
        let tasks = xa_stream_tasks_to_vec(reverse(tail(vc)));
        let res_vec = pmap_vec(xa_stream_resolve_chunk_task, tasks);
        xa_stream_resolve_par_loop(revacc, tbl, res_vec, 0, out)
    } else {
        xa_stream_resolve_loop(revacc, tbl, out)
    }
}

/// Reverse the streaming chunk accumulator while patching every deferred relocation and XAO chunk vector.
pub fn xa_stream_resolve_loop(revacc: Val, tbl: Val, out: Val) -> Val {
    if revacc.is_none() {
        out
    } else {
        let el = head(revacc);
        if pairp(el) {
            xa_stream_resolve_ref(el, tail(revacc), tbl, out)
        } else if vecp(el) {
            xa_stream_resolve_loop(tail(revacc), tbl, cons(xa_stream_resolve_chunk(el, tbl), out))
        } else {
            xa_stream_resolve_loop(tail(revacc), tbl, cons(el, out))
        }
    }
}

/// Only standalone runtime buffers may move. Other zero runs can be string padding, parts of
/// initialized records, or members of a range traversed through start/end labels.
pub fn xa_rt_bss_buffer_p(lbl: Val) -> Val {
    (
        (lbl == "rt_actor_buckets") ||
        (
            (lbl == "rt_pool_l0_inline_job") ||
            (
                (lbl == "rt_pool_l1_inline_job") ||
                (
                    (lbl == "rt_peer_buckets") ||
                    (
                        (lbl == "rt_conn_pend") ||
                        (
                            (lbl == "rt_hs_slots") ||
                            (
                                (lbl == "rt_unix_fd_tab") ||
                                (
                                    (lbl == "rt_shm_tab") ||
                                    (
                                        (lbl == "rt_proc_tab") ||
                                        (
                                            (lbl == "rt_mmap_tab") ||
                                            (
                                                (lbl == "rt_uring_tab") ||
                                                (
                                                    (lbl == "rt_pal_futex_table") ||
                                                    (
                                                        (lbl == "rt_lib_init_errbuf") ||
                                                        ((lbl == "rt_lib_pool_thr") || ((lbl == "rt_slab_pool") || (lbl == "xa_qs_cells")))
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

/// Recognize an optional alignment before the next object in either target's data IR.
// local
fn xa_rt_bss_next_label_p(forms: Val, label_op: Val) -> Val {
    let op = caar(forms);
    (
        forms.is_none() ||
        (
            al_eq(op, label_op) ||
            (
                (al_eq(op, 50) || (al_eq(op, 51) || (al_eq(op, sym("align8")) || al_eq(op, sym("align16"))))) &&
                al_eq(head(head(tail(forms))), label_op)
            )
        )
    )
}

/// Collect NOBITS offsets without encoding zero bytes. Only remove whole aligned-size runs,
/// so every remaining directive sees the same offset modulo the strongest data alignment (16).
// local
fn xa_rt_bss_split_loop(forms: Val, label_op: Val, zero_op: Val, acc: Val, size: Val, labels: Val) -> Val {
    if forms.is_none() {
        cons(reverse(acc), cons(size, reverse(labels)))
    } else {
        let f = head(forms);
        let rem = tail(forms);
        let z = head(rem);
        let n = (if (al_eq(head(f), label_op) && al_eq(head(z), zero_op)) { nth(1, z) } else { 0 });
        if ((n > 0) &&
            ((n & 15) == 0) &&
            al_truthy(&(xa_rt_bss_buffer_p(nth(1, f)))) &&
            (!(al_eq(caar(acc), label_op))) &&
            al_truthy(&(xa_rt_bss_next_label_p(tail(rem), label_op)))) {
            xa_rt_bss_split_loop(tail(rem), label_op, zero_op, acc, al_wrap((size + n)), cons(cons(nth(1, f), size), labels))
        } else {
            xa_rt_bss_split_loop(rem, label_op, zero_op, cons(f, acc), size, labels)
        }
    }
}

/// Partition the runtime data IR before layout, returning (file-forms bss-size . bss-label-offsets).
pub fn xa_rt_bss_split(forms: Val, label_op: Val, zero_op: Val) -> Val {
    xa_rt_bss_split_loop(forms, label_op, zero_op, None, 0, None)
}

/// Bind the relocated zero-buffer labels in a static address table or an object offset map.
pub fn xa_rt_bss_bind_labels(labels: Val, base: Val, tbl: Val) -> Val {
    if labels.is_none() {
        tbl
    } else {
        let lbl_off = head(labels);
        xa_rt_bss_bind_labels(tail(labels), base, xa_lbl_put(head(lbl_off), al_wrap((base + tail(lbl_off))), tbl))
    }
}

/// Finalize a streaming assembler session with .data/.bss layout, ELF64 headers, and relocation patching; a non-nil
/// `note-desc` adds the AIR JIT capability PT_NOTE (the stream must then start at `xa-elf-air-jit-code-off`).
pub fn xa_stream_finish_elf_opts(sst: Val, rtdata: Val, udata: Val, bsssize: Val, note_desc: Val) -> Val {
    al_at(xa_stream_finish_elf_parts(sst, rtdata, udata, bsssize, note_desc), 0)
}

/// `xa-stream-finish-elf-opts` that also returns the final layout, `#(elf labels code-end data-off data-size
/// data-memsize note-p)`: elf is the packed image and labels the final label -> address table, from which a `-g`
/// build (src/xa_dwarf.aln) describes the unchanged image.
pub fn xa_stream_finish_elf_parts(sst: Val, rtdata: Val, udata: Val, bsssize: Val, note_desc: Val) -> Val {
    let vbase = 4194304;
    let codeend = head(sst);
    let tbl1 = nth(1, sst);
    let codeacc = nth(2, sst);
    let dataoff = xa_page_align(codeend);
    let datavaddr = (vbase + dataoff);
    let rt_split = xa_rt_bss_split(rtdata, 0, 49);
    let u_split = xa_rt_bss_split(udata, 0, 49);
    let prd = xa_pass1_data(head(rt_split), 0, datavaddr, tbl1);
    let rtnorm = head(prd);
    let rtdsz = head(tail(prd));
    let pud = xa_pass1_data(head(u_split), rtdsz, datavaddr, tail(tail(prd)));
    let unorm = head(pud);
    let datasz = head(tail(pud));
    let tbl2 = tail(tail(pud));
    let bssbase = al_wrap((datasz + xa_align8_pad(datasz)));
    let bssend = al_wrap((bssbase + bsssize));
    let rt_bss_size = head(tail(rt_split));
    let rt_bss_base = (if (rt_bss_size == 0) { bssend } else { al_wrap((bssend + xa_align16_pad(bssend))) });
    let u_bss_size = head(tail(u_split));
    let u_bss_base = {
        let e = al_wrap((rt_bss_base + rt_bss_size));
        if (u_bss_size == 0) {
            e
        } else {
            al_wrap((e + xa_align16_pad(e)))
        }
    };
    let tbl3a = xa_rt_bss_bind_labels(tail(tail(rt_split)), al_wrap((datavaddr + rt_bss_base)), xa_lbl_put("xa_bss_base", al_wrap((datavaddr + bssbase)), tbl2));
    let tbl3 = xa_rt_bss_bind_labels(tail(tail(u_split)), al_wrap((datavaddr + u_bss_base)), tbl3a);
    let entry = xa_lookup_label("_start", tbl3);
    let dmemsz = al_wrap((u_bss_base + u_bss_size));
    let padlen = (dataoff - codeend);
    let r5a = xa_pass2_raw_loop(rtnorm, 0, datavaddr, tbl3, None);
    let r5 = xa_pass2_raw_loop(unorm, rtdsz, datavaddr, tbl3, r5a);
    let datachunks = reverse(r5);
    let bodychunks = xa_stream_resolve_all(codeacc, tbl3, xa_push_zeros_raw(padlen, datachunks));
    let note_p = (!note_desc.is_none());
    let h0 = xa_push_elf_ehdr_phnum_raw(entry, (if al_truthy(&(note_p)) { 3 } else { 2 }), None);
    let h1 = xa_push_elf_phdr_raw(5, 0, vbase, codeend, codeend, h0);
    let h2 = xa_push_elf_phdr_raw(6, dataoff, datavaddr, datasz, dmemsz, h1);
    let h3 = xa_push_zeros_raw(xa_elf_hdr_pad((if al_truthy(&(note_p)) { xa_elf_air_jit_code_off() } else { xa_elf_code_off() }), (if al_truthy(&(note_p)) { 272 } else { 176 })), (if al_truthy(&(note_p)) { xa_push_air_jit_note_raw(vbase, note_desc, h2) } else { h2 }));
    let chunks = xa_rev_prepend(h3, bodychunks);
    let totbytes = (dataoff + datasz);
    vec![cons(totbytes, chunks), tbl3, codeend, dataoff, datasz, dmemsz, note_p]
}

/// Finalize a streaming W^X JIT session with page-aligned user data, relocation patching, and export addresses.
pub fn xa_stream_finish_jit(sst: Val, udata: Val, jitvbase: Val) -> Val {
    let codeend = head(sst);
    let tbl1 = nth(1, sst);
    let codeacc = nth(2, sst);
    let dnorm = xa_norm_insts(udata);
    let dataoff = xa_page_align(codeend);
    let datavaddr = (jitvbase + dataoff);
    let p1d = xa_pass1_loop(dnorm, 0, datavaddr, tbl1);
    let datasz = head(p1d);
    let tbl2 = tail(p1d);
    let initaddr = xa_lookup_label("xa_init_program", tbl2);
    let expaddr = xa_lookup_label("xa_exports_table", tbl2);
    let gsaddr = xa_lookup_label("xa_user_globals_start", tbl2);
    let geaddr = xa_lookup_label("xa_user_globals_end", tbl2);
    let padlen = (dataoff - codeend);
    let r2 = xa_push_zeros_raw(padlen, codeacc);
    let r3 = xa_pass2_raw_loop(dnorm, 0, datavaddr, tbl2, r2);
    let chunks = xa_stream_resolve_loop(r3, tbl2, None);
    let totbytes = (dataoff + datasz);
    vec![totbytes, dataoff, initaddr, expaddr, gsaddr, geaddr, chunks]
}

/// Decode cnt packed little-endian bytes from a fixnum chunk into lowercase hex text.
pub fn xa_pk_hex_loop(val: i64, cnt: i64, acc: XaIrStrList) -> String {
    if (cnt <= 0) {
        xa_join_rev(acc)
    } else {
        let b = (val & 255);
        let nxt = (val >> 8);
        xa_pk_hex_loop(nxt, al_wrap((cnt - 1)), cons(xa_hex_byte(b), acc))
    }
}

/// Hex-render an XAO i64-vec chunk while splicing patched relocation words from rvec in index order.
pub fn xa_pvec_chunk_hex_loop(pvec: Vec<i64>, plen: i64, rvec: Vec<i64>, rlen: i64, pi: i64, ri: i64, acc: XaIrStrList) -> String {
    if (pi >= plen) {
        xa_join_rev(acc)
    } else {
        let has_rel = ((ri < rlen) && (pi == al_vec_ref(rvec, ri)));
        let v = (if al_truthy(&(has_rel)) { al_vec_ref(rvec, al_wrap((ri + 1))) } else { al_vec_ref(pvec, pi) });
        let nri = (if al_truthy(&(has_rel)) { al_wrap((ri + 2)) } else { ri });
        let h = (if (v < 0) { xa_hex_zeros_loop((0 - v), None) } else { xa_pk_hex_loop(v, (v >> 56), None) });
        xa_pvec_chunk_hex_loop(pvec, plen, rvec, rlen, al_wrap((pi + 1)), nri, cons(h, acc))
    }
}

/// Convert any emitted chunk form (string, XAO patch vector, negative zero-run, or packed fixnum) to hex.
pub fn xa_chunk_to_hex(ch: Val) -> String {
    if stringp(ch) {
        xa_hex_ascii(ch)
    } else if vecp(ch) {
        let pvec = al_at(ch, 0);
        let rvec = al_at(ch, 1);
        xa_pvec_chunk_hex_loop(pvec, pvec.len(), rvec, rvec.len(), 0, 0, None)
    } else if (ch < 0) {
        xa_hex_zeros_loop((0 - ch), None)
    } else {
        let cnt = (ch >> 56);
        xa_pk_hex_loop(ch, cnt, None)
    }
}

/// Tail-recursively convert an entire packed ELF chunk list into one hex string.
pub fn xa_chunks_to_hex_loop(xs: Vec<Val>, acc: XaIrStrList) -> String {
    if xs.is_none() {
        xa_join_rev(acc)
    } else {
        xa_chunks_to_hex_loop(tail(xs), cons(xa_chunk_to_hex(head(xs)), acc))
    }
}

/// Tail-recursively convert packed ELF chunks into hex strings, joining into one string when total hex length fits
/// within the 64 MiB string limit, else returning the forward list of hex chunk strings for streaming `--out-elf-hex`.
pub fn xa_chunks_to_hex_safe_loop(xs: Vec<Val>, tot: i64, acc: XaIrStrList) -> Val {
    if xs.is_none() {
        if (tot <= 67108864) {
            xa_join_rev(acc)
        } else {
            reverse(acc)
        }
    } else {
        let h = xa_chunk_to_hex(head(xs));
        xa_chunks_to_hex_safe_loop(tail(xs), (tot + h.len()), cons(h, acc))
    }
}

/// Convert packed ELF chunks to one hex string (<= 32 MiB ELF) or a list of hex chunk strings (> 32 MiB ELF).
pub fn xa_chunks_to_hex_safe(xs: Vec<Val>) -> Val {
    xa_chunks_to_hex_safe_loop(xs, 0, None)
}

/// Unpack cnt little-endian bytes from a packed fixnum chunk onto reversed byte list acc.
pub fn xa_obj_unpack_pk(val: Val, cnt: Val, acc: Val) -> Val {
    if (cnt <= 0) {
        acc
    } else {
        xa_obj_unpack_pk((val >> 8), al_wrap((cnt - 1)), cons((val & 255), acc))
    }
}

/// Push raw bytes of string s[i..lim) onto reversed byte list acc.
pub fn xa_obj_unpack_str(s: Val, i: Val, lim: Val, acc: Val) -> Val {
    if (i >= lim) {
        acc
    } else {
        xa_obj_unpack_str(s, al_wrap((i + 1)), lim, cons(al_at(s, i), acc))
    }
}

/// Convert a forward-ordered list of packed IR byte chunks into a forward byte list (0..255).
pub fn xa_obj_unpack_chunks_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ch = head(xs);
        xa_obj_unpack_chunks_loop(tail(xs), (if stringp(ch) { xa_obj_unpack_str(ch, 0, ch.len(), acc) } else { (if (ch < 0) { xa_gcd_zeros((0 - ch), acc) } else { xa_obj_unpack_pk(ch, (ch >> 56), acc) }) }))
    }
}

/// Grow zero padding geometrically so a large .zero form never allocates one cell per byte.
// local
fn xa_obj_zero_str_loop(n: Val, zeros: Val) -> Val {
    let sz = zeros.len();
    let left = al_wrap((n - sz));
    if (left == 0) {
        zeros
    } else if (left < 0) {
        (&zeros[0..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else if (left < sz) {
        concat(zeros, (&zeros[0..left] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        xa_obj_zero_str_loop(n, concat(zeros, zeros))
    }
}

/// Decode one raw-encoder chunk without exploding its packed bytes into individual cells.
// local
fn xa_obj_chunk_str(ch: Val) -> Val {
    if stringp(ch) {
        ch
    } else if (ch < 0) {
        xa_obj_zero_str_loop(al_wrap((0 - ch)), bytes_u64(0))
    } else {
        let n = (ch >> 56);
        match n {
            1 => {
                bytes_byte((ch & 255))
            }
            4 => {
                bytes_u32((ch & 4294967295))
            }
            _ => {
                (&bytes_u64(ch)[0..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            }
        }
    }
}

/// Read newest chunks first: prepending reverses each block and orders the finished blocks without another list copy.
// local
fn xa_obj_chunks_str_loop(xs: Val, blk: Val, nblk: Val, done: Val) -> Val {
    if xs.is_none() {
        bytes_concat((if blk.is_none() { done } else { cons(bytes_concat(blk), done) }))
    } else if (nblk >= 1024) {
        xa_obj_chunks_str_loop(xs, None, 0, cons(bytes_concat(blk), done))
    } else {
        xa_obj_chunks_str_loop(tail(xs), cons(xa_obj_chunk_str(head(xs)), blk), al_wrap((nblk + 1)), done)
    }
}

/// Make a flat binary section from the encoders' reversed packed chunks using Stage-0 byte primitives.
pub fn xa_obj_chunks_str(xs: Val) -> Val {
    xa_obj_chunks_str_loop(xs, None, 0, None)
}

/// Return true when label string starts with '.' (compiler-internal basic-block label).
pub fn xa_obj_dot_lbl_p(s: Val) -> Val {
    if stringp(s) {
        if (s.len() > 0) {
            if (al_at(s, 0) == 46) {
                true
            } else {
                (if (s.len() >= 5) { string_eq_at(s, 0, "xdbg_") } else { None })
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Pass 1 for relocatable .text/.data: compute section size, label map (name -> off), and ordered (name . off) list;
/// a label defined twice is a hard error (it would silently alias two symbols, e.g. an export and a trampoline).
pub fn xa_obj_x64_pass1(insts: Val, pos: Val, lmap: Val, rev_ord: Val) -> Val {
    if insts.is_none() {
        vec![pos, lmap, reverse(rev_ord)]
    } else {
        let ins = head(insts);
        let op = head(ins);
        if (op == 0) {
            let lbl = nth(1, ins);
            if lmap.contains_key(lbl) {
                panic!("{}", concat("xa-emit-x64-obj-bundle: duplicate label definition: ", lbl.to_string()));
            } else {
                xa_obj_x64_pass1(tail(insts), pos, map_put(lmap, lbl, pos), cons(cons(lbl, pos), rev_ord))
            }
        } else {
            xa_obj_x64_pass1(tail(insts), al_wrap((pos + xa_inst_size(ins, pos))), lmap, rev_ord)
        }
    }
}

/// Find the next non-dot label offset in ordered (name . off) pairs, or sec-end if none.
pub fn xa_obj_x64_next_nondot_off(ord: Val, sec_end: Val) -> Val {
    if ord.is_none() {
        sec_end
    } else if ((!stringp(head(head(ord)))) || al_truthy(&(xa_obj_dot_lbl_p(head(head(ord)))))) {
        xa_obj_x64_next_nondot_off(tail(ord), sec_end)
    } else {
        tail(head(ord))
    }
}

/// Convert ordered (name . off) pairs into local symbol definitions with accurate function/object st_size.
pub fn xa_obj_x64_mk_sec_syms(ord: Val, sec: Val, sec_end: Val, kind: Val, acc: Val) -> Val {
    if ord.is_none() {
        reverse(acc)
    } else {
        let cur = head(ord);
        let nm = head(cur);
        let off = tail(cur);
        if (!stringp(nm)) {
            xa_obj_x64_mk_sec_syms(tail(ord), sec, sec_end, kind, acc)
        } else {
            let sz = (if al_truthy(&(xa_obj_dot_lbl_p(nm))) { 0 } else { (if al_eq(kind, sym("func")) { al_wrap((xa_obj_x64_next_nondot_off(tail(ord), sec_end) - off)) } else { (if pairp(tail(ord)) { al_wrap((tail(head(tail(ord))) - off)) } else { al_wrap((sec_end - off)) }) }) });
            xa_obj_x64_mk_sec_syms(tail(ord), sec, sec_end, kind, cons(vec![nm, sec, off, (if (sz < 0) { 0 } else { sz }), kind], acc))
        }
    }
}

/// Look up which section symbol (text, data, bss, or ext) owns lbl, failing closed if undefined.
pub fn xa_obj_x64_classify_lbl(lbl: Val, text_m: Val, data_m: Val, bss_m: Val, ext_m: Val) -> Val {
    if text_m.contains_key(lbl) {
        sym("text")
    } else if data_m.contains_key(lbl) {
        sym("data")
    } else if bss_m.contains_key(lbl) {
        sym("bss")
    } else if ext_m.contains_key(lbl) {
        sym("ext")
    } else {
        panic!("{}", concat("xa-emit-x64-obj-bundle: undefined symbol reference: ", lbl));
    }
}

/// Encode a relocatable `movdqu-xrip` (op 180) and its PC32 relocation, returning `(bytes-acc . rels-acc)`.
// local
fn xa_obj_x64_enc_movdqu_xrip(ins: Val, pos: Val, sz: Val, text_m: Val, data_m: Val, bss_m: Val, ext_m: Val, bytes_acc: Val, rels_acc: Val) -> Val {
    let x = xa_chk_reg16(nth(1, ins), "movdqu-xrip");
    let lbl = nth(2, ins);
    let hi = xa_reg_hi(x);
    let mrm = xa_modrm(0, xa_reg_lo(x), 5);
    let skind = xa_obj_x64_classify_lbl(lbl, text_m, data_m, bss_m, ext_m);
    let local_p = (al_eq(skind, sym("text")) && (!stringp(lbl)));
    let disp = (if al_truthy(&(local_p)) { al_wrap((text_m.get(lbl) - al_wrap((pos + sz)))) } else { 0 });
    let pfx = (if (hi == 1) { xa_pk5(243, 68, 15, 111, mrm) } else { xa_pk4(243, 15, 111, mrm) });
    let nb = cons(xa_pk_u32(disp), cons(pfx, bytes_acc));
    let nr = if al_truthy(&(local_p)) {
        rels_acc
    } else {
        cons(
            vec![
                al_wrap((pos + (if (hi == 1) { 5 } else { 4 }))),
                sym("x64-pc32"),
                skind,
                lbl,
                0,
                al_wrap((pos + sz))
            ],
            rels_acc
        )
    };
    cons(nb, nr)
}

/// Pass 2 for relocatable .text: resolve intra-.text branches and RIP refs to gensym labels directly, record cross-section
/// RIP and external PLT32 relocs.
pub fn xa_obj_x64_pass2_code(insts: Val, pos: Val, text_m: Val, data_m: Val, bss_m: Val, ext_m: Val, bytes_acc: Val, rels_acc: Val) -> Val {
    if insts.is_none() {
        cons(bytes_acc, reverse(rels_acc))
    } else {
        let ins = head(insts);
        let op = head(ins);
        let sz = xa_inst_size(ins, pos);
        match op {
            0 => {
                xa_obj_x64_pass2_code(tail(insts), pos, text_m, data_m, bss_m, ext_m, bytes_acc, rels_acc)
            }
            7 | 9 => {
                let lbl = nth(1, ins);
                if text_m.contains_key(lbl) {
                    xa_obj_x64_pass2_code(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, xa_enc_rel5_dst((if (op == 9) { 232 } else { 233 }), lbl, text_m.get(lbl), pos, bytes_acc), rels_acc)
                } else if ext_m.contains_key(lbl) {
                    xa_obj_x64_pass2_code(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, cons(xa_pk1_u32((if (op == 9) { 232 } else { 233 }), 0), bytes_acc), cons(vec![al_wrap((pos + 1)), sym("x64-plt32"), sym("ext"), lbl, 0, al_wrap((pos + 5))], rels_acc))
                } else {
                    panic!("{}", concat("xa-emit-x64-obj-bundle: undefined call/jmp target: ", lbl));
                }
            }
            5 | 6 | 8 => {
                let lbl = (if (op == 8) { nth(1, ins) } else { nth(2, ins) });
                let dst = text_m.get(lbl);
                if dst.is_none() {
                    panic!("{}", concat("xa-emit-x64-obj-bundle: undefined intra-text branch target: ", lbl));
                } else {
                    let nb = {
                        match op {
                            5 => {
                                xa_enc_jcc_dst(nth(1, ins), lbl, dst, pos, bytes_acc)
                            }
                            6 => {
                                xa_enc_jccs_raw(nth(1, ins), lbl, pos, text_m, bytes_acc)
                            }
                            _ => {
                                xa_enc_jmps_raw_to(lbl, pos, text_m, bytes_acc)
                            }
                        }
                    };
                    xa_obj_x64_pass2_code(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, nb, rels_acc)
                }
            }
            15 | 16 | 17 => {
                let lbl = (if (op == 17) { nth(1, ins) } else { nth(2, ins) });
                let r = (if (op == 17) { nth(2, ins) } else { nth(1, ins) });
                let opc = {
                    match op {
                        15 => {
                            141
                        }
                        16 => {
                            139
                        }
                        _ => {
                            137
                        }
                    }
                };
                let skind = xa_obj_x64_classify_lbl(lbl, text_m, data_m, bss_m, ext_m);
                let local_p = (al_eq(skind, sym("text")) && (!stringp(lbl)));
                let disp = (if al_truthy(&(local_p)) { al_wrap((text_m.get(lbl) - al_wrap((pos + 7)))) } else { 0 });
                let nb = cons(xa_pk3_u32(xa_rex_w1(xa_reg_hi(r), 0), opc, xa_modrm(0, xa_reg_lo(r), 5), disp), bytes_acc);
                let nr = if al_truthy(&(local_p)) {
                    rels_acc
                } else {
                    cons(vec![al_wrap((pos + 3)), sym("x64-pc32"), skind, lbl, 0, al_wrap((pos + 7))], rels_acc)
                };
                xa_obj_x64_pass2_code(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, nb, nr)
            }
            180 => {
                let res = xa_obj_x64_enc_movdqu_xrip(ins, pos, sz, text_m, data_m, bss_m, ext_m, bytes_acc, rels_acc);
                xa_obj_x64_pass2_code(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, head(res), tail(res))
            }
            47 => {
                panic!("{}", concat("xa-emit-x64-obj-bundle: quad-label (op 47) is not permitted in .text: ", (nth(1, ins)).to_string()));
            }
            _ => {
                xa_obj_x64_pass2_code(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, xa_enc_inst_raw(ins, pos, text_m, bytes_acc), rels_acc)
            }
        }
    }
}

/// Pass 2 for relocatable .data: emit raw data bytes and record 64-bit relocations for quad-label entries.
pub fn xa_obj_x64_pass2_data(insts: Val, pos: Val, text_m: Val, data_m: Val, bss_m: Val, ext_m: Val, bytes_acc: Val, rels_acc: Val) -> Val {
    if insts.is_none() {
        cons(bytes_acc, reverse(rels_acc))
    } else {
        let ins = head(insts);
        let op = head(ins);
        let sz = xa_inst_size(ins, pos);
        match op {
            0 => {
                xa_obj_x64_pass2_data(tail(insts), pos, text_m, data_m, bss_m, ext_m, bytes_acc, rels_acc)
            }
            46 => {
                xa_obj_x64_pass2_data(tail(insts), al_wrap((pos + 8)), text_m, data_m, bss_m, ext_m, xa_push_data_u64_raw(nth(1, ins), bytes_acc), rels_acc)
            }
            47 => {
                let lbl = nth(1, ins);
                let skind = xa_obj_x64_classify_lbl(lbl, text_m, data_m, bss_m, ext_m);
                xa_obj_x64_pass2_data(tail(insts), al_wrap((pos + 8)), text_m, data_m, bss_m, ext_m, xa_push_zeros_raw(8, bytes_acc), cons(vec![pos, skind, lbl, 0], rels_acc))
            }
            48 => {
                let s = nth(1, ins);
                xa_obj_x64_pass2_data(tail(insts), al_wrap((pos + s.len())), text_m, data_m, bss_m, ext_m, xa_push_ascii_raw(s, bytes_acc), rels_acc)
            }
            49 => {
                let n = nth(1, ins);
                xa_obj_x64_pass2_data(tail(insts), al_wrap((pos + n)), text_m, data_m, bss_m, ext_m, xa_push_zeros_raw(n, bytes_acc), rels_acc)
            }
            50 => {
                let pad = xa_align8_pad(pos);
                xa_obj_x64_pass2_data(tail(insts), al_wrap((pos + pad)), text_m, data_m, bss_m, ext_m, xa_push_zeros_raw(pad, bytes_acc), rels_acc)
            }
            51 => {
                let pad = xa_align16_pad(pos);
                xa_obj_x64_pass2_data(tail(insts), al_wrap((pos + pad)), text_m, data_m, bss_m, ext_m, xa_push_zeros_raw(pad, bytes_acc), rels_acc)
            }
            _ => {
                panic!("{}", concat("xa-emit-x64-obj-bundle: unsupported .data opcode: ", op.to_string()));
            }
        }
    }
}

/// Build a lookup map from a list of string keys to t.
pub fn xa_obj_x64_str_set(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        xa_obj_x64_str_set(tail(xs), map_put(m, head(xs), true))
    }
}

/// Build a lookup map from an alist of (name . off) pairs and produce corresponding .bss local symbol records.
pub fn xa_obj_x64_index_bss(pairs: Val, m: Val, syms: Val) -> Val {
    if pairs.is_none() {
        cons(m, reverse(syms))
    } else {
        let p = head(pairs);
        let nm = head(p);
        let off = tail(p);
        xa_obj_x64_index_bss(tail(pairs), map_put(m, nm, off), cons(vec![nm, sym("bss"), off, 0, sym("obj")], syms))
    }
}

/// Build a name -> sym-record lookup map from local symbol definitions.
pub fn xa_obj_x64_sym_map(syms: Val, m: Val) -> Val {
    if syms.is_none() {
        m
    } else {
        xa_obj_x64_sym_map(tail(syms), map_put(m, nth(0, head(syms)), head(syms)))
    }
}

/// Resolve global-defs entries (either symbol name strings or prebuilt 5-tuple records) against local-defs.
pub fn xa_obj_x64_resolve_globals(gdefs: Val, sym_m: Val, acc: Val) -> Val {
    if gdefs.is_none() {
        reverse(acc)
    } else {
        let g = head(gdefs);
        if pairp(g) {
            xa_obj_x64_resolve_globals(tail(gdefs), sym_m, cons(g, acc))
        } else {
            let hit = sym_m.get(g);
            if hit.is_none() {
                panic!("{}", concat("xa-emit-x64-obj-bundle: exported global symbol not defined: ", g.to_string()));
            } else {
                xa_obj_x64_resolve_globals(tail(gdefs), sym_m, cons(hit, acc))
            }
        }
    }
}

/// Look up an optional key in opts alist, returning default when absent.
pub fn xa_obj_x64_opt_get(opts: Val, key: Val, defval: Val) -> Val {
    if opts.is_none() {
        defval
    } else if (pairp(head(opts)) && (head(head(opts)) == key)) {
        tail(head(opts))
    } else {
        xa_obj_x64_opt_get(tail(opts), key, defval)
    }
}

/// Attach optional human-readable display names (6th tuple element) to local symbol definitions for .symtab profiling.
pub fn xa_obj_x64_apply_sym_names(syms: Val, name_m: Val, acc: Val) -> Val {
    if syms.is_none() {
        reverse(acc)
    } else {
        let s = head(syms);
        let hit = (if name_m.is_none() { None } else { name_m.get(nth(0, s)) });
        xa_obj_x64_apply_sym_names(tail(syms), name_m, cons(
            if stringp(hit) {
                vec![nth(0, s), nth(1, s), nth(2, s), nth(3, s), nth(4, s), hit]
            } else {
                s
            },
            acc
        ))
    }
}

/// Keep raw list output for direct assembler callers without a target request; the CLI uses flat payloads.
// local
fn xa_obj_x64_section_payload(chunks: Val, flat_p: Val) -> Val {
    if al_truthy(&(flat_p)) {
        xa_obj_chunks_str(chunks)
    } else {
        xa_obj_unpack_chunks_loop(reverse(chunks), None)
    }
}

/// Fails closed unless pass 2 emitted exactly the `sz` bytes pass 1 sized for a section (`what`): every label,
/// relocation and symbol size was placed from the pass-1 sizes, so an opcode the two passes read differently (the
/// old Win64 probe pseudo-op 180 sized as a 9-byte movdqu-xrip) would otherwise shift them silently.
// local
fn xa_obj_x64_chk_sec_size(bytes: Val, sz: Val, what: Val) -> Val {
    if (bytes.len() == sz) {
        bytes
    } else {
        panic!("{}", concat("xa-emit-x64-obj-bundle: pass 2 emitted ", concat(bytes.len().to_string(), concat(" ", concat(what, concat(" bytes but pass 1 sized ", sz.to_string()))))));
    }
}

/// Assemble x86-64 code/data IR, selecting the payload representation after encoding the packed chunks.
// local
fn xa_emit_x64_obj_bundle_format(code_insts: Val, data_insts: Val, bss_size: Val, global_defs: Val, ext_syms: Val, opts: Val, flat_p: Val) -> Val {
    let ncode0 = xa_norm_insts(code_insts);
    let ncode = (if al_truthy(&(flat_p)) { nth(2, xa_relax_code_chunk(ncode0, 0, 0, None)) } else { ncode0 });
    let ndata = xa_norm_insts(data_insts);
    let cp1 = xa_obj_x64_pass1(ncode, 0, HashMap::new(), None);
    let text_sz = nth(0, cp1);
    let text_m = nth(1, cp1);
    let text_ord = nth(2, cp1);
    let dp1 = xa_obj_x64_pass1(ndata, 0, HashMap::new(), None);
    let data_sz = nth(0, dp1);
    let data_m = nth(1, dp1);
    let data_ord = nth(2, dp1);
    let bss_pairs0 = xa_obj_x64_opt_get(opts, sym("bss-labels"), None);
    let bss_pairs = if (assoc("xa_bss_base", bss_pairs0)).is_none() {
        cons(cons("xa_bss_base", 0), bss_pairs0)
    } else {
        bss_pairs0
    };
    let bss_r = xa_obj_x64_index_bss(bss_pairs, HashMap::new(), None);
    let rt_bss_labels = xa_obj_x64_opt_get(opts, sym("rt-bss-labels"), None);
    let bss_m = xa_rt_bss_bind_labels(rt_bss_labels, 0, head(bss_r));
    let bss_syms = xa_append_fast(
        tail(bss_r),
        xa_obj_x64_mk_sec_syms(rt_bss_labels, sym("bss"), bss_size, sym("obj"), None)
    );
    let ext_m = xa_obj_x64_str_set(ext_syms, HashMap::new());
    let sym_names = xa_obj_x64_opt_get(opts, sym("sym-names"), None);
    let text_syms0 = xa_obj_x64_mk_sec_syms(text_ord, sym("text"), text_sz, sym("func"), None);
    let text_syms = if sym_names.is_none() {
        text_syms0
    } else {
        xa_obj_x64_apply_sym_names(text_syms0, sym_names, None)
    };
    let data_syms = xa_obj_x64_mk_sec_syms(data_ord, sym("data"), data_sz, sym("obj"), None);
    let local_defs = append(text_syms, append(data_syms, bss_syms));
    let sym_m = xa_obj_x64_sym_map(local_defs, HashMap::new());
    let gdefs_resolved = xa_obj_x64_resolve_globals(global_defs, sym_m, None);
    let cp2 = xa_obj_x64_pass2_code(ncode, 0, text_m, data_m, bss_m, ext_m, None, None);
    let text_bytes = xa_obj_x64_chk_sec_size(xa_obj_x64_section_payload(head(cp2), flat_p), text_sz, ".text");
    let dp2 = xa_obj_x64_pass2_data(ndata, 0, text_m, data_m, bss_m, ext_m, None, None);
    let data_bytes = xa_obj_x64_chk_sec_size(xa_obj_x64_section_payload(head(dp2), flat_p), data_sz, ".data");
    let tmap = xa_obj_map_num_trelocs(tail(cp2), text_m, data_m, HashMap::new(), None, None);
    let dmap = xa_obj_map_num_drelocs(tail(dp2), text_m, data_m, nth(2, tmap), nth(1, tmap), None);
    let trelocs = nth(0, tmap);
    let drelocs = nth(0, dmap);
    let local_defs_all = xa_append_fast(local_defs, reverse(nth(1, dmap)));
    let lib_p = xa_obj_x64_opt_get(opts, sym("lib-p"), None);
    let lib_pfx = xa_obj_x64_opt_get(opts, sym("lib-pfx"), "");
    vec![
        "x86-64",
        "linux",
        "elf64",
        lib_p,
        lib_pfx,
        0,
        0,
        text_bytes,
        data_bytes,
        bss_size,
        trelocs,
        drelocs,
        local_defs_all,
        gdefs_resolved,
        ext_syms
    ]
}

/// Preserve the byte-list bundle interface for direct, unoptioned assembler callers.
pub fn xa_emit_x64_obj_bundle(code_insts: Val, data_insts: Val, bss_size: Val, global_defs: Val, ext_syms: Val, opts: Val) -> Val {
    xa_emit_x64_obj_bundle_format(code_insts, data_insts, bss_size, global_defs, ext_syms, opts, None)
}

/// Encode 7-byte r15-pinned TC load/store (REX.W|B opc ModRM(10,r,7) disp32).
pub fn xa_enc_r15op_raw(opc: Val, r: Val, off: Val, acc: Val) -> Val {
    let rex = xa_rex(1, xa_reg_hi(r), 0, 1);
    let mrm = xa_modrm(2, xa_reg_lo(r), 7);
    let d32 = xa_chk_i32(off, "tc-r15-offset");
    cons(xa_pk3_u32(rex, opc, mrm, d32), acc)
}

/// Encode 11-byte r15-pinned TC 64-bit immediate store (0x49 0xC7 0x87 off32 imm32).
pub fn xa_enc_mov_r15i64_raw(off: Val, imm: Val, acc: Val) -> Val {
    let o32 = xa_chk_i32(off, "tc-r15-imm-off");
    let i32 = xa_chk_i32(imm, "tc-r15-imm-val");
    let __th_1 = acc;
    let __th_2 = cons(xa_pk3_u32(73, 199, 135, o32), __th_1);
    cons(xa_pk_u32(i32), __th_2)
}

/// Return exact encoded byte length of an IR instruction, honoring tc-r15 sizing for ops 70/71/150; the Win64 probe
/// pseudo-op 182 is always the 8-byte `test [rsp-disp32], rsp`, so pass 1 matches pass 2 whatever the tc-r15 setting.
pub fn xa_inst_size_opts(ins: Val, pos: Val, tc_r15_p: Val) -> Val {
    let op = head(ins);
    if (op == 182) {
        8
    } else if (al_truthy(&(tc_r15_p)) && ((op == 70) || (op == 71))) {
        7
    } else if (al_truthy(&(tc_r15_p)) && (op == 150)) {
        11
    } else {
        xa_inst_size(ins, pos)
    }
}

/// Encode one x86-64 IR instruction honoring tc-r15 TC lowering and fail-closed target checks.
pub fn xa_enc_inst_raw_opts(ins: Val, vaddr: Val, lbls: Val, acc: Val, tc_r15_p: Val, win64_p: Val) -> Val {
    let op = head(ins);
    if (al_truthy(&(win64_p)) && (op == 53)) {
        panic!("{}", "xa-enc-inst-raw-opts: raw syscall instruction (op 53) is forbidden on Windows x64");
    } else if (al_truthy(&(tc_r15_p)) && ((op == 177) || (op == 178))) {
        panic!("{}", "xa-enc-inst-raw-opts: rdgsbase/wrgsbase (ops 177/178) are forbidden in tc-r15 mode");
    } else if (al_truthy(&(tc_r15_p)) && (op == 70)) {
        xa_enc_r15op_raw(139, nth(1, ins), nth(2, ins), acc)
    } else if (al_truthy(&(tc_r15_p)) && (op == 71)) {
        xa_enc_r15op_raw(137, nth(2, ins), nth(1, ins), acc)
    } else if (al_truthy(&(tc_r15_p)) && (op == 150)) {
        xa_enc_mov_r15i64_raw(nth(1, ins), nth(2, ins), acc)
    } else if (al_truthy(&(win64_p)) && (op == 182)) {
        cons(xa_pk_u32(xa_chk_i32(nth(1, ins), "win64-probe")), cons(xa_pk4(72, 133, 164, 36), acc))
    } else {
        xa_enc_inst_raw(ins, vaddr, lbls, acc)
    }
}

/// Pass 1 for relocatable .text/.data with optional tc-r15 instruction sizing (duplicate labels are a hard error).
pub fn xa_obj_x64_pass1_opts(insts: Val, pos: Val, lmap: Val, rev_ord: Val, tc_r15_p: Val) -> Val {
    if insts.is_none() {
        vec![pos, lmap, reverse(rev_ord)]
    } else {
        let ins = head(insts);
        let op = head(ins);
        if (op == 0) {
            let lbl = nth(1, ins);
            if lmap.contains_key(lbl) {
                panic!("{}", concat("xa-emit-x64-obj-bundle-opts: duplicate label definition: ", lbl.to_string()));
            } else {
                xa_obj_x64_pass1_opts(tail(insts), pos, map_put(lmap, lbl, pos), cons(cons(lbl, pos), rev_ord), tc_r15_p)
            }
        } else {
            xa_obj_x64_pass1_opts(tail(insts), al_wrap((pos + xa_inst_size_opts(ins, pos, tc_r15_p))), lmap, rev_ord, tc_r15_p)
        }
    }
}

/// Pass 2 for relocatable .text honoring tc-r15 encoding, Win64 page probes and fail-closed checks (RIP refs to gensym labels
/// are resolved in place).
pub fn xa_obj_x64_pass2_code_opts(insts: Val, pos: Val, text_m: Val, data_m: Val, bss_m: Val, ext_m: Val, bytes_acc: Val, rels_acc: Val, tc_r15_p: Val, win64_p: Val) -> Val {
    if insts.is_none() {
        cons(bytes_acc, reverse(rels_acc))
    } else {
        let ins = head(insts);
        let op = head(ins);
        let sz = xa_inst_size_opts(ins, pos, tc_r15_p);
        match op {
            0 => {
                xa_obj_x64_pass2_code_opts(tail(insts), pos, text_m, data_m, bss_m, ext_m, bytes_acc, rels_acc, tc_r15_p, win64_p)
            }
            7 | 9 => {
                let lbl = nth(1, ins);
                if text_m.contains_key(lbl) {
                    xa_obj_x64_pass2_code_opts(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, xa_enc_rel5_dst((if (op == 9) { 232 } else { 233 }), lbl, text_m.get(lbl), pos, bytes_acc), rels_acc, tc_r15_p, win64_p)
                } else if ext_m.contains_key(lbl) {
                    xa_obj_x64_pass2_code_opts(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, cons(xa_pk1_u32((if (op == 9) { 232 } else { 233 }), 0), bytes_acc), cons(vec![al_wrap((pos + 1)), sym("x64-plt32"), sym("ext"), lbl, 0, al_wrap((pos + 5))], rels_acc), tc_r15_p, win64_p)
                } else {
                    panic!("{}", concat("xa-emit-x64-obj-bundle-opts: undefined call/jmp target: ", lbl));
                }
            }
            5 | 6 | 8 => {
                let lbl = (if (op == 8) { nth(1, ins) } else { nth(2, ins) });
                let dst = text_m.get(lbl);
                if dst.is_none() {
                    panic!("{}", concat("xa-emit-x64-obj-bundle-opts: undefined intra-text branch target: ", lbl));
                } else {
                    let nb = {
                        match op {
                            5 => {
                                xa_enc_jcc_dst(nth(1, ins), lbl, dst, pos, bytes_acc)
                            }
                            6 => {
                                xa_enc_jccs_raw(nth(1, ins), lbl, pos, text_m, bytes_acc)
                            }
                            _ => {
                                xa_enc_jmps_raw_to(lbl, pos, text_m, bytes_acc)
                            }
                        }
                    };
                    xa_obj_x64_pass2_code_opts(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, nb, rels_acc, tc_r15_p, win64_p)
                }
            }
            15 | 16 | 17 => {
                let lbl = (if (op == 17) { nth(1, ins) } else { nth(2, ins) });
                let r = (if (op == 17) { nth(2, ins) } else { nth(1, ins) });
                let opc = {
                    match op {
                        15 => {
                            141
                        }
                        16 => {
                            139
                        }
                        _ => {
                            137
                        }
                    }
                };
                let skind = xa_obj_x64_classify_lbl(lbl, text_m, data_m, bss_m, ext_m);
                let local_p = (al_eq(skind, sym("text")) && (!stringp(lbl)));
                let disp = (if al_truthy(&(local_p)) { al_wrap((text_m.get(lbl) - al_wrap((pos + 7)))) } else { 0 });
                let nb = cons(xa_pk3_u32(xa_rex_w1(xa_reg_hi(r), 0), opc, xa_modrm(0, xa_reg_lo(r), 5), disp), bytes_acc);
                let nr = if al_truthy(&(local_p)) {
                    rels_acc
                } else {
                    cons(vec![al_wrap((pos + 3)), sym("x64-pc32"), skind, lbl, 0, al_wrap((pos + 7))], rels_acc)
                };
                xa_obj_x64_pass2_code_opts(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, nb, nr, tc_r15_p, win64_p)
            }
            180 => {
                let res = xa_obj_x64_enc_movdqu_xrip(ins, pos, sz, text_m, data_m, bss_m, ext_m, bytes_acc, rels_acc);
                xa_obj_x64_pass2_code_opts(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, head(res), tail(res), tc_r15_p, win64_p)
            }
            47 => {
                panic!("{}", concat("xa-emit-x64-obj-bundle-opts: quad-label (op 47) is not permitted in .text: ", (nth(1, ins)).to_string()));
            }
            _ => {
                xa_obj_x64_pass2_code_opts(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, xa_enc_inst_raw_opts(ins, pos, text_m, bytes_acc, tc_r15_p, win64_p), rels_acc, tc_r15_p, win64_p)
            }
        }
    }
}

/// Return true when x86-64 GPR number r is nonvolatile under the Windows x64 ABI (rbx,rbp,rsi,rdi,r12..r15).
pub fn xa_obj_x64_win64_nonvol_p(r: Val) -> Val {
    (
        (r == 3) ||
        ((r == 5) || ((r == 6) || ((r == 7) || ((r == 12) || ((r == 13) || ((r == 14) || (r == 15)))))))
    )
}

/// Return true when an IR instruction outside a frame (before the prologue) leaves rsp and rbp untouched: GPR-destination
/// ops must not target rsp/rbp, pop is rejected; stores, compares, branches, calls and SSE ops never write them.
pub fn xa_obj_x64_unw_pre_ok_p(ins: Val) -> Val {
    let op = head(ins);
    match op {
        19 => {
            None
        }
        1 | 2 | 4 | 11 | 12 | 14 | 15 | 16 | 23 | 24 | 25 | 26 | 27 | 29 | 30 | 31 | 32 | 33 | 34 | 35 | 36 | 37 | 38 | 40 | 42 | 44 | 187 | 245 | 246 | 247 | 52 | 56 | 57 | 58 | 61 | 62 | 63 | 64 | 65 | 66 | 238 | 67 | 69 | 70 | 77 | 78 | 189 | 80 | 84 | 93 | 120 | 132 | 135 | 137 | 138 | 207 | 139 | 141 | 143 | 145 | 148 | 163 | 183 | 260 | 261 | 266 | 271 | 272 => {
            let d = nth(1, ins);
            (!((d == 4) || (d == 5)))
        }
        76 => {
            let d = nth(2, ins);
            (!((d == 4) || (d == 5)))
        }
        _ => {
            true
        }
    }
}

/// Close a push-rbp / mov-rbp-rsp prologue followed by nk pushes: pad with a virtual 8-byte alloc when nk is odd so
/// rbp == described rsp + 16*F, then append SET_FPREG(rbp, F) so later rsp moves in the body never affect unwinding.
/// With more than 30 pushes F would overflow the 4-bit FrameOffset (240 bytes), so SET_FPREG(rbp, 15) goes right after
/// the 30th push and the later pushes (8-byte allocations such as counted-frame nil slots) are left undescribed: the
/// unwinder resets rsp from rbp before undoing the first 30, and the prolog then ends at that SET_FPREG. Returns the
/// reversed op list; a nonvolatile register pushed past the 30th push cannot be described and fails compilation.
pub fn xa_obj_x64_unw_fp_close(fn_: Val, ops: Val, pro: Val, nk: Val) -> Val {
    if (nk <= 30) {
        let pad = (if ((nk & 1) == 1) { 8 } else { 0 });
        let f = (al_wrap((al_wrap((nk * 8)) + pad)) >> 4);
        let ops1 = (if (pad == 8) { cons(vec![sym("alloc"), pro, 8], ops) } else { ops });
        cons(vec![sym("set-fpreg"), pro, 5, f], ops1)
    } else {
        let kept = xa_obj_x64_unw_drop_allocs(fn_, ops, al_wrap((nk - 30)));
        cons(vec![sym("set-fpreg"), nth(1, head(kept)), 5, 15], kept)
    }
}

/// Drop the k newest ops of a reversed rbp-frame push list for xa-obj-x64-unw-fp-close; each must be an 8-byte alloc
/// (an immediate or volatile register push), since a nonvolatile push there would never be restored by the unwinder.
pub fn xa_obj_x64_unw_drop_allocs(fn_: Val, ops: Val, k: Val) -> Val {
    if (k <= 0) {
        ops
    } else if al_eq(head(head(ops)), sym("alloc")) {
        xa_obj_x64_unw_drop_allocs(fn_, tail(ops), al_wrap((k - 1)))
    } else {
        panic!("{}", concat("xa-emit-x64-obj-bundle-opts: Win64 unwind: nonvolatile push past the 30-push SET_FPREG window in ", fn_.to_string()));
    }
}

/// Fail closed when the 255-byte PrologSize limit cuts a prologue short: in an rbp frame the remaining run of pushes is
/// left to the frame register like the pushes past the 30th, so it must hold no nonvolatile register; in an rsp-only
/// prologue a push, stack allocation, xmm save or frame-register set past the limit could never be described.
pub fn xa_obj_x64_unw_chk_cutoff(fn_: Val, mode: Val, insts: Val) -> Val {
    if al_eq(mode, sym("fppush")) {
        xa_obj_x64_unw_chk_tail_pushes(fn_, insts)
    } else if (al_eq(mode, sym("nofp")) &&
        pairp(insts) &&
        al_truthy(&(xa_obj_x64_unw_prolog_op_p(head(insts))))) {
        panic!("{}", concat("xa-emit-x64-obj-bundle-opts: Win64 unwind: prologue longer than 255 bytes in ", fn_.to_string()));
    } else {
        true
    }
}

/// Walk the run of pushes (op 18 register, op 20 immediate) at the head of insts, rejecting any nonvolatile register.
pub fn xa_obj_x64_unw_chk_tail_pushes(fn_: Val, insts: Val) -> Val {
    if insts.is_none() {
        true
    } else if (head(head(insts)) == 20) {
        xa_obj_x64_unw_chk_tail_pushes(fn_, tail(insts))
    } else if ((head(head(insts)) == 18) && (!(al_truthy(&(xa_obj_x64_win64_nonvol_p(nth(1, head(insts)))))))) {
        xa_obj_x64_unw_chk_tail_pushes(fn_, tail(insts))
    } else if (head(head(insts)) == 18) {
        panic!("{}", concat("xa-emit-x64-obj-bundle-opts: Win64 unwind: nonvolatile push past the 30-push SET_FPREG window in ", fn_.to_string()));
    } else {
        true
    }
}

/// True for a nofp prologue insn or Win64 stack probe before sub rsp (push, probe 182, sub rsp 8k, mov/lea rbp, xmm save).
pub fn xa_obj_x64_unw_prolog_op_p(ins: Val) -> Val {
    let op = head(ins);
    (
        (op == 18) ||
        (
            (op == 20) ||
            (
                (op == 182) ||
                (
                    ((op == 1) && ((nth(1, ins) == 5) && (nth(2, ins) == 4))) ||
                    (
                        ((op == 12) && ((nth(1, ins) == 4) && ((nth(2, ins) > 0) && ((nth(2, ins) & 7) == 0)))) ||
                        (
                            ((op == 14) && ((nth(1, ins) == 5) && (nth(2, ins) == 4))) ||
                            (((op == 151) || (op == 98)) && ((nth(1, ins) == 4) && (nth(3, ins) >= 6)))
                        )
                    )
                )
            )
        )
    )
}

/// Finish the reversed op list of the current collection mode (only an open rbp frame needs closing).
pub fn xa_obj_x64_unw_final(fn_: Val, mode: Val, ops: Val, pro: Val, nk: Val) -> Val {
    if al_eq(mode, sym("fppush")) {
        xa_obj_x64_unw_fp_close(fn_, ops, pro, nk)
    } else {
        ops
    }
}

/// Append a finished unwind entry (fn-name start end prolog-size ops-asc) if non-empty; prolog ends at newest op (or SET_FPREG cap).
pub fn xa_obj_x64_unw_emit(fn_: Val, start: Val, pos: Val, pro: Val, ops: Val, acc: Val) -> Val {
    if ((!fn_.is_none()) && pairp(ops)) {
        cons(
            vec![
                fn_,
                start,
                pos,
                (if (nth(1, head(ops)) < pro) { nth(1, head(ops)) } else { pro }),
                reverse(ops)
            ],
            acc
        )
    } else {
        acc
    }
}

/// Rewrite a reversed op list so every op applies at offset 0 (continuation label reusing preceding frame, e.g. rt_try_catch).
pub fn xa_obj_x64_unw_zero_offs(ops: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let o = head(ops);
        xa_obj_x64_unw_zero_offs(tail(ops), cons(cons(head(o), cons(0, tail(tail(o)))), acc))
    }
}

/// Return the unwind op for a push of GPR r (PUSH_NONVOL for Win64 nonvolatile registers, else an 8-byte alloc).
pub fn xa_obj_x64_unw_push_op(r: Val, rel: Val) -> Val {
    if al_truthy(&(xa_obj_x64_win64_nonvol_p(r))) {
        vec![sym("push-nonvol"), rel, r]
    } else {
        vec![sym("alloc"), rel, 8]
    }
}

/// Collect per-function Win64 SEH unwind records from normalized .text IR (design 5.3).
/// Modes: pre (stack check / tests before the frame), fpwait (after push rbp), fppush (rbp frame established; pushes
/// follow), nofp (rsp-only prologue: pushes, sub rsp, xmm saves, optional SET_FPREG last), done.
/// rbp frames are described with SET_FPREG so body pushes and call.ext areas stay unwindable; the continuation labels
/// rt_tail_guard_ret and rt_try_catch run inside an already established rbp frame and get offset-0 records.
/// Each record is (fn-name start-off end-off prolog-size ops-asc) in ascending function order.
pub fn xa_obj_x64_collect_unwind(insts: Val, pos: Val, tc_r15_p: Val, fn_: Val, start: Val, mode: Val, pro: Val, ops: Val, nk: Val, acc: Val) -> Val {
    if insts.is_none() {
        reverse(xa_obj_x64_unw_emit(fn_, start, pos, pro, xa_obj_x64_unw_final(fn_, mode, ops, pro, nk), acc))
    } else {
        let ins = head(insts);
        let op = head(ins);
        if (op == 0) {
            let lbl = nth(1, ins);
            if (lbl == "rt_tail_guard_ret") {
                xa_obj_x64_collect_unwind(tail(insts), pos, tc_r15_p, lbl, pos, sym("done"), 0, vec![vec![sym("set-fpreg"), 0, 5, 1], vec![sym("alloc"), 0, 16], vec![sym("push-nonvol"), 0, 5]], 0, xa_obj_x64_unw_emit(fn_, start, pos, pro, xa_obj_x64_unw_final(fn_, mode, ops, pro, nk), acc))
            } else if (lbl == "rt_try_catch") {
                xa_obj_x64_collect_unwind(tail(insts), pos, tc_r15_p, lbl, pos, sym("done"), 0, xa_obj_x64_unw_zero_offs(xa_obj_x64_unw_final(fn_, mode, ops, pro, nk), None), 0, xa_obj_x64_unw_emit(fn_, start, pos, pro, xa_obj_x64_unw_final(fn_, mode, ops, pro, nk), acc))
            } else if (stringp(lbl) && (!al_truthy(&(xa_obj_dot_lbl_p(lbl))))) {
                xa_obj_x64_collect_unwind(tail(insts), pos, tc_r15_p, lbl, pos, sym("pre"), 0, None, 0, xa_obj_x64_unw_emit(fn_, start, pos, pro, xa_obj_x64_unw_final(fn_, mode, ops, pro, nk), acc))
            } else if al_eq(mode, sym("pre")) {
                xa_obj_x64_collect_unwind(tail(insts), pos, tc_r15_p, fn_, start, mode, pro, ops, nk, acc)
            } else {
                xa_obj_x64_collect_unwind(tail(insts), pos, tc_r15_p, fn_, start, sym("done"), pro, xa_obj_x64_unw_final(fn_, mode, ops, pro, nk), 0, acc)
            }
        } else {
            let npos = al_wrap((pos + xa_inst_size_opts(ins, pos, tc_r15_p)));
            let rel = al_wrap((npos - start));
            if (al_eq(mode, sym("done")) || ((!(al_eq(mode, sym("pre")))) && (rel > 255))) {
                let _cut = xa_obj_x64_unw_chk_cutoff(fn_, mode, insts);
                xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn_, start, sym("done"), pro, xa_obj_x64_unw_final(fn_, mode, ops, pro, nk), 0, acc)
            } else if al_eq(mode, sym("pre")) {
                if ((op == 18) && (nth(1, ins) == 5)) {
                    xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn_, pos, sym("fpwait"), al_wrap((npos - pos)), vec![vec![sym("push-nonvol"), al_wrap((npos - pos)), 5]], 0, acc)
                } else if ((op == 18) || (op == 20) || ((op == 12) && (nth(1, ins) == 4))) {
                    xa_obj_x64_collect_unwind(insts, pos, tc_r15_p, fn_, pos, sym("nofp"), 0, ops, nk, acc)
                } else if al_truthy(&(xa_obj_x64_unw_pre_ok_p(ins))) {
                    xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn_, start, sym("pre"), pro, ops, nk, acc)
                } else {
                    xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn_, start, sym("done"), pro, ops, 0, acc)
                }
            } else if al_eq(mode, sym("fpwait")) {
                if ((op == 1) && (nth(1, ins) == 5) && (nth(2, ins) == 4)) {
                    xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn_, start, sym("fppush"), rel, ops, 0, acc)
                } else {
                    xa_obj_x64_collect_unwind(insts, pos, tc_r15_p, fn_, start, sym("nofp"), pro, ops, nk, acc)
                }
            } else if al_eq(mode, sym("fppush")) {
                if (op == 18) {
                    xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn_, start, sym("fppush"), rel, cons(xa_obj_x64_unw_push_op(nth(1, ins), rel), ops), al_wrap((nk + 1)), acc)
                } else if (op == 20) {
                    xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn_, start, sym("fppush"), rel, cons(vec![sym("alloc"), rel, 8], ops), al_wrap((nk + 1)), acc)
                } else {
                    let lc = xa_obj_x64_leaf_unw_close(fn_, ins, ops, pro, rel, nk);
                    xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn_, start, sym("done"), head(lc), tail(lc), 0, acc)
                }
            } else {
                if (op == 18) {
                    xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn_, start, sym("nofp"), rel, cons(xa_obj_x64_unw_push_op(nth(1, ins), rel), ops), nk, acc)
                } else if (op == 20) {
                    xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn_, start, sym("nofp"), rel, cons(vec![sym("alloc"), rel, 8], ops), nk, acc)
                } else if (op == 182) {
                    xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn_, start, sym("nofp"), pro, ops, nk, acc)
                } else if ((op == 1) && (nth(1, ins) == 5) && (nth(2, ins) == 4)) {
                    xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn_, start, sym("done"), rel, cons(vec![sym("set-fpreg"), rel, 5, 0], ops), 0, acc)
                } else if ((op == 12) && (nth(1, ins) == 4) && (nth(2, ins) > 0) && ((nth(2, ins) & 7) == 0)) {
                    xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn_, start, sym("nofp"), rel, cons(vec![sym("alloc"), rel, nth(2, ins)], ops), nk, acc)
                } else if ((op == 14) &&
                    (nth(1, ins) == 5) &&
                    (nth(2, ins) == 4) &&
                    (nth(3, ins) >= 0) &&
                    (nth(3, ins) <= 240) &&
                    ((nth(3, ins) & 15) == 0)) {
                    xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn_, start, sym("done"), rel, cons(vec![sym("set-fpreg"), rel, 5, (nth(3, ins) >> 4)], ops), 0, acc)
                } else if (((op == 151) || (op == 98)) &&
                    (nth(1, ins) == 4) &&
                    (nth(3, ins) >= 6) &&
                    (nth(2, ins) >= 0) &&
                    ((nth(2, ins) & 15) == 0)) {
                    xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn_, start, sym("nofp"), rel, cons(vec![sym("save-xmm128"), rel, nth(3, ins), nth(2, ins)], ops), nk, acc)
                } else {
                    xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn_, start, sym("done"), pro, ops, 0, acc)
                }
            }
        }
    }
}

/// Emit Win64 page probes (op 182 = test [rsp+d], rsp) for every 4 KiB page from rsp-4096 down to rsp-n.
pub fn xa_obj_x64_win64_probes(k: Val, n: Val, acc: Val) -> Val {
    if (k > n) {
        if ((n & 4095) == 0) {
            acc
        } else {
            cons(vec![182, al_wrap((0 - n))], acc)
        }
    } else {
        xa_obj_x64_win64_probes(al_wrap((k + 4096)), n, cons(vec![182, al_wrap((0 - k))], acc))
    }
}

/// Precede each Win64 `sub rsp, N` with N >= 4096 by page probes (the __chkstk rule) so a large frame can never
/// skip the thread's guard page on a partially committed stack.
pub fn xa_obj_x64_win64_probe_expand(insts: Val, acc: Val) -> Val {
    if insts.is_none() {
        reverse(acc)
    } else {
        let ins = head(insts);
        if ((head(ins) == 12) && (nth(1, ins) == 4) && (nth(2, ins) >= 4096)) {
            xa_obj_x64_win64_probe_expand(tail(insts), cons(ins, xa_obj_x64_win64_probes(4096, nth(2, ins), acc)))
        } else {
            xa_obj_x64_win64_probe_expand(tail(insts), cons(ins, acc))
        }
    }
}

/// Assemble x86-64 code/data IR honoring tc-r15 and Win64 unwind options; target-aware callers get flat sections.
pub fn xa_emit_x64_obj_bundle_opts(code_insts: Val, data_insts: Val, bss_size: Val, global_defs: Val, ext_syms: Val, opts: Val) -> Val {
    let tc_r15_p = (!((xa_obj_x64_opt_get(opts, sym("tc-r15"), None)).is_none()));
    let win64_p = (!((xa_obj_x64_opt_get(opts, sym("win64"), None)).is_none()));
    let flat_p = (!((assoc(sym("target"), opts)).is_none()));
    if ((!al_truthy(&(tc_r15_p))) && (!al_truthy(&(win64_p)))) {
        xa_emit_x64_obj_bundle_format(code_insts, data_insts, bss_size, global_defs, ext_syms, opts, flat_p)
    } else {
        let ncode0 = xa_norm_insts(code_insts);
        let ncode = (if al_truthy(&(win64_p)) { xa_obj_x64_win64_probe_expand(ncode0, None) } else { ncode0 });
        let ndata = xa_norm_insts(data_insts);
        let cp1 = xa_obj_x64_pass1_opts(ncode, 0, HashMap::new(), None, tc_r15_p);
        let text_sz = nth(0, cp1);
        let text_m = nth(1, cp1);
        let text_ord = nth(2, cp1);
        let dp1 = xa_obj_x64_pass1_opts(ndata, 0, HashMap::new(), None, None);
        let data_sz = nth(0, dp1);
        let data_m = nth(1, dp1);
        let data_ord = nth(2, dp1);
        let bss_pairs0 = xa_obj_x64_opt_get(opts, sym("bss-labels"), None);
        let bss_pairs = if (assoc("xa_bss_base", bss_pairs0)).is_none() {
            cons(cons("xa_bss_base", 0), bss_pairs0)
        } else {
            bss_pairs0
        };
        let bss_r = xa_obj_x64_index_bss(bss_pairs, HashMap::new(), None);
        let rt_bss_labels = xa_obj_x64_opt_get(opts, sym("rt-bss-labels"), None);
        let bss_m = xa_rt_bss_bind_labels(rt_bss_labels, 0, head(bss_r));
        let bss_syms = xa_append_fast(
            tail(bss_r),
            xa_obj_x64_mk_sec_syms(rt_bss_labels, sym("bss"), bss_size, sym("obj"), None)
        );
        let ext_m = xa_obj_x64_str_set(ext_syms, HashMap::new());
        let text_syms = xa_obj_x64_mk_sec_syms(text_ord, sym("text"), text_sz, sym("func"), None);
        let data_syms = xa_obj_x64_mk_sec_syms(data_ord, sym("data"), data_sz, sym("obj"), None);
        let local_defs = append(text_syms, append(data_syms, bss_syms));
        let sym_m = xa_obj_x64_sym_map(local_defs, HashMap::new());
        let gdefs_resolved = xa_obj_x64_resolve_globals(global_defs, sym_m, None);
        let cp2 = xa_obj_x64_pass2_code_opts(ncode, 0, text_m, data_m, bss_m, ext_m, None, None, tc_r15_p, win64_p);
        let text_bytes = xa_obj_x64_chk_sec_size(xa_obj_x64_section_payload(head(cp2), flat_p), text_sz, ".text");
        let trelocs = tail(cp2);
        let dp2 = xa_obj_x64_pass2_data(ndata, 0, text_m, data_m, bss_m, ext_m, None, None);
        let data_bytes = xa_obj_x64_chk_sec_size(xa_obj_x64_section_payload(head(dp2), flat_p), data_sz, ".data");
        let drelocs = tail(dp2);
        let lib_p = xa_obj_x64_opt_get(opts, sym("lib-p"), None);
        let lib_pfx = xa_obj_x64_opt_get(opts, sym("lib-pfx"), "");
        let td = xa_obj_x64_opt_get(opts, sym("target"), None);
        let os_name = (if al_truthy(&(win64_p)) { "windows" } else { (if pairp(td) { nth(2, td) } else { "android" }) });
        let obj_fmt = (if al_truthy(&(win64_p)) { "coff64" } else { "elf64" });
        if al_truthy(&(win64_p)) {
            let unw = xa_obj_x64_collect_unwind(ncode, 0, tc_r15_p, None, 0, sym("pre"), 0, None, 0, None);
            vec![
                "x86-64",
                os_name,
                obj_fmt,
                lib_p,
                lib_pfx,
                0,
                0,
                text_bytes,
                data_bytes,
                bss_size,
                trelocs,
                drelocs,
                local_defs,
                gdefs_resolved,
                ext_syms,
                unw
            ]
        } else {
            vec![
                "x86-64",
                os_name,
                obj_fmt,
                lib_p,
                lib_pfx,
                0,
                0,
                text_bytes,
                data_bytes,
                bss_size,
                trelocs,
                drelocs,
                local_defs,
                gdefs_resolved,
                ext_syms
            ]
        }
    }
}

