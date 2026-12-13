// [Alien pure view (rust) | 134 fns, 0 structs | 0 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Save callee-saved root GPRs into counted GC slots, pairing adjacent slots into `stp-off` when in simm7 range.
pub fn xa_be_a64_save_regs_onto_gc(regs: Val, idx: Val, st: Val) -> Val {
    if regs.is_none() {
        st
    } else {
        let rid0 = xa_be_a64_gpr_id(head(regs));
        let off0 = xa_be_a64_gc_slot_off(idx);
        if pairp(tail(regs)) {
            let rid1 = xa_be_a64_gpr_id(head(tail(regs)));
            let off1 = xa_be_a64_gc_slot_off(al_wrap((idx + 1)));
            if ((off1 >= -512) && (off1 <= 504) && ((off1 & 7) == 0)) {
                xa_be_a64_save_regs_onto_gc(tail(tail(regs)), al_wrap((idx + 2)), xa_be_a64_emit(vec![sym("stp-off"), rid1, rid0, 29, al_div(off1, 8)], st))
            } else {
                xa_be_a64_save_regs_onto_gc(tail(regs), al_wrap((idx + 1)), xa_be_a64_emit_store_off(sym("x"), rid0, 29, off0, 17, st))
            }
        } else {
            xa_be_a64_save_regs_onto_gc(tail(regs), al_wrap((idx + 1)), xa_be_a64_emit_store_off(sym("x"), rid0, 29, off0, 17, st))
        }
    }
}

/// Zero-initialize remaining counted GC slots with tagged nil in `nreg` (`16` or `17`), pairing adjacent stores via `stp-off`.
// local
fn xa_be_a64_init_nil_slots_loop_reg(nreg: Val, idx: Val, lim: Val, st: Val) -> Val {
    if (idx >= lim) {
        st
    } else if (al_wrap((idx + 1)) < lim) {
        let off1 = xa_be_a64_gc_slot_off(al_wrap((idx + 1)));
        if ((off1 >= -512) && (off1 <= 504) && ((off1 & 7) == 0)) {
            xa_be_a64_init_nil_slots_loop_reg(nreg, al_wrap((idx + 2)), lim, xa_be_a64_emit(vec![sym("stp-off"), nreg, nreg, 29, (off1 >> 3)], st))
        } else {
            xa_be_a64_init_nil_slots_loop_reg(nreg, al_wrap((idx + 1)), lim, xa_be_a64_emit_store_off(
                sym("x"),
                nreg,
                29,
                xa_be_a64_gc_slot_off(idx),
                (if (nreg == 17) { 16 } else { 17 }),
                st
            ))
        }
    } else {
        xa_be_a64_init_nil_slots_loop_reg(nreg, al_wrap((idx + 1)), lim, xa_be_a64_emit_store_off(
            sym("x"),
            nreg,
            29,
            xa_be_a64_gc_slot_off(idx),
            (if (nreg == 17) { 16 } else { 17 }),
            st
        ))
    }
}

/// Zero-initialize remaining counted GC slots with tagged nil (`x16 = 7`), pairing adjacent stores via `stp-off`.
pub fn xa_be_a64_init_nil_slots_loop(idx: Val, lim: Val, st: Val) -> Val {
    xa_be_a64_init_nil_slots_loop_reg(16, idx, lim, st)
}

/// Fill aligned runs of four counted root slots with one pair of 128-bit nil vectors.
pub fn xa_be_a64_init_nil_quads(idx: Val, end: Val, st: Val) -> Val {
    if (idx >= end) {
        st
    } else {
        let off = xa_be_a64_gc_slot_off(al_wrap((idx + 3)));
        xa_be_a64_init_nil_quads(al_wrap((idx + 4)), end, xa_be_a64_emit(vec![sym("stp-q-off"), 31, 31, 29, (off >> 4)], st))
    }
}

/// Fill counted GC slots `idx..lim-1` from tagged-nil GPR `nreg` (`16` or `17`), using 128-bit `stp-q` for >=8 aligned slots.
pub fn xa_be_a64_init_nil_slots_reg(nreg: Val, idx: Val, lim: Val, st: Val) -> Val {
    let start = (if ((idx & 1) == 0) { al_wrap((idx + 1)) } else { idx });
    let bound = (if (lim < 127) { lim } else { 127 });
    let n = al_wrap((bound - start));
    if (n < 8) {
        xa_be_a64_init_nil_slots_loop_reg(nreg, idx, lim, st)
    } else {
        let end = al_wrap((start + (n & -4)));
        let __th_1 = st;
        let __th_2 = xa_be_a64_init_nil_slots_loop_reg(nreg, idx, start, __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("v-dup-gpr"), sym("d2"), 31, nreg], __th_2);
        let __th_4 = xa_be_a64_init_nil_quads(start, end, __th_3);
        xa_be_a64_init_nil_slots_loop_reg(nreg, end, lim, __th_4)
    }
}

/// Use the reserved v31 scratch only in entry initialization, where no SIMD operands are live in it.
/// Retain the scalar path unless at least two aligned quads fit the pair store's signed imm7.
pub fn xa_be_a64_init_nil_slots(idx: Val, lim: Val, st: Val) -> Val {
    xa_be_a64_init_nil_slots_reg(16, idx, lim, st)
}

/// Pair each callee-saved root GPR with its counted GC slot offset (`-16, -24, ...`).
pub fn xa_be_a64_root_reg_offs(regs: Val, idx: Val, acc: Val) -> Val {
    if regs.is_none() {
        reverse(acc)
    } else {
        xa_be_a64_root_reg_offs(tail(regs), al_wrap((idx + 1)), cons(cons(head(regs), xa_be_a64_gc_slot_off(idx)), acc))
    }
}

/// Save raw callee-saved GPRs or FPRs to their frame slots, pairing adjacent GPR/FP slots into `stp-off`/`stp-d-off`.
pub fn xa_be_a64_save_raw_pairs(wk: Val, pairs: Val, st: Val) -> Val {
    if pairs.is_none() {
        st
    } else {
        let p0 = head(pairs);
        let r0 = (if al_eq(wk, sym("d")) { xa_be_a64_fpr_id(head(p0)) } else { xa_be_a64_gpr_id(head(p0)) });
        let off0 = tail(p0);
        if ((al_eq(wk, sym("x")) || al_eq(wk, sym("d"))) && pairp(tail(pairs))) {
            let p1 = head(tail(pairs));
            let r1 = (if al_eq(wk, sym("d")) { xa_be_a64_fpr_id(head(p1)) } else { xa_be_a64_gpr_id(head(p1)) });
            let off1 = tail(p1);
            let pop = (if al_eq(wk, sym("d")) { sym("stp-d-off") } else { sym("stp-off") });
            if ((off1 == al_wrap((off0 - 8))) && (off1 >= -512) && (off1 <= 504) && ((off1 & 7) == 0)) {
                xa_be_a64_save_raw_pairs(wk, tail(tail(pairs)), xa_be_a64_emit(vec![pop, r1, r0, 29, al_div(off1, 8)], st))
            } else {
                xa_be_a64_save_raw_pairs(wk, tail(pairs), xa_be_a64_emit_store_off(wk, r0, 29, off0, 17, st))
            }
        } else {
            xa_be_a64_save_raw_pairs(wk, tail(pairs), xa_be_a64_emit_store_off(wk, r0, 29, off0, 17, st))
        }
    }
}

/// Restore callee-saved root GPRs from counted GC slots, pairing adjacent loads into `ldp-off` when safe.
pub fn xa_be_a64_restore_roots_counted(regs: Val, idx: Val, st: Val) -> Val {
    if regs.is_none() {
        st
    } else {
        let rid0 = xa_be_a64_gpr_id(head(regs));
        let off0 = xa_be_a64_gc_slot_off(idx);
        if pairp(tail(regs)) {
            let rid1 = xa_be_a64_gpr_id(head(tail(regs)));
            let off1 = xa_be_a64_gc_slot_off(al_wrap((idx + 1)));
            if ((!(rid0 == rid1)) && (off1 >= -512) && (off1 <= 504) && ((off1 & 7) == 0)) {
                xa_be_a64_restore_roots_counted(tail(tail(regs)), al_wrap((idx + 2)), xa_be_a64_emit(vec![sym("ldp-off"), rid1, rid0, 29, al_div(off1, 8)], st))
            } else {
                xa_be_a64_restore_roots_counted(tail(regs), al_wrap((idx + 1)), xa_be_a64_emit_load_off(sym("x"), rid0, 29, off0, 17, st))
            }
        } else {
            xa_be_a64_restore_roots_counted(tail(regs), al_wrap((idx + 1)), xa_be_a64_emit_load_off(sym("x"), rid0, 29, off0, 17, st))
        }
    }
}

/// Restore raw callee-saved GPRs or FPRs from their frame slots, pairing adjacent GPR/FP loads via `ldp-off`/`ldp-d-off`.
pub fn xa_be_a64_restore_raw_pairs(wk: Val, pairs: Val, st: Val) -> Val {
    if pairs.is_none() {
        st
    } else {
        let p0 = head(pairs);
        let r0 = (if al_eq(wk, sym("d")) { xa_be_a64_fpr_id(head(p0)) } else { xa_be_a64_gpr_id(head(p0)) });
        let off0 = tail(p0);
        if ((al_eq(wk, sym("x")) || al_eq(wk, sym("d"))) && pairp(tail(pairs))) {
            let p1 = head(tail(pairs));
            let r1 = (if al_eq(wk, sym("d")) { xa_be_a64_fpr_id(head(p1)) } else { xa_be_a64_gpr_id(head(p1)) });
            let off1 = tail(p1);
            let pop = (if al_eq(wk, sym("d")) { sym("ldp-d-off") } else { sym("ldp-off") });
            if ((!(r0 == r1)) &&
                (off1 == al_wrap((off0 - 8))) &&
                (off1 >= -512) &&
                (off1 <= 504) &&
                ((off1 & 7) == 0)) {
                xa_be_a64_restore_raw_pairs(wk, tail(tail(pairs)), xa_be_a64_emit(vec![pop, r1, r0, 29, al_div(off1, 8)], st))
            } else {
                xa_be_a64_restore_raw_pairs(wk, tail(pairs), xa_be_a64_emit_load_off(wk, r0, 29, off0, 17, st))
            }
        } else {
            xa_be_a64_restore_raw_pairs(wk, tail(pairs), xa_be_a64_emit_load_off(wk, r0, 29, off0, 17, st))
        }
    }
}

/// When `(prof-fid N)` is set, increment `xpc_N_c` and record entry `CNTVCT_EL0` counter in the frame.
pub fn xa_be_a64_emit_prof_entry(fr: Val, st: Val) -> Val {
    let fid = xa_be_a64_fr_prof_fid(fr);
    if fid.is_none() {
        st
    } else {
        let clbl = concat("xpc_", fid.to_string(), "_c");
        let poff = xa_be_a64_fr_prof_off(fr);
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![sym("adr-lbl"), 16, clbl], __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("ldr-x"), 17, 16, 0], __th_2);
        let __th_4 = xa_be_a64_emit(vec![sym("add-i"), 17, 17, 1], __th_3);
        let __th_5 = xa_be_a64_emit(vec![sym("str-x"), 17, 16, 0], __th_4);
        let __th_6 = xa_be_a64_emit(vec![sym("mrs-cntvct"), 16], __th_5);
        xa_be_a64_emit_store_off(sym("x"), 16, 29, poff, 17, __th_6)
    }
}

/// When `(prof-fid N)` is set, add elapsed `CNTVCT_EL0` ticks since entry into `xpc_N_t`.
pub fn xa_be_a64_emit_prof_exit(fr: Val, st: Val) -> Val {
    let fid = xa_be_a64_fr_prof_fid(fr);
    if fid.is_none() {
        st
    } else {
        let tlbl = concat("xpc_", fid.to_string(), "_t");
        let poff = xa_be_a64_fr_prof_off(fr);
        let t0 = xa_be_a64_pick_gpr_temp(None);
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![sym("sub-i"), 31, 31, 16], __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("str-x"), t0, 31, 0], __th_2);
        let __th_4 = xa_be_a64_emit(vec![sym("mrs-cntvct"), 16], __th_3);
        let __th_5 = xa_be_a64_emit_load_off(sym("x"), t0, 29, poff, 17, __th_4);
        let __th_6 = xa_be_a64_emit(vec![sym("sub-r"), 16, 16, t0], __th_5);
        let __th_7 = xa_be_a64_emit(vec![sym("adr-lbl"), t0, tlbl], __th_6);
        let __th_8 = xa_be_a64_emit(vec![sym("ldr-x"), 17, t0, 0], __th_7);
        let __th_9 = xa_be_a64_emit(vec![sym("add-r"), 16, 16, 17], __th_8);
        let __th_10 = xa_be_a64_emit(vec![sym("str-x"), 16, t0, 0], __th_9);
        let __th_11 = xa_be_a64_emit(vec![sym("ldr-x"), t0, 31, 0], __th_10);
        xa_be_a64_emit(vec![sym("add-i"), 31, 31, 16], __th_11)
    }
}

/// Flatten string/symbol/list entry alias specs into assembly label names.
pub fn xa_be_a64_collect_entry_names(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let x = head(xs);
        if stringp(x) {
            xa_be_a64_collect_entry_names(tail(xs), cons(x, acc))
        } else if symbolp(x) {
            xa_be_a64_collect_entry_names(tail(xs), cons(symbol_to_string(x), acc))
        } else if pairp(x) {
            if al_truthy(&(xa_air_proper_list_p(x))) {
                xa_be_a64_collect_entry_names(xa_append_fast(x, tail(xs)), acc)
            } else {
                xa_be_a64_collect_entry_names(tail(xs), acc)
            }
        } else {
            xa_be_a64_collect_entry_names(tail(xs), acc)
        }
    }
}

/// Extract additional public entry labels declared via `(entry ...)` function attributes.
pub fn xa_be_a64_fn_entry_aliases(attrs: Val, acc: Val) -> Val {
    if attrs.is_none() {
        reverse(acc)
    } else {
        let it = head(attrs);
        if (pairp(it) && (head(it).to_string() == "entry") && pairp(tail(it))) {
            xa_be_a64_fn_entry_aliases(tail(attrs), xa_be_a64_collect_entry_names(tail(it), acc))
        } else {
            xa_be_a64_fn_entry_aliases(tail(attrs), acc)
        }
    }
}

/// Emit label definitions for all extra function entry aliases.
pub fn xa_be_a64_emit_entry_aliases(aliases: Val, st: Val) -> Val {
    if aliases.is_none() {
        st
    } else {
        xa_be_a64_emit_entry_aliases(tail(aliases), xa_be_a64_emit(vec![sym("lbl"), head(aliases)], st))
    }
}

/// Emit `sp -= nbytes` using imm12, shifted imm12 (`sub-i12`), 2-step 24-bit imm, or `imm64 + sub-ext` for large frames.
pub fn xa_be_a64_sub_sp(nbytes: Val, st: Val) -> Val {
    if (nbytes <= 0) {
        st
    } else if (nbytes <= 4095) {
        xa_be_a64_emit(vec![sym("sub-i"), 31, 31, nbytes], st)
    } else if ((nbytes <= 16773120) && (al_mod(nbytes, 4096) == 0)) {
        xa_be_a64_emit(vec![sym("sub-i12"), 31, 31, al_div(nbytes, 4096)], st)
    } else if (nbytes <= 16777215) {
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![sym("sub-i12"), 31, 31, al_div(nbytes, 4096)], __th_1);
        xa_be_a64_emit(vec![sym("sub-i"), 31, 31, (nbytes & 4095)], __th_2)
    } else {
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit_imm64(16, nbytes, __th_1);
        xa_be_a64_emit(vec![sym("sub-ext"), 31, 31, 16], __th_2)
    }
}

/// Emit a sandbox fuel decrement on `[x28 + 328]`, trapping to `rt_sandbox_fuel_err` when negative.
pub fn xa_be_a64_emit_sb_fuel(st: Val) -> Val {
    let __th_1 = st;
    let __th_2 = xa_be_a64_emit(vec![sym("ldr-x"), 16, 28, 328], __th_1);
    let __th_3 = xa_be_a64_emit(vec![sym("subs-i"), 16, 16, 1], __th_2);
    let __th_4 = xa_be_a64_emit(vec![sym("str-x"), 16, 28, 328], __th_3);
    xa_be_a64_emit(vec![sym("bcond"), "lt", "rt_sandbox_fuel_err"], __th_4)
}

/// Emit the `[x28 + 504]` entry stack guard; frames larger than 4 KiB add `frame-bytes` to the limit
/// with unsigned-wrap trapping so a large `sub sp` cannot jump into or past a guard page.
pub fn xa_be_a64_emit_stack_guard(frame_bytes: Val, st: Val) -> Val {
    if (frame_bytes <= 4096) {
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![sym("ldr-x"), 16, 28, 504], __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("cmp-sp"), 31, 16], __th_2);
        xa_be_a64_emit(vec![sym("bcond"), "ls", "rt_sb_stack_err"], __th_3)
    } else {
        let lr = xa_be_a64_new_lbl(".Lsg_", st);
        let lok = head(lr);
        let __th_1 = tail(lr);
        let __th_2 = xa_be_a64_emit(vec![sym("ldr-x"), 16, 28, 504], __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("cbz"), 16, lok], __th_2);
        let __th_4 = xa_be_a64_emit_imm64(17, frame_bytes, __th_3);
        let __th_5 = xa_be_a64_emit(vec![sym("adds-r"), 16, 16, 17], __th_4);
        let __th_6 = xa_be_a64_emit(vec![sym("bcond"), "cs", "rt_sb_stack_err"], __th_5);
        let __th_7 = xa_be_a64_emit(vec![sym("cmp-sp"), 31, 16], __th_6);
        let __th_8 = xa_be_a64_emit(vec![sym("bcond"), "ls", "rt_sb_stack_err"], __th_7);
        xa_be_a64_emit(vec![sym("lbl"), lok], __th_8)
    }
}

/// Emit counted-frame `[x29 - 8]` GC header, saved callee-saved root registers, and nil-initialized GC slots
/// using 16-byte-aligned `stp` pairs so `[x29 - 8]` pairs with slot 0 and any odd trailing root pairs with nil.
// local
fn xa_be_a64_save_counted_gc(saved_roots: Val, k_roots: Val, n_tot: Val, st: Val) -> Val {
    if (k_roots == 0) {
        if (n_tot == 7) {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit(vec![sym("movz"), 16, 7, 0], __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("stp-off"), 16, 16, 29, -2], __th_2);
            xa_be_a64_init_nil_slots(1, 7, __th_3)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit_imm64(16, n_tot, __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("movz"), 17, 7, 0], __th_2);
            let __th_4 = xa_be_a64_emit(vec![sym("stp-off"), 17, 16, 29, -2], __th_3);
            xa_be_a64_init_nil_slots_reg(17, 1, n_tot, __th_4)
        }
    } else {
        let rid0 = xa_be_a64_gpr_id(head(saved_roots));
        let s0 = {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit_imm64(16, n_tot, __th_1);
            xa_be_a64_emit(vec![sym("stp-off"), rid0, 16, 29, -2], __th_2)
        };
        let rem = tail(saved_roots);
        if ((k_roots & 1) == 1) {
            let s1 = xa_be_a64_save_regs_onto_gc(rem, 1, s0);
            if (n_tot == k_roots) {
                s1
            } else {
                let s2 = (if (n_tot == 7) { s1 } else { xa_be_a64_emit(vec![sym("movz"), 16, 7, 0], s1) });
                xa_be_a64_init_nil_slots(k_roots, n_tot, s2)
            }
        } else {
            let s1 = if (k_roots == 4) {
                xa_be_a64_emit(
                    vec![sym("stp-off"), xa_be_a64_gpr_id(head(tail(rem))), xa_be_a64_gpr_id(head(rem)), 29, -4],
                    s0
                )
            } else {
                s0
            };
            let rlast = (if (k_roots == 4) { nth(2, rem) } else { head(rem) });
            let __th_1 = (if (n_tot == 7) { s1 } else { xa_be_a64_emit(vec![sym("movz"), 16, 7, 0], s1) });
            let __th_2 = xa_be_a64_emit(
                vec![sym("stp-off"), 16, xa_be_a64_gpr_id(rlast), 29, al_wrap((-2 - k_roots))],
                __th_1
            );
            xa_be_a64_init_nil_slots(al_wrap((k_roots + 1)), n_tot, __th_2)
        }
    }
}

/// Emit AArch64 function prologue: entry label(s), `[x28 + 504]` stack guard, optional sandbox fuel check,
/// counted/uncounted/frameless `stp x29, x30` setup, `[x29 - 8]` GC header, callee saves, and profiler hook.
/// A counted frame whose GC slot count the GC walkers could not scan fails the compile (`xa-frame-slots-check`).
pub fn xa_be_a64_emit_prologue_opts(fn_lbl: Val, aliases: Val, noguard_p: Val, fr: Val, st: Val) -> Val {
    let counted_p = xa_be_a64_fr_counted_p(fr);
    let frameless_p = xa_be_a64_fr_frameless_p(fr);
    let n_tot = xa_be_a64_fr_n_tot(fr);
    let saved_roots = xa_be_a64_fr_saved_roots(fr);
    let k_roots = xa_list_len(saved_roots);
    let tot_below = xa_be_a64_fr_tot_below(fr);
    let sb_p = (if (!al_truthy(&(noguard_p))) { xa_cmod_sandbox_p(nth(2, st)) } else { None });
    let _sb_fchk = if (al_truthy(&(sb_p)) && (tot_below > 32768)) {
        panic!("{}", "Sandbox frame size limit exceeded")
    } else {
        true
    };
    let _gc_fchk = (if al_truthy(&(counted_p)) { xa_frame_slots_check(n_tot) } else { 0 });
    let st0 = xa_be_a64_emit_entry_aliases(aliases, xa_be_a64_emit(vec![sym("lbl"), fn_lbl], st));
    let st1a = if al_truthy(&(noguard_p)) {
        st0
    } else {
        xa_be_a64_emit_stack_guard((if al_truthy(&(frameless_p)) { 0 } else { al_wrap((tot_below + 16)) }), st0)
    };
    let st1 = (if al_truthy(&(sb_p)) { xa_be_a64_emit_sb_fuel(st1a) } else { st1a });
    if al_truthy(&(frameless_p)) {
        st1
    } else {
        let st2a = {
            let __th_1 = st1;
            let __th_2 = xa_be_a64_emit(vec![sym("stp-pre"), 29, 30, 31, -2], __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("mov-rr"), 29, 31], __th_2);
            xa_be_a64_sub_sp(tot_below, __th_3)
        };
        let st3 = if al_truthy(&(counted_p)) {
            {
                let __th_1 = st2a;
                let __th_2 = xa_be_a64_save_counted_gc(saved_roots, k_roots, n_tot, __th_1);
                xa_be_a64_save_raw_pairs(sym("x"), xa_be_a64_fr_saved_rawsave(fr), __th_2)
            }
        } else {
            {
                let all_x = xa_append_fast(xa_be_a64_fr_saved_raw_offs(fr), xa_be_a64_fr_saved_rawsave(fr));
                if (pairp(all_x) && (tail(head(all_x)) == -16) && ((xa_list_len(all_x) & 1) == 1)) {
                    let s2 = xa_be_a64_emit(vec![sym("stp-off"), xa_be_a64_gpr_id(head(head(all_x))), 31, 29, -2], st2a);
                    xa_be_a64_save_raw_pairs(sym("x"), tail(all_x), s2)
                } else {
                    xa_be_a64_save_raw_pairs(sym("x"), all_x, xa_be_a64_emit(vec![sym("stur-x"), 31, 29, -8], st2a))
                }
            }
        };
        let __th_1 = st3;
        let __th_2 = xa_be_a64_save_raw_pairs(sym("d"), xa_be_a64_fr_saved_fpsave(fr), __th_1);
        xa_be_a64_emit_prof_entry(fr, __th_2)
    }
}

/// Restore callee-saved GC/raw/FP registers and tear down the AArch64 frame (`mov sp, x29; ldp x29, x30`).
pub fn xa_be_a64_emit_epilogue(fr: Val, st: Val) -> Val {
    if al_truthy(&(xa_be_a64_fr_frameless_p(fr))) {
        st
    } else {
        let gpr_pairs = xa_append_fast(
            if al_truthy(&(xa_be_a64_fr_counted_p(fr))) {
                xa_be_a64_root_reg_offs(xa_be_a64_fr_saved_roots(fr), 0, None)
            } else {
                xa_be_a64_fr_saved_raw_offs(fr)
            },
            xa_be_a64_fr_saved_rawsave(fr)
        );
        let __th_1 = st;
        let __th_2 = xa_be_a64_restore_raw_pairs(sym("x"), gpr_pairs, __th_1);
        let __th_3 = xa_be_a64_restore_raw_pairs(sym("d"), xa_be_a64_fr_saved_fpsave(fr), __th_2);
        let __th_4 = xa_be_a64_emit(vec![sym("mov-rr"), 31, 29], __th_3);
        xa_be_a64_emit(vec![sym("ldp-post"), 29, 30, 31, 2], __th_4)
    }
}

/// Bounds-check an overflow parameter/argument slot against the 1024-qword `[x28 + 512..]` buffer.
pub fn xa_be_a64_extra_arg_slot_ok_p(eidx: Val, rk: Val) -> Val {
    let nq = (if al_eq(rk, sym("simd")) { 2 } else { 1 });
    (al_wrap((eidx + nq)) <= 1024)
}

/// Split incoming parameters into AAPCS64 register parcopy pairs (8 GPR, 8 FPR) and `[x28 + 512..]` overflow loads.
pub fn xa_be_a64_entry_param_split(params: Val, gidx: Val, fidx: Val, eidx: Val, loc_map: Val, vmap: Val, live_m: Val, target: Val, reg_pairs: Val, extras: Val) -> Val {
    if params.is_none() {
        if (eidx > 1024) {
            panic!("{}", concat("A64 entry extra-args overflow: max 1024 qwords, got ", eidx.to_string()));
        } else {
            vec![reverse(reg_pairs), reverse(extras), (eidx > 0)]
        }
    } else {
        let p = head(params);
        let pname = xa_air_v_param_name(p);
        let pty = xa_air_v_param_type(p);
        let rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(pty));
        let fp_or_simd = (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")));
        let simd_p = al_eq(rk, sym("simd"));
        let vh = xa_air_ra_vmap_get(vmap, pname);
        let vid = (if vh.is_none() { -1 } else { vh });
        let live_p = ((vid >= 0) && live_m.contains_key(vid));
        let loc_raw = (if (!al_truthy(&(live_p))) { None } else { xa_be_a64_ra_loc(loc_map, vid) });
        let loc = if ((!loc_raw.is_none()) && al_truthy(&(simd_p)) && al_truthy(&(xa_air_ra_raw_slot_p(loc_raw)))) {
            vec![sym("simd-slot"), nth(1, loc_raw)]
        } else {
            loc_raw
        };
        let targs = xa_air_ra_tgt_args(target);
        let tfp = xa_air_ra_tgt_fp(target);
        if al_truthy(&(fp_or_simd)) {
            if al_truthy(&(xa_air_int_fp_arg_reg_p(None, fidx))) {
                xa_be_a64_entry_param_split(tail(params), gidx, al_wrap((fidx + 1)), eidx, loc_map, vmap, live_m, target, (if loc.is_none() { reg_pairs } else { cons(cons(loc, nth(fidx, tfp)), reg_pairs) }), extras)
            } else {
                let next_eidx = al_wrap((eidx + (if al_truthy(&(simd_p)) { 2 } else { 1 })));
                if (!(al_truthy(&(xa_be_a64_extra_arg_slot_ok_p(eidx, rk))))) {
                    panic!("{}", concat("A64 entry extra-args overflow at slot ", eidx.to_string()));
                } else {
                    xa_be_a64_entry_param_split(tail(params), gidx, al_wrap((fidx + 1)), next_eidx, loc_map, vmap, live_m, target, reg_pairs, (if loc.is_none() { extras } else { cons(vec![eidx, rk, loc], extras) }))
                }
            }
        } else if (gidx < 8) {
            xa_be_a64_entry_param_split(tail(params), al_wrap((gidx + 1)), fidx, eidx, loc_map, vmap, live_m, target, (if loc.is_none() { reg_pairs } else { cons(cons(loc, nth(gidx, targs)), reg_pairs) }), extras)
        } else {
            if (!(al_truthy(&(xa_be_a64_extra_arg_slot_ok_p(eidx, sym("gpr")))))) {
                panic!("{}", concat("A64 entry extra-args overflow at slot ", eidx.to_string()));
            } else {
                xa_be_a64_entry_param_split(tail(params), al_wrap((gidx + 1)), fidx, al_wrap((eidx + 1)), loc_map, vmap, live_m, target, reg_pairs, (if loc.is_none() { extras } else { cons(vec![eidx, rk, loc], extras) }))
            }
        }
    }
}

