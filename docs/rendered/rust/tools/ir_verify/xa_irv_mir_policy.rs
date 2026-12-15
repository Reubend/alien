// [Alien pure view (rust) | 140 fns, 0 structs | 0 effectful]
// Alien `int` is an exact integer; this Rust view spells it i128 (AlienInt): int arithmetic is checked and
// panics past the i128 range, and an integer literal outside it is a compile error.
pub type AlienInt = i128;
pub fn al_int_add(a: impl Into<AlienInt>, b: impl Into<AlienInt>) -> AlienInt {
    a.into().checked_add(b.into()).expect("Alien int overflow: exceeds the Rust view's i128 range")
}
pub fn al_int_sub(a: impl Into<AlienInt>, b: impl Into<AlienInt>) -> AlienInt {
    a.into().checked_sub(b.into()).expect("Alien int overflow: exceeds the Rust view's i128 range")
}
pub fn al_int_mul(a: impl Into<AlienInt>, b: impl Into<AlienInt>) -> AlienInt {
    a.into().checked_mul(b.into()).expect("Alien int overflow: exceeds the Rust view's i128 range")
}
// Alien `num` is any number: an exact integer or an f64; mixing the two in arithmetic or a comparison panics,
// as Alien raises a type error.
#[derive(Debug, Clone, Copy, PartialEq)]
pub enum AlienNum {
    Int(AlienInt),
    F64(f64),
}
impl From<i32> for AlienNum {
    fn from(x: i32) -> Self {
        AlienNum::Int(x as AlienInt)
    }
}
impl From<i64> for AlienNum {
    fn from(x: i64) -> Self {
        AlienNum::Int(x as AlienInt)
    }
}
impl From<i128> for AlienNum {
    fn from(x: i128) -> Self {
        AlienNum::Int(x)
    }
}
impl From<f64> for AlienNum {
    fn from(x: f64) -> Self {
        AlienNum::F64(x)
    }
}
impl PartialOrd for AlienNum {
    fn partial_cmp(&self, o: &Self) -> Option<std::cmp::Ordering> {
        match (self, o) {
            (AlienNum::Int(a), AlienNum::Int(b)) => a.partial_cmp(b),
            (AlienNum::F64(a), AlienNum::F64(b)) => a.partial_cmp(b),
            _ => panic!("Alien num comparison: cannot mix int and f64"),
        }
    }
}
impl std::fmt::Display for AlienNum {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        match self {
            AlienNum::Int(v) => write!(f, "{}", v),
            AlienNum::F64(v) => write!(f, "{:?}", v),
        }
    }
}
pub fn al_num_from<T: Into<AlienNum>>(x: T) -> AlienNum {
    x.into()
}
pub fn al_num_arith(a: AlienNum, b: AlienNum, op: char) -> AlienNum {
    match (a, b) {
        (AlienNum::Int(x), AlienNum::Int(y)) => AlienNum::Int(match op { '+' => al_int_add(x, y), '-' => al_int_sub(x, y), _ => al_int_mul(x, y) }),
        (AlienNum::F64(x), AlienNum::F64(y)) => AlienNum::F64(match op { '+' => x + y, '-' => x - y, _ => x * y }),
        _ => panic!("Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)"),
    }
}
pub fn al_num_add(a: impl Into<AlienNum>, b: impl Into<AlienNum>) -> AlienNum {
    al_num_arith(a.into(), b.into(), '+')
}
impl std::ops::Add for AlienNum {
    type Output = AlienNum;
    fn add(self, o: AlienNum) -> AlienNum {
        al_num_arith(self, o, '+')
    }
}
pub fn al_num_sub(a: impl Into<AlienNum>, b: impl Into<AlienNum>) -> AlienNum {
    al_num_arith(a.into(), b.into(), '-')
}
impl std::ops::Sub for AlienNum {
    type Output = AlienNum;
    fn sub(self, o: AlienNum) -> AlienNum {
        al_num_arith(self, o, '-')
    }
}
pub fn al_num_mul(a: impl Into<AlienNum>, b: impl Into<AlienNum>) -> AlienNum {
    al_num_arith(a.into(), b.into(), '*')
}
impl std::ops::Mul for AlienNum {
    type Output = AlienNum;
    fn mul(self, o: AlienNum) -> AlienNum {
        al_num_arith(self, o, '*')
    }
}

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

/// Return true when `rt-tbls` carries the 7th-element `--strict-unpriv` policy flag (slot 5 is Wave-10 `mir-nhr`).
pub fn xav_rt_strict_unpriv_p(rt_tbls: Val) -> bool {
    (!((xav_rt_tbl(rt_tbls, 6, None)).is_none()))
}

/// Construct `rt-tbls` with optional Tier B `--strict-unpriv` capability-free policy enabled (slot 5 = placeholder mir-nhr).
pub fn xav_make_rt_tables_opts(strict_unpriv: bool) -> Vec<Val> {
    append(xav_make_rt_tables(), vec![HashMap::new(), strict_unpriv])
}

/// Construct `rt-tbls` for linked-image `--image` mode (slot 7 = t allows byte-grounded FMA/F16C MIR ops 215/216/225/226).
pub fn xav_make_rt_tables_image() -> Vec<Val> {
    append(xav_make_rt_tables(), vec![HashMap::new(), None, true])
}

/// Return true when `rt-tbls` carries the linked-image byte-grounded CPU feature evidence flag (slot 7 strictly `t`).
pub fn xav_rt_image_fpx_p(rt_tbls: Val) -> bool {
    al_eq(xav_rt_tbl(rt_tbls, 7, None), true)
}

/// Return true when `rt-tbls` carries the `--allow-priv-isa` marker symbol for narrow Typed Alien-S `l.isa` MIR ops.
pub fn xav_rt_allow_priv_isa_p(rt_tbls: Val) -> bool {
    if pairp(rt_tbls) {
        xav_list_fold(
            (|acc: bool, x| -> bool {
                (if al_truthy(&(acc)) { acc } else { al_eq(x, sym("allow-priv-isa")) })
            }),
            None,
            rt_tbls
        )
    } else {
        None
    }
}

/// Return `rt-tbls` marked to permit the narrow Typed Alien-S `l.isa` MIR matrix under `--strict-unpriv`.
pub fn xav_rt_with_allow_priv_isa(rt_tbls: Vec<Val>) -> Vec<Val> {
    append(rt_tbls, vec![sym("allow-priv-isa")])
}

/// Build the `xjtbl_* -> exact .data slot span` map from a function's 6th-element jump-table slot manifests.
pub fn xav_amir_build_jspan_map(jtbls: Val, acc: XaiStrIntMap) -> XaiStrIntMap {
    if (!pairp(jtbls)) {
        acc
    } else {
        let jt = head(jtbls);
        if (pairp(jt) && stringp(head(jt))) {
            xav_amir_build_jspan_map(tail(jtbls), map_put(acc, head(jt), xav_list_len(tail(jt))))
        } else {
            xav_amir_build_jspan_map(tail(jtbls), acc)
        }
    }
}

/// Delete a single register `r`'s exclusive unsigned upper bound from `(ubnds, um)` in O(1).
pub fn xav_ubnd_del_reg(ubnds: XaiIntIntMap, um: i64, r: i64) -> (XaiIntIntMap, i64) {
    let bit = xav_bitm(r);
    if ((um & bit) == 0) {
        (ubnds, um)
    } else {
        (map_del(ubnds, r), (um & (bit ^ 65535)))
    }
}

/// Delete every register whose bit is set in `kill` from `ubnds`, stopping as soon as `kill` reaches zero.
// local
fn xav_ubnd_del_kill_loop(ubnds: XaiIntIntMap, kill: i64, r: i64) -> XaiIntIntMap {
    if (kill == 0) {
        ubnds
    } else if ((kill & 1) == 0) {
        xav_ubnd_del_kill_loop(ubnds, (kill >> 1), al_wrap((r + 1)))
    } else {
        xav_ubnd_del_kill_loop(map_del(ubnds, r), (kill >> 1), al_wrap((r + 1)))
    }
}

/// Clear all unsigned upper bounds in bitmask `mask` from `(ubnds, um)`, skipping in O(1) when disjoint.
pub fn xav_ubnd_del_mask(ubnds: XaiIntIntMap, um: i64, mask: i64) -> (XaiIntIntMap, i64) {
    let kill = (um & mask);
    if (kill == 0) {
        (ubnds, um)
    } else {
        (xav_ubnd_del_kill_loop(ubnds, kill, 0), (um & (kill ^ 65535)))
    }
}

/// Tighten GPR `r`'s exclusive unsigned upper bound (`0 <= unsigned(r) < u`, `u > 0`) to `min(old, u)`.
pub fn xav_ubnd_tighten(ubnds: XaiIntIntMap, um: i64, r: i64, u: i64) -> (XaiIntIntMap, i64) {
    if ((r < 0) || (r >= 16) || (u <= 0)) {
        (ubnds, um)
    } else {
        let bit = xav_bitm(r);
        if (!((um & bit) == 0)) {
            let old = ubnds.get(r);
            if (u < old) {
                (map_put(ubnds, r, u), um)
            } else {
                (ubnds, um)
            }
        } else {
            (map_put(ubnds, r, u), (um | bit))
        }
    }
}

/// Compare active unsigned upper bounds for bitmask `m` across two maps without generic HAMT NaN scans.
// local
fn xav_ubnd_eq_loop(u1: XaiIntIntMap, u2: XaiIntIntMap, m: i64, r: i64) -> bool {
    if (m == 0) {
        true
    } else if ((m & 1) == 0) {
        xav_ubnd_eq_loop(u1, u2, (m >> 1), al_wrap((r + 1)))
    } else if (u1.get(r) == u2.get(r)) {
        xav_ubnd_eq_loop(u1, u2, (m >> 1), al_wrap((r + 1)))
    } else {
        None
    }
}

/// Fast pointer- and bitmask-first equality for separate `(ubnds, um)` pairs.
pub fn xav_ubnd_eq_p(u1: XaiIntIntMap, m1: i64, u2: XaiIntIntMap, m2: i64) -> bool {
    if (!(m1 == m2)) {
        None
    } else if ((m1 == 0) || al_eq(u1, u2)) {
        true
    } else {
        xav_ubnd_eq_loop(u1, u2, m1, 0)
    }
}

/// Update common keys in `acc` (started from `u1` with dropped keys removed) to `max(u1[r], u2[r])`.
// local
fn xav_ubnd_merge_common(acc: XaiIntIntMap, u2: XaiIntIntMap, common: i64, r: i64) -> XaiIntIntMap {
    if (common == 0) {
        acc
    } else if ((common & 1) == 0) {
        xav_ubnd_merge_common(acc, u2, (common >> 1), al_wrap((r + 1)))
    } else {
        let va = acc.get(r);
        let vb = u2.get(r);
        xav_ubnd_merge_common((if (vb > va) { map_put(acc, r, vb) } else { acc }), u2, (common >> 1), al_wrap((r + 1)))
    }
}

/// Merge two `(ubnds, um)` pairs at a CFG join (`max` on common registers, drop others), keeping `u1` eq when unchanged.
pub fn xav_ubnd_merge(u1: XaiIntIntMap, m1: i64, u2: XaiIntIntMap, m2: i64) -> (XaiIntIntMap, i64) {
    if ((m1 == m2) && al_eq(u1, u2)) {
        (u1, m1)
    } else {
        let common = (m1 & m2);
        if (common == 0) {
            ((if (m1 == 0) { u1 } else { (if (m2 == 0) { u2 } else { HashMap::new() }) }), 0)
        } else {
            let drop = (m1 & (common ^ 65535));
            let u1d = (if (drop == 0) { u1 } else { xav_ubnd_del_kill_loop(u1, drop, 0) });
            (xav_ubnd_merge_common(u1d, u2, common, 0), common)
        }
    }
}

/// Compute `1 << sh` for `sh` in `1..31` (logical right shift upper-bound width for `shr-ri`).
// local
fn xav_ubnd_pow2(sh: i64) -> i64 {
    al_wrap((1 << (sh & 63)))
}

/// Advance per-GPR exclusive unsigned upper bounds `(ubnds, um)` across one MIR instruction.
/// Opcodes verified against `src/xa_ir_asm.aln`: 1=mov-rr, 4=mov-ri, 10=cmp-ri, 13=test-ri (flag-only),
/// 24=sub-rr, 27=xor-rr, 31=and-ri, 35=shr-ri (logical), 36=sar-ri (signed, clears), 141=movzx-rb,
/// 163=xor-rr32. All other GPR writes clear via fail-closed `xav-gpr-write-superset`.
pub fn xav_ubnd_step_inst(ins: Vec<Val>, ubnds: XaiIntIntMap, um: i64) -> (XaiIntIntMap, i64) {
    let op = head(ins);
    match op {
        0 | 5 | 6 | 7 | 8 | 10 | 13 | 21 | 22 | 28 | 263 | 60 => {
            (ubnds, um)
        }
        4 => {
            let d = xav_i1(ins);
            let imm = xav_i2(ins);
            if (al_truthy(&(fixnump(imm))) && (imm >= 0) && (imm <= 2147483646)) {
                (map_put(ubnds, d, al_wrap((imm + 1))), (um | xav_bitm(d)))
            } else {
                xav_ubnd_del_reg(ubnds, um, d)
            }
        }
        24 | 27 | 163 => {
            let d = xav_i1(ins);
            if (d == xav_i2(ins)) {
                (map_put(ubnds, d, 1), (um | xav_bitm(d)))
            } else {
                xav_ubnd_del_reg(ubnds, um, d)
            }
        }
        1 => {
            let d = xav_i1(ins);
            let s = xav_i2(ins);
            if (!((um & xav_bitm(s)) == 0)) {
                (map_put(ubnds, d, ubnds.get(s)), (um | xav_bitm(d)))
            } else {
                xav_ubnd_del_reg(ubnds, um, d)
            }
        }
        31 => {
            let d = xav_i1(ins);
            let m = xav_i2(ins);
            if (al_truthy(&(fixnump(m))) && (m >= 0) && (m <= 2147483646)) {
                (map_put(ubnds, d, al_wrap((m + 1))), (um | xav_bitm(d)))
            } else {
                xav_ubnd_del_reg(ubnds, um, d)
            }
        }
        35 => {
            let d = xav_i1(ins);
            let imm = xav_i2(ins);
            let k = (if al_truthy(&(fixnump(imm))) { (imm & 63) } else { 0 });
            if ((k >= 33) && (k <= 63)) {
                (map_put(ubnds, d, xav_ubnd_pow2(al_wrap((64 - k)))), (um | xav_bitm(d)))
            } else {
                xav_ubnd_del_reg(ubnds, um, d)
            }
        }
        140 => {
            let d = xav_i2(ins);
            if ((!((um & xav_bitm(d)) == 0)) && (ubnds.get(d) <= 1)) {
                (map_put(ubnds, d, 2), (um | xav_bitm(d)))
            } else {
                xav_ubnd_del_reg(ubnds, um, d)
            }
        }
        141 => {
            let d = xav_i1(ins);
            (map_put(ubnds, d, 256), (um | xav_bitm(d)))
        }
        9 | 59 | 53 => {
            xav_ubnd_del_mask(ubnds, um, 4039)
        }
        _ => {
            if (um == 0) {
                (ubnds, 0)
            } else {
                xav_ubnd_del_mask(ubnds, um, xav_gpr_write_superset(ins))
            }
        }
    }
}

/// Register equal to `r` at the bound's compare through a same-block copy (`s` the block start): scanning back from
/// `i`, the nearest `mov x, r` or `mov r, x` when neither register is written between it and the compare (`wm`, the
/// registers written so far), else -1. The x86-64 peephole forwards a scrutinee spill into a `mov rax, r11` and then
/// reads the compare from r11 while the jump-table load still indexes with rax.
// local
fn xav_ubnd_copy_partner(imap: XaiInstVec, s: i64, i: i64, r: i64, wm: i64) -> i64 {
    if (i < s) {
        -1
    } else {
        let ins = al_at(imap, i);
        let w = xav_gpr_write_superset(ins);
        let d = xav_i1(ins);
        let src = xav_i2(ins);
        if ((head(ins) == 1) &&
            al_truthy(&(fixnump(d))) &&
            al_truthy(&(fixnump(src))) &&
            (!(d == src)) &&
            ((d == r) || (src == r))) {
            let x = (if (d == r) { src } else { d });
            if ((wm & (xav_bitm(r) | xav_bitm(x))) == 0) {
                x
            } else {
                -1
            }
        } else if (!((w & xav_bitm(r)) == 0)) {
            -1
        } else {
            xav_ubnd_copy_partner(imap, s, al_wrap((i - 1)), r, (wm | w))
        }
    }
}

/// Detect an adjacent `cmp-ri r, K` (`op 10`, `0 <= K < 2^31`) immediately followed by an unsigned conditional
/// jump (`op 5|6`, cc in ae/a/b/be/e) ending block `[s, e)` with distinct taken and fallthrough blocks.
/// Returns `(values target-blk reg exclusive-ubnd partner)`, the same bound also holding for `partner` (a copy of `reg`
/// at the compare, xav-ubnd-copy-partner; -1 when none), or `(values -1 -1 0 -1)` when no unsigned bound is proved.
pub fn xav_ubnd_branch_edge(imap: XaiInstVec, s: i64, e: i64, l2b: XaiStrIntMap, fall_blk: i64) -> Val {
    let (tb, r, k) = xav_ubnd_branch_edge0(imap, s, e, l2b, fall_blk);
    (tb, r, k, (if (tb < 0) { -1 } else { xav_ubnd_copy_partner(imap, s, al_wrap((e - 3)), r, 0) }))
}

/// xav-ubnd-branch-edge without the copy partner: `(values target-blk reg exclusive-ubnd)` or `(values -1 -1 0)`.
// local
fn xav_ubnd_branch_edge0(imap: XaiInstVec, s: i64, e: i64, l2b: XaiStrIntMap, fall_blk: i64) -> Val {
    let i0 = al_wrap((e - 1));
    if (i0 < al_wrap((s + 1))) {
        (-1, -1, 0)
    } else {
        let ins0 = al_at(imap, i0);
        let ins1 = al_at(imap, al_wrap((i0 - 1)));
        let op0 = head(ins0);
        let op1 = head(ins1);
        if (!((op1 == 10) &&
            ((op0 == 5) || (op0 == 6)) &&
            al_truthy(&(fixnump(xav_i1(ins1)))) &&
            (xav_i1(ins1) >= 0) &&
            (xav_i1(ins1) < 16) &&
            al_truthy(&(fixnump(xav_i2(ins1)))) &&
            (xav_i2(ins1) >= 0) &&
            (xav_i2(ins1) <= 2147483646))) {
            (-1, -1, 0)
        } else {
            let r = xav_i1(ins1);
            let k = xav_i2(ins1);
            let cc = xav_i1(ins0);
            let tk = xav_lbl_key(xav_i2(ins0));
            let tblk = (if l2b.contains_key(tk) { l2b.get(tk) } else { -1 });
            if ((tblk < 0) || (tblk == fall_blk)) {
                (-1, -1, 0)
            } else if ((cc == "ae") && (k >= 1)) {
                (fall_blk, r, k)
            } else if (cc == "a") {
                (fall_blk, r, al_wrap((k + 1)))
            } else if ((cc == "b") && (k >= 1)) {
                (tblk, r, k)
            } else if (cc == "be") {
                (tblk, r, al_wrap((k + 1)))
            } else if (cc == "e") {
                (tblk, r, al_wrap((k + 1)))
            } else if (cc == "ne") {
                (fall_blk, r, al_wrap((k + 1)))
            } else {
                (-1, -1, 0)
            }
        }
    }
}

/// Apply an unsigned upper-bound refinement `(r < u)` to outgoing edges targeting `tgt-blk`.
pub fn xav_ubnd_mark_edges(edges: XaiEdgeList, tgt_blk: i64, r: i64, u: i64, acc: XaiEdgeList) -> XaiEdgeList {
    if edges.is_none() {
        reverse(acc)
    } else {
        let ed = head(edges);
        let b = head(ed);
        let st = tail(ed);
        if (b == tgt_blk) {
            let (nub, num) = xav_ubnd_tighten(al_at(st, 11), al_at(st, 12), r, u);
            xav_ubnd_mark_edges(tail(edges), tgt_blk, r, u, cons(
                cons(
                    b,
                    xav_amir_st_cfi_of(xav_amir_mk_st(
                        al_at(st, 0),
                        al_at(st, 1),
                        al_at(st, 2),
                        al_at(st, 3),
                        al_at(st, 4),
                        al_at(st, 5),
                        al_at(st, 6),
                        al_at(st, 7),
                        al_at(st, 8),
                        al_at(st, 9),
                        al_at(st, 10),
                        nub,
                        num,
                        al_at(st, 13)
                    ), st)
                ),
                acc
            ))
        } else {
            xav_ubnd_mark_edges(tail(edges), tgt_blk, r, u, cons(ed, acc))
        }
    }
}

/// Locate the index of the `(44 dst base idx)` table-load instruction for a jump-table block ending at `e - 1`,
/// returning `(values load-idx tlbl)` or `(values -1 nil)`.
pub fn xav_amir_jtbl_load_site(imap: XaiInstVec, s: i64, cur: i64, dst_reg: i64, rem: i64) -> Val {
    if ((cur < s) || (rem < 0)) {
        (-1, None)
    } else {
        let ins = al_at(imap, cur);
        let op = head(ins);
        if ((op == 44) && (xav_i1(ins) == dst_reg)) {
            if ((cur > s) && (xav_list_len(ins) == 4)) {
                let i2 = al_at(imap, al_wrap((cur - 1)));
                if ((head(i2) == 15) &&
                    (xav_i1(i2) == xav_i2(ins)) &&
                    stringp(xav_i2(i2)) &&
                    al_truthy(&(xav_amir_user_ns_p(xav_i2(i2), "xjtbl_")))) {
                    (cur, xav_i2(i2))
                } else {
                    (-1, None)
                }
            } else {
                (-1, None)
            }
        } else if ((op == 9) ||
            (op == 59) ||
            (op == 53) ||
            (op == 54) ||
            (op == 55) ||
            (op == 243) ||
            (op == 244)) {
            (-1, None)
        } else if (!((xav_gpr_write_superset(ins) & xav_bitm(dst_reg)) == 0)) {
            (-1, None)
        } else {
            xav_amir_jtbl_load_site(imap, s, al_wrap((cur - 1)), dst_reg, al_wrap((rem - 1)))
        }
    }
}

/// Verify pre-step at a jump-table `(44 dst base idx)` load that `0 <= unsigned(idx) < span` holds in `st`.
pub fn xav_amir_jtbl_bounds_err(ins: Vec<Val>, st: XaiAmirSt, tlbl: String, span: i64, fn_name: String, idx: i64) -> String {
    let ireg = xav_i3(ins);
    let ubnds = al_at(st, 11);
    let um = al_at(st, 12);
    if (span <= 0) {
        concat(fn_name, "@", idx.to_string(), ": jump-table dispatch ", tlbl, " has non-positive span")
    } else if ((um & xav_bitm(ireg)) == 0) {
        concat(fn_name, "@", idx.to_string(), ": jump-table dispatch ", tlbl, " index ", xav_reg_name(ireg), " not proven in [0, ", span.to_string(), ")")
    } else if (ubnds.get(ireg) > span) {
        concat(fn_name, "@", idx.to_string(), ": jump-table dispatch ", tlbl, " index ", xav_reg_name(ireg), " bound ", ubnds.get(ireg).to_string(), " exceeds table span ", span.to_string())
    } else {
        ""
    }
}

/// Exact SysV GPR arity (`1..4`, or `-1` if non-user-callable) for public `rt_ext_bytes_*` builtins emitted by user MIR.
/// Excludes internal helpers (`rt_ext_bytes_resolve`, `rt_ext_bytes_prescan_no_host*`) and data labels.
// local
fn xav_amir_rt_arity_ext_bytes(nm: String) -> i64 {
    if (!((nm.len() >= 14) && al_truthy(&(string_eq_at(nm, 0, "rt_ext_bytes_"))))) {
        -1
    } else if ((nm == "rt_ext_bytes_p") || (nm == "rt_ext_bytes_from_str") || (nm == "rt_ext_bytes_len")) {
        1
    } else if ((nm == "rt_ext_bytes_u8_at") ||
        (nm == "rt_ext_bytes_u16_at") ||
        (nm == "rt_ext_bytes_u32_at") ||
        (nm == "rt_ext_bytes_i64_at") ||
        (nm == "rt_ext_bytes_u64_at") ||
        (nm == "rt_ext_bytes_eq")) {
        2
    } else if ((nm == "rt_ext_bytes_slice") ||
        (nm == "rt_ext_bytes_to_str") ||
        (nm == "rt_ext_bytes_eq_str_at")) {
        3
    } else if ((nm == "rt_ext_bytes_crc32c") ||
        (nm == "rt_ext_bytes_cmp_str_range") ||
        (nm == "rt_ext_bytes_f32_dot_at") ||
        (nm == "rt_ext_bytes_f32_l2_at") ||
        (nm == "rt_ext_bytes_f32_dot_at_u") ||
        (nm == "rt_ext_bytes_f32_l2_at_u")) {
        4
    } else {
        -1
    }
}

/// Exact SysV GPR arity (`1..6`, or `-1` if non-user-callable) for public `rt_mut_bytes_*` builtins emitted by user MIR.
/// Excludes internal helpers (`rt_mut_bytes_resolve`, `rt_mut_bytes_src_resolve`, `rt_mut_bytes_vp8_fancy_strip`,
/// `rt_mut_bytes_color_strip420`, `rt_mut_bytes_wrap`) and data labels (`rt_mut_bytes_gen`).
// local
fn xav_amir_rt_arity_mut_bytes(nm: String) -> i64 {
    if (!((nm.len() >= 14) && al_truthy(&(string_eq_at(nm, 0, "rt_mut_bytes_"))))) {
        -1
    } else if ((nm == "rt_mut_bytes_p") || (nm == "rt_mut_bytes_len")) {
        1
    } else if ((nm == "rt_mut_bytes_u8_at") ||
        (nm == "rt_mut_bytes_u16_at") ||
        (nm == "rt_mut_bytes_u32_at") ||
        (nm == "rt_mut_bytes_i64_at")) {
        2
    } else if ((nm == "rt_mut_bytes_set_u8") ||
        (nm == "rt_mut_bytes_set_u16") ||
        (nm == "rt_mut_bytes_set_u32") ||
        (nm == "rt_mut_bytes_set_i64")) {
        3
    } else if (nm == "rt_mut_bytes_fill") {
        4
    } else if (nm == "rt_mut_bytes_copy_from") {
        5
    } else if ((nm == "rt_mut_bytes_swizzle4") ||
        (nm == "rt_mut_bytes_color_conv") ||
        (nm == "rt_mut_bytes_png_unfilter") ||
        (nm == "rt_mut_bytes_yuv420_to_rgba")) {
        6
    } else {
        -1
    }
}

