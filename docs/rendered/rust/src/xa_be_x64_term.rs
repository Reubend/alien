// [Alien pure view (rust) | 132 fns, 0 structs | 0 effectful]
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

/// Collect (dst-param-loc . src-arg-loc) parallel-copy pairs for variable arguments on a block edge; 32-byte vector
/// params move as "ymmN" register pairs (all 256 bits), never through 16-byte slots.
pub fn xa_be_x64_bref_var_pairs(bparams: Val, arg_ops: Val, vmap: Val, loc_map: Val, vrep_m: Val, acc: Val) -> Val {
    if (bparams.is_none() || arg_ops.is_none()) {
        reverse(acc)
    } else {
        let p = head(bparams);
        let aop = head(arg_ops);
        let dvid = if al_eq(xa_air_v_op_tag(aop), sym("var")) {
            xa_air_ra_vmap_get(vmap, xa_air_v_param_name(p))
        } else {
            None
        };
        let svid = (if dvid.is_none() { None } else { xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(aop)) });
        let dloc = (if svid.is_none() { None } else { loc_map.get(dvid) });
        let sloc = (if dloc.is_none() { None } else { loc_map.get(svid) });
        let acc1 = (if sloc.is_none() { acc } else { (if (xa_be_x64_v_bytes(xa_air_v_param_type(p)) > 16) { cons(cons(xa_be_x64_ymm_loc(dloc), xa_be_x64_ymm_loc(sloc)), acc) } else { cons(
            cons(xa_air_ra_parcopy_tag_loc(dvid, dloc, vrep_m), xa_air_ra_parcopy_tag_loc(svid, sloc, vrep_m)),
            acc
        ) }) });
        xa_be_x64_bref_var_pairs(tail(bparams), tail(arg_ops), vmap, loc_map, vrep_m, acc1)
    }
}

/// Whether any edge-copy pair moves a 256-bit "ymmN" register location.
pub fn xa_be_x64_pairs_have_ymm_p(pairs: Val) -> Val {
    if pairs.is_none() {
        None
    } else if ((xa_be_x64_ymm_id(head(head(pairs))) >= 0) || (xa_be_x64_ymm_id(tail(head(pairs))) >= 0)) {
        true
    } else {
        xa_be_x64_pairs_have_ymm_p(tail(pairs))
    }
}

/// Rename every "xmmN" register location of an edge holding a 256-bit copy to "ymmN" so parallel-copy moves all 256 bits.
pub fn xa_be_x64_pairs_widen(pairs: Val, acc: Val) -> Val {
    if pairs.is_none() {
        reverse(acc)
    } else {
        let p = head(pairs);
        let d = head(p);
        let s = tail(p);
        let d1 = (if (xa_be_x64_xmm_id(d) >= 0) { concat("ymm", xa_be_x64_xmm_id(d).to_string()) } else { d });
        let s1 = (if (xa_be_x64_xmm_id(s) >= 0) { concat("ymm", xa_be_x64_xmm_id(s).to_string()) } else { s });
        xa_be_x64_pairs_widen(tail(pairs), cons(cons(d1, s1), acc))
    }
}

/// Resolve SSA block-argument variable transfers on an outgoing edge into a cycle-free move list
/// (fast-pathing 0/1-move non-SIMD edges to skip YMM widening and full parallel-copy cycle resolution).
pub fn xa_be_x64_bref_edge_movs(bref: Val, air_fn: Val, ctx: Val) -> Val {
    let bargs = xa_air_v_op_arg2(bref);
    if bargs.is_none() {
        None
    } else {
        let fr = al_at(ctx, 4);
        let dblk = xa_air_v_blk_at(xa_air_fn_blocks(air_fn), (al_at(ctx, 7)).get(xa_air_v_op_arg1(bref)));
        let pairs0 = xa_be_x64_bref_var_pairs(xa_air_blk_params(dblk), bargs, al_at(ctx, 3), al_at(ctx, 2), xa_be_x64_fr_vrep_m(fr), None);
        if pairs0.is_none() {
            None
        } else {
            let pairs = if (al_truthy(&(xa_be_x64_fr_has_simd(fr))) && al_truthy(&(xa_be_x64_pairs_have_ymm_p(pairs0)))) {
                xa_be_x64_pairs_widen(pairs0, None)
            } else {
                pairs0
            };
            if tail(pairs).is_none() {
                let d = head(head(pairs));
                let s = tail(head(pairs));
                if (d == s) {
                    None
                } else {
                    vec![vec![sym("mov"), d, s]]
                }
            } else {
                let movs = xa_be_x64_resolve_parcopy_fr(pairs, fr);
                if (pairp(movs) && al_eq(head(movs), sym("err"))) {
                    panic!("{}", concat("Edge parcopy error: ", nth(1, movs)));
                } else {
                    movs
                }
            }
        }
    }
}

/// Materialize constant block arguments into their target block-parameter locations on an outgoing edge.
pub fn xa_be_x64_const_edge_args(bparams: Val, arg_ops: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if (bparams.is_none() || arg_ops.is_none()) {
        st
    } else {
        let p = head(bparams);
        let aop = head(arg_ops);
        xa_be_x64_const_edge_args(tail(bparams), tail(arg_ops), loc_map, vmap, fr, data_map, if al_eq(xa_air_v_op_tag(aop), sym("var")) {
            st
        } else {
            xa_be_x64_move_op_to_xloc(
                xa_be_x64_vreg_loc(xa_air_v_param_name(p), loc_map, vmap, fr),
                aop,
                loc_map,
                vmap,
                fr,
                xa_air_v_type_is_p(xa_air_v_param_type(p), "val"),
                data_map,
                st
            )
        })
    }
}

/// Return true if a block reference passes any non-variable (constant) edge argument.
pub fn xa_be_x64_edge_has_const_p(arg_ops: Val) -> Val {
    if arg_ops.is_none() {
        None
    } else if (!(al_eq(xa_air_v_op_tag(head(arg_ops)), sym("var")))) {
        true
    } else {
        xa_be_x64_edge_has_const_p(tail(arg_ops))
    }
}

/// Check whether branching to a block reference requires emitting any variable/constant edge copies or loop-header GC scrubs.
pub fn xa_be_x64_bref_has_copies_p(bref: Val, air_fn: Val, ctx: Val) -> Val {
    let bargs = xa_air_v_op_arg2(bref);
    al_or(
        if (!bargs.is_none()) {
            al_or(xa_be_x64_edge_has_const_p(bargs), || pairp(xa_be_x64_bref_edge_movs(bref, air_fn, ctx)))
        } else {
            None
        },
        || pairp(xa_be_x64_backedge_scrub_locs(bref, air_fn, ctx))
    )
}

/// Emit pre-resolved variable parcopy moves, constant argument materializations, and loop-header dead GC-slot scrubs.
pub fn xa_be_x64_emit_edge_copies_movs(movs: Val, bref: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let bargs = xa_air_v_op_arg2(bref);
    let slocs = xa_be_x64_backedge_scrub_locs(bref, air_fn, ctx);
    let fr = al_at(ctx, 4);
    let st1 = (if movs.is_none() { st } else { xa_be_x64_emit_parcopy_movs(movs, fr, st) });
    let st2 = if bargs.is_none() {
        st1
    } else {
        {
            let dblk = xa_air_v_blk_at(xa_air_fn_blocks(air_fn), (al_at(ctx, 7)).get(xa_air_v_op_arg1(bref)));
            xa_be_x64_const_edge_args(xa_air_blk_params(dblk), bargs, al_at(ctx, 2), al_at(ctx, 3), fr, al_at(ctx, 1), st1)
        }
    };
    if slocs.is_none() {
        st2
    } else {
        xa_be_x64_emit_scrub_list(slocs, fr, st2)
    }
}

/// Resolve and emit all variable/constant SSA block-argument transfers and loop-header GC scrubs for one CFG edge.
pub fn xa_be_x64_emit_edge_copies(src_bid: Val, bref: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    xa_be_x64_emit_edge_copies_movs(xa_be_x64_bref_edge_movs(bref, air_fn, ctx), bref, air_fn, ctx, st)
}

/// Emit edge copies for a block reference and jump to its label unless it falls through to next-bid.
pub fn xa_be_x64_emit_jump_to_bref(src_bid: Val, bref0: Val, next_bid: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let bjoin_m = al_at(ctx, 9);
    let bref = (if bjoin_m.is_none() { bref0 } else { xa_be_x64_resolve_bref(bref0, bjoin_m, 6) });
    let dst_bid = (al_at(ctx, 7)).get(xa_air_v_op_arg1(bref));
    let st1 = xa_be_x64_emit_edge_copies(src_bid, bref, air_fn, ctx, st);
    if ((!next_bid.is_none()) && (dst_bid == next_bid)) {
        st1
    } else {
        xa_be_x64_emit(vec![7, xa_be_x64_block_label(al_at(ctx, 6), dst_bid)], st1)
    }
}

/// Materialize immediate arguments (with per-item boxing and f32/f64 typing) into target GPR/XMM regs.
pub fn xa_be_x64_load_imm_typed_args(items: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if items.is_none() {
        st
    } else {
        let it = head(items);
        let rname = nth(0, it);
        let op = nth(1, it);
        let box_p = nth(2, it);
        let ety = nth(3, it);
        let gid = xa_be_x64_gpr_id(rname);
        if (gid >= 0) {
            xa_be_x64_load_imm_typed_args(tail(items), loc_map, vmap, fr, data_map, xa_be_x64_load_const_reg(op, gid, box_p, data_map, st))
        } else {
            let xid = xa_be_x64_xmm_id(rname);
            xa_be_x64_load_imm_typed_args(tail(items), loc_map, vmap, fr, data_map, xa_be_x64_load_op_xmm_typed(op, ety, xid, loc_map, vmap, fr, data_map, st))
        }
    }
}

/// Split `ret` operands into GPR return items and FP/SIMD return items while preserving vector types.
/// Count GPR return lanes of `rets` (FP/SIMD reps return in XMM regs), matching `xa-be-x64-partition-ret-args`.
pub fn xa_be_x64_ret_gpr_count(rets: Val, n: Val) -> Val {
    if rets.is_none() {
        n
    } else {
        let r0 = head(rets);
        let rty = (if r0.is_none() { "val" } else { (if pairp(r0) { r0 } else { r0.to_string() }) });
        let rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(rty));
        xa_be_x64_ret_gpr_count(tail(rets), (if (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd"))) { n } else { al_wrap((n + 1)) }))
    }
}

pub fn xa_be_x64_partition_ret_args(args: Val, rets: Val, valtbl: Val, gacc: Val, facc: Val) -> Val {
    if args.is_none() {
        cons(reverse(gacc), reverse(facc))
    } else {
        let op = head(args);
        let rty0 = (if pairp(rets) { head(rets) } else { xa_air_v_op_type(op, valtbl) });
        let rty = (if rty0.is_none() { None } else { (if pairp(rty0) { rty0 } else { rty0.to_string() }) });
        let rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep((if rty.is_none() { "val" } else { rty })));
        let fp_or_simd = (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")));
        let item = cons(op, rty);
        let nrets = (if pairp(rets) { tail(rets) } else { None });
        if al_truthy(&(fp_or_simd)) {
            xa_be_x64_partition_ret_args(tail(args), nrets, valtbl, gacc, cons(item, facc))
        } else {
            xa_be_x64_partition_ret_args(tail(args), nrets, valtbl, cons(item, gacc), facc)
        }
    }
}

/// Separate typed operands into register parcopy pairs (for vregs) and immediate load descriptors.
pub fn xa_be_x64_typed_reg_pairs(items: Val, regs: Val, rk_simd_p: Val, vmap: Val, loc_map: Val, reg_acc: Val, imm_acc: Val) -> Val {
    if (items.is_none() || regs.is_none()) {
        cons(reverse(reg_acc), reverse(imm_acc))
    } else {
        let it = head(items);
        let op = head(it);
        let rty = tail(it);
        let rname = head(regs);
        let rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep((if rty.is_none() { "val" } else { rty })));
        let simd_p = (if al_truthy(&(rk_simd_p)) { al_eq(rk, sym("simd")) } else { None });
        let box_p = (rty.to_string() == "val");
        if al_eq(xa_air_v_op_tag(op), sym("var")) {
            let loc0 = loc_map.get(xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
            let loc = if (al_truthy(&(simd_p)) && al_truthy(&(xa_air_ra_raw_slot_p(loc0)))) {
                vec![sym("simd-slot"), nth(1, loc0)]
            } else {
                loc0
            };
            xa_be_x64_typed_reg_pairs(tail(items), tail(regs), rk_simd_p, vmap, loc_map, cons(cons(rname, loc), reg_acc), imm_acc)
        } else {
            xa_be_x64_typed_reg_pairs(tail(items), tail(regs), rk_simd_p, vmap, loc_map, reg_acc, cons(vec![rname, op, box_p, rty], imm_acc))
        }
    }
}

/// Store multi-value GPR return values at indices 4..7 into thread-context mv-roots (gs:[232..256]).
pub fn xa_be_x64_store_mv_extra_typed(items: Val, idx: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if items.is_none() {
        st
    } else if (idx < 4) {
        xa_be_x64_store_mv_extra_typed(tail(items), al_wrap((idx + 1)), loc_map, vmap, fr, data_map, st)
    } else if (!al_truthy(&(xa_be_x64_mv_off_ok_p(idx)))) {
        panic!("{}", concat("x64 MV return overflow: mv-roots max 4 qwords (TC 232..263), got idx ", idx.to_string()));
    } else {
        let it = head(items);
        let op = head(it);
        let box_p = (tail(it).to_string() == "val");
        let gs_off = al_wrap((232 + al_wrap((8 * al_wrap((idx - 4))))));
        xa_be_x64_store_mv_extra_typed(tail(items), al_wrap((idx + 1)), loc_map, vmap, fr, data_map, {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op, 11, loc_map, vmap, fr, box_p, data_map, __th_1);
            xa_be_x64_emit(vec![71, gs_off, 11], __th_2)
        })
    }
}

/// Check whether an AIR-L function is a host-ABI no-TC routine (explicit `no-tc` attr or `noguard` containing `call.ext.raw`),
/// so `ret` omits the `gs:[224] = 0` multi-value marker clear that would fault on host `gs:`.
pub fn xa_be_x64_insts_has_ext_raw_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if ((xa_air_inst_op(xa_air_v_inst_at(insts, i))).to_string() == "call.ext.raw") {
        true
    } else {
        xa_be_x64_insts_has_ext_raw_p(insts, al_wrap((i + 1)), n)
    }
}

/// Scan blocks of air-fn for any call.ext.raw instruction.
pub fn xa_be_x64_blks_has_ext_raw_p(blks: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i));
        if al_truthy(&(xa_be_x64_insts_has_ext_raw_p(insts, 0, xa_air_v_ninsts(insts)))) {
            true
        } else {
            xa_be_x64_blks_has_ext_raw_p(blks, al_wrap((i + 1)), n)
        }
    }
}

/// Return true when air-fn executes on host gs: without an Alien TC (suppresses gs:[224] MV clear on ret).
pub fn xa_be_x64_fn_no_tc_p(air_fn: Val) -> Val {
    let attrs = xa_air_fn_attrs(air_fn);
    al_or(
        xa_air_v_has_attr_p(attrs, "no-tc"),
        || if al_truthy(&(xa_air_v_has_attr_p(attrs, "noguard"))) {
            {
                let blks = xa_air_fn_blocks(air_fn);
                xa_be_x64_blks_has_ext_raw_p(blks, 0, xa_air_v_nblks(blks))
            }
        } else {
            None
        }
    )
}

/// Emit a function `ret` terminator, placing scalar/FP return values in ABI registers and spilling multi-value
/// returns >4 into thread-context `mv-roots` (gs:[232..256]).
pub fn xa_be_x64_emit_ret(args: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let fr = al_at(ctx, 4);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let data_map = al_at(ctx, 1);
    let valtbl = xa_air_fn_valtbl(air_fn);
    let no_tc_p = xa_be_x64_fn_no_tc_p(air_fn);
    let raw_mv_p = xa_air_int_fn_raw_mv_p(air_fn);
    let win64_p = if (ctx.len() > 13) {
        (if (!((al_at(ctx, 13)).is_none())) { xa_tgt_win64_abi_p(al_at(ctx, 13)) } else { None })
    } else {
        None
    };
    let part = xa_be_x64_partition_ret_args(args, xa_air_fn_rets(air_fn), valtbl, None, None);
    let gpr_items = head(part);
    let fp_items = tail(part);
    let nf = xa_list_len(fp_items);
    let ng = xa_list_len(gpr_items);
    let _fp_chk = (if (al_truthy(&(raw_mv_p)) &&
        ((nf > xa_be_x64_raw_mv_fp_limit(win64_p)) || (ng > 4) || (al_wrap((ng + nf)) > 8))) { panic!("{}", concat("x64 raw-mv ret overflow: ng=", concat(ng.to_string(), concat(" nf=", nf.to_string())))) } else { (if (!al_truthy(&(xa_be_x64_fp_ret_count_ok_p(nf)))) { panic!("{}", concat("x64 ret FP overflow: max 8 FP/SIMD return regs, got ", nf.to_string())) } else { None }) });
    let tfp = vec!["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7"];
    let fp_sp = if fp_items.is_none() {
        cons(None, None)
    } else {
        xa_be_x64_typed_reg_pairs(fp_items, tfp, true, vmap, loc_map, None, None)
    };
    let fp_movs = (if head(fp_sp).is_none() { None } else { xa_air_ra_resolve_parcopy(head(fp_sp), "r11") });
    let st_fp = if (pairp(fp_movs) && al_eq(head(fp_movs), sym("err"))) {
        panic!("{}", concat("Ret FP parcopy error: ", nth(1, fp_movs)))
    } else {
        {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit_parcopy_movs(fp_movs, fr, __th_1);
            xa_be_x64_load_imm_typed_args(tail(fp_sp), loc_map, vmap, fr, data_map, __th_2)
        }
    };
    if (ng == 0) {
        let st1 = xa_be_x64_emit(vec![4, 0, 7], st_fp);
        let __th_1 = if (al_truthy(&(no_tc_p)) || al_truthy(&(raw_mv_p))) {
            st1
        } else {
            xa_be_x64_emit(vec![150, 224, 0], st1)
        };
        let __th_2 = xa_be_x64_emit_prof_exit(fr, __th_1);
        let __th_3 = xa_be_x64_emit_epilogue(fr, __th_2);
        xa_be_x64_emit(vec![21], __th_3)
    } else if (ng == 1) {
        let it0 = head(gpr_items);
        let a0 = head(it0);
        let box0 = (tail(it0).to_string() == "val");
        let st1 = xa_be_x64_load_op_gpr(a0, 0, loc_map, vmap, fr, box0, data_map, st_fp);
        let __th_1 = if (al_truthy(&(no_tc_p)) || al_truthy(&(raw_mv_p))) {
            st1
        } else {
            xa_be_x64_emit(vec![150, 224, 0], st1)
        };
        let __th_2 = xa_be_x64_emit_prof_exit(fr, __th_1);
        let __th_3 = xa_be_x64_emit_epilogue(fr, __th_2);
        xa_be_x64_emit(vec![21], __th_3)
    } else {
        let st1 = if al_truthy(&(raw_mv_p)) {
            st_fp
        } else {
            xa_be_x64_store_mv_extra_typed(gpr_items, 0, loc_map, vmap, fr, data_map, st_fp)
        };
        let mv_pairs = xa_be_x64_typed_reg_pairs(gpr_items, vec!["rax", "rdx", "rcx", "r8"], None, vmap, loc_map, None, None);
        let reg_pairs = head(mv_pairs);
        let imm_items = tail(mv_pairs);
        let movs = (if reg_pairs.is_none() { None } else { xa_air_ra_resolve_parcopy(reg_pairs, "r11") });
        let st2 = if (pairp(movs) && al_eq(head(movs), sym("err"))) {
            panic!("{}", concat("Ret MV parcopy error: ", nth(1, movs)))
        } else {
            xa_be_x64_emit_parcopy_movs(movs, fr, st1)
        };
        let st3 = xa_be_x64_load_imm_typed_args(imm_items, loc_map, vmap, fr, data_map, st2);
        let frameless_p = xa_be_x64_fr_frameless_p(fr);
        let st4 = if (al_truthy(&(no_tc_p)) || al_truthy(&(raw_mv_p))) {
            st3
        } else {
            {
                let __th_1 = st3;
                let __th_2 = xa_be_x64_emit(vec![4, 11, ng], __th_1);
                let __th_3 = xa_be_x64_emit(vec![71, 216, 11], __th_2);
                let __th_4 = xa_be_x64_emit(
                    (if al_truthy(&(frameless_p)) { vec![14, 11, 4, 8] } else { vec![14, 11, 5, 16] }),
                    __th_3
                );
                xa_be_x64_emit(vec![71, 224, 11], __th_4)
            }
        };
        let __th_1 = st4;
        let __th_2 = xa_be_x64_emit_prof_exit(fr, __th_1);
        let __th_3 = xa_be_x64_emit_epilogue(fr, __th_2);
        xa_be_x64_emit(vec![21], __th_3)
    }
}

/// Store extra multi-value catch-ret operands (index >= 4) into thread-context mv-roots (gs:[232..256]).
pub fn xa_be_x64_store_mv_extra(args: Val, idx: Val, box_p: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if args.is_none() {
        st
    } else if (idx < 4) {
        xa_be_x64_store_mv_extra(tail(args), al_wrap((idx + 1)), box_p, loc_map, vmap, fr, data_map, st)
    } else if (!al_truthy(&(xa_be_x64_mv_off_ok_p(idx)))) {
        panic!("{}", concat("x64 MV catch-ret overflow: mv-roots max 4 qwords (TC 232..263), got idx ", idx.to_string()));
    } else {
        let gs_off = al_wrap((232 + al_wrap((8 * al_wrap((idx - 4))))));
        xa_be_x64_store_mv_extra(tail(args), al_wrap((idx + 1)), box_p, loc_map, vmap, fr, data_map, {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(head(args), 11, loc_map, vmap, fr, box_p, data_map, __th_1);
            xa_be_x64_emit(vec![71, gs_off, 11], __th_2)
        })
    }
}

/// Partition operands for MV catch-ret or l.sys into fixed-register parcopy pairs and immediate items.
pub fn xa_be_x64_mv_reg_pairs_typed(args: Val, regs: Val, box_p: Val, loc_map: Val, vmap: Val, reg_acc: Val, imm_acc: Val) -> Val {
    if (args.is_none() || regs.is_none()) {
        cons(reverse(reg_acc), reverse(imm_acc))
    } else {
        let op = head(args);
        let rname = head(regs);
        if al_eq(xa_air_v_op_tag(op), sym("var")) {
            let loc = loc_map.get(xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
            xa_be_x64_mv_reg_pairs_typed(tail(args), tail(regs), box_p, loc_map, vmap, cons(cons(rname, loc), reg_acc), imm_acc)
        } else {
            xa_be_x64_mv_reg_pairs_typed(tail(args), tail(regs), box_p, loc_map, vmap, reg_acc, cons(vec![rname, op, box_p, "val"], imm_acc))
        }
    }
}

/// Forward an active multi-value return across a frame-retaining tailcall by re-stamping
/// gs:[224] with the caller's expected rsp before running epilogue and `ret`.
pub fn xa_be_x64_emit_mv_fwd_epilogue(fr: Val, st: Val) -> Val {
    let lskip_r = xa_be_x64_new_lbl(".Lmvfw_", st);
    let lskip = head(lskip_r);
    let __th_1 = tail(lskip_r);
    let __th_2 = xa_be_x64_emit(vec![70, 9, 224], __th_1);
    let __th_3 = xa_be_x64_emit(vec![22, 9, 4], __th_2);
    let __th_4 = xa_be_x64_emit(vec![5, "ne", lskip], __th_3);
    let __th_5 = xa_be_x64_emit(vec![14, 9, 5, 16], __th_4);
    let __th_6 = xa_be_x64_emit(vec![71, 224, 9], __th_5);
    let __th_7 = xa_be_x64_emit(vec![0, lskip], __th_6);
    let __th_8 = xa_be_x64_emit_prof_exit(fr, __th_7);
    let __th_9 = xa_be_x64_emit_epilogue(fr, __th_8);
    xa_be_x64_emit(vec![21], __th_9)
}

/// Map an AIR tailcall `(attr ret-guard <kind>)` attribute to its x86-64 `rt_tail_guard` descriptor code (0..23), or nil.
pub fn xa_be_x64_retguard_code(attrs: Val) -> Val {
    let a = xa_air_v_get_attr(attrs, "ret-guard");
    if a.is_none() {
        None
    } else {
        match tail(a) {
            "any" => {
                0
            }
            "fix" => {
                1
            }
            "f64" => {
                2
            }
            "string" | "str" => {
                3
            }
            "symbol" | "sym" => {
                4
            }
            "pair" => {
                5
            }
            "list" => {
                6
            }
            "vec" => {
                7
            }
            "map" => {
                8
            }
            "closure" | "clo" | "fn" => {
                9
            }
            "slice" => {
                10
            }
            "pid" => {
                11
            }
            "i64-vec" => {
                12
            }
            "f64-vec" => {
                13
            }
            "f32-vec" => {
                14
            }
            "i32-vec" => {
                15
            }
            "u8-vec" => {
                16
            }
            "number" => {
                17
            }
            "bigint" => {
                18
            }
            "future" => {
                19
            }
            "raw-f64-struct" => {
                20
            }
            "raw-i64-struct" => {
                21
            }
            "ext-bytes" => {
                22
            }
            "mut-bytes" => {
                23
            }
            _ => {
                None
            }
        }
    }
}

/// Lower tailcall.clo: inline tag-4/arity check + true tail jump (or rt_tail_guard) for matching closures,
/// falling back to GC-staged rt_call_clo + MV-forwarding or ret-guard epilogue for variadic or mismatched calls.
pub fn xa_be_x64_emit_tailcall_clo(args: Val, attrs: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let op_clo = head(args);
    let cargs = tail(args);
    let argc = xa_list_len(cargs);
    let fr = al_at(ctx, 4);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let data_map = al_at(ctx, 1);
    let valtbl = xa_air_fn_valtbl(air_fn);
    let tg = xa_be_x64_retguard_code(attrs);
    let lslow_r = xa_be_x64_new_lbl(".Ltcslw_", st);
    let lslow = head(lslow_r);
    let st0 = tail(lslow_r);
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
    let st4a = {
        let __th_1 = st3;
        let __th_2 = xa_be_x64_emit_prof_exit(fr, __th_1);
        let __th_3 = xa_be_x64_emit_epilogue(fr, __th_2);
        xa_be_x64_emit(vec![2, 11, 10, 4], __th_3)
    };
    let st4 = if tg.is_none() {
        xa_be_x64_emit(vec![60, 11], st4a)
    } else {
        {
            let __th_1 = st4a;
            let __th_2 = xa_be_x64_emit(vec![4, 0, tg], __th_1);
            xa_be_x64_emit(vec![7, "rt_tail_guard"], __th_2)
        }
    };
    let st5 = {
        let __th_1 = st4;
        let __th_2 = xa_be_x64_emit(vec![0, lslow], __th_1);
        let __th_3 = xa_be_x64_stage_argv_loop(cargs, 0, argc, fr, loc_map, vmap, data_map, __th_2);
        let __th_4 = xa_be_x64_load_op_gpr(op_clo, 7, loc_map, vmap, fr, None, data_map, __th_3);
        let __th_5 = xa_be_x64_emit(vec![4, 6, argc], __th_4);
        let __th_6 = xa_be_x64_emit(
            (if (argc == 0) { vec![4, 2, 0] } else { vec![14, 2, 5, xa_be_x64_stage_argv_off(fr, argc)] }),
            __th_5
        );
        let __th_7 = xa_be_x64_emit(vec![4, 11, 0], __th_6);
        let __th_8 = xa_be_x64_emit(vec![71, 224, 11], __th_7);
        let __th_9 = xa_be_x64_emit(vec![9, "rt_call_clo"], __th_8);
        xa_be_x64_scrub_stage_slots(argc, fr, __th_9)
    };
    if tg.is_none() {
        xa_be_x64_emit_mv_fwd_epilogue(fr, st5)
    } else {
        let __th_1 = st5;
        let __th_2 = xa_be_x64_emit(vec![4, 11, tg], __th_1);
        let __th_3 = xa_be_x64_emit(vec![9, "rt_tail_guard_chk"], __th_2);
        let __th_4 = xa_be_x64_emit_prof_exit(fr, __th_3);
        let __th_5 = xa_be_x64_emit_epilogue(fr, __th_4);
        xa_be_x64_emit(vec![21], __th_5)
    }
}

/// Lower a sparse `switch` terminator as a linear chain of compare-and-branch arm checks.
pub fn xa_be_x64_emit_switch_arms(src_bid: Val, op_scrut: Val, scrut_val_p: Val, arms: Val, def_bref: Val, next_bid: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    if arms.is_none() {
        xa_be_x64_emit_jump_to_bref(src_bid, def_bref, next_bid, air_fn, ctx, st)
    } else {
        let arm = head(arms);
        let key = xa_air_v_op_arg1(arm);
        let bref = xa_air_v_op_arg2(arm);
        let bname = xa_air_v_op_arg1(bref);
        let dst_bid = (al_at(ctx, 7)).get(bname);
        let dst_lbl = xa_be_x64_block_label(al_at(ctx, 6), dst_bid);
        let fr = al_at(ctx, 4);
        let loc_map = al_at(ctx, 2);
        let vmap = al_at(ctx, 3);
        let data_map = al_at(ctx, 1);
        let key_op = (if stringp(key) { vec![sym("imm-sym"), key] } else { (if al_truthy(&(scrut_val_p)) { vec![sym("imm-i"), key] } else { vec![sym("imm-i"), key] }) });
        let sg = if al_eq(xa_air_v_op_tag(op_scrut), sym("var")) {
            xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_scrut), loc_map, vmap, fr))
        } else {
            -1
        };
        let movs = xa_be_x64_bref_edge_movs(bref, air_fn, ctx);
        let has_ec = al_or(
            xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(bref)),
            || (pairp(movs) || pairp(xa_be_x64_backedge_scrub_locs(bref, air_fn, ctx)))
        );
        let st_cmp = (if ((sg >= 0) &&
            numberp(key) &&
            al_truthy(&({
                let kval = if al_truthy(&(scrut_val_p)) {
                    (if al_truthy(&(xa_be_x64_fixnum_fits(key))) { (key * 8) } else { None })
                } else {
                    key
                };
                (if (!kval.is_none()) { xa_be_x64_i32_fits(kval) } else { None })
            }))) { {
            let kval = (if al_truthy(&(scrut_val_p)) { (key * 8) } else { key });
            xa_be_x64_emit(vec![10, sg, kval], st)
        } } else { (if (sg >= 0) { {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_const_reg(key_op, 11, scrut_val_p, data_map, __th_1);
            xa_be_x64_emit(vec![22, sg, 11], __th_2)
        } } else { {
            let t0 = xa_be_x64_pick_gpr_temp(None);
            let tmp0 = xa_be_x64_fr_tmp0(fr);
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![3, 5, tmp0, t0], __th_1);
            let __th_3 = xa_be_x64_load_op_gpr(op_scrut, t0, loc_map, vmap, fr, None, data_map, __th_2);
            let __th_4 = xa_be_x64_load_const_reg(key_op, 11, scrut_val_p, data_map, __th_3);
            let __th_5 = xa_be_x64_emit(vec![22, t0, 11], __th_4);
            xa_be_x64_emit(vec![2, t0, 5, tmp0], __th_5)
        } }) });
        if (!al_truthy(&(has_ec))) {
            xa_be_x64_emit_switch_arms(src_bid, op_scrut, scrut_val_p, tail(arms), def_bref, next_bid, air_fn, ctx, xa_be_x64_emit(vec![5, "e", dst_lbl], st_cmp))
        } else {
            let lnxt_r = xa_be_x64_new_lbl(".Lswn_", st_cmp);
            let lnxt = head(lnxt_r);
            let st2 = {
                let __th_1 = tail(lnxt_r);
                let __th_2 = xa_be_x64_emit(vec![5, "ne", lnxt], __th_1);
                let __th_3 = xa_be_x64_emit_edge_copies_movs(movs, bref, air_fn, ctx, __th_2);
                let __th_4 = xa_be_x64_emit(vec![7, dst_lbl], __th_3);
                xa_be_x64_emit(vec![0, lnxt], __th_4)
            };
            xa_be_x64_emit_switch_arms(src_bid, op_scrut, scrut_val_p, tail(arms), def_bref, next_bid, air_fn, ctx, st2)
        }
    }
}

