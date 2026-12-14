// [Alien pure view (rust) | 171 fns, 0 structs | 0 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Prescan `xs` for `(150 224 0)` MV-marker clears and absence of `h.catch.enter` (`(71 208 _)`) or raw TC-base
/// loads (`(70 _ 0)` which could indirectly alias `gs:[224]` through memory ops).
pub fn xa_be_x64_mv_prescan(xs: Val, cnt: Val) -> Val {
    if xs.is_none() {
        (cnt >= 1)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (((op == 71) && (nth(1, ins) == 208)) || ((op == 70) && (nth(2, ins) == 0))) {
            None
        } else if ((op == 150) && (nth(1, ins) == 224) && (nth(2, ins) == 0)) {
            xa_be_x64_mv_prescan(tail(xs), al_wrap((cnt + 1)))
        } else {
            xa_be_x64_mv_prescan(tail(xs), cnt)
        }
    }
}

/// True for direct calls whose entry cannot inspect the caller's `gs:[224]` MV marker: direct user functions
/// `"xfn_*"` plus an explicit fail-closed allowlist of live non-MV arithmetic/allocation/collection `rt_*` helpers.
pub fn xa_be_x64_mv_user_call_p(tgt: Val) -> Val {
    if stringp(tgt) {
        al_or(
            string_eq_at(tgt, 0, "xfn_"),
            || al_or(
                xa_be_x64_peep_rt_sv_p(tgt),
                || {
                    match tgt {
                        "rt_cmp_i" | "rt_alloc" | "rt_alloc_clo" | "rt_f64_box" | "rt_f64_box_slow" | "rt_f64_unbox" | "rt_f64_from_i64_u" | "rt_i64_to_val" | "rt_u64_to_val" | "rt_val_to_i64" | "rt_rem_slot" | "rt_b_map_has" | "rt_b_lt" | "rt_b_gt" | "rt_b_le" | "rt_b_ge" | "rt_b_num_eq" | "rt_b_add" | "rt_b_sub" | "rt_b_mul" | "rt_b_vec_set" | "rt_b_vec_len" | "rt_b_append" | "rt_b_assoc" | "rt_b_member" => {
                            true
                        }
                        _ => {
                            None
                        }
                    }
                }
            )
        )
    } else {
        None
    }
}

/// Classify a direct call as forcing the marker live, killing it, or passing through its liveness.
// local
fn xa_be_x64_mv_call_effect(tgt: Val, sv_m: Val) -> Val {
    if (!al_truthy(&(xa_be_x64_mv_user_call_p(tgt)))) {
        sym("live")
    } else if (al_truthy(&(xa_be_x64_peep_rt_sv_p(tgt))) || ((!sv_m.is_none()) && sv_m.contains_key(tgt))) {
        sym("dead")
    } else {
        sym("pass")
    }
}

/// Backward 1-bit `gs:[224]` MV-marker liveness transfer across one instruction (using `sv-m` so known single-value
/// calls that unconditionally clear `gs:[224]` before returning also kill earlier redundant clears).
pub fn xa_be_x64_mv_step(ins: Val, live: Val, lbl_to_bid: Val, live_in_m: Val, sv_m: Val) -> Val {
    match head(ins) {
        150 => {
            if ((nth(1, ins) == 224) && (nth(2, ins) == 0)) {
                None
            } else {
                live
            }
        }
        71 => {
            if (nth(1, ins) == 224) {
                None
            } else {
                live
            }
        }
        70 => {
            if (nth(2, ins) == 224) {
                true
            } else {
                live
            }
        }
        21 | 59 | 60 => {
            true
        }
        9 => {
            let __xar_case_k = xa_be_x64_mv_call_effect(head(tail(ins)), sv_m);
            if __xar_case_k == sym("live") {
                true
            } else if __xar_case_k == sym("dead") {
                None
            } else {
                live
            }
        }
        7 | 8 => {
            let tbid = lbl_to_bid.get(nth(1, ins));
            if tbid.is_none() {
                true
            } else {
                (!live_in_m.get(tbid).is_none())
            }
        }
        5 | 6 => {
            let tbid = lbl_to_bid.get(nth(2, ins));
            if al_truthy(&(live)) {
                live
            } else {
                (if tbid.is_none() { true } else { (!live_in_m.get(tbid).is_none()) })
            }
        }
        _ => {
            live
        }
    }
}

/// Summarize MV live-in as true or the OR of a list of successor block ids (nil means false).
/// Writes discard the downstream expression; reads and unknown exits replace it with true.
// local
fn xa_be_x64_mv_blk_deps(rev_insts: Val, deps: Val, lbl_to_bid: Val, sv_m: Val) -> Val {
    if rev_insts.is_none() {
        deps
    } else {
        let ins = head(rev_insts);
        let deps1 = {
            match head(ins) {
                150 => {
                    if ((head(tail(ins)) == 224) && (nth(2, ins) == 0)) {
                        None
                    } else {
                        deps
                    }
                }
                71 => {
                    if (head(tail(ins)) == 224) {
                        None
                    } else {
                        deps
                    }
                }
                70 => {
                    if (nth(2, ins) == 224) {
                        true
                    } else {
                        deps
                    }
                }
                21 | 59 | 60 => {
                    true
                }
                9 => {
                    let __xar_case_k = xa_be_x64_mv_call_effect(head(tail(ins)), sv_m);
                    if __xar_case_k == sym("live") {
                        true
                    } else if __xar_case_k == sym("dead") {
                        None
                    } else {
                        deps
                    }
                }
                7 | 8 => {
                    let bid = lbl_to_bid.get(head(tail(ins)));
                    if bid.is_none() {
                        true
                    } else {
                        vec![bid]
                    }
                }
                5 | 6 => {
                    if al_eq(deps, true) {
                        true
                    } else {
                        let bid = lbl_to_bid.get(nth(2, ins));
                        if bid.is_none() {
                            true
                        } else {
                            cons(bid, deps)
                        }
                    }
                }
                _ => {
                    deps
                }
            }
        };
        xa_be_x64_mv_blk_deps(tail(rev_insts), deps1, lbl_to_bid, sv_m)
    }
}

/// Decode MV block dependencies once rather than interpreting the whole IR on every sweep.
// local
fn xa_be_x64_mv_deps_vec(blks: Val, i: Val, nb: Val, lbl_to_bid: Val, sv_m: Val, acc: Val) -> Val {
    if (i < 0) {
        xa_air_list_to_vec(acc)
    } else {
        let blk = al_vec_ref(blks, i);
        let next = al_wrap((i + 1));
        let ft = (if (al_truthy(&(blk[3])) && (next < nb)) { vec![next] } else { None });
        let deps = xa_be_x64_mv_blk_deps(blk[2], ft, lbl_to_bid, sv_m);
        xa_be_x64_mv_deps_vec(blks, al_wrap((i - 1)), nb, lbl_to_bid, sv_m, cons(deps, acc))
    }
}

/// Evaluate the summary on the current sweep's live-in values.
// local
fn xa_be_x64_mv_deps_live_p(deps: Val, live_in_m: Val) -> Val {
    if al_eq(deps, true) {
        true
    } else if deps.is_none() {
        None
    } else if al_truthy(&(live_in_m.get(head(deps)))) {
        true
    } else {
        xa_be_x64_mv_deps_live_p(tail(deps), live_in_m)
    }
}

/// Iterate MV-marker liveness backwards with the original 24-sweep fail-closed cap.
// local
fn xa_be_x64_mv_solve(dep_vec: Val, i: Val, last: Val, live_in_m: Val, iter: Val, chg: Val) -> Val {
    if (i < 0) {
        if (!al_truthy(&(chg))) {
            live_in_m
        } else if (iter >= 23) {
            None
        } else {
            xa_be_x64_mv_solve(dep_vec, last, last, live_in_m, al_wrap((iter + 1)), None)
        }
    } else {
        let old_in = (!live_in_m.get(i).is_none());
        let new_in = xa_be_x64_mv_deps_live_p(al_vec_ref(dep_vec, i), live_in_m);
        if al_eq(new_in, old_in) {
            xa_be_x64_mv_solve(dep_vec, al_wrap((i - 1)), last, live_in_m, iter, chg)
        } else {
            xa_be_x64_mv_solve(dep_vec, al_wrap((i - 1)), last, map_put(live_in_m, i, new_in), iter, true)
        }
    }
}

/// Rewrite one block's reversed instructions dropping dead `(150 224 0)` clears whose `gs:[224]` is overwritten
/// before any read, non-user call, or function exit.
pub fn xa_be_x64_mv_rw_blk(rev_insts: Val, live: Val, lbl_to_bid: Val, live_in_m: Val, sv_m: Val, out: Val) -> Val {
    if rev_insts.is_none() {
        out
    } else {
        let ins = head(rev_insts);
        let op = head(ins);
        if ((!al_truthy(&(live))) && (op == 150) && (nth(1, ins) == 224) && (nth(2, ins) == 0)) {
            xa_be_x64_mv_rw_blk(tail(rev_insts), live, lbl_to_bid, live_in_m, sv_m, out)
        } else {
            xa_be_x64_mv_rw_blk(tail(rev_insts), xa_be_x64_mv_step(ins, live, lbl_to_bid, live_in_m, sv_m), lbl_to_bid, live_in_m, sv_m, cons(ins, out))
        }
    }
}

/// Prepend the rewritten reversed blocks directly onto their final suffix.
// local
fn xa_be_x64_mv_emit_blks(blks: Val, i: Val, nb: Val, lbl_to_bid: Val, live_in_m: Val, sv_m: Val, out: Val) -> Val {
    if (i < 0) {
        out
    } else {
        let blk = al_vec_ref(blks, i);
        let ft_p = blk[3];
        let ft_in = if al_truthy(&(ft_p)) {
            ((al_wrap((i + 1)) < nb) && (!((live_in_m.get(al_wrap((i + 1)))).is_none())))
        } else {
            None
        };
        let rw = xa_be_x64_mv_rw_blk(blk[2], ft_in, lbl_to_bid, live_in_m, sv_m, out);
        xa_be_x64_mv_emit_blks(blks, al_wrap((i - 1)), nb, lbl_to_bid, live_in_m, sv_m, xa_append_fast(blk[1], rw))
    }
}

/// Forward straight-line scan from just after an MV-marker clear: t when `gs:[224]` is certainly read on the only path
/// (a marker load, a function exit or a live call) before any write, branch, or end of code; nil when undecided.
pub fn xa_be_x64_mv_scan_live_p(xs: Val, sv_m: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        match op {
            150 => {
                if ((nth(1, ins) == 224) && (nth(2, ins) == 0)) {
                    None
                } else {
                    xa_be_x64_mv_scan_live_p(tail(xs), sv_m)
                }
            }
            71 => {
                if (nth(1, ins) == 224) {
                    None
                } else {
                    xa_be_x64_mv_scan_live_p(tail(xs), sv_m)
                }
            }
            70 => {
                if (nth(2, ins) == 224) {
                    true
                } else {
                    xa_be_x64_mv_scan_live_p(tail(xs), sv_m)
                }
            }
            21 | 59 | 60 => {
                true
            }
            9 => {
                let __xar_case_k = xa_be_x64_mv_call_effect(head(tail(ins)), sv_m);
                if __xar_case_k == sym("live") {
                    true
                } else if __xar_case_k == sym("dead") {
                    None
                } else {
                    xa_be_x64_mv_scan_live_p(tail(xs), sv_m)
                }
            }
            5 | 6 | 7 | 8 => {
                None
            }
            _ => {
                xa_be_x64_mv_scan_live_p(tail(xs), sv_m)
            }
        }
    }
}

/// True when every `(150 224 0)` clear of `xs` is followed on its single straight-line path by a certain marker read,
/// so `xa-be-x64-dead-mv-clear` could drop none of them and its CFG solve can be skipped.
pub fn xa_be_x64_mv_all_live_p(xs: Val, sv_m: Val) -> Val {
    if xs.is_none() {
        true
    } else if al_truthy(&({
        let ins = head(xs);
        ((head(ins) == 150) && ((nth(1, ins) == 224) && (nth(2, ins) == 0)))
    })) {
        if al_truthy(&(xa_be_x64_mv_scan_live_p(tail(xs), sv_m))) {
            xa_be_x64_mv_all_live_p(tail(xs), sv_m)
        } else {
            None
        }
    } else {
        xa_be_x64_mv_all_live_p(tail(xs), sv_m)
    }
}

/// True when the backward marker liveness `live-in-m` leaves some `(150 224 0)` clear of a block dead, i.e. exactly when
/// `xa-be-x64-mv-emit-blks` would drop an instruction (the same transfer as `xa-be-x64-mv-rw-blk`, without rebuilding).
pub fn xa_be_x64_mv_any_dead_p(blks: Val, i: Val, nb: Val, lbl_to_bid: Val, live_in_m: Val, sv_m: Val) -> Val {
    if (i < 0) {
        None
    } else {
        let blk = al_vec_ref(blks, i);
        let ft_in = if al_truthy(&(blk[3])) {
            ((al_wrap((i + 1)) < nb) && (!((live_in_m.get(al_wrap((i + 1)))).is_none())))
        } else {
            None
        };
        if al_truthy(&(xa_be_x64_mv_dead_in_blk_p(blk[2], ft_in, lbl_to_bid, live_in_m, sv_m))) {
            true
        } else {
            xa_be_x64_mv_any_dead_p(blks, al_wrap((i - 1)), nb, lbl_to_bid, live_in_m, sv_m)
        }
    }
}

/// True when walking one block's reversed instructions backwards from liveness `live` meets a clear while dead.
pub fn xa_be_x64_mv_dead_in_blk_p(rev_insts: Val, live: Val, lbl_to_bid: Val, live_in_m: Val, sv_m: Val) -> Val {
    if rev_insts.is_none() {
        None
    } else if al_truthy(&({
        let ins = head(rev_insts);
        ((!al_truthy(&(live))) && ((head(ins) == 150) && ((nth(1, ins) == 224) && (nth(2, ins) == 0))))
    })) {
        true
    } else {
        xa_be_x64_mv_dead_in_blk_p(tail(rev_insts), xa_be_x64_mv_step(head(rev_insts), live, lbl_to_bid, live_in_m, sv_m), lbl_to_bid, live_in_m, sv_m)
    }
}

/// Eliminate dead `(150 224 0)` (`mov gs:[224], 0`) MV-marker clears in framed, catch-free functions whenever every
/// path overwrites `gs:[224]` before any MV read, runtime/indirect call, tailcall, or return. Returns `ir` itself when no
/// clear can go (every clear provably read on its straight-line path, or none dead after the CFG solve).
pub fn xa_be_x64_dead_mv_clear(ir: Val, fr: Val, sv_m: Val) -> Val {
    if (ir.is_none() ||
        al_truthy(&(xa_be_x64_fr_frameless_p(fr))) ||
        (!(al_truthy(&(xa_be_x64_mv_prescan(ir, 0))))) ||
        al_truthy(&(xa_be_x64_mv_all_live_p(ir, sv_m)))) {
        ir
    } else {
        let sp = xa_be_x64_lv_split(ir, None, None, 0, None, None, None, None, None, HashMap::new());
        let blks_raw = nth(0, sp);
        let lbl_to_bid = nth(1, sp);
        if blks_raw.is_none() {
            ir
        } else {
            let blks = xa_air_list_to_vec(blks_raw);
            let nb = blks.len();
            let last = al_wrap((nb - 1));
            let deps = xa_be_x64_mv_deps_vec(blks, last, nb, lbl_to_bid, sv_m, None);
            let live_in_m = xa_be_x64_mv_solve(deps, last, last, HashMap::new(), 0, None);
            if (live_in_m.is_none() ||
                (!(al_truthy(&(xa_be_x64_mv_any_dead_p(blks, last, nb, lbl_to_bid, live_in_m, sv_m)))))) {
                ir
            } else {
                xa_be_x64_mv_emit_blks(blks, last, nb, lbl_to_bid, live_in_m, sv_m, None)
            }
        }
    }
}

/// Run the full x86-64 peephole pipeline with explicit `mv-ret-p` multi-return liveness seeding: exact jump-table label
/// seeding, forward-edge/cold-stub merges, 17-bit GPR+flag liveness with module `sv-m`, stub hoisting, runtime tail calls,
/// dead MV-marker clear, scalar XMM peepholes and dead slot-store removal.
pub fn xa_be_x64_peephole_sv_ex(ir_list: Val, fr: Val, has_jtbl_p: Val, has_fp_get_p: Val, cmod_in: Val, cmod_out: Val, cold_first: Val, call_arity_m: Val, sv_m: Val, mv_ret_p: Val) -> Val {
    if ir_list.is_none() {
        ir_list
    } else {
        let ref0 = if (al_truthy(&(has_jtbl_p)) && (!cmod_out.is_none())) {
            xa_be_x64_peep_collect_data_lbls(
                xa_cmod_xcmdata(cmod_out),
                (if cmod_in.is_none() { None } else { xa_cmod_xcmdata(cmod_in) }),
                HashMap::new()
            )
        } else {
            HashMap::new()
        };
        let li = xa_be_x64_peep_label_info_r2(
            ir_list,
            ref0,
            HashMap::new(),
            HashMap::new(),
            ref0,
            HashMap::new(),
            None
        );
        let ref_m = cons(nth(0, li), nth(1, li));
        let cfg_m = vec![nth(2, li), nth(3, li), ref0, sv_m, has_jtbl_p];
        let safe_slot_min = (if al_truthy(&(has_fp_get_p)) { 0 } else { (if (xa_be_x64_fr_alloca_base(fr) < 0) { xa_be_x64_fr_tmp3(fr) } else { -1000000000 }) });
        let ir0 = xa_be_x64_fwd_const_slots(ir_list, head(ref_m), fr, safe_slot_min, has_fp_get_p);
        let p1 = xa_be_x64_peep_run_ex(
            ir0,
            ref_m,
            safe_slot_min,
            None,
            None,
            None,
            None,
            None,
            None,
            cfg_m,
            HashMap::new(),
            None
        );
        let pre = xa_be_x64_ll_prescan(p1, 2, None, HashMap::new());
        let lc = (if al_truthy(&(nth(1, pre))) { xa_be_x64_lea_cse(p1, head(ref_m), None, None) } else { p1 });
        let rot = xa_be_x64_loop_layout(lc, head(ref_m), cold_first, nth(0, pre), nth(2, pre));
        let ref2 = xa_be_x64_collect_ref_lbls(head(rot), ref0);
        let p2 = xa_be_x64_liveness_opt_r3(
            head(rot),
            ref2,
            cold_first,
            call_arity_m,
            (if al_truthy(&(has_fp_get_p)) { None } else { safe_slot_min }),
            mv_ret_p
        );
        let p2o = xa_be_x64_ovf_undo(p2, call_arity_m, mv_ret_p);
        let p3 = xa_be_x64_post_lv_br_clean(p2o, ref0, cold_first, xa_be_x64_fr_counted_p(fr));
        let p3h = xa_be_x64_steady_peep(p3, fr, has_fp_get_p, call_arity_m, safe_slot_min, cmod_out);
        let p4 = xa_be_x64_dead_mv_clear(p3h, fr, sv_m);
        let p4x = xa_be_x64_fwd_imm_ovf_stores(xa_be_x64_xs_peep(p4, fr, has_fp_get_p, safe_slot_min), safe_slot_min);
        let p4n = xa_be_x64_drop_noop_tmpsave(p4x, fr, safe_slot_min, has_fp_get_p);
        xa_be_x64_dead_slot_stores(p4n, fr, safe_slot_min, has_fp_get_p)
    }
}

/// Backwards-compatible 9-argument peephole entry point (`mv-ret-p` inferred from TC ops only).
pub fn xa_be_x64_peephole_sv(ir_list: Val, fr: Val, has_jtbl_p: Val, has_fp_get_p: Val, cmod_in: Val, cmod_out: Val, cold_first: Val, call_arity_m: Val, sv_m: Val) -> Val {
    xa_be_x64_peephole_sv_ex(ir_list, fr, has_jtbl_p, has_fp_get_p, cmod_in, cmod_out, cold_first, call_arity_m, sv_m, None)
}

/// Backwards-compatible 8-argument peephole entry point without module-wide `sv-m`.
pub fn xa_be_x64_peephole_ex(ir_list: Val, fr: Val, has_jtbl_p: Val, has_fp_get_p: Val, cmod_in: Val, cmod_out: Val, cold_first: Val, call_arity_m: Val) -> Val {
    xa_be_x64_peephole_sv(ir_list, fr, has_jtbl_p, has_fp_get_p, cmod_in, cmod_out, cold_first, call_arity_m, None)
}

/// Run the x86 peephole with label and frame-slot facts gathered for this function.
pub fn xa_be_x64_peephole(ir_list: Val, fr: Val, has_jtbl_p: Val, has_fp_get_p: Val) -> Val {
    xa_be_x64_peephole_ex(ir_list, fr, has_jtbl_p, has_fp_get_p, None, None, None, None)
}

/// Check whether any instruction in `ir` addresses `[rbp + disp]` with `disp < limit` (O(1) jump-table dispatch).
pub fn xa_be_x64_ins_rbp_below_p(ins: Val, limit: Val) -> Val {
    if (!pairp(ins)) {
        None
    } else {
        match head(ins) {
            2 | 14 | 38 | 81 | 95 | 97 | 106 | 111 | 114 | 121 | 126 | 127 | 134 | 135 | 143 | 245 | 261 | 171 => {
                ((nth(2, ins) == 5) && (numberp(nth(3, ins)) && (nth(3, ins) < limit)))
            }
            3 | 39 | 72 | 73 | 74 | 96 | 98 | 107 | 115 | 122 | 128 | 136 | 142 | 144 | 151 => {
                ((nth(1, ins) == 5) && (numberp(nth(2, ins)) && (nth(2, ins) < limit)))
            }
            148 | 40 | 42 | 44 | 187 | 196 | 197 | 210 | 120 | 246 | 247 => {
                ((nth(2, ins) == 5) || (nth(3, ins) == 5))
            }
            41 | 43 | 45 | 188 | 190 | 211 | 248 => {
                ((nth(1, ins) == 5) || (nth(2, ins) == 5))
            }
            _ => {
                None
            }
        }
    }
}

/// Return true if any instruction in an x86-64 IR list accesses `[rbp + disp]` below `limit`.
pub fn xa_be_x64_ir_uses_rbp_below_p(ir: Val, limit: Val) -> Val {
    if ir.is_none() {
        None
    } else if al_truthy(&(xa_be_x64_ins_rbp_below_p(head(ir), limit))) {
        true
    } else {
        xa_be_x64_ir_uses_rbp_below_p(tail(ir), limit)
    }
}

/// Rewrite (or drop when 0) the prologue `sub rsp, old-sub` instruction before the first body block label.
pub fn xa_be_x64_patch_prologue_sub(xs: Val, old_sub: Val, new_sub: Val, seen_pro: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (al_truthy(&(seen_pro)) && (op == 12) && (nth(1, ins) == 4) && (nth(2, ins) == old_sub)) {
            if (new_sub > 0) {
                xa_rev_prepend(acc, cons(vec![12, 4, new_sub], tail(xs)))
            } else {
                xa_rev_prepend(acc, tail(xs))
            }
        } else if (al_truthy(&(seen_pro)) && (op == 0)) {
            xa_rev_prepend(acc, xs)
        } else {
            xa_be_x64_patch_prologue_sub(tail(xs), old_sub, new_sub, if al_truthy(&(seen_pro)) {
                seen_pro
            } else {
                ((op == 1) && ((nth(1, ins) == 5) && (nth(2, ins) == 4)))
            }, cons(ins, acc))
        }
    }
}

/// Shrink a framed function's prologue `sub rsp` when scratch slots below `pos-after-prof` were never referenced.
pub fn xa_be_x64_trim_frame(ir_list: Val, fr: Val) -> Val {
    let pos_prof = xa_be_x64_fr_pos_after_prof(fr);
    let top_used = xa_be_x64_fr_top_used(fr);
    if (al_truthy(&(xa_be_x64_fr_frameless_p(fr))) ||
        (xa_be_x64_fr_alloca_base(fr) < 0) ||
        (xa_be_x64_fr_tier2_out_bytes(fr) > 0) ||
        pos_prof.is_none() ||
        top_used.is_none()) {
        ir_list
    } else {
        let old_raw_sub = xa_be_x64_fr_raw_sub(fr);
        let new_tot = xa_be_x64_align_up(pos_prof, 16);
        let new_raw_sub = al_wrap((new_tot - top_used));
        if ((new_raw_sub >= 0) &&
            (new_raw_sub < old_raw_sub) &&
            (!(al_truthy(&(xa_be_x64_ir_uses_rbp_below_p(ir_list, al_wrap((0 - pos_prof)))))))) {
            xa_be_x64_patch_prologue_sub(ir_list, old_raw_sub, new_raw_sub, None, None)
        } else {
            ir_list
        }
    }
}

/// Build `(list cs-pairs cs-off-m cs-mask)` from `saved-raw-offs` (`((reg-name . off) ...)`).
pub fn xa_be_x64_rcs_build_saved(raw_offs: Val, pairs: Val, off_m: Val, mask: Val) -> Val {
    if raw_offs.is_none() {
        vec![reverse(pairs), off_m, mask]
    } else {
        let p = head(raw_offs);
        let gid = xa_be_x64_gpr_id(head(p));
        let off = tail(p);
        xa_be_x64_rcs_build_saved(tail(raw_offs), cons(cons(gid, off), pairs), map_put(off_m, off, gid), (mask | al_wrap((1 << (gid & 63)))))
    }
}

/// Verify every reference to a saved-callee slot `[rbp+off]` is strictly its canonical save/restore and check for
/// disqualifying instructions (`lea [rbp-...]`, `syscall`, `cpuid`, `xgetbv`, `jmp-r`); returns `(cons ok-p has-call-p)`.
pub fn xa_be_x64_rcs_check(xs: Val, cs_off_m: Val, has_call: Val) -> Val {
    if xs.is_none() {
        cons(true, has_call)
    } else {
        let ins = head(xs);
        let op = head(ins);
        match op {
            53 | 60 | 103 | 104 | 227 | 228 | 229 | 230 | 231 | 232 | 233 | 234 | 235 | 236 | 237 => {
                cons(None, None)
            }
            9 | 59 => {
                xa_be_x64_rcs_check(tail(xs), cs_off_m, true)
            }
            3 => {
                if ((nth(1, ins) == 5) && cs_off_m.contains_key(nth(2, ins))) {
                    if (nth(3, ins) == cs_off_m.get(nth(2, ins))) {
                        xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
                    } else {
                        cons(None, None)
                    }
                } else {
                    xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
                }
            }
            2 => {
                if ((nth(2, ins) == 5) && cs_off_m.contains_key(nth(3, ins))) {
                    if (nth(1, ins) == cs_off_m.get(nth(3, ins))) {
                        xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
                    } else {
                        cons(None, None)
                    }
                } else {
                    xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
                }
            }
            14 | 148 => {
                if ((nth(2, ins) == 5) && ((if (op == 14) { nth(3, ins) } else { nth(5, ins) }) < 0)) {
                    cons(None, None)
                } else {
                    xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
                }
            }
            38 | 135 | 143 | 245 | 261 => {
                if ((nth(2, ins) == 5) && cs_off_m.contains_key(nth(3, ins))) {
                    cons(None, None)
                } else {
                    xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
                }
            }
            39 | 136 | 142 | 144 => {
                if ((nth(1, ins) == 5) && cs_off_m.contains_key(nth(2, ins))) {
                    cons(None, None)
                } else {
                    xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
                }
            }
            40 | 42 | 44 | 187 | 196 | 197 | 120 | 246 | 247 => {
                if (nth(2, ins) == 5) {
                    cons(None, None)
                } else {
                    xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
                }
            }
            41 | 43 | 45 | 188 | 190 | 248 | 72 | 73 | 74 => {
                if (nth(1, ins) == 5) {
                    cons(None, None)
                } else {
                    xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
                }
            }
            210 => {
                if ((nth(2, ins) == 5) || (nth(3, ins) == 5)) {
                    cons(None, None)
                } else {
                    xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
                }
            }
            211 => {
                if ((nth(1, ins) == 5) || (nth(2, ins) == 5)) {
                    cons(None, None)
                } else {
                    xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
                }
            }
            _ => {
                xa_be_x64_rcs_check(tail(xs), cs_off_m, has_call)
            }
        }
    }
}

/// Strip canonical callee-saved saves/restores for slots in `off-m` from IR (used for interference analysis).
pub fn xa_be_x64_rcs_mask_sr(xs: Val, off_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (((op == 3) && (nth(1, ins) == 5) && off_m.contains_key(nth(2, ins))) ||
            ((op == 2) && (nth(2, ins) == 5) && off_m.contains_key(nth(3, ins)))) {
            xa_be_x64_rcs_mask_sr(tail(xs), off_m, acc)
        } else {
            xa_be_x64_rcs_mask_sr(tail(xs), off_m, cons(ins, acc))
        }
    }
}

/// Return the 16-bit mask of GPRs written or implicitly clobbered by `ins` (65535 on unmodeled ops).
/// Local jumps `(7|8 lbl)` with `lbl` in `lbl-to-bid` clobber nothing; external tailcalls clobber caller-saved regs.
pub fn xa_be_x64_rcs_def_mask(ins: Val, lbl_to_bid: Val) -> Val {
    let op = head(ins);
    match op {
        0 | 3 | 5 | 6 | 10 | 13 | 17 | 18 | 20 | 21 | 22 | 28 | 263 | 39 | 41 | 43 | 45 | 188 | 190 | 248 | 51 | 191 | 71 | 75 | 186 | 79 | 81 | 82 | 83 | 85 | 86 | 87 | 88 | 89 | 90 | 91 | 92 | 94 | 95 | 96 | 97 | 98 | 99 | 100 | 101 | 102 | 105 | 106 | 107 | 108 | 109 | 110 | 111 | 112 | 113 | 114 | 115 | 116 | 117 | 118 | 119 | 121 | 122 | 123 | 124 | 125 | 126 | 127 | 128 | 129 | 130 | 131 | 133 | 134 | 136 | 142 | 144 | 150 | 151 | 152 | 153 | 154 | 155 | 156 | 157 | 158 | 159 | 160 | 161 | 162 | 164 | 165 | 166 | 167 | 168 | 169 | 170 | 171 | 172 | 173 | 174 | 175 | 176 | 179 | 180 | 181 | 184 | 185 | 192 | 193 | 194 | 195 | 196 | 197 | 198 | 199 | 200 | 201 | 202 | 203 | 204 | 205 | 206 | 208 | 209 | 210 | 211 | 212 | 213 | 214 | 215 | 216 | 217 | 218 | 219 | 220 | 221 | 222 | 223 | 224 | 225 | 226 | 262 | 264 | 265 => {
            0
        }
        7 | 8 => {
            if ((!lbl_to_bid.is_none()) && (!((lbl_to_bid.get(nth(1, ins))).is_none()))) {
                0
            } else {
                4039
            }
        }
        9 | 59 => {
            4039
        }
        1 | 2 | 4 | 11 | 12 | 14 | 15 | 16 | 19 | 23 | 24 | 25 | 26 | 27 | 29 | 30 | 31 | 32 | 33 | 34 | 35 | 36 | 37 | 38 | 40 | 42 | 44 | 187 | 245 | 246 | 247 | 56 | 61 | 62 | 69 | 70 | 77 | 78 | 189 | 80 | 84 | 93 | 120 | 132 | 135 | 137 | 183 | 138 | 207 | 139 | 141 | 143 | 148 | 163 | 261 => {
            al_wrap((1 << (nth(1, ins) & 63)))
        }
        76 | 140 | 145 => {
            al_wrap((1 << (nth(2, ins) & 63)))
        }
        72 | 73 => {
            al_wrap((1 << (nth(3, ins) & 63)))
        }
        74 => {
            1
        }
        52 => {
            4
        }
        54 | 55 => {
            194
        }
        243 | 244 => {
            131
        }
        57 | 58 | 67 => {
            (2 | al_wrap((1 << (nth(1, ins) & 63))))
        }
        63 | 64 | 65 | 66 | 238 | 68 => {
            5
        }
        _ => {
            65535
        }
    }
}

/// Update interference bitmasks for every callee-saved GPR in `cs-list` at one instruction with `def-m`, `live`, `nlive`.
pub fn xa_be_x64_rcs_upd_interf(cs_list: Val, def_m: Val, live: Val, nlive: Val, interf: Val) -> Val {
    if cs_list.is_none() {
        interf
    } else {
        let cs = head(head(cs_list));
        let csb = al_wrap((1 << (cs & 63)));
        let touch = ((!((def_m & csb) == 0)) || ((!((live & csb) == 0)) || (!((nlive & csb) == 0))));
        xa_be_x64_rcs_upd_interf(tail(cs_list), def_m, live, nlive, if al_truthy(&(touch)) {
            {
                let cur = interf.get(cs);
                map_put(interf, cs, ((if cur.is_none() { 0 } else { cur }) | ((def_m | (live | nlive)) & 65535)))
            }
        } else {
            interf
        })
    }
}

