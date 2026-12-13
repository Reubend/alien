// [Alien pure view (rust) | 226 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// SysV GPR argument mask for a fixed arity `n` (rdi, rsi, rdx, rcx, r8, r9 in order; 6 or more means all six).
// local
fn xav_amir_arity_mask(n: i64) -> i64 {
    match n {
        0 => {
            0
        }
        1 => {
            128
        }
        2 => {
            192
        }
        3 => {
            196
        }
        4 => {
            198
        }
        5 => {
            454
        }
        _ => {
            966
        }
    }
}

/// GPRs a direct `rt_*` call or jump reads as arguments (the registers xav-amir-call-prov-err checks), or 0 for a trap.
/// rt_tail_guard reads all nine it forwards (xav-amir-check-tg-regs): rdi..r9, the closure environment r10, the guard
/// code rax and the target address r11.
// local
fn xav_amir_rt_use_mask(tgt: String) -> i64 {
    if (tgt == "rt_call_clo") {
        196
    } else if al_truthy(&(xav_rt_variadic_name_p(tgt))) {
        192
    } else if (tgt == "rt_unwind_return") {
        128
    } else if al_truthy(&(xav_trap_label_p(tgt))) {
        0
    } else if (tgt == "rt_tail_guard") {
        4039
    } else if (tgt == "rt_tail_guard_chk") {
        2049
    } else if (tgt == "rt_x64_wr_slow") {
        1024
    } else if (tgt == "rt_alloc_clo") {
        198
    } else {
        xav_amir_arity_mask(xav_amir_rt_arity(tgt))
    }
}

/// Locate the `lea-rip r11, lbl` target of a `rt_tail_guard` transfer within the preceding `rem` instructions of
/// the same straight-line code, or nil.
// local
fn xav_amir_tg_target(imap: XaiInstVec, i: i64, rem: i64) -> Val {
    if ((i < 0) || (rem < 0)) {
        None
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        if ((op == 15) && (xav_i1(ins) == 11) && stringp(xav_i2(ins))) {
            xav_i2(ins)
        } else if ((op == 0) || (op == 9) || (op == 59)) {
            None
        } else if (!((xav_gpr_write_superset(ins) & 2048) == 0)) {
            None
        } else {
            xav_amir_tg_target(imap, al_wrap((i - 1)), al_wrap((rem - 1)))
        }
    }
}

/// Proven SysV argument mask of the dynamic closure dispatch through `treg` at `i + 1`: scanning backward within
/// straight-line code, `treg` must be last written by the code-pointer load `(2 treg clo 4)`, and `clo` (followed back
/// through plain `mov` copies, never otherwise rewritten) must have passed the exact arity guard
/// `(2 r clo 12) (10 r K) (5|6 "ne" ...)` whose fallthrough reaches the dispatch, proving `K` (0..6) arguments. The
/// guard may also test a register copied to or from `clo` before it (xav-amir-clo-chk-scan), across a label the scanned
/// path alone enters (xav-amir-lbl-pred-idx), or via the frame slot `clo` was reloaded from (xav-amir-clo-slot-scan).
/// Anything else (no guard, no branch, another register, a call, or a label another path may enter on the way) fails
/// closed to all six (966).
// local
fn xav_amir_clo_arity_mask(imap: XaiInstVec, i: i64, treg: i64) -> i64 {
    xav_amir_clo_tgt_scan(imap, i, 24, treg)
}

/// Find the code-pointer load `(2 treg clo 4)` that last wrote `treg`, then look for `clo`'s arity guard.
// local
fn xav_amir_clo_tgt_scan(imap: XaiInstVec, i: i64, rem: i64, treg: i64) -> i64 {
    if ((i < 0) || (rem < 0)) {
        966
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        if ((op == 0) || (op == 9) || (op == 59)) {
            966
        } else if ((xav_gpr_write_superset(ins) & xav_bitm(treg)) == 0) {
            xav_amir_clo_tgt_scan(imap, al_wrap((i - 1)), al_wrap((rem - 1)), treg)
        } else if ((op == 2) &&
            (xav_i1(ins) == treg) &&
            (xav_i3(ins) == 4) &&
            al_truthy(&(fixnump(xav_i2(ins)))) &&
            (!(xav_i2(ins) == treg))) {
            xav_amir_clo_chk_scan(imap, al_wrap((i - 1)), al_wrap((rem - 1)), 2, xav_i2(ins), -1, 0)
        } else {
            966
        }
    }
}

/// The exact arity guard `(2 r x 12) (10 r K) (5|6 "ne" ...)` ending at `i`: `(x . K)`, `x` the closure register whose
/// arity field is tested and `K` its proven argument count (0..6), or nil. Callers check the loaded `r` themselves.
// local
fn xav_amir_clo_guard_at(imap: XaiInstVec, i: i64) -> Val {
    let ins = al_at(imap, i);
    if ((i >= 2) && ((head(ins) == 5) || (head(ins) == 6)) && (xav_i1(ins) == "ne")) {
        let cmp = al_at(imap, al_wrap((i - 1)));
        let ld = al_at(imap, al_wrap((i - 2)));
        if ((head(cmp) == 10) &&
            (head(ld) == 2) &&
            (xav_i1(cmp) == xav_i1(ld)) &&
            (xav_i3(ld) == 12) &&
            al_truthy(&(fixnump(xav_i2(ld)))) &&
            al_truthy(&(fixnump(xav_i2(cmp)))) &&
            (xav_i2(cmp) >= 0) &&
            (xav_i2(cmp) <= 6)) {
            cons(xav_i2(ld), xav_i2(cmp))
        } else {
            None
        }
    } else {
        None
    }
}

/// True when `ins` never continues at the next instruction: a jmp, ret, jmp-r or call of a non-returning trap (the
/// transfers xav-block-succs gives no fallthrough edge).
// local
fn xav_amir_no_fall_p(ins: Vec<Val>) -> bool {
    let op = head(ins);
    if (op == 7) {
        true
    } else {
        if (op == 8) {
            true
        } else {
            if (op == 21) {
                true
            } else {
                (if (op == 60) { true } else { (if (op == 9) { xav_trap_label_p(xav_i1(ins)) } else { None }) })
            }
        }
    }
}

/// Number of operands in `xs` that may name the numeric label `lbl`: a number equal to it, its key string `key` (which
/// xav-lbl-key resolves to the same label), or a nested list.
// local
fn xav_amir_lbl_opnd_refs(xs: Vec<Val>, lbl: i64, key: String, acc: i64) -> i64 {
    if (!pairp(xs)) {
        acc
    } else if (pairp(head(xs)) || (numberp(head(xs)) && (head(xs) == lbl)) || (head(xs) == key)) {
        xav_amir_lbl_opnd_refs(tail(xs), lbl, key, al_wrap((acc + 1)))
    } else {
        xav_amir_lbl_opnd_refs(tail(xs), lbl, key, acc)
    }
}

/// References to the numeric label `lbl` (key `key`, defined at `def-i`) in `imap[j..n)`: `(values count branch-idx
/// jmp-r-p)`, with every operand outside the definition that may name it counted (xav-amir-lbl-opnd-refs), `branch-idx`
/// a direct jcc or jmp targeting the number itself (-1 when none), and `jmp-r-p` true once the function has an
/// indirect jump (whose jump-table metadata may name `lbl`). It stops early at a second reference or an indirect jump.
// local
fn xav_amir_lbl_refs(imap: XaiInstVec, j: i64, n: i64, def_i: i64, lbl: i64, key: String, cnt: i64, bi: i64, jr: bool) -> (i64, i64, bool) {
    if ((j >= n) || al_truthy(&(jr)) || (cnt > 1)) {
        (cnt, bi, jr)
    } else {
        let ins = al_at(imap, j);
        let op = head(ins);
        let k = (if (j == def_i) { 0 } else { xav_amir_lbl_opnd_refs(tail(ins), lbl, key, 0) });
        let tgt = (if ((op == 5) || (op == 6)) { xav_i2(ins) } else { (if ((op == 7) || (op == 8)) { xav_i1(ins) } else { None }) });
        xav_amir_lbl_refs(imap, al_wrap((j + 1)), n, def_i, lbl, key, al_wrap((cnt + k)), (if ((k == 1) && (tgt == lbl)) { j } else { bi }), (op == 60))
    }
}

/// Largest function, in MIR instructions, whose labels a closure scan may cross: each crossing rescans the whole
/// function (xav-amir-lbl-refs), so larger functions keep the fail-closed mask instead of a quadratic cost.
// local
fn xav_amir_lbl_cross_max() -> i64 {
    4096
}

/// Index a backward closure scan continues at from the numeric label `(0 L)` at `i`, when the scanned path is the only
/// one into it: `i - 1` when nothing names L and the previous instruction falls into it, or `p - 1` when the only
/// reference is the direct jcc or jmp at `p` (its taken edge reaches L, so a guard ending at `p` proves nothing) and the
/// previous instruction never falls through (xav-amir-no-fall-p). Any other reference (a second branch, a catch
/// handler's lea-rip, a data word), an indirect jump anywhere in the function, a string label or a function longer
/// than xav-amir-lbl-cross-max gives -1.
// local
fn xav_amir_lbl_pred_idx(imap: XaiInstVec, i: i64) -> i64 {
    let lbl = xav_i1(al_at(imap, i));
    if ((i < 1) || (!al_truthy(&(fixnump(lbl)))) || (imap.len() > xav_amir_lbl_cross_max())) {
        -1
    } else {
        let (cnt, bi, jr) = xav_amir_lbl_refs(imap, 0, imap.len(), i, lbl, xav_lbl_key(lbl), 0, -1, None);
        let nofall = xav_amir_no_fall_p(al_at(imap, al_wrap((i - 1))));
        if al_truthy(&(jr)) {
            -1
        } else if ((cnt == 0) && (!al_truthy(&(nofall)))) {
            al_wrap((i - 1))
        } else if ((cnt == 1) && (bi >= 1) && al_truthy(&(nofall))) {
            al_wrap((bi - 1))
        } else {
            -1
        }
    }
}

/// Look backward for the arity guard of closure register `clo`, following plain `mov clo, src` copies to `src`; any
/// other write to `clo` or a call fails closed (966), and so does a label unless the scanned path is the only one into
/// it (xav-amir-lbl-pred-idx; at most `nx` more labels). A guard on another register `x` stays pending (`px` with
/// arity `pk`; `px` -1 when none) and proves `pk` when the nearest earlier write to `clo` or `x` is the copy
/// `mov clo, x` or `mov x, clo`, so `x` held the closure at the guard (any other write to `x` drops it). A reload
/// `(2 clo 5 off)` from a frame slot continues with that slot's guards (xav-amir-clo-slot-scan).
// local
fn xav_amir_clo_chk_scan(imap: XaiInstVec, i: i64, rem: i64, nx: i64, clo: i64, px: i64, pk: i64) -> i64 {
    if ((i < 2) || (rem < 0)) {
        966
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        let w = xav_gpr_write_superset(ins);
        let g = xav_amir_clo_guard_at(imap, i);
        if (op == 0) {
            let p = (if (nx > 0) { xav_amir_lbl_pred_idx(imap, i) } else { -1 });
            if (p < 0) {
                966
            } else {
                xav_amir_clo_chk_scan(imap, p, al_wrap((rem - 1)), al_wrap((nx - 1)), clo, px, pk)
            }
        } else if ((op == 9) || (op == 59)) {
            966
        } else if ((px >= 0) &&
            (op == 1) &&
            (((xav_i1(ins) == clo) && (xav_i2(ins) == px)) || ((xav_i1(ins) == px) && (xav_i2(ins) == clo)))) {
            xav_amir_arity_mask(pk)
        } else if (pairp(g) && (head(g) == clo) && (!(xav_i1(al_at(imap, al_wrap((i - 2)))) == clo))) {
            xav_amir_arity_mask(tail(g))
        } else if (pairp(g) && (!(head(g) == clo)) && (!(xav_i1(al_at(imap, al_wrap((i - 2)))) == clo))) {
            xav_amir_clo_chk_scan(imap, al_wrap((i - 3)), al_wrap((rem - 3)), nx, clo, head(g), tail(g))
        } else if ((w & xav_bitm(clo)) == 0) {
            xav_amir_clo_chk_scan(imap, al_wrap((i - 1)), al_wrap((rem - 1)), nx, clo, (if ((px >= 0) && (!((w & xav_bitm(px)) == 0))) { -1 } else { px }), pk)
        } else if ((op == 1) && (xav_i1(ins) == clo) && al_truthy(&(fixnump(xav_i2(ins))))) {
            xav_amir_clo_chk_scan(imap, al_wrap((i - 1)), al_wrap((rem - 1)), nx, xav_i2(ins), (if (xav_i2(ins) == px) { -1 } else { px }), pk)
        } else if ((op == 2) && (xav_i1(ins) == clo) && (xav_i2(ins) == 5) && al_truthy(&(fixnump(xav_i3(ins))))) {
            xav_amir_clo_slot_scan(imap, al_wrap((i - 1)), al_wrap((rem - 1)), xav_i3(ins), -1, 0)
        } else {
            966
        }
    }
}