/// Load each overflow parameter from `[x28 + 512 + 8*eidx]` into its allocated GPR, FPR, or stack slot.
pub fn xa_be_a64_load_extra_params_loop(extras: Val, fr: Val, st: Val) -> Val {
    if extras.is_none() {
        st
    } else {
        let it = head(extras);
        let eidx = nth(0, it);
        let rk = nth(1, it);
        let _chk = if al_truthy(&(xa_be_a64_extra_arg_slot_ok_p(eidx, rk))) {
            None
        } else {
            panic!("{}", concat("A64 callee extra-args overflow at slot ", eidx.to_string()))
        };
        let xloc = xa_be_a64_resolve_loc_typed(nth(2, it), al_eq(rk, sym("simd")), fr);
        let off = al_wrap((512 + al_wrap((8 * eidx))));
        let st1 = (if al_eq(rk, sym("simd")) { if al_eq(head(xloc), sym("fpr")) {
            xa_be_a64_emit_load_off(sym("q"), tail(xloc), 28, off, 17, st)
        } else {
            {
                let __th_1 = st;
                let __th_2 = xa_be_a64_emit_load_off(sym("q"), 30, 28, off, 17, __th_1);
                xa_be_a64_store_fpr(xloc, 30, fr, __th_2)
            }
        } } else { (if al_eq(rk, sym("fp")) { if al_eq(head(xloc), sym("fpr")) {
            xa_be_a64_emit_load_off(sym("d"), tail(xloc), 28, off, 17, st)
        } else {
            {
                let __th_1 = st;
                let __th_2 = xa_be_a64_emit_load_off(sym("x"), 16, 28, off, 17, __th_1);
                xa_be_a64_store_gpr(xloc, 16, __th_2)
            }
        } } else { (if al_eq(head(xloc), sym("gpr")) { xa_be_a64_emit_load_off(sym("x"), tail(xloc), 28, off, 17, st) } else { {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit_load_off(sym("x"), 16, 28, off, 17, __th_1);
            xa_be_a64_store_gpr(xloc, 16, __th_2)
        } }) }) });
        xa_be_a64_load_extra_params_loop(tail(extras), fr, st1)
    }
}

/// Load overflow parameters (>8 GPR / >8 FPR) and clear `[x28 + 200]` (`extra-argc`) via XZR store.
pub fn xa_be_a64_load_extra_params(has_extra_p: Val, extras: Val, fr: Val, st: Val) -> Val {
    if (!al_truthy(&(has_extra_p))) {
        st
    } else {
        let __th_1 = st;
        let __th_2 = xa_be_a64_load_extra_params_loop(extras, fr, __th_1);
        xa_be_a64_emit(vec![sym("str-x"), 31, 28, 200], __th_2)
    }
}

/// Build entry parcopy pairs capturing closure-self from `x9` for live `l.clo.self` vregs.
pub fn xa_be_a64_clo_self_pairs(vids: Val, loc_map: Val, live_m: Val, acc: Val) -> Val {
    if vids.is_none() {
        reverse(acc)
    } else {
        let vid = head(vids);
        let live_p = live_m.contains_key(vid);
        let lh = (if al_truthy(&(live_p)) { xa_be_a64_ra_loc(loc_map, vid) } else { None });
        xa_be_a64_clo_self_pairs(tail(vids), loc_map, live_m, (if lh.is_none() { acc } else { cons(cons(lh, "x9"), acc) }))
    }
}

/// Resolve and emit cycle-free entry parameter and `x9` closure-self copies plus overflow parameter loads.
pub fn xa_be_a64_emit_entry_params(air_fn: Val, ra_res: Val, loc_map: Val, vmap: Val, fr: Val, target: Val, clo_self_vids: Val, st: Val) -> Val {
    if al_truthy(&(xa_air_int_fn_v2_p(air_fn))) {
        xa_be_a64_emit_entry_params_v2(air_fn, ra_res, loc_map, vmap, fr, target, clo_self_vids, st)
    } else {
        let params = xa_air_fn_params(air_fn);
        let live_m = xa_be_a64_fr_live_m(fr);
        let sp = xa_be_a64_entry_param_split(params, 0, 0, 0, loc_map, vmap, live_m, target, None, None);
        let clo_pairs = xa_be_a64_clo_self_pairs(clo_self_vids, loc_map, live_m, None);
        let reg_pairs = xa_append_fast(nth(0, sp), clo_pairs);
        let extras = nth(1, sp);
        let has_extra_p = nth(2, sp);
        let movs = xa_be_a64_resolve_parcopy_fast(reg_pairs);
        if (pairp(movs) && al_eq(head(movs), sym("err"))) {
            panic!("{}", concat("A64 entry parcopy error: ", nth(1, movs)));
        } else {
            let st1 = xa_be_a64_emit_parcopy_movs(movs, fr, st);
            xa_be_a64_load_extra_params(has_extra_p, extras, fr, st1)
        }
    }
}

/// Dispatch AArch64 entry parameter emission, honoring Wave 4A-3 `"leaf-c-abi"` classifier plans in `data-map`.
pub fn xa_be_a64_emit_entry_params_dm(air_fn: Val, ra_res: Val, loc_map: Val, vmap: Val, fr: Val, target: Val, clo_self_vids: Val, data_map: Val, st: Val) -> Val {
    let plan = xa_be_leaf_c_abi_plan(data_map);
    if (!plan.is_none()) {
        xa_be_a64_emit_entry_params_leaf_c_abi(
            air_fn,
            ra_res,
            loc_map,
            vmap,
            fr,
            target,
            clo_self_vids,
            plan,
            st
        )
    } else {
        xa_be_a64_emit_entry_params(air_fn, ra_res, loc_map, vmap, fr, target, clo_self_vids, st)
    }
}

/// Width wrapping on GPR
/// Narrow and sign- or zero-extend a GPR via `sbfm`/`ubfm`/`and-bm` for i8, i16, i32, and b1 widths.
pub fn xa_be_a64_wrap_reg_width(reg: Val, wty: Val, signed_p: Val, st: Val) -> Val {
    if (wty == "i8") {
        xa_be_a64_emit(
            vec![(if al_truthy(&(signed_p)) { sym("sbfm") } else { sym("ubfm") }), reg, reg, 0, 7],
            st
        )
    } else if (wty == "i16") {
        xa_be_a64_emit(
            vec![(if al_truthy(&(signed_p)) { sym("sbfm") } else { sym("ubfm") }), reg, reg, 0, 15],
            st
        )
    } else if (wty == "i32") {
        xa_be_a64_emit(
            vec![(if al_truthy(&(signed_p)) { sym("sbfm") } else { sym("ubfm") }), reg, reg, 0, 31],
            st
        )
    } else if (wty == "b1") {
        xa_be_a64_emit(vec![sym("and-bm"), reg, reg, 0, 0], st)
    } else {
        st
    }
}

/// Return `k` in `1..59` when fixnum `v` equals `2^k`, else `-1`.
// local
fn xa_be_a64_pow2_shift_loop(v: i64, k: i64) -> i64 {
    if (v == 1) {
        k
    } else if (k >= 59) {
        -1
    } else {
        xa_be_a64_pow2_shift_loop((v >> 1), al_wrap((k + 1)))
    }
}

/// Return exact shift count `k` in `1..59` when integer `c` is an exact power of two `2^k`, else `-1`.
pub fn xa_be_a64_imm_pow2_k(c: Val) -> i64 {
    if (numberp(c) &&
        (!f64p(c)) &&
        (c >= 2) &&
        (c <= 576460752303423488) &&
        ((c & al_wrap((c - 1))) == 0)) {
        xa_be_a64_pow2_shift_loop(c, 0)
    } else {
        -1
    }
}

/// Emit a single-instruction ARMv8 strength-reduced multiply by `imm` (`0`, `±1`, `2^k`, `2^k+1`, `1-2^k`), or return nil.
// local
fn xa_be_a64_try_mul_imm(r_d: Val, ra: Val, imm: Val, st: Val) -> Val {
    if (imm == 0) {
        xa_be_a64_emit(vec![sym("movz"), r_d, 0, 0], st)
    } else if (imm == 1) {
        if (r_d == ra) {
            st
        } else {
            xa_be_a64_emit(vec![sym("mov-rr"), r_d, ra], st)
        }
    } else if (imm == -1) {
        xa_be_a64_emit(vec![sym("neg-r"), r_d, ra], st)
    } else {
        let k0 = xa_be_a64_imm_pow2_k(imm);
        if (k0 > 0) {
            xa_be_a64_emit(vec![sym("ubfm"), r_d, ra, al_wrap((64 - k0)), al_wrap((63 - k0))], st)
        } else {
            let k1 = (if (imm > 2) { xa_be_a64_imm_pow2_k((imm - 1)) } else { -1 });
            if (k1 > 0) {
                xa_be_a64_emit(vec![sym("add-r-lsl"), r_d, ra, ra, k1], st)
            } else {
                let k2 = (if (imm < -1) { xa_be_a64_imm_pow2_k((1 - imm)) } else { -1 });
                if (k2 > 0) {
                    xa_be_a64_emit(vec![sym("sub-r-lsl"), r_d, ra, ra, k2], st)
                } else {
                    None
                }
            }
        }
    }
}

/// Emit 2-instruction 24-bit `add-i12 + add-i` / `sub-i12 + sub-i` when `|imm|` in `(65535, 16777215]` avoids 3-insn `movz+movk+add`.
// local
fn xa_be_a64_try_addsub24(kind: Val, r_d: Val, ra: Val, imm: Val, st: Val) -> Val {
    let neg_p = (imm < 0);
    let mag = (if al_truthy(&(neg_p)) { (0 - imm) } else { imm });
    if ((mag > 65535) && (mag <= 16777215) && (!(al_mod(mag, 4096) == 0))) {
        let sub_p = (if al_eq(kind, sym("add")) { neg_p } else { (!al_truthy(&(neg_p))) });
        let hi = al_div(mag, 4096);
        let lo = al_mod(mag, 4096);
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(
            vec![(if al_truthy(&(sub_p)) { sym("sub-i12") } else { sym("add-i12") }), r_d, ra, hi],
            __th_1
        );
        xa_be_a64_emit(
            vec![(if al_truthy(&(sub_p)) { sym("sub-i") } else { sym("add-i") }), r_d, r_d, lo],
            __th_2
        )
    } else {
        None
    }
}

