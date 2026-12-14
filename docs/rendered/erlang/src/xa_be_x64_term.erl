% [Alien pure view (erlang) | 132 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_x64_bref_var_pairs/6, xa_be_x64_pairs_have_ymm_p/1, xa_be_x64_pairs_widen/2, xa_be_x64_bref_edge_movs/3, xa_be_x64_const_edge_args/7, xa_be_x64_edge_has_const_p/1, xa_be_x64_bref_has_copies_p/3, xa_be_x64_emit_edge_copies_movs/5, xa_be_x64_emit_edge_copies/5, xa_be_x64_emit_jump_to_bref/6, xa_be_x64_load_imm_typed_args/6, xa_be_x64_ret_gpr_count/2, xa_be_x64_partition_ret_args/5, xa_be_x64_typed_reg_pairs/7, xa_be_x64_store_mv_extra_typed/7, xa_be_x64_insts_has_ext_raw_p/3, xa_be_x64_blks_has_ext_raw_p/3, xa_be_x64_fn_no_tc_p/1, xa_be_x64_emit_ret/4, xa_be_x64_store_mv_extra/8, xa_be_x64_mv_reg_pairs_typed/7, xa_be_x64_emit_mv_fwd_epilogue/2, xa_be_x64_retguard_code/1, xa_be_x64_emit_tailcall_clo/5, xa_be_x64_emit_switch_arms/9, xa_be_x64_jtbl_collect_arms/7, xa_be_x64_alloc_jtbl_blk_lbls_loop/3, xa_be_x64_scan_jtbl_targets/8, xa_be_x64_alloc_jtbl_blk_lbls/6, xa_be_x64_jtbl_prep_arms/7, xa_be_x64_emit_jtbl_data/5, xa_be_x64_emit_jtbl_tramps/5, xa_be_x64_emit_switch_jtbl/6, xa_be_x64_emit_switch_jtbl_tmp/15, xa_be_x64_switch_masked_p/4, xa_be_x64_switch_masked_loop/4, xa_be_x64_invert_cc/1, xa_be_x64_emit_cold_edge_stub/7, xa_be_x64_emit_cc_br/8, xa_be_x64_emit_fcmp2_br/8, xa_be_x64_use_cnt/2, xa_be_x64_count_fn_uses/4, xa_be_x64_bref_var_count_loop/3, xa_be_x64_bref_subst_safe_loop/3, xa_be_x64_bref_subst_safe_p/4, xa_be_x64_bref_subst_args/4, xa_be_x64_bref_subst/3, xa_be_x64_low_mask_p/1, xa_be_x64_and_tag_info/3, xa_be_x64_and_test_info/6, xa_be_x64_fusible_br_kind/7, xa_be_x64_fusible_br_p/4, xa_be_x64_lower_fused_and_br/8, xa_be_x64_wr_test_info/3, xa_be_x64_lower_fused_wr_br/8, xa_be_x64_lower_fused_br/7, xa_be_x64_fn_has_handler_p/3, xa_be_x64_emit_nil_gc_range/3, xa_be_x64_emit_trap_call/3, xa_be_x64_emit_trap_call_cold/3, xa_be_x64_trap_label/1, xa_be_x64_lower_term/6, xa_be_x64_lower_term_tailcall_rt/8, xa_be_x64_lower_term_catch_ret/6, xa_be_x64_lower_term_trap/7, xa_be_x64_collect_handler_params/7, xa_be_x64_emit_handler_entry/3, xa_be_x64_fusible_load_ext_kind/3, xa_be_x64_try_cmp_select/4, xa_be_x64_try_sib_mem_tail/10, xa_be_x64_emit_mul_wide/10, xa_be_x64_try_mul_mulh/4, xa_be_x64_lower_blk_insts/7, xa_be_x64_try_rotate/6, xa_be_x64_try_vload_widen/4, xa_be_x64_bool_join_info/3, xa_be_x64_build_bool_joins/5, xa_be_x64_resolve_bref/3, xa_be_x64_norm_term_bjoin/2, xa_be_x64_lower_blks_loop/4, xa_be_x64_partition_cold_order_ex/5, xa_be_x64_partition_cold_order/4, xa_be_x64_reserve_blk_lbls/2, xa_be_x64_block_label/2, xa_be_x64_chk_reg_p/1, xa_be_x64_chk_cc_p/1, xa_be_x64_chk_one_inst/3, xa_be_x64_chk_one_inst_ext/4, xa_be_x64_chk_neg_rbp_p/1, xa_be_x64_ir_uses_neg_rbp_p/1, xa_be_x64_chk_guard_at_p/2, xa_be_x64_chk_scan_loop/11, xa_be_x64_chk_local_refs/3, xa_be_x64_check_ir_full/5, xa_be_x64_check_ir_opts/4, xa_be_x64_ir_first_pushi/1, xa_be_x64_check_ir/3, xa_be_x64_ovf_undo/3, xa_be_x64_uarch_post/3]).

%% Collect (dst-param-loc . src-arg-loc) parallel-copy pairs for variable arguments on a block edge; 32-byte vector
%% params move as "ymmN" register pairs (all 256 bits), never through 16-byte slots.
xa_be_x64_bref_var_pairs(Bparams, ArgOps, Vmap, LocMap, VrepM, Acc) ->
    case ((Bparams =:= nil orelse Bparams =:= []) orelse (ArgOps =:= nil orelse ArgOps =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Bparams),
            Aop = al_car(ArgOps),
            Dvid = case (xa_air_v_op_tag(Aop) =:= var) of
                true -> xa_air_ra_vmap_get(Vmap, xa_air_v_param_name(P));
                false -> nil
            end,
            Svid = case (Dvid =:= nil orelse Dvid =:= []) of
                true -> nil;
                false -> xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(Aop))
            end,
            Dloc = case (Svid =:= nil orelse Svid =:= []) of
                true -> nil;
                false -> maps:get(Dvid, LocMap, nil)
            end,
            Sloc = case (Dloc =:= nil orelse Dloc =:= []) of
                true -> nil;
                false -> maps:get(Svid, LocMap, nil)
            end,
            Acc1 = case (Sloc =:= nil orelse Sloc =:= []) of
                true -> Acc;
                false -> case (xa_be_x64_v_bytes(xa_air_v_param_type(P)) > 16) of
                    true -> al_cons(al_cons(xa_be_x64_ymm_loc(Dloc), xa_be_x64_ymm_loc(Sloc)), Acc);
                    false -> al_cons(al_cons(xa_air_ra_parcopy_tag_loc(Dvid, Dloc, VrepM), xa_air_ra_parcopy_tag_loc(Svid, Sloc, VrepM)), Acc)
                end
            end,
            xa_be_x64_bref_var_pairs(al_cdr(Bparams), al_cdr(ArgOps), Vmap, LocMap, VrepM, Acc1)
    end.

%% Whether any edge-copy pair moves a 256-bit "ymmN" register location.
xa_be_x64_pairs_have_ymm_p(Pairs) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> nil;
        false -> case ((xa_be_x64_ymm_id(al_car(al_car(Pairs))) >= 0) orelse
            (xa_be_x64_ymm_id(al_cdr(al_car(Pairs))) >= 0)) of
            true -> true;
            false -> xa_be_x64_pairs_have_ymm_p(al_cdr(Pairs))
        end
    end.

%% Rename every "xmmN" register location of an edge holding a 256-bit copy to "ymmN" so parallel-copy moves all 256 bits.
xa_be_x64_pairs_widen(Pairs, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Pairs),
            D = al_car(P),
            S = al_cdr(P),
            D1 = case (xa_be_x64_xmm_id(D) >= 0) of
                true -> ("ymm" ++ al_str(xa_be_x64_xmm_id(D)));
                false -> D
            end,
            S1 = case (xa_be_x64_xmm_id(S) >= 0) of
                true -> ("ymm" ++ al_str(xa_be_x64_xmm_id(S)));
                false -> S
            end,
            xa_be_x64_pairs_widen(al_cdr(Pairs), al_cons(al_cons(D1, S1), Acc))
    end.

%% Resolve SSA block-argument variable transfers on an outgoing edge into a cycle-free move list
%% (fast-pathing 0/1-move non-SIMD edges to skip YMM widening and full parallel-copy cycle resolution).
xa_be_x64_bref_edge_movs(Bref, AirFn, Ctx) ->
    Bargs = xa_air_v_op_arg2(Bref),
    case (Bargs =:= nil orelse Bargs =:= []) of
        true -> nil;
        false ->
            Fr = al_at(Ctx, 4),
            Dblk = xa_air_v_blk_at(xa_air_fn_blocks(AirFn), maps:get(xa_air_v_op_arg1(Bref), al_at(Ctx, 7), nil)),
            Pairs0 = xa_be_x64_bref_var_pairs(
                xa_air_blk_params(Dblk),
                Bargs,
                al_at(Ctx, 3),
                al_at(Ctx, 2),
                xa_be_x64_fr_vrep_m(Fr),
                nil
            ),
            case (Pairs0 =:= nil orelse Pairs0 =:= []) of
                true -> nil;
                false ->
                    Pairs = case (al_truthy(xa_be_x64_fr_has_simd(Fr)) andalso al_truthy(xa_be_x64_pairs_have_ymm_p(Pairs0))) of
                        true -> xa_be_x64_pairs_widen(Pairs0, nil);
                        false -> Pairs0
                    end,
                    case al_null(al_cdr(Pairs)) of
                        true ->
                            D = al_car(al_car(Pairs)),
                            S = al_cdr(al_car(Pairs)),
                            case (D =:= S) of
                                true -> nil;
                                false -> [[mov, D, S]]
                            end;
                        false ->
                            Movs = xa_be_x64_resolve_parcopy_fr(Pairs, Fr),
                            case ((is_list(Movs) andalso Movs =/= []) andalso (al_car(Movs) =:= err)) of
                                true -> error(("Edge parcopy error: " ++ al_nth(1, Movs)));
                                false -> Movs
                            end
                    end
            end
    end.

%% Materialize constant block arguments into their target block-parameter locations on an outgoing edge.
xa_be_x64_const_edge_args(Bparams, ArgOps, LocMap, Vmap, Fr, DataMap, St) ->
    case ((Bparams =:= nil orelse Bparams =:= []) orelse (ArgOps =:= nil orelse ArgOps =:= [])) of
        true -> St;
        false ->
            P = al_car(Bparams),
            Aop = al_car(ArgOps),
            xa_be_x64_const_edge_args(
                al_cdr(Bparams),
                al_cdr(ArgOps),
                LocMap,
                Vmap,
                Fr,
                DataMap,
                case (xa_air_v_op_tag(Aop) =:= var) of
                    true -> St;
                    false ->
                        xa_be_x64_move_op_to_xloc(
                            xa_be_x64_vreg_loc(xa_air_v_param_name(P), LocMap, Vmap, Fr),
                            Aop,
                            LocMap,
                            Vmap,
                            Fr,
                            xa_air_v_type_is_p(xa_air_v_param_type(P), "val"),
                            DataMap,
                            St
                        )
                end
            )
    end.

%% Return true if a block reference passes any non-variable (constant) edge argument.
xa_be_x64_edge_has_const_p(ArgOps) ->
    case (ArgOps =:= nil orelse ArgOps =:= []) of
        true -> nil;
        false -> case (not (xa_air_v_op_tag(al_car(ArgOps)) =:= var)) of
            true -> true;
            false -> xa_be_x64_edge_has_const_p(al_cdr(ArgOps))
        end
    end.

%% Check whether branching to a block reference requires emitting any variable/constant edge copies or loop-header GC scrubs.
xa_be_x64_bref_has_copies_p(Bref, AirFn, Ctx) ->
    Bargs = xa_air_v_op_arg2(Bref),
    case case (not (Bargs =:= nil orelse Bargs =:= [])) of
        true ->
            case xa_be_x64_edge_has_const_p(Bargs) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    al_pairp(xa_be_x64_bref_edge_movs(Bref, AirFn, Ctx))
            end;
        false -> nil
    end of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            al_pairp(xa_be_x64_backedge_scrub_locs(Bref, AirFn, Ctx))
    end.

%% Emit pre-resolved variable parcopy moves, constant argument materializations, and loop-header dead GC-slot scrubs.
xa_be_x64_emit_edge_copies_movs(Movs, Bref, AirFn, Ctx, St) ->
    Bargs = xa_air_v_op_arg2(Bref),
    Slocs = xa_be_x64_backedge_scrub_locs(Bref, AirFn, Ctx),
    Fr = al_at(Ctx, 4),
    St1 = case (Movs =:= nil orelse Movs =:= []) of
        true -> St;
        false -> xa_be_x64_emit_parcopy_movs(Movs, Fr, St)
    end,
    St2 = case (Bargs =:= nil orelse Bargs =:= []) of
        true -> St1;
        false ->
            Dblk = xa_air_v_blk_at(xa_air_fn_blocks(AirFn), maps:get(xa_air_v_op_arg1(Bref), al_at(Ctx, 7), nil)),
            xa_be_x64_const_edge_args(
                xa_air_blk_params(Dblk),
                Bargs,
                al_at(Ctx, 2),
                al_at(Ctx, 3),
                Fr,
                al_at(Ctx, 1),
                St1
            )
    end,
    case (Slocs =:= nil orelse Slocs =:= []) of
        true -> St2;
        false -> xa_be_x64_emit_scrub_list(Slocs, Fr, St2)
    end.

%% Resolve and emit all variable/constant SSA block-argument transfers and loop-header GC scrubs for one CFG edge.
xa_be_x64_emit_edge_copies(SrcBid, Bref, AirFn, Ctx, St) ->
    xa_be_x64_emit_edge_copies_movs(xa_be_x64_bref_edge_movs(Bref, AirFn, Ctx), Bref, AirFn, Ctx, St).

%% Emit edge copies for a block reference and jump to its label unless it falls through to next-bid.
xa_be_x64_emit_jump_to_bref(SrcBid, Bref0, NextBid, AirFn, Ctx, St) ->
    BjoinM = al_at(Ctx, 9),
    Bref = case (BjoinM =:= nil orelse BjoinM =:= []) of
        true -> Bref0;
        false -> xa_be_x64_resolve_bref(Bref0, BjoinM, 6)
    end,
    DstBid = maps:get(xa_air_v_op_arg1(Bref), al_at(Ctx, 7), nil),
    St1 = xa_be_x64_emit_edge_copies(SrcBid, Bref, AirFn, Ctx, St),
    case ((not (NextBid =:= nil orelse NextBid =:= [])) andalso (DstBid =:= NextBid)) of
        true -> St1;
        false -> xa_be_x64_emit([7, xa_be_x64_block_label(al_at(Ctx, 6), DstBid)], St1)
    end.

%% Materialize immediate arguments (with per-item boxing and f32/f64 typing) into target GPR/XMM regs.
xa_be_x64_load_imm_typed_args(Items, LocMap, Vmap, Fr, DataMap, St) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> St;
        false ->
            It = al_car(Items),
            Rname = al_nth(0, It),
            Op = al_nth(1, It),
            BoxP = al_nth(2, It),
            Ety = al_nth(3, It),
            Gid = xa_be_x64_gpr_id(Rname),
            case (Gid >= 0) of
                true ->
                    xa_be_x64_load_imm_typed_args(
                        al_cdr(Items),
                        LocMap,
                        Vmap,
                        Fr,
                        DataMap,
                        xa_be_x64_load_const_reg(Op, Gid, BoxP, DataMap, St)
                    );
                false ->
                    Xid = xa_be_x64_xmm_id(Rname),
                    xa_be_x64_load_imm_typed_args(
                        al_cdr(Items),
                        LocMap,
                        Vmap,
                        Fr,
                        DataMap,
                        xa_be_x64_load_op_xmm_typed(Op, Ety, Xid, LocMap, Vmap, Fr, DataMap, St)
                    )
            end
    end.

%% Split `ret` operands into GPR return items and FP/SIMD return items while preserving vector types.
%% Count GPR return lanes of `rets` (FP/SIMD reps return in XMM regs), matching `xa-be-x64-partition-ret-args`.
xa_be_x64_ret_gpr_count(Rets, N) ->
    case (Rets =:= nil orelse Rets =:= []) of
        true -> N;
        false ->
            R0 = al_car(Rets),
            Rty = case (R0 =:= nil orelse R0 =:= []) of
                true -> "val";
                false -> case (is_list(R0) andalso R0 =/= []) of
                    true -> R0;
                    false -> al_str(R0)
                end
            end,
            Rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(Rty)),
            xa_be_x64_ret_gpr_count(
                al_cdr(Rets),
                case ((Rk =:= fp) orelse (Rk =:= simd)) of
                    true -> N;
                    false -> al_wrap((N + 1))
                end
            )
    end.

xa_be_x64_partition_ret_args(Args, Rets, Valtbl, Gacc, Facc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(lists:reverse(Gacc), lists:reverse(Facc));
        false ->
            Op = al_car(Args),
            Rty0 = case (is_list(Rets) andalso Rets =/= []) of
                true -> al_car(Rets);
                false -> xa_air_v_op_type(Op, Valtbl)
            end,
            Rty = case (Rty0 =:= nil orelse Rty0 =:= []) of
                true -> nil;
                false -> case (is_list(Rty0) andalso Rty0 =/= []) of
                    true -> Rty0;
                    false -> al_str(Rty0)
                end
            end,
            Rk = xa_air_ra_rep_kind(
                xa_air_ra_norm_rep(
                    case (Rty =:= nil orelse Rty =:= []) of
                        true -> "val";
                        false -> Rty
                    end
                )
            ),
            FpOrSimd = ((Rk =:= fp) orelse (Rk =:= simd)),
            Item = al_cons(Op, Rty),
            Nrets = case (is_list(Rets) andalso Rets =/= []) of
                true -> al_cdr(Rets);
                false -> nil
            end,
            case al_truthy(FpOrSimd) of
                true -> xa_be_x64_partition_ret_args(al_cdr(Args), Nrets, Valtbl, Gacc, al_cons(Item, Facc));
                false -> xa_be_x64_partition_ret_args(al_cdr(Args), Nrets, Valtbl, al_cons(Item, Gacc), Facc)
            end
    end.

%% Separate typed operands into register parcopy pairs (for vregs) and immediate load descriptors.
xa_be_x64_typed_reg_pairs(Items, Regs, RkSimdP, Vmap, LocMap, RegAcc, ImmAcc) ->
    case ((Items =:= nil orelse Items =:= []) orelse (Regs =:= nil orelse Regs =:= [])) of
        true -> al_cons(lists:reverse(RegAcc), lists:reverse(ImmAcc));
        false ->
            It = al_car(Items),
            Op = al_car(It),
            Rty = al_cdr(It),
            Rname = al_car(Regs),
            Rk = xa_air_ra_rep_kind(
                xa_air_ra_norm_rep(
                    case (Rty =:= nil orelse Rty =:= []) of
                        true -> "val";
                        false -> Rty
                    end
                )
            ),
            SimdP = case al_truthy(RkSimdP) of true -> (Rk =:= simd); false -> nil end,
            BoxP = (al_str(Rty) =:= "val"),
            case (xa_air_v_op_tag(Op) =:= var) of
                true ->
                    Loc0 = maps:get(xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(Op)), LocMap, nil),
                    Loc = case (al_truthy(SimdP) andalso al_truthy(xa_air_ra_raw_slot_p(Loc0))) of
                        true -> ['simd-slot', al_nth(1, Loc0)];
                        false -> Loc0
                    end,
                    xa_be_x64_typed_reg_pairs(
                        al_cdr(Items),
                        al_cdr(Regs),
                        RkSimdP,
                        Vmap,
                        LocMap,
                        al_cons(al_cons(Rname, Loc), RegAcc),
                        ImmAcc
                    );
                false ->
                    xa_be_x64_typed_reg_pairs(
                        al_cdr(Items),
                        al_cdr(Regs),
                        RkSimdP,
                        Vmap,
                        LocMap,
                        RegAcc,
                        al_cons([Rname, Op, BoxP, Rty], ImmAcc)
                    )
            end
    end.

%% Store multi-value GPR return values at indices 4..7 into thread-context mv-roots (gs:[232..256]).
xa_be_x64_store_mv_extra_typed(Items, Idx, LocMap, Vmap, Fr, DataMap, St) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> St;
        false -> case (Idx < 4) of
            true -> xa_be_x64_store_mv_extra_typed(al_cdr(Items), al_wrap((Idx + 1)), LocMap, Vmap, Fr, DataMap, St);
            false -> case (not al_truthy(xa_be_x64_mv_off_ok_p(Idx))) of
                true -> error(("x64 MV return overflow: mv-roots max 4 qwords (TC 232..263), got idx " ++ al_str(Idx)));
                false -> It = al_car(Items),
                Op = al_car(It),
                BoxP = (al_str(al_cdr(It)) =:= "val"),
                GsOff = al_wrap((232 + al_wrap((8 * al_wrap((Idx - 4)))))),
                xa_be_x64_store_mv_extra_typed(
                    al_cdr(Items),
                    al_wrap((Idx + 1)),
                    LocMap,
                    Vmap,
                    Fr,
                    DataMap,
                    begin
                        _Th1 = St,
                        _Th2 = xa_be_x64_load_op_gpr(Op, 11, LocMap, Vmap, Fr, BoxP, DataMap, _Th1),
                        xa_be_x64_emit([71, GsOff, 11], _Th2)
                    end
                )
            end
        end
    end.

%% Check whether an AIR-L function is a host-ABI no-TC routine (explicit `no-tc` attr or `noguard` containing `call.ext.raw`),
%% so `ret` omits the `gs:[224] = 0` multi-value marker clear that would fault on host `gs:`.
xa_be_x64_insts_has_ext_raw_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case (al_str(xa_air_inst_op(xa_air_v_inst_at(Insts, I))) =:= "call.ext.raw") of
            true -> true;
            false -> xa_be_x64_insts_has_ext_raw_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% Scan blocks of air-fn for any call.ext.raw instruction.
xa_be_x64_blks_has_ext_raw_p(Blks, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, I)),
            case al_truthy(xa_be_x64_insts_has_ext_raw_p(Insts, 0, xa_air_v_ninsts(Insts))) of
                true -> true;
                false -> xa_be_x64_blks_has_ext_raw_p(Blks, al_wrap((I + 1)), N)
            end
    end.

%% Return true when air-fn executes on host gs: without an Alien TC (suppresses gs:[224] MV clear on ret).
xa_be_x64_fn_no_tc_p(AirFn) ->
    Attrs = xa_air_fn_attrs(AirFn),
    case xa_air_v_has_attr_p(Attrs, "no-tc") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xa_air_v_has_attr_p(Attrs, "noguard")) of
                true ->
                    begin
                        Blks = xa_air_fn_blocks(AirFn),
                        xa_be_x64_blks_has_ext_raw_p(Blks, 0, xa_air_v_nblks(Blks))
                    end;
                false -> nil
            end
    end.

%% Emit a function `ret` terminator, placing scalar/FP return values in ABI registers and spilling multi-value
%% returns >4 into thread-context `mv-roots` (gs:[232..256]).
xa_be_x64_emit_ret(Args, AirFn, Ctx, St) ->
    Fr = al_at(Ctx, 4),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    DataMap = al_at(Ctx, 1),
    Valtbl = xa_air_fn_valtbl(AirFn),
    NoTcP = xa_be_x64_fn_no_tc_p(AirFn),
    RawMvP = xa_air_int_fn_raw_mv_p(AirFn),
    Win64P = case (al_len(Ctx) > 13) of
        true ->
            case (not al_null(al_at(Ctx, 13))) of
                true ->
                    xa_tgt_win64_abi_p(al_at(Ctx, 13));
                false -> nil
            end;
        false -> nil
    end,
    Part = xa_be_x64_partition_ret_args(Args, xa_air_fn_rets(AirFn), Valtbl, nil, nil),
    GprItems = al_car(Part),
    FpItems = al_cdr(Part),
    Nf = xa_list_len(FpItems),
    Ng = xa_list_len(GprItems),
    _FpChk = case (al_truthy(RawMvP) andalso
        ((Nf > xa_be_x64_raw_mv_fp_limit(Win64P)) orelse (Ng > 4) orelse (al_wrap((Ng + Nf)) > 8))) of
        true -> error(("x64 raw-mv ret overflow: ng=" ++ (al_str(Ng) ++ (" nf=" ++ al_str(Nf)))));
        false -> case (not al_truthy(xa_be_x64_fp_ret_count_ok_p(Nf))) of
            true -> error(("x64 ret FP overflow: max 8 FP/SIMD return regs, got " ++ al_str(Nf)));
            false -> nil
        end
    end,
    Tfp = ["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7"],
    FpSp = case (FpItems =:= nil orelse FpItems =:= []) of
        true -> [nil];
        false -> xa_be_x64_typed_reg_pairs(FpItems, Tfp, true, Vmap, LocMap, nil, nil)
    end,
    FpMovs = case al_null(al_car(FpSp)) of
        true -> nil;
        false -> xa_air_ra_resolve_parcopy(al_car(FpSp), "r11")
    end,
    StFp = case ((is_list(FpMovs) andalso FpMovs =/= []) andalso (al_car(FpMovs) =:= err)) of
        true -> error(("Ret FP parcopy error: " ++ al_nth(1, FpMovs)));
        false ->
            _Th1 = St,
            _Th2 = xa_be_x64_emit_parcopy_movs(FpMovs, Fr, _Th1),
            xa_be_x64_load_imm_typed_args(al_cdr(FpSp), LocMap, Vmap, Fr, DataMap, _Th2)
    end,
    case (Ng =:= 0) of
        true -> St1 = xa_be_x64_emit([4, 0, 7], StFp),
        _Th1_1 = case (al_truthy(NoTcP) orelse al_truthy(RawMvP)) of
            true -> St1;
            false -> xa_be_x64_emit([150, 224, 0], St1)
        end,
        _Th2_1 = xa_be_x64_emit_prof_exit(Fr, _Th1_1),
        _Th3 = xa_be_x64_emit_epilogue(Fr, _Th2_1),
        xa_be_x64_emit([21], _Th3);
        false -> case (Ng =:= 1) of
            true -> It0 = al_car(GprItems),
            A0 = al_car(It0),
            Box0 = (al_str(al_cdr(It0)) =:= "val"),
            St1_1 = xa_be_x64_load_op_gpr(A0, 0, LocMap, Vmap, Fr, Box0, DataMap, StFp),
            _Th1_2 = case (al_truthy(NoTcP) orelse al_truthy(RawMvP)) of
                true -> St1_1;
                false -> xa_be_x64_emit([150, 224, 0], St1_1)
            end,
            _Th2_2 = xa_be_x64_emit_prof_exit(Fr, _Th1_2),
            _Th3_1 = xa_be_x64_emit_epilogue(Fr, _Th2_2),
            xa_be_x64_emit([21], _Th3_1);
            false -> St1_2 = case al_truthy(RawMvP) of
                true -> StFp;
                false -> xa_be_x64_store_mv_extra_typed(GprItems, 0, LocMap, Vmap, Fr, DataMap, StFp)
            end,
            MvPairs = xa_be_x64_typed_reg_pairs(GprItems, ["rax", "rdx", "rcx", "r8"], nil, Vmap, LocMap, nil, nil),
            RegPairs = al_car(MvPairs),
            ImmItems = al_cdr(MvPairs),
            Movs = case (RegPairs =:= nil orelse RegPairs =:= []) of
                true -> nil;
                false -> xa_air_ra_resolve_parcopy(RegPairs, "r11")
            end,
            St2 = case ((is_list(Movs) andalso Movs =/= []) andalso (al_car(Movs) =:= err)) of
                true -> error(("Ret MV parcopy error: " ++ al_nth(1, Movs)));
                false -> xa_be_x64_emit_parcopy_movs(Movs, Fr, St1_2)
            end,
            St3 = xa_be_x64_load_imm_typed_args(ImmItems, LocMap, Vmap, Fr, DataMap, St2),
            FramelessP = xa_be_x64_fr_frameless_p(Fr),
            St4 = case (al_truthy(NoTcP) orelse al_truthy(RawMvP)) of
                true -> St3;
                false ->
                    _Th1_3 = St3,
                    _Th2_3 = xa_be_x64_emit([4, 11, Ng], _Th1_3),
                    _Th3_2 = xa_be_x64_emit([71, 216, 11], _Th2_3),
                    _Th4 = xa_be_x64_emit(
                        case al_truthy(FramelessP) of
                            true -> [14, 11, 4, 8];
                            false -> [14, 11, 5, 16]
                        end,
                        _Th3_2
                    ),
                    xa_be_x64_emit([71, 224, 11], _Th4)
            end,
            _Th1_4 = St4,
            _Th2_4 = xa_be_x64_emit_prof_exit(Fr, _Th1_4),
            _Th3_3 = xa_be_x64_emit_epilogue(Fr, _Th2_4),
            xa_be_x64_emit([21], _Th3_3)
        end
    end.

%% Store extra multi-value catch-ret operands (index >= 4) into thread-context mv-roots (gs:[232..256]).
xa_be_x64_store_mv_extra(Args, Idx, BoxP, LocMap, Vmap, Fr, DataMap, St) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> St;
        false -> case (Idx < 4) of
            true -> xa_be_x64_store_mv_extra(al_cdr(Args), al_wrap((Idx + 1)), BoxP, LocMap, Vmap, Fr, DataMap, St);
            false -> case (not al_truthy(xa_be_x64_mv_off_ok_p(Idx))) of
                true -> error(("x64 MV catch-ret overflow: mv-roots max 4 qwords (TC 232..263), got idx " ++ al_str(Idx)));
                false -> GsOff = al_wrap((232 + al_wrap((8 * al_wrap((Idx - 4)))))),
                xa_be_x64_store_mv_extra(
                    al_cdr(Args),
                    al_wrap((Idx + 1)),
                    BoxP,
                    LocMap,
                    Vmap,
                    Fr,
                    DataMap,
                    begin
                        _Th1 = St,
                        _Th2 = xa_be_x64_load_op_gpr(al_car(Args), 11, LocMap, Vmap, Fr, BoxP, DataMap, _Th1),
                        xa_be_x64_emit([71, GsOff, 11], _Th2)
                    end
                )
            end
        end
    end.

%% Partition operands for MV catch-ret or l.sys into fixed-register parcopy pairs and immediate items.
xa_be_x64_mv_reg_pairs_typed(Args, Regs, BoxP, LocMap, Vmap, RegAcc, ImmAcc) ->
    case ((Args =:= nil orelse Args =:= []) orelse (Regs =:= nil orelse Regs =:= [])) of
        true -> al_cons(lists:reverse(RegAcc), lists:reverse(ImmAcc));
        false ->
            Op = al_car(Args),
            Rname = al_car(Regs),
            case (xa_air_v_op_tag(Op) =:= var) of
                true ->
                    Loc = maps:get(xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(Op)), LocMap, nil),
                    xa_be_x64_mv_reg_pairs_typed(
                        al_cdr(Args),
                        al_cdr(Regs),
                        BoxP,
                        LocMap,
                        Vmap,
                        al_cons(al_cons(Rname, Loc), RegAcc),
                        ImmAcc
                    );
                false ->
                    xa_be_x64_mv_reg_pairs_typed(
                        al_cdr(Args),
                        al_cdr(Regs),
                        BoxP,
                        LocMap,
                        Vmap,
                        RegAcc,
                        al_cons([Rname, Op, BoxP, "val"], ImmAcc)
                    )
            end
    end.

%% Forward an active multi-value return across a frame-retaining tailcall by re-stamping
%% gs:[224] with the caller's expected rsp before running epilogue and `ret`.
xa_be_x64_emit_mv_fwd_epilogue(Fr, St) ->
    LskipR = xa_be_x64_new_lbl(".Lmvfw_", St),
    Lskip = al_car(LskipR),
    _Th1 = al_cdr(LskipR),
    _Th2 = xa_be_x64_emit([70, 9, 224], _Th1),
    _Th3 = xa_be_x64_emit([22, 9, 4], _Th2),
    _Th4 = xa_be_x64_emit([5, "ne", Lskip], _Th3),
    _Th5 = xa_be_x64_emit([14, 9, 5, 16], _Th4),
    _Th6 = xa_be_x64_emit([71, 224, 9], _Th5),
    _Th7 = xa_be_x64_emit([0, Lskip], _Th6),
    _Th8 = xa_be_x64_emit_prof_exit(Fr, _Th7),
    _Th9 = xa_be_x64_emit_epilogue(Fr, _Th8),
    xa_be_x64_emit([21], _Th9).

%% Map an AIR tailcall `(attr ret-guard <kind>)` attribute to its x86-64 `rt_tail_guard` descriptor code (0..23), or nil.
xa_be_x64_retguard_code(Attrs) ->
    A = xa_air_v_get_attr(Attrs, "ret-guard"),
    case (A =:= nil orelse A =:= []) of
        true -> nil;
        false ->
            case al_cdr(A) of
                "any" -> 0;
                "fix" -> 1;
                "f64" -> 2;
                AlCase_1 when AlCase_1 =:= "string"; AlCase_1 =:= "str" -> 3;
                AlCase_2 when AlCase_2 =:= "symbol"; AlCase_2 =:= "sym" -> 4;
                "pair" -> 5;
                "list" -> 6;
                "vec" -> 7;
                "map" -> 8;
                AlCase_3 when AlCase_3 =:= "closure"; AlCase_3 =:= "clo"; AlCase_3 =:= "fn" -> 9;
                "slice" -> 10;
                "pid" -> 11;
                "i64-vec" -> 12;
                "f64-vec" -> 13;
                "f32-vec" -> 14;
                "i32-vec" -> 15;
                "u8-vec" -> 16;
                "number" -> 17;
                "bigint" -> 18;
                "future" -> 19;
                "raw-f64-struct" -> 20;
                "raw-i64-struct" -> 21;
                "ext-bytes" -> 22;
                "mut-bytes" -> 23;
                _ -> nil
            end
    end.

%% Lower tailcall.clo: inline tag-4/arity check + true tail jump (or rt_tail_guard) for matching closures,
%% falling back to GC-staged rt_call_clo + MV-forwarding or ret-guard epilogue for variadic or mismatched calls.
xa_be_x64_emit_tailcall_clo(Args, Attrs, AirFn, Ctx, St) ->
    OpClo = al_car(Args),
    Cargs = al_cdr(Args),
    Argc = xa_list_len(Cargs),
    Fr = al_at(Ctx, 4),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    DataMap = al_at(Ctx, 1),
    Valtbl = xa_air_fn_valtbl(AirFn),
    Tg = xa_be_x64_retguard_code(Attrs),
    LslowR = xa_be_x64_new_lbl(".Ltcslw_", St),
    Lslow = al_car(LslowR),
    St0 = al_cdr(LslowR),
    St1 = begin
        _Th1 = St0,
        _Th2 = xa_be_x64_load_op_gpr(OpClo, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1),
        _Th3 = xa_be_x64_emit([31, 11, 7], _Th2),
        _Th4 = xa_be_x64_emit([10, 11, 4], _Th3),
        _Th5 = xa_be_x64_emit([5, "ne", Lslow], _Th4),
        _Th6 = xa_be_x64_load_op_gpr(OpClo, 11, LocMap, Vmap, Fr, nil, DataMap, _Th5),
        _Th7 = xa_be_x64_emit([2, 11, 11, 12], _Th6),
        _Th8 = xa_be_x64_emit([10, 11, Argc], _Th7),
        xa_be_x64_emit([5, "ne", Lslow], _Th8)
    end,
    CloPair = case (xa_air_v_op_tag(OpClo) =:= var) of
        true -> [al_cons("r10", maps:get(xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(OpClo)), LocMap, nil))];
        false -> nil
    end,
    St2 = xa_be_x64_emit_fixed_args_setup(Cargs, CloPair, Valtbl, LocMap, Vmap, Fr, DataMap, St1),
    St3 = case (xa_air_v_op_tag(OpClo) =:= var) of
        true -> St2;
        false -> xa_be_x64_load_op_gpr(OpClo, 10, LocMap, Vmap, Fr, nil, DataMap, St2)
    end,
    St4a = begin
        _Th1_1 = St3,
        _Th2_1 = xa_be_x64_emit_prof_exit(Fr, _Th1_1),
        _Th3_1 = xa_be_x64_emit_epilogue(Fr, _Th2_1),
        xa_be_x64_emit([2, 11, 10, 4], _Th3_1)
    end,
    St4 = case (Tg =:= nil orelse Tg =:= []) of
        true -> xa_be_x64_emit([60, 11], St4a);
        false ->
            _Th1_2 = St4a,
            _Th2_2 = xa_be_x64_emit([4, 0, Tg], _Th1_2),
            xa_be_x64_emit([7, "rt_tail_guard"], _Th2_2)
    end,
    St5 = begin
        _Th1_3 = St4,
        _Th2_3 = xa_be_x64_emit([0, Lslow], _Th1_3),
        _Th3_2 = xa_be_x64_stage_argv_loop(Cargs, 0, Argc, Fr, LocMap, Vmap, DataMap, _Th2_3),
        _Th4_1 = xa_be_x64_load_op_gpr(OpClo, 7, LocMap, Vmap, Fr, nil, DataMap, _Th3_2),
        _Th5_1 = xa_be_x64_emit([4, 6, Argc], _Th4_1),
        _Th6_1 = xa_be_x64_emit(
            case (Argc =:= 0) of
                true -> [4, 2, 0];
                false -> [14, 2, 5, xa_be_x64_stage_argv_off(Fr, Argc)]
            end,
            _Th5_1
        ),
        _Th7_1 = xa_be_x64_emit([4, 11, 0], _Th6_1),
        _Th8_1 = xa_be_x64_emit([71, 224, 11], _Th7_1),
        _Th9 = xa_be_x64_emit([9, "rt_call_clo"], _Th8_1),
        xa_be_x64_scrub_stage_slots(Argc, Fr, _Th9)
    end,
    case (Tg =:= nil orelse Tg =:= []) of
        true -> xa_be_x64_emit_mv_fwd_epilogue(Fr, St5);
        false ->
            _Th1_4 = St5,
            _Th2_4 = xa_be_x64_emit([4, 11, Tg], _Th1_4),
            _Th3_3 = xa_be_x64_emit([9, "rt_tail_guard_chk"], _Th2_4),
            _Th4_2 = xa_be_x64_emit_prof_exit(Fr, _Th3_3),
            _Th5_2 = xa_be_x64_emit_epilogue(Fr, _Th4_2),
            xa_be_x64_emit([21], _Th5_2)
    end.