/// Collect the block ids a switch's arms reach directly (resolved through bjoin-m): the first arm per key whose edge
/// needs no constant or move copies, matching xa-be-x64-jtbl-prep-arms; returns (cons seen-keys target-set).
pub fn xa_be_x64_jtbl_collect_arms(arms: Val, bmap: Val, bjoin_m: Val, air_fn: Val, ctx0: Val, seen: Val, acc: Val) -> Val {
    if arms.is_none() {
        cons(seen, acc)
    } else {
        let key = xa_air_v_op_arg1(head(arms));
        let bref0 = xa_air_v_op_arg2(head(arms));
        let bref = (if bjoin_m.is_none() { bref0 } else { xa_be_x64_resolve_bref(bref0, bjoin_m, 6) });
        let bid = bmap.get(xa_air_v_op_arg1(bref));
        let direct_p = (
            (!seen.contains_key(key)) &&
            (!(al_truthy(&(xa_be_x64_bref_has_copies_p(bref, air_fn, ctx0)))))
        );
        xa_be_x64_jtbl_collect_arms(tail(arms), bmap, bjoin_m, air_fn, ctx0, map_put(seen, key, true), if ((!al_truthy(&(direct_p))) || bid.is_none() || acc.contains_key(bid)) {
            acc
        } else {
            map_put(acc, bid, true)
        })
    }
}

/// Scan blocks for jump-table switch terminators and allocate one global `xjta_b_*` label per unique target block
/// (starting with `xjta_` so `alien-ir-verify` resolves it as a jump-table target) with zero trampoline jumps.
pub fn xa_be_x64_alloc_jtbl_blk_lbls_loop(bids: Val, lbl_m: Val, cmod: Val) -> Val {
    if bids.is_none() {
        cons(lbl_m, cmod)
    } else {
        let bid = head(bids);
        let lp = xa_cmod_next_id(cmod);
        let cm1 = tail(lp);
        let jbl = xa_obj_sym("xjta_b_", head(lp), cm1);
        xa_be_x64_alloc_jtbl_blk_lbls_loop(tail(bids), map_put(lbl_m, bid, jbl), cm1)
    }
}

/// Scan emitted blocks of `air-fn` for the blocks dense switch jump tables reference directly in .data (copy-free arms
/// and copy-free defaults of gapped tables only, so no alias is emitted unreferenced).
pub fn xa_be_x64_scan_jtbl_targets(ord: Val, blks: Val, valtbl: Val, bmap: Val, bjoin_m: Val, air_fn: Val, ctx0: Val, acc: Val) -> Val {
    if ord.is_none() {
        acc
    } else {
        let blk = xa_air_v_blk_at(blks, head(ord));
        let tm = xa_air_blk_term(blk);
        if ((!tm.is_none()) &&
            al_truthy(&({
                let top = xa_air_term_op(tm);
                (al_eq(top, sym("switch")) || (top.to_string() == "switch"))
            }))) {
            let jinfo = xa_be_x64_switch_jtbl_info_fn(air_fn, xa_air_term_args(tm), valtbl);
            if jinfo.is_none() {
                xa_be_x64_scan_jtbl_targets(tail(ord), blks, valtbl, bmap, bjoin_m, air_fn, ctx0, acc)
            } else {
                let ar = xa_be_x64_jtbl_collect_arms(nth(4, jinfo), bmap, bjoin_m, air_fn, ctx0, HashMap::new(), acc);
                let seen = head(ar);
                let acc1 = tail(ar);
                let has_gap = (seen.len() < nth(3, jinfo));
                let dbref0 = nth(5, jinfo);
                let dbref = (if bjoin_m.is_none() { dbref0 } else { xa_be_x64_resolve_bref(dbref0, bjoin_m, 6) });
                let dbid = bmap.get(xa_air_v_op_arg1(dbref));
                let acc2 = if ((!al_truthy(&(has_gap))) ||
                        dbid.is_none() ||
                        acc1.contains_key(dbid) ||
                        al_truthy(&(xa_be_x64_bref_has_copies_p(dbref, air_fn, ctx0)))) {
                    acc1
                } else {
                    map_put(acc1, dbid, true)
                };
                xa_be_x64_scan_jtbl_targets(tail(ord), blks, valtbl, bmap, bjoin_m, air_fn, ctx0, acc2)
            }
        } else {
            xa_be_x64_scan_jtbl_targets(tail(ord), blks, valtbl, bmap, bjoin_m, air_fn, ctx0, acc)
        }
    }
}

/// Allocate global `xjta_b_*` entry alias labels for exactly the blocks a dense jump table references directly in .data.
/// `ctx0` is the emission context without its alias map, enough to compute edge copies.
pub fn xa_be_x64_alloc_jtbl_blk_lbls(air_fn: Val, emit_ord: Val, bmap: Val, bjoin_m: Val, ctx0: Val, cmod: Val) -> Val {
    let blks = xa_air_fn_blocks(air_fn);
    let tset = xa_be_x64_scan_jtbl_targets(emit_ord, blks, xa_air_fn_valtbl(air_fn), bmap, bjoin_m, air_fn, ctx0, HashMap::new());
    if (tset.len() == 0) {
        cons(None, cmod)
    } else {
        xa_be_x64_alloc_jtbl_blk_lbls_loop(map_keys(tset), HashMap::new(), cmod)
    }
}

/// Assign jump-table targets for each distinct switch key (keeping first arm on duplicates):
/// copy-free arms point straight to the target block's global `xjta_b_*` alias with zero trampoline.
pub fn xa_be_x64_jtbl_prep_arms(src_bid: Val, arms: Val, kmap: Val, tramps: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    if arms.is_none() {
        vec![kmap, reverse(tramps), st]
    } else {
        let arm = head(arms);
        let key = xa_air_v_op_arg1(arm);
        let bref0 = xa_air_v_op_arg2(arm);
        if kmap.contains_key(key) {
            xa_be_x64_jtbl_prep_arms(src_bid, tail(arms), kmap, tramps, air_fn, ctx, st)
        } else {
            let bjoin_m = al_at(ctx, 9);
            let bref = (if bjoin_m.is_none() { bref0 } else { xa_be_x64_resolve_bref(bref0, bjoin_m, 6) });
            let bname = xa_air_v_op_arg1(bref);
            let dst_bid = (al_at(ctx, 7)).get(bname);
            let dst_lbl = xa_be_x64_block_label(al_at(ctx, 6), dst_bid);
            let jbl = if ((ctx.len() > 12) && (!((al_at(ctx, 12)).is_none()))) {
                (al_at(ctx, 12)).get(dst_bid)
            } else {
                None
            };
            let movs = xa_be_x64_bref_edge_movs(bref, air_fn, ctx);
            let has_ec = al_or(
                xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(bref)),
                || (pairp(movs) || pairp(xa_be_x64_backedge_scrub_locs(bref, air_fn, ctx)))
            );
            if ((!al_truthy(&(has_ec))) && (!jbl.is_none())) {
                xa_be_x64_jtbl_prep_arms(src_bid, tail(arms), map_put(kmap, key, jbl), tramps, air_fn, ctx, st)
            } else {
                let lp = xa_be_x64_new_data_lbl("xjta_", st);
                let tlbl = head(lp);
                xa_be_x64_jtbl_prep_arms(src_bid, tail(arms), map_put(kmap, key, tlbl), cons(vec![tlbl, bref, dst_lbl], tramps), air_fn, ctx, tail(lp))
            }
        }
    }
}

/// Emit contiguous 8-byte label relocation entries in .data for a dense switch jump table.
pub fn xa_be_x64_emit_jtbl_data(cur: Val, lim: Val, kmap: Val, def_target: Val, cm: Val) -> Val {
    if (cur >= lim) {
        cm
    } else {
        let hit = kmap.get(cur);
        xa_be_x64_emit_jtbl_data((cur + 1), lim, kmap, def_target, xa_cmod_emit_data(vec![47, (if hit.is_none() { def_target } else { hit })], cm))
    }
}

/// Emit per-arm jump-table landing pads that execute SSA edge copies before jumping to the target block.
pub fn xa_be_x64_emit_jtbl_tramps(src_bid: Val, tramps: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    if tramps.is_none() {
        st
    } else {
        let tr = head(tramps);
        let tlbl = nth(0, tr);
        let bref = nth(1, tr);
        let dst_lbl = nth(2, tr);
        let st1 = {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![0, tlbl], __th_1);
            let __th_3 = xa_be_x64_emit_edge_copies(src_bid, bref, air_fn, ctx, __th_2);
            xa_be_x64_emit(vec![7, dst_lbl], __th_3)
        };
        xa_be_x64_emit_jtbl_tramps(src_bid, tail(tramps), air_fn, ctx, st1)
    }
}

/// Lower a dense integer `switch` into an O(1) bounds-checked jump table (handling fixnum tag check/untag
/// for val scrutinees, indirect `jmp r11`, direct copy-free targets, and safe temp restoration).
pub fn xa_be_x64_emit_switch_jtbl(src_bid: Val, info: Val, next_bid: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let op_scrut = nth(0, info);
    let scrut_val_p = nth(1, info);
    let mn = nth(2, info);
    let span = nth(3, info);
    let arms = nth(4, info);
    let def_bref0 = nth(5, info);
    let bjoin_m = al_at(ctx, 9);
    let def_bref = (if bjoin_m.is_none() { def_bref0 } else { xa_be_x64_resolve_bref(def_bref0, bjoin_m, 6) });
    let fr = al_at(ctx, 4);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let data_map = al_at(ctx, 1);
    let bmap = al_at(ctx, 7);
    let blk_lbl_map = al_at(ctx, 6);
    let def_bid = bmap.get(xa_air_v_op_arg1(def_bref));
    let def_lbl = xa_be_x64_block_label(blk_lbl_map, def_bid);
    let def_jbl = if ((ctx.len() > 12) && (!((al_at(ctx, 12)).is_none()))) {
        (al_at(ctx, 12)).get(def_bid)
    } else {
        None
    };
    let def_has_ec = xa_be_x64_bref_has_copies_p(def_bref, air_fn, ctx);
    let sg = if al_eq(xa_air_v_op_tag(op_scrut), sym("var")) {
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_scrut), loc_map, vmap, fr))
    } else {
        -1
    };
    let direct_reg_p = (
        (mn == 0) &&
        ((!al_truthy(&(scrut_val_p))) && ((sg >= 0) && ((!(sg == 11)) && (!((sg & 7) == 4)))))
    );
    let dl_r = (if al_truthy(&(direct_reg_p)) { cons(None, st) } else { xa_be_x64_new_lbl(".Lswdr_", st) });
    let def_entry = head(dl_r);
    let pr = xa_be_x64_jtbl_prep_arms(src_bid, arms, HashMap::new(), None, air_fn, ctx, tail(dl_r));
    let kmap = nth(0, pr);
    let tramps = nth(1, pr);
    let st1 = nth(2, pr);
    let has_gap = (kmap.len() < span);
    let direct_def_p = if al_truthy(&(has_gap)) {
        ((!al_truthy(&(def_has_ec))) && (!def_jbl.is_none()))
    } else {
        (!al_truthy(&(def_has_ec)))
    };
    let dt_r = (if al_truthy(&(direct_def_p)) { cons((if al_truthy(&(has_gap)) { def_jbl } else { def_lbl }), st1) } else { (if al_truthy(&(has_gap)) { xa_be_x64_new_data_lbl("xjtd_", st1) } else { xa_be_x64_new_lbl(".Lswd_", st1) }) });
    let def_target = head(dt_r);
    let jlp = xa_be_x64_new_data_lbl("xjtbl_", tail(dt_r));
    let jtbl_lbl = head(jlp);
    let st2 = tail(jlp);
    let cm1 = {
        let __th_1 = nth(2, st2);
        let __th_2 = xa_cmod_emit_data(vec![50], __th_1);
        let __th_3 = xa_cmod_emit_data(vec![0, jtbl_lbl], __th_2);
        xa_be_x64_emit_jtbl_data(mn, (mn + span), kmap, def_target, __th_3)
    };
    let st3 = vec![nth(0, st2), nth(1, st2), cm1];
    if al_truthy(&(direct_reg_p)) {
        let st4 = if al_truthy(&(xa_be_x64_switch_masked_p(air_fn, src_bid, xa_air_v_op_arg1(op_scrut), span))) {
            st3
        } else {
            xa_be_x64_emit_seq(vec![
                vec![10, sg, span],
                vec![5, "ae", (if al_truthy(&(direct_def_p)) { def_lbl } else { def_target })]
            ], st3)
        };
        let st5 = xa_be_x64_emit_jtbl_tramps(src_bid, tramps, air_fn, ctx, xa_be_x64_emit_seq(vec![vec![15, 11, jtbl_lbl], vec![44, 11, 11, sg], vec![60, 11]], st4));
        if al_truthy(&(direct_def_p)) {
            st5
        } else {
            xa_be_x64_emit_jump_to_bref(src_bid, def_bref, next_bid, air_fn, ctx, xa_be_x64_emit(vec![0, def_target], st5))
        }
    } else {
        xa_be_x64_emit_switch_jtbl_tmp(src_bid, op_scrut, scrut_val_p, mn, span, def_bref, def_entry, def_target, direct_def_p, jtbl_lbl, tramps, next_bid, air_fn, ctx, st3)
    }
}

/// General jump-table dispatch: loads the scrutinee into a saved temp, untags/rebases it, bounds-checks against the
/// span and restores the temp on both the table and default paths.
pub fn xa_be_x64_emit_switch_jtbl_tmp(src_bid: Val, op_scrut: Val, scrut_val_p: Val, mn: Val, span: Val, def_bref: Val, def_entry: Val, def_target: Val, direct_def_p: Val, jtbl_lbl: Val, tramps: Val, next_bid: Val, air_fn: Val, ctx: Val, st3: Val) -> Val {
    let fr = al_at(ctx, 4);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let data_map = al_at(ctx, 1);
    let t0 = xa_be_x64_pick_gpr_temp(None);
    let tmp0 = xa_be_x64_fr_tmp0(fr);
    let st4 = {
        let __th_1 = st3;
        let __th_2 = xa_be_x64_emit(vec![3, 5, tmp0, t0], __th_1);
        xa_be_x64_load_op_gpr(op_scrut, t0, loc_map, vmap, fr, None, data_map, __th_2)
    };
    let st5 = if al_truthy(&(scrut_val_p)) {
        {
            let __th_1 = st4;
            let __th_2 = xa_be_x64_emit(vec![13, t0, 7], __th_1);
            let __th_3 = xa_be_x64_emit(vec![5, "ne", def_entry], __th_2);
            xa_be_x64_emit(vec![36, t0, 3], __th_3)
        }
    } else {
        st4
    };
    let st6 = (if (mn == 0) { st5 } else { (if al_truthy(&(xa_be_x64_i32_fits(mn))) { xa_be_x64_emit(vec![12, t0, mn], st5) } else { {
        let __th_1 = st5;
        let __th_2 = xa_be_x64_emit(vec![4, 11, mn], __th_1);
        xa_be_x64_emit(vec![24, t0, 11], __th_2)
    } }) });
    let st7 = {
        let __th_1 = st6;
        let __th_2 = xa_be_x64_emit_seq(vec![
            vec![10, t0, span],
            vec![5, "ae", def_entry],
            vec![15, 11, jtbl_lbl],
            vec![44, 11, 11, t0],
            vec![2, t0, 5, tmp0],
            vec![60, 11]
        ], __th_1);
        let __th_3 = xa_be_x64_emit_jtbl_tramps(src_bid, tramps, air_fn, ctx, __th_2);
        xa_be_x64_emit_seq(vec![vec![0, def_entry], vec![2, t0, 5, tmp0]], __th_3)
    };
    let st8 = (if al_truthy(&(direct_def_p)) { st7 } else { xa_be_x64_emit(vec![0, def_target], st7) });
    xa_be_x64_emit_jump_to_bref(src_bid, def_bref, next_bid, air_fn, ctx, st8)
}

/// True when switch scrutinee `nm` is defined in block `bid` by `l.and` with a constant mask in [0, span), so the
/// table index is always in range and its bounds check is redundant.
pub fn xa_be_x64_switch_masked_p(air_fn: Val, bid: Val, nm: Val, span: Val) -> Val {
    let insts = xa_air_blk_insts(xa_air_v_blk_at(xa_air_fn_blocks(air_fn), bid));
    xa_be_x64_switch_masked_loop(insts, al_wrap((xa_air_v_ninsts(insts) - 1)), nm, span)
}

/// Scans a block backwards for the definition of `nm` (see xa-be-x64-switch-masked-p). Narrow results are kept
/// sign-extended in their 64-bit register, so the mask must also clear the type's sign bit (i8 needs a mask below
/// 128; i16/i32/i64 are covered by span <= 256); other result types never qualify.
pub fn xa_be_x64_switch_masked_loop(insts: Val, i: Val, nm: Val, span: Val) -> Val {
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
            xa_be_x64_switch_masked_loop(insts, al_wrap((i - 1)), nm, span)
        }
    }
}

/// Return the logical inverse of an x86-64 condition code (e.g. "e" <-> "ne", "l" <-> "ge").
pub fn xa_be_x64_invert_cc(cc: Val) -> Val {
    match cc {
        "e" => {
            "ne"
        }
        "ne" => {
            "e"
        }
        "l" => {
            "ge"
        }
        "ge" => {
            "l"
        }
        "le" => {
            "g"
        }
        "g" => {
            "le"
        }
        "b" => {
            "ae"
        }
        "ae" => {
            "b"
        }
        "be" => {
            "a"
        }
        "a" => {
            "be"
        }
        "o" => {
            "no"
        }
        "no" => {
            "o"
        }
        "s" => {
            "ns"
        }
        "ns" => {
            "s"
        }
        _ => {
            panic!("{}", concat("x64: cannot invert condition code ", cc.to_string()));
        }
    }
}

/// Emit a cold out-of-line edge-copy stub into `cold-acc` and return the updated codegen state.
pub fn xa_be_x64_emit_cold_edge_stub(lbl: Val, movs: Val, bref: Val, tgt_lbl: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let sc0 = vec![cons(vec![0, lbl], nth(1, st)), nth(0, st), nth(2, st)];
    let sc1 = xa_be_x64_emit_edge_copies_movs(movs, bref, air_fn, ctx, sc0);
    let sc2 = xa_be_x64_emit(vec![7, tgt_lbl], sc1);
    vec![nth(1, sc2), nth(0, sc2), nth(2, sc2)]
}

/// True when block `bid` is a loop header (`"loop-header"` attr), so edge copies targeting it stay inline.
// local
fn xa_be_x64_blk_lh_p(air_fn: Val, bid: Val) -> Val {
    if (bid < 0) {
        None
    } else {
        let battrs = xa_air_blk_attrs(xa_air_v_blk_at(xa_air_fn_blocks(air_fn), bid));
        (if pairp(battrs) { xa_air_v_has_attr_p(battrs, "loop-header") } else { None })
    }
}

/// Emit a conditional branch from live RFLAGS with fallthrough optimization and out-of-line cold edge-copy stubs
/// whenever the copy-free arm falls straight through to `next-bid` (keeping hot loop back-edge copies inline).
pub fn xa_be_x64_emit_cc_br(cc: Val, bid: Val, tbref0: Val, fbref0: Val, next_bid: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let blk_lbl_map = al_at(ctx, 6);
    let bmap = al_at(ctx, 7);
    let bjoin_m = al_at(ctx, 9);
    let tbref = (if bjoin_m.is_none() { tbref0 } else { xa_be_x64_resolve_bref(tbref0, bjoin_m, 6) });
    let fbref = (if bjoin_m.is_none() { fbref0 } else { xa_be_x64_resolve_bref(fbref0, bjoin_m, 6) });
    let tbid = bmap.get(xa_air_v_op_arg1(tbref));
    let fbid = bmap.get(xa_air_v_op_arg1(fbref));
    let tlbl = xa_be_x64_block_label(blk_lbl_map, tbid);
    let flbl = xa_be_x64_block_label(blk_lbl_map, fbid);
    let tmovs = xa_be_x64_bref_edge_movs(tbref, air_fn, ctx);
    let fmovs = xa_be_x64_bref_edge_movs(fbref, air_fn, ctx);
    let tec_p = al_or(
        xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(tbref)),
        || (pairp(tmovs) || pairp(xa_be_x64_backedge_scrub_locs(tbref, air_fn, ctx)))
    );
    let fec_p = al_or(
        xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(fbref)),
        || (pairp(fmovs) || pairp(xa_be_x64_backedge_scrub_locs(fbref, air_fn, ctx)))
    );
    let t_lh = (if (tbid == bid) { true } else { xa_be_x64_blk_lh_p(air_fn, tbid) });
    let f_lh = (if (fbid == bid) { true } else { xa_be_x64_blk_lh_p(air_fn, fbid) });
    let inv_cc = xa_be_x64_invert_cc(cc);
    if ((!al_truthy(&(tec_p))) && (!al_truthy(&(fec_p)))) {
        if ((!next_bid.is_none()) && (fbid == next_bid)) {
            xa_be_x64_emit(vec![5, cc, tlbl], st)
        } else if ((!next_bid.is_none()) && (tbid == next_bid)) {
            xa_be_x64_emit(vec![5, inv_cc, flbl], st)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![5, cc, tlbl], __th_1);
            xa_be_x64_emit(vec![7, flbl], __th_2)
        }
    } else if (al_truthy(&(tec_p)) && (!al_truthy(&(fec_p)))) {
        if ((!next_bid.is_none()) &&
            (fbid == next_bid) &&
            (!(tbid == fbid)) &&
            ((!al_truthy(&(t_lh))) || al_truthy(&(f_lh)))) {
            let lt_r = xa_be_x64_new_lbl(".Lbte_", st);
            let lt = head(lt_r);
            let st1 = xa_be_x64_emit(vec![5, cc, lt], tail(lt_r));
            xa_be_x64_emit_cold_edge_stub(lt, tmovs, tbref, tlbl, air_fn, ctx, st1)
        } else {
            let st1 = {
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit(vec![5, inv_cc, flbl], __th_1);
                xa_be_x64_emit_edge_copies_movs(tmovs, tbref, air_fn, ctx, __th_2)
            };
            if ((!next_bid.is_none()) && (tbid == next_bid)) {
                st1
            } else {
                xa_be_x64_emit(vec![7, tlbl], st1)
            }
        }
    } else if ((!al_truthy(&(tec_p))) && al_truthy(&(fec_p))) {
        if ((!next_bid.is_none()) &&
            (tbid == next_bid) &&
            (!(tbid == fbid)) &&
            ((!al_truthy(&(f_lh))) || al_truthy(&(t_lh)))) {
            let lf_r = xa_be_x64_new_lbl(".Lbfe_", st);
            let lf = head(lf_r);
            let st1 = xa_be_x64_emit(vec![5, inv_cc, lf], tail(lf_r));
            xa_be_x64_emit_cold_edge_stub(lf, fmovs, fbref, flbl, air_fn, ctx, st1)
        } else {
            let st1 = {
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit(vec![5, cc, tlbl], __th_1);
                xa_be_x64_emit_edge_copies_movs(fmovs, fbref, air_fn, ctx, __th_2)
            };
            if ((!next_bid.is_none()) && (fbid == next_bid)) {
                st1
            } else {
                xa_be_x64_emit(vec![7, flbl], st1)
            }
        }
    } else {
        let lf_r = xa_be_x64_new_lbl(".Lbrf_", st);
        let lf = head(lf_r);
        let st1 = {
            let __th_1 = tail(lf_r);
            let __th_2 = xa_be_x64_emit(vec![5, inv_cc, lf], __th_1);
            let __th_3 = xa_be_x64_emit_edge_copies_movs(tmovs, tbref, air_fn, ctx, __th_2);
            let __th_4 = xa_be_x64_emit(vec![7, tlbl], __th_3);
            let __th_5 = xa_be_x64_emit(vec![0, lf], __th_4);
            xa_be_x64_emit_edge_copies_movs(fmovs, fbref, air_fn, ctx, __th_5)
        };
        if ((!next_bid.is_none()) && (fbid == next_bid)) {
            st1
        } else {
            xa_be_x64_emit(vec![7, flbl], st1)
        }
    }
}