/// Helper for 3-address GPR ALU
/// Lower 3-address GPR ALU ops (`l.add/sub/mul/and/or/xor`), exploiting commuted immediates,
/// 12-bit/shifted/24-bit ADD/SUB immediates, 1-insn MUL strength reduction, and ARMv8 bitmask encodings.
pub fn xa_be_a64_emit_alu_gpr(rr_op: Val, kind: Val, dst_xloc: Val, op_a: Val, op_b: Val, dty: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let swap_p = (
        al_eq(xa_air_v_op_tag(op_a), sym("imm-i")) &&
        (
            (!(al_eq(xa_air_v_op_tag(op_b), sym("imm-i")))) &&
            (
                al_eq(kind, sym("add")) ||
                (
                    al_eq(kind, sym("mul")) ||
                    (al_eq(kind, sym("and")) || (al_eq(kind, sym("or")) || al_eq(kind, sym("xor"))))
                )
            )
        )
    );
    let lhs = (if al_truthy(&(swap_p)) { op_b } else { op_a });
    let rhs = (if al_truthy(&(swap_p)) { op_a } else { op_b });
    let l_var_p = al_eq(xa_air_v_op_tag(lhs), sym("var"));
    let r_var_p = al_eq(xa_air_v_op_tag(rhs), sym("var"));
    let l_xloc = if al_truthy(&(l_var_p)) {
        xa_be_a64_vreg_loc(xa_air_v_op_arg1(lhs), loc_map, vmap, fr)
    } else {
        None
    };
    let r_xloc = if al_truthy(&(r_var_p)) {
        xa_be_a64_vreg_loc(xa_air_v_op_arg1(rhs), loc_map, vmap, fr)
    } else {
        None
    };
    let dg = xa_be_a64_op_gpr_id(dst_xloc);
    let lg = (if al_truthy(&(l_var_p)) { xa_be_a64_op_gpr_id(l_xloc) } else { -1 });
    let rg = (if al_truthy(&(r_var_p)) { xa_be_a64_op_gpr_id(r_xloc) } else { -1 });
    let r_imm_p = al_eq(xa_air_v_op_tag(rhs), sym("imm-i"));
    let r_imm = (if al_truthy(&(r_imm_p)) { xa_air_v_op_arg1(rhs) } else { 0 });
    let is_addsub = (al_eq(kind, sym("add")) || al_eq(kind, sym("sub")));
    let as_imm = (if (!(al_truthy(&(r_imm_p)) && al_truthy(&(is_addsub)))) { None } else { (if ((r_imm >= 0) && (r_imm <= 4095)) { cons((if al_eq(kind, sym("add")) { sym("add-i") } else { sym("sub-i") }), r_imm) } else { (if ((r_imm < 0) && (r_imm >= -4095)) { cons((if al_eq(kind, sym("add")) { sym("sub-i") } else { sym("add-i") }), (0 - r_imm)) } else { (if ((r_imm > 0) && (r_imm <= 16773120) && (al_mod(r_imm, 4096) == 0)) { cons((if al_eq(kind, sym("add")) { sym("add-i12") } else { sym("sub-i12") }), al_div(r_imm, 4096)) } else { (if ((r_imm < 0) && (r_imm >= -16773120) && (al_mod((0 - r_imm), 4096) == 0)) { cons(
        (if al_eq(kind, sym("add")) { sym("sub-i12") } else { sym("add-i12") }),
        al_div((0 - r_imm), 4096)
    ) } else { None }) }) }) }) });
    let bm = if (al_truthy(&(r_imm_p)) &&
            (al_eq(kind, sym("and")) || al_eq(kind, sym("or")) || al_eq(kind, sym("xor")))) {
        xa_be_a64_encode_bitmask(r_imm)
    } else {
        None
    };
    let r_d = (if (dg >= 0) { dg } else { 16 });
    if (al_eq(kind, sym("sub")) &&
        al_eq(xa_air_v_op_tag(lhs), sym("imm-i")) &&
        (xa_air_v_op_arg1(lhs) == 0)) {
        let rb = (if (rg >= 0) { rg } else { r_d });
        let __th_1 = if (rg >= 0) {
            st
        } else {
            xa_be_a64_load_op_gpr(rhs, r_d, loc_map, vmap, fr, None, data_map, st)
        };
        let __th_2 = xa_be_a64_emit(vec![sym("neg-r"), r_d, rb], __th_1);
        let __th_3 = xa_be_a64_wrap_reg_width(r_d, dty, true, __th_2);
        xa_be_a64_store_gpr(dst_xloc, r_d, __th_3)
    } else if (al_eq(kind, sym("xor")) && al_truthy(&(r_imm_p)) && (r_imm == -1)) {
        let ra = (if (lg >= 0) { lg } else { 16 });
        let __th_1 = if (lg >= 0) {
            st
        } else {
            xa_be_a64_load_op_gpr(lhs, ra, loc_map, vmap, fr, None, data_map, st)
        };
        let __th_2 = xa_be_a64_emit(vec![sym("mvn-r"), r_d, ra], __th_1);
        let __th_3 = xa_be_a64_wrap_reg_width(r_d, dty, true, __th_2);
        xa_be_a64_store_gpr(dst_xloc, r_d, __th_3)
    } else if (al_truthy(&(is_addsub)) &&
        al_truthy(&(r_imm_p)) &&
        (r_imm == 0) &&
        (!((dty == "i8") || (dty == "i16") || (dty == "i32") || (dty == "b1")))) {
        xa_be_a64_move_op_to_xloc(dst_xloc, lhs, loc_map, vmap, fr, None, data_map, st)
    } else if (!as_imm.is_none()) {
        let ra = (if (lg >= 0) { lg } else { 16 });
        let __th_1 = if (lg >= 0) {
            st
        } else {
            xa_be_a64_load_op_gpr(lhs, ra, loc_map, vmap, fr, None, data_map, st)
        };
        let __th_2 = xa_be_a64_emit(vec![head(as_imm), r_d, ra, tail(as_imm)], __th_1);
        let __th_3 = xa_be_a64_wrap_reg_width(r_d, dty, true, __th_2);
        xa_be_a64_store_gpr(dst_xloc, r_d, __th_3)
    } else if (al_truthy(&(is_addsub)) &&
        al_truthy(&(r_imm_p)) &&
        al_truthy(&({
            let mag = (if (r_imm < 0) { (0 - r_imm) } else { r_imm });
            ((mag >= 65536) && ((mag <= 16777215) && (!(al_mod(mag, 4096) == 0))))
        }))) {
        let ra = (if (lg >= 0) { lg } else { 16 });
        let s0 = if (lg >= 0) {
            st
        } else {
            xa_be_a64_load_op_gpr(lhs, ra, loc_map, vmap, fr, None, data_map, st)
        };
        let __th_1 = xa_be_a64_try_addsub24(kind, r_d, ra, r_imm, s0);
        let __th_2 = xa_be_a64_wrap_reg_width(r_d, dty, true, __th_1);
        xa_be_a64_store_gpr(dst_xloc, r_d, __th_2)
    } else if (al_eq(kind, sym("mul")) && al_truthy(&(r_imm_p)) && (r_imm == 0)) {
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![sym("movz"), r_d, 0, 0], __th_1);
        let __th_3 = xa_be_a64_wrap_reg_width(r_d, dty, true, __th_2);
        xa_be_a64_store_gpr(dst_xloc, r_d, __th_3)
    } else if (al_eq(kind, sym("mul")) &&
        al_truthy(&(r_imm_p)) &&
        al_truthy(&({
            let ra = (if (lg >= 0) { lg } else { 16 });
            let __th_1 = if (lg >= 0) {
                st
            } else {
                xa_be_a64_load_op_gpr(lhs, ra, loc_map, vmap, fr, None, data_map, st)
            };
            let __th_2 = xa_be_a64_try_mul_imm(r_d, ra, r_imm, __th_1);
            let __th_3 = __th_2.is_none();
            (!al_truthy(&(__th_3)))
        }))) {
        let ra = (if (lg >= 0) { lg } else { 16 });
        let s0 = if (lg >= 0) {
            st
        } else {
            xa_be_a64_load_op_gpr(lhs, ra, loc_map, vmap, fr, None, data_map, st)
        };
        let __th_1 = xa_be_a64_try_mul_imm(r_d, ra, r_imm, s0);
        let __th_2 = xa_be_a64_wrap_reg_width(r_d, dty, true, __th_1);
        xa_be_a64_store_gpr(dst_xloc, r_d, __th_2)
    } else if (!bm.is_none()) {
        let ra = (if (lg >= 0) { lg } else { 16 });
        let base_bm = {
            let __xar_case_k = kind;
            if __xar_case_k == sym("and") {
                sym("and-bm")
            } else if __xar_case_k == sym("or") {
                sym("orr-bm")
            } else {
                sym("eor-bm")
            }
        };
        let bm_op = (if (nth(0, bm) == 1) { base_bm } else { xa_be_a64_bm0_op(base_bm) });
        let __th_1 = if (lg >= 0) {
            st
        } else {
            xa_be_a64_load_op_gpr(lhs, ra, loc_map, vmap, fr, None, data_map, st)
        };
        let __th_2 = xa_be_a64_emit(vec![bm_op, r_d, ra, nth(1, bm), nth(2, bm)], __th_1);
        let __th_3 = xa_be_a64_wrap_reg_width(r_d, dty, true, __th_2);
        xa_be_a64_store_gpr(dst_xloc, r_d, __th_3)
    } else if ((lg >= 0) && (rg >= 0)) {
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![rr_op, r_d, lg, rg], __th_1);
        let __th_3 = xa_be_a64_wrap_reg_width(r_d, dty, true, __th_2);
        xa_be_a64_store_gpr(dst_xloc, r_d, __th_3)
    } else if (lg >= 0) {
        let __th_1 = st;
        let __th_2 = xa_be_a64_load_op_gpr(rhs, 16, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_a64_emit(vec![rr_op, r_d, lg, 16], __th_2);
        let __th_4 = xa_be_a64_wrap_reg_width(r_d, dty, true, __th_3);
        xa_be_a64_store_gpr(dst_xloc, r_d, __th_4)
    } else if (rg >= 0) {
        let __th_1 = st;
        let __th_2 = xa_be_a64_load_op_gpr(lhs, 16, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_a64_emit(vec![rr_op, r_d, 16, rg], __th_2);
        let __th_4 = xa_be_a64_wrap_reg_width(r_d, dty, true, __th_3);
        xa_be_a64_store_gpr(dst_xloc, r_d, __th_4)
    } else {
        let __th_1 = st;
        let __th_2 = xa_be_a64_load_op_gpr(lhs, 17, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_a64_load_op_gpr(rhs, 16, loc_map, vmap, fr, None, data_map, __th_2);
        let __th_4 = xa_be_a64_emit(vec![rr_op, r_d, 17, 16], __th_3);
        let __th_5 = xa_be_a64_wrap_reg_width(r_d, dty, true, __th_4);
        xa_be_a64_store_gpr(dst_xloc, r_d, __th_5)
    }
}

/// Overflow & Carry arithmetic: sets res_dst and NZCV; optionally materializes flag_dst
pub fn xa_be_a64_emit_alu_ovf_core(op_kind: Val, d_res: Val, d_flag: Val, mat_flag_p: Val, op_a: Val, op_b: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let dg = xa_be_a64_op_gpr_id(d_res);
    let fg = (if al_truthy(&(mat_flag_p)) { xa_be_a64_op_gpr_id(d_flag) } else { 0 });
    let is_mul = al_eq(op_kind, sym("mul-ovf"));
    let comm_p = if al_truthy(&(if al_truthy(&(is_mul)) {
            is_mul
        } else {
            (al_eq(op_kind, sym("add-ovf")) || al_eq(op_kind, sym("add-c")))
        })) {
        (al_eq(xa_air_v_op_tag(op_a), sym("imm-i")) && (!(al_eq(xa_air_v_op_tag(op_b), sym("imm-i")))))
    } else {
        None
    };
    let lhs = (if al_truthy(&(comm_p)) { op_b } else { op_a });
    let rhs = (if al_truthy(&(comm_p)) { op_a } else { op_b });
    let a_var_p = al_eq(xa_air_v_op_tag(lhs), sym("var"));
    let b_var_p = al_eq(xa_air_v_op_tag(rhs), sym("var"));
    let a_xloc = if al_truthy(&(a_var_p)) {
        xa_be_a64_vreg_loc(xa_air_v_op_arg1(lhs), loc_map, vmap, fr)
    } else {
        None
    };
    let b_xloc = if al_truthy(&(b_var_p)) {
        xa_be_a64_vreg_loc(xa_air_v_op_arg1(rhs), loc_map, vmap, fr)
    } else {
        None
    };
    let ag = (if al_truthy(&(a_var_p)) { xa_be_a64_op_gpr_id(a_xloc) } else { -1 });
    let bg = (if al_truthy(&(b_var_p)) { xa_be_a64_op_gpr_id(b_xloc) } else { -1 });
    let cc = {
        let __xar_case_k = op_kind;
        if __xar_case_k == sym("add-ovf") || __xar_case_k == sym("sub-ovf") {
            "vs"
        } else if __xar_case_k == sym("add-c") {
            "cs"
        } else if __xar_case_k == sym("sub-c") {
            "cc"
        } else {
            "ne"
        }
    };
    if (!al_truthy(&(is_mul))) {
        let is_add = (al_eq(op_kind, sym("add-ovf")) || al_eq(op_kind, sym("add-c")));
        let is_ovf = (al_eq(op_kind, sym("add-ovf")) || al_eq(op_kind, sym("sub-ovf")));
        let b_imm_p = al_eq(xa_air_v_op_tag(rhs), sym("imm-i"));
        let b_imm = (if al_truthy(&(b_imm_p)) { xa_air_v_op_arg1(rhs) } else { 0 });
        let imm_pair = (if (!al_truthy(&(b_imm_p))) { None } else { (if ((b_imm >= 0) && (b_imm <= 4095)) { cons((if al_truthy(&(is_add)) { sym("adds-i") } else { sym("subs-i") }), b_imm) } else { (if (al_truthy(&(is_ovf)) && (b_imm < 0) && (b_imm >= -4095)) { cons((if al_eq(op_kind, sym("add-ovf")) { sym("subs-i") } else { sym("adds-i") }), (0 - b_imm)) } else { (if ((b_imm > 0) && (b_imm <= 16773120) && (al_mod(b_imm, 4096) == 0)) { cons((if al_truthy(&(is_add)) { sym("adds-i12") } else { sym("subs-i12") }), al_div(b_imm, 4096)) } else { (if (al_truthy(&(is_ovf)) &&
            (b_imm < 0) &&
            (b_imm >= -16773120) &&
            (al_mod((0 - b_imm), 4096) == 0)) { cons(
            (if al_eq(op_kind, sym("add-ovf")) { sym("subs-i12") } else { sym("adds-i12") }),
            al_div((0 - b_imm), 4096)
        ) } else { None }) }) }) }) });
        let rr_op = (if al_truthy(&(is_add)) { sym("adds-r") } else { sym("subs-r") });
        let r_res = (if (dg >= 0) { dg } else { 16 });
        let st1 = (if (!imm_pair.is_none()) { {
            let ra = (if (ag >= 0) { ag } else { 16 });
            let __th_1 = if (ag >= 0) {
                st
            } else {
                xa_be_a64_load_op_gpr(lhs, ra, loc_map, vmap, fr, None, data_map, st)
            };
            xa_be_a64_emit(vec![head(imm_pair), r_res, ra, tail(imm_pair)], __th_1)
        } } else { (if ((ag >= 0) && (bg >= 0)) { xa_be_a64_emit(vec![rr_op, r_res, ag, bg], st) } else { (if (ag >= 0) { {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(rhs, 16, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_a64_emit(vec![rr_op, r_res, ag, 16], __th_2)
        } } else { (if (bg >= 0) { {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(lhs, 16, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_a64_emit(vec![rr_op, r_res, 16, bg], __th_2)
        } } else { {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(lhs, 17, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_a64_load_op_gpr(rhs, 16, loc_map, vmap, fr, None, data_map, __th_2);
            xa_be_a64_emit(vec![rr_op, r_res, 17, 16], __th_3)
        } }) }) }) });
        let st2 = (if (dg < 0) { xa_be_a64_store_gpr(d_res, r_res, st1) } else { st1 });
        let st3 = if (!al_truthy(&(mat_flag_p))) {
            st2
        } else {
            {
                let r_flg = (if (fg >= 0) { fg } else { 16 });
                let __th_1 = st2;
                let __th_2 = xa_be_a64_emit(vec![sym("cset"), r_flg, cc], __th_1);
                xa_be_a64_store_gpr(d_flag, r_flg, __th_2)
            }
        };
        cons(cc, st3)
    } else {
        xa_be_a64_emit_mul_ovf_core(
            d_res,
            d_flag,
            mat_flag_p,
            dg,
            fg,
            lhs,
            rhs,
            ag,
            bg,
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    }
}

/// Reverse an AArch64 condition code for swapped comparison operands (`a < b` -> `b > a`), or nil if unknown.
pub fn xa_be_a64_swap_cc(cc: Val) -> Val {
    if (cc == "eq") {
        "eq"
    } else if (cc == "ne") {
        "ne"
    } else if (cc == "lt") {
        "gt"
    } else if (cc == "gt") {
        "lt"
    } else if (cc == "le") {
        "ge"
    } else if (cc == "ge") {
        "le"
    } else if ((cc == "lo") || (cc == "cc")) {
        "hi"
    } else if (cc == "hi") {
        "lo"
    } else if (cc == "ls") {
        "hs"
    } else if ((cc == "hs") || (cc == "cs")) {
        "ls"
    } else {
        None
    }
}

/// Check whether an integer immediate encodes directly in a single `cmp-i`/`cmn-i`/`cmp-i12`/`cmn-i12` instruction.
pub fn xa_be_a64_cmp_imm_fits_p(v: Val) -> Val {
    (
        numberp(v) &&
        (
            (!f64p(v)) &&
            (
                ((v >= -4095) && (v <= 4095)) ||
                (
                    (v >= -16773120) &&
                    ((v <= 16773120) && (al_mod((if (v < 0) { (0 - v) } else { v }), 4096) == 0))
                )
            )
        )
    )
}

/// Emit a single-instruction `cmp-i`/`cmn-i`/`cmp-i12`/`cmn-i12` comparing GPR `rn` with immediate `v`, or nil.
pub fn xa_be_a64_mk_cmp_imm(rn: Val, v: Val) -> Val {
    if ((v >= 0) && (v <= 4095)) {
        vec![sym("cmp-i"), rn, v]
    } else if ((v < 0) && (v >= -4095)) {
        vec![sym("cmn-i"), rn, (0 - v)]
    } else if ((v > 0) && (v <= 16773120) && (al_mod(v, 4096) == 0)) {
        vec![sym("cmp-i12"), rn, al_div(v, 4096)]
    } else if ((v < 0) && (v >= -16773120) && (al_mod((0 - v), 4096) == 0)) {
        vec![sym("cmn-i12"), rn, al_div((0 - v), 4096)]
    } else {
        None
    }
}

/// Emit comparison flags for `op-a0` vs `op-b0`, commuting an immediate LHS with swapped condition `cc0`.
pub fn xa_be_a64_emit_cmp_flags_cc(cc0: Val, forbid: Val, op_a0: Val, op_b0: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let a_imm0 = (if al_eq(xa_air_v_op_tag(op_a0), sym("imm-i")) { xa_air_v_op_arg1(op_a0) } else { None });
    let swap_cc = if ((!cc0.is_none()) &&
            (!a_imm0.is_none()) &&
            al_truthy(&(xa_be_a64_cmp_imm_fits_p(a_imm0))) &&
            al_eq(xa_air_v_op_tag(op_b0), sym("var"))) {
        xa_be_a64_swap_cc(cc0)
    } else {
        None
    };
    let cc = (if swap_cc.is_none() { cc0 } else { swap_cc });
    let op_a = (if swap_cc.is_none() { op_a0 } else { op_b0 });
    let op_b = (if swap_cc.is_none() { op_b0 } else { op_a0 });
    let st1 = xa_be_a64_emit_cmp_flags(forbid, op_a, op_b, loc_map, vmap, fr, data_map, st);
    cons(cc, st1)
}

/// Emit an integer comparison (`cmp-i`/`cmn-i`/`cmp-i12`/`cmn-i12`, or `cmp-r`) into NZCV flags without clobbering live vregs.
pub fn xa_be_a64_emit_cmp_flags(forbid: Val, op_a: Val, op_b: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let a_var_p = al_eq(xa_air_v_op_tag(op_a), sym("var"));
    let b_var_p = al_eq(xa_air_v_op_tag(op_b), sym("var"));
    let a_xloc = if al_truthy(&(a_var_p)) {
        xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr)
    } else {
        None
    };
    let b_xloc = if al_truthy(&(b_var_p)) {
        xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr)
    } else {
        None
    };
    let ag = (if al_truthy(&(a_var_p)) { xa_be_a64_op_gpr_id(a_xloc) } else { -1 });
    let bg = (if al_truthy(&(b_var_p)) { xa_be_a64_op_gpr_id(b_xloc) } else { -1 });
    let b_imm_p = al_eq(xa_air_v_op_tag(op_b), sym("imm-i"));
    let b_imm = (if al_truthy(&(b_imm_p)) { xa_air_v_op_arg1(op_b) } else { 0 });
    let c_imm = if (al_truthy(&(b_imm_p)) && numberp(b_imm) && (!f64p(b_imm))) {
        xa_be_a64_mk_cmp_imm((if (ag >= 0) { ag } else { 16 }), b_imm)
    } else {
        None
    };
    if ((ag >= 0) && (!c_imm.is_none())) {
        xa_be_a64_emit(c_imm, st)
    } else if ((ag >= 0) && (bg >= 0)) {
        xa_be_a64_emit(vec![sym("cmp-r"), ag, bg], st)
    } else if (ag >= 0) {
        let __th_1 = st;
        let __th_2 = xa_be_a64_load_op_gpr(op_b, 16, loc_map, vmap, fr, None, data_map, __th_1);
        xa_be_a64_emit(vec![sym("cmp-r"), ag, 16], __th_2)
    } else if (!c_imm.is_none()) {
        let __th_1 = st;
        let __th_2 = xa_be_a64_load_op_gpr(op_a, 16, loc_map, vmap, fr, None, data_map, __th_1);
        xa_be_a64_emit(c_imm, __th_2)
    } else if (bg >= 0) {
        let __th_1 = st;
        let __th_2 = xa_be_a64_load_op_gpr(op_a, 16, loc_map, vmap, fr, None, data_map, __th_1);
        xa_be_a64_emit(vec![sym("cmp-r"), 16, bg], __th_2)
    } else {
        let __th_1 = st;
        let __th_2 = xa_be_a64_load_op_gpr(op_a, 17, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_a64_load_op_gpr(op_b, 16, loc_map, vmap, fr, None, data_map, __th_2);
        xa_be_a64_emit(vec![sym("cmp-r"), 17, 16], __th_3)
    }
}

/// Emit an integer comparison and materialize a 0/1 boolean via `cset`.
pub fn xa_be_a64_emit_cmp_b1(cc: Val, d_xloc: Val, op_a: Val, op_b: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let dg = xa_be_a64_op_gpr_id(d_xloc);
    let cres = xa_be_a64_emit_cmp_flags_cc(cc, (if (dg >= 0) { vec![dg] } else { None }), op_a, op_b, loc_map, vmap, fr, data_map, st);
    let eff_cc = head(cres);
    let st1 = tail(cres);
    let r_d = (if (dg >= 0) { dg } else { 16 });
    let __th_1 = st1;
    let __th_2 = xa_be_a64_emit(vec![sym("cset"), r_d, eff_cc], __th_1);
    xa_be_a64_store_gpr(d_xloc, r_d, __th_2)
}

/// Lower shifts with direct GPR sources when no input width normalization is needed.
pub fn xa_be_a64_emit_shift(skind: Val, dty: Val, dst_xloc: Val, op_a: Val, op_b: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let dg = xa_be_a64_op_gpr_id(dst_xloc);
    let r_d = (if (dg >= 0) { dg } else { 16 });
    let is_shr = (skind == "shr");
    let is_sar = (skind == "sar");
    let sub64_rshift = if al_truthy(&((if al_truthy(&(is_shr)) { is_shr } else { is_sar }))) {
        ((dty == "i8") || ((dty == "i16") || (dty == "i32")))
    } else {
        None
    };
    let a_var_p = al_eq(xa_air_v_op_tag(op_a), sym("var"));
    let b_var_p = al_eq(xa_air_v_op_tag(op_b), sym("var"));
    let ag = if al_truthy(&(a_var_p)) {
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr))
    } else {
        -1
    };
    let bg = if al_truthy(&(b_var_p)) {
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr))
    } else {
        -1
    };
    if al_eq(xa_air_v_op_tag(op_b), sym("imm-i")) {
        let cnt = al_mod(xa_air_v_op_arg1(op_b), 64);
        let direct = ((ag >= 0) && ((!al_truthy(&(sub64_rshift))) && (cnt > 0)));
        let ra = (if al_truthy(&(direct)) { ag } else { r_d });
        let s0 = if al_truthy(&(direct)) {
            st
        } else {
            xa_be_a64_load_op_gpr(op_a, r_d, loc_map, vmap, fr, None, data_map, st)
        };
        let s1 = (if al_truthy(&(sub64_rshift)) { xa_be_a64_wrap_reg_width(r_d, dty, is_sar, s0) } else { s0 });
        let s2 = (if (cnt == 0) { s1 } else { (if (skind == "shl") { xa_be_a64_emit(vec![sym("ubfm"), r_d, ra, al_wrap((64 - cnt)), al_wrap((63 - cnt))], s1) } else { (if al_truthy(&(is_shr)) { xa_be_a64_emit(vec![sym("ubfm"), r_d, ra, cnt, 63], s1) } else { xa_be_a64_emit(vec![sym("sbfm"), r_d, ra, cnt, 63], s1) }) }) });
        let __th_1 = s2;
        let __th_2 = xa_be_a64_wrap_reg_width(r_d, dty, true, __th_1);
        xa_be_a64_store_gpr(dst_xloc, r_d, __th_2)
    } else {
        let vop = (if (skind == "shl") { sym("lslv") } else { (if al_truthy(&(is_shr)) { sym("lsrv") } else { sym("asrv") }) });
        let rb = (if (bg >= 0) { bg } else { 17 });
        let s0 = if (bg < 0) {
            xa_be_a64_load_op_gpr(op_b, 17, loc_map, vmap, fr, None, data_map, st)
        } else {
            st
        };
        let ra = (if al_truthy(&(sub64_rshift)) { 16 } else { (if (ag >= 0) { ag } else { 16 }) });
        let s1 = (if al_truthy(&(sub64_rshift)) { {
            let __th_1 = s0;
            let __th_2 = xa_be_a64_load_op_gpr(op_a, 16, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_a64_wrap_reg_width(16, dty, is_sar, __th_2)
        } } else { (if (ag < 0) { xa_be_a64_load_op_gpr(op_a, 16, loc_map, vmap, fr, None, data_map, s0) } else { s0 }) });
        let s2 = {
            let __th_1 = s1;
            let __th_2 = xa_be_a64_emit(vec![vop, r_d, ra, rb], __th_1);
            xa_be_a64_wrap_reg_width(r_d, dty, true, __th_2)
        };
        xa_be_a64_store_gpr(dst_xloc, r_d, s2)
    }
}

/// Signed/unsigned div/rem (AArch64 sdiv handles INT64_MIN/-1 -> INT64_MIN directly; guards div0 unless `(attr nz t)`).
/// Uses 32-bit `udiv32` when `(attr u32 t)` proves both operands fit in [0, 2^32-1], and stages constant operands
/// in scratch `x16`/`x17` when `not rem-p` to avoid spilling live allocated GPRs.
pub fn xa_be_a64_emit_divrem(opstr: Val, d0_ty: Val, dst_xloc: Val, op_a: Val, op_b: Val, attrs: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let signed_p = ((opstr == "l.sdiv") || (opstr == "l.srem"));
    let rem_p = ((opstr == "l.srem") || (opstr == "l.urem"));
    let nz_p = xa_be_a64_attr_flag_p(attrs, "nz");
    let u32_p = if (!al_truthy(&(signed_p))) {
        if (!al_truthy(&(rem_p))) {
            (if (d0_ty.to_string() == "i64") { xa_be_a64_attr_flag_p(attrs, "u32") } else { None })
        } else {
            None
        }
    } else {
        None
    };
    let wty = d0_ty.to_string();
    let sub64_p = ((wty == "i8") || ((wty == "i16") || (wty == "i32")));
    let dg = xa_be_a64_op_gpr_id(dst_xloc);
    let ag = if al_eq(xa_air_v_op_tag(op_a), sym("var")) {
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr))
    } else {
        -1
    };
    let bg = if al_eq(xa_air_v_op_tag(op_b), sym("var")) {
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr))
    } else {
        -1
    };
    let a_const_p = al_eq(xa_air_v_op_tag(op_a), sym("imm-i"));
    let b_const_p = al_eq(xa_air_v_op_tag(op_b), sym("imm-i"));
    let forb = {
        let f0 = (if (dg >= 0) { vec![dg] } else { None });
        let f1 = (if (ag >= 0) { cons(ag, f0) } else { f0 });
        if (bg >= 0) {
            cons(bg, f1)
        } else {
            f1
        }
    };
    let t0 = xa_be_a64_pick_gpr_temp(forb);
    let t1 = xa_be_a64_pick_gpr_temp(cons(t0, forb));
    let tmp0 = xa_be_a64_fr_tmp0(fr);
    let tmp1 = xa_be_a64_fr_tmp1(fr);
    let use_s16_a = if (!al_truthy(&(rem_p))) {
        (if (!al_truthy(&(sub64_p))) { (if (ag < 0) { a_const_p } else { None }) } else { None })
    } else {
        None
    };
    let use_s17_b = if (!al_truthy(&(rem_p))) {
        (if (!al_truthy(&(sub64_p))) { (if (bg < 0) { b_const_p } else { None }) } else { None })
    } else {
        None
    };
    let ra = (if ((ag >= 0) && (!al_truthy(&(sub64_p)))) { ag } else { (if al_truthy(&(use_s16_a)) { 16 } else { t0 }) });
    let rb = (if ((bg >= 0) && (!al_truthy(&(sub64_p)))) { bg } else { (if al_truthy(&(use_s17_b)) { 17 } else { t1 }) });
    let save_t0 = ((!(ra == ag)) && (!al_truthy(&(use_s16_a))));
    let save_t1 = ((!(rb == bg)) && (!al_truthy(&(use_s17_b))));
    let load_a = (!(ra == ag));
    let load_b = (!(rb == bg));
    let r_d = (if (dg >= 0) { dg } else { 16 });
    let s0 = if al_truthy(&(save_t0)) {
        xa_be_a64_emit_store_off(sym("x"), ra, 29, tmp0, 17, st)
    } else {
        st
    };
    let s1 = if al_truthy(&(save_t1)) {
        xa_be_a64_emit_store_off(sym("x"), rb, 29, tmp1, 17, s0)
    } else {
        s0
    };
    let s2 = if al_truthy(&(load_a)) {
        {
            let __th_1 = s1;
            let __th_2 = xa_be_a64_load_op_gpr(op_a, ra, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_a64_wrap_reg_width(ra, wty, signed_p, __th_2)
        }
    } else {
        s1
    };
    let s3 = if al_truthy(&(load_b)) {
        {
            let __th_1 = s2;
            let __th_2 = xa_be_a64_load_op_gpr(op_b, rb, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_a64_wrap_reg_width(rb, wty, signed_p, __th_2)
        }
    } else {
        s2
    };
    let div_op = (if al_truthy(&(signed_p)) { sym("sdiv") } else { (if al_truthy(&(u32_p)) { sym("udiv32") } else { sym("udiv") }) });
    let s4 = if al_truthy(&(nz_p)) {
        s3
    } else {
        {
            let lz_r = xa_be_a64_new_lbl(".La_divz_", s3);
            let ldivz = head(lz_r);
            let __th_1 = tail(lz_r);
            let __th_2 = xa_be_a64_emit(vec![sym("cbz"), rb, ldivz], __th_1);
            let __th_3 = xa_be_a64_emit_cold(vec![sym("lbl"), ldivz], __th_2);
            xa_be_a64_emit_trap_call_cold("rt_div_zero", fr, __th_3)
        }
    };
    let s5 = if al_truthy(&(rem_p)) {
        {
            let __th_1 = s4;
            let __th_2 = xa_be_a64_emit(vec![div_op, 16, ra, rb], __th_1);
            xa_be_a64_emit(vec![sym("msub"), r_d, 16, rb, ra], __th_2)
        }
    } else {
        xa_be_a64_emit(vec![div_op, r_d, ra, rb], s4)
    };
    let s6 = xa_be_a64_wrap_reg_width(r_d, wty, true, s5);
    let s7 = if (al_truthy(&(save_t1)) && (!(rb == r_d))) {
        xa_be_a64_emit_load_off(sym("x"), rb, 29, tmp1, 17, s6)
    } else {
        s6
    };
    let s8 = if (al_truthy(&(save_t0)) && (!(ra == r_d))) {
        xa_be_a64_emit_load_off(sym("x"), ra, 29, tmp0, 17, s7)
    } else {
        s7
    };
    xa_be_a64_store_gpr(dst_xloc, r_d, s8)
}

/// Compute effective address (base + off) into `addr-reg` (never clobbers addr-reg before reading base/off)
pub fn xa_be_a64_emit_addr_add(addr_reg: Val, op_base: Val, op_off: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let b_var_p = al_eq(xa_air_v_op_tag(op_base), sym("var"));
    let b_xloc = if al_truthy(&(b_var_p)) {
        xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr)
    } else {
        None
    };
    let bg = (if al_truthy(&(b_var_p)) { xa_be_a64_op_gpr_id(b_xloc) } else { -1 });
    let off_imm_p = al_eq(xa_air_v_op_tag(op_off), sym("imm-i"));
    let imm_off = (if al_truthy(&(off_imm_p)) { xa_air_v_op_arg1(op_off) } else { 0 });
    if ((bg >= 0) && al_truthy(&(off_imm_p))) {
        xa_be_a64_emit_add_off(addr_reg, bg, imm_off, (if (addr_reg == 17) { 16 } else { 17 }), st)
    } else if al_truthy(&(off_imm_p)) {
        let __th_1 = st;
        let __th_2 = xa_be_a64_load_op_gpr(op_base, addr_reg, loc_map, vmap, fr, None, data_map, __th_1);
        xa_be_a64_emit_add_off(
            addr_reg,
            addr_reg,
            imm_off,
            (if (addr_reg == 17) { 16 } else { 17 }),
            __th_2
        )
    } else {
        let o_var_p = al_eq(xa_air_v_op_tag(op_off), sym("var"));
        let og = if al_truthy(&(o_var_p)) {
            xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_off), loc_map, vmap, fr))
        } else {
            -1
        };
        if (al_truthy(&(o_var_p)) && (og >= 0) && (!(og == addr_reg))) {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(op_base, addr_reg, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_a64_emit(vec![sym("add-r"), addr_reg, addr_reg, og], __th_2)
        } else if (!(addr_reg == 17)) {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(op_off, 17, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_a64_load_op_gpr(op_base, addr_reg, loc_map, vmap, fr, None, data_map, __th_2);
            xa_be_a64_emit(vec![sym("add-r"), addr_reg, addr_reg, 17], __th_3)
        } else {
            let t0 = xa_be_a64_pick_gpr_temp((if (bg >= 0) { vec![addr_reg, bg] } else { vec![addr_reg] }));
            let tmp2 = xa_be_a64_fr_tmp2(fr);
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit_store_off(sym("x"), t0, 29, tmp2, 17, __th_1);
            let __th_3 = xa_be_a64_load_op_gpr(op_off, t0, loc_map, vmap, fr, None, data_map, __th_2);
            let __th_4 = xa_be_a64_load_op_gpr(op_base, addr_reg, loc_map, vmap, fr, None, data_map, __th_3);
            let __th_5 = xa_be_a64_emit(vec![sym("add-r"), addr_reg, addr_reg, t0], __th_4);
            xa_be_a64_emit_load_off(sym("x"), t0, 29, tmp2, 17, __th_5)
        }
    }
}

/// Load a typed value (f64/f32/b1/i8/i16/i32/i64/val) from `[base + disp]` with sign extension or b1 normalization.
pub fn xa_be_a64_load_from_mem(dst_xloc: Val, ty: Val, base_reg: Val, disp: Val, fr: Val, st: Val) -> Val {
    if (ty == "f64") {
        let dx = xa_be_a64_op_fpr_id(dst_xloc);
        if (dx >= 0) {
            xa_be_a64_emit_load_off(sym("d"), dx, base_reg, disp, 17, st)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit_load_off(sym("x"), 16, base_reg, disp, 17, __th_1);
            xa_be_a64_store_gpr(dst_xloc, 16, __th_2)
        }
    } else if (ty == "f32") {
        let dx = xa_be_a64_op_fpr_id(dst_xloc);
        if (dx >= 0) {
            xa_be_a64_emit_load_off(sym("s"), dx, base_reg, disp, 17, st)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit_load_off(sym("w"), 16, base_reg, disp, 17, __th_1);
            xa_be_a64_store_gpr(dst_xloc, 16, __th_2)
        }
    } else if (ty == "b1") {
        let dg = xa_be_a64_op_gpr_id(dst_xloc);
        let rd = (if (dg >= 0) { dg } else { 16 });
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit_load_off(sym("b"), rd, base_reg, disp, 17, __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("cmp-i"), rd, 0], __th_2);
        let __th_4 = xa_be_a64_emit(vec![sym("cset"), rd, "ne"], __th_3);
        xa_be_a64_store_gpr(dst_xloc, rd, __th_4)
    } else if ((ty == "i8") || (ty == "i16") || (ty == "i32")) {
        let dg = xa_be_a64_op_gpr_id(dst_xloc);
        let rd = (if (dg >= 0) { dg } else { 16 });
        let wk = (if (ty == "i8") { sym("sb") } else { (if (ty == "i16") { sym("sh") } else { sym("sw") }) });
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit_load_off(wk, rd, base_reg, disp, 17, __th_1);
        xa_be_a64_store_gpr(dst_xloc, rd, __th_2)
    } else {
        let dg = xa_be_a64_op_gpr_id(dst_xloc);
        let rd = (if (dg >= 0) { dg } else { 16 });
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit_load_off(sym("x"), rd, base_reg, disp, 17, __th_1);
        xa_be_a64_store_gpr(dst_xloc, rd, __th_2)
    }
}

/// Verify one GPR id is a valid non-scratch register (`0..30` excluding `x16`/`x17`) for register-offset loads/stores.
pub fn xa_be_a64_reg_ok_p(r: Val) -> Val {
    ((r >= 0) && ((r <= 30) && ((!(r == 16)) && (!(r == 17)))))
}

/// Emit one register-offset load `[base, idx, LSL #scale]` into `dst-xloc` (supporting GPR, FP, b1, and signed/unsigned widths).
pub fn xa_be_a64_emit_regoff_load(dst_xloc: Val, mty: Val, zext_p: Val, base: Val, idx: Val, sbit: Val, fr: Val, st: Val) -> Val {
    if ((mty == "f64") || (mty == "f32")) {
        let dx = xa_be_a64_op_fpr_id(dst_xloc);
        let fop = (if (mty == "f64") { sym("ldr-rd") } else { sym("ldr-rs") });
        let gop = (if (mty == "f64") { sym("ldr-rx") } else { sym("ldr-rw") });
        if (dx >= 0) {
            xa_be_a64_emit(vec![fop, dx, base, idx, sbit], st)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit(vec![gop, 16, base, idx, sbit], __th_1);
            xa_be_a64_store_gpr(dst_xloc, 16, __th_2)
        }
    } else if (mty == "b1") {
        let dg = xa_be_a64_op_gpr_id(dst_xloc);
        let rd = (if (dg >= 0) { dg } else { 16 });
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![sym("ldr-rb"), rd, base, idx, 0], __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("cmp-i"), rd, 0], __th_2);
        let __th_4 = xa_be_a64_emit(vec![sym("cset"), rd, "ne"], __th_3);
        xa_be_a64_store_gpr(dst_xloc, rd, __th_4)
    } else {
        let dg = xa_be_a64_op_gpr_id(dst_xloc);
        let rd = (if (dg >= 0) { dg } else { 16 });
        let lop = (if (mty == "i8") { (if al_truthy(&(zext_p)) { sym("ldr-rb") } else { sym("ldrsb-rx") }) } else { (if (mty == "i16") { (if al_truthy(&(zext_p)) { sym("ldr-rh") } else { sym("ldrsh-rx") }) } else { (if (mty == "i32") { (if al_truthy(&(zext_p)) { sym("ldr-rw") } else { sym("ldrsw-rx") }) } else { sym("ldr-rx") }) }) });
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![lop, rd, base, idx, sbit], __th_1);
        xa_be_a64_store_gpr(dst_xloc, rd, __th_2)
    }
}

/// Lower `l.load*`: emits zero-offset `ldar-*` for acquire/SC atomics, direct `[base + disp]`, register-offset `[base, off]`
/// (even when one of `base`/`off` is spilled, loading into `x16`), or general computed address.
pub fn xa_be_a64_emit_load_ex(dst_xloc: Val, args: Val, dty: Val, atom_p: Val, zext_p: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
    let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { dty }).to_string();
    let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
    let op_base = nth(0, rem);
    let op_off = nth(1, rem);
    let b_var_p = al_eq(xa_air_v_op_tag(op_base), sym("var"));
    let b_xloc = if al_truthy(&(b_var_p)) {
        xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr)
    } else {
        None
    };
    let bg = (if al_truthy(&(b_var_p)) { xa_be_a64_op_gpr_id(b_xloc) } else { -1 });
    let off_imm_p = al_eq(xa_air_v_op_tag(op_off), sym("imm-i"));
    let o_var_p = al_eq(xa_air_v_op_tag(op_off), sym("var"));
    let og = if al_truthy(&(o_var_p)) {
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_off), loc_map, vmap, fr))
    } else {
        -1
    };
    if al_truthy(&(atom_p)) {
        let dg = xa_be_a64_op_gpr_id(dst_xloc);
        let rd = (if (dg >= 0) { dg } else { 16 });
        let ldar_op = (if ((mty == "b1") || (mty == "i8")) { sym("ldar-b") } else { (if (mty == "i16") { sym("ldar-h") } else { (if ((mty == "i32") || (mty == "f32")) { sym("ldar-w") } else { sym("ldar-x") }) }) });
        let s1 = {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit_addr_add(16, op_base, op_off, loc_map, vmap, fr, data_map, __th_1);
            xa_be_a64_emit(vec![ldar_op, rd, 16], __th_2)
        };
        let s2 = (if (mty == "b1") { {
            let __th_1 = s1;
            let __th_2 = xa_be_a64_emit(vec![sym("cmp-i"), rd, 0], __th_1);
            xa_be_a64_emit(vec![sym("cset"), rd, "ne"], __th_2)
        } } else { (if ((!al_truthy(&(zext_p))) && ((mty == "i8") || (mty == "i16") || (mty == "i32"))) { xa_be_a64_wrap_reg_width(rd, mty, true, s1) } else { s1 }) });
        xa_be_a64_store_gpr(dst_xloc, rd, s2)
    } else if ((bg >= 0) && al_truthy(&(off_imm_p))) {
        let disp = xa_air_v_op_arg1(op_off);
        if (al_truthy(&(zext_p)) && ((mty == "i8") || (mty == "i16") || (mty == "i32"))) {
            let dg = xa_be_a64_op_gpr_id(dst_xloc);
            let rd = (if (dg >= 0) { dg } else { 16 });
            let wk = (if (mty == "i8") { sym("b") } else { (if (mty == "i16") { sym("h") } else { sym("w") }) });
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit_load_off(wk, rd, bg, disp, 17, __th_1);
            xa_be_a64_store_gpr(dst_xloc, rd, __th_2)
        } else {
            xa_be_a64_load_from_mem(dst_xloc, mty, bg, disp, fr, st)
        }
    } else if al_truthy(&(off_imm_p)) {
        let disp = xa_air_v_op_arg1(op_off);
        let s1 = xa_be_a64_load_op_gpr(op_base, 16, loc_map, vmap, fr, None, data_map, st);
        if (al_truthy(&(zext_p)) && ((mty == "i8") || (mty == "i16") || (mty == "i32"))) {
            let dg = xa_be_a64_op_gpr_id(dst_xloc);
            let rd = (if (dg >= 0) { dg } else { 16 });
            let wk = (if (mty == "i8") { sym("b") } else { (if (mty == "i16") { sym("h") } else { sym("w") }) });
            let __th_1 = s1;
            let __th_2 = xa_be_a64_emit_load_off(wk, rd, 16, disp, 17, __th_1);
            xa_be_a64_store_gpr(dst_xloc, rd, __th_2)
        } else {
            xa_be_a64_load_from_mem(dst_xloc, mty, 16, disp, fr, s1)
        }
    } else if al_truthy(&(xa_be_a64_reg_off_regs_ok_p(bg, og))) {
        xa_be_a64_emit_regoff_load(dst_xloc, mty, zext_p, bg, og, 0, fr, st)
    } else if al_truthy(&(xa_be_a64_reg_ok_p(og))) {
        let __th_1 = st;
        let __th_2 = xa_be_a64_load_op_gpr(op_base, 16, loc_map, vmap, fr, None, data_map, __th_1);
        xa_be_a64_emit_regoff_load(dst_xloc, mty, zext_p, 16, og, 0, fr, __th_2)
    } else if al_truthy(&(xa_be_a64_reg_ok_p(bg))) {
        let __th_1 = st;
        let __th_2 = xa_be_a64_load_op_gpr(op_off, 16, loc_map, vmap, fr, None, data_map, __th_1);
        xa_be_a64_emit_regoff_load(dst_xloc, mty, zext_p, bg, 16, 0, fr, __th_2)
    } else {
        let s1 = xa_be_a64_emit_addr_add(16, op_base, op_off, loc_map, vmap, fr, data_map, st);
        if (al_truthy(&(zext_p)) && ((mty == "i8") || (mty == "i16") || (mty == "i32"))) {
            let dg = xa_be_a64_op_gpr_id(dst_xloc);
            let rd = (if (dg >= 0) { dg } else { 16 });
            let wk = (if (mty == "i8") { sym("b") } else { (if (mty == "i16") { sym("h") } else { sym("w") }) });
            let __th_1 = s1;
            let __th_2 = xa_be_a64_emit_load_off(wk, rd, 16, 0, 17, __th_1);
            xa_be_a64_store_gpr(dst_xloc, rd, __th_2)
        } else {
            xa_be_a64_load_from_mem(dst_xloc, mty, 16, 0, fr, s1)
        }
    }
}

