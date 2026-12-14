// [Alien pure view (rust) | 165 fns, 0 structs | 9 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Concatenate all hand-written AArch64 startup, GC, closure, thread, try/catch, and sandbox trampolines.
pub fn xa_be_a64_trampoline_ir() -> Val {
    xa_be_a64_trampoline_ir_opts(None)
}

/// Slice `xa-be-a64-tramp-core-ir` down to only the live trampoline sections (`rt_call_clo` always kept for `.La_cclo_regs`).
// local
fn xa_be_a64_slice_core_loop(ir: Val, gc_p: Val, tguard_p: Val, cvec_p: Val, clone_p: Val, strip_clone_p: Val, keep: Val, acc: Val) -> Val {
    if ir.is_none() {
        reverse(acc)
    } else {
        let ins = head(ir);
        if (pairp(ins) && al_eq(head(ins), sym("lbl"))) {
            let nm = nth(1, ins);
            if (nm == "rt_gc_entry") {
                xa_be_a64_slice_core_loop(tail(ir), gc_p, tguard_p, cvec_p, clone_p, strip_clone_p, gc_p, (if al_truthy(&(gc_p)) { cons(ins, acc) } else { acc }))
            } else if (nm == "rt_call_clo") {
                xa_be_a64_slice_core_loop(tail(ir), gc_p, tguard_p, cvec_p, clone_p, strip_clone_p, true, cons(ins, acc))
            } else if (nm == "rt_tail_guard") {
                xa_be_a64_slice_core_loop(tail(ir), gc_p, tguard_p, cvec_p, clone_p, strip_clone_p, tguard_p, (if al_truthy(&(tguard_p)) { cons(ins, acc) } else { acc }))
            } else if (nm == "rt_call_clo_vec") {
                xa_be_a64_slice_core_loop(tail(ir), gc_p, tguard_p, cvec_p, clone_p, strip_clone_p, cvec_p, (if al_truthy(&(cvec_p)) { cons(ins, acc) } else { acc }))
            } else if (nm == "rt_clone_thread") {
                if (!al_truthy(&(clone_p))) {
                    reverse(acc)
                } else if al_truthy(&(strip_clone_p)) {
                    reverse(cons(vec![sym("ret")], cons(vec![sym("movn"), 0, 0, 0], cons(ins, acc))))
                } else {
                    xa_be_a64_slice_core_loop(tail(ir), gc_p, tguard_p, cvec_p, clone_p, strip_clone_p, true, cons(ins, acc))
                }
            } else {
                xa_be_a64_slice_core_loop(tail(ir), gc_p, tguard_p, cvec_p, clone_p, strip_clone_p, keep, (if al_truthy(&(keep)) { cons(ins, acc) } else { acc }))
            }
        } else {
            xa_be_a64_slice_core_loop(tail(ir), gc_p, tguard_p, cvec_p, clone_p, strip_clone_p, keep, (if al_truthy(&(keep)) { cons(ins, acc) } else { acc }))
        }
    }
}

/// Drop leading AArch64 IR forms until `(lbl start-lbl)` is reached.
// local
fn xa_be_a64_drop_until_lbl(ir: Val, start_lbl: Val) -> Val {
    if ir.is_none() {
        None
    } else if (pairp(head(ir)) && al_eq(head(head(ir)), sym("lbl")) && (nth(1, head(ir)) == start_lbl)) {
        ir
    } else {
        xa_be_a64_drop_until_lbl(tail(ir), start_lbl)
    }
}

/// Emit only AArch64 `rt_bad_ret` and `rt_unwind_return` (without `rt_b_xa_try`), saving ~1.2 KB on `--lib` objects.
pub fn xa_be_a64_tramp_catch_only_ir() -> Val {
    xa_be_a64_drop_until_lbl(xa_be_a64_tramp_try_ir_c(), "rt_bad_ret")
}

/// Emit shaken AArch64 core trampolines (`rt_gc_entry`, `rt_call_clo`, `rt_tail_guard`, `rt_call_clo_vec`, `rt_clone_thread`).
pub fn xa_be_a64_tramp_core_ir_shaken(gc_p: Val, tguard_p: Val, cvec_p: Val, clone_p: Val, strip_clone_p: Val) -> Val {
    xa_be_a64_slice_core_loop(xa_be_a64_tramp_core_ir(), gc_p, tguard_p, cvec_p, clone_p, strip_clone_p, true, None)
}

/// Assemble shaken AArch64 static-ELF trampolines omitting dead GC, try/unwind, clone, tail-guard, dashdash, and sandbox paths.
pub fn xa_be_a64_trampoline_ir_shaken_ext(cli_main_p: Val, dd_p: Val, gc_p: Val, try_p: Val, catch_p: Val, clone_p: Val, sblj_p: Val, full_sb_p: Val, tguard_p: Val, cvec_p: Val, shani_p: Val, crc32c_p: Val) -> Val {
    xa_append_fast(
        xa_be_a64_tramp_start_ir_opts_dd(cli_main_p, dd_p),
        xa_append_fast(
            xa_be_a64_tramp_core_ir_shaken(gc_p, tguard_p, cvec_p, clone_p, None),
            xa_append_fast(
                (if al_truthy(&(try_p)) { xa_be_a64_tramp_try_ir() } else { (if al_truthy(&(catch_p)) { xa_be_a64_tramp_catch_only_ir() } else { None }) }),
                if al_truthy(&(full_sb_p)) {
                    xa_be_a64_tramp_sb_ir_opts(shani_p, crc32c_p)
                } else {
                    xa_be_a64_tramp_sb_raw_ir(sblj_p, shani_p, crc32c_p, true)
                }
            )
        )
    )
}

/// Share the low-level runtime trampolines while selecting the appropriate ELF startup dispatcher and optional HW leaves.
pub fn xa_be_a64_trampoline_ir_shaken(cli_main_p: Val, shani_p: Val, crc32c_p: Val) -> Val {
    xa_be_a64_trampoline_ir_shaken_ext(cli_main_p, true, true, true, None, true, true, true, true, true, shani_p, crc32c_p)
}

/// Share the low-level runtime trampolines while selecting the appropriate ELF startup dispatcher.
pub fn xa_be_a64_trampoline_ir_opts(cli_main_p: Val) -> Val {
    xa_be_a64_trampoline_ir_shaken(cli_main_p, true, true)
}

/// Pure AArch64 initializer helpers (syms, bigs, quotes) without x86 codegen
/// Emit startup code interning every static symbol literal via `rt_intern_buf` into its `xsym_*` global.
pub fn xa_be_a64_init_syms_loop(symord: Val, cmod: Val, acc: Val) -> Val {
    if symord.is_none() {
        acc
    } else {
        let ent = head(symord);
        let sid = head(ent);
        let nm = tail(ent);
        let slbl = xa_obj_sym("xsym_", sid, cmod);
        let nlbl = xa_obj_sym("xsymn_", sid, cmod);
        let __th_1 = acc;
        let __th_2 = cons(vec![sym("adr-lbl"), 0, nlbl], __th_1);
        let __th_3 = xa_be_a64_emit_imm64_onto(1, nm.len(), __th_2);
        let __th_4 = cons(vec![sym("bl"), "rt_intern_buf"], __th_3);
        let __th_5 = cons(vec![sym("adr-str-x"), 0, 16, slbl], __th_4);
        xa_be_a64_init_syms_loop(tail(symord), cmod, __th_5)
    }
}

/// Emit startup code parsing every static bigint decimal literal via `rt_cstr_to_num` into its `xbig_*` global.
pub fn xa_be_a64_init_bigs_loop(bigord: Val, cmod: Val, acc: Val) -> Val {
    if bigord.is_none() {
        acc
    } else {
        let ent = head(bigord);
        let bid = head(ent);
        let dec = tail(ent);
        let blbl = xa_obj_sym("xbig_", bid, cmod);
        let nlbl = xa_obj_sym("xbign_", bid, cmod);
        let __th_1 = acc;
        let __th_2 = cons(vec![sym("adr-lbl"), 0, nlbl], __th_1);
        let __th_3 = xa_be_a64_emit_imm64_onto(1, dec.len(), __th_2);
        let __th_4 = cons(vec![sym("bl"), "rt_cstr_to_num"], __th_3);
        let __th_5 = cons(vec![sym("adr-str-x"), 0, 16, blbl], __th_4);
        xa_be_a64_init_bigs_loop(tail(bigord), cmod, __th_5)
    }
}

/// Split a quoted list into reversed head elements and tail (stopping before `__xa_vec_lit`/`__xa_map_lit` markers).
pub fn xa_be_a64_q_list_split(xs: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        cons(acc, xs)
    } else if (symbolp(head(xs)) &&
        ((head(xs).to_string() == "__xa_vec_lit") || (head(xs).to_string() == "__xa_map_lit"))) {
        cons(acc, xs)
    } else {
        xa_be_a64_q_list_split(tail(xs), cons(head(xs), acc))
    }
}

/// Return `2^64` as an f64 constant for pure-Lisp IEEE-754 exponent scaling.
pub fn xa_be_a64_f64_two64() -> Val {
    (f64(4294967296) * f64(4294967296))
}

/// Multiply an f64 by `2^k` in 64-bit and 1-bit steps without relying on C `libm` `ldexp`.
pub fn xa_be_a64_f64_ldexp(x: Val, k: Val) -> Val {
    if (k == 0) {
        x
    } else if (k >= 64) {
        xa_be_a64_f64_ldexp((x * xa_be_a64_f64_two64()), al_wrap((k - 64)))
    } else if (k >= 1) {
        xa_be_a64_f64_ldexp((x * f64(2)), al_wrap((k - 1)))
    } else if (k <= -64) {
        xa_be_a64_f64_ldexp((x / xa_be_a64_f64_two64()), al_wrap((k + 64)))
    } else {
        xa_be_a64_f64_ldexp((x / f64(2)), al_wrap((k + 1)))
    }
}

/// Normalize a positive normal f64 into `[2^52, 2^53)` while tracking its biased IEEE-754 exponent.
pub fn xa_be_a64_f64_scale_step(ax: Val, e: Val, lo: Val, hi: Val) -> Val {
    if (ax < lo) {
        xa_be_a64_f64_scale_step((ax * f64(2)), al_wrap((e - 1)), lo, hi)
    } else if (!(ax < hi)) {
        xa_be_a64_f64_scale_step((ax / f64(2)), al_wrap((e + 1)), lo, hi)
    } else {
        cons(ax, e)
    }
}

/// Pure-Lisp IEEE-754 binary64 serializer converting an f64 (including NaN, ±inf, -0.0, subnormals) to signed i64 bits.
pub fn xa_be_a64_f64_to_bits(x: Val) -> Val {
    if (!(x == x)) {
        9221120237041090560
    } else if (x == f64("inf")) {
        9218868437227405312
    } else if (x == f64("-inf")) {
        -4503599627370496
    } else if (x == f64(0)) {
        if ((f64(1) / x) < f64(0)) {
            xa_be_a64_u64_to_i64(9223372036854775808i128)
        } else {
            0
        }
    } else {
        let sign = (if (x < f64(0)) { 1 } else { 0 });
        let ax = (if (sign == 1) { (x * f64(-1)) } else { x });
        let p52 = 4503599627370496;
        let min_norm = xa_be_a64_f64_ldexp(f64(1), -1022);
        let sign_bit = (if (sign == 1) { 9223372036854775808i128 } else { 0 });
        if (ax < min_norm) {
            xa_be_a64_u64_to_i64((sign_bit + f64_to_int(xa_be_a64_f64_ldexp(ax, 1074))))
        } else {
            let lo = f64(p52);
            let hi = f64((p52 * 2));
            let sc = xa_be_a64_f64_scale_step(ax, 1075, lo, hi);
            let mant = f64_to_int(head(sc));
            let exp = tail(sc);
            let frac = (mant - p52);
            xa_be_a64_u64_to_i64((sign_bit + ((exp * p52) + frac)))
        }
    }
}

/// Emit startup code evaluating each element of a quoted vector into reverse-ordered GC slots.
pub fn xa_be_a64_q_init_vec_loop(elems: Val, slot: Val, sub_slot: Val, max_slot: Val, cmod: Val, acc: Val) -> Val {
    if elems.is_none() {
        vec![max_slot, cmod, acc]
    } else {
        let r0 = xa_be_a64_init_qval(head(elems), sub_slot, max_slot, cmod, acc);
        let m1 = nth(0, r0);
        let cm1 = nth(1, r0);
        let a1 = nth(2, r0);
        let off = xa_be_a64_gc_slot_off(slot);
        let a2 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, off, 17, a1);
        xa_be_a64_q_init_vec_loop(tail(elems), al_wrap((slot - 1)), sub_slot, m1, cm1, a2)
    }
}

/// Emit startup code building a quoted vector literal too wide for init-frame staging (`xa-init-qvec-staged-p`) in
/// place: `rt_w2p_alloc_vec_nil` allocates it nil-filled into GC slot `next-slot`, then each element, built above
/// that slot, is stored through the `rt_rem_slot` barrier at the vector's current (reloaded) address. Leaves it in x0.
pub fn xa_be_a64_init_qvec_heap(elems: Val, n: Val, next_slot: Val, max_slot: Val, cmod: Val, acc: Val) -> Val {
    let voff = xa_be_a64_gc_slot_off(next_slot);
    let a1 = {
        let __th_1 = acc;
        let __th_2 = xa_be_a64_emit_imm64_onto(0, n, __th_1);
        let __th_3 = cons(vec![sym("bl"), "rt_w2p_alloc_vec_nil"], __th_2);
        xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, voff, 17, __th_3)
    };
    let rv = xa_be_a64_q_init_vec_heap_loop(elems, 0, voff, al_wrap((next_slot + 1)), xa_be_a64_max2(max_slot, al_wrap((next_slot + 1))), cmod, a1);
    vec![nth(0, rv), nth(1, rv), xa_be_a64_emit_load_off_onto(sym("x"), 0, 29, voff, 17, nth(2, rv))]
}

/// Emit startup code storing quoted vector elements `i..` into the heap vector rooted at `[x29+voff]`: build the element
/// into x0 (nested data uses slots from `sub-slot`), move it to x1, point x0 at element `i` of the reloaded vector
/// (tagged address + 16 - 5 + 8i) and call `rt_rem_slot`, which stores it and records an old-to-young slot.
pub fn xa_be_a64_q_init_vec_heap_loop(elems: Val, i: Val, voff: Val, sub_slot: Val, max_slot: Val, cmod: Val, acc: Val) -> Val {
    if elems.is_none() {
        vec![max_slot, cmod, acc]
    } else {
        let r0 = xa_be_a64_init_qval(head(elems), sub_slot, max_slot, cmod, acc);
        let a1 = {
            let __th_1 = nth(2, r0);
            let __th_2 = cons(vec![sym("mov-rr"), 1, 0], __th_1);
            let __th_3 = xa_be_a64_emit_load_off_onto(sym("x"), 0, 29, voff, 17, __th_2);
            let __th_4 = xa_be_a64_emit_add_off_onto(0, 0, al_wrap((11 + al_wrap((8 * i)))), 17, __th_3);
            cons(vec![sym("bl"), "rt_rem_slot"], __th_4)
        };
        xa_be_a64_q_init_vec_heap_loop(tail(elems), al_wrap((i + 1)), voff, sub_slot, nth(0, r0), nth(1, r0), a1)
    }
}

/// Emit startup code building a quoted cons list right-to-left via `rt_b_cons` with GC-rooted tail.
pub fn xa_be_a64_q_init_list_loop(revs: Val, stail: Val, slot: Val, max_slot: Val, cmod: Val, acc: Val) -> Val {
    if revs.is_none() {
        vec![max_slot, cmod, acc]
    } else {
        let r0 = xa_be_a64_init_qval(head(revs), slot, max_slot, cmod, acc);
        let m1 = nth(0, r0);
        let cm1 = nth(1, r0);
        let a1 = nth(2, r0);
        let toff = xa_be_a64_gc_slot_off(stail);
        let a2 = xa_be_a64_emit_load_off_onto(sym("x"), 1, 29, toff, 17, a1);
        let a3 = cons(vec![sym("bl"), "rt_b_cons"], a2);
        if tail(revs).is_none() {
            vec![m1, cm1, a3]
        } else {
            let a4 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, toff, 17, a3);
            xa_be_a64_q_init_list_loop(tail(revs), stail, slot, m1, cm1, a4)
        }
    }
}

/// Emit startup code constructing a quoted map literal from its pair alist via `rt_b_map_from_pairs`.
pub fn xa_be_a64_init_qmap(qv: Val, next_slot: Val, max_slot: Val, cmod: Val, acc: Val) -> Val {
    let r0 = xa_be_a64_init_qval(tail(qv), next_slot, max_slot, cmod, acc);
    vec![nth(0, r0), nth(1, r0), cons(vec![sym("bl"), "rt_b_map_from_pairs"], nth(2, r0))]
}

/// Emit startup code constructing a quoted proper or dotted list in GC-rooted initializer slots.
pub fn xa_be_a64_init_qlist(qv: Val, next_slot: Val, max_slot: Val, cmod: Val, acc: Val) -> Val {
    let sp = xa_be_a64_q_list_split(qv, None);
    let revs = head(sp);
    let tail_2 = tail(sp);
    if (tail_2.is_none() && pairp(revs) && (!pairp(head(revs)))) {
        let r0 = xa_be_a64_init_qval(head(revs), next_slot, max_slot, cmod, acc);
        let m1 = nth(0, r0);
        let cm1 = nth(1, r0);
        let a1 = cons(vec![sym("bl"), "rt_b_cons"], cons(vec![sym("movz"), 1, 7, 0], nth(2, r0)));
        if tail(revs).is_none() {
            vec![m1, cm1, a1]
        } else {
            let m2 = xa_be_a64_max2(m1, al_wrap((next_slot + 1)));
            let toff = xa_be_a64_gc_slot_off(next_slot);
            let a2 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, toff, 17, a1);
            xa_be_a64_q_init_list_loop(tail(revs), next_slot, al_wrap((next_slot + 1)), m2, cm1, a2)
        }
    } else {
        let m0 = xa_be_a64_max2(max_slot, al_wrap((next_slot + 1)));
        let rt = xa_be_a64_init_qval(tail_2, al_wrap((next_slot + 1)), m0, cmod, acc);
        let toff = xa_be_a64_gc_slot_off(next_slot);
        let a1 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, toff, 17, nth(2, rt));
        xa_be_a64_q_init_list_loop(revs, next_slot, al_wrap((next_slot + 1)), nth(0, rt), nth(1, rt), a1)
    }
}

/// Emit pure AArch64 startup IR materializing any quoted datum (nil, f64, fixnum/bigint, string, sym, vec, map, pair).
pub fn xa_be_a64_init_qval(qv: Val, next_slot: Val, max_slot: Val, cmod: Val, acc: Val) -> Val {
    if qv.is_none() {
        vec![max_slot, cmod, cons(vec![sym("movz"), 0, 7, 0], acc)]
    } else if f64p(qv) {
        let bits = xa_be_a64_f64_to_bits(qv);
        let lp = xa_cmod_next_id(cmod);
        let cm0 = tail(lp);
        let lbl = xa_obj_sym("xba_df64_", head(lp), cm0);
        let cm1 = {
            let __th_1 = cm0;
            let __th_2 = xa_cmod_emit_data(vec![50], __th_1);
            let __th_3 = xa_cmod_emit_data(vec![0, lbl], __th_2);
            let __th_4 = xa_cmod_emit_data(vec![46, 4312], __th_3);
            xa_cmod_emit_data(vec![46, bits], __th_4)
        };
        vec![max_slot, cm1, cons(vec![sym("adr-lbl-add"), 0, lbl, 5], acc)]
    } else if numberp(qv) {
        if al_truthy(&(xa_be_a64_fixnum_fits(qv))) {
            vec![max_slot, cmod, xa_be_a64_emit_imm64_onto(0, (qv * 8), acc)]
        } else {
            let pr = xa_cmod_intern_big(number_to_string(qv), cmod);
            let cm1 = tail(pr);
            let lbl = xa_obj_sym("xbig_", head(pr), cm1);
            vec![max_slot, cm1, cons(vec![sym("adr-ldr-x"), 0, lbl], acc)]
        }
    } else if stringp(qv) {
        if (qv.len() == 0) {
            vec![max_slot, cmod, cons(vec![sym("adr-ldr-x"), 0, "rt_val_empty_str"], acc)]
        } else {
            let pr = xa_cmod_intern_str(qv, cmod);
            let cm1 = tail(pr);
            let lbl = xa_obj_sym("xstr_", head(pr), cm1);
            vec![max_slot, cm1, cons(vec![sym("adr-lbl-add"), 0, lbl, 2], acc)]
        }
    } else if symbolp(qv) {
        let low = string_downcase(qv.to_string());
        if (low == "t") {
            vec![max_slot, cmod, cons(vec![sym("adr-ldr-x"), 0, "rt_val_t"], acc)]
        } else {
            let pr = xa_cmod_intern_sym(low, cmod);
            let cm1 = tail(pr);
            let lbl = xa_obj_sym("xsym_", head(pr), cm1);
            vec![max_slot, cm1, cons(vec![sym("adr-ldr-x"), 0, lbl], acc)]
        }
    } else if (!pairp(qv)) {
        panic!("{}", concat("Unsupported A64 quoted literal: ", format_sexp(qv)));
    } else if (symbolp(head(qv)) && (head(qv).to_string() == "__xa_vec_lit")) {
        let elems = tail(qv);
        let n = xa_list_len(elems);
        if (n == 0) {
            vec![
                max_slot,
                cmod,
                {
                    let __th_1 = acc;
                    let __th_2 = cons(vec![sym("movz"), 0, 0, 0], __th_1);
                    let __th_3 = cons(vec![sym("movz"), 1, 0, 0], __th_2);
                    cons(vec![sym("bl"), "rt_b_vec"], __th_3)
                }
            ]
        } else if (!(al_truthy(&(xa_init_qvec_staged_p(next_slot, n))))) {
            xa_be_a64_init_qvec_heap(elems, n, next_slot, max_slot, cmod, acc)
        } else {
            let sub_slot = al_wrap((next_slot + n));
            let topsl = al_wrap((sub_slot - 1));
            let m1 = xa_be_a64_max2(max_slot, sub_slot);
            let rv = xa_be_a64_q_init_vec_loop(elems, topsl, sub_slot, m1, cmod, acc);
            let toff = xa_be_a64_gc_slot_off(topsl);
            let __th_1 = rv;
            let __th_2 = nth(2, __th_1);
            let __th_3 = xa_be_a64_emit_imm64_onto(0, n, __th_2);
            let __th_4 = xa_be_a64_emit_add_off_onto(1, 29, toff, 17, __th_3);
            let __th_5 = cons(vec![sym("bl"), "rt_b_vec"], __th_4);
            vec![nth(0, rv), nth(1, rv), __th_5]
        }
    } else if (symbolp(head(qv)) && (head(qv).to_string() == "__xa_map_lit")) {
        xa_be_a64_init_qmap(qv, next_slot, max_slot, cmod, acc)
    } else {
        xa_be_a64_init_qlist(qv, next_slot, max_slot, cmod, acc)
    }
}

/// Emit startup code initializing every `xq_*` quoted constant global while tracking peak GC slot depth.
pub fn xa_be_a64_init_quotes_loop(quos: Val, max_slot: Val, cmod: Val, acc: Val) -> Val {
    if quos.is_none() {
        vec![max_slot, cmod, acc]
    } else {
        let ent = head(quos);
        let qid = head(ent);
        let qv = tail(ent);
        let r0 = xa_be_a64_init_qval(qv, 0, max_slot, cmod, acc);
        let m1 = nth(0, r0);
        let cm1 = nth(1, r0);
        let qlbl = xa_obj_sym("xq_", qid, cm1);
        let __th_1 = cons(vec![sym("adr-str-x"), 0, 16, qlbl], nth(2, r0));
        xa_be_a64_init_quotes_loop(tail(quos), m1, cm1, __th_1)
    }
}

/// Synthesize module init IR under `initlbl` over emission-ordered eager quotes `rquos` (counted GC frame,
/// symbol/bigint/quote init, optional sandbox guard, XAO top-split, or JIT/AOT constant freeze); callers pass
/// all quotes via `xa-be-a64-init-program-ir-as` or eager-only quotes via `xa-be-a64-init-program-qs`.
pub fn xa_be_a64_init_program_core(initlbl: Val, allowskip: Val, cmod: Val, rquos: Val, top_fn: Val, fn_lbl_map: Val) -> Val {
    let qr = xa_be_a64_init_quotes_loop(rquos, 0, cmod, None);
    let nq0 = nth(0, qr);
    let cmod1 = nth(1, qr);
    let quocode_rev = nth(2, qr);
    let nslots = xa_frame_slots_check((if (al_mod(al_wrap((1 + nq0)), 2) == 1) { al_wrap((nq0 + 1)) } else { nq0 }));
    let tot_below = al_wrap((8 * al_wrap((1 + nslots))));
    let sb_p = xa_cmod_sandbox_p(cmod1);
    let _sb_fchk = if (al_truthy(&(sb_p)) && (tot_below > 32768)) {
        panic!("{}", "Sandbox frame size limit exceeded")
    } else {
        true
    };
    let symbig_rev = {
        let __th_1 = None;
        let __th_2 = xa_be_a64_init_syms_loop(reverse(xa_cmod_xcmsymord(cmod1)), cmod1, __th_1);
        xa_be_a64_init_bigs_loop(reverse(xa_cmod_xcmbigord(cmod1)), cmod1, __th_2)
    };
    let st0 = vec![None, None, cmod1];
    let st0a = xa_be_a64_emit(vec![sym("lbl"), initlbl], st0);
    let st0b = if (al_truthy(&(sb_p)) || allowskip.is_none()) {
        {
            let st_g = xa_be_a64_emit_stack_guard(al_wrap((tot_below + 16)), st0a);
            if al_truthy(&(sb_p)) {
                xa_be_a64_emit_sb_fuel(st_g)
            } else {
                st_g
            }
        }
    } else {
        st0a
    };
    let st1 = {
        let __th_1 = st0b;
        let __th_2 = xa_be_a64_emit(vec![sym("stp-pre"), 29, 30, 31, -2], __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("mov-rr"), 29, 31], __th_2);
        let __th_4 = xa_be_a64_sub_sp(tot_below, __th_3);
        let __th_5 = xa_be_a64_emit_imm64(16, nslots, __th_4);
        let __th_6 = xa_be_a64_emit(vec![sym("stur-x"), 16, 29, -8], __th_5);
        let __th_7 = xa_be_a64_emit(vec![sym("movz"), 16, 7, 0], __th_6);
        xa_be_a64_init_nil_slots_loop(0, nslots, __th_7)
    };
    let st2 = vec![
        xa_rev_prepend(reverse(quocode_rev), xa_rev_prepend(reverse(symbig_rev), nth(0, st1))),
        None,
        nth(2, st1)
    ];
    let split_xao = if al_truthy(&(allowskip)) {
        (sb_p.is_none() && (!(initlbl == "xa_init_program")))
    } else {
        None
    };
    let has_top = (
        (!xa_cmod_xcmtops(cmod1).is_none()) ||
        ((!fn_lbl_map.is_none()) && fn_lbl_map.contains_key(top_fn))
    );
    let skip_lbl = if (xa_cmod_xcmobjpfx(cmod1).len() == 0) {
        ".La_skip_top"
    } else {
        concat(".La_skip_top_", xa_cmod_xcmobjpfx(cmod1))
    };
    let st4 = if al_truthy(&(split_xao)) {
        {
            let st_end = {
                let __th_1 = st2;
                let __th_2 = xa_be_a64_emit(vec![sym("mov-rr"), 31, 29], __th_1);
                let __th_3 = xa_be_a64_emit(vec![sym("ldp-post"), 29, 30, 31, 2], __th_2);
                xa_be_a64_emit(vec![sym("ret")], __th_3)
            };
            if al_truthy(&(has_top)) {
                let __th_1 = st_end;
                let __th_2 = xa_be_a64_emit(vec![sym("lbl"), concat("xa_top_", xa_cmod_xcmobjpfx(cmod1))], __th_1);
                let __th_3 = xa_be_a64_emit(vec![sym("stp-pre"), 29, 30, 31, -2], __th_2);
                let __th_4 = xa_be_a64_emit(vec![sym("mov-rr"), 29, 31], __th_3);
                let __th_5 = xa_be_a64_emit(vec![sym("sub-i"), 31, 31, 16], __th_4);
                let __th_6 = xa_be_a64_emit(vec![sym("movz"), 16, 0, 0], __th_5);
                let __th_7 = xa_be_a64_emit(vec![sym("stur-x"), 16, 29, -8], __th_6);
                let __th_8 = xa_be_a64_emit(vec![sym("adr-lbl"), 16, "rt_opt_sbworker"], __th_7);
                let __th_9 = xa_be_a64_emit(vec![sym("ldr-x"), 16, 16, 0], __th_8);
                let __th_10 = xa_be_a64_emit(vec![sym("cmp-i"), 16, 0], __th_9);
                let __th_11 = xa_be_a64_emit(vec![sym("bcond"), "ne", skip_lbl], __th_10);
                let __th_12 = xa_be_a64_emit(vec![sym("bl"), xa_be_a64_fn_lbl(top_fn, fn_lbl_map)], __th_11);
                let __th_13 = xa_be_a64_emit(vec![sym("lbl"), skip_lbl], __th_12);
                let __th_14 = xa_be_a64_emit(vec![sym("mov-rr"), 31, 29], __th_13);
                let __th_15 = xa_be_a64_emit(vec![sym("ldp-post"), 29, 30, 31, 2], __th_14);
                xa_be_a64_emit(vec![sym("ret")], __th_15)
            } else {
                st_end
            }
        }
    } else {
        {
            let st2b = (if (al_truthy(&(allowskip)) && sb_p.is_none() && (initlbl == "xa_init_program")) { xa_be_a64_emit(vec![sym("bl"), "rt_freeze_const_globals"], st2) } else { (if (allowskip.is_none() && sb_p.is_none()) { xa_be_a64_emit(vec![sym("bl"), "rt_w2s_jit_init_freeze"], st2) } else { st2 }) });
            let st3 = if al_truthy(&(has_top)) {
                if (al_truthy(&(allowskip)) && sb_p.is_none()) {
                    {
                        let __th_1 = st2b;
                        let __th_2 = xa_be_a64_emit(vec![sym("adr-lbl"), 16, "rt_opt_sbworker"], __th_1);
                        let __th_3 = xa_be_a64_emit(vec![sym("ldr-x"), 16, 16, 0], __th_2);
                        let __th_4 = xa_be_a64_emit(vec![sym("cmp-i"), 16, 0], __th_3);
                        let __th_5 = xa_be_a64_emit(vec![sym("bcond"), "ne", skip_lbl], __th_4);
                        let __th_6 = xa_be_a64_emit(vec![sym("bl"), xa_be_a64_fn_lbl(top_fn, fn_lbl_map)], __th_5);
                        xa_be_a64_emit(vec![sym("lbl"), skip_lbl], __th_6)
                    }
                } else {
                    xa_be_a64_emit(vec![sym("bl"), xa_be_a64_fn_lbl(top_fn, fn_lbl_map)], st2b)
                }
            } else {
                st2b
            };
            let __th_1 = st3;
            let __th_2 = xa_be_a64_emit(vec![sym("mov-rr"), 31, 29], __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("ldp-post"), 29, 30, 31, 2], __th_2);
            xa_be_a64_emit(vec![sym("ret")], __th_3)
        }
    };
    cons(nth(2, st4), reverse(nth(0, st4)))
}