/// Emit the 2-branch RFLAGS sequence required for compound IEEE-754 predicates (oeq, une, ord, uno) after ucomisd.
pub fn xa_be_x64_emit_fcmp2_br(pred: Val, bid: Val, tbref0: Val, fbref0: Val, next_bid: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let blk_lbl_map = al_at(ctx, 6);
    let bmap = al_at(ctx, 7);
    let bjoin_m = al_at(ctx, 9);
    let tbref = (if bjoin_m.is_none() { tbref0 } else { xa_be_x64_resolve_bref(tbref0, bjoin_m, 6) });
    let fbref = (if bjoin_m.is_none() { fbref0 } else { xa_be_x64_resolve_bref(fbref0, bjoin_m, 6) });
    let tbid = bmap.get(xa_air_v_op_arg1(tbref));
    let fbid = bmap.get(xa_air_v_op_arg1(fbref));
    let tlbl = xa_be_x64_block_label(blk_lbl_map, tbid);
    let flbl = xa_be_x64_block_label(blk_lbl_map, fbid);
    let tmovs = xa_be_x64_bref_edge_movs(tbref, air_fn, ctx);
    let fmovs = xa_be_x64_bref_edge_movs(fbref, air_fn, ctx);
    let tec_p = al_or(
        xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(tbref)),
        || (pairp(tmovs) || pairp(xa_be_x64_backedge_scrub_locs(tbref, air_fn, ctx)))
    );
    let fec_p = al_or(
        xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(fbref)),
        || (pairp(fmovs) || pairp(xa_be_x64_backedge_scrub_locs(fbref, air_fn, ctx)))
    );
    let tr_r = (if al_truthy(&(tec_p)) { xa_be_x64_new_lbl(".Lft_", st) } else { cons(tlbl, st) });
    let t_edge = head(tr_r);
    let fr_r = if al_truthy(&(fec_p)) {
        xa_be_x64_new_lbl(".Lff_", tail(tr_r))
    } else {
        cons(flbl, tail(tr_r))
    };
    let f_edge = head(fr_r);
    let s0 = tail(fr_r);
    let s1 = (if ((pred == "oeq") || (pred == "eq")) { {
        let __th_1 = s0;
        let __th_2 = xa_be_x64_emit(vec![5, "b", f_edge], __th_1);
        let __th_3 = xa_be_x64_emit(vec![5, "e", t_edge], __th_2);
        xa_be_x64_emit(vec![7, f_edge], __th_3)
    } } else { (if ((pred == "une") || (pred == "ne")) { {
        let __th_1 = s0;
        let __th_2 = xa_be_x64_emit(vec![5, "ne", t_edge], __th_1);
        let __th_3 = xa_be_x64_emit(vec![5, "b", t_edge], __th_2);
        xa_be_x64_emit(vec![7, f_edge], __th_3)
    } } else { (if (pred == "ord") { {
        let __th_1 = s0;
        let __th_2 = xa_be_x64_emit(vec![5, "ne", t_edge], __th_1);
        let __th_3 = xa_be_x64_emit(vec![5, "ae", t_edge], __th_2);
        xa_be_x64_emit(vec![7, f_edge], __th_3)
    } } else { {
        let __th_1 = s0;
        let __th_2 = xa_be_x64_emit(vec![5, "ne", f_edge], __th_1);
        let __th_3 = xa_be_x64_emit(vec![5, "b", t_edge], __th_2);
        xa_be_x64_emit(vec![7, f_edge], __th_3)
    } }) }) });
    let s2 = if al_truthy(&(tec_p)) {
        {
            let st1 = {
                let __th_1 = s1;
                let __th_2 = xa_be_x64_emit(vec![0, t_edge], __th_1);
                xa_be_x64_emit_edge_copies_movs(tmovs, tbref, air_fn, ctx, __th_2)
            };
            if ((!next_bid.is_none()) && (tbid == next_bid) && (!al_truthy(&(fec_p)))) {
                st1
            } else {
                xa_be_x64_emit(vec![7, tlbl], st1)
            }
        }
    } else {
        s1
    };
    if al_truthy(&(fec_p)) {
        let st2 = {
            let __th_1 = s2;
            let __th_2 = xa_be_x64_emit(vec![0, f_edge], __th_1);
            xa_be_x64_emit_edge_copies_movs(fmovs, fbref, air_fn, ctx, __th_2)
        };
        if ((!next_bid.is_none()) && (fbid == next_bid)) {
            st2
        } else {
            xa_be_x64_emit(vec![7, flbl], st2)
        }
    } else {
        s2
    }
}

/// Count vreg uses inside a `blk-ref` or `sw-arm` without allocating a worklist.
// local
// !unique: m: !map, -> !map
fn xa_be_x64_count_bargs(ops: Val, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ops.is_none() {
        m
    } else {
        let op = head(ops);
        if al_eq(xa_air_v_op_tag(op), sym("var")) {
            let vn = xa_air_v_op_arg1(op);
            let c = m.get(vn);
            xa_be_x64_count_bargs(tail(ops), map_put(m, vn, (if c.is_none() { 1 } else { al_wrap((c + 1)) })))
        } else {
            xa_be_x64_count_bargs(tail(ops), m)
        }
    }
}

/// Direct traversal counting vreg occurrences across operands, block refs, and switch arms.
// local
// !unique: m: !map, -> !map
fn xa_be_x64_count_ops_wl(wl: Val, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if wl.is_none() {
        m
    } else {
        let op = head(wl);
        let rest = tail(wl);
        let tag = xa_air_v_op_tag(op);
        if al_eq(tag, sym("var")) {
            let vn = xa_air_v_op_arg1(op);
            let c = m.get(vn);
            xa_be_x64_count_ops_wl(rest, map_put(m, vn, (if c.is_none() { 1 } else { al_wrap((c + 1)) })))
        } else if al_eq(tag, sym("blk-ref")) {
            let bargs = xa_air_v_op_arg2(op);
            xa_be_x64_count_ops_wl(rest, (if bargs.is_none() { m } else { xa_be_x64_count_bargs(bargs, m) }))
        } else if al_eq(tag, sym("sw-arm")) {
            let bargs = xa_air_v_op_arg2(xa_air_v_op_arg2(op));
            xa_be_x64_count_ops_wl(rest, (if bargs.is_none() { m } else { xa_be_x64_count_bargs(bargs, m) }))
        } else {
            xa_be_x64_count_ops_wl(rest, m)
        }
    }
}

/// Accumulate vreg use counts across all instructions in a block.
// local
// !unique: m: !map, -> !map
fn xa_be_x64_count_insts_uses(insts: Val, i: Val, n: Val, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (i >= n) {
        m
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        xa_be_x64_count_insts_uses(insts, al_wrap((i + 1)), n, xa_be_x64_count_ops_wl(xa_air_inst_args(ins), m))
    }
}

/// Compute per-vreg use counts across a whole function to identify single-use compare/ovf flags for branch fusion.
// local
// !unique: m: !map
fn xa_be_x64_count_fn_uses_blks(blks: Val, i: Val, n: Val, m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (i >= n) {
        m
    } else {
        let blk = xa_air_v_blk_at(blks, i);
        let insts = xa_air_blk_insts(blk);
        let m1: HashMap<Val, Val> = xa_be_x64_count_insts_uses(insts, 0, xa_air_v_ninsts(insts), m); // !unique
        let tm = xa_air_blk_term(blk);
        if tm.is_none() {
            xa_be_x64_count_fn_uses_blks(blks, al_wrap((i + 1)), n, m1)
        } else {
            xa_be_x64_count_fn_uses_blks(blks, al_wrap((i + 1)), n, xa_be_x64_count_ops_wl(xa_air_term_args(tm), m1))
        }
    }
}

/// Use count of AIR variable `name` (nil when unused) in a use-count table: `(vec vmap counts)` from
/// `xa-be-x64-count-fn-uses` (counts: an i64-vec indexed by vreg id), or a name -> count map.
pub fn xa_be_x64_use_cnt(ucm: Val, name: Val) -> Val {
    if vecp(ucm) {
        let vid = xa_air_ra_vmap_get(ucm[0], name);
        if vid.is_none() {
            None
        } else {
            let c = al_vec_ref(ucm[1], vid);
            if (c == 0) {
                None
            } else {
                c
            }
        }
    } else {
        ucm.get(name)
    }
}

/// Counts one use of variable `vn` in slot `vid` of `cv`, or flags slot `nv` for a name without a vreg id.
// local
// !unique: cv: !i64-vec, -> !i64-vec
fn xa_be_x64_ucnt_one(vn: Val, vmap: Val, nv: i64, cv: Vec<i64>) -> Vec<i64> {
    let vid = xa_air_ra_vmap_get(vmap, vn);
    if (numberp(vid) && (vid >= 0) && (vid < nv)) {
        i64_vec_set(cv, vid, al_wrap((al_vec_ref(cv, vid) + 1)))
    } else {
        i64_vec_set(cv, nv, 1)
    }
}

/// xa-be-x64-count-bargs over vreg-id slots.
// local
// !unique: cv: !i64-vec, -> !i64-vec
fn xa_be_x64_ucnt_bargs(ops: Val, vmap: Val, nv: i64, cv: Vec<i64>) -> Vec<i64> {
    if ops.is_none() {
        cv
    } else {
        let op = head(ops);
        if al_eq(xa_air_v_op_tag(op), sym("var")) {
            xa_be_x64_ucnt_bargs(tail(ops), vmap, nv, xa_be_x64_ucnt_one(xa_air_v_op_arg1(op), vmap, nv, cv))
        } else {
            xa_be_x64_ucnt_bargs(tail(ops), vmap, nv, cv)
        }
    }
}

/// xa-be-x64-count-ops-wl over vreg-id slots.
// local
// !unique: cv: !i64-vec, -> !i64-vec
fn xa_be_x64_ucnt_ops(wl: Val, vmap: Val, nv: i64, cv: Vec<i64>) -> Vec<i64> {
    if wl.is_none() {
        cv
    } else {
        let op = head(wl);
        let rest = tail(wl);
        let tag = xa_air_v_op_tag(op);
        if al_eq(tag, sym("var")) {
            xa_be_x64_ucnt_ops(rest, vmap, nv, xa_be_x64_ucnt_one(xa_air_v_op_arg1(op), vmap, nv, cv))
        } else if al_eq(tag, sym("blk-ref")) {
            let bargs = xa_air_v_op_arg2(op);
            xa_be_x64_ucnt_ops(rest, vmap, nv, (if bargs.is_none() { cv } else { xa_be_x64_ucnt_bargs(bargs, vmap, nv, cv) }))
        } else if al_eq(tag, sym("sw-arm")) {
            let bargs = xa_air_v_op_arg2(xa_air_v_op_arg2(op));
            xa_be_x64_ucnt_ops(rest, vmap, nv, (if bargs.is_none() { cv } else { xa_be_x64_ucnt_bargs(bargs, vmap, nv, cv) }))
        } else {
            xa_be_x64_ucnt_ops(rest, vmap, nv, cv)
        }
    }
}

/// xa-be-x64-count-insts-uses over vreg-id slots.
// local
// !unique: cv: !i64-vec, -> !i64-vec
fn xa_be_x64_ucnt_insts(insts: Val, i: Val, n: Val, vmap: Val, nv: i64, cv: Vec<i64>) -> Vec<i64> {
    if (i >= n) {
        cv
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        xa_be_x64_ucnt_insts(insts, al_wrap((i + 1)), n, vmap, nv, xa_be_x64_ucnt_ops(xa_air_inst_args(ins), vmap, nv, cv))
    }
}

/// xa-be-x64-count-fn-uses-blks over vreg-id slots.
// local
// !unique: cv: !i64-vec, -> !i64-vec
fn xa_be_x64_ucnt_blks(blks: Val, i: Val, n: Val, vmap: Val, nv: i64, cv: Vec<i64>) -> Vec<i64> {
    if (i >= n) {
        cv
    } else {
        let blk = xa_air_v_blk_at(blks, i);
        let insts = xa_air_blk_insts(blk);
        let cv1: Vec<i64> = xa_be_x64_ucnt_insts(insts, 0, xa_air_v_ninsts(insts), vmap, nv, cv); // !unique
        let tm = xa_air_blk_term(blk);
        if tm.is_none() {
            xa_be_x64_ucnt_blks(blks, al_wrap((i + 1)), n, vmap, nv, cv1)
        } else {
            xa_be_x64_ucnt_blks(blks, al_wrap((i + 1)), n, vmap, nv, xa_be_x64_ucnt_ops(xa_air_term_args(tm), vmap, nv, cv1))
        }
    }
}

/// Use counts of a function's AIR variables for xa-be-x64-use-cnt: one slot per vreg id of an `nv + 1` slot i64-vec
/// filled in place (no allocation, so it stays young) when it fits the dense-table cap and every used name has a vreg
/// id (slot `nv` flags one that does not), else the name -> count map of xa-be-x64-count-fn-uses-blks.
pub fn xa_be_x64_count_fn_uses(blks: Val, nblks: Val, vmap: Val, nv: Val) -> Val {
    if ((nv <= 0) || (nv >= xa_be_x64_live_vids_cap())) {
        xa_be_x64_count_fn_uses_blks(blks, 0, nblks, HashMap::new())
    } else {
        let cv = xa_be_x64_ucnt_blks(blks, 0, nblks, vmap, nv, vec![0; (al_wrap((nv + 1))) as usize]);
        if (al_vec_ref(cv, nv) == 0) {
            vec![vmap, cv]
        } else {
            xa_be_x64_count_fn_uses_blks(blks, 0, nblks, HashMap::new())
        }
    }
}

/// Count occurrences of variable `cname` in a block-reference argument list.
pub fn xa_be_x64_bref_var_count_loop(cname: Val, ops: Val, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else {
        let op = head(ops);
        xa_be_x64_bref_var_count_loop(cname, tail(ops), if (al_eq(xa_air_v_op_tag(op), sym("var")) && (xa_air_v_op_arg1(op) == cname)) {
            al_wrap((acc + 1))
        } else {
            acc
        })
    }
}

/// Check that substituting an integer constant for `cname` in edge arguments never feeds a `val`-typed block parameter.
pub fn xa_be_x64_bref_subst_safe_loop(cname: Val, bparams: Val, ops: Val) -> Val {
    if (bparams.is_none() || ops.is_none()) {
        true
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) &&
        (xa_air_v_op_arg1(head(ops)) == cname) &&
        al_truthy(&(xa_air_v_type_is_p(xa_air_v_param_type(head(bparams)), "val")))) {
        None
    } else {
        xa_be_x64_bref_subst_safe_loop(cname, tail(bparams), tail(ops))
    }
}

/// Check whether replacing condition variable `cname` with a boolean immediate in `bref` is type-safe for its target block.
pub fn xa_be_x64_bref_subst_safe_p(cname: Val, bref: Val, air_fn: Val, bmap: Val) -> Val {
    let bname = xa_air_v_op_arg1(bref);
    let bargs = xa_air_v_op_arg2(bref);
    if bargs.is_none() {
        true
    } else {
        let dst_bid = bmap.get(bname);
        let dblk = xa_air_v_blk_at(xa_air_fn_blocks(air_fn), dst_bid);
        xa_be_x64_bref_subst_safe_loop(cname, xa_air_blk_params(dblk), bargs)
    }
}

/// Replace every variable reference to `cname` in an edge argument list with `(imm-i imm-val)`.
pub fn xa_be_x64_bref_subst_args(cname: Val, imm_val: Val, ops: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let op = head(ops);
        xa_be_x64_bref_subst_args(cname, imm_val, tail(ops), cons(
            if (al_eq(xa_air_v_op_tag(op), sym("var")) && (xa_air_v_op_arg1(op) == cname)) {
                vec![sym("imm-i"), imm_val]
            } else {
                op
            },
            acc
        ))
    }
}

/// Substitute known branch condition value `imm-val` for `cname` inside a block reference's arguments.
pub fn xa_be_x64_bref_subst(cname: Val, imm_val: Val, bref: Val) -> Val {
    let bargs = xa_air_v_op_arg2(bref);
    if bargs.is_none() {
        bref
    } else {
        vec![sym("blk-ref"), xa_air_v_op_arg1(bref), xa_be_x64_bref_subst_args(cname, imm_val, bargs, None)]
    }
}

/// Low-bit mask m = 2^n - 1 (1 <= m <= 127) whose `test` stays the compact imm8 form, as a predicate.
pub fn xa_be_x64_low_mask_p(m: Val) -> Val {
    match m {
        1 | 3 | 7 | 15 | 31 | 63 | 127 => {
            true
        }
        _ => {
            None
        }
    }
}

/// Recognize a single-use `t = l.and x m` (64-bit, low-bit mask m, x a vreg) compared by `l.eq`/`l.ne` against a
/// nonzero k with k <= m. `(x & m) == k` holds exactly when `((x - k) & m) == 0`, so the tag check lowers to
/// `lea s, [x - k]; test s, m` (one instruction less than `mov`/`and`/`cmp`, and `x` stays intact for copy
/// propagation). Returns `(list 'lea cc x-op k m t-name)` or nil.
pub fn xa_be_x64_and_tag_info(prev_ins: Val, last_ins: Val, use_cnt_m: Val) -> Val {
    let pop0 = xa_air_inst_op(prev_ins);
    let pop = (if stringp(pop0) { pop0 } else { pop0.to_string() });
    let largs = (if (pop == "l.and") { xa_air_inst_args(last_ins) } else { None });
    let la0 = nth(0, largs);
    let la1 = nth(1, largs);
    let tk = (if largs.is_none() { None } else { (if (al_eq(xa_air_v_op_tag(la0), sym("var")) && al_eq(xa_air_v_op_tag(la1), sym("imm-i"))) { cons(xa_air_v_op_arg1(la0), xa_air_v_op_arg1(la1)) } else { (if (al_eq(xa_air_v_op_tag(la1), sym("var")) && al_eq(xa_air_v_op_tag(la0), sym("imm-i"))) { cons(xa_air_v_op_arg1(la1), xa_air_v_op_arg1(la0)) } else { None }) }) });
    let pdsts = (if tk.is_none() { None } else { xa_air_inst_dsts(prev_ins) });
    if (tk.is_none() ||
        (!numberp(tail(tk))) ||
        (!(xa_be_x64_use_cnt(use_cnt_m, head(tk)) == 1)) ||
        (!(pairp(pdsts) &&
            tail(pdsts).is_none() &&
            (xa_air_v_dst_name(head(pdsts)) == head(tk)) &&
            al_truthy(&(xa_be_x64_w64_p(xa_air_v_dst_type(head(pdsts)).to_string())))))) {
        None
    } else {
        let k = tail(tk);
        let pargs = xa_air_inst_args(prev_ins);
        let p0 = nth(0, pargs);
        let p1 = nth(1, pargs);
        let xm = (if (al_eq(xa_air_v_op_tag(p0), sym("var")) && al_eq(xa_air_v_op_tag(p1), sym("imm-i"))) { cons(p0, xa_air_v_op_arg1(p1)) } else { (if (al_eq(xa_air_v_op_tag(p1), sym("var")) && al_eq(xa_air_v_op_tag(p0), sym("imm-i"))) { cons(p1, xa_air_v_op_arg1(p0)) } else { None }) });
        if ((!xm.is_none()) &&
            numberp(tail(xm)) &&
            al_truthy(&(xa_be_x64_low_mask_p(tail(xm)))) &&
            (k >= 1) &&
            (k <= tail(xm))) {
            vec![
                sym("lea"),
                (if (xa_air_inst_op(last_ins).to_string() == "l.eq") { "e" } else { "ne" }),
                head(xm),
                k,
                tail(xm),
                head(tk)
            ]
        } else {
            None
        }
    }
}

/// Check if (l.and ...) + (l.eq/l.ne t 0) can fuse into a single x86 test + jcc; a compare against a nonzero
/// constant falls back to the `lea`+`test` form of `xa-be-x64-and-tag-info`.
pub fn xa_be_x64_and_test_info(prev_ins: Val, last_ins: Val, use_cnt_m: Val, loc_map: Val, vmap: Val, fr: Val) -> Val {
    let lop0 = xa_air_inst_op(last_ins);
    let lop = (if stringp(lop0) { lop0 } else { lop0.to_string() });
    if (!((lop == "l.eq") || (lop == "l.ne"))) {
        None
    } else {
        let largs = xa_air_inst_args(last_ins);
        let la0 = nth(0, largs);
        let la1 = nth(1, largs);
        let tname = (if (al_eq(xa_air_v_op_tag(la0), sym("var")) &&
            al_eq(xa_air_v_op_tag(la1), sym("imm-i")) &&
            (xa_air_v_op_arg1(la1) == 0)) { xa_air_v_op_arg1(la0) } else { (if (al_eq(xa_air_v_op_tag(la1), sym("var")) &&
            al_eq(xa_air_v_op_tag(la0), sym("imm-i")) &&
            (xa_air_v_op_arg1(la0) == 0)) { xa_air_v_op_arg1(la1) } else { None }) });
        let pop0 = xa_air_inst_op(prev_ins);
        let pop = (if stringp(pop0) { pop0 } else { pop0.to_string() });
        if (tname.is_none() || (!(xa_be_x64_use_cnt(use_cnt_m, tname) == 1)) || (!(pop == "l.and"))) {
            if tname.is_none() {
                xa_be_x64_and_tag_info(prev_ins, last_ins, use_cnt_m)
            } else {
                None
            }
        } else {
            let pdsts = xa_air_inst_dsts(prev_ins);
            if (!(pairp(pdsts) &&
                tail(pdsts).is_none() &&
                (xa_air_v_dst_name(head(pdsts)) == tname) &&
                al_truthy(&(xa_be_x64_w64_p(xa_air_v_dst_type(head(pdsts)).to_string()))))) {
                None
            } else {
                let pargs = xa_air_inst_args(prev_ins);
                let p0 = nth(0, pargs);
                let p1 = nth(1, pargs);
                let cc = (if (lop == "l.eq") { "e" } else { "ne" });
                if (al_eq(xa_air_v_op_tag(p1), sym("imm-i")) &&
                    al_truthy(&(xa_be_x64_i32_fits(xa_air_v_op_arg1(p1))))) {
                    vec![sym("imm"), cc, p0, xa_air_v_op_arg1(p1)]
                } else if (al_eq(xa_air_v_op_tag(p0), sym("imm-i")) &&
                    al_truthy(&(xa_be_x64_i32_fits(xa_air_v_op_arg1(p0))))) {
                    vec![sym("imm"), cc, p1, xa_air_v_op_arg1(p0)]
                } else if (al_eq(xa_air_v_op_tag(p1), sym("imm-i")) &&
                    al_eq(xa_air_v_op_tag(p0), sym("var")) &&
                    (!fr.is_none())) {
                    let g0 = xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(p0), loc_map, vmap, fr));
                    if (g0 >= 0) {
                        vec![sym("imm64"), cc, g0, xa_air_v_op_arg1(p1)]
                    } else {
                        None
                    }
                } else if (al_eq(xa_air_v_op_tag(p0), sym("imm-i")) &&
                    al_eq(xa_air_v_op_tag(p1), sym("var")) &&
                    (!fr.is_none())) {
                    let g1 = xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(p1), loc_map, vmap, fr));
                    if (g1 >= 0) {
                        vec![sym("imm64"), cc, g1, xa_air_v_op_arg1(p0)]
                    } else {
                        None
                    }
                } else if (al_eq(xa_air_v_op_tag(p0), sym("var")) && al_eq(xa_air_v_op_tag(p1), sym("var"))) {
                    let g0 = xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(p0), loc_map, vmap, fr));
                    let g1 = xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(p1), loc_map, vmap, fr));
                    if ((g0 >= 0) && (g1 >= 0)) {
                        vec![sym("rr"), cc, g0, g1]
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

/// Returns 0 (not fusible), 1 (1-insn cmp/fcmp/ovf+br), 2 (2-insn l.and + l.eq/ne 0 + br) or 3 (2-insn inline TC-window
/// probe `call.rt rt_w1d_vec_writable|rt_w1d_in_nursery` + l.eq/ne 0 + br, `xa-be-x64-wr-test-info`).
/// When from-bjoin-p is true, tbref/fbref came from a bool-join block J (not exclusively this block),
/// so edge-arg substitution is disallowed and uc == 1 is required strictly.
pub fn xa_be_x64_fusible_br_kind(insts: Val, ni: Val, term: Val, use_cnt_m: Val, air_fn: Val, ctx: Val, from_bjoin_p: Val) -> Val {
    if ((ni <= 0) ||
        term.is_none() ||
        al_truthy(&({
            let top = xa_air_term_op(term);
            (!((if stringp(top) { top } else { top.to_string() }) == "br"))
        }))) {
        0
    } else {
        let targs = xa_air_term_args(term);
        if (targs.is_none() || (!(al_eq(xa_air_v_op_tag(head(targs)), sym("var"))))) {
            0
        } else {
            let cname = xa_air_v_op_arg1(head(targs));
            let uc = xa_be_x64_use_cnt(use_cnt_m, cname);
            let tbref = nth(1, targs);
            let fbref = nth(2, targs);
            let nt_uses = if al_truthy(&(from_bjoin_p)) {
                0
            } else {
                xa_be_x64_bref_var_count_loop(cname, xa_air_v_op_arg2(tbref), 0)
            };
            let nf_uses = if al_truthy(&(from_bjoin_p)) {
                0
            } else {
                xa_be_x64_bref_var_count_loop(cname, xa_air_v_op_arg2(fbref), 0)
            };
            let n_edge = al_wrap((nt_uses + nf_uses));
            if (uc.is_none() || (!(uc == al_wrap((1 + n_edge))))) {
                0
            } else if ((n_edge > 0) &&
                ((!(al_truthy(&(xa_be_x64_bref_subst_safe_p(cname, tbref, air_fn, al_at(ctx, 7)))))) ||
                    (!(al_truthy(&(xa_be_x64_bref_subst_safe_p(cname, fbref, air_fn, al_at(ctx, 7)))))))) {
                0
            } else {
                let last_ins = xa_air_v_inst_at(insts, al_wrap((ni - 1)));
                let lop0 = xa_air_inst_op(last_ins);
                let lop = (if stringp(lop0) { lop0 } else { lop0.to_string() });
                let ldsts = xa_air_inst_dsts(last_ins);
                if ((ni >= 2) &&
                    ((lop == "l.ne") || (lop == "l.eq")) &&
                    (!(xa_air_v_op_arg1(tbref) == xa_air_v_op_arg1(fbref))) &&
                    pairp(ldsts) &&
                    tail(ldsts).is_none() &&
                    (xa_air_v_dst_name(head(ldsts)) == cname) &&
                    (!((xa_be_x64_wr_test_info(xa_air_v_inst_at(insts, al_wrap((ni - 2))), last_ins, use_cnt_m)).is_none()))) {
                    3
                } else if (al_truthy(&(xa_be_x64_cmp_op_p(lop))) || (lop == "l.fcmp")) {
                    if (pairp(ldsts) && tail(ldsts).is_none() && (xa_air_v_dst_name(head(ldsts)) == cname)) {
                        if ((ni >= 2) &&
                            (!((xa_be_x64_and_test_info(xa_air_v_inst_at(insts, al_wrap((ni - 2))), last_ins, use_cnt_m, al_at(ctx, 2), al_at(ctx, 3), al_at(ctx, 4))).is_none()))) {
                            2
                        } else {
                            1
                        }
                    } else {
                        0
                    }
                } else if ((lop == "l.add.ovf") ||
                    (lop == "l.sub.ovf") ||
                    (lop == "l.mul.ovf") ||
                    (lop == "l.add.c") ||
                    (lop == "l.sub.c")) {
                    if (pairp(ldsts) && pairp(tail(ldsts)) && (xa_air_v_dst_name(nth(1, ldsts)) == cname)) {
                        1
                    } else {
                        0
                    }
                } else if (lop == "l.cas") {
                    if (pairp(ldsts) &&
                        pairp(tail(ldsts)) &&
                        (xa_air_v_dst_name(nth(1, ldsts)) == cname) &&
                        al_truthy(&(xa_be_x64_cas64_p(last_ins)))) {
                        1
                    } else {
                        0
                    }
                } else {
                    0
                }
            }
        }
    }
}

/// Check if a block's `br` consumes a single-use flag produced by the immediately preceding cmp/fcmp/ovf/cas op.
pub fn xa_be_x64_fusible_br_p(insts: Val, ni: Val, term: Val, use_cnt_m: Val) -> Val {
    if ((ni <= 0) ||
        term.is_none() ||
        al_truthy(&({
            let top = xa_air_term_op(term);
            (!((if stringp(top) { top } else { top.to_string() }) == "br"))
        }))) {
        None
    } else {
        let targs = xa_air_term_args(term);
        if (targs.is_none() || (!(al_eq(xa_air_v_op_tag(head(targs)), sym("var"))))) {
            None
        } else {
            let cname = xa_air_v_op_arg1(head(targs));
            let uc = xa_be_x64_use_cnt(use_cnt_m, cname);
            if (uc.is_none() || (!(uc == 1))) {
                None
            } else {
                let last_ins = xa_air_v_inst_at(insts, al_wrap((ni - 1)));
                let lop0 = xa_air_inst_op(last_ins);
                let lop = (if stringp(lop0) { lop0 } else { lop0.to_string() });
                let ldsts = xa_air_inst_dsts(last_ins);
                if (al_truthy(&(xa_be_x64_cmp_op_p(lop))) || (lop == "l.fcmp")) {
                    (pairp(ldsts) && (tail(ldsts).is_none() && (xa_air_v_dst_name(head(ldsts)) == cname)))
                } else if ((lop == "l.add.ovf") ||
                    (lop == "l.sub.ovf") ||
                    (lop == "l.mul.ovf") ||
                    (lop == "l.add.c") ||
                    (lop == "l.sub.c")) {
                    (pairp(ldsts) && (pairp(tail(ldsts)) && (xa_air_v_dst_name(nth(1, ldsts)) == cname)))
                } else if (lop == "l.cas") {
                    if pairp(ldsts) {
                        if pairp(tail(ldsts)) {
                            (if (xa_air_v_dst_name(nth(1, ldsts)) == cname) { xa_be_x64_cas64_p(last_ins) } else { None })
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

/// Lower a fused `l.and` + `l.eq`/`l.ne 0` + `br` sequence directly into x86-64 `test` and conditional jump.
pub fn xa_be_x64_lower_fused_and_br(bid: Val, prev_ins: Val, last_ins: Val, term: Val, next_bid: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let targs = xa_air_term_args(term);
    let cname = xa_air_v_op_arg1(head(targs));
    let tbref = xa_be_x64_bref_subst(cname, 1, nth(1, targs));
    let fbref = xa_be_x64_bref_subst(cname, 0, nth(2, targs));
    let data_map = al_at(ctx, 1);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let fr = al_at(ctx, 4);
    let tinfo = xa_be_x64_and_test_info(prev_ins, last_ins, al_at(ctx, 8), loc_map, vmap, fr);
    let kind = nth(0, tinfo);
    let cc = nth(1, tinfo);
    let st1 = (if al_eq(kind, sym("lea")) { {
        let op_x = nth(2, tinfo);
        let k = nth(3, tinfo);
        let mask = nth(4, tinfo);
        let sg0 = xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(nth(5, tinfo), loc_map, vmap, fr));
        let xg = xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_x), loc_map, vmap, fr));
        let sg = (if ((sg0 >= 0) && (!(sg0 == 4)) && (!(sg0 == 5)) && (!(sg0 == xg))) { sg0 } else { 11 });
        if ((xg >= 0) && (!(xg == 4))) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![14, sg, xg, al_wrap((0 - k))], __th_1);
            xa_be_x64_emit(vec![13, sg, mask], __th_2)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op_x, sg, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_x64_emit(vec![14, sg, sg, al_wrap((0 - k))], __th_2);
            xa_be_x64_emit(vec![13, sg, mask], __th_3)
        }
    } } else { (if al_eq(kind, sym("imm")) { {
        let op_x = nth(2, tinfo);
        let mask = nth(3, tinfo);
        let xg = if al_eq(xa_air_v_op_tag(op_x), sym("var")) {
            xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_x), loc_map, vmap, fr))
        } else {
            -1
        };
        if (xg >= 0) {
            xa_be_x64_emit(vec![13, xg, mask], st)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op_x, 11, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_x64_emit(vec![13, 11, mask], __th_2)
        }
    } } else { (if al_eq(kind, sym("imm64")) { {
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![4, 11, nth(3, tinfo)], __th_1);
        xa_be_x64_emit(vec![28, nth(2, tinfo), 11], __th_2)
    } } else { xa_be_x64_emit(vec![28, nth(2, tinfo), nth(3, tinfo)], st) }) }) });
    xa_be_x64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, st1)
}