%% Lower a sparse `switch` terminator as a linear chain of compare-and-branch arm checks.
xa_be_x64_emit_switch_arms(SrcBid, OpScrut, ScrutValP, Arms, DefBref, NextBid, AirFn, Ctx, St) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> xa_be_x64_emit_jump_to_bref(SrcBid, DefBref, NextBid, AirFn, Ctx, St);
        false ->
            Arm = al_car(Arms),
            Key = xa_air_v_op_arg1(Arm),
            Bref = xa_air_v_op_arg2(Arm),
            Bname = xa_air_v_op_arg1(Bref),
            DstBid = maps:get(Bname, al_at(Ctx, 7), nil),
            DstLbl = xa_be_x64_block_label(al_at(Ctx, 6), DstBid),
            Fr = al_at(Ctx, 4),
            LocMap = al_at(Ctx, 2),
            Vmap = al_at(Ctx, 3),
            DataMap = al_at(Ctx, 1),
            KeyOp = case is_list(Key) of
                true -> ['imm-sym', Key];
                false -> case al_truthy(ScrutValP) of
                    true -> ['imm-i', Key];
                    false -> ['imm-i', Key]
                end
            end,
            Sg = case (xa_air_v_op_tag(OpScrut) =:= var) of
                true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpScrut), LocMap, Vmap, Fr));
                false -> -1
            end,
            Movs = xa_be_x64_bref_edge_movs(Bref, AirFn, Ctx),
            HasEc = case xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(Bref)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((is_list(Movs) andalso Movs =/= []) orelse
                        al_pairp(xa_be_x64_backedge_scrub_locs(Bref, AirFn, Ctx)))
            end,
            StCmp = case ((Sg >= 0) andalso
                is_number(Key) andalso
                al_truthy(begin
                    Kval = case al_truthy(ScrutValP) of
                        true ->
                            case al_truthy(xa_be_x64_fixnum_fits(Key)) of
                                true -> (Key * 8);
                                false -> nil
                            end;
                        false -> Key
                    end,
                    case (not (Kval =:= nil orelse Kval =:= [])) of
                        true ->
                            xa_be_x64_i32_fits(Kval);
                        false -> nil
                    end
                end)) of
                true -> Kval_1 = case al_truthy(ScrutValP) of
                    true -> (Key * 8);
                    false -> Key
                end,
                xa_be_x64_emit([10, Sg, Kval_1], St);
                false -> case (Sg >= 0) of
                    true -> _Th1 = St,
                    _Th2 = xa_be_x64_load_const_reg(KeyOp, 11, ScrutValP, DataMap, _Th1),
                    xa_be_x64_emit([22, Sg, 11], _Th2);
                    false -> T0 = xa_be_x64_pick_gpr_temp(nil),
                    Tmp0 = xa_be_x64_fr_tmp0(Fr),
                    _Th1_1 = St,
                    _Th2_1 = xa_be_x64_emit([3, 5, Tmp0, T0], _Th1_1),
                    _Th3 = xa_be_x64_load_op_gpr(OpScrut, T0, LocMap, Vmap, Fr, nil, DataMap, _Th2_1),
                    _Th4 = xa_be_x64_load_const_reg(KeyOp, 11, ScrutValP, DataMap, _Th3),
                    _Th5 = xa_be_x64_emit([22, T0, 11], _Th4),
                    xa_be_x64_emit([2, T0, 5, Tmp0], _Th5)
                end
            end,
            case (not al_truthy(HasEc)) of
                true ->
                    xa_be_x64_emit_switch_arms(
                        SrcBid,
                        OpScrut,
                        ScrutValP,
                        al_cdr(Arms),
                        DefBref,
                        NextBid,
                        AirFn,
                        Ctx,
                        xa_be_x64_emit([5, "e", DstLbl], StCmp)
                    );
                false ->
                    LnxtR = xa_be_x64_new_lbl(".Lswn_", StCmp),
                    Lnxt = al_car(LnxtR),
                    St2 = begin
                        _Th1_2 = al_cdr(LnxtR),
                        _Th2_2 = xa_be_x64_emit([5, "ne", Lnxt], _Th1_2),
                        _Th3_1 = xa_be_x64_emit_edge_copies_movs(Movs, Bref, AirFn, Ctx, _Th2_2),
                        _Th4_1 = xa_be_x64_emit([7, DstLbl], _Th3_1),
                        xa_be_x64_emit([0, Lnxt], _Th4_1)
                    end,
                    xa_be_x64_emit_switch_arms(
                        SrcBid,
                        OpScrut,
                        ScrutValP,
                        al_cdr(Arms),
                        DefBref,
                        NextBid,
                        AirFn,
                        Ctx,
                        St2
                    )
            end
    end.

%% Collect the block ids a switch's arms reach directly (resolved through bjoin-m): the first arm per key whose edge
%% needs no constant or move copies, matching xa-be-x64-jtbl-prep-arms; returns (cons seen-keys target-set).
xa_be_x64_jtbl_collect_arms(Arms, Bmap, BjoinM, AirFn, Ctx0, Seen, Acc) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> al_cons(Seen, Acc);
        false ->
            Key = xa_air_v_op_arg1(al_car(Arms)),
            Bref0 = xa_air_v_op_arg2(al_car(Arms)),
            Bref = case (BjoinM =:= nil orelse BjoinM =:= []) of
                true -> Bref0;
                false -> xa_be_x64_resolve_bref(Bref0, BjoinM, 6)
            end,
            Bid = maps:get(xa_air_v_op_arg1(Bref), Bmap, nil),
            DirectP = ((not maps:is_key(Key, Seen)) andalso
                (not al_truthy(xa_be_x64_bref_has_copies_p(Bref, AirFn, Ctx0)))),
            xa_be_x64_jtbl_collect_arms(
                al_cdr(Arms),
                Bmap,
                BjoinM,
                AirFn,
                Ctx0,
                al_put(Seen, Key, true),
                case ((not al_truthy(DirectP)) orelse (Bid =:= nil orelse Bid =:= []) orelse maps:is_key(Bid, Acc)) of
                    true -> Acc;
                    false -> al_put(Acc, Bid, true)
                end
            )
    end.

%% Scan blocks for jump-table switch terminators and allocate one global `xjta_b_*` label per unique target block
%% (starting with `xjta_` so `alien-ir-verify` resolves it as a jump-table target) with zero trampoline jumps.
xa_be_x64_alloc_jtbl_blk_lbls_loop(Bids, LblM, Cmod) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> al_cons(LblM, Cmod);
        false ->
            Bid = al_car(Bids),
            Lp = xa_cmod_next_id(Cmod),
            Cm1 = al_cdr(Lp),
            Jbl = xa_obj_sym("xjta_b_", al_car(Lp), Cm1),
            xa_be_x64_alloc_jtbl_blk_lbls_loop(al_cdr(Bids), al_put(LblM, Bid, Jbl), Cm1)
    end.

%% Scan emitted blocks of `air-fn` for the blocks dense switch jump tables reference directly in .data (copy-free arms
%% and copy-free defaults of gapped tables only, so no alias is emitted unreferenced).
xa_be_x64_scan_jtbl_targets(Ord, Blks, Valtbl, Bmap, BjoinM, AirFn, Ctx0, Acc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> Acc;
        false ->
            Blk = xa_air_v_blk_at(Blks, al_car(Ord)),
            Tm = xa_air_blk_term(Blk),
            case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                al_truthy(begin
                    Top = xa_air_term_op(Tm),
                    ((Top =:= switch) orelse (al_str(Top) =:= "switch"))
                end)) of
                true ->
                    Jinfo = xa_be_x64_switch_jtbl_info_fn(AirFn, xa_air_term_args(Tm), Valtbl),
                    case (Jinfo =:= nil orelse Jinfo =:= []) of
                        true -> xa_be_x64_scan_jtbl_targets(al_cdr(Ord), Blks, Valtbl, Bmap, BjoinM, AirFn, Ctx0, Acc);
                        false ->
                            Ar = xa_be_x64_jtbl_collect_arms(al_nth(4, Jinfo), Bmap, BjoinM, AirFn, Ctx0, #{}, Acc),
                            Seen = al_car(Ar),
                            Acc1 = al_cdr(Ar),
                            HasGap = (al_len(Seen) < al_nth(3, Jinfo)),
                            Dbref0 = al_nth(5, Jinfo),
                            Dbref = case (BjoinM =:= nil orelse BjoinM =:= []) of
                                true -> Dbref0;
                                false -> xa_be_x64_resolve_bref(Dbref0, BjoinM, 6)
                            end,
                            Dbid = maps:get(xa_air_v_op_arg1(Dbref), Bmap, nil),
                            Acc2 = case ((not al_truthy(HasGap)) orelse
                                (Dbid =:= nil orelse Dbid =:= []) orelse
                                maps:is_key(Dbid, Acc1) orelse
                                al_truthy(xa_be_x64_bref_has_copies_p(Dbref, AirFn, Ctx0))) of
                                true -> Acc1;
                                false -> al_put(Acc1, Dbid, true)
                            end,
                            xa_be_x64_scan_jtbl_targets(al_cdr(Ord), Blks, Valtbl, Bmap, BjoinM, AirFn, Ctx0, Acc2)
                    end;
                false -> xa_be_x64_scan_jtbl_targets(al_cdr(Ord), Blks, Valtbl, Bmap, BjoinM, AirFn, Ctx0, Acc)
            end
    end.

%% Allocate global `xjta_b_*` entry alias labels for exactly the blocks a dense jump table references directly in .data.
%% `ctx0` is the emission context without its alias map, enough to compute edge copies.
xa_be_x64_alloc_jtbl_blk_lbls(AirFn, EmitOrd, Bmap, BjoinM, Ctx0, Cmod) ->
    Blks = xa_air_fn_blocks(AirFn),
    Tset = xa_be_x64_scan_jtbl_targets(EmitOrd, Blks, xa_air_fn_valtbl(AirFn), Bmap, BjoinM, AirFn, Ctx0, #{}),
    case (al_len(Tset) =:= 0) of
        true -> al_cons(nil, Cmod);
        false -> xa_be_x64_alloc_jtbl_blk_lbls_loop(maps:keys(Tset), #{}, Cmod)
    end.

%% Assign jump-table targets for each distinct switch key (keeping first arm on duplicates):
%% copy-free arms point straight to the target block's global `xjta_b_*` alias with zero trampoline.
xa_be_x64_jtbl_prep_arms(SrcBid, Arms, Kmap, Tramps, AirFn, Ctx, St) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> [Kmap, lists:reverse(Tramps), St];
        false ->
            Arm = al_car(Arms),
            Key = xa_air_v_op_arg1(Arm),
            Bref0 = xa_air_v_op_arg2(Arm),
            case maps:is_key(Key, Kmap) of
                true -> xa_be_x64_jtbl_prep_arms(SrcBid, al_cdr(Arms), Kmap, Tramps, AirFn, Ctx, St);
                false ->
                    BjoinM = al_at(Ctx, 9),
                    Bref = case (BjoinM =:= nil orelse BjoinM =:= []) of
                        true -> Bref0;
                        false -> xa_be_x64_resolve_bref(Bref0, BjoinM, 6)
                    end,
                    Bname = xa_air_v_op_arg1(Bref),
                    DstBid = maps:get(Bname, al_at(Ctx, 7), nil),
                    DstLbl = xa_be_x64_block_label(al_at(Ctx, 6), DstBid),
                    Jbl = case ((al_len(Ctx) > 12) andalso (not al_null(al_at(Ctx, 12)))) of
                        true -> maps:get(DstBid, al_at(Ctx, 12), nil);
                        false -> nil
                    end,
                    Movs = xa_be_x64_bref_edge_movs(Bref, AirFn, Ctx),
                    HasEc = case xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(Bref)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            ((is_list(Movs) andalso Movs =/= []) orelse
                                al_pairp(xa_be_x64_backedge_scrub_locs(Bref, AirFn, Ctx)))
                    end,
                    case ((not al_truthy(HasEc)) andalso (not (Jbl =:= nil orelse Jbl =:= []))) of
                        true -> xa_be_x64_jtbl_prep_arms(SrcBid, al_cdr(Arms), al_put(Kmap, Key, Jbl), Tramps, AirFn, Ctx, St);
                        false ->
                            Lp = xa_be_x64_new_data_lbl("xjta_", St),
                            Tlbl = al_car(Lp),
                            xa_be_x64_jtbl_prep_arms(
                                SrcBid,
                                al_cdr(Arms),
                                al_put(Kmap, Key, Tlbl),
                                al_cons([Tlbl, Bref, DstLbl], Tramps),
                                AirFn,
                                Ctx,
                                al_cdr(Lp)
                            )
                    end
            end
    end.

%% Emit contiguous 8-byte label relocation entries in .data for a dense switch jump table.
xa_be_x64_emit_jtbl_data(Cur, Lim, Kmap, DefTarget, Cm) ->
    case (Cur >= Lim) of
        true -> Cm;
        false ->
            Hit = maps:get(Cur, Kmap, nil),
            xa_be_x64_emit_jtbl_data(
                (Cur + 1),
                Lim,
                Kmap,
                DefTarget,
                xa_cmod_emit_data(
                    [
                        47,
                        case (Hit =:= nil orelse Hit =:= []) of
                            true -> DefTarget;
                            false -> Hit
                        end
                    ],
                    Cm
                )
            )
    end.

%% Emit per-arm jump-table landing pads that execute SSA edge copies before jumping to the target block.
xa_be_x64_emit_jtbl_tramps(SrcBid, Tramps, AirFn, Ctx, St) ->
    case (Tramps =:= nil orelse Tramps =:= []) of
        true -> St;
        false ->
            Tr = al_car(Tramps),
            Tlbl = al_nth(0, Tr),
            Bref = al_nth(1, Tr),
            DstLbl = al_nth(2, Tr),
            St1 = begin
                _Th1 = St,
                _Th2 = xa_be_x64_emit([0, Tlbl], _Th1),
                _Th3 = xa_be_x64_emit_edge_copies(SrcBid, Bref, AirFn, Ctx, _Th2),
                xa_be_x64_emit([7, DstLbl], _Th3)
            end,
            xa_be_x64_emit_jtbl_tramps(SrcBid, al_cdr(Tramps), AirFn, Ctx, St1)
    end.

%% Lower a dense integer `switch` into an O(1) bounds-checked jump table (handling fixnum tag check/untag
%% for val scrutinees, indirect `jmp r11`, direct copy-free targets, and safe temp restoration).
xa_be_x64_emit_switch_jtbl(SrcBid, Info, NextBid, AirFn, Ctx, St) ->
    OpScrut = al_nth(0, Info),
    ScrutValP = al_nth(1, Info),
    Mn = al_nth(2, Info),
    Span = al_nth(3, Info),
    Arms = al_nth(4, Info),
    DefBref0 = al_nth(5, Info),
    BjoinM = al_at(Ctx, 9),
    DefBref = case (BjoinM =:= nil orelse BjoinM =:= []) of
        true -> DefBref0;
        false -> xa_be_x64_resolve_bref(DefBref0, BjoinM, 6)
    end,
    Fr = al_at(Ctx, 4),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    DataMap = al_at(Ctx, 1),
    Bmap = al_at(Ctx, 7),
    BlkLblMap = al_at(Ctx, 6),
    DefBid = maps:get(xa_air_v_op_arg1(DefBref), Bmap, nil),
    DefLbl = xa_be_x64_block_label(BlkLblMap, DefBid),
    DefJbl = case ((al_len(Ctx) > 12) andalso (not al_null(al_at(Ctx, 12)))) of
        true -> maps:get(DefBid, al_at(Ctx, 12), nil);
        false -> nil
    end,
    DefHasEc = xa_be_x64_bref_has_copies_p(DefBref, AirFn, Ctx),
    Sg = case (xa_air_v_op_tag(OpScrut) =:= var) of
        true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpScrut), LocMap, Vmap, Fr));
        false -> -1
    end,
    DirectRegP = ((Mn =:= 0) andalso
        (not al_truthy(ScrutValP)) andalso
        (Sg >= 0) andalso
        (not (Sg =:= 11)) andalso
        (not ((Sg band 7) =:= 4))),
    DlR = case al_truthy(DirectRegP) of
        true -> al_cons(nil, St);
        false -> xa_be_x64_new_lbl(".Lswdr_", St)
    end,
    DefEntry = al_car(DlR),
    Pr = xa_be_x64_jtbl_prep_arms(SrcBid, Arms, #{}, nil, AirFn, Ctx, al_cdr(DlR)),
    Kmap = al_nth(0, Pr),
    Tramps = al_nth(1, Pr),
    St1 = al_nth(2, Pr),
    HasGap = (al_len(Kmap) < Span),
    DirectDefP = case al_truthy(HasGap) of
        true -> ((not al_truthy(DefHasEc)) andalso (not (DefJbl =:= nil orelse DefJbl =:= [])));
        false -> (not al_truthy(DefHasEc))
    end,
    DtR = case al_truthy(DirectDefP) of
        true -> al_cons(case al_truthy(HasGap) of
    true -> DefJbl;
    false -> DefLbl
end, St1);
        false -> case al_truthy(HasGap) of
            true -> xa_be_x64_new_data_lbl("xjtd_", St1);
            false -> xa_be_x64_new_lbl(".Lswd_", St1)
        end
    end,
    DefTarget = al_car(DtR),
    Jlp = xa_be_x64_new_data_lbl("xjtbl_", al_cdr(DtR)),
    JtblLbl = al_car(Jlp),
    St2 = al_cdr(Jlp),
    Cm1 = begin
        _Th1 = al_nth(2, St2),
        _Th2 = xa_cmod_emit_data([50], _Th1),
        _Th3 = xa_cmod_emit_data([0, JtblLbl], _Th2),
        xa_be_x64_emit_jtbl_data(Mn, (Mn + Span), Kmap, DefTarget, _Th3)
    end,
    St3 = [al_nth(0, St2), al_nth(1, St2), Cm1],
    case al_truthy(DirectRegP) of
        true ->
            St4 = case al_truthy(xa_be_x64_switch_masked_p(AirFn, SrcBid, xa_air_v_op_arg1(OpScrut), Span)) of
                true -> St3;
                false ->
                    xa_be_x64_emit_seq(
                        [
                            [10, Sg, Span],
                            [
                                5,
                                "ae",
                                case al_truthy(DirectDefP) of
                                    true -> DefLbl;
                                    false -> DefTarget
                                end
                            ]
                        ],
                        St3
                    )
            end,
            St5 = xa_be_x64_emit_jtbl_tramps(
                SrcBid,
                Tramps,
                AirFn,
                Ctx,
                xa_be_x64_emit_seq([[15, 11, JtblLbl], [44, 11, 11, Sg], [60, 11]], St4)
            ),
            case al_truthy(DirectDefP) of
                true -> St5;
                false ->
                    xa_be_x64_emit_jump_to_bref(
                        SrcBid,
                        DefBref,
                        NextBid,
                        AirFn,
                        Ctx,
                        xa_be_x64_emit([0, DefTarget], St5)
                    )
            end;
        false ->
            xa_be_x64_emit_switch_jtbl_tmp(
                SrcBid,
                OpScrut,
                ScrutValP,
                Mn,
                Span,
                DefBref,
                DefEntry,
                DefTarget,
                DirectDefP,
                JtblLbl,
                Tramps,
                NextBid,
                AirFn,
                Ctx,
                St3
            )
    end.

%% General jump-table dispatch: loads the scrutinee into a saved temp, untags/rebases it, bounds-checks against the
%% span and restores the temp on both the table and default paths.
xa_be_x64_emit_switch_jtbl_tmp(SrcBid, OpScrut, ScrutValP, Mn, Span, DefBref, DefEntry, DefTarget, DirectDefP, JtblLbl, Tramps, NextBid, AirFn, Ctx, St3) ->
    Fr = al_at(Ctx, 4),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    DataMap = al_at(Ctx, 1),
    T0 = xa_be_x64_pick_gpr_temp(nil),
    Tmp0 = xa_be_x64_fr_tmp0(Fr),
    St4 = begin
        _Th1 = St3,
        _Th2 = xa_be_x64_emit([3, 5, Tmp0, T0], _Th1),
        xa_be_x64_load_op_gpr(OpScrut, T0, LocMap, Vmap, Fr, nil, DataMap, _Th2)
    end,
    St5 = case al_truthy(ScrutValP) of
        true ->
            _Th1_1 = St4,
            _Th2_1 = xa_be_x64_emit([13, T0, 7], _Th1_1),
            _Th3 = xa_be_x64_emit([5, "ne", DefEntry], _Th2_1),
            xa_be_x64_emit([36, T0, 3], _Th3);
        false -> St4
    end,
    St6 = case (Mn =:= 0) of
        true -> St5;
        false -> case al_truthy(xa_be_x64_i32_fits(Mn)) of
            true -> xa_be_x64_emit([12, T0, Mn], St5);
            false -> _Th1_2 = St5,
            _Th2_2 = xa_be_x64_emit([4, 11, Mn], _Th1_2),
            xa_be_x64_emit([24, T0, 11], _Th2_2)
        end
    end,
    St7 = begin
        _Th1_3 = St6,
        _Th2_3 = xa_be_x64_emit_seq(
            [
                [10, T0, Span],
                [5, "ae", DefEntry],
                [15, 11, JtblLbl],
                [44, 11, 11, T0],
                [2, T0, 5, Tmp0],
                [60, 11]
            ],
            _Th1_3
        ),
        _Th3_1 = xa_be_x64_emit_jtbl_tramps(SrcBid, Tramps, AirFn, Ctx, _Th2_3),
        xa_be_x64_emit_seq([[0, DefEntry], [2, T0, 5, Tmp0]], _Th3_1)
    end,
    St8 = case al_truthy(DirectDefP) of
        true -> St7;
        false -> xa_be_x64_emit([0, DefTarget], St7)
    end,
    xa_be_x64_emit_jump_to_bref(SrcBid, DefBref, NextBid, AirFn, Ctx, St8).

%% True when switch scrutinee `nm` is defined in block `bid` by `l.and` with a constant mask in [0, span), so the
%% table index is always in range and its bounds check is redundant.
xa_be_x64_switch_masked_p(AirFn, Bid, Nm, Span) ->
    Insts = xa_air_blk_insts(xa_air_v_blk_at(xa_air_fn_blocks(AirFn), Bid)),
    xa_be_x64_switch_masked_loop(Insts, al_wrap((xa_air_v_ninsts(Insts) - 1)), Nm, Span).

%% Scans a block backwards for the definition of `nm` (see xa-be-x64-switch-masked-p). Narrow results are kept
%% sign-extended in their 64-bit register, so the mask must also clear the type's sign bit (i8 needs a mask below
%% 128; i16/i32/i64 are covered by span <= 256); other result types never qualify.
xa_be_x64_switch_masked_loop(Insts, I, Nm, Span) ->
    case (I < 0) of
        true -> nil;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            case ((is_list(Dsts) andalso Dsts =/= []) andalso (xa_air_v_dst_name(al_car(Dsts)) =:= Nm)) of
                true ->
                    Args = xa_air_inst_args(Ins),
                    A1 = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                        true -> al_nth(1, Args);
                        false -> nil
                    end,
                    M = case ((is_list(A1) andalso A1 =/= []) andalso (xa_air_v_op_tag(A1) =:= 'imm-i')) of
                        true -> xa_air_v_op_arg1(A1);
                        false -> nil
                    end,
                    Dty = al_str(xa_air_v_dst_type(al_car(Dsts))),
                    Lim = case ((Dty =:= "i64") orelse (Dty =:= "i32") orelse (Dty =:= "i16")) of
                        true -> Span;
                        false -> case (Dty =:= "i8") of
                            true -> case (Span < 128) of
                                true -> Span;
                                false -> 128
                            end;
                            false -> 0
                        end
                    end,
                    ((al_str(xa_air_inst_op(Ins)) =:= "l.and") andalso
                        is_number(M) andalso
                        (M >= 0) andalso
                        (M < Lim));
                false -> xa_be_x64_switch_masked_loop(Insts, al_wrap((I - 1)), Nm, Span)
            end
    end.

%% Return the logical inverse of an x86-64 condition code (e.g. "e" <-> "ne", "l" <-> "ge").
xa_be_x64_invert_cc(Cc) ->
    case Cc of
        "e" -> "ne";
        "ne" -> "e";
        "l" -> "ge";
        "ge" -> "l";
        "le" -> "g";
        "g" -> "le";
        "b" -> "ae";
        "ae" -> "b";
        "be" -> "a";
        "a" -> "be";
        "o" -> "no";
        "no" -> "o";
        "s" -> "ns";
        "ns" -> "s";
        _ -> error(("x64: cannot invert condition code " ++ al_str(Cc)))
    end.

%% Emit a cold out-of-line edge-copy stub into `cold-acc` and return the updated codegen state.
xa_be_x64_emit_cold_edge_stub(Lbl, Movs, Bref, TgtLbl, AirFn, Ctx, St) ->
    Sc0 = [al_cons([0, Lbl], al_nth(1, St)), al_nth(0, St), al_nth(2, St)],
    Sc1 = xa_be_x64_emit_edge_copies_movs(Movs, Bref, AirFn, Ctx, Sc0),
    Sc2 = xa_be_x64_emit([7, TgtLbl], Sc1),
    [al_nth(1, Sc2), al_nth(0, Sc2), al_nth(2, Sc2)].

%% True when block `bid` is a loop header (`"loop-header"` attr), so edge copies targeting it stay inline.
% local
xa_be_x64_blk_lh_p(AirFn, Bid) ->
    case (Bid < 0) of
        true -> nil;
        false ->
            Battrs = xa_air_blk_attrs(xa_air_v_blk_at(xa_air_fn_blocks(AirFn), Bid)),
            case (is_list(Battrs) andalso Battrs =/= []) of
                true ->
                    xa_air_v_has_attr_p(Battrs, "loop-header");
                false -> nil
            end
    end.

%% Emit a conditional branch from live RFLAGS with fallthrough optimization and out-of-line cold edge-copy stubs
%% whenever the copy-free arm falls straight through to `next-bid` (keeping hot loop back-edge copies inline).
xa_be_x64_emit_cc_br(Cc, Bid, Tbref0, Fbref0, NextBid, AirFn, Ctx, St) ->
    BlkLblMap = al_at(Ctx, 6),
    Bmap = al_at(Ctx, 7),
    BjoinM = al_at(Ctx, 9),
    Tbref = case (BjoinM =:= nil orelse BjoinM =:= []) of
        true -> Tbref0;
        false -> xa_be_x64_resolve_bref(Tbref0, BjoinM, 6)
    end,
    Fbref = case (BjoinM =:= nil orelse BjoinM =:= []) of
        true -> Fbref0;
        false -> xa_be_x64_resolve_bref(Fbref0, BjoinM, 6)
    end,
    Tbid = maps:get(xa_air_v_op_arg1(Tbref), Bmap, nil),
    Fbid = maps:get(xa_air_v_op_arg1(Fbref), Bmap, nil),
    Tlbl = xa_be_x64_block_label(BlkLblMap, Tbid),
    Flbl = xa_be_x64_block_label(BlkLblMap, Fbid),
    Tmovs = xa_be_x64_bref_edge_movs(Tbref, AirFn, Ctx),
    Fmovs = xa_be_x64_bref_edge_movs(Fbref, AirFn, Ctx),
    TecP = case xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(Tbref)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((is_list(Tmovs) andalso Tmovs =/= []) orelse
                al_pairp(xa_be_x64_backedge_scrub_locs(Tbref, AirFn, Ctx)))
    end,
    FecP = case xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(Fbref)) of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            ((is_list(Fmovs) andalso Fmovs =/= []) orelse
                al_pairp(xa_be_x64_backedge_scrub_locs(Fbref, AirFn, Ctx)))
    end,
    TLh = case (Tbid =:= Bid) of
        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
        _ ->
            xa_be_x64_blk_lh_p(AirFn, Tbid)
    end,
    FLh = case (Fbid =:= Bid) of
        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
        _ ->
            xa_be_x64_blk_lh_p(AirFn, Fbid)
    end,
    InvCc = xa_be_x64_invert_cc(Cc),
    case ((not al_truthy(TecP)) andalso (not al_truthy(FecP))) of
        true -> case ((not (NextBid =:= nil orelse NextBid =:= [])) andalso (Fbid =:= NextBid)) of
            true -> xa_be_x64_emit([5, Cc, Tlbl], St);
            false -> case ((not (NextBid =:= nil orelse NextBid =:= [])) andalso (Tbid =:= NextBid)) of
                true -> xa_be_x64_emit([5, InvCc, Flbl], St);
                false -> _Th1 = St,
                _Th2 = xa_be_x64_emit([5, Cc, Tlbl], _Th1),
                xa_be_x64_emit([7, Flbl], _Th2)
            end
        end;
        false -> case (al_truthy(TecP) andalso (not al_truthy(FecP))) of
            true -> case ((not (NextBid =:= nil orelse NextBid =:= [])) andalso
                (Fbid =:= NextBid) andalso
                (not (Tbid =:= Fbid)) andalso
                ((not al_truthy(TLh)) orelse al_truthy(FLh))) of
                true ->
                    LtR = xa_be_x64_new_lbl(".Lbte_", St),
                    Lt = al_car(LtR),
                    St1 = xa_be_x64_emit([5, Cc, Lt], al_cdr(LtR)),
                    xa_be_x64_emit_cold_edge_stub(Lt, Tmovs, Tbref, Tlbl, AirFn, Ctx, St1);
                false ->
                    St1_1 = begin
                        _Th1_1 = St,
                        _Th2_1 = xa_be_x64_emit([5, InvCc, Flbl], _Th1_1),
                        xa_be_x64_emit_edge_copies_movs(Tmovs, Tbref, AirFn, Ctx, _Th2_1)
                    end,
                    case ((not (NextBid =:= nil orelse NextBid =:= [])) andalso (Tbid =:= NextBid)) of
                        true -> St1_1;
                        false -> xa_be_x64_emit([7, Tlbl], St1_1)
                    end
            end;
            false -> case ((not al_truthy(TecP)) andalso al_truthy(FecP)) of
                true -> case ((not (NextBid =:= nil orelse NextBid =:= [])) andalso
                    (Tbid =:= NextBid) andalso
                    (not (Tbid =:= Fbid)) andalso
                    ((not al_truthy(FLh)) orelse al_truthy(TLh))) of
                    true ->
                        LfR = xa_be_x64_new_lbl(".Lbfe_", St),
                        Lf = al_car(LfR),
                        St1_2 = xa_be_x64_emit([5, InvCc, Lf], al_cdr(LfR)),
                        xa_be_x64_emit_cold_edge_stub(Lf, Fmovs, Fbref, Flbl, AirFn, Ctx, St1_2);
                    false ->
                        St1_3 = begin
                            _Th1_2 = St,
                            _Th2_2 = xa_be_x64_emit([5, Cc, Tlbl], _Th1_2),
                            xa_be_x64_emit_edge_copies_movs(Fmovs, Fbref, AirFn, Ctx, _Th2_2)
                        end,
                        case ((not (NextBid =:= nil orelse NextBid =:= [])) andalso (Fbid =:= NextBid)) of
                            true -> St1_3;
                            false -> xa_be_x64_emit([7, Flbl], St1_3)
                        end
                end;
                false -> LfR_1 = xa_be_x64_new_lbl(".Lbrf_", St),
                Lf_1 = al_car(LfR_1),
                St1_4 = begin
                    _Th1_3 = al_cdr(LfR_1),
                    _Th2_3 = xa_be_x64_emit([5, InvCc, Lf_1], _Th1_3),
                    _Th3 = xa_be_x64_emit_edge_copies_movs(Tmovs, Tbref, AirFn, Ctx, _Th2_3),
                    _Th4 = xa_be_x64_emit([7, Tlbl], _Th3),
                    _Th5 = xa_be_x64_emit([0, Lf_1], _Th4),
                    xa_be_x64_emit_edge_copies_movs(Fmovs, Fbref, AirFn, Ctx, _Th5)
                end,
                case ((not (NextBid =:= nil orelse NextBid =:= [])) andalso (Fbid =:= NextBid)) of
                    true -> St1_4;
                    false -> xa_be_x64_emit([7, Flbl], St1_4)
                end
            end
        end
    end.

