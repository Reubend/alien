// [Alien pure view (rust) | 163 fns, 0 structs | 0 effectful]
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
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

/// Emit prologue, entry parameter setup, and lowered hot+cold blocks into one AArch64 IR list.
pub fn xa_be_a64_blk_has_fp_get_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let op = xa_air_inst_op(xa_air_v_inst_at(insts, i));
        (al_eq(op, sym("l.fp.get")) || (op == "l.fp.get"))
    })) {
        true
    } else {
        xa_be_a64_blk_has_fp_get_p(insts, al_wrap((i + 1)), n)
    }
}

/// Scan all blocks of a function to report `(has-switch-p . has-fp-get-p)`.
pub fn xa_be_a64_fn_has_jtbl_or_fp_p(blks: Val, i: Val, n: Val, has_sw: Val, has_fp: Val) -> Val {
    if (i >= n) {
        cons(has_sw, has_fp)
    } else {
        let blk = xa_air_v_blk_at(blks, i);
        let tm = xa_air_blk_term(blk);
        let sw1 = if al_truthy(&(has_sw)) {
            has_sw
        } else {
            ((!tm.is_none()) && (xa_be_a64_op_str(xa_air_term_op(tm)) == "switch"))
        };
        let insts = xa_air_blk_insts(blk);
        let fp1 = if al_truthy(&(has_fp)) {
            has_fp
        } else {
            xa_be_a64_blk_has_fp_get_p(insts, 0, xa_air_v_ninsts(insts))
        };
        xa_be_a64_fn_has_jtbl_or_fp_p(blks, al_wrap((i + 1)), n, sw1, fp1)
    }
}

/// Check whether an AArch64 IR instruction accesses frame-pointer (`x29`) offsets below `limit` (or computes dynamic `x29` offsets).
pub fn xa_be_a64_ins_fp_below_p(ins: Val, limit: Val) -> Val {
    if (!pairp(ins)) {
        None
    } else {
        let op = head(ins);
        if (al_eq(op, sym("ldur-x")) ||
            al_eq(op, sym("stur-x")) ||
            al_eq(op, sym("ldur-w")) ||
            al_eq(op, sym("stur-w")) ||
            al_eq(op, sym("ldursw-x")) ||
            al_eq(op, sym("ldur-h")) ||
            al_eq(op, sym("stur-h")) ||
            al_eq(op, sym("ldursh-x")) ||
            al_eq(op, sym("ldur-b")) ||
            al_eq(op, sym("stur-b")) ||
            al_eq(op, sym("ldursb-x")) ||
            al_eq(op, sym("ldur-d")) ||
            al_eq(op, sym("stur-d")) ||
            al_eq(op, sym("ldur-s")) ||
            al_eq(op, sym("stur-s")) ||
            al_eq(op, sym("ldur-q")) ||
            al_eq(op, sym("stur-q"))) {
            if (nth(2, ins) == 29) {
                (if al_truthy(&(xa_be_a64_chk_fx_p(nth(3, ins)))) { (nth(3, ins) < limit) } else { None })
            } else {
                None
            }
        } else if (al_eq(op, sym("stp-off")) ||
            al_eq(op, sym("ldp-off")) ||
            al_eq(op, sym("stp-d-off")) ||
            al_eq(op, sym("ldp-d-off"))) {
            if (nth(3, ins) == 29) {
                if al_truthy(&(xa_be_a64_chk_fx_p(nth(4, ins)))) {
                    (al_wrap((nth(4, ins) * 8)) < limit)
                } else {
                    None
                }
            } else {
                None
            }
        } else if (al_eq(op, sym("stp-q-off")) || al_eq(op, sym("ldp-q-off"))) {
            if (nth(3, ins) == 29) {
                if al_truthy(&(xa_be_a64_chk_fx_p(nth(4, ins)))) {
                    (al_wrap((nth(4, ins) * 16)) < limit)
                } else {
                    None
                }
            } else {
                None
            }
        } else if al_eq(op, sym("sub-i")) {
            if (nth(2, ins) == 29) {
                if al_truthy(&(xa_be_a64_chk_fx_p(nth(3, ins)))) {
                    (al_wrap((0 - nth(3, ins))) < limit)
                } else {
                    None
                }
            } else {
                None
            }
        } else if al_eq(op, sym("sub-i12")) {
            (nth(2, ins) == 29)
        } else if (al_eq(op, sym("sub-r")) ||
            al_eq(op, sym("add-r")) ||
            al_eq(op, sym("add-r-lsl")) ||
            al_eq(op, sym("add-r-lsr")) ||
            al_eq(op, sym("add-r-asr")) ||
            al_eq(op, sym("sub-r-lsl")) ||
            al_eq(op, sym("sub-r-lsr")) ||
            al_eq(op, sym("sub-r-asr")) ||
            al_eq(op, sym("ldr-rx")) ||
            al_eq(op, sym("ldr-rw")) ||
            al_eq(op, sym("ldrsw-rx")) ||
            al_eq(op, sym("ldr-rh")) ||
            al_eq(op, sym("ldrsh-rx")) ||
            al_eq(op, sym("ldr-rb")) ||
            al_eq(op, sym("ldrsb-rx")) ||
            al_eq(op, sym("str-rx")) ||
            al_eq(op, sym("str-rw")) ||
            al_eq(op, sym("str-rh")) ||
            al_eq(op, sym("str-rb")) ||
            al_eq(op, sym("ldr-rd")) ||
            al_eq(op, sym("ldr-rs")) ||
            al_eq(op, sym("ldr-rq")) ||
            al_eq(op, sym("str-rd")) ||
            al_eq(op, sym("str-rs")) ||
            al_eq(op, sym("str-rq"))) {
            ((nth(2, ins) == 29) || (nth(3, ins) == 29))
        } else {
            None
        }
    }
}

/// Return true if any instruction in an AArch64 IR list accesses frame-pointer (`x29`) offsets below `limit`.
pub fn xa_be_a64_ir_uses_fp_below_p(ir: Val, limit: Val) -> Val {
    if ir.is_none() {
        None
    } else if al_truthy(&(xa_be_a64_ins_fp_below_p(head(ir), limit))) {
        true
    } else {
        xa_be_a64_ir_uses_fp_below_p(tail(ir), limit)
    }
}

/// Rewrite (or drop when 0) the prologue `sub sp, sp, old-tot` instruction before the first body block label.
pub fn xa_be_a64_patch_prologue_sub_sp(xs: Val, old_tot: Val, new_tot: Val, seen_fp: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (al_truthy(&(seen_fp)) &&
            al_eq(op, sym("sub-i")) &&
            (nth(1, ins) == 31) &&
            (nth(2, ins) == 31) &&
            (nth(3, ins) == old_tot)) {
            if (new_tot > 0) {
                xa_rev_prepend(acc, cons(vec![sym("sub-i"), 31, 31, new_tot], tail(xs)))
            } else {
                xa_rev_prepend(acc, tail(xs))
            }
        } else if (al_truthy(&(seen_fp)) && al_eq(op, sym("lbl"))) {
            xa_rev_prepend(acc, xs)
        } else {
            xa_be_a64_patch_prologue_sub_sp(tail(xs), old_tot, new_tot, if al_truthy(&(seen_fp)) {
                seen_fp
            } else {
                (al_eq(op, sym("mov-rr")) && ((nth(1, ins) == 29) && (nth(2, ins) == 31)))
            }, cons(ins, acc))
        }
    }
}

/// Shrink a framed function's prologue `sub sp` when scratch slots below `pos-after-prof` were never referenced.
pub fn xa_be_a64_trim_frame(ir_list: Val, fr: Val) -> Val {
    let pos_prof = xa_be_a64_fr_pos_after_prof(fr);
    let old_tot = xa_be_a64_fr_tot_below(fr);
    if (al_truthy(&(xa_be_a64_fr_frameless_p(fr))) ||
        (xa_be_a64_fr_alloca_base(fr) < 0) ||
        (xa_be_a64_fr_tier2_out_bytes(fr) > 0) ||
        pos_prof.is_none() ||
        (old_tot > 4095)) {
        ir_list
    } else {
        let new_tot = xa_be_a64_align_up(pos_prof, 16);
        if ((new_tot >= 16) &&
            (new_tot < old_tot) &&
            (!(al_truthy(&(xa_be_a64_ir_uses_fp_below_p(ir_list, al_wrap((0 - pos_prof)))))))) {
            xa_be_a64_patch_prologue_sub_sp(ir_list, old_tot, new_tot, None, None)
        } else {
            ir_list
        }
    }
}

/// Merge a callee's 8-bit GPR argument mask into `call-use-m` via bitwise OR.
pub fn xa_be_a64_call_use_put(cm: Val, lbl: Val, mask: Val) -> Val {
    let old = cm.get(lbl);
    map_put(cm, lbl, (if old.is_none() { mask } else { (old | mask) }))
}

/// Fast GPR argument counter avoiding `norm-rep`/`rep-kind` on common `"val"`/`"i64"`/`"ptr"` operands.
pub fn xa_be_a64_count_gpr_args_fast(args: Val, g: Val, valtbl: Val) -> Val {
    if (args.is_none() || (g >= 8)) {
        g
    } else {
        let oty = xa_air_v_op_type(head(args), valtbl);
        if (oty.is_none() ||
            (oty == "val") ||
            (oty == "i64") ||
            (oty == "ptr") ||
            (!al_truthy(&(xa_be_a64_rep_fp_simd_p(xa_air_ra_norm_rep(oty)))))) {
            xa_be_a64_count_gpr_args_fast(tail(args), al_wrap((g + 1)), valtbl)
        } else {
            xa_be_a64_count_gpr_args_fast(tail(args), g, valtbl)
        }
    }
}

/// Compute the 8-bit GPR argument register mask `((1 << min(g, 8)) - 1)` for a call's argument operands.
pub fn xa_be_a64_args_gpr_mask(args: Val, valtbl: Val) -> Val {
    al_wrap((al_wrap((1 << (xa_be_a64_count_gpr_args_fast(args, 0, valtbl) & 63))) - 1))
}

/// Single-pass per-block scanner collecting vreg use counts, frame staging/call/fp flags, and exact callee GPR masks.
pub fn xa_be_a64_scan_blk_all(insts: Val, i: Val, n: Val, valtbl: Val, fn_lbl_map: Val, mx: Val, hc: Val, hfp: Val, umap: Val, cmap: Val) -> Val {
    if (i >= n) {
        vec![mx, hc, hfp, umap, cmap]
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let args = xa_air_inst_args(ins);
        let umap1 = xa_be_a64_count_ops_wl(args, umap);
        let op = xa_be_a64_op_str(xa_air_inst_op(ins));
        let c0 = (if (op.len() > 0) { al_at(op, 0) } else { 0 });
        if (c0 == 108) {
            let c2 = (if (op.len() > 2) { al_at(op, 2) } else { 0 });
            if ((c2 == 97) && (op == "l.alloc")) {
                xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, true, hfp, umap1, xa_be_a64_call_use_put(cmap, "rt_alloc", 1))
            } else if ((c2 == 97) && (op == "l.alloc.fill")) {
                let cm1 = xa_be_a64_call_use_put(xa_be_a64_call_use_put(cmap, "rt_alloc", 1), "rt_rem_slot", 3);
                xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, xa_be_a64_max2(mx, 1), true, hfp, umap1, cm1)
            } else if ((c2 == 115) && (op == "l.store.wb")) {
                xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, true, hfp, umap1, xa_be_a64_call_use_put(cmap, "rt_rem_slot", 3))
            } else if ((c2 == 109) && (op == "l.memset")) {
                xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, true, hfp, umap1, cmap)
            } else if ((c2 == 102) && (op == "l.fp.get")) {
                xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, hc, true, umap1, cmap)
            } else {
                xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, hc, hfp, umap1, cmap)
            }
        } else if (c0 == 99) {
            if ((op == "call") || (op == "call.u")) {
                let flbl = xa_be_a64_fn_lbl(xa_air_v_callee_name(args), fn_lbl_map);
                let cm1 = xa_be_a64_call_use_put(cmap, flbl, xa_be_a64_args_gpr_mask(tail(args), valtbl));
                xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, true, hfp, umap1, cm1)
            } else if ((op == "call.ext") || (op == "call.ext.raw")) {
                xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, true, hfp, umap1, cmap)
            } else if (op == "call.rt") {
                let rt_name = xa_air_v_callee_name(args);
                let var_p = (if stringp(rt_name) { xa_be_a64_rt_variadic_p(rt_name) } else { None });
                let need = (if al_truthy(&(var_p)) { xa_be_a64_max2(0, al_wrap((xa_list_len(args) - 1))) } else { 0 });
                let cm1 = if stringp(rt_name) {
                    xa_be_a64_call_use_put(cmap, rt_name, (if al_truthy(&(var_p)) { 3 } else { xa_be_a64_args_gpr_mask(tail(args), valtbl) }))
                } else {
                    cmap
                };
                xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, xa_be_a64_max2(mx, need), true, hfp, umap1, cm1)
            } else if (op == "call.clo") {
                let need = xa_be_a64_max2(0, al_wrap((xa_list_len(args) - 1)));
                let cm1 = xa_be_a64_call_use_put(cmap, "rt_call_clo", 7);
                xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, xa_be_a64_max2(mx, need), true, hfp, umap1, cm1)
            } else {
                xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, hc, hfp, umap1, cmap)
            }
        } else if (c0 == 104) {
            if (op == "h.mv.call") {
                let need = xa_be_a64_max2(0, al_wrap((xa_list_len(args) - 1)));
                let cm1 = xa_be_a64_call_use_put(cmap, "rt_call_clo", 7);
                xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, xa_be_a64_max2(mx, need), true, hfp, umap1, cm1)
            } else if (op == "h.arena.enter") {
                xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, true, hfp, umap1, xa_be_a64_call_use_put(cmap, "rt_arena_enter", 0))
            } else if (op == "h.arena.exit") {
                let mv_p = (xa_list_len(xa_air_inst_dsts(ins)) > 1);
                let need = (if al_truthy(&(mv_p)) { xa_list_len(args) } else { 0 });
                let cm1 = xa_be_a64_call_use_put(cmap, (if al_truthy(&(mv_p)) { "rt_arena_exit_mv" } else { "rt_arena_exit" }), (if al_truthy(&(mv_p)) { 0 } else { 1 }));
                xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, xa_be_a64_max2(mx, need), true, hfp, umap1, cm1)
            } else if (op == "h.clo.new") {
                let na = xa_list_len(args);
                if (na > 1) {
                    let cm1 = xa_be_a64_call_use_put(xa_be_a64_call_use_put(cmap, "rt_alloc_clo", 15), "rt_rem_slot", 3);
                    xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, xa_be_a64_max2(mx, na), true, hfp, umap1, cm1)
                } else {
                    xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, hc, hfp, umap1, cmap)
                }
            } else if (op == "h.catch.enter") {
                xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, true, hfp, umap1, cmap)
            } else {
                xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, hc, hfp, umap1, cmap)
            }
        } else {
            xa_be_a64_scan_blk_all(insts, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx, hc, hfp, umap1, cmap)
        }
    }
}

/// Single-pass function scanner returning `(list (list max-stage has-call has-sw has-fp) use-cnt-m call-use-m)`.
pub fn xa_be_a64_scan_fn_all(blks: Val, i: Val, n: Val, valtbl: Val, fn_lbl_map: Val, mx: Val, hc: Val, hsw: Val, hfp: Val, umap: Val, cmap: Val) -> Val {
    if (i >= n) {
        vec![vec![mx, hc, hsw, hfp], umap, cmap]
    } else {
        let blk = xa_air_v_blk_at(blks, i);
        let insts = xa_air_blk_insts(blk);
        let r1 = xa_be_a64_scan_blk_all(insts, 0, xa_air_v_ninsts(insts), valtbl, fn_lbl_map, mx, hc, hfp, umap, cmap);
        let mx1 = nth(0, r1);
        let hc1 = nth(1, r1);
        let hfp1 = nth(2, r1);
        let um1 = nth(3, r1);
        let cm1 = nth(4, r1);
        let term = xa_air_blk_term(blk);
        if term.is_none() {
            xa_be_a64_scan_fn_all(blks, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx1, hc1, hsw, hfp1, um1, cm1)
        } else {
            let targs = xa_air_term_args(term);
            let um2 = xa_be_a64_count_ops_wl(targs, um1);
            let tm_op = xa_be_a64_op_str(xa_air_term_op(term));
            let tc0 = (if (tm_op.len() > 0) { al_at(tm_op, 0) } else { 0 });
            if (tc0 == 116) {
                if ((tm_op == "tailcall") || (tm_op == "tailcall.u")) {
                    let flbl = xa_be_a64_fn_lbl(xa_air_v_callee_name(targs), fn_lbl_map);
                    let cm2 = xa_be_a64_call_use_put(cm1, flbl, xa_be_a64_args_gpr_mask(tail(targs), valtbl));
                    xa_be_a64_scan_fn_all(blks, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx1, hc1, hsw, hfp1, um2, cm2)
                } else if (tm_op == "tailcall.clo") {
                    let tneed = xa_be_a64_max2(0, al_wrap((xa_list_len(targs) - 1)));
                    let cm2 = xa_be_a64_call_use_put(cm1, "rt_call_clo", 7);
                    xa_be_a64_scan_fn_all(blks, al_wrap((i + 1)), n, valtbl, fn_lbl_map, xa_be_a64_max2(mx1, tneed), true, hsw, hfp1, um2, cm2)
                } else if (tm_op == "tailcall.rt") {
                    let rt_name = xa_air_v_callee_name(targs);
                    let var_p = (if stringp(rt_name) { xa_be_a64_rt_variadic_p(rt_name) } else { None });
                    let tneed = (if al_truthy(&(var_p)) { xa_be_a64_max2(0, al_wrap((xa_list_len(targs) - 1))) } else { 0 });
                    let cm2 = if stringp(rt_name) {
                        xa_be_a64_call_use_put(cm1, rt_name, (if al_truthy(&(var_p)) { 3 } else { xa_be_a64_args_gpr_mask(tail(targs), valtbl) }))
                    } else {
                        cm1
                    };
                    xa_be_a64_scan_fn_all(blks, al_wrap((i + 1)), n, valtbl, fn_lbl_map, xa_be_a64_max2(mx1, tneed), true, hsw, hfp1, um2, cm2)
                } else if (tm_op == "trap") {
                    let user_p = (pairp(targs) && (xa_be_a64_op_str(xa_air_v_op_arg1(head(targs))) == "user"));
                    let tneed = (if al_truthy(&(user_p)) { xa_be_a64_max2(0, al_wrap((xa_list_len(targs) - 1))) } else { 0 });
                    let cm2 = (if al_truthy(&(user_p)) { xa_be_a64_call_use_put(cm1, "rt_b_error", 3) } else { cm1 });
                    xa_be_a64_scan_fn_all(blks, al_wrap((i + 1)), n, valtbl, fn_lbl_map, xa_be_a64_max2(mx1, tneed), (if al_truthy(&(hc1)) { hc1 } else { user_p }), hsw, hfp1, um2, cm2)
                } else {
                    xa_be_a64_scan_fn_all(blks, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx1, hc1, hsw, hfp1, um2, cm1)
                }
            } else if ((tc0 == 115) && (tm_op == "switch")) {
                xa_be_a64_scan_fn_all(blks, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx1, hc1, true, hfp1, um2, cm1)
            } else if ((tc0 == 104) && (tm_op == "h.catch-ret")) {
                xa_be_a64_scan_fn_all(blks, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx1, true, hsw, hfp1, um2, xa_be_a64_call_use_put(cm1, "rt_arena_unwind_to", 3))
            } else {
                xa_be_a64_scan_fn_all(blks, al_wrap((i + 1)), n, valtbl, fn_lbl_map, mx1, hc1, hsw, hfp1, um2, cm1)
            }
        }
    }
}

/// Scan `ir` for every `[x29, #off]` stack slot read and candidate non-GC store offsets; returns `'bail` if `x29` escapes.
pub fn xa_be_a64_dss_scan(xs: Val, gc_floor: Val, safe_slot_min: Val, used_m: Val, cands: Val) -> Val {
    if xs.is_none() {
        cons(used_m, cands)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let __xar_case_k = op;
        if __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldur-s") {
            if (nth(2, ins) == 29) {
                let off = nth(3, ins);
                xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, map_put(map_put(used_m, off, true), (off & -8), true), cands)
            } else {
                xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cands)
            }
        } else if __xar_case_k == sym("ldur-q") {
            if (nth(2, ins) == 29) {
                let off = nth(3, ins);
                xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, map_put(map_put(used_m, off, true), al_wrap((off + 8)), true), cands)
            } else {
                xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cands)
            }
        } else if __xar_case_k == sym("ldp-off") || __xar_case_k == sym("ldp-d-off") {
            if (nth(3, ins) == 29) {
                let off = al_wrap((nth(4, ins) * 8));
                xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, map_put(map_put(used_m, off, true), al_wrap((off + 8)), true), cands)
            } else {
                xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cands)
            }
        } else if __xar_case_k == sym("ldp-q-off") {
            if (nth(3, ins) == 29) {
                let off = al_wrap((nth(4, ins) * 16));
                xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, map_put(map_put(map_put(map_put(used_m, off, true), al_wrap((off + 8)), true), al_wrap((off + 16)), true), al_wrap((off + 24)), true), cands)
            } else {
                xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cands)
            }
        } else if __xar_case_k == sym("stur-x") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("stur-s") {
            if ((nth(2, ins) == 29) && (nth(3, ins) < gc_floor) && (nth(3, ins) >= safe_slot_min)) {
                xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cons(nth(3, ins), cands))
            } else {
                xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cands)
            }
        } else if __xar_case_k == sym("stur-q") {
            if ((nth(2, ins) == 29) &&
                (al_wrap((nth(3, ins) + 8)) < gc_floor) &&
                (nth(3, ins) >= safe_slot_min)) {
                xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cons(cons(sym("q"), nth(3, ins)), cands))
            } else {
                xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cands)
            }
        } else if __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") {
            if (nth(2, ins) == 29) {
                sym("bail")
            } else {
                xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cands)
            }
        } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-ext") || __xar_case_k == sym("sub-ext") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") {
            if ((nth(2, ins) == 29) || (nth(3, ins) == 29)) {
                sym("bail")
            } else {
                xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cands)
            }
        } else if __xar_case_k == sym("mov-rr") {
            if ((nth(2, ins) == 29) && (!(nth(1, ins) == 31))) {
                sym("bail")
            } else {
                xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cands)
            }
        } else {
            xa_be_a64_dss_scan(tail(xs), gc_floor, safe_slot_min, used_m, cands)
        }
    }
}

/// Check whether any candidate non-GC store offset recorded by `dss-scan` is absent from `used-m`.
pub fn xa_be_a64_dss_any_dead_p(cands: Val, used_m: Val) -> Val {
    if cands.is_none() {
        None
    } else {
        let c = head(cands);
        if pairp(c) {
            let off = tail(c);
            if ((!used_m.contains_key(off)) && (!(used_m.contains_key(al_wrap((off + 8)))))) {
                true
            } else {
                xa_be_a64_dss_any_dead_p(tail(cands), used_m)
            }
        } else if ((!used_m.contains_key(c)) && (!(used_m.contains_key((c & -8))))) {
            true
        } else {
            xa_be_a64_dss_any_dead_p(tail(cands), used_m)
        }
    }
}

/// Filter out single-slot stores to non-GC raw/scratch stack slots (`off < gc-floor`, `off >= safe-slot-min`) with zero reads.
pub fn xa_be_a64_dss_filter(xs: Val, gc_floor: Val, safe_slot_min: Val, used_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((al_eq(op, sym("stur-x")) ||
                al_eq(op, sym("stur-w")) ||
                al_eq(op, sym("stur-h")) ||
                al_eq(op, sym("stur-b")) ||
                al_eq(op, sym("stur-d")) ||
                al_eq(op, sym("stur-s"))) &&
            (nth(2, ins) == 29)) {
            let off = nth(3, ins);
            if ((off < gc_floor) &&
                (off >= safe_slot_min) &&
                (!used_m.contains_key(off)) &&
                (!(used_m.contains_key((off & -8))))) {
                xa_be_a64_dss_filter(tail(xs), gc_floor, safe_slot_min, used_m, acc)
            } else {
                xa_be_a64_dss_filter(tail(xs), gc_floor, safe_slot_min, used_m, cons(ins, acc))
            }
        } else if (al_eq(op, sym("stur-q")) && (nth(2, ins) == 29)) {
            let off = nth(3, ins);
            if ((off < gc_floor) &&
                (al_wrap((off + 8)) < gc_floor) &&
                (off >= safe_slot_min) &&
                (!used_m.contains_key(off)) &&
                (!(used_m.contains_key(al_wrap((off + 8)))))) {
                xa_be_a64_dss_filter(tail(xs), gc_floor, safe_slot_min, used_m, acc)
            } else {
                xa_be_a64_dss_filter(tail(xs), gc_floor, safe_slot_min, used_m, cons(ins, acc))
            }
        } else {
            xa_be_a64_dss_filter(tail(xs), gc_floor, safe_slot_min, used_m, cons(ins, acc))
        }
    }
}

/// Eliminate dead writes to unread non-GC raw/scratch stack slots below `gc-floor` (zero IR allocation when none exist).
pub fn xa_be_a64_dead_slot_stores(ir: Val, fr: Val, safe_slot_min: Val, has_fp_get_p: Val) -> Val {
    let gc_floor = if al_truthy(&(xa_be_a64_fr_counted_p(fr))) {
        al_wrap((-8 - al_wrap((8 * xa_be_a64_fr_n_tot(fr)))))
    } else {
        -8
    };
    if (ir.is_none() ||
        al_truthy(&(has_fp_get_p)) ||
        al_truthy(&(xa_be_a64_fr_frameless_p(fr))) ||
        (safe_slot_min >= gc_floor) ||
        (al_wrap((0 - xa_be_a64_fr_tot_below(fr))) >= gc_floor)) {
        ir
    } else {
        let sc = xa_be_a64_dss_scan(ir, gc_floor, safe_slot_min, HashMap::new(), None);
        if (al_eq(sc, sym("bail")) ||
            tail(sc).is_none() ||
            (!(al_truthy(&(xa_be_a64_dss_any_dead_p(tail(sc), head(sc))))))) {
            ir
        } else {
            xa_be_a64_dss_filter(ir, gc_floor, safe_slot_min, head(sc), None)
        }
    }
}

/// Build `(list cs-pairs cs-off-m cs-mask)` for callee-saved GPRs in `x19..x25` with canonical offsets in `[-248, -8]`.
pub fn xa_be_a64_rcs_build_saved(raw_offs: Val, pairs: Val, off_m: Val, mask: Val) -> Val {
    if raw_offs.is_none() {
        vec![reverse(pairs), off_m, mask]
    } else {
        let p = head(raw_offs);
        let gid = xa_be_a64_gpr_id(head(p));
        let off = tail(p);
        if ((gid >= 19) && (gid <= 25) && (off >= -248) && (off <= -8) && ((off & 7) == 0)) {
            xa_be_a64_rcs_build_saved(tail(raw_offs), cons(cons(gid, off), pairs), map_put(off_m, off, gid), (mask | al_wrap((1 << (gid & 63)))))
        } else {
            xa_be_a64_rcs_build_saved(tail(raw_offs), pairs, off_m, mask)
        }
    }
}

/// Verify `op` is handled by `xa-be-a64-rcs-subst-ins` so remapping never misses a GPR operand.
pub fn xa_be_a64_rcs_known_op_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("lbl") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("br") || __xar_case_k == sym("ret") || __xar_case_k == sym("nop") || __xar_case_k == sym("brk") || __xar_case_k == sym("dmb-oshld") || __xar_case_k == sym("dmb-osh") || __xar_case_k == sym("dmb-ishld") || __xar_case_k == sym("dmb-ish") || __xar_case_k == sym("dsb-ish") || __xar_case_k == sym("dsb-ishst") || __xar_case_k == sym("dsb-sy") || __xar_case_k == sym("isb") || __xar_case_k == sym("wfi") || __xar_case_k == sym("yield") || __xar_case_k == sym("clrex") || __xar_case_k == sym("movz") || __xar_case_k == sym("movk") || __xar_case_k == sym("movn") || __xar_case_k == sym("mov-rr") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") || __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-ext") || __xar_case_k == sym("sub-ext") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("udiv32") || __xar_case_k == sym("madd") || __xar_case_k == sym("msub") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("ccmp-i") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-sp") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("cset") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("adr-str-x") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") || __xar_case_k == sym("stp-pre") || __xar_case_k == sym("ldp-post") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("ldp-off") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("ldp-q-off") || __xar_case_k == sym("ldar-x") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("ldar-w") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("ldar-h") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("ldar-b") || __xar_case_k == sym("stlr-b") || __xar_case_k == sym("ldaxr-x") || __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("ldaxr-w") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("ldaxr-h") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("ldaxr-b") || __xar_case_k == sym("stlxr-b") || __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") || __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") || __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmsub-d") || __xar_case_k == sym("fcmp-d") || __xar_case_k == sym("fcsel-d") || __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("scvtf-dx") || __xar_case_k == sym("fcvtzs-xd") || __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") || __xar_case_k == sym("fsqrt-s") || __xar_case_k == sym("fmadd-s") || __xar_case_k == sym("fmsub-s") || __xar_case_k == sym("fcmp-s") || __xar_case_k == sym("fmov-ss") || __xar_case_k == sym("fmov-sx") || __xar_case_k == sym("fmov-xs") || __xar_case_k == sym("fcvt-ds") || __xar_case_k == sym("fcvt-sd") || __xar_case_k == sym("fcvt-sh") || __xar_case_k == sym("fcvt-hs") || __xar_case_k == sym("v-fcvtl-h") || __xar_case_k == sym("v-fcvtl2-h") || __xar_case_k == sym("v-fcvtn-h") || __xar_case_k == sym("v-fcvtn2-h") || __xar_case_k == sym("cnt-8b") || __xar_case_k == sym("addv-8b") || __xar_case_k == sym("v-mov") || __xar_case_k == sym("v-fcvtl") || __xar_case_k == sym("v-fcvtl2") || __xar_case_k == sym("v-sxtl") || __xar_case_k == sym("v-addp-d") || __xar_case_k == sym("v-faddp-d") || __xar_case_k == sym("v-dup-s") || __xar_case_k == sym("v-dup-d") || __xar_case_k == sym("v-movi0") || __xar_case_k == sym("fmov-di") || __xar_case_k == sym("v-add") || __xar_case_k == sym("v-sub") || __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") || __xar_case_k == sym("v-cmeq") || __xar_case_k == sym("v-cmgt") || __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fsqrt") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fmls") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") || __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") || __xar_case_k == sym("v-eor") || __xar_case_k == sym("v-bsl") || __xar_case_k == sym("v-rev32") || __xar_case_k == sym("v-sha1c") || __xar_case_k == sym("v-sha1p") || __xar_case_k == sym("v-sha1m") || __xar_case_k == sym("v-sha1su0") || __xar_case_k == sym("v-sha1h") || __xar_case_k == sym("v-sha1su1") || __xar_case_k == sym("v-sha256h") || __xar_case_k == sym("v-sha256h2") || __xar_case_k == sym("v-sha256su0") || __xar_case_k == sym("v-sha256su1") || __xar_case_k == sym("crc32cb") || __xar_case_k == sym("crc32ch") || __xar_case_k == sym("crc32cw") || __xar_case_k == sym("crc32cx") || __xar_case_k == sym("v-smull-h8") || __xar_case_k == sym("v-smull2-h8") || __xar_case_k == sym("v-smull-s4") || __xar_case_k == sym("v-smull2-s4") || __xar_case_k == sym("v-addp-s4") || __xar_case_k == sym("v-saddlp-s4") || __xar_case_k == sym("v-sdot-s4") || __xar_case_k == sym("v-ushr") || __xar_case_k == sym("v-usra") || __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") || __xar_case_k == sym("v-dup-gpr") || __xar_case_k == sym("v-dup-elt") || __xar_case_k == sym("v-umov-b") || __xar_case_k == sym("v-umov-h") || __xar_case_k == sym("v-umov-s") || __xar_case_k == sym("v-umov-d") || __xar_case_k == sym("v-smov-b") || __xar_case_k == sym("v-smov-h") || __xar_case_k == sym("v-smov-s") {
        true
    } else {
        None
    }
}