/// Synthesize the standard `xa_init_program` initializer (offloading static pair quotes into the lazy global DAG).
pub fn xa_be_a64_init_program_ir(cmod: Val, top_fn: Val, fn_lbl_map: Val) -> Val {
    xa_be_a64_init_program_qs_dispatch(cmod, top_fn, fn_lbl_map)
}

/// Demand-driven runtime call-graph shaker: keeps only rt-mod functions reachable from
/// user-lmod + extra-roots + core GC/error/string/symbol runtime routines.
/// Resolve a `h.clo.new` target (including `__xa_b_*` builtins) into its runtime function and closure labels for shaking.
pub fn xa_be_a64_shake_add_clo_ref(cname: Val, acc: Val) -> Val {
    let subnm = if ((cname.len() >= 7) &&
            ((&cname[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_b_")) {
        (&cname[7..cname.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        cname
    };
    let bi = xa_builtin_info(subnm);
    if bi.is_none() {
        cons(cname, acc)
    } else {
        cons(nth(1, bi), cons(nth(2, bi), acc))
    }
}

/// Extract all runtime symbol references implied by one AIR instruction (calls, closures, allocs, traps, ryu).
pub fn xa_be_a64_shake_fn_refs_inst(ins: Val, acc: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    if ((op == "call") || (op == "call.u") || (op == "call.rt")) {
        let cn = xa_air_v_callee_name(args);
        if (cn == "rt_f64_to_str_raw") {
            cons("rt_ryu_format", cons(cn, acc))
        } else {
            cons(cn, acc)
        }
    } else if (op == "l.sym.addr") {
        cons((xa_air_v_op_arg1(nth(0, args))).to_string(), acc)
    } else if (op == "h.clo.new") {
        let acc1 = (if (xa_list_len(args) > 1) { cons("rt_alloc_clo", cons("rt_rem_slot", acc)) } else { acc });
        xa_be_a64_shake_add_clo_ref(xa_air_v_callee_name(args), acc1)
    } else if (op == "h.const") {
        if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            cons(xa_air_v_op_arg1(head(args)).to_string(), acc)
        } else {
            acc
        }
    } else if (op == "h.arena.enter") {
        cons("rt_arena_enter", acc)
    } else if (op == "h.arena.exit") {
        cons("rt_arena_exit", cons("rt_arena_exit_mv", acc))
    } else if (op == "h.catch.enter") {
        cons("rt_err_catch_depth", acc)
    } else if ((op == "call.clo") || (op == "h.mv.call")) {
        cons("rt_call_clo", acc)
    } else if ((op == "l.alloc") || (op == "l.alloc.fill")) {
        cons("rt_alloc", cons("rt_alloc_slow", cons("rt_rem_slot", acc)))
    } else if (op == "l.store.wb") {
        cons("rt_rem_slot", acc)
    } else if ((op == "l.sdiv") || (op == "l.udiv") || (op == "l.srem") || (op == "l.urem")) {
        cons("rt_div_zero", acc)
    } else {
        acc
    }
}

/// Extract all runtime symbol references implied by one AIR terminator (tailcalls, catch-ret, traps, unreachable).
pub fn xa_be_a64_shake_fn_refs_term(tm: Val, acc: Val) -> Val {
    if tm.is_none() {
        acc
    } else {
        let op = xa_air_term_op(tm).to_string();
        let args = xa_air_term_args(tm);
        if ((op == "tailcall") || (op == "tailcall.u") || (op == "tailcall.rt")) {
            let cn = xa_air_v_callee_name(args);
            if (cn == "rt_f64_to_str_raw") {
                cons("rt_ryu_format", cons(cn, acc))
            } else {
                cons(cn, acc)
            }
        } else if (op == "tailcall.clo") {
            cons("rt_call_clo", acc)
        } else if (op == "h.catch-ret") {
            cons("rt_arena_unwind_to", cons("rt_unwind_return", acc))
        } else if (op == "trap") {
            if pairp(args) {
                let kind = xa_air_v_op_arg1(head(args)).to_string();
                cons((if (kind == "user") { "rt_b_error" } else { xa_be_a64_trap_label(kind) }), acc)
            } else {
                acc
            }
        } else if (op == "unreachable") {
            cons("rt_err_type", acc)
        } else {
            acc
        }
    }
}

/// Scan all instructions in a block and accumulate referenced runtime symbols.
pub fn xa_be_a64_shake_scan_insts(insts: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_be_a64_shake_scan_insts(insts, al_wrap((i + 1)), n, xa_be_a64_shake_fn_refs_inst(xa_air_v_inst_at(insts, i), acc))
    }
}

/// Scan all blocks and terminators of a function to gather outgoing runtime symbol references.
pub fn xa_be_a64_shake_scan_blks(blks: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let blk = xa_air_v_blk_at(blks, i);
        let insts = xa_air_blk_insts(blk);
        let __th_1 = acc;
        let __th_2 = xa_be_a64_shake_scan_insts(insts, 0, xa_air_v_ninsts(insts), __th_1);
        let __th_3 = xa_be_a64_shake_fn_refs_term(xa_air_blk_term(blk), __th_2);
        xa_be_a64_shake_scan_blks(blks, al_wrap((i + 1)), n, __th_3)
    }
}

/// Collect all runtime symbol references across every function in a module.
pub fn xa_be_a64_shake_scan_mod_fns(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        xa_be_a64_shake_scan_mod_fns(tail(fns), xa_be_a64_shake_scan_blks(xa_air_fn_blocks(head(fns)), 0, xa_air_v_nblks(xa_air_fn_blocks(head(fns))), acc))
    }
}

/// Map each `(entry ...)` alias of a runtime function back to its canonical function name.
pub fn xa_be_a64_shake_reg_aliases(aliases: Val, canon: Val, alias_m: Val) -> Val {
    if aliases.is_none() {
        alias_m
    } else {
        xa_be_a64_shake_reg_aliases(tail(aliases), canon, map_put(alias_m, head(aliases), canon))
    }
}

/// Index runtime functions by name and entry alias, and collect all `rt_err_*` handlers as permanent roots.
pub fn xa_be_a64_shake_build_rt_maps(fns: Val, fn_m: Val, alias_m: Val, always_acc: Val) -> Val {
    if fns.is_none() {
        vec![fn_m, alias_m, always_acc]
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        let aliases = xa_be_a64_fn_entry_aliases(xa_air_fn_attrs(fn_), None);
        let fn_m1 = map_put(fn_m, nm, fn_);
        let alias_m1 = xa_be_a64_shake_reg_aliases(aliases, nm, map_put(alias_m, nm, nm));
        let alw1 = if ((nm.len() >= 7) &&
                ((&nm[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_err_")) {
            cons(nm, always_acc)
        } else {
            always_acc
        };
        xa_be_a64_shake_build_rt_maps(tail(fns), fn_m1, alias_m1, alw1)
    }
}

/// BFS/worklist reachability closure over runtime functions starting from user/core/extra roots.
pub fn xa_be_a64_shake_worklist(wl: Val, visited: Val, alias_m: Val, fn_m: Val) -> Val {
    if wl.is_none() {
        visited
    } else {
        let sym_2 = head(wl);
        let rest = tail(wl);
        let cname = (if stringp(sym_2) { alias_m.get(sym_2) } else { None });
        if cname.is_none() {
            xa_be_a64_shake_worklist(rest, visited, alias_m, fn_m)
        } else if visited.contains_key(cname) {
            xa_be_a64_shake_worklist(rest, visited, alias_m, fn_m)
        } else {
            let visited1 = map_put(visited, cname, true);
            let fn_ = fn_m.get(cname);
            let blks = (if fn_.is_none() { None } else { xa_air_fn_blocks(fn_) });
            let refs = if blks.is_none() {
                None
            } else {
                xa_be_a64_shake_scan_blks(blks, 0, xa_air_v_nblks(blks), None)
            };
            xa_be_a64_shake_worklist(xa_rev_prepend(refs, rest), visited1, alias_m, fn_m)
        }
    }
}

/// Filter a runtime module's function list down to those marked reachable in `visited`.
pub fn xa_be_a64_shake_filter_fns(fns: Val, visited: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        xa_be_a64_shake_filter_fns(tail(fns), visited, (if visited.contains_key(xa_air_fn_name(fn_)) { cons(fn_, acc) } else { acc }))
    }
}

/// Tree-shake the AArch64 AIR runtime module, retaining only functions reachable from user code and core roots.
pub fn xa_be_a64_shake_rt_fns(user_lmod: Val, rt_mod: Val, extra_roots: Val) -> Val {
    let rt_fns = xa_air_mod_funcs(rt_mod);
    let maps = xa_be_a64_shake_build_rt_maps(rt_fns, HashMap::new(), HashMap::new(), None);
    let fn_m = nth(0, maps);
    let alias_m = nth(1, maps);
    let err_roots = nth(2, maps);
    let core_roots = vec![
        "rt_alloc_slow",
        "rt_gc_run",
        "rt_gc_copy",
        "rt_gc_scan_obj",
        "rt_gc_scan_range",
        "rt_gc_sweep_syms",
        "rt_gc_grow_for",
        "rt_intern_buf",
        "rt_b_string_to_symbol",
        "rt_str_alloc",
        "rt_sb_stack_err",
        "rt_div_zero",
        "rt_prim_oob",
        "rt_b_error",
        "rt_fatal_str",
        "rt_err_notfn",
        "rt_err_arity",
        "rt_err_arity_clo",
        "rt_err_type",
        "rt_err_i64_val",
        "rt_err_catch_depth"
    ];
    let u_refs = xa_be_a64_shake_scan_mod_fns(xa_air_mod_funcs(user_lmod), None);
    let wl0 = xa_rev_prepend(err_roots, xa_rev_prepend(core_roots, xa_rev_prepend(extra_roots, u_refs)));
    let visited = xa_be_a64_shake_worklist(wl0, HashMap::new(), alias_m, fn_m);
    let kept_fns = xa_be_a64_shake_filter_fns(rt_fns, visited, None);
    xa_air_mk_mod(xa_air_mod_name(rt_mod), xa_air_mod_data(rt_mod), kept_fns, xa_air_mod_attrs(rt_mod))
}

/// Map referenced builtin closure labels to their underlying runtime implementation function labels.
pub fn xa_be_a64_collect_bclo_flbls(refs: Val, bclo_tbl: Val, acc: Val) -> Val {
    if refs.is_none() {
        acc
    } else {
        let ent = bclo_tbl.get(head(refs));
        if ent.is_none() {
            xa_be_a64_collect_bclo_flbls(tail(refs), bclo_tbl, acc)
        } else {
            xa_be_a64_collect_bclo_flbls(tail(refs), bclo_tbl, cons(nth(0, ent), acc))
        }
    }
}

/// Deduplicate a list of builtin closure labels while preserving first-seen order.
pub fn xa_be_a64_merge_bclos_loop(xs: Val, seen: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let x = head(xs);
        if (!seen.contains_key(x)) {
            xa_be_a64_merge_bclos_loop(tail(xs), map_put(seen, x, true), cons(x, acc))
        } else {
            xa_be_a64_merge_bclos_loop(tail(xs), seen, acc)
        }
    }
}

/// Union and deduplicate two lists of referenced builtin closure labels.
pub fn xa_be_a64_merge_bclos(a: Val, b: Val) -> Val {
    xa_be_a64_merge_bclos_loop(xa_append_fast(a, b), HashMap::new(), None)
}

/// Insert every `'lbl` definition from an AArch64 code/data form list into a symbol set.
pub fn xa_be_a64_collect_lbls_into(forms: Val, tbl: Val) -> Val {
    if forms.is_none() {
        tbl
    } else {
        let f = head(forms);
        if (pairp(f) && al_eq(head(f), sym("lbl")) && (!((nth(1, f)).is_none()))) {
            xa_be_a64_collect_lbls_into(tail(forms), map_put(tbl, nth(1, f), true))
        } else {
            xa_be_a64_collect_lbls_into(tail(forms), tbl)
        }
    }
}

/// Assemble the required runtime shaker roots for `_start`/trampolines, builtin closures, quotes/bigints, and optional JIT
/// (`rt_w2p_alloc_vec_nil` and `rt_rem_slot` build a quoted vector too wide for init-frame staging in place).
pub fn xa_be_a64_extra_roots(cmod0c: Val, bclo_flbls: Val, uses_jit_p: Val) -> Val {
    xa_be_a64_extra_roots_opts(cmod0c, bclo_flbls, uses_jit_p, None)
}

/// Remove only generic CLI roots, keeping the original order and preserving independent closure roots.
// local
fn xa_be_a64_custom_cli_roots(roots: Val, generic: Val, acc: Val) -> Val {
    if roots.is_none() {
        reverse(acc)
    } else {
        let root = head(roots);
        xa_be_a64_custom_cli_roots(tail(roots), generic, (if al_truthy(&(xa_be_a64_in_list_p(root, generic))) { acc } else { cons(root, acc) }))
    }
}

/// Keep generic CLI roots for general-purpose and ACR dispatchers, not for proven custom CLI ELFs.
// local
fn xa_be_a64_extra_roots_opts(cmod0c: Val, bclo_flbls: Val, uses_jit_p: Val, cli_main_p: Val) -> Val {
    let startup = vec![
        "rt_gc_run",
        "rt_intern_buf",
        "rt_err_notfn",
        "rt_err_arity",
        "rt_err_arity_clo",
        "rt_err_type",
        "rt_err_i64_val",
        "rt_err_catch_depth",
        "rt_err_not_vec",
        "rt_fatal_str",
        "rt_b_vec",
        "rt_rem_slot",
        "rt_arena_unwind_to",
        "rt_arena_unwind_to_depth",
        "rt_sigaction_ign_pipe",
        "rt_init_main_stk",
        "rt_w1s_init_heap",
        "rt_freeze_const_globals",
        "rt_find_export",
        "rt_b_format_sexp",
        "rt_write_cstr",
        "rt_b_string_to_number",
        "rt_w1s_str_from_cstr",
        "rt_b_cons",
        "rt_b_reverse",
        "rt_b_parse_lisp",
        "rt_cli_args_list",
        "rt_b_car",
        "rt_b_cdr",
        "rt_apply_list",
        "rt_sb_stack_err",
        "rt_cli_file_arg",
        "rt_cli_aln_file_arg",
        "rt_cli_aln_manifest",
        "rt_cli_env_telemetry",
        "rt_cli_validate_flags",
        "rt_cli_run_repl",
        "rt_cli_run_comp_daemon",
        "rt_cli_emit_result",
        "rt_print_profile"
    ];
    let base_roots = if al_truthy(&(cli_main_p)) {
        xa_be_a64_custom_cli_roots(startup, cons("rt_b_cdr", xa_air_m4b_generic_cli_roots()), None)
    } else {
        startup
    };
    let jit_roots = if al_truthy(&(uses_jit_p)) {
        cons(
            "rt_sandbox_worker_main",
            cons("rt_w2s_jit_cli_exec", cons("rt_w2s_jit_cli_cleanup", base_roots))
        )
    } else {
        base_roots
    };
    let r0 = xa_rev_prepend(bclo_flbls, jit_roots);
    let r1 = (if xa_cmod_xcmbigord(cmod0c).is_none() { r0 } else { cons("rt_cstr_to_num", r0) });
    let r2 = xa_air_rt_scan_quos_roots(xa_cmod_xcmquos(cmod0c), None, r1);
    r2
}

/// Build compact AArch64 ELF shaker roots plus exact user+init+bclo list `u-all`, returning `(roots . u-all)`.
// local
fn xa_be_a64_extra_roots_compact(cmod0c: Val, u_refs: Val, bclo_refs0: Val, bclo_flbls: Val, uses_jit_p: Val, cli_main_p: Val) -> Val {
    let dd_p = al_or(
        xa_air_rt_in_list_p("rt_b_cli_args", u_refs),
        || xa_air_rt_in_list_p("rt_clo_cli_args", bclo_refs0)
    );
    let init_q = xa_air_rt_scan_quos_roots(
        xa_cmod_xcmquos(cmod0c),
        None,
        (if xa_cmod_xcmbigord(cmod0c).is_none() { None } else { vec!["rt_cstr_to_num"] })
    );
    let u_all = xa_append_fast(bclo_flbls, init_q);
    let sb = xa_air_m4b_static_rt_roots_compact(dd_p);
    let gen = cons("rt_b_string_to_number", cons("rt_b_car", cons("rt_b_cdr", xa_air_m4b_generic_cli_roots())));
    let r0 = (if al_truthy(&(cli_main_p)) { sb } else { xa_rev_prepend(gen, sb) });
    let r1 = if al_truthy(&(uses_jit_p)) {
        cons("rt_sandbox_worker_main", cons("rt_w2s_jit_cli_exec", cons("rt_w2s_jit_cli_cleanup", r0)))
    } else {
        r0
    };
    cons(xa_rev_prepend(u_all, r1), u_all)
}

/// Emit minimal exit/ret/branch stubs for shaken-out JIT/CLI/alias entries referenced in `ref-m` (nil = emit all).
// local
fn xa_be_a64_unused_jit_cli_stubs_live(rt_mod: Val, ref_m: Val) -> Val {
    let fns = xa_air_mod_funcs(rt_mod);
    let s0 = if ((xa_air_rt_find_fn(fns, "rt_sandbox_worker_main")).is_none() &&
            (ref_m.is_none() || al_truthy(&(xa_sb_has_p("rt_sandbox_worker_main", ref_m))))) {
        vec![
            vec![sym("lbl"), "rt_sandbox_worker_main"],
            vec![sym("movz"), 0, 1, 0],
            vec![sym("movz"), 8, 94, 0],
            vec![sym("svc"), 0]
        ]
    } else {
        None
    };
    let s1 = if ((xa_air_rt_find_fn(fns, "rt_w2s_jit_cli_exec")).is_none() &&
            (xa_air_rt_find_fn(fns, "rt_aot_jit_cli_exec")).is_none() &&
            (ref_m.is_none() || al_truthy(&(xa_sb_has_p("rt_w2s_jit_cli_exec", ref_m))))) {
        cons(
            vec![sym("lbl"), "rt_w2s_jit_cli_exec"],
            cons(vec![sym("movz"), 0, 1, 0], cons(vec![sym("movz"), 8, 94, 0], cons(vec![sym("svc"), 0], s0)))
        )
    } else {
        s0
    };
    let s2 = if ((xa_air_rt_find_fn(fns, "rt_w2s_jit_cli_cleanup")).is_none() &&
            (ref_m.is_none() || al_truthy(&(xa_sb_has_p("rt_w2s_jit_cli_cleanup", ref_m))))) {
        cons(vec![sym("lbl"), "rt_w2s_jit_cli_cleanup"], cons(vec![sym("ret")], s1))
    } else {
        s1
    };
    let alts = xa_append_fast(xa_air_rt_standalone_jit_alts(), xa_air_rt_zero_stub_alts());
    xa_be_a64_standalone_jit_stubs_live(alts, fns, ref_m, HashMap::new(), s2)
}

/// Emit minimal exit/ret stubs for `rt_sandbox_worker_main` / `rt_w2s_jit_cli_*` when JIT was shaken out.
pub fn xa_be_a64_unused_jit_cli_stubs(rt_mod: Val) -> Val {
    xa_be_a64_unused_jit_cli_stubs_live(rt_mod, None)
}

/// Collect all string relocation target labels from one AArch64 chunk relocation list `rels` into `m`.
// local
fn xa_be_a64_collect_rels_lbls(rels: Val, m: Val) -> Val {
    if rels.is_none() {
        m
    } else {
        let lbl = nth(2, head(rels));
        xa_be_a64_collect_rels_lbls(tail(rels), (if stringp(lbl) { xa_sb_put(lbl, true, m) } else { m }))
    }
}

/// Collect all string relocation target labels across packed AArch64 code chunks `chunks` into `m`.
// local
fn xa_be_a64_collect_chunks_rel_lbls(chunks: Val, m: Val) -> Val {
    if chunks.is_none() {
        m
    } else {
        xa_be_a64_collect_chunks_rel_lbls(tail(chunks), xa_be_a64_collect_rels_lbls(nth(2, head(chunks)), m))
    }
}

/// Collect all string target labels referenced by `(addr lbl)` entries in AArch64 user data `udata` into `m`.
// local
fn xa_be_a64_collect_udata_lbls(udata: Val, m: Val) -> Val {
    if udata.is_none() {
        m
    } else {
        let it = head(udata);
        if (pairp(it) && al_eq(head(it), sym("addr")) && stringp(nth(1, it))) {
            xa_be_a64_collect_udata_lbls(tail(udata), xa_sb_put(nth(1, it), true, m))
        } else {
            xa_be_a64_collect_udata_lbls(tail(udata), m)
        }
    }
}

/// True when AArch64 runtime `.data` label `nm` must be retained for `live-lbls`.
// local
fn xa_be_a64_rt_data_keep_lbl_p(nm: Val, live_lbls: Val) -> Val {
    al_or(
        xa_sb_has_p(nm, live_lbls),
        || al_or(
            xa_rt_bss_buffer_p(nm),
            || (
                (nm == "rt_jit_symtab") ||
                (
                    (nm.len() >= 7) &&
                    ((&nm[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_clo_")
                )
            )
        )
    )
}

/// Merge an incoming AArch64 alignment directive `it` onto `pend-align`, keeping `'align16` over `'align8`.
// local
fn xa_be_a64_merge_align(pend_align: Val, it: Val) -> Val {
    if ((!pend_align.is_none()) && al_eq(head(pend_align), sym("align16"))) {
        pend_align
    } else {
        it
    }
}

/// Shake canonical AArch64 runtime `.data` directives `xs` against referenced label map `live-lbls`, always preserving
/// the GC root range (`a64_static_roots_start`/`rt_static_roots_start..rt_static_roots_end`), the 416-byte `--gc-size`
/// anchor block (`rt_cli_argc..rt_peer_lock`), `rt_clo_*` closures, and `rt_jit_symtab`.
// local
fn xa_be_a64_shake_rt_data_loop(xs: Val, live_lbls: Val, pin: Val, keep: Val, pend_align: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let it = head(xs);
        let op = (if pairp(it) { head(it) } else { None });
        if (al_eq(op, sym("align8")) || al_eq(op, sym("align16"))) {
            if (!pin.is_none()) {
                xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, pin, keep, None, cons(it, acc))
            } else {
                xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, None, keep, xa_be_a64_merge_align(pend_align, it), acc)
            }
        } else if al_eq(op, sym("lbl")) {
            let nm = nth(1, it);
            let acc_a = (if pend_align.is_none() { acc } else { cons(pend_align, acc) });
            if al_eq(pin, sym("roots")) {
                if (nm == "rt_static_roots_end") {
                    xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, None, None, None, cons(it, acc_a))
                } else {
                    xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, sym("roots"), true, None, cons(it, acc_a))
                }
            } else if al_eq(pin, sym("semi")) {
                if (nm == "rt_peer_lock") {
                    xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, None, true, None, cons(it, acc_a))
                } else {
                    xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, sym("semi"), true, None, cons(it, acc_a))
                }
            } else if ((nm == "a64_static_roots_start") || (nm == "rt_static_roots_start")) {
                xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, sym("roots"), true, None, cons(it, acc_a))
            } else if (nm == "rt_cli_argc") {
                xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, sym("semi"), true, None, cons(it, acc_a))
            } else if al_truthy(&(xa_be_a64_rt_data_keep_lbl_p(nm, live_lbls))) {
                xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, None, true, None, cons(it, acc_a))
            } else {
                xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, None, None, None, acc)
            }
        } else if al_truthy(&(keep)) {
            xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, pin, true, pend_align, cons(it, acc))
        } else {
            xa_be_a64_shake_rt_data_loop(tail(xs), live_lbls, pin, None, pend_align, acc)
        }
    }
}

/// Assemble AArch64 static runtime `.data` shaken directly by referenced label map `live-lbls` (full layout for JIT hosts).
// local
fn xa_be_a64_rt_data_shaken(bclo_refs: Val, jit_syms: Val, live_lbls: Val) -> Val {
    let base = xa_be_a64_rt_data_for_opts(bclo_refs, jit_syms);
    if ((!jit_syms.is_none()) || live_lbls.is_none()) {
        base
    } else {
        xa_be_a64_shake_rt_data_loop(base, live_lbls, None, None, None, None)
    }
}

