% [Alien pure view (erlang) | 117 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_a64_bref_var_pairs/6, xa_be_a64_bref_edge_movs/3, xa_be_a64_const_edge_args/7, xa_be_a64_edge_has_const_p/1, xa_be_a64_emit_edge_copies_movs/5, xa_be_a64_emit_edge_copies/5, xa_be_a64_emit_jump_to_bref/6, xa_be_a64_load_imm_typed_args/6, xa_be_a64_partition_ret_args/5, xa_be_a64_typed_reg_pairs/7, xa_be_a64_store_mv_extra_typed/7, xa_be_a64_emit_ret/5, xa_be_a64_store_mv_extra/8, xa_be_a64_mv_reg_pairs_typed/7, xa_be_a64_emit_mv_fwd_epilogue/2, xa_be_a64_retguard_code/1, xa_be_a64_emit_tailcall_clo/5, xa_be_a64_emit_switch_arms/9, xa_be_a64_switch_masked_p/4, xa_be_a64_switch_masked_loop/4, xa_be_a64_jtbl_prep_arms/7, xa_be_a64_emit_jtbl_data/5, xa_be_a64_emit_jtbl_tramps/5, xa_be_a64_emit_switch_jtbl/6, xa_be_a64_mk_cond_br/3, xa_be_a64_emit_cond_br_core/9, xa_be_a64_emit_cc_br/8, xa_be_a64_emit_z_br/9, xa_be_a64_emit_fcmp2_br/8, xa_be_a64_count_ops_wl/2, xa_be_a64_count_insts_uses/4, xa_be_a64_count_fn_uses_blks/4, xa_be_a64_pow2_bit_loop/2, xa_be_a64_pow2_bit/1, xa_be_a64_type_bit_width/1, xa_be_a64_bref_var_count_loop/3, xa_be_a64_bref_subst_safe_loop/3, xa_be_a64_bref_subst_safe_p/4, xa_be_a64_bref_subst_args/4, xa_be_a64_bref_subst/3, xa_be_a64_br_cond_only_in_term_p/6, xa_be_a64_match_tbz_br_ex/7, xa_be_a64_match_tbz_br/4, xa_be_a64_lower_tbz_br/9, xa_be_a64_match_tst_br_ex/7, xa_be_a64_match_tst_br/5, xa_be_a64_lower_tst_br/7, xa_be_a64_fusible_br_p_ex/7, xa_be_a64_fusible_br_p/4, xa_be_a64_cmp_zero_arg/2, xa_be_a64_match_shift_cmp_br_ex/7, xa_be_a64_lower_shift_cmp_br/7, xa_be_a64_lower_fused_br/7, xa_be_a64_emit_trap_call/3, xa_be_a64_emit_trap_call_cold/3, xa_be_a64_trap_label/1, xa_be_a64_lower_term/6, xa_be_a64_collect_handler_params/7, xa_be_a64_emit_handler_entry/3, xa_be_a64_bool_join_info/3, xa_be_a64_build_bool_joins/5, xa_be_a64_resolve_bref/3, xa_be_a64_norm_term_bjoin/2, xa_be_a64_fusible_load_ext_kind/3, xa_be_a64_fusible_load_zext_p/3, xa_be_a64_ty64_p/1, xa_be_a64_shifted_alu_op/2, xa_be_a64_match_cmp_select/6, xa_be_a64_emit_fused_cmp_select/5, xa_be_a64_match_ubfx/6, xa_be_a64_u64_shr/2, xa_be_a64_match_and_shr_ubfx/6, xa_be_a64_match_shl_rsh_bfx/7, xa_be_a64_emit_fused_bfx/3, xa_be_a64_emit_fused_ubfx/3, xa_be_a64_alu_imm_1insn_p/2, xa_be_a64_match_shift_alu/6, xa_be_a64_emit_fused_shift_alu/3, xa_be_a64_match_mul_addsub/6, xa_be_a64_emit_fused_mul_addsub/3, xa_be_a64_lower_blk_insts/7, xa_be_a64_try_rotate/6, xa_be_a64_lower_blks_loop/4, xa_be_a64_ev_mark/3, xa_be_a64_partition_cold_order_ex/5, xa_be_a64_partition_cold_order/4, xa_be_a64_reserve_blk_lbls/2, xa_be_a64_block_label/2, xa_be_a64_alloc_blk_lbls/4, xa_be_a64_chk_fx_p/1, xa_be_a64_chk_reg31_p/1, xa_be_a64_chk_gpr30_p/1, xa_be_a64_chk_cc_p/1, xa_be_a64_chk_one_inst/3, xa_be_a64_chk_v_arr_p/2, xa_be_a64_chk_v_lane_p/2, xa_be_a64_chk_neg_fp_p/1, xa_be_a64_ir_uses_neg_fp_p/1, xa_be_a64_chk_update_x16/2, xa_be_a64_chk_pow2/2, xa_be_a64_chk_rep_bm/4, xa_be_a64_chk_decode_bm/3, xa_be_a64_chk_update_x17/2, xa_be_a64_chk_guard_tail_p/5, xa_be_a64_chk_guard_at_p/2, xa_be_a64_chk_scan_loop/12, xa_be_a64_chk_local_refs/3, xa_be_a64_check_ir_full/5, xa_be_a64_check_ir_opts/4, xa_be_a64_check_ir/3]).

%% Collect `(dst-param-loc . src-arg-loc)` parallel-copy pairs for variable arguments on a CFG edge.
xa_be_a64_bref_var_pairs(Bparams, ArgOps, Vmap, LocMap, VrepM, Acc) ->
    case ((Bparams =:= nil orelse Bparams =:= []) orelse (ArgOps =:= nil orelse ArgOps =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Bparams),
            Aop = al_car(ArgOps),
            case (not (xa_air_v_op_tag(Aop) =:= var)) of
                true -> xa_be_a64_bref_var_pairs(al_cdr(Bparams), al_cdr(ArgOps), Vmap, LocMap, VrepM, Acc);
                false ->
                    Dvid = xa_air_ra_vmap_get(Vmap, xa_air_v_param_name(P)),
                    Svid = xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(Aop)),
                    case ((Dvid =:= nil orelse Dvid =:= []) orelse (Svid =:= nil orelse Svid =:= [])) of
                        true -> xa_be_a64_bref_var_pairs(al_cdr(Bparams), al_cdr(ArgOps), Vmap, LocMap, VrepM, Acc);
                        false ->
                            Dl = xa_be_a64_ra_loc(LocMap, Dvid),
                            Sl = xa_be_a64_ra_loc(LocMap, Svid),
                            case ((Dl =:= nil orelse Dl =:= []) orelse (Sl =:= nil orelse Sl =:= [])) of
                                true -> xa_be_a64_bref_var_pairs(al_cdr(Bparams), al_cdr(ArgOps), Vmap, LocMap, VrepM, Acc);
                                false ->
                                    xa_be_a64_bref_var_pairs(
                                        al_cdr(Bparams),
                                        al_cdr(ArgOps),
                                        Vmap,
                                        LocMap,
                                        VrepM,
                                        al_cons(al_cons(xa_air_ra_parcopy_tag_loc(Dvid, Dl, VrepM), xa_air_ra_parcopy_tag_loc(Svid, Sl, VrepM)), Acc)
                                    )
                            end
                    end
            end
    end.

%% Resolve variable SSA block-argument transfers on a CFG edge into cycle-free moves using `x16` as cycle temp.
xa_be_a64_bref_edge_movs(Bref, AirFn, Ctx) ->
    Bname = xa_air_v_op_arg1(Bref),
    Bargs = xa_air_v_op_arg2(Bref),
    case (Bargs =:= nil orelse Bargs =:= []) of
        true -> nil;
        false ->
            DstBid = maps:get(Bname, al_at(Ctx, 7), nil),
            Dblk = xa_air_v_blk_at(xa_air_fn_blocks(AirFn), DstBid),
            LocMap = al_at(Ctx, 2),
            Vmap = al_at(Ctx, 3),
            VrepM = xa_be_a64_fr_vrep_m(al_at(Ctx, 4)),
            Pairs = xa_be_a64_bref_var_pairs(xa_air_blk_params(Dblk), Bargs, Vmap, LocMap, VrepM, nil),
            case (Pairs =:= nil orelse Pairs =:= []) of
                true -> nil;
                false ->
                    Movs = xa_be_a64_resolve_parcopy_fast(Pairs),
                    case ((is_list(Movs) andalso Movs =/= []) andalso (al_car(Movs) =:= err)) of
                        true -> error(("A64 edge parcopy error: " ++ al_nth(1, Movs)));
                        false -> Movs
                    end
            end
    end.

%% Materialize constant block arguments into target block-parameter locations on an outgoing edge.
xa_be_a64_const_edge_args(Bparams, ArgOps, LocMap, Vmap, Fr, DataMap, St) ->
    case ((Bparams =:= nil orelse Bparams =:= []) orelse (ArgOps =:= nil orelse ArgOps =:= [])) of
        true -> St;
        false ->
            P = al_car(Bparams),
            Op = al_car(ArgOps),
            xa_be_a64_const_edge_args(
                al_cdr(Bparams),
                al_cdr(ArgOps),
                LocMap,
                Vmap,
                Fr,
                DataMap,
                case (xa_air_v_op_tag(Op) =:= var) of
                    true -> St;
                    false ->
                        DXloc = xa_be_a64_vreg_loc(xa_air_v_param_name(P), LocMap, Vmap, Fr),
                        BoxP = (al_str(xa_air_v_param_type(P)) =:= "val"),
                        xa_be_a64_move_op_to_xloc(DXloc, Op, LocMap, Vmap, Fr, BoxP, DataMap, St)
                end
            )
    end.

%% Return true if a block reference carries any non-variable (constant) edge argument.
xa_be_a64_edge_has_const_p(ArgOps) ->
    case (ArgOps =:= nil orelse ArgOps =:= []) of
        true -> nil;
        false -> case (not (xa_air_v_op_tag(al_car(ArgOps)) =:= var)) of
            true -> true;
            false -> xa_be_a64_edge_has_const_p(al_cdr(ArgOps))
        end
    end.

%% Emit pre-resolved variable parcopies followed by constant edge argument materializations.
xa_be_a64_emit_edge_copies_movs(Movs, Bref, AirFn, Ctx, St) ->
    Fr = al_at(Ctx, 4),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    DataMap = al_at(Ctx, 1),
    Bmap = al_at(Ctx, 7),
    Bname = xa_air_v_op_arg1(Bref),
    DstBid = maps:get(Bname, Bmap, nil),
    Bparams = xa_air_blk_params(xa_air_v_blk_at(xa_air_fn_blocks(AirFn), DstBid)),
    _Th1 = St,
    _Th2 = xa_be_a64_emit_parcopy_movs(Movs, Fr, _Th1),
    xa_be_a64_const_edge_args(Bparams, xa_air_v_op_arg2(Bref), LocMap, Vmap, Fr, DataMap, _Th2).

%% Resolve and emit all SSA block-argument transfers for one outgoing CFG edge.
xa_be_a64_emit_edge_copies(SrcBid, Bref, AirFn, Ctx, St) ->
    xa_be_a64_emit_edge_copies_movs(xa_be_a64_bref_edge_movs(Bref, AirFn, Ctx), Bref, AirFn, Ctx, St).

%% Emit edge copies for a block reference and branch to it unless it falls through to `next-bid`.
xa_be_a64_emit_jump_to_bref(SrcBid, Bref0, NextBid, AirFn, Ctx, St) ->
    BjoinM = al_at(Ctx, 9),
    Bref = case (BjoinM =:= nil orelse BjoinM =:= []) of
        true -> Bref0;
        false -> xa_be_a64_resolve_bref(Bref0, BjoinM, 6)
    end,
    Bmap = al_at(Ctx, 7),
    BlkLblMap = al_at(Ctx, 6),
    DstBid = maps:get(xa_air_v_op_arg1(Bref), Bmap, nil),
    DstLbl = xa_be_a64_block_label(BlkLblMap, DstBid),
    St1 = xa_be_a64_emit_edge_copies(SrcBid, Bref, AirFn, Ctx, St),
    case ((not (NextBid =:= nil orelse NextBid =:= [])) andalso (DstBid =:= NextBid)) of
        true -> St1;
        false -> xa_be_a64_emit([b, DstLbl], St1)
    end.

%% Materialize typed immediate operands (GPR with optional boxing, or f32/f64 FPR) into target registers.
xa_be_a64_load_imm_typed_args(Items, LocMap, Vmap, Fr, DataMap, St) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> St;
        false ->
            It = al_car(Items),
            Rname = al_nth(0, It),
            Op = al_nth(1, It),
            BoxP = al_nth(2, It),
            Rk = al_nth(3, It),
            Gid = xa_be_a64_gpr_id(Rname),
            case (Gid >= 0) of
                true ->
                    xa_be_a64_load_imm_typed_args(
                        al_cdr(Items),
                        LocMap,
                        Vmap,
                        Fr,
                        DataMap,
                        xa_be_a64_load_op_gpr(Op, Gid, LocMap, Vmap, Fr, BoxP, DataMap, St)
                    );
                false ->
                    Fid = xa_be_a64_fpr_id(Rname),
                    xa_be_a64_load_imm_typed_args(
                        al_cdr(Items),
                        LocMap,
                        Vmap,
                        Fr,
                        DataMap,
                        xa_be_a64_load_op_fpr_typed(Op, al_str(Rk), Fid, LocMap, Vmap, Fr, DataMap, St)
                    )
            end
    end.

%% Split `ret` operands into GPR return items and FP/SIMD return items while preserving vector types.
xa_be_a64_partition_ret_args(Args, Rets, Valtbl, Gacc, Facc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(lists:reverse(Gacc), lists:reverse(Facc));
        false ->
            Op = al_car(Args),
            Rty = case (is_list(Rets) andalso Rets =/= []) of
                true -> al_car(Rets);
                false -> xa_air_v_op_type(Op, Valtbl)
            end,
            Nrets = case (is_list(Rets) andalso Rets =/= []) of
                true -> al_cdr(Rets);
                false -> nil
            end,
            Rk = xa_air_ra_rep_kind(
                xa_air_ra_norm_rep(
                    case (Rty =:= nil orelse Rty =:= []) of
                        true -> "val";
                        false -> Rty
                    end
                )
            ),
            case ((Rk =:= fp) orelse (Rk =:= simd)) of
                true -> xa_be_a64_partition_ret_args(al_cdr(Args), Nrets, Valtbl, Gacc, al_cons(al_cons(Op, Rty), Facc));
                false -> xa_be_a64_partition_ret_args(al_cdr(Args), Nrets, Valtbl, al_cons(al_cons(Op, Rty), Gacc), Facc)
            end
    end.

%% Separate typed operands into register parcopy pairs (for vregs) and immediate load descriptors.
xa_be_a64_typed_reg_pairs(Items, Regs, RkSimdP, Vmap, LocMap, RegAcc, ImmAcc) ->
    case ((Items =:= nil orelse Items =:= []) orelse (Regs =:= nil orelse Regs =:= [])) of
        true -> al_cons(lists:reverse(RegAcc), lists:reverse(ImmAcc));
        false ->
            It = al_car(Items),
            Op = al_car(It),
            Ty = al_cdr(It),
            BoxP = (al_str(Ty) =:= "val"),
            Rk = xa_air_ra_rep_kind(
                xa_air_ra_norm_rep(
                    case (Ty =:= nil orelse Ty =:= []) of
                        true -> "val";
                        false -> Ty
                    end
                )
            ),
            ItemSimdP = case al_truthy(RkSimdP) of true -> (Rk =:= simd); false -> nil end,
            Rname = al_car(Regs),
            case (xa_air_v_op_tag(Op) =:= var) of
                true ->
                    Loc0 = xa_be_a64_ra_loc(LocMap, xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(Op))),
                    Loc = case (al_truthy(ItemSimdP) andalso al_truthy(xa_air_ra_raw_slot_p(Loc0))) of
                        true -> ['simd-slot', al_nth(1, Loc0)];
                        false -> Loc0
                    end,
                    xa_be_a64_typed_reg_pairs(
                        al_cdr(Items),
                        al_cdr(Regs),
                        RkSimdP,
                        Vmap,
                        LocMap,
                        al_cons(al_cons(Rname, Loc), RegAcc),
                        ImmAcc
                    );
                false ->
                    xa_be_a64_typed_reg_pairs(
                        al_cdr(Items),
                        al_cdr(Regs),
                        RkSimdP,
                        Vmap,
                        LocMap,
                        RegAcc,
                        al_cons([Rname, Op, BoxP, Ty], ImmAcc)
                    )
            end
    end.

%% Store multi-value GPR return values at indices 8..11 into thread-context mv-roots (`[x28 + 232..256]`).
xa_be_a64_store_mv_extra_typed(Items, Idx, LocMap, Vmap, Fr, DataMap, St) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> St;
        false -> case (Idx < 8) of
            true -> xa_be_a64_store_mv_extra_typed(al_cdr(Items), al_wrap((Idx + 1)), LocMap, Vmap, Fr, DataMap, St);
            false -> case (not al_truthy(xa_be_a64_mv_off_ok_p(Idx))) of
                true -> error(("A64 MV return overflow: mv-roots max 4 qwords (TC 232..263), got idx " ++ al_str(Idx)));
                false -> It = al_car(Items),
                Op = al_car(It),
                BoxP = (al_str(al_cdr(It)) =:= "val"),
                TcOff = al_wrap((232 + al_wrap((8 * al_wrap((Idx - 8)))))),
                xa_be_a64_store_mv_extra_typed(
                    al_cdr(Items),
                    al_wrap((Idx + 1)),
                    LocMap,
                    Vmap,
                    Fr,
                    DataMap,
                    begin
                        _Th1 = St,
                        _Th2 = xa_be_a64_load_op_gpr(Op, 16, LocMap, Vmap, Fr, BoxP, DataMap, _Th1),
                        xa_be_a64_emit_store_off(x, 16, 28, TcOff, 17, _Th2)
                    end
                )
            end
        end
    end.

%% Lower `ret`: populate `d0..d7` and `x0..x7` (setting `[x28+216]`/`[x28+224]` for MV returns
%% or sharing a single framed epilogue when multiple single-GPR 0-FP returns exist), run profiler exit + epilogue, and emit `ret`.
xa_be_a64_emit_ret(Bid, Args, AirFn, Ctx, St) ->
    Fr = al_at(Ctx, 4),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    DataMap = al_at(Ctx, 1),
    Valtbl = xa_air_fn_valtbl(AirFn),
    Part = xa_be_a64_partition_ret_args(Args, xa_air_fn_rets(AirFn), Valtbl, nil, nil),
    GprItems = al_car(Part),
    FpItems = al_cdr(Part),
    _FpChk = case al_truthy(xa_be_a64_fp_ret_count_ok_p(xa_list_len(FpItems))) of
        true -> nil;
        false -> error(("A64 ret FP overflow: max 8 FP/SIMD return regs, got " ++ al_str(xa_list_len(FpItems))))
    end,
    Tfp = ["d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"],
    FpSp = case (FpItems =:= nil orelse FpItems =:= []) of
        true -> [nil];
        false -> xa_be_a64_typed_reg_pairs(FpItems, Tfp, true, Vmap, LocMap, nil, nil)
    end,
    FpMovs = case al_null(al_car(FpSp)) of
        true -> nil;
        false -> xa_air_ra_resolve_parcopy(al_car(FpSp), "x16")
    end,
    StFp = case ((is_list(FpMovs) andalso FpMovs =/= []) andalso (al_car(FpMovs) =:= err)) of
        true -> error(("A64 ret FP parcopy error: " ++ al_nth(1, FpMovs)));
        false ->
            _Th1 = St,
            _Th2 = xa_be_a64_emit_parcopy_movs(FpMovs, Fr, _Th1),
            xa_be_a64_load_imm_typed_args(al_cdr(FpSp), LocMap, Vmap, Fr, DataMap, _Th2)
    end,
    Ng = xa_list_len(GprItems),
    NoTcP = case (al_len(Ctx) > 14) of true -> al_at(Ctx, 14); false -> nil end,
    RawMvP = xa_air_int_fn_raw_mv_p(AirFn),
    _RmvChk = case (al_truthy(RawMvP) andalso ((Ng > 8) orelse (al_wrap((Ng + xa_list_len(FpItems))) > 8))) of
        true -> error(("A64 raw-mv ret overflow: ng=" ++ al_str(Ng)));
        false -> nil
    end,
    EpiInfo = case ((not al_truthy(RawMvP)) andalso
        (FpItems =:= nil orelse FpItems =:= []) andalso
        (Ng =< 1) andalso
        (al_len(Ctx) > 12)) of
        true -> al_at(Ctx, 12);
        false -> nil
    end,
    case (Ng =:= 0) of
        true -> S0 = xa_be_a64_emit([movz, 0, 7, 0], StFp),
        case ((not (EpiInfo =:= nil orelse EpiInfo =:= [])) andalso
            (not (Bid =:= al_nth(0, EpiInfo))) andalso
            maps:is_key(Bid, al_nth(2, EpiInfo))) of
            true -> xa_be_a64_emit([b, al_nth(1, EpiInfo)], S0);
            false ->
                S1 = case ((not (EpiInfo =:= nil orelse EpiInfo =:= [])) andalso (Bid =:= al_nth(0, EpiInfo))) of
                    true -> xa_be_a64_emit([lbl, al_nth(1, EpiInfo)], S0);
                    false -> S0
                end,
                S2 = case (al_truthy(NoTcP) orelse al_truthy(RawMvP)) of
                    true -> S1;
                    false -> xa_be_a64_emit(['str-x', 31, 28, 224], S1)
                end,
                _Th1_1 = S2,
                _Th2_1 = xa_be_a64_emit_prof_exit(Fr, _Th1_1),
                _Th3 = xa_be_a64_emit_epilogue(Fr, _Th2_1),
                xa_be_a64_emit([ret], _Th3)
        end;
        false -> case (Ng =:= 1) of
            true -> It0 = al_car(GprItems),
            A0 = al_car(It0),
            Box0 = (al_str(al_cdr(It0)) =:= "val"),
            S0_1 = xa_be_a64_load_op_gpr(A0, 0, LocMap, Vmap, Fr, Box0, DataMap, StFp),
            case ((not (EpiInfo =:= nil orelse EpiInfo =:= [])) andalso
                (not (Bid =:= al_nth(0, EpiInfo))) andalso
                maps:is_key(Bid, al_nth(2, EpiInfo))) of
                true -> xa_be_a64_emit([b, al_nth(1, EpiInfo)], S0_1);
                false ->
                    S1_1 = case ((not (EpiInfo =:= nil orelse EpiInfo =:= [])) andalso (Bid =:= al_nth(0, EpiInfo))) of
                        true -> xa_be_a64_emit([lbl, al_nth(1, EpiInfo)], S0_1);
                        false -> S0_1
                    end,
                    S2_1 = case (al_truthy(NoTcP) orelse al_truthy(RawMvP)) of
                        true -> S1_1;
                        false -> xa_be_a64_emit(['str-x', 31, 28, 224], S1_1)
                    end,
                    _Th1_2 = S2_1,
                    _Th2_2 = xa_be_a64_emit_prof_exit(Fr, _Th1_2),
                    _Th3_1 = xa_be_a64_emit_epilogue(Fr, _Th2_2),
                    xa_be_a64_emit([ret], _Th3_1)
            end;
            false -> St1 = case al_truthy(RawMvP) of
                true -> StFp;
                false -> xa_be_a64_store_mv_extra_typed(GprItems, 0, LocMap, Vmap, Fr, DataMap, StFp)
            end,
            Tret = ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"],
            MvPairs = xa_be_a64_typed_reg_pairs(GprItems, Tret, nil, Vmap, LocMap, nil, nil),
            RegPairs = al_car(MvPairs),
            ImmItems = al_cdr(MvPairs),
            Movs = case (RegPairs =:= nil orelse RegPairs =:= []) of
                true -> nil;
                false -> xa_air_ra_resolve_parcopy(RegPairs, "x16")
            end,
            St2 = case ((is_list(Movs) andalso Movs =/= []) andalso (al_car(Movs) =:= err)) of
                true -> error(("A64 ret MV parcopy error: " ++ al_nth(1, Movs)));
                false -> xa_be_a64_emit_parcopy_movs(Movs, Fr, St1)
            end,
            St3 = xa_be_a64_load_imm_typed_args(ImmItems, LocMap, Vmap, Fr, DataMap, St2),
            FramelessP = xa_be_a64_fr_frameless_p(Fr),
            St4 = case (al_truthy(NoTcP) orelse al_truthy(RawMvP)) of
                true -> St3;
                false -> case al_truthy(FramelessP) of
                    true -> _Th1_3 = St3,
                    _Th2_3 = xa_be_a64_emit_imm64(16, Ng, _Th1_3),
                    _Th3_2 = xa_be_a64_emit(['str-x', 16, 28, 216], _Th2_3),
                    xa_be_a64_emit(['str-x', 29, 28, 224], _Th3_2);
                    false -> _Th1_4 = St3,
                    _Th2_4 = xa_be_a64_emit_imm64(16, Ng, _Th1_4),
                    _Th3_3 = xa_be_a64_emit(['str-x', 16, 28, 216], _Th2_4),
                    _Th4 = xa_be_a64_emit(['ldr-x', 16, 29, 0], _Th3_3),
                    xa_be_a64_emit(['str-x', 16, 28, 224], _Th4)
                end
            end,
            _Th1_5 = St4,
            _Th2_5 = xa_be_a64_emit_prof_exit(Fr, _Th1_5),
            _Th3_4 = xa_be_a64_emit_epilogue(Fr, _Th2_5),
            xa_be_a64_emit([ret], _Th3_4)
        end
    end.

%% Store extra multi-value `h.catch-ret` operands (indices 8..11) into `[x28 + 232..256]`.
xa_be_a64_store_mv_extra(Args, Idx, BoxP, LocMap, Vmap, Fr, DataMap, St) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> St;
        false -> case (Idx < 8) of
            true -> xa_be_a64_store_mv_extra(al_cdr(Args), al_wrap((Idx + 1)), BoxP, LocMap, Vmap, Fr, DataMap, St);
            false -> case (not al_truthy(xa_be_a64_mv_off_ok_p(Idx))) of
                true -> error(("A64 MV catch-ret overflow: mv-roots max 4 qwords (TC 232..263), got idx " ++ al_str(Idx)));
                false -> TcOff = al_wrap((232 + al_wrap((8 * al_wrap((Idx - 8)))))),
                xa_be_a64_store_mv_extra(
                    al_cdr(Args),
                    al_wrap((Idx + 1)),
                    BoxP,
                    LocMap,
                    Vmap,
                    Fr,
                    DataMap,
                    begin
                        _Th1 = St,
                        _Th2 = xa_be_a64_load_op_gpr(al_car(Args), 16, LocMap, Vmap, Fr, BoxP, DataMap, _Th1),
                        xa_be_a64_emit_store_off(x, 16, 28, TcOff, 17, _Th2)
                    end
                )
            end
        end
    end.