/// Non-prefix runtime lowering/ABI helpers explicitly emitted by AIR/x86-64 lowering for unprivileged user MIR.
/// Dispatches on byte 3 after confirming the "rt_" prefix for O(1) lookup with zero list allocation. Excludes the
/// raw-pointer runtime-internal helpers (rt_call_clo_vec, rt_big_cmp_abs, rt_cstr_to_num, rt_crc32c_hw, rt_el_core,
/// rt_ryu_ent_mv, rt_sha256_blocks_shani, rt_sha1_blocks_shani, rt_vref_f64s, rt_vref_i64s) and rt_error, which user MIR never calls.
// local
fn xav_amir_rt_core_allow_p(lbl: String) -> bool {
    if (lbl.len() < 6) {
        None
    } else {
        match al_at(lbl, 3) {
            97 => {
                (
                    (lbl == "rt_alloc") ||
                    (
                        (lbl == "rt_alloc_slow") ||
                        (
                            (lbl == "rt_alloc_clo") ||
                            (
                                (lbl == "rt_arena_enter") ||
                                (
                                    (lbl == "rt_arena_exit") ||
                                    (
                                        (lbl == "rt_arena_exit_mv") ||
                                        (
                                            (lbl == "rt_arena_unwind_to") ||
                                            ((lbl == "rt_arena_unwind_to_depth") || ((lbl == "rt_add2") || (lbl == "rt_add2_fold")))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            }
            98 => {
                (lbl == "rt_bad_ret")
            }
            99 => {
                ((lbl == "rt_call_clo") || ((lbl == "rt_cmp") || (lbl == "rt_cmp_i")))
            }
            100 => {
                ((lbl == "rt_div_zero") || (lbl == "rt_div2"))
            }
            101 => {
                ((lbl == "rt_equal_bool") || (xav_amir_rt_arity_ext_bytes(lbl) >= 0))
            }
            102 => {
                (
                    (lbl == "rt_fx_ovf") ||
                    (
                        (lbl == "rt_f64_both") ||
                        (
                            (lbl == "rt_f64_box") ||
                            (
                                (lbl == "rt_f64_box_slow") ||
                                (
                                    (lbl == "rt_f64_to_str_raw") ||
                                    (
                                        (lbl == "rt_f64_unbox") ||
                                        (
                                            (lbl == "rt_f64_from_i64_u") ||
                                            (
                                                (lbl == "rt_fma_soft_f64") ||
                                                (
                                                    (lbl == "rt_fma_soft_f32") ||
                                                    (
                                                        (lbl == "rt_fmsub_soft_f64") ||
                                                        (
                                                            (lbl == "rt_fmsub_soft_f32") ||
                                                            (
                                                                (lbl == "rt_fma_soft_v2f64") ||
                                                                (
                                                                    (lbl == "rt_fma_soft_v4f32") ||
                                                                    (
                                                                        (lbl == "rt_f16_to_f32") ||
                                                                        ((lbl == "rt_f32_to_f16") || ((lbl == "rt_f16_widen_v") || (lbl == "rt_f16_narrow_v")))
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
            103 => {
                (lbl == "rt_gc_oom")
            }
            105 => {
                (lbl == "rt_i64_to_val")
            }
            109 => {
                (
                    (lbl == "rt_mul2") ||
                    (
                        (lbl == "rt_mul2_fold") ||
                        (
                            (lbl == "rt_mod2") ||
                            ((lbl == "rt_map_get_str_range") || (xav_amir_rt_arity_mut_bytes(lbl) >= 0))
                        )
                    )
                )
            }
            110 => {
                (lbl == "rt_neg")
            }
            114 => {
                (lbl == "rt_rem_slot")
            }
            115 => {
                (
                    (lbl == "rt_sandbox_fuel_err") ||
                    (
                        (lbl == "rt_sandbox_tick") ||
                        (
                            (lbl == "rt_sb_cap_err") ||
                            (
                                (lbl == "rt_sb_stack_err") ||
                                (
                                    (lbl == "rt_soft_f64_floor") ||
                                    (
                                        (lbl == "rt_soft_f64_ceil") ||
                                        (
                                            (lbl == "rt_soft_f64_trunc") ||
                                            (
                                                (lbl == "rt_soft_f64_round") ||
                                                (
                                                    (lbl == "rt_sub2") ||
                                                    (
                                                        (lbl == "rt_sub2_fold") ||
                                                        (
                                                            (lbl == "rt_slice_chk") ||
                                                            (
                                                                (lbl == "rt_str_append2") ||
                                                                (
                                                                    (lbl == "rt_str_range_eq") ||
                                                                    ((lbl == "rt_str_range_to_str") || (lbl == "rt_str_range_to_sym"))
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
            116 => {
                ((lbl == "rt_tail_guard") || ((lbl == "rt_tail_guard_chk") || (lbl == "rt_type_err")))
            }
            117 => {
                ((lbl == "rt_unwind_return") || (lbl == "rt_u64_to_val"))
            }
            118 => {
                ((lbl == "rt_val_to_i64") || (lbl == "rt_val_to_raw_i64"))
            }
            119 => {
                (
                    (lbl == "rt_w1d_in_nursery") ||
                    (
                        (lbl == "rt_w1d_vec_writable") ||
                        (
                            (lbl == "rt_w1d_strbuf_writable") ||
                            (
                                (lbl == "rt_w1d_hash_seed") ||
                                (
                                    (lbl == "rt_w1d_u64_to_val") ||
                                    ((lbl == "rt_w1d_i64_to_val") || (lbl == "rt_w1d_val_to_low_u64"))
                                )
                            )
                        )
                    )
                )
            }
            120 => {
                (lbl == "rt_x64_wr_slow")
            }
            _ => {
                None
            }
        }
    }
}

/// Only names in the public ACR arity table are callable. Family prefixes are dispatch keys, not grants.
// local
fn xav_amir_rt_acr_allow_p(lbl: String) -> bool {
    (xav_amir_rt_arity_acr(lbl) >= 0)
}

/// Tier A FFI allowlist: the exact `rt_ffi_*` entrypoints the compiler emits for user MIR (src/xa_comp_mac.aln,
/// src/xa_air_lower*.aln, src/xa_be_x64*.aln), dispatched in O(1) on byte 7, so a new internal FFI helper (`*_raw`,
/// `*_slow`, cleanup, trap or sandbox-cap routines) is never user-callable by accident.
// local
fn xav_amir_rt_ffi_allow_p(lbl: String) -> bool {
    if (lbl.len() < 9) {
        None
    } else {
        match al_at(lbl, 7) {
            97 => {
                (lbl == "rt_ffi_alloc_buf")
            }
            98 => {
                ((lbl == "rt_ffi_bool_to_val") || (lbl == "rt_ffi_box_f64"))
            }
            99 => {
                (
                    (lbl == "rt_ffi_cleanup_pop_one") ||
                    (
                        (lbl == "rt_ffi_cleanup_unwind") ||
                        (
                            (lbl == "rt_ffi_clear_last_err") ||
                            ((lbl == "rt_ffi_copy_at") || (lbl == "rt_ffi_cstr_to_val"))
                        )
                    )
                )
            }
            101 => {
                (lbl == "rt_ffi_ext_bytes_wrap")
            }
            102 => {
                (
                    (lbl == "rt_ffi_f64_dot_norm_ptr") ||
                    (
                        (lbl == "rt_ffi_f64_dot_ptr") ||
                        (
                            (lbl == "rt_ffi_f64_dot_ptr_u") ||
                            ((lbl == "rt_ffi_find_json_special") || (lbl == "rt_ffi_free_buf"))
                        )
                    )
                )
            }
            104 => {
                (
                    (lbl == "rt_ffi_handle_new") ||
                    (
                        (lbl == "rt_ffi_handle_get") ||
                        (
                            (lbl == "rt_ffi_handle_set") ||
                            (
                                (lbl == "rt_ffi_handle_take") ||
                                (
                                    (lbl == "rt_ffi_handle_put") ||
                                    (
                                        (lbl == "rt_ffi_handle_poison") ||
                                        ((lbl == "rt_ffi_handle_free") || (lbl == "rt_ffi_handle_valid_p"))
                                    )
                                )
                            )
                        )
                    )
                )
            }
            105 => {
                (lbl == "rt_ffi_i64_to_val")
            }
            109 => {
                ((lbl == "rt_ffi_memcpy") || ((lbl == "rt_ffi_memeq") || (lbl == "rt_ffi_memset")))
            }
            110 => {
                (lbl == "rt_ffi_null_ptr")
            }
            112 => {
                (
                    (lbl == "rt_ffi_parse_f64_to") ||
                    ((lbl == "rt_ffi_parse_i64_to") || ((lbl == "rt_ffi_ptr_add") || (lbl == "rt_ffi_ptr_null_p")))
                )
            }
            114 => {
                (
                    (lbl == "rt_ffi_read_bytes") ||
                    (
                        (lbl == "rt_ffi_read_cstr") ||
                        (
                            (lbl == "rt_ffi_read_f32") ||
                            (
                                (lbl == "rt_ffi_read_f64") ||
                                (
                                    (lbl == "rt_ffi_read_f64_vec") ||
                                    (
                                        (lbl == "rt_ffi_read_f64_vec_into") ||
                                        (
                                            (lbl == "rt_ffi_read_i32") ||
                                            (
                                                (lbl == "rt_ffi_read_i64") ||
                                                (
                                                    (lbl == "rt_ffi_read_i64_fx") ||
                                                    (
                                                        (lbl == "rt_ffi_read_i64_vec") ||
                                                        (
                                                            (lbl == "rt_ffi_read_leb128_to") ||
                                                            (
                                                                (lbl == "rt_ffi_read_str") ||
                                                                (
                                                                    (lbl == "rt_ffi_read_u32") ||
                                                                    (
                                                                        (lbl == "rt_ffi_read_u32_be") ||
                                                                        (
                                                                            (lbl == "rt_ffi_read_u64_be") ||
                                                                            (
                                                                                (lbl == "rt_ffi_read_u8") ||
                                                                                ((lbl == "rt_ffi_read_zigzag_array") || (lbl == "rt_ffi_read_zigzag_to"))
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
            115 => {
                (
                    (lbl == "rt_ffi_scan_copy_json_str") ||
                    (
                        (lbl == "rt_ffi_secret_alloc") ||
                        (
                            (lbl == "rt_ffi_set_last_err") ||
                            (
                                (lbl == "rt_ffi_set_last_err_val") ||
                                (
                                    (lbl == "rt_ffi_skip_json_ws") ||
                                    ((lbl == "rt_ffi_span_eq") || ((lbl == "rt_ffi_state_get") || (lbl == "rt_ffi_state_set")))
                                )
                            )
                        )
                    )
                )
            }
            117 => {
                (lbl == "rt_ffi_u64_to_val")
            }
            118 => {
                (
                    (lbl == "rt_ffi_val_to_bool") ||
                    (
                        (lbl == "rt_ffi_val_to_cstr_buf") ||
                        (
                            (lbl == "rt_ffi_val_to_f32") ||
                            (
                                (lbl == "rt_ffi_val_to_f64") ||
                                (
                                    (lbl == "rt_ffi_val_to_i32") ||
                                    ((lbl == "rt_ffi_val_to_i64") || ((lbl == "rt_ffi_val_to_u32") || (lbl == "rt_ffi_val_to_u64")))
                                )
                            )
                        )
                    )
                )
            }
            119 => {
                (
                    (lbl == "rt_ffi_write_bytes") ||
                    (
                        (lbl == "rt_ffi_write_f32") ||
                        (
                            (lbl == "rt_ffi_write_f64") ||
                            (
                                (lbl == "rt_ffi_write_f64_vec") ||
                                (
                                    (lbl == "rt_ffi_write_i32") ||
                                    (
                                        (lbl == "rt_ffi_write_i64") ||
                                        (
                                            (lbl == "rt_ffi_write_i64_dec") ||
                                            (
                                                (lbl == "rt_ffi_write_i64_vec") ||
                                                (
                                                    (lbl == "rt_ffi_write_leb128") ||
                                                    (
                                                        (lbl == "rt_ffi_write_u32_be") ||
                                                        (
                                                            (lbl == "rt_ffi_write_u64_be") ||
                                                            (
                                                                (lbl == "rt_ffi_write_u8") ||
                                                                (
                                                                    (lbl == "rt_ffi_write_zigzag") ||
                                                                    ((lbl == "rt_ffi_write_zigzag_array") || (lbl == "rt_ffi_write_zigzag_from"))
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
            122 => {
                (lbl == "rt_ffi_zeroize")
            }
            _ => {
                None
            }
        }
    }
}

/// True when `lbl` is a runtime-internal argument-taking `rt_err_*` helper that compiled user MIR never calls directly
/// (user MIR only emits `rt_err_i64_val` and 0-argument error traps).
// local
fn xav_amir_rt_internal_err_p(lbl: String) -> bool {
    if (lbl.len() >= 10) {
        if al_truthy(&(string_eq_at(lbl, 0, "rt_err_"))) {
            (
                (lbl == "rt_err_i64_msg") ||
                (
                    (lbl == "rt_err_arity_clo") ||
                    (
                        (lbl == "rt_err_vsz") ||
                        (
                            (lbl == "rt_err_expects") ||
                            (
                                (lbl == "rt_err_len_type") ||
                                (
                                    (lbl == "rt_err_not_f64") ||
                                    (
                                        (lbl == "rt_err_not_i64v") ||
                                        (
                                            (lbl == "rt_err_not_f64v") ||
                                            ((lbl == "rt_err_not_f32v") || ((lbl == "rt_err_not_i32v") || (lbl == "rt_err_not_u8v")))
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
        }
    } else {
        None
    }
}

/// Tier A fast path for an `rt_*` string already cleared by `internal-unwind-p` and `rt-data-lbl-p`.
/// Explicitly excludes runtime-internal argument-taking `rt_err_*` helpers and `pal_`/`lib_` sub-prefixes.
// local
fn xav_amir_rt_callable_fast_p(lbl: String) -> bool {
    if al_truthy(&(xav_amir_rt_internal_err_p(lbl))) {
        None
    } else if al_truthy(&(string_eq_at(lbl, 0, "rt_b_"))) {
        (
            (!(al_truthy(&(string_eq_at(lbl, 5, "pal_"))))) &&
            (!(al_truthy(&(string_eq_at(lbl, 5, "lib_")))))
        )
    } else if al_truthy(&(xav_trap_label_p(lbl))) {
        true
    } else if al_truthy(&(string_eq_at(lbl, 0, "rt_err_"))) {
        true
    } else if al_truthy(&(string_eq_at(lbl, 0, "rt_prim_"))) {
        true
    } else if al_truthy(&(string_eq_at(lbl, 0, "rt_fbip_"))) {
        (
            (!(al_truthy(&(string_eq_at(lbl, 8, "pal_"))))) &&
            (!(al_truthy(&(string_eq_at(lbl, 8, "lib_")))))
        )
    } else if al_truthy(&(string_eq_at(lbl, 0, "rt_ffi_"))) {
        xav_amir_rt_ffi_allow_p(lbl)
    } else if al_truthy(&(string_eq_at(lbl, 0, "rt_acr_"))) {
        xav_amir_rt_acr_allow_p(lbl)
    } else {
        xav_amir_rt_core_allow_p(lbl)
    }
}

/// Tier A (default): true when `lbl` is an audited user-callable `rt_*` runtime entrypoint.
/// Rejects all `rt_pal_*`, `rt_gc_run`, `rt_old_alloc`, `rt_w1s_*`, `rt_w2s_*`, `rt_w2p_*`,
/// `rt_acr_reactor_*`, `rt_acr_slab_*`, `rt_acr_uring_*`, `rt_acr_ctx_*`, `rt_lib_*`, `rt_perm_*`,
/// `rt_clone_thread`, `rt_jit_invoke_tramp`, raw internal FFI/ACR/crypto helpers, and any uncatalogued symbol.
pub fn xav_amir_rt_callable_p(lbl: Val) -> bool {
    if (!stringp(lbl)) {
        None
    } else if (!(al_truthy(&(string_eq_at(lbl, 0, "rt_"))))) {
        true
    } else if al_truthy(&(xav_amir_internal_unwind_p(lbl))) {
        None
    } else if al_truthy(&(xav_amir_rt_data_lbl_p(lbl))) {
        None
    } else {
        xav_amir_rt_callable_fast_p(lbl)
    }
}

/// True when a `rt_b_*` or `rt_clo_*` suffix names an effectful builtin (IO/FS/Net/Exec/Actors/JIT/FFI).
/// Dispatches on the first byte of `suf` so pure builtins reject in 1-4 prefix checks.
// local
fn xav_amir_effectful_builtin_suffix_p(suf: String) -> bool {
    if (suf.len() == 0) {
        None
    } else {
        match al_at(suf, 0) {
            97 => {
                string_eq_at(suf, 0, "append_file")
            }
            98 => {
                string_eq_at(suf, 0, "bytes_write_file")
            }
            99 => {
                string_eq_at(suf, 0, "cli_args")
            }
            100 => {
                string_eq_at(suf, 0, "demonitor")
            }
            101 => {
                al_or(
                    string_eq_at(suf, 0, "exit_signal"),
                    || al_or(string_eq_at(suf, 0, "eval"), || string_eq_at(suf, 0, "exit"))
                )
            }
            102 => {
                al_or(
                    string_eq_at(suf, 0, "fd_"),
                    || al_or(
                        string_eq_at(suf, 0, "ffi_"),
                        || al_or(string_eq_at(suf, 0, "future"), || string_eq_at(suf, 0, "force"))
                    )
                )
            }
            103 => {
                string_eq_at(suf, 0, "getenv")
            }
            108 => {
                al_or(
                    string_eq_at(suf, 0, "link"),
                    || al_or(string_eq_at(suf, 0, "load"), || string_eq_at(suf, 0, "lib_"))
                )
            }
            109 => {
                al_or(
                    string_eq_at(suf, 0, "mmap_"),
                    || al_or(
                        string_eq_at(suf, 0, "monitor"),
                        || al_or(string_eq_at(suf, 0, "monotonic_"), || string_eq_at(suf, 0, "make_pid"))
                    )
                )
            }
            110 => {
                string_eq_at(suf, 0, "node_")
            }
            112 => {
                al_or(
                    string_eq_at(suf, 0, "proc_"),
                    || al_or(
                        string_eq_at(suf, 0, "print"),
                        || al_or(
                            string_eq_at(suf, 0, "pid_alive"),
                            || al_or(
                                string_eq_at(suf, 0, "par_run"),
                                || al_or(
                                    string_eq_at(suf, 0, "pmap"),
                                    || al_or(string_eq_at(suf, 0, "pfold"), || string_eq_at(suf, 0, "pal_"))
                                )
                            )
                        )
                    )
                )
            }
            114 => {
                al_or(string_eq_at(suf, 0, "read_"), || string_eq_at(suf, 0, "recv"))
            }
            115 => {
                al_or(
                    string_eq_at(suf, 0, "sys_"),
                    || al_or(
                        string_eq_at(suf, 0, "shm_"),
                        || al_or(
                            string_eq_at(suf, 0, "spawn"),
                            || al_or(
                                string_eq_at(suf, 0, "send"),
                                || al_or(
                                    string_eq_at(suf, 0, "self"),
                                    || al_or(
                                        string_eq_at(suf, 0, "sleep"),
                                        || al_or(
                                            string_eq_at(suf, 0, "secret_slot_random"),
                                            || string_eq_at(suf, 0, "secret_slot_from_ffi")
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            }
            116 => {
                al_or(
                    string_eq_at(suf, 0, "tcp_"),
                    || al_or(string_eq_at(suf, 0, "tcp6_"), || string_eq_at(suf, 0, "trap_exit"))
                )
            }
            117 => {
                al_or(
                    string_eq_at(suf, 0, "udp_"),
                    || al_or(
                        string_eq_at(suf, 0, "unix_"),
                        || al_or(string_eq_at(suf, 0, "uring_"), || string_eq_at(suf, 0, "unlink"))
                    )
                )
            }
            119 => {
                al_or(string_eq_at(suf, 0, "write_"), || string_eq_at(suf, 0, "wall_"))
            }
            120 => {
                al_or(string_eq_at(suf, 0, "xa_jit_"), || string_eq_at(suf, 0, "xa_try"))
            }
            _ => {
                None
            }
        }
    }
}

/// Tier B fast path for an `rt_*` string already cleared by Tier A (`xav-amir-rt-callable-fast-p`).
// local
fn xav_amir_rt_strict_unpriv_fast_p(lbl: String) -> bool {
    if al_truthy(&(string_eq_at(lbl, 0, "rt_b_"))) {
        (!(al_truthy(&(xav_amir_effectful_builtin_suffix_p((&lbl[5..lbl.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))))
    } else if al_truthy(&(string_eq_at(lbl, 0, "rt_ffi_"))) {
        None
    } else if al_truthy(&(string_eq_at(lbl, 0, "rt_fbip_ffi_"))) {
        None
    } else if al_truthy(&(string_eq_at(lbl, 0, "rt_acr_"))) {
        None
    } else {
        true
    }
}

/// Tier B (`--strict-unpriv`): true when `lbl` is permitted in capability-free pure unprivileged MIR.
/// Rejects all `rt_ffi_*`, `rt_fbip_ffi_*`, `rt_acr_*`, and effectful `rt_b_*` entrypoints.
pub fn xav_amir_rt_strict_unpriv_p(lbl: Val) -> bool {
    if (!al_truthy(&(xav_amir_rt_callable_p(lbl)))) {
        None
    } else if (!stringp(lbl)) {
        None
    } else if (!(al_truthy(&(string_eq_at(lbl, 0, "rt_"))))) {
        true
    } else {
        xav_amir_rt_strict_unpriv_fast_p(lbl)
    }
}

/// Tier B (`--strict-unpriv`): true when static builtin closure `lbl` (`rt_clo_*`) is pure and may be materialized.
pub fn xav_amir_clo_strict_unpriv_p(lbl: Val) -> bool {
    if (!stringp(lbl)) {
        true
    } else if al_truthy(&(string_eq_at(lbl, 0, "rt_acr_clo_"))) {
        None
    } else if (!(al_truthy(&(string_eq_at(lbl, 0, "rt_clo_"))))) {
        true
    } else {
        (!(al_truthy(&(xav_amir_effectful_builtin_suffix_p((&lbl[7..lbl.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))))
    }
}

/// Tier B (`--strict-unpriv`): true when `lbl` names an unverified cross-unit symbol: a label outside `rt_*` and
/// outside this dump's function entries that carries an XAO object prefix, a cross-unit `xfn_`/`xfn:` entry, or a
/// bare exported closure `xclo:<name>` whose `xfn:<name>` this dump does not define.
pub fn xav_amir_strict_cross_unit_lbl_p(lbl: Val, fn_entries: XaiStrSet) -> bool {
    if (!stringp(lbl)) {
        None
    } else if al_truthy(&(string_eq_at(lbl, 0, "rt_"))) {
        None
    } else if fn_entries.contains_key(lbl) {
        None
    } else if (xav_amir_objpfx_len(lbl) > 0) {
        true
    } else if (al_truthy(&(string_eq_at(lbl, 0, "xfn_"))) || al_truthy(&(string_eq_at(lbl, 0, "xfn:")))) {
        true
    } else if al_truthy(&(string_eq_at(lbl, 0, "xclo:"))) {
        (!(fn_entries.contains_key(concat("xfn:", (&lbl[5..lbl.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))))
    } else {
        None
    }
}

/// True when any 8-byte aligned frame slot in `[lo, hi)` is tagged raw, uninitialized, or a dead call-clobbered spill.
// local
fn xav_amir_staged_slots_bad_p(rslots: XaiRslotsMap, lo: i64, hi: i64) -> bool {
    if (lo >= hi) {
        None
    } else if al_truthy(&({
        let v = xav_rs_get(rslots, lo);
        (
            (!v.is_none()) &&
            ((!(al_eq(v, sym("nfx")))) && ((!(al_eq(v, sym("nfx-nil")))) && (!(al_eq(v, sym("fx"))))))
        )
    })) {
        true
    } else {
        xav_amir_staged_slots_bad_p(rslots, al_wrap((lo + 8)), hi)
    }
}

/// Check staged-argument frame window for `(count-reg, base-reg)`: fails closed unless `count-reg` has a proven
/// unsigned upper bound `N = ub - 1`. When `N == 0`, `base-reg` is never dereferenced; when `N > 0`, `base-reg`
/// MUST be a tracked frame pointer at an aligned offset inside both the allocated stack `[rsp+8 .. -8)` and the
/// counted GC-slot window `[rbp - 8*(nslots+1) .. rbp - 8)` whose entire footprint `[off .. off + 8*N)` holds
/// initialized tagged values and stays strictly below `-8`.
// local
fn xav_amir_staged_window_err(st: XaiAmirSt, cnt_reg: i64, base_reg: i64, tgt: String, fn_name: String, idx: i64) -> String {
    let fpm = al_at(st, 10);
    let ubnds = al_at(st, 11);
    let um = al_at(st, 12);
    let flags = al_at(st, 2);
    let framed = xav_flag_pm(flags, 1);
    let has_pushi = xav_flag_pm(flags, 2);
    let nslots = al_at(st, 1);
    let be = (if (fpm.len() == 0) { None } else { al_map_get_or(fpm, base_reg, None) });
    if ((um & xav_bitm(cnt_reg)) == 0) {
        concat(fn_name, "@", idx.to_string(), ": staged-array count in ", xav_reg_name(cnt_reg), " has no proven upper bound for ", tgt)
    } else {
        let max_cnt = al_wrap((ubnds.get(cnt_reg) - 1));
        if (max_cnt <= 0) {
            ""
        } else if (be.is_none() || (!al_truthy(&(framed))) || (!al_truthy(&(has_pushi))) || (!numberp(be))) {
            concat(fn_name, "@", idx.to_string(), ": staged-array base in ", xav_reg_name(base_reg), " is not a counted frame pointer for ", tgt)
        } else {
            let rbp_off = al_wrap((be + 8));
            let gc_lo = al_wrap((-8 * al_wrap((nslots + 1))));
            let end_off = al_wrap((rbp_off + al_wrap((8 * max_cnt))));
            if (rbp_off < al_wrap((al_at(st, 0) + 8))) {
                concat(fn_name, "@", idx.to_string(), ": staged-array base [rbp", rbp_off.to_string(), "] below allocated stack rsp for ", tgt)
            } else if ((rbp_off < gc_lo) || (rbp_off >= -8) || (!((rbp_off & 7) == 0))) {
                concat(fn_name, "@", idx.to_string(), ": staged-array base [rbp", rbp_off.to_string(), "] outside counted GC window for ", tgt)
            } else if (end_off > -8) {
                concat(fn_name, "@", idx.to_string(), ": staged-array footprint [rbp", rbp_off.to_string(), " + ", (al_wrap((8 * max_cnt))).to_string(), ") overlaps protected frame header for ", tgt)
            } else if al_truthy(&(xav_amir_staged_slots_bad_p(al_at(st, 6), rbp_off, end_off))) {
                concat(fn_name, "@", idx.to_string(), ": staged-array footprint [rbp", rbp_off.to_string(), "..", end_off.to_string(), ") contains raw/uninit slot for ", tgt)
            } else {
                ""
            }
        }
    }
}

/// Check one SysV/closure argument register `r` at a call/jmp to `tgt` (or indirect when `tgt` is nil).
// local
fn xav_amir_check_arg_reg(r: i64, fpm: XaiFpMap, dm: i64, tgt: Val, allow_frame_r: i64, allow_elbl_r: i64, allow_tc_r: i64, fn_name: String, idx: i64) -> String {
    let bit = xav_bitm(r);
    if ((!(r == allow_tc_r)) && fpm.contains_key(al_wrap((r + 16)))) {
        concat(fn_name, "@", idx.to_string(), ": thread-context pointer passed in ", xav_reg_name(r), " to ", (if tgt.is_none() { "<indirect>" } else { tgt.to_string() }))
    } else if (!((al_map_get_or(fpm, 36, 0) & bit) == 0)) {
        concat(fn_name, "@", idx.to_string(), ": local code label passed in ", xav_reg_name(r), " to ", (if tgt.is_none() { "<indirect>" } else { tgt.to_string() }))
    } else if ((!(r == allow_elbl_r)) && (!((al_map_get_or(fpm, 37, 0) & bit) == 0))) {
        concat(fn_name, "@", idx.to_string(), ": rip-relative label address passed in ", xav_reg_name(r), " to ", (if tgt.is_none() { "<indirect>" } else { tgt.to_string() }))
    } else if ((!(r == allow_frame_r)) && fpm.contains_key(r)) {
        concat(fn_name, "@", idx.to_string(), ": frame pointer passed in ", xav_reg_name(r), " to ", (if tgt.is_none() { "<indirect>" } else { tgt.to_string() }))
    } else if ((!((dm & bit) == 0)) && al_truthy(&(xav_amir_clob_arg_checked_p(tgt, r)))) {
        concat(fn_name, "@", idx.to_string(), ": call-clobbered register passed in ", xav_reg_name(r), " to ", tgt.to_string())
    } else {
        ""
    }
}

/// True when a call-clobbered dead register (state slot 13) in `r` must be rejected at a transfer to `tgt`: every
/// direct target but an indirect one (`nil`, whose arity is unknown), the published multi-value return registers
/// (checked through the slot-13 publication bad flag instead), r10 of rt_call_clo (an output there) and the
/// forwarded argument registers of rt_tail_guard (checked against the tail callee, xav-amir-tg-clob-err).
// local
fn xav_amir_clob_arg_checked_p(tgt: Val, r: i64) -> bool {
    if tgt.is_none() {
        None
    } else if (tgt == "<mv-return>") {
        None
    } else if (tgt == "rt_call_clo") {
        (!(r == 10))
    } else if (tgt == "rt_tail_guard") {
        (r == 11)
    } else {
        true
    }
}

/// Check every GPR set in `mask` (ascending register order) at a transfer to `tgt` with xav-amir-check-arg-reg.
pub fn xav_amir_check_mask_regs(mask: i64, r: i64, fpm: XaiFpMap, dm: i64, tgt: Val, allow_frame_r: i64, allow_elbl_r: i64, allow_tc_r: i64, fn_name: String, idx: i64) -> String {
    if ((mask == 0) || (r >= 16)) {
        ""
    } else if ((mask & 1) == 0) {
        xav_amir_check_mask_regs((mask >> 1), al_wrap((r + 1)), fpm, dm, tgt, allow_frame_r, allow_elbl_r, allow_tc_r, fn_name, idx)
    } else {
        let e = xav_amir_check_arg_reg(r, fpm, dm, tgt, allow_frame_r, allow_elbl_r, allow_tc_r, fn_name, idx);
        if (!(e == "")) {
            e
        } else {
            xav_amir_check_mask_regs((mask >> 1), al_wrap((r + 1)), fpm, dm, tgt, allow_frame_r, allow_elbl_r, allow_tc_r, fn_name, idx)
        }
    }
}

/// Check the first `n` SysV GPR argument registers (`rdi, rsi, rdx, rcx, r8, r9`) in exact order with zero list allocation.
// local
fn xav_amir_check_sysv_n(n: i64, fpm: XaiFpMap, dm: i64, tgt: Val, allow_frame_r: i64, allow_elbl_r: i64, allow_tc_r: i64, fn_name: String, idx: i64) -> String {
    if (n <= 0) {
        ""
    } else {
        let e1 = xav_amir_check_arg_reg(7, fpm, dm, tgt, allow_frame_r, allow_elbl_r, allow_tc_r, fn_name, idx);
        if ((!(e1 == "")) || (n <= 1)) {
            e1
        } else {
            let e2 = xav_amir_check_arg_reg(6, fpm, dm, tgt, allow_frame_r, allow_elbl_r, allow_tc_r, fn_name, idx);
            if ((!(e2 == "")) || (n <= 2)) {
                e2
            } else {
                let e3 = xav_amir_check_arg_reg(2, fpm, dm, tgt, allow_frame_r, allow_elbl_r, allow_tc_r, fn_name, idx);
                if ((!(e3 == "")) || (n <= 3)) {
                    e3
                } else {
                    let e4 = xav_amir_check_arg_reg(1, fpm, dm, tgt, allow_frame_r, allow_elbl_r, allow_tc_r, fn_name, idx);
                    if ((!(e4 == "")) || (n <= 4)) {
                        e4
                    } else {
                        let e5 = xav_amir_check_arg_reg(8, fpm, dm, tgt, allow_frame_r, allow_elbl_r, allow_tc_r, fn_name, idx);
                        if ((!(e5 == "")) || (n <= 5)) {
                            e5
                        } else {
                            xav_amir_check_arg_reg(9, fpm, dm, tgt, allow_frame_r, allow_elbl_r, allow_tc_r, fn_name, idx)
                        }
                    }
                }
            }
        }
    }
}

/// Check closure-call argument registers `(7, 6, 2, 10)` in exact order with zero list allocation.
// local
fn xav_amir_check_clo_regs(fpm: XaiFpMap, dm: i64, tgt: Val, allow_frame_r: i64, fn_name: String, idx: i64) -> String {
    let e = xav_amir_check_sysv_n(3, fpm, dm, tgt, allow_frame_r, -1, -1, fn_name, idx);
    if (!(e == "")) {
        e
    } else {
        xav_amir_check_arg_reg(10, fpm, dm, tgt, allow_frame_r, -1, -1, fn_name, idx)
    }
}

/// Check `rt_tail_guard` argument registers `(7, 6, 2, 1, 8, 9, 10, 0, 11)` in exact order with zero list allocation.
// local
fn xav_amir_check_tg_regs(fpm: XaiFpMap, dm: i64, tgt: Val, fn_name: String, idx: i64) -> String {
    let e = xav_amir_check_sysv_n(6, fpm, dm, tgt, -1, 11, -1, fn_name, idx);
    if (!(e == "")) {
        e
    } else {
        let e7 = xav_amir_check_arg_reg(10, fpm, dm, tgt, -1, 11, -1, fn_name, idx);
        if (!(e7 == "")) {
            e7
        } else {
            let e8 = xav_amir_check_arg_reg(0, fpm, dm, tgt, -1, 11, -1, fn_name, idx);
            if (!(e8 == "")) {
                e8
            } else {
                xav_amir_check_arg_reg(11, fpm, dm, tgt, -1, 11, -1, fn_name, idx)
            }
        }
    }
}

/// Exact fixed arity for `rt_b_*` helpers (low char buckets 'a'..'i', mirroring `xa-be-x64-rt-fixed-arity-b-lo`).
// local
fn xav_amir_rt_arity_b_lo(nm: String, c5: i64) -> i64 {
    match c5 {
        97 => {
            if (nm == "rt_b_assoc") {
                2
            } else if (nm == "rt_b_append_file") {
                2
            } else if (nm == "rt_b_at") {
                2
            } else if (nm == "rt_b_adler32_combine") {
                3
            } else if (nm == "rt_b_adler32_update") {
                4
            } else {
                -1
            }
        }
        98 => {
            if ((nm == "rt_b_bytes_byte") ||
                (nm == "rt_b_bytes_u32") ||
                (nm == "rt_b_bytes_u64") ||
                (nm == "rt_b_bytes_concat") ||
                (nm == "rt_b_bits_to_f64") ||
                (nm == "rt_b_bytes_ascii_upcase") ||
                (nm == "rt_b_bytes_ascii_downcase") ||
                (nm == "rt_b_bytes_keccak_f1600") ||
                (nm == "rt_b_bytes_sha512") ||
                (nm == "rt_b_bytes_sha384") ||
                (nm == "rt_b_bytes_sha1") ||
                (nm == "rt_b_bytes_hmac_sha256_init") ||
                (nm == "rt_b_bytes_sha256_midstate") ||
                (nm == "rt_b_bytes_keccak_f1600_4x")) {
                1
            } else if ((nm == "rt_b_bytes_u32_at") ||
                (nm == "rt_b_bytes_u64_at") ||
                (nm == "rt_b_bytes_i64_at") ||
                (nm == "rt_b_bytes_u16_at") ||
                (nm == "rt_b_bytes_u56_at") ||
                (nm == "rt_b_bytes_u16be_at") ||
                (nm == "rt_b_bytes_u32be_at") ||
                (nm == "rt_b_bytes_f64_at") ||
                (nm == "rt_b_bytes_f32_at") ||
                (nm == "rt_b_bytes_f64be_at") ||
                (nm == "rt_b_bytes_skip_ws") ||
                (nm == "rt_b_bytes_find_non_ascii") ||
                (nm == "rt_b_bytes_scan_atom") ||
                (nm == "rt_b_bytes_find_html_special") ||
                (nm == "rt_b_bytes_aes128_ecb_block") ||
                (nm == "rt_b_bytes_aes256_ecb_block") ||
                (nm == "rt_b_bytes_aes128_ecb_decrypt_block") ||
                (nm == "rt_b_bytes_aes256_ecb_decrypt_block") ||
                (nm == "rt_b_bytes_hmac_sha1") ||
                (nm == "rt_b_bytes_hmac_sha256_mac")) {
                2
            } else if ((nm == "rt_b_bytes_patch_u32") ||
                (nm == "rt_b_bytes_write_file") ||
                (nm == "rt_b_bytes_find_byte") ||
                (nm == "rt_b_bytes_find_json_special") ||
                (nm == "rt_b_bytes_skip_json_ws") ||
                (nm == "rt_b_bytes_from_tvec") ||
                (nm == "rt_b_bytes_to_i64_vec") ||
                (nm == "rt_b_bytes_to_f64_vec") ||
                (nm == "rt_b_bytes_to_i32_vec") ||
                (nm == "rt_b_bytes_to_f32_vec") ||
                (nm == "rt_b_bytes_crc32c") ||
                (nm == "rt_b_bytes_keccak_absorb") ||
                (nm == "rt_b_bytes_blake2b") ||
                (nm == "rt_b_bytes_aes128_cbc_mac") ||
                (nm == "rt_b_bytes_aes128_ctr32be") ||
                (nm == "rt_b_bytes_modexp_ct")) {
                3
            } else if ((nm == "rt_b_bytes_find_byte_in") ||
                (nm == "rt_b_bytes_xxh32") ||
                (nm == "rt_b_bytes_xxh64") ||
                (nm == "rt_b_bytes_xxh64_low") ||
                (nm == "rt_b_bytes_aes128_gcm_seal") ||
                (nm == "rt_b_bytes_aes128_gcm_open") ||
                (nm == "rt_b_bytes_aes256_gcm_seal") ||
                (nm == "rt_b_bytes_aes256_gcm_open") ||
                (nm == "rt_b_bytes_aes128_gcm_seal_iv") ||
                (nm == "rt_b_bytes_aes128_gcm_open_iv") ||
                (nm == "rt_b_bytes_aes256_gcm_seal_iv") ||
                (nm == "rt_b_bytes_aes256_gcm_open_iv") ||
                (nm == "rt_b_bytes_chacha20_poly1305_seal") ||
                (nm == "rt_b_bytes_chacha20_poly1305_open") ||
                (nm == "rt_b_bytes_aes256_gcm_siv_seal") ||
                (nm == "rt_b_bytes_aes256_gcm_siv_open") ||
                (nm == "rt_b_bytes_keccak_sponge") ||
                (nm == "rt_b_bytes_keccak_xof4x") ||
                (nm == "rt_b_bytes_sha256_slice")) {
                4
            } else if ((nm == "rt_b_bytes_blake2b_param") || (nm == "rt_b_bytes_sha256_from_midstate")) {
                5
            } else {
                -1
            }
        }
        99 => {
            if (nm == "rt_b_cons") {
                2
            } else if (nm == "rt_b_char_code_at") {
                2
            } else if (nm == "rt_b_cli_args") {
                0
            } else if ((nm == "rt_b_car") ||
                (nm == "rt_b_cdr") ||
                (nm == "rt_b_cadr") ||
                (nm == "rt_b_cddr") ||
                (nm == "rt_b_caar") ||
                (nm == "rt_b_cdar") ||
                (nm == "rt_b_char_code")) {
                1
            } else if ((nm == "rt_b_crc32c_str") ||
                (nm == "rt_b_crc32c_u8_vec") ||
                (nm == "rt_b_crc32_ieee_str") ||
                (nm == "rt_b_crc32_ieee_u8_vec")) {
                4
            } else {
                -1
            }
        }
        101 => {
            if ((nm == "rt_b_eq") || (nm == "rt_b_equal") || (nm == "rt_b_elt")) {
                2
            } else if (nm == "rt_b_ext_bytes_f32_beam_search") {
                4
            } else if (nm == "rt_b_ext_bytes_f32_certify_slab") {
                5
            } else if (nm == "rt_b_ext_bytes_f32_dot_batch") {
                6
            } else {
                -1
            }
        }
        102 => {
            if ((nm == "rt_b_functionp") ||
                (nm == "rt_b_futurep") ||
                (nm == "rt_b_fixnump") ||
                (nm == "rt_b_f64p") ||
                (nm == "rt_b_f64_vecp") ||
                (nm == "rt_b_f32_vecp") ||
                (nm == "rt_b_f64") ||
                (nm == "rt_b_f64_i64") ||
                (nm == "rt_b_f64_to_int") ||
                (nm == "rt_b_f64_to_str") ||
                (nm == "rt_b_f64_sqrt") ||
                (nm == "rt_b_f64_floor") ||
                (nm == "rt_b_f64_ceil") ||
                (nm == "rt_b_f64_trunc") ||
                (nm == "rt_b_format_sexp") ||
                (nm == "rt_b_format_program") ||
                (nm == "rt_b_force") ||
                (nm == "rt_b_future") ||
                (nm == "rt_b_f64_vec_from_list") ||
                (nm == "rt_b_f64_vec_len") ||
                (nm == "rt_b_f64_vec_sum") ||
                (nm == "rt_b_f64_vec_sum_u") ||
                (nm == "rt_b_f32_vec_from_list") ||
                (nm == "rt_b_f32_vec_len") ||
                (nm == "rt_b_f32_vec_sum") ||
                (nm == "rt_b_f64_to_bits") ||
                (nm == "rt_b_f64_vec_scale_u") ||
                (nm == "rt_b_f16_bits_to_f32") ||
                (nm == "rt_b_f32_to_f16_bits")) {
                1
            } else if ((nm == "rt_b_f64_vec_axpy") ||
                (nm == "rt_b_f64_vec_set") ||
                (nm == "rt_b_f32_vec_set") ||
                (nm == "rt_b_f64_beam_sort") ||
                (nm == "rt_b_f64_vec_dot_sel") ||
                (nm == "rt_b_f64_vec_mul_add1") ||
                (nm == "rt_b_f64_fma") ||
                (nm == "rt_b_f32_fma")) {
                3
            } else if al_truthy(&(xav_str_starts_with_p(nm, "rt_b_fd_"))) {
                xav_amir_rt_arity_fd(nm)
            } else if ((nm == "rt_b_f64_beam_reset") || (nm == "rt_b_f64_vec_mask_dot")) {
                4
            } else if ((nm == "rt_b_f64_vec_filter_sel") ||
                (nm == "rt_b_f64_vec_scatter_add") ||
                (nm == "rt_b_f32_vec_dot_at")) {
                5
            } else if ((nm == "rt_b_f64_beam_merge") ||
                (nm == "rt_b_f64_vec_mask_filter") ||
                (nm == "rt_b_f64_vec_scatter_add2") ||
                (nm == "rt_b_f32_beam_search") ||
                (nm == "rt_b_f32_beam_step") ||
                (nm == "rt_b_f32_vec_dot_batch") ||
                (nm == "rt_b_f32_vec_dot_rows") ||
                (nm == "rt_b_f32_vec_rng_select")) {
                6
            } else if (al_truthy(&(xav_str_starts_with_p(nm, "rt_b_fx"))) ||
                al_truthy(&(xav_str_starts_with_p(nm, "rt_b_f64_"))) ||
                al_truthy(&(xav_str_starts_with_p(nm, "rt_b_f32_")))) {
                2
            } else {
                -1
            }
        }
        103 => {
            if ((nm == "rt_b_gt") || (nm == "rt_b_ge") || (nm == "rt_b_get")) {
                2
            } else {
                -1
            }
        }
        104 => {
            if ((nm == "rt_b_hmac_sha256") || (nm == "rt_b_has")) {
                2
            } else {
                -1
            }
        }
        105 => {
            if ((nm == "rt_b_int") ||
                (nm == "rt_b_i64_vecp") ||
                (nm == "rt_b_i32_vecp") ||
                (nm == "rt_b_i64_bit_raw") ||
                (nm == "rt_b_i64_popcnt") ||
                (nm == "rt_b_i64_ctz") ||
                (nm == "rt_b_i64_clz") ||
                (nm == "rt_b_i64_vec_from_list") ||
                (nm == "rt_b_i64_vec_len") ||
                (nm == "rt_b_i64_vec_sum") ||
                (nm == "rt_b_i32_vec_from_list") ||
                (nm == "rt_b_i32_vec_len") ||
                (nm == "rt_b_i32_vec_sum")) {
                1
            } else if ((nm == "rt_b_i64_vec_set") || (nm == "rt_b_i32_vec_set")) {
                3
            } else if ((nm == "rt_b_i32_vec_filter_sel") ||
                (nm == "rt_b_i32_vec_hist") ||
                (nm == "rt_b_i64_vec_radix_part8") ||
                (nm == "rt_b_i64_vec_hash_sum") ||
                (nm == "rt_b_i64_vec_ntt") ||
                (nm == "rt_b_i64_vec_pqmul") ||
                (nm == "rt_b_i64_vec_ecc")) {
                4
            } else if ((nm == "rt_b_i32_vec_mask_range") || (nm == "rt_b_i32_vec_filter_range")) {
                5
            } else if ((nm == "rt_b_i32_vec_pack_cond") || (nm == "rt_b_i32_vec_argon2_fill_block")) {
                6
            } else if (al_truthy(&(xav_str_starts_with_p(nm, "rt_b_i64_vec_"))) ||
                al_truthy(&(xav_str_starts_with_p(nm, "rt_b_i32_vec_")))) {
                2
            } else {
                -1
            }
        }
        _ => {
            -1
        }
    }
}

/// Exact SysV GPR arity (or -1) of the `rt_b_fd_*` file-descriptor and mmap helpers (`src/xa_air_rt_w1_fd.aln`,
/// `src/xa_air_rt_w1_uring.aln`), so a call reads exactly its argument registers rather than all six.
// local
fn xav_amir_rt_arity_fd(nm: String) -> i64 {
    if ((nm == "rt_b_fd_close") ||
        (nm == "rt_b_fd_size") ||
        (nm == "rt_b_fd_fdatasync") ||
        (nm == "rt_b_fd_fsync_dir") ||
        (nm == "rt_b_fd_munmap") ||
        (nm == "rt_b_fd_mmap_len")) {
        1
    } else if ((nm == "rt_b_fd_write_append") ||
        (nm == "rt_b_fd_ftruncate") ||
        (nm == "rt_b_fd_flock") ||
        (nm == "rt_b_fd_mmap_read_i64")) {
        2
    } else if ((nm == "rt_b_fd_open") ||
        (nm == "rt_b_fd_pread") ||
        (nm == "rt_b_fd_pwrite") ||
        (nm == "rt_b_fd_pread_u8") ||
        (nm == "rt_b_fd_fallocate") ||
        (nm == "rt_b_fd_fallocate_keep_size") ||
        (nm == "rt_b_fd_mmap_ro") ||
        (nm == "rt_b_fd_mmap_read_u8") ||
        (nm == "rt_b_fd_mmap_read_i64_vec") ||
        (nm == "rt_b_fd_mmap_read_f64_vec") ||
        (nm == "rt_b_fd_mmap_read_i32_vec") ||
        (nm == "rt_b_fd_mmap_read_f32_vec")) {
        3
    } else if (nm == "rt_b_fd_pwrite_u8") {
        5
    } else {
        -1
    }
}

/// Exact fixed arity for `rt_b_*` helpers (high char buckets 'l'..'x', mirroring `xa-be-x64-rt-fixed-arity-b-hi`).
// local
fn xav_amir_rt_arity_b_hi(nm: String, c5: i64) -> i64 {
    match c5 {
        108 => {
            if ((nm == "rt_b_len") || (nm == "rt_b_length") || (nm == "rt_b_list_to_vec")) {
                1
            } else if ((nm == "rt_b_lt") || (nm == "rt_b_le")) {
                2
            } else {
                -1
            }
        }
        109 => {
            if (nm == "rt_b_make_map") {
                0
            } else if (nm == "rt_b_monotonic_ns") {
                0
            } else if ((nm == "rt_b_map_put") ||
                (nm == "rt_b_map_fold") ||
                (nm == "rt_b_map_get_id_sub") ||
                (nm == "rt_b_map_get_str_sub")) {
                3
            } else if ((nm == "rt_b_mapp") ||
                (nm == "rt_b_map_len") ||
                (nm == "rt_b_map_keys") ||
                (nm == "rt_b_map_from_pairs") ||
                (nm == "rt_b_mmap_file") ||
                (nm == "rt_b_monitor")) {
                1
            } else if ((nm == "rt_b_map_get") ||
                (nm == "rt_b_map_has") ||
                (nm == "rt_b_map_del") ||
                (nm == "rt_b_map_get_raw") ||
                (nm == "rt_b_map_has_raw") ||
                (nm == "rt_b_map_get_sym_raw") ||
                (nm == "rt_b_map_has_sym_raw") ||
                (nm == "rt_b_map_merge") ||
                (nm == "rt_b_member") ||
                (nm == "rt_b_make_pid")) {
                2
            } else {
                -1
            }
        }
        110 => {
            if (nm == "rt_b_nth") {
                2
            } else if ((nm == "rt_b_null") ||
                (nm == "rt_b_not") ||
                (nm == "rt_b_numberp") ||
                (nm == "rt_b_number_to_string")) {
                1
            } else if ((nm == "rt_b_num_eq") || (nm == "rt_b_node_listen")) {
                2
            } else if (nm == "rt_b_node_connect") {
                3
            } else {
                -1
            }
        }
        112 => {
            if (nm == "rt_b_pvec_new") {
                0
            } else if (nm == "rt_b_put") {
                3
            } else if (nm == "rt_b_pfold") {
                4
            } else if ((nm == "rt_b_pairp") ||
                (nm == "rt_b_pidp") ||
                (nm == "rt_b_parse_lisp") ||
                (nm == "rt_b_par_run") ||
                (nm == "rt_b_print_str") ||
                (nm == "rt_b_print_err_str") ||
                (nm == "rt_b_proc_spawn") ||
                (nm == "rt_b_proc_read_line") ||
                (nm == "rt_b_proc_wait") ||
                (nm == "rt_b_pvecp") ||
                (nm == "rt_b_pvec_len")) {
                1
            } else if ((nm == "rt_b_pmap") ||
                (nm == "rt_b_pmap_vec") ||
                (nm == "rt_b_proc_write") ||
                (nm == "rt_b_pvec_ref") ||
                (nm == "rt_b_pvec_push")) {
                2
            } else {
                -1
            }
        }
        114 => {
            if ((nm == "rt_b_read_line") || (nm == "rt_b_recv") || (nm == "rt_b_recv_stash_take")) {
                0
            } else if ((nm == "rt_b_reverse") ||
                (nm == "rt_b_read_file") ||
                (nm == "rt_b_recv_timeout") ||
                (nm == "rt_b_recv_deadline") ||
                (nm == "rt_b_recv_mbox_raw") ||
                (nm == "rt_b_recv_stash_put")) {
                1
            } else {
                -1
            }
        }
        115 => {
            if ((nm == "rt_b_sys_argv") ||
                (nm == "rt_b_sys_time_ns") ||
                (nm == "rt_b_sys_wall_seconds") ||
                (nm == "rt_b_sys_getcwd") ||
                (nm == "rt_b_self")) {
                0
            } else if ((nm == "rt_b_secret_slot_aead_seal_into") ||
                (nm == "rt_b_secret_slot_aead_open_into") ||
                (nm == "rt_b_secret_slot_quic_1rtt_seal_into") ||
                (nm == "rt_b_secret_slot_quic_1rtt_open_into")) {
                6
            } else if ((nm == "rt_b_secret_slot_aead_seal") ||
                (nm == "rt_b_secret_slot_aead_open") ||
                (nm == "rt_b_secret_slot_tls13_seal")) {
                5
            } else if ((nm == "rt_b_sys_fd_write_bytes") ||
                (nm == "rt_b_secret_slot_hkdf_expand") ||
                (nm == "rt_b_secret_slot_tls13_open")) {
                4
            } else if (nm == "rt_b_strbuf_push_slice") {
                4
            } else if ((nm == "rt_b_substring") ||
                (nm == "rt_b_string_eq_at") ||
                (nm == "rt_b_string_find") ||
                (nm == "rt_b_slice") ||
                (nm == "rt_b_shm_ring_call") ||
                (nm == "rt_b_sys_fd_read_ptr") ||
                (nm == "rt_b_sys_fd_read_exact_ptr") ||
                (nm == "rt_b_sys_fd_write_ptr") ||
                (nm == "rt_b_strbuf_push_backref") ||
                (nm == "rt_b_secret_slot_hmac_into") ||
                (nm == "rt_b_secret_slot_hkdf_iv12") ||
                (nm == "rt_b_secret_slot_slice")) {
                3
            } else if ((nm == "rt_b_string_ref") ||
                (nm == "rt_b_string_join") ||
                (nm == "rt_b_spawn") ||
                (nm == "rt_b_send") ||
                (nm == "rt_b_sys_rename") ||
                (nm == "rt_b_sys_exec") ||
                (nm == "rt_b_sys_fd_read_bytes") ||
                (nm == "rt_b_slice_ref") ||
                (nm == "rt_b_slice_eq") ||
                (nm == "rt_b_secret_slot_aes128_ecb") ||
                (nm == "rt_b_secret_slot_ct_eq") ||
                (nm == "rt_b_secret_slot_concat") ||
                (nm == "rt_b_secret_slot_from_ffi") ||
                al_truthy(&(xav_str_starts_with_p(nm, "rt_b_strbuf_push_")))) {
                2
            } else if ((nm == "rt_b_symbolp") ||
                (nm == "rt_b_stringp") ||
                (nm == "rt_b_slicep") ||
                (nm == "rt_b_strbufp") ||
                (nm == "rt_b_string_length") ||
                (nm == "rt_b_slice_len") ||
                (nm == "rt_b_str") ||
                (nm == "rt_b_sym") ||
                (nm == "rt_b_string_downcase") ||
                (nm == "rt_b_string_to_symbol") ||
                (nm == "rt_b_symbol_to_string") ||
                (nm == "rt_b_string_to_number") ||
                (nm == "rt_b_sha256") ||
                (nm == "rt_b_sys_stat") ||
                (nm == "rt_b_sys_lstat") ||
                (nm == "rt_b_sys_readlink") ||
                (nm == "rt_b_sys_mkdir") ||
                (nm == "rt_b_sys_unlink") ||
                (nm == "rt_b_sys_readdir") ||
                (nm == "rt_b_slice_to_string") ||
                (nm == "rt_b_slice_to_symbol") ||
                (nm == "rt_b_shm_ring_attach") ||
                (nm == "rt_b_shm_ring_close") ||
                (nm == "rt_b_strbuf_new") ||
                (nm == "rt_b_sys_random_bytes") ||
                (nm == "rt_b_secret_slot_from_bytes") ||
                (nm == "rt_b_secret_slot_random") ||
                (nm == "rt_b_secret_slot_len") ||
                (nm == "rt_b_secret_slot_live_p") ||
                (nm == "rt_b_secret_slot_wipe") ||
                (nm == "rt_b_strbuf_len") ||
                (nm == "rt_b_strbuf_to_str") ||
                (nm == "rt_b_strbuf_clear")) {
                1
            } else {
                -1
            }
        }
        117 => {
            if (nm == "rt_b_uring_probe") {
                0
            } else if ((nm == "rt_b_u64") ||
                (nm == "rt_b_u64_to_i64") ||
                (nm == "rt_b_u64_not") ||
                (nm == "rt_b_u64_bswap")) {
                1
            } else if ((nm == "rt_b_u64_add") ||
                (nm == "rt_b_u64_sub") ||
                (nm == "rt_b_u64_mul") ||
                (nm == "rt_b_u64_mulhi") ||
                (nm == "rt_b_u64_div") ||
                (nm == "rt_b_u64_rem") ||
                (nm == "rt_b_u64_add_carry") ||
                (nm == "rt_b_u64_sub_borrow") ||
                (nm == "rt_b_u64_and") ||
                (nm == "rt_b_u64_or") ||
                (nm == "rt_b_u64_xor") ||
                (nm == "rt_b_u64_shl") ||
                (nm == "rt_b_u64_shr") ||
                (nm == "rt_b_u64_sar") ||
                (nm == "rt_b_u64_rotl") ||
                (nm == "rt_b_u64_rotr") ||
                (nm == "rt_b_u64_eq") ||
                (nm == "rt_b_u64_lt") ||
                (nm == "rt_b_u64_le") ||
                (nm == "rt_b_u64_gt") ||
                (nm == "rt_b_u64_ge")) {
                2
            } else if ((nm == "rt_b_uring_open") || (nm == "rt_b_uring_close")) {
                1
            } else if ((nm == "rt_b_uring_batch_pwrite_sync") ||
                (nm == "rt_b_uring_ring_pread_u8") ||
                (nm == "rt_b_u8_vec_fill")) {
                4
            } else if ((nm == "rt_b_uring_ring_pwrite_sync") ||
                (nm == "rt_b_u8_vec_copy_str_2d") ||
                (nm == "rt_b_u8_vec_copy") ||
                (nm == "rt_b_u8_vec_eq_range")) {
                5
            } else if ((nm == "rt_b_unix_read_line_bounded") ||
                (nm == "rt_b_unix_write_bounded") ||
                (nm == "rt_b_u8_vec_set") ||
                (nm == "rt_b_u8_vec_set_u16") ||
                (nm == "rt_b_u8_vec_set_u32") ||
                (nm == "rt_b_u8_vec_set_u56") ||
                (nm == "rt_b_u8_vec_find") ||
                (nm == "rt_b_u8_vec_copy_str") ||
                (nm == "rt_b_uring_batch_pread_u8")) {
                3
            } else if ((nm == "rt_b_unix_write") ||
                (nm == "rt_b_u8_vec_make") ||
                (nm == "rt_b_u8_vec_ref") ||
                (nm == "rt_b_u8_vec_u16_at") ||
                (nm == "rt_b_u8_vec_u32_at") ||
                (nm == "rt_b_u8_vec_u56_at")) {
                2
            } else if ((nm == "rt_b_unix_listen") ||
                (nm == "rt_b_unix_accept") ||
                (nm == "rt_b_unix_connect") ||
                (nm == "rt_b_unix_read_line") ||
                (nm == "rt_b_unix_close") ||
                (nm == "rt_b_u8_vecp") ||
                (nm == "rt_b_u8_vec_from_list") ||
                (nm == "rt_b_u8_vec_len") ||
                (nm == "rt_b_u8_vec_sum")) {
                1
            } else if ((nm == "rt_b_u8_vec_adc_rows") ||
                (nm == "rt_b_u8_vec_hamming_rows") ||
                (nm == "rt_b_u8_vec_blit_2d")) {
                6
            } else {
                -1
            }
        }
        118 => {
            if ((nm == "rt_b_vec_ref") ||
                (nm == "rt_b_vec_make") ||
                (nm == "rt_b_vecx_append") ||
                (nm == "rt_b_vecx_push") ||
                (nm == "rt_b_vecx_take") ||
                (nm == "rt_b_vecx_drop")) {
                2
            } else if ((nm == "rt_b_vec_set") || (nm == "rt_b_vecx_sub")) {
                3
            } else if ((nm == "rt_b_vecp") || (nm == "rt_b_vec_len") || (nm == "rt_b_vecx_tail")) {
                1
            } else {
                -1
            }
        }
        119 => {
            if (nm == "rt_b_write_stdout") {
                1
            } else if ((nm == "rt_b_write_file") || (nm == "rt_b_write_elf_raw")) {
                2
            } else {
                -1
            }
        }
        120 => {
            if (nm == "rt_b_xa_try") {
                1
            } else if (nm == "rt_b_xa_jit_call") {
                3
            } else {
                -1
            }
        }
        _ => {
            -1
        }
    }
}

/// Exact SysV GPR arity (`0..6`, or `-1` if unknown) for Tier A `rt_ffi_*` helpers (matches `src/xa_air_rt_pal_ffi.aln`
/// and `src/xa_comp_mac.aln`; `rt_ffi_box_f64` takes its `f64` argument in `xmm0`, so its GPR arity is 0).
// local
fn xav_amir_rt_arity_ffi(nm: String) -> i64 {
    if (nm.len() < 9) {
        -1
    } else {
        match al_at(nm, 7) {
            97 => {
                if (nm == "rt_ffi_alloc_buf") {
                    1
                } else {
                    -1
                }
            }
            98 => {
                if (nm == "rt_ffi_box_f64") {
                    0
                } else if ((nm == "rt_ffi_bool_to_val") || (nm == "rt_ffi_bmi2_probe")) {
                    1
                } else {
                    -1
                }
            }
            99 => {
                if ((nm == "rt_ffi_cleanup_pop_one") || (nm == "rt_ffi_clear_last_err")) {
                    0
                } else if ((nm == "rt_ffi_cleanup_unwind") || (nm == "rt_ffi_cstr_to_val")) {
                    1
                } else if (nm == "rt_ffi_copy_at") {
                    5
                } else {
                    -1
                }
            }
            101 => {
                if (nm == "rt_ffi_ext_bytes_wrap") {
                    1
                } else {
                    -1
                }
            }
            102 => {
                if (nm == "rt_ffi_free_buf") {
                    2
                } else if ((nm == "rt_ffi_f64_dot_norm_ptr") ||
                    (nm == "rt_ffi_f64_dot_ptr") ||
                    (nm == "rt_ffi_f64_dot_ptr_u") ||
                    (nm == "rt_ffi_find_json_special")) {
                    3
                } else {
                    -1
                }
            }
            104 => {
                if ((nm == "rt_ffi_handle_new") ||
                    (nm == "rt_ffi_handle_get") ||
                    (nm == "rt_ffi_handle_take") ||
                    (nm == "rt_ffi_handle_poison") ||
                    (nm == "rt_ffi_handle_free") ||
                    (nm == "rt_ffi_handle_valid_p")) {
                    1
                } else if ((nm == "rt_ffi_handle_set") || (nm == "rt_ffi_handle_put")) {
                    2
                } else {
                    -1
                }
            }
            105 => {
                if (nm == "rt_ffi_i64_to_val") {
                    1
                } else {
                    -1
                }
            }
            108 => {
                if ((nm == "rt_ffi_leb128_dec_bmi2") || (nm == "rt_ffi_leb128_enc_bmi2")) {
                    5
                } else {
                    -1
                }
            }
            109 => {
                if ((nm == "rt_ffi_memcpy") || (nm == "rt_ffi_memset")) {
                    3
                } else if (nm == "rt_ffi_memeq") {
                    5
                } else {
                    -1
                }
            }
            110 => {
                if (nm == "rt_ffi_null_ptr") {
                    0
                } else {
                    -1
                }
            }
            112 => {
                if (nm == "rt_ffi_ptr_null_p") {
                    1
                } else if (nm == "rt_ffi_ptr_add") {
                    2
                } else if ((nm == "rt_ffi_parse_f64_to") || (nm == "rt_ffi_parse_i64_to")) {
                    5
                } else {
                    -1
                }
            }
            114 => {
                if ((nm == "rt_ffi_read_bytes") ||
                    (nm == "rt_ffi_read_cstr") ||
                    (nm == "rt_ffi_read_f32") ||
                    (nm == "rt_ffi_read_f64") ||
                    (nm == "rt_ffi_read_f64_vec") ||
                    (nm == "rt_ffi_read_i32") ||
                    (nm == "rt_ffi_read_i64") ||
                    (nm == "rt_ffi_read_i64_fx") ||
                    (nm == "rt_ffi_read_i64_vec") ||
                    (nm == "rt_ffi_read_str") ||
                    (nm == "rt_ffi_read_u32") ||
                    (nm == "rt_ffi_read_u32_be") ||
                    (nm == "rt_ffi_read_u64_be") ||
                    (nm == "rt_ffi_read_u8")) {
                    2
                } else if (nm == "rt_ffi_read_f64_vec_into") {
                    3
                } else if ((nm == "rt_ffi_read_leb128_to") ||
                    (nm == "rt_ffi_read_zigzag_array") ||
                    (nm == "rt_ffi_read_zigzag_to")) {
                    5
                } else {
                    -1
                }
            }
            115 => {
                if (nm == "rt_ffi_state_get") {
                    0
                } else if ((nm == "rt_ffi_secret_alloc") ||
                    (nm == "rt_ffi_set_last_err_val") ||
                    (nm == "rt_ffi_state_set")) {
                    1
                } else if (nm == "rt_ffi_set_last_err") {
                    2
                } else if ((nm == "rt_ffi_skip_json_ws") || (nm == "rt_ffi_span_eq")) {
                    3
                } else if (nm == "rt_ffi_scan_copy_json_str") {
                    6
                } else {
                    -1
                }
            }
            117 => {
                if (nm == "rt_ffi_u64_to_val") {
                    1
                } else {
                    -1
                }
            }
            118 => {
                if ((nm == "rt_ffi_val_to_bool") ||
                    (nm == "rt_ffi_val_to_cstr_buf") ||
                    (nm == "rt_ffi_val_to_f32") ||
                    (nm == "rt_ffi_val_to_f64") ||
                    (nm == "rt_ffi_val_to_i32") ||
                    (nm == "rt_ffi_val_to_i64") ||
                    (nm == "rt_ffi_val_to_u32") ||
                    (nm == "rt_ffi_val_to_u64")) {
                    1
                } else {
                    -1
                }
            }
            119 => {
                if ((nm == "rt_ffi_write_bytes") ||
                    (nm == "rt_ffi_write_f32") ||
                    (nm == "rt_ffi_write_f64") ||
                    (nm == "rt_ffi_write_f64_vec") ||
                    (nm == "rt_ffi_write_i32") ||
                    (nm == "rt_ffi_write_i64") ||
                    (nm == "rt_ffi_write_i64_vec") ||
                    (nm == "rt_ffi_write_u32_be") ||
                    (nm == "rt_ffi_write_u64_be") ||
                    (nm == "rt_ffi_write_u8")) {
                    3
                } else if ((nm == "rt_ffi_write_i64_dec") ||
                    (nm == "rt_ffi_write_leb128") ||
                    (nm == "rt_ffi_write_zigzag")) {
                    4
                } else if ((nm == "rt_ffi_write_zigzag_array") || (nm == "rt_ffi_write_zigzag_from")) {
                    5
                } else {
                    -1
                }
            }
            122 => {
                if (nm == "rt_ffi_zeroize") {
                    2
                } else {
                    -1
                }
            }
            _ => {
                -1
            }
        }
    }
}

/// Public ACR entrypoints emitted by the ACR pass and their exact SysV GPR arities (`0..6`).
/// Return -1 for everything else, including raw reactor, dirty worker, and UDP buffer helpers.
// local
fn xav_amir_rt_arity_acr(nm: String) -> i64 {
    if (nm.len() < 9) {
        -1
    } else if al_truthy(&(string_eq_at(nm, 7, "io_"))) {
        if ((nm == "rt_acr_io_read_line") || (nm == "rt_acr_io_sys_getcwd")) {
            0
        } else if ((nm == "rt_acr_io_proc_read_line") ||
            (nm == "rt_acr_io_proc_spawn") ||
            (nm == "rt_acr_io_proc_wait") ||
            (nm == "rt_acr_io_read_file") ||
            (nm == "rt_acr_io_sys_lstat") ||
            (nm == "rt_acr_io_sys_mkdir") ||
            (nm == "rt_acr_io_sys_readdir") ||
            (nm == "rt_acr_io_sys_readlink") ||
            (nm == "rt_acr_io_sys_stat") ||
            (nm == "rt_acr_io_sys_unlink") ||
            (nm == "rt_acr_io_fd_fdatasync") ||
            (nm == "rt_acr_io_fd_fsync_dir")) {
            1
        } else if ((nm == "rt_acr_io_append_file") ||
            (nm == "rt_acr_io_proc_write") ||
            (nm == "rt_acr_io_sys_exec") ||
            (nm == "rt_acr_io_sys_rename") ||
            (nm == "rt_acr_io_write_file") ||
            (nm == "rt_acr_io_fd_flock")) {
            2
        } else if ((nm == "rt_acr_io_bytes_write_file") || (nm == "rt_acr_io_shm_ring_call")) {
            3
        } else {
            -1
        }
    } else if al_truthy(&(string_eq_at(nm, 7, "tcp"))) {
        if ((nm == "rt_acr_tcp_close") ||
            (nm == "rt_acr_tcp_listen") ||
            (nm == "rt_acr_tcp_listen_reuseport") ||
            (nm == "rt_acr_tcp6_listen") ||
            (nm == "rt_acr_tcp6_listen_reuseport")) {
            1
        } else if (nm == "rt_acr_tcp_accept") {
            2
        } else if ((nm == "rt_acr_tcp_connect") ||
            (nm == "rt_acr_tcp6_connect") ||
            (nm == "rt_acr_tcp_read") ||
            (nm == "rt_acr_tcp_sendfile") ||
            (nm == "rt_acr_tcp_write")) {
            3
        } else if (nm == "rt_acr_tcp_owner_cas") {
            4
        } else {
            -1
        }
    } else if al_truthy(&(string_eq_at(nm, 7, "udp_"))) {
        if (nm == "rt_acr_udp_close") {
            1
        } else if ((nm == "rt_acr_udp_bind") || (nm == "rt_acr_udp_set_gro")) {
            2
        } else if ((nm == "rt_acr_udp_recv_from") || (nm == "rt_acr_udp_recv_gro")) {
            3
        } else if (nm == "rt_acr_udp_recv_batch") {
            4
        } else if ((nm == "rt_acr_udp_send_batch") || (nm == "rt_acr_udp_send_to")) {
            5
        } else if (nm == "rt_acr_udp_send_gso") {
            6
        } else {
            -1
        }
    } else if al_truthy(&(string_eq_at(nm, 7, "unix_"))) {
        if ((nm == "rt_acr_unix_accept") ||
            (nm == "rt_acr_unix_close") ||
            (nm == "rt_acr_unix_connect") ||
            (nm == "rt_acr_unix_listen") ||
            (nm == "rt_acr_unix_read_line")) {
            1
        } else if (nm == "rt_acr_unix_write") {
            2
        } else if ((nm == "rt_acr_unix_read_line_bounded") || (nm == "rt_acr_unix_write_bounded")) {
            3
        } else {
            -1
        }
    } else if ((nm == "rt_acr_make_ref") ||
        (nm == "rt_acr_poll") ||
        (nm == "rt_acr_recv") ||
        (nm == "rt_acr_self") ||
        (nm == "rt_acr_sys_time_ns") ||
        (nm == "rt_acr_sys_wall_seconds")) {
        0
    } else if ((nm == "rt_acr_demonitor") ||
        (nm == "rt_acr_force") ||
        (nm == "rt_acr_future") ||
        (nm == "rt_acr_recv_deadline") ||
        (nm == "rt_acr_link") ||
        (nm == "rt_acr_monitor") ||
        (nm == "rt_acr_monotonic_ns") ||
        (nm == "rt_acr_par_run") ||
        (nm == "rt_acr_pid_alive") ||
        (nm == "rt_acr_recv_f64_vec") ||
        (nm == "rt_acr_recv_i64_vec") ||
        (nm == "rt_acr_recv_mbox_raw") ||
        (nm == "rt_acr_recv_timeout") ||
        (nm == "rt_acr_trap_exit") ||
        (nm == "rt_acr_unlink")) {
        1
    } else if ((nm == "rt_acr_exit_signal") ||
        (nm == "rt_acr_node_listen") ||
        (nm == "rt_acr_pmap") ||
        (nm == "rt_acr_pmap_vec") ||
        (nm == "rt_acr_send") ||
        (nm == "rt_acr_send_move") ||
        (nm == "rt_acr_spawn")) {
        2
    } else if (nm == "rt_acr_node_connect") {
        3
    } else if (nm == "rt_acr_pfold") {
        4
    } else {
        -1
    }
}

/// Return the fixed SysV argument count (`0..6`) for an `rt_*` target (using exact arity tables to avoid
/// false positives on dead scratch registers left by `h.catch.enter` or prior operations).
// local
fn xav_amir_rt_arity(tgt: String) -> i64 {
    if al_truthy(&(xav_trap_label_p(tgt))) {
        0
    } else if ((tgt.len() >= 6) && al_truthy(&(string_eq_at(tgt, 0, "rt_b_")))) {
        let c5 = al_at(tgt, 5);
        let ar = (if (c5 < 108) { xav_amir_rt_arity_b_lo(tgt, c5) } else { xav_amir_rt_arity_b_hi(tgt, c5) });
        if (ar >= 0) {
            ar
        } else {
            6
        }
    } else if ((tgt.len() >= 9) && al_truthy(&(string_eq_at(tgt, 0, "rt_ffi_")))) {
        let ar = xav_amir_rt_arity_ffi(tgt);
        if (ar >= 0) {
            ar
        } else {
            6
        }
    } else if ((tgt.len() >= 9) && al_truthy(&(string_eq_at(tgt, 0, "rt_acr_")))) {
        let ar = xav_amir_rt_arity_acr(tgt);
        if (ar >= 0) {
            ar
        } else {
            6
        }
    } else if ((tgt.len() >= 14) && al_truthy(&(string_eq_at(tgt, 0, "rt_ext_bytes_")))) {
        let ar = xav_amir_rt_arity_ext_bytes(tgt);
        if (ar >= 0) {
            ar
        } else {
            6
        }
    } else if ((tgt.len() >= 14) && al_truthy(&(string_eq_at(tgt, 0, "rt_mut_bytes_")))) {
        let ar = xav_amir_rt_arity_mut_bytes(tgt);
        if (ar >= 0) {
            ar
        } else {
            6
        }
    } else if ((tgt.len() >= 9) && al_truthy(&(string_eq_at(tgt, 0, "rt_fbip_")))) {
        if ((tgt.len() >= 13) && al_truthy(&(string_eq_at(tgt, 8, "ffi_")))) {
            let ar = xav_amir_rt_arity_ffi(concat("rt_", (&tgt[8..tgt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)));
            if (ar >= 0) {
                ar
            } else {
                6
            }
        } else {
            let bn = concat("rt_b_", (&tgt[8..tgt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let c5 = al_at(bn, 5);
            let ar = (if (c5 < 108) { xav_amir_rt_arity_b_lo(bn, c5) } else { xav_amir_rt_arity_b_hi(bn, c5) });
            if (ar >= 0) {
                ar
            } else {
                6
            }
        }
    } else if ((tgt == "rt_arena_enter") ||
        (tgt == "rt_arena_exit_mv") ||
        (tgt == "rt_f64_box") ||
        (tgt == "rt_f64_box_slow") ||
        (tgt == "rt_f64_to_str_raw") ||
        (tgt == "rt_sandbox_tick") ||
        (tgt == "rt_freeze_const_globals") ||
        (tgt == "rt_gc_entry") ||
        (tgt == "rt_x64_wr_slow") ||
        (tgt == "rt_prim_oob") ||
        (tgt == "rt_prim_oob_val") ||
        (tgt == "rt_fma_soft_f64") ||
        (tgt == "rt_fma_soft_f32") ||
        (tgt == "rt_fmsub_soft_f64") ||
        (tgt == "rt_fmsub_soft_f32") ||
        (tgt == "rt_soft_f64_floor") ||
        (tgt == "rt_soft_f64_ceil") ||
        (tgt == "rt_soft_f64_trunc") ||
        (tgt == "rt_f32_to_f16")) {
        0
    } else if ((tgt == "rt_alloc") ||
        (tgt == "rt_alloc_slow") ||
        (tgt == "rt_arena_exit") ||
        (tgt == "rt_unwind_return") ||
        (tgt == "rt_bad_ret") ||
        (tgt == "rt_fatal_str") ||
        (tgt == "rt_w1d_in_nursery") ||
        (tgt == "rt_w1d_vec_writable") ||
        (tgt == "rt_w1d_strbuf_writable") ||
        (tgt == "rt_w1d_hash_seed") ||
        (tgt == "rt_w1d_u64_to_val") ||
        (tgt == "rt_w1d_i64_to_val") ||
        (tgt == "rt_w1d_val_to_low_u64") ||
        (tgt == "rt_f64_unbox") ||
        (tgt == "rt_f64_from_i64_u") ||
        (tgt == "rt_i64_to_val") ||
        (tgt == "rt_u64_to_val") ||
        (tgt == "rt_val_to_i64") ||
        (tgt == "rt_val_to_raw_i64") ||
        (tgt == "rt_neg") ||
        (tgt == "rt_f16_to_f32") ||
        (tgt == "rt_fma_soft_v2f64") ||
        (tgt == "rt_fma_soft_v4f32") ||
        (tgt == "rt_f16_narrow_v") ||
        (tgt == "rt_fbip_reverse") ||
        (tgt == "rt_sb_longjmp") ||
        (tgt == "rt_aead_hw_probe") ||
        (tgt == "rt_aead_aes128_ecb_hw") ||
        (tgt == "rt_aead_aes_ecb_hw") ||
        (tgt == "rt_aead_aes128_cbcmac_hw") ||
        (tgt == "rt_aead_aes128_ctr_hw") ||
        (tgt == "rt_aead_aes128_gcm_hw") ||
        (tgt == "rt_aead_aes256_gcm_hw") ||
        (tgt == "rt_aead_chacha20_avx2")) {
        1
    } else if ((tgt == "rt_add2") ||
        (tgt == "rt_add2_fold") ||
        (tgt == "rt_sub2") ||
        (tgt == "rt_sub2_fold") ||
        (tgt == "rt_mul2") ||
        (tgt == "rt_mul2_fold") ||
        (tgt == "rt_div2") ||
        (tgt == "rt_mod2") ||
        (tgt == "rt_cmp") ||
        (tgt == "rt_cmp_i") ||
        (tgt == "rt_equal_bool") ||
        (tgt == "rt_str_append2") ||
        (tgt == "rt_rem_slot") ||
        (tgt == "rt_f64_both") ||
        (tgt == "rt_arena_unwind_to_depth") ||
        (tgt == "rt_f16_widen_v") ||
        (tgt == "rt_cstr_to_num") ||
        (tgt == "rt_vref_f64s") ||
        (tgt == "rt_vref_i64s") ||
        (tgt == "rt_fbip_f64_beam_pop")) {
        2
    } else if ((tgt == "rt_slice_chk") ||
        (tgt == "rt_str_range_to_str") ||
        (tgt == "rt_str_range_to_sym") ||
        (tgt == "rt_crc32c_hw") ||
        (tgt == "rt_sha256_blocks_shani") ||
        (tgt == "rt_sha1_blocks_shani")) {
        3
    } else if ((tgt == "rt_map_get_str_range") || (tgt == "rt_str_range_eq") || (tgt == "rt_clone_thread")) {
        4
    } else {
        6
    }
}

/// Check indirect `call-r` / `jmp-r` target register `treg` for frame-pointer, TC-pointer or call-clobbered dead targets
/// (local code labels in `treg` are already rejected by xav-amir-step-call / xav-amir-step-ctl).
// local
fn xav_amir_check_ind_tgt(treg: i64, fpm: XaiFpMap, dm: i64, fn_name: String, idx: i64) -> String {
    if (al_truthy(&(xav_fpm_bare_p(fpm))) && (dm == 0)) {
        ""
    } else if fpm.contains_key(al_wrap((treg + 16))) {
        concat(fn_name, "@", idx.to_string(), ": forbidden indirect transfer to thread-context pointer in ", xav_reg_name(treg))
    } else if fpm.contains_key(treg) {
        concat(fn_name, "@", idx.to_string(), ": forbidden indirect transfer to frame pointer in ", xav_reg_name(treg))
    } else if (!((dm & xav_bitm(treg)) == 0)) {
        concat(fn_name, "@", idx.to_string(), ": forbidden indirect transfer to call-clobbered register ", xav_reg_name(treg))
    } else {
        ""
    }
}

/// Proven `count - 1` bound of the staged-array count register `r` is positive (the base register may be read),
/// from the separate unsigned upper bounds `(ubnds, um)` of `st`.
// local
fn xav_amir_staged_cnt_pos_p(st: XaiAmirSt, r: i64) -> bool {
    ((!((al_at(st, 12) & xav_bitm(r)) == 0)) && ((al_at(st, 11)).get(r) > 1))
}

/// Live-on-entry GPR mask of a direct user callee `tgt` from the inter-procedural `fn-amasks` table (rt-tbls slot 7):
/// a function of the dump has its computed mask, any other callee (another unit, never verified here) every GPR but
/// rsp/rbp/r12/r13 (53199, fail closed).
// local
fn xav_amir_user_callee_mask(tgt: Val, rt_tbls: Val) -> i64 {
    let amap = xav_rt_tbl(rt_tbls, 7, None);
    if ((!amap.is_none()) && amap.contains_key(tgt)) {
        amap.get(tgt)
    } else {
        53199
    }
}

/// Required stack-scratch byte span in `rdi` for the raw-pointer vector software helpers (48 for FMA, 32 for f16
/// narrow, 16 for f16 widen), or 0 for every other routine.
pub fn xav_amir_vec_scratch_size(tgt: Val) -> i64 {
    if (!stringp(tgt)) {
        0
    } else if ((tgt == "rt_fma_soft_v2f64") || (tgt == "rt_fma_soft_v4f32")) {
        48
    } else if (tgt == "rt_f16_narrow_v") {
        32
    } else if (tgt == "rt_f16_widen_v") {
        16
    } else {
        0
    }
}

/// True when every 8-byte aligned frame slot covering `[slot, hi)` is already tagged raw (`t` or `'adr`) in `rslots`,
/// preventing an in-place float/f16 read or write from touching uninitialized/tagged/`'fx`/`'nfx`/`'clob` slots.
// local
fn xav_amir_vec_out_raw_ok_p(rslots: XaiRslotsMap, slot: i64, hi: i64) -> bool {
    if (slot >= hi) {
        true
    } else if al_truthy(&({
        let v = xav_rs_get(rslots, slot);
        (al_eq(v, true) || al_eq(v, sym("adr")))
    })) {
        xav_amir_vec_out_raw_ok_p(rslots, al_wrap((slot + 8)), hi)
    } else {
        None
    }
}

/// True when some 8-byte aligned frame slot covering `[slot, hi)` is an R2-03 `'adr` address spill in `rslots`
/// (`all` nil), or when every such slot is one (`all` t).
// local
fn xav_amir_vec_adr_p(rslots: XaiRslotsMap, slot: i64, hi: i64, all: bool) -> bool {
    if (slot >= hi) {
        all
    } else if al_eq(al_eq(xav_rs_get(rslots, slot), sym("adr")), (!al_truthy(&(all)))) {
        (!al_truthy(&(all)))
    } else {
        xav_amir_vec_adr_p(rslots, al_wrap((slot + 8)), hi, all)
    }
}

/// Verify the raw-pointer stack-scratch buffer in `rdi` (and `rsi` provenance for `rt_f16_widen_v`) before calling
/// `rt_fma_soft_v2f64`, `rt_fma_soft_v4f32`, `rt_f16_narrow_v`, or `rt_f16_widen_v`: `rdi` must be a proven
/// known-offset frame pointer with `[buf, buf+sz)` inside the allocated stack, disjoint from the protected frame
/// header, saved callee-saved slots, GC-root slots, and `'clob` spills. The helper reads all `sz` bytes and writes the
/// first 16 in place, like an XMM load and store, so every footprint word must already be raw in `rslots` (`t` or
/// `'adr`: never uninitialized, tagged or fixnum), and an `'adr` word anywhere in it needs `'adr` output words (R2-03).
pub fn xav_amir_vec_scratch_err(st: XaiAmirSt, sz: i64, tgt: String, fn_name: String, idx: i64) -> String {
    let rsp = al_at(st, 0);
    let nslots = al_at(st, 1);
    let flags = al_at(st, 2);
    let rslots = al_at(st, 6);
    let soffs = al_at(st, 7);
    let fpm = al_at(st, 10);
    let cd = al_at(st, 13);
    let dm = xav_cd_dead(cd);
    let framed = xav_flag_pm(flags, 1);
    let has_pushi = xav_flag_pm(flags, 2);
    let rbp_saved = xav_flag_pm(flags, 4);
    let nhi = (if (xav_hi(flags) > nslots) { xav_hi(flags) } else { nslots });
    let gc_hi = al_wrap((-8 * al_wrap((nhi + 1))));
    let be = xav_fp_base_ea(7, rsp, framed, fpm);
    let e7 = xav_amir_check_arg_reg(7, fpm, dm, tgt, 7, -1, -1, fn_name, idx);
    let e6 = if (tgt == "rt_f16_widen_v") {
        xav_amir_check_arg_reg(6, fpm, dm, tgt, -1, -1, -1, fn_name, idx)
    } else {
        ""
    };
    if (!(e7 == "")) {
        e7
    } else if (!(e6 == "")) {
        e6
    } else if (!numberp(be)) {
        concat(fn_name, "@", idx.to_string(), ": vector scratch buffer in rdi is not a known-offset frame pointer for ", tgt)
    } else if (be < rsp) {
        concat(fn_name, "@", idx.to_string(), ": vector scratch buffer in rdi below allocated stack rsp for ", tgt)
    } else if (!al_truthy(&(framed))) {
        let end_ea = al_wrap((be + sz));
        if (end_ea > (if al_truthy(&(rbp_saved)) { -8 } else { 0 })) {
            concat(fn_name, "@", idx.to_string(), ": unframed vector scratch buffer overlaps saved rbp/caller frame for ", tgt)
        } else if ((!soffs.is_none()) && al_truthy(&(xav_amir_soffs_overlap_p(soffs, be, end_ea)))) {
            concat(fn_name, "@", idx.to_string(), ": vector scratch buffer overlaps saved callee-saved register slot for ", tgt)
        } else {
            ""
        }
    } else {
        let rbp_off = al_wrap((be + 8));
        let rbp_end = al_wrap((rbp_off + sz));
        if (rbp_end > -8) {
            concat(fn_name, "@", idx.to_string(), ": vector scratch buffer [rbp", rbp_off.to_string(), "..", rbp_end.to_string(), ") overlaps protected frame header for ", tgt)
        } else if al_truthy(&(xav_amir_soffs_overlap_p(soffs, rbp_off, rbp_end))) {
            concat(fn_name, "@", idx.to_string(), ": vector scratch buffer [rbp", rbp_off.to_string(), "..", rbp_end.to_string(), ") overlaps saved callee-saved register slot for ", tgt)
        } else if (al_truthy(&(has_pushi)) && (nhi > 0) && (rbp_off < -8) && (rbp_end > gc_hi)) {
            concat(fn_name, "@", idx.to_string(), ": vector scratch buffer [rbp", rbp_off.to_string(), "..", rbp_end.to_string(), ") overlaps GC-root slots for ", tgt)
        } else if ((!((cd & 1048576) == 0)) && al_truthy(&(xav_amir_clob_range_p(rslots, rbp_off, sz)))) {
            concat(fn_name, "@", idx.to_string(), ": vector scratch buffer [rbp", rbp_off.to_string(), "..", rbp_end.to_string(), ") overlaps call-clobbered spill slot for ", tgt)
        } else if (!(al_truthy(&(xav_amir_vec_out_raw_ok_p(rslots, (rbp_off & -8), rbp_end))))) {
            concat(fn_name, "@", idx.to_string(), ": vector scratch footprint [rbp", rbp_off.to_string(), "..", rbp_end.to_string(), ") is not pre-initialized raw scratch for ", tgt)
        } else if (al_truthy(&(xav_amir_vec_adr_p(rslots, (rbp_off & -8), rbp_end, None))) &&
            (!(al_truthy(&(xav_amir_vec_adr_p(rslots, (rbp_off & -8), al_wrap((rbp_off + 16)), true)))))) {
            concat(fn_name, "@", idx.to_string(), ": vector scratch reads an address spill into unmarked raw output for ", tgt)
        } else {
            ""
        }
    }
}

/// Count of leading SysV argument registers (`rdi`, `rsi`, `rdx`) that MUST hold tagged Alien values (never `vk == 2`
/// `'raw`, such as a forged tag-2/tag-5 immediate) for runtime routine `tgt`, or 0 when arguments may be raw.
// local
fn xav_amir_rt_val_arg_n(tgt: String) -> i64 {
    if ((tgt == "rt_err_i64_val") ||
        (tgt == "rt_w1d_val_to_low_u64") ||
        (tgt == "rt_neg") ||
        (tgt == "rt_f64_unbox") ||
        (tgt == "rt_f64_from_i64_u") ||
        (tgt == "rt_val_to_i64") ||
        (tgt == "rt_val_to_raw_i64") ||
        (tgt == "rt_fbip_reverse")) {
        1
    } else if ((tgt == "rt_str_append2") ||
        (tgt == "rt_add2") ||
        (tgt == "rt_add2_fold") ||
        (tgt == "rt_sub2") ||
        (tgt == "rt_sub2_fold") ||
        (tgt == "rt_mul2") ||
        (tgt == "rt_mul2_fold") ||
        (tgt == "rt_div2") ||
        (tgt == "rt_mod2") ||
        (tgt == "rt_cmp") ||
        (tgt == "rt_cmp_i") ||
        (tgt == "rt_equal_bool")) {
        2
    } else if ((tgt == "rt_fbip_vec_set") || (tgt == "rt_fbip_map_put")) {
        3
    } else if (!((tgt.len() >= 6) && al_truthy(&(string_eq_at(tgt, 0, "rt_b_"))))) {
        0
    } else {
        match al_at(tgt, 5) {
            97 => {
                if ((tgt == "rt_b_at") || (tgt == "rt_b_assoc")) {
                    2
                } else {
                    0
                }
            }
            99 => {
                if ((tgt == "rt_b_car") ||
                    (tgt == "rt_b_cdr") ||
                    (tgt == "rt_b_cadr") ||
                    (tgt == "rt_b_cddr") ||
                    (tgt == "rt_b_caar") ||
                    (tgt == "rt_b_cdar") ||
                    (tgt == "rt_b_char_code")) {
                    1
                } else if ((tgt == "rt_b_cons") || (tgt == "rt_b_char_code_at")) {
                    2
                } else {
                    0
                }
            }
            101 => {
                if ((tgt == "rt_b_eq") || (tgt == "rt_b_equal")) {
                    2
                } else {
                    0
                }
            }
            102 => {
                if ((tgt == "rt_b_format_sexp") ||
                    (tgt == "rt_b_f64p") ||
                    (tgt == "rt_b_functionp") ||
                    (tgt == "rt_b_f64_to_int") ||
                    (tgt == "rt_b_f64_to_str") ||
                    (tgt == "rt_b_f64_vecp") ||
                    (tgt == "rt_b_f64_vec_len") ||
                    (tgt == "rt_b_f32_vecp") ||
                    (tgt == "rt_b_f32_vec_len")) {
                    1
                } else {
                    0
                }
            }
            103 => {
                if ((tgt == "rt_b_gt") || (tgt == "rt_b_ge")) {
                    2
                } else {
                    0
                }
            }
            105 => {
                if ((tgt == "rt_b_int") ||
                    (tgt == "rt_b_i64_bit_raw") ||
                    (tgt == "rt_b_i64_vecp") ||
                    (tgt == "rt_b_i64_vec_len") ||
                    (tgt == "rt_b_i32_vecp") ||
                    (tgt == "rt_b_i32_vec_len")) {
                    1
                } else {
                    0
                }
            }
            108 => {
                if ((tgt == "rt_b_len") || (tgt == "rt_b_length") || (tgt == "rt_b_list_to_vec")) {
                    1
                } else if ((tgt == "rt_b_lt") || (tgt == "rt_b_le")) {
                    2
                } else {
                    0
                }
            }
            109 => {
                if ((tgt == "rt_b_mapp") ||
                    (tgt == "rt_b_map_len") ||
                    (tgt == "rt_b_map_keys") ||
                    (tgt == "rt_b_map_from_pairs")) {
                    1
                } else if ((tgt == "rt_b_map_get") ||
                    (tgt == "rt_b_map_has") ||
                    (tgt == "rt_b_map_get_raw") ||
                    (tgt == "rt_b_map_has_raw") ||
                    (tgt == "rt_b_map_get_sym_raw") ||
                    (tgt == "rt_b_map_has_sym_raw") ||
                    (tgt == "rt_b_map_del") ||
                    (tgt == "rt_b_map_merge") ||
                    (tgt == "rt_b_member")) {
                    2
                } else if (tgt == "rt_b_map_put") {
                    3
                } else {
                    0
                }
            }
            110 => {
                if ((tgt == "rt_b_null") ||
                    (tgt == "rt_b_not") ||
                    (tgt == "rt_b_numberp") ||
                    (tgt == "rt_b_number_to_string")) {
                    1
                } else if ((tgt == "rt_b_nth") || (tgt == "rt_b_num_eq")) {
                    2
                } else {
                    0
                }
            }
            112 => {
                if ((tgt == "rt_b_pairp") ||
                    (tgt == "rt_b_pidp") ||
                    (tgt == "rt_b_pvecp") ||
                    (tgt == "rt_b_pvec_len")) {
                    1
                } else if ((tgt == "rt_b_pvec_ref") || (tgt == "rt_b_pvec_push")) {
                    2
                } else if (tgt == "rt_b_put") {
                    3
                } else {
                    0
                }
            }
            114 => {
                if (tgt == "rt_b_reverse") {
                    1
                } else {
                    0
                }
            }
            115 => {
                if ((tgt == "rt_b_str") ||
                    (tgt == "rt_b_sym") ||
                    (tgt == "rt_b_symbolp") ||
                    (tgt == "rt_b_stringp") ||
                    (tgt == "rt_b_slicep") ||
                    (tgt == "rt_b_string_length") ||
                    (tgt == "rt_b_slice_len") ||
                    (tgt == "rt_b_string_to_symbol") ||
                    (tgt == "rt_b_symbol_to_string") ||
                    (tgt == "rt_b_string_to_number") ||
                    (tgt == "rt_b_slice_to_string") ||
                    (tgt == "rt_b_slice_to_symbol")) {
                    1
                } else if ((tgt == "rt_b_string_ref") ||
                    (tgt == "rt_b_string_join") ||
                    (tgt == "rt_b_slice_ref") ||
                    (tgt == "rt_b_slice_eq")) {
                    2
                } else if ((tgt == "rt_b_substring") ||
                    (tgt == "rt_b_string_eq_at") ||
                    (tgt == "rt_b_string_find") ||
                    (tgt == "rt_b_slice")) {
                    3
                } else {
                    0
                }
            }
            117 => {
                if ((tgt == "rt_b_u8_vecp") ||
                    (tgt == "rt_b_u8_vec_len") ||
                    (tgt == "rt_b_u64") ||
                    (tgt == "rt_b_u64_to_i64") ||
                    (tgt == "rt_b_u64_not") ||
                    (tgt == "rt_b_u64_bswap")) {
                    1
                } else if ((tgt == "rt_b_u64_add") ||
                    (tgt == "rt_b_u64_sub") ||
                    (tgt == "rt_b_u64_mul") ||
                    (tgt == "rt_b_u64_mulhi") ||
                    (tgt == "rt_b_u64_div") ||
                    (tgt == "rt_b_u64_rem") ||
                    (tgt == "rt_b_u64_add_carry") ||
                    (tgt == "rt_b_u64_sub_borrow") ||
                    (tgt == "rt_b_u64_and") ||
                    (tgt == "rt_b_u64_or") ||
                    (tgt == "rt_b_u64_xor") ||
                    (tgt == "rt_b_u64_shl") ||
                    (tgt == "rt_b_u64_shr") ||
                    (tgt == "rt_b_u64_sar") ||
                    (tgt == "rt_b_u64_rotl") ||
                    (tgt == "rt_b_u64_rotr") ||
                    (tgt == "rt_b_u64_eq") ||
                    (tgt == "rt_b_u64_lt") ||
                    (tgt == "rt_b_u64_le") ||
                    (tgt == "rt_b_u64_gt") ||
                    (tgt == "rt_b_u64_ge")) {
                    2
                } else {
                    0
                }
            }
            118 => {
                if ((tgt == "rt_b_vecp") || (tgt == "rt_b_vec_len")) {
                    1
                } else if ((tgt == "rt_b_vec_ref") || (tgt == "rt_b_vec_make")) {
                    2
                } else if (tgt == "rt_b_vec_set") {
                    3
                } else {
                    0
                }
            }
            _ => {
                0
            }
        }
    }
}

/// Reject raw (`vk == 2`) values passed into guaranteed tagged-`val` SysV argument registers of runtime routine `tgt`.
// local
fn xav_amir_rt_val_arg_err(tgt: String, vk: i64, fn_name: String, idx: i64) -> String {
    let n = xav_amir_rt_val_arg_n(tgt);
    if (n <= 0) {
        ""
    } else if (xav_vk_get(vk, 7) == 2) {
        concat(fn_name, "@", idx.to_string(), ": raw/unboxed value passed in rdi to ", tgt)
    } else if ((n >= 2) && (xav_vk_get(vk, 6) == 2)) {
        concat(fn_name, "@", idx.to_string(), ": raw/unboxed value passed in rsi to ", tgt)
    } else if ((n >= 3) && (xav_vk_get(vk, 2) == 2)) {
        concat(fn_name, "@", idx.to_string(), ": raw/unboxed value passed in rdx to ", tgt)
    } else {
        ""
    }
}

/// Compute non-fpm R2-03 address-provenance bitmask of `st`: fresh allocation pointers (`amask`), untagged heap
/// pointers (`aux >> 32`), and extra address-derived registers (`cd.adr`).
// local
fn xav_amir_transfer_adr_mask(st: XaiAmirSt) -> i64 {
    ((al_at(st, 3) & 65535) | (((al_at(st, 8) >> 32) & 65535) | xav_cd_adr(al_at(st, 13))))
}

/// Lowest GPR bit index set in nonzero 16-bit bitmask `m` starting from `r`.
// local
fn xav_amir_low_bit_reg(m: i64, r: i64) -> i64 {
    if (r >= 16) {
        0
    } else if (!((m & 1) == 0)) {
        r
    } else {
        xav_amir_low_bit_reg((m >> 1), al_wrap((r + 1)))
    }
}

/// Reject any GPR in `mask` carrying R2-03 address provenance (`amask`, `aux.untag`, `cd.adr`) at a transfer to `tgt`.
// local
fn xav_amir_adr_mask_err(mask: i64, adr_m: i64, tgt: Val, fn_name: String, idx: i64) -> String {
    let hit = (mask & adr_m);
    if (hit == 0) {
        ""
    } else {
        concat(fn_name, "@", idx.to_string(), ": address-derived or raw allocation pointer in ", xav_reg_name(xav_amir_low_bit_reg(hit, 0)), " passed to ", (if tgt.is_none() { "<indirect>" } else { tgt.to_string() }))
    }
}

/// Intra-procedural argument provenance check for direct `rt_*` calls/jumps, direct user calls/tail-jumps (against the
/// callee's live-on-entry mask) and indirect `call-r`/`jmp-r`. Enforces TC, local-code-label, exact-label,
/// frame-pointer, call-clobbered-dead and raw-in-val-arg rules (with audited exceptions for `rt_alloc_clo`,
/// `rt_tail_guard`, `rt_call_clo`, variadic staged arrays, and stack-scratch vector soft helpers).
pub fn xav_amir_call_prov_err(op: i64, tgt: Val, st: XaiAmirSt, rt_tbls: Val, fn_name: String, idx: i64) -> String {
    let fpm = al_at(st, 10);
    let dm = xav_cd_dead(al_at(st, 13));
    let clean = (if al_truthy(&(xav_fpm_bare_p(fpm))) { (dm == 0) } else { None });
    if ((op == 59) || (op == 60)) {
        if al_truthy(&(clean)) {
            ""
        } else if (!numberp(tgt)) {
            xav_amir_check_sysv_n(6, fpm, dm, None, -1, -1, -1, fn_name, idx)
        } else {
            let te = xav_amir_check_ind_tgt(tgt, fpm, dm, fn_name, idx);
            if (!(te == "")) {
                te
            } else {
                xav_amir_check_sysv_n(6, fpm, dm, None, -1, tgt, -1, fn_name, idx)
            }
        }
    } else if (!stringp(tgt)) {
        ""
    } else if (!(al_truthy(&(string_eq_at(tgt, 0, "rt_"))))) {
        if al_truthy(&(clean)) {
            ""
        } else {
            xav_amir_check_mask_regs(xav_amir_user_callee_mask(tgt, rt_tbls), 0, fpm, dm, tgt, -1, -1, -1, fn_name, idx)
        }
    } else if (tgt == "rt_arena_unwind_to") {
        concat(fn_name, "@", idx.to_string(), ": forbidden standalone call to rt_arena_unwind_to outside verified catch-arena-unwind block")
    } else if (tgt == "rt_call_clo") {
        let we = xav_amir_staged_window_err(st, 6, 2, tgt, fn_name, idx);
        if (!(we == "")) {
            we
        } else if al_truthy(&(clean)) {
            ""
        } else {
            xav_amir_check_clo_regs(fpm, dm, tgt, (if al_truthy(&(xav_amir_staged_cnt_pos_p(st, 6))) { 2 } else { -1 }), fn_name, idx)
        }
    } else if al_truthy(&(xav_rt_variadic_name_p(tgt))) {
        let we = xav_amir_staged_window_err(st, 7, 6, tgt, fn_name, idx);
        if (!(we == "")) {
            we
        } else if al_truthy(&(clean)) {
            ""
        } else {
            xav_amir_check_sysv_n(2, fpm, dm, tgt, (if al_truthy(&(xav_amir_staged_cnt_pos_p(st, 7))) { 6 } else { -1 }), -1, -1, fn_name, idx)
        }
    } else if (xav_amir_vec_scratch_size(tgt) > 0) {
        xav_amir_vec_scratch_err(st, xav_amir_vec_scratch_size(tgt), tgt, fn_name, idx)
    } else if (tgt == "rt_err_i64_val") {
        let pe = if al_truthy(&(clean)) {
            ""
        } else {
            xav_amir_check_sysv_n(1, fpm, dm, tgt, -1, -1, -1, fn_name, idx)
        };
        if (!(pe == "")) {
            pe
        } else {
            xav_amir_rt_val_arg_err(tgt, al_at(st, 5), fn_name, idx)
        }
    } else if al_truthy(&(xav_trap_label_p(tgt))) {
        ""
    } else if (tgt == "rt_alloc_clo") {
        if al_truthy(&(clean)) {
            ""
        } else {
            xav_amir_check_sysv_n(4, fpm, dm, tgt, -1, 7, -1, fn_name, idx)
        }
    } else if (tgt == "rt_tail_guard") {
        if al_truthy(&(clean)) {
            ""
        } else {
            xav_amir_check_tg_regs(fpm, dm, tgt, fn_name, idx)
        }
    } else if (tgt == "rt_tail_guard_chk") {
        if al_truthy(&(clean)) {
            ""
        } else {
            let e0 = xav_amir_check_arg_reg(0, fpm, dm, tgt, -1, -1, -1, fn_name, idx);
            if (!(e0 == "")) {
                e0
            } else {
                xav_amir_check_arg_reg(11, fpm, dm, tgt, -1, -1, -1, fn_name, idx)
            }
        }
    } else if (tgt == "rt_x64_wr_slow") {
        let pe = if al_truthy(&(clean)) {
            ""
        } else {
            xav_amir_check_arg_reg(10, fpm, dm, tgt, -1, -1, -1, fn_name, idx)
        };
        if (!(pe == "")) {
            pe
        } else if (xav_vk_get(al_at(st, 5), 10) == 0) {
            concat(fn_name, "@", idx.to_string(), ": uninitialized r10 passed to rt_x64_wr_slow")
        } else {
            ""
        }
    } else if (tgt == "rt_call_clo_vec") {
        if al_truthy(&(clean)) {
            ""
        } else {
            xav_amir_check_clo_regs(fpm, dm, tgt, -1, fn_name, idx)
        }
    } else {
        let pe = if al_truthy(&(clean)) {
            ""
        } else {
            xav_amir_check_sysv_n(xav_amir_rt_arity(tgt), fpm, dm, tgt, -1, -1, -1, fn_name, idx)
        };
        if (!(pe == "")) {
            pe
        } else {
            xav_amir_rt_val_arg_err(tgt, al_at(st, 5), fn_name, idx)
        }
    }
}

/// Check return registers at `ret` (`op 21`) so a callee cannot launder TC, frame, code-label or dead call-clobbered
/// provenance back to its caller in `rax` (non-`$f64`) or in the multi-value registers published in state slot 13.
pub fn xav_amir_ret_prov_err(st: XaiAmirSt, fn_name: String, idx: i64) -> String {
    let fpm = al_at(st, 10);
    let cd = al_at(st, 13);
    let dm = xav_cd_dead(cd);
    if (al_truthy(&(xav_fpm_bare_p(fpm))) && (cd == 0)) {
        ""
    } else {
        let mvraw = xav_cd_mv(cd);
        let mvk = (mvraw & 7);
        let e0 = if al_truthy(&(xav_str_ends_with_p(fn_name, "$f64"))) {
            ""
        } else {
            xav_amir_check_arg_reg(0, fpm, dm, "<return>", -1, -1, -1, fn_name, idx)
        };
        if (!(e0 == "")) {
            e0
        } else if (!((mvraw & 8) == 0)) {
            concat(fn_name, "@", idx.to_string(), ": call-clobbered register returned via published MV return")
        } else if (mvk < 2) {
            ""
        } else {
            xav_amir_check_mask_regs(xav_amir_mv_need_mask(mvk), 0, fpm, dm, "<mv-return>", -1, -1, -1, fn_name, idx)
        }
    }
}

/// GPR mask of the extra multi-value return registers a published count `k` makes the caller read: rdx for 2, rdx/rcx
/// for 3, rdx/rcx/r8 for 4 or more (the remaining values live in the GC-scanned mv-roots).
pub fn xav_amir_mv_need_mask(k: i64) -> i64 {
    if (k >= 4) {
        262
    } else if (k == 3) {
        6
    } else if (k == 2) {
        4
    } else {
        0
    }
}

/// True when `ins` is `bsf`/`bsr d, s` (78 / 139) whose source `s` is proven nonzero in `fpm[42]`, so the instruction
/// unconditionally writes all 64 bits of `d` and never observes the prior value of `d`.
pub fn xav_amir_bsx_nz_p(ins: Vec<Val>, fpm: XaiFpMap) -> bool {
    let op = head(ins);
    (((op == 78) || (op == 139)) && (!((xav_fpm_nz(fpm) & xav_bitm(xav_i2(ins))) == 0)))
}

/// Advance must-nonzero GPR bitmask `fpm[42]` across one non-call instruction `ins`, reading old mask from `fpm` and
/// writing onto `fpm-out` with zero map mutations when the mask is absent and unchanged.
pub fn xav_amir_nz_step(ins: Vec<Val>, prev_ins: Val, op: i64, wmask: i64, fpm: XaiFpMap, fpm_out: XaiFpMap) -> XaiFpMap {
    let nz0 = xav_fpm_nz(fpm);
    if (nz0 == 0) {
        if al_eq(fpm_out, fpm) {
            fpm_out
        } else {
            xav_fpm_nz_put(fpm_out, 0)
        }
    } else if (op == 1) {
        let d = xav_i1(ins);
        let s = xav_i2(ins);
        let db = xav_bitm(d);
        let clr = (nz0 & ((db ^ 65535) & 65535));
        let nz1 = (if ((nz0 & xav_bitm(s)) == 0) { clr } else { (clr | db) });
        if (al_eq(fpm_out, fpm) && (nz1 == nz0)) {
            fpm_out
        } else {
            xav_fpm_nz_put(fpm_out, nz1)
        }
    } else if ((op == 76) && (!(al_truthy(&(xav_amir_bsx_cmove_p(ins, prev_ins)))))) {
        let d = xav_i2(ins);
        let s = xav_i3(ins);
        let db = xav_bitm(d);
        let both = ((!((nz0 & db) == 0)) && (!((nz0 & xav_bitm(s)) == 0)));
        let nz1 = (if al_truthy(&(both)) { nz0 } else { (nz0 & ((db ^ 65535) & 65535)) });
        if (al_eq(fpm_out, fpm) && (nz1 == nz0)) {
            fpm_out
        } else {
            xav_fpm_nz_put(fpm_out, nz1)
        }
    } else if (wmask == 0) {
        if al_eq(fpm_out, fpm) {
            fpm_out
        } else {
            xav_fpm_nz_put(fpm_out, nz0)
        }
    } else {
        let nz1 = (nz0 & ((wmask ^ 65535) & 65535));
        if (al_eq(fpm_out, fpm) && (nz1 == nz0)) {
            fpm_out
        } else {
            xav_fpm_nz_put(fpm_out, nz1)
        }
    }
}

/// Preserve only `keep-m` bits of must-nonzero GPR bitmask `fpm[42]` across a call.
pub fn xav_amir_nz_step_call(keep_m: i64, fpm_in: XaiFpMap, fpm_out: XaiFpMap) -> XaiFpMap {
    let nz1 = (xav_fpm_nz(fpm_in) & keep_m);
    if (al_eq(fpm_out, fpm_in) && (nz1 == xav_fpm_nz(fpm_in))) {
        fpm_out
    } else {
        xav_fpm_nz_put(fpm_out, nz1)
    }
}

/// Identify a ZF-setting instruction before jcc `i0` in `[s, ...)` that proves register `r` nonzero on its `ZF=0` edge;
/// returns `(values r pol copies-p)` where `pol` is `"e"` or `"ne"` and `copies-p` is true when prior copies share `r != 0`.
// local
fn xav_nz_guard_shape(imap: XaiInstVec, s: i64, i0: i64) -> (i64, String, bool) {
    let cc0 = nth(1, al_at(imap, i0));
    if (!((cc0 == "e") || (cc0 == "ne"))) {
        (-1, "", None)
    } else {
        let k = xav_zero_guard_skip_xmm(imap, s, al_wrap((i0 - 1)));
        if (k < s) {
            (-1, "", None)
        } else {
            let ins1 = al_at(imap, k);
            let op1 = head(ins1);
            if ((op1 == 28) && al_truthy(&(xav_reg_ok_p(xav_i1(ins1)))) && (xav_i1(ins1) == xav_i2(ins1))) {
                (xav_i1(ins1), cc0, true)
            } else if ((op1 == 10) && al_truthy(&(xav_reg_ok_p(xav_i1(ins1)))) && (xav_i2(ins1) == 0)) {
                (xav_i1(ins1), cc0, true)
            } else if (((op1 == 23) || (op1 == 24) || (op1 == 25) || (op1 == 26) || (op1 == 27)) &&
                al_truthy(&(xav_reg_ok_p(xav_i1(ins1)))) &&
                al_truthy(&(xav_reg_ok_p(xav_i2(ins1))))) {
                (xav_i1(ins1), cc0, None)
            } else if (((op1 == 11) || (op1 == 12) || (op1 == 31) || (op1 == 32) || (op1 == 33)) &&
                al_truthy(&(xav_reg_ok_p(xav_i1(ins1)))) &&
                numberp(xav_i2(ins1)) &&
                (!f64p(xav_i2(ins1))) &&
                al_truthy(&(xav_i32_ok_p(xav_i2(ins1))))) {
                (xav_i1(ins1), cc0, None)
            } else if (((op1 == 34) || (op1 == 35) || (op1 == 36)) &&
                al_truthy(&(xav_reg_ok_p(xav_i1(ins1)))) &&
                al_truthy(&(fixnump(xav_i2(ins1)))) &&
                (!((xav_i2(ins1) & 63) == 0))) {
                (xav_i1(ins1), cc0, None)
            } else {
                (-1, "", None)
            }
        }
    }
}

/// Target block and GPR bitmask `(values blk mask)` proven nonzero on the `ZF=0` edge leaving block `[s, e)`, or
/// `(values -1 0)` when the block does not end in a recognized nonzero-proving `jcc`.
pub fn xav_nz_guard_edge(imap: XaiInstVec, s: i64, e: i64, l2b: XaiStrIntMap, fall_blk: i64, eq0: Val) -> (i64, i64) {
    let i0 = al_wrap((e - 1));
    if ((al_wrap((i0 - 1)) < s) ||
        al_truthy(&({
            let op0 = head(al_at(imap, i0));
            (!((op0 == 5) || (op0 == 6)))
        }))) {
        (-1, 0)
    } else {
        let (r, pol, copies_p) = xav_nz_guard_shape(imap, s, i0);
        if (r < 0) {
            (-1, 0)
        } else {
            let tgt = nth(2, al_at(imap, i0));
            let tk = xav_lbl_key(tgt);
            let blk = (if (pol == "e") { if (al_truthy(&(xav_trap_label_p(tgt))) || (l2b.contains_key(tk) && (!(l2b.get(tk) == fall_blk)))) {
                fall_blk
            } else {
                -1
            } } else { (if (pol == "ne") { (if (l2b.contains_key(tk) && (!(l2b.get(tk) == fall_blk))) { l2b.get(tk) } else { -1 }) } else { -1 }) });
            if (blk < 0) {
                (-1, 0)
            } else {
                let mask = if al_truthy(&(copies_p)) {
                    {
                        let k = xav_zero_guard_skip_xmm(imap, s, al_wrap((i0 - 1)));
                        let vids = xav_vid_sim_loop(imap, s, k, xav_eq_to_vids(eq0, 0, HashMap::new()), 16);
                        let vr = al_map_get_or(vids, r, r);
                        (xav_vid_match_mask_loop(vids, vr, vr, 0, 0) | xav_bitm(r))
                    }
                } else {
                    xav_bitm(r)
                };
                (blk, mask)
            }
        }
    }
}

/// Set must-nonzero GPR bits `nz-m` inside `fpm[42]` on every edge entering `nz-blk`.
pub fn xav_amir_mark_nz_edges(edges: XaiEdgeList, nz_blk: i64, nz_m: i64, acc: XaiEdgeList) -> XaiEdgeList {
    if edges.is_none() {
        reverse(acc)
    } else {
        let ed = head(edges);
        let st = tail(ed);
        if (!(head(ed) == nz_blk)) {
            xav_amir_mark_nz_edges(tail(edges), nz_blk, nz_m, cons(ed, acc))
        } else {
            let fpm = al_at(st, 10);
            let nz1 = (xav_fpm_nz(fpm) | nz_m);
            let nfpm = xav_fpm_nz_put(fpm, nz1);
            let nst = xav_amir_st_cfi_of(xav_amir_mk_st(
                al_at(st, 0),
                al_at(st, 1),
                al_at(st, 2),
                al_at(st, 3),
                al_at(st, 4),
                al_at(st, 5),
                al_at(st, 6),
                al_at(st, 7),
                al_at(st, 8),
                al_at(st, 9),
                nfpm,
                al_at(st, 11),
                al_at(st, 12),
                al_at(st, 13)
            ), st);
            xav_amir_mark_nz_edges(tail(edges), nz_blk, nz_m, cons(cons(head(ed), nst), acc))
        }
    }
}

/// Call-clobbered dead-register mask (state slot 13) after one non-call instruction: overwriting a register clears its
/// bit, a computation from a dead register propagates it, and a reload from a `'clob` frame spill sets it.
// local
fn xav_amir_clob_dead_mask(ins: Vec<Val>, prev_ins: Val, c0: i64, spill: bool, rsp: i64, framed: bool, rslots: XaiRslotsMap, fpm: XaiFpMap, rmask: i64, wmask: i64) -> i64 {
    let op = head(ins);
    let notw = ((wmask ^ 65535) & 65535);
    if ((op == 2) && (!al_truthy(&(spill)))) {
        (c0 & notw)
    } else if (op == 2) {
        let be = (if al_truthy(&(framed)) { xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm) } else { None });
        let roff = (if numberp(be) { al_wrap((al_wrap((be + xav_i3(ins))) + 8)) } else { 1 });
        let clob_ld = (((roff & 7) == 0) && al_eq(xav_rs_get(rslots, roff), sym("clob")));
        if al_truthy(&(clob_ld)) {
            ((c0 & notw) | xav_bitm(xav_i1(ins)))
        } else {
            (c0 & notw)
        }
    } else if (c0 == 0) {
        0
    } else if ((op == 9) || (op == 59) || (wmask == 0)) {
        c0
    } else if ((op == 4) ||
        (op == 15) ||
        (op == 16) ||
        (op == 70) ||
        (op == 80) ||
        (op == 93) ||
        (op == 260) ||
        (op == 271) ||
        (op == 272) ||
        al_truthy(&(xav_amir_setcc_zext_p(ins, prev_ins))) ||
        (((op == 24) || (op == 27) || (op == 163)) && (xav_i1(ins) == xav_i2(ins)))) {
        (c0 & notw)
    } else if (op == 1) {
        if ((c0 & xav_bitm(xav_i2(ins))) == 0) {
            (c0 & notw)
        } else {
            ((c0 & notw) | xav_bitm(xav_i1(ins)))
        }
    } else if al_truthy(&(xav_amir_bsx_nz_p(ins, fpm))) {
        if ((c0 & xav_bitm(xav_i2(ins))) == 0) {
            (c0 & notw)
        } else {
            ((c0 & notw) | xav_bitm(xav_i1(ins)))
        }
    } else if al_truthy(&(xav_amir_bsx_cmove_p(ins, prev_ins))) {
        if ((c0 & (xav_bitm(xav_i2(prev_ins)) | xav_bitm(xav_i3(ins)))) == 0) {
            (c0 & notw)
        } else {
            ((c0 & notw) | xav_bitm(xav_i2(ins)))
        }
    } else if (op == 76) {
        if ((c0 & (xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins)))) == 0) {
            c0
        } else {
            (c0 | xav_bitm(xav_i2(ins)))
        }
    } else if (!((rmask & c0) == 0)) {
        ((c0 & notw) | wmask)
    } else {
        (c0 & notw)
    }
}

/// Multi-value publication word (state slot 13, `count | 8*bad`) after one non-call instruction: `(71 216 r)` and
/// `(150 216 imm)` set the count (from r's proven bound, else 4), `(71 224 r)` with r the caller's post-return rsp
/// publishes it (bad when a needed register is dead, xav-amir-mv-need-mask), a later dead write into a needed register
/// marks it bad, and `syscall` or `(150 224 0)` withdraws it.
// local
fn xav_amir_mv_pub_word(ins: Vec<Val>, mv0: i64, c1: i64, rsp: i64, framed: bool, fpm: XaiFpMap, ubnds: XaiIntIntMap, um: i64, wmask: i64) -> i64 {
    let op = head(ins);
    let mv0k = (mv0 & 7);
    let mv0bad = (mv0 & 8);
    let pub_p = ((op == 71) && ((xav_i1(ins) == 224) && (xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm) == 8)));
    let chk_k = (if al_truthy(&(pub_p)) { (if (mv0k >= 2) { mv0k } else { 4 }) } else { mv0k });
    let need = xav_amir_mv_need_mask(chk_k);
    let bad_now = if ((need > 0) &&
            ((al_truthy(&(pub_p)) && (!((c1 & need) == 0))) ||
                ((mv0k > 1) && (!((c1 & (wmask & need)) == 0))))) {
        8
    } else {
        0
    };
    if ((op == 71) && (xav_i1(ins) == 216)) {
        let r = xav_i2(ins);
        let ub = if (al_truthy(&(fixnump(r))) && (r >= 0) && (r < 16) && (!((um & xav_bitm(r)) == 0))) {
            ubnds.get(r)
        } else {
            0
        };
        ((if (ub <= 0) { 4 } else { (if (al_wrap((ub - 1)) > 4) { 4 } else { al_wrap((ub - 1)) }) }) | mv0bad)
    } else if ((op == 150) && (xav_i1(ins) == 216)) {
        let iv = xav_i2(ins);
        ((if (!al_truthy(&(fixnump(iv)))) { 4 } else { (if (iv <= 1) { 0 } else { (if (iv > 4) { 4 } else { iv }) }) }) | mv0bad)
    } else if al_truthy(&(pub_p)) {
        (chk_k | (mv0bad | bad_now))
    } else if ((op == 53) || ((op == 150) && (xav_i1(ins) == 224) && (xav_i2(ins) == 0))) {
        0
    } else {
        (mv0k | (mv0bad | bad_now))
    }
}

/// True when `ins` spills a call-clobbered dead register (mask `c0`) into an aligned frame slot at or below rbp-16,
/// the store xav-amir-update-vkind tags `'clob` in rslots (and xav-amir-clob-dead-err allows).
pub fn xav_amir_clob_spill_p(ins: Vec<Val>, c0: i64, rsp: i64, framed: bool, fpm: XaiFpMap) -> bool {
    if (head(ins) == 3) {
        if al_truthy(&(framed)) {
            if (!(c0 == 0)) {
                if (!((c0 & xav_bitm(xav_i3(ins))) == 0)) {
                    {
                        let be = xav_fp_base_ea(xav_i1(ins), rsp, framed, fpm);
                        if numberp(be) {
                            {
                                let roff = al_wrap((al_wrap((be + xav_i2(ins))) + 8));
                                (((roff & 7) == 0) && (roff <= -16))
                            }
                        } else {
                            None
                        }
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

/// Advance the call-clobber fields of packed slot-13 word `cd` (bits 0..15 dead GPR mask, 16..19 multi-value publication
/// word, bit 20 sticky `'clob`-spill marker) across one non-call instruction while preserving R2-03 bits 21..55 untouched.
pub fn xav_amir_clob_dead_step(ins: Vec<Val>, prev_ins: Val, rsp: i64, framed: bool, rslots: XaiRslotsMap, fpm: XaiFpMap, cd: i64, ubnds: XaiIntIntMap, um: i64, rmask: i64, wmask: i64) -> i64 {
    let op = head(ins);
    if (((cd & 2097151) == 0) && (!((op == 71) || (op == 150)))) {
        cd
    } else {
        let c0 = xav_cd_dead(cd);
        let spill = (!((cd & 1048576) == 0));
        let c1 = if ((c0 == 0) && (!(al_truthy(&(spill)) && (op == 2)))) {
            0
        } else {
            xav_amir_clob_dead_mask(ins, prev_ins, c0, spill, rsp, framed, rslots, fpm, rmask, wmask)
        };
        let mv0 = xav_cd_mv(cd);
        let mv1 = if ((mv0 == 0) && (!((op == 71) || (op == 150)))) {
            0
        } else {
            xav_amir_mv_pub_word(ins, mv0, c1, rsp, framed, fpm, ubnds, um, wmask)
        };
        let sp1 = if (al_truthy(&(spill)) ||
                ((!(c0 == 0)) && al_truthy(&(xav_amir_clob_spill_p(ins, c0, rsp, framed, fpm))))) {
            1048576
        } else {
            0
        };
        if ((c1 == c0) && (mv1 == mv0) && (sp1 == (cd & 1048576))) {
            cd
        } else {
            xav_cd_pack(c1, mv1, (sp1 | (cd & 288230376149614592)))
        }
    }
}

/// True when some 8-byte frame slot from `slot` (8-aligned) below the rbp-relative end `hi` is a `'clob` spill.
// local
fn xav_amir_clob_slots_p(rslots: XaiRslotsMap, slot: i64, hi: i64) -> bool {
    if (slot >= hi) {
        None
    } else if al_eq(xav_rs_get(rslots, slot), sym("clob")) {
        true
    } else {
        xav_amir_clob_slots_p(rslots, al_wrap((slot + 8)), hi)
    }
}

/// True when some 8-byte frame slot overlapping the rbp-relative byte range `[roff, roff + w)` is a `'clob` spill.
// local
fn xav_amir_clob_range_p(rslots: XaiRslotsMap, roff: i64, w: i64) -> bool {
    xav_amir_clob_slots_p(rslots, (roff & -8), al_wrap((roff + w)))
}

/// While some frame slot may hold a `'clob` spill (state slot 13 bit 20), only an aligned qword `mov` or `movsd` store
/// may touch it: a reload (`2`, which marks its destination dead) or a full 8-byte overwrite (`3`, `142`, `96`). A partial,
/// vector load, wider SIMD, atomic, SIB, `pop` or `rep movs` access, or a load through a frame address of unknown offset,
/// could rebuild the dead value unmarked.
pub fn xav_amir_clob_slot_err(ins: Vec<Val>, mkind: i64, base: i64, disp: i64, width: i64, rsp: i64, framed: bool, fpm: XaiFpMap, rslots: XaiRslotsMap) -> String {
    let op = head(ins);
    if (!al_truthy(&(framed))) {
        ""
    } else if ((mkind == 6) || (mkind == 7)) {
        if ((xav_fp_base_ea(base, rsp, framed, fpm)).is_none() &&
            (xav_fp_base_ea((if (mkind == 6) { xav_i3(ins) } else { xav_i2(ins) }), rsp, framed, fpm)).is_none()) {
            ""
        } else {
            "SIB access through a frame address while a call-clobbered spill is live"
        }
    } else if ((op == 54) || (op == 55)) {
        if ((xav_fp_base_ea(6, rsp, framed, fpm)).is_none() &&
            (xav_fp_base_ea(7, rsp, framed, fpm)).is_none()) {
            ""
        } else {
            "rep movs over the frame while a call-clobbered spill is live"
        }
    } else if ((op == 243) || (op == 244)) {
        if (xav_fp_base_ea(7, rsp, framed, fpm)).is_none() {
            ""
        } else {
            "rep stos over the frame while a call-clobbered spill is live"
        }
    } else if (op == 19) {
        if al_truthy(&(xav_amir_clob_range_p(rslots, al_wrap((rsp + 8)), 8))) {
            "pop of a call-clobbered spill slot"
        } else {
            ""
        }
    } else if ((mkind >= 1) && (mkind <= 5)) {
        let be = xav_fp_base_ea(base, rsp, framed, fpm);
        if al_eq(be, sym("raw")) {
            "frame access of unknown offset while a call-clobbered spill is live"
        } else if (!numberp(be)) {
            ""
        } else {
            let roff = al_wrap((al_wrap((be + disp)) + 8));
            if (!(al_truthy(&(xav_amir_clob_range_p(rslots, roff, width))))) {
                ""
            } else if (((op == 2) || (op == 3) || (op == 142) || (op == 96)) && (width == 8) && ((roff & 7) == 0)) {
                ""
            } else {
                "partial, vector or atomic access to a call-clobbered spill slot"
            }
        }
    } else {
        ""
    }
}

/// Reject a dangerous use of a call-clobbered dead register (mask `c0`, state slot 13): a memory access through it, an escape
/// store (an aligned qword frame spill is allowed and tracked as `'clob`), an indirect branch, `rep movs` or `syscall`.
pub fn xav_amir_clob_dead_err(ins: Vec<Val>, mkind: i64, base: i64, rsp: i64, framed: bool, fpm: XaiFpMap, c0: i64) -> String {
    if (c0 == 0) {
        ""
    } else {
        let op = head(ins);
        let esc = xav_amir_escape_src(ins);
        let frame_spill_p = if (op == 3) {
            if al_truthy(&(framed)) {
                {
                    let be = xav_fp_base_ea(xav_i1(ins), rsp, framed, fpm);
                    if numberp(be) {
                        {
                            let roff = al_wrap((al_wrap((be + xav_i2(ins))) + 8));
                            (((roff & 7) == 0) && (roff <= -16))
                        }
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
        if ((mkind >= 1) && (mkind <= 5) && (!((c0 & xav_bitm(base)) == 0))) {
            concat("memory access through call-clobbered register ", xav_reg_name(base))
        } else if ((mkind == 6) &&
            ((!((c0 & xav_bitm(xav_i2(ins))) == 0)) || (!((c0 & xav_bitm(xav_i3(ins))) == 0)))) {
            "SIB load through call-clobbered register"
        } else if ((mkind == 7) &&
            ((!((c0 & xav_bitm(xav_i1(ins))) == 0)) || (!((c0 & xav_bitm(xav_i2(ins))) == 0)))) {
            "SIB store through call-clobbered register"
        } else if ((esc >= 0) && (!al_truthy(&(frame_spill_p))) && (!((c0 & xav_bitm(esc)) == 0))) {
            concat("call-clobbered register ", xav_reg_name(esc), " escapes register file")
        } else if (((op == 54) || (op == 55)) && (!((c0 & 194) == 0))) {
            "rep movs through call-clobbered rcx/rsi/rdi"
        } else if (((op == 243) || (op == 244)) && (!((c0 & 131) == 0))) {
            "rep stos through call-clobbered rax/rcx/rdi"
        } else if ((op == 53) && (!((c0 & 1989) == 0))) {
            "call-clobbered register passed to syscall"
        } else {
            ""
        }
    }
}

/// Check a rt_tail_guard transfer at `idx` of `imap`: every register its guarded tail callee may read on entry (the
/// callee's live-on-entry mask when the same-block `lea-rip r11` names a user function, rax/rdi/rsi for the rt_b_apply
/// and rt_b_funcall dispatchers, otherwise rax/r10 plus the closure arity proven by a `(2 r clo 12) (10 r K)` check, all
/// six SysV arguments when unproven) must not be a call-clobbered dead register (r11 itself is checked as an argument).
pub fn xav_amir_tg_clob_err(st: XaiAmirSt, imap: XaiInstVec, rt_tbls: Val, fn_name: String, idx: i64) -> String {
    let c0 = xav_cd_dead(al_at(st, 13));
    if (c0 == 0) {
        ""
    } else {
        let tg_lbl = xav_amir_tg_target(imap, al_wrap((idx - 1)), 12);
        let m = (if ((tg_lbl == "rt_b_apply") || (tg_lbl == "rt_b_funcall")) { 193 } else { (if (stringp(tg_lbl) && (!(al_truthy(&(string_eq_at(tg_lbl, 0, "rt_")))))) { (1 | xav_amir_user_callee_mask(tg_lbl, rt_tbls)) } else { (1025 | xav_amir_clo_arity_mask(imap, al_wrap((idx - 1)), 11)) }) });
        let bad = (c0 & (m & 63487));
        if (bad == 0) {
            ""
        } else {
            concat(fn_name, "@", idx.to_string(), ": call-clobbered register ", xav_reg_name(xav_first_bit_loop(bad, 0)), " forwarded through rt_tail_guard to ", (if stringp(tg_lbl) { tg_lbl } else { "<dynamic>" }))
        }
    }
}

/// Reject R2-03 address-derived or raw allocation pointers (`amask`, `aux.untag`, `cd.adr`) across interprocedural
/// transfers (`ret`, direct user calls/tail-jumps, indirect `call-r`/`jmp-r`, and closure/tail-guard dispatchers).
pub fn xav_amir_transfer_adr_err(ins: Vec<Val>, op: i64, st: XaiAmirSt, imap: XaiInstVec, jtl: bool, rt_tbls: Val, fn_name: String, idx: i64) -> String {
    if (!((op == 21) ||
        (op == 9) ||
        (op == 59) ||
        ((op == 60) && (!al_truthy(&(jtl)))) ||
        ((op >= 5) && (op <= 8)))) {
        ""
    } else {
        let adr_m = xav_amir_transfer_adr_mask(st);
        if ((adr_m & 4095) == 0) {
            ""
        } else if (op == 21) {
            let mvk = (xav_cd_mv(al_at(st, 13)) & 7);
            let e0 = if al_truthy(&(xav_str_ends_with_p(fn_name, "$f64"))) {
                ""
            } else {
                xav_amir_adr_mask_err(1, adr_m, "<return>", fn_name, idx)
            };
            if ((!(e0 == "")) || (mvk < 2)) {
                e0
            } else {
                xav_amir_adr_mask_err(xav_amir_mv_need_mask(mvk), adr_m, "<mv-return>", fn_name, idx)
            }
        } else if ((op == 59) || (op == 60)) {
            if al_truthy(&(fixnump(xav_i1(ins)))) {
                let treg = xav_i1(ins);
                let tb = xav_bitm(treg);
                let elbl_p = (!((al_map_get_or(al_at(st, 10), 37, 0) & tb) == 0));
                let am = (xav_amir_clo_arity_mask(imap, al_wrap((idx - 1)), treg) & (tb ^ -1));
                let m = (if al_truthy(&(elbl_p)) { am } else { (am | tb) });
                xav_amir_adr_mask_err(m, adr_m, None, fn_name, idx)
            } else {
                ""
            }
        } else {
            let tgt = (if ((op == 5) || (op == 6)) { xav_i2(ins) } else { xav_i1(ins) });
            if (!stringp(tgt)) {
                ""
            } else if (!(al_truthy(&(string_eq_at(tgt, 0, "rt_"))))) {
                xav_amir_adr_mask_err(xav_amir_user_callee_mask(tgt, rt_tbls), adr_m, tgt, fn_name, idx)
            } else if (tgt == "rt_call_clo") {
                xav_amir_adr_mask_err((if al_truthy(&(xav_amir_staged_cnt_pos_p(st, 6))) { 192 } else { 196 }), adr_m, tgt, fn_name, idx)
            } else if (tgt == "rt_call_clo_vec") {
                xav_amir_adr_mask_err(1220, adr_m, tgt, fn_name, idx)
            } else if (tgt == "rt_alloc_clo") {
                xav_amir_adr_mask_err(198, adr_m, tgt, fn_name, idx)
            } else if (tgt == "rt_tail_guard_chk") {
                xav_amir_adr_mask_err(2049, adr_m, tgt, fn_name, idx)
            } else if (tgt == "rt_tail_guard") {
                let tg_lbl = xav_amir_tg_target(imap, al_wrap((idx - 1)), 12);
                let m = (if ((tg_lbl == "rt_b_apply") || (tg_lbl == "rt_b_funcall")) { 193 } else { (if (stringp(tg_lbl) && (!(al_truthy(&(string_eq_at(tg_lbl, 0, "rt_")))))) { (1 | xav_amir_user_callee_mask(tg_lbl, rt_tbls)) } else { (1025 | xav_amir_clo_arity_mask(imap, al_wrap((idx - 1)), 11)) }) });
                xav_amir_adr_mask_err((2049 | (m & 63487)), adr_m, (if stringp(tg_lbl) { tg_lbl } else { tgt }), fn_name, idx)
            } else {
                ""
            }
        }
    }
}

/// True when bit `r` of the 16-bit mask at bit offset `sh` of the packed CFI word `w` is set.
pub fn xav_cfi_has_p(w: i64, sh: i64, r: i64) -> bool {
    ((r >= 0) && ((r < 16) && (!(((w >> (sh & 63)) & xav_bit(r)) == 0))))
}

/// `cfa` word `a` with GPR `d` re-marked: forged `f`, static-derived `s`, exact user entry address `e`.
pub fn xav_cfa_put(a: i64, d: i64, f: bool, s: bool, e: bool) -> i64 {
    let bt = xav_bit(d);
    let clr = (a & ((bt | (al_wrap((bt << 16)) | al_wrap((bt << 32)))) ^ -1));
    (clr | ((if al_truthy(&(f)) { bt } else { 0 }) | ((if al_truthy(&(s)) { al_wrap((bt << 16)) } else { 0 }) | (if al_truthy(&(e)) { al_wrap((bt << 32)) } else { 0 }))))
}

/// `cfb` word `b` with GPR `d` re-marked: guarded closure `g`, closure code word `w`, current fuel `fl`, current fuel
/// minus a positive immediate `fd` (rax..r11 only).
pub fn xav_cfb_put(b: i64, d: i64, g: bool, w: bool, fl: bool, fd: bool) -> i64 {
    let bt = xav_bit(d);
    let bd = (if (d < 12) { al_wrap((bt << 48)) } else { 0 });
    let clr = (b & ((bt | (al_wrap((bt << 16)) | (al_wrap((bt << 32)) | bd))) ^ -1));
    (clr | ((if al_truthy(&(g)) { bt } else { 0 }) | ((if al_truthy(&(w)) { al_wrap((bt << 16)) } else { 0 }) | ((if al_truthy(&(fl)) { al_wrap((bt << 32)) } else { 0 }) | (if (al_truthy(&(fd)) && (d < 12)) { bd } else { 0 })))))
}

/// F/S bits (1 forged, 2 static-derived) of the memory word at key `k` of map `m`: 3 for the fail-closed 'all.
pub fn xav_cfm_get(m: Val, k: i64) -> i64 {
    if m.is_none() {
        0
    } else if al_eq(m, sym("all")) {
        3
    } else {
        al_map_get_or(m, k, 0)
    }
}

/// Memory map `m` with the word at key `k` set to F/S bits `v`, removed when 0; 'all stays 'all.
pub fn xav_cfm_put(m: Val, k: i64, v: i64) -> Val {
    if al_eq(m, sym("all")) {
        m
    } else if (v == 0) {
        if m.is_none() {
            m
        } else if (!m.contains_key(k)) {
            m
        } else if (m.len() == 1) {
            None
        } else {
            map_del(m, k)
        }
    } else if m.is_none() {
        map_put(HashMap::new(), k, v)
    } else if (al_map_get_or(m, k, 0) == v) {
        m
    } else {
        map_put(m, k, v)
    }
}

/// Memory map `m` with every aligned word from key `k` (8-aligned) below `end` marked forged.
// local
fn xav_cfm_taint_loop(m: Val, k: i64, end: i64) -> Val {
    if (k >= end) {
        m
    } else {
        xav_cfm_taint_loop(xav_cfm_put(m, k, ((xav_cfm_get(m, k) & 3) | 1)), al_wrap((k + 8)), end)
    }
}

/// Join of two memory maps at a CFG merge: the union of their words, each with the union of its F/S bits; `a`
/// itself when it already covers `b`.
pub fn xav_cfm_merge(a: Val, b: Val) -> Val {
    if al_eq(a, b) {
        a
    } else if (al_eq(a, sym("all")) || al_eq(b, sym("all"))) {
        sym("all")
    } else if b.is_none() {
        xav_cfm_drop_g(a, map_keys(a), a)
    } else if a.is_none() {
        xav_cfm_drop_g(b, map_keys(b), b)
    } else {
        let res = xav_cfm_merge_loop(map_keys(a), a, b, xav_cfm_merge_loop(map_keys(b), b, a, a));
        if (res.len() == 0) {
            None
        } else {
            res
        }
    }
}

/// Fold the words of keys `ks` of map `b` into `acc` (xav-cfm-merge against the other side `o`): F/S bits unite and
/// the guarded-closure bit 4 survives only where both sides carry it.
// local
fn xav_cfm_merge_loop(ks: Vec<Val>, b: Val, o: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let old = al_map_get_or(acc, k, 0);
        let vb = b.get(k);
        let v = (((old | vb) & 3) | ((vb & al_map_get_or(o, k, 0)) & 4));
        xav_cfm_merge_loop(tail(ks), b, o, (if (v == old) { acc } else { (if (v == 0) { map_del(acc, k) } else { map_put(acc, k, v) }) }))
    }
}

/// Map `m` without the guarded-closure bit 4 on keys `ks` (a merge with a side that marks nothing), `m0` itself when
/// none carried it.
// local
fn xav_cfm_drop_g(m0: Val, ks: Vec<Val>, m: Val) -> Val {
    if ks.is_none() {
        if (m.len() == 0) {
            None
        } else {
            m
        }
    } else {
        let v = m.get(head(ks));
        xav_cfm_drop_g(m0, tail(ks), (if ((v & 4) == 0) { m } else { (if (v == 4) { map_del(m, head(ks)) } else { map_put(m, head(ks), (v & 3)) }) }))
    }
}

/// True when the memory maps `a` and `b` mark the same words with the same bits.
pub fn xav_cfm_eq_p(a: Val, b: Val) -> bool {
    if al_eq(a, b) {
        true
    } else if (a.is_none() || b.is_none() || al_eq(a, sym("all")) || al_eq(b, sym("all"))) {
        None
    } else if (!(a.len() == b.len())) {
        None
    } else {
        xav_cfm_eq_loop(map_keys(a), a, b)
    }
}

/// True when every key of `ks` maps to the same bits in `a` and `b`.
// local
fn xav_cfm_eq_loop(ks: Vec<Val>, a: Val, b: Val) -> bool {
    if ks.is_none() {
        true
    } else if (!(a.get(head(ks)) == al_map_get_or(b, head(ks), -1))) {
        None
    } else {
        xav_cfm_eq_loop(tail(ks), a, b)
    }
}

/// State `st` with CFI words `a`, `b`, memory map `m` and environment word `e` (slots 14..17), `st` itself when they
/// are unchanged.
pub fn xav_amir_st_cfie(st: XaiAmirSt, a: i64, b: i64, m: Val, e: i64) -> XaiAmirSt {
    if ((al_at(st, 14) == a) &&
        (al_at(st, 15) == b) &&
        al_eq(al_at(st, 16), m) &&
        (al_at(st, 17) == e)) {
        st
    } else {
        vec![
            al_at(st, 0),
            al_at(st, 1),
            al_at(st, 2),
            al_at(st, 3),
            al_at(st, 4),
            al_at(st, 5),
            al_at(st, 6),
            al_at(st, 7),
            al_at(st, 8),
            al_at(st, 9),
            al_at(st, 10),
            al_at(st, 11),
            al_at(st, 12),
            al_at(st, 13),
            a,
            b,
            m,
            e
        ]
    }
}

/// State `st` with CFI words `a`, `b` and memory map `m` (slots 14..16) and its environment word kept, minus every WR
/// code word `b` no longer marks W (WR is a subset of W).
pub fn xav_amir_st_cfi(st: XaiAmirSt, a: i64, b: i64, m: Val) -> XaiAmirSt {
    xav_amir_st_cfie(st, a, b, m, (al_at(st, 17) & (4294967296 | (65535 | (b & 4294901760)))))
}

/// True when environment word `e` (slot 17) carries EN: r10 is still the very closure the function was entered with.
pub fn xav_cfe_en_p(e: i64) -> bool {
    (!((e & 4294967296) == 0))
}

/// State `dst` carrying the CFI slots of `src`.
pub fn xav_amir_st_cfi_of(dst: XaiAmirSt, src: XaiAmirSt) -> XaiAmirSt {
    xav_amir_st_cfie(dst, al_at(src, 14), al_at(src, 15), al_at(src, 16), al_at(src, 17))
}

/// CFI slots joined at a CFG merge of `old` and `new`: (values cfa cfb cfm cfe), F and S by union, the rest by
/// intersection.
pub fn xav_amir_cfi_join(old: XaiAmirSt, new: XaiAmirSt) -> Val {
    let a1 = al_at(old, 14);
    let a2 = al_at(new, 14);
    ((((a1 | a2) & 4294967295) | ((a1 & a2) & al_wrap((65535 << 32)))), (al_at(old, 15) & al_at(new, 15)), xav_cfm_merge(al_at(old, 16), al_at(new, 16)), (al_at(old, 17) & al_at(new, 17)))
}

/// True when GPR `r` of state `st` may hold a real closure if its low 3 bits are the tag 4: not forged, a value kind
/// (tagged or any), no fresh allocation and no frame, thread-context, local code label or label address provenance.
pub fn xav_amir_cfi_elig_p(st: XaiAmirSt, r: i64) -> bool {
    let fpm = al_at(st, 10);
    let k = xav_vk_get(al_at(st, 5), r);
    (
        (r >= 0) &&
        (
            (r < 16) &&
            (
                (!(r == 4)) &&
                (
                    (!(r == 5)) &&
                    (
                        (!(r == 12)) &&
                        (
                            (!(r == 13)) &&
                            (
                                (!(al_truthy(&(xav_cfi_has_p(al_at(st, 14), 0, r))))) &&
                                (
                                    ((k == 1) || (k == 3)) &&
                                    (
                                        ((al_at(st, 3) & xav_bit(r)) == 0) &&
                                        (
                                            (fpm.len() == 0) ||
                                            (
                                                (!fpm.contains_key(r)) &&
                                                (
                                                    (!(fpm.contains_key(al_wrap((r + 16))))) &&
                                                    (((al_map_get_or(fpm, 36, 0) | al_map_get_or(fpm, 37, 0)) & xav_bit(r)) == 0)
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

/// Memory-map key of the word at `[base+disp]` in state `st`: its entry-rsp-relative frame address, 2^40 plus its
/// thread-context offset through the exact TC base, or nil (heap or other untracked memory, or an unknown offset).
pub fn xav_amir_cfi_mem_key(st: XaiAmirSt, base: i64, disp: Val) -> Val {
    let fpm = al_at(st, 10);
    let be = xav_fp_base_ea(base, al_at(st, 0), xav_flag_pm(al_at(st, 2), 1), fpm);
    let p = xav_fpm_tc_prov(fpm, base);
    if (!(numberp(disp) && (disp >= -1000000000) && (disp <= 1000000000))) {
        None
    } else if numberp(be) {
        al_wrap((be + disp))
    } else if (pairp(p) && al_eq(head(p), sym("tcb")) && numberp(tail(p))) {
        al_wrap((1099511627776 + al_wrap((tail(p) + disp))))
    } else {
        None
    }
}

/// F/S bits of the qword a load of `[base+disp]` reads in state `st`: an aligned frame word or a thread-context value
/// word its memory-map bits (every raw TC word, the fuel included, is forged), a frame or TC address of unknown offset
/// forged, a word read through a static-data-derived base forged (string bytes and constant pools are no values), and
/// any other heap word clean (the memory-trust boundary: words stored to the heap are not tracked).
pub fn xav_amir_cfi_load_bits(st: XaiAmirSt, base: i64, disp: Val) -> i64 {
    let fpm = al_at(st, 10);
    let be = xav_fp_base_ea(base, al_at(st, 0), xav_flag_pm(al_at(st, 2), 1), fpm);
    let p = xav_fpm_tc_prov(fpm, base);
    if (!(numberp(disp) && (disp >= -1000000000) && (disp <= 1000000000))) {
        1
    } else if numberp(be) {
        let ea = al_wrap((be + disp));
        if ((ea & 7) == 0) {
            xav_cfm_get(al_at(st, 16), ea)
        } else {
            1
        }
    } else if (!be.is_none()) {
        1
    } else if (!p.is_none()) {
        if (pairp(p) &&
            al_eq(head(p), sym("tcb")) &&
            numberp(tail(p)) &&
            al_truthy(&(xav_tc_value_off_p(al_wrap((tail(p) + disp)))))) {
            xav_cfm_get(al_at(st, 16), al_wrap((1099511627776 + al_wrap((tail(p) + disp)))))
        } else {
            1
        }
    } else if al_truthy(&(xav_cfi_has_p(al_at(st, 14), 16, base))) {
        1
    } else {
        0
    }
}

/// True when a qword SIB load `[base + idx*k]` in state `st` may read a forged word: a frame or thread-context base or
/// index (those words are tracked only at exact offsets), or a static-data or constant-derived base (string bytes,
/// constant pools, absolute addresses); the index is an offset, so a constant index into a value stays clean.
// local
fn xav_amir_cfi_sib_forged_p(st: XaiAmirSt, base: i64, idx: i64) -> bool {
    let fpm = al_at(st, 10);
    let rsp = al_at(st, 0);
    let framed = xav_flag_pm(al_at(st, 2), 1);
    if (!((xav_fp_base_ea(base, rsp, framed, fpm)).is_none())) {
        true
    } else {
        if (!((xav_fp_base_ea(idx, rsp, framed, fpm)).is_none())) {
            true
        } else {
            if (!((xav_fpm_tc_prov(fpm, base)).is_none())) {
                true
            } else {
                if (!((xav_fpm_tc_prov(fpm, idx)).is_none())) {
                    true
                } else {
                    xav_cfi_has_p(al_at(st, 14), 16, base)
                }
            }
        }
    }
}

/// F/S bits a qword store records for source GPR `r` in `cfa` word `a`.
// local
fn xav_cfi_src_bits(a: i64, r: i64) -> i64 {
    ((if al_truthy(&(xav_cfi_has_p(a, 0, r))) { 1 } else { 0 }) | (if al_truthy(&(xav_cfi_has_p(a, 16, r))) { 2 } else { 0 }))
}

/// F/S bits a qword store records for an immediate: forged (1) when its low 3 bits are the closure tag 4, and
/// static-derived (2) when it may be an absolute mapped address (>= 64 KiB, xav-cfi-abs-imm-p).
// local
fn xav_cfi_imm_bits(imm: Val) -> i64 {
    ((if (numberp(imm) && (!f64p(imm)) && (al_mod(imm, 8) == 4)) { 1 } else { 0 }) | (if al_truthy(&(xav_cfi_abs_imm_p(imm))) { 2 } else { 0 }))
}

/// True when immediate `imm` may be an absolute address of mapped memory: at least 64 KiB (Linux never maps the pages
/// below mmap_min_addr, so nil, small fixnums and other small constants that merge with pointers stay clean).
// local
fn xav_cfi_abs_imm_p(imm: Val) -> bool {
    (numberp(imm) && ((!f64p(imm)) && (imm >= 65536)))
}

/// Memory map `m` after a store of `w` bytes at key `k` (nil: untracked memory) whose qword F/S bits are `v` (-1 for
/// a partial, XMM or atomic store): an aligned qword records `v`, anything else marks every touched word forged.
// local
fn xav_cfm_store(m: Val, k: Val, w: i64, v: i64) -> Val {
    if k.is_none() {
        m
    } else if ((w == 8) && (v >= 0) && ((k & 7) == 0)) {
        xav_cfm_put(m, k, v)
    } else {
        xav_cfm_taint_loop(m, (k & -8), al_wrap((k + w)))
    }
}

/// Memory map after `ins` in state `st` (`a` its pre-state `cfa` word): every store into a tracked frame or
/// thread-context word (push, mov, immediate, partial, XMM, atomic, direct gs:) updates it (xav-cfm-store).
pub fn xav_amir_cfi_store_map(ins: Vec<Val>, st: XaiAmirSt, a: i64) -> Val {
    let op = head(ins);
    let m = al_at(st, 16);
    match op {
        18 => {
            xav_cfm_store(m, al_wrap((al_at(st, 0) - 8)), 8, xav_cfi_src_bits(a, xav_i1(ins)))
        }
        20 => {
            xav_cfm_store(m, al_wrap((al_at(st, 0) - 8)), 8, xav_cfi_imm_bits(xav_i1(ins)))
        }
        3 => {
            let k = xav_amir_cfi_mem_key(st, xav_i1(ins), xav_i2(ins));
            let r = xav_i3(ins);
            let sb = xav_cfi_src_bits(a, r);
            let gbit = if (numberp(k) &&
                    (k < 0) &&
                    (al_wrap((k + 8)) <= -16) &&
                    al_truthy(&(xav_flag_pm(al_at(st, 2), 1))) &&
                    ((sb & 1) == 0) &&
                    al_truthy(&(xav_cfi_has_p(al_at(st, 15), 0, r)))) {
                4
            } else {
                0
            };
            xav_cfm_store(m, k, 8, (sb | gbit))
        }
        142 => {
            xav_cfm_store(m, xav_amir_cfi_mem_key(st, xav_i1(ins), xav_i2(ins)), 8, xav_cfi_imm_bits(xav_i3(ins)))
        }
        73 => {
            xav_cfm_store(m, xav_amir_cfi_mem_key(st, xav_i1(ins), xav_i2(ins)), 8, xav_cfi_src_bits(a, xav_i3(ins)))
        }
        71 | 150 => {
            let off = xav_i1(ins);
            if (!(numberp(off) && (off >= -1000000000) && (off <= 1000000000))) {
                m
            } else {
                xav_cfm_store(m, al_wrap((1099511627776 + off)), 8, (if (op == 71) { xav_cfi_src_bits(a, xav_i2(ins)) } else { xav_cfi_imm_bits(xav_i2(ins)) }))
            }
        }
        39 | 136 | 144 | 72 | 74 | 96 | 98 | 107 | 115 | 122 | 128 | 151 => {
            let w = {
                match op {
                    39 => {
                        1
                    }
                    144 => {
                        2
                    }
                    136 | 115 => {
                        4
                    }
                    72 | 74 | 96 => {
                        8
                    }
                    98 | 151 => {
                        16
                    }
                    _ => {
                        32
                    }
                }
            };
            xav_cfm_store(m, xav_amir_cfi_mem_key(st, xav_i1(ins), xav_i2(ins)), w, -1)
        }
        _ => {
            m
        }
    }
}

/// True when lea-rip label `lbl` is the exact entry of a user function (`xfn_*` / `xfn:*`, bare or behind an object
/// prefix), never a local block label of the current function (xav-amir-code-ref-p) or a runtime routine.
// local
fn xav_amir_cfi_entry_lbl_p(lbl: Val, l2b: XaiStrIntMap) -> bool {
    if stringp(lbl) {
        if al_truthy(&(al_or(xav_amir_user_ns_p(lbl, "xfn_"), || xav_amir_user_ns_p(lbl, "xfn:")))) {
            (!(al_truthy(&(xav_amir_code_ref_p(lbl, l2b)))))
        } else {
            None
        }
    } else {
        None
    }
}

/// `(values cfa cfb)` for GPR destination `d` of a load (or the old memory word of xadd / xchg / cmpxchg) of
/// `[base+disp]` in state `st` over defaults `a0`/`b0`: the code word `[c+4]` of a guarded closure `c` (W, forged: a
/// code address is no value), otherwise the word's F/S bits (xav-amir-cfi-load-bits) unless `fx` proves a fixnum, and a
/// guarded closure (G) from a frame word a closure guard marked (memory-map bit 4) that reloads as a value (`dvk`, the
/// destination's value kind after the step: a slot left unscanned across a GC call reloads raw).
// local
fn xav_amir_cfi_load_dst(st: XaiAmirSt, a0: i64, b0: i64, d: i64, base: i64, disp: Val, fx: bool, ext: i64, dvk: i64) -> Val {
    let cw = if (disp == 4) {
        (if (ext < 0) { xav_cfi_has_p(al_at(st, 15), 0, base) } else { None })
    } else {
        None
    };
    let bits = ((if (ext < 0) { 0 } else { ext }) | xav_amir_cfi_load_bits(st, base, disp));
    let g = ((ext < 0) && ((!al_truthy(&(cw))) && (((bits & 5) == 4) && ((dvk == 1) || (dvk == 3)))));
    (xav_cfa_put(a0, d, (if al_truthy(&(cw)) { cw } else { ((!al_truthy(&(fx))) && (!((bits & 1) == 0))) }), (!((bits & 2) == 0)), None), xav_cfb_put(b0, d, g, cw, None, None))
}

/// `(values cfa cfb)` after non-call `ins` (state `st` before it; `fxp` and `nvk` the fixnum mask and value kinds after
/// the step, `rmask`/`wmask` its GPR read and write masks): every written GPR loses its G/W/E/FL/FD marks and becomes
/// forged unless `fxp` proves it a fixnum, and static-derived when it read a static-derived GPR; copies, cmov, loads,
/// constants (static-derived when they may be an absolute address, xav-cfi-abs-imm-p), lea-sib (static-derived through
/// its base only), rip-relative value loads, static-object and allocation tags and the fuel tick refine that.
pub fn xav_amir_cfi_regs(ins: Vec<Val>, prev_ins: Val, st: XaiAmirSt, fxp: i64, nvk: i64, rmask: i64, wmask: i64, l2b: XaiStrIntMap, code_lbls: XaiStrSet) -> Val {
    let op = head(ins);
    let a = al_at(st, 14);
    let b = al_at(st, 15);
    let wm3 = (wmask | (al_wrap((wmask << 16)) | al_wrap((wmask << 32))));
    let sdef = (if (((a >> 16) & rmask) == 0) { 0 } else { wmask });
    let a0 = ((a & (wm3 ^ -1)) | ((wmask & (fxp ^ -1)) | al_wrap((sdef << 16))));
    let b0 = (b & ((wm3 | al_wrap(((wmask & 4095) << 48))) ^ -1));
    let d = (if ((op == 76) || (op == 140)) { xav_i2(ins) } else { xav_i1(ins) });
    let dfx = if al_truthy(&(fixnump(d))) {
        ((d >= 0) && ((d < 16) && (!((fxp & al_wrap((1 << (d & 63)))) == 0))))
    } else {
        None
    };
    match op {
        1 => {
            let s = xav_i2(ins);
            (xav_cfa_put(a0, d, xav_cfi_has_p(a, 0, s), xav_cfi_has_p(a, 16, s), xav_cfi_has_p(a, 32, s)), xav_cfb_put(b0, d, xav_cfi_has_p(b, 0, s), xav_cfi_has_p(b, 16, s), xav_cfi_has_p(b, 32, s), xav_cfi_has_p(b, 48, s)))
        }
        76 => {
            let s = xav_i3(ins);
            (xav_cfa_put(a0, d, al_or(xav_cfi_has_p(a, 0, d), || xav_cfi_has_p(a, 0, s)), al_or(xav_cfi_has_p(a, 16, d), || xav_cfi_has_p(a, 16, s)), (if al_truthy(&(xav_cfi_has_p(a, 32, d))) { xav_cfi_has_p(a, 32, s) } else { None })), xav_cfb_put(b0, d, (if al_truthy(&(xav_cfi_has_p(b, 0, d))) { xav_cfi_has_p(b, 0, s) } else { None }), (if al_truthy(&(xav_cfi_has_p(b, 16, d))) { xav_cfi_has_p(b, 16, s) } else { None }), (if al_truthy(&(xav_cfi_has_p(b, 32, d))) { xav_cfi_has_p(b, 32, s) } else { None }), (if al_truthy(&(xav_cfi_has_p(b, 48, d))) { xav_cfi_has_p(b, 48, s) } else { None })))
        }
        2 => {
            xav_amir_cfi_load_dst(st, a0, b0, d, xav_i2(ins), xav_i3(ins), dfx, -1, xav_vk_get(nvk, d))
        }
        44 | 187 => {
            (xav_cfa_put(a0, d, if (!al_truthy(&(dfx))) {
                xav_amir_cfi_sib_forged_p(st, xav_i2(ins), xav_i3(ins))
            } else {
                None
            }, None, None), b0)
        }
        72 | 73 => {
            xav_amir_cfi_load_dst(st, a0, b0, xav_i3(ins), xav_i1(ins), xav_i2(ins), None, 0, 0)
        }
        74 => {
            xav_amir_cfi_load_dst(st, a0, b0, 0, xav_i1(ins), xav_i2(ins), None, xav_cfi_src_bits(a, 0), 0)
        }
        19 => {
            let bits = xav_cfm_get(al_at(st, 16), al_at(st, 0));
            (xav_cfa_put(a0, d, ((!al_truthy(&(dfx))) && (!((bits & 1) == 0))), (!((bits & 2) == 0)), None), b0)
        }
        70 => {
            let off = xav_i2(ins);
            let bits = if (numberp(off) && al_truthy(&(xav_tc_value_off_p(off)))) {
                xav_cfm_get(al_at(st, 16), al_wrap((1099511627776 + off)))
            } else {
                1
            };
            (xav_cfa_put(a0, d, (!((bits & 1) == 0)), (!((bits & 2) == 0)), None), xav_cfb_put(b0, d, None, None, (off == 328), None))
        }
        4 => {
            (xav_cfa_put(a0, d, (!((xav_cfi_imm_bits(xav_i2(ins)) & 1) == 0)), xav_cfi_abs_imm_p(xav_i2(ins)), None), b0)
        }
        148 => {
            (xav_cfa_put(a0, d, (!al_truthy(&(dfx))), xav_cfi_has_p(a, 16, xav_i2(ins)), None), b0)
        }
        16 => {
            (xav_cfa_put(a0, d, (!(al_truthy(&(xav_amir_rrip_val_lbl_p(xav_i2(ins), code_lbls))))), None, None), b0)
        }
        15 => {
            (xav_cfa_put(a0, d, true, xav_amir_static_obj_lbl_p(xav_i2(ins), code_lbls), xav_amir_cfi_entry_lbl_p(xav_i2(ins), l2b)), b0)
        }
        11 | 14 => {
            (xav_amir_cfi_tag_a(ins, prev_ins, st, a, a0, dfx, code_lbls), xav_amir_cfi_tick_b(ins, b, b0))
        }
        12 => {
            (a0, xav_amir_cfi_tick_b(ins, b, b0))
        }
        24 | 27 | 163 => {
            ((if (d == xav_i2(ins)) { xav_cfa_put(a0, d, None, None, None) } else { a0 }), b0)
        }
        71 => {
            if (xav_i1(ins) == 328) {
                (a0, ((b & 4294967295) | al_wrap((xav_bit(xav_i2(ins)) << 32))))
            } else {
                (a0, b0)
            }
        }
        _ => {
            (a0, b0)
        }
    }
}

/// `cfa` word after `add d, imm` (11) or `lea d, [base+disp]` (14) over default `a0`: the static-object tag right
/// after its lea-rip (xav-amir-static-tag-p) is a static value (clean, static-derived), an allocation tag of a fresh
/// nursery object is a clean value unless it is the closure tag 4 (AIR never builds a closure inline), and
/// `lea d, [s+0]` copies s's F/S/E bits.
// local
fn xav_amir_cfi_tag_a(ins: Vec<Val>, prev_ins: Val, st: XaiAmirSt, a: i64, a0: i64, dfx: bool, code_lbls: XaiStrSet) -> i64 {
    let op = head(ins);
    let d = xav_i1(ins);
    let base = (if (op == 11) { d } else { xav_i2(ins) });
    let k = (if (op == 11) { xav_i2(ins) } else { xav_i3(ins) });
    if (!numberp(k)) {
        a0
    } else if al_truthy(&(xav_amir_static_tag_p(prev_ins, base, k, code_lbls))) {
        xav_cfa_put(a0, d, None, true, None)
    } else if ((!((al_at(st, 3) & xav_bit(base)) == 0)) && (k >= 1) && (k <= 6)) {
        xav_cfa_put(a0, d, (k == 4), None, None)
    } else if ((op == 14) && (k == 0)) {
        xav_cfa_put(a0, d, (if (!al_truthy(&(dfx))) { xav_cfi_has_p(a, 0, base) } else { None }), xav_cfi_has_p(a, 16, base), xav_cfi_has_p(a, 32, base))
    } else {
        a0
    }
}

/// `cfb` word after `sub d, imm` (12) over default `b0`: the sandbox fuel tick makes `d` a decremented fuel copy (FD)
/// when it held the current fuel (FL, never an earlier decrement: one tick, one subtraction) and `imm` is a positive
/// i32.
// local
fn xav_amir_cfi_tick_b(ins: Vec<Val>, b: i64, b0: i64) -> i64 {
    let d = xav_i1(ins);
    let k = xav_i2(ins);
    if ((head(ins) == 12) &&
        numberp(k) &&
        (!f64p(k)) &&
        (k >= 1) &&
        (k <= 2147483647) &&
        al_truthy(&(xav_cfi_has_p(b, 32, d)))) {
        xav_cfb_put(b0, d, None, None, None, true)
    } else {
        b0
    }
}

/// `(values cfa cfb)` after call `ins` (9 / 59) from state `st`: the caller-saved GPRs (rax, rcx, rdx, rsi, rdi,
/// r8..r11) lose every mark and become forged except the return registers (rax, and rdx/rcx/r8 after a user call that
/// may return several values), rt_tail_guard_chk passes rax through, and no fuel copy survives (the callee ticks it).
pub fn xav_amir_cfi_call(ins: Vec<Val>, st: XaiAmirSt) -> Val {
    let a = al_at(st, 14);
    let tgt = (if (head(ins) == 9) { xav_i1(ins) } else { None });
    let tgc = (tgt == "rt_tail_guard_chk");
    let wrs = (tgt == "rt_x64_wr_slow");
    let res = (if (al_truthy(&(tgc)) || al_truthy(&(wrs)) || (xav_amir_vec_scratch_size(tgt) > 0)) {
        0
    } else {
        1
    } | if (al_truthy(&(xav_mv_user_call_p(tgt))) &&
            (!(tgt == "rt_b_funcall")) &&
            (!(stringp(tgt) && al_truthy(&(xav_str_ends_with_p(tgt, "$f64")))))) {
        262
    } else {
        0
    });
    let c = (if al_truthy(&(wrs)) { 3072 } else { (if al_truthy(&(tgc)) { 4038 } else { 4039 }) });
    let c3 = (c | (al_wrap((c << 16)) | al_wrap((c << 32))));
    (((a & (c3 ^ -1)) | (c & (res ^ -1))), ((al_at(st, 15) & 4294967295) & ((c | al_wrap((c << 16))) ^ -1)))
}

/// Drop bit 4 (`G`) from every `cfm` word outside the live GC-scanned root window `[ea = -8*(nslots+2), -24]` across a
/// call: unscanned frame slots are not updated by a moving GC, so a closure pointer in them may be stale after a call.
// local
fn xav_cfm_call_drop_g(m: Val, framed: bool, nslots: i64) -> Val {
    if (m.is_none() || al_eq(m, sym("all"))) {
        m
    } else if ((!al_truthy(&(framed))) || (nslots <= 0)) {
        xav_cfm_drop_g(m, map_keys(m), m)
    } else {
        let lo = al_wrap((-8 * al_wrap((nslots + 2))));
        let res = al_map_fold((|acc, k: i64, v: i64| {
            if (((v & 4) == 0) || ((k >= lo) && (k <= -24))) {
                acc
            } else if (v == 4) {
                map_del(acc, k)
            } else {
                map_put(acc, k, (v & 3))
            }
        }), m, m);
        if (res.len() == 0) {
            None
        } else {
            res
        }
    }
}

/// `(values cfa cfb cfm cfe)` (slots 14..17) after `ins` stepped from `st`, folded into the step's single post-state
/// allocation (xav-amir-mk-stf): `sw` packs the GPR read (bits 0..15) and write (bits 16..31) masks of `ins`, and
/// `fxp` / `nvk` are the post-step fixnum mask and value kinds (xav-amir-cfi-regs, xav-amir-cfi-call,
/// xav-amir-cfi-store-map, xav-amir-cfi-env-step). A call clobbers r10, so no Q copy or WR code word survives it, and
/// any guarded-closure bit on an unscanned frame slot is cleared.
pub fn xav_amir_cfi_words(ins: Vec<Val>, prev_ins: Val, st: XaiAmirSt, sw: i64, fxp: i64, nvk: i64, l2b: XaiStrIntMap, code_lbls: XaiStrSet) -> Val {
    let op = head(ins);
    if ((op == 9) || (op == 59)) {
        let (a, b) = xav_amir_cfi_call(ins, st);
        let wrs = ((op == 9) && (xav_i1(ins) == "rt_x64_wr_slow"));
        let m0 = if al_truthy(&(wrs)) {
            al_at(st, 16)
        } else {
            xav_cfm_call_drop_g(al_at(st, 16), xav_flag_pm(al_at(st, 2), 1), al_at(st, 1))
        };
        let m1 = if ((op == 9) && stringp(xav_i1(ins)) && (xav_amir_vec_scratch_size(xav_i1(ins)) > 0)) {
            {
                let be = xav_fp_base_ea(7, al_at(st, 0), xav_flag_pm(al_at(st, 2), 1), al_at(st, 10));
                if numberp(be) {
                    xav_cfm_store(m0, be, 16, -1)
                } else {
                    sym("all")
                }
            }
        } else {
            m0
        };
        (a, b, m1, 0)
    } else {
        let wmask = ((sw >> 16) & 65535);
        let (a, b) = if ((wmask == 0) && (!al_truthy(&(xav_amir_cfi_regs_op_p(op))))) {
    (al_at(st, 14), al_at(st, 15))
} else {
    xav_amir_cfi_regs(ins, prev_ins, st, fxp, nvk, (sw & 65535), wmask, l2b, code_lbls)
};
        (a, b, xav_amir_cfi_store_map(ins, st, al_at(st, 14)), xav_amir_cfi_env_step(ins, st, wmask, b))
    }
}

/// True when xav-amir-cfi-regs gives opcode `op` its own transfer arm; any other instruction that writes no GPR leaves
/// the `cfa` and `cfb` words unchanged, so xav-amir-cfi-words skips the call for it.
// local
fn xav_amir_cfi_regs_op_p(op: i64) -> bool {
    match op {
        1 | 76 | 2 | 44 | 187 | 72 | 73 | 74 | 19 | 70 | 4 | 148 | 16 | 15 | 11 | 14 | 12 | 24 | 27 | 163 | 71 => {
            true
        }
        _ => {
            None
        }
    }
}

/// True when GPR `s` holds the value of r10 in environment word `e` (r10 itself or a Q copy).
// local
fn xav_cfe_r10_p(e: i64, s: Val) -> bool {
    if al_truthy(&(fixnump(s))) {
        ((s >= 0) && ((s < 16) && ((s == 10) || (!((e & xav_bitm(s)) == 0)))))
    } else {
        None
    }
}

/// Environment word (slot 17) after non-call `ins` from `st` (`wmask` its GPR write mask, `nb` the post-step `cfb`):
/// a write that may change r10 empties Q and WR (`mov r10, s` / `lea r10, [s+0]` of a register outside Q restarts Q
/// as {s}; a copy from r10 or a Q register, or a cmov between two of them, keeps r10's value); a copy of r10 or a Q
/// register joins Q, any other write leaves it; a copy keeps the WR mark of its source, a cmov only when both sides
/// carry it, and `mov d, [c+4]` of a guarded closure `c` (a W code word, xav-amir-cfi-load-dst) is WR when `c` is
/// r10 or in Q. WR stays a subset of the post-step W marks, and EN survives only while r10 keeps its value.
pub fn xav_amir_cfi_env_step(ins: Vec<Val>, st: XaiAmirSt, wmask: i64, nb: i64) -> i64 {
    let ew = al_at(st, 17);
    if (wmask == 0) {
        if ((ew < 4294967296) || ((xav_gpr_write_superset(ins) & 1024) == 0)) {
            ew
        } else {
            (ew & 4294967295)
        }
    } else {
        let op = head(ins);
        let en = (ew & 4294967296);
        let e = (ew & 65535);
        let wr = ((ew >> 16) & 65535);
        let cp = ((op == 1) || ((op == 14) && (xav_i3(ins) == 0)));
        let d = (if al_truthy(&(cp)) { xav_i1(ins) } else { (if (op == 76) { xav_i2(ins) } else { (if (op == 2) { xav_i1(ins) } else { -1 }) }) });
        let s = (if al_truthy(&(cp)) { xav_i2(ins) } else { (if (op == 76) { xav_i3(ins) } else { (if (op == 2) { xav_i2(ins) } else { -1 }) }) });
        let s_r10 = xav_cfe_r10_p(e, s);
        let keep = ((wmask ^ -1) & 65535);
        let e1 = (e & keep);
        let wr1 = (wr & keep);
        if (!((wmask & 1024) == 0)) {
            if ((al_truthy(&(cp)) || (op == 76)) && (d == 10) && al_truthy(&(s_r10))) {
                (ew & (4294967296 | (65535 | (nb & 4294901760))))
            } else if (al_truthy(&(cp)) && (d == 10) && al_truthy(&(fixnump(s))) && (s >= 0) && (s < 16)) {
                xav_bitm(s)
            } else {
                0
            }
        } else if (al_truthy(&(cp)) && al_truthy(&(fixnump(d))) && (d >= 0) && (d < 16)) {
            (en | ((if al_truthy(&(s_r10)) { (e1 | xav_bitm(d)) } else { e1 }) | al_wrap((((wr1 | if (al_truthy(&(fixnump(s))) && (s >= 0) && (s < 16) && (!((wr & xav_bitm(s)) == 0))) {
                xav_bitm(d)
            } else {
                0
            }) & (nb >> 16)) << 16))))
        } else if ((op == 76) && al_truthy(&(fixnump(d))) && (d >= 0) && (d < 16)) {
            (en | ((if (al_truthy(&(s_r10)) && (!((e & xav_bitm(d)) == 0))) { (e1 | xav_bitm(d)) } else { e1 }) | al_wrap((((wr1 | if (al_truthy(&(fixnump(s))) &&
                    (s >= 0) &&
                    (s < 16) &&
                    (!((wr & xav_bitm(s)) == 0)) &&
                    (!((wr & xav_bitm(d)) == 0))) {
                xav_bitm(d)
            } else {
                0
            }) & (nb >> 16)) << 16))))
        } else if ((op == 2) &&
            (xav_i3(ins) == 4) &&
            al_truthy(&(s_r10)) &&
            al_truthy(&(fixnump(d))) &&
            (d >= 0) &&
            (d < 16)) {
            (en | (e1 | al_wrap((((wr1 | xav_bitm(d)) & (nb >> 16)) << 16))))
        } else {
            (en | (e1 | al_wrap(((wr1 & (nb >> 16)) << 16))))
        }
    }
}

/// Indirect transfer check of target GPR `tr` (`what` names the transfer) under `cfa`/`cfb`/`cfe` words `a`/`b`/`e`:
/// "" when it holds the exact address of a user function entry, or the code word of a guarded closure that is
/// bit-identical to r10 (WR: the callee reads its captured values from the closure in r10, so the environment must be
/// the very closure the code word came from, not another guarded closure) while r10 is a guarded closure; else why not.
// local
fn xav_amir_cfi_tgt_err(tr: i64, a: i64, b: i64, e: i64, what: String) -> String {
    if al_truthy(&(xav_cfi_has_p(a, 32, tr))) {
        ""
    } else if (al_truthy(&(xav_cfi_has_p(b, 16, tr))) &&
        al_truthy(&(xav_cfi_has_p(b, 0, 10))) &&
        al_truthy(&(xav_cfi_has_p(e, 16, tr)))) {
        ""
    } else if (al_truthy(&(xav_cfi_has_p(b, 16, tr))) && al_truthy(&(xav_cfi_has_p(b, 0, 10)))) {
        concat(what, " through ", xav_reg_name(tr), " with the code word of a guarded closure other than the closure", " environment r10 (mixed closure code word and environment)")
    } else if al_truthy(&(xav_cfi_has_p(b, 16, tr))) {
        concat(what, " through ", xav_reg_name(tr), " with a closure environment r10 that is not a guarded closure")
    } else {
        concat("unverified ", what, " target ", xav_reg_name(tr), ": not the code word of a tag-4-guarded closure nor a function entry address")
    }
}

/// rt_b_funcall / rt_b_apply check: "" unless the staged argv[0] (the closure, a counted frame word at the frame
/// pointer in rsi, verified by xav-amir-staged-window-err) may be forged.
// local
fn xav_amir_cfi_argv0_err(st: XaiAmirSt, tgt: String) -> String {
    let fpm = al_at(st, 10);
    let be = (if (fpm.len() == 0) { None } else { al_map_get_or(fpm, 6, None) });
    if (!(al_truthy(&(xav_amir_staged_cnt_pos_p(st, 7))))) {
        ""
    } else if (!numberp(be)) {
        concat("closure dispatcher ", tgt, " argv[0] is not a tracked frame word")
    } else if (!((xav_cfm_get(al_at(st, 16), be) & 1) == 0)) {
        concat("closure dispatcher ", tgt, " called with a forged closure in argv[0]")
    } else {
        ""
    }
}

/// CFI sink kind of a direct transfer target `tgt`, one length dispatch instead of a chain of string compares: 1
/// rt_tail_guard, 2 rt_call_clo / rt_call_clo_vec, 3 rt_alloc_clo, 4 rt_b_funcall / rt_b_apply, 5 a runtime routine
/// calling the closure in rdi, 6 one calling the closures in rdi and rsi (xav-amir-rt-clo-arg-mask), 7 rt_f16_widen_v
/// (needs half selector + cfm taint), 8 rt_f16_narrow_v / rt_fma_soft_v* (needs cfm taint), 0 anything else.
pub fn xav_amir_cfi_rt_kind(tgt: Val) -> i64 {
    if (!(stringp(tgt) && al_truthy(&(string_eq_at(tgt, 0, "rt_"))))) {
        0
    } else {
        match tgt.len() {
            9 => {
                if (tgt == "rt_b_pmap") {
                    5
                } else {
                    0
                }
            }
            10 => {
                if (tgt == "rt_b_apply") {
                    4
                } else if (tgt == "rt_b_spawn") {
                    5
                } else if (tgt == "rt_b_pfold") {
                    6
                } else {
                    0
                }
            }
            11 => {
                if (tgt == "rt_call_clo") {
                    2
                } else if (tgt == "rt_b_xa_try") {
                    5
                } else if (tgt == "rt_acr_pmap") {
                    5
                } else if (tgt == "rt_b_future") {
                    5
                } else {
                    0
                }
            }
            12 => {
                if (tgt == "rt_alloc_clo") {
                    3
                } else if (tgt == "rt_b_funcall") {
                    4
                } else if (tgt == "rt_acr_spawn") {
                    5
                } else if (tgt == "rt_acr_pfold") {
                    6
                } else {
                    0
                }
            }
            13 => {
                if (tgt == "rt_tail_guard") {
                    1
                } else if (tgt == "rt_b_map_fold") {
                    5
                } else if (tgt == "rt_b_pmap_vec") {
                    5
                } else if (tgt == "rt_acr_future") {
                    5
                } else {
                    0
                }
            }
            14 => {
                if (tgt == "rt_f16_widen_v") {
                    7
                } else {
                    0
                }
            }
            15 => {
                if (tgt == "rt_call_clo_vec") {
                    2
                } else if (tgt == "rt_acr_pmap_vec") {
                    5
                } else if (tgt == "rt_f16_narrow_v") {
                    8
                } else {
                    0
                }
            }
            17 => {
                if ((tgt == "rt_fma_soft_v2f64") || (tgt == "rt_fma_soft_v4f32")) {
                    8
                } else {
                    0
                }
            }
            _ => {
                0
            }
        }
    }
}

/// CFI and fuel sink check of `ins` in state `st` (before it; `jtbl-last` marks a verified jump-table dispatch): every
/// indirect call or jump (call-r, jmp-r, rt_tail_guard's r11) goes to a guarded closure's code word or a function
/// entry, the closure dispatchers get an unforged closure (rt_call_clo* in rdi, rt_b_funcall / rt_b_apply in argv[0],
/// the closure arguments of xav-amir-rt-clo-arg-mask), rt_alloc_clo gets a function entry, and gs:[328] only ever
/// receives the current fuel minus a positive immediate.
pub fn xav_amir_cfi_sink_err(ins: Vec<Val>, st: XaiAmirSt, jtbl_last: bool) -> String {
    let op = head(ins);
    let a = al_at(st, 14);
    let b = al_at(st, 15);
    if ((op == 59) || (op == 60)) {
        if ((op == 60) && al_truthy(&(jtbl_last))) {
            ""
        } else {
            xav_amir_cfi_tgt_err(xav_i1(ins), a, b, al_at(st, 17), (if (op == 59) { "call-r" } else { "jmp-r" }))
        }
    } else if ((op == 71) && (xav_i1(ins) == 328)) {
        if al_truthy(&(xav_cfi_has_p(b, 48, xav_i2(ins)))) {
            ""
        } else {
            "sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        }
    } else if (!((op == 5) || (op == 6) || (op == 7) || (op == 8) || (op == 9))) {
        ""
    } else {
        let tgt = (if ((op == 5) || (op == 6)) { xav_i2(ins) } else { xav_i1(ins) });
        let k = xav_amir_cfi_rt_kind(tgt);
        match k {
            0 | 7 | 8 => {
                ""
            }
            1 => {
                xav_amir_cfi_tgt_err(11, a, b, al_at(st, 17), "rt_tail_guard")
            }
            2 => {
                if al_truthy(&(xav_amir_cfi_elig_p(st, 7))) {
                    ""
                } else {
                    concat("closure dispatcher ", tgt, " called with a forged closure value in rdi")
                }
            }
            3 => {
                if al_truthy(&(xav_cfi_has_p(a, 32, 7))) {
                    ""
                } else {
                    "rt_alloc_clo code pointer rdi is not the address of a user function entry"
                }
            }
            4 => {
                xav_amir_cfi_argv0_err(st, tgt)
            }
            _ => {
                if (!(al_truthy(&(xav_amir_cfi_elig_p(st, 7))))) {
                    concat("runtime routine ", tgt, " called with a forged closure value in rdi")
                } else if ((k == 6) && (!(al_truthy(&(xav_amir_cfi_elig_p(st, 6)))))) {
                    concat("runtime routine ", tgt, " called with a forged closure value in rsi")
                } else {
                    ""
                }
            }
        }
    }
}

/// Successor entered when the closure tag test ending block `[s, e)` (last instruction `i0`) matched (ZF=1: the
/// fallthrough of `ne`, the local target of `e`), or -1.
// local
fn xav_amir_clo_match_blk(i0: Vec<Val>, l2b: XaiStrIntMap, fall_blk: i64) -> i64 {
    let tgt = xav_i2(i0);
    let tk = xav_lbl_key(tgt);
    let tb = (if l2b.contains_key(tk) { l2b.get(tk) } else { -1 });
    if (!((head(i0) == 5) || (head(i0) == 6))) {
        -1
    } else if ((xav_i1(i0) == "ne") &&
        (al_truthy(&(xav_trap_label_p(tgt))) || ((tb >= 0) && (!(tb == fall_blk))))) {
        fall_blk
    } else if ((xav_i1(i0) == "e") && (tb >= 0) && (!(tb == fall_blk))) {
        tb
    } else {
        -1
    }
}

/// True when the last write to GPR `c` in `imap[s..i)` is a constant whose low 3 bits are not the closure tag 4 (so a
/// tag-4 test of it never matches), scanning back with the fail-closed write superset.
// local
fn xav_amir_clo_const_p(imap: XaiInstVec, s: i64, i: i64, c: i64) -> bool {
    if (i < s) {
        None
    } else {
        let ins = al_at(imap, i);
        if ((xav_gpr_write_superset(ins) & xav_bit(c)) == 0) {
            xav_amir_clo_const_p(imap, s, al_wrap((i - 1)), c)
        } else if ((head(ins) == 4) && (xav_i1(ins) == c) && numberp(xav_i2(ins)) && (!f64p(xav_i2(ins)))) {
            (!(al_mod(xav_i2(ins), 8) == 4))
        } else {
            None
        }
    }
}

/// Closure tag guard ending block `[s, e)` (`eq0` / `slots0` the copy partition and rbp-slot equalities at its entry,
/// xav-amir-copy-eq): nil, or `(blk reg mask base disp drop eq-slots)` for the successor `blk` entered when the low 3 bits
/// matched the tag 4. Register forms `(14 t c -4) (13 t 7) (5|6 cc L)` and `(1 t c) (31 t 7) (10 t 4) (5|6 cc L)` test c
/// (`reg`; `mask` the GPRs and `eq-slots` the rbp frame slots then bit-identical to it); `(2 t base disp) (31 t 7)
/// (10 t 4) (5|6 cc L)` and `(3 base disp t) (31 t 7) (10 t 4) (5|6 cc L)` test a frame word (`reg` -1); `drop` is t when
/// c is a block-local constant whose low bits are not 4, so the matching edge is never taken.
pub fn xav_amir_clo_guard_info(imap: XaiInstVec, s: i64, e: i64, l2b: XaiStrIntMap, fall_blk: i64, eq0: Val, slots0: XaiIntIntMap) -> Val {
    if (al_wrap((e - s)) < 3) {
        None
    } else {
        let i0 = al_at(imap, al_wrap((e - 1)));
        let i1 = al_at(imap, al_wrap((e - 2)));
        let i2 = al_at(imap, al_wrap((e - 3)));
        let i3 = (if (al_wrap((e - 4)) >= s) { al_at(imap, al_wrap((e - 4))) } else { vec![-1] });
        let lea_p = if (head(i2) == 14) {
            if (xav_i3(i2) == -4) {
                if (head(i1) == 13) {
                    if (xav_i2(i1) == 7) {
                        if (xav_i1(i1) == xav_i1(i2)) {
                            (if al_truthy(&(fixnump(xav_i2(i2)))) { (!(xav_i1(i2) == xav_i2(i2))) } else { None })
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
        let and_p = if (!al_truthy(&(lea_p))) {
            if (head(i1) == 10) {
                if (xav_i2(i1) == 4) {
                    if (head(i2) == 31) {
                        if (xav_i2(i2) == 7) {
                            if (xav_i1(i1) == xav_i1(i2)) {
                                if ((head(i3) == 1) || (head(i3) == 2)) {
                                    if (xav_i1(i3) == xav_i1(i2)) {
                                        (if al_truthy(&(fixnump(xav_i2(i3)))) { (!(xav_i1(i3) == xav_i2(i3))) } else { None })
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
        };
        let st_p = if (!al_truthy(&(lea_p))) {
            if (!al_truthy(&(and_p))) {
                if (head(i1) == 10) {
                    if (xav_i2(i1) == 4) {
                        if (head(i2) == 31) {
                            if (xav_i2(i2) == 7) {
                                if (xav_i1(i1) == xav_i1(i2)) {
                                    if (head(i3) == 3) {
                                        if (xav_i3(i3) == xav_i1(i2)) {
                                            if al_truthy(&(fixnump(xav_i1(i3)))) {
                                                if (!(xav_i1(i3) == xav_i3(i3))) {
                                                    {
                                                        let tr = xav_i3(i3);
                                                        if al_truthy(&(fixnump(tr))) {
                                                            (
                                                                (tr >= 0) &&
                                                                ((tr < 16) && ((!(tr == 4)) && ((!(tr == 5)) && ((!(tr == 12)) && (!(tr == 13))))))
                                                            )
                                                        } else {
                                                            None
                                                        }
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
        };
        let blk = if (al_truthy(&(lea_p)) || al_truthy(&(and_p)) || al_truthy(&(st_p))) {
            xav_amir_clo_match_blk(i0, l2b, fall_blk)
        } else {
            -1
        };
        if (blk < 0) {
            None
        } else if (al_truthy(&(and_p)) && (head(i3) == 2)) {
            vec![blk, -1, 0, xav_i2(i3), xav_i3(i3), None, None]
        } else if al_truthy(&(st_p)) {
            vec![
                blk,
                -1,
                0,
                xav_i1(i3),
                xav_i2(i3),
                xav_amir_clo_const_p(imap, s, al_wrap((e - 5)), xav_i3(i3)),
                None
            ]
        } else {
            let c = xav_i2((if al_truthy(&(lea_p)) { i2 } else { i3 }));
            let lim = al_wrap((e - (if al_truthy(&(lea_p)) { 3 } else { 4 })));
            let (vids, slots1) = xav_slot_eq_sim(imap, s, al_wrap((e - 1)), eq0, slots0);
            let v = al_map_get_or(vids, c, c);
            let gm = (xav_vid_match_mask_loop(vids, v, v, 0, 0) & 53199);
            vec![
                blk,
                c,
                gm,
                0,
                0,
                xav_amir_clo_const_p(imap, s, al_wrap((lim - 1)), c),
                xav_slot_eq_match_list(slots1, (gm | xav_bit(c)))
            ]
        }
    }
}

/// Mark every eligible rbp frame slot in `disps` (proven bit-identical to the guarded register) with bit 4 (`G`) in `m`.
// local
fn xav_amir_mark_eq_slots(st: XaiAmirSt, disps: XaiIntList, m: Val) -> Val {
    if disps.is_none() {
        m
    } else {
        let disp = head(disps);
        if al_truthy(&(xav_amir_cfi_slot_elig_p(st, 5, disp))) {
            let k = xav_amir_cfi_mem_key(st, 5, disp);
            xav_amir_mark_eq_slots(st, tail(disps), (if numberp(k) { xav_cfm_put(m, k, (xav_cfm_get(m, k) | 4)) } else { m }))
        } else {
            xav_amir_mark_eq_slots(st, tail(disps), m)
        }
    }
}

/// True when the aligned frame word at `[base+disp]` of state `st` may hold a real closure: an unforged memory-map
/// word holding a tagged value (no raw, uninitialized, allocation or call-clobbered slot tag) in a framed function.
// local
fn xav_amir_cfi_slot_elig_p(st: XaiAmirSt, base: i64, disp: Val) -> bool {
    let framed = xav_flag_pm(al_at(st, 2), 1);
    let be = xav_fp_base_ea(base, al_at(st, 0), framed, al_at(st, 10));
    if al_truthy(&(framed)) {
        if numberp(be) {
            if numberp(disp) {
                if (disp >= -1000000000) {
                    if (disp <= 1000000000) {
                        {
                            let ea = al_wrap((be + disp));
                            let tag = xav_rs_get(al_at(st, 6), al_wrap((ea + 8)));
                            (
                                ((ea & 7) == 0) &&
                                (
                                    (al_wrap((ea + 8)) <= -16) &&
                                    (
                                        ((xav_cfm_get(al_at(st, 16), ea) & 5) == 0) &&
                                        (tag.is_none() || (al_eq(tag, sym("nfx")) || al_eq(tag, sym("nfx-nil"))))
                                    )
                                )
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
}

/// Apply closure guard `gi` (xav-amir-clo-guard-info) to `edges`: the matching edge into `(car gi)` is dropped when it is
/// never taken, otherwise a closure-eligible guarded register, its register copies, and its bit-identical eligible rbp
/// frame slots become guarded closures (G), and a guarded eligible frame word is marked guarded (memory-map bit 4).
pub fn xav_amir_mark_clo_edges(edges: XaiEdgeList, gi: Val, acc: XaiEdgeList) -> XaiEdgeList {
    if edges.is_none() {
        reverse(acc)
    } else {
        let ed = head(edges);
        let st = tail(ed);
        let c = nth(1, gi);
        if (!(head(ed) == head(gi))) {
            xav_amir_mark_clo_edges(tail(edges), gi, cons(ed, acc))
        } else if al_truthy(&(nth(5, gi))) {
            xav_amir_mark_clo_edges(tail(edges), gi, acc)
        } else if ((c >= 0) && al_truthy(&(xav_amir_cfi_elig_p(st, c)))) {
            let gm = (nth(2, gi) | xav_bit(c));
            let q = (if ((gm & 1024) == 0) { 0 } else { (gm & (1024 ^ 65535)) });
            let m2 = xav_amir_mark_eq_slots(st, nth(6, gi), al_at(st, 16));
            xav_amir_mark_clo_edges(tail(edges), gi, cons(
                cons(head(ed), xav_amir_st_cfie(st, al_at(st, 14), (al_at(st, 15) | gm), m2, (al_at(st, 17) | q))),
                acc
            ))
        } else if ((c < 0) && al_truthy(&(xav_amir_cfi_slot_elig_p(st, nth(3, gi), nth(4, gi))))) {
            let k = xav_amir_cfi_mem_key(st, nth(3, gi), nth(4, gi));
            xav_amir_mark_clo_edges(tail(edges), gi, cons(
                cons(
                    head(ed),
                    xav_amir_st_cfi(st, al_at(st, 14), al_at(st, 15), xav_cfm_put(al_at(st, 16), k, (xav_cfm_get(al_at(st, 16), k) | 4)))
                ),
                acc
            ))
        } else {
            xav_amir_mark_clo_edges(tail(edges), gi, cons(ed, acc))
        }
    }
}

/// True when the user function `lbl` of this dump reads r10 on entry (its live-on-entry mask, rt-tbls slot 7, computed
/// by xav-amir-compute-interproc): a closure body that takes its captured values from the closure in r10. A function of
/// another unit is verified there, against the same rule for its own callers.
// local
fn xav_amir_env_reader_p(lbl: Val, rt_tbls: Val) -> bool {
    let amap = xav_rt_tbl(rt_tbls, 7, None);
    (
        stringp(lbl) &&
        ((!amap.is_none()) && (amap.contains_key(lbl) && (!((amap.get(lbl) & 1024) == 0))))
    )
}

/// Label that the same-block `lea-rip` feeding GPR `r` at `imap[i]` (scanning back at most `rem` instructions through
/// `mov` and `lea r, [s+0]` copies) materialized, or nil when a label, call, other write or the scan limit comes first.
// local
fn xav_amir_lrip_src(imap: XaiInstVec, i: i64, r: i64, rem: i64) -> Val {
    if ((i < 0) || (rem < 0)) {
        None
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        if ((op == 0) || (op == 9) || (op == 59)) {
            None
        } else if ((xav_gpr_write_superset(ins) & xav_bit(r)) == 0) {
            xav_amir_lrip_src(imap, al_wrap((i - 1)), r, al_wrap((rem - 1)))
        } else if ((op == 15) && (xav_i1(ins) == r) && stringp(xav_i2(ins))) {
            xav_i2(ins)
        } else if ((op == 1) && (xav_i1(ins) == r) && al_truthy(&(fixnump(xav_i2(ins))))) {
            xav_amir_lrip_src(imap, al_wrap((i - 1)), xav_i2(ins), al_wrap((rem - 1)))
        } else if ((op == 14) && (xav_i1(ins) == r) && al_truthy(&(fixnump(xav_i2(ins)))) && (xav_i3(ins) == 0)) {
            xav_amir_lrip_src(imap, al_wrap((i - 1)), xav_i2(ins), al_wrap((rem - 1)))
        } else {
            None
        }
    }
}

/// Immediate last stored into GPR `r` before `imap[i]` within the same straight-line block, following plain `mov` and
/// `lea r, [s+0]` copies up to `rem` instructions back, or nil when a label, call, other write, or the limit comes first.
// local
fn xav_amir_const_copy_src(imap: XaiInstVec, i: i64, r: i64, rem: i64) -> Val {
    if ((i < 0) || (rem < 0)) {
        None
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        if ((op == 0) || (op == 9) || (op == 59)) {
            None
        } else if ((xav_gpr_write_superset(ins) & xav_bit(r)) == 0) {
            xav_amir_const_copy_src(imap, al_wrap((i - 1)), r, al_wrap((rem - 1)))
        } else if ((op == 4) && (xav_i1(ins) == r) && al_truthy(&(fixnump(xav_i2(ins))))) {
            xav_i2(ins)
        } else if (((op == 24) || (op == 27) || (op == 163)) && (xav_i1(ins) == r) && (xav_i2(ins) == r)) {
            0
        } else if ((op == 1) && (xav_i1(ins) == r) && al_truthy(&(fixnump(xav_i2(ins))))) {
            xav_amir_const_copy_src(imap, al_wrap((i - 1)), xav_i2(ins), al_wrap((rem - 1)))
        } else if ((op == 14) && (xav_i1(ins) == r) && al_truthy(&(fixnump(xav_i2(ins)))) && (xav_i3(ins) == 0)) {
            xav_amir_const_copy_src(imap, al_wrap((i - 1)), xav_i2(ins), al_wrap((rem - 1)))
        } else {
            None
        }
    }
}

/// True when `rt_f16_widen_v`'s `half` selector in `rsi` (reg 6) is proven in `{0, 1}` via a same-block constant/copy
/// or an active unsigned upper bound `<= 2`, bounding `[buf + (half << 3) .. +8)` inside the 16-byte scratch buffer.
// local
fn xav_amir_half_ok_p(st: XaiAmirSt, imap: XaiInstVec, idx: i64) -> bool {
    let h = xav_amir_const_copy_src(imap, al_wrap((idx - 1)), 6, 64);
    al_or(
        (if al_truthy(&(fixnump(h))) { ((h == 0) || (h == 1)) } else { None }),
        || ((!((al_at(st, 12) & 64) == 0)) && ((al_at(st, 11)).get(6) <= 2))
    )
}

/// Closure-environment check of transfer `ins` at `idx` of function `fn-name` in state `st`: a user function that reads
/// r10 on entry (xav-amir-env-reader-p) takes its captured values from the closure in r10, which holds them only when it
/// is the closure the body was allocated for, the one whose code word an indirect closure transfer jumps through
/// (xav-amir-cfi-tgt-err). Any other entry is refused: a direct call or jump naming the reader, and an indirect
/// transfer through an exact entry address (E, resolved to its same-block lea-rip by xav-amir-lrip-src, unresolved
/// while the dump has a reader: fail closed), except a self transfer whose r10 is still its entry closure (EN).
/// Also verifies that `rt_f16_widen_v`'s `half` selector in `rsi` is proven in `{0, 1}`.
pub fn xav_amir_cfi_env_err(ins: Vec<Val>, st: XaiAmirSt, imap: XaiInstVec, rt_tbls: Val, idx: i64, fn_name: String) -> String {
    let op = head(ins);
    let tgt = (if ((op == 7) || (op == 8) || (op == 9)) { xav_i1(ins) } else { (if ((op == 5) || (op == 6)) { xav_i2(ins) } else { None }) });
    let ireg = (if ((op == 59) || (op == 60)) { xav_i1(ins) } else { (if (tgt == "rt_tail_guard") { 11 } else { -1 }) });
    let lbl = (if (stringp(tgt) && (!(al_truthy(&(string_eq_at(tgt, 0, "rt_")))))) { tgt } else { (if (al_truthy(&(fixnump(ireg))) &&
        (ireg >= 0) &&
        al_truthy(&(xav_cfi_has_p(al_at(st, 14), 32, ireg))) &&
        ((xav_rt_tbl(rt_tbls, 12, HashMap::new())).len() > 0)) { {
        let l = xav_amir_lrip_src(imap, al_wrap((idx - 1)), ireg, 24);
        if l.is_none() {
            sym("unknown")
        } else {
            l
        }
    } } else { None }) });
    if (tgt == "rt_f16_widen_v") {
        if al_truthy(&(xav_amir_half_ok_p(st, imap, idx))) {
            ""
        } else {
            "rt_f16_widen_v half selector in rsi is not proven in {0, 1}"
        }
    } else if (!(al_eq(lbl, sym("unknown")) ||
        (stringp(lbl) && al_truthy(&(xav_amir_env_reader_p(lbl, rt_tbls)))))) {
        ""
    } else if ((lbl == fn_name) && al_truthy(&(xav_cfe_en_p(al_at(st, 17))))) {
        ""
    } else {
        concat("function ", (if stringp(lbl) { lbl } else { "<indirect entry>" }), " reads r10 as its closure environment but is entered ", xav_amir_env_entry_why(st, (lbl == fn_name)))
    }
}

/// Why state `st` may not enter a function that reads r10 on entry (xav-amir-cfi-env-err; `self-p` a self transfer,
/// the edge back into its entry block included): the existing guard and static-record reasons first, then the
/// identity reason (another closure, even a guarded one, may hold fewer captured slots than the body reads).
// local
fn xav_amir_env_entry_why(st: XaiAmirSt, self_p: bool) -> String {
    if (!(al_truthy(&(xav_cfi_has_p(al_at(st, 15), 0, 10))))) {
        "with an r10 that is not a guarded closure"
    } else if al_truthy(&(xav_cfi_has_p(al_at(st, 14), 16, 10))) {
        "with a static closure record in r10 (no captured slots)"
    } else if al_truthy(&(self_p)) {
        "again with an r10 other than its unmodified entry closure"
    } else {
        "directly, not through the code word of its own closure (another closure may hold fewer captured slots)"
    }
}

/// Immediate the last same-block write of GPR `r` before `imap[i]` stored (`mov r, imm`, or a zeroing `xor` / `sub r,
/// r`; scanning back at most `rem` instructions), or nil when a label, call, any other write or the limit comes first.
// local
fn xav_amir_const_src(imap: XaiInstVec, i: i64, r: i64, rem: i64) -> Val {
    if ((i < 0) || (rem < 0)) {
        None
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        if ((op == 0) || (op == 9) || (op == 59)) {
            None
        } else if ((xav_gpr_write_superset(ins) & xav_bit(r)) == 0) {
            xav_amir_const_src(imap, al_wrap((i - 1)), r, al_wrap((rem - 1)))
        } else if ((op == 4) && (xav_i1(ins) == r) && al_truthy(&(fixnump(xav_i2(ins))))) {
            xav_i2(ins)
        } else if (((op == 24) || (op == 27) || (op == 163)) && (xav_i1(ins) == r) && (xav_i2(ins) == r)) {
            0
        } else {
            None
        }
    }
}

/// Number of SysV argument registers (rdi, rsi, rdx, rcx, r8, r9 in order) up to the last one GPR mask `m` holds: the
/// arity a closure body with live-on-entry mask `m` must declare.
pub fn xav_amir_arity_need(m: i64) -> i64 {
    if (!((m & 512) == 0)) {
        6
    } else if (!((m & 256) == 0)) {
        5
    } else if (!((m & 2) == 0)) {
        4
    } else if (!((m & 4) == 0)) {
        3
    } else if (!((m & 64) == 0)) {
        2
    } else if (!((m & 128) == 0)) {
        1
    } else {
        0
    }
}

/// Capture-count and arity check of a transfer to rt_alloc_clo at `idx` of `imap` from state `st`: the closure body it
/// allocates for (the same-block lea-rip of rdi, xav-amir-lrip-src) reads `k` captured slots of its environment (rt-tbls
/// slot 12, xav-amir-env-extents; 0 when it reads none), so `nenv` in rdx must be a same-block constant of at least `k`
/// (xav-amir-const-src); and it reads the argument registers of its live-on-entry mask (rt-tbls slot 7), so the arity
/// in rsi must be a same-block constant covering them (a negative one never passes an arity guard): a guarded closure
/// call trusts the arity word for the registers it passes (xav-amir-clo-arity-mask). An rdi that is no exact entry
/// address is xav-amir-cfi-sink-err's to refuse; an unresolved one, an unbounded extent and a body the dump does not
/// define (but in Tier A another unit's export) fail closed.
// local
fn xav_amir_alloc_clo_err(st: XaiAmirSt, imap: XaiInstVec, idx: i64, rt_tbls: Val) -> String {
    if (!(al_truthy(&(xav_cfi_has_p(al_at(st, 14), 32, 7))))) {
        ""
    } else {
        let lbl = xav_amir_lrip_src(imap, al_wrap((idx - 1)), 7, 64);
        let ext = xav_rt_tbl(rt_tbls, 12, HashMap::new());
        let amap = xav_rt_tbl(rt_tbls, 7, HashMap::new());
        let k = (if (!stringp(lbl)) { 0 } else { (if ext.contains_key(lbl) { ext.get(lbl) } else { 0 }) });
        let need = (if (stringp(lbl) && amap.contains_key(lbl)) { xav_amir_arity_need(amap.get(lbl)) } else { 0 });
        let arity = (if (need > 0) { xav_amir_const_src(imap, al_wrap((idx - 1)), 6, 64) } else { 0 });
        let nenv = (if (k > 0) { xav_amir_const_src(imap, al_wrap((idx - 1)), 2, 64) } else { 0 });
        if (!stringp(lbl)) {
            "rt_alloc_clo code pointer rdi is not a same-block lea-rip of a function entry"
        } else if ((!amap.contains_key(lbl)) &&
            (al_truthy(&(xav_rt_strict_unpriv_p(rt_tbls))) || al_truthy(&(xav_amir_fn_same_unit_p(lbl))))) {
            concat("rt_alloc_clo of ", lbl, ", a closure body this dump does not define (its captured slots are unknown)")
        } else if ((need > 0) && ((!al_truthy(&(fixnump(arity)))) || ((arity >= 0) && (arity < need)))) {
            concat("rt_alloc_clo of ", lbl, " declares arity ", (if al_truthy(&(fixnump(arity))) { arity.to_string() } else { "<no same-block constant>" }), " in rsi, but its body reads ", need.to_string(), " argument registers")
        } else if (k == 0) {
            ""
        } else if (k >= xav_env_unbounded()) {
            concat("rt_alloc_clo of ", lbl, ", whose closure environment escapes or is read at an unknown offset")
        } else if (!al_truthy(&(fixnump(nenv)))) {
            concat("rt_alloc_clo of ", lbl, " (its body reads ", k.to_string(), " captured slots) with no same-block constant nenv in rdx")
        } else if (nenv < k) {
            concat("rt_alloc_clo of ", lbl, " allocates ", nenv.to_string(), " captured slots, but its body reads ", k.to_string())
        } else {
            ""
        }
    }
}

/// True when local label `lbl` of `imap` starts a block whose first instruction calls or jumps to rt_sandbox_fuel_err:
/// the cold fuel-exhaustion stub of a framed loop-header tick (xa-be-x64-emit-sb-fuel-loop).
// local
fn xav_amir_fuel_stub_p(imap: XaiInstVec, lbl: Val, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let ins = al_at(imap, i);
        ((head(ins) == 0) && (xav_lbl_key(xav_i1(ins)) == xav_lbl_key(lbl)))
    })) {
        let j = xav_amir_skip_lbl_idx(imap, al_wrap((i + 1)), n);
        if (j < n) {
            {
                let nx = al_at(imap, j);
                (((head(nx) == 9) || (head(nx) == 7)) && (xav_i1(nx) == "rt_sandbox_fuel_err"))
            }
        } else {
            None
        }
    } else {
        xav_amir_fuel_stub_p(imap, lbl, al_wrap((i + 1)), n)
    }
}

/// First index at or after `i` (below `n`) of `imap` that is no label pseudo-instruction.
// local
fn xav_amir_skip_lbl_idx(imap: XaiInstVec, i: i64, n: i64) -> i64 {
    if ((i < n) && (head(al_at(imap, i)) == 0)) {
        xav_amir_skip_lbl_idx(imap, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// Fuel tick shape check of the fuel store `ins` = `(71 328 r)` at `idx`: "" when the instruction before it is the
/// `sub r, imm` that produced r (its flags reach the check) and the one after it is `jl` to rt_sandbox_fuel_err or to
/// a cold stub calling it (xav-amir-fuel-stub-p), the compiler fuel tick; else why not. Without that trap a guest could
/// keep storing smaller budgets past zero until the signed 64-bit fuel wraps around to a huge positive value.
pub fn xav_amir_fuel_tick_err(ins: Vec<Val>, imap: XaiInstVec, idx: i64) -> String {
    let n = imap.len();
    let r = xav_i2(ins);
    let pv = (if (idx > 0) { al_at(imap, al_wrap((idx - 1))) } else { vec![-1] });
    let nx = (if (al_wrap((idx + 1)) < n) { al_at(imap, al_wrap((idx + 1))) } else { vec![-1] });
    let tgt = (if (head(nx) == 5) { xav_i2(nx) } else { None });
    if (!((head(pv) == 12) && (xav_i1(pv) == r))) {
        "sandbox fuel gs:[328] store not directly after the subtraction of its fuel tick"
    } else if (!((head(nx) == 5) &&
        (xav_i1(nx) == "l") &&
        ((tgt == "rt_sandbox_fuel_err") || al_truthy(&(xav_amir_fuel_stub_p(imap, tgt, 0, n)))))) {
        "sandbox fuel gs:[328] store not directly followed by the jl rt_sandbox_fuel_err trap of its fuel tick"
    } else {
        ""
    }
}

/// Why some edge of `edges` into the entry block 0 of a function that reads r10 on entry may not re-enter its body
/// (`need` bit 2, xav-amir-verify-fn), or "": every such edge must still carry the unmodified entry closure in r10
/// (EN, xav-cfe-en-p), since a jump back re-enters the body with that environment (xav-amir-cfi-env-err).
pub fn xav_amir_entry_edges_err(edges: XaiEdgeList) -> String {
    if edges.is_none() {
        ""
    } else if ((head(head(edges)) == 0) && (!(al_truthy(&(xav_cfe_en_p(al_at(tail(head(edges)), 17))))))) {
        let st = tail(head(edges));
        concat("jump back to the entry of a function that reads r10 as its closure environment with an r10 ", if ((!(al_truthy(&(xav_cfi_has_p(al_at(st, 15), 0, 10))))) ||
                al_truthy(&(xav_cfi_has_p(al_at(st, 14), 16, 10)))) {
            "that is not a guarded closure (or is a static closure record)"
        } else {
            "other than its unmodified entry closure"
        })
    } else {
        xav_amir_entry_edges_err(tail(edges))
    }
}