/// Verify every reference to a candidate callee-saved slot is strictly its canonical save/restore and check for
/// catch-handler `adr-lbl`, escaping `x29`, syscalls, or unknown ops; returns `(cons ok-p has-real-call-p)`.
pub fn xa_be_a64_rcs_check(xs: Val, cs_off_m: Val, has_call: Val) -> Val {
    if xs.is_none() {
        cons(true, has_call)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (!al_truthy(&(xa_be_a64_rcs_known_op_p(op)))) {
            cons(None, None)
        } else {
            let __xar_case_k = op;
            if __xar_case_k == sym("adr-lbl") {
                if al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(2, ins)))) {
                    cons(None, None)
                } else {
                    xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
                }
            } else if __xar_case_k == sym("blr") {
                xa_be_a64_rcs_check(tail(xs), cs_off_m, true)
            } else if __xar_case_k == sym("bl") {
                let is_trap = if al_truthy(&(xa_be_a64_peep_noreturn_trap_p(nth(1, ins)))) {
                    (pairp(tail(xs)) && al_eq(head(head(tail(xs))), sym("brk")))
                } else {
                    None
                };
                xa_be_a64_rcs_check(tail(xs), cs_off_m, (if al_truthy(&(has_call)) { has_call } else { (!al_truthy(&(is_trap))) }))
            } else if __xar_case_k == sym("stp-pre") {
                if (ins == vec![sym("stp-pre"), 29, 30, 31, -2]) {
                    xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
                } else {
                    cons(None, None)
                }
            } else if __xar_case_k == sym("ldp-post") {
                if (ins == vec![sym("ldp-post"), 29, 30, 31, 2]) {
                    xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
                } else {
                    cons(None, None)
                }
            } else if __xar_case_k == sym("stur-x") || __xar_case_k == sym("ldur-x") {
                if ((nth(2, ins) == 29) && cs_off_m.contains_key(nth(3, ins))) {
                    if (nth(1, ins) == cs_off_m.get(nth(3, ins))) {
                        xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
                    } else {
                        cons(None, None)
                    }
                } else {
                    xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
                }
            } else if __xar_case_k == sym("stp-off") || __xar_case_k == sym("ldp-off") {
                if (nth(3, ins) == 29) {
                    let o1 = al_wrap((nth(4, ins) * 8));
                    let o2 = al_wrap((o1 + 8));
                    let ok1 = ((!cs_off_m.contains_key(o1)) || (nth(1, ins) == cs_off_m.get(o1)));
                    let ok2 = ((!cs_off_m.contains_key(o2)) || (nth(2, ins) == cs_off_m.get(o2)));
                    if (al_truthy(&(ok1)) && al_truthy(&(ok2))) {
                        xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
                    } else {
                        cons(None, None)
                    }
                } else {
                    xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
                }
            } else if __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("stur-s") {
                if ((nth(2, ins) == 29) && cs_off_m.contains_key((nth(3, ins) & -8))) {
                    cons(None, None)
                } else {
                    xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
                }
            } else if __xar_case_k == sym("ldur-q") || __xar_case_k == sym("stur-q") {
                if ((nth(2, ins) == 29) &&
                    (cs_off_m.contains_key(nth(3, ins)) || cs_off_m.contains_key(al_wrap((nth(3, ins) + 8))))) {
                    cons(None, None)
                } else {
                    xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
                }
            } else if __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("ldp-d-off") {
                if ((nth(3, ins) == 29) &&
                    al_truthy(&({
                        let o1 = al_wrap((nth(4, ins) * 8));
                        (cs_off_m.contains_key(o1) || cs_off_m.contains_key(al_wrap((o1 + 8))))
                    }))) {
                    cons(None, None)
                } else {
                    xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
                }
            } else if __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("ldp-q-off") {
                if ((nth(3, ins) == 29) &&
                    al_truthy(&({
                        let o1 = al_wrap((nth(4, ins) * 16));
                        (
                            cs_off_m.contains_key(o1) ||
                            (
                                cs_off_m.contains_key(al_wrap((o1 + 8))) ||
                                (cs_off_m.contains_key(al_wrap((o1 + 16))) || cs_off_m.contains_key(al_wrap((o1 + 24))))
                            )
                        )
                    }))) {
                    cons(None, None)
                } else {
                    xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
                }
            } else if __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") {
                if (nth(2, ins) == 29) {
                    cons(None, None)
                } else {
                    xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
                }
            } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-ext") || __xar_case_k == sym("sub-ext") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") {
                if ((nth(2, ins) == 29) || (nth(3, ins) == 29)) {
                    cons(None, None)
                } else {
                    xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
                }
            } else if __xar_case_k == sym("mov-rr") {
                if ((nth(2, ins) == 29) && (!(nth(1, ins) == 31))) {
                    cons(None, None)
                } else {
                    xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
                }
            } else {
                xa_be_a64_rcs_check(tail(xs), cs_off_m, has_call)
            }
        }
    }
}

/// Strip canonical saves/restores for candidate slots in `off-m`, splitting mixed `stp-off`/`ldp-off` pairs.
pub fn xa_be_a64_rcs_mask_sr(xs: Val, off_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((al_eq(op, sym("stur-x")) || al_eq(op, sym("ldur-x"))) &&
            (nth(2, ins) == 29) &&
            off_m.contains_key(nth(3, ins))) {
            xa_be_a64_rcs_mask_sr(tail(xs), off_m, acc)
        } else if ((al_eq(op, sym("stp-off")) || al_eq(op, sym("ldp-off"))) && (nth(3, ins) == 29)) {
            let o1 = al_wrap((nth(4, ins) * 8));
            let o2 = al_wrap((o1 + 8));
            let h1 = off_m.contains_key(o1);
            let h2 = off_m.contains_key(o2);
            let sop = (if al_eq(op, sym("stp-off")) { sym("stur-x") } else { sym("ldur-x") });
            if (al_truthy(&(h1)) && al_truthy(&(h2))) {
                xa_be_a64_rcs_mask_sr(tail(xs), off_m, acc)
            } else if al_truthy(&(h1)) {
                xa_be_a64_rcs_mask_sr(tail(xs), off_m, cons(vec![sop, nth(2, ins), 29, o2], acc))
            } else if al_truthy(&(h2)) {
                xa_be_a64_rcs_mask_sr(tail(xs), off_m, cons(vec![sop, nth(1, ins), 29, o1], acc))
            } else {
                xa_be_a64_rcs_mask_sr(tail(xs), off_m, cons(ins, acc))
            }
        } else {
            xa_be_a64_rcs_mask_sr(tail(xs), off_m, cons(ins, acc))
        }
    }
}

/// Partition masked IR into basic blocks for callee-saved interference liveness (excluding `cs-mask` from `ret` exits).
/// When `raw-mv-p` is true, `(ret)` keeps `x1..x7` live even after `(str-x 31 28 224)`.
pub fn xa_be_a64_rcs_split_blks_ex(xs: Val, bid: Val, cur_rev: Val, cur_nonlbl: Val, seen_clr: Val, buse: Val, bdef: Val, cs_mask: Val, call_use_m: Val, raw_mv_p: Val, lbl_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        let acc1 = if cur_rev.is_none() {
            acc
        } else {
            cons(vec![bid, cur_rev, buse, bdef, None, 536870911, None], acc)
        };
        cons(acc1, lbl_m)
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        let op = head(ins);
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") {
            let l = nth(1, ins);
            if al_truthy(&(cur_nonlbl)) {
                let nbid = al_wrap((bid + 1));
                xa_be_a64_rcs_split_blks_ex(r1, nbid, vec![ins], None, None, 0, 0, cs_mask, call_use_m, raw_mv_p, map_put(lbl_m, l, nbid), cons(vec![bid, cur_rev, buse, bdef, None, 0, true], acc))
            } else {
                xa_be_a64_rcs_split_blks_ex(r1, bid, cons(ins, cur_rev), None, seen_clr, buse, bdef, cs_mask, call_use_m, raw_mv_p, map_put(lbl_m, l, bid), acc)
            }
        } else if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") {
            xa_be_a64_rcs_split_blks_ex(r1, al_wrap((bid + 1)), None, None, None, 0, 0, cs_mask, call_use_m, raw_mv_p, lbl_m, cons(vec![bid, cons(ins, cur_rev), buse, bdef, vec![nth(1, ins)], 0, None], acc))
        } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") {
            let ud = xa_be_a64_peep_live_ud(ins, 469766143, 469762049, call_use_m);
            let buse1 = (buse | ((ud & 536870911) & (536870911 ^ bdef)));
            let tgt = if (al_eq(op, sym("tbz")) ||
                    al_eq(op, sym("tbz-far")) ||
                    al_eq(op, sym("tbnz")) ||
                    al_eq(op, sym("tbnz-far"))) {
                nth(3, ins)
            } else {
                nth(2, ins)
            };
            xa_be_a64_rcs_split_blks_ex(r1, al_wrap((bid + 1)), None, None, None, 0, 0, cs_mask, call_use_m, raw_mv_p, lbl_m, cons(vec![bid, cons(ins, cur_rev), buse1, bdef, vec![tgt], 0, true], acc))
        } else if __xar_case_k == sym("ret") {
            let ex = ((if (al_truthy(&(seen_clr)) && (!al_truthy(&(raw_mv_p)))) { 536346625 } else { 536346879 }) & (536870911 ^ cs_mask));
            xa_be_a64_rcs_split_blks_ex(r1, al_wrap((bid + 1)), None, None, None, 0, 0, cs_mask, call_use_m, raw_mv_p, lbl_m, cons(vec![bid, cons(ins, cur_rev), buse, bdef, None, ex, None], acc))
        } else if __xar_case_k == sym("brk") {
            xa_be_a64_rcs_split_blks_ex(r1, al_wrap((bid + 1)), None, None, None, 0, 0, cs_mask, call_use_m, raw_mv_p, lbl_m, cons(vec![bid, cons(ins, cur_rev), buse, bdef, None, 0, None], acc))
        } else if __xar_case_k == sym("br") {
            let u = xa_be_a64_peep_gbit(nth(1, ins));
            let buse1 = (buse | (u & (536870911 ^ bdef)));
            xa_be_a64_rcs_split_blks_ex(r1, al_wrap((bid + 1)), None, None, None, 0, 0, cs_mask, call_use_m, raw_mv_p, lbl_m, cons(vec![bid, cons(ins, cur_rev), buse1, bdef, None, 536870911, None], acc))
        } else {
            let ud = xa_be_a64_peep_live_ud(ins, 469766143, 469762049, call_use_m);
            let u = (ud & 536870911);
            let d = (ud >> 29);
            let buse1 = (buse | (u & (536870911 ^ bdef)));
            let bdef1 = (bdef | d);
            let sc1 = (if (al_eq(op, sym("str-x")) && (nth(2, ins) == 28) && (nth(3, ins) == 224)) { (nth(1, ins) == 31) } else { (if (al_eq(op, sym("bl")) || al_eq(op, sym("blr"))) { None } else { seen_clr }) });
            xa_be_a64_rcs_split_blks_ex(r1, bid, cons(ins, cur_rev), true, sc1, buse1, bdef1, cs_mask, call_use_m, raw_mv_p, lbl_m, acc)
        }
    }
}

/// Legacy wrapper for `xa-be-a64-rcs-split-blks-ex` (`raw-mv-p = nil`).
pub fn xa_be_a64_rcs_split_blks(xs: Val, bid: Val, cur_rev: Val, cur_nonlbl: Val, seen_clr: Val, buse: Val, bdef: Val, cs_mask: Val, call_use_m: Val, lbl_m: Val, acc: Val) -> Val {
    xa_be_a64_rcs_split_blks_ex(xs, bid, cur_rev, cur_nonlbl, seen_clr, buse, bdef, cs_mask, call_use_m, None, lbl_m, acc)
}

/// Compute block `live-out` for callee-saved interference (masking out `cs-mask` on external tailcall exits).
pub fn xa_be_a64_rcs_blk_live_out(succ_lbls: Val, exit_live: Val, ft_p: Val, next_bid: Val, lbl_m: Val, lin_m: Val, cs_mask: Val, call_use_m: Val) -> Val {
    let m0 = if al_truthy(&(ft_p)) {
        {
            let v = lin_m.get(next_bid);
            (exit_live | (if v.is_none() { 0 } else { v }))
        }
    } else {
        exit_live
    };
    if succ_lbls.is_none() {
        m0
    } else {
        let l = head(succ_lbls);
        let tbid = lbl_m.get(l);
        if (!tbid.is_none()) {
            let v = lin_m.get(tbid);
            (m0 | (if v.is_none() { 0 } else { v }))
        } else if al_truthy(&(xa_be_a64_peep_noreturn_trap_p(l))) {
            (m0 | 469762049)
        } else if ((!call_use_m.is_none()) && call_use_m.contains_key(l)) {
            let v = call_use_m.get(l);
            (m0 | ((536346624 | (if pairp(v) { head(v) } else { v })) & (536870911 ^ cs_mask)))
        } else {
            (m0 | (536870911 & (536870911 ^ cs_mask)))
        }
    }
}

/// Perform one backward sweep updating `lin-m` for callee-saved interference liveness.
pub fn xa_be_a64_rcs_live_sweep(rev_blks: Val, lbl_m: Val, lin_m: Val, cs_mask: Val, call_use_m: Val, changed: Val) -> Val {
    if rev_blks.is_none() {
        cons(changed, lin_m)
    } else {
        let blk = head(rev_blks);
        let bid = nth(0, blk);
        let bu = nth(2, blk);
        let bd = nth(3, blk);
        let lout = xa_be_a64_rcs_blk_live_out(nth(4, blk), nth(5, blk), nth(6, blk), al_wrap((bid + 1)), lbl_m, lin_m, cs_mask, call_use_m);
        let nlin = ((lout & (536870911 ^ bd)) | bu);
        let old = lin_m.get(bid);
        if ((!old.is_none()) && (old == nlin)) {
            xa_be_a64_rcs_live_sweep(tail(rev_blks), lbl_m, lin_m, cs_mask, call_use_m, changed)
        } else {
            xa_be_a64_rcs_live_sweep(tail(rev_blks), lbl_m, map_put(lin_m, bid, nlin), cs_mask, call_use_m, true)
        }
    }
}

/// Solve exact 29-bit liveness for callee-saved remapping; returns nil if fixed point exceeds `iters`.
pub fn xa_be_a64_rcs_live_solve(rev_blks: Val, lbl_m: Val, lin_m: Val, cs_mask: Val, call_use_m: Val, iters: Val) -> Val {
    if (iters <= 0) {
        None
    } else {
        let r = xa_be_a64_rcs_live_sweep(rev_blks, lbl_m, lin_m, cs_mask, call_use_m, None);
        if (!al_truthy(&(head(r)))) {
            tail(r)
        } else {
            xa_be_a64_rcs_live_solve(rev_blks, lbl_m, tail(r), cs_mask, call_use_m, al_wrap((iters - 1)))
        }
    }
}

/// Mark any callee-saved GPR unexpectedly live at function entry as non-remappable (`536870911`).
pub fn xa_be_a64_rcs_ban_entry_live(cs_list: Val, entry_in: Val, interf: Val) -> Val {
    if cs_list.is_none() {
        interf
    } else {
        let cs = head(head(cs_list));
        xa_be_a64_rcs_ban_entry_live(tail(cs_list), entry_in, if (!((entry_in & al_wrap((1 << (cs & 63)))) == 0)) {
            map_put(interf, cs, 536870911)
        } else {
            interf
        })
    }
}

/// Update 29-bit GPR interference masks for each candidate `cs` at one instruction (allowing clean `mov-rr` coalescing).
pub fn xa_be_a64_rcs_upd_interf(cs_list: Val, ins: Val, def_m: Val, use_m: Val, live: Val, nlive: Val, interf: Val) -> Val {
    if cs_list.is_none() {
        interf
    } else {
        let cs = head(head(cs_list));
        let csb = al_wrap((1 << (cs & 63)));
        let coal_p = (
            al_eq(head(ins), sym("mov-rr")) &&
            (
                (nth(1, ins) == cs) &&
                ((!(nth(2, ins) == cs)) && ((live & xa_be_a64_peep_gbit(nth(2, ins))) == 0))
            )
        );
        let add_m = (if al_truthy(&(coal_p)) { (def_m | live) } else { (if (!(((def_m | (live | nlive)) & csb) == 0)) { (def_m | (use_m | (live | nlive))) } else { 0 }) });
        xa_be_a64_rcs_upd_interf(tail(cs_list), ins, def_m, use_m, live, nlive, if (add_m == 0) {
            interf
        } else {
            {
                let cur = interf.get(cs);
                map_put(interf, cs, ((if cur.is_none() { 0 } else { cur }) | add_m))
            }
        })
    }
}

/// Walk one block's reversed instructions backward accumulating exact 29-bit GPR interference for `cs-list`.
pub fn xa_be_a64_rcs_interf_blk(rev_insns: Val, live: Val, cs_list: Val, call_use_m: Val, interf: Val) -> Val {
    if rev_insns.is_none() {
        interf
    } else {
        let ins = head(rev_insns);
        let ud = xa_be_a64_peep_live_ud(ins, 469766143, 469762049, call_use_m);
        let use_m = (ud & 536870911);
        let def_m0 = (ud >> 29);
        let def_m = if al_eq(head(ins), sym("movk")) {
            (def_m0 | xa_be_a64_peep_gbit(nth(1, ins)))
        } else {
            def_m0
        };
        let nlive = ((live & (536870911 ^ def_m0)) | use_m);
        let i1 = xa_be_a64_rcs_upd_interf(cs_list, ins, def_m, use_m, live, nlive, interf);
        xa_be_a64_rcs_interf_blk(tail(rev_insns), nlive, cs_list, call_use_m, i1)
    }
}

/// Accumulate exact 29-bit GPR interference across all blocks in `rev-blks`.
pub fn xa_be_a64_rcs_interf_blks(rev_blks: Val, lbl_m: Val, lin_m: Val, cs_list: Val, cs_mask: Val, call_use_m: Val, interf: Val) -> Val {
    if rev_blks.is_none() {
        interf
    } else {
        let blk = head(rev_blks);
        let bid = nth(0, blk);
        let lout = xa_be_a64_rcs_blk_live_out(nth(4, blk), nth(5, blk), nth(6, blk), al_wrap((bid + 1)), lbl_m, lin_m, cs_mask, call_use_m);
        let i1 = xa_be_a64_rcs_interf_blk(nth(1, blk), lout, cs_list, call_use_m, interf);
        xa_be_a64_rcs_interf_blks(tail(rev_blks), lbl_m, lin_m, cs_list, cs_mask, call_use_m, i1)
    }
}

/// Pick the first candidate caller-saved GPR whose bit is clear in interference mask `im`, or -1.
pub fn xa_be_a64_rcs_pick_free(im: Val, cands: Val) -> Val {
    if cands.is_none() {
        -1
    } else if ((im & al_wrap((1 << (head(cands) & 63)))) == 0) {
        head(cands)
    } else {
        xa_be_a64_rcs_pick_free(im, tail(cands))
    }
}

/// Greedily assign distinct free caller-saved GPRs from `x9..x15, x8..x0` to non-interfering callee-saved GPRs.
pub fn xa_be_a64_rcs_assign(cs_list: Val, interf: Val, used_t: Val, remap_m: Val, drop_off_m: Val) -> Val {
    if cs_list.is_none() {
        cons(remap_m, drop_off_m)
    } else {
        let p = head(cs_list);
        let cs = head(p);
        let off = tail(p);
        let im0 = interf.get(cs);
        let im = ((if im0.is_none() { 0 } else { im0 }) | used_t);
        let t_reg = xa_be_a64_rcs_pick_free(im, vec![9, 10, 11, 12, 13, 14, 15, 8, 7, 6, 5, 4, 3, 2, 1, 0]);
        if (t_reg < 0) {
            xa_be_a64_rcs_assign(tail(cs_list), interf, used_t, remap_m, drop_off_m)
        } else {
            xa_be_a64_rcs_assign(tail(cs_list), interf, (used_t | al_wrap((1 << (t_reg & 63)))), map_put(remap_m, cs, t_reg), map_put(drop_off_m, off, cs))
        }
    }
}

/// Lookup remapped GPR id for `r` in `remap-m`, returning `r` unchanged when unmapped.
pub fn xa_be_a64_rcs_r(r: Val, remap_m: Val) -> Val {
    let h = remap_m.get(r);
    if h.is_none() {
        r
    } else {
        h
    }
}

/// Substitute every GPR operand of `ins` according to `remap-m` (returns `'drop` on self-move `(mov-rr r r)`).
pub fn xa_be_a64_rcs_subst_ins(ins: Val, remap_m: Val) -> Val {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("lbl") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("bl") || __xar_case_k == sym("ret") || __xar_case_k == sym("nop") || __xar_case_k == sym("brk") || __xar_case_k == sym("dmb-oshld") || __xar_case_k == sym("dmb-osh") || __xar_case_k == sym("dmb-ishld") || __xar_case_k == sym("dmb-ish") || __xar_case_k == sym("dsb-ish") || __xar_case_k == sym("dsb-sy") || __xar_case_k == sym("isb") || __xar_case_k == sym("yield") || __xar_case_k == sym("clrex") || __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmsub-d") || __xar_case_k == sym("fcmp-d") || __xar_case_k == sym("fcsel-d") || __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") || __xar_case_k == sym("fsqrt-s") || __xar_case_k == sym("fmadd-s") || __xar_case_k == sym("fmsub-s") || __xar_case_k == sym("fcmp-s") || __xar_case_k == sym("fmov-ss") || __xar_case_k == sym("fcvt-ds") || __xar_case_k == sym("fcvt-sd") || __xar_case_k == sym("fcvt-sh") || __xar_case_k == sym("fcvt-hs") || __xar_case_k == sym("v-fcvtl-h") || __xar_case_k == sym("v-fcvtl2-h") || __xar_case_k == sym("v-fcvtn-h") || __xar_case_k == sym("v-fcvtn2-h") || __xar_case_k == sym("cnt-8b") || __xar_case_k == sym("addv-8b") || __xar_case_k == sym("v-mov") || __xar_case_k == sym("v-fcvtl") || __xar_case_k == sym("v-fcvtl2") || __xar_case_k == sym("v-sxtl") || __xar_case_k == sym("v-addp-d") || __xar_case_k == sym("v-faddp-d") || __xar_case_k == sym("v-dup-s") || __xar_case_k == sym("v-dup-d") || __xar_case_k == sym("v-movi0") || __xar_case_k == sym("fmov-di") || __xar_case_k == sym("v-add") || __xar_case_k == sym("v-sub") || __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") || __xar_case_k == sym("v-cmeq") || __xar_case_k == sym("v-cmgt") || __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fsqrt") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fmls") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") || __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") || __xar_case_k == sym("v-eor") || __xar_case_k == sym("v-bsl") || __xar_case_k == sym("v-rev32") || __xar_case_k == sym("v-sha1c") || __xar_case_k == sym("v-sha1p") || __xar_case_k == sym("v-sha1m") || __xar_case_k == sym("v-sha1su0") || __xar_case_k == sym("v-sha1h") || __xar_case_k == sym("v-sha1su1") || __xar_case_k == sym("v-sha256h") || __xar_case_k == sym("v-sha256h2") || __xar_case_k == sym("v-sha256su0") || __xar_case_k == sym("v-sha256su1") || __xar_case_k == sym("v-smull-h8") || __xar_case_k == sym("v-smull2-h8") || __xar_case_k == sym("v-smull-s4") || __xar_case_k == sym("v-smull2-s4") || __xar_case_k == sym("v-addp-s4") || __xar_case_k == sym("v-saddlp-s4") || __xar_case_k == sym("v-sdot-s4") || __xar_case_k == sym("v-ushr") || __xar_case_k == sym("v-usra") || __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") || __xar_case_k == sym("v-dup-elt") {
        ins
    } else if __xar_case_k == sym("mov-rr") {
        let d = xa_be_a64_rcs_r(nth(1, ins), remap_m);
        let s = xa_be_a64_rcs_r(nth(2, ins), remap_m);
        if (d == s) {
            sym("drop")
        } else {
            vec![sym("mov-rr"), d, s]
        }
    } else if __xar_case_k == sym("blr") || __xar_case_k == sym("br") {
        vec![op, xa_be_a64_rcs_r(nth(1, ins), remap_m)]
    } else if __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("cset") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("fmov-xs") || __xar_case_k == sym("fcvtzs-xd") {
        vec![op, xa_be_a64_rcs_r(nth(1, ins), remap_m), nth(2, ins)]
    } else if __xar_case_k == sym("ccmp-i") {
        vec![sym("ccmp-i"), xa_be_a64_rcs_r(nth(1, ins), remap_m), nth(2, ins), nth(3, ins), nth(4, ins)]
    } else if __xar_case_k == sym("movz") || __xar_case_k == sym("movk") || __xar_case_k == sym("movn") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("v-umov-b") || __xar_case_k == sym("v-umov-h") || __xar_case_k == sym("v-umov-s") || __xar_case_k == sym("v-umov-d") || __xar_case_k == sym("v-smov-b") || __xar_case_k == sym("v-smov-h") || __xar_case_k == sym("v-smov-s") {
        vec![op, xa_be_a64_rcs_r(nth(1, ins), remap_m), nth(2, ins), nth(3, ins)]
    } else if __xar_case_k == sym("adr-ldr-x") {
        vec![sym("adr-ldr-x"), xa_be_a64_rcs_r(nth(1, ins), remap_m), nth(2, ins)]
    } else if __xar_case_k == sym("adr-str-x") {
        vec![
            sym("adr-str-x"),
            xa_be_a64_rcs_r(nth(1, ins), remap_m),
            xa_be_a64_rcs_r(nth(2, ins), remap_m),
            nth(3, ins)
        ]
    } else if __xar_case_k == sym("mvn-r") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-sp") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("ldar-x") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("ldar-w") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("ldar-h") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("ldar-b") || __xar_case_k == sym("stlr-b") || __xar_case_k == sym("ldaxr-x") || __xar_case_k == sym("ldaxr-w") || __xar_case_k == sym("ldaxr-h") || __xar_case_k == sym("ldaxr-b") {
        vec![op, xa_be_a64_rcs_r(nth(1, ins), remap_m), xa_be_a64_rcs_r(nth(2, ins), remap_m)]
    } else if __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("fmov-sx") || __xar_case_k == sym("scvtf-dx") {
        vec![op, nth(1, ins), xa_be_a64_rcs_r(nth(2, ins), remap_m)]
    } else if __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") {
        vec![op, xa_be_a64_rcs_r(nth(1, ins), remap_m), xa_be_a64_rcs_r(nth(2, ins), remap_m), nth(3, ins)]
    } else if __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") {
        vec![op, nth(1, ins), xa_be_a64_rcs_r(nth(2, ins), remap_m), nth(3, ins)]
    } else if __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") {
        vec![
            op,
            xa_be_a64_rcs_r(nth(1, ins), remap_m),
            xa_be_a64_rcs_r(nth(2, ins), remap_m),
            nth(3, ins),
            nth(4, ins)
        ]
    } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-ext") || __xar_case_k == sym("sub-ext") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("udiv32") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("crc32cb") || __xar_case_k == sym("crc32ch") || __xar_case_k == sym("crc32cw") || __xar_case_k == sym("crc32cx") || __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("stlxr-b") || __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") || __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") {
        vec![
            op,
            xa_be_a64_rcs_r(nth(1, ins), remap_m),
            xa_be_a64_rcs_r(nth(2, ins), remap_m),
            xa_be_a64_rcs_r(nth(3, ins), remap_m)
        ]
    } else if __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("stp-pre") || __xar_case_k == sym("ldp-post") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("ldp-off") {
        vec![
            op,
            xa_be_a64_rcs_r(nth(1, ins), remap_m),
            xa_be_a64_rcs_r(nth(2, ins), remap_m),
            xa_be_a64_rcs_r(nth(3, ins), remap_m),
            nth(4, ins)
        ]
    } else if __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") {
        vec![
            op,
            nth(1, ins),
            xa_be_a64_rcs_r(nth(2, ins), remap_m),
            xa_be_a64_rcs_r(nth(3, ins), remap_m),
            nth(4, ins)
        ]
    } else if __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("ldp-q-off") {
        vec![op, nth(1, ins), nth(2, ins), xa_be_a64_rcs_r(nth(3, ins), remap_m), nth(4, ins)]
    } else if __xar_case_k == sym("v-dup-gpr") {
        vec![sym("v-dup-gpr"), nth(1, ins), nth(2, ins), xa_be_a64_rcs_r(nth(3, ins), remap_m)]
    } else if __xar_case_k == sym("madd") || __xar_case_k == sym("msub") {
        vec![
            op,
            xa_be_a64_rcs_r(nth(1, ins), remap_m),
            xa_be_a64_rcs_r(nth(2, ins), remap_m),
            xa_be_a64_rcs_r(nth(3, ins), remap_m),
            xa_be_a64_rcs_r(nth(4, ins), remap_m)
        ]
    } else {
        ins
    }
}

