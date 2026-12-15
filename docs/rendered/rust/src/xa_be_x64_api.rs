// [Alien pure view (rust) | 194 fns, 0 structs | 0 effectful]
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

/// Classify a hoistable stub move as `(list kind dst read-key)`: kind 'reg (GPR destination) or 'slot (8-byte
/// `[rbp + off]` destination below the GC count header), read-key the GPR id or slot offset it reads (nil for an
/// immediate). Only non-faulting, flag-free moves qualify; anything else is nil.
pub fn xa_be_x64_sh_mov_info(ins: Val) -> Val {
    let op = head(ins);
    match op {
        1 => {
            let d = nth(1, ins);
            let s = nth(2, ins);
            if ((d == 4) || (d == 5) || (d == 12) || (d == 13) || (d == s) || (s == 4) || (s == 5)) {
                None
            } else {
                vec![sym("reg"), d, s]
            }
        }
        2 => {
            let d = nth(1, ins);
            let off = nth(3, ins);
            if ((nth(2, ins) == 5) &&
                (off < -8) &&
                ((off & 7) == 0) &&
                (!(d == 4)) &&
                (!(d == 5)) &&
                (!(d == 12)) &&
                (!(d == 13))) {
                vec![sym("reg"), d, off]
            } else {
                None
            }
        }
        3 => {
            let off = nth(2, ins);
            let s = nth(3, ins);
            if ((nth(1, ins) == 5) && (off < -8) && ((off & 7) == 0) && (!(s == 4)) && (!(s == 5))) {
                vec![sym("slot"), off, s]
            } else {
                None
            }
        }
        4 => {
            let d = nth(1, ins);
            if ((d == 4) || (d == 5) || (d == 12) || (d == 13)) {
                None
            } else {
                vec![sym("reg"), d, None]
            }
        }
        142 => {
            let off = nth(2, ins);
            if ((nth(1, ins) == 5) && (off < -8) && ((off & 7) == 0)) {
                vec![sym("slot"), off, None]
            } else {
                None
            }
        }
        _ => {
            None
        }
    }
}

/// Return `(cons moves lt)` when the instructions from index `i` are 1..2 hoistable moves then `(7 lt)` to a local
/// label, else nil.
pub fn xa_be_x64_sh_stub(iv: Val, i: Val, n: Val, k: Val, acc: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let op = head(ins);
        if (op == 7) {
            let lt = nth(1, ins);
            if ((k > 0) && al_truthy(&(xa_be_x64_peep_local_lbl_p(lt)))) {
                cons(reverse(acc), lt)
            } else {
                None
            }
        } else if (k >= 2) {
            None
        } else if xa_be_x64_sh_mov_info(ins).is_none() {
            None
        } else {
            xa_be_x64_sh_stub(iv, al_wrap((i + 1)), n, al_wrap((k + 1)), cons(ins, acc))
        }
    }
}

/// True when the access `[disp, disp + w)` overlaps the 8-byte slot at `off`.
pub fn xa_be_x64_sh_overlap_p(disp: Val, w: Val, off: Val) -> Val {
    ((disp < al_wrap((off + 8))) && (al_wrap((disp + w)) > off))
}

/// Classify how `ins` touches the 8-byte frame slot `[rbp + off]`: 'kill (exact full overwrite, or the frame teardown
/// `mov rsp, rbp` after which no slot is read), 'use (any read, partial or wide overlap, rbp-based address escape or
/// copy, rbp as a SIB base or index, indirect call, arena call, or, when `groot` marks a counted GC-root slot, any
/// call: every call is a GC safepoint that scans counted slots), or nil (no interaction).
pub fn xa_be_x64_sh_slot_touch(ins: Val, off: Val, groot: Val) -> Val {
    let op = head(ins);
    match op {
        1 => {
            if (!(nth(2, ins) == 5)) {
                None
            } else if (nth(1, ins) == 4) {
                sym("kill")
            } else {
                sym("use")
            }
        }
        3 | 142 => {
            if (nth(1, ins) == 5) {
                let d = nth(2, ins);
                if (d == off) {
                    sym("kill")
                } else if al_truthy(&(xa_be_x64_sh_overlap_p(d, 8, off))) {
                    sym("use")
                } else {
                    None
                }
            } else {
                None
            }
        }
        39 | 136 | 144 | 96 | 115 | 98 | 151 | 107 | 122 | 128 => {
            if ((nth(1, ins) == 5) && al_truthy(&(xa_be_x64_sh_overlap_p(nth(2, ins), 32, off)))) {
                sym("use")
            } else {
                None
            }
        }
        2 | 38 | 135 | 143 | 245 | 261 | 95 | 114 | 81 | 97 | 111 | 126 | 134 | 171 | 106 | 121 | 127 => {
            if ((nth(2, ins) == 5) && al_truthy(&(xa_be_x64_sh_overlap_p(nth(3, ins), 32, off)))) {
                sym("use")
            } else {
                None
            }
        }
        14 => {
            if (nth(2, ins) == 5) {
                sym("use")
            } else {
                None
            }
        }
        148 | 40 | 42 | 44 | 187 | 196 | 197 | 210 | 120 | 246 | 247 => {
            if ((nth(2, ins) == 5) || (nth(3, ins) == 5)) {
                sym("use")
            } else {
                None
            }
        }
        41 | 43 | 45 | 188 | 190 | 211 | 248 => {
            if ((nth(1, ins) == 5) || (nth(2, ins) == 5)) {
                sym("use")
            } else {
                None
            }
        }
        72 | 73 | 74 => {
            if (nth(1, ins) == 5) {
                sym("use")
            } else {
                None
            }
        }
        9 => {
            let tgt = nth(1, ins);
            if (al_truthy(&(groot)) || (!stringp(tgt)) || (string_find(tgt, "arena", 0) >= 0)) {
                sym("use")
            } else {
                None
            }
        }
        54 | 55 | 59 | 243 | 244 => {
            sym("use")
        }
        _ => {
            None
        }
    }
}

/// True when the `pause` at index `i` is the unreachable tail of a noreturn trap call (any other `pause`, such as a
/// spin-wait hint, falls through like an ordinary instruction).
pub fn xa_be_x64_sh_pause_exit_p(iv: Val, i: Val) -> Val {
    if (i > 0) {
        {
            let p = al_vec_ref(iv, al_wrap((i - 1)));
            (if (head(p) == 9) { xa_be_x64_gcd_noreturn_lbl_p(nth(1, p)) } else { None })
        }
    } else {
        None
    }
}

/// At a function exit or noreturn transfer reading GPR mask `mask`, a raw slot is dead and a register is dead unless
/// read; a counted GC-root slot ('groot) is not, since the frame may still be scanned (only the teardown kills it).
pub fn xa_be_x64_sh_exit_ok_p(kind: Val, dst: Val, mask: Val) -> Val {
    if al_eq(kind, sym("slot")) {
        true
    } else if al_eq(kind, sym("groot")) {
        None
    } else {
        ((mask & al_wrap((1 << (dst & 63)))) == 0)
    }
}

/// Pop the next unvisited path start from `wl` and walk it, or succeed when every path is proven.
// local
// !unique: seen: !map
fn xa_be_x64_sh_dead_p(iv: Val, n: Val, lbl_pos: Val, kind: Val, dst: Val, call_arity_m: Val, wl: Val, seen: HashMap<Val, Val>, budget: Val) -> Val {
    if wl.is_none() {
        true
    } else if seen.contains_key(head(wl)) {
        xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, tail(wl), seen, budget)
    } else {
        xa_be_x64_sh_dead_walk(iv, n, lbl_pos, kind, dst, call_arity_m, xa_be_x64_sh_path_body(iv, n, head(wl)), tail(wl), map_put(seen, head(wl), true), budget)
    }
}

/// First instruction index of a path starting at `s`: a path start at a label (already marked covered) begins at the
/// instruction after it.
pub fn xa_be_x64_sh_path_body(iv: Val, n: Val, s: Val) -> Val {
    if ((s < n) && (head(al_vec_ref(iv, s)) == 0)) {
        al_wrap((s + 1))
    } else {
        s
    }
}

/// Forward walk from index `i` proving that location `dst` ('reg GPR id or 'slot rbp offset) is overwritten before any
/// read on every path or the function exits; local branch targets join the worklist `wl`. The shared instruction
/// budget, unknown transfers and missing labels fail closed (nil).
// local
// !unique: seen: !map
fn xa_be_x64_sh_dead_walk(iv: Val, n: Val, lbl_pos: Val, kind: Val, dst: Val, call_arity_m: Val, i: Val, wl: Val, seen: HashMap<Val, Val>, budget: Val) -> Val {
    if ((budget <= 0) || (i >= n)) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let op = head(ins);
        let b1 = al_wrap((budget - 1));
        match op {
            0 => {
                if seen.contains_key(i) {
                    xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, wl, seen, b1)
                } else {
                    xa_be_x64_sh_dead_walk(iv, n, lbl_pos, kind, dst, call_arity_m, al_wrap((i + 1)), wl, map_put(seen, i, true), b1)
                }
            }
            51 | 191 | 267 => {
                xa_be_x64_sh_dead_walk(iv, n, lbl_pos, kind, dst, call_arity_m, al_wrap((i + 1)), wl, seen, b1)
            }
            5 | 6 => {
                let tgt = nth(2, ins);
                let ti = lbl_pos.get(tgt);
                if (!ti.is_none()) {
                    xa_be_x64_sh_dead_walk(iv, n, lbl_pos, kind, dst, call_arity_m, al_wrap((i + 1)), cons(ti, wl), seen, b1)
                } else if al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt))) {
                    None
                } else if ((al_eq(kind, sym("slot")) || al_eq(kind, sym("groot"))) && (!(tgt == "rt_sb_stack_err"))) {
                    None
                } else if al_truthy(&(xa_be_x64_sh_exit_ok_p(kind, dst, (if (tgt == "rt_sb_stack_err") { 12336 } else { 65535 })))) {
                    xa_be_x64_sh_dead_walk(iv, n, lbl_pos, kind, dst, call_arity_m, al_wrap((i + 1)), wl, seen, b1)
                } else {
                    None
                }
            }
            7 | 8 => {
                let tgt = nth(1, ins);
                let ti = lbl_pos.get(tgt);
                if (!ti.is_none()) {
                    xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, cons(ti, wl), seen, b1)
                } else if al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt))) {
                    None
                } else if al_truthy(&(xa_be_x64_sh_exit_ok_p(kind, dst, (49160 | xa_be_x64_lv_call_use_mask(tgt, call_arity_m))))) {
                    xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, wl, seen, b1)
                } else {
                    None
                }
            }
            21 => {
                if (al_eq(kind, sym("groot")) || al_truthy(&(xa_be_x64_sh_exit_ok_p(kind, dst, 61759)))) {
                    xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, wl, seen, b1)
                } else {
                    None
                }
            }
            60 => {
                None
            }
            75 => {
                if al_truthy(&(xa_be_x64_sh_pause_exit_p(iv, i))) {
                    xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, wl, seen, b1)
                } else {
                    xa_be_x64_sh_dead_walk(iv, n, lbl_pos, kind, dst, call_arity_m, al_wrap((i + 1)), wl, seen, b1)
                }
            }
            _ => {
                if (al_eq(kind, sym("slot")) || al_eq(kind, sym("groot"))) {
                    let tc = xa_be_x64_sh_slot_touch(ins, dst, al_eq(kind, sym("groot")));
                    if al_eq(tc, sym("use")) {
                        None
                    } else if al_eq(tc, sym("kill")) {
                        xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, wl, seen, b1)
                    } else {
                        xa_be_x64_sh_dead_walk(iv, n, lbl_pos, kind, dst, call_arity_m, al_wrap((i + 1)), wl, seen, b1)
                    }
                } else {
                    let bit = al_wrap((1 << (dst & 63)));
                    let u = xa_be_x64_lv_step(ins, 0, None, None, call_arity_m, 61759);
                    let a = xa_be_x64_lv_step(ins, 131071, None, None, call_arity_m, 61759);
                    if (!((u & bit) == 0)) {
                        None
                    } else if ((a & bit) == 0) {
                        xa_be_x64_sh_dead_p(iv, n, lbl_pos, kind, dst, call_arity_m, wl, seen, b1)
                    } else {
                        xa_be_x64_sh_dead_walk(iv, n, lbl_pos, kind, dst, call_arity_m, al_wrap((i + 1)), wl, seen, b1)
                    }
                }
            }
        }
    }
}

/// True when every destination of `moves` is dead at instruction index `start`; slot destinations at or above `gc-lo`
/// (the counted GC-root region) are walked as 'groot.
pub fn xa_be_x64_sh_moves_dead_p(moves: Val, iv: Val, n: Val, lbl_pos: Val, start: Val, call_arity_m: Val, gc_lo: Val) -> Val {
    if moves.is_none() {
        true
    } else {
        let mi = xa_be_x64_sh_mov_info(head(moves));
        let k0 = head(mi);
        let k = (if (al_eq(k0, sym("slot")) && (nth(1, mi) >= gc_lo)) { sym("groot") } else { k0 });
        if al_truthy(&(xa_be_x64_sh_dead_p(iv, n, lbl_pos, k, nth(1, mi), call_arity_m, vec![start], HashMap::new(), 96))) {
            xa_be_x64_sh_moves_dead_p(tail(moves), iv, n, lbl_pos, start, call_arity_m, gc_lo)
        } else {
            None
        }
    }
}

/// Lowest offset of the counted GC-root slot region `[rbp - 8 * (count + 1), rbp - 16]` of a framed function, read from
/// its prologue `push rbp; mov rbp, rsp; push count`; fail-closed (every slot counted) when no such prologue is found or
/// the count header `[rbp - 8]` is ever written.
pub fn xa_be_x64_sh_gc_lo(iv: Val, n: Val) -> Val {
    let pidx = xa_be_x64_sh_find_push(iv, 0, (if (n < 16) { n } else { 16 }));
    if ((pidx < 0) ||
        (al_wrap((pidx + 2)) >= n) ||
        (!(al_truthy(&(xa_be_x64_rtc_ins3_p(al_vec_ref(iv, al_wrap((pidx + 1))), 1, 5, 4))))) ||
        (!(head(al_vec_ref(iv, al_wrap((pidx + 2)))) == 20)) ||
        (!(numberp(nth(1, al_vec_ref(iv, al_wrap((pidx + 2))))))) ||
        (nth(1, al_vec_ref(iv, al_wrap((pidx + 2)))) < 0) ||
        al_truthy(&(xa_be_x64_sh_hdr_written_p(iv, al_wrap((pidx + 3)), n)))) {
        -1000000000
    } else {
        al_wrap((-8 - al_wrap((8 * nth(1, al_vec_ref(iv, al_wrap((pidx + 2))))))))
    }
}

/// Index of the first frame push `push rbp` in `iv` before index `lim`, or -1.
pub fn xa_be_x64_sh_find_push(iv: Val, i: Val, lim: Val) -> Val {
    if (i >= lim) {
        -1
    } else if al_truthy(&(xa_be_x64_gs_push_rbp_p(al_vec_ref(iv, i)))) {
        i
    } else {
        xa_be_x64_sh_find_push(iv, al_wrap((i + 1)), lim)
    }
}

/// True when some instruction from index `i` stores to (any byte of) the count header `[rbp - 8]`.
pub fn xa_be_x64_sh_hdr_written_p(iv: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let ins = al_vec_ref(iv, i);
        match head(ins) {
            3 | 142 | 39 | 136 | 144 | 96 | 115 | 98 | 151 | 107 | 122 | 128 => {
                (if (nth(1, ins) == 5) { xa_be_x64_sh_overlap_p(nth(2, ins), 32, -8) } else { None })
            }
            _ => {
                None
            }
        }
    })) {
        true
    } else {
        xa_be_x64_sh_hdr_written_p(iv, al_wrap((i + 1)), n)
    }
}

/// GPR read mask of a cmp/test flag setter (ops 10/13 read one register, 22/28 two), or -1 for any other op.
pub fn xa_be_x64_sh_flag_src_mask(ins: Val) -> Val {
    match head(ins) {
        10 | 13 => {
            al_wrap((1 << (nth(1, ins) & 63)))
        }
        22 | 28 => {
            (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
        }
        _ => {
            -1
        }
    }
}

/// Static branch prediction for hoisting: true when the `jcc cc` after flag setter `fs` is predicted taken. Against a
/// constant (`cmp-ri`) or zero (`test r, r`), equality is predicted false (`ne` taken) and signed orderings taken; a
/// tag/bit-mask test is predicted clean (`e` taken, `ne` not); sign/overflow traps are predicted clear. Register
/// pair equality/ordering and unsigned range checks have no prior and are never hoisted.
pub fn xa_be_x64_sh_hot_arm_p(fs: Val, cc: Val) -> Val {
    let op = head(fs);
    let zero_test = ((op == 28) && (nth(1, fs) == nth(2, fs)));
    let mask_test = ((op == 13) || ((op == 28) && (!al_truthy(&(zero_test)))));
    let vs_const = (if (op == 10) { true } else { zero_test });
    let k = xa_be_x64_sh_cc_class(cc);
    if (k == 4) {
        true
    } else if al_truthy(&(mask_test)) {
        (k == 1)
    } else if (!al_truthy(&(vs_const))) {
        None
    } else {
        ((k == 2) || (k == 3))
    }
}

/// Classify a condition-code string by its bytes: 1 `e`, 2 `ne`, 3 signed ordering (`g`/`ge`/`l`/`le`), 4 `ns`/`no`,
/// 0 anything else.
pub fn xa_be_x64_sh_cc_class(cc: Val) -> Val {
    let n = cc.len();
    if (n == 1) {
        let c0 = al_at(cc, 0);
        if (c0 == 101) {
            1
        } else if ((c0 == 103) || (c0 == 108)) {
            3
        } else {
            0
        }
    } else if (n == 2) {
        let c0 = al_at(cc, 0);
        let c1 = al_at(cc, 1);
        if ((c0 == 110) && (c1 == 101)) {
            2
        } else if (((c0 == 103) || (c0 == 108)) && (c1 == 101)) {
            3
        } else if ((c0 == 110) && ((c1 == 115) || (c1 == 111))) {
            4
        } else {
            0
        }
    } else {
        0
    }
}

/// GPR write mask of hoistable `moves`.
pub fn xa_be_x64_sh_moves_wmask(moves: Val, acc: Val) -> Val {
    if moves.is_none() {
        acc
    } else {
        let mi = xa_be_x64_sh_mov_info(head(moves));
        xa_be_x64_sh_moves_wmask(tail(moves), (if al_eq(head(mi), sym("reg")) { (acc | al_wrap((1 << (nth(1, mi) & 63)))) } else { acc }))
    }
}

/// Location keys (GPR ids 0..15 and negative slot offsets) that `moves` read or write, prepended onto `acc`.
pub fn xa_be_x64_sh_locs(moves: Val, acc: Val) -> Val {
    if moves.is_none() {
        acc
    } else {
        let mi = xa_be_x64_sh_mov_info(head(moves));
        let a1 = cons(nth(1, mi), acc);
        xa_be_x64_sh_locs(tail(moves), (if (nth(2, mi)).is_none() { a1 } else { cons(nth(2, mi), a1) }))
    }
}

/// Map each local label to its instruction index.
// local
// !unique: m: !map
fn xa_be_x64_sh_lbl_pos(iv: Val, i: Val, n: Val, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(iv, i);
        xa_be_x64_sh_lbl_pos(iv, al_wrap((i + 1)), n, if ((head(ins) == 0) && al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins))))) {
            map_put(m, nth(1, ins), i)
        } else {
            m
        })
    }
}

/// Map every label defined in `iv` from index `i` onward (both local labels and non-local intra-function labels such as
/// switch `xjta_*` / `xjtd_*` blocks) so CFG walks never mistake an internal target for an external exit.
// local
// !unique: m: !map
fn xa_be_x64_sh_body_lbl_pos(iv: Val, i: Val, n: Val, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(iv, i);
        xa_be_x64_sh_body_lbl_pos(iv, al_wrap((i + 1)), n, (if (head(ins) == 0) { map_put(m, nth(1, ins), i) } else { m }))
    }
}

/// True when `iv` from index `i` contains `(140 "e" _)` (`sete`), the idiom that can seed fixnum-flag implications.
pub fn xa_be_x64_sh_has_sete_p(iv: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let ins = al_vec_ref(iv, i);
        ((head(ins) == 140) && (nth(1, ins) == "e"))
    })) {
        true
    } else {
        xa_be_x64_sh_has_sete_p(iv, al_wrap((i + 1)), n)
    }
}

/// True when any move in `moves` stores a register into a frame slot (`mov [rbp + off], r`): alien-ir-verify carries
/// fixnum provenance ('fx) through every aligned rbp slot, counted GC root or raw area alike, and a reload restores
/// it, so such a store must stay below the fixnum-proving `test r, 7`.
pub fn xa_be_x64_sh_moves_reg_store_p(moves: Val) -> Val {
    if moves.is_none() {
        None
    } else if al_truthy(&({
        let ins = head(moves);
        ((head(ins) == 3) && (nth(1, ins) == 5))
    })) {
        true
    } else {
        xa_be_x64_sh_moves_reg_store_p(tail(moves))
    }
}

/// True when any move in `moves` copies or stores a register (`mov-rr` / `mov-mr`): only those can read the witness
/// register an implied `test f, f` guard proves, since a slot load or an immediate never reads a register.
pub fn xa_be_x64_sh_moves_read_reg_p(moves: Val) -> Val {
    if moves.is_none() {
        None
    } else if al_truthy(&({
        let op = head(head(moves));
        ((op == 1) || (op == 3))
    })) {
        true
    } else {
        xa_be_x64_sh_moves_read_reg_p(tail(moves))
    }
}

/// True when the straight-line code from index `i` back toward the block start definitely writes register `r` (a
/// plain move, load, lea, cmov or ALU write) or calls out before reaching any `(141 f)` that could complete a `sete`
/// idiom for flag `f`: alien-ir-verify kills an implication `(f . w)` on every write of `f` or `w` and on every call,
/// so with `r` = `f`, or `r` = a would-be witness `w`, no implied proof through it reaches the following `test f, f`.
/// A label, a transfer or `(141 f)` ends the scan with nil (an implication may reach the test).
pub fn xa_be_x64_sh_reg_killed_p(iv: Val, i: Val, r: Val, f: Val) -> Val {
    if (i < 0) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let op = head(ins);
        if ((op == 0) || (op == 5) || (op == 6) || (op == 7) || (op == 8) || (op == 21) || (op == 60)) {
            None
        } else if (op == 141) {
            if (nth(1, ins) == f) {
                None
            } else {
                xa_be_x64_sh_reg_killed_p(iv, al_wrap((i - 1)), r, f)
            }
        } else if ((op == 9) || (op == 59)) {
            true
        } else if ((op == 76) && (nth(2, ins) == r)) {
            true
        } else if (((op == 1) ||
                (op == 2) ||
                (op == 4) ||
                (op == 14) ||
                (op == 11) ||
                (op == 12) ||
                (op == 23) ||
                (op == 24) ||
                (op == 25) ||
                (op == 26) ||
                (op == 27) ||
                (op == 31) ||
                (op == 32) ||
                (op == 33) ||
                (op == 34) ||
                (op == 35) ||
                (op == 36) ||
                (op == 37)) &&
            (nth(1, ins) == r)) {
            true
        } else {
            xa_be_x64_sh_reg_killed_p(iv, al_wrap((i - 1)), r, f)
        }
    }
}

/// True when every register a `mov-rr` / `mov-mr` in `moves` reads is killed before the flag test at `fi`
/// (xa-be-x64-sh-reg-killed-p), so none of them can be the witness of an implied proof on flag `f`.
pub fn xa_be_x64_sh_srcs_killed_p(moves: Val, iv: Val, fi: Val, f: Val) -> Val {
    if moves.is_none() {
        true
    } else if al_truthy(&({
        let ins = head(moves);
        let op = head(ins);
        (
            ((op == 1) || (op == 3)) &&
            (!(al_truthy(&(xa_be_x64_sh_reg_killed_p(iv, al_wrap((fi - 1)), (if (op == 1) { nth(2, ins) } else { nth(3, ins) }), f)))))
        )
    })) {
        None
    } else {
        xa_be_x64_sh_srcs_killed_p(tail(moves), iv, fi, f)
    }
}

/// True when inserting `moves` before flag setter `iv[fi]` would split a multi-instruction fixnum guard (`or + test 7`,
/// `mov-rm + test 7`, `and 7 + test/cmp 0`), move a register store above a fixnum-proving `test r, 7`, or move a
/// register copy/store above the `test f, f; jne` of a function holding the `sete` idiom when an implied fixnum proof
/// may reach it through a register the move reads: only the `ne` edge carries one (alien-ir-verify
/// xav-impl-guard-edge; `je` is never a hot arm of `test f, f`), and none survives an in-block write of `f` or of the
/// witness (xa-be-x64-sh-reg-killed-p).
pub fn xa_be_x64_sh_guard_hazard_p(iv: Val, fi: Val, moves: Val, has_sete_p: Val) -> Val {
    let fs = al_vec_ref(iv, fi);
    let op = head(fs);
    let prev = (if (fi > 0) { al_vec_ref(iv, al_wrap((fi - 1))) } else { None });
    let pop = (if prev.is_none() { -1 } else { head(prev) });
    if ((op == 13) && (nth(2, fs) == 7)) {
        if ((pop == 25) && (nth(1, prev) == nth(1, fs))) {
            true
        } else {
            if ((pop == 2) && (nth(1, prev) == nth(1, fs)) && (nth(2, prev) == 5)) {
                true
            } else {
                xa_be_x64_sh_moves_reg_store_p(moves)
            }
        }
    } else if (((op == 28) && (nth(1, fs) == nth(2, fs))) || ((op == 10) && (nth(2, fs) == 0))) {
        if ((pop == 31) && (nth(1, prev) == nth(1, fs)) && (nth(2, prev) == 7)) {
            true
        } else {
            if al_truthy(&(has_sete_p)) {
                if (op == 28) {
                    if (nth(1, al_vec_ref(iv, al_wrap((fi + 1)))) == "ne") {
                        if al_truthy(&(xa_be_x64_sh_moves_read_reg_p(moves))) {
                            (
                                (!(al_truthy(&(xa_be_x64_sh_reg_killed_p(iv, al_wrap((fi - 1)), nth(1, fs), nth(1, fs)))))) &&
                                (!(al_truthy(&(xa_be_x64_sh_srcs_killed_p(moves, iv, fi, nth(1, fs))))))
                            )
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
    } else {
        None
    }
}

/// Index of the first local label after the entry label (the end of the straight-line entry prefix), or `n`.
pub fn xa_be_x64_sh_first_lbl(iv: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        n
    } else if ((head(al_vec_ref(iv, i)) == 0) &&
        al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, al_vec_ref(iv, i)))))) {
        i
    } else {
        xa_be_x64_sh_first_lbl(iv, al_wrap((i + 1)), n)
    }
}

/// Collect rewrites `(list flag-idx jcc-idx moves lt)` for every `cmp/test; (5 cc Ls)` past the entry prefix whose
/// stub moves leave the flag setter's inputs intact, preserve fixnum-guard R1 patterns, and are dead on fall-through.
/// A candidate touching a location an earlier accepted candidate touches is skipped, so rewrites stay independent.
pub fn xa_be_x64_sh_collect(iv: Val, i: Val, n: Val, lbl_pos: Val, call_arity_m: Val, safe_min: Val, gc_lo: Val, has_sete_p: Val, touched: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let ins = al_vec_ref(iv, i);
        if ((head(ins) == 5) && al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(2, ins))))) {
            let fs = al_vec_ref(iv, al_wrap((i - 1)));
            let fm = if al_truthy(&(xa_be_x64_sh_hot_arm_p(fs, nth(1, ins)))) {
                xa_be_x64_sh_flag_src_mask(fs)
            } else {
                -1
            };
            let si = (if (fm < 0) { None } else { lbl_pos.get(nth(2, ins)) });
            let sb = (if si.is_none() { None } else { xa_be_x64_sh_stub(iv, al_wrap((si + 1)), n, 0, None) });
            let ks = (if sb.is_none() { None } else { xa_be_x64_sh_locs(head(sb), None) });
            if ((!sb.is_none()) &&
                (!(tail(sb) == nth(2, ins))) &&
                (!lbl_pos.get(tail(sb)).is_none()) &&
                ((fm & xa_be_x64_sh_moves_wmask(head(sb), 0)) == 0) &&
                al_truthy(&(xa_be_x64_sh_moves_safe_p(head(sb), safe_min))) &&
                (!(al_truthy(&(xa_be_x64_sh_guard_hazard_p(iv, al_wrap((i - 1)), head(sb), has_sete_p))))) &&
                (!(al_truthy(&(xa_air_sroa_any_in_p(ks, touched))))) &&
                al_truthy(&(xa_be_x64_sh_moves_dead_p(head(sb), iv, n, lbl_pos, al_wrap((i + 1)), call_arity_m, gc_lo)))) {
                xa_be_x64_sh_collect(iv, al_wrap((i + 1)), n, lbl_pos, call_arity_m, safe_min, gc_lo, has_sete_p, xa_obj_x64_str_set(ks, touched), cons(vec![al_wrap((i - 1)), i, head(sb), tail(sb)], acc))
            } else {
                xa_be_x64_sh_collect(iv, al_wrap((i + 1)), n, lbl_pos, call_arity_m, safe_min, gc_lo, has_sete_p, touched, acc)
            }
        } else {
            xa_be_x64_sh_collect(iv, al_wrap((i + 1)), n, lbl_pos, call_arity_m, safe_min, gc_lo, has_sete_p, touched, acc)
        }
    }
}

/// Rebuild the IR inserting each candidate's moves before its flag setter (`ins-m`) and retargeting its branch (`tgt-m`).
pub fn xa_be_x64_sh_apply(iv: Val, i: Val, n: Val, ins_m: Val, tgt_m: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let ins = al_vec_ref(iv, i);
        let pre = ins_m.get(i);
        let acc1 = (if pre.is_none() { acc } else { xa_rev_prepend(pre, acc) });
        let nt = tgt_m.get(i);
        xa_be_x64_sh_apply(iv, al_wrap((i + 1)), n, ins_m, tgt_m, cons((if nt.is_none() { ins } else { vec![5, nth(1, ins), nt] }), acc1))
    }
}

/// Index candidate rewrites as `(cons flag-idx -> moves, jcc-idx -> lt)` maps.
pub fn xa_be_x64_sh_maps(cands: Val, ins_m: Val, tgt_m: Val) -> Val {
    if cands.is_none() {
        cons(ins_m, tgt_m)
    } else {
        let c = head(cands);
        xa_be_x64_sh_maps(tail(cands), map_put(ins_m, nth(0, c), nth(2, c)), map_put(tgt_m, nth(1, c), nth(3, c)))
    }
}