/// Route original ABI entries to retained standalone alternatives when absent from `fns` and referenced in `ref-m`.
// local
fn xa_be_a64_standalone_jit_stubs_live(alts: Val, fns: Val, ref_m: Val, seen: Val, acc: Val) -> Val {
    if alts.is_none() {
        acc
    } else {
        let edge = head(alts);
        let orig = head(edge);
        let alt = tail(edge);
        let emit_p = if (!(al_truthy(&(xa_sb_has_p(orig, seen))))) {
            if al_truthy(&((if ref_m.is_none() { true } else { xa_sb_has_p(orig, ref_m) }))) {
                if al_truthy(&(xa_air_rt_find_fn(fns, alt))) {
                    (!(al_truthy(&(xa_air_rt_find_fn(fns, orig)))))
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let next = if al_truthy(&(emit_p)) {
            cons(vec![sym("lbl"), orig], cons(vec![sym("b"), alt], acc))
        } else {
            acc
        };
        let seen1 = (if al_truthy(&(emit_p)) { xa_sb_put(orig, true, seen) } else { seen });
        xa_be_a64_standalone_jit_stubs_live(tail(alts), fns, ref_m, seen1, next)
    }
}

/// Route the original ABI entries to retained standalone alternatives when the original entry is absent from `fns`.
// local
fn xa_be_a64_standalone_jit_stubs(alts: Val, fns: Val, acc: Val) -> Val {
    xa_be_a64_standalone_jit_stubs_live(alts, fns, None, HashMap::new(), acc)
}

/// Insert a chunk's string symbol definitions into a defined-label lookup set.
pub fn xa_be_a64_collect_sdefs_into(sdefs: Val, tbl: Val) -> Val {
    if sdefs.is_none() {
        tbl
    } else {
        xa_be_a64_collect_sdefs_into(tail(sdefs), map_put(tbl, head(head(sdefs)), true))
    }
}

/// Gather all string symbol definitions across a list of packed code chunks.
pub fn xa_be_a64_collect_chunks_lbls(chunks: Val, tbl: Val) -> Val {
    if chunks.is_none() {
        tbl
    } else {
        xa_be_a64_collect_chunks_lbls(tail(chunks), xa_be_a64_collect_sdefs_into(nth(3, head(chunks)), tbl))
    }
}

/// Route original ABI entries to retained standalone alternatives using O(1) membership map `names-m` and `ref-m`.
// local
fn xa_be_a64_standalone_jit_stubs_live_m(alts: Val, names_m: Val, ref_m: Val, seen: Val, acc: Val) -> Val {
    if alts.is_none() {
        acc
    } else {
        let edge = head(alts);
        let orig = head(edge);
        let alt = tail(edge);
        let emit_p = if (!(al_truthy(&(xa_sb_has_p(orig, seen))))) {
            if al_truthy(&((if ref_m.is_none() { true } else { xa_sb_has_p(orig, ref_m) }))) {
                if al_truthy(&(xa_sb_has_p(alt, names_m))) {
                    (!(al_truthy(&(xa_sb_has_p(orig, names_m)))))
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let next = if al_truthy(&(emit_p)) {
            cons(vec![sym("lbl"), orig], cons(vec![sym("b"), alt], acc))
        } else {
            acc
        };
        let seen1 = (if al_truthy(&(emit_p)) { xa_sb_put(orig, true, seen) } else { seen });
        xa_be_a64_standalone_jit_stubs_live_m(tail(alts), names_m, ref_m, seen1, next)
    }
}

/// Unused JIT CLI stubs and standalone forwarding stubs from O(1) kept-routine map `names-m`, filtered by `ref-m`.
// local
fn xa_be_a64_unused_jit_cli_stubs_live_m(names_m: Val, ref_m: Val) -> Val {
    let s0 = if ((!(al_truthy(&(xa_sb_has_p("rt_sandbox_worker_main", names_m))))) &&
            (ref_m.is_none() || al_truthy(&(xa_sb_has_p("rt_sandbox_worker_main", ref_m))))) {
        vec![
            vec![sym("lbl"), "rt_sandbox_worker_main"],
            vec![sym("movz"), 0, 1, 0],
            vec![sym("movz"), 8, 94, 0],
            vec![sym("svc"), 0]
        ]
    } else {
        None
    };
    let s1 = if ((!(al_truthy(&(xa_sb_has_p("rt_w2s_jit_cli_exec", names_m))))) &&
            (!(al_truthy(&(xa_sb_has_p("rt_aot_jit_cli_exec", names_m))))) &&
            (ref_m.is_none() || al_truthy(&(xa_sb_has_p("rt_w2s_jit_cli_exec", ref_m))))) {
        cons(
            vec![sym("lbl"), "rt_w2s_jit_cli_exec"],
            cons(vec![sym("movz"), 0, 1, 0], cons(vec![sym("movz"), 8, 94, 0], cons(vec![sym("svc"), 0], s0)))
        )
    } else {
        s0
    };
    let s2 = if ((!(al_truthy(&(xa_sb_has_p("rt_w2s_jit_cli_cleanup", names_m))))) &&
            (ref_m.is_none() || al_truthy(&(xa_sb_has_p("rt_w2s_jit_cli_cleanup", ref_m))))) {
        cons(vec![sym("lbl"), "rt_w2s_jit_cli_cleanup"], cons(vec![sym("ret")], s1))
    } else {
        s1
    };
    let alts = xa_append_fast(xa_air_rt_standalone_jit_alts(), xa_air_rt_zero_stub_alts());
    xa_be_a64_standalone_jit_stubs_live_m(alts, names_m, ref_m, HashMap::new(), s2)
}

/// Filter label list `ks` to those registered in builtin closure table `bclo-tbl`.
// local
fn xa_be_a64_bclo_filter(ks: Val, bclo_tbl: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_be_a64_bclo_filter(tail(ks), bclo_tbl, (if al_truthy(&(xa_sb_has_p(head(ks), bclo_tbl))) { cons(head(ks), acc) } else { acc }))
    }
}

/// Insert each builtin closure's target function label from `bclo-refs` via `bclo-tbl` into label map `m`.
// local
fn xa_be_a64_add_bclo_flbls(bclo_refs: Val, bclo_tbl: Val, m: Val) -> Val {
    if bclo_refs.is_none() {
        m
    } else {
        let ent = xa_sb_get_val(head(bclo_refs), bclo_tbl);
        xa_be_a64_add_bclo_flbls(tail(bclo_refs), bclo_tbl, (if pairp(ent) { xa_sb_put(head(ent), true, m) } else { m }))
    }
}

/// Compile the shaken runtime, synthesize `xa_init_program` and JIT symtab, and link user+runtime+top chunks into ELF64.
pub fn xa_be_a64_finish_elf_from_user_opts(u_chunks: Val, top_chunks: Val, cmod0c: Val, uses_jit_p: Val, bclo_refs0: Val, rt_pr: Val, top_fn: Val, fn_lbl_map0: Val) -> Val {
    let bclo_tbl = xa_air_rt_bclo_table();
    let raw_p = (pairp(rt_pr) && (pairp(tail(rt_pr)) && pairp(tail(tail(rt_pr)))));
    let rt_mod = (if al_truthy(&(raw_p)) { None } else { head(rt_pr) });
    let rt_fn_lbl_map = (if al_truthy(&(raw_p)) { nth(3, rt_pr) } else { tail(rt_pr) });
    let rt_mod_data = (if al_truthy(&(raw_p)) { head(rt_pr) } else { xa_air_mod_data(rt_mod) });
    let rt_dm = xa_be_a64_build_data_map_loop(rt_mod_data, HashMap::new());
    let cmod0p = xa_air_preintern_data_loop(rt_mod_data, cmod0c);
    let rt_res = if al_truthy(&(raw_p)) {
        xa_be_a64_compile_full_rt_packed(nth(1, rt_pr), nth(2, rt_pr), rt_fn_lbl_map, rt_dm, cmod0p)
    } else {
        xa_be_a64_compile_mod_packed_par(xa_air_mod_funcs(rt_mod), rt_fn_lbl_map, rt_dm, cmod0p, None, None)
    };
    let rt_pl = (if al_truthy(&(xa_air_err_p(rt_res))) { panic!("{}", tail(rt_res)) } else { tail(rt_res) });
    let rt_chunks = nth(0, rt_pl);
    let cmod1 = xa_be_a64_cmod_reset_code(nth(1, rt_pl));
    let ipr = xa_be_a64_init_program_ir(cmod1, top_fn, fn_lbl_map0);
    let modf = head(ipr);
    let init_ir = tail(ipr);
    let udata = xa_be_a64_x86data_to_a64_loop(xa_build_user_data_pooled(modf), None);
    let rt_names_m = if ((!al_truthy(&(uses_jit_p))) && al_truthy(&(raw_p))) {
        xa_air_rt_rform_names_map(nth(1, rt_pr), HashMap::new())
    } else {
        None
    };
    let cli_main_p = (if (!al_truthy(&(uses_jit_p))) { xa_air_m4b_main_export_p(cmod0c) } else { None });
    let rt_refs0 = if al_truthy(&(uses_jit_p)) {
        None
    } else {
        {
            let __th_1 = xa_be_a64_collect_chunks_rel_lbls(u_chunks, HashMap::new());
            let __th_2 = xa_be_a64_collect_chunks_rel_lbls(top_chunks, __th_1);
            let __th_3 = xa_be_a64_collect_chunks_rel_lbls(rt_chunks, __th_2);
            let __th_4 = xa_obj_a64_collect_ref_lbls(init_ir, __th_3);
            xa_be_a64_collect_udata_lbls(udata, __th_4)
        }
    };
    let bclo_refs_f = (if al_truthy(&(uses_jit_p)) { map_keys(bclo_tbl) } else { (if al_truthy(&(raw_p)) { xa_be_a64_merge_bclos(bclo_refs0, xa_be_a64_merge_bclos(xa_be_a64_bclo_filter(map_keys(rt_refs0), bclo_tbl, None), xa_air_rt_bclo_refs_from_fn_lists(None, rt_mod_data, modf, bclo_tbl))) } else { xa_be_a64_merge_bclos(xa_be_a64_merge_bclos(bclo_refs0, xa_air_rt_collect_bclo_refs(rt_mod, cmod0c)), xa_air_rt_collect_bclo_refs(None, modf)) }) });
    let rt_refs = if al_truthy(&(uses_jit_p)) {
        None
    } else {
        xa_be_a64_add_bclo_flbls(bclo_refs_f, bclo_tbl, rt_refs0)
    };
    let shani_p = if al_truthy(&(uses_jit_p)) {
        uses_jit_p
    } else {
        xa_sb_has_p("rt_sha256_blocks_shani", rt_refs)
    };
    let crc32c_p = (if al_truthy(&(uses_jit_p)) { uses_jit_p } else { xa_sb_has_p("rt_crc32c_hw", rt_refs) });
    let gc_p = if al_truthy(&(uses_jit_p)) {
        uses_jit_p
    } else {
        al_or(
            xa_sb_has_p("rt_gc_entry", rt_refs),
            || if al_truthy(&(raw_p)) {
                xa_sb_has_p("rt_gc_run", rt_names_m)
            } else {
                (!((xa_air_rt_find_fn(xa_air_mod_funcs(rt_mod), "rt_gc_run")).is_none()))
            }
        )
    };
    let try_p = if al_truthy(&(uses_jit_p)) {
        uses_jit_p
    } else {
        al_or(xa_sb_has_p("rt_b_xa_try", rt_refs), || xa_sb_has_p("rt_try_catch", rt_refs))
    };
    let catch_p = if (!al_truthy(&(try_p))) {
        al_or(
            xa_sb_has_p("rt_catch_barrier", rt_refs),
            || al_or(xa_sb_has_p("rt_unwind_return", rt_refs), || xa_sb_has_p("rt_bad_ret", rt_refs))
        )
    } else {
        None
    };
    let clone_p = (if al_truthy(&(uses_jit_p)) { uses_jit_p } else { xa_sb_has_p("rt_clone_thread", rt_refs) });
    let sblj_p = if al_truthy(&(uses_jit_p)) {
        uses_jit_p
    } else {
        if al_truthy(&(try_p)) {
            try_p
        } else {
            al_or(xa_sb_has_p("rt_sb_longjmp", rt_refs), || xa_sb_has_p("rt_jit_invoke_tramp", rt_refs))
        }
    };
    let tguard_p = if al_truthy(&(uses_jit_p)) {
        uses_jit_p
    } else {
        al_or(xa_sb_has_p("rt_tail_guard", rt_refs), || xa_sb_has_p("rt_tail_guard_chk", rt_refs))
    };
    let cvec_p = (if al_truthy(&(uses_jit_p)) { uses_jit_p } else { xa_sb_has_p("rt_call_clo_vec", rt_refs) });
    let dd_p = if al_truthy(&(uses_jit_p)) {
        uses_jit_p
    } else {
        al_or(
            if al_truthy(&(raw_p)) {
                xa_sb_has_p("rt_b_cli_args", rt_names_m)
            } else {
                (!((xa_air_rt_find_fn(xa_air_mod_funcs(rt_mod), "rt_b_cli_args")).is_none()))
            },
            || xa_air_rt_in_list_p("rt_clo_cli_args", bclo_refs_f)
        )
    };
    let tramp_only = xa_be_a64_trampoline_ir_shaken_ext(cli_main_p, dd_p, gc_p, try_p, catch_p, clone_p, sblj_p, uses_jit_p, tguard_p, cvec_p, shani_p, crc32c_p);
    let stub_refs = (if al_truthy(&(uses_jit_p)) { None } else { xa_obj_a64_collect_ref_lbls(tramp_only, rt_refs) });
    let jit_stubs = (if al_truthy(&(uses_jit_p)) { None } else { (if al_truthy(&(raw_p)) { xa_be_a64_unused_jit_cli_stubs_live_m(rt_names_m, stub_refs) } else { xa_be_a64_unused_jit_cli_stubs_live(rt_mod, stub_refs) }) });
    let pfx_ir = xa_append_fast(tramp_only, jit_stubs);
    let pfx_chunk = xa_be_a64_stream_finish_chunk(xa_be_a64_stream_add_fn_ir(pfx_ir, 0, xa_be_a64_stream_new(0, None)));
    let init_chunk = xa_be_a64_stream_finish_chunk(xa_be_a64_stream_add_fn_ir(init_ir, 0, xa_be_a64_stream_new(0, None)));
    let jit_syms = if al_truthy(&(uses_jit_p)) {
        {
            let rt_data0 = xa_be_a64_rt_data_for_opts(bclo_refs_f, None);
            let def_lbls = {
                let __th_1 = map_put(HashMap::new(), "xa_bss_base", true);
                let __th_2 = xa_be_a64_collect_sdefs_into(nth(3, pfx_chunk), __th_1);
                let __th_3 = xa_be_a64_collect_chunks_lbls(rt_chunks, __th_2);
                xa_be_a64_collect_lbls_into(rt_data0, __th_3)
            };
            xa_air_rt_filter_defined_syms(xa_air_rt_jit_syms_from(rt_fn_lbl_map), def_lbls, None)
        }
    } else {
        None
    };
    let code_chunks = cons(pfx_chunk, xa_append_fast(rt_chunks, xa_append_fast(u_chunks, cons(init_chunk, top_chunks))));
    let live_lbls = if al_truthy(&(uses_jit_p)) {
        None
    } else {
        xa_be_a64_collect_chunks_rel_lbls(vec![pfx_chunk, init_chunk], rt_refs)
    };
    let rt_data = xa_be_a64_rt_data_shaken(bclo_refs_f, jit_syms, live_lbls);
    let jit_note_p = if al_truthy(&(uses_jit_p)) {
        xa_str_in_list_p("xa-jit-compile", xa_export_names_for(modf))
    } else {
        None
    };
    xa_dwarf_a64_link(modf, code_chunks, rt_data, udata, jit_note_p)
}

/// Link compiled user chunks into an AArch64 ELF64 binary with no separate post-init top chunks.
pub fn xa_be_a64_finish_elf_from_user(u_chunks: Val, cmod0c: Val, uses_jit_p: Val, bclo_refs0: Val, rt_pr: Val, top_fn: Val, fn_lbl_map0: Val) -> Val {
    xa_be_a64_finish_elf_from_user_opts(u_chunks, None, cmod0c, uses_jit_p, bclo_refs0, rt_pr, top_fn, fn_lbl_map0)
}

/// Merge the top-init fused worker result into the main AArch64 fused payload while keeping its code chunks separate.
pub fn xa_be_a64_merge_top_fused(top_res: Val, mpl: Val, new_id: Val) -> Val {
    if top_res.is_none() {
        vec![None, nth(1, mpl), nth(2, mpl), nth(3, mpl), nth(4, mpl)]
    } else if al_truthy(&(xa_air_err_p(top_res))) {
        panic!("{}", tail(top_res));
    } else {
        let cmod = nth(1, mpl);
        let m2 = xa_be_a64_par_merge_fused_res(
            vec![top_res],
            0,
            1,
            cmod,
            new_id,
            None,
            reverse(nth(2, mpl)),
            nth(3, mpl),
            nth(4, mpl),
            xa_cmod_xcmsyms(cmod),
            xa_cmod_xcmsymord(cmod),
            xa_cmod_xcmstrs(cmod),
            xa_cmod_xcmstrord(cmod),
            xa_cmod_xcmbigs(cmod),
            xa_cmod_xcmbigord(cmod),
            xa_cmod_xcmquos(cmod),
            xa_cmod_xcmdata(cmod)
        );
        if al_truthy(&(xa_air_err_p(m2))) {
            panic!("{}", tail(m2));
        } else {
            tail(m2)
        }
    }
}

/// Select the full raw runtime for JIT, or compactly shake with full module/export/profile context,
/// returning raw `(rt-data rforms sigs lbl-map)` so workers lower and compile in one fused parallel wave.
// local
fn xa_be_a64_elf_rt_plan_ext(uses_jit_p: Val, refs: Val, u_all: Val, roots: Val, bclo_refs: Val, cmod: Val, cli_main_p: Val, daemon_p: Val) -> Val {
    if al_truthy(&(uses_jit_p)) {
        xa_air_rt_full_raw_and_lbl_map_for("aarch64")
    } else {
        let extra_roots = if al_truthy(&(cli_main_p)) {
            roots
        } else {
            xa_air_m4b_unbacked_jit_roots(refs, bclo_refs, roots, true)
        };
        let all_zero_p = (if (!al_truthy(&(cli_main_p))) { xa_air_m4b_exports_all_zero_p(cmod) } else { None });
        let has_repl_p = (if (!al_truthy(&(cli_main_p))) { xa_air_m4b_exports_has_repl_step_p(cmod) } else { None });
        let alts = xa_air_rt_compact_elf_alts_ext(
            refs,
            u_all,
            extra_roots,
            daemon_p,
            cmod,
            cli_main_p,
            all_zero_p,
            has_repl_p
        );
        let link_mode = cons(sym("compact"), alts);
        let raw = xa_air_rt_shaken_raw_from_refs_opts("aarch64", refs, extra_roots, link_mode, None);
        let names = xa_air_rt_rform_names_map(nth(1, raw), HashMap::new());
        if (al_truthy(&(xa_sb_has_p("rt_b_xa_jit_sandbox_isolated", names))) &&
            (!(al_truthy(&(xa_sb_has_p("rt_sandbox_worker_main", names)))))) {
            xa_air_rt_shaken_raw_from_refs_opts(
                "aarch64",
                refs,
                cons("rt_sandbox_worker_main", extra_roots),
                link_mode,
                None
            )
        } else {
            raw
        }
    }
}

/// Select the full raw runtime for JIT. Otherwise trim routines and data, preserving the diagnostics
/// of unbacked JIT calls and adding a worker entry only if its launching routine is reachable.
// local
fn xa_be_a64_elf_rt_plan(uses_jit_p: Val, refs: Val, roots: Val, bclo_refs: Val, daemon_p: Val) -> Val {
    xa_be_a64_elf_rt_plan_ext(uses_jit_p, refs, None, roots, bclo_refs, None, None, daemon_p)
}

/// End-to-end Linux AArch64 static ELF64 compiler from Alien AST forms (fused parallel pipeline for >=64 defs)
/// honoring `--profile` (per-function fids, no inlining), `--check-contracts`, and `--trace`.
// !caps: (!jit !io !try)
pub fn xa_be_a64_build_elf_from_air_opts(forms: Val, caps_str: Val, shk: Val, prof: Val, pure: Val, o2: Val, contracts: Val, trace_fn: Val) -> Val {
    xa_be_a64_build_elf_from_cmod(xa_be_a64_cmod_with_dotprod(
        xa_be_a64_cmod_with_lse(
            xa_air_prep_cmod_opts(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, true),
            xa_be_a64_cli_lse_p()
        ),
        xa_be_a64_cli_dotprod_p()
    ), prof)
}

/// Compile the prepared module `cmod` (profiling with `prof`) into a Linux AArch64 static ELF64 image, through the
/// fused parallel pipeline for >=64 definitions.
// !caps: (!jit !io !try)
pub fn xa_be_a64_build_elf_from_cmod(cmod: Val, prof: Val) -> Val {
    xa_be_a64_build_elf_from_cmod_tgt(xa_be_a64_cmod_with_tgt(cmod), prof)
}

/// `cmod` naming the AArch64 Linux target when its options name none, so target checks made while lowering (such as
/// the raw `f64` argument register budget of xa-air-l-rcc-fp-cap) see the ISA being compiled.
pub fn xa_be_a64_cmod_with_tgt(cmod: Val) -> Val {
    let mo = xa_cmod_mt_opts(cmod);
    if (pairp(mo) && (!((nth(0, mo)).is_none()))) {
        cmod
    } else {
        xa_cmod_set_cflags(
            cmod,
            xa_cflags_with_mt(
                xa_cmod_cflags(cmod),
                cons(
                    xa_tgt_lookup("aarch64-linux"),
                    (if pairp(mo) { tail(mo) } else { vec![None, None, "", 0, 0] })
                )
            )
        )
    }
}

/// Worker of `xa-be-a64-build-elf-from-cmod` on a module that names its target.
// !caps: (!jit !io !try)
pub fn xa_be_a64_build_elf_from_cmod_tgt(cmod0: Val, prof: Val) -> Val {
    let verify_ir = xa_cli_verify_ir_p();
    let top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0);
    let n_f0 = al_wrap((xa_list_len(xa_cmod_xcmfunord(cmod0)) + xa_list_len(xa_cmod_xcmtops(cmod0))));
    let fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
    let sb = xa_cmod_sandbox_p(cmod0);
    let bclo_tbl = xa_air_rt_bclo_table();
    if ((!(al_eq(prof, sym("o0")))) &&
        verify_ir.is_none() &&
        sb.is_none() &&
        (n_f0 >= 64) &&
        xa_air_wproof_module_proposals_p(cmod0).is_none()) {
        let sr = xa_air_l_scan_cmod(cmod0, top_fn, None);
        if al_truthy(&(xa_air_err_p(sr))) {
            panic!("{}", tail(sr));
        } else {
            let fn_lbl_mapp = xa_air_add_scan_def_lbls(sr, fn_lbl_map0);
            let fn_sigs = nth(0, tail(sr));
            let d_sp = xa_air_split_top_defs(nth(1, tail(sr)), top_fn, None, None);
            let defs = head(d_sp);
            let top_defs = tail(d_sp);
            let n_defs = xa_list_len(defs);
            let nworkers = (if (n_f0 >= 160) { 8 } else { 4 });
            let qd = al_div(n_defs, nworkers);
            let rd = al_mod(n_defs, nworkers);
            let cmodp = xa_par_preintern_loop(
                xa_cmod_xcmtops(cmod0),
                xa_par_preintern_defuns(xa_cmod_xcmfunord(cmod0), cmod0)
            );
            let cmodw = xa_be_a64_cmod_chunk_init(cmodp, 0);
            let id0 = xa_cmod_xcmid(cmodp);
            let sv_m = xa_be_a64_compute_ast_sv_lbls(defs, fn_sigs, fn_lbl_mapp);
            let tasks = xa_be_a64_split_fused_chunks_loop(
                defs,
                0,
                nworkers,
                qd,
                rd,
                id0,
                cmodw,
                fn_sigs,
                fn_lbl_mapp,
                top_fn,
                prof,
                sv_m,
                None
            );
            let res_vec = pmap_vec(xa_be_a64_par_fused_chunk, tasks);
            let top_res = if top_defs.is_none() {
                None
            } else {
                xa_be_a64_par_fused_chunk(
                    vec![
                        nworkers,
                        (id0 + ((nworkers + 1) * 10000000)),
                        ((nworkers + 1) * 1000000),
                        top_defs,
                        cmodw,
                        fn_sigs,
                        fn_lbl_mapp,
                        top_fn,
                        prof,
                        sv_m
                    ]
                )
            };
            let new_id = (id0 + ((nworkers + 2) * 10000000));
            let mres = xa_be_a64_par_merge_fused_res(
                res_vec,
                0,
                nworkers,
                cmodp,
                new_id,
                None,
                None,
                None,
                None,
                xa_cmod_xcmsyms(cmodp),
                xa_cmod_xcmsymord(cmodp),
                xa_cmod_xcmstrs(cmodp),
                xa_cmod_xcmstrord(cmodp),
                xa_cmod_xcmbigs(cmodp),
                xa_cmod_xcmbigord(cmodp),
                xa_cmod_xcmquos(cmodp),
                xa_cmod_xcmdata(cmodp)
            );
            let mpl0 = (if al_truthy(&(xa_air_err_p(mres))) { panic!("{}", tail(mres)) } else { tail(mres) });
            let mpl = xa_be_a64_merge_top_fused(top_res, mpl0, new_id);
            let u_chunks = nth(0, mpl0);
            let top_chunks = nth(0, mpl);
            let cmod0c = nth(1, mpl);
            let u_refs = nth(2, mpl);
            let bclo_refs0 = nth(3, mpl);
            let uses_jit_p = nth(4, mpl);
            let bclo_flbls = xa_be_a64_collect_bclo_flbls(bclo_refs0, bclo_tbl, None);
            let cli_main_p = xa_air_m4b_main_export_p(cmod0c);
            let er_pr = xa_be_a64_extra_roots_compact(cmod0c, u_refs, bclo_refs0, bclo_flbls, uses_jit_p, cli_main_p);
            let rt_pr = xa_be_a64_elf_rt_plan_ext(uses_jit_p, u_refs, tail(er_pr), head(er_pr), bclo_refs0, cmod0c, cli_main_p, xa_air_m4b_daemon_export_p(cmod0c));
            xa_be_a64_finish_elf_from_user_opts(u_chunks, top_chunks, cmod0c, uses_jit_p, bclo_refs0, rt_pr, top_fn, fn_lbl_mapp)
        }
    } else {
        let lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, vec!["module", true, None]);
        let hmod0 = (if al_truthy(&(xa_air_err_p(lr))) { panic!("{}", tail(lr)) } else { tail(lr) });
        let hmod = xa_obj_add_fn_attr_mod(hmod0, "tgt-a64");
        let mod_data = xa_air_mod_data(hmod);
        let data_map = xa_be_a64_build_data_map_loop(mod_data, HashMap::new());
        let o0_p = al_eq(prof, sym("o0"));
        let prof_real = (if al_truthy(&(o0_p)) { None } else { prof });
        let no_inl = if al_truthy(&(o0_p)) {
            o0_p
        } else {
            ((!prof_real.is_none()) || (!xa_cmod_trace_fn(cmod0).is_none()))
        };
        let lmod = xa_air_opt_compile_hmod_opts(o0_p, hmod, no_inl);
        let _verify = (if al_truthy(&(verify_ir)) { xa_air_m4b_verify_user(lmod) } else { true });
        let lfuncs0 = xa_air_mod_funcs(lmod);
        let fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs0, fn_lbl_map0, 0);
        let lam_dacc = xa_air_emit_lam_clos_loop(
            lfuncs0,
            fn_lbl_map,
            top_fn,
            xa_cmod_xcmfuns(cmod0),
            xa_cmod_xcmdata(cmod0)
        );
        let cmod0b = xa_be_a64_cmod_set_data(cmod0, lam_dacc);
        let cmod0p = xa_air_preintern_data_loop(mod_data, cmod0b);
        let lfuncs = if prof_real.is_none() {
            lfuncs0
        } else {
            xa_air_attach_prof_fids_loop(lfuncs0, xa_cmod_xcmfuns(cmod0p), top_fn, None)
        };
        let f_sp = xa_air_split_top_fn(lfuncs, top_fn, xa_cmod_xcmfuns(cmod0p), None, None);
        let u_nhr = xa_be_a64_user_nhr_fns(head(f_sp), cmod0p);
        let u_res = xa_be_a64_compile_mod_packed_par_nhr(
            head(f_sp),
            fn_lbl_map,
            data_map,
            cmod0p,
            None,
            verify_ir,
            u_nhr
        );
        let u_pl = (if al_truthy(&(xa_air_err_p(u_res))) { panic!("{}", tail(u_res)) } else { tail(u_res) });
        let u_chunks = nth(0, u_pl);
        let cmod0c1 = nth(1, u_pl);
        let t_res = if tail(f_sp).is_none() {
            xa_air_ok(vec![None, cmod0c1])
        } else {
            xa_be_a64_compile_mod_packed_par_nhr(
                tail(f_sp),
                fn_lbl_map,
                data_map,
                cmod0c1,
                None,
                verify_ir,
                u_nhr
            )
        };
        let t_pl = (if al_truthy(&(xa_air_err_p(t_res))) { panic!("{}", tail(t_res)) } else { tail(t_res) });
        let top_chunks = nth(0, t_pl);
        let cmod0c = nth(1, t_pl);
        let bclo_refs0 = xa_air_rt_collect_bclo_refs(lmod, cmod0c);
        let refs = xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(lmod), None);
        let uses_jit_p = al_or(
            xa_air_rt_any_jit_fn_p(xa_air_mod_funcs(lmod)),
            || al_or(xa_air_m4b_any_full_runtime_ref_p(refs), || xa_air_m4b_any_full_runtime_ref_p(bclo_refs0))
        );
        let bclo_flbls = xa_be_a64_collect_bclo_flbls(bclo_refs0, bclo_tbl, None);
        let cli_main_p = xa_air_m4b_main_export_p(cmod0c);
        let er_pr = xa_be_a64_extra_roots_compact(cmod0c, refs, bclo_refs0, bclo_flbls, uses_jit_p, cli_main_p);
        let rt_pr = xa_be_a64_elf_rt_plan_ext(uses_jit_p, refs, tail(er_pr), head(er_pr), bclo_refs0, cmod0c, cli_main_p, xa_air_m4b_daemon_export_p(cmod0c));
        xa_be_a64_finish_elf_from_user_opts(u_chunks, top_chunks, cmod0c, uses_jit_p, bclo_refs0, rt_pr, top_fn, fn_lbl_map)
    }
}

/// Default-option AArch64 AIR ELF64 build (no profiling, contracts, or tracing).
// !caps: (!jit !io !try)
pub fn xa_be_a64_build_elf_from_air(forms: Val, caps_str: Val, shk: Val, pure: Val, o2: Val) -> Val {
    xa_be_a64_build_elf_from_air_opts(forms, caps_str, shk, None, pure, o2, None, None)
}

/// Compile Alien AST forms to a packed Linux AArch64 ELF64 image with default full-caps, shaken, pure settings.
// !caps: (!jit !io !try)
pub fn xa_be_a64_compile_elf_packed(forms: Val) -> Val {
    xa_be_a64_build_elf_from_air(forms, "all", true, true, None)
}

/// Compile the trusted `tools/xa_eval_ext.aln` evaluator into a packed Linux AArch64 ELF64 binary with the host actor
/// stash ops (`__xa_recv_stash_take` / `__xa_recv_stash_put`) admitted; every other source keeps rejecting them.
// !caps: (!jit !io !try)
pub fn xa_be_a64_compile_elf_eval(forms: Val) -> Val {
    let tc_mode = (if al_truthy(&(xa_cli_no_typecheck_p())) { true } else { (if al_truthy(&(xa_cli_strict_types_p())) { sym("strict") } else { None }) });
    xa_be_a64_build_elf_from_cmod(xa_be_a64_cmod_with_dotprod(
        xa_be_a64_cmod_with_lse(
            xa_air_prep_cmod_core(
                forms,
                "all",
                true,
                None,
                true,
                None,
                None,
                None,
                true,
                tc_mode,
                None,
                true,
                None
            ),
            xa_be_a64_cli_lse_p()
        ),
        xa_be_a64_cli_dotprod_p()
    ), None)
}

/// Read an `.aln` source file, compile it to a standalone Linux AArch64 ELF64 binary, and write it to disk.
// !caps: (!jit !fs !io !try)
pub fn xa_be_a64_compile_to_elf_file(aln_path: Val, out_elf_path: Val) -> Val {
    let src = read_file(aln_path);
    let forms = xa_std_parse_lisp(src);
    let packed = xa_be_a64_build_elf_from_air(forms, "all", true, true, None);
    xa_write_elf_raw(out_elf_path, packed)
}

/// Build a fast lookup map from host runtime symbol names to absolute 64-bit addresses for JIT linking.
pub fn xa_be_a64_jit_ext_tbl(symalist: Val, tbl: Val) -> Val {
    if symalist.is_none() {
        tbl
    } else {
        let ent = head(symalist);
        xa_be_a64_jit_ext_tbl(tail(symalist), map_put(tbl, head(ent), tail(ent)))
    }
}

/// Look up an external host runtime symbol address in `ext-tbl`, erroring if unresolved.
pub fn xa_be_a64_jit_lookup_ext(sym_2: Val, ext_tbl: Val) -> Val {
    let hit = ext_tbl.get(sym_2);
    if hit.is_none() {
        panic!("{}", concat("Unknown AArch64 JIT symbol: ", sym_2.to_string()));
    } else {
        hit
    }
}

/// Emit a fixed `movz`/`movk` sequence materializing a 48/64-bit absolute host address into `rd`.
pub fn xa_be_a64_jit_emit_mov64_onto(rd: Val, addr: Val, acc: Val) -> Val {
    let w0 = (addr & 65535);
    let w1 = ((addr >> 16) & 65535);
    let w2 = ((addr >> 32) & 65535);
    let w3 = ((addr >> 48) & 65535);
    let a1 = {
        let __th_1 = acc;
        let __th_2 = cons(vec![sym("movz"), rd, w0, 0], __th_1);
        let __th_3 = cons(vec![sym("movk"), rd, w1, 1], __th_2);
        cons(vec![sym("movk"), rd, w2, 2], __th_3)
    };
    if (w3 == 0) {
        a1
    } else {
        cons(vec![sym("movk"), rd, w3, 3], a1)
    }
}

/// Deduplicate and append a `movz/movk x16, #addr; br x16` trampoline veneer for out-of-range JIT calls/branches.
pub fn xa_be_a64_jit_add_veneer(sym_2: Val, ext_tbl: Val, next_id: Val, ven_map: Val, ven_rev: Val) -> Val {
    let hit = ven_map.get(sym_2);
    if (!hit.is_none()) {
        vec![hit, next_id, ven_map, ven_rev]
    } else {
        let addr = xa_be_a64_jit_lookup_ext(sym_2, ext_tbl);
        let vlbl = concat(".Ljit_ven_", next_id.to_string());
        let vforms = xa_be_a64_jit_emit_mov64_onto(16, addr, vec![vec![sym("lbl"), vlbl]]);
        let vforms2 = cons(vec![sym("br"), 16], vforms);
        vec![vlbl, al_wrap((next_id + 1)), map_put(ven_map, sym_2, vlbl), xa_append_fast(vforms2, ven_rev)]
    }
}

/// Rewrite external branches in JIT code to target local veneers and external `adr-lbl` to absolute 64-bit loads.
pub fn xa_be_a64_jit_rewrite_code(forms: Val, local_lbls: Val, ext_tbl: Val, next_id: Val, ven_map: Val, ven_rev: Val, acc: Val) -> Val {
    if forms.is_none() {
        xa_append_fast(reverse(acc), reverse(ven_rev))
    } else {
        let ins = head(forms);
        let op = head(ins);
        if ((al_eq(op, sym("bl")) || al_eq(op, sym("b"))) && (!(local_lbls.contains_key(nth(1, ins))))) {
            let vr = xa_be_a64_jit_add_veneer(nth(1, ins), ext_tbl, next_id, ven_map, ven_rev);
            xa_be_a64_jit_rewrite_code(tail(forms), local_lbls, ext_tbl, nth(1, vr), nth(2, vr), nth(3, vr), cons(vec![op, nth(0, vr)], acc))
        } else if ((al_eq(op, sym("bcond")) ||
                al_eq(op, sym("bcond-far")) ||
                al_eq(op, sym("cbz")) ||
                al_eq(op, sym("cbnz")) ||
                al_eq(op, sym("cbz-far")) ||
                al_eq(op, sym("cbnz-far"))) &&
            (!(local_lbls.contains_key(nth(2, ins))))) {
            let vr = xa_be_a64_jit_add_veneer(nth(2, ins), ext_tbl, next_id, ven_map, ven_rev);
            xa_be_a64_jit_rewrite_code(tail(forms), local_lbls, ext_tbl, nth(1, vr), nth(2, vr), nth(3, vr), cons(vec![op, nth(1, ins), nth(0, vr)], acc))
        } else if ((al_eq(op, sym("tbz")) ||
                al_eq(op, sym("tbnz")) ||
                al_eq(op, sym("tbz-far")) ||
                al_eq(op, sym("tbnz-far"))) &&
            (!(local_lbls.contains_key(nth(3, ins))))) {
            let vr = xa_be_a64_jit_add_veneer(nth(3, ins), ext_tbl, next_id, ven_map, ven_rev);
            xa_be_a64_jit_rewrite_code(tail(forms), local_lbls, ext_tbl, nth(1, vr), nth(2, vr), nth(3, vr), cons(vec![op, nth(1, ins), nth(2, ins), nth(0, vr)], acc))
        } else if (al_eq(op, sym("adr-lbl")) && (!(local_lbls.contains_key(nth(2, ins))))) {
            let addr = xa_be_a64_jit_lookup_ext(nth(2, ins), ext_tbl);
            let acc1 = xa_be_a64_jit_emit_mov64_onto(nth(1, ins), addr, acc);
            xa_be_a64_jit_rewrite_code(tail(forms), local_lbls, ext_tbl, next_id, ven_map, ven_rev, acc1)
        } else if (al_eq(op, sym("adr-lbl-add")) && (!(local_lbls.contains_key(nth(2, ins))))) {
            let addr = (xa_be_a64_jit_lookup_ext(nth(2, ins), ext_tbl) + nth(3, ins));
            let acc1 = xa_be_a64_jit_emit_mov64_onto(nth(1, ins), addr, acc);
            xa_be_a64_jit_rewrite_code(tail(forms), local_lbls, ext_tbl, next_id, ven_map, ven_rev, acc1)
        } else if (al_eq(op, sym("adr-ldr-x")) && (!(local_lbls.contains_key(nth(2, ins))))) {
            let rt = nth(1, ins);
            let addr = xa_be_a64_jit_lookup_ext(nth(2, ins), ext_tbl);
            let acc1 = cons(vec![sym("ldr-x"), rt, rt, 0], xa_be_a64_jit_emit_mov64_onto(rt, addr, acc));
            xa_be_a64_jit_rewrite_code(tail(forms), local_lbls, ext_tbl, next_id, ven_map, ven_rev, acc1)
        } else if (al_eq(op, sym("adr-str-x")) && (!(local_lbls.contains_key(nth(3, ins))))) {
            let rt = nth(1, ins);
            let rd = nth(2, ins);
            let addr = xa_be_a64_jit_lookup_ext(nth(3, ins), ext_tbl);
            let acc1 = cons(vec![sym("str-x"), rt, rd, 0], xa_be_a64_jit_emit_mov64_onto(rd, addr, acc));
            xa_be_a64_jit_rewrite_code(tail(forms), local_lbls, ext_tbl, next_id, ven_map, ven_rev, acc1)
        } else {
            xa_be_a64_jit_rewrite_code(tail(forms), local_lbls, ext_tbl, next_id, ven_map, ven_rev, cons(ins, acc))
        }
    }
}

/// Resolve external `addr`/`u64-lbl` relocations in JIT data forms to absolute `u64` host addresses.
pub fn xa_be_a64_jit_rewrite_data(forms: Val, local_lbls: Val, ext_tbl: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let form = head(forms);
        let op = head(form);
        if ((al_eq(op, sym("addr")) || al_eq(op, sym("u64-lbl"))) &&
            (!(local_lbls.contains_key(nth(1, form))))) {
            let addr = xa_be_a64_jit_lookup_ext(nth(1, form), ext_tbl);
            let addend = (if (xa_list_len(form) >= 3) { nth(2, form) } else { 0 });
            xa_be_a64_jit_rewrite_data(tail(forms), local_lbls, ext_tbl, cons(vec![sym("u64"), (addr + addend)], acc))
        } else {
            xa_be_a64_jit_rewrite_data(tail(forms), local_lbls, ext_tbl, cons(form, acc))
        }
    }
}