/// Rewrite IR applying `remap-m`, dropping saves/restores in `drop-off-m`, and splitting mixed `stp-off`/`ldp-off` pairs.
pub fn xa_be_a64_rcs_rewrite(xs: Val, remap_m: Val, drop_off_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((al_eq(op, sym("stur-x")) || al_eq(op, sym("ldur-x"))) &&
            (nth(2, ins) == 29) &&
            drop_off_m.contains_key(nth(3, ins))) {
            xa_be_a64_rcs_rewrite(tail(xs), remap_m, drop_off_m, acc)
        } else if ((al_eq(op, sym("stp-off")) || al_eq(op, sym("ldp-off"))) && (nth(3, ins) == 29)) {
            let o1 = al_wrap((nth(4, ins) * 8));
            let o2 = al_wrap((o1 + 8));
            let h1 = drop_off_m.contains_key(o1);
            let h2 = drop_off_m.contains_key(o2);
            let sop = (if al_eq(op, sym("stp-off")) { sym("stur-x") } else { sym("ldur-x") });
            if (al_truthy(&(h1)) && al_truthy(&(h2))) {
                xa_be_a64_rcs_rewrite(tail(xs), remap_m, drop_off_m, acc)
            } else if al_truthy(&(h1)) {
                xa_be_a64_rcs_rewrite(tail(xs), remap_m, drop_off_m, cons(xa_be_a64_rcs_subst_ins(vec![sop, nth(2, ins), 29, o2], remap_m), acc))
            } else if al_truthy(&(h2)) {
                xa_be_a64_rcs_rewrite(tail(xs), remap_m, drop_off_m, cons(xa_be_a64_rcs_subst_ins(vec![sop, nth(1, ins), 29, o1], remap_m), acc))
            } else {
                xa_be_a64_rcs_rewrite(tail(xs), remap_m, drop_off_m, cons(xa_be_a64_rcs_subst_ins(ins, remap_m), acc))
            }
        } else {
            let rw = xa_be_a64_rcs_subst_ins(ins, remap_m);
            xa_be_a64_rcs_rewrite(tail(xs), remap_m, drop_off_m, (if al_eq(rw, sym("drop")) { acc } else { cons(rw, acc) }))
        }
    }
}

/// Return true if `ins` touches `x29`, `x30`, or `sp` (31 in a stack-pointer slot, allowing `xzr` in value slots).
pub fn xa_be_a64_rcs_uses_fp_sp_lr_p(ins: Val) -> Val {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("lbl") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("bl") || __xar_case_k == sym("ret") || __xar_case_k == sym("nop") || __xar_case_k == sym("brk") || __xar_case_k == sym("dmb-oshld") || __xar_case_k == sym("dmb-osh") || __xar_case_k == sym("dmb-ishld") || __xar_case_k == sym("dmb-ish") || __xar_case_k == sym("dsb-ish") || __xar_case_k == sym("dsb-sy") || __xar_case_k == sym("isb") || __xar_case_k == sym("yield") || __xar_case_k == sym("clrex") || __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmsub-d") || __xar_case_k == sym("fcmp-d") || __xar_case_k == sym("fcsel-d") || __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") || __xar_case_k == sym("fsqrt-s") || __xar_case_k == sym("fmadd-s") || __xar_case_k == sym("fmsub-s") || __xar_case_k == sym("fcmp-s") || __xar_case_k == sym("fmov-ss") || __xar_case_k == sym("fcvt-ds") || __xar_case_k == sym("fcvt-sd") || __xar_case_k == sym("fcvt-sh") || __xar_case_k == sym("fcvt-hs") || __xar_case_k == sym("v-fcvtl-h") || __xar_case_k == sym("v-fcvtl2-h") || __xar_case_k == sym("v-fcvtn-h") || __xar_case_k == sym("v-fcvtn2-h") || __xar_case_k == sym("cnt-8b") || __xar_case_k == sym("addv-8b") || __xar_case_k == sym("v-mov") || __xar_case_k == sym("v-fcvtl") || __xar_case_k == sym("v-fcvtl2") || __xar_case_k == sym("v-sxtl") || __xar_case_k == sym("v-addp-d") || __xar_case_k == sym("v-faddp-d") || __xar_case_k == sym("v-dup-s") || __xar_case_k == sym("v-dup-d") || __xar_case_k == sym("v-movi0") || __xar_case_k == sym("fmov-di") || __xar_case_k == sym("v-add") || __xar_case_k == sym("v-sub") || __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") || __xar_case_k == sym("v-cmeq") || __xar_case_k == sym("v-cmgt") || __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fsqrt") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fmls") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") || __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") || __xar_case_k == sym("v-eor") || __xar_case_k == sym("v-bsl") || __xar_case_k == sym("v-rev32") || __xar_case_k == sym("v-sha1c") || __xar_case_k == sym("v-sha1p") || __xar_case_k == sym("v-sha1m") || __xar_case_k == sym("v-sha1su0") || __xar_case_k == sym("v-sha1h") || __xar_case_k == sym("v-sha1su1") || __xar_case_k == sym("v-sha256h") || __xar_case_k == sym("v-sha256h2") || __xar_case_k == sym("v-sha256su0") || __xar_case_k == sym("v-sha256su1") || __xar_case_k == sym("v-smull-h8") || __xar_case_k == sym("v-smull2-h8") || __xar_case_k == sym("v-smull-s4") || __xar_case_k == sym("v-smull2-s4") || __xar_case_k == sym("v-addp-s4") || __xar_case_k == sym("v-saddlp-s4") || __xar_case_k == sym("v-sdot-s4") || __xar_case_k == sym("v-ushr") || __xar_case_k == sym("v-usra") || __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") || __xar_case_k == sym("v-dup-elt") {
        None
    } else if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") {
        ((nth(1, ins) >= 29) || (nth(2, ins) >= 29))
    } else if __xar_case_k == sym("add-ext") || __xar_case_k == sym("sub-ext") {
        ((nth(1, ins) >= 29) || ((nth(2, ins) >= 29) || ((nth(3, ins) == 29) || (nth(3, ins) == 30))))
    } else if __xar_case_k == sym("cmp-sp") || __xar_case_k == sym("stp-pre") || __xar_case_k == sym("ldp-post") {
        true
    } else if __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("ldar-x") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("ldar-w") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("ldar-h") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("ldar-b") || __xar_case_k == sym("stlr-b") || __xar_case_k == sym("ldaxr-x") || __xar_case_k == sym("ldaxr-w") || __xar_case_k == sym("ldaxr-h") || __xar_case_k == sym("ldaxr-b") {
        ((nth(1, ins) == 29) || ((nth(1, ins) == 30) || (nth(2, ins) >= 29)))
    } else if __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") {
        (nth(2, ins) >= 29)
    } else if __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") {
        ((nth(1, ins) == 29) || ((nth(1, ins) == 30) || ((nth(2, ins) >= 29) || (nth(3, ins) >= 29))))
    } else if __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") {
        ((nth(2, ins) >= 29) || (nth(3, ins) >= 29))
    } else if __xar_case_k == sym("stp-off") || __xar_case_k == sym("ldp-off") || __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") || __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") {
        (
            (nth(1, ins) == 29) ||
            ((nth(1, ins) == 30) || ((nth(2, ins) == 29) || ((nth(2, ins) == 30) || (nth(3, ins) >= 29))))
        )
    } else if __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("ldp-q-off") {
        (nth(3, ins) >= 29)
    } else if __xar_case_k == sym("movz") || __xar_case_k == sym("movk") || __xar_case_k == sym("movn") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("cset") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("ccmp-i") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") || __xar_case_k == sym("br") || __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("fmov-xs") || __xar_case_k == sym("fcvtzs-xd") || __xar_case_k == sym("v-umov-b") || __xar_case_k == sym("v-umov-h") || __xar_case_k == sym("v-umov-s") || __xar_case_k == sym("v-umov-d") || __xar_case_k == sym("v-smov-b") || __xar_case_k == sym("v-smov-h") || __xar_case_k == sym("v-smov-s") {
        ((nth(1, ins) == 29) || (nth(1, ins) == 30))
    } else if __xar_case_k == sym("blr") {
        true
    } else if __xar_case_k == sym("mvn-r") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") || __xar_case_k == sym("adr-str-x") {
        ((nth(1, ins) == 29) || ((nth(1, ins) == 30) || ((nth(2, ins) == 29) || (nth(2, ins) == 30))))
    } else if __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("fmov-sx") || __xar_case_k == sym("scvtf-dx") {
        ((nth(2, ins) == 29) || (nth(2, ins) == 30))
    } else if __xar_case_k == sym("v-dup-gpr") {
        ((nth(3, ins) == 29) || (nth(3, ins) == 30))
    } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("udiv32") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("stlxr-b") {
        (
            (nth(1, ins) == 29) ||
            (
                (nth(1, ins) == 30) ||
                ((nth(2, ins) == 29) || ((nth(2, ins) == 30) || ((nth(3, ins) == 29) || (nth(3, ins) == 30))))
            )
        )
    } else if __xar_case_k == sym("madd") || __xar_case_k == sym("msub") {
        (
            (nth(1, ins) == 29) ||
            (
                (nth(1, ins) == 30) ||
                (
                    (nth(2, ins) == 29) ||
                    (
                        (nth(2, ins) == 30) ||
                        ((nth(3, ins) == 29) || ((nth(3, ins) == 30) || ((nth(4, ins) == 29) || (nth(4, ins) == 30))))
                    )
                )
            )
        )
    } else {
        true
    }
}

/// Advance past optional canonical `sub sp` instructions `(sub-i|sub-i12 31 31 _)` right after `(mov-rr 29 31)`.
pub fn xa_be_a64_rcs_skip_subsp(xs: Val) -> Val {
    if (pairp(xs) &&
        al_eq(head(head(xs)), sym("sub-i12")) &&
        (nth(1, head(xs)) == 31) &&
        (nth(2, head(xs)) == 31)) {
        let r1 = tail(xs);
        if (pairp(r1) &&
            al_eq(head(head(r1)), sym("sub-i")) &&
            (nth(1, head(r1)) == 31) &&
            (nth(2, head(r1)) == 31)) {
            tail(r1)
        } else {
            r1
        }
    } else if (pairp(xs) &&
        al_eq(head(head(xs)), sym("sub-i")) &&
        (nth(1, head(xs)) == 31) &&
        (nth(2, head(xs)) == 31)) {
        tail(xs)
    } else {
        xs
    }
}

/// Check whether an uncounted leaf IR list uses `x29`/`x30`/`sp` ONLY in canonical prologue/epilogue and entry stack guard.
pub fn xa_be_a64_rcs_can_strip_frame_p(xs: Val, seen_pro: Val) -> Val {
    if xs.is_none() {
        seen_pro
    } else {
        let ins = head(xs);
        if ((!al_truthy(&(seen_pro))) && al_truthy(&(xa_be_a64_tier2_in_p(xs)))) {
            None
        } else if (ins == vec![sym("cmp-sp"), 31, 16]) {
            xa_be_a64_rcs_can_strip_frame_p(tail(xs), seen_pro)
        } else if ((!al_truthy(&(seen_pro))) &&
            (ins == vec![sym("stp-pre"), 29, 30, 31, -2]) &&
            pairp(tail(xs)) &&
            (nth(1, xs) == vec![sym("mov-rr"), 29, 31])) {
            let after_sp = xa_be_a64_rcs_skip_subsp(tail(tail(xs)));
            if (pairp(after_sp) && (head(after_sp) == vec![sym("stur-x"), 31, 29, -8])) {
                xa_be_a64_rcs_can_strip_frame_p(tail(after_sp), true)
            } else {
                None
            }
        } else if (al_truthy(&(seen_pro)) &&
            (ins == vec![sym("mov-rr"), 31, 29]) &&
            pairp(tail(xs)) &&
            (nth(1, xs) == vec![sym("ldp-post"), 29, 30, 31, 2])) {
            xa_be_a64_rcs_can_strip_frame_p(tail(tail(xs)), true)
        } else if al_eq(head(ins), sym("bl")) {
            if (al_truthy(&(xa_be_a64_peep_noreturn_trap_p(nth(1, ins)))) &&
                pairp(tail(xs)) &&
                al_eq(head(head(tail(xs))), sym("brk"))) {
                xa_be_a64_rcs_can_strip_frame_p(tail(xs), seen_pro)
            } else {
                None
            }
        } else if al_truthy(&(xa_be_a64_rcs_uses_fp_sp_lr_p(ins))) {
            None
        } else {
            xa_be_a64_rcs_can_strip_frame_p(tail(xs), seen_pro)
        }
    }
}

/// Strip canonical uncounted prologue/epilogues, adding minimal `(stp-pre 29 30 31 -2) (mov-rr 29 31)` before any cold trap `bl`.
pub fn xa_be_a64_rcs_strip_frame(xs: Val, seen_pro: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        if ((!al_truthy(&(seen_pro))) &&
            (ins == vec![sym("stp-pre"), 29, 30, 31, -2]) &&
            pairp(tail(xs)) &&
            (nth(1, xs) == vec![sym("mov-rr"), 29, 31])) {
            let after_sp = xa_be_a64_rcs_skip_subsp(tail(tail(xs)));
            xa_be_a64_rcs_strip_frame(tail(after_sp), true, acc)
        } else if (al_truthy(&(seen_pro)) &&
            (ins == vec![sym("mov-rr"), 31, 29]) &&
            pairp(tail(xs)) &&
            (nth(1, xs) == vec![sym("ldp-post"), 29, 30, 31, 2])) {
            xa_be_a64_rcs_strip_frame(tail(tail(xs)), true, acc)
        } else if al_eq(head(ins), sym("bl")) {
            xa_be_a64_rcs_strip_frame(tail(xs), seen_pro, cons(ins, cons(vec![sym("mov-rr"), 29, 31], cons(vec![sym("stp-pre"), 29, 30, 31, -2], acc))))
        } else {
            xa_be_a64_rcs_strip_frame(tail(xs), seen_pro, cons(ins, acc))
        }
    }
}

/// True when `lbl` is a known noreturn runtime error/trap target that never returns to clobber `[x28 + 512..]`.
// local
fn xa_be_a64_tc_ovf_noreturn_p(lbl: Val) -> Val {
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
                                (lbl == "rt_fx_ovf") ||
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
    )
}

/// True when `ins` touches `x28` (reg 28) outside safe `[x28 + off]` loads, `[x28 + off<512]` stores, or noreturn `bl`.
// local
fn xa_be_a64_tc_ovf_bad_x28_p(op: Val, ins: Val) -> Val {
    if al_eq(op, sym("bl")) {
        None
    } else if al_eq(op, sym("ldr-x")) {
        (nth(1, ins) == 28)
    } else if al_eq(op, sym("str-x")) {
        ((nth(1, ins) == 28) || ((nth(2, ins) == 28) && (nth(3, ins) >= 512)))
    } else {
        let ud = xa_be_a64_peep_live_ud(ins, 469766143, 469762049, None);
        let u = (ud & 536870911);
        let d = (ud >> 29);
        ((!((u & 268435456) == 0)) || (!((d & 268435456) == 0)))
    }
}

/// Build local CFG adjacency map `lbl -> succ-lbls` for AArch64 IR acyclicity checking.
// local
fn xa_be_a64_tc_ovf_cfg_build(xs: Val, cur_lbl: Val, defs: Val, succs_m: Val) -> Val {
    if xs.is_none() {
        succs_m
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") {
            let nlbl = nth(1, ins);
            let sm1 = if cur_lbl.is_none() {
                succs_m
            } else {
                map_put(succs_m, cur_lbl, cons(nlbl, succs_m.get(cur_lbl)))
            };
            xa_be_a64_tc_ovf_cfg_build(r1, nlbl, defs, sm1)
        } else if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") {
            let tgt = nth(1, ins);
            let sm1 = if ((!cur_lbl.is_none()) && defs.contains_key(tgt)) {
                map_put(succs_m, cur_lbl, cons(tgt, succs_m.get(cur_lbl)))
            } else {
                succs_m
            };
            xa_be_a64_tc_ovf_cfg_build(r1, None, defs, sm1)
        } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") {
            let tgt = if (al_eq(op, sym("tbz")) ||
                    al_eq(op, sym("tbz-far")) ||
                    al_eq(op, sym("tbnz")) ||
                    al_eq(op, sym("tbnz-far"))) {
                nth(3, ins)
            } else {
                nth(2, ins)
            };
            let sm1 = if ((!cur_lbl.is_none()) && defs.contains_key(tgt)) {
                map_put(succs_m, cur_lbl, cons(tgt, succs_m.get(cur_lbl)))
            } else {
                succs_m
            };
            xa_be_a64_tc_ovf_cfg_build(r1, cur_lbl, defs, sm1)
        } else if __xar_case_k == sym("ret") || __xar_case_k == sym("brk") || __xar_case_k == sym("bl") {
            xa_be_a64_tc_ovf_cfg_build(r1, None, defs, succs_m)
        } else {
            xa_be_a64_tc_ovf_cfg_build(r1, cur_lbl, defs, succs_m)
        }
    }
}

/// Whole-function fail-closed safety scan for AArch64 acyclic call-free direct-TC overflow-arg reads.
// local
fn xa_be_a64_tc_ovf_scan(xs: Val, defs: Val, ref_lbls: Val, wr_cnt: Val, bad_slot: Val, has_ovf: Val) -> Val {
    if xs.is_none() {
        if al_truthy(&(has_ovf)) {
            vec![defs, ref_lbls, wr_cnt, bad_slot]
        } else {
            None
        }
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (al_eq(op, sym("blr")) || al_eq(op, sym("br")) || al_eq(op, sym("svc"))) {
            None
        } else if (al_eq(op, sym("bl")) && (!(al_truthy(&(xa_be_a64_tc_ovf_noreturn_p(nth(1, ins))))))) {
            None
        } else if al_truthy(&(xa_be_a64_tc_ovf_bad_x28_p(op, ins))) {
            None
        } else if al_eq(op, sym("lbl")) {
            xa_be_a64_tc_ovf_scan(r1, map_put(defs, nth(1, ins), true), ref_lbls, wr_cnt, bad_slot, has_ovf)
        } else if (al_eq(op, sym("b")) || al_eq(op, sym("b-far"))) {
            let tgt = nth(1, ins);
            if ((!stringp(tgt)) ||
                al_truthy(&(xa_be_a64_tc_ovf_noreturn_p(tgt))) ||
                ((tgt.len() > 0) &&
                    ((&tgt[0..1] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "."))) {
                xa_be_a64_tc_ovf_scan(r1, defs, map_put(ref_lbls, tgt, true), wr_cnt, bad_slot, has_ovf)
            } else {
                None
            }
        } else if (al_eq(op, sym("bcond")) ||
            al_eq(op, sym("bcond-far")) ||
            al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbz-far")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("cbnz-far")) ||
            al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbz-far")) ||
            al_eq(op, sym("tbnz")) ||
            al_eq(op, sym("tbnz-far"))) {
            let tgt = if (al_eq(op, sym("tbz")) ||
                    al_eq(op, sym("tbz-far")) ||
                    al_eq(op, sym("tbnz")) ||
                    al_eq(op, sym("tbnz-far"))) {
                nth(3, ins)
            } else {
                nth(2, ins)
            };
            xa_be_a64_tc_ovf_scan(r1, defs, map_put(ref_lbls, tgt, true), wr_cnt, bad_slot, has_ovf)
        } else if (al_eq(op, sym("ldr-x")) && (nth(2, ins) == 28) && (nth(3, ins) >= 512)) {
            xa_be_a64_tc_ovf_scan(r1, defs, ref_lbls, wr_cnt, bad_slot, true)
        } else if ((ins == vec![sym("stp-pre"), 29, 30, 31, -2]) ||
            (ins == vec![sym("mov-rr"), 29, 31]) ||
            (ins == vec![sym("mov-rr"), 31, 29]) ||
            (ins == vec![sym("ldp-post"), 29, 30, 31, 2]) ||
            (ins == vec![sym("cmp-sp"), 31, 16]) ||
            ((al_eq(op, sym("sub-i")) || al_eq(op, sym("sub-i12"))) &&
                (nth(1, ins) == 31) &&
                (nth(2, ins) == 31))) {
            xa_be_a64_tc_ovf_scan(r1, defs, ref_lbls, wr_cnt, bad_slot, has_ovf)
        } else if ((al_eq(op, sym("stp-off")) || al_eq(op, sym("ldp-off"))) &&
            (nth(3, ins) == 29) &&
            (nth(4, ins) < 0)) {
            let d0 = al_wrap((nth(4, ins) * 8));
            let bs1 = map_put(map_put(bad_slot, d0, true), al_wrap((d0 + 8)), true);
            xa_be_a64_tc_ovf_scan(r1, defs, ref_lbls, wr_cnt, bs1, has_ovf)
        } else if (al_eq(op, sym("stur-x")) && (nth(2, ins) == 29) && (nth(3, ins) < 0)) {
            let disp = nth(3, ins);
            if ((nth(1, ins) == 29) || (!((disp & 7) == 0))) {
                None
            } else {
                let prev = wr_cnt.get(disp);
                xa_be_a64_tc_ovf_scan(r1, defs, ref_lbls, map_put(wr_cnt, disp, (if prev.is_none() { 1 } else { al_wrap((prev + 1)) })), bad_slot, has_ovf)
            }
        } else if (al_eq(op, sym("ldur-x")) && (nth(2, ins) == 29) && (nth(3, ins) < 0)) {
            if ((nth(1, ins) == 29) || (!((nth(3, ins) & 7) == 0))) {
                None
            } else {
                xa_be_a64_tc_ovf_scan(r1, defs, ref_lbls, wr_cnt, bad_slot, has_ovf)
            }
        } else if (al_eq(op, sym("sub-i")) &&
            (nth(2, ins) == 29) &&
            (nth(3, ins) > 256) &&
            (nth(3, ins) <= 4095) &&
            ((nth(3, ins) & 7) == 0) &&
            (!(nth(1, ins) == 29)) &&
            pairp(r1)) {
            let areg = nth(1, ins);
            let disp = al_wrap((0 - nth(3, ins)));
            let nx = head(r1);
            let nop = head(nx);
            if (al_eq(nop, sym("str-x")) &&
                (areg == 17) &&
                (nth(2, nx) == 17) &&
                (nth(3, nx) == 0) &&
                (!(nth(1, nx) == 17)) &&
                (!(nth(1, nx) == 29)) &&
                (!(nth(1, nx) == 28))) {
                let prev = wr_cnt.get(disp);
                xa_be_a64_tc_ovf_scan(tail(r1), defs, ref_lbls, map_put(wr_cnt, disp, (if prev.is_none() { 1 } else { al_wrap((prev + 1)) })), bad_slot, has_ovf)
            } else if (al_eq(nop, sym("ldr-x")) &&
                (nth(2, nx) == areg) &&
                (nth(3, nx) == 0) &&
                ((areg == 17) || (areg == nth(1, nx))) &&
                (!(nth(1, nx) == 29)) &&
                (!(nth(1, nx) == 28))) {
                xa_be_a64_tc_ovf_scan(tail(r1), defs, ref_lbls, wr_cnt, bad_slot, has_ovf)
            } else {
                None
            }
        } else if al_truthy(&(xa_be_a64_rcs_uses_fp_sp_lr_p(ins))) {
            None
        } else {
            xa_be_a64_tc_ovf_scan(r1, defs, ref_lbls, wr_cnt, bad_slot, has_ovf)
        }
    }
}

/// Walk the straight-line entry dominator prefix to map single-write `[x29+disp]` overflow spill slots to `[x28+off]`.
// local
fn xa_be_a64_tc_ovf_find_slots(xs: Val, ref_lbls: Val, wr_cnt: Val, bad_slot: Val, reg_m: Val, slot_m: Val) -> Val {
    if xs.is_none() {
        slot_m
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (al_eq(op, sym("b")) ||
            al_eq(op, sym("b-far")) ||
            al_eq(op, sym("bl")) ||
            al_eq(op, sym("ret")) ||
            al_eq(op, sym("brk"))) {
            slot_m
        } else if (al_eq(op, sym("lbl")) && ref_lbls.contains_key(nth(1, ins))) {
            slot_m
        } else if (al_eq(op, sym("ldr-x")) && (nth(2, ins) == 28) && (nth(3, ins) >= 512)) {
            xa_be_a64_tc_ovf_find_slots(r1, ref_lbls, wr_cnt, bad_slot, map_put(reg_m, nth(1, ins), nth(3, ins)), slot_m)
        } else if (al_eq(op, sym("ldur-x")) && (nth(2, ins) == 29) && slot_m.contains_key(nth(3, ins))) {
            xa_be_a64_tc_ovf_find_slots(r1, ref_lbls, wr_cnt, bad_slot, map_put(reg_m, nth(1, ins), slot_m.get(nth(3, ins))), slot_m)
        } else if al_eq(op, sym("mov-rr")) {
            let dst = nth(1, ins);
            let src = nth(2, ins);
            let rm1 = if reg_m.contains_key(src) {
                map_put(reg_m, dst, reg_m.get(src))
            } else {
                map_del(reg_m, dst)
            };
            xa_be_a64_tc_ovf_find_slots(r1, ref_lbls, wr_cnt, bad_slot, rm1, slot_m)
        } else if (al_eq(op, sym("stur-x")) && (nth(2, ins) == 29) && (nth(3, ins) < 0)) {
            let disp = nth(3, ins);
            let src = nth(1, ins);
            let sm1 = if ((!bad_slot.contains_key(disp)) && (wr_cnt.get(disp) == 1) && reg_m.contains_key(src)) {
                map_put(slot_m, disp, reg_m.get(src))
            } else {
                slot_m
            };
            xa_be_a64_tc_ovf_find_slots(r1, ref_lbls, wr_cnt, bad_slot, reg_m, sm1)
        } else if (al_eq(op, sym("sub-i")) &&
            (nth(1, ins) == 17) &&
            (nth(2, ins) == 29) &&
            (nth(3, ins) > 256) &&
            pairp(r1) &&
            al_eq(head(head(r1)), sym("str-x")) &&
            (nth(2, head(r1)) == 17) &&
            (nth(3, head(r1)) == 0)) {
            let disp = al_wrap((0 - nth(3, ins)));
            let src = nth(1, head(r1));
            let sm1 = if ((!bad_slot.contains_key(disp)) && (wr_cnt.get(disp) == 1) && reg_m.contains_key(src)) {
                map_put(slot_m, disp, reg_m.get(src))
            } else {
                slot_m
            };
            xa_be_a64_tc_ovf_find_slots(tail(r1), ref_lbls, wr_cnt, bad_slot, map_del(reg_m, 17), sm1)
        } else {
            let ud = xa_be_a64_peep_live_ud(ins, 469766143, 469762049, None);
            let d = (ud >> 29);
            if (d == 0) {
                xa_be_a64_tc_ovf_find_slots(r1, ref_lbls, wr_cnt, bad_slot, reg_m, slot_m)
            } else {
                let rm1 = if (numberp(nth(1, ins)) &&
                        (nth(1, ins) >= 0) &&
                        (nth(1, ins) <= 30) &&
                        (d == al_wrap((1 << (nth(1, ins) & 63))))) {
                    map_del(reg_m, nth(1, ins))
                } else {
                    HashMap::new()
                };
                xa_be_a64_tc_ovf_find_slots(r1, ref_lbls, wr_cnt, bad_slot, rm1, slot_m)
            }
        }
    }
}

/// True when scratch `x16` is overwritten or dead before any read in `xs` (straight-line check).
// local
fn xa_be_a64_x16_dead_at_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (al_eq(op, sym("ret")) ||
            al_eq(op, sym("brk")) ||
            al_eq(op, sym("b")) ||
            al_eq(op, sym("b-far"))) {
            true
        } else if (al_eq(op, sym("ldr-x")) && (nth(1, ins) == 16) && (!(nth(2, ins) == 16))) {
            true
        } else if (al_eq(op, sym("str-x")) && (nth(1, ins) == 31) && (nth(2, ins) == 28)) {
            xa_be_a64_x16_dead_at_p(tail(xs))
        } else if (al_eq(op, sym("lbl")) ||
            al_eq(op, sym("bcond")) ||
            al_eq(op, sym("bcond-far")) ||
            al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbz-far")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("cbnz-far")) ||
            al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbz-far")) ||
            al_eq(op, sym("tbnz")) ||
            al_eq(op, sym("tbnz-far")) ||
            al_eq(op, sym("bl"))) {
            None
        } else {
            let ud = xa_be_a64_peep_live_ud(ins, 469766143, 469762049, None);
            let u = (ud & 536870911);
            let d = (ud >> 29);
            if (!((u & 65536) == 0)) {
                None
            } else if (!((d & 65536) == 0)) {
                true
            } else {
                xa_be_a64_x16_dead_at_p(tail(xs))
            }
        }
    }
}