/// True when `ins` may write the 8-byte frame slot `[rbp + off]`: a store to an overlapping rbp offset, any store
/// through another base or a SIB address (a frame address can escape into a register), a `push r` or `push imm`
/// (xav-amir-mem-info classes neither as a store, and after a `pop` or an rsp adjustment `[rsp - 8]` may be the slot),
/// a string move or syscall, or any write to rbp, which moves the slot (MIR rejects such writes on its own). A call
/// writes its return address below rsp: it writes every GPR in xav-gpr-write-superset, rbp included.
// local
fn xav_amir_may_write_slot_p(ins: Vec<Val>, off: i64) -> bool {
    let op = head(ins);
    if (op == 18) {
        true
    } else {
        if (op == 20) {
            true
        } else {
            if (op == 53) {
                true
            } else {
                if (op == 54) {
                    true
                } else {
                    if (op == 55) {
                        true
                    } else {
                        if (op == 243) {
                            true
                        } else {
                            if (op == 244) {
                                true
                            } else {
                                if (op == 72) {
                                    true
                                } else {
                                    if (op == 73) {
                                        true
                                    } else {
                                        if (op == 74) {
                                            true
                                        } else {
                                            if (!((xav_gpr_write_superset(ins) & 32) == 0)) {
                                                true
                                            } else {
                                                {
                                                    let (mk, b, d, w) = xav_amir_mem_info(ins);
                                                    (
                                                        (mk == 7) ||
                                                        (
                                                            ((mk == 3) || ((mk == 4) || (mk == 5))) &&
                                                            (
                                                                (!(b == 5)) ||
                                                                (
                                                                    (!al_truthy(&(fixnump(d)))) ||
                                                                    ((!al_truthy(&(fixnump(w)))) || ((d < al_wrap((off + 8))) && (off < al_wrap((d + w)))))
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
            }
        }
    }
}

/// Look backward for the arity guard of the closure held in frame slot `[rbp + off]` while nothing between the guard
/// or save and the dispatch's reload may write the slot (xav-amir-may-write-slot-p); a call, label or non-fallthrough
/// transfer fails closed (966). Accepts a guard on a reload `(2 y 5 off)` of the same slot (directly or with
/// intervening non-clobbering instructions), a save-then-check pattern where `(3 5 off x)` saved `x` before an arity
/// guard on `x` (tracked as pending `px`/`pk`, killed on any write to `px`, and followed back through plain `mov`
/// copies), or a guard-then-save where `(3 5 off y)` is reached with no pending guard (handing off straight-line to
/// xav-amir-clo-chk-scan on `y`).
// local
fn xav_amir_clo_slot_scan(imap: XaiInstVec, i: i64, rem: i64, off: i64, px: i64, pk: i64) -> i64 {
    if ((i < 0) || (rem < 0) || ((px < 0) && (i < 2))) {
        966
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        let w = xav_gpr_write_superset(ins);
        let g = xav_amir_clo_guard_at(imap, i);
        if ((op == 0) || (op == 9) || (op == 59) || al_truthy(&(xav_amir_no_fall_p(ins)))) {
            966
        } else if ((px >= 0) &&
            (((op == 3) && (xav_i1(ins) == 5) && (xav_i2(ins) == off) && (xav_i3(ins) == px)) ||
                ((op == 2) && (xav_i1(ins) == px) && (xav_i2(ins) == 5) && (xav_i3(ins) == off)))) {
            xav_amir_arity_mask(pk)
        } else if (pairp(g) &&
            (!(head(g) == 5)) &&
            (!(al_truthy(&(xav_amir_may_write_slot_p(al_at(imap, al_wrap((i - 2))), off)))))) {
            if ((i >= 3) &&
                (head(al_at(imap, al_wrap((i - 3)))) == 2) &&
                (xav_i1(al_at(imap, al_wrap((i - 3)))) == head(g)) &&
                (xav_i2(al_at(imap, al_wrap((i - 3)))) == 5) &&
                (xav_i3(al_at(imap, al_wrap((i - 3)))) == off)) {
                xav_amir_arity_mask(tail(g))
            } else {
                xav_amir_clo_slot_scan(imap, al_wrap((i - 3)), al_wrap((rem - 3)), off, head(g), tail(g))
            }
        } else if ((px < 0) &&
            (op == 3) &&
            (xav_i1(ins) == 5) &&
            (xav_i2(ins) == off) &&
            al_truthy(&(fixnump(xav_i3(ins)))) &&
            (!(xav_i3(ins) == 5))) {
            xav_amir_clo_chk_scan(imap, al_wrap((i - 1)), al_wrap((rem - 1)), 0, xav_i3(ins), -1, 0)
        } else if al_truthy(&(xav_amir_may_write_slot_p(ins, off))) {
            966
        } else if ((px >= 0) &&
            (op == 1) &&
            (xav_i1(ins) == px) &&
            al_truthy(&(fixnump(xav_i2(ins)))) &&
            (!(xav_i2(ins) == 5))) {
            xav_amir_clo_slot_scan(imap, al_wrap((i - 1)), al_wrap((rem - 1)), off, xav_i2(ins), pk)
        } else {
            xav_amir_clo_slot_scan(imap, al_wrap((i - 1)), al_wrap((rem - 1)), off, (if ((px >= 0) && (!((w & xav_bitm(px)) == 0))) { -1 } else { px }), pk)
        }
    }
}

/// True when block `[idx, end)` is a trap-only leaf: it touches no memory and no stack (no load, store, lea, push,
/// pop or string move) and ends in a non-returning trap transfer, so frame spills feeding only it are dead.
// local
fn xav_amir_trap_leaf_blk_p(imap: XaiInstVec, idx: i64, end: i64, saw_trap: bool) -> bool {
    if (idx >= end) {
        saw_trap
    } else {
        let ins = al_at(imap, idx);
        let op = head(ins);
        if (((op == 9) || (op == 7) || (op == 8)) && al_truthy(&(xav_trap_label_p(xav_i1(ins))))) {
            xav_amir_trap_leaf_blk_p(imap, al_wrap((idx + 1)), end, true)
        } else if ((op == 9) ||
            (op == 59) ||
            (op == 60) ||
            (op == 21) ||
            (op == 5) ||
            (op == 6) ||
            (op == 7) ||
            (op == 8) ||
            (op == 14) ||
            (op == 18) ||
            (op == 19) ||
            (op == 20) ||
            (op == 53) ||
            (op == 54) ||
            (op == 55) ||
            (op == 243) ||
            (op == 244) ||
            (op == 148)) {
            None
        } else if ((op == 1) && ((xav_i2(ins) == 4) || (xav_i2(ins) == 5))) {
            None
        } else if al_truthy(&({
            let (mk, _b, _d, _w) = xav_amir_mem_info(ins);
            (!(mk == 0))
        })) {
            None
        } else {
            xav_amir_trap_leaf_blk_p(imap, al_wrap((idx + 1)), end, saw_trap)
        }
    }
}

/// Scan backward before a `ret` at `i + 1` within straight-line code for the explicit publication `(4 11 K)
/// (71 216 11)` or `(150 216 K)` plus a `(71 224 r)` marker with no intervening call, label, branch, syscall or
/// `(150 224 0)`: the proven count 2..4, or 1 when unproven. The count must come from the gs:[216] write closest to
/// the `ret`, so any other gs:[216] or gs:[224] immediate write, a second gs:[216] write, or an r11 rewrite between
/// `(4 11 K)` and `(71 216 11)` fails closed to 1.
// local
fn xav_amir_ret_mv_k_loop(imap: XaiInstVec, i: i64, rem: i64, has224: bool, saw216: bool, k: i64) -> i64 {
    if ((i < 0) || (rem < 0) || (al_truthy(&(has224)) && (k >= 2))) {
        if (al_truthy(&(has224)) && (k >= 2)) {
            if (k > 4) {
                4
            } else {
                k
            }
        } else {
            1
        }
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        let gs_off = (if ((op == 71) || (op == 150)) { xav_i1(ins) } else { -1 });
        if ((op == 0) ||
            (op == 9) ||
            (op == 59) ||
            (op == 53) ||
            (op == 5) ||
            (op == 6) ||
            (op == 7) ||
            (op == 8) ||
            (op == 21) ||
            (op == 60)) {
            1
        } else if ((op == 71) && (gs_off == 224)) {
            xav_amir_ret_mv_k_loop(imap, al_wrap((i - 1)), al_wrap((rem - 1)), true, saw216, k)
        } else if (((op == 150) && (gs_off == 224)) || ((gs_off == 216) && (al_truthy(&(saw216)) || (k >= 2)))) {
            1
        } else if ((op == 71) && (gs_off == 216)) {
            if (xav_i2(ins) == 11) {
                xav_amir_ret_mv_k_loop(imap, al_wrap((i - 1)), al_wrap((rem - 1)), has224, true, k)
            } else {
                1
            }
        } else if ((op == 150) && (gs_off == 216)) {
            let iv = xav_i2(ins);
            if (al_truthy(&(fixnump(iv))) && (iv >= 2) && (iv <= 8)) {
                xav_amir_ret_mv_k_loop(imap, al_wrap((i - 1)), al_wrap((rem - 1)), has224, None, iv)
            } else {
                1
            }
        } else if (al_truthy(&(saw216)) && (op == 4) && (xav_i1(ins) == 11)) {
            let iv = xav_i2(ins);
            if (al_truthy(&(fixnump(iv))) && (iv >= 2) && (iv <= 8)) {
                xav_amir_ret_mv_k_loop(imap, al_wrap((i - 1)), al_wrap((rem - 1)), has224, None, iv)
            } else {
                1
            }
        } else if (al_truthy(&(saw216)) && (!((xav_gpr_write_superset(ins) & 2048) == 0))) {
            1
        } else {
            xav_amir_ret_mv_k_loop(imap, al_wrap((i - 1)), al_wrap((rem - 1)), has224, saw216, k)
        }
    }
}

/// Uses of a direct, conditional or indirect transfer `ins` at `idx` for xav-amir-blk-arg-sum:
/// `(values use-mask def-mask callee)`, `callee` a user target string whose live-on-entry mask also flows in, or nil.
// local
fn xav_amir_xfer_arg_use(imap: XaiInstVec, ins: Vec<Val>, idx: i64, is_jtbl: bool) -> (i64, i64, Val) {
    let op = head(ins);
    let tgt = (if ((op == 5) || (op == 6)) { xav_i2(ins) } else { xav_i1(ins) });
    let call_p = ((op == 9) || (op == 59));
    if ((op == 59) || (op == 60)) {
        ((xav_bitm(tgt) | if ((op == 60) && al_truthy(&(is_jtbl))) {
            0
        } else {
            (1024 | xav_amir_clo_arity_mask(imap, al_wrap((idx - 1)), tgt))
        }), (if al_truthy(&(call_p)) { 263 } else { 0 }), None)
    } else if (tgt == "rt_tail_guard") {
        let rtgt = xav_amir_tg_target(imap, al_wrap((idx - 1)), 12);
        if ((rtgt == "rt_b_apply") || (rtgt == "rt_b_funcall")) {
            (2241, 0, None)
        } else if (stringp(rtgt) && (!(al_truthy(&(string_eq_at(rtgt, 0, "rt_")))))) {
            (2049, 0, rtgt)
        } else {
            ((3073 | xav_amir_clo_arity_mask(imap, al_wrap((idx - 1)), 11)), 0, None)
        }
    } else if (stringp(tgt) && al_truthy(&(string_eq_at(tgt, 0, "rt_")))) {
        (if ((!al_truthy(&(call_p))) && (tgt == "rt_x64_wr_slow")) {
            (1024 | 263)
        } else {
            xav_amir_rt_use_mask(tgt)
        }, (if (!al_truthy(&(call_p))) { 0 } else { (if (tgt == "rt_x64_wr_slow") { 1024 } else { (if ((tgt == "rt_b_funcall") || (tgt == "rt_b_apply") || (tgt == "rt_call_clo")) { 263 } else { 1 }) }) }), None)
    } else if stringp(tgt) {
        (0, (if al_truthy(&(call_p)) { 263 } else { 0 }), tgt)
    } else {
        (966, (if al_truthy(&(call_p)) { 263 } else { 0 }), None)
    }
}

/// True when `imap[i..n)` is a pure x86-64 epilogue restore tail ending in `mov rsp, rbp; pop rbp; ret`.
// local
fn xav_amir_isr_epi_tail_p(imap: XaiInstVec, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        if ((ins == vec![1, 4, 5]) &&
            (al_wrap((i + 2)) < n) &&
            (al_at(imap, al_wrap((i + 1))) == vec![19, 5]) &&
            (al_at(imap, al_wrap((i + 2))) == vec![21])) {
            true
        } else if ((op == 2) && (xav_i2(ins) == 5)) {
            xav_amir_isr_epi_tail_p(imap, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// True when `imap[i..save-idx)` consists solely of contiguous prologue saves `(3 5 off r)` to negative slots distinct
/// from `slot`.
// local
fn xav_amir_isr_pro_saves_p(imap: XaiInstVec, i: i64, save_idx: i64, slot: i64) -> bool {
    if (i >= save_idx) {
        true
    } else {
        let ins = al_at(imap, i);
        if (head(ins) == 3) {
            if (xav_i1(ins) == 5) {
                if al_truthy(&(fixnump(xav_i2(ins)))) {
                    if (xav_i2(ins) <= -16) {
                        if (!(xav_i2(ins) == slot)) {
                            xav_amir_isr_pro_saves_p(imap, al_wrap((i + 1)), save_idx, slot)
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

/// True when `imap[0..save-idx)` matches the exact uncounted ISR prologue: entry label(s) `(0 lbl)`, `push rbp`,
/// `mov rbp, rsp`, `push tag`, `sub rsp, frame` covering `[rbp + slot]`, and contiguous prologue saves.
// local
fn xav_amir_isr_pro_ok_p(imap: XaiInstVec, i: i64, save_idx: i64, slot: i64) -> bool {
    if ((slot > -16) || (!((slot & 7) == 0))) {
        None
    } else if ((i < save_idx) && (head(al_at(imap, i)) == 0)) {
        xav_amir_isr_pro_ok_p(imap, al_wrap((i + 1)), save_idx, slot)
    } else if ((i == 0) || (al_wrap((save_idx - i)) < 4)) {
        None
    } else {
        let i0 = al_at(imap, i);
        let i1 = al_at(imap, al_wrap((i + 1)));
        let i2 = al_at(imap, al_wrap((i + 2)));
        let i3 = al_at(imap, al_wrap((i + 3)));
        if (i0 == vec![18, 5]) {
            if (i1 == vec![1, 5, 4]) {
                if (head(i2) == 20) {
                    if al_truthy(&(fixnump(xav_i1(i2)))) {
                        if (head(i3) == 12) {
                            if (xav_i1(i3) == 4) {
                                if al_truthy(&(fixnump(xav_i2(i3)))) {
                                    if (xav_i2(i3) >= al_wrap((al_wrap((0 - slot)) - 8))) {
                                        xav_amir_isr_pro_saves_p(imap, al_wrap((i + 4)), save_idx, slot)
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
    }
}

/// True when `op` is a modelled zero-GPR-mask x86-64 MIR op that touches neither `rsp`/`rbp` nor stack memory.
// local
fn xav_amir_isr_zero_rw_ok_p(op: i64) -> bool {
    match op {
        0 | 5 | 6 | 7 | 8 | 9 | 21 | 46 | 47 | 48 | 49 | 50 | 51 | 75 | 105 | 186 | 191 => {
            true
        }
        _ => {
            None
        }
    }
}

/// True when `imap[i..n)` after an exact ISR prologue save at `save-idx` never escapes `rbp` or aliases `[rbp + slot]`
/// via `rsp`, never runs stack/TLS/string/syscall/indirect/unmodelled ops, only accesses `[rbp + slot]` via epilogue
/// reloads into `reg`, and sees at least one such epilogue reload (`seen-reload`). Only sound for the 8 caller-saved
/// GPRs (mask 4038), never `rax`.
// local
fn xav_amir_isr_slot_ok_p(imap: XaiInstVec, i: i64, n: i64, save_idx: i64, slot: i64, reg: i64, seen_reload: bool) -> bool {
    if (i >= n) {
        seen_reload
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        if ((op == 70) ||
            (op == 71) ||
            (op == 150) ||
            (op == 18) ||
            (op == 20) ||
            (op == 53) ||
            (op == 54) ||
            (op == 55) ||
            (op == 243) ||
            (op == 244) ||
            (op == 59) ||
            (op == 60) ||
            (op == 103) ||
            (op == 104)) {
            None
        } else if (op == 19) {
            if (ins == vec![19, 5]) {
                if (i > 0) {
                    if (al_at(imap, al_wrap((i - 1))) == vec![1, 4, 5]) {
                        if (al_wrap((i + 1)) < n) {
                            if (al_at(imap, al_wrap((i + 1))) == vec![21]) {
                                xav_amir_isr_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload)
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
        } else if (ins == vec![1, 4, 5]) {
            if (al_wrap((i + 2)) < n) {
                if (al_at(imap, al_wrap((i + 1))) == vec![19, 5]) {
                    if (al_at(imap, al_wrap((i + 2))) == vec![21]) {
                        xav_amir_isr_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else if ((op == 2) && (xav_i2(ins) == 5) && al_truthy(&(fixnump(xav_i3(ins))))) {
            let o = xav_i3(ins);
            if ((o < al_wrap((slot + 8))) && (al_wrap((o + 8)) > slot)) {
                if (o == slot) {
                    if (xav_i1(ins) == reg) {
                        if al_truthy(&(xav_amir_isr_epi_tail_p(imap, al_wrap((i + 1)), n))) {
                            xav_amir_isr_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, true)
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
                xav_amir_isr_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload)
            }
        } else if ((op == 3) && (xav_i1(ins) == 5) && al_truthy(&(fixnump(xav_i2(ins))))) {
            let o = xav_i2(ins);
            if ((o < al_wrap((slot + 8))) && (al_wrap((o + 8)) > slot)) {
                None
            } else {
                xav_amir_isr_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload)
            }
        } else if al_truthy(&(xav_amir_isr_zero_rw_ok_p(op))) {
            xav_amir_isr_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload)
        } else {
            let (rm, wm, xr, xw) = xav_amir_rw_masks(ins);
            if ((!(((rm | wm) & 48) == 0)) || ((rm == 0) && (wm == 0) && (xr == 0) && (xw == 0))) {
                None
            } else {
                xav_amir_isr_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload)
            }
        }
    }
}

/// True when `imap[i]` (not the save at `si`) cannot observe the frame slot `[rbp + off]` that the save parks register
/// `r` in: it reads no rsp/rbp, or is an exact reload `(2 r 5 off)`, an 8-byte rbp load or store missing the slot whose
/// stored value is no frame register, a frame setup before the save, the epilogue pair `mov rsp, rbp; pop rbp` directly
/// followed by an exit (xav-amir-tsv-exit-p, so no instruction of the function runs on the caller's rbp), a push of
/// another register or an immediate, `sub rsp, imm` with `imm >= 0`, or the stack-guard compare. A lea or copy of
/// rsp/rbp, an rsp-based or other rbp access, any other pop or `mov rsp, rbp` (which may read the frame or let a push
/// land on the frame header), `add rsp` and string or system ops fail closed. So no frame address escapes, rsp never
/// climbs back into the frame, and an access through any other register (SIB forms included) misses the frame.
// local
fn xav_amir_tsv_ins_ok_p(imap: XaiInstVec, i: i64, si: i64, off: i64, r: i64, lmap: XaiStrIntMap) -> bool {
    let ins = al_at(imap, i);
    let op = head(ins);
    let n = imap.len();
    if ((op == 53) ||
        (op == 54) ||
        (op == 55) ||
        (op == 243) ||
        (op == 244) ||
        (op == 72) ||
        (op == 73) ||
        (op == 74)) {
        None
    } else if (ins == vec![1, 4, 5]) {
        if (al_wrap((i + 2)) < n) {
            if (al_at(imap, al_wrap((i + 1))) == vec![19, 5]) {
                xav_amir_tsv_exit_p(al_at(imap, al_wrap((i + 2))), lmap)
            } else {
                None
            }
        } else {
            None
        }
    } else if (ins == vec![19, 5]) {
        if (i > 0) {
            if (al_wrap((i + 1)) < n) {
                if (al_at(imap, al_wrap((i - 1))) == vec![1, 4, 5]) {
                    xav_amir_tsv_exit_p(al_at(imap, al_wrap((i + 1))), lmap)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else if (op == 19) {
        None
    } else if ((ins == vec![18, 5]) || (ins == vec![1, 5, 4])) {
        (i < si)
    } else if (op == 18) {
        if al_truthy(&(fixnump(xav_i1(ins)))) {
            ((!(xav_i1(ins) == 4)) && (!(xav_i1(ins) == 5)))
        } else {
            None
        }
    } else if (op == 20) {
        true
    } else if ((op == 12) && (xav_i1(ins) == 4) && al_truthy(&(fixnump(xav_i2(ins))))) {
        (xav_i2(ins) >= 0)
    } else if ((op == 22) &&
        (xav_i1(ins) == 4) &&
        al_truthy(&(fixnump(xav_i2(ins)))) &&
        (!(xav_i2(ins) == 4)) &&
        (!(xav_i2(ins) == 5))) {
        true
    } else if (((op == 2) || (op == 3) || (op == 142)) &&
        (xav_amir_tsv_mop(op, 2, ins) == 5) &&
        al_truthy(&(fixnump(xav_amir_tsv_mop(op, 3, ins))))) {
        let o = xav_amir_tsv_mop(op, 3, ins);
        if ((op == 2) && (xav_i1(ins) == r) && (o == off)) {
            true
        } else if ((o < al_wrap((off + 8))) && (off < al_wrap((o + 8)))) {
            None
        } else if (op == 2) {
            if al_truthy(&(fixnump(xav_i1(ins)))) {
                ((!(xav_i1(ins) == 4)) && (!(xav_i1(ins) == 5)))
            } else {
                None
            }
        } else if (op == 3) {
            if al_truthy(&(fixnump(xav_i3(ins)))) {
                ((!(xav_i3(ins) == 4)) && (!(xav_i3(ins) == 5)))
            } else {
                None
            }
        } else {
            true
        }
    } else {
        let (rm, wm, _xr, _xw) = xav_amir_rw_masks(ins);
        (((rm | wm) & 48) == 0)
    }
}

/// The base (`k = 2`) or offset (`k = 3`) operand of a load `(2 dst base off)` or a store `(3 base off src)` or
/// `(142 base off imm)`.
// local
fn xav_amir_tsv_mop(op: i64, k: i64, ins: Vec<Val>) -> Val {
    if (op == 2) {
        if (k == 2) {
            xav_i2(ins)
        } else {
            xav_i3(ins)
        }
    } else if (k == 2) {
        xav_i1(ins)
    } else {
        xav_i2(ins)
    }
}

/// True when every instruction of `imap[i..n)` but the save at `si` passes xav-amir-tsv-ins-ok-p.
// local
fn xav_amir_tsv_slot_ok_p(imap: XaiInstVec, i: i64, n: i64, si: i64, off: i64, r: i64, lmap: XaiStrIntMap) -> bool {
    if (i >= n) {
        true
    } else if ((i == si) || al_truthy(&(xav_amir_tsv_ins_ok_p(imap, i, si, off, r, lmap)))) {
        xav_amir_tsv_slot_ok_p(imap, al_wrap((i + 1)), n, si, off, r, lmap)
    } else {
        None
    }
}

/// True when `ins` leaves the function at once: `ret`, or a direct jump to a label this function does not define
/// (`lmap`, xav-amir-tsv-lbl-idx): a tail call, a runtime tail transfer or a trap.
// local
fn xav_amir_tsv_exit_p(ins: Vec<Val>, lmap: XaiStrIntMap) -> bool {
    (
        (ins == vec![21]) ||
        ((head(ins) == 7) && (stringp(xav_i1(ins)) && (!lmap.contains_key(xav_lbl_key(xav_i1(ins))))))
    )
}

/// True when transfer `ins` may continue inside this function: a direct jump, conditional jump or call to one of its
/// own labels (`lmap`; a target that is no label name fails closed too), an indirect call or jump, or a jump table.
// local
fn xav_amir_tsv_local_xfer_p(ins: Vec<Val>, lmap: XaiStrIntMap) -> bool {
    let op = head(ins);
    let tgt = (if ((op == 5) || (op == 6)) { xav_i2(ins) } else { (if ((op == 7) || (op == 8) || (op == 9)) { xav_i1(ins) } else { None }) });
    if ((op == 59) || (op == 60)) {
        true
    } else if (!((op == 5) || (op == 6) || (op == 7) || (op == 8) || (op == 9))) {
        None
    } else if (!(stringp(tgt) || al_truthy(&(fixnump(tgt))))) {
        true
    } else {
        lmap.contains_key(xav_lbl_key(tgt))
    }
}

/// Index of the frame setup `mov rbp, rsp` that a temporary save at `si` relies on, or -1: the only `(1 5 4)` before
/// `si`, directly after `push rbp`, with no label between the entry and it and no transfer before it that may continue
/// inside the function (xav-amir-tsv-local-xfer-p). Every path then runs that setup before any later instruction, and
/// xav-amir-tsv-ins-ok-p keeps rbp fixed until an epilogue that leaves at once, so every instruction after it reads the
/// function's own frame; an exact reload counts only there (an unframed path would read the caller's frame instead).
// local
fn xav_amir_tsv_frame_idx(imap: XaiInstVec, i: i64, si: i64, lmap: XaiStrIntMap, fs: i64) -> i64 {
    if (i >= si) {
        fs
    } else {
        let ins = al_at(imap, i);
        if (ins == vec![1, 5, 4]) {
            if ((fs < 0) && (i >= 2) && (al_at(imap, al_wrap((i - 1))) == vec![18, 5])) {
                xav_amir_tsv_frame_idx(imap, al_wrap((i + 1)), si, lmap, i)
            } else {
                -1
            }
        } else if (fs >= 0) {
            xav_amir_tsv_frame_idx(imap, al_wrap((i + 1)), si, lmap, fs)
        } else if ((head(ins) == 0) || al_truthy(&(xav_amir_tsv_local_xfer_p(ins, lmap)))) {
            -1
        } else {
            xav_amir_tsv_frame_idx(imap, al_wrap((i + 1)), si, lmap, fs)
        }
    }
}

/// The GC slot count a frame header value `v` (a push-i or `(142 5 -8 v)` immediate) makes a collection scan, folded into
/// `hi`: `v` itself in 1..65535 (rt_gc_run scans `[rbp - 8*(v+1), rbp - 8)`), 6 for a no-heap-regs header (its save
/// slots `[rbp - 8q]`, q 2..6, are what rt_restore_heap_regs reloads r12/r13 from), `hi` for any other value (no scan),
/// and -1 for an operand that is no fixnum.
// local
fn xav_amir_tsv_hdr_hi(v: Val, hi: i64) -> i64 {
    if (!al_truthy(&(fixnump(v)))) {
        -1
    } else if ((v >> 8) == 5921370) {
        if (hi > 6) {
            hi
        } else {
            6
        }
    } else if ((v > 0) && (v < 65536) && (v > hi)) {
        v
    } else {
        hi
    }
}

/// True when the push-i at `i` may be a frame header push: no push lies between it and the nearest earlier label or
/// `mov rbp, rsp`. A framed path has rsp <= rbp, so after any push this push-i writes at or below `[rbp-16]`: the
/// per-function check takes only a push-i made with rsp = rbp as the header, refuses a register push there, and refuses
/// any later push onto `[rbp-8, rbp)`.
// local
fn xav_amir_tsv_hdr_pos_p(imap: XaiInstVec, i: i64) -> bool {
    if (i < 1) {
        true
    } else {
        let ins = al_at(imap, al_wrap((i - 1)));
        let op = head(ins);
        if ((op == 0) || (ins == vec![1, 5, 4])) {
            true
        } else if ((op == 18) || (op == 20)) {
            None
        } else {
            xav_amir_tsv_hdr_pos_p(imap, al_wrap((i - 1)))
        }
    }
}

/// Largest GC slot count the frame header `[rbp-8]` of `imap[i..n)` may hold while a collection scans the frame, from
/// `hi` (the declared meta-ngc) up: every push-i that may be a header push (xav-amir-tsv-hdr-pos-p) and every
/// running-count store `(142 5 -8 c)` (xav-amir-tsv-hdr-hi). Any other store that may write the header bytes
/// `[rbp-8, rbp)` (a register store, a misaligned or partial count store) gives -1, so the scanned window is unbounded.
// local
fn xav_amir_tsv_gc_hi(imap: XaiInstVec, i: i64, n: i64, hi: i64) -> i64 {
    if ((i >= n) || (hi < 0)) {
        hi
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        xav_amir_tsv_gc_hi(imap, al_wrap((i + 1)), n, (if (op == 20) { if al_truthy(&(xav_amir_tsv_hdr_pos_p(imap, i))) {
            xav_amir_tsv_hdr_hi(xav_i1(ins), hi)
        } else {
            hi
        } } else { (if (!(((op == 3) || (op == 142)) && (xav_i1(ins) == 5))) { hi } else { (if (!al_truthy(&(fixnump(xav_i2(ins))))) { -1 } else { (if ((xav_i2(ins) <= -16) || (xav_i2(ins) >= 0)) { hi } else { (if ((op == 142) && (xav_i2(ins) == -8)) { xav_amir_tsv_hdr_hi(xav_i3(ins), hi) } else { -1 }) }) }) }) }))
    }
}

/// True when direct `gs:` store `ins` (op 71 or 150) may write the multi-value count gs:[216] or marker gs:[224]: its
/// 8 bytes overlap gs:[216..232) or its offset is no fixnum, but the marker clear `(150 224 0)`.
// local
fn xav_amir_tsv_gs_mv_p(ins: Vec<Val>) -> bool {
    if ((head(ins) == 71) || (head(ins) == 150)) {
        if (!(ins == vec![150, 224, 0])) {
            {
                let o = xav_i1(ins);
                ((!al_truthy(&(fixnump(o)))) || ((o < 232) && (al_wrap((o + 8)) > 216)))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True when `ins` loads the thread-context base gs:[0] (op 70 at offset 0, or at an offset that is no fixnum): the only
/// source of the exact TC pointer through which unprivileged code may store into gs:[216..264) (xav-tc-writable-p).
// local
fn xav_amir_tsv_tcb_p(ins: Vec<Val>) -> bool {
    if (head(ins) == 70) {
        {
            let o = xav_i2(ins);
            ((!al_truthy(&(fixnump(o)))) || (o == 0))
        }
    } else {
        None
    }
}

/// Multi-value exposure of `imap[i..n)` for xav-amir-tsv-dead-p, folded into `acc`: bits 0..15 the registers besides
/// rax a `ret` may return, rdx/rcx/r8 (mask 262) when the function may write the multi-value count gs:[216] or marker
/// gs:[224] (a direct `gs:` store there, xav-amir-tsv-gs-mv-p, or a load of the TC base, xav-amir-tsv-tcb-p, through
/// which any store may reach `[tcb+216]`), since the per-function check of a published return (xav-amir-ret-prov-err)
/// trusts those registers as the values its caller reads; bit 16 (65536) when the function loads the TC base.
// local
fn xav_amir_tsv_ret_mask(imap: XaiInstVec, i: i64, n: i64, acc: i64) -> i64 {
    if ((i >= n) || (acc == 65798)) {
        acc
    } else {
        let ins = al_at(imap, i);
        xav_amir_tsv_ret_mask(imap, al_wrap((i + 1)), n, (if al_truthy(&(xav_amir_tsv_tcb_p(ins))) { 65798 } else { (if al_truthy(&(xav_amir_tsv_gs_mv_p(ins))) { (acc | 262) } else { acc }) }))
    }
}

/// True when `ins` may store into the multi-value words gs:[216..232) of a function of multi-value exposure `rret`
/// (xav-amir-tsv-ret-mask): a direct `gs:` store there, or, when the function loads the TC base (bit 16), any memory
/// store whose base is not rsp or rbp (a TC pointer reaches `[tcb+216]` through a copy, an `add` or any register).
// local
fn xav_amir_tsv_mv_store_p(ins: Vec<Val>, rret: i64) -> bool {
    al_or(
        xav_amir_tsv_gs_mv_p(ins),
        || if (!((rret & 65536) == 0)) {
            {
                let (mk, base, _disp, _w) = xav_amir_mem_info(ins);
                (((mk == 3) || ((mk == 4) || ((mk == 5) || (mk == 7)))) && ((!(base == 4)) && (!(base == 5))))
            }
        } else {
            None
        }
    )
}

/// Map of every local label key of `imap[i..n)` to its instruction index.
// local
fn xav_amir_tsv_lbl_idx(imap: XaiInstVec, i: i64, n: i64, m: XaiStrIntMap) -> XaiStrIntMap {
    if (i >= n) {
        m
    } else {
        let ins = al_at(imap, i);
        xav_amir_tsv_lbl_idx(imap, al_wrap((i + 1)), n, (if (head(ins) == 0) { map_put(m, xav_lbl_key(xav_i1(ins)), i) } else { m }))
    }
}

/// True when GPR bit `rb` is dead on every path from `i`: each path fully rewrites it (never cmov, setcc or another
/// partial write) or ends in `ud2`, a `ret` that returns no register of `rret` (xav-amir-tsv-ret-mask), or a runtime
/// tail transfer whose xav-amir-rt-use-mask omits it, before any read. A store that may write the multi-value count or
/// marker (xav-amir-tsv-mv-store-p) reads rdx/rcx/r8, a runtime call its argument mask and leaves `rb` as it was; a user
/// call or transfer, an indirect one, a jump table, any transfer to rt_unwind_return (which hands the unwind target the
/// multi-value registers too), an unknown label or running out of `fuel` fails closed. Labels already walked (`seen`)
/// count as covered, which closes loops. Returns `(values dead seen fuel)`.
// local
fn xav_amir_tsv_dead_p(imap: XaiInstVec, n: i64, lmap: XaiStrIntMap, rb: i64, rret: i64, i: i64, seen: XaiIntSet, fuel: i64) -> (bool, XaiIntSet, i64) {
    if ((i >= n) || (fuel <= 0)) {
        (None, seen, 0)
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        if (op == 0) {
            if seen.contains_key(i) {
                (true, seen, fuel)
            } else {
                xav_amir_tsv_dead_p(imap, n, lmap, rb, rret, al_wrap((i + 1)), map_put(seen, i, true), al_wrap((fuel - 1)))
            }
        } else if (op == 21) {
            ((((rret & 65535) & rb) == 0), seen, fuel)
        } else if (op == 75) {
            (true, seen, fuel)
        } else if ((op == 5) || (op == 7) || (op == 9)) {
            xav_amir_tsv_dead_xfer(imap, n, lmap, rb, rret, i, ins, op, seen, fuel)
        } else if ((op == 6) || (op == 8) || (op == 59) || (op == 60)) {
            (None, seen, fuel)
        } else {
            let (rm, wm, _xr, _xw) = xav_amir_rw_masks(ins);
            let rm1 = (if al_truthy(&(xav_amir_tsv_mv_store_p(ins, rret))) { (rm | 262) } else { rm });
            if (!((rm1 & rb) == 0)) {
                (None, seen, fuel)
            } else if ((!((wm & rb) == 0)) &&
                (!((op == 76) || (op == 140) || (op == 78) || (op == 139) || (op == 53)))) {
                (true, seen, fuel)
            } else {
                xav_amir_tsv_dead_p(imap, n, lmap, rb, rret, al_wrap((i + 1)), seen, al_wrap((fuel - 1)))
            }
        }
    }
}

/// xav-amir-tsv-dead-p step for a direct call `(9 tgt)`, jump `(7 tgt)` or conditional jump `(5 cc tgt)` at `i`.
// local
fn xav_amir_tsv_dead_xfer(imap: XaiInstVec, n: i64, lmap: XaiStrIntMap, rb: i64, rret: i64, i: i64, ins: Vec<Val>, op: i64, seen: XaiIntSet, fuel: i64) -> (bool, XaiIntSet, i64) {
    let tgt = (if (op == 5) { xav_i2(ins) } else { xav_i1(ins) });
    let li = if ((!(op == 9)) && (stringp(tgt) || al_truthy(&(fixnump(tgt))))) {
        al_map_get_or(lmap, xav_lbl_key(tgt), -1)
    } else {
        -1
    };
    if ((li >= 0) && (op == 7)) {
        xav_amir_tsv_dead_p(imap, n, lmap, rb, rret, li, seen, al_wrap((fuel - 1)))
    } else if (li >= 0) {
        let (ok, s2, f2) = xav_amir_tsv_dead_p(imap, n, lmap, rb, rret, li, seen, al_wrap((fuel - 1)));
        if al_truthy(&(ok)) {
            xav_amir_tsv_dead_p(imap, n, lmap, rb, rret, al_wrap((i + 1)), s2, f2)
        } else {
            (None, s2, f2)
        }
    } else if (!(stringp(tgt) && al_truthy(&(string_eq_at(tgt, 0, "rt_"))))) {
        (None, seen, fuel)
    } else if (tgt == "rt_unwind_return") {
        (None, seen, fuel)
    } else if (!((xav_amir_rt_use_mask(tgt) & rb) == 0)) {
        (None, seen, fuel)
    } else if ((op == 7) && (tgt == "rt_x64_wr_slow")) {
        (None, seen, fuel)
    } else if (op == 7) {
        (true, seen, fuel)
    } else {
        xav_amir_tsv_dead_p(imap, n, lmap, rb, rret, al_wrap((i + 1)), seen, al_wrap((fuel - 1)))
    }
}

/// True when `imap[i..n)` has an exact reload `(2 r 5 off)` (or `seen` one already) and every one leaves `r` dead
/// (xav-amir-tsv-dead-p, `ret` returning the registers of `rret`).
// local
fn xav_amir_tsv_reloads_dead_p(imap: XaiInstVec, i: i64, n: i64, off: i64, r: i64, lmap: XaiStrIntMap, rret: i64, seen: bool) -> bool {
    if (i >= n) {
        seen
    } else if al_truthy(&({
        let ins = al_at(imap, i);
        ((head(ins) == 2) && ((xav_i1(ins) == r) && ((xav_i2(ins) == 5) && (xav_i3(ins) == off))))
    })) {
        let (ok, _s, _f) = xav_amir_tsv_dead_p(imap, n, lmap, xav_bitm(r), rret, al_wrap((i + 1)), HashMap::new(), 16384);
        if al_truthy(&(ok)) {
            xav_amir_tsv_reloads_dead_p(imap, al_wrap((i + 1)), n, off, r, lmap, rret, true)
        } else {
            None
        }
    } else {
        xav_amir_tsv_reloads_dead_p(imap, al_wrap((i + 1)), n, off, r, lmap, rret, seen)
    }
}

/// True when the spill `(3 5 off r)` at `si` of caller-saved `r` only parks r for reloads that leave r dead: the slot is
/// an aligned frame word below every GC slot a collection may scan (xav-amir-tsv-gc-hi from the declared `ngc`, so the
/// parked word, which may be any caller's dead, frame or thread-context value, is never a root), nothing else can
/// observe `[rbp + off]` (xav-amir-tsv-slot-ok-p), at least one exact reload exists after the frame setup
/// (xav-amir-tsv-frame-idx, so it reads the function's own slot), and r is dead after every such reload, so the parked
/// value reaches no use and the spill reads nothing that matters, in whichever block it sits. The x86-64 RA emits such a
/// temporary save around a hoisted computation (the `lib/sat_gen.aln` `shuffle` loop preheader parks rcx in `[rbp-80]`
/// below its 5 GC slots, just after the stack-guard block), and counting it as a read made a tail caller's dead,
/// clobbered rcx an argument.
// local
fn xav_amir_tsv_save_p(imap: XaiInstVec, si: i64, off: i64, r: i64, ngc: i64) -> bool {
    let n = imap.len();
    let hi = xav_amir_tsv_gc_hi(imap, 0, n, ngc);
    if (hi >= 0) {
        if ((off & 7) == 0) {
            if (off <= al_wrap((-8 * al_wrap((hi + 2))))) {
                {
                    let lmap = xav_amir_tsv_lbl_idx(imap, 0, n, HashMap::new());
                    let fs = xav_amir_tsv_frame_idx(imap, 1, si, lmap, -1);
                    if (fs >= 0) {
                        if al_truthy(&(xav_amir_tsv_slot_ok_p(imap, 0, n, si, off, r, lmap))) {
                            xav_amir_tsv_reloads_dead_p(imap, al_wrap((fs + 1)), n, off, r, lmap, xav_amir_tsv_ret_mask(imap, 0, n, 0), None)
                        } else {
                            None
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
}

/// Summarize block `[idx, end)` for conservative live-on-entry GPR reads (mask 53199: every GPR but rsp/rbp/r12/r13):
/// `(values use-mask def-mask user-callees)` where each user callee is `(tgt . avail)`, `avail` the registers the
/// block has not yet defined at the transfer. Only full writes define a register (cmov, setcc, bsf/bsr, partial and
/// implicit writes never do), and so do the two pairs that never read their destination: setcc + movzx and bsf/bsr +
/// cmove (xav-amir-bsx-cmove-p); a frame spill feeding a trap-only leaf successor (`trap-succ`), a pure ISR prologue
/// callee-save restored only in epilogue tails, or a spill whose reloads all leave the register dead
/// (xav-amir-tsv-save-p) is no use. A multi-value count store `(71 216 r)` or `(150 216 K)` uses the
/// rdx/rcx/r8 registers its count returns (all three when the count is not an adjacent constant), since a caller reads
/// them as values after the call.
// local
fn xav_amir_blk_arg_sum(imap: XaiInstVec, idx: i64, end: i64, l2b: XaiStrIntMap, is_jtbl: bool, trap_succ: bool, entry_p: bool, ngc: i64, used: i64, defd: i64, callees: Vec<Val>) -> Val {
    if (idx >= end) {
        (used, defd, callees)
    } else {
        let ins = al_at(imap, idx);
        let op = head(ins);
        let avail = (53199 & (defd ^ 65535));
        match op {
            5 | 6 | 7 | 8 => {
                if l2b.contains_key(xav_lbl_key((if ((op == 5) || (op == 6)) { xav_i2(ins) } else { xav_i1(ins) }))) {
                    xav_amir_blk_arg_sum(imap, al_wrap((idx + 1)), end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees)
                } else {
                    xav_amir_blk_arg_xfer(imap, ins, idx, end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees, avail)
                }
            }
            9 | 59 | 60 => {
                xav_amir_blk_arg_xfer(imap, ins, idx, end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees, avail)
            }
            21 => {
                xav_amir_blk_arg_sum(imap, al_wrap((idx + 1)), end, l2b, is_jtbl, trap_succ, entry_p, ngc, (used | (1 & avail)), defd, callees)
            }
            18 => {
                if ((al_wrap((idx + 20)) == end) && al_truthy(&(xav_amir_catch_arena_unwind_p(imap, idx, end)))) {
                    ((used | (512 & avail)), defd, callees)
                } else {
                    xav_amir_blk_arg_plain(imap, ins, op, idx, end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees, avail)
                }
            }
            4 => {
                if ((al_wrap((idx + 11)) == end) && al_truthy(&(xav_amir_catch_ret_tail_p(imap, idx, end)))) {
                    let k = xav_i2(ins);
                    let rm = (if (k >= 4) { 902 } else { (if (k == 3) { 646 } else { 644 }) });
                    ((used | (rm & avail)), defd, callees)
                } else {
                    xav_amir_blk_arg_plain(imap, ins, op, idx, end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees, avail)
                }
            }
            71 => {
                if (xav_i1(ins) == 216) {
                    let r = xav_i2(ins);
                    let prv = (if (idx > 0) { al_at(imap, al_wrap((idx - 1))) } else { None });
                    let k = if (pairp(prv) && (head(prv) == 4) && (xav_i1(prv) == r) && al_truthy(&(fixnump(xav_i2(prv))))) {
                        xav_i2(prv)
                    } else {
                        4
                    };
                    let rm = (xav_bitm(r) | xav_amir_mv_need_mask(k));
                    xav_amir_blk_arg_sum(imap, al_wrap((idx + 1)), end, l2b, is_jtbl, trap_succ, entry_p, ngc, (used | (rm & avail)), defd, callees)
                } else {
                    xav_amir_blk_arg_plain(imap, ins, op, idx, end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees, avail)
                }
            }
            150 => {
                if (xav_i1(ins) == 216) {
                    let iv = xav_i2(ins);
                    let rm = xav_amir_mv_need_mask((if al_truthy(&(fixnump(iv))) { iv } else { 4 }));
                    xav_amir_blk_arg_sum(imap, al_wrap((idx + 1)), end, l2b, is_jtbl, trap_succ, entry_p, ngc, (used | (rm & avail)), defd, callees)
                } else {
                    xav_amir_blk_arg_plain(imap, ins, op, idx, end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees, avail)
                }
            }
            140 => {
                if ((al_wrap((idx + 1)) < end) &&
                    al_truthy(&(xav_amir_setcc_zext_p(al_at(imap, al_wrap((idx + 1))), ins)))) {
                    xav_amir_blk_arg_sum(imap, al_wrap((idx + 2)), end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, (defd | (xav_bitm(xav_i2(ins)) & 53199)), callees)
                } else {
                    xav_amir_blk_arg_plain(imap, ins, op, idx, end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees, avail)
                }
            }
            78 | 139 => {
                if ((al_wrap((idx + 1)) < end) &&
                    al_truthy(&(xav_amir_bsx_cmove_p(al_at(imap, al_wrap((idx + 1))), ins)))) {
                    let rm = (xav_bitm(xav_i2(ins)) | xav_bitm(nth(3, al_at(imap, al_wrap((idx + 1))))));
                    xav_amir_blk_arg_sum(imap, al_wrap((idx + 2)), end, l2b, is_jtbl, trap_succ, entry_p, ngc, (used | (rm & avail)), (defd | (xav_bitm(xav_i1(ins)) & 53199)), callees)
                } else {
                    xav_amir_blk_arg_plain(imap, ins, op, idx, end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees, avail)
                }
            }
            3 => {
                if ((xav_i1(ins) == 5) &&
                    (al_truthy(&(trap_succ)) ||
                        (al_truthy(&(fixnump(xav_i2(ins)))) &&
                            al_truthy(&(fixnump(xav_i3(ins)))) &&
                            (!((xav_bitm(xav_i3(ins)) & 4038) == 0)) &&
                            ((al_truthy(&(entry_p)) &&
                                    al_truthy(&(xav_amir_isr_pro_ok_p(imap, 0, idx, xav_i2(ins)))) &&
                                    al_truthy(&(xav_amir_isr_slot_ok_p(imap, al_wrap((idx + 1)), imap.len(), idx, xav_i2(ins), xav_i3(ins), None)))) ||
                                ((!((xav_bitm(xav_i3(ins)) & avail) == 0)) &&
                                    al_truthy(&(xav_amir_tsv_save_p(imap, idx, xav_i2(ins), xav_i3(ins), ngc)))))))) {
                    xav_amir_blk_arg_sum(imap, al_wrap((idx + 1)), end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees)
                } else {
                    xav_amir_blk_arg_plain(imap, ins, op, idx, end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees, avail)
                }
            }
            _ => {
                xav_amir_blk_arg_plain(imap, ins, op, idx, end, l2b, is_jtbl, trap_succ, entry_p, ngc, used, defd, callees, avail)
            }
        }
    }
}

/// xav-amir-blk-arg-sum step for a non-local transfer (xav-amir-xfer-arg-use): its argument uses, return-register
/// definitions and user callee edge.
// local
fn xav_amir_blk_arg_xfer(imap: XaiInstVec, ins: Vec<Val>, idx: i64, end: i64, l2b: XaiStrIntMap, is_jtbl: bool, trap_succ: bool, entry_p: bool, ngc: i64, used: i64, defd: i64, callees: Vec<Val>, avail: i64) -> Val {
    let (rm, dm, callee) = xav_amir_xfer_arg_use(imap, ins, idx, is_jtbl);
    xav_amir_blk_arg_sum(imap, al_wrap((idx + 1)), end, l2b, is_jtbl, trap_succ, entry_p, ngc, (used | (rm & avail)), (defd | (dm & 53199)), (if callee.is_none() { callees } else { cons(cons(callee, avail), callees) }))
}

/// xav-amir-blk-arg-sum step for any other instruction: its GPR reads are uses, and only a full write (never cmov,
/// setcc, bsf/bsr or syscall) defines its destination.
// local
fn xav_amir_blk_arg_plain(imap: XaiInstVec, ins: Vec<Val>, op: i64, idx: i64, end: i64, l2b: XaiStrIntMap, is_jtbl: bool, trap_succ: bool, entry_p: bool, ngc: i64, used: i64, defd: i64, callees: Vec<Val>, avail: i64) -> Val {
    let (rm, wm, _xr, _xw) = xav_amir_rw_masks(ins);
    let full_w = (!((op == 76) || (op == 140) || (op == 78) || (op == 139) || (op == 53)));
    xav_amir_blk_arg_sum(imap, al_wrap((idx + 1)), end, l2b, is_jtbl, trap_succ, entry_p, ngc, (used | (rm & avail)), (if al_truthy(&(full_w)) { (defd | (wm & 53199)) } else { defd }), callees)
}

/// Summarize every block `b` in `[b, nb)` of one MIR function into `!vec` slot `b` = `(vec use-mask def-mask succs callees)`.
// local
// !unique: acc: (!vec any)
fn xav_amir_fn_arg_blks(b: i64, nb: i64, bmap: XaiBlkVec, imap: XaiInstVec, llist: Vec<Val>, l2b: XaiStrIntMap, fn_name: String, ngc: i64, has_jtbl: bool, jtbl_map: XaiJtblMap, acc: Vec<Val>, acyc: bool, cl: Vec<Val>) -> Val {
    if (b >= nb) {
        (true, acc, acyc, cl)
    } else {
        let (succs, is_jtbl, err, _dt) = xav_amir_block_succs(b, nb, bmap, imap, llist, l2b, fn_name, has_jtbl, jtbl_map);
        if (!err.is_none()) {
            xav_amir_fn_arg_blks(al_wrap((b + 1)), nb, bmap, imap, llist, l2b, fn_name, ngc, has_jtbl, jtbl_map, map_put(acc, b, vec![53199, 0, None, None]), acyc, cl)
        } else {
            let br = al_at(bmap, b);
            let trap_succ = if pairp(succs) {
                if tail(succs).is_none() {
                    {
                        let sbr = al_at(bmap, head(succs));
                        xav_amir_trap_leaf_blk_p(imap, head(sbr), tail(sbr), None)
                    }
                } else {
                    None
                }
            } else {
                None
            };
            let (u, d, cs) = xav_amir_blk_arg_sum(imap, head(br), tail(br), l2b, is_jtbl, trap_succ, (b == 0), ngc, 0, 0, None);
            xav_amir_fn_arg_blks(al_wrap((b + 1)), nb, bmap, imap, llist, l2b, fn_name, ngc, has_jtbl, jtbl_map, map_put(acc, b, vec![u, d, succs, cs]), (if al_truthy(&(acyc)) { xav_amir_succs_after_p(succs, b) } else { None }), {
                let cl1 = (if cs.is_none() { cl } else { xav_amir_cs_tgts(cs, cl) });
                if al_truthy(&(xav_amir_has_blk_p(succs, 0))) {
                    cons(fn_name, cl1)
                } else {
                    cl1
                }
            })
        }
    }
}

/// True when block id `k` is in `succs`.
// local
fn xav_amir_has_blk_p(succs: XaiIntList, k: i64) -> bool {
    if succs.is_none() {
        None
    } else if (head(succs) == k) {
        true
    } else {
        xav_amir_has_blk_p(tail(succs), k)
    }
}

/// True when every successor block id in `succs` is greater than `b` (no back edge or self loop).
// local
fn xav_amir_succs_after_p(succs: XaiIntList, b: i64) -> bool {
    if succs.is_none() {
        true
    } else if (head(succs) <= b) {
        None
    } else {
        xav_amir_succs_after_p(tail(succs), b)
    }
}

/// Live-on-entry mask of block 0 under the current callee masks using a flat `!i64-vec` (slot `nb` = changed flag).
// local
fn xav_amir_fn_live_in(nb: i64, bsum: Vec<Val>, masks: XaiStrIntMap, acyc: bool) -> i64 {
    if (nb <= 0) {
        0
    } else if al_truthy(&(acyc)) {
        (xav_amir_fn_liveness_pass(al_wrap((nb - 1)), nb, bsum, masks, vec![0; (al_wrap((nb + 1))) as usize]))[0]
    } else {
        xav_amir_fn_liveness_fix(nb, bsum, masks, vec![0; (al_wrap((nb + 1))) as usize], al_wrap((24 + nb)))
    }
}

/// Union the live-in masks `lin` (borrowed `&i64-vec`) of successor blocks `succs`.
// local
fn xav_amir_succ_live_or(succs: XaiIntList, lin: &[i64], acc: i64) -> i64 {
    if succs.is_none() {
        acc
    } else {
        xav_amir_succ_live_or(tail(succs), lin, (acc | al_vec_ref(lin, head(succs))))
    }
}

/// Fold the current callee masks `masks` over one block's `(tgt . avail)` callee list.
// local
fn xav_amir_arg_edges_or(cs: Vec<Val>, masks: XaiStrIntMap, acc: i64) -> i64 {
    if cs.is_none() {
        acc
    } else {
        let c = head(cs);
        xav_amir_arg_edges_or(tail(cs), masks, (acc | (al_map_get_or(masks, head(c), 53199) & tail(c))))
    }
}

/// One in-place backward liveness pass over blocks `b` down to 0 on `!i64-vec` `lin` (sets `lin[nb] = 1` on change).
// local
// !unique: lin: !i64-vec, -> !i64-vec
fn xav_amir_fn_liveness_pass(b: i64, nb: i64, bsum: Vec<Val>, masks: XaiStrIntMap, lin: Vec<i64>) -> Vec<i64> {
    if (b < 0) {
        lin
    } else {
        let v = al_at(bsum, b);
        let cs = al_at(v, 3);
        let u = (if cs.is_none() { al_at(v, 0) } else { xav_amir_arg_edges_or(cs, masks, al_at(v, 0)) });
        let nv = (u | (xav_amir_succ_live_or(al_at(v, 2), &lin, 0) & (53199 & (al_at(v, 1) ^ 65535))));
        let ov = al_vec_ref(lin, b);
        if (nv == ov) {
            xav_amir_fn_liveness_pass(al_wrap((b - 1)), nb, bsum, masks, lin)
        } else {
            xav_amir_fn_liveness_pass(al_wrap((b - 1)), nb, bsum, masks, i64_vec_set(i64_vec_set(lin, b, nv), nb, 1))
        }
    }
}

/// Iterate intra-procedural liveness to its fixed point in place on `!i64-vec` and return block 0's live-in mask.
// local
// !unique: lin: !i64-vec
fn xav_amir_fn_liveness_fix(nb: i64, bsum: Vec<Val>, masks: XaiStrIntMap, lin: Vec<i64>, steps: i64) -> i64 {
    if (steps <= 0) {
        53199
    } else {
        let lin2: Vec<i64> = xav_amir_fn_liveness_pass(al_wrap((nb - 1)), nb, bsum, masks, i64_vec_set(lin, nb, 0)); // !unique
        if (al_vec_ref(lin2, nb) == 1) {
            xav_amir_fn_liveness_fix(nb, bsum, masks, lin2, al_wrap((steps - 1)))
        } else {
            lin2[0]
        }
    }
}

/// True when some block in `[b, nb)` has a user callee.
// local
fn xav_amir_fn_has_callees_p(b: i64, nb: i64, bsum: Vec<Val>) -> bool {
    if (b >= nb) {
        None
    } else if (!((al_at(al_at(bsum, b), 3)).is_none())) {
        true
    } else {
        xav_amir_fn_has_callees_p(al_wrap((b + 1)), nb, bsum)
    }
}

/// Minimum straight-line MV count over every `ret` of a function and its non-local tail callees: (values k callees);
/// an indirect tail jump that is no verified jump-table dispatch, or a tail transfer into the runtime, proves only 1.
// local
fn xav_amir_fn_mv_scan(imap: XaiInstVec, i: i64, n: i64, l2b: XaiStrIntMap, mink: i64, tcallees: Vec<Val>) -> Val {
    if ((i >= n) || (mink <= 1)) {
        (mink, tcallees)
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        if (op == 21) {
            let k = xav_amir_ret_mv_k_loop(imap, al_wrap((i - 1)), 16, None, None, 0);
            xav_amir_fn_mv_scan(imap, al_wrap((i + 1)), n, l2b, (if (k < mink) { k } else { mink }), tcallees)
        } else if ((op == 7) || (op == 8) || (op == 5) || (op == 6)) {
            let tgt = (if ((op == 5) || (op == 6)) { xav_i2(ins) } else { xav_i1(ins) });
            if (l2b.contains_key(xav_lbl_key(tgt)) || al_truthy(&(xav_trap_label_p(tgt)))) {
                xav_amir_fn_mv_scan(imap, al_wrap((i + 1)), n, l2b, mink, tcallees)
            } else if (stringp(tgt) && (!(al_truthy(&(string_eq_at(tgt, 0, "rt_")))))) {
                xav_amir_fn_mv_scan(imap, al_wrap((i + 1)), n, l2b, mink, cons(tgt, tcallees))
            } else {
                (1, None)
            }
        } else if (op == 60) {
            let (_jl, tlbl) = xav_amir_jtbl_load_site(imap, 0, al_wrap((i - 1)), xav_i1(ins), 3);
            if tlbl.is_none() {
                (1, None)
            } else {
                xav_amir_fn_mv_scan(imap, al_wrap((i + 1)), n, l2b, mink, tcallees)
            }
        } else {
            xav_amir_fn_mv_scan(imap, al_wrap((i + 1)), n, l2b, mink, tcallees)
        }
    }
}

/// Targets of one block's `(tgt . avail)` callee list consed onto `acc`, a self transfer included (a function that
/// reads r10 and calls or jumps to itself is a closure-environment sink, xav-amir-env-callers).
// local
fn xav_amir_cs_tgts(cs: Vec<Val>, acc: Val) -> Vec<Val> {
    if cs.is_none() {
        acc
    } else {
        xav_amir_cs_tgts(tail(cs), cons(head(head(cs)), acc))
    }
}

/// Per-function pre-pass: index one well-formed MIR function entry (kept in `icache` for xav-amir-verify-fn) and fold
/// its argument-liveness block summaries, local live-in mask and MV-count scan into `(masks cfgs mvmap edges)`, and
/// its references to other user functions (direct transfers, lea-rip entry addresses) and static closure records into
/// `xrefs` as `(fn callees erefs crefs)` (xav-amir-env-callers, xav-env-ungrounded, xav-sclo-roots).
// local
fn xav_amir_interproc_fn(fe: Val, masks: XaiStrIntMap, cfgs: Vec<Val>, mvmap: XaiStrIntMap, edges: Vec<Val>, icache: HashMap<Val, Val>, xrefs: Vec<Val>) -> Val {
    let fn_name = (nth(0, fe)).to_string();
    let idx_res = xav_index_fn(nth(4, fe));
    let n = nth(0, idx_res);
    let imap = nth(1, idx_res);
    let bmap = nth(2, idx_res);
    let nb = nth(3, idx_res);
    let l2b = nth(4, idx_res);
    let llist = nth(5, idx_res);
    let has_jtbl = (xav_list_len(fe) == 6);
    let jmap = if al_truthy(&(has_jtbl)) {
        {
            let (jok, _je, jm, _cl) = xav_amir_build_jtbl_map(nth(5, fe), l2b, fn_name, HashMap::new(), HashMap::new());
            if al_truthy(&(jok)) {
                jm
            } else {
                HashMap::new()
            }
        }
    } else {
        HashMap::new()
    };
    let (ok_s, bsum, acyc, cl) = xav_amir_fn_arg_blks(0, nb, bmap, imap, llist, l2b, fn_name, nth(1, fe), has_jtbl, jmap, vec![None; (nb) as usize], true, None);
    let (mk, tcs) = xav_amir_fn_mv_scan(imap, 0, n, l2b, 5, None);
    let m0 = (if al_truthy(&(ok_s)) { xav_amir_fn_live_in(nb, bsum, masks, acyc) } else { 53199 });
    let init_k = (if (mk <= 1) { 1 } else { (if (mk > 4) { (if tcs.is_none() { 1 } else { 4 }) } else { mk }) });
    let er = nth(9, idx_res);
    let cr = nth(10, idx_res);
    (map_put(masks, fn_name, m0), if (al_truthy(&(ok_s)) && al_truthy(&(xav_amir_fn_has_callees_p(0, nb, bsum)))) {
        cons(vec![fn_name, nb, bsum, acyc], cfgs)
    } else {
        cfgs
    }, (if (init_k > 1) { map_put(mvmap, fn_name, init_k) } else { mvmap }), (if ((init_k > 1) && (!tcs.is_none())) { cons(cons(fn_name, tcs), edges) } else { edges }), map_put(icache, fn_name, idx_res), if (cl.is_none() && er.is_none() && cr.is_none()) {
        xrefs
    } else {
        cons(vec![fn_name, cl, er, cr], xrefs)
    })
}

/// Run the Analysis 1 bounds check (xav-amir-fn-bounds-err with the local labels of `llmaps`, rt context `bx` =
/// `(fn-entries code-lbls strict-p)`) and then xav-amir-interproc-fn over every function entry in order, so each
/// function's code is walked while it is cache-hot and the summaries only ever read operands that passed the check:
/// (values berr masks cfgs mvmap edges icache xrefs), berr the first bounds error (the walk stops there).
// local
fn xav_amir_interproc_init(fents: Vec<Val>, llmaps: Vec<Val>, bx: Vec<Val>, masks: XaiStrIntMap, cfgs: Vec<Val>, mvmap: XaiStrIntMap, edges: Vec<Val>, icache: HashMap<Val, Val>, xrefs: Vec<Val>) -> Val {
    if fents.is_none() {
        (None, masks, cfgs, mvmap, edges, icache, xrefs)
    } else {
        let berr = xav_amir_fn_bounds_err(
            head(fents),
            (if pairp(llmaps) { head(llmaps) } else { None }),
            nth(0, bx),
            nth(1, bx),
            nth(2, bx),
            (if (xav_list_len(bx) >= 4) { nth(3, bx) } else { None })
        );
        if (!berr.is_none()) {
            (berr, masks, cfgs, mvmap, edges, icache, xrefs)
        } else {
            let (m1, c1, v1, e1, i1, x1) = xav_amir_interproc_fn(head(fents), masks, cfgs, mvmap, edges, icache, xrefs);
            xav_amir_interproc_init(tail(fents), (if pairp(llmaps) { tail(llmaps) } else { None }), bx, m1, c1, v1, e1, i1, x1)
        }
    }
}

/// One inter-procedural least-fixed-point pass of the argument masks over the summaries `cfgs`: (values masks chg).
// local
fn xav_amir_arg_masks_pass(cfgs: Vec<Val>, masks: XaiStrIntMap, chg: bool) -> Val {
    if cfgs.is_none() {
        (masks, chg)
    } else {
        let e = head(cfgs);
        let fn_ = nth(0, e);
        let ov = al_map_get_or(masks, fn_, 0);
        let nv = (ov | xav_amir_fn_live_in(nth(1, e), nth(2, e), masks, nth(3, e)));
        if (nv == ov) {
            xav_amir_arg_masks_pass(tail(cfgs), masks, chg)
        } else {
            xav_amir_arg_masks_pass(tail(cfgs), map_put(masks, fn_, nv), true)
        }
    }
}

/// Set every function of `cfgs` to the all-GPR mask 53199 (fail closed when the fixed point is not reached).
// local
fn xav_amir_arg_masks_top(cfgs: Vec<Val>, masks: XaiStrIntMap) -> XaiStrIntMap {
    if cfgs.is_none() {
        masks
    } else {
        xav_amir_arg_masks_top(tail(cfgs), map_put(masks, nth(0, head(cfgs)), 53199))
    }
}

/// Iterate the argument masks to their least fixed point; each pass grows some mask by a bit, so 16 bits per function
/// plus one bound it, and an unconverged result fails closed to 53199 for every function with callees.
// local
fn xav_amir_arg_masks_fix(cfgs: Vec<Val>, masks: XaiStrIntMap, steps: i64) -> XaiStrIntMap {
    if (steps <= 0) {
        xav_amir_arg_masks_top(cfgs, masks)
    } else {
        let (m2, chg) = xav_amir_arg_masks_pass(cfgs, masks, None);
        if al_truthy(&(chg)) {
            xav_amir_arg_masks_fix(cfgs, m2, al_wrap((steps - 1)))
        } else {
            m2
        }
    }
}

/// Minimum MV count over the tail callees `tcs` (an unknown callee counts as 1).
// local
fn xav_amir_mv_min_tcs(tcs: Vec<Val>, mvmap: XaiStrIntMap, acc: i64) -> i64 {
    if (tcs.is_none() || (acc <= 1)) {
        acc
    } else {
        let ck = al_map_get_or(mvmap, head(tcs), 1);
        xav_amir_mv_min_tcs(tail(tcs), mvmap, (if (ck < acc) { ck } else { acc }))
    }
}

/// One greatest-fixed-point pruning pass of `fn-mv-min` over the tail-call edges: (values mvmap chg).
// local
fn xav_amir_mv_min_pass(edges: Vec<Val>, mvmap: XaiStrIntMap, chg: bool) -> Val {
    if edges.is_none() {
        (mvmap, chg)
    } else {
        let e = head(edges);
        let fn_ = head(e);
        let ov = al_map_get_or(mvmap, fn_, 1);
        let nv = xav_amir_mv_min_tcs(tail(e), mvmap, ov);
        if (nv == ov) {
            xav_amir_mv_min_pass(tail(edges), mvmap, chg)
        } else {
            xav_amir_mv_min_pass(tail(edges), (if (nv <= 1) { map_del(mvmap, fn_) } else { map_put(mvmap, fn_, nv) }), true)
        }
    }
}

/// Iterate `fn-mv-min` pruning to convergence; an unconverged result fails closed to the empty map (every count 1).
// local
fn xav_amir_mv_min_fix(edges: Vec<Val>, mvmap: XaiStrIntMap, steps: i64) -> XaiStrIntMap {
    if (steps <= 0) {
        HashMap::new()
    } else {
        let (m2, chg) = xav_amir_mv_min_pass(edges, mvmap, None);
        if al_truthy(&(chg)) {
            xav_amir_mv_min_fix(edges, m2, al_wrap((steps - 1)))
        } else {
            m2
        }
    }
}

/// Seed every function of the dump with mask 0 (the least-fixed-point bottom); callees outside the dump default to 53199.
/// It runs before the bounds check of xav-amir-interproc-init, so a malformed (non-list) entry is skipped here.
// local
fn xav_amir_arg_masks_seed(fents: Vec<Val>, masks: XaiStrIntMap) -> XaiStrIntMap {
    if (!pairp(fents)) {
        masks
    } else if (!pairp(head(fents))) {
        xav_amir_arg_masks_seed(tail(fents), masks)
    } else {
        xav_amir_arg_masks_seed(tail(fents), map_put(masks, (nth(0, head(fents))).to_string(), 0))
    }
}

/// True when `masks` marks user function `lbl` of this dump as reading r10 on entry (live-on-entry bit 1024).
// local
fn xav_amir_reads_r10_p(lbl: Val, masks: XaiStrIntMap) -> bool {
    (stringp(lbl) && (masks.contains_key(lbl) && (!((masks.get(lbl) & 1024) == 0))))
}

/// True when some target in `ts` reads r10 on entry (xav-amir-reads-r10-p).
// local
fn xav_amir_any_r10_reader_p(ts: Vec<Val>, masks: XaiStrIntMap) -> bool {
    if ts.is_none() {
        None
    } else if al_truthy(&(xav_amir_reads_r10_p(head(ts), masks))) {
        true
    } else {
        xav_amir_any_r10_reader_p(tail(ts), masks)
    }
}

/// Functions of the `(fn callees erefs)` references `xrefs` with a direct transfer (a self transfer included) into
/// an r10-reading closure body under the final masks: CFI sinks, so their CFI words are tracked (xav-amir-verify-fn).
// local
fn xav_amir_env_callers(xrefs: Vec<Val>, masks: XaiStrIntMap, callers: XaiStrSet) -> XaiStrSet {
    if xrefs.is_none() {
        callers
    } else {
        let x = head(xrefs);
        xav_amir_env_callers(tail(xrefs), masks, if al_truthy(&(xav_amir_any_r10_reader_p(nth(1, x), masks))) {
            map_put(callers, nth(0, x), true)
        } else {
            callers
        })
    }
}

/// Reference graph `(fn . targets)` of every function entry of `fents`, the targets its direct transfers name and the
/// entries whose exact address it takes (the `xrefs` of xav-amir-interproc-fn), for xav-env-ungrounded.
// local
fn xav_amir_env_adjl(fents: Vec<Val>, xm: HashMap<Val, Val>, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(fents)) {
        acc
    } else {
        let fn_ = (if pairp(head(fents)) { (nth(0, head(fents))).to_string() } else { "" });
        xav_amir_env_adjl(tail(fents), xm, cons(cons(fn_, al_map_get_or(xm, fn_, None)), acc))
    }
}

/// Map from each function of `xrefs` to its callee and entry-address targets.
// local
fn xav_amir_xrefs_map(xrefs: Vec<Val>, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if xrefs.is_none() {
        m
    } else {
        let x = head(xrefs);
        xav_amir_xrefs_map(tail(xrefs), map_put(m, nth(0, x), xav_append_fast(nth(1, x), nth(2, x))))
    }
}

/// Functions of `fents` that read r10 on entry (xav-amir-reads-r10-p), as a set.
// local
fn xav_amir_r10_readers(fents: Vec<Val>, masks: XaiStrIntMap, acc: XaiStrSet) -> XaiStrSet {
    if (!pairp(fents)) {
        acc
    } else {
        let fn_ = (if pairp(head(fents)) { (nth(0, head(fents))).to_string() } else { "" });
        xav_amir_r10_readers(tail(fents), masks, (if al_truthy(&(xav_amir_reads_r10_p(fn_, masks))) { map_put(acc, fn_, true) } else { acc }))
    }
}

/// True when `lbl` names the program's synthetic top-level entry, which the runtime start code calls by name
/// (`xfn___air_top_init*`, or the XAO `xa_top_*` / `xfn_xa_top_*` init of an object module).
pub fn xav_amir_top_entry_lbl_p(lbl: Val) -> bool {
    if stringp(lbl) {
        if (string_find(lbl, "__air_top_init", 0) >= 0) {
            true
        } else {
            al_or(string_eq_at(lbl, 0, "xa_top_"), || string_eq_at(lbl, 0, "xfn_xa_top_"))
        }
    } else {
        None
    }
}

/// True when `lbl` names an externally callable entry (`xfn:*` bare or object-prefixed, non-lambda `<objpfx>xfn_*`,
/// or C-ABI `alien_*`) whose entry or 0-capture static closure record another unit or C caller may invoke without a
/// verified closure environment (matching the cross-unit complement of xav-sclo-same-unit-p).
pub fn xav_env_ext_entry_p(lbl: Val) -> bool {
    if stringp(lbl) {
        al_or(
            xav_amir_user_ns_p(lbl, "xfn:"),
            || al_or(
                xav_str_starts_with_p(lbl, "alien_"),
                || if (xav_amir_objpfx_len(lbl) > 0) {
                    if al_truthy(&(xav_amir_user_ns_p(lbl, "xfn_"))) {
                        (!(al_truthy(&(xav_amir_user_ns_p(lbl, "xfn_lam_")))))
                    } else {
                        None
                    }
                } else {
                    None
                }
            )
        )
    } else {
        None
    }
}

/// True when another Tier A unit may branch to, call, or take the entry address of undefined code label `lbl`:
/// an externally callable Alien entry (xav-env-ext-entry-p), never a C-ABI `alien_*` wrapper, `rt_*`, or a
/// runtime-reserved namespace. Exact caller-side dual of xav-env-ext-entry-p.
pub fn xav_env_ext_call_p(lbl: Val) -> bool {
    if stringp(lbl) {
        if (!(al_truthy(&(xav_str_starts_with_p(lbl, "rt_"))))) {
            if (!(al_truthy(&(xav_str_starts_with_p(lbl, "alien_"))))) {
                (if (!al_truthy(&(xav_amir_rt_reserved_lbl_p(lbl)))) { xav_env_ext_entry_p(lbl) } else { None })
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

/// True when `lbl` may be defined as a function entry in an AArch64 MIR dump: user code namespaces (`xfn_*` / `xfn:*`,
/// bare or behind an XAO object prefix), or (only for Tier B `a64-alien-s` Layer-0 leaf modules, `s-mode-p`) non-data,
/// non-local identifiers; never `rt_*`, runtime-reserved namespaces, or C/M4b trampolines (`main`, `alien_*`).
pub fn xav_a64_fn_lbl_ok_p(lbl: Val, s_mode_p: bool) -> bool {
    if stringp(lbl) {
        if (lbl.len() > 0) {
            if (!(al_truthy(&(xav_str_starts_with_p(lbl, "rt_"))))) {
                if (!al_truthy(&(xav_amir_rt_reserved_lbl_p(lbl)))) {
                    if (!al_truthy(&(xav_amir_rt_tramp_code_lbl_p(lbl)))) {
                        if al_truthy(&(s_mode_p)) {
                            ((!al_truthy(&(xav_a64_data_lbl_p(lbl)))) && (!al_truthy(&(xav_a64_local_lbl_p(lbl)))))
                        } else {
                            al_or(xav_amir_user_ns_p(lbl, "xfn_"), || xav_amir_user_ns_p(lbl, "xfn:"))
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

/// Reverse edges of the reference graph `adjl` (`(fn . targets)` pairs) restricted to the functions of `nset`: a map
/// from each such target to its referrers other than itself.
// local
fn xav_env_rev(adjl: Vec<Val>, nset: XaiStrSet, rev: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if adjl.is_none() {
        rev
    } else {
        xav_env_rev(tail(adjl), nset, xav_env_rev_tgts(tail(head(adjl)), head(head(adjl)), nset, rev))
    }
}

/// xav-env-rev over the targets `ts` of function `fn`.
// local
fn xav_env_rev_tgts(ts: Vec<Val>, fn_: Val, nset: XaiStrSet, rev: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (!pairp(ts)) {
        rev
    } else if ((head(ts) == fn_) || (!nset.contains_key(head(ts)))) {
        xav_env_rev_tgts(tail(ts), fn_, nset, rev)
    } else {
        xav_env_rev_tgts(tail(ts), fn_, nset, map_put(rev, head(ts), cons(fn_, al_map_get_or(rev, head(ts), None))))
    }
}

/// True when every label of `ls` is in `m`.
// local
fn xav_env_all_in_p(ls: Vec<Val>, m: Val) -> bool {
    if ls.is_none() {
        true
    } else if (!m.contains_key(head(ls))) {
        None
    } else {
        xav_env_all_in_p(tail(ls), m)
    }
}

/// One pass of the dead-lambda greatest fixed point over the lambda names `ls`: drop from `dead` every lambda with a
/// referrer outside `dead`; (values dead changed).
// local
fn xav_env_dead_pass(ls: Vec<Val>, rev: HashMap<Val, Val>, dead: XaiStrSet, chg: bool) -> (XaiStrSet, bool) {
    if ls.is_none() {
        (dead, chg)
    } else if (dead.contains_key(head(ls)) &&
        (!(al_truthy(&(xav_env_all_in_p(al_map_get_or(rev, head(ls), None), dead)))))) {
        xav_env_dead_pass(tail(ls), rev, map_del(dead, head(ls)), true)
    } else {
        xav_env_dead_pass(tail(ls), rev, dead, chg)
    }
}

/// Iterate xav-env-dead-pass until no lambda leaves `dead` (at most one pass per lambda plus one).
// local
fn xav_env_dead_fix(ls: Vec<Val>, rev: HashMap<Val, Val>, dead: XaiStrSet, k: i64) -> XaiStrSet {
    let (d2, chg) = xav_env_dead_pass(ls, rev, dead, None);
    if (al_truthy(&(chg)) && (k > 0)) {
        xav_env_dead_fix(ls, rev, d2, al_wrap((k - 1)))
    } else {
        d2
    }
}

/// Forward closure of the grounded set `g` from the worklist `wl` over the reference map `adj`.
// local
fn xav_env_ground(wl: Vec<Val>, adj: HashMap<Val, Val>, g: XaiStrSet) -> XaiStrSet {
    if wl.is_none() {
        g
    } else {
        let (g2, wl2) = xav_env_ground_tgts(al_map_get_or(adj, head(wl), None), g, tail(wl));
        xav_env_ground(wl2, adj, g2)
    }
}

/// Add the targets `ts` not yet in `g` to `g` and to the worklist `wl`: (values g wl).
// local
fn xav_env_ground_tgts(ts: Vec<Val>, g: XaiStrSet, wl: Vec<Val>) -> (XaiStrSet, Vec<Val>) {
    if (!pairp(ts)) {
        (g, wl)
    } else if g.contains_key(head(ts)) {
        xav_env_ground_tgts(tail(ts), g, wl)
    } else {
        xav_env_ground_tgts(tail(ts), map_put(g, head(ts), true), cons(head(ts), wl))
    }
}

/// Environment readers of the reference graph `adjl` (`(fn . targets)` for every function of the dump) with no verified
/// producer: maps each refused reader name (`readers`) to `t` when it is the named program entry
/// (xav-amir-top-entry-lbl-p), an externally callable entry (xav-env-ext-entry-p), or ungrounded (no non-reader outside
/// the dead lambdas reaches it, unless dead itself), and to `'wp-top` when it is a locally grounded bare whole-program
/// top-level function (`xfn_*` outside `xfn_lam_*`, which the host can enter via its static closure record or C/lib
/// trampoline). O(V + E) apart from the dead-lambda fixpoint.
pub fn xav_env_ungrounded(adjl: Vec<Val>, readers: XaiStrSet) -> HashMap<Val, Val> {
    let nset = xav_list_fold(
        (|acc: XaiStrSet, c| -> XaiStrSet {
            map_put(acc, head(c), true)
        }),
        HashMap::new(),
        adjl
    );
    let adj = xav_list_fold(
        (|acc: HashMap<Val, Val>, c| -> HashMap<Val, Val> {
            map_put(acc, head(c), tail(c))
        }),
        HashMap::new(),
        adjl
    );
    let rev = xav_env_rev(adjl, nset, HashMap::new());
    let lams = xav_list_fold(
        (|acc: Vec<Val>, c| -> Vec<Val> {
            if al_truthy(&(xav_amir_user_ns_p(head(c), "xfn_lam_"))) {
                cons(head(c), acc)
            } else {
                acc
            }
        }),
        None,
        adjl
    );
    let dead = xav_env_dead_fix(lams, rev, xav_list_fold(
        (|acc: XaiStrSet, l| -> XaiStrSet {
            map_put(acc, l, true)
        }),
        HashMap::new(),
        lams
    ), al_wrap((xav_list_len(lams) + 1)));
    let seeds = xav_list_fold(
        (|acc: Vec<Val>, c| -> Vec<Val> {
            if (readers.contains_key(head(c)) || dead.contains_key(head(c))) {
                acc
            } else {
                cons(head(c), acc)
            }
        }),
        None,
        adjl
    );
    let g = xav_env_ground(seeds, adj, xav_list_fold(
        (|acc: XaiStrSet, l| -> XaiStrSet {
            map_put(acc, l, true)
        }),
        HashMap::new(),
        seeds
    ));
    xav_list_fold(
        (|acc: HashMap<Val, Val>, c| -> HashMap<Val, Val> {
            let fn_ = head(c);
            if (!readers.contains_key(fn_)) {
                acc
            } else if (al_truthy(&(xav_amir_top_entry_lbl_p(fn_))) ||
                al_truthy(&(xav_env_ext_entry_p(fn_))) ||
                ((!g.contains_key(fn_)) && (!dead.contains_key(fn_)))) {
                map_put(acc, fn_, true)
            } else if (al_truthy(&(xav_amir_user_ns_p(fn_, "xfn_"))) &&
                (!(al_truthy(&(xav_amir_user_ns_p(fn_, "xfn_lam_")))))) {
                map_put(acc, fn_, sym("wp-top"))
            } else {
                acc
            }
        }),
        HashMap::new(),
        adjl
    )
}

/// True when `lbl` names a static closure record of the user namespace (`xclo_*` / `xclo:*`, bare or behind an object
/// prefix, xav-amir-user-ns-p).
pub fn xav_sclo_lbl_p(lbl: Val) -> bool {
    if stringp(lbl) {
        al_or(xav_amir_user_ns_p(lbl, "xclo_"), || xav_amir_user_ns_p(lbl, "xclo:"))
    } else {
        None
    }
}

/// Index `k` of the `<digits>` that end `lbl` at `n` when its rest from `i` is `lam_t_<digits>` or
/// `lam_f<digits>_<digits>` (a lifted-lambda record), else -1.
// local
fn xav_sclo_lam_idx(lbl: String, i: i64, n: i64) -> i64 {
    if (!((al_wrap((i + 5)) < n) && al_truthy(&(string_eq_at(lbl, i, "lam_"))))) {
        -1
    } else if al_truthy(&(string_eq_at(lbl, al_wrap((i + 4)), "t_"))) {
        let k = al_wrap((i + 6));
        if ((k < n) && (xav_amir_digit_end(lbl, k, n) == n)) {
            k
        } else {
            -1
        }
    } else if al_truthy(&(string_eq_at(lbl, al_wrap((i + 4)), "f"))) {
        let e = xav_amir_digit_end(lbl, al_wrap((i + 5)), n);
        if ((e > al_wrap((i + 5))) &&
            (al_wrap((e + 1)) < n) &&
            (al_at(lbl, e) == 95) &&
            (xav_amir_digit_end(lbl, al_wrap((e + 1)), n) == n)) {
            al_wrap((e + 1))
        } else {
            -1
        }
    } else {
        -1
    }
}

/// Function labels static closure record `lbl` may hold under the compiler's naming (the lambda body and, for an
/// `xclo_lam_*` record, also the plain `xfn_lam_*` reading, so either spelling is checked), or nil when `lbl` is no
/// static closure record (xav-sclo-lbl-p).
pub fn xav_sclo_code_lbls(lbl: Val) -> Vec<Val> {
    if (!al_truthy(&(xav_sclo_lbl_p(lbl)))) {
        None
    } else {
        let p = xav_amir_objpfx_len(lbl);
        let n = lbl.len();
        let pf = (&lbl[0..p] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let rest = (&lbl[al_wrap((p + 5))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if al_truthy(&(string_eq_at(lbl, p, "xclo:"))) {
            vec![concat(pf, "xfn:", rest)]
        } else {
            let k = xav_sclo_lam_idx(lbl, al_wrap((p + 5)), n);
            let direct = concat(pf, "xfn_", rest);
            if (k < 0) {
                vec![direct]
            } else {
                vec![
                    concat(pf, "xfn_lam_", (&lbl[k..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
                    direct
                ]
            }
        }
    }
}

/// First label of `ls` in `m`, or nil.
// local
fn xav_sclo_first_in(ls: Val, m: Val) -> Val {
    if ls.is_none() {
        None
    } else if m.contains_key(head(ls)) {
        head(ls)
    } else {
        xav_sclo_first_in(tail(ls), m)
    }
}

/// True when static closure record `lbl` must hold a function of the dump itself: any lambda record (`<pfx>xclo_lam_*`,
/// since the entire lambda namespace is private to its unit and never externally callable) or an unprefixed `xclo_*`
/// record. Exact complement of xav-env-ext-entry-p on user static closure records: only non-lambda `<pfx>xclo_*` or
/// exported `xclo:` records may name code outside the dump in Tier A.
// local
fn xav_sclo_same_unit_p(lbl: String) -> bool {
    let p = xav_amir_objpfx_len(lbl);
    if al_truthy(&(string_eq_at(lbl, p, "xclo_"))) {
        (if (p == 0) { true } else { string_eq_at(lbl, p, "xclo_lam_") })
    } else {
        None
    }
}

/// Why the dump may not materialize static closure record `lbl`, or nil: its function (xav-sclo-code-lbls) reads the
/// closure environment register `env` on entry (`readers`), or it is none of the dump's functions `fns` while the record
/// is a same-unit one (xav-sclo-same-unit-p) or Tier B (`strict-p`) is on. In Tier A a top-level record of another unit
/// names an externally callable entry (xav-env-ext-entry-p), which that unit forbids from reading the environment.
pub fn xav_sclo_err(lbl: Val, fns: Val, readers: XaiStrSet, env: String, strict_p: bool) -> Option<String> {
    let cs = xav_sclo_code_lbls(lbl);
    let rd = xav_sclo_first_in(cs, readers);
    if cs.is_none() {
        None
    } else if (!rd.is_none()) {
        concat("static closure record ", lbl, " materialized for ", rd, ", which reads ", env, " as its closure environment (its captured slots lie past the 0-capture static record)")
    } else if ((xav_sclo_first_in(cs, fns)).is_none() &&
        (al_truthy(&(strict_p)) || al_truthy(&(xav_sclo_same_unit_p(lbl))))) {
        concat("static closure record ", lbl, " of a function this dump does not define")
    } else {
        None
    }
}

/// First refusal (xav-sclo-err) among the static closure labels `ls` (a function's lea-rip `(idx . lbl)` records when
/// `pairs`, else its AArch64 transfer and `adr-lbl` targets, of which only static closure records count), or nil.
// local
fn xav_sclo_first_err(ls: Vec<Val>, pairs: bool, fns: Val, readers: XaiStrSet, env: String, strict_p: bool) -> Option<String> {
    if ls.is_none() {
        None
    } else {
        let l = (if al_truthy(&(pairs)) { tail(head(ls)) } else { head(ls) });
        let e = if (stringp(l) && (string_find(l, "xclo", 0) >= 0)) {
            xav_sclo_err(l, fns, readers, env, strict_p)
        } else {
            None
        };
        if e.is_none() {
            xav_sclo_first_err(tail(ls), pairs, fns, readers, env, strict_p)
        } else if al_truthy(&(pairs)) {
            concat("@", head(head(ls)).to_string(), ": ", e)
        } else {
            concat(": ", e)
        }
    }
}

/// Environment roots `roots` (xav-env-ungrounded) plus every function of `refs` (`(fn . labels)` pairs, see
/// xav-sclo-first-err) that materializes a refused static closure record, mapped to its diagnostic suffix; a function
/// already rejected as a root keeps that diagnostic (xav-amir-verify-fn, xav-a64-verify-fns-loop report both after
/// the function's own body verifies).
pub fn xav_sclo_roots(refs: Vec<Val>, pairs: bool, fns: Val, readers: XaiStrSet, env: String, strict_p: bool, roots: Val) -> HashMap<Val, Val> {
    if refs.is_none() {
        roots
    } else {
        let fn_ = head(head(refs));
        let e = if roots.contains_key(fn_) {
            None
        } else {
            xav_sclo_first_err(tail(head(refs)), pairs, fns, readers, env, strict_p)
        };
        xav_sclo_roots(tail(refs), pairs, fns, readers, env, strict_p, (if e.is_none() { roots } else { map_put(roots, fn_, e) }))
    }
}

/// Module-wide Analysis 1 bounds check fused with the inter-procedural summaries of a dump whose shape and labels
/// passed (xav-amir-dump-pre; `llmaps` its local label maps, `bx` = `(fn-entries code-lbls strict-p)`): (values berr
/// fn-amasks fn-mv-min icache env-callers env-roots env-ext), berr nil or the first bounds error (then no summary is
/// used), `icache` each function's xav-index-fn result, reused by xav-amir-verify-fn instead of indexing the function
/// twice, `env-callers` (xav-amir-env-callers), `env-roots` the r10 readers with no verified producer
/// (xav-env-ungrounded, value t) plus the functions materializing a refused static closure record (xav-sclo-roots,
/// value its diagnostic), and `env-ext` each r10 reader's capture extent (xav-amir-env-extents).
pub fn xav_amir_compute_interproc(fents: Vec<Val>, llmaps: Vec<Val>, bx: Vec<Val>) -> (Option<String>, XaiStrIntMap, XaiStrIntMap, HashMap<Val, Val>, XaiStrSet, HashMap<Val, Val>, XaiStrIntMap) {
    let (berr, masks0, cfgs, mvmap, edges, icache, xrefs) = xav_amir_interproc_init(fents, llmaps, bx, xav_amir_arg_masks_seed(fents, HashMap::new()), None, HashMap::new(), None, HashMap::new(), None);
    if (!berr.is_none()) {
        (berr, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
    } else {
        let nf = xav_list_len(fents);
        let masks = if cfgs.is_none() {
            masks0
        } else {
            xav_amir_arg_masks_fix(cfgs, masks0, al_wrap((2 + al_wrap((16 * nf)))))
        };
        let readers = xav_amir_r10_readers(fents, masks, HashMap::new());
        (None, masks, if edges.is_none() {
            mvmap
        } else {
            xav_amir_mv_min_fix(edges, mvmap, al_wrap((2 + al_wrap((3 * nf)))))
        }, icache, xav_amir_env_callers(xrefs, masks, HashMap::new()), xav_sclo_roots(xav_amir_sclo_refs(xrefs, None), true, masks, readers, "r10", nth(2, bx), xav_env_ungrounded(xav_amir_env_adjl(fents, xav_amir_xrefs_map(xrefs, HashMap::new()), None), readers)), if (readers.len() == 0) {
            HashMap::new()
        } else {
            xav_amir_env_extents(fents, readers, icache, masks, HashMap::new())
        })
    }
}

/// `(fn . crefs)` pairs of the functions of `xrefs` (`(fn callees erefs crefs)`) that materialize static closure records.
// local
fn xav_amir_sclo_refs(xrefs: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if xrefs.is_none() {
        acc
    } else {
        let x = head(xrefs);
        xav_amir_sclo_refs(tail(xrefs), (if (nth(3, x)).is_none() { acc } else { cons(cons(nth(0, x), reverse(nth(3, x))), acc) }))
    }
}

/// Capture extent no allocation satisfies (an environment read at an unknown offset, or escaping): fail closed.
pub fn xav_env_unbounded() -> i64 {
    1073741824
}

/// Byte offset of an environment-derived pointer whose offset is unknown (xav-env-acc-ext makes any access unbounded).
// local
fn xav_env_unk() -> i64 {
    1099511627776
}

/// Extent `ext` widened by an access of `w` bytes at byte offset `a` from the tagged environment pointer: the head
/// `[env - 4, env + 36)` holds no captured slot and slot k covers `[env + 36 + 8k, env + 44 + 8k)`; an access below the
/// head or at an unknown or huge offset is unbounded.
// local
fn xav_env_acc_ext(ext: i64, a: i64, w: i64) -> i64 {
    if ((a < -4) || (a >= 1000000000)) {
        xav_env_unbounded()
    } else if (al_wrap((a + w)) <= 36) {
        ext
    } else {
        let k = (al_wrap((al_wrap((a + w)) + -29)) >> 3);
        if (k > ext) {
            k
        } else {
            ext
        }
    }
}

/// Environment byte offset of GPR `r` in extent state `s` (`(vec mask offsets)` over x0..x30 / rax..r15), or nil.
// local
fn xav_env_off(s: Vec<Val>, r: Val) -> Val {
    if (al_truthy(&(fixnump(r))) && (r >= 0) && (r < 31) && (!((al_at(s, 0) & xav_bit(r)) == 0))) {
        (al_at(s, 1)).get(r)
    } else {
        None
    }
}

/// Extent state `s` with GPR `r` holding an environment pointer at offset `o` (none when `o` is nil); `s` itself when
/// nothing changes, so a join that adds nothing is recognized by identity (xav-env-prop).
// local
fn xav_env_put(s: Vec<Val>, r: i64, o: Val) -> Vec<Val> {
    let b = xav_bit(r);
    if (!o.is_none()) {
        if (xav_env_off(s, r) == o) {
            s
        } else {
            vec![(al_at(s, 0) | b), map_put(al_at(s, 1), r, o)]
        }
    } else if ((al_at(s, 0) & b) == 0) {
        s
    } else {
        vec![(al_at(s, 0) & (b ^ -1)), map_del(al_at(s, 1), r)]
    }
}

/// Extent state `s` with no environment pointer left in the GPRs of mask `k`.
// local
fn xav_env_kill(s: Vec<Val>, k: i64) -> Vec<Val> {
    let hit = (al_at(s, 0) & k);
    if (hit == 0) {
        s
    } else {
        vec![(al_at(s, 0) & (hit ^ -1)), xav_a64_del_mask_loop(al_at(s, 1), hit, 0)]
    }
}

/// Extent state `s` with every GPR of mask `m` (from bit `r` up) holding an environment pointer of unknown offset.
// local
fn xav_env_unk_mask(s: Vec<Val>, m: i64, r: i64) -> Vec<Val> {
    if ((m == 0) || (r >= 31)) {
        s
    } else if ((m & 1) == 0) {
        xav_env_unk_mask(s, (m >> 1), al_wrap((r + 1)))
    } else {
        xav_env_unk_mask(xav_env_put(s, r, xav_env_unk()), (m >> 1), al_wrap((r + 1)))
    }
}

/// Environment offset `o` (nil: none) shifted by the immediate `k`: unknown once it leaves [-10^9, 10^9] (an access there
/// is unbounded anyway, xav-env-acc-ext) or `k` is no fixnum, so no chain of shifts walks an unknown offset back.
// local
fn xav_env_shift(o: Val, k: Val) -> Val {
    if o.is_none() {
        None
    } else if (!(al_truthy(&(fixnump(k))) && (k < 1000000000) && (k > -1000000000))) {
        xav_env_unk()
    } else {
        let r = al_wrap((o + k));
        if ((r > 1000000000) || (r < -1000000000)) {
            xav_env_unk()
        } else {
            r
        }
    }
}

/// Join of two environment offsets (a CFG merge or a conditional move): one side's when the other holds none, else
/// the common offset or unknown.
// local
fn xav_env_join_off(a: Val, b: Val) -> Val {
    if a.is_none() {
        b
    } else if b.is_none() {
        a
    } else if (a == b) {
        a
    } else {
        xav_env_unk()
    }
}

/// Extent state `a` joined with `b` from GPR `r` up (xav-env-join-off per register of `b`); `a` itself when it already
/// covers `b`.
// local
fn xav_env_join(a: Vec<Val>, b: Vec<Val>, r: i64) -> Vec<Val> {
    if ((r >= 31) || ((al_at(b, 0) >> (r & 63)) == 0)) {
        a
    } else if ((al_at(b, 0) & xav_bit(r)) == 0) {
        xav_env_join(a, b, al_wrap((r + 1)))
    } else {
        xav_env_join(xav_env_put(a, r, xav_env_join_off(xav_env_off(a, r), xav_env_off(b, r))), b, al_wrap((r + 1)))
    }
}

/// Merge the post-block state `s` into the in-states `ins-m` of successors `succs`, pushing each that grew onto `wl`.
// local
fn xav_env_prop(succs: Vec<Val>, s: Vec<Val>, ins_m: HashMap<Val, Val>, wl: Vec<Val>) -> (HashMap<Val, Val>, Vec<Val>) {
    if succs.is_none() {
        (ins_m, wl)
    } else {
        let sb = head(succs);
        let old = al_map_get_or(ins_m, sb, None);
        let j = (if old.is_none() { s } else { xav_env_join(old, s, 0) });
        if al_eq(j, old) {
            xav_env_prop(tail(succs), s, ins_m, wl)
        } else {
            xav_env_prop(tail(succs), s, map_put(ins_m, sb, j), cons(sb, wl))
        }
    }
}

/// Extent step of a call (9 call / 59 call-r at `imap[i]`) from `s` (`masks` the live-on-entry masks of the dump's
/// functions): the caller-saved GPRs lose their environment pointers, and one passed in a register the callee reads (a
/// runtime routine's arguments, xav-amir-rt-use-mask; a user function's live-on-entry mask; a closure call's arguments,
/// xav-amir-clo-arity-mask, all six unless an arity guard proves fewer; never r10, whose closure environment only the
/// reader itself reads) may come back in the result registers rax, rcx, rdx and r8 at an unknown offset. A call
/// through an environment pointer is unbounded.
// local
fn xav_env_x_call(ins: Vec<Val>, s: Vec<Val>, ext: i64, masks: XaiStrIntMap, imap: XaiInstVec, i: i64) -> (Vec<Val>, i64) {
    let tgt = (if (head(ins) == 9) { xav_i1(ins) } else { None });
    let use_ = (if (!stringp(tgt)) { if al_truthy(&(fixnump(xav_i1(ins)))) {
        xav_amir_clo_arity_mask(imap, al_wrap((i - 1)), xav_i1(ins))
    } else {
        966
    } } else { (if al_truthy(&(string_eq_at(tgt, 0, "rt_"))) { xav_amir_rt_use_mask(tgt) } else { (al_map_get_or(masks, tgt, 3015) & 3015) }) });
    if (tgt == "rt_x64_wr_slow") {
        if (!((xav_env_off(s, 10)).is_none())) {
            (s, xav_env_unbounded())
        } else {
            (xav_env_kill(s, 3072), ext)
        }
    } else if ((head(ins) == 59) && (!((xav_env_off(s, xav_i1(ins))).is_none()))) {
        (s, xav_env_unbounded())
    } else if ((al_at(s, 0) & use_) == 0) {
        (xav_env_kill(s, 4039), ext)
    } else {
        (xav_env_unk_mask(xav_env_kill(s, 4039), 263, 0), ext)
    }
}

/// Environment registers written by non-memory instruction `ins` that reads one: `mov` copies the source's offset,
/// `lea d, [b + k]` and `add` / `sub d, imm` shift it, `cmov` joins both sides, and any other write (ALU, setcc,
/// partial or implicit, over the fail-closed write superset) may hold an environment-derived word of unknown offset.
// local
fn xav_env_x_def(ins: Vec<Val>, op: i64, s: Vec<Val>) -> Vec<Val> {
    match op {
        1 => {
            xav_env_put(s, xav_i1(ins), xav_env_off(s, xav_i2(ins)))
        }
        14 => {
            xav_env_put(s, xav_i1(ins), xav_env_shift(xav_env_off(s, xav_i2(ins)), xav_i3(ins)))
        }
        11 => {
            xav_env_put(s, xav_i1(ins), xav_env_shift(xav_env_off(s, xav_i1(ins)), xav_i2(ins)))
        }
        12 => {
            xav_env_put(s, xav_i1(ins), xav_env_shift(xav_env_off(s, xav_i1(ins)), (if al_truthy(&(fixnump(xav_i2(ins)))) { al_wrap((0 - xav_i2(ins))) } else { None })))
        }
        76 => {
            xav_env_put(s, xav_i2(ins), xav_env_join_off(xav_env_off(s, xav_i2(ins)), xav_env_off(s, xav_i3(ins))))
        }
        _ => {
            xav_env_unk_mask(s, xav_gpr_write_superset(ins), 0)
        }
    }
}

/// GPR mask of the value operand x86-64 store `ins` (opcode `op`, xav-amir-mem-info kinds 3 and 4) writes to memory:
/// the source of a qword, partial, exchange or add store, rax too for cmpxchg, so a store of the base register itself
/// (`mov [r10 + 36], r10`) still stores that value.
// local
fn xav_env_x_store_src(ins: Vec<Val>, op: i64) -> i64 {
    let src = (if al_truthy(&(fixnump(xav_i3(ins)))) { xav_bit(xav_i3(ins)) } else { 0 });
    match op {
        3 | 39 | 136 | 144 | 72 | 73 => {
            src
        }
        74 => {
            (1 | src)
        }
        _ => {
            0
        }
    }
}

/// xav-env-x-step for an instruction reading an environment register (GPR read mask `rm`, write mask `wm`, XMM write
/// mask `xw`): an access through one widens the extent (indexed: unbounded), an environment value stored (its own
/// base register included, xav-env-x-store-src), pushed, copied block-wise or moved into a vector register is
/// unbounded, a memory access defines its destinations with loaded words, and any other instruction derives its writes
/// (xav-env-x-def).
// local
fn xav_env_x_read(ins: Vec<Val>, op: i64, s: Vec<Val>, ext: i64, rm: i64, wm: i64, xw: i64) -> (Vec<Val>, i64) {
    let (mk, base, disp, w) = xav_amir_mem_info(ins);
    let bd = (if (mk >= 1) { (if (mk <= 5) { fixnump(base) } else { None }) } else { None });
    let bo = (if al_truthy(&(bd)) { xav_env_off(s, base) } else { None });
    let vt = (al_at(s, 0) & ((rm & ((if al_truthy(&(bd)) { xav_bit(base) } else { 0 }) ^ -1)) | (if ((mk == 3) || (mk == 4)) { xav_env_x_store_src(ins, op) } else { 0 })));
    let ext1 = (if ((mk == 6) || (mk == 7)) { xav_env_unbounded() } else { (if bo.is_none() { ext } else { xav_env_acc_ext(ext, xav_env_shift(bo, disp), w) }) });
    if ((!(vt == 0)) &&
        ((mk == 3) ||
            (mk == 4) ||
            (mk == 5) ||
            (op == 17) ||
            (op == 18) ||
            (op == 71) ||
            (op == 54) ||
            (op == 55) ||
            (op == 243) ||
            (op == 244) ||
            (!(xw == 0)))) {
        (s, xav_env_unbounded())
    } else if (mk >= 1) {
        (xav_env_kill(s, wm), ext1)
    } else {
        (xav_env_x_def(ins, op, s), ext1)
    }
}

/// Extent step of x86-64 instruction `ins` = `imap[i]` from state `s` with extent `ext`: (values state extent).
// local
fn xav_env_x_step(ins: Vec<Val>, s: Vec<Val>, ext: i64, masks: XaiStrIntMap, imap: XaiInstVec, i: i64) -> (Vec<Val>, i64) {
    let op = head(ins);
    if ((op == 9) || (op == 59)) {
        xav_env_x_call(ins, s, ext, masks, imap, i)
    } else if (((op == 7) || (op == 8)) && (xav_i1(ins) == "rt_x64_wr_slow")) {
        (s, xav_env_unbounded())
    } else if (op == 53) {
        if ((al_at(s, 0) & 1989) == 0) {
            (xav_env_kill(s, 2051), ext)
        } else {
            (s, xav_env_unbounded())
        }
    } else {
        let (rm, wm, _xr, xw) = xav_amir_rw_masks(ins);
        if ((al_at(s, 0) & rm) == 0) {
            (xav_env_kill(s, wm), ext)
        } else {
            xav_env_x_read(ins, op, s, ext, rm, wm, xw)
        }
    }
}

/// xav-env-x-step over the instructions `imap[i..e)` of one block; a state without environment pointers stays so.
// local
fn xav_env_x_blk(imap: XaiInstVec, i: i64, e: i64, s: Vec<Val>, ext: i64, masks: XaiStrIntMap) -> (Vec<Val>, i64) {
    if ((i >= e) || (al_at(s, 0) == 0) || (ext >= xav_env_unbounded())) {
        (s, ext)
    } else {
        let (s2, e2) = xav_env_x_step(al_at(imap, i), s, ext, masks, imap, i);
        xav_env_x_blk(imap, al_wrap((i + 1)), e, s2, e2, masks)
    }
}

/// Worklist of the x86-64 capture extent over the blocks of `cx` = `(vec imap bmap nb l2b llist fn-name has-jtbl
/// jtbl-map masks)` (in-states `ins-m`): the extent, unbounded when a reached block's successors are unresolved or `steps`
/// runs out.
// local
fn xav_env_x_wl(wl: Vec<Val>, ins_m: HashMap<Val, Val>, ext: i64, cx: Vec<Val>, steps: i64) -> i64 {
    if wl.is_none() {
        ext
    } else if ((steps <= 0) || (ext >= xav_env_unbounded())) {
        xav_env_unbounded()
    } else {
        let b = head(wl);
        let br = al_at(al_at(cx, 1), b);
        let (s2, e2) = xav_env_x_blk(al_at(cx, 0), head(br), tail(br), ins_m.get(b), ext, al_at(cx, 8));
        if (al_at(s2, 0) == 0) {
            xav_env_x_wl(tail(wl), ins_m, e2, cx, al_wrap((steps - 1)))
        } else {
            let (succs, _ij, err, _dt) = xav_amir_block_succs(
    b,
    al_at(cx, 2),
    al_at(cx, 1),
    al_at(cx, 0),
    al_at(cx, 4),
    al_at(cx, 3),
    al_at(cx, 5),
    al_at(cx, 6),
    al_at(cx, 7)
);
            if (!err.is_none()) {
                xav_env_unbounded()
            } else {
                let (m2, wl2) = xav_env_prop(succs, s2, ins_m, tail(wl));
                xav_env_x_wl(wl2, m2, e2, cx, al_wrap((steps - 1)))
            }
        }
    }
}

/// Capture extent of the x86-64 r10 reader `fe` (its xav-index-fn result `idx-res`, `masks` the dump's live-on-entry
/// masks): r10 holds the environment at offset 0 on entry.
// local
fn xav_amir_env_extent(fe: Val, idx_res: Val, masks: XaiStrIntMap) -> i64 {
    let fn_name = (nth(0, fe)).to_string();
    let nb = nth(3, idx_res);
    let l2b = nth(4, idx_res);
    let has_jtbl = (xav_list_len(fe) == 6);
    let jmap = if al_truthy(&(has_jtbl)) {
        {
            let (jok, _je, jm, _cl) = xav_amir_build_jtbl_map(nth(5, fe), l2b, fn_name, HashMap::new(), HashMap::new());
            if al_truthy(&(jok)) {
                jm
            } else {
                HashMap::new()
            }
        }
    } else {
        HashMap::new()
    };
    if (nb <= 0) {
        xav_env_unbounded()
    } else {
        xav_env_x_wl(vec![0], map_put(HashMap::new(), 0, vec![xav_bit(10), map_put(HashMap::new(), 10, 0)]), 0, vec![nth(1, idx_res), nth(2, idx_res), nb, l2b, nth(5, idx_res), fn_name, has_jtbl, jmap, masks], al_wrap((64 + al_wrap((40 * nb)))))
    }
}

/// Capture extents of the r10 readers `readers` among the function entries `fents` (their xav-index-fn results in
/// `icache`, `masks` the live-on-entry masks), folded into `acc`: rt-tbls slot 12, read by xav-amir-alloc-clo-err.
// local
fn xav_amir_env_extents(fents: Vec<Val>, readers: XaiStrSet, icache: HashMap<Val, Val>, masks: XaiStrIntMap, acc: XaiStrIntMap) -> XaiStrIntMap {
    if (!pairp(fents)) {
        acc
    } else {
        let fn_ = (if pairp(head(fents)) { (nth(0, head(fents))).to_string() } else { "" });
        xav_amir_env_extents(tail(fents), readers, icache, masks, if (readers.contains_key(fn_) && icache.contains_key(fn_)) {
            map_put(acc, fn_, xav_amir_env_extent(head(fents), icache.get(fn_), masks))
        } else {
            acc
        })
    }
}

/// AArch64 memory operand of `ins` for the capture extent: (values base off width wb), `base` -1 when no GPR addresses
/// memory, `width` -1 for a register-offset, acquire / release, exclusive or atomic access (unbounded through an
/// environment pointer) and `wb` the base writeback of `ldp-post` / `stp-pre` (else 0).
// local
fn xav_env_a_mem(ins: Vec<Val>) -> (i64, i64, i64, i64) {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldur-q") {
        (xav_i2(ins), xav_i3(ins), xav_a64_load_width(op), 0)
    } else if __xar_case_k == sym("ldp-off") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("ldp-q-off") {
        (xav_i3(ins), xav_a64_load_off(ins), xav_a64_load_width(op), 0)
    } else if __xar_case_k == sym("ldp-post") {
        (xav_i3(ins), 0, 16, al_wrap((8 * xav_i4(ins))))
    } else if __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") || __xar_case_k == sym("ldar-x") || __xar_case_k == sym("ldar-w") || __xar_case_k == sym("ldar-h") || __xar_case_k == sym("ldar-b") || __xar_case_k == sym("ldaxr-x") || __xar_case_k == sym("ldaxr-w") || __xar_case_k == sym("ldaxr-h") || __xar_case_k == sym("ldaxr-b") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("stlr-b") {
        (xav_i2(ins), 0, -1, 0)
    } else if __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("stlxr-b") || __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") || __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") {
        (xav_i3(ins), 0, -1, 0)
    } else {
        let (is_st, base, lo, hi) = xav_a64_store_span(ins);
        if al_truthy(&(is_st)) {
            (base, lo, al_wrap((hi - lo)), (if al_eq(op, sym("stp-pre")) { lo } else { 0 }))
        } else {
            (-1, 0, 0, 0)
        }
    }
}

/// AArch64 argument registers x0..x7 a direct call to `tgt` may read: the arguments of a runtime routine (its SysV
/// mask, xav-amir-rt-use-mask, mapped to x0..x5; a rax or r11 operand stands for all eight), else all eight.
// local
fn xav_env_a_use_mask(tgt: Val) -> i64 {
    if (!(stringp(tgt) && al_truthy(&(string_eq_at(tgt, 0, "rt_"))))) {
        255
    } else if (tgt == "rt_tail_guard_chk") {
        1
    } else {
        let m = xav_amir_rt_use_mask(tgt);
        if (!((m & 2049) == 0)) {
            255
        } else {
            (((if ((m & 128) == 0) { 0 } else { 1 }) | (if ((m & 64) == 0) { 0 } else { 2 })) | (((if ((m & 4) == 0) { 0 } else { 4 }) | (if ((m & 2) == 0) { 0 } else { 8 })) | ((if ((m & 256) == 0) { 0 } else { 16 }) | (if ((m & 512) == 0) { 0 } else { 32 }))))
        }
    }
}

/// Argument registers x0..x(K-1) of the closure call through `r` (code word phase `code`) before `imap[i + 1]`, the
/// analog of xav-amir-clo-arity-mask: `r` last written by the code-word load `ldur-x r c 4`, then `c` (followed through
/// `mov-rr` copies) past the arity guard `ldur-x t c 12; cmp-i t K; bcond ne` (K 0..8) or the zero-arity guard
/// `ldur-x t c 12; cbnz t` proves K arguments; a label, call, other write or the scan limit `rem` first leaves all
/// eight (255).
pub fn xav_env_a_clo_use(imap: Vec<Val>, i: i64, rem: i64, r: i64, code: bool) -> i64 {
    if ((i < 0) || (rem < 0)) {
        255
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        if (al_eq(op, sym("lbl")) || al_eq(op, sym("bl")) || al_eq(op, sym("blr"))) {
            255
        } else if ((!al_truthy(&(code))) && al_eq(op, sym("bcond")) && (xav_i1(ins) == "ne") && (i >= 2)) {
            let cmp = al_at(imap, al_wrap((i - 1)));
            let ld = al_at(imap, al_wrap((i - 2)));
            if (al_eq(head(cmp), sym("cmp-i")) &&
                al_eq(head(ld), sym("ldur-x")) &&
                (xav_i1(cmp) == xav_i1(ld)) &&
                (xav_i2(ld) == r) &&
                (xav_i3(ld) == 12) &&
                (!(xav_i1(ld) == r)) &&
                al_truthy(&(fixnump(xav_i2(cmp)))) &&
                (xav_i2(cmp) >= 0) &&
                (xav_i2(cmp) <= 8)) {
                al_wrap((xav_bit(xav_i2(cmp)) - 1))
            } else {
                xav_env_a_clo_use(imap, al_wrap((i - 1)), al_wrap((rem - 1)), r, code)
            }
        } else if ((!al_truthy(&(code))) &&
            al_eq(op, sym("cbnz")) &&
            (i >= 1) &&
            al_truthy(&({
                let ld = al_at(imap, al_wrap((i - 1)));
                (
                    al_eq(head(ld), sym("ldur-x")) &&
                    (
                        (xav_i1(ld) == xav_i1(ins)) &&
                        ((xav_i2(ld) == r) && ((xav_i3(ld) == 12) && (!(xav_i1(ld) == r))))
                    )
                )
            }))) {
            0
        } else if ((xav_a64_gpr_write_mask(ins) & xav_bit(r)) == 0) {
            xav_env_a_clo_use(imap, al_wrap((i - 1)), al_wrap((rem - 1)), r, code)
        } else if (al_truthy(&(code)) &&
            al_eq(op, sym("ldur-x")) &&
            (xav_i1(ins) == r) &&
            (xav_i3(ins) == 4) &&
            al_truthy(&(fixnump(xav_i2(ins)))) &&
            (xav_i2(ins) < 31) &&
            (!(xav_i2(ins) == r))) {
            xav_env_a_clo_use(imap, al_wrap((i - 1)), al_wrap((rem - 1)), xav_i2(ins), None)
        } else if ((!al_truthy(&(code))) &&
            al_eq(op, sym("mov-rr")) &&
            (xav_i1(ins) == r) &&
            al_truthy(&(fixnump(xav_i2(ins)))) &&
            (xav_i2(ins) < 31)) {
            xav_env_a_clo_use(imap, al_wrap((i - 1)), al_wrap((rem - 1)), xav_i2(ins), None)
        } else {
            255
        }
    }
}

/// AArch64 analog of xav-env-x-call for `bl` / `blr` at `imap[i]`: the call clobbers its write mask, an environment
/// pointer in an argument register the callee may read (a runtime routine's arguments, a closure call's guarded arity,
/// else all eight; never x9) comes back in x0..x7 at an unknown offset, and a `blr` through one is unbounded.
// local
fn xav_env_a_call(ins: Vec<Val>, s: Vec<Val>, ext: i64, imap: Vec<Val>, i: i64) -> (Vec<Val>, i64) {
    let use_ = (if al_eq(head(ins), sym("bl")) { xav_env_a_use_mask(xav_i1(ins)) } else { (if al_truthy(&(fixnump(xav_i1(ins)))) { xav_env_a_clo_use(imap, al_wrap((i - 1)), 32, xav_i1(ins), true) } else { 255 }) });
    let k = xav_env_kill(s, xav_a64_gpr_write_mask(ins));
    if (al_eq(head(ins), sym("blr")) && (!((xav_env_off(s, xav_i1(ins))).is_none()))) {
        (s, xav_env_unbounded())
    } else if ((al_at(s, 0) & use_) == 0) {
        (k, ext)
    } else {
        (xav_env_unk_mask(k, 255, 0), ext)
    }
}

/// Environment registers written by AArch64 instruction `ins` that reads one as a value and accesses no memory:
/// `mov-rr` copies, `add` / `sub` immediates shift (x31 is sp, never an environment pointer), `csel` joins both
/// sources, and any other write may hold an environment-derived word of unknown offset.
// local
fn xav_env_a_def(ins: Vec<Val>, s: Vec<Val>) -> Vec<Val> {
    let op = head(ins);
    let d = xav_i1(ins);
    if (!(al_truthy(&(fixnump(d))) && (d >= 0) && (d < 31))) {
        xav_env_unk_mask(s, xav_a64_gpr_write_mask(ins), 0)
    } else if al_eq(op, sym("mov-rr")) {
        xav_env_put(s, d, xav_env_off(s, xav_i2(ins)))
    } else if (al_eq(op, sym("add-i")) ||
        al_eq(op, sym("sub-i")) ||
        al_eq(op, sym("add-i12")) ||
        al_eq(op, sym("sub-i12"))) {
        let k = xav_i3(ins);
        let mag = if (al_truthy(&(fixnump(k))) && (al_eq(op, sym("add-i12")) || al_eq(op, sym("sub-i12")))) {
            al_wrap((k * 4096))
        } else {
            k
        };
        xav_env_put(s, d, xav_env_shift(xav_env_off(s, xav_i2(ins)), (if (!al_truthy(&(fixnump(mag)))) { None } else { (if (al_eq(op, sym("add-i")) || al_eq(op, sym("add-i12"))) { mag } else { al_wrap((0 - mag)) }) })))
    } else if al_eq(op, sym("csel")) {
        xav_env_put(s, d, xav_env_join_off(xav_env_off(s, xav_i2(ins)), xav_env_off(s, xav_i3(ins))))
    } else {
        xav_env_unk_mask(s, xav_a64_gpr_write_mask(ins), 0)
    }
}

/// Extent step of AArch64 instruction `ins` = `imap[i]` from state `s` (xav-env-x-step's analog): an access through an
/// environment pointer widens the extent (register-offset, ordered or atomic ones: unbounded), one stored, moved to a
/// global or into an FP/SIMD register is unbounded, a memory access defines its destinations with loaded words (a
/// writeback base keeps its pointer, shifted), and a value read defines through xav-env-a-def.
// local
fn xav_env_a_step(ins: Vec<Val>, s: Vec<Val>, ext: i64, imap: Vec<Val>, i: i64) -> (Vec<Val>, i64) {
    let op = head(ins);
    if (al_eq(op, sym("bl")) || al_eq(op, sym("blr"))) {
        xav_env_a_call(ins, s, ext, imap, i)
    } else {
        let (base, off, w, wb) = xav_env_a_mem(ins);
        let tv = (al_at(s, 0) & xav_a64_gpr_val_read_mask(ins));
        let bo = xav_env_off(s, base);
        let ti = xav_env_off(s, xav_a64_dyn_index(ins));
        if ((tv == 0) && bo.is_none() && ti.is_none()) {
            (xav_env_kill(s, xav_a64_gpr_write_mask(ins)), ext)
        } else if ((w < 0) || (!ti.is_none())) {
            (s, xav_env_unbounded())
        } else if ((!(tv == 0)) &&
            ((base >= 0) ||
                al_eq(op, sym("adr-str-x")) ||
                al_eq(op, sym("fmov-dx")) ||
                al_eq(op, sym("fmov-sx")) ||
                al_eq(op, sym("scvtf-dx")) ||
                al_eq(op, sym("v-dup-gpr")))) {
            (s, xav_env_unbounded())
        } else if (base >= 0) {
            let k = xav_env_kill(s, xav_a64_gpr_write_mask(ins));
            (if ((wb == 0) || bo.is_none() || (base == 31)) {
                k
            } else {
                xav_env_put(k, base, xav_env_shift(bo, wb))
            }, (if bo.is_none() { ext } else { xav_env_acc_ext(ext, xav_env_shift(bo, off), w) }))
        } else {
            (xav_env_a_def(ins, s), ext)
        }
    }
}

/// xav-env-a-step over `imap[i..e)` of one AArch64 block (a state without environment pointers stays so).
// local
fn xav_env_a_blk(imap: Vec<Val>, i: i64, e: i64, s: Vec<Val>, ext: i64) -> (Vec<Val>, i64) {
    if ((i >= e) || (al_at(s, 0) == 0) || (ext >= xav_env_unbounded())) {
        (s, ext)
    } else {
        let (s2, e2) = xav_env_a_step(al_at(imap, i), s, ext, imap, i);
        xav_env_a_blk(imap, al_wrap((i + 1)), e, s2, e2)
    }
}

/// Worklist of the AArch64 capture extent over liveness CFG `cfg` (xav-a64-x9-cfg; its successors xav-a64-x9-succs,
/// every address-taken handler block included, so a handler sees what any block may hold).
// local
fn xav_env_a_wl(wl: Vec<Val>, ins_m: HashMap<Val, Val>, ext: i64, cfg: Vec<Val>, steps: i64) -> i64 {
    if wl.is_none() {
        ext
    } else if ((steps <= 0) || (ext >= xav_env_unbounded())) {
        xav_env_unbounded()
    } else {
        let b = head(wl);
        let imap = nth(0, cfg);
        let bmap = nth(1, cfg);
        let br = al_at(bmap, b);
        let (s2, e2) = xav_env_a_blk(imap, head(br), tail(br), ins_m.get(b), ext);
        if (al_at(s2, 0) == 0) {
            xav_env_a_wl(tail(wl), ins_m, e2, cfg, al_wrap((steps - 1)))
        } else {
            let (m2, wl2) = xav_env_prop(xav_a64_x9_succs(imap, bmap, b, nth(2, cfg), nth(3, cfg), nth(4, cfg), nth(5, cfg)), s2, ins_m, tail(wl));
            xav_env_a_wl(wl2, m2, e2, cfg, al_wrap((steps - 1)))
        }
    }
}

/// Capture extents of the x9 readers of `cfgs` (`(name . cfg)` pairs; `env` marks the readers, xav-a64-env-fn-p),
/// folded into `acc`: x9 holds the environment at offset 0 on entry.
pub fn xav_a64_env_extents(cfgs: Vec<Val>, env: XaiStrSet, acc: XaiStrIntMap) -> XaiStrIntMap {
    if cfgs.is_none() {
        acc
    } else {
        let nm = head(head(cfgs));
        let cfg = tail(head(cfgs));
        xav_a64_env_extents(tail(cfgs), env, if (pairp(cfg) && al_truthy(&(xav_a64_env_fn_p(nm, env))) && (nth(2, cfg) > 0)) {
            map_put(acc, nm, xav_env_a_wl(vec![0], map_put(HashMap::new(), 0, vec![xav_bit(9), map_put(HashMap::new(), 9, 0)]), 0, cfg, al_wrap((64 + al_wrap((40 * nth(2, cfg)))))))
        } else {
            acc
        })
    }
}

/// The value the last same-block write of GPR `r` before `imap[i]` gave it (scanning back at most `rem` instructions,
/// following `mov-rr` copies): the label of an `adr-lbl` (`want-lbl`) or the constant of a `movz`, else nil (a label,
/// branch, call, any other write or the limit first).
pub fn xav_a64_blk_reg_src(imap: Vec<Val>, i: i64, r: i64, rem: i64, want_lbl: bool) -> Val {
    if ((i < 0) || (rem < 0)) {
        None
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        if (al_eq(op, sym("lbl")) ||
            al_eq(op, sym("bl")) ||
            al_eq(op, sym("blr")) ||
            al_truthy(&(xav_a64_term_op_p(op)))) {
            None
        } else if ((xav_a64_gpr_write_mask(ins) & xav_bit(r)) == 0) {
            xav_a64_blk_reg_src(imap, al_wrap((i - 1)), r, al_wrap((rem - 1)), want_lbl)
        } else if (al_eq(op, sym("mov-rr")) && al_truthy(&(fixnump(xav_i2(ins)))) && (xav_i2(ins) < 31)) {
            xav_a64_blk_reg_src(imap, al_wrap((i - 1)), xav_i2(ins), al_wrap((rem - 1)), want_lbl)
        } else if (al_truthy(&(want_lbl)) && al_eq(op, sym("adr-lbl")) && stringp(xav_i2(ins))) {
            xav_i2(ins)
        } else if ((!al_truthy(&(want_lbl))) &&
            al_eq(op, sym("movz")) &&
            al_truthy(&(fixnump(xav_i2(ins)))) &&
            al_truthy(&(fixnump(xav_i3(ins))))) {
            al_wrap((xav_i2(ins) << (al_wrap((16 * xav_i3(ins))) & 63)))
        } else {
            None
        }
    }
}

/// GPR mask (x0..x30) of the registers AArch64 `ins` reads: its value operands plus its memory base and index.
// local
fn xav_a64_arg_read_mask(ins: Vec<Val>) -> i64 {
    let (base, _o, _w, _wb) = xav_env_a_mem(ins);
    let di = xav_a64_dyn_index(ins);
    (xav_a64_gpr_val_read_mask(ins) | ((if ((base >= 0) && (base < 31)) { xav_bit(base) } else { 0 }) | (if ((di >= 0) && (di < 31)) { xav_bit(di) } else { 0 })))
}

/// True when `imap[i..i+13)` (inside `[i, e)`) is the exact AArch64 `h.catch-ret` save/restore bracket around
/// `rt_arena_unwind_to` (`stp-pre` x0..x7 + x9/x30, `ldr-x 0 9 8; mov-rr 1 9; bl rt_arena_unwind_to`, `ldp-post` back),
/// which preserves `x0..x7` identically without consuming dead argument lanes.
pub fn xav_a64_arena_uw_bracket_p(imap: Vec<Val>, i: i64, e: i64) -> bool {
    (
        (al_wrap((i + 13)) <= e) &&
        (
            (al_at(imap, i) == vec![sym("stp-pre"), 0, 1, 31, -2]) &&
            (
                (al_at(imap, al_wrap((i + 1))) == vec![sym("stp-pre"), 2, 3, 31, -2]) &&
                (
                    (al_at(imap, al_wrap((i + 2))) == vec![sym("stp-pre"), 4, 5, 31, -2]) &&
                    (
                        (al_at(imap, al_wrap((i + 3))) == vec![sym("stp-pre"), 6, 7, 31, -2]) &&
                        (
                            (al_at(imap, al_wrap((i + 4))) == vec![sym("stp-pre"), 9, 30, 31, -2]) &&
                            (
                                (al_at(imap, al_wrap((i + 5))) == vec![sym("ldr-x"), 0, 9, 8]) &&
                                (
                                    (al_at(imap, al_wrap((i + 6))) == vec![sym("mov-rr"), 1, 9]) &&
                                    (
                                        (al_at(imap, al_wrap((i + 7))) == vec![sym("bl"), "rt_arena_unwind_to"]) &&
                                        (
                                            (al_at(imap, al_wrap((i + 8))) == vec![sym("ldp-post"), 9, 30, 31, 2]) &&
                                            (
                                                (al_at(imap, al_wrap((i + 9))) == vec![sym("ldp-post"), 6, 7, 31, 2]) &&
                                                (
                                                    (al_at(imap, al_wrap((i + 10))) == vec![sym("ldp-post"), 4, 5, 31, 2]) &&
                                                    (
                                                        (al_at(imap, al_wrap((i + 11))) == vec![sym("ldp-post"), 2, 3, 31, 2]) &&
                                                        (al_at(imap, al_wrap((i + 12))) == vec![sym("ldp-post"), 0, 1, 31, 2])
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

/// True when `imap[s..i)` contains a multi-value count store `[x28 + 216]` (whose delivered lanes `x1..x(K-1)` were
/// already recorded by `xav-a64-arg-xfer-use`).
// local
fn xav_a64_blk_has_mv_cnt_store_p(imap: Vec<Val>, s: i64, i: i64) -> bool {
    if (s >= i) {
        None
    } else {
        let ins = al_at(imap, s);
        if (pairp(ins) &&
            (al_eq(head(ins), sym("str-x")) || al_eq(head(ins), sym("stur-x"))) &&
            (xav_i2(ins) == 28) &&
            (xav_i3(ins) == 216)) {
            true
        } else {
            xav_a64_blk_has_mv_cnt_store_p(imap, al_wrap((s + 1)), i)
        }
    }
}

/// Argument registers (x0..x7 mask) the transfer `ins` = `imap[i]` of the block starting at `s` passes beyond its value
/// operands to a non-user target: a runtime routine's arguments (rt_tail_guard: the arity guard of the code word in
/// x10), a closure call or tail its guarded arity (a verified jump-table `br` none; an inline catch unwind tail `x0`
/// once `[x28 + 216]` was stored in the block, else all eight), `ret` x0, a multi-value count store [x28 + 216] of an
/// adjacent `movz` count K x1..x(K-1) (else x1..x7); 0 for anything else.
// local
fn xav_a64_arg_xfer_use(imap: Vec<Val>, s: i64, i: i64, ins: Vec<Val>, op: Val, tgt: Val, rt: bool) -> i64 {
    if (al_truthy(&(rt)) && (tgt == "rt_tail_guard")) {
        xav_env_a_clo_use(imap, al_wrap((i - 1)), 32, 10, true)
    } else if al_truthy(&(rt)) {
        xav_env_a_use_mask(tgt)
    } else if al_eq(op, sym("blr")) {
        if al_truthy(&(fixnump(xav_i1(ins)))) {
            xav_env_a_clo_use(imap, al_wrap((i - 1)), 32, xav_i1(ins), true)
        } else {
            255
        }
    } else if al_eq(op, sym("br")) {
        let (jt, _l, _r) = xav_a64_match_jtbl_br(imap, s, i, xav_i1(ins));
        if al_truthy(&(jt)) {
            0
        } else if (xav_a64_catch_unwind_len(imap, s, al_wrap((i + 1))) > 0) {
            if al_truthy(&(xav_a64_blk_has_mv_cnt_store_p(imap, s, i))) {
                1
            } else {
                255
            }
        } else if al_truthy(&(fixnump(xav_i1(ins)))) {
            xav_env_a_clo_use(imap, al_wrap((i - 1)), 32, xav_i1(ins), true)
        } else {
            255
        }
    } else if al_eq(op, sym("ret")) {
        1
    } else if ((al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x"))) &&
        (xav_i2(ins) == 28) &&
        (xav_i3(ins) == 216)) {
        let k = if (i > 0) {
            xav_a64_blk_reg_src(imap, al_wrap((i - 1)), xav_i1(ins), 64, None)
        } else {
            None
        };
        if (al_truthy(&(fixnump(k))) && (k >= 1) && (k <= 8)) {
            al_wrap((xav_bit(k) - 2))
        } else {
            254
        }
    } else {
        0
    }
}

/// Return the bitmask of `x1..x7` saved by an ISR prologue store `ins = imap[i]` whose private frame slot is only
/// restored verbatim in pure epilogue tails (never read/aliased in the body, no `[x28 + 216]` MV count store).
// local
fn xav_a64_arg_pro_skip(imap: Vec<Val>, i: i64, ins: Vec<Val>, bmap: Vec<Val>, l2b: XaiStrIntMap) -> i64 {
    let op = head(ins);
    let n = imap.len();
    if ((al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x"))) &&
        (xav_i2(ins) == 29) &&
        al_truthy(&(fixnump(xav_i1(ins)))) &&
        al_truthy(&(fixnump(xav_i3(ins))))) {
        let r = xav_i1(ins);
        let sl = xav_i3(ins);
        if ((r >= 1) &&
            (r <= 7) &&
            (sl >= -4096) &&
            (sl <= -8) &&
            al_truthy(&(xav_a64_reg_slot_ok_p(imap, 0, n, i, sl, r, None, 0, bmap, l2b)))) {
            xav_bit(r)
        } else {
            0
        }
    } else if (al_eq(op, sym("stp-off")) &&
        (xav_i3(ins) == 29) &&
        al_truthy(&(fixnump(xav_i1(ins)))) &&
        al_truthy(&(fixnump(xav_i2(ins)))) &&
        al_truthy(&(fixnump(xav_i4(ins)))) &&
        (!(xav_i1(ins) == xav_i2(ins)))) {
        let r1 = xav_i1(ins);
        let r2 = xav_i2(ins);
        let sl = al_wrap((8 * xav_i4(ins)));
        let m1 = if ((r1 >= 1) &&
                (r1 <= 7) &&
                (sl >= -4096) &&
                (sl <= -8) &&
                al_truthy(&(xav_a64_reg_slot_ok_p(imap, 0, n, i, sl, r1, None, 0, bmap, l2b)))) {
            xav_bit(r1)
        } else {
            0
        };
        let m2 = if ((r2 >= 1) &&
                (r2 <= 7) &&
                (al_wrap((sl + 8)) >= -4096) &&
                (al_wrap((sl + 8)) <= -8) &&
                al_truthy(&(xav_a64_reg_slot_ok_p(imap, 0, n, i, al_wrap((sl + 8)), r2, None, 0, bmap, l2b)))) {
            xav_bit(r2)
        } else {
            0
        };
        (m1 | m2)
    } else {
        0
    }
}

/// Argument summary of AArch64 block `imap[i..e)` (start `s`): (values use def callees), `use` the x0..x7 it reads before
/// writing them, `def` those it writes (a call all eight) and `callees` its `(user-target . available-mask)` calls and
/// tail transfers (an `rt_tail_guard` to a same-block `adr-lbl x10` of a user function counts as one; a verified
/// `rt_arena_unwind_to` save/restore bracket is a transparent identity on `x0..x7`; pure ISR prologue saves of `x1..x7`
/// in block 0 restored only in epilogue tails do not count as argument reads).
// local
fn xav_a64_arg_blk(imap: Vec<Val>, s: i64, i: i64, e: i64, bmap: Vec<Val>, l2b: XaiStrIntMap, entry_p: bool, use_: i64, def: i64, cs: Vec<Val>) -> (i64, i64, Vec<Val>) {
    if (i >= e) {
        (use_, def, cs)
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        if (al_eq(op, sym("stp-pre")) && al_truthy(&(xav_a64_arena_uw_bracket_p(imap, i, e)))) {
            xav_a64_arg_blk(imap, s, al_wrap((i + 13)), e, bmap, l2b, entry_p, use_, def, cs)
        } else {
            let avail = (255 & (def ^ -1));
            let tgt = {
                let __xar_case_k = op;
                if __xar_case_k == sym("b") || __xar_case_k == sym("bl") {
                    xav_i1(ins)
                } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") {
                    xav_i2(ins)
                } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
                    xav_i3(ins)
                } else {
                    None
                }
            };
            let far = (stringp(tgt) && (!l2b.contains_key(xav_lbl_key(tgt))));
            let rt = (if al_truthy(&(far)) { string_eq_at(tgt, 0, "rt_") } else { None });
            let tg = if (al_truthy(&(rt)) && (tgt == "rt_tail_guard")) {
                xav_a64_blk_reg_src(imap, al_wrap((i - 1)), 10, 256, true)
            } else {
                None
            };
            let tgu = (stringp(tg) && (!(al_truthy(&(string_eq_at(tg, 0, "rt_"))))));
            let xu = (if al_truthy(&(tgu)) { 0 } else { xav_a64_arg_xfer_use(imap, s, i, ins, op, tgt, rt) });
            let pskip = (if al_truthy(&(entry_p)) { xav_a64_arg_pro_skip(imap, i, ins, bmap, l2b) } else { 0 });
            let rm = ((xav_a64_arg_read_mask(ins) & 255) & (pskip ^ -1));
            let u1 = (use_ | ((rm | xu) & avail));
            xav_a64_arg_blk(imap, s, al_wrap((i + 1)), e, bmap, l2b, entry_p, u1, if (al_eq(op, sym("bl")) || al_eq(op, sym("blr"))) {
                (def | 255)
            } else {
                (def | (xav_a64_gpr_write_mask(ins) & 255))
            }, (if al_truthy(&(tgu)) { cons(cons(tg, avail), cs) } else { (if (al_truthy(&(far)) && (!al_truthy(&(rt)))) { cons(cons(tgt, avail), cs) } else { cs }) }))
        }
    }
}

/// Block summaries `(vec use def succs callees)` of liveness CFG `cfg` (xav-a64-x9-cfg) from block `b` up, consed onto
/// `acc` in reverse block order.
// local
fn xav_a64_arg_sums(cfg: Vec<Val>, b: i64, acc: Vec<Val>) -> Vec<Val> {
    if (b >= nth(2, cfg)) {
        acc
    } else {
        let imap = nth(0, cfg);
        let bmap = nth(1, cfg);
        let br = al_at(bmap, b);
        let (u, d, cs) = xav_a64_arg_blk(imap, head(br), head(br), tail(br), bmap, nth(3, cfg), (b == 0), 0, 0, None);
        xav_a64_arg_sums(cfg, al_wrap((b + 1)), cons(
            vec![u, d, xav_a64_x9_succs(imap, bmap, b, nth(2, cfg), nth(3, cfg), nth(4, cfg), nth(5, cfg)), cs],
            acc
        ))
    }
}

/// Union of the argument masks of successors `succs` in `lin` (catch handlers of `addr` excluded: the unwinder enters
/// them with its own x0..x7) and of the `(callee . available)` contributions `cs` under the callee masks `masks`.
// local
fn xav_a64_arg_out(succs: Vec<Val>, addr: Vec<Val>, lin: HashMap<Val, Val>, cs: Vec<Val>, masks: XaiStrIntMap) -> i64 {
    (xav_list_fold(
        (|acc: i64, sb: i64| -> i64 {
            if al_truthy(&(xav_amir_has_blk_p(addr, sb))) {
                acc
            } else {
                (acc | al_map_get_or(lin, sb, 0))
            }
        }),
        0,
        succs
    ) | xav_list_fold(
        (|acc: i64, c| -> i64 {
            (acc | (al_map_get_or(masks, head(c), 255) & tail(c)))
        }),
        0,
        cs
    ))
}

/// One backward pass over the summaries `bs` (block `b` down to 0): (values lin changed).
// local
fn xav_a64_arg_pass(bs: Vec<Val>, b: i64, addr: Vec<Val>, masks: XaiStrIntMap, lin: HashMap<Val, Val>, chg: bool) -> (HashMap<Val, Val>, bool) {
    if (b < 0) {
        (lin, chg)
    } else {
        let v = al_at(bs, b);
        let out = xav_a64_arg_out(al_at(v, 2), addr, lin, None, masks);
        let nv = (al_at(v, 0) | (xav_a64_arg_out(None, addr, lin, al_at(v, 3), masks) | (out & (al_at(v, 1) ^ -1))));
        if ((nv & 255) == al_map_get_or(lin, b, 0)) {
            xav_a64_arg_pass(bs, al_wrap((b - 1)), addr, masks, lin, chg)
        } else {
            xav_a64_arg_pass(bs, al_wrap((b - 1)), addr, masks, map_put(lin, b, (nv & 255)), true)
        }
    }
}

/// Entry argument mask of one function's summaries `bs` (`addr` its handler blocks) under callee masks `masks`: the
/// iterated backward passes, all eight when `k` passes do not converge.
// local
fn xav_a64_arg_fn(bs: Vec<Val>, addr: Vec<Val>, masks: XaiStrIntMap, lin: HashMap<Val, Val>, k: i64) -> i64 {
    let (l2, chg) = xav_a64_arg_pass(bs, al_wrap((bs.len() - 1)), addr, masks, lin, None);
    if (!al_truthy(&(chg))) {
        al_map_get_or(l2, 0, 0)
    } else if (k > 0) {
        xav_a64_arg_fn(bs, addr, masks, l2, al_wrap((k - 1)))
    } else {
        255
    }
}

/// Add unique valid in-module callees from `tgts` of caller `nm` into `callers` map and count them into `deg`.
// local
fn xav_a64_cg_add_edges(nm: String, tgts: Vec<Val>, cfgm: HashMap<Val, Val>, seen: XaiStrSet, callers: HashMap<Val, Val>, deg: i64) -> (HashMap<Val, Val>, i64) {
    if tgts.is_none() {
        (callers, deg)
    } else {
        let t0 = head(tgts);
        if ((!stringp(t0)) || (t0 == nm) || seen.contains_key(t0) || (!cfgm.contains_key(t0))) {
            xav_a64_cg_add_edges(nm, tail(tgts), cfgm, seen, callers, deg)
        } else {
            xav_a64_cg_add_edges(nm, tail(tgts), cfgm, map_put(seen, t0, true), map_put(callers, t0, cons(nm, al_map_get_or(callers, t0, None))), al_wrap((deg + 1)))
        }
    }
}

/// Build `(values callers outdeg)` across `cfgs` over in-module direct/address-taken edges (`nth 6 cfg`).
// local
fn xav_a64_cg_build(cfgs: Vec<Val>, cfgm: HashMap<Val, Val>, callers: HashMap<Val, Val>, outdeg: XaiStrIntMap) -> (HashMap<Val, Val>, XaiStrIntMap) {
    if cfgs.is_none() {
        (callers, outdeg)
    } else {
        let c = head(cfgs);
        let nm = head(c);
        let cfg = tail(c);
        if (!pairp(cfg)) {
            xav_a64_cg_build(tail(cfgs), cfgm, callers, outdeg)
        } else {
            let (c1, d) = xav_a64_cg_add_edges(nm, nth(6, cfg), cfgm, HashMap::new(), callers, 0);
            xav_a64_cg_build(tail(cfgs), cfgm, c1, map_put(outdeg, nm, d))
        }
    }
}

/// Decrement Kahn out-degrees for `cs` (callers of a finished callee), pushing newly zero-degree callers onto `qb`.
// local
fn xav_a64_cg_kahn_dec(cs: Vec<Val>, outdeg: XaiStrIntMap, qb: Vec<Val>) -> (XaiStrIntMap, Vec<Val>) {
    if cs.is_none() {
        (outdeg, qb)
    } else {
        let c = head(cs);
        let d = al_wrap((al_map_get_or(outdeg, c, 1) - 1));
        xav_a64_cg_kahn_dec(tail(cs), map_put(outdeg, c, d), (if (d == 0) { cons(c, qb) } else { qb }))
    }
}

/// Kahn callee-first topological sort loop over FIFO queue `(qf, qb)`, returning `(values ord-rev done)`.
// local
fn xav_a64_cg_kahn_loop(qf: Vec<Val>, qb: Vec<Val>, callers: HashMap<Val, Val>, outdeg: XaiStrIntMap, ord_rev: Vec<Val>, done: XaiStrSet) -> (Vec<Val>, XaiStrSet) {
    if (qf.is_none() && qb.is_none()) {
        (ord_rev, done)
    } else if qf.is_none() {
        xav_a64_cg_kahn_loop(reverse(qb), None, callers, outdeg, ord_rev, done)
    } else {
        let u = head(qf);
        if done.contains_key(u) {
            xav_a64_cg_kahn_loop(tail(qf), qb, callers, outdeg, ord_rev, done)
        } else {
            let (od1, qb1) = xav_a64_cg_kahn_dec(al_map_get_or(callers, u, None), outdeg, qb);
            xav_a64_cg_kahn_loop(tail(qf), qb1, callers, od1, cons(u, ord_rev), map_put(done, u, true))
        }
    }
}

/// Append any cyclic functions of `cfgs` not yet in `done` to `ord-rev` and return callee-first list.
// local
fn xav_a64_cg_append_rem(cfgs: Vec<Val>, done: XaiStrSet, ord_rev: Vec<Val>) -> Vec<Val> {
    if cfgs.is_none() {
        reverse(ord_rev)
    } else {
        let c = head(cfgs);
        let nm = head(c);
        xav_a64_cg_append_rem(tail(cfgs), done, (if (pairp(tail(c)) && (!done.contains_key(nm))) { cons(nm, ord_rev) } else { ord_rev }))
    }
}

/// Compute `(values order callers)` in O(V + E): `order` lists functions callee-before-caller via Kahn's algorithm
/// (appending cycle members last), and `callers` maps each callee name to its unique in-module callers.
pub fn xav_a64_cg_order_callers(cfgs: Vec<Val>, cfgm: HashMap<Val, Val>) -> (Vec<Val>, HashMap<Val, Val>) {
    let (callers, outdeg) = xav_a64_cg_build(cfgs, cfgm, HashMap::new(), HashMap::new());
    let q0 = xav_list_fold(
        (|acc: Vec<Val>, c| -> Vec<Val> {
            if (pairp(tail(c)) && (al_map_get_or(outdeg, head(c), 1) == 0)) {
                cons(head(c), acc)
            } else {
                acc
            }
        }),
        None,
        cfgs
    );
    let (ord_rev, done) = xav_a64_cg_kahn_loop(q0, None, callers, outdeg, None, HashMap::new());
    (xav_a64_cg_append_rem(cfgs, done, ord_rev), callers)
}

/// Enqueue callers `cs` that exist in `smap` and are not yet in `inq` onto FIFO tail `qb`.
// local
fn xav_a64_wl_push_names(cs: Vec<Val>, smap: HashMap<Val, Val>, qb: Vec<Val>, inq: XaiStrSet) -> (Vec<Val>, XaiStrSet) {
    if cs.is_none() {
        (qb, inq)
    } else {
        let c = head(cs);
        if (inq.contains_key(c) || (!smap.contains_key(c))) {
            xav_a64_wl_push_names(tail(cs), smap, qb, inq)
        } else {
            xav_a64_wl_push_names(tail(cs), smap, cons(c, qb), map_put(inq, c, true))
        }
    }
}

/// Amortized-O(1) FIFO worklist computing entry argument masks (x0..x7) in callee-first order; fails closed to 255 on
/// fuel exhaustion.
// local
fn xav_a64_arg_wl(qf: Vec<Val>, qb: Vec<Val>, inq: XaiStrSet, smap: HashMap<Val, Val>, callers: HashMap<Val, Val>, masks: XaiStrIntMap, order: Vec<Val>, fuel: i64) -> XaiStrIntMap {
    if (qf.is_none() && qb.is_none()) {
        masks
    } else if (fuel <= 0) {
        xav_list_fold(
            (|acc: XaiStrIntMap, nm| -> XaiStrIntMap {
                map_put(acc, nm, 255)
            }),
            masks,
            order
        )
    } else if qf.is_none() {
        xav_a64_arg_wl(reverse(qb), None, inq, smap, callers, masks, order, fuel)
    } else {
        let nm = head(qf);
        let qf1 = tail(qf);
        let inq1 = map_del(inq, nm);
        let e = smap.get(nm);
        let ov = al_map_get_or(masks, nm, 0);
        let nv = (ov | xav_a64_arg_fn(head(e), tail(e), masks, HashMap::new(), al_wrap((2 + head(e).len()))));
        if (nv == ov) {
            xav_a64_arg_wl(qf1, qb, inq1, smap, callers, masks, order, al_wrap((fuel - 1)))
        } else {
            let (qb1, inq2) = xav_a64_wl_push_names(al_map_get_or(callers, nm, None), smap, qb, inq1);
            xav_a64_arg_wl(qf1, qb1, inq2, smap, callers, map_put(masks, nm, nv), order, al_wrap((fuel - 1)))
        }
    }
}

/// Entry argument masks (x0..x7) of every function of the liveness CFGs `cfgs` (`(name . cfg)` pairs) in linear time.
pub fn xav_a64_arg_masks(cfgs: Vec<Val>) -> XaiStrIntMap {
    let cfgm = xav_list_fold(
        (|acc: HashMap<Val, Val>, c| -> HashMap<Val, Val> {
            if pairp(tail(c)) {
                map_put(acc, head(c), tail(c))
            } else {
                acc
            }
        }),
        HashMap::new(),
        cfgs
    );
    let smap = xav_list_fold(
        (|acc: HashMap<Val, Val>, c| -> HashMap<Val, Val> {
            if pairp(tail(c)) {
                map_put(acc, head(c), cons(apply(vec, reverse(xav_a64_arg_sums(tail(c), 0, None))), nth(4, tail(c))))
            } else {
                acc
            }
        }),
        HashMap::new(),
        cfgs
    );
    let (order, callers) = xav_a64_cg_order_callers(cfgs, cfgm);
    let inq0 = xav_list_fold(
        (|acc: XaiStrSet, nm| -> XaiStrSet {
            map_put(acc, nm, true)
        }),
        HashMap::new(),
        order
    );
    let m0 = xav_list_fold(
        (|acc: XaiStrIntMap, nm| -> XaiStrIntMap {
            map_put(acc, nm, 0)
        }),
        HashMap::new(),
        order
    );
    xav_a64_arg_wl(order, None, inq0, smap, callers, m0, order, al_wrap((64 + al_wrap((16 * xav_list_len(order))))))
}

/// Number of argument registers x0..x(K-1) up to the last one x0..x7 mask `m` holds.
// local
fn xav_a64_arity_need(m: i64) -> i64 {
    if ((m & 255) == 0) {
        0
    } else {
        al_wrap((1 + xav_a64_hi_bit((m & 255), 7)))
    }
}

/// Index of the highest set bit of `m` at or below `b` (`m` non-zero).
// local
fn xav_a64_hi_bit(m: i64, b: i64) -> i64 {
    if ((b <= 0) || (!((m & xav_bit(b)) == 0))) {
        b
    } else {
        xav_a64_hi_bit(m, al_wrap((b - 1)))
    }
}

/// Why the transfer to rt_alloc_clo at `imap[i]` may not allocate its closure (xav-amir-alloc-clo-err's AArch64 analog
/// over the dump's x9 readers `env`, their extents `ext` and the entry argument masks `am`), or nil: x0 must be a
/// same-block `adr-lbl` of a function entry, x1 (arity) a same-block constant covering the argument registers its body
/// reads, and x2 (nenv) a same-block constant covering the captured slots it reads.
// local
fn xav_a64_alloc_clo_err(imap: Vec<Val>, i: i64, env: XaiStrSet, ext: XaiStrIntMap, am: XaiStrIntMap, strict_p: bool) -> Option<String> {
    let l = xav_a64_blk_reg_src(imap, al_wrap((i - 1)), 0, 256, true);
    let k = (if stringp(l) { al_map_get_or(ext, l, 0) } else { 0 });
    let need = (if (stringp(l) && am.contains_key(l)) { xav_a64_arity_need(am.get(l)) } else { 0 });
    let arity = (if (need > 0) { xav_a64_blk_reg_src(imap, al_wrap((i - 1)), 1, 256, None) } else { 0 });
    let nenv = (if (k > 0) { xav_a64_blk_reg_src(imap, al_wrap((i - 1)), 2, 256, None) } else { 0 });
    if (!stringp(l)) {
        concat("@", i.to_string(), ": rt_alloc_clo code pointer x0 is not a same-block adr-lbl of a function entry")
    } else if ((!env.contains_key(l)) && (al_truthy(&(strict_p)) || al_truthy(&(xav_amir_fn_same_unit_p(l))))) {
        concat("@", i.to_string(), ": rt_alloc_clo of ", l, ", a closure body this dump does not define (its captured slots are unknown)")
    } else if ((need > 0) && ((!al_truthy(&(fixnump(arity)))) || (arity < need))) {
        concat("@", i.to_string(), ": rt_alloc_clo of ", l, " declares arity ", (if al_truthy(&(fixnump(arity))) { arity.to_string() } else { "<no same-block constant>" }), " in x1, but its body reads ", need.to_string(), " argument registers")
    } else if (k == 0) {
        None
    } else if (k >= xav_env_unbounded()) {
        concat("@", i.to_string(), ": rt_alloc_clo of ", l, ", whose closure environment escapes or is read at an unknown offset")
    } else if (!al_truthy(&(fixnump(nenv)))) {
        concat("@", i.to_string(), ": rt_alloc_clo of ", l, " (its body reads ", k.to_string(), " captured slots) with no same-block constant nenv in x2")
    } else if (nenv < k) {
        concat("@", i.to_string(), ": rt_alloc_clo of ", l, " allocates ", nenv.to_string(), " captured slots, but its body reads ", k.to_string())
    } else {
        None
    }
}

/// First refusal (xav-a64-alloc-clo-err) among the rt_alloc_clo transfer sites of a function's `scl` list (the fixnum
/// instruction indexes xav-a64-addr-tgts records next to its static closure labels), or nil.
// local
fn xav_a64_alloc_first_err(scl: Vec<Val>, imap: Vec<Val>, env: XaiStrSet, ext: XaiStrIntMap, am: XaiStrIntMap, strict_p: bool) -> Option<String> {
    if scl.is_none() {
        None
    } else if (!al_truthy(&(fixnump(head(scl))))) {
        xav_a64_alloc_first_err(tail(scl), imap, env, ext, am, strict_p)
    } else {
        let e = xav_a64_alloc_clo_err(imap, head(scl), env, ext, am, strict_p);
        if e.is_none() {
            xav_a64_alloc_first_err(tail(scl), imap, env, ext, am, strict_p)
        } else {
            e
        }
    }
}

/// Loop of xav-a64-alloc-roots over the remaining `cfgs` with the entry argument masks `am`.
// local
fn xav_a64_alloc_roots_loop(cfgs: Vec<Val>, env: XaiStrSet, ext: XaiStrIntMap, am: XaiStrIntMap, strict_p: bool, roots: Val) -> HashMap<Val, Val> {
    if cfgs.is_none() {
        roots
    } else {
        let nm = head(head(cfgs));
        let cfg = tail(head(cfgs));
        let e = if ((!pairp(cfg)) || roots.contains_key(nm)) {
            None
        } else {
            xav_a64_alloc_first_err(nth(8, cfg), nth(0, cfg), env, ext, am, strict_p)
        };
        xav_a64_alloc_roots_loop(tail(cfgs), env, ext, am, strict_p, (if e.is_none() { roots } else { map_put(roots, nm, e) }))
    }
}

/// Environment roots `roots` (xav-a64-env-roots) plus every function of `cfgs` whose rt_alloc_clo under-declares the
/// arity or the captured slots of its closure body (xav-a64-alloc-first-err), mapped to the diagnostic suffix; reported
/// like a root once the function's own body verifies (xav-a64-verify-fns-loop). Reuses precomputed argument masks `am`
/// when non-nil, else computes them only for a dump with an rt_alloc_clo site.
pub fn xav_a64_alloc_roots_with_am(cfgs: Vec<Val>, env: XaiStrSet, ext: XaiStrIntMap, am: Val, strict_p: bool, roots: Val) -> HashMap<Val, Val> {
    if (!(al_truthy(&(xav_list_fold(
        (|acc: bool, c| -> bool {
            if al_truthy(&(acc)) {
                acc
            } else {
                if pairp(tail(c)) {
                    xav_list_fold(
                        (|a: bool, x| -> bool {
                            (if al_truthy(&(a)) { a } else { fixnump(x) })
                        }),
                        None,
                        nth(8, tail(c))
                    )
                } else {
                    None
                }
            }
        }),
        None,
        cfgs
    ))))) {
        roots
    } else {
        xav_a64_alloc_roots_loop(cfgs, env, ext, (if am.is_none() { xav_a64_arg_masks(cfgs) } else { am }), strict_p, roots)
    }
}

/// Compatibility wrapper for `xav-a64-alloc-roots-with-am` computing argument masks lazily only when `rt_alloc_clo` is present.
pub fn xav_a64_alloc_roots(cfgs: Vec<Val>, env: XaiStrSet, ext: XaiStrIntMap, strict_p: bool, roots: Val) -> HashMap<Val, Val> {
    xav_a64_alloc_roots_with_am(cfgs, env, ext, None, strict_p, roots)
}

/// Compute `(values roots am)` where `am` is the dump's entry argument-mask map when `rt_alloc_clo` is present, else nil.
pub fn xav_a64_alloc_roots_am(cfgs: Vec<Val>, env: XaiStrSet, ext: XaiStrIntMap, strict_p: bool, roots: Val) -> (HashMap<Val, Val>, Val) {
    if (!(al_truthy(&(xav_list_fold(
        (|acc: bool, c| -> bool {
            if al_truthy(&(acc)) {
                acc
            } else {
                if pairp(tail(c)) {
                    xav_list_fold(
                        (|a: bool, x| -> bool {
                            (if al_truthy(&(a)) { a } else { fixnump(x) })
                        }),
                        None,
                        nth(8, tail(c))
                    )
                } else {
                    None
                }
            }
        }),
        None,
        cfgs
    ))))) {
        (roots, None)
    } else {
        let am = xav_a64_arg_masks(cfgs);
        (xav_a64_alloc_roots_loop(cfgs, env, ext, am, strict_p, roots), am)
    }
}

/// Collect the `(name . cfg)` subgraph of `cfgm` reachable from worklist `wl` via each CFG's `tgts` (slot 6).
// local
fn xav_a64_reach_cfgs(wl: Vec<Val>, cfgm: HashMap<Val, Val>, seen: XaiStrSet, acc: Vec<Val>) -> Vec<Val> {
    if wl.is_none() {
        acc
    } else {
        let nm = head(wl);
        if ((!stringp(nm)) || seen.contains_key(nm) || (!cfgm.contains_key(nm))) {
            xav_a64_reach_cfgs(tail(wl), cfgm, seen, acc)
        } else {
            let cfg = cfgm.get(nm);
            if (!pairp(cfg)) {
                xav_a64_reach_cfgs(tail(wl), cfgm, map_put(seen, nm, true), acc)
            } else {
                xav_a64_reach_cfgs(append(nth(6, cfg), tail(wl)), cfgm, map_put(seen, nm, true), cons(cons(nm, cfg), acc))
            }
        }
    }
}

/// Exact entry `x0..x7` live-in bitmask of `tgt` on demand over the reachable subgraph of `cfgm` (255 if absent).
pub fn xav_a64_arg_mask_for(tgt: String, cfgm: HashMap<Val, Val>) -> i64 {
    if (!cfgm.contains_key(tgt)) {
        255
    } else {
        al_map_get_or(xav_a64_arg_masks(xav_a64_reach_cfgs(vec![tgt], cfgm, HashMap::new(), None)), tgt, 255)
    }
}

/// True when function label `lbl` must name a function of the dump itself: a lifted lambda (`xfn_lam_*`, private to
/// its unit behind any object prefix) or an unprefixed `xfn_*` function; only another unit's exports may be missing.
pub fn xav_amir_fn_same_unit_p(lbl: String) -> bool {
    let p = xav_amir_objpfx_len(lbl);
    if al_truthy(&(string_eq_at(lbl, p, "xfn_"))) {
        (if (p == 0) { true } else { string_eq_at(lbl, al_wrap((p + 4)), "lam_") })
    } else {
        None
    }
}

/// True when transfer target `lbl` is a function of the dump that reads x9 on entry: fn-entries holds the key
/// newline + `lbl` (xav-a64-env-cfgs; no function label starts with a newline, and a stray key could only add checks).
/// Only a function entry of the dump can carry the mark, so other labels skip building the key.
// local
fn xav_a64_env_fn_p(lbl: Val, env: XaiStrSet) -> bool {
    (stringp(lbl) && (env.contains_key(lbl) && env.contains_key(concat("\n", lbl))))
}

/// True when x9 of `st` still holds the closure this x9 reader was entered with (env-w EN, slot 30).
// local
fn xav_a64_env_en_p(st: Vec<Val>) -> bool {
    (!((al_at(st, 30) & 288230376151711744) == 0))
}

/// Why state `st` may not enter an x9 reader (xav-a64-sink-err; `self-p` a self transfer): guard, static record, then
/// identity (another closure, even a guarded one, may hold fewer captured slots than the body reads).
// local
fn xav_a64_env_entry_why(st: Vec<Val>, self_p: bool) -> String {
    if ((al_at(st, 11) & 512) == 0) {
        "with an x9 that is not a guarded closure"
    } else if (!((al_at(st, 25) & 549755814400) == 0)) {
        "with a static closure record in x9 (no captured slots)"
    } else if al_truthy(&(self_p)) {
        "again with an x9 other than its unmodified entry closure"
    } else {
        "directly, not through the code word of its own closure (another closure may hold fewer captured slots)"
    }
}

/// Marker value in `consts` of a register holding the address of the current x9 reader's own entry (xav-a64-step-consts):
/// a rt_tail_guard target only while x9 is still its unmodified entry closure (xav-a64-env-en-p).
// local
fn xav_a64_self_entry_mark() -> i64 {
    -1152921504606846967
}

/// True when `ins` may read GPR x9: as a value operand (xav-a64-gpr-val-read-mask), a memory base or index register, or
/// by a direct transfer to a function of `env` that reads x9 on entry.
// local
fn xav_a64_x9_read_p(ins: Vec<Val>, env: XaiStrSet) -> bool {
    let op = head(ins);
    if (!((xav_a64_gpr_val_read_mask(ins) & 512) == 0)) {
        true
    } else {
        {
            let __xar_case_k = op;
            if __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("ldar-x") || __xar_case_k == sym("ldar-w") || __xar_case_k == sym("ldar-h") || __xar_case_k == sym("ldar-b") || __xar_case_k == sym("ldaxr-x") || __xar_case_k == sym("ldaxr-w") || __xar_case_k == sym("ldaxr-h") || __xar_case_k == sym("ldaxr-b") || __xar_case_k == sym("str-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("str-d") || __xar_case_k == sym("str-s") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("stlr-b") {
                (xav_i2(ins) == 9)
            } else if __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") {
                ((xav_i2(ins) == 9) || (xav_i3(ins) == 9))
            } else if __xar_case_k == sym("stp-pre") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("ldp-post") || __xar_case_k == sym("ldp-off") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("ldp-q-off") || __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("stlxr-b") || __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") || __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") {
                (xav_i3(ins) == 9)
            } else if __xar_case_k == sym("b") || __xar_case_k == sym("bl") {
                xav_a64_env_fn_p(xav_i1(ins), env)
            } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") {
                xav_a64_env_fn_p(xav_i2(ins), env)
            } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
                xav_a64_env_fn_p(xav_i3(ins), env)
            } else {
                None
            }
        }
    }
}

/// Frame slot (x29-relative byte offset, at least -4096) a store `ins` spills x9 into (`stur-x 9 29 off`, or x9 in an
/// `stp-off` pair through x29), else -1000000: a spill the same block restores untouched (xav-a64-x9-restored-p) only
/// saves x9 around a call (the compiler's slow-path allocation spills) and reads no environment.
// local
fn xav_a64_x9_spill_slot(ins: Vec<Val>) -> i64 {
    let op = head(ins);
    if ((al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x"))) &&
        (xav_i1(ins) == 9) &&
        (xav_i2(ins) == 29) &&
        al_truthy(&(fixnump(xav_i3(ins))))) {
        xav_i3(ins)
    } else if (al_eq(op, sym("stp-off")) &&
        (xav_i3(ins) == 29) &&
        al_truthy(&(fixnump(xav_i4(ins)))) &&
        (!(xav_i1(ins) == xav_i2(ins)))) {
        if (xav_i1(ins) == 9) {
            al_wrap((8 * xav_i4(ins)))
        } else if (xav_i2(ins) == 9) {
            al_wrap((al_wrap((8 * xav_i4(ins))) + 8))
        } else {
            -1000000
        }
    } else {
        -1000000
    }
}

/// Frame byte range `(lo . hi)` accessed through x29 by a 64-bit or pair load/store `ins` (`nil` for any other op):
/// used by xav-a64-x9-restore-idx to verify that nothing between an x9 save and its reload aliases or reads `slot`.
// local
fn xav_a64_x29_slot_range(ins: Vec<Val>) -> Val {
    let op = head(ins);
    if ((al_eq(op, sym("ldur-x")) ||
            al_eq(op, sym("ldr-x")) ||
            al_eq(op, sym("ldur-d")) ||
            al_eq(op, sym("ldr-d")) ||
            al_eq(op, sym("stur-x")) ||
            al_eq(op, sym("str-x")) ||
            al_eq(op, sym("stur-d")) ||
            al_eq(op, sym("str-d"))) &&
        (xav_i2(ins) == 29) &&
        al_truthy(&(fixnump(xav_i3(ins))))) {
        cons(xav_i3(ins), al_wrap((xav_i3(ins) + 8)))
    } else if ((al_eq(op, sym("ldp-off")) ||
            al_eq(op, sym("ldp-d-off")) ||
            al_eq(op, sym("stp-off")) ||
            al_eq(op, sym("stp-d-off"))) &&
        (xav_i3(ins) == 29) &&
        al_truthy(&(fixnump(xav_i4(ins))))) {
        let lo = al_wrap((8 * xav_i4(ins)));
        cons(lo, al_wrap((lo + 16)))
    } else {
        None
    }
}

/// True when `ins` is any AArch64 memory load or store instruction (other than the safe x29 64-bit/pair forms checked
/// separately): rejecting all other memory ops inside an x9 save/reload window blocks partial-width loads/stores and
/// pre-aliased-base reads of `slot`.
// local
fn xav_a64_any_mem_p(ins: Vec<Val>) -> bool {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("ldp-post") || __xar_case_k == sym("ldp-off") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("ldp-q-off") || __xar_case_k == sym("str-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("str-d") || __xar_case_k == sym("str-s") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") || __xar_case_k == sym("stp-pre") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("ldar-x") || __xar_case_k == sym("ldar-w") || __xar_case_k == sym("ldar-h") || __xar_case_k == sym("ldar-b") || __xar_case_k == sym("ldaxr-x") || __xar_case_k == sym("ldaxr-w") || __xar_case_k == sym("ldaxr-h") || __xar_case_k == sym("ldaxr-b") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("stlr-b") || __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("stlxr-b") || __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") || __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") {
        true
    } else {
        None
    }
}

/// Instruction index in `imap[i..e)` of the matching reload of x9 from frame slot `slot` (x29-relative), or -1 when
/// not cleanly restored: rejects any overlapping x29 load/store, any other memory op (blocking partial-width and
/// aliased-x29 accesses to `slot`), any x9 read, any x29 write/alias, rt_tail_guard, or control-flow op in between.
// local
fn xav_a64_x9_restore_idx(imap: Vec<Val>, i: i64, e: i64, slot: i64, env: XaiStrSet) -> i64 {
    if (i >= e) {
        -1
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        let rng = xav_a64_x29_slot_range(ins);
        let lo = (if pairp(rng) { head(rng) } else { -1000000 });
        let hi = (if pairp(rng) { tail(rng) } else { -1000000 });
        if ((al_eq(op, sym("ldur-x")) || al_eq(op, sym("ldr-x"))) && (xav_i1(ins) == 9) && (lo == slot)) {
            i
        } else if (al_eq(op, sym("ldp-off")) && (xav_i1(ins) == 9) && (!(xav_i2(ins) == 9)) && (lo == slot)) {
            i
        } else if (al_eq(op, sym("ldp-off")) &&
            (xav_i2(ins) == 9) &&
            (!(xav_i1(ins) == 9)) &&
            (al_wrap((lo + 8)) == slot)) {
            i
        } else if (pairp(rng) && (lo < al_wrap((slot + 8))) && (hi > slot)) {
            -1
        } else if ((!pairp(rng)) && al_truthy(&(xav_a64_any_mem_p(ins)))) {
            -1
        } else if ((!pairp(rng)) && (!((xav_a64_gpr_val_read_mask(ins) & xav_bit(29)) == 0))) {
            -1
        } else if al_truthy(&(xav_a64_x9_read_p(ins, env))) {
            -1
        } else if (al_eq(op, sym("adr-lbl")) && (xav_i1(ins) == 10)) {
            -1
        } else if ((al_eq(op, sym("b")) || al_eq(op, sym("bl"))) && (xav_i1(ins) == "rt_tail_guard")) {
            -1
        } else if (!((xav_a64_gpr_write_mask(ins) & xav_bit(29)) == 0)) {
            -1
        } else if (al_eq(op, sym("lbl")) ||
            al_eq(op, sym("b")) ||
            al_eq(op, sym("br")) ||
            al_eq(op, sym("ret")) ||
            al_eq(op, sym("bcond")) ||
            al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbnz"))) {
            -1
        } else {
            xav_a64_x9_restore_idx(imap, al_wrap((i + 1)), e, slot, env)
        }
    }
}

/// True when instruction `ins` may matter to the x9 liveness of xav-a64-x9-blk-eff: it names register 9 or 10 in some
/// operand (every explicit GPR read, write, spill and `adr-lbl x10` does), or it is a call (bl / blr clobber x9 and
/// x10 implicitly) or a branch whose target may read x9. Any other instruction neither reads nor writes x9 or x10.
// local
fn xav_a64_x9_cand_p(ins: Vec<Val>) -> bool {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("b") || __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("br") || __xar_case_k == sym("bcond") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
        true
    } else {
        xav_a64_names_9_10_p(tail(ins))
    }
}

/// True when some element of operand list `xs` is the register number 9 or 10.
// local
fn xav_a64_names_9_10_p(xs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if (al_eq(head(xs), 9) || al_eq(head(xs), 10)) {
        true
    } else {
        xav_a64_names_9_10_p(tail(xs))
    }
}

/// True when `imap[i..n)` is a pure AArch64 epilogue restore tail ending in `mov sp, x29; ldp x29, x30, [sp], #16; ret`,
/// crossing shared epilogue labels `(lbl L)` and bounded local branches `(b L)` to tail-merged epilogues.
// local
fn xav_a64_x9_epi_tail_p(imap: Vec<Val>, i: i64, n: i64, bmap: Vec<Val>, l2b: XaiStrIntMap, hops: i64) -> bool {
    if (i >= n) {
        None
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        if (al_eq(op, sym("mov-rr")) &&
            (xav_i1(ins) == 31) &&
            (xav_i2(ins) == 29) &&
            (al_wrap((i + 2)) < n) &&
            (al_at(imap, al_wrap((i + 1))) == vec![sym("ldp-post"), 29, 30, 31, 2]) &&
            (al_at(imap, al_wrap((i + 2))) == vec![sym("ret")])) {
            true
        } else if al_eq(op, sym("lbl")) {
            xav_a64_x9_epi_tail_p(imap, al_wrap((i + 1)), n, bmap, l2b, hops)
        } else if (al_eq(op, sym("b")) && (hops > 0) && l2b.contains_key(xav_lbl_key(xav_i1(ins)))) {
            let tb = l2b.get(xav_lbl_key(xav_i1(ins)));
            xav_a64_x9_epi_tail_p(imap, head(al_at(bmap, tb)), n, bmap, l2b, al_wrap((hops - 1)))
        } else if ((al_eq(op, sym("ldp-off")) ||
                al_eq(op, sym("ldp-d-off")) ||
                al_eq(op, sym("ldur-x")) ||
                al_eq(op, sym("ldr-x")) ||
                al_eq(op, sym("ldur-d")) ||
                al_eq(op, sym("ldr-d"))) &&
            (if (al_eq(op, sym("ldp-off")) || al_eq(op, sym("ldp-d-off"))) {
                xav_i3(ins)
            } else {
                xav_i2(ins)
            } == 29)) {
            xav_a64_x9_epi_tail_p(imap, al_wrap((i + 1)), n, bmap, l2b, hops)
        } else {
            None
        }
    }
}

/// True when `ins` is a load from x29-relative `slot` exclusively into `reg` (and not aliasing `reg` with another reg).
// local
fn xav_a64_reg_slot_reload_p(ins: Vec<Val>, slot: i64, reg: i64) -> bool {
    let op = head(ins);
    if ((al_eq(op, sym("ldur-x")) || al_eq(op, sym("ldr-x"))) &&
        (xav_i1(ins) == reg) &&
        (xav_i2(ins) == 29) &&
        (xav_i3(ins) == slot)) {
        true
    } else if (al_eq(op, sym("ldp-off")) &&
        (xav_i3(ins) == 29) &&
        al_truthy(&(fixnump(xav_i4(ins)))) &&
        (!(xav_i1(ins) == xav_i2(ins)))) {
        (
            ((xav_i1(ins) == reg) && (al_wrap((8 * xav_i4(ins))) == slot)) ||
            ((xav_i2(ins) == reg) && (al_wrap((al_wrap((8 * xav_i4(ins))) + 8)) == slot))
        )
    } else {
        None
    }
}

/// Base GPR index for any instruction matched by `xav-a64-any-mem-p`, or -1 for non-memory ops.
// local
fn xav_a64_any_mem_base(ins: Vec<Val>) -> i64 {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("ldp-post") || __xar_case_k == sym("ldp-off") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("ldp-q-off") || __xar_case_k == sym("stp-pre") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("stlxr-b") || __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") || __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") {
        xav_i3(ins)
    } else if __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("str-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("str-d") || __xar_case_k == sym("str-s") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") || __xar_case_k == sym("ldar-x") || __xar_case_k == sym("ldar-w") || __xar_case_k == sym("ldar-h") || __xar_case_k == sym("ldar-b") || __xar_case_k == sym("ldaxr-x") || __xar_case_k == sym("ldaxr-w") || __xar_case_k == sym("ldaxr-h") || __xar_case_k == sym("ldaxr-b") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("stlr-b") {
        xav_i2(ins)
    } else {
        -1
    }
}

/// True when `imap[i..n)` never escapes `x29` or aliases `[x29 + slot]` via `sp`, only accesses `[x29 + slot]`
/// via epilogue reloads into `reg`, balances any scratch `(stp-pre r1 r2 31 -2)`/`(ldp-post r1 r2 31 2)` pairs below
/// `sp` (`depth` tracks push depth and must return to 0), sees at least one such epilogue reload (`seen-reload`), and
/// for `reg != 9` (ISR callee-saves of `x1..x7`) never stores a multi-value count `[x28 + 216]`.
// local
fn xav_a64_reg_slot_ok_p(imap: Vec<Val>, i: i64, n: i64, save_idx: i64, slot: i64, reg: i64, seen_reload: bool, depth: i64, bmap: Vec<Val>, l2b: XaiStrIntMap) -> bool {
    if (i >= n) {
        (if al_truthy(&(seen_reload)) { (depth == 0) } else { None })
    } else if (i == save_idx) {
        xav_a64_reg_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload, depth, bmap, l2b)
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        let rng = xav_a64_x29_slot_range(ins);
        if ((!(reg == 9)) &&
            (al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x"))) &&
            (xav_i2(ins) == 28) &&
            (xav_i3(ins) == 216)) {
            None
        } else if (!rng.is_none()) {
            if ((head(rng) < al_wrap((slot + 8))) && (tail(rng) > slot)) {
                if al_truthy(&(xav_a64_reg_slot_reload_p(ins, slot, reg))) {
                    if al_truthy(&(xav_a64_x9_epi_tail_p(imap, al_wrap((i + 1)), n, bmap, l2b, 4))) {
                        xav_a64_reg_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, true, depth, bmap, l2b)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                xav_a64_reg_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload, depth, bmap, l2b)
            }
        } else if al_eq(op, sym("lbl")) {
            xav_a64_reg_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload, depth, bmap, l2b)
        } else if ((i < save_idx) &&
            ((ins == vec![sym("stp-pre"), 29, 30, 31, -2]) ||
                (ins == vec![sym("mov-rr"), 29, 31]) ||
                ((al_eq(op, sym("sub-i")) || al_eq(op, sym("sub-i12")) || al_eq(op, sym("sub-ext"))) &&
                    (xav_i1(ins) == 31) &&
                    (xav_i2(ins) == 31)))) {
            xav_a64_reg_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload, depth, bmap, l2b)
        } else if ((i > save_idx) &&
            (ins == vec![sym("mov-rr"), 31, 29]) &&
            (al_wrap((i + 2)) < n) &&
            (al_at(imap, al_wrap((i + 1))) == vec![sym("ldp-post"), 29, 30, 31, 2]) &&
            (al_at(imap, al_wrap((i + 2))) == vec![sym("ret")])) {
            xav_a64_reg_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload, depth, bmap, l2b)
        } else if ((i > save_idx) &&
            (ins == vec![sym("ldp-post"), 29, 30, 31, 2]) &&
            (i > 0) &&
            (al_at(imap, al_wrap((i - 1))) == vec![sym("mov-rr"), 31, 29]) &&
            (al_wrap((i + 1)) < n) &&
            (al_at(imap, al_wrap((i + 1))) == vec![sym("ret")])) {
            xav_a64_reg_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload, depth, bmap, l2b)
        } else if ((i > save_idx) &&
            al_eq(op, sym("stp-pre")) &&
            (xav_i3(ins) == 31) &&
            (xav_i4(ins) == -2) &&
            (!(xav_i1(ins) == 29)) &&
            (!(xav_i2(ins) == 29)) &&
            (!(xav_i1(ins) == 31)) &&
            (!(xav_i2(ins) == 31))) {
            xav_a64_reg_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload, al_wrap((depth + 1)), bmap, l2b)
        } else if ((i > save_idx) &&
            (depth > 0) &&
            al_eq(op, sym("ldp-post")) &&
            (xav_i3(ins) == 31) &&
            (xav_i4(ins) == 2) &&
            (!(xav_i1(ins) == 29)) &&
            (!(xav_i2(ins) == 29)) &&
            (!(xav_i1(ins) == 31)) &&
            (!(xav_i2(ins) == 31))) {
            xav_a64_reg_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload, al_wrap((depth - 1)), bmap, l2b)
        } else if (al_eq(op, sym("stp-pre")) || al_eq(op, sym("ldp-post"))) {
            None
        } else if al_truthy(&(xav_a64_any_mem_p(ins))) {
            let b = xav_a64_any_mem_base(ins);
            let ix = xav_a64_any_mem_idx_reg(ins);
            if ((b == 29) ||
                (b == 31) ||
                (ix == 29) ||
                (!((xav_a64_gpr_val_read_mask(ins) & (xav_bit(29) | xav_bit(31))) == 0)) ||
                (!((xav_a64_gpr_write_mask(ins) & xav_bit(29)) == 0))) {
                None
            } else {
                xav_a64_reg_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload, depth, bmap, l2b)
            }
        } else if ((!((xav_a64_gpr_val_read_mask(ins) & (xav_bit(29) | xav_bit(31))) == 0)) ||
            (!((xav_a64_gpr_write_mask(ins) & xav_bit(29)) == 0)) ||
            (al_truthy(&({
                    let __xar_case_k = op;
                    if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("add-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("add-ext") || __xar_case_k == sym("sub-ext") {
                        true
                    } else {
                        None
                    }
                })) &&
                (xav_i1(ins) == 31))) {
            None
        } else {
            xav_a64_reg_slot_ok_p(imap, al_wrap((i + 1)), n, save_idx, slot, reg, seen_reload, depth, bmap, l2b)
        }
    }
}

/// Index GPR for register-indexed AArch64 loads/stores (`ldr-r*`/`str-r*`), or -1 for all other instructions.
// local
fn xav_a64_any_mem_idx_reg(ins: Vec<Val>) -> i64 {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") {
        xav_i3(ins)
    } else {
        -1
    }
}

/// x9 effect of the instructions `imap[i..e)` of a block: 1 when one may read the x9 the block was entered with
/// (xav-a64-x9-read-p, or a rt_tail_guard transfer while x10 holds a same-block `adr-lbl` of an x9 reader, `x10e`),
/// 2 when x9 is overwritten first, 0 when neither; a frame spill of x9 cleanly restored in the same block (or an ISR
/// prologue callee-save in block 0 restored only in epilogue tails) is treated as a pass-through.
// local
fn xav_a64_x9_blk_eff(imap: Vec<Val>, i: i64, e: i64, env: XaiStrSet, x10e: bool, entry_p: bool, bmap: Vec<Val>, l2b: XaiStrIntMap) -> i64 {
    if (i >= e) {
        0
    } else if (!(al_truthy(&(xav_a64_x9_cand_p(al_at(imap, i)))))) {
        xav_a64_x9_blk_eff(imap, al_wrap((i + 1)), e, env, x10e, entry_p, bmap, l2b)
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        let wm = xav_a64_gpr_write_mask(ins);
        let sl = xav_a64_x9_spill_slot(ins);
        let ri = (if (sl >= -4096) { xav_a64_x9_restore_idx(imap, al_wrap((i + 1)), e, sl, env) } else { -1 });
        if (ri >= 0) {
            xav_a64_x9_blk_eff(imap, al_wrap((ri + 1)), e, env, x10e, entry_p, bmap, l2b)
        } else if (al_truthy(&(entry_p)) &&
            (sl >= -4096) &&
            (sl <= -8) &&
            al_truthy(&(xav_a64_reg_slot_ok_p(imap, 0, imap.len(), i, sl, 9, None, 0, bmap, l2b)))) {
            xav_a64_x9_blk_eff(imap, al_wrap((i + 1)), e, env, x10e, None, bmap, l2b)
        } else if (al_truthy(&(xav_a64_x9_read_p(ins, env))) ||
            (al_truthy(&(x10e)) &&
                (al_eq(op, sym("b")) || al_eq(op, sym("bl"))) &&
                (xav_i1(ins) == "rt_tail_guard"))) {
            1
        } else if (!((wm & 512) == 0)) {
            2
        } else {
            xav_a64_x9_blk_eff(imap, al_wrap((i + 1)), e, env, (if (al_eq(op, sym("adr-lbl")) && (xav_i1(ins) == 10)) { xav_a64_env_fn_p(xav_i2(ins), env) } else { (if (!((wm & 1024) == 0)) { None } else { x10e }) }), entry_p, bmap, l2b)
        }
    }
}

/// CFG successors of block `b` (of `nb`, `bmap` holding `(s . e)` ranges) for the x9 liveness pre-pass: its local branch
/// targets and fallthrough, the jump-table arms after a `br` (xav-a64-br-arms; a `br` outside a verified dispatch
/// leaves the function), and the address-taken blocks `addr` (catch handlers, entered by the unwinder from any throw point).
// local
fn xav_a64_x9_succs(imap: Vec<Val>, bmap: Vec<Val>, b: i64, nb: i64, l2b: XaiStrIntMap, addr: Vec<Val>, jt: Vec<Val>) -> Vec<Val> {
    let ins = al_at(imap, al_wrap((tail(al_at(bmap, b)) - 1)));
    let op = head(ins);
    let tl = {
        let __xar_case_k = op;
        if __xar_case_k == sym("b") {
            xav_i1(ins)
        } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") {
            xav_i2(ins)
        } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
            xav_i3(ins)
        } else {
            None
        }
    };
    let tb = if ((!tl.is_none()) && l2b.contains_key(xav_lbl_key(tl))) {
        vec![l2b.get(xav_lbl_key(tl))]
    } else {
        None
    };
    let fall = (if (al_wrap((b + 1)) < nb) { vec![al_wrap((b + 1))] } else { None });
    append(
        addr,
        {
            let __xar_case_k = op;
            if __xar_case_k == sym("b") {
                tb
            } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
                append(tb, fall)
            } else if __xar_case_k == sym("br") {
                xav_a64_br_arms(imap, head(al_at(bmap, b)), al_wrap((tail(al_at(bmap, b)) - 1)), jt)
            } else if __xar_case_k == sym("ret") || __xar_case_k == sym("brk") {
                None
            } else {
                fall
            }
        }
    )
}

/// Successor blocks of the `br` at `imap[i0]` (its block starts at `s`) under the arms `jt` (xav-a64-jt-blks): a
/// dispatch through table T (xav-a64-match-jtbl-br; xav-a64-verify-fn proves its index inside T's span) reaches only
/// T's own arms, and any other `br` keeps every arm of every table.
// local
fn xav_a64_br_arms(imap: Vec<Val>, s: i64, i0: i64, jt: Vec<Val>) -> Vec<Val> {
    let r = xav_i1(al_at(imap, i0));
    if (!al_truthy(&(fixnump(r)))) {
        al_at(jt, 0)
    } else {
        let (is_jt, tlbl, _ir) = xav_a64_match_jtbl_br(imap, s, i0, r);
        if (al_truthy(&(is_jt)) && (al_at(jt, 1)).contains_key(tlbl)) {
            (al_at(jt, 1)).get(tlbl)
        } else {
            al_at(jt, 0)
        }
    }
}

/// Arm blocks of the function's jump-table metadata `jtbls` (`(xjtbl_* lbl ...)` lists) as `#(all by)`: `all` those of
/// every table and `by` each table label's own (the union over repeated metadata entries of one label).
// local
fn xav_a64_jt_blks(jtbls: Val, l2b: XaiStrIntMap, all: Vec<Val>, by: Val) -> Vec<Val> {
    if (!pairp(jtbls)) {
        vec![all, by]
    } else {
        let tb = head(jtbls);
        let bs = if pairp(tb) {
            xav_list_fold(
                (|a: Vec<Val>, l| -> Vec<Val> {
                    if l2b.contains_key(xav_lbl_key(l)) {
                        cons(l2b.get(xav_lbl_key(l)), a)
                    } else {
                        a
                    }
                }),
                None,
                tail(tb)
            )
        } else {
            None
        };
        xav_a64_jt_blks(tail(jtbls), l2b, append(bs, all), if (pairp(tb) && stringp(head(tb))) {
            map_put(by, head(tb), append(bs, al_map_get_or(by, head(tb), None)))
        } else {
            by
        })
    }
}

/// One backward pass of the x9 liveness of a function: the blocks from `b` down to 0 joining `live` (a set), returning
/// `(values live changed)`.
// local
fn xav_a64_x9_pass(cfg: Vec<Val>, b: i64, env: XaiStrSet, live: XaiIntSet, changed: bool) -> (XaiIntSet, bool) {
    if (b < 0) {
        (live, changed)
    } else {
        let imap = nth(0, cfg);
        let bmap = nth(1, cfg);
        let nb = nth(2, cfg);
        let l2b = nth(3, cfg);
        let addr = nth(4, cfg);
        let jt = nth(5, cfg);
        let eff = if live.contains_key(b) {
            3
        } else {
            xav_a64_x9_blk_eff(imap, head(al_at(bmap, b)), tail(al_at(bmap, b)), env, None, (b == 0), bmap, l2b)
        };
        let on = if (eff == 1) {
            true
        } else {
            if (eff == 0) {
                xav_list_fold(
                    (|acc: bool, sb: i64| -> bool {
                        (if al_truthy(&(acc)) { acc } else { live.contains_key(sb) })
                    }),
                    None,
                    xav_a64_x9_succs(imap, bmap, b, nb, l2b, addr, jt)
                )
            } else {
                None
            }
        };
        if ((!(eff == 3)) && al_truthy(&(on))) {
            xav_a64_x9_pass(cfg, al_wrap((b - 1)), env, map_put(live, b, true), true)
        } else {
            xav_a64_x9_pass(cfg, al_wrap((b - 1)), env, live, changed)
        }
    }
}

/// True when the function of `cfg` (xav-a64-x9-cfg) may read the x9 it was entered with on some path (backward passes
/// until no block changes; a pass budget `k` that runs out answers t, fail closed).
// local
fn xav_a64_x9_live_in_p(cfg: Vec<Val>, env: XaiStrSet, live: XaiIntSet, k: i64) -> bool {
    let (nlive, ch) = xav_a64_x9_pass(cfg, al_wrap((nth(2, cfg) - 1)), env, live, None);
    if nlive.contains_key(0) {
        true
    } else if (!al_truthy(&(ch))) {
        None
    } else if (k > 0) {
        xav_a64_x9_live_in_p(cfg, env, nlive, al_wrap((k - 1)))
    } else {
        true
    }
}

/// Liveness CFG `(imap bmap nb l2b addr jt tgts llbls scl)` of the function entry `fe`, or nil when it is malformed or
/// fails the operand pre-check (xav-a64-verify-fn rejects it then); `tgts` the labels its transfers and `adr-lbl`s name
/// and `scl` the static closure records its `adr-lbl`s name (xav-a64-addr-tgts), and the whole CFG is reused by
/// xav-a64-verify-fn instead of indexing the function twice.
// local
fn xav_a64_x9_cfg(fe: Val, strict_p: bool) -> Vec<Val> {
    if (!(pairp(fe) && (xav_list_len(fe) >= 5) && stringp(nth(0, fe)) && pairp(nth(4, fe)))) {
        None
    } else {
        let insts = nth(4, fe);
        let imap = apply(vec, insts);
        let n = imap.len();
        if (!(xav_a64_precheck_loop(imap, 0, n, None, nth(0, fe), strict_p) == "")) {
            None
        } else {
            let ix = xav_a64_index_loop(insts, 0, 0, 0, None, None, HashMap::new(), HashMap::new());
            let bmap = apply(vec, nth(0, ix));
            let l2b = nth(1, ix);
            let (addr, tgts, scl) = xav_a64_addr_tgts(imap, 0, n, l2b, nth(0, fe), None, None, None);
            vec![
                imap,
                bmap,
                bmap.len(),
                l2b,
                addr,
                xav_a64_jt_blks((if (xav_list_len(fe) >= 6) { nth(5, fe) } else { None }), l2b, None, HashMap::new()),
                tgts,
                nth(2, ix),
                reverse(scl)
            ]
        }
    }
}

/// One walk over `imap[i..n)` (function `fn`): (values addr tgts scl), `addr` the blocks of the local labels that
/// `adr-lbl` / `adr-lbl-add` take the address of (catch handlers, xav-a64-x9-succs), `tgts` the labels other than `fn`
/// that the transfers (b, bl, b.cond, cbz/cbnz, tbz/tbnz) and `adr-lbl`s name: the functions whose x9 summary can change
/// this function's (its callees and rt_tail_guard targets), and the references that give a function a verified caller
/// (xav-a64-env-roots), and `scl` the static closure records (`xclo_*` / `xclo:*`) the `adr-lbl`s name (xav-sclo-roots)
/// and the indexes of the transfers to rt_alloc_clo (xav-a64-alloc-roots).
// local
fn xav_a64_addr_tgts(imap: Vec<Val>, i: i64, n: i64, l2b: XaiStrIntMap, fn_: String, addr: Vec<Val>, tgts: Vec<Val>, scl: Vec<Val>) -> Val {
    if (i >= n) {
        (addr, tgts, scl)
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        let l = {
            let __xar_case_k = op;
            if __xar_case_k == sym("b") || __xar_case_k == sym("bl") {
                xav_i1(ins)
            } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") {
                xav_i2(ins)
            } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
                xav_i3(ins)
            } else {
                None
            }
        };
        let adr = (al_eq(op, sym("adr-lbl")) || al_eq(op, sym("adr-lbl-add")));
        xav_a64_addr_tgts(imap, al_wrap((i + 1)), n, l2b, fn_, if (al_truthy(&(adr)) && l2b.contains_key(xav_lbl_key(l))) {
            cons(l2b.get(xav_lbl_key(l)), addr)
        } else {
            addr
        }, (if (stringp(l) && (!(l == fn_))) { cons(l, tgts) } else { tgts }), (if (al_truthy(&(adr)) && stringp(l) && (string_find(l, "xclo", 0) >= 0)) { cons(l, scl) } else { (if ((!al_truthy(&(adr))) && (l == "rt_alloc_clo")) { cons(i, scl) } else { scl }) }))
    }
}

/// True when some label of `ts` is in `fresh` (the functions the previous round marked).
// local
fn xav_a64_any_fresh_p(ts: Vec<Val>, fresh: XaiStrSet) -> bool {
    if ts.is_none() {
        None
    } else if fresh.contains_key(head(ts)) {
        true
    } else {
        xav_a64_any_fresh_p(tail(ts), fresh)
    }
}

/// One round of the inter-procedural x9 summary: mark in `env` (xav-a64-env-fn-p) every function of `cfgs` (`(name . cfg)` pairs)
/// that reads x9 on entry, transfers to such a function included; `(values env added)`. Only the first round (`fresh`
/// nil) evaluates every function: a later one re-evaluates only a function naming one that the previous round added
/// (`fresh`), since nothing else its liveness reads has changed.
// local
fn xav_a64_env_round(cfgs: Vec<Val>, env: XaiStrSet, fresh: Val, added: XaiStrSet) -> (XaiStrSet, XaiStrSet) {
    if cfgs.is_none() {
        (env, added)
    } else {
        let nm = head(head(cfgs));
        let cfg = tail(head(cfgs));
        if (cfg.is_none() ||
            al_truthy(&(xav_a64_env_fn_p(nm, env))) ||
            ((!fresh.is_none()) && (!(al_truthy(&(xav_a64_any_fresh_p(nth(6, cfg), fresh)))))) ||
            (!(al_truthy(&(xav_a64_x9_live_in_p(cfg, env, HashMap::new(), al_wrap((nth(2, cfg) + 2)))))))) {
            xav_a64_env_round(tail(cfgs), env, fresh, added)
        } else {
            xav_a64_env_round(tail(cfgs), map_put(env, concat("\n", nm), true), fresh, map_put(added, nm, true))
        }
    }
}

/// First round of the inter-procedural x9 summary fused with building the liveness CFGs, so each function's code is
/// walked while it is still cache-hot: (values cfgs env added), `cfgs` the `(name . cfg)` pairs (xav-a64-x9-cfg) of the
/// dump functions `fents`, `env` the function entries with every function found to read x9 on entry marked
/// (xav-a64-env-fn-p, as in xav-a64-env-round), and `added` the functions this round marked.
pub fn xav_a64_env_cfgs(fents: Val, env: XaiStrSet, strict_p: bool) -> (Vec<Val>, XaiStrSet, XaiStrSet) {
    xav_a64_env_cfgs_loop((if pairp(fents) { fents } else { None }), None, env, HashMap::new(), strict_p)
}

/// Loop of xav-a64-env-cfgs over the remaining entries `fents`.
// local
fn xav_a64_env_cfgs_loop(fents: Vec<Val>, cfgs: Vec<Val>, env: XaiStrSet, added: XaiStrSet, strict_p: bool) -> (Vec<Val>, XaiStrSet, XaiStrSet) {
    if (!pairp(fents)) {
        (cfgs, env, added)
    } else {
        let fe = head(fents);
        let nm = (if pairp(fe) { head(fe) } else { None });
        let cfg = xav_a64_x9_cfg(fe, strict_p);
        if (pairp(cfg) &&
            stringp(nm) &&
            (!(al_truthy(&(xav_a64_env_fn_p(nm, env))))) &&
            al_truthy(&(xav_a64_x9_live_in_p(cfg, env, HashMap::new(), al_wrap((nth(2, cfg) + 2)))))) {
            xav_a64_env_cfgs_loop(tail(fents), cons(cons(nm, cfg), cfgs), map_put(env, concat("\n", nm), true), map_put(added, nm, true), strict_p)
        } else {
            xav_a64_env_cfgs_loop(tail(fents), cons(cons(nm, cfg), cfgs), env, added, strict_p)
        }
    }
}

/// Environment readers of an AArch64 dump with no verified producer (xav-env-ungrounded over the liveness CFGs `cfgs`,
/// whose targets are the labels each function transfers to or takes the address of; `env` the x9 readers of
/// xav-a64-env-fix-rounds), value t, plus the functions whose `adr-lbl` / `adr-lbl-add` name a refused static closure
/// record (xav-sclo-roots over each CFG's `scl`, value its diagnostic), as on x86-64.
pub fn xav_a64_env_roots(cfgs: Vec<Val>, env: XaiStrSet, strict_p: bool) -> HashMap<Val, Val> {
    let adjl = xav_list_fold(
        (|acc: Vec<Val>, c| -> Vec<Val> {
            cons(cons(head(c), (if pairp(tail(c)) { nth(6, tail(c)) } else { None })), acc)
        }),
        None,
        cfgs
    );
    let refs = xav_list_fold(
        (|acc: Vec<Val>, c| -> Vec<Val> {
            if (pairp(tail(c)) && pairp(nth(8, tail(c)))) {
                cons(cons(head(c), nth(8, tail(c))), acc)
            } else {
                acc
            }
        }),
        None,
        cfgs
    );
    let readers = xav_list_fold(
        (|acc: XaiStrSet, c| -> XaiStrSet {
            if al_truthy(&(xav_a64_env_fn_p(head(c), env))) {
                map_put(acc, head(c), true)
            } else {
                acc
            }
        }),
        HashMap::new(),
        cfgs
    );
    xav_sclo_roots(refs, None, env, readers, "x9", strict_p, xav_env_ungrounded(adjl, readers))
}

/// Function entries `env` marked (xav-a64-env-fn-p) for each function of `cfgs` that reads x9 (its closure
/// environment) on entry, a least fixed point over direct and tail transfers: after the first round (xav-a64-env-cfgs),
/// iterate xav-a64-env-round from the functions `fresh` the previous round added until a round adds none or `k` rounds
/// ran. A function that loads through or computes from its entry x9 is found in the first round; a summary that has not
/// converged can only miss functions that merely forward x9 to a reader, whose own forwarding transfer then fails
/// xav-a64-sink-err, so it never accepts more.
pub fn xav_a64_env_fix_rounds(cfgs: Vec<Val>, env: XaiStrSet, fresh: Val, k: i64) -> XaiStrSet {
    let (env2, added) = xav_a64_env_round(cfgs, env, fresh, HashMap::new());
    if ((added.len() > 0) && (k > 0)) {
        xav_a64_env_fix_rounds(cfgs, env2, added, al_wrap((k - 1)))
    } else {
        env2
    }
}

/// Scan one `mir-nhr` function's instruction list for IPRA eligibility and local written caller-saved GPR mask:
/// returns `(values w0 deps)` with `w0 = -1` if disqualified.
// local
fn xav_amir_ipra_scan_insts(insts: Vec<Val>, idx: i64, blk_start: i64, imap: Val, l2b: XaiStrIntMap, mir_nhr: XaiStrIntMap, jtbls: Val, w0: i64, deps: Vec<Val>) -> (i64, Vec<Val>) {
    if insts.is_none() {
        (w0, deps)
    } else if (!pairp(head(insts))) {
        (-1, None)
    } else {
        let ins = head(insts);
        let op = head(ins);
        let next_bs = if ((op == 0) || (op == 5) || (op == 6) || (op == 7) || (op == 8) || (op == 21) || (op == 60)) {
            al_wrap((idx + 1))
        } else {
            blk_start
        };
        let (_rm, _wm, xrm, xwm) = xav_amir_rw_masks(ins);
        if ((op == 53) ||
            (op == 54) ||
            (op == 55) ||
            (op == 243) ||
            (op == 244) ||
            (op == 59) ||
            (op == 70) ||
            (op == 71) ||
            (op == 103) ||
            (op == 104) ||
            (op == 105) ||
            (op == 150) ||
            (op == 177) ||
            (op == 178) ||
            (op == 180) ||
            (!((xrm | xwm) == 0))) {
            (-1, None)
        } else if (op == 60) {
            let tlbl = if (pairp(jtbls) && (!imap.is_none())) {
                xav_amir_jtbl_find_mov(imap, blk_start, al_wrap((idx - 1)), xav_i1(ins), 3)
            } else {
                None
            };
            if ((!tlbl.is_none()) && al_truthy(&(xav_amir_jtbl_meta_local_p(jtbls, tlbl, l2b)))) {
                xav_amir_ipra_scan_insts(tail(insts), al_wrap((idx + 1)), next_bs, imap, l2b, mir_nhr, jtbls, w0, deps)
            } else {
                (-1, None)
            }
        } else if ((op == 5) || (op == 6) || (op == 7) || (op == 8) || (op == 9)) {
            let tgt = (if ((op == 5) || (op == 6)) { xav_i2(ins) } else { xav_i1(ins) });
            if ((!(op == 9)) && l2b.contains_key(xav_lbl_key(tgt))) {
                xav_amir_ipra_scan_insts(tail(insts), al_wrap((idx + 1)), next_bs, imap, l2b, mir_nhr, jtbls, w0, deps)
            } else if (stringp(tgt) && al_truthy(&(xav_amir_ipra_noreturn_p(tgt)))) {
                xav_amir_ipra_scan_insts(tail(insts), al_wrap((idx + 1)), next_bs, imap, l2b, mir_nhr, jtbls, w0, deps)
            } else if (stringp(tgt) && mir_nhr.contains_key(tgt)) {
                xav_amir_ipra_scan_insts(tail(insts), al_wrap((idx + 1)), next_bs, imap, l2b, mir_nhr, jtbls, w0, cons(tgt, deps))
            } else {
                (-1, None)
            }
        } else {
            let iw = (xav_gpr_write_superset(ins) & 4039);
            xav_amir_ipra_scan_insts(tail(insts), al_wrap((idx + 1)), next_bs, imap, l2b, mir_nhr, jtbls, (w0 | iw), deps)
        }
    }
}

/// Collect optimistic IPRA candidates (`wmap`: fn -> local caller-saved write mask) and callee edges across `fents`.
// local
fn xav_amir_ipra_init(fents: Vec<Val>, mir_nhr: XaiStrIntMap, icache: HashMap<Val, Val>, wmap: XaiStrIntMap, edges: Vec<Val>) -> (XaiStrIntMap, Vec<Val>) {
    if fents.is_none() {
        (wmap, edges)
    } else {
        let fe = head(fents);
        let flen = (if pairp(fe) { xav_list_len(fe) } else { -1 });
        let nm = (if (flen >= 5) { (nth(0, fe)).to_string() } else { None });
        if (nm.is_none() || (!mir_nhr.contains_key(nm)) || icache.is_none() || (!icache.contains_key(nm))) {
            xav_amir_ipra_init(tail(fents), mir_nhr, icache, wmap, edges)
        } else {
            let ix = icache.get(nm);
            let imap = nth(1, ix);
            let l2b = nth(4, ix);
            let jtbls = (if (flen == 6) { nth(5, fe) } else { None });
            let (w0, deps) = xav_amir_ipra_scan_insts(nth(4, fe), 0, 0, imap, l2b, mir_nhr, jtbls, 0, None);
            if (w0 < 0) {
                xav_amir_ipra_init(tail(fents), mir_nhr, icache, wmap, edges)
            } else {
                xav_amir_ipra_init(tail(fents), mir_nhr, icache, map_put(wmap, nm, w0), (if deps.is_none() { edges } else { cons(cons(nm, deps), edges) }))
            }
        }
    }
}

/// True when every callee target in `ds` remains in IPRA map `wmap`.
// local
fn xav_amir_ipra_deps_ok_p(ds: Vec<Val>, wmap: XaiStrIntMap) -> bool {
    if ds.is_none() {
        true
    } else if (!wmap.contains_key(head(ds))) {
        None
    } else {
        xav_amir_ipra_deps_ok_p(tail(ds), wmap)
    }
}

/// One GFP eligibility pruning pass over IPRA callee edges: drops any function calling a disqualified callee.
// local
fn xav_amir_ipra_prune_pass(edges: Vec<Val>, wmap: XaiStrIntMap, keep: Vec<Val>, chg: bool) -> (XaiStrIntMap, Vec<Val>, bool) {
    if edges.is_none() {
        (wmap, keep, chg)
    } else {
        let e = head(edges);
        let nm = head(e);
        if (!wmap.contains_key(nm)) {
            xav_amir_ipra_prune_pass(tail(edges), wmap, keep, chg)
        } else if al_truthy(&(xav_amir_ipra_deps_ok_p(tail(e), wmap))) {
            xav_amir_ipra_prune_pass(tail(edges), wmap, cons(e, keep), chg)
        } else {
            xav_amir_ipra_prune_pass(tail(edges), map_del(wmap, nm), keep, true)
        }
    }
}

/// Iterate IPRA GFP pruning until all surviving functions call only surviving IPRA functions.
// local
fn xav_amir_ipra_prune_fix(edges: Vec<Val>, wmap: XaiStrIntMap) -> (XaiStrIntMap, Vec<Val>) {
    let (w2, k2, chg) = xav_amir_ipra_prune_pass(edges, wmap, None, None);
    if al_truthy(&(chg)) {
        xav_amir_ipra_prune_fix(k2, w2)
    } else {
        (w2, k2)
    }
}

/// Bitwise OR of `wmap[t]` over all callee labels `ds`.
// local
fn xav_amir_ipra_union_deps(ds: Vec<Val>, wmap: XaiStrIntMap, acc: i64) -> i64 {
    if ds.is_none() {
        acc
    } else {
        xav_amir_ipra_union_deps(tail(ds), wmap, (acc | al_map_get_or(wmap, head(ds), 4039)))
    }
}

/// One LFP pass propagating transitive caller-saved GPR write masks across surviving IPRA edges.
// local
fn xav_amir_ipra_lfp_pass(edges: Vec<Val>, wmap: XaiStrIntMap, chg: bool) -> (XaiStrIntMap, bool) {
    if edges.is_none() {
        (wmap, chg)
    } else {
        let e = head(edges);
        let nm = head(e);
        let ov = al_map_get_or(wmap, nm, 4039);
        let nv = xav_amir_ipra_union_deps(tail(e), wmap, ov);
        if (nv == ov) {
            xav_amir_ipra_lfp_pass(tail(edges), wmap, chg)
        } else {
            xav_amir_ipra_lfp_pass(tail(edges), map_put(wmap, nm, nv), true)
        }
    }
}

/// Iterate IPRA LFP write-mask propagation to convergence, failing closed to empty map if the step cap expires.
// local
fn xav_amir_ipra_lfp_fix(edges: Vec<Val>, wmap: XaiStrIntMap, steps: i64) -> XaiStrIntMap {
    if (steps <= 0) {
        HashMap::new()
    } else {
        let (w2, chg) = xav_amir_ipra_lfp_pass(edges, wmap, None);
        if al_truthy(&(chg)) {
            xav_amir_ipra_lfp_fix(edges, w2, al_wrap((steps - 1)))
        } else {
            w2
        }
    }
}

/// Independently compute per-function conservative caller-saved GPR clobber masks (`0..4039`) for closed `no-tc`
/// integer-only `mir-nhr` functions in `fents` (rt-tbls slot 13).
pub fn xav_amir_compute_ipra(fents: Vec<Val>, mir_nhr: XaiStrIntMap, icache: HashMap<Val, Val>) -> XaiStrIntMap {
    if (fents.is_none() || (mir_nhr.len() == 0)) {
        HashMap::new()
    } else {
        let (w0, edges0) = xav_amir_ipra_init(fents, mir_nhr, icache, HashMap::new(), None);
        if edges0.is_none() {
            w0
        } else {
            let (w1, edges1) = xav_amir_ipra_prune_fix(edges0, w0);
            if edges1.is_none() {
                w1
            } else {
                xav_amir_ipra_lfp_fix(edges1, w1, al_wrap((2 + al_wrap((16 * w1.len())))))
            }
        }
    }
}

/// True when TC byte span `[lo, hi)` overlaps any user-writable data TC slot (`extra-argc` 200, `mv-count` 216,
/// `mv-roots` [232, 264), `extra-args` [512, 8704), or FFI scratch [70016, 70064)).
pub fn xav_a64_tc_wr_overlap_p(lo: i64, hi: i64) -> bool {
    (
        ((lo < 208) && (hi > 200)) ||
        (
            ((lo < 224) && (hi > 216)) ||
            (((lo < 264) && (hi > 232)) || (((lo < 8704) && (hi > 512)) || ((lo < 70064) && (hi > 70016))))
        )
    )
}

/// True when TC word map `tcf` holds static-label taint in any writable TC slot (or callee sentinel `-16`).
pub fn xav_a64_tcf_has_sa_p(tcf: XaiIntIntMap) -> bool {
    if (tcf.len() > 0) {
        if tcf.contains_key(-16) {
            true
        } else {
            al_map_fold((|acc: bool, k: i64, v: i64| -> bool {
                (if al_truthy(&(acc)) { acc } else { ((k >= 0) && (!((v & 2) == 0))) })
            }), None, tcf)
        }
    } else {
        None
    }
}

/// Format diagnostic when static-label-tainted input mask `hit` (bits 0..7 GPR, bit 8 FP, bit 9 TC) enters `who`.
pub fn xav_a64_sa_sink_msg(hit: i64, who: String, fn_name: String, idx: i64) -> String {
    concat(fn_name, "@", idx.to_string(), ": forbidden static code/data label address passed in ", (if (!((hit & 255) == 0)) { concat("x", (xav_a64_first_bit((hit & 255), 0)).to_string()) } else { (if (!((hit & 256) == 0)) { "fp" } else { "tc" }) }), " to ", who, " (stores through parameter)")
}

/// Clear clean-overwrite bit 16 on every key in `tcf` when a callee sets sentinel `-16` (`tc-out`).
pub fn xav_a64_tcf_clr_ovr(tcf: XaiIntIntMap) -> XaiIntIntMap {
    if (tcf.len() == 0) {
        tcf
    } else {
        al_map_fold((|m: XaiIntIntMap, k: i64, v: i64| -> XaiIntIntMap {
            if ((v & 16) == 0) {
                m
            } else {
                let nv = (v & 15);
                if (nv == 0) {
                    map_del(m, k)
                } else {
                    map_put(m, k, nv)
                }
            }
        }), tcf, tcf)
    }
}

/// Join two packed TC-read masks `a` and `b`: bitwise OR on bits 0..50 and `max` on the 8-bit `hi-n` slot count (bits 51..58).
pub fn xav_a64_sa_tr_or(a: i64, b: i64) -> i64 {
    let ha = ((a >> 51) & 255);
    let hb = ((b >> 51) & 255);
    let hm = (if (ha > hb) { ha } else { hb });
    (((a & 2251799813685247) | (b & 2251799813685247)) | al_wrap((hm << 51)))
}

/// True when `tcf` has static-label taint on any high TC extra-arg slot `k` in `[k, end)` (`[512+8*k]`).
// local
fn xav_a64_tcf_hits_hi_p(tcf: XaiIntIntMap, k: i64, end: i64) -> bool {
    if (k >= end) {
        None
    } else {
        let lo = al_wrap((512 + al_wrap((k * 8))));
        let v = al_map_get_or(tcf, lo, 0);
        if ((!((v & 2) == 0)) || (tcf.contains_key(-16) && ((v & 16) == 0))) {
            true
        } else {
            xav_a64_tcf_hits_hi_p(tcf, al_wrap((k + 1)), end)
        }
    }
}

/// True when `tcf` has static-label taint on any TC slot read by mask `tcrd` (bits 0..31 = `[512+8k]`, bit 32 = wildcard,
/// bits 51..58 = high slots `32..32+hi-n-1`); respects bit 16 clean overwrites performed after a callee set sentinel `-16`.
pub fn xav_a64_tcf_hits_rd_p(tcf: XaiIntIntMap, tcrd: i64) -> bool {
    let hn = ((tcrd >> 51) & 255);
    if ((tcrd == 0) || (tcf.len() == 0)) {
        None
    } else if (!((tcrd & 4294967296) == 0)) {
        xav_a64_tcf_has_sa_p(tcf)
    } else if ((hn > 0) && al_truthy(&(xav_a64_tcf_hits_hi_p(tcf, 32, al_wrap((32 + hn)))))) {
        true
    } else {
        let lo32 = (tcrd & 4294967295);
        if (lo32 == 0) {
            None
        } else {
            let k = xav_a64_first_bit(lo32, 0);
            let lo = al_wrap((512 + al_wrap((k * 8))));
            let v = al_map_get_or(tcf, lo, 0);
            if ((!((v & 2) == 0)) || (tcf.contains_key(-16) && ((v & 16) == 0))) {
                true
            } else {
                xav_a64_tcf_hits_rd_p(tcf, (lo32 & al_wrap((lo32 - 1))))
            }
        }
    }
}

/// Read the 12-bit provenance mask of GPR `r` (0..29) from packed 60-bit words `p0..p5` (5 regs per word).
/// Extract 12-bit provenance of GPR `r` (0..29) from packed 60-bit words `p0..p5` (5 lanes per word) via balanced split.
pub fn xav_a64_p_get(r: i64, p0: i64, p1: i64, p2: i64, p3: i64, p4: i64, p5: i64) -> i64 {
    if (r < 15) {
        if (r < 5) {
            if ((r < 0) || (p0 == 0)) {
                0
            } else {
                ((p0 >> (al_wrap((r * 12)) & 63)) & 4095)
            }
        } else if (r < 10) {
            if (p1 == 0) {
                0
            } else {
                ((p1 >> (al_wrap((al_wrap((r - 5)) * 12)) & 63)) & 4095)
            }
        } else {
            if (p2 == 0) {
                0
            } else {
                ((p2 >> (al_wrap((al_wrap((r - 10)) * 12)) & 63)) & 4095)
            }
        }
    } else if (r < 20) {
        if (p3 == 0) {
            0
        } else {
            ((p3 >> (al_wrap((al_wrap((r - 15)) * 12)) & 63)) & 4095)
        }
    } else if (r < 25) {
        if (p4 == 0) {
            0
        } else {
            ((p4 >> (al_wrap((al_wrap((r - 20)) * 12)) & 63)) & 4095)
        }
    } else if (r < 30) {
        if (p5 == 0) {
            0
        } else {
            ((p5 >> (al_wrap((al_wrap((r - 25)) * 12)) & 63)) & 4095)
        }
    } else {
        0
    }
}

/// Replace 12-bit slot `idx` (0..4) in packed 60-bit word `w` with `v`.
pub fn xav_a64_p_put_w(w: i64, idx: i64, v: i64) -> i64 {
    let sh = al_wrap((idx * 12));
    let clr = (al_wrap((4095 << (sh & 63))) ^ 1152921504606846975);
    ((w & clr) | al_wrap(((v & 4095) << (sh & 63))))
}

/// Return updated `(p0..p5)` with GPR `r` (0..29) set to 12-bit provenance `v`.
pub fn xav_a64_p_set(r: i64, v: i64, p0: i64, p1: i64, p2: i64, p3: i64, p4: i64, p5: i64) -> (i64, i64, i64, i64, i64, i64) {
    if ((r < 0) || (r >= 30)) {
        (p0, p1, p2, p3, p4, p5)
    } else if (r < 5) {
        (xav_a64_p_put_w(p0, r, v), p1, p2, p3, p4, p5)
    } else if (r < 10) {
        (p0, xav_a64_p_put_w(p1, al_wrap((r - 5)), v), p2, p3, p4, p5)
    } else if (r < 15) {
        (p0, p1, xav_a64_p_put_w(p2, al_wrap((r - 10)), v), p3, p4, p5)
    } else if (r < 20) {
        (p0, p1, p2, xav_a64_p_put_w(p3, al_wrap((r - 15)), v), p4, p5)
    } else if (r < 25) {
        (p0, p1, p2, p3, xav_a64_p_put_w(p4, al_wrap((r - 20)), v), p5)
    } else {
        (p0, p1, p2, p3, p4, xav_a64_p_put_w(p5, al_wrap((r - 25)), v))
    }
}

/// Union of 12-bit provenances across all GPRs set in 30-bit mask `rm`.
pub fn xav_a64_p_read_mask(rm: i64, p0: i64, p1: i64, p2: i64, p3: i64, p4: i64, p5: i64, acc: i64) -> i64 {
    if (rm == 0) {
        acc
    } else {
        let r = xav_a64_first_bit(rm, 0);
        xav_a64_p_read_mask((rm & al_wrap((rm - 1))), p0, p1, p2, p3, p4, p5, (acc | xav_a64_p_get(r, p0, p1, p2, p3, p4, p5)))
    }
}

/// Write 12-bit provenance `v` into every GPR set in 30-bit mask `wm`.
pub fn xav_a64_p_set_mask(wm: i64, v: i64, p0: i64, p1: i64, p2: i64, p3: i64, p4: i64, p5: i64) -> (i64, i64, i64, i64, i64, i64) {
    if (wm == 0) {
        (p0, p1, p2, p3, p4, p5)
    } else {
        let r = xav_a64_first_bit(wm, 0);
        let (q0, q1, q2, q3, q4, q5) = xav_a64_p_set(r, v, p0, p1, p2, p3, p4, p5);
        xav_a64_p_set_mask((wm & al_wrap((wm - 1))), v, q0, q1, q2, q3, q4, q5)
    }
}

/// Read 12-bit provenance of FP register `d` (0..31) from `(fp0, fp1, fph)`.
pub fn xav_a64_fp_get(d: i64, fp0: i64, fp1: i64, fph: i64) -> i64 {
    if ((d < 0) || (d >= 32)) {
        0
    } else if (d < 5) {
        ((fp0 >> (al_wrap((d * 12)) & 63)) & 4095)
    } else if (d < 8) {
        ((fp1 >> (al_wrap((al_wrap((d - 5)) * 12)) & 63)) & 4095)
    } else if (d < 16) {
        ((fp1 >> 48) & 4095)
    } else {
        ((if ((fph & xav_bit(al_wrap((d - 16)))) == 0) { 0 } else { ((fp1 >> 36) & 4095) }) | (if ((fph & xav_bit(d)) == 0) { 0 } else { 256 }))
    }
}

/// Union of 12-bit provenances across all FP registers set in 32-bit mask `fm`.
pub fn xav_a64_fp_read_mask(fm: i64, fp0: i64, fp1: i64, fph: i64, acc: i64) -> i64 {
    if (fm == 0) {
        acc
    } else {
        let d = xav_a64_first_bit(fm, 0);
        xav_a64_fp_read_mask((fm & al_wrap((fm - 1))), fp0, fp1, fph, (acc | xav_a64_fp_get(d, fp0, fp1, fph)))
    }
}

/// Write 12-bit provenance `v` into FP register `d` (0..31) in `(fp0, fp1, fph)`.
pub fn xav_a64_fp_set(d: i64, v: i64, fp0: i64, fp1: i64, fph: i64) -> (i64, i64, i64) {
    if ((d < 0) || (d >= 32)) {
        (fp0, fp1, fph)
    } else if (d < 5) {
        (xav_a64_p_put_w(fp0, d, v), fp1, fph)
    } else if (d < 8) {
        (fp0, xav_a64_p_put_w(fp1, al_wrap((d - 5)), v), fph)
    } else if (d < 16) {
        (fp0, (fp1 | al_wrap(((v & 4095) << 48))), fph)
    } else {
        let gb = xav_bit(al_wrap((d - 16)));
        let ib = xav_bit(d);
        let h0 = (fph & (ib ^ 4294967295));
        if (v == 0) {
            (fp0, fp1, (h0 & (gb ^ 4294967295)))
        } else {
            (fp0, (fp1 | al_wrap(((v & 4095) << 36))), (h0 | gb))
        }
    }
}

/// Write 12-bit provenance `v` into every FP register set in 32-bit mask `dm`.
pub fn xav_a64_fp_set_mask(dm: i64, v: i64, fp0: i64, fp1: i64, fph: i64) -> (i64, i64, i64) {
    if (dm == 0) {
        (fp0, fp1, fph)
    } else {
        let d = xav_a64_first_bit(dm, 0);
        let (q0, q1, qh) = xav_a64_fp_set(d, v, fp0, fp1, fph);
        xav_a64_fp_set_mask((dm & al_wrap((dm - 1))), v, q0, q1, qh)
    }
}

/// Union of all caller-saved FP provenances (`d0..d7` and active `d16..d31`) for passing `fp-in` into a callee.
pub fn xav_a64_fp_caller_union(fp0: i64, fp1: i64, fph: i64) -> i64 {
    ((fp0 & 4095) | (((fp0 >> 12) & 4095) | (((fp0 >> 24) & 4095) | (((fp0 >> 36) & 4095) | (((fp0 >> 48) & 4095) | ((fp1 & 4095) | (((fp1 >> 12) & 4095) | (((fp1 >> 24) & 4095) | ((if ((fph & 65535) == 0) { 0 } else { ((fp1 >> 36) & 4095) }) | (if ((fph >> 16) == 0) { 0 } else { 256 }))))))))))
}

/// Apply a 10-bit callee input dependency mask `dep` to caller's current `(p0, p1, afp, atc)` -> 12-bit provenance.
pub fn xav_a64_sa_apply_dep(dep: i64, p0: i64, p1: i64, afp: i64, atc: i64) -> i64 {
    if (dep == 0) {
        0
    } else {
        (((if ((dep & 1) == 0) { 0 } else { (p0 & 4095) }) | ((if ((dep & 2) == 0) { 0 } else { ((p0 >> 12) & 4095) }) | ((if ((dep & 4) == 0) { 0 } else { ((p0 >> 24) & 4095) }) | ((if ((dep & 8) == 0) { 0 } else { ((p0 >> 36) & 4095) }) | (if ((dep & 16) == 0) { 0 } else { ((p0 >> 48) & 4095) }))))) | ((if ((dep & 32) == 0) { 0 } else { (p1 & 4095) }) | ((if ((dep & 64) == 0) { 0 } else { ((p1 >> 12) & 4095) }) | ((if ((dep & 128) == 0) { 0 } else { ((p1 >> 24) & 4095) }) | ((if ((dep & 256) == 0) { 0 } else { afp }) | (if ((dep & 512) == 0) { 0 } else { atc }))))))
    }
}

/// Union of 12-bit provenances in `x29`-slot map `sp-sa` whose 8-byte word overlaps `[lo, lo + w)`, plus `sp-unk`.
pub fn xav_a64_sa_stk_read(sp_sa: Val, sp_unk: i64, lo: i64, w: i64) -> i64 {
    if sp_sa.is_none() {
        sp_unk
    } else {
        let hi = al_wrap((lo + w));
        al_map_fold((|acc: i64, k: i64, v: i64| -> i64 {
            if ((k < hi) && (al_wrap((k + 8)) > lo)) {
                (acc | v)
            } else {
                acc
            }
        }), sp_unk, sp_sa)
    }
}

/// Union of all 12-bit provenances stored anywhere in `sp-sa` plus `sp-unk` (for unknown-offset `sp`/`spm` loads).
pub fn xav_a64_sa_stk_all(sp_sa: Val, sp_unk: i64) -> i64 {
    if sp_sa.is_none() {
        sp_unk
    } else {
        al_map_fold((|acc: i64, _k, v: i64| -> i64 {
            (acc | v)
        }), sp_unk, sp_sa)
    }
}

/// Update one exact 8-byte `x29` stack slot `lo` in `sp-sa` to 12-bit provenance `v` (dropping 0 entries).
pub fn xav_a64_sa_stk_put(sp_sa: Val, lo: i64, v: i64) -> Val {
    if (v == 0) {
        if ((!sp_sa.is_none()) && sp_sa.contains_key(lo)) {
            let m1 = map_del(sp_sa, lo);
            if (m1.len() == 0) {
                None
            } else {
                m1
            }
        } else {
            sp_sa
        }
    } else if sp_sa.is_none() {
        map_put(HashMap::new(), lo, v)
    } else {
        map_put(sp_sa, lo, v)
    }
}

/// Join two `x29`-slot provenance maps by pointwise bitwise OR of 12-bit masks.
pub fn xav_a64_sa_stk_join(a: Val, b: Val) -> Val {
    if a.is_none() {
        b
    } else if b.is_none() {
        a
    } else if al_eq(a, b) {
        a
    } else {
        al_map_fold((|acc: HashMap<Val, Val>, k: i64, v: i64| -> HashMap<Val, Val> {
            let ov = al_map_get_or(acc, k, 0);
            if ((ov | v) == ov) {
                acc
            } else {
                map_put(acc, k, (ov | v))
            }
        }), a, b)
    }
}

/// Exact equality of two `x29`-slot provenance maps.
pub fn xav_a64_sa_stk_eq_p(a: Val, b: Val) -> bool {
    if al_eq(a, b) {
        true
    } else if (a.is_none() || b.is_none()) {
        None
    } else if (!(a.len() == b.len())) {
        None
    } else {
        al_map_fold((|acc: bool, k: i64, v: i64| -> bool {
            (if al_truthy(&(acc)) { (al_map_get_or(b, k, -1) == v) } else { None })
        }), true, a)
    }
}

/// Accumulate a single 12-bit provenance `v` for return GPR lane `r` (0..7) into `(gen, g0, g1)`.
pub fn xav_a64_sa_acc_gpr(r: i64, v: i64, gen: i64, g0: i64, g1: i64) -> (i64, i64, i64) {
    if (v == 0) {
        (gen, g0, g1)
    } else {
        let ng = (if ((v & 1024) == 0) { gen } else { (gen | xav_bit(r)) });
        let d = ((v & 1023) | (if ((v & 2048) == 0) { 0 } else { 512 }));
        if (r < 4) {
            (ng, (g0 | al_wrap((d << (al_wrap((r * 10)) & 63)))), g1)
        } else {
            (ng, g0, (g1 | al_wrap((d << (al_wrap((al_wrap((r - 4)) * 10)) & 63)))))
        }
    }
}

/// Accumulate a single 12-bit provenance `v` for return FP lane `d` (0..7) into `(gen, f0, f1)`.
pub fn xav_a64_sa_acc_fp(d: i64, v: i64, gen: i64, f0: i64, f1: i64) -> (i64, i64, i64) {
    if (v == 0) {
        (gen, f0, f1)
    } else {
        let ng = (if ((v & 1024) == 0) { gen } else { (gen | xav_bit(al_wrap((d + 8)))) });
        let dep = ((v & 1023) | (if ((v & 2048) == 0) { 0 } else { 512 }));
        if (d < 4) {
            (ng, (f0 | al_wrap((dep << (al_wrap((d * 10)) & 63)))), f1)
        } else {
            (ng, f0, (f1 | al_wrap((dep << (al_wrap((al_wrap((d - 4)) * 10)) & 63)))))
        }
    }
}

/// Union of all 12-bit provenances written to TC slots in `tc` (`nil` or `(cons tc-map tc-unk)`).
pub fn xav_a64_sa_tc_out(tc: Val) -> i64 {
    if tc.is_none() {
        0
    } else {
        al_map_fold((|acc: i64, _k, v: i64| -> i64 {
            (acc | v)
        }), tail(tc), head(tc))
    }
}

/// Convert TC read `[lo, lo + w)` to a 33-bit read mask (bits 0..31 = exact 8B slots `[512..768)`, bit 32 = any other);
/// `[216, 224)` (`mv-count`) is tracked lazily via provenance bit 11 (`2048`) and promotes to bit 32 only if it reaches
/// a store, call argument, or return.
pub fn xav_a64_sa_tc_rd_bit(lo: i64, w: i64) -> i64 {
    if (!(al_truthy(&(xav_a64_tc_wr_overlap_p(lo, al_wrap((lo + w))))))) {
        0
    } else if ((lo == 216) && (w == 8)) {
        0
    } else if ((w == 8) && (lo >= 512) && (lo < 768) && ((lo & 7) == 0)) {
        xav_bit((al_wrap((lo - 512)) >> 3))
    } else if ((w == 8) && (lo >= 768) && (lo < 2808) && ((lo & 7) == 0)) {
        al_wrap((al_wrap(((al_wrap((lo - 512)) >> 3) - 31)) << 51))
    } else {
        4294967296
    }
}

/// Fold high TC extra-arg slots `k` in `[k, end)` (`lo = 512 + 8*k >= 768`) against caller TC state `tc`.
// local
fn xav_a64_sa_tc_arg_hi(tc: Val, k: i64, end: i64, acc_v: i64, acc_r: i64) -> (i64, i64) {
    if (k >= end) {
        (acc_v, acc_r)
    } else {
        let lo = al_wrap((512 + al_wrap((k * 8))));
        if ((!tc.is_none()) && head(tc).contains_key(lo)) {
            xav_a64_sa_tc_arg_hi(tc, al_wrap((k + 1)), end, (acc_v | (head(tc).get(lo) | tail(tc))), acc_r)
        } else {
            xav_a64_sa_tc_arg_hi(tc, al_wrap((k + 1)), end, (acc_v | (512 | (if tc.is_none() { 0 } else { tail(tc) }))), xav_a64_sa_tr_or(acc_r, al_wrap((al_wrap((k - 31)) << 51))))
        }
    }
}

/// Compute `(values atc pass-tcrd)` for a callee reading TC slot mask `tcrd` under caller TC state `tc`: slots
/// overwritten in `tc` pass their stored provenance (not `tc-in`), while unwritten slots pass `512` (or exact slot bit
/// `1 << k` when `tc-probe` is set for `k < 8`) and propagate upward.
pub fn xav_a64_sa_tc_arg_for(tc: Val, tcrd: i64, acc_v: i64, acc_r: i64, tc_probe: i64) -> (i64, i64) {
    let hn = ((tcrd >> 51) & 255);
    if (tcrd == 0) {
        (acc_v, acc_r)
    } else if (!((tcrd & 4294967296) == 0)) {
        ((acc_v | (512 | xav_a64_sa_tc_out(tc))), xav_a64_sa_tr_or(acc_r, 4294967296))
    } else if (hn > 0) {
        let (av1, ar1) = xav_a64_sa_tc_arg_hi(tc, 32, al_wrap((32 + hn)), acc_v, acc_r);
        xav_a64_sa_tc_arg_for(tc, (tcrd & 4294967295), av1, ar1, tc_probe)
    } else {
        let k = xav_a64_first_bit(tcrd, 0);
        let lo = al_wrap((512 + al_wrap((k * 8))));
        let rest = (tcrd & al_wrap((tcrd - 1)));
        let ib = (if ((tc_probe == 1) && (k < 8)) { xav_bit(k) } else { (if ((tc_probe == 2) && (k >= 8) && (k < 16)) { xav_bit(al_wrap((k - 8))) } else { 512 }) });
        if ((!tc.is_none()) && head(tc).contains_key(lo)) {
            xav_a64_sa_tc_arg_for(tc, rest, (acc_v | (head(tc).get(lo) | tail(tc))), acc_r, tc_probe)
        } else {
            xav_a64_sa_tc_arg_for(tc, rest, (acc_v | (ib | (if tc.is_none() { 0 } else { tail(tc) }))), xav_a64_sa_tr_or(acc_r, xav_bit(k)), tc_probe)
        }
    }
}

/// Read `(values prov rd-bit)` for TC bytes `[lo, lo + w)` under `tc`: overwritten exact slots yield their stored
/// provenance and `rd-bit = 0`, `[216, 224)` yields lazy bit 11 (`2048`), and other untouched writable slots yield `512`
/// (or exact slot bit `1 << (k - 8*(tc-probe - 1))` when `tc-probe` is `1` for `0..7` or `2` for `8..15`).
pub fn xav_a64_sa_tc_read_info(tc: Val, lo: i64, w: i64, tc_probe: i64) -> (i64, i64) {
    let is_mv = ((lo == 216) && (w == 8));
    let in_ea = xav_a64_tc_wr_overlap_p(lo, al_wrap((lo + w)));
    let in_bit = (if al_truthy(&(is_mv)) { 2048 } else { (if ((tc_probe == 1) && (w == 8) && (lo >= 512) && (lo < 576) && ((lo & 7) == 0)) { xav_bit((al_wrap((lo - 512)) >> 3)) } else { (if ((tc_probe == 2) && (w == 8) && (lo >= 576) && (lo < 640) && ((lo & 7) == 0)) { xav_bit(al_wrap(((al_wrap((lo - 512)) >> 3) - 8))) } else { (if al_truthy(&(in_ea)) { 512 } else { 0 }) }) }) });
    if tc.is_none() {
        if (in_bit == 0) {
            (0, 0)
        } else {
            (in_bit, xav_a64_sa_tc_rd_bit(lo, w))
        }
    } else if ((w == 8) && head(tc).contains_key(lo)) {
        ((head(tc).get(lo) | tail(tc)), 0)
    } else {
        ((in_bit | tail(tc)), (if (in_bit == 0) { 0 } else { xav_a64_sa_tc_rd_bit(lo, w) }))
    }
}

/// Record an exact 8-byte TC extra-arg store at `lo` with provenance `v` (preserving 0 to clear `tc-in` at `lo`).
pub fn xav_a64_sa_tc_put(tc: Val, lo: i64, v: i64) -> Val {
    if tc.is_none() {
        cons(map_put(HashMap::new(), lo, v), 0)
    } else {
        cons(map_put(head(tc), lo, v), tail(tc))
    }
}

/// Record an unknown-offset or callee-returned TC taint `v` into `tc`.
pub fn xav_a64_sa_tc_or_unk(tc: Val, v: i64) -> Val {
    if (v == 0) {
        tc
    } else if tc.is_none() {
        cons(HashMap::new(), v)
    } else {
        cons(head(tc), (tail(tc) | v))
    }
}

/// Sound join of two TC state representations `a` and `b` (an extra-arg slot overwritten on only one edge keeps `512`).
pub fn xav_a64_sa_tc_join(a: Val, b: Val) -> Val {
    if al_eq(a, b) {
        a
    } else if a.is_none() {
        cons(
            al_map_fold((|m: HashMap<Val, Val>, k: i64, v: i64| -> HashMap<Val, Val> {
                map_put(m, k, (v | 512))
            }), HashMap::new(), head(b)),
            tail(b)
        )
    } else if b.is_none() {
        cons(
            al_map_fold((|m: HashMap<Val, Val>, k: i64, v: i64| -> HashMap<Val, Val> {
                map_put(m, k, (v | 512))
            }), HashMap::new(), head(a)),
            tail(a)
        )
    } else {
        let ma = head(a);
        let mb = head(b);
        let m1 = al_map_fold((|m: HashMap<Val, Val>, k: i64, va: i64| -> HashMap<Val, Val> {
            map_put(m, k, (va | (if mb.contains_key(k) { mb.get(k) } else { 512 })))
        }), HashMap::new(), ma);
        let m2 = al_map_fold((|m: HashMap<Val, Val>, k: i64, vb: i64| -> HashMap<Val, Val> {
            if m.contains_key(k) {
                m
            } else {
                map_put(m, k, (vb | 512))
            }
        }), m1, mb);
        cons(m2, (tail(a) | tail(b)))
    }
}

/// Exact equality of two TC state representations `a` and `b`.
pub fn xav_a64_sa_tc_eq_p(a: Val, b: Val) -> bool {
    if al_eq(a, b) {
        true
    } else if (a.is_none() || b.is_none()) {
        None
    } else if (!(tail(a) == tail(b))) {
        None
    } else {
        xav_a64_sa_stk_eq_p(head(a), head(b))
    }
}

/// Flat-lattice join for `err-k` (slot 6 of 7-vec summary): `-281474976710658` = empty (no tainted-`x1` return yet),
/// any 48-bit constant (`xav-a64-k48-p`) = single proven `x0` discriminant, `-281474976710657` = multiple/unknown.
pub fn xav_a64_sa_errk_join(a: i64, b: i64) -> i64 {
    if (a == -281474976710658) {
        b
    } else if (b == -281474976710658) {
        a
    } else if (a == b) {
        a
    } else {
        -281474976710657
    }
}

/// Update tracked exact 48-bit `x0` constant `x0k` (`-281474976710657` = unknown) across `movz`/`movk` on `x0`.
pub fn xav_a64_sa_step_x0k(op: Symbol, ins: Vec<Val>, x0k: i64) -> i64 {
    if (!(xav_i1(ins) == 0)) {
        x0k
    } else if (al_eq(op, sym("movz")) && (xav_i3(ins) <= 2)) {
        al_wrap((xav_i2(ins) << (al_wrap((xav_i3(ins) * 16)) & 63)))
    } else if (al_eq(op, sym("movk")) && al_truthy(&(xav_a64_k48_p(x0k))) && (xav_i3(ins) <= 2)) {
        let hw = xav_i3(ins);
        let lo = (x0k & 281474976710655);
        let nlo = ((lo & (al_wrap((65535 << (al_wrap((hw * 16)) & 63))) ^ 281474976710655)) | al_wrap((xav_i2(ins) << (al_wrap((hw * 16)) & 63))));
        if (x0k < 0) {
            al_wrap((nlo - 281474976710656))
        } else {
            nlo
        }
    } else {
        -281474976710657
    }
}