/// Walk one block's reversed instructions backward accumulating exact GPR interference for `cs-list`.
pub fn xa_be_x64_rcs_interf_blk(rev_insts: Val, live: Val, cs_list: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val, interf: Val) -> Val {
    if rev_insts.is_none() {
        interf
    } else {
        let ins = head(rev_insts);
        let rem = tail(rev_insts);
        if ((head(ins) == 141) &&
            pairp(rem) &&
            (head(head(rem)) == 140) &&
            (nth(2, head(rem)) == nth(1, ins))) {
            let r = nth(1, ins);
            let db = al_wrap((1 << (r & 63)));
            let nlive = ((live & (131071 ^ db)) | 65536);
            let i1 = xa_be_x64_rcs_upd_interf(cs_list, db, live, nlive, interf);
            xa_be_x64_rcs_interf_blk(tail(rem), nlive, cs_list, lbl_to_bid, live_in_m, call_arity_m, ret_mask, i1)
        } else {
            let nlive = xa_be_x64_lv_step(ins, live, lbl_to_bid, live_in_m, call_arity_m, ret_mask);
            let def_m = xa_be_x64_rcs_def_mask(ins, lbl_to_bid);
            let i1 = xa_be_x64_rcs_upd_interf(cs_list, def_m, live, nlive, interf);
            xa_be_x64_rcs_interf_blk(rem, nlive, cs_list, lbl_to_bid, live_in_m, call_arity_m, ret_mask, i1)
        }
    }
}

/// Accumulate exact GPR interference across all blocks `0..nb-1`.
pub fn xa_be_x64_rcs_interf_blks(blks: Val, i: Val, nb: Val, cs_list: Val, lbl_to_bid: Val, live_in_m: Val, call_arity_m: Val, ret_mask: Val, interf: Val) -> Val {
    if (i >= nb) {
        interf
    } else {
        let blk = al_vec_ref(blks, i);
        let ft_p = al_at(blk, 3);
        let ft_raw = if (al_truthy(&(ft_p)) && (al_wrap((i + 1)) < nb)) {
            xa_be_x64_lv_get(live_in_m, al_wrap((i + 1)))
        } else {
            None
        };
        let live_out = (if ft_raw.is_none() { 0 } else { ft_raw });
        let i1 = xa_be_x64_rcs_interf_blk(al_at(blk, 2), live_out, cs_list, lbl_to_bid, live_in_m, call_arity_m, ret_mask, interf);
        xa_be_x64_rcs_interf_blks(blks, al_wrap((i + 1)), nb, cs_list, lbl_to_bid, live_in_m, call_arity_m, ret_mask, i1)
    }
}

/// Greedily assign free caller-saved GPRs from `(10 0 1 2 6 7 8 9)` to non-interfering callee-saved GPRs in `cs-list`.
pub fn xa_be_x64_rcs_assign(cs_list: Val, interf: Val, used_t: Val, remap_m: Val, drop_off_m: Val) -> Val {
    if cs_list.is_none() {
        cons(remap_m, drop_off_m)
    } else {
        let p = head(cs_list);
        let cs = head(p);
        let off = tail(p);
        let im0 = interf.get(cs);
        let im = ((if im0.is_none() { 0 } else { im0 }) | used_t);
        let t_reg = xa_be_x64_lv_pick_free_sc(-1, im, vec![10, 0, 1, 2, 6, 7, 8, 9]);
        if (t_reg < 0) {
            xa_be_x64_rcs_assign(tail(cs_list), interf, used_t, remap_m, drop_off_m)
        } else {
            xa_be_x64_rcs_assign(tail(cs_list), interf, (used_t | al_wrap((1 << (t_reg & 63)))), map_put(remap_m, cs, t_reg), map_put(drop_off_m, off, cs))
        }
    }
}

/// Lookup remapped GPR id for `r` in `remap-m`, returning `r` when unmapped.
pub fn xa_be_x64_rcs_r(r: Val, remap_m: Val) -> Val {
    let h = remap_m.get(r);
    if h.is_none() {
        r
    } else {
        h
    }
}

/// Substitute all GPR operands of `ins` according to `remap-m` (returns `'drop` on self-move `(1 r r)`).
pub fn xa_be_x64_rcs_subst_ins(ins: Val, remap_m: Val) -> Val {
    let op = head(ins);
    match op {
        0 | 5 | 6 | 7 | 8 | 9 | 20 | 21 | 46 | 47 | 48 | 49 | 50 | 51 | 191 | 52 | 53 | 54 | 55 | 243 | 244 | 68 | 75 | 186 | 82 | 83 | 85 | 86 | 87 | 88 | 89 | 90 | 91 | 94 | 99 | 100 | 101 | 102 | 103 | 104 | 105 | 108 | 109 | 110 | 112 | 113 | 116 | 117 | 118 | 119 | 123 | 124 | 125 | 129 | 130 | 131 | 133 | 150 | 152 | 153 | 154 | 155 | 156 | 157 | 158 | 159 | 160 | 161 | 162 | 164 | 165 | 166 | 167 | 168 | 169 | 170 | 172 | 173 | 174 | 175 | 176 | 179 | 180 | 181 | 184 | 185 | 192 | 193 | 194 | 195 | 198 | 199 | 200 | 201 | 202 | 203 | 204 | 205 | 206 | 208 | 209 | 212 | 213 | 214 | 215 | 216 | 217 | 218 | 219 | 220 | 221 | 222 | 223 | 224 | 225 | 226 | 262 | 264 | 265 => {
            ins
        }
        1 => {
            let d = xa_be_x64_rcs_r(nth(1, ins), remap_m);
            let s = xa_be_x64_rcs_r(nth(2, ins), remap_m);
            if (d == s) {
                sym("drop")
            } else {
                vec![1, d, s]
            }
        }
        18 | 19 | 57 | 58 | 59 | 60 | 61 | 62 | 63 | 64 | 65 | 66 | 238 | 67 | 138 | 207 | 141 => {
            vec![op, xa_be_x64_rcs_r(nth(1, ins), remap_m)]
        }
        4 | 10 | 11 | 12 | 13 | 15 | 16 | 31 | 32 | 33 | 34 | 35 | 36 | 70 | 80 | 84 | 93 | 132 | 137 | 183 => {
            vec![op, xa_be_x64_rcs_r(nth(1, ins), remap_m), nth(2, ins)]
        }
        17 | 71 | 79 | 92 => {
            vec![op, nth(1, ins), xa_be_x64_rcs_r(nth(2, ins), remap_m)]
        }
        22 | 23 | 24 | 25 | 26 | 27 | 28 | 263 | 29 | 30 | 37 | 56 | 69 | 78 | 189 | 139 | 163 => {
            vec![op, xa_be_x64_rcs_r(nth(1, ins), remap_m), xa_be_x64_rcs_r(nth(2, ins), remap_m)]
        }
        2 | 14 | 38 | 77 | 135 | 143 | 245 | 261 => {
            vec![op, xa_be_x64_rcs_r(nth(1, ins), remap_m), xa_be_x64_rcs_r(nth(2, ins), remap_m), nth(3, ins)]
        }
        3 | 39 | 72 | 73 | 74 | 136 | 144 => {
            vec![op, xa_be_x64_rcs_r(nth(1, ins), remap_m), nth(2, ins), xa_be_x64_rcs_r(nth(3, ins), remap_m)]
        }
        142 => {
            vec![142, xa_be_x64_rcs_r(nth(1, ins), remap_m), nth(2, ins), nth(3, ins)]
        }
        76 => {
            vec![76, nth(1, ins), xa_be_x64_rcs_r(nth(2, ins), remap_m), xa_be_x64_rcs_r(nth(3, ins), remap_m)]
        }
        140 => {
            vec![140, nth(1, ins), xa_be_x64_rcs_r(nth(2, ins), remap_m)]
        }
        145 => {
            vec![145, nth(1, ins), xa_be_x64_rcs_r(nth(2, ins), remap_m), xa_be_x64_rcs_r(nth(3, ins), remap_m)]
        }
        148 => {
            vec![
                148,
                xa_be_x64_rcs_r(nth(1, ins), remap_m),
                xa_be_x64_rcs_r(nth(2, ins), remap_m),
                xa_be_x64_rcs_r(nth(3, ins), remap_m),
                nth(4, ins),
                nth(5, ins)
            ]
        }
        40 | 42 | 44 | 187 | 120 | 246 | 247 => {
            let t4 = tail(tail(tail(tail(ins))));
            if pairp(t4) {
                vec![
                    op,
                    xa_be_x64_rcs_r(nth(1, ins), remap_m),
                    xa_be_x64_rcs_r(nth(2, ins), remap_m),
                    xa_be_x64_rcs_r(nth(3, ins), remap_m),
                    head(t4)
                ]
            } else {
                vec![
                    op,
                    xa_be_x64_rcs_r(nth(1, ins), remap_m),
                    xa_be_x64_rcs_r(nth(2, ins), remap_m),
                    xa_be_x64_rcs_r(nth(3, ins), remap_m)
                ]
            }
        }
        41 | 43 | 45 | 188 | 248 => {
            let t4 = tail(tail(tail(tail(ins))));
            if pairp(t4) {
                vec![
                    op,
                    xa_be_x64_rcs_r(nth(1, ins), remap_m),
                    xa_be_x64_rcs_r(nth(2, ins), remap_m),
                    xa_be_x64_rcs_r(nth(3, ins), remap_m),
                    head(t4)
                ]
            } else {
                vec![
                    op,
                    xa_be_x64_rcs_r(nth(1, ins), remap_m),
                    xa_be_x64_rcs_r(nth(2, ins), remap_m),
                    xa_be_x64_rcs_r(nth(3, ins), remap_m)
                ]
            }
        }
        81 | 95 | 97 | 106 | 111 | 114 | 121 | 126 | 127 | 134 | 171 => {
            vec![op, nth(1, ins), xa_be_x64_rcs_r(nth(2, ins), remap_m), nth(3, ins)]
        }
        196 | 197 => {
            vec![
                op,
                nth(1, ins),
                xa_be_x64_rcs_r(nth(2, ins), remap_m),
                xa_be_x64_rcs_r(nth(3, ins), remap_m),
                nth(4, ins),
                nth(5, ins)
            ]
        }
        210 => {
            vec![
                op,
                nth(1, ins),
                xa_be_x64_rcs_r(nth(2, ins), remap_m),
                xa_be_x64_rcs_r(nth(3, ins), remap_m),
                nth(4, ins),
                nth(5, ins),
                nth(6, ins)
            ]
        }
        211 => {
            vec![
                op,
                xa_be_x64_rcs_r(nth(1, ins), remap_m),
                xa_be_x64_rcs_r(nth(2, ins), remap_m),
                nth(3, ins),
                nth(4, ins),
                nth(5, ins),
                nth(6, ins)
            ]
        }
        96 | 98 | 107 | 115 | 122 | 128 | 151 => {
            vec![op, xa_be_x64_rcs_r(nth(1, ins), remap_m), nth(2, ins), nth(3, ins)]
        }
        190 => {
            vec![
                190,
                xa_be_x64_rcs_r(nth(1, ins), remap_m),
                xa_be_x64_rcs_r(nth(2, ins), remap_m),
                xa_be_x64_rcs_r(nth(3, ins), remap_m),
                nth(4, ins),
                nth(5, ins)
            ]
        }
        _ => {
            ins
        }
    }
}

/// Rewrite IR applying `remap-m` and dropping saves/restores for slots in `drop-off-m`.
pub fn xa_be_x64_rcs_rewrite(xs: Val, remap_m: Val, drop_off_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (((op == 3) && (nth(1, ins) == 5) && drop_off_m.contains_key(nth(2, ins))) ||
            ((op == 2) && (nth(2, ins) == 5) && drop_off_m.contains_key(nth(3, ins)))) {
            xa_be_x64_rcs_rewrite(tail(xs), remap_m, drop_off_m, acc)
        } else {
            let rw = xa_be_x64_rcs_subst_ins(ins, remap_m);
            xa_be_x64_rcs_rewrite(tail(xs), remap_m, drop_off_m, (if al_eq(rw, sym("drop")) { acc } else { cons(rw, acc) }))
        }
    }
}

/// Check whether an uncounted leaf IR list uses `rbp` (5) or `rsp` (4) ONLY in canonical frame setup/teardown
/// and the entry stack guard `(22 4 11)`.
pub fn xa_be_x64_rcs_can_strip_frame_p(xs: Val, seen_pro: Val) -> Val {
    if xs.is_none() {
        seen_pro
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((!al_truthy(&(seen_pro))) && al_truthy(&(xa_be_x64_tier2_in_p(xs)))) {
            None
        } else if (ins == vec![22, 4, 11]) {
            xa_be_x64_rcs_can_strip_frame_p(tail(xs), seen_pro)
        } else if ((!al_truthy(&(seen_pro))) &&
            (ins == vec![18, 5]) &&
            pairp(tail(xs)) &&
            (nth(1, xs) == vec![1, 5, 4]) &&
            pairp(tail(tail(xs))) &&
            (nth(2, xs) == vec![20, 0])) {
            let after3 = tail(tail(tail(xs)));
            if (pairp(after3) && (head(head(after3)) == 12) && (nth(1, head(after3)) == 4)) {
                xa_be_x64_rcs_can_strip_frame_p(tail(after3), true)
            } else {
                xa_be_x64_rcs_can_strip_frame_p(after3, true)
            }
        } else if (al_truthy(&(seen_pro)) &&
            (ins == vec![1, 4, 5]) &&
            pairp(tail(xs)) &&
            (nth(1, xs) == vec![19, 5])) {
            xa_be_x64_rcs_can_strip_frame_p(tail(tail(xs)), true)
        } else {
            let u = xa_be_x64_lv_sc_rw_mask(ins, 0);
            if ((op == 0) ||
                (op == 5) ||
                (op == 6) ||
                (op == 7) ||
                (op == 8) ||
                (op == 21) ||
                (op == 51) ||
                (op == 191) ||
                (op == 52) ||
                (op == 54) ||
                (op == 55) ||
                (op == 243) ||
                (op == 244) ||
                (op == 68) ||
                (op == 75) ||
                (op == 186) ||
                (op == 82) ||
                (op == 83) ||
                (op == 85) ||
                (op == 86) ||
                (op == 87) ||
                (op == 88) ||
                (op == 89) ||
                (op == 90) ||
                (op == 91) ||
                (op == 94) ||
                (op == 99) ||
                (op == 100) ||
                (op == 101) ||
                (op == 102) ||
                (op == 116) ||
                (op == 117) ||
                (op == 118) ||
                (op == 119) ||
                (op == 152) ||
                (op == 168) ||
                (op == 179) ||
                (op == 180) ||
                (op == 181) ||
                (op == 184) ||
                (op == 185) ||
                (op == 192) ||
                (op == 193) ||
                (op == 194) ||
                (op == 195) ||
                ((op >= 198) && (op <= 206)) ||
                (op == 208) ||
                (op == 209) ||
                ((op >= 212) && (op <= 226)) ||
                (op == 262) ||
                (op == 264) ||
                (op == 265)) {
                xa_be_x64_rcs_can_strip_frame_p(tail(xs), seen_pro)
            } else if ((op == 57) ||
                (op == 58) ||
                (op == 63) ||
                (op == 64) ||
                (op == 65) ||
                (op == 66) ||
                (op == 238) ||
                (op == 67) ||
                (op == 80) ||
                (op == 84) ||
                (op == 93) ||
                (op == 96) ||
                (op == 98) ||
                (op == 115) ||
                (op == 137) ||
                (op == 183) ||
                (op == 138) ||
                (op == 207) ||
                (op == 151)) {
                if ((nth(1, ins) == 4) || (nth(1, ins) == 5)) {
                    None
                } else {
                    xa_be_x64_rcs_can_strip_frame_p(tail(xs), seen_pro)
                }
            } else if ((op == 79) || (op == 81) || (op == 92) || (op == 95) || (op == 97) || (op == 114)) {
                if ((nth(2, ins) == 4) || (nth(2, ins) == 5)) {
                    None
                } else {
                    xa_be_x64_rcs_can_strip_frame_p(tail(xs), seen_pro)
                }
            } else if ((op == 69) || (op == 78) || (op == 189) || (op == 139)) {
                if ((nth(1, ins) == 4) || (nth(1, ins) == 5) || (nth(2, ins) == 4) || (nth(2, ins) == 5)) {
                    None
                } else {
                    xa_be_x64_rcs_can_strip_frame_p(tail(xs), seen_pro)
                }
            } else if ((u >= 0) && ((u & 48) == 0)) {
                xa_be_x64_rcs_can_strip_frame_p(tail(xs), seen_pro)
            } else {
                None
            }
        }
    }
}

/// Strip canonical uncounted frame setup `(18 5) (1 5 4) (20 0) [(12 4 N)]` and epilogues `(1 4 5) (19 5)`.
pub fn xa_be_x64_rcs_strip_frame(xs: Val, seen_pro: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        if ((!al_truthy(&(seen_pro))) &&
            (ins == vec![18, 5]) &&
            pairp(tail(xs)) &&
            (nth(1, xs) == vec![1, 5, 4]) &&
            pairp(tail(tail(xs))) &&
            (nth(2, xs) == vec![20, 0])) {
            let after3 = tail(tail(tail(xs)));
            if (pairp(after3) && (head(head(after3)) == 12) && (nth(1, head(after3)) == 4)) {
                xa_be_x64_rcs_strip_frame(tail(after3), true, acc)
            } else {
                xa_be_x64_rcs_strip_frame(after3, true, acc)
            }
        } else if (al_truthy(&(seen_pro)) &&
            (ins == vec![1, 4, 5]) &&
            pairp(tail(xs)) &&
            (nth(1, xs) == vec![19, 5])) {
            xa_be_x64_rcs_strip_frame(tail(tail(xs)), true, acc)
        } else {
            xa_be_x64_rcs_strip_frame(tail(xs), seen_pro, cons(ins, acc))
        }
    }
}

/// Mark any callee-saved GPR unexpectedly live at function entry as non-remappable (65535).
pub fn xa_be_x64_rcs_ban_entry_live(cs_list: Val, entry_in: Val, interf: Val) -> Val {
    if cs_list.is_none() {
        interf
    } else {
        let cs = head(head(cs_list));
        xa_be_x64_rcs_ban_entry_live(tail(cs_list), entry_in, if (!((entry_in & al_wrap((1 << (cs & 63)))) == 0)) {
            map_put(interf, cs, 65535)
        } else {
            interf
        })
    }
}

/// Filter `saved-raw-offs` down to entries whose save slot was not dropped by `drop-off-m`.
// local
fn xa_be_x64_rcs_kept_raw_offs(pairs: Val, drop_off_m: Val, acc: Val) -> Val {
    if pairs.is_none() {
        reverse(acc)
    } else {
        let p = head(pairs);
        xa_be_x64_rcs_kept_raw_offs(tail(pairs), drop_off_m, (if drop_off_m.contains_key(tail(p)) { acc } else { cons(p, acc) }))
    }
}

/// Replace the uncounted prologue's `(20 old-hdr)` immediately after `(18 5) (1 5 4)` with `(20 new-hdr)`.
// local
fn xa_be_x64_rcs_patch_hdr(xs: Val, old_hdr: Val, new_hdr: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if ((head(xs) == vec![18, 5]) &&
        pairp(tail(xs)) &&
        (nth(1, xs) == vec![1, 5, 4]) &&
        pairp(tail(tail(xs))) &&
        (nth(2, xs) == vec![20, old_hdr])) {
        xa_rev_prepend(
            cons(vec![20, new_hdr], cons(vec![1, 5, 4], cons(vec![18, 5], acc))),
            tail(tail(tail(xs)))
        )
    } else {
        xa_be_x64_rcs_patch_hdr(tail(xs), old_hdr, new_hdr, cons(head(xs), acc))
    }
}

/// Post-liveness callee-saved register remapper for uncounted framed functions: uses exact 17-bit interference (with
/// explicit `mv-ret-p` keeping `rdx`/`rcx`/`r8` live at `ret` for `raw-mv` and multi-return `no-tc` functions) to remap
/// callee-saved GPRs into free caller-saved GPRs, drops their saves/restores (updating any no-heap-regs header tag),
/// and recovers a 100% frameless leaf whenever all callee-saved regs, calls, and frame accesses vanish.
pub fn xa_be_x64_remap_callee_saved_ex(ir0: Val, fr: Val, clo_self_vids: Val, has_fp_get_p: Val, call_arity_m: Val, mv_ret_p: Val) -> Val {
    if (ir0.is_none() ||
        al_truthy(&(xa_be_x64_fr_frameless_p(fr))) ||
        al_truthy(&(xa_be_x64_fr_counted_p(fr))) ||
        (!xa_be_x64_fr_prof_fid(fr).is_none()) ||
        al_truthy(&(xa_be_x64_fr_has_simd(fr))) ||
        (xa_be_x64_fr_alloca_base(fr) < 0) ||
        al_truthy(&(has_fp_get_p))) {
        ir0
    } else if xa_be_x64_fr_saved_raw_offs(fr).is_none() {
        let ir = xa_be_x64_tc_ovf_leaf_fwd(ir0);
        if al_truthy(&(xa_be_x64_rcs_can_strip_frame_p(ir, None))) {
            xa_be_x64_rcs_strip_frame(ir, None, None)
        } else {
            ir
        }
    } else {
        let ir = xa_be_x64_tc_ovf_leaf_fwd(ir0);
        let sraw = xa_be_x64_fr_saved_raw_offs(fr);
        let sb = xa_be_x64_rcs_build_saved(sraw, None, HashMap::new(), 0);
        let cs_list = nth(0, sb);
        let cs_off_m = nth(1, sb);
        let cs_mask = nth(2, sb);
        let chk = xa_be_x64_rcs_check(ir, cs_off_m, None);
        if (!al_truthy(&(head(chk)))) {
            ir
        } else {
            let has_call = tail(chk);
            let ir_m = xa_be_x64_rcs_mask_sr(ir, cs_off_m, None);
            let sp = xa_be_x64_lv_split(ir_m, None, None, 0, None, None, None, mv_ret_p, None, HashMap::new());
            let blks_raw = nth(0, sp);
            let lbl_to_bid = nth(1, sp);
            let ret_mask = ((if al_truthy(&(nth(2, sp))) { 61759 } else { 61497 }) & (131071 ^ cs_mask));
            if blks_raw.is_none() {
                ir
            } else {
                let blks = xa_be_x64_lv_prep_blks(blks_raw, lbl_to_bid, call_arity_m, ret_mask, None);
                let nb = blks.len();
                let live_in_m = xa_be_x64_lv_solve(blks, nb);
                if live_in_m.is_none() {
                    ir
                } else {
                    let entry_in0 = xa_be_x64_lv_get(live_in_m, 0);
                    let entry_in = ((if entry_in0.is_none() { 0 } else { entry_in0 }) | (if pairp(clo_self_vids) { 1024 } else { 0 }));
                    let init_interf = xa_be_x64_rcs_ban_entry_live(cs_list, entry_in, HashMap::new());
                    let i0 = xa_be_x64_rcs_interf_blks(blks, 0, nb, cs_list, lbl_to_bid, live_in_m, call_arity_m, ret_mask, init_interf);
                    let asgn = xa_be_x64_rcs_assign(cs_list, i0, (if pairp(clo_self_vids) { 1024 } else { 0 }), HashMap::new(), HashMap::new());
                    let remap_m = head(asgn);
                    let drop_off_m = tail(asgn);
                    if (remap_m.len() == 0) {
                        ir
                    } else {
                        let ir_rw0 = xa_be_x64_rcs_rewrite(ir, remap_m, drop_off_m, None);
                        let old_hdr = xa_be_x64_nhr_hdr_tag(sraw);
                        let new_hdr = if (old_hdr == 0) {
                            0
                        } else {
                            xa_be_x64_nhr_hdr_tag(xa_be_x64_rcs_kept_raw_offs(sraw, drop_off_m, None))
                        };
                        let ir_rw = if (old_hdr == new_hdr) {
                            ir_rw0
                        } else {
                            xa_be_x64_rcs_patch_hdr(ir_rw0, old_hdr, new_hdr, None)
                        };
                        if ((!al_truthy(&(has_call))) &&
                            (drop_off_m.len() == xa_list_len(cs_list)) &&
                            al_truthy(&(xa_be_x64_rcs_can_strip_frame_p(ir_rw, None)))) {
                            xa_be_x64_rcs_strip_frame(ir_rw, None, None)
                        } else {
                            ir_rw
                        }
                    }
                }
            }
        }
    }
}

/// Backwards-compatible 5-argument callee-saved remapper entry point (`mv-ret-p` inferred from TC ops only).
pub fn xa_be_x64_remap_callee_saved(ir: Val, fr: Val, clo_self_vids: Val, has_fp_get_p: Val, call_arity_m: Val) -> Val {
    xa_be_x64_remap_callee_saved_ex(ir, fr, clo_self_vids, has_fp_get_p, call_arity_m, None)
}

/// Return `(cons rmask wmask)` of GPRs read/written by a pure/load/cmp instruction allowed in shrink-wrap hoisted
/// prefixes or clean early-exit bodies, or nil on disallowed ops (calls, stores, push/pop, branches, or unmodeled ops).
pub fn xa_be_x64_sw_pure_info(ins: Val, allow_gsi_p: Val) -> Val {
    let op = head(ins);
    match op {
        1 => {
            cons(al_wrap((1 << (nth(2, ins) & 63))), al_wrap((1 << (nth(1, ins) & 63))))
        }
        4 | 15 | 16 | 70 => {
            cons(0, al_wrap((1 << (nth(1, ins) & 63))))
        }
        10 | 13 => {
            cons(al_wrap((1 << (nth(1, ins) & 63))), 0)
        }
        22 | 28 | 263 => {
            cons((al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63)))), 0)
        }
        11 | 12 | 31 | 32 | 33 | 34 | 35 | 36 | 61 | 62 | 137 | 183 | 138 | 207 | 141 => {
            let b = al_wrap((1 << (nth(1, ins) & 63)));
            cons(b, b)
        }
        23 | 24 | 25 | 26 | 37 => {
            let db = al_wrap((1 << (nth(1, ins) & 63)));
            cons((db | al_wrap((1 << (nth(2, ins) & 63)))), db)
        }
        27 | 163 => {
            let d = nth(1, ins);
            let s = nth(2, ins);
            if (d == s) {
                cons(0, al_wrap((1 << (d & 63))))
            } else {
                cons((al_wrap((1 << (d & 63))) | al_wrap((1 << (s & 63)))), al_wrap((1 << (d & 63))))
            }
        }
        56 | 69 | 77 | 78 | 189 | 139 => {
            cons(al_wrap((1 << (nth(2, ins) & 63))), al_wrap((1 << (nth(1, ins) & 63))))
        }
        2 | 14 | 38 | 135 | 143 | 245 | 261 => {
            cons(al_wrap((1 << (nth(2, ins) & 63))), al_wrap((1 << (nth(1, ins) & 63))))
        }
        40 | 42 | 44 | 187 | 120 | 148 | 246 | 247 => {
            cons(
                (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))),
                al_wrap((1 << (nth(1, ins) & 63)))
            )
        }
        76 => {
            let db = al_wrap((1 << (nth(2, ins) & 63)));
            cons((db | al_wrap((1 << (nth(3, ins) & 63)))), db)
        }
        140 => {
            let b = al_wrap((1 << (nth(2, ins) & 63)));
            cons(b, b)
        }
        145 => {
            cons(al_wrap((1 << (nth(3, ins) & 63))), al_wrap((1 << (nth(2, ins) & 63))))
        }
        150 => {
            if al_truthy(&(allow_gsi_p)) {
                cons(0, 0)
            } else {
                None
            }
        }
        _ => {
            None
        }
    }
}

/// Return the bitmask of GPRs read or written by a pure/load/cmp instruction allowed in shrink-wrap hoisted prefixes
/// or clean early-exit bodies (returns -1 on disallowed ops such as calls, stores, push/pop, or branches).
pub fn xa_be_x64_sw_pure_rw(ins: Val, allow_gsi_p: Val) -> Val {
    let pi = xa_be_x64_sw_pure_info(ins, allow_gsi_p);
    if pi.is_none() {
        -1
    } else {
        (head(pi) | tail(pi))
    }
}

/// True when `r` is a callee-saved GPR (`rbx`=3, `r12`=12, `r13`=13, `r14`=14, `r15`=15) eligible for entry-copy sinking.
pub fn xa_be_x64_sw_cs_reg_p(r: Val) -> Val {
    ((r == 3) || ((r == 12) || ((r == 13) || ((r == 14) || (r == 15)))))
}

/// True when `r` is a caller-saved GPR (`rax,rcx,rdx,rsi,rdi,r8,r9,r10`, never `rsp`/`rbp`/`r11`/`r12`/`r13`) safe as
/// a sunk entry-copy source (none has low 3 bits == 4, so SIB substitution is always legal).
pub fn xa_be_x64_sw_caller_src_p(r: Val) -> Val {
    (
        (r == 0) ||
        ((r == 1) || ((r == 2) || ((r == 6) || ((r == 7) || ((r == 8) || ((r == 9) || (r == 10)))))))
    )
}

/// Verify every callee-saved GPR in `{3, 12, 13, 14, 15}` read by `rmask` has an active entry copy in `cs-copy-m`.
pub fn xa_be_x64_sw_cs_reads_ok_p(rmask: Val, cs_copy_m: Val) -> Val {
    (
        (((rmask & 8) == 0) || cs_copy_m.contains_key(3)) &&
        (
            (((rmask & 4096) == 0) || cs_copy_m.contains_key(12)) &&
            (
                (((rmask & 8192) == 0) || cs_copy_m.contains_key(13)) &&
                (
                    (((rmask & 16384) == 0) || cs_copy_m.contains_key(14)) &&
                    (((rmask & 32768) == 0) || cs_copy_m.contains_key(15))
                )
            )
        )
    )
}

/// Verify no callee-saved GPR read by `rmask` maps via `cs-copy-m` to a source register already overwritten in `written`.
pub fn xa_be_x64_sw_cs_srcs_unclob_p(rmask: Val, cs_copy_m: Val, written: Val) -> Val {
    (
        (((rmask & 8) == 0) || ((written & al_wrap((1 << (cs_copy_m.get(3) & 63)))) == 0)) &&
        (
            (((rmask & 4096) == 0) || ((written & al_wrap((1 << (cs_copy_m.get(12) & 63)))) == 0)) &&
            (
                (((rmask & 8192) == 0) || ((written & al_wrap((1 << (cs_copy_m.get(13) & 63)))) == 0)) &&
                (
                    (((rmask & 16384) == 0) || ((written & al_wrap((1 << (cs_copy_m.get(14) & 63)))) == 0)) &&
                    (((rmask & 32768) == 0) || ((written & al_wrap((1 << (cs_copy_m.get(15) & 63)))) == 0))
                )
            )
        )
    )
}

/// Forward-substitute `cs-copy-m` into a straight-line pure body, checking `forbid-wm` and source clobbers;
/// returns `(list t rewritten-body written-mask)` or `(list nil nil 0)`.
pub fn xa_be_x64_sw_subst_body(body: Val, cs_copy_m: Val, written: Val, forbid_wm: Val, allow_gsi_p: Val, acc: Val) -> Val {
    if body.is_none() {
        vec![true, reverse(acc), written]
    } else {
        let ins = head(body);
        let pi = xa_be_x64_sw_pure_info(ins, allow_gsi_p);
        if pi.is_none() {
            vec![None, None, 0]
        } else {
            let rm = head(pi);
            let wm = tail(pi);
            if ((!((rm & 48) == 0)) ||
                (!((wm & forbid_wm) == 0)) ||
                (!(al_truthy(&(xa_be_x64_sw_cs_reads_ok_p(rm, cs_copy_m))))) ||
                (!(al_truthy(&(xa_be_x64_sw_cs_srcs_unclob_p(rm, cs_copy_m, written)))))) {
                vec![None, None, 0]
            } else {
                let rw = (if (cs_copy_m.len() == 0) { ins } else { xa_be_x64_rcs_subst_ins(ins, cs_copy_m) });
                if al_eq(rw, sym("drop")) {
                    xa_be_x64_sw_subst_body(tail(body), cs_copy_m, written, forbid_wm, allow_gsi_p, acc)
                } else {
                    xa_be_x64_sw_subst_body(tail(body), cs_copy_m, (written | wm), forbid_wm, allow_gsi_p, cons(rw, acc))
                }
            }
        }
    }
}