%% Split operands for MV `h.catch-ret` or `l.sys` into fixed-register parcopy pairs and immediate items.
xa_be_a64_mv_reg_pairs_typed(Args, Regs, BoxP, LocMap, Vmap, RegAcc, ImmAcc) ->
    case ((Args =:= nil orelse Args =:= []) orelse (Regs =:= nil orelse Regs =:= [])) of
        true -> al_cons(lists:reverse(RegAcc), lists:reverse(ImmAcc));
        false ->
            Op = al_car(Args),
            Rname = al_car(Regs),
            case (xa_air_v_op_tag(Op) =:= var) of
                true ->
                    Loc = xa_be_a64_ra_loc(LocMap, xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(Op))),
                    xa_be_a64_mv_reg_pairs_typed(
                        al_cdr(Args),
                        al_cdr(Regs),
                        BoxP,
                        LocMap,
                        Vmap,
                        al_cons(al_cons(Rname, Loc), RegAcc),
                        ImmAcc
                    );
                false ->
                    xa_be_a64_mv_reg_pairs_typed(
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

%% Forward an active multi-value return across a frame-retaining tailcall by updating `[x28+224]`
%% from `x29` to caller's saved `fp` (`[x29]`) before running epilogue and `ret`.
xa_be_a64_emit_mv_fwd_epilogue(Fr, St) ->
    LskipR = xa_be_a64_new_lbl(".Lmvfw_", St),
    Lskip = al_car(LskipR),
    _Th1 = al_cdr(LskipR),
    _Th2 = xa_be_a64_emit(['ldr-x', 16, 28, 224], _Th1),
    _Th3 = xa_be_a64_emit(['cmp-r', 16, 29], _Th2),
    _Th4 = xa_be_a64_emit([bcond, "ne", Lskip], _Th3),
    _Th5 = xa_be_a64_emit(['ldr-x', 16, 29, 0], _Th4),
    _Th6 = xa_be_a64_emit(['str-x', 16, 28, 224], _Th5),
    _Th7 = xa_be_a64_emit([lbl, Lskip], _Th6),
    _Th8 = xa_be_a64_emit_prof_exit(Fr, _Th7),
    _Th9 = xa_be_a64_emit_epilogue(Fr, _Th8),
    xa_be_a64_emit([ret], _Th9).

%% Map an AIR tailcall `(attr ret-guard <kind>)` attribute to its AArch64 `rt_tail_guard` descriptor code (0..21), or nil.
xa_be_a64_retguard_code(Attrs) ->
    A = xa_air_v_get_attr(Attrs, "ret-guard"),
    case (A =:= nil orelse A =:= []) of
        true -> nil;
        false ->
            K = al_cdr(A),
            case (K =:= "any") of
                true -> 0;
                false -> case (K =:= "fix") of
                    true -> 1;
                    false -> case (K =:= "f64") of
                        true -> 2;
                        false -> case ((K =:= "string") orelse (K =:= "str")) of
                            true -> 3;
                            false -> case ((K =:= "symbol") orelse (K =:= "sym")) of
                                true -> 4;
                                false -> case (K =:= "pair") of
                                    true -> 5;
                                    false -> case (K =:= "list") of
                                        true -> 6;
                                        false -> case (K =:= "vec") of
                                            true -> 7;
                                            false -> case (K =:= "map") of
                                                true -> 8;
                                                false -> case ((K =:= "closure") orelse (K =:= "clo") orelse (K =:= "fn")) of
                                                    true -> 9;
                                                    false -> case (K =:= "slice") of
                                                        true -> 10;
                                                        false -> case (K =:= "pid") of
                                                            true -> 11;
                                                            false -> case (K =:= "i64-vec") of
                                                                true -> 12;
                                                                false -> case (K =:= "f64-vec") of
                                                                    true -> 13;
                                                                    false -> case (K =:= "f32-vec") of
                                                                        true -> 14;
                                                                        false -> case (K =:= "i32-vec") of
                                                                            true -> 15;
                                                                            false -> case (K =:= "u8-vec") of
                                                                                true -> 16;
                                                                                false -> case (K =:= "number") of
                                                                                    true -> 17;
                                                                                    false -> case (K =:= "bigint") of
                                                                                        true -> 18;
                                                                                        false -> case (K =:= "future") of
                                                                                            true -> 19;
                                                                                            false -> case (K =:= "raw-f64-struct") of
                                                                                                true -> 20;
                                                                                                false -> case (K =:= "raw-i64-struct") of
                                                                                                    true -> 21;
                                                                                                    false -> case (K =:= "ext-bytes") of
                                                                                                        true -> 22;
                                                                                                        false -> case (K =:= "mut-bytes") of
                                                                                                            true -> 23;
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

%% Lower `tailcall.clo`: inline tag-4/arity check + true tail `br x16` (or `rt_tail_guard`) for matching closures,
%% falling back to GC-staged `rt_call_clo` + MV-forwarding or ret-guard epilogue for variadic or mismatched calls.
xa_be_a64_emit_tailcall_clo(Args, Attrs, AirFn, Ctx, St) ->
    OpClo = al_car(Args),
    Cargs = al_cdr(Args),
    Argc = xa_list_len(Cargs),
    Fr = al_at(Ctx, 4),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    DataMap = al_at(Ctx, 1),
    Valtbl = xa_air_fn_valtbl(AirFn),
    Tg = xa_be_a64_retguard_code(Attrs),
    LslowR = xa_be_a64_new_lbl(".Ltcslw_", St),
    Lslow = al_car(LslowR),
    St1a = begin
        _Th1 = al_cdr(LslowR),
        _Th2 = xa_be_a64_load_op_gpr(OpClo, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1),
        _Th3 = xa_be_a64_emit(['and-bm', 17, 16, 0, 2], _Th2),
        _Th4 = xa_be_a64_emit(['cmp-i', 17, 4], _Th3),
        _Th5 = xa_be_a64_emit([bcond, "ne", Lslow], _Th4),
        xa_be_a64_emit(['ldur-x', 17, 16, 12], _Th5)
    end,
    St1 = case (Argc =:= 0) of
        true -> xa_be_a64_emit([cbnz, 17, Lslow], St1a);
        false -> case (Argc =< 4095) of
            true -> _Th1_1 = St1a,
            _Th2_1 = xa_be_a64_emit(['cmp-i', 17, Argc], _Th1_1),
            xa_be_a64_emit([bcond, "ne", Lslow], _Th2_1);
            false -> _Th1_2 = St1a,
            _Th2_2 = xa_be_a64_emit_imm64(16, Argc, _Th1_2),
            _Th3_1 = xa_be_a64_emit(['cmp-r', 17, 16], _Th2_2),
            xa_be_a64_emit([bcond, "ne", Lslow], _Th3_1)
        end
    end,
    CloPair = case (xa_air_v_op_tag(OpClo) =:= var) of
        true -> [al_cons("x9", xa_be_a64_ra_loc(LocMap, xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(OpClo))))];
        false -> nil
    end,
    St2 = xa_be_a64_emit_fixed_args_setup(Cargs, CloPair, Valtbl, LocMap, Vmap, Fr, DataMap, St1),
    St3 = case (xa_air_v_op_tag(OpClo) =:= var) of
        true -> St2;
        false -> xa_be_a64_load_op_gpr(OpClo, 9, LocMap, Vmap, Fr, nil, DataMap, St2)
    end,
    St4a = begin
        _Th1_3 = St3,
        _Th2_3 = xa_be_a64_emit_prof_exit(Fr, _Th1_3),
        xa_be_a64_emit_epilogue(Fr, _Th2_3)
    end,
    St4 = case (Tg =:= nil orelse Tg =:= []) of
        true ->
            _Th1_4 = St4a,
            _Th2_4 = xa_be_a64_emit(['ldur-x', 16, 9, 4], _Th1_4),
            xa_be_a64_emit([br, 16], _Th2_4);
        false ->
            _Th1_5 = St4a,
            _Th2_5 = xa_be_a64_emit(['ldur-x', 10, 9, 4], _Th1_5),
            _Th3_2 = xa_be_a64_emit([movz, 11, Tg, 0], _Th2_5),
            xa_be_a64_emit([b, "rt_tail_guard"], _Th3_2)
    end,
    St5 = begin
        _Th1_6 = St4,
        _Th2_6 = xa_be_a64_emit([lbl, Lslow], _Th1_6),
        _Th3_3 = xa_be_a64_stage_argv_loop(Cargs, 0, Argc, Fr, LocMap, Vmap, DataMap, _Th2_6),
        _Th4_1 = xa_be_a64_load_op_gpr(OpClo, 0, LocMap, Vmap, Fr, nil, DataMap, _Th3_3),
        _Th5_1 = xa_be_a64_emit_imm64(1, Argc, _Th4_1),
        _Th6 = xa_be_a64_emit_argv_ptr(2, Argc, Fr, _Th5_1),
        _Th7 = xa_be_a64_emit(['str-x', 31, 28, 224], _Th6),
        _Th8 = xa_be_a64_emit([bl, "rt_call_clo"], _Th7),
        xa_be_a64_scrub_stage_slots(Argc, Fr, _Th8)
    end,
    case (Tg =:= nil orelse Tg =:= []) of
        true -> xa_be_a64_emit_mv_fwd_epilogue(Fr, St5);
        false ->
            _Th1_7 = St5,
            _Th2_7 = xa_be_a64_emit([movz, 11, Tg, 0], _Th1_7),
            _Th3_4 = xa_be_a64_emit([bl, "rt_tail_guard_chk"], _Th2_7),
            _Th4_2 = xa_be_a64_emit_prof_exit(Fr, _Th3_4),
            _Th5_2 = xa_be_a64_emit_epilogue(Fr, _Th4_2),
            xa_be_a64_emit([ret], _Th5_2)
    end.

%% Lower a sparse `switch` terminator as a linear chain of `cmp` + `b.eq` arm checks.
xa_be_a64_emit_switch_arms(SrcBid, OpScrut, ScrutValP, Arms, DefBref, NextBid, AirFn, Ctx, St) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> xa_be_a64_emit_jump_to_bref(SrcBid, DefBref, NextBid, AirFn, Ctx, St);
        false ->
            Arm = al_car(Arms),
            Key = xa_air_v_op_arg1(Arm),
            Bref = xa_air_v_op_arg2(Arm),
            Bname = xa_air_v_op_arg1(Bref),
            DstBid = maps:get(Bname, al_at(Ctx, 7), nil),
            DstLbl = xa_be_a64_block_label(al_at(Ctx, 6), DstBid),
            Fr = al_at(Ctx, 4),
            LocMap = al_at(Ctx, 2),
            Vmap = al_at(Ctx, 3),
            DataMap = al_at(Ctx, 1),
            KeyOp = case is_list(Key) of
                true -> ['imm-sym', Key];
                false -> ['imm-i', Key]
            end,
            Sg = case (xa_air_v_op_tag(OpScrut) =:= var) of
                true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpScrut), LocMap, Vmap, Fr));
                false -> -1
            end,
            Movs = xa_be_a64_bref_edge_movs(Bref, AirFn, Ctx),
            HasEc = case xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(Bref)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (is_list(Movs) andalso Movs =/= [])
            end,
            StCmp = case ((Sg >= 0) andalso
                is_number(Key) andalso
                al_truthy(begin
                    Kval = case al_truthy(ScrutValP) of
                        true ->
                            case al_truthy(xa_be_a64_fixnum_fits(Key)) of
                                true -> (Key * 8);
                                false -> nil
                            end;
                        false -> Key
                    end,
                    ((not (Kval =:= nil orelse Kval =:= [])) andalso (Kval >= 0) andalso (Kval =< 4095))
                end)) of
                true -> xa_be_a64_emit(
                    [
                        'cmp-i',
                        Sg,
                        case al_truthy(ScrutValP) of
                            true -> (Key * 8);
                            false -> Key
                        end
                    ],
                    St
                );
                false -> case (Sg >= 0) of
                    true -> _Th1 = St,
                    _Th2 = xa_be_a64_load_const_reg(KeyOp, 16, ScrutValP, DataMap, _Th1),
                    xa_be_a64_emit(['cmp-r', Sg, 16], _Th2);
                    false -> _Th1_1 = St,
                    _Th2_1 = xa_be_a64_load_op_gpr(OpScrut, 17, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                    _Th3 = xa_be_a64_load_const_reg(KeyOp, 16, ScrutValP, DataMap, _Th2_1),
                    xa_be_a64_emit(['cmp-r', 17, 16], _Th3)
                end
            end,
            case (not al_truthy(HasEc)) of
                true ->
                    xa_be_a64_emit_switch_arms(
                        SrcBid,
                        OpScrut,
                        ScrutValP,
                        al_cdr(Arms),
                        DefBref,
                        NextBid,
                        AirFn,
                        Ctx,
                        xa_be_a64_emit([bcond, "eq", DstLbl], StCmp)
                    );
                false ->
                    LnxtR = xa_be_a64_new_lbl(".Lswn_", StCmp),
                    Lnxt = al_car(LnxtR),
                    St2 = begin
                        _Th1_2 = al_cdr(LnxtR),
                        _Th2_2 = xa_be_a64_emit([bcond, "ne", Lnxt], _Th1_2),
                        _Th3_1 = xa_be_a64_emit_edge_copies_movs(Movs, Bref, AirFn, Ctx, _Th2_2),
                        _Th4 = xa_be_a64_emit([b, DstLbl], _Th3_1),
                        xa_be_a64_emit([lbl, Lnxt], _Th4)
                    end,
                    xa_be_a64_emit_switch_arms(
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

%% True when switch scrutinee `nm` is defined in block `bid` by `l.and` with a constant sign-safe mask in [0, span),
%% so the jump-table index is always in range and its bounds check is redundant.
xa_be_a64_switch_masked_p(AirFn, Bid, Nm, Span) ->
    Insts = xa_air_blk_insts(xa_air_v_blk_at(xa_air_fn_blocks(AirFn), Bid)),
    xa_be_a64_switch_masked_loop(Insts, al_wrap((xa_air_v_ninsts(Insts) - 1)), Nm, Span).

%% Scans a block backwards for the definition of `nm` (see xa-be-a64-switch-masked-p). Narrow results stay
%% sign-extended in their 64-bit register, so i8 masks must clear bit 7 (< 128); other integer types need < span.
xa_be_a64_switch_masked_loop(Insts, I, Nm, Span) ->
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
                false -> xa_be_a64_switch_masked_loop(Insts, al_wrap((I - 1)), Nm, Span)
            end
    end.

%% Assign direct block labels (when edge-copy-free) or trampoline labels for each distinct jump-table switch key.
xa_be_a64_jtbl_prep_arms(SrcBid, Arms, Kmap, Tramps, AirFn, Ctx, St) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> [Kmap, lists:reverse(Tramps), St];
        false ->
            Arm = al_car(Arms),
            Key = xa_air_v_op_arg1(Arm),
            Bref0 = xa_air_v_op_arg2(Arm),
            BjoinM = al_at(Ctx, 9),
            Bref = case (BjoinM =:= nil orelse BjoinM =:= []) of
                true -> Bref0;
                false -> xa_be_a64_resolve_bref(Bref0, BjoinM, 6)
            end,
            case maps:is_key(Key, Kmap) of
                true -> xa_be_a64_jtbl_prep_arms(SrcBid, al_cdr(Arms), Kmap, Tramps, AirFn, Ctx, St);
                false ->
                    Bname = xa_air_v_op_arg1(Bref),
                    DstBid = maps:get(Bname, al_at(Ctx, 7), nil),
                    DstLbl = xa_be_a64_block_label(al_at(Ctx, 6), DstBid),
                    Movs = xa_be_a64_bref_edge_movs(Bref, AirFn, Ctx),
                    HasEc = case xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(Bref)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (is_list(Movs) andalso Movs =/= [])
                    end,
                    DirectLbl = case ((not al_truthy(HasEc)) andalso (al_len(Ctx) > 11) andalso (not al_null(al_at(Ctx, 11)))) of
                        true -> maps:get(DstBid, al_at(Ctx, 11), nil);
                        false -> nil
                    end,
                    case (not (DirectLbl =:= nil orelse DirectLbl =:= [])) of
                        true -> xa_be_a64_jtbl_prep_arms(SrcBid, al_cdr(Arms), al_put(Kmap, Key, DirectLbl), Tramps, AirFn, Ctx, St);
                        false ->
                            Lp = xa_be_a64_new_data_lbl("xjta_", St),
                            Tlbl = al_car(Lp),
                            xa_be_a64_jtbl_prep_arms(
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

%% Emit contiguous 8-byte label address entries in `.data` for a dense switch jump table.
xa_be_a64_emit_jtbl_data(Cur, Lim, Kmap, DefTarget, Cm) ->
    case (Cur >= Lim) of
        true -> Cm;
        false ->
            Hit = maps:get(Cur, Kmap, nil),
            xa_be_a64_emit_jtbl_data(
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

%% Emit per-arm jump-table landing pads that run SSA edge copies before branching to the target block.
xa_be_a64_emit_jtbl_tramps(SrcBid, Tramps, AirFn, Ctx, St) ->
    case (Tramps =:= nil orelse Tramps =:= []) of
        true -> St;
        false ->
            Tr = al_car(Tramps),
            Tlbl = al_nth(0, Tr),
            Bref = al_nth(1, Tr),
            DstLbl = al_nth(2, Tr),
            St1 = begin
                _Th1 = St,
                _Th2 = xa_be_a64_emit([lbl, Tlbl], _Th1),
                _Th3 = xa_be_a64_emit_edge_copies(SrcBid, Bref, AirFn, Ctx, _Th2),
                xa_be_a64_emit([b, DstLbl], _Th3)
            end,
            xa_be_a64_emit_jtbl_tramps(SrcBid, al_cdr(Tramps), AirFn, Ctx, St1)
    end.

%% Lower a dense integer `switch` into an O(1) jump table (`adr-lbl`, `ldr-rx [x16, idx, lsl #3]`, `br x16`)
%% using direct register indexing, masked bounds elision, and zero-trampoline direct block labels where possible.
xa_be_a64_emit_switch_jtbl(SrcBid, Info, NextBid, AirFn, Ctx, St) ->
    OpScrut = al_nth(0, Info),
    ScrutValP = al_nth(1, Info),
    Mn = al_nth(2, Info),
    Span = al_nth(3, Info),
    Arms = al_nth(4, Info),
    BjoinM = al_at(Ctx, 9),
    DefBref = case (BjoinM =:= nil orelse BjoinM =:= []) of
        true -> al_nth(5, Info);
        false -> xa_be_a64_resolve_bref(al_nth(5, Info), BjoinM, 6)
    end,
    Fr = al_at(Ctx, 4),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    DataMap = al_at(Ctx, 1),
    DefBid = maps:get(xa_air_v_op_arg1(DefBref), al_at(Ctx, 7), nil),
    DefLocalLbl = xa_be_a64_block_label(al_at(Ctx, 6), DefBid),
    DefMovs = xa_be_a64_bref_edge_movs(DefBref, AirFn, Ctx),
    DefHasEc = case xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(DefBref)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (is_list(DefMovs) andalso DefMovs =/= [])
    end,
    DirectDefLbl = case ((not al_truthy(DefHasEc)) andalso (al_len(Ctx) > 11) andalso (not al_null(al_at(Ctx, 11)))) of
        true -> maps:get(DefBid, al_at(Ctx, 11), nil);
        false -> nil
    end,
    DtR = case (not (DirectDefLbl =:= nil orelse DirectDefLbl =:= [])) of
        true -> al_cons(DirectDefLbl, St);
        false -> xa_be_a64_new_data_lbl("xjtd_", St)
    end,
    DefTarget = al_car(DtR),
    DefBrLbl = case (not (DirectDefLbl =:= nil orelse DirectDefLbl =:= [])) of
        true -> DefLocalLbl;
        false -> DefTarget
    end,
    Pr = xa_be_a64_jtbl_prep_arms(SrcBid, Arms, #{}, nil, AirFn, Ctx, al_cdr(DtR)),
    Kmap = al_nth(0, Pr),
    Tramps = al_nth(1, Pr),
    St1 = al_nth(2, Pr),
    Jlp = xa_be_a64_new_data_lbl("xjtbl_", St1),
    JtblLbl = al_car(Jlp),
    St2 = al_cdr(Jlp),
    Cm1 = begin
        _Th1 = al_nth(2, St2),
        _Th2 = xa_cmod_emit_data([50], _Th1),
        _Th3 = xa_cmod_emit_data([0, JtblLbl], _Th2),
        xa_be_a64_emit_jtbl_data(Mn, (Mn + Span), Kmap, DefTarget, _Th3)
    end,
    St3 = [al_nth(0, St2), al_nth(1, St2), Cm1],
    Sg = case (xa_air_v_op_tag(OpScrut) =:= var) of
        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpScrut), LocMap, Vmap, Fr));
        false -> -1
    end,
    St4 = case ((Mn =:= 0) andalso
        (not al_truthy(ScrutValP)) andalso
        (Sg >= 0) andalso
        (Sg < 31) andalso
        (not (Sg =:= 16)) andalso
        (not (Sg =:= 17))) of
        true ->
            SChk = case al_truthy(xa_be_a64_switch_masked_p(AirFn, SrcBid, xa_air_v_op_arg1(OpScrut), Span)) of
                true -> St3;
                false ->
                    _Th1_1 = St3,
                    _Th2_1 = xa_be_a64_emit(['cmp-i', Sg, Span], _Th1_1),
                    xa_be_a64_emit([bcond, "cs", DefBrLbl], _Th2_1)
            end,
            _Th1_2 = SChk,
            _Th2_2 = xa_be_a64_emit(['adr-lbl', 16, JtblLbl], _Th1_2),
            _Th3_1 = xa_be_a64_emit(['ldr-rx', 16, 16, Sg, 1], _Th2_2),
            xa_be_a64_emit([br, 16], _Th3_1);
        false ->
            SLd = xa_be_a64_load_op_gpr(OpScrut, 17, LocMap, Vmap, Fr, nil, DataMap, St3),
            SUn = case al_truthy(ScrutValP) of
                true ->
                    _Th1_3 = SLd,
                    _Th2_3 = xa_be_a64_emit(['tst-bm', 17, 0, 2], _Th1_3),
                    _Th3_2 = xa_be_a64_emit([bcond, "ne", DefBrLbl], _Th2_3),
                    xa_be_a64_emit([sbfm, 17, 17, 3, 63], _Th3_2);
                false -> SLd
            end,
            SRb = case (Mn =:= 0) of
                true -> SUn;
                false -> xa_be_a64_emit_add_off(17, 17, (0 - Mn), 16, SUn)
            end,
            _Th1_4 = SRb,
            _Th2_4 = xa_be_a64_emit(['cmp-i', 17, Span], _Th1_4),
            _Th3_3 = xa_be_a64_emit([bcond, "cs", DefBrLbl], _Th2_4),
            _Th4 = xa_be_a64_emit(['adr-lbl', 16, JtblLbl], _Th3_3),
            _Th5 = xa_be_a64_emit(['ldr-rx', 16, 16, 17, 1], _Th4),
            xa_be_a64_emit([br, 16], _Th5)
    end,
    St5 = xa_be_a64_emit_jtbl_tramps(SrcBid, Tramps, AirFn, Ctx, St4),
    case (not (DirectDefLbl =:= nil orelse DirectDefLbl =:= [])) of
        true -> St5;
        false ->
            _Th1_5 = St5,
            _Th2_5 = xa_be_a64_emit([lbl, DefTarget], _Th1_5),
            xa_be_a64_emit_jump_to_bref(SrcBid, DefBref, NextBid, AirFn, Ctx, _Th2_5)
    end.

%% Construct a `bcond`, `cbz`/`cbnz`, or `tbz`/`tbnz` branch instruction depending on `zreg`.
xa_be_a64_mk_cond_br(Cc, Zreg, Lbl) ->
    case (Zreg =:= nil orelse Zreg =:= []) of
        true -> [bcond, Cc, Lbl];
        false -> case (is_list(Zreg) andalso Zreg =/= []) of
            true -> [
                case (Cc =:= "eq") of
                    true -> tbz;
                    false -> tbnz
                end,
                al_car(Zreg),
                al_cdr(Zreg),
                Lbl
            ];
            false -> [
                case (Cc =:= "eq") of
                    true -> cbz;
                    false -> cbnz
                end,
                Zreg,
                Lbl
            ]
        end
    end.

%% Emit a conditional branch (`bcond`/`cbz`/`tbz`) with fallthrough optimization and minimal edge-copy blocks.
xa_be_a64_emit_cond_br_core(Cc, Zreg, Bid, Tbref0, Fbref0, NextBid, AirFn, Ctx, St) ->
    BlkLblMap = al_at(Ctx, 6),
    Bmap = al_at(Ctx, 7),
    BjoinM = al_at(Ctx, 9),
    Tbref = case (BjoinM =:= nil orelse BjoinM =:= []) of
        true -> Tbref0;
        false -> xa_be_a64_resolve_bref(Tbref0, BjoinM, 6)
    end,
    Fbref = case (BjoinM =:= nil orelse BjoinM =:= []) of
        true -> Fbref0;
        false -> xa_be_a64_resolve_bref(Fbref0, BjoinM, 6)
    end,
    Tbid = maps:get(xa_air_v_op_arg1(Tbref), Bmap, nil),
    Fbid = maps:get(xa_air_v_op_arg1(Fbref), Bmap, nil),
    Tlbl = xa_be_a64_block_label(BlkLblMap, Tbid),
    Flbl = xa_be_a64_block_label(BlkLblMap, Fbid),
    Tmovs = xa_be_a64_bref_edge_movs(Tbref, AirFn, Ctx),
    Fmovs = xa_be_a64_bref_edge_movs(Fbref, AirFn, Ctx),
    TecP = case xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(Tbref)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (is_list(Tmovs) andalso Tmovs =/= [])
    end,
    FecP = case xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(Fbref)) of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            (is_list(Fmovs) andalso Fmovs =/= [])
    end,
    InvCc = xa_be_a64_invert_cc(Cc),
    case ((not al_truthy(TecP)) andalso (not al_truthy(FecP))) of
        true -> case ((not (NextBid =:= nil orelse NextBid =:= [])) andalso (Fbid =:= NextBid)) of
            true -> xa_be_a64_emit(xa_be_a64_mk_cond_br(Cc, Zreg, Tlbl), St);
            false -> case ((not (NextBid =:= nil orelse NextBid =:= [])) andalso (Tbid =:= NextBid)) of
                true -> xa_be_a64_emit(xa_be_a64_mk_cond_br(InvCc, Zreg, Flbl), St);
                false -> _Th1 = St,
                _Th2 = xa_be_a64_emit(xa_be_a64_mk_cond_br(Cc, Zreg, Tlbl), _Th1),
                xa_be_a64_emit([b, Flbl], _Th2)
            end
        end;
        false -> case (al_truthy(TecP) andalso (not al_truthy(FecP))) of
            true -> St1 = begin
                _Th1_1 = St,
                _Th2_1 = xa_be_a64_emit(xa_be_a64_mk_cond_br(InvCc, Zreg, Flbl), _Th1_1),
                xa_be_a64_emit_edge_copies_movs(Tmovs, Tbref, AirFn, Ctx, _Th2_1)
            end,
            case ((not (NextBid =:= nil orelse NextBid =:= [])) andalso (Tbid =:= NextBid)) of
                true -> St1;
                false -> xa_be_a64_emit([b, Tlbl], St1)
            end;
            false -> case ((not al_truthy(TecP)) andalso al_truthy(FecP)) of
                true -> St1_1 = begin
                    _Th1_2 = St,
                    _Th2_2 = xa_be_a64_emit(xa_be_a64_mk_cond_br(Cc, Zreg, Tlbl), _Th1_2),
                    xa_be_a64_emit_edge_copies_movs(Fmovs, Fbref, AirFn, Ctx, _Th2_2)
                end,
                case ((not (NextBid =:= nil orelse NextBid =:= [])) andalso (Fbid =:= NextBid)) of
                    true -> St1_1;
                    false -> xa_be_a64_emit([b, Flbl], St1_1)
                end;
                false -> LfR = xa_be_a64_new_lbl(".Lbrf_", St),
                Lf = al_car(LfR),
                St1_2 = begin
                    _Th1_3 = al_cdr(LfR),
                    _Th2_3 = xa_be_a64_emit(xa_be_a64_mk_cond_br(InvCc, Zreg, Lf), _Th1_3),
                    _Th3 = xa_be_a64_emit_edge_copies_movs(Tmovs, Tbref, AirFn, Ctx, _Th2_3),
                    _Th4 = xa_be_a64_emit([b, Tlbl], _Th3),
                    _Th5 = xa_be_a64_emit([lbl, Lf], _Th4),
                    xa_be_a64_emit_edge_copies_movs(Fmovs, Fbref, AirFn, Ctx, _Th5)
                end,
                case ((not (NextBid =:= nil orelse NextBid =:= [])) andalso (Fbid =:= NextBid)) of
                    true -> St1_2;
                    false -> xa_be_a64_emit([b, Flbl], St1_2)
                end
            end
        end
    end.

%% Emit a flag-based conditional branch (`bcond`) with edge copies and fallthrough handling.
xa_be_a64_emit_cc_br(Cc, Bid, Tbref, Fbref, NextBid, AirFn, Ctx, St) ->
    xa_be_a64_emit_cond_br_core(Cc, nil, Bid, Tbref, Fbref, NextBid, AirFn, Ctx, St).

%% Emit a zero-test (`cbz`/`cbnz`) or bit-test (`tbz`/`tbnz`) conditional branch with edge copies.
xa_be_a64_emit_z_br(Cc, Zreg, Bid, Tbref, Fbref, NextBid, AirFn, Ctx, St) ->
    xa_be_a64_emit_cond_br_core(Cc, Zreg, Bid, Tbref, Fbref, NextBid, AirFn, Ctx, St).

%% Emit the 2-branch NZCV sequence required for compound AArch64 float predicates (`ueq`, `one`) after `fcmp-d`.
xa_be_a64_emit_fcmp2_br(Pred, Bid, Tbref0, Fbref0, NextBid, AirFn, Ctx, St) ->
    BlkLblMap = al_at(Ctx, 6),
    Bmap = al_at(Ctx, 7),
    BjoinM = al_at(Ctx, 9),
    Tbref = case (BjoinM =:= nil orelse BjoinM =:= []) of
        true -> Tbref0;
        false -> xa_be_a64_resolve_bref(Tbref0, BjoinM, 6)
    end,
    Fbref = case (BjoinM =:= nil orelse BjoinM =:= []) of
        true -> Fbref0;
        false -> xa_be_a64_resolve_bref(Fbref0, BjoinM, 6)
    end,
    Tbid = maps:get(xa_air_v_op_arg1(Tbref), Bmap, nil),
    Fbid = maps:get(xa_air_v_op_arg1(Fbref), Bmap, nil),
    Tlbl = xa_be_a64_block_label(BlkLblMap, Tbid),
    Flbl = xa_be_a64_block_label(BlkLblMap, Fbid),
    Tmovs = xa_be_a64_bref_edge_movs(Tbref, AirFn, Ctx),
    Fmovs = xa_be_a64_bref_edge_movs(Fbref, AirFn, Ctx),
    TecP = case xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(Tbref)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (is_list(Tmovs) andalso Tmovs =/= [])
    end,
    FecP = case xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(Fbref)) of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            (is_list(Fmovs) andalso Fmovs =/= [])
    end,
    TrR = case al_truthy(TecP) of
        true -> xa_be_a64_new_lbl(".Lft_", St);
        false -> al_cons(Tlbl, St)
    end,
    TEdge = al_car(TrR),
    FrR = case al_truthy(FecP) of
        true -> xa_be_a64_new_lbl(".Lff_", al_cdr(TrR));
        false -> al_cons(Flbl, al_cdr(TrR))
    end,
    FEdge = al_car(FrR),
    S0 = al_cdr(FrR),
    S1 = case (Pred =:= "ueq") of
        true ->
            _Th1 = S0,
            _Th2 = xa_be_a64_emit([bcond, "eq", TEdge], _Th1),
            _Th3 = xa_be_a64_emit([bcond, "vs", TEdge], _Th2),
            xa_be_a64_emit([b, FEdge], _Th3);
        false ->
            _Th1_1 = S0,
            _Th2_1 = xa_be_a64_emit([bcond, "mi", TEdge], _Th1_1),
            _Th3_1 = xa_be_a64_emit([bcond, "gt", TEdge], _Th2_1),
            xa_be_a64_emit([b, FEdge], _Th3_1)
    end,
    S2 = case al_truthy(TecP) of
        true ->
            St1 = begin
                _Th1_2 = S1,
                _Th2_2 = xa_be_a64_emit([lbl, TEdge], _Th1_2),
                xa_be_a64_emit_edge_copies_movs(Tmovs, Tbref, AirFn, Ctx, _Th2_2)
            end,
            case ((not (NextBid =:= nil orelse NextBid =:= [])) andalso
                (Tbid =:= NextBid) andalso
                (not al_truthy(FecP))) of
                true -> St1;
                false -> xa_be_a64_emit([b, Tlbl], St1)
            end;
        false -> S1
    end,
    case al_truthy(FecP) of
        true ->
            St2 = begin
                _Th1_3 = S2,
                _Th2_3 = xa_be_a64_emit([lbl, FEdge], _Th1_3),
                xa_be_a64_emit_edge_copies_movs(Fmovs, Fbref, AirFn, Ctx, _Th2_3)
            end,
            case ((not (NextBid =:= nil orelse NextBid =:= [])) andalso (Fbid =:= NextBid)) of
                true -> St2;
                false -> xa_be_a64_emit([b, Flbl], St2)
            end;
        false -> S2
    end.

%% Count vreg uses inside a `blk-ref` or `sw-arm` argument list without worklist consing.
% local
xa_be_a64_count_bargs(Ops, M) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> M;
        false ->
            Op = al_car(Ops),
            case (xa_air_v_op_tag(Op) =:= var) of
                true ->
                    Vn = xa_air_v_op_arg1(Op),
                    Cnt = maps:get(Vn, M, nil),
                    xa_be_a64_count_bargs(
                        al_cdr(Ops),
                        al_put(M, Vn, case (Cnt =:= nil orelse Cnt =:= []) of
                            true -> 1;
                            false -> al_wrap((Cnt + 1))
                        end)
                    );
                false -> xa_be_a64_count_bargs(al_cdr(Ops), M)
            end
    end.

%% Direct traversal counting vreg uses across operands, block refs, and switch arms.
xa_be_a64_count_ops_wl(Wl, M) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> M;
        false ->
            Op = al_car(Wl),
            Rest = al_cdr(Wl),
            Tag = xa_air_v_op_tag(Op),
            case (Tag =:= var) of
                true -> Vn = xa_air_v_op_arg1(Op),
                Cnt = maps:get(Vn, M, nil),
                xa_be_a64_count_ops_wl(
                    Rest,
                    al_put(M, Vn, case (Cnt =:= nil orelse Cnt =:= []) of
                        true -> 1;
                        false -> al_wrap((Cnt + 1))
                    end)
                );
                false -> case (Tag =:= 'blk-ref') of
                    true -> xa_be_a64_count_ops_wl(Rest, xa_be_a64_count_bargs(xa_air_v_op_arg2(Op), M));
                    false -> case (Tag =:= 'sw-arm') of
                        true -> xa_be_a64_count_ops_wl(Rest, xa_be_a64_count_bargs(xa_air_v_op_arg2(xa_air_v_op_arg2(Op)), M));
                        false -> xa_be_a64_count_ops_wl(Rest, M)
                    end
                end
            end
    end.