%% Emit the 2-branch RFLAGS sequence required for compound IEEE-754 predicates (oeq, une, ord, uno) after ucomisd.
xa_be_x64_emit_fcmp2_br(Pred, Bid, Tbref0, Fbref0, NextBid, AirFn, Ctx, St) ->
    BlkLblMap = al_at(Ctx, 6),
    Bmap = al_at(Ctx, 7),
    BjoinM = al_at(Ctx, 9),
    Tbref = case (BjoinM =:= nil orelse BjoinM =:= []) of
        true -> Tbref0;
        false -> xa_be_x64_resolve_bref(Tbref0, BjoinM, 6)
    end,
    Fbref = case (BjoinM =:= nil orelse BjoinM =:= []) of
        true -> Fbref0;
        false -> xa_be_x64_resolve_bref(Fbref0, BjoinM, 6)
    end,
    Tbid = maps:get(xa_air_v_op_arg1(Tbref), Bmap, nil),
    Fbid = maps:get(xa_air_v_op_arg1(Fbref), Bmap, nil),
    Tlbl = xa_be_x64_block_label(BlkLblMap, Tbid),
    Flbl = xa_be_x64_block_label(BlkLblMap, Fbid),
    Tmovs = xa_be_x64_bref_edge_movs(Tbref, AirFn, Ctx),
    Fmovs = xa_be_x64_bref_edge_movs(Fbref, AirFn, Ctx),
    TecP = case xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(Tbref)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((is_list(Tmovs) andalso Tmovs =/= []) orelse
                al_pairp(xa_be_x64_backedge_scrub_locs(Tbref, AirFn, Ctx)))
    end,
    FecP = case xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(Fbref)) of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            ((is_list(Fmovs) andalso Fmovs =/= []) orelse
                al_pairp(xa_be_x64_backedge_scrub_locs(Fbref, AirFn, Ctx)))
    end,
    TrR = case al_truthy(TecP) of
        true -> xa_be_x64_new_lbl(".Lft_", St);
        false -> al_cons(Tlbl, St)
    end,
    TEdge = al_car(TrR),
    FrR = case al_truthy(FecP) of
        true -> xa_be_x64_new_lbl(".Lff_", al_cdr(TrR));
        false -> al_cons(Flbl, al_cdr(TrR))
    end,
    FEdge = al_car(FrR),
    S0 = al_cdr(FrR),
    S1 = case ((Pred =:= "oeq") orelse (Pred =:= "eq")) of
        true -> _Th1 = S0,
        _Th2 = xa_be_x64_emit([5, "b", FEdge], _Th1),
        _Th3 = xa_be_x64_emit([5, "e", TEdge], _Th2),
        xa_be_x64_emit([7, FEdge], _Th3);
        false -> case ((Pred =:= "une") orelse (Pred =:= "ne")) of
            true -> _Th1_1 = S0,
            _Th2_1 = xa_be_x64_emit([5, "ne", TEdge], _Th1_1),
            _Th3_1 = xa_be_x64_emit([5, "b", TEdge], _Th2_1),
            xa_be_x64_emit([7, FEdge], _Th3_1);
            false -> case (Pred =:= "ord") of
                true -> _Th1_2 = S0,
                _Th2_2 = xa_be_x64_emit([5, "ne", TEdge], _Th1_2),
                _Th3_2 = xa_be_x64_emit([5, "ae", TEdge], _Th2_2),
                xa_be_x64_emit([7, FEdge], _Th3_2);
                false -> _Th1_3 = S0,
                _Th2_3 = xa_be_x64_emit([5, "ne", FEdge], _Th1_3),
                _Th3_3 = xa_be_x64_emit([5, "b", TEdge], _Th2_3),
                xa_be_x64_emit([7, FEdge], _Th3_3)
            end
        end
    end,
    S2 = case al_truthy(TecP) of
        true ->
            St1 = begin
                _Th1_4 = S1,
                _Th2_4 = xa_be_x64_emit([0, TEdge], _Th1_4),
                xa_be_x64_emit_edge_copies_movs(Tmovs, Tbref, AirFn, Ctx, _Th2_4)
            end,
            case ((not (NextBid =:= nil orelse NextBid =:= [])) andalso
                (Tbid =:= NextBid) andalso
                (not al_truthy(FecP))) of
                true -> St1;
                false -> xa_be_x64_emit([7, Tlbl], St1)
            end;
        false -> S1
    end,
    case al_truthy(FecP) of
        true ->
            St2 = begin
                _Th1_5 = S2,
                _Th2_5 = xa_be_x64_emit([0, FEdge], _Th1_5),
                xa_be_x64_emit_edge_copies_movs(Fmovs, Fbref, AirFn, Ctx, _Th2_5)
            end,
            case ((not (NextBid =:= nil orelse NextBid =:= [])) andalso (Fbid =:= NextBid)) of
                true -> St2;
                false -> xa_be_x64_emit([7, Flbl], St2)
            end;
        false -> S2
    end.

%% Count vreg uses inside a `blk-ref` or `sw-arm` without allocating a worklist.
% local
% !unique: M: !map, -> !map
% -spec xa_be_x64_count_bargs(any(), map()) -> map().
xa_be_x64_count_bargs(Ops, M) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> M;
        false ->
            Op = al_car(Ops),
            case (xa_air_v_op_tag(Op) =:= var) of
                true ->
                    Vn = xa_air_v_op_arg1(Op),
                    C = maps:get(Vn, M, nil),
                    xa_be_x64_count_bargs(
                        al_cdr(Ops),
                        al_put(M, Vn, case (C =:= nil orelse C =:= []) of
                            true -> 1;
                            false -> al_wrap((C + 1))
                        end)
                    );
                false -> xa_be_x64_count_bargs(al_cdr(Ops), M)
            end
    end.

%% Direct traversal counting vreg occurrences across operands, block refs, and switch arms.
% local
% !unique: M: !map, -> !map
% -spec xa_be_x64_count_ops_wl(any(), map()) -> map().
xa_be_x64_count_ops_wl(Wl, M) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> M;
        false ->
            Op = al_car(Wl),
            Rest = al_cdr(Wl),
            Tag = xa_air_v_op_tag(Op),
            case (Tag =:= var) of
                true -> Vn = xa_air_v_op_arg1(Op),
                C = maps:get(Vn, M, nil),
                xa_be_x64_count_ops_wl(
                    Rest,
                    al_put(M, Vn, case (C =:= nil orelse C =:= []) of
                        true -> 1;
                        false -> al_wrap((C + 1))
                    end)
                );
                false -> case (Tag =:= 'blk-ref') of
                    true -> Bargs = xa_air_v_op_arg2(Op),
                    xa_be_x64_count_ops_wl(
                        Rest,
                        case (Bargs =:= nil orelse Bargs =:= []) of
                            true -> M;
                            false -> xa_be_x64_count_bargs(Bargs, M)
                        end
                    );
                    false -> case (Tag =:= 'sw-arm') of
                        true -> Bargs_1 = xa_air_v_op_arg2(xa_air_v_op_arg2(Op)),
                        xa_be_x64_count_ops_wl(
                            Rest,
                            case (Bargs_1 =:= nil orelse Bargs_1 =:= []) of
                                true -> M;
                                false -> xa_be_x64_count_bargs(Bargs_1, M)
                            end
                        );
                        false -> xa_be_x64_count_ops_wl(Rest, M)
                    end
                end
            end
    end.

%% Accumulate vreg use counts across all instructions in a block.
% local
% !unique: M: !map, -> !map
% -spec xa_be_x64_count_insts_uses(any(), any(), any(), map()) -> map().
xa_be_x64_count_insts_uses(Insts, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            xa_be_x64_count_insts_uses(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_be_x64_count_ops_wl(xa_air_inst_args(Ins), M)
            )
    end.

%% Compute per-vreg use counts across a whole function to identify single-use compare/ovf flags for branch fusion.
% local
% !unique: M: !map
% -spec xa_be_x64_count_fn_uses_blks(any(), any(), any(), map()) -> map().
xa_be_x64_count_fn_uses_blks(Blks, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(Blk),
            M1 = xa_be_x64_count_insts_uses(Insts, 0, xa_air_v_ninsts(Insts), M),
            Tm = xa_air_blk_term(Blk),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> xa_be_x64_count_fn_uses_blks(Blks, al_wrap((I + 1)), N, M1);
                false ->
                    xa_be_x64_count_fn_uses_blks(
                        Blks,
                        al_wrap((I + 1)),
                        N,
                        xa_be_x64_count_ops_wl(xa_air_term_args(Tm), M1)
                    )
            end
    end.

%% Use count of AIR variable `name` (nil when unused) in a use-count table: `(vec vmap counts)` from
%% `xa-be-x64-count-fn-uses` (counts: an i64-vec indexed by vreg id), or a name -> count map.
xa_be_x64_use_cnt(Ucm, Name) ->
    case (is_tuple(Ucm) andalso element(1, Ucm) =:= al_vec) of
        true ->
            Vid = xa_air_ra_vmap_get(al_at(Ucm, 0), Name),
            case (Vid =:= nil orelse Vid =:= []) of
                true -> nil;
                false ->
                    C = al_at(al_at(Ucm, 1), Vid),
                    case (C =:= 0) of
                        true -> nil;
                        false -> C
                    end
            end;
        false -> maps:get(Name, Ucm, nil)
    end.

%% Counts one use of variable `vn` in slot `vid` of `cv`, or flags slot `nv` for a name without a vreg id.
% local
% !unique: Cv: !i64-vec, -> !i64-vec
% -spec xa_be_x64_ucnt_one(any(), any(), integer(), list(integer())) -> list(integer()).
xa_be_x64_ucnt_one(Vn, Vmap, Nv, Cv) ->
    Vid = xa_air_ra_vmap_get(Vmap, Vn),
    case (is_number(Vid) andalso (Vid >= 0) andalso (Vid < Nv)) of
        true -> i64_vec_set(Cv, Vid, al_wrap((al_at(Cv, Vid) + 1)));
        false -> i64_vec_set(Cv, Nv, 1)
    end.

%% xa-be-x64-count-bargs over vreg-id slots.
% local
% !unique: Cv: !i64-vec, -> !i64-vec
% -spec xa_be_x64_ucnt_bargs(any(), any(), integer(), list(integer())) -> list(integer()).
xa_be_x64_ucnt_bargs(Ops, Vmap, Nv, Cv) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Cv;
        false ->
            Op = al_car(Ops),
            case (xa_air_v_op_tag(Op) =:= var) of
                true -> xa_be_x64_ucnt_bargs(al_cdr(Ops), Vmap, Nv, xa_be_x64_ucnt_one(xa_air_v_op_arg1(Op), Vmap, Nv, Cv));
                false -> xa_be_x64_ucnt_bargs(al_cdr(Ops), Vmap, Nv, Cv)
            end
    end.

%% xa-be-x64-count-ops-wl over vreg-id slots.
% local
% !unique: Cv: !i64-vec, -> !i64-vec
% -spec xa_be_x64_ucnt_ops(any(), any(), integer(), list(integer())) -> list(integer()).
xa_be_x64_ucnt_ops(Wl, Vmap, Nv, Cv) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Cv;
        false ->
            Op = al_car(Wl),
            Rest = al_cdr(Wl),
            Tag = xa_air_v_op_tag(Op),
            case (Tag =:= var) of
                true -> xa_be_x64_ucnt_ops(Rest, Vmap, Nv, xa_be_x64_ucnt_one(xa_air_v_op_arg1(Op), Vmap, Nv, Cv));
                false -> case (Tag =:= 'blk-ref') of
                    true -> Bargs = xa_air_v_op_arg2(Op),
                    xa_be_x64_ucnt_ops(
                        Rest,
                        Vmap,
                        Nv,
                        case (Bargs =:= nil orelse Bargs =:= []) of
                            true -> Cv;
                            false -> xa_be_x64_ucnt_bargs(Bargs, Vmap, Nv, Cv)
                        end
                    );
                    false -> case (Tag =:= 'sw-arm') of
                        true -> Bargs_1 = xa_air_v_op_arg2(xa_air_v_op_arg2(Op)),
                        xa_be_x64_ucnt_ops(
                            Rest,
                            Vmap,
                            Nv,
                            case (Bargs_1 =:= nil orelse Bargs_1 =:= []) of
                                true -> Cv;
                                false -> xa_be_x64_ucnt_bargs(Bargs_1, Vmap, Nv, Cv)
                            end
                        );
                        false -> xa_be_x64_ucnt_ops(Rest, Vmap, Nv, Cv)
                    end
                end
            end
    end.

%% xa-be-x64-count-insts-uses over vreg-id slots.
% local
% !unique: Cv: !i64-vec, -> !i64-vec
% -spec xa_be_x64_ucnt_insts(any(), any(), any(), any(), integer(), list(integer())) -> list(integer()).
xa_be_x64_ucnt_insts(Insts, I, N, Vmap, Nv, Cv) ->
    case (I >= N) of
        true -> Cv;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            xa_be_x64_ucnt_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Vmap,
                Nv,
                xa_be_x64_ucnt_ops(xa_air_inst_args(Ins), Vmap, Nv, Cv)
            )
    end.

%% xa-be-x64-count-fn-uses-blks over vreg-id slots.
% local
% !unique: Cv: !i64-vec, -> !i64-vec
% -spec xa_be_x64_ucnt_blks(any(), any(), any(), any(), integer(), list(integer())) -> list(integer()).
xa_be_x64_ucnt_blks(Blks, I, N, Vmap, Nv, Cv) ->
    case (I >= N) of
        true -> Cv;
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(Blk),
            Cv1 = xa_be_x64_ucnt_insts(Insts, 0, xa_air_v_ninsts(Insts), Vmap, Nv, Cv),
            Tm = xa_air_blk_term(Blk),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> xa_be_x64_ucnt_blks(Blks, al_wrap((I + 1)), N, Vmap, Nv, Cv1);
                false ->
                    xa_be_x64_ucnt_blks(
                        Blks,
                        al_wrap((I + 1)),
                        N,
                        Vmap,
                        Nv,
                        xa_be_x64_ucnt_ops(xa_air_term_args(Tm), Vmap, Nv, Cv1)
                    )
            end
    end.

%% Use counts of a function's AIR variables for xa-be-x64-use-cnt: one slot per vreg id of an `nv + 1` slot i64-vec
%% filled in place (no allocation, so it stays young) when it fits the dense-table cap and every used name has a vreg
%% id (slot `nv` flags one that does not), else the name -> count map of xa-be-x64-count-fn-uses-blks.
xa_be_x64_count_fn_uses(Blks, Nblks, Vmap, Nv) ->
    case ((Nv =< 0) orelse (Nv >= xa_be_x64_live_vids_cap())) of
        true -> xa_be_x64_count_fn_uses_blks(Blks, 0, Nblks, #{});
        false ->
            Cv = xa_be_x64_ucnt_blks(Blks, 0, Nblks, Vmap, Nv, al_vec(lists:duplicate(al_wrap((Nv + 1)), 0))),
            case (al_at(Cv, Nv) =:= 0) of
                true -> al_vec([Vmap, Cv]);
                false -> xa_be_x64_count_fn_uses_blks(Blks, 0, Nblks, #{})
            end
    end.

%% Count occurrences of variable `cname` in a block-reference argument list.
xa_be_x64_bref_var_count_loop(Cname, Ops, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            Op = al_car(Ops),
            xa_be_x64_bref_var_count_loop(
                Cname,
                al_cdr(Ops),
                case ((xa_air_v_op_tag(Op) =:= var) andalso (xa_air_v_op_arg1(Op) =:= Cname)) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% Check that substituting an integer constant for `cname` in edge arguments never feeds a `val`-typed block parameter.
xa_be_x64_bref_subst_safe_loop(Cname, Bparams, Ops) ->
    case ((Bparams =:= nil orelse Bparams =:= []) orelse (Ops =:= nil orelse Ops =:= [])) of
        true -> true;
        false -> case ((xa_air_v_op_tag(al_car(Ops)) =:= var) andalso
            (xa_air_v_op_arg1(al_car(Ops)) =:= Cname) andalso
            al_truthy(xa_air_v_type_is_p(xa_air_v_param_type(al_car(Bparams)), "val"))) of
            true -> nil;
            false -> xa_be_x64_bref_subst_safe_loop(Cname, al_cdr(Bparams), al_cdr(Ops))
        end
    end.

%% Check whether replacing condition variable `cname` with a boolean immediate in `bref` is type-safe for its target block.
xa_be_x64_bref_subst_safe_p(Cname, Bref, AirFn, Bmap) ->
    Bname = xa_air_v_op_arg1(Bref),
    Bargs = xa_air_v_op_arg2(Bref),
    case (Bargs =:= nil orelse Bargs =:= []) of
        true -> true;
        false ->
            DstBid = maps:get(Bname, Bmap, nil),
            Dblk = xa_air_v_blk_at(xa_air_fn_blocks(AirFn), DstBid),
            xa_be_x64_bref_subst_safe_loop(Cname, xa_air_blk_params(Dblk), Bargs)
    end.

%% Replace every variable reference to `cname` in an edge argument list with `(imm-i imm-val)`.
xa_be_x64_bref_subst_args(Cname, ImmVal, Ops, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Op = al_car(Ops),
            xa_be_x64_bref_subst_args(
                Cname,
                ImmVal,
                al_cdr(Ops),
                al_cons(case ((xa_air_v_op_tag(Op) =:= var) andalso (xa_air_v_op_arg1(Op) =:= Cname)) of
                    true -> ['imm-i', ImmVal];
                    false -> Op
                end, Acc)
            )
    end.

%% Substitute known branch condition value `imm-val` for `cname` inside a block reference's arguments.
xa_be_x64_bref_subst(Cname, ImmVal, Bref) ->
    Bargs = xa_air_v_op_arg2(Bref),
    case (Bargs =:= nil orelse Bargs =:= []) of
        true -> Bref;
        false -> ['blk-ref', xa_air_v_op_arg1(Bref), xa_be_x64_bref_subst_args(Cname, ImmVal, Bargs, nil)]
    end.

%% Low-bit mask m = 2^n - 1 (1 <= m <= 127) whose `test` stays the compact imm8 form, as a predicate.
xa_be_x64_low_mask_p(M) ->
    case M of
        AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 3; AlCase_1 =:= 7; AlCase_1 =:= 15; AlCase_1 =:= 31; AlCase_1 =:= 63; AlCase_1 =:= 127 -> true;
        _ -> nil
    end.

%% Recognize a single-use `t = l.and x m` (64-bit, low-bit mask m, x a vreg) compared by `l.eq`/`l.ne` against a
%% nonzero k with k <= m. `(x & m) == k` holds exactly when `((x - k) & m) == 0`, so the tag check lowers to
%% `lea s, [x - k]; test s, m` (one instruction less than `mov`/`and`/`cmp`, and `x` stays intact for copy
%% propagation). Returns `(list 'lea cc x-op k m t-name)` or nil.
xa_be_x64_and_tag_info(PrevIns, LastIns, UseCntM) ->
    Pop0 = xa_air_inst_op(PrevIns),
    Pop = case is_list(Pop0) of
        true -> Pop0;
        false -> al_str(Pop0)
    end,
    Largs = case (Pop =:= "l.and") of
        true -> xa_air_inst_args(LastIns);
        false -> nil
    end,
    La0 = al_nth(0, Largs),
    La1 = al_nth(1, Largs),
    Tk = case (Largs =:= nil orelse Largs =:= []) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(La0) =:= var) andalso (xa_air_v_op_tag(La1) =:= 'imm-i')) of
            true -> al_cons(xa_air_v_op_arg1(La0), xa_air_v_op_arg1(La1));
            false -> case ((xa_air_v_op_tag(La1) =:= var) andalso (xa_air_v_op_tag(La0) =:= 'imm-i')) of
                true -> al_cons(xa_air_v_op_arg1(La1), xa_air_v_op_arg1(La0));
                false -> nil
            end
        end
    end,
    Pdsts = case (Tk =:= nil orelse Tk =:= []) of
        true -> nil;
        false -> xa_air_inst_dsts(PrevIns)
    end,
    case ((Tk =:= nil orelse Tk =:= []) orelse
        (not is_number(al_cdr(Tk))) orelse
        (not (xa_be_x64_use_cnt(UseCntM, al_car(Tk)) =:= 1)) orelse
        (not ((is_list(Pdsts) andalso Pdsts =/= []) andalso
            al_null(al_cdr(Pdsts)) andalso
            (xa_air_v_dst_name(al_car(Pdsts)) =:= al_car(Tk)) andalso
            al_truthy(xa_be_x64_w64_p(al_str(xa_air_v_dst_type(al_car(Pdsts)))))))) of
        true -> nil;
        false ->
            K = al_cdr(Tk),
            Pargs = xa_air_inst_args(PrevIns),
            P0 = al_nth(0, Pargs),
            P1 = al_nth(1, Pargs),
            Xm = case ((xa_air_v_op_tag(P0) =:= var) andalso (xa_air_v_op_tag(P1) =:= 'imm-i')) of
                true -> al_cons(P0, xa_air_v_op_arg1(P1));
                false -> case ((xa_air_v_op_tag(P1) =:= var) andalso (xa_air_v_op_tag(P0) =:= 'imm-i')) of
                    true -> al_cons(P1, xa_air_v_op_arg1(P0));
                    false -> nil
                end
            end,
            case ((not (Xm =:= nil orelse Xm =:= [])) andalso
                is_number(al_cdr(Xm)) andalso
                al_truthy(xa_be_x64_low_mask_p(al_cdr(Xm))) andalso
                (K >= 1) andalso
                (K =< al_cdr(Xm))) of
                true ->
                    [
                        lea,
                        case (al_str(xa_air_inst_op(LastIns)) =:= "l.eq") of
                            true -> "e";
                            false -> "ne"
                        end,
                        al_car(Xm),
                        K,
                        al_cdr(Xm),
                        al_car(Tk)
                    ];
                false -> nil
            end
    end.

%% Check if (l.and ...) + (l.eq/l.ne t 0) can fuse into a single x86 test + jcc; a compare against a nonzero
%% constant falls back to the `lea`+`test` form of `xa-be-x64-and-tag-info`.
xa_be_x64_and_test_info(PrevIns, LastIns, UseCntM, LocMap, Vmap, Fr) ->
    Lop0 = xa_air_inst_op(LastIns),
    Lop = case is_list(Lop0) of
        true -> Lop0;
        false -> al_str(Lop0)
    end,
    case (not ((Lop =:= "l.eq") orelse (Lop =:= "l.ne"))) of
        true -> nil;
        false ->
            Largs = xa_air_inst_args(LastIns),
            La0 = al_nth(0, Largs),
            La1 = al_nth(1, Largs),
            Tname = case ((xa_air_v_op_tag(La0) =:= var) andalso
                (xa_air_v_op_tag(La1) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(La1) =:= 0)) of
                true -> xa_air_v_op_arg1(La0);
                false -> case ((xa_air_v_op_tag(La1) =:= var) andalso
                    (xa_air_v_op_tag(La0) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(La0) =:= 0)) of
                    true -> xa_air_v_op_arg1(La1);
                    false -> nil
                end
            end,
            Pop0 = xa_air_inst_op(PrevIns),
            Pop = case is_list(Pop0) of
                true -> Pop0;
                false -> al_str(Pop0)
            end,
            case ((Tname =:= nil orelse Tname =:= []) orelse
                (not (xa_be_x64_use_cnt(UseCntM, Tname) =:= 1)) orelse
                (not (Pop =:= "l.and"))) of
                true ->
                    case (Tname =:= nil orelse Tname =:= []) of
                        true -> xa_be_x64_and_tag_info(PrevIns, LastIns, UseCntM);
                        false -> nil
                    end;
                false ->
                    Pdsts = xa_air_inst_dsts(PrevIns),
                    case (not ((is_list(Pdsts) andalso Pdsts =/= []) andalso
                        al_null(al_cdr(Pdsts)) andalso
                        (xa_air_v_dst_name(al_car(Pdsts)) =:= Tname) andalso
                        al_truthy(xa_be_x64_w64_p(al_str(xa_air_v_dst_type(al_car(Pdsts))))))) of
                        true -> nil;
                        false ->
                            Pargs = xa_air_inst_args(PrevIns),
                            P0 = al_nth(0, Pargs),
                            P1 = al_nth(1, Pargs),
                            Cc = case (Lop =:= "l.eq") of
                                true -> "e";
                                false -> "ne"
                            end,
                            case ((xa_air_v_op_tag(P1) =:= 'imm-i') andalso al_truthy(xa_be_x64_i32_fits(xa_air_v_op_arg1(P1)))) of
                                true -> [imm, Cc, P0, xa_air_v_op_arg1(P1)];
                                false -> case ((xa_air_v_op_tag(P0) =:= 'imm-i') andalso al_truthy(xa_be_x64_i32_fits(xa_air_v_op_arg1(P0)))) of
                                    true -> [imm, Cc, P1, xa_air_v_op_arg1(P0)];
                                    false -> case ((xa_air_v_op_tag(P1) =:= 'imm-i') andalso
                                        (xa_air_v_op_tag(P0) =:= var) andalso
                                        (not (Fr =:= nil orelse Fr =:= []))) of
                                        true -> G0 = xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(P0), LocMap, Vmap, Fr)),
                                        case (G0 >= 0) of
                                            true -> [imm64, Cc, G0, xa_air_v_op_arg1(P1)];
                                            false -> nil
                                        end;
                                        false -> case ((xa_air_v_op_tag(P0) =:= 'imm-i') andalso
                                            (xa_air_v_op_tag(P1) =:= var) andalso
                                            (not (Fr =:= nil orelse Fr =:= []))) of
                                            true -> G1 = xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(P1), LocMap, Vmap, Fr)),
                                            case (G1 >= 0) of
                                                true -> [imm64, Cc, G1, xa_air_v_op_arg1(P0)];
                                                false -> nil
                                            end;
                                            false -> case ((xa_air_v_op_tag(P0) =:= var) andalso (xa_air_v_op_tag(P1) =:= var)) of
                                                true -> G0_1 = xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(P0), LocMap, Vmap, Fr)),
                                                G1_1 = xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(P1), LocMap, Vmap, Fr)),
                                                case ((G0_1 >= 0) andalso (G1_1 >= 0)) of
                                                    true -> [rr, Cc, G0_1, G1_1];
                                                    false -> nil
                                                end;
                                                false -> nil
                                            end
                                        end
                                    end
                                end
                            end
                    end
            end
    end.

%% Returns 0 (not fusible), 1 (1-insn cmp/fcmp/ovf+br), 2 (2-insn l.and + l.eq/ne 0 + br) or 3 (2-insn inline TC-window
%% probe `call.rt rt_w1d_vec_writable|rt_w1d_in_nursery` + l.eq/ne 0 + br, `xa-be-x64-wr-test-info`).
%% When from-bjoin-p is true, tbref/fbref came from a bool-join block J (not exclusively this block),
%% so edge-arg substitution is disallowed and uc == 1 is required strictly.
xa_be_x64_fusible_br_kind(Insts, Ni, Term, UseCntM, AirFn, Ctx, FromBjoinP) ->
    case ((Ni =< 0) orelse
        (Term =:= nil orelse Term =:= []) orelse
        al_truthy(begin
            Top = xa_air_term_op(Term),
            (not (case is_list(Top) of
            true -> Top;
            false -> al_str(Top)
        end =:= "br"))
        end)) of
        true -> 0;
        false ->
            Targs = xa_air_term_args(Term),
            case ((Targs =:= nil orelse Targs =:= []) orelse (not (xa_air_v_op_tag(al_car(Targs)) =:= var))) of
                true -> 0;
                false ->
                    Cname = xa_air_v_op_arg1(al_car(Targs)),
                    Uc = xa_be_x64_use_cnt(UseCntM, Cname),
                    Tbref = al_nth(1, Targs),
                    Fbref = al_nth(2, Targs),
                    NtUses = case al_truthy(FromBjoinP) of
                        true -> 0;
                        false -> xa_be_x64_bref_var_count_loop(Cname, xa_air_v_op_arg2(Tbref), 0)
                    end,
                    NfUses = case al_truthy(FromBjoinP) of
                        true -> 0;
                        false -> xa_be_x64_bref_var_count_loop(Cname, xa_air_v_op_arg2(Fbref), 0)
                    end,
                    NEdge = al_wrap((NtUses + NfUses)),
                    case ((Uc =:= nil orelse Uc =:= []) orelse (not (Uc =:= al_wrap((1 + NEdge))))) of
                        true -> 0;
                        false -> case ((NEdge > 0) andalso
                            ((not al_truthy(xa_be_x64_bref_subst_safe_p(Cname, Tbref, AirFn, al_at(Ctx, 7)))) orelse
                                (not al_truthy(xa_be_x64_bref_subst_safe_p(Cname, Fbref, AirFn, al_at(Ctx, 7)))))) of
                            true -> 0;
                            false -> LastIns = xa_air_v_inst_at(Insts, al_wrap((Ni - 1))),
                            Lop0 = xa_air_inst_op(LastIns),
                            Lop = case is_list(Lop0) of
                                true -> Lop0;
                                false -> al_str(Lop0)
                            end,
                            Ldsts = xa_air_inst_dsts(LastIns),
                            case ((Ni >= 2) andalso
                                ((Lop =:= "l.ne") orelse (Lop =:= "l.eq")) andalso
                                (not (xa_air_v_op_arg1(Tbref) =:= xa_air_v_op_arg1(Fbref))) andalso
                                (is_list(Ldsts) andalso Ldsts =/= []) andalso
                                al_null(al_cdr(Ldsts)) andalso
                                (xa_air_v_dst_name(al_car(Ldsts)) =:= Cname) andalso
                                (not al_null(xa_be_x64_wr_test_info(xa_air_v_inst_at(Insts, al_wrap((Ni - 2))), LastIns, UseCntM)))) of
                                true -> 3;
                                false -> case (al_truthy(xa_be_x64_cmp_op_p(Lop)) orelse (Lop =:= "l.fcmp")) of
                                    true -> case ((is_list(Ldsts) andalso Ldsts =/= []) andalso
                                        al_null(al_cdr(Ldsts)) andalso
                                        (xa_air_v_dst_name(al_car(Ldsts)) =:= Cname)) of
                                        true ->
                                            case ((Ni >= 2) andalso
                                                (not al_null(xa_be_x64_and_test_info(
                                                    xa_air_v_inst_at(Insts, al_wrap((Ni - 2))),
                                                    LastIns,
                                                    UseCntM,
                                                    al_at(Ctx, 2),
                                                    al_at(Ctx, 3),
                                                    al_at(Ctx, 4)
                                                )))) of
                                                true -> 2;
                                                false -> 1
                                            end;
                                        false -> 0
                                    end;
                                    false -> case ((Lop =:= "l.add.ovf") orelse
                                        (Lop =:= "l.sub.ovf") orelse
                                        (Lop =:= "l.mul.ovf") orelse
                                        (Lop =:= "l.add.c") orelse
                                        (Lop =:= "l.sub.c")) of
                                        true -> case ((is_list(Ldsts) andalso Ldsts =/= []) andalso
                                            al_pairp(al_cdr(Ldsts)) andalso
                                            (xa_air_v_dst_name(al_nth(1, Ldsts)) =:= Cname)) of
                                            true -> 1;
                                            false -> 0
                                        end;
                                        false -> case (Lop =:= "l.cas") of
                                            true -> case ((is_list(Ldsts) andalso Ldsts =/= []) andalso
                                                al_pairp(al_cdr(Ldsts)) andalso
                                                (xa_air_v_dst_name(al_nth(1, Ldsts)) =:= Cname) andalso
                                                al_truthy(xa_be_x64_cas64_p(LastIns))) of
                                                true -> 1;
                                                false -> 0
                                            end;
                                            false -> 0
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Check if a block's `br` consumes a single-use flag produced by the immediately preceding cmp/fcmp/ovf/cas op.
xa_be_x64_fusible_br_p(Insts, Ni, Term, UseCntM) ->
    case ((Ni =< 0) orelse
        (Term =:= nil orelse Term =:= []) orelse
        al_truthy(begin
            Top = xa_air_term_op(Term),
            (not (case is_list(Top) of
            true -> Top;
            false -> al_str(Top)
        end =:= "br"))
        end)) of
        true -> nil;
        false ->
            Targs = xa_air_term_args(Term),
            case ((Targs =:= nil orelse Targs =:= []) orelse (not (xa_air_v_op_tag(al_car(Targs)) =:= var))) of
                true -> nil;
                false ->
                    Cname = xa_air_v_op_arg1(al_car(Targs)),
                    Uc = xa_be_x64_use_cnt(UseCntM, Cname),
                    case ((Uc =:= nil orelse Uc =:= []) orelse (not (Uc =:= 1))) of
                        true -> nil;
                        false ->
                            LastIns = xa_air_v_inst_at(Insts, al_wrap((Ni - 1))),
                            Lop0 = xa_air_inst_op(LastIns),
                            Lop = case is_list(Lop0) of
                                true -> Lop0;
                                false -> al_str(Lop0)
                            end,
                            Ldsts = xa_air_inst_dsts(LastIns),
                            case (al_truthy(xa_be_x64_cmp_op_p(Lop)) orelse (Lop =:= "l.fcmp")) of
                                true -> ((is_list(Ldsts) andalso Ldsts =/= []) andalso
                                    al_null(al_cdr(Ldsts)) andalso
                                    (xa_air_v_dst_name(al_car(Ldsts)) =:= Cname));
                                false -> case ((Lop =:= "l.add.ovf") orelse
                                    (Lop =:= "l.sub.ovf") orelse
                                    (Lop =:= "l.mul.ovf") orelse
                                    (Lop =:= "l.add.c") orelse
                                    (Lop =:= "l.sub.c")) of
                                    true -> ((is_list(Ldsts) andalso Ldsts =/= []) andalso
                                        al_pairp(al_cdr(Ldsts)) andalso
                                        (xa_air_v_dst_name(al_nth(1, Ldsts)) =:= Cname));
                                    false -> case (Lop =:= "l.cas") of
                                        true -> case (is_list(Ldsts) andalso Ldsts =/= []) of
                                            true ->
                                                case al_pairp(al_cdr(Ldsts)) of
                                                    true ->
                                                        case (xa_air_v_dst_name(al_nth(1, Ldsts)) =:= Cname) of
                                                            true ->
                                                                xa_be_x64_cas64_p(LastIns);
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                        false -> nil
                                    end
                                end
                            end
                    end
            end
    end.