/// Assemble and relocate AArch64 code and data into an in-process W^X JIT image at `jitvbase`
/// (64KiB-aligned RX code + RW data, returning entry/export/global addresses and packed bytes).
pub fn xa_be_a64_emit_jit(code_forms: Val, data_forms: Val, ext_tbl: Val, jitvbase: Val) -> Val {
    let local_lbls = xa_be_a64_collect_lbls_into(data_forms, xa_be_a64_collect_lbls_into(code_forms, HashMap::new()));
    let code_forms2 = xa_be_a64_jit_rewrite_code(code_forms, local_lbls, ext_tbl, 0, HashMap::new(), None, None);
    let data_forms2 = xa_be_a64_jit_rewrite_data(data_forms, local_lbls, ext_tbl, None);
    let cinfo = xa_be_a64_layout_code_fixpoint(code_forms2, 0, jitvbase);
    let codeend = nth(0, cinfo);
    let tbl1 = nth(1, cinfo);
    let wcode = nth(2, cinfo);
    let dataoff = xa_be_a64_align_up(codeend, 65536);
    let datavaddr = (jitvbase + dataoff);
    let dlay = xa_be_a64_layout_loop(data_forms2, 0, datavaddr, None, tbl1);
    let datasz = head(dlay);
    let tbl2 = tail(dlay);
    let initaddr = xa_be_a64_lookup_lbl("xa_init_program", tbl2, true);
    let expaddr = xa_be_a64_lookup_lbl("xa_exports_table", tbl2, None);
    let gsaddr = xa_be_a64_lookup_lbl("xa_user_globals_start", tbl2, None);
    let geaddr = xa_be_a64_lookup_lbl("xa_user_globals_end", tbl2, None);
    let r1 = xa_be_a64_encode_loop(wcode, 0, jitvbase, tbl2, None);
    let padlen = (dataoff - codeend);
    let r2 = xa_push_zeros_raw(padlen, r1);
    let r3 = xa_be_a64_encode_loop_ex(data_forms2, 0, datavaddr, tbl2, None, r2);
    let chunks = reverse(r3);
    let totbytes = (dataoff + datasz);
    vec![totbytes, dataoff, initaddr, expaddr, gsaddr, geaddr, chunks]
}

/// `(qid . cm)` for the quote of data label `lbl`: one shared quote per `vec` or finite `f64` label so out-of-line
/// and every inlined `h.const` load the same `eq`-identical object; `pair`/`map` data get one per reference.
pub fn xa_be_a64_data_quote(kind: Val, lbl: Val, payload: Val, cm: Val) -> Val {
    if ((kind == "vec") ||
        ((kind == "f64") &&
            f64p(payload) &&
            xa_be_a64_float_special_bits(f64_to_str(payload)).is_none())) {
        let hit = xa_cmod_quote_lbl_get(lbl, payload, cm);
        if hit.is_none() {
            xa_cmod_add_quote_lbl(lbl, payload, xa_be_a64_norm_qval(payload), cm)
        } else {
            cons(hit, cm)
        }
    } else {
        xa_cmod_add_quote(xa_be_a64_norm_qval(payload), cm)
    }
}

/// Lower a prepared `cmod` through AIR to AArch64 IR and emit a relocated in-process W^X JIT image.
pub fn xa_be_a64_compile_jit_from_cmod(cmod0: Val, symalist: Val, jitvbase: Val) -> Val {
    let top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0);
    let fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
    let lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, vec!["jit", true, None]);
    let hmod = (if al_truthy(&(xa_air_err_p(lr))) { panic!("{}", tail(lr)) } else { tail(lr) });
    let mod_data = xa_air_mod_data(hmod);
    let data_map = xa_be_a64_build_data_map_loop(mod_data, HashMap::new());
    let sb = xa_cmod_sandbox_p(cmod0);
    let lmod = if al_truthy(&(sb)) {
        xa_air_opt_verify_hmod(true, hmod)
    } else {
        xa_air_opt_compile_hmod(None, hmod)
    };
    let lfuncs = xa_air_mod_funcs(lmod);
    let fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0);
    let lam_dacc = xa_air_emit_lam_clos_loop(
        lfuncs,
        fn_lbl_map,
        top_fn,
        xa_cmod_xcmfuns(cmod0),
        xa_cmod_xcmdata(cmod0)
    );
    let cmod0b = xa_be_a64_cmod_set_data(cmod0, lam_dacc);
    let f_sp = xa_air_split_top_fn(lfuncs, top_fn, xa_cmod_xcmfuns(cmod0b), None, None);
    let u_res = if al_truthy(&(sb)) {
        xa_be_a64_compile_mod_loop_opts(head(f_sp), fn_lbl_map, data_map, cmod0b, None, true, None)
    } else {
        xa_be_a64_compile_mod_par(head(f_sp), fn_lbl_map, data_map, cmod0b, None, None)
    };
    let u_pl = (if al_truthy(&(xa_air_err_p(u_res))) { panic!("{}", tail(u_res)) } else { tail(u_res) });
    let u_irs = nth(0, u_pl);
    let cmod0c1 = xa_be_a64_cmod_reset_code(nth(1, u_pl));
    let t_res = (if tail(f_sp).is_none() { xa_air_ok(vec![None, cmod0c1]) } else { (if al_truthy(&(sb)) { xa_be_a64_compile_mod_loop_opts(tail(f_sp), fn_lbl_map, data_map, cmod0c1, None, true, None) } else { xa_be_a64_compile_mod_par(tail(f_sp), fn_lbl_map, data_map, cmod0c1, None, None) }) });
    let t_pl = (if al_truthy(&(xa_air_err_p(t_res))) { panic!("{}", tail(t_res)) } else { tail(t_res) });
    let top_irs = nth(0, t_pl);
    let cmod0c = xa_be_a64_cmod_reset_code(nth(1, t_pl));
    let ipr = xa_be_a64_init_program_ir_as("xa_init_program", None, cmod0c, top_fn, fn_lbl_map);
    let modf = head(ipr);
    let init_ir = tail(ipr);
    let code_forms = reverse(xa_be_a64_flatten_irs(top_irs, xa_rev_prepend(init_ir, xa_be_a64_flatten_irs(u_irs, None))));
    let udata = xa_be_a64_x86data_to_a64_loop(xa_build_user_data(modf), None);
    let ext_tbl = xa_be_a64_jit_ext_tbl(symalist, HashMap::new());
    xa_be_a64_emit_jit(code_forms, udata, ext_tbl, jitvbase)
}

/// Compile raw Alien AST forms (with macro/std expansion and type inference) into an in-process AArch64 JIT image.
/// The scan takes the already expanded forms as is, like the x86-64 JIT (no second macro expansion).
// !caps: (!jit !io !try)
pub fn xa_be_a64_compile_jit(forms: Val, symalist: Val, jitvbase: Val) -> Val {
    let upm = xa_expand_user_macros_pm(forms, None, None);
    let uforms = head(upm);
    let mforms = xa_mod_localize_gen_privs(
        xa_prep_forms_with(
            uforms,
            al_or(xa_forms_use_std_p(vec![uforms]), || xa_air_rest_apply_plp_p(uforms))
        ),
        tail(upm)
    );
    let no_tc = xa_cli_no_typecheck_p();
    let strict_tc = xa_cli_strict_types_p();
    let mod0a = xa_cmod_new();
    let mod0 = if (al_truthy(&(no_tc)) || al_truthy(&(strict_tc))) {
        xa_cmod_set_o2(mod0a, vec![None, None, None, xa_cflags_with_tc(None, no_tc, strict_tc)])
    } else {
        mod0a
    };
    let mod1r = xa_scan_top_loop_pre(mforms, mod0);
    let _ffi = xa_ffi_validate_mod(mod1r);
    let mod1 = xa_rstl_lower_cmod(mod1r);
    let mod1s = xa_shake_mod(xa_check_unique_mod(xa_check_fn_caps_mod(xa_check_jit_export_uniq(mod1), None)), None);
    let mod1f = xa_infer_fixparams(mod1s);
    let mod1ty = xa_infer_types_mod(mod1f);
    xa_be_a64_compile_jit_from_cmod(mod1ty, symalist, jitvbase)
}

/// Validate AST depth/purity/capabilities and compile untrusted forms into a fuel-checked AArch64 sandbox JIT image.
/// Macros expand once, under the node budget, and the scan takes that output as is (as on x86-64); the defmacro
/// expander's scratch unit compiles only the functions its walker and user macros reach (`xa-umac-scratch-shake`) and
/// calls shadowed builtins from its generated code by their `__xa_b_` aliases (`xa-umac-shield-forms`).
// !caps: !io
pub fn xa_be_a64_compile_jit_sandbox(forms0: Val, symalist: Val, jitvbase: Val, caps: Val) -> Val {
    let forms = xa_norm_vec_lits(forms0);
    let mscratch = xa_macro_scratch_caps_p(caps);
    let _dchk = (if al_truthy(&(mscratch)) { true } else { xa_sbx_check_depth(forms) });
    let _chk = xa_check_no_internal_ops(forms);
    let _pchk = xa_check_pure_syntax(forms);
    let _sbok = (if al_truthy(&(mscratch)) { true } else { xa_sb_validate_ast(forms) });
    let _nchk = xa_mod_chk_nested_modimp(forms);
    let mforms = (if al_truthy(&(xa_mod_has_forms_p(forms))) { xa_expand_modules(forms) } else { forms });
    let _nomac = if al_truthy(&(xa_umac_has_defmacro_p(mforms))) {
        panic!("{}", "defmacro is not supported inside xa-jit-sandbox; pre-expand macros first")
    } else {
        true
    };
    let expanded = xa_expand_macros_lim(mforms, (if al_truthy(&(mscratch)) { 0 } else { 20000 }));
    let _dchk2 = (if al_truthy(&(mscratch)) { true } else { xa_sbx_check_depth(expanded) });
    let _nstd = xa_sb_check_no_std_redef(expanded);
    let snames = xa_prep_shadow_names(expanded, None);
    let uforms = if (al_truthy(&(mscratch)) && (!snames.is_none())) {
        xa_umac_shield_forms(expanded, snames)
    } else {
        expanded
    };
    let stdforms = xa_prep_std_forms_sn(snames);
    let pforms = xa_append_fast(stdforms, uforms);
    let cspec = xa_sandbox_caps_spec(caps);
    let cf = xa_cflags_with_tc(
        vec![None, cspec, true],
        xa_cli_no_typecheck_direct_p(),
        xa_cli_strict_types_direct_p()
    );
    let mod0a = xa_cmod_new();
    let mod0 = xa_cmod_with_v(
        mod0a,
        map_put(map_put(tail(tail(tail(mod0a))), 20, true), 21, vec![None, None, None, cf])
    );
    let mod1 = xa_rstl_lower_cmod(xa_scan_top_loop_pre(pforms, mod0));
    let mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(xa_check_jit_export_uniq(mod1), true));
    let mod1s = if al_truthy(&(mscratch)) {
        xa_umac_scratch_shake(mod1u, uforms, stdforms)
    } else {
        xa_shake_mod(mod1u, None)
    };
    let mod1c = xa_check_caps_mod(xa_check_fn_caps_mod(mod1s, true));
    let mod1f = xa_infer_fixparams(mod1c);
    let mod1ty = xa_infer_types_mod(mod1f);
    xa_be_a64_compile_jit_from_cmod(mod1ty, symalist, jitvbase)
}

/// Pre-widen conditional branches targeting external symbols to `*-far` and expand fused `adr-*` ops
/// so XAO1 only emits standard 26-bit branch and `TEXT_REL_A64_ADR21` relocations.
pub fn xa_be_a64_xao_widen_ext_bcond(forms: Val, local_lbls: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let ins = head(forms);
        let op = head(ins);
        if al_eq(op, sym("adr-lbl-add")) {
            xa_be_a64_xao_widen_ext_bcond(tail(forms), local_lbls, cons(
                vec![sym("add-i"), nth(1, ins), nth(1, ins), nth(3, ins)],
                cons(vec![sym("adr-lbl"), nth(1, ins), nth(2, ins)], acc)
            ))
        } else if al_eq(op, sym("adr-ldr-x")) {
            xa_be_a64_xao_widen_ext_bcond(tail(forms), local_lbls, cons(
                vec![sym("ldr-x"), nth(1, ins), nth(1, ins), 0],
                cons(vec![sym("adr-lbl"), nth(1, ins), nth(2, ins)], acc)
            ))
        } else if al_eq(op, sym("adr-str-x")) {
            xa_be_a64_xao_widen_ext_bcond(tail(forms), local_lbls, cons(
                vec![sym("str-x"), nth(1, ins), nth(2, ins), 0],
                cons(vec![sym("adr-lbl"), nth(2, ins), nth(3, ins)], acc)
            ))
        } else {
            let nins = (if ((al_eq(op, sym("bcond")) || al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz"))) &&
                (!(local_lbls.contains_key(nth(2, ins))))) { vec![
                {
                    let __xar_case_k = op;
                    if __xar_case_k == sym("bcond") {
                        sym("bcond-far")
                    } else if __xar_case_k == sym("cbz") {
                        sym("cbz-far")
                    } else {
                        sym("cbnz-far")
                    }
                },
                nth(1, ins),
                nth(2, ins)
            ] } else { (if ((al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) && (!(local_lbls.contains_key(nth(3, ins))))) { vec![
                (if al_eq(op, sym("tbz")) { sym("tbz-far") } else { sym("tbnz-far") }),
                nth(1, ins),
                nth(2, ins),
                nth(3, ins)
            ] } else { ins }) });
            xa_be_a64_xao_widen_ext_bcond(tail(forms), local_lbls, cons(nins, acc))
        }
    }
}

/// Encode `bcond-far` for XAO1 `.text`, emitting a `TEXT_REL_A64_JUMP26` relocation when the target is external.
pub fn xa_be_a64_enc_text_xao_bcond_far(cc: Val, sym_2: Val, pos: Val, tbl: Val, chs: Val, rels: Val) -> Val {
    if tbl.contains_key(sym_2) {
        let ws = xa_be_a64_bcond_far_words(cc, sym_2, pos, tbl);
        vec![cons(xa_pk_u32(tail(ws)), cons(xa_pk_u32(head(ws)), chs)), rels]
    } else {
        let c = xa_be_a64_cc_code(cc);
        if (c >= 14) {
            vec![
                cons(xa_pk_u32(3573751839), cons(xa_pk_u32(335544320), chs)),
                cons(vec!["TEXT_REL_A64_JUMP26", pos, sym_2], rels)
            ]
        } else {
            let inv = xa_be_a64_cc_code(xa_be_a64_invert_cc(cc));
            let w0 = xa_be_a64_u32((1409286144 | (al_wrap((2 << 5)) | inv)));
            vec![
                cons(xa_pk_u32(335544320), cons(xa_pk_u32(w0), chs)),
                cons(vec!["TEXT_REL_A64_JUMP26", (pos + 4), sym_2], rels)
            ]
        }
    }
}

/// Encode `cbz-far`/`cbnz-far` for XAO1 `.text`, emitting a `TEXT_REL_A64_JUMP26` relocation when external.
pub fn xa_be_a64_enc_text_xao_cbz_far(is_nz: Val, rt: Val, sym_2: Val, pos: Val, tbl: Val, chs: Val, rels: Val) -> Val {
    if tbl.contains_key(sym_2) {
        let ws = xa_be_a64_cbz_far_words(is_nz, rt, sym_2, pos, tbl);
        vec![cons(xa_pk_u32(tail(ws)), cons(xa_pk_u32(head(ws)), chs)), rels]
    } else {
        let inv_base = (if al_truthy(&(is_nz)) { 3019898880 } else { 3036676096 });
        let r = xa_be_a64_chk_reg31(rt, "cbz rt");
        let w0 = xa_be_a64_u32((inv_base | (al_wrap((2 << 5)) | r)));
        vec![
            cons(xa_pk_u32(335544320), cons(xa_pk_u32(w0), chs)),
            cons(vec!["TEXT_REL_A64_JUMP26", (pos + 4), sym_2], rels)
        ]
    }
}

/// Encode `tbz-far`/`tbnz-far` for XAO1 `.text`, emitting a `TEXT_REL_A64_JUMP26` relocation when external.
pub fn xa_be_a64_enc_text_xao_tbz_far(is_nz: Val, rt: Val, bit: Val, sym_2: Val, pos: Val, tbl: Val, chs: Val, rels: Val) -> Val {
    if tbl.contains_key(sym_2) {
        let ws = xa_be_a64_tbz_far_words(is_nz, rt, bit, sym_2, pos, tbl);
        vec![cons(xa_pk_u32(tail(ws)), cons(xa_pk_u32(head(ws)), chs)), rels]
    } else {
        let inv_base = (if al_truthy(&(is_nz)) { 905969664 } else { 922746880 });
        let b = xa_be_a64_chk_u(bit, 63, "tbz bit");
        let b5 = (b >> 5);
        let b40 = (b & 31);
        let r = xa_be_a64_chk_reg31(rt, "tbz rt");
        let w0 = xa_be_a64_u32((inv_base | (al_wrap((b5 << 31)) | (al_wrap((b40 << 19)) | (al_wrap((2 << 5)) | r)))));
        vec![
            cons(xa_pk_u32(335544320), cons(xa_pk_u32(w0), chs)),
            cons(vec!["TEXT_REL_A64_JUMP26", (pos + 4), sym_2], rels)
        ]
    }
}

/// Encode AArch64 code forms into XAO1 `.text` chunks, collecting string symbol defs and CALL26/JUMP26/ADR21 relocs.
pub fn xa_be_a64_enc_text_xao_loop(forms: Val, pos: Val, tbl: Val, chs: Val, defs: Val, rels: Val) -> Val {
    if forms.is_none() {
        vec![pos, reverse(chs), reverse(defs), reverse(rels)]
    } else {
        let ins = head(forms);
        let op = head(ins);
        let rem = tail(forms);
        if al_eq(op, sym("lbl")) {
            let nm = nth(1, ins);
            xa_be_a64_enc_text_xao_loop(rem, pos, tbl, chs, (if stringp(nm) { cons(cons(nm, pos), defs) } else { defs }), rels)
        } else if (al_eq(op, sym("bl")) && (!(tbl.contains_key(nth(1, ins))))) {
            xa_be_a64_enc_text_xao_loop(rem, (pos + 4), tbl, cons(xa_pk_u32(2483027968), chs), defs, cons(vec!["TEXT_REL_A64_CALL26", pos, nth(1, ins)], rels))
        } else if (al_eq(op, sym("b")) && (!(tbl.contains_key(nth(1, ins))))) {
            xa_be_a64_enc_text_xao_loop(rem, (pos + 4), tbl, cons(xa_pk_u32(335544320), chs), defs, cons(vec!["TEXT_REL_A64_JUMP26", pos, nth(1, ins)], rels))
        } else if al_eq(op, sym("adr-lbl")) {
            let rd = nth(1, ins);
            let w0 = xa_be_a64_u32((2415919104 | xa_be_a64_chk_reg31(rd, "adrp rd")));
            let w1 = xa_be_a64_imm12_word(2432696320, rd, rd, 0);
            xa_be_a64_enc_text_xao_loop(rem, (pos + 8), tbl, cons(xa_pk_u32(w1), cons(xa_pk_u32(w0), chs)), defs, cons(vec!["TEXT_REL_A64_ADR21", pos, nth(2, ins)], rels))
        } else if al_eq(op, sym("bcond-far")) {
            let r = xa_be_a64_enc_text_xao_bcond_far(nth(1, ins), nth(2, ins), pos, tbl, chs, rels);
            xa_be_a64_enc_text_xao_loop(rem, (pos + 8), tbl, nth(0, r), defs, nth(1, r))
        } else if (al_eq(op, sym("cbz-far")) || al_eq(op, sym("cbnz-far"))) {
            let r = xa_be_a64_enc_text_xao_cbz_far(al_eq(op, sym("cbnz-far")), nth(1, ins), nth(2, ins), pos, tbl, chs, rels);
            xa_be_a64_enc_text_xao_loop(rem, (pos + 8), tbl, nth(0, r), defs, nth(1, r))
        } else if (al_eq(op, sym("tbz-far")) || al_eq(op, sym("tbnz-far"))) {
            let r = xa_be_a64_enc_text_xao_tbz_far(al_eq(op, sym("tbnz-far")), nth(1, ins), nth(2, ins), nth(3, ins), pos, tbl, chs, rels);
            xa_be_a64_enc_text_xao_loop(rem, (pos + 8), tbl, nth(0, r), defs, nth(1, r))
        } else if ((al_eq(op, sym("bcond")) || al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz"))) &&
            (!(tbl.contains_key(nth(2, ins))))) {
            panic!("{}", concat("AArch64 XAO1 conditional branch to external symbol: ", (nth(2, ins)).to_string()));
        } else if ((al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) && (!(tbl.contains_key(nth(3, ins))))) {
            panic!("{}", concat("AArch64 XAO1 tbz/tbnz branch to external symbol: ", (nth(3, ins)).to_string()));
        } else {
            let w = xa_be_a64_inst_word(ins, pos, tbl);
            xa_be_a64_enc_text_xao_loop(rem, (pos + 4), tbl, cons(xa_pk_u32(w), chs), defs, rels)
        }
    }
}

/// Lay out and encode an AArch64 code stream into raw XAO1 `.text` chunks, symbol defs, and relocations.
pub fn xa_be_a64_enc_text_xao_chs(code_forms: Val) -> Val {
    let local_lbls = xa_be_a64_collect_lbls_into(code_forms, HashMap::new());
    let forms0 = xa_be_a64_xao_widen_ext_bcond(code_forms, local_lbls, None);
    let cinfo = xa_be_a64_layout_code_fixpoint(forms0, 0, 0);
    let tbl = nth(1, cinfo);
    let wcode = nth(2, cinfo);
    xa_be_a64_enc_text_xao_loop(wcode, 0, tbl, None, None, None)
}

/// Encode AArch64 code forms into a hex-string XAO1 `.text` payload for text-based object files.
pub fn xa_be_a64_enc_text_xao(code_forms: Val) -> Val {
    let r = xa_be_a64_enc_text_xao_chs(code_forms);
    vec![nth(0, r), xa_chunks_to_hex_loop(nth(1, r), None), nth(2, r), nth(3, r)]
}

/// Encode AArch64 code forms into a binary-bytes XAO1 `.text` payload.
pub fn xa_be_a64_enc_text_xao_bin(code_forms: Val) -> Val {
    let r = xa_be_a64_enc_text_xao_chs(code_forms);
    vec![nth(0, r), xa_chunks_to_bytes(nth(1, r)), nth(2, r), nth(3, r)]
}

/// Encode AArch64 data forms into XAO1 `.data` chunks, emitting 64-bit `CDATA_REL64` relocations for symbol addresses.
pub fn xa_be_a64_enc_data_xao_loop(forms: Val, pos: Val, chs: Val, defs: Val, rel64s: Val) -> Val {
    if forms.is_none() {
        vec![pos, reverse(chs), reverse(defs), reverse(rel64s)]
    } else {
        let form = head(forms);
        let op = head(form);
        let rem = tail(forms);
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") {
            let nm = nth(1, form);
            xa_be_a64_enc_data_xao_loop(rem, pos, chs, (if stringp(nm) { cons(cons(nm, pos), defs) } else { defs }), rel64s)
        } else if __xar_case_k == sym("align8") || __xar_case_k == sym("align16") || __xar_case_k == sym("align32") {
            let pad = xa_be_a64_align_pad(
                pos,
                (if al_eq(op, sym("align32")) { 32 } else { (if al_eq(op, sym("align16")) { 16 } else { 8 }) })
            );
            xa_be_a64_enc_data_xao_loop(rem, (pos + pad), xa_push_zeros_raw(pad, chs), defs, rel64s)
        } else if __xar_case_k == sym("zeros") {
            let cnt = nth(1, form);
            if (cnt > 0) {
                xa_be_a64_enc_data_xao_loop(rem, (pos + cnt), xa_push_zeros_raw(cnt, chs), defs, rel64s)
            } else {
                xa_be_a64_enc_data_xao_loop(rem, pos, chs, defs, rel64s)
            }
        } else if __xar_case_k == sym("bytes") {
            let s = nth(1, form);
            xa_be_a64_enc_data_xao_loop(rem, (pos + s.len()), xa_push_ascii_raw(s, chs), defs, rel64s)
        } else if __xar_case_k == sym("u64") {
            xa_be_a64_enc_data_xao_loop(rem, (pos + 8), xa_push_u64_raw(nth(1, form), chs), defs, rel64s)
        } else if __xar_case_k == sym("addr") || __xar_case_k == sym("u64-lbl") {
            if ((xa_list_len(form) >= 3) && (!(nth(2, form) == 0))) {
                panic!("{}", concat("AArch64 XAO1 CDATA_REL64 does not support non-zero addend for: ", nth(1, form)));
            } else {
                xa_be_a64_enc_data_xao_loop(rem, (pos + 8), xa_push_zeros_raw(8, chs), defs, cons(cons(pos, nth(1, form)), rel64s))
            }
        } else {
            panic!("{}", concat("Unsupported AArch64 XAO1 data form: ", op.to_string()));
        }
    }
}

