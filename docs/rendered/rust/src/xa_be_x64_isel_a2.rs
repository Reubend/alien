// [Alien pure view (rust) | 76 fns, 0 structs | 0 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Lower indexed `l.loadx` without forced zero-extension via `xa-be-x64-emit-loadx-ex`.
pub fn xa_be_x64_emit_loadx(dst_xloc: Val, args: Val, dty: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    xa_be_x64_emit_loadx_ex(dst_xloc, args, dty, None, loc_map, vmap, fr, data_map, st)
}

/// Lower indexed l.storex using direct x86-64 SIB stores (scales 1/4/8) when legal, else clean address calc.
pub fn xa_be_x64_emit_storex(args: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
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
    let v_var_p = al_eq(xa_air_v_op_tag(op_val), sym("var"));
    let v_xloc = if al_truthy(&(v_var_p)) {
        xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr)
    } else {
        None
    };
    let vg = (if al_truthy(&(v_var_p)) { xa_be_x64_op_gpr_id(v_xloc) } else { -1 });
    let bg = if al_eq(xa_air_v_op_tag(op_base), sym("var")) {
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr))
    } else {
        -1
    };
    let ig = if al_eq(xa_air_v_op_tag(op_idx), sym("var")) {
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_idx), loc_map, vmap, fr))
    } else {
        -1
    };
    let sc_val = xa_be_x64_imm_scale(op_sc);
    let disp_val = xa_be_x64_sib_disp_val(op_disp);
    let sib_both = xa_be_x64_sib_regs_ok_p(bg, ig);
    let sib_load_idx = (
        (!al_truthy(&(sib_both))) &&
        ((bg >= 0) && ((!(bg == 11)) && ((ig < 0) && ((vg >= 0) && (!(vg == 11))))))
    );
    let sib_load_base = (
        (!al_truthy(&(sib_both))) &&
        (
            (bg < 0) &&
            ((ig >= 0) && ((!(ig == 11)) && ((!((ig & 7) == 4)) && ((vg >= 0) && (!(vg == 11))))))
        )
    );
    let sib_ok = if (!disp_val.is_none()) {
        if al_truthy(&(sib_both)) {
            sib_both
        } else {
            (if al_truthy(&(sib_load_idx)) { sib_load_idx } else { sib_load_base })
        }
    } else {
        None
    };
    let sib_op = (if (al_truthy(&(sib_ok)) && (sc_val == 8) && ((mty == "i64") || (mty == "val") || (mty == "ptr"))) { 45 } else { (if (al_truthy(&(sib_ok)) && (sc_val == 1) && al_truthy(&(xa_be_x64_w64_p(mty)))) { 188 } else { (if (al_truthy(&(sib_ok)) && (sc_val == 4) && (mty == "i32")) { 43 } else { (if (al_truthy(&(sib_ok)) && (sc_val == 1) && (mty == "i32")) { 248 } else { (if (al_truthy(&(sib_ok)) && (sc_val == 1) && (mty == "i8")) { 41 } else { 0 }) }) }) }) });
    if (sib_op > 0) {
        if al_truthy(&(sib_load_idx)) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op_idx, 11, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_x64_emit(
                (if (disp_val == 0) { vec![sib_op, bg, 11, vg] } else { vec![sib_op, bg, 11, vg, disp_val] }),
                __th_2
            )
        } else if al_truthy(&(sib_load_base)) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op_base, 11, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_x64_emit(
                (if (disp_val == 0) { vec![sib_op, 11, ig, vg] } else { vec![sib_op, 11, ig, vg, disp_val] }),
                __th_2
            )
        } else if (vg >= 0) {
            xa_be_x64_emit(
                (if (disp_val == 0) { vec![sib_op, bg, ig, vg] } else { vec![sib_op, bg, ig, vg, disp_val] }),
                st
            )
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op_val, 11, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_x64_emit(
                (if (disp_val == 0) { vec![sib_op, bg, ig, 11] } else { vec![sib_op, bg, ig, 11, disp_val] }),
                __th_2
            )
        }
    } else if (((mty == "f64") || (mty == "f32")) &&
        al_truthy(&(v_var_p)) &&
        (vg < 0) &&
        al_truthy(&(sib_both)) &&
        (!disp_val.is_none()) &&
        al_truthy(&(xa_be_x64_lea_scale_p(sc_val)))) {
        xa_be_x64_store_to_mem(
            mty,
            11,
            disp_val,
            op_val,
            None,
            loc_map,
            vmap,
            fr,
            data_map,
            xa_be_x64_emit_lea_scaled(bg, ig, sc_val, st)
        )
    } else if (((mty == "f64") || (mty == "f32")) && al_truthy(&(v_var_p)) && (vg < 0)) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit_idx_addr_clean(
            11,
            op_base,
            op_idx,
            op_sc,
            op_disp,
            loc_map,
            vmap,
            fr,
            data_map,
            __th_1
        );
        xa_be_x64_store_to_mem(mty, 11, 0, op_val, None, loc_map, vmap, fr, data_map, __th_2)
    } else if ((vg >= 0) &&
        (!(vg == 11)) &&
        al_truthy(&(sib_both)) &&
        (!disp_val.is_none()) &&
        al_truthy(&(xa_be_x64_lea_scale_p(sc_val))) &&
        ((mty == "i64") || (mty == "val") || (mty == "ptr") || (mty == "i32") || (mty == "i16"))) {
        xa_be_x64_store_to_mem(
            mty,
            11,
            disp_val,
            op_val,
            None,
            loc_map,
            vmap,
            fr,
            data_map,
            xa_be_x64_emit_lea_scaled(bg, ig, sc_val, st)
        )
    } else {
        let areg = xa_be_x64_pick_gpr_temp((if (vg >= 0) { vec![vg] } else { None }));
        let tmp0 = xa_be_x64_fr_tmp0(fr);
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![3, 5, tmp0, areg], __th_1);
        let __th_3 = xa_be_x64_emit_idx_addr_clean(
            areg,
            op_base,
            op_idx,
            op_sc,
            op_disp,
            loc_map,
            vmap,
            fr,
            data_map,
            __th_2
        );
        let __th_4 = xa_be_x64_store_to_mem(mty, areg, 0, op_val, None, loc_map, vmap, fr, data_map, __th_3);
        xa_be_x64_emit(vec![2, areg, 5, tmp0], __th_4)
    }
}

/// Lower l.store.wb: store the value, fast-skip fixnums/nil and nursery-only writes with no
/// active arena, and call rt_rem_slot only for old-gen or arena-active heap pointer writes.
pub fn xa_be_x64_emit_store_wb(args: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
    let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
    let op_base = nth(0, rem);
    let op_off = nth(1, rem);
    let op_val = nth(2, rem);
    let v_var_p = al_eq(xa_air_v_op_tag(op_val), sym("var"));
    let vg = if al_truthy(&(v_var_p)) {
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr))
    } else {
        -1
    };
    let tmp0 = xa_be_x64_fr_tmp0(fr);
    let lskip_r = xa_be_x64_new_lbl(".Lwbs_", st);
    let lskip = head(lskip_r);
    let lcall_r = xa_be_x64_new_lbl(".Lwbc_", tail(lskip_r));
    let lcall = head(lcall_r);
    let st0 = tail(lcall_r);
    let st1 = if (vg == 7) {
        {
            let __th_1 = st0;
            let __th_2 = xa_be_x64_emit(vec![3, 5, tmp0, 7], __th_1);
            let __th_3 = xa_be_x64_emit_addr_add(7, op_base, op_off, loc_map, vmap, fr, data_map, __th_2);
            xa_be_x64_emit(vec![2, 6, 5, tmp0], __th_3)
        }
    } else {
        {
            let __th_1 = st0;
            let __th_2 = xa_be_x64_emit_addr_add(7, op_base, op_off, loc_map, vmap, fr, data_map, __th_1);
            xa_be_x64_load_op_gpr(op_val, 6, loc_map, vmap, fr, None, data_map, __th_2)
        }
    };
    let __th_1 = st1;
    let __th_2 = xa_be_x64_emit(vec![3, 7, 0, 6], __th_1);
    let __th_3 = xa_be_x64_emit(vec![1, 0, 6], __th_2);
    let __th_4 = xa_be_x64_emit(vec![31, 0, 7], __th_3);
    let __th_5 = xa_be_x64_emit(vec![5, "e", lskip], __th_4);
    let __th_6 = xa_be_x64_emit(vec![10, 0, 7], __th_5);
    let __th_7 = xa_be_x64_emit(vec![5, "e", lskip], __th_6);
    let __th_8 = xa_be_x64_emit(vec![70, 10, 16], __th_7);
    let __th_9 = xa_be_x64_emit(vec![1, 11, 7], __th_8);
    let __th_10 = xa_be_x64_emit(vec![24, 11, 10], __th_9);
    let __th_11 = xa_be_x64_emit(vec![70, 10, 32], __th_10);
    let __th_12 = xa_be_x64_emit(vec![22, 11, 10], __th_11);
    let __th_13 = xa_be_x64_emit(vec![5, "ae", lcall], __th_12);
    let __th_14 = xa_be_x64_emit(vec![70, 10, 65496], __th_13);
    let __th_15 = xa_be_x64_emit(vec![28, 10, 10], __th_14);
    let __th_16 = xa_be_x64_emit(vec![5, "ne", lcall], __th_15);
    let __th_17 = xa_be_x64_emit(vec![0, lskip], __th_16);
    let __th_18 = xa_be_x64_emit_cold(vec![0, lcall], __th_17);
    let __th_19 = xa_be_x64_emit_cold(vec![9, "rt_rem_slot"], __th_18);
    xa_be_x64_emit_cold(vec![7, lskip], __th_19)
}

/// Indexes the RA cold-safepoint save plan by linear instruction position.
pub fn xa_be_x64_save_plan_map(plan: Val, m: Val) -> Val {
    if plan.is_none() {
        m
    } else {
        xa_be_x64_save_plan_map(tail(plan), map_put(m, head(head(plan)), tail(head(plan))))
    }
}

/// Save pairs `((reg save-loc rk) ...)` the RA planned for the cold safepoint at linear position `ipos`, or nil.
pub fn xa_be_x64_csp_saves(ctx: Val, ipos: Val) -> Val {
    if (ctx.len() > 11) {
        (al_at(ctx, 11)).get(ipos)
    } else {
        None
    }
}

/// Highest raw save slot index in the pairs of one save-plan position, at least `mx`.
pub fn xa_be_x64_pairs_max_raw(pairs: Val, mx: Val) -> Val {
    if pairs.is_none() {
        mx
    } else if al_truthy(&(xa_air_ra_raw_slot_p(nth(1, head(pairs))))) {
        xa_be_x64_pairs_max_raw(tail(pairs), xa_be_x64_max2(mx, nth(1, nth(1, head(pairs)))))
    } else {
        xa_be_x64_pairs_max_raw(tail(pairs), mx)
    }
}

/// Highest raw save slot index of a cold-safepoint save plan, at least `mx` (the frame must lay those slots out).
pub fn xa_be_x64_plan_max_raw(plan: Val, mx: Val) -> Val {
    if plan.is_none() {
        mx
    } else {
        xa_be_x64_plan_max_raw(tail(plan), xa_be_x64_pairs_max_raw(tail(head(plan)), mx))
    }
}

/// Emit, on the cold path before the slow call's argument setup, the stores of every register a cold safepoint must
/// preserve into its save slot (GPRs by mov, FP values by movsd).
pub fn xa_be_x64_emit_csp_saves_cold(saves: Val, fr: Val, st: Val) -> Val {
    xa_be_x64_emit_csp_saves_in(true, saves, fr, st)
}

/// Emit, on the cold path right after the slow call, the reloads of the saved registers; each GC save slot is then
/// reset to nil so no stale root outlives the call.
pub fn xa_be_x64_emit_csp_restores_cold(saves: Val, fr: Val, st: Val) -> Val {
    xa_be_x64_emit_csp_restores_in(true, saves, fr, st)
}

/// Emit `ins` onto the out-of-line cold stream when `cold-p`, else inline.
pub fn xa_be_x64_emit_in(cold_p: Val, ins: Val, st: Val) -> Val {
    if al_truthy(&(cold_p)) {
        xa_be_x64_emit_cold(ins, st)
    } else {
        xa_be_x64_emit(ins, st)
    }
}

/// Emit the save-slot stores of a cold safepoint's live caller-saved registers (GPRs by mov, FP values by movsd), on
/// the cold stream when `cold-p` (an `l.alloc` slow path) or inline (a call that is itself in a cold block).
pub fn xa_be_x64_emit_csp_saves_in(cold_p: Val, saves: Val, fr: Val, st: Val) -> Val {
    if saves.is_none() {
        st
    } else {
        let sv = head(saves);
        let rx = xa_be_x64_resolve_loc(nth(0, sv), fr);
        let sx = xa_be_x64_resolve_loc(nth(1, sv), fr);
        xa_be_x64_emit_csp_saves_in(cold_p, tail(saves), fr, xa_be_x64_emit_in(cold_p, if al_eq(head(rx), sym("xmm")) {
            vec![96, 5, tail(sx), tail(rx)]
        } else {
            vec![3, 5, tail(sx), tail(rx)]
        }, st))
    }
}

/// Emit the reloads of a cold safepoint's saved registers after its call, resetting each GC save slot to nil so no
/// stale root outlives the call; cold stream or inline as in `xa-be-x64-emit-csp-saves-in`.
pub fn xa_be_x64_emit_csp_restores_in(cold_p: Val, saves: Val, fr: Val, st: Val) -> Val {
    if saves.is_none() {
        st
    } else {
        let sv = head(saves);
        let rx = xa_be_x64_resolve_loc(nth(0, sv), fr);
        let sx = xa_be_x64_resolve_loc(nth(1, sv), fr);
        let st1 = xa_be_x64_emit_in(cold_p, if al_eq(head(rx), sym("xmm")) {
            vec![95, tail(rx), 5, tail(sx)]
        } else {
            vec![2, tail(rx), 5, tail(sx)]
        }, st);
        xa_be_x64_emit_csp_restores_in(cold_p, tail(saves), fr, if al_truthy(&(xa_air_ra_gc_slot_p(nth(1, sv)))) {
            xa_be_x64_emit_in(cold_p, vec![142, 5, tail(sx), 7], st1)
        } else {
            st1
        })
    }
}

/// Lower a `c` op (`call*`). A call in a cold block is a cold safepoint: the caller-saved registers live across it
/// (the RA save plan at `ipos`) are stored before its argument setup and reloaded after its results are received.
pub fn xa_be_x64_lower_inst_op_c(ins: Val, ipos: Val, air_fn: Val, ctx: Val, st: Val, opstr: Val, c0: Val, c2: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, has_d0: Val, d0: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    let saves = xa_be_x64_csp_saves(ctx, ipos);
    let st0 = xa_be_x64_emit_csp_saves_in(None, saves, fr, st);
    xa_be_x64_emit_csp_restores_in(None, saves, fr, if (((opstr == "call") || (opstr == "call.u")) && (!xa_air_int_abi_attr(ins).is_none())) {
        xa_be_x64_lower_abi_call(ins, ctx, st0, args, dsts, data_map, loc_map, vmap, fr, valtbl)
    } else {
        xa_be_x64_lower_call_op(ins, ctx, st0, opstr, args, dsts, data_map, loc_map, vmap, fr, valtbl)
    })
}

/// True when `nm` is one of the x86-64 software vector-scratch helpers returning its caller-supplied frame pointer in rax.
// local
fn xa_be_x64_fpx_vec_scratch_rt_p(nm: Val) -> Val {
    (
        (nm == "rt_fma_soft_v2f64") ||
        ((nm == "rt_fma_soft_v4f32") || ((nm == "rt_f16_narrow_v") || (nm == "rt_f16_widen_v")))
    )
}