/// Lower `l.load*` without forced zero-extension via `xa-be-a64-emit-load-ex`.
pub fn xa_be_a64_emit_load(dst_xloc: Val, args: Val, dty: Val, atom_p: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    xa_be_a64_emit_load_ex(dst_xloc, args, dty, atom_p, None, loc_map, vmap, fr, data_map, st)
}

/// Load an operand into an FPR using `tmp-gpr` for constants, narrowing f64 immediates via `fcvt-sd` for f32.
pub fn xa_be_a64_load_op_fpr_typed_with_tmp(op: Val, ety: Val, freg: Val, tmp_gpr: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let st1 = xa_be_a64_load_op_fpr_with_tmp(op, freg, tmp_gpr, loc_map, vmap, fr, data_map, st);
    if ((ety == "f32") && (!(al_eq(xa_air_v_op_tag(op), sym("var"))))) {
        xa_be_a64_emit(vec![sym("fcvt-sd"), freg, freg], st1)
    } else {
        st1
    }
}

/// Load an operand into an FPR with f32 immediate narrowing, using default scratch `x16`.
pub fn xa_be_a64_load_op_fpr_typed(op: Val, ety: Val, freg: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    xa_be_a64_load_op_fpr_typed_with_tmp(op, ety, freg, 16, loc_map, vmap, fr, data_map, st)
}

/// Store a typed value to `[base + disp]`, emitting `stlr-*` for release/SC atomics without clobbering `base`.
pub fn xa_be_a64_store_to_mem(ty: Val, base_reg: Val, disp: Val, op_val: Val, atom_p: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let v_var_p = al_eq(xa_air_v_op_tag(op_val), sym("var"));
    let v_xloc = if al_truthy(&(v_var_p)) {
        xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr)
    } else {
        None
    };
    let vg = (if al_truthy(&(v_var_p)) { xa_be_a64_op_gpr_id(v_xloc) } else { -1 });
    let vx = (if al_truthy(&(v_var_p)) { xa_be_a64_op_fpr_id(v_xloc) } else { -1 });
    let ctmp = (if (base_reg == 16) { 17 } else { 16 });
    if al_truthy(&(atom_p)) {
        let areg = (if (base_reg == 17) { 16 } else { 17 });
        let stlr_op = (if ((ty == "b1") || (ty == "i8")) { sym("stlr-b") } else { (if (ty == "i16") { sym("stlr-h") } else { (if ((ty == "i32") || (ty == "f32")) { sym("stlr-w") } else { sym("stlr-x") }) }) });
        let plain_int_p = ((!(ty == "b1")) && ((!(ty == "f32")) && (!(ty == "f64"))));
        let imm0_p = if al_truthy(&(plain_int_p)) {
            (al_eq(xa_air_v_op_tag(op_val), sym("imm-i")) && (xa_air_v_op_arg1(op_val) == 0))
        } else {
            None
        };
        if (al_truthy(&(plain_int_p)) && ((vg >= 0) || al_truthy(&(imm0_p)))) {
            let vreg = (if (vg >= 0) { vg } else { 31 });
            if (disp == 0) {
                xa_be_a64_emit(vec![stlr_op, vreg, base_reg], st)
            } else {
                let __th_1 = st;
                let __th_2 = xa_be_a64_emit_add_off(areg, base_reg, disp, (if (areg == 17) { 16 } else { 17 }), __th_1);
                xa_be_a64_emit(vec![stlr_op, vreg, areg], __th_2)
            }
        } else if (al_truthy(&(plain_int_p)) && (disp == 0)) {
            let vreg = (if (base_reg == 16) { 17 } else { 16 });
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(op_val, vreg, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_a64_emit(vec![stlr_op, vreg, base_reg], __th_2)
        } else if (al_truthy(&(plain_int_p)) &&
            (!(base_reg == 16)) &&
            (!(base_reg == 17)) &&
            (disp >= -4095) &&
            (disp <= 4095)) {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(op_val, 16, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_a64_emit_add_off(17, base_reg, disp, 17, __th_2);
            xa_be_a64_emit(vec![stlr_op, 16, 17], __th_3)
        } else {
            let t0 = xa_be_a64_pick_gpr_temp(vec![base_reg]);
            let tmp1 = xa_be_a64_fr_tmp1(fr);
            let s0 = xa_be_a64_emit_store_off(sym("x"), t0, 29, tmp1, 17, st);
            let s1 = (if (ty == "f32") { {
                let __th_1 = s0;
                let __th_2 = xa_be_a64_load_op_fpr_typed_with_tmp(op_val, "f32", 30, ctmp, loc_map, vmap, fr, data_map, __th_1);
                xa_be_a64_emit(vec![sym("fmov-xs"), t0, 30], __th_2)
            } } else { (if (ty == "f64") { {
                let __th_1 = s0;
                let __th_2 = xa_be_a64_load_op_fpr_with_tmp(op_val, 30, ctmp, loc_map, vmap, fr, data_map, __th_1);
                xa_be_a64_emit(vec![sym("fmov-xd"), t0, 30], __th_2)
            } } else { xa_be_a64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, s0) }) });
            let s2 = if (ty == "b1") {
                {
                    let __th_1 = s1;
                    let __th_2 = xa_be_a64_emit(vec![sym("cmp-i"), t0, 0], __th_1);
                    xa_be_a64_emit(vec![sym("cset"), t0, "ne"], __th_2)
                }
            } else {
                s1
            };
            let __th_1 = s2;
            let __th_2 = xa_be_a64_emit_add_off(areg, base_reg, disp, (if (areg == 17) { 16 } else { 17 }), __th_1);
            let __th_3 = xa_be_a64_emit(vec![stlr_op, t0, areg], __th_2);
            xa_be_a64_emit_load_off(sym("x"), t0, 29, tmp1, 17, __th_3)
        }
    } else if (ty == "f64") {
        if (vx >= 0) {
            xa_be_a64_emit_store_off(sym("d"), vx, base_reg, disp, (if (base_reg == 17) { 16 } else { 17 }), st)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_fpr_with_tmp(op_val, 30, ctmp, loc_map, vmap, fr, data_map, __th_1);
            xa_be_a64_emit_store_off(
                sym("d"),
                30,
                base_reg,
                disp,
                (if (base_reg == 17) { 16 } else { 17 }),
                __th_2
            )
        }
    } else if (ty == "f32") {
        if (vx >= 0) {
            xa_be_a64_emit_store_off(sym("s"), vx, base_reg, disp, (if (base_reg == 17) { 16 } else { 17 }), st)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_fpr_typed_with_tmp(op_val, "f32", 30, ctmp, loc_map, vmap, fr, data_map, __th_1);
            xa_be_a64_emit_store_off(
                sym("s"),
                30,
                base_reg,
                disp,
                (if (base_reg == 17) { 16 } else { 17 }),
                __th_2
            )
        }
    } else if (ty == "b1") {
        let th = (if (base_reg == 17) { 16 } else { 17 });
        if (!(base_reg == 16)) {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(op_val, 16, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("cmp-i"), 16, 0], __th_2);
            let __th_4 = xa_be_a64_emit(vec![sym("cset"), 16, "ne"], __th_3);
            xa_be_a64_emit_store_off(sym("b"), 16, base_reg, disp, 17, __th_4)
        } else if al_truthy(&(xa_be_a64_off_direct_p(disp, 1))) {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(op_val, 17, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("cmp-i"), 17, 0], __th_2);
            let __th_4 = xa_be_a64_emit(vec![sym("cset"), 17, "ne"], __th_3);
            xa_be_a64_emit_store_off(sym("b"), 17, base_reg, disp, 17, __th_4)
        } else {
            let t0 = xa_be_a64_pick_gpr_temp(vec![base_reg]);
            let tmp1 = xa_be_a64_fr_tmp1(fr);
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit_store_off(sym("x"), t0, 29, tmp1, 17, __th_1);
            let __th_3 = xa_be_a64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, __th_2);
            let __th_4 = xa_be_a64_emit(vec![sym("cmp-i"), t0, 0], __th_3);
            let __th_5 = xa_be_a64_emit(vec![sym("cset"), t0, "ne"], __th_4);
            let __th_6 = xa_be_a64_emit_store_off(sym("b"), t0, base_reg, disp, th, __th_5);
            xa_be_a64_emit_load_off(sym("x"), t0, 29, tmp1, 17, __th_6)
        }
    } else {
        let wk = (if (ty == "i8") { sym("b") } else { (if (ty == "i16") { sym("h") } else { (if (ty == "i32") { sym("w") } else { sym("x") }) }) });
        let th = (if (base_reg == 17) { 16 } else { 17 });
        if (vg >= 0) {
            xa_be_a64_emit_store_off(wk, vg, base_reg, disp, th, st)
        } else if (al_eq(xa_air_v_op_tag(op_val), sym("imm-i")) && (xa_air_v_op_arg1(op_val) == 0)) {
            xa_be_a64_emit_store_off(wk, 31, base_reg, disp, th, st)
        } else if (!(base_reg == 16)) {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(op_val, 16, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_a64_emit_store_off(wk, 16, base_reg, disp, 17, __th_2)
        } else if al_truthy(&(xa_be_a64_off_direct_p(disp, xa_be_a64_wk_scale(wk)))) {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(op_val, 17, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_a64_emit_store_off(wk, 17, base_reg, disp, 17, __th_2)
        } else {
            let t0 = xa_be_a64_pick_gpr_temp(vec![base_reg]);
            let tmp1 = xa_be_a64_fr_tmp1(fr);
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit_store_off(sym("x"), t0, 29, tmp1, 17, __th_1);
            let __th_3 = xa_be_a64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, __th_2);
            let __th_4 = xa_be_a64_emit_store_off(wk, t0, base_reg, disp, th, __th_3);
            xa_be_a64_emit_load_off(sym("x"), t0, 29, tmp1, 17, __th_4)
        }
    }
}

/// Lower `l.store` / `l.store.vol` / `l.store.rel` / `l.store.sc` via direct `[base + disp]` or computed address in `x16`.
pub fn xa_be_a64_emit_store(args: Val, atom_p: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
    let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
    let op_base = nth(0, rem);
    let op_off = nth(1, rem);
    let op_val = nth(2, rem);
    let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { (if al_eq(xa_air_v_op_tag(op_val), sym("var")) { (if vmap.contains_key(xa_air_v_op_arg1(op_val)) { "val" } else { "i64" }) } else { "i64" }) }).to_string();
    let b_var_p = al_eq(xa_air_v_op_tag(op_base), sym("var"));
    let b_xloc = if al_truthy(&(b_var_p)) {
        xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr)
    } else {
        None
    };
    let bg = (if al_truthy(&(b_var_p)) { xa_be_a64_op_gpr_id(b_xloc) } else { -1 });
    let off_imm_p = al_eq(xa_air_v_op_tag(op_off), sym("imm-i"));
    let o_var_p = al_eq(xa_air_v_op_tag(op_off), sym("var"));
    let og = if al_truthy(&(o_var_p)) {
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_off), loc_map, vmap, fr))
    } else {
        -1
    };
    if ((bg >= 0) && al_truthy(&(off_imm_p)) && (!al_truthy(&(atom_p)))) {
        xa_be_a64_store_to_mem(mty, bg, xa_air_v_op_arg1(op_off), op_val, None, loc_map, vmap, fr, data_map, st)
    } else if (al_truthy(&(off_imm_p)) && (!al_truthy(&(atom_p)))) {
        let __th_1 = st;
        let __th_2 = xa_be_a64_load_op_gpr(op_base, 16, loc_map, vmap, fr, None, data_map, __th_1);
        xa_be_a64_store_to_mem(mty, 16, xa_air_v_op_arg1(op_off), op_val, None, loc_map, vmap, fr, data_map, __th_2)
    } else if ((!al_truthy(&(atom_p))) &&
        (!(mty == "b1")) &&
        (!(mty == "f64")) &&
        (!(mty == "f32")) &&
        (al_truthy(&(xa_be_a64_reg_ok_p(bg))) || al_truthy(&(xa_be_a64_reg_ok_p(og))))) {
        let v_var_p = al_eq(xa_air_v_op_tag(op_val), sym("var"));
        let vg = if al_truthy(&(v_var_p)) {
            xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr))
        } else {
            -1
        };
        let z_p = (al_eq(xa_air_v_op_tag(op_val), sym("imm-i")) && (xa_air_v_op_arg1(op_val) == 0));
        let sop = (if (mty == "i8") { sym("str-rb") } else { (if (mty == "i16") { sym("str-rh") } else { (if (mty == "i32") { sym("str-rw") } else { sym("str-rx") }) }) });
        if al_truthy(&(xa_be_a64_reg_off_regs_ok_p(bg, og))) {
            if (vg >= 0) {
                xa_be_a64_emit(vec![sop, vg, bg, og, 0], st)
            } else if al_truthy(&(z_p)) {
                xa_be_a64_emit(vec![sop, 31, bg, og, 0], st)
            } else {
                let __th_1 = st;
                let __th_2 = xa_be_a64_load_op_gpr(op_val, 16, loc_map, vmap, fr, None, data_map, __th_1);
                xa_be_a64_emit(vec![sop, 16, bg, og, 0], __th_2)
            }
        } else if (al_truthy(&(xa_be_a64_reg_ok_p(og))) &&
            (al_truthy(&(xa_be_a64_reg_ok_p(vg))) || al_truthy(&(z_p)))) {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(op_base, 16, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_a64_emit(vec![sop, (if al_truthy(&(z_p)) { 31 } else { vg }), 16, og, 0], __th_2)
        } else if (al_truthy(&(xa_be_a64_reg_ok_p(bg))) &&
            (al_truthy(&(xa_be_a64_reg_ok_p(vg))) || al_truthy(&(z_p)))) {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(op_off, 16, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_a64_emit(vec![sop, (if al_truthy(&(z_p)) { 31 } else { vg }), bg, 16, 0], __th_2)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit_addr_add(16, op_base, op_off, loc_map, vmap, fr, data_map, __th_1);
            xa_be_a64_store_to_mem(mty, 16, 0, op_val, None, loc_map, vmap, fr, data_map, __th_2)
        }
    } else {
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit_addr_add(16, op_base, op_off, loc_map, vmap, fr, data_map, __th_1);
        xa_be_a64_store_to_mem(mty, 16, 0, op_val, atom_p, loc_map, vmap, fr, data_map, __th_2)
    }
}

/// Compute indexed byte address `base + idx * scale + disp` into `areg` without clobbering live vregs.
pub fn xa_be_a64_emit_idx_addr(areg: Val, op_base: Val, op_idx: Val, op_sc: Val, op_disp: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let b_var_p = al_eq(xa_air_v_op_tag(op_base), sym("var"));
    let bg = if al_truthy(&(b_var_p)) {
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr))
    } else {
        -1
    };
    let ig = if al_eq(xa_air_v_op_tag(op_idx), sym("var")) {
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_idx), loc_map, vmap, fr))
    } else {
        -1
    };
    let sc_var_p = ((!op_sc.is_none()) && al_eq(xa_air_v_op_tag(op_sc), sym("var")));
    let sg = if al_truthy(&(sc_var_p)) {
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_sc), loc_map, vmap, fr))
    } else {
        -1
    };
    let disp_var_p = ((!op_disp.is_none()) && al_eq(xa_air_v_op_tag(op_disp), sym("var")));
    let dg = if al_truthy(&(disp_var_p)) {
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_disp), loc_map, vmap, fr))
    } else {
        -1
    };
    let sc_imm_p = ((!op_sc.is_none()) && al_eq(xa_air_v_op_tag(op_sc), sym("imm-i")));
    let sc_val = (if op_sc.is_none() { 8 } else { (if al_truthy(&(sc_imm_p)) { xa_air_v_op_arg1(op_sc) } else { -1 }) });
    let disp_imm_p = (op_disp.is_none() || al_eq(xa_air_v_op_tag(op_disp), sym("imm-i")));
    let disp_val = (if ((!op_disp.is_none()) && al_truthy(&(disp_imm_p))) { xa_air_v_op_arg1(op_disp) } else { 0 });
    let sh = (if (sc_val == 1) { 0 } else { (if (sc_val == 2) { 1 } else { (if (sc_val == 4) { 2 } else { (if (sc_val == 8) { 3 } else { -1 }) }) }) });
    if ((!(areg == 17)) && al_truthy(&(disp_imm_p)) && (sh >= 0)) {
        let ri = (if ((ig >= 0) && (!(ig == areg))) { ig } else { 17 });
        let s0 = if (ri == 17) {
            xa_be_a64_load_op_gpr(op_idx, 17, loc_map, vmap, fr, None, data_map, st)
        } else {
            st
        };
        let rb = (if ((bg >= 0) && (!(bg == areg))) { bg } else { areg });
        let s1 = if (rb == areg) {
            xa_be_a64_load_op_gpr(op_base, areg, loc_map, vmap, fr, None, data_map, s0)
        } else {
            s0
        };
        let s2 = if (sh == 0) {
            xa_be_a64_emit(vec![sym("add-r"), areg, rb, ri], s1)
        } else {
            xa_be_a64_emit(vec![sym("add-r-lsl"), areg, rb, ri, sh], s1)
        };
        if (!(disp_val == 0)) {
            xa_be_a64_emit_add_off(areg, areg, disp_val, 17, s2)
        } else {
            s2
        }
    } else {
        let forb0 = (if (bg >= 0) { vec![areg, bg] } else { vec![areg] });
        let forb1 = (if (sg >= 0) { cons(sg, forb0) } else { forb0 });
        let forb = (if (dg >= 0) { cons(dg, forb1) } else { forb1 });
        let t0 = xa_be_a64_pick_gpr_temp(forb);
        let tmp1 = xa_be_a64_fr_tmp1(fr);
        let s0 = xa_be_a64_emit_store_off(sym("x"), t0, 29, tmp1, 17, st);
        let s1 = xa_be_a64_load_op_gpr(op_idx, t0, loc_map, vmap, fr, None, data_map, s0);
        let s2 = (if (sc_val == 1) { s1 } else { (if (sc_val == 2) { xa_be_a64_emit(vec![sym("ubfm"), t0, t0, 63, 62], s1) } else { (if (sc_val == 4) { xa_be_a64_emit(vec![sym("ubfm"), t0, t0, 62, 61], s1) } else { (if (sc_val == 8) { xa_be_a64_emit(vec![sym("ubfm"), t0, t0, 61, 60], s1) } else { (if (sc_val >= 0) { {
            let __th_1 = s1;
            let __th_2 = xa_be_a64_emit_imm64(17, sc_val, __th_1);
            xa_be_a64_emit(vec![sym("mul"), t0, t0, 17], __th_2)
        } } else { {
            let __th_1 = s1;
            let __th_2 = xa_be_a64_load_op_gpr(op_sc, 17, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_a64_emit(vec![sym("mul"), t0, t0, 17], __th_2)
        } }) }) }) }) });
        let s3 = if ((!op_disp.is_none()) && (!al_truthy(&(disp_imm_p)))) {
            {
                let __th_1 = s2;
                let __th_2 = xa_be_a64_load_op_gpr(op_disp, 17, loc_map, vmap, fr, None, data_map, __th_1);
                xa_be_a64_emit(vec![sym("add-r"), t0, t0, 17], __th_2)
            }
        } else {
            s2
        };
        let s4 = {
            let __th_1 = s3;
            let __th_2 = xa_be_a64_load_op_gpr(op_base, areg, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_a64_emit(vec![sym("add-r"), areg, areg, t0], __th_2)
        };
        let s5 = if (al_truthy(&(disp_imm_p)) && (!(disp_val == 0))) {
            xa_be_a64_emit_add_off(areg, areg, disp_val, 17, s4)
        } else {
            s4
        };
        xa_be_a64_emit_load_off(sym("x"), t0, 29, tmp1, 17, s5)
    }
}

/// Test whether an optional indexed-memory displacement operand is absent or immediate zero.
pub fn xa_be_a64_zero_disp_p(op_disp: Val) -> Val {
    (
        op_disp.is_none() ||
        (al_eq(xa_air_v_op_tag(op_disp), sym("imm-i")) && (xa_air_v_op_arg1(op_disp) == 0))
    )
}

/// Extract an i32-bounded immediate displacement for indexed addressing, or nil if dynamic.
pub fn xa_be_a64_disp_imm(op_disp: Val) -> Val {
    if op_disp.is_none() {
        0
    } else if (al_eq(xa_air_v_op_tag(op_disp), sym("imm-i")) &&
        al_truthy(&(xa_be_a64_i32_fits(xa_air_v_op_arg1(op_disp))))) {
        xa_air_v_op_arg1(op_disp)
    } else {
        None
    }
}

/// Extract an immediate index scale factor (defaulting to 8 when omitted), or -1 if dynamic.
pub fn xa_be_a64_imm_scale(op_sc: Val) -> Val {
    if op_sc.is_none() {
        8
    } else if al_eq(xa_air_v_op_tag(op_sc), sym("imm-i")) {
        xa_air_v_op_arg1(op_sc)
    } else {
        -1
    }
}

/// Verify base and index GPRs are valid non-scratch registers (0..30 excluding x16/x17) for register-offset loads/stores.
pub fn xa_be_a64_reg_off_regs_ok_p(bg: Val, ig: Val) -> Val {
    (
        (bg >= 0) &&
        (
            (bg <= 30) &&
            (
                (!(bg == 16)) &&
                ((!(bg == 17)) && ((ig >= 0) && ((ig <= 30) && ((!(ig == 16)) && (!(ig == 17))))))
            )
        )
    )
}

/// Return the natural byte width (1, 2, 4, or 8) of an AIR scalar memory type.
pub fn xa_be_a64_mty_access_size(mty: Val) -> Val {
    if ((mty == "f64") || (mty == "i64") || (mty == "val") || (mty == "ptr")) {
        8
    } else if ((mty == "f32") || (mty == "i32")) {
        4
    } else if (mty == "i16") {
        2
    } else if ((mty == "i8") || (mty == "b1")) {
        1
    } else {
        8
    }
}

/// Lower `l.loadx` using native AArch64 `[Xn, Xm, LSL #scale]` register-offset loads when scale is 1 or access-size,
/// including when either `base` or `idx` is spilled (loaded into `x16` without `tmp1` spill/reload).
pub fn xa_be_a64_emit_loadx_ex(dst_xloc: Val, args: Val, dty: Val, zext_p: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
    let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { dty }).to_string();
    let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
    let op_base = nth(0, rem);
    let op_idx = nth(1, rem);
    let nrem = xa_list_len(rem);
    let op_sc = (if (nrem >= 3) { nth(2, rem) } else { None });
    let op_disp = (if (nrem >= 4) { nth(3, rem) } else { None });
    let bg = if al_eq(xa_air_v_op_tag(op_base), sym("var")) {
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr))
    } else {
        -1
    };
    let ig = if al_eq(xa_air_v_op_tag(op_idx), sym("var")) {
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_idx), loc_map, vmap, fr))
    } else {
        -1
    };
    let sc_val = xa_be_a64_imm_scale(op_sc);
    let asz = xa_be_a64_mty_access_size(mty);
    let disp_val = xa_be_a64_disp_imm(op_disp);
    let sc_ok = ((!disp_val.is_none()) && ((sc_val == 1) || (sc_val == asz)));
    let sbit = (if (sc_val == 1) { 0 } else { 1 });
    if (al_truthy(&(sc_ok)) && al_truthy(&(xa_be_a64_reg_off_regs_ok_p(bg, ig)))) {
        let has_disp = (!(disp_val == 0));
        let base = (if al_truthy(&(has_disp)) { 16 } else { bg });
        let st0 = (if al_truthy(&(has_disp)) { xa_be_a64_emit_add_off(16, bg, disp_val, 17, st) } else { st });
        xa_be_a64_emit_regoff_load(dst_xloc, mty, zext_p, base, ig, sbit, fr, st0)
    } else if (al_truthy(&(sc_ok)) && al_truthy(&(xa_be_a64_reg_ok_p(ig)))) {
        let st0 = xa_be_a64_load_op_gpr(op_base, 16, loc_map, vmap, fr, None, data_map, st);
        let st1 = (if (!(disp_val == 0)) { xa_be_a64_emit_add_off(16, 16, disp_val, 17, st0) } else { st0 });
        xa_be_a64_emit_regoff_load(dst_xloc, mty, zext_p, 16, ig, sbit, fr, st1)
    } else if (al_truthy(&(sc_ok)) && (disp_val == 0) && al_truthy(&(xa_be_a64_reg_ok_p(bg)))) {
        let __th_1 = st;
        let __th_2 = xa_be_a64_load_op_gpr(op_idx, 16, loc_map, vmap, fr, None, data_map, __th_1);
        xa_be_a64_emit_regoff_load(dst_xloc, mty, zext_p, bg, 16, sbit, fr, __th_2)
    } else {
        let s1 = xa_be_a64_emit_idx_addr(16, op_base, op_idx, op_sc, op_disp, loc_map, vmap, fr, data_map, st);
        if (al_truthy(&(zext_p)) && ((mty == "i8") || (mty == "i16") || (mty == "i32"))) {
            let dg = xa_be_a64_op_gpr_id(dst_xloc);
            let rd = (if (dg >= 0) { dg } else { 16 });
            let wk = (if (mty == "i8") { sym("b") } else { (if (mty == "i16") { sym("h") } else { sym("w") }) });
            let __th_1 = s1;
            let __th_2 = xa_be_a64_emit_load_off(wk, rd, 16, 0, 17, __th_1);
            xa_be_a64_store_gpr(dst_xloc, rd, __th_2)
        } else {
            xa_be_a64_load_from_mem(dst_xloc, mty, 16, 0, fr, s1)
        }
    }
}

/// Lower indexed `l.loadx` without forced zero-extension via `xa-be-a64-emit-loadx-ex`.
pub fn xa_be_a64_emit_loadx(dst_xloc: Val, args: Val, dty: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    xa_be_a64_emit_loadx_ex(dst_xloc, args, dty, None, loc_map, vmap, fr, data_map, st)
}

