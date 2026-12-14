// [Alien pure view (rust) | 117 fns, 0 structs | 0 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Collect `(dst-param-loc . src-arg-loc)` parallel-copy pairs for variable arguments on a CFG edge.
pub fn xa_be_a64_bref_var_pairs(bparams: Val, arg_ops: Val, vmap: Val, loc_map: Val, vrep_m: Val, acc: Val) -> Val {
    if (bparams.is_none() || arg_ops.is_none()) {
        reverse(acc)
    } else {
        let p = head(bparams);
        let aop = head(arg_ops);
        if (!(al_eq(xa_air_v_op_tag(aop), sym("var")))) {
            xa_be_a64_bref_var_pairs(tail(bparams), tail(arg_ops), vmap, loc_map, vrep_m, acc)
        } else {
            let dvid = xa_air_ra_vmap_get(vmap, xa_air_v_param_name(p));
            let svid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(aop));
            if (dvid.is_none() || svid.is_none()) {
                xa_be_a64_bref_var_pairs(tail(bparams), tail(arg_ops), vmap, loc_map, vrep_m, acc)
            } else {
                let dl = xa_be_a64_ra_loc(loc_map, dvid);
                let sl = xa_be_a64_ra_loc(loc_map, svid);
                if (dl.is_none() || sl.is_none()) {
                    xa_be_a64_bref_var_pairs(tail(bparams), tail(arg_ops), vmap, loc_map, vrep_m, acc)
                } else {
                    xa_be_a64_bref_var_pairs(tail(bparams), tail(arg_ops), vmap, loc_map, vrep_m, cons(
                        cons(xa_air_ra_parcopy_tag_loc(dvid, dl, vrep_m), xa_air_ra_parcopy_tag_loc(svid, sl, vrep_m)),
                        acc
                    ))
                }
            }
        }
    }
}

/// Resolve variable SSA block-argument transfers on a CFG edge into cycle-free moves using `x16` as cycle temp.
pub fn xa_be_a64_bref_edge_movs(bref: Val, air_fn: Val, ctx: Val) -> Val {
    let bname = xa_air_v_op_arg1(bref);
    let bargs = xa_air_v_op_arg2(bref);
    if bargs.is_none() {
        None
    } else {
        let dst_bid = (al_at(ctx, 7)).get(bname);
        let dblk = xa_air_v_blk_at(xa_air_fn_blocks(air_fn), dst_bid);
        let loc_map = al_at(ctx, 2);
        let vmap = al_at(ctx, 3);
        let vrep_m = xa_be_a64_fr_vrep_m(al_at(ctx, 4));
        let pairs = xa_be_a64_bref_var_pairs(xa_air_blk_params(dblk), bargs, vmap, loc_map, vrep_m, None);
        if pairs.is_none() {
            None
        } else {
            let movs = xa_be_a64_resolve_parcopy_fast(pairs);
            if (pairp(movs) && al_eq(head(movs), sym("err"))) {
                panic!("{}", concat("A64 edge parcopy error: ", nth(1, movs)));
            } else {
                movs
            }
        }
    }
}

/// Materialize constant block arguments into target block-parameter locations on an outgoing edge.
pub fn xa_be_a64_const_edge_args(bparams: Val, arg_ops: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if (bparams.is_none() || arg_ops.is_none()) {
        st
    } else {
        let p = head(bparams);
        let op = head(arg_ops);
        xa_be_a64_const_edge_args(tail(bparams), tail(arg_ops), loc_map, vmap, fr, data_map, if al_eq(xa_air_v_op_tag(op), sym("var")) {
            st
        } else {
            {
                let d_xloc = xa_be_a64_vreg_loc(xa_air_v_param_name(p), loc_map, vmap, fr);
                let box_p = (xa_air_v_param_type(p).to_string() == "val");
                xa_be_a64_move_op_to_xloc(d_xloc, op, loc_map, vmap, fr, box_p, data_map, st)
            }
        })
    }
}

/// Return true if a block reference carries any non-variable (constant) edge argument.
pub fn xa_be_a64_edge_has_const_p(arg_ops: Val) -> Val {
    if arg_ops.is_none() {
        None
    } else if (!(al_eq(xa_air_v_op_tag(head(arg_ops)), sym("var")))) {
        true
    } else {
        xa_be_a64_edge_has_const_p(tail(arg_ops))
    }
}

/// Emit pre-resolved variable parcopies followed by constant edge argument materializations.
pub fn xa_be_a64_emit_edge_copies_movs(movs: Val, bref: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let fr = al_at(ctx, 4);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let data_map = al_at(ctx, 1);
    let bmap = al_at(ctx, 7);
    let bname = xa_air_v_op_arg1(bref);
    let dst_bid = bmap.get(bname);
    let bparams = xa_air_blk_params(xa_air_v_blk_at(xa_air_fn_blocks(air_fn), dst_bid));
    let __th_1 = st;
    let __th_2 = xa_be_a64_emit_parcopy_movs(movs, fr, __th_1);
    xa_be_a64_const_edge_args(bparams, xa_air_v_op_arg2(bref), loc_map, vmap, fr, data_map, __th_2)
}

/// Resolve and emit all SSA block-argument transfers for one outgoing CFG edge.
pub fn xa_be_a64_emit_edge_copies(src_bid: Val, bref: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    xa_be_a64_emit_edge_copies_movs(xa_be_a64_bref_edge_movs(bref, air_fn, ctx), bref, air_fn, ctx, st)
}

/// Emit edge copies for a block reference and branch to it unless it falls through to `next-bid`.
pub fn xa_be_a64_emit_jump_to_bref(src_bid: Val, bref0: Val, next_bid: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let bjoin_m = al_at(ctx, 9);
    let bref = (if bjoin_m.is_none() { bref0 } else { xa_be_a64_resolve_bref(bref0, bjoin_m, 6) });
    let bmap = al_at(ctx, 7);
    let blk_lbl_map = al_at(ctx, 6);
    let dst_bid = bmap.get(xa_air_v_op_arg1(bref));
    let dst_lbl = xa_be_a64_block_label(blk_lbl_map, dst_bid);
    let st1 = xa_be_a64_emit_edge_copies(src_bid, bref, air_fn, ctx, st);
    if ((!next_bid.is_none()) && (dst_bid == next_bid)) {
        st1
    } else {
        xa_be_a64_emit(vec![sym("b"), dst_lbl], st1)
    }
}

/// Materialize typed immediate operands (GPR with optional boxing, or f32/f64 FPR) into target registers.
pub fn xa_be_a64_load_imm_typed_args(items: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if items.is_none() {
        st
    } else {
        let it = head(items);
        let rname = nth(0, it);
        let op = nth(1, it);
        let box_p = nth(2, it);
        let rk = nth(3, it);
        let gid = xa_be_a64_gpr_id(rname);
        if (gid >= 0) {
            xa_be_a64_load_imm_typed_args(tail(items), loc_map, vmap, fr, data_map, xa_be_a64_load_op_gpr(op, gid, loc_map, vmap, fr, box_p, data_map, st))
        } else {
            let fid = xa_be_a64_fpr_id(rname);
            xa_be_a64_load_imm_typed_args(tail(items), loc_map, vmap, fr, data_map, xa_be_a64_load_op_fpr_typed(op, rk.to_string(), fid, loc_map, vmap, fr, data_map, st))
        }
    }
}

/// Split `ret` operands into GPR return items and FP/SIMD return items while preserving vector types.
pub fn xa_be_a64_partition_ret_args(args: Val, rets: Val, valtbl: Val, gacc: Val, facc: Val) -> Val {
    if args.is_none() {
        cons(reverse(gacc), reverse(facc))
    } else {
        let op = head(args);
        let rty = (if pairp(rets) { head(rets) } else { xa_air_v_op_type(op, valtbl) });
        let nrets = (if pairp(rets) { tail(rets) } else { None });
        let rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep((if rty.is_none() { "val" } else { rty })));
        if (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd"))) {
            xa_be_a64_partition_ret_args(tail(args), nrets, valtbl, gacc, cons(cons(op, rty), facc))
        } else {
            xa_be_a64_partition_ret_args(tail(args), nrets, valtbl, cons(cons(op, rty), gacc), facc)
        }
    }
}

/// Separate typed operands into register parcopy pairs (for vregs) and immediate load descriptors.
pub fn xa_be_a64_typed_reg_pairs(items: Val, regs: Val, rk_simd_p: Val, vmap: Val, loc_map: Val, reg_acc: Val, imm_acc: Val) -> Val {
    if (items.is_none() || regs.is_none()) {
        cons(reverse(reg_acc), reverse(imm_acc))
    } else {
        let it = head(items);
        let op = head(it);
        let ty = tail(it);
        let box_p = (ty.to_string() == "val");
        let rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep((if ty.is_none() { "val" } else { ty })));
        let item_simd_p = (if al_truthy(&(rk_simd_p)) { al_eq(rk, sym("simd")) } else { None });
        let rname = head(regs);
        if al_eq(xa_air_v_op_tag(op), sym("var")) {
            let loc0 = xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
            let loc = if (al_truthy(&(item_simd_p)) && al_truthy(&(xa_air_ra_raw_slot_p(loc0)))) {
                vec![sym("simd-slot"), nth(1, loc0)]
            } else {
                loc0
            };
            xa_be_a64_typed_reg_pairs(tail(items), tail(regs), rk_simd_p, vmap, loc_map, cons(cons(rname, loc), reg_acc), imm_acc)
        } else {
            xa_be_a64_typed_reg_pairs(tail(items), tail(regs), rk_simd_p, vmap, loc_map, reg_acc, cons(vec![rname, op, box_p, ty], imm_acc))
        }
    }
}

/// Store multi-value GPR return values at indices 8..11 into thread-context mv-roots (`[x28 + 232..256]`).
pub fn xa_be_a64_store_mv_extra_typed(items: Val, idx: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if items.is_none() {
        st
    } else if (idx < 8) {
        xa_be_a64_store_mv_extra_typed(tail(items), al_wrap((idx + 1)), loc_map, vmap, fr, data_map, st)
    } else if (!al_truthy(&(xa_be_a64_mv_off_ok_p(idx)))) {
        panic!("{}", concat("A64 MV return overflow: mv-roots max 4 qwords (TC 232..263), got idx ", idx.to_string()));
    } else {
        let it = head(items);
        let op = head(it);
        let box_p = (tail(it).to_string() == "val");
        let tc_off = al_wrap((232 + al_wrap((8 * al_wrap((idx - 8))))));
        xa_be_a64_store_mv_extra_typed(tail(items), al_wrap((idx + 1)), loc_map, vmap, fr, data_map, {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(op, 16, loc_map, vmap, fr, box_p, data_map, __th_1);
            xa_be_a64_emit_store_off(sym("x"), 16, 28, tc_off, 17, __th_2)
        })
    }
}

/// Lower `ret`: populate `d0..d7` and `x0..x7` (setting `[x28+216]`/`[x28+224]` for MV returns
/// or sharing a single framed epilogue when multiple single-GPR 0-FP returns exist), run profiler exit + epilogue, and emit `ret`.
pub fn xa_be_a64_emit_ret(bid: Val, args: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let fr = al_at(ctx, 4);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let data_map = al_at(ctx, 1);
    let valtbl = xa_air_fn_valtbl(air_fn);
    let part = xa_be_a64_partition_ret_args(args, xa_air_fn_rets(air_fn), valtbl, None, None);
    let gpr_items = head(part);
    let fp_items = tail(part);
    let _fp_chk = if al_truthy(&(xa_be_a64_fp_ret_count_ok_p(xa_list_len(fp_items)))) {
        None
    } else {
        panic!("{}", concat("A64 ret FP overflow: max 8 FP/SIMD return regs, got ", xa_list_len(fp_items).to_string()))
    };
    let tfp = vec!["d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"];
    let fp_sp = if fp_items.is_none() {
        cons(None, None)
    } else {
        xa_be_a64_typed_reg_pairs(fp_items, tfp, true, vmap, loc_map, None, None)
    };
    let fp_movs = (if head(fp_sp).is_none() { None } else { xa_air_ra_resolve_parcopy(head(fp_sp), "x16") });
    let st_fp = if (pairp(fp_movs) && al_eq(head(fp_movs), sym("err"))) {
        panic!("{}", concat("A64 ret FP parcopy error: ", nth(1, fp_movs)))
    } else {
        {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit_parcopy_movs(fp_movs, fr, __th_1);
            xa_be_a64_load_imm_typed_args(tail(fp_sp), loc_map, vmap, fr, data_map, __th_2)
        }
    };
    let ng = xa_list_len(gpr_items);
    let no_tc_p = (if (ctx.len() > 14) { al_at(ctx, 14) } else { None });
    let raw_mv_p = xa_air_int_fn_raw_mv_p(air_fn);
    let _rmv_chk = if (al_truthy(&(raw_mv_p)) && ((ng > 8) || (al_wrap((ng + xa_list_len(fp_items))) > 8))) {
        panic!("{}", concat("A64 raw-mv ret overflow: ng=", ng.to_string()))
    } else {
        None
    };
    let epi_info = if ((!al_truthy(&(raw_mv_p))) && fp_items.is_none() && (ng <= 1) && (ctx.len() > 12)) {
        al_at(ctx, 12)
    } else {
        None
    };
    if (ng == 0) {
        let s0 = xa_be_a64_emit(vec![sym("movz"), 0, 7, 0], st_fp);
        if ((!epi_info.is_none()) && (!(bid == nth(0, epi_info))) && (nth(2, epi_info)).contains_key(bid)) {
            xa_be_a64_emit(vec![sym("b"), nth(1, epi_info)], s0)
        } else {
            let s1 = if ((!epi_info.is_none()) && (bid == nth(0, epi_info))) {
                xa_be_a64_emit(vec![sym("lbl"), nth(1, epi_info)], s0)
            } else {
                s0
            };
            let s2 = if (al_truthy(&(no_tc_p)) || al_truthy(&(raw_mv_p))) {
                s1
            } else {
                xa_be_a64_emit(vec![sym("str-x"), 31, 28, 224], s1)
            };
            let __th_1 = s2;
            let __th_2 = xa_be_a64_emit_prof_exit(fr, __th_1);
            let __th_3 = xa_be_a64_emit_epilogue(fr, __th_2);
            xa_be_a64_emit(vec![sym("ret")], __th_3)
        }
    } else if (ng == 1) {
        let it0 = head(gpr_items);
        let a0 = head(it0);
        let box0 = (tail(it0).to_string() == "val");
        let s0 = xa_be_a64_load_op_gpr(a0, 0, loc_map, vmap, fr, box0, data_map, st_fp);
        if ((!epi_info.is_none()) && (!(bid == nth(0, epi_info))) && (nth(2, epi_info)).contains_key(bid)) {
            xa_be_a64_emit(vec![sym("b"), nth(1, epi_info)], s0)
        } else {
            let s1 = if ((!epi_info.is_none()) && (bid == nth(0, epi_info))) {
                xa_be_a64_emit(vec![sym("lbl"), nth(1, epi_info)], s0)
            } else {
                s0
            };
            let s2 = if (al_truthy(&(no_tc_p)) || al_truthy(&(raw_mv_p))) {
                s1
            } else {
                xa_be_a64_emit(vec![sym("str-x"), 31, 28, 224], s1)
            };
            let __th_1 = s2;
            let __th_2 = xa_be_a64_emit_prof_exit(fr, __th_1);
            let __th_3 = xa_be_a64_emit_epilogue(fr, __th_2);
            xa_be_a64_emit(vec![sym("ret")], __th_3)
        }
    } else {
        let st1 = if al_truthy(&(raw_mv_p)) {
            st_fp
        } else {
            xa_be_a64_store_mv_extra_typed(gpr_items, 0, loc_map, vmap, fr, data_map, st_fp)
        };
        let tret = vec!["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"];
        let mv_pairs = xa_be_a64_typed_reg_pairs(gpr_items, tret, None, vmap, loc_map, None, None);
        let reg_pairs = head(mv_pairs);
        let imm_items = tail(mv_pairs);
        let movs = (if reg_pairs.is_none() { None } else { xa_air_ra_resolve_parcopy(reg_pairs, "x16") });
        let st2 = if (pairp(movs) && al_eq(head(movs), sym("err"))) {
            panic!("{}", concat("A64 ret MV parcopy error: ", nth(1, movs)))
        } else {
            xa_be_a64_emit_parcopy_movs(movs, fr, st1)
        };
        let st3 = xa_be_a64_load_imm_typed_args(imm_items, loc_map, vmap, fr, data_map, st2);
        let frameless_p = xa_be_a64_fr_frameless_p(fr);
        let st4 = (if (al_truthy(&(no_tc_p)) || al_truthy(&(raw_mv_p))) { st3 } else { (if al_truthy(&(frameless_p)) { {
            let __th_1 = st3;
            let __th_2 = xa_be_a64_emit_imm64(16, ng, __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("str-x"), 16, 28, 216], __th_2);
            xa_be_a64_emit(vec![sym("str-x"), 29, 28, 224], __th_3)
        } } else { {
            let __th_1 = st3;
            let __th_2 = xa_be_a64_emit_imm64(16, ng, __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("str-x"), 16, 28, 216], __th_2);
            let __th_4 = xa_be_a64_emit(vec![sym("ldr-x"), 16, 29, 0], __th_3);
            xa_be_a64_emit(vec![sym("str-x"), 16, 28, 224], __th_4)
        } }) });
        let __th_1 = st4;
        let __th_2 = xa_be_a64_emit_prof_exit(fr, __th_1);
        let __th_3 = xa_be_a64_emit_epilogue(fr, __th_2);
        xa_be_a64_emit(vec![sym("ret")], __th_3)
    }
}

/// Store extra multi-value `h.catch-ret` operands (indices 8..11) into `[x28 + 232..256]`.
pub fn xa_be_a64_store_mv_extra(args: Val, idx: Val, box_p: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if args.is_none() {
        st
    } else if (idx < 8) {
        xa_be_a64_store_mv_extra(tail(args), al_wrap((idx + 1)), box_p, loc_map, vmap, fr, data_map, st)
    } else if (!al_truthy(&(xa_be_a64_mv_off_ok_p(idx)))) {
        panic!("{}", concat("A64 MV catch-ret overflow: mv-roots max 4 qwords (TC 232..263), got idx ", idx.to_string()));
    } else {
        let tc_off = al_wrap((232 + al_wrap((8 * al_wrap((idx - 8))))));
        xa_be_a64_store_mv_extra(tail(args), al_wrap((idx + 1)), box_p, loc_map, vmap, fr, data_map, {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(head(args), 16, loc_map, vmap, fr, box_p, data_map, __th_1);
            xa_be_a64_emit_store_off(sym("x"), 16, 28, tc_off, 17, __th_2)
        })
    }
}

/// Split operands for MV `h.catch-ret` or `l.sys` into fixed-register parcopy pairs and immediate items.
pub fn xa_be_a64_mv_reg_pairs_typed(args: Val, regs: Val, box_p: Val, loc_map: Val, vmap: Val, reg_acc: Val, imm_acc: Val) -> Val {
    if (args.is_none() || regs.is_none()) {
        cons(reverse(reg_acc), reverse(imm_acc))
    } else {
        let op = head(args);
        let rname = head(regs);
        if al_eq(xa_air_v_op_tag(op), sym("var")) {
            let loc = xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
            xa_be_a64_mv_reg_pairs_typed(tail(args), tail(regs), box_p, loc_map, vmap, cons(cons(rname, loc), reg_acc), imm_acc)
        } else {
            xa_be_a64_mv_reg_pairs_typed(tail(args), tail(regs), box_p, loc_map, vmap, reg_acc, cons(vec![rname, op, box_p, "val"], imm_acc))
        }
    }
}

/// Forward an active multi-value return across a frame-retaining tailcall by updating `[x28+224]`
/// from `x29` to caller's saved `fp` (`[x29]`) before running epilogue and `ret`.
pub fn xa_be_a64_emit_mv_fwd_epilogue(fr: Val, st: Val) -> Val {
    let lskip_r = xa_be_a64_new_lbl(".Lmvfw_", st);
    let lskip = head(lskip_r);
    let __th_1 = tail(lskip_r);
    let __th_2 = xa_be_a64_emit(vec![sym("ldr-x"), 16, 28, 224], __th_1);
    let __th_3 = xa_be_a64_emit(vec![sym("cmp-r"), 16, 29], __th_2);
    let __th_4 = xa_be_a64_emit(vec![sym("bcond"), "ne", lskip], __th_3);
    let __th_5 = xa_be_a64_emit(vec![sym("ldr-x"), 16, 29, 0], __th_4);
    let __th_6 = xa_be_a64_emit(vec![sym("str-x"), 16, 28, 224], __th_5);
    let __th_7 = xa_be_a64_emit(vec![sym("lbl"), lskip], __th_6);
    let __th_8 = xa_be_a64_emit_prof_exit(fr, __th_7);
    let __th_9 = xa_be_a64_emit_epilogue(fr, __th_8);
    xa_be_a64_emit(vec![sym("ret")], __th_9)
}

/// Map an AIR tailcall `(attr ret-guard <kind>)` attribute to its AArch64 `rt_tail_guard` descriptor code (0..21), or nil.
pub fn xa_be_a64_retguard_code(attrs: Val) -> Val {
    let a = xa_air_v_get_attr(attrs, "ret-guard");
    if a.is_none() {
        None
    } else {
        let k = tail(a);
        if (k == "any") {
            0
        } else if (k == "fix") {
            1
        } else if (k == "f64") {
            2
        } else if ((k == "string") || (k == "str")) {
            3
        } else if ((k == "symbol") || (k == "sym")) {
            4
        } else if (k == "pair") {
            5
        } else if (k == "list") {
            6
        } else if (k == "vec") {
            7
        } else if (k == "map") {
            8
        } else if ((k == "closure") || (k == "clo") || (k == "fn")) {
            9
        } else if (k == "slice") {
            10
        } else if (k == "pid") {
            11
        } else if (k == "i64-vec") {
            12
        } else if (k == "f64-vec") {
            13
        } else if (k == "f32-vec") {
            14
        } else if (k == "i32-vec") {
            15
        } else if (k == "u8-vec") {
            16
        } else if (k == "number") {
            17
        } else if (k == "bigint") {
            18
        } else if (k == "future") {
            19
        } else if (k == "raw-f64-struct") {
            20
        } else if (k == "raw-i64-struct") {
            21
        } else if (k == "ext-bytes") {
            22
        } else if (k == "mut-bytes") {
            23
        } else {
            None
        }
    }
}

/// Lower `tailcall.clo`: inline tag-4/arity check + true tail `br x16` (or `rt_tail_guard`) for matching closures,
/// falling back to GC-staged `rt_call_clo` + MV-forwarding or ret-guard epilogue for variadic or mismatched calls.
pub fn xa_be_a64_emit_tailcall_clo(args: Val, attrs: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let op_clo = head(args);
    let cargs = tail(args);
    let argc = xa_list_len(cargs);
    let fr = al_at(ctx, 4);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let data_map = al_at(ctx, 1);
    let valtbl = xa_air_fn_valtbl(air_fn);
    let tg = xa_be_a64_retguard_code(attrs);
    let lslow_r = xa_be_a64_new_lbl(".Ltcslw_", st);
    let lslow = head(lslow_r);
    let st1a = {
        let __th_1 = tail(lslow_r);
        let __th_2 = xa_be_a64_load_op_gpr(op_clo, 16, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("and-bm"), 17, 16, 0, 2], __th_2);
        let __th_4 = xa_be_a64_emit(vec![sym("cmp-i"), 17, 4], __th_3);
        let __th_5 = xa_be_a64_emit(vec![sym("bcond"), "ne", lslow], __th_4);
        xa_be_a64_emit(vec![sym("ldur-x"), 17, 16, 12], __th_5)
    };
    let st1 = (if (argc == 0) { xa_be_a64_emit(vec![sym("cbnz"), 17, lslow], st1a) } else { (if (argc <= 4095) { {
        let __th_1 = st1a;
        let __th_2 = xa_be_a64_emit(vec![sym("cmp-i"), 17, argc], __th_1);
        xa_be_a64_emit(vec![sym("bcond"), "ne", lslow], __th_2)
    } } else { {
        let __th_1 = st1a;
        let __th_2 = xa_be_a64_emit_imm64(16, argc, __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("cmp-r"), 17, 16], __th_2);
        xa_be_a64_emit(vec![sym("bcond"), "ne", lslow], __th_3)
    } }) });
    let clo_pair = if al_eq(xa_air_v_op_tag(op_clo), sym("var")) {
        vec![cons("x9", xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op_clo))))]
    } else {
        None
    };
    let st2 = xa_be_a64_emit_fixed_args_setup(cargs, clo_pair, valtbl, loc_map, vmap, fr, data_map, st1);
    let st3 = if al_eq(xa_air_v_op_tag(op_clo), sym("var")) {
        st2
    } else {
        xa_be_a64_load_op_gpr(op_clo, 9, loc_map, vmap, fr, None, data_map, st2)
    };
    let st4a = {
        let __th_1 = st3;
        let __th_2 = xa_be_a64_emit_prof_exit(fr, __th_1);
        xa_be_a64_emit_epilogue(fr, __th_2)
    };
    let st4 = if tg.is_none() {
        {
            let __th_1 = st4a;
            let __th_2 = xa_be_a64_emit(vec![sym("ldur-x"), 16, 9, 4], __th_1);
            xa_be_a64_emit(vec![sym("br"), 16], __th_2)
        }
    } else {
        {
            let __th_1 = st4a;
            let __th_2 = xa_be_a64_emit(vec![sym("ldur-x"), 10, 9, 4], __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("movz"), 11, tg, 0], __th_2);
            xa_be_a64_emit(vec![sym("b"), "rt_tail_guard"], __th_3)
        }
    };
    let st5 = {
        let __th_1 = st4;
        let __th_2 = xa_be_a64_emit(vec![sym("lbl"), lslow], __th_1);
        let __th_3 = xa_be_a64_stage_argv_loop(cargs, 0, argc, fr, loc_map, vmap, data_map, __th_2);
        let __th_4 = xa_be_a64_load_op_gpr(op_clo, 0, loc_map, vmap, fr, None, data_map, __th_3);
        let __th_5 = xa_be_a64_emit_imm64(1, argc, __th_4);
        let __th_6 = xa_be_a64_emit_argv_ptr(2, argc, fr, __th_5);
        let __th_7 = xa_be_a64_emit(vec![sym("str-x"), 31, 28, 224], __th_6);
        let __th_8 = xa_be_a64_emit(vec![sym("bl"), "rt_call_clo"], __th_7);
        xa_be_a64_scrub_stage_slots(argc, fr, __th_8)
    };
    if tg.is_none() {
        xa_be_a64_emit_mv_fwd_epilogue(fr, st5)
    } else {
        let __th_1 = st5;
        let __th_2 = xa_be_a64_emit(vec![sym("movz"), 11, tg, 0], __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("bl"), "rt_tail_guard_chk"], __th_2);
        let __th_4 = xa_be_a64_emit_prof_exit(fr, __th_3);
        let __th_5 = xa_be_a64_emit_epilogue(fr, __th_4);
        xa_be_a64_emit(vec![sym("ret")], __th_5)
    }
}