/// Emit a direct vector load of width `tb <= 16` from `[r11 + 0]` into `d-xloc` (XMM reg or SIMD spill slot).
// local
fn xa_be_x64_fpx_emit_vload_r11(d_xloc: Val, tb: Val, fr: Val, st: Val) -> Val {
    let dx = xa_be_x64_op_xmm_id(d_xloc);
    let tx = (if (dx >= 0) { dx } else { xa_be_x64_pick_xmm_temp(fr, None) });
    let tmp0 = xa_be_x64_fr_tmp0(fr);
    let s0 = (if (dx < 0) { xa_be_x64_emit_xmm_tmp_save_op(fr, 98, tmp0, tx, st) } else { st });
    let s1 = {
        let __th_1 = s0;
        let __th_2 = xa_be_x64_emit(
            (if (tb <= 4) { vec![114, tx, 11, 0] } else { (if (tb <= 8) { vec![95, tx, 11, 0] } else { vec![97, tx, 11, 0] }) }),
            __th_1
        );
        xa_be_x64_store_xmm(d_xloc, tx, fr, __th_2)
    };
    if (dx < 0) {
        xa_be_x64_emit_xmm_tmp_rest_op(fr, 97, tx, tmp0, s1)
    } else {
        s1
    }
}

/// Scan 1..3 consecutive `(v.store (imm-type sty) (var p-nm) (imm-i off) arg)` instructions starting at `k`,
/// returning `(cons next-idx (reverse entries))` where each entry is `(list sty off arg)`, or nil.
// local
fn xa_be_x64_fpx_scan_vstores(insts: Val, k: Val, n: Val, p_nm: Val, eff_off: Val, acc: Val) -> Val {
    if ((k >= n) || (xa_list_len(acc) >= 3)) {
        if pairp(acc) {
            cons(k, reverse(acc))
        } else {
            None
        }
    } else {
        let ins = xa_air_v_inst_at(insts, k);
        let as_ = xa_air_inst_args(ins);
        if ((xa_air_inst_op(ins).to_string() == "v.store") &&
            (xa_list_len(as_) == 4) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == p_nm) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            al_truthy(&(xa_be_x64_i32_fits(al_wrap((eff_off + xa_air_v_op_arg1(nth(2, as_)))))))) {
            xa_be_x64_fpx_scan_vstores(insts, al_wrap((k + 1)), n, p_nm, eff_off, cons(vec![xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(2, as_)), nth(3, as_)], acc))
        } else if pairp(acc) {
            cons(k, reverse(acc))
        } else {
            None
        }
    }
}

/// Emit direct `[rbp + eff-off + off]` vector stores for `entries` from `xa-be-x64-fpx-scan-vstores` without materializing `p`.
// local
fn xa_be_x64_fpx_emit_vstores(entries: Val, eff_off: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if entries.is_none() {
        st
    } else {
        let e = head(entries);
        let tb = nth(3, xa_be_x64_vec_info(nth(0, e)));
        let disp = al_wrap((eff_off + nth(1, e)));
        let arg = nth(2, e);
        let sop = (if (tb <= 4) { 115 } else { (if (tb <= 8) { 96 } else { 98 }) });
        let sx = if al_eq(xa_air_v_op_tag(arg), sym("var")) {
            xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(arg), loc_map, vmap, fr))
        } else {
            -1
        };
        let st1 = if (sx >= 0) {
            xa_be_x64_emit(vec![sop, 5, disp, sx], st)
        } else {
            {
                let tx = xa_be_x64_pick_xmm_temp(fr, None);
                let tmp0 = xa_be_x64_fr_tmp0(fr);
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit_xmm_tmp_save_op(fr, 98, tmp0, tx, __th_1);
                let __th_3 = xa_be_x64_load_op_xmm(arg, tx, loc_map, vmap, fr, data_map, __th_2);
                let __th_4 = xa_be_x64_emit(vec![sop, 5, disp, tx], __th_3);
                xa_be_x64_emit_xmm_tmp_rest_op(fr, 97, tx, tmp0, __th_4)
            }
        };
        xa_be_x64_fpx_emit_vstores(tail(entries), eff_off, loc_map, vmap, fr, data_map, st1)
    }
}

/// Fuse the whole `xa-be-x64-fpx-scratch` sequence (`l.alloca -> 1..3 v.store -> l.ptr.to.i64 -> call.rt -> l.i64.to.ptr -> v.load`)
/// directly against `[rbp + eff-off]` and scratch `r11`, so no frame-derived address is ever spilled under GPR pressure.
pub fn xa_be_x64_try_fpx_alloca_call(insts: Val, i: Val, n: Val, bstart: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    if (al_wrap((i + 5)) >= n) {
        None
    } else {
        let fr = al_at(ctx, 4);
        let uses = al_at(ctx, 8);
        let ins0 = xa_air_v_inst_at(insts, i);
        let d0 = xa_air_inst_dsts(ins0);
        let p_nm = (if (pairp(d0) && tail(d0).is_none()) { xa_air_v_dst_name(head(d0)) } else { None });
        let aoff = (if p_nm.is_none() { None } else { xa_be_x64_fr_alloca_map(fr).get(p_nm.to_string()) });
        let eff_off = (if aoff.is_none() { None } else { (xa_be_x64_fr_alloca_base(fr) + aoff) });
        if (!((!eff_off.is_none()) && al_truthy(&(xa_be_x64_i32_fits(eff_off))))) {
            None
        } else {
            let vs = xa_be_x64_fpx_scan_vstores(insts, al_wrap((i + 1)), n, p_nm, eff_off, None);
            if (vs.is_none() ||
                (al_wrap((head(vs) + 3)) >= n) ||
                (!(xa_be_x64_use_cnt(uses, p_nm) == al_wrap((1 + xa_list_len(tail(vs))))))) {
                None
            } else {
                let pi = head(vs);
                let ci = al_wrap((pi + 1));
                let i2i = xa_air_v_inst_at(insts, pi);
                let d1 = xa_air_inst_dsts(i2i);
                let a1 = xa_air_inst_args(i2i);
                let ic = xa_air_v_inst_at(insts, ci);
                let ip = xa_air_v_inst_at(insts, al_wrap((ci + 1)));
                let il = xa_air_v_inst_at(insts, al_wrap((ci + 2)));
                let ac = xa_air_inst_args(ic);
                let dc = xa_air_inst_dsts(ic);
                let ap = xa_air_inst_args(ip);
                let dp = xa_air_inst_dsts(ip);
                let al = xa_air_inst_args(il);
                let dl = xa_air_inst_dsts(il);
                let rt_name = if ((xa_air_inst_op(ic).to_string() == "call.rt") && pairp(ac)) {
                    xa_air_v_callee_name(ac)
                } else {
                    None
                };
                let cargs = (if pairp(ac) { tail(ac) } else { None });
                if (!((xa_air_inst_op(i2i).to_string() == "l.ptr.to.i64") &&
                    pairp(d1) &&
                    tail(d1).is_none() &&
                    pairp(a1) &&
                    tail(a1).is_none() &&
                    al_eq(xa_air_v_op_tag(head(a1)), sym("var")) &&
                    (xa_air_v_op_arg1(head(a1)) == p_nm) &&
                    (xa_be_x64_use_cnt(uses, xa_air_v_dst_name(head(d1))) == 1) &&
                    al_truthy(&(xa_be_x64_fpx_vec_scratch_rt_p(rt_name))) &&
                    pairp(cargs) &&
                    (xa_list_len(cargs) <= 2) &&
                    al_eq(xa_air_v_op_tag(head(cargs)), sym("var")) &&
                    (xa_air_v_op_arg1(head(cargs)) == xa_air_v_dst_name(head(d1))) &&
                    pairp(dc) &&
                    tail(dc).is_none() &&
                    (xa_air_inst_op(ip).to_string() == "l.i64.to.ptr") &&
                    pairp(dp) &&
                    tail(dp).is_none() &&
                    pairp(ap) &&
                    tail(ap).is_none() &&
                    al_eq(xa_air_v_op_tag(head(ap)), sym("var")) &&
                    (xa_air_v_op_arg1(head(ap)) == xa_air_v_dst_name(head(dc))) &&
                    (xa_air_inst_op(il).to_string() == "v.load") &&
                    pairp(dl) &&
                    tail(dl).is_none() &&
                    (xa_list_len(al) == 3) &&
                    al_eq(xa_air_v_op_tag(nth(1, al)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(1, al)) == xa_air_v_dst_name(head(dp))) &&
                    al_eq(xa_air_v_op_tag(nth(2, al)), sym("imm-i")) &&
                    (xa_air_v_op_arg1(nth(2, al)) == 0) &&
                    (xa_be_x64_use_cnt(uses, xa_air_v_dst_name(head(dc))) == 1) &&
                    (xa_be_x64_use_cnt(uses, xa_air_v_dst_name(head(dp))) == 1))) {
                    None
                } else {
                    let dl_ty = xa_air_v_dst_type(head(dl));
                    let tb = nth(3, xa_be_x64_vec_info(dl_ty));
                    if (tb > 16) {
                        None
                    } else {
                        let data_map = al_at(ctx, 1);
                        let loc_map = al_at(ctx, 2);
                        let vmap = al_at(ctx, 3);
                        let ipos = al_wrap((bstart + al_wrap((2 * al_wrap((ci + 1))))));
                        let saves = xa_be_x64_csp_saves(ctx, ipos);
                        let dl_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(head(dl)), loc_map, vmap, fr);
                        let st1 = {
                            let __th_1 = st;
                            let __th_2 = xa_be_x64_fpx_emit_vstores(tail(vs), eff_off, loc_map, vmap, fr, data_map, __th_1);
                            xa_be_x64_emit_csp_saves_in(None, saves, fr, __th_2)
                        };
                        let st2 = if pairp(tail(cargs)) {
                            xa_be_x64_load_op_gpr(nth(1, cargs), 6, loc_map, vmap, fr, None, data_map, st1)
                        } else {
                            st1
                        };
                        let st3 = {
                            let __th_1 = st2;
                            let __th_2 = xa_be_x64_emit(vec![14, 7, 5, eff_off], __th_1);
                            let __th_3 = xa_be_x64_emit(vec![9, rt_name], __th_2);
                            let __th_4 = xa_be_x64_emit(vec![1, 11, 0], __th_3);
                            let __th_5 = xa_be_x64_emit_csp_restores_in(None, saves, fr, __th_4);
                            xa_be_x64_fpx_emit_vload_r11(dl_xloc, tb, fr, __th_5)
                        };
                        cons(al_wrap((al_wrap((ci + 3)) - i)), st3)
                    }
                }
            }
        }
    }
}

/// Fuse `call.rt <vec-scratch> -> q; l.i64.to.ptr q -> qp; v.load vty qp 0 -> dst` so the returned frame buffer address
/// stays in scratch `r11` across cold-safepoint restores instead of spilling a frame-derived address into a stack slot.
pub fn xa_be_x64_try_fpx_scratch_call(insts: Val, i: Val, n: Val, bstart: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    if (al_wrap((i + 2)) >= n) {
        None
    } else {
        let ins0 = xa_air_v_inst_at(insts, i);
        let ins1 = xa_air_v_inst_at(insts, al_wrap((i + 1)));
        let ins2 = xa_air_v_inst_at(insts, al_wrap((i + 2)));
        let a0 = xa_air_inst_args(ins0);
        let d0 = xa_air_inst_dsts(ins0);
        let a1 = xa_air_inst_args(ins1);
        let d1 = xa_air_inst_dsts(ins1);
        let a2 = xa_air_inst_args(ins2);
        let d2 = xa_air_inst_dsts(ins2);
        let rt_name = (if pairp(a0) { xa_air_v_callee_name(a0) } else { None });
        if (!(al_truthy(&(xa_be_x64_fpx_vec_scratch_rt_p(rt_name))) &&
            pairp(d0) &&
            tail(d0).is_none() &&
            (xa_air_inst_op(ins1).to_string() == "l.i64.to.ptr") &&
            pairp(d1) &&
            tail(d1).is_none() &&
            pairp(a1) &&
            tail(a1).is_none() &&
            al_eq(xa_air_v_op_tag(head(a1)), sym("var")) &&
            (xa_air_v_op_arg1(head(a1)) == xa_air_v_dst_name(head(d0))) &&
            (xa_air_inst_op(ins2).to_string() == "v.load") &&
            pairp(d2) &&
            tail(d2).is_none() &&
            (xa_list_len(a2) == 3) &&
            al_eq(xa_air_v_op_tag(nth(1, a2)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, a2)) == xa_air_v_dst_name(head(d1))) &&
            al_eq(xa_air_v_op_tag(nth(2, a2)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, a2)) == 0) &&
            (xa_be_x64_use_cnt(al_at(ctx, 8), xa_air_v_dst_name(head(d0))) == 1) &&
            (xa_be_x64_use_cnt(al_at(ctx, 8), xa_air_v_dst_name(head(d1))) == 1))) {
            None
        } else {
            let d2_ty = xa_air_v_dst_type(head(d2));
            let tb = nth(3, xa_be_x64_vec_info(d2_ty));
            if (tb > 16) {
                None
            } else {
                let data_map = al_at(ctx, 1);
                let loc_map = al_at(ctx, 2);
                let vmap = al_at(ctx, 3);
                let fr = al_at(ctx, 4);
                let valtbl = xa_air_fn_valtbl(air_fn);
                let ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))));
                let saves = xa_be_x64_csp_saves(ctx, ipos);
                let d2_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(head(d2)), loc_map, vmap, fr);
                let st1 = {
                    let __th_1 = st;
                    let __th_2 = xa_be_x64_emit_csp_saves_in(None, saves, fr, __th_1);
                    let __th_3 = xa_be_x64_emit_fixed_args_setup(tail(a0), None, valtbl, loc_map, vmap, fr, data_map, __th_2);
                    let __th_4 = xa_be_x64_emit(vec![9, rt_name], __th_3);
                    let __th_5 = xa_be_x64_emit(vec![1, 11, 0], __th_4);
                    let __th_6 = xa_be_x64_emit_csp_restores_in(None, saves, fr, __th_5);
                    xa_be_x64_fpx_emit_vload_r11(d2_xloc, tb, fr, __th_6)
                };
                cons(3, st1)
            }
        }
    }
}

/// Store a newly allocated object's 64-bit header word at `[r-dst + 0]`, using an immediate store when it fits in i32.
pub fn xa_be_x64_emit_alloc_hdr(r_dst: Val, hdr: Val, st: Val) -> Val {
    if al_truthy(&(xa_be_x64_i32_fits(hdr))) {
        xa_be_x64_emit(vec![142, r_dst, 0, hdr], st)
    } else {
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![4, 11, hdr], __th_1);
        xa_be_x64_emit(vec![3, r_dst, 0, 11], __th_2)
    }
}

/// Emit fast bump-pointer allocation (r12/r13) for constant 8B-aligned sizes, supporting
/// batched nursery checks (alloc-batch-total / alloc-batch-member) and cold rt_alloc fallback.
pub fn xa_be_x64_emit_alloc_const_fast(dst_xloc: Val, n: Val, ntot: Val, hdr: Val, batch_member_p: Val, saves: Val, fr: Val, st: Val) -> Val {
    let dg = xa_be_x64_op_gpr_id(dst_xloc);
    let r_dst = (if (dg >= 0) { dg } else { 0 });
    if al_truthy(&(batch_member_p)) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![1, r_dst, 12], __th_1);
        let __th_3 = xa_be_x64_emit(vec![11, 12, n], __th_2);
        let __th_4 = xa_be_x64_emit_alloc_hdr(r_dst, hdr, __th_3);
        xa_be_x64_store_gpr(dst_xloc, r_dst, __th_4)
    } else {
        let lslow_r = xa_be_x64_new_lbl(".Lalslow_", st);
        let lslow = head(lslow_r);
        let ldone_r = xa_be_x64_new_lbl(".Laldon_", tail(lslow_r));
        let ldone = head(ldone_r);
        let st0 = tail(ldone_r);
        let st1 = {
            let __th_1 = st0;
            let __th_2 = xa_be_x64_emit(vec![14, 11, 12, ntot], __th_1);
            let __th_3 = xa_be_x64_emit(vec![22, 11, 13], __th_2);
            let __th_4 = xa_be_x64_emit(vec![5, "a", lslow], __th_3);
            let __th_5 = xa_be_x64_emit(vec![1, r_dst, 12], __th_4);
            xa_be_x64_emit((if (ntot == n) { vec![1, 12, 11] } else { vec![11, 12, n] }), __th_5)
        };
        let st2 = {
            let __th_1 = st1;
            let __th_2 = xa_be_x64_emit_cold(vec![0, lslow], __th_1);
            let __th_3 = xa_be_x64_emit_csp_saves_cold(saves, fr, __th_2);
            let __th_4 = xa_be_x64_emit_cold(vec![4, 7, ntot], __th_3);
            let __th_5 = xa_be_x64_emit_cold(vec![9, "rt_alloc"], __th_4);
            xa_be_x64_emit_csp_restores_cold(saves, fr, __th_5)
        };
        let st3 = (if (ntot > n) { xa_be_x64_emit_cold(vec![14, 12, 0, n], st2) } else { st2 });
        let st4 = (if (r_dst == 0) { st3 } else { xa_be_x64_emit_cold(vec![1, r_dst, 0], st3) });
        let st5 = {
            let __th_1 = st4;
            let __th_2 = xa_be_x64_emit_cold(vec![7, ldone], __th_1);
            let __th_3 = xa_be_x64_emit(vec![0, ldone], __th_2);
            xa_be_x64_emit_alloc_hdr(r_dst, hdr, __th_3)
        };
        xa_be_x64_store_gpr(dst_xloc, r_dst, st5)
    }
}