/// Lower `l.storex` using native AArch64 `[Xn, Xm, LSL #scale]` register-offset stores when scale is 1 or access-size,
/// including when either `base` or `idx` is spilled and the stored value is already in a register or zero.
pub fn xa_be_a64_emit_storex(args: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
    let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
    let op_base = nth(0, rem);
    let op_idx = nth(1, rem);
    let nrem = xa_list_len(rem);
    let op_val = head(reverse(rem));
    let vty = xa_air_v_op_type(op_val, valtbl);
    let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { (if (!vty.is_none()) { vty } else { "i64" }) }).to_string();
    let op_sc = (if (nrem >= 4) { nth(2, rem) } else { None });
    let op_disp = (if (nrem >= 5) { nth(3, rem) } else { None });
    let bg = if al_eq(xa_air_v_op_tag(op_base), sym("var")) {
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr))
    } else {
        -1
    };
    let ig = if al_eq(xa_air_v_op_tag(op_idx), sym("var")) {
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_idx), loc_map, vmap, fr))
    } else {
        -1
    };
    let sc_val = xa_be_a64_imm_scale(op_sc);
    let asz = xa_be_a64_mty_access_size(mty);
    let disp_val = xa_be_a64_disp_imm(op_disp);
    let sc_ok = ((!disp_val.is_none()) && ((sc_val == 1) || (sc_val == asz)));
    let sbit = (if (sc_val == 1) { 0 } else { 1 });
    let v_var_p = al_eq(xa_air_v_op_tag(op_val), sym("var"));
    let v_xloc = if al_truthy(&(v_var_p)) {
        xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr)
    } else {
        None
    };
    let vg = (if al_truthy(&(v_var_p)) { xa_be_a64_op_gpr_id(v_xloc) } else { -1 });
    let vx = (if al_truthy(&(v_var_p)) { xa_be_a64_op_fpr_id(v_xloc) } else { -1 });
    let z_p = (al_eq(xa_air_v_op_tag(op_val), sym("imm-i")) && (xa_air_v_op_arg1(op_val) == 0));
    if (al_truthy(&(sc_ok)) && al_truthy(&(xa_be_a64_reg_off_regs_ok_p(bg, ig)))) {
        let has_disp = (!(disp_val == 0));
        let base = (if al_truthy(&(has_disp)) { 16 } else { bg });
        let vtmp = (if al_truthy(&(has_disp)) { 17 } else { 16 });
        if ((mty == "f64") || (mty == "f32")) {
            let fop = (if (mty == "f64") { sym("str-rd") } else { sym("str-rs") });
            if (vx >= 0) {
                let st0 = (if al_truthy(&(has_disp)) { xa_be_a64_emit_add_off(16, bg, disp_val, 17, st) } else { st });
                xa_be_a64_emit(vec![fop, vx, base, ig, sbit], st0)
            } else {
                let st0 = xa_be_a64_load_op_fpr_typed_with_tmp(op_val, mty, 30, 16, loc_map, vmap, fr, data_map, st);
                let __th_1 = (if al_truthy(&(has_disp)) { xa_be_a64_emit_add_off(16, bg, disp_val, 17, st0) } else { st0 });
                xa_be_a64_emit(vec![fop, 30, base, ig, sbit], __th_1)
            }
        } else if (mty == "b1") {
            let st0 = {
                let __th_1 = st;
                let __th_2 = xa_be_a64_load_op_gpr(op_val, vtmp, loc_map, vmap, fr, None, data_map, __th_1);
                let __th_3 = xa_be_a64_emit(vec![sym("cmp-i"), vtmp, 0], __th_2);
                xa_be_a64_emit(vec![sym("cset"), vtmp, "ne"], __th_3)
            };
            let __th_1 = (if al_truthy(&(has_disp)) { xa_be_a64_emit_add_off(16, bg, disp_val, 17, st0) } else { st0 });
            xa_be_a64_emit(vec![sym("str-rb"), vtmp, base, ig, 0], __th_1)
        } else {
            let sop = (if (mty == "i8") { sym("str-rb") } else { (if (mty == "i16") { sym("str-rh") } else { (if (mty == "i32") { sym("str-rw") } else { sym("str-rx") }) }) });
            if (vg >= 0) {
                let st0 = (if al_truthy(&(has_disp)) { xa_be_a64_emit_add_off(16, bg, disp_val, 17, st) } else { st });
                xa_be_a64_emit(vec![sop, vg, base, ig, sbit], st0)
            } else if al_truthy(&(z_p)) {
                let st0 = (if al_truthy(&(has_disp)) { xa_be_a64_emit_add_off(16, bg, disp_val, 17, st) } else { st });
                xa_be_a64_emit(vec![sop, 31, base, ig, sbit], st0)
            } else {
                let st0 = xa_be_a64_load_op_gpr(op_val, vtmp, loc_map, vmap, fr, None, data_map, st);
                let __th_1 = (if al_truthy(&(has_disp)) { xa_be_a64_emit_add_off(16, bg, disp_val, 17, st0) } else { st0 });
                xa_be_a64_emit(vec![sop, vtmp, base, ig, sbit], __th_1)
            }
        }
    } else if (al_truthy(&(sc_ok)) &&
        al_truthy(&(xa_be_a64_reg_ok_p(ig))) &&
        ((((mty == "f64") || (mty == "f32")) && (vx >= 0)) ||
            ((!(mty == "b1")) &&
                (!(mty == "f64")) &&
                (!(mty == "f32")) &&
                (al_truthy(&(xa_be_a64_reg_ok_p(vg))) || al_truthy(&(z_p)))))) {
        let st0 = xa_be_a64_load_op_gpr(op_base, 16, loc_map, vmap, fr, None, data_map, st);
        let st1 = (if (!(disp_val == 0)) { xa_be_a64_emit_add_off(16, 16, disp_val, 17, st0) } else { st0 });
        if ((mty == "f64") || (mty == "f32")) {
            xa_be_a64_emit(
                vec![(if (mty == "f64") { sym("str-rd") } else { sym("str-rs") }), vx, 16, ig, sbit],
                st1
            )
        } else {
            let sop = (if (mty == "i8") { sym("str-rb") } else { (if (mty == "i16") { sym("str-rh") } else { (if (mty == "i32") { sym("str-rw") } else { sym("str-rx") }) }) });
            xa_be_a64_emit(vec![sop, (if al_truthy(&(z_p)) { 31 } else { vg }), 16, ig, sbit], st1)
        }
    } else if (al_truthy(&(sc_ok)) &&
        (disp_val == 0) &&
        al_truthy(&(xa_be_a64_reg_ok_p(bg))) &&
        ((((mty == "f64") || (mty == "f32")) && (vx >= 0)) ||
            ((!(mty == "b1")) &&
                (!(mty == "f64")) &&
                (!(mty == "f32")) &&
                (al_truthy(&(xa_be_a64_reg_ok_p(vg))) || al_truthy(&(z_p)))))) {
        let st0 = xa_be_a64_load_op_gpr(op_idx, 16, loc_map, vmap, fr, None, data_map, st);
        if ((mty == "f64") || (mty == "f32")) {
            xa_be_a64_emit(
                vec![(if (mty == "f64") { sym("str-rd") } else { sym("str-rs") }), vx, bg, 16, sbit],
                st0
            )
        } else {
            let sop = (if (mty == "i8") { sym("str-rb") } else { (if (mty == "i16") { sym("str-rh") } else { (if (mty == "i32") { sym("str-rw") } else { sym("str-rx") }) }) });
            xa_be_a64_emit(vec![sop, (if al_truthy(&(z_p)) { 31 } else { vg }), bg, 16, sbit], st0)
        }
    } else {
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit_idx_addr(16, op_base, op_idx, op_sc, op_disp, loc_map, vmap, fr, data_map, __th_1);
        xa_be_a64_store_to_mem(mty, 16, 0, op_val, None, loc_map, vmap, fr, data_map, __th_2)
    }
}

/// Lower `l.store.wb`: write slot, fast-skip fixnums/nil and nursery-only writes when no arena is active,
/// and call `rt_rem_slot` only for old-gen or arena-active pointer writes.
pub fn xa_be_a64_emit_store_wb(args: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
    let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
    let op_base = nth(0, rem);
    let op_off = nth(1, rem);
    let op_val = nth(2, rem);
    let v_var_p = al_eq(xa_air_v_op_tag(op_val), sym("var"));
    let vg = if al_truthy(&(v_var_p)) {
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr))
    } else {
        -1
    };
    let tmp0 = xa_be_a64_fr_tmp0(fr);
    let lskip_r = xa_be_a64_new_lbl(".Lwbs_", st);
    let lskip = head(lskip_r);
    let lcall_r = xa_be_a64_new_lbl(".Lwbc_", tail(lskip_r));
    let lcall = head(lcall_r);
    let st1 = if (vg == 0) {
        {
            let __th_1 = tail(lcall_r);
            let __th_2 = xa_be_a64_emit_store_off(sym("x"), 0, 29, tmp0, 17, __th_1);
            let __th_3 = xa_be_a64_emit_addr_add(0, op_base, op_off, loc_map, vmap, fr, data_map, __th_2);
            xa_be_a64_emit_load_off(sym("x"), 1, 29, tmp0, 17, __th_3)
        }
    } else {
        {
            let __th_1 = tail(lcall_r);
            let __th_2 = xa_be_a64_emit_addr_add(0, op_base, op_off, loc_map, vmap, fr, data_map, __th_1);
            xa_be_a64_load_op_gpr(op_val, 1, loc_map, vmap, fr, None, data_map, __th_2)
        }
    };
    let __th_1 = st1;
    let __th_2 = xa_be_a64_emit(vec![sym("str-x"), 1, 0, 0], __th_1);
    let __th_3 = xa_be_a64_emit(vec![sym("tst-bm"), 1, 0, 2], __th_2);
    let __th_4 = xa_be_a64_emit(vec![sym("bcond"), "eq", lskip], __th_3);
    let __th_5 = xa_be_a64_emit(vec![sym("cmp-i"), 1, 7], __th_4);
    let __th_6 = xa_be_a64_emit(vec![sym("bcond"), "eq", lskip], __th_5);
    let __th_7 = xa_be_a64_emit(vec![sym("ldr-x"), 16, 28, 16], __th_6);
    let __th_8 = xa_be_a64_emit(vec![sym("sub-r"), 16, 0, 16], __th_7);
    let __th_9 = xa_be_a64_emit(vec![sym("ldr-x"), 17, 28, 32], __th_8);
    let __th_10 = xa_be_a64_emit(vec![sym("cmp-r"), 16, 17], __th_9);
    let __th_11 = xa_be_a64_emit(vec![sym("bcond"), "cs", lcall], __th_10);
    let __th_12 = xa_be_a64_emit_load_off(sym("x"), 16, 28, 65496, 17, __th_11);
    let __th_13 = xa_be_a64_emit(vec![sym("cbnz"), 16, lcall], __th_12);
    let __th_14 = xa_be_a64_emit(vec![sym("lbl"), lskip], __th_13);
    let __th_15 = xa_be_a64_emit_cold(vec![sym("lbl"), lcall], __th_14);
    let __th_16 = xa_be_a64_emit_cold(vec![sym("bl"), "rt_rem_slot"], __th_15);
    xa_be_a64_emit_cold(vec![sym("b"), lskip], __th_16)
}

/// Index the RA cold-safepoint save plan by linear instruction position.
pub fn xa_be_a64_save_plan_map(plan: Val, m: Val) -> Val {
    if plan.is_none() {
        m
    } else {
        xa_be_a64_save_plan_map(tail(plan), map_put(m, head(head(plan)), tail(head(plan))))
    }
}

/// Look up RA cold-safepoint save entries `((reg save-loc rk) ...)` for linear position `ipos`, or nil.
pub fn xa_be_a64_csp_saves(ctx: Val, ipos: Val) -> Val {
    if (ctx.len() > 10) {
        (al_at(ctx, 10)).get(ipos)
    } else {
        None
    }
}

/// Find the highest raw save slot index across one cold-safepoint position's save entries, at least `mx`.
pub fn xa_be_a64_pairs_max_raw(pairs: Val, mx: Val) -> Val {
    if pairs.is_none() {
        mx
    } else if al_truthy(&(xa_air_ra_raw_slot_p(nth(1, head(pairs))))) {
        xa_be_a64_pairs_max_raw(tail(pairs), xa_be_a64_max2(mx, nth(1, nth(1, head(pairs)))))
    } else {
        xa_be_a64_pairs_max_raw(tail(pairs), mx)
    }
}

/// Find the highest raw save slot index in a cold-safepoint save plan, at least `mx`.
pub fn xa_be_a64_plan_max_raw(plan: Val, mx: Val) -> Val {
    if plan.is_none() {
        mx
    } else {
        xa_be_a64_plan_max_raw(tail(plan), xa_be_a64_pairs_max_raw(tail(head(plan)), mx))
    }
}

/// Emit cold-path stores saving every caller-saved register live across a cold safepoint into its save slot.
pub fn xa_be_a64_emit_csp_saves_cold_onto(saves: Val, fr: Val, cold_acc: Val) -> Val {
    if saves.is_none() {
        cold_acc
    } else {
        let sv = head(saves);
        let rx = xa_be_a64_resolve_loc(nth(0, sv), fr);
        let sx = xa_be_a64_resolve_loc(nth(1, sv), fr);
        let wk = (if al_eq(head(rx), sym("fpr")) { sym("d") } else { sym("x") });
        xa_be_a64_emit_csp_saves_cold_onto(tail(saves), fr, xa_be_a64_emit_store_off_onto(wk, tail(rx), 29, tail(sx), 17, cold_acc))
    }
}

/// Emit cold-path reloads restoring every caller-saved register after a cold-safepoint slow call.
pub fn xa_be_a64_emit_csp_reloads_cold_onto(saves: Val, fr: Val, cold_acc: Val) -> Val {
    if saves.is_none() {
        cold_acc
    } else {
        let sv = head(saves);
        let rx = xa_be_a64_resolve_loc(nth(0, sv), fr);
        let sx = xa_be_a64_resolve_loc(nth(1, sv), fr);
        let wk = (if al_eq(head(rx), sym("fpr")) { sym("d") } else { sym("x") });
        xa_be_a64_emit_csp_reloads_cold_onto(tail(saves), fr, xa_be_a64_emit_load_off_onto(wk, tail(rx), 29, tail(sx), 17, cold_acc))
    }
}

/// Reset every counted GC save slot in `saves` to tagged nil (7) on the cold path so no stale root outlives the call.
pub fn xa_be_a64_emit_csp_scrub_gc_cold_onto(saves: Val, fr: Val, nil_loaded: Val, cold_acc: Val) -> Val {
    if saves.is_none() {
        cold_acc
    } else {
        let sv = head(saves);
        let sl = nth(1, sv);
        if (!al_truthy(&(xa_air_ra_gc_slot_p(sl)))) {
            xa_be_a64_emit_csp_scrub_gc_cold_onto(tail(saves), fr, nil_loaded, cold_acc)
        } else {
            let off = tail(xa_be_a64_resolve_loc(sl, fr));
            let c0 = (if al_truthy(&(nil_loaded)) { cold_acc } else { cons(vec![sym("movz"), 16, 7, 0], cold_acc) });
            let c1 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 29, off, 17, c0);
            let keep_nil = ((off >= -16777215) && (off <= 16777215));
            xa_be_a64_emit_csp_scrub_gc_cold_onto(tail(saves), fr, keep_nil, c1)
        }
    }
}

/// Emit cold-path saves for a cold safepoint onto codegen state.
pub fn xa_be_a64_emit_csp_saves_cold(saves: Val, fr: Val, st: Val) -> Val {
    if saves.is_none() {
        st
    } else {
        vec![nth(0, st), xa_be_a64_emit_csp_saves_cold_onto(saves, fr, nth(1, st)), nth(2, st)]
    }
}

/// Emit cold-path reloads followed by GC-save-slot nil scrubbing onto codegen state.
pub fn xa_be_a64_emit_csp_restores_cold(saves: Val, fr: Val, st: Val) -> Val {
    if saves.is_none() {
        st
    } else {
        let c1 = xa_be_a64_emit_csp_reloads_cold_onto(saves, fr, nth(1, st));
        let c2 = xa_be_a64_emit_csp_scrub_gc_cold_onto(saves, fr, None, c1);
        vec![nth(0, st), c2, nth(2, st)]
    }
}

/// Emit fast bump-pointer allocation (`x27`/`x26`) for constant 8B-aligned sizes, supporting batched
/// nursery checks (`alloc-batch-total` / `alloc-batch-member`) and cold-safepoint `rt_alloc` fallback.
pub fn xa_be_a64_emit_alloc_const_fast(dst_xloc: Val, n: Val, ntot: Val, hdr: Val, batch_member_p: Val, saves: Val, fr: Val, st: Val) -> Val {
    let dg = xa_be_a64_op_gpr_id(dst_xloc);
    let r_dst = (if (dg >= 0) { dg } else { 17 });
    if al_truthy(&(batch_member_p)) {
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![sym("mov-rr"), r_dst, 27], __th_1);
        let __th_3 = xa_be_a64_emit_add_off(27, 27, n, 16, __th_2);
        let __th_4 = xa_be_a64_emit_imm64(16, hdr, __th_3);
        let __th_5 = xa_be_a64_emit(vec![sym("str-x"), 16, r_dst, 0], __th_4);
        xa_be_a64_store_gpr(dst_xloc, r_dst, __th_5)
    } else {
        let lslow_r = xa_be_a64_new_lbl(".Lalslow_", st);
        let lslow = head(lslow_r);
        let ldone_r = xa_be_a64_new_lbl(".Laldon_", tail(lslow_r));
        let ldone = head(ldone_r);
        let st1a = {
            let __th_1 = tail(ldone_r);
            let __th_2 = xa_be_a64_emit_add_off(16, 27, ntot, 17, __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("cmp-r"), 16, 26], __th_2);
            let __th_4 = xa_be_a64_emit(vec![sym("bcond"), "hi", lslow], __th_3);
            xa_be_a64_emit(vec![sym("mov-rr"), r_dst, 27], __th_4)
        };
        let st1 = if (ntot == n) {
            xa_be_a64_emit(vec![sym("mov-rr"), 27, 16], st1a)
        } else {
            xa_be_a64_emit_add_off(27, 27, n, 16, st1a)
        };
        let st2 = {
            let __th_1 = st1;
            let __th_2 = xa_be_a64_emit_cold(vec![sym("lbl"), lslow], __th_1);
            xa_be_a64_emit_csp_saves_cold(saves, fr, __th_2)
        };
        let st2b = vec![nth(0, st2), xa_be_a64_emit_imm64_onto(0, ntot, nth(1, st2)), nth(2, st2)];
        let st2c = xa_be_a64_emit_cold(vec![sym("bl"), "rt_alloc"], st2b);
        let st3 = if (ntot > n) {
            {
                let c3 = xa_be_a64_emit_add_off_onto(27, 0, n, 17, nth(1, st2c));
                vec![nth(0, st2c), c3, nth(2, st2c)]
            }
        } else {
            st2c
        };
        if (dg >= 0) {
            let st4 = (if (dg == 0) { st3 } else { xa_be_a64_emit_cold(vec![sym("mov-rr"), dg, 0], st3) });
            let st5 = {
                let __th_1 = st4;
                let __th_2 = xa_be_a64_emit_csp_restores_cold(saves, fr, __th_1);
                let __th_3 = xa_be_a64_emit_cold(vec![sym("b"), ldone], __th_2);
                let __th_4 = xa_be_a64_emit(vec![sym("lbl"), ldone], __th_3);
                let __th_5 = xa_be_a64_emit_imm64(16, hdr, __th_4);
                xa_be_a64_emit(vec![sym("str-x"), 16, dg, 0], __th_5)
            };
            st5
        } else {
            let c_hdr = {
                let __th_1 = nth(1, st3);
                let __th_2 = xa_be_a64_emit_imm64_onto(16, hdr, __th_1);
                cons(vec![sym("str-x"), 16, 0, 0], __th_2)
            };
            let c_st = (if dst_xloc.is_none() { c_hdr } else { (if al_eq(head(dst_xloc), sym("mem")) { xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, tail(dst_xloc), 17, c_hdr) } else { (if al_eq(head(dst_xloc), sym("fpr")) { cons(vec![sym("fmov-dx"), tail(dst_xloc), 0], c_hdr) } else { c_hdr }) }) });
            let st4 = {
                let __th_1 = vec![nth(0, st3), c_st, nth(2, st3)];
                let __th_2 = xa_be_a64_emit_csp_restores_cold(saves, fr, __th_1);
                xa_be_a64_emit_cold(vec![sym("b"), ldone], __th_2)
            };
            let __th_1 = st4;
            let __th_2 = xa_be_a64_emit_imm64(16, hdr, __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("str-x"), 16, 17, 0], __th_2);
            let __th_4 = xa_be_a64_store_gpr(dst_xloc, 17, __th_3);
            xa_be_a64_emit(vec![sym("lbl"), ldone], __th_4)
        }
    }
}

/// Lower `l.alloc` and `l.alloc.fill`: const bump fast path or dynamic bounds/alignment check,
/// cold `rt_alloc` slow path (with cold-safepoint saves/restores for `l.alloc`), fill loop, and write barrier.
pub fn xa_be_a64_emit_alloc(dst_xloc: Val, args: Val, attrs: Val, fill_p: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, saves: Val, st: Val) -> Val {
    let op_sz = nth(0, args);
    let op_hdr = nth(1, args);
    let sz_imm_p = if al_eq(xa_air_v_op_tag(op_sz), sym("imm-i")) {
        xa_be_a64_i32_fits(xa_air_v_op_arg1(op_sz))
    } else {
        None
    };
    let imm_raw_sz = (if al_truthy(&(sz_imm_p)) { xa_air_v_op_arg1(op_sz) } else { 0 });
    let imm_oob = (if al_truthy(&(sz_imm_p)) { ((imm_raw_sz < 0) || (imm_raw_sz > 536870912)) } else { None });
    let imm_eff_sz = if (al_truthy(&(sz_imm_p)) && (!al_truthy(&(imm_oob)))) {
        {
            let a = xa_be_a64_align_up(imm_raw_sz, 8);
            if (a < 8) {
                8
            } else {
                a
            }
        }
    } else {
        0
    };
    let const_fast_p = (if (!al_truthy(&(fill_p))) { xa_be_a64_alloc_const_fast_p(args) } else { None });
    if al_truthy(&(const_fast_p)) {
        xa_be_a64_emit_alloc_const(dst_xloc, attrs, fr, saves, st, op_hdr, imm_eff_sz)
    } else {
        xa_be_a64_emit_alloc_dyn(dst_xloc, args, fill_p, valtbl, loc_map, vmap, fr, data_map, saves, st, op_sz, op_hdr, sz_imm_p, imm_oob, imm_eff_sz)
    }
}

/// Lower an `l.alloc` whose constant size takes the bump fast path, honoring `alloc-batch-total` batching hints.
// local
fn xa_be_a64_emit_alloc_const(dst_xloc: Val, attrs: Val, fr: Val, saves: Val, st: Val, op_hdr: Val, imm_eff_sz: Val) -> Val {
    let batch_member_p = xa_be_a64_attr_flag_p(attrs, "alloc-batch-member");
    let bt_h = xa_air_v_get_attr(attrs, "alloc-batch-total");
    let ntot = if ((!bt_h.is_none()) &&
            numberp(tail(bt_h)) &&
            (tail(bt_h) >= imm_eff_sz) &&
            (tail(bt_h) <= 32768)) {
        tail(bt_h)
    } else {
        imm_eff_sz
    };
    xa_be_a64_emit_alloc_const_fast(dst_xloc, imm_eff_sz, ntot, xa_air_v_op_arg1(op_hdr), batch_member_p, saves, fr, st)
}

/// Lower a dynamic or `l.alloc.fill` allocation: bounds/alignment check, cold `rt_alloc` slow path with cold-safepoint
/// saves/restores, then the fill loop (via `xa-be-a64-emit-alloc-fill-loop`) or the plain result store.
// local
fn xa_be_a64_emit_alloc_dyn(dst_xloc: Val, args: Val, fill_p: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, saves: Val, st: Val, op_sz: Val, op_hdr: Val, sz_imm_p: Val, imm_oob: Val, imm_eff_sz: Val) -> Val {
    let op_fill = (if al_truthy(&(fill_p)) { nth(2, args) } else { None });
    let val_fill_p = if al_truthy(&(fill_p)) {
        {
            let ft = xa_air_v_op_tag(op_fill);
            if al_eq(ft, sym("var")) {
                let fty = xa_air_v_op_type(op_fill, valtbl);
                (fty.is_none() || (fty.to_string() == "val"))
            } else {
                (
                    al_eq(ft, sym("imm-nil")) ||
                    (
                        al_eq(ft, sym("imm-t")) ||
                        (
                            al_eq(ft, sym("imm-sym")) ||
                            (al_eq(ft, sym("imm-str")) || (al_eq(ft, sym("imm-data")) || al_eq(ft, sym("imm-quote"))))
                        )
                    )
                )
            }
        }
    } else {
        None
    };
    let lslow_r = xa_be_a64_new_lbl(".Lalslow_", st);
    let lslow = head(lslow_r);
    let ldone_r = xa_be_a64_new_lbl(".Laldon_", tail(lslow_r));
    let ldone = head(ldone_r);
    let tmp0 = xa_be_a64_fr_tmp0(fr);
    let tmp1 = xa_be_a64_fr_tmp1(fr);
    let tmp2 = xa_be_a64_fr_tmp2(fr);
    let tmp3 = xa_be_a64_fr_tmp3(fr);
    let fill_stage_off = xa_be_a64_stage_slot_off(fr, 0);
    let fill_slot = (if al_truthy(&(val_fill_p)) { fill_stage_off } else { tmp2 });
    let st1 = {
        let __th_1 = tail(ldone_r);
        let __th_2 = xa_be_a64_load_op_gpr(op_sz, 16, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_a64_emit_store_off(sym("x"), 16, 29, tmp0, 17, __th_2);
        let __th_4 = xa_be_a64_load_op_gpr(op_hdr, 16, loc_map, vmap, fr, None, data_map, __th_3);
        xa_be_a64_emit_store_off(sym("x"), 16, 29, tmp1, 17, __th_4)
    };
    let st2a = if al_truthy(&(fill_p)) {
        {
            let __th_1 = st1;
            let __th_2 = xa_be_a64_load_op_gpr(op_fill, 16, loc_map, vmap, fr, val_fill_p, data_map, __th_1);
            xa_be_a64_emit_store_off(sym("x"), 16, 29, fill_slot, 17, __th_2)
        }
    } else {
        st1
    };
    let st2 = {
        let __th_1 = st2a;
        let __th_2 = xa_be_a64_emit_load_off(sym("x"), 0, 29, tmp0, 17, __th_1);
        xa_be_a64_emit_load_off(sym("x"), 1, 29, tmp1, 17, __th_2)
    };
    let st3 = (if al_truthy(&(imm_oob)) { xa_be_a64_emit(vec![sym("b"), lslow], st2) } else { (if al_truthy(&(sz_imm_p)) { {
        let __th_1 = st2;
        let __th_2 = xa_be_a64_emit_imm64(16, imm_eff_sz, __th_1);
        let __th_3 = xa_be_a64_emit_store_off(sym("x"), 16, 29, tmp0, 17, __th_2);
        xa_be_a64_emit_add_off(16, 27, imm_eff_sz, 17, __th_3)
    } } else { {
        let lnz_r = xa_be_a64_new_lbl(".Laln0_", st2);
        let lnz = head(lnz_r);
        let __th_1 = tail(lnz_r);
        let __th_2 = xa_be_a64_emit_imm64(16, 536870912, __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("cmp-r"), 0, 16], __th_2);
        let __th_4 = xa_be_a64_emit(vec![sym("bcond"), "hi", lslow], __th_3);
        let __th_5 = xa_be_a64_emit(vec![sym("cmp-i"), 0, 0], __th_4);
        let __th_6 = xa_be_a64_emit(vec![sym("bcond"), "gt", lnz], __th_5);
        let __th_7 = xa_be_a64_emit(vec![sym("movz"), 0, 8, 0], __th_6);
        let __th_8 = xa_be_a64_emit(vec![sym("lbl"), lnz], __th_7);
        let __th_9 = xa_be_a64_emit(vec![sym("add-i"), 0, 0, 7], __th_8);
        let __th_10 = xa_be_a64_emit_bitm(sym("and-bm"), sym("and-r"), 0, 0, -8, 16, __th_9);
        let __th_11 = xa_be_a64_emit_store_off(sym("x"), 0, 29, tmp0, 17, __th_10);
        xa_be_a64_emit(vec![sym("add-r"), 16, 27, 0], __th_11)
    } }) });
    let st4 = if al_truthy(&(imm_oob)) {
        st3
    } else {
        {
            let __th_1 = st3;
            let __th_2 = xa_be_a64_emit(vec![sym("cmp-r"), 16, 26], __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("bcond"), "hi", lslow], __th_2);
            let __th_4 = xa_be_a64_emit(vec![sym("mov-rr"), 0, 27], __th_3);
            let __th_5 = xa_be_a64_emit(vec![sym("mov-rr"), 27, 16], __th_4);
            xa_be_a64_emit(vec![sym("str-x"), 1, 0, 0], __th_5)
        }
    };
    let st5a = {
        let __th_1 = st4;
        let __th_2 = xa_be_a64_emit_cold(vec![sym("lbl"), lslow], __th_1);
        xa_be_a64_emit_csp_saves_cold(saves, fr, __th_2)
    };
    let st5b = {
        let __th_1 = vec![
            nth(0, st5a),
            xa_be_a64_emit_load_off_onto(sym("x"), 0, 29, tmp0, 17, nth(1, st5a)),
            nth(2, st5a)
        ];
        let __th_2 = xa_be_a64_emit_cold(vec![sym("bl"), "rt_alloc"], __th_1);
        xa_be_a64_emit_csp_restores_cold(saves, fr, __th_2)
    };
    let c_body2 = {
        let l1 = xa_be_a64_emit_load_off_onto(sym("x"), 1, 29, tmp1, 17, nth(1, st5b));
        let l2 = cons(vec![sym("str-x"), 1, 0, 0], l1);
        let l3 = cons(vec![sym("b"), ldone], l2);
        l3
    };
    let st5 = vec![nth(0, st5b), c_body2, nth(2, st5b)];
    let st6 = xa_be_a64_emit(vec![sym("lbl"), ldone], st5);
    if (!al_truthy(&(fill_p))) {
        xa_be_a64_store_gpr(dst_xloc, 0, st6)
    } else {
        xa_be_a64_emit_alloc_fill_loop(dst_xloc, op_hdr, val_fill_p, tmp0, tmp1, tmp2, tmp3, fill_stage_off, fill_slot, st6)
    }
}