%% Accumulate vreg use counts across all instructions in a block.
xa_be_a64_count_insts_uses(Insts, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            xa_be_a64_count_insts_uses(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_be_a64_count_ops_wl(xa_air_inst_args(Ins), M)
            )
    end.

%% Compute per-vreg use counts across a function to enable `tbz`/`tst`/`cbz`/compare+branch fusion.
xa_be_a64_count_fn_uses_blks(Blks, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(Blk),
            M1 = xa_be_a64_count_insts_uses(Insts, 0, xa_air_v_ninsts(Insts), M),
            Tm = xa_air_blk_term(Blk),
            M2 = case (Tm =:= nil orelse Tm =:= []) of
                true -> M1;
                false -> xa_be_a64_count_ops_wl(xa_air_term_args(Tm), M1)
            end,
            xa_be_a64_count_fn_uses_blks(Blks, al_wrap((I + 1)), N, M2)
    end.

%% Find the bit index `k` of a power-of-two unsigned integer, or nil if not a single set bit.
xa_be_a64_pow2_bit_loop(U, K) ->
    case (K >= 64) of
        true -> nil;
        false -> case (U =:= 1) of
            true -> K;
            false -> case (al_mod(U, 2) =:= 1) of
                true -> nil;
                false -> xa_be_a64_pow2_bit_loop(al_div(U, 2), al_wrap((K + 1)))
            end
        end
    end.

%% Return the bit position `0..63` if an integer constant is a single power of two (eligible for `tbz`/`tbnz`), else nil.
xa_be_a64_pow2_bit(Val) ->
    case ((not is_number(Val)) orelse is_float(Val)) of
        true -> nil;
        false ->
            U = al_mod(Val, 18446744073709551616),
            case (U =< 0) of
                true -> nil;
                false -> xa_be_a64_pow2_bit_loop(U, 0)
            end
    end.

%% Map an AIR integer type (`i8`/`i16`/`i32`/`i64`) to its bit width for masking and bit-test fusion guards.
xa_be_a64_type_bit_width(Ty) ->
    S = al_str(Ty),
    case (S =:= "i8") of
        true -> 8;
        false -> case (S =:= "i16") of
            true -> 16;
            false -> case (S =:= "i32") of
                true -> 32;
                false -> 64
            end
        end
    end.

%% Pattern-match `m = l.and x, (1<<k); c = l.eq/ne m, (0|1<<k); br c` for 3-op fusion into a single `tbz`/`tbnz`.
xa_be_a64_bref_var_count_loop(Cname, Ops, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            Op = al_car(Ops),
            xa_be_a64_bref_var_count_loop(
                Cname,
                al_cdr(Ops),
                case ((xa_air_v_op_tag(Op) =:= var) andalso (xa_air_v_op_arg1(Op) =:= Cname)) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% Check that substituting an integer constant for `cname` in edge arguments never feeds a `val`-typed block parameter.
xa_be_a64_bref_subst_safe_loop(Cname, Bparams, Ops) ->
    case ((Bparams =:= nil orelse Bparams =:= []) orelse (Ops =:= nil orelse Ops =:= [])) of
        true -> true;
        false -> case ((xa_air_v_op_tag(al_car(Ops)) =:= var) andalso
            (xa_air_v_op_arg1(al_car(Ops)) =:= Cname) andalso
            al_truthy(xa_air_v_type_is_p(xa_air_v_param_type(al_car(Bparams)), "val"))) of
            true -> nil;
            false -> xa_be_a64_bref_subst_safe_loop(Cname, al_cdr(Bparams), al_cdr(Ops))
        end
    end.

%% Check whether replacing condition variable `cname` with a boolean immediate in `bref` is type-safe for its target block.
xa_be_a64_bref_subst_safe_p(Cname, Bref, AirFn, Bmap) ->
    Bname = xa_air_v_op_arg1(Bref),
    Bargs = xa_air_v_op_arg2(Bref),
    case (Bargs =:= nil orelse Bargs =:= []) of
        true -> true;
        false ->
            DstBid = maps:get(Bname, Bmap, nil),
            Dblk = xa_air_v_blk_at(xa_air_fn_blocks(AirFn), DstBid),
            xa_be_a64_bref_subst_safe_loop(Cname, xa_air_blk_params(Dblk), Bargs)
    end.

%% Replace every variable reference to `cname` in an edge argument list with `(imm-i imm-val)`.
xa_be_a64_bref_subst_args(Cname, ImmVal, Ops, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Op = al_car(Ops),
            xa_be_a64_bref_subst_args(
                Cname,
                ImmVal,
                al_cdr(Ops),
                al_cons(case ((xa_air_v_op_tag(Op) =:= var) andalso (xa_air_v_op_arg1(Op) =:= Cname)) of
                    true -> ['imm-i', ImmVal];
                    false -> Op
                end, Acc)
            )
    end.

%% Check whether `cname` appears anywhere in a block reference's argument list without allocating.
% local
xa_be_a64_bref_has_var_p(Cname, Ops) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(Ops)) =:= var) andalso (xa_air_v_op_arg1(al_car(Ops)) =:= Cname)) of
            true -> true;
            false -> xa_be_a64_bref_has_var_p(Cname, al_cdr(Ops))
        end
    end.

%% Substitute known branch condition value `imm-val` for `cname` inside a block reference's arguments.
xa_be_a64_bref_subst(Cname, ImmVal, Bref) ->
    Bargs = xa_air_v_op_arg2(Bref),
    case ((Bargs =:= nil orelse Bargs =:= []) orelse
        (not al_truthy(xa_be_a64_bref_has_var_p(Cname, Bargs)))) of
        true -> Bref;
        false -> ['blk-ref', xa_air_v_op_arg1(Bref), xa_be_a64_bref_subst_args(Cname, ImmVal, Bargs, nil)]
    end.

%% Verify that condition variable `cname` is consumed only by this `br` (plus type-safe edge-arg uses that can be substituted).
xa_be_a64_br_cond_only_in_term_p(Cname, Targs, UseCntM, AirFn, Bmap, FromBjoinP) ->
    Uc = xa_be_a64_use_cnt_get(UseCntM, Cname),
    Tbref = al_nth(1, Targs),
    Fbref = al_nth(2, Targs),
    Nt = case al_truthy(FromBjoinP) of
        true -> 0;
        false -> xa_be_a64_bref_var_count_loop(Cname, xa_air_v_op_arg2(Tbref), 0)
    end,
    Nf = case al_truthy(FromBjoinP) of
        true -> 0;
        false -> xa_be_a64_bref_var_count_loop(Cname, xa_air_v_op_arg2(Fbref), 0)
    end,
    Ne = al_wrap((Nt + Nf)),
    case (not (Uc =:= nil orelse Uc =:= [])) of
        true ->
            case (Uc =:= al_wrap((1 + Ne))) of
                true ->
                    case (Ne =:= 0) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (not (AirFn =:= nil orelse AirFn =:= [])) of
                                true ->
                                    case al_truthy(xa_be_a64_bref_subst_safe_p(Cname, Tbref, AirFn, Bmap)) of
                                        true ->
                                            xa_be_a64_bref_subst_safe_p(Cname, Fbref, AirFn, Bmap);
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Pattern-match `l.and x, (1 << bit)` + `l.eq`/`l.ne 0|mask` + `br` for fusion into AArch64 `tbz`/`tbnz`, or nil.
xa_be_a64_match_tbz_br_ex(Insts, Ni, Term, UseCntM, AirFn, Bmap, FromBjoinP) ->
    case ((Ni < 2) orelse
        (Term =:= nil orelse Term =:= []) orelse
        (not (xa_be_a64_op_str(xa_air_term_op(Term)) =:= "br"))) of
        true -> nil;
        false ->
            Targs = xa_air_term_args(Term),
            case ((Targs =:= nil orelse Targs =:= []) orelse (not (xa_air_v_op_tag(al_car(Targs)) =:= var))) of
                true -> nil;
                false ->
                    Cname = xa_air_v_op_arg1(al_car(Targs)),
                    LastIns = xa_air_v_inst_at(Insts, al_wrap((Ni - 1))),
                    Lop = xa_be_a64_op_str(xa_air_inst_op(LastIns)),
                    Ldsts = xa_air_inst_dsts(LastIns),
                    case ((not ((Lop =:= "l.eq") orelse (Lop =:= "l.ne"))) orelse
                        (not (is_list(Ldsts) andalso Ldsts =/= [])) orelse
                        (not al_null(al_cdr(Ldsts))) orelse
                        (not (xa_air_v_dst_name(al_car(Ldsts)) =:= Cname)) orelse
                        (not al_truthy(xa_be_a64_br_cond_only_in_term_p(Cname, Targs, UseCntM, AirFn, Bmap, FromBjoinP)))) of
                        true -> nil;
                        false ->
                            PrevIns = xa_air_v_inst_at(Insts, al_wrap((Ni - 2))),
                            Pop = xa_be_a64_op_str(xa_air_inst_op(PrevIns)),
                            Pdsts = xa_air_inst_dsts(PrevIns),
                            case ((not (Pop =:= "l.and")) orelse
                                (not (is_list(Pdsts) andalso Pdsts =/= [])) orelse
                                (not al_null(al_cdr(Pdsts)))) of
                                true -> nil;
                                false ->
                                    Mname = xa_air_v_dst_name(al_car(Pdsts)),
                                    Muc = xa_be_a64_use_cnt_get(UseCntM, Mname),
                                    Largs = xa_air_inst_args(LastIns),
                                    La0 = al_nth(0, Largs),
                                    La1 = al_nth(1, Largs),
                                    CmpVal = case ((xa_air_v_op_tag(La0) =:= var) andalso
                                        (xa_air_v_op_arg1(La0) =:= Mname) andalso
                                        (xa_air_v_op_tag(La1) =:= 'imm-i')) of
                                        true -> xa_air_v_op_arg1(La1);
                                        false -> case ((xa_air_v_op_tag(La1) =:= var) andalso
                                            (xa_air_v_op_arg1(La1) =:= Mname) andalso
                                            (xa_air_v_op_tag(La0) =:= 'imm-i')) of
                                            true -> xa_air_v_op_arg1(La0);
                                            false -> nil
                                        end
                                    end,
                                    case ((Muc =:= nil orelse Muc =:= []) orelse
                                        (not (Muc =:= 1)) orelse
                                        (CmpVal =:= nil orelse CmpVal =:= []) orelse
                                        (not is_number(CmpVal)) orelse
                                        is_float(CmpVal)) of
                                        true -> nil;
                                        false ->
                                            Pargs = xa_air_inst_args(PrevIns),
                                            Pa0 = al_nth(0, Pargs),
                                            Pa1 = al_nth(1, Pargs),
                                            B0 = case (xa_air_v_op_tag(Pa1) =:= 'imm-i') of
                                                true -> xa_be_a64_pow2_bit(xa_air_v_op_arg1(Pa1));
                                                false -> nil
                                            end,
                                            B1 = case ((B0 =:= nil orelse B0 =:= []) andalso (xa_air_v_op_tag(Pa0) =:= 'imm-i')) of
                                                true -> xa_be_a64_pow2_bit(xa_air_v_op_arg1(Pa0));
                                                false -> nil
                                            end,
                                            Bit = case (not (B0 =:= nil orelse B0 =:= [])) of
                                                true -> B0;
                                                false -> B1
                                            end,
                                            MaskVal = case (not (B0 =:= nil orelse B0 =:= [])) of
                                                true -> xa_air_v_op_arg1(Pa1);
                                                false -> case (not (B1 =:= nil orelse B1 =:= [])) of
                                                    true -> xa_air_v_op_arg1(Pa0);
                                                    false -> nil
                                                end
                                            end,
                                            SrcOp = case (not (B0 =:= nil orelse B0 =:= [])) of
                                                true -> Pa0;
                                                false -> Pa1
                                            end,
                                            Bw = xa_be_a64_type_bit_width(xa_air_v_dst_type(al_car(Pdsts))),
                                            case ((Bit =:= nil orelse Bit =:= []) orelse (Bit >= Bw)) of
                                                true -> nil;
                                                false ->
                                                    Wmod = case Bw of
                                                        8 -> 256;
                                                        16 -> 65536;
                                                        32 -> 4294967296;
                                                        _ -> 18446744073709551616
                                                    end,
                                                    Ucmp = al_mod(CmpVal, Wmod),
                                                    Umsk = al_mod(MaskVal, Wmod),
                                                    case (Ucmp =:= 0) of
                                                        true -> [
                                                            case (Lop =:= "l.eq") of
                                                                true -> "eq";
                                                                false -> "ne"
                                                            end,
                                                            SrcOp,
                                                            Bit
                                                        ];
                                                        false -> case (Ucmp =:= Umsk) of
                                                            true -> [
                                                                case (Lop =:= "l.eq") of
                                                                    true -> "ne";
                                                                    false -> "eq"
                                                                end,
                                                                SrcOp,
                                                                Bit
                                                            ];
                                                            false -> nil
                                                        end
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Match a `tbz`/`tbnz`-fusible bit test and branch without edge-argument substitution context.
xa_be_a64_match_tbz_br(Insts, Ni, Term, UseCntM) ->
    xa_be_a64_match_tbz_br_ex(Insts, Ni, Term, UseCntM, nil, nil, nil).

%% Lower a matched single-bit mask+compare+branch directly into `tbz`/`tbnz`.
xa_be_a64_lower_tbz_br(Cc, SrcOp, Bit, Bid, Term, NextBid, AirFn, Ctx, St) ->
    Targs = xa_air_term_args(Term),
    Cname = xa_air_v_op_arg1(al_car(Targs)),
    Tbref = xa_be_a64_bref_subst(Cname, 1, al_nth(1, Targs)),
    Fbref = xa_be_a64_bref_subst(Cname, 0, al_nth(2, Targs)),
    DataMap = al_at(Ctx, 1),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    Fr = al_at(Ctx, 4),
    Sg = case (xa_air_v_op_tag(SrcOp) =:= var) of
        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(SrcOp), LocMap, Vmap, Fr));
        false -> -1
    end,
    Treg = case (Sg >= 0) of
        true -> Sg;
        false -> 16
    end,
    St1 = case (Sg >= 0) of
        true -> St;
        false -> xa_be_a64_load_op_gpr(SrcOp, 16, LocMap, Vmap, Fr, nil, DataMap, St)
    end,
    xa_be_a64_emit_z_br(Cc, al_cons(Treg, Bit), Bid, Tbref, Fbref, NextBid, AirFn, Ctx, St1).

%% Pattern-match `m = l.and x, mask; c = l.eq/ne m, 0; br c` for fusion into `tst-bm`/`tst-r` + `bcond`.
xa_be_a64_match_tst_br_ex(Insts, Ni, Term, UseCntM, Ctx, AirFn, FromBjoinP) ->
    case ((Ni < 2) orelse
        (Term =:= nil orelse Term =:= []) orelse
        (not (xa_be_a64_op_str(xa_air_term_op(Term)) =:= "br"))) of
        true -> nil;
        false ->
            Targs = xa_air_term_args(Term),
            case ((Targs =:= nil orelse Targs =:= []) orelse (not (xa_air_v_op_tag(al_car(Targs)) =:= var))) of
                true -> nil;
                false ->
                    Cname = xa_air_v_op_arg1(al_car(Targs)),
                    LastIns = xa_air_v_inst_at(Insts, al_wrap((Ni - 1))),
                    Lop = xa_be_a64_op_str(xa_air_inst_op(LastIns)),
                    Ldsts = xa_air_inst_dsts(LastIns),
                    case ((not ((Lop =:= "l.eq") orelse (Lop =:= "l.ne"))) orelse
                        (not (is_list(Ldsts) andalso Ldsts =/= [])) orelse
                        (not al_null(al_cdr(Ldsts))) orelse
                        (not (xa_air_v_dst_name(al_car(Ldsts)) =:= Cname)) orelse
                        (not al_truthy(xa_be_a64_br_cond_only_in_term_p(Cname, Targs, UseCntM, AirFn, al_at(Ctx, 7), FromBjoinP)))) of
                        true -> nil;
                        false ->
                            PrevIns = xa_air_v_inst_at(Insts, al_wrap((Ni - 2))),
                            Pop = xa_be_a64_op_str(xa_air_inst_op(PrevIns)),
                            Pdsts = xa_air_inst_dsts(PrevIns),
                            case ((not (Pop =:= "l.and")) orelse
                                (not (is_list(Pdsts) andalso Pdsts =/= [])) orelse
                                (not al_null(al_cdr(Pdsts)))) of
                                true -> nil;
                                false ->
                                    Mname = xa_air_v_dst_name(al_car(Pdsts)),
                                    Muc = xa_be_a64_use_cnt_get(UseCntM, Mname),
                                    Largs = xa_air_inst_args(LastIns),
                                    La0 = al_nth(0, Largs),
                                    La1 = al_nth(1, Largs),
                                    ZP = (((xa_air_v_op_tag(La0) =:= var) andalso
                                            (xa_air_v_op_arg1(La0) =:= Mname) andalso
                                            (xa_air_v_op_tag(La1) =:= 'imm-i') andalso
                                            (xa_air_v_op_arg1(La1) =:= 0)) orelse
                                        ((xa_air_v_op_tag(La1) =:= var) andalso
                                            (xa_air_v_op_arg1(La1) =:= Mname) andalso
                                            (xa_air_v_op_tag(La0) =:= 'imm-i') andalso
                                            (xa_air_v_op_arg1(La0) =:= 0))),
                                    case ((Muc =:= nil orelse Muc =:= []) orelse (not (Muc =:= 1)) orelse (not al_truthy(ZP))) of
                                        true -> nil;
                                        false ->
                                            Pargs = xa_air_inst_args(PrevIns),
                                            Pa0 = al_nth(0, Pargs),
                                            Pa1 = al_nth(1, Pargs),
                                            Cc = case (Lop =:= "l.eq") of
                                                true -> "eq";
                                                false -> "ne"
                                            end,
                                            Bw = xa_be_a64_type_bit_width(xa_air_v_dst_type(al_car(Pdsts))),
                                            Wmod = case Bw of
                                                8 -> 256;
                                                16 -> 65536;
                                                32 -> 4294967296;
                                                _ -> 18446744073709551616
                                            end,
                                            I1P = ((xa_air_v_op_tag(Pa1) =:= 'imm-i') andalso
                                                is_number(xa_air_v_op_arg1(Pa1)) andalso
                                                (not is_float(xa_air_v_op_arg1(Pa1)))),
                                            I0P = ((not al_truthy(I1P)) andalso
                                                (xa_air_v_op_tag(Pa0) =:= 'imm-i') andalso
                                                is_number(xa_air_v_op_arg1(Pa0)) andalso
                                                (not is_float(xa_air_v_op_arg1(Pa0)))),
                                            SrcOp = case al_truthy(I1P) of
                                                true -> Pa0;
                                                false -> case al_truthy(I0P) of
                                                    true -> Pa1;
                                                    false -> nil
                                                end
                                            end,
                                            RawMask = case al_truthy(I1P) of
                                                true -> xa_air_v_op_arg1(Pa1);
                                                false -> case al_truthy(I0P) of
                                                    true -> xa_air_v_op_arg1(Pa0);
                                                    false -> nil
                                                end
                                            end,
                                            Umsk = case (RawMask =:= nil orelse RawMask =:= []) of
                                                true -> nil;
                                                false -> al_mod(RawMask, Wmod)
                                            end,
                                            Bm = case ((Umsk =:= nil orelse Umsk =:= []) orelse (Umsk =:= 0)) of
                                                true -> nil;
                                                false -> xa_be_a64_encode_bitmask(Umsk)
                                            end,
                                            case (not (Bm =:= nil orelse Bm =:= [])) of
                                                true -> [bm, Cc, SrcOp, Bm];
                                                false -> case (Bw =:= 64) of
                                                    true -> LocMap = al_at(Ctx, 2),
                                                    Vmap = al_at(Ctx, 3),
                                                    Fr = al_at(Ctx, 4),
                                                    G0 = case (xa_air_v_op_tag(Pa0) =:= var) of
                                                        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(Pa0), LocMap, Vmap, Fr));
                                                        false -> -1
                                                    end,
                                                    G1 = case (xa_air_v_op_tag(Pa1) =:= var) of
                                                        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(Pa1), LocMap, Vmap, Fr));
                                                        false -> -1
                                                    end,
                                                    case ((G0 >= 0) orelse (G1 >= 0) orelse al_truthy(I0P) orelse al_truthy(I1P)) of
                                                        true -> [rr, Cc, Pa0, Pa1, G0, G1];
                                                        false -> nil
                                                    end;
                                                    false -> nil
                                                end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Match a `tst-bm`/`tst-r`-fusible mask test and branch without edge-argument substitution context.
xa_be_a64_match_tst_br(Insts, Ni, Term, UseCntM, Ctx) ->
    xa_be_a64_match_tst_br_ex(Insts, Ni, Term, UseCntM, Ctx, nil, nil).

%% Lower a matched bitmask-test+branch into `tst-bm`/`tst-bm0`/`tst-r` followed by conditional branch.
xa_be_a64_lower_tst_br(M, Bid, Term, NextBid, AirFn, Ctx, St) ->
    Kind = al_nth(0, M),
    Cc = al_nth(1, M),
    Targs = xa_air_term_args(Term),
    Cname = xa_air_v_op_arg1(al_car(Targs)),
    Tbref = xa_be_a64_bref_subst(Cname, 1, al_nth(1, Targs)),
    Fbref = xa_be_a64_bref_subst(Cname, 0, al_nth(2, Targs)),
    DataMap = al_at(Ctx, 1),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    Fr = al_at(Ctx, 4),
    case (Kind =:= bm) of
        true ->
            SrcOp = al_nth(2, M),
            Bm = al_nth(3, M),
            Sg = case (xa_air_v_op_tag(SrcOp) =:= var) of
                true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(SrcOp), LocMap, Vmap, Fr));
                false -> -1
            end,
            R0 = case (Sg >= 0) of
                true -> Sg;
                false -> 16
            end,
            St1 = case (Sg >= 0) of
                true -> St;
                false -> xa_be_a64_load_op_gpr(SrcOp, 16, LocMap, Vmap, Fr, nil, DataMap, St)
            end,
            Top = case (al_nth(0, Bm) =:= 1) of
                true -> 'tst-bm';
                false -> 'tst-bm0'
            end,
            St2 = xa_be_a64_emit([Top, R0, al_nth(1, Bm), al_nth(2, Bm)], St1),
            xa_be_a64_emit_cc_br(Cc, Bid, Tbref, Fbref, NextBid, AirFn, Ctx, St2);
        false ->
            Pa0 = al_nth(2, M),
            Pa1 = al_nth(3, M),
            G0 = al_nth(4, M),
            G1 = al_nth(5, M),
            case (G0 >= 0) of
                true -> R1 = case (G1 >= 0) of
                    true -> G1;
                    false -> 17
                end,
                _Th1 = case (G1 >= 0) of
                    true -> St;
                    false -> xa_be_a64_load_op_gpr(Pa1, 17, LocMap, Vmap, Fr, nil, DataMap, St)
                end,
                _Th2 = xa_be_a64_emit(['tst-r', G0, R1], _Th1),
                xa_be_a64_emit_cc_br(Cc, Bid, Tbref, Fbref, NextBid, AirFn, Ctx, _Th2);
                false -> case (G1 >= 0) of
                    true -> _Th1_1 = St,
                    _Th2_1 = xa_be_a64_load_op_gpr(Pa0, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                    _Th3 = xa_be_a64_emit(['tst-r', 16, G1], _Th2_1),
                    xa_be_a64_emit_cc_br(Cc, Bid, Tbref, Fbref, NextBid, AirFn, Ctx, _Th3);
                    false -> case (xa_air_v_op_tag(Pa1) =:= 'imm-i') of
                        true -> _Th1_2 = St,
                        _Th2_2 = xa_be_a64_load_op_gpr(Pa0, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
                        _Th3_1 = xa_be_a64_load_op_gpr(Pa1, 17, LocMap, Vmap, Fr, nil, DataMap, _Th2_2),
                        _Th4 = xa_be_a64_emit(['tst-r', 16, 17], _Th3_1),
                        xa_be_a64_emit_cc_br(Cc, Bid, Tbref, Fbref, NextBid, AirFn, Ctx, _Th4);
                        false -> _Th1_3 = St,
                        _Th2_3 = xa_be_a64_load_op_gpr(Pa1, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_3),
                        _Th3_2 = xa_be_a64_load_op_gpr(Pa0, 17, LocMap, Vmap, Fr, nil, DataMap, _Th2_3),
                        _Th4_1 = xa_be_a64_emit(['tst-r', 16, 17], _Th3_2),
                        xa_be_a64_emit_cc_br(Cc, Bid, Tbref, Fbref, NextBid, AirFn, Ctx, _Th4_1)
                    end
                end
            end
    end.

%% Check if a block's `br` consumes a single-use flag from the immediately preceding cmp/fcmp/ovf instruction.
xa_be_a64_fusible_br_p_ex(Insts, Ni, Term, UseCntM, AirFn, Bmap, FromBjoinP) ->
    case ((Ni =< 0) orelse
        (Term =:= nil orelse Term =:= []) orelse
        (not (xa_be_a64_op_str(xa_air_term_op(Term)) =:= "br"))) of
        true -> nil;
        false ->
            Targs = xa_air_term_args(Term),
            case ((Targs =:= nil orelse Targs =:= []) orelse (not (xa_air_v_op_tag(al_car(Targs)) =:= var))) of
                true -> nil;
                false ->
                    Cname = xa_air_v_op_arg1(al_car(Targs)),
                    LastIns = xa_air_v_inst_at(Insts, al_wrap((Ni - 1))),
                    Lop = xa_be_a64_op_str(xa_air_inst_op(LastIns)),
                    Ldsts = xa_air_inst_dsts(LastIns),
                    case (al_truthy(xa_be_a64_cmp_op_p(Lop)) orelse (Lop =:= "l.fcmp")) of
                        true -> case (is_list(Ldsts) andalso Ldsts =/= []) of
                            true ->
                                case al_null(al_cdr(Ldsts)) of
                                    true ->
                                        case (xa_air_v_dst_name(al_car(Ldsts)) =:= Cname) of
                                            true ->
                                                xa_be_a64_br_cond_only_in_term_p(Cname, Targs, UseCntM, AirFn, Bmap, FromBjoinP);
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> case ((Lop =:= "l.add.ovf") orelse
                            (Lop =:= "l.sub.ovf") orelse
                            (Lop =:= "l.mul.ovf") orelse
                            (Lop =:= "l.add.c") orelse
                            (Lop =:= "l.sub.c")) of
                            true -> case (is_list(Ldsts) andalso Ldsts =/= []) of
                                true ->
                                    case al_pairp(al_cdr(Ldsts)) of
                                        true ->
                                            case (xa_air_v_dst_name(al_nth(1, Ldsts)) =:= Cname) of
                                                true ->
                                                    xa_be_a64_br_cond_only_in_term_p(Cname, Targs, UseCntM, AirFn, Bmap, FromBjoinP);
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
    end.

%% Check whether a block's `br` is fusible with the preceding compare/ovf instruction without edge-arg substitution.
xa_be_a64_fusible_br_p(Insts, Ni, Term, UseCntM) ->
    xa_be_a64_fusible_br_p_ex(Insts, Ni, Term, UseCntM, nil, nil, nil).

%% Return the non-zero operand when a comparison tests against immediate 0 (eligible for `cbz`/`cbnz` fusion).
xa_be_a64_cmp_zero_arg(OpA, OpB) ->
    case ((xa_air_v_op_tag(OpB) =:= 'imm-i') andalso (xa_air_v_op_arg1(OpB) =:= 0)) of
        true -> OpA;
        false -> case ((xa_air_v_op_tag(OpA) =:= 'imm-i') andalso (xa_air_v_op_arg1(OpA) =:= 0)) of
            true -> OpB;
            false -> nil
        end
    end.

%% Match 3-op `s = l.shl/l.shr/l.sar x, k; c = l.<cmp> y, s (or s, y); br c` for 1-insn shifted `cmp-r-<sh>` + `bcond`.
xa_be_a64_match_shift_cmp_br_ex(Insts, Ni, Term, UseCntM, Ctx, AirFn, FromBjoinP) ->
    case ((Ni < 2) orelse
        (Term =:= nil orelse Term =:= []) orelse
        (not (xa_be_a64_op_str(xa_air_term_op(Term)) =:= "br"))) of
        true -> nil;
        false ->
            Targs = xa_air_term_args(Term),
            case ((Targs =:= nil orelse Targs =:= []) orelse (not (xa_air_v_op_tag(al_car(Targs)) =:= var))) of
                true -> nil;
                false ->
                    Cname = xa_air_v_op_arg1(al_car(Targs)),
                    LastIns = xa_air_v_inst_at(Insts, al_wrap((Ni - 1))),
                    Lop = xa_be_a64_op_str(xa_air_inst_op(LastIns)),
                    Ldsts = xa_air_inst_dsts(LastIns),
                    case ((not al_truthy(xa_be_a64_cmp_op_p(Lop))) orelse
                        (not (is_list(Ldsts) andalso Ldsts =/= [])) orelse
                        (not al_null(al_cdr(Ldsts))) orelse
                        (not (xa_air_v_dst_name(al_car(Ldsts)) =:= Cname)) orelse
                        (not al_truthy(xa_be_a64_br_cond_only_in_term_p(Cname, Targs, UseCntM, AirFn, al_at(Ctx, 7), FromBjoinP)))) of
                        true -> nil;
                        false ->
                            PrevIns = xa_air_v_inst_at(Insts, al_wrap((Ni - 2))),
                            Pop = xa_be_a64_op_str(xa_air_inst_op(PrevIns)),
                            Pdsts = xa_air_inst_dsts(PrevIns),
                            case ((not ((Pop =:= "l.shl") orelse (Pop =:= "l.shr") orelse (Pop =:= "l.sar"))) orelse
                                (not (is_list(Pdsts) andalso Pdsts =/= [])) orelse
                                (not al_null(al_cdr(Pdsts))) orelse
                                (not al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(al_car(Pdsts)))))) of
                                true -> nil;
                                false ->
                                    Sname = xa_air_v_dst_name(al_car(Pdsts)),
                                    Suc = xa_be_a64_use_cnt_get(UseCntM, Sname),
                                    Pargs = xa_air_inst_args(PrevIns),
                                    ShOp = al_nth(1, Pargs),
                                    case ((Suc =:= nil orelse Suc =:= []) orelse
                                        (not (Suc =:= 1)) orelse
                                        (not (xa_air_v_op_tag(ShOp) =:= 'imm-i')) orelse
                                        (not is_number(xa_air_v_op_arg1(ShOp))) orelse
                                        is_float(xa_air_v_op_arg1(ShOp))) of
                                        true -> nil;
                                        false ->
                                            Cnt = al_mod(xa_air_v_op_arg1(ShOp), 64),
                                            Largs = xa_air_inst_args(LastIns),
                                            La0 = al_nth(0, Largs),
                                            La1 = al_nth(1, Largs),
                                            RhsM = ((xa_air_v_op_tag(La1) =:= var) andalso (xa_air_v_op_arg1(La1) =:= Sname)),
                                            LhsM = ((not al_truthy(RhsM)) andalso
                                                (xa_air_v_op_tag(La0) =:= var) andalso
                                                (xa_air_v_op_arg1(La0) =:= Sname)),
                                            case ((Cnt =:= 0) orelse (not (al_truthy(RhsM) orelse al_truthy(LhsM)))) of
                                                true -> nil;
                                                false ->
                                                    OtherOp = case al_truthy(RhsM) of
                                                        true -> La0;
                                                        false -> La1
                                                    end,
                                                    SrcOp = al_nth(0, Pargs),
                                                    Cc0 = xa_be_a64_cmp_op_cc(Lop),
                                                    Cc = case al_truthy(LhsM) of
                                                        true -> xa_be_a64_swap_cc(Cc0);
                                                        false -> Cc0
                                                    end,
                                                    case ((Cc =:= nil orelse Cc =:= []) orelse (not (xa_air_v_op_tag(OtherOp) =:= var))) of
                                                        true -> nil;
                                                        false ->
                                                            LocMap = al_at(Ctx, 2),
                                                            Vmap = al_at(Ctx, 3),
                                                            Fr = al_at(Ctx, 4),
                                                            Og = xa_be_a64_op_gpr_reg(OtherOp, LocMap, Vmap, Fr),
                                                            Sg = xa_be_a64_op_gpr_reg(SrcOp, LocMap, Vmap, Fr),
                                                            case ((Og < 0) andalso (Sg < 0)) of
                                                                true -> nil;
                                                                false ->
                                                                    Cop = case (Pop =:= "l.shl") of
                                                                        true -> 'cmp-r-lsl';
                                                                        false -> case (Pop =:= "l.shr") of
                                                                            true -> 'cmp-r-lsr';
                                                                            false -> 'cmp-r-asr'
                                                                        end
                                                                    end,
                                                                    [Cop, Cc, OtherOp, Og, SrcOp, Sg, Cnt]
                                                            end
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Lower a matched shift + compare + branch into one shifted `cmp-r-lsl`/`lsr`/`asr` followed by `bcond`.
xa_be_a64_lower_shift_cmp_br(M, Bid, Term, NextBid, AirFn, Ctx, St) ->
    Cop = al_nth(0, M),
    Cc = al_nth(1, M),
    OtherOp = al_nth(2, M),
    Og = al_nth(3, M),
    SrcOp = al_nth(4, M),
    Sg = al_nth(5, M),
    Cnt = al_nth(6, M),
    Targs = xa_air_term_args(Term),
    Cname = xa_air_v_op_arg1(al_car(Targs)),
    Tbref = xa_be_a64_bref_subst(Cname, 1, al_nth(1, Targs)),
    Fbref = xa_be_a64_bref_subst(Cname, 0, al_nth(2, Targs)),
    DataMap = al_at(Ctx, 1),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    Fr = al_at(Ctx, 4),
    Rn = case (Og >= 0) of
        true -> Og;
        false -> 16
    end,
    Rm = case (Sg >= 0) of
        true -> Sg;
        false -> 16
    end,
    _Th1 = case (Og < 0) of
        true -> xa_be_a64_load_op_gpr(OtherOp, 16, LocMap, Vmap, Fr, nil, DataMap, St);
        false -> case (Sg < 0) of
            true -> xa_be_a64_load_op_gpr(SrcOp, 16, LocMap, Vmap, Fr, nil, DataMap, St);
            false -> St
        end
    end,
    _Th2 = xa_be_a64_emit([Cop, Rn, Rm, Cnt], _Th1),
    xa_be_a64_emit_cc_br(Cc, Bid, Tbref, Fbref, NextBid, AirFn, Ctx, _Th2).