/// Recognize the inline TC-window probe `w = call.rt rt_w1d_vec_writable|rt_w1d_in_nursery(obj)` (single use) tested
/// by `l.ne w 0` / `l.eq w 0` (either operand order) as the last two instructions of a block, so its `br` lowers to
/// direct jumps (`xa-be-x64-lower-fused-wr-br`). Returns `(list vw-p eq-p obj-op)` or nil.
pub fn xa_be_x64_wr_test_info(prev_ins: Val, last_ins: Val, use_cnt_m: Val) -> Val {
    let lop0 = xa_air_inst_op(last_ins);
    let lop = (if stringp(lop0) { lop0 } else { lop0.to_string() });
    let pop0 = xa_air_inst_op(prev_ins);
    let pop = (if stringp(pop0) { pop0 } else { pop0.to_string() });
    if (!(((lop == "l.eq") || (lop == "l.ne")) && (pop == "call.rt"))) {
        None
    } else {
        let largs = xa_air_inst_args(last_ins);
        let la0 = nth(0, largs);
        let la1 = nth(1, largs);
        let wname = (if (al_eq(xa_air_v_op_tag(la0), sym("var")) &&
            al_eq(xa_air_v_op_tag(la1), sym("imm-i")) &&
            (xa_air_v_op_arg1(la1) == 0)) { xa_air_v_op_arg1(la0) } else { (if (al_eq(xa_air_v_op_tag(la1), sym("var")) &&
            al_eq(xa_air_v_op_tag(la0), sym("imm-i")) &&
            (xa_air_v_op_arg1(la0) == 0)) { xa_air_v_op_arg1(la1) } else { None }) });
        let pargs = xa_air_inst_args(prev_ins);
        let pdsts = xa_air_inst_dsts(prev_ins);
        let rtn = xa_air_v_callee_name(pargs);
        if ((!wname.is_none()) &&
            (xa_list_len(largs) == 2) &&
            ((rtn == "rt_w1d_vec_writable") || (rtn == "rt_w1d_in_nursery")) &&
            (xa_list_len(pargs) == 2) &&
            pairp(pdsts) &&
            tail(pdsts).is_none() &&
            (xa_air_v_dst_name(head(pdsts)) == wname) &&
            (xa_be_x64_use_cnt(use_cnt_m, wname) == 1)) {
            vec![(rtn == "rt_w1d_vec_writable"), (lop == "l.eq"), nth(1, pargs)]
        } else {
            None
        }
    }
}

/// Lower a fused TC-window probe + `l.eq`/`l.ne 0` + `br` (fusible kind 3) as direct jumps: the probe's miss edge
/// (an out-of-line copy stub when the edge carries block arguments) and its writable edge (copies inline after the hot
/// nursery window), so neither the probe's 0/1 result nor the b1 compare is materialized.
pub fn xa_be_x64_lower_fused_wr_br(bid: Val, prev_ins: Val, last_ins: Val, term: Val, next_bid: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let targs = xa_air_term_args(term);
    let cname = xa_air_v_op_arg1(head(targs));
    let tbref0 = xa_be_x64_bref_subst(cname, 1, nth(1, targs));
    let fbref0 = xa_be_x64_bref_subst(cname, 0, nth(2, targs));
    let info = xa_be_x64_wr_test_info(prev_ins, last_ins, al_at(ctx, 8));
    let eq_p = nth(1, info);
    let bjoin_m = al_at(ctx, 9);
    let wbref1 = (if al_truthy(&(eq_p)) { fbref0 } else { tbref0 });
    let nbref1 = (if al_truthy(&(eq_p)) { tbref0 } else { fbref0 });
    let wbref = (if bjoin_m.is_none() { wbref1 } else { xa_be_x64_resolve_bref(wbref1, bjoin_m, 6) });
    let nbref = (if bjoin_m.is_none() { nbref1 } else { xa_be_x64_resolve_bref(nbref1, bjoin_m, 6) });
    let wbid = (al_at(ctx, 7)).get(xa_air_v_op_arg1(wbref));
    let nbid = (al_at(ctx, 7)).get(xa_air_v_op_arg1(nbref));
    let wlbl = xa_be_x64_block_label(al_at(ctx, 6), wbid);
    let nlbl = xa_be_x64_block_label(al_at(ctx, 6), nbid);
    let wmovs = xa_be_x64_bref_edge_movs(wbref, air_fn, ctx);
    let nmovs = xa_be_x64_bref_edge_movs(nbref, air_fn, ctx);
    let wec_p = al_or(
        xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(wbref)),
        || (pairp(wmovs) || pairp(xa_be_x64_backedge_scrub_locs(wbref, air_fn, ctx)))
    );
    let nec_p = al_or(
        xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(nbref)),
        || (pairp(nmovs) || pairp(xa_be_x64_backedge_scrub_locs(nbref, air_fn, ctx)))
    );
    let nr = (if al_truthy(&(nec_p)) { xa_be_x64_new_lbl(".Lvwn_", st) } else { cons(nlbl, st) });
    let st1 = if al_truthy(&(nec_p)) {
        xa_be_x64_emit_cold_edge_stub(head(nr), nmovs, nbref, nlbl, air_fn, ctx, tail(nr))
    } else {
        tail(nr)
    };
    let wr = (if al_truthy(&(wec_p)) { xa_be_x64_new_lbl(".Lvww_", st1) } else { cons(wlbl, st1) });
    let w_next_p = ((!next_bid.is_none()) && (wbid == next_bid));
    let st2 = xa_be_x64_emit_wr_probe_br(
        nth(0, info),
        nth(2, info),
        head(wr),
        head(nr),
        (if al_truthy(&(wec_p)) { wec_p } else { w_next_p }),
        al_at(ctx, 2),
        al_at(ctx, 3),
        al_at(ctx, 4),
        al_at(ctx, 1),
        tail(wr)
    );
    if al_truthy(&(wec_p)) {
        let st3 = {
            let __th_1 = st2;
            let __th_2 = xa_be_x64_emit(vec![0, head(wr)], __th_1);
            xa_be_x64_emit_edge_copies_movs(wmovs, wbref, air_fn, ctx, __th_2)
        };
        if al_truthy(&(w_next_p)) {
            st3
        } else {
            xa_be_x64_emit(vec![7, wlbl], st3)
        }
    } else {
        st2
    }
}

/// Lower a fused compare/fcmp/ovf + `br` pair directly from RFLAGS without materializing a b1 boolean.
pub fn xa_be_x64_lower_fused_br(bid: Val, last_ins: Val, term: Val, next_bid: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let lop0 = xa_air_inst_op(last_ins);
    let lop = (if stringp(lop0) { lop0 } else { lop0.to_string() });
    let largs = xa_air_inst_args(last_ins);
    let ldsts = xa_air_inst_dsts(last_ins);
    let targs = xa_air_term_args(term);
    let cname = xa_air_v_op_arg1(head(targs));
    let tbref = xa_be_x64_bref_subst(cname, 1, nth(1, targs));
    let fbref = xa_be_x64_bref_subst(cname, 0, nth(2, targs));
    let data_map = al_at(ctx, 1);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let fr = al_at(ctx, 4);
    let valtbl = xa_air_fn_valtbl(air_fn);
    if al_truthy(&(xa_be_x64_cmp_op_p(lop))) {
        let cc0 = xa_be_x64_cmp_op_cc(lop);
        let cres = xa_be_x64_emit_cmp_flags_cc(
            cc0,
            None,
            nth(0, largs),
            nth(1, largs),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        );
        xa_be_x64_emit_cc_br(head(cres), bid, tbref, fbref, next_bid, air_fn, ctx, tail(cres))
    } else if (lop == "l.fcmp") {
        let fres = xa_be_x64_emit_fcmp_flags(largs, valtbl, loc_map, vmap, fr, data_map, st);
        let pred = head(fres);
        let st1 = tail(fres);
        if ((pred == "oeq") ||
            (pred == "eq") ||
            (pred == "une") ||
            (pred == "ne") ||
            (pred == "ord") ||
            (pred == "uno")) {
            xa_be_x64_emit_fcmp2_br(pred, bid, tbref, fbref, next_bid, air_fn, ctx, st1)
        } else if (pred == "ueq") {
            xa_be_x64_emit_cc_br("e", bid, tbref, fbref, next_bid, air_fn, ctx, st1)
        } else if (pred == "one") {
            xa_be_x64_emit_cc_br("ne", bid, tbref, fbref, next_bid, air_fn, ctx, st1)
        } else if ((pred == "ult") || (pred == "ugt")) {
            xa_be_x64_emit_cc_br("b", bid, tbref, fbref, next_bid, air_fn, ctx, st1)
        } else if ((pred == "ule") || (pred == "uge")) {
            xa_be_x64_emit_cc_br("be", bid, tbref, fbref, next_bid, air_fn, ctx, st1)
        } else if ((pred == "ole") || (pred == "le") || (pred == "oge") || (pred == "ge")) {
            xa_be_x64_emit_cc_br("ae", bid, tbref, fbref, next_bid, air_fn, ctx, st1)
        } else {
            xa_be_x64_emit_cc_br("a", bid, tbref, fbref, next_bid, air_fn, ctx, st1)
        }
    } else if (lop == "l.cas") {
        let has_ty = (pairp(largs) && al_eq(xa_air_v_op_tag(head(largs)), sym("imm-type")));
        let rem = (if al_truthy(&(has_ty)) { tail(largs) } else { largs });
        let d0_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(head(ldsts)), loc_map, vmap, fr);
        let st1 = xa_be_x64_emit_cas64_core(
            d0_xloc,
            nth(0, rem),
            nth(1, rem),
            nth(2, rem),
            nth(3, rem),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        );
        xa_be_x64_emit_cc_br("e", bid, tbref, fbref, next_bid, air_fn, ctx, st1)
    } else {
        let d0_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(head(ldsts)), loc_map, vmap, fr);
        let rr_op = (if ((lop == "l.add.ovf") || (lop == "l.add.c")) { 23 } else { (if ((lop == "l.sub.ovf") || (lop == "l.sub.c")) { 24 } else { 37 }) });
        let cc = (if ((lop == "l.add.c") || (lop == "l.sub.c")) { "b" } else { "o" });
        let st1 = xa_be_x64_emit_alu_ovf_core(
            rr_op,
            cc,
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
        xa_be_x64_emit_cc_br(cc, bid, tbref, fbref, next_bid, air_fn, ctx, st1)
    }
}

/// Return true if any block in `blks` carries the `"handler"` attribute (local `xa-try` catch landing pad).
pub fn xa_be_x64_fn_has_handler_p(blks: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(blks, i)), "handler"))) {
        true
    } else {
        xa_be_x64_fn_has_handler_p(blks, al_wrap((i + 1)), n)
    }
}

/// Nil-fill counted GC spill slots `s .. lim - 1` inside a cold noreturn `(trap user ...)` block after staging
/// its `argv` so `xa-gcd-run` kills those slots locally instead of nil-filling them in the hot function prologue.
pub fn xa_be_x64_emit_nil_gc_range(s: Val, lim: Val, st: Val) -> Val {
    if (s >= lim) {
        st
    } else {
        xa_be_x64_emit_nil_gc_range(al_wrap((s + 1)), lim, xa_be_x64_emit(vec![142, 5, xa_be_x64_gc_slot_off(s), 7], st))
    }
}

/// Emit an x86-64 inline trap call, establishing an rbp frame first when frameless so backtraces include the leaf.
pub fn xa_be_x64_emit_trap_call(lbl: Val, fr: Val, st: Val) -> Val {
    let st1 = if al_truthy(&(xa_be_x64_fr_frameless_p(fr))) {
        xa_be_x64_emit_seq(vec![vec![18, 5], vec![1, 5, 4]], st)
    } else {
        st
    };
    xa_be_x64_emit_seq(vec![vec![9, lbl], vec![75]], st1)
}

/// Emit a cold-path x86-64 trap call with a minimal rbp frame when frameless so backtraces preserve the trapping leaf.
pub fn xa_be_x64_emit_trap_call_cold(lbl: Val, fr: Val, st: Val) -> Val {
    let st1 = if al_truthy(&(xa_be_x64_fr_frameless_p(fr))) {
        xa_be_x64_emit_cold(vec![1, 5, 4], xa_be_x64_emit_cold(vec![18, 5], st))
    } else {
        st
    };
    xa_be_x64_emit_cold(vec![75], xa_be_x64_emit_cold(vec![9, lbl], st1))
}

/// Map an AIR trap kind (type, bounds, div0, arity, overflow, cap, stack, fuel, oom, etc.) to its runtime trap symbol.
pub fn xa_be_x64_trap_label(kind: Val) -> Val {
    match kind {
        "type" => {
            "rt_err_type"
        }
        "pair" => {
            "rt_err_pair"
        }
        "int" => {
            "rt_err_not_num"
        }
        "i64" => {
            "rt_err_i64_val"
        }
        "bounds" => {
            "rt_prim_oob"
        }
        "div0" => {
            "rt_div_zero"
        }
        "arity" => {
            "rt_err_arity"
        }
        "overflow" => {
            "rt_err_i64raw_ovf"
        }
        "cap" => {
            "rt_sb_cap_err"
        }
        "stack" => {
            "rt_sb_stack_err"
        }
        "fuel" => {
            "rt_sandbox_fuel_err"
        }
        "oom" => {
            "rt_gc_oom"
        }
        _ => {
            "rt_err_type"
        }
    }
}

/// Lower all AIR block terminators (jump, br, switch, ret, tailcall/*, h.catch-ret with arena unwind, trap, unreachable).
pub fn xa_be_x64_lower_term(bid: Val, term: Val, next_bid: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    if term.is_none() {
        st
    } else {
        let op0 = xa_air_term_op(term);
        let opstr = (if stringp(op0) { op0 } else { op0.to_string() });
        let args = xa_air_term_args(term);
        let fn_lbl_map = al_at(ctx, 0);
        let data_map = al_at(ctx, 1);
        let loc_map = al_at(ctx, 2);
        let vmap = al_at(ctx, 3);
        let fr = al_at(ctx, 4);
        let ra_res = al_at(ctx, 5);
        let blk_lbl_map = al_at(ctx, 6);
        let bmap = al_at(ctx, 7);
        let valtbl = xa_air_fn_valtbl(air_fn);
        let pcs = xa_air_ra_res_parcopies(ra_res);
        if (opstr == "jump") {
            xa_be_x64_emit_jump_to_bref(bid, head(args), next_bid, air_fn, ctx, st)
        } else if (opstr == "br") {
            let op_c = nth(0, args);
            let tbref = nth(1, args);
            let fbref = nth(2, args);
            let cg = if al_eq(xa_air_v_op_tag(op_c), sym("var")) {
                xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_c), loc_map, vmap, fr))
            } else {
                -1
            };
            let st_tst = if (cg >= 0) {
                xa_be_x64_emit(vec![28, cg, cg], st)
            } else {
                {
                    let __th_1 = st;
                    let __th_2 = xa_be_x64_load_op_gpr(op_c, 11, loc_map, vmap, fr, None, data_map, __th_1);
                    xa_be_x64_emit(vec![28, 11, 11], __th_2)
                }
            };
            xa_be_x64_emit_cc_br("ne", bid, tbref, fbref, next_bid, air_fn, ctx, st_tst)
        } else if (opstr == "switch") {
            let jinfo = xa_be_x64_switch_jtbl_info_fn(air_fn, args, valtbl);
            if (!jinfo.is_none()) {
                xa_be_x64_emit_switch_jtbl(bid, jinfo, next_bid, air_fn, ctx, st)
            } else {
                let op_scrut = head(args);
                let sty = xa_air_v_op_type(op_scrut, valtbl);
                let scrut_val_p = xa_air_v_type_is_p(sty, "val");
                let rev_rest = reverse(tail(args));
                let def_bref = head(rev_rest);
                let arms = reverse(tail(rev_rest));
                xa_be_x64_emit_switch_arms(bid, op_scrut, scrut_val_p, arms, def_bref, next_bid, air_fn, ctx, st)
            }
        } else if (opstr == "ret") {
            xa_be_x64_emit_ret(args, air_fn, ctx, st)
        } else if ((opstr == "tailcall") || (opstr == "tailcall.u")) {
            let cname = xa_air_v_callee_name(args);
            let flbl = xa_be_x64_fn_lbl(cname, fn_lbl_map);
            let tg = xa_be_x64_retguard_code(xa_air_term_attrs(term));
            let td = (if (ctx.len() > 13) { ctx[13] } else { None });
            let st0 = if (!xa_air_int_abi_attr(term).is_none()) {
                xa_be_x64_emit_abi_args_setup(
                    term,
                    tail(args),
                    None,
                    valtbl,
                    loc_map,
                    vmap,
                    fr,
                    data_map,
                    td,
                    true,
                    st
                )
            } else {
                xa_be_x64_emit_fixed_args_setup(tail(args), None, valtbl, loc_map, vmap, fr, data_map, st)
            };
            let st1 = {
                let __th_1 = st0;
                let __th_2 = xa_be_x64_emit_prof_exit(fr, __th_1);
                xa_be_x64_emit_epilogue(fr, __th_2)
            };
            if tg.is_none() {
                xa_be_x64_emit(vec![7, flbl], st1)
            } else {
                let __th_1 = st1;
                let __th_2 = xa_be_x64_emit(vec![15, 11, flbl], __th_1);
                let __th_3 = xa_be_x64_emit(vec![4, 0, tg], __th_2);
                xa_be_x64_emit(vec![7, "rt_tail_guard"], __th_3)
            }
        } else if (opstr == "tailcall.clo") {
            xa_be_x64_emit_tailcall_clo(args, xa_air_term_attrs(term), air_fn, ctx, st)
        } else if (opstr == "tailcall.rt") {
            xa_be_x64_lower_term_tailcall_rt(args, term, valtbl, loc_map, vmap, fr, data_map, st)
        } else if (opstr == "h.catch-ret") {
            xa_be_x64_lower_term_catch_ret(args, loc_map, vmap, fr, data_map, st)
        } else if (opstr == "trap") {
            xa_be_x64_lower_term_trap(args, air_fn, loc_map, vmap, fr, data_map, st)
        } else if (opstr == "unreachable") {
            xa_be_x64_emit_trap_call("rt_err_type", fr, st)
        } else {
            panic!("{}", concat("Unknown AIR terminator: ", opstr));
        }
    }
}

/// Lower a `tailcall.rt` terminator (variadic RT ABI via (argc, argv_ptr) or SysV fixed-arg ABI).
pub fn xa_be_x64_lower_term_tailcall_rt(args: Val, term: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let rt_name = xa_air_v_callee_name(args);
    let cargs = tail(args);
    let var_p = xa_be_x64_rt_variadic_p(rt_name);
    let tg = xa_be_x64_retguard_code(xa_air_term_attrs(term));
    if al_truthy(&(var_p)) {
        let argc = xa_list_len(cargs);
        let st1 = {
            let __th_1 = st;
            let __th_2 = xa_be_x64_stage_argv_loop(cargs, 0, argc, fr, loc_map, vmap, data_map, __th_1);
            let __th_3 = xa_be_x64_emit(vec![4, 7, argc], __th_2);
            let __th_4 = xa_be_x64_emit(
                (if (argc == 0) { vec![4, 6, 0] } else { vec![14, 6, 5, xa_be_x64_stage_argv_off(fr, argc)] }),
                __th_3
            );
            let __th_5 = xa_be_x64_emit(vec![150, 224, 0], __th_4);
            let __th_6 = xa_be_x64_emit(vec![9, rt_name], __th_5);
            xa_be_x64_scrub_stage_slots(argc, fr, __th_6)
        };
        if tg.is_none() {
            xa_be_x64_emit_mv_fwd_epilogue(fr, st1)
        } else {
            let __th_1 = st1;
            let __th_2 = xa_be_x64_emit(vec![4, 11, tg], __th_1);
            let __th_3 = xa_be_x64_emit(vec![9, "rt_tail_guard_chk"], __th_2);
            let __th_4 = xa_be_x64_emit_prof_exit(fr, __th_3);
            let __th_5 = xa_be_x64_emit_epilogue(fr, __th_4);
            xa_be_x64_emit(vec![21], __th_5)
        }
    } else {
        let st1 = {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit_fixed_args_setup(cargs, None, valtbl, loc_map, vmap, fr, data_map, __th_1);
            let __th_3 = xa_be_x64_emit_prof_exit(fr, __th_2);
            xa_be_x64_emit_epilogue(fr, __th_3)
        };
        if tg.is_none() {
            xa_be_x64_emit(vec![7, rt_name], st1)
        } else {
            let __th_1 = st1;
            let __th_2 = xa_be_x64_emit(vec![15, 11, rt_name], __th_1);
            let __th_3 = xa_be_x64_emit(vec![4, 0, tg], __th_2);
            xa_be_x64_emit(vec![7, "rt_tail_guard"], __th_3)
        }
    }
}

/// Emit a list of x86-64 IR instructions sequentially into codegen state `st`.
// local
fn xa_be_x64_emit_seq(xs: Val, st: Val) -> Val {
    if xs.is_none() {
        st
    } else {
        xa_be_x64_emit_seq(tail(xs), xa_be_x64_emit(head(xs), st))
    }
}

/// Lower an `h.catch-ret` terminator unwinding active arenas and returning 0/1/N values to the handler.
pub fn xa_be_x64_lower_term_catch_ret(args: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let m = xa_list_len(args);
    if (m == 0) {
        xa_be_x64_emit_seq(vec![vec![150, 224, 0], vec![4, 7, 7], vec![7, "rt_unwind_return"]], st)
    } else if (m == 1) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![150, 224, 0], __th_1);
        let __th_3 = xa_be_x64_load_op_gpr(head(args), 7, loc_map, vmap, fr, true, data_map, __th_2);
        xa_be_x64_emit(vec![7, "rt_unwind_return"], __th_3)
    } else {
        let lnoa_r = xa_be_x64_new_lbl(".Lcrna_", st);
        let lnoa = head(lnoa_r);
        let st1 = xa_be_x64_store_mv_extra(args, 0, true, loc_map, vmap, fr, data_map, tail(lnoa_r));
        let mv_pairs = xa_be_x64_mv_reg_pairs_typed(args, vec!["rdi", "rdx", "rcx", "r8"], true, loc_map, vmap, None, None);
        let movs = (if head(mv_pairs).is_none() { None } else { xa_air_ra_resolve_parcopy(head(mv_pairs), "r11") });
        let __th_1 = if (pairp(movs) && al_eq(head(movs), sym("err"))) {
            panic!("{}", concat("catch-ret parcopy err: ", nth(1, movs)))
        } else {
            xa_be_x64_emit_parcopy_movs(movs, fr, st1)
        };
        let __th_2 = xa_be_x64_load_imm_typed_args(tail(mv_pairs), loc_map, vmap, fr, data_map, __th_1);
        xa_be_x64_emit_seq(vec![
            vec![70, 9, 208],
            vec![10, 9, 0],
            vec![5, "e", "rt_unwind_return"],
            vec![70, 0, 65496],
            vec![10, 0, 0],
            vec![5, "e", lnoa],
            vec![18, 7],
            vec![18, 2],
            vec![18, 1],
            vec![18, 8],
            vec![18, 9],
            vec![1, 10, 4],
            vec![31, 4, -16],
            vec![18, 10],
            vec![12, 4, 8],
            vec![2, 7, 9, 8],
            vec![1, 6, 9],
            vec![9, "rt_arena_unwind_to"],
            vec![11, 4, 8],
            vec![19, 10],
            vec![1, 4, 10],
            vec![19, 9],
            vec![19, 8],
            vec![19, 1],
            vec![19, 2],
            vec![19, 7],
            vec![0, lnoa],
            vec![4, 11, m],
            vec![71, 216, 11],
            vec![2, 10, 9, 16],
            vec![71, 224, 10],
            vec![2, 10, 9, 0],
            vec![71, 208, 10],
            vec![2, 5, 9, 8],
            vec![2, 4, 9, 16],
            vec![2, 11, 9, 24],
            vec![1, 0, 7],
            vec![60, 11]
        ], __th_2)
    }
}

/// Lower a `trap` terminator (user `error` w/ argv, typed `i64`-guard trap w/ bad value, or unary rt_err_* trap).
pub fn xa_be_x64_lower_term_trap(args: Val, air_fn: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let kind = xa_air_v_op_arg1(head(args)).to_string();
    if (kind == "leaf_bail") {
        xa_be_x64_leaf_bail_lower(data_map, st)
    } else if (kind == "user") {
        let targs = tail(args);
        let argc = xa_list_len(targs);
        let st1 = xa_be_x64_stage_argv_loop(targs, 0, argc, fr, loc_map, vmap, data_map, st);
        let st2 = if ((argc > 0) &&
                al_truthy(&(xa_be_x64_fr_counted_p(fr))) &&
                al_truthy(&(xa_cmod_o2_p(nth(2, st1)))) &&
                (xa_be_x64_fr_n_tot(fr) <= 50) &&
                al_truthy(&({
                    let fblks = xa_air_fn_blocks(air_fn);
                    (!(al_truthy(&(xa_be_x64_fn_has_handler_p(fblks, 0, xa_air_v_nblks(fblks))))))
                }))) {
            xa_be_x64_emit_nil_gc_range(xa_list_len(xa_be_x64_fr_saved_roots(fr)), xa_be_x64_fr_stage_start(fr), st1)
        } else {
            st1
        };
        let __th_1 = st2;
        let __th_2 = xa_be_x64_emit(vec![4, 7, argc], __th_1);
        let __th_3 = xa_be_x64_emit(
            (if (argc == 0) { vec![4, 6, 0] } else { vec![14, 6, 5, xa_be_x64_stage_argv_off(fr, argc)] }),
            __th_2
        );
        xa_be_x64_emit_trap_call("rt_b_error", fr, __th_3)
    } else if ((kind == "i64") && pairp(tail(args))) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(nth(1, args), 7, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_x64_emit(vec![1, 6, 7], __th_2);
        xa_be_x64_emit_trap_call(xa_be_x64_trap_label(kind), fr, __th_3)
    } else {
        xa_be_x64_emit_trap_call(xa_be_x64_trap_label(kind), fr, st)
    }
}