/// True when every slot destination among `moves` lies at or above `safe-min` (slots below it may be aliased).
pub fn xa_be_x64_sh_moves_safe_p(moves: Val, safe_min: Val) -> Val {
    if moves.is_none() {
        true
    } else if al_truthy(&({
        let mi = xa_be_x64_sh_mov_info(head(moves));
        (al_eq(head(mi), sym("slot")) && (nth(1, mi) < safe_min))
    })) {
        None
    } else {
        xa_be_x64_sh_moves_safe_p(tail(moves), safe_min)
    }
}

/// True when the stub starting after a label at `xs` is 1..2 hoistable moves then a jump to a local label.
pub fn xa_be_x64_sh_stub_list_p(xs: Val, k: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(head(xs)) == 7) {
        (if (k > 0) { xa_be_x64_peep_local_lbl_p(nth(1, head(xs))) } else { None })
    } else if (k >= 2) {
        None
    } else if xa_be_x64_sh_mov_info(head(xs)).is_none() {
        None
    } else {
        xa_be_x64_sh_stub_list_p(tail(xs), al_wrap((k + 1)))
    }
}

/// Branch-site edge-stub hoisting over one function's IR; declined when the frame pointer escapes (`l.fp.get`), when
/// the function exits an arena or installs a catch handler, and for slot stores below `safe-min` (alloca region).
pub fn xa_be_x64_stub_hoist(ir: Val, has_fp_get_p: Val, call_arity_m: Val, safe_min: Val) -> Val {
    if (ir.is_none() || al_truthy(&(has_fp_get_p))) {
        ir
    } else {
        let pf = xa_be_x64_steady_prescan(ir, None, None, None, 0);
        if (((pf & 1) == 1) && ((pf & 4) == 0)) {
            xa_be_x64_stub_hoist_run(ir, call_arity_m, safe_min)
        } else {
            ir
        }
    }
}

/// Stub-hoisting machinery for a function whose prechecks passed: label map, candidate collection, rewrite and
/// join-reload forwarding.
pub fn xa_be_x64_stub_hoist_run(ir: Val, call_arity_m: Val, safe_min: Val) -> Val {
    if ir.is_none() {
        ir
    } else {
        let iv = xa_air_list_to_vec(ir);
        let n = iv.len();
        let body0 = xa_be_x64_gs_skip_lbls(iv, 0, n);
        let lbl_pos = xa_be_x64_sh_body_lbl_pos(iv, body0, n, HashMap::new());
        let start = xa_be_x64_sh_first_lbl(iv, 1, n);
        let cands = if (start >= n) {
            None
        } else {
            xa_be_x64_sh_collect(iv, al_wrap((start + 1)), n, lbl_pos, call_arity_m, safe_min, xa_be_x64_sh_gc_lo(iv, n), xa_be_x64_sh_has_sete_p(iv, body0, n), HashMap::new(), None)
        };
        if cands.is_none() {
            ir
        } else {
            let ms = xa_be_x64_sh_maps(cands, HashMap::new(), HashMap::new());
            xa_be_x64_join_reload_fwd(xa_be_x64_sh_apply(iv, 0, n, head(ms), tail(ms), None))
        }
    }
}

/// The register `r` with `[rbp + off] == r` guaranteed on the edge leaving index `j` (a store at `j`, or a store at
/// `j - 1` followed by a register-only cmp/test at `j`), or nil.
pub fn xa_be_x64_jrf_fact(iv: Val, j: Val, off: Val) -> Val {
    if (j < 0) {
        None
    } else {
        let ins = al_vec_ref(iv, j);
        if ((head(ins) == 3) && (nth(1, ins) == 5) && (nth(2, ins) == off)) {
            nth(3, ins)
        } else if ((xa_be_x64_sh_flag_src_mask(ins) >= 0) && (j > 0)) {
            let p = al_vec_ref(iv, al_wrap((j - 1)));
            if ((head(p) == 3) && (nth(1, p) == 5) && (nth(2, p) == off)) {
                nth(3, p)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Collect, per local label, the list of predecessor facts for jumps (`r`, or 'bad), and mark labels whose address
/// escapes (RIP-relative use or data reference) as 'bad.
// local
// !unique: m: !map
fn xa_be_x64_jrf_preds(iv: Val, i: Val, n: Val, lbl_pos: Val, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(iv, i);
        let op = head(ins);
        let l = (if ((op == 5) || (op == 6) || (op == 15) || (op == 16)) { nth(2, ins) } else { (if ((op == 7) || (op == 8) || (op == 17) || (op == 47)) { nth(1, ins) } else { None }) });
        if (l.is_none() || (!lbl_pos.contains_key(l))) {
            xa_be_x64_jrf_preds(iv, al_wrap((i + 1)), n, lbl_pos, m)
        } else {
            let tgt = lbl_pos.get(l);
            let first = xa_be_x64_gs_skip_lbls(iv, tgt, n);
            let ld = (if (first < n) { al_vec_ref(iv, first) } else { None });
            let off = (if (pairp(ld) && (head(ld) == 2) && (nth(2, ld) == 5)) { nth(3, ld) } else { None });
            let f = (if off.is_none() { sym("bad") } else { (if ((op == 5) || (op == 6) || (op == 7) || (op == 8)) { xa_be_x64_jrf_fact(iv, al_wrap((i - 1)), off) } else { sym("bad") }) });
            let old = m.get(l);
            xa_be_x64_jrf_preds(iv, al_wrap((i + 1)), n, lbl_pos, map_put(m, l, cons((if f.is_none() { sym("bad") } else { f }), (if old.is_none() { None } else { old }))))
        }
    }
}

/// True when every element of `fs` is the register `r`.
pub fn xa_be_x64_jrf_all_p(fs: Val, r: Val) -> Val {
    if fs.is_none() {
        true
    } else if (head(fs) == r) {
        xa_be_x64_jrf_all_p(tail(fs), r)
    } else {
        None
    }
}

/// Rewrite pass: for each label run starting a reload `(2 d 5 off)`, forward the agreed register when the fall-through
/// predecessor (if any) and every jump predecessor store the same register to the slot.
pub fn xa_be_x64_jrf_rw(iv: Val, i: Val, n: Val, pm: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let ins = al_vec_ref(iv, i);
        if ((head(ins) == 2) &&
            (nth(2, ins) == 5) &&
            (i > 0) &&
            (head(al_vec_ref(iv, al_wrap((i - 1)))) == 0)) {
            let ls = xa_be_x64_jrf_run_lbls(iv, al_wrap((i - 1)), None);
            let lstart = al_wrap((i - xa_list_len(ls)));
            let prev = (if (lstart > 0) { al_vec_ref(iv, al_wrap((lstart - 1))) } else { None });
            let falls = (pairp(prev) && (!al_truthy(&(xa_be_x64_jrf_term_p(prev)))));
            let ff = if al_truthy(&(falls)) {
                xa_be_x64_jrf_fact(iv, al_wrap((lstart - 1)), nth(3, ins))
            } else {
                None
            };
            let jf = xa_be_x64_jrf_label_facts(ls, pm, None);
            let r = (if al_eq(jf, sym("bad")) { None } else { (if al_truthy(&(falls)) { ff } else { (if pairp(jf) { head(jf) } else { None }) }) });
            if ((!r.is_none()) &&
                (!(al_eq(jf, sym("bad")))) &&
                al_truthy(&(xa_be_x64_jrf_all_p(jf, r))) &&
                (!(r == 4)) &&
                (!(r == 5)) &&
                (!(r == 11))) {
                xa_be_x64_jrf_rw(iv, al_wrap((i + 1)), n, pm, (if (r == nth(1, ins)) { acc } else { cons(vec![1, nth(1, ins), r], acc) }))
            } else {
                xa_be_x64_jrf_rw(iv, al_wrap((i + 1)), n, pm, cons(ins, acc))
            }
        } else {
            xa_be_x64_jrf_rw(iv, al_wrap((i + 1)), n, pm, cons(ins, acc))
        }
    }
}

/// Labels of the run of consecutive label instructions ending at index `j` (scanning backwards).
pub fn xa_be_x64_jrf_run_lbls(iv: Val, j: Val, acc: Val) -> Val {
    if ((j >= 0) && (head(al_vec_ref(iv, j)) == 0)) {
        xa_be_x64_jrf_run_lbls(iv, al_wrap((j - 1)), cons(nth(1, al_vec_ref(iv, j)), acc))
    } else {
        acc
    }
}

/// True when `ins` never falls through (unconditional jump, return or indirect jump). A `pause` is treated as
/// falling through, which only forgoes forwarding after an unreachable trap tail.
pub fn xa_be_x64_jrf_term_p(ins: Val) -> Val {
    match head(ins) {
        7 | 8 | 21 | 60 => {
            true
        }
        _ => {
            None
        }
    }
}

/// Concatenate the jump-predecessor facts of labels `ls`; 'bad when any label is non-local or has a bad fact.
pub fn xa_be_x64_jrf_label_facts(ls: Val, pm: Val, acc: Val) -> Val {
    if ls.is_none() {
        acc
    } else if (!al_truthy(&(xa_be_x64_peep_local_lbl_p(head(ls))))) {
        sym("bad")
    } else {
        let fs = pm.get(head(ls));
        if al_truthy(&(xa_be_x64_jrf_any_bad_p(fs))) {
            sym("bad")
        } else {
            xa_be_x64_jrf_label_facts(tail(ls), pm, xa_append_fast(fs, acc))
        }
    }
}

/// True when the fact list `fs` contains 'bad.
pub fn xa_be_x64_jrf_any_bad_p(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if al_eq(head(fs), sym("bad")) {
        true
    } else {
        xa_be_x64_jrf_any_bad_p(tail(fs))
    }
}

/// Join-reload forwarding over a function's IR.
pub fn xa_be_x64_join_reload_fwd(ir: Val) -> Val {
    let iv = xa_air_list_to_vec(ir);
    let n = iv.len();
    let lbl_pos = xa_be_x64_sh_lbl_pos(iv, 0, n, HashMap::new());
    let pm = xa_be_x64_jrf_preds(iv, 0, n, lbl_pos, HashMap::new());
    xa_be_x64_jrf_rw(iv, 0, n, pm, None)
}

/// True when `ins` is the 3-field instruction `(op a b)` over fixnum operands (no generic list equality).
pub fn xa_be_x64_rtc_ins3_p(ins: Val, op: Val, a: Val, b: Val) -> Val {
    ((head(ins) == op) && ((nth(1, ins) == a) && (nth(2, ins) == b)))
}

/// True for the MV-marker clear `mov qword gs:[224], 0`.
pub fn xa_be_x64_rtc_mv_clear_p(ins: Val) -> Val {
    ((head(ins) == 150) && ((nth(1, ins) == 224) && (nth(2, ins) == 0)))
}

/// Return the epilogue instructions starting `xs` (callee-saved restores from rbp slots, `mov rsp, rbp; pop rbp`)
/// when they end in `ret`, as `(cons epi-list rest-after-ret)`, else nil.
pub fn xa_be_x64_rtc_epi(xs: Val, k: Val, acc: Val) -> Val {
    if xs.is_none() {
        None
    } else if ((k < 5) &&
        (head(head(xs)) == 2) &&
        (nth(2, head(xs)) == 5) &&
        (nth(3, head(xs)) < 0) &&
        al_truthy(&({
            let r = nth(1, head(xs));
            ((r == 3) || ((r == 12) || ((r == 13) || ((r == 14) || (r == 15)))))
        }))) {
        xa_be_x64_rtc_epi(tail(xs), al_wrap((k + 1)), cons(head(xs), acc))
    } else if (al_truthy(&(xa_be_x64_rtc_ins3_p(head(xs), 1, 4, 5))) &&
        pairp(tail(xs)) &&
        (head(nth(1, xs)) == 19) &&
        (nth(1, nth(1, xs)) == 5) &&
        pairp(tail(tail(xs))) &&
        (head(nth(2, xs)) == 21)) {
        cons(reverse(cons(vec![19, 5], cons(vec![1, 4, 5], acc))), tail(tail(tail(xs))))
    } else {
        None
    }
}

/// One combined list scan deciding the steady-state peephole passes for a function, returned as a bit mask:
/// 1 a stub-hoisting candidate (a predicted-taken `cmp/test; jcc` targets a hoistable stub), 2 a convertible runtime
/// call-then-return, 4 an arena call or catch-frame push (stub hoisting declined), 8 a frame-address escape (rbp-based
/// `lea`) or catch-frame push (tail-call conversion declined).
pub fn xa_be_x64_steady_prescan(xs: Val, prev: Val, stubs: Val, jccs: Val, flags: Val) -> Val {
    if xs.is_none() {
        if (pairp(jccs) &&
            pairp(stubs) &&
            al_truthy(&(xa_air_sroa_any_in_p(jccs, xa_obj_x64_str_set(stubs, HashMap::new()))))) {
            (flags | 1)
        } else {
            flags
        }
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (op == 0) {
            xa_be_x64_steady_prescan(tail(xs), ins, if (al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins)))) &&
                    al_truthy(&(xa_be_x64_sh_stub_list_p(tail(xs), 0)))) {
                cons(nth(1, ins), stubs)
            } else {
                stubs
            }, jccs, flags)
        } else if (op == 5) {
            xa_be_x64_steady_prescan(tail(xs), ins, stubs, if (pairp(prev) &&
                    (xa_be_x64_sh_flag_src_mask(prev) >= 0) &&
                    al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(2, ins)))) &&
                    al_truthy(&(xa_be_x64_sh_hot_arm_p(prev, nth(1, ins))))) {
                cons(nth(2, ins), jccs)
            } else {
                jccs
            }, flags)
        } else if (op == 9) {
            let tgt = nth(1, ins);
            let f1 = (if ((!stringp(tgt)) || (!(string_find(tgt, "arena", 0) < 0))) { (flags | 4) } else { flags });
            let f2 = if (((f1 & 2) == 0) &&
                    al_truthy(&(xa_be_x64_tco_rt_ok_p(tgt))) &&
                    (!((xa_be_x64_rtc_epi(if (pairp(tail(xs)) && al_truthy(&(xa_be_x64_rtc_mv_clear_p(nth(1, xs))))) {
                        tail(tail(xs))
                    } else {
                        tail(xs)
                    }, 0, None)).is_none()))) {
                (f1 | 2)
            } else {
                f1
            };
            xa_be_x64_steady_prescan(tail(xs), ins, stubs, jccs, f2)
        } else if ((op == 71) && (nth(1, ins) == 208)) {
            xa_be_x64_steady_prescan(tail(xs), ins, stubs, jccs, (flags | 12))
        } else if al_truthy(&(xa_be_x64_sh_rbp_escape_p(ins))) {
            xa_be_x64_steady_prescan(tail(xs), ins, stubs, jccs, (flags | 12))
        } else {
            xa_be_x64_steady_prescan(tail(xs), ins, stubs, jccs, flags)
        }
    }
}

/// True when `ins` lets the frame address escape: an rbp-based `lea` (base or SIB index), a register copy of rbp other
/// than the teardown `mov rsp, rbp`, or rbp stored to memory or thread context.
pub fn xa_be_x64_sh_rbp_escape_p(ins: Val) -> Val {
    match head(ins) {
        14 => {
            (nth(2, ins) == 5)
        }
        148 => {
            ((nth(2, ins) == 5) || (nth(3, ins) == 5))
        }
        1 => {
            ((nth(2, ins) == 5) && (!(nth(1, ins) == 4)))
        }
        3 | 39 | 41 | 43 | 45 | 188 | 190 | 248 | 72 | 73 | 74 | 76 | 136 | 144 | 145 => {
            (nth(3, ins) == 5)
        }
        17 | 56 | 71 | 79 => {
            (nth(2, ins) == 5)
        }
        _ => {
            None
        }
    }
}

/// Run the steady-state peephole passes a prescan mask selected: stub hoisting (with join-reload forwarding), then
/// the runtime tail-call conversion. Declined wholesale when the frame pointer escapes (`l.fp.get`) and in sandbox or
/// module-less builds.
pub fn xa_be_x64_steady_peep(ir: Val, fr: Val, has_fp_get_p: Val, call_arity_m: Val, safe_min: Val, cmod_out: Val) -> Val {
    if (ir.is_none() ||
        al_truthy(&(has_fp_get_p)) ||
        cmod_out.is_none() ||
        al_truthy(&(xa_cmod_sandbox_p(cmod_out)))) {
        ir
    } else {
        let pf = xa_be_x64_steady_prescan(ir, None, None, None, 0);
        let ir1 = if (((pf & 1) == 1) && ((pf & 4) == 0)) {
            xa_be_x64_stub_hoist_run(ir, call_arity_m, safe_min)
        } else {
            ir
        };
        if (((pf & 2) == 2) &&
            ((pf & 8) == 0) &&
            (!(xa_be_x64_fr_alloca_base(fr) < 0)) &&
            al_truthy(&(xa_be_x64_rt_tailcall_any_p(ir1)))) {
            xa_be_x64_rt_tailcall(ir1, None)
        } else {
            ir1
        }
    }
}

/// Runtime helpers `xa-be-x64-rt-tailcall` may tail-jump to: single-value allocators whose only failure, out of
/// memory, is a fatal exit (shared with AArch64 TCO). Raising helpers (`rt_b_vec_ref`, `rt_add2`, ...)
/// stay calls so runtime backtraces preserve the calling frame.
pub fn xa_be_x64_tco_rt_ok_p(lbl: Val) -> Val {
    (stringp(lbl) && ((lbl == "rt_alloc") || ((lbl == "rt_alloc_slow") || (lbl == "rt_b_cons"))))
}

/// True when `xa-be-x64-rt-tailcall` would rewrite some call of `xs` (its first rewrite site is the first position
/// passing the same test), so a list without one is kept as is.
pub fn xa_be_x64_rt_tailcall_any_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&({
        let ins = head(xs);
        if (head(ins) == 9) {
            if al_truthy(&(xa_be_x64_tco_rt_ok_p(nth(1, ins)))) {
                {
                    let r1 = if (pairp(tail(xs)) && al_truthy(&(xa_be_x64_rtc_mv_clear_p(nth(1, xs))))) {
                        tail(tail(xs))
                    } else {
                        tail(xs)
                    };
                    (!((xa_be_x64_rtc_epi(r1, 0, None)).is_none()))
                }
            } else {
                None
            }
        } else {
            None
        }
    })) {
        true
    } else {
        xa_be_x64_rt_tailcall_any_p(tail(xs))
    }
}

/// Rewrite every eligible runtime call-then-return into a tail jump.
pub fn xa_be_x64_rt_tailcall(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        if ((head(ins) == 9) && al_truthy(&(xa_be_x64_tco_rt_ok_p(nth(1, ins))))) {
            let r1 = if (pairp(tail(xs)) && al_truthy(&(xa_be_x64_rtc_mv_clear_p(nth(1, xs))))) {
                tail(tail(xs))
            } else {
                tail(xs)
            };
            let ep = xa_be_x64_rtc_epi(r1, 0, None);
            if ep.is_none() {
                xa_be_x64_rt_tailcall(tail(xs), cons(ins, acc))
            } else {
                xa_be_x64_rt_tailcall(tail(ep), cons(vec![7, nth(1, ins)], xa_rev_prepend(head(ep), acc)))
            }
        } else {
            xa_be_x64_rt_tailcall(tail(xs), cons(ins, acc))
        }
    }
}

/// True when `ins` may grow the stack: a call, push, push-imm, `sub rsp`, `add rsp` with a negative or unknown
/// immediate, or any other instruction writing rsp (fail closed).
pub fn xa_be_x64_gs_grow_p(ins: Val) -> Val {
    let op = head(ins);
    match op {
        9 | 59 | 18 | 20 => {
            true
        }
        12 => {
            (nth(1, ins) == 4)
        }
        11 => {
            ((nth(1, ins) == 4) && (!(numberp(nth(2, ins)) && (nth(2, ins) >= 0))))
        }
        72 | 73 => {
            (nth(3, ins) == 4)
        }
        76 | 140 | 145 => {
            (nth(2, ins) == 4)
        }
        1 | 2 | 4 | 14 | 15 | 16 | 19 | 23 | 24 | 25 | 26 | 27 | 29 | 30 | 31 | 32 | 33 | 34 | 35 | 36 | 37 | 38 | 40 | 42 | 44 | 187 | 245 | 246 | 247 | 56 | 57 | 58 | 61 | 62 | 67 | 69 | 70 | 77 | 78 | 189 | 80 | 84 | 93 | 120 | 132 | 135 | 137 | 183 | 138 | 207 | 139 | 141 | 143 | 148 | 163 | 177 | 260 | 261 | 266 | 271 | 272 => {
            (nth(1, ins) == 4)
        }
        _ => {
            None
        }
    }
}

/// Worklist walk over instruction indices reachable from the entry without crossing a frame push `(18 5)`: true when
/// none of them grows the stack and every transfer is understood (body labels, external error/tail exits, returns).
// local
// !unique: seen: !map
fn xa_be_x64_gs_reach_ok_p(iv: Val, n: Val, lbl_pos: Val, wl: Val, seen: HashMap<Val, Val>, budget: Val) -> Val {
    if wl.is_none() {
        true
    } else if seen.contains_key(head(wl)) {
        xa_be_x64_gs_reach_ok_p(iv, n, lbl_pos, tail(wl), seen, budget)
    } else {
        xa_be_x64_gs_reach_walk(iv, n, lbl_pos, xa_be_x64_sh_path_body(iv, n, head(wl)), tail(wl), map_put(seen, head(wl), true), budget)
    }
}

/// Straight-line part of `xa-be-x64-gs-reach-ok-p` from index `i`; a label already covered ends the path.
// local
// !unique: seen: !map
fn xa_be_x64_gs_reach_walk(iv: Val, n: Val, lbl_pos: Val, i: Val, wl: Val, seen: HashMap<Val, Val>, budget: Val) -> Val {
    if ((budget <= 0) || (i >= n)) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let op = head(ins);
        let b1 = al_wrap((budget - 1));
        if (op == 0) {
            if seen.contains_key(i) {
                xa_be_x64_gs_reach_ok_p(iv, n, lbl_pos, wl, seen, b1)
            } else {
                xa_be_x64_gs_reach_walk(iv, n, lbl_pos, al_wrap((i + 1)), wl, map_put(seen, i, true), b1)
            }
        } else if al_truthy(&(xa_be_x64_gs_push_rbp_p(ins))) {
            xa_be_x64_gs_reach_ok_p(iv, n, lbl_pos, wl, seen, b1)
        } else if al_truthy(&(xa_be_x64_gs_grow_p(ins))) {
            None
        } else if ((op == 5) || (op == 6)) {
            let tgt = nth(2, ins);
            let ti = lbl_pos.get(tgt);
            if (!ti.is_none()) {
                xa_be_x64_gs_reach_walk(iv, n, lbl_pos, al_wrap((i + 1)), cons(ti, wl), seen, b1)
            } else if al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt))) {
                None
            } else {
                xa_be_x64_gs_reach_walk(iv, n, lbl_pos, al_wrap((i + 1)), wl, seen, b1)
            }
        } else if ((op == 7) || (op == 8)) {
            let tgt = nth(1, ins);
            let ti = lbl_pos.get(tgt);
            if (!ti.is_none()) {
                xa_be_x64_gs_reach_ok_p(iv, n, lbl_pos, cons(ti, wl), seen, b1)
            } else if al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt))) {
                None
            } else {
                xa_be_x64_gs_reach_ok_p(iv, n, lbl_pos, wl, seen, b1)
            }
        } else if ((op == 21) || ((op == 75) && al_truthy(&(xa_be_x64_sh_pause_exit_p(iv, i))))) {
            xa_be_x64_gs_reach_ok_p(iv, n, lbl_pos, wl, seen, b1)
        } else if (op == 60) {
            None
        } else {
            xa_be_x64_gs_reach_walk(iv, n, lbl_pos, al_wrap((i + 1)), wl, seen, b1)
        }
    }
}

/// Collect the indices of every frame push `(18 5)` in `iv`, requiring each to be followed by `mov rbp, rsp`;
/// returns -1 on a malformed frame push.
pub fn xa_be_x64_gs_pushes(iv: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else if al_truthy(&(xa_be_x64_gs_push_rbp_p(al_vec_ref(iv, i)))) {
        if ((al_wrap((i + 1)) < n) &&
            al_truthy(&(xa_be_x64_rtc_ins3_p(al_vec_ref(iv, al_wrap((i + 1))), 1, 5, 4)))) {
            xa_be_x64_gs_pushes(iv, al_wrap((i + 1)), n, cons(i, acc))
        } else {
            -1
        }
    } else {
        xa_be_x64_gs_pushes(iv, al_wrap((i + 1)), n, acc)
    }
}

/// True when the flags register is dead at index `i`: every forward path rewrites RFLAGS before a conditional
/// branch, cmov, setcc or carry use reads them (bounded; unknown transfers fail closed).
// local
// !unique: seen: !map
fn xa_be_x64_gs_flags_dead_p(iv: Val, n: Val, lbl_pos: Val, wl: Val, seen: HashMap<Val, Val>, budget: Val) -> Val {
    if wl.is_none() {
        true
    } else if seen.contains_key(head(wl)) {
        xa_be_x64_gs_flags_dead_p(iv, n, lbl_pos, tail(wl), seen, budget)
    } else {
        xa_be_x64_gs_flags_walk(iv, n, lbl_pos, xa_be_x64_sh_path_body(iv, n, head(wl)), tail(wl), map_put(seen, head(wl), true), budget)
    }
}

/// Straight-line part of `xa-be-x64-gs-flags-dead-p` from index `i`; a label already covered ends the path.
// local
// !unique: seen: !map
fn xa_be_x64_gs_flags_walk(iv: Val, n: Val, lbl_pos: Val, i: Val, wl: Val, seen: HashMap<Val, Val>, budget: Val) -> Val {
    if ((budget <= 0) || (i >= n)) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let op = head(ins);
        let b1 = al_wrap((budget - 1));
        if (op == 0) {
            if seen.contains_key(i) {
                xa_be_x64_gs_flags_dead_p(iv, n, lbl_pos, wl, seen, b1)
            } else {
                xa_be_x64_gs_flags_walk(iv, n, lbl_pos, al_wrap((i + 1)), wl, map_put(seen, i, true), b1)
            }
        } else if ((op == 51) || (op == 191) || (op == 267)) {
            xa_be_x64_gs_flags_walk(iv, n, lbl_pos, al_wrap((i + 1)), wl, seen, b1)
        } else if ((op == 5) || (op == 6) || (op == 60)) {
            None
        } else if ((op == 7) || (op == 8)) {
            let tgt = nth(1, ins);
            let ti = lbl_pos.get(tgt);
            if (!ti.is_none()) {
                xa_be_x64_gs_flags_dead_p(iv, n, lbl_pos, cons(ti, wl), seen, b1)
            } else if al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt))) {
                None
            } else {
                xa_be_x64_gs_flags_dead_p(iv, n, lbl_pos, wl, seen, b1)
            }
        } else if ((op == 21) || ((op == 75) && al_truthy(&(xa_be_x64_sh_pause_exit_p(iv, i))))) {
            xa_be_x64_gs_flags_dead_p(iv, n, lbl_pos, wl, seen, b1)
        } else {
            let u = xa_be_x64_lv_step(ins, 0, None, None, None, 61759);
            let a = xa_be_x64_lv_step(ins, 131071, None, None, None, 61759);
            if (!((u & 65536) == 0)) {
                None
            } else if ((a & 65536) == 0) {
                xa_be_x64_gs_flags_dead_p(iv, n, lbl_pos, wl, seen, b1)
            } else {
                xa_be_x64_gs_flags_walk(iv, n, lbl_pos, al_wrap((i + 1)), wl, seen, b1)
            }
        }
    }
}

/// True when r11 and RFLAGS are dead at every frame-push index in `ps`.
pub fn xa_be_x64_gs_clobber_ok_p(ps: Val, iv: Val, n: Val, lbl_pos: Val) -> Val {
    if ps.is_none() {
        true
    } else {
        let lc = xa_be_x64_gs_local_clobber(iv, head(ps), n, None, None, 24);
        if al_eq(lc, sym("live")) {
            None
        } else if ((!(al_eq(lc, sym("dead")))) &&
            (!(al_truthy(&(xa_be_x64_sh_dead_p(iv, n, lbl_pos, sym("reg"), 11, None, vec![head(ps)], HashMap::new(), 512)))))) {
            None
        } else if ((!(al_eq(lc, sym("dead")))) &&
            (!(al_truthy(&(xa_be_x64_gs_flags_dead_p(iv, n, lbl_pos, vec![head(ps)], HashMap::new(), 512)))))) {
            None
        } else {
            xa_be_x64_gs_clobber_ok_p(tail(ps), iv, n, lbl_pos)
        }
    }
}

/// Straight-line r11/RFLAGS check from frame push index `i`: 'dead once both are written before any read, 'live on a
/// read first, 'unknown at control flow, a label or after `k` instructions (the caller then runs the CFG walks).
pub fn xa_be_x64_gs_local_clobber(iv: Val, i: Val, n: Val, r11_done: Val, fl_done: Val, k: Val) -> Val {
    if ((i >= n) || (k <= 0)) {
        sym("unknown")
    } else {
        let ins = al_vec_ref(iv, i);
        let op = head(ins);
        if al_truthy(&({
            match op {
                0 | 5 | 6 | 7 | 8 | 21 | 51 | 191 | 267 | 60 | 75 => {
                    true
                }
                _ => {
                    None
                }
            }
        })) {
            sym("unknown")
        } else {
            let u = xa_be_x64_lv_step(ins, 0, None, None, None, 61759);
            let a = xa_be_x64_lv_step(ins, 131071, None, None, None, 61759);
            if ((!al_truthy(&(r11_done))) && (!((u & 2048) == 0))) {
                sym("live")
            } else if ((!al_truthy(&(fl_done))) && (!((u & 65536) == 0))) {
                sym("live")
            } else {
                let r1 = (if al_truthy(&(r11_done)) { r11_done } else { ((a & 2048) == 0) });
                let f1 = (if al_truthy(&(fl_done)) { fl_done } else { ((a & 65536) == 0) });
                if (al_truthy(&(r1)) && al_truthy(&(f1))) {
                    sym("dead")
                } else {
                    xa_be_x64_gs_local_clobber(iv, al_wrap((i + 1)), n, r1, f1, al_wrap((k - 1)))
                }
            }
        }
    }
}