/// Emit the `l.alloc.fill` loop that stores the fill value into every payload word, plus the write-barrier pass
/// for heap-valued fills, then store the result.
// local
fn xa_be_a64_emit_alloc_fill_loop(dst_xloc: Val, op_hdr: Val, val_fill_p: Val, tmp0: Val, tmp1: Val, tmp2: Val, tmp3: Val, fill_stage_off: Val, fill_slot: Val, st6: Val) -> Val {
    let lloop_r = xa_be_a64_new_lbl(".Lalfill_", st6);
    let lloop = head(lloop_r);
    let lfend_r = xa_be_a64_new_lbl(".Lalfdn_", tail(lloop_r));
    let lfend = head(lfend_r);
    let st7 = {
        let __th_1 = tail(lfend_r);
        let __th_2 = xa_be_a64_emit_load_off(sym("x"), 1, 29, tmp0, 17, __th_1);
        let __th_3 = xa_be_a64_emit_load_off(sym("x"), 2, 29, fill_slot, 17, __th_2);
        let __th_4 = xa_be_a64_emit(vec![sym("add-i"), 3, 0, 8], __th_3);
        let __th_5 = xa_be_a64_emit(vec![sym("add-r"), 4, 0, 1], __th_4);
        let __th_6 = xa_be_a64_emit(vec![sym("lbl"), lloop], __th_5);
        let __th_7 = xa_be_a64_emit(vec![sym("cmp-r"), 3, 4], __th_6);
        let __th_8 = xa_be_a64_emit(vec![sym("bcond"), "cs", lfend], __th_7);
        let __th_9 = xa_be_a64_emit(vec![sym("str-x"), 2, 3, 0], __th_8);
        let __th_10 = xa_be_a64_emit(vec![sym("add-i"), 3, 3, 8], __th_9);
        let __th_11 = xa_be_a64_emit(vec![sym("b"), lloop], __th_10);
        xa_be_a64_emit(vec![sym("lbl"), lfend], __th_11)
    };
    if ((!al_truthy(&(val_fill_p))) ||
        (al_eq(xa_air_v_op_tag(op_hdr), sym("imm-i")) &&
            (!(al_truthy(&(xa_air_v_hdr_kind_has_val_p(al_mod(xa_air_v_op_arg1(op_hdr), 256)))))))) {
        xa_be_a64_store_gpr(dst_xloc, 0, st7)
    } else {
        let lwb_r = xa_be_a64_new_lbl(".Lalwb_", st7);
        let lwb = head(lwb_r);
        let lwbn_r = xa_be_a64_new_lbl(".Lalwbn_", tail(lwb_r));
        let lwbn = head(lwbn_r);
        let lwbdn_r = xa_be_a64_new_lbl(".Lalwbdn_", tail(lwbn_r));
        let lwbdn = head(lwbdn_r);
        let lskip_r = xa_be_a64_new_lbl(".Lalwbsk_", tail(lwbdn_r));
        let lskip = head(lskip_r);
        let wb_start = if (al_eq(xa_air_v_op_tag(op_hdr), sym("imm-i")) && (al_mod(xa_air_v_op_arg1(op_hdr), 256) == 104)) {
            16
        } else {
            8
        };
        let st8 = {
            let __th_1 = tail(lskip_r);
            let __th_2 = xa_be_a64_emit(vec![sym("tst-bm"), 2, 0, 2], __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("bcond"), "eq", lskip], __th_2);
            let __th_4 = xa_be_a64_emit(vec![sym("cmp-i"), 2, 7], __th_3);
            let __th_5 = xa_be_a64_emit(vec![sym("bcond"), "eq", lskip], __th_4);
            let __th_6 = xa_be_a64_emit(vec![sym("ldr-x"), 5, 28, 16], __th_5);
            let __th_7 = xa_be_a64_emit(vec![sym("sub-r"), 16, 0, 5], __th_6);
            let __th_8 = xa_be_a64_emit(vec![sym("ldr-x"), 5, 28, 32], __th_7);
            let __th_9 = xa_be_a64_emit(vec![sym("cmp-r"), 16, 5], __th_8);
            let __th_10 = xa_be_a64_emit(vec![sym("bcond"), "cs", lwb], __th_9);
            let __th_11 = xa_be_a64_emit_load_off(sym("x"), 16, 28, 65496, 17, __th_10);
            let __th_12 = xa_be_a64_emit(vec![sym("cbnz"), 16, lwb], __th_11);
            let __th_13 = xa_be_a64_emit(vec![sym("b"), lskip], __th_12);
            let __th_14 = xa_be_a64_emit(vec![sym("lbl"), lwb], __th_13);
            let __th_15 = xa_be_a64_emit_store_off(sym("x"), 0, 29, tmp1, 17, __th_14);
            let __th_16 = xa_be_a64_emit(vec![sym("add-i"), 3, 0, wb_start], __th_15);
            let __th_17 = xa_be_a64_emit_store_off(sym("x"), 3, 29, tmp2, 17, __th_16);
            let __th_18 = xa_be_a64_emit_store_off(sym("x"), 4, 29, tmp3, 17, __th_17);
            let __th_19 = xa_be_a64_emit(vec![sym("lbl"), lwbn], __th_18);
            let __th_20 = xa_be_a64_emit_load_off(sym("x"), 3, 29, tmp2, 17, __th_19);
            let __th_21 = xa_be_a64_emit_load_off(sym("x"), 4, 29, tmp3, 17, __th_20);
            let __th_22 = xa_be_a64_emit(vec![sym("cmp-r"), 3, 4], __th_21);
            let __th_23 = xa_be_a64_emit(vec![sym("bcond"), "cs", lwbdn], __th_22);
            let __th_24 = xa_be_a64_emit(vec![sym("mov-rr"), 0, 3], __th_23);
            let __th_25 = xa_be_a64_emit_load_off(sym("x"), 1, 29, fill_stage_off, 17, __th_24);
            let __th_26 = xa_be_a64_emit(vec![sym("bl"), "rt_rem_slot"], __th_25);
            let __th_27 = xa_be_a64_emit_load_off(sym("x"), 3, 29, tmp2, 17, __th_26);
            let __th_28 = xa_be_a64_emit(vec![sym("add-i"), 3, 3, 8], __th_27);
            let __th_29 = xa_be_a64_emit_store_off(sym("x"), 3, 29, tmp2, 17, __th_28);
            let __th_30 = xa_be_a64_emit(vec![sym("b"), lwbn], __th_29);
            let __th_31 = xa_be_a64_emit(vec![sym("lbl"), lwbdn], __th_30);
            let __th_32 = xa_be_a64_emit_load_off(sym("x"), 0, 29, tmp1, 17, __th_31);
            let __th_33 = xa_be_a64_emit(vec![sym("lbl"), lskip], __th_32);
            let __th_34 = xa_be_a64_emit(vec![sym("movz"), 16, 7, 0], __th_33);
            xa_be_a64_emit_store_off(sym("x"), 16, 29, fill_stage_off, 17, __th_34)
        };
        xa_be_a64_store_gpr(dst_xloc, 0, st8)
    }
}

/// Initialize captured environment slots of a newly allocated closure via `rt_rem_slot` write barriers.
pub fn xa_be_a64_emit_fill_clo_env(envs: Val, idx: Val, fr: Val, st: Val) -> Val {
    if envs.is_none() {
        st
    } else {
        let clo_off = xa_be_a64_stage_slot_off(fr, 0);
        let env_off = xa_be_a64_stage_slot_off(fr, al_wrap((idx + 1)));
        let slot_off = al_wrap((36 + al_wrap((8 * idx))));
        xa_be_a64_emit_fill_clo_env(tail(envs), al_wrap((idx + 1)), fr, {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit_load_off(sym("x"), 0, 29, clo_off, 17, __th_1);
            let __th_3 = xa_be_a64_emit_add_off(0, 0, slot_off, 17, __th_2);
            let __th_4 = xa_be_a64_emit_load_off(sym("x"), 1, 29, env_off, 17, __th_3);
            xa_be_a64_emit(vec![sym("bl"), "rt_rem_slot"], __th_4)
        })
    }
}

/// Store operands sequentially into GC-rooted staging slots across a safepoint.
pub fn xa_be_a64_stage_args_loop(args: Val, idx: Val, base_slot: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if args.is_none() {
        st
    } else {
        let off = xa_be_a64_gc_slot_off(al_wrap((base_slot + idx)));
        xa_be_a64_stage_args_loop(tail(args), al_wrap((idx + 1)), base_slot, loc_map, vmap, fr, data_map, xa_be_a64_move_op_to_xloc(cons(sym("mem"), off), head(args), loc_map, vmap, fr, None, data_map, st))
    }
}

/// Stage variadic/closure arguments in reverse GC-slot order so `[argv_ptr + 8*j]` ascends with `j`.
pub fn xa_be_a64_stage_argv_loop(args: Val, j: Val, argc: Val, fr: Val, loc_map: Val, vmap: Val, data_map: Val, st: Val) -> Val {
    if args.is_none() {
        st
    } else {
        let off = xa_be_a64_gc_slot_off(al_wrap((xa_be_a64_fr_stage_start(fr) + al_wrap((al_wrap((argc - 1)) - j)))));
        xa_be_a64_stage_argv_loop(tail(args), al_wrap((j + 1)), argc, fr, loc_map, vmap, data_map, xa_be_a64_move_op_to_xloc(cons(sym("mem"), off), head(args), loc_map, vmap, fr, None, data_map, st))
    }
}

/// Tail-recursively overwrite staged GC slots with tagged nil (`x16 = 7`), pairing adjacent slots into `stp-off` when in range.
pub fn xa_be_a64_scrub_stage_slots_loop(idx: Val, cnt: Val, fr: Val, st: Val) -> Val {
    if (idx >= cnt) {
        st
    } else {
        let off = xa_be_a64_stage_slot_off(fr, idx);
        if ((al_wrap((idx + 1)) < cnt) &&
            (al_wrap((off - 8)) >= -512) &&
            (al_wrap((off - 8)) <= 504) &&
            (al_mod(off, 8) == 0)) {
            xa_be_a64_scrub_stage_slots_loop(al_wrap((idx + 2)), cnt, fr, xa_be_a64_emit(vec![sym("stp-off"), 16, 16, 29, al_div(al_wrap((off - 8)), 8)], st))
        } else {
            xa_be_a64_scrub_stage_slots_loop(al_wrap((idx + 1)), cnt, fr, xa_be_a64_emit_store_off(sym("x"), 16, 29, off, 17, st))
        }
    }
}

/// Scrub used GC staging slots back to tagged nil after a call so dead pointers are not retained.
pub fn xa_be_a64_scrub_stage_slots(cnt: Val, fr: Val, st: Val) -> Val {
    if (cnt <= 0) {
        st
    } else {
        let st1 = xa_be_a64_emit(vec![sym("movz"), 16, 7, 0], st);
        xa_be_a64_scrub_stage_slots_loop(0, cnt, fr, st1)
    }
}

/// Lower `h.clo.new`: load static tag-4 closure pointer when 0 captures, else stage captures,
/// call `rt_alloc_clo`, populate env slots with write barriers, and scrub staging slots.
pub fn xa_be_a64_emit_clo_new(dst_xloc: Val, args: Val, fn_lbl_map: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let fname = xa_air_v_callee_name(args);
    let envs = tail(args);
    let nenv = xa_list_len(envs);
    if (nenv == 0) {
        let clbl = xa_be_a64_clo_lbl(fname, fn_lbl_map);
        if clbl.is_none() {
            panic!("{}", concat("Unknown builtin closure: ", fname));
        } else {
            let r_d = (if (xa_be_a64_op_gpr_id(dst_xloc) >= 0) { xa_be_a64_op_gpr_id(dst_xloc) } else { 16 });
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit(vec![sym("adr-lbl-add"), r_d, clbl, 4], __th_1);
            xa_be_a64_store_gpr(dst_xloc, r_d, __th_2)
        }
    } else {
        let flbl = xa_be_a64_fn_lbl(fname, fn_lbl_map);
        let fh = (if fn_lbl_map.is_none() { None } else { fn_lbl_map.get(fname) });
        let arity = (if fh.is_none() { 0 } else { nth(2, fh) });
        let clo_off = xa_be_a64_stage_slot_off(fr, 0);
        let st1 = xa_be_a64_stage_args_loop(envs, 1, xa_be_a64_fr_stage_start(fr), loc_map, vmap, fr, data_map, st);
        let __th_1 = {
            let __th_1 = st1;
            let __th_2 = xa_be_a64_emit(vec![sym("adr-lbl"), 0, flbl], __th_1);
            let __th_3 = xa_be_a64_emit_imm64(1, arity, __th_2);
            let __th_4 = xa_be_a64_emit_imm64(2, nenv, __th_3);
            let __th_5 = xa_be_a64_emit(vec![sym("movz"), 3, 7, 0], __th_4);
            let __th_6 = xa_be_a64_emit(vec![sym("bl"), "rt_alloc_clo"], __th_5);
            xa_be_a64_emit_store_off(sym("x"), 0, 29, clo_off, 17, __th_6)
        };
        let __th_2 = xa_be_a64_emit_fill_clo_env(envs, 0, fr, __th_1);
        let __th_3 = xa_be_a64_load_gpr(cons(sym("mem"), clo_off), 0, __th_2);
        let __th_4 = xa_be_a64_scrub_stage_slots(al_wrap((1 + nenv)), fr, __th_3);
        xa_be_a64_store_gpr(dst_xloc, 0, __th_4)
    }
}

/// Direct fixed-arg call setup (a0..a7 -> x0..x7, d0..d7, overflow -> [x28 + 512..])
pub fn xa_be_a64_split_call_args(args: Val, gidx: Val, fidx: Val, eidx: Val, vmap: Val, valtbl: Val, loc_map: Val, reg_pairs: Val, imm_regs: Val, extras: Val) -> Val {
    if args.is_none() {
        if (eidx > 1024) {
            panic!("{}", concat("A64 call extra-args overflow: max 1024 qwords, got ", eidx.to_string()));
        } else {
            vec![reverse(reg_pairs), reverse(imm_regs), reverse(extras), eidx]
        }
    } else {
        let op = head(args);
        let tag = xa_air_v_op_tag(op);
        let oty = xa_air_v_op_type(op, valtbl);
        let rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep((if oty.is_none() { "val" } else { oty })));
        let fp_or_simd = (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")));
        let simd_p = al_eq(rk, sym("simd"));
        let targs = vec!["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"];
        let tfp = vec!["d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"];
        if al_truthy(&(fp_or_simd)) {
            if al_truthy(&(xa_air_int_fp_arg_reg_p(None, fidx))) {
                let dst_reg = nth(fidx, tfp);
                if al_eq(tag, sym("var")) {
                    let loc0 = xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
                    let loc = if (al_truthy(&(simd_p)) && al_truthy(&(xa_air_ra_raw_slot_p(loc0)))) {
                        vec![sym("simd-slot"), nth(1, loc0)]
                    } else {
                        loc0
                    };
                    xa_be_a64_split_call_args(tail(args), gidx, al_wrap((fidx + 1)), eidx, vmap, valtbl, loc_map, cons(cons(dst_reg, loc), reg_pairs), imm_regs, extras)
                } else {
                    xa_be_a64_split_call_args(tail(args), gidx, al_wrap((fidx + 1)), eidx, vmap, valtbl, loc_map, reg_pairs, cons(cons(dst_reg, op), imm_regs), extras)
                }
            } else if (!(al_truthy(&(xa_be_a64_extra_arg_slot_ok_p(eidx, rk))))) {
                panic!("{}", concat("A64 call extra-args overflow at slot ", eidx.to_string()));
            } else {
                xa_be_a64_split_call_args(tail(args), gidx, al_wrap((fidx + 1)), al_wrap((eidx + (if al_truthy(&(simd_p)) { 2 } else { 1 }))), vmap, valtbl, loc_map, reg_pairs, imm_regs, cons(vec![eidx, rk, op], extras))
            }
        } else if (gidx < 8) {
            let dst_reg = nth(gidx, targs);
            if al_eq(tag, sym("var")) {
                let loc = xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
                xa_be_a64_split_call_args(tail(args), al_wrap((gidx + 1)), fidx, eidx, vmap, valtbl, loc_map, cons(cons(dst_reg, loc), reg_pairs), imm_regs, extras)
            } else {
                xa_be_a64_split_call_args(tail(args), al_wrap((gidx + 1)), fidx, eidx, vmap, valtbl, loc_map, reg_pairs, cons(cons(dst_reg, op), imm_regs), extras)
            }
        } else {
            if (!(al_truthy(&(xa_be_a64_extra_arg_slot_ok_p(eidx, sym("gpr")))))) {
                panic!("{}", concat("A64 call extra-args overflow at slot ", eidx.to_string()));
            } else {
                xa_be_a64_split_call_args(tail(args), al_wrap((gidx + 1)), fidx, al_wrap((eidx + 1)), vmap, valtbl, loc_map, reg_pairs, imm_regs, cons(vec![eidx, sym("gpr"), op], extras))
            }
        }
    }
}

/// Store each overflow call argument (>8 GPR / >8 FPR) directly into `[x28 + 512 + 8*eidx]` via `xzr`, live regs, or `x16`.
pub fn xa_be_a64_store_extra_call_args_loop(extras: Val, last_c: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if extras.is_none() {
        st
    } else {
        let it = head(extras);
        let eidx = nth(0, it);
        let rk = nth(1, it);
        let _chk = if al_truthy(&(xa_be_a64_extra_arg_slot_ok_p(eidx, rk))) {
            None
        } else {
            panic!("{}", concat("A64 call extra-args overflow at slot ", eidx.to_string()))
        };
        let op = nth(2, it);
        let off = al_wrap((512 + al_wrap((8 * eidx))));
        let tag = xa_air_v_op_tag(op);
        if (al_eq(rk, sym("simd")) || al_eq(rk, sym("fp"))) {
            let wk = (if al_eq(rk, sym("simd")) { sym("q") } else { sym("d") });
            let xl = if al_eq(tag, sym("var")) {
                xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr)
            } else {
                None
            };
            let fid = (if (pairp(xl) && al_eq(head(xl), sym("fpr"))) { tail(xl) } else { -1 });
            let st1 = if (fid >= 0) {
                xa_be_a64_emit_store_off(wk, fid, 28, off, 17, st)
            } else {
                {
                    let __th_1 = st;
                    let __th_2 = xa_be_a64_load_op_fpr(op, 30, loc_map, vmap, fr, data_map, __th_1);
                    xa_be_a64_emit_store_off(wk, 30, 28, off, 17, __th_2)
                }
            };
            xa_be_a64_store_extra_call_args_loop(tail(extras), (if (fid >= 0) { last_c } else { None }), loc_map, vmap, fr, data_map, st1)
        } else if (al_eq(tag, sym("imm-i")) && (xa_air_v_op_arg1(op) == 0)) {
            xa_be_a64_store_extra_call_args_loop(tail(extras), last_c, loc_map, vmap, fr, data_map, xa_be_a64_emit_store_off(sym("x"), 31, 28, off, 17, st))
        } else if al_eq(tag, sym("imm-i")) {
            let iv = xa_air_v_op_arg1(op);
            let __th_1 = (if (last_c == iv) { st } else { xa_be_a64_load_const_reg(op, 16, None, data_map, st) });
            let __th_2 = xa_be_a64_emit_store_off(sym("x"), 16, 28, off, 17, __th_1);
            xa_be_a64_store_extra_call_args_loop(tail(extras), iv, loc_map, vmap, fr, data_map, __th_2)
        } else if al_eq(tag, sym("var")) {
            let xl = xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr);
            let gid = if (pairp(xl) && al_eq(head(xl), sym("gpr")) && (!(tail(xl) == 16)) && (!(tail(xl) == 17))) {
                tail(xl)
            } else {
                -1
            };
            let st1 = if (gid >= 0) {
                xa_be_a64_emit_store_off(sym("x"), gid, 28, off, 17, st)
            } else {
                {
                    let __th_1 = st;
                    let __th_2 = xa_be_a64_load_gpr(xl, 16, __th_1);
                    xa_be_a64_emit_store_off(sym("x"), 16, 28, off, 17, __th_2)
                }
            };
            xa_be_a64_store_extra_call_args_loop(tail(extras), (if (gid >= 0) { last_c } else { None }), loc_map, vmap, fr, data_map, st1)
        } else {
            let st1 = {
                let __th_1 = st;
                let __th_2 = xa_be_a64_load_op_gpr(op, 16, loc_map, vmap, fr, None, data_map, __th_1);
                xa_be_a64_emit_store_off(sym("x"), 16, 28, off, 17, __th_2)
            };
            xa_be_a64_store_extra_call_args_loop(tail(extras), None, loc_map, vmap, fr, data_map, st1)
        }
    }
}

/// Spill overflow call arguments into `[x28 + 512..]` and store the qword count in `[x28 + 200]`.
pub fn xa_be_a64_store_extra_call_args(extras: Val, n_qwords: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if extras.is_none() {
        st
    } else {
        let __th_1 = st;
        let __th_2 = xa_be_a64_store_extra_call_args_loop(extras, None, loc_map, vmap, fr, data_map, __th_1);
        let __th_3 = xa_be_a64_emit_imm64(16, n_qwords, __th_2);
        xa_be_a64_emit(vec![sym("str-x"), 16, 28, 200], __th_3)
    }
}

/// Load immediate GPR and FPR call arguments after register-to-register parcopies finish.
pub fn xa_be_a64_load_imm_call_args(imm_regs: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if imm_regs.is_none() {
        st
    } else {
        let it = head(imm_regs);
        let rname = head(it);
        let op = tail(it);
        let gid = xa_be_a64_gpr_id(rname);
        if (gid >= 0) {
            xa_be_a64_load_imm_call_args(tail(imm_regs), loc_map, vmap, fr, data_map, xa_be_a64_load_const_reg(op, gid, None, data_map, st))
        } else {
            let fid = xa_be_a64_fpr_id(rname);
            xa_be_a64_load_imm_call_args(tail(imm_regs), loc_map, vmap, fr, data_map, xa_be_a64_load_op_fpr(op, fid, loc_map, vmap, fr, data_map, st))
        }
    }
}

/// Prepare arguments for a fixed-arity direct call: overflow args to `[x28 + 512..]`,
/// cycle-free parcopy into `x0..x7` / `d0..d7`, then immediate loads.
pub fn xa_be_a64_emit_fixed_args_setup(args: Val, extra_pairs: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let sp = xa_be_a64_split_call_args(args, 0, 0, 0, vmap, valtbl, loc_map, None, None, None);
    let reg_pairs = xa_append_fast(nth(0, sp), extra_pairs);
    let imm_regs = nth(1, sp);
    let extras = nth(2, sp);
    let n_qwords = nth(3, sp);
    let st1 = xa_be_a64_store_extra_call_args(extras, n_qwords, loc_map, vmap, fr, data_map, st);
    let movs = xa_be_a64_resolve_parcopy_fast(reg_pairs);
    if (pairp(movs) && al_eq(head(movs), sym("err"))) {
        panic!("{}", concat("A64 call parcopy error: ", nth(1, movs)));
    } else {
        let __th_1 = st1;
        let __th_2 = xa_be_a64_emit_parcopy_movs(movs, fr, __th_1);
        xa_be_a64_load_imm_call_args(imm_regs, loc_map, vmap, fr, data_map, __th_2)
    }
}

/// MV Return / Receive (MV_REG_COUNT = 8 -> x0..x7; overflow 8+ in [x28 + 232..])
/// Map multi-value return index 0..7 to its AAPCS64 return GPR (`"x0"`..`"x7"`).
pub fn xa_be_a64_mv_reg_for_idx(i: Val) -> Val {
    match i {
        0 => {
            "x0"
        }
        1 => {
            "x1"
        }
        2 => {
            "x2"
        }
        3 => {
            "x3"
        }
        4 => {
            "x4"
        }
        5 => {
            "x5"
        }
        6 => {
            "x6"
        }
        7 => {
            "x7"
        }
        _ => {
            None
        }
    }
}

/// Fill live secondary multi-value destinations with tagged nil when the callee returned a single value.
pub fn xa_be_a64_emit_recv_fill_nil_xlocs(xlocs: Val, lives: Val, st: Val) -> Val {
    if (xlocs.is_none() || lives.is_none()) {
        st
    } else {
        xa_be_a64_emit_recv_fill_nil_xlocs(tail(xlocs), tail(lives), if al_truthy(&(head(lives))) {
            xa_be_a64_store_const_xloc(head(xlocs), vec![sym("imm-nil")], None, None, st)
        } else {
            st
        })
    }
}

/// Build parcopy pairs moving secondary return values (`x1..x7`) into live destination locations.
pub fn xa_be_a64_mv_build_parcopy_1to7(raw_locs: Val, lives: Val, idx: Val, acc: Val) -> Val {
    if (raw_locs.is_none() || lives.is_none() || (idx >= 8)) {
        reverse(acc)
    } else if al_truthy(&(head(lives))) {
        xa_be_a64_mv_build_parcopy_1to7(tail(raw_locs), tail(lives), al_wrap((idx + 1)), cons(cons(head(raw_locs), xa_be_a64_mv_reg_for_idx(idx)), acc))
    } else {
        xa_be_a64_mv_build_parcopy_1to7(tail(raw_locs), tail(lives), al_wrap((idx + 1)), acc)
    }
}

/// Check whether any live flag in `lives` is truthy within the first `cnt` entries.
pub fn xa_be_a64_any_live_in_n_p(lives: Val, cnt: Val) -> Val {
    if (lives.is_none() || (cnt <= 0)) {
        None
    } else if al_truthy(&(head(lives))) {
        true
    } else {
        xa_be_a64_any_live_in_n_p(tail(lives), al_wrap((cnt - 1)))
    }
}

/// Clamp live secondary return registers (`x1..x{max-reg}`) to tagged nil (`x16 = 7`) using `csel` against `mv-count`.
pub fn xa_be_a64_clamp_mv_regs_loop(idx: Val, max_reg: Val, lives: Val, st: Val) -> Val {
    if ((idx > max_reg) || lives.is_none()) {
        st
    } else {
        xa_be_a64_clamp_mv_regs_loop(al_wrap((idx + 1)), max_reg, tail(lives), if al_truthy(&(head(lives))) {
            {
                let __th_1 = st;
                let __th_2 = xa_be_a64_emit(vec![sym("cmp-i"), 17, idx], __th_1);
                xa_be_a64_emit(vec![sym("csel"), idx, idx, 16, "gt"], __th_2)
            }
        } else {
            st
        })
    }
}

/// Bounds-check multi-value return index >=8 against the 4-qword thread-context mv-roots area (TC 232..263).
pub fn xa_be_a64_mv_off_ok_p(idx: Val) -> Val {
    (al_wrap((232 + al_wrap((8 * al_wrap((idx - 8)))))) < 264)
}

/// Verify FP/SIMD return count fits within `d0..d7` (max 8 registers).
pub fn xa_be_a64_fp_ret_count_ok_p(n: Val) -> Val {
    (n <= 8)
}