/// Gather RA locations, resolved x64 operands, and liveness flags for a catch handler block's parameters.
pub fn xa_be_x64_collect_handler_params(params: Val, loc_map: Val, vmap: Val, fr: Val, ra_acc: Val, xl_acc: Val, live_acc: Val) -> Val {
    if params.is_none() {
        vec![reverse(ra_acc), reverse(xl_acc), reverse(live_acc)]
    } else {
        let pname = xa_air_v_param_name(head(params));
        let vid = xa_air_ra_vmap_get(vmap, pname);
        let live_p = xa_be_x64_live_vid_p(xa_be_x64_fr_live_m(fr), vid);
        let raloc = loc_map.get(vid);
        let xloc = xa_be_x64_resolve_loc(raloc, fr);
        xa_be_x64_collect_handler_params(tail(params), loc_map, vmap, fr, cons(raloc, ra_acc), cons(xloc, xl_acc), cons(live_p, live_acc))
    }
}

/// Emit catch-handler landing-pad prologue: restore callee-saved roots, scrub non-payload caller-saved regs
/// (TC catch pointers and dead thrower regs), and receive caught payloads while clearing the MV marker.
pub fn xa_be_x64_emit_handler_entry(blk: Val, ctx: Val, st: Val) -> Val {
    let fr = al_at(ctx, 4);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let params = xa_air_blk_params(blk);
    let np = xa_list_len(params);
    let st0 = xa_be_x64_restore_roots_counted(xa_be_x64_fr_saved_roots(fr), 0, st);
    let st1 = xa_be_x64_emit_seq(vec![vec![163, 6, 6], vec![163, 7, 7], vec![163, 9, 9], vec![163, 10, 10]], st0);
    if (np == 0) {
        xa_be_x64_emit_seq(vec![vec![163, 1, 1], vec![163, 2, 2], vec![163, 8, 8], vec![150, 224, 0]], st1)
    } else if (np == 1) {
        let p0 = head(params);
        let pname = xa_air_v_param_name(p0);
        let live0 = xa_be_x64_vname_live_p(pname, vmap, xa_be_x64_fr_live_m(fr));
        let st1b = xa_be_x64_emit_seq(vec![vec![163, 1, 1], vec![163, 2, 2], vec![163, 8, 8]], st1);
        let st2 = if al_truthy(&(live0)) {
            xa_be_x64_store_gpr(xa_be_x64_vreg_loc(pname, loc_map, vmap, fr), 0, st1b)
        } else {
            st1b
        };
        xa_be_x64_emit(vec![150, 224, 0], st2)
    } else {
        let hp = xa_be_x64_collect_handler_params(params, loc_map, vmap, fr, None, None, None);
        let st2 = xa_be_x64_emit_mv_gpr_recv_core(nth(0, hp), nth(1, hp), nth(2, hp), fr, None, st1);
        xa_be_x64_scrub_unused_mv_regs(nth(1, hp), nth(2, hp), 0, st2)
    }
}

/// Classify a narrow l.load*/l.loadx plus the single-use l.zext/l.sext of its result as one fused load: 'zext (emit
/// the zero-extending load) or 'sext (the plain movsx/movsxd load already sign-extends to 64 bits), else nil.
pub fn xa_be_x64_fusible_load_ext_kind(ins0: Val, ins1: Val, use_cnt_m: Val) -> Val {
    let op1_raw = xa_air_inst_op(ins1);
    let op1 = (if stringp(op1_raw) { op1_raw } else { op1_raw.to_string() });
    let ek = (if (op1 == "l.zext") { sym("zext") } else { (if (op1 == "l.sext") { sym("sext") } else { None }) });
    if ek.is_none() {
        None
    } else {
        let op0_raw = xa_air_inst_op(ins0);
        let op0 = (if stringp(op0_raw) { op0_raw } else { op0_raw.to_string() });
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
                if ((xa_be_x64_use_cnt(use_cnt_m, vname) == 1) &&
                    al_eq(xa_air_v_op_tag(src1), sym("var")) &&
                    (xa_air_v_op_arg1(src1) == vname) &&
                    al_truthy(&(if al_eq(ek, sym("zext")) {
                        (
                            ((mty0 == "i8") && ((dty0 == "i8") && ((dty1 == "i64") || (dty1 == "i32")))) ||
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

/// Fuse a single-use integer comparison immediately feeding `l.select` into direct `cmp` + `cmovcc`,
/// avoiding `setcc` + `movzx` + `test` materialization while respecting operand aliasing and flag safety.
pub fn xa_be_x64_try_cmp_select(ins0: Val, ins1: Val, ctx: Val, st: Val) -> Val {
    let op1_raw = xa_air_inst_op(ins1);
    let op1 = (if stringp(op1_raw) { op1_raw } else { op1_raw.to_string() });
    if (!(op1 == "l.select")) {
        None
    } else {
        let op0_raw = xa_air_inst_op(ins0);
        let op0 = (if stringp(op0_raw) { op0_raw } else { op0_raw.to_string() });
        if (!al_truthy(&(xa_be_x64_cmp_op_p(op0)))) {
            None
        } else {
            let d0s = xa_air_inst_dsts(ins0);
            let d1s = xa_air_inst_dsts(ins1);
            let a1s = xa_air_inst_args(ins1);
            if (!(pairp(d0s) &&
                tail(d0s).is_none() &&
                pairp(d1s) &&
                tail(d1s).is_none() &&
                pairp(a1s) &&
                al_eq(xa_air_v_op_tag(head(a1s)), sym("var")))) {
                None
            } else {
                let cname = xa_air_v_dst_name(head(d0s));
                if (!((xa_air_v_op_arg1(head(a1s)) == cname) && (xa_be_x64_use_cnt(al_at(ctx, 8), cname) == 1))) {
                    None
                } else {
                    let data_map = al_at(ctx, 1);
                    let loc_map = al_at(ctx, 2);
                    let vmap = al_at(ctx, 3);
                    let fr = al_at(ctx, 4);
                    let dst_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(head(d1s)), loc_map, vmap, fr);
                    let dg = xa_be_x64_op_gpr_id(dst_xloc);
                    let op_t = nth(1, a1s);
                    let op_f = nth(2, a1s);
                    if (!((dg >= 0) &&
                        al_truthy(&(xa_be_x64_sel_arm_ok_p(op_t, loc_map, vmap, fr))) &&
                        al_truthy(&(xa_be_x64_sel_arm_ok_p(op_f, loc_map, vmap, fr))))) {
                        None
                    } else {
                        let a0s = xa_air_inst_args(ins0);
                        let op_a = nth(0, a0s);
                        let op_b = nth(1, a0s);
                        let ag = xa_be_x64_sel_op_gpr(op_a, loc_map, vmap, fr);
                        let bg = xa_be_x64_sel_op_gpr(op_b, loc_map, vmap, fr);
                        let tg = xa_be_x64_sel_op_gpr(op_t, loc_map, vmap, fr);
                        let fg = xa_be_x64_sel_op_gpr(op_f, loc_map, vmap, fr);
                        let safe_t = (if (tg >= 0) { true } else { xa_be_x64_const_flags_safe_p(op_t) });
                        let safe_f = (if (fg >= 0) { true } else { xa_be_x64_const_flags_safe_p(op_f) });
                        let cc0 = xa_be_x64_cmp_op_cc(op0);
                        let dg_free = ((!(dg == ag)) && (!(dg == bg)));
                        if ((dg == tg) && (dg == fg)) {
                            st
                        } else if ((dg == tg) && al_truthy(&(safe_f))) {
                            let cres = xa_be_x64_emit_cmp_flags_cc(cc0, vec![dg], op_a, op_b, loc_map, vmap, fr, data_map, st);
                            let inv = xa_be_x64_invert_cc(head(cres));
                            let s1 = if (fg >= 0) {
                                tail(cres)
                            } else {
                                xa_be_x64_load_const_reg(op_f, 11, None, data_map, tail(cres))
                            };
                            xa_be_x64_emit(vec![76, inv, dg, (if (fg >= 0) { fg } else { 11 })], s1)
                        } else if ((dg == fg) && al_truthy(&(safe_t))) {
                            let cres = xa_be_x64_emit_cmp_flags_cc(cc0, vec![dg], op_a, op_b, loc_map, vmap, fr, data_map, st);
                            let eff = head(cres);
                            let s1 = if (tg >= 0) {
                                tail(cres)
                            } else {
                                xa_be_x64_load_const_reg(op_t, 11, None, data_map, tail(cres))
                            };
                            xa_be_x64_emit(vec![76, eff, dg, (if (tg >= 0) { tg } else { 11 })], s1)
                        } else if (al_truthy(&(dg_free)) && al_truthy(&(safe_t))) {
                            let s0 = xa_be_x64_emit_sel_load_gpr(op_f, dg, fg, data_map, st);
                            let forb = (if (tg >= 0) { vec![dg, tg] } else { vec![dg] });
                            let cres = xa_be_x64_emit_cmp_flags_cc(cc0, forb, op_a, op_b, loc_map, vmap, fr, data_map, s0);
                            let eff = head(cres);
                            let s1 = if (tg >= 0) {
                                tail(cres)
                            } else {
                                xa_be_x64_load_const_reg(op_t, 11, None, data_map, tail(cres))
                            };
                            xa_be_x64_emit(vec![76, eff, dg, (if (tg >= 0) { tg } else { 11 })], s1)
                        } else if (al_truthy(&(dg_free)) && al_truthy(&(safe_f))) {
                            let s0 = xa_be_x64_emit_sel_load_gpr(op_t, dg, tg, data_map, st);
                            let forb = (if (fg >= 0) { vec![dg, fg] } else { vec![dg] });
                            let cres = xa_be_x64_emit_cmp_flags_cc(cc0, forb, op_a, op_b, loc_map, vmap, fr, data_map, s0);
                            let inv = xa_be_x64_invert_cc(head(cres));
                            let s1 = if (fg >= 0) {
                                tail(cres)
                            } else {
                                xa_be_x64_load_const_reg(op_f, 11, None, data_map, tail(cres))
                            };
                            xa_be_x64_emit(vec![76, inv, dg, (if (fg >= 0) { fg } else { 11 })], s1)
                        } else if (al_truthy(&(safe_t)) && al_truthy(&(safe_f))) {
                            let cres = xa_be_x64_emit_cmp_flags_cc(cc0, None, op_a, op_b, loc_map, vmap, fr, data_map, st);
                            let eff = head(cres);
                            let s1 = xa_be_x64_emit_sel_load_gpr(op_f, dg, fg, data_map, tail(cres));
                            let s2 = (if (tg >= 0) { s1 } else { xa_be_x64_load_const_reg(op_t, 11, None, data_map, s1) });
                            xa_be_x64_emit(vec![76, eff, dg, (if (tg >= 0) { tg } else { 11 })], s2)
                        } else {
                            None
                        }
                    }
                }
            }
        }
    }
}

/// Fuse `(l.shl idx k)` (k in 1..3) + `(l.add|l.ptr.add base s)` [+ `(l.load|l.store p disp)` [+ `l.zext`]]
/// into a single SIB `lea-sib` or indexed SIB load/store, and `(l.add|l.ptr.add base idx)` + i8 load/store into SIB.
/// Returns `(cons consumed-count new-st)` on match, else nil.
// local
fn xa_be_x64_try_shl_add_mem(insts: Val, i: Val, n: Val, air_fn: Val, ctx: Val, st: Val, ins0: Val, shl_p: Val) -> Val {
    let d0s = xa_air_inst_dsts(ins0);
    let use_cnt_m = al_at(ctx, 8);
    let data_map = al_at(ctx, 1);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let fr = al_at(ctx, 4);
    if (al_truthy(&(shl_p)) &&
        pairp(d0s) &&
        tail(d0s).is_none() &&
        al_truthy(&(xa_be_x64_w64_p(xa_air_v_dst_type(head(d0s)).to_string())))) {
        let sname = xa_air_v_dst_name(head(d0s));
        let a0s = xa_air_inst_args(ins0);
        let op_idx = nth(0, a0s);
        let op_k = nth(1, a0s);
        let k = (if al_eq(xa_air_v_op_tag(op_k), sym("imm-i")) { xa_air_v_op_arg1(op_k) } else { -1 });
        let ig = xa_be_x64_sel_op_gpr(op_idx, loc_map, vmap, fr);
        if (!(numberp(k) &&
            (k >= 1) &&
            (k <= 3) &&
            (ig >= 0) &&
            (!((ig & 7) == 4)) &&
            (xa_be_x64_use_cnt(use_cnt_m, sname) == 1))) {
            None
        } else {
            let ins1 = xa_air_v_inst_at(insts, al_wrap((i + 1)));
            let op1_raw = xa_air_inst_op(ins1);
            let op1 = (if stringp(op1_raw) { op1_raw } else { op1_raw.to_string() });
            let d1s = xa_air_inst_dsts(ins1);
            if (!(((op1 == "l.add") || (op1 == "l.ptr.add")) &&
                pairp(d1s) &&
                tail(d1s).is_none() &&
                al_truthy(&(xa_be_x64_w64_p(xa_air_v_dst_type(head(d1s)).to_string()))))) {
                None
            } else {
                let a1s = xa_air_inst_args(ins1);
                let x0 = nth(0, a1s);
                let x1 = nth(1, a1s);
                let op_base = (if (al_eq(xa_air_v_op_tag(x1), sym("var")) && (xa_air_v_op_arg1(x1) == sname)) { x0 } else { (if (al_eq(xa_air_v_op_tag(x0), sym("var")) && (xa_air_v_op_arg1(x0) == sname)) { x1 } else { None }) });
                let bg = (if op_base.is_none() { -1 } else { xa_be_x64_sel_op_gpr(op_base, loc_map, vmap, fr) });
                let pname = xa_air_v_dst_name(head(d1s));
                if (bg < 0) {
                    None
                } else {
                    let mem3 = if ((al_wrap((i + 2)) < n) &&
                            (xa_be_x64_use_cnt(use_cnt_m, pname) == 1) &&
                            al_truthy(&(xa_be_x64_sib_regs_ok_p(bg, ig))) &&
                            ((k == 3) || (k == 2))) {
                        xa_be_x64_try_sib_mem_tail(insts, al_wrap((i + 2)), n, pname, bg, ig, k, air_fn, ctx, st)
                    } else {
                        None
                    };
                    if (!mem3.is_none()) {
                        cons(al_wrap((2 + head(mem3))), tail(mem3))
                    } else {
                        let p_xloc = xa_be_x64_vreg_loc(pname, loc_map, vmap, fr);
                        let dg = xa_be_x64_op_gpr_id(p_xloc);
                        let rd = (if (dg >= 0) { dg } else { 11 });
                        cons(
                            2,
                            {
                                let __th_1 = st;
                                let __th_2 = xa_be_x64_emit(vec![148, rd, bg, ig, k, 0], __th_1);
                                xa_be_x64_store_gpr(p_xloc, rd, __th_2)
                            }
                        )
                    }
                }
            }
        }
    } else if ((!al_truthy(&(shl_p))) &&
        pairp(d0s) &&
        tail(d0s).is_none() &&
        al_truthy(&(xa_be_x64_w64_p(xa_air_v_dst_type(head(d0s)).to_string())))) {
        let pname = xa_air_v_dst_name(head(d0s));
        let a0s = xa_air_inst_args(ins0);
        let g0 = xa_be_x64_sel_op_gpr(nth(0, a0s), loc_map, vmap, fr);
        let g1 = xa_be_x64_sel_op_gpr(nth(1, a0s), loc_map, vmap, fr);
        if (!((xa_be_x64_use_cnt(use_cnt_m, pname) == 1) &&
            (al_truthy(&(xa_be_x64_sib_regs_ok_p(g0, g1))) || al_truthy(&(xa_be_x64_sib_regs_ok_p(g1, g0)))))) {
            None
        } else {
            let swap_p = (!(al_truthy(&(xa_be_x64_sib_regs_ok_p(g0, g1)))));
            let sb = (if al_truthy(&(swap_p)) { g1 } else { g0 });
            let si = (if al_truthy(&(swap_p)) { g0 } else { g1 });
            let mem2 = xa_be_x64_try_sib_mem_tail(insts, al_wrap((i + 1)), n, pname, sb, si, 0, air_fn, ctx, st);
            if mem2.is_none() {
                None
            } else {
                cons(al_wrap((1 + head(mem2))), tail(mem2))
            }
        }
    } else {
        None
    }
}

/// Match a trailing non-atomic `l.load`/`l.load.imm` (plus optional `l.zext`) or `l.store` consuming pointer `pname`
/// computed as `bg + ig*(1<<k)` (k in {0,2,3}) and emit one direct x86-64 SIB memory op.
pub fn xa_be_x64_try_sib_mem_tail(insts: Val, m_idx: Val, n: Val, pname: Val, bg: Val, ig: Val, k: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let ins = xa_air_v_inst_at(insts, m_idx);
    let op_raw = xa_air_inst_op(ins);
    let op = (if stringp(op_raw) { op_raw } else { op_raw.to_string() });
    let args = xa_air_inst_args(ins);
    let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
    let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
    let op_b = (if pairp(rem) { nth(0, rem) } else { None });
    let op_off = (if (pairp(rem) && pairp(tail(rem))) { nth(1, rem) } else { None });
    let disp = if ((!op_off.is_none()) &&
            al_eq(xa_air_v_op_tag(op_off), sym("imm-i")) &&
            al_truthy(&(xa_be_x64_i32_fits(xa_air_v_op_arg1(op_off))))) {
        xa_air_v_op_arg1(op_off)
    } else {
        None
    };
    let data_map = al_at(ctx, 1);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let fr = al_at(ctx, 4);
    if (!((!op_b.is_none()) &&
        al_eq(xa_air_v_op_tag(op_b), sym("var")) &&
        (xa_air_v_op_arg1(op_b) == pname) &&
        (!disp.is_none()) &&
        (!((bg == 5) && (disp < 0))))) {
        None
    } else if ((op == "l.load") || (op == "l.load.imm")) {
        let dsts = xa_air_inst_dsts(ins);
        let d0 = head(dsts);
        let dty = xa_air_v_dst_type(d0).to_string();
        let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)).to_string() } else { dty });
        if (((k == 3) || (k == 0)) &&
            al_truthy(&(xa_be_x64_w64_p(mty))) &&
            al_truthy(&(xa_be_x64_w64_p(dty)))) {
            let dx = xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr);
            let dg = xa_be_x64_op_gpr_id(dx);
            let rd = (if (dg >= 0) { dg } else { 11 });
            let lop = (if (k == 3) { 44 } else { 187 });
            cons(
                1,
                {
                    let __th_1 = st;
                    let __th_2 = xa_be_x64_emit(
                        (if (disp == 0) { vec![lop, rd, bg, ig] } else { vec![lop, rd, bg, ig, disp] }),
                        __th_1
                    );
                    xa_be_x64_store_gpr(dx, rd, __th_2)
                }
            )
        } else if (((mty == "f64") || (mty == "f32")) &&
            (mty == dty) &&
            (xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr)) >= 0)) {
            cons(
                1,
                xa_be_x64_emit(
                    vec![
                        (if (mty == "f64") { 196 } else { 197 }),
                        xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr)),
                        bg,
                        ig,
                        disp,
                        k
                    ],
                    st
                )
            )
        } else if ((k == 2) && (mty == "i32") && (dty == "i32")) {
            let ek = if (al_wrap((m_idx + 1)) < n) {
                xa_be_x64_fusible_load_ext_kind(ins, xa_air_v_inst_at(insts, al_wrap((m_idx + 1))), al_at(ctx, 8))
            } else {
                None
            };
            let d_ins = (if ek.is_none() { ins } else { xa_air_v_inst_at(insts, al_wrap((m_idx + 1))) });
            let dx = xa_be_x64_vreg_loc(xa_air_v_dst_name(head(xa_air_inst_dsts(d_ins))), loc_map, vmap, fr);
            let dg = xa_be_x64_op_gpr_id(dx);
            let rd = (if (dg >= 0) { dg } else { 11 });
            let opc = (if al_eq(ek, sym("zext")) { 42 } else { 120 });
            cons(
                (if ek.is_none() { 1 } else { 2 }),
                {
                    let __th_1 = st;
                    let __th_2 = xa_be_x64_emit(
                        (if (disp == 0) { vec![opc, rd, bg, ig] } else { vec![opc, rd, bg, ig, disp] }),
                        __th_1
                    );
                    xa_be_x64_store_gpr(dx, rd, __th_2)
                }
            )
        } else if ((k == 0) && (mty == "i8") && (dty == "i8")) {
            let ek = if (al_wrap((m_idx + 1)) < n) {
                xa_be_x64_fusible_load_ext_kind(ins, xa_air_v_inst_at(insts, al_wrap((m_idx + 1))), al_at(ctx, 8))
            } else {
                None
            };
            let d_ins = (if ek.is_none() { ins } else { xa_air_v_inst_at(insts, al_wrap((m_idx + 1))) });
            let dx = xa_be_x64_vreg_loc(xa_air_v_dst_name(head(xa_air_inst_dsts(d_ins))), loc_map, vmap, fr);
            let dg = xa_be_x64_op_gpr_id(dx);
            let rd = (if (dg >= 0) { dg } else { 11 });
            let st1 = xa_be_x64_emit((if (disp == 0) { vec![40, rd, bg, ig] } else { vec![40, rd, bg, ig, disp] }), st);
            cons(
                (if ek.is_none() { 1 } else { 2 }),
                xa_be_x64_store_gpr(
                    dx,
                    rd,
                    (if al_eq(ek, sym("zext")) { st1 } else { xa_be_x64_wrap_reg_width(rd, "i8", true, st1) })
                )
            )
        } else {
            None
        }
    } else if (op == "l.store") {
        let op_val = nth(2, rem);
        let vty = xa_air_v_op_type(op_val, xa_air_fn_valtbl(air_fn));
        let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { (if (!vty.is_none()) { vty } else { "i64" }) }).to_string();
        let sop = (if ((k == 3) && al_truthy(&(xa_be_x64_w64_p(mty)))) { 45 } else { (if ((k == 0) && al_truthy(&(xa_be_x64_w64_p(mty)))) { 188 } else { (if ((k == 2) && (mty == "i32")) { 43 } else { (if ((k == 0) && (mty == "i8")) { 41 } else { 0 }) }) }) });
        if (sop == 0) {
            None
        } else {
            let vg = xa_be_x64_sel_op_gpr(op_val, loc_map, vmap, fr);
            if (vg >= 0) {
                cons(
                    1,
                    xa_be_x64_emit((if (disp == 0) { vec![sop, bg, ig, vg] } else { vec![sop, bg, ig, vg, disp] }), st)
                )
            } else {
                cons(
                    1,
                    {
                        let __th_1 = st;
                        let __th_2 = xa_be_x64_load_op_gpr(op_val, 11, loc_map, vmap, fr, None, data_map, __th_1);
                        xa_be_x64_emit(
                            (if (disp == 0) { vec![sop, bg, ig, 11] } else { vec![sop, bg, ig, 11, disp] }),
                            __th_2
                        )
                    }
                )
            }
        }
    } else {
        None
    }
}

/// Emit one widening 64x64->128-bit `mul` (63) or `imul` (64) using commutativity to avoid copies into rax/r11,
/// storing the low 64 bits (rax) to `d-lo-xloc` when non-nil and the high 64 bits (rdx) to `d-hi-xloc`.
pub fn xa_be_x64_emit_mul_wide(mul_op: Val, op_a: Val, op_b: Val, d_lo_xloc: Val, d_hi_xloc: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let ag = xa_be_x64_sel_op_gpr(op_a, loc_map, vmap, fr);
    let bg = xa_be_x64_sel_op_gpr(op_b, loc_map, vmap, fr);
    let st1 = (if ((ag == 0) && (bg >= 0)) { xa_be_x64_emit(vec![mul_op, bg], st) } else { (if ((bg == 0) && (ag >= 0)) { xa_be_x64_emit(vec![mul_op, ag], st) } else { (if ((bg >= 0) && (!(bg == 0))) { {
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(op_a, 0, loc_map, vmap, fr, None, data_map, __th_1);
        xa_be_x64_emit(vec![mul_op, bg], __th_2)
    } } else { (if ((ag >= 0) && (!(ag == 0))) { {
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(op_b, 0, loc_map, vmap, fr, None, data_map, __th_1);
        xa_be_x64_emit(vec![mul_op, ag], __th_2)
    } } else { {
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(op_b, 11, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_x64_load_op_gpr(op_a, 0, loc_map, vmap, fr, None, data_map, __th_2);
        xa_be_x64_emit(vec![mul_op, 11], __th_3)
    } }) }) }) });
    if d_lo_xloc.is_none() {
        xa_be_x64_store_gpr(d_hi_xloc, 2, st1)
    } else {
        let lg = xa_be_x64_op_gpr_id(d_lo_xloc);
        let hg = xa_be_x64_op_gpr_id(d_hi_xloc);
        if ((lg == 2) && (hg == 0)) {
            let __th_1 = st1;
            let __th_2 = xa_be_x64_emit(vec![1, 11, 0], __th_1);
            let __th_3 = xa_be_x64_emit(vec![1, 0, 2], __th_2);
            xa_be_x64_emit(vec![1, 2, 11], __th_3)
        } else if (lg == 2) {
            let __th_1 = st1;
            let __th_2 = xa_be_x64_store_gpr(d_hi_xloc, 2, __th_1);
            xa_be_x64_store_gpr(d_lo_xloc, 0, __th_2)
        } else {
            let __th_1 = st1;
            let __th_2 = xa_be_x64_store_gpr(d_lo_xloc, 0, __th_1);
            xa_be_x64_store_gpr(d_hi_xloc, 2, __th_2)
        }
    }
}

/// Fuse adjacent `(l.mul a b)` and `(l.umulh|l.mulh a b)` (in either instruction or operand order) into one widening
/// `mul`/`imul` instruction producing both low (rax) and high (rdx) 64-bit products; returns updated state or nil.
pub fn xa_be_x64_try_mul_mulh(ins0: Val, ins1: Val, ctx: Val, st: Val) -> Val {
    let op0_raw = xa_air_inst_op(ins0);
    let op0 = (if stringp(op0_raw) { op0_raw } else { op0_raw.to_string() });
    let op1_raw = xa_air_inst_op(ins1);
    let op1 = (if stringp(op1_raw) { op1_raw } else { op1_raw.to_string() });
    let fwd_p = ((op0 == "l.mul") && ((op1 == "l.umulh") || (op1 == "l.mulh")));
    let rev_p = ((!al_truthy(&(fwd_p))) && ((op1 == "l.mul") && ((op0 == "l.umulh") || (op0 == "l.mulh"))));
    if (!(al_truthy(&(fwd_p)) || al_truthy(&(rev_p)))) {
        None
    } else {
        let d0s = xa_air_inst_dsts(ins0);
        let d1s = xa_air_inst_dsts(ins1);
        if (!(pairp(d0s) &&
            tail(d0s).is_none() &&
            pairp(d1s) &&
            tail(d1s).is_none() &&
            al_truthy(&(xa_be_x64_w64_p(xa_air_v_dst_type(head(d0s)).to_string()))) &&
            al_truthy(&(xa_be_x64_w64_p(xa_air_v_dst_type(head(d1s)).to_string()))))) {
            None
        } else {
            let a0s = xa_air_inst_args(ins0);
            let a1s = xa_air_inst_args(ins1);
            let x0 = nth(0, a0s);
            let y0 = nth(1, a0s);
            let x1 = nth(0, a1s);
            let y1 = nth(1, a1s);
            let same_args = (((x0 == x1) && (y0 == y1)) || ((x0 == y1) && (y0 == x1)));
            if (!al_truthy(&(same_args))) {
                None
            } else {
                let data_map = al_at(ctx, 1);
                let loc_map = al_at(ctx, 2);
                let vmap = al_at(ctx, 3);
                let fr = al_at(ctx, 4);
                let lo_d = (if al_truthy(&(fwd_p)) { head(d0s) } else { head(d1s) });
                let hi_d = (if al_truthy(&(fwd_p)) { head(d1s) } else { head(d0s) });
                let lo_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(lo_d), loc_map, vmap, fr);
                let hi_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(hi_d), loc_map, vmap, fr);
                if (lo_xloc == hi_xloc) {
                    panic!("{}", "xa-be-x64-try-mul-mulh: fused lo/hi share location");
                } else {
                    let mul_op = (if ((if al_truthy(&(fwd_p)) { op1 } else { op0 }) == "l.umulh") { 63 } else { 64 });
                    xa_be_x64_emit_mul_wide(mul_op, x0, y0, lo_xloc, hi_xloc, loc_map, vmap, fr, data_map, st)
                }
            }
        }
    }
}