/// Lower a sparse `switch` terminator as a linear chain of `cmp` + `b.eq` arm checks.
pub fn xa_be_a64_emit_switch_arms(src_bid: Val, op_scrut: Val, scrut_val_p: Val, arms: Val, def_bref: Val, next_bid: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    if arms.is_none() {
        xa_be_a64_emit_jump_to_bref(src_bid, def_bref, next_bid, air_fn, ctx, st)
    } else {
        let arm = head(arms);
        let key = xa_air_v_op_arg1(arm);
        let bref = xa_air_v_op_arg2(arm);
        let bname = xa_air_v_op_arg1(bref);
        let dst_bid = (al_at(ctx, 7)).get(bname);
        let dst_lbl = xa_be_a64_block_label(al_at(ctx, 6), dst_bid);
        let fr = al_at(ctx, 4);
        let loc_map = al_at(ctx, 2);
        let vmap = al_at(ctx, 3);
        let data_map = al_at(ctx, 1);
        let key_op = (if stringp(key) { vec![sym("imm-sym"), key] } else { vec![sym("imm-i"), key] });
        let sg = if al_eq(xa_air_v_op_tag(op_scrut), sym("var")) {
            xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_scrut), loc_map, vmap, fr))
        } else {
            -1
        };
        let movs = xa_be_a64_bref_edge_movs(bref, air_fn, ctx);
        let has_ec = al_or(xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(bref)), || pairp(movs));
        let st_cmp = (if ((sg >= 0) &&
            numberp(key) &&
            al_truthy(&({
                let kval = if al_truthy(&(scrut_val_p)) {
                    (if al_truthy(&(xa_be_a64_fixnum_fits(key))) { (key * 8) } else { None })
                } else {
                    key
                };
                ((!kval.is_none()) && ((kval >= 0) && (kval <= 4095)))
            }))) { xa_be_a64_emit(
            vec![sym("cmp-i"), sg, (if al_truthy(&(scrut_val_p)) { (key * 8) } else { key })],
            st
        ) } else { (if (sg >= 0) { {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_const_reg(key_op, 16, scrut_val_p, data_map, __th_1);
            xa_be_a64_emit(vec![sym("cmp-r"), sg, 16], __th_2)
        } } else { {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(op_scrut, 17, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_a64_load_const_reg(key_op, 16, scrut_val_p, data_map, __th_2);
            xa_be_a64_emit(vec![sym("cmp-r"), 17, 16], __th_3)
        } }) });
        if (!al_truthy(&(has_ec))) {
            xa_be_a64_emit_switch_arms(src_bid, op_scrut, scrut_val_p, tail(arms), def_bref, next_bid, air_fn, ctx, xa_be_a64_emit(vec![sym("bcond"), "eq", dst_lbl], st_cmp))
        } else {
            let lnxt_r = xa_be_a64_new_lbl(".Lswn_", st_cmp);
            let lnxt = head(lnxt_r);
            let st2 = {
                let __th_1 = tail(lnxt_r);
                let __th_2 = xa_be_a64_emit(vec![sym("bcond"), "ne", lnxt], __th_1);
                let __th_3 = xa_be_a64_emit_edge_copies_movs(movs, bref, air_fn, ctx, __th_2);
                let __th_4 = xa_be_a64_emit(vec![sym("b"), dst_lbl], __th_3);
                xa_be_a64_emit(vec![sym("lbl"), lnxt], __th_4)
            };
            xa_be_a64_emit_switch_arms(src_bid, op_scrut, scrut_val_p, tail(arms), def_bref, next_bid, air_fn, ctx, st2)
        }
    }
}

/// True when switch scrutinee `nm` is defined in block `bid` by `l.and` with a constant sign-safe mask in [0, span),
/// so the jump-table index is always in range and its bounds check is redundant.
pub fn xa_be_a64_switch_masked_p(air_fn: Val, bid: Val, nm: Val, span: Val) -> Val {
    let insts = xa_air_blk_insts(xa_air_v_blk_at(xa_air_fn_blocks(air_fn), bid));
    xa_be_a64_switch_masked_loop(insts, al_wrap((xa_air_v_ninsts(insts) - 1)), nm, span)
}

/// Scans a block backwards for the definition of `nm` (see xa-be-a64-switch-masked-p). Narrow results stay
/// sign-extended in their 64-bit register, so i8 masks must clear bit 7 (< 128); other integer types need < span.
pub fn xa_be_a64_switch_masked_loop(insts: Val, i: Val, nm: Val, span: Val) -> Val {
    if (i < 0) {
        None
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        if (pairp(dsts) && (xa_air_v_dst_name(head(dsts)) == nm)) {
            let args = xa_air_inst_args(ins);
            let a1 = (if (pairp(args) && pairp(tail(args))) { nth(1, args) } else { None });
            let m = if (pairp(a1) && al_eq(xa_air_v_op_tag(a1), sym("imm-i"))) {
                xa_air_v_op_arg1(a1)
            } else {
                None
            };
            let dty = xa_air_v_dst_type(head(dsts)).to_string();
            let lim = (if ((dty == "i64") || (dty == "i32") || (dty == "i16")) { span } else { (if (dty == "i8") { (if (span < 128) { span } else { 128 }) } else { 0 }) });
            ((xa_air_inst_op(ins).to_string() == "l.and") && (numberp(m) && ((m >= 0) && (m < lim))))
        } else {
            xa_be_a64_switch_masked_loop(insts, al_wrap((i - 1)), nm, span)
        }
    }
}

/// Assign direct block labels (when edge-copy-free) or trampoline labels for each distinct jump-table switch key.
pub fn xa_be_a64_jtbl_prep_arms(src_bid: Val, arms: Val, kmap: Val, tramps: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    if arms.is_none() {
        vec![kmap, reverse(tramps), st]
    } else {
        let arm = head(arms);
        let key = xa_air_v_op_arg1(arm);
        let bref0 = xa_air_v_op_arg2(arm);
        let bjoin_m = al_at(ctx, 9);
        let bref = (if bjoin_m.is_none() { bref0 } else { xa_be_a64_resolve_bref(bref0, bjoin_m, 6) });
        if kmap.contains_key(key) {
            xa_be_a64_jtbl_prep_arms(src_bid, tail(arms), kmap, tramps, air_fn, ctx, st)
        } else {
            let bname = xa_air_v_op_arg1(bref);
            let dst_bid = (al_at(ctx, 7)).get(bname);
            let dst_lbl = xa_be_a64_block_label(al_at(ctx, 6), dst_bid);
            let movs = xa_be_a64_bref_edge_movs(bref, air_fn, ctx);
            let has_ec = al_or(xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(bref)), || pairp(movs));
            let direct_lbl = if ((!al_truthy(&(has_ec))) && (ctx.len() > 11) && (!((al_at(ctx, 11)).is_none()))) {
                (al_at(ctx, 11)).get(dst_bid)
            } else {
                None
            };
            if (!direct_lbl.is_none()) {
                xa_be_a64_jtbl_prep_arms(src_bid, tail(arms), map_put(kmap, key, direct_lbl), tramps, air_fn, ctx, st)
            } else {
                let lp = xa_be_a64_new_data_lbl("xjta_", st);
                let tlbl = head(lp);
                xa_be_a64_jtbl_prep_arms(src_bid, tail(arms), map_put(kmap, key, tlbl), cons(vec![tlbl, bref, dst_lbl], tramps), air_fn, ctx, tail(lp))
            }
        }
    }
}

/// Emit contiguous 8-byte label address entries in `.data` for a dense switch jump table.
pub fn xa_be_a64_emit_jtbl_data(cur: Val, lim: Val, kmap: Val, def_target: Val, cm: Val) -> Val {
    if (cur >= lim) {
        cm
    } else {
        let hit = kmap.get(cur);
        xa_be_a64_emit_jtbl_data((cur + 1), lim, kmap, def_target, xa_cmod_emit_data(vec![47, (if hit.is_none() { def_target } else { hit })], cm))
    }
}

/// Emit per-arm jump-table landing pads that run SSA edge copies before branching to the target block.
pub fn xa_be_a64_emit_jtbl_tramps(src_bid: Val, tramps: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    if tramps.is_none() {
        st
    } else {
        let tr = head(tramps);
        let tlbl = nth(0, tr);
        let bref = nth(1, tr);
        let dst_lbl = nth(2, tr);
        let st1 = {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit(vec![sym("lbl"), tlbl], __th_1);
            let __th_3 = xa_be_a64_emit_edge_copies(src_bid, bref, air_fn, ctx, __th_2);
            xa_be_a64_emit(vec![sym("b"), dst_lbl], __th_3)
        };
        xa_be_a64_emit_jtbl_tramps(src_bid, tail(tramps), air_fn, ctx, st1)
    }
}

/// Lower a dense integer `switch` into an O(1) jump table (`adr-lbl`, `ldr-rx [x16, idx, lsl #3]`, `br x16`)
/// using direct register indexing, masked bounds elision, and zero-trampoline direct block labels where possible.
pub fn xa_be_a64_emit_switch_jtbl(src_bid: Val, info: Val, next_bid: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let op_scrut = nth(0, info);
    let scrut_val_p = nth(1, info);
    let mn = nth(2, info);
    let span = nth(3, info);
    let arms = nth(4, info);
    let bjoin_m = al_at(ctx, 9);
    let def_bref = if bjoin_m.is_none() {
        nth(5, info)
    } else {
        xa_be_a64_resolve_bref(nth(5, info), bjoin_m, 6)
    };
    let fr = al_at(ctx, 4);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let data_map = al_at(ctx, 1);
    let def_bid = (al_at(ctx, 7)).get(xa_air_v_op_arg1(def_bref));
    let def_local_lbl = xa_be_a64_block_label(al_at(ctx, 6), def_bid);
    let def_movs = xa_be_a64_bref_edge_movs(def_bref, air_fn, ctx);
    let def_has_ec = al_or(xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(def_bref)), || pairp(def_movs));
    let direct_def_lbl = if ((!al_truthy(&(def_has_ec))) && (ctx.len() > 11) && (!((al_at(ctx, 11)).is_none()))) {
        (al_at(ctx, 11)).get(def_bid)
    } else {
        None
    };
    let dt_r = if (!direct_def_lbl.is_none()) {
        cons(direct_def_lbl, st)
    } else {
        xa_be_a64_new_data_lbl("xjtd_", st)
    };
    let def_target = head(dt_r);
    let def_br_lbl = (if (!direct_def_lbl.is_none()) { def_local_lbl } else { def_target });
    let pr = xa_be_a64_jtbl_prep_arms(src_bid, arms, HashMap::new(), None, air_fn, ctx, tail(dt_r));
    let kmap = nth(0, pr);
    let tramps = nth(1, pr);
    let st1 = nth(2, pr);
    let jlp = xa_be_a64_new_data_lbl("xjtbl_", st1);
    let jtbl_lbl = head(jlp);
    let st2 = tail(jlp);
    let cm1 = {
        let __th_1 = nth(2, st2);
        let __th_2 = xa_cmod_emit_data(vec![50], __th_1);
        let __th_3 = xa_cmod_emit_data(vec![0, jtbl_lbl], __th_2);
        xa_be_a64_emit_jtbl_data(mn, (mn + span), kmap, def_target, __th_3)
    };
    let st3 = vec![nth(0, st2), nth(1, st2), cm1];
    let sg = if al_eq(xa_air_v_op_tag(op_scrut), sym("var")) {
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_scrut), loc_map, vmap, fr))
    } else {
        -1
    };
    let st4 = if ((mn == 0) &&
            (!al_truthy(&(scrut_val_p))) &&
            (sg >= 0) &&
            (sg < 31) &&
            (!(sg == 16)) &&
            (!(sg == 17))) {
        {
            let s_chk = if al_truthy(&(xa_be_a64_switch_masked_p(air_fn, src_bid, xa_air_v_op_arg1(op_scrut), span))) {
                st3
            } else {
                {
                    let __th_1 = st3;
                    let __th_2 = xa_be_a64_emit(vec![sym("cmp-i"), sg, span], __th_1);
                    xa_be_a64_emit(vec![sym("bcond"), "cs", def_br_lbl], __th_2)
                }
            };
            let __th_1 = s_chk;
            let __th_2 = xa_be_a64_emit(vec![sym("adr-lbl"), 16, jtbl_lbl], __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("ldr-rx"), 16, 16, sg, 1], __th_2);
            xa_be_a64_emit(vec![sym("br"), 16], __th_3)
        }
    } else {
        {
            let s_ld = xa_be_a64_load_op_gpr(op_scrut, 17, loc_map, vmap, fr, None, data_map, st3);
            let s_un = if al_truthy(&(scrut_val_p)) {
                {
                    let __th_1 = s_ld;
                    let __th_2 = xa_be_a64_emit(vec![sym("tst-bm"), 17, 0, 2], __th_1);
                    let __th_3 = xa_be_a64_emit(vec![sym("bcond"), "ne", def_br_lbl], __th_2);
                    xa_be_a64_emit(vec![sym("sbfm"), 17, 17, 3, 63], __th_3)
                }
            } else {
                s_ld
            };
            let s_rb = (if (mn == 0) { s_un } else { xa_be_a64_emit_add_off(17, 17, (0 - mn), 16, s_un) });
            let __th_1 = s_rb;
            let __th_2 = xa_be_a64_emit(vec![sym("cmp-i"), 17, span], __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("bcond"), "cs", def_br_lbl], __th_2);
            let __th_4 = xa_be_a64_emit(vec![sym("adr-lbl"), 16, jtbl_lbl], __th_3);
            let __th_5 = xa_be_a64_emit(vec![sym("ldr-rx"), 16, 16, 17, 1], __th_4);
            xa_be_a64_emit(vec![sym("br"), 16], __th_5)
        }
    };
    let st5 = xa_be_a64_emit_jtbl_tramps(src_bid, tramps, air_fn, ctx, st4);
    if (!direct_def_lbl.is_none()) {
        st5
    } else {
        let __th_1 = st5;
        let __th_2 = xa_be_a64_emit(vec![sym("lbl"), def_target], __th_1);
        xa_be_a64_emit_jump_to_bref(src_bid, def_bref, next_bid, air_fn, ctx, __th_2)
    }
}

/// Construct a `bcond`, `cbz`/`cbnz`, or `tbz`/`tbnz` branch instruction depending on `zreg`.
pub fn xa_be_a64_mk_cond_br(cc: Val, zreg: Val, lbl: Val) -> Val {
    if zreg.is_none() {
        vec![sym("bcond"), cc, lbl]
    } else if pairp(zreg) {
        vec![(if (cc == "eq") { sym("tbz") } else { sym("tbnz") }), head(zreg), tail(zreg), lbl]
    } else {
        vec![(if (cc == "eq") { sym("cbz") } else { sym("cbnz") }), zreg, lbl]
    }
}

/// Emit a conditional branch (`bcond`/`cbz`/`tbz`) with fallthrough optimization and minimal edge-copy blocks.
pub fn xa_be_a64_emit_cond_br_core(cc: Val, zreg: Val, bid: Val, tbref0: Val, fbref0: Val, next_bid: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let blk_lbl_map = al_at(ctx, 6);
    let bmap = al_at(ctx, 7);
    let bjoin_m = al_at(ctx, 9);
    let tbref = (if bjoin_m.is_none() { tbref0 } else { xa_be_a64_resolve_bref(tbref0, bjoin_m, 6) });
    let fbref = (if bjoin_m.is_none() { fbref0 } else { xa_be_a64_resolve_bref(fbref0, bjoin_m, 6) });
    let tbid = bmap.get(xa_air_v_op_arg1(tbref));
    let fbid = bmap.get(xa_air_v_op_arg1(fbref));
    let tlbl = xa_be_a64_block_label(blk_lbl_map, tbid);
    let flbl = xa_be_a64_block_label(blk_lbl_map, fbid);
    let tmovs = xa_be_a64_bref_edge_movs(tbref, air_fn, ctx);
    let fmovs = xa_be_a64_bref_edge_movs(fbref, air_fn, ctx);
    let tec_p = al_or(xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(tbref)), || pairp(tmovs));
    let fec_p = al_or(xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(fbref)), || pairp(fmovs));
    let inv_cc = xa_be_a64_invert_cc(cc);
    if ((!al_truthy(&(tec_p))) && (!al_truthy(&(fec_p)))) {
        if ((!next_bid.is_none()) && (fbid == next_bid)) {
            xa_be_a64_emit(xa_be_a64_mk_cond_br(cc, zreg, tlbl), st)
        } else if ((!next_bid.is_none()) && (tbid == next_bid)) {
            xa_be_a64_emit(xa_be_a64_mk_cond_br(inv_cc, zreg, flbl), st)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit(xa_be_a64_mk_cond_br(cc, zreg, tlbl), __th_1);
            xa_be_a64_emit(vec![sym("b"), flbl], __th_2)
        }
    } else if (al_truthy(&(tec_p)) && (!al_truthy(&(fec_p)))) {
        let st1 = {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit(xa_be_a64_mk_cond_br(inv_cc, zreg, flbl), __th_1);
            xa_be_a64_emit_edge_copies_movs(tmovs, tbref, air_fn, ctx, __th_2)
        };
        if ((!next_bid.is_none()) && (tbid == next_bid)) {
            st1
        } else {
            xa_be_a64_emit(vec![sym("b"), tlbl], st1)
        }
    } else if ((!al_truthy(&(tec_p))) && al_truthy(&(fec_p))) {
        let st1 = {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit(xa_be_a64_mk_cond_br(cc, zreg, tlbl), __th_1);
            xa_be_a64_emit_edge_copies_movs(fmovs, fbref, air_fn, ctx, __th_2)
        };
        if ((!next_bid.is_none()) && (fbid == next_bid)) {
            st1
        } else {
            xa_be_a64_emit(vec![sym("b"), flbl], st1)
        }
    } else {
        let lf_r = xa_be_a64_new_lbl(".Lbrf_", st);
        let lf = head(lf_r);
        let st1 = {
            let __th_1 = tail(lf_r);
            let __th_2 = xa_be_a64_emit(xa_be_a64_mk_cond_br(inv_cc, zreg, lf), __th_1);
            let __th_3 = xa_be_a64_emit_edge_copies_movs(tmovs, tbref, air_fn, ctx, __th_2);
            let __th_4 = xa_be_a64_emit(vec![sym("b"), tlbl], __th_3);
            let __th_5 = xa_be_a64_emit(vec![sym("lbl"), lf], __th_4);
            xa_be_a64_emit_edge_copies_movs(fmovs, fbref, air_fn, ctx, __th_5)
        };
        if ((!next_bid.is_none()) && (fbid == next_bid)) {
            st1
        } else {
            xa_be_a64_emit(vec![sym("b"), flbl], st1)
        }
    }
}

/// Emit a flag-based conditional branch (`bcond`) with edge copies and fallthrough handling.
pub fn xa_be_a64_emit_cc_br(cc: Val, bid: Val, tbref: Val, fbref: Val, next_bid: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    xa_be_a64_emit_cond_br_core(cc, None, bid, tbref, fbref, next_bid, air_fn, ctx, st)
}

/// Emit a zero-test (`cbz`/`cbnz`) or bit-test (`tbz`/`tbnz`) conditional branch with edge copies.
pub fn xa_be_a64_emit_z_br(cc: Val, zreg: Val, bid: Val, tbref: Val, fbref: Val, next_bid: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    xa_be_a64_emit_cond_br_core(cc, zreg, bid, tbref, fbref, next_bid, air_fn, ctx, st)
}

/// Emit the 2-branch NZCV sequence required for compound AArch64 float predicates (`ueq`, `one`) after `fcmp-d`.
pub fn xa_be_a64_emit_fcmp2_br(pred: Val, bid: Val, tbref0: Val, fbref0: Val, next_bid: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let blk_lbl_map = al_at(ctx, 6);
    let bmap = al_at(ctx, 7);
    let bjoin_m = al_at(ctx, 9);
    let tbref = (if bjoin_m.is_none() { tbref0 } else { xa_be_a64_resolve_bref(tbref0, bjoin_m, 6) });
    let fbref = (if bjoin_m.is_none() { fbref0 } else { xa_be_a64_resolve_bref(fbref0, bjoin_m, 6) });
    let tbid = bmap.get(xa_air_v_op_arg1(tbref));
    let fbid = bmap.get(xa_air_v_op_arg1(fbref));
    let tlbl = xa_be_a64_block_label(blk_lbl_map, tbid);
    let flbl = xa_be_a64_block_label(blk_lbl_map, fbid);
    let tmovs = xa_be_a64_bref_edge_movs(tbref, air_fn, ctx);
    let fmovs = xa_be_a64_bref_edge_movs(fbref, air_fn, ctx);
    let tec_p = al_or(xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(tbref)), || pairp(tmovs));
    let fec_p = al_or(xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(fbref)), || pairp(fmovs));
    let tr_r = (if al_truthy(&(tec_p)) { xa_be_a64_new_lbl(".Lft_", st) } else { cons(tlbl, st) });
    let t_edge = head(tr_r);
    let fr_r = if al_truthy(&(fec_p)) {
        xa_be_a64_new_lbl(".Lff_", tail(tr_r))
    } else {
        cons(flbl, tail(tr_r))
    };
    let f_edge = head(fr_r);
    let s0 = tail(fr_r);
    let s1 = if (pred == "ueq") {
        {
            let __th_1 = s0;
            let __th_2 = xa_be_a64_emit(vec![sym("bcond"), "eq", t_edge], __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("bcond"), "vs", t_edge], __th_2);
            xa_be_a64_emit(vec![sym("b"), f_edge], __th_3)
        }
    } else {
        {
            let __th_1 = s0;
            let __th_2 = xa_be_a64_emit(vec![sym("bcond"), "mi", t_edge], __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("bcond"), "gt", t_edge], __th_2);
            xa_be_a64_emit(vec![sym("b"), f_edge], __th_3)
        }
    };
    let s2 = if al_truthy(&(tec_p)) {
        {
            let st1 = {
                let __th_1 = s1;
                let __th_2 = xa_be_a64_emit(vec![sym("lbl"), t_edge], __th_1);
                xa_be_a64_emit_edge_copies_movs(tmovs, tbref, air_fn, ctx, __th_2)
            };
            if ((!next_bid.is_none()) && (tbid == next_bid) && (!al_truthy(&(fec_p)))) {
                st1
            } else {
                xa_be_a64_emit(vec![sym("b"), tlbl], st1)
            }
        }
    } else {
        s1
    };
    if al_truthy(&(fec_p)) {
        let st2 = {
            let __th_1 = s2;
            let __th_2 = xa_be_a64_emit(vec![sym("lbl"), f_edge], __th_1);
            xa_be_a64_emit_edge_copies_movs(fmovs, fbref, air_fn, ctx, __th_2)
        };
        if ((!next_bid.is_none()) && (fbid == next_bid)) {
            st2
        } else {
            xa_be_a64_emit(vec![sym("b"), flbl], st2)
        }
    } else {
        s2
    }
}

/// Count vreg uses inside a `blk-ref` or `sw-arm` argument list without worklist consing.
// local
fn xa_be_a64_count_bargs(ops: Val, m: Val) -> Val {
    if ops.is_none() {
        m
    } else {
        let op = head(ops);
        if al_eq(xa_air_v_op_tag(op), sym("var")) {
            let vn = xa_air_v_op_arg1(op);
            let cnt = m.get(vn);
            xa_be_a64_count_bargs(tail(ops), map_put(m, vn, (if cnt.is_none() { 1 } else { al_wrap((cnt + 1)) })))
        } else {
            xa_be_a64_count_bargs(tail(ops), m)
        }
    }
}

/// Direct traversal counting vreg uses across operands, block refs, and switch arms.
pub fn xa_be_a64_count_ops_wl(wl: Val, m: Val) -> Val {
    if wl.is_none() {
        m
    } else {
        let op = head(wl);
        let rest = tail(wl);
        let tag = xa_air_v_op_tag(op);
        if al_eq(tag, sym("var")) {
            let vn = xa_air_v_op_arg1(op);
            let cnt = m.get(vn);
            xa_be_a64_count_ops_wl(rest, map_put(m, vn, (if cnt.is_none() { 1 } else { al_wrap((cnt + 1)) })))
        } else if al_eq(tag, sym("blk-ref")) {
            xa_be_a64_count_ops_wl(rest, xa_be_a64_count_bargs(xa_air_v_op_arg2(op), m))
        } else if al_eq(tag, sym("sw-arm")) {
            xa_be_a64_count_ops_wl(rest, xa_be_a64_count_bargs(xa_air_v_op_arg2(xa_air_v_op_arg2(op)), m))
        } else {
            xa_be_a64_count_ops_wl(rest, m)
        }
    }
}

/// Accumulate vreg use counts across all instructions in a block.
pub fn xa_be_a64_count_insts_uses(insts: Val, i: Val, n: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        xa_be_a64_count_insts_uses(insts, al_wrap((i + 1)), n, xa_be_a64_count_ops_wl(xa_air_inst_args(ins), m))
    }
}

/// Compute per-vreg use counts across a function to enable `tbz`/`tst`/`cbz`/compare+branch fusion.
pub fn xa_be_a64_count_fn_uses_blks(blks: Val, i: Val, n: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let blk = xa_air_v_blk_at(blks, i);
        let insts = xa_air_blk_insts(blk);
        let m1 = xa_be_a64_count_insts_uses(insts, 0, xa_air_v_ninsts(insts), m);
        let tm = xa_air_blk_term(blk);
        let m2 = (if tm.is_none() { m1 } else { xa_be_a64_count_ops_wl(xa_air_term_args(tm), m1) });
        xa_be_a64_count_fn_uses_blks(blks, al_wrap((i + 1)), n, m2)
    }
}

/// Find the bit index `k` of a power-of-two unsigned integer, or nil if not a single set bit.
pub fn xa_be_a64_pow2_bit_loop(u: Val, k: Val) -> Val {
    if (k >= 64) {
        None
    } else if (u == 1) {
        k
    } else if (al_mod(u, 2) == 1) {
        None
    } else {
        xa_be_a64_pow2_bit_loop(al_div(u, 2), al_wrap((k + 1)))
    }
}

/// Return the bit position `0..63` if an integer constant is a single power of two (eligible for `tbz`/`tbnz`), else nil.
pub fn xa_be_a64_pow2_bit(val: Val) -> Val {
    if ((!numberp(val)) || f64p(val)) {
        None
    } else {
        let u = al_mod(val, 18446744073709551616i128);
        if (u <= 0) {
            None
        } else {
            xa_be_a64_pow2_bit_loop(u, 0)
        }
    }
}

/// Map an AIR integer type (`i8`/`i16`/`i32`/`i64`) to its bit width for masking and bit-test fusion guards.
pub fn xa_be_a64_type_bit_width(ty: Val) -> Val {
    let s = ty.to_string();
    if (s == "i8") {
        8
    } else if (s == "i16") {
        16
    } else if (s == "i32") {
        32
    } else {
        64
    }
}

/// Pattern-match `m = l.and x, (1<<k); c = l.eq/ne m, (0|1<<k); br c` for 3-op fusion into a single `tbz`/`tbnz`.
pub fn xa_be_a64_bref_var_count_loop(cname: Val, ops: Val, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else {
        let op = head(ops);
        xa_be_a64_bref_var_count_loop(cname, tail(ops), if (al_eq(xa_air_v_op_tag(op), sym("var")) && (xa_air_v_op_arg1(op) == cname)) {
            al_wrap((acc + 1))
        } else {
            acc
        })
    }
}