/// Rebuild `iv` from index `i` (dropping the entry guard at `g0 .. g0 + 2`) with the fast guard before each frame push.
pub fn xa_be_x64_gs_rebuild(iv: Val, i: Val, n: Val, g0: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else if ((i >= g0) && (i < al_wrap((g0 + 3)))) {
        xa_be_x64_gs_rebuild(iv, al_wrap((i + 1)), n, g0, acc)
    } else if al_truthy(&(xa_be_x64_gs_push_rbp_p(al_vec_ref(iv, i)))) {
        xa_be_x64_gs_rebuild(iv, al_wrap((i + 1)), n, g0, cons(
            al_vec_ref(iv, i),
            cons(vec![5, "be", "rt_sb_stack_err"], cons(vec![22, 4, 11], cons(vec![70, 11, 504], acc)))
        ))
    } else {
        xa_be_x64_gs_rebuild(iv, al_wrap((i + 1)), n, g0, cons(al_vec_ref(iv, i), acc))
    }
}

/// Cheap list precheck for guard sinking: the entry labels are followed by the fast guard, something other than the
/// frame push comes next, and some frame push exists later.
pub fn xa_be_x64_gs_precheck(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(head(xs)) == 0) {
        xa_be_x64_gs_precheck(tail(xs))
    } else {
        if pairp(tail(xs)) {
            if pairp(tail(tail(xs))) {
                if pairp(tail(tail(tail(xs)))) {
                    if al_truthy(&(xa_be_x64_gs_fast_guard_p(head(xs), nth(1, xs), nth(2, xs)))) {
                        if (!(al_truthy(&(xa_be_x64_gs_push_rbp_p(nth(3, xs)))))) {
                            xa_be_x64_gs_has_push_p(tail(tail(tail(xs))))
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

/// True when `xs` contains a frame push `(18 5)`.
pub fn xa_be_x64_gs_has_push_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&(xa_be_x64_gs_push_rbp_p(head(xs)))) {
        true
    } else {
        xa_be_x64_gs_has_push_p(tail(xs))
    }
}

/// True for a frame push `push rbp` `(18 5)`.
pub fn xa_be_x64_gs_push_rbp_p(ins: Val) -> Val {
    ((head(ins) == 18) && (nth(1, ins) == 5))
}

/// True when `a b c` are the 3-instruction fast stack guard `mov r11, gs:[504]; cmp rsp, r11; jbe rt_sb_stack_err`.
pub fn xa_be_x64_gs_fast_guard_p(a: Val, b: Val, c: Val) -> Val {
    if al_truthy(&(xa_be_x64_rtc_ins3_p(a, 70, 11, 504))) {
        if al_truthy(&(xa_be_x64_rtc_ins3_p(b, 22, 4, 11))) {
            ((head(c) == 5) && ((nth(2, c) == "rt_sb_stack_err") && (nth(1, c) == "be")))
        } else {
            None
        }
    } else {
        None
    }
}

/// Index of the first non-label instruction of `iv` from `i`.
pub fn xa_be_x64_gs_skip_lbls(iv: Val, i: Val, n: Val) -> Val {
    if ((i < n) && (head(al_vec_ref(iv, i)) == 0)) {
        xa_be_x64_gs_skip_lbls(iv, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// Sink a function's entry fast guard onto its frame pushes when that leaves some path guard-free (outside sandbox
/// builds); otherwise return `ir` unchanged.
pub fn xa_be_x64_guard_sink(ir: Val, cmod: Val) -> Val {
    if (ir.is_none() ||
        cmod.is_none() ||
        al_truthy(&(xa_cmod_sandbox_p(cmod))) ||
        (!al_truthy(&(xa_be_x64_gs_precheck(ir))))) {
        ir
    } else if al_truthy(&(xa_be_x64_gs_traps_only_p(ir))) {
        xa_be_x64_gs_sink_list(ir, None, None)
    } else {
        xa_be_x64_guard_sink_cfg(ir)
    }
}

/// True when every stack-growing instruction of `xs` sits inside a trap frame `push rbp; mov rbp, rsp; call trap;
/// pause` (a frameless function whose only growth is its noreturn trap paths): there r11 and RFLAGS are dead at the
/// frame push (the trap call clobbers both and never returns), so the guard moves without any CFG walk.
pub fn xa_be_x64_gs_traps_only_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if al_truthy(&(xa_be_x64_gs_push_rbp_p(head(xs)))) {
        if al_truthy(&(xa_be_x64_fgs_trap_frame_p(xs))) {
            xa_be_x64_gs_traps_only_p(tail(tail(tail(tail(xs)))))
        } else {
            None
        }
    } else if al_truthy(&(xa_be_x64_gs_grow_p(head(xs)))) {
        None
    } else {
        xa_be_x64_gs_traps_only_p(tail(xs))
    }
}

/// True when `xs` starts with a trap frame `(18 5) (1 5 4) (9 trap) (75)` calling a noreturn runtime trap.
pub fn xa_be_x64_fgs_trap_frame_p(xs: Val) -> Val {
    if pairp(tail(xs)) {
        if al_truthy(&(xa_be_x64_rtc_ins3_p(nth(1, xs), 1, 5, 4))) {
            if pairp(tail(tail(xs))) {
                if (head(nth(2, xs)) == 9) {
                    if al_truthy(&(xa_be_x64_gcd_noreturn_lbl_p(nth(1, nth(2, xs))))) {
                        (pairp(tail(tail(tail(xs)))) && (head(nth(3, xs)) == 75))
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

/// Rebuild list `xs` without its entry guard (the first one seen, after the entry labels) and with the fast guard in
/// front of every frame push, onto reversed `acc`.
pub fn xa_be_x64_gs_sink_list(xs: Val, dropped: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if ((!al_truthy(&(dropped))) && (head(head(xs)) == 70)) {
        xa_be_x64_gs_sink_list(tail(tail(tail(xs))), true, acc)
    } else if al_truthy(&(xa_be_x64_gs_push_rbp_p(head(xs)))) {
        xa_be_x64_gs_sink_list(tail(xs), dropped, cons(
            head(xs),
            cons(vec![5, "be", "rt_sb_stack_err"], cons(vec![22, 4, 11], cons(vec![70, 11, 504], acc)))
        ))
    } else {
        xa_be_x64_gs_sink_list(tail(xs), dropped, cons(head(xs), acc))
    }
}

/// Guard sinking for functions with framed regions: CFG walks prove that no stack growth is reachable before a frame
/// push and that r11 and RFLAGS are dead at every frame push.
pub fn xa_be_x64_guard_sink_cfg(ir: Val) -> Val {
    if ir.is_none() {
        ir
    } else {
        let iv = xa_air_list_to_vec(ir);
        let n = iv.len();
        let g0 = xa_be_x64_gs_skip_lbls(iv, 0, n);
        if (!((al_wrap((g0 + 3)) < n) &&
            al_truthy(&(xa_be_x64_gs_fast_guard_p(al_vec_ref(iv, g0), al_vec_ref(iv, al_wrap((g0 + 1))), al_vec_ref(iv, al_wrap((g0 + 2)))))) &&
            (!(al_truthy(&(xa_be_x64_gs_push_rbp_p(al_vec_ref(iv, al_wrap((g0 + 3)))))))))) {
            ir
        } else {
            let ps = xa_be_x64_gs_pushes(iv, al_wrap((g0 + 3)), n, None);
            if ((!pairp(ps)) || (xa_list_len(ps) > 64)) {
                ir
            } else {
                let lbl_pos = xa_be_x64_sh_body_lbl_pos(iv, al_wrap((g0 + 3)), n, HashMap::new());
                if (al_truthy(&(xa_be_x64_gs_reach_ok_p(iv, n, lbl_pos, vec![al_wrap((g0 + 3))], HashMap::new(), 4096))) &&
                    al_truthy(&(xa_be_x64_gs_clobber_ok_p(ps, iv, n, lbl_pos)))) {
                    xa_be_x64_gs_rebuild(iv, 0, n, g0, None)
                } else {
                    ir
                }
            }
        }
    }
}

/// Counts the `(blk-ref name ...)` operands naming each block anywhere in the worklist of operand trees, so a block
/// reached by any branch, switch arm or handler edge other than the one being examined is never treated as single-entry.
// local
fn xa_be_x64_nzc_refs(stk: Val, m: Val) -> Val {
    if stk.is_none() {
        m
    } else if (!pairp(head(stk))) {
        xa_be_x64_nzc_refs(tail(stk), m)
    } else if (al_eq(head(head(stk)), sym("blk-ref")) && pairp(tail(head(stk)))) {
        let nm = nth(1, head(stk));
        xa_be_x64_nzc_refs(cons(tail(tail(head(stk))), tail(stk)), map_put(m, nm, al_wrap(((if m.contains_key(nm) { m.get(nm) } else { 0 }) + 1))))
    } else {
        xa_be_x64_nzc_refs(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), m)
    }
}

/// Pushes every instruction's and terminator's args of blocks i..n-1 onto acc, the worklist xa-be-x64-nzc-refs scans.
// local
fn xa_be_x64_nzc_all_forms(blks: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let b = xa_air_v_blk_at(blks, i);
        let insts = xa_air_blk_insts(b);
        let tm = xa_air_blk_term(b);
        xa_be_x64_nzc_all_forms(blks, al_wrap((i + 1)), n, xa_be_x64_nzc_insts_forms(insts, 0, xa_air_v_ninsts(insts), (if tm.is_none() { acc } else { cons(xa_air_term_args(tm), acc) })))
    }
}

/// Pushes the operand lists of instructions i..n-1 of one block onto acc.
// local
fn xa_be_x64_nzc_insts_forms(insts: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_be_x64_nzc_insts_forms(insts, al_wrap((i + 1)), n, cons(xa_air_inst_args(xa_air_v_inst_at(insts, i)), acc))
    }
}

/// Maps every single-destination instruction's SSA name to that instruction (AIR-L defines each name once).
// local
fn xa_be_x64_nzc_defs(blks: Val, i: Val, n: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i));
        xa_be_x64_nzc_defs(blks, al_wrap((i + 1)), n, xa_be_x64_nzc_defs_insts(insts, 0, xa_air_v_ninsts(insts), m))
    }
}

/// Adds the single-destination definitions of instructions i..n-1 to m.
// local
fn xa_be_x64_nzc_defs_insts(insts: Val, i: Val, n: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let ds = xa_air_inst_dsts(ins);
        xa_be_x64_nzc_defs_insts(insts, al_wrap((i + 1)), n, if (pairp(ds) && tail(ds).is_none()) {
            map_put(m, xa_air_v_dst_name(head(ds)), ins)
        } else {
            m
        })
    }
}

/// Splits an `l.ne`/`l.eq` of an i64 variable and an integer immediate (either order) into (var-name . k), else nil.
// local
fn xa_be_x64_nzc_var_imm(args: Val, valtbl: Val) -> Val {
    let a = nth(0, args);
    let b = nth(1, args);
    if (al_eq(xa_air_v_op_tag(a), sym("var")) &&
        al_eq(xa_air_v_op_tag(b), sym("imm-i")) &&
        ((xa_air_v_op_type(a, valtbl)).to_string() == "i64")) {
        cons(xa_air_v_op_arg1(a), xa_air_v_op_arg1(b))
    } else if (al_eq(xa_air_v_op_tag(b), sym("var")) &&
        al_eq(xa_air_v_op_tag(a), sym("imm-i")) &&
        ((xa_air_v_op_type(b, valtbl)).to_string() == "i64")) {
        cons(xa_air_v_op_arg1(b), xa_air_v_op_arg1(a))
    } else {
        None
    }
}

/// True when `v` is `(l.val.bits p)` of a proven fixnum `p` (low 3 bits zero, so `v != 0` iff `(v >> 3) != 0`).
// local
fn xa_be_x64_nzc_fix_bits_p(v: Val, defs: Val, valtbl: Val) -> Val {
    let vd = defs.get(v);
    let vargs = if ((!vd.is_none()) && (xa_air_inst_op(vd).to_string() == "l.val.bits")) {
        xa_air_inst_args(vd)
    } else {
        None
    };
    let p = if (pairp(vargs) && al_eq(xa_air_v_op_tag(head(vargs)), sym("var"))) {
        xa_air_v_op_arg1(head(vargs))
    } else {
        None
    };
    let vt = (if p.is_none() { None } else { valtbl.get(p) });
    let fs = (if pairp(vt) { nth(2, vt) } else { None });
    let pd = (if p.is_none() { None } else { defs.get(p) });
    if (!p.is_none()) {
        al_or(
            xa_air_v_has_fact_p(fs, "fix"),
            || ((!pd.is_none()) && (xa_air_inst_op(pd).to_string() == "l.fix.word"))
        )
    } else {
        None
    }
}

/// True when i64 instruction `ins` computes zero exactly when var v equals k: `v ^ k`, `v - k`, `v + (-k)`,
/// `~v` for k = -1, or `(l.sar v 3)` when `v-fix-p` proves low 3 bits of `v` zero (`k = 0`).
// local
fn xa_be_x64_nzc_diff_p(ins: Val, v: Val, k: Val, v_fix_p: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    let a = nth(0, args);
    let b = nth(1, args);
    let a_v = (al_eq(xa_air_v_op_tag(a), sym("var")) && (xa_air_v_op_arg1(a) == v));
    let b_v = (al_eq(xa_air_v_op_tag(b), sym("var")) && (xa_air_v_op_arg1(b) == v));
    let a_k = (al_eq(xa_air_v_op_tag(a), sym("imm-i")) && (xa_air_v_op_arg1(a) == k));
    let b_k = (al_eq(xa_air_v_op_tag(b), sym("imm-i")) && (xa_air_v_op_arg1(b) == k));
    if (!(xa_air_v_param_type(head(xa_air_inst_dsts(ins))).to_string() == "i64")) {
        None
    } else if (op == "l.xor") {
        al_or(
            (if al_truthy(&(a_v)) { b_k } else { None }),
            || (if al_truthy(&(b_v)) { a_k } else { None })
        )
    } else if (op == "l.sub") {
        (if al_truthy(&(a_v)) { b_k } else { None })
    } else if (op == "l.add") {
        al_or(
            if al_truthy(&(a_v)) {
                (al_eq(xa_air_v_op_tag(b), sym("imm-i")) && ((xa_air_v_op_arg1(b) + k) == 0))
            } else {
                None
            },
            || if al_truthy(&(b_v)) {
                (al_eq(xa_air_v_op_tag(a), sym("imm-i")) && ((xa_air_v_op_arg1(a) + k) == 0))
            } else {
                None
            }
        )
    } else if (op == "l.not") {
        (if al_truthy(&(a_v)) { (k == -1) } else { None })
    } else if (op == "l.sar") {
        if al_truthy(&(v_fix_p)) {
            if al_truthy(&(a_v)) {
                (al_eq(xa_air_v_op_tag(b), sym("imm-i")) && (xa_air_v_op_arg1(b) == 3))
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

/// Scans the instructions of a single-entry block in which v != k holds, adding to res the destination of each i64
/// `l.ctz` whose operand is v (k = 0) or an earlier value of the block that is zero only when v = k.
// local
fn xa_be_x64_nzc_scan(insts: Val, i: Val, n: Val, v: Val, k: Val, v_fix_p: Val, nzs: Val, res: Val) -> Val {
    if (i >= n) {
        res
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let d = (if (pairp(ds) && tail(ds).is_none()) { head(ds) } else { None });
        let args = xa_air_inst_args(ins);
        let a = (if pairp(args) { head(args) } else { None });
        if d.is_none() {
            xa_be_x64_nzc_scan(insts, al_wrap((i + 1)), n, v, k, v_fix_p, nzs, res)
        } else if ((xa_air_inst_op(ins).to_string() == "l.ctz") &&
            al_eq(xa_air_v_op_tag(a), sym("var")) &&
            (xa_air_v_param_type(d).to_string() == "i64") &&
            nzs.contains_key(xa_air_v_op_arg1(a))) {
            xa_be_x64_nzc_scan(insts, al_wrap((i + 1)), n, v, k, v_fix_p, nzs, map_put(res, xa_air_v_dst_name(d), true))
        } else if al_truthy(&(xa_be_x64_nzc_diff_p(ins, v, k, v_fix_p))) {
            xa_be_x64_nzc_scan(insts, al_wrap((i + 1)), n, v, k, v_fix_p, map_put(nzs, xa_air_v_dst_name(d), true), res)
        } else {
            xa_be_x64_nzc_scan(insts, al_wrap((i + 1)), n, v, k, v_fix_p, nzs, res)
        }
    }
}

/// For block i ending in `br c T F` with c = `v != k` (or `v == k`), scans the arm where v != k when that arm is not
/// the entry block, is not the other arm too, and has exactly one incoming reference (this branch).
// local
fn xa_be_x64_nzc_blk(blks: Val, i: Val, defs: Val, refs: Val, valtbl: Val, entry: Val, res: Val) -> Val {
    let tm = xa_air_blk_term(xa_air_v_blk_at(blks, i));
    let targs = (if (!tm.is_none()) { xa_air_term_args(tm) } else { None });
    let c = (if pairp(targs) { head(targs) } else { None });
    let cdef = if ((!tm.is_none()) &&
            (xa_air_term_op(tm).to_string() == "br") &&
            al_eq(xa_air_v_op_tag(c), sym("var")) &&
            defs.contains_key(xa_air_v_op_arg1(c))) {
        defs.get(xa_air_v_op_arg1(c))
    } else {
        None
    };
    let cop = (if cdef.is_none() { "" } else { xa_air_inst_op(cdef).to_string() });
    let vk = if ((cop == "l.ne") || (cop == "l.eq")) {
        xa_be_x64_nzc_var_imm(xa_air_inst_args(cdef), valtbl)
    } else {
        None
    };
    let tn = (if vk.is_none() { None } else { xa_air_v_op_arg1(nth(1, targs)) });
    let fn_ = (if vk.is_none() { None } else { xa_air_v_op_arg1(nth(2, targs)) });
    let sn = (if (cop == "l.ne") { tn } else { fn_ });
    if (vk.is_none() ||
        (!stringp(tn)) ||
        (!stringp(fn_)) ||
        (tn == fn_) ||
        (sn == entry) ||
        (!refs.contains_key(sn)) ||
        (!(refs.get(sn) == 1))) {
        res
    } else {
        xa_be_x64_nzc_target(blks, 0, xa_air_v_nblks(blks), sn, head(vk), tail(vk), (if (tail(vk) == 0) { xa_be_x64_nzc_fix_bits_p(head(vk), defs, valtbl) } else { None }), res)
    }
}

/// Finds block sn and scans it with v != k known (an initial nonzero set {v} when k = 0).
// local
fn xa_be_x64_nzc_target(blks: Val, j: Val, n: Val, sn: Val, v: Val, k: Val, v_fix_p: Val, res: Val) -> Val {
    if (j >= n) {
        res
    } else if (xa_air_blk_name(xa_air_v_blk_at(blks, j)) == sn) {
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blks, j));
        xa_be_x64_nzc_scan(insts, 0, xa_air_v_ninsts(insts), v, k, v_fix_p, (if (k == 0) { map_put(HashMap::new(), v, true) } else { HashMap::new() }), res)
    } else {
        xa_be_x64_nzc_target(blks, al_wrap((j + 1)), n, sn, v, k, v_fix_p, res)
    }
}

/// Applies xa-be-x64-nzc-blk to blocks i..n-1.
// local
fn xa_be_x64_nzc_blks(blks: Val, i: Val, n: Val, defs: Val, refs: Val, valtbl: Val, entry: Val, res: Val) -> Val {
    if (i >= n) {
        res
    } else {
        xa_be_x64_nzc_blks(blks, al_wrap((i + 1)), n, defs, refs, valtbl, entry, xa_be_x64_nzc_blk(blks, i, defs, refs, valtbl, entry, res))
    }
}

/// True when some instruction of blocks i..n-1 is an `l.ctz` (so functions without one skip the analysis).
// local
fn xa_be_x64_nzc_has_ctz_p(blks: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_be_x64_nzc_insts_ctz_p(xa_air_blk_insts(xa_air_v_blk_at(blks, i)), 0, xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(blks, i)))))) {
        true
    } else {
        xa_be_x64_nzc_has_ctz_p(blks, al_wrap((i + 1)), n)
    }
}

/// True when one of instructions i..n-1 is an `l.ctz`.
// local
fn xa_be_x64_nzc_insts_ctz_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if ((xa_air_inst_op(xa_air_v_inst_at(insts, i))).to_string() == "l.ctz") {
        true
    } else {
        xa_be_x64_nzc_insts_ctz_p(insts, al_wrap((i + 1)), n)
    }
}

/// Map of the `l.ctz` destinations whose i64 operand is nonzero on every path: the ctz sits in the sole successor
/// reached when a dominating `v != k` branch holds, and its operand is v (k = 0) or a value zero only at v = k.
/// Returns nil for functions without l.ctz. The x86-64 backend then emits a bare tzcnt (op 189).
pub fn xa_be_x64_nz_ctz_map(air_fn: Val) -> Val {
    let blks = xa_air_fn_blocks(air_fn);
    let n = xa_air_v_nblks(blks);
    if ((n == 0) || (!(al_truthy(&(xa_be_x64_nzc_has_ctz_p(blks, 0, n)))))) {
        None
    } else {
        let refs = xa_be_x64_nzc_refs(xa_be_x64_nzc_all_forms(blks, 0, n, None), HashMap::new());
        let defs = xa_be_x64_nzc_defs(blks, 0, n, HashMap::new());
        xa_be_x64_nzc_blks(blks, 0, n, defs, refs, xa_air_fn_valtbl(air_fn), xa_air_blk_name(xa_air_v_blk_at(blks, 0)), HashMap::new())
    }
}

/// True when ctx (slot 14, xa-be-x64-nz-ctz-map) proves the source of the `l.ctz` with destination d0 nonzero.
pub fn xa_be_x64_nz_ctz_p(ctx: Val, d0: Val) -> Val {
    let m = (if (ctx.len() > 14) { al_at(ctx, 14) } else { None });
    ((!m.is_none()) && m.contains_key(xa_air_v_dst_name(d0)))
}

/// MIR ALU opcode (23 add, 24 sub, 25 or, 26 and, 27 xor) of an i64 combine whose one operand is var w (the left
/// one for sub), or 0.
// local
fn xa_be_x64_rmw_op(ins: Val, w: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    let a = nth(0, args);
    let b = nth(1, args);
    let a_w = (al_eq(xa_air_v_op_tag(a), sym("var")) && (xa_air_v_op_arg1(a) == w));
    let b_w = (al_eq(xa_air_v_op_tag(b), sym("var")) && (xa_air_v_op_arg1(b) == w));
    let code = (if (op == "l.add") { 23 } else { (if (op == "l.sub") { 24 } else { (if (op == "l.or") { 25 } else { (if (op == "l.and") { 26 } else { (if (op == "l.xor") { 27 } else { 0 }) }) }) }) });
    if ((code == 0) || (al_truthy(&(a_w)) && al_truthy(&(b_w)))) {
        0
    } else if (code == 24) {
        if al_truthy(&(a_w)) {
            24
        } else {
            0
        }
    } else if (al_truthy(&(a_w)) || al_truthy(&(b_w))) {
        code
    } else {
        0
    }
}

/// True for the AIR-L ops that may sit between the fused load and its combine: register-only and unable to trap,
/// store or call, so delaying the load past them changes nothing.
// local
fn xa_be_x64_rmw_pure_p(ins: Val) -> Val {
    xa_air_rt_in_list_p(
        xa_air_inst_op(ins).to_string(),
        vec![
            "l.add",
            "l.sub",
            "l.mul",
            "l.and",
            "l.or",
            "l.xor",
            "l.shl",
            "l.shr",
            "l.sar",
            "l.not",
            "l.neg",
            "l.ctz",
            "l.clz",
            "l.popcnt",
            "l.eq",
            "l.ne",
            "l.lt",
            "l.le",
            "l.gt",
            "l.ge",
            "l.ult",
            "l.ule",
            "l.ugt",
            "l.uge",
            "l.zext",
            "l.sext",
            "l.trunc"
        ]
    )
}

/// Index of the combine using w within the next `fuel` instructions after i (all pure until then), or -1.
// local
fn xa_be_x64_rmw_find_op(insts: Val, k: Val, n: Val, w: Val, fuel: Val) -> Val {
    if ((k >= n) || (fuel <= 0)) {
        -1
    } else if (xa_be_x64_rmw_op(xa_air_v_inst_at(insts, k), w) > 0) {
        k
    } else if al_truthy(&(xa_be_x64_rmw_pure_p(xa_air_v_inst_at(insts, k)))) {
        xa_be_x64_rmw_find_op(insts, al_wrap((k + 1)), n, w, al_wrap((fuel - 1)))
    } else {
        -1
    }
}

/// GPR of var operand o under the function's allocation, or -1 when it is not a register-resident var.
// local
fn xa_be_x64_rmw_gpr(o: Val, ctx: Val) -> Val {
    if al_eq(xa_air_v_op_tag(o), sym("var")) {
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(o), al_at(ctx, 2), al_at(ctx, 3), al_at(ctx, 4)))
    } else {
        -1
    }
}

/// True when `ins` is a plain i64 `l.load`/`l.store` whose first two non-type operands are vars named p and o.
// local
fn xa_be_x64_rmw_mem_p(ins: Val, opname: Val, p: Val, o: Val) -> Val {
    let args = xa_air_inst_args(ins);
    (
        (xa_air_inst_op(ins).to_string() == opname) &&
        (
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) &&
            (
                (xa_air_v_op_arg1(head(args)).to_string() == "i64") &&
                (
                    al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(2, args)), sym("var")) &&
                        (
                            p.is_none() ||
                            ((xa_air_v_op_arg1(nth(1, args)) == p) && (xa_air_v_op_arg1(nth(2, args)) == o))
                        )
                    )
                )
            )
        )
    )
}

/// Records one fusible triple starting at load index i of a block in m: the load and combine are skipped and the
/// store becomes `(op [b+i], x)`. Requires single-use i64 results, the combine directly before the store, the same
/// register-resident base/offset vars on both memory ops, and only pure ops between load and combine.
// local
fn xa_be_x64_rmw_at(insts: Val, i: Val, n: Val, ctx: Val, m: Val) -> Val {
    let ld = xa_air_v_inst_at(insts, i);
    let ds = xa_air_inst_dsts(ld);
    if (!(pairp(ds) &&
        tail(ds).is_none() &&
        (xa_air_v_param_type(head(ds)).to_string() == "i64") &&
        al_truthy(&(xa_be_x64_rmw_mem_p(ld, "l.load", None, None))))) {
        m
    } else {
        let w = xa_air_v_dst_name(head(ds));
        let args = xa_air_inst_args(ld);
        let p = xa_air_v_op_arg1(nth(1, args));
        let o = xa_air_v_op_arg1(nth(2, args));
        let k = if (xa_be_x64_use_cnt(al_at(ctx, 8), w) == 1) {
            xa_be_x64_rmw_find_op(insts, al_wrap((i + 1)), n, w, 8)
        } else {
            -1
        };
        let a = (if (k >= 0) { xa_air_v_inst_at(insts, k) } else { None });
        let ads = (if a.is_none() { None } else { xa_air_inst_dsts(a) });
        let nw = if (pairp(ads) && tail(ads).is_none() && (xa_air_v_param_type(head(ads)).to_string() == "i64")) {
            xa_air_v_dst_name(head(ads))
        } else {
            None
        };
        let s = if ((!nw.is_none()) && (al_wrap((k + 1)) < n)) {
            xa_air_v_inst_at(insts, al_wrap((k + 1)))
        } else {
            None
        };
        let sv = (if s.is_none() { None } else { nth(3, xa_air_inst_args(s)) });
        let bg = xa_be_x64_rmw_gpr(nth(1, args), ctx);
        let ig = xa_be_x64_rmw_gpr(nth(2, args), ctx);
        if (!((!s.is_none()) &&
            al_truthy(&(xa_be_x64_rmw_mem_p(s, "l.store", p, o))) &&
            al_eq(xa_air_v_op_tag(sv), sym("var")) &&
            (xa_air_v_op_arg1(sv) == nw) &&
            (xa_be_x64_use_cnt(al_at(ctx, 8), nw) == 1) &&
            (al_truthy(&(xa_be_x64_sib_regs_ok_p(bg, ig))) || al_truthy(&(xa_be_x64_sib_regs_ok_p(ig, bg)))))) {
            m
        } else {
            let aargs = xa_air_inst_args(a);
            let x = if (al_eq(xa_air_v_op_tag(head(aargs)), sym("var")) && (xa_air_v_op_arg1(head(aargs)) == w)) {
                nth(1, aargs)
            } else {
                head(aargs)
            };
            let swap = (!(al_truthy(&(xa_be_x64_sib_regs_ok_p(bg, ig)))));
            if (!(al_eq(xa_air_v_op_tag(x), sym("var")) ||
                (al_eq(xa_air_v_op_tag(x), sym("imm-i")) &&
                    al_truthy(&(xa_be_x64_i32_fits(xa_air_v_op_arg1(x))))))) {
                m
            } else {
                map_put(map_put(map_put(m, concat("s:", w), true), concat("s:", nw), true), concat("r:", nw), vec![
                    (if al_truthy(&(swap)) { ig } else { bg }),
                    (if al_truthy(&(swap)) { bg } else { ig }),
                    x,
                    xa_be_x64_rmw_op(a, w)
                ])
            }
        }
    }
}

/// Scans instructions i..n-1 of one block for fusible read-modify-write triples.
// local
fn xa_be_x64_rmw_insts(insts: Val, i: Val, n: Val, ctx: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        xa_be_x64_rmw_insts(insts, al_wrap((i + 1)), n, ctx, xa_be_x64_rmw_at(insts, i, n, ctx, m))
    }
}

/// Scans blocks i..n-1.
// local
fn xa_be_x64_rmw_blks(blks: Val, i: Val, n: Val, ctx: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i));
        xa_be_x64_rmw_blks(blks, al_wrap((i + 1)), n, ctx, xa_be_x64_rmw_insts(insts, 0, xa_air_v_ninsts(insts), ctx, m))
    }
}

/// Map of the fused read-modify-write triples of a function (keys "s:<load or combine dst>" are skipped,
/// "r:<combine dst>" gives the store's `(base-gpr idx-gpr x-operand alu-op)`), or nil when there is none.
pub fn xa_be_x64_rmw_map(air_fn: Val, ctx: Val) -> Val {
    let blks = xa_air_fn_blocks(air_fn);
    let m = xa_be_x64_rmw_blks(blks, 0, xa_air_v_nblks(blks), ctx, HashMap::new());
    if (m.len() == 0) {
        None
    } else {
        m
    }
}

/// True for the ALU opcodes a read-modify-write (190) may name.
pub fn xa_be_x64_rmw_alu_p(op: Val) -> Val {
    (numberp(op) && ((!f64p(op)) && ((op >= 23) && (op <= 27))))
}