%% Lower a fused compare/fcmp/ovf + `br` pair using `cbz`/`cbnz`, sign-bit `tbz`/`tbnz #63`, or direct NZCV `bcond` without `cset`.
xa_be_a64_lower_fused_br(Bid, LastIns, Term, NextBid, AirFn, Ctx, St) ->
    Lop = xa_be_a64_op_str(xa_air_inst_op(LastIns)),
    Largs = xa_air_inst_args(LastIns),
    Ldsts = xa_air_inst_dsts(LastIns),
    Targs = xa_air_term_args(Term),
    Cname = xa_air_v_op_arg1(al_car(Targs)),
    Tbref = xa_be_a64_bref_subst(Cname, 1, al_nth(1, Targs)),
    Fbref = xa_be_a64_bref_subst(Cname, 0, al_nth(2, Targs)),
    DataMap = al_at(Ctx, 1),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    Fr = al_at(Ctx, 4),
    Valtbl = xa_air_fn_valtbl(AirFn),
    case al_truthy(xa_be_a64_cmp_op_p(Lop)) of
        true -> La0 = al_nth(0, Largs),
        La1 = al_nth(1, Largs),
        Zarg = case ((Lop =:= "l.eq") orelse (Lop =:= "l.ne")) of
            true -> Za = xa_be_a64_cmp_zero_arg(La0, La1),
            case (Za =:= nil orelse Za =:= []) of
                true -> nil;
                false -> al_cons(xa_be_a64_cmp_op_cc(Lop), Za)
            end;
            false -> case ((Lop =:= "l.ule") andalso
                (xa_air_v_op_tag(La1) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(La1) =:= 0)) of
                true -> al_cons("eq", La0);
                false -> case ((Lop =:= "l.ugt") andalso
                    (xa_air_v_op_tag(La1) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(La1) =:= 0)) of
                    true -> al_cons("ne", La0);
                    false -> case ((Lop =:= "l.uge") andalso
                        (xa_air_v_op_tag(La0) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(La0) =:= 0)) of
                        true -> al_cons("eq", La1);
                        false -> case ((Lop =:= "l.ult") andalso
                            (xa_air_v_op_tag(La0) =:= 'imm-i') andalso
                            (xa_air_v_op_arg1(La0) =:= 0)) of
                            true -> al_cons("ne", La1);
                            false -> nil
                        end
                    end
                end
            end
        end,
        Sinfo = case (not (Zarg =:= nil orelse Zarg =:= [])) of
            true -> nil;
            false -> case (((Lop =:= "l.lt") orelse (Lop =:= "l.ge")) andalso
                (xa_air_v_op_tag(La1) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(La1) =:= 0)) of
                true -> al_cons(case (Lop =:= "l.lt") of
    true -> "ne";
    false -> "eq"
end, La0);
                false -> case (((Lop =:= "l.gt") orelse (Lop =:= "l.le")) andalso
                    (xa_air_v_op_tag(La0) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(La0) =:= 0)) of
                    true -> al_cons(case (Lop =:= "l.gt") of
    true -> "ne";
    false -> "eq"
end, La1);
                    false -> nil
                end
            end
        end,
        Uinfo = case ((not (Zarg =:= nil orelse Zarg =:= [])) orelse (not (Sinfo =:= nil orelse Sinfo =:= []))) of
            true -> nil;
            false -> case (((Lop =:= "l.ugt") orelse (Lop =:= "l.ule")) andalso
                (xa_air_v_op_tag(La1) =:= 'imm-i') andalso
                (al_str(xa_air_v_op_type(La0, Valtbl)) =:= "i64")) of
                true -> K = xa_air_v_op_arg1(La1),
                case (K =:= 4294967295) of
                    true -> [
                        case (Lop =:= "l.ugt") of
                            true -> "ne";
                            false -> "eq"
                        end,
                        La0,
                        32
                    ];
                    false -> case (K =:= 65535) of
                        true -> [
                            case (Lop =:= "l.ugt") of
                                true -> "ne";
                                false -> "eq"
                            end,
                            La0,
                            16
                        ];
                        false -> case (K =:= 255) of
                            true -> [
                                case (Lop =:= "l.ugt") of
                                    true -> "ne";
                                    false -> "eq"
                                end,
                                La0,
                                8
                            ];
                            false -> nil
                        end
                    end
                end;
                false -> case (((Lop =:= "l.ult") orelse (Lop =:= "l.uge")) andalso
                    (xa_air_v_op_tag(La0) =:= 'imm-i') andalso
                    (al_str(xa_air_v_op_type(La1, Valtbl)) =:= "i64")) of
                    true -> K_1 = xa_air_v_op_arg1(La0),
                    case (K_1 =:= 4294967295) of
                        true -> [
                            case (Lop =:= "l.ult") of
                                true -> "ne";
                                false -> "eq"
                            end,
                            La1,
                            32
                        ];
                        false -> case (K_1 =:= 65535) of
                            true -> [
                                case (Lop =:= "l.ult") of
                                    true -> "ne";
                                    false -> "eq"
                                end,
                                La1,
                                16
                            ];
                            false -> case (K_1 =:= 255) of
                                true -> [
                                    case (Lop =:= "l.ult") of
                                        true -> "ne";
                                        false -> "eq"
                                    end,
                                    La1,
                                    8
                                ];
                                false -> nil
                            end
                        end
                    end;
                    false -> nil
                end
            end
        end,
        case (not (Zarg =:= nil orelse Zarg =:= [])) of
            true -> Zcc = al_car(Zarg),
            Zop = al_cdr(Zarg),
            Zg = case (xa_air_v_op_tag(Zop) =:= var) of
                true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(Zop), LocMap, Vmap, Fr));
                false -> -1
            end,
            Zreg = case (Zg >= 0) of
                true -> Zg;
                false -> 16
            end,
            St1 = case (Zg >= 0) of
                true -> St;
                false -> xa_be_a64_load_op_gpr(Zop, 16, LocMap, Vmap, Fr, nil, DataMap, St)
            end,
            xa_be_a64_emit_z_br(Zcc, Zreg, Bid, Tbref, Fbref, NextBid, AirFn, Ctx, St1);
            false -> case (not (Sinfo =:= nil orelse Sinfo =:= [])) of
                true -> Sarg = al_cdr(Sinfo),
                Sg = case (xa_air_v_op_tag(Sarg) =:= var) of
                    true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(Sarg), LocMap, Vmap, Fr));
                    false -> -1
                end,
                Sreg = case (Sg >= 0) of
                    true -> Sg;
                    false -> 16
                end,
                St1_1 = case (Sg >= 0) of
                    true -> St;
                    false -> xa_be_a64_load_op_gpr(Sarg, 16, LocMap, Vmap, Fr, nil, DataMap, St)
                end,
                xa_be_a64_emit_z_br(al_car(Sinfo), al_cons(Sreg, 63), Bid, Tbref, Fbref, NextBid, AirFn, Ctx, St1_1);
                false -> case (not (Uinfo =:= nil orelse Uinfo =:= [])) of
                    true -> Ucc = al_nth(0, Uinfo),
                    Uop = al_nth(1, Uinfo),
                    Ush = al_nth(2, Uinfo),
                    Ug = case (xa_air_v_op_tag(Uop) =:= var) of
                        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(Uop), LocMap, Vmap, Fr));
                        false -> -1
                    end,
                    Ureg = case (Ug >= 0) of
                        true -> Ug;
                        false -> 16
                    end,
                    St1_2 = begin
                        _Th1 = case (Ug >= 0) of
                            true -> St;
                            false -> xa_be_a64_load_op_gpr(Uop, 16, LocMap, Vmap, Fr, nil, DataMap, St)
                        end,
                        xa_be_a64_emit([ubfm, 16, Ureg, Ush, 63], _Th1)
                    end,
                    xa_be_a64_emit_z_br(Ucc, 16, Bid, Tbref, Fbref, NextBid, AirFn, Ctx, St1_2);
                    false -> Cres = xa_be_a64_emit_cmp_flags_cc(xa_be_a64_cmp_op_cc(Lop), nil, La0, La1, LocMap, Vmap, Fr, DataMap, St),
                    xa_be_a64_emit_cc_br(al_car(Cres), Bid, Tbref, Fbref, NextBid, AirFn, Ctx, al_cdr(Cres))
                end
            end
        end;
        false -> case (Lop =:= "l.fcmp") of
            true -> Fres = xa_be_a64_emit_fcmp_flags(Largs, Valtbl, LocMap, Vmap, Fr, DataMap, St),
            Pred = al_car(Fres),
            St1_3 = al_cdr(Fres),
            Cc1 = xa_be_a64_fcmp_single_cc(Pred),
            case (not (Cc1 =:= nil orelse Cc1 =:= [])) of
                true -> xa_be_a64_emit_cc_br(Cc1, Bid, Tbref, Fbref, NextBid, AirFn, Ctx, St1_3);
                false -> xa_be_a64_emit_fcmp2_br(Pred, Bid, Tbref, Fbref, NextBid, AirFn, Ctx, St1_3)
            end;
            false -> D0Xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(al_car(Ldsts)), LocMap, Vmap, Fr),
            Kind = case (Lop =:= "l.add.ovf") of
                true -> 'add-ovf';
                false -> case (Lop =:= "l.sub.ovf") of
                    true -> 'sub-ovf';
                    false -> case (Lop =:= "l.add.c") of
                        true -> 'add-c';
                        false -> case (Lop =:= "l.sub.c") of
                            true -> 'sub-c';
                            false -> 'mul-ovf'
                        end
                    end
                end
            end,
            Res = xa_be_a64_emit_alu_ovf_core(
                Kind,
                D0Xloc,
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
            case (al_car(Res) =:= "never") of
                true -> xa_be_a64_emit_jump_to_bref(Bid, Fbref, NextBid, AirFn, Ctx, al_cdr(Res));
                false -> xa_be_a64_emit_cc_br(al_car(Res), Bid, Tbref, Fbref, NextBid, AirFn, Ctx, al_cdr(Res))
            end
        end
    end.

%% Emit an inline trap call on AArch64, setting up an x29/x30 frame first when the enclosing function is frameless.
xa_be_a64_emit_trap_call(Lbl, Fr, St) ->
    St1 = case al_truthy(xa_be_a64_fr_frameless_p(Fr)) of
        true ->
            _Th1 = St,
            _Th2 = xa_be_a64_emit(['stp-pre', 29, 30, 31, -2], _Th1),
            xa_be_a64_emit(['mov-rr', 29, 31], _Th2);
        false -> St
    end,
    _Th1_1 = St1,
    _Th2_1 = xa_be_a64_emit([bl, Lbl], _Th1_1),
    xa_be_a64_emit([brk, 0], _Th2_1).

%% Emit a cold-path AArch64 trap call with a minimal frame when frameless so backtraces include the trapping leaf.
xa_be_a64_emit_trap_call_cold(Lbl, Fr, St) ->
    St1 = case al_truthy(xa_be_a64_fr_frameless_p(Fr)) of
        true ->
            _Th1 = St,
            _Th2 = xa_be_a64_emit_cold(['stp-pre', 29, 30, 31, -2], _Th1),
            xa_be_a64_emit_cold(['mov-rr', 29, 31], _Th2);
        false -> St
    end,
    _Th1_1 = St1,
    _Th2_1 = xa_be_a64_emit_cold([bl, Lbl], _Th1_1),
    xa_be_a64_emit_cold([brk, 0], _Th2_1).

%% Map an AIR trap kind (`type`, `bounds`, `div0`, `arity`, `overflow`, `cap`, `stack`, `fuel`, `oom`, etc.) to its runtime label.
xa_be_a64_trap_label(Kind) ->
    case (Kind =:= "type") of
        true -> "rt_err_type";
        false -> case (Kind =:= "pair") of
            true -> "rt_err_pair";
            false -> case (Kind =:= "int") of
                true -> "rt_err_not_num";
                false -> case (Kind =:= "i64") of
                    true -> "rt_err_i64_val";
                    false -> case (Kind =:= "bounds") of
                        true -> "rt_prim_oob";
                        false -> case (Kind =:= "div0") of
                            true -> "rt_div_zero";
                            false -> case (Kind =:= "arity") of
                                true -> "rt_err_arity";
                                false -> case (Kind =:= "overflow") of
                                    true -> "rt_err_i64raw_ovf";
                                    false -> case (Kind =:= "cap") of
                                        true -> "rt_sb_cap_err";
                                        false -> case (Kind =:= "stack") of
                                            true -> "rt_sb_stack_err";
                                            false -> case (Kind =:= "fuel") of
                                                true -> "rt_sandbox_fuel_err";
                                                false -> case (Kind =:= "oom") of
                                                    true -> "rt_gc_oom";
                                                    false -> "rt_err_type"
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

%% Lower all AIR block terminators (`jump`, `br` via `cbz`/`cbnz`, `switch`, `ret`, `tailcall/*`,
%% `h.catch-ret` with arena unwind, `trap`, and `unreachable`).
xa_be_a64_lower_term(Bid, Term, NextBid, AirFn, Ctx, St) ->
    case (Term =:= nil orelse Term =:= []) of
        true -> St;
        false ->
            Opstr = xa_be_a64_op_str(xa_air_term_op(Term)),
            Args = xa_air_term_args(Term),
            FnLblMap = al_at(Ctx, 0),
            DataMap = al_at(Ctx, 1),
            LocMap = al_at(Ctx, 2),
            Vmap = al_at(Ctx, 3),
            Fr = al_at(Ctx, 4),
            Valtbl = xa_air_fn_valtbl(AirFn),
            case (Opstr =:= "jump") of
                true -> xa_be_a64_emit_jump_to_bref(Bid, al_car(Args), NextBid, AirFn, Ctx, St);
                false -> case (Opstr =:= "br") of
                    true -> OpC = al_nth(0, Args),
                    Tbref = al_nth(1, Args),
                    Fbref = al_nth(2, Args),
                    Cg = case (xa_air_v_op_tag(OpC) =:= var) of
                        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpC), LocMap, Vmap, Fr));
                        false -> -1
                    end,
                    Zreg = case (Cg >= 0) of
                        true -> Cg;
                        false -> 16
                    end,
                    StTst = case (Cg >= 0) of
                        true -> St;
                        false -> xa_be_a64_load_op_gpr(OpC, 16, LocMap, Vmap, Fr, nil, DataMap, St)
                    end,
                    xa_be_a64_emit_z_br("ne", Zreg, Bid, Tbref, Fbref, NextBid, AirFn, Ctx, StTst);
                    false -> case (Opstr =:= "ret") of
                        true -> xa_be_a64_emit_ret(Bid, Args, AirFn, Ctx, St);
                        false -> case ((Opstr =:= "tailcall") orelse (Opstr =:= "tailcall.u")) of
                            true -> Cname = xa_air_v_callee_name(Args),
                            Flbl = xa_be_a64_fn_lbl(Cname, FnLblMap),
                            Tg = xa_be_a64_retguard_code(xa_air_term_attrs(Term)),
                            Lay = xa_air_int_call_layout(Term, xa_air_ra_target_a64()),
                            St0 = case (Lay =:= nil orelse Lay =:= []) of
                                true -> xa_be_a64_emit_fixed_args_setup(al_cdr(Args), nil, Valtbl, LocMap, Vmap, Fr, DataMap, St);
                                false -> xa_be_a64_emit_abi_args_setup(Lay, al_cdr(Args), nil, Valtbl, LocMap, Vmap, Fr, DataMap, true, St)
                            end,
                            St1 = begin
                                _Th1 = St0,
                                _Th2 = xa_be_a64_emit_prof_exit(Fr, _Th1),
                                xa_be_a64_emit_epilogue(Fr, _Th2)
                            end,
                            case (Tg =:= nil orelse Tg =:= []) of
                                true -> xa_be_a64_emit([b, Flbl], St1);
                                false ->
                                    _Th1_1 = St1,
                                    _Th2_1 = xa_be_a64_emit(['adr-lbl', 10, Flbl], _Th1_1),
                                    _Th3 = xa_be_a64_emit([movz, 11, Tg, 0], _Th2_1),
                                    xa_be_a64_emit([b, "rt_tail_guard"], _Th3)
                            end;
                            false -> case (Opstr =:= "switch") of
                                true -> Jinfo = xa_be_a64_switch_jtbl_info_fn(AirFn, Args, Valtbl),
                                case (not (Jinfo =:= nil orelse Jinfo =:= [])) of
                                    true -> xa_be_a64_emit_switch_jtbl(Bid, Jinfo, NextBid, AirFn, Ctx, St);
                                    false ->
                                        OpScrut = al_car(Args),
                                        Sty = xa_air_v_op_type(OpScrut, Valtbl),
                                        ScrutValP = xa_air_v_type_is_p(Sty, "val"),
                                        RevRest = lists:reverse(al_cdr(Args)),
                                        DefBref = al_car(RevRest),
                                        Arms = lists:reverse(al_cdr(RevRest)),
                                        xa_be_a64_emit_switch_arms(Bid, OpScrut, ScrutValP, Arms, DefBref, NextBid, AirFn, Ctx, St)
                                end;
                                false -> case (Opstr =:= "tailcall.clo") of
                                    true -> xa_be_a64_emit_tailcall_clo(Args, xa_air_term_attrs(Term), AirFn, Ctx, St);
                                    false -> case (Opstr =:= "tailcall.rt") of
                                        true -> RtName = xa_air_v_callee_name(Args),
                                        Cargs = al_cdr(Args),
                                        VarP = xa_be_a64_rt_variadic_p(RtName),
                                        Tg_1 = xa_be_a64_retguard_code(xa_air_term_attrs(Term)),
                                        case al_truthy(VarP) of
                                            true ->
                                                Argc = xa_list_len(Cargs),
                                                St1_1 = begin
                                                    _Th1_2 = St,
                                                    _Th2_2 = xa_be_a64_stage_argv_loop(Cargs, 0, Argc, Fr, LocMap, Vmap, DataMap, _Th1_2),
                                                    _Th3_1 = xa_be_a64_emit_imm64(0, Argc, _Th2_2),
                                                    _Th4 = xa_be_a64_emit_argv_ptr(1, Argc, Fr, _Th3_1),
                                                    _Th5 = xa_be_a64_emit(['str-x', 31, 28, 224], _Th4),
                                                    _Th6 = xa_be_a64_emit([bl, RtName], _Th5),
                                                    xa_be_a64_scrub_stage_slots(Argc, Fr, _Th6)
                                                end,
                                                case (Tg_1 =:= nil orelse Tg_1 =:= []) of
                                                    true -> xa_be_a64_emit_mv_fwd_epilogue(Fr, St1_1);
                                                    false ->
                                                        _Th1_3 = St1_1,
                                                        _Th2_3 = xa_be_a64_emit([movz, 11, Tg_1, 0], _Th1_3),
                                                        _Th3_2 = xa_be_a64_emit([bl, "rt_tail_guard_chk"], _Th2_3),
                                                        _Th4_1 = xa_be_a64_emit_prof_exit(Fr, _Th3_2),
                                                        _Th5_1 = xa_be_a64_emit_epilogue(Fr, _Th4_1),
                                                        xa_be_a64_emit([ret], _Th5_1)
                                                end;
                                            false ->
                                                St1_2 = begin
                                                    _Th1_4 = St,
                                                    _Th2_4 = xa_be_a64_emit_fixed_args_setup(Cargs, nil, Valtbl, LocMap, Vmap, Fr, DataMap, _Th1_4),
                                                    _Th3_3 = xa_be_a64_emit_prof_exit(Fr, _Th2_4),
                                                    xa_be_a64_emit_epilogue(Fr, _Th3_3)
                                                end,
                                                case (Tg_1 =:= nil orelse Tg_1 =:= []) of
                                                    true -> xa_be_a64_emit([b, RtName], St1_2);
                                                    false ->
                                                        _Th1_5 = St1_2,
                                                        _Th2_5 = xa_be_a64_emit(['adr-lbl', 10, RtName], _Th1_5),
                                                        _Th3_4 = xa_be_a64_emit([movz, 11, Tg_1, 0], _Th2_5),
                                                        xa_be_a64_emit([b, "rt_tail_guard"], _Th3_4)
                                                end
                                        end;
                                        false -> xa_be_a64_lower_term_g2(St, Opstr, Args, DataMap, LocMap, Vmap, Fr)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Dispatch group 2 of `xa-be-a64-lower-term` covering the `(equal opstr "h.catch-ret")` through `(equal opstr "unreachable")` arms, split out to
%% respect the function size cap; it also holds the original fallback.
% local
xa_be_a64_lower_term_g2(St, Opstr, Args, DataMap, LocMap, Vmap, Fr) ->
    case (Opstr =:= "h.catch-ret") of
        true -> M = xa_list_len(Args),
        case (M =:= 0) of
            true -> _Th1 = St,
            _Th2 = xa_be_a64_emit(['str-x', 31, 28, 224], _Th1),
            _Th3 = xa_be_a64_emit([movz, 0, 7, 0], _Th2),
            xa_be_a64_emit([b, "rt_unwind_return"], _Th3);
            false -> case (M =:= 1) of
                true -> _Th1_1 = St,
                _Th2_1 = xa_be_a64_emit(['str-x', 31, 28, 224], _Th1_1),
                _Th3_1 = xa_be_a64_load_op_gpr(al_car(Args), 0, LocMap, Vmap, Fr, true, DataMap, _Th2_1),
                xa_be_a64_emit([b, "rt_unwind_return"], _Th3_1);
                false -> LnoaR = xa_be_a64_new_lbl(".Lcrna_", St),
                Lnoa = al_car(LnoaR),
                St1 = xa_be_a64_store_mv_extra(Args, 0, true, LocMap, Vmap, Fr, DataMap, al_cdr(LnoaR)),
                Tret = ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"],
                MvPairs = xa_be_a64_mv_reg_pairs_typed(Args, Tret, true, LocMap, Vmap, nil, nil),
                Movs = case al_null(al_car(MvPairs)) of
                    true -> nil;
                    false -> xa_air_ra_resolve_parcopy(al_car(MvPairs), "x16")
                end,
                _Th1_2 = case ((is_list(Movs) andalso Movs =/= []) andalso (al_car(Movs) =:= err)) of
                    true -> error(("A64 catch-ret parcopy err: " ++ al_nth(1, Movs)));
                    false -> xa_be_a64_emit_parcopy_movs(Movs, Fr, St1)
                end,
                _Th2_2 = xa_be_a64_load_imm_typed_args(al_cdr(MvPairs), LocMap, Vmap, Fr, DataMap, _Th1_2),
                _Th3_2 = xa_be_a64_emit(['ldr-x', 9, 28, 208], _Th2_2),
                _Th4 = xa_be_a64_emit([cbz, 9, "rt_unwind_return"], _Th3_2),
                _Th5 = xa_be_a64_emit_load_off(x, 16, 28, 65496, 17, _Th4),
                _Th6 = xa_be_a64_emit([cbz, 16, Lnoa], _Th5),
                _Th7 = xa_be_a64_emit(['stp-pre', 0, 1, 31, -2], _Th6),
                _Th8 = xa_be_a64_emit(['stp-pre', 2, 3, 31, -2], _Th7),
                _Th9 = xa_be_a64_emit(['stp-pre', 4, 5, 31, -2], _Th8),
                _Th10 = xa_be_a64_emit(['stp-pre', 6, 7, 31, -2], _Th9),
                _Th11 = xa_be_a64_emit(['stp-pre', 9, 30, 31, -2], _Th10),
                _Th12 = xa_be_a64_emit(['ldr-x', 0, 9, 8], _Th11),
                _Th13 = xa_be_a64_emit(['mov-rr', 1, 9], _Th12),
                _Th14 = xa_be_a64_emit([bl, "rt_arena_unwind_to"], _Th13),
                _Th15 = xa_be_a64_emit(['ldp-post', 9, 30, 31, 2], _Th14),
                _Th16 = xa_be_a64_emit(['ldp-post', 6, 7, 31, 2], _Th15),
                _Th17 = xa_be_a64_emit(['ldp-post', 4, 5, 31, 2], _Th16),
                _Th18 = xa_be_a64_emit(['ldp-post', 2, 3, 31, 2], _Th17),
                _Th19 = xa_be_a64_emit(['ldp-post', 0, 1, 31, 2], _Th18),
                _Th20 = xa_be_a64_emit([lbl, Lnoa], _Th19),
                _Th21 = xa_be_a64_emit_imm64(16, M, _Th20),
                _Th22 = xa_be_a64_emit(['str-x', 16, 28, 216], _Th21),
                _Th23 = xa_be_a64_emit(['ldr-x', 16, 9, 8], _Th22),
                _Th24 = xa_be_a64_emit(['str-x', 16, 28, 224], _Th23),
                _Th25 = xa_be_a64_emit(['ldr-x', 16, 9, 0], _Th24),
                _Th26 = xa_be_a64_emit(['str-x', 16, 28, 208], _Th25),
                _Th27 = xa_be_a64_emit(['ldr-x', 29, 9, 8], _Th26),
                _Th28 = xa_be_a64_emit(['ldr-x', 16, 9, 16], _Th27),
                _Th29 = xa_be_a64_emit(['mov-rr', 31, 16], _Th28),
                _Th30 = xa_be_a64_emit(['ldr-x', 16, 9, 24], _Th29),
                xa_be_a64_emit([br, 16], _Th30)
            end
        end;
        false -> case (Opstr =:= "trap") of
            true -> Kind = xa_be_a64_op_str(xa_air_v_op_arg1(al_car(Args))),
            case (Kind =:= "leaf_bail") of
                true -> xa_be_a64_leaf_bail_lower(DataMap, St);
                false -> case (Kind =:= "user") of
                    true -> Targs = al_cdr(Args),
                    Argc = xa_list_len(Targs),
                    _Th1_3 = St,
                    _Th2_3 = xa_be_a64_stage_argv_loop(Targs, 0, Argc, Fr, LocMap, Vmap, DataMap, _Th1_3),
                    _Th3_3 = xa_be_a64_emit_imm64(0, Argc, _Th2_3),
                    _Th4_1 = xa_be_a64_emit_argv_ptr(1, Argc, Fr, _Th3_3),
                    xa_be_a64_emit_trap_call("rt_b_error", Fr, _Th4_1);
                    false -> case ((Kind =:= "i64") andalso al_pairp(al_cdr(Args))) of
                        true -> _Th1_4 = St,
                        _Th2_4 = xa_be_a64_load_op_gpr(al_nth(1, Args), 0, LocMap, Vmap, Fr, nil, DataMap, _Th1_4),
                        xa_be_a64_emit_trap_call(xa_be_a64_trap_label(Kind), Fr, _Th2_4);
                        false -> xa_be_a64_emit_trap_call(xa_be_a64_trap_label(Kind), Fr, St)
                    end
                end
            end;
            false -> case (Opstr =:= "unreachable") of
                true -> xa_be_a64_emit_trap_call("rt_err_type", Fr, St);
                false -> error(("Unknown AIR terminator in xa_be_a64: " ++ Opstr))
            end
        end
    end.