/// Drop single-write `[x28+512..] -> [x29+disp]` entry copies and rewrite every `[x29+disp]` read directly to `ldr-x rd, [x28, #off]`.
// local
fn xa_be_a64_tc_ovf_rewrite(xs: Val, slot_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (al_eq(op, sym("ldr-x")) &&
            (nth(1, ins) == 16) &&
            (nth(2, ins) == 28) &&
            (nth(3, ins) >= 512) &&
            pairp(r1) &&
            al_truthy(&({
                let n1 = head(r1);
                (
                    al_eq(head(n1), sym("stur-x")) &&
                    ((nth(1, n1) == 16) && ((nth(2, n1) == 29) && slot_m.contains_key(nth(3, n1))))
                )
            })) &&
            al_truthy(&(xa_be_a64_x16_dead_at_p(tail(r1))))) {
            xa_be_a64_tc_ovf_rewrite(tail(r1), slot_m, acc)
        } else if (al_eq(op, sym("ldr-x")) &&
            (nth(1, ins) == 16) &&
            (nth(2, ins) == 28) &&
            (nth(3, ins) >= 512) &&
            pairp(r1) &&
            pairp(tail(r1)) &&
            al_truthy(&({
                let n1 = head(r1);
                let n2 = head(tail(r1));
                (
                    al_eq(head(n1), sym("sub-i")) &&
                    (
                        (nth(1, n1) == 17) &&
                        (
                            (nth(2, n1) == 29) &&
                            (
                                slot_m.contains_key(al_wrap((0 - nth(3, n1)))) &&
                                (
                                    al_eq(head(n2), sym("str-x")) &&
                                    ((nth(1, n2) == 16) && ((nth(2, n2) == 17) && (nth(3, n2) == 0)))
                                )
                            )
                        )
                    )
                )
            })) &&
            al_truthy(&(xa_be_a64_x16_dead_at_p(tail(tail(r1)))))) {
            xa_be_a64_tc_ovf_rewrite(tail(tail(r1)), slot_m, acc)
        } else if (al_eq(op, sym("stur-x")) && (nth(2, ins) == 29) && slot_m.contains_key(nth(3, ins))) {
            xa_be_a64_tc_ovf_rewrite(r1, slot_m, acc)
        } else if (al_eq(op, sym("sub-i")) &&
            (nth(1, ins) == 17) &&
            (nth(2, ins) == 29) &&
            slot_m.contains_key(al_wrap((0 - nth(3, ins)))) &&
            pairp(r1) &&
            al_eq(head(head(r1)), sym("str-x")) &&
            (nth(2, head(r1)) == 17) &&
            (nth(3, head(r1)) == 0)) {
            xa_be_a64_tc_ovf_rewrite(tail(r1), slot_m, acc)
        } else if (al_eq(op, sym("ldur-x")) && (nth(2, ins) == 29) && slot_m.contains_key(nth(3, ins))) {
            xa_be_a64_tc_ovf_rewrite(r1, slot_m, cons(vec![sym("ldr-x"), nth(1, ins), 28, slot_m.get(nth(3, ins))], acc))
        } else if (al_eq(op, sym("sub-i")) &&
            (nth(2, ins) == 29) &&
            slot_m.contains_key(al_wrap((0 - nth(3, ins)))) &&
            pairp(r1) &&
            al_eq(head(head(r1)), sym("ldr-x")) &&
            (nth(2, head(r1)) == nth(1, ins)) &&
            (nth(3, head(r1)) == 0)) {
            xa_be_a64_tc_ovf_rewrite(tail(r1), slot_m, cons(vec![sym("ldr-x"), nth(1, head(r1)), 28, slot_m.get(al_wrap((0 - nth(3, ins))))], acc))
        } else {
            xa_be_a64_tc_ovf_rewrite(r1, slot_m, cons(ins, acc))
        }
    }
}

/// Eliminate eager `[x28+512..] -> [x29-k]` prologue copies in acyclic call-free uncounted AArch64 leaves.
pub fn xa_be_a64_tc_ovf_leaf_fwd(ir: Val) -> Val {
    if ir.is_none() {
        ir
    } else {
        let sc = xa_be_a64_tc_ovf_scan(ir, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), None);
        if sc.is_none() {
            ir
        } else {
            let defs = nth(0, sc);
            let succs_m = xa_be_a64_tc_ovf_cfg_build(ir, None, defs, HashMap::new());
            if (!(al_truthy(&(xa_be_x64_tc_ovf_acyclic_p(map_keys(defs), HashMap::new(), succs_m))))) {
                ir
            } else {
                let slot_m = xa_be_a64_tc_ovf_find_slots(ir, nth(1, sc), nth(2, sc), nth(3, sc), HashMap::new(), HashMap::new());
                if (slot_m.len() == 0) {
                    ir
                } else {
                    xa_be_a64_tc_ovf_rewrite(ir, slot_m, None)
                }
            }
        }
    }
}

/// True when AArch64 IR `xs` has no `[x28+224]` loads or non-xzr stores, so `sv-nomv` stripping is 100% safe.
// local
fn xa_be_a64_sv_nomv_safe_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((al_eq(op, sym("ldr-x")) || al_eq(op, sym("ldur-x"))) &&
            (nth(2, ins) == 28) &&
            (nth(3, ins) == 224)) {
            None
        } else if ((al_eq(op, sym("ldp-off")) || al_eq(op, sym("stp-off"))) &&
            (nth(3, ins) == 28) &&
            ((nth(4, ins) == 27) || (nth(4, ins) == 28))) {
            None
        } else if ((al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x"))) &&
            (nth(2, ins) == 28) &&
            (nth(3, ins) == 224) &&
            (!(nth(1, ins) == 31))) {
            None
        } else {
            xa_be_a64_sv_nomv_safe_p(tail(xs))
        }
    }
}

/// Drop `(str-x 31 28 224)` clears from a verified `"sv-nomv"` AArch64 function.
// local
fn xa_be_a64_sv_nomv_drop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (head(xs) == vec![sym("str-x"), 31, 28, 224]) {
        xa_be_a64_sv_nomv_drop(tail(xs), acc)
    } else {
        xa_be_a64_sv_nomv_drop(tail(xs), cons(head(xs), acc))
    }
}

/// Fail-closed elision of `(str-x 31 28 224)` on AArch64 functions tagged `"sv-nomv"` or `"sv-nomv-a64"`.
pub fn xa_be_a64_strip_sv_nomv(ir: Val, air_fn: Val) -> Val {
    let attrs = xa_air_fn_attrs(air_fn);
    if (pairp(ir) &&
        (al_truthy(&(xa_air_v_has_attr_p(attrs, "sv-nomv"))) ||
            al_truthy(&(xa_air_v_has_attr_p(attrs, "sv-nomv-a64")))) &&
        al_truthy(&(xa_be_a64_sv_nomv_safe_p(ir)))) {
        xa_be_a64_sv_nomv_drop(ir, None)
    } else {
        ir
    }
}

/// True when `fn` omits return `mv_count = 0` clears (`raw-mv`, `sv-nomv`, or `sv-nomv-a64`), so it must not enter `sv-m`.
pub fn xa_air_fn_no_sv_clear_p(fn_: Val) -> Val {
    let attrs = xa_air_fn_attrs(fn_);
    al_or(
        xa_air_int_fn_raw_mv_p(fn_),
        || al_or(xa_air_v_has_attr_p(attrs, "sv-nomv"), || xa_air_v_has_attr_p(attrs, "sv-nomv-a64"))
    )
}

/// True when x86-64 IR `xs` has no `gs:[224]` reads/writes, `h.catch.enter`, or raw TC-base loads.
// local
fn xa_be_x64_sv_nomv_safe_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 70) && ((nth(2, ins) == 224) || (nth(2, ins) == 0))) {
            None
        } else if ((op == 71) && ((nth(1, ins) == 224) || (nth(1, ins) == 208))) {
            None
        } else {
            xa_be_x64_sv_nomv_safe_p(tail(xs))
        }
    }
}

/// Drop `(150 224 0)` clears from a verified `"sv-nomv"` x86-64 function.
// local
fn xa_be_x64_sv_nomv_drop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (head(xs) == vec![150, 224, 0]) {
        xa_be_x64_sv_nomv_drop(tail(xs), acc)
    } else {
        xa_be_x64_sv_nomv_drop(tail(xs), cons(head(xs), acc))
    }
}

/// Fail-closed elision of `(150 224 0)` on x86-64 functions tagged `"sv-nomv"`.
pub fn xa_be_x64_strip_sv_nomv(ir: Val, air_fn: Val) -> Val {
    if (pairp(ir) &&
        al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "sv-nomv"))) &&
        al_truthy(&(xa_be_x64_sv_nomv_safe_p(ir)))) {
        xa_be_x64_sv_nomv_drop(ir, None)
    } else {
        ir
    }
}

/// Mark every `'imm-sym` operand inside `ops` (recursing into `blk-ref`/`sw-arm`) as escaped in `bad-m`.
// local
fn xa_air_ipa_svnm_esc_ops(ops: Val, bad_m: Val) -> Val {
    if ops.is_none() {
        bad_m
    } else {
        let op = head(ops);
        let tag = (if pairp(op) { head(op) } else { None });
        if al_eq(tag, sym("imm-sym")) {
            xa_air_ipa_svnm_esc_ops(tail(ops), map_put(bad_m, (nth(1, op)).to_string(), true))
        } else if al_eq(tag, sym("blk-ref")) {
            xa_air_ipa_svnm_esc_ops(xa_append_fast(nth(2, op), tail(ops)), bad_m)
        } else if al_eq(tag, sym("sw-arm")) {
            xa_air_ipa_svnm_esc_ops(cons(nth(2, op), tail(ops)), bad_m)
        } else {
            xa_air_ipa_svnm_esc_ops(tail(ops), bad_m)
        }
    }
}

/// True when `blks[i..n)` contains zero `h.catch.enter` ops and only single-value `ret` / direct `tailcall` exits.
// local
fn xa_air_ipa_svnm_body_ok_p(blks: Val, i: i64, n: i64) -> Val {
    if (i >= n) {
        true
    } else {
        let blk = al_vec_ref(blks, i);
        let insts = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        if (!(al_truthy(&(xa_air_ipa_svnm_insts_ok_p(insts, 0, insts.len()))))) {
            None
        } else {
            let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
            if ((top == "tailcall.clo") || (top == "tailcall.rt") || (top == "h.catch-ret")) {
                None
            } else if ((top == "ret") && (xa_list_len(xa_air_term_args(tm)) > 1)) {
                None
            } else {
                xa_air_ipa_svnm_body_ok_p(blks, al_wrap((i + 1)), n)
            }
        }
    }
}

/// True when `insts[i..n)` contains no `h.catch.enter` instruction.
// local
fn xa_air_ipa_svnm_insts_ok_p(insts: Val, i: i64, n: i64) -> Val {
    if (i >= n) {
        true
    } else if ((xa_air_inst_op(al_vec_ref(insts, i))).to_string() == "h.catch.enter") {
        None
    } else {
        xa_air_ipa_svnm_insts_ok_p(insts, al_wrap((i + 1)), n)
    }
}

/// True when `fn` is a strictly module-private single-value candidate for `"sv-nomv"` elision.
// local
fn xa_air_ipa_svnm_cand_p(fn_: Val) -> Val {
    let attrs = xa_air_fn_attrs(fn_);
    let blks = xa_air_fn_blocks(fn_);
    if al_truthy(&(al_or(
            xa_air_v_has_attr_p(attrs, "mod-local"),
            || (!((xa_air_v_get_attr(attrs, "ipa-owner")).is_none()))
        ))) {
        if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "entry"))))) {
            if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "ffi-export"))))) {
                if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "no-tc"))))) {
                    if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "raw-mv"))))) {
                        if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "var-results"))))) {
                            if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "isr"))))) {
                                if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "noguard"))))) {
                                    if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "sv-nomv"))))) {
                                        if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "sv-nomv-a64"))))) {
                                            if (xa_list_len(xa_air_fn_rets(fn_)) <= 1) {
                                                xa_air_ipa_svnm_body_ok_p(blks, 0, blks.len())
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

/// Scan instructions of one block for direct calls, MV call sites, and non-callee symbol escapes.
// local
fn xa_air_ipa_svnm_scan_insts(insts: Val, i: i64, n: i64, cnm: Val, bad_m: Val, all_c: Val) -> Val {
    if (i >= n) {
        cons(bad_m, all_c)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let attrs = xa_air_inst_attrs(ins);
        if (((op == "call") || (op == "call.u")) &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            let tgt = xa_air_v_op_arg1(head(args)).to_string();
            let mv_p = if (xa_list_len(xa_air_inst_dsts(ins)) > 1) {
                true
            } else {
                al_or(xa_air_v_has_attr_p(attrs, "ret-guard"), || xa_air_v_has_attr_p(attrs, "abi"))
            };
            let bm1 = xa_air_ipa_svnm_esc_ops(tail(args), (if al_truthy(&(mv_p)) { map_put(bad_m, tgt, true) } else { bad_m }));
            let ac1 = map_put(all_c, tgt, cons(cnm, all_c.get(tgt)));
            xa_air_ipa_svnm_scan_insts(insts, al_wrap((i + 1)), n, cnm, bm1, ac1)
        } else {
            xa_air_ipa_svnm_scan_insts(insts, al_wrap((i + 1)), n, cnm, xa_air_ipa_svnm_esc_ops(args, bad_m), all_c)
        }
    }
}

/// Scan all blocks of `caller` recording escapes/MV sites in `bad-m`, all callers in `all-c`, and tail-callers in `tc-c`.
// local
fn xa_air_ipa_svnm_scan_blks(blks: Val, i: i64, n: i64, cnm: Val, bad_m: Val, all_c: Val, tc_c: Val) -> Val {
    if (i >= n) {
        vec![bad_m, all_c, tc_c]
    } else {
        let blk = al_vec_ref(blks, i);
        let insts = xa_air_blk_insts(blk);
        let ir = xa_air_ipa_svnm_scan_insts(insts, 0, insts.len(), cnm, bad_m, all_c);
        let bm1 = head(ir);
        let ac1 = tail(ir);
        let tm = xa_air_blk_term(blk);
        if tm.is_none() {
            xa_air_ipa_svnm_scan_blks(blks, al_wrap((i + 1)), n, cnm, bm1, ac1, tc_c)
        } else {
            let top = xa_air_term_op(tm).to_string();
            let targs = xa_air_term_args(tm);
            let tattrs = xa_air_term_attrs(tm);
            if (((top == "tailcall") || (top == "tailcall.u")) &&
                pairp(targs) &&
                al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))) {
                let tgt = xa_air_v_op_arg1(head(targs)).to_string();
                let bad_tc = al_or(xa_air_v_has_attr_p(tattrs, "ret-guard"), || xa_air_v_has_attr_p(tattrs, "abi"));
                let bm2 = xa_air_ipa_svnm_esc_ops(tail(targs), (if al_truthy(&(bad_tc)) { map_put(bm1, tgt, true) } else { bm1 }));
                let ac2 = map_put(ac1, tgt, cons(cnm, ac1.get(tgt)));
                let tc2 = map_put(tc_c, tgt, cons(cnm, tc_c.get(tgt)));
                xa_air_ipa_svnm_scan_blks(blks, al_wrap((i + 1)), n, cnm, bm2, ac2, tc2)
            } else {
                xa_air_ipa_svnm_scan_blks(blks, al_wrap((i + 1)), n, cnm, xa_air_ipa_svnm_esc_ops(targs, bm1), ac1, tc_c)
            }
        }
    }
}

/// Scan all module functions to collect `(bad-m all-c tc-c)` for `"sv-nomv"` analysis.
// local
fn xa_air_ipa_svnm_scan_fns(fns: Val, bad_m: Val, all_c: Val, tc_c: Val) -> Val {
    if fns.is_none() {
        vec![bad_m, all_c, tc_c]
    } else {
        let fn_ = head(fns);
        let blks = xa_air_fn_blocks(fn_);
        let r = xa_air_ipa_svnm_scan_blks(blks, 0, blks.len(), xa_air_fn_name(fn_), bad_m, all_c, tc_c);
        xa_air_ipa_svnm_scan_fns(tail(fns), nth(0, r), nth(1, r), nth(2, r))
    }
}

/// True when every caller name in `cs` is present in `ok-m`.
// local
fn xa_air_ipa_svnm_all_in_p(cs: Val, ok_m: Val) -> Val {
    if cs.is_none() {
        true
    } else if (!ok_m.contains_key(head(cs))) {
        None
    } else {
        xa_air_ipa_svnm_all_in_p(tail(cs), ok_m)
    }
}

/// One greatest-fixpoint pruning sweep over candidate names `ks` (`x64-p` enforces caller closure for non-IPA fns).
// local
fn xa_air_ipa_svnm_prune_pass(ks: Val, ok_m: Val, ipa_m: Val, all_c: Val, tc_c: Val, x64_p: Val, keep: Val, chg: Val) -> Val {
    if ks.is_none() {
        vec![ok_m, keep, chg]
    } else {
        let nm = head(ks);
        if (al_truthy(&(xa_air_ipa_svnm_all_in_p(tc_c.get(nm), ok_m))) &&
            ((!al_truthy(&(x64_p))) ||
                ipa_m.contains_key(nm) ||
                al_truthy(&(xa_air_ipa_svnm_all_in_p(all_c.get(nm), ok_m))))) {
            xa_air_ipa_svnm_prune_pass(tail(ks), ok_m, ipa_m, all_c, tc_c, x64_p, cons(nm, keep), chg)
        } else {
            xa_air_ipa_svnm_prune_pass(tail(ks), map_del(ok_m, nm), ipa_m, all_c, tc_c, x64_p, keep, true)
        }
    }
}

/// Iterate greatest-fixpoint pruning until `ok-m` stabilizes.
// local
fn xa_air_ipa_svnm_fixpoint(ks: Val, ok_m: Val, ipa_m: Val, all_c: Val, tc_c: Val, x64_p: Val) -> Val {
    let r = xa_air_ipa_svnm_prune_pass(ks, ok_m, ipa_m, all_c, tc_c, x64_p, None, None);
    if al_truthy(&(nth(2, r))) {
        xa_air_ipa_svnm_fixpoint(nth(1, r), nth(0, r), ipa_m, all_c, tc_c, x64_p)
    } else {
        nth(0, r)
    }
}

/// Seed initial `(ok-m ipa-m ks)` from candidate functions not in `bad-m`.
// local
fn xa_air_ipa_svnm_seed(fns: Val, bad_m: Val, ok_m: Val, ipa_m: Val, ks: Val) -> Val {
    if fns.is_none() {
        vec![ok_m, ipa_m, ks]
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        if ((!bad_m.contains_key(nm)) && al_truthy(&(xa_air_ipa_svnm_cand_p(fn_)))) {
            let is_ipa = (!((xa_air_v_get_attr(xa_air_fn_attrs(fn_), "ipa-owner")).is_none()));
            xa_air_ipa_svnm_seed(tail(fns), bad_m, map_put(ok_m, nm, true), (if al_truthy(&(is_ipa)) { map_put(ipa_m, nm, true) } else { ipa_m }), cons(nm, ks))
        } else {
            xa_air_ipa_svnm_seed(tail(fns), bad_m, ok_m, ipa_m, ks)
        }
    }
}

/// Attach `"sv-nomv"` (both backends) or `"sv-nomv-a64"` (AArch64 only) to functions surviving in `ok-m` / `a64-m`.
// local
fn xa_air_ipa_svnm_apply(fns: Val, ok_m: Val, a64_m: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        let tag = (if ok_m.contains_key(nm) { "sv-nomv" } else { (if a64_m.contains_key(nm) { "sv-nomv-a64" } else { None }) });
        if (!tag.is_none()) {
            xa_air_ipa_svnm_apply(tail(fns), ok_m, a64_m, cons(
                xa_air_mk_fn(
                    nm,
                    xa_air_fn_params(fn_),
                    xa_air_fn_rets(fn_),
                    xa_air_fn_effects(fn_),
                    xa_air_fn_caps(fn_),
                    xa_air_fn_blocks(fn_),
                    xa_air_fn_valtbl(fn_),
                    xa_air_fn_valord(fn_),
                    xa_air_fn_blkidx(fn_),
                    cons(tag, xa_air_fn_attrs(fn_))
                ),
                acc
            ))
        } else {
            xa_air_ipa_svnm_apply(tail(fns), ok_m, a64_m, cons(fn_, acc))
        }
    }
}

/// Whole-program conservative `"sv-nomv"` tagging: marks module-private non-escaping single-value functions
/// provably never observed by any multi-value call site so backends may elide return `mv_count = 0` clears.
pub fn xa_air_ipa_mark_sv_nomv(funcs: Val) -> Val {
    let sc = xa_air_ipa_svnm_scan_fns(funcs, HashMap::new(), HashMap::new(), HashMap::new());
    let sd = xa_air_ipa_svnm_seed(funcs, nth(0, sc), HashMap::new(), HashMap::new(), None);
    if (nth(2, sd)).is_none() {
        funcs
    } else {
        let a64_m = xa_air_ipa_svnm_fixpoint(nth(2, sd), nth(0, sd), nth(1, sd), nth(1, sc), nth(2, sc), None);
        let ok0 = xa_air_ipa_svnm_fixpoint(nth(2, sd), nth(0, sd), nth(1, sd), nth(1, sc), nth(2, sc), true);
        let ok_m = xa_air_ipa_svnm_x64_clean(funcs, a64_m, ok0);
        if ((ok_m.len() == 0) && (a64_m.len() == 0)) {
            funcs
        } else {
            xa_air_ipa_svnm_apply(funcs, ok_m, a64_m, None)
        }
    }
}

/// Post-liveness AArch64 callee-saved GPR remapper (`x19..x25` in uncounted frames, `x23..x25` raw saves in counted frames):
/// remaps non-interfering callee-saved GPRs into free caller-saved `x9..x15`/`x8..x0`, drops their saves/restores,
/// and recovers a 100% frameless leaf when all callee saves, calls, and frame accesses are eliminated.
/// When `raw-mv-p` is true, keeps `x1..x7` interfering with `(ret)` even after `(str-x 31 28 224)`.
pub fn xa_be_a64_remap_callee_saved_ex(ir0: Val, fr: Val, clo_self_vids: Val, has_fp_get_p: Val, call_use_m: Val, raw_mv_p: Val) -> Val {
    if (ir0.is_none() ||
        al_truthy(&(xa_be_a64_fr_frameless_p(fr))) ||
        (!xa_be_a64_fr_prof_fid(fr).is_none()) ||
        al_truthy(&(xa_be_a64_fr_has_simd(fr))) ||
        (xa_be_a64_fr_alloca_base(fr) < 0) ||
        al_truthy(&(has_fp_get_p))) {
        ir0
    } else {
        let counted_p = xa_be_a64_fr_counted_p(fr);
        let ir = (if al_truthy(&(counted_p)) { ir0 } else { xa_be_a64_tc_ovf_leaf_fwd(ir0) });
        let cands = if al_truthy(&(counted_p)) {
            xa_be_a64_fr_saved_rawsave(fr)
        } else {
            xa_append_fast(xa_be_a64_fr_saved_raw_offs(fr), xa_be_a64_fr_saved_rawsave(fr))
        };
        if cands.is_none() {
            if ((!al_truthy(&(counted_p))) &&
                xa_be_a64_fr_saved_fpsave(fr).is_none() &&
                al_truthy(&(xa_be_a64_rcs_can_strip_frame_p(ir, None)))) {
                xa_be_a64_rcs_strip_frame(ir, None, None)
            } else {
                ir
            }
        } else {
            let sb = xa_be_a64_rcs_build_saved(cands, None, HashMap::new(), 0);
            let cs_list = nth(0, sb);
            let cs_off_m = nth(1, sb);
            let cs_mask = nth(2, sb);
            if cs_list.is_none() {
                ir
            } else {
                let chk = xa_be_a64_rcs_check(ir, cs_off_m, None);
                if (!al_truthy(&(head(chk)))) {
                    ir
                } else {
                    let has_call = tail(chk);
                    let ir_m = xa_be_a64_rcs_mask_sr(ir, cs_off_m, None);
                    let sp = xa_be_a64_rcs_split_blks_ex(ir_m, 0, None, None, None, 0, 0, cs_mask, call_use_m, raw_mv_p, HashMap::new(), None);
                    let rev_blks = head(sp);
                    let lbl_m = tail(sp);
                    if rev_blks.is_none() {
                        ir
                    } else {
                        let lin_m = xa_be_a64_rcs_live_solve(rev_blks, lbl_m, HashMap::new(), cs_mask, call_use_m, 12);
                        if lin_m.is_none() {
                            ir
                        } else {
                            let entry_in0 = lin_m.get(0);
                            let entry_in = ((if entry_in0.is_none() { 0 } else { entry_in0 }) | (if pairp(clo_self_vids) { 512 } else { 0 }));
                            let init_i = xa_be_a64_rcs_ban_entry_live(cs_list, entry_in, HashMap::new());
                            let i0 = xa_be_a64_rcs_interf_blks(rev_blks, lbl_m, lin_m, cs_list, cs_mask, call_use_m, init_i);
                            let asgn = xa_be_a64_rcs_assign(cs_list, i0, (if pairp(clo_self_vids) { 512 } else { 0 }), HashMap::new(), HashMap::new());
                            let remap_m = head(asgn);
                            let drop_off_m = tail(asgn);
                            if (remap_m.len() == 0) {
                                ir
                            } else {
                                let ir_rw = xa_be_a64_rcs_rewrite(ir, remap_m, drop_off_m, None);
                                if ((!al_truthy(&(counted_p))) &&
                                    xa_be_a64_fr_saved_fpsave(fr).is_none() &&
                                    (!al_truthy(&(has_call))) &&
                                    (drop_off_m.len() == xa_list_len(cs_list)) &&
                                    al_truthy(&(xa_be_a64_rcs_can_strip_frame_p(ir_rw, None)))) {
                                    xa_be_a64_rcs_strip_frame(ir_rw, None, None)
                                } else {
                                    ir_rw
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Legacy wrapper for `xa-be-a64-remap-callee-saved-ex` (`raw-mv-p = nil`).
pub fn xa_be_a64_remap_callee_saved(ir: Val, fr: Val, clo_self_vids: Val, has_fp_get_p: Val, call_use_m: Val) -> Val {
    xa_be_a64_remap_callee_saved_ex(ir, fr, clo_self_vids, has_fp_get_p, call_use_m, None)
}

/// Recognize a v31 pair store used only immediately after the canonical prologue's nil broadcast.
pub fn xa_be_a64_sw_nil_quad_p(ins: Val) -> Val {
    (
        al_eq(head(ins), sym("stp-q-off")) &&
        ((nth(1, ins) == 31) && ((nth(2, ins) == 31) && ((nth(3, ins) == 29) && (nth(4, ins) < 0))))
    )
}

/// Verify a contiguous `(movk 16 ...)` tail terminates in a prologue `[x29, #-off]` store of `x16`.
/// Verify that a prologue `movz`/`movk x16` (or `movz x17, #7`) feeds an immediate frame store or vector nil broadcast.
pub fn xa_be_a64_sw_x16_pro_store_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let nx = head(xs);
        let nop = head(nx);
        if (al_eq(nop, sym("movk")) && (nth(1, nx) == 16)) {
            xa_be_a64_sw_x16_pro_store_p(tail(xs))
        } else if (al_eq(nop, sym("movz")) && (nth(1, nx) == 17) && (nth(2, nx) == 7) && (nth(3, nx) == 0)) {
            xa_be_a64_sw_x16_pro_store_p(tail(xs))
        } else if (al_eq(nop, sym("stur-x")) &&
            ((nth(1, nx) == 16) || (nth(1, nx) == 17)) &&
            (nth(2, nx) == 29) &&
            (nth(3, nx) < 0)) {
            true
        } else if (al_eq(nop, sym("stp-off")) &&
            (nth(3, nx) == 29) &&
            (nth(4, nx) < 0) &&
            ((nth(1, nx) == 16) || (nth(2, nx) == 16) || (nth(1, nx) == 17) || (nth(2, nx) == 17))) {
            true
        } else if (((nx == vec![sym("v-dup-gpr"), sym("d2"), 31, 16]) ||
                (nx == vec![sym("v-dup-gpr"), sym("d2"), 31, 17])) &&
            pairp(tail(xs)) &&
            al_truthy(&(xa_be_a64_sw_nil_quad_p(nth(1, xs))))) {
            true
        } else {
            None
        }
    }
}

/// Absorb a contiguous run of vector nil stores into the same prologue as its broadcast.
pub fn xa_be_a64_sw_take_nil_quads(xs: Val, acc: Val) -> Val {
    if (pairp(xs) && al_truthy(&(xa_be_a64_sw_nil_quad_p(head(xs))))) {
        xa_be_a64_sw_take_nil_quads(tail(xs), cons(head(xs), acc))
    } else {
        cons(acc, xs)
    }
}

/// Split a framed AArch64 function into `(list pre-pro pro rest spill-m)` for early-exit prologue shrink-wrapping,
/// absorbing canonical `stp/mov x29, sp/sub sp/header/callee saves/nil inits` and up to 4 initial entry-param spills.
pub fn xa_be_a64_sw_split_pro(xs: Val, phase: Val, pre_acc: Val, pro_acc: Val, seen_hdr: Val, pro_has_16: Val, nsp: Val, spill_m: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        match phase {
            0 => {
                if (al_eq(op, sym("lbl")) ||
                    (ins == vec![sym("ldr-x"), 16, 28, 504]) ||
                    (ins == vec![sym("cmp-sp"), 31, 16]) ||
                    (ins == vec![sym("bcond"), "ls", "rt_sb_stack_err"])) {
                    xa_be_a64_sw_split_pro(tail(xs), 0, cons(ins, pre_acc), pro_acc, seen_hdr, None, nsp, spill_m)
                } else if (ins == vec![sym("stp-pre"), 29, 30, 31, -2]) {
                    xa_be_a64_sw_split_pro(tail(xs), 1, pre_acc, cons(ins, pro_acc), seen_hdr, None, nsp, spill_m)
                } else {
                    None
                }
            }
            1 => {
                if (ins == vec![sym("mov-rr"), 29, 31]) {
                    xa_be_a64_sw_split_pro(tail(xs), 2, pre_acc, cons(ins, pro_acc), seen_hdr, None, nsp, spill_m)
                } else {
                    None
                }
            }
            2 => {
                if (al_eq(op, sym("sub-i")) && (nth(1, ins) == 31) && (nth(2, ins) == 31)) {
                    xa_be_a64_sw_split_pro(tail(xs), 3, pre_acc, cons(ins, pro_acc), seen_hdr, None, nsp, spill_m)
                } else if (al_eq(op, sym("sub-i12")) && (nth(1, ins) == 31) && (nth(2, ins) == 31)) {
                    let r1 = tail(xs);
                    if (pairp(r1) &&
                        al_eq(head(head(r1)), sym("sub-i")) &&
                        (nth(1, head(r1)) == 31) &&
                        (nth(2, head(r1)) == 31)) {
                        xa_be_a64_sw_split_pro(tail(r1), 3, pre_acc, cons(head(r1), cons(ins, pro_acc)), seen_hdr, None, nsp, spill_m)
                    } else {
                        xa_be_a64_sw_split_pro(r1, 3, pre_acc, cons(ins, pro_acc), seen_hdr, None, nsp, spill_m)
                    }
                } else if (al_eq(op, sym("movz")) &&
                    (nth(1, ins) == 16) &&
                    pairp(tail(xs)) &&
                    (head(tail(xs)) == vec![sym("sub-ext"), 31, 31, 16])) {
                    xa_be_a64_sw_split_pro(tail(tail(xs)), 3, pre_acc, cons(head(tail(xs)), cons(ins, pro_acc)), seen_hdr, true, nsp, spill_m)
                } else {
                    xa_be_a64_sw_split_pro(xs, 3, pre_acc, pro_acc, seen_hdr, None, nsp, spill_m)
                }
            }
            3 => {
                if (al_eq(op, sym("stur-x")) &&
                    (nth(2, ins) == 29) &&
                    (nth(3, ins) < 0) &&
                    al_truthy(&({
                        let r = nth(1, ins);
                        if (r == 31) {
                            true
                        } else {
                            al_or(
                                (if al_truthy(&(pro_has_16)) { ((r == 16) || (r == 17)) } else { None }),
                                || ((r >= 19) && (r <= 25))
                            )
                        }
                    }))) {
                    xa_be_a64_sw_split_pro(tail(xs), 3, pre_acc, cons(ins, pro_acc), (if al_truthy(&(seen_hdr)) { seen_hdr } else { (nth(3, ins) == -8) }), pro_has_16, nsp, spill_m)
                } else if (al_eq(op, sym("stp-off")) &&
                    (nth(3, ins) == 29) &&
                    (nth(4, ins) < 0) &&
                    al_truthy(&({
                        let r1 = nth(1, ins);
                        let r2 = nth(2, ins);
                        if al_truthy(&(if (r1 == 31) {
                                true
                            } else {
                                al_or(
                                    (if al_truthy(&(pro_has_16)) { ((r1 == 16) || (r1 == 17)) } else { None }),
                                    || ((r1 >= 19) && (r1 <= 25))
                                )
                            })) {
                            if (r2 == 31) {
                                true
                            } else {
                                al_or(
                                    (if al_truthy(&(pro_has_16)) { ((r2 == 16) || (r2 == 17)) } else { None }),
                                    || ((r2 >= 19) && (r2 <= 25))
                                )
                            }
                        } else {
                            None
                        }
                    }))) {
                    xa_be_a64_sw_split_pro(tail(xs), 3, pre_acc, cons(ins, pro_acc), (if al_truthy(&(seen_hdr)) { seen_hdr } else { (nth(4, ins) == -2) }), pro_has_16, nsp, spill_m)
                } else if (al_eq(op, sym("stur-d")) &&
                    (nth(2, ins) == 29) &&
                    (nth(3, ins) < 0) &&
                    (nth(1, ins) >= 8) &&
                    (nth(1, ins) <= 15)) {
                    xa_be_a64_sw_split_pro(tail(xs), 3, pre_acc, cons(ins, pro_acc), seen_hdr, pro_has_16, nsp, spill_m)
                } else if (al_eq(op, sym("stp-d-off")) &&
                    (nth(3, ins) == 29) &&
                    (nth(4, ins) < 0) &&
                    (nth(1, ins) >= 8) &&
                    (nth(1, ins) <= 15) &&
                    (nth(2, ins) >= 8) &&
                    (nth(2, ins) <= 15)) {
                    xa_be_a64_sw_split_pro(tail(xs), 3, pre_acc, cons(ins, pro_acc), seen_hdr, pro_has_16, nsp, spill_m)
                } else if (al_truthy(&(seen_hdr)) &&
                    al_truthy(&(pro_has_16)) &&
                    ((ins == vec![sym("v-dup-gpr"), sym("d2"), 31, 16]) ||
                        (ins == vec![sym("v-dup-gpr"), sym("d2"), 31, 17])) &&
                    pairp(tail(xs)) &&
                    al_truthy(&(xa_be_a64_sw_nil_quad_p(nth(1, xs))))) {
                    let run = xa_be_a64_sw_take_nil_quads(tail(xs), cons(ins, pro_acc));
                    xa_be_a64_sw_split_pro(tail(run), 3, pre_acc, head(run), seen_hdr, pro_has_16, nsp, spill_m)
                } else if ((((nth(1, ins) == 16) &&
                            (al_eq(op, sym("movz")) ||
                                (al_eq(op, sym("movk")) &&
                                    pairp(pro_acc) &&
                                    (al_eq(head(head(pro_acc)), sym("movz")) || al_eq(head(head(pro_acc)), sym("movk"))) &&
                                    (nth(1, head(pro_acc)) == 16)))) ||
                        ((!al_truthy(&(seen_hdr))) &&
                            al_truthy(&(pro_has_16)) &&
                            al_eq(op, sym("movz")) &&
                            (nth(1, ins) == 17) &&
                            (nth(2, ins) == 7) &&
                            (nth(3, ins) == 0))) &&
                    al_truthy(&(xa_be_a64_sw_x16_pro_store_p(tail(xs))))) {
                    xa_be_a64_sw_split_pro(tail(xs), 3, pre_acc, cons(ins, pro_acc), seen_hdr, true, nsp, spill_m)
                } else if al_truthy(&(seen_hdr)) {
                    xa_be_a64_sw_split_pro(xs, 4, pre_acc, pro_acc, seen_hdr, pro_has_16, nsp, spill_m)
                } else {
                    None
                }
            }
            4 => {
                if ((nsp < 4) &&
                    al_eq(op, sym("stur-x")) &&
                    (nth(2, ins) == 29) &&
                    (nth(3, ins) < -8) &&
                    (nth(1, ins) >= 0) &&
                    (nth(1, ins) <= 8)) {
                    xa_be_a64_sw_split_pro(tail(xs), 4, pre_acc, cons(ins, pro_acc), seen_hdr, pro_has_16, al_wrap((nsp + 1)), (spill_m | al_wrap((1 << (nth(1, ins) & 63)))))
                } else {
                    vec![reverse(pre_acc), reverse(pro_acc), xs, spill_m]
                }
            }
            _ => {
                None
            }
        }
    }
}

/// Return `(cons rmask wmask)` for a pure GPR/load/cmp instruction safe to hoist before prologue or run in an exit stub,
/// else nil (rejecting calls, stores, branches, labels, FP ops, and any `x29`/`x30`/`sp` use).
pub fn xa_be_a64_sw_pure_info(ins: Val) -> Val {
    if al_truthy(&(xa_be_a64_rcs_uses_fp_sp_lr_p(ins))) {
        None
    } else {
        let op = head(ins);
        let __xar_case_k = op;
        if __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("cset") || __xar_case_k == sym("adr-ldr-x") {
            cons(0, xa_be_a64_peep_gbit(nth(1, ins)))
        } else if __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") {
            if al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(2, ins)))) {
                None
            } else {
                cons(0, xa_be_a64_peep_gbit(nth(1, ins)))
            }
        } else if __xar_case_k == sym("movk") {
            let b = xa_be_a64_peep_gbit(nth(1, ins));
            cons(b, b)
        } else if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") {
            cons(xa_be_a64_peep_gbit(nth(2, ins)), xa_be_a64_peep_gbit(nth(1, ins)))
        } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") {
            cons(
                (xa_be_a64_peep_gbit(nth(2, ins)) | xa_be_a64_peep_gbit(nth(3, ins))),
                xa_be_a64_peep_gbit(nth(1, ins))
            )
        } else if __xar_case_k == sym("madd") || __xar_case_k == sym("msub") {
            cons(
                (xa_be_a64_peep_gbit(nth(2, ins)) | (xa_be_a64_peep_gbit(nth(3, ins)) | xa_be_a64_peep_gbit(nth(4, ins)))),
                xa_be_a64_peep_gbit(nth(1, ins))
            )
        } else if __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("ccmp-i") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") {
            cons(xa_be_a64_peep_gbit(nth(1, ins)), 0)
        } else if __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") {
            cons((xa_be_a64_peep_gbit(nth(1, ins)) | xa_be_a64_peep_gbit(nth(2, ins))), 0)
        } else if __xar_case_k == sym("ldp-off") {
            cons(
                xa_be_a64_peep_gbit(nth(3, ins)),
                (xa_be_a64_peep_gbit(nth(1, ins)) | xa_be_a64_peep_gbit(nth(2, ins)))
            )
        } else {
            None
        }
    }
}