/// Index the first occurrence of each local label for split-exit checks. IR tails are shared, not copied.
// local
fn xa_be_x64_sw_local_tails(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        if ((head(ins) == 0) && al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins))))) {
            let lbl = nth(1, ins);
            xa_be_x64_sw_local_tails(tail(xs), (if m.contains_key(lbl) { m } else { map_put(m, lbl, tail(xs)) }))
        } else {
            xa_be_x64_sw_local_tails(tail(xs), m)
        }
    }
}

/// Split a framed function IR into `(list pre-pro pro-rev rest spill-reg-mask)` for early-exit shrink-wrapping,
/// absorbing up to 2 initial entry-param spills `(3 5 off caller-reg)` right after the prologue; returns nil on mismatch.
pub fn xa_be_x64_sw_split_pro(xs: Val, phase: Val, pre_acc: Val, pro_acc: Val, nsp: Val, spill_m: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        match phase {
            0 => {
                if ((op == 0) ||
                    (ins == vec![70, 11, 504]) ||
                    (ins == vec![22, 4, 11]) ||
                    (ins == vec![5, "be", "rt_sb_stack_err"])) {
                    xa_be_x64_sw_split_pro(tail(xs), 0, cons(ins, pre_acc), pro_acc, nsp, spill_m)
                } else if (ins == vec![18, 5]) {
                    xa_be_x64_sw_split_pro(tail(xs), 1, pre_acc, cons(ins, pro_acc), nsp, spill_m)
                } else {
                    None
                }
            }
            1 => {
                if (ins == vec![1, 5, 4]) {
                    xa_be_x64_sw_split_pro(tail(xs), 2, pre_acc, cons(ins, pro_acc), nsp, spill_m)
                } else {
                    None
                }
            }
            2 => {
                if ((op == 20) && numberp(nth(1, ins))) {
                    xa_be_x64_sw_split_pro(tail(xs), 3, pre_acc, cons(ins, pro_acc), nsp, spill_m)
                } else {
                    None
                }
            }
            3 => {
                if (((op == 18) &&
                        al_truthy(&({
                            let r = nth(1, ins);
                            ((r == 3) || ((r == 14) || (r == 15)))
                        }))) ||
                    (ins == vec![20, 7])) {
                    xa_be_x64_sw_split_pro(tail(xs), 3, pre_acc, cons(ins, pro_acc), nsp, spill_m)
                } else if ((op == 12) && (nth(1, ins) == 4)) {
                    xa_be_x64_sw_split_pro(tail(xs), 4, pre_acc, cons(ins, pro_acc), nsp, spill_m)
                } else {
                    xa_be_x64_sw_split_pro(xs, 4, pre_acc, pro_acc, nsp, spill_m)
                }
            }
            4 => {
                if ((op == 3) &&
                    (nth(1, ins) == 5) &&
                    (nth(2, ins) < -8) &&
                    al_truthy(&(xa_be_x64_sw_cs_reg_p(nth(3, ins))))) {
                    xa_be_x64_sw_split_pro(tail(xs), 4, pre_acc, cons(ins, pro_acc), nsp, spill_m)
                } else if ((op == 142) && (nth(1, ins) == 5) && (nth(2, ins) < -8) && (nth(3, ins) == 7)) {
                    xa_be_x64_sw_split_pro(tail(xs), 4, pre_acc, cons(ins, pro_acc), nsp, spill_m)
                } else {
                    xa_be_x64_sw_split_pro(xs, 5, pre_acc, pro_acc, nsp, spill_m)
                }
            }
            5 => {
                if ((nsp < 2) &&
                    (op == 3) &&
                    (nth(1, ins) == 5) &&
                    (nth(2, ins) < -8) &&
                    al_truthy(&({
                        let r = nth(3, ins);
                        ((r == 0) || ((r == 1) || ((r == 2) || ((r == 6) || ((r == 7) || ((r == 8) || (r == 9)))))))
                    }))) {
                    xa_be_x64_sw_split_pro(tail(xs), 5, pre_acc, cons(ins, pro_acc), al_wrap((nsp + 1)), (spill_m | al_wrap((1 << (nth(3, ins) & 63)))))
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

/// Parse a clean epilogue tail `[0..5 callee restores]; (1 4 5); (19 5); (21) | (7 ext-lbl)`, returning the terminator or nil.
pub fn xa_be_x64_sw_parse_epi(xs: Val, nrest: Val) -> Val {
    if xs.is_none() {
        None
    } else if ((nrest < 5) &&
        (head(head(xs)) == 2) &&
        (nth(2, head(xs)) == 5) &&
        (nth(3, head(xs)) < 0) &&
        al_truthy(&(xa_be_x64_sw_cs_reg_p(nth(1, head(xs)))))) {
        xa_be_x64_sw_parse_epi(tail(xs), al_wrap((nrest + 1)))
    } else if ((head(xs) == vec![1, 4, 5]) &&
        pairp(tail(xs)) &&
        (nth(1, xs) == vec![19, 5]) &&
        pairp(tail(tail(xs)))) {
        let tm = nth(2, xs);
        let top = head(tm);
        if (top == 21) {
            tm
        } else if ((top == 7) && (!(al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, tm))))))) {
            tm
        } else {
            None
        }
    } else {
        None
    }
}

/// Parse a clean early-exit block body (0..6 pure ops + clean epilogue), returning `(cons body term)` or nil.
/// When `allow-empty-tail-p` is nil, reject empty-body external tailcalls `(7 ext)` so downstream `xa-peep-opt`
/// never threads `(5 cc L); L: (7 ext)` into a cross-function `jcc` disallowed by `alien-ir-verify`.
pub fn xa_be_x64_sw_parse_exit_body(xs: Val, k: Val, acc: Val, allow_empty_tail_p: Val) -> Val {
    let epi = xa_be_x64_sw_parse_epi(xs, 0);
    if (!epi.is_none()) {
        if (acc.is_none() && (head(epi) == 7) && (!al_truthy(&(allow_empty_tail_p)))) {
            None
        } else {
            cons(reverse(acc), epi)
        }
    } else if (xs.is_none() || (k >= 6)) {
        None
    } else {
        let ins = head(xs);
        let rw = xa_be_x64_sw_pure_rw(ins, true);
        let dm = xa_be_x64_rcs_def_mask(ins, None);
        if ((rw >= 0) && ((rw & 48) == 0) && ((dm & 61496) == 0)) {
            xa_be_x64_sw_parse_exit_body(tail(xs), al_wrap((k + 1)), cons(ins, acc), allow_empty_tail_p)
        } else {
            None
        }
    }
}

/// Parse the bounded 1-hop split shape before looking up its continuation. The caller still checks incoming RFLAGS.
/// Returns `(list 'split chk-body cc2 L_framed eb)` or nil.
pub fn xa_be_x64_sw_parse_split_exit(xs: Val, k: Val, acc: Val, allow_empty_tail_p: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 5) && al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(2, ins))))) {
            let eb = xa_be_x64_sw_parse_exit_body(tail(xs), 0, None, allow_empty_tail_p);
            if eb.is_none() {
                None
            } else {
                vec![sym("split"), reverse(acc), nth(1, ins), nth(2, ins), eb]
            }
        } else if (k >= 3) {
            None
        } else {
            let pi = xa_be_x64_sw_pure_info(ins, None);
            if ((!pi.is_none()) && ((head(pi) & 48) == 0) && ((tail(pi) & 61496) == 0)) {
                xa_be_x64_sw_parse_split_exit(tail(xs), al_wrap((k + 1)), cons(ins, acc), allow_empty_tail_p)
            } else {
                None
            }
        }
    }
}

/// Collect candidate local `jcc` target labels reachable in the pure straight-line entry prefix (sinking entry copies
/// `mov cs, caller` into `cs-copy-m`), as a fast O(1) filter before scanning exit blocks.
pub fn xa_be_x64_sw_prefix_cands(xs: Val, cs_copy_m: Val, forbid_wm: Val, written: Val, cand_m: Val) -> Val {
    if xs.is_none() {
        cand_m
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (op == 5) {
            let tgt = nth(2, ins);
            if al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt))) {
                xa_be_x64_sw_prefix_cands(tail(xs), cs_copy_m, forbid_wm, written, map_put((if cand_m.is_none() { HashMap::new() } else { cand_m }), tgt, true))
            } else {
                cand_m
            }
        } else if ((op == 1) &&
            al_truthy(&(xa_be_x64_sw_cs_reg_p(nth(1, ins)))) &&
            al_truthy(&(xa_be_x64_sw_caller_src_p(nth(2, ins)))) &&
            (!(cs_copy_m.contains_key(nth(1, ins)))) &&
            ((written & al_wrap((1 << (nth(2, ins) & 63)))) == 0)) {
            xa_be_x64_sw_prefix_cands(tail(xs), map_put(cs_copy_m, nth(1, ins), nth(2, ins)), (forbid_wm | al_wrap((1 << (nth(2, ins) & 63)))), written, cand_m)
        } else if ((op == 3) &&
            (nth(1, ins) == 5) &&
            (nth(2, ins) < -8) &&
            al_truthy(&(xa_be_x64_sw_caller_src_p(nth(3, ins)))) &&
            ((written & al_wrap((1 << (nth(3, ins) & 63)))) == 0)) {
            xa_be_x64_sw_prefix_cands(tail(xs), cs_copy_m, (forbid_wm | al_wrap((1 << (nth(3, ins) & 63)))), written, cand_m)
        } else {
            let pi = xa_be_x64_sw_pure_info(ins, None);
            if ((!pi.is_none()) &&
                ((head(pi) & 48) == 0) &&
                ((tail(pi) & forbid_wm) == 0) &&
                al_truthy(&(xa_be_x64_sw_cs_reads_ok_p(head(pi), cs_copy_m)))) {
                xa_be_x64_sw_prefix_cands(tail(xs), cs_copy_m, forbid_wm, (written | tail(pi)), cand_m)
            } else {
                cand_m
            }
        }
    }
}

/// True when `xs` is a cold straight-line noreturn trap body ending in `(9 noreturn-rt) (75)` within `k` ops
/// and `r11` is dead on entry (never read before overwritten, so `.Lswp_` stack-guard writes to `r11` are safe).
pub fn xa_be_x64_sw_trap_body_p(xs: Val, k: Val, r11_def_p: Val) -> Val {
    if (xs.is_none() || (k < 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (op == 9) {
            if al_truthy(&(xa_be_x64_gcd_noreturn_lbl_p(nth(1, ins)))) {
                (pairp(tail(xs)) && (head(tail(xs)) == vec![75]))
            } else {
                None
            }
        } else if ((op == 0) ||
            (op == 5) ||
            (op == 6) ||
            (op == 7) ||
            (op == 8) ||
            (op == 18) ||
            (op == 19) ||
            (op == 20) ||
            (op == 21) ||
            (op == 53) ||
            (op == 59) ||
            (op == 60)) {
            None
        } else if al_truthy(&(r11_def_p)) {
            xa_be_x64_sw_trap_body_p(tail(xs), al_wrap((k - 1)), true)
        } else if ((((op == 4) || (op == 15) || (op == 16) || (op == 70)) && (nth(1, ins) == 11)) ||
            (((op == 1) ||
                    (op == 2) ||
                    (op == 14) ||
                    (op == 38) ||
                    (op == 135) ||
                    (op == 143) ||
                    (op == 245) ||
                    (op == 261)) &&
                (nth(1, ins) == 11) &&
                (!(nth(2, ins) == 11))) ||
            ((op == 163) && (nth(1, ins) == 11) && (nth(2, ins) == 11))) {
            xa_be_x64_sw_trap_body_p(tail(xs), al_wrap((k - 1)), true)
        } else {
            let gm = xa_be_x64_ccw_ins_gpr_mask(ins);
            if ((gm >= 0) && ((gm & 2048) == 0)) {
                xa_be_x64_sw_trap_body_p(tail(xs), al_wrap((k - 1)), None)
            } else {
                None
            }
        }
    }
}

/// Collect clean direct, 1-hop split, or cold noreturn trap targets for prefix shrink-wrapping (SysV-only caller).
pub fn xa_be_x64_sw_collect_exits(xs: Val, full_rest: Val, cand_m: Val, allow_empty_tail_p: Val, allow_split_p: Val, forbid_m: Val, win64_p: Val, tails: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        if ((head(ins) == 0) && cand_m.contains_key(nth(1, ins))) {
            let eb = xa_be_x64_sw_parse_exit_body(tail(xs), 0, None, allow_empty_tail_p);
            if (!eb.is_none()) {
                xa_be_x64_sw_collect_exits(tail(xs), full_rest, cand_m, allow_empty_tail_p, allow_split_p, forbid_m, win64_p, tails, map_put(m, nth(1, ins), cons(sym("direct"), eb)))
            } else {
                let split = if al_truthy(&(allow_split_p)) {
                    xa_be_x64_sw_parse_split_exit(tail(xs), 0, None, allow_empty_tail_p)
                } else {
                    None
                };
                if split.is_none() {
                    let index = (if tails.is_none() { xa_be_x64_sw_local_tails(full_rest, HashMap::new()) } else { tails });
                    let lcfg = xa_be_x64_sw_parse_leaf_cfg(nth(1, ins), index, forbid_m, win64_p);
                    let m1 = (if (!lcfg.is_none()) { map_put(m, nth(1, ins), lcfg) } else { (if (al_truthy(&(allow_split_p)) &&
                        al_truthy(&(xa_be_x64_sw_trap_body_p(tail(xs), 16, None))) &&
                        al_truthy(&(xa_be_x64_peep_flags_dead_next_p(tail(xs), None, 16)))) { map_put(m, nth(1, ins), sym("trap")) } else { m }) });
                    xa_be_x64_sw_collect_exits(tail(xs), full_rest, cand_m, allow_empty_tail_p, allow_split_p, forbid_m, win64_p, index, m1)
                } else {
                    let index = (if tails.is_none() { xa_be_x64_sw_local_tails(full_rest, HashMap::new()) } else { tails });
                    let target = index.get(nth(3, split));
                    let m1 = if al_truthy(&(xa_be_x64_peep_flags_dead_next_p(target, None, 16))) {
                        map_put(m, nth(1, ins), split)
                    } else {
                        m
                    };
                    xa_be_x64_sw_collect_exits(tail(xs), full_rest, cand_m, allow_empty_tail_p, allow_split_p, forbid_m, win64_p, index, m1)
                }
            }
        } else {
            xa_be_x64_sw_collect_exits(tail(xs), full_rest, cand_m, allow_empty_tail_p, allow_split_p, forbid_m, win64_p, tails, m)
        }
    }
}

/// Build a validated frameless exit stub spec for `spec` under active `cs-copy-m`, `forbid-wm`, `sunk-movs`, and
/// `allow-empty-tail-p` (re-checking emptiness after `'drop` self-move elision so `xa-peephole-o2` never threads a
/// cross-function `jcc` disallowed by `alien-ir-verify`), or nil.
pub fn xa_be_x64_sw_build_stub(spec: Val, cs_copy_m: Val, forbid_wm: Val, sunk_movs: Val, allow_empty_tail_p: Val) -> Val {
    if al_eq(head(spec), sym("leaf-cfg")) {
        spec
    } else if al_eq(head(spec), sym("direct")) {
        let eb = tail(spec);
        let term = tail(eb);
        let sb = xa_be_x64_sw_subst_body(head(eb), cs_copy_m, 0, 61496, true, None);
        if (al_truthy(&(nth(0, sb))) &&
            (al_truthy(&(allow_empty_tail_p)) || (!(head(term) == 7)) || pairp(nth(1, sb)))) {
            vec![sym("direct"), nth(1, sb), term]
        } else {
            None
        }
    } else {
        let chk_body = nth(1, spec);
        let cc2 = nth(2, spec);
        let lfrm = nth(3, spec);
        let eb = nth(4, spec);
        let term = tail(eb);
        let sb1 = xa_be_x64_sw_subst_body(chk_body, cs_copy_m, 0, forbid_wm, None, None);
        if (!(al_truthy(&(nth(0, sb1))))) {
            None
        } else {
            let sb2 = xa_be_x64_sw_subst_body(head(eb), cs_copy_m, nth(2, sb1), 61496, true, None);
            if (al_truthy(&(nth(0, sb2))) &&
                (al_truthy(&(allow_empty_tail_p)) || (!(head(term) == 7)) || pairp(nth(1, sb2)))) {
                vec![sym("split"), nth(1, sb1), cc2, lfrm, nth(1, sb2), term, reverse(sunk_movs), cs_copy_m]
            } else {
                None
            }
        }
    }
}

/// Scan the straight-line entry prefix of `rest` for the longest hoistable sequence ending at a validated early-exit
/// `jcc` where RFLAGS is dead before entering the prologue; sinks `mov cs, caller` copies into `sunk-movs`.
pub fn xa_be_x64_sw_scan_prefix(xs: Val, clean_exits: Val, cs_copy_m: Val, sunk_movs: Val, forbid_wm: Val, written: Val, allow_et: Val, pfx_acc: Val, best: Val) -> Val {
    if xs.is_none() {
        best
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        let op = head(ins);
        if (op == 5) {
            let lex = nth(2, ins);
            let spec = (if clean_exits.contains_key(lex) { clean_exits.get(lex) } else { None });
            if al_eq(spec, sym("trap")) {
                xa_be_x64_sw_scan_prefix(r1, clean_exits, cs_copy_m, sunk_movs, forbid_wm, written, allow_et, cons(vec![sym("sw-trap"), nth(1, ins), lex, reverse(sunk_movs)], pfx_acc), best)
            } else if spec.is_none() {
                best
            } else {
                let built = xa_be_x64_sw_build_stub(spec, cs_copy_m, forbid_wm, sunk_movs, allow_et);
                if built.is_none() {
                    best
                } else {
                    let pfx1 = cons(vec![sym("sw-br"), nth(1, ins), lex, built], pfx_acc);
                    let nbest = if al_truthy(&(xa_be_x64_peep_flags_dead_next_p(r1, None, 16))) {
                        vec![pfx1, r1, reverse(sunk_movs)]
                    } else {
                        best
                    };
                    xa_be_x64_sw_scan_prefix(r1, clean_exits, cs_copy_m, sunk_movs, forbid_wm, written, allow_et, pfx1, nbest)
                }
            }
        } else if ((op == 1) &&
            al_truthy(&(xa_be_x64_sw_cs_reg_p(nth(1, ins)))) &&
            al_truthy(&(xa_be_x64_sw_caller_src_p(nth(2, ins)))) &&
            (!(cs_copy_m.contains_key(nth(1, ins)))) &&
            ((written & al_wrap((1 << (nth(2, ins) & 63)))) == 0)) {
            xa_be_x64_sw_scan_prefix(r1, clean_exits, map_put(cs_copy_m, nth(1, ins), nth(2, ins)), cons(ins, sunk_movs), (forbid_wm | al_wrap((1 << (nth(2, ins) & 63)))), written, allow_et, pfx_acc, best)
        } else if ((op == 3) &&
            (nth(1, ins) == 5) &&
            (nth(2, ins) < -8) &&
            al_truthy(&(xa_be_x64_sw_caller_src_p(nth(3, ins)))) &&
            ((written & al_wrap((1 << (nth(3, ins) & 63)))) == 0)) {
            xa_be_x64_sw_scan_prefix(r1, clean_exits, cs_copy_m, cons(ins, sunk_movs), (forbid_wm | al_wrap((1 << (nth(3, ins) & 63)))), written, allow_et, pfx_acc, best)
        } else {
            let pi = xa_be_x64_sw_pure_info(ins, None);
            if ((!pi.is_none()) &&
                ((head(pi) & 48) == 0) &&
                ((tail(pi) & forbid_wm) == 0) &&
                al_truthy(&(xa_be_x64_sw_cs_reads_ok_p(head(pi), cs_copy_m)))) {
                let rw = (if (cs_copy_m.len() == 0) { ins } else { xa_be_x64_rcs_subst_ins(ins, cs_copy_m) });
                xa_be_x64_sw_scan_prefix(r1, clean_exits, cs_copy_m, sunk_movs, forbid_wm, (written | tail(pi)), allow_et, (if al_eq(rw, sym("drop")) { pfx_acc } else { cons(rw, pfx_acc) }), best)
            } else {
                best
            }
        }
    }
}

/// Map a SysV GPR argument register id (`rdi=7,rsi=6,rdx=2,rcx=1,r8=8,r9=9`) to its 0..5 GPR parameter index, or -1.
pub fn xa_be_x64_sw_arg_reg_idx(r: Val) -> Val {
    match r {
        7 => {
            0
        }
        6 => {
            1
        }
        2 => {
            2
        }
        1 => {
            3
        }
        8 => {
            4
        }
        9 => {
            5
        }
        _ => {
            -1
        }
    }
}

/// Build map `gidx -> bool` indicating whether the `gidx`-th GPR parameter of `params` has GC-tagged AIR type `"val"`.
pub fn xa_be_x64_sw_val_param_map(params: Val, gidx: Val, m: Val) -> Val {
    if params.is_none() {
        m
    } else {
        let pty = xa_air_v_param_type(head(params));
        let rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(pty));
        if (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd"))) {
            xa_be_x64_sw_val_param_map(tail(params), gidx, m)
        } else {
            xa_be_x64_sw_val_param_map(tail(params), al_wrap((gidx + 1)), map_put(m, gidx, (pty.to_string() == "val")))
        }
    }
}

/// Collect distinct GC-tagged `"val"` incoming argument registers from `cs-map` (returning nil if any value is not
/// a distinct SysV GPR `"val"` parameter).
pub fn xa_be_x64_sw_save_args(ks: Val, cs_map: Val, vp_m: Val, seen: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        let ar = cs_map.get(head(ks));
        let gi = xa_be_x64_sw_arg_reg_idx(ar);
        if ((gi >= 0) && al_eq(vp_m.get(gi), true) && (!seen.contains_key(ar))) {
            xa_be_x64_sw_save_args(tail(ks), cs_map, vp_m, map_put(seen, ar, true), cons(ar, acc))
        } else {
            None
        }
    }
}

/// Compute the 16-bit register bitmask for a list of hardware GPR ids.
pub fn xa_be_x64_sw_args_mask(rs: Val, m: Val) -> Val {
    if rs.is_none() {
        m
    } else {
        xa_be_x64_sw_args_mask(tail(rs), (m | al_wrap((1 << (head(rs) & 63)))))
    }
}

/// Extract the first `push-i N` (`op 20`) header value from prologue `pro`, or -1.
pub fn xa_be_x64_sw_pro_hdr(pro: Val) -> Val {
    if pro.is_none() {
        -1
    } else if (head(head(pro)) == 20) {
        nth(1, head(pro))
    } else {
        xa_be_x64_sw_pro_hdr(tail(pro))
    }
}

/// Find label `(0 lbl)` in `xs` starting at index `idx`, returning `(cons idx-after-lbl tail-after-lbl)` or nil.
pub fn xa_be_x64_sw_find_lbl(xs: Val, lbl: Val, idx: Val) -> Val {
    if xs.is_none() {
        None
    } else if ((head(head(xs)) == 0) && (nth(1, head(xs)) == lbl)) {
        cons(al_wrap((idx + 1)), tail(xs))
    } else {
        xa_be_x64_sw_find_lbl(tail(xs), lbl, al_wrap((idx + 1)))
    }
}

/// Return true if any call instruction in block `insts` has >1 live destination vregs (actually receiving MV lanes).
pub fn xa_be_x64_blk_has_mv_dst_p(insts: Val, i: Val, n: Val, use_cnt_m: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        if (al_truthy(&(xa_air_v_any_call_op_p(xa_air_inst_op(ins)))) &&
            al_truthy(&({
                let dsts = xa_air_inst_dsts(ins);
                (xa_list_len((if use_cnt_m.is_none() { dsts } else { xa_be_x64_mv_live_dsts(dsts, use_cnt_m) })) > 1)
            }))) {
            true
        } else {
            xa_be_x64_blk_has_mv_dst_p(insts, al_wrap((i + 1)), n, use_cnt_m)
        }
    }
}

/// Return true if any block in `air-l-fn` has a call with >1 live destination vregs (multi-value receive).
pub fn xa_be_x64_fn_has_mv_call_loop(blks: Val, i: Val, n: Val, use_cnt_m: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i));
        xa_be_x64_blk_has_mv_dst_p(insts, 0, xa_air_v_ninsts(insts), use_cnt_m)
    })) {
        true
    } else {
        xa_be_x64_fn_has_mv_call_loop(blks, al_wrap((i + 1)), n, use_cnt_m)
    }
}

/// Return true if IR list `xs` reads the `gs:[224]` MV marker (`(70 _ 224)`).
pub fn xa_be_x64_ir_reads_mv_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if ((head(head(xs)) == 70) && (nth(2, head(xs)) == 224)) {
        true
    } else {
        xa_be_x64_ir_reads_mv_p(tail(xs))
    }
}

/// True for direct callees safe to outline in a `.Lswm_` mini-frame: either proven single-value via `sv-m`/`rt-sv-p`
/// (excluding `rt_cmp`), or a standard SysV non-`rt_cmp` `mv-user-call-p` callee when `no-mv-rx-p` proves the caller
/// never consumes secondary MV return lanes (`rdx`/`rcx`/`r8`/`gs:[224]`) so `.Lswp_` arg reloads cannot clobber them.
pub fn xa_be_x64_sw_fc_callee_ok_p(tgt: Val, sv_m: Val, no_mv_rx_p: Val) -> Val {
    if (!(tgt == "rt_cmp")) {
        if ((!sv_m.is_none()) && sv_m.contains_key(tgt)) {
            true
        } else {
            al_or(
                xa_be_x64_peep_rt_sv_p(tgt),
                || (if al_truthy(&(no_mv_rx_p)) { xa_be_x64_mv_user_call_p(tgt) } else { None })
            )
        }
    } else {
        None
    }
}

/// Parse `0..4` setup moves before `(9 callee)`, substituting `cs-map` and rejecting flag-reading ops (`76`/`140`)
/// or cross-move write-before-read hazards; returns `(list setup-rw callee idx-after-call tail-after-call)` or nil.
pub fn xa_be_x64_sw_fc_setup(xs: Val, idx: Val, k: Val, cs_map: Val, sv_m: Val, no_mv_rx_p: Val, written_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 9) && al_truthy(&(xa_be_x64_sw_fc_callee_ok_p(nth(1, ins), sv_m, no_mv_rx_p)))) {
            vec![reverse(acc), nth(1, ins), al_wrap((idx + 1)), tail(xs)]
        } else if ((k >= 4) || (op == 76) || (op == 140)) {
            None
        } else {
            let pi = xa_be_x64_sw_pure_info(ins, None);
            if ((!pi.is_none()) &&
                ((head(pi) & 48) == 0) &&
                ((tail(pi) & 61496) == 0) &&
                al_truthy(&(xa_be_x64_sw_cs_reads_ok_p(head(pi), cs_map)))) {
                let rw = xa_be_x64_rcs_subst_ins(ins, cs_map);
                if al_eq(rw, sym("drop")) {
                    xa_be_x64_sw_fc_setup(tail(xs), al_wrap((idx + 1)), al_wrap((k + 1)), cs_map, sv_m, no_mv_rx_p, written_m, acc)
                } else {
                    let rpi = xa_be_x64_sw_pure_info(rw, None);
                    if ((!rpi.is_none()) && ((head(rpi) & written_m) == 0)) {
                        xa_be_x64_sw_fc_setup(tail(xs), al_wrap((idx + 1)), al_wrap((k + 1)), cs_map, sv_m, no_mv_rx_p, (written_m | tail(rpi)), cons(rw, acc))
                    } else {
                        None
                    }
                }
            } else {
                None
            }
        }
    }
}

/// Parse `1..4` post-call check ops (touching no callee-saved/rsp/rbp regs and writing none of `save-args-m`) ending
/// at `(5 cc_ret L_ret)`, returning `(list check-ops cc-ret lret slow-idx tail-after-jcc)` or nil.
pub fn xa_be_x64_sw_fc_check(xs: Val, idx: Val, k: Val, save_args_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 5) &&
            (k > 0) &&
            al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(2, ins)))) &&
            al_truthy(&(xa_be_x64_peep_flags_dead_next_p(tail(xs), None, 12)))) {
            vec![reverse(acc), nth(1, ins), nth(2, ins), al_wrap((idx + 1)), tail(xs)]
        } else if (k >= 4) {
            None
        } else {
            let pi = xa_be_x64_sw_pure_info(ins, None);
            if ((!pi.is_none()) && (((head(pi) | tail(pi)) & 61496) == 0) && ((tail(pi) & save_args_m) == 0)) {
                xa_be_x64_sw_fc_check(tail(xs), al_wrap((idx + 1)), al_wrap((k + 1)), save_args_m, cons(ins, acc))
            } else {
                None
            }
        }
    }
}

/// Detect a 1-call fast-return continuation at `lcont` in `rem`: `setup; call callee; check; jcc L_ret; L_slow`
/// where `L_ret` is a clean return epilogue touching no callee-saved regs. Returns `(list setup callee check cc-ret ret-body slow-idx)` or nil.
pub fn xa_be_x64_sw_parse_fast_call(rem: Val, lcont: Val, cs_map: Val, sv_m: Val, no_mv_rx_p: Val, save_args_m: Val) -> Val {
    let found = xa_be_x64_sw_find_lbl(rem, lcont, 0);
    if found.is_none() {
        None
    } else {
        let su = xa_be_x64_sw_fc_setup(tail(found), head(found), 0, cs_map, sv_m, no_mv_rx_p, 0, None);
        if su.is_none() {
            None
        } else {
            let ck = xa_be_x64_sw_fc_check(nth(3, su), nth(2, su), 0, save_args_m, None);
            if ck.is_none() {
                None
            } else {
                let ret_found = xa_be_x64_sw_find_lbl(rem, nth(2, ck), 0);
                if ret_found.is_none() {
                    None
                } else {
                    let eb = xa_be_x64_sw_parse_exit_body(tail(ret_found), 0, None, None);
                    if ((!eb.is_none()) && (head(tail(eb)) == 21)) {
                        let sb = xa_be_x64_sw_subst_body(head(eb), HashMap::new(), 0, 61496, true, None);
                        if al_truthy(&(nth(0, sb))) {
                            vec![nth(0, su), nth(1, su), nth(0, ck), nth(1, ck), nth(1, sb), nth(3, ck)]
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                }
            }
        }
    }
}

/// Push each incoming `"val"` argument register in `args` onto the counted mini-frame stack.
pub fn xa_be_x64_sw_push_args(args: Val, acc: Val) -> Val {
    if args.is_none() {
        acc
    } else {
        xa_be_x64_sw_push_args(tail(args), cons(vec![18, head(args)], acc))
    }
}

/// Collect caller-reg bitmask spilled by sunk `(3 5 off caller)` entries in `xs` for mini-frame safety.
// local
fn xa_be_x64_sw_sunk_spill_m(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let x = head(xs);
        xa_be_x64_sw_sunk_spill_m(tail(xs), (if (head(x) == 3) { (m | al_wrap((1 << (nth(3, x) & 63)))) } else { m }))
    }
}

/// Reload each saved argument register in `args` from mini-frame slots `[rbp-16], [rbp-24], ...` on the slow path.
pub fn xa_be_x64_sw_reload_args(args: Val, idx: Val, acc: Val) -> Val {
    if args.is_none() {
        acc
    } else {
        xa_be_x64_sw_reload_args(tail(args), al_wrap((idx + 1)), cons(vec![2, head(args), 5, al_wrap((-16 - al_wrap((8 * idx))))], acc))
    }
}

/// Splice injected `.Lsws_` labels from `inj-m` (`idx -> lbl`) into `xs` starting at instruction index `idx`.
pub fn xa_be_x64_sw_inject_lbls(xs: Val, idx: Val, inj_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let lbl = inj_m.get(idx);
        xa_be_x64_sw_inject_lbls(tail(xs), al_wrap((idx + 1)), inj_m, cons(head(xs), (if lbl.is_none() { acc } else { cons(vec![0, lbl], acc) })))
    }
}

/// Check mini-frame eligibility for a `'split` stub's `cs-copy-m`, returning the ordered list of `"val"` argument
/// registers to save in `.Lswm_` or nil when ineligible.
pub fn xa_be_x64_sw_mini_save_args(cs_copy_m: Val, air_l_fn: Val, fr: Val, pro: Val, spill_m: Val) -> Val {
    if ((!air_l_fn.is_none()) &&
        al_truthy(&(xa_be_x64_fr_counted_p(fr))) &&
        (cs_copy_m.len() > 0) &&
        (cs_copy_m.len() == xa_list_len(xa_be_x64_fr_saved_roots(fr)))) {
        let vp_m = xa_be_x64_sw_val_param_map(xa_air_fn_params(air_l_fn), 0, HashMap::new());
        let sa = xa_be_x64_sw_save_args(map_keys(cs_copy_m), cs_copy_m, vp_m, HashMap::new(), None);
        let ka = (if sa.is_none() { 0 } else { xa_list_len(sa) });
        let nt = xa_be_x64_fr_n_tot(fr);
        let ph = xa_be_x64_sw_pro_hdr(pro);
        if ((ka > 0) &&
            ((spill_m & (65535 ^ xa_be_x64_sw_args_mask(sa, 0))) == 0) &&
            (((ka == nt) && (ph == nt)) || ((ka < nt) && (ph >= 0) && (ph < nt)))) {
            sa
        } else {
            None
        }
    } else {
        None
    }
}