/// Encode AArch64 data forms into a hex-string XAO1 `.data` payload.
pub fn xa_be_a64_enc_data_xao(data_forms: Val) -> Val {
    let r = xa_be_a64_enc_data_xao_loop(data_forms, 0, None, None, None);
    vec![nth(0, r), xa_chunks_to_hex_loop(nth(1, r), None), nth(2, r), nth(3, r)]
}

/// Encode AArch64 data forms into a binary-bytes XAO1 `.data` payload.
pub fn xa_be_a64_enc_data_xao_bin(data_forms: Val) -> Val {
    let r = xa_be_a64_enc_data_xao_loop(data_forms, 0, None, None, None);
    vec![nth(0, r), xa_chunks_to_bytes(nth(1, r)), nth(2, r), nth(3, r)]
}

/// Save a list of (reg . sp-off) pairs to the stack using `wk` ('x or 'd), pairing adjacent 8B-aligned slots into `stp`.
pub fn xa_be_a64_tramp_save_regs(wk: Val, pairs: Val, acc: Val) -> Val {
    if pairs.is_none() {
        acc
    } else if (pairp(tail(pairs)) &&
        (al_eq(wk, sym("x")) || al_eq(wk, sym("d"))) &&
        al_truthy(&({
            let p0 = head(pairs);
            let p1 = head(tail(pairs));
            let o0 = tail(p0);
            let o1 = tail(p1);
            ((o1 == al_wrap((o0 + 8))) && (((o0 & 7) == 0) && ((o0 >= -512) && (o0 <= 504))))
        }))) {
        let p0 = head(pairs);
        let p1 = head(tail(pairs));
        let op = (if al_eq(wk, sym("x")) { sym("stp-off") } else { sym("stp-d-off") });
        xa_be_a64_tramp_save_regs(wk, tail(tail(pairs)), cons(vec![op, head(p0), head(p1), 31, (tail(p0) >> 3)], acc))
    } else {
        let p = head(pairs);
        xa_be_a64_tramp_save_regs(wk, tail(pairs), xa_be_a64_emit_store_off_onto(wk, head(p), 31, tail(p), 17, acc))
    }
}

/// Restore a list of (reg . sp-off) pairs from the stack using `wk` ('x or 'd), pairing adjacent 8B-aligned slots into `ldp`.
pub fn xa_be_a64_tramp_load_regs(wk: Val, pairs: Val, acc: Val) -> Val {
    if pairs.is_none() {
        acc
    } else if (pairp(tail(pairs)) &&
        (al_eq(wk, sym("x")) || al_eq(wk, sym("d"))) &&
        al_truthy(&({
            let p0 = head(pairs);
            let p1 = head(tail(pairs));
            let o0 = tail(p0);
            let o1 = tail(p1);
            (
                (o1 == al_wrap((o0 + 8))) &&
                (((o0 & 7) == 0) && ((o0 >= -512) && ((o0 <= 504) && (!(head(p0) == head(p1))))))
            )
        }))) {
        let p0 = head(pairs);
        let p1 = head(tail(pairs));
        let op = (if al_eq(wk, sym("x")) { sym("ldp-off") } else { sym("ldp-d-off") });
        xa_be_a64_tramp_load_regs(wk, tail(tail(pairs)), cons(vec![op, head(p0), head(p1), 31, (tail(p0) >> 3)], acc))
    } else {
        let p = head(pairs);
        xa_be_a64_tramp_load_regs(wk, tail(pairs), xa_be_a64_emit_load_off_onto(wk, head(p), 31, tail(p), 17, acc))
    }
}

/// Build (reg . off) pairs for a contiguous range of registers starting at `base-off`.
pub fn xa_be_a64_tramp_reg_pairs(r_start: Val, r_end: Val, base_off: Val, acc: Val) -> Val {
    if (r_start > r_end) {
        reverse(acc)
    } else {
        xa_be_a64_tramp_reg_pairs(al_wrap((r_start + 1)), r_end, al_wrap((base_off + 8)), cons(cons(r_start, base_off), acc))
    }
}

/// Emit save of the 15 reentrant TC slots onto `[sp + base + 288..]`, leaving TC+368 (orig_hl) untouched.
pub fn xa_be_a64_tramp_save_tc_loop(specs: Val, base: Val, acc: Val) -> Val {
    if specs.is_none() {
        acc
    } else {
        let sp = head(specs);
        let tc_off = nth(0, sp);
        let st_off = al_wrap((base + nth(1, sp)));
        let reset_val = nth(2, sp);
        let a1 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, tc_off, 17, acc);
        let a2 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 31, st_off, 17, a1);
        let a3 = if reset_val.is_none() {
            a2
        } else {
            {
                let a2b = xa_be_a64_emit_imm64_onto(16, reset_val, a2);
                xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, tc_off, 17, a2b)
            }
        };
        xa_be_a64_tramp_save_tc_loop(tail(specs), base, a3)
    }
}

/// Restore the 15 saved reentrant TC slots from `[sp + base + 288..]`.
pub fn xa_be_a64_tramp_restore_tc_loop(specs: Val, base: Val, acc: Val) -> Val {
    if specs.is_none() {
        acc
    } else {
        let sp = head(specs);
        let tc_off = nth(0, sp);
        let st_off = al_wrap((base + nth(1, sp)));
        let __th_1 = acc;
        let __th_2 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 31, st_off, 17, __th_1);
        let __th_3 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, tc_off, 17, __th_2);
        xa_be_a64_tramp_restore_tc_loop(tail(specs), base, __th_3)
    }
}

/// Return the canonical 15-entry reentrant TC save/restore specification (tc-off frame-rel-off reset-or-nil).
/// catch-top (208) is saved but never zeroed: the trampoline pushes a barrier record above the outer records instead.
pub fn xa_be_a64_tramp_tc_specs() -> Val {
    vec![
        vec![208, 288, None],
        vec![63392, 296, 0],
        vec![320, 304, 3],
        vec![504, 312, None],
        vec![344, 320, None],
        vec![352, 328, None],
        vec![360, 336, None],
        vec![376, 344, None],
        vec![384, 352, None],
        vec![392, 360, None],
        vec![65496, 368, None],
        vec![200, 376, 0],
        vec![216, 384, None],
        vec![224, 392, None],
        vec![70064, 400, None]
    ]
}

/// Initialize `m` counted GC slots `[x29 - 16 - 8*i]` to tagged nil (7) before any safepoint.
pub fn xa_be_a64_tramp_init_gc_slots(i: Val, m: Val, acc: Val) -> Val {
    if (i >= m) {
        acc
    } else {
        let off = al_wrap((-16 - al_wrap((i * 8))));
        xa_be_a64_tramp_init_gc_slots(al_wrap((i + 1)), m, xa_be_a64_emit_store_off_onto(sym("x"), 16, 29, off, 17, acc))
    }
}

/// Compute stack-relative source offset for one AArch64 classified sub-slot `(cls . slot)`.
// local
fn xa_be_a64_tramp_sub_src_off(pair: Val, base: Val, frame_sz: Val) -> Val {
    if (head(pair) == "gpr") {
        al_wrap((base + al_wrap((160 + al_wrap((tail(pair) * 8))))))
    } else {
        al_wrap((frame_sz + tail(pair)))
    }
}

/// Marshal incoming C arguments (0..16 params, registers + stack slots) into Alien `val`s in counted GC slots.
pub fn xa_be_a64_tramp_marshal_args_cls(params: Val, cls_list: Val, base: Val, frame_sz: Val, acc: Val) -> Val {
    if (params.is_none() || cls_list.is_none()) {
        acc
    } else {
        let p = head(params);
        let fty = xa_be_a64_ffi_param_ty(p);
        let e = head(cls_list);
        let idx = nth(0, e);
        let cls = nth(1, e);
        let slot = nth(2, e);
        let slot_off = al_wrap((-16 - al_wrap((idx * 8))));
        let src_off = (if (cls == "cbytes") { 0 } else { (if (cls == "gpr") { al_wrap((base + al_wrap((160 + al_wrap((slot * 8)))))) } else { (if (cls == "fpr") { al_wrap((base + al_wrap((224 + al_wrap((slot * 8)))))) } else { al_wrap((frame_sz + slot)) }) }) });
        if (fty == "i64") {
            let __th_1 = acc;
            let __th_2 = xa_be_a64_emit_load_off_onto(sym("x"), 0, 31, src_off, 17, __th_1);
            let __th_3 = cons(vec![sym("bl"), "rt_ffi_i64_to_val"], __th_2);
            let __th_4 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, slot_off, 17, __th_3);
            xa_be_a64_tramp_marshal_args_cls(tail(params), tail(cls_list), base, frame_sz, __th_4)
        } else if ((fty == "u64") || (fty == "c-ptr") || al_truthy(&(xa_ffi_c_fn_ty_p(fty)))) {
            let __th_1 = acc;
            let __th_2 = xa_be_a64_emit_load_off_onto(sym("x"), 0, 31, src_off, 17, __th_1);
            let __th_3 = cons(vec![sym("bl"), "rt_ffi_u64_to_val"], __th_2);
            let __th_4 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, slot_off, 17, __th_3);
            xa_be_a64_tramp_marshal_args_cls(tail(params), tail(cls_list), base, frame_sz, __th_4)
        } else if (fty == "i32") {
            let __th_1 = acc;
            let __th_2 = xa_be_a64_emit_load_off_onto(sym("sw"), 0, 31, src_off, 17, __th_1);
            let __th_3 = cons(vec![sym("ubfm"), 0, 0, 61, 60], __th_2);
            let __th_4 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, slot_off, 17, __th_3);
            xa_be_a64_tramp_marshal_args_cls(tail(params), tail(cls_list), base, frame_sz, __th_4)
        } else if (fty == "u32") {
            let __th_1 = acc;
            let __th_2 = xa_be_a64_emit_load_off_onto(sym("w"), 0, 31, src_off, 17, __th_1);
            let __th_3 = cons(vec![sym("ubfm"), 0, 0, 61, 60], __th_2);
            let __th_4 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, slot_off, 17, __th_3);
            xa_be_a64_tramp_marshal_args_cls(tail(params), tail(cls_list), base, frame_sz, __th_4)
        } else if (fty == "bool") {
            let __th_1 = acc;
            let __th_2 = xa_be_a64_emit_load_off_onto(sym("b"), 0, 31, src_off, 17, __th_1);
            let __th_3 = cons(vec![sym("adr-ldr-x"), 16, "rt_val_t"], __th_2);
            let __th_4 = cons(vec![sym("movz"), 17, 7, 0], __th_3);
            let __th_5 = cons(vec![sym("cmp-i"), 0, 0], __th_4);
            let __th_6 = cons(vec![sym("csel"), 0, 16, 17, "ne"], __th_5);
            let __th_7 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, slot_off, 17, __th_6);
            xa_be_a64_tramp_marshal_args_cls(tail(params), tail(cls_list), base, frame_sz, __th_7)
        } else if (fty == "f64") {
            let __th_1 = acc;
            let __th_2 = xa_be_a64_emit_load_off_onto(sym("d"), 0, 31, src_off, 17, __th_1);
            let __th_3 = cons(vec![sym("bl"), "rt_ffi_box_f64"], __th_2);
            let __th_4 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, slot_off, 17, __th_3);
            xa_be_a64_tramp_marshal_args_cls(tail(params), tail(cls_list), base, frame_sz, __th_4)
        } else if (fty == "f32") {
            let __th_1 = acc;
            let __th_2 = xa_be_a64_emit_load_off_onto(sym("s"), 0, 31, src_off, 17, __th_1);
            let __th_3 = cons(vec![sym("fcvt-ds"), 0, 0], __th_2);
            let __th_4 = cons(vec![sym("bl"), "rt_ffi_box_f64"], __th_3);
            let __th_5 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, slot_off, 17, __th_4);
            xa_be_a64_tramp_marshal_args_cls(tail(params), tail(cls_list), base, frame_sz, __th_5)
        } else if (fty == "c-str") {
            let __th_1 = acc;
            let __th_2 = xa_be_a64_emit_load_off_onto(sym("x"), 0, 31, src_off, 17, __th_1);
            let __th_3 = cons(vec![sym("bl"), "rt_ffi_cstr_to_val"], __th_2);
            let __th_4 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, slot_off, 17, __th_3);
            xa_be_a64_tramp_marshal_args_cls(tail(params), tail(cls_list), base, frame_sz, __th_4)
        } else if ((fty == "c-bytes") || (fty == "c-mut-bytes")) {
            let p_off = xa_be_a64_tramp_sub_src_off(nth(2, e), base, frame_sz);
            let l_off = xa_be_a64_tramp_sub_src_off(nth(3, e), base, frame_sz);
            let rt_fn = (if (fty == "c-mut-bytes") { "rt_ffi_cmutbytes_to_val" } else { "rt_ffi_cbytes_to_val" });
            let __th_1 = acc;
            let __th_2 = xa_be_a64_emit_load_off_onto(sym("x"), 0, 31, p_off, 17, __th_1);
            let __th_3 = xa_be_a64_emit_load_off_onto(sym("x"), 1, 31, l_off, 17, __th_2);
            let __th_4 = cons(vec![sym("bl"), rt_fn], __th_3);
            let __th_5 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 29, slot_off, 17, __th_4);
            xa_be_a64_tramp_marshal_args_cls(tail(params), tail(cls_list), base, frame_sz, __th_5)
        } else {
            panic!("{}", concat("xa-be-a64-emit-export-c-tramp: unsupported FFI param type: ", fty.to_string()));
        }
    }
}

/// Reload marshaled Alien `val`s from counted GC slots into `x0..x7` (and `[x28 + 512..]` if >8 args).
pub fn xa_be_a64_tramp_load_alien_args(i: Val, m: Val, acc: Val) -> Val {
    if (i >= m) {
        if (m > 8) {
            let a1 = xa_be_a64_emit_imm64_onto(16, al_wrap((m - 8)), acc);
            xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 200, 17, a1)
        } else {
            acc
        }
    } else {
        let slot_off = al_wrap((-16 - al_wrap((i * 8))));
        if (i < 8) {
            xa_be_a64_tramp_load_alien_args(al_wrap((i + 1)), m, xa_be_a64_emit_load_off_onto(sym("x"), i, 29, slot_off, 17, acc))
        } else {
            let ex_off = al_wrap((512 + al_wrap((al_wrap((i - 8)) * 8))));
            let __th_1 = acc;
            let __th_2 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 29, slot_off, 17, __th_1);
            let __th_3 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, ex_off, 17, __th_2);
            xa_be_a64_tramp_load_alien_args(al_wrap((i + 1)), m, __th_3)
        }
    }
}

/// Marshal an Alien return `val` in `x0` to C ABI (`x0`, `d0`, `s0`, or void) and save across cleanup.
pub fn xa_be_a64_tramp_marshal_ret(ret_ty: Val, ret_off: Val, acc: Val) -> Val {
    if (ret_ty == "void") {
        acc
    } else if (ret_ty == "i64") {
        xa_be_a64_emit_store_off_onto(
            sym("x"),
            0,
            31,
            ret_off,
            17,
            cons(vec![sym("bl"), "rt_ffi_val_to_i64"], acc)
        )
    } else if ((ret_ty == "u64") || (ret_ty == "c-ptr")) {
        xa_be_a64_emit_store_off_onto(
            sym("x"),
            0,
            31,
            ret_off,
            17,
            cons(vec![sym("bl"), "rt_ffi_val_to_u64"], acc)
        )
    } else if (ret_ty == "i32") {
        xa_be_a64_emit_store_off_onto(
            sym("x"),
            0,
            31,
            ret_off,
            17,
            cons(vec![sym("bl"), "rt_ffi_val_to_i32"], acc)
        )
    } else if (ret_ty == "u32") {
        xa_be_a64_emit_store_off_onto(
            sym("x"),
            0,
            31,
            ret_off,
            17,
            cons(vec![sym("bl"), "rt_ffi_val_to_u32"], acc)
        )
    } else if (ret_ty == "bool") {
        let __th_1 = acc;
        let __th_2 = cons(vec![sym("cmp-i"), 0, 7], __th_1);
        let __th_3 = cons(vec![sym("cset"), 0, "ne"], __th_2);
        xa_be_a64_emit_store_off_onto(sym("x"), 0, 31, ret_off, 17, __th_3)
    } else if (ret_ty == "f64") {
        xa_be_a64_emit_store_off_onto(
            sym("d"),
            0,
            31,
            ret_off,
            17,
            cons(vec![sym("bl"), "rt_ffi_val_to_f64"], acc)
        )
    } else if (ret_ty == "f32") {
        let __th_1 = acc;
        let __th_2 = cons(vec![sym("bl"), "rt_ffi_val_to_f64"], __th_1);
        let __th_3 = cons(vec![sym("fcvt-sd"), 0, 0], __th_2);
        xa_be_a64_emit_store_off_onto(sym("s"), 0, 31, ret_off, 17, __th_3)
    } else {
        panic!("{}", concat("xa-be-a64-emit-export-c-tramp: unsupported FFI return type: ", ret_ty.to_string()));
    }
}

/// Emit the C-ABI error return sentinel in `x0` (or `d0` for `f32`/`f64`); `on-err=0` keeps `movz x0, #0` byte-identical.
pub fn xa_be_a64_tramp_err_ret(ret_ty: Val, on_err: Val, acc: Val) -> Val {
    if (ret_ty == "void") {
        acc
    } else if ((ret_ty == "f64") || (ret_ty == "f32")) {
        cons(vec![sym("fmov-dx"), 0, 31], acc)
    } else if (on_err.is_none() || (on_err == 0)) {
        cons(vec![sym("movz"), 0, 0, 0], acc)
    } else {
        xa_be_a64_emit_imm64_onto(0, on_err, acc)
    }
}

/// Emit zero/0.0 error sentinel in C ABI return register (`x0` or `d0`).
pub fn xa_be_a64_tramp_zero_ret(ret_ty: Val, acc: Val) -> Val {
    xa_be_a64_tramp_err_ret(ret_ty, 0, acc)
}

/// Standalone TC acquisition onto acc: x0 = rt_sa_main_tc only when sp lies inside the registered main-thread stack
/// [TC[504] - 64 KiB, rt_sa_main_sp_hi), else branch to fail-lbl (never trusts the caller's callee-saved x28).
pub fn xa_be_a64_tramp_sa_tc_onto(c_sym: Val, fail_lbl: Val, acc: Val) -> Val {
    let ok_lbl = concat(".Ltramp_saok_", c_sym);
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("adr-ldr-x"), 0, "rt_sa_main_tc"], __th_1);
    let __th_3 = cons(vec![sym("cbz"), 0, fail_lbl], __th_2);
    let __th_4 = cons(vec![sym("adr-ldr-x"), 17, "rt_sa_main_sp_hi"], __th_3);
    let __th_5 = cons(vec![sym("add-i"), 16, 31, 0], __th_4);
    let __th_6 = cons(vec![sym("cmp-r"), 16, 17], __th_5);
    let __th_7 = cons(vec![sym("bcond"), "hs", fail_lbl], __th_6);
    let __th_8 = cons(vec![sym("ldr-x"), 17, 0, 504], __th_7);
    let __th_9 = cons(vec![sym("movz"), 9, 1, 1], __th_8);
    let __th_10 = cons(vec![sym("cmp-r"), 17, 9], __th_9);
    let __th_11 = cons(vec![sym("bcond"), "lo", ok_lbl], __th_10);
    let __th_12 = cons(vec![sym("sub-r"), 17, 17, 9], __th_11);
    let __th_13 = cons(vec![sym("cmp-r"), 16, 17], __th_12);
    let __th_14 = cons(vec![sym("bcond"), "lo", fail_lbl], __th_13);
    cons(vec![sym("lbl"), ok_lbl], __th_14)
}

/// Clear the TC's pending error and release-decrement the aggregate only on its 1 -> 0 transition.
/// Uses ARMv8.1-A `ldaddal-x` when `lse-p` is set, else baseline ARMv8.0 exclusives.
pub fn xa_be_a64_tramp_clear_err_onto(lib_p: Val, lse_p: Val, done: Val, retry: Val, acc: Val) -> Val {
    if (!al_truthy(&(lib_p))) {
        xa_be_a64_emit_store_off_onto(sym("x"), 31, 28, 70048, 17, acc)
    } else {
        let a0 = {
            let __th_1 = acc;
            let __th_2 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 70048, 17, __th_1);
            let __th_3 = cons(vec![sym("cbz"), 16, done], __th_2);
            let __th_4 = xa_be_a64_emit_store_off_onto(sym("x"), 31, 28, 70048, 17, __th_3);
            cons(vec![sym("adr-lbl"), 17, "rt_lib_err_active"], __th_4)
        };
        if al_truthy(&(lse_p)) {
            let __th_1 = a0;
            let __th_2 = cons(vec![sym("movn"), 16, 0, 0], __th_1);
            let __th_3 = cons(vec![sym("ldaddal-x"), 16, 31, 17], __th_2);
            cons(vec![sym("lbl"), done], __th_3)
        } else {
            let __th_1 = a0;
            let __th_2 = cons(vec![sym("lbl"), retry], __th_1);
            let __th_3 = cons(vec![sym("ldaxr-x"), 16, 17], __th_2);
            let __th_4 = cons(vec![sym("sub-i"), 16, 16, 1], __th_3);
            let __th_5 = cons(vec![sym("stlxr-x"), 9, 16, 17], __th_4);
            let __th_6 = cons(vec![sym("cbnz"), 9, retry], __th_5);
            cons(vec![sym("lbl"), done], __th_6)
        }
    }
}

/// Collect bitmasks `(gmask . fmask)` of incoming GPR (`x0..x7`) and FPR (`d0..d7`) register lanes used by `cls-list`.
// local
fn xa_be_a64_tramp_lane_masks(cls_list: Val, gm: Val, fm: Val) -> Val {
    if cls_list.is_none() {
        cons(gm, fm)
    } else {
        let e = head(cls_list);
        let cls = nth(1, e);
        if (cls == "gpr") {
            xa_be_a64_tramp_lane_masks(tail(cls_list), (gm | al_wrap((1 << (nth(2, e) & 63)))), fm)
        } else if (cls == "fpr") {
            xa_be_a64_tramp_lane_masks(tail(cls_list), gm, (fm | al_wrap((1 << (nth(2, e) & 63)))))
        } else if (cls == "cbytes") {
            let p0 = nth(2, e);
            let p1 = nth(3, e);
            let gm1 = (if (head(p0) == "gpr") { (gm | al_wrap((1 << (tail(p0) & 63)))) } else { gm });
            let gm2 = (if (head(p1) == "gpr") { (gm1 | al_wrap((1 << (tail(p1) & 63)))) } else { gm1 });
            xa_be_a64_tramp_lane_masks(tail(cls_list), gm2, fm)
        } else {
            xa_be_a64_tramp_lane_masks(tail(cls_list), gm, fm)
        }
    }
}

/// Expand register bitmask `mask` (bits 0..7) into ascending `(reg . base-off + reg*8)` staging pairs.
// local
fn xa_be_a64_tramp_mask_pairs(mask: Val, r: Val, base_off: Val, acc: Val) -> Val {
    if (r > 7) {
        reverse(acc)
    } else {
        xa_be_a64_tramp_mask_pairs(mask, al_wrap((r + 1)), base_off, if (!((mask & al_wrap((1 << (r & 63)))) == 0)) {
            cons(cons(r, al_wrap((base_off + al_wrap((r * 8))))), acc)
        } else {
            acc
        })
    }
}

/// Emit AArch64 fast (4-slot, TC[70040]==TC[70072]==TC[70064]==0) vs reentrant (15-slot) TC entry and catch barrier.
// local
fn xa_be_a64_tramp_entry_onto(c_sym: Val, tc_specs: Val, base: Val, reent_off: Val, lib_p: Val, tgt_desc: Val, lse_p: Val, out_p: Val, acc: Val) -> Val {
    let reent_in = concat(".Ltramp_rin_", c_sym);
    let body_lbl = concat(".Ltramp_body_", c_sym);
    let catch_f = concat(".Ltramp_catf_", c_sym);
    let catch_r = concat(".Ltramp_catr_", c_sym);
    let cb_zero = concat(".Ltramp_cbz_", c_sym);
    let cb_nj = concat(".Ltramp_cbn_", c_sym);
    let cb_push = concat(".Ltramp_cbp_", c_sym);
    let a_f = {
        let __th_1 = acc;
        let __th_2 = xa_be_a64_emit_load_off_onto(sym("x"), 9, 28, 70040, 17, __th_1);
        let __th_3 = xa_be_a64_emit_load_off_onto(sym("x"), 10, 28, 70072, 17, __th_2);
        let __th_4 = cons(vec![sym("orr-r"), 9, 9, 10], __th_3);
        let __th_5 = xa_be_a64_emit_load_off_onto(sym("x"), 10, 28, 70064, 17, __th_4);
        let __th_6 = cons(vec![sym("orr-r"), 9, 9, 10], __th_5);
        let __th_7 = cons(vec![sym("cbnz"), 9, reent_in], __th_6);
        let __th_8 = xa_be_a64_emit_store_off_onto(sym("x"), 31, 31, reent_off, 17, __th_7);
        let __th_9 = cons(vec![sym("movz"), 16, 1, 0], __th_8);
        let __th_10 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 70040, 17, __th_9);
        let __th_11 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 320, 17, __th_10);
        let __th_12 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 31, al_wrap((base + 304)), 17, __th_11);
        let __th_13 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 504, 17, __th_12);
        let __th_14 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 31, al_wrap((base + 312)), 17, __th_13);
        let __th_15 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 65496, 17, __th_14);
        let __th_16 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 31, al_wrap((base + 368)), 17, __th_15);
        let __th_17 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 216, 17, __th_16);
        let __th_18 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 31, al_wrap((base + 384)), 17, __th_17);
        let __th_19 = xa_be_a64_emit_store_off_onto(sym("x"), 29, 28, 344, 17, __th_18);
        let __th_20 = cons(vec![sym("add-i"), 16, 31, 0], __th_19);
        let __th_21 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 352, 17, __th_20);
        let __th_22 = cons(vec![sym("adr-lbl"), 16, catch_f], __th_21);
        let __th_23 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 360, 17, __th_22);
        let __th_24 = cons(vec![sym("add-i12"), 10, 28, 2], __th_23);
        let __th_25 = cons(vec![sym("add-i"), 10, 10, 512], __th_24);
        let __th_26 = cons(vec![sym("str-x"), 31, 10, 0], __th_25);
        let __th_27 = cons(vec![sym("str-x"), 29, 10, 8], __th_26);
        let __th_28 = cons(vec![sym("add-i"), 16, 31, 0], __th_27);
        let __th_29 = cons(vec![sym("str-x"), 16, 10, 16], __th_28);
        let __th_30 = cons(vec![sym("adr-lbl"), 16, "rt_bad_ret"], __th_29);
        let __th_31 = cons(vec![sym("str-x"), 16, 10, 24], __th_30);
        let __th_32 = cons(vec![sym("str-x"), 10, 28, 208], __th_31);
        let __th_33 = cons(vec![sym("b"), body_lbl], __th_32);
        let __th_34 = cons(vec![sym("lbl"), reent_in], __th_33);
        let __th_35 = cons(vec![sym("movz"), 16, 1, 0], __th_34);
        let __th_36 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 31, reent_off, 17, __th_35);
        let __th_37 = xa_be_a64_tramp_save_tc_opt(tc_specs, base, out_p, __th_36);
        let __th_38 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 70040, 17, __th_37);
        let __th_39 = cons(vec![sym("add-i"), 16, 16, 1], __th_38);
        xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 70040, 17, __th_39)
    };
    let __th_1 = a_f;
    let __th_2 = xa_be_a64_emit_store_off_onto(sym("x"), 29, 28, 344, 17, __th_1);
    let __th_3 = cons(vec![sym("add-i"), 16, 31, 0], __th_2);
    let __th_4 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 352, 17, __th_3);
    let __th_5 = cons(vec![sym("adr-lbl"), 16, catch_r], __th_4);
    let __th_6 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 360, 17, __th_5);
    let __th_7 = cons(vec![sym("ldr-x"), 9, 28, 208], __th_6);
    let __th_8 = cons(vec![sym("cmp-i"), 9, 0], __th_7);
    let __th_9 = cons(vec![sym("bcond"), "eq", cb_zero], __th_8);
    let __th_10 = cons(vec![sym("add-i"), 10, 9, 32], __th_9);
    let __th_11 = cons(vec![sym("add-i12"), 11, 28, 15], __th_10);
    let __th_12 = cons(vec![sym("add-i"), 11, 11, 1952], __th_11);
    let __th_13 = cons(vec![sym("cmp-r"), 10, 11], __th_12);
    let __th_14 = cons(vec![sym("bcond"), "ne", cb_nj], __th_13);
    let __th_15 = cons(vec![sym("add-i12"), 10, 28, 16], __th_14);
    let __th_16 = cons(vec![sym("add-i"), 10, 10, 1088], __th_15);
    let __th_17 = cons(vec![sym("b"), cb_push], __th_16);
    let __th_18 = cons(vec![sym("lbl"), cb_nj], __th_17);
    let __th_19 = cons(vec![sym("add-i12"), 11, 28, 17], __th_18);
    let __th_20 = cons(vec![sym("cmp-r"), 10, 11], __th_19);
    let __th_21 = cons(
        vec![
            if (al_truthy(&(lib_p)) && (!al_truthy(&(xa_obj_leaf_short_catch_p(tgt_desc))))) {
                sym("bcond-far")
            } else {
                sym("bcond")
            },
            "cs",
            "rt_err_catch_depth"
        ],
        __th_20
    );
    let __th_22 = cons(vec![sym("b"), cb_push], __th_21);
    let __th_23 = cons(vec![sym("lbl"), cb_zero], __th_22);
    let __th_24 = cons(vec![sym("add-i12"), 10, 28, 2], __th_23);
    let __th_25 = cons(vec![sym("add-i"), 10, 10, 512], __th_24);
    let __th_26 = cons(vec![sym("lbl"), cb_push], __th_25);
    let __th_27 = cons(vec![sym("str-x"), 9, 10, 0], __th_26);
    let __th_28 = cons(vec![sym("str-x"), 29, 10, 8], __th_27);
    let __th_29 = cons(vec![sym("add-i"), 16, 31, 0], __th_28);
    let __th_30 = cons(vec![sym("str-x"), 16, 10, 16], __th_29);
    let __th_31 = cons(vec![sym("adr-lbl"), 16, "rt_bad_ret"], __th_30);
    let __th_32 = cons(vec![sym("str-x"), 16, 10, 24], __th_31);
    let __th_33 = cons(vec![sym("str-x"), 10, 28, 208], __th_32);
    let __th_34 = cons(vec![sym("lbl"), body_lbl], __th_33);
    xa_be_a64_tramp_clear_err_onto(lib_p, lse_p, concat(".Ltramp_clre_", c_sym), concat(".Ltramp_retre_", c_sym), __th_34)
}