/// Check that substituting an integer constant for `cname` in edge arguments never feeds a `val`-typed block parameter.
pub fn xa_be_a64_bref_subst_safe_loop(cname: Val, bparams: Val, ops: Val) -> Val {
    if (bparams.is_none() || ops.is_none()) {
        true
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) &&
        (xa_air_v_op_arg1(head(ops)) == cname) &&
        al_truthy(&(xa_air_v_type_is_p(xa_air_v_param_type(head(bparams)), "val")))) {
        None
    } else {
        xa_be_a64_bref_subst_safe_loop(cname, tail(bparams), tail(ops))
    }
}

/// Check whether replacing condition variable `cname` with a boolean immediate in `bref` is type-safe for its target block.
pub fn xa_be_a64_bref_subst_safe_p(cname: Val, bref: Val, air_fn: Val, bmap: Val) -> Val {
    let bname = xa_air_v_op_arg1(bref);
    let bargs = xa_air_v_op_arg2(bref);
    if bargs.is_none() {
        true
    } else {
        let dst_bid = bmap.get(bname);
        let dblk = xa_air_v_blk_at(xa_air_fn_blocks(air_fn), dst_bid);
        xa_be_a64_bref_subst_safe_loop(cname, xa_air_blk_params(dblk), bargs)
    }
}

/// Replace every variable reference to `cname` in an edge argument list with `(imm-i imm-val)`.
pub fn xa_be_a64_bref_subst_args(cname: Val, imm_val: Val, ops: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let op = head(ops);
        xa_be_a64_bref_subst_args(cname, imm_val, tail(ops), cons(
            if (al_eq(xa_air_v_op_tag(op), sym("var")) && (xa_air_v_op_arg1(op) == cname)) {
                vec![sym("imm-i"), imm_val]
            } else {
                op
            },
            acc
        ))
    }
}

/// Check whether `cname` appears anywhere in a block reference's argument list without allocating.
// local
fn xa_be_a64_bref_has_var_p(cname: Val, ops: Val) -> Val {
    if ops.is_none() {
        None
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) && (xa_air_v_op_arg1(head(ops)) == cname)) {
        true
    } else {
        xa_be_a64_bref_has_var_p(cname, tail(ops))
    }
}

/// Substitute known branch condition value `imm-val` for `cname` inside a block reference's arguments.
pub fn xa_be_a64_bref_subst(cname: Val, imm_val: Val, bref: Val) -> Val {
    let bargs = xa_air_v_op_arg2(bref);
    if (bargs.is_none() || (!(al_truthy(&(xa_be_a64_bref_has_var_p(cname, bargs)))))) {
        bref
    } else {
        vec![sym("blk-ref"), xa_air_v_op_arg1(bref), xa_be_a64_bref_subst_args(cname, imm_val, bargs, None)]
    }
}