/// Drop redundant `(150 224 0)` clears from a mini-frame fast return whose SV callee already zeroed `gs:[224]`.
// local
fn xa_be_x64_sw_drop_mvclr(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (head(xs) == vec![150, 224, 0]) {
        xa_be_x64_sw_drop_mvclr(tail(xs), acc)
    } else {
        xa_be_x64_sw_drop_mvclr(tail(xs), cons(head(xs), acc))
    }
}

/// Materialize hoisted prefix `sw-br`/`sw-trap` entries into frameless `.Lsw_` exit stubs and deduplicated `.Lswp_`
/// prologue bridges (outlining eligible single-value 1-call fast-return split continuations into `.Lswm_` mini-frames).
pub fn xa_be_x64_sw_rewrite_pfx(xs: Val, pro: Val, rem: Val, air_l_fn: Val, fr: Val, spill_m: Val, sv_m: Val, use_cnt_m: Val, stub_lbl_m: Val, inj_m: Val, cmod: Val, pfx_acc: Val, stubs_acc: Val) -> Val {
    if xs.is_none() {
        vec![reverse(pfx_acc), reverse(stubs_acc), inj_m, cmod]
    } else {
        let ins = head(xs);
        if al_eq(head(ins), sym("sw-trap")) {
            let cc = nth(1, ins);
            let ltrap = nth(2, ins);
            let smovs = nth(3, ins);
            let tkey = cons(ltrap, xa_list_len(smovs));
            if stub_lbl_m.contains_key(tkey) {
                xa_be_x64_sw_rewrite_pfx(tail(xs), pro, rem, air_l_fn, fr, spill_m, sv_m, use_cnt_m, stub_lbl_m, inj_m, cmod, cons(vec![5, cc, stub_lbl_m.get(tkey)], pfx_acc), stubs_acc)
            } else {
                let lp = xa_cmod_label(".Lswp_", cmod);
                let plbl = head(lp);
                let cmod1 = tail(lp);
                let st1 = cons(vec![7, ltrap], xa_rev_prepend(smovs, xa_rev_prepend(pro, cons(vec![0, plbl], stubs_acc))));
                xa_be_x64_sw_rewrite_pfx(tail(xs), pro, rem, air_l_fn, fr, spill_m, sv_m, use_cnt_m, map_put(stub_lbl_m, tkey, plbl), inj_m, cmod1, cons(vec![5, cc, plbl], pfx_acc), st1)
            }
        } else if al_eq(head(ins), sym("sw-br")) {
            let cc = nth(1, ins);
            let lex = nth(2, ins);
            let built = nth(3, ins);
            if (al_eq(head(built), sym("direct")) &&
                stub_lbl_m.contains_key(lex) &&
                (tail(stub_lbl_m.get(lex)) == built)) {
                xa_be_x64_sw_rewrite_pfx(tail(xs), pro, rem, air_l_fn, fr, spill_m, sv_m, use_cnt_m, stub_lbl_m, inj_m, cmod, cons(vec![5, cc, head(stub_lbl_m.get(lex))], pfx_acc), stubs_acc)
            } else {
                let lp = xa_cmod_label(".Lsw_", cmod);
                let slbl = head(lp);
                let cmod1 = tail(lp);
                if al_eq(head(built), sym("leaf-cfg")) {
                    let er = xa_be_x64_sw_emit_leaf_cfg(built, slbl, cmod1, stubs_acc);
                    xa_be_x64_sw_rewrite_pfx(tail(xs), pro, rem, air_l_fn, fr, spill_m, sv_m, use_cnt_m, stub_lbl_m, inj_m, tail(er), cons(vec![5, cc, slbl], pfx_acc), head(er))
                } else if al_eq(head(built), sym("direct")) {
                    let st1 = cons(nth(2, built), xa_rev_prepend(nth(1, built), cons(vec![0, slbl], stubs_acc)));
                    xa_be_x64_sw_rewrite_pfx(tail(xs), pro, rem, air_l_fn, fr, spill_m, sv_m, use_cnt_m, map_put(stub_lbl_m, lex, cons(slbl, built)), inj_m, cmod1, cons(vec![5, cc, slbl], pfx_acc), st1)
                } else {
                    let cs_copy_m = nth(7, built);
                    let save_args = xa_be_x64_sw_mini_save_args(cs_copy_m, air_l_fn, fr, pro, xa_be_x64_sw_sunk_spill_m(nth(6, built), spill_m));
                    let no_mv_rx_p = if pairp(save_args) {
                        if (!air_l_fn.is_none()) {
                            if al_truthy(&({
                                    let blks = xa_air_fn_blocks(air_l_fn);
                                    (!(al_truthy(&(xa_be_x64_fn_has_mv_call_loop(blks, 0, xa_air_v_nblks(blks), use_cnt_m)))))
                                })) {
                                (!al_truthy(&(xa_be_x64_ir_reads_mv_p(rem))))
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    };
                    let fc = if pairp(save_args) {
                        xa_be_x64_sw_parse_fast_call(rem, nth(3, built), cs_copy_m, sv_m, no_mv_rx_p, xa_be_x64_sw_args_mask(save_args, 0))
                    } else {
                        None
                    };
                    if (!fc.is_none()) {
                        let k_args = xa_list_len(save_args);
                        let lm_p = xa_cmod_label(".Lswm_", cmod1);
                        let mlbl = head(lm_p);
                        let lp2 = xa_cmod_label(".Lswp_", tail(lm_p));
                        let plbl = head(lp2);
                        let slow_i = nth(5, fc);
                        let has_si = inj_m.contains_key(slow_i);
                        let ls_p = if al_truthy(&(has_si)) {
                            cons(inj_m.get(slow_i), tail(lp2))
                        } else {
                            xa_cmod_label(".Lsws_", tail(lp2))
                        };
                        let slbl2 = head(ls_p);
                        let cmod2 = tail(ls_p);
                        let inj1 = (if al_truthy(&(has_si)) { inj_m } else { map_put(inj_m, slow_i, slbl2) });
                        let st1 = cons(
                            nth(5, built),
                            xa_rev_prepend(
                                nth(4, built),
                                cons(vec![5, nth(2, built), mlbl], xa_rev_prepend(nth(1, built), cons(vec![0, slbl], stubs_acc)))
                            )
                        );
                        let a0 = cons(vec![20, k_args], cons(vec![1, 5, 4], cons(vec![18, 5], cons(vec![0, mlbl], st1))));
                        let a1 = xa_be_x64_sw_push_args(save_args, a0);
                        let a2 = (if ((k_args & 1) == 0) { cons(vec![12, 4, 8], a1) } else { a1 });
                        let a3 = cons(vec![9, nth(1, fc)], xa_rev_prepend(nth(0, fc), a2));
                        let a4 = cons(vec![5, xa_be_x64_invert_cc(nth(3, fc)), plbl], xa_rev_prepend(nth(2, fc), a3));
                        let fc_sv_p = al_or(
                            xa_be_x64_peep_rt_sv_p(nth(1, fc)),
                            || ((!sv_m.is_none()) && sv_m.contains_key(nth(1, fc)))
                        );
                        let ret_body = (if al_truthy(&(fc_sv_p)) { xa_be_x64_sw_drop_mvclr(nth(4, fc), None) } else { nth(4, fc) });
                        let a5 = cons(vec![21], cons(vec![19, 5], cons(vec![1, 4, 5], xa_rev_prepend(ret_body, a4))));
                        let a6 = xa_be_x64_sw_reload_args(save_args, 0, cons(vec![0, plbl], a5));
                        let a7 = cons(
                            vec![7, slbl2],
                            xa_rev_prepend(nth(6, built), xa_rev_prepend(pro, cons(vec![19, 5], cons(vec![1, 4, 5], a6))))
                        );
                        xa_be_x64_sw_rewrite_pfx(tail(xs), pro, rem, air_l_fn, fr, spill_m, sv_m, use_cnt_m, stub_lbl_m, inj1, cmod2, cons(vec![5, cc, slbl], pfx_acc), a7)
                    } else {
                        let lp2 = xa_cmod_label(".Lswp_", cmod1);
                        let plbl = head(lp2);
                        let cmod2 = tail(lp2);
                        let st1 = cons(
                            nth(5, built),
                            xa_rev_prepend(
                                nth(4, built),
                                cons(vec![5, nth(2, built), plbl], xa_rev_prepend(nth(1, built), cons(vec![0, slbl], stubs_acc)))
                            )
                        );
                        let st2 = cons(
                            vec![7, nth(3, built)],
                            xa_rev_prepend(nth(6, built), xa_rev_prepend(pro, cons(vec![0, plbl], st1)))
                        );
                        xa_be_x64_sw_rewrite_pfx(tail(xs), pro, rem, air_l_fn, fr, spill_m, sv_m, use_cnt_m, stub_lbl_m, inj_m, cmod2, cons(vec![5, cc, slbl], pfx_acc), st2)
                    }
                }
            }
        } else {
            xa_be_x64_sw_rewrite_pfx(tail(xs), pro, rem, air_l_fn, fr, spill_m, sv_m, use_cnt_m, stub_lbl_m, inj_m, cmod, cons(ins, pfx_acc), stubs_acc)
        }
    }
}

/// Pure-read entry loop shrink-wrapping (`xa-be-x64-sw-readloop-ret`): clones a small caller-saved read-only entry loop
/// (like `List` `tail-tak`'s `is-shorter-than`) before `pre-pro` + `pro` so early-return calls execute 100% framelessly
/// while preserving the original framed loop for self-tail-recursion.
// local
fn xa_be_x64_sw_rl_peel_cs(xs: Val, cs_m: Val, sunk: Val, forbid_wm: Val) -> Val {
    if xs.is_none() {
        vec![cs_m, reverse(sunk), forbid_wm, xs]
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 1) &&
            al_truthy(&(xa_be_x64_sw_cs_reg_p(nth(1, ins)))) &&
            al_truthy(&(xa_be_x64_sw_caller_src_p(nth(2, ins)))) &&
            (!(cs_m.contains_key(nth(1, ins)))) &&
            ((forbid_wm & al_wrap((1 << (nth(2, ins) & 63)))) == 0)) {
            xa_be_x64_sw_rl_peel_cs(tail(xs), map_put(cs_m, nth(1, ins), nth(2, ins)), cons(ins, sunk), (forbid_wm | al_wrap((1 << (nth(2, ins) & 63)))))
        } else {
            vec![cs_m, reverse(sunk), forbid_wm, xs]
        }
    }
}

/// Scan up to `left` pure read-only instructions after `cs-m` copies until `(7 L_ret)` immediately followed by `(0 L_slow)`.
/// Returns `(list body-fwd in-lbls-map ret-lbl slow-lbl tail-from-slow)` or nil.
// local
fn xa_be_x64_sw_rl_scan(xs: Val, cs_m: Val, forbid_wm: Val, left: Val, in_lbls: Val, acc: Val) -> Val {
    if (xs.is_none() || (left <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 7) &&
            pairp(tail(xs)) &&
            (head(head(tail(xs))) == 0) &&
            al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins)))) &&
            al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(tail(xs))))))) {
            vec![reverse(cons(ins, acc)), in_lbls, nth(1, ins), nth(1, head(tail(xs))), tail(xs)]
        } else if (op == 0) {
            if (!(al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins)))))) {
                None
            } else {
                xa_be_x64_sw_rl_scan(tail(xs), cs_m, forbid_wm, al_wrap((left - 1)), map_put(in_lbls, nth(1, ins), true), cons(ins, acc))
            }
        } else if ((op == 51) || (op == 5) || (op == 7)) {
            if ((!(op == 51)) &&
                (!(al_truthy(&(xa_be_x64_peep_local_lbl_p((if (op == 5) { nth(2, ins) } else { nth(1, ins) }))))))) {
                None
            } else {
                xa_be_x64_sw_rl_scan(tail(xs), cs_m, forbid_wm, al_wrap((left - 1)), in_lbls, cons(ins, acc))
            }
        } else {
            let pi = xa_be_x64_sw_pure_info(ins, None);
            if ((!pi.is_none()) &&
                ((head(pi) & 48) == 0) &&
                ((tail(pi) & forbid_wm) == 0) &&
                al_truthy(&(xa_be_x64_sw_cs_reads_ok_p(head(pi), cs_m)))) {
                let rw = xa_be_x64_rcs_subst_ins(ins, cs_m);
                xa_be_x64_sw_rl_scan(tail(xs), cs_m, forbid_wm, al_wrap((left - 1)), in_lbls, (if al_eq(rw, sym("drop")) { acc } else { cons(rw, acc) }))
            } else {
                None
            }
        }
    }
}

/// Validate branch/jump targets in `body` (every target in `in-lbls`, `ret-lbl`, or `slow-lbl`; at least 1 back-edge).
// local
fn xa_be_x64_sw_rl_tgts_ok(xs: Val, in_lbls: Val, ret_lbl: Val, slow_lbl: Val, seen_lbls: Val, has_back: Val) -> Val {
    if xs.is_none() {
        has_back
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (op == 0) {
            xa_be_x64_sw_rl_tgts_ok(tail(xs), in_lbls, ret_lbl, slow_lbl, map_put(seen_lbls, nth(1, ins), true), has_back)
        } else if ((op == 5) || (op == 7)) {
            let tgt = (if (op == 5) { nth(2, ins) } else { nth(1, ins) });
            if in_lbls.contains_key(tgt) {
                xa_be_x64_sw_rl_tgts_ok(tail(xs), in_lbls, ret_lbl, slow_lbl, seen_lbls, (if al_truthy(&(has_back)) { has_back } else { seen_lbls.contains_key(tgt) }))
            } else if ((tgt == ret_lbl) || (tgt == slow_lbl)) {
                xa_be_x64_sw_rl_tgts_ok(tail(xs), in_lbls, ret_lbl, slow_lbl, seen_lbls, has_back)
            } else {
                None
            }
        } else {
            xa_be_x64_sw_rl_tgts_ok(tail(xs), in_lbls, ret_lbl, slow_lbl, seen_lbls, has_back)
        }
    }
}

/// Allocate fresh `.Lswl_` clone labels for all labels in `ks`.
// local
fn xa_be_x64_sw_rl_fresh_lbls(ks: Val, m: Val, cmod: Val) -> Val {
    if ks.is_none() {
        cons(m, cmod)
    } else {
        let lp = xa_cmod_label(".Lswl_", cmod);
        xa_be_x64_sw_rl_fresh_lbls(tail(ks), map_put(m, head(ks), head(lp)), tail(lp))
    }
}

/// Rename labels in cloned loop body (`in-lbls -> lmap`, `ret-lbl -> rlbl`, `slow-lbl -> slbl`).
// local
fn xa_be_x64_sw_rl_ren(xs: Val, lmap: Val, ret_lbl: Val, rlbl: Val, slow_lbl: Val, slbl: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let ni = (if (op == 0) { vec![0, lmap.get(nth(1, ins))] } else { (if (op == 5) { {
            let t0 = nth(2, ins);
            vec![
                5,
                nth(1, ins),
                (if lmap.contains_key(t0) { lmap.get(t0) } else { (if (t0 == ret_lbl) { rlbl } else { slbl }) })
            ]
        } } else { (if (op == 7) { {
            let t0 = nth(1, ins);
            vec![
                7,
                (if lmap.contains_key(t0) { lmap.get(t0) } else { (if (t0 == ret_lbl) { rlbl } else { slbl }) })
            ]
        } } else { ins }) }) });
        xa_be_x64_sw_rl_ren(tail(xs), lmap, ret_lbl, rlbl, slow_lbl, slbl, cons(ni, acc))
    }
}

/// True when `xs` (a cold trap block tail) consists solely of 1..2 0-arg `rt_err_*`/`rt_prim_*` calls ending in `pause` (75).
// local
fn xa_be_x64_sw_cold_err_trap_p(xs: Val, calls: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 75) && (calls >= 1)) {
            true
        } else if ((op == 9) &&
            (calls < 2) &&
            stringp(nth(1, ins)) &&
            (!(nth(1, ins) == "rt_err_i64_msg")) &&
            (al_truthy(&(string_eq_at(nth(1, ins), 0, "rt_err_"))) ||
                al_truthy(&(string_eq_at(nth(1, ins), 0, "rt_prim_"))))) {
            xa_be_x64_sw_cold_err_trap_p(tail(xs), al_wrap((calls + 1)))
        } else {
            None
        }
    }
}

/// Pure-read entry loop shrink-wrapping: keeps `pre-pro` (entry labels + `%gs:0x1f8` stack guard) strictly BEFORE
/// the cloned frameless loop so stack checks always execute before any load, while hoisting `pro` (frame setup +
/// callee-saved spills) off early-returning leaf calls.
// local
fn xa_be_x64_sw_readloop_ret(ir: Val, pre_pro: Val, pro: Val, rest: Val, fr: Val, spill_m: Val, cmod: Val) -> Val {
    if (cmod.is_none() || al_truthy(&(xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod))))) {
        cons(ir, cmod)
    } else {
        let forbid0 = (61496 | spill_m);
        let pr = xa_be_x64_sw_rl_peel_cs(rest, HashMap::new(), None, forbid0);
        let cs_m = nth(0, pr);
        let sunk = nth(1, pr);
        let forbid1 = nth(2, pr);
        let after_cs = nth(3, pr);
        if (cs_m.len() == 0) {
            cons(ir, cmod)
        } else {
            let sc = xa_be_x64_sw_rl_scan(after_cs, cs_m, forbid1, 24, HashMap::new(), None);
            if sc.is_none() {
                cons(ir, cmod)
            } else {
                let body = nth(0, sc);
                let in_lbls = nth(1, sc);
                let ret_lbl = nth(2, sc);
                let slow_lbl = nth(3, sc);
                let tail_slow = nth(4, sc);
                if (in_lbls.contains_key(ret_lbl) ||
                    in_lbls.contains_key(slow_lbl) ||
                    (ret_lbl == slow_lbl) ||
                    (!(al_truthy(&(xa_be_x64_sw_rl_tgts_ok(body, in_lbls, ret_lbl, slow_lbl, HashMap::new(), None))))) ||
                    (!(al_truthy(&(xa_be_x64_peep_flags_dead_next_p(tail(tail_slow), None, 16)))))) {
                    cons(ir, cmod)
                } else {
                    let cand_m = map_put(HashMap::new(), ret_lbl, true);
                    let ex = xa_be_x64_sw_collect_exits(rest, rest, cand_m, None, None, forbid1, true, None, HashMap::new());
                    let spec = ex.get(ret_lbl);
                    let built = if ((!spec.is_none()) && al_eq(head(spec), sym("direct"))) {
                        xa_be_x64_sw_build_stub(spec, cs_m, forbid1, sunk, None)
                    } else {
                        None
                    };
                    if (built.is_none() || (!(head(nth(2, built)) == 21))) {
                        cons(ir, cmod)
                    } else {
                        let fl = xa_be_x64_sw_rl_fresh_lbls(map_keys(in_lbls), HashMap::new(), cmod);
                        let lpr = xa_cmod_label(".Lswr_", tail(fl));
                        let rlbl = head(lpr);
                        let lps = xa_cmod_label(".Lsws_", tail(lpr));
                        let slbl = head(lps);
                        let cmod2 = tail(lps);
                        let cloned = xa_be_x64_sw_rl_ren(body, head(fl), ret_lbl, rlbl, slow_lbl, slbl, None);
                        let rstub = cons(vec![0, rlbl], xa_append_fast(nth(1, built), vec![nth(2, built)]));
                        let slow_ent = cons(vec![0, slbl], xa_append_fast(pro, xa_append_fast(sunk, vec![vec![7, slow_lbl]])));
                        let ir1 = xa_append_fast(
                            pre_pro,
                            xa_append_fast(cloned, xa_append_fast(rstub, xa_append_fast(slow_ent, after_cs)))
                        );
                        cons(ir1, cmod2)
                    }
                }
            }
        }
    }
}

/// Collect branch target labels from `xs` (up to `left` insts) into `m`.
// local
fn xa_be_x64_sw_sr_cands(xs: Val, left: Val, m: Val) -> Val {
    if (xs.is_none() || (left <= 0)) {
        m
    } else {
        let ins = head(xs);
        let op = head(ins);
        xa_be_x64_sw_sr_cands(tail(xs), al_wrap((left - 1)), if ((op == 5) && al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(2, ins))))) {
            map_put(m, nth(2, ins), true)
        } else {
            m
        })
    }
}

/// Scan `xs` trying each `(5 cc L_ret)` whose `L_ret` is in `ex` as `'direct`. Cold error-trap branches `(5 cc L_trap)`
/// are allowed ONLY strictly BEFORE any `mov-mr32` store (`not seen-st`), so no observable store precedes any trap.
// local
fn xa_be_x64_sw_sr_find(xs: Val, forbid_wm: Val, ex: Val, ref_m: Val, tails: Val, seen_st: Val, left: Val, acc: Val) -> Val {
    if (xs.is_none() || (left <= 0)) {
        None
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        let op = head(ins);
        if ((op == 0) &&
            al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins)))) &&
            (!(ref_m.contains_key(nth(1, ins))))) {
            xa_be_x64_sw_sr_find(r1, forbid_wm, ex, ref_m, tails, seen_st, al_wrap((left - 1)), acc)
        } else if (op == 5) {
            let tgt = nth(2, ins);
            let sp = ex.get(tgt);
            if (pairp(sp) &&
                al_eq(head(sp), sym("direct")) &&
                al_truthy(&(xa_be_x64_peep_flags_dead_next_p(r1, None, 16)))) {
                vec![reverse(acc), nth(1, ins), tgt, sp, r1]
            } else if ((!al_truthy(&(seen_st))) &&
                al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt))) &&
                tails.contains_key(tgt) &&
                al_truthy(&(xa_be_x64_sw_cold_err_trap_p(tails.get(tgt), 0)))) {
                xa_be_x64_sw_sr_find(r1, forbid_wm, ex, ref_m, tails, seen_st, al_wrap((left - 1)), cons(vec![sym("sw-tr"), nth(1, ins), tgt], acc))
            } else {
                None
            }
        } else if ((op == 136) &&
            (!(nth(1, ins) == 4)) &&
            (!(nth(1, ins) == 5)) &&
            ((al_wrap((1 << (nth(1, ins) & 63))) & 61496) == 0) &&
            ((al_wrap((1 << (nth(3, ins) & 63))) & 61496) == 0)) {
            xa_be_x64_sw_sr_find(r1, forbid_wm, ex, ref_m, tails, true, al_wrap((left - 1)), cons(ins, acc))
        } else {
            let pi = xa_be_x64_sw_pure_info(ins, None);
            if ((!pi.is_none()) && ((head(pi) & 61496) == 0) && ((tail(pi) & forbid_wm) == 0)) {
                xa_be_x64_sw_sr_find(r1, forbid_wm, ex, ref_m, tails, seen_st, al_wrap((left - 1)), cons(ins, acc))
            } else {
                None
            }
        }
    }
}

/// Rewrite `'sw-tr` cold error-trap branches in hoisted prefix to fresh `.Lswt_` stubs running `pro + (7 L_trap)`.
// local
fn xa_be_x64_sw_sr_rw_traps(xs: Val, pro: Val, cmod: Val, pfx_acc: Val, st_acc: Val) -> Val {
    if xs.is_none() {
        vec![reverse(pfx_acc), st_acc, cmod]
    } else {
        let ins = head(xs);
        if al_eq(head(ins), sym("sw-tr")) {
            let lp = xa_cmod_label(".Lswt_", cmod);
            let tlbl = head(lp);
            let cmod1 = tail(lp);
            let stub = cons(vec![0, tlbl], xa_append_fast(pro, vec![vec![7, nth(2, ins)]]));
            xa_be_x64_sw_sr_rw_traps(tail(xs), pro, cmod1, cons(vec![5, nth(1, ins), tlbl], pfx_acc), xa_append_fast(st_acc, stub))
        } else {
            xa_be_x64_sw_sr_rw_traps(tail(xs), pro, cmod, cons(ins, pfx_acc), st_acc)
        }
    }
}

/// Store-prefix early-return shrink-wrapping: keeps `pre-pro` (entry labels + `%gs:0x1f8` stack guard) strictly BEFORE
/// `pfx` so no memory access or store ever executes ahead of stack checking, and allows no trap after a store.
// local
fn xa_be_x64_sw_store_ret(ir: Val, pre_pro: Val, pro: Val, rest: Val, fr: Val, spill_m: Val, cmod: Val) -> Val {
    if (cmod.is_none() || al_truthy(&(xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod))))) {
        cons(ir, cmod)
    } else {
        let forbid = (61496 | spill_m);
        let cands = xa_be_x64_sw_sr_cands(rest, 16, HashMap::new());
        if (cands.len() == 0) {
            cons(ir, cmod)
        } else {
            let ref_m = xa_be_x64_collect_ref_lbls(rest, HashMap::new());
            let tails = xa_be_x64_sw_local_tails(rest, HashMap::new());
            let ex = xa_be_x64_sw_collect_exits(rest, rest, cands, None, None, forbid, true, None, HashMap::new());
            let hit = xa_be_x64_sw_sr_find(rest, forbid, ex, ref_m, tails, None, 16, None);
            if hit.is_none() {
                cons(ir, cmod)
            } else {
                let built = xa_be_x64_sw_build_stub(nth(3, hit), HashMap::new(), forbid, None, None);
                if (built.is_none() || (!(head(nth(2, built)) == 21))) {
                    cons(ir, cmod)
                } else {
                    let rw = xa_be_x64_sw_sr_rw_traps(nth(0, hit), pro, cmod, None, None);
                    let lps = xa_cmod_label(".Lsws_", nth(2, rw));
                    let slbl = head(lps);
                    let cmod2 = tail(lps);
                    let inv_cc = xa_be_x64_invert_cc(nth(1, hit));
                    let rfall = xa_append_fast(nth(1, built), vec![nth(2, built)]);
                    let pfx = xa_append_fast(nth(0, rw), cons(vec![5, inv_cc, slbl], rfall));
                    let tail_2 = cons(vec![0, slbl], xa_append_fast(pro, xa_append_fast(nth(4, hit), nth(1, rw))));
                    let ir1 = xa_append_fast(pre_pro, xa_append_fast(pfx, tail_2));
                    cons(ir1, cmod2)
                }
            }
        }
    }
}

/// Fallback shrink-wrap: try fallthrough early-return, then store-prefix early-return, then pure-read entry loop shrink-wrapping.
// local
fn xa_be_x64_sw_fallback(ir: Val, pre_pro: Val, pro: Val, rest: Val, fr: Val, spill_m: Val, cmod: Val) -> Val {
    let r1 = xa_be_x64_sw_fallthrough_ret(ir, pre_pro, pro, rest, fr, spill_m, cmod);
    if (!(al_eq(head(r1), ir))) {
        r1
    } else {
        let r2 = xa_be_x64_sw_store_ret(ir, pre_pro, pro, rest, fr, spill_m, cmod);
        if (!(al_eq(head(r2), ir))) {
            r2
        } else {
            xa_be_x64_sw_readloop_ret(ir, pre_pro, pro, rest, fr, spill_m, cmod)
        }
    }
}

/// Rotation pin: `(t t t t t)` for header-loaded slot kept, exit-only store sunk, and `mov`/`lea rbp` escapes fail closed.
pub fn xa_be_x64_lr_selftest() -> Val {
    let a = vec![
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![12, 4, 32],
        vec![3, 5, -24, 7],
        vec![4, 6, 10],
        vec![4, 0, 0],
        vec![0, 1],
        vec![2, 2, 5, -24],
        vec![11, 2, 1],
        vec![3, 5, -24, 2],
        vec![22, 2, 6],
        vec![5, "ge", 2],
        vec![11, 0, 1],
        vec![7, 1],
        vec![0, 2],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21]
    ];
    let b = vec![
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![12, 4, 32],
        vec![4, 6, 10],
        vec![4, 0, 0],
        vec![0, 1],
        vec![1, 2, 7],
        vec![11, 2, 1],
        vec![3, 5, -24, 2],
        vec![22, 2, 6],
        vec![5, "ge", 2],
        vec![11, 0, 1],
        vec![11, 7, 1],
        vec![7, 1],
        vec![0, 2],
        vec![2, 0, 5, -24],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21]
    ];
    let c = vec![
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![12, 4, 32],
        vec![1, 10, 5],
        vec![4, 6, 10],
        vec![4, 0, 0],
        vec![0, 1],
        vec![3, 5, -24, 7],
        vec![22, 7, 6],
        vec![5, "ge", 2],
        vec![2, 8, 10, -24],
        vec![23, 0, 8],
        vec![11, 7, 1],
        vec![7, 1],
        vec![0, 2],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21]
    ];
    let d = vec![
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![12, 4, 32],
        vec![14, 10, 5, -8],
        vec![4, 6, 10],
        vec![4, 0, 0],
        vec![0, 1],
        vec![3, 5, -24, 7],
        vec![22, 7, 6],
        vec![5, "ge", 2],
        vec![2, 8, 10, -16],
        vec![23, 0, 8],
        vec![11, 7, 1],
        vec![7, 1],
        vec![0, 2],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21]
    ];
    let ra = xa_be_x64_liveness_opt_r3(
        a,
        xa_be_x64_collect_ref_lbls(a, HashMap::new()),
        None,
        None,
        -1000000000,
        None
    );
    let rb = xa_be_x64_liveness_opt_r3(
        b,
        xa_be_x64_collect_ref_lbls(b, HashMap::new()),
        None,
        None,
        -1000000000,
        None
    );
    let rc = xa_be_x64_liveness_opt_r3(
        c,
        xa_be_x64_collect_ref_lbls(c, HashMap::new()),
        None,
        None,
        -1000000000,
        None
    );
    let rd = xa_be_x64_liveness_opt_r3(
        d,
        xa_be_x64_collect_ref_lbls(d, HashMap::new()),
        None,
        None,
        -1000000000,
        None
    );
    vec![
        (member(vec![0, ".Llrx_1"], ra)).is_none(),
        (!((member(vec![5, "l", ".Llrb_1"], member(vec![3, 5, -24, 2], tail(member(vec![3, 5, -24, 2], ra))))).is_none())),
        (head(tail(member(vec![0, ".Llrx_1"], rb))) == vec![3, 5, -24, 2]),
        (member(vec![0, ".Llrx_1"], rc)).is_none(),
        (member(vec![0, ".Llrx_1"], rd)).is_none()
    ]
}