/// Return true for integer local labels or in-function jump-table target labels (`xjtb_*`).
pub fn xa_be_a64_sw_in_fn_lbl_p(l: Val) -> Val {
    al_or(
        xa_be_a64_peep_local_lbl_p(l),
        || (
            stringp(l) &&
            (
                (l.len() >= 5) &&
                ((&l[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xjtb_")
            )
        )
    )
}

/// Extract `(list op read-reg tgt)` for an in-function conditional branch (`bcond`/`cbz`/`cbnz`/`tbz`/`tbnz`), else nil.
pub fn xa_be_a64_sw_br_info(ins: Val) -> Val {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("bcond") {
        let t1 = nth(2, ins);
        if al_truthy(&(xa_be_a64_sw_in_fn_lbl_p(t1))) {
            vec![op, -1, t1]
        } else {
            None
        }
    } else if __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") {
        let r = nth(1, ins);
        let t1 = nth(2, ins);
        if ((r >= 0) && (r < 29) && al_truthy(&(xa_be_a64_sw_in_fn_lbl_p(t1)))) {
            vec![op, r, t1]
        } else {
            None
        }
    } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
        let r = nth(1, ins);
        let t1 = nth(3, ins);
        if ((r >= 0) && (r < 29) && al_truthy(&(xa_be_a64_sw_in_fn_lbl_p(t1)))) {
            vec![op, r, t1]
        } else {
            None
        }
    } else {
        None
    }
}

/// Map source GPR `r` through active shrink-wrap rename map `ren-m`, falling back to `cs-copy-m`, else unchanged.
pub fn xa_be_a64_sw_map_src(r: Val, cs_copy_m: Val, ren_m: Val) -> Val {
    if ((!ren_m.is_none()) && ren_m.contains_key(r)) {
        ren_m.get(r)
    } else if ((!cs_copy_m.is_none()) && cs_copy_m.contains_key(r)) {
        cs_copy_m.get(r)
    } else {
        r
    }
}

/// Substitute source GPRs in a pure or conditional-branch instruction via `(cs-copy-m, ren-m)` and optionally override
/// its destination GPR with `dst-ov` (`>= 0`). Returns `'drop` for a no-op `mov-rr d d`.
pub fn xa_be_a64_sw_subst_r6(ins: Val, cs_copy_m: Val, ren_m: Val, dst_ov: Val) -> Val {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("cset") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") {
        if (dst_ov >= 0) {
            cons(op, cons(dst_ov, tail(tail(ins))))
        } else {
            ins
        }
    } else if __xar_case_k == sym("mov-rr") {
        let d = (if (dst_ov >= 0) { dst_ov } else { nth(1, ins) });
        let s = xa_be_a64_sw_map_src(nth(2, ins), cs_copy_m, ren_m);
        if (d == s) {
            sym("drop")
        } else {
            vec![sym("mov-rr"), d, s]
        }
    } else if __xar_case_k == sym("mvn-r") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") {
        cons(
            op,
            cons(
                (if (dst_ov >= 0) { dst_ov } else { nth(1, ins) }),
                cons(xa_be_a64_sw_map_src(nth(2, ins), cs_copy_m, ren_m), tail(tail(tail(ins))))
            )
        )
    } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") {
        cons(
            op,
            cons(
                (if (dst_ov >= 0) { dst_ov } else { nth(1, ins) }),
                cons(
                    xa_be_a64_sw_map_src(nth(2, ins), cs_copy_m, ren_m),
                    cons(xa_be_a64_sw_map_src(nth(3, ins), cs_copy_m, ren_m), tail(tail(tail(tail(ins)))))
                )
            )
        )
    } else if __xar_case_k == sym("madd") || __xar_case_k == sym("msub") {
        vec![
            op,
            (if (dst_ov >= 0) { dst_ov } else { nth(1, ins) }),
            xa_be_a64_sw_map_src(nth(2, ins), cs_copy_m, ren_m),
            xa_be_a64_sw_map_src(nth(3, ins), cs_copy_m, ren_m),
            xa_be_a64_sw_map_src(nth(4, ins), cs_copy_m, ren_m)
        ]
    } else if __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("ccmp-i") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
        cons(op, cons(xa_be_a64_sw_map_src(nth(1, ins), cs_copy_m, ren_m), tail(tail(ins))))
    } else if __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") {
        cons(
            op,
            cons(
                xa_be_a64_sw_map_src(nth(1, ins), cs_copy_m, ren_m),
                cons(xa_be_a64_sw_map_src(nth(2, ins), cs_copy_m, ren_m), tail(tail(tail(ins))))
            )
        )
    } else if __xar_case_k == sym("ldp-off") {
        vec![
            sym("ldp-off"),
            nth(1, ins),
            nth(2, ins),
            xa_be_a64_sw_map_src(nth(3, ins), cs_copy_m, ren_m),
            nth(4, ins)
        ]
    } else {
        ins
    }
}

/// Check that every bit set in `rmask` within `x19..x25` (`66584576`) has a mapping in `cs-copy-m` or `ren-m`.
pub fn xa_be_a64_sw_cs_reads_ok_r6(rmask: Val, cs_copy_m: Val, ren_m: Val, r: Val) -> Val {
    if (r > 25) {
        true
    } else if ((!((rmask & al_wrap((1 << (r & 63)))) == 0)) &&
        (!cs_copy_m.contains_key(r)) &&
        (ren_m.is_none() || (!ren_m.contains_key(r)))) {
        None
    } else {
        xa_be_a64_sw_cs_reads_ok_r6(rmask, cs_copy_m, ren_m, al_wrap((r + 1)))
    }
}

/// Check that every bit set in `rmask` within `x19..x25` (`66584576`) has a sunk copy in `cs-copy-m`.
pub fn xa_be_a64_sw_cs_reads_ok_p(rmask: Val, cs_copy_m: Val, r: Val) -> Val {
    xa_be_a64_sw_cs_reads_ok_r6(rmask, cs_copy_m, None, r)
}

/// Pick the first free guaranteed-dead entry scratch GPR from `pool` (`10..15, 8`) not set in `used-m`.
pub fn xa_be_a64_sw_pick_ren(pool: Val, used_m: Val) -> Val {
    if pool.is_none() {
        -1
    } else if ((used_m & al_wrap((1 << (head(pool) & 63)))) == 0) {
        head(pool)
    } else {
        xa_be_a64_sw_pick_ren(tail(pool), used_m)
    }
}

/// Build `(mov-rr orig-d temp-r)` restore moves for every renamed entry in `ren-m` (for framed transitions after `sunk-movs`).
pub fn xa_be_a64_sw_ren_restores(ks: Val, ren_m: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        let d = head(ks);
        xa_be_a64_sw_ren_restores(tail(ks), ren_m, cons(vec![sym("mov-rr"), d, ren_m.get(d)], acc))
    }
}

/// Normalize a shrink-wrap `def1617` state (`nil` -> 0, `t` -> 1, or 2-bit mask `0..3`: bit 0 = `x16`, bit 1 = `x17`).
// local
fn xa_be_a64_sw_d1617(d: Val) -> Val {
    if numberp(d) {
        d
    } else if d.is_none() {
        0
    } else {
        1
    }
}

/// Check whether an instruction with read mask `rm` reads `x16` or `x17` before it has been defined in `d1617`.
// local
fn xa_be_a64_sw_raw1617_p(rm: Val, d1617: Val) -> Val {
    let dm = xa_be_a64_sw_d1617(d1617);
    ((((dm & 1) == 0) && (!((rm & 65536) == 0))) || (((dm & 2) == 0) && (!((rm & 131072) == 0))))
}

/// Check whether branch read register `rr` reads `x16` or `x17` before it has been defined in `d1617`.
// local
fn xa_be_a64_sw_br_raw1617_p(rr: Val, d1617: Val) -> Val {
    let dm = xa_be_a64_sw_d1617(d1617);
    ((((dm & 1) == 0) && (rr == 16)) || (((dm & 2) == 0) && (rr == 17)))
}

/// Advance 2-bit `def1617` mask after a pure instruction reading `rm` and writing `wm`.
// local
fn xa_be_a64_sw_next_d1617(d1617: Val, rm: Val, wm: Val) -> Val {
    let dm = xa_be_a64_sw_d1617(d1617);
    let b16 = (if (((rm & 65536) == 0) && (!((wm & 65536) == 0))) { 1 } else { 0 });
    let b17 = (if (((rm & 131072) == 0) && (!((wm & 131072) == 0))) { 2 } else { 0 });
    (dm | (b16 | b17))
}

/// Fast O(1) prefix scan collecting candidate local early-exit branch targets (including across renamable pure ops
/// and at most one post-branch join label), stopping on any `pro -> pfx` RAW read of `x16` or `x17`.
pub fn xa_be_a64_sw_prefix_cands(xs: Val, cs_copy_m: Val, def_cs_m: Val, forbid_wm: Val, def1617: Val, seen_br: Val, seen_join: Val, cand_m: Val) -> Val {
    if xs.is_none() {
        cand_m
    } else {
        let ins = head(xs);
        let op = head(ins);
        let bi = xa_be_a64_sw_br_info(ins);
        if ((!al_truthy(&(seen_join))) &&
            al_eq(op, sym("lbl")) &&
            al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(1, ins))))) {
            xa_be_a64_sw_prefix_cands(tail(xs), cs_copy_m, def_cs_m, forbid_wm, def1617, seen_br, true, cand_m)
        } else if (!bi.is_none()) {
            let rr = nth(1, bi);
            if (al_truthy(&(xa_be_a64_sw_br_raw1617_p(rr, def1617))) ||
                ((rr >= 19) && (rr <= 25) && (!cs_copy_m.contains_key(rr)) && (!def_cs_m.contains_key(rr)))) {
                cand_m
            } else {
                xa_be_a64_sw_prefix_cands(tail(xs), cs_copy_m, def_cs_m, forbid_wm, def1617, true, seen_join, map_put((if cand_m.is_none() { HashMap::new() } else { cand_m }), nth(2, bi), true))
            }
        } else if ((!al_truthy(&(seen_br))) &&
            (!al_truthy(&(seen_join))) &&
            al_eq(op, sym("mov-rr")) &&
            (nth(1, ins) >= 19) &&
            (nth(1, ins) <= 25) &&
            (nth(2, ins) >= 0) &&
            (nth(2, ins) <= 7) &&
            (!(cs_copy_m.contains_key(nth(1, ins))))) {
            xa_be_a64_sw_prefix_cands(tail(xs), map_put(cs_copy_m, nth(1, ins), nth(2, ins)), def_cs_m, (forbid_wm | al_wrap((1 << (nth(2, ins) & 63)))), def1617, None, None, cand_m)
        } else {
            let pi = xa_be_a64_sw_pure_info(ins);
            if ((!pi.is_none()) &&
                (!(al_truthy(&(xa_be_a64_sw_raw1617_p(head(pi), def1617))))) &&
                al_truthy(&(xa_be_a64_sw_cs_reads_ok_r6(head(pi), cs_copy_m, def_cs_m, 19)))) {
                let wm = tail(pi);
                let d1617 = xa_be_a64_sw_next_d1617(def1617, head(pi), wm);
                let ok_w = (
                    ((wm & forbid_wm) == 0) ||
                    (
                        (!(al_eq(op, sym("movk")))) &&
                        (
                            (!(al_eq(op, sym("ldp-off")))) &&
                            ((nth(1, ins) >= 0) && ((nth(1, ins) <= 25) && (!(cs_copy_m.contains_key(nth(1, ins))))))
                        )
                    )
                );
                let dcs1 = if (al_truthy(&(ok_w)) && (!(wm == 0)) && (nth(1, ins) >= 19) && (nth(1, ins) <= 25)) {
                    map_put(def_cs_m, nth(1, ins), true)
                } else {
                    def_cs_m
                };
                if al_truthy(&(ok_w)) {
                    xa_be_a64_sw_prefix_cands(tail(xs), cs_copy_m, dcs1, forbid_wm, d1617, seen_br, seen_join, cand_m)
                } else {
                    cand_m
                }
            } else {
                cand_m
            }
        }
    }
}

/// Parse a clean framed epilogue tail (optional inner `lbl`, optional `str xzr, [x28,#224]`, 0..8 callee restores,
/// `mov sp, x29; ldp x29, x30; ret | b ext`, or 1-hop `b L_epi`); returns `(list kind arg mvclr has-inner)` or nil.
pub fn xa_be_a64_sw_parse_epi(xs: Val, nrest: Val, mvclr: Val, has_inner: Val, epi_lbl_m: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if al_eq(op, sym("lbl")) {
            xa_be_a64_sw_parse_epi(tail(xs), nrest, mvclr, true, epi_lbl_m)
        } else if ((!al_truthy(&(mvclr))) && (nrest == 0) && (ins == vec![sym("str-x"), 31, 28, 224])) {
            xa_be_a64_sw_parse_epi(tail(xs), nrest, true, has_inner, epi_lbl_m)
        } else if ((nrest < 8) &&
            al_eq(op, sym("ldur-x")) &&
            (nth(2, ins) == 29) &&
            (nth(3, ins) < 0) &&
            (nth(1, ins) >= 19) &&
            (nth(1, ins) <= 25)) {
            xa_be_a64_sw_parse_epi(tail(xs), al_wrap((nrest + 1)), mvclr, has_inner, epi_lbl_m)
        } else if ((nrest < 8) &&
            al_eq(op, sym("ldp-off")) &&
            (nth(3, ins) == 29) &&
            (nth(4, ins) < 0) &&
            (nth(1, ins) >= 19) &&
            (nth(1, ins) <= 25) &&
            (nth(2, ins) >= 19) &&
            (nth(2, ins) <= 25)) {
            xa_be_a64_sw_parse_epi(tail(xs), al_wrap((nrest + 1)), mvclr, has_inner, epi_lbl_m)
        } else if ((nrest < 8) &&
            al_eq(op, sym("ldur-d")) &&
            (nth(2, ins) == 29) &&
            (nth(3, ins) < 0) &&
            (nth(1, ins) >= 8) &&
            (nth(1, ins) <= 15)) {
            xa_be_a64_sw_parse_epi(tail(xs), al_wrap((nrest + 1)), mvclr, has_inner, epi_lbl_m)
        } else if ((nrest < 8) &&
            al_eq(op, sym("ldp-d-off")) &&
            (nth(3, ins) == 29) &&
            (nth(4, ins) < 0) &&
            (nth(1, ins) >= 8) &&
            (nth(1, ins) <= 15) &&
            (nth(2, ins) >= 8) &&
            (nth(2, ins) <= 15)) {
            xa_be_a64_sw_parse_epi(tail(xs), al_wrap((nrest + 1)), mvclr, has_inner, epi_lbl_m)
        } else if ((ins == vec![sym("mov-rr"), 31, 29]) &&
            pairp(tail(xs)) &&
            (nth(1, xs) == vec![sym("ldp-post"), 29, 30, 31, 2]) &&
            pairp(tail(tail(xs)))) {
            let tm = nth(2, xs);
            let top = head(tm);
            if al_eq(top, sym("ret")) {
                vec![sym("ret"), None, mvclr, has_inner]
            } else if (al_eq(top, sym("b")) &&
                (!al_truthy(&(mvclr))) &&
                (!(al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(1, tm))))))) {
                vec![sym("tail"), nth(1, tm), None, has_inner]
            } else {
                None
            }
        } else if ((nrest == 0) &&
            al_eq(op, sym("b")) &&
            (!epi_lbl_m.is_none()) &&
            epi_lbl_m.contains_key(nth(1, ins))) {
            vec![
                sym("ret"),
                None,
                (if al_truthy(&(mvclr)) { mvclr } else { epi_lbl_m.get(nth(1, ins)) }),
                has_inner
            ]
        } else {
            None
        }
    }
}

/// Collect local shared-epilogue labels (`L -> mvclr-p`) starting immediately with a canonical framed `ret` epilogue.
pub fn xa_be_a64_sw_collect_epi_lbls(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        if (al_eq(head(ins), sym("lbl")) && al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(1, ins))))) {
            let ep = xa_be_a64_sw_parse_epi(tail(xs), 0, None, None, None);
            xa_be_a64_sw_collect_epi_lbls(tail(xs), if ((!ep.is_none()) && al_eq(nth(0, ep), sym("ret"))) {
                map_put(m, nth(1, ins), nth(2, ep))
            } else {
                m
            })
        } else {
            xa_be_a64_sw_collect_epi_lbls(tail(xs), m)
        }
    }
}

/// Parse a clean early-exit block body (0..6 pure ops + epilogue `ret`/`tail`, or 0..3 pure ops + noreturn trap `bl; brk`).
/// Returns `(list kind body arg mvclr has-inner)` or nil.
pub fn xa_be_a64_sw_parse_exit_body(xs: Val, k: Val, acc: Val, epi_lbl_m: Val) -> Val {
    let epi = xa_be_a64_sw_parse_epi(xs, 0, None, None, epi_lbl_m);
    if (!epi.is_none()) {
        vec![nth(0, epi), reverse(acc), nth(1, epi), nth(2, epi), nth(3, epi)]
    } else if xs.is_none() {
        None
    } else if ((k <= 3) &&
        al_eq(head(head(xs)), sym("bl")) &&
        al_truthy(&(xa_be_a64_peep_noreturn_trap_p(nth(1, head(xs))))) &&
        pairp(tail(xs)) &&
        al_eq(head(head(tail(xs))), sym("brk"))) {
        vec![sym("trap"), reverse(acc), nth(1, head(xs)), None, None]
    } else if (k >= 6) {
        None
    } else {
        let ins = head(xs);
        let pi = xa_be_a64_sw_pure_info(ins);
        if ((!pi.is_none()) && ((tail(pi) & 536608768) == 0)) {
            xa_be_a64_sw_parse_exit_body(tail(xs), al_wrap((k + 1)), cons(ins, acc), epi_lbl_m)
        } else {
            None
        }
    }
}

/// Strictly single-block proof that scratch `r` (`x16`/`x17`) is overwritten before being read in `xs` (direct `bl` never reads `x16`/`x17`).
pub fn xa_be_a64_sw_scratch_dead_bl_p(xs: Val, r: Val, fuel: Val) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if al_truthy(&(xa_be_a64_peep_kills_gpr_p(ins, r))) {
            true
        } else if (al_eq(op, sym("ret")) || al_eq(op, sym("bl"))) {
            true
        } else if (al_eq(op, sym("lbl")) ||
            al_eq(op, sym("b")) ||
            al_eq(op, sym("b-far")) ||
            al_eq(op, sym("bcond")) ||
            al_eq(op, sym("bcond-far")) ||
            al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbnz")) ||
            al_eq(op, sym("br")) ||
            al_eq(op, sym("blr"))) {
            None
        } else if al_truthy(&(xa_be_a64_peep_not_reads_gpr_p(ins, r))) {
            xa_be_a64_sw_scratch_dead_bl_p(tail(xs), r, al_wrap((fuel - 1)))
        } else {
            None
        }
    }
}

/// Verify local label `tgt` appears in `xs` and scratch `r` (`x16`/`x17`) is dead immediately after `(lbl tgt)`.
pub fn xa_be_a64_sw_lbl_scratch_dead_p(xs: Val, tgt: Val, r: Val) -> Val {
    if xs.is_none() {
        None
    } else if (al_eq(head(head(xs)), sym("lbl")) && (nth(1, head(xs)) == tgt)) {
        xa_be_a64_sw_scratch_dead_bl_p(tail(xs), r, 12)
    } else {
        xa_be_a64_sw_lbl_scratch_dead_p(tail(xs), tgt, r)
    }
}

/// Parse a 1-hop split early-exit block (`0..3` pure ops + conditional branch to local `L_framed` where `x16`/`x17` are
/// dead + clean `ret`/`tail` exit), returning `(list 'split chk-body br-ins lfrm eb)` or nil.
pub fn xa_be_a64_sw_parse_split_exit(xs: Val, k: Val, acc: Val, epi_lbl_m: Val, full_rest: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let bi = xa_be_a64_sw_br_info(ins);
        if (!bi.is_none()) {
            let lfrm = nth(2, bi);
            if (al_truthy(&(xa_be_a64_peep_local_lbl_p(lfrm))) &&
                al_truthy(&(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, lfrm, 16))) &&
                al_truthy(&(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, lfrm, 17)))) {
                let eb = xa_be_a64_sw_parse_exit_body(tail(xs), 0, None, epi_lbl_m);
                if ((!eb.is_none()) && (al_eq(nth(0, eb), sym("ret")) || al_eq(nth(0, eb), sym("tail")))) {
                    vec![sym("split"), reverse(acc), ins, lfrm, eb]
                } else {
                    None
                }
            } else {
                None
            }
        } else if (k >= 3) {
            None
        } else {
            let pi = xa_be_a64_sw_pure_info(ins);
            if ((!pi.is_none()) && ((tail(pi) & 536608768) == 0)) {
                xa_be_a64_sw_parse_split_exit(tail(xs), al_wrap((k + 1)), cons(ins, acc), epi_lbl_m, full_rest)
            } else {
                None
            }
        }
    }
}

/// Collect all clean direct `'ret`/`'tail` exit blocks across `xs` into map `lbl -> eb` for 2-way/inverted split matching.
pub fn xa_be_a64_sw_collect_all_exits(xs: Val, epi_lbl_m: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        if (al_eq(head(ins), sym("lbl")) && al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(1, ins))))) {
            let eb = xa_be_a64_sw_parse_exit_body(tail(xs), 0, None, epi_lbl_m);
            xa_be_a64_sw_collect_all_exits(tail(xs), epi_lbl_m, if ((!eb.is_none()) && (al_eq(nth(0, eb), sym("ret")) || al_eq(nth(0, eb), sym("tail")))) {
                map_put(m, nth(1, ins), eb)
            } else {
                m
            })
        } else {
            xa_be_a64_sw_collect_all_exits(tail(xs), epi_lbl_m, m)
        }
    }
}