%% Gather RA locations, resolved AArch64 operands, and liveness flags for a catch handler block's parameters.
xa_be_a64_collect_handler_params(Params, LocMap, Vmap, Fr, RaAcc, XlAcc, LiveAcc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> [lists:reverse(RaAcc), lists:reverse(XlAcc), lists:reverse(LiveAcc)];
        false ->
            Pname = xa_air_v_param_name(al_car(Params)),
            Vid = xa_air_ra_vmap_get(Vmap, Pname),
            LiveP = maps:is_key(Vid, xa_be_a64_fr_live_m(Fr)),
            Raloc = xa_be_a64_ra_loc(LocMap, Vid),
            Xloc = xa_be_a64_resolve_loc(Raloc, Fr),
            xa_be_a64_collect_handler_params(
                al_cdr(Params),
                LocMap,
                Vmap,
                Fr,
                al_cons(Raloc, RaAcc),
                al_cons(Xloc, XlAcc),
                al_cons(LiveP, LiveAcc)
            )
    end.

%% Emit catch-handler landing-pad entry: restore all callee-saved GC/raw/FP registers and receive
%% single- or multi-value caught payloads while clearing `[x28 + 224]`.
xa_be_a64_emit_handler_entry(Blk, Ctx, St) ->
    Fr = al_at(Ctx, 4),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    Params = xa_air_blk_params(Blk),
    Np = xa_list_len(Params),
    GprPairs = xa_append_fast(
        case al_truthy(xa_be_a64_fr_counted_p(Fr)) of
            true -> xa_be_a64_root_reg_offs(xa_be_a64_fr_saved_roots(Fr), 0, nil);
            false -> xa_be_a64_fr_saved_raw_offs(Fr)
        end,
        xa_be_a64_fr_saved_rawsave(Fr)
    ),
    St1 = begin
        _Th1 = St,
        _Th2 = xa_be_a64_restore_raw_pairs(x, GprPairs, _Th1),
        xa_be_a64_restore_raw_pairs(d, xa_be_a64_fr_saved_fpsave(Fr), _Th2)
    end,
    case (Np =:= 0) of
        true -> xa_be_a64_emit(['str-x', 31, 28, 224], St1);
        false -> case (Np =:= 1) of
            true -> P0 = al_car(Params),
            Pname = xa_air_v_param_name(P0),
            Live0 = xa_be_a64_vname_live_p(Pname, Vmap, xa_be_a64_fr_live_m(Fr)),
            St2 = case al_truthy(Live0) of
                true -> xa_be_a64_store_gpr(xa_be_a64_vreg_loc(Pname, LocMap, Vmap, Fr), 0, St1);
                false -> St1
            end,
            xa_be_a64_emit(['str-x', 31, 28, 224], St2);
            false -> Hp = xa_be_a64_collect_handler_params(Params, LocMap, Vmap, Fr, nil, nil, nil),
            xa_be_a64_emit_mv_gpr_recv_core(al_nth(0, Hp), al_nth(1, Hp), al_nth(2, Hp), Fr, nil, St1)
        end
    end.

%% Detect a single-parameter boolean-join block that immediately branches on its parameter, returning `(tbref fbref)` or nil.
xa_be_a64_bool_join_info(Blk, Bid, UseCntM) ->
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
                        (not (xa_be_a64_op_str(xa_air_term_op(Tm)) =:= "br"))) of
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
                                (not (xa_be_a64_use_cnt_get(UseCntM, Pname) =:= 1)) orelse
                                (xa_air_v_op_arg1(Tbref) =:= Bname) orelse
                                (xa_air_v_op_arg1(Fbref) =:= Bname)) of
                                true -> nil;
                                false ->
                                    Cname = xa_air_v_op_arg1(Tc),
                                    case ((Ni =:= 0) andalso (Cname =:= Pname)) of
                                        true -> [Tbref, Fbref];
                                        false -> case (Ni =:= 1) of
                                            true -> Ins0 = xa_air_v_inst_at(Insts, 0),
                                            Op0 = xa_be_a64_op_str(xa_air_inst_op(Ins0)),
                                            D0s = xa_air_inst_dsts(Ins0),
                                            A0s = xa_air_inst_args(Ins0),
                                            case (not ((is_list(D0s) andalso D0s =/= []) andalso
                                                al_null(al_cdr(D0s)) andalso
                                                (xa_air_v_dst_name(al_car(D0s)) =:= Cname) andalso
                                                (xa_be_a64_use_cnt_get(UseCntM, Cname) =:= 1))) of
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
xa_be_a64_build_bool_joins(Blks, I, N, UseCntM, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            Info = xa_be_a64_bool_join_info(Blk, I, UseCntM),
            xa_be_a64_build_bool_joins(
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
xa_be_a64_resolve_bref(Bref, BjoinM, Hops) ->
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
                    xa_be_a64_resolve_bref(Nxt, BjoinM, al_wrap((Hops - 1)));
                false -> Bref
            end
    end.

%% Rewrite a `jump` into a boolean-join block into a direct `br` (for var arg) or threaded `jump` (for const arg).
xa_be_a64_norm_term_bjoin(Term, BjoinM) ->
    case ((Term =:= nil orelse Term =:= []) orelse
        (BjoinM =:= nil orelse BjoinM =:= []) orelse
        (al_len(BjoinM) =:= 0) orelse
        (not (xa_be_a64_op_str(xa_air_term_op(Term)) =:= "jump"))) of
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
                            "br",
                            [
                                A0,
                                xa_be_a64_resolve_bref(al_nth(0, Ent), BjoinM, 5),
                                xa_be_a64_resolve_bref(al_nth(1, Ent), BjoinM, 5)
                            ],
                            nil,
                            nil
                        );
                        false -> case (xa_air_v_op_tag(A0) =:= 'imm-i') of
                            true -> xa_air_mk_term("jump", [xa_be_a64_resolve_bref(Bref, BjoinM, 6)], nil, nil);
                            false -> Term
                        end
                    end
            end
    end.

%% Classify a sub-word `l.load*`/`l.loadx` immediately followed by a single-use `l.zext`/`l.sext` as `'zext`
%% (zero-extending load) or `'sext` (sign-extending `ldrsb`/`ldrsh`/`ldrsw` load), else nil.
xa_be_a64_fusible_load_ext_kind(Ins0, Ins1, UseCntM) ->
    Op1 = al_str(xa_air_inst_op(Ins1)),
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
            Op0 = al_str(xa_air_inst_op(Ins0)),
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
                            case ((xa_be_a64_use_cnt_get(UseCntM, Vname) =:= 1) andalso
                                (xa_air_v_op_tag(Src1) =:= var) andalso
                                (xa_air_v_op_arg1(Src1) =:= Vname) andalso
                                al_truthy(case (Ek =:= zext) of
                                    true ->
                                        (((Mty0 =:= "i8") andalso
                                                (Dty0 =:= "i8") andalso
                                                ((Dty1 =:= "i64") orelse (Dty1 =:= "i32") orelse (Dty1 =:= "i16"))) orelse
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

%% Check whether a sub-word `l.load*`/`l.loadx` immediately followed by a single-use `l.zext` can fuse into one zero-extending load.
xa_be_a64_fusible_load_zext_p(Ins0, Ins1, UseCntM) ->
    (xa_be_a64_fusible_load_ext_kind(Ins0, Ins1, UseCntM) =:= zext).

%% Check whether an AIR type string represents a full 64-bit GPR value (`i64`, `val`, or `ptr`).
xa_be_a64_ty64_p(Ty) ->
    S = al_str(Ty),
    ((S =:= "i64") orelse (S =:= "val") orelse (S =:= "ptr")).

%% Map a 64-bit ALU op and shift op to the corresponding AArch64 shifted-register mnemonic, or nil.
xa_be_a64_shifted_alu_op(AluOp, ShOp) ->
    case ((AluOp =:= "l.add") orelse (AluOp =:= "l.ptr.add")) of
        true -> case (ShOp =:= "l.shl") of
            true -> 'add-r-lsl';
            false -> case (ShOp =:= "l.shr") of
                true -> 'add-r-lsr';
                false -> 'add-r-asr'
            end
        end;
        false -> case (AluOp =:= "l.sub") of
            true -> case (ShOp =:= "l.shl") of
                true -> 'sub-r-lsl';
                false -> case (ShOp =:= "l.shr") of
                    true -> 'sub-r-lsr';
                    false -> 'sub-r-asr'
                end
            end;
            false -> case (AluOp =:= "l.and") of
                true -> case (ShOp =:= "l.shl") of
                    true -> 'and-r-lsl';
                    false -> case (ShOp =:= "l.shr") of
                        true -> 'and-r-lsr';
                        false -> 'and-r-asr'
                    end
                end;
                false -> case (AluOp =:= "l.or") of
                    true -> case (ShOp =:= "l.shl") of
                        true -> 'orr-r-lsl';
                        false -> case (ShOp =:= "l.shr") of
                            true -> 'orr-r-lsr';
                            false -> 'orr-r-asr'
                        end
                    end;
                    false -> case (AluOp =:= "l.xor") of
                        true -> case (ShOp =:= "l.shl") of
                            true -> 'eor-r-lsl';
                            false -> case (ShOp =:= "l.shr") of
                                true -> 'eor-r-lsr';
                                false -> 'eor-r-asr'
                            end
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Match `c = l.<cmp>/l.fcmp ...; d = l.select c t f` (single-use c, GPR dest, branchless csel eligible).
xa_be_a64_match_cmp_select(Ins0, Ins1, UseCntM, LocMap, Vmap, Fr) ->
    case (not (al_str(xa_air_inst_op(Ins1)) =:= "l.select")) of
        true -> nil;
        false ->
            Op0 = al_str(xa_air_inst_op(Ins0)),
            IsIcmp = xa_be_a64_cmp_op_p(Op0),
            IsFcmp = ((not al_truthy(IsIcmp)) andalso (Op0 =:= "l.fcmp")),
            D0s = xa_air_inst_dsts(Ins0),
            D1s = xa_air_inst_dsts(Ins1),
            case (not ((al_truthy(IsIcmp) orelse al_truthy(IsFcmp)) andalso
                (is_list(D0s) andalso D0s =/= []) andalso
                al_null(al_cdr(D0s)) andalso
                (is_list(D1s) andalso D1s =/= []) andalso
                al_null(al_cdr(D1s)))) of
                true -> nil;
                false ->
                    Cname = xa_air_v_dst_name(al_car(D0s)),
                    A1s = xa_air_inst_args(Ins1),
                    OpC = al_nth(0, A1s),
                    OpT = al_nth(1, A1s),
                    OpF = al_nth(2, A1s),
                    D1 = al_car(D1s),
                    D1Ty = xa_air_v_dst_type(D1),
                    D1Xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(D1), LocMap, Vmap, Fr),
                    Dg = xa_be_a64_op_gpr_id(D1Xloc),
                    Dx = xa_be_a64_op_fpr_id(D1Xloc),
                    F64P = ((Dx >= 0) andalso (al_str(D1Ty) =:= "f64")),
                    GprP = ((Dg >= 0) andalso (not al_truthy(xa_air_v_float_type_p(D1Ty)))),
                    case (not ((xa_be_a64_use_cnt_get(UseCntM, Cname) =:= 1) andalso
                        (xa_air_v_op_tag(OpC) =:= var) andalso
                        (xa_air_v_op_arg1(OpC) =:= Cname) andalso
                        (al_truthy(GprP) orelse al_truthy(F64P)))) of
                        true -> nil;
                        false ->
                            Kt = case al_truthy(GprP) of
                                true -> xa_be_a64_sel_arm_kind(OpT, LocMap, Vmap, Fr);
                                false -> f64
                            end,
                            Kf = case al_truthy(GprP) of
                                true -> xa_be_a64_sel_arm_kind(OpF, LocMap, Vmap, Fr);
                                false -> f64
                            end,
                            case (al_truthy(GprP) andalso (al_car(Kt) =:= mem) andalso (al_car(Kf) =:= mem)) of
                                true -> nil;
                                false -> case al_truthy(IsIcmp) of
                                    true -> [
                                        icmp,
                                        Op0,
                                        case al_truthy(GprP) of
                                            true -> Dg;
                                            false -> Dx
                                        end,
                                        Kt,
                                        Kf,
                                        OpT,
                                        OpF
                                    ];
                                    false -> Fargs = xa_air_inst_args(Ins0),
                                    HasPred = ((is_list(Fargs) andalso Fargs =/= []) andalso (xa_air_v_op_tag(al_car(Fargs)) =:= 'imm-sym')),
                                    Pred0 = case al_truthy(HasPred) of
                                        true -> string:lowercase(xa_air_v_op_arg1(al_car(Fargs)));
                                        false -> "eq"
                                    end,
                                    Pred = case (Pred0 =:= "==") of
                                        true -> "eq";
                                        false -> case (Pred0 =:= "!=") of
                                            true -> "une";
                                            false -> case (Pred0 =:= "<") of
                                                true -> "olt";
                                                false -> case (Pred0 =:= "<=") of
                                                    true -> "ole";
                                                    false -> case (Pred0 =:= ">") of
                                                        true -> "ogt";
                                                        false -> case (Pred0 =:= ">=") of
                                                            true -> "oge";
                                                            false -> Pred0
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end,
                                    Cc1 = xa_be_a64_fcmp_single_cc(Pred),
                                    case (Cc1 =:= nil orelse Cc1 =:= []) of
                                        true -> nil;
                                        false ->
                                            [
                                                fcmp,
                                                Cc1,
                                                case al_truthy(GprP) of
                                                    true -> Dg;
                                                    false -> Dx
                                                end,
                                                Kt,
                                                Kf,
                                                OpT,
                                                OpF
                                            ]
                                    end
                                end
                            end
                    end
            end
    end.

%% Lower a fused compare + `l.select` directly into flag-setting compare + branchless `cset`/`csinc`/`csinv`/`csel`/`fcsel-d`.
xa_be_a64_emit_fused_cmp_select(M, Ins0, AirFn, Ctx, St) ->
    Kind = al_nth(0, M),
    Dg = al_nth(2, M),
    Kt = al_nth(3, M),
    Kf = al_nth(4, M),
    OpT = al_nth(5, M),
    OpF = al_nth(6, M),
    DataMap = al_at(Ctx, 1),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    Fr = al_at(Ctx, 4),
    Valtbl = xa_air_fn_valtbl(AirFn),
    A0s = xa_air_inst_args(Ins0),
    Cres = case (Kind =:= icmp) of
        true ->
            xa_be_a64_emit_cmp_flags_cc(
                xa_be_a64_cmp_op_cc(al_nth(1, M)),
                nil,
                al_nth(0, A0s),
                al_nth(1, A0s),
                LocMap,
                Vmap,
                Fr,
                DataMap,
                St
            );
        false ->
            Fr0 = xa_be_a64_emit_fcmp_flags(A0s, Valtbl, LocMap, Vmap, Fr, DataMap, St),
            al_cons(al_nth(1, M), al_cdr(Fr0))
    end,
    EffCc = al_car(Cres),
    St1 = al_cdr(Cres),
    case (Kt =:= f64) of
        true -> xa_be_a64_emit_select_fcsel(Dg, EffCc, OpT, OpF, LocMap, Vmap, Fr, DataMap, St1);
        false -> xa_be_a64_emit_select_csel(Dg, EffCc, Kt, Kf, OpT, OpF, LocMap, Vmap, Fr, DataMap, St1)
    end.

%% Match 64-bit `l.shr`/`l.sar` by immediate `sh` feeding `l.and` with a low contiguous mask `((1 << w) - 1)` for 1-insn `ubfx`.
xa_be_a64_match_ubfx(Ins0, Ins1, UseCntM, LocMap, Vmap, Fr) ->
    case (not (al_truthy(begin
            O0 = al_str(xa_air_inst_op(Ins0)),
            ((O0 =:= "l.shr") orelse (O0 =:= "l.sar"))
        end) andalso
        (al_str(xa_air_inst_op(Ins1)) =:= "l.and"))) of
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
                    D0 = al_car(D0s),
                    D1 = al_car(D1s),
                    Vname = xa_air_v_dst_name(D0),
                    A0s = xa_air_inst_args(Ins0),
                    ShOp = al_nth(1, A0s),
                    case (not (al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(D0))) andalso
                        al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(D1))) andalso
                        (xa_be_a64_use_cnt_get(UseCntM, Vname) =:= 1) andalso
                        (xa_air_v_op_tag(ShOp) =:= 'imm-i') andalso
                        is_number(xa_air_v_op_arg1(ShOp)) andalso
                        (not is_float(xa_air_v_op_arg1(ShOp))))) of
                        true -> nil;
                        false ->
                            A1s = xa_air_inst_args(Ins1),
                            X0 = al_nth(0, A1s),
                            X1 = al_nth(1, A1s),
                            MOp = case ((xa_air_v_op_tag(X0) =:= var) andalso
                                (xa_air_v_op_arg1(X0) =:= Vname) andalso
                                (xa_air_v_op_tag(X1) =:= 'imm-i')) of
                                true -> X1;
                                false -> case ((xa_air_v_op_tag(X1) =:= var) andalso
                                    (xa_air_v_op_arg1(X1) =:= Vname) andalso
                                    (xa_air_v_op_tag(X0) =:= 'imm-i')) of
                                    true -> X0;
                                    false -> nil
                                end
                            end,
                            case ((MOp =:= nil orelse MOp =:= []) orelse
                                (not is_number(xa_air_v_op_arg1(MOp))) orelse
                                is_float(xa_air_v_op_arg1(MOp))) of
                                true -> nil;
                                false ->
                                    Bm = xa_be_a64_encode_bitmask(xa_air_v_op_arg1(MOp)),
                                    Sh = al_mod(xa_air_v_op_arg1(ShOp), 64),
                                    case ((not (Bm =:= nil orelse Bm =:= [])) andalso
                                        (al_nth(0, Bm) =:= 1) andalso
                                        (al_nth(1, Bm) =:= 0) andalso
                                        (al_wrap((Sh + al_nth(2, Bm))) =< 63)) of
                                        true ->
                                            [
                                                xa_be_a64_vreg_loc(xa_air_v_dst_name(D1), LocMap, Vmap, Fr),
                                                al_nth(0, A0s),
                                                Sh,
                                                al_wrap((Sh + al_nth(2, Bm)))
                                            ];
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

%% Logical unsigned right shift of a non-negative 64-bit integer `u` by `k` bits (fast fixnum path when `u` fits).
xa_be_a64_u64_shr(U, K) ->
    case (K =< 0) of
        true -> U;
        false -> case ((U >= 0) andalso (U =< 1152921504606846975)) of
            true -> (U bsr (K band 63));
            false -> xa_be_a64_u64_shr(al_div((U - al_mod(U, 2)), 2), al_wrap((K - 1)))
        end
    end.

%% Match 64-bit `l.and` with constant mask feeding `l.shr` by `sh` when `(mask >>> sh)` is a low contiguous bitmask (`ubfx`).
xa_be_a64_match_and_shr_ubfx(Ins0, Ins1, UseCntM, LocMap, Vmap, Fr) ->
    D0s = xa_air_inst_dsts(Ins0),
    D1s = xa_air_inst_dsts(Ins1),
    case (not ((is_list(D0s) andalso D0s =/= []) andalso
        al_null(al_cdr(D0s)) andalso
        (is_list(D1s) andalso D1s =/= []) andalso
        al_null(al_cdr(D1s)))) of
        true -> nil;
        false ->
            D0 = al_car(D0s),
            D1 = al_car(D1s),
            Vname = xa_air_v_dst_name(D0),
            A1s = xa_air_inst_args(Ins1),
            S0 = al_nth(0, A1s),
            ShOp = al_nth(1, A1s),
            case (not (al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(D0))) andalso
                al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(D1))) andalso
                (xa_be_a64_use_cnt_get(UseCntM, Vname) =:= 1) andalso
                (xa_air_v_op_tag(S0) =:= var) andalso
                (xa_air_v_op_arg1(S0) =:= Vname) andalso
                (xa_air_v_op_tag(ShOp) =:= 'imm-i') andalso
                is_number(xa_air_v_op_arg1(ShOp)) andalso
                (not is_float(xa_air_v_op_arg1(ShOp))))) of
                true -> nil;
                false ->
                    Sh = al_mod(xa_air_v_op_arg1(ShOp), 64),
                    A0s = xa_air_inst_args(Ins0),
                    X0 = al_nth(0, A0s),
                    X1 = al_nth(1, A0s),
                    M1P = ((xa_air_v_op_tag(X1) =:= 'imm-i') andalso
                        is_number(xa_air_v_op_arg1(X1)) andalso
                        (not is_float(xa_air_v_op_arg1(X1)))),
                    M0P = ((not al_truthy(M1P)) andalso
                        (xa_air_v_op_tag(X0) =:= 'imm-i') andalso
                        is_number(xa_air_v_op_arg1(X0)) andalso
                        (not is_float(xa_air_v_op_arg1(X0)))),
                    case ((Sh =:= 0) orelse (not (al_truthy(M1P) orelse al_truthy(M0P)))) of
                        true -> nil;
                        false ->
                            SrcOp = case al_truthy(M1P) of
                                true -> X0;
                                false -> X1
                            end,
                            RawM = xa_air_v_op_arg1(
                                case al_truthy(M1P) of
                                    true -> X1;
                                    false -> X0
                                end
                            ),
                            U = al_mod(RawM, 18446744073709551616),
                            Ms = xa_be_a64_u64_shr(U, Sh),
                            Bm = case (Ms =:= 0) of
                                true -> nil;
                                false -> xa_be_a64_encode_bitmask(Ms)
                            end,
                            case ((not (Bm =:= nil orelse Bm =:= [])) andalso
                                (al_nth(0, Bm) =:= 1) andalso
                                (al_nth(1, Bm) =:= 0) andalso
                                (al_wrap((Sh + al_nth(2, Bm))) =< 63)) of
                                true ->
                                    [
                                        ubfm,
                                        xa_be_a64_vreg_loc(xa_air_v_dst_name(D1), LocMap, Vmap, Fr),
                                        SrcOp,
                                        Sh,
                                        al_wrap((Sh + al_nth(2, Bm)))
                                    ];
                                false -> nil
                            end
                    end
            end
    end.

%% Match 64-bit `l.shl` by `k1` feeding `l.sar`/`l.shr` by `k2` (`1 <= k1 <= k2 <= 63`) for 1-insn `sbfx`/`ubfx`.
xa_be_a64_match_shl_rsh_bfx(Ins0, Ins1, Op1s, UseCntM, LocMap, Vmap, Fr) ->
    D0s = xa_air_inst_dsts(Ins0),
    D1s = xa_air_inst_dsts(Ins1),
    case (not ((is_list(D0s) andalso D0s =/= []) andalso
        al_null(al_cdr(D0s)) andalso
        (is_list(D1s) andalso D1s =/= []) andalso
        al_null(al_cdr(D1s)))) of
        true -> nil;
        false ->
            D0 = al_car(D0s),
            D1 = al_car(D1s),
            Vname = xa_air_v_dst_name(D0),
            A0s = xa_air_inst_args(Ins0),
            A1s = xa_air_inst_args(Ins1),
            K1Op = al_nth(1, A0s),
            S0 = al_nth(0, A1s),
            K2Op = al_nth(1, A1s),
            case (not (al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(D0))) andalso
                al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(D1))) andalso
                (xa_be_a64_use_cnt_get(UseCntM, Vname) =:= 1) andalso
                (xa_air_v_op_tag(S0) =:= var) andalso
                (xa_air_v_op_arg1(S0) =:= Vname) andalso
                (xa_air_v_op_tag(K1Op) =:= 'imm-i') andalso
                is_number(xa_air_v_op_arg1(K1Op)) andalso
                (not is_float(xa_air_v_op_arg1(K1Op))) andalso
                (xa_air_v_op_tag(K2Op) =:= 'imm-i') andalso
                is_number(xa_air_v_op_arg1(K2Op)) andalso
                (not is_float(xa_air_v_op_arg1(K2Op))))) of
                true -> nil;
                false ->
                    K1 = al_mod(xa_air_v_op_arg1(K1Op), 64),
                    K2 = al_mod(xa_air_v_op_arg1(K2Op), 64),
                    case ((K1 >= 1) andalso (K2 >= K1)) of
                        true ->
                            [
                                case ((Op1s =:= 'l.sar') orelse (Op1s =:= "l.sar")) of
                                    true -> sbfm;
                                    false -> ubfm
                                end,
                                xa_be_a64_vreg_loc(xa_air_v_dst_name(D1), LocMap, Vmap, Fr),
                                al_nth(0, A0s),
                                al_wrap((K2 - K1)),
                                al_wrap((63 - K1))
                            ];
                        false -> nil
                    end
            end
    end.

%% Lower a fused bitfield extract (`sbfm`/`ubfm`) directly into one ARMv8 `sbfx`/`ubfx` instruction.
xa_be_a64_emit_fused_bfx(M, Ctx, St) ->
    Op = al_nth(0, M),
    DstXloc = al_nth(1, M),
    SrcOp = al_nth(2, M),
    Immr = al_nth(3, M),
    Imms = al_nth(4, M),
    DataMap = al_at(Ctx, 1),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    Fr = al_at(Ctx, 4),
    Dg = xa_be_a64_op_gpr_id(DstXloc),
    Rd = case (Dg >= 0) of
        true -> Dg;
        false -> 16
    end,
    Sg = xa_be_a64_op_gpr_reg(SrcOp, LocMap, Vmap, Fr),
    Rs = case (Sg >= 0) of
        true -> Sg;
        false -> 16
    end,
    St1 = case (Sg >= 0) of
        true -> St;
        false -> xa_be_a64_load_op_gpr(SrcOp, 16, LocMap, Vmap, Fr, nil, DataMap, St)
    end,
    _Th1 = St1,
    _Th2 = xa_be_a64_emit([Op, Rd, Rs, Immr, Imms], _Th1),
    xa_be_a64_store_gpr(DstXloc, Rd, _Th2).

%% Lower a fused `l.shr` + low-bitmask `l.and` directly into a single ARMv8 `ubfx` (`ubfm`) instruction.
xa_be_a64_emit_fused_ubfx(M, Ctx, St) ->
    xa_be_a64_emit_fused_bfx(al_cons(ubfm, M), Ctx, St).

%% Return true when immediate `op` already encodes directly in one instruction for 64-bit ALU op `op1`.
xa_be_a64_alu_imm_1insn_p(Op1, Op) ->
    case (not ((xa_air_v_op_tag(Op) =:= 'imm-i') andalso
        is_number(xa_air_v_op_arg1(Op)) andalso
        (not is_float(xa_air_v_op_arg1(Op))))) of
        true -> nil;
        false ->
            V = xa_air_v_op_arg1(Op),
            case ((Op1 =:= "l.add") orelse (Op1 =:= "l.ptr.add") orelse (Op1 =:= "l.sub")) of
                true -> (((V >= -4095) andalso (V =< 4095)) orelse
                    ((V >= -16773120) andalso
                        (V =< 16773120) andalso
                        (al_mod(case (V < 0) of
                            true -> (0 - V);
                            false -> V
                        end, 4096) =:= 0)));
                false -> case ((Op1 =:= "l.and") orelse (Op1 =:= "l.or") orelse (Op1 =:= "l.xor")) of
                    true -> (not al_null(xa_be_a64_encode_bitmask(V)));
                    false -> nil
                end
            end
    end.

%% Match 64-bit constant shift (`l.shl`/`l.shr`/`l.sar`) feeding 64-bit `l.add`/`l.sub`/`l.and`/`l.or`/`l.xor`/`l.ptr.add`
%% whenever at least one operand is in a GPR and `other-op` is not already a 1-instruction immediate.
xa_be_a64_match_shift_alu(Ins0, Ins1, UseCntM, LocMap, Vmap, Fr) ->
    Op0 = al_str(xa_air_inst_op(Ins0)),
    case (not ((Op0 =:= "l.shl") orelse (Op0 =:= "l.shr") orelse (Op0 =:= "l.sar"))) of
        true -> nil;
        false ->
            Op1 = al_str(xa_air_inst_op(Ins1)),
            Mn = xa_be_a64_shifted_alu_op(Op1, Op0),
            D0s = xa_air_inst_dsts(Ins0),
            D1s = xa_air_inst_dsts(Ins1),
            case ((Mn =:= nil orelse Mn =:= []) orelse
                (not ((is_list(D0s) andalso D0s =/= []) andalso
                    al_null(al_cdr(D0s)) andalso
                    (is_list(D1s) andalso D1s =/= []) andalso
                    al_null(al_cdr(D1s))))) of
                true -> nil;
                false ->
                    D0 = al_car(D0s),
                    D1 = al_car(D1s),
                    Vname = xa_air_v_dst_name(D0),
                    A0s = xa_air_inst_args(Ins0),
                    ShOp = al_nth(1, A0s),
                    case (not (al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(D0))) andalso
                        al_truthy(xa_be_a64_ty64_p(xa_air_v_dst_type(D1))) andalso
                        (xa_be_a64_use_cnt_get(UseCntM, Vname) =:= 1) andalso
                        (xa_air_v_op_tag(ShOp) =:= 'imm-i') andalso
                        is_number(xa_air_v_op_arg1(ShOp)) andalso
                        (not is_float(xa_air_v_op_arg1(ShOp))))) of
                        true -> nil;
                        false ->
                            A1s = xa_air_inst_args(Ins1),
                            X0 = al_nth(0, A1s),
                            X1 = al_nth(1, A1s),
                            RhsMatch = ((xa_air_v_op_tag(X1) =:= var) andalso (xa_air_v_op_arg1(X1) =:= Vname)),
                            LhsMatch = ((not al_truthy(RhsMatch)) andalso
                                (not (Op1 =:= "l.sub")) andalso
                                (xa_air_v_op_tag(X0) =:= var) andalso
                                (xa_air_v_op_arg1(X0) =:= Vname)),
                            case (not (al_truthy(RhsMatch) orelse al_truthy(LhsMatch))) of
                                true -> nil;
                                false ->
                                    OtherOp = case al_truthy(RhsMatch) of
                                        true -> X0;
                                        false -> X1
                                    end,
                                    SrcOp = al_nth(0, A0s),
                                    Og = xa_be_a64_op_gpr_reg(OtherOp, LocMap, Vmap, Fr),
                                    Sg = xa_be_a64_op_gpr_reg(SrcOp, LocMap, Vmap, Fr),
                                    case (((Og < 0) andalso (Sg < 0)) orelse al_truthy(xa_be_a64_alu_imm_1insn_p(Op1, OtherOp))) of
                                        true -> nil;
                                        false ->
                                            [
                                                Mn,
                                                xa_be_a64_vreg_loc(xa_air_v_dst_name(D1), LocMap, Vmap, Fr),
                                                OtherOp,
                                                Og,
                                                SrcOp,
                                                Sg,
                                                al_mod(xa_air_v_op_arg1(ShOp), 64)
                                            ]
                                    end
                            end
                    end
            end
    end.

%% Lower a fused shift + ALU/logical pair into one AArch64 shifted-register instruction.
xa_be_a64_emit_fused_shift_alu(M, Ctx, St) ->
    Mn = al_nth(0, M),
    DstXloc = al_nth(1, M),
    OtherOp = al_nth(2, M),
    Og = al_nth(3, M),
    SrcOp = al_nth(4, M),
    Sg = al_nth(5, M),
    Cnt = al_nth(6, M),
    DataMap = al_at(Ctx, 1),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    Fr = al_at(Ctx, 4),
    Dg = xa_be_a64_op_gpr_id(DstXloc),
    Rd = case (Dg >= 0) of
        true -> Dg;
        false -> 16
    end,
    Rn = case (Og >= 0) of
        true -> Og;
        false -> 16
    end,
    Rm = case (Sg >= 0) of
        true -> Sg;
        false -> 16
    end,
    St1 = case (Og < 0) of
        true -> xa_be_a64_load_op_gpr(OtherOp, 16, LocMap, Vmap, Fr, nil, DataMap, St);
        false -> case (Sg < 0) of
            true -> xa_be_a64_load_op_gpr(SrcOp, 16, LocMap, Vmap, Fr, nil, DataMap, St);
            false -> St
        end
    end,
    _Th1 = St1,
    _Th2 = xa_be_a64_emit([Mn, Rd, Rn, Rm, Cnt], _Th1),
    xa_be_a64_store_gpr(DstXloc, Rd, _Th2).