/// The fusion entry of AIR instruction ins (ctx slot 15): 'skip for a fused load or combine, the store's entry for a
/// fused store, else nil.
pub fn xa_be_x64_rmw_entry(ctx: Val, ins: Val) -> Val {
    let m = (if (ctx.len() > 15) { al_at(ctx, 15) } else { None });
    if m.is_none() {
        None
    } else {
        let ds = xa_air_inst_dsts(ins);
        if (pairp(ds) && tail(ds).is_none() && m.contains_key(concat("s:", xa_air_v_dst_name(head(ds))))) {
            sym("skip")
        } else if (ds.is_none() &&
            (xa_air_inst_op(ins).to_string() == "l.store") &&
            pairp(tail(tail(tail(xa_air_inst_args(ins))))) &&
            al_eq(xa_air_v_op_tag(nth(3, xa_air_inst_args(ins))), sym("var"))) {
            m.get(concat("r:", xa_air_v_op_arg1(nth(3, xa_air_inst_args(ins)))))
        } else {
            None
        }
    }
}

/// True when one of instructions i..j-1 (below n) belongs to a fused read-modify-write triple, so no lookahead
/// fusion may consume it (its load or combine is skipped and its store reads the operands' registers).
pub fn xa_be_x64_rmw_near_p(ctx: Val, insts: Val, i: Val, j: Val, n: Val) -> Val {
    if ((i >= j) || (i >= n) || (!(ctx.len() > 15)) || (al_at(ctx, 15)).is_none()) {
        None
    } else if (!((xa_be_x64_rmw_entry(ctx, xa_air_v_inst_at(insts, i))).is_none())) {
        true
    } else {
        xa_be_x64_rmw_near_p(ctx, insts, al_wrap((i + 1)), j, n)
    }
}

/// Emits a fused store `(190 b i x 0 op)`, loading an immediate or spilled combine operand into r11 first.
pub fn xa_be_x64_emit_rmw(e: Val, ctx: Val, st: Val) -> Val {
    let x = nth(2, e);
    let xg = xa_be_x64_rmw_gpr(x, ctx);
    if (xg >= 0) {
        xa_be_x64_emit(vec![190, nth(0, e), nth(1, e), xg, 0, nth(3, e)], st)
    } else {
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(
            x,
            11,
            al_at(ctx, 2),
            al_at(ctx, 3),
            al_at(ctx, 4),
            None,
            al_at(ctx, 1),
            __th_1
        );
        xa_be_x64_emit(vec![190, nth(0, e), nth(1, e), 11, 0, nth(3, e)], __th_2)
    }
}

/// Map each block id to the ids of its distinct CFG predecessors (terminator and `h.catch.enter` successors).
// !unique: acc: !map, -> !map
pub fn xa_be_x64_pred_sets(blks: Val, b: Val, nb: Val, bmap: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (b >= nb) {
        acc
    } else {
        xa_be_x64_pred_sets(blks, al_wrap((b + 1)), nb, bmap, xa_be_x64_pred_add(b, xa_air_opt_blk_succs(xa_air_v_blk_at(blks, b), bmap), acc))
    }
}

/// Record block `b` as a predecessor of every successor id in `ss`.
// !unique: acc: !map, -> !map
pub fn xa_be_x64_pred_add(b: Val, ss: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ss.is_none() {
        acc
    } else {
        xa_be_x64_pred_add(b, tail(ss), map_put(acc, head(ss), cons(b, acc.get(head(ss)))))
    }
}

/// Layout align map with fallthrough-only blocks marked `'ft`; skipped when no non-entry block is a loop header.
pub fn xa_be_x64_ft_align_m(ord: Val, blks: Val, bmap: Val, align_m: Val) -> Val {
    let nb = xa_air_v_nblks(blks);
    if ((nb <= 1) || (!(al_truthy(&(xa_be_x64_blks_has_lh_p(blks, 1, nb)))))) {
        align_m
    } else {
        xa_be_x64_ft_align_loop(ord, None, xa_be_x64_pred_sets(blks, 0, nb, bmap, HashMap::new()), align_m)
    }
}

/// Walk the layout order `ord` (previous block id `prev`) marking fallthrough-only blocks with no align record.
pub fn xa_be_x64_ft_align_loop(ord: Val, prev: Val, pc: Val, align_m: Val) -> Val {
    if ord.is_none() {
        align_m
    } else {
        let bid = head(ord);
        let ps = (if pc.contains_key(bid) { pc.get(bid) } else { None });
        let ft = (
            (!prev.is_none()) &&
            (
                pairp(ps) &&
                (
                    tail(ps).is_none() &&
                    ((head(ps) == prev) && (align_m.is_none() || (!align_m.contains_key(bid))))
                )
            )
        );
        xa_be_x64_ft_align_loop(tail(ord), bid, pc, if al_truthy(&(ft)) {
            map_put((if align_m.is_none() { HashMap::new() } else { align_m }), bid, sym("ft"))
        } else {
            align_m
        })
    }
}

/// Emit prologue, entry parameter setup, and lowered hot+cold blocks into one x86-64 IR instruction list with optional
/// `sv-m` and `td`, finishing with stack-guard sinking onto the function's frame pushes.
pub fn xa_be_x64_emit_fn_body_sv_td(air_l_fn: Val, ra_res: Val, loc_map: Val, vmap: Val, fr: Val, fn_lbl_map: Val, data_map: Val, fn_lbl: Val, entry_aliases: Val, noguard_p: Val, blk_lbl_map: Val, bmap: Val, use_cnt_m: Val, bjoin_m: Val, emit_ord: Val, target: Val, clo_self_vids: Val, cmod1: Val, sv_m: Val, td: Val) -> Val {
    let blks = xa_air_fn_blocks(air_l_fn);
    let fscan_fl = (if (fr.len() > 26) { al_at(fr, 26) } else { None });
    let has_sw = if fscan_fl.is_none() {
        head(xa_be_x64_fn_has_jtbl_or_fp_p(blks, 0, xa_air_v_nblks(blks), None, None))
    } else {
        (!((fscan_fl & 8) == 0))
    };
    let has_fp_get = if fscan_fl.is_none() {
        tail(xa_be_x64_fn_has_jtbl_or_fp_p(blks, 0, xa_air_v_nblks(blks), None, None))
    } else {
        (!((fscan_fl & 4) == 0))
    };
    let jbl_res = if al_truthy(&(has_sw)) {
        xa_be_x64_alloc_jtbl_blk_lbls(
            air_l_fn,
            emit_ord,
            bmap,
            bjoin_m,
            vec![
                fn_lbl_map,
                data_map,
                loc_map,
                vmap,
                fr,
                ra_res,
                blk_lbl_map,
                bmap,
                use_cnt_m,
                bjoin_m,
                None,
                None,
                None,
                td
            ],
            cmod1
        )
    } else {
        cons(None, cmod1)
    };
    let jtbl_blk_m = head(jbl_res);
    let cmod2 = tail(jbl_res);
    let layout = xa_air_opt_loop_layout(emit_ord, blks, bmap, None, None);
    let ctx0 = vec![
        fn_lbl_map,
        data_map,
        loc_map,
        vmap,
        fr,
        ra_res,
        blk_lbl_map,
        bmap,
        use_cnt_m,
        bjoin_m,
        xa_be_x64_ft_align_m(head(layout), blks, bmap, tail(layout)),
        xa_be_leaf_ut_al_map(xa_air_ra_res_save_plan(ra_res), HashMap::new()),
        jtbl_blk_m,
        td,
        xa_be_x64_nz_ctz_map(air_l_fn),
        None
    ];
    let ctx = vec_set(ctx0, 15, xa_be_x64_rmw_map(air_l_fn, ctx0));
    let st0 = vec![None, None, xa_dws_x64_reset(cmod2)];
    let st1 = xa_be_x64_emit_prologue_opts(fn_lbl, entry_aliases, noguard_p, fr, st0);
    let st2 = xa_be_x64_emit_entry_params_dm(
        air_l_fn,
        ra_res,
        loc_map,
        vmap,
        fr,
        target,
        clo_self_vids,
        data_map,
        st1
    );
    let st3 = xa_be_x64_lower_blks_loop(head(layout), air_l_fn, ctx, st2);
    let dbg_m = xa_dws_x64_map(st3);
    let cold_ir = reverse(nth(1, st3));
    let ir_raw = xa_rev_prepend(nth(0, st3), cold_ir);
    let cold_first = (if cold_ir.is_none() { None } else { head(cold_ir) });
    let cold_set0 = xa_be_x64_cold_lbl_set(head(layout), blks, bjoin_m, blk_lbl_map, None);
    let gcd_cold_m = if (pairp(cold_first) && (head(cold_first) == 0)) {
        map_put((if cold_set0.is_none() { HashMap::new() } else { cold_set0 }), nth(1, cold_first), true)
    } else {
        cold_set0
    };
    let call_ar_m = if (((if fscan_fl.is_none() { 17 } else { fscan_fl }) & 17) == 0) {
        None
    } else {
        xa_be_x64_collect_fn_arities(blks, 0, xa_air_v_nblks(blks), fn_lbl_map, HashMap::new())
    };
    let isr_p = xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn), "isr");
    let leaf_cabi_p = (!xa_be_leaf_ctx_of(data_map).is_none());
    let mv_ret_p = (xa_be_x64_ret_gpr_count(xa_air_fn_rets(air_l_fn), 0) >= 2);
    let ir_peep = if al_truthy(&(isr_p)) {
        ir_raw
    } else {
        xa_be_x64_peephole_sv_ex(
            ir_raw,
            fr,
            has_sw,
            has_fp_get,
            cmod1,
            nth(2, st3),
            cold_first,
            call_ar_m,
            sv_m,
            mv_ret_p
        )
    };
    let ir_rcs = if (al_truthy(&(isr_p)) || al_truthy(&(leaf_cabi_p))) {
        ir_peep
    } else {
        xa_be_x64_remap_callee_saved_ex(ir_peep, fr, clo_self_vids, has_fp_get, call_ar_m, mv_ret_p)
    };
    let ir_gcd = if al_truthy(&(isr_p)) {
        xa_be_x64_trim_frame(ir_rcs, fr)
    } else {
        xa_be_x64_gcd(xa_be_x64_trim_frame(ir_rcs, fr), fr, cmod1, nth(2, st3), gcd_cold_m)
    };
    let ccw_res = if (al_truthy(&(isr_p)) || al_truthy(&(leaf_cabi_p))) {
        cons(ir_gcd, nth(2, st3))
    } else {
        xa_be_x64_cold_call_wrap(
            ir_gcd,
            air_l_fn,
            fr,
            gcd_cold_m,
            clo_self_vids,
            has_sw,
            has_fp_get,
            call_ar_m,
            nth(2, st3)
        )
    };
    let sw_res = if (al_truthy(&(isr_p)) || al_truthy(&(leaf_cabi_p))) {
        ccw_res
    } else {
        xa_be_x64_shrink_wrap_ex(
            head(ccw_res),
            air_l_fn,
            fr,
            fn_lbl,
            noguard_p,
            sv_m,
            use_cnt_m,
            tail(ccw_res)
        )
    };
    let fx_res = xa_be_x64_fix_ext_jcc(head(sw_res), fr, tail(sw_res), (!(al_eq(ir_rcs, ir_peep))));
    let ir_dead0 = xa_be_x64_drop_dead_blks(head(fx_res), None);
    let ir_dead = if (al_truthy(&(isr_p)) || al_truthy(&(leaf_cabi_p))) {
        ir_dead0
    } else {
        xa_be_x64_guard_sink(ir_dead0, tail(fx_res))
    };
    let ir_clean0 = if (al_truthy(&(isr_p)) || al_truthy(&(leaf_cabi_p))) {
        ir_dead
    } else {
        xa_be_x64_compact_raw_frame_ex(
            ir_dead,
            air_l_fn,
            fr,
            noguard_p,
            has_fp_get,
            (
                (!al_truthy(&(xa_tgt_win64_abi_p(target)))) &&
                (!al_truthy(&(xa_cmod_sandbox_p(tail(fx_res)))))
            )
        )
    };
    let ir_clean = if (al_truthy(&(isr_p)) ||
            al_truthy(&(xa_cmod_sandbox_p(tail(fx_res)))) ||
            al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn), "ffi-export"))) ||
            (stringp(fn_lbl) && (fn_lbl.len() >= 3) && al_truthy(&(string_eq_at(fn_lbl, 0, "rt_"))))) {
        ir_clean0
    } else {
        {
            let no_eh = (!(al_truthy(&(xa_air_ra_blocks_have_handler_p(blks, 0, xa_air_v_nblks(blks))))));
            let o2_reloc = if (al_truthy(&(no_eh)) && al_truthy(&(xa_cmod_o2_p(cmod1))) && (!al_truthy(&(leaf_cabi_p)))) {
                sym("o2")
            } else {
                no_eh
            };
            let rets = xa_air_fn_rets(air_l_fn);
            let sr0 = if (!al_truthy(&(mv_ret_p))) {
                if (xa_list_len(rets) <= 1) {
                    xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn), "sv-nomv")
                } else {
                    None
                }
            } else {
                None
            };
            let sr = if (al_truthy(&(sr0)) &&
                    (rets.is_none() ||
                        ((!(head(rets).to_string() == "i128")) && (!(head(rets).to_string() == "u128"))))) {
                sym("sr1")
            } else {
                sr0
            };
            xa_be_x64_pp_r2_pass_ex4(
                ir_clean0,
                sr,
                (if (!al_truthy(&(has_sw))) { no_eh } else { None }),
                o2_reloc
            )
        }
    };
    xa_dws_x64_finish_fn(
        xa_be_x64_guard_sink(ir_clean, tail(fx_res)),
        dbg_m,
        fn_lbl,
        air_l_fn,
        loc_map,
        vmap,
        fr,
        (!(al_eq(ir_rcs, ir_peep))),
        (
            (!al_truthy(&(xa_be_x64_fr_counted_p(fr)))) &&
            ((!al_truthy(&(xa_be_x64_fr_frameless_p(fr)))) && (!(al_eq(ir_clean0, ir_dead))))
        ),
        tail(fx_res)
    )
}

/// Split a counted frame's IR at the end of its prologue: entry labels, optional stack guard, push rbp,
/// mov rbp, rsp, push-i N-TOT, the saved-root pushes ROOTS, exactly N-TOT - |ROOTS| nil pushes, then an optional
/// sub rsp. Returns (reversed-prefix-with-push-i-of-|ROOTS| raw-sub rest), or nil for any other shape.
pub fn xa_be_x64_gcd_split(xs: Val, n_tot: Val, roots: Val, k: Val, phase: Val, acc: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        match phase {
            0 => {
                if (head(ins) == 0) {
                    xa_be_x64_gcd_split(tail(xs), n_tot, roots, k, 0, cons(ins, acc))
                } else if (ins == vec![70, 11, 504]) {
                    xa_be_x64_gcd_split(tail(xs), n_tot, roots, k, 0, cons(ins, acc))
                } else if (ins == vec![22, 4, 11]) {
                    xa_be_x64_gcd_split(tail(xs), n_tot, roots, k, 0, cons(ins, acc))
                } else if (ins == vec![5, "be", "rt_sb_stack_err"]) {
                    xa_be_x64_gcd_split(tail(xs), n_tot, roots, k, 0, cons(ins, acc))
                } else if (ins == vec![18, 5]) {
                    xa_be_x64_gcd_split(tail(xs), n_tot, roots, k, 1, cons(ins, acc))
                } else {
                    None
                }
            }
            1 => {
                if (ins == vec![1, 5, 4]) {
                    xa_be_x64_gcd_split(tail(xs), n_tot, roots, k, 2, cons(ins, acc))
                } else {
                    None
                }
            }
            2 => {
                if (ins == vec![20, n_tot]) {
                    xa_be_x64_gcd_split(tail(xs), n_tot, roots, k, 3, cons(vec![20, k], acc))
                } else {
                    None
                }
            }
            3 => {
                if (!roots.is_none()) {
                    if (ins == vec![18, xa_be_x64_gpr_id(head(roots))]) {
                        xa_be_x64_gcd_split(tail(xs), n_tot, tail(roots), k, 3, cons(ins, acc))
                    } else {
                        None
                    }
                } else {
                    xa_be_x64_gcd_skip_nils(xs, al_wrap((n_tot - k)), acc)
                }
            }
            _ => {
                None
            }
        }
    }
}

/// Drop exactly n nil pushes (push-i 7) and an optional following sub rsp (see xa-be-x64-gcd-split).
pub fn xa_be_x64_gcd_skip_nils(xs: Val, n: Val, acc: Val) -> Val {
    if (n > 0) {
        if ((!xs.is_none()) && (head(xs) == vec![20, 7])) {
            xa_be_x64_gcd_skip_nils(tail(xs), al_wrap((n - 1)), acc)
        } else {
            None
        }
    } else if ((!xs.is_none()) &&
        (head(head(xs)) == 12) &&
        (nth(1, head(xs)) == 4) &&
        numberp(nth(2, head(xs)))) {
        vec![acc, nth(2, head(xs)), tail(xs)]
    } else {
        vec![acc, 0, xs]
    }
}