%% Lower a fused `l.and` + `l.eq`/`l.ne 0` + `br` sequence directly into x86-64 `test` and conditional jump.
xa_be_x64_lower_fused_and_br(Bid, PrevIns, LastIns, Term, NextBid, AirFn, Ctx, St) ->
    Targs = xa_air_term_args(Term),
    Cname = xa_air_v_op_arg1(al_car(Targs)),
    Tbref = xa_be_x64_bref_subst(Cname, 1, al_nth(1, Targs)),
    Fbref = xa_be_x64_bref_subst(Cname, 0, al_nth(2, Targs)),
    DataMap = al_at(Ctx, 1),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    Fr = al_at(Ctx, 4),
    Tinfo = xa_be_x64_and_test_info(PrevIns, LastIns, al_at(Ctx, 8), LocMap, Vmap, Fr),
    Kind = al_nth(0, Tinfo),
    Cc = al_nth(1, Tinfo),
    St1 = case (Kind =:= lea) of
        true -> OpX = al_nth(2, Tinfo),
        K = al_nth(3, Tinfo),
        Mask = al_nth(4, Tinfo),
        Sg0 = xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(al_nth(5, Tinfo), LocMap, Vmap, Fr)),
        Xg = xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpX), LocMap, Vmap, Fr)),
        Sg = case ((Sg0 >= 0) andalso (not (Sg0 =:= 4)) andalso (not (Sg0 =:= 5)) andalso (not (Sg0 =:= Xg))) of
            true -> Sg0;
            false -> 11
        end,
        case ((Xg >= 0) andalso (not (Xg =:= 4))) of
            true ->
                _Th1 = St,
                _Th2 = xa_be_x64_emit([14, Sg, Xg, al_wrap((0 - K))], _Th1),
                xa_be_x64_emit([13, Sg, Mask], _Th2);
            false ->
                _Th1_1 = St,
                _Th2_1 = xa_be_x64_load_op_gpr(OpX, Sg, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                _Th3 = xa_be_x64_emit([14, Sg, Sg, al_wrap((0 - K))], _Th2_1),
                xa_be_x64_emit([13, Sg, Mask], _Th3)
        end;
        false -> case (Kind =:= imm) of
            true -> OpX_1 = al_nth(2, Tinfo),
            Mask_1 = al_nth(3, Tinfo),
            Xg_1 = case (xa_air_v_op_tag(OpX_1) =:= var) of
                true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpX_1), LocMap, Vmap, Fr));
                false -> -1
            end,
            case (Xg_1 >= 0) of
                true -> xa_be_x64_emit([13, Xg_1, Mask_1], St);
                false ->
                    _Th1_2 = St,
                    _Th2_2 = xa_be_x64_load_op_gpr(OpX_1, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
                    xa_be_x64_emit([13, 11, Mask_1], _Th2_2)
            end;
            false -> case (Kind =:= imm64) of
                true -> _Th1_3 = St,
                _Th2_3 = xa_be_x64_emit([4, 11, al_nth(3, Tinfo)], _Th1_3),
                xa_be_x64_emit([28, al_nth(2, Tinfo), 11], _Th2_3);
                false -> xa_be_x64_emit([28, al_nth(2, Tinfo), al_nth(3, Tinfo)], St)
            end
        end
    end,
    xa_be_x64_emit_cc_br(Cc, Bid, Tbref, Fbref, NextBid, AirFn, Ctx, St1).

%% Recognize the inline TC-window probe `w = call.rt rt_w1d_vec_writable|rt_w1d_in_nursery(obj)` (single use) tested
%% by `l.ne w 0` / `l.eq w 0` (either operand order) as the last two instructions of a block, so its `br` lowers to
%% direct jumps (`xa-be-x64-lower-fused-wr-br`). Returns `(list vw-p eq-p obj-op)` or nil.
xa_be_x64_wr_test_info(PrevIns, LastIns, UseCntM) ->
    Lop0 = xa_air_inst_op(LastIns),
    Lop = case is_list(Lop0) of
        true -> Lop0;
        false -> al_str(Lop0)
    end,
    Pop0 = xa_air_inst_op(PrevIns),
    Pop = case is_list(Pop0) of
        true -> Pop0;
        false -> al_str(Pop0)
    end,
    case (not (((Lop =:= "l.eq") orelse (Lop =:= "l.ne")) andalso (Pop =:= "call.rt"))) of
        true -> nil;
        false ->
            Largs = xa_air_inst_args(LastIns),
            La0 = al_nth(0, Largs),
            La1 = al_nth(1, Largs),
            Wname = case ((xa_air_v_op_tag(La0) =:= var) andalso
                (xa_air_v_op_tag(La1) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(La1) =:= 0)) of
                true -> xa_air_v_op_arg1(La0);
                false -> case ((xa_air_v_op_tag(La1) =:= var) andalso
                    (xa_air_v_op_tag(La0) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(La0) =:= 0)) of
                    true -> xa_air_v_op_arg1(La1);
                    false -> nil
                end
            end,
            Pargs = xa_air_inst_args(PrevIns),
            Pdsts = xa_air_inst_dsts(PrevIns),
            Rtn = xa_air_v_callee_name(Pargs),
            case ((not (Wname =:= nil orelse Wname =:= [])) andalso
                (xa_list_len(Largs) =:= 2) andalso
                ((Rtn =:= "rt_w1d_vec_writable") orelse (Rtn =:= "rt_w1d_in_nursery")) andalso
                (xa_list_len(Pargs) =:= 2) andalso
                (is_list(Pdsts) andalso Pdsts =/= []) andalso
                al_null(al_cdr(Pdsts)) andalso
                (xa_air_v_dst_name(al_car(Pdsts)) =:= Wname) andalso
                (xa_be_x64_use_cnt(UseCntM, Wname) =:= 1)) of
                true -> [(Rtn =:= "rt_w1d_vec_writable"), (Lop =:= "l.eq"), al_nth(1, Pargs)];
                false -> nil
            end
    end.

%% Lower a fused TC-window probe + `l.eq`/`l.ne 0` + `br` (fusible kind 3) as direct jumps: the probe's miss edge
%% (an out-of-line copy stub when the edge carries block arguments) and its writable edge (copies inline after the hot
%% nursery window), so neither the probe's 0/1 result nor the b1 compare is materialized.
xa_be_x64_lower_fused_wr_br(Bid, PrevIns, LastIns, Term, NextBid, AirFn, Ctx, St) ->
    Targs = xa_air_term_args(Term),
    Cname = xa_air_v_op_arg1(al_car(Targs)),
    Tbref0 = xa_be_x64_bref_subst(Cname, 1, al_nth(1, Targs)),
    Fbref0 = xa_be_x64_bref_subst(Cname, 0, al_nth(2, Targs)),
    Info = xa_be_x64_wr_test_info(PrevIns, LastIns, al_at(Ctx, 8)),
    EqP = al_nth(1, Info),
    BjoinM = al_at(Ctx, 9),
    Wbref1 = case al_truthy(EqP) of
        true -> Fbref0;
        false -> Tbref0
    end,
    Nbref1 = case al_truthy(EqP) of
        true -> Tbref0;
        false -> Fbref0
    end,
    Wbref = case (BjoinM =:= nil orelse BjoinM =:= []) of
        true -> Wbref1;
        false -> xa_be_x64_resolve_bref(Wbref1, BjoinM, 6)
    end,
    Nbref = case (BjoinM =:= nil orelse BjoinM =:= []) of
        true -> Nbref1;
        false -> xa_be_x64_resolve_bref(Nbref1, BjoinM, 6)
    end,
    Wbid = maps:get(xa_air_v_op_arg1(Wbref), al_at(Ctx, 7), nil),
    Nbid = maps:get(xa_air_v_op_arg1(Nbref), al_at(Ctx, 7), nil),
    Wlbl = xa_be_x64_block_label(al_at(Ctx, 6), Wbid),
    Nlbl = xa_be_x64_block_label(al_at(Ctx, 6), Nbid),
    Wmovs = xa_be_x64_bref_edge_movs(Wbref, AirFn, Ctx),
    Nmovs = xa_be_x64_bref_edge_movs(Nbref, AirFn, Ctx),
    WecP = case xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(Wbref)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((is_list(Wmovs) andalso Wmovs =/= []) orelse
                al_pairp(xa_be_x64_backedge_scrub_locs(Wbref, AirFn, Ctx)))
    end,
    NecP = case xa_be_x64_edge_has_const_p(xa_air_v_op_arg2(Nbref)) of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            ((is_list(Nmovs) andalso Nmovs =/= []) orelse
                al_pairp(xa_be_x64_backedge_scrub_locs(Nbref, AirFn, Ctx)))
    end,
    Nr = case al_truthy(NecP) of
        true -> xa_be_x64_new_lbl(".Lvwn_", St);
        false -> al_cons(Nlbl, St)
    end,
    St1 = case al_truthy(NecP) of
        true -> xa_be_x64_emit_cold_edge_stub(al_car(Nr), Nmovs, Nbref, Nlbl, AirFn, Ctx, al_cdr(Nr));
        false -> al_cdr(Nr)
    end,
    Wr = case al_truthy(WecP) of
        true -> xa_be_x64_new_lbl(".Lvww_", St1);
        false -> al_cons(Wlbl, St1)
    end,
    WNextP = ((not (NextBid =:= nil orelse NextBid =:= [])) andalso (Wbid =:= NextBid)),
    St2 = xa_be_x64_emit_wr_probe_br(
        al_nth(0, Info),
        al_nth(2, Info),
        al_car(Wr),
        al_car(Nr),
        case WecP of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> WNextP end,
        al_at(Ctx, 2),
        al_at(Ctx, 3),
        al_at(Ctx, 4),
        al_at(Ctx, 1),
        al_cdr(Wr)
    ),
    case al_truthy(WecP) of
        true ->
            St3 = begin
                _Th1 = St2,
                _Th2 = xa_be_x64_emit([0, al_car(Wr)], _Th1),
                xa_be_x64_emit_edge_copies_movs(Wmovs, Wbref, AirFn, Ctx, _Th2)
            end,
            case al_truthy(WNextP) of
                true -> St3;
                false -> xa_be_x64_emit([7, Wlbl], St3)
            end;
        false -> St2
    end.

%% Lower a fused compare/fcmp/ovf + `br` pair directly from RFLAGS without materializing a b1 boolean.
xa_be_x64_lower_fused_br(Bid, LastIns, Term, NextBid, AirFn, Ctx, St) ->
    Lop0 = xa_air_inst_op(LastIns),
    Lop = case is_list(Lop0) of
        true -> Lop0;
        false -> al_str(Lop0)
    end,
    Largs = xa_air_inst_args(LastIns),
    Ldsts = xa_air_inst_dsts(LastIns),
    Targs = xa_air_term_args(Term),
    Cname = xa_air_v_op_arg1(al_car(Targs)),
    Tbref = xa_be_x64_bref_subst(Cname, 1, al_nth(1, Targs)),
    Fbref = xa_be_x64_bref_subst(Cname, 0, al_nth(2, Targs)),
    DataMap = al_at(Ctx, 1),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    Fr = al_at(Ctx, 4),
    Valtbl = xa_air_fn_valtbl(AirFn),
    case al_truthy(xa_be_x64_cmp_op_p(Lop)) of
        true -> Cc0 = xa_be_x64_cmp_op_cc(Lop),
        Cres = xa_be_x64_emit_cmp_flags_cc(
            Cc0,
            nil,
            al_nth(0, Largs),
            al_nth(1, Largs),
            LocMap,
            Vmap,
            Fr,
            DataMap,
            St
        ),
        xa_be_x64_emit_cc_br(al_car(Cres), Bid, Tbref, Fbref, NextBid, AirFn, Ctx, al_cdr(Cres));
        false -> case (Lop =:= "l.fcmp") of
            true -> Fres = xa_be_x64_emit_fcmp_flags(Largs, Valtbl, LocMap, Vmap, Fr, DataMap, St),
            Pred = al_car(Fres),
            St1 = al_cdr(Fres),
            case ((Pred =:= "oeq") orelse
                (Pred =:= "eq") orelse
                (Pred =:= "une") orelse
                (Pred =:= "ne") orelse
                (Pred =:= "ord") orelse
                (Pred =:= "uno")) of
                true -> xa_be_x64_emit_fcmp2_br(Pred, Bid, Tbref, Fbref, NextBid, AirFn, Ctx, St1);
                false -> case (Pred =:= "ueq") of
                    true -> xa_be_x64_emit_cc_br("e", Bid, Tbref, Fbref, NextBid, AirFn, Ctx, St1);
                    false -> case (Pred =:= "one") of
                        true -> xa_be_x64_emit_cc_br("ne", Bid, Tbref, Fbref, NextBid, AirFn, Ctx, St1);
                        false -> case ((Pred =:= "ult") orelse (Pred =:= "ugt")) of
                            true -> xa_be_x64_emit_cc_br("b", Bid, Tbref, Fbref, NextBid, AirFn, Ctx, St1);
                            false -> case ((Pred =:= "ule") orelse (Pred =:= "uge")) of
                                true -> xa_be_x64_emit_cc_br("be", Bid, Tbref, Fbref, NextBid, AirFn, Ctx, St1);
                                false -> case ((Pred =:= "ole") orelse (Pred =:= "le") orelse (Pred =:= "oge") orelse (Pred =:= "ge")) of
                                    true -> xa_be_x64_emit_cc_br("ae", Bid, Tbref, Fbref, NextBid, AirFn, Ctx, St1);
                                    false -> xa_be_x64_emit_cc_br("a", Bid, Tbref, Fbref, NextBid, AirFn, Ctx, St1)
                                end
                            end
                        end
                    end
                end
            end;
            false -> case (Lop =:= "l.cas") of
                true -> HasTy = ((is_list(Largs) andalso Largs =/= []) andalso (xa_air_v_op_tag(al_car(Largs)) =:= 'imm-type')),
                Rem = case al_truthy(HasTy) of
                    true -> al_cdr(Largs);
                    false -> Largs
                end,
                D0Xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(al_car(Ldsts)), LocMap, Vmap, Fr),
                St1_1 = xa_be_x64_emit_cas64_core(
                    D0Xloc,
                    al_nth(0, Rem),
                    al_nth(1, Rem),
                    al_nth(2, Rem),
                    al_nth(3, Rem),
                    LocMap,
                    Vmap,
                    Fr,
                    DataMap,
                    St
                ),
                xa_be_x64_emit_cc_br("e", Bid, Tbref, Fbref, NextBid, AirFn, Ctx, St1_1);
                false -> D0Xloc_1 = xa_be_x64_vreg_loc(xa_air_v_dst_name(al_car(Ldsts)), LocMap, Vmap, Fr),
                RrOp = case ((Lop =:= "l.add.ovf") orelse (Lop =:= "l.add.c")) of
                    true -> 23;
                    false -> case ((Lop =:= "l.sub.ovf") orelse (Lop =:= "l.sub.c")) of
                        true -> 24;
                        false -> 37
                    end
                end,
                Cc = case ((Lop =:= "l.add.c") orelse (Lop =:= "l.sub.c")) of
                    true -> "b";
                    false -> "o"
                end,
                St1_2 = xa_be_x64_emit_alu_ovf_core(
                    RrOp,
                    Cc,
                    D0Xloc_1,
                    nil,
                    nil,
                    al_nth(0, Largs),
                    al_nth(1, Largs),
                    LocMap,
                    Vmap,
                    Fr,
                    DataMap,
                    St
                ),
                xa_be_x64_emit_cc_br(Cc, Bid, Tbref, Fbref, NextBid, AirFn, Ctx, St1_2)
            end
        end
    end.

%% Return true if any block in `blks` carries the `"handler"` attribute (local `xa-try` catch landing pad).
xa_be_x64_fn_has_handler_p(Blks, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(Blks, I)), "handler")) of
            true -> true;
            false -> xa_be_x64_fn_has_handler_p(Blks, al_wrap((I + 1)), N)
        end
    end.

%% Nil-fill counted GC spill slots `s .. lim - 1` inside a cold noreturn `(trap user ...)` block after staging
%% its `argv` so `xa-gcd-run` kills those slots locally instead of nil-filling them in the hot function prologue.
xa_be_x64_emit_nil_gc_range(S, Lim, St) ->
    case (S >= Lim) of
        true -> St;
        false ->
            xa_be_x64_emit_nil_gc_range(
                al_wrap((S + 1)),
                Lim,
                xa_be_x64_emit([142, 5, xa_be_x64_gc_slot_off(S), 7], St)
            )
    end.

%% Emit an x86-64 inline trap call, establishing an rbp frame first when frameless so backtraces include the leaf.
xa_be_x64_emit_trap_call(Lbl, Fr, St) ->
    St1 = case al_truthy(xa_be_x64_fr_frameless_p(Fr)) of
        true -> xa_be_x64_emit_seq([[18, 5], [1, 5, 4]], St);
        false -> St
    end,
    xa_be_x64_emit_seq([[9, Lbl], [75]], St1).

%% Emit a cold-path x86-64 trap call with a minimal rbp frame when frameless so backtraces preserve the trapping leaf.
xa_be_x64_emit_trap_call_cold(Lbl, Fr, St) ->
    St1 = case al_truthy(xa_be_x64_fr_frameless_p(Fr)) of
        true -> xa_be_x64_emit_cold([1, 5, 4], xa_be_x64_emit_cold([18, 5], St));
        false -> St
    end,
    xa_be_x64_emit_cold([75], xa_be_x64_emit_cold([9, Lbl], St1)).

%% Map an AIR trap kind (type, bounds, div0, arity, overflow, cap, stack, fuel, oom, etc.) to its runtime trap symbol.
xa_be_x64_trap_label(Kind) ->
    case Kind of
        "type" -> "rt_err_type";
        "pair" -> "rt_err_pair";
        "int" -> "rt_err_not_num";
        "i64" -> "rt_err_i64_val";
        "bounds" -> "rt_prim_oob";
        "div0" -> "rt_div_zero";
        "arity" -> "rt_err_arity";
        "overflow" -> "rt_err_i64raw_ovf";
        "cap" -> "rt_sb_cap_err";
        "stack" -> "rt_sb_stack_err";
        "fuel" -> "rt_sandbox_fuel_err";
        "oom" -> "rt_gc_oom";
        _ -> "rt_err_type"
    end.

%% Lower all AIR block terminators (jump, br, switch, ret, tailcall/*, h.catch-ret with arena unwind, trap, unreachable).
xa_be_x64_lower_term(Bid, Term, NextBid, AirFn, Ctx, St) ->
    case (Term =:= nil orelse Term =:= []) of
        true -> St;
        false ->
            Op0 = xa_air_term_op(Term),
            Opstr = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Args = xa_air_term_args(Term),
            FnLblMap = al_at(Ctx, 0),
            DataMap = al_at(Ctx, 1),
            LocMap = al_at(Ctx, 2),
            Vmap = al_at(Ctx, 3),
            Fr = al_at(Ctx, 4),
            RaRes = al_at(Ctx, 5),
            BlkLblMap = al_at(Ctx, 6),
            Bmap = al_at(Ctx, 7),
            Valtbl = xa_air_fn_valtbl(AirFn),
            Pcs = xa_air_ra_res_parcopies(RaRes),
            case (Opstr =:= "jump") of
                true -> xa_be_x64_emit_jump_to_bref(Bid, al_car(Args), NextBid, AirFn, Ctx, St);
                false -> case (Opstr =:= "br") of
                    true -> OpC = al_nth(0, Args),
                    Tbref = al_nth(1, Args),
                    Fbref = al_nth(2, Args),
                    Cg = case (xa_air_v_op_tag(OpC) =:= var) of
                        true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpC), LocMap, Vmap, Fr));
                        false -> -1
                    end,
                    StTst = case (Cg >= 0) of
                        true -> xa_be_x64_emit([28, Cg, Cg], St);
                        false ->
                            _Th1 = St,
                            _Th2 = xa_be_x64_load_op_gpr(OpC, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1),
                            xa_be_x64_emit([28, 11, 11], _Th2)
                    end,
                    xa_be_x64_emit_cc_br("ne", Bid, Tbref, Fbref, NextBid, AirFn, Ctx, StTst);
                    false -> case (Opstr =:= "switch") of
                        true -> Jinfo = xa_be_x64_switch_jtbl_info_fn(AirFn, Args, Valtbl),
                        case (not (Jinfo =:= nil orelse Jinfo =:= [])) of
                            true -> xa_be_x64_emit_switch_jtbl(Bid, Jinfo, NextBid, AirFn, Ctx, St);
                            false ->
                                OpScrut = al_car(Args),
                                Sty = xa_air_v_op_type(OpScrut, Valtbl),
                                ScrutValP = xa_air_v_type_is_p(Sty, "val"),
                                RevRest = lists:reverse(al_cdr(Args)),
                                DefBref = al_car(RevRest),
                                Arms = lists:reverse(al_cdr(RevRest)),
                                xa_be_x64_emit_switch_arms(Bid, OpScrut, ScrutValP, Arms, DefBref, NextBid, AirFn, Ctx, St)
                        end;
                        false -> case (Opstr =:= "ret") of
                            true -> xa_be_x64_emit_ret(Args, AirFn, Ctx, St);
                            false -> case ((Opstr =:= "tailcall") orelse (Opstr =:= "tailcall.u")) of
                                true -> Cname = xa_air_v_callee_name(Args),
                                Flbl = xa_be_x64_fn_lbl(Cname, FnLblMap),
                                Tg = xa_be_x64_retguard_code(xa_air_term_attrs(Term)),
                                Td = case (al_len(Ctx) > 13) of
                                    true -> al_at(Ctx, 13);
                                    false -> nil
                                end,
                                St0 = case (not al_null(xa_air_int_abi_attr(Term))) of
                                    true ->
                                        xa_be_x64_emit_abi_args_setup(
                                            Term,
                                            al_cdr(Args),
                                            nil,
                                            Valtbl,
                                            LocMap,
                                            Vmap,
                                            Fr,
                                            DataMap,
                                            Td,
                                            true,
                                            St
                                        );
                                    false -> xa_be_x64_emit_fixed_args_setup(al_cdr(Args), nil, Valtbl, LocMap, Vmap, Fr, DataMap, St)
                                end,
                                St1 = begin
                                    _Th1_1 = St0,
                                    _Th2_1 = xa_be_x64_emit_prof_exit(Fr, _Th1_1),
                                    xa_be_x64_emit_epilogue(Fr, _Th2_1)
                                end,
                                case (Tg =:= nil orelse Tg =:= []) of
                                    true -> xa_be_x64_emit([7, Flbl], St1);
                                    false ->
                                        _Th1_2 = St1,
                                        _Th2_2 = xa_be_x64_emit([15, 11, Flbl], _Th1_2),
                                        _Th3 = xa_be_x64_emit([4, 0, Tg], _Th2_2),
                                        xa_be_x64_emit([7, "rt_tail_guard"], _Th3)
                                end;
                                false -> case (Opstr =:= "tailcall.clo") of
                                    true -> xa_be_x64_emit_tailcall_clo(Args, xa_air_term_attrs(Term), AirFn, Ctx, St);
                                    false -> case (Opstr =:= "tailcall.rt") of
                                        true -> xa_be_x64_lower_term_tailcall_rt(Args, Term, Valtbl, LocMap, Vmap, Fr, DataMap, St);
                                        false -> case (Opstr =:= "h.catch-ret") of
                                            true -> xa_be_x64_lower_term_catch_ret(Args, LocMap, Vmap, Fr, DataMap, St);
                                            false -> case (Opstr =:= "trap") of
                                                true -> xa_be_x64_lower_term_trap(Args, AirFn, LocMap, Vmap, Fr, DataMap, St);
                                                false -> case (Opstr =:= "unreachable") of
                                                    true -> xa_be_x64_emit_trap_call("rt_err_type", Fr, St);
                                                    false -> error(("Unknown AIR terminator: " ++ Opstr))
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Lower a `tailcall.rt` terminator (variadic RT ABI via (argc, argv_ptr) or SysV fixed-arg ABI).
xa_be_x64_lower_term_tailcall_rt(Args, Term, Valtbl, LocMap, Vmap, Fr, DataMap, St) ->
    RtName = xa_air_v_callee_name(Args),
    Cargs = al_cdr(Args),
    VarP = xa_be_x64_rt_variadic_p(RtName),
    Tg = xa_be_x64_retguard_code(xa_air_term_attrs(Term)),
    case al_truthy(VarP) of
        true ->
            Argc = xa_list_len(Cargs),
            St1 = begin
                _Th1 = St,
                _Th2 = xa_be_x64_stage_argv_loop(Cargs, 0, Argc, Fr, LocMap, Vmap, DataMap, _Th1),
                _Th3 = xa_be_x64_emit([4, 7, Argc], _Th2),
                _Th4 = xa_be_x64_emit(
                    case (Argc =:= 0) of
                        true -> [4, 6, 0];
                        false -> [14, 6, 5, xa_be_x64_stage_argv_off(Fr, Argc)]
                    end,
                    _Th3
                ),
                _Th5 = xa_be_x64_emit([150, 224, 0], _Th4),
                _Th6 = xa_be_x64_emit([9, RtName], _Th5),
                xa_be_x64_scrub_stage_slots(Argc, Fr, _Th6)
            end,
            case (Tg =:= nil orelse Tg =:= []) of
                true -> xa_be_x64_emit_mv_fwd_epilogue(Fr, St1);
                false ->
                    _Th1_1 = St1,
                    _Th2_1 = xa_be_x64_emit([4, 11, Tg], _Th1_1),
                    _Th3_1 = xa_be_x64_emit([9, "rt_tail_guard_chk"], _Th2_1),
                    _Th4_1 = xa_be_x64_emit_prof_exit(Fr, _Th3_1),
                    _Th5_1 = xa_be_x64_emit_epilogue(Fr, _Th4_1),
                    xa_be_x64_emit([21], _Th5_1)
            end;
        false ->
            St1_1 = begin
                _Th1_2 = St,
                _Th2_2 = xa_be_x64_emit_fixed_args_setup(Cargs, nil, Valtbl, LocMap, Vmap, Fr, DataMap, _Th1_2),
                _Th3_2 = xa_be_x64_emit_prof_exit(Fr, _Th2_2),
                xa_be_x64_emit_epilogue(Fr, _Th3_2)
            end,
            case (Tg =:= nil orelse Tg =:= []) of
                true -> xa_be_x64_emit([7, RtName], St1_1);
                false ->
                    _Th1_3 = St1_1,
                    _Th2_3 = xa_be_x64_emit([15, 11, RtName], _Th1_3),
                    _Th3_3 = xa_be_x64_emit([4, 0, Tg], _Th2_3),
                    xa_be_x64_emit([7, "rt_tail_guard"], _Th3_3)
            end
    end.

%% Emit a list of x86-64 IR instructions sequentially into codegen state `st`.
% local
xa_be_x64_emit_seq(Xs, St) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> St;
        false -> xa_be_x64_emit_seq(al_cdr(Xs), xa_be_x64_emit(al_car(Xs), St))
    end.

%% Lower an `h.catch-ret` terminator unwinding active arenas and returning 0/1/N values to the handler.
xa_be_x64_lower_term_catch_ret(Args, LocMap, Vmap, Fr, DataMap, St) ->
    M = xa_list_len(Args),
    case (M =:= 0) of
        true -> xa_be_x64_emit_seq([[150, 224, 0], [4, 7, 7], [7, "rt_unwind_return"]], St);
        false -> case (M =:= 1) of
            true -> _Th1 = St,
            _Th2 = xa_be_x64_emit([150, 224, 0], _Th1),
            _Th3 = xa_be_x64_load_op_gpr(al_car(Args), 7, LocMap, Vmap, Fr, true, DataMap, _Th2),
            xa_be_x64_emit([7, "rt_unwind_return"], _Th3);
            false -> LnoaR = xa_be_x64_new_lbl(".Lcrna_", St),
            Lnoa = al_car(LnoaR),
            St1 = xa_be_x64_store_mv_extra(Args, 0, true, LocMap, Vmap, Fr, DataMap, al_cdr(LnoaR)),
            MvPairs = xa_be_x64_mv_reg_pairs_typed(Args, ["rdi", "rdx", "rcx", "r8"], true, LocMap, Vmap, nil, nil),
            Movs = case al_null(al_car(MvPairs)) of
                true -> nil;
                false -> xa_air_ra_resolve_parcopy(al_car(MvPairs), "r11")
            end,
            _Th1_1 = case ((is_list(Movs) andalso Movs =/= []) andalso (al_car(Movs) =:= err)) of
                true -> error(("catch-ret parcopy err: " ++ al_nth(1, Movs)));
                false -> xa_be_x64_emit_parcopy_movs(Movs, Fr, St1)
            end,
            _Th2_1 = xa_be_x64_load_imm_typed_args(al_cdr(MvPairs), LocMap, Vmap, Fr, DataMap, _Th1_1),
            xa_be_x64_emit_seq(
                [
                    [70, 9, 208],
                    [10, 9, 0],
                    [5, "e", "rt_unwind_return"],
                    [70, 0, 65496],
                    [10, 0, 0],
                    [5, "e", Lnoa],
                    [18, 7],
                    [18, 2],
                    [18, 1],
                    [18, 8],
                    [18, 9],
                    [1, 10, 4],
                    [31, 4, -16],
                    [18, 10],
                    [12, 4, 8],
                    [2, 7, 9, 8],
                    [1, 6, 9],
                    [9, "rt_arena_unwind_to"],
                    [11, 4, 8],
                    [19, 10],
                    [1, 4, 10],
                    [19, 9],
                    [19, 8],
                    [19, 1],
                    [19, 2],
                    [19, 7],
                    [0, Lnoa],
                    [4, 11, M],
                    [71, 216, 11],
                    [2, 10, 9, 16],
                    [71, 224, 10],
                    [2, 10, 9, 0],
                    [71, 208, 10],
                    [2, 5, 9, 8],
                    [2, 4, 9, 16],
                    [2, 11, 9, 24],
                    [1, 0, 7],
                    [60, 11]
                ],
                _Th2_1
            )
        end
    end.

%% Lower a `trap` terminator (user `error` w/ argv, typed `i64`-guard trap w/ bad value, or unary rt_err_* trap).
xa_be_x64_lower_term_trap(Args, AirFn, LocMap, Vmap, Fr, DataMap, St) ->
    Kind = al_str(xa_air_v_op_arg1(al_car(Args))),
    case (Kind =:= "leaf_bail") of
        true -> xa_be_x64_leaf_bail_lower(DataMap, St);
        false -> case (Kind =:= "user") of
            true -> Targs = al_cdr(Args),
            Argc = xa_list_len(Targs),
            St1 = xa_be_x64_stage_argv_loop(Targs, 0, Argc, Fr, LocMap, Vmap, DataMap, St),
            St2 = case ((Argc > 0) andalso
                al_truthy(xa_be_x64_fr_counted_p(Fr)) andalso
                al_truthy(xa_cmod_o2_p(al_nth(2, St1))) andalso
                (xa_be_x64_fr_n_tot(Fr) =< 50) andalso
                al_truthy(begin
                    Fblks = xa_air_fn_blocks(AirFn),
                    (not al_truthy(xa_be_x64_fn_has_handler_p(Fblks, 0, xa_air_v_nblks(Fblks))))
                end)) of
                true ->
                    xa_be_x64_emit_nil_gc_range(
                        xa_list_len(xa_be_x64_fr_saved_roots(Fr)),
                        xa_be_x64_fr_stage_start(Fr),
                        St1
                    );
                false -> St1
            end,
            _Th1 = St2,
            _Th2 = xa_be_x64_emit([4, 7, Argc], _Th1),
            _Th3 = xa_be_x64_emit(
                case (Argc =:= 0) of
                    true -> [4, 6, 0];
                    false -> [14, 6, 5, xa_be_x64_stage_argv_off(Fr, Argc)]
                end,
                _Th2
            ),
            xa_be_x64_emit_trap_call("rt_b_error", Fr, _Th3);
            false -> case ((Kind =:= "i64") andalso al_pairp(al_cdr(Args))) of
                true -> _Th1_1 = St,
                _Th2_1 = xa_be_x64_load_op_gpr(al_nth(1, Args), 7, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                _Th3_1 = xa_be_x64_emit([1, 6, 7], _Th2_1),
                xa_be_x64_emit_trap_call(xa_be_x64_trap_label(Kind), Fr, _Th3_1);
                false -> xa_be_x64_emit_trap_call(xa_be_x64_trap_label(Kind), Fr, St)
            end
        end
    end.

%% Gather RA locations, resolved x64 operands, and liveness flags for a catch handler block's parameters.
xa_be_x64_collect_handler_params(Params, LocMap, Vmap, Fr, RaAcc, XlAcc, LiveAcc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> [lists:reverse(RaAcc), lists:reverse(XlAcc), lists:reverse(LiveAcc)];
        false ->
            Pname = xa_air_v_param_name(al_car(Params)),
            Vid = xa_air_ra_vmap_get(Vmap, Pname),
            LiveP = xa_be_x64_live_vid_p(xa_be_x64_fr_live_m(Fr), Vid),
            Raloc = maps:get(Vid, LocMap, nil),
            Xloc = xa_be_x64_resolve_loc(Raloc, Fr),
            xa_be_x64_collect_handler_params(
                al_cdr(Params),
                LocMap,
                Vmap,
                Fr,
                al_cons(Raloc, RaAcc),
                al_cons(Xloc, XlAcc),
                al_cons(LiveP, LiveAcc)
            )
    end.

%% Emit catch-handler landing-pad prologue: restore callee-saved roots, scrub non-payload caller-saved regs
%% (TC catch pointers and dead thrower regs), and receive caught payloads while clearing the MV marker.
xa_be_x64_emit_handler_entry(Blk, Ctx, St) ->
    Fr = al_at(Ctx, 4),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    Params = xa_air_blk_params(Blk),
    Np = xa_list_len(Params),
    St0 = xa_be_x64_restore_roots_counted(xa_be_x64_fr_saved_roots(Fr), 0, St),
    St1 = xa_be_x64_emit_seq([[163, 6, 6], [163, 7, 7], [163, 9, 9], [163, 10, 10]], St0),
    case (Np =:= 0) of
        true -> xa_be_x64_emit_seq([[163, 1, 1], [163, 2, 2], [163, 8, 8], [150, 224, 0]], St1);
        false -> case (Np =:= 1) of
            true -> P0 = al_car(Params),
            Pname = xa_air_v_param_name(P0),
            Live0 = xa_be_x64_vname_live_p(Pname, Vmap, xa_be_x64_fr_live_m(Fr)),
            St1b = xa_be_x64_emit_seq([[163, 1, 1], [163, 2, 2], [163, 8, 8]], St1),
            St2 = case al_truthy(Live0) of
                true -> xa_be_x64_store_gpr(xa_be_x64_vreg_loc(Pname, LocMap, Vmap, Fr), 0, St1b);
                false -> St1b
            end,
            xa_be_x64_emit([150, 224, 0], St2);
            false -> Hp = xa_be_x64_collect_handler_params(Params, LocMap, Vmap, Fr, nil, nil, nil),
            St2_1 = xa_be_x64_emit_mv_gpr_recv_core(al_nth(0, Hp), al_nth(1, Hp), al_nth(2, Hp), Fr, nil, St1),
            xa_be_x64_scrub_unused_mv_regs(al_nth(1, Hp), al_nth(2, Hp), 0, St2_1)
        end
    end.

%% Classify a narrow l.load*/l.loadx plus the single-use l.zext/l.sext of its result as one fused load: 'zext (emit
%% the zero-extending load) or 'sext (the plain movsx/movsxd load already sign-extends to 64 bits), else nil.
xa_be_x64_fusible_load_ext_kind(Ins0, Ins1, UseCntM) ->
    Op1Raw = xa_air_inst_op(Ins1),
    Op1 = case is_list(Op1Raw) of
        true -> Op1Raw;
        false -> al_str(Op1Raw)
    end,
    Ek = case (Op1 =:= "l.zext") of
        true -> zext;
        false -> case (Op1 =:= "l.sext") of
            true -> sext;
            false -> nil
        end
    end,
    case (Ek =:= nil orelse Ek =:= []) of
        true -> nil;
        false ->
            Op0Raw = xa_air_inst_op(Ins0),
            Op0 = case is_list(Op0Raw) of
                true -> Op0Raw;
                false -> al_str(Op0Raw)
            end,
            case (not ((Op0 =:= "l.load") orelse
                (Op0 =:= "l.load.imm") orelse
                (Op0 =:= "l.load.vol") orelse
                (Op0 =:= "l.load.acq") orelse
                (Op0 =:= "l.load.sc") orelse
                (Op0 =:= "l.loadx"))) of
                true -> nil;
                false ->
                    D0s = xa_air_inst_dsts(Ins0),
                    D1s = xa_air_inst_dsts(Ins1),
                    case (not ((is_list(D0s) andalso D0s =/= []) andalso
                        al_null(al_cdr(D0s)) andalso
                        (is_list(D1s) andalso D1s =/= []) andalso
                        al_null(al_cdr(D1s)))) of
                        true -> nil;
                        false ->
                            Ld0 = al_car(D0s),
                            Vname = xa_air_v_dst_name(Ld0),
                            Dty0 = al_str(xa_air_v_dst_type(Ld0)),
                            Args0 = xa_air_inst_args(Ins0),
                            HasTy0 = ((is_list(Args0) andalso Args0 =/= []) andalso (xa_air_v_op_tag(al_car(Args0)) =:= 'imm-type')),
                            Mty0 = case al_truthy(HasTy0) of
                                true -> al_str(xa_air_v_op_arg1(al_car(Args0)));
                                false -> Dty0
                            end,
                            Args1 = xa_air_inst_args(Ins1),
                            HasTy1 = ((is_list(Args1) andalso Args1 =/= []) andalso (xa_air_v_op_tag(al_car(Args1)) =:= 'imm-type')),
                            Src1 = case al_truthy(HasTy1) of
                                true -> al_nth(1, Args1);
                                false -> al_car(Args1)
                            end,
                            Dty1 = al_str(xa_air_v_dst_type(al_car(D1s))),
                            case ((xa_be_x64_use_cnt(UseCntM, Vname) =:= 1) andalso
                                (xa_air_v_op_tag(Src1) =:= var) andalso
                                (xa_air_v_op_arg1(Src1) =:= Vname) andalso
                                al_truthy(case (Ek =:= zext) of
                                    true ->
                                        (((Mty0 =:= "i8") andalso (Dty0 =:= "i8") andalso ((Dty1 =:= "i64") orelse (Dty1 =:= "i32"))) orelse
                                            ((Mty0 =:= "i16") andalso (Dty0 =:= "i16") andalso ((Dty1 =:= "i64") orelse (Dty1 =:= "i32"))) orelse
                                            ((Mty0 =:= "i32") andalso (Dty0 =:= "i32") andalso (Dty1 =:= "i64")));
                                    false ->
                                        ((Mty0 =:= Dty0) andalso
                                            (Dty1 =:= "i64") andalso
                                            ((Mty0 =:= "i8") orelse (Mty0 =:= "i16") orelse (Mty0 =:= "i32")))
                                end)) of
                                true -> Ek;
                                false -> nil
                            end
                    end
            end
    end.