/// Receive multi-value return slots 8..11 from `[x28 + 232..256]`, clamping missing values to nil via `mv-count`.
pub fn xa_be_a64_emit_recv_mv_extra_8plus(xlocs: Val, lives: Val, idx: Val, fr: Val, st: Val) -> Val {
    if (xlocs.is_none() || lives.is_none()) {
        st
    } else if (!al_truthy(&(xa_be_a64_mv_off_ok_p(idx)))) {
        panic!("{}", concat("A64 MV recv overflow: mv-roots max 4 qwords (TC 232..263), got idx ", idx.to_string()));
    } else if (!al_truthy(&(head(lives)))) {
        xa_be_a64_emit_recv_mv_extra_8plus(tail(xlocs), tail(lives), al_wrap((idx + 1)), fr, st)
    } else {
        let xloc = head(xlocs);
        let tmp1 = xa_be_a64_fr_tmp1(fr);
        let tc_off = al_wrap((232 + al_wrap((8 * al_wrap((idx - 8))))));
        let lnil_r = xa_be_a64_new_lbl(".Lmv8n_", st);
        let lnil = head(lnil_r);
        let ldone_r = xa_be_a64_new_lbl(".Lmv8d_", tail(lnil_r));
        let ldone = head(ldone_r);
        let st1 = {
            let __th_1 = tail(ldone_r);
            let __th_2 = xa_be_a64_emit_load_off(sym("x"), 16, 29, tmp1, 17, __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("cmp-i"), 16, idx], __th_2);
            xa_be_a64_emit(vec![sym("bcond"), "le", lnil], __th_3)
        };
        let st2 = if al_eq(head(xloc), sym("gpr")) {
            xa_be_a64_emit_load_off(sym("x"), tail(xloc), 28, tc_off, 17, st1)
        } else {
            {
                let __th_1 = st1;
                let __th_2 = xa_be_a64_emit_load_off(sym("x"), 16, 28, tc_off, 17, __th_1);
                xa_be_a64_store_gpr(xloc, 16, __th_2)
            }
        };
        let st3 = {
            let __th_1 = st2;
            let __th_2 = xa_be_a64_emit(vec![sym("b"), ldone], __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("lbl"), lnil], __th_2);
            let __th_4 = xa_be_a64_store_const_xloc(xloc, vec![sym("imm-nil")], None, None, __th_3);
            xa_be_a64_emit(vec![sym("lbl"), ldone], __th_4)
        };
        xa_be_a64_emit_recv_mv_extra_8plus(tail(xlocs), tail(lives), al_wrap((idx + 1)), fr, st3)
    }
}

/// Skip the first `n` elements of a list (used to slice return destinations 8+).
pub fn xa_be_a64_drop_first_n(xs: Val, n: Val) -> Val {
    if (xs.is_none() || (n <= 0)) {
        xs
    } else {
        xa_be_a64_drop_first_n(tail(xs), al_wrap((n - 1)))
    }
}

/// Return true when `dsts` has any used GPR destination beyond the first GPR return lane (requiring full MV receive).
pub fn xa_be_a64_dsts_need_mv_p(dsts: Val, use_cnt_m: Val, seen_g0: Val) -> Val {
    if dsts.is_none() {
        None
    } else {
        let d = head(dsts);
        let rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(xa_air_v_dst_type(d)));
        if (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd"))) {
            xa_be_a64_dsts_need_mv_p(tail(dsts), use_cnt_m, seen_g0)
        } else if (!al_truthy(&(seen_g0))) {
            xa_be_a64_dsts_need_mv_p(tail(dsts), use_cnt_m, true)
        } else if (use_cnt_m.is_none() || al_truthy(&(xa_be_a64_use_cnt_has(use_cnt_m, xa_air_v_dst_name(d))))) {
            true
        } else {
            xa_be_a64_dsts_need_mv_p(tail(dsts), use_cnt_m, true)
        }
    }
}

/// Clamp live secondary return registers (`x1..x{max-reg}`) to tagged nil (`x16 = 7`) using a monotonic
/// `ccmp-i`/`csel` cascade: the first live lane tests `eq` (`mv_marker == x29`), and each later lane chains `gt`.
// local
fn xa_be_a64_clamp_mv_ccmp_loop(idx: Val, max_reg: Val, lives: Val, cc: Val, st: Val) -> Val {
    if ((idx > max_reg) || lives.is_none()) {
        st
    } else if al_truthy(&(head(lives))) {
        xa_be_a64_clamp_mv_ccmp_loop(al_wrap((idx + 1)), max_reg, tail(lives), "gt", {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit(vec![sym("ccmp-i"), 17, idx, 4, cc], __th_1);
            xa_be_a64_emit(vec![sym("csel"), idx, idx, 16, "gt"], __th_2)
        })
    } else {
        xa_be_a64_clamp_mv_ccmp_loop(al_wrap((idx + 1)), max_reg, tail(lives), cc, st)
    }
}

/// Cycle-free multi-value GPR receiver shared by calls and catch handlers: checks `[x28+224] == x29`,
/// nil-clamps only live `x1..x{min(n-1,7)}` branchlessly via `ldp`+`ccmp-i`+`csel` (for `n <= 8`), runs unified
/// `x0..x7` parcopy (zero tmp0 spill), loads 8..11 if present, and clears marker.
/// When no lane beyond lane 0 is live and n <= 12 (so >12 lanes still hit the overflow error), emits only the lane-0 store + marker clear.
pub fn xa_be_a64_emit_mv_gpr_recv_core(ra_locs: Val, xlocs: Val, live_flags: Val, fr: Val, skip_clear_marker_p: Val, st: Val) -> Val {
    let n = xa_list_len(xlocs);
    let xloc0 = head(xlocs);
    let live0 = head(live_flags);
    let max_reg = (if (n > 8) { 7 } else { al_wrap((n - 1)) });
    let rest8 = xa_be_a64_drop_first_n(xlocs, 8);
    let rest8_l = xa_be_a64_drop_first_n(live_flags, 8);
    let need_8plus = (if (xa_list_len(rest8) > 4) { true } else { xa_be_a64_any_live_in_n_p(rest8_l, 4) });
    let need_clamp = xa_be_a64_any_live_in_n_p(tail(live_flags), max_reg);
    if ((!al_truthy(&(need_clamp))) && (!al_truthy(&(need_8plus)))) {
        let st1 = (if al_truthy(&(live0)) { xa_be_a64_store_gpr(xloc0, 0, st) } else { st });
        if al_truthy(&(skip_clear_marker_p)) {
            st1
        } else {
            xa_be_a64_emit(vec![sym("str-x"), 31, 28, 224], st1)
        }
    } else if (!al_truthy(&(need_8plus))) {
        let pairs07 = xa_be_a64_mv_build_parcopy_1to7(ra_locs, live_flags, 0, None);
        let movs07 = xa_be_a64_resolve_parcopy_fast(pairs07);
        let st1 = {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit(vec![sym("ldp-off"), 17, 16, 28, 27], __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("cmp-r"), 16, 29], __th_2);
            let __th_4 = xa_be_a64_emit(vec![sym("movz"), 16, 7, 0], __th_3);
            xa_be_a64_clamp_mv_ccmp_loop(1, max_reg, tail(live_flags), "eq", __th_4)
        };
        let st2 = if (pairp(movs07) && al_eq(head(movs07), sym("err"))) {
            panic!("{}", concat("A64 MV recv parcopy error: ", nth(1, movs07)))
        } else {
            xa_be_a64_emit_parcopy_movs(movs07, fr, st1)
        };
        if al_truthy(&(skip_clear_marker_p)) {
            st2
        } else {
            xa_be_a64_emit(vec![sym("str-x"), 31, 28, 224], st2)
        }
    } else {
        let lsng_r = xa_be_a64_new_lbl(".Lmvsng_", st);
        let lsng = head(lsng_r);
        let ldone_r = xa_be_a64_new_lbl(".Lmvdon_", tail(lsng_r));
        let ldone = head(ldone_r);
        let tmp1 = xa_be_a64_fr_tmp1(fr);
        let pairs07 = xa_be_a64_mv_build_parcopy_1to7(ra_locs, live_flags, 0, None);
        let movs07 = xa_be_a64_resolve_parcopy_fast(pairs07);
        let st1a = {
            let __th_1 = tail(ldone_r);
            let __th_2 = xa_be_a64_emit(vec![sym("ldr-x"), 16, 28, 224], __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("cmp-r"), 16, 29], __th_2);
            xa_be_a64_emit(vec![sym("bcond"), "ne", lsng], __th_3)
        };
        let st1b = xa_be_a64_emit(vec![sym("ldr-x"), 17, 28, 216], st1a);
        let st1c = xa_be_a64_emit_store_off(sym("x"), 17, 29, tmp1, 17, st1b);
        let st1 = if al_truthy(&(need_clamp)) {
            {
                let __th_1 = st1c;
                let __th_2 = xa_be_a64_emit(vec![sym("movz"), 16, 7, 0], __th_1);
                xa_be_a64_clamp_mv_regs_loop(1, max_reg, tail(live_flags), __th_2)
            }
        } else {
            st1c
        };
        let st2 = if (pairp(movs07) && al_eq(head(movs07), sym("err"))) {
            panic!("{}", concat("A64 MV recv parcopy error: ", nth(1, movs07)))
        } else {
            xa_be_a64_emit_parcopy_movs(movs07, fr, st1)
        };
        let st3 = xa_be_a64_emit_recv_mv_extra_8plus(rest8, rest8_l, 8, fr, st2);
        let st5 = {
            let __th_1 = st3;
            let __th_2 = xa_be_a64_emit(vec![sym("b"), ldone], __th_1);
            xa_be_a64_emit(vec![sym("lbl"), lsng], __th_2)
        };
        let st6 = (if al_truthy(&(live0)) { xa_be_a64_store_gpr(xloc0, 0, st5) } else { st5 });
        let st7 = {
            let __th_1 = st6;
            let __th_2 = xa_be_a64_emit_recv_fill_nil_xlocs(tail(xlocs), tail(live_flags), __th_1);
            xa_be_a64_emit(vec![sym("lbl"), ldone], __th_2)
        };
        if al_truthy(&(skip_clear_marker_p)) {
            st7
        } else {
            xa_be_a64_emit(vec![sym("str-x"), 31, 28, 224], st7)
        }
    }
}

/// Check whether a named vreg is live according to RA intervals.
pub fn xa_be_a64_vname_live_p(vname: Val, vmap: Val, live_m: Val) -> Val {
    let vid = xa_air_ra_vmap_get(vmap, vname);
    ((!vid.is_none()) && live_m.contains_key(vid))
}

/// Partition call return destinations into GPR return lanes and `d0..d7` FP/SIMD parcopy pairs,
/// marking zero-use destinations dead when `use-cnt-m` is supplied.
pub fn xa_be_a64_split_recv_dsts_ex(dsts: Val, loc_map: Val, vmap: Val, fr: Val, use_cnt_m: Val, fidx: Val, gpr_ra: Val, gpr_xl: Val, gpr_live: Val, fp_pairs: Val) -> Val {
    if dsts.is_none() {
        vec![reverse(gpr_ra), reverse(gpr_xl), reverse(gpr_live), reverse(fp_pairs)]
    } else {
        let d = head(dsts);
        let dname = xa_air_v_dst_name(d);
        let dty = xa_air_v_dst_type(d);
        let rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(dty));
        let fp_or_simd = (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")));
        let vid = xa_air_ra_vmap_get(vmap, dname);
        let live_p = if xa_be_a64_fr_live_m(fr).contains_key(vid) {
            (if use_cnt_m.is_none() { true } else { xa_be_a64_use_cnt_has(use_cnt_m, dname) })
        } else {
            None
        };
        let loc0 = xa_be_a64_ra_loc(loc_map, vid);
        let loc = if (al_eq(rk, sym("simd")) && al_truthy(&(xa_air_ra_raw_slot_p(loc0)))) {
            vec![sym("simd-slot"), nth(1, loc0)]
        } else {
            loc0
        };
        let tfp = vec!["d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"];
        if al_truthy(&(fp_or_simd)) {
            if (!(al_truthy(&(xa_be_a64_fp_ret_count_ok_p(al_wrap((fidx + 1))))))) {
                panic!("{}", concat("A64 recv FP overflow: max 8 FP/SIMD return regs, got idx ", fidx.to_string()));
            } else {
                let np = (if al_truthy(&(live_p)) { cons(cons(loc, nth(fidx, tfp)), fp_pairs) } else { fp_pairs });
                xa_be_a64_split_recv_dsts_ex(tail(dsts), loc_map, vmap, fr, use_cnt_m, al_wrap((fidx + 1)), gpr_ra, gpr_xl, gpr_live, np)
            }
        } else {
            xa_be_a64_split_recv_dsts_ex(tail(dsts), loc_map, vmap, fr, use_cnt_m, fidx, cons(loc, gpr_ra), cons(xa_be_a64_resolve_loc(loc, fr), gpr_xl), cons(live_p, gpr_live), fp_pairs)
        }
    }
}

/// Partition call return destinations into GPR return lanes and `d0..d7` FP/SIMD parcopy pairs.
pub fn xa_be_a64_split_recv_dsts(dsts: Val, loc_map: Val, vmap: Val, fr: Val, fidx: Val, gpr_ra: Val, gpr_xl: Val, gpr_live: Val, fp_pairs: Val) -> Val {
    xa_be_a64_split_recv_dsts_ex(dsts, loc_map, vmap, fr, None, fidx, gpr_ra, gpr_xl, gpr_live, fp_pairs)
}

/// `l.fmin` / `l.fmax` (exact `(a < b) ? a : b` / `(a > b) ? a : b`, the select xa-air-opt-l-fminmax-fn fuses) as
/// `fcmp a, b` + `fcsel d, a, b, mi|gt`: an unordered compare sets NZCV to 0011, so `mi` (N) is the ordered less-than
/// and `gt` (Z=0 and N=V) the ordered greater-than, each picking `b` on NaN and on equal (signed-zero) operands
/// exactly as x86-64 minsd/maxsd. Operands outside an FPR use the d30/d31 scratch pair.
pub fn xa_be_a64_emit_fminmax(opstr: Val, dst_xloc: Val, op_a: Val, op_b: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let dx = xa_be_a64_op_fpr_id(dst_xloc);
    let ax = xa_be_a64_op_fpr_reg(op_a, loc_map, vmap, fr);
    let bx = xa_be_a64_op_fpr_reg(op_b, loc_map, vmap, fr);
    let r_d = (if (dx >= 0) { dx } else { 30 });
    let ra = (if (ax >= 0) { ax } else { 30 });
    let rb = (if (bx >= 0) { bx } else { 31 });
    let s0 = if (ax >= 0) {
        st
    } else {
        xa_be_a64_load_op_fpr_typed(op_a, "f64", ra, loc_map, vmap, fr, data_map, st)
    };
    let s1 = if (bx >= 0) {
        s0
    } else {
        xa_be_a64_load_op_fpr_typed(op_b, "f64", rb, loc_map, vmap, fr, data_map, s0)
    };
    let __th_1 = s1;
    let __th_2 = xa_be_a64_emit(vec![sym("fcmp-d"), ra, rb], __th_1);
    let __th_3 = xa_be_a64_emit(
        vec![sym("fcsel-d"), r_d, ra, rb, (if (opstr == "l.fmin") { "mi" } else { "gt" })],
        __th_2
    );
    xa_be_a64_store_fpr(dst_xloc, r_d, fr, __th_3)
}

/// Lower single- or multi-value call return reception across FPR and GPR/TC lanes, skipping unused MV lanes.
pub fn xa_be_a64_emit_recv_results_ex(dsts: Val, loc_map: Val, vmap: Val, fr: Val, use_cnt_m: Val, st: Val) -> Val {
    if dsts.is_none() {
        st
    } else {
        let sp = xa_be_a64_split_recv_dsts_ex(dsts, loc_map, vmap, fr, use_cnt_m, 0, None, None, None, None);
        let gpr_ra = nth(0, sp);
        let gpr_xl = nth(1, sp);
        let gpr_live = nth(2, sp);
        let fp_pairs = nth(3, sp);
        let fp_movs = xa_be_a64_resolve_parcopy_fast(fp_pairs);
        let st1 = if (pairp(fp_movs) && al_eq(head(fp_movs), sym("err"))) {
            panic!("{}", concat("A64 recv FP parcopy error: ", nth(1, fp_movs)))
        } else {
            xa_be_a64_emit_parcopy_movs(fp_movs, fr, st)
        };
        let ng = xa_list_len(gpr_xl);
        if (ng == 0) {
            st1
        } else if (ng == 1) {
            if al_truthy(&(head(gpr_live))) {
                xa_be_a64_store_gpr(head(gpr_xl), 0, st1)
            } else {
                st1
            }
        } else {
            xa_be_a64_emit_mv_gpr_recv_core(gpr_ra, gpr_xl, gpr_live, fr, None, st1)
        }
    }
}

/// Lower single- or multi-value call return reception across both FPR and GPR/TC return lanes.
pub fn xa_be_a64_emit_recv_results(dsts: Val, loc_map: Val, vmap: Val, fr: Val, st: Val) -> Val {
    xa_be_a64_emit_recv_results_ex(dsts, loc_map, vmap, fr, None, st)
}

/// Compute the base pointer to GC-staged argv slots (or 0 when `argc == 0`) into `reg`.
pub fn xa_be_a64_emit_argv_ptr(reg: Val, argc: Val, fr: Val, st: Val) -> Val {
    if (argc == 0) {
        xa_be_a64_emit(vec![sym("movz"), reg, 0, 0], st)
    } else {
        xa_be_a64_emit_add_off(reg, 29, xa_be_a64_stage_argv_off(fr, argc), 17, st)
    }
}

/// Check whether all closure-call arguments are GPR/val (eligible for the inline direct `blr` fast path).
pub fn xa_be_a64_args_all_gpr_p(args: Val, valtbl: Val) -> Val {
    if args.is_none() {
        true
    } else {
        let oty = xa_air_v_op_type(head(args), valtbl);
        let rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep((if oty.is_none() { "val" } else { oty })));
        if (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd"))) {
            None
        } else {
            xa_be_a64_args_all_gpr_p(tail(args), valtbl)
        }
    }
}

/// Stage already-materialized AAPCS64 argument registers `x0..x(argc-1)` into GC staging slots for the `call.clo` slow path.
// local
fn xa_be_a64_stage_argv_regs_loop(j: Val, argc: Val, fr: Val, st: Val) -> Val {
    if (j >= argc) {
        st
    } else {
        let off = xa_be_a64_gc_slot_off(al_wrap((xa_be_a64_fr_stage_start(fr) + al_wrap((al_wrap((argc - 1)) - j)))));
        xa_be_a64_stage_argv_regs_loop(al_wrap((j + 1)), argc, fr, xa_be_a64_emit_store_off(sym("x"), j, 29, off, 17, st))
    }
}

/// Lower `call.clo` / `h.mv.call`: inline tag-4 + arity check with direct `blr` for <=8 GPR args,
/// falling back to GC-staged argv + `rt_call_clo` for variadic, mismatched, or multi-value calls.
pub fn xa_be_a64_emit_call_clo_ex(dsts: Val, args: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, data_map: Val, use_cnt_m: Val, st: Val) -> Val {
    let op_clo = head(args);
    let cargs = tail(args);
    let argc = xa_list_len(cargs);
    if ((argc <= 8) &&
        (xa_list_len(dsts) <= 1) &&
        al_truthy(&(xa_be_a64_args_all_gpr_p(cargs, valtbl)))) {
        let lslow_r = xa_be_a64_new_lbl(".Lccslw_", st);
        let lslow = head(lslow_r);
        let ldone_r = xa_be_a64_new_lbl(".Lccdn_", tail(lslow_r));
        let ldone = head(ldone_r);
        let st0 = tail(ldone_r);
        let clo_pair = if al_eq(xa_air_v_op_tag(op_clo), sym("var")) {
            vec![cons("x9", xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op_clo))))]
        } else {
            None
        };
        let st1 = xa_be_a64_emit_fixed_args_setup(cargs, clo_pair, valtbl, loc_map, vmap, fr, data_map, st0);
        let st2 = if al_eq(xa_air_v_op_tag(op_clo), sym("var")) {
            st1
        } else {
            xa_be_a64_load_op_gpr(op_clo, 9, loc_map, vmap, fr, None, data_map, st1)
        };
        let st3a = {
            let __th_1 = st2;
            let __th_2 = xa_be_a64_emit(vec![sym("and-bm"), 17, 9, 0, 2], __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("cmp-i"), 17, 4], __th_2);
            let __th_4 = xa_be_a64_emit(vec![sym("bcond"), "ne", lslow], __th_3);
            xa_be_a64_emit(vec![sym("ldur-x"), 17, 9, 12], __th_4)
        };
        let st3 = if (argc == 0) {
            xa_be_a64_emit(vec![sym("cbnz"), 17, lslow], st3a)
        } else {
            {
                let __th_1 = st3a;
                let __th_2 = xa_be_a64_emit(vec![sym("cmp-i"), 17, argc], __th_1);
                xa_be_a64_emit(vec![sym("bcond"), "ne", lslow], __th_2)
            }
        };
        let st4 = {
            let __th_1 = st3;
            let __th_2 = xa_be_a64_emit(vec![sym("ldur-x"), 16, 9, 4], __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("blr"), 16], __th_2);
            xa_be_a64_emit(vec![sym("lbl"), ldone], __th_3)
        };
        let st5a = xa_be_a64_stage_argv_regs_loop(0, argc, fr, vec![cons(vec![sym("lbl"), lslow], nth(1, st4)), nth(0, st4), nth(2, st4)]);
        let st5b = {
            let __th_1 = st5a;
            let __th_2 = xa_be_a64_emit(vec![sym("mov-rr"), 0, 9], __th_1);
            let __th_3 = xa_be_a64_emit_imm64(1, argc, __th_2);
            let __th_4 = xa_be_a64_emit_argv_ptr(2, argc, fr, __th_3);
            let __th_5 = xa_be_a64_emit(vec![sym("bl"), "rt_call_clo"], __th_4);
            let __th_6 = xa_be_a64_scrub_stage_slots(argc, fr, __th_5);
            xa_be_a64_emit(vec![sym("b"), ldone], __th_6)
        };
        let st5 = vec![nth(1, st5b), nth(0, st5b), nth(2, st5b)];
        xa_be_a64_emit_recv_results_ex(dsts, loc_map, vmap, fr, use_cnt_m, st5)
    } else {
        let st0 = if al_truthy(&(xa_be_a64_dsts_need_mv_p(dsts, use_cnt_m, None))) {
            xa_be_a64_emit(vec![sym("str-x"), 31, 28, 224], st)
        } else {
            st
        };
        let st1 = xa_be_a64_stage_argv_loop(cargs, 0, argc, fr, loc_map, vmap, data_map, st0);
        let st2 = xa_be_a64_load_op_gpr(op_clo, 0, loc_map, vmap, fr, None, data_map, st1);
        let __th_1 = {
            let __th_1 = st2;
            let __th_2 = xa_be_a64_emit_imm64(1, argc, __th_1);
            let __th_3 = xa_be_a64_emit_argv_ptr(2, argc, fr, __th_2);
            xa_be_a64_emit(vec![sym("bl"), "rt_call_clo"], __th_3)
        };
        let __th_2 = xa_be_a64_scrub_stage_slots(argc, fr, __th_1);
        xa_be_a64_emit_recv_results_ex(dsts, loc_map, vmap, fr, use_cnt_m, __th_2)
    }
}

/// Lower `call.clo` / `h.mv.call` using conservative full-MV reception when use counts are absent.
pub fn xa_be_a64_emit_call_clo(dsts: Val, args: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, data_map: Val, st: Val) -> Val {
    xa_be_a64_emit_call_clo_ex(dsts, args, loc_map, vmap, fr, valtbl, data_map, None, st)
}

/// Lower `call.rt` via GC-staged `(argc, argv)` for variadic runtime entries or fixed AAPCS64 register setup.
pub fn xa_be_a64_emit_call_rt_ex(dsts: Val, args: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, data_map: Val, use_cnt_m: Val, st: Val) -> Val {
    let rt_name = xa_air_v_callee_name(args);
    let cargs = tail(args);
    let var_p = xa_be_a64_rt_variadic_p(rt_name);
    let st0 = if al_truthy(&(xa_be_a64_dsts_need_mv_p(dsts, use_cnt_m, None))) {
        xa_be_a64_emit(vec![sym("str-x"), 31, 28, 224], st)
    } else {
        st
    };
    if al_truthy(&(var_p)) {
        let argc = xa_list_len(cargs);
        let st1 = xa_be_a64_stage_argv_loop(cargs, 0, argc, fr, loc_map, vmap, data_map, st0);
        let __th_1 = {
            let __th_1 = st1;
            let __th_2 = xa_be_a64_emit_imm64(0, argc, __th_1);
            let __th_3 = xa_be_a64_emit_argv_ptr(1, argc, fr, __th_2);
            xa_be_a64_emit(vec![sym("bl"), rt_name], __th_3)
        };
        let __th_2 = xa_be_a64_scrub_stage_slots(argc, fr, __th_1);
        xa_be_a64_emit_recv_results_ex(dsts, loc_map, vmap, fr, use_cnt_m, __th_2)
    } else {
        let st1 = {
            let __th_1 = st0;
            let __th_2 = xa_be_a64_emit_fixed_args_setup(cargs, None, valtbl, loc_map, vmap, fr, data_map, __th_1);
            xa_be_a64_emit(vec![sym("bl"), rt_name], __th_2)
        };
        xa_be_a64_emit_recv_results_ex(dsts, loc_map, vmap, fr, use_cnt_m, st1)
    }
}

/// Lower `call.rt` using conservative full-MV reception when use counts are absent.
pub fn xa_be_a64_emit_call_rt(dsts: Val, args: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, data_map: Val, st: Val) -> Val {
    xa_be_a64_emit_call_rt_ex(dsts, args, loc_map, vmap, fr, valtbl, data_map, None, st)
}

/// Stage the arguments of a direct `call` / `call.u` instruction `ins` (operands `args`, callee first) into
/// `x0..x7` / `d0..d7` (+ Tier-1 `d16..d23` / Tier-2 `[sp + 8*j]` when `ins` carries `(attr abi ...)`).
pub fn xa_be_a64_call_stage_args(ins: Val, args: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let lay = xa_air_int_call_layout(ins, xa_air_ra_target_a64());
    if lay.is_none() {
        xa_be_a64_emit_fixed_args_setup(tail(args), None, valtbl, loc_map, vmap, fr, data_map, st)
    } else {
        xa_be_a64_emit_abi_args_setup(lay, tail(args), None, valtbl, loc_map, vmap, fr, data_map, None, st)
    }
}

/// Receive the results `dsts` of a direct call instruction `ins` from their ABI registers (direct parcopy for `raw-mv`).
pub fn xa_be_a64_call_recv(ins: Val, dsts: Val, loc_map: Val, vmap: Val, fr: Val, use_cnt_m: Val, st: Val) -> Val {
    if al_truthy(&(xa_air_int_call_raw_mv_p(ins))) {
        xa_be_a64_emit_recv_raw_mv(dsts, loc_map, vmap, fr, use_cnt_m, st)
    } else {
        xa_be_a64_emit_recv_results_ex(dsts, loc_map, vmap, fr, use_cnt_m, st)
    }
}

/// Maximum Tier-2 outgoing slot count across all instructions of block `insts` from `i` to `n`.
pub fn xa_be_a64_tier2_max_insts(insts: Val, i: Val, n: Val, tgt: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let m = if ((op == "call") || (op == "call.u")) {
            xa_air_int_tier2_count(xa_air_int_call_layout(ins, tgt))
        } else {
            0
        };
        xa_be_a64_tier2_max_insts(insts, al_wrap((i + 1)), n, tgt, (if (m > acc) { m } else { acc }))
    }
}

/// Maximum Tier-2 outgoing slot count across all blocks of `blks` from `b` to `nb`.
pub fn xa_be_a64_tier2_max_blks(blks: Val, b: Val, nb: Val, tgt: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blks, b));
        let acc1 = xa_be_a64_tier2_max_insts(insts, 0, insts.len(), tgt, acc);
        xa_be_a64_tier2_max_blks(blks, al_wrap((b + 1)), nb, tgt, acc1)
    }
}

/// Bytes of the outgoing Tier-2 argument area reserved at the bottom of the frame of AIR function `x`: the 16-byte
/// rounded maximum over its Tier-2 call sites, stored in the frame record (`fr-tier2-out-bytes`).
pub fn xa_be_a64_tier2_out_bytes(x: Val) -> Val {
    if (!(pairp(x) && al_eq(head(x), sym("air-fn")))) {
        0
    } else {
        let blks = xa_air_fn_blocks(x);
        xa_air_int_tier2_bytes(xa_be_a64_tier2_max_blks(blks, 0, blks.len(), xa_air_ra_target_a64(), 0))
    }
}

