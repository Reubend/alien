// [Alien pure view (rust) | 64 fns, 0 structs | 12 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Format a single raw IR instruction as S-expression text (tail-recursive, zero-overhead)
/// Escape quotes, backslashes, and newlines when serializing IR string operands.
pub fn xav_esc_str_loop(s: String, i: i64, n: i64, acc: XaiStrList) -> String {
    if (i >= n) {
        bytes_concat(cons("\"", reverse(cons("\"", acc))))
    } else {
        let cc = al_at(s, i);
        if (cc == 34) {
            xav_esc_str_loop(s, al_wrap((i + 1)), n, cons("\\\"", acc))
        } else if (cc == 92) {
            xav_esc_str_loop(s, al_wrap((i + 1)), n, cons("\\\\", acc))
        } else if (cc == 10) {
            xav_esc_str_loop(s, al_wrap((i + 1)), n, cons("\\n", acc))
        } else {
            xav_esc_str_loop(s, al_wrap((i + 1)), n, cons(bytes_byte(cc), acc))
        }
    }
}

/// Format a single IR operand atom as S-expression text.
pub fn xav_fmt_atom(x: Val) -> String {
    if stringp(x) {
        xav_esc_str_loop(x, 0, x.len(), None)
    } else if numberp(x) {
        x.to_string()
    } else if x.is_none() {
        "nil"
    } else if al_eq(x, true) {
        "t"
    } else {
        x.to_string()
    }
}

/// Format one raw IR instruction list as a parenthesized S-expression line.
pub fn xav_fmt_inst_args(xs: Vec<Val>, acc: XaiStrList) -> String {
    if xs.is_none() {
        bytes_concat(cons("(", reverse(cons(")\n", acc))))
    } else {
        let acc1 = (if acc.is_none() { acc } else { cons(" ", acc) });
        xav_fmt_inst_args(tail(xs), cons(xav_fmt_atom(head(xs)), acc1))
    }
}

/// Serialize a list of raw IR instructions into S-expression text for encoder testing.
pub fn xav_fmt_ir_loop(insts: Vec<Val>, acc: XaiStrList) -> String {
    if insts.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xav_fmt_ir_loop(tail(insts), cons(xav_fmt_inst_args(head(insts), None), acc))
    }
}

/// Exhaustive generator helpers (all 177 active opcodes in 0..179, tricky REX/ModRM/SIB/VEX edge cases!)
/// Emit mov-rm, mov-mr, and lea-rm test cases across displacements for one base register.
pub fn xav_gen_mov_rm_mr_disps(base: i64, disps: XaiIntList, acc: Vec<Val>) -> Vec<Val> {
    if disps.is_none() {
        acc
    } else {
        let d = head(disps);
        let __th_1 = acc;
        let __th_2 = cons(vec![2, 0, base, d], __th_1);
        let __th_3 = cons(vec![2, 15, base, d], __th_2);
        let __th_4 = cons(vec![3, base, d, 0], __th_3);
        let __th_5 = cons(vec![3, base, d, 15], __th_4);
        let __th_6 = cons(vec![14, 8, base, d], __th_5);
        xav_gen_mov_rm_mr_disps(base, tail(disps), __th_6)
    }
}

/// Sweep mov/lea memory encodings across all tricky base registers (rsp/rbp/r12/r13) and displacements.
pub fn xav_gen_mov_mem_bases(bases: XaiIntList, disps: XaiIntList, acc: Vec<Val>) -> Vec<Val> {
    if bases.is_none() {
        acc
    } else {
        xav_gen_mov_mem_bases(tail(bases), disps, xav_gen_mov_rm_mr_disps(head(bases), disps, acc))
    }
}

/// Generate mov-ri encoding tests across registers and 8/32/64-bit signed/unsigned immediate classes.
pub fn xav_gen_mov_ri_imms(regs: XaiIntList, imms: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if regs.is_none() {
        acc
    } else {
        xav_gen_mov_ri_imms(tail(regs), imms, xav_gen_mov_ri_for_reg(head(regs), imms, acc))
    }
}

/// Emit mov-ri test instructions for one destination register over all immediate values.
pub fn xav_gen_mov_ri_for_reg(r: i64, imms: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if imms.is_none() {
        acc
    } else {
        xav_gen_mov_ri_for_reg(r, tail(imms), cons(vec![4, r, head(imms)], acc))
    }
}

/// Emit conditional jump instructions (short or near) across all 14 x86-64 condition codes.
pub fn xav_gen_jcc_all(op: i64, ccs: XaiStrList, lbl: String, acc: Vec<Val>) -> Vec<Val> {
    if ccs.is_none() {
        acc
    } else {
        xav_gen_jcc_all(op, tail(ccs), lbl, cons(vec![op, head(ccs), lbl], acc))
    }
}

/// Emit low- and high-register cmovcc instructions across all 14 condition codes.
pub fn xav_gen_cmov_all(ccs: XaiStrList, acc: Vec<Val>) -> Vec<Val> {
    if ccs.is_none() {
        acc
    } else {
        let cc = head(ccs);
        let __th_1 = acc;
        let __th_2 = cons(vec![76, cc, 0, 3], __th_1);
        let __th_3 = cons(vec![76, cc, 15, 8], __th_2);
        xav_gen_cmov_all(tail(ccs), __th_3)
    }
}

/// Emit 1/4/8-byte SIB indexed load and store tests for one base register across valid index registers.
pub fn xav_gen_sib_for_base(base: i64, idxs: XaiIntList, acc: Vec<Val>) -> Vec<Val> {
    if idxs.is_none() {
        acc
    } else {
        let idx = head(idxs);
        let __th_1 = acc;
        let __th_2 = cons(vec![40, 0, base, idx], __th_1);
        let __th_3 = cons(vec![40, 15, base, idx], __th_2);
        let __th_4 = cons(vec![41, base, idx, 7], __th_3);
        let __th_5 = cons(vec![41, base, idx, 15], __th_4);
        let __th_6 = cons(vec![42, 0, base, idx], __th_5);
        let __th_7 = cons(vec![42, 12, base, idx], __th_6);
        let __th_8 = cons(vec![43, base, idx, 1], __th_7);
        let __th_9 = cons(vec![43, base, idx, 14], __th_8);
        let __th_10 = cons(vec![44, 0, base, idx], __th_9);
        let __th_11 = cons(vec![44, 13, base, idx], __th_10);
        let __th_12 = cons(vec![45, base, idx, 2], __th_11);
        let __th_13 = cons(vec![45, base, idx, 15], __th_12);
        let __th_14 = cons(vec![187, 0, base, idx], __th_13);
        let __th_15 = cons(vec![187, 13, base, idx], __th_14);
        let __th_16 = cons(vec![188, base, idx, 2], __th_15);
        let __th_17 = cons(vec![188, base, idx, 15], __th_16);
        let __th_18 = cons(vec![246, 0, base, idx], __th_17);
        let __th_19 = cons(vec![246, 15, base, idx], __th_18);
        let __th_20 = cons(vec![247, 0, base, idx], __th_19);
        let __th_21 = cons(vec![247, 12, base, idx], __th_20);
        let __th_22 = cons(vec![248, base, idx, 1], __th_21);
        let __th_23 = cons(vec![248, base, idx, 14], __th_22);
        let __th_24 = cons(vec![190, base, idx, 3, 0, 26], __th_23);
        let __th_25 = cons(vec![190, base, idx, 14, 0, 23], __th_24);
        let __th_26 = cons(vec![196, 0, base, idx, 0, 0], __th_25);
        let __th_27 = cons(vec![196, 15, base, idx, 0, 3], __th_26);
        let __th_28 = cons(vec![197, 8, base, idx, 0, 2], __th_27);
        let __th_29 = cons(vec![197, 7, base, idx, 0, 1], __th_28);
        xav_gen_sib_for_base(base, tail(idxs), __th_29)
    }
}

/// Sweep all SIB indexed load/store opcodes (40..45, 187, 188, 190, 196, 197) across tricky bases and non-rsp indices.
pub fn xav_gen_sib_all(bases: XaiIntList, idxs: XaiIntList, acc: Vec<Val>) -> Vec<Val> {
    if bases.is_none() {
        acc
    } else {
        xav_gen_sib_all(tail(bases), idxs, xav_gen_sib_for_base(head(bases), idxs, acc))
    }
}

/// Generate register-immediate ALU/shift encoder tests across opcodes, registers, and immediates.
pub fn xav_gen_aluri_ops(ops: XaiIntList, regs: XaiIntList, imms: XaiIntList, acc: Vec<Val>) -> Vec<Val> {
    if ops.is_none() {
        acc
    } else {
        xav_gen_aluri_ops(tail(ops), regs, imms, xav_gen_aluri_regs(head(ops), regs, imms, acc))
    }
}

/// The integers lo, lo+1, ..., hi-1 in increasing order (operand sweeps for the encoder cross-check).
pub fn xav_int_range(lo: i64, hi: i64, acc: XaiIntList) -> XaiIntList {
    if (lo >= hi) {
        reverse(acc)
    } else {
        xav_int_range(al_wrap((lo + 1)), hi, cons(lo, acc))
    }
}

/// Emit register-immediate tests for one ALU opcode across a list of target registers.
pub fn xav_gen_aluri_regs(op: i64, regs: XaiIntList, imms: XaiIntList, acc: Vec<Val>) -> Vec<Val> {
    if regs.is_none() {
        acc
    } else {
        xav_gen_aluri_regs(op, tail(regs), imms, xav_gen_aluri_imms(op, head(regs), imms, acc))
    }
}