/// Parse a pure 2-way all-exit block (`1..2` pure guard-and-branch steps targeting clean `'ret`/`'tail` exits in
/// `all-exit-m`, followed by a clean `'ret`/`'tail` fallthrough, tolerating a leading label before the fallthrough).
pub fn xa_be_a64_sw_parse_exit2(xs: Val, k: Val, cur_acc: Val, steps: Val, nsteps: Val, all_exit_m: Val, epi_lbl_m: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let xs_ft = (if ((nsteps > 0) && al_eq(head(head(xs)), sym("lbl"))) { tail(xs) } else { xs });
        let ft = (if (nsteps > 0) { xa_be_a64_sw_parse_exit_body(xs_ft, 0, None, epi_lbl_m) } else { None });
        if ((!ft.is_none()) && (al_eq(nth(0, ft), sym("ret")) || al_eq(nth(0, ft), sym("tail")))) {
            vec![sym("exit2"), reverse(steps), ft]
        } else {
            let ins = head(xs);
            let bi = xa_be_a64_sw_br_info(ins);
            if ((!bi.is_none()) && (nsteps < 2) && all_exit_m.contains_key(nth(2, bi))) {
                xa_be_a64_sw_parse_exit2(tail(xs), 0, None, cons(vec![reverse(cur_acc), ins, all_exit_m.get(nth(2, bi))], steps), al_wrap((nsteps + 1)), all_exit_m, epi_lbl_m)
            } else if (k >= 2) {
                None
            } else {
                let pi = xa_be_a64_sw_pure_info(ins);
                if ((!pi.is_none()) && (tail(pi) == 0)) {
                    xa_be_a64_sw_parse_exit2(tail(xs), al_wrap((k + 1)), cons(ins, cur_acc), steps, nsteps, all_exit_m, epi_lbl_m)
                } else {
                    None
                }
            }
        }
    }
}

/// Collect pure 2-way all-exit blocks into `all-exit-m` (second pass after direct exits).
pub fn xa_be_a64_sw_collect_exit2s(xs: Val, all_exit_m: Val, epi_lbl_m: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        if (al_eq(head(ins), sym("lbl")) &&
            al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(1, ins)))) &&
            (!(all_exit_m.contains_key(nth(1, ins))))) {
            let e2 = xa_be_a64_sw_parse_exit2(tail(xs), 0, None, None, 0, all_exit_m, epi_lbl_m);
            xa_be_a64_sw_collect_exit2s(tail(xs), all_exit_m, epi_lbl_m, (if e2.is_none() { m } else { map_put(m, nth(1, ins), e2) }))
        } else {
            xa_be_a64_sw_collect_exit2s(tail(xs), all_exit_m, epi_lbl_m, m)
        }
    }
}

/// Parse an inverted split early-exit block at local `lbl` (where `x16`/`x17` and NZCV flags are dead at `lbl`):
/// `1..3` flag-only (`wm == 0`) guard checks branching to clean exits in `ex2-m`, with fallthrough entering `<pro>; b lbl`.
pub fn xa_be_a64_sw_parse_inv_split(lbl: Val, xs: Val, k: Val, cur_acc: Val, steps: Val, nsteps: Val, ex2_m: Val) -> Val {
    if ((nsteps == 0) && (k == 0) && (!(al_truthy(&(xa_be_a64_peep_flags_dead_blk_p(xs, None, 8)))))) {
        None
    } else if xs.is_none() {
        if ((nsteps > 0) && cur_acc.is_none()) {
            vec![sym("inv-split"), lbl, reverse(steps)]
        } else {
            None
        }
    } else if (nsteps >= 3) {
        vec![sym("inv-split"), lbl, reverse(steps)]
    } else {
        let ins = head(xs);
        let bi = xa_be_a64_sw_br_info(ins);
        if ((!bi.is_none()) && ex2_m.contains_key(nth(2, bi))) {
            xa_be_a64_sw_parse_inv_split(lbl, tail(xs), 0, None, cons(vec![reverse(cur_acc), ins, ex2_m.get(nth(2, bi))], steps), al_wrap((nsteps + 1)), ex2_m)
        } else if ((k < 2) &&
            al_truthy(&({
                let pi = xa_be_a64_sw_pure_info(ins);
                ((!pi.is_none()) && (tail(pi) == 0))
            }))) {
            xa_be_a64_sw_parse_inv_split(lbl, tail(xs), al_wrap((k + 1)), cons(ins, cur_acc), steps, nsteps, ex2_m)
        } else if (nsteps > 0) {
            vec![sym("inv-split"), lbl, reverse(steps)]
        } else {
            None
        }
    }
}

/// Single-pass scan over `rest` collecting clean direct, 1-hop split, 2-way, or inverted-split exit specs for `cand-m`.
pub fn xa_be_a64_sw_scan_exits(xs: Val, full_rest: Val, cand_m: Val, epi_lbl_m: Val, ex2_m: Val, allow_split_p: Val, x16_ok: Val, x17_ok: Val, prev_term: Val, clean_m: Val, ref_m: Val, fall_m: Val) -> Val {
    if xs.is_none() {
        vec![clean_m, ref_m, fall_m]
    } else {
        let ins = head(xs);
        let op = head(ins);
        let ref_lbl = {
            let __xar_case_k = op;
            if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("u64-lbl") || __xar_case_k == sym("addr") {
                nth(1, ins)
            } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") {
                nth(2, ins)
            } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("adr-str-x") {
                nth(3, ins)
            } else {
                None
            }
        };
        let ref_m1 = if ((!ref_lbl.is_none()) && cand_m.contains_key(ref_lbl)) {
            {
                let c = ref_m.get(ref_lbl);
                map_put(ref_m, ref_lbl, (if c.is_none() { 1 } else { al_wrap((c + 1)) }))
            }
        } else {
            ref_m
        };
        let is_term = (
            al_eq(op, sym("b")) ||
            (
                al_eq(op, sym("b-far")) ||
                (al_eq(op, sym("ret")) || (al_eq(op, sym("brk")) || al_eq(op, sym("br"))))
            )
        );
        if (al_eq(op, sym("lbl")) && cand_m.contains_key(nth(1, ins))) {
            let l = nth(1, ins);
            let eb0 = xa_be_a64_sw_parse_exit_body(tail(xs), 0, None, epi_lbl_m);
            let eb = (if (!eb0.is_none()) { eb0 } else { (if (al_truthy(&(allow_split_p)) && ex2_m.contains_key(l)) { ex2_m.get(l) } else { (if al_truthy(&(allow_split_p)) { {
                let sp1 = xa_be_a64_sw_parse_split_exit(tail(xs), 0, None, epi_lbl_m, full_rest);
                if (!sp1.is_none()) {
                    sp1
                } else if (al_truthy(&(xa_be_a64_peep_local_lbl_p(l))) &&
                    (al_truthy(&(x16_ok)) || al_truthy(&(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, l, 16)))) &&
                    (al_truthy(&(x17_ok)) || al_truthy(&(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, l, 17))))) {
                    xa_be_a64_sw_parse_inv_split(l, tail(xs), 0, None, None, 0, ex2_m)
                } else {
                    None
                }
            } } else { None }) }) });
            let cm1 = (if eb.is_none() { clean_m } else { map_put(clean_m, l, eb) });
            let fm1 = (if al_truthy(&(prev_term)) { fall_m } else { map_put(fall_m, l, true) });
            xa_be_a64_sw_scan_exits(tail(xs), full_rest, cand_m, epi_lbl_m, ex2_m, allow_split_p, x16_ok, x17_ok, None, cm1, ref_m1, fm1)
        } else {
            xa_be_a64_sw_scan_exits(tail(xs), full_rest, cand_m, epi_lbl_m, ex2_m, allow_split_p, x16_ok, x17_ok, (if al_eq(op, sym("lbl")) { None } else { is_term }), clean_m, ref_m1, fall_m)
        }
    }
}

/// Verify no register read by `rmask` maps through `(cs-copy-m, ren-m)` to a physical register already overwritten in `written`.
pub fn xa_be_a64_sw_srcs_unclob_r6(rmask: Val, cs_copy_m: Val, ren_m: Val, written: Val, r: Val) -> Val {
    if (r > 25) {
        true
    } else if (!((rmask & al_wrap((1 << (r & 63)))) == 0)) {
        let pr = xa_be_a64_sw_map_src(r, cs_copy_m, ren_m);
        if ((!(pr == r)) && (!((written & al_wrap((1 << (pr & 63)))) == 0))) {
            None
        } else {
            xa_be_a64_sw_srcs_unclob_r6(rmask, cs_copy_m, ren_m, written, al_wrap((r + 1)))
        }
    } else {
        xa_be_a64_sw_srcs_unclob_r6(rmask, cs_copy_m, ren_m, written, al_wrap((r + 1)))
    }
}

/// Compute the 29-bit mask of all active physical scratch temp registers (`tr`) currently held in `ren-m`.
pub fn xa_be_a64_sw_ren_tr_mask(ks: Val, ren_m: Val, mask: Val) -> Val {
    if ks.is_none() {
        mask
    } else {
        xa_be_a64_sw_ren_tr_mask(tail(ks), ren_m, (mask | al_wrap((1 << (ren_m.get(head(ks)) & 63)))))
    }
}

/// Emit `(mov-rr d tr)` restores for every remaining renamed ABI arg/return reg (`x0` when `only-x0-p`, else `x0..x7`).
pub fn xa_be_a64_sw_exit_ren_restores(ks: Val, ren_m: Val, only_x0_p: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        let d = head(ks);
        if al_truthy(&((if al_truthy(&(only_x0_p)) { (d == 0) } else { ((d >= 0) && (d <= 7)) }))) {
            xa_be_a64_sw_exit_ren_restores(tail(ks), ren_m, only_x0_p, cons(vec![sym("mov-rr"), d, ren_m.get(d)], acc))
        } else {
            xa_be_a64_sw_exit_ren_restores(tail(ks), ren_m, only_x0_p, acc)
        }
    }
}

/// Remove overwritten destination register(s) of `ins` from `ren-m` when `wm != 0`.
pub fn xa_be_a64_sw_ren_del_dst(ins: Val, wm: Val, ren_m: Val) -> Val {
    if ((wm == 0) || ren_m.is_none() || (ren_m.len() == 0)) {
        ren_m
    } else if al_eq(head(ins), sym("ldp-off")) {
        let r0 = (if ren_m.contains_key(nth(1, ins)) { map_del(ren_m, nth(1, ins)) } else { ren_m });
        if r0.contains_key(nth(2, ins)) {
            map_del(r0, nth(2, ins))
        } else {
            r0
        }
    } else if ren_m.contains_key(nth(1, ins)) {
        map_del(ren_m, nth(1, ins))
    } else {
        ren_m
    }
}

/// Forward-substitute `(cs-copy-m, ren-m)` into a pure body while enforcing `forbid-wm` and `def1617`,
/// returning `(list ok-p rewritten-body written-mask def1617-out ren-m-out)`.
pub fn xa_be_a64_sw_subst_body_r6(body: Val, cs_copy_m: Val, ren_m: Val, written: Val, forbid_wm: Val, def1617: Val, acc: Val) -> Val {
    if body.is_none() {
        vec![true, reverse(acc), written, xa_be_a64_sw_d1617(def1617), ren_m]
    } else {
        let ins = head(body);
        let pi = xa_be_a64_sw_pure_info(ins);
        if pi.is_none() {
            vec![None, None, 0, 0, ren_m]
        } else {
            let rm = head(pi);
            let wm = tail(pi);
            if (!((wm & forbid_wm) == 0)) {
                vec![None, None, 0, 0, ren_m]
            } else if (al_eq(head(ins), sym("movk")) && (!ren_m.is_none()) && ren_m.contains_key(nth(1, ins))) {
                vec![None, None, 0, 0, ren_m]
            } else if al_truthy(&(xa_be_a64_sw_raw1617_p(rm, def1617))) {
                vec![None, None, 0, 0, ren_m]
            } else if (!(al_truthy(&(xa_be_a64_sw_cs_reads_ok_r6(rm, cs_copy_m, ren_m, 19))))) {
                vec![None, None, 0, 0, ren_m]
            } else if (!(al_truthy(&(xa_be_a64_sw_srcs_unclob_r6(rm, cs_copy_m, ren_m, written, 0))))) {
                vec![None, None, 0, 0, ren_m]
            } else {
                let rw = xa_be_a64_sw_subst_r6(ins, cs_copy_m, ren_m, -1);
                let rm1 = xa_be_a64_sw_ren_del_dst(ins, wm, ren_m);
                let d1617 = xa_be_a64_sw_next_d1617(def1617, rm, wm);
                if al_eq(rw, sym("drop")) {
                    xa_be_a64_sw_subst_body_r6(tail(body), cs_copy_m, rm1, written, forbid_wm, d1617, acc)
                } else {
                    xa_be_a64_sw_subst_body_r6(tail(body), cs_copy_m, rm1, (written | wm), forbid_wm, d1617, cons(rw, acc))
                }
            }
        }
    }
}

/// Forward-substitute `cs-copy-m` into a pure body while enforcing `forbid-wm` and `def1617` (compatibility wrapper).
pub fn xa_be_a64_sw_subst_body_ex(body: Val, cs_copy_m: Val, written: Val, forbid_wm: Val, def1617: Val, acc: Val) -> Val {
    let r = xa_be_a64_sw_subst_body_r6(body, cs_copy_m, None, written, forbid_wm, def1617, acc);
    vec![nth(0, r), nth(1, r), nth(2, r), nth(3, r)]
}

/// Forward-substitute `(cs-copy-m, ren-m)` into a clean exit body.
pub fn xa_be_a64_sw_subst_exit_body(body: Val, cs_copy_m: Val, written: Val, def1617: Val, acc: Val) -> Val {
    let r = xa_be_a64_sw_subst_body_r6(body, cs_copy_m, None, written, 536608768, def1617, acc);
    cons(nth(0, r), nth(1, r))
}

/// Verify no `cs` register in `19..25` read by `rmask` maps to a source register already overwritten in `written`.
pub fn xa_be_a64_sw_cs_srcs_unclob_p(rmask: Val, cs_copy_m: Val, written: Val, r: Val) -> Val {
    xa_be_a64_sw_srcs_unclob_r6(rmask, cs_copy_m, None, written, r)
}

/// Build a flat direct exit stub instruction list for `'ret`/`'tail`/`'trap` under `(cs-copy-m, ren-m, written, def1617)`.
/// Protects live renamed temp registers in `ren-m` and restores any remaining renamed `x0..x7` before exiting.
pub fn xa_be_a64_sw_build_direct_stub(eb: Val, cs_copy_m: Val, ren_m: Val, written: Val, def1617: Val) -> Val {
    let tr_mask = if (ren_m.is_none() || (ren_m.len() == 0)) {
        0
    } else {
        xa_be_a64_sw_ren_tr_mask(map_keys(ren_m), ren_m, 0)
    };
    let sb = xa_be_a64_sw_subst_body_r6(nth(1, eb), cs_copy_m, ren_m, written, (536608768 | tr_mask), def1617, None);
    if (!(al_truthy(&(nth(0, sb))))) {
        None
    } else {
        let kind = nth(0, eb);
        let arg = nth(2, eb);
        let mvclr = nth(3, eb);
        let rm_after = nth(4, sb);
        let ex_rest = if (rm_after.is_none() || (rm_after.len() == 0)) {
            None
        } else {
            xa_be_a64_sw_exit_ren_restores(map_keys(rm_after), rm_after, (if al_eq(kind, sym("ret")) { mvclr } else { None }), None)
        };
        let body = (if ex_rest.is_none() { nth(1, sb) } else { xa_append_fast(nth(1, sb), ex_rest) });
        let __xar_case_k = kind;
        if __xar_case_k == sym("ret") {
            xa_append_fast(
                body,
                if al_truthy(&(mvclr)) {
                    vec![vec![sym("str-x"), 31, 28, 224], vec![sym("ret")]]
                } else {
                    vec![vec![sym("ret")]]
                }
            )
        } else if __xar_case_k == sym("tail") {
            xa_append_fast(body, vec![vec![sym("b"), arg]])
        } else if __xar_case_k == sym("trap") {
            xa_append_fast(
                body,
                vec![
                    vec![sym("stp-pre"), 29, 30, 31, -2],
                    vec![sym("mov-rr"), 29, 31],
                    vec![sym("bl"), arg],
                    vec![sym("brk"), 0]
                ]
            )
        } else {
            None
        }
    }
}

/// Validate and substitute flat `steps` (each targeting a direct exit) under `(cs-copy-m, ren-m, def1617)`.
pub fn xa_be_a64_sw_build_flat_steps(steps: Val, cs_copy_m: Val, ren_m: Val, def1617: Val, acc: Val) -> Val {
    if steps.is_none() {
        reverse(acc)
    } else {
        let st = head(steps);
        let chk = nth(0, st);
        let br_ins = nth(1, st);
        let teb = nth(2, st);
        let sb = xa_be_a64_sw_subst_body_r6(chk, cs_copy_m, ren_m, 0, 536870911, def1617, None);
        if (!(al_truthy(&(nth(0, sb))))) {
            None
        } else {
            let bi = xa_be_a64_sw_br_info(br_ins);
            let rr = nth(1, bi);
            let br_ok = (if (rr < 0) { true } else { (if al_truthy(&(xa_be_a64_sw_br_raw1617_p(rr, def1617))) { None } else { (if ((rr >= 19) && (rr <= 25)) { (cs_copy_m.contains_key(rr) || ren_m.contains_key(rr)) } else { true }) }) });
            if (!al_truthy(&(br_ok))) {
                None
            } else {
                let br_rw = xa_be_a64_sw_subst_r6(br_ins, cs_copy_m, ren_m, -1);
                let tstub = xa_be_a64_sw_build_direct_stub(teb, cs_copy_m, ren_m, 0, def1617);
                if tstub.is_none() {
                    None
                } else {
                    xa_be_a64_sw_build_flat_steps(tail(steps), cs_copy_m, ren_m, def1617, cons(vec![nth(1, sb), br_rw, tstub], acc))
                }
            }
        }
    }
}

/// Validate and substitute `steps` of an `'inv-split` spec (targeting direct or `'exit2` exits) under `(cs-copy-m, ren-m, def1617)`.
pub fn xa_be_a64_sw_build_steps(steps: Val, cs_copy_m: Val, ren_m: Val, def1617: Val, acc: Val) -> Val {
    if steps.is_none() {
        reverse(acc)
    } else {
        let st = head(steps);
        let chk = nth(0, st);
        let br_ins = nth(1, st);
        let teb = nth(2, st);
        let sb = xa_be_a64_sw_subst_body_r6(chk, cs_copy_m, ren_m, 0, 536870911, def1617, None);
        if (!(al_truthy(&(nth(0, sb))))) {
            None
        } else {
            let bi = xa_be_a64_sw_br_info(br_ins);
            let rr = nth(1, bi);
            let br_ok = (if (rr < 0) { true } else { (if al_truthy(&(xa_be_a64_sw_br_raw1617_p(rr, def1617))) { None } else { (if ((rr >= 19) && (rr <= 25)) { (cs_copy_m.contains_key(rr) || ren_m.contains_key(rr)) } else { true }) }) });
            if (!al_truthy(&(br_ok))) {
                None
            } else {
                let br_rw = xa_be_a64_sw_subst_r6(br_ins, cs_copy_m, ren_m, -1);
                let tstub = if al_eq(nth(0, teb), sym("exit2")) {
                    {
                        let s2 = xa_be_a64_sw_build_flat_steps(nth(1, teb), cs_copy_m, ren_m, def1617, None);
                        let f2 = xa_be_a64_sw_build_direct_stub(nth(2, teb), cs_copy_m, ren_m, 0, def1617);
                        if (s2.is_none() || f2.is_none()) {
                            None
                        } else {
                            vec![sym("exit2"), s2, f2]
                        }
                    }
                } else {
                    xa_be_a64_sw_build_direct_stub(teb, cs_copy_m, ren_m, 0, def1617)
                };
                if tstub.is_none() {
                    None
                } else {
                    xa_be_a64_sw_build_steps(tail(steps), cs_copy_m, ren_m, def1617, cons(vec![nth(1, sb), br_rw, tstub], acc))
                }
            }
        }
    }
}

/// Materialize a frameless exit stub (flat list, `'split`, `'exit2`, or `'inv-split`) under `(cs-copy-m, ren-m, forbid-wm, restore-movs, def1617)`.
pub fn xa_be_a64_sw_build_stub_r6(eb: Val, cs_copy_m: Val, ren_m: Val, forbid_wm: Val, restore_movs: Val, def1617: Val) -> Val {
    let kind = nth(0, eb);
    if al_eq(kind, sym("split")) {
        let chk_body = nth(1, eb);
        let br_ins = nth(2, eb);
        let lfrm = nth(3, eb);
        let inner_eb = nth(4, eb);
        let sb1 = xa_be_a64_sw_subst_body_r6(chk_body, cs_copy_m, ren_m, 0, forbid_wm, def1617, None);
        if (!(al_truthy(&(nth(0, sb1))))) {
            None
        } else {
            let chk_rw = nth(1, sb1);
            let w1 = nth(2, sb1);
            let d1617 = nth(3, sb1);
            let rm1 = nth(4, sb1);
            let bi = xa_be_a64_sw_br_info(br_ins);
            let rr = nth(1, bi);
            let br_ok = (if (rr < 0) { true } else { (if al_truthy(&(xa_be_a64_sw_br_raw1617_p(rr, d1617))) { None } else { (if ((rr >= 19) && (rr <= 25)) { (
                (cs_copy_m.contains_key(rr) || rm1.contains_key(rr)) &&
                ((w1 & al_wrap((1 << (xa_be_a64_sw_map_src(rr, cs_copy_m, rm1) & 63)))) == 0)
            ) } else { true }) }) });
            if (!al_truthy(&(br_ok))) {
                None
            } else {
                let br_rw = xa_be_a64_sw_subst_r6(br_ins, cs_copy_m, rm1, -1);
                let istub = xa_be_a64_sw_build_direct_stub(inner_eb, cs_copy_m, rm1, w1, d1617);
                if istub.is_none() {
                    None
                } else {
                    vec![sym("split"), chk_rw, br_rw, lfrm, istub, restore_movs]
                }
            }
        }
    } else if al_eq(kind, sym("exit2")) {
        let sts = xa_be_a64_sw_build_flat_steps(nth(1, eb), cs_copy_m, ren_m, def1617, None);
        let ft = xa_be_a64_sw_build_direct_stub(nth(2, eb), cs_copy_m, ren_m, 0, def1617);
        if (sts.is_none() || ft.is_none()) {
            None
        } else {
            vec![sym("exit2"), sts, ft]
        }
    } else if al_eq(kind, sym("inv-split")) {
        let sts = xa_be_a64_sw_build_steps(nth(2, eb), cs_copy_m, ren_m, def1617, None);
        if sts.is_none() {
            None
        } else {
            vec![sym("inv-split"), nth(1, eb), sts, restore_movs]
        }
    } else {
        xa_be_a64_sw_build_direct_stub(eb, cs_copy_m, ren_m, 0, def1617)
    }
}

/// Materialize a frameless exit stub (compatibility wrapper without rename map).
pub fn xa_be_a64_sw_build_stub(eb: Val, cs_copy_m: Val, forbid_wm: Val, sunk_movs: Val, def1617: Val) -> Val {
    xa_be_a64_sw_build_stub_r6(eb, cs_copy_m, None, forbid_wm, reverse(sunk_movs), def1617)
}

/// Strictly single-block proof that scratch `r` (`x16`/`x17`) is overwritten before being read in `xs` (never crosses labels/branches).
pub fn xa_be_a64_sw_scratch_dead_p(xs: Val, r: Val, fuel: Val) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if al_truthy(&(xa_be_a64_peep_kills_gpr_p(ins, r))) {
            true
        } else if al_eq(op, sym("ret")) {
            true
        } else if (al_eq(op, sym("lbl")) ||
            al_eq(op, sym("b")) ||
            al_eq(op, sym("b-far")) ||
            al_eq(op, sym("bcond")) ||
            al_eq(op, sym("bcond-far")) ||
            al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbnz")) ||
            al_eq(op, sym("br")) ||
            al_eq(op, sym("bl")) ||
            al_eq(op, sym("blr"))) {
            None
        } else if al_truthy(&(xa_be_a64_peep_not_reads_gpr_p(ins, r))) {
            xa_be_a64_sw_scratch_dead_p(tail(xs), r, al_wrap((fuel - 1)))
        } else {
            None
        }
    }
}

/// Scan the entry prefix of `rest` for the longest hoistable cut with at least one `'ret`/`'tail`/`'split`/`'exit2`/`'inv-split`
/// exit, supporting guaranteed-dead scratch temp renaming (`x10..x15, x8`), up to 2 framed-target prefix branches,
/// and crossing at most one cold-branch join `(lbl L_join)` after `nfr >= 1` (keeping `(lbl L_join)` intact in framed body).
/// `st` is `(vec full-rest clean-m allow-fr x16-ok x17-ok pro-len)`.
pub fn xa_be_a64_sw_scan_prefix_r6(xs: Val, st: Val, cs_copy_m: Val, ren_m: Val, sunk_movs: Val, forbid_wm: Val, written: Val, dirty1617: Val, def1617: Val, nfr: Val, join_lbl: Val, join_rev: Val, pfx_acc: Val, has_real: Val, best: Val) -> Val {
    if xs.is_none() {
        best
    } else {
        let full_rest = al_at(st, 0);
        let clean_m = al_at(st, 1);
        let allow_fr = al_at(st, 2);
        let x16_ok = al_at(st, 3);
        let x17_ok = al_at(st, 4);
        let pro_len = al_at(st, 5);
        let ins = head(xs);
        let r1 = tail(xs);
        let op = head(ins);
        let bi = xa_be_a64_sw_br_info(ins);
        let jrev1 = (if join_lbl.is_none() { None } else { cons(ins, join_rev) });
        if (((nfr >= 1) || (al_truthy(&(allow_fr)) && (pro_len >= 6))) &&
            join_lbl.is_none() &&
            al_eq(op, sym("lbl")) &&
            al_truthy(&(xa_be_a64_peep_local_lbl_p(nth(1, ins))))) {
            xa_be_a64_sw_scan_prefix_r6(r1, st, cs_copy_m, ren_m, sunk_movs, forbid_wm, written, dirty1617, def1617, nfr, nth(1, ins), vec![ins], pfx_acc, has_real, best)
        } else if (!bi.is_none()) {
            let rr = nth(1, bi);
            let tgt = nth(2, bi);
            let eb = clean_m.get(tgt);
            let rr_ok = (
                (!(al_truthy(&(xa_be_a64_sw_br_raw1617_p(rr, def1617))))) &&
                ((rr < 19) || ((rr > 25) || (cs_copy_m.contains_key(rr) || ren_m.contains_key(rr))))
            );
            let ren_movs = if (ren_m.len() == 0) {
                None
            } else {
                xa_be_a64_sw_ren_restores(map_keys(ren_m), ren_m, None)
            };
            let restores = xa_append_fast(reverse(sunk_movs), ren_movs);
            if (!al_truthy(&(rr_ok))) {
                best
            } else if ((!eb.is_none()) && ((pro_len >= 6) || ((nfr == 0) && (ren_m.len() == 0)))) {
                let stub = xa_be_a64_sw_build_stub_r6(eb, cs_copy_m, ren_m, forbid_wm, restores, def1617);
                if stub.is_none() {
                    best
                } else {
                    let br_rw = xa_be_a64_sw_subst_r6(ins, cs_copy_m, ren_m, -1);
                    let pfx1 = cons(vec![sym("sw-br"), br_rw, tgt, stub], pfx_acc);
                    let hr1 = (if al_truthy(&(has_real)) { has_real } else { (!(al_eq(nth(0, eb), sym("trap")))) });
                    let ok1617 = if al_truthy(&(if ((dirty1617 & 1) == 0) {
                            true
                        } else {
                            al_or(
                                xa_be_a64_sw_scratch_dead_p(r1, 16, 10),
                                || xa_be_a64_peep_x16_dead_tail_p(r1, x16_ok, 12)
                            )
                        })) {
                        (if ((dirty1617 & 2) == 0) { true } else { xa_be_a64_sw_scratch_dead_p(r1, 17, 10) })
                    } else {
                        None
                    };
                    let nbest = if (al_truthy(&(hr1)) &&
                            al_truthy(&(ok1617)) &&
                            (join_lbl.is_none() || (nfr >= 1) || (xa_list_len(jrev1) <= 12))) {
                        vec![pfx1, restores, r1, join_lbl, (if join_lbl.is_none() { None } else { reverse(jrev1) })]
                    } else {
                        best
                    };
                    xa_be_a64_sw_scan_prefix_r6(r1, st, cs_copy_m, ren_m, sunk_movs, forbid_wm, written, dirty1617, def1617, nfr, join_lbl, jrev1, pfx1, hr1, nbest)
                }
            } else if (al_truthy(&(allow_fr)) &&
                (pro_len >= 6) &&
                (nfr < 2) &&
                al_truthy(&(xa_be_a64_peep_local_lbl_p(tgt))) &&
                (al_truthy(&(x16_ok)) || al_truthy(&(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, tgt, 16)))) &&
                (al_truthy(&(x17_ok)) || al_truthy(&(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, tgt, 17))))) {
                let br_rw = xa_be_a64_sw_subst_r6(ins, cs_copy_m, ren_m, -1);
                let pfx1 = cons(vec![sym("sw-br"), br_rw, tgt, vec![sym("framed"), tgt, restores]], pfx_acc);
                xa_be_a64_sw_scan_prefix_r6(r1, st, cs_copy_m, ren_m, sunk_movs, forbid_wm, written, dirty1617, def1617, al_wrap((nfr + 1)), join_lbl, jrev1, pfx1, has_real, best)
            } else {
                best
            }
        } else if ((nfr == 0) &&
            join_lbl.is_none() &&
            al_eq(op, sym("mov-rr")) &&
            (nth(1, ins) >= 19) &&
            (nth(1, ins) <= 25) &&
            (nth(2, ins) >= 0) &&
            (nth(2, ins) <= 7) &&
            (!(cs_copy_m.contains_key(nth(1, ins)))) &&
            (!(ren_m.contains_key(nth(1, ins)))) &&
            (!(ren_m.contains_key(nth(2, ins)))) &&
            ((written & al_wrap((1 << (nth(2, ins) & 63)))) == 0)) {
            xa_be_a64_sw_scan_prefix_r6(r1, st, map_put(cs_copy_m, nth(1, ins), nth(2, ins)), ren_m, cons(ins, sunk_movs), (forbid_wm | al_wrap((1 << (nth(2, ins) & 63)))), written, dirty1617, def1617, nfr, join_lbl, jrev1, pfx_acc, has_real, best)
        } else {
            let pi = xa_be_a64_sw_pure_info(ins);
            if (pi.is_none() ||
                al_truthy(&(xa_be_a64_sw_raw1617_p(head(pi), def1617))) ||
                (!((head(pi) & (64768 & (536870911 ^ written))) == 0)) ||
                (!(al_truthy(&(xa_be_a64_sw_cs_reads_ok_r6(head(pi), cs_copy_m, ren_m, 19)))))) {
                best
            } else {
                let rm = head(pi);
                let wm = tail(pi);
                if ((wm & forbid_wm) == 0) {
                    let rw = xa_be_a64_sw_subst_r6(ins, cs_copy_m, ren_m, -1);
                    let rm1 = xa_be_a64_sw_ren_del_dst(ins, wm, ren_m);
                    let d16 = (if (!((wm & 65536) == 0)) { 1 } else { 0 });
                    let d17 = (if (!((wm & 131072) == 0)) { 2 } else { 0 });
                    let nd = (dirty1617 | (d16 | d17));
                    let def1617n = xa_be_a64_sw_next_d1617(def1617, rm, wm);
                    xa_be_a64_sw_scan_prefix_r6(r1, st, cs_copy_m, rm1, sunk_movs, forbid_wm, (written | wm), nd, def1617n, nfr, join_lbl, jrev1, (if al_eq(rw, sym("drop")) { pfx_acc } else { cons(rw, pfx_acc) }), has_real, best)
                } else if ((pro_len >= 6) &&
                    (!(al_eq(op, sym("movk")))) &&
                    (!(al_eq(op, sym("ldp-off")))) &&
                    al_truthy(&({
                        let d = nth(1, ins);
                        ((((d >= 0) && (d <= 7)) || ((d >= 19) && (d <= 25))) && (!cs_copy_m.contains_key(d)))
                    }))) {
                    let d = nth(1, ins);
                    let tr = if ren_m.contains_key(d) {
                        ren_m.get(d)
                    } else {
                        xa_be_a64_sw_pick_ren(vec![10, 11, 12, 13, 14, 15, 8], (written | forbid_wm))
                    };
                    if (tr < 0) {
                        best
                    } else {
                        let rw = xa_be_a64_sw_subst_r6(ins, cs_copy_m, ren_m, tr);
                        let tbit = al_wrap((1 << (tr & 63)));
                        xa_be_a64_sw_scan_prefix_r6(r1, st, cs_copy_m, map_put(ren_m, d, tr), sunk_movs, (forbid_wm | tbit), (written | tbit), dirty1617, def1617, nfr, join_lbl, jrev1, (if al_eq(rw, sym("drop")) { pfx_acc } else { cons(rw, pfx_acc) }), has_real, best)
                    }
                } else {
                    best
                }
            }
        }
    }
}