%% Fuse a single-use integer comparison immediately feeding `l.select` into direct `cmp` + `cmovcc`,
%% avoiding `setcc` + `movzx` + `test` materialization while respecting operand aliasing and flag safety.
xa_be_x64_try_cmp_select(Ins0, Ins1, Ctx, St) ->
    Op1Raw = xa_air_inst_op(Ins1),
    Op1 = case is_list(Op1Raw) of
        true -> Op1Raw;
        false -> al_str(Op1Raw)
    end,
    case (not (Op1 =:= "l.select")) of
        true -> nil;
        false ->
            Op0Raw = xa_air_inst_op(Ins0),
            Op0 = case is_list(Op0Raw) of
                true -> Op0Raw;
                false -> al_str(Op0Raw)
            end,
            case (not al_truthy(xa_be_x64_cmp_op_p(Op0))) of
                true -> nil;
                false ->
                    D0s = xa_air_inst_dsts(Ins0),
                    D1s = xa_air_inst_dsts(Ins1),
                    A1s = xa_air_inst_args(Ins1),
                    case (not ((is_list(D0s) andalso D0s =/= []) andalso
                        al_null(al_cdr(D0s)) andalso
                        (is_list(D1s) andalso D1s =/= []) andalso
                        al_null(al_cdr(D1s)) andalso
                        (is_list(A1s) andalso A1s =/= []) andalso
                        (xa_air_v_op_tag(al_car(A1s)) =:= var))) of
                        true -> nil;
                        false ->
                            Cname = xa_air_v_dst_name(al_car(D0s)),
                            case (not ((xa_air_v_op_arg1(al_car(A1s)) =:= Cname) andalso
                                (xa_be_x64_use_cnt(al_at(Ctx, 8), Cname) =:= 1))) of
                                true -> nil;
                                false ->
                                    DataMap = al_at(Ctx, 1),
                                    LocMap = al_at(Ctx, 2),
                                    Vmap = al_at(Ctx, 3),
                                    Fr = al_at(Ctx, 4),
                                    DstXloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(al_car(D1s)), LocMap, Vmap, Fr),
                                    Dg = xa_be_x64_op_gpr_id(DstXloc),
                                    OpT = al_nth(1, A1s),
                                    OpF = al_nth(2, A1s),
                                    case (not ((Dg >= 0) andalso
                                        al_truthy(xa_be_x64_sel_arm_ok_p(OpT, LocMap, Vmap, Fr)) andalso
                                        al_truthy(xa_be_x64_sel_arm_ok_p(OpF, LocMap, Vmap, Fr)))) of
                                        true -> nil;
                                        false ->
                                            A0s = xa_air_inst_args(Ins0),
                                            OpA = al_nth(0, A0s),
                                            OpB = al_nth(1, A0s),
                                            Ag = xa_be_x64_sel_op_gpr(OpA, LocMap, Vmap, Fr),
                                            Bg = xa_be_x64_sel_op_gpr(OpB, LocMap, Vmap, Fr),
                                            Tg = xa_be_x64_sel_op_gpr(OpT, LocMap, Vmap, Fr),
                                            Fg = xa_be_x64_sel_op_gpr(OpF, LocMap, Vmap, Fr),
                                            SafeT = case (Tg >= 0) of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    xa_be_x64_const_flags_safe_p(OpT)
                                            end,
                                            SafeF = case (Fg >= 0) of
                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                _ ->
                                                    xa_be_x64_const_flags_safe_p(OpF)
                                            end,
                                            Cc0 = xa_be_x64_cmp_op_cc(Op0),
                                            DgFree = ((not (Dg =:= Ag)) andalso (not (Dg =:= Bg))),
                                            case ((Dg =:= Tg) andalso (Dg =:= Fg)) of
                                                true -> St;
                                                false -> case ((Dg =:= Tg) andalso al_truthy(SafeF)) of
                                                    true -> Cres = xa_be_x64_emit_cmp_flags_cc(Cc0, [Dg], OpA, OpB, LocMap, Vmap, Fr, DataMap, St),
                                                    Inv = xa_be_x64_invert_cc(al_car(Cres)),
                                                    S1 = case (Fg >= 0) of
                                                        true -> al_cdr(Cres);
                                                        false -> xa_be_x64_load_const_reg(OpF, 11, nil, DataMap, al_cdr(Cres))
                                                    end,
                                                    xa_be_x64_emit(
                                                        [
                                                            76,
                                                            Inv,
                                                            Dg,
                                                            case (Fg >= 0) of
                                                                true -> Fg;
                                                                false -> 11
                                                            end
                                                        ],
                                                        S1
                                                    );
                                                    false -> case ((Dg =:= Fg) andalso al_truthy(SafeT)) of
                                                        true -> Cres_1 = xa_be_x64_emit_cmp_flags_cc(Cc0, [Dg], OpA, OpB, LocMap, Vmap, Fr, DataMap, St),
                                                        Eff = al_car(Cres_1),
                                                        S1_1 = case (Tg >= 0) of
                                                            true -> al_cdr(Cres_1);
                                                            false -> xa_be_x64_load_const_reg(OpT, 11, nil, DataMap, al_cdr(Cres_1))
                                                        end,
                                                        xa_be_x64_emit(
                                                            [
                                                                76,
                                                                Eff,
                                                                Dg,
                                                                case (Tg >= 0) of
                                                                    true -> Tg;
                                                                    false -> 11
                                                                end
                                                            ],
                                                            S1_1
                                                        );
                                                        false -> case (al_truthy(DgFree) andalso al_truthy(SafeT)) of
                                                            true -> S0 = xa_be_x64_emit_sel_load_gpr(OpF, Dg, Fg, DataMap, St),
                                                            Forb = case (Tg >= 0) of
                                                                true -> [Dg, Tg];
                                                                false -> [Dg]
                                                            end,
                                                            Cres_2 = xa_be_x64_emit_cmp_flags_cc(Cc0, Forb, OpA, OpB, LocMap, Vmap, Fr, DataMap, S0),
                                                            Eff_1 = al_car(Cres_2),
                                                            S1_2 = case (Tg >= 0) of
                                                                true -> al_cdr(Cres_2);
                                                                false -> xa_be_x64_load_const_reg(OpT, 11, nil, DataMap, al_cdr(Cres_2))
                                                            end,
                                                            xa_be_x64_emit(
                                                                [
                                                                    76,
                                                                    Eff_1,
                                                                    Dg,
                                                                    case (Tg >= 0) of
                                                                        true -> Tg;
                                                                        false -> 11
                                                                    end
                                                                ],
                                                                S1_2
                                                            );
                                                            false -> case (al_truthy(DgFree) andalso al_truthy(SafeF)) of
                                                                true -> S0_1 = xa_be_x64_emit_sel_load_gpr(OpT, Dg, Tg, DataMap, St),
                                                                Forb_1 = case (Fg >= 0) of
                                                                    true -> [Dg, Fg];
                                                                    false -> [Dg]
                                                                end,
                                                                Cres_3 = xa_be_x64_emit_cmp_flags_cc(Cc0, Forb_1, OpA, OpB, LocMap, Vmap, Fr, DataMap, S0_1),
                                                                Inv_1 = xa_be_x64_invert_cc(al_car(Cres_3)),
                                                                S1_3 = case (Fg >= 0) of
                                                                    true -> al_cdr(Cres_3);
                                                                    false -> xa_be_x64_load_const_reg(OpF, 11, nil, DataMap, al_cdr(Cres_3))
                                                                end,
                                                                xa_be_x64_emit(
                                                                    [
                                                                        76,
                                                                        Inv_1,
                                                                        Dg,
                                                                        case (Fg >= 0) of
                                                                            true -> Fg;
                                                                            false -> 11
                                                                        end
                                                                    ],
                                                                    S1_3
                                                                );
                                                                false -> case (al_truthy(SafeT) andalso al_truthy(SafeF)) of
                                                                    true -> Cres_4 = xa_be_x64_emit_cmp_flags_cc(Cc0, nil, OpA, OpB, LocMap, Vmap, Fr, DataMap, St),
                                                                    Eff_2 = al_car(Cres_4),
                                                                    S1_4 = xa_be_x64_emit_sel_load_gpr(OpF, Dg, Fg, DataMap, al_cdr(Cres_4)),
                                                                    S2 = case (Tg >= 0) of
                                                                        true -> S1_4;
                                                                        false -> xa_be_x64_load_const_reg(OpT, 11, nil, DataMap, S1_4)
                                                                    end,
                                                                    xa_be_x64_emit(
                                                                        [
                                                                            76,
                                                                            Eff_2,
                                                                            Dg,
                                                                            case (Tg >= 0) of
                                                                                true -> Tg;
                                                                                false -> 11
                                                                            end
                                                                        ],
                                                                        S2
                                                                    );
                                                                    false -> nil
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Fuse `(l.shl idx k)` (k in 1..3) + `(l.add|l.ptr.add base s)` [+ `(l.load|l.store p disp)` [+ `l.zext`]]
%% into a single SIB `lea-sib` or indexed SIB load/store, and `(l.add|l.ptr.add base idx)` + i8 load/store into SIB.
%% Returns `(cons consumed-count new-st)` on match, else nil.
% local
xa_be_x64_try_shl_add_mem(Insts, I, N, AirFn, Ctx, St, Ins0, ShlP) ->
    D0s = xa_air_inst_dsts(Ins0),
    UseCntM = al_at(Ctx, 8),
    DataMap = al_at(Ctx, 1),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    Fr = al_at(Ctx, 4),
    case (al_truthy(ShlP) andalso
        (is_list(D0s) andalso D0s =/= []) andalso
        al_null(al_cdr(D0s)) andalso
        al_truthy(xa_be_x64_w64_p(al_str(xa_air_v_dst_type(al_car(D0s)))))) of
        true -> Sname = xa_air_v_dst_name(al_car(D0s)),
        A0s = xa_air_inst_args(Ins0),
        OpIdx = al_nth(0, A0s),
        OpK = al_nth(1, A0s),
        K = case (xa_air_v_op_tag(OpK) =:= 'imm-i') of
            true -> xa_air_v_op_arg1(OpK);
            false -> -1
        end,
        Ig = xa_be_x64_sel_op_gpr(OpIdx, LocMap, Vmap, Fr),
        case (not (is_number(K) andalso
            (K >= 1) andalso
            (K =< 3) andalso
            (Ig >= 0) andalso
            (not ((Ig band 7) =:= 4)) andalso
            (xa_be_x64_use_cnt(UseCntM, Sname) =:= 1))) of
            true -> nil;
            false ->
                Ins1 = xa_air_v_inst_at(Insts, al_wrap((I + 1))),
                Op1Raw = xa_air_inst_op(Ins1),
                Op1 = case is_list(Op1Raw) of
                    true -> Op1Raw;
                    false -> al_str(Op1Raw)
                end,
                D1s = xa_air_inst_dsts(Ins1),
                case (not (((Op1 =:= "l.add") orelse (Op1 =:= "l.ptr.add")) andalso
                    (is_list(D1s) andalso D1s =/= []) andalso
                    al_null(al_cdr(D1s)) andalso
                    al_truthy(xa_be_x64_w64_p(al_str(xa_air_v_dst_type(al_car(D1s))))))) of
                    true -> nil;
                    false ->
                        A1s = xa_air_inst_args(Ins1),
                        X0 = al_nth(0, A1s),
                        X1 = al_nth(1, A1s),
                        OpBase = case ((xa_air_v_op_tag(X1) =:= var) andalso (xa_air_v_op_arg1(X1) =:= Sname)) of
                            true -> X0;
                            false -> case ((xa_air_v_op_tag(X0) =:= var) andalso (xa_air_v_op_arg1(X0) =:= Sname)) of
                                true -> X1;
                                false -> nil
                            end
                        end,
                        Bg = case (OpBase =:= nil orelse OpBase =:= []) of
                            true -> -1;
                            false -> xa_be_x64_sel_op_gpr(OpBase, LocMap, Vmap, Fr)
                        end,
                        Pname = xa_air_v_dst_name(al_car(D1s)),
                        case (Bg < 0) of
                            true -> nil;
                            false ->
                                Mem3 = case ((al_wrap((I + 2)) < N) andalso
                                    (xa_be_x64_use_cnt(UseCntM, Pname) =:= 1) andalso
                                    al_truthy(xa_be_x64_sib_regs_ok_p(Bg, Ig)) andalso
                                    ((K =:= 3) orelse (K =:= 2))) of
                                    true -> xa_be_x64_try_sib_mem_tail(Insts, al_wrap((I + 2)), N, Pname, Bg, Ig, K, AirFn, Ctx, St);
                                    false -> nil
                                end,
                                case (not (Mem3 =:= nil orelse Mem3 =:= [])) of
                                    true -> al_cons(al_wrap((2 + al_car(Mem3))), al_cdr(Mem3));
                                    false ->
                                        PXloc = xa_be_x64_vreg_loc(Pname, LocMap, Vmap, Fr),
                                        Dg = xa_be_x64_op_gpr_id(PXloc),
                                        Rd = case (Dg >= 0) of
                                            true -> Dg;
                                            false -> 11
                                        end,
                                        al_cons(2, begin
    _Th1 = St,
    _Th2 = xa_be_x64_emit([148, Rd, Bg, Ig, K, 0], _Th1),
    xa_be_x64_store_gpr(PXloc, Rd, _Th2)
end)
                                end
                        end
                end
        end;
        false -> case ((not al_truthy(ShlP)) andalso
            (is_list(D0s) andalso D0s =/= []) andalso
            al_null(al_cdr(D0s)) andalso
            al_truthy(xa_be_x64_w64_p(al_str(xa_air_v_dst_type(al_car(D0s)))))) of
            true -> Pname_1 = xa_air_v_dst_name(al_car(D0s)),
            A0s_1 = xa_air_inst_args(Ins0),
            G0 = xa_be_x64_sel_op_gpr(al_nth(0, A0s_1), LocMap, Vmap, Fr),
            G1 = xa_be_x64_sel_op_gpr(al_nth(1, A0s_1), LocMap, Vmap, Fr),
            case (not ((xa_be_x64_use_cnt(UseCntM, Pname_1) =:= 1) andalso
                (al_truthy(xa_be_x64_sib_regs_ok_p(G0, G1)) orelse al_truthy(xa_be_x64_sib_regs_ok_p(G1, G0))))) of
                true -> nil;
                false ->
                    SwapP = (not al_truthy(xa_be_x64_sib_regs_ok_p(G0, G1))),
                    Sb = case al_truthy(SwapP) of
                        true -> G1;
                        false -> G0
                    end,
                    Si = case al_truthy(SwapP) of
                        true -> G0;
                        false -> G1
                    end,
                    Mem2 = xa_be_x64_try_sib_mem_tail(Insts, al_wrap((I + 1)), N, Pname_1, Sb, Si, 0, AirFn, Ctx, St),
                    case (Mem2 =:= nil orelse Mem2 =:= []) of
                        true -> nil;
                        false -> al_cons(al_wrap((1 + al_car(Mem2))), al_cdr(Mem2))
                    end
            end;
            false -> nil
        end
    end.

%% Match a trailing non-atomic `l.load`/`l.load.imm` (plus optional `l.zext`) or `l.store` consuming pointer `pname`
%% computed as `bg + ig*(1<<k)` (k in {0,2,3}) and emit one direct x86-64 SIB memory op.
xa_be_x64_try_sib_mem_tail(Insts, MIdx, N, Pname, Bg, Ig, K, AirFn, Ctx, St) ->
    Ins = xa_air_v_inst_at(Insts, MIdx),
    OpRaw = xa_air_inst_op(Ins),
    Op = case is_list(OpRaw) of
        true -> OpRaw;
        false -> al_str(OpRaw)
    end,
    Args = xa_air_inst_args(Ins),
    HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
    Rem = case al_truthy(HasTy) of
        true -> al_cdr(Args);
        false -> Args
    end,
    OpB = case (is_list(Rem) andalso Rem =/= []) of
        true -> al_nth(0, Rem);
        false -> nil
    end,
    OpOff = case ((is_list(Rem) andalso Rem =/= []) andalso al_pairp(al_cdr(Rem))) of
        true -> al_nth(1, Rem);
        false -> nil
    end,
    Disp = case ((not (OpOff =:= nil orelse OpOff =:= [])) andalso
        (xa_air_v_op_tag(OpOff) =:= 'imm-i') andalso
        al_truthy(xa_be_x64_i32_fits(xa_air_v_op_arg1(OpOff)))) of
        true -> xa_air_v_op_arg1(OpOff);
        false -> nil
    end,
    DataMap = al_at(Ctx, 1),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    Fr = al_at(Ctx, 4),
    case (not ((not (OpB =:= nil orelse OpB =:= [])) andalso
        (xa_air_v_op_tag(OpB) =:= var) andalso
        (xa_air_v_op_arg1(OpB) =:= Pname) andalso
        (not (Disp =:= nil orelse Disp =:= [])) andalso
        (not ((Bg =:= 5) andalso (Disp < 0))))) of
        true -> nil;
        false -> case ((Op =:= "l.load") orelse (Op =:= "l.load.imm")) of
            true -> Dsts = xa_air_inst_dsts(Ins),
            D0 = al_car(Dsts),
            Dty = al_str(xa_air_v_dst_type(D0)),
            Mty = case al_truthy(HasTy) of
                true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                false -> Dty
            end,
            case (((K =:= 3) orelse (K =:= 0)) andalso
                al_truthy(xa_be_x64_w64_p(Mty)) andalso
                al_truthy(xa_be_x64_w64_p(Dty))) of
                true -> Dx = xa_be_x64_vreg_loc(xa_air_v_dst_name(D0), LocMap, Vmap, Fr),
                Dg = xa_be_x64_op_gpr_id(Dx),
                Rd = case (Dg >= 0) of
                    true -> Dg;
                    false -> 11
                end,
                Lop = case (K =:= 3) of
                    true -> 44;
                    false -> 187
                end,
                al_cons(1, begin
    _Th1 = St,
    _Th2 = xa_be_x64_emit(
        case (Disp =:= 0) of
            true -> [Lop, Rd, Bg, Ig];
            false -> [Lop, Rd, Bg, Ig, Disp]
        end,
        _Th1
    ),
    xa_be_x64_store_gpr(Dx, Rd, _Th2)
end);
                false -> case (((Mty =:= "f64") orelse (Mty =:= "f32")) andalso
                    (Mty =:= Dty) andalso
                    (xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_dst_name(D0), LocMap, Vmap, Fr)) >= 0)) of
                    true -> al_cons(1, xa_be_x64_emit(
    [
        case (Mty =:= "f64") of
            true -> 196;
            false -> 197
        end,
        xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_dst_name(D0), LocMap, Vmap, Fr)),
        Bg,
        Ig,
        Disp,
        K
    ],
    St
));
                    false -> case ((K =:= 2) andalso (Mty =:= "i32") andalso (Dty =:= "i32")) of
                        true -> Ek = case (al_wrap((MIdx + 1)) < N) of
                            true -> xa_be_x64_fusible_load_ext_kind(Ins, xa_air_v_inst_at(Insts, al_wrap((MIdx + 1))), al_at(Ctx, 8));
                            false -> nil
                        end,
                        DIns = case (Ek =:= nil orelse Ek =:= []) of
                            true -> Ins;
                            false -> xa_air_v_inst_at(Insts, al_wrap((MIdx + 1)))
                        end,
                        Dx_1 = xa_be_x64_vreg_loc(xa_air_v_dst_name(al_car(xa_air_inst_dsts(DIns))), LocMap, Vmap, Fr),
                        Dg_1 = xa_be_x64_op_gpr_id(Dx_1),
                        Rd_1 = case (Dg_1 >= 0) of
                            true -> Dg_1;
                            false -> 11
                        end,
                        Opc = case (Ek =:= zext) of
                            true -> 42;
                            false -> 120
                        end,
                        al_cons(case (Ek =:= nil orelse Ek =:= []) of
    true -> 1;
    false -> 2
end, begin
    _Th1_1 = St,
    _Th2_1 = xa_be_x64_emit(
        case (Disp =:= 0) of
            true -> [Opc, Rd_1, Bg, Ig];
            false -> [Opc, Rd_1, Bg, Ig, Disp]
        end,
        _Th1_1
    ),
    xa_be_x64_store_gpr(Dx_1, Rd_1, _Th2_1)
end);
                        false -> case ((K =:= 0) andalso (Mty =:= "i8") andalso (Dty =:= "i8")) of
                            true -> Ek_1 = case (al_wrap((MIdx + 1)) < N) of
                                true -> xa_be_x64_fusible_load_ext_kind(Ins, xa_air_v_inst_at(Insts, al_wrap((MIdx + 1))), al_at(Ctx, 8));
                                false -> nil
                            end,
                            DIns_1 = case (Ek_1 =:= nil orelse Ek_1 =:= []) of
                                true -> Ins;
                                false -> xa_air_v_inst_at(Insts, al_wrap((MIdx + 1)))
                            end,
                            Dx_2 = xa_be_x64_vreg_loc(xa_air_v_dst_name(al_car(xa_air_inst_dsts(DIns_1))), LocMap, Vmap, Fr),
                            Dg_2 = xa_be_x64_op_gpr_id(Dx_2),
                            Rd_2 = case (Dg_2 >= 0) of
                                true -> Dg_2;
                                false -> 11
                            end,
                            St1 = xa_be_x64_emit(
                                case (Disp =:= 0) of
                                    true -> [40, Rd_2, Bg, Ig];
                                    false -> [40, Rd_2, Bg, Ig, Disp]
                                end,
                                St
                            ),
                            al_cons(case (Ek_1 =:= nil orelse Ek_1 =:= []) of
    true -> 1;
    false -> 2
end, xa_be_x64_store_gpr(
    Dx_2,
    Rd_2,
    case (Ek_1 =:= zext) of
        true -> St1;
        false -> xa_be_x64_wrap_reg_width(Rd_2, "i8", true, St1)
    end
));
                            false -> nil
                        end
                    end
                end
            end;
            false -> case (Op =:= "l.store") of
                true -> OpVal = al_nth(2, Rem),
                Vty = xa_air_v_op_type(OpVal, xa_air_fn_valtbl(AirFn)),
                Mty_1 = al_str(case al_truthy(HasTy) of
    true -> xa_air_v_op_arg1(al_car(Args));
    false -> case (not (Vty =:= nil orelse Vty =:= [])) of
        true -> Vty;
        false -> "i64"
    end
end),
                Sop = case ((K =:= 3) andalso al_truthy(xa_be_x64_w64_p(Mty_1))) of
                    true -> 45;
                    false -> case ((K =:= 0) andalso al_truthy(xa_be_x64_w64_p(Mty_1))) of
                        true -> 188;
                        false -> case ((K =:= 2) andalso (Mty_1 =:= "i32")) of
                            true -> 43;
                            false -> case ((K =:= 0) andalso (Mty_1 =:= "i8")) of
                                true -> 41;
                                false -> 0
                            end
                        end
                    end
                end,
                case (Sop =:= 0) of
                    true -> nil;
                    false ->
                        Vg = xa_be_x64_sel_op_gpr(OpVal, LocMap, Vmap, Fr),
                        case (Vg >= 0) of
                            true ->
                                al_cons(1, xa_be_x64_emit(
    case (Disp =:= 0) of
        true -> [Sop, Bg, Ig, Vg];
        false -> [Sop, Bg, Ig, Vg, Disp]
    end,
    St
));
                            false ->
                                al_cons(1, begin
    _Th1_2 = St,
    _Th2_2 = xa_be_x64_load_op_gpr(OpVal, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
    xa_be_x64_emit(
        case (Disp =:= 0) of
            true -> [Sop, Bg, Ig, 11];
            false -> [Sop, Bg, Ig, 11, Disp]
        end,
        _Th2_2
    )
end)
                        end
                end;
                false -> nil
            end
        end
    end.

%% Emit one widening 64x64->128-bit `mul` (63) or `imul` (64) using commutativity to avoid copies into rax/r11,
%% storing the low 64 bits (rax) to `d-lo-xloc` when non-nil and the high 64 bits (rdx) to `d-hi-xloc`.
xa_be_x64_emit_mul_wide(MulOp, OpA, OpB, DLoXloc, DHiXloc, LocMap, Vmap, Fr, DataMap, St) ->
    Ag = xa_be_x64_sel_op_gpr(OpA, LocMap, Vmap, Fr),
    Bg = xa_be_x64_sel_op_gpr(OpB, LocMap, Vmap, Fr),
    St1 = case ((Ag =:= 0) andalso (Bg >= 0)) of
        true -> xa_be_x64_emit([MulOp, Bg], St);
        false -> case ((Bg =:= 0) andalso (Ag >= 0)) of
            true -> xa_be_x64_emit([MulOp, Ag], St);
            false -> case ((Bg >= 0) andalso (not (Bg =:= 0))) of
                true -> _Th1 = St,
                _Th2 = xa_be_x64_load_op_gpr(OpA, 0, LocMap, Vmap, Fr, nil, DataMap, _Th1),
                xa_be_x64_emit([MulOp, Bg], _Th2);
                false -> case ((Ag >= 0) andalso (not (Ag =:= 0))) of
                    true -> _Th1_1 = St,
                    _Th2_1 = xa_be_x64_load_op_gpr(OpB, 0, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                    xa_be_x64_emit([MulOp, Ag], _Th2_1);
                    false -> _Th1_2 = St,
                    _Th2_2 = xa_be_x64_load_op_gpr(OpB, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
                    _Th3 = xa_be_x64_load_op_gpr(OpA, 0, LocMap, Vmap, Fr, nil, DataMap, _Th2_2),
                    xa_be_x64_emit([MulOp, 11], _Th3)
                end
            end
        end
    end,
    case (DLoXloc =:= nil orelse DLoXloc =:= []) of
        true -> xa_be_x64_store_gpr(DHiXloc, 2, St1);
        false ->
            Lg = xa_be_x64_op_gpr_id(DLoXloc),
            Hg = xa_be_x64_op_gpr_id(DHiXloc),
            case ((Lg =:= 2) andalso (Hg =:= 0)) of
                true -> _Th1_3 = St1,
                _Th2_3 = xa_be_x64_emit([1, 11, 0], _Th1_3),
                _Th3_1 = xa_be_x64_emit([1, 0, 2], _Th2_3),
                xa_be_x64_emit([1, 2, 11], _Th3_1);
                false -> case (Lg =:= 2) of
                    true -> _Th1_4 = St1,
                    _Th2_4 = xa_be_x64_store_gpr(DHiXloc, 2, _Th1_4),
                    xa_be_x64_store_gpr(DLoXloc, 0, _Th2_4);
                    false -> _Th1_5 = St1,
                    _Th2_5 = xa_be_x64_store_gpr(DLoXloc, 0, _Th1_5),
                    xa_be_x64_store_gpr(DHiXloc, 2, _Th2_5)
                end
            end
    end.

%% Fuse adjacent `(l.mul a b)` and `(l.umulh|l.mulh a b)` (in either instruction or operand order) into one widening
%% `mul`/`imul` instruction producing both low (rax) and high (rdx) 64-bit products; returns updated state or nil.
xa_be_x64_try_mul_mulh(Ins0, Ins1, Ctx, St) ->
    Op0Raw = xa_air_inst_op(Ins0),
    Op0 = case is_list(Op0Raw) of
        true -> Op0Raw;
        false -> al_str(Op0Raw)
    end,
    Op1Raw = xa_air_inst_op(Ins1),
    Op1 = case is_list(Op1Raw) of
        true -> Op1Raw;
        false -> al_str(Op1Raw)
    end,
    FwdP = ((Op0 =:= "l.mul") andalso ((Op1 =:= "l.umulh") orelse (Op1 =:= "l.mulh"))),
    RevP = ((not al_truthy(FwdP)) andalso
        (Op1 =:= "l.mul") andalso
        ((Op0 =:= "l.umulh") orelse (Op0 =:= "l.mulh"))),
    case (not (al_truthy(FwdP) orelse al_truthy(RevP))) of
        true -> nil;
        false ->
            D0s = xa_air_inst_dsts(Ins0),
            D1s = xa_air_inst_dsts(Ins1),
            case (not ((is_list(D0s) andalso D0s =/= []) andalso
                al_null(al_cdr(D0s)) andalso
                (is_list(D1s) andalso D1s =/= []) andalso
                al_null(al_cdr(D1s)) andalso
                al_truthy(xa_be_x64_w64_p(al_str(xa_air_v_dst_type(al_car(D0s))))) andalso
                al_truthy(xa_be_x64_w64_p(al_str(xa_air_v_dst_type(al_car(D1s))))))) of
                true -> nil;
                false ->
                    A0s = xa_air_inst_args(Ins0),
                    A1s = xa_air_inst_args(Ins1),
                    X0 = al_nth(0, A0s),
                    Y0 = al_nth(1, A0s),
                    X1 = al_nth(0, A1s),
                    Y1 = al_nth(1, A1s),
                    SameArgs = (((X0 =:= X1) andalso (Y0 =:= Y1)) orelse ((X0 =:= Y1) andalso (Y0 =:= X1))),
                    case (not al_truthy(SameArgs)) of
                        true -> nil;
                        false ->
                            DataMap = al_at(Ctx, 1),
                            LocMap = al_at(Ctx, 2),
                            Vmap = al_at(Ctx, 3),
                            Fr = al_at(Ctx, 4),
                            LoD = case al_truthy(FwdP) of
                                true -> al_car(D0s);
                                false -> al_car(D1s)
                            end,
                            HiD = case al_truthy(FwdP) of
                                true -> al_car(D1s);
                                false -> al_car(D0s)
                            end,
                            LoXloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(LoD), LocMap, Vmap, Fr),
                            HiXloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(HiD), LocMap, Vmap, Fr),
                            case (LoXloc =:= HiXloc) of
                                true -> error("xa-be-x64-try-mul-mulh: fused lo/hi share location");
                                false ->
                                    MulOp = case (case al_truthy(FwdP) of
                                        true -> Op1;
                                        false -> Op0
                                    end =:= "l.umulh") of
                                        true -> 63;
                                        false -> 64
                                    end,
                                    xa_be_x64_emit_mul_wide(MulOp, X0, Y0, LoXloc, HiXloc, LocMap, Vmap, Fr, DataMap, St)
                            end
                    end
            end
    end.

%% Fuse `(= (t T) (l.trunc (type T) src))` + `(l.store (type T) base off (var t))` (non-volatile only) when `t` has
%% 1 use, `T` is `i8`/`i16`/`i32`, and `src` lives in a GPR (never clobbered by `emit-store` address materialization).
% local
xa_be_x64_try_trunc_store(Ins, Ins1, Ctx, St) ->
    Op0 = al_str(xa_air_inst_op(Ins)),
    Op1 = al_str(xa_air_inst_op(Ins1)),
    case (not ((Op0 =:= "l.trunc") andalso (Op1 =:= "l.store"))) of
        true -> nil;
        false ->
            D0s = xa_air_inst_dsts(Ins),
            A0 = xa_air_inst_args(Ins),
            A1 = xa_air_inst_args(Ins1),
            case (not ((is_list(D0s) andalso D0s =/= []) andalso
                al_null(al_cdr(D0s)) andalso
                (is_list(A0) andalso A0 =/= []) andalso
                al_pairp(al_cdr(A0)) andalso
                (xa_air_v_op_tag(al_car(A0)) =:= 'imm-type') andalso
                (is_list(A1) andalso A1 =/= []) andalso
                al_pairp(al_cdr(A1)) andalso
                al_pairp(al_cdr(al_cdr(A1))) andalso
                al_pairp(al_cdr(al_cdr(al_cdr(A1)))) andalso
                (xa_air_v_op_tag(al_car(A1)) =:= 'imm-type'))) of
                true -> nil;
                false ->
                    Tn = xa_air_v_dst_name(al_car(D0s)),
                    Tty = al_str(xa_air_v_op_arg1(al_car(A0))),
                    Src = al_nth(1, A0),
                    Sty = al_str(xa_air_v_op_arg1(al_car(A1))),
                    Base = al_nth(1, A1),
                    Off = al_nth(2, A1),
                    Val = al_nth(3, A1),
                    Uc = xa_be_x64_use_cnt(al_at(Ctx, 8), Tn),
                    Sg = case (xa_air_v_op_tag(Src) =:= var) of
                        true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(Src), al_at(Ctx, 2), al_at(Ctx, 3), al_at(Ctx, 4)));
                        false -> -1
                    end,
                    case ((Tty =:= Sty) andalso
                        ((Tty =:= "i8") orelse (Tty =:= "i16") orelse (Tty =:= "i32")) andalso
                        (Sg >= 0) andalso
                        (not (Sg =:= 11)) andalso
                        (Uc =:= 1) andalso
                        (xa_air_v_op_tag(Val) =:= var) andalso
                        (xa_air_v_op_arg1(Val) =:= Tn) andalso
                        (not ((xa_air_v_op_tag(Base) =:= var) andalso (xa_air_v_op_arg1(Base) =:= Tn))) andalso
                        (not ((xa_air_v_op_tag(Off) =:= var) andalso (xa_air_v_op_arg1(Off) =:= Tn)))) of
                        true ->
                            xa_be_x64_emit_store(
                                [al_car(A1), Base, Off, Src],
                                nil,
                                al_at(Ctx, 2),
                                al_at(Ctx, 3),
                                al_at(Ctx, 4),
                                al_at(Ctx, 1),
                                St
                            );
                        false -> nil
                    end
            end
    end.