/// Fuse `(= (t T) (l.trunc (type T) src))` + `(l.store (type T) base off (var t))` (non-volatile only) when `t` has
/// 1 use, `T` is `i8`/`i16`/`i32`, and `src` lives in a GPR (never clobbered by `emit-store` address materialization).
// local
fn xa_be_x64_try_trunc_store(ins: Val, ins1: Val, ctx: Val, st: Val) -> Val {
    let op0 = xa_air_inst_op(ins).to_string();
    let op1 = xa_air_inst_op(ins1).to_string();
    if (!((op0 == "l.trunc") && (op1 == "l.store"))) {
        None
    } else {
        let d0s = xa_air_inst_dsts(ins);
        let a0 = xa_air_inst_args(ins);
        let a1 = xa_air_inst_args(ins1);
        if (!(pairp(d0s) &&
            tail(d0s).is_none() &&
            pairp(a0) &&
            pairp(tail(a0)) &&
            al_eq(xa_air_v_op_tag(head(a0)), sym("imm-type")) &&
            pairp(a1) &&
            pairp(tail(a1)) &&
            pairp(tail(tail(a1))) &&
            pairp(tail(tail(tail(a1)))) &&
            al_eq(xa_air_v_op_tag(head(a1)), sym("imm-type")))) {
            None
        } else {
            let tn = xa_air_v_dst_name(head(d0s));
            let tty = xa_air_v_op_arg1(head(a0)).to_string();
            let src = nth(1, a0);
            let sty = xa_air_v_op_arg1(head(a1)).to_string();
            let base = nth(1, a1);
            let off = nth(2, a1);
            let val = nth(3, a1);
            let uc = xa_be_x64_use_cnt(al_at(ctx, 8), tn);
            let sg = if al_eq(xa_air_v_op_tag(src), sym("var")) {
                xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(src), al_at(ctx, 2), al_at(ctx, 3), al_at(ctx, 4)))
            } else {
                -1
            };
            if ((tty == sty) &&
                ((tty == "i8") || (tty == "i16") || (tty == "i32")) &&
                (sg >= 0) &&
                (!(sg == 11)) &&
                (uc == 1) &&
                al_eq(xa_air_v_op_tag(val), sym("var")) &&
                (xa_air_v_op_arg1(val) == tn) &&
                (!(al_eq(xa_air_v_op_tag(base), sym("var")) && (xa_air_v_op_arg1(base) == tn))) &&
                (!(al_eq(xa_air_v_op_tag(off), sym("var")) && (xa_air_v_op_arg1(off) == tn)))) {
                xa_be_x64_emit_store(
                    vec![head(a1), base, off, src],
                    None,
                    al_at(ctx, 2),
                    al_at(ctx, 3),
                    al_at(ctx, 4),
                    al_at(ctx, 1),
                    st
                )
            } else {
                None
            }
        }
    }
}

/// Sequentially lower a block's non-fused instructions, threading RA instruction positions for arena scrubbing.
/// Fast-paths multi-instruction fusion checks by opcode prefix byte so ordinary instructions pay O(1) dispatch.
pub fn xa_be_x64_lower_blk_insts(insts: Val, i: Val, n: Val, bstart: Val, air_fn: Val, ctx: Val, st0: Val) -> Val {
    if (i >= n) {
        xa_dws_x64_ckpt_end(insts, n, st0)
    } else {
        let st = xa_dws_x64_ckpt_at(insts, i, st0);
        let ins = xa_air_v_inst_at(insts, i);
        let op0_raw = xa_air_inst_op(ins);
        let opstr = (if stringp(op0_raw) { op0_raw } else { op0_raw.to_string() });
        let oplen = opstr.len();
        let c0 = (if (oplen > 0) { al_at(opstr, 0) } else { 0 });
        let c2 = (if (oplen > 2) { al_at(opstr, 2) } else { 0 });
        let rmw = xa_be_x64_rmw_entry(ctx, ins);
        let has_next = (
            (al_wrap((i + 1)) < n) &&
            (!(al_truthy(&(xa_be_x64_rmw_near_p(ctx, insts, al_wrap((i + 1)), al_wrap((i + 4)), n)))))
        );
        let ins1 = (if al_truthy(&(has_next)) { xa_air_v_inst_at(insts, al_wrap((i + 1))) } else { None });
        let vfused = if (al_truthy(&(has_next)) && (c0 == 118)) {
            xa_be_x64_try_vload_widen(ins, ins1, ctx, st)
        } else {
            None
        };
        let rot = if (al_truthy(&(has_next)) && (c0 == 108) && (c2 == 115)) {
            xa_be_x64_try_rotate(insts, i, n, air_fn, ctx, st)
        } else {
            None
        };
        let adc = if (al_truthy(&(has_next)) && (c0 == 108) && (c2 == 97) && (opstr == "l.add.c")) {
            xa_be_x64_try_addc_adc(insts, i, n, ctx, st)
        } else {
            None
        };
        let lek = if (al_truthy(&(has_next)) && (c0 == 108) && (c2 == 108)) {
            xa_be_x64_fusible_load_ext_kind(ins, ins1, al_at(ctx, 8))
        } else {
            None
        };
        let ts_st = if (al_truthy(&(has_next)) && (c0 == 108) && (c2 == 116)) {
            xa_be_x64_try_trunc_store(ins, ins1, ctx, st)
        } else {
            None
        };
        if al_eq(rmw, sym("skip")) {
            xa_be_x64_lower_blk_insts(insts, al_wrap((i + 1)), n, bstart, air_fn, ctx, st)
        } else if (!rmw.is_none()) {
            xa_be_x64_lower_blk_insts(insts, al_wrap((i + 1)), n, bstart, air_fn, ctx, xa_be_x64_emit_rmw(rmw, ctx, st))
        } else if (!rot.is_none()) {
            xa_be_x64_lower_blk_insts(insts, al_wrap((i + 3)), n, bstart, air_fn, ctx, rot)
        } else if (!adc.is_none()) {
            xa_be_x64_lower_blk_insts(insts, al_wrap((i + 4)), n, bstart, air_fn, ctx, adc)
        } else if (!vfused.is_none()) {
            xa_be_x64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, vfused)
        } else if (!ts_st.is_none()) {
            xa_be_x64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, ts_st)
        } else if (!lek.is_none()) {
            let zd0 = head(xa_air_inst_dsts(ins1));
            let zext_p = al_eq(lek, sym("zext"));
            let zd0_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(zd0), al_at(ctx, 2), al_at(ctx, 3), al_at(ctx, 4));
            let dty0 = xa_air_v_dst_type(head(xa_air_inst_dsts(ins)));
            let st1 = if (opstr == "l.loadx") {
                xa_be_x64_emit_loadx_ex(
                    zd0_xloc,
                    xa_air_inst_args(ins),
                    dty0,
                    zext_p,
                    al_at(ctx, 2),
                    al_at(ctx, 3),
                    al_at(ctx, 4),
                    al_at(ctx, 1),
                    st
                )
            } else {
                xa_be_x64_emit_load_ex(
                    zd0_xloc,
                    xa_air_inst_args(ins),
                    dty0,
                    ((opstr == "l.load.acq") || (opstr == "l.load.sc")),
                    zext_p,
                    al_at(ctx, 2),
                    al_at(ctx, 3),
                    al_at(ctx, 4),
                    al_at(ctx, 1),
                    st
                )
            };
            xa_be_x64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, st1)
        } else {
            let mm_st = if ((al_wrap((i + 1)) < n) && (c0 == 108) && ((c2 == 109) || (c2 == 117))) {
                xa_be_x64_try_mul_mulh(ins, xa_air_v_inst_at(insts, al_wrap((i + 1))), ctx, st)
            } else {
                None
            };
            if (!mm_st.is_none()) {
                xa_be_x64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, mm_st)
            } else {
                let cs_st = if (al_truthy(&(has_next)) &&
                        (c0 == 108) &&
                        ((c2 == 101) || (c2 == 110) || (c2 == 108) || (c2 == 103) || (c2 == 117))) {
                    xa_be_x64_try_cmp_select(ins, ins1, ctx, st)
                } else {
                    None
                };
                if (!cs_st.is_none()) {
                    xa_be_x64_lower_blk_insts(insts, al_wrap((i + 2)), n, bstart, air_fn, ctx, cs_st)
                } else {
                    let shl_p = ((c2 == 115) && (opstr == "l.shl"));
                    let sam = if (al_truthy(&(has_next)) &&
                            (c0 == 108) &&
                            (al_truthy(&(shl_p)) ||
                                ((c2 == 97) && (opstr == "l.add")) ||
                                ((c2 == 112) && (opstr == "l.ptr.add")))) {
                        xa_be_x64_try_shl_add_mem(insts, i, n, air_fn, ctx, st, ins, shl_p)
                    } else {
                        None
                    };
                    if (!sam.is_none()) {
                        xa_be_x64_lower_blk_insts(insts, al_wrap((i + head(sam))), n, bstart, air_fn, ctx, tail(sam))
                    } else {
                        let ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))));
                        let st1 = if ((c0 == 108) && (c2 == 102) && ((opstr == "l.fma") || (opstr == "l.fmsub"))) {
                            xa_be_x64_lower_fma_op(ins, opstr, ctx, st)
                        } else {
                            xa_be_x64_lower_inst_op(ins, ipos, air_fn, ctx, st, opstr, c0, c2)
                        };
                        xa_be_x64_lower_blk_insts(insts, al_wrap((i + 1)), n, bstart, air_fn, ctx, st1)
                    }
                }
            }
        }
    }
}

/// Lower the 64-bit rotate idiom at index i (`xa-air-rotl-match`, both shift halves used only by the combine) as
/// one `ror r64, 64-k` in the destination's register (r11 when it is spilled). Returns the new state, or nil. The
/// rotate writes d two instructions early, which is safe: only x and the dead halves end their lives in the window.
pub fn xa_be_x64_try_rotate(insts: Val, i: Val, n: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let m = xa_air_rotl_match(insts, i, n, xa_air_fn_valtbl(air_fn));
    if (m.is_none() ||
        (!(xa_be_x64_use_cnt(al_at(ctx, 8), nth(3, m)) == 1)) ||
        (!(xa_be_x64_use_cnt(al_at(ctx, 8), nth(4, m)) == 1))) {
        None
    } else {
        let d_xloc = xa_be_x64_vreg_loc(nth(2, m), al_at(ctx, 2), al_at(ctx, 3), al_at(ctx, 4));
        let dg = xa_be_x64_op_gpr_id(d_xloc);
        let rd = (if (dg >= 0) { dg } else { 11 });
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(
            vec![sym("var"), head(m)],
            rd,
            al_at(ctx, 2),
            al_at(ctx, 3),
            al_at(ctx, 4),
            None,
            al_at(ctx, 1),
            __th_1
        );
        let __th_3 = xa_be_x64_emit(vec![183, rd, al_wrap((64 - nth(1, m)))], __th_2);
        xa_be_x64_store_gpr(d_xloc, rd, __th_3)
    }
}

/// Fuse `t = v.load (vec f32 4)|(vec i32 4) base off` with a following `v.widen` to 32 bytes of t (t's only use)
/// into one widening load (vcvtps2pd / vpmovsxdq ymm, m128). Returns the new codegen state,
/// or nil when the pair does not match or an operand is not register-resident (both are then lowered separately).
pub fn xa_be_x64_try_vload_widen(ins0: Val, ins1: Val, ctx: Val, st: Val) -> Val {
    if (!((xa_air_inst_op(ins0).to_string() == "v.load") &&
        (xa_air_inst_op(ins1).to_string() == "v.widen"))) {
        None
    } else {
        let d0s = xa_air_inst_dsts(ins0);
        let d1s = xa_air_inst_dsts(ins1);
        let a0 = xa_air_inst_args(ins0);
        let a1 = xa_air_inst_args(ins1);
        let rem0 = (if (pairp(a0) && al_eq(xa_air_v_op_tag(head(a0)), sym("imm-type"))) { tail(a0) } else { a0 });
        let src1 = if (pairp(a1) && al_eq(xa_air_v_op_tag(head(a1)), sym("imm-type"))) {
            nth(1, a1)
        } else {
            head(a1)
        };
        if (!(pairp(d0s) &&
            tail(d0s).is_none() &&
            pairp(d1s) &&
            tail(d1s).is_none() &&
            pairp(src1) &&
            al_eq(xa_air_v_op_tag(src1), sym("var")) &&
            (xa_air_v_op_arg1(src1) == xa_air_v_dst_name(head(d0s))) &&
            (xa_be_x64_use_cnt(al_at(ctx, 8), xa_air_v_dst_name(head(d0s))) == 1) &&
            (xa_be_x64_v_bytes(xa_air_v_dst_type(head(d0s))) == 16) &&
            (xa_be_x64_v_bytes(xa_air_v_dst_type(head(d1s))) == 32))) {
            None
        } else {
            let loc_map = al_at(ctx, 2);
            let vmap = al_at(ctx, 3);
            let fr = al_at(ctx, 4);
            let opc = (if (nth(0, xa_be_x64_vec_info(xa_air_v_dst_type(head(d1s)))) == "f64") { 134 } else { 171 });
            let dx = xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_dst_name(head(d1s)), loc_map, vmap, fr));
            let ad = if (dx < 0) {
                None
            } else {
                xa_be_x64_v_addr(nth(0, rem0), nth(1, rem0), tail(tail(rem0)), loc_map, vmap, fr, st)
            };
            if ad.is_none() {
                None
            } else {
                xa_be_x64_emit(vec![opc, dx, nth(0, ad), nth(1, ad)], nth(2, ad))
            }
        }
    }
}

/// Detect pure boolean-join trampoline blocks J(p) -> (br p T F) [with optional 1-insn b1-normalize/eq0/ne0]
/// Soundness: p (and optional q) have total function use-cnt == 1, so neither T nor F nor any block reads p/q.
pub fn xa_be_x64_bool_join_info(blk: Val, bid: Val, use_cnt_m: Val) -> Val {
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
                (!(xa_air_term_op(tm).to_string() == "br"))) {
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
                    (!(xa_be_x64_use_cnt(use_cnt_m, pname) == 1)) ||
                    (xa_air_v_op_arg1(tbref) == bname) ||
                    (xa_air_v_op_arg1(fbref) == bname)) {
                    None
                } else {
                    let cname = xa_air_v_op_arg1(tc);
                    if ((ni == 0) && (cname == pname)) {
                        vec![tbref, fbref]
                    } else if (ni == 1) {
                        let ins0 = xa_air_v_inst_at(insts, 0);
                        let op0_raw = xa_air_inst_op(ins0);
                        let op0 = (if stringp(op0_raw) { op0_raw } else { op0_raw.to_string() });
                        let d0s = xa_air_inst_dsts(ins0);
                        let a0s = xa_air_inst_args(ins0);
                        if (!(pairp(d0s) &&
                            tail(d0s).is_none() &&
                            (xa_air_v_dst_name(head(d0s)) == cname) &&
                            (xa_be_x64_use_cnt(use_cnt_m, cname) == 1))) {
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
pub fn xa_be_x64_build_bool_joins(blks: Val, i: Val, n: Val, use_cnt_m: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let blk = xa_air_v_blk_at(blks, i);
        let info = xa_be_x64_bool_join_info(blk, i, use_cnt_m);
        xa_be_x64_build_bool_joins(blks, al_wrap((i + 1)), n, use_cnt_m, (if info.is_none() { m } else { map_put(m, xa_air_blk_name(blk), info) }))
    }
}

/// Thread a block reference with a constant integer argument through boolean-join blocks up to `hops` steps.
pub fn xa_be_x64_resolve_bref(bref: Val, bjoin_m: Val, hops: Val) -> Val {
    if ((hops <= 0) || bjoin_m.is_none()) {
        bref
    } else {
        let bname = xa_air_v_op_arg1(bref);
        let bargs = xa_air_v_op_arg2(bref);
        let ent = (if (pairp(bargs) && tail(bargs).is_none()) { bjoin_m.get(bname) } else { None });
        if ((!ent.is_none()) && al_eq(xa_air_v_op_tag(head(bargs)), sym("imm-i"))) {
            let nxt = (if (xa_air_v_op_arg1(head(bargs)) == 0) { nth(1, ent) } else { nth(0, ent) });
            xa_be_x64_resolve_bref(nxt, bjoin_m, al_wrap((hops - 1)))
        } else {
            bref
        }
    }
}

/// Rewrite a `jump` into a boolean-join block into a direct `br` (for var arg) or threaded `jump` (for const arg).
pub fn xa_be_x64_norm_term_bjoin(term: Val, bjoin_m: Val) -> Val {
    if (term.is_none() ||
        bjoin_m.is_none() ||
        al_truthy(&({
            let top = xa_air_term_op(term);
            (!((if stringp(top) { top } else { top.to_string() }) == "jump"))
        }))) {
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
                    sym("br"),
                    vec![
                        a0,
                        xa_be_x64_resolve_bref(nth(0, ent), bjoin_m, 5),
                        xa_be_x64_resolve_bref(nth(1, ent), bjoin_m, 5)
                    ],
                    None,
                    None
                )
            } else if al_eq(xa_air_v_op_tag(a0), sym("imm-i")) {
                xa_air_mk_term(sym("jump"), vec![xa_be_x64_resolve_bref(bref, bjoin_m, 6)], None, None)
            } else {
                term
            }
        }
    }
}

/// Emit all blocks in hot-before-cold order with 16B loop-header alignment, sandbox loop-header fuel ticks, handler
/// entries, and cmp+br fusion.
pub fn xa_be_x64_lower_blks_loop(ord: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    if ord.is_none() {
        st
    } else {
        let bid = head(ord);
        let next_bid = (if pairp(tail(ord)) { head(tail(ord)) } else { None });
        let blk = xa_air_v_blk_at(xa_air_fn_blocks(air_fn), bid);
        let blbl = xa_be_x64_block_label(al_at(ctx, 6), bid);
        let ivinfo = xa_air_ra_res_ivinfo(al_at(ctx, 5));
        let bsh = xa_air_ra_ivinfo_blk_spans(ivinfo).get(bid);
        let bstart = (if bsh.is_none() { 0 } else { head(bsh) });
        let battrs = xa_air_blk_attrs(blk);
        let align_m = al_at(ctx, 10);
        let align_record = (if align_m.is_none() { None } else { align_m.get(bid) });
        let lh_align_p = if al_eq(align_record, sym("body")) {
            true
        } else {
            if align_record.is_none() {
                if (!(bid == 0)) {
                    (if pairp(battrs) { xa_air_v_has_attr_p(battrs, "loop-header") } else { None })
                } else {
                    None
                }
            } else {
                None
            }
        };
        let st_al = if (al_truthy(&(lh_align_p)) &&
                (al_truthy(&(xa_cmod_o2_p(nth(2, st)))) ||
                    (!((xa_be_leaf_ctx_of(al_at(ctx, 1))).is_none())) ||
                    al_truthy(&({
                        let nm = xa_air_fn_name(air_fn).to_string();
                        (if (nm.len() >= 3) { string_eq_at(nm, 0, "rt_") } else { None })
                    })))) {
            xa_be_x64_emit(
                vec![(if al_truthy(&(xa_air_v_has_attr_p(battrs, "lv-bce-fh"))) { 191 } else { 51 })],
                st
            )
        } else {
            st
        };
        let st0a = xa_be_x64_emit(vec![0, blbl], st_al);
        let jbl = if ((ctx.len() > 12) && (!((al_at(ctx, 12)).is_none()))) {
            (al_at(ctx, 12)).get(bid)
        } else {
            None
        };
        let st0 = (if jbl.is_none() { st0a } else { xa_be_x64_emit(vec![0, jbl], st0a) });
        let lh_tick_p = if al_truthy(&(xa_cmod_sandbox_p(nth(2, st0)))) {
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
        let st0b = if al_truthy(&(lh_tick_p)) {
            xa_be_x64_emit_sb_fuel_loop(xa_be_x64_fr_frameless_p(al_at(ctx, 4)), st0)
        } else {
            st0
        };
        let handler_p = (if pairp(battrs) { xa_air_v_has_attr_p(battrs, "handler") } else { None });
        let st1 = (if al_truthy(&(handler_p)) { xa_be_x64_emit_handler_entry(blk, ctx, st0b) } else { st0b });
        let insts = xa_air_blk_insts(blk);
        let ni = xa_air_v_ninsts(insts);
        let orig_term = xa_air_blk_term(blk);
        let term = xa_be_x64_norm_term_bjoin(orig_term, al_at(ctx, 9));
        let from_bjoin_p = (!(al_eq(term, orig_term)));
        let fkind = xa_be_x64_fusible_br_kind(insts, ni, term, al_at(ctx, 8), air_fn, ctx, from_bjoin_p);
        let emit_n = (if ((fkind == 2) || (fkind == 3)) { al_wrap((ni - 2)) } else { (if (fkind == 1) { al_wrap((ni - 1)) } else { ni }) });
        let st2 = xa_be_x64_lower_blk_insts(insts, 0, emit_n, bstart, air_fn, ctx, st1);
        let st3 = (if (fkind == 3) { xa_be_x64_lower_fused_wr_br(bid, xa_air_v_inst_at(insts, al_wrap((ni - 2))), xa_air_v_inst_at(insts, al_wrap((ni - 1))), term, next_bid, air_fn, ctx, st2) } else { (if (fkind == 2) { xa_be_x64_lower_fused_and_br(bid, xa_air_v_inst_at(insts, al_wrap((ni - 2))), xa_air_v_inst_at(insts, al_wrap((ni - 1))), term, next_bid, air_fn, ctx, st2) } else { (if (fkind == 1) { xa_be_x64_lower_fused_br(bid, xa_air_v_inst_at(insts, al_wrap((ni - 1))), term, next_bid, air_fn, ctx, st2) } else { xa_be_x64_lower_term(bid, term, next_bid, air_fn, ctx, st2) }) }) });
        xa_be_x64_lower_blks_loop(tail(ord), air_fn, ctx, st3)
    }
}

/// True when `blk` is a pure negative-error-code stub (`ret -k` or `jump target(-k)` with `k < 0`, either direct
/// or via a single constant-form `l.add -k 0`), which should be deferred after hot blocks so happy paths fall through.
// local
fn xa_be_x64_neg_err_stub_p(blk: Val) -> Val {
    let attrs = xa_air_blk_attrs(blk);
    let tm = xa_air_blk_term(blk);
    let insts = xa_air_blk_insts(blk);
    let ni = xa_air_v_ninsts(insts);
    if (tm.is_none() ||
        pairp(xa_air_blk_params(blk)) ||
        (ni > 1) ||
        (pairp(attrs) &&
            (al_truthy(&(xa_air_v_has_attr_p(attrs, "handler"))) ||
                al_truthy(&(xa_air_v_has_attr_p(attrs, "loop-header")))))) {
        None
    } else {
        let cvar = if (ni == 0) {
            None
        } else {
            {
                let ins = xa_air_v_inst_at(insts, 0);
                let ds = xa_air_inst_dsts(ins);
                let ia = xa_air_inst_args(ins);
                if ((xa_air_inst_op(ins).to_string() == "l.add") &&
                    pairp(ds) &&
                    tail(ds).is_none() &&
                    pairp(ia) &&
                    pairp(tail(ia)) &&
                    tail(tail(ia)).is_none() &&
                    al_eq(xa_air_v_op_tag(head(ia)), sym("imm-i")) &&
                    (nth(1, ia) == vec![sym("imm-i"), 0]) &&
                    numberp(xa_air_v_op_arg1(head(ia))) &&
                    (!f64p(xa_air_v_op_arg1(head(ia)))) &&
                    (xa_air_v_op_arg1(head(ia)) < 0)) {
                    xa_air_v_dst_name(head(ds))
                } else {
                    sym("bad")
                }
            }
        };
        let top = xa_air_term_op(tm).to_string();
        let args = xa_air_term_args(tm);
        if al_eq(cvar, sym("bad")) {
            None
        } else {
            let opnd = (if ((top == "ret") && pairp(args) && tail(args).is_none()) { head(args) } else { (if ((top == "jump") &&
                pairp(args) &&
                tail(args).is_none() &&
                al_eq(xa_air_v_op_tag(head(args)), sym("blk-ref")) &&
                pairp(xa_air_v_op_arg2(head(args))) &&
                tail(xa_air_v_op_arg2(head(args))).is_none()) { head(xa_air_v_op_arg2(head(args))) } else { None }) });
            if opnd.is_none() {
                None
            } else if (ni == 0) {
                if al_eq(xa_air_v_op_tag(opnd), sym("imm-i")) {
                    {
                        let k = xa_air_v_op_arg1(opnd);
                        (numberp(k) && ((!f64p(k)) && (k < 0)))
                    }
                } else {
                    None
                }
            } else {
                (al_eq(xa_air_v_op_tag(opnd), sym("var")) && (xa_air_v_op_arg1(opnd) == cvar))
            }
        }
    }
}

/// True when `blk` is explicitly `cold`, a `bjoin-m` block, or a pure negative-error stub.
// local
fn xa_be_x64_base_cold_p(bid: Val, blk: Val, bjoin_m: Val) -> Val {
    if (!(bid == 0)) {
        al_or(
            if pairp(xa_air_blk_attrs(blk)) {
                al_or(
                    xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"),
                    || xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "pwf-cold")
                )
            } else {
                None
            },
            || if ((!bjoin_m.is_none()) && bjoin_m.contains_key(xa_air_blk_name(blk))) {
                true
            } else {
                xa_be_x64_neg_err_stub_p(blk)
            }
        )
    } else {
        None
    }
}

/// Builds a `blk-name -> t` set of cold blocks: base cold blocks plus small non-loop blocks whose every outgoing
/// edge targets an already-cold block (2-step fixpoint catches collapsed `len < 0` trap/error-only slow paths).
// local
fn xa_be_x64_cold_ord_set(blks: Val, n: i64, bjoin_m: Val) -> Val {
    let m0 = xa_be_x64_cold_ord_seed(blks, 0, n, bjoin_m, HashMap::new());
    let m1 = xa_be_x64_cold_ord_grow(blks, 0, n, m0, m0);
    xa_be_x64_cold_ord_grow(blks, 0, n, m1, m1)
}

/// Seeds base cold block names into map `m`.
// local
fn xa_be_x64_cold_ord_seed(blks: Val, i: i64, n: i64, bjoin_m: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let blk = xa_air_v_blk_at(blks, i);
        xa_be_x64_cold_ord_seed(blks, al_wrap((i + 1)), n, bjoin_m, if al_truthy(&(xa_be_x64_base_cold_p(i, blk, bjoin_m))) {
            map_put(m, xa_air_blk_name(blk), true)
        } else {
            m
        })
    }
}

/// True when every `blk-ref` target of terminator `tm` (`jump` or `br`) is already in cold map `cm`.
// local
fn xa_be_x64_term_all_cold_p(tm: Val, cm: Val) -> Val {
    if tm.is_none() {
        None
    } else {
        let top = xa_air_term_op(tm).to_string();
        let args = xa_air_term_args(tm);
        if ((top == "jump") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("blk-ref"))) {
            cm.contains_key(xa_air_v_op_arg1(head(args)))
        } else if ((top == "br") &&
            pairp(args) &&
            pairp(tail(args)) &&
            pairp(tail(tail(args))) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("blk-ref")) &&
            al_eq(xa_air_v_op_tag(nth(2, args)), sym("blk-ref"))) {
            (
                cm.contains_key(xa_air_v_op_arg1(nth(1, args))) &&
                cm.contains_key(xa_air_v_op_arg1(nth(2, args)))
            )
        } else {
            None
        }
    }
}