/// Lower l.alloc and l.alloc.fill: fast const bump path or dynamic size validation/alignment,
/// cold rt_alloc slow path, fill loop, and conditional old-gen/arena write-barrier recording.
pub fn xa_be_x64_emit_alloc(dst_xloc: Val, args: Val, attrs: Val, fill_p: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, saves: Val, st: Val) -> Val {
    let op_sz = nth(0, args);
    let op_hdr = nth(1, args);
    let sz_imm_p = if al_eq(xa_air_v_op_tag(op_sz), sym("imm-i")) {
        xa_be_x64_i32_fits(xa_air_v_op_arg1(op_sz))
    } else {
        None
    };
    let imm_raw_sz = (if al_truthy(&(sz_imm_p)) { xa_air_v_op_arg1(op_sz) } else { 0 });
    let imm_oob = (if al_truthy(&(sz_imm_p)) { ((imm_raw_sz < 0) || (imm_raw_sz > 536870912)) } else { None });
    let imm_eff_sz = if (al_truthy(&(sz_imm_p)) && (!al_truthy(&(imm_oob)))) {
        {
            let a = xa_be_x64_align_up(imm_raw_sz, 8);
            if (a < 8) {
                8
            } else {
                a
            }
        }
    } else {
        0
    };
    let const_fast_p = if (!al_truthy(&(fill_p))) {
        if al_truthy(&(sz_imm_p)) {
            (
                (!al_truthy(&(imm_oob))) &&
                (
                    (imm_raw_sz > 0) &&
                    ((al_mod(imm_raw_sz, 8) == 0) && al_eq(xa_air_v_op_tag(op_hdr), sym("imm-i")))
                )
            )
        } else {
            None
        }
    } else {
        None
    };
    if al_truthy(&(const_fast_p)) {
        let batch_member_p = xa_be_x64_attr_flag_p(attrs, "alloc-batch-member");
        let bt_h = xa_air_v_get_attr(attrs, "alloc-batch-total");
        let ntot = if ((!bt_h.is_none()) &&
                numberp(tail(bt_h)) &&
                (tail(bt_h) >= imm_eff_sz) &&
                (tail(bt_h) <= 32768)) {
            tail(bt_h)
        } else {
            imm_eff_sz
        };
        xa_be_x64_emit_alloc_const_fast(dst_xloc, imm_eff_sz, ntot, xa_air_v_op_arg1(op_hdr), batch_member_p, saves, fr, st)
    } else {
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
        let lslow_r = xa_be_x64_new_lbl(".Lalslow_", st);
        let lslow = head(lslow_r);
        let ldone_r = xa_be_x64_new_lbl(".Laldon_", tail(lslow_r));
        let ldone = head(ldone_r);
        let st0 = tail(ldone_r);
        let tmp0 = xa_be_x64_fr_tmp0(fr);
        let tmp1 = xa_be_x64_fr_tmp1(fr);
        let tmp2 = xa_be_x64_fr_tmp2(fr);
        let tmp3 = xa_be_x64_fr_tmp3(fr);
        let fill_stage_off = xa_be_x64_stage_slot_off(fr, 0);
        let fill_slot = (if al_truthy(&(val_fill_p)) { fill_stage_off } else { tmp2 });
        let st1 = {
            let __th_1 = st0;
            let __th_2 = xa_be_x64_load_op_gpr(op_sz, 11, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_x64_emit(vec![3, 5, tmp0, 11], __th_2);
            let __th_4 = xa_be_x64_load_op_gpr(op_hdr, 11, loc_map, vmap, fr, None, data_map, __th_3);
            xa_be_x64_emit(vec![3, 5, tmp1, 11], __th_4)
        };
        let st2a = if al_truthy(&(fill_p)) {
            {
                let __th_1 = st1;
                let __th_2 = xa_be_x64_load_op_gpr(op_fill, 11, loc_map, vmap, fr, val_fill_p, data_map, __th_1);
                xa_be_x64_emit(vec![3, 5, fill_slot, 11], __th_2)
            }
        } else {
            st1
        };
        let st2 = {
            let __th_1 = st2a;
            let __th_2 = xa_be_x64_emit(vec![2, 0, 5, tmp0], __th_1);
            xa_be_x64_emit(vec![2, 1, 5, tmp1], __th_2)
        };
        let st3 = (if al_truthy(&(imm_oob)) { xa_be_x64_emit(vec![7, lslow], st2) } else { (if al_truthy(&(sz_imm_p)) { {
            let __th_1 = st2;
            let __th_2 = xa_be_x64_emit(vec![4, 11, imm_eff_sz], __th_1);
            let __th_3 = xa_be_x64_emit(vec![3, 5, tmp0, 11], __th_2);
            xa_be_x64_emit(vec![14, 11, 12, imm_eff_sz], __th_3)
        } } else { {
            let lnz_r = xa_be_x64_new_lbl(".Laln0_", st2);
            let lnz = head(lnz_r);
            let __th_1 = tail(lnz_r);
            let __th_2 = xa_be_x64_emit(vec![10, 0, 536870912], __th_1);
            let __th_3 = xa_be_x64_emit(vec![5, "a", lslow], __th_2);
            let __th_4 = xa_be_x64_emit(vec![10, 0, 0], __th_3);
            let __th_5 = xa_be_x64_emit(vec![5, "g", lnz], __th_4);
            let __th_6 = xa_be_x64_emit(vec![4, 0, 8], __th_5);
            let __th_7 = xa_be_x64_emit(vec![0, lnz], __th_6);
            let __th_8 = xa_be_x64_emit(vec![11, 0, 7], __th_7);
            let __th_9 = xa_be_x64_emit(vec![31, 0, -8], __th_8);
            let __th_10 = xa_be_x64_emit(vec![3, 5, tmp0, 0], __th_9);
            let __th_11 = xa_be_x64_emit(vec![1, 11, 12], __th_10);
            xa_be_x64_emit(vec![23, 11, 0], __th_11)
        } }) });
        let st4 = if al_truthy(&(imm_oob)) {
            st3
        } else {
            {
                let __th_1 = st3;
                let __th_2 = xa_be_x64_emit(vec![22, 11, 13], __th_1);
                let __th_3 = xa_be_x64_emit(vec![5, "a", lslow], __th_2);
                let __th_4 = xa_be_x64_emit(vec![1, 0, 12], __th_3);
                let __th_5 = xa_be_x64_emit(vec![1, 12, 11], __th_4);
                xa_be_x64_emit(vec![3, 0, 0, 1], __th_5)
            }
        };
        let st5 = {
            let __th_1 = st4;
            let __th_2 = xa_be_x64_emit_cold(vec![0, lslow], __th_1);
            let __th_3 = xa_be_x64_emit_csp_saves_cold(saves, fr, __th_2);
            let __th_4 = xa_be_x64_emit_cold(vec![2, 7, 5, tmp0], __th_3);
            let __th_5 = xa_be_x64_emit_cold(vec![9, "rt_alloc"], __th_4);
            let __th_6 = xa_be_x64_emit_csp_restores_cold(saves, fr, __th_5);
            let __th_7 = xa_be_x64_emit_cold(vec![2, 1, 5, tmp1], __th_6);
            let __th_8 = xa_be_x64_emit_cold(vec![3, 0, 0, 1], __th_7);
            xa_be_x64_emit_cold(vec![7, ldone], __th_8)
        };
        let st6 = xa_be_x64_emit(vec![0, ldone], st5);
        if (!al_truthy(&(fill_p))) {
            xa_be_x64_store_gpr(dst_xloc, 0, st6)
        } else {
            xa_be_x64_emit_alloc_fill_post(dst_xloc, op_hdr, val_fill_p, tmp0, tmp1, tmp2, tmp3, fill_slot, fill_stage_off, st6)
        }
    }
}

/// Fill the freshly-bumped object's body [rax+8 .. rax+size-8] from `fill-slot`, then (when fill is a heap val)
/// emit an rt_rem_slot write-barrier loop so an old-gen or arena-rooted allocation remains sound.
pub fn xa_be_x64_emit_alloc_fill_post(dst_xloc: Val, op_hdr: Val, val_fill_p: Val, tmp0: Val, tmp1: Val, tmp2: Val, tmp3: Val, fill_slot: Val, fill_stage_off: Val, st6: Val) -> Val {
    let lloop_r = xa_be_x64_new_lbl(".Lalfill_", st6);
    let lloop = head(lloop_r);
    let lfend_r = xa_be_x64_new_lbl(".Lalfdn_", tail(lloop_r));
    let lfend = head(lfend_r);
    let st7 = {
        let __th_1 = tail(lfend_r);
        let __th_2 = xa_be_x64_emit(vec![2, 1, 5, tmp0], __th_1);
        let __th_3 = xa_be_x64_emit(vec![2, 2, 5, fill_slot], __th_2);
        let __th_4 = xa_be_x64_emit(vec![14, 8, 0, 8], __th_3);
        let __th_5 = xa_be_x64_emit(vec![1, 9, 0], __th_4);
        let __th_6 = xa_be_x64_emit(vec![23, 9, 1], __th_5);
        let __th_7 = xa_be_x64_emit(vec![0, lloop], __th_6);
        let __th_8 = xa_be_x64_emit(vec![22, 8, 9], __th_7);
        let __th_9 = xa_be_x64_emit(vec![5, "ae", lfend], __th_8);
        let __th_10 = xa_be_x64_emit(vec![3, 8, 0, 2], __th_9);
        let __th_11 = xa_be_x64_emit(vec![11, 8, 8], __th_10);
        let __th_12 = xa_be_x64_emit(vec![7, lloop], __th_11);
        xa_be_x64_emit(vec![0, lfend], __th_12)
    };
    if ((!al_truthy(&(val_fill_p))) ||
        (al_eq(xa_air_v_op_tag(op_hdr), sym("imm-i")) &&
            (!(al_truthy(&(xa_air_v_hdr_kind_has_val_p(al_mod(xa_air_v_op_arg1(op_hdr), 256)))))))) {
        xa_be_x64_store_gpr(dst_xloc, 0, st7)
    } else {
        xa_be_x64_emit_alloc_fill_wb(dst_xloc, op_hdr, tmp1, tmp2, tmp3, fill_stage_off, st7)
    }
}

/// When the fill value is a heap val and the allocation is old-gen (rt_alloc_large) or arena-rooted,
/// walk the filled slots emitting rt_rem_slot write barriers to keep remembered sets sound.
pub fn xa_be_x64_emit_alloc_fill_wb(dst_xloc: Val, op_hdr: Val, tmp1: Val, tmp2: Val, tmp3: Val, fill_stage_off: Val, st7: Val) -> Val {
    let lwb_r = xa_be_x64_new_lbl(".Lalwb_", st7);
    let lwb = head(lwb_r);
    let lwbn_r = xa_be_x64_new_lbl(".Lalwbn_", tail(lwb_r));
    let lwbn = head(lwbn_r);
    let lwbdn_r = xa_be_x64_new_lbl(".Lalwbdn_", tail(lwbn_r));
    let lwbdn = head(lwbdn_r);
    let lskip_r = xa_be_x64_new_lbl(".Lalwbsk_", tail(lwbdn_r));
    let lskip = head(lskip_r);
    let wb_start = if (al_eq(xa_air_v_op_tag(op_hdr), sym("imm-i")) && (al_mod(xa_air_v_op_arg1(op_hdr), 256) == 104)) {
        16
    } else {
        8
    };
    let st8 = {
        let __th_1 = tail(lskip_r);
        let __th_2 = xa_be_x64_emit(vec![1, 11, 2], __th_1);
        let __th_3 = xa_be_x64_emit(vec![31, 11, 7], __th_2);
        let __th_4 = xa_be_x64_emit(vec![5, "e", lskip], __th_3);
        let __th_5 = xa_be_x64_emit(vec![10, 11, 7], __th_4);
        let __th_6 = xa_be_x64_emit(vec![5, "e", lskip], __th_5);
        let __th_7 = xa_be_x64_emit(vec![70, 8, 16], __th_6);
        let __th_8 = xa_be_x64_emit(vec![1, 11, 0], __th_7);
        let __th_9 = xa_be_x64_emit(vec![24, 11, 8], __th_8);
        let __th_10 = xa_be_x64_emit(vec![70, 8, 32], __th_9);
        let __th_11 = xa_be_x64_emit(vec![22, 11, 8], __th_10);
        let __th_12 = xa_be_x64_emit(vec![5, "ae", lwb], __th_11);
        let __th_13 = xa_be_x64_emit(vec![70, 11, 65496], __th_12);
        let __th_14 = xa_be_x64_emit(vec![28, 11, 11], __th_13);
        let __th_15 = xa_be_x64_emit(vec![5, "ne", lwb], __th_14);
        let __th_16 = xa_be_x64_emit(vec![7, lskip], __th_15);
        let __th_17 = xa_be_x64_emit(vec![0, lwb], __th_16);
        let __th_18 = xa_be_x64_emit(vec![3, 5, tmp1, 0], __th_17);
        let __th_19 = xa_be_x64_emit(vec![14, 8, 0, wb_start], __th_18);
        let __th_20 = xa_be_x64_emit(vec![3, 5, tmp2, 8], __th_19);
        let __th_21 = xa_be_x64_emit(vec![3, 5, tmp3, 9], __th_20);
        let __th_22 = xa_be_x64_emit(vec![0, lwbn], __th_21);
        let __th_23 = xa_be_x64_emit(vec![2, 8, 5, tmp2], __th_22);
        let __th_24 = xa_be_x64_emit(vec![2, 9, 5, tmp3], __th_23);
        let __th_25 = xa_be_x64_emit(vec![22, 8, 9], __th_24);
        let __th_26 = xa_be_x64_emit(vec![5, "ae", lwbdn], __th_25);
        let __th_27 = xa_be_x64_emit(vec![1, 7, 8], __th_26);
        let __th_28 = xa_be_x64_emit(vec![2, 6, 5, fill_stage_off], __th_27);
        let __th_29 = xa_be_x64_emit(vec![9, "rt_rem_slot"], __th_28);
        let __th_30 = xa_be_x64_emit(vec![2, 8, 5, tmp2], __th_29);
        let __th_31 = xa_be_x64_emit(vec![11, 8, 8], __th_30);
        let __th_32 = xa_be_x64_emit(vec![3, 5, tmp2, 8], __th_31);
        let __th_33 = xa_be_x64_emit(vec![7, lwbn], __th_32);
        let __th_34 = xa_be_x64_emit(vec![0, lwbdn], __th_33);
        let __th_35 = xa_be_x64_emit(vec![2, 0, 5, tmp1], __th_34);
        let __th_36 = xa_be_x64_emit(vec![0, lskip], __th_35);
        let __th_37 = xa_be_x64_emit(vec![4, 11, 7], __th_36);
        xa_be_x64_emit(vec![3, 5, fill_stage_off, 11], __th_37)
    };
    xa_be_x64_store_gpr(dst_xloc, 0, st8)
}

/// Populate a newly allocated closure's captured environment slots via rt_rem_slot write barriers.
pub fn xa_be_x64_emit_fill_clo_env(envs: Val, idx: Val, fr: Val, st: Val) -> Val {
    if envs.is_none() {
        st
    } else {
        let clo_off = xa_be_x64_stage_slot_off(fr, 0);
        let env_off = xa_be_x64_stage_slot_off(fr, al_wrap((idx + 1)));
        let slot_off = al_wrap((36 + al_wrap((8 * idx))));
        xa_be_x64_emit_fill_clo_env(tail(envs), al_wrap((idx + 1)), fr, {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![2, 7, 5, clo_off], __th_1);
            let __th_3 = xa_be_x64_emit(vec![14, 7, 7, slot_off], __th_2);
            let __th_4 = xa_be_x64_emit(vec![2, 6, 5, env_off], __th_3);
            xa_be_x64_emit(vec![9, "rt_rem_slot"], __th_4)
        })
    }
}