/// Early-exit prologue shrink-wrapping with optional single-value 1-call fast-return mini-frame outlining: hoist
/// straight-line pure entry checks and direct or 1-hop split early-exit branches above `push rbp`, outlining eligible
/// single-value 1-call fast-return continuations with a minimal zero-callee-save counted GC frame.
pub fn xa_be_x64_shrink_wrap_ex(ir: Val, air_l_fn: Val, fr: Val, fn_lbl: Val, noguard_p: Val, sv_m: Val, use_cnt_m: Val, cmod: Val) -> Val {
    xa_be_x64_avx2_vec_wrap(
        if (ir.is_none() ||
                al_truthy(&(xa_be_x64_fr_frameless_p(fr))) ||
                (!xa_be_x64_fr_prof_fid(fr).is_none()) ||
                (xa_be_x64_fr_alloca_base(fr) < 0) ||
                al_truthy(&(xa_cmod_sandbox_p(cmod)))) {
            cons(ir, cmod)
        } else {
            {
                let sp = xa_be_x64_sw_split_pro(ir, 0, None, None, 0, 0);
                if sp.is_none() {
                    cons(ir, cmod)
                } else {
                    let pre_pro = nth(0, sp);
                    let pro = nth(1, sp);
                    let rest = nth(2, sp);
                    let spill_m = nth(3, sp);
                    let forbid_wm = (61496 | spill_m);
                    let cand_m = xa_be_x64_sw_prefix_cands(rest, HashMap::new(), forbid_wm, 0, None);
                    if (cand_m.is_none() ||
                        ((!cmod.is_none()) && al_truthy(&(xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod)))))) {
                        xa_be_x64_sw_fallback(ir, pre_pro, pro, rest, fr, spill_m, cmod)
                    } else {
                        let allow_et = if al_truthy(&(noguard_p)) {
                            (
                                stringp(fn_lbl) &&
                                (
                                    (fn_lbl.len() >= 3) &&
                                    ((al_at(fn_lbl, 0) == 114) && ((al_at(fn_lbl, 1) == 116) && (al_at(fn_lbl, 2) == 95)))
                                )
                            )
                        } else {
                            None
                        };
                        let allow_split = (xa_list_len(pro) <= 16);
                        let clean_exits = xa_be_x64_sw_collect_exits(rest, rest, cand_m, allow_et, allow_split, forbid_wm, None, None, HashMap::new());
                        if (clean_exits.len() == 0) {
                            xa_be_x64_sw_fallback(ir, pre_pro, pro, rest, fr, spill_m, cmod)
                        } else {
                            let cut = xa_be_x64_sw_scan_prefix(rest, clean_exits, HashMap::new(), None, forbid_wm, 0, allow_et, None, None);
                            if cut.is_none() {
                                xa_be_x64_sw_fallback(ir, pre_pro, pro, rest, fr, spill_m, cmod)
                            } else {
                                let rem = nth(1, cut);
                                let sunk_movs = nth(2, cut);
                                let rw = xa_be_x64_sw_rewrite_pfx(reverse(nth(0, cut)), pro, rem, air_l_fn, fr, spill_m, sv_m, use_cnt_m, HashMap::new(), HashMap::new(), cmod, None, None);
                                let pfx_rw = nth(0, rw);
                                let stubs = nth(1, rw);
                                let inj_m = nth(2, rw);
                                let cmod1 = nth(3, rw);
                                let rem1 = (if (inj_m.len() == 0) { rem } else { xa_be_x64_sw_inject_lbls(rem, 0, inj_m, None) });
                                let body_tail = (if stubs.is_none() { rem1 } else { xa_append_fast(rem1, stubs) });
                                let pro_tail = (if sunk_movs.is_none() { body_tail } else { xa_append_fast(sunk_movs, body_tail) });
                                let ir1 = xa_append_fast(pre_pro, xa_append_fast(pfx_rw, xa_append_fast(pro, pro_tail)));
                                cons(ir1, cmod1)
                            }
                        }
                    }
                }
            }
        },
        air_l_fn,
        fr
    )
}

/// Backwards-compatible 5-argument entry point for early-exit prologue shrink-wrapping.
pub fn xa_be_x64_shrink_wrap(ir: Val, fr: Val, fn_lbl: Val, noguard_p: Val, cmod: Val) -> Val {
    xa_be_x64_shrink_wrap_ex(ir, None, fr, fn_lbl, noguard_p, None, None, cmod)
}

/// Collect the label set of the maximal trailing all-cold suffix of `ord` (non-entry `(attrs cold)` blocks only;
/// excludes `bjoin-m` boolean-join blocks so hot paths like `numberp` fixnum joins stay frameless under `cold-call-wrap`).
pub fn xa_be_x64_cold_lbl_set(ord: Val, blks: Val, bjoin_m: Val, blk_lbl_map: Val, m: Val) -> Val {
    if ord.is_none() {
        m
    } else {
        let bid = head(ord);
        let blk = xa_air_v_blk_at(blks, bid);
        let cold_p = if (!(bid == 0)) {
            if pairp(xa_air_blk_attrs(blk)) {
                xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")
            } else {
                None
            }
        } else {
            None
        };
        xa_be_x64_cold_lbl_set(tail(ord), blks, bjoin_m, blk_lbl_map, if al_truthy(&(cold_p)) {
            map_put((if m.is_none() { HashMap::new() } else { m }), xa_be_x64_block_label(blk_lbl_map, bid), true)
        } else {
            None
        })
    }
}

/// Collect local labels whose entire block is a bare external tailcall `(0 L) (7 ext)` (which `xa-peephole-o2` would
/// otherwise thread from `(5 cc L)` into an illegal cross-function `jcc`).
pub fn xa_be_x64_ext_tail_lbls(xs: Val, m: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none()) {
        m
    } else {
        let i0 = head(xs);
        let i1 = head(tail(xs));
        if ((head(i0) == 0) &&
            al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, i0)))) &&
            (head(i1) == 7) &&
            (!(al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, i1)))))) &&
            (!(nth(1, i1) == "rt_tail_guard")) &&
            (!(nth(1, i1) == "rt_tail_guard_chk"))) {
            xa_be_x64_ext_tail_lbls(tail(xs), map_put(m, nth(1, i0), nth(1, i1)))
        } else {
            xa_be_x64_ext_tail_lbls(tail(xs), m)
        }
    }
}

/// Scan up to `k` straight-line instructions ending in `(21)` (`ret`), returning `(cons body rest)` or nil.
pub fn xa_be_x64_scan_short_ret(xs: Val, k: Val, acc: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (op == 21) {
            cons(reverse(cons(ins, acc)), tail(xs))
        } else if ((k <= 0) ||
            (op == 0) ||
            (op == 5) ||
            (op == 6) ||
            (op == 7) ||
            (op == 8) ||
            (op == 9) ||
            (op == 59) ||
            (op == 60) ||
            (op == 75) ||
            (op == 186)) {
            None
        } else {
            xa_be_x64_scan_short_ret(tail(xs), al_wrap((k - 1)), cons(ins, acc))
        }
    }
}

/// Rewrite `(5 cc L_tail); <short-ret>` where `L_tail` is a bare external tailcall `(7 ext)` into
/// `(5 inv-cc L_ret); (7 ext); (0 L_ret); <short-ret>` so downstream jump threading never emits cross-function `jcc`.
pub fn xa_be_x64_fix_ext_jcc_loop(xs: Val, tail_m: Val, cmod: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(reverse(acc), cmod)
    } else {
        let ins = head(xs);
        if ((head(ins) == 5) && tail_m.contains_key(nth(2, ins))) {
            let sr = xa_be_x64_scan_short_ret(tail(xs), 6, None);
            if sr.is_none() {
                xa_be_x64_fix_ext_jcc_loop(tail(xs), tail_m, cmod, cons(ins, acc))
            } else {
                let lp = xa_cmod_label(".Lxt_", cmod);
                let rlbl = head(lp);
                let cmod1 = tail(lp);
                let ext = tail_m.get(nth(2, ins));
                let inv = xa_be_x64_invert_cc(nth(1, ins));
                let acc1 = xa_rev_prepend(head(sr), cons(vec![0, rlbl], cons(vec![7, ext], cons(vec![5, inv, rlbl], acc))));
                xa_be_x64_fix_ext_jcc_loop(tail(sr), tail_m, cmod1, acc1)
            }
        } else {
            xa_be_x64_fix_ext_jcc_loop(tail(xs), tail_m, cmod, cons(ins, acc))
        }
    }
}

/// Collect local labels targeted by a conditional jump `(5/6 cc L)` in `xs` that are in `tail-m`.
pub fn xa_be_x64_ext_jcc_used(xs: Val, tail_m: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        xa_be_x64_ext_jcc_used(tail(xs), tail_m, if (((head(ins) == 5) || (head(ins) == 6)) && tail_m.contains_key(nth(2, ins))) {
            map_put(m, nth(2, ins), true)
        } else {
            m
        })
    }
}

/// Insert `(163 11 11)` (`xor r11d, r11d`, zero-latency 3B scratch zero) at any remaining bare `(0 L) (7 ext)` block
/// targeted by a `jcc` so downstream `xa-peephole-o2` never threads `jcc L` into an illegal cross-function `jcc ext`.
pub fn xa_be_x64_guard_ext_tails(xs: Val, guard_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        xa_be_x64_guard_ext_tails(tail(xs), guard_m, if ((head(ins) == 0) && guard_m.contains_key(nth(1, ins))) {
            cons(vec![163, 11, 11], cons(ins, acc))
        } else {
            cons(ins, acc)
        })
    }
}

/// Eliminate `(5 cc L)` branches to empty external-tailcall labels in frameless (or remapper-stripped) functions.
pub fn xa_be_x64_fix_ext_jcc(ir: Val, fr: Val, cmod: Val, stripped_p: Val) -> Val {
    if (!(al_truthy(&(stripped_p)) || al_truthy(&(xa_be_x64_fr_frameless_p(fr))))) {
        cons(ir, cmod)
    } else {
        let tm = xa_be_x64_ext_tail_lbls(ir, HashMap::new());
        if (tm.len() == 0) {
            cons(ir, cmod)
        } else {
            let r1 = xa_be_x64_fix_ext_jcc_loop(ir, tm, cmod, None);
            let ir1 = head(r1);
            let gm = xa_be_x64_ext_jcc_used(ir1, tm, HashMap::new());
            cons((if (gm.len() == 0) { ir1 } else { xa_be_x64_guard_ext_tails(ir1, gm, None) }), tail(r1))
        }
    }
}

/// Map SysV GPR parameter count `0..6` to its 16-bit incoming argument register mask (`rdi,rsi,rdx,rcx,r8,r9`).
pub fn xa_be_x64_ccw_entry_mask(gcnt: Val) -> Val {
    match gcnt {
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

/// True when a cold-suffix block `xs` has zero calls, touches neither `rsp` nor `rbp` (except canonical epilogue
/// ops/cs-restores), and ends with an unconditional transfer before the next label (so it stays frameless in `hot-ir`).
// local
fn xa_be_x64_ccw_blk_callfree_p(xs: Val, last_op: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (op == 0) {
            ((last_op == 7) || ((last_op == 8) || ((last_op == 21) || (last_op == 60))))
        } else if ((op == 21) ||
            (ins == vec![1, 4, 5]) ||
            (ins == vec![19, 5]) ||
            ((op == 2) &&
                (nth(2, ins) == 5) &&
                al_truthy(&({
                    let d = nth(1, ins);
                    ((d == 3) || ((d == 12) || ((d == 13) || ((d == 14) || (d == 15)))))
                })))) {
            xa_be_x64_ccw_blk_callfree_p(tail(xs), op)
        } else {
            let gm = xa_be_x64_ccw_ins_gpr_mask(ins);
            if ((gm >= 0) && ((gm & 48) == 0)) {
                xa_be_x64_ccw_blk_callfree_p(tail(xs), op)
            } else {
                None
            }
        }
    }
}

/// Split at the first frame-needing cold boundary only if the hot prefix contains no calls and cannot fall through.
pub fn xa_be_x64_ccw_split_cold_loop(xs: Val, cold_m: Val, seen_cold: Val, acc: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        match op {
            9 | 59 => {
                None
            }
            0 => {
                let sc = (if al_truthy(&(seen_cold)) { seen_cold } else { cold_m.contains_key(nth(1, ins)) });
                if (al_truthy(&(sc)) && (!(al_truthy(&(xa_be_x64_ccw_blk_callfree_p(tail(xs), -1)))))) {
                    if pairp(acc) {
                        {
                            match head(head(acc)) {
                                7 | 8 | 21 | 60 | 75 => {
                                    cons(reverse(acc), xs)
                                }
                                _ => {
                                    None
                                }
                            }
                        }
                    } else {
                        None
                    }
                } else {
                    xa_be_x64_ccw_split_cold_loop(tail(xs), cold_m, sc, cons(ins, acc))
                }
            }
            _ => {
                xa_be_x64_ccw_split_cold_loop(tail(xs), cold_m, seen_cold, cons(ins, acc))
            }
        }
    }
}

/// Backwards-compatible 3-arg wrapper for `xa-be-x64-ccw-split-cold-loop`.
pub fn xa_be_x64_ccw_split_cold(xs: Val, cold_m: Val, acc: Val) -> Val {
    xa_be_x64_ccw_split_cold_loop(xs, cold_m, None, acc)
}

/// Split `hot-ir` into `(list pre-pro pro-frame hot-body cs-offs)` where `pro-frame` is strictly the stack frame
/// setup (counted with `n-tot == |cs-offs|` or uncounted with raw saves) and `cs-offs` is `((cs . rbp-off) ...)`.
pub fn xa_be_x64_ccw_split_pro(xs: Val, phase: Val, pre_acc: Val, pro_acc: Val, n_hdr: Val, cs_offs: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        match phase {
            0 => {
                if ((op == 0) ||
                    (ins == vec![70, 11, 504]) ||
                    (ins == vec![22, 4, 11]) ||
                    (ins == vec![5, "be", "rt_sb_stack_err"])) {
                    xa_be_x64_ccw_split_pro(tail(xs), 0, cons(ins, pre_acc), pro_acc, n_hdr, cs_offs)
                } else if (ins == vec![18, 5]) {
                    xa_be_x64_ccw_split_pro(tail(xs), 1, pre_acc, cons(ins, pro_acc), n_hdr, cs_offs)
                } else {
                    None
                }
            }
            1 => {
                if (ins == vec![1, 5, 4]) {
                    xa_be_x64_ccw_split_pro(tail(xs), 2, pre_acc, cons(ins, pro_acc), n_hdr, cs_offs)
                } else {
                    None
                }
            }
            2 => {
                if ((op == 20) && numberp(nth(1, ins)) && (nth(1, ins) >= 0)) {
                    xa_be_x64_ccw_split_pro(tail(xs), 3, pre_acc, cons(ins, pro_acc), nth(1, ins), cs_offs)
                } else {
                    None
                }
            }
            3 => {
                if ((op == 18) &&
                    al_truthy(&({
                        let r = nth(1, ins);
                        ((r == 3) || ((r == 14) || (r == 15)))
                    }))) {
                    let off = al_wrap((-16 - al_wrap((8 * xa_list_len(cs_offs)))));
                    xa_be_x64_ccw_split_pro(tail(xs), 3, pre_acc, cons(ins, pro_acc), n_hdr, cons(cons(nth(1, ins), off), cs_offs))
                } else if (ins == vec![20, 7]) {
                    None
                } else if ((op == 12) && (nth(1, ins) == 4)) {
                    xa_be_x64_ccw_split_pro(tail(xs), 4, pre_acc, cons(ins, pro_acc), n_hdr, cs_offs)
                } else {
                    xa_be_x64_ccw_split_pro(xs, 4, pre_acc, pro_acc, n_hdr, cs_offs)
                }
            }
            4 => {
                if ((n_hdr == 0) &&
                    (op == 3) &&
                    (nth(1, ins) == 5) &&
                    (nth(2, ins) < -8) &&
                    al_truthy(&({
                        let r = nth(3, ins);
                        ((r == 3) || ((r == 14) || (r == 15)))
                    }))) {
                    xa_be_x64_ccw_split_pro(tail(xs), 4, pre_acc, cons(ins, pro_acc), n_hdr, cons(cons(nth(3, ins), nth(2, ins)), cs_offs))
                } else if ((op == 142) && (nth(1, ins) == 5) && (nth(2, ins) < -8) && (nth(3, ins) == 7)) {
                    None
                } else {
                    let cs_fwd = reverse(cs_offs);
                    if ((n_hdr == 0) || (n_hdr == xa_list_len(cs_fwd))) {
                        vec![reverse(pre_acc), reverse(pro_acc), xs, cs_fwd]
                    } else {
                        None
                    }
                }
            }
            _ => {
                None
            }
        }
    }
}

/// Prepend `n` nil-slot pushes `(20 7)` onto `acc`.
// local
fn xa_be_x64_ccw_push_nils(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_be_x64_ccw_push_nils(al_wrap((n - 1)), cons(vec![20, 7], acc))
    }
}

/// Restore a `gcd`-shortened cold prologue `(20 k-cs) ... (12 4 sub)` to full `(20 n-tot) ... (20 7)*extra [(12 4 ns)]`
/// so `.Lhc_` never sets MIR running-count bit 1024 and `.Lch_` merges cleanly back into frameless hot blocks.
// local
fn xa_be_x64_ccw_unroll_gcd_pro(xs: Val, n_tot: Val, extra: Val, acc: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (op == 20) {
            xa_be_x64_ccw_unroll_gcd_pro(tail(xs), n_tot, extra, cons(vec![20, n_tot], acc))
        } else if ((op == 12) && (nth(1, ins) == 4) && tail(xs).is_none()) {
            let ns = al_wrap((nth(2, ins) - al_wrap((8 * extra))));
            if (ns < 0) {
                None
            } else {
                let a1 = xa_be_x64_ccw_push_nils(extra, acc);
                reverse((if (ns > 0) { cons(vec![12, 4, ns], a1) } else { a1 }))
            }
        } else {
            xa_be_x64_ccw_unroll_gcd_pro(tail(xs), n_tot, extra, cons(ins, acc))
        }
    }
}

/// Collect all label definitions `(0 lbl)` in `xs` into map `m`.
pub fn xa_be_x64_ccw_collect_lbls(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        xa_be_x64_ccw_collect_lbls(tail(xs), (if (head(ins) == 0) { map_put(m, nth(1, ins), true) } else { m }))
    }
}

/// Build a lookup map of callee-saved GPR ids present in `cs-offs`.
pub fn xa_be_x64_ccw_cs_set(cs_offs: Val, m: Val) -> Val {
    if cs_offs.is_none() {
        m
    } else {
        xa_be_x64_ccw_cs_set(tail(cs_offs), map_put(m, head(head(cs_offs)), true))
    }
}

/// Peel leading `(1 cs arg)` entry-parameter copies from `hot-body`, returning `(cons entry-copy-m rest)`.
pub fn xa_be_x64_ccw_peel_entry_copies(xs: Val, cs_set: Val, copy_m: Val) -> Val {
    if xs.is_none() {
        cons(copy_m, xs)
    } else {
        let ins = head(xs);
        if ((head(ins) == 1) &&
            cs_set.contains_key(nth(1, ins)) &&
            (!(copy_m.contains_key(nth(1, ins)))) &&
            al_truthy(&({
                let s = nth(2, ins);
                ((s == 0) || ((s == 1) || ((s == 2) || ((s == 6) || ((s == 7) || ((s == 8) || (s == 9)))))))
            }))) {
            xa_be_x64_ccw_peel_entry_copies(tail(xs), cs_set, map_put(copy_m, nth(1, ins), nth(2, ins)))
        } else {
            cons(copy_m, xs)
        }
    }
}

/// Verify `cold-ir` contains at least one `call` and no nested frame ops, catch/MV ops, or indirect jumps.
pub fn xa_be_x64_ccw_check_cold(xs: Val, has_call: Val) -> Val {
    if xs.is_none() {
        has_call
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (op == 9) {
            xa_be_x64_ccw_check_cold(tail(xs), true)
        } else if ((op == 53) ||
            (op == 59) ||
            (op == 60) ||
            (op == 103) ||
            (op == 104) ||
            (ins == vec![18, 5]) ||
            (ins == vec![1, 5, 4]) ||
            ((op == 71) && ((nth(1, ins) == 208) || (nth(1, ins) == 224))) ||
            ((op == 70) && (nth(2, ins) == 224))) {
            None
        } else {
            xa_be_x64_ccw_check_cold(tail(xs), has_call)
        }
    }
}

/// Match a canonical epilogue `[restore each (cs . off) in cs-offs]; (1 4 5); (19 5); (21)` at the head of `xs`,
/// returning `(cons t tail-after-ret)` or nil on mismatch (wrapping in a pair so an empty tail `nil` is truthy).
pub fn xa_be_x64_ccw_match_epi(xs: Val, cs_offs: Val) -> Val {
    if pairp(cs_offs) {
        if (pairp(xs) && (head(xs) == vec![2, head(head(cs_offs)), 5, tail(head(cs_offs))])) {
            xa_be_x64_ccw_match_epi(tail(xs), tail(cs_offs))
        } else {
            None
        }
    } else if (pairp(xs) &&
        (head(xs) == vec![1, 4, 5]) &&
        pairp(tail(xs)) &&
        (nth(1, xs) == vec![19, 5]) &&
        pairp(tail(tail(xs))) &&
        (nth(2, xs) == vec![21])) {
        cons(true, tail(tail(tail(xs))))
    } else {
        None
    }
}