/// Propagates coldness backward by one step to small non-loop blocks (`<= 4` insts) whose successors are all cold.
// local
fn xa_be_x64_cold_ord_grow(blks: Val, i: i64, n: i64, cm: Val, out: Val) -> Val {
    if (i >= n) {
        out
    } else {
        let blk = xa_air_v_blk_at(blks, i);
        let bn = xa_air_blk_name(blk);
        let attrs = xa_air_blk_attrs(blk);
        let add = if (i > 0) {
            if (!out.contains_key(bn)) {
                if xa_air_blk_params(blk).is_none() {
                    if (xa_air_v_ninsts(xa_air_blk_insts(blk)) <= 4) {
                        if (!(pairp(attrs) &&
                                (al_truthy(&(xa_air_v_has_attr_p(attrs, "handler"))) ||
                                    al_truthy(&(xa_air_v_has_attr_p(attrs, "loop-header")))))) {
                            xa_be_x64_term_all_cold_p(xa_air_blk_term(blk), cm)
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
        xa_be_x64_cold_ord_grow(blks, al_wrap((i + 1)), n, cm, (if al_truthy(&(add)) { map_put(out, bn, true) } else { out }))
    }
}

/// Partition the RA block order so non-entry `cold` blocks (and pure error/trap-only stubs) are deferred after hot blocks.
pub fn xa_be_x64_partition_cold_order_ex(ord: Val, blks: Val, bjoin_m: Val, hot_acc: Val, cold_acc: Val) -> Val {
    xa_be_x64_partition_cold_loop(ord, blks, xa_be_x64_cold_ord_set(blks, xa_air_v_nblks(blks), bjoin_m), hot_acc, cold_acc)
}

/// Linear split of `ord` against precomputed cold block-name set `cm`.
// local
fn xa_be_x64_partition_cold_loop(ord: Val, blks: Val, cm: Val, hot_acc: Val, cold_acc: Val) -> Val {
    if ord.is_none() {
        xa_append_fast(reverse(hot_acc), reverse(cold_acc))
    } else {
        let bid = head(ord);
        let blk = xa_air_v_blk_at(blks, bid);
        if cm.contains_key(xa_air_blk_name(blk)) {
            xa_be_x64_partition_cold_loop(tail(ord), blks, cm, hot_acc, cons(bid, cold_acc))
        } else {
            xa_be_x64_partition_cold_loop(tail(ord), blks, cm, cons(bid, hot_acc), cold_acc)
        }
    }
}

/// Partition RA block order with cold blocks deferred and no boolean-join cold overrides.
pub fn xa_be_x64_partition_cold_order(ord: Val, blks: Val, hot_acc: Val, cold_acc: Val) -> Val {
    xa_be_x64_partition_cold_order_ex(ord, blks, None, hot_acc, cold_acc)
}

/// Reserve one contiguous label range in block order, exactly as advancing xa-cmod-label once per block.
pub fn xa_be_x64_reserve_blk_lbls(n: Val, cmod: Val) -> Val {
    let rest = tail(cmod);
    let ids = tail(rest);
    let base = head(ids);
    cons(base, cons(head(cmod), cons(head(rest), cons(al_wrap((base + n)), tail(ids)))))
}

/// Resolve a block id by addition on the native path; direct emitter fixtures may pass a label map.
pub fn xa_be_x64_block_label(labels: Val, bid: Val) -> Val {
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

/// Validate that an IR register operand is an integer hardware register index in 0..15.
pub fn xa_be_x64_chk_reg_p(r: Val) -> Val {
    (numberp(r) && ((r >= 0) && (r <= 15)))
}

/// Validate that a condition code string is a legal x86-64 jcc/setcc/cmovcc mnemonic.
pub fn xa_be_x64_chk_cc_p(cc: Val) -> Val {
    (
        stringp(cc) &&
        (
            (cc == "o") ||
            (
                (cc == "no") ||
                (
                    (cc == "b") ||
                    (
                        (cc == "ae") ||
                        (
                            (cc == "e") ||
                            (
                                (cc == "ne") ||
                                (
                                    (cc == "be") ||
                                    (
                                        (cc == "a") ||
                                        (
                                            (cc == "s") ||
                                            ((cc == "ns") || ((cc == "l") || ((cc == "ge") || ((cc == "le") || (cc == "g")))))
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

/// Validate one emitted x86-64 IR instruction's opcode range, register indices, imm32 bounds,
/// shift counts, and SIB index legality (rejecting rsp as SIB index).
pub fn xa_be_x64_chk_one_inst(ins: Val, idx: Val, errs: Val) -> Val {
    if (!pairp(ins)) {
        cons(concat("non-pair IR instruction at #", idx.to_string()), errs)
    } else {
        let op = head(ins);
        if (!numberp(op)) {
            cons(concat("non-integer opcode at #", idx.to_string()), errs)
        } else if ((op < 0) || (op > 265) || (op == 146) || (op == 147) || (op == 149) || (op == 182)) {
            cons(concat("opcode out of range 0..265 at #", idx.to_string()), errs)
        } else if (op == 191) {
            if (tail(ins).is_none() ||
                (tail(tail(ins)).is_none() &&
                    numberp(nth(1, ins)) &&
                    (!(f64p(nth(1, ins)))) &&
                    (nth(1, ins) >= 0) &&
                    (nth(1, ins) <= 31))) {
                errs
            } else {
                cons(concat("invalid align32 padding at #", idx.to_string()), errs)
            }
        } else if (op == 186) {
            let kind = nth(1, ins);
            if (pairp(tail(ins)) &&
                tail(tail(ins)).is_none() &&
                numberp(kind) &&
                (!f64p(kind)) &&
                (kind >= 0) &&
                (kind <= 2)) {
                errs
            } else {
                cons(concat("invalid fence kind (0..2) at #", idx.to_string()), errs)
            }
        } else if ((op == 177) || (op == 178)) {
            if al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) {
                errs
            } else {
                cons(concat("invalid rdgsbase/wrgsbase reg at #", idx.to_string()), errs)
            }
        } else if (op == 0) {
            if (nth(1, ins)).is_none() {
                cons(concat("missing label name at #", idx.to_string()), errs)
            } else {
                errs
            }
        } else if ((op == 7) || (op == 8) || (op == 9)) {
            if (nth(1, ins)).is_none() {
                cons(concat("missing jump/call target at #", idx.to_string()), errs)
            } else {
                errs
            }
        } else if ((op == 5) || (op == 6)) {
            if (al_truthy(&(xa_be_x64_chk_cc_p(nth(1, ins)))) && (!((nth(2, ins)).is_none()))) {
                errs
            } else {
                cons(concat("invalid jcc operand at #", idx.to_string()), errs)
            }
        } else if (op == 4) {
            if (al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) && numberp(nth(2, ins))) {
                errs
            } else {
                cons(concat("invalid mov-ri operand at #", idx.to_string()), errs)
            }
        } else if ((op == 10) || (op == 11) || (op == 12) || (op == 13) || (op == 31) || (op == 32) || (op == 33)) {
            if (al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) &&
                numberp(nth(2, ins)) &&
                al_truthy(&(xa_be_x64_i32_fits(nth(2, ins))))) {
                errs
            } else {
                cons(concat("invalid reg-imm32 operand at #", idx.to_string()), errs)
            }
        } else if ((op == 34) || (op == 35) || (op == 36) || (op == 137) || (op == 183)) {
            if (al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) &&
                numberp(nth(2, ins)) &&
                (nth(2, ins) >= 0) &&
                (nth(2, ins) <= 63)) {
                errs
            } else {
                cons(concat("invalid shift/rot imm operand at #", idx.to_string()), errs)
            }
        } else if ((op == 15) || (op == 16) || (op == 180)) {
            if (al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) && (!((nth(2, ins)).is_none()))) {
                errs
            } else {
                cons(concat("invalid rip load operand at #", idx.to_string()), errs)
            }
        } else if (op == 17) {
            if ((!((nth(1, ins)).is_none())) && al_truthy(&(xa_be_x64_chk_reg_p(nth(2, ins))))) {
                errs
            } else {
                cons(concat("invalid rip store operand at #", idx.to_string()), errs)
            }
        } else if ((op == 18) ||
            (op == 19) ||
            (op == 57) ||
            (op == 58) ||
            (op == 59) ||
            (op == 60) ||
            (op == 61) ||
            (op == 62) ||
            (op == 63) ||
            (op == 64) ||
            (op == 65) ||
            (op == 66) ||
            (op == 67) ||
            (op == 138) ||
            (op == 207) ||
            (op == 238)) {
            if al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) {
                errs
            } else {
                cons(concat("invalid unary/shift reg operand at #", idx.to_string()), errs)
            }
        } else if (op == 20) {
            if (numberp(nth(1, ins)) && al_truthy(&(xa_be_x64_i32_fits(nth(1, ins))))) {
                errs
            } else {
                cons(concat("invalid push-i operand at #", idx.to_string()), errs)
            }
        } else if (op == 70) {
            if (al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) &&
                numberp(nth(2, ins)) &&
                al_truthy(&(xa_be_x64_i32_fits(nth(2, ins))))) {
                errs
            } else {
                cons(concat("invalid mov-rgs operand at #", idx.to_string()), errs)
            }
        } else if (op == 71) {
            if (numberp(nth(1, ins)) &&
                al_truthy(&(xa_be_x64_i32_fits(nth(1, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(2, ins))))) {
                errs
            } else {
                cons(concat("invalid mov-gsr operand at #", idx.to_string()), errs)
            }
        } else if (op == 77) {
            if (al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(2, ins)))) &&
                numberp(nth(3, ins)) &&
                al_truthy(&(xa_be_x64_i32_fits(nth(3, ins))))) {
                errs
            } else {
                cons(concat("invalid imul-rri operand at #", idx.to_string()), errs)
            }
        } else {
            xa_be_x64_chk_one_inst_ext(ins, op, idx, errs)
        }
    }
}

/// Second-tier opcode validation for `xa-be-x64-chk-one-inst` (reg-reg, mem-load/store, setcc, SIB, AVX, cmovcc).
pub fn xa_be_x64_chk_one_inst_ext(ins: Val, op: Val, idx: Val, errs: Val) -> Val {
    match op {
        1 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 263 | 29 | 30 | 37 | 56 | 69 | 78 | 189 | 79 | 80 | 82 | 83 | 84 | 85 | 86 | 87 | 88 | 89 | 90 | 91 | 92 | 93 | 94 | 99 | 100 | 101 | 102 | 116 | 117 | 118 | 119 | 132 | 133 | 139 | 163 | 152 | 153 | 154 | 156 | 158 | 159 | 160 | 240 | 241 | 242 | 164 | 165 | 166 | 167 | 168 | 169 | 170 | 173 | 179 | 181 | 184 | 185 | 192 | 193 | 194 | 195 | 198 | 199 | 200 | 201 | 202 | 203 | 204 | 205 | 206 | 208 | 209 | 214 => {
            if (al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(2, ins))))) {
                errs
            } else {
                cons(concat("invalid reg operand at #", idx.to_string()), errs)
            }
        }
        235 | 236 => {
            if (al_truthy(&(xa_proper_list_p(ins))) &&
                (xa_list_len(ins) == 2) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins))))) {
                errs
            } else {
                cons(concat("invalid rdrand/rdseed operand at #", idx.to_string()), errs)
            }
        }
        227 | 228 | 229 | 230 | 231 | 232 | 233 | 234 | 237 | 243 | 244 => {
            if (al_truthy(&(xa_proper_list_p(ins))) && (xa_list_len(ins) == 1)) {
                errs
            } else {
                cons(concat("unexpected operand on 0-arg ISA op at #", idx.to_string()), errs)
            }
        }
        215 | 216 | 217 | 218 | 219 | 220 | 221 | 222 | 223 | 224 | 225 | 226 => {
            if (al_truthy(&(xa_proper_list_p(ins))) &&
                (xa_list_len(ins) == {
                    match op {
                        215 | 216 | 221 | 223 | 226 => {
                            4
                        }
                        _ => {
                            3
                        }
                    }
                }) &&
                (!(f64p(nth(1, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) &&
                ((op == 220) || ((!(f64p(nth(2, ins)))) && al_truthy(&(xa_be_x64_chk_reg_p(nth(2, ins)))))) &&
                al_truthy(&({
                    match op {
                        215 | 216 => {
                            (if (!(f64p(nth(3, ins)))) { xa_be_x64_chk_reg_p(nth(3, ins)) } else { None })
                        }
                        220 | 221 | 223 => {
                            let imm = nth((if (op == 220) { 2 } else { 3 }), ins);
                            (numberp(imm) && ((!f64p(imm)) && ((imm >= 0) && (imm <= 255))))
                        }
                        226 => {
                            (nth(3, ins) == 0)
                        }
                        _ => {
                            true
                        }
                    }
                }))) {
                errs
            } else {
                cons(concat("invalid FMA/dot/FP16 operand at #", idx.to_string()), errs)
            }
        }
        155 | 157 | 239 | 262 => {
            if (al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(2, ins)))) &&
                numberp(nth(3, ins)) &&
                (!(f64p(nth(3, ins)))) &&
                (nth(3, ins) >= 0) &&
                (nth(3, ins) <= 255)) {
                errs
            } else {
                cons(concat("invalid xxi imm8 operand at #", idx.to_string()), errs)
            }
        }
        261 => {
            if (al_truthy(&(xa_proper_list_p(ins))) &&
                (xa_list_len(ins) == 4) &&
                (!(f64p(nth(1, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) &&
                (!(f64p(nth(2, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(2, ins)))) &&
                numberp(nth(3, ins)) &&
                (!(f64p(nth(3, ins)))) &&
                al_truthy(&(xa_be_x64_i32_fits(nth(3, ins))))) {
                errs
            } else {
                cons(concat("invalid movsxd-rm32 operand at #", idx.to_string()), errs)
            }
        }
        2 | 14 | 38 | 81 | 95 | 97 | 114 | 135 | 143 | 245 | 106 | 111 | 121 | 126 | 127 | 134 | 171 => {
            if (al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(2, ins)))) &&
                numberp(nth(3, ins))) {
                errs
            } else {
                cons(concat("invalid mem load operand at #", idx.to_string()), errs)
            }
        }
        3 | 39 | 72 | 73 | 74 | 96 | 98 | 115 | 136 | 144 | 107 | 122 | 128 | 151 => {
            if (al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) &&
                numberp(nth(2, ins)) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(3, ins))))) {
                errs
            } else {
                cons(concat("invalid mem store operand at #", idx.to_string()), errs)
            }
        }
        140 => {
            if (al_truthy(&(xa_be_x64_chk_cc_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(2, ins))))) {
                errs
            } else {
                cons(concat("invalid setcc operand at #", idx.to_string()), errs)
            }
        }
        141 => {
            if al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) {
                errs
            } else {
                cons(concat("invalid movzx-rb operand at #", idx.to_string()), errs)
            }
        }
        142 => {
            if (al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) &&
                numberp(nth(2, ins)) &&
                al_truthy(&(xa_be_x64_i32_fits(nth(2, ins)))) &&
                numberp(nth(3, ins)) &&
                al_truthy(&(xa_be_x64_i32_fits(nth(3, ins))))) {
                errs
            } else {
                cons(concat("invalid mov-mi64 operand at #", idx.to_string()), errs)
            }
        }
        145 => {
            let wty = nth(1, ins);
            if (numberp(wty) &&
                ((wty == 8) || (wty == 16) || (wty == 32)) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(2, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(3, ins))))) {
                errs
            } else {
                cons(concat("invalid movsx-rr operand at #", idx.to_string()), errs)
            }
        }
        148 => {
            let sc = nth(4, ins);
            let dp = nth(5, ins);
            if (!(al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(2, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(3, ins)))))) {
                cons(concat("invalid lea-sib reg at #", idx.to_string()), errs)
            } else if (nth(3, ins) == 4) {
                cons(concat("illegal rsp lea-sib index at #", idx.to_string()), errs)
            } else if (!(numberp(sc) && (sc >= 0) && (sc <= 3) && numberp(dp) && al_truthy(&(xa_be_x64_i32_fits(dp))))) {
                cons(concat("invalid lea-sib scale/disp at #", idx.to_string()), errs)
            } else {
                errs
            }
        }
        150 => {
            if (numberp(nth(1, ins)) &&
                al_truthy(&(xa_be_x64_i32_fits(nth(1, ins)))) &&
                numberp(nth(2, ins)) &&
                al_truthy(&(xa_be_x64_i32_fits(nth(2, ins))))) {
                errs
            } else {
                cons(concat("invalid mov-gsi64 operand at #", idx.to_string()), errs)
            }
        }
        40 | 41 | 42 | 43 | 44 | 187 | 45 | 188 | 120 | 246 | 247 | 248 => {
            let idx_r = if ((op == 41) || (op == 43) || (op == 45) || (op == 188) || (op == 248)) {
                nth(2, ins)
            } else {
                nth(3, ins)
            };
            let t4 = tail(tail(tail(tail(ins))));
            if (!(al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(2, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(3, ins)))))) {
                cons(concat("invalid SIB reg at #", idx.to_string()), errs)
            } else if (idx_r == 4) {
                cons(concat("illegal rsp SIB index at #", idx.to_string()), errs)
            } else if (pairp(t4) && (!(numberp(head(t4)) && al_truthy(&(xa_be_x64_i32_fits(head(t4))))))) {
                cons(concat("invalid SIB disp at #", idx.to_string()), errs)
            } else {
                errs
            }
        }
        196 | 197 => {
            if (!((xa_list_len(ins) == 6) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(2, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(3, ins)))) &&
                numberp(nth(4, ins)) &&
                al_truthy(&(xa_be_x64_i32_fits(nth(4, ins)))) &&
                numberp(nth(5, ins)) &&
                (!(f64p(nth(5, ins)))) &&
                (nth(5, ins) >= 0) &&
                (nth(5, ins) <= 3))) {
                cons(concat("invalid SSE SIB load operand at #", idx.to_string()), errs)
            } else if (nth(3, ins) == 4) {
                cons(concat("illegal rsp SIB index at #", idx.to_string()), errs)
            } else {
                errs
            }
        }
        210 | 211 => {
            if (!((xa_list_len(ins) == 7) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(2, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(3, ins)))) &&
                numberp(nth(4, ins)) &&
                al_truthy(&(xa_be_x64_i32_fits(nth(4, ins)))) &&
                numberp(nth(5, ins)) &&
                (!(f64p(nth(5, ins)))) &&
                (nth(5, ins) >= 0) &&
                (nth(5, ins) <= 3) &&
                numberp(nth(6, ins)) &&
                (!(f64p(nth(6, ins)))) &&
                (nth(6, ins) >= 0) &&
                (nth(6, ins) <= 3))) {
                cons(concat("invalid SIB vector move operand at #", idx.to_string()), errs)
            } else if (nth((if (op == 211) { 2 } else { 3 }), ins) == 4) {
                cons(concat("illegal rsp SIB index at #", idx.to_string()), errs)
            } else {
                errs
            }
        }
        190 => {
            if (!((xa_list_len(ins) == 6) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(2, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(3, ins)))) &&
                numberp(nth(4, ins)) &&
                al_truthy(&(xa_be_x64_i32_fits(nth(4, ins)))) &&
                al_truthy(&(xa_be_x64_rmw_alu_p(nth(5, ins)))))) {
                cons(concat("invalid SIB read-modify-write operand at #", idx.to_string()), errs)
            } else if (nth(2, ins) == 4) {
                cons(concat("illegal rsp SIB index at #", idx.to_string()), errs)
            } else {
                errs
            }
        }
        108 | 109 | 110 | 113 | 123 | 124 | 125 | 129 | 130 | 131 | 161 | 162 | 172 | 174 | 175 | 176 | 212 | 213 => {
            if (al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(2, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(3, ins))))) {
                errs
            } else {
                cons(concat("invalid 3-reg AVX operand at #", idx.to_string()), errs)
            }
        }
        249 | 250 | 251 | 252 | 253 | 254 | 255 | 256 | 257 | 258 | 259 | 260 | 264 | 265 => {
            if al_truthy(&(xa_be_x64_chk_avx2_int_ok(op, ins))) {
                errs
            } else {
                cons(concat("invalid AVX2 int operand at #", idx.to_string()), errs)
            }
        }
        112 => {
            if (al_truthy(&(xa_be_x64_chk_reg_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(2, ins)))) &&
                numberp(nth(3, ins))) {
                errs
            } else {
                cons(concat("invalid vextractf128 operand at #", idx.to_string()), errs)
            }
        }
        76 => {
            if (al_truthy(&(xa_be_x64_chk_cc_p(nth(1, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(2, ins)))) &&
                al_truthy(&(xa_be_x64_chk_reg_p(nth(3, ins))))) {
                errs
            } else {
                cons(concat("invalid cmovcc at #", idx.to_string()), errs)
            }
        }
        _ => {
            errs
        }
    }
}

/// Detect an instruction addressing `[rbp - k]` (k > 0); used for frameless retry and post-emission frame checks, so
/// its store list must stay in sync with `xa-be-x64-ins-rbp-below-p` (incl. SHA-NI `movdqu-mx`, opcode 151).
pub fn xa_be_x64_chk_neg_rbp_p(ins: Val) -> Val {
    if (!pairp(ins)) {
        None
    } else {
        match head(ins) {
            2 | 14 | 38 | 81 | 95 | 97 | 106 | 111 | 114 | 121 | 126 | 127 | 134 | 135 | 143 | 245 | 261 | 171 => {
                ((nth(2, ins) == 5) && (numberp(nth(3, ins)) && (nth(3, ins) < 0)))
            }
            3 | 39 | 72 | 73 | 74 | 96 | 98 | 107 | 115 | 122 | 128 | 136 | 142 | 144 | 151 => {
                ((nth(1, ins) == 5) && (numberp(nth(2, ins)) && (nth(2, ins) < 0)))
            }
            148 => {
                ((nth(2, ins) == 5) && (numberp(nth(5, ins)) && (nth(5, ins) < 0)))
            }
            40 | 42 | 44 | 187 | 196 | 197 | 210 | 120 | 246 | 247 => {
                let t4 = tail(tail(tail(tail(ins))));
                ((nth(2, ins) == 5) && (pairp(t4) && (numberp(head(t4)) && (head(t4) < 0))))
            }
            41 | 43 | 45 | 188 | 190 | 211 | 248 => {
                let t4 = tail(tail(tail(tail(ins))));
                ((nth(1, ins) == 5) && (pairp(t4) && (numberp(head(t4)) && (head(t4) < 0))))
            }
            _ => {
                None
            }
        }
    }
}

/// Scan an emitted IR list for any negative `[rbp - k]` access to trigger 2-pass frameless fallback.
pub fn xa_be_x64_ir_uses_neg_rbp_p(ir: Val) -> Val {
    if ir.is_none() {
        None
    } else if al_truthy(&(xa_be_x64_chk_neg_rbp_p(head(ir)))) {
        true
    } else {
        xa_be_x64_ir_uses_neg_rbp_p(tail(ir))
    }
}