%% Match 64-bit `l.mul` feeding 64-bit `l.add` or `l.sub` (as subtrahend) for single-instruction `madd`/`msub`.
xa_be_a64_match_mul_addsub(Ins0, Ins1, UseCntM, LocMap, Vmap, Fr) ->
    case (not (xa_be_a64_op_str(xa_air_inst_op(Ins0)) =:= "l.mul")) of
        true -> nil;
        false ->
            Op1 = xa_be_a64_op_str(xa_air_inst_op(Ins1)),
            IsAdd = (Op1 =:= "l.add"),
            IsSub = ((not al_truthy(IsAdd)) andalso (Op1 =:= "l.sub")),
            D0s = xa_air_inst_dsts(Ins0),
            D1s = xa_air_inst_dsts(Ins1),
            case (not ((al_truthy(IsAdd) orelse al_truthy(IsSub)) andalso
                (is_list(D0s) andalso D0s =/= []) andalso
                al_null(al_cdr(D0s)) andalso
                (is_list(D1s) andalso D1s =/= []) andalso
                al_null(al_cdr(D1s)))) of
                true -> nil;
                false ->
                    D0 = al_car(D0s),
                    D1 = al_car(D1s),
                    Pname = xa_air_v_dst_name(D0),
                    case (not ((xa_be_a64_op_str(xa_air_v_dst_type(D0)) =:= "i64") andalso
                        (xa_be_a64_op_str(xa_air_v_dst_type(D1)) =:= "i64") andalso
                        (xa_be_a64_use_cnt_get(UseCntM, Pname) =:= 1))) of
                        true -> nil;
                        false ->
                            A1s = xa_air_inst_args(Ins1),
                            X0 = al_nth(0, A1s),
                            X1 = al_nth(1, A1s),
                            RhsMatch = ((xa_air_v_op_tag(X1) =:= var) andalso (xa_air_v_op_arg1(X1) =:= Pname)),
                            LhsMatch = case al_truthy(IsAdd) of
                                true ->
                                    ((not al_truthy(RhsMatch)) andalso
                                        (xa_air_v_op_tag(X0) =:= var) andalso
                                        (xa_air_v_op_arg1(X0) =:= Pname));
                                false -> nil
                            end,
                            case (not (al_truthy(RhsMatch) orelse al_truthy(LhsMatch))) of
                                true -> nil;
                                false ->
                                    A0s = xa_air_inst_args(Ins0),
                                    OpA = al_nth(0, A0s),
                                    OpB = al_nth(1, A0s),
                                    OpC = case al_truthy(RhsMatch) of
                                        true -> X0;
                                        false -> X1
                                    end,
                                    Ag = xa_be_a64_op_gpr_reg(OpA, LocMap, Vmap, Fr),
                                    Bg = xa_be_a64_op_gpr_reg(OpB, LocMap, Vmap, Fr),
                                    Cg = xa_be_a64_op_gpr_reg(OpC, LocMap, Vmap, Fr),
                                    Ng = al_wrap((case (Ag >= 0) of
    true -> 1;
    false -> 0
end + al_wrap((case (Bg >= 0) of
    true -> 1;
    false -> 0
end + case (Cg >= 0) of
    true -> 1;
    false -> 0
end)))),
                                    case (Ng < 2) of
                                        true -> nil;
                                        false ->
                                            [
                                                case al_truthy(IsAdd) of
                                                    true -> madd;
                                                    false -> msub
                                                end,
                                                xa_be_a64_vreg_loc(xa_air_v_dst_name(D1), LocMap, Vmap, Fr),
                                                OpA,
                                                Ag,
                                                OpB,
                                                Bg,
                                                OpC,
                                                Cg
                                            ]
                                    end
                            end
                    end
            end
    end.

%% Lower a fused `l.mul` + `l.add`/`l.sub` pair into 1-insn `add-r-lsl`/`sub-r-lsl` (power-of-two factor) or `madd`/`msub`.
xa_be_a64_emit_fused_mul_addsub(M, Ctx, St) ->
    Mop = al_nth(0, M),
    DstXloc = al_nth(1, M),
    OpA = al_nth(2, M),
    Ag = al_nth(3, M),
    OpB = al_nth(4, M),
    Bg = al_nth(5, M),
    OpC = al_nth(6, M),
    Cg = al_nth(7, M),
    DataMap = al_at(Ctx, 1),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    Fr = al_at(Ctx, 4),
    Dg = xa_be_a64_op_gpr_id(DstXloc),
    Rd = case (Dg >= 0) of
        true -> Dg;
        false -> 16
    end,
    Kb = case ((Ag >= 0) andalso (Cg >= 0) andalso (xa_air_v_op_tag(OpB) =:= 'imm-i')) of
        true -> xa_be_a64_imm_pow2_k(xa_air_v_op_arg1(OpB));
        false -> -1
    end,
    Ka = case ((Kb < 0) andalso (Bg >= 0) andalso (Cg >= 0) andalso (xa_air_v_op_tag(OpA) =:= 'imm-i')) of
        true -> xa_be_a64_imm_pow2_k(xa_air_v_op_arg1(OpA));
        false -> -1
    end,
    case (Kb > 0) of
        true -> _Th1 = St,
        _Th2 = xa_be_a64_emit(
            [
                case (Mop =:= madd) of
                    true -> 'add-r-lsl';
                    false -> 'sub-r-lsl'
                end,
                Rd,
                Cg,
                Ag,
                Kb
            ],
            _Th1
        ),
        xa_be_a64_store_gpr(DstXloc, Rd, _Th2);
        false -> case (Ka > 0) of
            true -> _Th1_1 = St,
            _Th2_1 = xa_be_a64_emit(
                [
                    case (Mop =:= madd) of
                        true -> 'add-r-lsl';
                        false -> 'sub-r-lsl'
                    end,
                    Rd,
                    Cg,
                    Bg,
                    Ka
                ],
                _Th1_1
            ),
            xa_be_a64_store_gpr(DstXloc, Rd, _Th2_1);
            false -> Ra = case (Ag >= 0) of
                true -> Ag;
                false -> 16
            end,
            Rb = case (Bg >= 0) of
                true -> Bg;
                false -> 16
            end,
            Rc = case (Cg >= 0) of
                true -> Cg;
                false -> 16
            end,
            St1 = case (Ag < 0) of
                true -> xa_be_a64_load_op_gpr(OpA, 16, LocMap, Vmap, Fr, nil, DataMap, St);
                false -> case (Bg < 0) of
                    true -> xa_be_a64_load_op_gpr(OpB, 16, LocMap, Vmap, Fr, nil, DataMap, St);
                    false -> case (Cg < 0) of
                        true -> xa_be_a64_load_op_gpr(OpC, 16, LocMap, Vmap, Fr, nil, DataMap, St);
                        false -> St
                    end
                end
            end,
            _Th1_2 = St1,
            _Th2_2 = xa_be_a64_emit([Mop, Rd, Ra, Rb, Rc], _Th1_2),
            xa_be_a64_store_gpr(DstXloc, Rd, _Th2_2)
        end
    end.

%% Per-instruction entry of the block lowering loop: the 3-instruction 64-bit rotate idiom first
%% (`xa-be-a64-try-rotate`), then the 2-instruction isel fusions of `xa-be-a64-lower-blk-insts-fuse`.
% local
xa_be_a64_lower_blk_insts_op(Insts, I, N, Bstart, AirFn, Ctx, St0, Ins, Op0, C0) ->
    St = xa_be_a64_ev_mark(Ctx, I, xa_dws_x64_ckpt_at(Insts, I, St0)),
    Rot = case ((C0 =:= 108) andalso (al_len(Op0) > 2) andalso (al_at(Op0, 2) =:= 115)) of
        true -> xa_be_a64_try_rotate(Insts, I, N, AirFn, Ctx, St);
        false -> nil
    end,
    case (Rot =:= nil orelse Rot =:= []) of
        true -> xa_be_a64_lower_blk_insts_fuse(Insts, I, N, Bstart, AirFn, Ctx, St, Ins, Op0, C0);
        false -> xa_be_a64_lower_blk_insts(Insts, al_wrap((I + 3)), N, Bstart, AirFn, Ctx, Rot)
    end.

%% Sequentially lower a block's non-fused instructions, decoding each opcode string once and gating 2-op isel fusions on leading bytes.
% local
xa_be_a64_lower_blk_insts_fuse(Insts, I, N, Bstart, AirFn, Ctx, St, Ins, Op0, C0) ->
    case (I >= N) of
        true -> St;
        false -> case (al_wrap((I + 1)) < N) of
            true -> Ins1 = xa_air_v_inst_at(Insts, al_wrap((I + 1))),
            Op1 = xa_be_a64_op_str(xa_air_inst_op(Ins1)),
            C01 = case (al_len(Op1) > 0) of
                true -> al_at(Op1, 0);
                false -> 0
            end,
            case ((C0 =:= 108) andalso (C01 =:= 108)) of
                true ->
                    C20 = case (al_len(Op0) > 2) of
                        true -> al_at(Op0, 2);
                        false -> 0
                    end,
                    C21 = case (al_len(Op1) > 2) of
                        true -> al_at(Op1, 2);
                        false -> 0
                    end,
                    UseCntM = al_at(Ctx, 8),
                    LocMap = al_at(Ctx, 2),
                    Vmap = al_at(Ctx, 3),
                    Fr = al_at(Ctx, 4),
                    case ((((C21 =:= 122) andalso (Op1 =:= "l.zext")) orelse ((C21 =:= 115) andalso (Op1 =:= "l.sext"))) andalso
                        (C20 =:= 108) andalso
                        ((Op0 =:= "l.load") orelse
                            (Op0 =:= "l.load.imm") orelse
                            (Op0 =:= "l.load.vol") orelse
                            (Op0 =:= "l.load.acq") orelse
                            (Op0 =:= "l.load.sc") orelse
                            (Op0 =:= "l.loadx")) andalso
                        (not al_null(xa_be_a64_fusible_load_ext_kind(Ins, Ins1, UseCntM)))) of
                        true -> ZextP = (Op1 =:= "l.zext"),
                        Zd0 = al_car(xa_air_inst_dsts(Ins1)),
                        Zd0Xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(Zd0), LocMap, Vmap, Fr),
                        Dty0 = xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins))),
                        St1 = case (Op0 =:= "l.loadx") of
                            true ->
                                xa_be_a64_emit_loadx_ex(
                                    Zd0Xloc,
                                    xa_air_inst_args(Ins),
                                    Dty0,
                                    ZextP,
                                    LocMap,
                                    Vmap,
                                    Fr,
                                    al_at(Ctx, 1),
                                    St
                                );
                            false ->
                                xa_be_a64_emit_load_ex(
                                    Zd0Xloc,
                                    xa_air_inst_args(Ins),
                                    Dty0,
                                    ((Op0 =:= "l.load.acq") orelse (Op0 =:= "l.load.sc")),
                                    ZextP,
                                    LocMap,
                                    Vmap,
                                    Fr,
                                    al_at(Ctx, 1),
                                    St
                                )
                        end,
                        xa_be_a64_lower_blk_insts(Insts, al_wrap((I + 2)), N, Bstart, AirFn, Ctx, St1);
                        false -> case ((C21 =:= 115) andalso (Op1 =:= "l.select")) of
                            true -> CsM = xa_be_a64_match_cmp_select(Ins, Ins1, UseCntM, LocMap, Vmap, Fr),
                            case (not (CsM =:= nil orelse CsM =:= [])) of
                                true ->
                                    xa_be_a64_lower_blk_insts(
                                        Insts,
                                        al_wrap((I + 2)),
                                        N,
                                        Bstart,
                                        AirFn,
                                        Ctx,
                                        xa_be_a64_emit_fused_cmp_select(CsM, Ins, AirFn, Ctx, St)
                                    );
                                false ->
                                    Ipos = al_wrap((Bstart + al_wrap((2 * al_wrap((I + 1)))))),
                                    St1_1 = xa_be_a64_lower_inst_op(Ins, Ipos, AirFn, Ctx, St, Op0, C0),
                                    xa_be_a64_lower_blk_insts_op(Insts, al_wrap((I + 1)), N, Bstart, AirFn, Ctx, St1_1, Ins1, Op1, C01)
                            end;
                            false -> case ((C20 =:= 97) andalso (C21 =:= 115) andalso (Op0 =:= "l.and") andalso (Op1 =:= "l.shr")) of
                                true -> BfM = xa_be_a64_match_and_shr_ubfx(Ins, Ins1, UseCntM, LocMap, Vmap, Fr),
                                case (not (BfM =:= nil orelse BfM =:= [])) of
                                    true ->
                                        xa_be_a64_lower_blk_insts(
                                            Insts,
                                            al_wrap((I + 2)),
                                            N,
                                            Bstart,
                                            AirFn,
                                            Ctx,
                                            xa_be_a64_emit_fused_bfx(BfM, Ctx, St)
                                        );
                                    false ->
                                        Ipos_1 = al_wrap((Bstart + al_wrap((2 * al_wrap((I + 1)))))),
                                        St1_2 = xa_be_a64_lower_inst_op(Ins, Ipos_1, AirFn, Ctx, St, Op0, C0),
                                        xa_be_a64_lower_blk_insts_op(Insts, al_wrap((I + 1)), N, Bstart, AirFn, Ctx, St1_2, Ins1, Op1, C01)
                                end;
                                false -> case ((C20 =:= 115) andalso
                                    (C21 =:= 115) andalso
                                    (Op0 =:= "l.shl") andalso
                                    ((Op1 =:= "l.sar") orelse (Op1 =:= "l.shr"))) of
                                    true -> BfM_1 = xa_be_a64_match_shl_rsh_bfx(Ins, Ins1, Op1, UseCntM, LocMap, Vmap, Fr),
                                    case (not (BfM_1 =:= nil orelse BfM_1 =:= [])) of
                                        true ->
                                            xa_be_a64_lower_blk_insts(
                                                Insts,
                                                al_wrap((I + 2)),
                                                N,
                                                Bstart,
                                                AirFn,
                                                Ctx,
                                                xa_be_a64_emit_fused_bfx(BfM_1, Ctx, St)
                                            );
                                        false ->
                                            Ipos_2 = al_wrap((Bstart + al_wrap((2 * al_wrap((I + 1)))))),
                                            St1_3 = xa_be_a64_lower_inst_op(Ins, Ipos_2, AirFn, Ctx, St, Op0, C0),
                                            xa_be_a64_lower_blk_insts_op(Insts, al_wrap((I + 1)), N, Bstart, AirFn, Ctx, St1_3, Ins1, Op1, C01)
                                    end;
                                    false -> case ((C20 =:= 115) andalso
                                        (C21 =:= 97) andalso
                                        ((Op0 =:= "l.shr") orelse (Op0 =:= "l.sar")) andalso
                                        (Op1 =:= "l.and")) of
                                        true -> UbM = xa_be_a64_match_ubfx(Ins, Ins1, UseCntM, LocMap, Vmap, Fr),
                                        case (not (UbM =:= nil orelse UbM =:= [])) of
                                            true ->
                                                xa_be_a64_lower_blk_insts(
                                                    Insts,
                                                    al_wrap((I + 2)),
                                                    N,
                                                    Bstart,
                                                    AirFn,
                                                    Ctx,
                                                    xa_be_a64_emit_fused_ubfx(UbM, Ctx, St)
                                                );
                                            false ->
                                                SaM = xa_be_a64_match_shift_alu(Ins, Ins1, UseCntM, LocMap, Vmap, Fr),
                                                case (not (SaM =:= nil orelse SaM =:= [])) of
                                                    true ->
                                                        xa_be_a64_lower_blk_insts(
                                                            Insts,
                                                            al_wrap((I + 2)),
                                                            N,
                                                            Bstart,
                                                            AirFn,
                                                            Ctx,
                                                            xa_be_a64_emit_fused_shift_alu(SaM, Ctx, St)
                                                        );
                                                    false ->
                                                        Ipos_3 = al_wrap((Bstart + al_wrap((2 * al_wrap((I + 1)))))),
                                                        St1_4 = xa_be_a64_lower_inst_op(Ins, Ipos_3, AirFn, Ctx, St, Op0, C0),
                                                        xa_be_a64_lower_blk_insts_op(Insts, al_wrap((I + 1)), N, Bstart, AirFn, Ctx, St1_4, Ins1, Op1, C01)
                                                end
                                        end;
                                        false -> case ((C20 =:= 115) andalso
                                            ((Op0 =:= "l.shl") orelse (Op0 =:= "l.shr") orelse (Op0 =:= "l.sar")) andalso
                                            ((Op1 =:= "l.add") orelse
                                                (Op1 =:= "l.ptr.add") orelse
                                                (Op1 =:= "l.sub") orelse
                                                (Op1 =:= "l.and") orelse
                                                (Op1 =:= "l.or") orelse
                                                (Op1 =:= "l.xor"))) of
                                            true -> SaM_1 = xa_be_a64_match_shift_alu(Ins, Ins1, UseCntM, LocMap, Vmap, Fr),
                                            case (not (SaM_1 =:= nil orelse SaM_1 =:= [])) of
                                                true ->
                                                    xa_be_a64_lower_blk_insts(
                                                        Insts,
                                                        al_wrap((I + 2)),
                                                        N,
                                                        Bstart,
                                                        AirFn,
                                                        Ctx,
                                                        xa_be_a64_emit_fused_shift_alu(SaM_1, Ctx, St)
                                                    );
                                                false ->
                                                    Ipos_4 = al_wrap((Bstart + al_wrap((2 * al_wrap((I + 1)))))),
                                                    St1_5 = xa_be_a64_lower_inst_op(Ins, Ipos_4, AirFn, Ctx, St, Op0, C0),
                                                    xa_be_a64_lower_blk_insts_op(Insts, al_wrap((I + 1)), N, Bstart, AirFn, Ctx, St1_5, Ins1, Op1, C01)
                                            end;
                                            false -> case ((C20 =:= 109) andalso (Op0 =:= "l.mul") andalso ((Op1 =:= "l.add") orelse (Op1 =:= "l.sub"))) of
                                                true -> MaM = xa_be_a64_match_mul_addsub(Ins, Ins1, UseCntM, LocMap, Vmap, Fr),
                                                case (not (MaM =:= nil orelse MaM =:= [])) of
                                                    true ->
                                                        xa_be_a64_lower_blk_insts(
                                                            Insts,
                                                            al_wrap((I + 2)),
                                                            N,
                                                            Bstart,
                                                            AirFn,
                                                            Ctx,
                                                            xa_be_a64_emit_fused_mul_addsub(MaM, Ctx, St)
                                                        );
                                                    false ->
                                                        Ipos_5 = al_wrap((Bstart + al_wrap((2 * al_wrap((I + 1)))))),
                                                        St1_6 = xa_be_a64_lower_inst_op(Ins, Ipos_5, AirFn, Ctx, St, Op0, C0),
                                                        xa_be_a64_lower_blk_insts_op(Insts, al_wrap((I + 1)), N, Bstart, AirFn, Ctx, St1_6, Ins1, Op1, C01)
                                                end;
                                                false -> Ipos_6 = al_wrap((Bstart + al_wrap((2 * al_wrap((I + 1)))))),
                                                St1_7 = xa_be_a64_lower_inst_op(Ins, Ipos_6, AirFn, Ctx, St, Op0, C0),
                                                xa_be_a64_lower_blk_insts_op(Insts, al_wrap((I + 1)), N, Bstart, AirFn, Ctx, St1_7, Ins1, Op1, C01)
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end;
                false ->
                    Ipos_7 = al_wrap((Bstart + al_wrap((2 * al_wrap((I + 1)))))),
                    St1_8 = xa_be_a64_lower_inst_op(Ins, Ipos_7, AirFn, Ctx, St, Op0, C0),
                    xa_be_a64_lower_blk_insts_op(Insts, al_wrap((I + 1)), N, Bstart, AirFn, Ctx, St1_8, Ins1, Op1, C01)
            end;
            false -> Ipos_8 = al_wrap((Bstart + al_wrap((2 * al_wrap((I + 1)))))),
            xa_be_a64_lower_inst_op(Ins, Ipos_8, AirFn, Ctx, St, Op0, C0)
        end
    end.

%% Sequentially lower a block's non-fused instructions, gating 2-op isel fusions in O(1) on opcode strings.
xa_be_a64_lower_blk_insts(Insts, I, N, Bstart, AirFn, Ctx, St) ->
    case (I >= N) of
        true -> St;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op0 = xa_be_a64_op_str(xa_air_inst_op(Ins)),
            C0 = case (al_len(Op0) > 0) of
                true -> al_at(Op0, 0);
                false -> 0
            end,
            xa_be_a64_lower_blk_insts_op(Insts, I, N, Bstart, AirFn, Ctx, St, Ins, Op0, C0)
    end.

%% Lower the 64-bit rotate idiom at index i (`xa-air-rotl-match`, both shift halves used only by the combine) as
%% one `ror xd, xn, #(64-k)` (EXTR) from x's register into the destination's (x16 when spilled). Returns the new
%% state, or nil. Writing d two instructions early is safe: only x and the dead halves end their lives in the window.
xa_be_a64_try_rotate(Insts, I, N, AirFn, Ctx, St) ->
    M = xa_air_rotl_match(Insts, I, N, xa_air_fn_valtbl(AirFn)),
    case ((M =:= nil orelse M =:= []) orelse
        (not (xa_be_a64_use_cnt_get(al_at(Ctx, 8), al_nth(3, M)) =:= 1)) orelse
        (not (xa_be_a64_use_cnt_get(al_at(Ctx, 8), al_nth(4, M)) =:= 1))) of
        true -> nil;
        false ->
            LocMap = al_at(Ctx, 2),
            Vmap = al_at(Ctx, 3),
            Fr = al_at(Ctx, 4),
            DXloc = xa_be_a64_vreg_loc(al_nth(2, M), LocMap, Vmap, Fr),
            Dg = xa_be_a64_op_gpr_id(DXloc),
            Rd = case (Dg >= 0) of
                true -> Dg;
                false -> 16
            end,
            Xg = xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(al_car(M), LocMap, Vmap, Fr)),
            Rn = case (Xg >= 0) of
                true -> Xg;
                false -> Rd
            end,
            St1 = case (Xg >= 0) of
                true -> St;
                false -> xa_be_a64_load_op_gpr([var, al_car(M)], Rd, LocMap, Vmap, Fr, nil, al_at(Ctx, 1), St)
            end,
            _Th1 = St1,
            _Th2 = xa_be_a64_emit(['ror-i64', Rd, Rn, al_wrap((64 - al_nth(1, M)))], _Th1),
            xa_be_a64_store_gpr(DXloc, Rd, _Th2)
    end.

%% Single-dispatch branch-fusion classifier checking `last-ins` and `br-cond-only-in-term-p` at most once per `br` block.
%% Returns `(cons 'tbz m)`, `(cons 'tst m)`, `(cons 'shc m)`, `'fuse`, or `nil`.
% local
xa_be_a64_match_br_fusion(Insts, Ni, Term, UseCntM, AirFn, Ctx, FromBjoinP) ->
    Targs = xa_air_term_args(Term),
    case ((Targs =:= nil orelse Targs =:= []) orelse (not (xa_air_v_op_tag(al_car(Targs)) =:= var))) of
        true -> nil;
        false ->
            Cname = xa_air_v_op_arg1(al_car(Targs)),
            LastIns = xa_air_v_inst_at(Insts, al_wrap((Ni - 1))),
            Lop = xa_be_a64_op_str(xa_air_inst_op(LastIns)),
            Ldsts = xa_air_inst_dsts(LastIns),
            case (al_truthy(xa_be_a64_cmp_op_p(Lop)) orelse (Lop =:= "l.fcmp")) of
                true -> case (not ((is_list(Ldsts) andalso Ldsts =/= []) andalso
                    al_null(al_cdr(Ldsts)) andalso
                    (xa_air_v_dst_name(al_car(Ldsts)) =:= Cname) andalso
                    al_truthy(xa_be_a64_br_cond_only_in_term_p(Cname, Targs, UseCntM, AirFn, al_at(Ctx, 7), FromBjoinP)))) of
                    true -> nil;
                    false -> case ((Ni < 2) orelse (Lop =:= "l.fcmp")) of
                        true -> fuse;
                        false -> PrevIns = xa_air_v_inst_at(Insts, al_wrap((Ni - 2))),
                        Pop = xa_be_a64_op_str(xa_air_inst_op(PrevIns)),
                        case ((Pop =:= "l.and") andalso ((Lop =:= "l.eq") orelse (Lop =:= "l.ne"))) of
                            true -> TbzM = xa_be_a64_match_tbz_br_ex(Insts, Ni, Term, UseCntM, AirFn, al_at(Ctx, 7), FromBjoinP),
                            case (not (TbzM =:= nil orelse TbzM =:= [])) of
                                true -> al_cons(tbz, TbzM);
                                false ->
                                    TstM = xa_be_a64_match_tst_br_ex(Insts, Ni, Term, UseCntM, Ctx, AirFn, FromBjoinP),
                                    case (not (TstM =:= nil orelse TstM =:= [])) of
                                        true -> al_cons(tst, TstM);
                                        false -> fuse
                                    end
                            end;
                            false -> case ((Pop =:= "l.shl") orelse (Pop =:= "l.shr") orelse (Pop =:= "l.sar")) of
                                true -> ShcM = xa_be_a64_match_shift_cmp_br_ex(Insts, Ni, Term, UseCntM, Ctx, AirFn, FromBjoinP),
                                case (not (ShcM =:= nil orelse ShcM =:= [])) of
                                    true -> al_cons(shc, ShcM);
                                    false -> fuse
                                end;
                                false -> fuse
                            end
                        end
                    end
                end;
                false -> case ((Lop =:= "l.add.ovf") orelse
                    (Lop =:= "l.sub.ovf") orelse
                    (Lop =:= "l.mul.ovf") orelse
                    (Lop =:= "l.add.c") orelse
                    (Lop =:= "l.sub.c")) of
                    true -> case ((is_list(Ldsts) andalso Ldsts =/= []) andalso
                        al_pairp(al_cdr(Ldsts)) andalso
                        (xa_air_v_dst_name(al_nth(1, Ldsts)) =:= Cname) andalso
                        al_truthy(xa_be_a64_br_cond_only_in_term_p(Cname, Targs, UseCntM, AirFn, al_at(Ctx, 7), FromBjoinP))) of
                        true -> fuse;
                        false -> nil
                    end;
                    false -> nil
                end
            end
    end.

%% Emit all blocks in hot-before-cold order with sandbox loop-header fuel checks, handler entries, and branch fusion.
xa_be_a64_lower_blks_loop(Ord, AirFn, Ctx, St) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> St;
        false ->
            Bid = al_car(Ord),
            NextBid = case al_pairp(al_cdr(Ord)) of
                true -> al_car(al_cdr(Ord));
                false -> nil
            end,
            Blk = xa_air_v_blk_at(xa_air_fn_blocks(AirFn), Bid),
            Blbl = xa_be_a64_block_label(al_at(Ctx, 6), Bid),
            Ivinfo = xa_air_ra_res_ivinfo(al_at(Ctx, 5)),
            Bsh = maps:get(Bid, xa_air_ra_ivinfo_blk_spans(Ivinfo), nil),
            Bstart = case (Bsh =:= nil orelse Bsh =:= []) of
                true -> 0;
                false -> al_car(Bsh)
            end,
            St0 = xa_be_a64_emit([lbl, Blbl], xa_be_a64_ev_mark(Ctx, al_wrap((-1 - Bid)), St)),
            Jmap = case (al_len(Ctx) > 11) of
                true -> al_at(Ctx, 11);
                false -> nil
            end,
            Jlbl = case (Jmap =:= nil orelse Jmap =:= []) of
                true -> nil;
                false -> maps:get(Bid, Jmap, nil)
            end,
            St0a = case (Jlbl =:= nil orelse Jlbl =:= []) of
                true -> St0;
                false -> xa_be_a64_emit([lbl, Jlbl], St0)
            end,
            Battrs = xa_air_blk_attrs(Blk),
            LhTickP = case al_truthy(xa_cmod_sandbox_p(al_nth(2, St0a))) of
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
                true -> xa_be_a64_emit_sb_fuel(St0a);
                false -> St0a
            end,
            HandlerP = case (is_list(Battrs) andalso Battrs =/= []) of
                true ->
                    xa_air_v_has_attr_p(Battrs, "handler");
                false -> nil
            end,
            St1 = case al_truthy(HandlerP) of
                true -> xa_be_a64_emit_handler_entry(Blk, Ctx, St0b);
                false -> St0b
            end,
            Insts = xa_air_blk_insts(Blk),
            Ni = xa_air_v_ninsts(Insts),
            OrigTerm = xa_air_blk_term(Blk),
            BjoinM = al_at(Ctx, 9),
            Term = case (BjoinM =:= nil orelse BjoinM =:= []) of
                true -> OrigTerm;
                false -> xa_be_a64_norm_term_bjoin(OrigTerm, BjoinM)
            end,
            FromBjoinP = (not (Term =:= OrigTerm)),
            Bfus = case ((Ni > 0) andalso
                (not (Term =:= nil orelse Term =:= [])) andalso
                (xa_be_a64_op_str(xa_air_term_op(Term)) =:= "br")) of
                true -> xa_be_a64_match_br_fusion(Insts, Ni, Term, al_at(Ctx, 8), AirFn, Ctx, FromBjoinP);
                false -> nil
            end,
            EmitN = case (is_list(Bfus) andalso Bfus =/= []) of
                true -> al_wrap((Ni - 2));
                false -> case (Bfus =:= fuse) of
                    true -> al_wrap((Ni - 1));
                    false -> Ni
                end
            end,
            St2 = xa_be_a64_ev_mark(
                Ctx,
                Ni,
                xa_dws_a64_ckpt_end(
                    Insts,
                    EmitN,
                    Term,
                    xa_be_a64_lower_blk_insts(Insts, 0, EmitN, Bstart, AirFn, Ctx, St1)
                )
            ),
            St3 = case (is_list(Bfus) andalso Bfus =/= []) of
                true -> Fk = al_car(Bfus),
                Fm = al_cdr(Bfus),
                case (Fk =:= tbz) of
                    true -> xa_be_a64_lower_tbz_br(
                        al_nth(0, Fm),
                        al_nth(1, Fm),
                        al_nth(2, Fm),
                        Bid,
                        Term,
                        NextBid,
                        AirFn,
                        Ctx,
                        St2
                    );
                    false -> case (Fk =:= tst) of
                        true -> xa_be_a64_lower_tst_br(Fm, Bid, Term, NextBid, AirFn, Ctx, St2);
                        false -> xa_be_a64_lower_shift_cmp_br(Fm, Bid, Term, NextBid, AirFn, Ctx, St2)
                    end
                end;
                false -> case (Bfus =:= fuse) of
                    true -> xa_be_a64_lower_fused_br(
                        Bid,
                        xa_air_v_inst_at(Insts, al_wrap((Ni - 1))),
                        Term,
                        NextBid,
                        AirFn,
                        Ctx,
                        St2
                    );
                    false -> xa_be_a64_lower_term(Bid, Term, NextBid, AirFn, Ctx, St2)
                end
            end,
            xa_be_a64_lower_blks_loop(al_cdr(Ord), AirFn, Ctx, St3)
    end.