/// Return the 16-bit bitmask of GPRs read or written by a non-call, non-frame instruction, or -1 if disallowed.
pub fn xa_be_x64_ccw_ins_gpr_mask(ins: Val) -> Val {
    let op = head(ins);
    match op {
        0 | 5 | 6 | 7 | 8 | 51 | 191 | 150 => {
            0
        }
        4 | 10 | 11 | 12 | 13 | 15 | 16 | 31 | 32 | 33 | 34 | 35 | 36 | 61 | 62 | 70 | 137 | 183 | 138 | 207 | 141 => {
            al_wrap((1 << (nth(1, ins) & 63)))
        }
        17 | 71 | 79 | 92 | 140 => {
            al_wrap((1 << (nth(2, ins) & 63)))
        }
        1 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 263 | 29 | 30 | 37 | 56 | 69 | 77 | 78 | 189 | 139 | 163 => {
            (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
        }
        2 | 14 | 38 | 135 | 143 | 245 | 261 => {
            (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
        }
        3 | 39 | 136 | 144 => {
            (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
        }
        142 => {
            al_wrap((1 << (nth(1, ins) & 63)))
        }
        76 | 145 => {
            (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
        }
        40 | 42 | 44 | 187 | 120 | 148 | 246 | 247 => {
            (al_wrap((1 << (nth(1, ins) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
        }
        41 | 43 | 45 | 188 | 190 | 248 => {
            (al_wrap((1 << (nth(1, ins) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
        }
        _ => {
            -1
        }
    }
}

/// Validate `hot-body` (after entry param copies): zero calls, only canonical epilogue `ret` exits, only aligned 8B
/// raw `[rbp-off]` slots below `gc-floor`, and collect `(list used-mask raw-slot-map hc-tgt-map)` or nil on bail.
pub fn xa_be_x64_ccw_scan_hot(xs: Val, cs_offs: Val, gc_floor: Val, cold_lbls: Val, hot_lbls: Val, used_m: Val, raw_m: Val, hc_m: Val) -> Val {
    if xs.is_none() {
        vec![used_m, raw_m, hc_m]
    } else {
        let epi_res = xa_be_x64_ccw_match_epi(xs, cs_offs);
        if (!epi_res.is_none()) {
            xa_be_x64_ccw_scan_hot(tail(epi_res), cs_offs, gc_floor, cold_lbls, hot_lbls, (used_m | 1), raw_m, hc_m)
        } else {
            let ins = head(xs);
            let op = head(ins);
            if ((op == 9) ||
                (op == 21) ||
                (op == 59) ||
                (op == 60) ||
                (op == 75) ||
                (op == 186) ||
                ((op == 71) && ((nth(1, ins) == 208) || (nth(1, ins) == 224))) ||
                ((op == 70) && (nth(2, ins) == 224))) {
                None
            } else if ((op == 5) || (op == 6)) {
                let tgt = nth(2, ins);
                if cold_lbls.contains_key(tgt) {
                    xa_be_x64_ccw_scan_hot(tail(xs), cs_offs, gc_floor, cold_lbls, hot_lbls, used_m, raw_m, map_put(hc_m, tgt, true))
                } else if hot_lbls.contains_key(tgt) {
                    xa_be_x64_ccw_scan_hot(tail(xs), cs_offs, gc_floor, cold_lbls, hot_lbls, used_m, raw_m, hc_m)
                } else {
                    None
                }
            } else if ((op == 7) || (op == 8)) {
                let tgt = nth(1, ins);
                if cold_lbls.contains_key(tgt) {
                    xa_be_x64_ccw_scan_hot(tail(xs), cs_offs, gc_floor, cold_lbls, hot_lbls, used_m, raw_m, map_put(hc_m, tgt, true))
                } else if hot_lbls.contains_key(tgt) {
                    xa_be_x64_ccw_scan_hot(tail(xs), cs_offs, gc_floor, cold_lbls, hot_lbls, used_m, raw_m, hc_m)
                } else {
                    None
                }
            } else if ((op == 2) && (nth(2, ins) == 5)) {
                let r = nth(1, ins);
                let off = nth(3, ins);
                if ((off < gc_floor) && ((off & 7) == 0) && (!(r == 4)) && (!(r == 5))) {
                    xa_be_x64_ccw_scan_hot(tail(xs), cs_offs, gc_floor, cold_lbls, hot_lbls, (used_m | al_wrap((1 << (r & 63)))), map_put(raw_m, off, true), hc_m)
                } else {
                    None
                }
            } else if ((op == 3) && (nth(1, ins) == 5)) {
                let off = nth(2, ins);
                let r = nth(3, ins);
                if ((off < gc_floor) && ((off & 7) == 0) && (!(r == 4)) && (!(r == 5))) {
                    xa_be_x64_ccw_scan_hot(tail(xs), cs_offs, gc_floor, cold_lbls, hot_lbls, (used_m | al_wrap((1 << (r & 63)))), map_put(raw_m, off, true), hc_m)
                } else {
                    None
                }
            } else if ((op == 142) && (nth(1, ins) == 5)) {
                let off = nth(2, ins);
                if ((off < gc_floor) && ((off & 7) == 0)) {
                    xa_be_x64_ccw_scan_hot(tail(xs), cs_offs, gc_floor, cold_lbls, hot_lbls, used_m, map_put(raw_m, off, true), hc_m)
                } else {
                    None
                }
            } else {
                let gm = xa_be_x64_ccw_ins_gpr_mask(ins);
                if ((gm < 0) || (!((gm & 48) == 0))) {
                    None
                } else {
                    xa_be_x64_ccw_scan_hot(tail(xs), cs_offs, gc_floor, cold_lbls, hot_lbls, (used_m | gm), raw_m, hc_m)
                }
            }
        }
    }
}

/// Assign free caller-saved GPRs to every saved callee-saved register in `cs-offs` (reusing untouched entry-copy
/// argument registers first so entry moves disappear completely); returns `(list cs-remap taken-m)` or nil.
pub fn xa_be_x64_ccw_assign_cs(cs_offs: Val, entry_copy_m: Val, used_m: Val, entry_arg_m: Val, taken_m: Val, cs_remap: Val) -> Val {
    if cs_offs.is_none() {
        vec![cs_remap, taken_m]
    } else {
        let cs = head(head(cs_offs));
        let pref = entry_copy_m.get(cs);
        let pref_ok = ((!pref.is_none()) && (((used_m | taken_m) & al_wrap((1 << (pref & 63)))) == 0));
        let pick = if al_truthy(&(pref_ok)) {
            pref
        } else {
            xa_be_x64_lv_pick_free_sc(-1, (used_m | (entry_arg_m | taken_m)), vec![10, 8, 9, 7, 6, 2, 1])
        };
        if (pick < 0) {
            None
        } else {
            xa_be_x64_ccw_assign_cs(tail(cs_offs), entry_copy_m, used_m, entry_arg_m, (taken_m | al_wrap((1 << (pick & 63)))), map_put(cs_remap, cs, pick))
        }
    }
}

/// Assign free caller-saved GPRs to every raw `[rbp-off]` slot in `raw-offs`; returns `raw-remap` (`off -> reg`) or nil.
pub fn xa_be_x64_ccw_assign_raw(raw_offs: Val, used_m: Val, entry_arg_m: Val, taken_m: Val, raw_remap: Val) -> Val {
    if raw_offs.is_none() {
        raw_remap
    } else {
        let off = head(raw_offs);
        let pick = xa_be_x64_lv_pick_free_sc(-1, (used_m | (entry_arg_m | taken_m)), vec![8, 9, 10, 7, 6, 2, 1]);
        if (pick < 0) {
            None
        } else {
            xa_be_x64_ccw_assign_raw(tail(raw_offs), used_m, entry_arg_m, (taken_m | al_wrap((1 << (pick & 63)))), map_put(raw_remap, off, pick))
        }
    }
}

/// Check that every cold target in `hc-m` is flags-dead on entry (safe after `pro-frame`'s `sub rsp`).
pub fn xa_be_x64_ccw_cold_fdead_ok_p(xs: Val, hc_m: Val) -> Val {
    if xs.is_none() {
        true
    } else if ((head(head(xs)) == 0) && hc_m.contains_key(nth(1, head(xs)))) {
        if al_truthy(&(xa_be_x64_peep_flags_dead_next_p(tail(xs), None, 12))) {
            xa_be_x64_ccw_cold_fdead_ok_p(tail(xs), hc_m)
        } else {
            None
        }
    } else {
        xa_be_x64_ccw_cold_fdead_ok_p(tail(xs), hc_m)
    }
}

/// Allocate `.Lhc_` hot-to-cold bridge labels for every target label in `tgts`.
pub fn xa_be_x64_ccw_alloc_hc(tgts: Val, m: Val, cmod: Val) -> Val {
    if tgts.is_none() {
        cons(m, cmod)
    } else {
        let lp = xa_cmod_label(".Lhc_", cmod);
        xa_be_x64_ccw_alloc_hc(tail(tgts), map_put(m, head(tgts), head(lp)), tail(lp))
    }
}

/// Return true when `r11` (bit 2048) is provably dead on entry to `xs` (checked conservatively via straight-line
/// kills/exits and `lv-in` at branch/label targets).
pub fn xa_be_x64_ccw_r11_dead_p(xs: Val, lv_l2b: Val, lv_in: Val, fuel: Val) -> Val {
    if ((fuel <= 0) || xs.is_none()) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (op == 21) {
            true
        } else if ((op == 0) || (op == 7) || (op == 8)) {
            let bid = lv_l2b.get(nth(1, ins));
            ((!bid.is_none()) && ((xa_be_x64_lv_get(lv_in, bid) & 2048) == 0))
        } else if ((op == 5) || (op == 6)) {
            let bid = lv_l2b.get(nth(2, ins));
            if (!bid.is_none()) {
                if ((xa_be_x64_lv_get(lv_in, bid) & 2048) == 0) {
                    xa_be_x64_ccw_r11_dead_p(tail(xs), lv_l2b, lv_in, al_wrap((fuel - 1)))
                } else {
                    None
                }
            } else {
                None
            }
        } else if (((op == 4) || (op == 15) || (op == 16) || (op == 70)) && (nth(1, ins) == 11)) {
            true
        } else if (((op == 1) ||
                (op == 2) ||
                (op == 14) ||
                (op == 38) ||
                (op == 135) ||
                (op == 143) ||
                (op == 245) ||
                (op == 261)) &&
            (nth(1, ins) == 11) &&
            (!(nth(2, ins) == 11))) {
            true
        } else if ((op == 163) && (nth(1, ins) == 11) && (nth(2, ins) == 11)) {
            true
        } else {
            let gm = xa_be_x64_ccw_ins_gpr_mask(ins);
            if ((gm >= 0) && ((gm & 2048) == 0)) {
                xa_be_x64_ccw_r11_dead_p(tail(xs), lv_l2b, lv_in, al_wrap((fuel - 1)))
            } else {
                None
            }
        }
    }
}

/// Compute the union of `lv-in` register bitmasks across all cold entry labels in `tgts` (65535 if any is missing).
pub fn xa_be_x64_ccw_cold_live_u(tgts: Val, lv_l2b: Val, lv_in: Val, acc: Val) -> Val {
    if tgts.is_none() {
        acc
    } else {
        let bid = lv_l2b.get(head(tgts));
        if bid.is_none() {
            65535
        } else {
            xa_be_x64_ccw_cold_live_u(tail(tgts), lv_l2b, lv_in, (acc | xa_be_x64_lv_get(lv_in, bid)))
        }
    }
}

/// Compute the 16-bit mask of all hot caller-saved registers assigned in map `m`.
pub fn xa_be_x64_ccw_vals_mask(ks: Val, m: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_be_x64_ccw_vals_mask(tail(ks), m, (acc | al_wrap((1 << (m.get(head(ks)) & 63)))))
    }
}

/// Rewrite `hot-body` to run 100% frameless: drop canonical epilogues, remap `cs -> hot[cs]`, promote raw slots to
/// their assigned caller-saved GPRs (folding `(2 11 5 off) (10 11 imm)` into `(10 hot[off] imm)` when `r11` is dead),
/// and redirect cold branches to `.Lhc_` bridges.
pub fn xa_be_x64_ccw_rw_hot(xs: Val, cs_offs: Val, cs_remap: Val, raw_remap: Val, hc_lbl_m: Val, lv_l2b: Val, lv_in: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let epi_res = xa_be_x64_ccw_match_epi(xs, cs_offs);
        if (!epi_res.is_none()) {
            xa_be_x64_ccw_rw_hot(tail(epi_res), cs_offs, cs_remap, raw_remap, hc_lbl_m, lv_l2b, lv_in, cons(vec![21], acc))
        } else {
            let ins = head(xs);
            let op = head(ins);
            if (((op == 5) || (op == 6)) && hc_lbl_m.contains_key(nth(2, ins))) {
                xa_be_x64_ccw_rw_hot(tail(xs), cs_offs, cs_remap, raw_remap, hc_lbl_m, lv_l2b, lv_in, cons(vec![op, nth(1, ins), hc_lbl_m.get(nth(2, ins))], acc))
            } else if (((op == 7) || (op == 8)) && hc_lbl_m.contains_key(nth(1, ins))) {
                xa_be_x64_ccw_rw_hot(tail(xs), cs_offs, cs_remap, raw_remap, hc_lbl_m, lv_l2b, lv_in, cons(vec![op, hc_lbl_m.get(nth(1, ins))], acc))
            } else if ((op == 3) && (nth(1, ins) == 5) && raw_remap.contains_key(nth(2, ins))) {
                let hr = raw_remap.get(nth(2, ins));
                let sr = xa_be_x64_rcs_r(nth(3, ins), cs_remap);
                xa_be_x64_ccw_rw_hot(tail(xs), cs_offs, cs_remap, raw_remap, hc_lbl_m, lv_l2b, lv_in, (if (hr == sr) { acc } else { cons(vec![1, hr, sr], acc) }))
            } else if ((op == 142) && (nth(1, ins) == 5) && raw_remap.contains_key(nth(2, ins))) {
                xa_be_x64_ccw_rw_hot(tail(xs), cs_offs, cs_remap, raw_remap, hc_lbl_m, lv_l2b, lv_in, cons(vec![4, raw_remap.get(nth(2, ins)), nth(3, ins)], acc))
            } else if ((op == 2) && (nth(2, ins) == 5) && raw_remap.contains_key(nth(3, ins))) {
                let dr = xa_be_x64_rcs_r(nth(1, ins), cs_remap);
                let hr = raw_remap.get(nth(3, ins));
                if ((dr == 11) &&
                    pairp(tail(xs)) &&
                    (head(head(tail(xs))) == 10) &&
                    (nth(1, head(tail(xs))) == 11) &&
                    al_truthy(&(xa_be_x64_ccw_r11_dead_p(tail(tail(xs)), lv_l2b, lv_in, 16)))) {
                    xa_be_x64_ccw_rw_hot(tail(tail(xs)), cs_offs, cs_remap, raw_remap, hc_lbl_m, lv_l2b, lv_in, cons(vec![10, hr, nth(2, head(tail(xs)))], acc))
                } else {
                    xa_be_x64_ccw_rw_hot(tail(xs), cs_offs, cs_remap, raw_remap, hc_lbl_m, lv_l2b, lv_in, (if (dr == hr) { acc } else { cons(vec![1, dr, hr], acc) }))
                }
            } else {
                let rw = xa_be_x64_rcs_subst_ins(ins, cs_remap);
                xa_be_x64_ccw_rw_hot(tail(xs), cs_offs, cs_remap, raw_remap, hc_lbl_m, lv_l2b, lv_in, (if al_eq(rw, sym("drop")) { acc } else { cons(rw, acc) }))
            }
        }
    }
}

/// Compute the 16-bit mask of all callee-saved registers present in `cs-offs`.
pub fn xa_be_x64_ccw_cs_mask(cs_offs: Val, acc: Val) -> Val {
    if cs_offs.is_none() {
        acc
    } else {
        xa_be_x64_ccw_cs_mask(tail(cs_offs), (acc | al_wrap((1 << (head(head(cs_offs)) & 63)))))
    }
}

/// Return `(cons must-dm may-dm)` for one instruction masked to `cs-all-m` (conditional or unmodeled ops update may-only).
pub fn xa_be_x64_ccw_ins_cs_def(ins: Val, cs_all_m: Val) -> Val {
    let op = head(ins);
    if ((op == 76) || (op == 140) || (op == 145)) {
        cons(0, (al_wrap((1 << (nth(2, ins) & 63))) & cs_all_m))
    } else {
        let dm = xa_be_x64_rcs_def_mask(ins, None);
        if (dm == 65535) {
            cons(0, cs_all_m)
        } else {
            let m = (dm & cs_all_m);
            cons(m, m)
        }
    }
}

/// Propagate one `(must, may)` state into a target label map entry, returning `(list reach-m must-m may-m chg)`.
pub fn xa_be_x64_ccw_def_edge(lbl: Val, cur_must: Val, cur_may: Val, reach_m: Val, must_m: Val, may_m: Val, chg: Val) -> Val {
    if (!reach_m.contains_key(lbl)) {
        vec![
            map_put(reach_m, lbl, true),
            map_put(must_m, lbl, cur_must),
            map_put(may_m, lbl, cur_may),
            true
        ]
    } else {
        let om = must_m.get(lbl);
        let oy = may_m.get(lbl);
        let nm = (om & cur_must);
        let ny = (oy | cur_may);
        if ((nm == om) && (ny == oy)) {
            vec![reach_m, must_m, may_m, chg]
        } else {
            vec![reach_m, map_put(must_m, lbl, nm), map_put(may_m, lbl, ny), true]
        }
    }
}

/// Seed `reach-m`/`must-m`/`may-m` for cold-to-hot return labels in `ch-ks` (each `.Lch_` restores all GC roots).
pub fn xa_be_x64_ccw_def_seed_ch(ch_ks: Val, cs_all_m: Val, reach_m: Val, must_m: Val, may_m: Val) -> Val {
    if ch_ks.is_none() {
        vec![reach_m, must_m, may_m]
    } else {
        let lh = head(ch_ks);
        xa_be_x64_ccw_def_seed_ch(tail(ch_ks), cs_all_m, map_put(reach_m, lh, true), map_put(must_m, lh, cs_all_m), map_put(may_m, lh, cs_all_m))
    }
}

/// Run one forward pass over `hot-body` propagating must-def and may-def masks across hot labels and `.Lhc_` edges.
pub fn xa_be_x64_ccw_def_pass(xs: Val, cs_offs: Val, cs_all_m: Val, cold_lbls: Val, hot_lbls: Val, reach_m: Val, must_m: Val, may_m: Val, hc_r: Val, hc_m: Val, hc_y: Val, reached: Val, cur_m: Val, cur_y: Val, chg: Val) -> Val {
    if xs.is_none() {
        vec![reach_m, must_m, may_m, hc_r, hc_m, hc_y, chg]
    } else {
        let epi_res = xa_be_x64_ccw_match_epi(xs, cs_offs);
        if (!epi_res.is_none()) {
            xa_be_x64_ccw_def_pass(tail(epi_res), cs_offs, cs_all_m, cold_lbls, hot_lbls, reach_m, must_m, may_m, hc_r, hc_m, hc_y, None, 0, 0, chg)
        } else {
            let ins = head(xs);
            let op = head(ins);
            if (op == 0) {
                let lbl = nth(1, ins);
                let u = if al_truthy(&(reached)) {
                    xa_be_x64_ccw_def_edge(lbl, cur_m, cur_y, reach_m, must_m, may_m, chg)
                } else {
                    vec![reach_m, must_m, may_m, chg]
                };
                let r1 = nth(0, u);
                let m1 = nth(1, u);
                let y1 = nth(2, u);
                let c1 = nth(3, u);
                let nr = r1.contains_key(lbl);
                xa_be_x64_ccw_def_pass(tail(xs), cs_offs, cs_all_m, cold_lbls, hot_lbls, r1, m1, y1, hc_r, hc_m, hc_y, nr, (if al_truthy(&(nr)) { m1.get(lbl) } else { 0 }), (if al_truthy(&(nr)) { y1.get(lbl) } else { 0 }), c1)
            } else if (!al_truthy(&(reached))) {
                xa_be_x64_ccw_def_pass(tail(xs), cs_offs, cs_all_m, cold_lbls, hot_lbls, reach_m, must_m, may_m, hc_r, hc_m, hc_y, None, 0, 0, chg)
            } else if ((op == 5) || (op == 6)) {
                let tgt = nth(2, ins);
                if cold_lbls.contains_key(tgt) {
                    let u = xa_be_x64_ccw_def_edge(tgt, cur_m, cur_y, hc_r, hc_m, hc_y, chg);
                    xa_be_x64_ccw_def_pass(tail(xs), cs_offs, cs_all_m, cold_lbls, hot_lbls, reach_m, must_m, may_m, nth(0, u), nth(1, u), nth(2, u), true, cur_m, cur_y, nth(3, u))
                } else if hot_lbls.contains_key(tgt) {
                    let u = xa_be_x64_ccw_def_edge(tgt, cur_m, cur_y, reach_m, must_m, may_m, chg);
                    xa_be_x64_ccw_def_pass(tail(xs), cs_offs, cs_all_m, cold_lbls, hot_lbls, nth(0, u), nth(1, u), nth(2, u), hc_r, hc_m, hc_y, true, cur_m, cur_y, nth(3, u))
                } else {
                    xa_be_x64_ccw_def_pass(tail(xs), cs_offs, cs_all_m, cold_lbls, hot_lbls, reach_m, must_m, may_m, hc_r, hc_m, hc_y, true, cur_m, cur_y, chg)
                }
            } else if ((op == 7) || (op == 8)) {
                let tgt = nth(1, ins);
                if cold_lbls.contains_key(tgt) {
                    let u = xa_be_x64_ccw_def_edge(tgt, cur_m, cur_y, hc_r, hc_m, hc_y, chg);
                    xa_be_x64_ccw_def_pass(tail(xs), cs_offs, cs_all_m, cold_lbls, hot_lbls, reach_m, must_m, may_m, nth(0, u), nth(1, u), nth(2, u), None, 0, 0, nth(3, u))
                } else if hot_lbls.contains_key(tgt) {
                    let u = xa_be_x64_ccw_def_edge(tgt, cur_m, cur_y, reach_m, must_m, may_m, chg);
                    xa_be_x64_ccw_def_pass(tail(xs), cs_offs, cs_all_m, cold_lbls, hot_lbls, nth(0, u), nth(1, u), nth(2, u), hc_r, hc_m, hc_y, None, 0, 0, nth(3, u))
                } else {
                    xa_be_x64_ccw_def_pass(tail(xs), cs_offs, cs_all_m, cold_lbls, hot_lbls, reach_m, must_m, may_m, hc_r, hc_m, hc_y, None, 0, 0, chg)
                }
            } else if ((op == 21) || (op == 60) || (op == 75)) {
                xa_be_x64_ccw_def_pass(tail(xs), cs_offs, cs_all_m, cold_lbls, hot_lbls, reach_m, must_m, may_m, hc_r, hc_m, hc_y, None, 0, 0, chg)
            } else {
                let d = xa_be_x64_ccw_ins_cs_def(ins, cs_all_m);
                xa_be_x64_ccw_def_pass(tail(xs), cs_offs, cs_all_m, cold_lbls, hot_lbls, reach_m, must_m, may_m, hc_r, hc_m, hc_y, true, (cur_m | head(d)), (cur_y | tail(d)), chg)
            }
        }
    }
}

/// Iterate the forward must-def/may-def pass on `hot-body` to fixpoint (bounded by `fuel`); returns `(list hc-r hc-m hc-y)` or nil.
pub fn xa_be_x64_ccw_def_fix(hot_body: Val, cs_offs: Val, cs_all_m: Val, cold_lbls: Val, hot_lbls: Val, reach_m: Val, must_m: Val, may_m: Val, hc_r: Val, hc_m: Val, hc_y: Val, fuel: Val) -> Val {
    if (fuel <= 0) {
        None
    } else {
        let r = xa_be_x64_ccw_def_pass(hot_body, cs_offs, cs_all_m, cold_lbls, hot_lbls, reach_m, must_m, may_m, hc_r, hc_m, hc_y, true, 0, 0, None);
        if al_truthy(&(nth(6, r))) {
            xa_be_x64_ccw_def_fix(hot_body, cs_offs, cs_all_m, cold_lbls, hot_lbls, nth(0, r), nth(1, r), nth(2, r), nth(3, r), nth(4, r), nth(5, r), al_wrap((fuel - 1)))
        } else {
            vec![nth(3, r), nth(4, r), nth(5, r)]
        }
    }
}

/// Verify no `.Lhc_` bridge has a live `cs` root that is only partially defined across incoming hot paths (`may && !must`).
pub fn xa_be_x64_ccw_hc_defs_ok_p(tgts: Val, cs_all_m: Val, lbl_to_bid: Val, live_in_m: Val, hc_r: Val, hc_m: Val, hc_y: Val) -> Val {
    if tgts.is_none() {
        true
    } else {
        let lc = head(tgts);
        let bid = lbl_to_bid.get(lc);
        let lr0 = (if bid.is_none() { None } else { xa_be_x64_lv_get(live_in_m, bid) });
        let live_lc = (if lr0.is_none() { 65535 } else { lr0 });
        let must_lc = (if hc_r.contains_key(lc) { hc_m.get(lc) } else { 0 });
        let may_lc = (if hc_r.contains_key(lc) { hc_y.get(lc) } else { 0 });
        let partial = ((live_lc & cs_all_m) & (may_lc & (must_lc ^ 65535)));
        if (partial == 0) {
            xa_be_x64_ccw_hc_defs_ok_p(tail(tgts), cs_all_m, lbl_to_bid, live_in_m, hc_r, hc_m, hc_y)
        } else {
            None
        }
    }
}

/// Emit `.Lhc_` hot-to-cold bridge stubs: run `pro-frame`, populate live and definitely-defined `cs` roots from `hot[cs]`
/// (or tagged nil 7 when dead or never written on hot paths into `Lc` for GC safety), spill promoted raw regs, and jump to `Lc`.
pub fn xa_be_x64_ccw_hc_cs_moves(cs_offs: Val, cs_remap: Val, live_lc: Val, must_lc: Val, acc: Val) -> Val {
    if cs_offs.is_none() {
        acc
    } else {
        let cs = head(head(cs_offs));
        let bit = al_wrap((1 << (cs & 63)));
        let copy_p = ((!((live_lc & bit) == 0)) && (!((must_lc & bit) == 0)));
        xa_be_x64_ccw_hc_cs_moves(tail(cs_offs), cs_remap, live_lc, must_lc, cons((if al_truthy(&(copy_p)) { vec![1, cs, cs_remap.get(cs)] } else { vec![4, cs, 7] }), acc))
    }
}

/// Emit raw-slot spill stores `(3 5 off hot[off])` inside a `.Lhc_` bridge stub.
pub fn xa_be_x64_ccw_hc_raw_moves(raw_offs: Val, raw_remap: Val, acc: Val) -> Val {
    if raw_offs.is_none() {
        acc
    } else {
        let off = head(raw_offs);
        xa_be_x64_ccw_hc_raw_moves(tail(raw_offs), raw_remap, cons(vec![3, 5, off, raw_remap.get(off)], acc))
    }
}

/// Build all `.Lhc_` hot-to-cold bridge stubs for targets in `tgts`.
pub fn xa_be_x64_ccw_build_hc(tgts: Val, pro_frame: Val, cs_offs: Val, cs_remap: Val, raw_offs: Val, raw_remap: Val, hc_lbl_m: Val, lbl_to_bid: Val, live_in_m: Val, hc_r: Val, hc_m: Val, acc: Val) -> Val {
    if tgts.is_none() {
        reverse(acc)
    } else {
        let lc = head(tgts);
        let bid = lbl_to_bid.get(lc);
        let lr0 = (if bid.is_none() { None } else { xa_be_x64_lv_get(live_in_m, bid) });
        let a3 = xa_be_x64_ccw_hc_raw_moves(raw_offs, raw_remap, xa_be_x64_ccw_hc_cs_moves(cs_offs, cs_remap, (if lr0.is_none() { 65535 } else { lr0 }), (if hc_r.contains_key(lc) { hc_m.get(lc) } else { 0 }), xa_rev_prepend(pro_frame, cons(vec![0, hc_lbl_m.get(lc)], acc))));
        xa_be_x64_ccw_build_hc(tail(tgts), pro_frame, cs_offs, cs_remap, raw_offs, raw_remap, hc_lbl_m, lbl_to_bid, live_in_m, hc_r, hc_m, cons(vec![7, lc], a3))
    }
}

/// Rewrite `cold-ir` redirecting every jump/jcc targeting a hot label `Lh` to a shared `.Lch_` return-to-hot bridge.
pub fn xa_be_x64_ccw_rw_cold(xs: Val, hot_lbls: Val, ch_m: Val, cmod: Val, acc: Val) -> Val {
    if xs.is_none() {
        vec![reverse(acc), ch_m, cmod]
    } else {
        let ins = head(xs);
        let op = head(ins);
        let jcc_p = ((op == 5) || (op == 6));
        let lh = (if al_truthy(&(jcc_p)) { nth(2, ins) } else { (if ((op == 7) || (op == 8)) { nth(1, ins) } else { None }) });
        if ((!lh.is_none()) && hot_lbls.contains_key(lh)) {
            let has_p = ch_m.contains_key(lh);
            let lp = (if al_truthy(&(has_p)) { cons(ch_m.get(lh), cmod) } else { xa_cmod_label(".Lch_", cmod) });
            let blbl = head(lp);
            xa_be_x64_ccw_rw_cold(tail(xs), hot_lbls, (if al_truthy(&(has_p)) { ch_m } else { map_put(ch_m, lh, blbl) }), tail(lp), cons((if al_truthy(&(jcc_p)) { vec![op, nth(1, ins), blbl] } else { vec![op, blbl] }), acc))
        } else {
            xa_be_x64_ccw_rw_cold(tail(xs), hot_lbls, ch_m, cmod, cons(ins, acc))
        }
    }
}

/// Emit cold-to-hot moves `(1 hot[cs] cs)` inside a `.Lch_` bridge stub (flag-free).
pub fn xa_be_x64_ccw_ch_cs_moves(cs_offs: Val, cs_remap: Val, acc: Val) -> Val {
    if cs_offs.is_none() {
        acc
    } else {
        let cs = head(head(cs_offs));
        xa_be_x64_ccw_ch_cs_moves(tail(cs_offs), cs_remap, cons(vec![1, cs_remap.get(cs), cs], acc))
    }
}

/// Emit cold-to-hot raw slot reloads `(2 hot[off] 5 off)` inside a `.Lch_` bridge stub (flag-free).
pub fn xa_be_x64_ccw_ch_raw_moves(raw_offs: Val, raw_remap: Val, acc: Val) -> Val {
    if raw_offs.is_none() {
        acc
    } else {
        let off = head(raw_offs);
        xa_be_x64_ccw_ch_raw_moves(tail(raw_offs), raw_remap, cons(vec![2, raw_remap.get(off), 5, off], acc))
    }
}

/// Emit canonical callee-saved restores `(2 cs 5 save-off)` inside a `.Lch_` bridge stub (flag-free).
pub fn xa_be_x64_ccw_ch_restores(cs_offs: Val, acc: Val) -> Val {
    if cs_offs.is_none() {
        acc
    } else {
        let p = head(cs_offs);
        xa_be_x64_ccw_ch_restores(tail(cs_offs), cons(vec![2, head(p), 5, tail(p)], acc))
    }
}

/// Build all `.Lch_` cold-to-hot return bridge stubs (100% flag-preserving: moves + restores + mov rsp,rbp + pop rbp).
pub fn xa_be_x64_ccw_build_ch(lhs: Val, ch_m: Val, cs_offs: Val, cs_remap: Val, raw_offs: Val, raw_remap: Val, acc: Val) -> Val {
    if lhs.is_none() {
        reverse(acc)
    } else {
        let lh = head(lhs);
        let blbl = ch_m.get(lh);
        let a4 = xa_be_x64_ccw_ch_restores(cs_offs, xa_be_x64_ccw_ch_raw_moves(raw_offs, raw_remap, xa_be_x64_ccw_ch_cs_moves(cs_offs, cs_remap, cons(vec![0, blbl], acc))));
        xa_be_x64_ccw_build_ch(tail(lhs), ch_m, cs_offs, cs_remap, raw_offs, raw_remap, cons(vec![7, lh], cons(vec![19, 5], cons(vec![1, 4, 5], a4))))
    }
}

/// Drop running-count `[rbp-8]` header stores `(142 5 -8 _)` from `cold-ir` once `.Lhc_` pushes full `n-tot`.
// local
fn xa_be_x64_ccw_strip_hdr_st(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        xa_be_x64_ccw_strip_hdr_st(tail(xs), if ((head(ins) == 142) && (nth(1, ins) == 5) && (nth(2, ins) == -8)) {
            acc
        } else {
            cons(ins, acc)
        })
    }
}

/// Verify fail-closed that cold-only extra GC slots `[gc-floor .. extra-hi)` in `cold-ir` are never read before
/// being written in the same straight-line cold block and that every cold `call` has `[rbp-8]` updated to cover them.
pub fn xa_be_x64_ccw_cold_gcs_ok_p(xs: Val, gc_floor: Val, extra_hi: Val, wr_m: Val, max_k: Val, cur_hdr: Val) -> Val {
    if xs.is_none() {
        true
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 0) || (op == 7) || (op == 8) || (op == 21) || (op == 75)) {
            xa_be_x64_ccw_cold_gcs_ok_p(tail(xs), gc_floor, extra_hi, HashMap::new(), 0, 0)
        } else if ((op == 142) && (nth(1, ins) == 5) && (nth(2, ins) == -8) && numberp(nth(3, ins))) {
            xa_be_x64_ccw_cold_gcs_ok_p(tail(xs), gc_floor, extra_hi, wr_m, max_k, nth(3, ins))
        } else if ((op == 3) && (nth(1, ins) == 5) && (nth(2, ins) == -8)) {
            None
        } else if (((op == 3) || (op == 142)) &&
            (nth(1, ins) == 5) &&
            (nth(2, ins) >= gc_floor) &&
            (nth(2, ins) < extra_hi)) {
            let off = nth(2, ins);
            let k = al_wrap((al_wrap(al_div(al_wrap((0 - off)), 8)) - 1));
            xa_be_x64_ccw_cold_gcs_ok_p(tail(xs), gc_floor, extra_hi, map_put(wr_m, off, true), (if (k > max_k) { k } else { max_k }), cur_hdr)
        } else if (((op == 2) || (op == 38) || (op == 135) || (op == 143) || (op == 245) || (op == 261)) &&
            (nth(2, ins) == 5) &&
            (nth(3, ins) >= gc_floor) &&
            (nth(3, ins) < extra_hi)) {
            if wr_m.contains_key(nth(3, ins)) {
                xa_be_x64_ccw_cold_gcs_ok_p(tail(xs), gc_floor, extra_hi, wr_m, max_k, cur_hdr)
            } else {
                None
            }
        } else if ((op == 9) && (max_k > 0) && (cur_hdr < max_k)) {
            None
        } else if al_truthy(&({
            match op {
                14 => {
                    ((nth(2, ins) == 5) && ((nth(3, ins) >= gc_floor) && (nth(3, ins) < extra_hi)))
                }
                39 | 72 | 73 | 74 | 96 | 98 | 115 | 136 | 144 | 151 => {
                    (nth(1, ins) == 5)
                }
                81 | 95 | 97 | 114 => {
                    (nth(2, ins) == 5)
                }
                40 | 42 | 44 | 120 | 148 | 187 | 196 | 197 | 210 => {
                    ((nth(2, ins) == 5) || (nth(3, ins) == 5))
                }
                41 | 43 | 45 | 188 | 190 | 211 => {
                    ((nth(1, ins) == 5) || (nth(2, ins) == 5))
                }
                _ => {
                    None
                }
            }
        })) {
            None
        } else {
            xa_be_x64_ccw_cold_gcs_ok_p(tail(xs), gc_floor, extra_hi, wr_m, max_k, cur_hdr)
        }
    }
}

/// Cold-call frameless hot-path shrink-wrapping: for functions whose `call` instructions live exclusively in the
/// out-of-line cold suffix (`gcd-cold-m`), remap callee-saved roots and raw slots in the call-free hot path into free
/// caller-saved GPRs, run the hot path 100% frameless, and construct/tear down the canonical counted/uncounted frame
/// strictly on hot<->cold bridge edges (supporting zero-CS and cold-safepoint GC save-slot frames).
pub fn xa_be_x64_cold_call_wrap(ir: Val, air_l_fn: Val, fr: Val, gcd_cold_m: Val, clo_self_vids: Val, has_jtbl_p: Val, has_fp_get_p: Val, call_arity_m: Val, cmod: Val) -> Val {
    if (ir.is_none() ||
        al_truthy(&(xa_be_x64_fr_frameless_p(fr))) ||
        gcd_cold_m.is_none() ||
        (gcd_cold_m.len() == 0) ||
        al_truthy(&(has_jtbl_p)) ||
        al_truthy(&(has_fp_get_p)) ||
        (!xa_be_x64_fr_prof_fid(fr).is_none()) ||
        al_truthy(&(xa_be_x64_fr_has_simd(fr))) ||
        (xa_be_x64_fr_alloca_base(fr) < 0) ||
        pairp(clo_self_vids) ||
        ((!air_l_fn.is_none()) &&
            al_truthy(&({
                let rg = xa_be_x64_ret_gpr_count(xa_air_fn_rets(air_l_fn), 0);
                (
                    (rg >= 2) &&
                    (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn), "raw-mv"))) &&
                        (rg <= 4) &&
                        xa_be_x64_fr_saved_roots(fr).is_none()))
                )
            }))) ||
        ((!cmod.is_none()) && al_truthy(&(xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod))))) ||
        al_truthy(&(xa_cmod_sandbox_p(cmod)))) {
        cons(ir, cmod)
    } else {
        let pk = xa_be_x64_count_params_kinds(xa_air_fn_params(air_l_fn), 0, 0);
        let gcnt = head(pk);
        let sc = (if (gcnt <= 6) { xa_be_x64_ccw_split_cold(ir, gcd_cold_m, None) } else { None });
        if sc.is_none() {
            cons(ir, cmod)
        } else {
            let hot_ir = head(sc);
            let cold_ir = tail(sc);
            if (!(al_truthy(&(xa_be_x64_ccw_check_cold(cold_ir, None))))) {
                cons(ir, cmod)
            } else {
                let sp = xa_be_x64_ccw_split_pro(hot_ir, 0, None, None, 0, None);
                if sp.is_none() {
                    cons(ir, cmod)
                } else {
                    let pre_pro = nth(0, sp);
                    let pro_frame = nth(1, sp);
                    let hot_body = nth(2, sp);
                    let cs_offs = nth(3, sp);
                    let k_cs = xa_list_len(cs_offs);
                    let n_tot = xa_be_x64_fr_n_tot(fr);
                    let unroll_p = (if al_truthy(&(xa_be_x64_fr_counted_p(fr))) { (n_tot > k_cs) } else { None });
                    let pro_use = if al_truthy(&(unroll_p)) {
                        xa_be_x64_ccw_unroll_gcd_pro(pro_frame, n_tot, al_wrap((n_tot - k_cs)), None)
                    } else {
                        pro_frame
                    };
                    let gc_floor = if al_truthy(&(xa_be_x64_fr_counted_p(fr))) {
                        al_wrap((-8 - al_wrap((8 * n_tot))))
                    } else {
                        al_wrap((-8 - al_wrap((8 * k_cs))))
                    };
                    let extra_gc_ok = if (!pro_use.is_none()) {
                        if (!al_truthy(&(unroll_p))) {
                            true
                        } else {
                            xa_be_x64_ccw_cold_gcs_ok_p(cold_ir, gc_floor, al_wrap((-8 - al_wrap((8 * k_cs)))), HashMap::new(), 0, 0)
                        }
                    } else {
                        None
                    };
                    let cs_set = xa_be_x64_ccw_cs_set(cs_offs, HashMap::new());
                    let ec = xa_be_x64_ccw_peel_entry_copies(hot_body, cs_set, HashMap::new());
                    let entry_copy_m = head(ec);
                    let hot_after_ec = tail(ec);
                    let hot_lbls = xa_be_x64_ccw_collect_lbls(hot_body, HashMap::new());
                    let cold_lbls = xa_be_x64_ccw_collect_lbls(cold_ir, HashMap::new());
                    let hs = if al_truthy(&(extra_gc_ok)) {
                        xa_be_x64_ccw_scan_hot(hot_after_ec, cs_offs, gc_floor, cold_lbls, hot_lbls, 0, HashMap::new(), HashMap::new())
                    } else {
                        None
                    };
                    if (hs.is_none() || ((nth(2, hs)).len() == 0)) {
                        cons(ir, cmod)
                    } else {
                        let used_m0 = nth(0, hs);
                        let raw_m = nth(1, hs);
                        let hc_m = nth(2, hs);
                        let rg = (if air_l_fn.is_none() { 0 } else { xa_be_x64_ret_gpr_count(xa_air_fn_rets(air_l_fn), 0) });
                        let used_m = (used_m0 | (if (rg >= 4) { 262 } else { (if (rg == 3) { 6 } else { (if (rg == 2) { 4 } else { 0 }) }) }));
                        let entry_arg_m = xa_be_x64_ccw_entry_mask(gcnt);
                        let ca = xa_be_x64_ccw_assign_cs(cs_offs, entry_copy_m, used_m, entry_arg_m, 0, HashMap::new());
                        if ca.is_none() {
                            cons(ir, cmod)
                        } else {
                            let cs_remap = nth(0, ca);
                            let taken_m = nth(1, ca);
                            let raw_offs = map_keys(raw_m);
                            let raw_remap = xa_be_x64_ccw_assign_raw(raw_offs, used_m, entry_arg_m, taken_m, HashMap::new());
                            if (raw_remap.is_none() || (!(al_truthy(&(xa_be_x64_ccw_cold_fdead_ok_p(cold_ir, hc_m)))))) {
                                cons(ir, cmod)
                            } else {
                                let lv_sp = xa_be_x64_lv_split(ir, None, None, 0, None, None, None, None, None, HashMap::new());
                                let lv_blks_raw = nth(0, lv_sp);
                                let lv_l2b = nth(1, lv_sp);
                                let lv_rmask = if (al_truthy(&(nth(2, lv_sp))) ||
                                        ((!air_l_fn.is_none()) && (xa_be_x64_ret_gpr_count(xa_air_fn_rets(air_l_fn), 0) >= 2))) {
                                    61759
                                } else {
                                    61497
                                };
                                let lv_blks = if lv_blks_raw.is_none() {
                                    None
                                } else {
                                    xa_be_x64_lv_prep_blks(lv_blks_raw, lv_l2b, call_arity_m, lv_rmask, None)
                                };
                                let lv_in = (if lv_blks.is_none() { None } else { xa_be_x64_lv_solve(lv_blks, lv_blks.len()) });
                                if lv_in.is_none() {
                                    cons(ir, cmod)
                                } else {
                                    let hc_tgts = map_keys(hc_m);
                                    let all_hot_m = (taken_m | xa_be_x64_ccw_vals_mask(raw_offs, raw_remap, 0));
                                    let cold_lu = xa_be_x64_ccw_cold_live_u(hc_tgts, lv_l2b, lv_in, 0);
                                    if (!((cold_lu & (all_hot_m & entry_arg_m)) == 0)) {
                                        cons(ir, cmod)
                                    } else {
                                        let ha = xa_be_x64_ccw_alloc_hc(hc_tgts, HashMap::new(), cmod);
                                        let hc_lbl_m = head(ha);
                                        let cmod1 = tail(ha);
                                        let cr = xa_be_x64_ccw_rw_cold(cold_ir, hot_lbls, HashMap::new(), cmod1, None);
                                        let cold_rw0 = nth(0, cr);
                                        let ch_m = nth(1, cr);
                                        let cmod2 = nth(2, cr);
                                        let cold_rw = (if al_truthy(&(unroll_p)) { xa_be_x64_ccw_strip_hdr_st(cold_rw0, None) } else { cold_rw0 });
                                        let cs_all_m = xa_be_x64_ccw_cs_mask(cs_offs, 0);
                                        let seed_ch = xa_be_x64_ccw_def_seed_ch(map_keys(ch_m), cs_all_m, HashMap::new(), HashMap::new(), HashMap::new());
                                        let hdefs = xa_be_x64_ccw_def_fix(hot_body, cs_offs, cs_all_m, cold_lbls, hot_lbls, nth(0, seed_ch), nth(1, seed_ch), nth(2, seed_ch), HashMap::new(), HashMap::new(), HashMap::new(), 16);
                                        if (hdefs.is_none() ||
                                            (!(al_truthy(&(xa_be_x64_ccw_hc_defs_ok_p(hc_tgts, cs_all_m, lv_l2b, lv_in, nth(0, hdefs), nth(1, hdefs), nth(2, hdefs))))))) {
                                            cons(ir, cmod)
                                        } else {
                                            let hot_rw = xa_be_x64_ccw_rw_hot(hot_body, cs_offs, cs_remap, raw_remap, hc_lbl_m, lv_l2b, lv_in, None);
                                            let hc_br = xa_be_x64_ccw_build_hc(hc_tgts, pro_use, cs_offs, cs_remap, raw_offs, raw_remap, hc_lbl_m, lv_l2b, lv_in, nth(0, hdefs), nth(1, hdefs), None);
                                            let ch_br = xa_be_x64_ccw_build_ch(map_keys(ch_m), ch_m, cs_offs, cs_remap, raw_offs, raw_remap, None);
                                            let out_ir = xa_append_fast(
                                                pre_pro,
                                                xa_append_fast(hot_rw, xa_append_fast(hc_br, xa_append_fast(cold_rw, ch_br)))
                                            );
                                            cons(out_ir, cmod2)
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

/// True when GPR `r` is one of the five x86-64 callee-saved registers (rbx, r12..r15) in a `no-tc` function.
// local
fn xa_be_x64_crf_cs_p(r: Val) -> Val {
    ((r == 3) || ((r == 12) || ((r == 13) || ((r == 14) || (r == 15)))))
}

/// Match consecutive prologue callee-saved stores `(3 5 off r)` (distinct cs regs, off < -8); returns `(saves . rest)`.
// local
fn xa_be_x64_crf_match_saves(xs: Val, seen: Val, acc: Val) -> Val {
    if (pairp(xs) &&
        pairp(head(xs)) &&
        (head(head(xs)) == 3) &&
        (nth(1, head(xs)) == 5) &&
        (nth(2, head(xs)) < -8) &&
        al_truthy(&(xa_be_x64_crf_cs_p(nth(3, head(xs))))) &&
        (!(seen.contains_key(nth(3, head(xs)))))) {
        let off = nth(2, head(xs));
        let r = nth(3, head(xs));
        xa_be_x64_crf_match_saves(tail(xs), map_put(seen, r, true), cons(cons(off, r), acc))
    } else {
        cons(reverse(acc), xs)
    }
}

/// Match canonical uncounted prologue `(18 5) (1 5 4) (20 hdr) [(12 4 sub-k)] [(3 5 off r)...]`; returns `(saves . rest)` or nil.
// local
fn xa_be_x64_crf_match_pro(xs: Val) -> Val {
    if (pairp(xs) &&
        (head(xs) == vec![18, 5]) &&
        pairp(tail(xs)) &&
        (head(tail(xs)) == vec![1, 5, 4]) &&
        pairp(tail(tail(xs))) &&
        pairp(head(tail(tail(xs)))) &&
        (head(head(tail(tail(xs)))) == 20)) {
        let r0 = tail(tail(tail(xs)));
        let r1 = if (pairp(r0) && pairp(head(r0)) && (head(head(r0)) == 12) && (nth(1, head(r0)) == 4)) {
            tail(r0)
        } else {
            r0
        };
        xa_be_x64_crf_match_saves(r1, HashMap::new(), None)
    } else {
        None
    }
}

/// Match exact epilogue restore sequence for `saves` followed by `(1 4 5) (19 5) (21)`; returns tail starting at `(21)` or nil.
// local
fn xa_be_x64_crf_match_epi(xs: Val, saves: Val) -> Val {
    if saves.is_none() {
        if (pairp(xs) &&
            (head(xs) == vec![1, 4, 5]) &&
            pairp(tail(xs)) &&
            (head(tail(xs)) == vec![19, 5]) &&
            pairp(tail(tail(xs))) &&
            (head(tail(tail(xs))) == vec![21])) {
            tail(tail(xs))
        } else {
            None
        }
    } else {
        let sv = head(saves);
        if (pairp(xs) &&
            pairp(head(xs)) &&
            (head(head(xs)) == 2) &&
            (nth(1, head(xs)) == tail(sv)) &&
            (nth(2, head(xs)) == 5) &&
            (nth(3, head(xs)) == head(sv))) {
            xa_be_x64_crf_match_epi(tail(xs), tail(saves))
        } else {
            xa_be_x64_crf_match_epi(xs, tail(saves))
        }
    }
}

/// True when any integer register operand of `ins` touches `rsp` (4) or `rbp` (5), or the op is stack/indirect/syscall
/// or an unlisted 0-operand instruction (e.g. `cpuid` 103, `rep movs` 54/55).
// local
fn xa_be_x64_crf_bad_ins_p(ins: Val) -> Val {
    let op = head(ins);
    if ((op == 0) ||
        (op == 5) ||
        (op == 6) ||
        (op == 7) ||
        (op == 8) ||
        (op == 9) ||
        (op == 21) ||
        (op == 50) ||
        (op == 51) ||
        (op == 52) ||
        (op == 75) ||
        (op == 150) ||
        (op == 186) ||
        (op == 191)) {
        None
    } else if ((op == 18) ||
        (op == 19) ||
        (op == 20) ||
        (op == 53) ||
        (op == 54) ||
        (op == 55) ||
        (op == 243) ||
        (op == 244) ||
        (op == 59) ||
        (op == 60) ||
        (op == 103) ||
        tail(ins).is_none()) {
        true
    } else {
        xa_be_x64_crf_any_spbp_p(tail(ins), op, 1)
    }
}

/// True when any GPR-typed operand position of `ins` (starting at 1-based position `p`) is 4 (`rsp`) or 5 (`rbp`).
// local
fn xa_be_x64_crf_any_spbp_p(args: Val, op: Val, p: Val) -> Val {
    if args.is_none() {
        None
    } else {
        let a = head(args);
        let is_reg = if numberp(a) {
            {
                match op {
                    1 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 263 | 29 | 30 | 37 | 56 | 69 | 78 | 139 | 189 | 163 => {
                        ((p == 1) || (p == 2))
                    }
                    2 | 14 | 38 | 135 | 143 | 245 | 261 => {
                        ((p == 1) || (p == 2))
                    }
                    3 | 39 | 136 | 144 | 72 | 73 | 74 => {
                        ((p == 1) || (p == 3))
                    }
                    4 | 10 | 11 | 12 | 13 | 31 | 32 | 33 | 34 | 35 | 36 | 57 | 58 | 61 | 62 | 63 | 64 | 65 | 66 | 238 | 67 | 70 | 137 | 138 | 207 | 141 | 142 | 183 => {
                        (p == 1)
                    }
                    15 | 16 | 17 => {
                        if (op == 17) {
                            (p == 2)
                        } else {
                            (p == 1)
                        }
                    }
                    40 | 42 | 44 | 120 | 148 | 187 | 190 | 246 | 247 => {
                        ((p == 1) || ((p == 2) || (p == 3)))
                    }
                    41 | 43 | 45 | 188 | 248 => {
                        ((p == 1) || ((p == 2) || (p == 3)))
                    }
                    76 | 145 => {
                        ((p == 2) || (p == 3))
                    }
                    77 => {
                        ((p == 1) || (p == 2))
                    }
                    71 | 140 => {
                        (p == 2)
                    }
                    _ => {
                        true
                    }
                }
            }
        } else {
            None
        };
        if (al_truthy(&(is_reg)) && ((a == 4) || (a == 5))) {
            true
        } else {
            xa_be_x64_crf_any_spbp_p(tail(args), op, al_wrap((p + 1)))
        }
    }
}

/// Collect all defined labels in `xs` into a map so non-local tail jumps can be rejected.
// local
fn xa_be_x64_crf_lbls(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else if (head(head(xs)) == 0) {
        xa_be_x64_crf_lbls(tail(xs), map_put(m, nth(1, head(xs)), true))
    } else {
        xa_be_x64_crf_lbls(tail(xs), m)
    }
}

/// Bitmask of callee-saved GPRs (`rbx=3, r12..r15`) referenced by `ins`, or all 5 (`61448`) for unlisted ops
/// (including any unlisted 0-operand op such as `103` `cpuid`, which implicitly clobbers `rbx`).
pub fn xa_be_x64_crf_ins_cs_mask(ins: Val) -> Val {
    let op = head(ins);
    if ((op == 0) ||
        (op == 5) ||
        (op == 6) ||
        (op == 7) ||
        (op == 8) ||
        (op == 9) ||
        (op == 21) ||
        (op == 50) ||
        (op == 51) ||
        (op == 52) ||
        (op == 75) ||
        (op == 150) ||
        (op == 186) ||
        (op == 191)) {
        0
    } else if tail(ins).is_none() {
        61448
    } else {
        xa_be_x64_crf_args_cs_mask(tail(ins), op, 1, 0)
    }
}

/// Accumulates callee-saved GPR bits across known GPR operand positions of `op`; returns `61448` if `op` is unlisted.
// local
fn xa_be_x64_crf_args_cs_mask(args: Val, op: Val, p: Val, mask: Val) -> Val {
    if args.is_none() {
        mask
    } else {
        let a = head(args);
        let kind = {
            match op {
                1 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 263 | 29 | 30 | 37 | 56 | 69 | 78 | 139 | 189 | 163 => {
                    if ((p == 1) || (p == 2)) {
                        1
                    } else {
                        0
                    }
                }
                2 | 14 | 38 | 135 | 143 | 245 | 261 => {
                    if ((p == 1) || (p == 2)) {
                        1
                    } else {
                        0
                    }
                }
                3 | 39 | 136 | 144 | 72 | 73 | 74 => {
                    if ((p == 1) || (p == 3)) {
                        1
                    } else {
                        0
                    }
                }
                4 | 10 | 11 | 12 | 13 | 31 | 32 | 33 | 34 | 35 | 36 | 57 | 58 | 61 | 62 | 63 | 64 | 65 | 66 | 238 | 67 | 70 | 137 | 138 | 207 | 141 | 142 | 183 => {
                    if (p == 1) {
                        1
                    } else {
                        0
                    }
                }
                15 | 16 | 17 => {
                    if al_truthy(&((if (op == 17) { (p == 2) } else { (p == 1) }))) {
                        1
                    } else {
                        0
                    }
                }
                40 | 42 | 44 | 120 | 148 | 187 | 190 | 246 | 247 => {
                    if ((p == 1) || (p == 2) || (p == 3)) {
                        1
                    } else {
                        0
                    }
                }
                41 | 43 | 45 | 188 | 248 => {
                    if ((p == 1) || (p == 2) || (p == 3)) {
                        1
                    } else {
                        0
                    }
                }
                76 | 145 => {
                    if ((p == 2) || (p == 3)) {
                        1
                    } else {
                        0
                    }
                }
                77 => {
                    if ((p == 1) || (p == 2)) {
                        1
                    } else {
                        0
                    }
                }
                71 | 140 => {
                    if (p == 2) {
                        1
                    } else {
                        0
                    }
                }
                _ => {
                    2
                }
            }
        };
        if (kind == 2) {
            61448
        } else if ((kind == 1) && numberp(a) && al_truthy(&(xa_be_x64_crf_cs_p(a)))) {
            xa_be_x64_crf_args_cs_mask(tail(args), op, al_wrap((p + 1)), (mask | al_wrap((1 << (a & 63)))))
        } else {
            xa_be_x64_crf_args_cs_mask(tail(args), op, al_wrap((p + 1)), mask)
        }
    }
}

/// Keeps only callee-saved entries `(off . r)` from `saves` whose bit `r` is set in `used-cs`.
// local
fn xa_be_x64_crf_filter_saves(saves: Val, used_cs: Val, acc: Val) -> Val {
    if saves.is_none() {
        reverse(acc)
    } else {
        let sv = head(saves);
        xa_be_x64_crf_filter_saves(tail(saves), used_cs, (if (!((used_cs & al_wrap((1 << (tail(sv) & 63)))) == 0)) { cons(sv, acc) } else { acc }))
    }
}

/// True when `saves` keeps either pinned heap register (`r12` or `r13`), which R4 requires inside a framed header.
// local
fn xa_be_x64_crf_has_heap_p(saves: Val) -> Val {
    if saves.is_none() {
        None
    } else if ((tail(head(saves)) == 12) || (tail(head(saves)) == 13)) {
        true
    } else {
        xa_be_x64_crf_has_heap_p(tail(saves))
    }
}

/// Scan `xs` validating single-prologue, zero spill/rbp/rsp usage, exact epilogues, and tracking calls, trap jumps
/// and actually-used callee-saved GPRs. Returns `(list saves has-ret-call has-trap-call has-trap-jmp used-cs)` or nil.
// local
fn xa_be_x64_crf_scan(xs: Val, lbls: Val, pro_saves: Val, has_ret_call: Val, has_trap_call: Val, has_trap_jmp: Val, used_cs: Val) -> Val {
    if xs.is_none() {
        if pro_saves.is_none() {
            None
        } else {
            vec![head(pro_saves), has_ret_call, has_trap_call, has_trap_jmp, used_cs]
        }
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (pro_saves.is_none() &&
            (ins == vec![70, 11, 504]) &&
            pairp(tail(xs)) &&
            (head(tail(xs)) == vec![22, 4, 11]) &&
            pairp(tail(tail(xs))) &&
            (head(tail(tail(xs))) == vec![5, "be", "rt_sb_stack_err"])) {
            xa_be_x64_crf_scan(tail(tail(tail(xs))), lbls, pro_saves, has_ret_call, has_trap_call, has_trap_jmp, used_cs)
        } else if (pro_saves.is_none() && (ins == vec![18, 5])) {
            let pm = xa_be_x64_crf_match_pro(xs);
            if pm.is_none() {
                None
            } else {
                xa_be_x64_crf_scan(tail(pm), lbls, vec![head(pm)], has_ret_call, has_trap_call, has_trap_jmp, used_cs)
            }
        } else if ((!pro_saves.is_none()) &&
            al_truthy(&({
                let em = xa_be_x64_crf_match_epi(xs, head(pro_saves));
                (!em.is_none())
            }))) {
            xa_be_x64_crf_scan(tail(xa_be_x64_crf_match_epi(xs, head(pro_saves))), lbls, pro_saves, has_ret_call, has_trap_call, has_trap_jmp, used_cs)
        } else if (op == 9) {
            if al_truthy(&(xa_be_x64_noreturn_rt_p(nth(1, ins)))) {
                xa_be_x64_crf_scan(tail(xs), lbls, pro_saves, has_ret_call, true, has_trap_jmp, used_cs)
            } else {
                xa_be_x64_crf_scan(tail(xs), lbls, pro_saves, true, has_trap_call, has_trap_jmp, used_cs)
            }
        } else if ((op == 5) || (op == 6)) {
            let tgt = nth(2, ins);
            if lbls.contains_key(tgt) {
                xa_be_x64_crf_scan(tail(xs), lbls, pro_saves, has_ret_call, has_trap_call, has_trap_jmp, used_cs)
            } else if al_truthy(&(xa_be_x64_noreturn_rt_p(tgt))) {
                xa_be_x64_crf_scan(tail(xs), lbls, pro_saves, has_ret_call, has_trap_call, true, used_cs)
            } else {
                None
            }
        } else if ((op == 7) || (op == 8)) {
            let tgt = nth(1, ins);
            if lbls.contains_key(tgt) {
                xa_be_x64_crf_scan(tail(xs), lbls, pro_saves, has_ret_call, has_trap_call, has_trap_jmp, used_cs)
            } else if al_truthy(&(xa_be_x64_noreturn_rt_p(tgt))) {
                xa_be_x64_crf_scan(tail(xs), lbls, pro_saves, has_ret_call, has_trap_call, true, used_cs)
            } else {
                None
            }
        } else if al_truthy(&(xa_be_x64_crf_bad_ins_p(ins))) {
            None
        } else {
            xa_be_x64_crf_scan(tail(xs), lbls, pro_saves, has_ret_call, has_trap_call, has_trap_jmp, (used_cs | xa_be_x64_crf_ins_cs_mask(ins)))
        }
    }
}

/// Build reversed push prologue / pop epilogue lists for `saves` and 8-byte alignment pad `pad8`.
// local
fn xa_be_x64_crf_push_rev(saves: Val, pad8: Val, acc: Val) -> Val {
    if saves.is_none() {
        if al_truthy(&(pad8)) {
            cons(vec![12, 4, 8], acc)
        } else {
            acc
        }
    } else {
        xa_be_x64_crf_push_rev(tail(saves), pad8, cons(vec![18, tail(head(saves))], acc))
    }
}

/// Build reversed pop epilogue list (in reverse LIFO order) for `saves` and 8-byte alignment pad `pad8`.
// local
fn xa_be_x64_crf_pop_rev(saves: Val, pad8: Val) -> Val {
    xa_be_x64_crf_pop_loop(reverse(saves), (if al_truthy(&(pad8)) { vec![vec![11, 4, 8]] } else { None }))
}

/// Loop helper appending `(19 r)` onto reversed epilogue accumulator `acc`.
// local
fn xa_be_x64_crf_pop_loop(rsaves: Val, acc: Val) -> Val {
    if rsaves.is_none() {
        acc
    } else {
        xa_be_x64_crf_pop_loop(tail(rsaves), cons(vec![19, tail(head(rsaves))], acc))
    }
}

/// True when every returning call in `xs` is a direct non-runtime `(9 tgt)` tail call immediately before a matched epilogue.
/// Rejects indirect call/jump/syscall opcodes (`59`/`60`/`53`) explicitly so `tail-opt` never disagrees with `has-ret-call`.
// local
fn xa_be_x64_crf_all_tail_p(xs: Val, saves: Val) -> Val {
    if xs.is_none() {
        true
    } else {
        let op = head(head(xs));
        if ((op == 59) || (op == 60) || (op == 53)) {
            None
        } else if ((op == 9) && (!(al_truthy(&(xa_be_x64_noreturn_rt_p(nth(1, head(xs)))))))) {
            let tgt = nth(1, head(xs));
            if stringp(tgt) {
                if (!((tgt.len() >= 3) && al_truthy(&(string_eq_at(tgt, 0, "rt_"))))) {
                    if (!((xa_be_x64_crf_match_epi(tail(xs), saves)).is_none())) {
                        xa_be_x64_crf_all_tail_p(tail(xa_be_x64_crf_match_epi(tail(xs), saves)), saves)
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
            xa_be_x64_crf_all_tail_p(tail(xs), saves)
        }
    }
}

/// Rewrite the validated IR replacing the rbp prologue and every matched epilogue with push/pop / sub-rsp.
/// When `pad-traps` is true (zero returning calls, even push count), emit `(12 4 8)` immediately before each cold
/// noreturn trap `call` so SysV 16-byte stack alignment holds at every call with zero hot-path overhead.
/// When `tail-opt` is true (`kept == nil` and every returning call is a tail call), emit `(7 tgt)` with no stack pad.
// local
fn xa_be_x64_crf_rewrite(xs: Val, saves: Val, pro_rev: Val, epi_rev: Val, pad_traps: Val, tail_opt: Val, done_pro: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if ((!al_truthy(&(done_pro))) && (head(xs) == vec![18, 5])) {
        let pm = xa_be_x64_crf_match_pro(xs);
        xa_be_x64_crf_rewrite(tail(pm), saves, pro_rev, epi_rev, pad_traps, tail_opt, true, append(pro_rev, acc))
    } else if (al_truthy(&(tail_opt)) &&
        (head(head(xs)) == 9) &&
        (!(al_truthy(&(xa_be_x64_noreturn_rt_p(nth(1, head(xs)))))))) {
        let em = xa_be_x64_crf_match_epi(tail(xs), saves);
        xa_be_x64_crf_rewrite(tail(em), saves, pro_rev, epi_rev, pad_traps, tail_opt, done_pro, cons(vec![7, nth(1, head(xs))], acc))
    } else if al_truthy(&({
        let em = xa_be_x64_crf_match_epi(xs, saves);
        (!em.is_none())
    })) {
        let em = xa_be_x64_crf_match_epi(xs, saves);
        xa_be_x64_crf_rewrite(tail(em), saves, pro_rev, epi_rev, pad_traps, tail_opt, done_pro, cons(vec![21], append(epi_rev, acc)))
    } else if (al_truthy(&(pad_traps)) &&
        (head(head(xs)) == 9) &&
        al_truthy(&(xa_be_x64_noreturn_rt_p(nth(1, head(xs)))))) {
        xa_be_x64_crf_rewrite(tail(xs), saves, pro_rev, epi_rev, pad_traps, tail_opt, done_pro, cons(head(xs), cons(vec![12, 4, 8], acc)))
    } else {
        xa_be_x64_crf_rewrite(tail(xs), saves, pro_rev, epi_rev, pad_traps, tail_opt, done_pro, cons(head(xs), acc))
    }
}

/// Build a map from label -> remaining instruction tail for O(1) dead-register checks at branch targets.
pub fn xa_be_x64_pp_lbl_tails(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else if (head(head(xs)) == 0) {
        xa_be_x64_pp_lbl_tails(tail(xs), map_put(m, nth(1, head(xs)), tail(xs)))
    } else {
        xa_be_x64_pp_lbl_tails(tail(xs), m)
    }
}

/// Post-liveness `tzcnt` coalescing: `(189 d s) (1 r d) ...` -> `(189 r s) ...` once `p2` drops dead shift copies.
// local
fn xa_be_x64_pp_tzcnt_coal(d: Val, s: Val, r: Val, rest: Val, fuel: i64, single_ret_p: Val, acc: Val) -> Val {
    if (rest.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(rest);
        let op = head(ins);
        if ((op == 21) &&
            (!(d == 0)) &&
            (!(d == 3)) &&
            (!(d == 4)) &&
            (!(d == 5)) &&
            (!(d == 12)) &&
            (!(d == 13)) &&
            (!(d == 14)) &&
            (!(d == 15)) &&
            (al_truthy(&(single_ret_p)) || ((!(d == 1)) && (!(d == 2)) && (!(d == 8))))) {
            xa_rev_prepend(cons(ins, acc), tail(rest))
        } else if ((op == 4) && (!(head(tail(ins)) == r))) {
            if (head(tail(ins)) == d) {
                xa_rev_prepend(acc, rest)
            } else {
                xa_be_x64_pp_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), single_ret_p, cons(ins, acc))
            }
        } else if (((op == 34) || (op == 35) || (op == 36)) &&
            (!(head(tail(ins)) == r)) &&
            (!(head(tail(ins)) == d))) {
            xa_be_x64_pp_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), single_ret_p, cons(ins, acc))
        } else if (((op == 57) || (op == 58) || (op == 67)) &&
            (!(d == 1)) &&
            (!(r == 1)) &&
            (!(head(tail(ins)) == r)) &&
            (!(head(tail(ins)) == d))) {
            xa_be_x64_pp_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), single_ret_p, cons(ins, acc))
        } else if (((op == 23) || (op == 24) || (op == 25) || (op == 26) || (op == 27)) &&
            (!(head(tail(ins)) == r)) &&
            (!(head(tail(ins)) == d))) {
            let s2 = (if (nth(2, ins) == d) { r } else { nth(2, ins) });
            xa_be_x64_pp_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), single_ret_p, cons(vec![op, head(tail(ins)), s2], acc))
        } else if (((op == 188) || (op == 45)) && (!(nth(1, ins) == d)) && (!(nth(2, ins) == d))) {
            let sv = (if (nth(3, ins) == d) { r } else { nth(3, ins) });
            let nins = if pairp(tail(tail(tail(tail(ins))))) {
                vec![op, nth(1, ins), nth(2, ins), sv, nth(4, ins)]
            } else {
                vec![op, nth(1, ins), nth(2, ins), sv]
            };
            xa_be_x64_pp_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), single_ret_p, cons(nins, acc))
        } else if ((op == 148) && (!(head(tail(ins)) == r)) && (!(head(tail(ins)) == d))) {
            let b = (if (nth(2, ins) == d) { r } else { nth(2, ins) });
            let ix = (if (nth(3, ins) == d) { r } else { nth(3, ins) });
            if (ix == 4) {
                None
            } else {
                xa_be_x64_pp_tzcnt_coal(d, s, r, tail(rest), al_wrap((fuel - 1)), single_ret_p, cons(vec![148, head(tail(ins)), b, ix, nth(4, ins), nth(5, ins)], acc))
            }
        } else {
            None
        }
    }
}

/// True when `xs` only uses `rcx` (1) as shift count in `(57/58/67 r)` before `rcx` dies (no other reads of `rcx` or flags).
// local
fn xa_be_x64_pp_rcx_shift_only_p(xs: Val, lt_m: Val, fuel: i64, single_ret_p: Val) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 57) || (op == 58) || (op == 67)) {
            if (!(head(tail(ins)) == 1)) {
                xa_be_x64_pp_const_ret_p(1, tail(xs), 8, single_ret_p)
            } else {
                None
            }
        } else if ((op == 10) || (op == 12) || (op == 11) || (op == 4)) {
            if (!(head(tail(ins)) == 1)) {
                xa_be_x64_pp_rcx_shift_only_p(tail(xs), lt_m, al_wrap((fuel - 1)), single_ret_p)
            } else {
                None
            }
        } else if (op == 22) {
            if (!(head(tail(ins)) == 1)) {
                if (!(nth(2, ins) == 1)) {
                    xa_be_x64_pp_rcx_shift_only_p(tail(xs), lt_m, al_wrap((fuel - 1)), single_ret_p)
                } else {
                    None
                }
            } else {
                None
            }
        } else if ((op == 5) || (op == 6)) {
            if al_truthy(&(xa_be_x64_pp_dead_at_lbl_p(1, nth(2, ins), lt_m, single_ret_p))) {
                xa_be_x64_pp_rcx_shift_only_p(tail(xs), lt_m, al_wrap((fuel - 1)), single_ret_p)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Skip a short prefix of instructions that do not touch GPR `r` (stopping at `(0 L)` labels, indirect transfers, or returns)
/// before an equality compare on `r`. Returns `(cons rev-prefix tail)` or nil.
// local
fn xa_be_x64_pp_skip_indep(r: Val, xs: Val, lt_m: Val, fuel: i64, single_ret_p: Val, acc: Val) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 10) && (head(tail(ins)) == r)) {
            cons(acc, xs)
        } else if ((op == 51) || (op == 191)) {
            xa_be_x64_pp_skip_indep(r, tail(xs), lt_m, al_wrap((fuel - 1)), single_ret_p, cons(ins, acc))
        } else if (((op == 5) || (op == 6)) &&
            al_truthy(&(xa_be_x64_pp_dead_at_tgt_p(r, nth(2, ins), lt_m, single_ret_p)))) {
            xa_be_x64_pp_skip_indep(r, tail(xs), lt_m, al_wrap((fuel - 1)), single_ret_p, cons(ins, acc))
        } else if (((op == 1) ||
                (op == 2) ||
                (op == 14) ||
                (op == 22) ||
                (op == 26) ||
                (op == 28) ||
                (op == 263) ||
                (op == 38) ||
                (op == 135) ||
                (op == 143) ||
                (op == 245) ||
                (op == 261)) &&
            (!(head(tail(ins)) == r)) &&
            (!(nth(2, ins) == r))) {
            xa_be_x64_pp_skip_indep(r, tail(xs), lt_m, al_wrap((fuel - 1)), single_ret_p, cons(ins, acc))
        } else if (((op == 4) || (op == 10) || (op == 31) || (op == 141)) && (!(head(tail(ins)) == r))) {
            xa_be_x64_pp_skip_indep(r, tail(xs), lt_m, al_wrap((fuel - 1)), single_ret_p, cons(ins, acc))
        } else if ((op == 140) && (!(nth(2, ins) == r))) {
            xa_be_x64_pp_skip_indep(r, tail(xs), lt_m, al_wrap((fuel - 1)), single_ret_p, cons(ins, acc))
        } else {
            None
        }
    }
}