/// Verify that condition variable `cname` is consumed only by this `br` (plus type-safe edge-arg uses that can be substituted).
pub fn xa_be_a64_br_cond_only_in_term_p(cname: Val, targs: Val, use_cnt_m: Val, air_fn: Val, bmap: Val, from_bjoin_p: Val) -> Val {
    let uc = xa_be_a64_use_cnt_get(use_cnt_m, cname);
    let tbref = nth(1, targs);
    let fbref = nth(2, targs);
    let nt = if al_truthy(&(from_bjoin_p)) {
        0
    } else {
        xa_be_a64_bref_var_count_loop(cname, xa_air_v_op_arg2(tbref), 0)
    };
    let nf = if al_truthy(&(from_bjoin_p)) {
        0
    } else {
        xa_be_a64_bref_var_count_loop(cname, xa_air_v_op_arg2(fbref), 0)
    };
    let ne = al_wrap((nt + nf));
    if (!uc.is_none()) {
        if (uc == al_wrap((1 + ne))) {
            if (ne == 0) {
                true
            } else {
                if (!air_fn.is_none()) {
                    if al_truthy(&(xa_be_a64_bref_subst_safe_p(cname, tbref, air_fn, bmap))) {
                        xa_be_a64_bref_subst_safe_p(cname, fbref, air_fn, bmap)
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

/// Pattern-match `l.and x, (1 << bit)` + `l.eq`/`l.ne 0|mask` + `br` for fusion into AArch64 `tbz`/`tbnz`, or nil.
pub fn xa_be_a64_match_tbz_br_ex(insts: Val, ni: Val, term: Val, use_cnt_m: Val, air_fn: Val, bmap: Val, from_bjoin_p: Val) -> Val {
    if ((ni < 2) || term.is_none() || (!(xa_be_a64_op_str(xa_air_term_op(term)) == "br"))) {
        None
    } else {
        let targs = xa_air_term_args(term);
        if (targs.is_none() || (!(al_eq(xa_air_v_op_tag(head(targs)), sym("var"))))) {
            None
        } else {
            let cname = xa_air_v_op_arg1(head(targs));
            let last_ins = xa_air_v_inst_at(insts, al_wrap((ni - 1)));
            let lop = xa_be_a64_op_str(xa_air_inst_op(last_ins));
            let ldsts = xa_air_inst_dsts(last_ins);
            if ((!((lop == "l.eq") || (lop == "l.ne"))) ||
                (!pairp(ldsts)) ||
                (!tail(ldsts).is_none()) ||
                (!(xa_air_v_dst_name(head(ldsts)) == cname)) ||
                (!(al_truthy(&(xa_be_a64_br_cond_only_in_term_p(cname, targs, use_cnt_m, air_fn, bmap, from_bjoin_p)))))) {
                None
            } else {
                let prev_ins = xa_air_v_inst_at(insts, al_wrap((ni - 2)));
                let pop = xa_be_a64_op_str(xa_air_inst_op(prev_ins));
                let pdsts = xa_air_inst_dsts(prev_ins);
                if ((!(pop == "l.and")) || (!pairp(pdsts)) || (!tail(pdsts).is_none())) {
                    None
                } else {
                    let mname = xa_air_v_dst_name(head(pdsts));
                    let muc = xa_be_a64_use_cnt_get(use_cnt_m, mname);
                    let largs = xa_air_inst_args(last_ins);
                    let la0 = nth(0, largs);
                    let la1 = nth(1, largs);
                    let cmp_val = (if (al_eq(xa_air_v_op_tag(la0), sym("var")) &&
                        (xa_air_v_op_arg1(la0) == mname) &&
                        al_eq(xa_air_v_op_tag(la1), sym("imm-i"))) { xa_air_v_op_arg1(la1) } else { (if (al_eq(xa_air_v_op_tag(la1), sym("var")) &&
                        (xa_air_v_op_arg1(la1) == mname) &&
                        al_eq(xa_air_v_op_tag(la0), sym("imm-i"))) { xa_air_v_op_arg1(la0) } else { None }) });
                    if (muc.is_none() || (!(muc == 1)) || cmp_val.is_none() || (!numberp(cmp_val)) || f64p(cmp_val)) {
                        None
                    } else {
                        let pargs = xa_air_inst_args(prev_ins);
                        let pa0 = nth(0, pargs);
                        let pa1 = nth(1, pargs);
                        let b0 = if al_eq(xa_air_v_op_tag(pa1), sym("imm-i")) {
                            xa_be_a64_pow2_bit(xa_air_v_op_arg1(pa1))
                        } else {
                            None
                        };
                        let b1 = if (b0.is_none() && al_eq(xa_air_v_op_tag(pa0), sym("imm-i"))) {
                            xa_be_a64_pow2_bit(xa_air_v_op_arg1(pa0))
                        } else {
                            None
                        };
                        let bit = (if (!b0.is_none()) { b0 } else { b1 });
                        let mask_val = (if (!b0.is_none()) { xa_air_v_op_arg1(pa1) } else { (if (!b1.is_none()) { xa_air_v_op_arg1(pa0) } else { None }) });
                        let src_op = (if (!b0.is_none()) { pa0 } else { pa1 });
                        let bw = xa_be_a64_type_bit_width(xa_air_v_dst_type(head(pdsts)));
                        if (bit.is_none() || (bit >= bw)) {
                            None
                        } else {
                            let wmod = {
                                match bw {
                                    8 => {
                                        256
                                    }
                                    16 => {
                                        65536
                                    }
                                    32 => {
                                        4294967296
                                    }
                                    _ => {
                                        18446744073709551616i128
                                    }
                                }
                            };
                            let ucmp = al_mod(cmp_val, wmod);
                            let umsk = al_mod(mask_val, wmod);
                            if (ucmp == 0) {
                                vec![(if (lop == "l.eq") { "eq" } else { "ne" }), src_op, bit]
                            } else if (ucmp == umsk) {
                                vec![(if (lop == "l.eq") { "ne" } else { "eq" }), src_op, bit]
                            } else {
                                None
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Match a `tbz`/`tbnz`-fusible bit test and branch without edge-argument substitution context.
pub fn xa_be_a64_match_tbz_br(insts: Val, ni: Val, term: Val, use_cnt_m: Val) -> Val {
    xa_be_a64_match_tbz_br_ex(insts, ni, term, use_cnt_m, None, None, None)
}

/// Lower a matched single-bit mask+compare+branch directly into `tbz`/`tbnz`.
pub fn xa_be_a64_lower_tbz_br(cc: Val, src_op: Val, bit: Val, bid: Val, term: Val, next_bid: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let targs = xa_air_term_args(term);
    let cname = xa_air_v_op_arg1(head(targs));
    let tbref = xa_be_a64_bref_subst(cname, 1, nth(1, targs));
    let fbref = xa_be_a64_bref_subst(cname, 0, nth(2, targs));
    let data_map = al_at(ctx, 1);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let fr = al_at(ctx, 4);
    let sg = if al_eq(xa_air_v_op_tag(src_op), sym("var")) {
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(src_op), loc_map, vmap, fr))
    } else {
        -1
    };
    let treg = (if (sg >= 0) { sg } else { 16 });
    let st1 = if (sg >= 0) {
        st
    } else {
        xa_be_a64_load_op_gpr(src_op, 16, loc_map, vmap, fr, None, data_map, st)
    };
    xa_be_a64_emit_z_br(cc, cons(treg, bit), bid, tbref, fbref, next_bid, air_fn, ctx, st1)
}

/// Pattern-match `m = l.and x, mask; c = l.eq/ne m, 0; br c` for fusion into `tst-bm`/`tst-r` + `bcond`.
pub fn xa_be_a64_match_tst_br_ex(insts: Val, ni: Val, term: Val, use_cnt_m: Val, ctx: Val, air_fn: Val, from_bjoin_p: Val) -> Val {
    if ((ni < 2) || term.is_none() || (!(xa_be_a64_op_str(xa_air_term_op(term)) == "br"))) {
        None
    } else {
        let targs = xa_air_term_args(term);
        if (targs.is_none() || (!(al_eq(xa_air_v_op_tag(head(targs)), sym("var"))))) {
            None
        } else {
            let cname = xa_air_v_op_arg1(head(targs));
            let last_ins = xa_air_v_inst_at(insts, al_wrap((ni - 1)));
            let lop = xa_be_a64_op_str(xa_air_inst_op(last_ins));
            let ldsts = xa_air_inst_dsts(last_ins);
            if ((!((lop == "l.eq") || (lop == "l.ne"))) ||
                (!pairp(ldsts)) ||
                (!tail(ldsts).is_none()) ||
                (!(xa_air_v_dst_name(head(ldsts)) == cname)) ||
                (!(al_truthy(&(xa_be_a64_br_cond_only_in_term_p(cname, targs, use_cnt_m, air_fn, al_at(ctx, 7), from_bjoin_p)))))) {
                None
            } else {
                let prev_ins = xa_air_v_inst_at(insts, al_wrap((ni - 2)));
                let pop = xa_be_a64_op_str(xa_air_inst_op(prev_ins));
                let pdsts = xa_air_inst_dsts(prev_ins);
                if ((!(pop == "l.and")) || (!pairp(pdsts)) || (!tail(pdsts).is_none())) {
                    None
                } else {
                    let mname = xa_air_v_dst_name(head(pdsts));
                    let muc = xa_be_a64_use_cnt_get(use_cnt_m, mname);
                    let largs = xa_air_inst_args(last_ins);
                    let la0 = nth(0, largs);
                    let la1 = nth(1, largs);
                    let z_p = (
                        (
                            al_eq(xa_air_v_op_tag(la0), sym("var")) &&
                            (
                                (xa_air_v_op_arg1(la0) == mname) &&
                                (al_eq(xa_air_v_op_tag(la1), sym("imm-i")) && (xa_air_v_op_arg1(la1) == 0))
                            )
                        ) ||
                        (
                            al_eq(xa_air_v_op_tag(la1), sym("var")) &&
                            (
                                (xa_air_v_op_arg1(la1) == mname) &&
                                (al_eq(xa_air_v_op_tag(la0), sym("imm-i")) && (xa_air_v_op_arg1(la0) == 0))
                            )
                        )
                    );
                    if (muc.is_none() || (!(muc == 1)) || (!al_truthy(&(z_p)))) {
                        None
                    } else {
                        let pargs = xa_air_inst_args(prev_ins);
                        let pa0 = nth(0, pargs);
                        let pa1 = nth(1, pargs);
                        let cc = (if (lop == "l.eq") { "eq" } else { "ne" });
                        let bw = xa_be_a64_type_bit_width(xa_air_v_dst_type(head(pdsts)));
                        let wmod = {
                            match bw {
                                8 => {
                                    256
                                }
                                16 => {
                                    65536
                                }
                                32 => {
                                    4294967296
                                }
                                _ => {
                                    18446744073709551616i128
                                }
                            }
                        };
                        let i1_p = (
                            al_eq(xa_air_v_op_tag(pa1), sym("imm-i")) &&
                            (numberp(xa_air_v_op_arg1(pa1)) && (!f64p(xa_air_v_op_arg1(pa1))))
                        );
                        let i0_p = (
                            (!al_truthy(&(i1_p))) &&
                            (
                                al_eq(xa_air_v_op_tag(pa0), sym("imm-i")) &&
                                (numberp(xa_air_v_op_arg1(pa0)) && (!f64p(xa_air_v_op_arg1(pa0))))
                            )
                        );
                        let src_op = (if al_truthy(&(i1_p)) { pa0 } else { (if al_truthy(&(i0_p)) { pa1 } else { None }) });
                        let raw_mask = (if al_truthy(&(i1_p)) { xa_air_v_op_arg1(pa1) } else { (if al_truthy(&(i0_p)) { xa_air_v_op_arg1(pa0) } else { None }) });
                        let umsk = (if raw_mask.is_none() { None } else { al_mod(raw_mask, wmod) });
                        let bm = (if (umsk.is_none() || (umsk == 0)) { None } else { xa_be_a64_encode_bitmask(umsk) });
                        if (!bm.is_none()) {
                            vec![sym("bm"), cc, src_op, bm]
                        } else if (bw == 64) {
                            let loc_map = al_at(ctx, 2);
                            let vmap = al_at(ctx, 3);
                            let fr = al_at(ctx, 4);
                            let g0 = if al_eq(xa_air_v_op_tag(pa0), sym("var")) {
                                xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(pa0), loc_map, vmap, fr))
                            } else {
                                -1
                            };
                            let g1 = if al_eq(xa_air_v_op_tag(pa1), sym("var")) {
                                xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(pa1), loc_map, vmap, fr))
                            } else {
                                -1
                            };
                            if ((g0 >= 0) || (g1 >= 0) || al_truthy(&(i0_p)) || al_truthy(&(i1_p))) {
                                vec![sym("rr"), cc, pa0, pa1, g0, g1]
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
}

/// Match a `tst-bm`/`tst-r`-fusible mask test and branch without edge-argument substitution context.
pub fn xa_be_a64_match_tst_br(insts: Val, ni: Val, term: Val, use_cnt_m: Val, ctx: Val) -> Val {
    xa_be_a64_match_tst_br_ex(insts, ni, term, use_cnt_m, ctx, None, None)
}

/// Lower a matched bitmask-test+branch into `tst-bm`/`tst-bm0`/`tst-r` followed by conditional branch.
pub fn xa_be_a64_lower_tst_br(m: Val, bid: Val, term: Val, next_bid: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let kind = nth(0, m);
    let cc = nth(1, m);
    let targs = xa_air_term_args(term);
    let cname = xa_air_v_op_arg1(head(targs));
    let tbref = xa_be_a64_bref_subst(cname, 1, nth(1, targs));
    let fbref = xa_be_a64_bref_subst(cname, 0, nth(2, targs));
    let data_map = al_at(ctx, 1);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let fr = al_at(ctx, 4);
    if al_eq(kind, sym("bm")) {
        let src_op = nth(2, m);
        let bm = nth(3, m);
        let sg = if al_eq(xa_air_v_op_tag(src_op), sym("var")) {
            xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(src_op), loc_map, vmap, fr))
        } else {
            -1
        };
        let r0 = (if (sg >= 0) { sg } else { 16 });
        let st1 = if (sg >= 0) {
            st
        } else {
            xa_be_a64_load_op_gpr(src_op, 16, loc_map, vmap, fr, None, data_map, st)
        };
        let top = (if (nth(0, bm) == 1) { sym("tst-bm") } else { sym("tst-bm0") });
        let st2 = xa_be_a64_emit(vec![top, r0, nth(1, bm), nth(2, bm)], st1);
        xa_be_a64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, st2)
    } else {
        let pa0 = nth(2, m);
        let pa1 = nth(3, m);
        let g0 = nth(4, m);
        let g1 = nth(5, m);
        if (g0 >= 0) {
            let r1 = (if (g1 >= 0) { g1 } else { 17 });
            let __th_1 = if (g1 >= 0) {
                st
            } else {
                xa_be_a64_load_op_gpr(pa1, 17, loc_map, vmap, fr, None, data_map, st)
            };
            let __th_2 = xa_be_a64_emit(vec![sym("tst-r"), g0, r1], __th_1);
            xa_be_a64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, __th_2)
        } else if (g1 >= 0) {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(pa0, 16, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("tst-r"), 16, g1], __th_2);
            xa_be_a64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, __th_3)
        } else if al_eq(xa_air_v_op_tag(pa1), sym("imm-i")) {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(pa0, 16, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_a64_load_op_gpr(pa1, 17, loc_map, vmap, fr, None, data_map, __th_2);
            let __th_4 = xa_be_a64_emit(vec![sym("tst-r"), 16, 17], __th_3);
            xa_be_a64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, __th_4)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(pa1, 16, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_a64_load_op_gpr(pa0, 17, loc_map, vmap, fr, None, data_map, __th_2);
            let __th_4 = xa_be_a64_emit(vec![sym("tst-r"), 16, 17], __th_3);
            xa_be_a64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, __th_4)
        }
    }
}

/// Check if a block's `br` consumes a single-use flag from the immediately preceding cmp/fcmp/ovf instruction.
pub fn xa_be_a64_fusible_br_p_ex(insts: Val, ni: Val, term: Val, use_cnt_m: Val, air_fn: Val, bmap: Val, from_bjoin_p: Val) -> Val {
    if ((ni <= 0) || term.is_none() || (!(xa_be_a64_op_str(xa_air_term_op(term)) == "br"))) {
        None
    } else {
        let targs = xa_air_term_args(term);
        if (targs.is_none() || (!(al_eq(xa_air_v_op_tag(head(targs)), sym("var"))))) {
            None
        } else {
            let cname = xa_air_v_op_arg1(head(targs));
            let last_ins = xa_air_v_inst_at(insts, al_wrap((ni - 1)));
            let lop = xa_be_a64_op_str(xa_air_inst_op(last_ins));
            let ldsts = xa_air_inst_dsts(last_ins);
            if (al_truthy(&(xa_be_a64_cmp_op_p(lop))) || (lop == "l.fcmp")) {
                if pairp(ldsts) {
                    if tail(ldsts).is_none() {
                        if (xa_air_v_dst_name(head(ldsts)) == cname) {
                            xa_be_a64_br_cond_only_in_term_p(cname, targs, use_cnt_m, air_fn, bmap, from_bjoin_p)
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else if ((lop == "l.add.ovf") ||
                (lop == "l.sub.ovf") ||
                (lop == "l.mul.ovf") ||
                (lop == "l.add.c") ||
                (lop == "l.sub.c")) {
                if pairp(ldsts) {
                    if pairp(tail(ldsts)) {
                        if (xa_air_v_dst_name(nth(1, ldsts)) == cname) {
                            xa_be_a64_br_cond_only_in_term_p(cname, targs, use_cnt_m, air_fn, bmap, from_bjoin_p)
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
}

/// Check whether a block's `br` is fusible with the preceding compare/ovf instruction without edge-arg substitution.
pub fn xa_be_a64_fusible_br_p(insts: Val, ni: Val, term: Val, use_cnt_m: Val) -> Val {
    xa_be_a64_fusible_br_p_ex(insts, ni, term, use_cnt_m, None, None, None)
}

/// Return the non-zero operand when a comparison tests against immediate 0 (eligible for `cbz`/`cbnz` fusion).
pub fn xa_be_a64_cmp_zero_arg(op_a: Val, op_b: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(op_b), sym("imm-i")) && (xa_air_v_op_arg1(op_b) == 0)) {
        op_a
    } else if (al_eq(xa_air_v_op_tag(op_a), sym("imm-i")) && (xa_air_v_op_arg1(op_a) == 0)) {
        op_b
    } else {
        None
    }
}

/// Match 3-op `s = l.shl/l.shr/l.sar x, k; c = l.<cmp> y, s (or s, y); br c` for 1-insn shifted `cmp-r-<sh>` + `bcond`.
pub fn xa_be_a64_match_shift_cmp_br_ex(insts: Val, ni: Val, term: Val, use_cnt_m: Val, ctx: Val, air_fn: Val, from_bjoin_p: Val) -> Val {
    if ((ni < 2) || term.is_none() || (!(xa_be_a64_op_str(xa_air_term_op(term)) == "br"))) {
        None
    } else {
        let targs = xa_air_term_args(term);
        if (targs.is_none() || (!(al_eq(xa_air_v_op_tag(head(targs)), sym("var"))))) {
            None
        } else {
            let cname = xa_air_v_op_arg1(head(targs));
            let last_ins = xa_air_v_inst_at(insts, al_wrap((ni - 1)));
            let lop = xa_be_a64_op_str(xa_air_inst_op(last_ins));
            let ldsts = xa_air_inst_dsts(last_ins);
            if ((!al_truthy(&(xa_be_a64_cmp_op_p(lop)))) ||
                (!pairp(ldsts)) ||
                (!tail(ldsts).is_none()) ||
                (!(xa_air_v_dst_name(head(ldsts)) == cname)) ||
                (!(al_truthy(&(xa_be_a64_br_cond_only_in_term_p(cname, targs, use_cnt_m, air_fn, al_at(ctx, 7), from_bjoin_p)))))) {
                None
            } else {
                let prev_ins = xa_air_v_inst_at(insts, al_wrap((ni - 2)));
                let pop = xa_be_a64_op_str(xa_air_inst_op(prev_ins));
                let pdsts = xa_air_inst_dsts(prev_ins);
                if ((!((pop == "l.shl") || (pop == "l.shr") || (pop == "l.sar"))) ||
                    (!pairp(pdsts)) ||
                    (!tail(pdsts).is_none()) ||
                    (!al_truthy(&(xa_be_a64_ty64_p(xa_air_v_dst_type(head(pdsts))))))) {
                    None
                } else {
                    let sname = xa_air_v_dst_name(head(pdsts));
                    let suc = xa_be_a64_use_cnt_get(use_cnt_m, sname);
                    let pargs = xa_air_inst_args(prev_ins);
                    let sh_op = nth(1, pargs);
                    if (suc.is_none() ||
                        (!(suc == 1)) ||
                        (!(al_eq(xa_air_v_op_tag(sh_op), sym("imm-i")))) ||
                        (!numberp(xa_air_v_op_arg1(sh_op))) ||
                        f64p(xa_air_v_op_arg1(sh_op))) {
                        None
                    } else {
                        let cnt = al_mod(xa_air_v_op_arg1(sh_op), 64);
                        let largs = xa_air_inst_args(last_ins);
                        let la0 = nth(0, largs);
                        let la1 = nth(1, largs);
                        let rhs_m = (al_eq(xa_air_v_op_tag(la1), sym("var")) && (xa_air_v_op_arg1(la1) == sname));
                        let lhs_m = (
                            (!al_truthy(&(rhs_m))) &&
                            (al_eq(xa_air_v_op_tag(la0), sym("var")) && (xa_air_v_op_arg1(la0) == sname))
                        );
                        if ((cnt == 0) || (!(al_truthy(&(rhs_m)) || al_truthy(&(lhs_m))))) {
                            None
                        } else {
                            let other_op = (if al_truthy(&(rhs_m)) { la0 } else { la1 });
                            let src_op = nth(0, pargs);
                            let cc0 = xa_be_a64_cmp_op_cc(lop);
                            let cc = (if al_truthy(&(lhs_m)) { xa_be_a64_swap_cc(cc0) } else { cc0 });
                            if (cc.is_none() || (!(al_eq(xa_air_v_op_tag(other_op), sym("var"))))) {
                                None
                            } else {
                                let loc_map = al_at(ctx, 2);
                                let vmap = al_at(ctx, 3);
                                let fr = al_at(ctx, 4);
                                let og = xa_be_a64_op_gpr_reg(other_op, loc_map, vmap, fr);
                                let sg = xa_be_a64_op_gpr_reg(src_op, loc_map, vmap, fr);
                                if ((og < 0) && (sg < 0)) {
                                    None
                                } else {
                                    let cop = (if (pop == "l.shl") { sym("cmp-r-lsl") } else { (if (pop == "l.shr") { sym("cmp-r-lsr") } else { sym("cmp-r-asr") }) });
                                    vec![cop, cc, other_op, og, src_op, sg, cnt]
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Lower a matched shift + compare + branch into one shifted `cmp-r-lsl`/`lsr`/`asr` followed by `bcond`.
pub fn xa_be_a64_lower_shift_cmp_br(m: Val, bid: Val, term: Val, next_bid: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let cop = nth(0, m);
    let cc = nth(1, m);
    let other_op = nth(2, m);
    let og = nth(3, m);
    let src_op = nth(4, m);
    let sg = nth(5, m);
    let cnt = nth(6, m);
    let targs = xa_air_term_args(term);
    let cname = xa_air_v_op_arg1(head(targs));
    let tbref = xa_be_a64_bref_subst(cname, 1, nth(1, targs));
    let fbref = xa_be_a64_bref_subst(cname, 0, nth(2, targs));
    let data_map = al_at(ctx, 1);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let fr = al_at(ctx, 4);
    let rn = (if (og >= 0) { og } else { 16 });
    let rm = (if (sg >= 0) { sg } else { 16 });
    let __th_1 = (if (og < 0) { xa_be_a64_load_op_gpr(other_op, 16, loc_map, vmap, fr, None, data_map, st) } else { (if (sg < 0) { xa_be_a64_load_op_gpr(src_op, 16, loc_map, vmap, fr, None, data_map, st) } else { st }) });
    let __th_2 = xa_be_a64_emit(vec![cop, rn, rm, cnt], __th_1);
    xa_be_a64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, __th_2)
}

/// Lower a fused compare/fcmp/ovf + `br` pair using `cbz`/`cbnz`, sign-bit `tbz`/`tbnz #63`, or direct NZCV `bcond` without `cset`.
pub fn xa_be_a64_lower_fused_br(bid: Val, last_ins: Val, term: Val, next_bid: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let lop = xa_be_a64_op_str(xa_air_inst_op(last_ins));
    let largs = xa_air_inst_args(last_ins);
    let ldsts = xa_air_inst_dsts(last_ins);
    let targs = xa_air_term_args(term);
    let cname = xa_air_v_op_arg1(head(targs));
    let tbref = xa_be_a64_bref_subst(cname, 1, nth(1, targs));
    let fbref = xa_be_a64_bref_subst(cname, 0, nth(2, targs));
    let data_map = al_at(ctx, 1);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let fr = al_at(ctx, 4);
    let valtbl = xa_air_fn_valtbl(air_fn);
    if al_truthy(&(xa_be_a64_cmp_op_p(lop))) {
        let la0 = nth(0, largs);
        let la1 = nth(1, largs);
        let zarg = (if ((lop == "l.eq") || (lop == "l.ne")) { {
            let za = xa_be_a64_cmp_zero_arg(la0, la1);
            if za.is_none() {
                None
            } else {
                cons(xa_be_a64_cmp_op_cc(lop), za)
            }
        } } else { (if ((lop == "l.ule") && al_eq(xa_air_v_op_tag(la1), sym("imm-i")) && (xa_air_v_op_arg1(la1) == 0)) { cons("eq", la0) } else { (if ((lop == "l.ugt") && al_eq(xa_air_v_op_tag(la1), sym("imm-i")) && (xa_air_v_op_arg1(la1) == 0)) { cons("ne", la0) } else { (if ((lop == "l.uge") && al_eq(xa_air_v_op_tag(la0), sym("imm-i")) && (xa_air_v_op_arg1(la0) == 0)) { cons("eq", la1) } else { (if ((lop == "l.ult") && al_eq(xa_air_v_op_tag(la0), sym("imm-i")) && (xa_air_v_op_arg1(la0) == 0)) { cons("ne", la1) } else { None }) }) }) }) });
        let sinfo = (if (!zarg.is_none()) { None } else { (if (((lop == "l.lt") || (lop == "l.ge")) &&
            al_eq(xa_air_v_op_tag(la1), sym("imm-i")) &&
            (xa_air_v_op_arg1(la1) == 0)) { cons((if (lop == "l.lt") { "ne" } else { "eq" }), la0) } else { (if (((lop == "l.gt") || (lop == "l.le")) &&
            al_eq(xa_air_v_op_tag(la0), sym("imm-i")) &&
            (xa_air_v_op_arg1(la0) == 0)) { cons((if (lop == "l.gt") { "ne" } else { "eq" }), la1) } else { None }) }) });
        let uinfo = (if ((!zarg.is_none()) || (!sinfo.is_none())) { None } else { (if (((lop == "l.ugt") || (lop == "l.ule")) &&
            al_eq(xa_air_v_op_tag(la1), sym("imm-i")) &&
            ((xa_air_v_op_type(la0, valtbl)).to_string() == "i64")) { {
            let k = xa_air_v_op_arg1(la1);
            if (k == 4294967295) {
                vec![(if (lop == "l.ugt") { "ne" } else { "eq" }), la0, 32]
            } else if (k == 65535) {
                vec![(if (lop == "l.ugt") { "ne" } else { "eq" }), la0, 16]
            } else if (k == 255) {
                vec![(if (lop == "l.ugt") { "ne" } else { "eq" }), la0, 8]
            } else {
                None
            }
        } } else { (if (((lop == "l.ult") || (lop == "l.uge")) &&
            al_eq(xa_air_v_op_tag(la0), sym("imm-i")) &&
            ((xa_air_v_op_type(la1, valtbl)).to_string() == "i64")) { {
            let k = xa_air_v_op_arg1(la0);
            if (k == 4294967295) {
                vec![(if (lop == "l.ult") { "ne" } else { "eq" }), la1, 32]
            } else if (k == 65535) {
                vec![(if (lop == "l.ult") { "ne" } else { "eq" }), la1, 16]
            } else if (k == 255) {
                vec![(if (lop == "l.ult") { "ne" } else { "eq" }), la1, 8]
            } else {
                None
            }
        } } else { None }) }) });
        if (!zarg.is_none()) {
            let zcc = head(zarg);
            let zop = tail(zarg);
            let zg = if al_eq(xa_air_v_op_tag(zop), sym("var")) {
                xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(zop), loc_map, vmap, fr))
            } else {
                -1
            };
            let zreg = (if (zg >= 0) { zg } else { 16 });
            let st1 = if (zg >= 0) {
                st
            } else {
                xa_be_a64_load_op_gpr(zop, 16, loc_map, vmap, fr, None, data_map, st)
            };
            xa_be_a64_emit_z_br(zcc, zreg, bid, tbref, fbref, next_bid, air_fn, ctx, st1)
        } else if (!sinfo.is_none()) {
            let sarg = tail(sinfo);
            let sg = if al_eq(xa_air_v_op_tag(sarg), sym("var")) {
                xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(sarg), loc_map, vmap, fr))
            } else {
                -1
            };
            let sreg = (if (sg >= 0) { sg } else { 16 });
            let st1 = if (sg >= 0) {
                st
            } else {
                xa_be_a64_load_op_gpr(sarg, 16, loc_map, vmap, fr, None, data_map, st)
            };
            xa_be_a64_emit_z_br(head(sinfo), cons(sreg, 63), bid, tbref, fbref, next_bid, air_fn, ctx, st1)
        } else if (!uinfo.is_none()) {
            let ucc = nth(0, uinfo);
            let uop = nth(1, uinfo);
            let ush = nth(2, uinfo);
            let ug = if al_eq(xa_air_v_op_tag(uop), sym("var")) {
                xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(uop), loc_map, vmap, fr))
            } else {
                -1
            };
            let ureg = (if (ug >= 0) { ug } else { 16 });
            let st1 = {
                let __th_1 = if (ug >= 0) {
                    st
                } else {
                    xa_be_a64_load_op_gpr(uop, 16, loc_map, vmap, fr, None, data_map, st)
                };
                xa_be_a64_emit(vec![sym("ubfm"), 16, ureg, ush, 63], __th_1)
            };
            xa_be_a64_emit_z_br(ucc, 16, bid, tbref, fbref, next_bid, air_fn, ctx, st1)
        } else {
            let cres = xa_be_a64_emit_cmp_flags_cc(
                xa_be_a64_cmp_op_cc(lop),
                None,
                la0,
                la1,
                loc_map,
                vmap,
                fr,
                data_map,
                st
            );
            xa_be_a64_emit_cc_br(head(cres), bid, tbref, fbref, next_bid, air_fn, ctx, tail(cres))
        }
    } else if (lop == "l.fcmp") {
        let fres = xa_be_a64_emit_fcmp_flags(largs, valtbl, loc_map, vmap, fr, data_map, st);
        let pred = head(fres);
        let st1 = tail(fres);
        let cc1 = xa_be_a64_fcmp_single_cc(pred);
        if (!cc1.is_none()) {
            xa_be_a64_emit_cc_br(cc1, bid, tbref, fbref, next_bid, air_fn, ctx, st1)
        } else {
            xa_be_a64_emit_fcmp2_br(pred, bid, tbref, fbref, next_bid, air_fn, ctx, st1)
        }
    } else {
        let d0_xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(head(ldsts)), loc_map, vmap, fr);
        let kind = (if (lop == "l.add.ovf") { sym("add-ovf") } else { (if (lop == "l.sub.ovf") { sym("sub-ovf") } else { (if (lop == "l.add.c") { sym("add-c") } else { (if (lop == "l.sub.c") { sym("sub-c") } else { sym("mul-ovf") }) }) }) });
        let res = xa_be_a64_emit_alu_ovf_core(
            kind,
            d0_xloc,
            None,
            None,
            nth(0, largs),
            nth(1, largs),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        );
        if (head(res) == "never") {
            xa_be_a64_emit_jump_to_bref(bid, fbref, next_bid, air_fn, ctx, tail(res))
        } else {
            xa_be_a64_emit_cc_br(head(res), bid, tbref, fbref, next_bid, air_fn, ctx, tail(res))
        }
    }
}

/// Emit an inline trap call on AArch64, setting up an x29/x30 frame first when the enclosing function is frameless.
pub fn xa_be_a64_emit_trap_call(lbl: Val, fr: Val, st: Val) -> Val {
    let st1 = if al_truthy(&(xa_be_a64_fr_frameless_p(fr))) {
        {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit(vec![sym("stp-pre"), 29, 30, 31, -2], __th_1);
            xa_be_a64_emit(vec![sym("mov-rr"), 29, 31], __th_2)
        }
    } else {
        st
    };
    let __th_1 = st1;
    let __th_2 = xa_be_a64_emit(vec![sym("bl"), lbl], __th_1);
    xa_be_a64_emit(vec![sym("brk"), 0], __th_2)
}

/// Emit a cold-path AArch64 trap call with a minimal frame when frameless so backtraces include the trapping leaf.
pub fn xa_be_a64_emit_trap_call_cold(lbl: Val, fr: Val, st: Val) -> Val {
    let st1 = if al_truthy(&(xa_be_a64_fr_frameless_p(fr))) {
        {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit_cold(vec![sym("stp-pre"), 29, 30, 31, -2], __th_1);
            xa_be_a64_emit_cold(vec![sym("mov-rr"), 29, 31], __th_2)
        }
    } else {
        st
    };
    let __th_1 = st1;
    let __th_2 = xa_be_a64_emit_cold(vec![sym("bl"), lbl], __th_1);
    xa_be_a64_emit_cold(vec![sym("brk"), 0], __th_2)
}

/// Map an AIR trap kind (`type`, `bounds`, `div0`, `arity`, `overflow`, `cap`, `stack`, `fuel`, `oom`, etc.) to its runtime label.
pub fn xa_be_a64_trap_label(kind: Val) -> Val {
    if (kind == "type") {
        "rt_err_type"
    } else if (kind == "pair") {
        "rt_err_pair"
    } else if (kind == "int") {
        "rt_err_not_num"
    } else if (kind == "i64") {
        "rt_err_i64_val"
    } else if (kind == "bounds") {
        "rt_prim_oob"
    } else if (kind == "div0") {
        "rt_div_zero"
    } else if (kind == "arity") {
        "rt_err_arity"
    } else if (kind == "overflow") {
        "rt_err_i64raw_ovf"
    } else if (kind == "cap") {
        "rt_sb_cap_err"
    } else if (kind == "stack") {
        "rt_sb_stack_err"
    } else if (kind == "fuel") {
        "rt_sandbox_fuel_err"
    } else if (kind == "oom") {
        "rt_gc_oom"
    } else {
        "rt_err_type"
    }
}

/// Lower all AIR block terminators (`jump`, `br` via `cbz`/`cbnz`, `switch`, `ret`, `tailcall/*`,
/// `h.catch-ret` with arena unwind, `trap`, and `unreachable`).
pub fn xa_be_a64_lower_term(bid: Val, term: Val, next_bid: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    if term.is_none() {
        st
    } else {
        let opstr = xa_be_a64_op_str(xa_air_term_op(term));
        let args = xa_air_term_args(term);
        let fn_lbl_map = al_at(ctx, 0);
        let data_map = al_at(ctx, 1);
        let loc_map = al_at(ctx, 2);
        let vmap = al_at(ctx, 3);
        let fr = al_at(ctx, 4);
        let valtbl = xa_air_fn_valtbl(air_fn);
        if (opstr == "jump") {
            xa_be_a64_emit_jump_to_bref(bid, head(args), next_bid, air_fn, ctx, st)
        } else if (opstr == "br") {
            let op_c = nth(0, args);
            let tbref = nth(1, args);
            let fbref = nth(2, args);
            let cg = if al_eq(xa_air_v_op_tag(op_c), sym("var")) {
                xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_c), loc_map, vmap, fr))
            } else {
                -1
            };
            let zreg = (if (cg >= 0) { cg } else { 16 });
            let st_tst = if (cg >= 0) {
                st
            } else {
                xa_be_a64_load_op_gpr(op_c, 16, loc_map, vmap, fr, None, data_map, st)
            };
            xa_be_a64_emit_z_br("ne", zreg, bid, tbref, fbref, next_bid, air_fn, ctx, st_tst)
        } else if (opstr == "ret") {
            xa_be_a64_emit_ret(bid, args, air_fn, ctx, st)
        } else if ((opstr == "tailcall") || (opstr == "tailcall.u")) {
            let cname = xa_air_v_callee_name(args);
            let flbl = xa_be_a64_fn_lbl(cname, fn_lbl_map);
            let tg = xa_be_a64_retguard_code(xa_air_term_attrs(term));
            let lay = xa_air_int_call_layout(term, xa_air_ra_target_a64());
            let st0 = if lay.is_none() {
                xa_be_a64_emit_fixed_args_setup(tail(args), None, valtbl, loc_map, vmap, fr, data_map, st)
            } else {
                xa_be_a64_emit_abi_args_setup(lay, tail(args), None, valtbl, loc_map, vmap, fr, data_map, true, st)
            };
            let st1 = {
                let __th_1 = st0;
                let __th_2 = xa_be_a64_emit_prof_exit(fr, __th_1);
                xa_be_a64_emit_epilogue(fr, __th_2)
            };
            if tg.is_none() {
                xa_be_a64_emit(vec![sym("b"), flbl], st1)
            } else {
                let __th_1 = st1;
                let __th_2 = xa_be_a64_emit(vec![sym("adr-lbl"), 10, flbl], __th_1);
                let __th_3 = xa_be_a64_emit(vec![sym("movz"), 11, tg, 0], __th_2);
                xa_be_a64_emit(vec![sym("b"), "rt_tail_guard"], __th_3)
            }
        } else if (opstr == "switch") {
            let jinfo = xa_be_a64_switch_jtbl_info_fn(air_fn, args, valtbl);
            if (!jinfo.is_none()) {
                xa_be_a64_emit_switch_jtbl(bid, jinfo, next_bid, air_fn, ctx, st)
            } else {
                let op_scrut = head(args);
                let sty = xa_air_v_op_type(op_scrut, valtbl);
                let scrut_val_p = xa_air_v_type_is_p(sty, "val");
                let rev_rest = reverse(tail(args));
                let def_bref = head(rev_rest);
                let arms = reverse(tail(rev_rest));
                xa_be_a64_emit_switch_arms(bid, op_scrut, scrut_val_p, arms, def_bref, next_bid, air_fn, ctx, st)
            }
        } else if (opstr == "tailcall.clo") {
            xa_be_a64_emit_tailcall_clo(args, xa_air_term_attrs(term), air_fn, ctx, st)
        } else if (opstr == "tailcall.rt") {
            let rt_name = xa_air_v_callee_name(args);
            let cargs = tail(args);
            let var_p = xa_be_a64_rt_variadic_p(rt_name);
            let tg = xa_be_a64_retguard_code(xa_air_term_attrs(term));
            if al_truthy(&(var_p)) {
                let argc = xa_list_len(cargs);
                let st1 = {
                    let __th_1 = st;
                    let __th_2 = xa_be_a64_stage_argv_loop(cargs, 0, argc, fr, loc_map, vmap, data_map, __th_1);
                    let __th_3 = xa_be_a64_emit_imm64(0, argc, __th_2);
                    let __th_4 = xa_be_a64_emit_argv_ptr(1, argc, fr, __th_3);
                    let __th_5 = xa_be_a64_emit(vec![sym("str-x"), 31, 28, 224], __th_4);
                    let __th_6 = xa_be_a64_emit(vec![sym("bl"), rt_name], __th_5);
                    xa_be_a64_scrub_stage_slots(argc, fr, __th_6)
                };
                if tg.is_none() {
                    xa_be_a64_emit_mv_fwd_epilogue(fr, st1)
                } else {
                    let __th_1 = st1;
                    let __th_2 = xa_be_a64_emit(vec![sym("movz"), 11, tg, 0], __th_1);
                    let __th_3 = xa_be_a64_emit(vec![sym("bl"), "rt_tail_guard_chk"], __th_2);
                    let __th_4 = xa_be_a64_emit_prof_exit(fr, __th_3);
                    let __th_5 = xa_be_a64_emit_epilogue(fr, __th_4);
                    xa_be_a64_emit(vec![sym("ret")], __th_5)
                }
            } else {
                let st1 = {
                    let __th_1 = st;
                    let __th_2 = xa_be_a64_emit_fixed_args_setup(cargs, None, valtbl, loc_map, vmap, fr, data_map, __th_1);
                    let __th_3 = xa_be_a64_emit_prof_exit(fr, __th_2);
                    xa_be_a64_emit_epilogue(fr, __th_3)
                };
                if tg.is_none() {
                    xa_be_a64_emit(vec![sym("b"), rt_name], st1)
                } else {
                    let __th_1 = st1;
                    let __th_2 = xa_be_a64_emit(vec![sym("adr-lbl"), 10, rt_name], __th_1);
                    let __th_3 = xa_be_a64_emit(vec![sym("movz"), 11, tg, 0], __th_2);
                    xa_be_a64_emit(vec![sym("b"), "rt_tail_guard"], __th_3)
                }
            }
        } else {
            xa_be_a64_lower_term_g2(st, opstr, args, data_map, loc_map, vmap, fr)
        }
    }
}

/// Dispatch group 2 of `xa-be-a64-lower-term` covering the `(equal opstr "h.catch-ret")` through `(equal opstr "unreachable")` arms, split out to
/// respect the function size cap; it also holds the original fallback.
// local
fn xa_be_a64_lower_term_g2(st: Val, opstr: Val, args: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val) -> Val {
    if (opstr == "h.catch-ret") {
        let m = xa_list_len(args);
        if (m == 0) {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit(vec![sym("str-x"), 31, 28, 224], __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("movz"), 0, 7, 0], __th_2);
            xa_be_a64_emit(vec![sym("b"), "rt_unwind_return"], __th_3)
        } else if (m == 1) {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit(vec![sym("str-x"), 31, 28, 224], __th_1);
            let __th_3 = xa_be_a64_load_op_gpr(head(args), 0, loc_map, vmap, fr, true, data_map, __th_2);
            xa_be_a64_emit(vec![sym("b"), "rt_unwind_return"], __th_3)
        } else {
            let lnoa_r = xa_be_a64_new_lbl(".Lcrna_", st);
            let lnoa = head(lnoa_r);
            let st1 = xa_be_a64_store_mv_extra(args, 0, true, loc_map, vmap, fr, data_map, tail(lnoa_r));
            let tret = vec!["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"];
            let mv_pairs = xa_be_a64_mv_reg_pairs_typed(args, tret, true, loc_map, vmap, None, None);
            let movs = (if head(mv_pairs).is_none() { None } else { xa_air_ra_resolve_parcopy(head(mv_pairs), "x16") });
            let __th_1 = if (pairp(movs) && al_eq(head(movs), sym("err"))) {
                panic!("{}", concat("A64 catch-ret parcopy err: ", nth(1, movs)))
            } else {
                xa_be_a64_emit_parcopy_movs(movs, fr, st1)
            };
            let __th_2 = xa_be_a64_load_imm_typed_args(tail(mv_pairs), loc_map, vmap, fr, data_map, __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("ldr-x"), 9, 28, 208], __th_2);
            let __th_4 = xa_be_a64_emit(vec![sym("cbz"), 9, "rt_unwind_return"], __th_3);
            let __th_5 = xa_be_a64_emit_load_off(sym("x"), 16, 28, 65496, 17, __th_4);
            let __th_6 = xa_be_a64_emit(vec![sym("cbz"), 16, lnoa], __th_5);
            let __th_7 = xa_be_a64_emit(vec![sym("stp-pre"), 0, 1, 31, -2], __th_6);
            let __th_8 = xa_be_a64_emit(vec![sym("stp-pre"), 2, 3, 31, -2], __th_7);
            let __th_9 = xa_be_a64_emit(vec![sym("stp-pre"), 4, 5, 31, -2], __th_8);
            let __th_10 = xa_be_a64_emit(vec![sym("stp-pre"), 6, 7, 31, -2], __th_9);
            let __th_11 = xa_be_a64_emit(vec![sym("stp-pre"), 9, 30, 31, -2], __th_10);
            let __th_12 = xa_be_a64_emit(vec![sym("ldr-x"), 0, 9, 8], __th_11);
            let __th_13 = xa_be_a64_emit(vec![sym("mov-rr"), 1, 9], __th_12);
            let __th_14 = xa_be_a64_emit(vec![sym("bl"), "rt_arena_unwind_to"], __th_13);
            let __th_15 = xa_be_a64_emit(vec![sym("ldp-post"), 9, 30, 31, 2], __th_14);
            let __th_16 = xa_be_a64_emit(vec![sym("ldp-post"), 6, 7, 31, 2], __th_15);
            let __th_17 = xa_be_a64_emit(vec![sym("ldp-post"), 4, 5, 31, 2], __th_16);
            let __th_18 = xa_be_a64_emit(vec![sym("ldp-post"), 2, 3, 31, 2], __th_17);
            let __th_19 = xa_be_a64_emit(vec![sym("ldp-post"), 0, 1, 31, 2], __th_18);
            let __th_20 = xa_be_a64_emit(vec![sym("lbl"), lnoa], __th_19);
            let __th_21 = xa_be_a64_emit_imm64(16, m, __th_20);
            let __th_22 = xa_be_a64_emit(vec![sym("str-x"), 16, 28, 216], __th_21);
            let __th_23 = xa_be_a64_emit(vec![sym("ldr-x"), 16, 9, 8], __th_22);
            let __th_24 = xa_be_a64_emit(vec![sym("str-x"), 16, 28, 224], __th_23);
            let __th_25 = xa_be_a64_emit(vec![sym("ldr-x"), 16, 9, 0], __th_24);
            let __th_26 = xa_be_a64_emit(vec![sym("str-x"), 16, 28, 208], __th_25);
            let __th_27 = xa_be_a64_emit(vec![sym("ldr-x"), 29, 9, 8], __th_26);
            let __th_28 = xa_be_a64_emit(vec![sym("ldr-x"), 16, 9, 16], __th_27);
            let __th_29 = xa_be_a64_emit(vec![sym("mov-rr"), 31, 16], __th_28);
            let __th_30 = xa_be_a64_emit(vec![sym("ldr-x"), 16, 9, 24], __th_29);
            xa_be_a64_emit(vec![sym("br"), 16], __th_30)
        }
    } else if (opstr == "trap") {
        let kind = xa_be_a64_op_str(xa_air_v_op_arg1(head(args)));
        if (kind == "leaf_bail") {
            xa_be_a64_leaf_bail_lower(data_map, st)
        } else if (kind == "user") {
            let targs = tail(args);
            let argc = xa_list_len(targs);
            let __th_1 = st;
            let __th_2 = xa_be_a64_stage_argv_loop(targs, 0, argc, fr, loc_map, vmap, data_map, __th_1);
            let __th_3 = xa_be_a64_emit_imm64(0, argc, __th_2);
            let __th_4 = xa_be_a64_emit_argv_ptr(1, argc, fr, __th_3);
            xa_be_a64_emit_trap_call("rt_b_error", fr, __th_4)
        } else if ((kind == "i64") && pairp(tail(args))) {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(nth(1, args), 0, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_a64_emit_trap_call(xa_be_a64_trap_label(kind), fr, __th_2)
        } else {
            xa_be_a64_emit_trap_call(xa_be_a64_trap_label(kind), fr, st)
        }
    } else if (opstr == "unreachable") {
        xa_be_a64_emit_trap_call("rt_err_type", fr, st)
    } else {
        panic!("{}", concat("Unknown AIR terminator in xa_be_a64: ", opstr));
    }
}

/// Gather RA locations, resolved AArch64 operands, and liveness flags for a catch handler block's parameters.
pub fn xa_be_a64_collect_handler_params(params: Val, loc_map: Val, vmap: Val, fr: Val, ra_acc: Val, xl_acc: Val, live_acc: Val) -> Val {
    if params.is_none() {
        vec![reverse(ra_acc), reverse(xl_acc), reverse(live_acc)]
    } else {
        let pname = xa_air_v_param_name(head(params));
        let vid = xa_air_ra_vmap_get(vmap, pname);
        let live_p = xa_be_a64_fr_live_m(fr).contains_key(vid);
        let raloc = xa_be_a64_ra_loc(loc_map, vid);
        let xloc = xa_be_a64_resolve_loc(raloc, fr);
        xa_be_a64_collect_handler_params(tail(params), loc_map, vmap, fr, cons(raloc, ra_acc), cons(xloc, xl_acc), cons(live_p, live_acc))
    }
}

/// Emit catch-handler landing-pad entry: restore all callee-saved GC/raw/FP registers and receive
/// single- or multi-value caught payloads while clearing `[x28 + 224]`.
pub fn xa_be_a64_emit_handler_entry(blk: Val, ctx: Val, st: Val) -> Val {
    let fr = al_at(ctx, 4);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let params = xa_air_blk_params(blk);
    let np = xa_list_len(params);
    let gpr_pairs = xa_append_fast(
        if al_truthy(&(xa_be_a64_fr_counted_p(fr))) {
            xa_be_a64_root_reg_offs(xa_be_a64_fr_saved_roots(fr), 0, None)
        } else {
            xa_be_a64_fr_saved_raw_offs(fr)
        },
        xa_be_a64_fr_saved_rawsave(fr)
    );
    let st1 = {
        let __th_1 = st;
        let __th_2 = xa_be_a64_restore_raw_pairs(sym("x"), gpr_pairs, __th_1);
        xa_be_a64_restore_raw_pairs(sym("d"), xa_be_a64_fr_saved_fpsave(fr), __th_2)
    };
    if (np == 0) {
        xa_be_a64_emit(vec![sym("str-x"), 31, 28, 224], st1)
    } else if (np == 1) {
        let p0 = head(params);
        let pname = xa_air_v_param_name(p0);
        let live0 = xa_be_a64_vname_live_p(pname, vmap, xa_be_a64_fr_live_m(fr));
        let st2 = if al_truthy(&(live0)) {
            xa_be_a64_store_gpr(xa_be_a64_vreg_loc(pname, loc_map, vmap, fr), 0, st1)
        } else {
            st1
        };
        xa_be_a64_emit(vec![sym("str-x"), 31, 28, 224], st2)
    } else {
        let hp = xa_be_a64_collect_handler_params(params, loc_map, vmap, fr, None, None, None);
        xa_be_a64_emit_mv_gpr_recv_core(nth(0, hp), nth(1, hp), nth(2, hp), fr, None, st1)
    }
}

/// Detect a single-parameter boolean-join block that immediately branches on its parameter, returning `(tbref fbref)` or nil.
pub fn xa_be_a64_bool_join_info(blk: Val, bid: Val, use_cnt_m: Val) -> Val {
    if (bid == 0) {
        None
    } else {
        let battrs = xa_air_blk_attrs(blk);
        if (pairp(battrs) &&
            (al_truthy(&(xa_air_v_has_attr_p(battrs, "handler"))) ||
                al_truthy(&(xa_air_v_has_attr_p(battrs, "loop-header"))))) {
            None
        } else {
            let params = xa_air_blk_params(blk);
            let tm = xa_air_blk_term(blk);
            if (params.is_none() ||
                pairp(tail(params)) ||
                tm.is_none() ||
                (!(xa_be_a64_op_str(xa_air_term_op(tm)) == "br"))) {
                None
            } else {
                let p0 = head(params);
                let pname = xa_air_v_param_name(p0);
                let pty = xa_air_v_param_type(p0);
                let bname = xa_air_blk_name(blk);
                let targs = xa_air_term_args(tm);
                let tc = head(targs);
                let tbref = nth(1, targs);
                let fbref = nth(2, targs);
                let insts = xa_air_blk_insts(blk);
                let ni = xa_air_v_ninsts(insts);
                if (al_truthy(&(xa_air_v_type_is_p(pty, "val"))) ||
                    (!(al_eq(xa_air_v_op_tag(tc), sym("var")))) ||
                    (!(xa_be_a64_use_cnt_get(use_cnt_m, pname) == 1)) ||
                    (xa_air_v_op_arg1(tbref) == bname) ||
                    (xa_air_v_op_arg1(fbref) == bname)) {
                    None
                } else {
                    let cname = xa_air_v_op_arg1(tc);
                    if ((ni == 0) && (cname == pname)) {
                        vec![tbref, fbref]
                    } else if (ni == 1) {
                        let ins0 = xa_air_v_inst_at(insts, 0);
                        let op0 = xa_be_a64_op_str(xa_air_inst_op(ins0));
                        let d0s = xa_air_inst_dsts(ins0);
                        let a0s = xa_air_inst_args(ins0);
                        if (!(pairp(d0s) &&
                            tail(d0s).is_none() &&
                            (xa_air_v_dst_name(head(d0s)) == cname) &&
                            (xa_be_a64_use_cnt_get(use_cnt_m, cname) == 1))) {
                            None
                        } else if (((op0 == "l.ne") || (op0 == "l.eq")) &&
                            al_truthy(&({
                                let x0 = nth(0, a0s);
                                let x1 = nth(1, a0s);
                                (
                                    (
                                        al_eq(xa_air_v_op_tag(x0), sym("var")) &&
                                        (
                                            (xa_air_v_op_arg1(x0) == pname) &&
                                            (al_eq(xa_air_v_op_tag(x1), sym("imm-i")) && (xa_air_v_op_arg1(x1) == 0))
                                        )
                                    ) ||
                                    (
                                        al_eq(xa_air_v_op_tag(x1), sym("var")) &&
                                        (
                                            (xa_air_v_op_arg1(x1) == pname) &&
                                            (al_eq(xa_air_v_op_tag(x0), sym("imm-i")) && (xa_air_v_op_arg1(x0) == 0))
                                        )
                                    )
                                )
                            }))) {
                            if (op0 == "l.eq") {
                                vec![fbref, tbref]
                            } else {
                                vec![tbref, fbref]
                            }
                        } else if (al_truthy(&(xa_air_v_type_is_p(pty, "b1"))) &&
                            (op0 == "l.and") &&
                            al_truthy(&({
                                let x0 = nth(0, a0s);
                                let x1 = nth(1, a0s);
                                (
                                    (
                                        al_eq(xa_air_v_op_tag(x0), sym("var")) &&
                                        (
                                            (xa_air_v_op_arg1(x0) == pname) &&
                                            (al_eq(xa_air_v_op_tag(x1), sym("imm-i")) && (xa_air_v_op_arg1(x1) == 1))
                                        )
                                    ) ||
                                    (
                                        al_eq(xa_air_v_op_tag(x1), sym("var")) &&
                                        (
                                            (xa_air_v_op_arg1(x1) == pname) &&
                                            (al_eq(xa_air_v_op_tag(x0), sym("imm-i")) && (xa_air_v_op_arg1(x0) == 1))
                                        )
                                    )
                                )
                            }))) {
                            vec![tbref, fbref]
                        } else if (al_truthy(&(xa_air_v_type_is_p(pty, "b1"))) && (op0 == "l.zext")) {
                            let has_ty = (pairp(a0s) && al_eq(xa_air_v_op_tag(head(a0s)), sym("imm-type")));
                            let s0 = (if al_truthy(&(has_ty)) { nth(1, a0s) } else { head(a0s) });
                            if (al_eq(xa_air_v_op_tag(s0), sym("var")) && (xa_air_v_op_arg1(s0) == pname)) {
                                vec![tbref, fbref]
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
        }
    }
}

/// Build a map of single-parameter boolean-join blocks that branch directly on their parameter for jump threading.
pub fn xa_be_a64_build_bool_joins(blks: Val, i: Val, n: Val, use_cnt_m: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let blk = xa_air_v_blk_at(blks, i);
        let info = xa_be_a64_bool_join_info(blk, i, use_cnt_m);
        xa_be_a64_build_bool_joins(blks, al_wrap((i + 1)), n, use_cnt_m, (if info.is_none() { m } else { map_put(m, xa_air_blk_name(blk), info) }))
    }
}

/// Thread a block reference with a constant integer argument through boolean-join blocks up to `hops` steps.
pub fn xa_be_a64_resolve_bref(bref: Val, bjoin_m: Val, hops: Val) -> Val {
    if ((hops <= 0) || bjoin_m.is_none()) {
        bref
    } else {
        let bname = xa_air_v_op_arg1(bref);
        let bargs = xa_air_v_op_arg2(bref);
        let ent = (if (pairp(bargs) && tail(bargs).is_none()) { bjoin_m.get(bname) } else { None });
        if ((!ent.is_none()) && al_eq(xa_air_v_op_tag(head(bargs)), sym("imm-i"))) {
            let nxt = (if (xa_air_v_op_arg1(head(bargs)) == 0) { nth(1, ent) } else { nth(0, ent) });
            xa_be_a64_resolve_bref(nxt, bjoin_m, al_wrap((hops - 1)))
        } else {
            bref
        }
    }
}

/// Rewrite a `jump` into a boolean-join block into a direct `br` (for var arg) or threaded `jump` (for const arg).
pub fn xa_be_a64_norm_term_bjoin(term: Val, bjoin_m: Val) -> Val {
    if (term.is_none() ||
        bjoin_m.is_none() ||
        (bjoin_m.len() == 0) ||
        (!(xa_be_a64_op_str(xa_air_term_op(term)) == "jump"))) {
        term
    } else {
        let bref = head(xa_air_term_args(term));
        let bname = xa_air_v_op_arg1(bref);
        let bargs = xa_air_v_op_arg2(bref);
        let ent = (if (pairp(bargs) && tail(bargs).is_none()) { bjoin_m.get(bname) } else { None });
        if ent.is_none() {
            term
        } else {
            let a0 = head(bargs);
            if al_eq(xa_air_v_op_tag(a0), sym("var")) {
                xa_air_mk_term(
                    "br",
                    vec![
                        a0,
                        xa_be_a64_resolve_bref(nth(0, ent), bjoin_m, 5),
                        xa_be_a64_resolve_bref(nth(1, ent), bjoin_m, 5)
                    ],
                    None,
                    None
                )
            } else if al_eq(xa_air_v_op_tag(a0), sym("imm-i")) {
                xa_air_mk_term("jump", vec![xa_be_a64_resolve_bref(bref, bjoin_m, 6)], None, None)
            } else {
                term
            }
        }
    }
}

/// Classify a sub-word `l.load*`/`l.loadx` immediately followed by a single-use `l.zext`/`l.sext` as `'zext`
/// (zero-extending load) or `'sext` (sign-extending `ldrsb`/`ldrsh`/`ldrsw` load), else nil.
pub fn xa_be_a64_fusible_load_ext_kind(ins0: Val, ins1: Val, use_cnt_m: Val) -> Val {
    let op1 = xa_air_inst_op(ins1).to_string();
    let ek = (if (op1 == "l.zext") { sym("zext") } else { (if (op1 == "l.sext") { sym("sext") } else { None }) });
    if ek.is_none() {
        None
    } else {
        let op0 = xa_air_inst_op(ins0).to_string();
        if (!((op0 == "l.load") ||
            (op0 == "l.load.imm") ||
            (op0 == "l.load.vol") ||
            (op0 == "l.load.acq") ||
            (op0 == "l.load.sc") ||
            (op0 == "l.loadx"))) {
            None
        } else {
            let d0s = xa_air_inst_dsts(ins0);
            let d1s = xa_air_inst_dsts(ins1);
            if (!(pairp(d0s) && tail(d0s).is_none() && pairp(d1s) && tail(d1s).is_none())) {
                None
            } else {
                let ld0 = head(d0s);
                let vname = xa_air_v_dst_name(ld0);
                let dty0 = xa_air_v_dst_type(ld0).to_string();
                let args0 = xa_air_inst_args(ins0);
                let has_ty0 = (pairp(args0) && al_eq(xa_air_v_op_tag(head(args0)), sym("imm-type")));
                let mty0 = (if al_truthy(&(has_ty0)) { xa_air_v_op_arg1(head(args0)).to_string() } else { dty0 });
                let args1 = xa_air_inst_args(ins1);
                let has_ty1 = (pairp(args1) && al_eq(xa_air_v_op_tag(head(args1)), sym("imm-type")));
                let src1 = (if al_truthy(&(has_ty1)) { nth(1, args1) } else { head(args1) });
                let dty1 = xa_air_v_dst_type(head(d1s)).to_string();
                if ((xa_be_a64_use_cnt_get(use_cnt_m, vname) == 1) &&
                    al_eq(xa_air_v_op_tag(src1), sym("var")) &&
                    (xa_air_v_op_arg1(src1) == vname) &&
                    al_truthy(&(if al_eq(ek, sym("zext")) {
                        (
                            (
                                (mty0 == "i8") &&
                                ((dty0 == "i8") && ((dty1 == "i64") || ((dty1 == "i32") || (dty1 == "i16"))))
                            ) ||
                            (
                                ((mty0 == "i16") && ((dty0 == "i16") && ((dty1 == "i64") || (dty1 == "i32")))) ||
                                ((mty0 == "i32") && ((dty0 == "i32") && (dty1 == "i64")))
                            )
                        )
                    } else {
                        (
                            (mty0 == dty0) &&
                            ((dty1 == "i64") && ((mty0 == "i8") || ((mty0 == "i16") || (mty0 == "i32"))))
                        )
                    }))) {
                    ek
                } else {
                    None
                }
            }
        }
    }
}

/// Check whether a sub-word `l.load*`/`l.loadx` immediately followed by a single-use `l.zext` can fuse into one zero-extending load.
pub fn xa_be_a64_fusible_load_zext_p(ins0: Val, ins1: Val, use_cnt_m: Val) -> Val {
    al_eq(xa_be_a64_fusible_load_ext_kind(ins0, ins1, use_cnt_m), sym("zext"))
}

/// Check whether an AIR type string represents a full 64-bit GPR value (`i64`, `val`, or `ptr`).
pub fn xa_be_a64_ty64_p(ty: Val) -> Val {
    let s = ty.to_string();
    ((s == "i64") || ((s == "val") || (s == "ptr")))
}

/// Map a 64-bit ALU op and shift op to the corresponding AArch64 shifted-register mnemonic, or nil.
pub fn xa_be_a64_shifted_alu_op(alu_op: Val, sh_op: Val) -> Val {
    if ((alu_op == "l.add") || (alu_op == "l.ptr.add")) {
        if (sh_op == "l.shl") {
            sym("add-r-lsl")
        } else if (sh_op == "l.shr") {
            sym("add-r-lsr")
        } else {
            sym("add-r-asr")
        }
    } else if (alu_op == "l.sub") {
        if (sh_op == "l.shl") {
            sym("sub-r-lsl")
        } else if (sh_op == "l.shr") {
            sym("sub-r-lsr")
        } else {
            sym("sub-r-asr")
        }
    } else if (alu_op == "l.and") {
        if (sh_op == "l.shl") {
            sym("and-r-lsl")
        } else if (sh_op == "l.shr") {
            sym("and-r-lsr")
        } else {
            sym("and-r-asr")
        }
    } else if (alu_op == "l.or") {
        if (sh_op == "l.shl") {
            sym("orr-r-lsl")
        } else if (sh_op == "l.shr") {
            sym("orr-r-lsr")
        } else {
            sym("orr-r-asr")
        }
    } else if (alu_op == "l.xor") {
        if (sh_op == "l.shl") {
            sym("eor-r-lsl")
        } else if (sh_op == "l.shr") {
            sym("eor-r-lsr")
        } else {
            sym("eor-r-asr")
        }
    } else {
        None
    }
}

/// Match `c = l.<cmp>/l.fcmp ...; d = l.select c t f` (single-use c, GPR dest, branchless csel eligible).
pub fn xa_be_a64_match_cmp_select(ins0: Val, ins1: Val, use_cnt_m: Val, loc_map: Val, vmap: Val, fr: Val) -> Val {
    if (!(xa_air_inst_op(ins1).to_string() == "l.select")) {
        None
    } else {
        let op0 = xa_air_inst_op(ins0).to_string();
        let is_icmp = xa_be_a64_cmp_op_p(op0);
        let is_fcmp = ((!al_truthy(&(is_icmp))) && (op0 == "l.fcmp"));
        let d0s = xa_air_inst_dsts(ins0);
        let d1s = xa_air_inst_dsts(ins1);
        if (!((al_truthy(&(is_icmp)) || al_truthy(&(is_fcmp))) &&
            pairp(d0s) &&
            tail(d0s).is_none() &&
            pairp(d1s) &&
            tail(d1s).is_none())) {
            None
        } else {
            let cname = xa_air_v_dst_name(head(d0s));
            let a1s = xa_air_inst_args(ins1);
            let op_c = nth(0, a1s);
            let op_t = nth(1, a1s);
            let op_f = nth(2, a1s);
            let d1 = head(d1s);
            let d1_ty = xa_air_v_dst_type(d1);
            let d1_xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(d1), loc_map, vmap, fr);
            let dg = xa_be_a64_op_gpr_id(d1_xloc);
            let dx = xa_be_a64_op_fpr_id(d1_xloc);
            let f64_p = ((dx >= 0) && (d1_ty.to_string() == "f64"));
            let gpr_p = ((dg >= 0) && (!al_truthy(&(xa_air_v_float_type_p(d1_ty)))));
            if (!((xa_be_a64_use_cnt_get(use_cnt_m, cname) == 1) &&
                al_eq(xa_air_v_op_tag(op_c), sym("var")) &&
                (xa_air_v_op_arg1(op_c) == cname) &&
                (al_truthy(&(gpr_p)) || al_truthy(&(f64_p))))) {
                None
            } else {
                let kt = (if al_truthy(&(gpr_p)) { xa_be_a64_sel_arm_kind(op_t, loc_map, vmap, fr) } else { sym("f64") });
                let kf = (if al_truthy(&(gpr_p)) { xa_be_a64_sel_arm_kind(op_f, loc_map, vmap, fr) } else { sym("f64") });
                if (al_truthy(&(gpr_p)) && al_eq(head(kt), sym("mem")) && al_eq(head(kf), sym("mem"))) {
                    None
                } else if al_truthy(&(is_icmp)) {
                    vec![sym("icmp"), op0, (if al_truthy(&(gpr_p)) { dg } else { dx }), kt, kf, op_t, op_f]
                } else {
                    let fargs = xa_air_inst_args(ins0);
                    let has_pred = (pairp(fargs) && al_eq(xa_air_v_op_tag(head(fargs)), sym("imm-sym")));
                    let pred0 = (if al_truthy(&(has_pred)) { string_downcase(xa_air_v_op_arg1(head(fargs))) } else { "eq" });
                    let pred = (if (pred0 == "==") { "eq" } else { (if (pred0 == "!=") { "une" } else { (if (pred0 == "<") { "olt" } else { (if (pred0 == "<=") { "ole" } else { (if (pred0 == ">") { "ogt" } else { (if (pred0 == ">=") { "oge" } else { pred0 }) }) }) }) }) });
                    let cc1 = xa_be_a64_fcmp_single_cc(pred);
                    if cc1.is_none() {
                        None
                    } else {
                        vec![sym("fcmp"), cc1, (if al_truthy(&(gpr_p)) { dg } else { dx }), kt, kf, op_t, op_f]
                    }
                }
            }
        }
    }
}

/// Lower a fused compare + `l.select` directly into flag-setting compare + branchless `cset`/`csinc`/`csinv`/`csel`/`fcsel-d`.
pub fn xa_be_a64_emit_fused_cmp_select(m: Val, ins0: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let kind = nth(0, m);
    let dg = nth(2, m);
    let kt = nth(3, m);
    let kf = nth(4, m);
    let op_t = nth(5, m);
    let op_f = nth(6, m);
    let data_map = al_at(ctx, 1);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let fr = al_at(ctx, 4);
    let valtbl = xa_air_fn_valtbl(air_fn);
    let a0s = xa_air_inst_args(ins0);
    let cres = if al_eq(kind, sym("icmp")) {
        xa_be_a64_emit_cmp_flags_cc(
            xa_be_a64_cmp_op_cc(nth(1, m)),
            None,
            nth(0, a0s),
            nth(1, a0s),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    } else {
        {
            let fr0 = xa_be_a64_emit_fcmp_flags(a0s, valtbl, loc_map, vmap, fr, data_map, st);
            cons(nth(1, m), tail(fr0))
        }
    };
    let eff_cc = head(cres);
    let st1 = tail(cres);
    if al_eq(kt, sym("f64")) {
        xa_be_a64_emit_select_fcsel(dg, eff_cc, op_t, op_f, loc_map, vmap, fr, data_map, st1)
    } else {
        xa_be_a64_emit_select_csel(dg, eff_cc, kt, kf, op_t, op_f, loc_map, vmap, fr, data_map, st1)
    }
}

/// Match 64-bit `l.shr`/`l.sar` by immediate `sh` feeding `l.and` with a low contiguous mask `((1 << w) - 1)` for 1-insn `ubfx`.
pub fn xa_be_a64_match_ubfx(ins0: Val, ins1: Val, use_cnt_m: Val, loc_map: Val, vmap: Val, fr: Val) -> Val {
    if (!(al_truthy(&({
            let o0 = xa_air_inst_op(ins0).to_string();
            ((o0 == "l.shr") || (o0 == "l.sar"))
        })) &&
        (xa_air_inst_op(ins1).to_string() == "l.and"))) {
        None
    } else {
        let d0s = xa_air_inst_dsts(ins0);
        let d1s = xa_air_inst_dsts(ins1);
        if (!(pairp(d0s) && tail(d0s).is_none() && pairp(d1s) && tail(d1s).is_none())) {
            None
        } else {
            let d0 = head(d0s);
            let d1 = head(d1s);
            let vname = xa_air_v_dst_name(d0);
            let a0s = xa_air_inst_args(ins0);
            let sh_op = nth(1, a0s);
            if (!(al_truthy(&(xa_be_a64_ty64_p(xa_air_v_dst_type(d0)))) &&
                al_truthy(&(xa_be_a64_ty64_p(xa_air_v_dst_type(d1)))) &&
                (xa_be_a64_use_cnt_get(use_cnt_m, vname) == 1) &&
                al_eq(xa_air_v_op_tag(sh_op), sym("imm-i")) &&
                numberp(xa_air_v_op_arg1(sh_op)) &&
                (!f64p(xa_air_v_op_arg1(sh_op))))) {
                None
            } else {
                let a1s = xa_air_inst_args(ins1);
                let x0 = nth(0, a1s);
                let x1 = nth(1, a1s);
                let m_op = (if (al_eq(xa_air_v_op_tag(x0), sym("var")) &&
                    (xa_air_v_op_arg1(x0) == vname) &&
                    al_eq(xa_air_v_op_tag(x1), sym("imm-i"))) { x1 } else { (if (al_eq(xa_air_v_op_tag(x1), sym("var")) &&
                    (xa_air_v_op_arg1(x1) == vname) &&
                    al_eq(xa_air_v_op_tag(x0), sym("imm-i"))) { x0 } else { None }) });
                if (m_op.is_none() || (!numberp(xa_air_v_op_arg1(m_op))) || f64p(xa_air_v_op_arg1(m_op))) {
                    None
                } else {
                    let bm = xa_be_a64_encode_bitmask(xa_air_v_op_arg1(m_op));
                    let sh = al_mod(xa_air_v_op_arg1(sh_op), 64);
                    if ((!bm.is_none()) &&
                        (nth(0, bm) == 1) &&
                        (nth(1, bm) == 0) &&
                        (al_wrap((sh + nth(2, bm))) <= 63)) {
                        vec![
                            xa_be_a64_vreg_loc(xa_air_v_dst_name(d1), loc_map, vmap, fr),
                            nth(0, a0s),
                            sh,
                            al_wrap((sh + nth(2, bm)))
                        ]
                    } else {
                        None
                    }
                }
            }
        }
    }
}

/// Logical unsigned right shift of a non-negative 64-bit integer `u` by `k` bits (fast fixnum path when `u` fits).
pub fn xa_be_a64_u64_shr(u: Val, k: Val) -> Val {
    if (k <= 0) {
        u
    } else if ((u >= 0) && (u <= 1152921504606846975)) {
        (u >> (k & 63))
    } else {
        xa_be_a64_u64_shr(al_div((u - al_mod(u, 2)), 2), al_wrap((k - 1)))
    }
}

/// Match 64-bit `l.and` with constant mask feeding `l.shr` by `sh` when `(mask >>> sh)` is a low contiguous bitmask (`ubfx`).
pub fn xa_be_a64_match_and_shr_ubfx(ins0: Val, ins1: Val, use_cnt_m: Val, loc_map: Val, vmap: Val, fr: Val) -> Val {
    let d0s = xa_air_inst_dsts(ins0);
    let d1s = xa_air_inst_dsts(ins1);
    if (!(pairp(d0s) && tail(d0s).is_none() && pairp(d1s) && tail(d1s).is_none())) {
        None
    } else {
        let d0 = head(d0s);
        let d1 = head(d1s);
        let vname = xa_air_v_dst_name(d0);
        let a1s = xa_air_inst_args(ins1);
        let s0 = nth(0, a1s);
        let sh_op = nth(1, a1s);
        if (!(al_truthy(&(xa_be_a64_ty64_p(xa_air_v_dst_type(d0)))) &&
            al_truthy(&(xa_be_a64_ty64_p(xa_air_v_dst_type(d1)))) &&
            (xa_be_a64_use_cnt_get(use_cnt_m, vname) == 1) &&
            al_eq(xa_air_v_op_tag(s0), sym("var")) &&
            (xa_air_v_op_arg1(s0) == vname) &&
            al_eq(xa_air_v_op_tag(sh_op), sym("imm-i")) &&
            numberp(xa_air_v_op_arg1(sh_op)) &&
            (!f64p(xa_air_v_op_arg1(sh_op))))) {
            None
        } else {
            let sh = al_mod(xa_air_v_op_arg1(sh_op), 64);
            let a0s = xa_air_inst_args(ins0);
            let x0 = nth(0, a0s);
            let x1 = nth(1, a0s);
            let m1_p = (
                al_eq(xa_air_v_op_tag(x1), sym("imm-i")) &&
                (numberp(xa_air_v_op_arg1(x1)) && (!f64p(xa_air_v_op_arg1(x1))))
            );
            let m0_p = (
                (!al_truthy(&(m1_p))) &&
                (
                    al_eq(xa_air_v_op_tag(x0), sym("imm-i")) &&
                    (numberp(xa_air_v_op_arg1(x0)) && (!f64p(xa_air_v_op_arg1(x0))))
                )
            );
            if ((sh == 0) || (!(al_truthy(&(m1_p)) || al_truthy(&(m0_p))))) {
                None
            } else {
                let src_op = (if al_truthy(&(m1_p)) { x0 } else { x1 });
                let raw_m = xa_air_v_op_arg1((if al_truthy(&(m1_p)) { x1 } else { x0 }));
                let u = al_mod(raw_m, 18446744073709551616i128);
                let ms = xa_be_a64_u64_shr(u, sh);
                let bm = (if (ms == 0) { None } else { xa_be_a64_encode_bitmask(ms) });
                if ((!bm.is_none()) &&
                    (nth(0, bm) == 1) &&
                    (nth(1, bm) == 0) &&
                    (al_wrap((sh + nth(2, bm))) <= 63)) {
                    vec![
                        sym("ubfm"),
                        xa_be_a64_vreg_loc(xa_air_v_dst_name(d1), loc_map, vmap, fr),
                        src_op,
                        sh,
                        al_wrap((sh + nth(2, bm)))
                    ]
                } else {
                    None
                }
            }
        }
    }
}

/// Match 64-bit `l.shl` by `k1` feeding `l.sar`/`l.shr` by `k2` (`1 <= k1 <= k2 <= 63`) for 1-insn `sbfx`/`ubfx`.
pub fn xa_be_a64_match_shl_rsh_bfx(ins0: Val, ins1: Val, op1s: Val, use_cnt_m: Val, loc_map: Val, vmap: Val, fr: Val) -> Val {
    let d0s = xa_air_inst_dsts(ins0);
    let d1s = xa_air_inst_dsts(ins1);
    if (!(pairp(d0s) && tail(d0s).is_none() && pairp(d1s) && tail(d1s).is_none())) {
        None
    } else {
        let d0 = head(d0s);
        let d1 = head(d1s);
        let vname = xa_air_v_dst_name(d0);
        let a0s = xa_air_inst_args(ins0);
        let a1s = xa_air_inst_args(ins1);
        let k1_op = nth(1, a0s);
        let s0 = nth(0, a1s);
        let k2_op = nth(1, a1s);
        if (!(al_truthy(&(xa_be_a64_ty64_p(xa_air_v_dst_type(d0)))) &&
            al_truthy(&(xa_be_a64_ty64_p(xa_air_v_dst_type(d1)))) &&
            (xa_be_a64_use_cnt_get(use_cnt_m, vname) == 1) &&
            al_eq(xa_air_v_op_tag(s0), sym("var")) &&
            (xa_air_v_op_arg1(s0) == vname) &&
            al_eq(xa_air_v_op_tag(k1_op), sym("imm-i")) &&
            numberp(xa_air_v_op_arg1(k1_op)) &&
            (!f64p(xa_air_v_op_arg1(k1_op))) &&
            al_eq(xa_air_v_op_tag(k2_op), sym("imm-i")) &&
            numberp(xa_air_v_op_arg1(k2_op)) &&
            (!f64p(xa_air_v_op_arg1(k2_op))))) {
            None
        } else {
            let k1 = al_mod(xa_air_v_op_arg1(k1_op), 64);
            let k2 = al_mod(xa_air_v_op_arg1(k2_op), 64);
            if ((k1 >= 1) && (k2 >= k1)) {
                vec![
                    (if (al_eq(op1s, sym("l.sar")) || (op1s == "l.sar")) { sym("sbfm") } else { sym("ubfm") }),
                    xa_be_a64_vreg_loc(xa_air_v_dst_name(d1), loc_map, vmap, fr),
                    nth(0, a0s),
                    al_wrap((k2 - k1)),
                    al_wrap((63 - k1))
                ]
            } else {
                None
            }
        }
    }
}

/// Lower a fused bitfield extract (`sbfm`/`ubfm`) directly into one ARMv8 `sbfx`/`ubfx` instruction.
pub fn xa_be_a64_emit_fused_bfx(m: Val, ctx: Val, st: Val) -> Val {
    let op = nth(0, m);
    let dst_xloc = nth(1, m);
    let src_op = nth(2, m);
    let immr = nth(3, m);
    let imms = nth(4, m);
    let data_map = al_at(ctx, 1);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let fr = al_at(ctx, 4);
    let dg = xa_be_a64_op_gpr_id(dst_xloc);
    let rd = (if (dg >= 0) { dg } else { 16 });
    let sg = xa_be_a64_op_gpr_reg(src_op, loc_map, vmap, fr);
    let rs = (if (sg >= 0) { sg } else { 16 });
    let st1 = if (sg >= 0) {
        st
    } else {
        xa_be_a64_load_op_gpr(src_op, 16, loc_map, vmap, fr, None, data_map, st)
    };
    let __th_1 = st1;
    let __th_2 = xa_be_a64_emit(vec![op, rd, rs, immr, imms], __th_1);
    xa_be_a64_store_gpr(dst_xloc, rd, __th_2)
}

/// Lower a fused `l.shr` + low-bitmask `l.and` directly into a single ARMv8 `ubfx` (`ubfm`) instruction.
pub fn xa_be_a64_emit_fused_ubfx(m: Val, ctx: Val, st: Val) -> Val {
    xa_be_a64_emit_fused_bfx(cons(sym("ubfm"), m), ctx, st)
}

/// Return true when immediate `op` already encodes directly in one instruction for 64-bit ALU op `op1`.
pub fn xa_be_a64_alu_imm_1insn_p(op1: Val, op: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(op), sym("imm-i")) &&
        numberp(xa_air_v_op_arg1(op)) &&
        (!f64p(xa_air_v_op_arg1(op))))) {
        None
    } else {
        let v = xa_air_v_op_arg1(op);
        if ((op1 == "l.add") || (op1 == "l.ptr.add") || (op1 == "l.sub")) {
            (
                ((v >= -4095) && (v <= 4095)) ||
                (
                    (v >= -16773120) &&
                    ((v <= 16773120) && (al_mod((if (v < 0) { (0 - v) } else { v }), 4096) == 0))
                )
            )
        } else if ((op1 == "l.and") || (op1 == "l.or") || (op1 == "l.xor")) {
            (!xa_be_a64_encode_bitmask(v).is_none())
        } else {
            None
        }
    }
}

/// Match 64-bit constant shift (`l.shl`/`l.shr`/`l.sar`) feeding 64-bit `l.add`/`l.sub`/`l.and`/`l.or`/`l.xor`/`l.ptr.add`
/// whenever at least one operand is in a GPR and `other-op` is not already a 1-instruction immediate.
pub fn xa_be_a64_match_shift_alu(ins0: Val, ins1: Val, use_cnt_m: Val, loc_map: Val, vmap: Val, fr: Val) -> Val {
    let op0 = xa_air_inst_op(ins0).to_string();
    if (!((op0 == "l.shl") || (op0 == "l.shr") || (op0 == "l.sar"))) {
        None
    } else {
        let op1 = xa_air_inst_op(ins1).to_string();
        let mn = xa_be_a64_shifted_alu_op(op1, op0);
        let d0s = xa_air_inst_dsts(ins0);
        let d1s = xa_air_inst_dsts(ins1);
        if (mn.is_none() || (!(pairp(d0s) && tail(d0s).is_none() && pairp(d1s) && tail(d1s).is_none()))) {
            None
        } else {
            let d0 = head(d0s);
            let d1 = head(d1s);
            let vname = xa_air_v_dst_name(d0);
            let a0s = xa_air_inst_args(ins0);
            let sh_op = nth(1, a0s);
            if (!(al_truthy(&(xa_be_a64_ty64_p(xa_air_v_dst_type(d0)))) &&
                al_truthy(&(xa_be_a64_ty64_p(xa_air_v_dst_type(d1)))) &&
                (xa_be_a64_use_cnt_get(use_cnt_m, vname) == 1) &&
                al_eq(xa_air_v_op_tag(sh_op), sym("imm-i")) &&
                numberp(xa_air_v_op_arg1(sh_op)) &&
                (!f64p(xa_air_v_op_arg1(sh_op))))) {
                None
            } else {
                let a1s = xa_air_inst_args(ins1);
                let x0 = nth(0, a1s);
                let x1 = nth(1, a1s);
                let rhs_match = (al_eq(xa_air_v_op_tag(x1), sym("var")) && (xa_air_v_op_arg1(x1) == vname));
                let lhs_match = (
                    (!al_truthy(&(rhs_match))) &&
                    (
                        (!(op1 == "l.sub")) &&
                        (al_eq(xa_air_v_op_tag(x0), sym("var")) && (xa_air_v_op_arg1(x0) == vname))
                    )
                );
                if (!(al_truthy(&(rhs_match)) || al_truthy(&(lhs_match)))) {
                    None
                } else {
                    let other_op = (if al_truthy(&(rhs_match)) { x0 } else { x1 });
                    let src_op = nth(0, a0s);
                    let og = xa_be_a64_op_gpr_reg(other_op, loc_map, vmap, fr);
                    let sg = xa_be_a64_op_gpr_reg(src_op, loc_map, vmap, fr);
                    if (((og < 0) && (sg < 0)) || al_truthy(&(xa_be_a64_alu_imm_1insn_p(op1, other_op)))) {
                        None
                    } else {
                        vec![
                            mn,
                            xa_be_a64_vreg_loc(xa_air_v_dst_name(d1), loc_map, vmap, fr),
                            other_op,
                            og,
                            src_op,
                            sg,
                            al_mod(xa_air_v_op_arg1(sh_op), 64)
                        ]
                    }
                }
            }
        }
    }
}

/// Lower a fused shift + ALU/logical pair into one AArch64 shifted-register instruction.
pub fn xa_be_a64_emit_fused_shift_alu(m: Val, ctx: Val, st: Val) -> Val {
    let mn = nth(0, m);
    let dst_xloc = nth(1, m);
    let other_op = nth(2, m);
    let og = nth(3, m);
    let src_op = nth(4, m);
    let sg = nth(5, m);
    let cnt = nth(6, m);
    let data_map = al_at(ctx, 1);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let fr = al_at(ctx, 4);
    let dg = xa_be_a64_op_gpr_id(dst_xloc);
    let rd = (if (dg >= 0) { dg } else { 16 });
    let rn = (if (og >= 0) { og } else { 16 });
    let rm = (if (sg >= 0) { sg } else { 16 });
    let st1 = (if (og < 0) { xa_be_a64_load_op_gpr(other_op, 16, loc_map, vmap, fr, None, data_map, st) } else { (if (sg < 0) { xa_be_a64_load_op_gpr(src_op, 16, loc_map, vmap, fr, None, data_map, st) } else { st }) });
    let __th_1 = st1;
    let __th_2 = xa_be_a64_emit(vec![mn, rd, rn, rm, cnt], __th_1);
    xa_be_a64_store_gpr(dst_xloc, rd, __th_2)
}

/// Match 64-bit `l.mul` feeding 64-bit `l.add` or `l.sub` (as subtrahend) for single-instruction `madd`/`msub`.
pub fn xa_be_a64_match_mul_addsub(ins0: Val, ins1: Val, use_cnt_m: Val, loc_map: Val, vmap: Val, fr: Val) -> Val {
    if (!(xa_be_a64_op_str(xa_air_inst_op(ins0)) == "l.mul")) {
        None
    } else {
        let op1 = xa_be_a64_op_str(xa_air_inst_op(ins1));
        let is_add = (op1 == "l.add");
        let is_sub = ((!al_truthy(&(is_add))) && (op1 == "l.sub"));
        let d0s = xa_air_inst_dsts(ins0);
        let d1s = xa_air_inst_dsts(ins1);
        if (!((al_truthy(&(is_add)) || al_truthy(&(is_sub))) &&
            pairp(d0s) &&
            tail(d0s).is_none() &&
            pairp(d1s) &&
            tail(d1s).is_none())) {
            None
        } else {
            let d0 = head(d0s);
            let d1 = head(d1s);
            let pname = xa_air_v_dst_name(d0);
            if (!((xa_be_a64_op_str(xa_air_v_dst_type(d0)) == "i64") &&
                (xa_be_a64_op_str(xa_air_v_dst_type(d1)) == "i64") &&
                (xa_be_a64_use_cnt_get(use_cnt_m, pname) == 1))) {
                None
            } else {
                let a1s = xa_air_inst_args(ins1);
                let x0 = nth(0, a1s);
                let x1 = nth(1, a1s);
                let rhs_match = (al_eq(xa_air_v_op_tag(x1), sym("var")) && (xa_air_v_op_arg1(x1) == pname));
                let lhs_match = if al_truthy(&(is_add)) {
                    (
                        (!al_truthy(&(rhs_match))) &&
                        (al_eq(xa_air_v_op_tag(x0), sym("var")) && (xa_air_v_op_arg1(x0) == pname))
                    )
                } else {
                    None
                };
                if (!(al_truthy(&(rhs_match)) || al_truthy(&(lhs_match)))) {
                    None
                } else {
                    let a0s = xa_air_inst_args(ins0);
                    let op_a = nth(0, a0s);
                    let op_b = nth(1, a0s);
                    let op_c = (if al_truthy(&(rhs_match)) { x0 } else { x1 });
                    let ag = xa_be_a64_op_gpr_reg(op_a, loc_map, vmap, fr);
                    let bg = xa_be_a64_op_gpr_reg(op_b, loc_map, vmap, fr);
                    let cg = xa_be_a64_op_gpr_reg(op_c, loc_map, vmap, fr);
                    let ng = al_wrap(((if (ag >= 0) { 1 } else { 0 }) + al_wrap(((if (bg >= 0) { 1 } else { 0 }) + (if (cg >= 0) { 1 } else { 0 })))));
                    if (ng < 2) {
                        None
                    } else {
                        vec![
                            (if al_truthy(&(is_add)) { sym("madd") } else { sym("msub") }),
                            xa_be_a64_vreg_loc(xa_air_v_dst_name(d1), loc_map, vmap, fr),
                            op_a,
                            ag,
                            op_b,
                            bg,
                            op_c,
                            cg
                        ]
                    }
                }
            }
        }
    }
}

/// Lower a fused `l.mul` + `l.add`/`l.sub` pair into 1-insn `add-r-lsl`/`sub-r-lsl` (power-of-two factor) or `madd`/`msub`.
pub fn xa_be_a64_emit_fused_mul_addsub(m: Val, ctx: Val, st: Val) -> Val {
    let mop = nth(0, m);
    let dst_xloc = nth(1, m);
    let op_a = nth(2, m);
    let ag = nth(3, m);
    let op_b = nth(4, m);
    let bg = nth(5, m);
    let op_c = nth(6, m);
    let cg = nth(7, m);
    let data_map = al_at(ctx, 1);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let fr = al_at(ctx, 4);
    let dg = xa_be_a64_op_gpr_id(dst_xloc);
    let rd = (if (dg >= 0) { dg } else { 16 });
    let kb = if ((ag >= 0) && (cg >= 0) && al_eq(xa_air_v_op_tag(op_b), sym("imm-i"))) {
        xa_be_a64_imm_pow2_k(xa_air_v_op_arg1(op_b))
    } else {
        -1
    };
    let ka = if ((kb < 0) && (bg >= 0) && (cg >= 0) && al_eq(xa_air_v_op_tag(op_a), sym("imm-i"))) {
        xa_be_a64_imm_pow2_k(xa_air_v_op_arg1(op_a))
    } else {
        -1
    };
    if (kb > 0) {
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(
            vec![(if al_eq(mop, sym("madd")) { sym("add-r-lsl") } else { sym("sub-r-lsl") }), rd, cg, ag, kb],
            __th_1
        );
        xa_be_a64_store_gpr(dst_xloc, rd, __th_2)
    } else if (ka > 0) {
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(
            vec![(if al_eq(mop, sym("madd")) { sym("add-r-lsl") } else { sym("sub-r-lsl") }), rd, cg, bg, ka],
            __th_1
        );
        xa_be_a64_store_gpr(dst_xloc, rd, __th_2)
    } else {
        let ra = (if (ag >= 0) { ag } else { 16 });
        let rb = (if (bg >= 0) { bg } else { 16 });
        let rc = (if (cg >= 0) { cg } else { 16 });
        let st1 = (if (ag < 0) { xa_be_a64_load_op_gpr(op_a, 16, loc_map, vmap, fr, None, data_map, st) } else { (if (bg < 0) { xa_be_a64_load_op_gpr(op_b, 16, loc_map, vmap, fr, None, data_map, st) } else { (if (cg < 0) { xa_be_a64_load_op_gpr(op_c, 16, loc_map, vmap, fr, None, data_map, st) } else { st }) }) });
        let __th_1 = st1;
        let __th_2 = xa_be_a64_emit(vec![mop, rd, ra, rb, rc], __th_1);
        xa_be_a64_store_gpr(dst_xloc, rd, __th_2)
    }
}

/// Per-instruction entry of the block lowering loop: the 3-instruction 64-bit rotate idiom first
/// (`xa-be-a64-try-rotate`), then the 2-instruction isel fusions of `xa-be-a64-lower-blk-insts-fuse`.
// local
fn xa_be_a64_lower_blk_insts_op(insts: Val, i: Val, n: Val, bstart: Val, air_fn: Val, ctx: Val, st0: Val, ins: Val, op0: Val, c0: Val) -> Val {
    let st = xa_be_a64_ev_mark(ctx, i, xa_dws_x64_ckpt_at(insts, i, st0));
    let rot = if ((c0 == 108) && (op0.len() > 2) && (al_at(op0, 2) == 115)) {
        xa_be_a64_try_rotate(insts, i, n, air_fn, ctx, st)
    } else {
        None
    };
    if rot.is_none() {
        xa_be_a64_lower_blk_insts_fuse(insts, i, n, bstart, air_fn, ctx, st, ins, op0, c0)
    } else {
        xa_be_a64_lower_blk_insts(insts, al_wrap((i + 3)), n, bstart, air_fn, ctx, rot)
    }
}

/// Sequentially lower a block's non-fused instructions, decoding each opcode string once and gating 2-op isel fusions on leading bytes.
// local
fn xa_be_a64_lower_blk_insts_fuse(insts: Val, i: Val, n: Val, bstart: Val, air_fn: Val, ctx: Val, st: Val, ins: Val, op0: Val, c0: Val) -> Val {
    if (i >= n) {
        st
    } else if (al_wrap((i + 1)) < n) {
        let ins1 = xa_air_v_inst_at(insts, al_wrap((i + 1)));
        let op1 = xa_be_a64_op_str(xa_air_inst_op(ins1));
        let c01 = (if (op1.len() > 0) { al_at(op1, 0) } else { 0 });
        if ((c0 == 108) && (c01 == 108)) {
            let c20 = (if (op0.len() > 2) { al_at(op0, 2) } else { 0 });
            let c21 = (if (op1.len() > 2) { al_at(op1, 2) } else { 0 });
            let use_cnt_m = al_at(ctx, 8);
            let loc_map = al_at(ctx, 2);
            let vmap = al_at(ctx, 3);
            let fr = al_at(ctx, 4);
            if ((((c21 == 122) && (op1 == "l.zext")) || ((c21 == 115) && (op1 == "l.sext"))) &&
                (c20 == 108) &&
                ((op0 == "l.load") ||
                    (op0 == "l.load.imm") ||
                    (op0 == "l.load.vol") ||
                    (op0 == "l.load.acq") ||
                    (op0 == "l.load.sc") ||
                    (op0 == "l.loadx")) &&
                (!((xa_be_a64_fusible_load_ext_kind(ins, ins1, use_cnt_m)).is_none()))) {
                let zext_p = (op1 == "l.zext");
                let zd0 = head(xa_air_inst_dsts(ins1));
                let zd0_xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(zd0), loc_map, vmap, fr);
                let dty0 = xa_air_v_dst_type(head(xa_air_inst_dsts(ins)));
                let st1 = if (op0 == "l.loadx") {
                    xa_be_a64_emit_loadx_ex(
                        zd0_xloc,
                        xa_air_inst_args(ins),
                        dty0,
                        zext_p,
                        loc_map,
                        vmap,
                        fr,
                        al_at(ctx, 1),
                        st
                    )
                } else {
                    xa_be_a64_emit_load_ex(
                        zd0_xloc,
                        xa_air_inst_args(ins),
                        dty0,
                        ((op0 == "l.load.acq") || (op0 == "l.load.sc")),
                        zext_p,
                        loc_map,
                        vmap,
                        fr,
                        al_at(ctx, 1),
                        st
                    )
                };
                xa_be_a64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, st1)
            } else if ((c21 == 115) && (op1 == "l.select")) {
                let cs_m = xa_be_a64_match_cmp_select(ins, ins1, use_cnt_m, loc_map, vmap, fr);
                if (!cs_m.is_none()) {
                    xa_be_a64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, xa_be_a64_emit_fused_cmp_select(cs_m, ins, air_fn, ctx, st))
                } else {
                    let ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))));
                    let st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0);
                    xa_be_a64_lower_blk_insts_op(insts, al_wrap((i + 1)), n, bstart, air_fn, ctx, st1, ins1, op1, c01)
                }
            } else if ((c20 == 97) && (c21 == 115) && (op0 == "l.and") && (op1 == "l.shr")) {
                let bf_m = xa_be_a64_match_and_shr_ubfx(ins, ins1, use_cnt_m, loc_map, vmap, fr);
                if (!bf_m.is_none()) {
                    xa_be_a64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, xa_be_a64_emit_fused_bfx(bf_m, ctx, st))
                } else {
                    let ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))));
                    let st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0);
                    xa_be_a64_lower_blk_insts_op(insts, al_wrap((i + 1)), n, bstart, air_fn, ctx, st1, ins1, op1, c01)
                }
            } else if ((c20 == 115) && (c21 == 115) && (op0 == "l.shl") && ((op1 == "l.sar") || (op1 == "l.shr"))) {
                let bf_m = xa_be_a64_match_shl_rsh_bfx(ins, ins1, op1, use_cnt_m, loc_map, vmap, fr);
                if (!bf_m.is_none()) {
                    xa_be_a64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, xa_be_a64_emit_fused_bfx(bf_m, ctx, st))
                } else {
                    let ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))));
                    let st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0);
                    xa_be_a64_lower_blk_insts_op(insts, al_wrap((i + 1)), n, bstart, air_fn, ctx, st1, ins1, op1, c01)
                }
            } else if ((c20 == 115) && (c21 == 97) && ((op0 == "l.shr") || (op0 == "l.sar")) && (op1 == "l.and")) {
                let ub_m = xa_be_a64_match_ubfx(ins, ins1, use_cnt_m, loc_map, vmap, fr);
                if (!ub_m.is_none()) {
                    xa_be_a64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, xa_be_a64_emit_fused_ubfx(ub_m, ctx, st))
                } else {
                    let sa_m = xa_be_a64_match_shift_alu(ins, ins1, use_cnt_m, loc_map, vmap, fr);
                    if (!sa_m.is_none()) {
                        xa_be_a64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, xa_be_a64_emit_fused_shift_alu(sa_m, ctx, st))
                    } else {
                        let ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))));
                        let st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0);
                        xa_be_a64_lower_blk_insts_op(insts, al_wrap((i + 1)), n, bstart, air_fn, ctx, st1, ins1, op1, c01)
                    }
                }
            } else if ((c20 == 115) &&
                ((op0 == "l.shl") || (op0 == "l.shr") || (op0 == "l.sar")) &&
                ((op1 == "l.add") ||
                    (op1 == "l.ptr.add") ||
                    (op1 == "l.sub") ||
                    (op1 == "l.and") ||
                    (op1 == "l.or") ||
                    (op1 == "l.xor"))) {
                let sa_m = xa_be_a64_match_shift_alu(ins, ins1, use_cnt_m, loc_map, vmap, fr);
                if (!sa_m.is_none()) {
                    xa_be_a64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, xa_be_a64_emit_fused_shift_alu(sa_m, ctx, st))
                } else {
                    let ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))));
                    let st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0);
                    xa_be_a64_lower_blk_insts_op(insts, al_wrap((i + 1)), n, bstart, air_fn, ctx, st1, ins1, op1, c01)
                }
            } else if ((c20 == 109) && (op0 == "l.mul") && ((op1 == "l.add") || (op1 == "l.sub"))) {
                let ma_m = xa_be_a64_match_mul_addsub(ins, ins1, use_cnt_m, loc_map, vmap, fr);
                if (!ma_m.is_none()) {
                    xa_be_a64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, xa_be_a64_emit_fused_mul_addsub(ma_m, ctx, st))
                } else {
                    let ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))));
                    let st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0);
                    xa_be_a64_lower_blk_insts_op(insts, al_wrap((i + 1)), n, bstart, air_fn, ctx, st1, ins1, op1, c01)
                }
            } else {
                let ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))));
                let st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0);
                xa_be_a64_lower_blk_insts_op(insts, al_wrap((i + 1)), n, bstart, air_fn, ctx, st1, ins1, op1, c01)
            }
        } else {
            let ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))));
            let st1 = xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0);
            xa_be_a64_lower_blk_insts_op(insts, al_wrap((i + 1)), n, bstart, air_fn, ctx, st1, ins1, op1, c01)
        }
    } else {
        let ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))));
        xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, op0, c0)
    }
}