%% `st` with the evidence marker `(air-mark k)` on both code streams when `ctx` records AIR emission ranges for the
%% dump evidence (slot 15): `k >= 0` opens instruction `k` of the current block (the terminator is `k = ninsts`),
%% `k < 0` opens block `-1 - k`. xa-be-a64-ev-strip removes every marker before the post-emission passes.
xa_be_a64_ev_mark(Ctx, K, St) ->
    case ((al_len(Ctx) > 15) andalso (not al_null(al_at(Ctx, 15)))) of
        true ->
            M = ['air-mark', K],
            [al_cons(M, al_car(St)) | al_cons(al_cons(M, al_car(al_cdr(St))), al_cdr(al_cdr(St)))];
        false -> St
    end.

%% Defer non-entry `cold` blocks after hot blocks to improve I-cache locality and keep branches short.
xa_be_a64_partition_cold_order_ex(Ord, Blks, BjoinM, HotAcc, ColdAcc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> xa_append_fast(lists:reverse(HotAcc), lists:reverse(ColdAcc));
        false ->
            Bid = al_car(Ord),
            Blk = xa_air_v_blk_at(Blks, Bid),
            Top = xa_air_inst_op(xa_air_blk_term(Blk)),
            ColdP = case (not (Bid =:= 0)) of
                true ->
                    case case al_pairp(xa_air_blk_attrs(Blk)) of
                        true ->
                            xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold");
                        false -> nil
                    end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            ((Top =:= trap) orelse
                                (Top =:= "trap") orelse
                                (Top =:= unreachable) orelse
                                (Top =:= "unreachable") orelse
                                ((not (BjoinM =:= nil orelse BjoinM =:= [])) andalso maps:is_key(xa_air_blk_name(Blk), BjoinM)))
                    end;
                false -> nil
            end,
            case al_truthy(ColdP) of
                true -> xa_be_a64_partition_cold_order_ex(al_cdr(Ord), Blks, BjoinM, HotAcc, al_cons(Bid, ColdAcc));
                false -> xa_be_a64_partition_cold_order_ex(al_cdr(Ord), Blks, BjoinM, al_cons(Bid, HotAcc), ColdAcc)
            end
    end.

%% Partition RA block order with cold blocks deferred and no boolean-join cold overrides.
xa_be_a64_partition_cold_order(Ord, Blks, HotAcc, ColdAcc) ->
    xa_be_a64_partition_cold_order_ex(Ord, Blks, nil, HotAcc, ColdAcc).

%% Reserve one contiguous integer label range for `n` blocks, avoiding `n` HAMT insertions.
xa_be_a64_reserve_blk_lbls(N, Cmod) ->
    Rest = al_cdr(Cmod),
    Ids = al_cdr(Rest),
    Base = al_car(Ids),
    [Base | [al_car(Cmod) | [al_car(Rest) | al_cons(al_wrap((Base + N)), al_cdr(Ids))]]].

%% Resolve a block id by addition on the contiguous native path, falling back to map lookup for direct fixtures.
xa_be_a64_block_label(Labels, Bid) ->
    case is_number(Labels) of
        true ->
            case (Bid =:= nil orelse Bid =:= []) of
                true -> nil;
                false -> al_wrap((Labels + Bid))
            end;
        false -> maps:get(Bid, Labels, nil)
    end.

%% Pre-allocate a unique local label for every block id in the function.
xa_be_a64_alloc_blk_lbls(I, N, LblMap, Cmod) ->
    case (I >= N) of
        true -> al_cons(LblMap, Cmod);
        false ->
            Lp = xa_cmod_label(".Lb_", Cmod),
            xa_be_a64_alloc_blk_lbls(al_wrap((I + 1)), N, al_put(LblMap, I, al_car(Lp)), al_cdr(Lp))
    end.

%% Check that an IR immediate operand is an exact fixnum (rejecting floats and out-of-range BigInts).
xa_be_a64_chk_fx_p(X) ->
    case is_number(X) of
        true ->
            case (not is_float(X)) of true -> xa_be_a64_fixnum_fits(X); false -> nil end;
        false -> nil
    end.

%% Validate that an IR register operand is an integer in 0..31.
xa_be_a64_chk_reg31_p(R) ->
    case al_truthy(xa_be_a64_chk_fx_p(R)) of true -> ((R >= 0) andalso (R =< 31)); false -> nil end.

%% Validate that an IR GPR operand is in 0..30 (rejecting SP/XZR=31 where disallowed, e.g. `cbz`/`tbz`).
xa_be_a64_chk_gpr30_p(R) ->
    case al_truthy(xa_be_a64_chk_fx_p(R)) of true -> ((R >= 0) andalso (R =< 30)); false -> nil end.

%% Validate that a condition code string is a legal ARMv8 condition mnemonic.
xa_be_a64_chk_cc_p(Cc) ->
    (is_list(Cc) andalso
        ((Cc =:= "eq") orelse
            (Cc =:= "e") orelse
            (Cc =:= "ne") orelse
            (Cc =:= "cs") orelse
            (Cc =:= "hs") orelse
            (Cc =:= "ae") orelse
            (Cc =:= "cc") orelse
            (Cc =:= "lo") orelse
            (Cc =:= "b") orelse
            (Cc =:= "mi") orelse
            (Cc =:= "s") orelse
            (Cc =:= "pl") orelse
            (Cc =:= "ns") orelse
            (Cc =:= "vs") orelse
            (Cc =:= "o") orelse
            (Cc =:= "vc") orelse
            (Cc =:= "no") orelse
            (Cc =:= "hi") orelse
            (Cc =:= "a") orelse
            (Cc =:= "ls") orelse
            (Cc =:= "be") orelse
            (Cc =:= "ge") orelse
            (Cc =:= "lt") orelse
            (Cc =:= "l") orelse
            (Cc =:= "gt") orelse
            (Cc =:= "g") orelse
            (Cc =:= "le") orelse
            (Cc =:= "al"))).

%% Validate one emitted AArch64 IR instruction's mnemonic, register ranges, immediate widths,
%% scaled alignment, and ARMv8 constraints (such as `stlxr` status reg != value/base reg).
xa_be_a64_chk_one_inst(Ins, Idx, Errs) ->
    case (not (is_list(Ins) andalso Ins =/= [])) of
        true -> al_cons(("non-pair A64 IR instruction at #" ++ al_str(Idx)), Errs);
        false ->
            Op = al_car(Ins),
            case Op of
                lbl -> case al_null(al_nth(1, Ins)) of
                    true -> al_cons(("missing label name at #" ++ al_str(Idx)), Errs);
                    false -> Errs
                end;
                AlCase_1 when AlCase_1 =:= movz; AlCase_1 =:= movk; AlCase_1 =:= movn -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
                    al_truthy(xa_be_a64_chk_fx_p(al_nth(2, Ins))) andalso
                    (al_nth(2, Ins) >= 0) andalso
                    (al_nth(2, Ins) =< 65535) andalso
                    al_truthy(xa_be_a64_chk_fx_p(al_nth(3, Ins))) andalso
                    (al_nth(3, Ins) >= 0) andalso
                    (al_nth(3, Ins) =< 3)) of
                    true -> Errs;
                    false -> al_cons(("invalid movw operand at #" ++ al_str(Idx)), Errs)
                end;
                AlCase_2 when AlCase_2 =:= 'mov-rr'; AlCase_2 =:= 'mvn-r'; AlCase_2 =:= 'neg-r'; AlCase_2 =:= clz; AlCase_2 =:= rbit; AlCase_2 =:= rev; AlCase_2 =:= rev32; AlCase_2 =:= 'fsqrt-d'; AlCase_2 =:= 'frintm-d'; AlCase_2 =:= 'frintp-d'; AlCase_2 =:= 'frintz-d'; AlCase_2 =:= 'fmov-dd'; AlCase_2 =:= 'fmov-dx'; AlCase_2 =:= 'fmov-xd'; AlCase_2 =:= 'scvtf-dx'; AlCase_2 =:= 'fcvtzs-xd'; AlCase_2 =:= 'fsqrt-s'; AlCase_2 =:= 'fmov-ss'; AlCase_2 =:= 'fmov-sx'; AlCase_2 =:= 'fmov-xs'; AlCase_2 =:= 'fcvt-ds'; AlCase_2 =:= 'fcvt-sd'; AlCase_2 =:= 'fcvt-sh'; AlCase_2 =:= 'fcvt-hs'; AlCase_2 =:= 'cnt-8b'; AlCase_2 =:= 'addv-8b'; AlCase_2 =:= 'ldar-x'; AlCase_2 =:= 'stlr-x'; AlCase_2 =:= 'ldar-w'; AlCase_2 =:= 'stlr-w'; AlCase_2 =:= 'ldar-h'; AlCase_2 =:= 'stlr-h'; AlCase_2 =:= 'ldar-b'; AlCase_2 =:= 'stlr-b'; AlCase_2 =:= 'ldaxr-x'; AlCase_2 =:= 'ldaxr-w'; AlCase_2 =:= 'ldaxr-h'; AlCase_2 =:= 'ldaxr-b'; AlCase_2 =:= 'fcmp-d'; AlCase_2 =:= 'fcmp-s'; AlCase_2 =:= 'cmp-r'; AlCase_2 =:= 'cmp-sp'; AlCase_2 =:= 'cmp-r-asr63'; AlCase_2 =:= 'tst-r' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
                    al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins)))) of
                    true -> Errs;
                    false -> al_cons(("invalid 2-reg operand at #" ++ al_str(Idx)), Errs)
                end;
                AlCase_3 when AlCase_3 =:= 'stlxr-x'; AlCase_3 =:= 'stlxr-w'; AlCase_3 =:= 'stlxr-h'; AlCase_3 =:= 'stlxr-b' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
                    al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins))) andalso
                    al_truthy(xa_be_a64_chk_reg31_p(al_nth(3, Ins))) andalso
                    (not (al_nth(1, Ins) =:= al_nth(2, Ins))) andalso
                    (not (al_nth(1, Ins) =:= al_nth(3, Ins)))) of
                    true -> Errs;
                    false -> al_cons(("invalid stlxr operand at #" ++ al_str(Idx)), Errs)
                end;
                AlCase_4 when AlCase_4 =:= 'add-r'; AlCase_4 =:= 'adds-r'; AlCase_4 =:= 'sub-r'; AlCase_4 =:= 'subs-r'; AlCase_4 =:= 'add-ext'; AlCase_4 =:= 'sub-ext'; AlCase_4 =:= 'and-r'; AlCase_4 =:= 'bic-r'; AlCase_4 =:= 'orr-r'; AlCase_4 =:= 'eor-r'; AlCase_4 =:= 'orn-r'; AlCase_4 =:= mul; AlCase_4 =:= smulh; AlCase_4 =:= umulh; AlCase_4 =:= sdiv; AlCase_4 =:= udiv; AlCase_4 =:= udiv32; AlCase_4 =:= lslv; AlCase_4 =:= lsrv; AlCase_4 =:= asrv; AlCase_4 =:= rorv; AlCase_4 =:= rorv32; AlCase_4 =:= 'fadd-d'; AlCase_4 =:= 'fsub-d'; AlCase_4 =:= 'fmul-d'; AlCase_4 =:= 'fdiv-d'; AlCase_4 =:= 'fadd-s'; AlCase_4 =:= 'fsub-s'; AlCase_4 =:= 'fmul-s'; AlCase_4 =:= 'fdiv-s'; AlCase_4 =:= crc32cb; AlCase_4 =:= crc32ch; AlCase_4 =:= crc32cw; AlCase_4 =:= crc32cx; AlCase_4 =:= 'v-sha1c'; AlCase_4 =:= 'v-sha1p'; AlCase_4 =:= 'v-sha1m'; AlCase_4 =:= 'v-sha1su0'; AlCase_4 =:= 'v-sha256h'; AlCase_4 =:= 'v-sha256h2'; AlCase_4 =:= 'v-sha256su1'; AlCase_4 =:= 'casal-x'; AlCase_4 =:= 'casal-w'; AlCase_4 =:= 'casal-h'; AlCase_4 =:= 'casal-b'; AlCase_4 =:= 'ldaddal-x'; AlCase_4 =:= 'ldaddal-w'; AlCase_4 =:= 'ldaddal-h'; AlCase_4 =:= 'ldaddal-b'; AlCase_4 =:= 'swpal-x'; AlCase_4 =:= 'swpal-w'; AlCase_4 =:= 'swpal-h'; AlCase_4 =:= 'swpal-b'; AlCase_4 =:= 'ldsetal-x'; AlCase_4 =:= 'ldsetal-w'; AlCase_4 =:= 'ldclral-x'; AlCase_4 =:= 'ldclral-w' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
                    al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins))) andalso
                    al_truthy(xa_be_a64_chk_reg31_p(al_nth(3, Ins)))) of
                    true -> Errs;
                    false -> al_cons(("invalid 3-reg operand at #" ++ al_str(Idx)), Errs)
                end;
                AlCase_5 when AlCase_5 =:= 'add-r-lsl'; AlCase_5 =:= 'add-r-lsr'; AlCase_5 =:= 'add-r-asr'; AlCase_5 =:= 'sub-r-lsl'; AlCase_5 =:= 'sub-r-lsr'; AlCase_5 =:= 'sub-r-asr'; AlCase_5 =:= 'and-r-lsl'; AlCase_5 =:= 'and-r-lsr'; AlCase_5 =:= 'and-r-asr'; AlCase_5 =:= 'orr-r-lsl'; AlCase_5 =:= 'orr-r-lsr'; AlCase_5 =:= 'orr-r-asr'; AlCase_5 =:= 'eor-r-lsl'; AlCase_5 =:= 'eor-r-lsr'; AlCase_5 =:= 'eor-r-asr' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
                    al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins))) andalso
                    al_truthy(xa_be_a64_chk_reg31_p(al_nth(3, Ins))) andalso
                    al_truthy(xa_be_a64_chk_fx_p(al_nth(4, Ins))) andalso
                    (al_nth(4, Ins) >= 0) andalso
                    (al_nth(4, Ins) =< 63)) of
                    true -> Errs;
                    false -> al_cons(("invalid shifted 3-reg operand at #" ++ al_str(Idx)), Errs)
                end;
                AlCase_6 when AlCase_6 =:= 'cmp-r-lsl'; AlCase_6 =:= 'cmp-r-lsr'; AlCase_6 =:= 'cmp-r-asr'; AlCase_6 =:= 'tst-r-lsl'; AlCase_6 =:= 'tst-r-lsr'; AlCase_6 =:= 'tst-r-asr' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
                    al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins))) andalso
                    al_truthy(xa_be_a64_chk_fx_p(al_nth(3, Ins))) andalso
                    (al_nth(3, Ins) >= 0) andalso
                    (al_nth(3, Ins) =< 63)) of
                    true -> Errs;
                    false -> al_cons(("invalid shifted cmp/tst operand at #" ++ al_str(Idx)), Errs)
                end;
                AlCase_7 when AlCase_7 =:= msub; AlCase_7 =:= madd; AlCase_7 =:= 'fmadd-d'; AlCase_7 =:= 'fmadd-s'; AlCase_7 =:= 'fmsub-d'; AlCase_7 =:= 'fmsub-s' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
                    al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins))) andalso
                    al_truthy(xa_be_a64_chk_reg31_p(al_nth(3, Ins))) andalso
                    al_truthy(xa_be_a64_chk_reg31_p(al_nth(4, Ins)))) of
                    true -> Errs;
                    false -> al_cons(("invalid 4-reg operand at #" ++ al_str(Idx)), Errs)
                end;
                AlCase_8 when AlCase_8 =:= 'add-i'; AlCase_8 =:= 'add-i12'; AlCase_8 =:= 'sub-i'; AlCase_8 =:= 'sub-i12'; AlCase_8 =:= 'adds-i'; AlCase_8 =:= 'adds-i12'; AlCase_8 =:= 'subs-i'; AlCase_8 =:= 'subs-i12' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
                    al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins))) andalso
                    al_truthy(xa_be_a64_chk_fx_p(al_nth(3, Ins))) andalso
                    (al_nth(3, Ins) >= 0) andalso
                    (al_nth(3, Ins) =< 4095)) of
                    true -> Errs;
                    false -> al_cons(("invalid imm12 operand at #" ++ al_str(Idx)), Errs)
                end;
                AlCase_9 when AlCase_9 =:= 'cmp-i'; AlCase_9 =:= 'cmp-i12'; AlCase_9 =:= 'cmn-i'; AlCase_9 =:= 'cmn-i12' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
                    al_truthy(xa_be_a64_chk_fx_p(al_nth(2, Ins))) andalso
                    (al_nth(2, Ins) >= 0) andalso
                    (al_nth(2, Ins) =< 4095)) of
                    true -> Errs;
                    false -> al_cons(("invalid cmp-i operand at #" ++ al_str(Idx)), Errs)
                end;
                'ccmp-i' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
                    al_truthy(xa_be_a64_chk_fx_p(al_nth(2, Ins))) andalso
                    (al_nth(2, Ins) >= 0) andalso
                    (al_nth(2, Ins) =< 31) andalso
                    al_truthy(xa_be_a64_chk_fx_p(al_nth(3, Ins))) andalso
                    (al_nth(3, Ins) >= 0) andalso
                    (al_nth(3, Ins) =< 15) andalso
                    al_truthy(xa_be_a64_chk_cc_p(al_nth(4, Ins)))) of
                    true -> Errs;
                    false -> al_cons(("invalid ccmp-i operand at #" ++ al_str(Idx)), Errs)
                end;
                'ror-i32' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
                    al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins))) andalso
                    al_truthy(xa_be_a64_chk_fx_p(al_nth(3, Ins))) andalso
                    (al_nth(3, Ins) >= 0) andalso
                    (al_nth(3, Ins) =< 31)) of
                    true -> Errs;
                    false -> al_cons(("invalid ror-i32 operand at #" ++ al_str(Idx)), Errs)
                end;
                'ror-i64' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
                    al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins))) andalso
                    al_truthy(xa_be_a64_chk_fx_p(al_nth(3, Ins))) andalso
                    (al_nth(3, Ins) >= 0) andalso
                    (al_nth(3, Ins) =< 63)) of
                    true -> Errs;
                    false -> al_cons(("invalid ror-i64 operand at #" ++ al_str(Idx)), Errs)
                end;
                AlCase_10 when AlCase_10 =:= 'and-bm'; AlCase_10 =:= 'orr-bm'; AlCase_10 =:= 'eor-bm'; AlCase_10 =:= 'and-bm0'; AlCase_10 =:= 'orr-bm0'; AlCase_10 =:= 'eor-bm0'; AlCase_10 =:= ubfm; AlCase_10 =:= sbfm -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
                    al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins))) andalso
                    al_truthy(xa_be_a64_chk_fx_p(al_nth(3, Ins))) andalso
                    (al_nth(3, Ins) >= 0) andalso
                    (al_nth(3, Ins) =< 63) andalso
                    al_truthy(xa_be_a64_chk_fx_p(al_nth(4, Ins))) andalso
                    (al_nth(4, Ins) >= 0) andalso
                    (al_nth(4, Ins) =< 63)) of
                    true -> Errs;
                    false -> al_cons(("invalid bitfield operand at #" ++ al_str(Idx)), Errs)
                end;
                AlCase_11 when AlCase_11 =:= 'tst-bm'; AlCase_11 =:= 'tst-bm0' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
                    al_truthy(xa_be_a64_chk_fx_p(al_nth(2, Ins))) andalso
                    (al_nth(2, Ins) >= 0) andalso
                    (al_nth(2, Ins) =< 63) andalso
                    al_truthy(xa_be_a64_chk_fx_p(al_nth(3, Ins))) andalso
                    (al_nth(3, Ins) >= 0) andalso
                    (al_nth(3, Ins) =< 63)) of
                    true -> Errs;
                    false -> al_cons(("invalid tst-bm operand at #" ++ al_str(Idx)), Errs)
                end;
                AlCase_12 when AlCase_12 =:= csel; AlCase_12 =:= csinc; AlCase_12 =:= csinv; AlCase_12 =:= csneg; AlCase_12 =:= 'fcsel-d' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
                    al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins))) andalso
                    al_truthy(xa_be_a64_chk_reg31_p(al_nth(3, Ins))) andalso
                    al_truthy(xa_be_a64_chk_cc_p(al_nth(4, Ins)))) of
                    true -> Errs;
                    false -> al_cons(("invalid csel operand at #" ++ al_str(Idx)), Errs)
                end;
                cset -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
                    al_truthy(xa_be_a64_chk_cc_p(al_nth(2, Ins)))) of
                    true -> Errs;
                    false -> al_cons(("invalid cset operand at #" ++ al_str(Idx)), Errs)
                end;
                AlCase_13 when AlCase_13 =:= 'ldur-x'; AlCase_13 =:= 'stur-x'; AlCase_13 =:= 'ldur-w'; AlCase_13 =:= 'stur-w'; AlCase_13 =:= 'ldursw-x'; AlCase_13 =:= 'ldur-h'; AlCase_13 =:= 'stur-h'; AlCase_13 =:= 'ldursh-x'; AlCase_13 =:= 'ldur-b'; AlCase_13 =:= 'stur-b'; AlCase_13 =:= 'ldursb-x'; AlCase_13 =:= 'ldur-d'; AlCase_13 =:= 'stur-d'; AlCase_13 =:= 'ldur-s'; AlCase_13 =:= 'stur-s'; AlCase_13 =:= 'ldur-q'; AlCase_13 =:= 'stur-q' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
                    al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins))) andalso
                    al_truthy(xa_be_a64_chk_fx_p(al_nth(3, Ins))) andalso
                    (al_nth(3, Ins) >= -256) andalso
                    (al_nth(3, Ins) =< 255)) of
                    true -> Errs;
                    false -> al_cons(("invalid unscaled mem simm9 operand at #" ++ al_str(Idx)), Errs)
                end;
                AlCase_14 when AlCase_14 =:= 'ldr-x'; AlCase_14 =:= 'str-x'; AlCase_14 =:= 'ldr-w'; AlCase_14 =:= 'str-w'; AlCase_14 =:= 'ldrsw-x'; AlCase_14 =:= 'ldr-h'; AlCase_14 =:= 'str-h'; AlCase_14 =:= 'ldrsh-x'; AlCase_14 =:= 'ldr-b'; AlCase_14 =:= 'str-b'; AlCase_14 =:= 'ldrsb-x'; AlCase_14 =:= 'ldr-d'; AlCase_14 =:= 'str-d'; AlCase_14 =:= 'ldr-s'; AlCase_14 =:= 'str-s'; AlCase_14 =:= 'ldr-q'; AlCase_14 =:= 'str-q' -> Sc = case ((Op =:= 'ldr-x') orelse (Op =:= 'str-x') orelse (Op =:= 'ldr-d') orelse (Op =:= 'str-d')) of
                    true -> 8;
                    false -> case ((Op =:= 'ldr-w') orelse
                        (Op =:= 'str-w') orelse
                        (Op =:= 'ldrsw-x') orelse
                        (Op =:= 'ldr-s') orelse
                        (Op =:= 'str-s')) of
                        true -> 4;
                        false -> case ((Op =:= 'ldr-h') orelse (Op =:= 'str-h') orelse (Op =:= 'ldrsh-x')) of
                            true -> 2;
                            false -> case ((Op =:= 'ldr-q') orelse (Op =:= 'str-q')) of
                                true -> 16;
                                false -> 1
                            end
                        end
                    end
                end,
                case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
                    al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins))) andalso
                    al_truthy(xa_be_a64_chk_fx_p(al_nth(3, Ins))) andalso
                    (al_nth(3, Ins) >= 0) andalso
                    (al_nth(3, Ins) =< al_wrap((4095 * Sc))) andalso
                    (al_mod(al_nth(3, Ins), Sc) =:= 0)) of
                    true -> Errs;
                    false -> al_cons(("invalid scaled mem operand at #" ++ al_str(Idx)), Errs)
                end;
                AlCase_15 when AlCase_15 =:= 'ldr-rx'; AlCase_15 =:= 'str-rx'; AlCase_15 =:= 'ldr-rw'; AlCase_15 =:= 'str-rw'; AlCase_15 =:= 'ldrsw-rx'; AlCase_15 =:= 'ldr-rh'; AlCase_15 =:= 'str-rh'; AlCase_15 =:= 'ldrsh-rx'; AlCase_15 =:= 'ldr-rb'; AlCase_15 =:= 'str-rb'; AlCase_15 =:= 'ldrsb-rx'; AlCase_15 =:= 'ldr-rd'; AlCase_15 =:= 'str-rd'; AlCase_15 =:= 'ldr-rs'; AlCase_15 =:= 'str-rs'; AlCase_15 =:= 'ldr-rq'; AlCase_15 =:= 'str-rq' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
                    al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins))) andalso
                    al_truthy(xa_be_a64_chk_reg31_p(al_nth(3, Ins))) andalso
                    al_truthy(xa_be_a64_chk_fx_p(al_nth(4, Ins))) andalso
                    ((al_nth(4, Ins) =:= 0) orelse (al_nth(4, Ins) =:= 1))) of
                    true -> Errs;
                    false -> al_cons(("invalid reg-offset mem operand at #" ++ al_str(Idx)), Errs)
                end;
                _ -> xa_be_a64_chk_one_inst_g2(Ins, Idx, Errs, Op)
            end
    end.