/// Emit flat guard-branch steps `(list chk-rw br-rw direct-stub)` for an `'exit2` block (strictly tail-recursive).
pub fn xa_be_a64_sw_emit_flat_steps(steps: Val, cmod: Val, body_acc: Val, stubs_acc: Val) -> Val {
    if steps.is_none() {
        vec![body_acc, stubs_acc, cmod]
    } else {
        let st = head(steps);
        let lp = xa_cmod_label(".Lsw_", cmod);
        let tlbl = head(lp);
        let sa1 = xa_rev_prepend(nth(2, st), cons(vec![sym("lbl"), tlbl], stubs_acc));
        xa_be_a64_sw_emit_flat_steps(tail(steps), tail(lp), cons(xa_be_a64_sw_retarget_br(nth(1, st), tlbl), xa_rev_prepend(nth(0, st), body_acc)), sa1)
    }
}

/// Emit guard-branch steps `(list chk-rw br-rw target-stub)` for `'exit2` / `'inv-split` with stub deduplication.
pub fn xa_be_a64_sw_emit_steps(steps: Val, pro: Val, cmod: Val, seen_m: Val, body_acc: Val, stubs_acc: Val) -> Val {
    if steps.is_none() {
        vec![body_acc, stubs_acc, cmod]
    } else {
        let st = head(steps);
        let chk = nth(0, st);
        let br_ins = nth(1, st);
        let tstub = nth(2, st);
        if seen_m.contains_key(tstub) {
            xa_be_a64_sw_emit_steps(tail(steps), pro, cmod, seen_m, cons(xa_be_a64_sw_retarget_br(br_ins, seen_m.get(tstub)), xa_rev_prepend(chk, body_acc)), stubs_acc)
        } else {
            let lp = xa_cmod_label(".Lsw_", cmod);
            let tlbl = head(lp);
            let cmod1 = tail(lp);
            let seen1 = map_put(seen_m, tstub, tlbl);
            if (pairp(tstub) && al_eq(head(tstub), sym("exit2"))) {
                let sub = xa_be_a64_sw_emit_flat_steps(nth(1, tstub), cmod1, vec![vec![sym("lbl"), tlbl]], stubs_acc);
                let st1 = xa_rev_prepend(nth(2, tstub), nth(0, sub));
                let sa1 = xa_append_fast(st1, nth(1, sub));
                xa_be_a64_sw_emit_steps(tail(steps), pro, nth(2, sub), seen1, cons(xa_be_a64_sw_retarget_br(br_ins, tlbl), xa_rev_prepend(chk, body_acc)), sa1)
            } else {
                let sa1 = xa_rev_prepend(tstub, cons(vec![sym("lbl"), tlbl], stubs_acc));
                xa_be_a64_sw_emit_steps(tail(steps), pro, cmod1, seen1, cons(xa_be_a64_sw_retarget_br(br_ins, tlbl), xa_rev_prepend(chk, body_acc)), sa1)
            }
        }
    }
}

/// Replace the branch target label in a conditional branch instruction (`bcond`/`cbz`/`cbnz`/`tbz`/`tbnz`).
pub fn xa_be_a64_sw_retarget_br(br_ins: Val, new_lbl: Val) -> Val {
    let __xar_case_k = head(br_ins);
    if __xar_case_k == sym("bcond") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") {
        vec![head(br_ins), nth(1, br_ins), new_lbl]
    } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
        vec![head(br_ins), nth(1, br_ins), nth(2, br_ins), new_lbl]
    } else {
        br_ins
    }
}

/// Return the 128-bit half vector type for a 32-byte vector type `(vec E 2*N)`, or nil for any other type.
// local
fn xa_be_a64_w256_half_ty(ty: Val) -> Val {
    if (pairp(ty) && al_eq(head(ty), sym("vec"))) {
        let vi = xa_be_a64_vec_info(ty);
        let n = nth(1, vi);
        if ((nth(3, vi) == 32) && (n >= 2) && ((n & 1) == 0)) {
            vec![sym("vec"), nth(0, vi), (n >> 1)]
        } else {
            None
        }
    } else {
        None
    }
}

/// True when `op` is a binary vector opcode legalized lane-wise by splitting into two 128-bit NEON ops.
// local
fn xa_be_a64_w256_bin_p(op: Val) -> Val {
    (
        (op == "v.add") ||
        (
            (op == "v.sub") ||
            (
                (op == "v.mul") ||
                (
                    (op == "v.div") ||
                    (
                        (op == "v.xor") ||
                        ((op == "v.or") || ((op == "v.and") || ((op == "v.min") || (op == "v.max"))))
                    )
                )
            )
        )
    )
}

/// True when no block parameter in `ps` carries a vector type wider than 16 bytes.
// local
fn xa_be_a64_w256_params_ok_p(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if al_truthy(&(xa_be_a64_v_wide_ty_p(nth(1, head(ps))))) {
        None
    } else {
        xa_be_a64_w256_params_ok_p(tail(ps))
    }
}

/// True when all operands `ops` (flattened through `blk-ref` and `sw-arm`) are non-wide (`<= 16B` type).
// local
fn xa_be_a64_w256_ops_narrow_p(ops: Val, valtbl: Val) -> Val {
    if (!pairp(ops)) {
        true
    } else {
        let op = head(ops);
        let tag = (if pairp(op) { xa_air_v_op_tag(op) } else { None });
        if (al_eq(tag, sym("imm-type")) && al_truthy(&(xa_be_a64_v_wide_ty_p(xa_air_v_op_arg1(op))))) {
            None
        } else if (al_eq(tag, sym("var")) && al_truthy(&(xa_be_a64_v_wide_ty_p(xa_air_v_op_type(op, valtbl))))) {
            None
        } else if al_eq(tag, sym("blk-ref")) {
            xa_be_a64_w256_ops_narrow_p(append(nth(2, op), tail(ops)), valtbl)
        } else if al_eq(tag, sym("sw-arm")) {
            xa_be_a64_w256_ops_narrow_p(cons(nth(2, op), tail(ops)), valtbl)
        } else {
            xa_be_a64_w256_ops_narrow_p(tail(ops), valtbl)
        }
    }
}

/// True when operand `op` is a variable whose declared type in `valtbl` equals `ty`.
// local
fn xa_be_a64_w256_var_ty_p(op: Val, ty: Val, valtbl: Val) -> Val {
    if pairp(op) {
        if al_eq(xa_air_v_op_tag(op), sym("var")) {
            xa_air_type_eq_p(xa_air_v_op_type(op, valtbl), ty)
        } else {
            None
        }
    } else {
        None
    }
}

/// True when instruction `ins` either uses no wide vector or is a legalizable 32-byte vector instruction.
// local
fn xa_be_a64_w256_inst_ok_p(ins: Val, valtbl: Val) -> Val {
    let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    let ds = xa_air_inst_dsts(ins);
    let args = xa_air_inst_args(ins);
    let d0 = (if (pairp(ds) && tail(ds).is_none()) { head(ds) } else { None });
    let dty = (if d0.is_none() { None } else { xa_air_v_dst_type(d0) });
    let has_w = al_or(xa_be_a64_v_wide_ty_p(dty), || xa_be_a64_v_wide_ops_p(args, valtbl));
    if (op == "v.zeroupper") {
        (ds.is_none() && args.is_none())
    } else if (!al_truthy(&(has_w))) {
        true
    } else if (op == "v.broadcast") {
        let hty = xa_be_a64_w256_half_ty(dty);
        let has_t = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let rem = (if al_truthy(&(has_t)) { tail(args) } else { args });
        (
            (!hty.is_none()) &&
            ((xa_list_len(rem) == 1) && (!(al_truthy(&(xa_be_a64_v_wide_ops_p(rem, valtbl))))))
        )
    } else if (op == "v.load") {
        let hty = xa_be_a64_w256_half_ty(dty);
        let has_t = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let rem = (if al_truthy(&(has_t)) { tail(args) } else { args });
        (
            (!hty.is_none()) &&
            ((xa_list_len(rem) == 2) && (!(al_truthy(&(xa_be_a64_v_wide_ops_p(rem, valtbl))))))
        )
    } else if (op == "v.store") {
        let has_t = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let rem = (if al_truthy(&(has_t)) { tail(args) } else { args });
        let vty = (if al_truthy(&(has_t)) { xa_air_v_op_arg1(head(args)) } else { (if (xa_list_len(rem) >= 3) { xa_air_v_op_type(nth(2, rem), valtbl) } else { None }) });
        if ds.is_none() {
            if (!xa_be_a64_w256_half_ty(vty).is_none()) {
                if (xa_list_len(rem) == 3) {
                    if al_truthy(&(xa_be_a64_w256_var_ty_p(nth(2, rem), vty, valtbl))) {
                        (!(al_truthy(&(xa_be_a64_v_wide_ops_p(vec![nth(0, rem), nth(1, rem)], valtbl)))))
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
    } else if (op == "v.sqrt") {
        if (!xa_be_a64_w256_half_ty(dty).is_none()) {
            if (xa_list_len(args) == 1) {
                xa_be_a64_w256_var_ty_p(nth(0, args), dty, valtbl)
            } else {
                None
            }
        } else {
            None
        }
    } else if al_truthy(&(xa_be_a64_w256_bin_p(op))) {
        if (!xa_be_a64_w256_half_ty(dty).is_none()) {
            if (xa_list_len(args) == 2) {
                if al_truthy(&(xa_be_a64_w256_var_ty_p(nth(0, args), dty, valtbl))) {
                    xa_be_a64_w256_var_ty_p(nth(1, args), dty, valtbl)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else if (op == "v.fma") {
        if (!xa_be_a64_w256_half_ty(dty).is_none()) {
            if (xa_list_len(args) == 3) {
                if al_truthy(&(xa_be_a64_w256_var_ty_p(nth(0, args), dty, valtbl))) {
                    if al_truthy(&(xa_be_a64_w256_var_ty_p(nth(1, args), dty, valtbl))) {
                        xa_be_a64_w256_var_ty_p(nth(2, args), dty, valtbl)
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

/// Validate instructions `insts[i..n)` of one block for 256->2x128 legalization.
// local
fn xa_be_a64_w256_insts_ok_p(insts: Val, i: i64, n: i64, valtbl: Val) -> Val {
    if (i >= n) {
        true
    } else if al_truthy(&(xa_be_a64_w256_inst_ok_p(al_vec_ref(insts, i), valtbl))) {
        xa_be_a64_w256_insts_ok_p(insts, al_wrap((i + 1)), n, valtbl)
    } else {
        None
    }
}

/// Validate all blocks `blocks[b..nb)` have narrow params/terminators and only legalizable 32-byte vector ops.
// local
fn xa_be_a64_w256_blks_ok_p(blocks: Val, b: i64, nb: i64, valtbl: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        if (al_truthy(&(xa_be_a64_w256_params_ok_p(xa_air_blk_params(blk)))) &&
            al_truthy(&(xa_be_a64_w256_insts_ok_p(insts, 0, insts.len(), valtbl))) &&
            (term.is_none() || al_truthy(&(xa_be_a64_w256_ops_narrow_p(xa_air_term_args(term), valtbl))))) {
            xa_be_a64_w256_blks_ok_p(blocks, al_wrap((b + 1)), nb, valtbl)
        } else {
            None
        }
    }
}

/// Return the upper-bound operand `lim` of the last `l.le` comparison in vector header `blk`, or nil.
// local
fn xa_be_a64_w256_hdr_lim(insts: Val, i: i64, n: i64, found: Val) -> Val {
    if (i >= n) {
        found
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let args = xa_air_inst_args(ins);
        xa_be_a64_w256_hdr_lim(insts, al_wrap((i + 1)), n, (if ((op == "l.le") && (xa_list_len(args) == 2)) { nth(1, args) } else { found }))
    }
}

/// True when two parameter lists have the exact same length and element-wise types.
// local
fn xa_be_a64_w256_ptys_eq_p(p1: Val, p2: Val) -> Val {
    if (p1.is_none() && p2.is_none()) {
        true
    } else if (p1.is_none() || p2.is_none()) {
        None
    } else if al_truthy(&(xa_air_type_eq_p(nth(1, head(p1)), nth(1, head(p2))))) {
        xa_be_a64_w256_ptys_eq_p(tail(p1), tail(p2))
    } else {
        None
    }
}

/// True when `vz` holds at most one `v.zeroupper` instruction and no other instruction.
// local
fn xa_be_a64_w256_vz_insts_p(insts: Val) -> Val {
    let n = insts.len();
    ((n == 0) || ((n == 1) && (xa_air_opt_licm_opstr(xa_air_inst_op(insts[0])) == "v.zeroupper")))
}

/// Extract the single target `(name . args)` of a `jump` terminator, or nil.
// local
fn xa_be_a64_w256_jmp_ref(blk: Val) -> Val {
    let term = xa_air_blk_term(blk);
    let args = (if term.is_none() { None } else { xa_air_term_args(term) });
    if ((!term.is_none()) &&
        (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "jump") &&
        (xa_list_len(args) == 1) &&
        al_truthy(&(xa_air_opt_loop_ref_p(head(args))))) {
        cons(nth(1, head(args)), nth(2, head(args)))
    } else {
        None
    }
}

/// True when `h2i`'s predecessors in `preds-m` are strictly `b` and at most `h2`'s single loop body `b2i`.
// local
fn xa_be_a64_w256_h2_preds_ok_p(h2i: i64, b: i64, blocks: Val, blkidx: Val, preds_m: Val) -> Val {
    let h2 = al_vec_ref(blocks, h2i);
    let t2 = xa_air_blk_term(h2);
    let a2 = (if t2.is_none() { None } else { xa_air_term_args(t2) });
    let b2i = if ((!t2.is_none()) &&
            (xa_air_opt_licm_opstr(xa_air_term_op(t2)) == "br") &&
            (xa_list_len(a2) == 3) &&
            al_truthy(&(xa_air_opt_loop_ref_p(nth(1, a2))))) {
        blkidx.get(nth(1, nth(1, a2)))
    } else {
        None
    };
    let ps = preds_m.get(h2i);
    ((ps == vec![b]) || (numberp(b2i) && ((ps == vec![b, b2i]) || (ps == vec![b2i, b]))))
}

/// Position index of operand `op` in header-parameter variable list `vars`, or -1 when absent.
// local
fn xa_be_a64_w256_var_idx(op: Val, vars: Val, k: i64) -> Val {
    if vars.is_none() {
        -1
    } else if (op == head(vars)) {
        k
    } else {
        xa_be_a64_w256_var_idx(op, tail(vars), al_wrap((k + 1)))
    }
}

/// True when exit argument lists `as4` and `as2` pass the same header-parameter slots (position-by-position)
/// or the same outside invariant operands to their shared remainder block.
// local
fn xa_be_a64_w256_exits_match_p(as4: Val, as2: Val, h4vs: Val, h2vs: Val) -> Val {
    if (as4.is_none() && as2.is_none()) {
        true
    } else if (as4.is_none() || as2.is_none()) {
        None
    } else {
        let p4 = xa_be_a64_w256_var_idx(head(as4), h4vs, 0);
        let p2 = xa_be_a64_w256_var_idx(head(as2), h2vs, 0);
        if al_truthy(&((if ((p4 >= 0) || (p2 >= 0)) { (p4 == p2) } else { (head(as4) == head(as2)) }))) {
            xa_be_a64_w256_exits_match_p(tail(as4), tail(as2), h4vs, h2vs)
        } else {
            None
        }
    }
}

/// Build renaming map `old-param-name -> (var new-param-name)` across parallel parameter lists `ps1` and `ps2`.
// local
fn xa_be_a64_w256_param_vren(ps1: Val, ps2: Val, m: Val) -> Val {
    if (ps1.is_none() || ps2.is_none()) {
        m
    } else {
        xa_be_a64_w256_param_vren(tail(ps1), tail(ps2), map_put(m, xa_air_v_param_name(head(ps1)), vec![sym("var"), xa_air_v_param_name(head(ps2))]))
    }
}

/// True when `h4`'s parameter facts cover `h2`'s parameter facts (modulo `h2 -> h4` parameter renaming).
// local
fn xa_be_a64_w256_pfacts_ok_p(p4s: Val, p2s: Val, vren: Val) -> Val {
    if (p4s.is_none() && p2s.is_none()) {
        true
    } else if (p4s.is_none() || p2s.is_none()) {
        None
    } else {
        let f4 = xa_air_v_param_facts(head(p4s));
        let f2 = xa_air_opt_bw_ren_facts(xa_air_v_param_facts(head(p2s)), vren, None);
        if al_truthy(&(xa_air_opt_licm_facts_sub_p(f2, f4))) {
            xa_be_a64_w256_pfacts_ok_p(tail(p4s), tail(p2s), vren)
        } else {
            None
        }
    }
}

/// Remove `"lv-avx2"` from block attribute list `attrs`, preserving any other attributes.
// local
fn xa_be_a64_w256_drop_avx2_attr(attrs: Val, acc: Val) -> Val {
    if attrs.is_none() {
        reverse(acc)
    } else if (head(attrs) == "lv-avx2") {
        xa_be_a64_w256_drop_avx2_attr(tail(attrs), acc)
    } else {
        xa_be_a64_w256_drop_avx2_attr(tail(attrs), cons(head(attrs), acc))
    }
}

/// Validate one `lv-avx2` select block `b` (either preheader-based `p4`/`p2` or CFG-threaded directly to `h4`/`h2`):
/// returns `(list b ent4 p2i h2i vzi h0nm hv h4vars mode)` (`mode`: `'direct`, `'pre2`, or `'hdr2`) or nil.
// local
fn xa_be_a64_w256_one_sel(b: i64, blocks: Val, blkidx: Val, preds_m: Val) -> Val {
    let blk = al_vec_ref(blocks, b);
    let term = xa_air_blk_term(blk);
    let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
    let ok0 = if (!term.is_none()) {
        if (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "br") {
            if (xa_list_len(targs) == 3) {
                if al_truthy(&(xa_air_opt_loop_ref_p(nth(1, targs)))) {
                    xa_air_opt_loop_ref_p(nth(2, targs))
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
    let t1i = (if al_truthy(&(ok0)) { blkidx.get(nth(1, nth(1, targs))) } else { None });
    let t2i = (if al_truthy(&(ok0)) { blkidx.get(nth(1, nth(2, targs))) } else { None });
    if (!(numberp(t1i) && numberp(t2i) && (!(t1i == t2i)))) {
        None
    } else {
        let a1 = nth(2, nth(1, targs));
        let a2 = nth(2, nth(2, targs));
        let b1 = al_vec_ref(blocks, t1i);
        let b2 = al_vec_ref(blocks, t2i);
        let pre_p = (
            a1.is_none() &&
            (
                a2.is_none() &&
                (
                    xa_air_blk_params(b1).is_none() &&
                    (xa_air_blk_params(b2).is_none() && (preds_m.get(t2i) == vec![b]))
                )
            )
        );
        let j4 = (if al_truthy(&(pre_p)) { xa_be_a64_w256_jmp_ref(b1) } else { None });
        let j2 = (if al_truthy(&(pre_p)) { xa_be_a64_w256_jmp_ref(b2) } else { None });
        let thr_p = if (!al_truthy(&(pre_p))) {
            if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(b1), "loop-header"))) {
                if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(b2), "loop-header"))) {
                    xa_be_a64_w256_h2_preds_ok_p(t2i, b, blocks, blkidx, preds_m)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let h4i = (if (!j4.is_none()) { blkidx.get(head(j4)) } else { (if al_truthy(&(thr_p)) { t1i } else { None }) });
        let h2i = (if (!j2.is_none()) { blkidx.get(head(j2)) } else { (if al_truthy(&(thr_p)) { t2i } else { None }) });
        let e4 = (if (!j4.is_none()) { tail(j4) } else { (if al_truthy(&(thr_p)) { a1 } else { None }) });
        let e2 = (if (!j2.is_none()) { tail(j2) } else { (if al_truthy(&(thr_p)) { a2 } else { None }) });
        let h4 = (if (numberp(h4i) && numberp(h2i) && (!(h4i == h2i))) { al_vec_ref(blocks, h4i) } else { None });
        let h2 = (if h4.is_none() { None } else { al_vec_ref(blocks, h2i) });
        let ht = (if h4.is_none() { None } else { xa_air_blk_term(h4) });
        let ha = (if ht.is_none() { None } else { xa_air_term_args(ht) });
        let ht2 = (if h2.is_none() { None } else { xa_air_blk_term(h2) });
        let ha2 = (if ht2.is_none() { None } else { xa_air_term_args(ht2) });
        let ex2 = if ((!ht2.is_none()) &&
                (xa_air_opt_licm_opstr(xa_air_term_op(ht2)) == "br") &&
                (xa_list_len(ha2) == 3) &&
                al_truthy(&(xa_air_opt_loop_ref_p(nth(2, ha2))))) {
            nth(2, ha2)
        } else {
            None
        };
        let vzi = if ((!ht.is_none()) &&
                (xa_air_opt_licm_opstr(xa_air_term_op(ht)) == "br") &&
                (xa_list_len(ha) == 3) &&
                al_truthy(&(xa_air_opt_loop_ref_p(nth(2, ha)))) &&
                (nth(2, nth(2, ha))).is_none()) {
            blkidx.get(nth(1, nth(2, ha)))
        } else {
            None
        };
        let vz = (if (numberp(vzi) && (preds_m.get(vzi) == vec![h4i])) { al_vec_ref(blocks, vzi) } else { None });
        let jvz = if ((!vz.is_none()) &&
                xa_air_blk_params(vz).is_none() &&
                al_truthy(&(xa_be_a64_w256_vz_insts_p(xa_air_blk_insts(vz))))) {
            xa_be_a64_w256_jmp_ref(vz)
        } else {
            None
        };
        if (h2.is_none() || jvz.is_none()) {
            None
        } else {
            let lim4 = xa_be_a64_w256_hdr_lim(xa_air_blk_insts(h4), 0, xa_air_blk_insts(h4).len(), None);
            let lim2 = xa_be_a64_w256_hdr_lim(xa_air_blk_insts(h2), 0, xa_air_blk_insts(h2).len(), None);
            let same_lim = ((!lim4.is_none()) && (lim4 == lim2));
            let h4ps = xa_air_blk_params(h4);
            let h2ps = xa_air_blk_params(h2);
            let h4vs = xa_air_opt_loop_param_vars(h4ps, None);
            let h2vs = xa_air_opt_loop_param_vars(h2ps, None);
            let ex_ok = if (!ex2.is_none()) {
                if (head(jvz) == nth(1, ex2)) {
                    xa_be_a64_w256_exits_match_p(tail(jvz), nth(2, ex2), h4vs, h2vs)
                } else {
                    None
                }
            } else {
                None
            };
            let chain_ok = if al_truthy(&(ex_ok)) {
                if (e4 == e2) {
                    if al_truthy(&(xa_be_a64_w256_ptys_eq_p(h4ps, h2ps))) {
                        xa_be_a64_w256_pfacts_ok_p(h4ps, h2ps, xa_be_a64_w256_param_vren(h2ps, h4ps, HashMap::new()))
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            };
            let ent4 = nth(1, targs);
            if al_truthy(&(same_lim)) {
                vec![
                    b,
                    ent4,
                    (if al_truthy(&(pre_p)) { t2i } else { -1 }),
                    h2i,
                    vzi,
                    head(jvz),
                    tail(jvz),
                    h4vs,
                    sym("direct")
                ]
            } else if al_truthy(&(chain_ok)) {
                vec![
                    b,
                    ent4,
                    (if al_truthy(&(pre_p)) { t2i } else { -1 }),
                    h2i,
                    vzi,
                    head(jvz),
                    tail(jvz),
                    h4vs,
                    (if al_truthy(&(pre_p)) { sym("pre2") } else { sym("hdr2") })
                ]
            } else {
                None
            }
        }
    }
}

/// Collect validated `lv-avx2` select plans across `blocks[b..nb)`, returning `'bad` on any malformed select.
// local
fn xa_be_a64_w256_sels(blocks: Val, blkidx: Val, preds_m: Val, b: i64, nb: i64, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "lv-avx2"))) {
        let s = xa_be_a64_w256_one_sel(b, blocks, blkidx, preds_m);
        if s.is_none() {
            sym("bad")
        } else {
            xa_be_a64_w256_sels(blocks, blkidx, preds_m, al_wrap((b + 1)), nb, cons(s, acc))
        }
    } else {
        xa_be_a64_w256_sels(blocks, blkidx, preds_m, al_wrap((b + 1)), nb, acc)
    }
}

/// Apply the CFG updates for each validated select plan into `bmap` (id -> blk), returning `(bmap . taken)`.
// local
fn xa_be_a64_w256_apply_cfg(sels: Val, blocks: Val, valtbl: Val, bmap: Val, taken: Val) -> Val {
    if sels.is_none() {
        cons(bmap, taken)
    } else {
        let s = head(sels);
        let b = nth(0, s);
        let ent4 = nth(1, s);
        let p2i = nth(2, s);
        let h2i = nth(3, s);
        let vzi = nth(4, s);
        let h0nm = nth(5, s);
        let hv = nth(6, s);
        let h4vs = nth(7, s);
        let mode = nth(8, s);
        let sblk = al_vec_ref(blocks, b);
        let h2blk = al_vec_ref(blocks, h2i);
        let h2nm = xa_air_blk_name(h2blk);
        let vzblk = al_vec_ref(blocks, vzi);
        let nsblk = xa_air_mk_blk(
            xa_air_blk_id(sblk),
            xa_air_blk_name(sblk),
            xa_air_blk_params(sblk),
            xa_air_blk_insts(sblk),
            xa_air_opt_loop_jump(ent4),
            xa_be_a64_w256_drop_avx2_attr(xa_air_blk_attrs(sblk), None)
        );
        let vref = (if al_eq(mode, sym("pre2")) { vec![sym("blk-ref"), xa_air_blk_name(al_vec_ref(blocks, p2i)), h4vs] } else { (if al_eq(mode, sym("hdr2")) { vec![sym("blk-ref"), h2nm, h4vs] } else { vec![sym("blk-ref"), h0nm, hv] }) });
        let nvz = xa_air_mk_blk(
            xa_air_blk_id(vzblk),
            xa_air_blk_name(vzblk),
            None,
            vec![],
            xa_air_opt_loop_jump(vref),
            xa_air_blk_attrs(vzblk)
        );
        let bm1 = map_put(map_put(bmap, b, nsblk), vzi, nvz);
        if (!(al_eq(mode, sym("pre2")))) {
            xa_be_a64_w256_apply_cfg(tail(sels), blocks, valtbl, bm1, taken)
        } else {
            let p2blk = al_vec_ref(blocks, p2i);
            let h2ps = xa_air_blk_params(h2blk);
            let rn = xa_be_a64_w256_fresh_params(h2ps, valtbl, taken, None);
            let p2ps = head(rn);
            let p2vs = xa_air_opt_loop_param_vars(p2ps, None);
            let np2 = xa_air_mk_blk(
                xa_air_blk_id(p2blk),
                xa_air_blk_name(p2blk),
                p2ps,
                xa_air_blk_insts(p2blk),
                xa_air_opt_loop_jump(vec![sym("blk-ref"), h2nm, p2vs]),
                xa_air_blk_attrs(p2blk)
            );
            xa_be_a64_w256_apply_cfg(tail(sels), blocks, valtbl, map_put(bm1, p2i, np2), tail(rn))
        }
    }
}

/// Allocate fresh parameter names matching parameter list `ps`, renaming intra-list `len-of` facts: returns `(new-params . taken)`.
// local
fn xa_be_a64_w256_fresh_params(ps: Val, valtbl: Val, taken: Val, acc: Val) -> Val {
    let r = xa_be_a64_w256_fresh_names(ps, valtbl, taken, HashMap::new(), None);
    let vren = nth(0, r);
    let rps = xa_air_opt_bw_ren_defs(ps, vren, None);
    cons(rps, nth(1, r))
}

/// Allocate one fresh `a64w_p_*` name per param in `ps`, populating `vren` (`old -> (var new)`): returns `(vren taken)`.
// local
fn xa_be_a64_w256_fresh_names(ps: Val, valtbl: Val, taken: Val, vren: Val, acc: Val) -> Val {
    if ps.is_none() {
        vec![vren, taken]
    } else {
        let p = head(ps);
        let nm = xa_air_opt_licm_fresh("a64w_p", "_", 0, valtbl, taken);
        xa_be_a64_w256_fresh_names(tail(ps), valtbl, map_put(taken, nm, true), map_put(vren, xa_air_v_param_name(p), vec![sym("var"), nm]), cons(nm, acc))
    }
}

/// Emit or reuse `off + 16` for a paired 128-bit load/store: returns `(list off2 insts-rev offm taken)`.
// local
fn xa_be_a64_w256_off16(off: Val, valtbl: Val, insts_rev: Val, offm: Val, taken: Val) -> Val {
    if (pairp(off) && al_eq(xa_air_v_op_tag(off), sym("imm-i"))) {
        vec![vec![sym("imm-i"), al_wrap((xa_air_v_op_arg1(off) + 16))], insts_rev, offm, taken]
    } else if offm.contains_key(off.to_string()) {
        vec![offm.get(off.to_string()), insts_rev, offm, taken]
    } else {
        let nm = xa_air_opt_licm_fresh("a64w_o", "_", 0, valtbl, taken);
        let op = vec![sym("var"), nm];
        let ins = xa_air_mk_inst(vec![vec![nm, "i64"]], "l.add", vec![off, vec![sym("imm-i"), 16]], None, None, None);
        vec![op, cons(ins, insts_rev), map_put(offm, off.to_string(), op), map_put(taken, nm, true)]
    }
}

/// Lookup wide variable pair `(lo . hi)` in `wmap` for operand `op`, or nil if missing.
// local
fn xa_be_a64_w256_get(op: Val, wmap: Val) -> Val {
    if (pairp(op) && al_eq(xa_air_v_op_tag(op), sym("var")) && wmap.contains_key(xa_air_v_op_arg1(op))) {
        wmap.get(xa_air_v_op_arg1(op))
    } else {
        None
    }
}

/// Split one instruction `ins` into 128-bit NEON equivalents: returns `(list insts-rev wmap offm taken)` or nil.
// local
fn xa_be_a64_w256_split_one(ins: Val, valtbl: Val, insts_rev: Val, wmap: Val, offm: Val, taken: Val) -> Val {
    let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    let ds = xa_air_inst_dsts(ins);
    let args = xa_air_inst_args(ins);
    let d0 = (if pairp(ds) { head(ds) } else { None });
    let dnm = (if d0.is_none() { "" } else { xa_air_v_dst_name(d0) });
    let dty = (if d0.is_none() { None } else { xa_air_v_dst_type(d0) });
    let has_w = al_or(xa_be_a64_v_wide_ty_p(dty), || xa_be_a64_v_wide_ops_p(args, valtbl));
    if (op == "v.zeroupper") {
        vec![insts_rev, wmap, offm, taken]
    } else if (!al_truthy(&(has_w))) {
        vec![cons(ins, insts_rev), wmap, offm, taken]
    } else if (op == "v.broadcast") {
        let hty = xa_be_a64_w256_half_ty(dty);
        let has_t = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let src = (if al_truthy(&(has_t)) { nth(1, args) } else { head(args) });
        let n0 = xa_air_opt_licm_fresh("a64w_b", "_", 0, valtbl, taken);
        let i0 = xa_air_mk_inst(
            vec![vec![n0, hty]],
            "v.broadcast",
            vec![vec![sym("imm-type"), hty], src],
            None,
            None,
            None
        );
        let v0 = vec![sym("var"), n0];
        vec![cons(i0, insts_rev), map_put(wmap, dnm, cons(v0, v0)), offm, map_put(taken, n0, true)]
    } else if (op == "v.load") {
        let hty = xa_be_a64_w256_half_ty(dty);
        let has_t = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let rem = (if al_truthy(&(has_t)) { tail(args) } else { args });
        let base = nth(0, rem);
        let off = nth(1, rem);
        let o16 = xa_be_a64_w256_off16(off, valtbl, insts_rev, offm, taken);
        let n0 = xa_air_opt_licm_fresh("a64w_l", "_", 0, valtbl, nth(3, o16));
        let t1 = map_put(nth(3, o16), n0, true);
        let n1 = xa_air_opt_licm_fresh("a64w_h", "_", 0, valtbl, t1);
        let i0 = xa_air_mk_inst(
            vec![vec![n0, hty]],
            "v.load",
            vec![vec![sym("imm-type"), hty], base, off],
            None,
            None,
            None
        );
        let i1 = xa_air_mk_inst(
            vec![vec![n1, hty]],
            "v.load",
            vec![vec![sym("imm-type"), hty], base, nth(0, o16)],
            None,
            None,
            None
        );
        vec![
            cons(i1, cons(i0, nth(1, o16))),
            map_put(wmap, dnm, cons(vec![sym("var"), n0], vec![sym("var"), n1])),
            nth(2, o16),
            map_put(t1, n1, true)
        ]
    } else if (op == "v.store") {
        let has_t = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let rem = (if al_truthy(&(has_t)) { tail(args) } else { args });
        let vty = if al_truthy(&(has_t)) {
            xa_air_v_op_arg1(head(args))
        } else {
            xa_air_v_op_type(nth(2, rem), valtbl)
        };
        let hty = xa_be_a64_w256_half_ty(vty);
        let vh = xa_be_a64_w256_get(nth(2, rem), wmap);
        if vh.is_none() {
            None
        } else {
            let base = nth(0, rem);
            let off = nth(1, rem);
            let o16 = xa_be_a64_w256_off16(off, valtbl, insts_rev, offm, taken);
            let i0 = xa_air_mk_inst(
                None,
                "v.store",
                vec![vec![sym("imm-type"), hty], base, off, head(vh)],
                None,
                None,
                None
            );
            let i1 = xa_air_mk_inst(
                None,
                "v.store",
                vec![vec![sym("imm-type"), hty], base, nth(0, o16), tail(vh)],
                None,
                None,
                None
            );
            vec![cons(i1, cons(i0, nth(1, o16))), wmap, nth(2, o16), nth(3, o16)]
        }
    } else {
        xa_be_a64_w256_split_alu(op, dnm, dty, args, valtbl, insts_rev, wmap, offm, taken)
    }
}

/// Split a wide unary (`v.sqrt`), binary (`v.add`..`v.max`), or ternary (`v.fma`) op into two 128-bit NEON ops.
// local
fn xa_be_a64_w256_split_alu(op: Val, dnm: Val, dty: Val, args: Val, valtbl: Val, insts_rev: Val, wmap: Val, offm: Val, taken: Val) -> Val {
    let hty = xa_be_a64_w256_half_ty(dty);
    let a = xa_be_a64_w256_get(nth(0, args), wmap);
    let b = (if (xa_list_len(args) >= 2) { xa_be_a64_w256_get(nth(1, args), wmap) } else { None });
    let c = (if (xa_list_len(args) >= 3) { xa_be_a64_w256_get(nth(2, args), wmap) } else { None });
    let ok = (if (op == "v.sqrt") { (!a.is_none()) } else { (if (op == "v.fma") { ((!a.is_none()) && ((!b.is_none()) && (!c.is_none()))) } else { ((!a.is_none()) && (!b.is_none())) }) });
    if (hty.is_none() || (!al_truthy(&(ok)))) {
        None
    } else {
        let n0 = xa_air_opt_licm_fresh("a64w_l", "_", 0, valtbl, taken);
        let t1 = map_put(taken, n0, true);
        let n1 = xa_air_opt_licm_fresh("a64w_h", "_", 0, valtbl, t1);
        let a0 = (if (op == "v.sqrt") { vec![head(a)] } else { (if (op == "v.fma") { vec![head(a), head(b), head(c)] } else { vec![head(a), head(b)] }) });
        let a1 = (if (op == "v.sqrt") { vec![tail(a)] } else { (if (op == "v.fma") { vec![tail(a), tail(b), tail(c)] } else { vec![tail(a), tail(b)] }) });
        let i0 = xa_air_mk_inst(vec![vec![n0, hty]], op, a0, None, None, None);
        let i1 = xa_air_mk_inst(vec![vec![n1, hty]], op, a1, None, None, None);
        vec![
            cons(i1, cons(i0, insts_rev)),
            map_put(wmap, dnm, cons(vec![sym("var"), n0], vec![sym("var"), n1])),
            offm,
            map_put(t1, n1, true)
        ]
    }
}

/// Split instructions `insts[i..n)` of one block: returns `(list new-insts-vec wmap taken)` or nil.
// local
fn xa_be_a64_w256_split_insts(insts: Val, i: i64, n: i64, valtbl: Val, acc: Val, wmap: Val, offm: Val, taken: Val) -> Val {
    if (i >= n) {
        vec![xa_air_list_to_vec(reverse(acc)), wmap, taken]
    } else {
        let r = xa_be_a64_w256_split_one(al_vec_ref(insts, i), valtbl, acc, wmap, offm, taken);
        if r.is_none() {
            None
        } else {
            xa_be_a64_w256_split_insts(insts, al_wrap((i + 1)), n, valtbl, nth(0, r), nth(1, r), nth(2, r), nth(3, r))
        }
    }
}

/// Walk RPO block ids `rpo`, splitting all 256-bit instructions in each block into `bmap`: returns `bmap` or nil.
// local
fn xa_be_a64_w256_walk_rpo(rpo: Val, blocks: Val, valtbl: Val, bmap: Val, wmap: Val, taken: Val) -> Val {
    if rpo.is_none() {
        bmap
    } else {
        let bid = head(rpo);
        let blk = (if bmap.contains_key(bid) { bmap.get(bid) } else { al_vec_ref(blocks, bid) });
        let insts = xa_air_blk_insts(blk);
        let sr = xa_be_a64_w256_split_insts(insts, 0, insts.len(), valtbl, None, wmap, HashMap::new(), taken);
        if sr.is_none() {
            None
        } else {
            let nb = xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, sr),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            );
            xa_be_a64_w256_walk_rpo(tail(rpo), blocks, valtbl, map_put(bmap, bid, nb), nth(1, sr), nth(2, sr))
        }
    }
}

/// Materialize updated blocks `0..nb-1` from `bmap` (falling back to original `blocks`) as a list.
// local
fn xa_be_a64_w256_out_blks(blocks: Val, bmap: Val, b: i64, nb: i64, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        xa_be_a64_w256_out_blks(blocks, bmap, al_wrap((b + 1)), nb, cons((if bmap.contains_key(b) { bmap.get(b) } else { al_vec_ref(blocks, b) }), acc))
    }
}

/// True when any block in `blocks[b..nb)` still defines or uses a vector type wider than 16 bytes.
// local
fn xa_be_a64_w256_any_wide_p(blocks: Val, b: i64, nb: i64, valtbl: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        if ((!al_truthy(&(xa_be_a64_w256_params_ok_p(xa_air_blk_params(blk))))) ||
            al_truthy(&(xa_be_a64_w256_insts_any_wide_p(insts, 0, insts.len(), valtbl)))) {
            true
        } else {
            xa_be_a64_w256_any_wide_p(blocks, al_wrap((b + 1)), nb, valtbl)
        }
    }
}

/// True when any instruction in `insts[i..n)` still defines or uses a vector type wider than 16 bytes.
// local
fn xa_be_a64_w256_insts_any_wide_p(insts: Val, i: i64, n: i64, valtbl: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let dty = (if pairp(ds) { xa_air_v_dst_type(head(ds)) } else { None });
        if (al_truthy(&(xa_be_a64_v_wide_ty_p(dty))) ||
            al_truthy(&(xa_be_a64_v_wide_ops_p(xa_air_inst_args(ins), valtbl)))) {
            true
        } else {
            xa_be_a64_w256_insts_any_wide_p(insts, al_wrap((i + 1)), n, valtbl)
        }
    }
}

/// Legalize dual-width `lv-avx2` 256-bit vector arms in `fn` into unconditional 2x128-bit NEON loops (chaining to the
/// 128-bit tail arm when `lim4 < lim2`), or fall back to `xa-air-opt-lv-avx2-strip-fn` on any unsupported shape.
pub fn xa_be_a64_neon_w256_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_lv_avx2_p(fn_)))) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let blkidx = xa_air_fn_blkidx(fn_);
        let valtbl = xa_air_fn_valtbl(fn_);
        let pri = (if blkidx.is_none() { None } else { xa_air_opt_blks_pri(blocks, blkidx) });
        let sels = if ((!pri.is_none()) && al_truthy(&(xa_be_a64_w256_blks_ok_p(blocks, 0, nb, valtbl)))) {
            xa_be_a64_w256_sels(blocks, blkidx, nth(0, pri), 0, nb, None)
        } else {
            sym("bad")
        };
        if (al_eq(sels, sym("bad")) || sels.is_none()) {
            xa_air_opt_lv_avx2_strip_fn(fn_)
        } else {
            let rw = xa_air_opt_lv_avx2_names(blocks, 0, nb, HashMap::new());
            let cfg = xa_be_a64_w256_apply_cfg(sels, blocks, valtbl, HashMap::new(), HashMap::new());
            let bm2 = xa_be_a64_w256_walk_rpo(nth(1, pri), blocks, valtbl, head(cfg), HashMap::new(), tail(cfg));
            if bm2.is_none() {
                xa_air_opt_lv_avx2_strip_fn(fn_)
            } else {
                let f1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, xa_air_list_to_vec(xa_be_a64_w256_out_blks(blocks, bm2, 0, nb, None))));
                let b1 = xa_air_fn_blocks(f1);
                let n1 = b1.len();
                let f2 = xa_air_opt_rebuild_fn(
                    f1,
                    xa_air_list_to_vec(xa_air_opt_loop_dce_blks(b1, 0, n1, rw, xa_air_pwf_uses(b1, 0, n1, HashMap::new()), None))
                );
                let b2 = xa_air_fn_blocks(f2);
                if (al_truthy(&(xa_air_opt_loop_attr_any_p(b2, 0, b2.len(), "lv-avx2"))) ||
                    al_truthy(&(xa_be_a64_w256_any_wide_p(b2, 0, b2.len(), xa_air_fn_valtbl(f2))))) {
                    xa_air_opt_lv_avx2_strip_fn(fn_)
                } else {
                    f2
                }
            }
        }
    }
}

/// True when `ty` is `(vec f32 4)`.
// local
fn xa_be_a64_fq_vf32_p(ty: Val) -> Val {
    (
        pairp(ty) &&
        (al_eq(head(ty), sym("vec")) && (((nth(1, ty)).to_string() == "f32") && (nth(2, ty) == 4)))
    )
}

/// True when `op` is a scalar `f32` producer whose result cannot be an unquieted sNaN.
// local
fn xa_be_a64_fq_sf32_quiet_p(op: Val) -> Val {
    (
        (op == "l.cvt.f32.f64") ||
        (
            (op == "l.fadd") ||
            (
                (op == "l.fsub") ||
                (
                    (op == "l.fmul") ||
                    (
                        (op == "l.fdiv") ||
                        (
                            (op == "l.fsqrt") ||
                            ((op == "l.ffloor") || ((op == "l.fceil") || ((op == "l.ftrunc") || (op == "l.fma"))))
                        )
                    )
                )
            )
        )
    )
}

/// True when `op` is a `(vec f32 4)` op whose result cannot hold an unquieted sNaN.
// local
fn xa_be_a64_fq_vf32_quiet_p(op: Val) -> Val {
    (
        (op == "v.add") ||
        (
            (op == "v.sub") ||
            ((op == "v.mul") || ((op == "v.div") || ((op == "v.sqrt") || (op == "v.fma"))))
        )
    )
}

/// True when `op` is a `(vec f32 4)` binary op whose 2nd operand must be quieted for ARMv8 sNaN-priority parity.
// local
fn xa_be_a64_fq_bin_p(op: Val) -> Val {
    (
        (op == "v.add") ||
        (
            (op == "v.sub") ||
            ((op == "v.mul") || ((op == "v.div") || ((op == "v.min") || (op == "v.max"))))
        )
    )
}

/// Scan `insts[i..n)` collecting quiet scalar `f32` names in `sqm` and quiet `(vec f32 4)` names in `vqm`.
// local
fn xa_be_a64_fq_scan_insts(insts: Val, i: i64, n: i64, sqm: Val, vqm: Val) -> Val {
    if (i >= n) {
        cons(sqm, vqm)
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let d0 = (if (pairp(ds) && tail(ds).is_none()) { head(ds) } else { None });
        let op = (if d0.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_inst_op(ins)) });
        let dnm = (if d0.is_none() { "" } else { nth(0, d0) });
        let dty = (if d0.is_none() { None } else { xa_air_v_dst_type(d0) });
        let args = xa_air_inst_args(ins);
        let s1 = if ((dty == "f32") && al_truthy(&(xa_be_a64_fq_sf32_quiet_p(op)))) {
            map_put(sqm, dnm, true)
        } else {
            sqm
        };
        let v1 = (if (!al_truthy(&(xa_be_a64_fq_vf32_p(dty)))) { vqm } else { (if al_truthy(&(xa_be_a64_fq_vf32_quiet_p(op))) { map_put(vqm, dnm, true) } else { (if ((op == "v.broadcast") && pairp(args)) { {
            let src = (if al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) { nth(1, args) } else { head(args) });
            if (pairp(src) &&
                (al_eq(xa_air_v_op_tag(src), sym("imm-f")) ||
                    (al_eq(xa_air_v_op_tag(src), sym("var")) && s1.contains_key(nth(1, src))))) {
                map_put(vqm, dnm, true)
            } else {
                vqm
            }
        } } else { vqm }) }) });
        xa_be_a64_fq_scan_insts(insts, al_wrap((i + 1)), n, s1, v1)
    }
}