/// Sequentially lower a block's non-fused instructions, gating 2-op isel fusions in O(1) on opcode strings.
pub fn xa_be_a64_lower_blk_insts(insts: Val, i: Val, n: Val, bstart: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    if (i >= n) {
        st
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op0 = xa_be_a64_op_str(xa_air_inst_op(ins));
        let c0 = (if (op0.len() > 0) { al_at(op0, 0) } else { 0 });
        xa_be_a64_lower_blk_insts_op(insts, i, n, bstart, air_fn, ctx, st, ins, op0, c0)
    }
}

/// Lower the 64-bit rotate idiom at index i (`xa-air-rotl-match`, both shift halves used only by the combine) as
/// one `ror xd, xn, #(64-k)` (EXTR) from x's register into the destination's (x16 when spilled). Returns the new
/// state, or nil. Writing d two instructions early is safe: only x and the dead halves end their lives in the window.
pub fn xa_be_a64_try_rotate(insts: Val, i: Val, n: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let m = xa_air_rotl_match(insts, i, n, xa_air_fn_valtbl(air_fn));
    if (m.is_none() ||
        (!(xa_be_a64_use_cnt_get(al_at(ctx, 8), nth(3, m)) == 1)) ||
        (!(xa_be_a64_use_cnt_get(al_at(ctx, 8), nth(4, m)) == 1))) {
        None
    } else {
        let loc_map = al_at(ctx, 2);
        let vmap = al_at(ctx, 3);
        let fr = al_at(ctx, 4);
        let d_xloc = xa_be_a64_vreg_loc(nth(2, m), loc_map, vmap, fr);
        let dg = xa_be_a64_op_gpr_id(d_xloc);
        let rd = (if (dg >= 0) { dg } else { 16 });
        let xg = xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(head(m), loc_map, vmap, fr));
        let rn = (if (xg >= 0) { xg } else { rd });
        let st1 = if (xg >= 0) {
            st
        } else {
            xa_be_a64_load_op_gpr(vec![sym("var"), head(m)], rd, loc_map, vmap, fr, None, al_at(ctx, 1), st)
        };
        let __th_1 = st1;
        let __th_2 = xa_be_a64_emit(vec![sym("ror-i64"), rd, rn, al_wrap((64 - nth(1, m)))], __th_1);
        xa_be_a64_store_gpr(d_xloc, rd, __th_2)
    }
}