/// Emit register-immediate tests for one opcode/register pair over all immediate classes.
pub fn xav_gen_aluri_imms(op: i64, r: i64, imms: XaiIntList, acc: Vec<Val>) -> Vec<Val> {
    if imms.is_none() {
        acc
    } else {
        xav_gen_aluri_imms(op, r, tail(imms), cons(vec![op, r, head(imms)], acc))
    }
}

/// Generate register-register encoder tests across a list of opcodes and register pairs.
pub fn xav_gen_rr_ops(ops: XaiIntList, pairs: XaiIntPairList, acc: Vec<Val>) -> Vec<Val> {
    if ops.is_none() {
        acc
    } else {
        xav_gen_rr_ops(tail(ops), pairs, xav_gen_rr_pairs(head(ops), pairs, acc))
    }
}

/// Emit one register-register opcode across low/high REX-boundary register pairs.
pub fn xav_gen_rr_pairs(op: i64, pairs: XaiIntPairList, acc: Vec<Val>) -> Vec<Val> {
    if pairs.is_none() {
        acc
    } else {
        let p = head(pairs);
        xav_gen_rr_pairs(op, tail(pairs), cons(vec![op, head(p), tail(p)], acc))
    }
}

/// Generate SSE2/AVX2/32-bit memory-operand encoder tests across registers, bases, and displacements.
pub fn xav_gen_sse_mem(op: i64, xregs: XaiIntList, bases: XaiIntList, disps: XaiIntList, acc: Vec<Val>) -> Vec<Val> {
    if xregs.is_none() {
        acc
    } else {
        xav_gen_sse_mem(op, tail(xregs), bases, disps, xav_gen_sse_mem_bases(op, head(xregs), bases, disps, acc))
    }
}

/// Sweep one SSE/AVX memory opcode for a fixed vector/GPR register across tricky base registers.
pub fn xav_gen_sse_mem_bases(op: i64, xr: i64, bases: XaiIntList, disps: XaiIntList, acc: Vec<Val>) -> Vec<Val> {
    if bases.is_none() {
        acc
    } else {
        xav_gen_sse_mem_bases(op, xr, tail(bases), disps, xav_gen_sse_mem_disps(op, xr, head(bases), disps, acc))
    }
}

/// Emit load or store memory-operand test instructions across displacements for one reg/base pair.
pub fn xav_gen_sse_mem_disps(op: i64, xr: i64, base: i64, disps: XaiIntList, acc: Vec<Val>) -> Vec<Val> {
    if disps.is_none() {
        acc
    } else {
        let d = head(disps);
        let ins = if ((op == 96) ||
                (op == 98) ||
                (op == 107) ||
                (op == 136) ||
                (op == 115) ||
                (op == 122) ||
                (op == 128) ||
                (op == 151)) {
            vec![op, base, d, xr]
        } else {
            vec![op, xr, base, d]
        };
        xav_gen_sse_mem_disps(op, xr, base, tail(disps), cons(ins, acc))
    }
}

/// Emit k 1-byte push-rax instructions to step alignment offset before testing align16 padding.
pub fn xav_push_rax_n(k: i64, acc: Vec<Val>) -> Vec<Val> {
    if (k <= 0) {
        acc
    } else {
        xav_push_rax_n(al_wrap((k - 1)), cons(vec![18, 0], acc))
    }
}

/// Loop over alignment shifts 1..15 to cover every multi-byte NOP length emitted by align16.
pub fn xav_gen_align16_shifts_loop(k: i64, acc: Vec<Val>) -> Vec<Val> {
    if (k > 15) {
        acc
    } else {
        let __th_1 = acc;
        let __th_2 = xav_push_rax_n(k, __th_1);
        let __th_3 = cons(vec![51], __th_2);
        xav_gen_align16_shifts_loop(al_wrap((k + 1)), __th_3)
    }
}

/// Exercise all 15 16-byte alignment residues (testing all 7 NOP lengths 1..7 in xa-push-nops-raw!)
pub fn xav_gen_align16_shifts(acc: Vec<Val>) -> Vec<Val> {
    xav_gen_align16_shifts_loop(1, cons(vec![51], acc))
}

/// Exercise all 31 32-byte alignment residues of align32 (191), covering pads of 1..31 bytes.
pub fn xav_gen_align32_shifts_loop(k: i64, acc: Vec<Val>) -> Vec<Val> {
    if (k > 31) {
        acc
    } else {
        let __th_1 = acc;
        let __th_2 = xav_push_rax_n(k, __th_1);
        let __th_3 = cons(vec![191], __th_2);
        xav_gen_align32_shifts_loop(al_wrap((k + 1)), __th_3)
    }
}

/// Exercise all 63 64-byte alignment residues of align64 (267), covering pads of 1..63 bytes.
pub fn xav_gen_align64_shifts_loop(k: i64, acc: Vec<Val>) -> Vec<Val> {
    if (k > 63) {
        acc
    } else {
        let __th_1 = acc;
        let __th_2 = xav_push_rax_n(k, __th_1);
        let __th_3 = cons(vec![267], __th_2);
        xav_gen_align64_shifts_loop(al_wrap((k + 1)), __th_3)
    }
}

/// Cross product helpers for the R5 opcodes 140..150 and indexed-with-displacement forms:
/// (xav-gen-cross op (list vals1 vals2 ...) acc) conses (op v1 v2 ...) for every combination.
/// Extend every accumulated operand prefix tuple with each candidate value for Cartesian test generation.
pub fn xav_cross_ext(prefixes: Vec<Vec<Val>>, vals: Vec<Val>, acc: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if prefixes.is_none() {
        acc
    } else {
        xav_cross_ext(tail(prefixes), vals, xav_cross_ext_vals(head(prefixes), vals, acc))
    }
}

/// Append each value in a domain list onto a single operand prefix tuple.
pub fn xav_cross_ext_vals(p: Vec<Val>, vals: Vec<Val>, acc: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if vals.is_none() {
        acc
    } else {
        xav_cross_ext_vals(p, tail(vals), cons(cons(head(vals), p), acc))
    }
}

/// Build the full Cartesian product of operand value lists for exhaustive encoder matrix tests.
pub fn xav_cross_loop(prefixes: Vec<Vec<Val>>, lists: Vec<Val>) -> Vec<Vec<Val>> {
    if lists.is_none() {
        prefixes
    } else {
        xav_cross_loop(xav_cross_ext(prefixes, head(lists), None), tail(lists))
    }
}

/// Prepend an opcode onto each generated operand tuple and push onto the IR accumulator.
pub fn xav_cross_emit(op: i64, tuples: Vec<Vec<Val>>, acc: Vec<Val>) -> Vec<Val> {
    if tuples.is_none() {
        acc
    } else {
        xav_cross_emit(op, tail(tuples), cons(cons(op, reverse(head(tuples))), acc))
    }
}

/// Emit instructions for the Cartesian product of operand lists under one opcode.
pub fn xav_gen_cross(op: i64, lists: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    xav_cross_emit(op, xav_cross_loop(vec![None], lists), acc)
}