/// Emit AArch64 normal-return TC restoration with inline TC[70064] cleanup guards (4-slot fast vs 15-slot reentrant).
// local
fn xa_be_a64_tramp_exit_onto(c_sym: Val, tc_specs: Val, base: Val, reent_off: Val, lib_p: Val, lse_p: Val, out_p: Val, acc: Val) -> Val {
    let reent_ex = concat(".Ltramp_rex_", c_sym);
    let cln_f = concat(".Ltramp_clnf_", c_sym);
    let cln_r = concat(".Ltramp_clnr_", c_sym);
    let epi_ok = concat(".Ltramp_epok_", c_sym);
    let __th_1 = acc;
    let __th_2 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 31, reent_off, 17, __th_1);
    let __th_3 = cons(vec![sym("cbnz"), 16, reent_ex], __th_2);
    let __th_4 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 70064, 17, __th_3);
    let __th_5 = cons(vec![sym("cbz"), 16, cln_f], __th_4);
    let __th_6 = cons(vec![sym("movz"), 0, 0, 0], __th_5);
    let __th_7 = cons(vec![sym("bl"), "rt_ffi_cleanup_unwind"], __th_6);
    let __th_8 = cons(vec![sym("lbl"), cln_f], __th_7);
    let __th_9 = xa_be_a64_emit_store_off_onto(sym("x"), 31, 28, 208, 17, __th_8);
    let __th_10 = xa_be_a64_emit_store_off_onto(sym("x"), 31, 28, 200, 17, __th_9);
    let __th_11 = xa_be_a64_emit_store_off_onto(sym("x"), 31, 28, 224, 17, __th_10);
    let __th_12 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 31, al_wrap((base + 304)), 17, __th_11);
    let __th_13 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 320, 17, __th_12);
    let __th_14 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 31, al_wrap((base + 312)), 17, __th_13);
    let __th_15 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 504, 17, __th_14);
    let __th_16 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 31, al_wrap((base + 368)), 17, __th_15);
    let __th_17 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 65496, 17, __th_16);
    let __th_18 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 31, al_wrap((base + 384)), 17, __th_17);
    let __th_19 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 216, 17, __th_18);
    let __th_20 = xa_be_a64_emit_store_off_onto(sym("x"), 31, 28, 70040, 17, __th_19);
    let __th_21 = cons(vec![sym("b"), epi_ok], __th_20);
    let __th_22 = cons(vec![sym("lbl"), reent_ex], __th_21);
    let __th_23 = xa_be_a64_emit_load_off_onto(sym("x"), 0, 31, al_wrap((base + 400)), 17, __th_22);
    let __th_24 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 70064, 17, __th_23);
    let __th_25 = cons(vec![sym("cmp-r"), 16, 0], __th_24);
    let __th_26 = cons(vec![sym("bcond"), "eq", cln_r], __th_25);
    let __th_27 = cons(vec![sym("bl"), "rt_ffi_cleanup_unwind"], __th_26);
    let __th_28 = cons(vec![sym("lbl"), cln_r], __th_27);
    let __th_29 = xa_be_a64_tramp_rest_tc_opt(tc_specs, base, out_p, __th_28);
    let __th_30 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 70040, 17, __th_29);
    let __th_31 = cons(vec![sym("sub-i"), 16, 16, 1], __th_30);
    let __th_32 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 70040, 17, __th_31);
    let __th_33 = cons(vec![sym("lbl"), epi_ok], __th_32);
    let __th_34 = xa_be_a64_tramp_clear_err_onto(lib_p, lse_p, concat(".Ltramp_clrx_", c_sym), concat(".Ltramp_retrx_", c_sym), __th_33);
    let __th_35 = xa_be_a64_emit_store_off_onto(sym("x"), 27, 28, 70016, 17, __th_34);
    xa_be_a64_emit_store_off_onto(sym("x"), 26, 28, 70024, 17, __th_35)
}

/// Emit AArch64 nogc fast and reentrant catch handlers (never restores staged incoming volatile lanes).
// local
fn xa_be_a64_tramp_catch_onto(c_sym: Val, tc_specs: Val, base: Val, ret_ty: Val, on_err: Val, out_p: Val, epi_lbl: Val, acc: Val) -> Val {
    let catch_f = concat(".Ltramp_catf_", c_sym);
    let catch_r = concat(".Ltramp_catr_", c_sym);
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("lbl"), catch_f], __th_1);
    let __th_3 = cons(vec![sym("movz"), 19, 7, 0], __th_2);
    let __th_4 = cons(vec![sym("movz"), 20, 7, 0], __th_3);
    let __th_5 = cons(vec![sym("movz"), 21, 7, 0], __th_4);
    let __th_6 = cons(vec![sym("movz"), 22, 7, 0], __th_5);
    let __th_7 = xa_be_a64_emit_load_off_onto(sym("x"), 29, 28, 344, 17, __th_6);
    let __th_8 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 352, 17, __th_7);
    let __th_9 = cons(vec![sym("add-i"), 31, 16, 0], __th_8);
    let __th_10 = cons(vec![sym("bl"), "rt_ffi_set_last_err_val"], __th_9);
    let __th_11 = xa_be_a64_emit_load_off_onto(sym("x"), 0, 31, al_wrap((base + 368)), 17, __th_10);
    let __th_12 = cons(vec![sym("movz"), 1, 1, 0], __th_11);
    let __th_13 = cons(vec![sym("bl"), "rt_arena_unwind_to_depth"], __th_12);
    let __th_14 = cons(vec![sym("movz"), 0, 0, 0], __th_13);
    let __th_15 = cons(vec![sym("bl"), "rt_ffi_cleanup_unwind"], __th_14);
    let __th_16 = xa_be_a64_emit_store_off_onto(sym("x"), 31, 28, 208, 17, __th_15);
    let __th_17 = xa_be_a64_emit_store_off_onto(sym("x"), 31, 28, 63392, 17, __th_16);
    let __th_18 = xa_be_a64_emit_store_off_onto(sym("x"), 31, 28, 200, 17, __th_17);
    let __th_19 = xa_be_a64_emit_store_off_onto(sym("x"), 31, 28, 224, 17, __th_18);
    let __th_20 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 31, al_wrap((base + 304)), 17, __th_19);
    let __th_21 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 320, 17, __th_20);
    let __th_22 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 31, al_wrap((base + 312)), 17, __th_21);
    let __th_23 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 504, 17, __th_22);
    let __th_24 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 31, al_wrap((base + 368)), 17, __th_23);
    let __th_25 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 65496, 17, __th_24);
    let __th_26 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 31, al_wrap((base + 384)), 17, __th_25);
    let __th_27 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 216, 17, __th_26);
    let __th_28 = xa_be_a64_emit_store_off_onto(sym("x"), 27, 28, 70016, 17, __th_27);
    let __th_29 = xa_be_a64_emit_store_off_onto(sym("x"), 26, 28, 70024, 17, __th_28);
    let __th_30 = xa_be_a64_emit_store_off_onto(sym("x"), 31, 28, 70040, 17, __th_29);
    let __th_31 = xa_be_a64_tramp_err_ret(ret_ty, on_err, __th_30);
    let __th_32 = cons(vec![sym("b"), epi_lbl], __th_31);
    let __th_33 = cons(vec![sym("lbl"), catch_r], __th_32);
    let __th_34 = cons(vec![sym("movz"), 19, 7, 0], __th_33);
    let __th_35 = cons(vec![sym("movz"), 20, 7, 0], __th_34);
    let __th_36 = cons(vec![sym("movz"), 21, 7, 0], __th_35);
    let __th_37 = cons(vec![sym("movz"), 22, 7, 0], __th_36);
    let __th_38 = xa_be_a64_emit_load_off_onto(sym("x"), 29, 28, 344, 17, __th_37);
    let __th_39 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 352, 17, __th_38);
    let __th_40 = cons(vec![sym("add-i"), 31, 16, 0], __th_39);
    let __th_41 = cons(vec![sym("bl"), "rt_ffi_set_last_err_val"], __th_40);
    let __th_42 = xa_be_a64_emit_load_off_onto(sym("x"), 0, 31, al_wrap((base + 368)), 17, __th_41);
    let __th_43 = cons(vec![sym("movz"), 1, 1, 0], __th_42);
    let __th_44 = cons(vec![sym("bl"), "rt_arena_unwind_to_depth"], __th_43);
    let __th_45 = xa_be_a64_emit_load_off_onto(sym("x"), 0, 31, al_wrap((base + 400)), 17, __th_44);
    let __th_46 = cons(vec![sym("bl"), "rt_ffi_cleanup_unwind"], __th_45);
    let __th_47 = xa_be_a64_tramp_rest_tc_opt(tc_specs, base, out_p, __th_46);
    let __th_48 = cons(vec![sym("movz"), 16, 1, 0], __th_47);
    let __th_49 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 70048, 17, __th_48);
    let __th_50 = xa_be_a64_emit_store_off_onto(sym("x"), 27, 28, 70016, 17, __th_49);
    let __th_51 = xa_be_a64_emit_store_off_onto(sym("x"), 26, 28, 70024, 17, __th_50);
    let __th_52 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 70040, 17, __th_51);
    let __th_53 = cons(vec![sym("sub-i"), 16, 16, 1], __th_52);
    let __th_54 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 70040, 17, __th_53);
    let __th_55 = xa_be_a64_tramp_err_ret(ret_ty, on_err, __th_54);
    cons(vec![sym("b"), epi_lbl], __th_55)
}

/// Emit an AArch64 C-ABI entry trampoline (shared by export-c and static ffi-callback thunks) for 0..16 params,
/// with explicit `lse-p`, `:on-error` sentinel `on-err`, optional outlined TC helpers (`out-p`), classified-lane
/// incoming argument staging, 4-slot fast path (TC[70040]==TC[70072]==TC[70064]==0), and inline TC[70064] guards.
pub fn xa_be_a64_emit_c_tramp_core_lse_err_opt(c_sym: Val, alien_fn: Val, params: Val, ret_ty: Val, lib_p: Val, tgt_desc: Val, lse_p: Val, on_err: Val, out_p: Val) -> Val {
    let m = xa_list_len(params);
    let cls_list = xa_be_a64_classify_args(params, tgt_desc, 0);
    let gc_bytes = xa_be_a64_align_up(al_wrap((al_wrap((m + 3)) * 8)), 16);
    let tramp_fp_off = al_wrap((gc_bytes - 16));
    let base = gc_bytes;
    let frame_sz = al_wrap((base + 432));
    let ret_off = al_wrap((base + 408));
    let reent_off = al_wrap((base + 416));
    let fail_lbl = concat(".Ltramp_fail_", c_sym);
    let epi_lbl = concat(".Ltramp_epi_", c_sym);
    let c_gprs = xa_append_fast(
        vec![cons(29, base), cons(30, al_wrap((base + 8)))],
        xa_be_a64_tramp_reg_pairs(19, 28, al_wrap((base + 16)), None)
    );
    let c_fprs = xa_be_a64_tramp_reg_pairs(8, 15, al_wrap((base + 96)), None);
    let lmasks = xa_be_a64_tramp_lane_masks(cls_list, 0, 0);
    let in_gprs = xa_be_a64_tramp_mask_pairs(head(lmasks), 0, al_wrap((base + 160)), None);
    let in_fprs = xa_be_a64_tramp_mask_pairs(tail(lmasks), 0, al_wrap((base + 224)), None);
    let tc_specs = xa_be_a64_tramp_tc_specs();
    let a0 = vec![vec![sym("lbl"), c_sym]];
    let a1 = xa_be_a64_emit_add_off_onto(31, 31, al_wrap((0 - frame_sz)), 17, a0);
    let a2 = xa_be_a64_tramp_save_regs(sym("x"), c_gprs, a1);
    let a3 = xa_be_a64_tramp_save_regs(sym("d"), c_fprs, a2);
    let a4 = xa_be_a64_tramp_save_regs(sym("x"), in_gprs, a3);
    let a5 = xa_be_a64_tramp_save_regs(sym("d"), in_fprs, a4);
    let a5b = if al_truthy(&(lib_p)) {
        cons(vec![sym("bl"), "rt_lib_attach_tc"], a5)
    } else {
        xa_be_a64_tramp_sa_tc_onto(c_sym, fail_lbl, a5)
    };
    let a6 = {
        let __th_1 = a5b;
        let __th_2 = cons(vec![sym("cbz"), 0, fail_lbl], __th_1);
        let __th_3 = cons(vec![sym("mov-rr"), 28, 0], __th_2);
        let __th_4 = xa_be_a64_emit_load_off_onto(sym("x"), 27, 28, 70016, 17, __th_3);
        xa_be_a64_emit_load_off_onto(sym("x"), 26, 28, 70024, 17, __th_4)
    };
    let a8 = {
        let __th_1 = a6;
        let __th_2 = xa_be_a64_emit_add_off_onto(29, 31, tramp_fp_off, 17, __th_1);
        let __th_3 = cons(vec![sym("str-x"), 31, 29, 0], __th_2);
        let __th_4 = xa_be_a64_emit_imm64_onto(16, m, __th_3);
        let __th_5 = cons(vec![sym("stur-x"), 16, 29, -8], __th_4);
        let __th_6 = cons(vec![sym("movz"), 16, 7, 0], __th_5);
        let __th_7 = xa_be_a64_tramp_init_gc_slots(0, m, __th_6);
        let __th_8 = cons(vec![sym("movz"), 19, 7, 0], __th_7);
        let __th_9 = cons(vec![sym("movz"), 20, 7, 0], __th_8);
        let __th_10 = cons(vec![sym("movz"), 21, 7, 0], __th_9);
        cons(vec![sym("movz"), 22, 7, 0], __th_10)
    };
    let a9 = xa_be_a64_tramp_entry_onto(c_sym, tc_specs, base, reent_off, lib_p, tgt_desc, lse_p, out_p, a8);
    let a10 = {
        let __th_1 = a9;
        let __th_2 = xa_be_a64_tramp_marshal_args_cls(params, cls_list, base, frame_sz, __th_1);
        let __th_3 = xa_be_a64_tramp_load_alien_args(0, m, __th_2);
        let __th_4 = cons(vec![sym("bl"), alien_fn], __th_3);
        xa_be_a64_tramp_marshal_ret(ret_ty, ret_off, __th_4)
    };
    let a11 = xa_be_a64_tramp_exit_onto(c_sym, tc_specs, base, reent_off, lib_p, lse_p, out_p, a10);
    let a12 = (if (ret_ty == "void") { a11 } else { (if (ret_ty == "f64") { xa_be_a64_emit_load_off_onto(sym("d"), 0, 31, ret_off, 17, a11) } else { (if (ret_ty == "f32") { xa_be_a64_emit_load_off_onto(sym("s"), 0, 31, ret_off, 17, a11) } else { xa_be_a64_emit_load_off_onto(sym("x"), 0, 31, ret_off, 17, a11) }) }) });
    let a13 = cons(vec![sym("b"), epi_lbl], a12);
    let a14 = xa_be_a64_tramp_catch_onto(c_sym, tc_specs, base, ret_ty, on_err, out_p, epi_lbl, a13);
    let a15 = {
        let __th_1 = a14;
        let __th_2 = cons(vec![sym("lbl"), fail_lbl], __th_1);
        let __th_3 = xa_be_a64_tramp_err_ret(ret_ty, on_err, __th_2);
        let __th_4 = cons(vec![sym("lbl"), epi_lbl], __th_3);
        let __th_5 = xa_be_a64_tramp_load_regs(sym("d"), c_fprs, __th_4);
        let __th_6 = xa_be_a64_tramp_load_regs(sym("x"), c_gprs, __th_5);
        let __th_7 = xa_be_a64_emit_add_off_onto(31, 31, frame_sz, 17, __th_6);
        cons(vec![sym("ret")], __th_7)
    };
    reverse(a15)
}

/// Emit a self-contained AArch64 C-ABI entry trampoline with explicit `lse-p` and `:on-error` sentinel `on-err`.
pub fn xa_be_a64_emit_c_tramp_core_lse_err(c_sym: Val, alien_fn: Val, params: Val, ret_ty: Val, lib_p: Val, tgt_desc: Val, lse_p: Val, on_err: Val) -> Val {
    xa_be_a64_emit_c_tramp_core_lse_err_opt(c_sym, alien_fn, params, ret_ty, lib_p, tgt_desc, lse_p, on_err, None)
}

/// Emit an AArch64 C-ABI entry trampoline with explicit `lse-p` and default zero error sentinel.
pub fn xa_be_a64_emit_c_tramp_core_lse(c_sym: Val, alien_fn: Val, params: Val, ret_ty: Val, lib_p: Val, tgt_desc: Val, lse_p: Val) -> Val {
    xa_be_a64_emit_c_tramp_core_lse_err(c_sym, alien_fn, params, ret_ty, lib_p, tgt_desc, lse_p, 0)
}

/// Qualify AAPCS64 register-only FFI signatures: <= 8 GPR (int/ptr/bool) and <= 8 FPR (`f64`) params,
/// returning `i64`/`int`/`bool`/`void`/`f64`.
pub fn xa_be_a64_leaf_sig_ok_2(params: Val, ret_ty: Val, ng: Val, nf: Val) -> Val {
    if params.is_none() {
        xa_be_a64_in_list_p(ret_ty, vec!["i64", "int", "bool", "void", "f64"])
    } else {
        let fty = xa_be_x64_param_fty(head(params));
        if (fty == "f64") {
            if (nf < 8) {
                xa_be_a64_leaf_sig_ok_2(tail(params), ret_ty, ng, al_wrap((nf + 1)))
            } else {
                None
            }
        } else if (al_truthy(&(xa_be_x64_leaf_int_fty_p(fty))) || (fty == "bool")) {
            if (ng < 8) {
                xa_be_a64_leaf_sig_ok_2(tail(params), ret_ty, al_wrap((ng + 1)), nf)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Qualify AAPCS64 register-only FFI signatures starting from GPR count `n` and 0 FPRs.
pub fn xa_be_a64_leaf_sig_ok_p(params: Val, ret_ty: Val, n: Val) -> Val {
    xa_be_a64_leaf_sig_ok_2(params, ret_ty, n, 0)
}

/// Share the architecture-independent AIR-L proof with x64: strict val/SSA
/// shape, scalar allowlist, unique blocks and a greatest fixpoint for fixnum returns.
pub fn xa_be_a64_leaf_air_ok_p(fn_: Val, params: Val, ret_ty: Val) -> Val {
    if al_truthy(&(xa_be_a64_leaf_sig_ok_p(params, ret_ty, 0))) {
        xa_be_x64_leaf_air_ok_p(fn_, params, ret_ty)
    } else {
        None
    }
}

/// Record which GPR argument registers the C entry will initialize to tagged fixnums (skipping `f64` params).
pub fn xa_be_a64_leaf_fix_regs(params: Val, i: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        let fty = xa_be_x64_param_fty(head(params));
        if (fty == "f64") {
            xa_be_a64_leaf_fix_regs(tail(params), i, acc)
        } else if al_truthy(&(xa_be_leaf_tagged_fty_p(fty))) {
            xa_be_a64_leaf_fix_regs(tail(params), al_wrap((i + 1)), cons(i, acc))
        } else {
            xa_be_a64_leaf_fix_regs(tail(params), al_wrap((i + 1)), acc)
        }
    }
}

/// Identify the only removable stack check: the canonical frameless check, at
/// entry. A sized guard, or this sequence anywhere else, remains a proof failure.
pub fn xa_be_a64_leaf_stack_tail(xs: Val) -> Val {
    if ((head(xs) == vec![sym("ldr-x"), 16, 28, 504]) &&
        (nth(1, xs) == vec![sym("cmp-sp"), 31, 16]) &&
        (nth(2, xs) == vec![sym("bcond"), "ls", "rt_sb_stack_err"])) {
        tail(tail(tail(xs)))
    } else {
        xs
    }
}

/// Remove only entry tag-check branches on proven fixnum arguments/copies.
/// Do not carry facts beyond the straight-line prefix. The MIR walk below
/// starts with *no* valid NZCV or scratch values, including any from a removed guard.
pub fn xa_be_a64_leaf_strip_head(xs: Val, fixr: Val, acc: Val) -> Val {
    let ins = head(xs);
    let op = head(ins);
    let r = nth(1, ins);
    let next = nth(1, xs);
    if (al_eq(op, sym("tst-bm")) &&
        (ins == vec![sym("tst-bm"), r, 0, 2]) &&
        al_truthy(&(xa_be_a64_in_list_p(r, fixr))) &&
        al_eq(head(next), sym("bcond")) &&
        (nth(1, next) == "ne")) {
        xa_be_a64_leaf_strip_head(tail(tail(xs)), fixr, acc)
    } else if al_eq(op, sym("mov-rr")) {
        let new = xa_be_x64_leaf_drop_reg(r, fixr, None);
        xa_be_a64_leaf_strip_head(tail(xs), (if al_truthy(&(xa_be_a64_in_list_p(nth(2, ins), fixr))) { cons(r, new) } else { new }), cons(ins, acc))
    } else {
        xa_rev_prepend(acc, xs)
    }
}

/// Index actual branch targets and reject duplicate label spellings even when
/// their underlying IR atoms differ. The removed function entry is never a target.
pub fn xa_be_a64_leaf_labels(xs: Val, i: Val, lm: Val, spellings: Val) -> Val {
    if xs.is_none() {
        lm
    } else if al_eq(head(head(xs)), sym("lbl")) {
        let l = nth(1, head(xs));
        let s = l.to_string();
        if (l.is_none() || spellings.contains_key(s) || (!(head(xs) == vec![sym("lbl"), l]))) {
            sym("fail")
        } else {
            xa_be_a64_leaf_labels(tail(xs), al_wrap((i + 1)), map_put(lm, l, i), map_put(spellings, s, true))
        }
    } else {
        xa_be_a64_leaf_labels(tail(xs), al_wrap((i + 1)), lm, spellings)
    }
}

/// Map A64 condition codes to the NZCV bits they can observe (bits 23..20).
/// Treat unsupported conditions as proof failures, not as flag-preserving ops.
pub fn xa_be_a64_leaf_cc_mask(cc: Val) -> Val {
    if ((cc == "eq") || (cc == "ne")) {
        4194304
    } else if al_truthy(&(xa_be_a64_in_list_p(cc, vec!["cs", "hs", "cc", "lo"]))) {
        2097152
    } else if ((cc == "mi") || (cc == "pl")) {
        8388608
    } else if ((cc == "vs") || (cc == "vc")) {
        1048576
    } else if ((cc == "hi") || (cc == "ls")) {
        6291456
    } else if ((cc == "ge") || (cc == "lt")) {
        9437184
    } else if ((cc == "gt") || (cc == "le")) {
        13631488
    } else {
        -1
    }
}

/// Prove a read uses an initialized x0..x17, or the zero register only in an
/// encoding field that cannot denote SP. A64 position 31 is not uniformly XZR.
pub fn xa_be_a64_leaf_read_p(r: Val, defs: Val, zr_p: Val) -> Val {
    al_or(
        (if al_truthy(&(zr_p)) { (r == 31) } else { None }),
        || (numberp(r) && ((r >= 0) && ((r <= 17) && (!((defs & al_wrap((1 << (r & 63)))) == 0)))))
    )
}

/// Check the read operands of a whitelist entry, each identified by MIR position.
pub fn xa_be_a64_leaf_reads_p(ins: Val, positions: Val, defs: Val, zr_p: Val) -> Val {
    if positions.is_none() {
        true
    } else {
        if al_truthy(&(xa_be_a64_leaf_read_p(nth(head(positions), ins), defs, zr_p))) {
            xa_be_a64_leaf_reads_p(ins, tail(positions), defs, zr_p)
        } else {
            None
        }
    }
}

/// Check one opcode's exact shape and operand positions, and generate its
/// definite writes. Reading flags is checked before, never after, defining them.
pub fn xa_be_a64_leaf_transfer(ins: Val, defs: Val, arity: Val, reads: Val, zr_p: Val, write_p: Val, cc_pos: Val, flags_def: Val) -> Val {
    let dst = nth(1, ins);
    let cc = (if al_truthy(&(cc_pos)) { xa_be_a64_leaf_cc_mask(nth(cc_pos, ins)) } else { 0 });
    if ((xa_list_len(ins) == arity) &&
        ((!al_truthy(&(write_p))) || (numberp(dst) && (dst >= 0) && (dst <= 17))) &&
        (cc >= 0) &&
        ((cc & defs) == cc) &&
        al_truthy(&(xa_be_a64_leaf_reads_p(ins, reads, defs, zr_p)))) {
        (defs | al_wrap((flags_def + (if al_truthy(&(write_p)) { al_wrap((1 << (dst & 63))) } else { 0 }))))
    } else {
        sym("fail")
    }
}

/// True when `r` is an AAPCS64 caller-saved volatile FPR (`d0..d7` or `d16..d31`; `d8..d15` are callee-saved).
pub fn xa_be_a64_leaf_fpr_ok_p(r: Val) -> Val {
    (numberp(r) && (((r >= 0) && (r <= 7)) || ((r >= 16) && (r <= 31))))
}

/// Prove an FPR read uses an initialized volatile `d0..d7` or `d16..d31` (tracked in bits 24..55 of `defs`).
pub fn xa_be_a64_leaf_fread_p(r: Val, defs: Val) -> Val {
    if al_truthy(&(xa_be_a64_leaf_fpr_ok_p(r))) {
        (!((defs & al_wrap((1 << (al_wrap((24 + r)) & 63)))) == 0))
    } else {
        None
    }
}

/// Tail-recursively check FPR read operands at MIR positions `positions`.
pub fn xa_be_a64_leaf_freads_p(ins: Val, positions: Val, defs: Val) -> Val {
    if positions.is_none() {
        true
    } else if al_truthy(&(xa_be_a64_leaf_fread_p(nth(head(positions), ins), defs))) {
        xa_be_a64_leaf_freads_p(ins, tail(positions), defs)
    } else {
        None
    }
}

/// Check one scalar FP MIR instruction's shape, GPR/FPR reads, condition code, and definite GPR/FPR/NZCV writes.
pub fn xa_be_a64_leaf_ftransfer(ins: Val, defs: Val, arity: Val, greads: Val, freads: Val, zr_p: Val, wkind: Val, cc_pos: Val, flags_def: Val) -> Val {
    let dst = nth(1, ins);
    let cc = (if al_truthy(&(cc_pos)) { xa_be_a64_leaf_cc_mask(nth(cc_pos, ins)) } else { 0 });
    let w_ok = (if wkind.is_none() { true } else { (if al_eq(wkind, sym("fpr")) { xa_be_a64_leaf_fpr_ok_p(dst) } else { (numberp(dst) && ((dst >= 0) && (dst <= 17))) }) });
    let w_bit = (if wkind.is_none() { 0 } else { (if al_eq(wkind, sym("fpr")) { al_wrap((1 << (al_wrap((24 + dst)) & 63))) } else { al_wrap((1 << (dst & 63))) }) });
    if ((xa_list_len(ins) == arity) &&
        al_truthy(&(w_ok)) &&
        (cc >= 0) &&
        ((cc & defs) == cc) &&
        al_truthy(&(xa_be_a64_leaf_reads_p(ins, greads, defs, zr_p))) &&
        al_truthy(&(xa_be_a64_leaf_freads_p(ins, freads, defs)))) {
        (defs | al_wrap((flags_def + w_bit)))
    } else {
        sym("fail")
    }
}

/// MIR allowlist, with explicit architectural read/write fields. No framing,
/// SP, platform register x18, TC, callee-saved GPR/FPR (`x19..x30`, `d8..d15`),
/// memory (except `rt_val_t`), call, indirect control flow, division, or syscall.
pub fn xa_be_a64_leaf_mins(ins: Val, defs: Val) -> Val {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("lbl") {
        defs
    } else if __xar_case_k == sym("nop") || __xar_case_k == sym("ret") {
        xa_be_a64_leaf_transfer(ins, defs, 1, None, None, None, None, 0)
    } else if __xar_case_k == sym("b") {
        xa_be_a64_leaf_transfer(ins, defs, 2, None, None, None, None, 0)
    } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") {
        xa_be_a64_leaf_transfer(ins, defs, 3, None, None, None, 1, 0)
    } else if __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") {
        xa_be_a64_leaf_transfer(ins, defs, 3, vec![1], None, None, None, 0)
    } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") {
        xa_be_a64_leaf_transfer(ins, defs, 4, vec![1], None, None, None, 0)
    } else if __xar_case_k == sym("movz") || __xar_case_k == sym("movn") {
        xa_be_a64_leaf_transfer(ins, defs, 4, None, None, true, None, 0)
    } else if __xar_case_k == sym("movk") {
        xa_be_a64_leaf_transfer(ins, defs, 4, vec![1], None, true, None, 0)
    } else if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") {
        xa_be_a64_leaf_transfer(ins, defs, 3, vec![2], None, true, None, 0)
    } else if __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("ror-i32") {
        xa_be_a64_leaf_transfer(ins, defs, 4, vec![2], None, true, None, 0)
    } else if __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm0") {
        xa_be_a64_leaf_transfer(ins, defs, 5, vec![2], None, true, None, 0)
    } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") {
        xa_be_a64_leaf_transfer(ins, defs, 4, vec![2, 3], true, true, None, 0)
    } else if __xar_case_k == sym("madd") || __xar_case_k == sym("msub") {
        xa_be_a64_leaf_transfer(ins, defs, 5, vec![2, 3, 4], true, true, None, 0)
    } else if __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") {
        xa_be_a64_leaf_transfer(ins, defs, 5, vec![2, 3], true, true, None, 0)
    } else if __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") {
        xa_be_a64_leaf_transfer(ins, defs, 4, vec![2, 3], true, true, None, 15728640)
    } else if __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") {
        xa_be_a64_leaf_transfer(ins, defs, 4, vec![2], None, true, None, 15728640)
    } else if __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") {
        xa_be_a64_leaf_transfer(ins, defs, if al_truthy(&(xa_be_a64_in_list_p(head(ins), vec![sym("tst-bm"), sym("tst-bm0")]))) {
            4
        } else {
            3
        }, vec![1], None, None, None, 15728640)
    } else if __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("tst-r") {
        xa_be_a64_leaf_transfer(ins, defs, 3, vec![1, 2], true, None, None, 15728640)
    } else if __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") {
        xa_be_a64_leaf_transfer(ins, defs, 4, vec![1, 2], true, None, None, 15728640)
    } else if __xar_case_k == sym("ccmp-i") {
        xa_be_a64_leaf_transfer(ins, defs, 5, vec![1], true, None, 4, 15728640)
    } else if __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") {
        xa_be_a64_leaf_transfer(ins, defs, 5, vec![2, 3], true, true, 4, 0)
    } else if __xar_case_k == sym("cset") {
        xa_be_a64_leaf_transfer(ins, defs, 3, None, None, true, 2, 0)
    } else if __xar_case_k == sym("adr-ldr-x") {
        if (nth(2, ins) == "rt_val_t") {
            xa_be_a64_leaf_transfer(ins, defs, 3, None, None, true, None, 0)
        } else {
            sym("fail")
        }
    } else if __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") {
        xa_be_a64_leaf_ftransfer(ins, defs, 4, None, vec![2, 3], None, sym("fpr"), None, 0)
    } else if __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fmov-dd") {
        xa_be_a64_leaf_ftransfer(ins, defs, 3, None, vec![2], None, sym("fpr"), None, 0)
    } else if __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmsub-d") {
        xa_be_a64_leaf_ftransfer(ins, defs, 5, None, vec![2, 3, 4], None, sym("fpr"), None, 0)
    } else if __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("scvtf-dx") {
        xa_be_a64_leaf_ftransfer(ins, defs, 3, vec![2], None, true, sym("fpr"), None, 0)
    } else if __xar_case_k == sym("fmov-xd") {
        xa_be_a64_leaf_ftransfer(ins, defs, 3, None, vec![2], None, sym("gpr"), None, 0)
    } else if __xar_case_k == sym("fcmp-d") {
        xa_be_a64_leaf_ftransfer(ins, defs, 3, None, vec![1, 2], None, None, None, 15728640)
    } else if __xar_case_k == sym("fcsel-d") {
        xa_be_a64_leaf_ftransfer(ins, defs, 5, None, vec![2, 3], None, sym("fpr"), 4, 0)
    } else {
        sym("fail")
    }
}