%% Sequentially lower a block's non-fused instructions, threading RA instruction positions for arena scrubbing.
%% Fast-paths multi-instruction fusion checks by opcode prefix byte so ordinary instructions pay O(1) dispatch.
xa_be_x64_lower_blk_insts(Insts, I, N, Bstart, AirFn, Ctx, St0) ->
    case (I >= N) of
        true -> xa_dws_x64_ckpt_end(Insts, N, St0);
        false ->
            St = xa_dws_x64_ckpt_at(Insts, I, St0),
            Ins = xa_air_v_inst_at(Insts, I),
            Op0Raw = xa_air_inst_op(Ins),
            Opstr = case is_list(Op0Raw) of
                true -> Op0Raw;
                false -> al_str(Op0Raw)
            end,
            Oplen = al_len(Opstr),
            C0 = case (Oplen > 0) of
                true -> al_at(Opstr, 0);
                false -> 0
            end,
            C2 = case (Oplen > 2) of
                true -> al_at(Opstr, 2);
                false -> 0
            end,
            Rmw = xa_be_x64_rmw_entry(Ctx, Ins),
            HasNext = ((al_wrap((I + 1)) < N) andalso
                (not al_truthy(xa_be_x64_rmw_near_p(Ctx, Insts, al_wrap((I + 1)), al_wrap((I + 4)), N)))),
            Ins1 = case al_truthy(HasNext) of
                true -> xa_air_v_inst_at(Insts, al_wrap((I + 1)));
                false -> nil
            end,
            Vfused = case (al_truthy(HasNext) andalso (C0 =:= 118)) of
                true -> xa_be_x64_try_vload_widen(Ins, Ins1, Ctx, St);
                false -> nil
            end,
            Rot = case (al_truthy(HasNext) andalso (C0 =:= 108) andalso (C2 =:= 115)) of
                true -> xa_be_x64_try_rotate(Insts, I, N, AirFn, Ctx, St);
                false -> nil
            end,
            Adc = case (al_truthy(HasNext) andalso (C0 =:= 108) andalso (C2 =:= 97) andalso (Opstr =:= "l.add.c")) of
                true -> xa_be_x64_try_addc_adc(Insts, I, N, Ctx, St);
                false -> nil
            end,
            Lek = case (al_truthy(HasNext) andalso (C0 =:= 108) andalso (C2 =:= 108)) of
                true -> xa_be_x64_fusible_load_ext_kind(Ins, Ins1, al_at(Ctx, 8));
                false -> nil
            end,
            TsSt = case (al_truthy(HasNext) andalso (C0 =:= 108) andalso (C2 =:= 116)) of
                true -> xa_be_x64_try_trunc_store(Ins, Ins1, Ctx, St);
                false -> nil
            end,
            case (Rmw =:= skip) of
                true -> xa_be_x64_lower_blk_insts(Insts, al_wrap((I + 1)), N, Bstart, AirFn, Ctx, St);
                false -> case (not (Rmw =:= nil orelse Rmw =:= [])) of
                    true -> xa_be_x64_lower_blk_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Bstart,
                        AirFn,
                        Ctx,
                        xa_be_x64_emit_rmw(Rmw, Ctx, St)
                    );
                    false -> case (not (Rot =:= nil orelse Rot =:= [])) of
                        true -> xa_be_x64_lower_blk_insts(Insts, al_wrap((I + 3)), N, Bstart, AirFn, Ctx, Rot);
                        false -> case (not (Adc =:= nil orelse Adc =:= [])) of
                            true -> xa_be_x64_lower_blk_insts(Insts, al_wrap((I + 4)), N, Bstart, AirFn, Ctx, Adc);
                            false -> case (not (Vfused =:= nil orelse Vfused =:= [])) of
                                true -> xa_be_x64_lower_blk_insts(Insts, al_wrap((I + 2)), N, Bstart, AirFn, Ctx, Vfused);
                                false -> case (not (TsSt =:= nil orelse TsSt =:= [])) of
                                    true -> xa_be_x64_lower_blk_insts(Insts, al_wrap((I + 2)), N, Bstart, AirFn, Ctx, TsSt);
                                    false -> case (not (Lek =:= nil orelse Lek =:= [])) of
                                        true -> Zd0 = al_car(xa_air_inst_dsts(Ins1)),
                                        ZextP = (Lek =:= zext),
                                        Zd0Xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(Zd0), al_at(Ctx, 2), al_at(Ctx, 3), al_at(Ctx, 4)),
                                        Dty0 = xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins))),
                                        St1 = case (Opstr =:= "l.loadx") of
                                            true ->
                                                xa_be_x64_emit_loadx_ex(
                                                    Zd0Xloc,
                                                    xa_air_inst_args(Ins),
                                                    Dty0,
                                                    ZextP,
                                                    al_at(Ctx, 2),
                                                    al_at(Ctx, 3),
                                                    al_at(Ctx, 4),
                                                    al_at(Ctx, 1),
                                                    St
                                                );
                                            false ->
                                                xa_be_x64_emit_load_ex(
                                                    Zd0Xloc,
                                                    xa_air_inst_args(Ins),
                                                    Dty0,
                                                    ((Opstr =:= "l.load.acq") orelse (Opstr =:= "l.load.sc")),
                                                    ZextP,
                                                    al_at(Ctx, 2),
                                                    al_at(Ctx, 3),
                                                    al_at(Ctx, 4),
                                                    al_at(Ctx, 1),
                                                    St
                                                )
                                        end,
                                        xa_be_x64_lower_blk_insts(Insts, al_wrap((I + 2)), N, Bstart, AirFn, Ctx, St1);
                                        false -> MmSt = case ((al_wrap((I + 1)) < N) andalso (C0 =:= 108) andalso ((C2 =:= 109) orelse (C2 =:= 117))) of
                                            true -> xa_be_x64_try_mul_mulh(Ins, xa_air_v_inst_at(Insts, al_wrap((I + 1))), Ctx, St);
                                            false -> nil
                                        end,
                                        case (not (MmSt =:= nil orelse MmSt =:= [])) of
                                            true -> xa_be_x64_lower_blk_insts(Insts, al_wrap((I + 2)), N, Bstart, AirFn, Ctx, MmSt);
                                            false ->
                                                CsSt = case (al_truthy(HasNext) andalso
                                                    (C0 =:= 108) andalso
                                                    ((C2 =:= 101) orelse (C2 =:= 110) orelse (C2 =:= 108) orelse (C2 =:= 103) orelse (C2 =:= 117))) of
                                                    true -> xa_be_x64_try_cmp_select(Ins, Ins1, Ctx, St);
                                                    false -> nil
                                                end,
                                                case (not (CsSt =:= nil orelse CsSt =:= [])) of
                                                    true -> xa_be_x64_lower_blk_insts(Insts, al_wrap((I + 2)), N, Bstart, AirFn, Ctx, CsSt);
                                                    false ->
                                                        ShlP = ((C2 =:= 115) andalso (Opstr =:= "l.shl")),
                                                        Sam = case (al_truthy(HasNext) andalso
                                                            (C0 =:= 108) andalso
                                                            (al_truthy(ShlP) orelse
                                                                ((C2 =:= 97) andalso (Opstr =:= "l.add")) orelse
                                                                ((C2 =:= 112) andalso (Opstr =:= "l.ptr.add")))) of
                                                            true -> xa_be_x64_try_shl_add_mem(Insts, I, N, AirFn, Ctx, St, Ins, ShlP);
                                                            false -> case (al_truthy(HasNext) andalso (C0 =:= 108) andalso (C2 =:= 97) andalso (Opstr =:= "l.alloca")) of
                                                                true -> xa_be_x64_try_fpx_alloca_call(Insts, I, N, Bstart, AirFn, Ctx, St);
                                                                false -> case (al_truthy(HasNext) andalso (C0 =:= 99) andalso (Opstr =:= "call.rt")) of
                                                                    true -> xa_be_x64_try_fpx_scratch_call(Insts, I, N, Bstart, AirFn, Ctx, St);
                                                                    false -> nil
                                                                end
                                                            end
                                                        end,
                                                        case (not (Sam =:= nil orelse Sam =:= [])) of
                                                            true -> xa_be_x64_lower_blk_insts(Insts, al_wrap((I + al_car(Sam))), N, Bstart, AirFn, Ctx, al_cdr(Sam));
                                                            false ->
                                                                Ipos = al_wrap((Bstart + al_wrap((2 * al_wrap((I + 1)))))),
                                                                St1_1 = case ((C0 =:= 108) andalso (C2 =:= 102) andalso ((Opstr =:= "l.fma") orelse (Opstr =:= "l.fmsub"))) of
                                                                    true -> xa_be_x64_lower_fma_op(Ins, Opstr, Ctx, St);
                                                                    false -> xa_be_x64_lower_inst_op(Ins, Ipos, AirFn, Ctx, St, Opstr, C0, C2)
                                                                end,
                                                                xa_be_x64_lower_blk_insts(Insts, al_wrap((I + 1)), N, Bstart, AirFn, Ctx, St1_1)
                                                        end
                                                end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Lower the 64-bit rotate idiom at index i (`xa-air-rotl-match`, both shift halves used only by the combine) as
%% one `ror r64, 64-k` in the destination's register (r11 when it is spilled). Returns the new state, or nil. The
%% rotate writes d two instructions early, which is safe: only x and the dead halves end their lives in the window.
xa_be_x64_try_rotate(Insts, I, N, AirFn, Ctx, St) ->
    M = xa_air_rotl_match(Insts, I, N, xa_air_fn_valtbl(AirFn)),
    case ((M =:= nil orelse M =:= []) orelse
        (not (xa_be_x64_use_cnt(al_at(Ctx, 8), al_nth(3, M)) =:= 1)) orelse
        (not (xa_be_x64_use_cnt(al_at(Ctx, 8), al_nth(4, M)) =:= 1))) of
        true -> nil;
        false ->
            DXloc = xa_be_x64_vreg_loc(al_nth(2, M), al_at(Ctx, 2), al_at(Ctx, 3), al_at(Ctx, 4)),
            Dg = xa_be_x64_op_gpr_id(DXloc),
            Rd = case (Dg >= 0) of
                true -> Dg;
                false -> 11
            end,
            _Th1 = St,
            _Th2 = xa_be_x64_load_op_gpr(
                [var, al_car(M)],
                Rd,
                al_at(Ctx, 2),
                al_at(Ctx, 3),
                al_at(Ctx, 4),
                nil,
                al_at(Ctx, 1),
                _Th1
            ),
            _Th3 = xa_be_x64_emit([183, Rd, al_wrap((64 - al_nth(1, M)))], _Th2),
            xa_be_x64_store_gpr(DXloc, Rd, _Th3)
    end.

%% Fuse `t = v.load (vec f32 4)|(vec i32 4) base off` with a following `v.widen` to 32 bytes of t (t's only use)
%% into one widening load (vcvtps2pd / vpmovsxdq ymm, m128). Returns the new codegen state,
%% or nil when the pair does not match or an operand is not register-resident (both are then lowered separately).
xa_be_x64_try_vload_widen(Ins0, Ins1, Ctx, St) ->
    case (not ((al_str(xa_air_inst_op(Ins0)) =:= "v.load") andalso
        (al_str(xa_air_inst_op(Ins1)) =:= "v.widen"))) of
        true -> nil;
        false ->
            D0s = xa_air_inst_dsts(Ins0),
            D1s = xa_air_inst_dsts(Ins1),
            A0 = xa_air_inst_args(Ins0),
            A1 = xa_air_inst_args(Ins1),
            Rem0 = case ((is_list(A0) andalso A0 =/= []) andalso (xa_air_v_op_tag(al_car(A0)) =:= 'imm-type')) of
                true -> al_cdr(A0);
                false -> A0
            end,
            Src1 = case ((is_list(A1) andalso A1 =/= []) andalso (xa_air_v_op_tag(al_car(A1)) =:= 'imm-type')) of
                true -> al_nth(1, A1);
                false -> al_car(A1)
            end,
            case (not ((is_list(D0s) andalso D0s =/= []) andalso
                al_null(al_cdr(D0s)) andalso
                (is_list(D1s) andalso D1s =/= []) andalso
                al_null(al_cdr(D1s)) andalso
                (is_list(Src1) andalso Src1 =/= []) andalso
                (xa_air_v_op_tag(Src1) =:= var) andalso
                (xa_air_v_op_arg1(Src1) =:= xa_air_v_dst_name(al_car(D0s))) andalso
                (xa_be_x64_use_cnt(al_at(Ctx, 8), xa_air_v_dst_name(al_car(D0s))) =:= 1) andalso
                (xa_be_x64_v_bytes(xa_air_v_dst_type(al_car(D0s))) =:= 16) andalso
                (xa_be_x64_v_bytes(xa_air_v_dst_type(al_car(D1s))) =:= 32))) of
                true -> nil;
                false ->
                    LocMap = al_at(Ctx, 2),
                    Vmap = al_at(Ctx, 3),
                    Fr = al_at(Ctx, 4),
                    Opc = case (al_nth(0, xa_be_x64_vec_info(xa_air_v_dst_type(al_car(D1s)))) =:= "f64") of
                        true -> 134;
                        false -> 171
                    end,
                    Dx = xa_be_x64_op_xmm_id(xa_be_x64_vreg_loc(xa_air_v_dst_name(al_car(D1s)), LocMap, Vmap, Fr)),
                    Ad = case (Dx < 0) of
                        true -> nil;
                        false -> xa_be_x64_v_addr(al_nth(0, Rem0), al_nth(1, Rem0), al_cdr(al_cdr(Rem0)), LocMap, Vmap, Fr, St)
                    end,
                    case (Ad =:= nil orelse Ad =:= []) of
                        true -> nil;
                        false -> xa_be_x64_emit([Opc, Dx, al_nth(0, Ad), al_nth(1, Ad)], al_nth(2, Ad))
                    end
            end
    end.

%% Detect pure boolean-join trampoline blocks J(p) -> (br p T F) [with optional 1-insn b1-normalize/eq0/ne0]
%% Soundness: p (and optional q) have total function use-cnt == 1, so neither T nor F nor any block reads p/q.
xa_be_x64_bool_join_info(Blk, Bid, UseCntM) ->
    case (Bid =:= 0) of
        true -> nil;
        false ->
            Battrs = xa_air_blk_attrs(Blk),
            case ((is_list(Battrs) andalso Battrs =/= []) andalso
                (al_truthy(xa_air_v_has_attr_p(Battrs, "handler")) orelse
                    al_truthy(xa_air_v_has_attr_p(Battrs, "loop-header")))) of
                true -> nil;
                false ->
                    Params = xa_air_blk_params(Blk),
                    Tm = xa_air_blk_term(Blk),
                    case ((Params =:= nil orelse Params =:= []) orelse
                        al_pairp(al_cdr(Params)) orelse
                        (Tm =:= nil orelse Tm =:= []) orelse
                        (not (al_str(xa_air_term_op(Tm)) =:= "br"))) of
                        true -> nil;
                        false ->
                            P0 = al_car(Params),
                            Pname = xa_air_v_param_name(P0),
                            Pty = xa_air_v_param_type(P0),
                            Bname = xa_air_blk_name(Blk),
                            Targs = xa_air_term_args(Tm),
                            Tc = al_car(Targs),
                            Tbref = al_nth(1, Targs),
                            Fbref = al_nth(2, Targs),
                            Insts = xa_air_blk_insts(Blk),
                            Ni = xa_air_v_ninsts(Insts),
                            case (al_truthy(xa_air_v_type_is_p(Pty, "val")) orelse
                                (not (xa_air_v_op_tag(Tc) =:= var)) orelse
                                (not (xa_be_x64_use_cnt(UseCntM, Pname) =:= 1)) orelse
                                (xa_air_v_op_arg1(Tbref) =:= Bname) orelse
                                (xa_air_v_op_arg1(Fbref) =:= Bname)) of
                                true -> nil;
                                false ->
                                    Cname = xa_air_v_op_arg1(Tc),
                                    case ((Ni =:= 0) andalso (Cname =:= Pname)) of
                                        true -> [Tbref, Fbref];
                                        false -> case (Ni =:= 1) of
                                            true -> Ins0 = xa_air_v_inst_at(Insts, 0),
                                            Op0Raw = xa_air_inst_op(Ins0),
                                            Op0 = case is_list(Op0Raw) of
                                                true -> Op0Raw;
                                                false -> al_str(Op0Raw)
                                            end,
                                            D0s = xa_air_inst_dsts(Ins0),
                                            A0s = xa_air_inst_args(Ins0),
                                            case (not ((is_list(D0s) andalso D0s =/= []) andalso
                                                al_null(al_cdr(D0s)) andalso
                                                (xa_air_v_dst_name(al_car(D0s)) =:= Cname) andalso
                                                (xa_be_x64_use_cnt(UseCntM, Cname) =:= 1))) of
                                                true -> nil;
                                                false -> case (((Op0 =:= "l.ne") orelse (Op0 =:= "l.eq")) andalso
                                                    al_truthy(begin
                                                        X0 = al_nth(0, A0s),
                                                        X1 = al_nth(1, A0s),
                                                        (((xa_air_v_op_tag(X0) =:= var) andalso
                                                                (xa_air_v_op_arg1(X0) =:= Pname) andalso
                                                                (xa_air_v_op_tag(X1) =:= 'imm-i') andalso
                                                                (xa_air_v_op_arg1(X1) =:= 0)) orelse
                                                            ((xa_air_v_op_tag(X1) =:= var) andalso
                                                                (xa_air_v_op_arg1(X1) =:= Pname) andalso
                                                                (xa_air_v_op_tag(X0) =:= 'imm-i') andalso
                                                                (xa_air_v_op_arg1(X0) =:= 0)))
                                                    end)) of
                                                    true -> case (Op0 =:= "l.eq") of
                                                        true -> [Fbref, Tbref];
                                                        false -> [Tbref, Fbref]
                                                    end;
                                                    false -> case (al_truthy(xa_air_v_type_is_p(Pty, "b1")) andalso
                                                        (Op0 =:= "l.and") andalso
                                                        al_truthy(begin
                                                            X0_1 = al_nth(0, A0s),
                                                            X1_1 = al_nth(1, A0s),
                                                            (((xa_air_v_op_tag(X0_1) =:= var) andalso
                                                                    (xa_air_v_op_arg1(X0_1) =:= Pname) andalso
                                                                    (xa_air_v_op_tag(X1_1) =:= 'imm-i') andalso
                                                                    (xa_air_v_op_arg1(X1_1) =:= 1)) orelse
                                                                ((xa_air_v_op_tag(X1_1) =:= var) andalso
                                                                    (xa_air_v_op_arg1(X1_1) =:= Pname) andalso
                                                                    (xa_air_v_op_tag(X0_1) =:= 'imm-i') andalso
                                                                    (xa_air_v_op_arg1(X0_1) =:= 1)))
                                                        end)) of
                                                        true -> [Tbref, Fbref];
                                                        false -> case (al_truthy(xa_air_v_type_is_p(Pty, "b1")) andalso (Op0 =:= "l.zext")) of
                                                            true -> HasTy = ((is_list(A0s) andalso A0s =/= []) andalso (xa_air_v_op_tag(al_car(A0s)) =:= 'imm-type')),
                                                            S0 = case al_truthy(HasTy) of
                                                                true -> al_nth(1, A0s);
                                                                false -> al_car(A0s)
                                                            end,
                                                            case ((xa_air_v_op_tag(S0) =:= var) andalso (xa_air_v_op_arg1(S0) =:= Pname)) of
                                                                true -> [Tbref, Fbref];
                                                                false -> nil
                                                            end;
                                                            false -> nil
                                                        end
                                                    end
                                                end
                                            end;
                                            false -> nil
                                        end
                                    end
                            end
                    end
            end
    end.

%% Build a map of single-parameter boolean-join blocks that branch directly on their parameter for jump threading.
xa_be_x64_build_bool_joins(Blks, I, N, UseCntM, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            Info = xa_be_x64_bool_join_info(Blk, I, UseCntM),
            xa_be_x64_build_bool_joins(
                Blks,
                al_wrap((I + 1)),
                N,
                UseCntM,
                case (Info =:= nil orelse Info =:= []) of
                    true -> M;
                    false -> al_put(M, xa_air_blk_name(Blk), Info)
                end
            )
    end.

%% Thread a block reference with a constant integer argument through boolean-join blocks up to `hops` steps.
xa_be_x64_resolve_bref(Bref, BjoinM, Hops) ->
    case ((Hops =< 0) orelse (BjoinM =:= nil orelse BjoinM =:= [])) of
        true -> Bref;
        false ->
            Bname = xa_air_v_op_arg1(Bref),
            Bargs = xa_air_v_op_arg2(Bref),
            Ent = case ((is_list(Bargs) andalso Bargs =/= []) andalso al_null(al_cdr(Bargs))) of
                true -> maps:get(Bname, BjoinM, nil);
                false -> nil
            end,
            case ((not (Ent =:= nil orelse Ent =:= [])) andalso (xa_air_v_op_tag(al_car(Bargs)) =:= 'imm-i')) of
                true ->
                    Nxt = case (xa_air_v_op_arg1(al_car(Bargs)) =:= 0) of
                        true -> al_nth(1, Ent);
                        false -> al_nth(0, Ent)
                    end,
                    xa_be_x64_resolve_bref(Nxt, BjoinM, al_wrap((Hops - 1)));
                false -> Bref
            end
    end.

%% Rewrite a `jump` into a boolean-join block into a direct `br` (for var arg) or threaded `jump` (for const arg).
xa_be_x64_norm_term_bjoin(Term, BjoinM) ->
    case ((Term =:= nil orelse Term =:= []) orelse
        (BjoinM =:= nil orelse BjoinM =:= []) orelse
        al_truthy(begin
            Top = xa_air_term_op(Term),
            (not (case is_list(Top) of
            true -> Top;
            false -> al_str(Top)
        end =:= "jump"))
        end)) of
        true -> Term;
        false ->
            Bref = al_car(xa_air_term_args(Term)),
            Bname = xa_air_v_op_arg1(Bref),
            Bargs = xa_air_v_op_arg2(Bref),
            Ent = case ((is_list(Bargs) andalso Bargs =/= []) andalso al_null(al_cdr(Bargs))) of
                true -> maps:get(Bname, BjoinM, nil);
                false -> nil
            end,
            case (Ent =:= nil orelse Ent =:= []) of
                true -> Term;
                false ->
                    A0 = al_car(Bargs),
                    case (xa_air_v_op_tag(A0) =:= var) of
                        true -> xa_air_mk_term(
                            br,
                            [
                                A0,
                                xa_be_x64_resolve_bref(al_nth(0, Ent), BjoinM, 5),
                                xa_be_x64_resolve_bref(al_nth(1, Ent), BjoinM, 5)
                            ],
                            nil,
                            nil
                        );
                        false -> case (xa_air_v_op_tag(A0) =:= 'imm-i') of
                            true -> xa_air_mk_term(jump, [xa_be_x64_resolve_bref(Bref, BjoinM, 6)], nil, nil);
                            false -> Term
                        end
                    end
            end
    end.

%% Emit all blocks in hot-before-cold order with 16B loop-header alignment, sandbox loop-header fuel ticks, handler
%% entries, and cmp+br fusion.
xa_be_x64_lower_blks_loop(Ord, AirFn, Ctx, St) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> St;
        false ->
            Bid = al_car(Ord),
            NextBid = case al_pairp(al_cdr(Ord)) of
                true -> al_car(al_cdr(Ord));
                false -> nil
            end,
            Blk = xa_air_v_blk_at(xa_air_fn_blocks(AirFn), Bid),
            Blbl = xa_be_x64_block_label(al_at(Ctx, 6), Bid),
            Ivinfo = xa_air_ra_res_ivinfo(al_at(Ctx, 5)),
            Bsh = maps:get(Bid, xa_air_ra_ivinfo_blk_spans(Ivinfo), nil),
            Bstart = case (Bsh =:= nil orelse Bsh =:= []) of
                true -> 0;
                false -> al_car(Bsh)
            end,
            Battrs = xa_air_blk_attrs(Blk),
            AlignM = al_at(Ctx, 10),
            AlignRecord = case (AlignM =:= nil orelse AlignM =:= []) of
                true -> nil;
                false -> maps:get(Bid, AlignM, nil)
            end,
            LhAlignP = case (AlignRecord =:= body) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (AlignRecord =:= nil orelse AlignRecord =:= []) of
                        true ->
                            case (not (Bid =:= 0)) of
                                true ->
                                    case (is_list(Battrs) andalso Battrs =/= []) of
                                        true ->
                                            xa_air_v_has_attr_p(Battrs, "loop-header");
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
            end,
            StAl = case al_truthy(LhAlignP) of
                true ->
                    xa_be_x64_emit(
                        [
                            case al_truthy(xa_air_v_has_attr_p(Battrs, "lv-bce-fh")) of
                                true -> 191;
                                false -> 51
                            end
                        ],
                        St
                    );
                false -> St
            end,
            St0a = xa_be_x64_emit([0, Blbl], StAl),
            Jbl = case ((al_len(Ctx) > 12) andalso (not al_null(al_at(Ctx, 12)))) of
                true -> maps:get(Bid, al_at(Ctx, 12), nil);
                false -> nil
            end,
            St0 = case (Jbl =:= nil orelse Jbl =:= []) of
                true -> St0a;
                false -> xa_be_x64_emit([0, Jbl], St0a)
            end,
            LhTickP = case al_truthy(xa_cmod_sandbox_p(al_nth(2, St0))) of
                true ->
                    case (is_list(Battrs) andalso Battrs =/= []) of
                        true ->
                            case al_truthy(xa_air_v_has_attr_p(Battrs, "loop-header")) of
                                true ->
                                    (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(AirFn), "noguard")));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            St0b = case al_truthy(LhTickP) of
                true -> xa_be_x64_emit_sb_fuel_loop(xa_be_x64_fr_frameless_p(al_at(Ctx, 4)), St0);
                false -> St0
            end,
            HandlerP = case (is_list(Battrs) andalso Battrs =/= []) of
                true ->
                    xa_air_v_has_attr_p(Battrs, "handler");
                false -> nil
            end,
            St1 = case al_truthy(HandlerP) of
                true -> xa_be_x64_emit_handler_entry(Blk, Ctx, St0b);
                false -> St0b
            end,
            Insts = xa_air_blk_insts(Blk),
            Ni = xa_air_v_ninsts(Insts),
            OrigTerm = xa_air_blk_term(Blk),
            Term = xa_be_x64_norm_term_bjoin(OrigTerm, al_at(Ctx, 9)),
            FromBjoinP = (not (Term =:= OrigTerm)),
            Fkind = xa_be_x64_fusible_br_kind(Insts, Ni, Term, al_at(Ctx, 8), AirFn, Ctx, FromBjoinP),
            EmitN = case ((Fkind =:= 2) orelse (Fkind =:= 3)) of
                true -> al_wrap((Ni - 2));
                false -> case (Fkind =:= 1) of
                    true -> al_wrap((Ni - 1));
                    false -> Ni
                end
            end,
            St2 = xa_be_x64_lower_blk_insts(Insts, 0, EmitN, Bstart, AirFn, Ctx, St1),
            St3 = case (Fkind =:= 3) of
                true -> xa_be_x64_lower_fused_wr_br(
                    Bid,
                    xa_air_v_inst_at(Insts, al_wrap((Ni - 2))),
                    xa_air_v_inst_at(Insts, al_wrap((Ni - 1))),
                    Term,
                    NextBid,
                    AirFn,
                    Ctx,
                    St2
                );
                false -> case (Fkind =:= 2) of
                    true -> xa_be_x64_lower_fused_and_br(
                        Bid,
                        xa_air_v_inst_at(Insts, al_wrap((Ni - 2))),
                        xa_air_v_inst_at(Insts, al_wrap((Ni - 1))),
                        Term,
                        NextBid,
                        AirFn,
                        Ctx,
                        St2
                    );
                    false -> case (Fkind =:= 1) of
                        true -> xa_be_x64_lower_fused_br(
                            Bid,
                            xa_air_v_inst_at(Insts, al_wrap((Ni - 1))),
                            Term,
                            NextBid,
                            AirFn,
                            Ctx,
                            St2
                        );
                        false -> xa_be_x64_lower_term(Bid, Term, NextBid, AirFn, Ctx, St2)
                    end
                end
            end,
            xa_be_x64_lower_blks_loop(al_cdr(Ord), AirFn, Ctx, St3)
    end.