/// Store argument operands sequentially into GC-rooted staging slots before a safepoint call.
pub fn xa_be_x64_stage_args_loop(args: Val, idx: Val, base_slot: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if args.is_none() {
        st
    } else {
        let off = xa_be_x64_gc_slot_off(al_wrap((base_slot + idx)));
        xa_be_x64_stage_args_loop(tail(args), al_wrap((idx + 1)), base_slot, loc_map, vmap, fr, data_map, xa_be_x64_move_op_to_xloc(cons(sym("mem"), off), head(args), loc_map, vmap, fr, None, data_map, st))
    }
}

/// Stage arguments `a0..a{k-1}` in reverse GC-slot order so [argv_ptr + 8*j] is ascending!
pub fn xa_be_x64_stage_argv_loop(args: Val, j: Val, argc: Val, fr: Val, loc_map: Val, vmap: Val, data_map: Val, st: Val) -> Val {
    if args.is_none() {
        st
    } else {
        let off = xa_be_x64_gc_slot_off(al_wrap((xa_be_x64_fr_stage_start(fr) + al_wrap((al_wrap((argc - 1)) - j)))));
        xa_be_x64_stage_argv_loop(tail(args), al_wrap((j + 1)), argc, fr, loc_map, vmap, data_map, xa_be_x64_move_op_to_xloc(cons(sym("mem"), off), head(args), loc_map, vmap, fr, None, data_map, st))
    }
}

/// Overwrite used GC staging slots with tagged nil (7) after a call so dead pointers are not retained.
pub fn xa_be_x64_scrub_stage_slots(cnt: Val, fr: Val, st: Val) -> Val {
    if (cnt <= 0) {
        st
    } else if (cnt == 1) {
        xa_be_x64_emit(vec![142, 5, xa_be_x64_stage_slot_off(fr, 0), 7], st)
    } else {
        let st1 = xa_be_x64_emit(vec![4, 11, 7], st);
        xa_be_x64_scrub_stage_slots_loop(0, cnt, fr, st1)
    }
}

/// Tail-recursive loop storing tagged nil (r11=7) into each staged GC slot.
pub fn xa_be_x64_scrub_stage_slots_loop(idx: Val, cnt: Val, fr: Val, st: Val) -> Val {
    if (idx >= cnt) {
        st
    } else {
        let off = xa_be_x64_stage_slot_off(fr, idx);
        xa_be_x64_scrub_stage_slots_loop(al_wrap((idx + 1)), cnt, fr, xa_be_x64_emit(vec![3, 5, off, 11], st))
    }
}

/// Lower h.clo.new: load static closure pointer (tag 4) when 0 captures, else stage captures,
/// allocate via rt_alloc_clo, fill env slots with write barriers, and scrub staging slots.
pub fn xa_be_x64_emit_clo_new(dst_xloc: Val, args: Val, fn_lbl_map: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let fname = xa_air_v_callee_name(args);
    let envs = tail(args);
    let nenv = xa_list_len(envs);
    if (nenv == 0) {
        let clbl = xa_be_x64_clo_lbl(fname, fn_lbl_map);
        if clbl.is_none() {
            panic!("{}", concat("Unknown builtin closure: ", fname));
        } else {
            let r_d = (if (xa_be_x64_op_gpr_id(dst_xloc) >= 0) { xa_be_x64_op_gpr_id(dst_xloc) } else { 11 });
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![15, r_d, clbl], __th_1);
            let __th_3 = xa_be_x64_emit(vec![11, r_d, 4], __th_2);
            xa_be_x64_store_gpr(dst_xloc, r_d, __th_3)
        }
    } else {
        let flbl = xa_be_x64_fn_lbl(fname, fn_lbl_map);
        let fh = (if fn_lbl_map.is_none() { None } else { fn_lbl_map.get(fname) });
        let arity = (if fh.is_none() { 0 } else { nth(2, fh) });
        let clo_off = xa_be_x64_stage_slot_off(fr, 0);
        let st1 = xa_be_x64_stage_args_loop(envs, 1, xa_be_x64_fr_stage_start(fr), loc_map, vmap, fr, data_map, st);
        let __th_1 = {
            let __th_1 = st1;
            let __th_2 = xa_be_x64_emit(vec![15, 7, flbl], __th_1);
            let __th_3 = xa_be_x64_emit(vec![4, 6, arity], __th_2);
            let __th_4 = xa_be_x64_emit(vec![4, 2, nenv], __th_3);
            let __th_5 = xa_be_x64_emit(vec![4, 1, 7], __th_4);
            let __th_6 = xa_be_x64_emit(vec![9, "rt_alloc_clo"], __th_5);
            xa_be_x64_emit(vec![3, 5, clo_off, 0], __th_6)
        };
        let __th_2 = xa_be_x64_emit_fill_clo_env(envs, 0, fr, __th_1);
        let __th_3 = xa_be_x64_load_gpr(cons(sym("mem"), clo_off), 0, __th_2);
        let __th_4 = xa_be_x64_scrub_stage_slots(al_wrap((1 + nenv)), fr, __th_3);
        xa_be_x64_store_gpr(dst_xloc, 0, __th_4)
    }
}

/// Direct fixed-arg call setup (a0..a5 -> rdi..r9, xmm0..xmm7, overflow -> gs:[512..])
pub fn xa_be_x64_split_call_args(args: Val, gidx: Val, fidx: Val, eidx: Val, vmap: Val, valtbl: Val, loc_map: Val, reg_pairs: Val, imm_regs: Val, extras: Val) -> Val {
    if args.is_none() {
        if (eidx > 1024) {
            panic!("{}", concat("x64 call extra-args overflow: max 1024 qwords, got ", eidx.to_string()));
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
        let targs = vec!["rdi", "rsi", "rdx", "rcx", "r8", "r9"];
        let tfp = vec!["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7"];
        if al_truthy(&(fp_or_simd)) {
            if al_truthy(&(xa_air_int_fp_arg_reg_p(None, fidx))) {
                let dst_reg = nth(fidx, tfp);
                if al_eq(tag, sym("var")) {
                    let loc0 = loc_map.get(xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
                    let loc = if (al_truthy(&(simd_p)) && al_truthy(&(xa_air_ra_raw_slot_p(loc0)))) {
                        vec![sym("simd-slot"), nth(1, loc0)]
                    } else {
                        loc0
                    };
                    xa_be_x64_split_call_args(tail(args), gidx, al_wrap((fidx + 1)), eidx, vmap, valtbl, loc_map, cons(cons(dst_reg, loc), reg_pairs), imm_regs, extras)
                } else {
                    xa_be_x64_split_call_args(tail(args), gidx, al_wrap((fidx + 1)), eidx, vmap, valtbl, loc_map, reg_pairs, cons(cons(dst_reg, op), imm_regs), extras)
                }
            } else if (!(al_truthy(&(xa_be_x64_extra_arg_slot_ok_p(eidx, rk))))) {
                panic!("{}", concat("x64 call extra-args overflow at slot ", eidx.to_string()));
            } else {
                xa_be_x64_split_call_args(tail(args), gidx, al_wrap((fidx + 1)), al_wrap((eidx + (if al_truthy(&(simd_p)) { 2 } else { 1 }))), vmap, valtbl, loc_map, reg_pairs, imm_regs, cons(vec![eidx, rk, op], extras))
            }
        } else if (gidx < 6) {
            let dst_reg = nth(gidx, targs);
            if al_eq(tag, sym("var")) {
                let loc = loc_map.get(xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
                xa_be_x64_split_call_args(tail(args), al_wrap((gidx + 1)), fidx, eidx, vmap, valtbl, loc_map, cons(cons(dst_reg, loc), reg_pairs), imm_regs, extras)
            } else {
                xa_be_x64_split_call_args(tail(args), al_wrap((gidx + 1)), fidx, eidx, vmap, valtbl, loc_map, reg_pairs, cons(cons(dst_reg, op), imm_regs), extras)
            }
        } else {
            if (!(al_truthy(&(xa_be_x64_extra_arg_slot_ok_p(eidx, sym("gpr")))))) {
                panic!("{}", concat("x64 call extra-args overflow at slot ", eidx.to_string()));
            } else {
                xa_be_x64_split_call_args(tail(args), al_wrap((gidx + 1)), fidx, al_wrap((eidx + 1)), vmap, valtbl, loc_map, reg_pairs, imm_regs, cons(vec![eidx, sym("gpr"), op], extras))
            }
        }
    }
}

/// Spill >6 GPR / >8 XMM call arguments into gs:[512..] and publish the qword count in gs:[200].
pub fn xa_be_x64_store_extra_call_args(extras: Val, n_qwords: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if extras.is_none() {
        st
    } else {
        let __th_1 = st;
        let __th_2 = xa_be_x64_store_extra_call_args_loop(extras, 0, 0, loc_map, vmap, fr, data_map, __th_1);
        xa_be_x64_emit(vec![150, 200, n_qwords], __th_2)
    }
}

/// Store each overflow call argument into its gs:[512 + 8*idx] slot without clobbering saved t0.
pub fn xa_be_x64_store_extra_call_args_loop(extras: Val, t0: Val, tmp0: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if extras.is_none() {
        st
    } else {
        let it = head(extras);
        let eidx = nth(0, it);
        let rk = nth(1, it);
        let _chk = if al_truthy(&(xa_be_x64_extra_arg_slot_ok_p(eidx, rk))) {
            None
        } else {
            panic!("{}", concat("x64 call extra-args overflow at slot ", eidx.to_string()))
        };
        let op = nth(2, it);
        let off = al_wrap((512 + al_wrap((8 * eidx))));
        let st1 = (if al_eq(rk, sym("simd")) { {
            let tx = xa_be_x64_pick_xmm_temp(fr, None);
            let tmp1 = xa_be_x64_fr_tmp1(fr);
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![98, 5, tmp1, tx], __th_1);
            let __th_3 = xa_be_x64_load_op_xmm(op, tx, loc_map, vmap, fr, data_map, __th_2);
            let __th_4 = xa_be_x64_emit(vec![70, 11, 0], __th_3);
            let __th_5 = xa_be_x64_emit(vec![98, 11, off, tx], __th_4);
            xa_be_x64_emit(vec![97, tx, 5, tmp1], __th_5)
        } } else { (if al_eq(rk, sym("fp")) { {
            let v_var_p = al_eq(xa_air_v_op_tag(op), sym("var"));
            let vxloc = if al_truthy(&(v_var_p)) {
                xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr)
            } else {
                None
            };
            let vx = (if al_truthy(&(v_var_p)) { xa_be_x64_op_xmm_id(vxloc) } else { -1 });
            if (vx >= 0) {
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit(vec![80, 11, vx], __th_1);
                xa_be_x64_emit(vec![71, off, 11], __th_2)
            } else {
                let __th_1 = st;
                let __th_2 = xa_be_x64_load_op_gpr(op, 11, loc_map, vmap, fr, None, data_map, __th_1);
                xa_be_x64_emit(vec![71, off, 11], __th_2)
            }
        } } else { {
            let v_var_p = al_eq(xa_air_v_op_tag(op), sym("var"));
            let vg = if al_truthy(&(v_var_p)) {
                xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr))
            } else {
                -1
            };
            if (vg >= 0) {
                xa_be_x64_emit(vec![71, off, vg], st)
            } else {
                let imm32 = xa_be_x64_const_i32_if_ok(op, None, data_map);
                if (!imm32.is_none()) {
                    xa_be_x64_emit(vec![150, off, imm32], st)
                } else {
                    let __th_1 = st;
                    let __th_2 = xa_be_x64_load_op_gpr(op, 11, loc_map, vmap, fr, None, data_map, __th_1);
                    xa_be_x64_emit(vec![71, off, 11], __th_2)
                }
            }
        } }) });
        xa_be_x64_store_extra_call_args_loop(tail(extras), t0, tmp0, loc_map, vmap, fr, data_map, st1)
    }
}

/// Materialize immediate GPR and XMM call arguments after register-to-register parcopies complete.
pub fn xa_be_x64_load_imm_call_args(imm_regs: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if imm_regs.is_none() {
        st
    } else {
        let it = head(imm_regs);
        let rname = head(it);
        let op = tail(it);
        let gid = xa_be_x64_gpr_id(rname);
        if (gid >= 0) {
            xa_be_x64_load_imm_call_args(tail(imm_regs), loc_map, vmap, fr, data_map, xa_be_x64_load_const_reg(op, gid, None, data_map, st))
        } else {
            let xid = xa_be_x64_xmm_id(rname);
            xa_be_x64_load_imm_call_args(tail(imm_regs), loc_map, vmap, fr, data_map, xa_be_x64_load_op_xmm(op, xid, loc_map, vmap, fr, data_map, st))
        }
    }
}

/// Set up all arguments for a fixed-arity direct call: overflow args to gs:[512..],
/// cycle-free register parcopy into rdi..r9 / xmm0..xmm7, then immediate loads.
pub fn xa_be_x64_emit_fixed_args_setup(args: Val, extra_pairs: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let sp = xa_be_x64_split_call_args(args, 0, 0, 0, vmap, valtbl, loc_map, None, None, None);
    let reg_pairs = xa_append_fast(nth(0, sp), extra_pairs);
    let imm_regs = nth(1, sp);
    let extras = nth(2, sp);
    let n_qwords = nth(3, sp);
    let st1 = xa_be_x64_store_extra_call_args(extras, n_qwords, loc_map, vmap, fr, data_map, st);
    let movs = (if reg_pairs.is_none() { None } else { xa_be_x64_resolve_parcopy_fr(reg_pairs, fr) });
    if (pairp(movs) && al_eq(head(movs), sym("err"))) {
        panic!("{}", concat("Call parcopy error: ", nth(1, movs)));
    } else {
        let __th_1 = st1;
        let __th_2 = xa_be_x64_emit_parcopy_movs(movs, fr, __th_1);
        xa_be_x64_load_imm_call_args(imm_regs, loc_map, vmap, fr, data_map, __th_2)
    }
}

/// Receive 1 or multiple return values into dsts
/// Map multi-value return index 0..3 to its x86-64 return GPR (rax, rdx, rcx, r8).
pub fn xa_be_x64_mv_reg_for_idx(i: Val) -> Val {
    match i {
        0 => {
            "rax"
        }
        1 => {
            "rdx"
        }
        2 => {
            "rcx"
        }
        3 => {
            "r8"
        }
        _ => {
            None
        }
    }
}

/// Fill live excess multi-value destination slots with tagged nil when a callee returned a single value.
pub fn xa_be_x64_emit_recv_fill_nil_xlocs(xlocs: Val, lives: Val, st: Val) -> Val {
    if (xlocs.is_none() || lives.is_none()) {
        st
    } else {
        xa_be_x64_emit_recv_fill_nil_xlocs(tail(xlocs), tail(lives), if al_truthy(&(head(lives))) {
            xa_be_x64_store_const_xloc(head(xlocs), vec![sym("imm-nil")], None, None, st)
        } else {
            st
        })
    }
}