/// Single-dispatch branch-fusion classifier checking `last-ins` and `br-cond-only-in-term-p` at most once per `br` block.
/// Returns `(cons 'tbz m)`, `(cons 'tst m)`, `(cons 'shc m)`, `'fuse`, or `nil`.
// local
fn xa_be_a64_match_br_fusion(insts: Val, ni: Val, term: Val, use_cnt_m: Val, air_fn: Val, ctx: Val, from_bjoin_p: Val) -> Val {
    let targs = xa_air_term_args(term);
    if (targs.is_none() || (!(al_eq(xa_air_v_op_tag(head(targs)), sym("var"))))) {
        None
    } else {
        let cname = xa_air_v_op_arg1(head(targs));
        let last_ins = xa_air_v_inst_at(insts, al_wrap((ni - 1)));
        let lop = xa_be_a64_op_str(xa_air_inst_op(last_ins));
        let ldsts = xa_air_inst_dsts(last_ins);
        if (al_truthy(&(xa_be_a64_cmp_op_p(lop))) || (lop == "l.fcmp")) {
            if (!(pairp(ldsts) &&
                tail(ldsts).is_none() &&
                (xa_air_v_dst_name(head(ldsts)) == cname) &&
                al_truthy(&(xa_be_a64_br_cond_only_in_term_p(cname, targs, use_cnt_m, air_fn, al_at(ctx, 7), from_bjoin_p))))) {
                None
            } else if ((ni < 2) || (lop == "l.fcmp")) {
                sym("fuse")
            } else {
                let prev_ins = xa_air_v_inst_at(insts, al_wrap((ni - 2)));
                let pop = xa_be_a64_op_str(xa_air_inst_op(prev_ins));
                if ((pop == "l.and") && ((lop == "l.eq") || (lop == "l.ne"))) {
                    let tbz_m = xa_be_a64_match_tbz_br_ex(insts, ni, term, use_cnt_m, air_fn, al_at(ctx, 7), from_bjoin_p);
                    if (!tbz_m.is_none()) {
                        cons(sym("tbz"), tbz_m)
                    } else {
                        let tst_m = xa_be_a64_match_tst_br_ex(insts, ni, term, use_cnt_m, ctx, air_fn, from_bjoin_p);
                        if (!tst_m.is_none()) {
                            cons(sym("tst"), tst_m)
                        } else {
                            sym("fuse")
                        }
                    }
                } else if ((pop == "l.shl") || (pop == "l.shr") || (pop == "l.sar")) {
                    let shc_m = xa_be_a64_match_shift_cmp_br_ex(insts, ni, term, use_cnt_m, ctx, air_fn, from_bjoin_p);
                    if (!shc_m.is_none()) {
                        cons(sym("shc"), shc_m)
                    } else {
                        sym("fuse")
                    }
                } else {
                    sym("fuse")
                }
            }
        } else if ((lop == "l.add.ovf") ||
            (lop == "l.sub.ovf") ||
            (lop == "l.mul.ovf") ||
            (lop == "l.add.c") ||
            (lop == "l.sub.c")) {
            if (pairp(ldsts) &&
                pairp(tail(ldsts)) &&
                (xa_air_v_dst_name(nth(1, ldsts)) == cname) &&
                al_truthy(&(xa_be_a64_br_cond_only_in_term_p(cname, targs, use_cnt_m, air_fn, al_at(ctx, 7), from_bjoin_p)))) {
                sym("fuse")
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Emit all blocks in hot-before-cold order with sandbox loop-header fuel checks, handler entries, and branch fusion.
pub fn xa_be_a64_lower_blks_loop(ord: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    if ord.is_none() {
        st
    } else {
        let bid = head(ord);
        let next_bid = (if pairp(tail(ord)) { head(tail(ord)) } else { None });
        let blk = xa_air_v_blk_at(xa_air_fn_blocks(air_fn), bid);
        let blbl = xa_be_a64_block_label(al_at(ctx, 6), bid);
        let ivinfo = xa_air_ra_res_ivinfo(al_at(ctx, 5));
        let bsh = xa_air_ra_ivinfo_blk_spans(ivinfo).get(bid);
        let bstart = (if bsh.is_none() { 0 } else { head(bsh) });
        let st0 = xa_be_a64_emit(vec![sym("lbl"), blbl], xa_be_a64_ev_mark(ctx, al_wrap((-1 - bid)), st));
        let jmap = (if (ctx.len() > 11) { al_at(ctx, 11) } else { None });
        let jlbl = (if jmap.is_none() { None } else { jmap.get(bid) });
        let st0a = (if jlbl.is_none() { st0 } else { xa_be_a64_emit(vec![sym("lbl"), jlbl], st0) });
        let battrs = xa_air_blk_attrs(blk);
        let lh_tick_p = if al_truthy(&(xa_cmod_sandbox_p(nth(2, st0a)))) {
            if pairp(battrs) {
                if al_truthy(&(xa_air_v_has_attr_p(battrs, "loop-header"))) {
                    (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "noguard")))))
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let st0b = (if al_truthy(&(lh_tick_p)) { xa_be_a64_emit_sb_fuel(st0a) } else { st0a });
        let handler_p = (if pairp(battrs) { xa_air_v_has_attr_p(battrs, "handler") } else { None });
        let st1 = (if al_truthy(&(handler_p)) { xa_be_a64_emit_handler_entry(blk, ctx, st0b) } else { st0b });
        let insts = xa_air_blk_insts(blk);
        let ni = xa_air_v_ninsts(insts);
        let orig_term = xa_air_blk_term(blk);
        let bjoin_m = al_at(ctx, 9);
        let term = (if bjoin_m.is_none() { orig_term } else { xa_be_a64_norm_term_bjoin(orig_term, bjoin_m) });
        let from_bjoin_p = (!(al_eq(term, orig_term)));
        let bfus = if ((ni > 0) && (!term.is_none()) && (xa_be_a64_op_str(xa_air_term_op(term)) == "br")) {
            xa_be_a64_match_br_fusion(insts, ni, term, al_at(ctx, 8), air_fn, ctx, from_bjoin_p)
        } else {
            None
        };
        let emit_n = (if pairp(bfus) { al_wrap((ni - 2)) } else { (if al_eq(bfus, sym("fuse")) { al_wrap((ni - 1)) } else { ni }) });
        let st2 = xa_be_a64_ev_mark(ctx, ni, xa_dws_a64_ckpt_end(
            insts,
            emit_n,
            term,
            xa_be_a64_lower_blk_insts(insts, 0, emit_n, bstart, air_fn, ctx, st1)
        ));
        let st3 = (if pairp(bfus) { {
            let fk = head(bfus);
            let fm = tail(bfus);
            if al_eq(fk, sym("tbz")) {
                xa_be_a64_lower_tbz_br(nth(0, fm), nth(1, fm), nth(2, fm), bid, term, next_bid, air_fn, ctx, st2)
            } else if al_eq(fk, sym("tst")) {
                xa_be_a64_lower_tst_br(fm, bid, term, next_bid, air_fn, ctx, st2)
            } else {
                xa_be_a64_lower_shift_cmp_br(fm, bid, term, next_bid, air_fn, ctx, st2)
            }
        } } else { (if al_eq(bfus, sym("fuse")) { xa_be_a64_lower_fused_br(bid, xa_air_v_inst_at(insts, al_wrap((ni - 1))), term, next_bid, air_fn, ctx, st2) } else { xa_be_a64_lower_term(bid, term, next_bid, air_fn, ctx, st2) }) });
        xa_be_a64_lower_blks_loop(tail(ord), air_fn, ctx, st3)
    }
}

/// `st` with the evidence marker `(air-mark k)` on both code streams when `ctx` records AIR emission ranges for the
/// dump evidence (slot 15): `k >= 0` opens instruction `k` of the current block (the terminator is `k = ninsts`),
/// `k < 0` opens block `-1 - k`. xa-be-a64-ev-strip removes every marker before the post-emission passes.
pub fn xa_be_a64_ev_mark(ctx: Val, k: Val, st: Val) -> Val {
    if ((ctx.len() > 15) && (!((al_at(ctx, 15)).is_none()))) {
        let m = vec![sym("air-mark"), k];
        cons(cons(m, head(st)), cons(cons(m, head(tail(st))), tail(tail(st))))
    } else {
        st
    }
}

/// Defer non-entry `cold` blocks after hot blocks to improve I-cache locality and keep branches short.
pub fn xa_be_a64_partition_cold_order_ex(ord: Val, blks: Val, bjoin_m: Val, hot_acc: Val, cold_acc: Val) -> Val {
    if ord.is_none() {
        xa_append_fast(reverse(hot_acc), reverse(cold_acc))
    } else {
        let bid = head(ord);
        let blk = xa_air_v_blk_at(blks, bid);
        let top = xa_air_inst_op(xa_air_blk_term(blk));
        let cold_p = if (!(bid == 0)) {
            al_or(
                if pairp(xa_air_blk_attrs(blk)) {
                    xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")
                } else {
                    None
                },
                || (
                    al_eq(top, sym("trap")) ||
                    (
                        (top == "trap") ||
                        (
                            al_eq(top, sym("unreachable")) ||
                            ((top == "unreachable") || ((!bjoin_m.is_none()) && bjoin_m.contains_key(xa_air_blk_name(blk))))
                        )
                    )
                )
            )
        } else {
            None
        };
        if al_truthy(&(cold_p)) {
            xa_be_a64_partition_cold_order_ex(tail(ord), blks, bjoin_m, hot_acc, cons(bid, cold_acc))
        } else {
            xa_be_a64_partition_cold_order_ex(tail(ord), blks, bjoin_m, cons(bid, hot_acc), cold_acc)
        }
    }
}

/// Partition RA block order with cold blocks deferred and no boolean-join cold overrides.
pub fn xa_be_a64_partition_cold_order(ord: Val, blks: Val, hot_acc: Val, cold_acc: Val) -> Val {
    xa_be_a64_partition_cold_order_ex(ord, blks, None, hot_acc, cold_acc)
}

/// Reserve one contiguous integer label range for `n` blocks, avoiding `n` HAMT insertions.
pub fn xa_be_a64_reserve_blk_lbls(n: Val, cmod: Val) -> Val {
    let rest = tail(cmod);
    let ids = tail(rest);
    let base = head(ids);
    cons(base, cons(head(cmod), cons(head(rest), cons(al_wrap((base + n)), tail(ids)))))
}

/// Resolve a block id by addition on the contiguous native path, falling back to map lookup for direct fixtures.
pub fn xa_be_a64_block_label(labels: Val, bid: Val) -> Val {
    if numberp(labels) {
        if bid.is_none() {
            None
        } else {
            al_wrap((labels + bid))
        }
    } else {
        labels.get(bid)
    }
}

/// Pre-allocate a unique local label for every block id in the function.
pub fn xa_be_a64_alloc_blk_lbls(i: Val, n: Val, lbl_map: Val, cmod: Val) -> Val {
    if (i >= n) {
        cons(lbl_map, cmod)
    } else {
        let lp = xa_cmod_label(".Lb_", cmod);
        xa_be_a64_alloc_blk_lbls(al_wrap((i + 1)), n, map_put(lbl_map, i, head(lp)), tail(lp))
    }
}

/// Check that an IR immediate operand is an exact fixnum (rejecting floats and out-of-range BigInts).
pub fn xa_be_a64_chk_fx_p(x: Val) -> Val {
    (if numberp(x) { (if (!f64p(x)) { xa_be_a64_fixnum_fits(x) } else { None }) } else { None })
}

/// Validate that an IR register operand is an integer in 0..31.
pub fn xa_be_a64_chk_reg31_p(r: Val) -> Val {
    (if al_truthy(&(xa_be_a64_chk_fx_p(r))) { ((r >= 0) && (r <= 31)) } else { None })
}

/// Validate that an IR GPR operand is in 0..30 (rejecting SP/XZR=31 where disallowed, e.g. `cbz`/`tbz`).
pub fn xa_be_a64_chk_gpr30_p(r: Val) -> Val {
    (if al_truthy(&(xa_be_a64_chk_fx_p(r))) { ((r >= 0) && (r <= 30)) } else { None })
}

/// Validate that a condition code string is a legal ARMv8 condition mnemonic.
pub fn xa_be_a64_chk_cc_p(cc: Val) -> Val {
    (
        stringp(cc) &&
        (
            (cc == "eq") ||
            (
                (cc == "e") ||
                (
                    (cc == "ne") ||
                    (
                        (cc == "cs") ||
                        (
                            (cc == "hs") ||
                            (
                                (cc == "ae") ||
                                (
                                    (cc == "cc") ||
                                    (
                                        (cc == "lo") ||
                                        (
                                            (cc == "b") ||
                                            (
                                                (cc == "mi") ||
                                                (
                                                    (cc == "s") ||
                                                    (
                                                        (cc == "pl") ||
                                                        (
                                                            (cc == "ns") ||
                                                            (
                                                                (cc == "vs") ||
                                                                (
                                                                    (cc == "o") ||
                                                                    (
                                                                        (cc == "vc") ||
                                                                        (
                                                                            (cc == "no") ||
                                                                            (
                                                                                (cc == "hi") ||
                                                                                (
                                                                                    (cc == "a") ||
                                                                                    (
                                                                                        (cc == "ls") ||
                                                                                        (
                                                                                            (cc == "be") ||
                                                                                            (
                                                                                                (cc == "ge") ||
                                                                                                (
                                                                                                    (cc == "lt") ||
                                                                                                    ((cc == "l") || ((cc == "gt") || ((cc == "g") || ((cc == "le") || (cc == "al")))))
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

/// Validate one emitted AArch64 IR instruction's mnemonic, register ranges, immediate widths,
/// scaled alignment, and ARMv8 constraints (such as `stlxr` status reg != value/base reg).
pub fn xa_be_a64_chk_one_inst(ins: Val, idx: Val, errs: Val) -> Val {
    if (!pairp(ins)) {
        cons(concat("non-pair A64 IR instruction at #", idx.to_string()), errs)
    } else {
        let op = head(ins);
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") {
            if (nth(1, ins)).is_none() {
                cons(concat("missing label name at #", idx.to_string()), errs)
            } else {
                errs
            }
        } else if __xar_case_k == sym("movz") || __xar_case_k == sym("movk") || __xar_case_k == sym("movn") {
            if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_a64_chk_fx_p(nth(2, ins)))) &&
                (nth(2, ins) >= 0) &&
                (nth(2, ins) <= 65535) &&
                al_truthy(&(xa_be_a64_chk_fx_p(nth(3, ins)))) &&
                (nth(3, ins) >= 0) &&
                (nth(3, ins) <= 3)) {
                errs
            } else {
                cons(concat("invalid movw operand at #", idx.to_string()), errs)
            }
        } else if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("clz") || __xar_case_k == sym("rbit") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("fsqrt-d") || __xar_case_k == sym("frintm-d") || __xar_case_k == sym("frintp-d") || __xar_case_k == sym("frintz-d") || __xar_case_k == sym("fmov-dd") || __xar_case_k == sym("fmov-dx") || __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("scvtf-dx") || __xar_case_k == sym("fcvtzs-xd") || __xar_case_k == sym("fsqrt-s") || __xar_case_k == sym("fmov-ss") || __xar_case_k == sym("fmov-sx") || __xar_case_k == sym("fmov-xs") || __xar_case_k == sym("fcvt-ds") || __xar_case_k == sym("fcvt-sd") || __xar_case_k == sym("fcvt-sh") || __xar_case_k == sym("fcvt-hs") || __xar_case_k == sym("cnt-8b") || __xar_case_k == sym("addv-8b") || __xar_case_k == sym("ldar-x") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("ldar-w") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("ldar-h") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("ldar-b") || __xar_case_k == sym("stlr-b") || __xar_case_k == sym("ldaxr-x") || __xar_case_k == sym("ldaxr-w") || __xar_case_k == sym("ldaxr-h") || __xar_case_k == sym("ldaxr-b") || __xar_case_k == sym("fcmp-d") || __xar_case_k == sym("fcmp-s") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-sp") || __xar_case_k == sym("cmp-r-asr63") || __xar_case_k == sym("tst-r") {
            if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins))))) {
                errs
            } else {
                cons(concat("invalid 2-reg operand at #", idx.to_string()), errs)
            }
        } else if __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("stlxr-b") {
            if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins)))) &&
                al_truthy(&(xa_be_a64_chk_reg31_p(nth(3, ins)))) &&
                (!(nth(1, ins) == nth(2, ins))) &&
                (!(nth(1, ins) == nth(3, ins)))) {
                errs
            } else {
                cons(concat("invalid stlxr operand at #", idx.to_string()), errs)
            }
        } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-ext") || __xar_case_k == sym("sub-ext") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("udiv32") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("fadd-d") || __xar_case_k == sym("fsub-d") || __xar_case_k == sym("fmul-d") || __xar_case_k == sym("fdiv-d") || __xar_case_k == sym("fadd-s") || __xar_case_k == sym("fsub-s") || __xar_case_k == sym("fmul-s") || __xar_case_k == sym("fdiv-s") || __xar_case_k == sym("crc32cb") || __xar_case_k == sym("crc32ch") || __xar_case_k == sym("crc32cw") || __xar_case_k == sym("crc32cx") || __xar_case_k == sym("v-sha1c") || __xar_case_k == sym("v-sha1p") || __xar_case_k == sym("v-sha1m") || __xar_case_k == sym("v-sha1su0") || __xar_case_k == sym("v-sha256h") || __xar_case_k == sym("v-sha256h2") || __xar_case_k == sym("v-sha256su1") || __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") || __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") {
            if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins)))) &&
                al_truthy(&(xa_be_a64_chk_reg31_p(nth(3, ins))))) {
                errs
            } else {
                cons(concat("invalid 3-reg operand at #", idx.to_string()), errs)
            }
        } else if __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") {
            if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins)))) &&
                al_truthy(&(xa_be_a64_chk_reg31_p(nth(3, ins)))) &&
                al_truthy(&(xa_be_a64_chk_fx_p(nth(4, ins)))) &&
                (nth(4, ins) >= 0) &&
                (nth(4, ins) <= 63)) {
                errs
            } else {
                cons(concat("invalid shifted 3-reg operand at #", idx.to_string()), errs)
            }
        } else if __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") {
            if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins)))) &&
                al_truthy(&(xa_be_a64_chk_fx_p(nth(3, ins)))) &&
                (nth(3, ins) >= 0) &&
                (nth(3, ins) <= 63)) {
                errs
            } else {
                cons(concat("invalid shifted cmp/tst operand at #", idx.to_string()), errs)
            }
        } else if __xar_case_k == sym("msub") || __xar_case_k == sym("madd") || __xar_case_k == sym("fmadd-d") || __xar_case_k == sym("fmadd-s") || __xar_case_k == sym("fmsub-d") || __xar_case_k == sym("fmsub-s") {
            if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins)))) &&
                al_truthy(&(xa_be_a64_chk_reg31_p(nth(3, ins)))) &&
                al_truthy(&(xa_be_a64_chk_reg31_p(nth(4, ins))))) {
                errs
            } else {
                cons(concat("invalid 4-reg operand at #", idx.to_string()), errs)
            }
        } else if __xar_case_k == sym("add-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("subs-i12") {
            if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins)))) &&
                al_truthy(&(xa_be_a64_chk_fx_p(nth(3, ins)))) &&
                (nth(3, ins) >= 0) &&
                (nth(3, ins) <= 4095)) {
                errs
            } else {
                cons(concat("invalid imm12 operand at #", idx.to_string()), errs)
            }
        } else if __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmn-i12") {
            if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_a64_chk_fx_p(nth(2, ins)))) &&
                (nth(2, ins) >= 0) &&
                (nth(2, ins) <= 4095)) {
                errs
            } else {
                cons(concat("invalid cmp-i operand at #", idx.to_string()), errs)
            }
        } else if __xar_case_k == sym("ccmp-i") {
            if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_a64_chk_fx_p(nth(2, ins)))) &&
                (nth(2, ins) >= 0) &&
                (nth(2, ins) <= 31) &&
                al_truthy(&(xa_be_a64_chk_fx_p(nth(3, ins)))) &&
                (nth(3, ins) >= 0) &&
                (nth(3, ins) <= 15) &&
                al_truthy(&(xa_be_a64_chk_cc_p(nth(4, ins))))) {
                errs
            } else {
                cons(concat("invalid ccmp-i operand at #", idx.to_string()), errs)
            }
        } else if __xar_case_k == sym("ror-i32") {
            if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins)))) &&
                al_truthy(&(xa_be_a64_chk_fx_p(nth(3, ins)))) &&
                (nth(3, ins) >= 0) &&
                (nth(3, ins) <= 31)) {
                errs
            } else {
                cons(concat("invalid ror-i32 operand at #", idx.to_string()), errs)
            }
        } else if __xar_case_k == sym("ror-i64") {
            if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins)))) &&
                al_truthy(&(xa_be_a64_chk_fx_p(nth(3, ins)))) &&
                (nth(3, ins) >= 0) &&
                (nth(3, ins) <= 63)) {
                errs
            } else {
                cons(concat("invalid ror-i64 operand at #", idx.to_string()), errs)
            }
        } else if __xar_case_k == sym("and-bm") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") {
            if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins)))) &&
                al_truthy(&(xa_be_a64_chk_fx_p(nth(3, ins)))) &&
                (nth(3, ins) >= 0) &&
                (nth(3, ins) <= 63) &&
                al_truthy(&(xa_be_a64_chk_fx_p(nth(4, ins)))) &&
                (nth(4, ins) >= 0) &&
                (nth(4, ins) <= 63)) {
                errs
            } else {
                cons(concat("invalid bitfield operand at #", idx.to_string()), errs)
            }
        } else if __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") {
            if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_a64_chk_fx_p(nth(2, ins)))) &&
                (nth(2, ins) >= 0) &&
                (nth(2, ins) <= 63) &&
                al_truthy(&(xa_be_a64_chk_fx_p(nth(3, ins)))) &&
                (nth(3, ins) >= 0) &&
                (nth(3, ins) <= 63)) {
                errs
            } else {
                cons(concat("invalid tst-bm operand at #", idx.to_string()), errs)
            }
        } else if __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("fcsel-d") {
            if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins)))) &&
                al_truthy(&(xa_be_a64_chk_reg31_p(nth(3, ins)))) &&
                al_truthy(&(xa_be_a64_chk_cc_p(nth(4, ins))))) {
                errs
            } else {
                cons(concat("invalid csel operand at #", idx.to_string()), errs)
            }
        } else if __xar_case_k == sym("cset") {
            if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_a64_chk_cc_p(nth(2, ins))))) {
                errs
            } else {
                cons(concat("invalid cset operand at #", idx.to_string()), errs)
            }
        } else if __xar_case_k == sym("ldur-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("stur-q") {
            if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins)))) &&
                al_truthy(&(xa_be_a64_chk_fx_p(nth(3, ins)))) &&
                (nth(3, ins) >= -256) &&
                (nth(3, ins) <= 255)) {
                errs
            } else {
                cons(concat("invalid unscaled mem simm9 operand at #", idx.to_string()), errs)
            }
        } else if __xar_case_k == sym("ldr-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("str-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("str-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("str-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("str-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("str-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("str-q") {
            let sc = (if (al_eq(op, sym("ldr-x")) ||
                al_eq(op, sym("str-x")) ||
                al_eq(op, sym("ldr-d")) ||
                al_eq(op, sym("str-d"))) { 8 } else { (if (al_eq(op, sym("ldr-w")) ||
                al_eq(op, sym("str-w")) ||
                al_eq(op, sym("ldrsw-x")) ||
                al_eq(op, sym("ldr-s")) ||
                al_eq(op, sym("str-s"))) { 4 } else { (if (al_eq(op, sym("ldr-h")) || al_eq(op, sym("str-h")) || al_eq(op, sym("ldrsh-x"))) { 2 } else { (if (al_eq(op, sym("ldr-q")) || al_eq(op, sym("str-q"))) { 16 } else { 1 }) }) }) });
            if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins)))) &&
                al_truthy(&(xa_be_a64_chk_fx_p(nth(3, ins)))) &&
                (nth(3, ins) >= 0) &&
                (nth(3, ins) <= al_wrap((4095 * sc))) &&
                (al_mod(nth(3, ins), sc) == 0)) {
                errs
            } else {
                cons(concat("invalid scaled mem operand at #", idx.to_string()), errs)
            }
        } else if __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("str-rq") {
            if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins)))) &&
                al_truthy(&(xa_be_a64_chk_reg31_p(nth(3, ins)))) &&
                al_truthy(&(xa_be_a64_chk_fx_p(nth(4, ins)))) &&
                ((nth(4, ins) == 0) || (nth(4, ins) == 1))) {
                errs
            } else {
                cons(concat("invalid reg-offset mem operand at #", idx.to_string()), errs)
            }
        } else {
            xa_be_a64_chk_one_inst_g2(ins, idx, errs, op)
        }
    }
}