/// Fold `(143 r b d) (31 r 65535)` (`movswq` + `and 0xffff`) when `r` is only tested for zero (`e`/`ne` -> macro-fused
/// `test r, r`) or compared for equality against 16-bit constants (`0..65535` -> signed `sext16` compare without `and`).
/// Returns `(cons emitted-rev rest)` or nil.
// local
fn xa_be_x64_pp_try_u16_mask(ins: Val, r1: Val, lt_m: Val, single_ret_p: Val) -> Val {
    let r = head(tail(ins));
    if ((r == 4) ||
        (r == 5) ||
        r1.is_none() ||
        (!(head(head(r1)) == 31)) ||
        (!(head(tail(head(r1))) == r)) ||
        (!(nth(2, head(r1)) == 65535)) ||
        tail(r1).is_none()) {
        None
    } else {
        let r2 = tail(r1);
        let i2 = head(r2);
        let op2 = head(i2);
        if (((op2 == 5) || (op2 == 6)) &&
            ((head(tail(i2)) == "e") || (head(tail(i2)) == "ne")) &&
            al_truthy(&(xa_be_x64_pp_flags_dead_p(tail(r2), 16))) &&
            al_truthy(&(xa_be_x64_pp_flags_dead_p(lt_m.get(nth(2, i2)), 16))) &&
            al_truthy(&(xa_be_x64_pp_dead_at_tgt_p(r, nth(2, i2), lt_m, single_ret_p))) &&
            al_truthy(&(xa_be_x64_pp_overwrites_soon_sr_p(r, tail(r2), lt_m, 24, single_ret_p)))) {
            cons(vec![i2, vec![28, r, r], ins], tail(r2))
        } else if (((op2 == 144) || (op2 == 39)) &&
            (nth(3, i2) == r) &&
            (!(nth(1, i2) == r)) &&
            al_truthy(&(xa_be_x64_pp_overwrites_soon_sr_p(r, tail(r2), lt_m, 40, single_ret_p))) &&
            al_truthy(&(xa_be_x64_pp_flags_dead_p(tail(r2), 16)))) {
            cons(vec![i2, ins], tail(r2))
        } else {
            let sk = if al_truthy(&(xa_be_x64_pp_flags_dead_p(r2, 16))) {
                xa_be_x64_pp_skip_indep(r, r2, lt_m, 24, single_ret_p, None)
            } else {
                None
            };
            if sk.is_none() {
                None
            } else {
                let pre_rev = head(sk);
                let c2 = tail(sk);
                let ci = head(c2);
                if (!((head(ci) == 10) &&
                    (head(tail(ci)) == r) &&
                    numberp(nth(2, ci)) &&
                    (nth(2, ci) >= 0) &&
                    (nth(2, ci) <= 65535) &&
                    pairp(tail(c2)) &&
                    ((head(head(tail(c2))) == 5) || (head(head(tail(c2))) == 6)) &&
                    ((head(tail(head(tail(c2)))) == "e") || (head(tail(head(tail(c2)))) == "ne")) &&
                    al_truthy(&(xa_be_x64_pp_dead_at_tgt_p(r, nth(2, head(tail(c2))), lt_m, single_ret_p))) &&
                    al_truthy(&(xa_be_x64_pp_flags_dead_p(lt_m.get(nth(2, head(tail(c2)))), 16))))) {
                    None
                } else {
                    let k1 = nth(2, ci);
                    let sk1 = (if (k1 >= 32768) { (k1 - 65536) } else { k1 });
                    let j1 = head(tail(c2));
                    let r3 = tail(tail(c2));
                    let mid = xa_append_fast(pre_rev, vec![ins]);
                    if (al_truthy(&(xa_be_x64_pp_overwrites_soon_sr_p(r, r3, lt_m, 8, single_ret_p))) &&
                        al_truthy(&(xa_be_x64_pp_flags_dead_p(r3, 16)))) {
                        cons(cons(j1, cons(vec![10, r, sk1], mid)), r3)
                    } else if (pairp(r3) &&
                        (head(head(r3)) == 10) &&
                        (head(tail(head(r3))) == r) &&
                        numberp(nth(2, head(r3))) &&
                        (nth(2, head(r3)) >= 0) &&
                        (nth(2, head(r3)) <= 65535) &&
                        pairp(tail(r3)) &&
                        ((head(head(tail(r3))) == 5) || (head(head(tail(r3))) == 6)) &&
                        ((head(tail(head(tail(r3)))) == "e") || (head(tail(head(tail(r3)))) == "ne")) &&
                        al_truthy(&(xa_be_x64_pp_dead_at_tgt_p(r, nth(2, head(tail(r3))), lt_m, single_ret_p))) &&
                        al_truthy(&(xa_be_x64_pp_flags_dead_p(lt_m.get(nth(2, head(tail(r3)))), 16))) &&
                        al_truthy(&(xa_be_x64_pp_flags_dead_p(tail(tail(r3)), 16))) &&
                        al_truthy(&(xa_be_x64_pp_overwrites_soon_sr_p(r, tail(tail(r3)), lt_m, 16, single_ret_p)))) {
                        let k2 = nth(2, head(r3));
                        let sk2 = (if (k2 >= 32768) { (k2 - 65536) } else { k2 });
                        let j2 = head(tail(r3));
                        cons(cons(j2, cons(vec![10, r, sk2], cons(j1, cons(vec![10, r, sk1], mid)))), tail(tail(r3)))
                    } else {
                        None
                    }
                }
            }
        }
    }
}