%% True when `blk` is a pure negative-error-code stub (`ret -k` or `jump target(-k)` with `k < 0`, either direct
%% or via a single constant-form `l.add -k 0`), which should be deferred after hot blocks so happy paths fall through.
% local
xa_be_x64_neg_err_stub_p(Blk) ->
    Attrs = xa_air_blk_attrs(Blk),
    Tm = xa_air_blk_term(Blk),
    Insts = xa_air_blk_insts(Blk),
    Ni = xa_air_v_ninsts(Insts),
    case ((Tm =:= nil orelse Tm =:= []) orelse
        al_pairp(xa_air_blk_params(Blk)) orelse
        (Ni > 1) orelse
        ((is_list(Attrs) andalso Attrs =/= []) andalso
            (al_truthy(xa_air_v_has_attr_p(Attrs, "handler")) orelse
                al_truthy(xa_air_v_has_attr_p(Attrs, "loop-header"))))) of
        true -> nil;
        false ->
            Cvar = case (Ni =:= 0) of
                true -> nil;
                false ->
                    Ins = xa_air_v_inst_at(Insts, 0),
                    Ds = xa_air_inst_dsts(Ins),
                    Ia = xa_air_inst_args(Ins),
                    case ((al_str(xa_air_inst_op(Ins)) =:= "l.add") andalso
                        (is_list(Ds) andalso Ds =/= []) andalso
                        al_null(al_cdr(Ds)) andalso
                        (is_list(Ia) andalso Ia =/= []) andalso
                        al_pairp(al_cdr(Ia)) andalso
                        al_null(al_cdr(al_cdr(Ia))) andalso
                        (xa_air_v_op_tag(al_car(Ia)) =:= 'imm-i') andalso
                        (al_nth(1, Ia) =:= ['imm-i', 0]) andalso
                        is_number(xa_air_v_op_arg1(al_car(Ia))) andalso
                        (not is_float(xa_air_v_op_arg1(al_car(Ia)))) andalso
                        (xa_air_v_op_arg1(al_car(Ia)) < 0)) of
                        true -> xa_air_v_dst_name(al_car(Ds));
                        false -> bad
                    end
            end,
            Top = al_str(xa_air_term_op(Tm)),
            Args = xa_air_term_args(Tm),
            case (Cvar =:= bad) of
                true -> nil;
                false ->
                    Opnd = case ((Top =:= "ret") andalso (is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                        true -> al_car(Args);
                        false -> case ((Top =:= "jump") andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            al_null(al_cdr(Args)) andalso
                            (xa_air_v_op_tag(al_car(Args)) =:= 'blk-ref') andalso
                            al_pairp(xa_air_v_op_arg2(al_car(Args))) andalso
                            al_null(al_cdr(xa_air_v_op_arg2(al_car(Args))))) of
                            true -> al_car(xa_air_v_op_arg2(al_car(Args)));
                            false -> nil
                        end
                    end,
                    case (Opnd =:= nil orelse Opnd =:= []) of
                        true -> nil;
                        false -> case (Ni =:= 0) of
                            true -> case (xa_air_v_op_tag(Opnd) =:= 'imm-i') of
                                true ->
                                    begin
                                        K = xa_air_v_op_arg1(Opnd),
                                        (is_number(K) andalso (not is_float(K)) andalso (K < 0))
                                    end;
                                false -> nil
                            end;
                            false -> ((xa_air_v_op_tag(Opnd) =:= var) andalso (xa_air_v_op_arg1(Opnd) =:= Cvar))
                        end
                    end
            end
    end.

%% True when `blk` is explicitly `cold`, a `bjoin-m` block, or a pure negative-error stub.
% local
xa_be_x64_base_cold_p(Bid, Blk, BjoinM) ->
    case (not (Bid =:= 0)) of
        true ->
            case case al_pairp(xa_air_blk_attrs(Blk)) of
                true ->
                    case xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "pwf-cold")
                    end;
                false -> nil
            end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case ((not (BjoinM =:= nil orelse BjoinM =:= [])) andalso maps:is_key(xa_air_blk_name(Blk), BjoinM)) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xa_be_x64_neg_err_stub_p(Blk)
                    end
            end;
        false -> nil
    end.

%% Builds a `blk-name -> t` set of cold blocks: base cold blocks plus small non-loop blocks whose every outgoing
%% edge targets an already-cold block (2-step fixpoint catches collapsed `len < 0` trap/error-only slow paths).
% local
% -spec xa_be_x64_cold_ord_set(any(), integer(), any()) -> any().
xa_be_x64_cold_ord_set(Blks, N, BjoinM) ->
    M0 = xa_be_x64_cold_ord_seed(Blks, 0, N, BjoinM, #{}),
    M1 = xa_be_x64_cold_ord_grow(Blks, 0, N, M0, M0),
    xa_be_x64_cold_ord_grow(Blks, 0, N, M1, M1).

%% Seeds base cold block names into map `m`.
% local
% -spec xa_be_x64_cold_ord_seed(any(), integer(), integer(), any(), any()) -> any().
xa_be_x64_cold_ord_seed(Blks, I, N, BjoinM, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            xa_be_x64_cold_ord_seed(
                Blks,
                al_wrap((I + 1)),
                N,
                BjoinM,
                case al_truthy(xa_be_x64_base_cold_p(I, Blk, BjoinM)) of
                    true -> al_put(M, xa_air_blk_name(Blk), true);
                    false -> M
                end
            )
    end.

%% True when every `blk-ref` target of terminator `tm` (`jump` or `br`) is already in cold map `cm`.
% local
xa_be_x64_term_all_cold_p(Tm, Cm) ->
    case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false ->
            Top = al_str(xa_air_term_op(Tm)),
            Args = xa_air_term_args(Tm),
            case ((Top =:= "jump") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'blk-ref')) of
                true -> maps:is_key(xa_air_v_op_arg1(al_car(Args)), Cm);
                false -> case ((Top =:= "br") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    al_pairp(al_cdr(Args)) andalso
                    al_pairp(al_cdr(al_cdr(Args))) andalso
                    (xa_air_v_op_tag(al_nth(1, Args)) =:= 'blk-ref') andalso
                    (xa_air_v_op_tag(al_nth(2, Args)) =:= 'blk-ref')) of
                    true -> (maps:is_key(xa_air_v_op_arg1(al_nth(1, Args)), Cm) andalso
                        maps:is_key(xa_air_v_op_arg1(al_nth(2, Args)), Cm));
                    false -> nil
                end
            end
    end.

%% Propagates coldness backward by one step to small non-loop blocks (`<= 4` insts) whose successors are all cold.
% local
% -spec xa_be_x64_cold_ord_grow(any(), integer(), integer(), any(), any()) -> any().
xa_be_x64_cold_ord_grow(Blks, I, N, Cm, Out) ->
    case (I >= N) of
        true -> Out;
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            Bn = xa_air_blk_name(Blk),
            Attrs = xa_air_blk_attrs(Blk),
            Add = case (I > 0) of
                true ->
                    case (not maps:is_key(Bn, Out)) of
                        true ->
                            case al_null(xa_air_blk_params(Blk)) of
                                true ->
                                    case (xa_air_v_ninsts(xa_air_blk_insts(Blk)) =< 4) of
                                        true ->
                                            case (not ((is_list(Attrs) andalso Attrs =/= []) andalso
                                                (al_truthy(xa_air_v_has_attr_p(Attrs, "handler")) orelse
                                                    al_truthy(xa_air_v_has_attr_p(Attrs, "loop-header"))))) of
                                                true ->
                                                    xa_be_x64_term_all_cold_p(xa_air_blk_term(Blk), Cm);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_be_x64_cold_ord_grow(
                Blks,
                al_wrap((I + 1)),
                N,
                Cm,
                case al_truthy(Add) of
                    true -> al_put(Out, Bn, true);
                    false -> Out
                end
            )
    end.

%% Partition the RA block order so non-entry `cold` blocks (and pure error/trap-only stubs) are deferred after hot blocks.
xa_be_x64_partition_cold_order_ex(Ord, Blks, BjoinM, HotAcc, ColdAcc) ->
    xa_be_x64_partition_cold_loop(
        Ord,
        Blks,
        xa_be_x64_cold_ord_set(Blks, xa_air_v_nblks(Blks), BjoinM),
        HotAcc,
        ColdAcc
    ).

%% Linear split of `ord` against precomputed cold block-name set `cm`.
% local
xa_be_x64_partition_cold_loop(Ord, Blks, Cm, HotAcc, ColdAcc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> xa_append_fast(lists:reverse(HotAcc), lists:reverse(ColdAcc));
        false ->
            Bid = al_car(Ord),
            Blk = xa_air_v_blk_at(Blks, Bid),
            case maps:is_key(xa_air_blk_name(Blk), Cm) of
                true -> xa_be_x64_partition_cold_loop(al_cdr(Ord), Blks, Cm, HotAcc, al_cons(Bid, ColdAcc));
                false -> xa_be_x64_partition_cold_loop(al_cdr(Ord), Blks, Cm, al_cons(Bid, HotAcc), ColdAcc)
            end
    end.

%% Partition RA block order with cold blocks deferred and no boolean-join cold overrides.
xa_be_x64_partition_cold_order(Ord, Blks, HotAcc, ColdAcc) ->
    xa_be_x64_partition_cold_order_ex(Ord, Blks, nil, HotAcc, ColdAcc).

%% Reserve one contiguous label range in block order, exactly as advancing xa-cmod-label once per block.
xa_be_x64_reserve_blk_lbls(N, Cmod) ->
    Rest = al_cdr(Cmod),
    Ids = al_cdr(Rest),
    Base = al_car(Ids),
    [Base | [al_car(Cmod) | [al_car(Rest) | al_cons(al_wrap((Base + N)), al_cdr(Ids))]]].

%% Resolve a block id by addition on the native path; direct emitter fixtures may pass a label map.
xa_be_x64_block_label(Labels, Bid) ->
    case is_number(Labels) of
        true ->
            case (Bid =:= nil orelse Bid =:= []) of
                true -> nil;
                false -> al_wrap((Labels + Bid))
            end;
        false -> maps:get(Bid, Labels, nil)
    end.

%% Validate that an IR register operand is an integer hardware register index in 0..15.
xa_be_x64_chk_reg_p(R) ->
    (is_number(R) andalso (R >= 0) andalso (R =< 15)).

%% Validate that a condition code string is a legal x86-64 jcc/setcc/cmovcc mnemonic.
xa_be_x64_chk_cc_p(Cc) ->
    (is_list(Cc) andalso
        ((Cc =:= "o") orelse
            (Cc =:= "no") orelse
            (Cc =:= "b") orelse
            (Cc =:= "ae") orelse
            (Cc =:= "e") orelse
            (Cc =:= "ne") orelse
            (Cc =:= "be") orelse
            (Cc =:= "a") orelse
            (Cc =:= "s") orelse
            (Cc =:= "ns") orelse
            (Cc =:= "l") orelse
            (Cc =:= "ge") orelse
            (Cc =:= "le") orelse
            (Cc =:= "g"))).

%% Validate one emitted x86-64 IR instruction's opcode range, register indices, imm32 bounds,
%% shift counts, and SIB index legality (rejecting rsp as SIB index).
xa_be_x64_chk_one_inst(Ins, Idx, Errs) ->
    case (not (is_list(Ins) andalso Ins =/= [])) of
        true -> al_cons(("non-pair IR instruction at #" ++ al_str(Idx)), Errs);
        false ->
            Op = al_car(Ins),
            case (not is_number(Op)) of
                true -> al_cons(("non-integer opcode at #" ++ al_str(Idx)), Errs);
                false -> case ((Op < 0) orelse
                    (Op > 265) orelse
                    (Op =:= 146) orelse
                    (Op =:= 147) orelse
                    (Op =:= 149) orelse
                    (Op =:= 182)) of
                    true -> al_cons(("opcode out of range 0..265 at #" ++ al_str(Idx)), Errs);
                    false -> case (Op =:= 191) of
                        true -> case (al_null(al_cdr(Ins)) orelse
                            (al_null(al_cdr(al_cdr(Ins))) andalso
                                is_number(al_nth(1, Ins)) andalso
                                (not is_float(al_nth(1, Ins))) andalso
                                (al_nth(1, Ins) >= 0) andalso
                                (al_nth(1, Ins) =< 31))) of
                            true -> Errs;
                            false -> al_cons(("invalid align32 padding at #" ++ al_str(Idx)), Errs)
                        end;
                        false -> case (Op =:= 186) of
                            true -> Kind = al_nth(1, Ins),
                            case (al_pairp(al_cdr(Ins)) andalso
                                al_null(al_cdr(al_cdr(Ins))) andalso
                                is_number(Kind) andalso
                                (not is_float(Kind)) andalso
                                (Kind >= 0) andalso
                                (Kind =< 2)) of
                                true -> Errs;
                                false -> al_cons(("invalid fence kind (0..2) at #" ++ al_str(Idx)), Errs)
                            end;
                            false -> case ((Op =:= 177) orelse (Op =:= 178)) of
                                true -> case al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) of
                                    true -> Errs;
                                    false -> al_cons(("invalid rdgsbase/wrgsbase reg at #" ++ al_str(Idx)), Errs)
                                end;
                                false -> case (Op =:= 0) of
                                    true -> case al_null(al_nth(1, Ins)) of
                                        true -> al_cons(("missing label name at #" ++ al_str(Idx)), Errs);
                                        false -> Errs
                                    end;
                                    false -> case ((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 9)) of
                                        true -> case al_null(al_nth(1, Ins)) of
                                            true -> al_cons(("missing jump/call target at #" ++ al_str(Idx)), Errs);
                                            false -> Errs
                                        end;
                                        false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                                            true -> case (al_truthy(xa_be_x64_chk_cc_p(al_nth(1, Ins))) andalso (not al_null(al_nth(2, Ins)))) of
                                                true -> Errs;
                                                false -> al_cons(("invalid jcc operand at #" ++ al_str(Idx)), Errs)
                                            end;
                                            false -> case (Op =:= 4) of
                                                true -> case (al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) andalso is_number(al_nth(2, Ins))) of
                                                    true -> Errs;
                                                    false -> al_cons(("invalid mov-ri operand at #" ++ al_str(Idx)), Errs)
                                                end;
                                                false -> case ((Op =:= 10) orelse
                                                    (Op =:= 11) orelse
                                                    (Op =:= 12) orelse
                                                    (Op =:= 13) orelse
                                                    (Op =:= 31) orelse
                                                    (Op =:= 32) orelse
                                                    (Op =:= 33)) of
                                                    true -> case (al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) andalso
                                                        is_number(al_nth(2, Ins)) andalso
                                                        al_truthy(xa_be_x64_i32_fits(al_nth(2, Ins)))) of
                                                        true -> Errs;
                                                        false -> al_cons(("invalid reg-imm32 operand at #" ++ al_str(Idx)), Errs)
                                                    end;
                                                    false -> case ((Op =:= 34) orelse (Op =:= 35) orelse (Op =:= 36) orelse (Op =:= 137) orelse (Op =:= 183)) of
                                                        true -> case (al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) andalso
                                                            is_number(al_nth(2, Ins)) andalso
                                                            (al_nth(2, Ins) >= 0) andalso
                                                            (al_nth(2, Ins) =< 63)) of
                                                            true -> Errs;
                                                            false -> al_cons(("invalid shift/rot imm operand at #" ++ al_str(Idx)), Errs)
                                                        end;
                                                        false -> case ((Op =:= 15) orelse (Op =:= 16) orelse (Op =:= 180)) of
                                                            true -> case (al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) andalso (not al_null(al_nth(2, Ins)))) of
                                                                true -> Errs;
                                                                false -> al_cons(("invalid rip load operand at #" ++ al_str(Idx)), Errs)
                                                            end;
                                                            false -> case (Op =:= 17) of
                                                                true -> case ((not al_null(al_nth(1, Ins))) andalso al_truthy(xa_be_x64_chk_reg_p(al_nth(2, Ins)))) of
                                                                    true -> Errs;
                                                                    false -> al_cons(("invalid rip store operand at #" ++ al_str(Idx)), Errs)
                                                                end;
                                                                false -> case ((Op =:= 18) orelse
                                                                    (Op =:= 19) orelse
                                                                    (Op =:= 57) orelse
                                                                    (Op =:= 58) orelse
                                                                    (Op =:= 59) orelse
                                                                    (Op =:= 60) orelse
                                                                    (Op =:= 61) orelse
                                                                    (Op =:= 62) orelse
                                                                    (Op =:= 63) orelse
                                                                    (Op =:= 64) orelse
                                                                    (Op =:= 65) orelse
                                                                    (Op =:= 66) orelse
                                                                    (Op =:= 67) orelse
                                                                    (Op =:= 138) orelse
                                                                    (Op =:= 207) orelse
                                                                    (Op =:= 238)) of
                                                                    true -> case al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) of
                                                                        true -> Errs;
                                                                        false -> al_cons(("invalid unary/shift reg operand at #" ++ al_str(Idx)), Errs)
                                                                    end;
                                                                    false -> case (Op =:= 20) of
                                                                        true -> case (is_number(al_nth(1, Ins)) andalso al_truthy(xa_be_x64_i32_fits(al_nth(1, Ins)))) of
                                                                            true -> Errs;
                                                                            false -> al_cons(("invalid push-i operand at #" ++ al_str(Idx)), Errs)
                                                                        end;
                                                                        false -> case (Op =:= 70) of
                                                                            true -> case (al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) andalso
                                                                                is_number(al_nth(2, Ins)) andalso
                                                                                al_truthy(xa_be_x64_i32_fits(al_nth(2, Ins)))) of
                                                                                true -> Errs;
                                                                                false -> al_cons(("invalid mov-rgs operand at #" ++ al_str(Idx)), Errs)
                                                                            end;
                                                                            false -> case (Op =:= 71) of
                                                                                true -> case (is_number(al_nth(1, Ins)) andalso
                                                                                    al_truthy(xa_be_x64_i32_fits(al_nth(1, Ins))) andalso
                                                                                    al_truthy(xa_be_x64_chk_reg_p(al_nth(2, Ins)))) of
                                                                                    true -> Errs;
                                                                                    false -> al_cons(("invalid mov-gsr operand at #" ++ al_str(Idx)), Errs)
                                                                                end;
                                                                                false -> case (Op =:= 77) of
                                                                                    true -> case (al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) andalso
                                                                                        al_truthy(xa_be_x64_chk_reg_p(al_nth(2, Ins))) andalso
                                                                                        is_number(al_nth(3, Ins)) andalso
                                                                                        al_truthy(xa_be_x64_i32_fits(al_nth(3, Ins)))) of
                                                                                        true -> Errs;
                                                                                        false -> al_cons(("invalid imul-rri operand at #" ++ al_str(Idx)), Errs)
                                                                                    end;
                                                                                    false -> xa_be_x64_chk_one_inst_ext(Ins, Op, Idx, Errs)
                                                                                end
                                                                            end
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Second-tier opcode validation for `xa-be-x64-chk-one-inst` (reg-reg, mem-load/store, setcc, SIB, AVX, cmovcc).
xa_be_x64_chk_one_inst_ext(Ins, Op, Idx, Errs) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 22; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 28; AlCase_1 =:= 263; AlCase_1 =:= 29; AlCase_1 =:= 30; AlCase_1 =:= 37; AlCase_1 =:= 56; AlCase_1 =:= 69; AlCase_1 =:= 78; AlCase_1 =:= 189; AlCase_1 =:= 79; AlCase_1 =:= 80; AlCase_1 =:= 82; AlCase_1 =:= 83; AlCase_1 =:= 84; AlCase_1 =:= 85; AlCase_1 =:= 86; AlCase_1 =:= 87; AlCase_1 =:= 88; AlCase_1 =:= 89; AlCase_1 =:= 90; AlCase_1 =:= 91; AlCase_1 =:= 92; AlCase_1 =:= 93; AlCase_1 =:= 94; AlCase_1 =:= 99; AlCase_1 =:= 100; AlCase_1 =:= 101; AlCase_1 =:= 102; AlCase_1 =:= 116; AlCase_1 =:= 117; AlCase_1 =:= 118; AlCase_1 =:= 119; AlCase_1 =:= 132; AlCase_1 =:= 133; AlCase_1 =:= 139; AlCase_1 =:= 163; AlCase_1 =:= 152; AlCase_1 =:= 153; AlCase_1 =:= 154; AlCase_1 =:= 156; AlCase_1 =:= 158; AlCase_1 =:= 159; AlCase_1 =:= 160; AlCase_1 =:= 240; AlCase_1 =:= 241; AlCase_1 =:= 242; AlCase_1 =:= 164; AlCase_1 =:= 165; AlCase_1 =:= 166; AlCase_1 =:= 167; AlCase_1 =:= 168; AlCase_1 =:= 169; AlCase_1 =:= 170; AlCase_1 =:= 173; AlCase_1 =:= 179; AlCase_1 =:= 181; AlCase_1 =:= 184; AlCase_1 =:= 185; AlCase_1 =:= 192; AlCase_1 =:= 193; AlCase_1 =:= 194; AlCase_1 =:= 195; AlCase_1 =:= 198; AlCase_1 =:= 199; AlCase_1 =:= 200; AlCase_1 =:= 201; AlCase_1 =:= 202; AlCase_1 =:= 203; AlCase_1 =:= 204; AlCase_1 =:= 205; AlCase_1 =:= 206; AlCase_1 =:= 208; AlCase_1 =:= 209; AlCase_1 =:= 214 -> case (al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(2, Ins)))) of
            true -> Errs;
            false -> al_cons(("invalid reg operand at #" ++ al_str(Idx)), Errs)
        end;
        AlCase_2 when AlCase_2 =:= 235; AlCase_2 =:= 236 -> case (al_truthy(xa_proper_list_p(Ins)) andalso
            (xa_list_len(Ins) =:= 2) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins)))) of
            true -> Errs;
            false -> al_cons(("invalid rdrand/rdseed operand at #" ++ al_str(Idx)), Errs)
        end;
        AlCase_3 when AlCase_3 =:= 227; AlCase_3 =:= 228; AlCase_3 =:= 229; AlCase_3 =:= 230; AlCase_3 =:= 231; AlCase_3 =:= 232; AlCase_3 =:= 233; AlCase_3 =:= 234; AlCase_3 =:= 237; AlCase_3 =:= 243; AlCase_3 =:= 244 -> case (al_truthy(xa_proper_list_p(Ins)) andalso (xa_list_len(Ins) =:= 1)) of
            true -> Errs;
            false -> al_cons(("unexpected operand on 0-arg ISA op at #" ++ al_str(Idx)), Errs)
        end;
        AlCase_4 when AlCase_4 =:= 215; AlCase_4 =:= 216; AlCase_4 =:= 217; AlCase_4 =:= 218; AlCase_4 =:= 219; AlCase_4 =:= 220; AlCase_4 =:= 221; AlCase_4 =:= 222; AlCase_4 =:= 223; AlCase_4 =:= 224; AlCase_4 =:= 225; AlCase_4 =:= 226 -> case (al_truthy(xa_proper_list_p(Ins)) andalso
            (xa_list_len(Ins) =:= case Op of
                AlCase_5 when AlCase_5 =:= 215; AlCase_5 =:= 216; AlCase_5 =:= 221; AlCase_5 =:= 223; AlCase_5 =:= 226 -> 4;
                _ -> 3
            end) andalso
            (not is_float(al_nth(1, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) andalso
            ((Op =:= 220) orelse
                ((not is_float(al_nth(2, Ins))) andalso al_truthy(xa_be_x64_chk_reg_p(al_nth(2, Ins))))) andalso
            al_truthy(case Op of
                AlCase_6 when AlCase_6 =:= 215; AlCase_6 =:= 216 -> case (not is_float(al_nth(3, Ins))) of
                    true ->
                        xa_be_x64_chk_reg_p(al_nth(3, Ins));
                    false -> nil
                end;
                AlCase_7 when AlCase_7 =:= 220; AlCase_7 =:= 221; AlCase_7 =:= 223 -> Imm = al_nth(case (Op =:= 220) of
                true -> 2;
                false -> 3
            end, Ins),
                (is_number(Imm) andalso (not is_float(Imm)) andalso (Imm >= 0) andalso (Imm =< 255));
                226 -> (al_nth(3, Ins) =:= 0);
                _ -> true
            end)) of
            true -> Errs;
            false -> al_cons(("invalid FMA/dot/FP16 operand at #" ++ al_str(Idx)), Errs)
        end;
        AlCase_8 when AlCase_8 =:= 155; AlCase_8 =:= 157; AlCase_8 =:= 239; AlCase_8 =:= 262 -> case (al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(2, Ins))) andalso
            is_number(al_nth(3, Ins)) andalso
            (not is_float(al_nth(3, Ins))) andalso
            (al_nth(3, Ins) >= 0) andalso
            (al_nth(3, Ins) =< 255)) of
            true -> Errs;
            false -> al_cons(("invalid xxi imm8 operand at #" ++ al_str(Idx)), Errs)
        end;
        261 -> case (al_truthy(xa_proper_list_p(Ins)) andalso
            (xa_list_len(Ins) =:= 4) andalso
            (not is_float(al_nth(1, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) andalso
            (not is_float(al_nth(2, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(2, Ins))) andalso
            is_number(al_nth(3, Ins)) andalso
            (not is_float(al_nth(3, Ins))) andalso
            al_truthy(xa_be_x64_i32_fits(al_nth(3, Ins)))) of
            true -> Errs;
            false -> al_cons(("invalid movsxd-rm32 operand at #" ++ al_str(Idx)), Errs)
        end;
        AlCase_9 when AlCase_9 =:= 2; AlCase_9 =:= 14; AlCase_9 =:= 38; AlCase_9 =:= 81; AlCase_9 =:= 95; AlCase_9 =:= 97; AlCase_9 =:= 114; AlCase_9 =:= 135; AlCase_9 =:= 143; AlCase_9 =:= 245; AlCase_9 =:= 106; AlCase_9 =:= 111; AlCase_9 =:= 121; AlCase_9 =:= 126; AlCase_9 =:= 127; AlCase_9 =:= 134; AlCase_9 =:= 171 -> case (al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(2, Ins))) andalso
            is_number(al_nth(3, Ins))) of
            true -> Errs;
            false -> al_cons(("invalid mem load operand at #" ++ al_str(Idx)), Errs)
        end;
        AlCase_10 when AlCase_10 =:= 3; AlCase_10 =:= 39; AlCase_10 =:= 72; AlCase_10 =:= 73; AlCase_10 =:= 74; AlCase_10 =:= 96; AlCase_10 =:= 98; AlCase_10 =:= 115; AlCase_10 =:= 136; AlCase_10 =:= 144; AlCase_10 =:= 107; AlCase_10 =:= 122; AlCase_10 =:= 128; AlCase_10 =:= 151 -> case (al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) andalso
            is_number(al_nth(2, Ins)) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(3, Ins)))) of
            true -> Errs;
            false -> al_cons(("invalid mem store operand at #" ++ al_str(Idx)), Errs)
        end;
        140 -> case (al_truthy(xa_be_x64_chk_cc_p(al_nth(1, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(2, Ins)))) of
            true -> Errs;
            false -> al_cons(("invalid setcc operand at #" ++ al_str(Idx)), Errs)
        end;
        141 -> case al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) of
            true -> Errs;
            false -> al_cons(("invalid movzx-rb operand at #" ++ al_str(Idx)), Errs)
        end;
        142 -> case (al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) andalso
            is_number(al_nth(2, Ins)) andalso
            al_truthy(xa_be_x64_i32_fits(al_nth(2, Ins))) andalso
            is_number(al_nth(3, Ins)) andalso
            al_truthy(xa_be_x64_i32_fits(al_nth(3, Ins)))) of
            true -> Errs;
            false -> al_cons(("invalid mov-mi64 operand at #" ++ al_str(Idx)), Errs)
        end;
        145 -> Wty = al_nth(1, Ins),
        case (is_number(Wty) andalso
            ((Wty =:= 8) orelse (Wty =:= 16) orelse (Wty =:= 32)) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(2, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(3, Ins)))) of
            true -> Errs;
            false -> al_cons(("invalid movsx-rr operand at #" ++ al_str(Idx)), Errs)
        end;
        148 -> Sc = al_nth(4, Ins),
        Dp = al_nth(5, Ins),
        case (not (al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(2, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(3, Ins))))) of
            true -> al_cons(("invalid lea-sib reg at #" ++ al_str(Idx)), Errs);
            false -> case (al_nth(3, Ins) =:= 4) of
                true -> al_cons(("illegal rsp lea-sib index at #" ++ al_str(Idx)), Errs);
                false -> case (not (is_number(Sc) andalso
                    (Sc >= 0) andalso
                    (Sc =< 3) andalso
                    is_number(Dp) andalso
                    al_truthy(xa_be_x64_i32_fits(Dp)))) of
                    true -> al_cons(("invalid lea-sib scale/disp at #" ++ al_str(Idx)), Errs);
                    false -> Errs
                end
            end
        end;
        150 -> case (is_number(al_nth(1, Ins)) andalso
            al_truthy(xa_be_x64_i32_fits(al_nth(1, Ins))) andalso
            is_number(al_nth(2, Ins)) andalso
            al_truthy(xa_be_x64_i32_fits(al_nth(2, Ins)))) of
            true -> Errs;
            false -> al_cons(("invalid mov-gsi64 operand at #" ++ al_str(Idx)), Errs)
        end;
        AlCase_11 when AlCase_11 =:= 40; AlCase_11 =:= 41; AlCase_11 =:= 42; AlCase_11 =:= 43; AlCase_11 =:= 44; AlCase_11 =:= 187; AlCase_11 =:= 45; AlCase_11 =:= 188; AlCase_11 =:= 120; AlCase_11 =:= 246; AlCase_11 =:= 247; AlCase_11 =:= 248 -> IdxR = case ((Op =:= 41) orelse (Op =:= 43) orelse (Op =:= 45) orelse (Op =:= 188) orelse (Op =:= 248)) of
            true -> al_nth(2, Ins);
            false -> al_nth(3, Ins)
        end,
        T4 = al_cdr(al_cdr(al_cdr(al_cdr(Ins)))),
        case (not (al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(2, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(3, Ins))))) of
            true -> al_cons(("invalid SIB reg at #" ++ al_str(Idx)), Errs);
            false -> case (IdxR =:= 4) of
                true -> al_cons(("illegal rsp SIB index at #" ++ al_str(Idx)), Errs);
                false -> case ((is_list(T4) andalso T4 =/= []) andalso
                    (not (is_number(al_car(T4)) andalso al_truthy(xa_be_x64_i32_fits(al_car(T4)))))) of
                    true -> al_cons(("invalid SIB disp at #" ++ al_str(Idx)), Errs);
                    false -> Errs
                end
            end
        end;
        AlCase_12 when AlCase_12 =:= 196; AlCase_12 =:= 197 -> case (not ((xa_list_len(Ins) =:= 6) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(2, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(3, Ins))) andalso
            is_number(al_nth(4, Ins)) andalso
            al_truthy(xa_be_x64_i32_fits(al_nth(4, Ins))) andalso
            is_number(al_nth(5, Ins)) andalso
            (not is_float(al_nth(5, Ins))) andalso
            (al_nth(5, Ins) >= 0) andalso
            (al_nth(5, Ins) =< 3))) of
            true -> al_cons(("invalid SSE SIB load operand at #" ++ al_str(Idx)), Errs);
            false -> case (al_nth(3, Ins) =:= 4) of
                true -> al_cons(("illegal rsp SIB index at #" ++ al_str(Idx)), Errs);
                false -> Errs
            end
        end;
        AlCase_13 when AlCase_13 =:= 210; AlCase_13 =:= 211 -> case (not ((xa_list_len(Ins) =:= 7) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(2, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(3, Ins))) andalso
            is_number(al_nth(4, Ins)) andalso
            al_truthy(xa_be_x64_i32_fits(al_nth(4, Ins))) andalso
            is_number(al_nth(5, Ins)) andalso
            (not is_float(al_nth(5, Ins))) andalso
            (al_nth(5, Ins) >= 0) andalso
            (al_nth(5, Ins) =< 3) andalso
            is_number(al_nth(6, Ins)) andalso
            (not is_float(al_nth(6, Ins))) andalso
            (al_nth(6, Ins) >= 0) andalso
            (al_nth(6, Ins) =< 3))) of
            true -> al_cons(("invalid SIB vector move operand at #" ++ al_str(Idx)), Errs);
            false -> case (al_nth(case (Op =:= 211) of
                true -> 2;
                false -> 3
            end, Ins) =:= 4) of
                true -> al_cons(("illegal rsp SIB index at #" ++ al_str(Idx)), Errs);
                false -> Errs
            end
        end;
        190 -> case (not ((xa_list_len(Ins) =:= 6) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(2, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(3, Ins))) andalso
            is_number(al_nth(4, Ins)) andalso
            al_truthy(xa_be_x64_i32_fits(al_nth(4, Ins))) andalso
            al_truthy(xa_be_x64_rmw_alu_p(al_nth(5, Ins))))) of
            true -> al_cons(("invalid SIB read-modify-write operand at #" ++ al_str(Idx)), Errs);
            false -> case (al_nth(2, Ins) =:= 4) of
                true -> al_cons(("illegal rsp SIB index at #" ++ al_str(Idx)), Errs);
                false -> Errs
            end
        end;
        AlCase_14 when AlCase_14 =:= 108; AlCase_14 =:= 109; AlCase_14 =:= 110; AlCase_14 =:= 113; AlCase_14 =:= 123; AlCase_14 =:= 124; AlCase_14 =:= 125; AlCase_14 =:= 129; AlCase_14 =:= 130; AlCase_14 =:= 131; AlCase_14 =:= 161; AlCase_14 =:= 162; AlCase_14 =:= 172; AlCase_14 =:= 174; AlCase_14 =:= 175; AlCase_14 =:= 176; AlCase_14 =:= 212; AlCase_14 =:= 213 -> case (al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(2, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(3, Ins)))) of
            true -> Errs;
            false -> al_cons(("invalid 3-reg AVX operand at #" ++ al_str(Idx)), Errs)
        end;
        AlCase_15 when AlCase_15 =:= 249; AlCase_15 =:= 250; AlCase_15 =:= 251; AlCase_15 =:= 252; AlCase_15 =:= 253; AlCase_15 =:= 254; AlCase_15 =:= 255; AlCase_15 =:= 256; AlCase_15 =:= 257; AlCase_15 =:= 258; AlCase_15 =:= 259; AlCase_15 =:= 260; AlCase_15 =:= 264; AlCase_15 =:= 265 -> case al_truthy(xa_be_x64_chk_avx2_int_ok(Op, Ins)) of
            true -> Errs;
            false -> al_cons(("invalid AVX2 int operand at #" ++ al_str(Idx)), Errs)
        end;
        112 -> case (al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(2, Ins))) andalso
            is_number(al_nth(3, Ins))) of
            true -> Errs;
            false -> al_cons(("invalid vextractf128 operand at #" ++ al_str(Idx)), Errs)
        end;
        76 -> case (al_truthy(xa_be_x64_chk_cc_p(al_nth(1, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(2, Ins))) andalso
            al_truthy(xa_be_x64_chk_reg_p(al_nth(3, Ins)))) of
            true -> Errs;
            false -> al_cons(("invalid cmovcc at #" ++ al_str(Idx)), Errs)
        end;
        _ -> Errs
    end.

%% Detect an instruction addressing `[rbp - k]` (k > 0); used for frameless retry and post-emission frame checks, so
%% its store list must stay in sync with `xa-be-x64-ins-rbp-below-p` (incl. SHA-NI `movdqu-mx`, opcode 151).
xa_be_x64_chk_neg_rbp_p(Ins) ->
    case (not (is_list(Ins) andalso Ins =/= [])) of
        true -> nil;
        false ->
            case al_car(Ins) of
                AlCase_1 when AlCase_1 =:= 2; AlCase_1 =:= 14; AlCase_1 =:= 38; AlCase_1 =:= 81; AlCase_1 =:= 95; AlCase_1 =:= 97; AlCase_1 =:= 106; AlCase_1 =:= 111; AlCase_1 =:= 114; AlCase_1 =:= 121; AlCase_1 =:= 126; AlCase_1 =:= 127; AlCase_1 =:= 134; AlCase_1 =:= 135; AlCase_1 =:= 143; AlCase_1 =:= 245; AlCase_1 =:= 261; AlCase_1 =:= 171 -> ((al_nth(2, Ins) =:= 5) andalso is_number(al_nth(3, Ins)) andalso (al_nth(3, Ins) < 0));
                AlCase_2 when AlCase_2 =:= 3; AlCase_2 =:= 39; AlCase_2 =:= 72; AlCase_2 =:= 73; AlCase_2 =:= 74; AlCase_2 =:= 96; AlCase_2 =:= 98; AlCase_2 =:= 107; AlCase_2 =:= 115; AlCase_2 =:= 122; AlCase_2 =:= 128; AlCase_2 =:= 136; AlCase_2 =:= 142; AlCase_2 =:= 144; AlCase_2 =:= 151 -> ((al_nth(1, Ins) =:= 5) andalso is_number(al_nth(2, Ins)) andalso (al_nth(2, Ins) < 0));
                148 -> ((al_nth(2, Ins) =:= 5) andalso is_number(al_nth(5, Ins)) andalso (al_nth(5, Ins) < 0));
                AlCase_3 when AlCase_3 =:= 40; AlCase_3 =:= 42; AlCase_3 =:= 44; AlCase_3 =:= 187; AlCase_3 =:= 196; AlCase_3 =:= 197; AlCase_3 =:= 210; AlCase_3 =:= 120; AlCase_3 =:= 246; AlCase_3 =:= 247 -> T4 = al_cdr(al_cdr(al_cdr(al_cdr(Ins)))),
                ((al_nth(2, Ins) =:= 5) andalso
                    (is_list(T4) andalso T4 =/= []) andalso
                    is_number(al_car(T4)) andalso
                    (al_car(T4) < 0));
                AlCase_4 when AlCase_4 =:= 41; AlCase_4 =:= 43; AlCase_4 =:= 45; AlCase_4 =:= 188; AlCase_4 =:= 190; AlCase_4 =:= 211; AlCase_4 =:= 248 -> T4_1 = al_cdr(al_cdr(al_cdr(al_cdr(Ins)))),
                ((al_nth(1, Ins) =:= 5) andalso
                    (is_list(T4_1) andalso T4_1 =/= []) andalso
                    is_number(al_car(T4_1)) andalso
                    (al_car(T4_1) < 0));
                _ -> nil
            end
    end.

%% Scan an emitted IR list for any negative `[rbp - k]` access to trigger 2-pass frameless fallback.
xa_be_x64_ir_uses_neg_rbp_p(Ir) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_chk_neg_rbp_p(al_car(Ir))) of
            true -> true;
            false -> xa_be_x64_ir_uses_neg_rbp_p(al_cdr(Ir))
        end
    end.

%% Check whether `xs` begins with a valid `gs:[504]` stack guard covering `min-frame` bytes (fast 3-inst guard
%% only for frames <= 4096 B; frame-sized guard with verified size and matching skip target otherwise).
xa_be_x64_chk_guard_at_p(Xs, MinFrame) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true ->
            case al_pairp(al_cdr(Xs)) of
                true ->
                    case al_pairp(al_cdr(al_cdr(Xs))) of
                        true ->
                            case (al_car(Xs) =:= [70, 11, 504]) of
                                true ->
                                    case ((MinFrame =< 4096) andalso
                                        (al_nth(1, Xs) =:= [22, 4, 11]) andalso
                                        (al_nth(2, Xs) =:= [5, "be", "rt_sb_stack_err"])) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case (al_nth(1, Xs) =:= [28, 11, 11]) of
                                                true ->
                                                    case al_pairp(al_nth(2, Xs)) of
                                                        true ->
                                                            case (al_car(al_nth(2, Xs)) =:= 5) of
                                                                true ->
                                                                    case (al_nth(1, al_nth(2, Xs)) =:= "e") of
                                                                        true ->
                                                                            case al_pairp(al_cdr(al_cdr(al_cdr(Xs)))) of
                                                                                true ->
                                                                                    begin
                                                                                        Lok = al_nth(2, al_nth(2, Xs)),
                                                                                        R3 = al_cdr(al_cdr(al_cdr(Xs))),
                                                                                        case ((al_car(R3) =:= [7, "rt_sb_stack_err"]) andalso
                                                                                            al_pairp(al_cdr(R3)) andalso
                                                                                            (al_nth(1, R3) =:= [0, Lok])) of
                                                                                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                                            _ ->
                                                                                                case al_pairp(al_cdr(R3)) of
                                                                                                    true ->
                                                                                                        case al_pairp(al_cdr(al_cdr(R3))) of
                                                                                                            true ->
                                                                                                                case al_pairp(al_cdr(al_cdr(al_cdr(R3)))) of
                                                                                                                    true ->
                                                                                                                        case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(R3))))) of
                                                                                                                            true ->
                                                                                                                                case al_pairp(al_car(R3)) of
                                                                                                                                    true ->
                                                                                                                                        case (al_car(al_car(R3)) =:= 11) of
                                                                                                                                            true ->
                                                                                                                                                case (al_nth(1, al_car(R3)) =:= 11) of
                                                                                                                                                    true ->
                                                                                                                                                        case al_truthy(begin
                                                                                                                                                            Imm = al_nth(2, al_car(R3)),
                                                                                                                                                            (is_number(Imm) andalso (not is_float(Imm)) andalso (Imm > 4096) andalso (Imm >= MinFrame))
                                                                                                                                                        end) of
                                                                                                                                                            true ->
                                                                                                                                                                ((al_nth(1, R3) =:= [5, "b", "rt_sb_stack_err"]) andalso
                                                                                                                                                                    (al_nth(2, R3) =:= [22, 4, 11]) andalso
                                                                                                                                                                    (al_nth(3, R3) =:= [5, "be", "rt_sb_stack_err"]) andalso
                                                                                                                                                                    (al_nth(4, R3) =:= [0, Lok]));
                                                                                                                                                            false -> nil
                                                                                                                                                        end;
                                                                                                                                                    false -> nil
                                                                                                                                                end;
                                                                                                                                            false -> nil
                                                                                                                                        end;
                                                                                                                                    false -> nil
                                                                                                                                end;
                                                                                                                            false -> nil
                                                                                                                        end;
                                                                                                                    false -> nil
                                                                                                                end;
                                                                                                            false -> nil
                                                                                                        end;
                                                                                                    false -> nil
                                                                                                end
                                                                                        end
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Single-pass IR scanner verifying per-instruction syntax, stack guard presence, frame prologue,
%% push-i GC header, negative rbp usage, and local label definitions/references.
xa_be_x64_chk_scan_loop(Xs, Idx, HasGuard, HasPushRbp, HasMovRbp, PushIVal, UsesNegRbp, DefinedLbls, RefLbls, Errs, MinFrame) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [HasGuard, HasPushRbp, HasMovRbp, PushIVal, DefinedLbls, RefLbls, Errs, UsesNegRbp];
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> -1
            end,
            E1 = xa_be_x64_chk_one_inst(Ins, Idx, Errs),
            Hg1 = case HasGuard of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_be_x64_chk_guard_at_p(Xs, MinFrame)
            end,
            Hpr = case HasPushRbp of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    (Ins =:= [18, 5])
            end,
            Hmr = case HasMovRbp of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    (Ins =:= [1, 5, 4])
            end,
            Unr = case UsesNegRbp of
                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                _ ->
                    xa_be_x64_chk_neg_rbp_p(Ins)
            end,
            Piv = case ((PushIVal =:= nil orelse PushIVal =:= []) andalso (Op =:= 20) andalso al_pairp(al_cdr(Ins))) of
                true -> al_nth(1, Ins);
                false -> PushIVal
            end,
            Dl1 = case (Op =:= 0) of
                true -> al_put(DefinedLbls, al_nth(1, Ins), true);
                false -> DefinedLbls
            end,
            Rl1 = case ((Op =:= 7) orelse (Op =:= 8)) of
                true -> al_cons(al_nth(1, Ins), RefLbls);
                false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                    true -> al_cons(al_nth(2, Ins), RefLbls);
                    false -> RefLbls
                end
            end,
            xa_be_x64_chk_scan_loop(
                al_cdr(Xs),
                al_wrap((Idx + 1)),
                Hg1,
                Hpr,
                Hmr,
                Piv,
                Unr,
                Dl1,
                Rl1,
                E1,
                MinFrame
            )
    end.

%% Verify that every numeric local branch target referenced in the IR has a matching label definition.
xa_be_x64_chk_local_refs(Refs, DefinedLbls, Errs) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> Errs;
        false ->
            Lbl = al_car(Refs),
            case (is_number(Lbl) andalso (not maps:is_key(Lbl, DefinedLbls))) of
                true ->
                    xa_be_x64_chk_local_refs(
                        al_cdr(Refs),
                        DefinedLbls,
                        al_cons(("undefined local numeric label: " ++ al_str(Lbl)), Errs)
                    );
                false -> xa_be_x64_chk_local_refs(al_cdr(Refs), DefinedLbls, Errs)
            end
    end.

%% Run post-emission structural verification on a compiled x86-64 IR function with an explicit minimum guard size.
xa_be_x64_check_ir_full(X86IrList, CountedP, NGcSlots, NoguardP, MinFrame) ->
    Body = case ((is_list(X86IrList) andalso X86IrList =/= []) andalso
        al_pairp(al_car(X86IrList)) andalso
        ((al_car(al_car(X86IrList)) =:= 51) orelse (al_car(al_car(X86IrList)) =:= 191))) of
        true -> al_cdr(X86IrList);
        false -> X86IrList
    end,
    case ((Body =:= nil orelse Body =:= []) orelse
        (not al_pairp(al_car(Body))) orelse
        (not (al_car(al_car(Body)) =:= 0))) of
        true -> [nil | ["x86-ir-list must start with (0 fn-lbl)"]];
        false ->
            Sr = xa_be_x64_chk_scan_loop(Body, 0, nil, nil, nil, nil, nil, #{}, nil, nil, MinFrame),
            HasGuard = al_nth(0, Sr),
            HasPush = al_nth(1, Sr),
            HasMov = al_nth(2, Sr),
            PushIVal = al_nth(3, Sr),
            DefLbls = al_nth(4, Sr),
            RefLbls = al_nth(5, Sr),
            E0 = al_nth(6, Sr),
            UsesNegRbp = al_nth(7, Sr),
            E1 = case (al_truthy(NoguardP) orelse al_truthy(HasGuard)) of
                true -> E0;
                false -> al_cons("missing entry stack guard (gs:[504])", E0)
            end,
            E1b = case (al_truthy(UsesNegRbp) andalso (not (al_truthy(HasPush) andalso al_truthy(HasMov)))) of
                true -> al_cons("frameless function accesses negative [rbp-k] frame offset", E1);
                false -> E1
            end,
            E2 = case al_truthy(CountedP) of
                true ->
                    case (not (al_truthy(HasPush) andalso al_truthy(HasMov))) of
                        true -> al_cons("counted frame missing push rbp; mov rbp, rsp", E1b);
                        false -> case ((PushIVal =:= nil orelse PushIVal =:= []) orelse (PushIVal < NGcSlots)) of
                            true -> al_cons("counted frame push-i header smaller than n-gc-slots", E1b);
                            false -> E1b
                        end
                    end;
                false -> E1b
            end,
            E3 = xa_be_x64_chk_local_refs(RefLbls, DefLbls, E2),
            FinalErrs = lists:reverse(E3),
            al_cons((FinalErrs =:= nil orelse FinalErrs =:= []), FinalErrs)
    end.

%% Run post-emission structural verification on a compiled x86-64 IR function (entry label,
%% stack guard, frameless safety, counted frame header >= n-gc-slots, and resolved local labels).
xa_be_x64_check_ir_opts(X86IrList, CountedP, NGcSlots, NoguardP) ->
    xa_be_x64_check_ir_full(X86IrList, CountedP, NGcSlots, NoguardP, 0).

%% Value of the first push-i of a function's IR (its counted-frame header), or nil. At -O2 a header below n-gc-slots
%% is the xa-gcd-run prologue (running or floor count); the checker then only requires it to cover the saved roots.
xa_be_x64_ir_first_pushi(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Xs)) =:= 20) of
            true -> al_nth(1, al_car(Xs));
            false -> xa_be_x64_ir_first_pushi(al_cdr(Xs))
        end
    end.