/// Dispatch group 2 of `xa-be-a64-chk-one-inst` covering the `stp-pre stp-off stp-d-off stp-q-off` through `v-movi0` arms, split out to
/// respect the function size cap; it also holds the original fallback.
// local
fn xa_be_a64_chk_one_inst_g2(ins: Val, idx: Val, errs: Val, op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("stp-pre") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-q-off") {
        if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
            al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins)))) &&
            al_truthy(&(xa_be_a64_chk_reg31_p(nth(3, ins)))) &&
            al_truthy(&(xa_be_a64_chk_fx_p(nth(4, ins)))) &&
            (nth(4, ins) >= -64) &&
            (nth(4, ins) <= 63)) {
            errs
        } else {
            cons(concat("invalid stp pair operand at #", idx.to_string()), errs)
        }
    } else if __xar_case_k == sym("ldp-post") || __xar_case_k == sym("ldp-off") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("ldp-q-off") {
        if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
            al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins)))) &&
            (!(nth(1, ins) == nth(2, ins))) &&
            al_truthy(&(xa_be_a64_chk_reg31_p(nth(3, ins)))) &&
            al_truthy(&(xa_be_a64_chk_fx_p(nth(4, ins)))) &&
            (nth(4, ins) >= -64) &&
            (nth(4, ins) <= 63)) {
            errs
        } else {
            cons(concat("invalid ldp pair operand at #", idx.to_string()), errs)
        }
    } else if __xar_case_k == sym("b") || __xar_case_k == sym("bl") {
        if (nth(1, ins)).is_none() {
            cons(concat("missing branch target at #", idx.to_string()), errs)
        } else {
            errs
        }
    } else if __xar_case_k == sym("bcond") {
        if (al_truthy(&(xa_be_a64_chk_cc_p(nth(1, ins)))) && (!((nth(2, ins)).is_none()))) {
            errs
        } else {
            cons(concat("invalid bcond operand at #", idx.to_string()), errs)
        }
    } else if __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") {
        if (al_truthy(&(xa_be_a64_chk_gpr30_p(nth(1, ins)))) && (!((nth(2, ins)).is_none()))) {
            errs
        } else {
            cons(concat("invalid cbz/cbnz operand at #", idx.to_string()), errs)
        }
    } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
        if (al_truthy(&(xa_be_a64_chk_gpr30_p(nth(1, ins)))) &&
            al_truthy(&(xa_be_a64_chk_fx_p(nth(2, ins)))) &&
            (nth(2, ins) >= 0) &&
            (nth(2, ins) <= 63) &&
            (!((nth(3, ins)).is_none()))) {
            errs
        } else {
            cons(concat("invalid tbz/tbnz operand at #", idx.to_string()), errs)
        }
    } else if __xar_case_k == sym("adr-lbl") {
        if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) && (!((nth(2, ins)).is_none()))) {
            errs
        } else {
            cons(concat("invalid adr-lbl operand at #", idx.to_string()), errs)
        }
    } else if __xar_case_k == sym("adr-lbl-add") {
        if (al_truthy(&(xa_be_a64_chk_gpr30_p(nth(1, ins)))) &&
            (!((nth(2, ins)).is_none())) &&
            al_truthy(&(xa_be_a64_chk_fx_p(nth(3, ins)))) &&
            (nth(3, ins) >= 0) &&
            (nth(3, ins) <= 7)) {
            errs
        } else {
            cons(concat("invalid adr-lbl-add operand at #", idx.to_string()), errs)
        }
    } else if __xar_case_k == sym("adr-ldr-x") {
        if (al_truthy(&(xa_be_a64_chk_gpr30_p(nth(1, ins)))) && (!((nth(2, ins)).is_none()))) {
            errs
        } else {
            cons(concat("invalid adr-ldr-x operand at #", idx.to_string()), errs)
        }
    } else if __xar_case_k == sym("adr-str-x") {
        if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
            al_truthy(&(xa_be_a64_chk_gpr30_p(nth(2, ins)))) &&
            (!(nth(1, ins) == nth(2, ins))) &&
            (!((nth(3, ins)).is_none()))) {
            errs
        } else {
            cons(concat("invalid adr-str-x operand at #", idx.to_string()), errs)
        }
    } else if __xar_case_k == sym("br") || __xar_case_k == sym("blr") || __xar_case_k == sym("msr-tpidr") || __xar_case_k == sym("mrs-tpidr") || __xar_case_k == sym("mrs-cntvct") || __xar_case_k == sym("dc-cvau") || __xar_case_k == sym("dc-cvac") || __xar_case_k == sym("dc-civac") || __xar_case_k == sym("dc-ivac") || __xar_case_k == sym("ic-ivau") || __xar_case_k == sym("mrs-ctr-el0") {
        if al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) {
            errs
        } else {
            cons(concat("invalid single-reg operand at #", idx.to_string()), errs)
        }
    } else if __xar_case_k == sym("mrs-sysreg") || __xar_case_k == sym("msr-sysreg") {
        if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
            al_truthy(&(xa_be_a64_chk_fx_p(nth(2, ins)))) &&
            (nth(2, ins) >= 0) &&
            (nth(2, ins) <= 32767)) {
            errs
        } else {
            cons(concat("invalid sysreg operand at #", idx.to_string()), errs)
        }
    } else if __xar_case_k == sym("ret") || __xar_case_k == sym("nop") || __xar_case_k == sym("align8") || __xar_case_k == sym("align16") || __xar_case_k == sym("align32") || __xar_case_k == sym("dmb-oshld") || __xar_case_k == sym("dmb-osh") || __xar_case_k == sym("dmb-ishld") || __xar_case_k == sym("dmb-ish") || __xar_case_k == sym("dsb-ish") || __xar_case_k == sym("dsb-ishst") || __xar_case_k == sym("dsb-sy") || __xar_case_k == sym("isb") || __xar_case_k == sym("wfi") || __xar_case_k == sym("yield") || __xar_case_k == sym("clrex") {
        errs
    } else if __xar_case_k == sym("svc") || __xar_case_k == sym("hvc") || __xar_case_k == sym("smc") || __xar_case_k == sym("brk") {
        if (al_truthy(&(xa_be_a64_chk_fx_p(nth(1, ins)))) && (nth(1, ins) >= 0) && (nth(1, ins) <= 65535)) {
            errs
        } else {
            cons(concat("invalid svc/brk imm at #", idx.to_string()), errs)
        }
    } else if __xar_case_k == sym("v-add") || __xar_case_k == sym("v-sub") || __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") || __xar_case_k == sym("v-cmeq") || __xar_case_k == sym("v-cmgt") || __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fmls") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") || __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") || __xar_case_k == sym("v-eor") || __xar_case_k == sym("v-bsl") {
        if (al_truthy(&(xa_be_a64_chk_v_arr_p(op, nth(1, ins)))) &&
            al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins)))) &&
            al_truthy(&(xa_be_a64_chk_reg31_p(nth(3, ins)))) &&
            al_truthy(&(xa_be_a64_chk_reg31_p(nth(4, ins))))) {
            errs
        } else {
            cons(concat("invalid NEON 3-reg operand at #", idx.to_string()), errs)
        }
    } else if __xar_case_k == sym("v-smull-h8") || __xar_case_k == sym("v-smull2-h8") || __xar_case_k == sym("v-smull-s4") || __xar_case_k == sym("v-smull2-s4") || __xar_case_k == sym("v-addp-s4") || __xar_case_k == sym("v-sdot-s4") || __xar_case_k == sym("v-zip1-d") {
        if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
            al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins)))) &&
            al_truthy(&(xa_be_a64_chk_reg31_p(nth(3, ins))))) {
            errs
        } else {
            cons(concat("invalid signed-dot 3-reg operand at #", idx.to_string()), errs)
        }
    } else if __xar_case_k == sym("v-mov") || __xar_case_k == sym("v-fcvtl") || __xar_case_k == sym("v-fcvtl2") || __xar_case_k == sym("v-fcvtl-h") || __xar_case_k == sym("v-fcvtl2-h") || __xar_case_k == sym("v-fcvtn-h") || __xar_case_k == sym("v-fcvtn2-h") || __xar_case_k == sym("v-sxtl") || __xar_case_k == sym("v-addp-d") || __xar_case_k == sym("v-faddp-d") || __xar_case_k == sym("v-rev32") || __xar_case_k == sym("v-sha1h") || __xar_case_k == sym("v-sha1su1") || __xar_case_k == sym("v-sha256su0") || __xar_case_k == sym("v-saddlp-s4") {
        if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
            al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins))))) {
            errs
        } else {
            cons(concat("invalid NEON 2-reg operand at #", idx.to_string()), errs)
        }
    } else if __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") || __xar_case_k == sym("v-dup-gpr") || __xar_case_k == sym("v-fsqrt") {
        if (al_truthy(&(xa_be_a64_chk_v_arr_p(op, nth(1, ins)))) &&
            al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins)))) &&
            al_truthy(&(xa_be_a64_chk_reg31_p(nth(3, ins))))) {
            errs
        } else {
            cons(concat("invalid NEON arrangement/register operand at #", idx.to_string()), errs)
        }
    } else if __xar_case_k == sym("v-ushr") || __xar_case_k == sym("v-usra") {
        if (al_truthy(&(xa_be_a64_chk_v_arr_p(op, nth(1, ins)))) &&
            al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins)))) &&
            al_truthy(&(xa_be_a64_chk_reg31_p(nth(3, ins)))) &&
            al_truthy(&(xa_be_a64_chk_fx_p(nth(4, ins)))) &&
            (nth(4, ins) >= 1) &&
            (nth(4, ins) <= xa_be_a64_v_arr_ebits(nth(1, ins)))) {
            errs
        } else {
            cons(concat("invalid NEON shift operand at #", idx.to_string()), errs)
        }
    } else if __xar_case_k == sym("v-dup-elt") {
        if (al_truthy(&(xa_be_a64_chk_v_arr_p(op, nth(1, ins)))) &&
            al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins)))) &&
            al_truthy(&(xa_be_a64_chk_reg31_p(nth(3, ins)))) &&
            al_truthy(&(xa_be_a64_chk_v_lane_p(xa_be_a64_v_arr_ebits(nth(1, ins)), nth(4, ins))))) {
            errs
        } else {
            cons(concat("invalid NEON dup-element operand at #", idx.to_string()), errs)
        }
    } else if __xar_case_k == sym("v-dup-s") || __xar_case_k == sym("v-dup-d") || __xar_case_k == sym("v-umov-b") || __xar_case_k == sym("v-umov-h") || __xar_case_k == sym("v-umov-s") || __xar_case_k == sym("v-umov-d") || __xar_case_k == sym("v-smov-b") || __xar_case_k == sym("v-smov-h") || __xar_case_k == sym("v-smov-s") {
        if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
            al_truthy(&(xa_be_a64_chk_reg31_p(nth(2, ins)))) &&
            al_truthy(&(xa_be_a64_chk_v_lane_p({
                let __xar_case_k_2 = op;
                if __xar_case_k_2 == sym("v-umov-b") || __xar_case_k_2 == sym("v-smov-b") {
                    8
                } else if __xar_case_k_2 == sym("v-umov-h") || __xar_case_k_2 == sym("v-smov-h") {
                    16
                } else if __xar_case_k_2 == sym("v-dup-s") || __xar_case_k_2 == sym("v-umov-s") || __xar_case_k_2 == sym("v-smov-s") {
                    32
                } else {
                    64
                }
            }, nth(3, ins))))) {
            errs
        } else {
            cons(concat("invalid NEON lane-move operand at #", idx.to_string()), errs)
        }
    } else if __xar_case_k == sym("v-movi0") {
        if al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) {
            errs
        } else {
            cons(concat("invalid NEON movi operand at #", idx.to_string()), errs)
        }
    } else if __xar_case_k == sym("fmov-di") {
        if (al_truthy(&(xa_be_a64_chk_reg31_p(nth(1, ins)))) &&
            al_truthy(&(xa_be_a64_chk_fx_p(nth(2, ins)))) &&
            (nth(2, ins) >= 0) &&
            (nth(2, ins) <= 255)) {
            errs
        } else {
            cons(concat("invalid fmov immediate operand at #", idx.to_string()), errs)
        }
    } else {
        cons(concat("unknown A64 mnemonic at #", idx.to_string(), ": ", op.to_string()), errs)
    }
}