/// Check whether `xs` begins with a valid `gs:[504]` stack guard covering `min-frame` bytes (fast 3-inst guard
/// only for frames <= 4096 B; frame-sized guard with verified size and matching skip target otherwise).
pub fn xa_be_x64_chk_guard_at_p(xs: Val, min_frame: Val) -> Val {
    if pairp(xs) {
        if pairp(tail(xs)) {
            if pairp(tail(tail(xs))) {
                if (head(xs) == vec![70, 11, 504]) {
                    if ((min_frame <= 4096) &&
                            (nth(1, xs) == vec![22, 4, 11]) &&
                            (nth(2, xs) == vec![5, "be", "rt_sb_stack_err"])) {
                        true
                    } else {
                        if (nth(1, xs) == vec![28, 11, 11]) {
                            if pairp(nth(2, xs)) {
                                if (head(nth(2, xs)) == 5) {
                                    if (nth(1, nth(2, xs)) == "e") {
                                        if pairp(tail(tail(tail(xs)))) {
                                            {
                                                let lok = nth(2, nth(2, xs));
                                                let r3 = tail(tail(tail(xs)));
                                                if ((head(r3) == vec![7, "rt_sb_stack_err"]) && pairp(tail(r3)) && (nth(1, r3) == vec![0, lok])) {
                                                    true
                                                } else {
                                                    if pairp(tail(r3)) {
                                                        if pairp(tail(tail(r3))) {
                                                            if pairp(tail(tail(tail(r3)))) {
                                                                if pairp(tail(tail(tail(tail(r3))))) {
                                                                    if pairp(head(r3)) {
                                                                        if (head(head(r3)) == 11) {
                                                                            if (nth(1, head(r3)) == 11) {
                                                                                if al_truthy(&({
                                                                                        let imm = nth(2, head(r3));
                                                                                        (numberp(imm) && ((!f64p(imm)) && ((imm > 4096) && (imm >= min_frame))))
                                                                                    })) {
                                                                                    (
                                                                                        (nth(1, r3) == vec![5, "b", "rt_sb_stack_err"]) &&
                                                                                        (
                                                                                            (nth(2, r3) == vec![22, 4, 11]) &&
                                                                                            ((nth(3, r3) == vec![5, "be", "rt_sb_stack_err"]) && (nth(4, r3) == vec![0, lok]))
                                                                                        )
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
        } else {
            None
        }
    } else {
        None
    }
}

/// Single-pass IR scanner verifying per-instruction syntax, stack guard presence, frame prologue,
/// push-i GC header, negative rbp usage, and local label definitions/references.
pub fn xa_be_x64_chk_scan_loop(xs: Val, idx: Val, has_guard: Val, has_push_rbp: Val, has_mov_rbp: Val, push_i_val: Val, uses_neg_rbp: Val, defined_lbls: Val, ref_lbls: Val, errs: Val, min_frame: Val) -> Val {
    if xs.is_none() {
        vec![has_guard, has_push_rbp, has_mov_rbp, push_i_val, defined_lbls, ref_lbls, errs, uses_neg_rbp]
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { -1 });
        let e1 = xa_be_x64_chk_one_inst(ins, idx, errs);
        let hg1 = (if al_truthy(&(has_guard)) { has_guard } else { xa_be_x64_chk_guard_at_p(xs, min_frame) });
        let hpr = (if al_truthy(&(has_push_rbp)) { has_push_rbp } else { (ins == vec![18, 5]) });
        let hmr = (if al_truthy(&(has_mov_rbp)) { has_mov_rbp } else { (ins == vec![1, 5, 4]) });
        let unr = (if al_truthy(&(uses_neg_rbp)) { uses_neg_rbp } else { xa_be_x64_chk_neg_rbp_p(ins) });
        let piv = if (push_i_val.is_none() && (op == 20) && pairp(tail(ins))) {
            nth(1, ins)
        } else {
            push_i_val
        };
        let dl1 = (if (op == 0) { map_put(defined_lbls, nth(1, ins), true) } else { defined_lbls });
        let rl1 = (if ((op == 7) || (op == 8)) { cons(nth(1, ins), ref_lbls) } else { (if ((op == 5) || (op == 6)) { cons(nth(2, ins), ref_lbls) } else { ref_lbls }) });
        xa_be_x64_chk_scan_loop(tail(xs), al_wrap((idx + 1)), hg1, hpr, hmr, piv, unr, dl1, rl1, e1, min_frame)
    }
}

/// Verify that every numeric local branch target referenced in the IR has a matching label definition.
pub fn xa_be_x64_chk_local_refs(refs: Val, defined_lbls: Val, errs: Val) -> Val {
    if refs.is_none() {
        errs
    } else {
        let lbl = head(refs);
        if (numberp(lbl) && (!defined_lbls.contains_key(lbl))) {
            xa_be_x64_chk_local_refs(tail(refs), defined_lbls, cons(concat("undefined local numeric label: ", lbl.to_string()), errs))
        } else {
            xa_be_x64_chk_local_refs(tail(refs), defined_lbls, errs)
        }
    }
}

/// Run post-emission structural verification on a compiled x86-64 IR function with an explicit minimum guard size.
pub fn xa_be_x64_check_ir_full(x86_ir_list: Val, counted_p: Val, n_gc_slots: Val, noguard_p: Val, min_frame: Val) -> Val {
    let body = if (pairp(x86_ir_list) &&
            pairp(head(x86_ir_list)) &&
            ((head(head(x86_ir_list)) == 51) || (head(head(x86_ir_list)) == 191))) {
        tail(x86_ir_list)
    } else {
        x86_ir_list
    };
    if (body.is_none() || (!pairp(head(body))) || (!(head(head(body)) == 0))) {
        cons(None, vec!["x86-ir-list must start with (0 fn-lbl)"])
    } else {
        let sr = xa_be_x64_chk_scan_loop(body, 0, None, None, None, None, None, HashMap::new(), None, None, min_frame);
        let has_guard = nth(0, sr);
        let has_push = nth(1, sr);
        let has_mov = nth(2, sr);
        let push_i_val = nth(3, sr);
        let def_lbls = nth(4, sr);
        let ref_lbls = nth(5, sr);
        let e0 = nth(6, sr);
        let uses_neg_rbp = nth(7, sr);
        let e1 = if (al_truthy(&(noguard_p)) || al_truthy(&(has_guard))) {
            e0
        } else {
            cons("missing entry stack guard (gs:[504])", e0)
        };
        let e1b = if (al_truthy(&(uses_neg_rbp)) && (!(al_truthy(&(has_push)) && al_truthy(&(has_mov))))) {
            cons("frameless function accesses negative [rbp-k] frame offset", e1)
        } else {
            e1
        };
        let e2 = if al_truthy(&(counted_p)) {
            (if (!(al_truthy(&(has_push)) && al_truthy(&(has_mov)))) { cons("counted frame missing push rbp; mov rbp, rsp", e1b) } else { (if (push_i_val.is_none() || (push_i_val < n_gc_slots)) { cons("counted frame push-i header smaller than n-gc-slots", e1b) } else { e1b }) })
        } else {
            e1b
        };
        let e3 = xa_be_x64_chk_local_refs(ref_lbls, def_lbls, e2);
        let final_errs = reverse(e3);
        cons(final_errs.is_none(), final_errs)
    }
}

/// Run post-emission structural verification on a compiled x86-64 IR function (entry label,
/// stack guard, frameless safety, counted frame header >= n-gc-slots, and resolved local labels).
pub fn xa_be_x64_check_ir_opts(x86_ir_list: Val, counted_p: Val, n_gc_slots: Val, noguard_p: Val) -> Val {
    xa_be_x64_check_ir_full(x86_ir_list, counted_p, n_gc_slots, noguard_p, 0)
}

/// Value of the first push-i of a function's IR (its counted-frame header), or nil. At -O2 a header below n-gc-slots
/// is the xa-gcd-run prologue (running or floor count); the checker then only requires it to cover the saved roots.
pub fn xa_be_x64_ir_first_pushi(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(head(xs)) == 20) {
        nth(1, head(xs))
    } else {
        xa_be_x64_ir_first_pushi(tail(xs))
    }
}

/// Run post-emission x86-64 IR verification with stack guard enforcement enabled.
pub fn xa_be_x64_check_ir(x86_ir_list: Val, counted_p: Val, n_gc_slots: Val) -> Val {
    xa_be_x64_check_ir_opts(x86_ir_list, counted_p, n_gc_slots, None)
}

/// True when a 64-bit `[rbp+off]` store is overwritten in straight-line safe code before any read, call, or branch.
// local
fn xa_be_x64_up_dead_rbp_st_p(off: Val, xs: Val, fuel: i64) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let x = head(xs);
        let op = head(x);
        if ((op == 0) || (op == 51) || (op == 191)) {
            xa_be_x64_up_dead_rbp_st_p(off, tail(xs), al_wrap((fuel - 1)))
        } else if (((op == 3) || (op == 142)) && (nth(1, x) == 5)) {
            let d = nth(2, x);
            if (d == off) {
                true
            } else if ((d >= al_wrap((off - 7))) && (d <= al_wrap((off + 7)))) {
                None
            } else {
                xa_be_x64_up_dead_rbp_st_p(off, tail(xs), al_wrap((fuel - 1)))
            }
        } else if ((op == 2) || (op == 38) || (op == 135) || (op == 143) || (op == 245) || (op == 261)) {
            let rd = nth(1, x);
            let b = nth(2, x);
            let d = nth(3, x);
            if ((rd == 4) ||
                (rd == 5) ||
                (b == 4) ||
                ((b == 5) && (d >= al_wrap((off - 7))) && (d <= al_wrap((off + 7))))) {
                None
            } else {
                xa_be_x64_up_dead_rbp_st_p(off, tail(xs), al_wrap((fuel - 1)))
            }
        } else if ((op == 14) &&
            (!(nth(1, x) == 4)) &&
            (!(nth(1, x) == 5)) &&
            (!(nth(2, x) == 5)) &&
            (!(nth(2, x) == 4))) {
            xa_be_x64_up_dead_rbp_st_p(off, tail(xs), al_wrap((fuel - 1)))
        } else if al_truthy(&({
            match op {
                1 | 4 | 15 | 16 | 56 | 70 | 163 | 11 | 12 | 23 | 24 | 25 | 26 | 27 | 31 | 32 | 33 | 34 | 35 | 36 | 37 | 61 | 62 | 69 | 77 | 78 | 137 | 138 | 139 | 141 | 183 | 189 | 207 => {
                    ((!(nth(1, x) == 4)) && (!(nth(1, x) == 5)))
                }
                40 | 42 | 44 | 120 | 148 | 187 => {
                    (
                        (!(nth(1, x) == 4)) &&
                        (
                            (!(nth(1, x) == 5)) &&
                            ((!(nth(2, x) == 4)) && ((!(nth(2, x) == 5)) && ((!(nth(3, x) == 4)) && (!(nth(3, x) == 5)))))
                        )
                    )
                }
                76 | 140 | 145 => {
                    ((!(nth(2, x) == 4)) && (!(nth(2, x) == 5)))
                }
                10 | 13 | 22 | 28 | 263 => {
                    true
                }
                _ => {
                    None
                }
            }
        })) {
            xa_be_x64_up_dead_rbp_st_p(off, tail(xs), al_wrap((fuel - 1)))
        } else {
            None
        }
    }
}

/// Filter `kslot-m` across a direct call, keeping only `[rbp-8]` frame counts and nil (`7`) GC-slot constants.
// local
fn xa_be_x64_up_keep_call_ks(ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else if ((head(head(ks)) == -8) || (tail(head(ks)) == 7)) {
        xa_be_x64_up_keep_call_ks(tail(ks), cons(head(ks), acc))
    } else {
        xa_be_x64_up_keep_call_ks(tail(ks), acc)
    }
}

/// True when flag-preserving `ins1` (`mov-rr`/`mov-ri`/`lea-rm`) is independent of `cmp`/`test` `ins` inputs.
// local
fn xa_be_x64_up_cmp_indep_p(ins: Val, ins1: Val) -> Val {
    let op = head(ins);
    let op1 = head(ins1);
    if ((op == 10) || (op == 13) || (op == 22) || (op == 28) || (op == 263)) {
        if ((op1 == 1) || (op1 == 4) || (op1 == 14)) {
            {
                let d = nth(1, ins1);
                (
                    (!(d == 4)) &&
                    (
                        (!(d == 5)) &&
                        ((!(d == nth(1, ins))) && ((op == 10) || ((op == 13) || (!(d == nth(2, ins))))))
                    )
                )
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Single GPR destination of a frame-preserving op (not writing `rbp` or frame memory), -1 if pure/no-GPR-write, -2 else.
// local
fn xa_be_x64_up_safe_def(ins: Val, op: Val) -> Val {
    match op {
        5 | 6 | 10 | 13 | 22 | 28 | 263 | 50 | 51 | 191 | 150 => {
            -1
        }
        1 | 2 | 4 | 11 | 12 | 15 | 16 | 23 | 24 | 25 | 26 | 27 | 31 | 32 | 33 | 34 | 35 | 36 | 37 | 38 | 56 | 61 | 62 | 69 | 70 | 77 | 78 | 135 | 137 | 138 | 139 | 141 | 143 | 163 | 183 | 189 | 207 | 245 | 261 => {
            let d = nth(1, ins);
            if (d == 5) {
                -2
            } else {
                d
            }
        }
        14 => {
            let d = nth(1, ins);
            if ((d == 5) || (nth(2, ins) == 5)) {
                -2
            } else {
                d
            }
        }
        40 | 42 | 44 | 120 | 148 | 187 => {
            let d = nth(1, ins);
            if ((d == 5) || (nth(2, ins) == 5) || (nth(3, ins) == 5)) {
                -2
            } else {
                d
            }
        }
        76 | 140 | 145 => {
            let d = nth(2, ins);
            if (d == 5) {
                -2
            } else {
                d
            }
        }
        _ => {
            -2
        }
    }
}

/// Update straight-line constant-slot map `ks` after emitting `ins`, invalidating conservatively on writes to rbp/frame.
// local
fn xa_be_x64_up_next_ks(ins: Val, op: Val, smin: Val, ks: Val, acc: Val) -> Val {
    if (smin == 0) {
        None
    } else if ((op == 0) || (op == 7) || (op == 8) || (op == 21) || (op == 59) || (op == 60)) {
        None
    } else if (op == 9) {
        if ks.is_none() {
            None
        } else {
            xa_be_x64_up_keep_call_ks(ks, None)
        }
    } else if ((op == 20) && pairp(acc) && (head(acc) == vec![1, 5, 4])) {
        vec![cons(-8, nth(1, ins))]
    } else if ((op == 3) && (nth(1, ins) == 5)) {
        if ks.is_none() {
            None
        } else {
            xa_be_x64_peep_al_del_slot_overlap(nth(2, ins), 8, ks, None)
        }
    } else if ((op == 142) && (nth(1, ins) == 5)) {
        let off = nth(2, ins);
        if ((off == -8) || ((off < -8) && (off >= smin))) {
            cons(
                cons(off, nth(3, ins)),
                (if ks.is_none() { None } else { xa_be_x64_peep_al_del_slot_overlap(off, 8, ks, None) })
            )
        } else {
            None
        }
    } else if (xa_be_x64_up_safe_def(ins, op) >= -1) {
        ks
    } else {
        None
    }
}

/// Update straight-line `[rbp+off] -> reg` cache `sm` after emitting `ins`.
// local
fn xa_be_x64_up_next_sm(ins: Val, op: Val, smin: Val, sm: Val) -> Val {
    if (smin == 0) {
        None
    } else if ((op == 3) && (nth(1, ins) == 5)) {
        let off = nth(2, ins);
        let r = nth(3, ins);
        let sm0 = (if sm.is_none() { None } else { xa_be_x64_peep_al_del_slot_overlap(off, 8, sm, None) });
        if ((off < -8) && (off >= smin) && (!(r == 4)) && (!(r == 5))) {
            cons(cons(off, r), sm0)
        } else {
            sm0
        }
    } else if ((op == 142) && (nth(1, ins) == 5)) {
        if sm.is_none() {
            None
        } else {
            xa_be_x64_peep_al_del_slot_overlap(nth(2, ins), 8, sm, None)
        }
    } else if ((op == 2) &&
        (nth(2, ins) == 5) &&
        (nth(3, ins) < -8) &&
        (nth(3, ins) >= smin) &&
        (!(nth(1, ins) == 4)) &&
        (!(nth(1, ins) == 5))) {
        let d = nth(1, ins);
        let off = nth(3, ins);
        let sm0 = if sm.is_none() {
            None
        } else {
            xa_be_x64_peep_al_del_slot_reg(d, xa_be_x64_peep_al_del_slot_overlap(off, 8, sm, None), None)
        };
        cons(cons(off, d), sm0)
    } else {
        let sd = xa_be_x64_up_safe_def(ins, op);
        if (sd == -1) {
            sm
        } else if (sd >= 0) {
            if sm.is_none() {
                None
            } else {
                xa_be_x64_peep_al_del_slot_reg(sd, sm, None)
            }
        } else {
            None
        }
    }
}

/// True when any instruction in `xs` escapes a frame address at or above `esc-lim` (0 rejects any `rbp`/`rsp` escape).
// local
fn xa_be_x64_up_esc_rbp_p(xs: Val, esc_lim: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let x = head(xs);
        let op = head(x);
        if (((op == 14) &&
                ((nth(2, x) == 4) ||
                    ((nth(2, x) == 5) && ((esc_lim >= 0) || (!(numberp(nth(3, x)))) || (nth(3, x) >= esc_lim))))) ||
            ((op == 148) && ((nth(2, x) == 5) || (nth(3, x) == 5) || (nth(2, x) == 4))) ||
            ((op == 1) &&
                (((nth(2, x) == 5) && (!(nth(1, x) == 4))) || ((nth(2, x) == 4) && (!(nth(1, x) == 5)))))) {
            true
        } else {
            xa_be_x64_up_esc_rbp_p(tail(xs), esc_lim)
        }
    }
}

/// Final single-pass microarch cleanup: dead `[rbp+off]` stores, dup const slots, slot->reg reload forward, copy-chain
/// break, branch-over-jmp inversion, fallthrough jmp deletion, and `cmp`/`test`+`jcc` macro-fusion adjacency.
// local
fn xa_be_x64_up_walk(xs: Val, smin: Val, ks: Val, sm: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if ((smin < 0) &&
            ((op == 142) || (op == 3)) &&
            (nth(1, ins) == 5) &&
            al_truthy(&({
                let off = nth(2, ins);
                if (off < -8) {
                    if (off >= smin) {
                        (if ((off & 7) == 0) { xa_be_x64_up_dead_rbp_st_p(off, r1, 16) } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                }
            }))) {
            xa_be_x64_up_walk(r1, smin, (if ks.is_none() { None } else { xa_be_x64_peep_al_del_slot_overlap(nth(2, ins), 8, ks, None) }), (if sm.is_none() { None } else { xa_be_x64_peep_al_del_slot_overlap(nth(2, ins), 8, sm, None) }), acc)
        } else if ((smin < 0) &&
            (op == 142) &&
            (nth(1, ins) == 5) &&
            (!ks.is_none()) &&
            al_truthy(&({
                let off = nth(2, ins);
                (
                    ((off == -8) || ((off < -8) && (off >= smin))) &&
                    (xa_be_x64_peep_al_get(off, ks) == nth(3, ins))
                )
            }))) {
            xa_be_x64_up_walk(r1, smin, ks, sm, acc)
        } else if ((smin < 0) &&
            (op == 2) &&
            (nth(2, ins) == 5) &&
            (nth(3, ins) < -8) &&
            (nth(3, ins) >= smin) &&
            (!(nth(1, ins) == 4)) &&
            (!(nth(1, ins) == 5)) &&
            (((!ks.is_none()) && numberp(xa_be_x64_peep_al_get(nth(3, ins), ks))) ||
                ((!sm.is_none()) && (!((xa_be_x64_peep_al_get(nth(3, ins), sm)).is_none()))))) {
            let d = nth(1, ins);
            let off = nth(3, ins);
            let kv = (if ks.is_none() { None } else { xa_be_x64_peep_al_get(off, ks) });
            let sr = (if numberp(kv) { None } else { xa_be_x64_peep_al_get(off, sm) });
            if numberp(kv) {
                xa_be_x64_up_walk(r1, smin, ks, (if sm.is_none() { None } else { xa_be_x64_peep_al_del_slot_reg(d, sm, None) }), cons(vec![4, d, kv], acc))
            } else if (sr == d) {
                xa_be_x64_up_walk(r1, smin, ks, sm, acc)
            } else {
                xa_be_x64_up_walk(r1, smin, ks, (if sm.is_none() { None } else { xa_be_x64_peep_al_del_slot_reg(d, sm, None) }), cons(vec![1, d, sr], acc))
            }
        } else if ((op == 1) &&
            (!(nth(1, ins) == 4)) &&
            (!(nth(1, ins) == 5)) &&
            (!(nth(2, ins) == 4)) &&
            (!(nth(2, ins) == 5)) &&
            (!(nth(1, ins) == nth(2, ins))) &&
            pairp(r1) &&
            (head(head(r1)) == 1) &&
            (nth(2, head(r1)) == nth(1, ins)) &&
            (!(nth(1, head(r1)) == 4)) &&
            (!(nth(1, head(r1)) == 5)) &&
            (!(nth(1, head(r1)) == nth(2, ins)))) {
            let m2 = vec![1, nth(1, head(r1)), nth(2, ins)];
            let sm1 = xa_be_x64_up_next_sm(m2, 1, smin, xa_be_x64_up_next_sm(ins, 1, smin, sm));
            xa_be_x64_up_walk(tail(r1), smin, ks, sm1, cons(m2, cons(ins, acc)))
        } else if (((op == 5) || (op == 6)) &&
            al_truthy(&(xa_be_x64_invertible_cc_p(nth(1, ins)))) &&
            pairp(r1) &&
            (head(head(r1)) == 7) &&
            al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(r1))))) &&
            pairp(tail(r1)) &&
            (head(head(tail(r1))) == 0) &&
            (nth(1, head(tail(r1))) == nth(2, ins))) {
            xa_be_x64_up_walk(tail(r1), smin, ks, sm, cons(vec![5, xa_be_x64_invert_cc(nth(1, ins)), nth(1, head(r1))], acc))
        } else if ((op == 7) && pairp(r1) && (head(head(r1)) == 0) && (nth(1, head(r1)) == nth(1, ins))) {
            xa_be_x64_up_walk(r1, smin, ks, sm, acc)
        } else if (pairp(r1) &&
            pairp(tail(r1)) &&
            ((head(head(tail(r1))) == 5) || (head(head(tail(r1))) == 6)) &&
            al_truthy(&(xa_be_x64_up_cmp_indep_p(ins, head(r1))))) {
            let ks1 = xa_be_x64_up_next_ks(head(r1), head(head(r1)), smin, ks, acc);
            let sm1 = xa_be_x64_up_next_sm(head(r1), head(head(r1)), smin, sm);
            xa_be_x64_up_walk(tail(tail(r1)), smin, ks1, sm1, cons(head(tail(r1)), cons(ins, cons(head(r1), acc))))
        } else {
            xa_be_x64_up_walk(r1, smin, xa_be_x64_up_next_ks(ins, op, smin, ks, acc), xa_be_x64_up_next_sm(ins, op, smin, sm), cons(ins, acc))
        }
    }
}

/// True when `xs` contains a `(23/24 r _); (5/6 "o" _); (1 _ r)` overflow-copy candidate (0-alloc prescan).
// local
fn xa_be_x64_ovf_has_jo_p(xs: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none() || tail(tail(xs)).is_none()) {
        None
    } else if al_truthy(&({
        let x = head(xs);
        let y = head(tail(xs));
        let z = nth(2, xs);
        (
            ((head(x) == 23) || (head(x) == 24)) &&
            (
                ((head(y) == 5) || (head(y) == 6)) &&
                ((nth(1, y) == "o") && ((head(z) == 1) && (nth(2, z) == nth(1, x))))
            )
        )
    })) {
        true
    } else {
        xa_be_x64_ovf_has_jo_p(tail(xs))
    }
}

/// True when caller-saved GPR `r` is proven dead along straight-line `xs` (clobbered, overwritten, or dead in `ret-mask` at `ret`).
// local
fn xa_be_x64_ovf_dead_p(r: Val, xs: Val, lt_m: Val, call_arity_m: Val, ret_mask: Val, fuel: i64) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        let rb = al_wrap((1 << (r & 63)));
        if ((op == 0) || (op == 51) || (op == 191)) {
            xa_be_x64_ovf_dead_p(r, tail(xs), lt_m, call_arity_m, ret_mask, al_wrap((fuel - 1)))
        } else if (op == 21) {
            ((ret_mask & rb) == 0)
        } else if (op == 9) {
            ((xa_be_x64_lv_call_use_mask(nth(1, ins), call_arity_m) & rb) == 0)
        } else if (((op == 7) || (op == 8)) && lt_m.contains_key(nth(1, ins))) {
            xa_be_x64_ovf_dead_p(r, lt_m.get(nth(1, ins)), lt_m, call_arity_m, ret_mask, al_wrap((fuel - 1)))
        } else if ((((op == 4) || (op == 15) || (op == 16) || (op == 70)) && (nth(1, ins) == r)) ||
            (((op == 27) || (op == 163)) && (nth(1, ins) == r) && (nth(2, ins) == r)) ||
            (((op == 1) ||
                    (op == 2) ||
                    (op == 14) ||
                    (op == 38) ||
                    (op == 135) ||
                    (op == 143) ||
                    (op == 245) ||
                    (op == 261)) &&
                (nth(1, ins) == r) &&
                (!(nth(2, ins) == r)))) {
            true
        } else if ((ins == vec![1, 4, 5]) ||
            (ins == vec![19, 5]) ||
            (ins == vec![150, 224, 0]) ||
            al_truthy(&({
                let mw = xa_be_x64_lv_straight_rw_mask(ins);
                ((mw >= 0) && ((mw & rb) == 0))
            }))) {
            xa_be_x64_ovf_dead_p(r, tail(xs), lt_m, call_arity_m, ret_mask, al_wrap((fuel - 1)))
        } else {
            None
        }
    }
}

/// Match `(1 r a); mid[0..6]; (23/24 r b); (5/6 "o" L_slow); (1 dst r)` where `dst` is `a` (or `b` for `add`) and `r` is
/// dead on all exits, returning `(list rev-mid new-alu undo-alu L_slow rest)` or nil.
// local
fn xa_be_x64_ovf_match(r: Val, a: Val, xs: Val, lt_m: Val, call_arity_m: Val, ret_mask: Val, fuel: i64, mid: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (((op == 23) || (op == 24)) &&
            (nth(1, ins) == r) &&
            pairp(r1) &&
            pairp(tail(r1)) &&
            al_truthy(&({
                let b = nth(2, ins);
                let jo = head(r1);
                let mv = head(tail(r1));
                if (!(b == r)) {
                    if (!(b == a)) {
                        if (!(b == 4)) {
                            if (!(b == 5)) {
                                if ((head(jo) == 5) || (head(jo) == 6)) {
                                    if (nth(1, jo) == "o") {
                                        if lt_m.contains_key(nth(2, jo)) {
                                            if (head(mv) == 1) {
                                                if (nth(2, mv) == r) {
                                                    {
                                                        let dst = nth(1, mv);
                                                        let lslow = nth(2, jo);
                                                        if ((dst == a) || ((op == 23) && (dst == b))) {
                                                            if al_truthy(&(xa_be_x64_ovf_dead_p(r, lt_m.get(lslow), lt_m, call_arity_m, ret_mask, 16))) {
                                                                if al_truthy(&(xa_be_x64_pp_flags_dead_p(lt_m.get(lslow), 16))) {
                                                                    xa_be_x64_ovf_dead_p(r, tail(tail(r1)), lt_m, call_arity_m, ret_mask, 16)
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
            }))) {
            let b = nth(2, ins);
            let jo = head(r1);
            let dst = nth(1, head(tail(r1)));
            let oth = (if (dst == a) { b } else { a });
            vec![
                mid,
                vec![op, dst, oth],
                vec![(if (op == 23) { 24 } else { 23 }), dst, oth],
                nth(2, jo),
                tail(tail(r1))
            ]
        } else if (fuel <= 0) {
            None
        } else if (((op == 5) || (op == 6)) &&
            lt_m.contains_key(nth(2, ins)) &&
            al_truthy(&(xa_be_x64_ovf_dead_p(r, lt_m.get(nth(2, ins)), lt_m, call_arity_m, ret_mask, 16)))) {
            xa_be_x64_ovf_match(r, a, r1, lt_m, call_arity_m, ret_mask, al_wrap((fuel - 1)), cons(ins, mid))
        } else if ((((op == 1) ||
                    (op == 4) ||
                    (op == 14) ||
                    (op == 25) ||
                    (op == 26) ||
                    (op == 27) ||
                    (op == 31) ||
                    (op == 32) ||
                    (op == 33)) &&
                (!(nth(1, ins) == r)) &&
                (!(nth(1, ins) == a)) &&
                ((op == 4) || (op == 31) || (op == 32) || (op == 33) || (!(nth(2, ins) == r)))) ||
            (((op == 10) || (op == 13)) && (!(nth(1, ins) == r))) ||
            (((op == 22) || (op == 28) || (op == 263)) && (!(nth(1, ins) == r)) && (!(nth(2, ins) == r)))) {
            xa_be_x64_ovf_match(r, a, r1, lt_m, call_arity_m, ret_mask, al_wrap((fuel - 1)), cons(ins, mid))
        } else {
            None
        }
    }
}

/// Walk `xs` rewriting checked `add`/`sub`+`jo`+`mov` sequences in place with cold 2-insn undo stubs appended at the tail.
// local
fn xa_be_x64_ovf_walk(xs: Val, lt_m: Val, call_arity_m: Val, ret_mask: Val, pfx: Val, nx: Val, acc: Val, stubs: Val) -> Val {
    if xs.is_none() {
        if stubs.is_none() {
            reverse(acc)
        } else {
            xa_rev_prepend(acc, reverse(stubs))
        }
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 1) &&
            al_truthy(&({
                let r = nth(1, ins);
                let a = nth(2, ins);
                ((!(r == a)) && (((61496 & al_wrap((1 << (r & 63)))) == 0) && ((!(a == 4)) && (!(a == 5)))))
            }))) {
            let m = xa_be_x64_ovf_match(nth(1, ins), nth(2, ins), tail(xs), lt_m, call_arity_m, ret_mask, 6, None);
            if m.is_none() {
                xa_be_x64_ovf_walk(tail(xs), lt_m, call_arity_m, ret_mask, pfx, nx, cons(ins, acc), stubs)
            } else {
                let ulbl = concat(pfx, nx.to_string());
                xa_be_x64_ovf_walk(nth(4, m), lt_m, call_arity_m, ret_mask, pfx, al_wrap((nx + 1)), cons(vec![5, "o", ulbl], cons(nth(1, m), xa_append_fast(nth(0, m), acc))), cons(vec![7, nth(3, m)], cons(nth(2, m), cons(vec![0, ulbl], stubs))))
            }
        } else {
            xa_be_x64_ovf_walk(tail(xs), lt_m, call_arity_m, ret_mask, pfx, nx, cons(ins, acc), stubs)
        }
    }
}

/// True when IR `xs` writes or reads TC MV lanes (`gs:[216]`/`gs:[224]`), matching `xa-be-x64-lv-split`.
// local
fn xa_be_x64_ovf_has_mv_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (((op == 71) && ((nth(1, ins) == 216) || (nth(1, ins) == 224))) ||
            ((op == 70) && (nth(2, ins) == 224))) {
            true
        } else {
            xa_be_x64_ovf_has_mv_p(tail(xs))
        }
    }
}

/// Collapse checked fixnum `add`/`sub` copy-around-overflow (`mov t,a; ...; add/sub t,b; jo L; mov dst,t`) into
/// in-place `add/sub dst,other; jo L_undo` with a cold 2-insn exact modular undo stub `(sub/add dst,other; jmp L)`.
pub fn xa_be_x64_ovf_undo(ir: Val, call_arity_m: Val, mv_ret_p: Val) -> Val {
    if (ir.is_none() ||
        (!(head(head(ir)) == 0)) ||
        (!(stringp(nth(1, head(ir))))) ||
        (!al_truthy(&(xa_be_x64_ovf_has_jo_p(ir))))) {
        ir
    } else {
        let rm = if (al_truthy(&(mv_ret_p)) || al_truthy(&(xa_be_x64_ovf_has_mv_p(ir)))) {
            61759
        } else {
            61497
        };
        xa_be_x64_ovf_walk(ir, xa_be_x64_pp_lbl_tails(ir, HashMap::new()), call_arity_m, rm, concat(".Lovf_", nth(1, head(ir)), "_"), 0, None, None)
    }
}

/// Run final microarchitectural polish over a compiled x86-64 function IR (guarded or raw).
pub fn xa_be_x64_uarch_post(ir: Val, fr: Val, has_fp_get_p: Val) -> Val {
    if ir.is_none() {
        ir
    } else {
        let ct = ((!xa_be_x64_fr_counted_p(fr).is_none()) && (!(xa_be_x64_fr_counted_p(fr) == 0)));
        let al_p = (xa_be_x64_fr_alloca_base(fr) < 0);
        let st_top = (if al_truthy(&(ct)) { al_wrap((-8 - al_wrap((8 * xa_be_x64_fr_stage_start(fr))))) } else { 0 });
        let esc_lim = (if al_truthy(&(has_fp_get_p)) { 0 } else { (if al_truthy(&(ct)) { (if al_truthy(&(al_p)) { xa_air_ra_max2(st_top, xa_be_x64_fr_tmp3(fr)) } else { st_top }) } else { (if al_truthy(&(al_p)) { xa_be_x64_fr_tmp3(fr) } else { 0 }) }) });
        let smin = (if al_truthy(&(has_fp_get_p)) { 0 } else { (if (!(al_truthy(&(xa_be_x64_up_esc_rbp_p(ir, 0))))) { (if al_truthy(&(al_p)) { xa_be_x64_fr_tmp3(fr) } else { -1000000000 }) } else { (if ((esc_lim < 0) && (!(al_truthy(&(xa_be_x64_up_esc_rbp_p(ir, esc_lim)))))) { esc_lim } else { 0 }) }) });
        xa_be_x64_up_walk(ir, smin, None, None, None)
    }
}