/// Sweep extended encodings over their register, displacement, and immediate boundaries.
pub fn xav_gen_r5_ops(ccs: XaiStrList, a0: Vec<Val>) -> Vec<Val> {
    let regs16 = vec![0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15];
    let dst = vec![0, 15];
    let tb = vec![0, 3, 4, 5, 8, 12, 13, 15];
    let ti = vec![0, 1, 5, 12, 13, 15];
    let ds = vec![0, 1, -1, 127, -128, 128, -129, 65536, -65536];
    let ids = vec![0, -128, 127, 128, -129, 70000];
    let vds = vec![0, 8, 127, 128, -128, -129, 4096];
    let __th_1 = a0;
    let __th_2 = xav_gen_cross(140, vec![ccs, regs16], __th_1);
    let __th_3 = xav_gen_cross(141, vec![regs16], __th_2);
    let __th_4 = xav_gen_cross(142, vec![tb, ds, vec![-1, -2147483648, 0, 127, 2147483647]], __th_3);
    let __th_5 = xav_gen_cross(143, vec![vec![0, 8, 15], tb, ds], __th_4);
    let __th_6 = xav_gen_cross(245, vec![vec![0, 8, 15], tb, ds], __th_5);
    let __th_7 = xav_gen_cross(144, vec![tb, ds, vec![0, 3, 4, 5, 8, 12, 15]], __th_6);
    let __th_8 = xav_gen_cross(145, vec![vec![8, 16, 32], vec![0, 5, 8, 15], regs16], __th_7);
    let __th_9 = xav_gen_cross(148, vec![dst, vec![0, 3, 4, 5, 12, 13], ti, vec![0, 1, 2, 3], ids], __th_8);
    let __th_10 = xav_gen_cross(150, vec![vec![0, 8, 4096, 65496, 63424, 2147483647], vec![-1, -2147483648, 0, 2147483647, 7]], __th_9);
    let __th_11 = xav_gen_cross(40, vec![dst, vec![0, 4, 5, 12, 13], vec![1, 5, 12, 15], ids], __th_10);
    let __th_12 = xav_gen_cross(41, vec![vec![0, 4, 5, 12, 13], vec![1, 5, 12, 15], dst, ids], __th_11);
    let __th_13 = xav_gen_cross(42, vec![dst, vec![0, 4, 5, 12, 13], vec![1, 5, 12, 15], ids], __th_12);
    let __th_14 = xav_gen_cross(43, vec![vec![0, 4, 5, 12, 13], vec![1, 5, 12, 15], dst, ids], __th_13);
    let __th_15 = xav_gen_cross(44, vec![dst, vec![0, 4, 5, 12, 13], vec![1, 5, 12, 15], ids], __th_14);
    let __th_16 = xav_gen_cross(45, vec![vec![0, 4, 5, 12, 13], vec![1, 5, 12, 15], dst, ids], __th_15);
    let __th_17 = xav_gen_cross(187, vec![dst, vec![0, 4, 5, 12, 13], vec![1, 5, 12, 15], ids], __th_16);
    let __th_18 = xav_gen_cross(188, vec![vec![0, 4, 5, 12, 13], vec![1, 5, 12, 15], dst, ids], __th_17);
    let __th_19 = xav_gen_cross(246, vec![dst, vec![0, 4, 5, 12, 13], vec![1, 5, 12, 15], ids], __th_18);
    let __th_20 = xav_gen_cross(247, vec![dst, vec![0, 4, 5, 12, 13], vec![1, 5, 12, 15], ids], __th_19);
    let __th_21 = xav_gen_cross(248, vec![vec![0, 4, 5, 12, 13], vec![1, 5, 12, 15], dst, ids], __th_20);
    let __th_22 = xav_gen_cross(190, vec![vec![0, 4, 5, 12, 13], vec![1, 5, 12, 15], dst, ids, vec![23, 24, 25, 26, 27]], __th_21);
    let __th_23 = xav_gen_cross(120, vec![dst, vec![0, 4, 5, 12, 13], vec![1, 5, 12, 15], ids], __th_22);
    let __th_24 = xav_gen_cross(196, vec![vec![0, 7, 8, 15], vec![0, 4, 5, 12, 13], vec![1, 5, 12, 15], ids, vec![0, 1, 2, 3]], __th_23);
    let __th_25 = xav_gen_cross(197, vec![vec![0, 7, 8, 15], vec![0, 4, 5, 12, 13], vec![1, 5, 12, 15], ids, vec![0, 1, 2, 3]], __th_24);
    let __th_26 = xav_gen_cross(210, vec![
        vec![0, 7, 8, 15],
        vec![0, 4, 5, 8, 12, 13],
        vec![0, 1, 5, 8, 12, 13],
        vds,
        vec![0, 3],
        vec![0, 1, 2, 3]
    ], __th_25);
    let __th_27 = xav_gen_cross(211, vec![
        vec![0, 4, 5, 8, 12, 13],
        vec![0, 1, 5, 8, 12, 13],
        vec![0, 7, 8, 15],
        vds,
        vec![0, 3],
        vec![0, 1, 2, 3]
    ], __th_26);
    let __th_28 = xav_gen_sse_mem(151, vec![0, 7, 8, 12, 15], vec![0, 4, 5, 12, 13], vec![0, 16, -16, 256], __th_27);
    let __th_29 = xav_gen_rr_ops(vec![
        152,
        153,
        154,
        156,
        158,
        159,
        160,
        179,
        181,
        184,
        185,
        192,
        193,
        194,
        195,
        198,
        199,
        200,
        201,
        202,
        203,
        204,
        205,
        206,
        208,
        209,
        240,
        241,
        242
    ], vec![cons(0, 1), cons(0, 7), cons(7, 8), cons(8, 12), cons(12, 15), cons(15, 0)], __th_28);
    let __th_30 = xav_gen_cross(239, vec![vec![0, 7, 8, 15], vec![0, 7, 8, 15], vec![0, 1, 2, 3]], __th_29);
    let __th_31 = xav_gen_cross(155, vec![vec![0, 7, 8, 15], vec![0, 7, 8, 15], vec![0, 14, 27, 177, 255]], __th_30);
    let __th_32 = xav_gen_cross(157, vec![vec![0, 7, 8, 15], vec![0, 7, 8, 15], vec![0, 4, 8, 12, 16, 255]], __th_31);
    let __th_33 = xav_gen_cross(161, vec![vec![0, 7, 8, 15], vec![0, 7, 8, 15], vec![0, 7, 8, 15]], __th_32);
    let __th_34 = xav_gen_cross(162, vec![vec![0, 7, 8, 15], vec![0, 7, 8, 15], vec![0, 7, 8, 15]], __th_33);
    let __th_35 = xav_gen_cross(163, vec![regs16, regs16], __th_34);
    let __th_36 = xav_gen_rr_ops(vec![164, 165, 166, 167, 168, 169, 170, 173], vec![cons(0, 1), cons(0, 7), cons(7, 8), cons(8, 12), cons(12, 15), cons(15, 0)], __th_35);
    let __th_37 = xav_gen_sse_mem(171, vec![0, 7, 8, 12, 15], vec![0, 4, 5, 12, 13], vec![0, 16, -16, 256], __th_36);
    let __th_38 = xav_gen_cross(172, vec![vec![0, 8, 15], vec![0, 7, 12], vec![0, 8, 15]], __th_37);
    let __th_39 = xav_gen_cross(174, vec![vec![0, 8, 15], vec![0, 7, 12], vec![0, 8, 15]], __th_38);
    let __th_40 = xav_gen_cross(175, vec![vec![0, 8, 15], vec![0, 7, 12], vec![0, 8, 15]], __th_39);
    let __th_41 = xav_gen_cross(176, vec![vec![0, 8, 15], vec![0, 7, 12], vec![0, 8, 15]], __th_40);
    let __th_42 = xav_gen_cross(212, vec![vec![0, 7, 8, 15], vec![0, 7, 8, 15], vec![0, 7, 8, 15]], __th_41);
    let __th_43 = xav_gen_cross(213, vec![vec![0, 7, 8, 15], vec![0, 7, 8, 15], vec![0, 7, 8, 15]], __th_42);
    let __th_44 = xav_gen_rr_ops(vec![214], vec![cons(0, 1), cons(0, 7), cons(7, 8), cons(8, 12), cons(12, 15), cons(15, 0), cons(9, 9)], __th_43);
    let __th_45 = xav_gen_fpx_ops(__th_44);
    let __th_46 = xav_gen_cross(177, vec![regs16], __th_45);
    xav_gen_cross(178, vec![regs16], __th_46)
}

/// Exercise both REX/VEX extension bits and each VEX.vvvv extension independently.
// local
fn xav_gen_fpx_ops(acc: Vec<Val>) -> Vec<Val> {
    let r = vec![0, 7, 8, 15];
    let rr = vec![r, r];
    let rrr = vec![r, r, r];
    let __th_1 = acc;
    let __th_2 = xav_gen_cross(215, rrr, __th_1);
    let __th_3 = xav_gen_cross(216, rrr, __th_2);
    let __th_4 = xav_gen_cross(217, rr, __th_3);
    let __th_5 = xav_gen_cross(218, rr, __th_4);
    let __th_6 = xav_gen_cross(219, rr, __th_5);
    let __th_7 = xav_gen_cross(220, vec![r, vec![0, 8, 15]], __th_6);
    let __th_8 = xav_gen_cross(221, vec![r, r, vec![0, 136, 221, 255]], __th_7);
    let __th_9 = xav_gen_cross(222, rr, __th_8);
    let __th_10 = xav_gen_cross(223, vec![r, r, vec![0, 3, 7]], __th_9);
    let __th_11 = xav_gen_cross(224, rr, __th_10);
    let __th_12 = xav_gen_cross(225, rr, __th_11);
    let __th_13 = xav_gen_cross(226, vec![r, r, vec![0]], __th_12);
    let __th_14 = xav_gen_cross(235, vec![vec![0, 3, 7, 8, 11, 15]], __th_13);
    let __th_15 = xav_gen_cross(236, vec![vec![0, 3, 7, 8, 11, 15]], __th_14);
    let __th_16 = xav_gen_cross(238, vec![vec![0, 3, 6, 7, 8, 11, 15]], __th_15);
    let __th_17 = xav_gen_cross(249, rrr, __th_16);
    let __th_18 = xav_gen_cross(250, rrr, __th_17);
    let __th_19 = xav_gen_cross(251, rrr, __th_18);
    let __th_20 = xav_gen_cross(252, rrr, __th_19);
    let __th_21 = xav_gen_cross(253, vec![r, r, vec![0, 1, 27, 30, 31, 32, 63, 255]], __th_20);
    let __th_22 = xav_gen_cross(254, vec![r, r, vec![0, 1, 27, 30, 31, 32, 63, 255]], __th_21);
    let __th_23 = xav_gen_cross(255, vec![r, r, vec![0, 177, 238, 255]], __th_22);
    let __th_24 = xav_gen_cross(256, rr, __th_23);
    let __th_25 = xav_gen_cross(257, vec![r, r, r, vec![0, 1]], __th_24);
    let __th_26 = xav_gen_cross(258, vec![r, r, vec![0, 1]], __th_25);
    let __th_27 = xav_gen_cross(259, rr, __th_26);
    let __th_28 = xav_gen_cross(260, rr, __th_27);
    let __th_29 = xav_gen_cross(262, vec![r, r, vec![0, 1, 2, 3, 8, 9, 10, 11]], __th_28);
    let __th_30 = xav_gen_cross(264, rrr, __th_29);
    let __th_31 = xav_gen_cross(265, vec![r, r, vec![0, 1, 7, 31, 63, 128, 255]], __th_30);
    let __th_32 = xav_gen_cross(268, rrr, __th_31);
    let __th_33 = xav_gen_cross(269, rrr, __th_32);
    let __th_34 = xav_gen_cross(270, vec![r, r, r, vec![0, 1, 2, 14, 17, 30, 31]], __th_33);
    let __th_35 = xav_gen_cross(271, vec![vec![0, 4, 5, 7, 8, 12, 13, 15], r], __th_34);
    let __th_36 = xav_gen_cross(272, vec![vec![0, 4, 5, 7, 8, 12, 13, 15], r], __th_35);
    append(
        vec![
            vec![227],
            vec![228],
            vec![229],
            vec![230],
            vec![231],
            vec![232],
            vec![233],
            vec![234],
            vec![237],
            vec![243],
            vec![244]
        ],
        __th_36
    )
}