/// True when `lbl` is a machine-checked fatal runtime trap emitted by `xa-be-x64-emit-trap-call*` or fuel tick
/// that never returns to the instruction after `call` (so the trailing `pause` is an unreachable exit for `xa-gcd-run`).
pub fn xa_be_x64_gcd_noreturn_lbl_p(lbl: Val) -> Val {
    (
        stringp(lbl) &&
        (
            (!(lbl == "rt_err_i64_msg")) &&
            (
                (
                    (lbl.len() > 7) &&
                    ((&lbl[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_err_")
                ) ||
                (
                    (lbl == "rt_prim_oob") ||
                    (
                        (lbl == "rt_prim_oob_val") ||
                        (
                            (lbl == "rt_div_zero") ||
                            (
                                (lbl == "rt_sb_cap_err") ||
                                (
                                    (lbl == "rt_sb_stack_err") ||
                                    (
                                        (lbl == "rt_sandbox_fuel_err") ||
                                        ((lbl == "rt_gc_oom") || ((lbl == "rt_fatal_str") || (lbl == "rt_b_error")))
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

/// Produce a 1-to-1 same-index shadow instruction list for `xa-gcd-run` where any `(75)` (`pause`) immediately after
/// a fatal trap call becomes `(46 0)` (an unreachable exit event in `xa-gcd-fwd`), preventing GC-slot liveness from
/// bleeding backward from unrelated cold blocks through `pause` to function entry.
pub fn xa_be_x64_gcd_mark_traps(xs: Val, prev_trap_p: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (al_truthy(&(prev_trap_p)) && (op == 75)) {
            xa_be_x64_gcd_mark_traps(tail(xs), None, cons(vec![46, 0], acc))
        } else {
            xa_be_x64_gcd_mark_traps(tail(xs), (if (op == 9) { xa_be_x64_gcd_noreturn_lbl_p(nth(1, ins)) } else { None }), cons(ins, acc))
        }
    }
}

/// True when any planned dynamic GC count store falls inside hot code (`idx < cold-idx`).
pub fn xa_be_x64_gcd_has_hot_plan_p(plan: Val, cold_idx: Val) -> Val {
    if plan.is_none() {
        None
    } else if (head(head(plan)) < cold_idx) {
        true
    } else {
        xa_be_x64_gcd_has_hot_plan_p(tail(plan), cold_idx)
    }
}

/// Split the hot prefix `0 .. cold-idx - 1` into basic blocks `(vec bid max-plan succs ft-p has-ind)`
/// and `lbl -> bid` map, recording the largest planned GC count store inside each hot block.
pub fn xa_be_x64_gcd_hot_blks(xs: Val, i: Val, cold_idx: Val, plan: Val, bid: Val, cur_mp: Val, cur_succ: Val, cur_ind: Val, has_ins: Val, lbl_m: Val, acc: Val) -> Val {
    if (xs.is_none() || (i >= cold_idx)) {
        let acc1 = if al_truthy(&(has_ins)) {
            cons(vec![bid, cur_mp, cur_succ, None, cur_ind], acc)
        } else {
            acc
        };
        cons(xa_air_list_to_vec(reverse(acc1)), lbl_m)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let p_hit = (pairp(plan) && (head(head(plan)) == i));
        let mp1 = (if al_truthy(&(p_hit)) { xa_be_x64_max2(cur_mp, nth(2, head(plan))) } else { cur_mp });
        let plan1 = (if al_truthy(&(p_hit)) { tail(plan) } else { plan });
        if (op == 0) {
            if (!al_truthy(&(has_ins))) {
                xa_be_x64_gcd_hot_blks(tail(xs), al_wrap((i + 1)), cold_idx, plan1, bid, mp1, cur_succ, cur_ind, None, map_put(lbl_m, nth(1, ins), bid), acc)
            } else {
                let nbid = al_wrap((bid + 1));
                xa_be_x64_gcd_hot_blks(tail(xs), al_wrap((i + 1)), cold_idx, plan1, nbid, 0, None, None, None, map_put(lbl_m, nth(1, ins), nbid), cons(vec![bid, cur_mp, cur_succ, true, cur_ind], acc))
            }
        } else if ((op == 5) || (op == 6)) {
            xa_be_x64_gcd_hot_blks(tail(xs), al_wrap((i + 1)), cold_idx, plan1, bid, mp1, cons(nth(2, ins), cur_succ), cur_ind, true, lbl_m, acc)
        } else if ((op == 7) || (op == 8)) {
            xa_be_x64_gcd_hot_blks(tail(xs), al_wrap((i + 1)), cold_idx, plan1, al_wrap((bid + 1)), 0, None, None, None, lbl_m, cons(vec![bid, mp1, cons(nth(1, ins), cur_succ), None, cur_ind], acc))
        } else if ((op == 21) || (op == 46)) {
            xa_be_x64_gcd_hot_blks(tail(xs), al_wrap((i + 1)), cold_idx, plan1, al_wrap((bid + 1)), 0, None, None, None, lbl_m, cons(vec![bid, mp1, cur_succ, None, cur_ind], acc))
        } else if (op == 60) {
            xa_be_x64_gcd_hot_blks(tail(xs), al_wrap((i + 1)), cold_idx, plan1, al_wrap((bid + 1)), 0, None, None, None, lbl_m, cons(vec![bid, mp1, cur_succ, None, true], acc))
        } else {
            xa_be_x64_gcd_hot_blks(tail(xs), al_wrap((i + 1)), cold_idx, plan1, bid, mp1, cur_succ, cur_ind, true, lbl_m, acc)
        }
    }
}

/// Return true if any label in `succs` resolves in `lbl-m` to a hot block id `<= bid` (a hot back-edge).
pub fn xa_be_x64_gcd_has_back_p(succs: Val, bid: Val, lbl_m: Val) -> Val {
    if succs.is_none() {
        None
    } else if al_truthy(&({
        let tbid = lbl_m.get(head(succs));
        ((!tbid.is_none()) && (tbid <= bid))
    })) {
        true
    } else {
        xa_be_x64_gcd_has_back_p(tail(succs), bid, lbl_m)
    }
}

/// Seed `in-loop` with every hot block containing a direct hot back-edge (`tbid <= bid`).
pub fn xa_be_x64_gcd_seed_back(blks: Val, i: Val, nb: Val, lbl_m: Val, m: Val) -> Val {
    if (i >= nb) {
        m
    } else {
        let b = al_vec_ref(blks, i);
        xa_be_x64_gcd_seed_back(blks, al_wrap((i + 1)), nb, lbl_m, if al_truthy(&(xa_be_x64_gcd_has_back_p(al_at(b, 2), i, lbl_m))) {
            map_put(m, i, true)
        } else {
            m
        })
    }
}

/// Return true if any label in `succs` targets a block marked in `in-loop`.
pub fn xa_be_x64_gcd_succ_in_loop_p(succs: Val, lbl_m: Val, in_loop: Val) -> Val {
    if succs.is_none() {
        None
    } else if al_truthy(&({
        let tbid = lbl_m.get(head(succs));
        ((!tbid.is_none()) && in_loop.contains_key(tbid))
    })) {
        true
    } else {
        xa_be_x64_gcd_succ_in_loop_p(tail(succs), lbl_m, in_loop)
    }
}

/// One backward sweep marking every hot block that can reach a hot back-edge (excluding indirect jump-table
/// dispatch targets whose arms exit without looping).
pub fn xa_be_x64_gcd_loop_sweep(blks: Val, i: Val, nb: Val, lbl_m: Val, in_loop: Val, chg: Val) -> Val {
    if (i < 0) {
        cons(in_loop, chg)
    } else if in_loop.contains_key(i) {
        xa_be_x64_gcd_loop_sweep(blks, al_wrap((i - 1)), nb, lbl_m, in_loop, chg)
    } else {
        let b = al_vec_ref(blks, i);
        let reach = al_or(
            if al_truthy(&(al_at(b, 3))) {
                ((al_wrap((i + 1)) < nb) && in_loop.contains_key(al_wrap((i + 1))))
            } else {
                None
            },
            || xa_be_x64_gcd_succ_in_loop_p(al_at(b, 2), lbl_m, in_loop)
        );
        if al_truthy(&(reach)) {
            xa_be_x64_gcd_loop_sweep(blks, al_wrap((i - 1)), nb, lbl_m, map_put(in_loop, i, true), true)
        } else {
            xa_be_x64_gcd_loop_sweep(blks, al_wrap((i - 1)), nb, lbl_m, in_loop, chg)
        }
    }
}

/// Iterate backward hot-loop reachability to a fixed point (capped at 24 sweeps; returns nil on non-convergence).
pub fn xa_be_x64_gcd_loop_fix(blks: Val, nb: Val, lbl_m: Val, in_loop: Val, iter: Val) -> Val {
    if (iter >= 24) {
        None
    } else {
        let r = xa_be_x64_gcd_loop_sweep(blks, al_wrap((nb - 1)), nb, lbl_m, in_loop, None);
        if al_truthy(&(tail(r))) {
            xa_be_x64_gcd_loop_fix(blks, nb, lbl_m, head(r), al_wrap((iter + 1)))
        } else {
            head(r)
        }
    }
}

/// Raise floor `fl` to cover every planned GC count store that sits in a block reaching a hot loop back-edge.
pub fn xa_be_x64_gcd_max_loop_plan(blks: Val, i: Val, nb: Val, in_loop: Val, fl: Val) -> Val {
    if (i >= nb) {
        fl
    } else {
        let b = al_vec_ref(blks, i);
        let mp = al_at(b, 1);
        xa_be_x64_gcd_max_loop_plan(blks, al_wrap((i + 1)), nb, in_loop, (if ((mp > fl) && in_loop.contains_key(i)) { mp } else { fl }))
    }
}

/// Compute a loop-safe prologue GC count floor so hot loops never execute per-iteration `[rbp-8]` count stores.
pub fn xa_be_x64_gcd_safe_floor(body_gcd: Val, cold_idx: Val, plan: Val, fl: Val, n_tot: Val) -> Val {
    if (!(al_truthy(&(xa_be_x64_gcd_has_hot_plan_p(plan, cold_idx))))) {
        fl
    } else {
        let hb = xa_be_x64_gcd_hot_blks(body_gcd, 0, cold_idx, plan, 0, 0, None, None, None, HashMap::new(), None);
        let blks = head(hb);
        let lbl_m = tail(hb);
        let nb = blks.len();
        let seed = xa_be_x64_gcd_seed_back(blks, 0, nb, lbl_m, HashMap::new());
        if (seed.len() == 0) {
            fl
        } else {
            let in_loop = xa_be_x64_gcd_loop_fix(blks, nb, lbl_m, seed, 0);
            if in_loop.is_none() {
                n_tot
            } else {
                xa_be_x64_gcd_max_loop_plan(blks, 0, nb, in_loop, fl)
            }
        }
    }
}

/// Filter a dynamic GC count plan for a raised prologue floor `fl2`, dropping entries already covered by `fl2`
/// and clearing fill bits for slots `< fl2` already nil-filled in the prologue.
pub fn xa_be_x64_gcd_filter_plan(plan: Val, fl2: Val, clear_m: Val, acc: Val) -> Val {
    if plan.is_none() {
        reverse(acc)
    } else {
        let p = head(plan);
        let cnt = nth(2, p);
        if (cnt <= fl2) {
            xa_be_x64_gcd_filter_plan(tail(plan), fl2, clear_m, acc)
        } else {
            xa_be_x64_gcd_filter_plan(tail(plan), fl2, clear_m, cons(vec![nth(0, p), (nth(1, p) & clear_m), cnt], acc))
        }
    }
}

/// Running GC slot counts for a counted -O2 frame (see xa-gcd-run): the prologue pushes the saved-root count instead
/// of n-tot and reserves the remaining GC slots without nil-filling them; count stores and nil fills precede the
/// safepoints that need them. Returns IR unchanged when the prologue has another shape or the pass declines.
pub fn xa_be_x64_gcd(ir: Val, fr: Val, cmod_in: Val, cmod_out: Val, cold_first: Val) -> Val {
    if ((!al_truthy(&(xa_be_x64_fr_counted_p(fr)))) ||
        al_truthy(&(xa_be_x64_fr_frameless_p(fr))) ||
        (!al_truthy(&(xa_cmod_o2_p(cmod_out))))) {
        ir
    } else {
        let n_tot = xa_be_x64_fr_n_tot(fr);
        let roots = xa_be_x64_fr_saved_roots(fr);
        let k = xa_list_len(roots);
        let sp = (if (k < n_tot) { xa_be_x64_gcd_split(ir, n_tot, roots, k, 0, None) } else { None });
        let body_gcd = (if sp.is_none() { None } else { xa_be_x64_gcd_mark_traps(nth(2, sp), None, None) });
        let cold_idx = (if sp.is_none() { 1073741824 } else { xa_be_x64_gcd_cold_idx(nth(2, sp), cold_first, 0) });
        let dyn_ = if sp.is_none() {
            None
        } else {
            xa_gcd_run_ex(
                vec![body_gcd],
                n_tot,
                k,
                xa_cmod_xcmdata(cmod_out),
                xa_cmod_xcmdata(cmod_in),
                HashMap::new(),
                cold_idx
            )
        };
        if dyn_.is_none() {
            ir
        } else {
            let fl0 = nth(2, dyn_);
            let plan0 = nth(1, dyn_);
            let ekill = nth(3, dyn_);
            let fl = xa_be_x64_gcd_safe_floor(body_gcd, cold_idx, plan0, fl0, n_tot);
            let init0 = head(dyn_);
            let initm = if (fl == fl0) {
                init0
            } else {
                (((xa_gcd_lowmask(fl) & (ekill ^ -1)) | init0) & (xa_gcd_lowmask(k) ^ -1))
            };
            let fullm = (xa_gcd_lowmask(n_tot) & (xa_gcd_lowmask(k) ^ -1));
            if ((fl >= n_tot) && (initm == fullm)) {
                ir
            } else {
                let plan = (if (fl >= n_tot) { None } else { (if (fl == fl0) { plan0 } else { xa_be_x64_gcd_filter_plan(plan0, fl, (xa_gcd_lowmask(fl) ^ -1), None) }) });
                let sub = al_wrap((al_wrap((8 * al_wrap((n_tot - k)))) + nth(1, sp)));
                let pre = xa_be_x64_gcd_set_count(nth(0, sp), k, fl, None);
                let acc = (if (sub > 0) { cons(vec![12, 4, sub], pre) } else { pre });
                reverse(xa_gcd_rewrite(nth(2, sp), None, 0, plan, xa_gcd_emit_fills(initm, 0, acc)))
            }
        }
    }
}

/// Index in XS of the first label instruction matching COLD-SPEC (a single `(0 lbl)` instruction or a map of cold
/// label names -> t) that starts the out-of-line cold code, or a huge index when absent.
pub fn xa_be_x64_gcd_cold_idx(xs: Val, cold_spec: Val, i: Val) -> Val {
    if (xs.is_none() || cold_spec.is_none()) {
        1073741824
    } else if pairp(cold_spec) {
        if (!(al_eq(head(cold_spec), 0))) {
            1073741824
        } else if (al_eq(head(head(xs)), 0) && (head(xs) == cold_spec)) {
            i
        } else {
            xa_be_x64_gcd_cold_idx(tail(xs), cold_spec, al_wrap((i + 1)))
        }
    } else if (cold_spec.len() == 0) {
        1073741824
    } else if (al_eq(head(head(xs)), 0) && cold_spec.contains_key(nth(1, head(xs)))) {
        i
    } else {
        xa_be_x64_gcd_cold_idx(tail(xs), cold_spec, al_wrap((i + 1)))
    }
}

/// Replace the prologue header push-i of the split prefix (a reversed list holding exactly one (20 k)) by the count
/// xa-gcd-run chose (k in running mode, the largest needed count in static mode).
pub fn xa_be_x64_gcd_set_count(xs: Val, k: Val, c: Val, acc: Val) -> Val {
    if (k == c) {
        xs
    } else if xs.is_none() {
        reverse(acc)
    } else if (head(xs) == vec![20, k]) {
        xa_rev_prepend(acc, cons(vec![20, c], tail(xs)))
    } else {
        xa_be_x64_gcd_set_count(tail(xs), k, c, cons(head(xs), acc))
    }
}

// local
fn xa_be_x64_pp_hbm_pro(xs: Val, st: i64, ref_m: Val, pfx: Val, sm: Val, cm: Val, pw_m: i64) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (st == 0) {
            if (op == 18) {
                if ((nth(1, ins) == 5) && pairp(tail(xs)) && (head(tail(xs)) == vec![1, 5, 4])) {
                    xa_be_x64_pp_hbm_pro(tail(tail(xs)), 1, ref_m, cons(vec![1, 5, 4], cons(ins, pfx)), sm, cm, pw_m)
                } else {
                    None
                }
            } else if ((op == 0) ||
                (op == 51) ||
                (op == 191) ||
                (op == 267) ||
                (op == 70) ||
                (op == 22) ||
                (((op == 5) || (op == 6)) && (!(al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(2, ins)))))))) {
                xa_be_x64_pp_hbm_pro(tail(xs), 0, ref_m, cons(ins, pfx), sm, cm, pw_m)
            } else {
                None
            }
        } else if (st == 1) {
            if (((op == 20) &&
                    al_truthy(&({
                        let v = nth(1, ins);
                        ((v == 0) || (numberp(v) && ((v >= 1515870800) && (v <= 1515870815))))
                    }))) ||
                ((op == 12) && (nth(1, ins) == 4))) {
                xa_be_x64_pp_hbm_pro(tail(xs), 1, ref_m, cons(ins, pfx), sm, cm, pw_m)
            } else if ((op == 3) &&
                (nth(1, ins) == 5) &&
                (nth(2, ins) < 0) &&
                ((nth(3, ins) == 3) ||
                    (nth(3, ins) == 12) ||
                    (nth(3, ins) == 13) ||
                    (nth(3, ins) == 14) ||
                    (nth(3, ins) == 15))) {
                xa_be_x64_pp_hbm_pro(tail(xs), 2, ref_m, cons(ins, pfx), map_put(sm, nth(3, ins), nth(2, ins)), cm, pw_m)
            } else {
                None
            }
        } else if (st == 2) {
            if ((op == 3) &&
                (nth(1, ins) == 5) &&
                (nth(2, ins) < 0) &&
                ((nth(3, ins) == 3) ||
                    (nth(3, ins) == 12) ||
                    (nth(3, ins) == 13) ||
                    (nth(3, ins) == 14) ||
                    (nth(3, ins) == 15))) {
                xa_be_x64_pp_hbm_pro(tail(xs), 2, ref_m, cons(ins, pfx), map_put(sm, nth(3, ins), nth(2, ins)), cm, pw_m)
            } else if ((op == 51) ||
                (op == 191) ||
                (op == 267) ||
                ((op == 0) && (!(ref_m.contains_key(nth(1, ins)))))) {
                xa_be_x64_pp_hbm_pro(tail(xs), 2, ref_m, cons(ins, pfx), sm, cm, pw_m)
            } else if ((op == 1) &&
                (!(sm.contains_key(nth(1, ins)))) &&
                (!(cm.contains_key(nth(1, ins)))) &&
                (!(nth(1, ins) == 4)) &&
                (!(nth(1, ins) == 5))) {
                xa_be_x64_pp_hbm_pro(tail(xs), 2, ref_m, cons(ins, pfx), sm, cm, (pw_m | al_wrap((1 << (nth(1, ins) & 63)))))
            } else if ((op == 4) &&
                al_truthy(&({
                    let r = nth(1, ins);
                    (
                        (
                            sm.contains_key(r) ||
                            ((r == 0) || ((r == 1) || ((r == 2) || ((r == 8) || ((r == 9) || (r == 10))))))
                        ) &&
                        ((!cm.contains_key(r)) && ((pw_m & al_wrap((1 << (r & 63)))) == 0))
                    )
                })) &&
                numberp(nth(2, ins)) &&
                (!(nth(2, ins) == 0)) &&
                al_truthy(&(xa_be_x64_i32_fits(nth(2, ins))))) {
                xa_be_x64_pp_hbm_pro(tail(xs), 3, ref_m, cons(ins, pfx), sm, map_put(cm, nth(1, ins), nth(2, ins)), pw_m)
            } else {
                vec![pfx, sm, xs, cm, pw_m]
            }
        } else {
            vec![pfx, sm, xs, cm, pw_m]
        }
    }
}

/// Verified zero-arg `() -> ()` `(attrs noguard noreturn)` Alien runtime trap stubs in `src/xa_air_rt_core.aln` &
/// `src/xa_air_rt_w1_data.aln` (every one is `(tailcall "rt_fatal_str" (data "..."))` and never reads `%rax`!).
// local
fn xa_be_x64_pp_hbm_trap_sym_p(sym_2: Val) -> bool {
    (
        stringp(sym_2) &&
        (
            (sym_2 == "rt_err_i32_rng") ||
            (
                (sym_2 == "rt_err_u8_rng") ||
                (
                    (sym_2 == "rt_prim_oob") ||
                    (
                        (sym_2 == "rt_div_zero") ||
                        (
                            (sym_2 == "rt_err_type") ||
                            (
                                (sym_2 == "rt_err_pair") ||
                                (
                                    (sym_2 == "rt_err_not_num") ||
                                    (
                                        (sym_2 == "rt_err_arity") ||
                                        (
                                            (sym_2 == "rt_err_i64raw_ovf") ||
                                            (
                                                (sym_2 == "rt_sb_cap_err") ||
                                                (
                                                    (sym_2 == "rt_sb_stack_err") ||
                                                    (
                                                        (sym_2 == "rt_sandbox_fuel_err") ||
                                                        ((sym_2 == "rt_gc_oom") || (sym_2 == "rt_err_catch_depth"))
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

/// True ONLY when `ins` is a verified zero-arg noreturn runtime trap call followed immediately by `op 75` (pause)
/// + label/end, OR by `(9 trap-sym) (75)` + label/end (`(unreachable)` after `rt_err_i32_rng`), ensuring a returning
/// user call can NEVER be exempted from `%rax` blocking!
// local
fn xa_be_x64_pp_hbm_trap_tail_p(ins: Val, r1: Val) -> bool {
    if al_truthy(&(xa_be_x64_pp_hbm_trap_sym_p(nth(1, ins)))) {
        if pairp(r1) {
            if ((head(head(r1)) == 75) && (tail(r1).is_none() || (head(head(tail(r1))) == 0))) {
                true
            } else {
                if (head(head(r1)) == 9) {
                    if al_truthy(&(xa_be_x64_pp_hbm_trap_sym_p(nth(1, head(r1))))) {
                        (
                            pairp(tail(r1)) &&
                            ((head(head(tail(r1))) == 75) && (tail(tail(r1)).is_none() || (head(nth(2, r1)) == 0)))
                        )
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
}

/// Advance past a verified canonical terminal epilogue ending in `(1 4 5) (19 5) (21)`.
// local
fn xa_be_x64_pp_hbm_skip_epi(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(xs) == vec![21]) {
        tail(xs)
    } else {
        xa_be_x64_pp_hbm_skip_epi(tail(xs))
    }
}

/// Verify `xs` starting at a callee-saved restore `(2 r 5 sm[r])` is a genuine canonical terminal epilogue ending in `(21)`.
// local
fn xa_be_x64_pp_hbm_epi_p(xs: Val, sm: Val, k: i64) -> bool {
    if (xs.is_none() || (k > 8)) {
        None
    } else if ((head(xs) == vec![1, 4, 5]) &&
        pairp(tail(xs)) &&
        (head(tail(xs)) == vec![19, 5]) &&
        pairp(tail(tail(xs))) &&
        (nth(2, xs) == vec![21])) {
        true
    } else if al_truthy(&({
        let ins = head(xs);
        (
            (head(ins) == 2) &&
            ((nth(2, ins) == 5) && (sm.contains_key(nth(1, ins)) && (nth(3, ins) == sm.get(nth(1, ins)))))
        )
    })) {
        xa_be_x64_pp_hbm_epi_p(tail(xs), sm, al_wrap((k + 1)))
    } else {
        None
    }
}

/// Exact intra-block backward liveness at the start of `xs` using precomputed exact CFG `live-in-m` (stops at first
/// label `(0 L)` or block terminator `5/6/7/8/21`, reading exact `live-in-m` at branch targets!). Returns live-in mask or -1.
// local
fn xa_be_x64_pp_hbm_blk_rev(xs: Val, lbl_to_bid: Val, acc: Val, k: i64) -> Val {
    if (xs.is_none() || (k <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 0) && lbl_to_bid.contains_key(nth(1, ins))) {
            cons(nth(1, ins), acc)
        } else if (op == 0) {
            xa_be_x64_pp_hbm_blk_rev(tail(xs), lbl_to_bid, acc, al_wrap((k - 1)))
        } else if ((op == 7) || (op == 8) || (op == 21)) {
            cons(None, cons(ins, acc))
        } else {
            xa_be_x64_pp_hbm_blk_rev(tail(xs), lbl_to_bid, cons(ins, acc), al_wrap((k - 1)))
        }
    }
}

// local
fn xa_be_x64_pp_hbm_step_rev(rev: Val, live: i64, lbl_to_bid: Val, live_in_m: Val, ret_mask: i64) -> i64 {
    if (rev.is_none() || (live < 0)) {
        live
    } else {
        xa_be_x64_pp_hbm_step_rev(tail(rev), xa_be_x64_lv_step(head(rev), live, lbl_to_bid, live_in_m, None, ret_mask), lbl_to_bid, live_in_m, ret_mask)
    }
}

/// Exact live-in bitmask at the head of `xs` (returns -1 on bailout).
// local
fn xa_be_x64_pp_hbm_live_at(xs: Val, lbl_to_bid: Val, live_in_m: Val, ret_mask: i64) -> i64 {
    let br = xa_be_x64_pp_hbm_blk_rev(xs, lbl_to_bid, None, 256);
    if br.is_none() {
        -1
    } else {
        let nlbl = head(br);
        let rev = tail(br);
        let seed = (if nlbl.is_none() { 0 } else { xa_be_x64_lv_tgt_in(nlbl, lbl_to_bid, live_in_m) });
        if (seed < 0) {
            -1
        } else {
            xa_be_x64_pp_hbm_step_rev(rev, seed, lbl_to_bid, live_in_m, ret_mask)
        }
    }
}

// local
fn xa_be_x64_pp_hbm_reg_dead_p(r: i64, xs: Val, lbl_to_bid: Val, live_in_m: Val, ret_mask: i64) -> bool {
    let lv = xa_be_x64_pp_hbm_live_at(xs, lbl_to_bid, live_in_m, ret_mask);
    ((lv >= 0) && ((lv & al_wrap((1 << (r & 63)))) == 0))
}

// local
fn xa_be_x64_pp_hbm_cread_p(ins: Val, r1: Val, r: i64, lbl_to_bid: Val, live_in_m: Val, ret_mask: i64) -> i64 {
    let op = head(ins);
    if ((op == 1) && (nth(2, ins) == r) && (!(nth(1, ins) == r))) {
        0
    } else if ((op == 145) && (nth(1, ins) == 32) && (nth(3, ins) == r) && (!(nth(2, ins) == r))) {
        0
    } else if ((op == 136) &&
        (nth(3, ins) == r) &&
        (!(nth(1, ins) == r)) &&
        (!(nth(1, ins) == 11)) &&
        al_truthy(&(xa_be_x64_pp_hbm_reg_dead_p(11, r1, lbl_to_bid, live_in_m, ret_mask)))) {
        1
    } else if ((op == 43) &&
        (nth(3, ins) == r) &&
        (!(nth(1, ins) == r)) &&
        (!(nth(2, ins) == r)) &&
        (!(nth(1, ins) == 11)) &&
        (!(nth(2, ins) == 11)) &&
        al_truthy(&(xa_be_x64_pp_hbm_reg_dead_p(11, r1, lbl_to_bid, live_in_m, ret_mask)))) {
        1
    } else {
        -1
    }
}

/// Check EVERY `cm` register touched by `gm` (never stopping at the first!) so multi-`cm` instructions update `bcm` & `rc` completely.
// local
fn xa_be_x64_pp_hbm_chk_cm(rs: Val, ins: Val, r1: Val, gm: i64, cm: Val, lbl_to_bid: Val, live_in_m: Val, ret_mask: i64, bcm: i64, rc: i64) -> Val {
    if rs.is_none() {
        cons(bcm, rc)
    } else {
        let r = head(rs);
        if ((!cm.contains_key(r)) || ((gm & al_wrap((1 << (r & 63)))) == 0)) {
            xa_be_x64_pp_hbm_chk_cm(tail(rs), ins, r1, gm, cm, lbl_to_bid, live_in_m, ret_mask, bcm, rc)
        } else {
            let ccost = xa_be_x64_pp_hbm_cread_p(ins, r1, r, lbl_to_bid, live_in_m, ret_mask);
            xa_be_x64_pp_hbm_chk_cm(tail(rs), ins, r1, gm, cm, lbl_to_bid, live_in_m, ret_mask, (if (ccost < 0) { (bcm | al_wrap((1 << (r & 63)))) } else { bcm }), (if (ccost > 0) { al_wrap((rc + ccost)) } else { rc }))
        }
    }
}

// local
fn xa_be_x64_pp_hbm_scan(xs: Val, sm: Val, cm: Val, lbl_to_bid: Val, live_in_m: Val, ret_mask: i64, um: i64, bcm: i64, rc: i64, km: Val) -> Val {
    if xs.is_none() {
        vec![um, km, bcm, rc]
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if ((op == 59) || (op == 60) || (op == 53) || (op == 180)) {
            None
        } else if ((op == 1) &&
            (nth(1, ins) == 0) &&
            (!(nth(2, ins) == 0)) &&
            al_truthy(&(xa_be_x64_pp_hbm_epi_p(r1, sm, 0)))) {
            let smask = al_wrap((1 << (nth(2, ins) & 63)));
            xa_be_x64_pp_hbm_scan(xa_be_x64_pp_hbm_skip_epi(r1), sm, cm, lbl_to_bid, live_in_m, ret_mask, (um | smask), (bcm | smask), rc, km)
        } else if ((op == 8) ||
            ((op == 7) && (!(al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins))))))) ||
            (((op == 5) || (op == 6)) &&
                (!(al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(2, ins)))))) &&
                (!(al_truthy(&(xa_be_x64_pp_hbm_trap_sym_p(nth(2, ins))))))) ||
            (((op == 71) || (op == 150)) &&
                numberp(nth(1, ins)) &&
                ((nth(1, ins) == 208) || (nth(1, ins) == 70016) || (nth(1, ins) == 70024))) ||
            ((op == 9) && (!(al_truthy(&(xa_be_x64_pp_hbm_trap_tail_p(ins, r1))))))) {
            let rm = (1991 | (if (op == 71) { al_wrap((1 << (nth(2, ins) & 63))) } else { 0 }));
            xa_be_x64_pp_hbm_scan(r1, sm, cm, lbl_to_bid, live_in_m, ret_mask, (um | rm), (bcm | rm), rc, km)
        } else if (op == 21) {
            xa_be_x64_pp_hbm_scan(r1, sm, cm, lbl_to_bid, live_in_m, ret_mask, (um | 1), (bcm | 1), rc, km)
        } else if ((op == 0) ||
            (op == 5) ||
            (op == 6) ||
            (op == 7) ||
            (op == 9) ||
            (op == 51) ||
            (op == 75) ||
            (op == 191) ||
            (op == 267) ||
            ((op == 19) && (nth(1, ins) == 5))) {
            xa_be_x64_pp_hbm_scan(r1, sm, cm, lbl_to_bid, live_in_m, ret_mask, um, bcm, rc, km)
        } else if ((op == 2) &&
            (nth(2, ins) == 5) &&
            sm.contains_key(nth(1, ins)) &&
            (nth(3, ins) == sm.get(nth(1, ins))) &&
            al_truthy(&(xa_be_x64_pp_hbm_epi_p(xs, sm, 0)))) {
            xa_be_x64_pp_hbm_scan(r1, sm, cm, lbl_to_bid, live_in_m, ret_mask, um, bcm, rc, km)
        } else {
            let gm = xa_be_x64_ccw_ins_gpr_mask(ins);
            if (gm < 0) {
                None
            } else {
                let um1 = (um | gm);
                let cr = xa_be_x64_pp_hbm_chk_cm(vec![3, 14, 15, 12, 13, 0, 1, 2, 8, 9, 10], ins, r1, gm, cm, lbl_to_bid, live_in_m, ret_mask, bcm, rc);
                let km1 = if ((op == 4) &&
                        numberp(nth(2, ins)) &&
                        (!(al_truthy(&(xa_be_x64_i32_fits(nth(2, ins)))))) &&
                        pairp(r1) &&
                        (head(head(r1)) == 263) &&
                        (nth(1, head(r1)) == nth(1, ins)) &&
                        (!(nth(2, head(r1)) == nth(1, ins))) &&
                        al_truthy(&(xa_be_x64_pp_hbm_reg_dead_p(nth(1, ins), tail(r1), lbl_to_bid, live_in_m, ret_mask)))) {
                    {
                        let k = nth(2, ins);
                        map_put(km, k, al_wrap(((if km.contains_key(k) { km.get(k) } else { 0 }) + 1)))
                    }
                } else {
                    km
                };
                xa_be_x64_pp_hbm_scan(r1, sm, cm, lbl_to_bid, live_in_m, ret_mask, um1, head(cr), tail(cr), km1)
            }
        }
    }
}

// local
fn xa_be_x64_pp_hbm_best_k(ks: Val, km: Val, best_k: Val, best_c: i64) -> Val {
    if ks.is_none() {
        if (best_c >= 3) {
            cons(best_k, best_c)
        } else {
            None
        }
    } else {
        let k = head(ks);
        let c = km.get(k);
        if (c > best_c) {
            xa_be_x64_pp_hbm_best_k(tail(ks), km, k, c)
        } else {
            xa_be_x64_pp_hbm_best_k(tail(ks), km, best_k, best_c)
        }
    }
}

// local
fn xa_be_x64_pp_hbm_pick_reg(cands: Val, sm: Val, um: i64) -> i64 {
    if cands.is_none() {
        -1
    } else if (sm.contains_key(head(cands)) && ((um & al_wrap((1 << (head(cands) & 63)))) == 0)) {
        head(cands)
    } else {
        xa_be_x64_pp_hbm_pick_reg(tail(cands), sm, um)
    }
}

// local
fn xa_be_x64_pp_hbm_rw(xs: Val, kreg: i64, kv: Val, cval: Val, lbl_to_bid: Val, live_in_m: Val, ret_mask: i64, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if ((!cval.is_none()) && (op == 1) && (nth(2, ins) == kreg) && (!(nth(1, ins) == kreg))) {
            xa_be_x64_pp_hbm_rw(r1, kreg, kv, cval, lbl_to_bid, live_in_m, ret_mask, cons(vec![4, nth(1, ins), cval], acc))
        } else if ((!cval.is_none()) &&
            (op == 145) &&
            (nth(1, ins) == 32) &&
            (nth(3, ins) == kreg) &&
            (!(nth(2, ins) == kreg))) {
            xa_be_x64_pp_hbm_rw(r1, kreg, kv, cval, lbl_to_bid, live_in_m, ret_mask, cons(vec![4, nth(2, ins), cval], acc))
        } else if ((!cval.is_none()) && (op == 136) && (nth(3, ins) == kreg)) {
            xa_be_x64_pp_hbm_rw(r1, kreg, kv, cval, lbl_to_bid, live_in_m, ret_mask, cons(vec![136, nth(1, ins), nth(2, ins), 11], cons(vec![4, 11, cval], acc)))
        } else if ((!cval.is_none()) && (op == 43) && (nth(3, ins) == kreg)) {
            let st43 = if (xa_list_len(ins) == 5) {
                vec![43, nth(1, ins), nth(2, ins), 11, nth(4, ins)]
            } else {
                vec![43, nth(1, ins), nth(2, ins), 11]
            };
            xa_be_x64_pp_hbm_rw(r1, kreg, kv, cval, lbl_to_bid, live_in_m, ret_mask, cons(st43, cons(vec![4, 11, cval], acc)))
        } else if ((op == 4) &&
            (nth(2, ins) == kv) &&
            pairp(r1) &&
            (head(head(r1)) == 263) &&
            (nth(1, head(r1)) == nth(1, ins)) &&
            (!(nth(2, head(r1)) == nth(1, ins))) &&
            al_truthy(&(xa_be_x64_pp_hbm_reg_dead_p(nth(1, ins), tail(r1), lbl_to_bid, live_in_m, ret_mask)))) {
            xa_be_x64_pp_hbm_rw(tail(r1), kreg, kv, cval, lbl_to_bid, live_in_m, ret_mask, cons(vec![263, kreg, nth(2, head(r1))], acc))
        } else {
            xa_be_x64_pp_hbm_rw(r1, kreg, kv, cval, lbl_to_bid, live_in_m, ret_mask, cons(ins, acc))
        }
    }
}

// local
fn xa_be_x64_pp_hbm_replace_init(pfx: Val, kreg: i64, kv: Val, cval: Val) -> Val {
    if ((!cval.is_none()) && pairp(pfx) && (head(pfx) == vec![4, kreg, cval])) {
        cons(vec![4, kreg, kv], tail(pfx))
    } else {
        cons(vec![4, kreg, kv], pfx)
    }
}

// local
fn xa_be_x64_pp_hbm_has_bt_p(xs: Val) -> bool {
    if xs.is_none() {
        None
    } else if (head(head(xs)) == 263) {
        true
    } else {
        xa_be_x64_pp_hbm_has_bt_p(tail(xs))
    }
}

/// Strict `mir-nhr`-aligned non-returning fatal trap allowlist (exact subset of `xav-amir-nhr-fatal-trap-p` and
/// `xa-be-x64-noreturn-rt-p`; excludes `rt_b_error`, `rt_err_user`, `rt_fatal_str`, and returning `rt_err_i64_msg`).
// local
fn xa_be_x64_crf_nhr_fatal_trap_p(tgt: String) -> bool {
    (
        (tgt == "rt_prim_oob") ||
        (
            (tgt == "rt_prim_oob_val") ||
            (
                (tgt == "rt_div_zero") ||
                (
                    (tgt == "rt_gc_oom") ||
                    (
                        (tgt == "rt_sb_stack_err") ||
                        (
                            (tgt == "rt_sandbox_fuel_err") ||
                            (
                                (tgt == "rt_err_pair") ||
                                (
                                    (tgt == "rt_err_pair_val") ||
                                    (
                                        (tgt == "rt_err_not_num") ||
                                        (
                                            (tgt == "rt_err_not_num_val") ||
                                            (
                                                (tgt == "rt_err_not_str") ||
                                                (
                                                    (tgt == "rt_err_not_str_val") ||
                                                    (
                                                        (tgt == "rt_err_not_vec") ||
                                                        (
                                                            (tgt == "rt_err_arity") ||
                                                            (
                                                                (tgt == "rt_err_notfn") ||
                                                                (
                                                                    (tgt == "rt_err_type") ||
                                                                    (
                                                                        (tgt == "rt_err_type_val") ||
                                                                        (
                                                                            (tgt == "rt_err_i64raw_ovf") ||
                                                                            (
                                                                                (tgt == "rt_err_not_map") ||
                                                                                (
                                                                                    (tgt == "rt_err_not_slice") ||
                                                                                    (
                                                                                        (tgt == "rt_err_i32_rng") ||
                                                                                        (
                                                                                            (tgt == "rt_err_u8_rng") ||
                                                                                            (
                                                                                                (tgt == "rt_err_depth") ||
                                                                                                (
                                                                                                    (tgt == "rt_err_str_big") ||
                                                                                                    (
                                                                                                        (tgt == "rt_err_str_big_val") ||
                                                                                                        (
                                                                                                            (tgt == "rt_err_i64_val") ||
                                                                                                            (
                                                                                                                (tgt == "rt_err_expects") ||
                                                                                                                (
                                                                                                                    (tgt == "rt_err_arity_clo") ||
                                                                                                                    (
                                                                                                                        (tgt == "rt_err_len_type") ||
                                                                                                                        (
                                                                                                                            (tgt == "rt_err_vsz") ||
                                                                                                                            (
                                                                                                                                (tgt == "rt_err_not_f64") ||
                                                                                                                                (
                                                                                                                                    (tgt == "rt_err_not_i64v") ||
                                                                                                                                    (
                                                                                                                                        (tgt == "rt_err_not_f64v") ||
                                                                                                                                        (
                                                                                                                                            (tgt == "rt_err_not_f32v") ||
                                                                                                                                            (
                                                                                                                                                (tgt == "rt_err_not_i32v") ||
                                                                                                                                                (
                                                                                                                                                    (tgt == "rt_err_not_u8v") ||
                                                                                                                                                    (
                                                                                                                                                        (tgt == "rt_err_f32add_len") ||
                                                                                                                                                        (
                                                                                                                                                            (tgt == "rt_err_i32add_len") ||
                                                                                                                                                            (
                                                                                                                                                                (tgt == "rt_err_nul") ||
                                                                                                                                                                (
                                                                                                                                                                    (tgt == "rt_err_io") ||
                                                                                                                                                                    ((tgt == "rt_err_f64_int") || ((tgt == "rt_err_arena_depth") || (tgt == "rt_err_catch_depth")))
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
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// True when `ir` satisfies `mir-nhr` self-recursive non-allocating rules: zero TC alloc/catch writes, zero `r12`/`r13`,
/// and every `(9 tgt)` call strictly targets `fn-lbl` or an audited `mir-nhr` fatal trap.
// local
fn xa_be_x64_crf_self_nogc_scan(xs: Val, fn_lbl: String) -> bool {
    if xs.is_none() {
        true
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 53) ||
            (op == 54) ||
            (op == 55) ||
            (op == 243) ||
            (op == 244) ||
            (op == 59) ||
            (op == 60) ||
            (op == 177) ||
            (op == 178)) {
            None
        } else if (((op == 71) || (op == 150)) &&
            numberp(nth(1, ins)) &&
            ((nth(1, ins) == 208) || (nth(1, ins) == 70016) || (nth(1, ins) == 70024))) {
            None
        } else if (op == 9) {
            let tgt = nth(1, ins);
            if (stringp(tgt) && ((tgt == fn_lbl) || al_truthy(&(xa_be_x64_crf_nhr_fatal_trap_p(tgt))))) {
                xa_be_x64_crf_self_nogc_scan(tail(xs), fn_lbl)
            } else {
                None
            }
        } else {
            xa_be_x64_crf_self_nogc_scan(tail(xs), fn_lbl)
        }
    }
}

/// Reachability walk checking that `want-epi` (`t` = post-prologue body, `nil` = pre-prologue shrink-wrap prefix)
/// reaches ONLY matching exits (matched epilogues iff `want-epi`, bare `(21)` iff `not want-epi`), never calls `(9 ...)`
/// before `(18 5)` (preserving 16-byte stack alignment), and never re-enters `(18 5)`.
// local
fn xa_be_x64_crf_exits_wl(xs: Val, wl: Val, seen: Val, tails: Val, saves: Val, want_epi: bool, fuel: i64) -> bool {
    if (fuel <= 0) {
        None
    } else if xs.is_none() {
        if wl.is_none() {
            true
        } else {
            xa_be_x64_crf_exits_wl(head(wl), tail(wl), seen, tails, saves, want_epi, al_wrap((fuel - 1)))
        }
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (ins == vec![18, 5]) {
            if al_truthy(&(want_epi)) {
                None
            } else if wl.is_none() {
                true
            } else {
                xa_be_x64_crf_exits_wl(head(wl), tail(wl), seen, tails, saves, want_epi, al_wrap((fuel - 1)))
            }
        } else if ((!al_truthy(&(want_epi))) && (op == 9)) {
            None
        } else if al_truthy(&({
            let em = xa_be_x64_crf_match_epi(xs, saves);
            (!em.is_none())
        })) {
            if (!al_truthy(&(want_epi))) {
                None
            } else if wl.is_none() {
                true
            } else {
                xa_be_x64_crf_exits_wl(head(wl), tail(wl), seen, tails, saves, want_epi, al_wrap((fuel - 1)))
            }
        } else if (op == 21) {
            if al_truthy(&(want_epi)) {
                None
            } else if wl.is_none() {
                true
            } else {
                xa_be_x64_crf_exits_wl(head(wl), tail(wl), seen, tails, saves, want_epi, al_wrap((fuel - 1)))
            }
        } else if (((op == 7) || (op == 8)) && tails.contains_key(nth(1, ins))) {
            let lbl = nth(1, ins);
            if seen.contains_key(lbl) {
                if wl.is_none() {
                    true
                } else {
                    xa_be_x64_crf_exits_wl(head(wl), tail(wl), seen, tails, saves, want_epi, al_wrap((fuel - 1)))
                }
            } else {
                xa_be_x64_crf_exits_wl(tails.get(lbl), wl, map_put(seen, lbl, true), tails, saves, want_epi, al_wrap((fuel - 1)))
            }
        } else if ((op == 7) || (op == 8) || (op == 75)) {
            if wl.is_none() {
                true
            } else {
                xa_be_x64_crf_exits_wl(head(wl), tail(wl), seen, tails, saves, want_epi, al_wrap((fuel - 1)))
            }
        } else if (((op == 5) || (op == 6)) && tails.contains_key(nth(2, ins))) {
            let lbl = nth(2, ins);
            if seen.contains_key(lbl) {
                xa_be_x64_crf_exits_wl(tail(xs), wl, seen, tails, saves, want_epi, al_wrap((fuel - 1)))
            } else {
                xa_be_x64_crf_exits_wl(tail(xs), cons(tails.get(lbl), wl), map_put(seen, lbl, true), tails, saves, want_epi, al_wrap((fuel - 1)))
            }
        } else if (op == 0) {
            let lbl = nth(1, ins);
            if seen.contains_key(lbl) {
                if wl.is_none() {
                    true
                } else {
                    xa_be_x64_crf_exits_wl(head(wl), tail(wl), seen, tails, saves, want_epi, al_wrap((fuel - 1)))
                }
            } else {
                xa_be_x64_crf_exits_wl(tail(xs), wl, map_put(seen, lbl, true), tails, saves, want_epi, al_wrap((fuel - 1)))
            }
        } else {
            xa_be_x64_crf_exits_wl(tail(xs), wl, seen, tails, saves, want_epi, al_wrap((fuel - 1)))
        }
    }
}

/// Find the instruction tail immediately after the matched prologue `(18 5) ...`, or nil.
// local
fn xa_be_x64_crf_after_pro(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(xs) == vec![18, 5]) {
        let pm = xa_be_x64_crf_match_pro(xs);
        if pm.is_none() {
            None
        } else {
            tail(pm)
        }
    } else {
        xa_be_x64_crf_after_pro(tail(xs))
    }
}

/// True when `ir` is eligible for SysV self-recursive zero-alloc push/pop compaction (disjoint pre/post exits, no r12/r13).
pub fn xa_be_x64_crf_self_nogc_ok_p(ir: Val, saves: Val, used_cs: i64, has_trap_jmp: Val) -> bool {
    if (!al_truthy(&(has_trap_jmp))) {
        if ((used_cs & 12288) == 0) {
            if (!al_truthy(&(xa_be_x64_crf_has_heap_p(saves)))) {
                if pairp(ir) {
                    if (head(head(ir)) == 0) {
                        if stringp(nth(1, head(ir))) {
                            if al_truthy(&(xa_be_x64_crf_self_nogc_scan(ir, nth(1, head(ir))))) {
                                {
                                    let after = xa_be_x64_crf_after_pro(ir);
                                    let tails = xa_be_x64_pp_lbl_tails(ir, HashMap::new());
                                    if (!after.is_none()) {
                                        if al_truthy(&(xa_be_x64_crf_exits_wl(ir, None, HashMap::new(), tails, saves, None, 2048))) {
                                            xa_be_x64_crf_exits_wl(after, None, HashMap::new(), tails, saves, true, 2048)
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

/// Run final x86-64 MIR polish passes (`inv-br` -> `hoist-bt-mask` -> `demote-movsxd-rx32` -> `reloc-bridge` -> `thread-cmp-jmp` -> `align-back-loops`).
pub fn xa_be_x64_pp_hoist_bt_mask_ex(ir: Val, no_mv_ret_p: Val, reloc_ok_p: Val) -> Val {
    let ir0 = xa_be_x64_pp_inv_br_rw(ir, None);
    let hbm = if (!al_truthy(&(xa_be_x64_pp_hbm_has_bt_p(ir0)))) {
        cons(ir0, None)
    } else {
        {
            let ref_m = xa_be_x64_collect_ref_lbls(ir0, HashMap::new());
            let pro = xa_be_x64_pp_hbm_pro(ir0, 0, ref_m, None, HashMap::new(), HashMap::new(), 0);
            if pro.is_none() {
                cons(ir0, None)
            } else {
                let pfx = nth(0, pro);
                let sm = nth(1, pro);
                let rest = nth(2, pro);
                let cm = nth(3, pro);
                let pw_m = nth(4, pro);
                let sp = xa_be_x64_lv_split(
                    ir0,
                    ref_m,
                    None,
                    0,
                    None,
                    None,
                    None,
                    (!al_truthy(&(no_mv_ret_p))),
                    None,
                    HashMap::new()
                );
                let blks_raw = nth(0, sp);
                let lbl_to_bid = nth(1, sp);
                let ret_mask = (if al_truthy(&(nth(2, sp))) { 61759 } else { (if al_eq(no_mv_ret_p, sym("sr1")) { 61497 } else { 61501 }) });
                let ret_blk = (if al_truthy(&(nth(2, sp))) { 263 } else { (if al_eq(no_mv_ret_p, sym("sr1")) { 0 } else { 4 }) });
                let blks = if blks_raw.is_none() {
                    None
                } else {
                    xa_be_x64_lv_prep_blks(blks_raw, lbl_to_bid, None, ret_mask, None)
                };
                let live_in_m = (if blks.is_none() { None } else { xa_be_x64_lv_solve(blks, blks.len()) });
                if live_in_m.is_none() {
                    cons(ir0, None)
                } else {
                    let sc = xa_be_x64_pp_hbm_scan(rest, sm, cm, lbl_to_bid, live_in_m, ret_mask, (pw_m | ret_blk), ret_blk, 0, HashMap::new());
                    if (sc.is_none() || ((nth(1, sc)).len() == 0)) {
                        cons(ir0, vec![lbl_to_bid, live_in_m, ret_mask, -1])
                    } else {
                        let bk = xa_be_x64_pp_hbm_best_k(map_keys(nth(1, sc)), nth(1, sc), None, 0);
                        let kv = (if bk.is_none() { None } else { head(bk) });
                        let bc = (if bk.is_none() { 0 } else { tail(bk) });
                        let fr = if kv.is_none() {
                            -1
                        } else {
                            xa_be_x64_pp_hbm_pick_reg(vec![14, 15, 3, 12, 13], sm, nth(0, sc))
                        };
                        let cr = if ((fr < 0) && (!kv.is_none()) && (bc >= 5) && (al_wrap((2 * bc)) > nth(3, sc))) {
                            xa_be_x64_pp_hbm_pick_reg(vec![3, 14, 15, 12, 13, 0, 1, 2, 8, 9, 10], cm, nth(2, sc))
                        } else {
                            -1
                        };
                        let kreg = (if (fr >= 0) { fr } else { cr });
                        let cval = (if ((fr < 0) && (cr >= 0)) { cm.get(cr) } else { None });
                        if (kreg < 0) {
                            cons(ir0, vec![lbl_to_bid, live_in_m, ret_mask, -1])
                        } else {
                            cons(
                                xa_rev_prepend(
                                    xa_be_x64_pp_hbm_replace_init(pfx, kreg, kv, cval),
                                    xa_be_x64_pp_hbm_rw(rest, kreg, kv, cval, lbl_to_bid, live_in_m, ret_mask, None)
                                ),
                                vec![lbl_to_bid, live_in_m, ret_mask, kreg]
                            )
                        }
                    }
                }
            }
        }
    };
    let ir_dm0 = xa_be_x64_pp_demote_movsxd_rx32_ex(head(hbm), no_mv_ret_p, tail(hbm));
    let sld_r = if al_eq(reloc_ok_p, sym("o2")) {
        xa_be_x64_pp_sink_ld32_cmp_ex(ir_dm0, no_mv_ret_p, tail(hbm))
    } else {
        cons(ir_dm0, tail(hbm))
    };
    let ir_sld = head(sld_r);
    let ir_lc = if al_eq(reloc_ok_p, sym("o2")) {
        xa_be_x64_pp_lc_stlf(ir_sld, no_mv_ret_p, (if al_eq(ir_sld, ir_dm0) { tail(sld_r) } else { None }))
    } else {
        ir_sld
    };
    let ir_dm1 = if al_truthy(&(reloc_ok_p)) {
        xa_be_x64_pp_cmov_stlf_fwd(ir_lc, no_mv_ret_p, (if (al_eq(ir_lc, ir_sld) && al_eq(ir_sld, ir_dm0)) { tail(hbm) } else { None }))
    } else {
        ir_lc
    };
    let ir_dm = xa_be_x64_pp_thread_cmp_jmp(ir_dm1);
    let ir_rb = (if al_truthy(&(reloc_ok_p)) { xa_be_x64_pp_reloc_bridge(ir_dm) } else { ir_dm });
    xa_be_x64_pp_align_back_loops_ex(ir_rb, al_eq(reloc_ok_p, sym("o2")))
}

pub fn xa_be_x64_pp_hoist_bt_mask(ir: Val, no_mv_ret_p: Val) -> Val {
    xa_be_x64_pp_hoist_bt_mask_ex(ir, no_mv_ret_p, None)
}

pub fn xa_be_x64_pp_dm120_lbl_map(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        xa_be_x64_pp_dm120_lbl_map(tail(xs), if ((head(ins) == 0) && al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins))))) {
            map_put(m, nth(1, ins), tail(xs))
        } else {
            m
        })
    }
}

/// True when `d` is dead at `xs`: either proven dead by `xa-be-x64-pp-r2-dead-sr-p`, or `d == 0` (`%rax`)
/// immediately before a direct Alien `xfn_` call (never varargs; never reads `%rax` on entry; overwrites `%rax`).
// local
fn xa_be_x64_pp_dm120_dead_p(d: i64, xs: Val, lt_m: Val, no_mv_ret_p: Val) -> bool {
    al_or(
        xa_be_x64_pp_r2_dead_sr_p(d, xs, lt_m, no_mv_ret_p, 96),
        || if (d == 0) {
            if pairp(xs) {
                {
                    let i0 = head(xs);
                    let o0 = head(i0);
                    let c_ins = (if (o0 == 9) { i0 } else { (if ((o0 == 1) && (!(nth(2, i0) == 0)) && pairp(tail(xs)) && (head(head(tail(xs))) == 9)) { head(tail(xs)) } else { None }) });
                    if (!c_ins.is_none()) {
                        if stringp(nth(1, c_ins)) {
                            (if ((nth(1, c_ins)).len() >= 4) { string_eq_at(nth(1, c_ins), 0, "xfn_") } else { None })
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
    )
}

/// True when `d` is only read in low-32-bit positions (`43`/`136` value operand) across a straight-line window `k`
/// of non-clobbering 32-bit loads/stores and is dead afterwards (demotes interleaved 2-load/2-store swaps!).
// local
fn xa_be_x64_pp_dm120_low32_win_p(d: i64, xs: Val, k: i64, lt_m: Val, no_mv_ret_p: Val, seen: Val) -> bool {
    if (al_truthy(&(seen)) && al_truthy(&(xa_be_x64_pp_dm120_dead_p(d, xs, lt_m, no_mv_ret_p)))) {
        true
    } else if (xs.is_none() || (k <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 43) && (!(nth(1, ins) == d)) && (!(nth(2, ins) == d))) {
            xa_be_x64_pp_dm120_low32_win_p(d, tail(xs), al_wrap((k - 1)), lt_m, no_mv_ret_p, (if al_truthy(&(seen)) { seen } else { (nth(3, ins) == d) }))
        } else if ((op == 136) && (!(nth(1, ins) == d))) {
            xa_be_x64_pp_dm120_low32_win_p(d, tail(xs), al_wrap((k - 1)), lt_m, no_mv_ret_p, (if al_truthy(&(seen)) { seen } else { (nth(3, ins) == d) }))
        } else if (((op == 120) || (op == 42)) &&
            (!(nth(1, ins) == d)) &&
            (!(nth(2, ins) == d)) &&
            (!(nth(3, ins) == d))) {
            xa_be_x64_pp_dm120_low32_win_p(d, tail(xs), al_wrap((k - 1)), lt_m, no_mv_ret_p, seen)
        } else if ((op == 135) && (!(nth(1, ins) == d)) && (!(nth(2, ins) == d))) {
            xa_be_x64_pp_dm120_low32_win_p(d, tail(xs), al_wrap((k - 1)), lt_m, no_mv_ret_p, seen)
        } else {
            None
        }
    }
}

/// True when `d` is consumed solely by a zero-testing `or` chain (`(25 a b)` -> `[(25 ...)]` -> `[(28 a a)]` -> `(5|6 "e"|"ne" L)`)
/// across up to `k` non-clobbering 32-bit loads, with every `or`-accumulated reg & RFLAGS dead on both exits.
/// Bit-exact: `(sext32(x) | y) == 0 <=> (zext32(x) | y) == 0` when `y`'s high 32 bits match `0` iff `y == 0` (true for all zext32/sext32)!
// local
fn xa_be_x64_pp_dm120_or0_p(d: i64, xs: Val, k: i64, lt_m: Val, no_mv_ret_p: Val, or_done: bool) -> bool {
    if (xs.is_none() || (k <= 0)) {
        None
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        let op = head(ins);
        if (al_truthy(&(or_done)) &&
            ((op == 5) || (op == 6)) &&
            ((nth(1, ins) == "e") || (nth(1, ins) == "ne"))) {
            let tl = lt_m.get(nth(2, ins));
            if (!tl.is_none()) {
                if al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(d, cons(ins, r1), lt_m, no_mv_ret_p, 96))) {
                    if al_truthy(&(xa_be_x64_pp_r2_flags_dead_lt_p(r1, lt_m, 16))) {
                        xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, 16)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else if (al_truthy(&(or_done)) && (op == 28) && (nth(1, ins) == d) && (nth(2, ins) == d)) {
            xa_be_x64_pp_dm120_or0_p(d, r1, al_wrap((k - 1)), lt_m, no_mv_ret_p, true)
        } else if ((op == 25) &&
            ((nth(1, ins) == d) || (nth(2, ins) == d)) &&
            (!(nth(1, ins) == 4)) &&
            (!(nth(1, ins) == 5))) {
            let dst = nth(1, ins);
            if al_truthy(&((if (dst == d) { true } else { xa_be_x64_pp_r2_dead_sr_p(d, r1, lt_m, no_mv_ret_p, 96) }))) {
                xa_be_x64_pp_dm120_or0_p(dst, r1, al_wrap((k - 1)), lt_m, no_mv_ret_p, true)
            } else {
                None
            }
        } else if (((op == 120) || (op == 42)) &&
            (!(nth(1, ins) == d)) &&
            (!(nth(2, ins) == d)) &&
            (!(nth(3, ins) == d))) {
            xa_be_x64_pp_dm120_or0_p(d, r1, al_wrap((k - 1)), lt_m, no_mv_ret_p, or_done)
        } else if (((op == 135) || (op == 261)) && (!(nth(1, ins) == d)) && (!(nth(2, ins) == d))) {
            xa_be_x64_pp_dm120_or0_p(d, r1, al_wrap((k - 1)), lt_m, no_mv_ret_p, or_done)
        } else {
            None
        }
    }
}

/// Helper for `dm120` Case (C): true when `xs` starts with `(28 d d | 10 d K)` (`0 <= K <= 2^31-1`) + `(5 "e"|"ne" L)`
/// with flags dead and `d` dead (or low-32-store-only) on both exits.
// local
fn xa_be_x64_pp_dm120_c_p(d: i64, xs: Val, lt_m: Val, no_mv_ret_p: Val) -> bool {
    if ((!pairp(xs)) || (!pairp(tail(xs)))) {
        None
    } else {
        let i1 = head(xs);
        let i2 = head(tail(xs));
        let r2 = tail(tail(xs));
        let o1 = head(i1);
        let o2 = head(i2);
        if (o2 == 5) {
            if ((nth(1, i2) == "e") || (nth(1, i2) == "ne")) {
                if (((o1 == 28) && (nth(1, i1) == d) && (nth(2, i1) == d)) ||
                        ((o1 == 10) &&
                            (nth(1, i1) == d) &&
                            numberp(nth(2, i1)) &&
                            (!(f64p(nth(2, i1)))) &&
                            (nth(2, i1) >= 0) &&
                            (nth(2, i1) <= 2147483647))) {
                    {
                        let tl = lt_m.get(nth(2, i2));
                        if (!tl.is_none()) {
                            if al_truthy(&(xa_be_x64_pp_r2_flags_dead_lt_p(r2, lt_m, 16))) {
                                if al_truthy(&(xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, 16))) {
                                    al_or(
                                        xa_be_x64_pp_r2_dead_sr_p(d, cons(i2, r2), lt_m, no_mv_ret_p, 96),
                                        || if al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(d, tl, lt_m, no_mv_ret_p, 96))) {
                                            xa_be_x64_pp_dm120_low32_win_p(d, r2, 2, lt_m, no_mv_ret_p, None)
                                        } else {
                                            None
                                        }
                                    )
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

/// Helper for `dm120` Case (C2): skip one independent `(22|10|28) + (5 cc L0)` (with `d` untouched and dead at `L0`)
/// before a Case (C) test/cmp on `d`, plus Case (F): optional `(0 L)` followed by `(145 32 d2 d)` (`sext32`, reads only low 32b).
// local
fn xa_be_x64_pp_dm120_ext_p(d: i64, r1: Val, lt_m: Val, no_mv_ret_p: Val) -> bool {
    let i1 = head(r1);
    let i2 = head(tail(r1));
    let r2 = tail(tail(r1));
    let o1 = head(i1);
    let o2 = head(i2);
    al_or(
        if (o2 == 5) {
            if ((((o1 == 22) || (o1 == 28)) && (!(nth(1, i1) == d)) && (!(nth(2, i1) == d))) ||
                    ((o1 == 10) && (!(nth(1, i1) == d)))) {
                {
                    let tl0 = lt_m.get(nth(2, i2));
                    if (!tl0.is_none()) {
                        if al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(d, tl0, lt_m, no_mv_ret_p, 96))) {
                            xa_be_x64_pp_dm120_c_p(d, r2, lt_m, no_mv_ret_p)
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
        },
        || {
            let nx = (if (o1 == 0) { i2 } else { i1 });
            let rn = (if (o1 == 0) { r2 } else { tail(r1) });
            if (head(nx) == 145) {
                if (nth(1, nx) == 32) {
                    if (nth(3, nx) == d) {
                        (if (nth(2, nx) == d) { true } else { xa_be_x64_pp_r2_dead_sr_p(d, rn, lt_m, no_mv_ret_p, 96) })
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
    )
}

// local
fn xa_be_x64_pp_dm120_ok_p(d: i64, r1: Val, lt_m: Val, no_mv_ret_p: Val) -> bool {
    if ((d == 4) || (d == 5) || (!pairp(r1)) || (!pairp(tail(r1)))) {
        None
    } else {
        let i1 = head(r1);
        let i2 = head(tail(r1));
        let r2 = tail(tail(r1));
        let o1 = head(i1);
        let o2 = head(i2);
        if ((o1 == 263) &&
            (nth(2, i1) == d) &&
            (!(nth(1, i1) == d)) &&
            (o2 == 5) &&
            ((nth(1, i2) == "b") || (nth(1, i2) == "ae"))) {
            let tl1 = lt_m.get(nth(2, i2));
            if (!tl1.is_none()) {
                if al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(d, tl1, lt_m, no_mv_ret_p, 96))) {
                    al_or(
                        xa_be_x64_pp_r2_dead_sr_p(d, r2, lt_m, no_mv_ret_p, 96),
                        || if pairp(r2) {
                            if pairp(tail(r2)) {
                                {
                                    let c3 = head(r2);
                                    let j3 = head(tail(r2));
                                    let r3 = tail(tail(r2));
                                    let tl2 = (if (head(j3) == 5) { lt_m.get(nth(2, j3)) } else { None });
                                    if (head(c3) == 10) {
                                        if (nth(1, c3) == d) {
                                            if numberp(nth(2, c3)) {
                                                if (!(f64p(nth(2, c3)))) {
                                                    if (nth(2, c3) >= 0) {
                                                        if (nth(2, c3) <= 2147483647) {
                                                            if (head(j3) == 5) {
                                                                if ((nth(1, j3) == "e") || (nth(1, j3) == "ne")) {
                                                                    if (!tl2.is_none()) {
                                                                        if al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(d, cons(j3, r3), lt_m, no_mv_ret_p, 96))) {
                                                                            if al_truthy(&(xa_be_x64_pp_r2_flags_dead_lt_p(r3, lt_m, 16))) {
                                                                                xa_be_x64_pp_r2_flags_dead_lt_p(tl2, lt_m, 16)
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
                                    }
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    )
                } else {
                    None
                }
            } else {
                None
            }
        } else if (((o1 == 31) || (o1 == 32) || (o1 == 33)) &&
            (nth(1, i1) == d) &&
            (((o2 == 43) && (nth(3, i2) == d) && (!(nth(1, i2) == d)) && (!(nth(2, i2) == d))) ||
                ((o2 == 136) && (nth(3, i2) == d) && (!(nth(1, i2) == d)))) &&
            al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(d, r2, lt_m, no_mv_ret_p, 96))) &&
            al_truthy(&(xa_be_x64_pp_r2_flags_dead_lt_p(r2, lt_m, 16)))) {
            true
        } else if al_truthy(&(xa_be_x64_pp_dm120_c_p(d, r1, lt_m, no_mv_ret_p))) {
            true
        } else if al_truthy(&(xa_be_x64_pp_dm120_ext_p(d, r1, lt_m, no_mv_ret_p))) {
            true
        } else if al_truthy(&(xa_be_x64_pp_dm120_low32_win_p(d, r1, 4, lt_m, no_mv_ret_p, None))) {
            true
        } else if al_truthy(&(xa_be_x64_pp_dm120_or0_p(d, r1, 5, lt_m, no_mv_ret_p, None))) {
            true
        } else {
            None
        }
    }
}

/// Demote `op 120` (`movsxd r64, dword [b+i*4+d]`) -> zero-extending `op 42` (`mov r32, dword [b+i*4+d]`)
/// whenever `d`'s upper 32 bits are provably unobservable (Patterns A/B/C/D), eliminating Zen 4's ~12-cycle
/// 32->64 sign-extending STLF replay stall with ZERO extra instructions!
/// R21-2: Parallelize 32-bit in-place `+1` overflow checks & break serial copy chains:
///   (1) `(135 d b o) (145 32 d d) (11 d 1) (10 d 2147483647) (5 "g" L) [(0 Lmid-unref)] (136 b o d)` with `d` & flags
///       dead at `L` and after `(136 b o d)` -> `(135 d b o) (10 d 2147483647) (5 "e" L) (11 d 1) (136 b o d)`.
///   (2) `(1 b a) (1 c b)` -> `(1 b a) (1 c a)`, and `(1 b a) (10 b K)` -> `(1 b a) (10 a K)` (breaks serial chains!).
/// R24-3: Exact 32-bit `add32-ri` (`op 266`) + `jo` overflow-check fusion for in-place `i32` `+K` (`1 <= K <= 127`)
/// increments on `[b+o]` (eliminates `movslq` + 7-byte `cmp $0x7fffffff` while preserving exact `INT32_MAX` trap).
// local
fn xa_be_x64_pp_i32_inc_try(xs: Val, lt_m: Val, ref_m: Val, has_ind: bool, no_mv_ret_p: Val) -> Val {
    if (xs.is_none() ||
        tail(xs).is_none() ||
        tail(tail(xs)).is_none() ||
        tail(tail(tail(xs))).is_none() ||
        tail(tail(tail(tail(xs)))).is_none()) {
        None
    } else {
        let i0 = head(xs);
        let i1 = head(tail(xs));
        let i2 = nth(2, xs);
        let i3 = nth(3, xs);
        let i4 = nth(4, xs);
        let t5 = tail(tail(tail(tail(tail(xs)))));
        if ((head(i0) == 135) &&
            pairp(t5) &&
            al_truthy(&({
                let skip_l = if (!al_truthy(&(has_ind))) {
                    if pairp(tail(t5)) {
                        if (head(head(t5)) == 0) {
                            if al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(t5))))) {
                                (!(ref_m.contains_key(nth(1, head(t5)))))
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
                let i5 = (if al_truthy(&(skip_l)) { head(tail(t5)) } else { head(t5) });
                let rest = (if al_truthy(&(skip_l)) { tail(tail(t5)) } else { tail(t5) });
                let d = nth(1, i0);
                let b = nth(2, i0);
                let o = nth(3, i0);
                if (!(d == 4)) {
                    if (!(d == 5)) {
                        if (!(d == b)) {
                            if (i1 == vec![145, 32, d, d]) {
                                if (head(i2) == 11) {
                                    if (nth(1, i2) == d) {
                                        if numberp(nth(2, i2)) {
                                            if (!(f64p(nth(2, i2)))) {
                                                if (nth(2, i2) >= 1) {
                                                    if (nth(2, i2) <= 127) {
                                                        if (i3 == vec![10, d, 2147483647]) {
                                                            if (head(i4) == 5) {
                                                                if (nth(1, i4) == "g") {
                                                                    if (i5 == vec![136, b, o, d]) {
                                                                        {
                                                                            let tl = lt_m.get(nth(2, i4));
                                                                            if (!tl.is_none()) {
                                                                                if al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(d, tl, lt_m, no_mv_ret_p, 96))) {
                                                                                    if al_truthy(&(xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, 16))) {
                                                                                        if al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(d, rest, lt_m, no_mv_ret_p, 96))) {
                                                                                            xa_be_x64_pp_r2_flags_dead_lt_p(rest, lt_m, 16)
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
            }))) {
            let skip_l = if (!al_truthy(&(has_ind))) {
                if pairp(tail(t5)) {
                    if (head(head(t5)) == 0) {
                        if al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(t5))))) {
                            (!(ref_m.contains_key(nth(1, head(t5)))))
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
            let i5 = (if al_truthy(&(skip_l)) { head(tail(t5)) } else { head(t5) });
            let rest = (if al_truthy(&(skip_l)) { tail(tail(t5)) } else { tail(t5) });
            cons(vec![i0, vec![266, nth(1, i0), nth(2, i2)], vec![5, "o", nth(2, i4)], i5], rest)
        } else if ((head(i0) == 135) &&
            al_truthy(&({
                let d = nth(1, i0);
                let b = nth(2, i0);
                let o = nth(3, i0);
                if (!(d == 4)) {
                    if (!(d == 5)) {
                        if (!(d == b)) {
                            if (i1 == vec![10, d, 2147483647]) {
                                if (head(i2) == 5) {
                                    if (nth(1, i2) == "e") {
                                        if (i3 == vec![11, d, 1]) {
                                            if (i4 == vec![136, b, o, d]) {
                                                {
                                                    let tl = lt_m.get(nth(2, i2));
                                                    if (!tl.is_none()) {
                                                        if al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(d, tl, lt_m, no_mv_ret_p, 96))) {
                                                            if al_truthy(&(xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, 16))) {
                                                                if al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(d, t5, lt_m, no_mv_ret_p, 96))) {
                                                                    xa_be_x64_pp_r2_flags_dead_lt_p(t5, lt_m, 16)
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
            }))) {
            cons(vec![i0, vec![266, nth(1, i0), 1], vec![5, "o", nth(2, i2)], i4], t5)
        } else {
            None
        }
    }
}

/// R24-3B: Exact 32-bit `add32-ri` (`op 266`) + `jo` fusion for indexed `i32` `-1` decrements (also folding trailing
/// `cmp d, 1; je/jne L2` into the zero flag already set by `addl $-1, d32`, preserved across `jo` and `movl`!).
// local
fn xa_be_x64_pp_i32_dec_try(xs: Val, lt_m: Val, no_mv_ret_p: Val) -> Val {
    if (xs.is_none() ||
        tail(xs).is_none() ||
        tail(tail(xs)).is_none() ||
        tail(tail(tail(xs))).is_none() ||
        tail(tail(tail(tail(xs)))).is_none()) {
        None
    } else {
        let i0 = head(xs);
        let i1 = head(tail(xs));
        let i2 = nth(2, xs);
        let i3 = nth(3, xs);
        let i4 = nth(4, xs);
        let r5 = tail(tail(tail(tail(tail(xs)))));
        if ((head(i0) == 120) &&
            (head(i1) == 14) &&
            (head(i2) == 10) &&
            (head(i3) == 5) &&
            (head(i4) == 43) &&
            al_truthy(&({
                let d = nth(1, i0);
                let b = nth(2, i0);
                let ix = nth(3, i0);
                let disp = xa_idx_disp(i0);
                let r = nth(1, i1);
                (
                    (!(d == 4)) &&
                    (
                        (!(d == 5)) &&
                        (
                            (!(r == 4)) &&
                            (
                                (!(r == 5)) &&
                                (
                                    (!(d == b)) &&
                                    (
                                        (!(d == ix)) &&
                                        (
                                            (!(r == d)) &&
                                            (
                                                (!(r == b)) &&
                                                (
                                                    (!(r == ix)) &&
                                                    (
                                                        (nth(2, i1) == d) &&
                                                        (
                                                            (nth(3, i1) == -1) &&
                                                            (
                                                                (nth(1, i2) == r) &&
                                                                (
                                                                    (nth(2, i2) == -2147483648) &&
                                                                    (
                                                                        (nth(1, i3) == "l") &&
                                                                        ((nth(1, i4) == b) && ((nth(2, i4) == ix) && ((nth(3, i4) == r) && (xa_idx_disp(i4) == disp))))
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
            }))) {
            let d = nth(1, i0);
            let b = nth(2, i0);
            let ix = nth(3, i0);
            let disp = xa_idx_disp(i0);
            let r = nth(1, i1);
            let tl = lt_m.get(nth(2, i3));
            let st_d = (if (xa_list_len(i4) == 5) { vec![43, b, ix, d, nth(4, i4)] } else { vec![43, b, ix, d] });
            let tr_ok = if (!tl.is_none()) {
                if al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(d, tl, lt_m, no_mv_ret_p, 96))) {
                    if al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(r, tl, lt_m, no_mv_ret_p, 96))) {
                        xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, 16)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            };
            if (!al_truthy(&(tr_ok))) {
                None
            } else {
                if (pairp(r5) &&
                    pairp(tail(r5)) &&
                    (head(r5) == vec![10, d, 1]) &&
                    (head(head(tail(r5))) == 5) &&
                    ((nth(1, head(tail(r5))) == "e") || (nth(1, head(tail(r5))) == "ne")) &&
                    al_truthy(&({
                        let j2 = head(tail(r5));
                        let r7 = tail(tail(r5));
                        let tl2 = lt_m.get(nth(2, j2));
                        if (!tl2.is_none()) {
                            if al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(d, tl2, lt_m, no_mv_ret_p, 96))) {
                                if al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(r, tl2, lt_m, no_mv_ret_p, 96))) {
                                    if al_truthy(&(xa_be_x64_pp_r2_flags_dead_lt_p(tl2, lt_m, 16))) {
                                        if al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(d, r7, lt_m, no_mv_ret_p, 96))) {
                                            if al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(r, r7, lt_m, no_mv_ret_p, 96))) {
                                                xa_be_x64_pp_r2_flags_dead_lt_p(r7, lt_m, 16)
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
                    }))) {
                    cons(
                        vec![vec![42, d, b, ix, disp], vec![266, d, -1], vec![5, "o", nth(2, i3)], st_d, head(tail(r5))],
                        tail(tail(r5))
                    )
                } else if (al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(d, r5, lt_m, no_mv_ret_p, 96))) &&
                    al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(r, r5, lt_m, no_mv_ret_p, 96))) &&
                    al_truthy(&(xa_be_x64_pp_r2_flags_dead_lt_p(r5, lt_m, 16)))) {
                    cons(vec![vec![42, d, b, ix, disp], vec![266, d, -1], vec![5, "o", nth(2, i3)], st_d], r5)
                } else {
                    None
                }
            }
        } else {
            None
        }
    }
}

/// Forward copy `(1 b a)` through up to `k` straight-line instructions that do not modify `a` or `b`,
/// replacing reads of `b` in `(1 c b)`, `(10 b K)`, `(28 b b)`, `(34|35|36)`-transparent ops with `a`;
/// returns updated suffix `(cons chg new-r1)`. If `b` is dead in `new-r1`, the caller drops `(1 b a)`!
// local
fn xa_be_x64_pp_cp_rw_win(b: i64, a: i64, xs: Val, k: i64, acc: Val, chg: Val) -> Val {
    if (xs.is_none() || (k <= 0)) {
        cons(chg, xa_rev_prepend(acc, xs))
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 1) &&
            (nth(2, ins) == b) &&
            (!(nth(1, ins) == a)) &&
            (!(nth(1, ins) == b)) &&
            (!(nth(1, ins) == 4)) &&
            (!(nth(1, ins) == 5))) {
            xa_be_x64_pp_cp_rw_win(b, a, tail(xs), al_wrap((k - 1)), cons(vec![1, nth(1, ins), a], acc), true)
        } else if ((op == 10) && (nth(1, ins) == b)) {
            xa_be_x64_pp_cp_rw_win(b, a, tail(xs), al_wrap((k - 1)), cons(vec![10, a, nth(2, ins)], acc), true)
        } else if ((op == 22) && ((nth(1, ins) == b) || (nth(2, ins) == b))) {
            xa_be_x64_pp_cp_rw_win(b, a, tail(xs), al_wrap((k - 1)), cons(
                vec![
                    22,
                    (if (nth(1, ins) == b) { a } else { nth(1, ins) }),
                    (if (nth(2, ins) == b) { a } else { nth(2, ins) })
                ],
                acc
            ), true)
        } else if ((op == 28) && (nth(1, ins) == b) && (nth(2, ins) == b)) {
            xa_be_x64_pp_cp_rw_win(b, a, tail(xs), al_wrap((k - 1)), cons(vec![28, a, a], acc), true)
        } else if (((op == 34) ||
                (op == 35) ||
                (op == 36) ||
                (op == 11) ||
                (op == 12) ||
                (op == 31) ||
                (op == 32) ||
                (op == 33)) &&
            (!(nth(1, ins) == a)) &&
            (!(nth(1, ins) == b))) {
            xa_be_x64_pp_cp_rw_win(b, a, tail(xs), al_wrap((k - 1)), cons(ins, acc), chg)
        } else if (((op == 1) || (op == 4) || (op == 14)) &&
            (!(nth(1, ins) == a)) &&
            (!(nth(1, ins) == b)) &&
            ((op == 4) || (!(nth(2, ins) == b)))) {
            xa_be_x64_pp_cp_rw_win(b, a, tail(xs), al_wrap((k - 1)), cons(ins, acc), chg)
        } else if ((op == 43) && (!(nth(1, ins) == b)) && (!(nth(2, ins) == b))) {
            if (nth(3, ins) == b) {
                xa_be_x64_pp_cp_rw_win(b, a, tail(xs), al_wrap((k - 1)), cons(
                    if (xa_list_len(ins) == 5) {
                        vec![43, nth(1, ins), nth(2, ins), a, nth(4, ins)]
                    } else {
                        vec![43, nth(1, ins), nth(2, ins), a]
                    },
                    acc
                ), true)
            } else {
                xa_be_x64_pp_cp_rw_win(b, a, tail(xs), al_wrap((k - 1)), cons(ins, acc), chg)
            }
        } else if ((op == 136) && (!(nth(1, ins) == b))) {
            if (nth(3, ins) == b) {
                xa_be_x64_pp_cp_rw_win(b, a, tail(xs), al_wrap((k - 1)), cons(vec![136, nth(1, ins), nth(2, ins), a], acc), true)
            } else {
                xa_be_x64_pp_cp_rw_win(b, a, tail(xs), al_wrap((k - 1)), cons(ins, acc), chg)
            }
        } else {
            cons(chg, xa_rev_prepend(acc, xs))
        }
    }
}

/// True when `lbl` appears in the leading run of `(0 Lx)` labels of `xs` (never crosses `(51)`/`(191)` align NOPs).
// local
fn xa_be_x64_pp_inv_lead_lbl_p(xs: Val, lbl: Val) -> bool {
    if xs.is_none() {
        None
    } else {
        let op = head(head(xs));
        if (op == 0) {
            if (nth(1, head(xs)) == lbl) {
                true
            } else {
                xa_be_x64_pp_inv_lead_lbl_p(tail(xs), lbl)
            }
        } else {
            None
        }
    }
}

/// Invert conditional-over-unconditional jump `(5|6 cc L1) (7|8 L2) (0 Lx)* (0 L1)` -> `(5 inv(cc) L2) ...`
/// for local targets `L2` (preserves `fix-ext-jcc` invariant; always emits rel32 `op 5`; zero change to RFLAGS).
// local
fn xa_be_x64_pp_inv_br_rw(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let i0 = head(xs);
        let r1 = tail(xs);
        let o0 = head(i0);
        if (((o0 == 5) || (o0 == 6)) &&
            al_truthy(&(xa_be_x64_invertible_cc_p(nth(1, i0)))) &&
            pairp(r1) &&
            ((head(head(r1)) == 7) || (head(head(r1)) == 8)) &&
            al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(r1))))) &&
            (!(nth(2, i0) == nth(1, head(r1)))) &&
            al_truthy(&(xa_be_x64_pp_inv_lead_lbl_p(tail(r1), nth(2, i0))))) {
            xa_be_x64_pp_inv_br_rw(tail(r1), cons(vec![5, xa_be_x64_invert_cc(nth(1, i0)), nth(1, head(r1))], acc))
        } else {
            xa_be_x64_pp_inv_br_rw(r1, cons(i0, acc))
        }
    }
}

/// Pick a caller-saved scratch register dead at `xs` (all rewritten sites kill `tr` before reading it, preserving `live_in`).
// local
fn xa_be_x64_pp_pick_dead_cs(cands: Val, forb_m: i64, xs: Val, lt_m: Val, no_mv_ret_p: Val, lv_ctx: Val) -> i64 {
    if cands.is_none() {
        -1
    } else {
        let r = head(cands);
        if (((forb_m & al_wrap((1 << (r & 63)))) == 0) &&
            (al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(r, xs, lt_m, no_mv_ret_p, 96))) ||
                ((!lv_ctx.is_none()) &&
                    (!(r == nth(3, lv_ctx))) &&
                    al_truthy(&(xa_be_x64_pp_hbm_reg_dead_p(r, xs, nth(0, lv_ctx), nth(1, lv_ctx), nth(2, lv_ctx))))))) {
            r
        } else {
            xa_be_x64_pp_pick_dead_cs(tail(cands), forb_m, xs, lt_m, no_mv_ret_p, lv_ctx)
        }
    }
}

/// Replace `(10|22 cmp) (140 cc d) (141 d)` with zero-latency `(163 d d) (10|22 cmp) (140 cc d)` (dropping `movzbl`).
/// When `d` aliases a `cmp` operand and is immediately stored by `(43|136 ... d)` then dead, uses a dead caller-saved reg `t`.
// local
fn xa_be_x64_pp_setcc_z_try(xs: Val, lt_m: Val, no_mv_ret_p: Val, lv_ctx: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none() || tail(tail(xs)).is_none()) {
        None
    } else {
        let i0 = head(xs);
        let i1 = head(tail(xs));
        let i2 = nth(2, xs);
        let r3 = tail(tail(tail(xs)));
        let o0 = head(i0);
        if (((o0 == 10) || (o0 == 22)) &&
            (head(i1) == 140) &&
            (head(i2) == 141) &&
            al_truthy(&({
                let d = nth(2, i1);
                ((nth(1, i2) == d) && ((!(d == 4)) && (!(d == 5))))
            }))) {
            let d = nth(2, i1);
            let a = nth(1, i0);
            let b = (if (o0 == 22) { nth(2, i0) } else { -1 });
            if ((!(d == a)) && (!(d == b))) {
                cons(vec![vec![163, d, d], i0, i1], r3)
            } else if pairp(r3) {
                let i3 = head(r3);
                let r4 = tail(r3);
                let o3 = head(i3);
                let st_ok = (
                    ((o3 == 43) && ((nth(3, i3) == d) && ((!(nth(1, i3) == d)) && (!(nth(2, i3) == d))))) ||
                    ((o3 == 136) && ((nth(3, i3) == d) && (!(nth(1, i3) == d))))
                );
                if (al_truthy(&(st_ok)) &&
                    (al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(d, r4, lt_m, no_mv_ret_p, 96))) ||
                        ((!lv_ctx.is_none()) &&
                            (!(d == nth(3, lv_ctx))) &&
                            (!(d == 11)) &&
                            al_truthy(&(xa_be_x64_pp_hbm_reg_dead_p(d, r4, nth(0, lv_ctx), nth(1, lv_ctx), nth(2, lv_ctx))))))) {
                    let fm0 = (al_wrap((1 << (d & 63))) | al_wrap((1 << (a & 63))));
                    let fm1 = (if (b >= 0) { (fm0 | al_wrap((1 << (b & 63)))) } else { fm0 });
                    let fm2 = (fm1 | al_wrap((1 << (nth(1, i3) & 63))));
                    let fm3 = (if (o3 == 43) { (fm2 | al_wrap((1 << (nth(2, i3) & 63)))) } else { fm2 });
                    let fm4 = if ((!lv_ctx.is_none()) && (nth(3, lv_ctx) >= 0)) {
                        (fm3 | al_wrap((1 << (nth(3, lv_ctx) & 63))))
                    } else {
                        fm3
                    };
                    let tr = xa_be_x64_pp_pick_dead_cs(vec![11, 10, 9, 8, 7, 6, 2, 1, 0], fm4, xs, lt_m, no_mv_ret_p, lv_ctx);
                    if (tr < 0) {
                        None
                    } else {
                        let ni3 = if (o3 == 43) {
                            if (xa_list_len(i3) == 5) {
                                vec![43, nth(1, i3), nth(2, i3), tr, nth(4, i3)]
                            } else {
                                vec![43, nth(1, i3), nth(2, i3), tr]
                            }
                        } else {
                            vec![136, nth(1, i3), nth(2, i3), tr]
                        };
                        cons(vec![vec![163, tr, tr], i0, vec![140, nth(1, i1), tr], ni3], r4)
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

/// R24-4a: Sink `(1 t s) (34 t k)` past `(10 s c) (5 "e"|"ne" L) (1 d t)` when `t` is dead at `L` & after `(1 d t)`
/// and flags are dead after `(1 d t)`, eliminating speculative shift on loop exit and one copy on every iteration.
/// Drops an intervening unreferenced local label (only when the fn has no indirect labels) so `lv-ctx` stays exact.
// local
fn xa_be_x64_pp_sink_shl_try(xs: Val, lt_m: Val, ref_m: Val, has_ind: bool, no_mv_ret_p: Val, lv_ctx: Val) -> Val {
    if (xs.is_none() ||
        tail(xs).is_none() ||
        tail(tail(xs)).is_none() ||
        tail(tail(tail(xs))).is_none() ||
        tail(tail(tail(tail(xs)))).is_none()) {
        None
    } else {
        let i0 = head(xs);
        let i1 = head(tail(xs));
        let i2 = nth(2, xs);
        let i3 = nth(3, xs);
        let t4 = tail(tail(tail(tail(xs))));
        let ulbl = if (!al_truthy(&(has_ind))) {
            if pairp(t4) {
                if pairp(tail(t4)) {
                    if (head(head(t4)) == 0) {
                        if al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(t4))))) {
                            (!(ref_m.contains_key(nth(1, head(t4)))))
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
        let i4 = (if al_truthy(&(ulbl)) { head(tail(t4)) } else { head(t4) });
        let r5 = (if al_truthy(&(ulbl)) { tail(tail(t4)) } else { tail(t4) });
        if ((head(i0) == 1) &&
            (head(i1) == 34) &&
            (head(i2) == 10) &&
            (head(i3) == 5) &&
            (head(i4) == 1) &&
            al_truthy(&({
                let treg = nth(1, i0);
                let s = nth(2, i0);
                let d = nth(1, i4);
                if (!(treg == s)) {
                    if (!(treg == 4)) {
                        if (!(treg == 5)) {
                            if (!(s == 4)) {
                                if (!(s == 5)) {
                                    if (!(d == 4)) {
                                        if (!(d == 5)) {
                                            if (!(d == treg)) {
                                                if (nth(1, i1) == treg) {
                                                    if (nth(1, i2) == s) {
                                                        if (nth(2, i4) == treg) {
                                                            if ((nth(1, i3) == "e") || (nth(1, i3) == "ne")) {
                                                                {
                                                                    let tl = lt_m.get(nth(2, i3));
                                                                    if (!tl.is_none()) {
                                                                        if al_truthy(&(xa_be_x64_pp_r2_flags_dead_lt_p(r5, lt_m, 16))) {
                                                                            if al_truthy(&(al_or(
                                                                                    xa_be_x64_pp_r2_dead_sr_p(treg, tl, lt_m, no_mv_ret_p, 96),
                                                                                    || if (!lv_ctx.is_none()) {
                                                                                        if (!(treg == nth(3, lv_ctx))) {
                                                                                            if (!(treg == 11)) {
                                                                                                xa_be_x64_pp_hbm_reg_dead_p(treg, tl, nth(0, lv_ctx), nth(1, lv_ctx), nth(2, lv_ctx))
                                                                                            } else {
                                                                                                None
                                                                                            }
                                                                                        } else {
                                                                                            None
                                                                                        }
                                                                                    } else {
                                                                                        None
                                                                                    }
                                                                                ))) {
                                                                                al_or(
                                                                                    xa_be_x64_pp_r2_dead_sr_p(treg, r5, lt_m, no_mv_ret_p, 96),
                                                                                    || if (!lv_ctx.is_none()) {
                                                                                        if (!(treg == nth(3, lv_ctx))) {
                                                                                            if (!(treg == 11)) {
                                                                                                xa_be_x64_pp_hbm_reg_dead_p(treg, r5, nth(0, lv_ctx), nth(1, lv_ctx), nth(2, lv_ctx))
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
                    }
                } else {
                    None
                }
            }))) {
            let s = nth(2, i0);
            let d = nth(1, i4);
            let sh = vec![34, d, nth(2, i1)];
            let tail_2 = (if (d == s) { vec![sh] } else { vec![vec![1, d, s], sh] });
            cons(cons(i2, cons(i3, tail_2)), r5)
        } else {
            None
        }
    }
}

// local
fn xa_be_x64_pp_dm120_rw(xs: Val, lt_m: Val, ref_m: Val, has_ind: bool, no_mv_ret_p: Val, lv_ctx: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        let inc_hit = xa_be_x64_pp_i32_inc_try(xs, lt_m, ref_m, has_ind, no_mv_ret_p);
        let dec_hit = (if inc_hit.is_none() { xa_be_x64_pp_i32_dec_try(xs, lt_m, no_mv_ret_p) } else { None });
        let sc_hit = if (inc_hit.is_none() && dec_hit.is_none()) {
            xa_be_x64_pp_setcc_z_try(xs, lt_m, no_mv_ret_p, lv_ctx)
        } else {
            None
        };
        let sh_hit = if (inc_hit.is_none() && dec_hit.is_none() && sc_hit.is_none()) {
            xa_be_x64_pp_sink_shl_try(xs, lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx)
        } else {
            None
        };
        if (!inc_hit.is_none()) {
            xa_be_x64_pp_dm120_rw(tail(inc_hit), lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx, xa_rev_prepend(head(inc_hit), acc))
        } else if (!dec_hit.is_none()) {
            xa_be_x64_pp_dm120_rw(tail(dec_hit), lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx, xa_rev_prepend(head(dec_hit), acc))
        } else if (!sc_hit.is_none()) {
            xa_be_x64_pp_dm120_rw(tail(sc_hit), lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx, xa_rev_prepend(head(sc_hit), acc))
        } else if (!sh_hit.is_none()) {
            xa_be_x64_pp_dm120_rw(tail(sh_hit), lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx, xa_rev_prepend(head(sh_hit), acc))
        } else if ((head(ins) == 145) &&
            (nth(1, ins) == 32) &&
            (nth(2, ins) == nth(3, ins)) &&
            pairp(r1) &&
            pairp(tail(r1)) &&
            ((head(head(r1)) == 43) || (head(head(r1)) == 136)) &&
            (head(tail(r1)) == ins)) {
            xa_be_x64_pp_dm120_rw(tail(tail(r1)), lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx, cons(head(r1), cons(ins, acc)))
        } else if ((head(ins) == 145) &&
            (nth(1, ins) == 32) &&
            (nth(2, ins) == nth(3, ins)) &&
            (!(nth(2, ins) == 4)) &&
            (!(nth(2, ins) == 5)) &&
            al_truthy(&(xa_be_x64_pp_dm120_low32_win_p(nth(2, ins), r1, 4, lt_m, no_mv_ret_p, None)))) {
            xa_be_x64_pp_dm120_rw(r1, lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx, acc)
        } else if ((head(ins) == 135) &&
            pairp(r1) &&
            pairp(tail(r1)) &&
            pairp(tail(tail(r1))) &&
            al_truthy(&({
                let d = nth(1, ins);
                let i1 = head(r1);
                let i2 = head(tail(r1));
                let i3 = nth(2, r1);
                let r3 = tail(tail(tail(r1)));
                let tl = (if (head(i3) == 5) { lt_m.get(nth(2, i3)) } else { None });
                if (!(d == 4)) {
                    if (!(d == 5)) {
                        if (i1 == vec![145, 32, d, d]) {
                            if (i2 == vec![28, d, d]) {
                                if (head(i3) == 5) {
                                    if ((nth(1, i3) == "e") || (nth(1, i3) == "ne")) {
                                        if (!tl.is_none()) {
                                            if al_truthy(&(xa_be_x64_pp_r2_dead_sr_p(d, cons(i3, r3), lt_m, no_mv_ret_p, 96))) {
                                                if al_truthy(&(xa_be_x64_pp_r2_flags_dead_lt_p(r3, lt_m, 16))) {
                                                    xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, 16)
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
            }))) {
            xa_be_x64_pp_dm120_rw(tail(r1), lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx, cons(ins, acc))
        } else if ((head(ins) == 1) &&
            pairp(r1) &&
            (!(nth(1, ins) == nth(2, ins))) &&
            (!(nth(1, ins) == 4)) &&
            (!(nth(2, ins) == 4)) &&
            (!(nth(1, ins) == 5)) &&
            (!(nth(2, ins) == 5))) {
            let b = nth(1, ins);
            let a = nth(2, ins);
            let cw = xa_be_x64_pp_cp_rw_win(b, a, r1, 4, None, None);
            let nr1 = (if al_truthy(&(head(cw))) { tail(cw) } else { r1 });
            let cs_safe = ((!(b == 3)) && (b < 12));
            let dead_b = if al_truthy(&(cs_safe)) {
                al_or(
                    if (!lv_ctx.is_none()) {
                        if (!(b == nth(3, lv_ctx))) {
                            if (!(b == 11)) {
                                xa_be_x64_pp_hbm_reg_dead_p(b, nr1, nth(0, lv_ctx), nth(1, lv_ctx), nth(2, lv_ctx))
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    },
                    || al_or(
                        if al_truthy(&(head(cw))) {
                            xa_be_x64_pp_r2_dead_sr_p(b, nr1, lt_m, no_mv_ret_p, 96)
                        } else {
                            None
                        },
                        || (if lv_ctx.is_none() { xa_be_x64_pp_r2_dead_sr_p(b, nr1, lt_m, no_mv_ret_p, 12) } else { None })
                    )
                )
            } else {
                None
            };
            xa_be_x64_pp_dm120_rw(nr1, lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx, (if al_truthy(&(dead_b)) { acc } else { cons(ins, acc) }))
        } else if ((head(ins) == 120) &&
            al_truthy(&(xa_be_x64_pp_dm120_ok_p(nth(1, ins), r1, lt_m, no_mv_ret_p)))) {
            xa_be_x64_pp_dm120_rw(r1, lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx, cons(vec![42, nth(1, ins), nth(2, ins), nth(3, ins), xa_idx_disp(ins)], acc))
        } else {
            xa_be_x64_pp_dm120_rw(r1, lt_m, ref_m, has_ind, no_mv_ret_p, lv_ctx, cons(ins, acc))
        }
    }
}

/// R24-1: Zero-duplication tiny fallthrough-bridge block relocation (`xa-be-x64-pp-reloc-bridge`).
/// Relocates a short local block `(0 H1)..(0 Hk) B... (7 F)` (`1 <= |B| <= 10`) into a `(7 Hi) (0 Lx)* (0 F)` site
/// (dropping both `(7 Hi)` and `(7 F)` and leaving `(7 H1)` at the old site only if fallen into), collapsing split
/// cross-page dispatch loops into single tight fallthrough loops with zero code duplication.
// local
fn xa_be_x64_pp_rb_op_ok_p(ins: Val) -> bool {
    let op = head(ins);
    if (op == 5) {
        xa_be_x64_peep_local_lbl_p(nth(2, ins))
    } else if ((op == 10) || (op == 13) || (op == 22) || (op == 28) || (op == 263)) {
        true
    } else if ((op == 3) ||
        (op == 39) ||
        (op == 41) ||
        (op == 43) ||
        (op == 45) ||
        (op == 136) ||
        (op == 142) ||
        (op == 144) ||
        (op == 188) ||
        (op == 248)) {
        true
    } else if ((op == 1) ||
        (op == 2) ||
        (op == 4) ||
        (op == 11) ||
        (op == 12) ||
        (op == 14) ||
        (op == 23) ||
        (op == 24) ||
        (op == 25) ||
        (op == 26) ||
        (op == 27) ||
        (op == 31) ||
        (op == 32) ||
        (op == 33) ||
        (op == 34) ||
        (op == 35) ||
        (op == 36) ||
        (op == 37) ||
        (op == 38) ||
        (op == 40) ||
        (op == 42) ||
        (op == 44) ||
        (op == 56) ||
        (op == 61) ||
        (op == 62) ||
        (op == 69) ||
        (op == 76) ||
        (op == 77) ||
        (op == 78) ||
        (op == 120) ||
        (op == 135) ||
        (op == 137) ||
        (op == 138) ||
        (op == 139) ||
        (op == 140) ||
        (op == 141) ||
        (op == 143) ||
        (op == 145) ||
        (op == 148) ||
        (op == 163) ||
        (op == 183) ||
        (op == 187) ||
        (op == 189) ||
        (op == 207) ||
        (op == 245) ||
        (op == 246) ||
        (op == 247) ||
        (op == 261) ||
        (op == 266)) {
        let d = (if ((op == 76) || (op == 140) || (op == 145)) { nth(2, ins) } else { nth(1, ins) });
        (numberp(d) && ((!(d == 4)) && (!(d == 5))))
    } else {
        None
    }
}

// local
fn xa_be_x64_pp_rb_in_lbls_p(lbls: Val, x: Val) -> bool {
    if lbls.is_none() {
        None
    } else if (nth(1, head(lbls)) == x) {
        true
    } else {
        xa_be_x64_pp_rb_in_lbls_p(tail(lbls), x)
    }
}

// local
fn xa_be_x64_pp_rb_lbl_run(xs: Val, idx: i64, acc: Val) -> Val {
    if (pairp(xs) &&
        (head(head(xs)) == 0) &&
        al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(xs)))))) {
        xa_be_x64_pp_rb_lbl_run(tail(xs), al_wrap((idx + 1)), cons(head(xs), acc))
    } else {
        vec![reverse(acc), xs, idx]
    }
}

// local
fn xa_be_x64_pp_rb_body(xs: Val, idx: i64, lim: i64, ref_m: Val, acc: Val) -> Val {
    if (xs.is_none() || (lim < 0)) {
        None
    } else if ((head(head(xs)) == 7) &&
        al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(xs))))) &&
        pairp(acc)) {
        vec![reverse(acc), nth(1, head(xs)), tail(xs), al_wrap((idx + 1))]
    } else if ((head(head(xs)) == 0) &&
        al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(xs))))) &&
        (!(ref_m.contains_key(nth(1, head(xs)))))) {
        xa_be_x64_pp_rb_body(tail(xs), al_wrap((idx + 1)), lim, ref_m, acc)
    } else if ((lim > 0) && al_truthy(&(xa_be_x64_pp_rb_op_ok_p(head(xs))))) {
        xa_be_x64_pp_rb_body(tail(xs), al_wrap((idx + 1)), al_wrap((lim - 1)), ref_m, cons(head(xs), acc))
    } else {
        None
    }
}

// local
fn xa_be_x64_pp_rb_put_lbls(lbls: Val, val: Val, m: Val) -> Val {
    if lbls.is_none() {
        m
    } else {
        xa_be_x64_pp_rb_put_lbls(tail(lbls), val, map_put(m, nth(1, head(lbls)), val))
    }
}

// local
fn xa_be_x64_pp_rb_scan(xs: Val, idx: i64, prev_op: i64, ref_m: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((idx > 0) && (op == 0) && al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins))))) {
            let lr = xa_be_x64_pp_rb_lbl_run(xs, idx, None);
            let lbls = nth(0, lr);
            let after_l = nth(1, lr);
            let idx1 = nth(2, lr);
            let bd = xa_be_x64_pp_rb_body(after_l, idx1, 10, ref_m, None);
            if ((!bd.is_none()) &&
                (!(al_truthy(&(xa_be_x64_pp_rb_in_lbls_p(lbls, nth(1, bd)))))) &&
                (!(al_truthy(&(xa_be_x64_pp_rb_lead_lbl_p(nth(2, bd), nth(1, bd))))))) {
                let ft = (!((prev_op == 7) || (prev_op == 8) || (prev_op == 21) || (prev_op == 60)));
                let ent = vec![idx, nth(3, bd), lbls, nth(0, bd), nth(1, bd), ft];
                xa_be_x64_pp_rb_scan(nth(2, bd), nth(3, bd), 7, ref_m, xa_be_x64_pp_rb_put_lbls(lbls, ent, m))
            } else {
                xa_be_x64_pp_rb_scan(after_l, idx1, 0, ref_m, m)
            }
        } else {
            xa_be_x64_pp_rb_scan(tail(xs), al_wrap((idx + 1)), op, ref_m, m)
        }
    }
}

/// True when `lbl` appears in the leading run of `(0 Lx)` / `(51)` / `(191)` immediately after an unconditional `(7 H)`.
// local
fn xa_be_x64_pp_rb_lead_lbl_p(xs: Val, lbl: Val) -> bool {
    if xs.is_none() {
        None
    } else {
        let op = head(head(xs));
        if (op == 0) {
            if (nth(1, head(xs)) == lbl) {
                true
            } else {
                xa_be_x64_pp_rb_lead_lbl_p(tail(xs), lbl)
            }
        } else if ((op == 51) || (op == 191) || (op == 267)) {
            xa_be_x64_pp_rb_lead_lbl_p(tail(xs), lbl)
        } else {
            None
        }
    }
}

// local
fn xa_be_x64_pp_rb_skip_aln_cnt(xs: Val, k: i64) -> Val {
    if (pairp(xs) && ((head(head(xs)) == 51) || (head(head(xs)) == 191) || (head(head(xs)) == 267))) {
        xa_be_x64_pp_rb_skip_aln_cnt(tail(xs), al_wrap((k + 1)))
    } else {
        cons(xs, k)
    }
}

// local
fn xa_be_x64_pp_rb_find_site(xs: Val, idx: i64, cm: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        if ((head(ins) == 7) && cm.contains_key(nth(1, ins))) {
            let ent = cm.get(nth(1, ins));
            let s = nth(0, ent);
            let e = nth(1, ent);
            let f = nth(4, ent);
            if (((idx < s) || (idx >= e)) &&
                al_truthy(&(xa_be_x64_pp_rb_lead_lbl_p(r1, f))) &&
                (!(al_truthy(&(xa_be_x64_pp_rb_lead_lbl_p(r1, nth(1, ins))))))) {
                cons(idx, ent)
            } else {
                xa_be_x64_pp_rb_find_site(r1, al_wrap((idx + 1)), cm)
            }
        } else {
            xa_be_x64_pp_rb_find_site(r1, al_wrap((idx + 1)), cm)
        }
    }
}

// local
fn xa_be_x64_pp_rb_apply(xs: Val, idx: i64, site: i64, s: i64, e: i64, lbls: Val, body: Val, ft: bool, has_s: i64, acc: Val) -> Val {
    if xs.is_none() {
        if (has_s == 0) {
            reverse(acc)
        } else {
            xa_be_x64_pp_abl_widen_rev(acc, None)
        }
    } else {
        let ins = head(xs);
        let op = head(ins);
        let hs1 = (if ((op == 6) || (op == 8)) { 1 } else { has_s });
        if (idx == site) {
            let sr = xa_be_x64_pp_rb_skip_aln_cnt(tail(xs), 0);
            xa_be_x64_pp_rb_apply(head(sr), al_wrap((idx + al_wrap((1 + tail(sr))))), site, s, e, lbls, body, ft, hs1, xa_rev_prepend(body, xa_rev_prepend(lbls, acc)))
        } else if (idx == s) {
            xa_be_x64_pp_rb_apply(tail(xs), al_wrap((idx + 1)), site, s, e, lbls, body, ft, hs1, (if al_truthy(&(ft)) { cons(vec![7, nth(1, head(lbls))], acc) } else { acc }))
        } else if ((idx > s) && (idx < e)) {
            xa_be_x64_pp_rb_apply(tail(xs), al_wrap((idx + 1)), site, s, e, lbls, body, ft, hs1, acc)
        } else {
            xa_be_x64_pp_rb_apply(tail(xs), al_wrap((idx + 1)), site, s, e, lbls, body, ft, hs1, cons(ins, acc))
        }
    }
}

// local
fn xa_be_x64_pp_rb_rounds(ir: Val, rem: i64) -> Val {
    if (rem <= 0) {
        ir
    } else {
        let ref_m = xa_be_x64_collect_ref_lbls(ir, HashMap::new());
        let cm = xa_be_x64_pp_rb_scan(ir, 0, -1, ref_m, HashMap::new());
        let hit = (if (cm.len() == 0) { None } else { xa_be_x64_pp_rb_find_site(ir, 0, cm) });
        if hit.is_none() {
            ir
        } else {
            let ent = tail(hit);
            xa_be_x64_pp_rb_rounds(xa_be_x64_pp_rb_apply(ir, 0, head(hit), nth(0, ent), nth(1, ent), nth(2, ent), nth(3, ent), nth(5, ent), 0, None), al_wrap((rem - 1)))
        }
    }
}

/// R24-5: Non-speculative STLF-breaking forwarding across `store -> cmp/cmov -> store(disjoint) -> shl -> load`
///   (Variant 1: constant-offset store `[b+o1]` matching `d_ld + 4*(K<<sh) == o1` on the `cmov` arm;
///    Variant 2: dynamic strided store `[b+(r_tid<<sh)*4+d_ld]` modularly disjoint from `[b+o2]` on the `cmov` arm).
///   Splits the `cmov` into an inline fast path (forwarding `nb` straight from register, zero STLF & zero `shl`/`sar`
///   chain) and an out-of-line slow fallback appended past the function's non-fallthrough tail (100% bit-exact!).
// local
fn xa_be_x64_pp_csf_flags_dead_p(xs: Val, lt_m: Val) -> bool {
    al_or(
        xa_be_x64_pp_r2_flags_dead_lt_p(xs, lt_m, 16),
        || if pairp(xs) {
            if pairp(tail(xs)) {
                if (head(head(xs)) == 263) {
                    if (head(head(tail(xs))) == 5) {
                        if ((nth(1, head(tail(xs))) == "b") || (nth(1, head(tail(xs))) == "ae")) {
                            {
                                let tl = lt_m.get(nth(2, head(tail(xs))));
                                if (!tl.is_none()) {
                                    if al_truthy(&(xa_be_x64_pp_r2_flags_dead_lt_p(tail(tail(xs)), lt_m, 16))) {
                                        xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, 16)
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
            } else {
                None
            }
        } else {
            None
        }
    )
}

// local
fn xa_be_x64_pp_csf_last_nft_p(xs: Val, last_op: i64) -> bool {
    if xs.is_none() {
        ((last_op == 7) || ((last_op == 8) || ((last_op == 21) || (last_op == 60))))
    } else {
        xa_be_x64_pp_csf_last_nft_p(tail(xs), head(head(xs)))
    }
}

/// Reject split-frame / shrink-wrapped functions (where `push rbp` appears after any interior label, local branch,
/// or return), while allowing the normal entry stack-guard `(5 "be" "rt_sb_stack_err")` before the main prologue;
/// this guarantees every CSF site and its appended slow stub share one uniform frame state for ELF CFI & Win64 unwind.
pub fn xa_be_x64_pp_csf_frame_split_p(xs: Val, seen: bool) -> bool {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (al_truthy(&(seen)) && (op == 18) && (nth(1, ins) == 5)) {
            true
        } else if ((op == 0) ||
            (op == 21) ||
            (op == 60) ||
            (((op == 5) || (op == 6)) && al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(2, ins))))) ||
            (((op == 7) || (op == 8)) && al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins)))))) {
            xa_be_x64_pp_csf_frame_split_p(tail(xs), true)
        } else {
            xa_be_x64_pp_csf_frame_split_p(tail(xs), seen)
        }
    }
}

// local
fn xa_be_x64_pp_csf_fresh_pair(pfx: String, k: i64, lt_m: Val, ref_m: Val) -> Val {
    let ls = concat(".Lr24cs_", pfx, "_", k.to_string());
    let lj = concat(".Lr24cj_", pfx, "_", k.to_string());
    if (lt_m.contains_key(ls) ||
        ref_m.contains_key(ls) ||
        lt_m.contains_key(lj) ||
        ref_m.contains_key(lj)) {
        xa_be_x64_pp_csf_fresh_pair(pfx, al_wrap((k + 1)), lt_m, ref_m)
    } else {
        vec![ls, lj, al_wrap((k + 1))]
    }
}

// local
fn xa_be_x64_pp_csf_upd_shl(ins: Val, pshl: Val) -> Val {
    let op = head(ins);
    if ((op == 1) &&
        (!(nth(1, ins) == nth(2, ins))) &&
        (!(nth(1, ins) == 4)) &&
        (!(nth(1, ins) == 5)) &&
        (!(nth(2, ins) == 4)) &&
        (!(nth(2, ins) == 5))) {
        vec![sym("pend"), nth(1, ins), nth(2, ins)]
    } else if ((op == 34) &&
        pairp(pshl) &&
        al_eq(head(pshl), sym("pend")) &&
        (nth(1, ins) == nth(1, pshl)) &&
        numberp(nth(2, ins)) &&
        (!(f64p(nth(2, ins)))) &&
        (nth(2, ins) >= 1) &&
        (nth(2, ins) <= 4)) {
        vec![nth(1, pshl), nth(2, pshl), nth(2, ins)]
    } else if (pshl.is_none() || al_eq(head(pshl), sym("pend"))) {
        None
    } else if ((op == 5) ||
        (op == 6) ||
        (op == 10) ||
        (op == 13) ||
        (op == 22) ||
        (op == 28) ||
        (op == 263) ||
        (op == 3) ||
        (op == 39) ||
        (op == 41) ||
        (op == 43) ||
        (op == 45) ||
        (op == 136)) {
        pshl
    } else if (((op == 2) ||
            (op == 4) ||
            (op == 14) ||
            (op == 40) ||
            (op == 42) ||
            (op == 44) ||
            (op == 120) ||
            (op == 135) ||
            (op == 261)) &&
        (!(nth(1, ins) == nth(0, pshl))) &&
        (!(nth(1, ins) == nth(1, pshl)))) {
        pshl
    } else {
        None
    }
}

// local
fn xa_be_x64_pp_has_n_p(xs: Val, n: i64) -> bool {
    if (n <= 0) {
        true
    } else if xs.is_none() {
        None
    } else {
        xa_be_x64_pp_has_n_p(tail(xs), al_wrap((n - 1)))
    }
}

// local
fn xa_be_x64_pp_csf_v1_try(xs: Val, pfx: String, lt_m: Val, ref_m: Val, no_mv_ret_p: Val, lv_ctx: Val, kid: i64) -> Val {
    if (!(al_truthy(&(xa_be_x64_pp_has_n_p(xs, 12))))) {
        None
    } else {
        let i0 = nth(0, xs);
        let i1 = nth(1, xs);
        let i2 = nth(2, xs);
        let i3 = nth(3, xs);
        let i4 = nth(4, xs);
        let i5 = nth(5, xs);
        let i6 = nth(6, xs);
        let i7 = nth(7, xs);
        let i8 = nth(8, xs);
        let i9 = nth(9, xs);
        let i10 = nth(10, xs);
        let i11 = nth(11, xs);
        let r12 = tail(tail(tail(tail(tail(tail(tail(tail(tail(tail(tail(tail(xs))))))))))));
        if ((head(i0) == 135) &&
            ((head(i1) == 31) || (head(i1) == 32) || (head(i1) == 33)) &&
            (head(i2) == 136) &&
            (head(i3) == 261) &&
            (head(i4) == 120) &&
            (head(i5) == 36) &&
            (head(i6) == 22) &&
            (head(i7) == 4) &&
            (head(i8) == 76) &&
            (head(i9) == 136) &&
            (head(i10) == 34) &&
            (head(i11) == 42)) {
            let d = nth(1, i0);
            let b = nth(2, i0);
            let o1 = nth(3, i0);
            let m = nth(2, i1);
            let r2 = nth(1, i4);
            let idx = nth(3, i4);
            let sh = nth(2, i5);
            let cc = nth(1, i8);
            let tk = nth(1, i7);
            let kv = nth(2, i7);
            let o2 = nth(2, i9);
            let vd = nth(1, i11);
            let d_ld = xa_idx_disp(i11);
            if ((!(d == 4)) &&
                (!(d == 5)) &&
                (!(b == 4)) &&
                (!(b == 5)) &&
                (!(idx == 4)) &&
                (!(idx == 5)) &&
                (!(idx == b)) &&
                (!(r2 == 4)) &&
                (!(r2 == 5)) &&
                (!(tk == 4)) &&
                (!(tk == 5)) &&
                (!(vd == 4)) &&
                (!(vd == 5)) &&
                (!(d == b)) &&
                (!(d == idx)) &&
                (!(r2 == b)) &&
                (!(r2 == idx)) &&
                (!(r2 == d)) &&
                (!(tk == b)) &&
                (!(tk == idx)) &&
                (!(tk == d)) &&
                (!(tk == r2)) &&
                (!(vd == b)) &&
                (!(vd == idx)) &&
                (nth(1, i1) == d) &&
                numberp(m) &&
                (!f64p(m)) &&
                (m >= 0) &&
                (m <= 2147483647) &&
                (nth(1, i2) == b) &&
                (nth(2, i2) == o1) &&
                (nth(3, i2) == d) &&
                (nth(1, i3) == d) &&
                (nth(2, i3) == b) &&
                (nth(2, i4) == b) &&
                (nth(1, i5) == idx) &&
                numberp(sh) &&
                (!f64p(sh)) &&
                (sh >= 1) &&
                (sh <= 4) &&
                (nth(1, i6) == d) &&
                (nth(2, i6) == r2) &&
                numberp(kv) &&
                (!f64p(kv)) &&
                (kv >= 0) &&
                (kv <= 1048576) &&
                al_truthy(&(xa_be_x64_invertible_cc_p(cc))) &&
                (nth(2, i8) == idx) &&
                (nth(3, i8) == tk) &&
                (nth(1, i9) == b) &&
                (nth(3, i9) == idx) &&
                (o1 >= 0) &&
                (o1 <= 1073741824) &&
                (o2 >= 0) &&
                (o2 <= 1073741824) &&
                al_truthy(&((if (o1 <= o2) { (al_wrap((o2 - o1)) >= 4) } else { (al_wrap((o1 - o2)) >= 4) }))) &&
                (nth(1, i10) == idx) &&
                (nth(2, i10) == sh) &&
                (nth(2, i11) == b) &&
                (nth(3, i11) == idx) &&
                (d_ld >= 0) &&
                (d_ld <= 1073741824) &&
                (al_wrap((d_ld + al_wrap((4 * al_wrap((kv << (sh & 63))))))) == o1) &&
                al_truthy(&(xa_be_x64_pp_csf_flags_dead_p(r12, lt_m)))) {
                let fm0 = (al_wrap((1 << (b & 63))) | (al_wrap((1 << (d & 63))) | (al_wrap((1 << (idx & 63))) | (al_wrap((1 << (r2 & 63))) | (al_wrap((1 << (tk & 63))) | al_wrap((1 << (vd & 63))))))));
                let fm1 = if ((!lv_ctx.is_none()) && (nth(3, lv_ctx) >= 0)) {
                    (fm0 | al_wrap((1 << (nth(3, lv_ctx) & 63))))
                } else {
                    fm0
                };
                let tr = xa_be_x64_pp_pick_dead_cs(vec![10, 9, 8, 7, 6, 2, 1, 0], fm1, xs, lt_m, no_mv_ret_p, lv_ctx);
                if (tr < 0) {
                    None
                } else {
                    let fp = xa_be_x64_pp_csf_fresh_pair(pfx, kid, lt_m, ref_m);
                    let ls = nth(0, fp);
                    let lj = nth(1, fp);
                    let nk = nth(2, fp);
                    let fast = vec![
                        vec![135, tr, b, o1],
                        vec![head(i1), tr, m],
                        vec![136, b, o1, tr],
                        i3,
                        i4,
                        i6,
                        i7,
                        vec![5, xa_be_x64_invert_cc(cc), ls],
                        vec![136, b, o2, tk],
                        vec![4, idx, al_wrap((kv << (sh & 63)))],
                        vec![1, vd, tr],
                        vec![0, lj]
                    ];
                    let slow = vec![vec![0, ls], i5, i9, i10, i11, vec![7, lj]];
                    vec![fast, slow, r12, nk]
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

// local
fn xa_be_x64_pp_csf_v2_try(xs: Val, pfx: String, pshl: Val, lt_m: Val, ref_m: Val, no_mv_ret_p: Val, lv_ctx: Val, kid: i64) -> Val {
    if (pshl.is_none() || (!(al_truthy(&(xa_be_x64_pp_has_n_p(xs, 11)))))) {
        None
    } else {
        let i0 = nth(0, xs);
        let i1 = nth(1, xs);
        let i2 = nth(2, xs);
        let i3 = nth(3, xs);
        let i4 = nth(4, xs);
        let i5 = nth(5, xs);
        let i6 = nth(6, xs);
        let i7 = nth(7, xs);
        let i8 = nth(8, xs);
        let i9 = nth(9, xs);
        let i10 = nth(10, xs);
        let r11 = tail(tail(tail(tail(tail(tail(tail(tail(tail(tail(tail(xs)))))))))));
        if ((head(i0) == 42) &&
            ((head(i1) == 31) || (head(i1) == 32) || (head(i1) == 33)) &&
            (head(i2) == 43) &&
            (head(i3) == 120) &&
            (head(i4) == 120) &&
            (head(i5) == 22) &&
            (head(i6) == 1) &&
            (head(i7) == 76) &&
            (head(i8) == 136) &&
            (head(i9) == 34) &&
            (head(i10) == 42)) {
            let d = nth(1, i0);
            let b = nth(2, i0);
            let rtb = nth(3, i0);
            let d_ld = xa_idx_disp(i0);
            let m = nth(2, i1);
            let r1 = nth(1, i3);
            let r2 = nth(1, i4);
            let idx = nth(3, i4);
            let rcur = nth(2, i6);
            let cc = nth(1, i7);
            let rtid = nth(3, i7);
            let o2 = nth(2, i8);
            let sh = nth(2, i9);
            let vd = nth(1, i10);
            let s = al_wrap((4 << (sh & 63)));
            let rem_m = (al_wrap((d_ld - o2)) & al_wrap((s - 1)));
            let need_t = ((d == r1) || (d == r2));
            if ((rtb == nth(0, pshl)) &&
                (rtid == nth(1, pshl)) &&
                (sh == nth(2, pshl)) &&
                (!(d == 4)) &&
                (!(d == 5)) &&
                (!(b == 4)) &&
                (!(b == 5)) &&
                (!(idx == 4)) &&
                (!(idx == 5)) &&
                (!(idx == b)) &&
                (!(vd == 4)) &&
                (!(vd == 5)) &&
                (!(r1 == 4)) &&
                (!(r1 == 5)) &&
                (!(r2 == 4)) &&
                (!(r2 == 5)) &&
                (!(rcur == 4)) &&
                (!(rcur == 5)) &&
                (!(d == b)) &&
                (!(d == rtb)) &&
                (!(d == idx)) &&
                (!(d == rcur)) &&
                (!(d == rtid)) &&
                (!(rtid == r1)) &&
                (!(rtid == r2)) &&
                (!(rtid == b)) &&
                (!(rtid == idx)) &&
                (!(rcur == r1)) &&
                (!(rcur == r2)) &&
                (!(rcur == b)) &&
                (!(rcur == idx)) &&
                (!(r1 == r2)) &&
                (!(r1 == b)) &&
                (!(r2 == b)) &&
                (!(vd == b)) &&
                (!(vd == idx)) &&
                (nth(1, i1) == d) &&
                numberp(m) &&
                (!f64p(m)) &&
                (m >= 0) &&
                (m <= 2147483647) &&
                (nth(1, i2) == b) &&
                (nth(2, i2) == rtb) &&
                (nth(3, i2) == d) &&
                (xa_idx_disp(i2) == d_ld) &&
                (nth(2, i3) == b) &&
                (nth(3, i3) == rtb) &&
                (nth(2, i4) == b) &&
                (nth(1, i5) == r1) &&
                (nth(2, i5) == r2) &&
                (nth(1, i6) == idx) &&
                al_truthy(&(xa_be_x64_invertible_cc_p(cc))) &&
                (nth(2, i7) == idx) &&
                (nth(1, i8) == b) &&
                (nth(3, i8) == idx) &&
                (nth(1, i9) == idx) &&
                (nth(2, i10) == b) &&
                (nth(3, i10) == idx) &&
                (xa_idx_disp(i10) == d_ld) &&
                (d_ld >= 0) &&
                (d_ld <= 1073741824) &&
                (o2 >= 0) &&
                (o2 <= 1073741824) &&
                (s >= 8) &&
                (rem_m >= 4) &&
                (rem_m <= al_wrap((s - 4))) &&
                al_truthy(&(xa_be_x64_pp_csf_flags_dead_p(r11, lt_m)))) {
                let fm0 = (al_wrap((1 << (b & 63))) | (al_wrap((1 << (d & 63))) | (al_wrap((1 << (rtb & 63))) | (al_wrap((1 << (idx & 63))) | (al_wrap((1 << (r1 & 63))) | (al_wrap((1 << (r2 & 63))) | (al_wrap((1 << (rcur & 63))) | (al_wrap((1 << (rtid & 63))) | al_wrap((1 << (vd & 63)))))))))));
                let fm1 = if ((!lv_ctx.is_none()) && (nth(3, lv_ctx) >= 0)) {
                    (fm0 | al_wrap((1 << (nth(3, lv_ctx) & 63))))
                } else {
                    fm0
                };
                let tr = if (!al_truthy(&(need_t))) {
                    d
                } else {
                    xa_be_x64_pp_pick_dead_cs(vec![11, 10, 9, 8, 7, 6, 2, 1, 0], fm1, xs, lt_m, no_mv_ret_p, lv_ctx)
                };
                if (tr < 0) {
                    None
                } else {
                    let fp = xa_be_x64_pp_csf_fresh_pair(pfx, kid, lt_m, ref_m);
                    let ls = nth(0, fp);
                    let lj = nth(1, fp);
                    let nk = nth(2, fp);
                    let ni0 = (if al_truthy(&(need_t)) { vec![42, tr, b, rtb, d_ld] } else { i0 });
                    let ni1 = (if al_truthy(&(need_t)) { vec![head(i1), tr, m] } else { i1 });
                    let ni2 = if al_truthy(&(need_t)) {
                        (if (xa_list_len(i2) == 5) { vec![43, b, rtb, tr, nth(4, i2)] } else { vec![43, b, rtb, tr] })
                    } else {
                        i2
                    };
                    let set_idx = if ((!(rtb == r1)) && (!(rtb == r2))) {
                        (if (idx == rtb) { None } else { vec![vec![1, idx, rtb]] })
                    } else {
                        vec![vec![1, idx, rtid], vec![34, idx, sh]]
                    };
                    let mv_vd = (if (vd == tr) { vec![vec![0, lj]] } else { vec![vec![1, vd, tr], vec![0, lj]] });
                    let fast = xa_append_fast(
                        vec![ni0, ni1, ni2, i3, i4, i5, vec![5, xa_be_x64_invert_cc(cc), ls], vec![136, b, o2, rtid]],
                        xa_append_fast(set_idx, mv_vd)
                    );
                    let slow = vec![vec![0, ls], i6, i8, i9, i10, vec![7, lj]];
                    vec![fast, slow, r11, nk]
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

// local
fn xa_be_x64_pp_csf_rw(xs: Val, pfx: String, pshl: Val, lt_m: Val, ref_m: Val, no_mv_ret_p: Val, lv_ctx: Val, kid: i64, has_s: i64, acc: Val, stubs: Val) -> Val {
    if xs.is_none() {
        if stubs.is_none() {
            None
        } else {
            let rev_all = xa_rev_prepend(reverse(stubs), acc);
            if (has_s == 0) {
                reverse(rev_all)
            } else {
                xa_be_x64_pp_abl_widen_rev(rev_all, None)
            }
        }
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        let op = head(ins);
        let hs1 = (if ((op == 6) || (op == 8)) { 1 } else { has_s });
        let h1 = if (op == 135) {
            xa_be_x64_pp_csf_v1_try(xs, pfx, lt_m, ref_m, no_mv_ret_p, lv_ctx, kid)
        } else {
            None
        };
        let h2 = if (h1.is_none() && (op == 42) && pairp(pshl) && (!(al_eq(head(pshl), sym("pend"))))) {
            xa_be_x64_pp_csf_v2_try(xs, pfx, pshl, lt_m, ref_m, no_mv_ret_p, lv_ctx, kid)
        } else {
            None
        };
        let hit = (if h1.is_none() { h2 } else { h1 });
        if (!hit.is_none()) {
            xa_be_x64_pp_csf_rw(nth(2, hit), pfx, None, lt_m, ref_m, no_mv_ret_p, lv_ctx, nth(3, hit), hs1, xa_rev_prepend(nth(0, hit), acc), xa_rev_prepend(nth(1, hit), stubs))
        } else {
            xa_be_x64_pp_csf_rw(r1, pfx, xa_be_x64_pp_csf_upd_shl(ins, pshl), lt_m, ref_m, no_mv_ret_p, lv_ctx, kid, hs1, cons(ins, acc), stubs)
        }
    }
}

pub fn xa_be_x64_pp_cmov_stlf_fwd(ir: Val, no_mv_ret_p: Val, lv_ctx: Val) -> Val {
    if (ir.is_none() ||
        al_truthy(&(xa_be_x64_pp_has_indirect_lbl_p(ir))) ||
        (!(al_truthy(&(xa_be_x64_pp_csf_last_nft_p(ir, -1))))) ||
        al_truthy(&(xa_be_x64_pp_csf_frame_split_p(tail(ir), None)))) {
        ir
    } else {
        let pfx = (if ((head(head(ir)) == 0) && stringp(nth(1, head(ir)))) { nth(1, head(ir)) } else { "fn" });
        let lt_m = xa_be_x64_pp_dm120_lbl_map(ir, HashMap::new());
        let ref_m = xa_be_x64_collect_ref_lbls(ir, HashMap::new());
        let r = xa_be_x64_pp_csf_rw(ir, pfx, None, lt_m, ref_m, no_mv_ret_p, lv_ctx, 0, 0, None, None);
        if r.is_none() {
            ir
        } else {
            r
        }
    }
}

pub fn xa_be_x64_pp_reloc_bridge(ir: Val) -> Val {
    if (ir.is_none() || al_truthy(&(xa_be_x64_pp_has_indirect_lbl_p(ir)))) {
        ir
    } else {
        xa_be_x64_pp_rb_rounds(ir, 4)
    }
}

// local
fn xa_be_x64_pp_demote_movsxd_rx32_ex(ir0: Val, no_mv_ret_p: Val, lv_ctx: Val) -> Val {
    let lt_m = xa_be_x64_pp_dm120_lbl_map(ir0, HashMap::new());
    xa_be_x64_pp_dm120_rw(ir0, lt_m, xa_be_x64_collect_ref_lbls(ir0, HashMap::new()), xa_be_x64_pp_has_indirect_lbl_p(ir0), no_mv_ret_p, lv_ctx, None)
}

pub fn xa_be_x64_pp_demote_movsxd_rx32(ir: Val, no_mv_ret_p: Val) -> Val {
    xa_be_x64_pp_demote_movsxd_rx32_ex(xa_be_x64_pp_inv_br_rw(ir, None), no_mv_ret_p, None)
}

/// General-purpose 1-test dispatch block jump-threading (`xa-be-x64-pp-thread-cmp-jmp`):
/// When local label `(0 H)` is immediately `(cmp/test ins) (5 cc T) (7 F)` (`T != H`, `F != H`),
/// replace unconditional `(7 H)` jumps with `(cmp/test ins) (5 cc T) (7 F)` (up to 32 sites per fn),
/// eliminating the extra unconditional taken branch on every loop backedge (100% semantically identical!).
// local
fn xa_be_x64_pp_tcj_scan(xs: Val, m: Val) -> Val {
    if (xs.is_none() ||
        tail(xs).is_none() ||
        tail(tail(xs)).is_none() ||
        tail(tail(tail(xs))).is_none()) {
        m
    } else {
        let i0 = head(xs);
        let i1 = head(tail(xs));
        let i2 = nth(2, xs);
        let i3 = nth(3, xs);
        if ((head(i0) == 0) &&
            al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, i0)))) &&
            ((head(i1) == 10) || (head(i1) == 22) || (head(i1) == 28) || (head(i1) == 263)) &&
            (head(i2) == 5) &&
            (head(i3) == 7) &&
            (!(nth(2, i2) == nth(1, i0))) &&
            (!(nth(1, i3) == nth(1, i0)))) {
            xa_be_x64_pp_tcj_scan(tail(xs), map_put(m, nth(1, i0), vec![i1, i2, i3]))
        } else {
            xa_be_x64_pp_tcj_scan(tail(xs), m)
        }
    }
}

// local
fn xa_be_x64_pp_tcj_rw(xs: Val, m: Val, rem: i64, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((rem > 0) && (op == 7) && m.contains_key(nth(1, ins))) {
            let tri = m.get(nth(1, ins));
            xa_be_x64_pp_tcj_rw(tail(xs), m, al_wrap((rem - 1)), cons(nth(2, tri), cons(nth(1, tri), cons(nth(0, tri), acc))))
        } else {
            xa_be_x64_pp_tcj_rw(tail(xs), m, rem, cons(ins, acc))
        }
    }
}

pub fn xa_be_x64_pp_thread_cmp_jmp(ir: Val) -> Val {
    let m = xa_be_x64_pp_tcj_scan(ir, HashMap::new());
    if (m.len() == 0) {
        ir
    } else {
        xa_be_x64_pp_tcj_rw(ir, m, 32, None)
    }
}

/// General-purpose backward-branch loop alignment (`xa-be-x64-pp-align-back-loops`):
/// Insert `.p2align 4` (`(51)`) immediately before any local label `L` targeted by a backward conditional
/// branch `(5 cc L)` when the preceding instruction is an unconditional non-fallthrough transfer (`7`/`8`/`21`/`60`),
/// so rotated bottom-tested hot loops align cleanly to 16-byte fetch boundaries with ZERO dynamically executed NOPs!
pub fn xa_be_x64_pp_abl_scan(xs: Val, idx: i64, pos_m: Val, back_m: Val) -> Val {
    if xs.is_none() {
        back_m
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 0) && al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins))))) {
            xa_be_x64_pp_abl_scan(tail(xs), al_wrap((idx + 1)), map_put(pos_m, nth(1, ins), idx), back_m)
        } else if (((op == 5) || (op == 6)) && pos_m.contains_key(nth(2, ins))) {
            xa_be_x64_pp_abl_scan(tail(xs), al_wrap((idx + 1)), pos_m, map_put(back_m, nth(2, ins), true))
        } else {
            xa_be_x64_pp_abl_scan(tail(xs), al_wrap((idx + 1)), pos_m, back_m)
        }
    }
}

// local
fn xa_be_x64_pp_abl_widen_rev(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let ins = head(xs);
        let op = head(ins);
        xa_be_x64_pp_abl_widen_rev(tail(xs), cons(
            (if (op == 6) { vec![5, nth(1, ins), nth(2, ins)] } else { (if (op == 8) { vec![7, nth(1, ins)] } else { ins }) }),
            acc
        ))
    }
}

// local
fn xa_be_x64_pp_abl_rw(xs: Val, back_m: Val, prev_op: i64, chg: i64, has_s: i64, tight_aln: Val, acc: Val) -> Val {
    if xs.is_none() {
        if (chg == 0) {
            None
        } else if (has_s == 0) {
            reverse(acc)
        } else {
            xa_be_x64_pp_abl_widen_rev(acc, None)
        }
    } else {
        let ins = head(xs);
        let op = head(ins);
        let hs1 = (if ((op == 6) || (op == 8)) { 1 } else { has_s });
        if ((op == 0) &&
            back_m.contains_key(nth(1, ins)) &&
            ((prev_op == 7) || (prev_op == 8) || (prev_op == 21) || (prev_op == 60))) {
            let aln = if al_truthy(&(xa_be_x64_pp_tight_loop_p(nth(1, ins), tail(xs), 42))) {
                tight_aln
            } else {
                vec![51]
            };
            xa_be_x64_pp_abl_rw(tail(xs), back_m, 0, 1, hs1, tight_aln, cons(ins, cons(aln, acc)))
        } else if ((op == 0) &&
            back_m.contains_key(nth(1, ins)) &&
            ((prev_op == 51) || ((head(tight_aln) == 267) && (prev_op == 191))) &&
            pairp(acc) &&
            pairp(tail(acc)) &&
            al_truthy(&({
                let pop = head(head(tail(acc)));
                ((pop == 7) || ((pop == 8) || ((pop == 21) || (pop == 60))))
            })) &&
            al_truthy(&(xa_be_x64_pp_tight_loop_p(nth(1, ins), tail(xs), 42)))) {
            xa_be_x64_pp_abl_rw(tail(xs), back_m, 0, 1, hs1, tight_aln, cons(ins, cons(tight_aln, tail(acc))))
        } else {
            xa_be_x64_pp_abl_rw(tail(xs), back_m, op, chg, hs1, tight_aln, cons(ins, acc))
        }
    }
}

pub fn xa_be_x64_pp_align_back_loops_ex(ir: Val, align64_p: Val) -> Val {
    let bm = xa_be_x64_pp_abl_scan(ir, 0, HashMap::new(), HashMap::new());
    if (bm.len() == 0) {
        ir
    } else {
        let r = xa_be_x64_pp_abl_rw(ir, bm, -1, 0, 0, (if al_truthy(&(align64_p)) { vec![267] } else { vec![191] }), None);
        if r.is_none() {
            ir
        } else {
            r
        }
    }
}

pub fn xa_be_x64_pp_align_back_loops(ir: Val) -> Val {
    xa_be_x64_pp_align_back_loops_ex(ir, None)
}