/// Locate the direct branch label; all other instructions fall through or return.
pub fn xa_be_a64_leaf_branch_pos(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("b") {
        1
    } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") {
        2
    } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") {
        3
    } else {
        None
    }
}

/// Prove reachable instructions and join their definitely initialized GPRs and
/// individual NZCV bits by intersection. Flags and scratch cannot come from C,
/// a removed check, or only one predecessor. Back edges must satisfy the same
/// proof; a branch outside the clone or a reachable falloff fails closed.
pub fn xa_be_a64_leaf_mir_ok_p(code: Val, labels: Val, wl: Val, seen: Val, ret_ty: Val) -> Val {
    if wl.is_none() {
        seen
    } else {
        let pc = head(head(wl));
        let incoming = tail(head(wl));
        let old = seen.get(pc);
        let defs = (if old.is_none() { incoming } else { (old & incoming) });
        if (pc.is_none() || (pc >= code.len())) {
            sym("fail")
        } else if (defs == old) {
            xa_be_a64_leaf_mir_ok_p(code, labels, tail(wl), seen, ret_ty)
        } else {
            let ins = al_at(code, pc);
            let op = head(ins);
            let dst = xa_be_a64_leaf_branch_pos(op);
            let next = xa_be_a64_leaf_mins(ins, defs);
            let target = (if al_truthy(&(dst)) { labels.get(nth(dst, ins)) } else { None });
            let seen1 = map_put(seen, pc, defs);
            if (al_eq(next, sym("fail")) || (al_truthy(&(dst)) && target.is_none())) {
                sym("fail")
            } else if al_eq(op, sym("ret")) {
                if al_truthy(&((if (ret_ty == "void") { true } else { (if (ret_ty == "f64") { xa_be_a64_leaf_fread_p(0, defs) } else { xa_be_a64_leaf_read_p(0, defs, None) }) }))) {
                    xa_be_a64_leaf_mir_ok_p(code, labels, tail(wl), seen1, ret_ty)
                } else {
                    sym("fail")
                }
            } else {
                xa_be_a64_leaf_mir_ok_p(code, labels, {
                    let fall = (if al_eq(op, sym("b")) { tail(wl) } else { cons(cons(al_wrap((pc + 1)), next), tail(wl)) });
                    if al_truthy(&(dst)) {
                        cons(cons(target, next), fall)
                    } else {
                        fall
                    }
                }, seen1, ret_ty)
            }
        }
    }
}

/// Allocate private labels by instruction index, independent of source spelling.
pub fn xa_be_a64_leaf_label(pfx: Val, pc: Val) -> Val {
    concat(pfx, pc.to_string())
}

/// Copy only verified instructions. Short local branches are in range by the
/// clone size cap; no linker veneers or encoder scratch operands are needed.
pub fn xa_be_a64_leaf_emit(code: Val, i: Val, labels: Val, seen: Val, pfx: Val, ret_ty: Val, acc: Val) -> Val {
    if (i >= code.len()) {
        reverse(acc)
    } else {
        let ins = al_at(code, i);
        let op = head(ins);
        let pos = xa_be_a64_leaf_branch_pos(op);
        let l = (if al_truthy(&(pos)) { xa_be_a64_leaf_label(pfx, labels.get(nth(pos, ins))) } else { None });
        let a = (if (!seen.contains_key(i)) { acc } else { (if al_eq(op, sym("lbl")) { cons(vec![sym("lbl"), xa_be_a64_leaf_label(pfx, i)], acc) } else { (if al_eq(op, sym("b")) { cons(vec![sym("b"), l], acc) } else { (if al_truthy(&(xa_be_a64_in_list_p(
            op,
            vec![sym("bcond"), sym("bcond-far"), sym("cbz"), sym("cbnz"), sym("cbz-far"), sym("cbnz-far")]
        ))) { cons(
            vec![
                {
                    let __xar_case_k = op;
                    if __xar_case_k == sym("bcond-far") {
                        sym("bcond")
                    } else if __xar_case_k == sym("cbz-far") {
                        sym("cbz")
                    } else if __xar_case_k == sym("cbnz-far") {
                        sym("cbnz")
                    } else {
                        op
                    }
                },
                nth(1, ins),
                l
            ],
            acc
        ) } else { (if (!pos.is_none()) { cons(
            vec![
                if al_truthy(&(xa_be_a64_in_list_p(op, vec![sym("tbz"), sym("tbz-far")]))) {
                    sym("tbz")
                } else {
                    sym("tbnz")
                },
                nth(1, ins),
                nth(2, ins),
                l
            ],
            acc
        ) } else { (if al_eq(op, sym("ret")) { cons(
            ins,
            (if ((ret_ty == "i64") || (ret_ty == "int")) { cons(vec![sym("sbfm"), 0, 0, 3, 63], acc) } else { (if (ret_ty == "bool") { cons(vec![sym("cset"), 0, "ne"], cons(vec![sym("cmp-i"), 0, 7], acc)) } else { acc }) })
        ) } else { cons(ins, acc) }) }) }) }) }) });
        xa_be_a64_leaf_emit(code, al_wrap((i + 1)), labels, seen, pfx, ret_ty, a)
    }
}

/// Omit only the exact single-value return bookkeeping, which the C ABI cannot
/// observe. Its reads and all other TC stores remain forbidden.
pub fn xa_be_a64_leaf_strip_mv(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (head(xs) == vec![sym("str-x"), 31, 28, 224]) {
        xa_be_a64_leaf_strip_mv(tail(xs), acc)
    } else {
        xa_be_a64_leaf_strip_mv(tail(xs), cons(head(xs), acc))
    }
}

/// Drop zero-byte `-g` DWARF statement/marker labels (`xdbg_*`) before cloning so
/// `-g` and non-`-g` builds produce byte-identical leaf clones (any branch to a
/// stripped label fails closed in `xa-be-a64-leaf-mir-ok-p`).
pub fn xa_be_a64_leaf_strip_dbg(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (pairp(head(xs)) &&
        al_eq(head(head(xs)), sym("lbl")) &&
        stringp(nth(1, head(xs))) &&
        al_truthy(&(xa_dw_prefix_p(nth(1, head(xs)), "xdbg_")))) {
        xa_be_a64_leaf_strip_dbg(tail(xs), acc)
    } else {
        xa_be_a64_leaf_strip_dbg(tail(xs), cons(head(xs), acc))
    }
}

/// Verify and clone the compiled body with `ngpr` GPR and `nfpr` FPR inputs, or decline cleanly.
pub fn xa_be_a64_leaf_clone_fp(ir: Val, flbl: Val, c_sym: Val, fixr: Val, ngpr: Val, nfpr: Val, ret_ty: Val) -> Val {
    let rest = if (pairp(ir) && (head(ir) == vec![sym("lbl"), flbl])) {
        xa_be_a64_leaf_strip_dbg(tail(ir), None)
    } else {
        sym("fail")
    };
    if ((!(al_eq(rest, sym("fail")))) && (xa_list_len(rest) <= 2048)) {
        let body = xa_be_a64_leaf_strip_head(xa_be_a64_leaf_strip_mv(xa_be_a64_leaf_stack_tail(rest), None), fixr, None);
        let labels = xa_be_a64_leaf_labels(body, 0, HashMap::new(), map_put(HashMap::new(), flbl.to_string(), true));
        let code = xa_air_list_to_vec(body);
        let init_defs = (al_wrap((al_wrap((1 << (ngpr & 63))) - 1)) | al_wrap((al_wrap((al_wrap((1 << (nfpr & 63))) - 1)) << 24)));
        let seen = if al_eq(labels, sym("fail")) {
            sym("fail")
        } else {
            xa_be_a64_leaf_mir_ok_p(code, labels, vec![cons(0, init_defs)], HashMap::new(), ret_ty)
        };
        if al_eq(seen, sym("fail")) {
            None
        } else {
            xa_be_a64_leaf_emit(code, 0, labels, seen, concat(".Llf_a64_", c_sym.len().to_string(), "_", c_sym, "_"), ret_ty, vec![vec![sym("lbl"), concat(".Lleaf_a64_", c_sym)]])
        }
    } else {
        None
    }
}

/// Verify and clone an integer/bool compiled body (zero FPR inputs) or decline without changing the export.
pub fn xa_be_a64_leaf_clone(ir: Val, flbl: Val, c_sym: Val, fixr: Val, nargs: Val, ret_ty: Val) -> Val {
    xa_be_a64_leaf_clone_fp(ir, flbl, c_sym, fixr, nargs, 0, ret_ty)
}

/// Reject out-of-range integer/pointer args before touching any incoming C
/// register (`f64` params stay in `d0..d7` without advancing GPR index `i`).
pub fn xa_be_a64_leaf_check_args(ps: Val, i: Val, slow: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        let fty = xa_be_x64_param_fty(head(ps));
        if (fty == "f64") {
            xa_be_a64_leaf_check_args(tail(ps), i, slow, acc)
        } else {
            let a = (if ((fty == "i64") || (fty == "int")) { cons(
                vec![sym("bcond"), "ne", slow],
                cons(vec![sym("cmp-r"), i, 9], cons(vec![sym("sbfm"), 9, i, 0, 60], acc))
            ) } else { (if ((fty == "u64") || (fty == "c-ptr") || (fty == "leaf-ptr56")) { cons(
                vec![sym("cbnz"), 9, slow],
                cons(vec![sym("ubfm"), 9, i, (if (fty == "leaf-ptr56") { 56 } else { 60 }), 63], acc)
            ) } else { acc }) });
            xa_be_a64_leaf_check_args(tail(ps), al_wrap((i + 1)), slow, a)
        }
    }
}

/// Tag the integer/bool scalars after the last possible fallback (`f64` params stay raw in `d0..d7`).
pub fn xa_be_a64_leaf_tag_args(ps: Val, i: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        let fty = xa_be_x64_param_fty(head(ps));
        if (fty == "f64") {
            xa_be_a64_leaf_tag_args(tail(ps), i, acc)
        } else {
            let a = (if (fty == "bool") { {
                let __th_1 = acc;
                let __th_2 = cons(vec![sym("adr-ldr-x"), 9, "rt_val_t"], __th_1);
                let __th_3 = cons(vec![sym("movz"), 10, 7, 0], __th_2);
                let __th_4 = cons(vec![sym("tst-bm"), i, 0, 7], __th_3);
                cons(vec![sym("csel"), i, 9, 10, "ne"], __th_4)
            } } else { (if (fty == "i32") { cons(vec![sym("ubfm"), i, i, 61, 60], cons(vec![sym("sbfm"), i, i, 0, 31], acc)) } else { (if (fty == "u32") { cons(vec![sym("ubfm"), i, i, 61, 31], acc) } else { (if (fty == "leaf-raw64") { acc } else { (if (fty == "leaf-rawbool") { cons(vec![sym("cset"), i, "ne"], cons(vec![sym("tst-bm"), i, 0, 7], acc)) } else { cons(vec![sym("ubfm"), i, i, 61, 60], acc) }) }) }) }) });
            xa_be_a64_leaf_tag_args(tail(ps), al_wrap((i + 1)), a)
        }
    }
}

/// Acquire publication of the lifecycle state before observing library globals.
/// All fallback branches precede argument changes; the original C ABI frame and
/// argument registers are untouched. Use direct page relocations to local data.
pub fn xa_be_a64_leaf_entry(c_sym: Val, params: Val, clone: Val, general: Val) -> Val {
    xa_be_a64_leaf_entry_tags(c_sym, params, clone, general, None)
}

/// Tag-aware AArch64 leaf entry: representation tags (nil for the int-only paths) pick each argument's check/packing.
pub fn xa_be_a64_leaf_entry_tags(c_sym: Val, params0: Val, clone: Val, general: Val, tags: Val) -> Val {
    let params = xa_be_leaf_entry_params(params0, tags);
    let slow = xa_be_leaf_slow_lbl(c_sym);
    let guards = {
        let __th_1 = vec![vec![sym("lbl"), c_sym]];
        let __th_2 = cons(vec![sym("adr-lbl"), 9, "rt_lib_init_state"], __th_1);
        let __th_3 = cons(vec![sym("ldar-x"), 9, 9], __th_2);
        let __th_4 = cons(vec![sym("cmp-i"), 9, 1], __th_3);
        let __th_5 = cons(vec![sym("bcond"), "ne", slow], __th_4);
        let __th_6 = cons(vec![sym("adr-lbl"), 9, "rt_lib_err_active"], __th_5);
        let __th_7 = cons(vec![sym("ldar-x"), 9, 9], __th_6);
        let __th_8 = cons(vec![sym("cbnz"), 9, slow], __th_7);
        let __th_9 = cons(vec![sym("adr-lbl"), 9, "rt_lib_init_errbuf"], __th_8);
        let __th_10 = cons(vec![sym("ldar-b"), 9, 9], __th_9);
        cons(vec![sym("cbnz"), 9, slow], __th_10)
    };
    let entry = xa_be_a64_leaf_tag_args(params, 0, xa_be_a64_leaf_check_args(params, 0, slow, guards));
    xa_rev_prepend(
        entry,
        cons(
            vec![sym("lbl"), xa_be_leaf_fast_lbl(c_sym)],
            xa_append_fast(clone, cons(vec![sym("lbl"), slow], tail(general)))
        )
    )
}

/// Leading entry label of compiled AArch64 IR list `ir` (skipping any leading alignment directives before `('lbl l)`).
pub fn xa_be_a64_leaf_first_lbl(ir: Val) -> Val {
    if ir.is_none() {
        None
    } else if (pairp(head(ir)) && al_eq(head(head(ir)), sym("lbl")) && stringp(nth(1, head(ir)))) {
        nth(1, head(ir))
    } else if (pairp(head(ir)) &&
        al_truthy(&(xa_be_x64_leaf_in_p(
            head(head(ir)),
            vec![sym("align"), sym("align8"), sym("align16"), sym("align32"), sym("p2align")]
        )))) {
        xa_be_a64_leaf_first_lbl(tail(ir))
    } else {
        None
    }
}

/// Pair each AIR function with its emitted AArch64 body, keyed by the backend
/// entry label so the C declaration cannot pick a different implementation.
pub fn xa_be_a64_leaf_index(funcs: Val, irs: Val, idx: Val) -> Val {
    if (funcs.is_none() || irs.is_none()) {
        idx
    } else {
        let ir = head(irs);
        let l = xa_be_a64_leaf_first_lbl(ir);
        xa_be_a64_leaf_index(tail(funcs), tail(irs), if stringp(l) {
            map_put(idx, l, (if idx.contains_key(l) { None } else { cons(head(funcs), ir) }))
        } else {
            idx
        })
    }
}

/// Build the verified AArch64 register-only leaf body clone of export d (target label flbl) from idx as
/// `(clone . tags)` (tags nil for the int-only path), or nil. Unified clones holding a `(trap "leaf_bail")` decline:
/// lowering it needs the explicit internal clone context of the framed Tier-2 codegen (Section 3.5).
pub fn xa_be_a64_leaf_clone_try_tags(d: Val, flbl: Val, idx: Val) -> Val {
    let hit = (if idx.is_none() { None } else { idx.get(flbl) });
    let c_sym = xa_ffi_exp_c_sym(d);
    let ps = xa_ffi_exp_params(d);
    let rt = xa_ffi_exp_ret(d).to_string();
    let has_f64 = (if (rt == "f64") { true } else { xa_be_leaf_has_f64_p(ps) });
    let ok_hdr = if pairp(hit) {
        if al_truthy(&(xa_be_a64_leaf_sig_ok_p(ps, rt, 0))) {
            (string_downcase(xa_air_fn_name(head(hit)).to_string()) == string_downcase(xa_ffi_exp_alien_fn(d).to_string()))
        } else {
            None
        }
    } else {
        None
    };
    if (!al_truthy(&(ok_hdr))) {
        None
    } else if al_truthy(&(has_f64)) {
        let u = xa_be_leaf_unbox_air_tags(head(hit), ps, rt);
        let cl = if (u.is_none() || al_truthy(&(xa_be_leaf_fn_has_bail_p(head(u))))) {
            None
        } else {
            xa_be_a64_leaf_compile_clone_tags(head(u), flbl, c_sym, ps, tail(u))
        };
        if cl.is_none() {
            None
        } else {
            cons(cl, tail(u))
        }
    } else if al_truthy(&(xa_be_x64_leaf_air_ok_p(head(hit), ps, rt))) {
        let cl = xa_be_a64_leaf_clone(tail(hit), flbl, c_sym, xa_be_a64_leaf_fix_regs(ps, 0, None), xa_list_len(ps), rt);
        if cl.is_none() {
            None
        } else {
            cons(cl, None)
        }
    } else {
        None
    }
}

/// Legacy clone entry for the shared freestanding trampoline (packs arguments without representation tags).
pub fn xa_be_a64_leaf_clone_try(d: Val, flbl: Val, idx: Val) -> Val {
    let r = xa_be_a64_leaf_clone_try_tags(d, flbl, idx);
    if (pairp(r) && al_truthy(&(xa_be_leaf_legacy_tags_p(tail(r))))) {
        head(r)
    } else {
        None
    }
}

/// Keep the ordinary trampoline unless both independent proofs pass (target-aware entry for Wave 4A-3).
pub fn xa_be_a64_leaf_tramp_td(d: Val, flbl: Val, idx: Val, general: Val, td: Val) -> Val {
    xa_be_a64_leaf_tramp3_try_td(d, flbl, idx, general, td)
}

/// Legacy 4-arg entry defaulting target descriptor to aarch64-linux.
pub fn xa_be_a64_leaf_tramp(d: Val, flbl: Val, idx: Val, general: Val) -> Val {
    xa_be_a64_leaf_tramp_td(d, flbl, idx, general, None)
}

/// Common entry shape for MIR mutation cases, with a genuinely dead failure block.
pub fn xa_be_a64_leaf_st_ir(mid: Val) -> Val {
    xa_append_fast(
        vec![
            vec![sym("lbl"), "f"],
            vec![sym("ldr-x"), 16, 28, 504],
            vec![sym("cmp-sp"), 31, 16],
            vec![sym("bcond"), "ls", "rt_sb_stack_err"],
            vec![sym("tst-bm"), 0, 0, 2],
            vec![sym("bcond"), "ne", 91]
        ],
        xa_append_fast(
            mid,
            vec![
                vec![sym("lbl"), 91],
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("bl"), "rt_err_i64_val"],
                vec![sym("brk"), 0]
            ]
        )
    )
}

/// Assert a table of expected clone decisions without ever assembling illicit IR.
pub fn xa_be_a64_leaf_st_mir(cases: Val, n: Val) -> Val {
    if cases.is_none() {
        n
    } else {
        let row = head(cases);
        let body = nth(2, row);
        let ir = (if al_eq(head(head(body)), sym("lbl")) { body } else { xa_be_a64_leaf_st_ir(body) });
        let out = xa_be_a64_leaf_clone(ir, "f", "test", vec![0], 2, "i64");
        let ok = (!out.is_none());
        if (ok == nth(1, row)) {
            xa_be_a64_leaf_st_mir(tail(cases), al_wrap((n + 1)))
        } else {
            panic!("{}", concat("A64 leaf MIR selftest: ", head(row).to_string(), " got ", out.to_string()));
        }
    }
}

/// Parse an AIR-L mutation with the native reader and apply the A64 proof.
pub fn xa_be_a64_leaf_st_air(source: Val, params: Val, rt: Val) -> Val {
    let pr = xa_air_parse_str(source);
    if al_truthy(&(xa_air_err_p(pr))) {
        panic!("{}", concat("A64 leaf AIR selftest parse failed: ", tail(pr).to_string()));
    } else {
        xa_be_a64_leaf_air_ok_p(head(xa_air_mod_funcs(tail(pr))), params, rt)
    }
}