/// Build parallel-copy pairs moving secondary return values (rdx, rcx, r8) into live destinations.
pub fn xa_be_x64_mv_build_parcopy_123(raw_locs: Val, lives: Val, idx: Val, acc: Val) -> Val {
    if (raw_locs.is_none() || lives.is_none() || (idx >= 4)) {
        reverse(acc)
    } else if al_truthy(&(head(lives))) {
        xa_be_x64_mv_build_parcopy_123(tail(raw_locs), tail(lives), al_wrap((idx + 1)), cons(cons(head(raw_locs), xa_be_x64_mv_reg_for_idx(idx)), acc))
    } else {
        xa_be_x64_mv_build_parcopy_123(tail(raw_locs), tail(lives), al_wrap((idx + 1)), acc)
    }
}

/// Bounds-check multi-value return index >=4 against the 4-qword thread-context mv-roots area (TC 232..263).
pub fn xa_be_x64_mv_off_ok_p(idx: Val) -> Val {
    (al_wrap((232 + al_wrap((8 * al_wrap((idx - 4)))))) < 264)
}

/// Verify FP/SIMD return count fits within the 8 XMM return registers (xmm0..xmm7).
pub fn xa_be_x64_fp_ret_count_ok_p(n: Val) -> Val {
    (n <= 8)
}

/// Receive multi-value return slots 4..7 from gs:[232..256], clamping missing values to nil via mv-count.
pub fn xa_be_x64_emit_recv_mv_extra_4plus(xlocs: Val, lives: Val, idx: Val, fr: Val, st: Val) -> Val {
    if (xlocs.is_none() || lives.is_none()) {
        st
    } else if (!al_truthy(&(xa_be_x64_mv_off_ok_p(idx)))) {
        panic!("{}", concat("x64 MV recv overflow: mv-roots max 4 qwords (TC 232..263), got idx ", idx.to_string()));
    } else if (!al_truthy(&(head(lives)))) {
        xa_be_x64_emit_recv_mv_extra_4plus(tail(xlocs), tail(lives), al_wrap((idx + 1)), fr, st)
    } else {
        let xloc = head(xlocs);
        let tmp1 = xa_be_x64_fr_tmp1(fr);
        let gs_off = al_wrap((232 + al_wrap((8 * al_wrap((idx - 4))))));
        let lnil_r = xa_be_x64_new_lbl(".Lmv4n_", st);
        let lnil = head(lnil_r);
        let ldone_r = xa_be_x64_new_lbl(".Lmv4d_", tail(lnil_r));
        let ldone = head(ldone_r);
        let st1 = {
            let __th_1 = tail(ldone_r);
            let __th_2 = xa_be_x64_emit(vec![2, 11, 5, tmp1], __th_1);
            let __th_3 = xa_be_x64_emit(vec![10, 11, idx], __th_2);
            xa_be_x64_emit(vec![5, "le", lnil], __th_3)
        };
        let st2 = if al_eq(head(xloc), sym("gpr")) {
            xa_be_x64_emit(vec![70, tail(xloc), gs_off], st1)
        } else {
            {
                let __th_1 = st1;
                let __th_2 = xa_be_x64_emit(vec![70, 11, gs_off], __th_1);
                xa_be_x64_store_gpr(xloc, 11, __th_2)
            }
        };
        let st3 = {
            let __th_1 = st2;
            let __th_2 = xa_be_x64_emit(vec![7, ldone], __th_1);
            let __th_3 = xa_be_x64_emit(vec![0, lnil], __th_2);
            let __th_4 = xa_be_x64_store_const_xloc(xloc, vec![sym("imm-nil")], None, None, __th_3);
            xa_be_x64_emit(vec![0, ldone], __th_4)
        };
        xa_be_x64_emit_recv_mv_extra_4plus(tail(xlocs), tail(lives), al_wrap((idx + 1)), fr, st3)
    }
}

/// Advance past the first n elements of a list (used to slice return destinations 4+).
pub fn xa_be_x64_drop_first_n(xs: Val, n: Val) -> Val {
    if (xs.is_none() || (n <= 0)) {
        xs
    } else {
        xa_be_x64_drop_first_n(tail(xs), al_wrap((n - 1)))
    }
}

/// Cycle-free multi-value GPR receiver (shared by call return & catch handler entry!):
/// Expects raw RA locations (`ra-locs`), resolved x64 locations (`xlocs`), and `live-flags` (len >= 2).
pub fn xa_be_x64_emit_mv_gpr_recv_core(ra_locs: Val, xlocs: Val, live_flags: Val, fr: Val, skip_clear_marker_p: Val, st: Val) -> Val {
    let n = xa_list_len(xlocs);
    let lsng_r = xa_be_x64_new_lbl(".Lmvsng_", st);
    let lsng = head(lsng_r);
    let ldone_r = xa_be_x64_new_lbl(".Lmvdon_", tail(lsng_r));
    let ldone = head(ldone_r);
    let xloc0 = head(xlocs);
    let live0 = head(live_flags);
    let tmp0 = xa_be_x64_fr_tmp0(fr);
    let tmp1 = xa_be_x64_fr_tmp1(fr);
    let pairs123 = xa_be_x64_mv_build_parcopy_123(tail(ra_locs), tail(live_flags), 1, None);
    let movs123 = (if pairs123.is_none() { None } else { xa_air_ra_resolve_parcopy(pairs123, "r11") });
    let st0 = tail(ldone_r);
    let st1 = {
        let __th_1 = st0;
        let __th_2 = xa_be_x64_emit(vec![70, 11, 224], __th_1);
        let __th_3 = xa_be_x64_emit(vec![22, 11, 4], __th_2);
        let __th_4 = xa_be_x64_emit(vec![5, "ne", lsng], __th_3);
        let __th_5 = xa_be_x64_emit(vec![3, 5, tmp0, 0], __th_4);
        let __th_6 = xa_be_x64_emit(vec![70, 11, 216], __th_5);
        let __th_7 = xa_be_x64_emit(vec![3, 5, tmp1, 11], __th_6);
        let __th_8 = xa_be_x64_emit(vec![4, 0, 7], __th_7);
        let __th_9 = xa_be_x64_emit(vec![10, 11, 1], __th_8);
        xa_be_x64_emit(vec![76, "le", 2, 0], __th_9)
    };
    let st2 = if (n >= 3) {
        {
            let __th_1 = st1;
            let __th_2 = xa_be_x64_emit(vec![10, 11, 2], __th_1);
            xa_be_x64_emit(vec![76, "le", 1, 0], __th_2)
        }
    } else {
        st1
    };
    let st3 = if (n >= 4) {
        {
            let __th_1 = st2;
            let __th_2 = xa_be_x64_emit(vec![10, 11, 3], __th_1);
            xa_be_x64_emit(vec![76, "le", 8, 0], __th_2)
        }
    } else {
        st2
    };
    let st4 = if (pairp(movs123) && al_eq(head(movs123), sym("err"))) {
        panic!("{}", concat("MV recv parcopy error: ", nth(1, movs123)))
    } else {
        xa_be_x64_emit_parcopy_movs(movs123, fr, st3)
    };
    let rest4 = xa_be_x64_drop_first_n(xlocs, 4);
    let rest4_l = xa_be_x64_drop_first_n(live_flags, 4);
    let st4b = xa_be_x64_emit_recv_mv_extra_4plus(rest4, rest4_l, 4, fr, st4);
    let st4c = if al_truthy(&(live0)) {
        {
            let __th_1 = st4b;
            let __th_2 = xa_be_x64_emit(vec![2, 11, 5, tmp0], __th_1);
            xa_be_x64_store_gpr(xloc0, 11, __th_2)
        }
    } else {
        st4b
    };
    let st4d = {
        let __th_1 = st4c;
        let __th_2 = xa_be_x64_emit(vec![7, ldone], __th_1);
        xa_be_x64_emit(vec![0, lsng], __th_2)
    };
    let st4e = (if al_truthy(&(live0)) { xa_be_x64_store_gpr(xloc0, 0, st4d) } else { st4d });
    let st5 = {
        let __th_1 = st4e;
        let __th_2 = xa_be_x64_emit_recv_fill_nil_xlocs(tail(xlocs), tail(live_flags), __th_1);
        xa_be_x64_emit(vec![0, ldone], __th_2)
    };
    if al_truthy(&(skip_clear_marker_p)) {
        st5
    } else {
        let __th_1 = st5;
        let __th_2 = xa_be_x64_emit(vec![4, 11, 0], __th_1);
        xa_be_x64_emit(vec![71, 224, 11], __th_2)
    }
}

/// Check whether a named AIR vreg has a live RA interval (used to skip storing dead results).
pub fn xa_be_x64_vname_live_p(vname: Val, vmap: Val, live_m: Val) -> Val {
    let vid = xa_air_ra_vmap_get(vmap, vname);
    (if (!vid.is_none()) { xa_be_x64_live_vid_p(live_m, vid) } else { None })
}

/// Partition call return destinations into GPR return lanes and xmm0..xmm7 FP/SIMD parcopy pairs.
pub fn xa_be_x64_split_recv_dsts(dsts: Val, loc_map: Val, vmap: Val, fr: Val, fidx: Val, gpr_ra: Val, gpr_xl: Val, gpr_live: Val, fp_pairs: Val) -> Val {
    if dsts.is_none() {
        vec![reverse(gpr_ra), reverse(gpr_xl), reverse(gpr_live), reverse(fp_pairs)]
    } else {
        let d = head(dsts);
        let dname = xa_air_v_dst_name(d);
        let dty = xa_air_v_dst_type(d);
        let rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(dty));
        let fp_or_simd = (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")));
        let vid = xa_air_ra_vmap_get(vmap, dname);
        let live_p = xa_be_x64_live_vid_p(xa_be_x64_fr_live_m(fr), vid);
        let loc0 = loc_map.get(vid);
        let loc = if (al_eq(rk, sym("simd")) && al_truthy(&(xa_air_ra_raw_slot_p(loc0)))) {
            vec![sym("simd-slot"), nth(1, loc0)]
        } else {
            loc0
        };
        let tfp = vec!["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7"];
        if al_truthy(&(fp_or_simd)) {
            if (!(al_truthy(&(xa_be_x64_fp_ret_count_ok_p(al_wrap((fidx + 1))))))) {
                panic!("{}", concat("x64 recv FP overflow: max 8 FP/SIMD return regs, got idx ", fidx.to_string()));
            } else {
                let np = (if al_truthy(&(live_p)) { cons(cons(loc, nth(fidx, tfp)), fp_pairs) } else { fp_pairs });
                xa_be_x64_split_recv_dsts(tail(dsts), loc_map, vmap, fr, al_wrap((fidx + 1)), gpr_ra, gpr_xl, gpr_live, np)
            }
        } else {
            xa_be_x64_split_recv_dsts(tail(dsts), loc_map, vmap, fr, fidx, cons(loc, gpr_ra), cons(xa_be_x64_resolve_loc(loc, fr), gpr_xl), cons(live_p, gpr_live), fp_pairs)
        }
    }
}

/// Lower single- or multi-value call return reception across both XMM and GPR/TC return lanes.
pub fn xa_be_x64_emit_recv_results(dsts: Val, loc_map: Val, vmap: Val, fr: Val, st: Val) -> Val {
    if dsts.is_none() {
        st
    } else {
        let sp = xa_be_x64_split_recv_dsts(dsts, loc_map, vmap, fr, 0, None, None, None, None);
        let gpr_ra = nth(0, sp);
        let gpr_xl = nth(1, sp);
        let gpr_live = nth(2, sp);
        let fp_pairs = nth(3, sp);
        let fp_movs = (if fp_pairs.is_none() { None } else { xa_be_x64_resolve_parcopy_fr(fp_pairs, fr) });
        let st1 = if (pairp(fp_movs) && al_eq(head(fp_movs), sym("err"))) {
            panic!("{}", concat("Recv FP parcopy error: ", nth(1, fp_movs)))
        } else {
            xa_be_x64_emit_parcopy_movs(fp_movs, fr, st)
        };
        let ng = xa_list_len(gpr_xl);
        if (ng == 0) {
            st1
        } else if (ng == 1) {
            if al_truthy(&(head(gpr_live))) {
                xa_be_x64_store_gpr(head(gpr_xl), 0, st1)
            } else {
                st1
            }
        } else {
            xa_be_x64_emit_mv_gpr_recv_core(gpr_ra, gpr_xl, gpr_live, fr, None, st1)
        }
    }
}

/// True when no destination in `dsts` has a use (operand of any instruction, terminator or edge copy).
pub fn xa_be_x64_dsts_unused_p(dsts: Val, use_cnt_m: Val) -> Val {
    if dsts.is_none() {
        true
    } else if (!((xa_be_x64_use_cnt(use_cnt_m, xa_air_v_dst_name(head(dsts)))).is_none())) {
        None
    } else {
        xa_be_x64_dsts_unused_p(tail(dsts), use_cnt_m)
    }
}

/// Destinations a call must receive: a multi-result call whose results after the first are never used receives only
/// its first result (no MV-marker pre-clear, check or nil fill); `xa-be-x64-mv-post-clear` then clears the marker.
pub fn xa_be_x64_mv_live_dsts(dsts: Val, use_cnt_m: Val) -> Val {
    if (pairp(dsts) &&
        pairp(tail(dsts)) &&
        al_truthy(&(xa_be_x64_dsts_unused_p(tail(dsts), use_cnt_m)))) {
        vec![head(dsts)]
    } else {
        dsts
    }
}

/// After a call whose unused extra results were dropped, clear gs:[224] so no MV marker the callee published
/// outlives the call site (the same final marker state as the full MV receive sequence).
pub fn xa_be_x64_mv_post_clear(dsts: Val, rdsts: Val, st: Val) -> Val {
    if (xa_list_len(dsts) > xa_list_len(rdsts)) {
        xa_be_x64_emit(vec![150, 224, 0], st)
    } else {
        st
    }
}

/// Receive an `mv-exact` call's results (xa-air-l-exact-mv-loop): rax/rdx/rcx/r8 by one parallel copy, 4..7 from
/// gs:[232..256], no marker/count check or nil fill; then clear the marker as after any MV receive.
pub fn xa_be_x64_emit_recv_exact(dsts: Val, loc_map: Val, vmap: Val, fr: Val, st: Val) -> Val {
    let sp = xa_be_x64_split_recv_dsts(dsts, loc_map, vmap, fr, 0, None, None, None, None);
    let gpr_ra = nth(0, sp);
    let gpr_xl = nth(1, sp);
    let gpr_live = nth(2, sp);
    let fp_pairs = nth(3, sp);
    let fp_movs = (if fp_pairs.is_none() { None } else { xa_be_x64_resolve_parcopy_fr(fp_pairs, fr) });
    let st1 = if (pairp(fp_movs) && al_eq(head(fp_movs), sym("err"))) {
        panic!("{}", concat("Recv FP parcopy error: ", nth(1, fp_movs)))
    } else {
        xa_be_x64_emit_parcopy_movs(fp_movs, fr, st)
    };
    let pairs = xa_be_x64_mv_build_parcopy_123(gpr_ra, gpr_live, 0, None);
    let movs = (if pairs.is_none() { None } else { xa_air_ra_resolve_parcopy(pairs, "r11") });
    let __th_1 = if (pairp(movs) && al_eq(head(movs), sym("err"))) {
        panic!("{}", concat("MV exact recv parcopy error: ", nth(1, movs)))
    } else {
        xa_be_x64_emit_parcopy_movs(movs, fr, st1)
    };
    let __th_2 = xa_be_x64_emit_recv_exact_4plus(xa_be_x64_drop_first_n(gpr_xl, 4), xa_be_x64_drop_first_n(gpr_live, 4), 4, __th_1);
    xa_be_x64_emit(vec![150, 224, 0], __th_2)
}