/// True when AArch64 MIR list `xs` loads any incoming Tier-2 parameter from `[x29 + disp]` (`disp >= 16`).
pub fn xa_be_a64_ir_has_tier2_in_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { None });
        if ((al_eq(op, sym("ldr-d")) || al_eq(op, sym("ldr-x"))) &&
            pairp(tail(tail(tail(ins)))) &&
            (nth(2, ins) == 29) &&
            (nth(3, ins) >= 16)) {
            true
        } else if ((al_eq(op, sym("ldp-d-off")) || al_eq(op, sym("ldp-off"))) &&
            pairp(tail(tail(tail(tail(ins))))) &&
            (nth(3, ins) == 29) &&
            (nth(4, ins) >= 2)) {
            true
        } else {
            xa_be_a64_ir_has_tier2_in_p(tail(xs))
        }
    }
}

/// True when `x` (an AIR function or its MIR list) has incoming Tier-2 parameters and so must stay framed.
pub fn xa_be_a64_tier2_in_p(x: Val) -> Val {
    if (pairp(x) && al_eq(head(x), sym("air-fn"))) {
        (xa_air_int_tier2_count(xa_air_int_fn_layout(x, xa_air_ra_target_a64())) > 0)
    } else if pairp(x) {
        xa_be_a64_ir_has_tier2_in_p(x)
    } else {
        None
    }
}

/// Split AArch64 entry parameters under a `raw-f64-v2` layout `lay` into `(reg-pairs extras has-extra-p t2-loads)`.
pub fn xa_be_a64_entry_split_v2(params: Val, pos: Val, lay: Val, loc_map: Val, vmap: Val, live_m: Val, target: Val, reg_pairs: Val, extras: Val, t2_loads: Val, has_ex: Val) -> Val {
    if params.is_none() {
        vec![reverse(reg_pairs), reverse(extras), has_ex, reverse(t2_loads)]
    } else {
        let p = head(params);
        let pname = xa_air_v_param_name(p);
        let vid0 = xa_air_ra_vmap_get(vmap, pname);
        let vid = (if vid0.is_none() { -1 } else { vid0 });
        let live_p = ((vid >= 0) && live_m.contains_key(vid));
        let loc = (if al_truthy(&(live_p)) { xa_be_a64_ra_loc(loc_map, vid) } else { None });
        let slot = xa_air_int_arg_slot(lay, pos);
        let kind = head(slot);
        let targs = xa_air_ra_tgt_args(target);
        if al_eq(kind, sym("gpr")) {
            xa_be_a64_entry_split_v2(tail(params), al_wrap((pos + 1)), lay, loc_map, vmap, live_m, target, (if loc.is_none() { reg_pairs } else { cons(cons(loc, nth(nth(1, slot), targs)), reg_pairs) }), extras, t2_loads, has_ex)
        } else if al_eq(kind, sym("fp")) {
            xa_be_a64_entry_split_v2(tail(params), al_wrap((pos + 1)), lay, loc_map, vmap, live_m, target, (if loc.is_none() { reg_pairs } else { cons(cons(loc, nth(1, slot)), reg_pairs) }), extras, t2_loads, has_ex)
        } else if al_eq(kind, sym("tier2")) {
            xa_be_a64_entry_split_v2(tail(params), al_wrap((pos + 1)), lay, loc_map, vmap, live_m, target, reg_pairs, extras, (if loc.is_none() { t2_loads } else { cons(cons(nth(1, slot), loc), t2_loads) }), has_ex)
        } else if al_eq(kind, sym("extra")) {
            xa_be_a64_entry_split_v2(tail(params), al_wrap((pos + 1)), lay, loc_map, vmap, live_m, target, reg_pairs, (if loc.is_none() { extras } else { cons(vec![nth(1, slot), nth(2, slot), loc], extras) }), t2_loads, true)
        } else {
            xa_be_a64_entry_split_v2(tail(params), al_wrap((pos + 1)), lay, loc_map, vmap, live_m, target, reg_pairs, extras, t2_loads, has_ex)
        }
    }
}

/// Emit loads for incoming Tier-2 stack parameters from `[x29 + 16 + 8*j]` into their AArch64 RA locations.
pub fn xa_be_a64_load_tier2_params(t2_loads: Val, fr: Val, st: Val) -> Val {
    if t2_loads.is_none() {
        st
    } else {
        let it = head(t2_loads);
        let j = head(it);
        let xloc = xa_be_a64_resolve_loc(tail(it), fr);
        let disp = al_wrap((16 + al_wrap((8 * j))));
        let st1 = (if al_eq(head(xloc), sym("fpr")) { xa_be_a64_emit(vec![sym("ldr-d"), tail(xloc), 29, disp], st) } else { (if al_eq(head(xloc), sym("gpr")) { xa_be_a64_emit(vec![sym("ldr-x"), tail(xloc), 29, disp], st) } else { {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit(vec![sym("ldr-x"), 16, 29, disp], __th_1);
            xa_be_a64_store_gpr(xloc, 16, __th_2)
        } }) });
        xa_be_a64_load_tier2_params(tail(t2_loads), fr, st1)
    }
}

/// Emit entry parameter copies for an AArch64 `raw-f64-v2` function (Tier-1 `d16..d23` + Tier-2 `[x29 + 16 + 8*j]`).
pub fn xa_be_a64_emit_entry_params_v2(air_fn: Val, ra_res: Val, loc_map: Val, vmap: Val, fr: Val, target: Val, clo_self_vids: Val, st: Val) -> Val {
    let params = xa_air_fn_params(air_fn);
    let live_m = xa_be_a64_fr_live_m(fr);
    let lay = xa_air_int_fn_layout(air_fn, target);
    let sp = xa_be_a64_entry_split_v2(params, 0, lay, loc_map, vmap, live_m, target, None, None, None, None);
    let clo_pairs = xa_be_a64_clo_self_pairs(clo_self_vids, loc_map, live_m, None);
    let reg_pairs = xa_append_fast(nth(0, sp), clo_pairs);
    let extras = nth(1, sp);
    let has_extra_p = nth(2, sp);
    let t2_loads = nth(3, sp);
    let movs = xa_be_a64_resolve_parcopy_fast(reg_pairs);
    if (pairp(movs) && al_eq(head(movs), sym("err"))) {
        panic!("{}", concat("A64 entry v2 parcopy error: ", nth(1, movs)));
    } else {
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit_parcopy_movs(movs, fr, __th_1);
        let __th_3 = xa_be_a64_load_extra_params(has_extra_p, extras, fr, __th_2);
        xa_be_a64_load_tier2_params(t2_loads, fr, __th_3)
    }
}

/// Split AArch64 call arguments `args` under layout `lay` into `(reg-pairs imm-regs extras max-e t2-stores)`.
pub fn xa_be_a64_split_call_args_lay(args: Val, pos: Val, lay: Val, vmap: Val, loc_map: Val, target: Val, reg_pairs: Val, imm_regs: Val, extras: Val, max_e: Val, t2_stores: Val) -> Val {
    if args.is_none() {
        vec![reverse(reg_pairs), reverse(imm_regs), reverse(extras), max_e, reverse(t2_stores)]
    } else {
        let op = head(args);
        let tag = xa_air_v_op_tag(op);
        let slot = xa_air_int_arg_slot(lay, pos);
        let kind = head(slot);
        let targs = xa_air_ra_tgt_args(target);
        if (al_eq(kind, sym("gpr")) || al_eq(kind, sym("fp"))) {
            let dst_reg = (if al_eq(kind, sym("gpr")) { nth(nth(1, slot), targs) } else { nth(1, slot) });
            if al_eq(tag, sym("var")) {
                let loc = xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
                xa_be_a64_split_call_args_lay(tail(args), al_wrap((pos + 1)), lay, vmap, loc_map, target, cons(cons(dst_reg, loc), reg_pairs), imm_regs, extras, max_e, t2_stores)
            } else {
                xa_be_a64_split_call_args_lay(tail(args), al_wrap((pos + 1)), lay, vmap, loc_map, target, reg_pairs, cons(cons(dst_reg, op), imm_regs), extras, max_e, t2_stores)
            }
        } else if al_eq(kind, sym("tier2")) {
            xa_be_a64_split_call_args_lay(tail(args), al_wrap((pos + 1)), lay, vmap, loc_map, target, reg_pairs, imm_regs, extras, max_e, cons(cons(nth(1, slot), op), t2_stores))
        } else if al_eq(kind, sym("extra")) {
            let ei = nth(1, slot);
            let rk = nth(2, slot);
            let ne = al_wrap((ei + (if al_eq(rk, sym("simd")) { 2 } else { 1 })));
            xa_be_a64_split_call_args_lay(tail(args), al_wrap((pos + 1)), lay, vmap, loc_map, target, reg_pairs, imm_regs, cons(vec![ei, rk, op], extras), (if (ne > max_e) { ne } else { max_e }), t2_stores)
        } else {
            xa_be_a64_split_call_args_lay(tail(args), al_wrap((pos + 1)), lay, vmap, loc_map, target, reg_pairs, imm_regs, extras, max_e, t2_stores)
        }
    }
}

/// Store AArch64 Tier-2 call arguments into `[sp + 8*j]` using only `x16` (before Tier-1/ABI register parcopy).
pub fn xa_be_a64_store_tier2_args(t2_stores: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if t2_stores.is_none() {
        st
    } else {
        let it = head(t2_stores);
        let j = head(it);
        let op = tail(it);
        let disp = al_wrap((8 * j));
        let var_p = al_eq(xa_air_v_op_tag(op), sym("var"));
        let xloc = if al_truthy(&(var_p)) {
            xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr)
        } else {
            None
        };
        let st1 = (if (al_truthy(&(var_p)) && al_eq(head(xloc), sym("fpr"))) { xa_be_a64_emit(vec![sym("str-d"), tail(xloc), 31, disp], st) } else { (if (al_truthy(&(var_p)) && al_eq(head(xloc), sym("mem"))) { {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit_load_off(sym("x"), 16, 29, tail(xloc), 17, __th_1);
            xa_be_a64_emit(vec![sym("str-x"), 16, 31, disp], __th_2)
        } } else { (if (al_truthy(&(var_p)) && al_eq(head(xloc), sym("gpr"))) { xa_be_a64_emit(vec![sym("str-x"), tail(xloc), 31, disp], st) } else { {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(op, 16, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_a64_emit(vec![sym("str-x"), 16, 31, disp], __th_2)
        } }) }) });
        xa_be_a64_store_tier2_args(tail(t2_stores), loc_map, vmap, fr, data_map, st1)
    }
}

/// Set up AArch64 arguments under layout `lay`: extras -> Tier-2 `[sp + 8*j]` -> register parcopy -> immediates.
pub fn xa_be_a64_emit_abi_args_setup(lay: Val, args: Val, extra_pairs: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, is_tail_p: Val, st: Val) -> Val {
    let _chk = if (al_truthy(&(is_tail_p)) && (xa_air_int_tier2_count(lay) > 0)) {
        panic!("{}", "A64 Tier-2 tailcall is forbidden (must demote)")
    } else {
        None
    };
    let target = xa_air_ra_target_a64();
    let sp = xa_be_a64_split_call_args_lay(args, 0, lay, vmap, loc_map, target, None, None, None, 0, None);
    let reg_pairs = xa_append_fast(nth(0, sp), extra_pairs);
    let imm_regs = nth(1, sp);
    let extras = nth(2, sp);
    let n_qwords = nth(3, sp);
    let t2_stores = nth(4, sp);
    let st1 = {
        let __th_1 = st;
        let __th_2 = xa_be_a64_store_extra_call_args(extras, n_qwords, loc_map, vmap, fr, data_map, __th_1);
        xa_be_a64_store_tier2_args(t2_stores, loc_map, vmap, fr, data_map, __th_2)
    };
    let movs = xa_be_a64_resolve_parcopy_fast(reg_pairs);
    if (pairp(movs) && al_eq(head(movs), sym("err"))) {
        panic!("{}", concat("A64 ABI call parcopy error: ", nth(1, movs)));
    } else {
        let __th_1 = st1;
        let __th_2 = xa_be_a64_emit_parcopy_movs(movs, fr, __th_1);
        xa_be_a64_load_imm_call_args(imm_regs, loc_map, vmap, fr, data_map, __th_2)
    }
}

/// Build parcopy pairs for direct `raw-mv` GPR results (`x0..x7`, no marker check, no nil clamp, no mv-roots).
pub fn xa_be_a64_raw_mv_gpr_pairs(ra_locs: Val, lives: Val, idx: Val, acc: Val) -> Val {
    if (ra_locs.is_none() || lives.is_none()) {
        reverse(acc)
    } else if (idx >= 8) {
        panic!("{}", concat("A64 raw-mv GPR recv overflow: max 8 regs, got idx ", idx.to_string()));
    } else if al_truthy(&(head(lives))) {
        xa_be_a64_raw_mv_gpr_pairs(tail(ra_locs), tail(lives), al_wrap((idx + 1)), cons(cons(head(ra_locs), concat("x", idx.to_string())), acc))
    } else {
        xa_be_a64_raw_mv_gpr_pairs(tail(ra_locs), tail(lives), al_wrap((idx + 1)), acc)
    }
}

/// Receive `raw-mv` call results directly from `d0..d7` and `x0..x7` via parallel copies (zero TC access).
pub fn xa_be_a64_emit_recv_raw_mv(dsts: Val, loc_map: Val, vmap: Val, fr: Val, use_cnt_m: Val, st: Val) -> Val {
    if dsts.is_none() {
        st
    } else {
        let sp = xa_be_a64_split_recv_dsts_ex(dsts, loc_map, vmap, fr, use_cnt_m, 0, None, None, None, None);
        let gpr_ra = nth(0, sp);
        let gpr_live = nth(2, sp);
        let fp_pairs = nth(3, sp);
        let fp_movs = xa_be_a64_resolve_parcopy_fast(fp_pairs);
        let st1 = if (pairp(fp_movs) && al_eq(head(fp_movs), sym("err"))) {
            panic!("{}", concat("A64 raw-mv recv FP parcopy error: ", nth(1, fp_movs)))
        } else {
            xa_be_a64_emit_parcopy_movs(fp_movs, fr, st)
        };
        let gpr_pairs = xa_be_a64_raw_mv_gpr_pairs(gpr_ra, gpr_live, 0, None);
        let gpr_movs = xa_be_a64_resolve_parcopy_fast(gpr_pairs);
        if (pairp(gpr_movs) && al_eq(head(gpr_movs), sym("err"))) {
            panic!("{}", concat("A64 raw-mv recv GPR parcopy error: ", nth(1, gpr_movs)));
        } else {
            xa_be_a64_emit_parcopy_movs(gpr_movs, fr, st1)
        }
    }
}

/// Scan AArch64 MIR `ir-list` before the first call for `[x29 + 16 + 8*j]` Tier-2 entry loads (single or paired).
pub fn xa_be_a64_t2_scan_entry(xs: Val, idx: Val, start: Val, end: Val, acc: Val) -> Val {
    if xs.is_none() {
        vec![start, end, reverse(acc)]
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { None });
        if (al_eq(op, sym("bl")) || al_eq(op, sym("blr"))) {
            vec![start, end, reverse(acc)]
        } else if ((al_eq(op, sym("ldr-d")) || al_eq(op, sym("ldr-x"))) &&
            pairp(tail(tail(tail(ins)))) &&
            (nth(2, ins) == 29) &&
            (nth(3, ins) >= 16) &&
            (al_mod(al_wrap((nth(3, ins) - 16)), 8) == 0)) {
            let j = al_wrap(al_div(al_wrap((nth(3, ins) - 16)), 8));
            xa_be_a64_t2_scan_entry(tail(xs), al_wrap((idx + 1)), (if (start < 0) { idx } else { start }), al_wrap((idx + 1)), cons(vec![j, idx, nth(1, ins)], acc))
        } else if ((al_eq(op, sym("ldp-d-off")) || al_eq(op, sym("ldp-off"))) &&
            pairp(tail(tail(tail(tail(ins))))) &&
            (nth(3, ins) == 29) &&
            (nth(4, ins) >= 2)) {
            let j = al_wrap((nth(4, ins) - 2));
            xa_be_a64_t2_scan_entry(tail(xs), al_wrap((idx + 1)), (if (start < 0) { idx } else { start }), al_wrap((idx + 1)), cons(vec![al_wrap((j + 1)), idx, nth(2, ins)], cons(vec![j, idx, nth(1, ins)], acc)))
        } else {
            xa_be_a64_t2_scan_entry(tail(xs), al_wrap((idx + 1)), start, end, acc)
        }
    }
}

/// Scan AArch64 MIR `ir-list` for Tier-2 call sites: `(bl-idx callee (j store-idx) ...)` (single or paired stores).
pub fn xa_be_a64_t2_scan_calls(xs: Val, idx: Val, cur_stores: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { None });
        if ((al_eq(op, sym("str-d")) || al_eq(op, sym("str-x"))) &&
            pairp(tail(tail(tail(ins)))) &&
            (nth(2, ins) == 31) &&
            (nth(3, ins) >= 0) &&
            (al_mod(nth(3, ins), 8) == 0)) {
            let j = al_wrap(al_div(nth(3, ins), 8));
            xa_be_a64_t2_scan_calls(tail(xs), al_wrap((idx + 1)), cons(cons(j, idx), cur_stores), acc)
        } else if ((al_eq(op, sym("stp-d-off")) || al_eq(op, sym("stp-off"))) &&
            pairp(tail(tail(tail(tail(ins))))) &&
            (nth(3, ins) == 31) &&
            (nth(4, ins) >= 0)) {
            let j = nth(4, ins);
            xa_be_a64_t2_scan_calls(tail(xs), al_wrap((idx + 1)), cons(cons(al_wrap((j + 1)), idx), cons(cons(j, idx), cur_stores)), acc)
        } else if (al_eq(op, sym("bl")) && pairp(tail(ins))) {
            xa_be_a64_t2_scan_calls(tail(xs), al_wrap((idx + 1)), None, if cur_stores.is_none() {
                acc
            } else {
                cons(vec![idx, (nth(1, ins)).to_string(), reverse(cur_stores)], acc)
            })
        } else if (al_eq(op, sym("lbl")) ||
            al_eq(op, sym("b")) ||
            al_eq(op, sym("bcond")) ||
            al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("blr")) ||
            al_eq(op, sym("ret")) ||
            ((al_eq(op, sym("sub-i")) ||
                    al_eq(op, sym("add-i")) ||
                    al_eq(op, sym("sub-r")) ||
                    al_eq(op, sym("add-r")) ||
                    al_eq(op, sym("mov-rr"))) &&
                pairp(tail(ins)) &&
                (nth(1, ins) == 31))) {
            xa_be_a64_t2_scan_calls(tail(xs), al_wrap((idx + 1)), None, acc)
        } else {
            xa_be_a64_t2_scan_calls(tail(xs), al_wrap((idx + 1)), cur_stores, acc)
        }
    }
}

/// Text of the `(air-fn ...) (tier2-v1 ...)` sections of one AArch64 dump entry for AIR function `afn` and `ir-list`.
pub fn xa_be_a64_tier2_dump_ev(afn: Val, ir_list: Val) -> Val {
    let tgt = xa_air_ra_target_a64();
    let ob = xa_be_a64_tier2_out_bytes(afn);
    let m_in = xa_air_int_tier2_count(xa_air_int_fn_layout(afn, tgt));
    let ec = (if (m_in > 0) { xa_be_a64_t2_scan_entry(ir_list, 0, -1, 0, None) } else { vec![0, 0, None] });
    let cs = (if (ob > 0) { xa_be_a64_t2_scan_calls(ir_list, 0, None, None) } else { None });
    let afn_sec = concat("(air-fn ", concat(xa_ir_sexp_esc(xa_air_fn_name(afn)), ") "));
    concat(afn_sec, xa_be_t2_fmt_section(afn, tgt, ob, ec, cs))
}

/// Resolves the `i`-th destination `xloc` of a multi-dst AArch64 `l.isa` instruction.
// local
fn xa_be_a64_isa_dst_xloc(dsts: Val, i: Val, loc_map: Val, vmap: Val, fr: Val) -> Val {
    xa_be_a64_vreg_loc(xa_air_v_dst_name(nth(i, dsts)), loc_map, vmap, fr)
}

/// Lowers AArch64 `hvc #0` / `smc #0` (SMCCC `x0..x3` -> `x0..x3`) using frame temp slots to avoid overlaps.
// local
fn xa_be_a64_lower_isa_smccc(op: Val, dsts: Val, args: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let d0 = xa_be_a64_isa_dst_xloc(dsts, 0, loc_map, vmap, fr);
    let d1 = xa_be_a64_isa_dst_xloc(dsts, 1, loc_map, vmap, fr);
    let d2 = xa_be_a64_isa_dst_xloc(dsts, 2, loc_map, vmap, fr);
    let d3 = xa_be_a64_isa_dst_xloc(dsts, 3, loc_map, vmap, fr);
    let t0 = xa_be_a64_fr_tmp0(fr);
    let t1 = xa_be_a64_fr_tmp1(fr);
    let t2 = xa_be_a64_fr_tmp2(fr);
    let t3 = xa_be_a64_fr_tmp3(fr);
    let __th_1 = st;
    let __th_2 = xa_be_a64_load_op_gpr(nth(0, args), 16, loc_map, vmap, fr, None, data_map, __th_1);
    let __th_3 = xa_be_a64_emit_store_off(sym("x"), 16, 29, t0, 17, __th_2);
    let __th_4 = xa_be_a64_load_op_gpr(nth(1, args), 16, loc_map, vmap, fr, None, data_map, __th_3);
    let __th_5 = xa_be_a64_emit_store_off(sym("x"), 16, 29, t1, 17, __th_4);
    let __th_6 = xa_be_a64_load_op_gpr(nth(2, args), 16, loc_map, vmap, fr, None, data_map, __th_5);
    let __th_7 = xa_be_a64_emit_store_off(sym("x"), 16, 29, t2, 17, __th_6);
    let __th_8 = xa_be_a64_load_op_gpr(nth(3, args), 16, loc_map, vmap, fr, None, data_map, __th_7);
    let __th_9 = xa_be_a64_emit_store_off(sym("x"), 16, 29, t3, 17, __th_8);
    let __th_10 = xa_be_a64_emit_load_off(sym("x"), 0, 29, t0, 17, __th_9);
    let __th_11 = xa_be_a64_emit_load_off(sym("x"), 1, 29, t1, 17, __th_10);
    let __th_12 = xa_be_a64_emit_load_off(sym("x"), 2, 29, t2, 17, __th_11);
    let __th_13 = xa_be_a64_emit_load_off(sym("x"), 3, 29, t3, 17, __th_12);
    let __th_14 = xa_be_a64_emit(vec![op, 0], __th_13);
    let __th_15 = xa_be_a64_emit_store_off(sym("x"), 0, 29, t0, 17, __th_14);
    let __th_16 = xa_be_a64_emit_store_off(sym("x"), 1, 29, t1, 17, __th_15);
    let __th_17 = xa_be_a64_emit_store_off(sym("x"), 2, 29, t2, 17, __th_16);
    let __th_18 = xa_be_a64_emit_store_off(sym("x"), 3, 29, t3, 17, __th_17);
    let __th_19 = xa_be_a64_emit_load_off(sym("x"), 16, 29, t0, 17, __th_18);
    let __th_20 = xa_be_a64_store_gpr(d0, 16, __th_19);
    let __th_21 = xa_be_a64_emit_load_off(sym("x"), 16, 29, t1, 17, __th_20);
    let __th_22 = xa_be_a64_store_gpr(d1, 16, __th_21);
    let __th_23 = xa_be_a64_emit_load_off(sym("x"), 16, 29, t2, 17, __th_22);
    let __th_24 = xa_be_a64_store_gpr(d2, 16, __th_23);
    let __th_25 = xa_be_a64_emit_load_off(sym("x"), 16, 29, t3, 17, __th_24);
    xa_be_a64_store_gpr(d3, 16, __th_25)
}

/// Lowers privileged & ISA AArch64 `l.isa` instructions (`mrs`/`msr`, `rndr`/`rndrrs`, `hvc0`/`smc0`, `wfi`,
/// cache maintenance by VA, and explicit barriers); fails closed on non-AArch64 or disallowed sysregs.
pub fn xa_be_a64_lower_isa(ins: Val, dsts: Val, args: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let attrs = xa_air_inst_attrs(ins);
    let ka = xa_air_v_get_attr(attrs, "isa");
    let kind = (if ((!ka.is_none()) && stringp(tail(ka))) { tail(ka) } else { "" });
    if (kind == "a64-mrs") {
        let sa = xa_air_v_get_attr(attrs, "sysreg");
        let sname = (if ((!sa.is_none()) && stringp(tail(sa))) { tail(sa) } else { "" });
        let sinfo = xa_air_a64_sysreg_info(sname);
        let _ok = if ((!sinfo.is_none()) && (!(nth(1, sinfo) == "wo"))) {
            true
        } else {
            panic!("{}", concat("xa_be_a64: disallowed mrs sysreg ", sname))
        };
        let d0 = xa_be_a64_isa_dst_xloc(dsts, 0, loc_map, vmap, fr);
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![sym("mrs-sysreg"), 16, nth(0, sinfo)], __th_1);
        xa_be_a64_store_gpr(d0, 16, __th_2)
    } else if (kind == "a64-msr") {
        let sa = xa_air_v_get_attr(attrs, "sysreg");
        let sname = (if ((!sa.is_none()) && stringp(tail(sa))) { tail(sa) } else { "" });
        let sinfo = xa_air_a64_sysreg_info(sname);
        let _ok = if ((!sinfo.is_none()) && (!(nth(1, sinfo) == "ro"))) {
            true
        } else {
            panic!("{}", concat("xa_be_a64: disallowed msr sysreg ", sname))
        };
        let __th_1 = st;
        let __th_2 = xa_be_a64_load_op_gpr(nth(0, args), 16, loc_map, vmap, fr, None, data_map, __th_1);
        xa_be_a64_emit(vec![sym("msr-sysreg"), 16, nth(0, sinfo)], __th_2)
    } else if ((kind == "a64-rndr") || (kind == "a64-rndrrs")) {
        let d0 = xa_be_a64_isa_dst_xloc(dsts, 0, loc_map, vmap, fr);
        let d1 = xa_be_a64_isa_dst_xloc(dsts, 1, loc_map, vmap, fr);
        let enc = (if (kind == "a64-rndr") { 22816 } else { 22817 });
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![sym("mrs-sysreg"), 16, enc], __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("cset"), 17, "ne"], __th_2);
        let __th_4 = xa_be_a64_store_gpr(d1, 17, __th_3);
        xa_be_a64_store_gpr(d0, 16, __th_4)
    } else if (kind == "a64-hvc0") {
        xa_be_a64_lower_isa_smccc(sym("hvc"), dsts, args, loc_map, vmap, fr, data_map, st)
    } else if (kind == "a64-smc0") {
        xa_be_a64_lower_isa_smccc(sym("smc"), dsts, args, loc_map, vmap, fr, data_map, st)
    } else if (kind == "a64-wfi") {
        xa_be_a64_emit(vec![sym("wfi")], st)
    } else if (kind == "a64-dsb-sy") {
        xa_be_a64_emit(vec![sym("dsb-sy")], st)
    } else if (kind == "a64-dsb-ish") {
        xa_be_a64_emit(vec![sym("dsb-ish")], st)
    } else if (kind == "a64-dsb-ishst") {
        xa_be_a64_emit(vec![sym("dsb-ishst")], st)
    } else if (kind == "a64-isb") {
        xa_be_a64_emit(vec![sym("isb")], st)
    } else if ((kind == "a64-dc-cvac") ||
        (kind == "a64-dc-civac") ||
        (kind == "a64-dc-ivac") ||
        (kind == "a64-ic-ivau")) {
        let mop = (if (kind == "a64-dc-cvac") { sym("dc-cvac") } else { (if (kind == "a64-dc-civac") { sym("dc-civac") } else { (if (kind == "a64-dc-ivac") { sym("dc-ivac") } else { sym("ic-ivau") }) }) });
        let __th_1 = st;
        let __th_2 = xa_be_a64_load_op_gpr(nth(0, args), 16, loc_map, vmap, fr, None, data_map, __th_1);
        xa_be_a64_emit(vec![mop, 16], __th_2)
    } else {
        panic!("{}", concat("xa_be_a64: unsupported or wrong-arch l.isa kind: ", kind));
    }
}