/// Build exhaustive executable IR covering all 172 executable opcodes in 0..179 (excluding data pseudos 46..50 and
/// reserved 146, 147, 149) plus indexed-with-displacement forms (40..45, 120, 148).
pub fn xav_build_enc_code_ir() -> Vec<Val> {
    let ccs = vec!["e", "ne", "l", "le", "g", "ge", "b", "be", "a", "ae", "o", "no", "s", "ns"];
    let tricky_bases = vec![0, 3, 4, 5, 8, 12, 13, 15];
    let tricky_idxs = vec![0, 1, 5, 12, 13, 15];
    let disps = vec![0, 1, -1, 127, -128, 128, -129, 65536, -65536];
    let movri_imms = vec![
        0,
        1,
        -1,
        127,
        -128,
        128,
        2147483647,
        -2147483648,
        4294967295,
        -4294967296,
        1152921504606846975,
        -1152921504606846976,
        -9223372036854775808
    ];
    let rr_pairs = vec![cons(0, 1), cons(3, 4), cons(5, 12), cons(8, 13), cons(14, 15), cons(15, 0)];
    let x_pairs = vec![cons(0, 1), cons(0, 7), cons(7, 8), cons(8, 12), cons(12, 15), cons(15, 0)];
    let xregs = vec![0, 7, 8, 12, 15];
    let m_bases = vec![0, 4, 5, 12, 13];
    let m_disps = vec![0, 16, -16, 256];
    let a = xav_push_insts(None, 0(".Lstart"), 0("_start"));
    let a_2 = xav_gen_rr_pairs(1, rr_pairs, a);
    let a_3 = xav_gen_mov_mem_bases(tricky_bases, disps, a_2);
    let a_4 = xav_gen_mov_ri_imms(vec![0, 3, 4, 5, 8, 12, 13, 15], movri_imms, a_3);
    let a_5 = xav_gen_jcc_all(5, ccs, ".Lfar", a_4);
    let a_6 = xav_push_insts(a_5, 7(".Lfar"));
    let a_7 = xav_push_insts(a_6, 9(".Lfar"));
    let a_8 = xav_push_insts(a_7, 0(".Lsh_bwd"));
    let a_9 = xav_gen_jcc_all(6, ccs, ".Lsh_fwd", a_8);
    let a_10 = xav_push_insts(a_9, 8(".Lsh_fwd"));
    let a_11 = xav_push_insts(a_10, 6("e", ".Lsh_bwd"));
    let a_12 = xav_push_insts(a_11, 8(".Lsh_bwd"));
    let a_13 = xav_push_insts(a_12, 0(".Lsh_fwd"));
    let a_14 = xav_gen_aluri_ops(vec![10, 11, 12, 31, 32, 33], vec![0, 4, 5, 8, 12, 15], vec![0, 1, -1, 127, -128, 128, -1000, 100000], a_13);
    let a_15 = xav_gen_aluri_regs(13, vec![0, 1, 3, 4, 5, 7, 8, 12, 15], vec![0, 7, 127, 128, 65535, -1], a_14);
    let a_16 = xav_push_insts(a_15, 15(0, ".Lfar"), 15(12, ".Lfar"), 15(15, ".Lstart"));
    let a_17 = xav_push_insts(a_16, 16(0, ".Lfar"), 16(13, ".Lfar"), 16(15, ".Lstart"));
    let a_18 = xav_push_insts(a_17, 17(".Lfar", 0), 17(".Lfar", 12), 17(".Lstart", 15));
    let a_19 = xav_push_insts(a_18, 180(0, ".Lfar"), 180(7, ".Lfar"), 180(8, ".Lfar"), 180(15, ".Lstart"));
    let a_20 = xav_push_insts(a_19, 18(0), 18(5), 18(8), 18(15));
    let a_21 = xav_push_insts(a_20, 19(15), 19(8), 19(5), 19(0));
    let a_22 = xav_push_insts(a_21, 20(0), 20(7), 20(-128), 20(127), 20(128), 20(100000), 20(-100000));
    let a_23 = xav_gen_rr_ops(vec![22, 23, 24, 25, 26, 27, 28, 29, 30, 37, 263], rr_pairs, a_22);
    let a_24 = xav_gen_aluri_ops(vec![34, 35, 36], vec![0, 1, 8, 12, 15], vec![1, 3, 7, 31, 63], a_23);
    let a_25 = xav_push_insts(a_24, 57(0), 57(12), 58(1), 58(15), 67(8), 67(13));
    let a_26 = xav_push_insts(a_25, 38(0, 0, 0), 38(15, 4, 0), 38(8, 5, 0), 38(12, 12, 16), 38(13, 13, 128));
    let a_27 = xav_push_insts(a_26, 39(0, 0, 0), 39(4, 0, 4), 39(5, 0, 7), 39(12, 16, 12), 39(13, 128, 15));
    let a_28 = xav_gen_sib_all(vec![0, 4, 5, 12, 13], tricky_idxs, a_27);
    let a_29 = xav_gen_align16_shifts(a_28);
    let a_30 = xav_gen_align32_shifts_loop(1, cons(vec![191], a_29));
    let a_31 = xav_gen_align64_shifts_loop(1, cons(vec![267], a_30));
    let a_32 = xav_push_insts(a_31, 52(), 53(), 54(), 55());
    let a_33 = xav_gen_rr_pairs(56, rr_pairs, a_32);
    let a_34 = xav_push_insts(a_33, 59(0), 59(11), 59(15), 60(2), 60(11), 60(12));
    let a_35 = xav_push_insts(
        a_34,
        61(0),
        61(12),
        62(3),
        62(15),
        63(1),
        63(13),
        64(2),
        64(14),
        65(6),
        65(11),
        66(7),
        66(15),
        238(6),
        238(11)
    );
    let a_36 = xav_push_insts(a_35, 68(), 75());
    let a_37 = xav_gen_rr_ops(vec![69, 78, 139, 189], rr_pairs, a_36);
    let a_38 = xav_push_insts(a_37, 70(0, 0), 70(9, 224), 70(15, 65496), 71(0, 0), 71(216, 9), 71(65496, 15));
    let a_39 = xav_push_insts(
        a_38,
        72(3, 0, 0),
        72(4, 8, 12),
        72(13, 0, 15),
        73(0, 0, 1),
        73(12, 16, 14),
        73(5, 0, 9),
        74(3, 0, 2),
        74(12, 128, 15),
        74(13, 0, 8)
    );
    let a_40 = xav_gen_cmov_all(ccs, a_39);
    let a_41 = xav_push_insts(a_40, 77(0, 3, 8), 77(8, 15, -128), 77(12, 13, 100000));
    let a_42 = xav_gen_rr_ops(vec![79, 80, 84, 92, 93], x_pairs, a_41);
    let a_43 = xav_gen_sse_mem(81, xregs, m_bases, m_disps, a_42);
    let a_44 = xav_gen_rr_ops(vec![82, 83, 85, 86, 87, 88, 89, 90, 91, 94, 99, 100, 101, 102], x_pairs, a_43);
    let a_45 = xav_gen_sse_mem(95, xregs, m_bases, m_disps, a_44);
    let a_46 = xav_gen_sse_mem(96, xregs, m_bases, m_disps, a_45);
    let a_47 = xav_gen_sse_mem(97, xregs, m_bases, m_disps, a_46);
    let a_48 = xav_gen_sse_mem(98, xregs, m_bases, m_disps, a_47);
    let a_49 = xav_push_insts(a_48, 103(), 104(), 105());
    let a_50 = xav_gen_sse_mem(106, xregs, m_bases, m_disps, a_49);
    let a_51 = xav_gen_sse_mem(107, xregs, m_bases, m_disps, a_50);
    let a_52 = xav_push_insts(a_51, 108(0, 7, 8), 108(8, 12, 15), 108(15, 0, 12));
    let a_53 = xav_push_insts(a_52, 109(0, 7, 8), 109(12, 15, 0), 109(8, 8, 15));
    let a_54 = xav_push_insts(a_53, 110(0, 7, 8), 110(8, 12, 15), 110(15, 8, 0), 110(15, 8, 12, 0));
    let a_55 = xav_gen_sse_mem(111, xregs, m_bases, m_disps, a_54);
    let a_56 = xav_push_insts(a_55, 112(0, 7, 0), 112(0, 7, 1), 112(8, 15, 0), 112(15, 12, 1));
    let a_57 = xav_push_insts(a_56, 113(0, 0, 0), 113(8, 12, 15), 113(15, 15, 15));
    let a_58 = xav_gen_sse_mem(114, xregs, m_bases, m_disps, a_57);
    let a_59 = xav_gen_sse_mem(115, xregs, m_bases, m_disps, a_58);
    let a_60 = xav_gen_rr_ops(vec![116, 117, 118, 119, 132, 133], x_pairs, a_59);
    let a_61 = xav_push_insts(a_60, 132(4, 0), 132(5, 8), 132(13, 15));
    let a_62 = xav_push_insts(a_61, 120(0, 0, 1), 120(15, 4, 5), 120(8, 5, 12), 120(12, 12, 13), 120(14, 13, 15));
    let a_63 = xav_gen_sse_mem(121, xregs, m_bases, m_disps, a_62);
    let a_64 = xav_gen_sse_mem(134, xregs, m_bases, m_disps, a_63);
    let a_65 = xav_gen_sse_mem(135, xregs, m_bases, m_disps, a_64);
    let a_66 = xav_gen_sse_mem(261, xregs, m_bases, m_disps, a_65);
    let a_67 = xav_gen_sse_mem(136, xregs, m_bases, m_disps, a_66);
    let a_68 = xav_gen_aluri_ops(vec![137], vec![0, 1, 3, 8, 12, 15], vec![0, 1, 7, 13, 16, 31], a_67);
    let a_69 = xav_gen_aluri_ops(vec![266], vec![0, 1, 3, 8, 12, 15], vec![-128, -1, 0, 1, 127, 1000, -1000], a_68);
    let a_70 = xav_gen_aluri_ops(vec![183], xav_int_range(0, 16, None), xav_int_range(1, 64, None), a_69);
    let a_71 = xav_push_insts(a_70, 186(0), 186(1), 186(2));
    let a_72 = xav_push_insts(a_71, 138(0), 138(1), 138(3), 138(7), 138(8), 138(12), 138(15));
    let a_73 = xav_push_insts(
        a_72,
        207(0),
        207(1),
        207(3),
        207(4),
        207(5),
        207(7),
        207(8),
        207(12),
        207(13),
        207(15)
    );
    let a_74 = xav_gen_sse_mem(122, xregs, m_bases, m_disps, a_73);
    let a_75 = xav_push_insts(a_74, 123(0, 7, 8), 123(8, 12, 15), 123(15, 0, 12));
    let a_76 = xav_push_insts(a_75, 124(0, 7, 8), 124(12, 15, 0), 124(8, 8, 15));
    let a_77 = xav_push_insts(a_76, 125(0, 7, 8), 125(8, 12, 15), 125(15, 8, 0), 125(0, 15, 8, 0));
    let a_78 = xav_gen_sse_mem(126, xregs, m_bases, m_disps, a_77);
    let a_79 = xav_gen_sse_mem(127, xregs, m_bases, m_disps, a_78);
    let a_80 = xav_gen_sse_mem(128, xregs, m_bases, m_disps, a_79);
    let a_81 = xav_push_insts(a_80, 129(0, 7, 8), 129(8, 12, 15), 129(15, 0, 12));
    let a_82 = xav_push_insts(a_81, 130(0, 7, 8), 130(12, 15, 0), 130(8, 8, 15));
    let a_83 = xav_push_insts(a_82, 131(0, 7, 8), 131(8, 12, 15), 131(15, 8, 0));
    let a_84 = xav_gen_r5_ops(ccs, a_83);
    let a_85 = xav_push_insts(a_84, 21(), 0(".Lfar"));
    reverse(a_85)
}