/// Scan all blocks `blocks[b..nb)` in order to build `(sqm . vqm)` of guaranteed-quiet `f32`/`(vec f32 4)` defs.
// local
fn xa_be_a64_fq_scan_blks(blocks: Val, b: i64, nb: i64, sqm: Val, vqm: Val) -> Val {
    if (b >= nb) {
        vqm
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        let r = xa_be_a64_fq_scan_insts(insts, 0, insts.len(), sqm, vqm);
        xa_be_a64_fq_scan_blks(blocks, al_wrap((b + 1)), nb, head(r), tail(r))
    }
}

/// True when operand `a` is already guaranteed quiet in `vqm`.
// local
fn xa_be_a64_fq_op_quiet_p(a: Val, vqm: Val) -> Val {
    (pairp(a) && (al_eq(xa_air_v_op_tag(a), sym("var")) && vqm.contains_key(nth(1, a))))
}

/// True when any instruction in `insts[i..n)` needs an `f32` operand quieted under `vqm`.
// local
fn xa_be_a64_fq_need_insts_p(insts: Val, i: i64, n: i64, vqm: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let dty = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_type(head(ds)) } else { None });
        let op = if al_truthy(&(xa_be_a64_fq_vf32_p(dty))) {
            xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        } else {
            ""
        };
        let args = xa_air_inst_args(ins);
        let hit = al_or(
            if al_truthy(&(xa_be_a64_fq_bin_p(op))) {
                ((xa_list_len(args) == 2) && (!(al_truthy(&(xa_be_a64_fq_op_quiet_p(nth(1, args), vqm))))))
            } else {
                None
            },
            || (
                (op == "v.fma") &&
                (
                    (xa_list_len(args) == 3) &&
                    (
                        (!(al_truthy(&(xa_be_a64_fq_op_quiet_p(nth(1, args), vqm))))) ||
                        (!(al_truthy(&(xa_be_a64_fq_op_quiet_p(nth(2, args), vqm)))))
                    )
                )
            )
        );
        if al_truthy(&(hit)) {
            true
        } else {
            xa_be_a64_fq_need_insts_p(insts, al_wrap((i + 1)), n, vqm)
        }
    }
}

/// Collect block ids in `blocks[b..nb)` that need `f32` operand quieting under `vqm`.
// local
fn xa_be_a64_fq_need_blks(blocks: Val, b: i64, nb: i64, vqm: Val, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_be_a64_fq_need_blks(blocks, al_wrap((b + 1)), nb, vqm, if al_truthy(&(xa_be_a64_fq_need_insts_p(insts, 0, insts.len(), vqm))) {
            cons(b, acc)
        } else {
            acc
        })
    }
}

/// Filter predecessor id `drop` out of predecessor list `ps`.
// local
fn xa_be_a64_fq_drop_pred(ps: Val, drop: i64, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else if (head(ps) == drop) {
        xa_be_a64_fq_drop_pred(tail(ps), drop, acc)
    } else {
        xa_be_a64_fq_drop_pred(tail(ps), drop, cons(head(ps), acc))
    }
}

/// Dominating call-free preheader id for loop body `b`, or `b` itself when `b` has no unique outside preheader.
// local
fn xa_be_a64_fq_pre_id(b: i64, preds_m: Val) -> Val {
    let ps = preds_m.get(b);
    if (pairp(ps) && tail(ps).is_none() && (!(head(ps) == b)) && (!(head(ps) == 0))) {
        let out = xa_be_a64_fq_drop_pred(preds_m.get(head(ps)), b, None);
        if (pairp(out) && tail(out).is_none() && (!(head(out) == b)) && (!(head(out) == head(ps)))) {
            head(out)
        } else {
            b
        }
    } else {
        b
    }
}

/// Build the 3 instructions materializing `(vec f32 4)` `-0.0f` broadcast: returns `(list var-op insts-list taken)`.
// local
fn xa_be_a64_fq_mk_nz(valtbl: Val, taken: Val) -> Val {
    let n0 = xa_air_opt_licm_fresh("fq_nz", "_", 0, valtbl, taken);
    let t0 = map_put(taken, n0, true);
    let n1 = xa_air_opt_licm_fresh("fq_nf", "_", 0, valtbl, t0);
    let t1 = map_put(t0, n1, true);
    let n2 = xa_air_opt_licm_fresh("fq_vnz", "_", 0, valtbl, t1);
    let t2 = map_put(t1, n2, true);
    let vty = vec![sym("vec"), "f32", 4];
    let i0 = xa_air_mk_inst(
        vec![vec![n0, "f64"]],
        "l.bitcast",
        vec![vec![sym("imm-type"), "f64"], vec![sym("imm-i"), -9223372036854775808]],
        None,
        None,
        None
    );
    let i1 = xa_air_mk_inst(vec![vec![n1, "f32"]], "l.cvt.f32.f64", vec![vec![sym("var"), n0]], None, None, None);
    let i2 = xa_air_mk_inst(
        vec![vec![n2, vty]],
        "v.broadcast",
        vec![vec![sym("imm-type"), vty], vec![sym("var"), n1]],
        None,
        None,
        None
    );
    vec![vec![sym("var"), n2], vec![i0, i1, i2], t2]
}

/// Quiet one `(vec f32 4)` operand `a` via `(v.add a vnz)` memoized in `bqm`: returns `(list opnd insts-rev bqm taken)`.
// local
fn xa_be_a64_fq_quiet_one(a: Val, vnz: Val, vqm: Val, valtbl: Val, acc: Val, bqm: Val, taken: Val) -> Val {
    if al_truthy(&(xa_be_a64_fq_op_quiet_p(a, vqm))) {
        vec![a, acc, bqm, taken]
    } else if (pairp(a) && al_eq(xa_air_v_op_tag(a), sym("var")) && bqm.contains_key(nth(1, a))) {
        vec![bqm.get(nth(1, a)), acc, bqm, taken]
    } else {
        let nm = xa_air_opt_licm_fresh("fq_v", "_", 0, valtbl, taken);
        let vo = vec![sym("var"), nm];
        let ins = xa_air_mk_inst(vec![vec![nm, vec![sym("vec"), "f32", 4]]], "v.add", vec![a, vnz], None, None, None);
        let bqm1 = if (pairp(a) && al_eq(xa_air_v_op_tag(a), sym("var"))) {
            map_put(bqm, nth(1, a), vo)
        } else {
            bqm
        };
        vec![vo, cons(ins, acc), bqm1, map_put(taken, nm, true)]
    }
}

/// Rewrite instructions `insts[i..n)` of one block using `-0.0f` vector `vnz`: returns `(list new-insts-list taken)`.
// local
fn xa_be_a64_fq_rw_insts(insts: Val, i: i64, n: i64, vnz: Val, vqm: Val, valtbl: Val, acc: Val, bqm: Val, taken: Val) -> Val {
    if (i >= n) {
        vec![reverse(acc), taken]
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let dty = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_type(head(ds)) } else { None });
        let op = if al_truthy(&(xa_be_a64_fq_vf32_p(dty))) {
            xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        } else {
            ""
        };
        let args = xa_air_inst_args(ins);
        if (al_truthy(&(xa_be_a64_fq_bin_p(op))) &&
            (xa_list_len(args) == 2) &&
            (!(al_truthy(&(xa_be_a64_fq_op_quiet_p(nth(1, args), vqm)))))) {
            let q1 = xa_be_a64_fq_quiet_one(nth(1, args), vnz, vqm, valtbl, acc, bqm, taken);
            let ni = xa_air_mk_inst(
                ds,
                op,
                vec![nth(0, args), nth(0, q1)],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            xa_be_a64_fq_rw_insts(insts, al_wrap((i + 1)), n, vnz, vqm, valtbl, cons(ni, nth(1, q1)), nth(2, q1), nth(3, q1))
        } else if ((op == "v.fma") &&
            (xa_list_len(args) == 3) &&
            ((!(al_truthy(&(xa_be_a64_fq_op_quiet_p(nth(1, args), vqm))))) ||
                (!(al_truthy(&(xa_be_a64_fq_op_quiet_p(nth(2, args), vqm))))))) {
            let q1 = xa_be_a64_fq_quiet_one(nth(1, args), vnz, vqm, valtbl, acc, bqm, taken);
            let q2 = xa_be_a64_fq_quiet_one(nth(2, args), vnz, vqm, valtbl, nth(1, q1), nth(2, q1), nth(3, q1));
            let ni = xa_air_mk_inst(
                ds,
                op,
                vec![nth(0, args), nth(0, q1), nth(0, q2)],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            xa_be_a64_fq_rw_insts(insts, al_wrap((i + 1)), n, vnz, vqm, valtbl, cons(ni, nth(1, q2)), nth(2, q2), nth(3, q2))
        } else {
            xa_be_a64_fq_rw_insts(insts, al_wrap((i + 1)), n, vnz, vqm, valtbl, cons(ins, acc), bqm, taken)
        }
    }
}

/// Apply `f32` operand quieting across all needed block ids `bids`, hoisting `-0.0f` into preheaders when possible.
// local
fn xa_be_a64_fq_apply(bids: Val, blocks: Val, preds_m: Val, vqm: Val, valtbl: Val, bmap: Val, pnz: Val, taken: Val) -> Val {
    if bids.is_none() {
        bmap
    } else {
        let bid = head(bids);
        let pid = xa_be_a64_fq_pre_id(bid, preds_m);
        let have = pnz.contains_key(pid);
        let mk = (if al_truthy(&(have)) { None } else { xa_be_a64_fq_mk_nz(valtbl, taken) });
        let vnz = (if al_truthy(&(have)) { pnz.get(pid) } else { nth(0, mk) });
        let t1 = (if al_truthy(&(have)) { taken } else { nth(2, mk) });
        let pnz1 = (if al_truthy(&(have)) { pnz } else { map_put(pnz, pid, vnz) });
        let bm1 = if (al_truthy(&(have)) || (pid == bid)) {
            bmap
        } else {
            {
                let pb = (if bmap.contains_key(pid) { bmap.get(pid) } else { al_vec_ref(blocks, pid) });
                let pis = xa_air_opt_vec_to_rev_list(xa_air_blk_insts(pb), 0, xa_air_blk_insts(pb).len(), None);
                let npi = xa_air_list_to_vec(append(reverse(pis), nth(1, mk)));
                map_put(bmap, pid, xa_air_mk_blk(
                    xa_air_blk_id(pb),
                    xa_air_blk_name(pb),
                    xa_air_blk_params(pb),
                    npi,
                    xa_air_blk_term(pb),
                    xa_air_blk_attrs(pb)
                ))
            }
        };
        let blk = (if bm1.contains_key(bid) { bm1.get(bid) } else { al_vec_ref(blocks, bid) });
        let insts = xa_air_blk_insts(blk);
        let rw = xa_be_a64_fq_rw_insts(insts, 0, insts.len(), vnz, vqm, valtbl, None, HashMap::new(), t1);
        let out_l = if ((!al_truthy(&(have))) && (pid == bid)) {
            append(nth(1, mk), nth(0, rw))
        } else {
            nth(0, rw)
        };
        let nb = xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_list_to_vec(out_l),
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
        );
        xa_be_a64_fq_apply(tail(bids), blocks, preds_m, vqm, valtbl, map_put(bm1, bid, nb), pnz1, nth(1, rw))
    }
}

/// AArch64-only pre-RA pass quieting non-quiet `(vec f32 4)` second/third operands (`v.add`/`v.sub`/`v.mul`/`v.min`/
/// `v.max`/`v.fma`) so `(qNaN, sNaN)` matches scalar widened `fcvt d, s` NaN priority bit-for-bit.
pub fn xa_be_a64_neon_f32_quiet_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let vqm = xa_be_a64_fq_scan_blks(blocks, 0, nb, HashMap::new(), HashMap::new());
    let bids = xa_be_a64_fq_need_blks(blocks, 0, nb, vqm, None);
    if bids.is_none() {
        fn_
    } else {
        let blkidx = xa_air_fn_blkidx(fn_);
        let pri = (if blkidx.is_none() { None } else { xa_air_opt_blks_pri(blocks, blkidx) });
        let preds_m = (if pri.is_none() { HashMap::new() } else { nth(0, pri) });
        let bmap = xa_be_a64_fq_apply(bids, blocks, preds_m, vqm, xa_air_fn_valtbl(fn_), HashMap::new(), HashMap::new(), HashMap::new());
        xa_air_opt_rebuild_fn(fn_, xa_air_list_to_vec(xa_be_a64_w256_out_blks(blocks, bmap, 0, nb, None)))
    }
}