/// Whether `arr` is a NEON arrangement symbol the vector mnemonic `op` accepts (the encodable forms of
/// xa-be-a64-inst-word: FP ops s2/s4/d2, MUL/MLA no d2, across-lanes no s2/d2, ORR b8/b16).
pub fn xa_be_a64_chk_v_arr_p(op: Val, arr: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("v-fmls") {
        (al_eq(arr, sym("s4")) || al_eq(arr, sym("d2")))
    } else if __xar_case_k == sym("v-fadd") || __xar_case_k == sym("v-fsub") || __xar_case_k == sym("v-fmul") || __xar_case_k == sym("v-fdiv") || __xar_case_k == sym("v-fsqrt") || __xar_case_k == sym("v-fmla") || __xar_case_k == sym("v-fcmeq") || __xar_case_k == sym("v-fcmgt") {
        (al_eq(arr, sym("s2")) || (al_eq(arr, sym("s4")) || al_eq(arr, sym("d2"))))
    } else if __xar_case_k == sym("v-mul") || __xar_case_k == sym("v-mla") || __xar_case_k == sym("v-smin") || __xar_case_k == sym("v-smax") {
        (
            al_eq(arr, sym("b8")) ||
            (
                al_eq(arr, sym("b16")) ||
                (
                    al_eq(arr, sym("h4")) ||
                    (al_eq(arr, sym("h8")) || (al_eq(arr, sym("s2")) || al_eq(arr, sym("s4"))))
                )
            )
        )
    } else if __xar_case_k == sym("v-addv") || __xar_case_k == sym("v-sminv") || __xar_case_k == sym("v-smaxv") {
        (
            al_eq(arr, sym("b8")) ||
            (
                al_eq(arr, sym("b16")) ||
                (al_eq(arr, sym("h4")) || (al_eq(arr, sym("h8")) || al_eq(arr, sym("s4"))))
            )
        )
    } else if __xar_case_k == sym("v-orr") || __xar_case_k == sym("v-and") || __xar_case_k == sym("v-eor") || __xar_case_k == sym("v-bsl") {
        (al_eq(arr, sym("b8")) || al_eq(arr, sym("b16")))
    } else {
        (
            al_eq(arr, sym("b8")) ||
            (
                al_eq(arr, sym("b16")) ||
                (
                    al_eq(arr, sym("h4")) ||
                    (
                        al_eq(arr, sym("h8")) ||
                        (al_eq(arr, sym("s2")) || (al_eq(arr, sym("s4")) || al_eq(arr, sym("d2"))))
                    )
                )
            )
        )
    }
}

/// Whether `idx` is a valid lane index of a 128-bit register for `ebits`-wide elements (compared directly against
/// the last lane, so no product can wrap).
pub fn xa_be_a64_chk_v_lane_p(ebits: Val, idx: Val) -> Val {
    if al_truthy(&(xa_be_a64_chk_fx_p(idx))) {
        (
            (idx >= 0) &&
            (idx <= {
                match ebits {
                    8 => {
                        15
                    }
                    16 => {
                        7
                    }
                    32 => {
                        3
                    }
                    64 => {
                        1
                    }
                    _ => {
                        -1
                    }
                }
            })
        )
    } else {
        None
    }
}

/// Detect negative `[x29 - k]` frame accesses or `sub x29` instructions (illegal in frameless leaves).
pub fn xa_be_a64_chk_neg_fp_p(ins: Val) -> Val {
    if (!pairp(ins)) {
        None
    } else {
        let op = head(ins);
        al_or(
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
                    (if al_truthy(&(xa_be_a64_chk_fx_p(nth(3, ins)))) { (nth(3, ins) < 0) } else { None })
                } else {
                    None
                }
            } else {
                None
            },
            || al_or(
                if (al_eq(op, sym("stp-off")) ||
                        al_eq(op, sym("ldp-off")) ||
                        al_eq(op, sym("stp-d-off")) ||
                        al_eq(op, sym("ldp-d-off")) ||
                        al_eq(op, sym("stp-q-off")) ||
                        al_eq(op, sym("ldp-q-off"))) {
                    if (nth(3, ins) == 29) {
                        (if al_truthy(&(xa_be_a64_chk_fx_p(nth(4, ins)))) { (nth(4, ins) < 0) } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                },
                || ((al_eq(op, sym("sub-i")) || al_eq(op, sym("sub-i12"))) && (nth(2, ins) == 29))
            )
        )
    }
}

/// Scan an emitted AArch64 IR list for negative `x29` frame accesses to trigger 2-pass frameless retry.
pub fn xa_be_a64_ir_uses_neg_fp_p(ir: Val) -> Val {
    if ir.is_none() {
        None
    } else if al_truthy(&(xa_be_a64_chk_neg_fp_p(head(ir)))) {
        true
    } else {
        xa_be_a64_ir_uses_neg_fp_p(tail(ir))
    }
}

/// Track constant `movz`/`movk` values loaded into `x16` so the checker can verify the `[x29 - 8]` GC slot count.
pub fn xa_be_a64_chk_update_x16(ins: Val, cur_x16: Val) -> Val {
    let op = (if pairp(ins) { head(ins) } else { None });
    if (al_eq(op, sym("movz")) &&
        (nth(1, ins) == 16) &&
        numberp(nth(2, ins)) &&
        (!(f64p(nth(2, ins)))) &&
        numberp(nth(3, ins)) &&
        (!(f64p(nth(3, ins))))) {
        (nth(2, ins) * {
            match nth(3, ins) {
                0 => {
                    1
                }
                1 => {
                    65536
                }
                2 => {
                    4294967296
                }
                _ => {
                    281474976710656
                }
            }
        })
    } else if (al_eq(op, sym("movk")) &&
        (nth(1, ins) == 16) &&
        numberp(cur_x16) &&
        (!f64p(cur_x16)) &&
        numberp(nth(2, ins)) &&
        (!(f64p(nth(2, ins)))) &&
        numberp(nth(3, ins)) &&
        (!(f64p(nth(3, ins))))) {
        (cur_x16 + (nth(2, ins) * {
            match nth(3, ins) {
                0 => {
                    1
                }
                1 => {
                    65536
                }
                2 => {
                    4294967296
                }
                _ => {
                    281474976710656
                }
            }
        }))
    } else if (al_eq(op, sym("movn")) && (nth(1, ins) == 16)) {
        -1
    } else if ((al_eq(op, sym("mov-rr")) ||
            al_eq(op, sym("ldr-x")) ||
            al_eq(op, sym("ldur-x")) ||
            al_eq(op, sym("add-i")) ||
            al_eq(op, sym("sub-i")) ||
            al_eq(op, sym("add-r")) ||
            al_eq(op, sym("sub-r")) ||
            al_eq(op, sym("adr-lbl")) ||
            al_eq(op, sym("adr-lbl-add")) ||
            al_eq(op, sym("adr-ldr-x"))) &&
        (nth(1, ins) == 16)) {
        None
    } else if (al_eq(op, sym("adr-str-x")) && (nth(2, ins) == 16)) {
        None
    } else {
        cur_x16
    }
}

/// Compute `acc * 2^k` tail-recursively using exact integer arithmetic for AArch64 immediate decoding.
pub fn xa_be_a64_chk_pow2(k: Val, acc: Val) -> Val {
    if (k <= 0) {
        acc
    } else {
        xa_be_a64_chk_pow2(al_wrap((k - 1)), (acc * 2))
    }
}

/// Replicate an `esize`-bit bitmask pattern across a 64-bit unsigned integer starting at bit offset `shift`.
pub fn xa_be_a64_chk_rep_bm(pat: Val, esize: Val, shift: Val, acc: Val) -> Val {
    if (shift >= 64) {
        acc
    } else {
        xa_be_a64_chk_rep_bm(pat, esize, al_wrap((shift + esize)), (acc + (pat * xa_be_a64_chk_pow2(shift, 1))))
    }
}

/// Decode an AArch64 logical bitmask immediate `(n-bit immr imms)` into its exact unsigned 64-bit value, or nil if invalid.
pub fn xa_be_a64_chk_decode_bm(n_bit: Val, immr: Val, imms: Val) -> Val {
    if (!(numberp(immr) &&
        (!f64p(immr)) &&
        (immr >= 0) &&
        (immr <= 63) &&
        numberp(imms) &&
        (!f64p(imms)) &&
        (imms >= 0) &&
        (imms <= 63))) {
        None
    } else {
        let esize = (if (n_bit == 1) { 64 } else { (if (imms < 32) { 32 } else { (if (imms < 48) { 16 } else { (if (imms < 56) { 8 } else { (if (imms < 60) { 4 } else { (if (imms < 62) { 2 } else { 0 }) }) }) }) }) });
        let mask = al_wrap((esize - 1));
        let s = (imms & mask);
        let r = (immr & mask);
        if ((esize == 0) || (s >= mask)) {
            None
        } else {
            let ones = (xa_be_a64_chk_pow2(al_wrap((s + 1)), 1) - 1);
            let elem = if (r == 0) {
                ones
            } else {
                {
                    let pr = xa_be_a64_chk_pow2(r, 1);
                    let lo = al_mod(ones, pr);
                    let hi = al_div((ones - lo), pr);
                    ((lo * xa_be_a64_chk_pow2(al_wrap((esize - r)), 1)) + hi)
                }
            };
            if (esize == 64) {
                elem
            } else {
                xa_be_a64_chk_rep_bm(elem, esize, 0, 0)
            }
        }
    }
}

/// Track a constant materialized into `x17` by `movz`/`movk`/`movn`/`orr-bm`/`orr-bm0`, returning the updated unsigned value or nil.
pub fn xa_be_a64_chk_update_x17(ins: Val, cur: Val) -> Val {
    if (!pairp(ins)) {
        None
    } else {
        let op = head(ins);
        if (al_eq(op, sym("movz")) &&
            (nth(1, ins) == 17) &&
            numberp(nth(2, ins)) &&
            (!(f64p(nth(2, ins)))) &&
            numberp(nth(3, ins)) &&
            (!(f64p(nth(3, ins))))) {
            (nth(2, ins) * {
                match nth(3, ins) {
                    0 => {
                        1
                    }
                    1 => {
                        65536
                    }
                    2 => {
                        4294967296
                    }
                    _ => {
                        281474976710656
                    }
                }
            })
        } else if (al_eq(op, sym("movn")) &&
            (nth(1, ins) == 17) &&
            numberp(nth(2, ins)) &&
            (!(f64p(nth(2, ins)))) &&
            numberp(nth(3, ins)) &&
            (!(f64p(nth(3, ins))))) {
            (18446744073709551615i128 - (nth(2, ins) * {
                match nth(3, ins) {
                    0 => {
                        1
                    }
                    1 => {
                        65536
                    }
                    2 => {
                        4294967296
                    }
                    _ => {
                        281474976710656
                    }
                }
            }))
        } else if (al_eq(op, sym("movk")) &&
            (nth(1, ins) == 17) &&
            (!cur.is_none()) &&
            numberp(nth(2, ins)) &&
            (!(f64p(nth(2, ins)))) &&
            numberp(nth(3, ins)) &&
            (!(f64p(nth(3, ins))))) {
            let s = {
                match nth(3, ins) {
                    0 => {
                        1
                    }
                    1 => {
                        65536
                    }
                    2 => {
                        4294967296
                    }
                    _ => {
                        281474976710656
                    }
                }
            };
            let old_lane = al_mod(al_div((cur - al_mod(cur, s)), s), 65536);
            ((cur - (old_lane * s)) + (nth(2, ins) * s))
        } else if (al_eq(op, sym("orr-bm")) && (nth(1, ins) == 17) && (nth(2, ins) == 31)) {
            xa_be_a64_chk_decode_bm(1, nth(3, ins), nth(4, ins))
        } else if (al_eq(op, sym("orr-bm0")) && (nth(1, ins) == 17) && (nth(2, ins) == 31)) {
            xa_be_a64_chk_decode_bm(0, nth(3, ins), nth(4, ins))
        } else {
            None
        }
    }
}

/// Match the tail of a frame-sized AArch64 entry stack guard (`adds-r 16 16 17; bcond "cs" "rt_sb_stack_err";
/// cmp-sp 31 16; bcond "ls" "rt_sb_stack_err"; (lbl lok)`) with `x17 >= max(4097, min-frame)`.
pub fn xa_be_a64_chk_guard_tail_p(xs: Val, fuel: Val, lok: Val, min_frame: Val, cur_x17: Val) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else if (pairp(tail(xs)) &&
        pairp(tail(tail(xs))) &&
        pairp(tail(tail(tail(xs)))) &&
        pairp(tail(tail(tail(tail(xs))))) &&
        (head(xs) == vec![sym("adds-r"), 16, 16, 17]) &&
        (nth(1, xs) == vec![sym("bcond"), "cs", "rt_sb_stack_err"]) &&
        (nth(2, xs) == vec![sym("cmp-sp"), 31, 16]) &&
        (nth(3, xs) == vec![sym("bcond"), "ls", "rt_sb_stack_err"]) &&
        (nth(4, xs) == vec![sym("lbl"), lok]) &&
        (!cur_x17.is_none()) &&
        (cur_x17 > 4096) &&
        (cur_x17 >= min_frame)) {
        true
    } else {
        let nx17 = xa_be_a64_chk_update_x17(head(xs), cur_x17);
        if nx17.is_none() {
            None
        } else {
            xa_be_a64_chk_guard_tail_p(tail(xs), al_wrap((fuel - 1)), lok, min_frame, nx17)
        }
    }
}

/// Check whether `xs` begins with a valid `[x28 + 504]` stack guard covering `min-frame` bytes (fast 3-inst guard
/// only for frames <= 4096 B; frame-sized guard with verified size and matching skip target otherwise).
pub fn xa_be_a64_chk_guard_at_p(xs: Val, min_frame: Val) -> Val {
    if pairp(xs) {
        if pairp(tail(xs)) {
            if pairp(tail(tail(xs))) {
                if (head(xs) == vec![sym("ldr-x"), 16, 28, 504]) {
                    if ((min_frame <= 4096) &&
                            (nth(1, xs) == vec![sym("cmp-sp"), 31, 16]) &&
                            (nth(2, xs) == vec![sym("bcond"), "ls", "rt_sb_stack_err"])) {
                        true
                    } else {
                        if pairp(nth(1, xs)) {
                            if al_eq(head(nth(1, xs)), sym("cbz")) {
                                if (nth(1, nth(1, xs)) == 16) {
                                    xa_be_a64_chk_guard_tail_p(tail(tail(xs)), 5, nth(2, nth(1, xs)), min_frame, None)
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
}

/// Single-pass IR scanner verifying instruction legality, `[x28+504]` stack guard, `stp`/`mov x29, sp` order,
/// counted `[x29-8]` header value, negative-fp accesses, and local label definitions/references.
pub fn xa_be_a64_chk_scan_loop(xs: Val, idx: Val, has_guard: Val, has_stp: Val, has_movfp: Val, x16_val: Val, n_hdr: Val, uses_neg_fp: Val, defined_lbls: Val, ref_lbls: Val, errs: Val, min_frame: Val) -> Val {
    if xs.is_none() {
        vec![has_guard, has_stp, has_movfp, n_hdr, defined_lbls, ref_lbls, errs, uses_neg_fp]
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { None });
        let e1 = xa_be_a64_chk_one_inst(ins, idx, errs);
        let hg1 = (if al_truthy(&(has_guard)) { has_guard } else { xa_be_a64_chk_guard_at_p(xs, min_frame) });
        let hstp = (if al_truthy(&(has_stp)) { has_stp } else { (ins == vec![sym("stp-pre"), 29, 30, 31, -2]) });
        let hmfp = if al_truthy(&(has_movfp)) {
            has_movfp
        } else {
            (if al_truthy(&(has_stp)) { (ins == vec![sym("mov-rr"), 29, 31]) } else { None })
        };
        let unfp = (if al_truthy(&(uses_neg_fp)) { uses_neg_fp } else { xa_be_a64_chk_neg_fp_p(ins) });
        let nx16 = xa_be_a64_chk_update_x16(ins, x16_val);
        let n1 = (if (!n_hdr.is_none()) { n_hdr } else { (if (ins == vec![sym("stur-x"), 31, 29, -8]) { 0 } else { (if ((ins == vec![sym("stur-x"), 16, 29, -8]) && numberp(x16_val)) { x16_val } else { (if (al_eq(op, sym("stp-off")) && (nth(3, ins) == 29) && (nth(4, ins) == -2) && (nth(2, ins) == 31)) { 0 } else { (if (al_eq(op, sym("stp-off")) &&
            (nth(3, ins) == 29) &&
            (nth(4, ins) == -2) &&
            (nth(2, ins) == 16) &&
            numberp(x16_val)) { x16_val } else { None }) }) }) }) });
        let dl1 = (if al_eq(op, sym("lbl")) { map_put(defined_lbls, nth(1, ins), true) } else { defined_lbls });
        let rl1 = (if (al_eq(op, sym("b")) || al_eq(op, sym("bl"))) { cons(nth(1, ins), ref_lbls) } else { (if (al_eq(op, sym("bcond")) || al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz"))) { cons(nth(2, ins), ref_lbls) } else { (if (al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) { cons(nth(3, ins), ref_lbls) } else { ref_lbls }) }) });
        xa_be_a64_chk_scan_loop(tail(xs), al_wrap((idx + 1)), hg1, hstp, hmfp, nx16, n1, unfp, dl1, rl1, e1, min_frame)
    }
}

/// Verify that every numeric or `.La_*` local branch target referenced in the IR is defined.
pub fn xa_be_a64_chk_local_refs(refs: Val, defined_lbls: Val, errs: Val) -> Val {
    if refs.is_none() {
        errs
    } else {
        let lbl = head(refs);
        if ((numberp(lbl) ||
                (stringp(lbl) &&
                    (lbl.len() >= 4) &&
                    ((&lbl[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == ".La_"))) &&
            (!defined_lbls.contains_key(lbl))) {
            xa_be_a64_chk_local_refs(tail(refs), defined_lbls, cons(concat("undefined local A64 label: ", lbl.to_string()), errs))
        } else {
            xa_be_a64_chk_local_refs(tail(refs), defined_lbls, errs)
        }
    }
}

/// Run post-emission structural verification on a compiled AArch64 IR function with an explicit minimum guard size.
pub fn xa_be_a64_check_ir_full(a64_ir_list: Val, counted_p: Val, n_gc_slots: Val, noguard_p: Val, min_frame: Val) -> Val {
    if (a64_ir_list.is_none() ||
        (!pairp(head(a64_ir_list))) ||
        (!(al_eq(head(head(a64_ir_list)), sym("lbl"))))) {
        cons(None, vec!["a64-ir-list must start with (lbl fn-lbl)"])
    } else {
        let sr = xa_be_a64_chk_scan_loop(a64_ir_list, 0, None, None, None, None, None, None, HashMap::new(), None, None, min_frame);
        let has_guard = nth(0, sr);
        let has_stp = nth(1, sr);
        let has_movfp = nth(2, sr);
        let n_hdr = nth(3, sr);
        let def_lbls = nth(4, sr);
        let ref_lbls = nth(5, sr);
        let e0 = nth(6, sr);
        let uses_neg_fp = nth(7, sr);
        let e1 = if (al_truthy(&(noguard_p)) || al_truthy(&(has_guard))) {
            e0
        } else {
            cons("missing entry stack guard ([x28 + 504])", e0)
        };
        let e1b = if (al_truthy(&(uses_neg_fp)) && (!(al_truthy(&(has_stp)) && al_truthy(&(has_movfp))))) {
            cons("frameless function accesses negative [x29 - k] frame offset", e1)
        } else {
            e1
        };
        let e2 = if al_truthy(&(counted_p)) {
            (if (!(al_truthy(&(has_stp)) && al_truthy(&(has_movfp)))) { cons("counted frame missing stp x29,x30,[sp,#-16]!; mov x29,sp", e1b) } else { (if (n_hdr.is_none() || (n_hdr < n_gc_slots)) { cons("counted frame [x29-8] header missing or smaller than n-gc-slots", e1b) } else { e1b }) })
        } else {
            e1b
        };
        let e3 = xa_be_a64_chk_local_refs(ref_lbls, def_lbls, e2);
        let final_errs = reverse(e3);
        cons(final_errs.is_none(), final_errs)
    }
}

/// Run post-emission structural verification on a compiled AArch64 IR function.
pub fn xa_be_a64_check_ir_opts(a64_ir_list: Val, counted_p: Val, n_gc_slots: Val, noguard_p: Val) -> Val {
    xa_be_a64_check_ir_full(a64_ir_list, counted_p, n_gc_slots, noguard_p, 0)
}

/// Run post-emission AArch64 IR verification with stack-guard checking enabled.
pub fn xa_be_a64_check_ir(a64_ir_list: Val, counted_p: Val, n_gc_slots: Val) -> Val {
    xa_be_a64_check_ir_opts(a64_ir_list, counted_p, n_gc_slots, None)
}