/// Exercise invalid ABI reads, frame and memory effects, label collisions, and
/// stale NZCV/scratch across branches, as well as the shared AIR fixnum proof.
pub fn xa_be_a64_leaf_selftest() -> Val {
    let nm = xa_be_a64_leaf_st_mir(vec![
        vec![
            sym("add"),
            true,
            vec![vec![sym("add-i"), 0, 0, 8], vec![sym("str-x"), 31, 28, 224], vec![sym("ret")]]
        ],
        vec![sym("ret"), true, vec![vec![sym("ret")]]],
        vec![sym("safe-t-load"), true, vec![vec![sym("adr-ldr-x"), 0, "rt_val_t"], vec![sym("ret")]]],
        vec![sym("wrong-pc-load"), None, vec![vec![sym("adr-ldr-x"), 0, "some_data"], vec![sym("ret")]]],
        vec![
            sym("other-t-load"),
            None,
            vec![vec![sym("adrp-ldr-lbl"), 0, "rt_val_t", 64, 1], vec![sym("ret")]]
        ],
        vec![sym("call"), None, vec![vec![sym("bl"), "rt_f"], vec![sym("ret")]]],
        vec![sym("blr"), None, vec![vec![sym("blr"), 0], vec![sym("ret")]]],
        vec![sym("indirect"), None, vec![vec![sym("br"), 0]]],
        vec![sym("syscall"), None, vec![vec![sym("svc"), 0], vec![sym("ret")]]],
        vec![sym("break"), None, vec![vec![sym("brk"), 0]]],
        vec![sym("divide"), None, vec![vec![sym("udiv"), 0, 0, 1], vec![sym("ret")]]],
        vec![
            sym("fp-ok"),
            true,
            vec![
                vec![sym("fmov-dx"), 0, 1],
                vec![sym("fadd-d"), 0, 0, 0],
                vec![sym("fmov-xd"), 0, 0],
                vec![sym("ret")]
            ]
        ],
        vec![sym("fp-callee-save"), None, vec![vec![sym("fmov-dx"), 8, 1], vec![sym("ret")]]],
        vec![sym("fp-uninit"), None, vec![vec![sym("fadd-d"), 0, 0, 1], vec![sym("ret")]]],
        vec![sym("fp-mem"), None, vec![vec![sym("ldr-d"), 0, 1, 0], vec![sym("ret")]]],
        vec![sym("tls"), None, vec![vec![sym("mrs-tpidr"), 0], vec![sym("ret")]]],
        vec![sym("store"), None, vec![vec![sym("str-x"), 0, 1, 0], vec![sym("ret")]]],
        vec![sym("load"), None, vec![vec![sym("ldr-x"), 0, 1, 0], vec![sym("ret")]]],
        vec![sym("atomic"), None, vec![vec![sym("ldar-x"), 0, 1], vec![sym("ret")]]],
        vec![sym("mv-load"), None, vec![vec![sym("ldr-x"), 0, 28, 224], vec![sym("ret")]]],
        vec![sym("mv-write"), None, vec![vec![sym("str-x"), 0, 28, 224], vec![sym("ret")]]],
        vec![sym("callee-save"), None, vec![vec![sym("mov-rr"), 19, 0], vec![sym("ret")]]],
        vec![sym("callee-read"), None, vec![vec![sym("mov-rr"), 0, 27], vec![sym("ret")]]],
        vec![sym("tc"), None, vec![vec![sym("mov-rr"), 0, 28], vec![sym("ret")]]],
        vec![sym("x18"), None, vec![vec![sym("mov-rr"), 0, 18], vec![sym("ret")]]],
        vec![sym("x18-write"), None, vec![vec![sym("movz"), 18, 0, 0], vec![sym("ret")]]],
        vec![sym("x29"), None, vec![vec![sym("mov-rr"), 0, 29], vec![sym("ret")]]],
        vec![sym("x30"), None, vec![vec![sym("mov-rr"), 0, 30], vec![sym("ret")]]],
        vec![sym("sp-src"), None, vec![vec![sym("add-i"), 0, 31, 0], vec![sym("ret")]]],
        vec![sym("sp-dst"), None, vec![vec![sym("sub-i"), 31, 0, 0], vec![sym("ret")]]],
        vec![sym("sp-cmp"), None, vec![vec![sym("cmp-i"), 31, 0], vec![sym("ret")]]],
        vec![
            sym("zr-select"),
            true,
            vec![vec![sym("cmp-i"), 0, 0], vec![sym("csel"), 0, 1, 31, "ne"], vec![sym("ret")]]
        ],
        vec![sym("stack-scratch-read"), None, vec![vec![sym("mov-rr"), 0, 16], vec![sym("ret")]]],
        vec![sym("ip1-read"), None, vec![vec![sym("mov-rr"), 0, 17], vec![sym("ret")]]],
        vec![
            sym("ip0-defined"),
            true,
            vec![vec![sym("adr-ldr-x"), 16, "rt_val_t"], vec![sym("mov-rr"), 0, 16], vec![sym("ret")]]
        ],
        vec![
            sym("ip1-defined"),
            true,
            vec![vec![sym("movz"), 17, 8, 0], vec![sym("add-r"), 0, 0, 17], vec![sym("ret")]]
        ],
        vec![sym("caller-scratch-read"), None, vec![vec![sym("mov-rr"), 0, 9], vec![sym("ret")]]],
        vec![
            sym("partial-write"),
            None,
            vec![vec![sym("movk"), 2, 12, 0], vec![sym("mov-rr"), 0, 2], vec![sym("ret")]]
        ],
        vec![
            sym("scratch-defined"),
            true,
            vec![
                vec![sym("movz"), 9, 12, 0],
                vec![sym("movk"), 9, 4, 16],
                vec![sym("mov-rr"), 0, 9],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("scratch-join"),
            None,
            vec![
                vec![sym("cbz"), 0, 10],
                vec![sym("movz"), 9, 12, 0],
                vec![sym("lbl"), 10],
                vec![sym("mov-rr"), 0, 9],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("flags-label"),
            None,
            vec![vec![sym("mov-rr"), 1, 0], vec![sym("lbl"), 2], vec![sym("cset"), 0, "eq"], vec![sym("ret")]]
        ],
        vec![
            sym("flags-shift"),
            None,
            vec![vec![sym("ubfm"), 0, 0, 61, 60], vec![sym("cset"), 0, "cs"], vec![sym("ret")]]
        ],
        vec![
            sym("flags-carry"),
            None,
            vec![vec![sym("add-i"), 1, 0, 8], vec![sym("csel"), 0, 0, 1, "cs"], vec![sym("ret")]]
        ],
        vec![sym("flags-nv"), None, vec![vec![sym("cset"), 0, "ge"], vec![sym("ret")]]],
        vec![sym("flags-v"), None, vec![vec![sym("cset"), 0, "vs"], vec![sym("ret")]]],
        vec![
            sym("flags-jump"),
            None,
            vec![vec![sym("b"), 2], vec![sym("lbl"), 2], vec![sym("csinc"), 0, 0, 1, "le"], vec![sym("ret")]]
        ],
        vec![
            sym("flags-cbz-taken"),
            None,
            vec![
                vec![sym("cbz"), 0, 2],
                vec![sym("ret")],
                vec![sym("lbl"), 2],
                vec![sym("cset"), 0, "hi"],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("flags-tbz-fallthrough"),
            None,
            vec![
                vec![sym("tbz"), 0, 0, 2],
                vec![sym("cset"), 0, "ls"],
                vec![sym("ret")],
                vec![sym("lbl"), 2],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("flags-join"),
            None,
            vec![
                vec![sym("cbnz"), 0, 2],
                vec![sym("cmp-i"), 0, 0],
                vec![sym("lbl"), 2],
                vec![sym("cset"), 0, "ne"],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("flags-loop"),
            None,
            vec![
                vec![sym("nop")],
                vec![sym("lbl"), 2],
                vec![sym("cset"), 0, "mi"],
                vec![sym("cmp-i"), 0, 0],
                vec![sym("b"), 2]
            ]
        ],
        vec![
            sym("flags-branch"),
            None,
            vec![vec![sym("bcond"), "ne", 2], vec![sym("ret")], vec![sym("lbl"), 2], vec![sym("ret")]]
        ],
        vec![sym("flags-ccmp"), None, vec![vec![sym("ccmp-i"), 0, 0, 4, "eq"], vec![sym("ret")]]],
        vec![
            sym("flags-new"),
            true,
            vec![
                vec![sym("cmp-i"), 0, 0],
                vec![sym("b"), 2],
                vec![sym("lbl"), 2],
                vec![sym("ccmp-i"), 1, 0, 4, "eq"],
                vec![sym("cset"), 0, "vs"],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("tst-defines-cv"),
            true,
            vec![vec![sym("tst-bm"), 0, 0, 1], vec![sym("cset"), 0, "hs"], vec![sym("ret")]]
        ],
        vec![sym("reach-trap"), None, vec![vec![sym("cbz"), 0, 91], vec![sym("ret")]]],
        vec![sym("branch-ext"), None, vec![vec![sym("b"), "elsewhere"]]],
        vec![sym("branch-entry"), None, vec![vec![sym("b"), "f"]]],
        vec![sym("branch-entry-alias"), None, vec![vec![sym("b"), sym("f")]]],
        vec![sym("branch-missing"), None, vec![vec![sym("tbz"), 0, 0, 77], vec![sym("ret")]]],
        vec![
            sym("branch-local"),
            true,
            vec![
                vec![sym("tbnz-far"), 0, 63, 2],
                vec![sym("ret")],
                vec![sym("lbl"), 2],
                vec![sym("neg-r"), 0, 0],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("loop"),
            true,
            vec![
                vec![sym("nop")],
                vec![sym("lbl"), "loop"],
                vec![sym("sub-i"), 0, 0, 1],
                vec![sym("cbnz"), 0, "loop"],
                vec![sym("ret")]
            ]
        ],
        vec![sym("dup-label"), None, vec![vec![sym("ret")], vec![sym("lbl"), 91], vec![sym("ret")]]],
        vec![sym("dup-spelling"), None, vec![vec![sym("ret")], vec![sym("lbl"), "91"], vec![sym("ret")]]],
        vec![sym("dup-entry"), None, vec![vec![sym("ret")], vec![sym("lbl"), sym("f")], vec![sym("ret")]]],
        vec![sym("wrong-entry"), None, vec![vec![sym("lbl"), "g"], vec![sym("ret")]]],
        vec![sym("no-return"), None, vec![vec![sym("lbl"), "f"], vec![sym("movz"), 0, 0, 0]]],
        vec![
            sym("flag-after-stack"),
            None,
            vec![
                vec![sym("lbl"), "f"],
                vec![sym("ldr-x"), 16, 28, 504],
                vec![sym("cmp-sp"), 31, 16],
                vec![sym("bcond"), "ls", "rt_sb_stack_err"],
                vec![sym("cset"), 0, "eq"],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("stack-late"),
            None,
            vec![
                vec![sym("lbl"), "f"],
                vec![sym("mov-rr"), 0, 1],
                vec![sym("ldr-x"), 16, 28, 504],
                vec![sym("cmp-sp"), 31, 16],
                vec![sym("bcond"), "ls", "rt_sb_stack_err"],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("tag-copy"),
            true,
            vec![
                vec![sym("lbl"), "f"],
                vec![sym("mov-rr"), 1, 0],
                vec![sym("tst-bm"), 1, 0, 2],
                vec![sym("bcond"), "ne", 91],
                vec![sym("ret")],
                vec![sym("lbl"), 91],
                vec![sym("brk"), 0]
            ]
        ],
        vec![
            sym("tag-killed"),
            None,
            vec![
                vec![sym("lbl"), "f"],
                vec![sym("mov-rr"), 0, 1],
                vec![sym("tst-bm"), 0, 0, 2],
                vec![sym("bcond"), "ne", 91],
                vec![sym("ret")],
                vec![sym("lbl"), 91],
                vec![sym("brk"), 0]
            ]
        ],
        vec![
            sym("tag-late"),
            None,
            vec![
                vec![sym("lbl"), "f"],
                vec![sym("lbl"), 2],
                vec![sym("tst-bm"), 0, 0, 2],
                vec![sym("bcond"), "ne", 91],
                vec![sym("ret")],
                vec![sym("lbl"), 91],
                vec![sym("brk"), 0]
            ]
        ],
        vec![
            sym("tag-other-mask"),
            None,
            vec![
                vec![sym("lbl"), "f"],
                vec![sym("tst-bm"), 0, 0, 3],
                vec![sym("bcond"), "ne", 91],
                vec![sym("ret")],
                vec![sym("lbl"), 91],
                vec![sym("brk"), 0]
            ]
        ],
        vec![
            sym("dbg-labels-transparent"),
            true,
            vec![
                vec![sym("lbl"), "f"],
                vec![sym("lbl"), "xdbg_f_0"],
                vec![sym("ldr-x"), 16, 28, 504],
                vec![sym("cmp-sp"), 31, 16],
                vec![sym("bcond"), "ls", "rt_sb_stack_err"],
                vec![sym("lbl"), "xdbg_f_1"],
                vec![sym("tst-bm"), 0, 0, 2],
                vec![sym("bcond"), "ne", 91],
                vec![sym("add-i"), 0, 0, 8],
                vec![sym("ret")],
                vec![sym("lbl"), 91],
                vec![sym("brk"), 0]
            ]
        ],
        vec![
            sym("dbg-branch-fails"),
            None,
            vec![vec![sym("lbl"), "f"], vec![sym("lbl"), "xdbg_f_0"], vec![sym("b"), "xdbg_f_0"]]
        ]
    ], 0);
    let ip = vec![cons("x", "i64")];
    let bp = vec![cons("x", "bool")];
    let ii = vec![cons("n", "i64"), cons("a", "i64")];
    let ib = vec![cons("n", "i64"), cons("a", "bool")];
    let id = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (ret x))))";
    let retnil = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v val) (h.const nil)) (ret v))))";
    let loop_ = xa_be_x64_leaf_st_loop_src("(jump hd n2 ba)", "n a");
    let na = xa_be_x64_leaf_st_loop(
        vec![
            vec!["A-id", xa_be_a64_leaf_st_air(id, ip, "i64"), true],
            vec!["A-bool", xa_be_a64_leaf_st_air(id, bp, "bool"), true],
            vec!["A-bool-not-fix", xa_be_a64_leaf_st_air(id, bp, "i64"), None],
            vec!["A-nil-not-fix", xa_be_a64_leaf_st_air(retnil, ip, "i64"), None],
            vec!["A-nil-void", xa_be_a64_leaf_st_air(retnil, ip, "void"), true],
            vec!["A-loop-fix", xa_be_a64_leaf_st_air(loop_, ii, "i64"), true],
            vec!["A-loop-unproven", xa_be_a64_leaf_st_air(loop_, ib, "i64"), None],
            vec![
                "A-unboxed",
                xa_be_a64_leaf_st_air("(air-module m (func f ((x i64)) -> (i64) (block entry ((x i64)) (ret x))))", ip, "i64"),
                None
            ],
            vec!["A-duplicate-block", xa_be_a64_leaf_air_ok_p(xa_be_x64_leaf_st_dup_blk_fn(), ip, "i64"), None],
            vec!["A-duplicate-ssa", xa_be_a64_leaf_air_ok_p(xa_be_x64_leaf_st_redef_fn(), ip, "i64"), None],
            vec![
                "A-eight-parameters",
                xa_be_a64_leaf_sig_ok_p(vec![head(ip), head(ip), head(ip), head(ip), head(ip), head(ip), head(ip), head(ip)], "i64", 0),
                true
            ],
            vec!["A-stack-parameter", xa_be_a64_leaf_sig_ok_p(ip, "i64", 8), None],
            vec!["A-range-checked-return", xa_be_a64_leaf_sig_ok_p(ip, "u32", 0), None],
            vec!["A-f64-parameter", xa_be_a64_leaf_sig_ok_p(vec![cons("x", "f64")], "f64", 0), true],
            vec!["A-f32-parameter", xa_be_a64_leaf_sig_ok_p(vec![cons("x", "f32")], "void", 0), None]
        ],
        0
    );
    concat("OK ", (al_wrap((nm + na))).to_string())
}

/// Load a 128-bit constant `{lo, hi}` into vector register `vd` using scratch `x9`, `x10`, `v23`.
// local
fn xa_a64md_load_q(acc: Val, vd: Val, lo: Val, hi: Val) -> Val {
    let __th_1 = xa_be_a64_emit_imm64_onto(9, lo, acc);
    let __th_2 = xa_be_a64_emit_imm64_onto(10, hi, __th_1);
    let __th_3 = cons(vec![sym("fmov-dx"), vd, 9], __th_2);
    let __th_4 = cons(vec![sym("fmov-dx"), 23, 10], __th_3);
    cons(vec![sym("v-zip1-d"), vd, vd, 23], __th_4)
}

/// Store little-endian 32-bit words `ws` onto `[sp + off]` using scratch `x12`.
// local
fn xa_a64md_stack_u32s(acc: Val, ws: Val, off: Val) -> Val {
    if ws.is_none() {
        acc
    } else {
        xa_a64md_stack_u32s(cons(vec![sym("str-w"), 12, 31, off], xa_be_a64_emit_imm64_onto(12, head(ws), acc)), tail(ws), (off + 4))
    }
}

/// Emit `rt_media_hw_probe(x0=envp) -> x0`: checks `ALIEN_NO_HW_MEDIA=1` and Linux `AT_HWCAP` bits 1 (ASIMD -> 5)
/// and 4 (PMULL -> 7); returns 1 when envp is null or disabled.
// local
fn xa_a64md_probe_ir(lbl: Val) -> Val {
    let a0 = xa_a64md_stack_u32s(cons(vec![sym("sub-i"), 31, 31, 32], vec![vec![sym("lbl"), lbl]]), vec![1162431553, 1330536270, 1599555679, 1229210957, 3226945], 0);
    reverse(
        {
            let __th_1 = a0;
            let __th_2 = cons(vec![sym("mov-rr"), 9, 0], __th_1);
            let __th_3 = cons(vec![sym("movz"), 0, 1, 0], __th_2);
            let __th_4 = cons(vec![sym("cbz"), 9, ".La_md_ret"], __th_3);
            let __th_5 = cons(vec![sym("lbl"), ".La_md_env"], __th_4);
            let __th_6 = cons(vec![sym("ldr-x"), 10, 9, 0], __th_5);
            let __th_7 = cons(vec![sym("add-i"), 9, 9, 8], __th_6);
            let __th_8 = cons(vec![sym("cbz"), 10, ".La_md_aux"], __th_7);
            let __th_9 = cons(vec![sym("movz"), 11, 0, 0], __th_8);
            let __th_10 = cons(vec![sym("lbl"), ".La_md_cmp"], __th_9);
            let __th_11 = cons(vec![sym("ldr-b"), 12, 10, 0], __th_10);
            let __th_12 = cons(vec![sym("ldr-rb"), 13, 31, 11, 0], __th_11);
            let __th_13 = cons(vec![sym("cmp-r"), 12, 13], __th_12);
            let __th_14 = cons(vec![sym("bcond"), "ne", ".La_md_env"], __th_13);
            let __th_15 = cons(vec![sym("cbz"), 13, ".La_md_ret"], __th_14);
            let __th_16 = cons(vec![sym("add-i"), 10, 10, 1], __th_15);
            let __th_17 = cons(vec![sym("add-i"), 11, 11, 1], __th_16);
            let __th_18 = cons(vec![sym("cmp-i"), 11, 20], __th_17);
            let __th_19 = cons(vec![sym("bcond"), "lo", ".La_md_cmp"], __th_18);
            let __th_20 = cons(vec![sym("b"), ".La_md_ret"], __th_19);
            let __th_21 = cons(vec![sym("lbl"), ".La_md_aux"], __th_20);
            let __th_22 = cons(vec![sym("ldr-x"), 10, 9, 0], __th_21);
            let __th_23 = cons(vec![sym("ldr-x"), 11, 9, 8], __th_22);
            let __th_24 = cons(vec![sym("add-i"), 9, 9, 16], __th_23);
            let __th_25 = cons(vec![sym("cbz"), 10, ".La_md_ret"], __th_24);
            let __th_26 = cons(vec![sym("cmp-i"), 10, 16], __th_25);
            let __th_27 = cons(vec![sym("bcond"), "ne", ".La_md_aux"], __th_26);
            let __th_28 = cons(vec![sym("tbz"), 11, 1, ".La_md_ret"], __th_27);
            let __th_29 = cons(vec![sym("movz"), 0, 5, 0], __th_28);
            let __th_30 = cons(vec![sym("tbz"), 11, 4, ".La_md_ret"], __th_29);
            let __th_31 = cons(vec![sym("movz"), 0, 7, 0], __th_30);
            let __th_32 = cons(vec![sym("lbl"), ".La_md_ret"], __th_31);
            let __th_33 = cons(vec![sym("add-i"), 31, 31, 32], __th_32);
            let __th_34 = cons(vec![sym("str-x"), 31, 28, 224], __th_33);
            cons(vec![sym("ret")], __th_34)
        }
    )
}

/// Fold one 128-bit PMULL accumulator `v` by key `kv` (`{k_lo, k_hi}`) and XOR with `[x1 + off]`.
// local
fn xa_a64md_crc_fold_mem(acc: Val, v: Val, kv: Val, off: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("v-pmull"), 4, v, kv], __th_1);
    let __th_3 = cons(vec![sym("v-pmull2"), 6, v, kv], __th_2);
    let __th_4 = cons(vec![sym("ldr-q"), 7, 1, off], __th_3);
    let __th_5 = cons(vec![sym("v-eor"), v, 4, 6], __th_4);
    cons(vec![sym("v-eor"), v, v, 7], __th_5)
}

/// Fold 128-bit accumulator `src` into `dst` using key `kv` (`{rk3, rk4}`).
// local
fn xa_a64md_crc_fold_reg(acc: Val, src: Val, dst: Val, kv: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("v-pmull"), 4, src, kv], __th_1);
    let __th_3 = cons(vec![sym("v-pmull2"), 7, src, kv], __th_2);
    let __th_4 = cons(vec![sym("v-eor"), dst, dst, 4], __th_3);
    cons(vec![sym("v-eor"), dst, dst, 7], __th_4)
}

/// Emit `rt_crc32_ieee_hw(x0=seed_u32, x1=ptr, x2=len16, x3=mode) -> x0=crc_u32` (len16 >= 16, multiple of 16).
/// 4-way 64-byte PMULL/PMULL2 folding (>= 64B) or short 16-byte fold (16..48B) + Barrett reduction for IEEE 0xEDB88320.
// local
fn xa_a64md_crc32_ieee_ir(lbl: Val) -> Val {
    let a0 = {
        let __th_1 = vec![vec![sym("lbl"), lbl]];
        let __th_2 = cons(vec![sym("cmp-i"), 2, 64], __th_1);
        let __th_3 = cons(vec![sym("bcond"), "lo", ".La_crc_short"], __th_2);
        let __th_4 = cons(vec![sym("ldr-q"), 0, 1, 0], __th_3);
        let __th_5 = cons(vec![sym("ldr-q"), 1, 1, 16], __th_4);
        let __th_6 = cons(vec![sym("ldr-q"), 2, 1, 32], __th_5);
        let __th_7 = cons(vec![sym("ldr-q"), 3, 1, 48], __th_6);
        let __th_8 = cons(vec![sym("mvn-r"), 0, 0], __th_7);
        let __th_9 = cons(vec![sym("ubfm"), 0, 0, 0, 31], __th_8);
        let __th_10 = cons(vec![sym("fmov-dx"), 4, 0], __th_9);
        let __th_11 = cons(vec![sym("v-eor"), 0, 0, 4], __th_10);
        let __th_12 = cons(vec![sym("add-i"), 1, 1, 64], __th_11);
        let __th_13 = cons(vec![sym("sub-i"), 2, 2, 64], __th_12);
        let __th_14 = cons(vec![sym("cmp-i"), 2, 64], __th_13);
        cons(vec![sym("bcond"), "lo", ".La_crc_f4"], __th_14)
    };
    let a1 = cons(vec![sym("lbl"), ".La_crc_lp64"], xa_a64md_load_q(a0, 5, 5708721108, 7631803798));
    let a2 = xa_a64md_crc_fold_mem(xa_a64md_crc_fold_mem(xa_a64md_crc_fold_mem(xa_a64md_crc_fold_mem(a1, 0, 5, 0), 1, 5, 16), 2, 5, 32), 3, 5, 48);
    let a3 = xa_a64md_load_q({
        let __th_1 = a2;
        let __th_2 = cons(vec![sym("add-i"), 1, 1, 64], __th_1);
        let __th_3 = cons(vec![sym("sub-i"), 2, 2, 64], __th_2);
        let __th_4 = cons(vec![sym("cmp-i"), 2, 64], __th_3);
        let __th_5 = cons(vec![sym("bcond"), "hs", ".La_crc_lp64"], __th_4);
        cons(vec![sym("lbl"), ".La_crc_f4"], __th_5)
    }, 6, 6259578832, 3433693342);
    let a4 = xa_a64md_crc_fold_reg(xa_a64md_crc_fold_reg(xa_a64md_crc_fold_reg(a3, 0, 1, 6), 1, 2, 6), 2, 3, 6);
    let a4s = xa_a64md_load_q({
        let __th_1 = a4;
        let __th_2 = cons(vec![sym("b"), ".La_crc_lp16"], __th_1);
        let __th_3 = cons(vec![sym("lbl"), ".La_crc_short"], __th_2);
        let __th_4 = cons(vec![sym("ldr-q"), 3, 1, 0], __th_3);
        let __th_5 = cons(vec![sym("mvn-r"), 0, 0], __th_4);
        let __th_6 = cons(vec![sym("ubfm"), 0, 0, 0, 31], __th_5);
        let __th_7 = cons(vec![sym("fmov-dx"), 4, 0], __th_6);
        let __th_8 = cons(vec![sym("v-eor"), 3, 3, 4], __th_7);
        let __th_9 = cons(vec![sym("add-i"), 1, 1, 16], __th_8);
        cons(vec![sym("sub-i"), 2, 2, 16], __th_9)
    }, 6, 6259578832, 3433693342);
    let a5 = {
        let __th_1 = cons(vec![sym("lbl"), ".La_crc_lp16"], a4s);
        let __th_2 = cons(vec![sym("cmp-i"), 2, 16], __th_1);
        let __th_3 = cons(vec![sym("bcond"), "lo", ".La_crc_red"], __th_2);
        let __th_4 = cons(vec![sym("v-pmull"), 4, 3, 6], __th_3);
        let __th_5 = cons(vec![sym("v-pmull2"), 7, 3, 6], __th_4);
        let __th_6 = cons(vec![sym("ldr-q"), 16, 1, 0], __th_5);
        let __th_7 = cons(vec![sym("v-eor"), 3, 4, 7], __th_6);
        let __th_8 = cons(vec![sym("v-eor"), 3, 3, 16], __th_7);
        let __th_9 = cons(vec![sym("add-i"), 1, 1, 16], __th_8);
        let __th_10 = cons(vec![sym("sub-i"), 2, 2, 16], __th_9);
        let __th_11 = cons(vec![sym("b"), ".La_crc_lp16"], __th_10);
        let __th_12 = cons(vec![sym("lbl"), ".La_crc_red"], __th_11);
        let __th_13 = cons(vec![sym("v-movi0"), 17], __th_12);
        let __th_14 = cons(vec![sym("v-ext"), 4, 3, 17, 8], __th_13);
        let __th_15 = cons(vec![sym("v-ext"), 18, 6, 17, 8], __th_14);
        let __th_16 = cons(vec![sym("v-pmull"), 3, 3, 18], __th_15);
        cons(vec![sym("v-eor"), 3, 3, 4], __th_16)
    };
    let a6 = xa_a64md_load_q(xa_a64md_load_q(a5, 5, 5969371428, 0), 19, 4294967295, 0);
    let a7 = {
        let __th_1 = a6;
        let __th_2 = cons(vec![sym("v-ext"), 4, 3, 17, 4], __th_1);
        let __th_3 = cons(vec![sym("v-and"), sym("b16"), 3, 3, 19], __th_2);
        let __th_4 = cons(vec![sym("v-pmull"), 3, 3, 5], __th_3);
        cons(vec![sym("v-eor"), 3, 3, 4], __th_4)
    };
    let a8 = xa_a64md_load_q(xa_a64md_load_q(a7, 5, 8439010881, 0), 6, 7976584769, 0);
    reverse(
        {
            let __th_1 = a8;
            let __th_2 = cons(vec![sym("v-mov"), 4, 3], __th_1);
            let __th_3 = cons(vec![sym("v-and"), sym("b16"), 3, 3, 19], __th_2);
            let __th_4 = cons(vec![sym("v-pmull"), 3, 3, 5], __th_3);
            let __th_5 = cons(vec![sym("v-and"), sym("b16"), 3, 3, 19], __th_4);
            let __th_6 = cons(vec![sym("v-pmull"), 3, 3, 6], __th_5);
            let __th_7 = cons(vec![sym("v-eor"), 3, 3, 4], __th_6);
            let __th_8 = cons(vec![sym("v-umov-d"), 0, 3, 0], __th_7);
            let __th_9 = cons(vec![sym("ubfm"), 0, 0, 32, 63], __th_8);
            let __th_10 = cons(vec![sym("mvn-r"), 0, 0], __th_9);
            let __th_11 = cons(vec![sym("ubfm"), 0, 0, 0, 31], __th_10);
            let __th_12 = cons(vec![sym("str-x"), 31, 28, 224], __th_11);
            cons(vec![sym("ret")], __th_12)
        }
    )
}

/// Emit `rt_adler32_hw(x0=state_u32, x1=ptr, x2=len16, x3=mode) -> x0=state_u32` (len16 >= 16, multiple of 16).
/// Baseline ARMv8.0 NEON 16B/iter loop (caller-saved v0..v7, v16..v23 only; max chunk 128*16 = 2048 B).
// local
fn xa_a64md_adler32_ir(lbl: Val) -> Val {
    let a0 = xa_a64md_load_q(vec![vec![sym("lbl"), lbl]], 4, 71777214294589695, 71777214294589695);
    let a1 = xa_a64md_load_q(a0, 5, 2814801307631632, 562967133683720);
    let a2 = xa_a64md_load_q(a1, 6, 2533322035888143, 281487861940231);
    reverse(
        {
            let __th_1 = a2;
            let __th_2 = cons(vec![sym("ubfm"), 4, 0, 0, 15], __th_1);
            let __th_3 = cons(vec![sym("ubfm"), 5, 0, 16, 31], __th_2);
            let __th_4 = cons(vec![sym("movz"), 8, 65521, 0], __th_3);
            let __th_5 = cons(vec![sym("lbl"), ".La_adl_out"], __th_4);
            let __th_6 = cons(vec![sym("ubfm"), 6, 2, 4, 63], __th_5);
            let __th_7 = cons(vec![sym("cmp-i"), 6, 128], __th_6);
            let __th_8 = cons(vec![sym("bcond"), "ls", ".La_adl_k"], __th_7);
            let __th_9 = cons(vec![sym("movz"), 6, 128, 0], __th_8);
            let __th_10 = cons(vec![sym("lbl"), ".La_adl_k"], __th_9);
            let __th_11 = cons(vec![sym("movz"), 7, 16, 0], __th_10);
            let __th_12 = cons(vec![sym("mul"), 7, 6, 7], __th_11);
            let __th_13 = cons(vec![sym("sub-r"), 2, 2, 7], __th_12);
            let __th_14 = cons(vec![sym("fmov-dx"), 0, 4], __th_13);
            let __th_15 = cons(vec![sym("fmov-dx"), 1, 5], __th_14);
            let __th_16 = cons(vec![sym("v-movi0"), 2], __th_15);
            let __th_17 = cons(vec![sym("lbl"), ".La_adl_in"], __th_16);
            let __th_18 = cons(vec![sym("ldr-q"), 3, 1, 0], __th_17);
            let __th_19 = cons(vec![sym("v-add"), sym("s4"), 2, 2, 0], __th_18);
            let __th_20 = cons(vec![sym("v-and"), sym("b16"), 7, 3, 4], __th_19);
            let __th_21 = cons(vec![sym("v-ushr"), sym("h8"), 16, 3, 8], __th_20);
            let __th_22 = cons(vec![sym("v-add"), sym("h8"), 17, 7, 16], __th_21);
            let __th_23 = cons(vec![sym("v-saddlp-s4"), 17, 17], __th_22);
            let __th_24 = cons(vec![sym("v-add"), sym("s4"), 0, 0, 17], __th_23);
            let __th_25 = cons(vec![sym("v-mul"), sym("h8"), 18, 7, 5], __th_24);
            let __th_26 = cons(vec![sym("v-mla"), sym("h8"), 18, 16, 6], __th_25);
            let __th_27 = cons(vec![sym("v-saddlp-s4"), 18, 18], __th_26);
            let __th_28 = cons(vec![sym("v-add"), sym("s4"), 1, 1, 18], __th_27);
            let __th_29 = cons(vec![sym("add-i"), 1, 1, 16], __th_28);
            let __th_30 = cons(vec![sym("sub-i"), 6, 6, 1], __th_29);
            let __th_31 = cons(vec![sym("cbnz"), 6, ".La_adl_in"], __th_30);
            let __th_32 = cons(vec![sym("v-shl-s4"), 2, 2, 4], __th_31);
            let __th_33 = cons(vec![sym("v-add"), sym("s4"), 1, 1, 2], __th_32);
            let __th_34 = cons(vec![sym("v-addv"), sym("s4"), 0, 0], __th_33);
            let __th_35 = cons(vec![sym("v-umov-s"), 4, 0, 0], __th_34);
            let __th_36 = cons(vec![sym("v-addv"), sym("s4"), 1, 1], __th_35);
            let __th_37 = cons(vec![sym("v-umov-s"), 5, 1, 0], __th_36);
            let __th_38 = cons(vec![sym("udiv"), 9, 4, 8], __th_37);
            let __th_39 = cons(vec![sym("msub"), 4, 9, 8, 4], __th_38);
            let __th_40 = cons(vec![sym("udiv"), 9, 5, 8], __th_39);
            let __th_41 = cons(vec![sym("msub"), 5, 9, 8, 5], __th_40);
            let __th_42 = cons(vec![sym("cbnz"), 2, ".La_adl_out"], __th_41);
            let __th_43 = cons(vec![sym("movz"), 9, 1, 1], __th_42);
            let __th_44 = cons(vec![sym("madd"), 0, 5, 9, 4], __th_43);
            let __th_45 = cons(vec![sym("str-x"), 31, 28, 224], __th_44);
            cons(vec![sym("ret")], __th_45)
        }
    )
}

/// Dispatch hand-assembled AArch64 `a64-media-hw` checksum leaves by routine name.
pub fn xa_a64_media_leaf_ir(fname: Val, lbl: Val) -> Val {
    let r4 = xa_a64_r4_media_leaf_ir(fname, lbl);
    if (!r4.is_none()) {
        r4
    } else if (fname == "rt_media_hw_probe") {
        xa_a64md_probe_ir(lbl)
    } else if (fname == "rt_crc32_ieee_hw") {
        xa_a64md_crc32_ieee_ir(lbl)
    } else if (fname == "rt_adler32_hw") {
        xa_a64md_adler32_ir(lbl)
    } else {
        panic!("{}", concat("xa-a64-media-leaf-ir: unknown a64-media-hw leaf ", fname));
    }
}