%% Dispatch group 2 of `xa-be-a64-chk-one-inst` covering the `stp-pre stp-off stp-d-off stp-q-off` through `v-movi0` arms, split out to
%% respect the function size cap; it also holds the original fallback.
% local
xa_be_a64_chk_one_inst_g2(Ins, Idx, Errs, Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'stp-pre'; AlCase_1 =:= 'stp-off'; AlCase_1 =:= 'stp-d-off'; AlCase_1 =:= 'stp-q-off' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
            al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins))) andalso
            al_truthy(xa_be_a64_chk_reg31_p(al_nth(3, Ins))) andalso
            al_truthy(xa_be_a64_chk_fx_p(al_nth(4, Ins))) andalso
            (al_nth(4, Ins) >= -64) andalso
            (al_nth(4, Ins) =< 63)) of
            true -> Errs;
            false -> al_cons(("invalid stp pair operand at #" ++ al_str(Idx)), Errs)
        end;
        AlCase_2 when AlCase_2 =:= 'ldp-post'; AlCase_2 =:= 'ldp-off'; AlCase_2 =:= 'ldp-d-off'; AlCase_2 =:= 'ldp-q-off' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
            al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins))) andalso
            (not (al_nth(1, Ins) =:= al_nth(2, Ins))) andalso
            al_truthy(xa_be_a64_chk_reg31_p(al_nth(3, Ins))) andalso
            al_truthy(xa_be_a64_chk_fx_p(al_nth(4, Ins))) andalso
            (al_nth(4, Ins) >= -64) andalso
            (al_nth(4, Ins) =< 63)) of
            true -> Errs;
            false -> al_cons(("invalid ldp pair operand at #" ++ al_str(Idx)), Errs)
        end;
        AlCase_3 when AlCase_3 =:= b; AlCase_3 =:= bl -> case al_null(al_nth(1, Ins)) of
            true -> al_cons(("missing branch target at #" ++ al_str(Idx)), Errs);
            false -> Errs
        end;
        bcond -> case (al_truthy(xa_be_a64_chk_cc_p(al_nth(1, Ins))) andalso (not al_null(al_nth(2, Ins)))) of
            true -> Errs;
            false -> al_cons(("invalid bcond operand at #" ++ al_str(Idx)), Errs)
        end;
        AlCase_4 when AlCase_4 =:= cbz; AlCase_4 =:= cbnz -> case (al_truthy(xa_be_a64_chk_gpr30_p(al_nth(1, Ins))) andalso (not al_null(al_nth(2, Ins)))) of
            true -> Errs;
            false -> al_cons(("invalid cbz/cbnz operand at #" ++ al_str(Idx)), Errs)
        end;
        AlCase_5 when AlCase_5 =:= tbz; AlCase_5 =:= tbnz -> case (al_truthy(xa_be_a64_chk_gpr30_p(al_nth(1, Ins))) andalso
            al_truthy(xa_be_a64_chk_fx_p(al_nth(2, Ins))) andalso
            (al_nth(2, Ins) >= 0) andalso
            (al_nth(2, Ins) =< 63) andalso
            (not al_null(al_nth(3, Ins)))) of
            true -> Errs;
            false -> al_cons(("invalid tbz/tbnz operand at #" ++ al_str(Idx)), Errs)
        end;
        'adr-lbl' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso (not al_null(al_nth(2, Ins)))) of
            true -> Errs;
            false -> al_cons(("invalid adr-lbl operand at #" ++ al_str(Idx)), Errs)
        end;
        'adr-lbl-add' -> case (al_truthy(xa_be_a64_chk_gpr30_p(al_nth(1, Ins))) andalso
            (not al_null(al_nth(2, Ins))) andalso
            al_truthy(xa_be_a64_chk_fx_p(al_nth(3, Ins))) andalso
            (al_nth(3, Ins) >= 0) andalso
            (al_nth(3, Ins) =< 7)) of
            true -> Errs;
            false -> al_cons(("invalid adr-lbl-add operand at #" ++ al_str(Idx)), Errs)
        end;
        'adr-ldr-x' -> case (al_truthy(xa_be_a64_chk_gpr30_p(al_nth(1, Ins))) andalso (not al_null(al_nth(2, Ins)))) of
            true -> Errs;
            false -> al_cons(("invalid adr-ldr-x operand at #" ++ al_str(Idx)), Errs)
        end;
        'adr-str-x' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
            al_truthy(xa_be_a64_chk_gpr30_p(al_nth(2, Ins))) andalso
            (not (al_nth(1, Ins) =:= al_nth(2, Ins))) andalso
            (not al_null(al_nth(3, Ins)))) of
            true -> Errs;
            false -> al_cons(("invalid adr-str-x operand at #" ++ al_str(Idx)), Errs)
        end;
        AlCase_6 when AlCase_6 =:= br; AlCase_6 =:= blr; AlCase_6 =:= 'msr-tpidr'; AlCase_6 =:= 'mrs-tpidr'; AlCase_6 =:= 'mrs-cntvct'; AlCase_6 =:= 'dc-cvau'; AlCase_6 =:= 'dc-cvac'; AlCase_6 =:= 'dc-civac'; AlCase_6 =:= 'dc-ivac'; AlCase_6 =:= 'ic-ivau'; AlCase_6 =:= 'mrs-ctr-el0' -> case al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) of
            true -> Errs;
            false -> al_cons(("invalid single-reg operand at #" ++ al_str(Idx)), Errs)
        end;
        AlCase_7 when AlCase_7 =:= 'mrs-sysreg'; AlCase_7 =:= 'msr-sysreg' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
            al_truthy(xa_be_a64_chk_fx_p(al_nth(2, Ins))) andalso
            (al_nth(2, Ins) >= 0) andalso
            (al_nth(2, Ins) =< 32767)) of
            true -> Errs;
            false -> al_cons(("invalid sysreg operand at #" ++ al_str(Idx)), Errs)
        end;
        AlCase_8 when AlCase_8 =:= ret; AlCase_8 =:= nop; AlCase_8 =:= align8; AlCase_8 =:= align16; AlCase_8 =:= align32; AlCase_8 =:= 'dmb-oshld'; AlCase_8 =:= 'dmb-osh'; AlCase_8 =:= 'dmb-ishld'; AlCase_8 =:= 'dmb-ish'; AlCase_8 =:= 'dsb-ish'; AlCase_8 =:= 'dsb-ishst'; AlCase_8 =:= 'dsb-sy'; AlCase_8 =:= isb; AlCase_8 =:= wfi; AlCase_8 =:= yield; AlCase_8 =:= clrex -> Errs;
        AlCase_9 when AlCase_9 =:= svc; AlCase_9 =:= hvc; AlCase_9 =:= smc; AlCase_9 =:= brk -> case (al_truthy(xa_be_a64_chk_fx_p(al_nth(1, Ins))) andalso
            (al_nth(1, Ins) >= 0) andalso
            (al_nth(1, Ins) =< 65535)) of
            true -> Errs;
            false -> al_cons(("invalid svc/brk imm at #" ++ al_str(Idx)), Errs)
        end;
        AlCase_10 when AlCase_10 =:= 'v-add'; AlCase_10 =:= 'v-sub'; AlCase_10 =:= 'v-mul'; AlCase_10 =:= 'v-mla'; AlCase_10 =:= 'v-smin'; AlCase_10 =:= 'v-smax'; AlCase_10 =:= 'v-cmeq'; AlCase_10 =:= 'v-cmgt'; AlCase_10 =:= 'v-fadd'; AlCase_10 =:= 'v-fsub'; AlCase_10 =:= 'v-fmul'; AlCase_10 =:= 'v-fdiv'; AlCase_10 =:= 'v-fmla'; AlCase_10 =:= 'v-fmls'; AlCase_10 =:= 'v-fcmeq'; AlCase_10 =:= 'v-fcmgt'; AlCase_10 =:= 'v-orr'; AlCase_10 =:= 'v-and'; AlCase_10 =:= 'v-eor'; AlCase_10 =:= 'v-bsl' -> case (al_truthy(xa_be_a64_chk_v_arr_p(Op, al_nth(1, Ins))) andalso
            al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins))) andalso
            al_truthy(xa_be_a64_chk_reg31_p(al_nth(3, Ins))) andalso
            al_truthy(xa_be_a64_chk_reg31_p(al_nth(4, Ins)))) of
            true -> Errs;
            false -> al_cons(("invalid NEON 3-reg operand at #" ++ al_str(Idx)), Errs)
        end;
        AlCase_11 when AlCase_11 =:= 'v-smull-h8'; AlCase_11 =:= 'v-smull2-h8'; AlCase_11 =:= 'v-smull-s4'; AlCase_11 =:= 'v-smull2-s4'; AlCase_11 =:= 'v-addp-s4'; AlCase_11 =:= 'v-sdot-s4'; AlCase_11 =:= 'v-zip1-d' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
            al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins))) andalso
            al_truthy(xa_be_a64_chk_reg31_p(al_nth(3, Ins)))) of
            true -> Errs;
            false -> al_cons(("invalid signed-dot 3-reg operand at #" ++ al_str(Idx)), Errs)
        end;
        AlCase_12 when AlCase_12 =:= 'v-mov'; AlCase_12 =:= 'v-fcvtl'; AlCase_12 =:= 'v-fcvtl2'; AlCase_12 =:= 'v-fcvtl-h'; AlCase_12 =:= 'v-fcvtl2-h'; AlCase_12 =:= 'v-fcvtn-h'; AlCase_12 =:= 'v-fcvtn2-h'; AlCase_12 =:= 'v-sxtl'; AlCase_12 =:= 'v-addp-d'; AlCase_12 =:= 'v-faddp-d'; AlCase_12 =:= 'v-rev32'; AlCase_12 =:= 'v-sha1h'; AlCase_12 =:= 'v-sha1su1'; AlCase_12 =:= 'v-sha256su0'; AlCase_12 =:= 'v-saddlp-s4' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
            al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins)))) of
            true -> Errs;
            false -> al_cons(("invalid NEON 2-reg operand at #" ++ al_str(Idx)), Errs)
        end;
        AlCase_13 when AlCase_13 =:= 'v-addv'; AlCase_13 =:= 'v-sminv'; AlCase_13 =:= 'v-smaxv'; AlCase_13 =:= 'v-dup-gpr'; AlCase_13 =:= 'v-fsqrt' -> case (al_truthy(xa_be_a64_chk_v_arr_p(Op, al_nth(1, Ins))) andalso
            al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins))) andalso
            al_truthy(xa_be_a64_chk_reg31_p(al_nth(3, Ins)))) of
            true -> Errs;
            false -> al_cons(("invalid NEON arrangement/register operand at #" ++ al_str(Idx)), Errs)
        end;
        AlCase_14 when AlCase_14 =:= 'v-ushr'; AlCase_14 =:= 'v-usra' -> case (al_truthy(xa_be_a64_chk_v_arr_p(Op, al_nth(1, Ins))) andalso
            al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins))) andalso
            al_truthy(xa_be_a64_chk_reg31_p(al_nth(3, Ins))) andalso
            al_truthy(xa_be_a64_chk_fx_p(al_nth(4, Ins))) andalso
            (al_nth(4, Ins) >= 1) andalso
            (al_nth(4, Ins) =< xa_be_a64_v_arr_ebits(al_nth(1, Ins)))) of
            true -> Errs;
            false -> al_cons(("invalid NEON shift operand at #" ++ al_str(Idx)), Errs)
        end;
        'v-dup-elt' -> case (al_truthy(xa_be_a64_chk_v_arr_p(Op, al_nth(1, Ins))) andalso
            al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins))) andalso
            al_truthy(xa_be_a64_chk_reg31_p(al_nth(3, Ins))) andalso
            al_truthy(xa_be_a64_chk_v_lane_p(xa_be_a64_v_arr_ebits(al_nth(1, Ins)), al_nth(4, Ins)))) of
            true -> Errs;
            false -> al_cons(("invalid NEON dup-element operand at #" ++ al_str(Idx)), Errs)
        end;
        AlCase_15 when AlCase_15 =:= 'v-dup-s'; AlCase_15 =:= 'v-dup-d'; AlCase_15 =:= 'v-umov-b'; AlCase_15 =:= 'v-umov-h'; AlCase_15 =:= 'v-umov-s'; AlCase_15 =:= 'v-umov-d'; AlCase_15 =:= 'v-smov-b'; AlCase_15 =:= 'v-smov-h'; AlCase_15 =:= 'v-smov-s' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
            al_truthy(xa_be_a64_chk_reg31_p(al_nth(2, Ins))) andalso
            al_truthy(xa_be_a64_chk_v_lane_p(
                case Op of
                    AlCase_16 when AlCase_16 =:= 'v-umov-b'; AlCase_16 =:= 'v-smov-b' -> 8;
                    AlCase_17 when AlCase_17 =:= 'v-umov-h'; AlCase_17 =:= 'v-smov-h' -> 16;
                    AlCase_18 when AlCase_18 =:= 'v-dup-s'; AlCase_18 =:= 'v-umov-s'; AlCase_18 =:= 'v-smov-s' -> 32;
                    _ -> 64
                end,
                al_nth(3, Ins)
            ))) of
            true -> Errs;
            false -> al_cons(("invalid NEON lane-move operand at #" ++ al_str(Idx)), Errs)
        end;
        'v-movi0' -> case al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) of
            true -> Errs;
            false -> al_cons(("invalid NEON movi operand at #" ++ al_str(Idx)), Errs)
        end;
        'fmov-di' -> case (al_truthy(xa_be_a64_chk_reg31_p(al_nth(1, Ins))) andalso
            al_truthy(xa_be_a64_chk_fx_p(al_nth(2, Ins))) andalso
            (al_nth(2, Ins) >= 0) andalso
            (al_nth(2, Ins) =< 255)) of
            true -> Errs;
            false -> al_cons(("invalid fmov immediate operand at #" ++ al_str(Idx)), Errs)
        end;
        _ -> al_cons(("unknown A64 mnemonic at #" ++ al_str(Idx) ++ ": " ++ al_str(Op)), Errs)
    end.

%% Whether `arr` is a NEON arrangement symbol the vector mnemonic `op` accepts (the encodable forms of
%% xa-be-a64-inst-word: FP ops s2/s4/d2, MUL/MLA no d2, across-lanes no s2/d2, ORR b8/b16).
xa_be_a64_chk_v_arr_p(Op, Arr) ->
    case Op of
        'v-fmls' -> ((Arr =:= s4) orelse (Arr =:= d2));
        AlCase_1 when AlCase_1 =:= 'v-fadd'; AlCase_1 =:= 'v-fsub'; AlCase_1 =:= 'v-fmul'; AlCase_1 =:= 'v-fdiv'; AlCase_1 =:= 'v-fsqrt'; AlCase_1 =:= 'v-fmla'; AlCase_1 =:= 'v-fcmeq'; AlCase_1 =:= 'v-fcmgt' -> ((Arr =:= s2) orelse (Arr =:= s4) orelse (Arr =:= d2));
        AlCase_2 when AlCase_2 =:= 'v-mul'; AlCase_2 =:= 'v-mla'; AlCase_2 =:= 'v-smin'; AlCase_2 =:= 'v-smax' -> ((Arr =:= b8) orelse
            (Arr =:= b16) orelse
            (Arr =:= h4) orelse
            (Arr =:= h8) orelse
            (Arr =:= s2) orelse
            (Arr =:= s4));
        AlCase_3 when AlCase_3 =:= 'v-addv'; AlCase_3 =:= 'v-sminv'; AlCase_3 =:= 'v-smaxv' -> ((Arr =:= b8) orelse (Arr =:= b16) orelse (Arr =:= h4) orelse (Arr =:= h8) orelse (Arr =:= s4));
        AlCase_4 when AlCase_4 =:= 'v-orr'; AlCase_4 =:= 'v-and'; AlCase_4 =:= 'v-eor'; AlCase_4 =:= 'v-bsl' -> ((Arr =:= b8) orelse (Arr =:= b16));
        _ -> ((Arr =:= b8) orelse
            (Arr =:= b16) orelse
            (Arr =:= h4) orelse
            (Arr =:= h8) orelse
            (Arr =:= s2) orelse
            (Arr =:= s4) orelse
            (Arr =:= d2))
    end.

%% Whether `idx` is a valid lane index of a 128-bit register for `ebits`-wide elements (compared directly against
%% the last lane, so no product can wrap).
xa_be_a64_chk_v_lane_p(Ebits, Idx) ->
    case al_truthy(xa_be_a64_chk_fx_p(Idx)) of
        true ->
            ((Idx >= 0) andalso
                (Idx =< case Ebits of
                    8 -> 15;
                    16 -> 7;
                    32 -> 3;
                    64 -> 1;
                    _ -> -1
                end));
        false -> nil
    end.

%% Detect negative `[x29 - k]` frame accesses or `sub x29` instructions (illegal in frameless leaves).
xa_be_a64_chk_neg_fp_p(Ins) ->
    case (not (is_list(Ins) andalso Ins =/= [])) of
        true -> nil;
        false ->
            Op = al_car(Ins),
            case case ((Op =:= 'ldur-x') orelse
                (Op =:= 'stur-x') orelse
                (Op =:= 'ldur-w') orelse
                (Op =:= 'stur-w') orelse
                (Op =:= 'ldursw-x') orelse
                (Op =:= 'ldur-h') orelse
                (Op =:= 'stur-h') orelse
                (Op =:= 'ldursh-x') orelse
                (Op =:= 'ldur-b') orelse
                (Op =:= 'stur-b') orelse
                (Op =:= 'ldursb-x') orelse
                (Op =:= 'ldur-d') orelse
                (Op =:= 'stur-d') orelse
                (Op =:= 'ldur-s') orelse
                (Op =:= 'stur-s') orelse
                (Op =:= 'ldur-q') orelse
                (Op =:= 'stur-q')) of
                true ->
                    case (al_nth(2, Ins) =:= 29) of
                        true ->
                            case al_truthy(xa_be_a64_chk_fx_p(al_nth(3, Ins))) of
                                true ->
                                    (al_nth(3, Ins) < 0);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case case ((Op =:= 'stp-off') orelse
                        (Op =:= 'ldp-off') orelse
                        (Op =:= 'stp-d-off') orelse
                        (Op =:= 'ldp-d-off') orelse
                        (Op =:= 'stp-q-off') orelse
                        (Op =:= 'ldp-q-off')) of
                        true ->
                            case (al_nth(3, Ins) =:= 29) of
                                true ->
                                    case al_truthy(xa_be_a64_chk_fx_p(al_nth(4, Ins))) of
                                        true ->
                                            (al_nth(4, Ins) < 0);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            (((Op =:= 'sub-i') orelse (Op =:= 'sub-i12')) andalso (al_nth(2, Ins) =:= 29))
                    end
            end
    end.

%% Scan an emitted AArch64 IR list for negative `x29` frame accesses to trigger 2-pass frameless retry.
xa_be_a64_ir_uses_neg_fp_p(Ir) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_a64_chk_neg_fp_p(al_car(Ir))) of
            true -> true;
            false -> xa_be_a64_ir_uses_neg_fp_p(al_cdr(Ir))
        end
    end.

%% Track constant `movz`/`movk` values loaded into `x16` so the checker can verify the `[x29 - 8]` GC slot count.
xa_be_a64_chk_update_x16(Ins, CurX16) ->
    Op = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_car(Ins);
        false -> nil
    end,
    case ((Op =:= movz) andalso
        (al_nth(1, Ins) =:= 16) andalso
        is_number(al_nth(2, Ins)) andalso
        (not is_float(al_nth(2, Ins))) andalso
        is_number(al_nth(3, Ins)) andalso
        (not is_float(al_nth(3, Ins)))) of
        true -> (al_nth(2, Ins) * case al_nth(3, Ins) of
    0 -> 1;
    1 -> 65536;
    2 -> 4294967296;
    _ -> 281474976710656
end);
        false -> case ((Op =:= movk) andalso
            (al_nth(1, Ins) =:= 16) andalso
            is_number(CurX16) andalso
            (not is_float(CurX16)) andalso
            is_number(al_nth(2, Ins)) andalso
            (not is_float(al_nth(2, Ins))) andalso
            is_number(al_nth(3, Ins)) andalso
            (not is_float(al_nth(3, Ins)))) of
            true -> (CurX16 + (al_nth(2, Ins) * case al_nth(3, Ins) of
    0 -> 1;
    1 -> 65536;
    2 -> 4294967296;
    _ -> 281474976710656
end));
            false -> case ((Op =:= movn) andalso (al_nth(1, Ins) =:= 16)) of
                true -> -1;
                false -> case (((Op =:= 'mov-rr') orelse
                        (Op =:= 'ldr-x') orelse
                        (Op =:= 'ldur-x') orelse
                        (Op =:= 'add-i') orelse
                        (Op =:= 'sub-i') orelse
                        (Op =:= 'add-r') orelse
                        (Op =:= 'sub-r') orelse
                        (Op =:= 'adr-lbl') orelse
                        (Op =:= 'adr-lbl-add') orelse
                        (Op =:= 'adr-ldr-x')) andalso
                    (al_nth(1, Ins) =:= 16)) of
                    true -> nil;
                    false -> case ((Op =:= 'adr-str-x') andalso (al_nth(2, Ins) =:= 16)) of
                        true -> nil;
                        false -> CurX16
                    end
                end
            end
        end
    end.

%% Compute `acc * 2^k` tail-recursively using exact integer arithmetic for AArch64 immediate decoding.
xa_be_a64_chk_pow2(K, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> xa_be_a64_chk_pow2(al_wrap((K - 1)), (Acc * 2))
    end.

%% Replicate an `esize`-bit bitmask pattern across a 64-bit unsigned integer starting at bit offset `shift`.
xa_be_a64_chk_rep_bm(Pat, Esize, Shift, Acc) ->
    case (Shift >= 64) of
        true -> Acc;
        false ->
            xa_be_a64_chk_rep_bm(
                Pat,
                Esize,
                al_wrap((Shift + Esize)),
                (Acc + (Pat * xa_be_a64_chk_pow2(Shift, 1)))
            )
    end.

%% Decode an AArch64 logical bitmask immediate `(n-bit immr imms)` into its exact unsigned 64-bit value, or nil if invalid.
xa_be_a64_chk_decode_bm(NBit, Immr, Imms) ->
    case (not (is_number(Immr) andalso
        (not is_float(Immr)) andalso
        (Immr >= 0) andalso
        (Immr =< 63) andalso
        is_number(Imms) andalso
        (not is_float(Imms)) andalso
        (Imms >= 0) andalso
        (Imms =< 63))) of
        true -> nil;
        false ->
            Esize = case (NBit =:= 1) of
                true -> 64;
                false -> case (Imms < 32) of
                    true -> 32;
                    false -> case (Imms < 48) of
                        true -> 16;
                        false -> case (Imms < 56) of
                            true -> 8;
                            false -> case (Imms < 60) of
                                true -> 4;
                                false -> case (Imms < 62) of
                                    true -> 2;
                                    false -> 0
                                end
                            end
                        end
                    end
                end
            end,
            Mask = al_wrap((Esize - 1)),
            S = (Imms band Mask),
            R = (Immr band Mask),
            case ((Esize =:= 0) orelse (S >= Mask)) of
                true -> nil;
                false ->
                    Ones = (xa_be_a64_chk_pow2(al_wrap((S + 1)), 1) - 1),
                    Elem = case (R =:= 0) of
                        true -> Ones;
                        false ->
                            Pr = xa_be_a64_chk_pow2(R, 1),
                            Lo = al_mod(Ones, Pr),
                            Hi = al_div((Ones - Lo), Pr),
                            ((Lo * xa_be_a64_chk_pow2(al_wrap((Esize - R)), 1)) + Hi)
                    end,
                    case (Esize =:= 64) of
                        true -> Elem;
                        false -> xa_be_a64_chk_rep_bm(Elem, Esize, 0, 0)
                    end
            end
    end.

%% Track a constant materialized into `x17` by `movz`/`movk`/`movn`/`orr-bm`/`orr-bm0`, returning the updated unsigned value or nil.
xa_be_a64_chk_update_x17(Ins, Cur) ->
    case (not (is_list(Ins) andalso Ins =/= [])) of
        true -> nil;
        false ->
            Op = al_car(Ins),
            case ((Op =:= movz) andalso
                (al_nth(1, Ins) =:= 17) andalso
                is_number(al_nth(2, Ins)) andalso
                (not is_float(al_nth(2, Ins))) andalso
                is_number(al_nth(3, Ins)) andalso
                (not is_float(al_nth(3, Ins)))) of
                true -> (al_nth(2, Ins) * case al_nth(3, Ins) of
    0 -> 1;
    1 -> 65536;
    2 -> 4294967296;
    _ -> 281474976710656
end);
                false -> case ((Op =:= movn) andalso
                    (al_nth(1, Ins) =:= 17) andalso
                    is_number(al_nth(2, Ins)) andalso
                    (not is_float(al_nth(2, Ins))) andalso
                    is_number(al_nth(3, Ins)) andalso
                    (not is_float(al_nth(3, Ins)))) of
                    true -> (18446744073709551615 - (al_nth(2, Ins) * case al_nth(3, Ins) of
    0 -> 1;
    1 -> 65536;
    2 -> 4294967296;
    _ -> 281474976710656
end));
                    false -> case ((Op =:= movk) andalso
                        (al_nth(1, Ins) =:= 17) andalso
                        (not (Cur =:= nil orelse Cur =:= [])) andalso
                        is_number(al_nth(2, Ins)) andalso
                        (not is_float(al_nth(2, Ins))) andalso
                        is_number(al_nth(3, Ins)) andalso
                        (not is_float(al_nth(3, Ins)))) of
                        true -> S = case al_nth(3, Ins) of
                            0 -> 1;
                            1 -> 65536;
                            2 -> 4294967296;
                            _ -> 281474976710656
                        end,
                        OldLane = al_mod(al_div((Cur - al_mod(Cur, S)), S), 65536),
                        ((Cur - (OldLane * S)) + (al_nth(2, Ins) * S));
                        false -> case ((Op =:= 'orr-bm') andalso (al_nth(1, Ins) =:= 17) andalso (al_nth(2, Ins) =:= 31)) of
                            true -> xa_be_a64_chk_decode_bm(1, al_nth(3, Ins), al_nth(4, Ins));
                            false -> case ((Op =:= 'orr-bm0') andalso (al_nth(1, Ins) =:= 17) andalso (al_nth(2, Ins) =:= 31)) of
                                true -> xa_be_a64_chk_decode_bm(0, al_nth(3, Ins), al_nth(4, Ins));
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Match the tail of a frame-sized AArch64 entry stack guard (`adds-r 16 16 17; bcond "cs" "rt_sb_stack_err";
%% cmp-sp 31 16; bcond "ls" "rt_sb_stack_err"; (lbl lok)`) with `x17 >= max(4097, min-frame)`.
xa_be_a64_chk_guard_tail_p(Xs, Fuel, Lok, MinFrame, CurX17) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false -> case (al_pairp(al_cdr(Xs)) andalso
            al_pairp(al_cdr(al_cdr(Xs))) andalso
            al_pairp(al_cdr(al_cdr(al_cdr(Xs)))) andalso
            al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(Xs))))) andalso
            (al_car(Xs) =:= ['adds-r', 16, 16, 17]) andalso
            (al_nth(1, Xs) =:= [bcond, "cs", "rt_sb_stack_err"]) andalso
            (al_nth(2, Xs) =:= ['cmp-sp', 31, 16]) andalso
            (al_nth(3, Xs) =:= [bcond, "ls", "rt_sb_stack_err"]) andalso
            (al_nth(4, Xs) =:= [lbl, Lok]) andalso
            (not (CurX17 =:= nil orelse CurX17 =:= [])) andalso
            (CurX17 > 4096) andalso
            (CurX17 >= MinFrame)) of
            true -> true;
            false -> Nx17 = xa_be_a64_chk_update_x17(al_car(Xs), CurX17),
            case (Nx17 =:= nil orelse Nx17 =:= []) of
                true -> nil;
                false -> xa_be_a64_chk_guard_tail_p(al_cdr(Xs), al_wrap((Fuel - 1)), Lok, MinFrame, Nx17)
            end
        end
    end.

%% Check whether `xs` begins with a valid `[x28 + 504]` stack guard covering `min-frame` bytes (fast 3-inst guard
%% only for frames <= 4096 B; frame-sized guard with verified size and matching skip target otherwise).
xa_be_a64_chk_guard_at_p(Xs, MinFrame) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true ->
            case al_pairp(al_cdr(Xs)) of
                true ->
                    case al_pairp(al_cdr(al_cdr(Xs))) of
                        true ->
                            case (al_car(Xs) =:= ['ldr-x', 16, 28, 504]) of
                                true ->
                                    case ((MinFrame =< 4096) andalso
                                        (al_nth(1, Xs) =:= ['cmp-sp', 31, 16]) andalso
                                        (al_nth(2, Xs) =:= [bcond, "ls", "rt_sb_stack_err"])) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case al_pairp(al_nth(1, Xs)) of
                                                true ->
                                                    case (al_car(al_nth(1, Xs)) =:= cbz) of
                                                        true ->
                                                            case (al_nth(1, al_nth(1, Xs)) =:= 16) of
                                                                true ->
                                                                    xa_be_a64_chk_guard_tail_p(al_cdr(al_cdr(Xs)), 5, al_nth(2, al_nth(1, Xs)), MinFrame, nil);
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

%% Single-pass IR scanner verifying instruction legality, `[x28+504]` stack guard, `stp`/`mov x29, sp` order,
%% counted `[x29-8]` header value, negative-fp accesses, and local label definitions/references.
xa_be_a64_chk_scan_loop(Xs, Idx, HasGuard, HasStp, HasMovfp, X16Val, NHdr, UsesNegFp, DefinedLbls, RefLbls, Errs, MinFrame) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [HasGuard, HasStp, HasMovfp, NHdr, DefinedLbls, RefLbls, Errs, UsesNegFp];
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            E1 = xa_be_a64_chk_one_inst(Ins, Idx, Errs),
            Hg1 = case HasGuard of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_be_a64_chk_guard_at_p(Xs, MinFrame)
            end,
            Hstp = case HasStp of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    (Ins =:= ['stp-pre', 29, 30, 31, -2])
            end,
            Hmfp = case HasMovfp of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    case al_truthy(HasStp) of true -> (Ins =:= ['mov-rr', 29, 31]); false -> nil end
            end,
            Unfp = case UsesNegFp of
                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                _ ->
                    xa_be_a64_chk_neg_fp_p(Ins)
            end,
            Nx16 = xa_be_a64_chk_update_x16(Ins, X16Val),
            N1 = case (not (NHdr =:= nil orelse NHdr =:= [])) of
                true -> NHdr;
                false -> case (Ins =:= ['stur-x', 31, 29, -8]) of
                    true -> 0;
                    false -> case ((Ins =:= ['stur-x', 16, 29, -8]) andalso is_number(X16Val)) of
                        true -> X16Val;
                        false -> case ((Op =:= 'stp-off') andalso
                            (al_nth(3, Ins) =:= 29) andalso
                            (al_nth(4, Ins) =:= -2) andalso
                            (al_nth(2, Ins) =:= 31)) of
                            true -> 0;
                            false -> case ((Op =:= 'stp-off') andalso
                                (al_nth(3, Ins) =:= 29) andalso
                                (al_nth(4, Ins) =:= -2) andalso
                                (al_nth(2, Ins) =:= 16) andalso
                                is_number(X16Val)) of
                                true -> X16Val;
                                false -> nil
                            end
                        end
                    end
                end
            end,
            Dl1 = case (Op =:= lbl) of
                true -> al_put(DefinedLbls, al_nth(1, Ins), true);
                false -> DefinedLbls
            end,
            Rl1 = case ((Op =:= b) orelse (Op =:= bl)) of
                true -> al_cons(al_nth(1, Ins), RefLbls);
                false -> case ((Op =:= bcond) orelse (Op =:= cbz) orelse (Op =:= cbnz)) of
                    true -> al_cons(al_nth(2, Ins), RefLbls);
                    false -> case ((Op =:= tbz) orelse (Op =:= tbnz)) of
                        true -> al_cons(al_nth(3, Ins), RefLbls);
                        false -> RefLbls
                    end
                end
            end,
            xa_be_a64_chk_scan_loop(
                al_cdr(Xs),
                al_wrap((Idx + 1)),
                Hg1,
                Hstp,
                Hmfp,
                Nx16,
                N1,
                Unfp,
                Dl1,
                Rl1,
                E1,
                MinFrame
            )
    end.

%% Verify that every numeric or `.La_*` local branch target referenced in the IR is defined.
xa_be_a64_chk_local_refs(Refs, DefinedLbls, Errs) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> Errs;
        false ->
            Lbl = al_car(Refs),
            case ((is_number(Lbl) orelse
                    (is_list(Lbl) andalso (al_len(Lbl) >= 4) andalso (al_sub(Lbl, 0, 4) =:= ".La_"))) andalso
                (not maps:is_key(Lbl, DefinedLbls))) of
                true ->
                    xa_be_a64_chk_local_refs(
                        al_cdr(Refs),
                        DefinedLbls,
                        al_cons(("undefined local A64 label: " ++ al_str(Lbl)), Errs)
                    );
                false -> xa_be_a64_chk_local_refs(al_cdr(Refs), DefinedLbls, Errs)
            end
    end.

%% Run post-emission structural verification on a compiled AArch64 IR function with an explicit minimum guard size.
xa_be_a64_check_ir_full(A64IrList, CountedP, NGcSlots, NoguardP, MinFrame) ->
    case ((A64IrList =:= nil orelse A64IrList =:= []) orelse
        (not al_pairp(al_car(A64IrList))) orelse
        (not (al_car(al_car(A64IrList)) =:= lbl))) of
        true -> [nil | ["a64-ir-list must start with (lbl fn-lbl)"]];
        false ->
            Sr = xa_be_a64_chk_scan_loop(A64IrList, 0, nil, nil, nil, nil, nil, nil, #{}, nil, nil, MinFrame),
            HasGuard = al_nth(0, Sr),
            HasStp = al_nth(1, Sr),
            HasMovfp = al_nth(2, Sr),
            NHdr = al_nth(3, Sr),
            DefLbls = al_nth(4, Sr),
            RefLbls = al_nth(5, Sr),
            E0 = al_nth(6, Sr),
            UsesNegFp = al_nth(7, Sr),
            E1 = case (al_truthy(NoguardP) orelse al_truthy(HasGuard)) of
                true -> E0;
                false -> al_cons("missing entry stack guard ([x28 + 504])", E0)
            end,
            E1b = case (al_truthy(UsesNegFp) andalso (not (al_truthy(HasStp) andalso al_truthy(HasMovfp)))) of
                true -> al_cons("frameless function accesses negative [x29 - k] frame offset", E1);
                false -> E1
            end,
            E2 = case al_truthy(CountedP) of
                true ->
                    case (not (al_truthy(HasStp) andalso al_truthy(HasMovfp))) of
                        true -> al_cons("counted frame missing stp x29,x30,[sp,#-16]!; mov x29,sp", E1b);
                        false -> case ((NHdr =:= nil orelse NHdr =:= []) orelse (NHdr < NGcSlots)) of
                            true -> al_cons("counted frame [x29-8] header missing or smaller than n-gc-slots", E1b);
                            false -> E1b
                        end
                    end;
                false -> E1b
            end,
            E3 = xa_be_a64_chk_local_refs(RefLbls, DefLbls, E2),
            FinalErrs = lists:reverse(E3),
            al_cons((FinalErrs =:= nil orelse FinalErrs =:= []), FinalErrs)
    end.

%% Run post-emission structural verification on a compiled AArch64 IR function.
xa_be_a64_check_ir_opts(A64IrList, CountedP, NGcSlots, NoguardP) ->
    xa_be_a64_check_ir_full(A64IrList, CountedP, NGcSlots, NoguardP, 0).

%% Run post-emission AArch64 IR verification with stack-guard checking enabled.
xa_be_a64_check_ir(A64IrList, CountedP, NGcSlots) ->
    xa_be_a64_check_ir_opts(A64IrList, CountedP, NGcSlots, nil).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_div(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    Q = A div B,
    case (A rem B =/= 0) andalso ((A < 0) =/= (B < 0)) of
        true -> Q - 1;
        false -> Q
    end;
al_div(A, B) when is_float(A), is_float(B) ->
    A / B.

al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    M = A rem B,
    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of
        true -> M + B;
        false -> M
    end.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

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

al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};
al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).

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