/// Load exact-MV results 4..7 from the thread-context mv-roots area gs:[232..256] into their live destinations.
pub fn xa_be_x64_emit_recv_exact_4plus(xlocs: Val, lives: Val, idx: Val, st: Val) -> Val {
    if (xlocs.is_none() || lives.is_none()) {
        st
    } else if (!al_truthy(&(xa_be_x64_mv_off_ok_p(idx)))) {
        panic!("{}", concat("x64 MV recv overflow: mv-roots max 4 qwords (TC 232..263), got idx ", idx.to_string()));
    } else if (!al_truthy(&(head(lives)))) {
        xa_be_x64_emit_recv_exact_4plus(tail(xlocs), tail(lives), al_wrap((idx + 1)), st)
    } else {
        let xloc = head(xlocs);
        let gs_off = al_wrap((232 + al_wrap((8 * al_wrap((idx - 4))))));
        let st1 = if al_eq(head(xloc), sym("gpr")) {
            xa_be_x64_emit(vec![70, tail(xloc), gs_off], st)
        } else {
            {
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit(vec![70, 11, gs_off], __th_1);
                xa_be_x64_store_gpr(xloc, 11, __th_2)
            }
        };
        xa_be_x64_emit_recv_exact_4plus(tail(xlocs), tail(lives), al_wrap((idx + 1)), st1)
    }
}

/// Return true when all closure-call arguments are GPR/val (eligible for the inline direct-call fast path).
pub fn xa_be_x64_args_all_gpr_p(args: Val, valtbl: Val) -> Val {
    if args.is_none() {
        true
    } else {
        let oty = xa_air_v_op_type(head(args), valtbl);
        let rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep((if oty.is_none() { "val" } else { oty })));
        if (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd"))) {
            None
        } else {
            xa_be_x64_args_all_gpr_p(tail(args), valtbl)
        }
    }
}

/// Lower call.clo / h.mv.call: inline tag-4 + arity check with direct indirect call for <=6 GPR args,
/// falling back to GC-staged argv + rt_call_clo for variadic, mismatched, or multi-value calls.
pub fn xa_be_x64_emit_call_clo(dsts: Val, args: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, data_map: Val, st: Val) -> Val {
    let op_clo = head(args);
    let cargs = tail(args);
    let argc = xa_list_len(cargs);
    if ((argc <= 6) &&
        (xa_list_len(dsts) <= 1) &&
        al_truthy(&(xa_be_x64_args_all_gpr_p(cargs, valtbl)))) {
        let lslow_r = xa_be_x64_new_lbl(".Lccslw_", st);
        let lslow = head(lslow_r);
        let ldone_r = xa_be_x64_new_lbl(".Lccdn_", tail(lslow_r));
        let ldone = head(ldone_r);
        let st0 = tail(ldone_r);
        let st1 = {
            let __th_1 = st0;
            let __th_2 = xa_be_x64_load_op_gpr(op_clo, 11, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_x64_emit(vec![31, 11, 7], __th_2);
            let __th_4 = xa_be_x64_emit(vec![10, 11, 4], __th_3);
            let __th_5 = xa_be_x64_emit(vec![5, "ne", lslow], __th_4);
            let __th_6 = xa_be_x64_load_op_gpr(op_clo, 11, loc_map, vmap, fr, None, data_map, __th_5);
            let __th_7 = xa_be_x64_emit(vec![2, 11, 11, 12], __th_6);
            let __th_8 = xa_be_x64_emit(vec![10, 11, argc], __th_7);
            xa_be_x64_emit(vec![5, "ne", lslow], __th_8)
        };
        let clo_pair = if al_eq(xa_air_v_op_tag(op_clo), sym("var")) {
            vec![cons("r10", loc_map.get(xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op_clo))))]
        } else {
            None
        };
        let st2 = xa_be_x64_emit_fixed_args_setup(cargs, clo_pair, valtbl, loc_map, vmap, fr, data_map, st1);
        let st3 = if al_eq(xa_air_v_op_tag(op_clo), sym("var")) {
            st2
        } else {
            xa_be_x64_load_op_gpr(op_clo, 10, loc_map, vmap, fr, None, data_map, st2)
        };
        let st4 = {
            let __th_1 = st3;
            let __th_2 = xa_be_x64_emit(vec![2, 11, 10, 4], __th_1);
            let __th_3 = xa_be_x64_emit(vec![59, 11], __th_2);
            xa_be_x64_emit(vec![0, ldone], __th_3)
        };
        let st5a = xa_be_x64_stage_argv_loop(cargs, 0, argc, fr, loc_map, vmap, data_map, vec![cons(vec![0, lslow], nth(1, st4)), nth(0, st4), nth(2, st4)]);
        let st5b = {
            let __th_1 = st5a;
            let __th_2 = xa_be_x64_load_op_gpr(op_clo, 7, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_x64_emit(vec![4, 6, argc], __th_2);
            let __th_4 = xa_be_x64_emit(
                (if (argc == 0) { vec![4, 2, 0] } else { vec![14, 2, 5, xa_be_x64_stage_argv_off(fr, argc)] }),
                __th_3
            );
            let __th_5 = xa_be_x64_emit(vec![9, "rt_call_clo"], __th_4);
            let __th_6 = xa_be_x64_scrub_stage_slots(argc, fr, __th_5);
            xa_be_x64_emit(vec![7, ldone], __th_6)
        };
        let st5 = vec![nth(1, st5b), nth(0, st5b), nth(2, st5b)];
        xa_be_x64_emit_recv_results(dsts, loc_map, vmap, fr, st5)
    } else {
        let st0 = (if (xa_list_len(dsts) > 1) { xa_be_x64_emit(vec![150, 224, 0], st) } else { st });
        let st1 = xa_be_x64_stage_argv_loop(cargs, 0, argc, fr, loc_map, vmap, data_map, st0);
        let st2 = xa_be_x64_load_op_gpr(op_clo, 7, loc_map, vmap, fr, None, data_map, st1);
        let __th_1 = {
            let __th_1 = st2;
            let __th_2 = xa_be_x64_emit(vec![4, 6, argc], __th_1);
            let __th_3 = xa_be_x64_emit(
                (if (argc == 0) { vec![4, 2, 0] } else { vec![14, 2, 5, xa_be_x64_stage_argv_off(fr, argc)] }),
                __th_2
            );
            xa_be_x64_emit(vec![9, "rt_call_clo"], __th_3)
        };
        let __th_2 = xa_be_x64_scrub_stage_slots(argc, fr, __th_1);
        xa_be_x64_emit_recv_results(dsts, loc_map, vmap, fr, __th_2)
    }
}

/// Nursery-window half of the inline TC-window probes: `ro >=u gs:[16]` (nursery-start) and `ro >=u gs:[65488]`
/// (arena-base) else jump to `lmiss`, then `cmp ro, r13` (the pinned nursery end) taking `j<last-cc> last-lbl`. Reads
/// only clean TC slots and clobbers r10 and RFLAGS.
// local
fn xa_be_x64_emit_nursery_win(ro: Val, lmiss: Val, last_cc: Val, last_lbl: Val, st: Val) -> Val {
    let __th_1 = st;
    let __th_2 = xa_be_x64_emit(vec![70, 10, 16], __th_1);
    let __th_3 = xa_be_x64_emit(vec![22, ro, 10], __th_2);
    let __th_4 = xa_be_x64_emit(vec![5, "b", lmiss], __th_3);
    let __th_5 = xa_be_x64_emit(vec![70, 10, 65488], __th_4);
    let __th_6 = xa_be_x64_emit(vec![22, ro, 10], __th_5);
    let __th_7 = xa_be_x64_emit(vec![5, "b", lmiss], __th_6);
    let __th_8 = xa_be_x64_emit(vec![22, ro, 13], __th_7);
    xa_be_x64_emit(vec![5, last_cc, last_lbl], __th_8)
}

/// Out-of-line slow half of x86-64 `rt_w1d_vec_writable`: calls shared leaf `rt_x64_wr_slow(r10=obj) -> r10=0|1`
/// (checks no-arena, sandbox 0|3, writable old space, or exclusive non-frozen leaf slab; clobbers r10/r11/RFLAGS).
// local
fn xa_be_x64_emit_old_win(ro: Val, lno: Val, st: Val) -> Val {
    let __th_1 = st;
    let __th_2 = xa_be_x64_emit(vec![1, 10, ro], __th_1);
    let __th_3 = xa_be_x64_emit(vec![9, "rt_x64_wr_slow"], __th_2);
    let __th_4 = xa_be_x64_emit(vec![28, 10, 10], __th_3);
    xa_be_x64_emit(vec![5, "e", lno], __th_4)
}

/// Lower call.rt using either GC-staged (argc, argv) for variadic runtime entries or fixed SysV setup.
/// Inline x86-64 fast path for `call.rt rt_w1d_in_nursery(obj) -> i64`: tests
/// `obj >=u gs:[16]` (nursery-start), `obj >=u gs:[65488]` (arena-base), and
/// `obj <u r13` (pinned heap limit == nursery-end) using only clean TC slots
/// (`xav-tc-clean-p`) and scratch regs r10/r11 (zero call, zero XMM/GPR spills).
// local
fn xa_be_x64_emit_in_nursery(d0: Val, op_obj: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let dloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr);
    let dg = xa_be_x64_op_gpr_id(dloc);
    let rd = (if (dg >= 0) { dg } else { 11 });
    let lno_r = xa_be_x64_new_lbl(".Linn_", st);
    let lno = head(lno_r);
    let ldn_r = xa_be_x64_new_lbl(".Lind_", tail(lno_r));
    let ldn = head(ldn_r);
    let __th_1 = tail(ldn_r);
    let __th_2 = xa_be_x64_load_op_gpr(op_obj, 11, loc_map, vmap, fr, None, data_map, __th_1);
    let __th_3 = xa_be_x64_emit_nursery_win(11, lno, "ae", lno, __th_2);
    let __th_4 = xa_be_x64_emit(vec![4, rd, 1], __th_3);
    let __th_5 = xa_be_x64_emit(vec![7, ldn], __th_4);
    let __th_6 = xa_be_x64_emit(vec![0, lno], __th_5);
    let __th_7 = xa_be_x64_emit(vec![4, rd, 0], __th_6);
    let __th_8 = xa_be_x64_emit(vec![0, ldn], __th_7);
    xa_be_x64_store_gpr(dloc, rd, __th_8)
}

/// Inline x86-64 fast path for `call.rt rt_w1d_vec_writable(obj) -> i64`: accepts nursery
/// (`obj >=u gs:[16] && obj >=u gs:[65488] && obj <u r13`) OR thread-local old space
/// (`gs:[65488] == 0 && gs:[65496] == 0 && gs:[320] == 0 && gs:[40] <=u obj <u gs:[56]`).
// local
fn xa_be_x64_emit_vec_writable(d0: Val, op_obj: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let dloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr);
    let dg = xa_be_x64_op_gpr_id(dloc);
    let rd = (if (dg >= 0) { dg } else { 11 });
    let lold_r = xa_be_x64_new_lbl(".Lvw_o_", st);
    let lold = head(lold_r);
    let lno_r = xa_be_x64_new_lbl(".Lvw_n_", tail(lold_r));
    let lno = head(lno_r);
    let ldn_r = xa_be_x64_new_lbl(".Lvw_d_", tail(lno_r));
    let ldn = head(ldn_r);
    let __th_1 = tail(ldn_r);
    let __th_2 = xa_be_x64_load_op_gpr(op_obj, 11, loc_map, vmap, fr, None, data_map, __th_1);
    let __th_3 = xa_be_x64_emit_nursery_win(11, lold, "ae", lold, __th_2);
    let __th_4 = xa_be_x64_emit(vec![4, rd, 1], __th_3);
    let __th_5 = xa_be_x64_emit(vec![7, ldn], __th_4);
    let __th_6 = xa_be_x64_emit(vec![0, lold], __th_5);
    let __th_7 = xa_be_x64_emit_old_win(11, lno, __th_6);
    let __th_8 = xa_be_x64_emit(vec![4, rd, 1], __th_7);
    let __th_9 = xa_be_x64_emit(vec![7, ldn], __th_8);
    let __th_10 = xa_be_x64_emit(vec![0, lno], __th_9);
    let __th_11 = xa_be_x64_emit(vec![4, rd, 0], __th_10);
    let __th_12 = xa_be_x64_emit(vec![0, ldn], __th_11);
    xa_be_x64_store_gpr(dloc, rd, __th_12)
}

/// Branch-fused form of the two probes above (`vw-p`: `rt_w1d_vec_writable`, else `rt_w1d_in_nursery`) for a
/// `br` on `w != 0`: jumps straight to the writable edge `wlbl` and the miss edge `nlbl` with no 0/1 result, `test` or
/// `jz`. A nursery hit takes one forward `jb wlbl` over the inline old-space half (which falls through to the writable
/// edge when `w-fall-p`); the in-nursery probe falls through on a hit instead. Kept inline so a frameless leaf never
/// needs a cold-section frame bridge. The object address is read from its own GPR when it has one (else loaded into
/// r11); only r10, r11 and RFLAGS are clobbered.
pub fn xa_be_x64_emit_wr_probe_br(vw_p: Val, op_obj: Val, wlbl: Val, nlbl: Val, w_fall_p: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let g = if al_eq(xa_air_v_op_tag(op_obj), sym("var")) {
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_obj), loc_map, vmap, fr))
    } else {
        -1
    };
    let ro = (if ((g >= 0) && (!(g == 4)) && (!(g == 10))) { g } else { 11 });
    let st0 = if (ro == 11) {
        xa_be_x64_load_op_gpr(op_obj, 11, loc_map, vmap, fr, None, data_map, st)
    } else {
        st
    };
    let lold_r = (if al_truthy(&(vw_p)) { xa_be_x64_new_lbl(".Lvwo_", st0) } else { cons(nlbl, st0) });
    let lold = head(lold_r);
    let st1 = if al_truthy(&(vw_p)) {
        {
            let __th_1 = tail(lold_r);
            let __th_2 = xa_be_x64_emit_nursery_win(ro, lold, "b", wlbl, __th_1);
            let __th_3 = xa_be_x64_emit(vec![0, lold], __th_2);
            xa_be_x64_emit_old_win(ro, nlbl, __th_3)
        }
    } else {
        xa_be_x64_emit_nursery_win(ro, nlbl, "ae", nlbl, tail(lold_r))
    };
    if al_truthy(&(w_fall_p)) {
        st1
    } else {
        xa_be_x64_emit(vec![7, wlbl], st1)
    }
}

pub fn xa_be_x64_emit_call_rt(dsts: Val, args: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, data_map: Val, st: Val) -> Val {
    let rt_name = xa_air_v_callee_name(args);
    let cargs = tail(args);
    let var_p = xa_be_x64_rt_variadic_p(rt_name);
    let st0 = (if (xa_list_len(dsts) > 1) { xa_be_x64_emit(vec![150, 224, 0], st) } else { st });
    if ((rt_name == "rt_w1d_in_nursery") && (xa_list_len(cargs) == 1) && (xa_list_len(dsts) == 1)) {
        xa_be_x64_emit_in_nursery(head(dsts), head(cargs), loc_map, vmap, fr, data_map, st0)
    } else if ((rt_name == "rt_w1d_vec_writable") && (xa_list_len(cargs) == 1) && (xa_list_len(dsts) == 1)) {
        xa_be_x64_emit_vec_writable(head(dsts), head(cargs), loc_map, vmap, fr, data_map, st0)
    } else if ((rt_name == "rt_w1d_hash_seed") && cargs.is_none() && (xa_list_len(dsts) == 1)) {
        let dloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(head(dsts)), loc_map, vmap, fr);
        let dg = xa_be_x64_op_gpr_id(dloc);
        if (dg >= 0) {
            xa_be_x64_emit(vec![16, dg, "rt_hash_seed"], st0)
        } else {
            let __th_1 = st0;
            let __th_2 = xa_be_x64_emit(vec![16, 11, "rt_hash_seed"], __th_1);
            xa_be_x64_store_gpr(dloc, 11, __th_2)
        }
    } else if al_truthy(&(var_p)) {
        let argc = xa_list_len(cargs);
        let st1 = xa_be_x64_stage_argv_loop(cargs, 0, argc, fr, loc_map, vmap, data_map, st0);
        let __th_1 = {
            let __th_1 = st1;
            let __th_2 = xa_be_x64_emit(vec![4, 7, argc], __th_1);
            let __th_3 = xa_be_x64_emit(
                (if (argc == 0) { vec![4, 6, 0] } else { vec![14, 6, 5, xa_be_x64_stage_argv_off(fr, argc)] }),
                __th_2
            );
            xa_be_x64_emit(vec![9, rt_name], __th_3)
        };
        let __th_2 = xa_be_x64_scrub_stage_slots(argc, fr, __th_1);
        xa_be_x64_emit_recv_results(dsts, loc_map, vmap, fr, __th_2)
    } else {
        let st1 = {
            let __th_1 = st0;
            let __th_2 = xa_be_x64_emit_fixed_args_setup(cargs, None, valtbl, loc_map, vmap, fr, data_map, __th_1);
            xa_be_x64_emit(vec![9, rt_name], __th_2)
        };
        xa_be_x64_emit_recv_results(dsts, loc_map, vmap, fr, st1)
    }
}