%% Run post-emission x86-64 IR verification with stack guard enforcement enabled.
xa_be_x64_check_ir(X86IrList, CountedP, NGcSlots) ->
    xa_be_x64_check_ir_opts(X86IrList, CountedP, NGcSlots, nil).

%% True when a 64-bit `[rbp+off]` store is overwritten in straight-line safe code before any read, call, or branch.
% local
% -spec xa_be_x64_up_dead_rbp_st_p(any(), any(), integer()) -> any().
xa_be_x64_up_dead_rbp_st_p(Off, Xs, Fuel) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            X = al_car(Xs),
            Op = al_car(X),
            case ((Op =:= 0) orelse (Op =:= 51) orelse (Op =:= 191)) of
                true -> xa_be_x64_up_dead_rbp_st_p(Off, al_cdr(Xs), al_wrap((Fuel - 1)));
                false -> case (((Op =:= 3) orelse (Op =:= 142)) andalso (al_nth(1, X) =:= 5)) of
                    true -> D = al_nth(2, X),
                    case (D =:= Off) of
                        true -> true;
                        false -> case ((D >= al_wrap((Off - 7))) andalso (D =< al_wrap((Off + 7)))) of
                            true -> nil;
                            false -> xa_be_x64_up_dead_rbp_st_p(Off, al_cdr(Xs), al_wrap((Fuel - 1)))
                        end
                    end;
                    false -> case ((Op =:= 2) orelse
                        (Op =:= 38) orelse
                        (Op =:= 135) orelse
                        (Op =:= 143) orelse
                        (Op =:= 245) orelse
                        (Op =:= 261)) of
                        true -> Rd = al_nth(1, X),
                        B = al_nth(2, X),
                        D_1 = al_nth(3, X),
                        case ((Rd =:= 4) orelse
                            (Rd =:= 5) orelse
                            (B =:= 4) orelse
                            ((B =:= 5) andalso (D_1 >= al_wrap((Off - 7))) andalso (D_1 =< al_wrap((Off + 7))))) of
                            true -> nil;
                            false -> xa_be_x64_up_dead_rbp_st_p(Off, al_cdr(Xs), al_wrap((Fuel - 1)))
                        end;
                        false -> case ((Op =:= 14) andalso
                            (not (al_nth(1, X) =:= 4)) andalso
                            (not (al_nth(1, X) =:= 5)) andalso
                            (not (al_nth(2, X) =:= 5)) andalso
                            (not (al_nth(2, X) =:= 4))) of
                            true -> xa_be_x64_up_dead_rbp_st_p(Off, al_cdr(Xs), al_wrap((Fuel - 1)));
                            false -> case al_truthy(case Op of
                                AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 4; AlCase_1 =:= 15; AlCase_1 =:= 16; AlCase_1 =:= 56; AlCase_1 =:= 70; AlCase_1 =:= 163; AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 31; AlCase_1 =:= 32; AlCase_1 =:= 33; AlCase_1 =:= 34; AlCase_1 =:= 35; AlCase_1 =:= 36; AlCase_1 =:= 37; AlCase_1 =:= 61; AlCase_1 =:= 62; AlCase_1 =:= 69; AlCase_1 =:= 77; AlCase_1 =:= 78; AlCase_1 =:= 137; AlCase_1 =:= 138; AlCase_1 =:= 139; AlCase_1 =:= 141; AlCase_1 =:= 183; AlCase_1 =:= 189; AlCase_1 =:= 207 -> ((not (al_nth(1, X) =:= 4)) andalso (not (al_nth(1, X) =:= 5)));
                                AlCase_2 when AlCase_2 =:= 40; AlCase_2 =:= 42; AlCase_2 =:= 44; AlCase_2 =:= 120; AlCase_2 =:= 148; AlCase_2 =:= 187 -> ((not (al_nth(1, X) =:= 4)) andalso
                                    (not (al_nth(1, X) =:= 5)) andalso
                                    (not (al_nth(2, X) =:= 4)) andalso
                                    (not (al_nth(2, X) =:= 5)) andalso
                                    (not (al_nth(3, X) =:= 4)) andalso
                                    (not (al_nth(3, X) =:= 5)));
                                AlCase_3 when AlCase_3 =:= 76; AlCase_3 =:= 140; AlCase_3 =:= 145 -> ((not (al_nth(2, X) =:= 4)) andalso (not (al_nth(2, X) =:= 5)));
                                AlCase_4 when AlCase_4 =:= 10; AlCase_4 =:= 13; AlCase_4 =:= 22; AlCase_4 =:= 28; AlCase_4 =:= 263 -> true;
                                _ -> nil
                            end) of
                                true -> xa_be_x64_up_dead_rbp_st_p(Off, al_cdr(Xs), al_wrap((Fuel - 1)));
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Filter `kslot-m` across a direct call, keeping only `[rbp-8]` frame counts and nil (`7`) GC-slot constants.
% local
xa_be_x64_up_keep_call_ks(Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> case ((al_car(al_car(Ks)) =:= -8) orelse (al_cdr(al_car(Ks)) =:= 7)) of
            true -> xa_be_x64_up_keep_call_ks(al_cdr(Ks), al_cons(al_car(Ks), Acc));
            false -> xa_be_x64_up_keep_call_ks(al_cdr(Ks), Acc)
        end
    end.

%% True when flag-preserving `ins1` (`mov-rr`/`mov-ri`/`lea-rm`) is independent of `cmp`/`test` `ins` inputs.
% local
xa_be_x64_up_cmp_indep_p(Ins, Ins1) ->
    Op = al_car(Ins),
    Op1 = al_car(Ins1),
    case ((Op =:= 10) orelse (Op =:= 13) orelse (Op =:= 22) orelse (Op =:= 28) orelse (Op =:= 263)) of
        true ->
            case ((Op1 =:= 1) orelse (Op1 =:= 4) orelse (Op1 =:= 14)) of
                true ->
                    begin
                        D = al_nth(1, Ins1),
                        ((not (D =:= 4)) andalso
                            (not (D =:= 5)) andalso
                            (not (D =:= al_nth(1, Ins))) andalso
                            ((Op =:= 10) orelse (Op =:= 13) orelse (not (D =:= al_nth(2, Ins)))))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Single GPR destination of a frame-preserving op (not writing `rbp` or frame memory), -1 if pure/no-GPR-write, -2 else.
% local
xa_be_x64_up_safe_def(Ins, Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 10; AlCase_1 =:= 13; AlCase_1 =:= 22; AlCase_1 =:= 28; AlCase_1 =:= 263; AlCase_1 =:= 50; AlCase_1 =:= 51; AlCase_1 =:= 191; AlCase_1 =:= 150 -> -1;
        AlCase_2 when AlCase_2 =:= 1; AlCase_2 =:= 2; AlCase_2 =:= 4; AlCase_2 =:= 11; AlCase_2 =:= 12; AlCase_2 =:= 15; AlCase_2 =:= 16; AlCase_2 =:= 23; AlCase_2 =:= 24; AlCase_2 =:= 25; AlCase_2 =:= 26; AlCase_2 =:= 27; AlCase_2 =:= 31; AlCase_2 =:= 32; AlCase_2 =:= 33; AlCase_2 =:= 34; AlCase_2 =:= 35; AlCase_2 =:= 36; AlCase_2 =:= 37; AlCase_2 =:= 38; AlCase_2 =:= 56; AlCase_2 =:= 61; AlCase_2 =:= 62; AlCase_2 =:= 69; AlCase_2 =:= 70; AlCase_2 =:= 77; AlCase_2 =:= 78; AlCase_2 =:= 135; AlCase_2 =:= 137; AlCase_2 =:= 138; AlCase_2 =:= 139; AlCase_2 =:= 141; AlCase_2 =:= 143; AlCase_2 =:= 163; AlCase_2 =:= 183; AlCase_2 =:= 189; AlCase_2 =:= 207; AlCase_2 =:= 245; AlCase_2 =:= 261 -> D = al_nth(1, Ins),
        case (D =:= 5) of
            true -> -2;
            false -> D
        end;
        14 -> D_1 = al_nth(1, Ins),
        case ((D_1 =:= 5) orelse (al_nth(2, Ins) =:= 5)) of
            true -> -2;
            false -> D_1
        end;
        AlCase_3 when AlCase_3 =:= 40; AlCase_3 =:= 42; AlCase_3 =:= 44; AlCase_3 =:= 120; AlCase_3 =:= 148; AlCase_3 =:= 187 -> D_2 = al_nth(1, Ins),
        case ((D_2 =:= 5) orelse (al_nth(2, Ins) =:= 5) orelse (al_nth(3, Ins) =:= 5)) of
            true -> -2;
            false -> D_2
        end;
        AlCase_4 when AlCase_4 =:= 76; AlCase_4 =:= 140; AlCase_4 =:= 145 -> D_3 = al_nth(2, Ins),
        case (D_3 =:= 5) of
            true -> -2;
            false -> D_3
        end;
        _ -> -2
    end.

%% Update straight-line constant-slot map `ks` after emitting `ins`, invalidating conservatively on writes to rbp/frame.
% local
xa_be_x64_up_next_ks(Ins, Op, Smin, Ks, Acc) ->
    case (Smin =:= 0) of
        true -> nil;
        false -> case ((Op =:= 0) orelse
            (Op =:= 7) orelse
            (Op =:= 8) orelse
            (Op =:= 21) orelse
            (Op =:= 59) orelse
            (Op =:= 60)) of
            true -> nil;
            false -> case (Op =:= 9) of
                true -> case (Ks =:= nil orelse Ks =:= []) of
                    true -> nil;
                    false -> xa_be_x64_up_keep_call_ks(Ks, nil)
                end;
                false -> case ((Op =:= 20) andalso (is_list(Acc) andalso Acc =/= []) andalso (al_car(Acc) =:= [1, 5, 4])) of
                    true -> [al_cons(-8, al_nth(1, Ins))];
                    false -> case ((Op =:= 3) andalso (al_nth(1, Ins) =:= 5)) of
                        true -> case (Ks =:= nil orelse Ks =:= []) of
                            true -> nil;
                            false -> xa_be_x64_peep_al_del_slot_overlap(al_nth(2, Ins), 8, Ks, nil)
                        end;
                        false -> case ((Op =:= 142) andalso (al_nth(1, Ins) =:= 5)) of
                            true -> Off = al_nth(2, Ins),
                            case ((Off =:= -8) orelse ((Off < -8) andalso (Off >= Smin))) of
                                true ->
                                    al_cons(al_cons(Off, al_nth(3, Ins)), case (Ks =:= nil orelse Ks =:= []) of
    true -> nil;
    false -> xa_be_x64_peep_al_del_slot_overlap(Off, 8, Ks, nil)
end);
                                false -> nil
                            end;
                            false -> case (xa_be_x64_up_safe_def(Ins, Op) >= -1) of
                                true -> Ks;
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Update straight-line `[rbp+off] -> reg` cache `sm` after emitting `ins`.
% local
xa_be_x64_up_next_sm(Ins, Op, Smin, Sm) ->
    case (Smin =:= 0) of
        true -> nil;
        false -> case ((Op =:= 3) andalso (al_nth(1, Ins) =:= 5)) of
            true -> Off = al_nth(2, Ins),
            R = al_nth(3, Ins),
            Sm0 = case (Sm =:= nil orelse Sm =:= []) of
                true -> nil;
                false -> xa_be_x64_peep_al_del_slot_overlap(Off, 8, Sm, nil)
            end,
            case ((Off < -8) andalso (Off >= Smin) andalso (not (R =:= 4)) andalso (not (R =:= 5))) of
                true -> al_cons(al_cons(Off, R), Sm0);
                false -> Sm0
            end;
            false -> case ((Op =:= 142) andalso (al_nth(1, Ins) =:= 5)) of
                true -> case (Sm =:= nil orelse Sm =:= []) of
                    true -> nil;
                    false -> xa_be_x64_peep_al_del_slot_overlap(al_nth(2, Ins), 8, Sm, nil)
                end;
                false -> case ((Op =:= 2) andalso
                    (al_nth(2, Ins) =:= 5) andalso
                    (al_nth(3, Ins) < -8) andalso
                    (al_nth(3, Ins) >= Smin) andalso
                    (not (al_nth(1, Ins) =:= 4)) andalso
                    (not (al_nth(1, Ins) =:= 5))) of
                    true -> D = al_nth(1, Ins),
                    Off_1 = al_nth(3, Ins),
                    Sm0_1 = case (Sm =:= nil orelse Sm =:= []) of
                        true -> nil;
                        false -> xa_be_x64_peep_al_del_slot_reg(D, xa_be_x64_peep_al_del_slot_overlap(Off_1, 8, Sm, nil), nil)
                    end,
                    al_cons(al_cons(Off_1, D), Sm0_1);
                    false -> Sd = xa_be_x64_up_safe_def(Ins, Op),
                    case (Sd =:= -1) of
                        true -> Sm;
                        false -> case (Sd >= 0) of
                            true -> case (Sm =:= nil orelse Sm =:= []) of
                                true -> nil;
                                false -> xa_be_x64_peep_al_del_slot_reg(Sd, Sm, nil)
                            end;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% True when any instruction in `xs` escapes a frame address at or above `esc-lim` (0 rejects any `rbp`/`rsp` escape).
% local
xa_be_x64_up_esc_rbp_p(Xs, EscLim) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            X = al_car(Xs),
            Op = al_car(X),
            case (((Op =:= 14) andalso
                    ((al_nth(2, X) =:= 4) orelse
                        ((al_nth(2, X) =:= 5) andalso
                            ((EscLim >= 0) orelse (not is_number(al_nth(3, X))) orelse (al_nth(3, X) >= EscLim))))) orelse
                ((Op =:= 148) andalso
                    ((al_nth(2, X) =:= 5) orelse (al_nth(3, X) =:= 5) orelse (al_nth(2, X) =:= 4))) orelse
                ((Op =:= 1) andalso
                    (((al_nth(2, X) =:= 5) andalso (not (al_nth(1, X) =:= 4))) orelse
                        ((al_nth(2, X) =:= 4) andalso (not (al_nth(1, X) =:= 5)))))) of
                true -> true;
                false -> xa_be_x64_up_esc_rbp_p(al_cdr(Xs), EscLim)
            end
    end.

%% Final single-pass microarch cleanup: dead `[rbp+off]` stores, dup const slots, slot->reg reload forward, copy-chain
%% break, branch-over-jmp inversion, fallthrough jmp deletion, and `cmp`/`test`+`jcc` macro-fusion adjacency.
% local
xa_be_x64_up_walk(Xs, Smin, Ks, Sm, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Smin < 0) andalso
                ((Op =:= 142) orelse (Op =:= 3)) andalso
                (al_nth(1, Ins) =:= 5) andalso
                al_truthy(begin
                    Off = al_nth(2, Ins),
                    case (Off < -8) of
                        true ->
                            case (Off >= Smin) of
                                true ->
                                    case ((Off band 7) =:= 0) of true -> xa_be_x64_up_dead_rbp_st_p(Off, R1, 16); false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end
                end)) of
                true -> xa_be_x64_up_walk(
                    R1,
                    Smin,
                    case (Ks =:= nil orelse Ks =:= []) of
                        true -> nil;
                        false -> xa_be_x64_peep_al_del_slot_overlap(al_nth(2, Ins), 8, Ks, nil)
                    end,
                    case (Sm =:= nil orelse Sm =:= []) of
                        true -> nil;
                        false -> xa_be_x64_peep_al_del_slot_overlap(al_nth(2, Ins), 8, Sm, nil)
                    end,
                    Acc
                );
                false -> case ((Smin < 0) andalso
                    (Op =:= 142) andalso
                    (al_nth(1, Ins) =:= 5) andalso
                    (not (Ks =:= nil orelse Ks =:= [])) andalso
                    al_truthy(begin
                        Off_1 = al_nth(2, Ins),
                        (((Off_1 =:= -8) orelse ((Off_1 < -8) andalso (Off_1 >= Smin))) andalso
                            (xa_be_x64_peep_al_get(Off_1, Ks) =:= al_nth(3, Ins)))
                    end)) of
                    true -> xa_be_x64_up_walk(R1, Smin, Ks, Sm, Acc);
                    false -> case ((Smin < 0) andalso
                        (Op =:= 2) andalso
                        (al_nth(2, Ins) =:= 5) andalso
                        (al_nth(3, Ins) < -8) andalso
                        (al_nth(3, Ins) >= Smin) andalso
                        (not (al_nth(1, Ins) =:= 4)) andalso
                        (not (al_nth(1, Ins) =:= 5)) andalso
                        (((not (Ks =:= nil orelse Ks =:= [])) andalso
                                is_number(xa_be_x64_peep_al_get(al_nth(3, Ins), Ks))) orelse
                            ((not (Sm =:= nil orelse Sm =:= [])) andalso
                                (not al_null(xa_be_x64_peep_al_get(al_nth(3, Ins), Sm)))))) of
                        true -> D = al_nth(1, Ins),
                        Off_2 = al_nth(3, Ins),
                        Kv = case (Ks =:= nil orelse Ks =:= []) of
                            true -> nil;
                            false -> xa_be_x64_peep_al_get(Off_2, Ks)
                        end,
                        Sr = case is_number(Kv) of
                            true -> nil;
                            false -> xa_be_x64_peep_al_get(Off_2, Sm)
                        end,
                        case is_number(Kv) of
                            true -> xa_be_x64_up_walk(
                                R1,
                                Smin,
                                Ks,
                                case (Sm =:= nil orelse Sm =:= []) of
                                    true -> nil;
                                    false -> xa_be_x64_peep_al_del_slot_reg(D, Sm, nil)
                                end,
                                al_cons([4, D, Kv], Acc)
                            );
                            false -> case (Sr =:= D) of
                                true -> xa_be_x64_up_walk(R1, Smin, Ks, Sm, Acc);
                                false -> xa_be_x64_up_walk(
                                    R1,
                                    Smin,
                                    Ks,
                                    case (Sm =:= nil orelse Sm =:= []) of
                                        true -> nil;
                                        false -> xa_be_x64_peep_al_del_slot_reg(D, Sm, nil)
                                    end,
                                    al_cons([1, D, Sr], Acc)
                                )
                            end
                        end;
                        false -> case ((Op =:= 1) andalso
                            (not (al_nth(1, Ins) =:= 4)) andalso
                            (not (al_nth(1, Ins) =:= 5)) andalso
                            (not (al_nth(2, Ins) =:= 4)) andalso
                            (not (al_nth(2, Ins) =:= 5)) andalso
                            (not (al_nth(1, Ins) =:= al_nth(2, Ins))) andalso
                            (is_list(R1) andalso R1 =/= []) andalso
                            (al_car(al_car(R1)) =:= 1) andalso
                            (al_nth(2, al_car(R1)) =:= al_nth(1, Ins)) andalso
                            (not (al_nth(1, al_car(R1)) =:= 4)) andalso
                            (not (al_nth(1, al_car(R1)) =:= 5)) andalso
                            (not (al_nth(1, al_car(R1)) =:= al_nth(2, Ins)))) of
                            true -> M2 = [1, al_nth(1, al_car(R1)), al_nth(2, Ins)],
                            Sm1 = xa_be_x64_up_next_sm(M2, 1, Smin, xa_be_x64_up_next_sm(Ins, 1, Smin, Sm)),
                            xa_be_x64_up_walk(al_cdr(R1), Smin, Ks, Sm1, [M2 | al_cons(Ins, Acc)]);
                            false -> case (((Op =:= 5) orelse (Op =:= 6)) andalso
                                al_truthy(xa_be_x64_invertible_cc_p(al_nth(1, Ins))) andalso
                                (is_list(R1) andalso R1 =/= []) andalso
                                (al_car(al_car(R1)) =:= 7) andalso
                                al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(R1)))) andalso
                                al_pairp(al_cdr(R1)) andalso
                                (al_car(al_car(al_cdr(R1))) =:= 0) andalso
                                (al_nth(1, al_car(al_cdr(R1))) =:= al_nth(2, Ins))) of
                                true -> xa_be_x64_up_walk(
                                    al_cdr(R1),
                                    Smin,
                                    Ks,
                                    Sm,
                                    al_cons([5, xa_be_x64_invert_cc(al_nth(1, Ins)), al_nth(1, al_car(R1))], Acc)
                                );
                                false -> case ((Op =:= 7) andalso
                                    (is_list(R1) andalso R1 =/= []) andalso
                                    (al_car(al_car(R1)) =:= 0) andalso
                                    (al_nth(1, al_car(R1)) =:= al_nth(1, Ins))) of
                                    true -> xa_be_x64_up_walk(R1, Smin, Ks, Sm, Acc);
                                    false -> case ((is_list(R1) andalso R1 =/= []) andalso
                                        al_pairp(al_cdr(R1)) andalso
                                        ((al_car(al_car(al_cdr(R1))) =:= 5) orelse (al_car(al_car(al_cdr(R1))) =:= 6)) andalso
                                        al_truthy(xa_be_x64_up_cmp_indep_p(Ins, al_car(R1)))) of
                                        true -> Ks1 = xa_be_x64_up_next_ks(al_car(R1), al_car(al_car(R1)), Smin, Ks, Acc),
                                        Sm1_1 = xa_be_x64_up_next_sm(al_car(R1), al_car(al_car(R1)), Smin, Sm),
                                        xa_be_x64_up_walk(
                                            al_cdr(al_cdr(R1)),
                                            Smin,
                                            Ks1,
                                            Sm1_1,
                                            [al_car(al_cdr(R1)) | [Ins | al_cons(al_car(R1), Acc)]]
                                        );
                                        false -> xa_be_x64_up_walk(
                                            R1,
                                            Smin,
                                            xa_be_x64_up_next_ks(Ins, Op, Smin, Ks, Acc),
                                            xa_be_x64_up_next_sm(Ins, Op, Smin, Sm),
                                            al_cons(Ins, Acc)
                                        )
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% True when `xs` contains a `(23/24 r _); (5/6 "o" _); (1 _ r)` overflow-copy candidate (0-alloc prescan).
% local
xa_be_x64_ovf_has_jo_p(Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs)) orelse al_null(al_cdr(al_cdr(Xs)))) of
        true -> nil;
        false -> case al_truthy(begin
            X = al_car(Xs),
            Y = al_car(al_cdr(Xs)),
            Z = al_nth(2, Xs),
            (((al_car(X) =:= 23) orelse (al_car(X) =:= 24)) andalso
                ((al_car(Y) =:= 5) orelse (al_car(Y) =:= 6)) andalso
                (al_nth(1, Y) =:= "o") andalso
                (al_car(Z) =:= 1) andalso
                (al_nth(2, Z) =:= al_nth(1, X)))
        end) of
            true -> true;
            false -> xa_be_x64_ovf_has_jo_p(al_cdr(Xs))
        end
    end.

%% True when caller-saved GPR `r` is proven dead along straight-line `xs` (clobbered, overwritten, or dead in `ret-mask` at `ret`).
% local
% -spec xa_be_x64_ovf_dead_p(any(), any(), any(), any(), any(), integer()) -> any().
xa_be_x64_ovf_dead_p(R, Xs, LtM, CallArityM, RetMask, Fuel) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            Rb = al_wrap((1 bsl (R band 63))),
            case ((Op =:= 0) orelse (Op =:= 51) orelse (Op =:= 191)) of
                true -> xa_be_x64_ovf_dead_p(R, al_cdr(Xs), LtM, CallArityM, RetMask, al_wrap((Fuel - 1)));
                false -> case (Op =:= 21) of
                    true -> ((RetMask band Rb) =:= 0);
                    false -> case (Op =:= 9) of
                        true -> ((xa_be_x64_lv_call_use_mask(al_nth(1, Ins), CallArityM) band Rb) =:= 0);
                        false -> case (((Op =:= 7) orelse (Op =:= 8)) andalso maps:is_key(al_nth(1, Ins), LtM)) of
                            true -> xa_be_x64_ovf_dead_p(
                                R,
                                maps:get(al_nth(1, Ins), LtM, nil),
                                LtM,
                                CallArityM,
                                RetMask,
                                al_wrap((Fuel - 1))
                            );
                            false -> case ((((Op =:= 4) orelse (Op =:= 15) orelse (Op =:= 16) orelse (Op =:= 70)) andalso
                                    (al_nth(1, Ins) =:= R)) orelse
                                (((Op =:= 27) orelse (Op =:= 163)) andalso
                                    (al_nth(1, Ins) =:= R) andalso
                                    (al_nth(2, Ins) =:= R)) orelse
                                (((Op =:= 1) orelse
                                        (Op =:= 2) orelse
                                        (Op =:= 14) orelse
                                        (Op =:= 38) orelse
                                        (Op =:= 135) orelse
                                        (Op =:= 143) orelse
                                        (Op =:= 245) orelse
                                        (Op =:= 261)) andalso
                                    (al_nth(1, Ins) =:= R) andalso
                                    (not (al_nth(2, Ins) =:= R)))) of
                                true -> true;
                                false -> case ((Ins =:= [1, 4, 5]) orelse
                                    (Ins =:= [19, 5]) orelse
                                    (Ins =:= [150, 224, 0]) orelse
                                    al_truthy(begin
                                        Mw = xa_be_x64_lv_straight_rw_mask(Ins),
                                        ((Mw >= 0) andalso ((Mw band Rb) =:= 0))
                                    end)) of
                                    true -> xa_be_x64_ovf_dead_p(R, al_cdr(Xs), LtM, CallArityM, RetMask, al_wrap((Fuel - 1)));
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Match `(1 r a); mid[0..6]; (23/24 r b); (5/6 "o" L_slow); (1 dst r)` where `dst` is `a` (or `b` for `add`) and `r` is
%% dead on all exits, returning `(list rev-mid new-alu undo-alu L_slow rest)` or nil.
% local
% -spec xa_be_x64_ovf_match(any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_be_x64_ovf_match(R, A, Xs, LtM, CallArityM, RetMask, Fuel, Mid) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case (((Op =:= 23) orelse (Op =:= 24)) andalso
                (al_nth(1, Ins) =:= R) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                al_pairp(al_cdr(R1)) andalso
                al_truthy(begin
                    B = al_nth(2, Ins),
                    Jo = al_car(R1),
                    Mv = al_car(al_cdr(R1)),
                    case (not (B =:= R)) of
                        true ->
                            case (not (B =:= A)) of
                                true ->
                                    case (not (B =:= 4)) of
                                        true ->
                                            case (not (B =:= 5)) of
                                                true ->
                                                    case ((al_car(Jo) =:= 5) orelse (al_car(Jo) =:= 6)) of
                                                        true ->
                                                            case (al_nth(1, Jo) =:= "o") of
                                                                true ->
                                                                    case maps:is_key(al_nth(2, Jo), LtM) of
                                                                        true ->
                                                                            case (al_car(Mv) =:= 1) of
                                                                                true ->
                                                                                    case (al_nth(2, Mv) =:= R) of
                                                                                        true ->
                                                                                            begin
                                                                                                Dst = al_nth(1, Mv),
                                                                                                Lslow = al_nth(2, Jo),
                                                                                                case ((Dst =:= A) orelse ((Op =:= 23) andalso (Dst =:= B))) of
                                                                                                    true ->
                                                                                                        case al_truthy(xa_be_x64_ovf_dead_p(R, maps:get(Lslow, LtM, nil), LtM, CallArityM, RetMask, 16)) of
                                                                                                            true ->
                                                                                                                case al_truthy(xa_be_x64_pp_flags_dead_p(maps:get(Lslow, LtM, nil), 16)) of
                                                                                                                    true ->
                                                                                                                        xa_be_x64_ovf_dead_p(R, al_cdr(al_cdr(R1)), LtM, CallArityM, RetMask, 16);
                                                                                                                    false -> nil
                                                                                                                end;
                                                                                                            false -> nil
                                                                                                        end;
                                                                                                    false -> nil
                                                                                                end
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
                end)) of
                true -> B_1 = al_nth(2, Ins),
                Jo_1 = al_car(R1),
                Dst_1 = al_nth(1, al_car(al_cdr(R1))),
                Oth = case (Dst_1 =:= A) of
                    true -> B_1;
                    false -> A
                end,
                [
                    Mid,
                    [Op, Dst_1, Oth],
                    [
                        case (Op =:= 23) of
                            true -> 24;
                            false -> 23
                        end,
                        Dst_1,
                        Oth
                    ],
                    al_nth(2, Jo_1),
                    al_cdr(al_cdr(R1))
                ];
                false -> case (Fuel =< 0) of
                    true -> nil;
                    false -> case (((Op =:= 5) orelse (Op =:= 6)) andalso
                        maps:is_key(al_nth(2, Ins), LtM) andalso
                        al_truthy(xa_be_x64_ovf_dead_p(R, maps:get(al_nth(2, Ins), LtM, nil), LtM, CallArityM, RetMask, 16))) of
                        true -> xa_be_x64_ovf_match(R, A, R1, LtM, CallArityM, RetMask, al_wrap((Fuel - 1)), al_cons(Ins, Mid));
                        false -> case ((((Op =:= 1) orelse
                                    (Op =:= 4) orelse
                                    (Op =:= 14) orelse
                                    (Op =:= 25) orelse
                                    (Op =:= 26) orelse
                                    (Op =:= 27) orelse
                                    (Op =:= 31) orelse
                                    (Op =:= 32) orelse
                                    (Op =:= 33)) andalso
                                (not (al_nth(1, Ins) =:= R)) andalso
                                (not (al_nth(1, Ins) =:= A)) andalso
                                ((Op =:= 4) orelse
                                    (Op =:= 31) orelse
                                    (Op =:= 32) orelse
                                    (Op =:= 33) orelse
                                    (not (al_nth(2, Ins) =:= R)))) orelse
                            (((Op =:= 10) orelse (Op =:= 13)) andalso (not (al_nth(1, Ins) =:= R))) orelse
                            (((Op =:= 22) orelse (Op =:= 28) orelse (Op =:= 263)) andalso
                                (not (al_nth(1, Ins) =:= R)) andalso
                                (not (al_nth(2, Ins) =:= R)))) of
                            true -> xa_be_x64_ovf_match(R, A, R1, LtM, CallArityM, RetMask, al_wrap((Fuel - 1)), al_cons(Ins, Mid));
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Walk `xs` rewriting checked `add`/`sub`+`jo`+`mov` sequences in place with cold 2-insn undo stubs appended at the tail.
% local
xa_be_x64_ovf_walk(Xs, LtM, CallArityM, RetMask, Pfx, Nx, Acc, Stubs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case (Stubs =:= nil orelse Stubs =:= []) of
                true -> lists:reverse(Acc);
                false -> xa_rev_prepend(Acc, lists:reverse(Stubs))
            end;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 1) andalso
                al_truthy(begin
                    R = al_nth(1, Ins),
                    A = al_nth(2, Ins),
                    ((not (R =:= A)) andalso
                        ((61496 band al_wrap((1 bsl (R band 63)))) =:= 0) andalso
                        (not (A =:= 4)) andalso
                        (not (A =:= 5)))
                end)) of
                true ->
                    M = xa_be_x64_ovf_match(al_nth(1, Ins), al_nth(2, Ins), al_cdr(Xs), LtM, CallArityM, RetMask, 6, nil),
                    case (M =:= nil orelse M =:= []) of
                        true -> xa_be_x64_ovf_walk(al_cdr(Xs), LtM, CallArityM, RetMask, Pfx, Nx, al_cons(Ins, Acc), Stubs);
                        false ->
                            Ulbl = (Pfx ++ al_str(Nx)),
                            xa_be_x64_ovf_walk(
                                al_nth(4, M),
                                LtM,
                                CallArityM,
                                RetMask,
                                Pfx,
                                al_wrap((Nx + 1)),
                                [[5, "o", Ulbl] | al_cons(al_nth(1, M), xa_append_fast(al_nth(0, M), Acc))],
                                [[7, al_nth(3, M)] | [al_nth(2, M) | al_cons([0, Ulbl], Stubs)]]
                            )
                    end;
                false -> xa_be_x64_ovf_walk(al_cdr(Xs), LtM, CallArityM, RetMask, Pfx, Nx, al_cons(Ins, Acc), Stubs)
            end
    end.

%% True when IR `xs` writes or reads TC MV lanes (`gs:[216]`/`gs:[224]`), matching `xa-be-x64-lv-split`.
% local
xa_be_x64_ovf_has_mv_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (((Op =:= 71) andalso ((al_nth(1, Ins) =:= 216) orelse (al_nth(1, Ins) =:= 224))) orelse
                ((Op =:= 70) andalso (al_nth(2, Ins) =:= 224))) of
                true -> true;
                false -> xa_be_x64_ovf_has_mv_p(al_cdr(Xs))
            end
    end.

%% Collapse checked fixnum `add`/`sub` copy-around-overflow (`mov t,a; ...; add/sub t,b; jo L; mov dst,t`) into
%% in-place `add/sub dst,other; jo L_undo` with a cold 2-insn exact modular undo stub `(sub/add dst,other; jmp L)`.
xa_be_x64_ovf_undo(Ir, CallArityM, MvRetP) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse
        (not (al_car(al_car(Ir)) =:= 0)) orelse
        (not is_list(al_nth(1, al_car(Ir)))) orelse
        (not al_truthy(xa_be_x64_ovf_has_jo_p(Ir)))) of
        true -> Ir;
        false ->
            Rm = case (al_truthy(MvRetP) orelse al_truthy(xa_be_x64_ovf_has_mv_p(Ir))) of
                true -> 61759;
                false -> 61497
            end,
            xa_be_x64_ovf_walk(
                Ir,
                xa_be_x64_pp_lbl_tails(Ir, #{}),
                CallArityM,
                Rm,
                (".Lovf_" ++ al_nth(1, al_car(Ir)) ++ "_"),
                0,
                nil,
                nil
            )
    end.

%% Run final microarchitectural polish over a compiled x86-64 function IR (guarded or raw).
xa_be_x64_uarch_post(Ir, Fr, HasFpGetP) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> Ir;
        false ->
            Ct = ((not al_null(xa_be_x64_fr_counted_p(Fr))) andalso (not (xa_be_x64_fr_counted_p(Fr) =:= 0))),
            AlP = (xa_be_x64_fr_alloca_base(Fr) < 0),
            StTop = case al_truthy(Ct) of
                true -> al_wrap((-8 - al_wrap((8 * xa_be_x64_fr_stage_start(Fr)))));
                false -> 0
            end,
            EscLim = case al_truthy(HasFpGetP) of
                true -> 0;
                false -> case al_truthy(Ct) of
                    true -> case al_truthy(AlP) of
                        true -> xa_air_ra_max2(StTop, xa_be_x64_fr_tmp3(Fr));
                        false -> StTop
                    end;
                    false -> case al_truthy(AlP) of
                        true -> xa_be_x64_fr_tmp3(Fr);
                        false -> 0
                    end
                end
            end,
            Smin = case al_truthy(HasFpGetP) of
                true -> 0;
                false -> case (not al_truthy(xa_be_x64_up_esc_rbp_p(Ir, 0))) of
                    true -> case al_truthy(AlP) of
                        true -> xa_be_x64_fr_tmp3(Fr);
                        false -> -1000000000
                    end;
                    false -> case ((EscLim < 0) andalso (not al_truthy(xa_be_x64_up_esc_rbp_p(Ir, EscLim)))) of
                        true -> EscLim;
                        false -> 0
                    end
                end
            end,
            xa_be_x64_up_walk(Ir, Smin, nil, nil, nil)
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_vec(Xs) -> {al_vec, Xs}.

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

al_put(M, K, V) when is_map(M) -> maps:put(K, V, M);
al_put({al_vec, L}, I, V) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    {Prefix, [_ | Suffix]} = lists:split(K, L),
    {al_vec, Prefix ++ [V | Suffix]}.

al_len(nil) -> 0;
al_len({al_vec, L}) -> length(L);
al_len(M) when is_map(M) -> map_size(M);
al_len(L) when is_list(L) -> length(L);
al_len(B) when is_binary(B) -> byte_size(B).

al_nth(I, L) when is_list(L), I >= 0 ->
    case I < length(L) of
        true -> lists:nth(I + 1, L);
        false -> nil
    end;
al_nth(_, _) -> nil.

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_str(X) when is_integer(X) -> integer_to_list(X);
al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);
al_str(X) when is_atom(X) -> atom_to_list(X);
al_str(X) when is_list(X) -> X;
al_str(X) -> lists:flatten(io_lib:format("~p", [X])).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