/// Post-liveness raw micro-peepholes:
/// (1) `(10 r K) (5 cc L) (12 r K)` -> `(12 r K) (5 cc L)` when `r` is dead at `L` (exact same flags on x86-64);
/// (2) `(189 d s) (1 r d)` coalesced to `(189 r s)` after `p2` removes dead shift-result copies;
/// (3) `(1 11 a) (1 a b) (24 a 11) (22 a c) (5 cc L)` -> `(1 11 b) (24 11 a) (22 11 c) (5 cc L)` when `a` dies.
// local
fn xa_be_x64_pp_raw_loop(xs: Val, lt_m: Val, align32_p: Val, single_ret_p: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if ((op == 10) &&
            pairp(r1) &&
            ((head(head(r1)) == 5) || (head(head(r1)) == 6)) &&
            pairp(tail(r1)) &&
            (head(head(tail(r1))) == 12) &&
            al_truthy(&({
                let r = head(tail(ins));
                let k = nth(2, ins);
                let j = head(r1);
                let subi = head(tail(r1));
                if (head(tail(subi)) == r) {
                    if (nth(2, subi) == k) {
                        xa_be_x64_pp_dead_at_lbl_p(r, nth(2, j), lt_m, single_ret_p)
                    } else {
                        None
                    }
                } else {
                    None
                }
            }))) {
            xa_be_x64_pp_raw_loop(tail(tail(r1)), lt_m, align32_p, single_ret_p, cons(head(r1), cons(head(tail(r1)), acc)))
        } else if ((op == 189) &&
            pairp(r1) &&
            (head(head(r1)) == 1) &&
            (nth(2, head(r1)) == head(tail(ins))) &&
            al_truthy(&({
                let r = head(tail(head(r1)));
                let d = head(tail(ins));
                ((!(r == d)) && ((!(r == 4)) && (!(r == 5))))
            }))) {
            let d = head(tail(ins));
            let s = nth(2, ins);
            let r = head(tail(head(r1)));
            let coal = xa_be_x64_pp_tzcnt_coal(d, s, r, tail(r1), 12, single_ret_p, None);
            if coal.is_none() {
                xa_be_x64_pp_raw_loop(r1, lt_m, align32_p, single_ret_p, cons(ins, acc))
            } else {
                let acc0 = if ((!(d == s)) &&
                        pairp(acc) &&
                        (head(head(acc)) == 163) &&
                        (head(tail(head(acc))) == d) &&
                        (nth(2, head(acc)) == d)) {
                    tail(acc)
                } else {
                    acc
                };
                let acc1 = (if (r == s) { acc0 } else { cons(vec![163, r, r], acc0) });
                xa_be_x64_pp_raw_loop(coal, lt_m, align32_p, single_ret_p, cons(vec![189, r, s], acc1))
            }
        } else if ((op == 1) &&
            (head(tail(ins)) == 11) &&
            pairp(r1) &&
            (head(head(r1)) == 1) &&
            pairp(tail(r1)) &&
            (head(head(tail(r1))) == 24) &&
            pairp(tail(tail(r1))) &&
            (head(head(tail(tail(r1)))) == 22) &&
            pairp(tail(tail(tail(r1)))) &&
            ((head(head(tail(tail(tail(r1))))) == 5) || (head(head(tail(tail(tail(r1))))) == 6)) &&
            al_truthy(&({
                let a = nth(2, ins);
                let b = nth(2, head(r1));
                let subi = head(tail(r1));
                let cmpi = head(tail(tail(r1)));
                let j = head(tail(tail(tail(r1))));
                if (!(a == 11)) {
                    if (!(b == 11)) {
                        if (!(a == b)) {
                            if (head(tail(head(r1))) == a) {
                                if (head(tail(subi)) == a) {
                                    if (nth(2, subi) == 11) {
                                        if (head(tail(cmpi)) == a) {
                                            if (!(nth(2, cmpi) == 11)) {
                                                if (!(nth(2, cmpi) == a)) {
                                                    if al_truthy(&(xa_be_x64_pp_dead_at_lbl_p(a, nth(2, j), lt_m, single_ret_p))) {
                                                        if al_truthy(&(xa_be_x64_pp_dead_at_lbl_p(11, nth(2, j), lt_m, single_ret_p))) {
                                                            if al_truthy(&(xa_be_x64_pp_overwrites_soon_sr_p(a, tail(tail(tail(tail(r1)))), lt_m, 10, single_ret_p))) {
                                                                xa_be_x64_pp_overwrites_soon_sr_p(11, tail(tail(tail(tail(r1)))), lt_m, 10, single_ret_p)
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
            let a = nth(2, ins);
            let b = nth(2, head(r1));
            let cmpi = head(tail(tail(r1)));
            let j = head(tail(tail(tail(r1))));
            let rest = tail(tail(tail(tail(r1))));
            xa_be_x64_pp_raw_loop(rest, lt_m, align32_p, single_ret_p, cons(j, cons(vec![22, 11, nth(2, cmpi)], cons(vec![24, 11, a], cons(vec![1, 11, b], acc)))))
        } else if ((op == 31) &&
            (head(tail(ins)) == 1) &&
            (nth(2, ins) == 63) &&
            pairp(r1) &&
            ((head(head(r1)) == 10) || (head(head(r1)) == 12) || (head(head(r1)) == 22)) &&
            al_truthy(&(xa_be_x64_pp_rcx_shift_only_p(r1, lt_m, 8, single_ret_p)))) {
            xa_be_x64_pp_raw_loop(r1, lt_m, align32_p, single_ret_p, acc)
        } else if ((op == 34) &&
            al_truthy(&({
                let k = nth(2, ins);
                ((k >= 1) && (k <= 3))
            })) &&
            (!(head(tail(ins)) == 4)) &&
            (!(head(tail(ins)) == 5)) &&
            pairp(r1) &&
            (head(head(r1)) == 23) &&
            (head(tail(head(r1))) == head(tail(ins))) &&
            (!(nth(2, head(r1)) == head(tail(ins)))) &&
            (!(nth(2, head(r1)) == 4)) &&
            (!(nth(2, head(r1)) == 5)) &&
            pairp(tail(r1)) &&
            (head(head(tail(r1))) == 21)) {
            xa_be_x64_pp_raw_loop(tail(r1), lt_m, align32_p, single_ret_p, cons(vec![148, head(tail(ins)), nth(2, head(r1)), head(tail(ins)), nth(2, ins), 0], acc))
        } else if ((op == 1) &&
            (nth(2, ins) == 11) &&
            (!(head(tail(ins)) == 11)) &&
            (!(head(tail(ins)) == 4)) &&
            (!(head(tail(ins)) == 5)) &&
            pairp(r1) &&
            (head(head(r1)) == 33) &&
            (head(tail(head(r1))) == head(tail(ins))) &&
            (nth(2, head(r1)) == -1) &&
            pairp(tail(r1)) &&
            (head(head(tail(r1))) == 190) &&
            (nth(3, head(tail(r1))) == head(tail(ins))) &&
            (!(nth(1, head(tail(r1))) == head(tail(ins)))) &&
            (!(nth(2, head(tail(r1))) == head(tail(ins)))) &&
            (!(nth(1, head(tail(r1))) == 11)) &&
            (!(nth(2, head(tail(r1))) == 11)) &&
            al_truthy(&(xa_be_x64_pp_overwrites_soon_sr_p(head(tail(ins)), tail(tail(r1)), lt_m, 8, single_ret_p))) &&
            al_truthy(&(xa_be_x64_pp_overwrites_soon_sr_p(11, tail(tail(r1)), lt_m, 8, single_ret_p)))) {
            let rmw = head(tail(r1));
            let aop = nth(5, rmw);
            let inv = if ((aop == 23) || (aop == 24) || (aop == 25) || (aop == 26) || (aop == 27)) {
                vec![62, 11]
            } else {
                vec![33, 11, -1]
            };
            xa_be_x64_pp_raw_loop(tail(tail(r1)), lt_m, align32_p, single_ret_p, cons(vec![190, nth(1, rmw), nth(2, rmw), 11, nth(4, rmw), aop], cons(inv, acc)))
        } else if ((op == 143) && (!((xa_be_x64_pp_try_u16_mask(ins, r1, lt_m, single_ret_p)).is_none()))) {
            let m = xa_be_x64_pp_try_u16_mask(ins, r1, lt_m, single_ret_p);
            xa_be_x64_pp_raw_loop(tail(m), lt_m, align32_p, single_ret_p, append(head(m), acc))
        } else if ((op == 34) && (!((xa_be_x64_pp_try_shl_lea(ins, r1, acc, lt_m)).is_none()))) {
            let m = xa_be_x64_pp_try_shl_lea(ins, r1, acc, lt_m);
            xa_be_x64_pp_raw_loop(nth(2, m), lt_m, align32_p, single_ret_p, append(nth(0, m), nth(1, m)))
        } else if (al_truthy(&(align32_p)) &&
            (op == 51) &&
            pairp(acc) &&
            al_truthy(&({
                let pop = head(head(acc));
                ((pop == 7) || ((pop == 8) || ((pop == 21) || (pop == 75))))
            })) &&
            pairp(r1) &&
            (head(head(r1)) == 0) &&
            al_truthy(&(xa_be_x64_pp_tight_loop_p(nth(1, head(r1)), tail(r1), 42)))) {
            xa_be_x64_pp_raw_loop(r1, lt_m, align32_p, single_ret_p, cons(vec![191], acc))
        } else if ((op == 3) &&
            (nth(1, ins) == 5) &&
            (nth(2, ins) < -8) &&
            (!(nth(3, ins) == 4)) &&
            (!(nth(3, ins) == 5)) &&
            pairp(r1) &&
            (head(head(r1)) == 2) &&
            (nth(2, head(r1)) == 5) &&
            (nth(3, head(r1)) == nth(2, ins)) &&
            (!(head(tail(head(r1))) == 4)) &&
            (!(head(tail(head(r1))) == 5))) {
            let d = head(tail(head(r1)));
            let s = nth(3, ins);
            xa_be_x64_pp_raw_loop(tail(r1), lt_m, align32_p, single_ret_p, (if (d == s) { cons(ins, acc) } else { cons(vec![1, d, s], cons(ins, acc)) }))
        } else if ((op == 142) &&
            (nth(1, ins) == 5) &&
            (nth(2, ins) < -8) &&
            pairp(r1) &&
            (head(head(r1)) == 2) &&
            (nth(2, head(r1)) == 5) &&
            (nth(3, head(r1)) == nth(2, ins)) &&
            (!(head(tail(head(r1))) == 4)) &&
            (!(head(tail(head(r1))) == 5))) {
            let d = head(tail(head(r1)));
            let k = nth(3, ins);
            let rep = if ((k == 0) && al_truthy(&(xa_be_x64_pp_flags_dead_p(tail(r1), 16)))) {
                vec![163, d, d]
            } else {
                vec![4, d, k]
            };
            xa_be_x64_pp_raw_loop(tail(r1), lt_m, align32_p, single_ret_p, cons(rep, cons(ins, acc)))
        } else if ((op == 4) &&
            numberp(nth(2, ins)) &&
            (nth(2, ins) > 0) &&
            (nth(2, ins) <= 9223372036854775807) &&
            pairp(r1) &&
            (head(head(r1)) == 28) &&
            (head(tail(head(r1))) == head(tail(ins))) &&
            (nth(2, head(r1)) == head(tail(ins))) &&
            pairp(tail(r1)) &&
            ((head(head(tail(r1))) == 5) || (head(head(tail(r1))) == 6)) &&
            al_truthy(&({
                let cc = head(tail(head(tail(r1))));
                ((cc == "le") || ((cc == "l") || ((cc == "e") || (cc == "s"))))
            })) &&
            al_truthy(&(xa_be_x64_pp_flags_dead_p(tail(tail(r1)), 16)))) {
            xa_be_x64_pp_raw_loop(tail(tail(r1)), lt_m, align32_p, single_ret_p, cons(ins, acc))
        } else if ((op == 2) &&
            (!(head(tail(ins)) == 4)) &&
            (!(head(tail(ins)) == 5)) &&
            (nth(2, ins) == 5) &&
            (nth(3, ins) < -8) &&
            pairp(r1) &&
            (head(head(r1)) == 12) &&
            (head(tail(head(r1))) == head(tail(ins))) &&
            pairp(tail(r1)) &&
            (head(head(tail(r1))) == 3) &&
            (nth(1, head(tail(r1))) == 5) &&
            (nth(3, head(tail(r1))) == head(tail(ins))) &&
            (!(nth(2, head(tail(r1))) == nth(3, ins))) &&
            pairp(tail(tail(r1))) &&
            (head(tail(tail(r1))) == ins) &&
            pairp(tail(tail(tail(r1)))) &&
            (head(head(tail(tail(tail(r1))))) == 12) &&
            (head(tail(head(tail(tail(tail(r1)))))) == head(tail(ins))) &&
            pairp(tail(tail(tail(tail(r1))))) &&
            (head(head(tail(tail(tail(tail(r1)))))) == 3) &&
            (nth(1, head(tail(tail(tail(tail(r1)))))) == 5) &&
            (nth(3, head(tail(tail(tail(tail(r1)))))) == head(tail(ins))) &&
            (!(nth(2, head(tail(tail(tail(tail(r1)))))) == nth(3, ins)))) {
            let r = head(tail(ins));
            let k1 = nth(2, head(r1));
            let st1 = head(tail(r1));
            let k2 = nth(2, head(tail(tail(tail(r1)))));
            let st2 = head(tail(tail(tail(tail(r1)))));
            let rest2 = tail(tail(tail(tail(tail(r1)))));
            let dk12 = (k2 - k1);
            let has3 = (
                pairp(rest2) &&
                (
                    (head(rest2) == ins) &&
                    (
                        pairp(tail(rest2)) &&
                        (
                            (head(head(tail(rest2))) == 12) &&
                            (
                                (head(tail(head(tail(rest2)))) == r) &&
                                (
                                    pairp(tail(tail(rest2))) &&
                                    (
                                        (head(head(tail(tail(rest2)))) == 3) &&
                                        (
                                            (nth(1, head(tail(tail(rest2)))) == 5) &&
                                            ((nth(3, head(tail(tail(rest2)))) == r) && (!(nth(2, head(tail(tail(rest2)))) == nth(3, ins))))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            );
            let k3 = (if al_truthy(&(has3)) { nth(2, head(tail(rest2))) } else { 0 });
            let dk23 = (k3 - k2);
            if (al_truthy(&(has3)) &&
                al_truthy(&(xa_be_x64_i32_fits(dk12))) &&
                al_truthy(&(xa_be_x64_i32_fits(dk23))) &&
                al_truthy(&(xa_be_x64_pp_flags_dead_p(tail(tail(tail(rest2))), 16)))) {
                xa_be_x64_pp_raw_loop(tail(tail(tail(rest2))), lt_m, align32_p, single_ret_p, cons(
                    head(tail(tail(rest2))),
                    cons(
                        vec![12, r, dk23],
                        cons(st2, cons(vec![12, r, dk12], cons(st1, cons(head(r1), cons(ins, acc)))))
                    )
                ))
            } else if (al_truthy(&(xa_be_x64_i32_fits(dk12))) && al_truthy(&(xa_be_x64_pp_flags_dead_p(rest2, 16)))) {
                xa_be_x64_pp_raw_loop(rest2, lt_m, align32_p, single_ret_p, cons(st2, cons(vec![12, r, dk12], cons(st1, cons(head(r1), cons(ins, acc))))))
            } else {
                xa_be_x64_pp_raw_loop(r1, lt_m, align32_p, single_ret_p, cons(ins, acc))
            }
        } else {
            let m = xa_be_x64_pp_try_r2(ins, r1, lt_m, single_ret_p);
            if (!m.is_none()) {
                xa_be_x64_pp_raw_loop(tail(m), lt_m, align32_p, single_ret_p, append(head(m), acc))
            } else {
                xa_be_x64_pp_raw_loop(r1, lt_m, align32_p, single_ret_p, cons(ins, acc))
            }
        }
    }
}

/// Post-liveness fold of `(34 d k)` (k in 1..3) + `(11 d imm)` / `(14 t d imm)` + optional `(2 tmp 5 off)` +
/// `(148 dst b idx 0 d2)` into one scaled `lea-sib` when `d` and flags are dead after. Also coalesces an identical
/// preceding stack reload `(2 d 5 off)` in `acc` with `(2 tmp 5 off)`. Returns `(list rev-out new-acc rest)`.
// local
fn xa_be_x64_pp_try_shl_lea(ins: Val, r1: Val, acc: Val, lt_m: Val) -> Val {
    let d = head(tail(ins));
    let k = nth(2, ins);
    if (r1.is_none() ||
        tail(r1).is_none() ||
        (!numberp(k)) ||
        (k < 1) ||
        (k > 3) ||
        (d == 4) ||
        (d == 5)) {
        None
    } else {
        let ins1 = head(r1);
        let op1 = head(ins1);
        if (!(((op1 == 11) && (head(tail(ins1)) == d)) ||
            ((op1 == 14) && (nth(2, ins1) == d) && (!(head(tail(ins1)) == 4)) && (!(head(tail(ins1)) == 5))))) {
            None
        } else {
            let treg = head(tail(ins1));
            let imm = (if (op1 == 11) { nth(2, ins1) } else { nth(3, ins1) });
            let m1 = head(tail(r1));
            let skip_ld = (
                (head(m1) == 2) &&
                (
                    (nth(2, m1) == 5) &&
                    (
                        (!(head(tail(m1)) == d)) &&
                        ((!(head(tail(m1)) == treg)) && (pairp(tail(tail(r1))) && (head(head(tail(tail(r1)))) == 148)))
                    )
                )
            );
            let ins2 = (if al_truthy(&(skip_ld)) { head(tail(tail(r1))) } else { m1 });
            let r3 = (if al_truthy(&(skip_ld)) { tail(tail(tail(r1))) } else { tail(tail(r1)) });
            if (!((head(ins2) == 148) && (nth(4, ins2) == 0))) {
                None
            } else {
                let dst = nth(1, ins2);
                let b = nth(2, ins2);
                let i = nth(3, ins2);
                let sum_2 = (imm + nth(5, ins2));
                let other = (if ((i == treg) && (!(b == treg)) && (!(b == d))) { b } else { (if ((b == treg) && (!(i == treg)) && (!(i == d))) { i } else { -1 }) });
                let same_slot = if al_truthy(&(skip_ld)) {
                    (
                        pairp(acc) &&
                        (
                            (head(head(acc)) == 2) &&
                            (
                                (head(tail(head(acc))) == d) &&
                                (
                                    (nth(2, head(acc)) == 5) &&
                                    ((nth(3, head(acc)) == nth(3, m1)) && ((!(head(tail(m1)) == 4)) && (!(head(tail(m1)) == 5))))
                                )
                            )
                        )
                    )
                } else {
                    None
                };
                if ((other >= 0) &&
                    al_truthy(&(xa_be_x64_i32_fits(sum_2))) &&
                    (!((other == 5) && (sum_2 < 0))) &&
                    ((!al_truthy(&(skip_ld))) || ((!(head(tail(m1)) == other)) && (!(head(tail(m1)) == dst)))) &&
                    ((dst == d) || al_truthy(&(xa_be_x64_pp_overwrites_soon_p(d, r3, lt_m, 8)))) &&
                    ((treg == d) ||
                        (dst == treg) ||
                        al_truthy(&(xa_be_x64_pp_overwrites_soon_p(treg, r3, lt_m, 8)))) &&
                    al_truthy(&(xa_be_x64_pp_flags_dead_p(r3, 16)))) {
                    if al_truthy(&(same_slot)) {
                        vec![vec![vec![148, dst, other, head(tail(m1)), k, sum_2], m1], tail(acc), r3]
                    } else {
                        let nlea = vec![148, dst, other, d, k, sum_2];
                        vec![(if al_truthy(&(skip_ld)) { vec![nlea, m1] } else { vec![nlea] }), acc, r3]
                    }
                } else {
                    None
                }
            }
        }
    }
}

/// Emit 4-lane scalar fold of already-prepped 256-bit `pipe-y` via `hi-y`/`t-y`/`k-out`, prepended onto reversed `acc`.
pub fn xa_be_x64_lf_emit_fold4(pipe_y: Val, hi_y: Val, t_y: Val, k_out: Val, fold: Val, acc: Val) -> Val {
    let a1 = xa_rev_prepend(fold, cons(vec![260, k_out, pipe_y], cons(vec![258, hi_y, pipe_y, 1], acc)));
    let a2 = xa_rev_prepend(fold, cons(vec![260, k_out, t_y], cons(vec![255, t_y, pipe_y, 238], a1)));
    let a3 = xa_rev_prepend(fold, cons(vec![260, k_out, hi_y], a2));
    xa_rev_prepend(fold, cons(vec![260, k_out, t_y], cons(vec![255, t_y, hi_y, 238], a3)))
}

/// Build 4 forward scalar lane lists loading `[base + u-idx + disp + 32 + 8*j]` followed by `lane0`.
// local
fn xa_be_x64_lf_sc_lanes(dst: Val, base: Val, u_idx: Val, disp: Val, lane0: Val, j: i64, acc: Val) -> Val {
    if (j < 0) {
        acc
    } else {
        xa_be_x64_lf_sc_lanes(dst, base, u_idx, disp, lane0, al_wrap((j - 1)), cons(cons(vec![187, dst, base, u_idx, (disp + al_wrap((32 + al_wrap((8 * j)))))], lane0), acc))
    }
}

/// True when scalar fold instruction list `xs` contains an integer multiply (`op 37` or `op 77`).
pub fn xa_be_x64_lf_has_mul_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if ((head(head(xs)) == 37) || (head(head(xs)) == 77)) {
        true
    } else {
        xa_be_x64_lf_has_mul_p(tail(xs))
    }
}

/// Build 4 forward lane extract+fold lists for prepped Mode-4 vector `py` via `hi`/`ty`/`k-out`.
// local
fn xa_be_x64_lf_fold_lanes(py: Val, hi: Val, ty: Val, k_out: Val, fold: Val) -> Val {
    vec![
        cons(vec![258, hi, py, 1], cons(vec![260, k_out, py], fold)),
        cons(vec![255, ty, py, 238], cons(vec![260, k_out, ty], fold)),
        cons(vec![260, k_out, hi], fold),
        cons(vec![255, ty, hi, 238], cons(vec![260, k_out, ty], fold))
    ]
}

/// Emit one pure-AVX2 Mode-4 pipeline step: load `[base+u-idx+ndisp]` and interleave `prep-fwd` (writing disjoint `pdst`)
/// with folding `psrc`.
// local
fn xa_be_x64_lf_pipe_step(base: Val, u_idx: Val, ndisp: Val, prep_fwd: Val, psrc: Val, hi: Val, ty: Val, k_out: Val, fold: Val, acc: Val) -> Val {
    xa_be_x64_avx_interleave(
        xa_be_x64_lf_fold_lanes(psrc, hi, ty, k_out, fold),
        prep_fwd,
        4,
        cons(vec![210, 0, base, u_idx, ndisp, 0, 3], acc)
    )
}

/// Build Hybrid Mode 4 (64 B/iter: 1-stage software-pipelined 4-lane AVX2 + 4 interleaved scalar lanes), or nil.
pub fn xa_be_x64_lf_build_hyb64(lh: Val, lf: Val, u_idx: Val, lim2: Val, pins: Val, n2: Val, tdag: Val, u1: Val, orig_rev: Val, cmod: Val) -> Val {
    let kind = nth(0, lf);
    let cnt = nth(1, lf);
    let lim = nth(2, lf);
    let idx_r = nth(3, lf);
    let step = nth(4, lf);
    let base = nth(5, lf);
    let disp = nth(6, lf);
    let inv_consts = nth(8, lf);
    let k_out = nth(9, lf);
    let k_tid = nth(10, lf);
    let fold = nth(11, lf);
    let dst = nth(15, lf);
    let lane0 = nth(16, lf);
    let pipe_y = n2;
    let hi_y = al_wrap((n2 + 1));
    let t_y = al_wrap((n2 + 2));
    let fys = tail(xa_be_x64_avx_free_list(al_wrap((n2 + 3)), None));
    let loc0 = i64_vec_set(vec![-1; (tdag.len()) as usize], 0, 0);
    let dr = xa_be_x64_avx_emit_v256_loop(
        1,
        tdag.len(),
        tdag,
        None,
        u1,
        vec![0; (1) as usize],
        loc0,
        pins,
        None,
        None,
        fys,
        None
    );
    if dr.is_none() {
        None
    } else {
        let prep_rev = xa_be_x64_avx_retarget_y(nth(4, dr), al_vec_ref(nth(0, dr), k_tid), pipe_y);
        let al = xa_be_x64_avx_alloc_lbls(3, cmod, None);
        let ls = head(al);
        let cm1 = tail(al);
        let l_vec = nth(0, ls);
        let l_sc = nth(1, ls);
        let l_done = nth(2, ls);
        let p0 = cons(
            vec![5, "ge", l_sc],
            cons(
                (if al_eq(kind, sym("jl-r")) { vec![22, cnt, lim] } else { vec![10, cnt, lim] }),
                vec![vec![0, lh]]
            )
        );
        let p1 = if al_eq(kind, sym("jl-r")) {
            cons(vec![5, "o", l_sc], cons(vec![11, u_idx, step], cons(vec![1, u_idx, lim], p0)))
        } else {
            p0
        };
        let p2 = cons(
            vec![5, "l", l_sc],
            cons(
                vec![10, u_idx, al_wrap((4 * step))],
                cons(
                    vec![5, "o", l_sc],
                    cons(
                        vec![24, u_idx, cnt],
                        cons((if al_eq(kind, sym("jl-r")) { vec![1, u_idx, lim] } else { vec![4, u_idx, lim] }), p1)
                    )
                )
            )
        );
        let p2b = if al_eq(kind, sym("jl-r")) {
            cons(vec![5, "o", l_sc], cons(vec![12, lim2, al_wrap((2 * step))], cons(vec![1, lim2, lim], p2)))
        } else {
            p2
        };
        let p3 = cons(
            vec![5, "e", l_sc],
            cons(vec![28, u_idx, u_idx], cons(vec![16, u_idx, "rt_has_avx2_fma"], p2b))
        );
        let p4 = xa_be_x64_avx_emit_v256_masks(
            pins,
            xa_be_x64_avx_emit_consts(inv_consts, 0, pins[0], pins[1], u_idx, p3)
        );
        let p5 = if (step == 256) {
            cons(vec![36, u_idx, 3], cons(vec![1, u_idx, cnt], p4))
        } else {
            cons(vec![1, u_idx, cnt], p4)
        };
        let p6 = xa_append_fast(prep_rev, cons(vec![210, 0, base, u_idx, disp, 0, 3], p5));
        let b0 = cons(vec![210, 0, base, u_idx, (disp + 64), 0, 3], cons(vec![0, l_vec], cons(vec![191], p6)));
        let b1 = xa_be_x64_lf_emit_fold4(pipe_y, hi_y, t_y, k_out, fold, b0);
        let b2 = xa_be_x64_avx_interleave(
            xa_be_x64_lf_sc_lanes(dst, base, u_idx, disp, lane0, 3, None),
            reverse(prep_rev),
            4,
            b1
        );
        let b3 = cons(
            vec![5, "l", l_vec],
            cons(
                if al_eq(kind, sym("jl-r")) {
                    vec![22, cnt, lim2]
                } else {
                    vec![10, cnt, (lim - al_wrap((2 * step)))]
                },
                cons(vec![11, cnt, al_wrap((2 * step))], cons(vec![11, u_idx, 64], b2))
            )
        );
        let e0 = xa_be_x64_lf_emit_fold4(pipe_y, hi_y, t_y, k_out, fold, b3);
        let e1 = cons(vec![11, cnt, step], cons(vec![105], e0));
        let e2 = (if (idx_r >= 0) { cons(vec![36, idx_r, 3], cons(vec![1, idx_r, cnt], e1)) } else { e1 });
        let e3 = cons(
            vec![5, "ge", l_done],
            cons((if al_eq(kind, sym("jl-r")) { vec![22, cnt, lim] } else { vec![10, cnt, lim] }), e2)
        );
        let sc = cons(
            vec![0, l_sc],
            xa_append_fast(xa_be_x64_avx_retarget_sc(orig_rev, l_sc), vec![vec![0, l_done]])
        );
        cons(xa_rev_prepend(e3, sc), cm1)
    }
}

/// Build pure-AVX2 1-stage ping-pong 64 B/iter Mode-4 loop (`pa`/`pb` disjoint ping-pong, zero extra scalar multiplies), or nil.
pub fn xa_be_x64_lf_build_pipe64(lh: Val, lf: Val, u_idx: Val, pins: Val, n2: Val, tdag: Val, u1: Val, orig_rev: Val, cmod: Val) -> Val {
    let kind = nth(0, lf);
    let cnt = nth(1, lf);
    let lim = nth(2, lf);
    let idx_r = nth(3, lf);
    let step = nth(4, lf);
    let base = nth(5, lf);
    let disp = nth(6, lf);
    let inv_consts = nth(8, lf);
    let k_out = nth(9, lf);
    let k_tid = nth(10, lf);
    let fold = nth(11, lf);
    let pa = n2;
    let pb = al_wrap((n2 + 1));
    let hi = al_wrap((n2 + 2));
    let ty = al_wrap((n2 + 3));
    let fys = tail(xa_be_x64_avx_free_list(al_wrap((n2 + 4)), None));
    let loc0 = i64_vec_set(vec![-1; (tdag.len()) as usize], 0, 0);
    let dr = xa_be_x64_avx_emit_v256_loop(
        1,
        tdag.len(),
        tdag,
        None,
        u1,
        vec![0; (1) as usize],
        loc0,
        pins,
        None,
        None,
        fys,
        None
    );
    if dr.is_none() {
        None
    } else {
        let res_y = al_vec_ref(nth(0, dr), k_tid);
        let pa_rev = xa_be_x64_avx_retarget_y(nth(4, dr), res_y, pa);
        let pb_rev = xa_be_x64_avx_retarget_y(nth(4, dr), res_y, pb);
        let pa_fwd = reverse(pa_rev);
        let pb_fwd = reverse(pb_rev);
        let al = xa_be_x64_avx_alloc_lbls(3, cmod, None);
        let ls = head(al);
        let cm1 = tail(al);
        let l_vec = nth(0, ls);
        let l_sc = nth(1, ls);
        let l_done = nth(2, ls);
        let p0 = cons(
            vec![5, "ge", l_sc],
            cons(
                (if al_eq(kind, sym("jl-r")) { vec![22, cnt, lim] } else { vec![10, cnt, lim] }),
                vec![vec![0, lh]]
            )
        );
        let p1 = if al_eq(kind, sym("jl-r")) {
            cons(vec![5, "o", l_sc], cons(vec![11, u_idx, al_wrap((2 * step))], cons(vec![1, u_idx, lim], p0)))
        } else {
            p0
        };
        let p2 = cons(
            vec![5, "l", l_sc],
            cons(
                vec![10, u_idx, al_wrap((6 * step))],
                cons(
                    vec![5, "o", l_sc],
                    cons(
                        vec![24, u_idx, cnt],
                        cons((if al_eq(kind, sym("jl-r")) { vec![1, u_idx, lim] } else { vec![4, u_idx, lim] }), p1)
                    )
                )
            )
        );
        let p3 = cons(vec![5, "e", l_sc], cons(vec![28, u_idx, u_idx], cons(vec![16, u_idx, "rt_has_avx2_fma"], p2)));
        let p4 = xa_be_x64_avx_emit_v256_masks(
            pins,
            xa_be_x64_avx_emit_consts(inv_consts, 0, pins[0], pins[1], u_idx, p3)
        );
        let p5 = cons(
            vec![11, cnt, al_wrap((2 * step))],
            if (step == 256) {
                cons(vec![36, u_idx, 3], cons(vec![1, u_idx, cnt], p4))
            } else {
                cons(vec![1, u_idx, cnt], p4)
            }
        );
        let p6 = xa_append_fast(pa_rev, cons(vec![210, 0, base, u_idx, disp, 0, 3], p5));
        let b0 = cons(vec![0, l_vec], cons(vec![191], p6));
        let b1 = xa_be_x64_lf_pipe_step(base, u_idx, (disp + 32), pb_fwd, pa, hi, ty, k_out, fold, b0);
        let b2 = xa_be_x64_lf_pipe_step(base, u_idx, (disp + 64), pa_fwd, pb, hi, ty, k_out, fold, b1);
        let b3 = cons(
            vec![5, "l", l_vec],
            cons(
                (if al_eq(kind, sym("jl-r")) { vec![22, cnt, lim] } else { vec![10, cnt, lim] }),
                cons(vec![11, cnt, al_wrap((2 * step))], cons(vec![11, u_idx, 64], b2))
            )
        );
        let e0 = xa_be_x64_lf_emit_fold4(pa, hi, ty, k_out, fold, b3);
        let e1 = cons(vec![12, cnt, step], cons(vec![105], e0));
        let e2 = (if (idx_r >= 0) { cons(vec![36, idx_r, 3], cons(vec![1, idx_r, cnt], e1)) } else { e1 });
        let e3 = cons(
            vec![5, "ge", l_done],
            cons((if al_eq(kind, sym("jl-r")) { vec![22, cnt, lim] } else { vec![10, cnt, lim] }), e2)
        );
        let sc = cons(
            vec![0, l_sc],
            xa_append_fast(xa_be_x64_avx_retarget_sc(orig_rev, l_sc), vec![vec![0, l_done]])
        );
        cons(xa_rev_prepend(e3, sc), cm1)
    }
}