/// Count GPR and FP arguments for C-ABI call.ext / call.ext.raw, returning (cons ngpr nfp).
pub fn xa_be_x64_count_c_args(cargs: Val, valtbl: Val, ng: Val, nf: Val) -> Val {
    if cargs.is_none() {
        cons(ng, nf)
    } else {
        let oty = xa_air_v_op_type(head(cargs), valtbl);
        let rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep((if oty.is_none() { "i64" } else { oty })));
        if al_eq(rk, sym("fp")) {
            xa_be_x64_count_c_args(tail(cargs), valtbl, ng, al_wrap((nf + 1)))
        } else {
            xa_be_x64_count_c_args(tail(cargs), valtbl, al_wrap((ng + 1)), nf)
        }
    }
}

/// Store the single raw C-ABI return value (rax or xmm0) into optional destination without touching gs:.
pub fn xa_be_x64_emit_recv_c_ret(dsts: Val, loc_map: Val, vmap: Val, fr: Val, st: Val) -> Val {
    if dsts.is_none() {
        st
    } else {
        let d0 = head(dsts);
        let dty = xa_air_v_dst_type(d0);
        let xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr);
        if ((dty == "f64") || (dty == "f32")) {
            xa_be_x64_store_xmm(xloc, 0, fr, st)
        } else {
            xa_be_x64_store_gpr(xloc, 0, st)
        }
    }
}

/// Classify outbound C-ABI arguments for x86-64 (SysV or Win64) into (idx class slot size) records.
pub fn xa_be_x64_classify_c_args_loop(cargs: Val, valtbl: Val, win64_p: Val, idx: Val, gi: Val, fi: Val, so: Val, acc: Val) -> Val {
    if cargs.is_none() {
        cons(reverse(acc), vec![gi, fi, so])
    } else {
        let op = head(cargs);
        let oty = xa_air_v_op_type(op, valtbl);
        let rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep((if oty.is_none() { "i64" } else { oty })));
        let is_fp = al_eq(rk, sym("fp"));
        if al_truthy(&(win64_p)) {
            if (idx < 4) {
                xa_be_x64_classify_c_args_loop(tail(cargs), valtbl, true, al_wrap((idx + 1)), (if al_truthy(&(is_fp)) { gi } else { al_wrap((gi + 1)) }), (if al_truthy(&(is_fp)) { al_wrap((fi + 1)) } else { fi }), so, cons(vec![idx, (if al_truthy(&(is_fp)) { "fpr" } else { "gpr" }), idx, 8, op, is_fp], acc))
            } else {
                xa_be_x64_classify_c_args_loop(tail(cargs), valtbl, true, al_wrap((idx + 1)), gi, fi, al_wrap((so + 8)), cons(vec![idx, "stack", so, 8, op, is_fp], acc))
            }
        } else if al_truthy(&(is_fp)) {
            if (fi < 8) {
                xa_be_x64_classify_c_args_loop(tail(cargs), valtbl, None, al_wrap((idx + 1)), gi, al_wrap((fi + 1)), so, cons(vec![idx, "fpr", fi, 8, op, true], acc))
            } else {
                xa_be_x64_classify_c_args_loop(tail(cargs), valtbl, None, al_wrap((idx + 1)), gi, fi, al_wrap((so + 8)), cons(vec![idx, "stack", so, 8, op, true], acc))
            }
        } else if (gi < 6) {
            xa_be_x64_classify_c_args_loop(tail(cargs), valtbl, None, al_wrap((idx + 1)), al_wrap((gi + 1)), fi, so, cons(vec![idx, "gpr", gi, 8, op, None], acc))
        } else {
            xa_be_x64_classify_c_args_loop(tail(cargs), valtbl, None, al_wrap((idx + 1)), gi, fi, al_wrap((so + 8)), cons(vec![idx, "stack", so, 8, op, None], acc))
        }
    }
}

/// Map x86-64 C-ABI GPR slot index to register name for SysV (rdi..r9) or Win64 (rcx,rdx,r8,r9).
pub fn xa_be_x64_c_gpr_name(slot: Val, win64_p: Val) -> Val {
    if al_truthy(&(win64_p)) {
        match slot {
            0 => {
                "rcx"
            }
            1 => {
                "rdx"
            }
            2 => {
                "r8"
            }
            _ => {
                "r9"
            }
        }
    } else {
        match slot {
            0 => {
                "rdi"
            }
            1 => {
                "rsi"
            }
            2 => {
                "rdx"
            }
            3 => {
                "rcx"
            }
            4 => {
                "r8"
            }
            _ => {
                "r9"
            }
        }
    }
}

/// Map Win64 GPR slot index 0..3 to hardware register number (rcx=1, rdx=2, r8=8, r9=9).
pub fn xa_be_x64_win64_gpr_id(slot: Val) -> Val {
    match slot {
        0 => {
            1
        }
        1 => {
            2
        }
        2 => {
            8
        }
        _ => {
            9
        }
    }
}

/// Map FPR slot index 0..7 to XMM register name ("xmm0".."xmm7").
pub fn xa_be_x64_c_fpr_name(slot: Val) -> Val {
    match slot {
        0 => {
            "xmm0"
        }
        1 => {
            "xmm1"
        }
        2 => {
            "xmm2"
        }
        3 => {
            "xmm3"
        }
        4 => {
            "xmm4"
        }
        5 => {
            "xmm5"
        }
        6 => {
            "xmm6"
        }
        _ => {
            "xmm7"
        }
    }
}

/// Store all stack-classified C-ABI arguments into [rsp + shadow-bytes + stack-off] before reg parcopy.
pub fn xa_be_x64_store_c_stack_args(items: Val, shadow_bytes: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if items.is_none() {
        st
    } else {
        let it = head(items);
        let cls = nth(1, it);
        let slot = nth(2, it);
        let op = nth(4, it);
        let is_fp = nth(5, it);
        if (!(cls == "stack")) {
            xa_be_x64_store_c_stack_args(tail(items), shadow_bytes, loc_map, vmap, fr, data_map, st)
        } else {
            let dst_off = al_wrap((shadow_bytes + slot));
            let st2 = if al_truthy(&(is_fp)) {
                if al_eq(xa_air_v_op_tag(op), sym("var")) {
                    {
                        let xloc = xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr);
                        if (pairp(xloc) && al_eq(head(xloc), sym("xmm"))) {
                            xa_be_x64_emit(vec![96, 4, dst_off, tail(xloc)], st)
                        } else {
                            let s1 = xa_be_x64_emit(vec![2, 11, 5, tail(xloc)], st);
                            xa_be_x64_emit(vec![3, 4, dst_off, 11], s1)
                        }
                    }
                } else {
                    {
                        let s1 = xa_be_x64_load_op_gpr(op, 11, loc_map, vmap, fr, None, data_map, st);
                        xa_be_x64_emit(vec![3, 4, dst_off, 11], s1)
                    }
                }
            } else {
                {
                    let s1 = xa_be_x64_load_op_gpr(op, 11, loc_map, vmap, fr, None, data_map, st);
                    xa_be_x64_emit(vec![3, 4, dst_off, 11], s1)
                }
            };
            xa_be_x64_store_c_stack_args(tail(items), shadow_bytes, loc_map, vmap, fr, data_map, st2)
        }
    }
}