/// Build IR for xa-check-enc-sizes covering all 177 active opcodes in 0..179 (adds data pseudos 46..50).
pub fn xav_build_enc_all114_ir() -> Vec<Val> {
    let tail_2: Vec<Val> = vec![
        vec![50],
        vec![46, 123456789],
        vec![47, "_start"],
        vec![48, "hello_alien"],
        vec![49, 13],
        vec![50],
        vec![51]
    ];
    xav_append_fast(xav_build_enc_code_ir(), tail_2)
}

/// Skip one horizontal whitespace run without constructing a list of individual bytes.
// local
fn xav_skip_hws(s: String, i: i64, n: i64) -> i64 {
    if ((i < n) &&
        al_truthy(&({
            let b = al_at(s, i);
            ((b == 32) || (b == 9))
        }))) {
        xav_skip_hws(s, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// Preserve existing single spaces and slice only at tabs or runs that actually need normalizing.
// local
fn xav_collapse_ws_loop(s: String, i: i64, n: i64, start: i64, acc: XaiStrList) -> String {
    if (i >= n) {
        if acc.is_none() {
            s
        } else {
            bytes_concat(reverse(cons((&s[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)))
        }
    } else {
        let b = al_at(s, i);
        if ((b == 32) || (b == 9)) {
            let end = xav_skip_hws(s, al_wrap((i + 1)), n);
            if ((b == 32) && (end == al_wrap((i + 1)))) {
                xav_collapse_ws_loop(s, end, n, start, acc)
            } else {
                xav_collapse_ws_loop(s, end, n, end, cons(" ", cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)))
            }
        } else {
            xav_collapse_ws_loop(s, al_wrap((i + 1)), n, start, acc)
        }
    }
}

/// Trim and normalize horizontal whitespace without changing instruction boundaries or operands.
pub fn xav_collapse_ws(s: String) -> String {
    let t1 = xav_trim(s);
    xav_collapse_ws_loop(t1, 0, t1.len(), 0, None)
}

/// Truncate a disassembly line at the first occurrence of a delimiter byte (e.g. '#' or '<').
pub fn xav_strip_from_char(s: String, ch_byte: i64) -> String {
    let p = bytes_find_byte(s, 0, ch_byte);
    if (p < 0) {
        s
    } else {
        (&s[0..p] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Extract the resolved hex target address from an objdump '# <hex>' RIP-relative comment.
pub fn xav_extract_comment_addr(raw: String) -> Val {
    let h = bytes_find_byte(raw, 0, 35);
    if (h < 0) {
        None
    } else {
        let after = xav_trim((&raw[al_wrap((h + 1))..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        let sp = bytes_find_byte(after, 0, 32);
        let tok = if (sp < 0) {
            after
        } else {
            (&after[0..sp] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        };
        xav_parse_hex(tok)
    }
}

/// Strip objdump comments, symbol tags, extra whitespace, and redundant bare 'rex ' prefixes.
pub fn xav_pre_clean_disasm(raw: String) -> String {
    let s0 = xav_strip_from_char(raw, 35);
    let s1 = xav_strip_from_char(s0, 60);
    let s2 = xav_collapse_ws(s1);
    if al_truthy(&(xav_str_starts_with_p(s2, "rex "))) {
        (&s2[4..s2.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        s2
    }
}

/// Replace [rip+...] / [rip-...] with exact resolved target index TGT#<idx> or offset OFF#<off>!
pub fn xav_norm_rip_expr(s: String, rip_tgt: Val, a2i: XaiIntIntMap, base_addr: Val) -> Val {
    let p0 = string_find(s, "[rip+", 0);
    let p = (if (p0 >= 0) { p0 } else { string_find(s, "[rip-", 0) });
    if (p < 0) {
        (true, s, None)
    } else {
        let rb = bytes_find_byte(s, p, 93);
        if (rb < 0) {
            (None, s, "malformed [rip...] operand")
        } else if rip_tgt.is_none() {
            (None, s, concat("missing resolved target address for RIP-relative insn: ", s))
        } else {
            let rep = if a2i.contains_key(rip_tgt) {
                concat("[rip->TGT#", a2i.get(rip_tgt).to_string(), "]")
            } else {
                concat("[rip->OFF#", (rip_tgt - base_addr).to_string(), "]")
            };
            (true, concat((&s[0..p] /* approximate: byte-string sub, panics off a UTF-8 boundary */), rep, (&s[al_wrap((rb + 1))..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)), None)
        }
    }
}

/// Canonicalize 32-bit GPR names to 64-bit names when comparing zero-extending mov-u32 encodings.
pub fn xav_reg32_to_64(r: String) -> String {
    if (r == "eax") {
        "rax"
    } else if (r == "ecx") {
        "rcx"
    } else if (r == "edx") {
        "rdx"
    } else if (r == "ebx") {
        "rbx"
    } else if (r == "esp") {
        "rsp"
    } else if (r == "ebp") {
        "rbp"
    } else if (r == "esi") {
        "rsi"
    } else if (r == "edi") {
        "rdi"
    } else if (r == "r8d") {
        "r8"
    } else if (r == "r9d") {
        "r9"
    } else if (r == "r10d") {
        "r10"
    } else if (r == "r11d") {
        "r11"
    } else if (r == "r12d") {
        "r12"
    } else if (r == "r13d") {
        "r13"
    } else if (r == "r14d") {
        "r14"
    } else if (r == "r15d") {
        "r15"
    } else {
        r
    }
}

/// Canonicalize 8-bit GPR names to 64-bit names when comparing short test-imm7 encodings.
pub fn xav_reg8_to_64(r: String) -> String {
    if (r == "al") {
        "rax"
    } else if (r == "cl") {
        "rcx"
    } else if (r == "dl") {
        "rdx"
    } else if (r == "bl") {
        "rbx"
    } else if (r == "spl") {
        "rsp"
    } else if (r == "bpl") {
        "rbp"
    } else if (r == "sil") {
        "rsi"
    } else if (r == "dil") {
        "rdi"
    } else if (r == "r8b") {
        "r8"
    } else if (r == "r9b") {
        "r9"
    } else if (r == "r10b") {
        "r10"
    } else if (r == "r11b") {
        "r11"
    } else if (r == "r12b") {
        "r12"
    } else if (r == "r13b") {
        "r13"
    } else if (r == "r14b") {
        "r14"
    } else if (r == "r15b") {
        "r15"
    } else {
        r
    }
}

/// Return true if a disassembled mnemonic is an x86-64 direct jump, call, or conditional branch.
pub fn xav_is_branch_mnem_p(m: String) -> bool {
    (
        (m == "jmp") ||
        (
            (m == "call") ||
            (
                (m == "je") ||
                (
                    (m == "jne") ||
                    (
                        (m == "jl") ||
                        (
                            (m == "jle") ||
                            (
                                (m == "jg") ||
                                (
                                    (m == "jge") ||
                                    (
                                        (m == "jb") ||
                                        (
                                            (m == "jbe") ||
                                            (
                                                (m == "ja") ||
                                                ((m == "jae") || ((m == "jo") || ((m == "jno") || ((m == "js") || (m == "jns")))))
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

/// Tight NOP filter: match ONLY genuine NOP encodings (never arbitrary "data16 ..." instructions!)
pub fn xav_is_nop_line_p(s: String) -> bool {
    if (s == "nop") {
        true
    } else {
        al_or(
            xav_str_starts_with_p(s, "nop "),
            || al_or(
                xav_str_starts_with_p(s, "cs nop"),
                || al_or(
                    xav_str_starts_with_p(s, "data16 cs nop"),
                    || al_or(
                        xav_str_starts_with_p(s, "data16 nop"),
                        || ((s == "data16 xchg ax,ax") || (s == "xchg ax,ax"))
                    )
                )
            )
        )
    }
}

/// Canonicalize one objdump Intel-syntax instruction, resolving exact branch and RIP targets to indices.
pub fn xav_norm_disasm_insn(raw: String, a2i: XaiIntIntMap, base_addr: Val) -> Val {
    let rip_tgt = xav_extract_comment_addr(raw);
    let s3 = xav_pre_clean_disasm(raw);
    let s4 = if al_truthy(&(xav_str_starts_with_p(s3, "movabs "))) {
        concat("mov ", (&s3[7..s3.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        s3
    };
    let (ok_r, s5, err_r) = xav_norm_rip_expr(s4, rip_tgt, a2i, base_addr);
    if ok_r.is_none() {
        (None, s5, err_r)
    } else {
        let sp = bytes_find_byte(s5, 0, 32);
        if (sp < 0) {
            (true, s5, None)
        } else {
            let mnem = (&s5[0..sp] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let ops = (&s5[al_wrap((sp + 1))..s5.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let cm = bytes_find_byte(ops, 0, 44);
            if (al_truthy(&(xav_is_branch_mnem_p(mnem))) &&
                al_truthy(&(xav_all_hex_p(
                    if al_truthy(&(xav_str_starts_with_p(ops, "0x"))) {
                        (&ops[2..ops.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                    } else {
                        ops
                    }
                )))) {
                let btgt = xav_parse_hex(ops);
                if ((!btgt.is_none()) && a2i.contains_key(btgt)) {
                    (true, concat(mnem, " TGT#", a2i.get(btgt).to_string()), None)
                } else {
                    (None, s5, concat("branch/call target address ", ops, " does not land on an instruction boundary"))
                }
            } else if (((mnem == "shl") || (mnem == "shr") || (mnem == "sar") || (mnem == "ror")) &&
                al_truthy(&(xav_str_ends_with_p(ops, ",1")))) {
                (true, concat(mnem, " ", (&ops[0..al_wrap((ops.len() - 2))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), ",0x1"), None)
            } else if ((mnem == "mov") && (cm > 0)) {
                let lhs = (&ops[0..cm] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let rhs = (&ops[al_wrap((cm + 1))..ops.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                if (al_truthy(&(xav_str_starts_with_p(rhs, "0x"))) && (rhs.len() <= 10)) {
                    (true, concat("mov ", xav_reg32_to_64(lhs), ",", rhs), None)
                } else {
                    (true, s5, None)
                }
            } else if ((mnem == "test") && (cm > 0)) {
                let lhs = (&ops[0..cm] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let rhs = (&ops[al_wrap((cm + 1))..ops.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                if al_truthy(&(xav_str_starts_with_p(rhs, "0x"))) {
                    let v = xav_parse_hex(rhs);
                    if ((!v.is_none()) && (v >= 0) && (v <= 127)) {
                        (true, concat("test ", xav_reg8_to_64(lhs), ",", rhs), None)
                    } else {
                        (true, s5, None)
                    }
                } else {
                    (true, s5, None)
                }
            } else {
                (true, s5, None)
            }
        }
    }
}

/// Pass 1: collect (addr . body) for non-NOP insns, build addr->next-real-idx map, reject "(bad)"!
pub fn xav_parse_objdump_p1(lines: XaiStrList, cur_idx: i64, base_addr: Val, a2i: XaiIntIntMap, acc: Vec<(i64, String)>) -> Val {
    if lines.is_none() {
        (true, reverse(acc), a2i, base_addr, None)
    } else {
        let ln = head(lines);
        let tab = bytes_find_byte(ln, 0, 9);
        if (tab < 0) {
            xav_parse_objdump_p1(tail(lines), cur_idx, base_addr, a2i, acc)
        } else {
            let pfx = xav_trim((&ln[0..tab] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let plen = pfx.len();
            if ((plen == 0) || (!(al_at(pfx, al_wrap((plen - 1))) == 58))) {
                xav_parse_objdump_p1(tail(lines), cur_idx, base_addr, a2i, acc)
            } else {
                let addr = xav_parse_hex((&pfx[0..al_wrap((plen - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                let body = xav_trim((&ln[al_wrap((tab + 1))..ln.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                if (addr.is_none() || (body.len() == 0)) {
                    xav_parse_objdump_p1(tail(lines), cur_idx, base_addr, a2i, acc)
                } else if al_truthy(&(xav_str_contains_p(body, "(bad)"))) {
                    (None, None, a2i, base_addr, concat("illegal/bad x86-64 encoding at ", pfx, " ", body))
                } else {
                    let base2 = (if base_addr.is_none() { addr } else { base_addr });
                    let a2i2 = map_put(a2i, addr, cur_idx);
                    let clean = xav_pre_clean_disasm(body);
                    if al_truthy(&(xav_is_nop_line_p(clean))) {
                        xav_parse_objdump_p1(tail(lines), cur_idx, base2, a2i2, acc)
                    } else {
                        xav_parse_objdump_p1(tail(lines), al_wrap((cur_idx + 1)), base2, a2i2, cons(cons(addr, body), acc))
                    }
                }
            }
        }
    }
}

/// Pass 2: normalize every instruction resolving exact branch & RIP target indices!
pub fn xav_parse_objdump_p2(raw_list: Vec<(i64, String)>, a2i: XaiIntIntMap, base_addr: Val, acc: XaiStrList) -> Val {
    if raw_list.is_none() {
        (true, reverse(acc), None)
    } else {
        let body = tail(head(raw_list));
        let (ok, norm, err) = xav_norm_disasm_insn(body, a2i, base_addr);
        if ok.is_none() {
            (None, None, err)
        } else {
            xav_parse_objdump_p2(tail(raw_list), a2i, base_addr, cons(norm, acc))
        }
    }
}

/// Parse objdump output into normalized instruction list with exact branch/RIP target verification!
/// Returns (values ok-p norm-insts err-msg)
pub fn xav_parse_objdump(lines: XaiStrList) -> Val {
    let (ok1, raw_list, a2i, base_addr, err1) = xav_parse_objdump_p1(lines, 0, None, HashMap::new(), None);
    if ok1.is_none() {
        (None, None, err1)
    } else {
        xav_parse_objdump_p2(raw_list, a2i, base_addr, None)
    }
}

/// Compare normalized direct-ELF64 and GNU-as disassembly streams 1-to-1 and report the first divergence.
pub fn xav_cmp_disasm_loop(xs: XaiStrList, ys: XaiStrList, idx: i64) -> Val {
    if (xs.is_none() && ys.is_none()) {
        (true, idx, None)
    } else if (xs.is_none() || ys.is_none()) {
        (None, idx, concat("instruction count mismatch at #", idx.to_string(), " (ELF=", (if xs.is_none() { "<EOF>" } else { head(xs) }), ", GAS=", (if ys.is_none() { "<EOF>" } else { head(ys) }), ")"))
    } else if (!(head(xs) == head(ys))) {
        (None, idx, concat("disassembly mismatch at #", idx.to_string(), ": ELF='", head(xs), "' vs GAS='", head(ys), "'"))
    } else {
        xav_cmp_disasm_loop(tail(xs), tail(ys), al_wrap((idx + 1)))
    }
}

/// Disassemble an ELF64 binary (handles sectionless Alien ELF64 via PT_LOAD[0] p_filesz!)
// !caps: (!fs-ro !exec)
pub fn xav_disasm_elf(objdump: String, elf_path: String) -> Val {
    xav_bind_ok(
        xav_fail3,
        (ok1(out1)(
            xav_run_cmd(vec![objdump, "-d", "-M", "intel", "--no-show-raw-insn", elf_path], "objdump ELF"),
            out1
        ))((pok1(ins1, err1))(xav_parse_objdump(xav_split_lines(out1)))),
        if (!ins1.is_none()) {
            (true, ins1, None)
        } else {
            {
                let raw = read_file(elf_path);
                let rlen = raw.len();
                if (rlen < 192) {
                    (None, None, "ELF binary smaller than 192 bytes")
                } else {
                    let entry = bytes_u64_at(raw, 24);
                    let code_off = (entry - 4194304);
                    let code_end = bytes_u64_at(raw, 96);
                    if ((code_off < 176) || (!((code_off & 31) == 0)) || (code_end < code_off) || (code_end > rlen)) {
                        (None, None, concat("invalid ELF entry/PT_LOAD[0] code-off=", code_off.to_string(), " filesz=", code_end.to_string()))
                    } else {
                        xav_bind_ok(
                            xav_fail3,
                            (ok2(out2)(
                                xav_run_cmd(
                                    vec![
                                        objdump,
                                        "-D",
                                        "-b",
                                        "binary",
                                        "-m",
                                        "i386:x86-64",
                                        "-M",
                                        "intel",
                                        "--no-show-raw-insn",
                                        concat("--start-address=", code_off.to_string()),
                                        concat("--stop-address=", code_end.to_string()),
                                        elf_path
                                    ],
                                    "objdump binary ELF"
                                ),
                                out2
                            ))(),
                            xav_parse_objdump(xav_split_lines(out2))
                        )
                    }
                }
            }
        }
    )
}

/// Full Part B encoder cross-checker
/// Returns (values ok-p summary-msg)
/// Fallback encoder gate returning (values ok msg skip-line) without stdout I/O so workers never interleave output.
// !caps: (!fs !exec)
pub fn xav_run_check_sizes_only_quiet(comp: String, td: String) -> Val {
    let p_all = xav_path_join(td, "enc_all114.ir");
    let skip_msg = "[SKIP] encoder ELF64-vs-objdump (and GAS) cross-check: objdump not found";
    write_file(p_all, xav_fmt_ir_loop(xav_build_enc_all114_ir(), None));
    let (ok_sz, out_sz) = xav_run_cmd(
    vec![comp, "--call", "xa-check-enc-sizes", "--aln-file-arg", p_all],
    "xa-check-enc-sizes"
);
    if ok_sz.is_none() {
        (None, out_sz, skip_msg)
    } else {
        let s_sz = xav_trim(out_sz);
        if (!(al_truthy(&(xav_str_contains_p(s_sz, "OK:"))))) {
            (None, concat("xa-check-enc-sizes did not report OK:<N>: ", s_sz), skip_msg)
        } else {
            (true, concat("sizes=", s_sz, " elf_vs_gas=SKIPPED(objdump not found)"), skip_msg)
        }
    }
}

/// Compare exact bytes at a fixed ELF offset without depending on a host disassembler.
// local
fn xav_enc_hex_at_p(raw: String, off: i64, hex: String, i: i64) -> bool {
    if (i == hex.len()) {
        true
    } else {
        {
            let want = al_wrap((al_wrap((xav_hex_val(al_at(hex, i)) << 4)) + xav_hex_val(al_at(hex, al_wrap((i + 1))))));
            if (al_at(raw, off) == want) {
                xav_enc_hex_at_p(raw, al_wrap((off + 1)), hex, al_wrap((i + 2)))
            } else {
                None
            }
        }
    }
}

/// Pin the compact encodings, including the rel8 cutoffs and the label that blocks TC-store reuse.
// local
// !caps: (!fs !exec)
fn xav_check_compact_encoding(comp: String, td: String) -> (bool, String) {
    let path = xav_path_join(td, "enc_compact.elf");
    let args = concat("(((0 \"_start\") (10 0 127) (10 0 128) (34 13 1) (163 0 0) (150 224 0) (0 42) (150 224 0) ", "(7 1) (49 127) (0 1) (5 \"e\" 2) (49 128) (0 2) (49 126) (7 2) ", "(0 3) (49 127) (5 \"ne\" 3) (21)) ((46 1)) 0)");
    let (ok, msg) = xav_run_cmd(
    vec![comp, "--call", "xa-emit-elf-packed", "--args", args, "--out-elf", path],
    "compact x86 encoder fixture"
);
    if ok.is_none() {
        (None, msg)
    } else {
        let raw = read_file(path);
        if ((raw.len() >= 754) &&
            (bytes_u64_at(raw, 24) == 4194496) &&
            (bytes_u64_at(raw, 96) == 754) &&
            al_truthy(&(xav_enc_hex_at_p(raw, 176, "00000000000000000000000000000000", 0))) &&
            al_truthy(&(xav_enc_hex_at_p(raw, 192, concat("4883f87f483d8000000049d1e531c0", "6548890425e0000000", "6548c70425e000000000000000eb7f"), 0))) &&
            al_truthy(&(xav_enc_hex_at_p(raw, 358, "0f8480000000", 0))) &&
            al_truthy(&(xav_enc_hex_at_p(raw, 618, "eb80", 0))) &&
            al_truthy(&(xav_enc_hex_at_p(raw, 747, "0f857bffffffc3", 0)))) {
            (true, "compact_bytes=OK")
        } else {
            (None, "compact x86 encoding fixture: text bytes or rel8 cutoffs differ")
        }
    }
}

/// Part B encoder cross-checker returning (values ok msg skip-line) for race-free worker execution.
// local
// !caps: (!fs !exec !try)
fn xav_run_check_enc_vs_gas_quiet(comp: String, td: String) -> Val {
    let objdump = xav_resolve_tool("objdump");
    let gas = xav_resolve_tool("as");
    if objdump.is_none() {
        xav_run_check_sizes_only_quiet(comp, td)
    } else {
        let ir114 = xav_build_enc_all114_ir();
        let ircode = xav_build_enc_code_ir();
        let p_all = xav_path_join(td, "enc_all114.ir");
        let p_code = xav_path_join(td, "enc_code.ir");
        let p_elf = xav_path_join(td, "enc_direct.elf");
        let p_gas = xav_path_join(td, "enc_gas.s");
        let p_obj = xav_path_join(td, "enc_gas.o");
        write_file(p_all, xav_fmt_ir_loop(ir114, None));
        write_file(p_code, xav_fmt_ir_loop(ircode, None));
        let (ok_sz, out_sz) = xav_run_cmd(
    vec![comp, "--call", "xa-check-enc-sizes", "--aln-file-arg", p_all],
    "xa-check-enc-sizes"
);
        if ok_sz.is_none() {
            (None, out_sz, None)
        } else {
            let s_sz = xav_trim(out_sz);
            if (!(al_truthy(&(xav_str_contains_p(s_sz, "OK:"))))) {
                (None, concat("xa-check-enc-sizes did not report OK:<N>: ", s_sz), None)
            } else {
                let (ok_elf, out_elf) = xav_run_cmd(
    vec![comp, "--call", "xa-assemble-raw-ir-elf", "--aln-file-arg", p_code, "--out-elf", p_elf],
    "xa-assemble-raw-ir-elf"
);
                if ok_elf.is_none() {
                    (None, out_elf, None)
                } else {
                    let (ok_de, elf_ins, err_de) = xav_disasm_elf(objdump, p_elf);
                    if ok_de.is_none() {
                        (None, err_de, None)
                    } else {
                        let n_elf = xav_list_len(elf_ins);
                        if (n_elf == 0) {
                            (None, "ELF disassembly produced 0 instructions", None)
                        } else if gas.is_none() {
                            (true, concat("sizes=", s_sz, " elf_insns=", n_elf.to_string(), " elf_vs_gas=SKIPPED(as not found)"), "[SKIP] encoder ELF64-vs-GAS cross-check: as not found")
                        } else {
                            let (ok_g, out_g) = xav_run_cmd(
    vec![comp, "--call", "xa-emit-raw-ir-gas-to", "--aln-file-arg", p_code, "--arg", p_gas],
    "xa-emit-raw-ir-gas-to"
);
                            if ok_g.is_none() {
                                (None, out_g, None)
                            } else {
                                let (ok_as, out_as) = xav_run_cmd(vec![gas, "--64", p_gas, "-o", p_obj], "gnu-as");
                                if ok_as.is_none() {
                                    (None, out_as, None)
                                } else {
                                    let (ok_dg, out_dg) = xav_run_cmd(vec![objdump, "-d", "-M", "intel", "--no-show-raw-insn", p_obj], "objdump GAS .o");
                                    if ok_dg.is_none() {
                                        (None, out_dg, None)
                                    } else {
                                        let (pok_g, gas_ins, err_g) = xav_parse_objdump(xav_split_lines(out_dg));
                                        if pok_g.is_none() {
                                            (None, err_g, None)
                                        } else {
                                            let (ok_cmp, cnt, cerr) = xav_cmp_disasm_loop(elf_ins, gas_ins, 0);
                                            if ok_cmp.is_none() {
                                                (None, cerr, None)
                                            } else {
                                                (true, concat("sizes=", s_sz, " elf_vs_gas=", cnt.to_string(), "/", cnt.to_string(), " exact_match=100%"), None)
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Pin every W13-D opcode against independently assembled bytes, including reversed F16C narrow ModRM operands.
// local
// !caps: (!fs !exec)
fn xav_check_fpx_encoding(comp: String, td: String) -> (bool, String) {
    let path = xav_path_join(td, "enc_fpx.elf");
    let args = concat("(((0 \"_start\") (215 15 8 12) (216 0 15 8) (217 15 8) (218 0 15) (219 8 0) (220 15 8) ", "(221 8 15 136) (222 12 0) (223 15 8 3) (224 0 8) (225 15 8) (226 15 0 0) ", "(110 15 8 12 0) (125 0 15 8 0) (21)) ((46 1)) 0)");
    let hex = concat("c442b9bdfcc4c201bdc066450ff5f866410f60c766440f68c066410f71e708", "450fc6c78866440f6be0450fc2f80366410fdfc0c4427913f8c4c3791dc700c442b9b8fcc4c201b8c0c3");
    let (ok, msg) = xav_run_cmd(
    vec![comp, "--call", "xa-emit-elf-packed", "--args", args, "--out-elf", path],
    "numeric SIMD x86 encoder fixture"
);
    if ok.is_none() {
        (None, msg)
    } else {
        let raw = read_file(path);
        if ((raw.len() >= 255) && al_truthy(&(xav_enc_hex_at_p(raw, 192, hex, 0)))) {
            (true, "fpx_bytes=OK")
        } else {
            (None, "numeric SIMD x86 fixture: text bytes differ")
        }
    }
}

/// Pin every 256-bit AVX/AVX2 integer/compare/movemask & VEX.128 vmovq opcode 249..260, 268..272 against exact VEX bytes.
// local
// !caps: (!fs !exec)
fn xav_check_avx2_int_encoding(comp: String, td: String) -> (bool, String) {
    let path = xav_path_join(td, "enc_avx2_int.elf");
    let args = concat("(((0 \"_start\") (249 15 8 12) (250 0 15 8) (251 8 15 0) (252 15 0 8) ", "(253 15 8 30) (254 0 15 32) (255 8 15 177) (256 15 8) ", "(257 15 8 7 1) (258 8 15 1) (259 15 8) (260 8 15) ", "(268 15 8 12) (269 0 15 8) (270 10 4 10 1) (271 13 10) (272 13 10) (21)) ((46 1)) 0)");
    let hex = concat("c4413dfbfcc4c105dbc0c46105f4c0c4417d6cf8c4c10573d01ec4c17d73f720", "c4417d70c7b1c4427d59f8c4633d38ff01c4437d39f801c441f96ef8c441f97ef8", "c4413d64fcc4c10566c0c4415dc2d201c4417c50eac4417d50eac3");
    let (ok, msg) = xav_run_cmd(
    vec![comp, "--call", "xa-emit-elf-packed", "--args", args, "--out-elf", path],
    "AVX2 integer x86 encoder fixture"
);
    if ok.is_none() {
        (None, msg)
    } else {
        let raw = read_file(path);
        if ((raw.len() >= 284) && al_truthy(&(xav_enc_hex_at_p(raw, 192, hex, 0)))) {
            (true, "avx2_int_bytes=OK")
        } else {
            (None, "AVX2 integer x86 fixture: text bytes differ")
        }
    }
}

/// Check exact bytes and code size before disassembly comparison, even on hosts without assembler tools.
// !caps: (!fs !exec !try)
pub fn xav_run_check_encoder_quiet(comp: String, td: String) -> Val {
    let (ok, msg) = xav_check_compact_encoding(comp, td);
    if ok.is_none() {
        (None, msg, None)
    } else {
        let (ok_f, fpx_msg) = xav_check_fpx_encoding(comp, td);
        if ok_f.is_none() {
            (None, fpx_msg, None)
        } else {
            let (ok_a, avx_msg) = xav_check_avx2_int_encoding(comp, td);
            if ok_a.is_none() {
                (None, avx_msg, None)
            } else {
                let (ok_g, gas_msg, skip_msg) = xav_run_check_enc_vs_gas_quiet(comp, td);
                if al_truthy(&(ok_g)) {
                    (true, concat(msg, " ", fpx_msg, " ", avx_msg, " ", gas_msg), skip_msg)
                } else {
                    (None, gas_msg, skip_msg)
                }
            }
        }
    }
}

/// Part B driver: verify opcode size predictions, direct ELF64 disassembly, and 1-to-1 ELF64 vs GNU-as parity.
// !caps: (!io !fs !exec !try)
pub fn xav_run_check_encoder(comp: String, td: String) -> Val {
    let (ok, msg, skip_msg) = xav_run_check_encoder_quiet(comp, td);
    if (!skip_msg.is_none()) {
        print(skip_msg);
    }
    (ok, msg)
}

/// Print a list of buffered diagnostic lines in canonical order.
// !caps: !io
pub fn xav_print_lines(lines: XaiStrList) -> Val {
    if lines.is_none() {
        None
    } else {
        print(head(lines));
        xav_print_lines(tail(lines))
    }
}

/// Write the N-22 AIR multi-value `(return-val (values ...))` regression source file into `td` and return its path.
// !caps: !fs
pub fn xav_write_n22_reg(td: String) -> String {
    let lp = concat(td, "/reg_n22.aln");
    let _w = write_file(
        lp,
        concat("(def throw2 () (return-val (values 10 20)))\n", "(def throw3 () (return-val (values 10 20 30)))\n", "(def throw8 () (return-val (values 1 2 3 4 5 6 7 8)))\n", "(def throw-loop ((i i64) (n i64))\n", "  (if (>= i n)\n", "    (return-val (values i (+ i 1) (+ i 2)))\n", "    (if (= i 3)\n", "      (return-val (values 100 200))\n", "      (throw-loop (+ i 1) n))))\n", "(def throw-arena ((x i64))\n", "  (with-arena\n", "    (let ((xs (list x (+ x 1))))\n", "      (return-val (values (car xs) (car (cdr xs)))))))\n", "(def main ()\n", "  (list\n", "    (mv-let (a b) (catch-return (throw2)) (list a b))\n", "    (mv-let (a b c) (catch-return (throw3)) (list a b c))\n", "    (mv-let (a b c d e f g h) (catch-return (throw8)) (list a b c d e f g h))\n", "    (mv-let (a b) (catch-return (throw-loop 0 5)) (list a b))\n", "    (mv-let (a b c) (catch-return (throw-loop 4 6)) (list a b c))\n", "    (mv-let (a b) (catch-return (throw-arena 41)) (list a b))))\n")
    );
    lp
}

/// Write the Opus-3 R3 AIR MIR false-positive regression source into `td` and return its path: two case jump tables in
/// one loop whose edge-copy trampolines see different register state (one table also has an `xjtd_` default and the
/// outer join has no direct arm), and fixnum lengths scaled by non-multiple-of-8 immediates live across allocations.
/// Each was reported as an R1 violation before per-table .data jump-table targets, referenced-only `xjta_b_` aliases,
/// and immediate-multiplier imul kinds.
// !caps: !fs
pub fn xav_write_r3_reg(td: String) -> String {
    let lp = concat(td, "/reg_r3.aln");
    let _w = write_file(
        lp,
        concat("(def lp0 (i acc a b)\n", "  (if (<= i 0) acc\n", "    (lp0 (- i 1) (case acc ((2 7) i) (1 (len (list 0 (case b (2 b) (10 a) (5 a) (11 b) (8 a) (6 a) (else b)))))\n", "                   (10 i) (else 0)) a b)))\n", "(def g (y) (cons y y))\n", "(def scaled (x y) (let ((n (* (len x) 3))) (list n (g y))))\n", "(def scaled-neg (x y) (let ((n (* (len x) -7))) (vec n (g y) (g n))))\n", "(def main () (list (lp0 5 1 2 3) (lp0 7 1 6 8) (scaled \"abc\" 2) (scaled-neg (list 1 2) 3)))\n")
    );
    lp
}

/// Write the tail-call regression source into `td` and return its path: adjacent mutually recursive typed functions,
/// an AIR tail call that the x64 backend folds into a conditional tail jcc to another function's entry, MV values
/// returned through rt_b_funcall inside with-arena (re-tagged only by the gs:[224]/gs:[216] cmovle clamp), and a
/// first-class `xa-try` builtin closure reference (`h.clo.new (sym xa-try)`).
// !caps: !fs
pub fn xav_write_tailfall_reg(td: String) -> String {
    let lp = concat(td, "/reg_tailfall.aln");
    let _w = write_file(
        lp,
        concat("(def tf-even ((n i64)) -> i64 (if (fx= n 0) 1 (tf-odd (fx- n 1))))\n", "(def tf-odd ((n i64)) -> i64 (if (fx= n 0) 0 (tf-even (fx- n 1))))\n", "(def tf-ping ((n i64)) -> i64 (if (= n 0) 0 (tf-pong (- n 1))))\n", "(def tf-pong ((n i64)) -> i64 (tf-ping n))\n", "(def tf-arena (x) (with-arena (funcall (lambda (y) (values (list y) (list y y))) x)))\n", "(def tf-try-clo () (!try !dyn) (let ((f xa-try)) (funcall f (lambda () 42))))\n", "(def main () (!try !dyn) (list (tf-even 10) (tf-odd 7) (tf-ping 5) (mv-let (a b) (tf-arena 3) (list a b)) (tf-try-clo)))\n")
    );
    lp
}