/// Split register-classified C-ABI args into parallel-copy pairs and immediate loads.
pub fn xa_be_x64_split_c_reg_args(items: Val, win64_p: Val, vmap: Val, loc_map: Val, reg_pairs: Val, imm_regs: Val) -> Val {
    if items.is_none() {
        cons(reverse(reg_pairs), reverse(imm_regs))
    } else {
        let it = head(items);
        let cls = nth(1, it);
        let slot = nth(2, it);
        let op = nth(4, it);
        if (cls == "stack") {
            xa_be_x64_split_c_reg_args(tail(items), win64_p, vmap, loc_map, reg_pairs, imm_regs)
        } else {
            let dname = (if (cls == "fpr") { xa_be_x64_c_fpr_name(slot) } else { xa_be_x64_c_gpr_name(slot, win64_p) });
            if al_eq(xa_air_v_op_tag(op), sym("var")) {
                let src_loc = loc_map.get(xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
                xa_be_x64_split_c_reg_args(tail(items), win64_p, vmap, loc_map, cons(cons(dname, src_loc), reg_pairs), imm_regs)
            } else {
                xa_be_x64_split_c_reg_args(tail(items), win64_p, vmap, loc_map, reg_pairs, cons(cons(dname, op), imm_regs))
            }
        }
    }
}

/// Duplicate Win64 variadic float arguments in slots 0..3 into their matching GPR (rcx/rdx/r8/r9).
pub fn xa_be_x64_win64_dup_var_floats(items: Val, nfixed: Val, st: Val) -> Val {
    if items.is_none() {
        st
    } else {
        let it = head(items);
        let idx = nth(0, it);
        let cls = nth(1, it);
        let slot = nth(2, it);
        if ((nfixed > 0) && (idx >= nfixed) && (cls == "fpr") && (slot < 4)) {
            xa_be_x64_win64_dup_var_floats(tail(items), nfixed, xa_be_x64_emit(vec![80, xa_be_x64_win64_gpr_id(slot), slot], st))
        } else {
            xa_be_x64_win64_dup_var_floats(tail(items), nfixed, st)
        }
    }
}

/// Emit register C-ABI argument setup (parcopy + immediates + Win64 variadic float duplication).
pub fn xa_be_x64_emit_c_reg_args(items: Val, win64_p: Val, nfixed: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let sp = xa_be_x64_split_c_reg_args(items, win64_p, vmap, loc_map, None, None);
    let reg_pairs = head(sp);
    let imm_regs = tail(sp);
    let movs = (if reg_pairs.is_none() { None } else { xa_be_x64_resolve_parcopy_fr(reg_pairs, fr) });
    if (pairp(movs) && al_eq(head(movs), sym("err"))) {
        panic!("{}", concat("C-ABI call parcopy error: ", nth(1, movs)));
    } else {
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit_parcopy_movs(movs, fr, __th_1);
        let __th_3 = xa_be_x64_load_imm_call_args(imm_regs, loc_map, vmap, fr, data_map, __th_2);
        xa_be_x64_win64_dup_var_floats(items, nfixed, __th_3)
    }
}

/// Lower call.ext.raw for target descriptor td (SysV 0..16 args or Win64 0..16 args with 32B shadow space).
pub fn xa_be_x64_emit_call_ext_raw_td(dsts: Val, args: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, data_map: Val, td: Val, st: Val) -> Val {
    let c_name = xa_air_v_callee_name(args);
    let nfixed = xa_air_v_op_arg1(nth(1, args));
    let cargs = tail(tail(args));
    let win64_p = (if (!td.is_none()) { xa_tgt_win64_abi_p(td) } else { None });
    let cls_r = xa_be_x64_classify_c_args_loop(cargs, valtbl, win64_p, 0, 0, 0, 0, None);
    let items = head(cls_r);
    let meta = tail(cls_r);
    let ng = nth(0, meta);
    let nf = nth(1, meta);
    let spill_bytes = nth(2, meta);
    if (xa_list_len(cargs) > 16) {
        panic!("{}", concat("x64 call.ext.raw exceeds 16-parameter FFI v2 limit: ", c_name));
    } else if ((!al_truthy(&(win64_p))) && (spill_bytes == 0)) {
        let st1 = xa_be_x64_emit_fixed_args_setup(cargs, None, valtbl, loc_map, vmap, fr, data_map, st);
        let __th_1 = (if (nfixed > 0) { xa_be_x64_emit(vec![4, 0, nf], st1) } else { st1 });
        let __th_2 = xa_be_x64_emit(vec![9, c_name], __th_1);
        xa_be_x64_emit_recv_c_ret(dsts, loc_map, vmap, fr, __th_2)
    } else {
        let shadow_bytes = (if al_truthy(&(win64_p)) { 32 } else { 0 });
        let raw_tot = al_wrap((shadow_bytes + spill_bytes));
        let tot = (if ((raw_tot & 15) == 0) { raw_tot } else { al_wrap((raw_tot + 8)) });
        let st1 = (if (tot > 0) { xa_be_x64_emit(vec![12, 4, tot], st) } else { st });
        let st2 = xa_be_x64_store_c_stack_args(items, shadow_bytes, loc_map, vmap, fr, data_map, st1);
        let st3 = xa_be_x64_emit_c_reg_args(items, win64_p, nfixed, loc_map, vmap, fr, data_map, st2);
        let st4 = if ((!al_truthy(&(win64_p))) && (nfixed > 0)) {
            xa_be_x64_emit(vec![4, 0, nf], st3)
        } else {
            st3
        };
        let st5 = xa_be_x64_emit(vec![9, c_name], st4);
        let st6 = (if (tot > 0) { xa_be_x64_emit(vec![11, 4, tot], st5) } else { st5 });
        xa_be_x64_emit_recv_c_ret(dsts, loc_map, vmap, fr, st6)
    }
}

/// Lower call.ext.raw: pure SysV C-ABI call with zero gs:, hp/hl, or TC[70056] access.
pub fn xa_be_x64_emit_call_ext_raw(dsts: Val, args: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, data_map: Val, st: Val) -> Val {
    xa_be_x64_emit_call_ext_raw_td(dsts, args, loc_map, vmap, fr, valtbl, data_map, None, st)
}

/// Emit pre-call host gs: swap for SysV call.ext (saving Alien TC at [rsp+fp-off+16] and skipping when host gs is 0
/// under standalone --out-obj via [rsp+fp-off+24]); uses wrgsbase when available or clobber-safe arch_prctl otherwise.
// local
fn xa_be_x64_emit_ext_gs_pre(fp_off: Val, zero_skip_p: Val, lpre: Val, lcall: Val, st: Val) -> Val {
    let __th_1 = st;
    let __th_2 = xa_be_x64_emit(vec![70, 11, 0], __th_1);
    let __th_3 = xa_be_x64_emit(vec![3, 4, al_wrap((fp_off + 16)), 11], __th_2);
    let __th_4 = xa_be_x64_emit(vec![70, 10, 70032], __th_3);
    let __th_5 = xa_be_x64_emit_if(zero_skip_p, vec![3, 4, al_wrap((fp_off + 24)), 10], __th_4);
    let __th_6 = xa_be_x64_emit_if(zero_skip_p, vec![28, 10, 10], __th_5);
    let __th_7 = xa_be_x64_emit_if(zero_skip_p, vec![5, "e", lcall], __th_6);
    let __th_8 = xa_be_x64_emit(vec![16, 11, "rt_has_fsgsbase"], __th_7);
    let __th_9 = xa_be_x64_emit(vec![10, 11, 0], __th_8);
    let __th_10 = xa_be_x64_emit(vec![5, "e", lpre], __th_9);
    let __th_11 = xa_be_x64_emit(vec![178, 10], __th_10);
    let __th_12 = xa_be_x64_emit(vec![7, lcall], __th_11);
    let __th_13 = xa_be_x64_emit(vec![0, lpre], __th_12);
    let __th_14 = xa_be_x64_emit(vec![18, 7], __th_13);
    let __th_15 = xa_be_x64_emit(vec![18, 6], __th_14);
    let __th_16 = xa_be_x64_emit(vec![18, 1], __th_15);
    let __th_17 = xa_be_x64_emit(vec![18, 2], __th_16);
    let __th_18 = xa_be_x64_emit(vec![4, 0, 158], __th_17);
    let __th_19 = xa_be_x64_emit(vec![4, 7, 4097], __th_18);
    let __th_20 = xa_be_x64_emit(vec![1, 6, 10], __th_19);
    let __th_21 = xa_be_x64_emit(vec![53], __th_20);
    let __th_22 = xa_be_x64_emit(vec![19, 2], __th_21);
    let __th_23 = xa_be_x64_emit(vec![19, 1], __th_22);
    let __th_24 = xa_be_x64_emit(vec![19, 6], __th_23);
    let __th_25 = xa_be_x64_emit(vec![19, 7], __th_24);
    xa_be_x64_emit(vec![0, lcall], __th_25)
}

/// Emit post-call Alien gs: restore from [rsp+fp-off+16] (skipping when [rsp+fp-off+24] is 0 under standalone --out-obj),
/// preserving return rax and xmm0 across wrgsbase or arch_prctl.
// local
fn xa_be_x64_emit_ext_gs_post(fp_off: Val, zero_skip_p: Val, lpost: Val, ldone: Val, st: Val) -> Val {
    let __th_1 = st;
    let __th_2 = xa_be_x64_emit_if(zero_skip_p, vec![2, 10, 4, al_wrap((fp_off + 24))], __th_1);
    let __th_3 = xa_be_x64_emit_if(zero_skip_p, vec![28, 10, 10], __th_2);
    let __th_4 = xa_be_x64_emit_if(zero_skip_p, vec![5, "e", ldone], __th_3);
    let __th_5 = xa_be_x64_emit(vec![2, 10, 4, al_wrap((fp_off + 16))], __th_4);
    let __th_6 = xa_be_x64_emit(vec![16, 11, "rt_has_fsgsbase"], __th_5);
    let __th_7 = xa_be_x64_emit(vec![10, 11, 0], __th_6);
    let __th_8 = xa_be_x64_emit(vec![5, "e", lpost], __th_7);
    let __th_9 = xa_be_x64_emit(vec![178, 10], __th_8);
    let __th_10 = xa_be_x64_emit(vec![7, ldone], __th_9);
    let __th_11 = xa_be_x64_emit(vec![0, lpost], __th_10);
    let __th_12 = xa_be_x64_emit(vec![3, 4, al_wrap((fp_off + 24)), 0], __th_11);
    let __th_13 = xa_be_x64_emit(vec![4, 0, 158], __th_12);
    let __th_14 = xa_be_x64_emit(vec![4, 7, 4097], __th_13);
    let __th_15 = xa_be_x64_emit(vec![1, 6, 10], __th_14);
    let __th_16 = xa_be_x64_emit(vec![53], __th_15);
    let __th_17 = xa_be_x64_emit(vec![2, 0, 4, al_wrap((fp_off + 24))], __th_16);
    xa_be_x64_emit(vec![0, ldone], __th_17)
}

/// Lower call.ext for target descriptor td: combined 16B frame (shadow + stack args + FP-segment node),
/// bypassing gs: save/restore under tc-r15 (Win64 and Android x86-64). Standalone --out-obj SysV skips both swaps
/// while the startup host gs: (TC[70032]) is 0 and swaps whenever it is non-zero, matching xa-be-x64-emit-call-ext.
pub fn xa_be_x64_emit_call_ext_td(dsts: Val, args: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, data_map: Val, td: Val, st: Val) -> Val {
    let c_name = xa_air_v_callee_name(args);
    let nfixed = xa_air_v_op_arg1(nth(1, args));
    let cargs = tail(tail(args));
    let win64_p = (if (!td.is_none()) { xa_tgt_win64_abi_p(td) } else { None });
    let tc_r15_p = (if (!td.is_none()) { xa_tgt_tc_r15_p(td) } else { None });
    let cls_r = xa_be_x64_classify_c_args_loop(cargs, valtbl, win64_p, 0, 0, 0, 0, None);
    let items = head(cls_r);
    let meta = tail(cls_r);
    let nf = nth(1, meta);
    let spill_bytes = nth(2, meta);
    let cmod = nth(2, st);
    let lib_p = (if (!cmod.is_none()) { xa_cmod_lib_mode_p(cmod) } else { None });
    let out_obj_p = (if (!cmod.is_none()) { xa_cmod_out_obj_p(cmod) } else { None });
    let swap_gs_p = if al_truthy(&((if al_truthy(&(lib_p)) { lib_p } else { out_obj_p }))) {
        (!al_truthy(&(tc_r15_p)))
    } else {
        None
    };
    let zero_skip_p = (if al_truthy(&(swap_gs_p)) { (!al_truthy(&(lib_p))) } else { None });
    if (xa_list_len(cargs) > 16) {
        panic!("{}", concat("x64 call.ext exceeds 16-parameter FFI v2 limit: ", c_name));
    } else if ((!al_truthy(&(win64_p))) && (!al_truthy(&(tc_r15_p))) && (spill_bytes == 0)) {
        xa_be_x64_emit_call_ext(dsts, args, loc_map, vmap, fr, valtbl, data_map, st)
    } else {
        let shadow_bytes = (if al_truthy(&(win64_p)) { 32 } else { 0 });
        let fp_off = al_wrap((shadow_bytes + spill_bytes));
        let fp_seg_bytes = (if al_truthy(&(swap_gs_p)) { 32 } else { 16 });
        let raw_tot = al_wrap((fp_off + fp_seg_bytes));
        let tot = (if ((raw_tot & 15) == 0) { raw_tot } else { al_wrap((raw_tot + 8)) });
        let st1 = xa_be_x64_emit(vec![12, 4, tot], st);
        let st2 = xa_be_x64_store_c_stack_args(items, shadow_bytes, loc_map, vmap, fr, data_map, st1);
        let st3 = xa_be_x64_emit_c_reg_args(items, win64_p, nfixed, loc_map, vmap, fr, data_map, st2);
        if al_truthy(&(swap_gs_p)) {
            let lpre_r = xa_be_x64_new_lbl(".Lext_prctl_pre_", st3);
            let lpre = head(lpre_r);
            let lcall_r = xa_be_x64_new_lbl(".Lext_call_", tail(lpre_r));
            let lcall = head(lcall_r);
            let lpost_r = xa_be_x64_new_lbl(".Lext_prctl_post_", tail(lcall_r));
            let lpost = head(lpost_r);
            let ldone_r = xa_be_x64_new_lbl(".Lext_done_", tail(lpost_r));
            let ldone = head(ldone_r);
            let st4 = {
                let __th_1 = tail(ldone_r);
                let __th_2 = xa_be_x64_emit(vec![70, 11, 70056], __th_1);
                let __th_3 = xa_be_x64_emit(vec![3, 4, fp_off, 11], __th_2);
                let __th_4 = xa_be_x64_emit(vec![3, 4, al_wrap((fp_off + 8)), 5], __th_3);
                let __th_5 = xa_be_x64_emit(vec![14, 11, 4, fp_off], __th_4);
                let __th_6 = xa_be_x64_emit(vec![71, 70056, 11], __th_5);
                let __th_7 = xa_be_x64_emit(vec![71, 70016, 12], __th_6);
                let __th_8 = xa_be_x64_emit(vec![71, 70024, 13], __th_7);
                xa_be_x64_emit_ext_gs_pre(fp_off, zero_skip_p, lpre, lcall, __th_8)
            };
            let st5 = (if (nfixed > 0) { xa_be_x64_emit(vec![4, 0, nf], st4) } else { st4 });
            let st6 = {
                let __th_1 = st5;
                let __th_2 = xa_be_x64_emit(vec![9, c_name], __th_1);
                let __th_3 = xa_be_x64_emit_ext_gs_post(fp_off, zero_skip_p, lpost, ldone, __th_2);
                let __th_4 = xa_be_x64_emit(vec![70, 12, 70016], __th_3);
                let __th_5 = xa_be_x64_emit(vec![70, 13, 70024], __th_4);
                let __th_6 = xa_be_x64_emit(vec![2, 11, 4, fp_off], __th_5);
                let __th_7 = xa_be_x64_emit(vec![71, 70056, 11], __th_6);
                xa_be_x64_emit(vec![11, 4, tot], __th_7)
            };
            xa_be_x64_emit_recv_c_ret(dsts, loc_map, vmap, fr, st6)
        } else {
            let st4 = {
                let __th_1 = st3;
                let __th_2 = xa_be_x64_emit(vec![70, 11, 70056], __th_1);
                let __th_3 = xa_be_x64_emit(vec![3, 4, fp_off, 11], __th_2);
                let __th_4 = xa_be_x64_emit(vec![3, 4, al_wrap((fp_off + 8)), 5], __th_3);
                let __th_5 = xa_be_x64_emit(vec![14, 11, 4, fp_off], __th_4);
                let __th_6 = xa_be_x64_emit(vec![71, 70056, 11], __th_5);
                let __th_7 = xa_be_x64_emit(vec![71, 70016, 12], __th_6);
                xa_be_x64_emit(vec![71, 70024, 13], __th_7)
            };
            let st5 = if ((!al_truthy(&(win64_p))) && (nfixed > 0)) {
                xa_be_x64_emit(vec![4, 0, nf], st4)
            } else {
                st4
            };
            let st6 = {
                let __th_1 = st5;
                let __th_2 = xa_be_x64_emit(vec![9, c_name], __th_1);
                let __th_3 = xa_be_x64_emit(vec![70, 12, 70016], __th_2);
                let __th_4 = xa_be_x64_emit(vec![70, 13, 70024], __th_3);
                let __th_5 = xa_be_x64_emit(vec![2, 11, 4, fp_off], __th_4);
                let __th_6 = xa_be_x64_emit(vec![71, 70056, 11], __th_5);
                xa_be_x64_emit(vec![11, 4, tot], __th_6)
            };
            xa_be_x64_emit_recv_c_ret(dsts, loc_map, vmap, fr, st6)
        }
    }
}

/// Lower call.ext: flush hp/hl, chain FP-segment node on stack into TC[70056], swap host gs: in --out-obj/--lib mode,
/// call external C symbol with SysV 16B alignment, then restore gs:, hp/hl, and TC[70056]. A standalone --out-obj
/// skips both swaps while the host gs saved at startup (TC[70032]) is 0, the glibc default: C code that never set gs
/// does not read it, and the two wrgsbase (or arch_prctl syscalls) would otherwise cost every call 35 to 500 ns.
pub fn xa_be_x64_emit_call_ext(dsts: Val, args: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, data_map: Val, st: Val) -> Val {
    let c_name = xa_air_v_callee_name(args);
    let nfixed = xa_air_v_op_arg1(nth(1, args));
    let cargs = tail(tail(args));
    let cnts = xa_be_x64_count_c_args(cargs, valtbl, 0, 0);
    let ng = head(cnts);
    let nf = tail(cnts);
    let cmod = nth(2, st);
    let lib_p = (if (!cmod.is_none()) { xa_cmod_lib_mode_p(cmod) } else { None });
    let swap_gs_p = if al_truthy(&(lib_p)) {
        lib_p
    } else {
        (if (!cmod.is_none()) { xa_cmod_out_obj_p(cmod) } else { None })
    };
    let zero_skip_p = (if al_truthy(&(swap_gs_p)) { (!al_truthy(&(lib_p))) } else { None });
    if ((ng > 6) || (nf > 8)) {
        panic!("{}", concat("x64 call.ext exceeds v1 register-only C-ABI limit (max 6 GPR, 8 FPR): ", c_name));
    } else {
        let st1 = xa_be_x64_emit_fixed_args_setup(cargs, None, valtbl, loc_map, vmap, fr, data_map, st);
        if al_truthy(&(swap_gs_p)) {
            let lpre_r = xa_be_x64_new_lbl(".Lext_prctl_pre_", st1);
            let lpre = head(lpre_r);
            let lcall_r = xa_be_x64_new_lbl(".Lext_call_", tail(lpre_r));
            let lcall = head(lcall_r);
            let lpost_r = xa_be_x64_new_lbl(".Lext_prctl_post_", tail(lcall_r));
            let lpost = head(lpost_r);
            let ldone_r = xa_be_x64_new_lbl(".Lext_done_", tail(lpost_r));
            let ldone = head(ldone_r);
            let st2 = {
                let __th_1 = tail(ldone_r);
                let __th_2 = xa_be_x64_emit(vec![12, 4, 32], __th_1);
                let __th_3 = xa_be_x64_emit(vec![70, 11, 70056], __th_2);
                let __th_4 = xa_be_x64_emit(vec![3, 4, 0, 11], __th_3);
                let __th_5 = xa_be_x64_emit(vec![3, 4, 8, 5], __th_4);
                let __th_6 = xa_be_x64_emit(vec![71, 70056, 4], __th_5);
                let __th_7 = xa_be_x64_emit(vec![71, 70016, 12], __th_6);
                let __th_8 = xa_be_x64_emit(vec![71, 70024, 13], __th_7);
                xa_be_x64_emit_ext_gs_pre(0, zero_skip_p, lpre, lcall, __th_8)
            };
            let st3 = (if (nfixed > 0) { xa_be_x64_emit(vec![4, 0, nf], st2) } else { st2 });
            let st4 = {
                let __th_1 = st3;
                let __th_2 = xa_be_x64_emit(vec![9, c_name], __th_1);
                let __th_3 = xa_be_x64_emit_ext_gs_post(0, zero_skip_p, lpost, ldone, __th_2);
                let __th_4 = xa_be_x64_emit(vec![70, 12, 70016], __th_3);
                let __th_5 = xa_be_x64_emit(vec![70, 13, 70024], __th_4);
                let __th_6 = xa_be_x64_emit(vec![2, 11, 4, 0], __th_5);
                let __th_7 = xa_be_x64_emit(vec![71, 70056, 11], __th_6);
                xa_be_x64_emit(vec![11, 4, 32], __th_7)
            };
            xa_be_x64_emit_recv_c_ret(dsts, loc_map, vmap, fr, st4)
        } else {
            let st2 = {
                let __th_1 = st1;
                let __th_2 = xa_be_x64_emit(vec![12, 4, 16], __th_1);
                let __th_3 = xa_be_x64_emit(vec![70, 11, 70056], __th_2);
                let __th_4 = xa_be_x64_emit(vec![3, 4, 0, 11], __th_3);
                let __th_5 = xa_be_x64_emit(vec![3, 4, 8, 5], __th_4);
                let __th_6 = xa_be_x64_emit(vec![71, 70056, 4], __th_5);
                let __th_7 = xa_be_x64_emit(vec![71, 70016, 12], __th_6);
                xa_be_x64_emit(vec![71, 70024, 13], __th_7)
            };
            let st3 = (if (nfixed > 0) { xa_be_x64_emit(vec![4, 0, nf], st2) } else { st2 });
            let st4 = {
                let __th_1 = st3;
                let __th_2 = xa_be_x64_emit(vec![9, c_name], __th_1);
                let __th_3 = xa_be_x64_emit(vec![70, 12, 70016], __th_2);
                let __th_4 = xa_be_x64_emit(vec![70, 13, 70024], __th_3);
                let __th_5 = xa_be_x64_emit(vec![2, 11, 4, 0], __th_4);
                let __th_6 = xa_be_x64_emit(vec![71, 70056, 11], __th_5);
                xa_be_x64_emit(vec![11, 4, 16], __th_6)
            };
            xa_be_x64_emit_recv_c_ret(dsts, loc_map, vmap, fr, st4)
        }
    }
}

/// `l.fmin` / `l.fmax` (exact `(a < b) ? a : b` / `(a > b) ? a : b`, the branchless f64 select the AIR-L pass
/// xa-air-opt-l-fminmax-fn fuses) as scalar `minsd` / `maxsd` (MIR 184 / 185) with `a` in the destination: SSE2
/// returns the second operand on NaN and on equal (signed-zero) operands, which is that select bit-for-bit. Not
/// commutative, so a `b` living in the destination register goes through a temp (xa-be-x64-emit-xmm-binop-ex).
pub fn xa_be_x64_emit_fminmax(opstr: Val, d0_xloc: Val, args: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    xa_be_x64_emit_xmm_binop_ex(
        (if (opstr == "l.fmin") { 184 } else { 185 }),
        d0_xloc,
        nth(0, args),
        nth(1, args),
        loc_map,
        vmap,
        fr,
        data_map,
        st,
        "f64",
        None,
        None
    )
}

