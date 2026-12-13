% [Alien pure view (erlang) | 195 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_opt_lv_idx_ok_p/5, xa_air_opt_lv_loadx_base/8, xa_air_opt_lv_loadx_op/8, xa_air_opt_lv_byte_op/6, xa_air_opt_lv_other_inv_p/6, xa_air_opt_lv_mem_i64_p/2, xa_air_opt_lv_set_nth/5, xa_air_opt_lv_cmp_op_p/1, xa_air_opt_lv_pure_blk_p/1, xa_air_opt_lv_pure_insts_p/3, xa_air_opt_lv_noncold_pure_p/2, xa_air_opt_lv_mem_counts/5, xa_air_opt_lv_mk_vhdr/8, xa_air_opt_lv_pre_range/5, xa_air_opt_lv_chk_len/5, xa_air_opt_lv_step_iv/5, xa_air_opt_lv_byte_off/6, xa_air_opt_lv_follow_1pred/3, xa_air_opt_lv_find_bparam/4, xa_air_opt_lv_uniq_edge_arg/5, xa_air_opt_lv_uniq_refs_arg/4, xa_air_opt_lv_i32_load/5, xa_air_opt_lv_f32_load/4, xa_air_opt_lv_ext_i32/4, xa_air_opt_lv_red4_i32/4, xa_air_opt_lv_avx2_sel/5, xa_air_opt_lv_avx2_vz/3, xa_air_opt_lv_avx2_hexit/2, xa_air_opt_lv_avx2_eff/1, xa_air_opt_lv_avx2_p/1, xa_air_opt_lv_avx2_unsel/4, xa_air_opt_lv_avx2_strip_fn/1, xa_air_opt_lv_avx2_names/4, xa_air_opt_lv_beq_inc_p/5, xa_air_opt_lv_match_beq/3, xa_air_opt_lv_emit_beq/5, xa_air_opt_lv_beq_body/10, xa_air_opt_lv_red_vop/1, xa_air_opt_lv_match_red_direct/3, xa_air_opt_lv_find_red_param/6, xa_air_opt_lv_fix_tag_cond_p/3, xa_air_opt_lv_chk61_branch/4, xa_air_opt_lv_match_red_chk61/3, xa_air_opt_lv_trap_blk_p/2, xa_air_opt_lv_find_val_bits/4, xa_air_opt_lv_emit_i64_red/5, xa_air_opt_lv_i64_red_body/11, xa_air_opt_lv_i64_red_exit/9, xa_air_opt_lv_map_vop/2, xa_air_opt_lv_map_leaf/8, xa_air_opt_lv_cvt_arg/4, xa_air_opt_lv_f32_fused_root/3, xa_air_opt_lv_map_expr/7, xa_air_opt_lv_map_fused/8, xa_air_opt_lv_f32_fused_load/6, xa_air_opt_lv_f32_fused_leaf/6, xa_air_opt_lv_map_fused_leaves/8, xa_air_opt_lv_fused_bases/2, xa_air_opt_lv_match_i32_mul/5, xa_air_opt_lv_match_axpy/9, xa_air_opt_lv_find_storex/3, xa_air_opt_lv_find_storex_insts/5, xa_air_opt_lv_match_map/3, xa_air_opt_lv_find_pwf_idx/3, xa_air_opt_lv_pwf_store_ok_p/6, xa_air_opt_lv_store_each_iter_p/4, xa_air_opt_lv_no_bypass_p/5, xa_air_opt_lv_succ_ids/2, xa_air_opt_lv_ref_ids/3, xa_air_opt_lv_body_safe_map_p/3, xa_air_opt_lv_slow_blks/5, xa_air_opt_lv_slow_path_p/4, xa_air_opt_lv_setter_rt_p/1, xa_air_opt_lv_box_insts_p/3, xa_air_opt_lv_guarded_preds_p/5, xa_air_opt_lv_slow_guard_p/3, xa_air_opt_lv_probe_of_p/3, xa_air_opt_lv_safe_map_insts_p/3, xa_air_opt_lv_expr_vecs/1, xa_air_opt_lv_mmt_bases/2, xa_air_opt_lv_mat_srcs/9, xa_air_opt_lv_map_wr_chks/5, xa_air_opt_lv_emit_map/5, xa_air_opt_lv_map_prep_sc/8, xa_air_opt_lv_map_sc_val/7, xa_air_opt_lv_map_ovf_kind/2, xa_air_opt_lv_map_ovf_exit/6, xa_air_opt_lv_emit_map_build/11, xa_air_opt_lv_map_wide/1, xa_air_opt_lv_map_arm/14, xa_air_opt_lv_emit_map_dual/11, xa_air_opt_lv_emit_map_w2/11, xa_air_opt_lv_fused_broadcasts/8, xa_air_opt_lv_fused_loads/8, xa_air_opt_lv_fmsub_stores/7, xa_air_opt_lv_fused_map_store/7, xa_air_opt_lv_map_ovf_step/9, xa_air_opt_lv_map_body/15, xa_air_opt_lv_match_i32_sumdot/3, xa_air_opt_lv_find_i32_sd_param/6, xa_air_opt_lv_emit_i32_sumdot/5, xa_air_opt_lv_i32_sd_body/12, xa_air_opt_lv_add_acc/5, xa_air_opt_lv_i32_sd_exit/6, xa_air_opt_lv_mm_dir/6, xa_air_opt_lv_int_mm_br/4, xa_air_opt_lv_find_latch_param/4, xa_air_opt_lv_match_int_mm/3, xa_air_opt_lv_match_i64_mm_chk61/4, xa_air_opt_lv_emit_int_mm/5, xa_air_opt_lv_int_mm_body/13, xa_air_opt_lv_sc_imm/5, xa_air_opt_lv_int_mm_exit/7, xa_air_opt_lv_match_flt_mm/3, xa_air_opt_lv_match_flt_mm_3b/4, xa_air_opt_lv_fmm_cache_p/8, xa_air_opt_lv_fmm_rebox_p/4, xa_air_opt_lv_ret_blk_p/3, xa_air_opt_lv_box_blk_p/3, xa_air_opt_lv_var_uses/5, xa_air_opt_lv_inst_uses/5, xa_air_opt_lv_term_uses/3, xa_air_opt_lv_flat_uses/3, xa_air_opt_lv_emit_flt_mm/5, xa_air_opt_lv_flt_mm_body/12, xa_air_opt_lv_flt_mm_lane/7, xa_air_opt_lv_flt_mm_exit/7, xa_air_opt_lv_mmt_same_p/3, xa_air_opt_lv_mmt_corr/4, xa_air_opt_lv_mmt_preds/4, xa_air_opt_lv_mmt_ref_p/2, xa_air_opt_lv_mmt_edge_arg/3, xa_air_opt_lv_mmt_cmp/2, xa_air_opt_lv_mmt_dmd/3, xa_air_opt_lv_mmt_fwd_ok_p/4, xa_air_opt_lv_mmt_flt/8, xa_air_opt_lv_mmt_flt_node/9, xa_air_opt_lv_mmt_leaves/3, xa_air_opt_lv_mmt_leaves_stk/3, xa_air_opt_lv_mmt_expr/7, xa_air_opt_lv_mmt_bcast/9, xa_air_opt_lv_mmt_emit/7, xa_air_opt_lv_mmt_emit_mm/7, xa_air_opt_lv_mmt_body/12, xa_air_opt_lv_emit_mmt_build/11, xa_air_opt_lv_closed_or_trap_p/5, xa_air_opt_lv_refs_in_or_trap_p/4, xa_air_opt_lv_try_loop/4, xa_air_opt_lv_try_hdrs/4, xa_air_opt_lv_done_vhs/2, xa_air_opt_loop_vec_phase/4, xa_air_opt_lv_st_src/0, xa_air_opt_lv_st_fmm/3, xa_air_opt_lv_st_fn/3, xa_air_opt_lv_st_checks/1, xa_air_opt_loop_idx_sar_u/3, xa_air_opt_loop_lin_sar_u/3, xa_air_s3_collect_defs/4, xa_air_s3_prop_uw/4, xa_air_s3_cmp_op_p/1, xa_air_s3_shl3_fit/4, xa_air_s3_and_shl3/2, xa_air_opt_lv_fr_peel_idx/7, xa_air_opt_lv_fr_ld/4, xa_air_opt_lv_fr_tree/6, xa_air_opt_lv_fr_tree_op/6, xa_air_opt_lv_fr_scan/5, xa_air_opt_lv_fr_cache_la_ok_p/3, xa_air_opt_lv_fr_params/8, xa_air_opt_lv_fr_upd_a/6, xa_air_opt_lv_fr_split_a/7, xa_air_opt_lv_fr_pair_a/4, xa_air_opt_lv_fr_find_a/3, xa_air_opt_lv_fr_match_b/6]).

%% True when indexed memory op scale `isc` and index `idx` access unit-strided lane `u` of stride `sc`: either
%% untagged IV `u` with scale `sc`, or (for 8-byte lanes on a tagged IV) raw tagged bits `X` with scale 1.
% -spec xa_air_opt_lv_idx_ok_p(any(), any(), integer(), any(), any()) -> any().
xa_air_opt_lv_idx_ok_p(Idx, Isc, Sc, Iv, Fx) ->
    case case (Isc =:= Sc) of
        true ->
            xa_air_opt_loop_u_p(Idx, al_at(Iv, 1), al_at(Iv, 2), Fx);
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Sc =:= 8) of
                true ->
                    case al_truthy(al_at(Iv, 2)) of
                        true ->
                            case (Isc =:= 1) of true -> xa_air_opt_loop_x_p(Idx, al_at(Iv, 1), true, Fx); false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when `op` is a `l.loadx` reading a contiguous unit-indexed element of type `ety`, scale `sc`, offset `off`
%% from an invariant vector/string with kind `kind`, using the loop's IV. Returns the base operand or nil.
% -spec xa_air_opt_lv_loadx_base(any(), any(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_loadx_base(Ins, Ety, Sc, Off, Kind, Lp, Iv, Fx) ->
    Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    case ((Op =:= "l.loadx") andalso
        (xa_list_len(Args) =:= 5) andalso
        al_pairp(al_nth(0, Args)) andalso
        (al_car(al_nth(0, Args)) =:= 'imm-type') andalso
        (al_str(al_nth(1, al_nth(0, Args))) =:= Ety) andalso
        (xa_air_opt_loop_imm(al_nth(4, Args)) =:= Off) andalso
        al_truthy(xa_air_opt_lv_idx_ok_p(al_nth(2, Args), xa_air_opt_loop_imm(al_nth(3, Args)), Sc, Iv, Fx)) andalso
        al_truthy(xa_air_opt_licm_var_p(al_nth(1, Args))) andalso
        al_truthy(xa_air_opt_loop_kind_p(xa_air_opt_licm_facts_of(al_nth(1, al_nth(1, Args)), al_at(Fx, 2)), Kind)) andalso
        al_truthy(xa_air_opt_loop_inv_p(al_nth(1, Args), Lp, Fx))) of
        true -> al_nth(1, Args);
        false -> nil
    end.

%% True when operand `a` is `(l.loadx ...)` matching `xa-air-opt-lv-loadx-base`; returns base operand or nil.
% -spec xa_air_opt_lv_loadx_op(any(), any(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_loadx_op(A, Ety, Sc, Off, Kind, Lp, Iv, Fx) ->
    Ins = case al_truthy(xa_air_opt_licm_var_p(A)) of
        true -> xa_air_opt_loop_def(al_nth(1, A), Fx);
        false -> nil
    end,
    case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_loadx_base(Ins, Ety, Sc, Off, Kind, Lp, Iv, Fx)
    end.

%% True when `a` is an `i64` zero-extension of a contiguous `i8` load from `kind` at offset `off`: returns (base .
%% nil) for untagged `(l.zext i64 b)` or (base . t) for tagged `(l.shl (l.zext i64 b) 3)`, else nil.
% -spec xa_air_opt_lv_byte_op(any(), any(), integer(), any(), any(), any()) -> any().
xa_air_opt_lv_byte_op(A, Kind, Off, Lp, Iv, Fx) ->
    Op = xa_air_opt_loop_def_op(A, Fx),
    Args = xa_air_opt_loop_def_args(A, Fx),
    case ((Op =:= "l.zext") andalso (xa_list_len(Args) =:= 2)) of
        true -> B = xa_air_opt_lv_loadx_op(al_nth(1, Args), "i8", 1, Off, Kind, Lp, Iv, Fx),
        case (B =:= nil orelse B =:= []) of
            true -> nil;
            false -> [B]
        end;
        false -> case ((Op =:= "l.shl") andalso
            (xa_list_len(Args) =:= 2) andalso
            (xa_air_opt_loop_imm(al_nth(1, Args)) =:= 3)) of
            true -> Z = al_nth(0, Args),
            Za = case (xa_air_opt_loop_def_op(Z, Fx) =:= "l.zext") of
                true -> xa_air_opt_loop_def_args(Z, Fx);
                false -> nil
            end,
            B_1 = case ((is_list(Za) andalso Za =/= []) andalso (xa_list_len(Za) =:= 2)) of
                true -> xa_air_opt_lv_loadx_op(al_nth(1, Za), "i8", 1, Off, Kind, Lp, Iv, Fx);
                false -> nil
            end,
            case (B_1 =:= nil orelse B_1 =:= []) of
                true -> nil;
                false -> al_cons(B_1, true)
            end;
            false -> nil
        end
    end.

%% Checks that every header parameter of `lp` other than `pidx` and the allowed varying indices `ok-idxs` is loop
%% invariant (passed back unchanged by the latch).
% -spec xa_air_opt_lv_other_inv_p(any(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_other_inv_p(Hps, K, Pidx, OkIdxs, Lp, Fx) ->
    case (Hps =:= nil orelse Hps =:= []) of
        true -> true;
        false -> case ((K =:= Pidx) orelse
            al_truthy(xa_air_opt_lv_mem_i64_p(K, OkIdxs)) orelse
            (al_nth(K, al_at(Lp, 6)) =:= [var, al_nth(0, al_car(Hps))])) of
            true -> xa_air_opt_lv_other_inv_p(al_cdr(Hps), al_wrap((K + 1)), Pidx, OkIdxs, Lp, Fx);
            false -> nil
        end
    end.

%% True when integer `x` appears in list `xs`.
% -spec xa_air_opt_lv_mem_i64_p(integer(), any()) -> any().
xa_air_opt_lv_mem_i64_p(X, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (X =:= al_car(Xs)) of
            true -> true;
            false -> xa_air_opt_lv_mem_i64_p(X, al_cdr(Xs))
        end
    end.

%% Replaces element at index `idx` of list `xs` with `val`.
% -spec xa_air_opt_lv_set_nth(any(), integer(), any(), integer(), any()) -> any().
xa_air_opt_lv_set_nth(Xs, Idx, Val, K, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_lv_set_nth(
                al_cdr(Xs),
                Idx,
                Val,
                al_wrap((K + 1)),
                al_cons(case (K =:= Idx) of
                    true -> Val;
                    false -> al_car(Xs)
                end, Acc)
            )
    end.

%% True when `op` is a pure integer/unsigned/float comparison producing `b1`.
xa_air_opt_lv_cmp_op_p(Op) ->
    ((Op =:= "l.eq") orelse
        (Op =:= "l.ne") orelse
        (Op =:= "l.lt") orelse
        (Op =:= "l.le") orelse
        (Op =:= "l.gt") orelse
        (Op =:= "l.ge") orelse
        (Op =:= "l.ult") orelse
        (Op =:= "l.ule") orelse
        (Op =:= "l.ugt") orelse
        (Op =:= "l.uge") orelse
        (Op =:= "l.fcmp")).

%% True when a block contains no calls, allocs, stores, or region/sync ops (pure reads/ALU/comparisons only).
xa_air_opt_lv_pure_blk_p(Blk) ->
    xa_air_opt_lv_pure_insts_p(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk))).

%% Tail-recursive instruction scan for xa-air-opt-lv-pure-blk-p.
% -spec xa_air_opt_lv_pure_insts_p(any(), integer(), integer()) -> any().
xa_air_opt_lv_pure_insts_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Insts, I))),
            case ((xa_air_opt_licm_op_class(Op) =:= pure) orelse
                al_truthy(xa_air_opt_lv_cmp_op_p(Op)) orelse
                (Op =:= "l.load") orelse
                (Op =:= "l.loadx") orelse
                (Op =:= "l.mul.ovf")) of
                true -> xa_air_opt_lv_pure_insts_p(Insts, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% True when every non-cold block in `bids` is pure (no calls, allocs, stores, or region/sync ops).
xa_air_opt_lv_noncold_pure_p(Bids, Blocks) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> true;
        false ->
            Blk = al_at(Blocks, al_car(Bids)),
            case (al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "cold")) orelse
                al_truthy(xa_air_opt_lv_pure_blk_p(Blk))) of
                true -> xa_air_opt_lv_noncold_pure_p(al_cdr(Bids), Blocks);
                false -> nil
            end
    end.

%% Counts `l.loadx` and `l.storex` instructions in `blk`: returns `(nloads . nstores)`.
% -spec xa_air_opt_lv_mem_counts(any(), integer(), integer(), integer(), integer()) -> any().
xa_air_opt_lv_mem_counts(Insts, I, N, Nl, Ns) ->
    case (I >= N) of
        true -> al_cons(Nl, Ns);
        false ->
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Insts, I))),
            xa_air_opt_lv_mem_counts(
                Insts,
                al_wrap((I + 1)),
                N,
                case (Op =:= "l.loadx") of
                    true -> al_wrap((Nl + 1));
                    false -> Nl
                end,
                case (Op =:= "l.storex") of
                    true -> al_wrap((Ns + 1));
                    false -> Ns
                end
            )
    end.

%% Builds the common vector loop header block `vhdr`: params copied from `H` (plus `extra-ps`), tests `X <= lim_v`,
%% branches to `vbody` or `exit-ref`. Returns `(vhdr-blk vhdr-name h-vars extra-vars xv taken)`.
xa_air_opt_lv_mk_vhdr(Lp, Iv, Fx, LimV, ExtraPs, VbodyName, ExitRefFn, Taken) ->
    Hps = xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))),
    Vn = xa_air_opt_loop_fresh_blk(al_at(Lp, 5), "_vec", 0, al_at(Fx, 1), Taken),
    R = xa_air_opt_loop_name_vals(Hps, Fx, #{}, al_put(Taken, Vn, true)),
    Vps = xa_air_opt_loop_ren_params(Hps, al_car(R), nil),
    Hvars = xa_air_opt_loop_param_vars(Vps, nil),
    Evars = xa_air_opt_loop_param_vars(ExtraPs, nil),
    Ms0 = xa_air_opt_loop_ms(al_cdr(R)),
    Ivop = al_nth(al_at(Iv, 0), Hvars),
    Xv = case al_truthy(al_at(Iv, 2)) of
        true -> xa_air_opt_loop_emit(Ms0, "lv_vx", "i64", "l.val.bits", [Ivop], Fx);
        false -> al_cons(Ivop, Ms0)
    end,
    Cv = xa_air_opt_loop_emit(al_cdr(Xv), "lv_vc", "b1", "l.le", [al_car(Xv), LimV], Fx),
    Eref = case is_list(ExitRefFn) of
        true -> ['blk-ref', ExitRefFn, (Hvars ++ Evars)];
        false -> ['blk-ref', al_at(Lp, 5), Hvars]
    end,
    Term = xa_air_mk_term("br", [al_car(Cv), ['blk-ref', VbodyName, nil], Eref], nil, nil),
    Blk = xa_air_mk_blk(
        -1,
        Vn,
        (Vps ++ ExtraPs),
        xa_air_list_to_vec(lists:reverse(al_at(al_cdr(Cv), 0))),
        Term,
        ["loop-header"]
    ),
    [Blk, Vn, Hvars, Evars, al_car(Xv), al_at(al_cdr(Cv), 1)].

%% Emits the common vector preheader range checks (`b0 >= 0`, `lim_v = L - W*step`, `lim_v < L`, `b0 <= lim_v`, `L +
%% step > L`, and `u_hi = untag(L - 1)`): returns `#(conds lim_v ml uhi ms)` or nil.
% -spec xa_air_opt_lv_pre_range(any(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_pre_range(Lp, Iv, Fx, Dk, W) ->
    Am = al_at(Dk, 2),
    Pval = al_at(Iv, 2),
    Step = al_at(Iv, 5),
    Wstep = al_wrap((W * Step)),
    B0 = xa_air_opt_loop_b0(Iv, Dk, xa_air_opt_loop_ms(al_at(Dk, 3)), Fx),
    Ml = xa_air_opt_loop_mat(al_at(Iv, 4), Lp, Fx, Am, al_cdr(B0), 0),
    case (Ml =:= nil orelse Ml =:= []) of
        true -> nil;
        false ->
            C1 = xa_air_opt_loop_emit(al_cdr(Ml), "lv_nn", "b1", "l.ge", [al_car(B0), ['imm-i', 0]], Fx),
            Limv = xa_air_opt_loop_emit(al_cdr(C1), "lv_vl", "i64", "l.sub", [al_car(Ml), ['imm-i', Wstep]], Fx),
            C2 = xa_air_opt_loop_emit(al_cdr(Limv), "lv_vw", "b1", "l.lt", [al_car(Limv), al_car(Ml)], Fx),
            C3 = xa_air_opt_loop_emit(al_cdr(C2), "lv_vt", "b1", "l.le", [al_car(B0), al_car(Limv)], Fx),
            Lc = xa_air_opt_loop_emit(al_cdr(C3), "lv_lc", "i64", "l.add", [al_car(Ml), ['imm-i', Step]], Fx),
            C4 = xa_air_opt_loop_emit(al_cdr(Lc), "lv_nw", "b1", "l.gt", [al_car(Lc), al_car(Ml)], Fx),
            Lm1 = xa_air_opt_loop_emit(al_cdr(C4), "lv_m1", "i64", "l.sub", [al_car(Ml), ['imm-i', 1]], Fx),
            Uhi = case al_truthy(Pval) of
                true -> xa_air_opt_loop_emit(al_cdr(Lm1), "lv_uh", "i64", "l.sar", [al_car(Lm1), ['imm-i', 3]], Fx);
                false -> Lm1
            end,
            al_vec([
                [al_car(C1), al_car(C2), al_car(C3), al_car(C4)],
                al_car(Limv),
                al_car(Ml),
                al_car(Uhi),
                al_cdr(Uhi)
            ])
    end.

%% Emits a bounds check `uhi < len(v)` for vector/string `v` (length offset `loff`: 3 for pvec, 6 for string): returns
%% `(cond . state)`.
% -spec xa_air_opt_lv_chk_len(any(), integer(), any(), any(), any()) -> any().
xa_air_opt_lv_chk_len(V, Loff, Uhi, Ms, Fx) ->
    Ln = xa_air_opt_loop_emit(Ms, "lv_ln", "i64", "l.load", [['imm-type', "i64"], V, ['imm-i', Loff]], Fx),
    xa_air_opt_loop_emit(al_cdr(Ln), "lv_bl", "b1", "l.lt", [Uhi, al_car(Ln)], Fx).

%% Emits the vector IV advance `i_v + w*step` (re-tagged if `pval`): returns `(iv-next . state)`.
% -spec xa_air_opt_lv_step_iv(any(), any(), integer(), any(), any()) -> any().
xa_air_opt_lv_step_iv(Xv, Iv, W, Ms, Fx) ->
    Xn = xa_air_opt_loop_emit(Ms, "lv_vn", "i64", "l.add", [Xv, ['imm-i', al_wrap((W * al_at(Iv, 5)))]], Fx),
    case al_truthy(al_at(Iv, 2)) of
        true -> xa_air_opt_loop_emit(al_cdr(Xn), "lv_vf", "val", "l.fix.word", [al_car(Xn)], Fx);
        false -> Xn
    end.

%% Emits the byte offset `base_off + idx*sc` for vector load/store (`sc` in 1, 4, 8): returns `(off . state)`.
% -spec xa_air_opt_lv_byte_off(any(), any(), integer(), integer(), any(), any()) -> any().
xa_air_opt_lv_byte_off(Xv, Iv, Sc, Boff, Ms, Fx) ->
    case (Sc =:= 8) of
        true -> case al_truthy(al_at(Iv, 2)) of
            true -> xa_air_opt_loop_emit(Ms, "lv_of", "i64", "l.add", [Xv, ['imm-i', Boff]], Fx);
            false ->
                Sh = xa_air_opt_loop_emit(Ms, "lv_sh", "i64", "l.shl", [Xv, ['imm-i', 3]], Fx),
                xa_air_opt_loop_emit(al_cdr(Sh), "lv_of", "i64", "l.add", [al_car(Sh), ['imm-i', Boff]], Fx)
        end;
        false -> case (Sc =:= 4) of
            true -> S = case al_truthy(al_at(Iv, 2)) of
                true -> xa_air_opt_loop_emit(Ms, "lv_s4", "i64", "l.sar", [Xv, ['imm-i', 1]], Fx);
                false -> xa_air_opt_loop_emit(Ms, "lv_s4", "i64", "l.shl", [Xv, ['imm-i', 2]], Fx)
            end,
            xa_air_opt_loop_emit(al_cdr(S), "lv_of", "i64", "l.add", [al_car(S), ['imm-i', Boff]], Fx);
            false -> U = case al_truthy(al_at(Iv, 2)) of
                true -> xa_air_opt_loop_emit(Ms, "lv_vu", "i64", "l.sar", [Xv, ['imm-i', 3]], Fx);
                false -> al_cons(Xv, Ms)
            end,
            xa_air_opt_loop_emit(al_cdr(U), "lv_of", "i64", "l.add", [al_car(U), ['imm-i', Boff]], Fx)
        end
    end.

%% Resolves a single-predecessor non-header block parameter `(var vn)` inside `lp` to its unique incoming argument.
xa_air_opt_lv_follow_1pred(Op, Lp, Fx) ->
    case (not al_truthy(xa_air_opt_licm_var_p(Op))) of
        true -> Op;
        false ->
            Vn = al_nth(1, Op),
            Blocks = al_at(Fx, 0),
            Hit = xa_air_opt_lv_find_bparam(al_at(Lp, 2), al_at(Lp, 0), Blocks, Vn),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> Op;
                false ->
                    Arg = xa_air_opt_lv_uniq_edge_arg(al_at(Lp, 2), Blocks, al_car(Hit), al_cdr(Hit), nil),
                    case ((Arg =:= nil orelse Arg =:= []) orelse (Arg =:= many)) of
                        true -> Op;
                        false -> Arg
                    end
            end
    end.

%% Finds non-header block `(bname . pidx)` defining block param `vn`, or nil.
xa_air_opt_lv_find_bparam(Bids, H, Blocks, Vn) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> nil;
        false -> case (al_car(Bids) =:= H) of
            true -> xa_air_opt_lv_find_bparam(al_cdr(Bids), H, Blocks, Vn);
            false -> Blk = al_at(Blocks, al_car(Bids)),
            Idx = xa_air_opt_loop_param_idx(xa_air_blk_params(Blk), Vn, 0),
            case (Idx >= 0) of
                true -> al_cons(xa_air_blk_name(Blk), Idx);
                false -> xa_air_opt_lv_find_bparam(al_cdr(Bids), H, Blocks, Vn)
            end
        end
    end.

%% Scans block refs in `bids` targeting `bname` and returns the unique `pidx`-th arg, nil if none, or 'many.
% -spec xa_air_opt_lv_uniq_edge_arg(any(), any(), any(), integer(), any()) -> any().
xa_air_opt_lv_uniq_edge_arg(Bids, Blocks, Bname, Pidx, Found) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Found;
        false ->
            R = xa_air_opt_lv_uniq_refs_arg(
                xa_air_opt_loop_blk_refs(al_at(Blocks, al_car(Bids))),
                Bname,
                Pidx,
                Found
            ),
            case (R =:= many) of
                true -> many;
                false -> xa_air_opt_lv_uniq_edge_arg(al_cdr(Bids), Blocks, Bname, Pidx, R)
            end
    end.

%% Scans block refs list for edges targeting `bname` and extracts `pidx`-th arg.
% -spec xa_air_opt_lv_uniq_refs_arg(any(), any(), integer(), any()) -> any().
xa_air_opt_lv_uniq_refs_arg(Refs, Bname, Pidx, Found) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> Found;
        false ->
            Rf = al_car(Refs),
            case (al_nth(1, Rf) =:= Bname) of
                true ->
                    case (not (Found =:= nil orelse Found =:= [])) of
                        true -> many;
                        false -> xa_air_opt_lv_uniq_refs_arg(al_cdr(Refs), Bname, Pidx, al_nth(Pidx, al_nth(2, Rf)))
                    end;
                false -> xa_air_opt_lv_uniq_refs_arg(al_cdr(Refs), Bname, Pidx, Found)
            end
    end.

%% Matches an `i32-vec` load: untagged `(l.sext i64 (l.loadx i32 ...))` when `tag-p = nil`, or tagged `(l.shl ... 3)`
%% when `tag-p = t`. Returns the base vector operand or nil.
xa_air_opt_lv_i32_load(A, TagP, Lp, Iv, Fx) ->
    S = case al_truthy(TagP) of
        true ->
            case ((xa_air_opt_loop_def_op(A, Fx) =:= "l.shl") andalso
                (al_nth(1, xa_air_opt_loop_def_args(A, Fx)) =:= ['imm-i', 3])) of
                true -> al_nth(0, xa_air_opt_loop_def_args(A, Fx));
                false -> nil
            end;
        false -> A
    end,
    case ((not (S =:= nil orelse S =:= [])) andalso
        (xa_air_opt_loop_def_op(S, Fx) =:= "l.sext") andalso
        (xa_list_len(xa_air_opt_loop_def_args(S, Fx)) =:= 2)) of
        true ->
            xa_air_opt_lv_loadx_op(
                al_nth(1, xa_air_opt_loop_def_args(S, Fx)),
                "i32",
                4,
                11,
                "i32-vec",
                Lp,
                Iv,
                Fx
            );
        false -> nil
    end.

%% Matches an `f32-vec` load: `(l.cvt.f64.f32 (l.loadx f32 ...))` or direct `(l.loadx f32 ...)`. Returns base or nil.
xa_air_opt_lv_f32_load(A, Lp, Iv, Fx) ->
    Op = xa_air_opt_loop_def_op(A, Fx),
    Args = xa_air_opt_loop_def_args(A, Fx),
    case ((Op =:= "l.cvt.f64.f32") andalso (xa_list_len(Args) =:= 1)) of
        true -> xa_air_opt_lv_loadx_op(al_car(Args), "f32", 4, 11, "f32-vec", Lp, Iv, Fx);
        false -> xa_air_opt_lv_loadx_op(A, "f32", 4, 11, "f32-vec", Lp, Iv, Fx)
    end.

%% Extracts lane `k` of a `(vec i32 4)` and sign-extends it to `i64`: returns `(i64-op . state)`.
% -spec xa_air_opt_lv_ext_i32(any(), integer(), any(), any()) -> any().
xa_air_opt_lv_ext_i32(Vop, K, Ms, Fx) ->
    E = xa_air_opt_loop_emit(Ms, "lv_e32", "i32", "v.extract", [['imm-type', "i32"], Vop, ['imm-i', K]], Fx),
    xa_air_opt_loop_emit(al_cdr(E), "lv_sx", "i64", "l.sext", [['imm-type', "i64"], al_car(E)], Fx).

%% Reduces all 4 lanes of a `(vec i32 4)` with `l.or` (or `l.add` when `rop = "l.add"`): returns `(i64-op . state)`.
xa_air_opt_lv_red4_i32(Vop, Rop, Ms, Fx) ->
    E0 = xa_air_opt_lv_ext_i32(Vop, 0, Ms, Fx),
    E1 = xa_air_opt_lv_ext_i32(Vop, 1, al_cdr(E0), Fx),
    E2 = xa_air_opt_lv_ext_i32(Vop, 2, al_cdr(E1), Fx),
    E3 = xa_air_opt_lv_ext_i32(Vop, 3, al_cdr(E2), Fx),
    R0 = xa_air_opt_loop_emit(al_cdr(E3), "lv_r0", "i64", Rop, [al_car(E0), al_car(E1)], Fx),
    R1 = xa_air_opt_loop_emit(al_cdr(R0), "lv_r1", "i64", Rop, [al_car(E2), al_car(E3)], Fx),
    xa_air_opt_loop_emit(al_cdr(R1), "lv_r2", "i64", Rop, [al_car(R0), al_car(R1)], Fx).

%% Select block `sel-nm` of a dual-width rewrite: `(l.cpu.has (sym avx2-fma))` picks the 256-bit arm `t-nm` or the
%% 128-bit arm `f-nm`; marked `lv-avx2` for xa-air-opt-lv-avx2-strip-fn. Returns (blk . taken).
xa_air_opt_lv_avx2_sel(SelNm, TNm, FNm, Taken, Fx) ->
    E = xa_air_opt_loop_emit(
        xa_air_opt_loop_ms(Taken),
        "lv_hx",
        "b1",
        "l.cpu.has",
        [['imm-sym', "avx2-fma"]],
        Fx
    ),
    al_cons(xa_air_mk_blk(
    -1,
    SelNm,
    nil,
    xa_air_list_to_vec(lists:reverse(al_at(al_cdr(E), 0))),
    xa_air_mk_term("br", [al_car(E), ['blk-ref', TNm, nil], ['blk-ref', FNm, nil]], nil, nil),
    ["lv-avx2"]
), al_at(al_cdr(E), 1)).

%% Exit block `vz-nm` of a 256-bit arm: `v.zeroupper` (no YMM value is live past the loop), then the original loop
%% header `href-nm` with the vector header's own parameters `hvars` (in scope: the header is the only predecessor), so
%% any edge copies run after the upper halves are clean.
xa_air_opt_lv_avx2_vz(VzNm, HrefNm, Hvars) ->
    xa_air_mk_blk(
        -1,
        VzNm,
        nil,
        al_vec([xa_air_mk_inst(nil, "v.zeroupper", nil, nil, nil, nil)]),
        xa_air_opt_loop_jump(['blk-ref', HrefNm, Hvars]),
        nil
    ).

%% Vector header block `b` (a `br c body exit`) with its exit edge redirected to the argument-free block `vz-nm`.
xa_air_opt_lv_avx2_hexit(B, VzNm) ->
    Ta = xa_air_term_args(xa_air_blk_term(B)),
    xa_air_mk_blk(
        xa_air_blk_id(B),
        xa_air_blk_name(B),
        xa_air_blk_params(B),
        xa_air_blk_insts(B),
        xa_air_mk_term("br", [al_nth(0, Ta), al_nth(1, Ta), ['blk-ref', VzNm, nil]], nil, nil),
        xa_air_blk_attrs(B)
    ).

%% Function `fn` (just given a dual-width rewrite) with the `sync` effect bit (128) of its `v.zeroupper` exit added to
%% its declared effects, which must cover every effect its instructions use.
xa_air_opt_lv_avx2_eff(Fn) ->
    E = xa_air_fn_effects(Fn),
    xa_air_mk_fn(
        xa_air_fn_name(Fn),
        xa_air_fn_params(Fn),
        xa_air_fn_rets(Fn),
        (case is_number(E) of
            true -> E;
            false -> 0
        end bor 128),
        xa_air_fn_caps(Fn),
        xa_air_fn_blocks(Fn),
        xa_air_fn_valtbl(Fn),
        xa_air_fn_valord(Fn),
        xa_air_fn_blkidx(Fn),
        xa_air_fn_attrs(Fn)
    ).

%% True when AIR-L function `fn` holds a dual-width `lv-avx2` select.
xa_air_opt_lv_avx2_p(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true ->
            xa_air_opt_loop_attr_any_p(Blocks, 0, al_len(Blocks), "lv-avx2");
        false -> nil
    end.

%% The blocks `b..nb-1` with every `lv-avx2` select `br c A F` replaced by an unmarked `jump F` (its 128-bit arm)
%% keeping its instructions, as a list.
% -spec xa_air_opt_lv_avx2_unsel(any(), integer(), integer(), any()) -> any().
xa_air_opt_lv_avx2_unsel(Blocks, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            xa_air_opt_lv_avx2_unsel(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                al_cons(case (al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "lv-avx2")) andalso
                    (not (Term =:= nil orelse Term =:= [])) andalso
                    (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "br") andalso
                    (xa_list_len(Targs) =:= 3)) of
                    true ->
                        xa_air_mk_blk(
                            xa_air_blk_id(Blk),
                            xa_air_blk_name(Blk),
                            xa_air_blk_params(Blk),
                            xa_air_blk_insts(Blk),
                            xa_air_opt_loop_jump(al_nth(2, Targs)),
                            nil
                        );
                    false -> Blk
                end, Acc)
            )
    end.

%% Function `fn` with every dual-width select statically sent to its 128-bit arm: the 256-bit loops become unreachable
%% and are removed, and so is the dead CPU test. Run by every backend without 256-bit vectors (AArch64, wasm32) before
%% lowering, and by x86-64 when a 256-bit value would not stay in a register. A 256-bit arm still reachable afterwards
%% is a compiler error (fail closed).
xa_air_opt_lv_avx2_strip_fn(Fn) ->
    case (not al_truthy(xa_air_opt_lv_avx2_p(Fn))) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            Rw = xa_air_opt_lv_avx2_names(Blocks, 0, Nb, #{}),
            F1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, xa_air_list_to_vec(xa_air_opt_lv_avx2_unsel(Blocks, 0, Nb, nil)))),
            B1 = xa_air_fn_blocks(F1),
            N1 = al_len(B1),
            case al_truthy(xa_air_opt_loop_attr_any_p(B1, 0, N1, "lv-avx2")) of
                true -> error(("loop-opt: AVX2 select not removable in " ++ al_str(xa_air_fn_name(Fn))));
                false ->
                    xa_air_opt_rebuild_fn(
                        F1,
                        xa_air_list_to_vec(xa_air_opt_loop_dce_blks(B1, 0, N1, Rw, xa_air_pwf_uses(B1, 0, N1, #{}), nil))
                    )
            end
    end.

%% Names of the `lv-avx2` blocks of `b..nb-1` as a set.
% -spec xa_air_opt_lv_avx2_names(any(), integer(), integer(), any()) -> any().
xa_air_opt_lv_avx2_names(Blocks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false -> case al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_at(Blocks, B)), "lv-avx2")) of
            true -> xa_air_opt_lv_avx2_names(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                al_put(M, xa_air_blk_name(al_at(Blocks, B)), true)
            );
            false -> xa_air_opt_lv_avx2_names(Blocks, al_wrap((B + 1)), Nb, M)
        end
    end.

%% Matches an accumulator increment block `iblk`: computes `acc + step` (8 for tagged `val`, 1 for `i64`) and jumps to
%% `jname` with that single result. Returns `acc-val-p` (t or nil) or 'no.
xa_air_opt_lv_beq_inc_p(Iblk, Jname, AccNm, AccVal, Fx) ->
    Term = xa_air_blk_term(Iblk),
    Args = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    case (not (al_truthy(xa_air_opt_lv_pure_blk_p(Iblk)) andalso
        (not (Term =:= nil orelse Term =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "jump") andalso
        (xa_list_len(Args) =:= 1) andalso
        (al_nth(1, al_car(Args)) =:= Jname) andalso
        (xa_list_len(al_nth(2, al_car(Args))) =:= 1))) of
        true -> nil;
        false ->
            V = al_car(al_nth(2, al_car(Args))),
            St = xa_air_opt_loop_plain_step(V, AccNm, AccVal, Fx),
            (St =:= case al_truthy(AccVal) of
    true -> 8;
    false -> 1
end)
    end.

%% Recognizes a 16-wide byte-equal-count loop: returns `#(src tgt tagged-cmp off loff acc-idx acc-val)` or nil.
xa_air_opt_lv_match_beq(Lp, Iv, Fx) ->
    Blocks = al_at(Fx, 0),
    Blkidx = al_at(Fx, 1),
    Bids = al_at(Lp, 2),
    Tbid = maps:get(al_nth(1, al_at(Iv, 6)), Blkidx, nil),
    Tblk = case is_number(Tbid) of
        true -> al_at(Blocks, Tbid);
        false -> nil
    end,
    Tterm = case (Tblk =:= nil orelse Tblk =:= []) of
        true -> nil;
        false -> xa_air_blk_term(Tblk)
    end,
    Targs = case (Tterm =:= nil orelse Tterm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tterm)
    end,
    case ((xa_list_len(Bids) =:= 2) andalso is_number(Tbid) andalso (Tbid =:= al_at(Lp, 3))) of
        true -> xa_air_opt_lv_match_beq_sel(Lp, Iv, Fx, Tblk, Tterm);
        false -> case (not ((xa_list_len(Bids) =:= 4) andalso
            (not (Tblk =:= nil orelse Tblk =:= [])) andalso
            al_truthy(xa_air_opt_lv_pure_blk_p(Tblk)) andalso
            (xa_air_opt_lv_mem_counts(xa_air_blk_insts(Tblk), 0, al_len(xa_air_blk_insts(Tblk)), 0, 0) =:= al_cons(1, 0)) andalso
            (not (Tterm =:= nil orelse Tterm =:= [])) andalso
            (xa_air_opt_licm_opstr(xa_air_term_op(Tterm)) =:= "br") andalso
            (xa_list_len(Targs) =:= 3) andalso
            (xa_air_opt_loop_def_op(al_nth(0, Targs), Fx) =:= "l.eq"))) of
            true -> nil;
            false -> Eqa = xa_air_opt_loop_def_args(al_nth(0, Targs), Fx),
            B0 = xa_air_opt_lv_byte_op(al_nth(0, Eqa), "u8-vec", 11, Lp, Iv, Fx),
            B1 = case (B0 =:= nil orelse B0 =:= []) of
                true -> xa_air_opt_lv_byte_op(al_nth(0, Eqa), "string", 14, Lp, Iv, Fx);
                false -> nil
            end,
            B2 = case ((B0 =:= nil orelse B0 =:= []) andalso (B1 =:= nil orelse B1 =:= [])) of
                true -> xa_air_opt_lv_byte_op(al_nth(1, Eqa), "u8-vec", 11, Lp, Iv, Fx);
                false -> nil
            end,
            B3 = case ((B0 =:= nil orelse B0 =:= []) andalso
                (B1 =:= nil orelse B1 =:= []) andalso
                (B2 =:= nil orelse B2 =:= [])) of
                true -> xa_air_opt_lv_byte_op(al_nth(1, Eqa), "string", 14, Lp, Iv, Fx);
                false -> nil
            end,
            Bt = case (not (B0 =:= nil orelse B0 =:= [])) of
                true -> B0;
                false -> case (not (B1 =:= nil orelse B1 =:= [])) of
                    true -> B1;
                    false -> case (not (B2 =:= nil orelse B2 =:= [])) of
                        true -> B2;
                        false -> B3
                    end
                end
            end,
            StrP = ((not (B1 =:= nil orelse B1 =:= [])) orelse (not (B3 =:= nil orelse B3 =:= []))),
            Tgt = case ((not (B0 =:= nil orelse B0 =:= [])) orelse (not (B1 =:= nil orelse B1 =:= []))) of
                true -> al_nth(1, Eqa);
                false -> al_nth(0, Eqa)
            end,
            Inm = al_nth(1, al_nth(1, Targs)),
            Jnm = al_nth(1, al_nth(2, Targs)),
            Jargs = al_nth(2, al_nth(2, Targs)),
            Ibid = maps:get(Inm, Blkidx, nil),
            Jbid = maps:get(Jnm, Blkidx, nil),
            Jblk = case is_number(Jbid) of
                true -> al_at(Blocks, Jbid);
                false -> nil
            end,
            Jps = case (Jblk =:= nil orelse Jblk =:= []) of
                true -> nil;
                false -> xa_air_blk_params(Jblk)
            end,
            Hps = xa_air_blk_params(al_at(Blocks, al_at(Lp, 0))),
            case (not ((not (Bt =:= nil orelse Bt =:= [])) andalso
                al_truthy(xa_air_opt_loop_inv_i64_p(Tgt, Lp, Fx)) andalso
                is_number(Ibid) andalso
                is_number(Jbid) andalso
                (Jbid =:= al_at(Lp, 3)) andalso
                (xa_list_len(Jps) =:= 1) andalso
                (al_len(xa_air_blk_insts(Jblk)) =:= 0) andalso
                (xa_list_len(Jargs) =:= 1) andalso
                al_truthy(xa_air_opt_licm_var_p(al_car(Jargs))))) of
                true -> nil;
                false ->
                    Anm = al_nth(1, al_car(Jargs)),
                    Aidx = xa_air_opt_loop_param_idx(Hps, Anm, 0),
                    Aty = case (Aidx >= 0) of
                        true -> al_nth(1, al_nth(Aidx, Hps));
                        false -> nil
                    end,
                    Aval = (Aty =:= "val"),
                    case ((Aidx >= 0) andalso
                        (not (Aidx =:= al_at(Iv, 0))) andalso
                        ((Aty =:= "i64") orelse
                            (al_truthy(Aval) andalso al_truthy(xa_air_opt_loop_fix_param_p(Anm, Lp, Fx)))) andalso
                        (al_nth(Aidx, al_at(Lp, 6)) =:= [var, al_nth(0, al_car(Jps))]) andalso
                        al_truthy(xa_air_opt_lv_other_inv_p(Hps, 0, al_at(Iv, 0), [Aidx], Lp, Fx)) andalso
                        al_truthy(xa_air_opt_lv_beq_inc_p(al_at(Blocks, Ibid), Jnm, Anm, Aval, Fx))) of
                        true ->
                            al_vec([
                                al_car(Bt),
                                Tgt,
                                al_cdr(Bt),
                                case al_truthy(StrP) of
                                    true -> 14;
                                    false -> 11
                                end,
                                case al_truthy(StrP) of
                                    true -> 6;
                                    false -> 3
                                end,
                                Aidx,
                                Aval
                            ]);
                        false -> nil
                    end
            end
        end
    end.

%% Emits the 16-wide `v16i8` byte-equal-count loop in front of `lp`: returns `(new-fn . vhdr-name)` or nil.
xa_air_opt_lv_emit_beq(Fn, Fx, Lp, Iv, Spec) ->
    Dk = xa_air_opt_loop_disp(Lp, Fx, #{}),
    Am = al_at(Dk, 2),
    Pr = xa_air_opt_lv_pre_range(Lp, Iv, Fx, Dk, 16),
    Msrc = case (Pr =:= nil orelse Pr =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_mat(al_at(Spec, 0), Lp, Fx, Am, al_at(Pr, 4), 0)
    end,
    Mtgt = case (Msrc =:= nil orelse Msrc =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_mat(al_at(Spec, 1), Lp, Fx, Am, al_cdr(Msrc), 0)
    end,
    case (Mtgt =:= nil orelse Mtgt =:= []) of
        true -> nil;
        false ->
            Tlow = case al_truthy(al_at(Spec, 2)) of
                true -> xa_air_opt_loop_emit(al_cdr(Mtgt), "lv_tl", "i64", "l.and", [al_car(Mtgt), ['imm-i', 7]], Fx);
                false -> al_cons(nil, al_cdr(Mtgt))
            end,
            Ctag = case al_truthy(al_at(Spec, 2)) of
                true -> xa_air_opt_loop_emit(al_cdr(Tlow), "lv_tf", "b1", "l.eq", [al_car(Tlow), ['imm-i', 0]], Fx);
                false -> al_cons(nil, al_cdr(Tlow))
            end,
            Tgu = case al_truthy(al_at(Spec, 2)) of
                true -> xa_air_opt_loop_emit(al_cdr(Ctag), "lv_tu", "i64", "l.sar", [al_car(Mtgt), ['imm-i', 3]], Fx);
                false -> Mtgt
            end,
            Ct = xa_air_opt_loop_emit(al_cdr(Tgu), "lv_tb", "b1", "l.ult", [al_car(Tgu), ['imm-i', 256]], Fx),
            Cl = xa_air_opt_lv_chk_len(al_car(Msrc), al_at(Spec, 4), al_at(Pr, 3), al_cdr(Ct), Fx),
            Vt = xa_air_opt_loop_emit(
                al_cdr(Cl),
                "lv_vt",
                [vec, "i8", 16],
                "v.broadcast",
                [['imm-type', [vec, "i8", 16]], al_car(Tgu)],
                Fx
            ),
            Cs0 = [al_car(Ct) | al_cons(al_car(Cl), al_at(Pr, 0))],
            Cs = case al_truthy(al_at(Spec, 2)) of
                true -> al_cons(al_car(Ctag), Cs0);
                false -> Cs0
            end,
            All = xa_air_opt_loop_all(Cs, al_cdr(Vt), Fx),
            VbNm = xa_air_opt_loop_fresh_blk(al_at(Lp, 5), "_vb", 0, al_at(Fx, 1), al_at(al_cdr(All), 1)),
            Vh = xa_air_opt_lv_mk_vhdr(
                Lp,
                Iv,
                Fx,
                al_at(Pr, 1),
                nil,
                VbNm,
                nil,
                al_put(al_at(al_cdr(All), 1), VbNm, true)
            ),
            Vbody = xa_air_opt_lv_beq_body(
                VbNm,
                al_nth(1, Vh),
                al_nth(2, Vh),
                al_nth(4, Vh),
                al_car(Msrc),
                al_car(Vt),
                Iv,
                Spec,
                Fx,
                al_nth(5, Vh)
            ),
            Dps = xa_air_opt_loop_param_vars(al_at(Dk, 1), nil),
            Dterm = xa_air_mk_term(
                "br",
                [al_car(All), ['blk-ref', al_nth(1, Vh), Dps], ['blk-ref', al_at(Lp, 5), Dps]],
                nil,
                nil
            ),
            Dblk = xa_air_opt_loop_disp_blk(Dk, al_cdr(All), Dterm),
            al_cons(xa_air_opt_loop_assemble(Fn, Fx, Lp, #{}, [Dblk, al_nth(0, Vh), Vbody], al_at(Dk, 0)), al_nth(1, Vh))
    end.

%% Builds the 16-wide `v16i8` loop body block for byte-equal-count.
xa_air_opt_lv_beq_body(VbNm, VhNm, Hvars, Xv, Msrc, Vt, Iv, Spec, Fx, Taken) ->
    Ms0 = xa_air_opt_loop_ms(Taken),
    U = case al_truthy(al_at(Iv, 2)) of
        true -> xa_air_opt_loop_emit(Ms0, "lv_vu", "i64", "l.sar", [Xv, ['imm-i', 3]], Fx);
        false -> al_cons(Xv, Ms0)
    end,
    Off = xa_air_opt_loop_emit(al_cdr(U), "lv_vo", "i64", "l.add", [al_car(U), ['imm-i', al_at(Spec, 3)]], Fx),
    Ld = xa_air_opt_loop_emit(
        al_cdr(Off),
        "lv_vl",
        [vec, "i8", 16],
        "v.load",
        [['imm-type', [vec, "i8", 16]], Msrc, al_car(Off)],
        Fx
    ),
    Eq = xa_air_opt_loop_emit(al_cdr(Ld), "lv_ve", [vec, "i8", 16], "v.cmpeq", [al_car(Ld), Vt], Fx),
    Mk = xa_air_opt_loop_emit(
        al_cdr(Eq),
        "lv_vm",
        "i64",
        "v.movemask",
        [['imm-type', [vec, "i8", 16]], al_car(Eq)],
        Fx
    ),
    Pc = xa_air_opt_loop_emit(al_cdr(Mk), "lv_vp", "i64", "l.popcnt", [al_car(Mk)], Fx),
    Aidx = al_at(Spec, 5),
    Av = al_nth(Aidx, Hvars),
    An = case al_truthy(al_at(Spec, 6)) of
        true ->
            P8 = xa_air_opt_loop_emit(al_cdr(Pc), "lv_p8", "i64", "l.shl", [al_car(Pc), ['imm-i', 3]], Fx),
            Ab = xa_air_opt_loop_emit(al_cdr(P8), "lv_ab", "i64", "l.val.bits", [Av], Fx),
            As = xa_air_opt_loop_emit(al_cdr(Ab), "lv_as", "i64", "l.add", [al_car(Ab), al_car(P8)], Fx),
            xa_air_opt_loop_emit(al_cdr(As), "lv_af", "val", "l.fix.word", [al_car(As)], Fx);
        false -> xa_air_opt_loop_emit(al_cdr(Pc), "lv_as", "i64", "l.add", [Av, al_car(Pc)], Fx)
    end,
    In = xa_air_opt_lv_step_iv(Xv, Iv, 16, al_cdr(An), Fx),
    Args1 = xa_air_opt_lv_set_nth(Hvars, al_at(Iv, 0), al_car(In), 0, nil),
    Args2 = xa_air_opt_lv_set_nth(Args1, Aidx, al_car(An), 0, nil),
    xa_air_mk_blk(
        -1,
        VbNm,
        nil,
        xa_air_list_to_vec(lists:reverse(al_at(al_cdr(In), 0))),
        xa_air_opt_loop_jump(['blk-ref', VhNm, Args2]),
        nil
    ).

%% Maps scalar `i64` reduction op to its SIMD vector op, or nil.
xa_air_opt_lv_red_vop(Op) ->
    case (Op =:= "l.add") of
        true -> "v.add";
        false -> case (Op =:= "l.xor") of
            true -> "v.xor";
            false -> case (Op =:= "l.and") of
                true -> "v.and";
                false -> case (Op =:= "l.or") of
                    true -> "v.or";
                    false -> nil
                end
            end
        end
    end.

%% Matches `acc OP elem` (or `elem OP acc`) for a direct reduction where `elem` is either `ld` (`i64`) or `(l.shl ld
%% 3)` (tagged `val`): returns `(rop src acc-idx acc-val)` or nil.
xa_air_opt_lv_match_red_direct(Lp, Iv, Fx) ->
    Blocks = al_at(Fx, 0),
    Bids = al_at(Lp, 2),
    Tbid = maps:get(al_nth(1, al_at(Iv, 6)), al_at(Fx, 1), nil),
    Tblk = case is_number(Tbid) of
        true -> al_at(Blocks, Tbid);
        false -> nil
    end,
    Hps = xa_air_blk_params(al_at(Blocks, al_at(Lp, 0))),
    case (not ((xa_list_len(Bids) =:= 2) andalso
        is_number(Tbid) andalso
        (Tbid =:= al_at(Lp, 3)) andalso
        al_truthy(xa_air_opt_lv_pure_blk_p(Tblk)) andalso
        (xa_air_opt_lv_mem_counts(xa_air_blk_insts(Tblk), 0, al_len(xa_air_blk_insts(Tblk)), 0, 0) =:= al_cons(1, 0)))) of
        true -> nil;
        false -> xa_air_opt_lv_find_red_param(Hps, 0, Lp, Iv, Fx, nil)
    end.

%% Finds the unique non-IV varying header parameter that reduces an `i64-vec` load via `add`/`xor`/`and`/`or`.
% -spec xa_air_opt_lv_find_red_param(any(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_find_red_param(Hps, K, Lp, Iv, Fx, Chk61Src) ->
    case (Hps =:= nil orelse Hps =:= []) of
        true -> nil;
        false ->
            P = al_car(Hps),
            Pn = al_nth(0, P),
            Pty = al_nth(1, P),
            La = al_nth(K, al_at(Lp, 6)),
            case ((K =:= al_at(Iv, 0)) orelse (La =:= [var, Pn])) of
                true -> xa_air_opt_lv_find_red_param(al_cdr(Hps), al_wrap((K + 1)), Lp, Iv, Fx, Chk61Src);
                false ->
                    Aval = (Pty =:= "val"),
                    W = case (al_truthy(Aval) andalso (xa_air_opt_loop_def_op(La, Fx) =:= "l.fix.word")) of
                        true -> al_car(xa_air_opt_loop_def_args(La, Fx));
                        false -> case (Pty =:= "i64") of
                            true -> La;
                            false -> nil
                        end
                    end,
                    Rop = case (W =:= nil orelse W =:= []) of
                        true -> nil;
                        false -> xa_air_opt_loop_def_op(W, Fx)
                    end,
                    Wa = case (Rop =:= nil orelse Rop =:= []) of
                        true -> nil;
                        false -> xa_air_opt_loop_def_args(W, Fx)
                    end,
                    Hps0 = xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))),
                    case (not ((not al_null(xa_air_opt_lv_red_vop(Rop))) andalso
                        (xa_list_len(Wa) =:= 2) andalso
                        ((not al_truthy(Aval)) orelse al_truthy(xa_air_opt_loop_fix_param_p(Pn, Lp, Fx))) andalso
                        al_truthy(xa_air_opt_lv_other_inv_p(Hps0, 0, al_at(Iv, 0), [K], Lp, Fx)))) of
                        true -> nil;
                        false ->
                            A0 = al_nth(0, Wa),
                            A1 = al_nth(1, Wa),
                            O0 = xa_air_opt_loop_x_p(A0, Pn, Aval, Fx),
                            O1 = xa_air_opt_loop_x_p(A1, Pn, Aval, Fx),
                            Eop = case al_truthy(O0) of
                                true -> A1;
                                false -> case al_truthy(O1) of
                                    true -> A0;
                                    false -> nil
                                end
                            end,
                            case (Eop =:= nil orelse Eop =:= []) of
                                true -> nil;
                                false -> case (not (Chk61Src =:= nil orelse Chk61Src =:= [])) of
                                    true -> case (al_truthy(Aval) andalso (Eop =:= al_nth(1, Chk61Src))) of
                                        true -> al_vec([al_nth(0, Chk61Src), Rop, K, Aval, true]);
                                        false -> nil
                                    end;
                                    false -> El = case al_truthy(Aval) of
                                        true ->
                                            case ((xa_air_opt_loop_def_op(Eop, Fx) =:= "l.shl") andalso
                                                (al_nth(1, xa_air_opt_loop_def_args(Eop, Fx)) =:= ['imm-i', 3])) of
                                                true -> al_nth(0, xa_air_opt_loop_def_args(Eop, Fx));
                                                false -> nil
                                            end;
                                        false -> Eop
                                    end,
                                    Src = case (El =:= nil orelse El =:= []) of
                                        true -> nil;
                                        false -> xa_air_opt_lv_loadx_op(El, "i64", 8, 11, "i64-vec", Lp, Iv, Fx)
                                    end,
                                    case (Src =:= nil orelse Src =:= []) of
                                        true -> nil;
                                        false -> al_vec([Src, Rop, K, Aval, nil])
                                    end
                                end
                            end
                    end
            end
    end.

%% True when `cond-op` is `(l.eq (l.and rvar 7) 0)` (fixnum low-tag check).
xa_air_opt_lv_fix_tag_cond_p(CondOp, Rvar, Fx) ->
    case (not (xa_air_opt_loop_def_op(CondOp, Fx) =:= "l.eq")) of
        true -> nil;
        false ->
            Ea = xa_air_opt_loop_def_args(CondOp, Fx),
            M = case (al_nth(1, Ea) =:= ['imm-i', 0]) of
                true -> al_nth(0, Ea);
                false -> case (al_nth(0, Ea) =:= ['imm-i', 0]) of
                    true -> al_nth(1, Ea);
                    false -> nil
                end
            end,
            Ma = case ((not (M =:= nil orelse M =:= [])) andalso (xa_air_opt_loop_def_op(M, Fx) =:= "l.and")) of
                true -> xa_air_opt_loop_def_args(M, Fx);
                false -> nil
            end,
            ((not (Ma =:= nil orelse Ma =:= [])) andalso
                (((al_nth(0, Ma) =:= Rvar) andalso (al_nth(1, Ma) =:= ['imm-i', 7])) orelse
                    ((al_nth(1, Ma) =:= Rvar) andalso (al_nth(0, Ma) =:= ['imm-i', 7]))))
    end.

%% Parses the 61-bit fixnum range branch `targs` of an `i64-vec-ref` load block: either the `l.mul.ovf ld 8` form
%% (`(br ov cold ok)`) or the `l.eq (l.sar (l.shl ld 3) 3) ld` form (`(br ok ok cold)`). Returns `(src sh-op okb slb)`
%% or nil.
xa_air_opt_lv_chk61_branch(Targs, Lp, Iv, Fx) ->
    Blkidx = al_at(Fx, 1),
    C = al_nth(0, Targs),
    Cop = xa_air_opt_loop_def_op(C, Fx),
    case (Cop =:= "l.mul.ovf") of
        true -> Cins = xa_air_opt_loop_def(al_nth(1, C), Fx),
        Ca = case (Cins =:= nil orelse Cins =:= []) of
            true -> nil;
            false -> xa_air_inst_args(Cins)
        end,
        Ds = case (Cins =:= nil orelse Cins =:= []) of
            true -> nil;
            false -> xa_air_inst_dsts(Cins)
        end,
        LdOp = case ((xa_list_len(Ca) =:= 2) andalso
            (xa_list_len(Ds) =:= 2) andalso
            (al_nth(0, al_nth(1, Ds)) =:= al_nth(1, C)) andalso
            (xa_air_opt_loop_imm(al_nth(1, Ca)) =:= 8)) of
            true -> al_nth(0, Ca);
            false -> nil
        end,
        Src = case (LdOp =:= nil orelse LdOp =:= []) of
            true -> nil;
            false -> xa_air_opt_lv_loadx_op(LdOp, "i64", 8, 11, "i64-vec", Lp, Iv, Fx)
        end,
        case (Src =:= nil orelse Src =:= []) of
            true -> nil;
            false ->
                [
                    Src,
                    [var, al_nth(0, al_nth(0, Ds))],
                    maps:get(al_nth(1, al_nth(2, Targs)), Blkidx, nil),
                    maps:get(al_nth(1, al_nth(1, Targs)), Blkidx, nil)
                ]
        end;
        false -> case (Cop =:= "l.eq") of
            true -> Eqa = xa_air_opt_loop_def_args(C, Fx),
            SarOp = al_nth(0, Eqa),
            LdOp_1 = al_nth(1, Eqa),
            ShOp = case ((xa_air_opt_loop_def_op(SarOp, Fx) =:= "l.sar") andalso
                (al_nth(1, xa_air_opt_loop_def_args(SarOp, Fx)) =:= ['imm-i', 3])) of
                true -> al_nth(0, xa_air_opt_loop_def_args(SarOp, Fx));
                false -> nil
            end,
            Src_1 = case ((not (ShOp =:= nil orelse ShOp =:= [])) andalso
                (xa_air_opt_loop_def_op(ShOp, Fx) =:= "l.shl") andalso
                (al_nth(1, xa_air_opt_loop_def_args(ShOp, Fx)) =:= ['imm-i', 3]) andalso
                (al_nth(0, xa_air_opt_loop_def_args(ShOp, Fx)) =:= LdOp_1)) of
                true -> xa_air_opt_lv_loadx_op(LdOp_1, "i64", 8, 11, "i64-vec", Lp, Iv, Fx);
                false -> nil
            end,
            case (Src_1 =:= nil orelse Src_1 =:= []) of
                true -> nil;
                false ->
                    [
                        Src_1,
                        ShOp,
                        maps:get(al_nth(1, al_nth(1, Targs)), Blkidx, nil),
                        maps:get(al_nth(1, al_nth(2, Targs)), Blkidx, nil)
                    ]
            end;
            false -> nil
        end
    end.

%% Recognizes a user-level `i64-vec-ref` reduction with the 61-bit fixnum check (either the 6-block returning-call
%% form `lb_3`/`lb_0`/`lb_1`/`lb_4`/`lb_5` or the 3-block direct-trap form): returns `#(src rop acc-idx t t)` or nil.
xa_air_opt_lv_match_red_chk61(Lp, Iv, Fx) ->
    Blocks = al_at(Fx, 0),
    Blkidx = al_at(Fx, 1),
    Nb = xa_list_len(al_at(Lp, 2)),
    Tbid = maps:get(al_nth(1, al_at(Iv, 6)), Blkidx, nil),
    Tblk = case is_number(Tbid) of
        true -> al_at(Blocks, Tbid);
        false -> nil
    end,
    Tterm = case (Tblk =:= nil orelse Tblk =:= []) of
        true -> nil;
        false -> xa_air_blk_term(Tblk)
    end,
    Targs = case (Tterm =:= nil orelse Tterm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tterm)
    end,
    Br61 = case (((Nb =:= 6) orelse (Nb =:= 3)) andalso
        (not (Tblk =:= nil orelse Tblk =:= [])) andalso
        al_truthy(xa_air_opt_lv_noncold_pure_p(al_at(Lp, 2), Blocks)) andalso
        (xa_air_opt_lv_mem_counts(xa_air_blk_insts(Tblk), 0, al_len(xa_air_blk_insts(Tblk)), 0, 0) =:= al_cons(1, 0)) andalso
        (not (Tterm =:= nil orelse Tterm =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Tterm)) =:= "br")) of
        true -> xa_air_opt_lv_chk61_branch(Targs, Lp, Iv, Fx);
        false -> nil
    end,
    case (Br61 =:= nil orelse Br61 =:= []) of
        true -> nil;
        false ->
            Src = al_nth(0, Br61),
            ShOp = al_nth(1, Br61),
            Okb = al_nth(2, Br61),
            Slb = al_nth(3, Br61),
            Lbid = al_at(Lp, 3),
            Lblk = al_at(Blocks, Lbid),
            case (not ((not (Src =:= nil orelse Src =:= [])) andalso
                is_number(Okb) andalso
                is_number(Slb) andalso
                al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_at(Blocks, Slb)), "cold")))) of
                true -> nil;
                false -> case ((Nb =:= 3) andalso (Okb =:= Lbid) andalso al_truthy(xa_air_opt_lv_trap_blk_p(Slb, Blocks))) of
                    true -> xa_air_opt_lv_find_red_param(
                        xa_air_blk_params(al_at(Blocks, al_at(Lp, 0))),
                        0,
                        Lp,
                        Iv,
                        Fx,
                        [Src, ShOp]
                    );
                    false -> case (not (Nb =:= 6)) of
                        true -> nil;
                        false -> Okt = xa_air_blk_term(al_at(Blocks, Okb)),
                        OkRef = case ((not (Okt =:= nil orelse Okt =:= [])) andalso
                            (xa_air_opt_licm_opstr(xa_air_term_op(Okt)) =:= "jump") andalso
                            (xa_list_len(xa_air_term_args(Okt)) =:= 1)) of
                            true -> al_car(xa_air_term_args(Okt));
                            false -> nil
                        end,
                        OkArg = case ((not (OkRef =:= nil orelse OkRef =:= [])) andalso (xa_list_len(al_nth(2, OkRef)) =:= 1)) of
                            true -> al_car(al_nth(2, OkRef));
                            false -> nil
                        end,
                        OkBoxP = ((not (OkArg =:= nil orelse OkArg =:= [])) andalso
                            (xa_air_opt_loop_def_op(OkArg, Fx) =:= "l.fix.word") andalso
                            (xa_air_opt_loop_def_args(OkArg, Fx) =:= [ShOp])),
                        Jbid = case al_truthy(OkBoxP) of
                            true -> maps:get(al_nth(1, OkRef), Blkidx, nil);
                            false -> nil
                        end,
                        Jblk = case is_number(Jbid) of
                            true -> al_at(Blocks, Jbid);
                            false -> nil
                        end,
                        Jps = case (Jblk =:= nil orelse Jblk =:= []) of
                            true -> nil;
                            false -> xa_air_blk_params(Jblk)
                        end,
                        Jterm = case (Jblk =:= nil orelse Jblk =:= []) of
                            true -> nil;
                            false -> xa_air_blk_term(Jblk)
                        end,
                        Jargs = case (Jterm =:= nil orelse Jterm =:= []) of
                            true -> nil;
                            false -> xa_air_term_args(Jterm)
                        end,
                        case (not ((not (Jblk =:= nil orelse Jblk =:= [])) andalso
                            (xa_list_len(Jps) =:= 1) andalso
                            (not (Jterm =:= nil orelse Jterm =:= [])) andalso
                            (xa_air_opt_licm_opstr(xa_air_term_op(Jterm)) =:= "br") andalso
                            (al_nth(1, al_nth(1, Jargs)) =:= xa_air_blk_name(Lblk)) andalso
                            al_truthy(xa_air_opt_lv_trap_blk_p(maps:get(al_nth(1, al_nth(2, Jargs)), Blkidx, nil), Blocks)))) of
                            true -> nil;
                            false ->
                                Rvar = xa_air_opt_lv_find_val_bits(
                                    xa_air_blk_insts(Jblk),
                                    0,
                                    al_len(xa_air_blk_insts(Jblk)),
                                    al_nth(0, al_car(Jps))
                                ),
                                case ((Rvar =:= nil orelse Rvar =:= []) orelse
                                    (not al_truthy(xa_air_opt_lv_fix_tag_cond_p(al_nth(0, Jargs), Rvar, Fx)))) of
                                    true -> nil;
                                    false ->
                                        xa_air_opt_lv_find_red_param(
                                            xa_air_blk_params(al_at(Blocks, al_at(Lp, 0))),
                                            0,
                                            Lp,
                                            Iv,
                                            Fx,
                                            [Src, Rvar]
                                        )
                                end
                        end
                    end
                end
            end
    end.

%% True when block id `bid` is a cold trap block (single `trap` terminator, no instructions).
xa_air_opt_lv_trap_blk_p(Bid, Blocks) ->
    case (not is_number(Bid)) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, Bid),
            Term = xa_air_blk_term(Blk),
            ((al_len(xa_air_blk_insts(Blk)) =:= 0) andalso
                (not (Term =:= nil orelse Term =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "trap"))
    end.

%% Finds `(l.val.bits vn)`.
% -spec xa_air_opt_lv_find_val_bits(any(), integer(), integer(), any()) -> any().
xa_air_opt_lv_find_val_bits(Insts, I, N, Vn) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            case ((xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.val.bits") andalso
                (al_car(xa_air_inst_args(Ins)) =:= [var, Vn])) of
                true -> [var, al_nth(0, al_car(xa_air_inst_dsts(Ins)))];
                false -> xa_air_opt_lv_find_val_bits(Insts, al_wrap((I + 1)), N, Vn)
            end
    end.

%% Emits the 2-wide `v2i64` integer reduction loop in front of `lp`: returns `(new-fn . vhdr-name)` or nil.
xa_air_opt_lv_emit_i64_red(Fn, Fx, Lp, Iv, Spec) ->
    Dk = xa_air_opt_loop_disp(Lp, Fx, #{}),
    Am = al_at(Dk, 2),
    Pr = xa_air_opt_lv_pre_range(Lp, Iv, Fx, Dk, 2),
    Msrc = case (Pr =:= nil orelse Pr =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_mat(al_at(Spec, 0), Lp, Fx, Am, al_at(Pr, 4), 0)
    end,
    case (Msrc =:= nil orelse Msrc =:= []) of
        true -> nil;
        false ->
            Cl = xa_air_opt_lv_chk_len(al_car(Msrc), 3, al_at(Pr, 3), al_cdr(Msrc), Fx),
            Rop = al_at(Spec, 1),
            Chk61 = al_at(Spec, 4),
            Idv = case (Rop =:= "l.and") of
                true -> -1;
                false -> 0
            end,
            Vid = xa_air_opt_loop_emit(
                al_cdr(Cl),
                "lv_vi",
                [vec, "i64", 2],
                "v.broadcast",
                [['imm-type', [vec, "i64", 2]], ['imm-i', Idv]],
                Fx
            ),
            Vb = case al_truthy(Chk61) of
                true ->
                    xa_air_opt_loop_emit(
                        al_cdr(Vid),
                        "lv_vb",
                        [vec, "i64", 2],
                        "v.broadcast",
                        [['imm-type', [vec, "i64", 2]], ['imm-i', 1152921504606846976]],
                        Fx
                    );
                false -> al_cons(nil, al_cdr(Vid))
            end,
            Vz = case al_truthy(Chk61) of
                true ->
                    xa_air_opt_loop_emit(
                        al_cdr(Vb),
                        "lv_vz",
                        [vec, "i64", 2],
                        "v.broadcast",
                        [['imm-type', [vec, "i64", 2]], ['imm-i', 0]],
                        Fx
                    );
                false -> al_cons(nil, al_cdr(Vb))
            end,
            All = xa_air_opt_loop_all(al_cons(al_car(Cl), al_at(Pr, 0)), al_cdr(Vz), Fx),
            Tk0 = al_at(al_cdr(All), 1),
            VbNm = xa_air_opt_loop_fresh_blk(al_at(Lp, 5), "_vb", 0, al_at(Fx, 1), Tk0),
            VeNm = xa_air_opt_loop_fresh_blk(al_at(Lp, 5), "_ve", 0, al_at(Fx, 1), al_put(Tk0, VbNm, true)),
            VaNm = xa_air_opt_licm_fresh("lv_va", "_", 0, al_at(Fx, 2), al_put(al_put(Tk0, VbNm, true), VeNm, true)),
            VoNm = case al_truthy(Chk61) of
                true ->
                    xa_air_opt_licm_fresh(
                        "lv_vo",
                        "_",
                        0,
                        al_at(Fx, 2),
                        al_put(al_put(al_put(Tk0, VbNm, true), VeNm, true), VaNm, true)
                    );
                false -> nil
            end,
            Eps = case al_truthy(Chk61) of
                true -> [[VaNm, [vec, "i64", 2]], [VoNm, [vec, "i64", 2]]];
                false -> [[VaNm, [vec, "i64", 2]]]
            end,
            Tk1 = case al_truthy(Chk61) of
                true -> al_put(al_put(al_put(al_put(Tk0, VbNm, true), VeNm, true), VaNm, true), VoNm, true);
                false -> al_put(al_put(al_put(Tk0, VbNm, true), VeNm, true), VaNm, true)
            end,
            Vh = xa_air_opt_lv_mk_vhdr(Lp, Iv, Fx, al_at(Pr, 1), Eps, VbNm, VeNm, Tk1),
            Vbody = xa_air_opt_lv_i64_red_body(
                VbNm,
                al_nth(1, Vh),
                al_nth(2, Vh),
                al_nth(3, Vh),
                al_nth(4, Vh),
                al_car(Msrc),
                al_car(Vb),
                Iv,
                Spec,
                Fx,
                al_nth(5, Vh)
            ),
            Dps = xa_air_opt_loop_param_vars(al_at(Dk, 1), nil),
            Vexit = xa_air_opt_lv_i64_red_exit(VeNm, Lp, al_nth(2, Vh), al_nth(3, Vh), Dps, Iv, Spec, Fx, al_cdr(Vbody)),
            InitE = case al_truthy(Chk61) of
                true -> [al_car(Vid), al_car(Vz)];
                false -> [al_car(Vid)]
            end,
            Dterm = xa_air_mk_term(
                "br",
                [al_car(All), ['blk-ref', al_nth(1, Vh), (Dps ++ InitE)], ['blk-ref', al_at(Lp, 5), Dps]],
                nil,
                nil
            ),
            Dblk = xa_air_opt_loop_disp_blk(Dk, al_cdr(All), Dterm),
            al_cons(xa_air_opt_loop_assemble(Fn, Fx, Lp, #{}, [Dblk, al_nth(0, Vh), al_car(Vbody), Vexit], al_at(Dk, 0)), al_nth(1, Vh))
    end.

%% Builds the 2-wide `v2i64` loop body block for `i64-vec` reduction: returns `(blk . taken)`.
xa_air_opt_lv_i64_red_body(VbNm, VhNm, Hvars, Evars, Xv, Msrc, Vbias, Iv, Spec, Fx, Taken) ->
    Ms0 = xa_air_opt_loop_ms(Taken),
    Boff = case al_truthy(al_at(Iv, 2)) of
        true -> xa_air_opt_loop_emit(Ms0, "lv_of", "i64", "l.add", [Xv, ['imm-i', 11]], Fx);
        false ->
            Sh = xa_air_opt_loop_emit(Ms0, "lv_sh", "i64", "l.shl", [Xv, ['imm-i', 3]], Fx),
            xa_air_opt_loop_emit(al_cdr(Sh), "lv_of", "i64", "l.add", [al_car(Sh), ['imm-i', 11]], Fx)
    end,
    Ld = xa_air_opt_loop_emit(
        al_cdr(Boff),
        "lv_ld",
        [vec, "i64", 2],
        "v.load",
        [['imm-type', [vec, "i64", 2]], Msrc, al_car(Boff)],
        Fx
    ),
    Vop = xa_air_opt_lv_red_vop(al_at(Spec, 1)),
    Va2 = xa_air_opt_loop_emit(al_cdr(Ld), "lv_va", [vec, "i64", 2], Vop, [al_nth(0, Evars), al_car(Ld)], Fx),
    Vo2 = case al_truthy(al_at(Spec, 4)) of
        true ->
            Bt = xa_air_opt_loop_emit(al_cdr(Va2), "lv_bt", [vec, "i64", 2], "v.add", [al_car(Ld), Vbias], Fx),
            xa_air_opt_loop_emit(
                al_cdr(Bt),
                "lv_vo",
                [vec, "i64", 2],
                "v.or",
                [al_nth(1, Evars), al_car(Bt)],
                Fx
            );
        false -> al_cons(nil, al_cdr(Va2))
    end,
    In = xa_air_opt_lv_step_iv(Xv, Iv, 2, al_cdr(Vo2), Fx),
    Args1 = xa_air_opt_lv_set_nth(Hvars, al_at(Iv, 0), al_car(In), 0, nil),
    Eargs = case al_truthy(al_at(Spec, 4)) of
        true -> [al_car(Va2), al_car(Vo2)];
        false -> [al_car(Va2)]
    end,
    Blk = xa_air_mk_blk(
        -1,
        VbNm,
        nil,
        xa_air_list_to_vec(lists:reverse(al_at(al_cdr(In), 0))),
        xa_air_opt_loop_jump(['blk-ref', VhNm, (Args1 ++ Eargs)]),
        nil
    ),
    al_cons(Blk, al_at(al_cdr(In), 1)).

%% Builds the `v2i64` horizontal reduction + optional 61-bit trap-check exit block jumping to scalar `H`.
xa_air_opt_lv_i64_red_exit(VeNm, Lp, Hvars, Evars, Dps, Iv, Spec, Fx, Taken) ->
    Hps = xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))),
    R = xa_air_opt_loop_name_vals(Hps, Fx, #{}, Taken),
    Eps0 = xa_air_opt_loop_ren_params(Hps, al_car(R), nil),
    Hvs = xa_air_opt_loop_param_vars(Eps0, nil),
    VaN = xa_air_opt_licm_fresh("lv_ea", "_", 0, al_at(Fx, 2), al_cdr(R)),
    Tk1 = al_put(al_cdr(R), VaN, true),
    VoN = case al_truthy(al_at(Spec, 4)) of
        true -> xa_air_opt_licm_fresh("lv_eo", "_", 0, al_at(Fx, 2), Tk1);
        false -> nil
    end,
    Tk2 = case al_truthy(al_at(Spec, 4)) of
        true -> al_put(Tk1, VoN, true);
        false -> Tk1
    end,
    Epx = case al_truthy(al_at(Spec, 4)) of
        true -> [[VaN, [vec, "i64", 2]], [VoN, [vec, "i64", 2]]];
        false -> [[VaN, [vec, "i64", 2]]]
    end,
    Ms0 = xa_air_opt_loop_ms(Tk2),
    Rop = al_at(Spec, 1),
    E0 = xa_air_opt_loop_emit(
        Ms0,
        "lv_e0",
        "i64",
        "v.extract",
        [['imm-type', "i64"], [var, VaN], ['imm-i', 0]],
        Fx
    ),
    E1 = xa_air_opt_loop_emit(
        al_cdr(E0),
        "lv_e1",
        "i64",
        "v.extract",
        [['imm-type', "i64"], [var, VaN], ['imm-i', 1]],
        Fx
    ),
    Rd = xa_air_opt_loop_emit(al_cdr(E1), "lv_rd", "i64", Rop, [al_car(E0), al_car(E1)], Fx),
    Aidx = al_at(Spec, 2),
    Av = al_nth(Aidx, Hvs),
    Comb = case al_truthy(al_at(Spec, 3)) of
        true ->
            R8 = xa_air_opt_loop_emit(al_cdr(Rd), "lv_r8", "i64", "l.shl", [al_car(Rd), ['imm-i', 3]], Fx),
            Ab = xa_air_opt_loop_emit(al_cdr(R8), "lv_ab", "i64", "l.val.bits", [Av], Fx),
            Ac = xa_air_opt_loop_emit(al_cdr(Ab), "lv_ac", "i64", Rop, [al_car(Ab), al_car(R8)], Fx),
            xa_air_opt_loop_emit(al_cdr(Ac), "lv_af", "val", "l.fix.word", [al_car(Ac)], Fx);
        false -> xa_air_opt_loop_emit(al_cdr(Rd), "lv_ac", "i64", Rop, [Av, al_car(Rd)], Fx)
    end,
    RemArgs = xa_air_opt_lv_set_nth(Hvs, Aidx, al_car(Comb), 0, nil),
    case (not al_truthy(al_at(Spec, 4))) of
        true ->
            xa_air_mk_blk(
                -1,
                VeNm,
                (Eps0 ++ Epx),
                xa_air_list_to_vec(lists:reverse(al_at(al_cdr(Comb), 0))),
                xa_air_opt_loop_jump(['blk-ref', al_at(Lp, 5), RemArgs]),
                nil
            );
        false ->
            O0 = xa_air_opt_loop_emit(
                al_cdr(Comb),
                "lv_o0",
                "i64",
                "v.extract",
                [['imm-type', "i64"], [var, VoN], ['imm-i', 0]],
                Fx
            ),
            O1 = xa_air_opt_loop_emit(
                al_cdr(O0),
                "lv_o1",
                "i64",
                "v.extract",
                [['imm-type', "i64"], [var, VoN], ['imm-i', 1]],
                Fx
            ),
            Oo = xa_air_opt_loop_emit(al_cdr(O1), "lv_oo", "i64", "l.or", [al_car(O0), al_car(O1)], Fx),
            Om = xa_air_opt_loop_emit(
                al_cdr(Oo),
                "lv_om",
                "i64",
                "l.and",
                [al_car(Oo), ['imm-i', -2305843009213693952]],
                Fx
            ),
            Ok = xa_air_opt_loop_emit(al_cdr(Om), "lv_ok", "b1", "l.eq", [al_car(Om), ['imm-i', 0]], Fx),
            xa_air_mk_blk(
                -1,
                VeNm,
                (Eps0 ++ Epx),
                xa_air_list_to_vec(lists:reverse(al_at(al_cdr(Ok), 0))),
                xa_air_mk_term(
                    "br",
                    [al_car(Ok), ['blk-ref', al_at(Lp, 5), RemArgs], ['blk-ref', al_at(Lp, 5), Dps]],
                    nil,
                    nil
                ),
                nil
            )
    end.

%% Maps scalar elementwise op to SIMD op for element type `ety`, or nil. `f64` lanes also map `l.fdiv` / `l.fsqrt` to
%% `v.div` / `v.sqrt` (`divpd`/`sqrtpd`, `fdiv`/`fsqrt` .2d, `f64x2.div`/`.sqrt`), each lane exactly the scalar op.
xa_air_opt_lv_map_vop(Op, Ety) ->
    case ((Ety =:= "f64") andalso (Op =:= "l.fdiv")) of
        true -> "v.div";
        false -> case ((Ety =:= "f64") andalso (Op =:= "l.fsqrt")) of
            true -> "v.sqrt";
            false -> case ((Ety =:= "f64") orelse (Ety =:= "f32")) of
                true -> case (Op =:= "l.fadd") of
                    true -> "v.add";
                    false -> case (Op =:= "l.fsub") of
                        true -> "v.sub";
                        false -> case (Op =:= "l.fmul") of
                            true -> "v.mul";
                            false -> case (Op =:= "l.fmin") of
                                true -> "v.min";
                                false -> case (Op =:= "l.fmax") of
                                    true -> "v.max";
                                    false -> case (Op =:= "l.fma") of
                                        true -> "v.fma";
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> case (Ety =:= "i64") of
                    true -> case (Op =:= "l.add") of
                        true -> "v.add";
                        false -> case (Op =:= "l.sub") of
                            true -> "v.sub";
                            false -> case (Op =:= "l.xor") of
                                true -> "v.xor";
                                false -> case (Op =:= "l.and") of
                                    true -> "v.and";
                                    false -> case (Op =:= "l.or") of
                                        true -> "v.or";
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end;
                    false -> case (Ety =:= "i32") of
                        true -> case (Op =:= "l.add") of
                            true -> "v.add";
                            false -> case (Op =:= "l.sub") of
                                true -> "v.sub";
                                false -> case (Op =:= "l.mul") of
                                    true -> "v.mul";
                                    false -> case (Op =:= "l.xor") of
                                        true -> "v.xor";
                                        false -> case (Op =:= "l.and") of
                                            true -> "v.and";
                                            false -> case (Op =:= "l.or") of
                                                true -> "v.or";
                                                false -> nil
                                            end
                                        end
                                    end
                                end
                            end
                        end;
                        false -> case (Ety =:= "i8") of
                            true -> case (Op =:= "l.xor") of
                                true -> "v.xor";
                                false -> case (Op =:= "l.and") of
                                    true -> "v.and";
                                    false -> case (Op =:= "l.or") of
                                        true -> "v.or";
                                        false -> nil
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

%% Matches one leaf of an elementwise map expression: `('vec base-op)` for a contiguous load or `('sc inv-op tag-p)`
%% for a loop-invariant scalar, else nil.
% -spec xa_air_opt_lv_map_leaf(any(), any(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_map_leaf(A, Ety, Kind, Sc, TagP, Lp, Iv, Fx) ->
    case (Ety =:= "i8") of
        true -> Bo = xa_air_opt_lv_byte_op(A, Kind, 11, Lp, Iv, Fx),
        case ((not (Bo =:= nil orelse Bo =:= [])) andalso (al_cdr(Bo) =:= TagP)) of
            true -> [vec, al_car(Bo)];
            false -> case al_truthy(xa_air_opt_loop_inv_i64_p(A, Lp, Fx)) of
                true -> [sc, A, TagP];
                false -> nil
            end
        end;
        false -> case (Ety =:= "f32") of
            true -> B = xa_air_opt_lv_f32_load(A, Lp, Iv, Fx),
            case (not (B =:= nil orelse B =:= [])) of
                true -> [vec, B];
                false -> case (((not al_truthy(xa_air_opt_licm_var_p(A))) orelse
                        (xa_air_opt_licm_type_of(al_nth(1, A), al_at(Fx, 2)) =:= "f64")) andalso
                    al_truthy(xa_air_opt_loop_inv_p(A, Lp, Fx))) of
                    true -> [sc, A, nil];
                    false -> nil
                end
            end;
            false -> case (Ety =:= "i32") of
                true -> B_1 = xa_air_opt_lv_i32_load(A, TagP, Lp, Iv, Fx),
                case (not (B_1 =:= nil orelse B_1 =:= [])) of
                    true -> [vec, B_1];
                    false -> case al_truthy(xa_air_opt_loop_inv_i64_p(A, Lp, Fx)) of
                        true -> [sc, A, TagP];
                        false -> nil
                    end
                end;
                false -> B_2 = xa_air_opt_lv_loadx_op(A, Ety, Sc, 11, Kind, Lp, Iv, Fx),
                case (not (B_2 =:= nil orelse B_2 =:= [])) of
                    true -> [vec, B_2];
                    false -> case (((not al_truthy(xa_air_opt_licm_var_p(A))) orelse
                            (xa_air_opt_licm_type_of(al_nth(1, A), al_at(Fx, 2)) =:= Ety)) andalso
                        al_truthy(xa_air_opt_loop_inv_p(A, Lp, Fx))) of
                        true -> [sc, A, nil];
                        false -> nil
                    end
                end
            end
        end
    end.

%% Sole argument of an exact typed conversion `a`, or nil; this checks the SSA destination type as well as the opcode.
xa_air_opt_lv_cvt_arg(A, Op, Ty, Fx) ->
    Args = case (al_truthy(xa_air_opt_licm_var_p(A)) andalso
        (xa_air_opt_licm_type_of(al_nth(1, A), al_at(Fx, 2)) =:= Ty) andalso
        (xa_air_opt_loop_def_op(A, Fx) =:= Op)) of
        true -> xa_air_opt_loop_def_args(A, Fx);
        false -> nil
    end,
    case ((is_list(Args) andalso Args =/= []) andalso (xa_list_len(Args) =:= 1)) of
        true -> al_car(Args);
        false -> nil
    end.

%% Peel only the H2L store chain `f32(f64(f32 FMA/FMSUB))`, returning the fused value or nil. The widening is exact
%% and the narrowing returns that f32 lane, with NaNs already quiet by the FMA. No instruction is changed or deleted.
xa_air_opt_lv_f32_fused_root(A, Lp, Fx) ->
    W0 = xa_air_opt_lv_cvt_arg(A, "l.cvt.f32.f64", "f32", Fx),
    W = case al_truthy(W0) of
        true -> xa_air_opt_lv_follow_1pred(W0, Lp, Fx);
        false -> nil
    end,
    F0 = case al_truthy(W) of
        true -> xa_air_opt_lv_cvt_arg(W, "l.cvt.f64.f32", "f64", Fx);
        false -> nil
    end,
    F = case al_truthy(F0) of
        true -> xa_air_opt_lv_follow_1pred(F0, Lp, Fx);
        false -> nil
    end,
    case (al_truthy(F) andalso
        al_truthy(xa_air_opt_licm_var_p(F)) andalso
        (xa_air_opt_licm_type_of(al_nth(1, F), al_at(Fx, 2)) =:= "f32") andalso
        ((xa_air_opt_loop_def_op(F, Fx) =:= "l.fma") orelse
            (xa_air_opt_loop_def_op(F, Fx) =:= "l.fmsub"))) of
        true -> F;
        false -> nil
    end.

%% Matches a masked wrapping byte add `((a + b) & 255)` (or tagged `& 2040`) for `u8-vec` maps: returns `('bin "v.add" l0 l1)` or nil.
% local
xa_air_opt_lv_match_u8_add(Op, Args, TagP, Lp, Iv, Fx) ->
    Mask = case al_truthy(TagP) of
        true -> 2040;
        false -> 255
    end,
    M1 = ((Op =:= "l.and") andalso
        (xa_list_len(Args) =:= 2) andalso
        (xa_air_opt_loop_imm(al_nth(1, Args)) =:= Mask)),
    M0 = ((not al_truthy(M1)) andalso
        (Op =:= "l.and") andalso
        (xa_list_len(Args) =:= 2) andalso
        (xa_air_opt_loop_imm(al_nth(0, Args)) =:= Mask)),
    In = case al_truthy(M1) of
        true -> al_nth(0, Args);
        false -> case al_truthy(M0) of
            true -> al_nth(1, Args);
            false -> nil
        end
    end,
    Ia = case ((not (In =:= nil orelse In =:= [])) andalso (xa_air_opt_loop_def_op(In, Fx) =:= "l.add")) of
        true -> xa_air_opt_loop_def_args(In, Fx);
        false -> nil
    end,
    case (not (xa_list_len(Ia) =:= 2)) of
        true -> nil;
        false ->
            L0 = xa_air_opt_lv_map_leaf(al_nth(0, Ia), "i8", "u8-vec", 1, TagP, Lp, Iv, Fx),
            L1 = xa_air_opt_lv_map_leaf(al_nth(1, Ia), "i8", "u8-vec", 1, TagP, Lp, Iv, Fx),
            case ((not (L0 =:= nil orelse L0 =:= [])) andalso
                (not (L1 =:= nil orelse L1 =:= [])) andalso
                ((al_car(L0) =:= vec) orelse (al_car(L1) =:= vec))) of
                true -> [bin, "v.add", L0, L1];
                false -> nil
            end
    end.

%% Matches an elementwise map expression tree: a binary op, unfused axpy, or an already fused ternary op. A fused op
%% comes from an explicit builtin or fast H2L contraction, never from an unfused vector expression.
% -spec xa_air_opt_lv_map_expr(any(), any(), any(), integer(), any(), any(), any()) -> any().
xa_air_opt_lv_map_expr(Val, Ety, Kind, Sc, Lp, Iv, Fx) ->
    V1 = xa_air_opt_lv_follow_1pred(Val, Lp, Fx),
    CvP = ((Ety =:= "f32") andalso (xa_air_opt_loop_def_op(V1, Fx) =:= "l.cvt.f32.f64")),
    V2 = case al_truthy(CvP) of
        true -> xa_air_opt_lv_follow_1pred(al_car(xa_air_opt_loop_def_args(V1, Fx)), Lp, Fx);
        false -> V1
    end,
    TrP = (((Ety =:= "i8") orelse (Ety =:= "i32")) andalso (xa_air_opt_loop_def_op(V2, Fx) =:= "l.trunc")),
    Ta = case al_truthy(TrP) of
        true -> al_nth(1, xa_air_opt_loop_def_args(V2, Fx));
        false -> V2
    end,
    TagP = case al_truthy(TrP) of
        true ->
            ((xa_air_opt_loop_def_op(Ta, Fx) =:= "l.sar") andalso
                (al_nth(1, xa_air_opt_loop_def_args(Ta, Fx)) =:= ['imm-i', 3]));
        false -> nil
    end,
    Fw = case al_truthy(CvP) of
        true -> xa_air_opt_lv_f32_fused_root(V1, Lp, Fx);
        false -> nil
    end,
    V0 = case al_truthy(Fw) of
        true -> Fw;
        false -> case al_truthy(TagP) of
            true -> al_nth(0, xa_air_opt_loop_def_args(Ta, Fx));
            false -> Ta
        end
    end,
    Op = xa_air_opt_loop_def_op(V0, Fx),
    Vop = xa_air_opt_lv_map_vop(Op, Ety),
    Args = xa_air_opt_loop_def_args(V0, Fx),
    case (((Op =:= "l.fma") orelse (Op =:= "l.fmsub")) andalso
        (xa_list_len(Args) =:= 3) andalso
        ((Ety =:= "f64") orelse ((Ety =:= "f32") andalso ((not al_truthy(CvP)) orelse al_truthy(Fw)))) andalso
        al_truthy(xa_air_opt_licm_var_p(V0)) andalso
        (xa_air_opt_licm_type_of(al_nth(1, V0), al_at(Fx, 2)) =:= Ety)) of
        true -> xa_air_opt_lv_map_fused(Op, Args, Ety, Kind, Sc, Lp, Iv, Fx);
        false -> case ((Ety =:= "i8") andalso
            al_truthy(TrP) andalso
            (Op =:= "l.and") andalso
            (not al_null(xa_air_opt_lv_match_u8_add(Op, Args, TagP, Lp, Iv, Fx)))) of
            true -> xa_air_opt_lv_match_u8_add(Op, Args, TagP, Lp, Iv, Fx);
            false -> case ((Vop =:= nil orelse Vop =:= []) orelse (not (xa_list_len(Args) =:= 2))) of
                true -> nil;
                false -> case ((Ety =:= "i32") andalso (Op =:= "l.mul") andalso al_truthy(TagP)) of
                    true -> xa_air_opt_lv_match_i32_mul(al_nth(0, Args), al_nth(1, Args), Lp, Iv, Fx);
                    false -> L0 = xa_air_opt_lv_map_leaf(al_nth(0, Args), Ety, Kind, Sc, TagP, Lp, Iv, Fx),
                    L1 = xa_air_opt_lv_map_leaf(al_nth(1, Args), Ety, Kind, Sc, TagP, Lp, Iv, Fx),
                    case ((not (L0 =:= nil orelse L0 =:= [])) andalso
                        (not (L1 =:= nil orelse L1 =:= [])) andalso
                        ((al_car(L0) =:= vec) orelse (al_car(L1) =:= vec))) of
                        true -> [bin, Vop, L0, L1];
                        false -> case ((Ety =:= "f64") andalso
                            (Op =:= "l.fadd") andalso
                            (not (L1 =:= nil orelse L1 =:= [])) andalso
                            (al_car(L1) =:= vec)) of
                            true -> xa_air_opt_lv_match_axpy(al_nth(0, Args), al_nth(1, L1), Ety, Kind, Sc, nil, Lp, Iv, Fx);
                            false -> case ((Ety =:= "f64") andalso
                                (Op =:= "l.fadd") andalso
                                (not (L0 =:= nil orelse L0 =:= [])) andalso
                                (al_car(L0) =:= vec)) of
                                true -> xa_air_opt_lv_match_axpy(al_nth(1, Args), al_nth(1, L0), Ety, Kind, Sc, true, Lp, Iv, Fx);
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Recognize three ordered scalar lanes, requiring at least one contiguous load.
% -spec xa_air_opt_lv_map_fused(any(), any(), any(), any(), integer(), any(), any(), any()) -> any().
xa_air_opt_lv_map_fused(Op, Args, Ety, Kind, Sc, Lp, Iv, Fx) ->
    Ls = xa_air_opt_lv_map_fused_leaves(Args, Ety, Kind, Sc, Lp, Iv, Fx, nil),
    case ((is_list(Ls) andalso Ls =/= []) andalso al_pairp(xa_air_opt_lv_fused_bases(Ls, nil))) of
        true -> [fused, Op, Ls];
        false -> nil
    end.

%% Load base under the exact H2L f32 operand chain `f32(f64(l.loadx f32))`, or nil. A peeled lane must still quiet a
%% signaling NaN before FMA's operand selection.
% -spec xa_air_opt_lv_f32_fused_load(any(), any(), integer(), any(), any(), any()) -> any().
xa_air_opt_lv_f32_fused_load(A, Kind, Sc, Lp, Iv, Fx) ->
    W0 = xa_air_opt_lv_cvt_arg(A, "l.cvt.f32.f64", "f32", Fx),
    W = case al_truthy(W0) of
        true -> xa_air_opt_lv_follow_1pred(W0, Lp, Fx);
        false -> nil
    end,
    R0 = case al_truthy(W) of
        true -> xa_air_opt_lv_cvt_arg(W, "l.cvt.f64.f32", "f64", Fx);
        false -> nil
    end,
    R = case al_truthy(R0) of
        true -> xa_air_opt_lv_follow_1pred(R0, Lp, Fx);
        false -> nil
    end,
    case al_truthy(R) of
        true -> xa_air_opt_lv_loadx_op(R, "f32", Sc, 11, Kind, Lp, Iv, Fx);
        false -> nil
    end.

%% One f32 fused leaf: a raw or exact-chain load, or an invariant f32 value retained as is (so an invariant
%% `l.cvt.f32.f64` keeps scalar rounding and NaN quieting, and is materialized only if its input is invariant).
% -spec xa_air_opt_lv_f32_fused_leaf(any(), any(), integer(), any(), any(), any()) -> any().
xa_air_opt_lv_f32_fused_leaf(A, Kind, Sc, Lp, Iv, Fx) ->
    Base = xa_air_opt_lv_loadx_op(A, "f32", Sc, 11, Kind, Lp, Iv, Fx),
    QuietBase = case al_truthy(Base) of
        true -> nil;
        false -> xa_air_opt_lv_f32_fused_load(A, Kind, Sc, Lp, Iv, Fx)
    end,
    case al_truthy(Base) of
        true -> [vec, Base];
        false -> case al_truthy(QuietBase) of
            true -> [vec, QuietBase, true];
            false -> case (al_truthy(xa_air_opt_licm_var_p(A)) andalso
                (xa_air_opt_licm_type_of(al_nth(1, A), al_at(Fx, 2)) =:= "f32") andalso
                al_truthy(xa_air_opt_loop_inv_p(A, Lp, Fx))) of
                true -> [sc, A, nil];
                false -> nil
            end
        end
    end.

%% Resolve the operands of an FMA map at its true lane width, preserving operand order.
% -spec xa_air_opt_lv_map_fused_leaves(any(), any(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_map_fused_leaves(Args, Ety, Kind, Sc, Lp, Iv, Fx, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = xa_air_opt_lv_follow_1pred(al_car(Args), Lp, Fx),
            L = case (Ety =:= "f32") of
                true -> xa_air_opt_lv_f32_fused_leaf(A, Kind, Sc, Lp, Iv, Fx);
                false -> xa_air_opt_lv_map_leaf(A, Ety, Kind, Sc, nil, Lp, Iv, Fx)
            end,
            case (L =:= nil orelse L =:= []) of
                true -> nil;
                false -> xa_air_opt_lv_map_fused_leaves(al_cdr(Args), Ety, Kind, Sc, Lp, Iv, Fx, al_cons(L, Acc))
            end
    end.

%% Collect fused map load bases in operand order for the ordinary range and alias checks.
xa_air_opt_lv_fused_bases(Ls, Acc) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_lv_fused_bases(
                al_cdr(Ls),
                case (al_car(al_car(Ls)) =:= vec) of
                    true -> al_cons(al_nth(1, al_car(Ls)), Acc);
                    false -> Acc
                end
            )
    end.

%% Matches tagged `i32` `fx*` (`l.mul` with one untagged and one tagged operand): returns `('bin "v.mul" l0 l1)` or nil.
xa_air_opt_lv_match_i32_mul(A0, A1, Lp, Iv, Fx) ->
    U0 = xa_air_opt_lv_map_leaf(A0, "i32", "i32-vec", 4, nil, Lp, Iv, Fx),
    T1 = xa_air_opt_lv_map_leaf(A1, "i32", "i32-vec", 4, true, Lp, Iv, Fx),
    case ((not (U0 =:= nil orelse U0 =:= [])) andalso
        (not (T1 =:= nil orelse T1 =:= [])) andalso
        ((al_car(U0) =:= vec) orelse (al_car(T1) =:= vec))) of
        true -> [bin, "v.mul", U0, T1];
        false ->
            T0 = xa_air_opt_lv_map_leaf(A0, "i32", "i32-vec", 4, true, Lp, Iv, Fx),
            U1 = xa_air_opt_lv_map_leaf(A1, "i32", "i32-vec", 4, nil, Lp, Iv, Fx),
            case ((not (T0 =:= nil orelse T0 =:= [])) andalso
                (not (U1 =:= nil orelse U1 =:= [])) andalso
                ((al_car(T0) =:= vec) orelse (al_car(U1) =:= vec))) of
                true -> [bin, "v.mul", T0, U1];
                false -> nil
            end
    end.

%% Matches `fmul(alpha, a[i])` or `fmul(a[i], alpha)` inside `fadd(..., b[i])` for `f64` only (scalar `f32` saxpy
%% widens to `f64` before adding and rounds once, whereas `mulps+addps` rounds the intermediate product), preserving
%% scalar operand order for IEEE-754 NaN payload parity: returns `('axpy a b alpha mul-swap add-swap)` or nil.
% -spec xa_air_opt_lv_match_axpy(any(), any(), any(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_match_axpy(MulOp, BVec, Ety, Kind, Sc, AddSwap, Lp, Iv, Fx) ->
    case ((not (Ety =:= "f64")) orelse (not (xa_air_opt_loop_def_op(MulOp, Fx) =:= "l.fmul"))) of
        true -> nil;
        false ->
            Ma = xa_air_opt_loop_def_args(MulOp, Fx),
            M0 = xa_air_opt_lv_map_leaf(al_nth(0, Ma), Ety, Kind, Sc, nil, Lp, Iv, Fx),
            M1 = xa_air_opt_lv_map_leaf(al_nth(1, Ma), Ety, Kind, Sc, nil, Lp, Iv, Fx),
            case ((not (M0 =:= nil orelse M0 =:= [])) andalso
                (not (M1 =:= nil orelse M1 =:= [])) andalso
                (al_car(M0) =:= vec) andalso
                (al_car(M1) =:= sc)) of
                true -> [axpy, al_nth(1, M0), BVec, al_nth(1, M1), nil, AddSwap];
                false -> case ((not (M0 =:= nil orelse M0 =:= [])) andalso
                    (not (M1 =:= nil orelse M1 =:= [])) andalso
                    (al_car(M1) =:= vec) andalso
                    (al_car(M0) =:= sc)) of
                    true -> [axpy, al_nth(1, M1), BVec, al_nth(1, M0), true, AddSwap];
                    false -> nil
                end
            end
    end.

%% Finds the unique `l.storex` instruction inside blocks `bids`: returns `(blk-id . inst)` or nil if != 1 storex.
xa_air_opt_lv_find_storex(Bids, Blocks, Found) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Found;
        false ->
            Blk = al_at(Blocks, al_car(Bids)),
            R = xa_air_opt_lv_find_storex_insts(
                xa_air_blk_insts(Blk),
                0,
                al_len(xa_air_blk_insts(Blk)),
                al_car(Bids),
                Found
            ),
            case (R =:= many) of
                true -> nil;
                false -> xa_air_opt_lv_find_storex(al_cdr(Bids), Blocks, R)
            end
    end.

%% Scans insts[i..n) for `l.storex`, returning 'many if more than one is found.
% -spec xa_air_opt_lv_find_storex_insts(any(), integer(), integer(), any(), any()) -> any().
xa_air_opt_lv_find_storex_insts(Insts, I, N, Bid, Found) ->
    case (I >= N) of
        true -> Found;
        false ->
            Ins = al_at(Insts, I),
            case (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.storex") of
                true ->
                    case (Found =:= nil orelse Found =:= []) of
                        true -> xa_air_opt_lv_find_storex_insts(Insts, al_wrap((I + 1)), N, Bid, al_cons(Bid, Ins));
                        false -> many
                    end;
                false -> xa_air_opt_lv_find_storex_insts(Insts, al_wrap((I + 1)), N, Bid, Found)
            end
    end.

%% Recognizes an elementwise map loop (`f64-vec`, `f32-vec`, `i64-vec`, `i32-vec`, or `u8-vec`, either 1-block pure
%% store or `pwf`-guarded FBIP loop) whose single store runs on every iteration: returns `#(ety kind sc lanes dst-op
%% dst-idx pwf-idx expr)` or nil.
xa_air_opt_lv_match_map(Lp, Iv, Fx) ->
    Blocks = al_at(Fx, 0),
    Bids = al_at(Lp, 2),
    St = xa_air_opt_lv_find_storex(Bids, Blocks, nil),
    case (St =:= nil orelse St =:= []) of
        true -> nil;
        false ->
            Sins = al_cdr(St),
            Sargs = xa_air_inst_args(Sins),
            Ety = case ((xa_list_len(Sargs) =:= 6) andalso
                al_pairp(al_nth(0, Sargs)) andalso
                (al_car(al_nth(0, Sargs)) =:= 'imm-type')) of
                true -> al_str(al_nth(1, al_nth(0, Sargs)));
                false -> nil
            end,
            Sc = case ((Ety =:= "f64") orelse (Ety =:= "i64")) of
                true -> 8;
                false -> case ((Ety =:= "f32") orelse (Ety =:= "i32")) of
                    true -> 4;
                    false -> case (Ety =:= "i8") of
                        true -> 1;
                        false -> 0
                    end
                end
            end,
            Kind = case (Ety =:= "f64") of
                true -> "f64-vec";
                false -> case (Ety =:= "f32") of
                    true -> "f32-vec";
                    false -> case (Ety =:= "i64") of
                        true -> "i64-vec";
                        false -> case (Ety =:= "i32") of
                            true -> "i32-vec";
                            false -> case (Ety =:= "i8") of
                                true -> "u8-vec";
                                false -> nil
                            end
                        end
                    end
                end
            end,
            Lanes = case (Ety =:= "i8") of
                true -> 16;
                false -> case ((Ety =:= "f32") orelse (Ety =:= "i32")) of
                    true -> 4;
                    false -> 2
                end
            end,
            Dstop = case (Sc > 0) of
                true -> al_nth(1, Sargs);
                false -> nil
            end,
            Hps = xa_air_blk_params(al_at(Blocks, al_at(Lp, 0))),
            case (not ((Sc > 0) andalso
                (xa_air_opt_loop_imm(al_nth(4, Sargs)) =:= 11) andalso
                al_truthy(xa_air_opt_lv_idx_ok_p(al_nth(2, Sargs), xa_air_opt_loop_imm(al_nth(3, Sargs)), Sc, Iv, Fx)) andalso
                al_truthy(xa_air_opt_licm_var_p(Dstop)) andalso
                al_truthy(xa_air_opt_loop_kind_p(xa_air_opt_licm_facts_of(al_nth(1, Dstop), al_at(Fx, 2)), Kind)))) of
                true -> nil;
                false ->
                    Didx = xa_air_opt_loop_param_idx(Hps, al_nth(1, Dstop), 0),
                    PwfIdx = xa_air_opt_lv_find_pwf_idx(Hps, 0, xa_air_blk_attrs(al_at(Blocks, al_at(Lp, 0)))),
                    OkIdxs = case ((Didx >= 0) andalso (PwfIdx >= 0)) of
                        true -> [Didx, PwfIdx];
                        false -> case (Didx >= 0) of
                            true -> [Didx];
                            false -> nil
                        end
                    end,
                    Dead = case (Didx >= 0) of
                        true -> xa_air_opt_lv_slow_blks(Bids, St, Lp, Fx, #{});
                        false -> #{}
                    end,
                    Each = xa_air_opt_lv_store_each_iter_p(al_car(St), Dead, Lp, Fx),
                    InvOk = case al_truthy(Each) of
                        true ->
                            case al_truthy(xa_air_opt_loop_inv_p(Dstop, Lp, Fx)) of
                                true ->
                                    xa_air_opt_lv_body_safe_map_p(Bids, Blocks, #{});
                                false -> nil
                            end;
                        false -> nil
                    end,
                    PwfOk = case al_truthy(Each) of
                        true ->
                            case (Didx >= 0) of
                                true ->
                                    xa_air_opt_lv_pwf_store_ok_p(al_car(St), al_nth(1, Dstop), Didx, Dead, Lp, Fx);
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Oinv = case al_truthy(Each) of
                        true ->
                            xa_air_opt_lv_other_inv_p(Hps, 0, al_at(Iv, 0), OkIdxs, Lp, Fx);
                        false -> nil
                    end,
                    E3 = case (al_truthy(Oinv) andalso
                        (al_truthy(PwfOk) orelse (al_truthy(InvOk) andalso (xa_list_len(Bids) =:= 2)))) of
                        true -> xa_air_opt_lv_map_expr(al_nth(5, Sargs), Ety, Kind, Sc, Lp, Iv, Fx);
                        false -> nil
                    end,
                    Expr = case ((E3 =:= nil orelse E3 =:= []) andalso
                        al_truthy(Oinv) andalso
                        (al_truthy(PwfOk) orelse (al_truthy(InvOk) andalso (al_car(St) =:= al_at(Lp, 3))))) of
                        true -> xa_air_opt_lv_mmt_expr(al_nth(5, Sargs), Ety, Kind, Sc, Lp, Iv, Fx);
                        false -> E3
                    end,
                    case ((Expr =:= nil orelse Expr =:= []) orelse
                        al_truthy(xa_air_opt_list_has_eq_p(xa_air_opt_lv_expr_vecs(Expr), Dstop))) of
                        true -> nil;
                        false -> al_vec([Ety, Kind, Sc, Lanes, Dstop, Didx, PwfIdx, Expr])
                    end
            end
    end.

%% Index of the `pwf` header parameter named by `(pwfc-<name>)` attribute, or -1.
% -spec xa_air_opt_lv_find_pwf_idx(any(), integer(), any()) -> any().
xa_air_opt_lv_find_pwf_idx(Hps, K, Attrs) ->
    case (Hps =:= nil orelse Hps =:= []) of
        true -> -1;
        false -> case al_truthy(xa_air_opt_licm_tag_p(Attrs, ("pwfc-" ++ al_nth(0, al_car(Hps))))) of
            true -> K;
            false -> xa_air_opt_lv_find_pwf_idx(al_cdr(Hps), al_wrap((K + 1)), Attrs)
        end
    end.

%% Verifies that a `pwf`-guarded store block `sbid` jumps to the latch passing `(dst, 1)`, that the latch hands that
%% value (or `dst` itself) back to header parameter `didx`, and that every body block outside `dead` (the proven-dead
%% setter slow paths, xa-air-opt-lv-slow-blks) has no calls other than `rt_w1d_vec_writable`.
% -spec xa_air_opt_lv_pwf_store_ok_p(any(), any(), integer(), any(), any(), any()) -> any().
xa_air_opt_lv_pwf_store_ok_p(Sbid, Dnm, Didx, Dead, Lp, Fx) ->
    Blocks = al_at(Fx, 0),
    Sblk = al_at(Blocks, Sbid),
    Sterm = xa_air_blk_term(Sblk),
    Sargs = case (Sterm =:= nil orelse Sterm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Sterm)
    end,
    Lbid = al_at(Lp, 3),
    Lblk = al_at(Blocks, Lbid),
    Lps = xa_air_blk_params(Lblk),
    La = al_nth(Didx, al_at(Lp, 6)),
    case (not (Sterm =:= nil orelse Sterm =:= [])) of
        true ->
            case (xa_air_opt_licm_opstr(xa_air_term_op(Sterm)) =:= "jump") of
                true ->
                    case (xa_list_len(Sargs) =:= 1) of
                        true ->
                            case (al_nth(1, al_car(Sargs)) =:= xa_air_blk_name(Lblk)) of
                                true ->
                                    case ((al_nth(2, al_car(Sargs)) =:= [[var, Dnm]]) orelse
                                        (al_nth(2, al_car(Sargs)) =:= [[var, Dnm], ['imm-i', 1]])) of
                                        true ->
                                            case ((La =:= [var, Dnm]) orelse
                                                ((is_list(Lps) andalso Lps =/= []) andalso (La =:= [var, al_nth(0, al_car(Lps))]))) of
                                                true ->
                                                    xa_air_opt_lv_body_safe_map_p(al_at(Lp, 2), Blocks, Dead);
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
    end.

%% True when every path from the header to the latch that avoids the proven-dead setter slow paths `dead` runs through
%% store block `sbid`, so the store executes on every vector iteration and a conditional store such as `(if c
%% (f64-vec-set v i x) v)` stays scalar. Any other cold block (a generic `vec-ref`, `at` or `vec-len` slow path that
%% rejoins the body) is walked like a hot one, and xa-air-opt-lv-body-safe-map-p rejects its call.
xa_air_opt_lv_store_each_iter_p(Sbid, Dead, Lp, Fx) ->
    H = al_at(Lp, 0),
    xa_air_opt_lv_no_bypass_p(xa_air_opt_lv_succ_ids(H, Fx), al_put(Dead, H, true), Sbid, Lp, Fx).

%% Worklist walk of the loop body from the header that never enters `sbid` or a block of `seen` (the visited and the
%% proven-dead ones): nil as soon as it reaches the latch (a path that skips the store), t when the worklist drains.
xa_air_opt_lv_no_bypass_p(Wl, Seen, Sbid, Lp, Fx) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false ->
            B = al_car(Wl),
            case (maps:is_key(B, Seen) orelse (B =:= Sbid) orelse (not maps:is_key(B, al_at(Lp, 1)))) of
                true -> xa_air_opt_lv_no_bypass_p(al_cdr(Wl), Seen, Sbid, Lp, Fx);
                false -> case (B =:= al_at(Lp, 3)) of
                    true -> nil;
                    false -> xa_air_opt_lv_no_bypass_p(
                        (xa_air_opt_lv_succ_ids(B, Fx) ++ al_cdr(Wl)),
                        al_put(Seen, B, true),
                        Sbid,
                        Lp,
                        Fx
                    )
                end
            end
    end.

%% Block ids of the targets of block `b`'s terminator (names missing from the block index are dropped).
xa_air_opt_lv_succ_ids(B, Fx) ->
    xa_air_opt_lv_ref_ids(xa_air_opt_loop_blk_refs(al_at(al_at(Fx, 0), B)), al_at(Fx, 1), nil).

%% Tail-recursive block-reference to block-id mapping for xa-air-opt-lv-succ-ids.
xa_air_opt_lv_ref_ids(Refs, Blkidx, Acc) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> Acc;
        false ->
            Tid = maps:get(al_nth(1, al_car(Refs)), Blkidx, nil),
            xa_air_opt_lv_ref_ids(
                al_cdr(Refs),
                Blkidx,
                case is_number(Tid) of
                    true -> al_cons(Tid, Acc);
                    false -> Acc
                end
            )
    end.

%% True when every block in `bids` outside `dead` (the proven-dead setter slow paths, xa-air-opt-lv-slow-blks), cold
%% ones included, has no calls other than `rt_w1d_vec_writable` and no allocations: the vector loop runs none of the
%% scalar body's blocks, so a cold block that calls a raising runtime routine (a generic `vec-ref` slow path) must
%% keep the loop scalar.
xa_air_opt_lv_body_safe_map_p(Bids, Blocks, Dead) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> true;
        false -> case (maps:is_key(al_car(Bids), Dead) orelse
            al_truthy(xa_air_opt_lv_safe_map_insts_p(
                xa_air_blk_insts(al_at(Blocks, al_car(Bids))),
                0,
                al_len(xa_air_blk_insts(al_at(Blocks, al_car(Bids))))
            ))) of
            true -> xa_air_opt_lv_body_safe_map_p(al_cdr(Bids), Blocks, Dead);
            false -> nil
        end
    end.

%% Map of the blocks among `bids` that are the in-place setter's own slow path for map store `st` (`(sbid . storex)`):
%% a cold `rt_fbip_<k>_vec_set` / `rt_b_<k>_vec_set` call on the stored container, after at most a boxing of the
%% value, that rejoins the store block's successor and is entered only on the failure arm of guards the vector loop
%% proves (xa-air-opt-lv-slow-guard-p). Such a block never runs in the vector range; no other block is exempt.
xa_air_opt_lv_slow_blks(Bids, St, Lp, Fx, Acc) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Acc;
        false ->
            xa_air_opt_lv_slow_blks(
                al_cdr(Bids),
                St,
                Lp,
                Fx,
                case al_truthy(xa_air_opt_lv_slow_path_p(al_car(Bids), St, Lp, Fx)) of
                    true -> al_put(Acc, al_car(Bids), true);
                    false -> Acc
                end
            )
    end.

%% True when block id `b` is a setter slow path for map store `st` as described at xa-air-opt-lv-slow-blks.
% -spec xa_air_opt_lv_slow_path_p(integer(), any(), any(), any()) -> any().
xa_air_opt_lv_slow_path_p(B, St, Lp, Fx) ->
    Blocks = al_at(Fx, 0),
    Blk = al_at(Blocks, B),
    Ins = xa_air_blk_insts(Blk),
    N = al_len(Ins),
    Term = xa_air_blk_term(Blk),
    Sterm = xa_air_blk_term(al_at(Blocks, al_car(St))),
    Call = case (N > 0) of
        true -> al_at(Ins, al_wrap((N - 1)));
        false -> nil
    end,
    Cargs = case (Call =:= nil orelse Call =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Call)
    end,
    case (not (B =:= al_car(St))) of
        true ->
            case al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "cold")) of
                true ->
                    case (not (Call =:= nil orelse Call =:= [])) of
                        true ->
                            case (xa_air_opt_licm_opstr(xa_air_inst_op(Call)) =:= "call.rt") of
                                true ->
                                    case al_truthy(xa_air_opt_lv_setter_rt_p(xa_air_v_callee_name(Cargs))) of
                                        true ->
                                            case (al_nth(1, Cargs) =:= al_nth(1, xa_air_inst_args(al_cdr(St)))) of
                                                true ->
                                                    case al_truthy(xa_air_opt_lv_box_insts_p(Ins, 0, al_wrap((N - 1)))) of
                                                        true ->
                                                            case (not (Term =:= nil orelse Term =:= [])) of
                                                                true ->
                                                                    case (not (Sterm =:= nil orelse Sterm =:= [])) of
                                                                        true ->
                                                                            case (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "jump") of
                                                                                true ->
                                                                                    case (xa_air_opt_licm_opstr(xa_air_term_op(Sterm)) =:= "jump") of
                                                                                        true ->
                                                                                            case (al_nth(1, al_car(xa_air_term_args(Term))) =:= al_nth(1, al_car(xa_air_term_args(Sterm)))) of
                                                                                                true ->
                                                                                                    xa_air_opt_lv_guarded_preds_p(maps:get(B, al_at(Fx, 3), nil), xa_air_blk_name(Blk), St, Lp, Fx);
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
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when runtime routine name `cn` is a packed-vector setter (`rt_fbip_<k>_vec_set` or `rt_b_<k>_vec_set`).
xa_air_opt_lv_setter_rt_p(Cn) ->
    ((Cn =:= "rt_fbip_f64_vec_set") orelse
        (Cn =:= "rt_fbip_f32_vec_set") orelse
        (Cn =:= "rt_fbip_i64_vec_set") orelse
        (Cn =:= "rt_fbip_i32_vec_set") orelse
        (Cn =:= "rt_fbip_u8_vec_set") orelse
        (Cn =:= "rt_b_f64_vec_set") orelse
        (Cn =:= "rt_b_f32_vec_set") orelse
        (Cn =:= "rt_b_i64_vec_set") orelse
        (Cn =:= "rt_b_i32_vec_set") orelse
        (Cn =:= "rt_b_u8_vec_set")).

%% True when insts[i..n) only box the stored value (`l.alloc`, `l.store`.
% -spec xa_air_opt_lv_box_insts_p(any(), integer(), integer()) -> any().
xa_air_opt_lv_box_insts_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(begin
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Insts, I))),
            ((Op =:= "l.alloc") orelse (Op =:= "l.store") orelse (Op =:= "l.tag"))
        end) of
            true -> xa_air_opt_lv_box_insts_p(Insts, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% True when every predecessor (ids `ps`) of the block named `bn` is a loop block ending in `(br c T bn)` with `bn`
%% only on the failure arm (passing no values) of a guard `c` the vector loop proves for map store `st`.
xa_air_opt_lv_guarded_preds_p(Ps, Bn, St, Lp, Fx) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false ->
            Pt = xa_air_blk_term(al_at(al_at(Fx, 0), al_car(Ps))),
            Pa = case (Pt =:= nil orelse Pt =:= []) of
                true -> nil;
                false -> xa_air_term_args(Pt)
            end,
            case (maps:is_key(al_car(Ps), al_at(Lp, 1)) andalso
                (not (Pt =:= nil orelse Pt =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_term_op(Pt)) =:= "br") andalso
                (xa_list_len(Pa) =:= 3) andalso
                al_truthy(xa_air_opt_loop_ref_p(al_nth(1, Pa))) andalso
                al_truthy(xa_air_opt_loop_ref_p(al_nth(2, Pa))) andalso
                (not (al_nth(1, al_nth(1, Pa)) =:= Bn)) andalso
                (al_nth(1, al_nth(2, Pa)) =:= Bn) andalso
                al_null(al_nth(2, al_nth(2, Pa))) andalso
                al_truthy(xa_air_opt_lv_slow_guard_p(al_nth(0, Pa), St, Fx))) of
                true -> xa_air_opt_lv_guarded_preds_p(al_cdr(Ps), Bn, St, Lp, Fx);
                false -> nil
            end
    end.

%% True when branch condition `c` is a setter guard the vector map loop proves for store `st` on every vector
%% iteration: `sandbox != 2` and the stored container's `rt_w1d_vec_writable` probe (checked by the preheader, no call
%% in between), `index <u len(dst)` on the store index (the preheader's length check), or the stored value's byte
%% (`<=u 255`) or `i32` range test (byte xor/and/or is closed; `i32` maps replay the scalar loop on overflow and range
%% check their scalars in the preheader).
xa_air_opt_lv_slow_guard_p(C, St, Fx) ->
    Sargs = xa_air_inst_args(al_cdr(St)),
    Dst = al_nth(1, Sargs),
    Ety = al_str(al_nth(1, al_nth(0, Sargs))),
    Op = xa_air_opt_loop_def_op(C, Fx),
    Ca = xa_air_opt_loop_def_args(C, Fx),
    K = case (xa_list_len(Ca) =:= 2) of
        true -> xa_air_opt_loop_imm(al_nth(1, Ca));
        false -> nil
    end,
    Vt = case (xa_air_opt_loop_def_op(al_nth(5, Sargs), Fx) =:= "l.trunc") of
        true -> al_nth(1, xa_air_opt_loop_def_args(al_nth(5, Sargs), Fx));
        false -> nil
    end,
    W = case (xa_list_len(Ca) =:= 2) of
        true -> al_nth(0, Ca);
        false -> nil
    end,
    Wa = xa_air_opt_loop_def_args(W, Fx),
    case (W =:= nil orelse W =:= []) of
        true -> nil;
        false -> case ((Op =:= "l.ne") andalso (K =:= 2)) of
            true -> xa_air_opt_licm_sandbox_tc_p(xa_air_opt_loop_def_op(W, Fx), Wa);
            false -> case ((Op =:= "l.ne") andalso (K =:= 0)) of
                true -> xa_air_opt_lv_probe_of_p(W, Dst, Fx);
                false -> case (Op =:= "l.ult") of
                    true -> ((W =:= al_nth(2, Sargs)) andalso
                        (xa_air_opt_loop_def_op(al_nth(1, Ca), Fx) =:= "l.load") andalso
                        (al_nth(1, xa_air_opt_loop_def_args(al_nth(1, Ca), Fx)) =:= Dst) andalso
                        (xa_air_opt_loop_imm(al_nth(2, xa_air_opt_loop_def_args(al_nth(1, Ca), Fx))) =:= 3));
                    false -> case (Vt =:= nil orelse Vt =:= []) of
                        true -> nil;
                        false -> case (Ety =:= "i8") of
                            true -> ((Op =:= "l.ule") andalso (K =:= 255) andalso (W =:= Vt));
                            false -> case (Ety =:= "i32") of
                                true -> ((W =:= Vt) andalso
                                    (((Op =:= "l.ge") andalso (K =:= -2147483648)) orelse
                                        ((Op =:= "l.le") andalso (K =:= 2147483647))));
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when `w` is `(call.rt rt_w1d_vec_writable (l.sub (l.val.bits dst) 5))`, the ownership probe of container `dst`.
xa_air_opt_lv_probe_of_p(W, Dst, Fx) ->
    Wa = xa_air_opt_loop_def_args(W, Fx),
    Q = case (xa_list_len(Wa) =:= 2) of
        true -> al_nth(1, Wa);
        false -> nil
    end,
    Qa = xa_air_opt_loop_def_args(Q, Fx),
    ((xa_air_opt_loop_def_op(W, Fx) =:= "call.rt") andalso
        (xa_air_v_callee_name(Wa) =:= "rt_w1d_vec_writable") andalso
        (xa_air_opt_loop_def_op(Q, Fx) =:= "l.sub") andalso
        (xa_list_len(Qa) =:= 2) andalso
        (xa_air_opt_loop_imm(al_nth(1, Qa)) =:= 5) andalso
        (xa_air_opt_loop_def_op(al_nth(0, Qa), Fx) =:= "l.val.bits") andalso
        (xa_air_opt_loop_def_args(al_nth(0, Qa), Fx) =:= [Dst])).

%% Tail-recursive instruction check for xa-air-opt-lv-body-safe-map-p.
% -spec xa_air_opt_lv_safe_map_insts_p(any(), integer(), integer()) -> any().
xa_air_opt_lv_safe_map_insts_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            case ((xa_air_opt_licm_op_class(Op) =:= pure) orelse
                al_truthy(xa_air_opt_lv_cmp_op_p(Op)) orelse
                (Op =:= "l.load") orelse
                (Op =:= "l.loadx") orelse
                (Op =:= "l.storex") orelse
                (Op =:= "l.tc.load") orelse
                ((Op =:= "call.rt") andalso
                    (xa_air_v_callee_name(xa_air_inst_args(Ins)) =:= "rt_w1d_vec_writable"))) of
                true -> xa_air_opt_lv_safe_map_insts_p(Insts, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% Collects all source vector operands referenced by a map expression `expr` (tree leaves in order for `'mmt`).
xa_air_opt_lv_expr_vecs(Expr) ->
    case (al_car(Expr) =:= axpy) of
        true -> [al_nth(1, Expr), al_nth(2, Expr)];
        false -> case (al_car(Expr) =:= fused) of
            true -> xa_air_opt_lv_fused_bases(al_nth(2, Expr), nil);
            false -> case (al_car(Expr) =:= mmt) of
                true -> xa_air_opt_lv_mmt_bases(xa_air_opt_lv_mmt_leaves(al_nth(1, Expr), vec, nil), nil);
                false -> L0 = al_nth(2, Expr),
                L1 = al_nth(3, Expr),
                (case (al_car(L0) =:= vec) of
    true -> [al_nth(1, L0)];
    false -> nil
end ++ case (al_car(L1) =:= vec) of
    true -> [al_nth(1, L1)];
    false -> nil
end)
            end
        end
    end.

%% Base operands of `('vec base)` leaves vs (in reverse leaf order), prepended to acc so the result is in leaf order.
xa_air_opt_lv_mmt_bases(Vs, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Acc;
        false -> xa_air_opt_lv_mmt_bases(al_cdr(Vs), al_cons(al_nth(1, al_car(Vs)), Acc))
    end.

%% Materializes all source vectors and emits bounds + pointer-disjointness (`dst != src`) checks: returns `(list
%% mat-vecs conds state)` or nil.
xa_air_opt_lv_mat_srcs(Srcs, DstBits, Uhi, Lp, Fx, Am, Ms, Mvs, Conds) ->
    case (Srcs =:= nil orelse Srcs =:= []) of
        true -> [lists:reverse(Mvs), Conds, Ms];
        false ->
            R = xa_air_opt_loop_mat(al_car(Srcs), Lp, Fx, Am, Ms, 0),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false ->
                    Cl = xa_air_opt_lv_chk_len(al_car(R), 3, Uhi, al_cdr(R), Fx),
                    Sb = xa_air_opt_loop_emit(al_cdr(Cl), "lv_sb", "i64", "l.val.bits", [al_car(R)], Fx),
                    Cd = xa_air_opt_loop_emit(al_cdr(Sb), "lv_dj", "b1", "l.ne", [DstBits, al_car(Sb)], Fx),
                    xa_air_opt_lv_mat_srcs(
                        al_cdr(Srcs),
                        DstBits,
                        Uhi,
                        Lp,
                        Fx,
                        Am,
                        al_cdr(Cd),
                        al_cons(al_car(R), Mvs),
                        [al_car(Cl) | al_cons(al_car(Cd), Conds)]
                    )
            end
    end.

%% Emits FBIP writability checks (`sandbox != 2` and `rt_w1d_vec_writable`) when `didx >= 0`: returns `(conds . state)`.
% -spec xa_air_opt_lv_map_wr_chks(integer(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_map_wr_chks(Didx, Mdst, Ms, Fx, Conds) ->
    case (Didx < 0) of
        true -> al_cons(Conds, Ms);
        false ->
            Sb = xa_air_opt_loop_emit(
                Ms,
                "lv_sb",
                "i64",
                "l.tc.load",
                [['imm-type', "i64"], ['imm-sym', "sandbox"]],
                Fx
            ),
            Csb = xa_air_opt_loop_emit(al_cdr(Sb), "lv_ns", "b1", "l.ne", [al_car(Sb), ['imm-i', 2]], Fx),
            Db0 = xa_air_opt_loop_emit(al_cdr(Csb), "lv_d0", "i64", "l.val.bits", [Mdst], Fx),
            Dp = xa_air_opt_loop_emit(al_cdr(Db0), "lv_dp", "i64", "l.sub", [al_car(Db0), ['imm-i', 5]], Fx),
            Wr = xa_air_opt_loop_emit(
                al_cdr(Dp),
                "lv_wr",
                "i64",
                "call.rt",
                [['imm-sym', "rt_w1d_vec_writable"], al_car(Dp)],
                Fx
            ),
            Cwr = xa_air_opt_loop_emit(al_cdr(Wr), "lv_cw", "b1", "l.ne", [al_car(Wr), ['imm-i', 0]], Fx),
            al_cons([al_car(Csb) | al_cons(al_car(Cwr), Conds)], al_cdr(Cwr))
    end.

%% Emits the 128-bit SIMD elementwise map loop in front of `lp`: returns `(new-fn . vhdr-name)` or nil.
xa_air_opt_lv_emit_map(Fn, Fx, Lp, Iv, Spec) ->
    Dk = xa_air_opt_loop_disp(Lp, Fx, #{}),
    Am = al_at(Dk, 2),
    Lanes = al_at(Spec, 3),
    Pr = xa_air_opt_lv_pre_range(Lp, Iv, Fx, Dk, Lanes),
    Didx = al_at(Spec, 5),
    Mdst = case (Pr =:= nil orelse Pr =:= []) of
        true -> nil;
        false -> case (Didx >= 0) of
            true -> al_cons(maps:get(al_nth(1, al_at(Spec, 4)), Am, nil), al_at(Pr, 4));
            false -> xa_air_opt_loop_mat(al_at(Spec, 4), Lp, Fx, Am, al_at(Pr, 4), 0)
        end
    end,
    case (Mdst =:= nil orelse Mdst =:= []) of
        true -> nil;
        false ->
            Wc = xa_air_opt_lv_map_wr_chks(Didx, al_car(Mdst), al_cdr(Mdst), Fx, al_at(Pr, 0)),
            Cdl = xa_air_opt_lv_chk_len(al_car(Mdst), 3, al_at(Pr, 3), al_cdr(Wc), Fx),
            Db = xa_air_opt_loop_emit(al_cdr(Cdl), "lv_db", "i64", "l.val.bits", [al_car(Mdst)], Fx),
            Sr = xa_air_opt_lv_mat_srcs(
                xa_air_opt_lv_expr_vecs(al_at(Spec, 7)),
                al_car(Db),
                al_at(Pr, 3),
                Lp,
                Fx,
                Am,
                al_cdr(Db),
                nil,
                al_cons(al_car(Cdl), al_car(Wc))
            ),
            case (Sr =:= nil orelse Sr =:= []) of
                true -> nil;
                false -> case (al_car(al_at(Spec, 7)) =:= mmt) of
                    true -> xa_air_opt_lv_emit_mmt_build(
                        Fn,
                        Fx,
                        Lp,
                        Iv,
                        Spec,
                        Dk,
                        Pr,
                        al_car(Mdst),
                        al_nth(0, Sr),
                        al_nth(1, Sr),
                        al_nth(2, Sr)
                    );
                    false -> xa_air_opt_lv_emit_map_build(
                        Fn,
                        Fx,
                        Lp,
                        Iv,
                        Spec,
                        Dk,
                        Pr,
                        al_car(Mdst),
                        al_nth(0, Sr),
                        al_nth(1, Sr),
                        al_nth(2, Sr)
                    )
                end
            end
    end.

%% Prepares and broadcasts a scalar operand for a map expression, adding exact-f32 or i32-range preheader guards:
%% returns `(list vsc conds state)` or nil.
xa_air_opt_lv_map_prep_sc(Ety, Vty, Expr, Lp, Fx, Am, Conds, Ms) ->
    Sv = xa_air_opt_lv_map_sc_val(Ety, Expr, Lp, Fx, Am, Conds, Ms),
    case (Sv =:= nil orelse Sv =:= []) of
        true -> nil;
        false -> case al_null(al_nth(0, Sv)) of
            true -> Sv;
            false -> Vsc = xa_air_opt_loop_emit(
                al_nth(2, Sv),
                "lv_vs",
                Vty,
                "v.broadcast",
                [['imm-type', Vty], al_nth(0, Sv)],
                Fx
            ),
            [al_car(Vsc), al_nth(1, Sv), al_cdr(Vsc)]
        end
    end.

%% The loop-invariant scalar operand of map expression `expr` (an axpy multiplier or a `('sc op tag-p)` leaf)
%% materialized in the preheader as the lane value every width broadcasts: an `f32` lane takes the scalar narrowed to
%% `f32` (guarded by an exact round trip, so the scalar op is the lane op), an `i32` lane the untagged scalar (guarded
%% to the `i32` range, or to 16 bits for a multiply), any other lane the scalar itself. Returns `(list scalar-or-nil
%% conds state)`, the guards consed onto `conds`, or nil when it cannot be materialized.
xa_air_opt_lv_map_sc_val(Ety, Expr, Lp, Fx, Am, Conds, Ms) ->
    ScInfo = case (al_car(Expr) =:= axpy) of
        true -> [al_nth(3, Expr), nil];
        false -> case (al_car(al_nth(2, Expr)) =:= sc) of
            true -> [al_nth(1, al_nth(2, Expr)), al_nth(2, al_nth(2, Expr))];
            false -> case (al_car(al_nth(3, Expr)) =:= sc) of
                true -> [al_nth(1, al_nth(3, Expr)), al_nth(2, al_nth(3, Expr))];
                false -> nil
            end
        end
    end,
    Msc = case (ScInfo =:= nil orelse ScInfo =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_mat(al_nth(0, ScInfo), Lp, Fx, Am, Ms, 0)
    end,
    case (ScInfo =:= nil orelse ScInfo =:= []) of
        true -> [nil, Conds, Ms];
        false -> case (Msc =:= nil orelse Msc =:= []) of
            true -> nil;
            false -> case (Ety =:= "f32") of
                true -> F32s = xa_air_opt_loop_emit(al_cdr(Msc), "lv_sf", "f32", "l.cvt.f32.f64", [al_car(Msc)], Fx),
                F64b = xa_air_opt_loop_emit(al_cdr(F32s), "lv_sb", "f64", "l.cvt.f64.f32", [al_car(F32s)], Fx),
                Ceq = xa_air_opt_loop_emit(
                    al_cdr(F64b),
                    "lv_se",
                    "b1",
                    "l.fcmp",
                    [['imm-sym', "oeq"], al_car(F64b), al_car(Msc)],
                    Fx
                ),
                [al_car(F32s), al_cons(al_car(Ceq), Conds), al_cdr(Ceq)];
                false -> case (Ety =:= "i32") of
                    true -> TagP = al_nth(1, ScInfo),
                    Su = case al_truthy(TagP) of
                        true -> xa_air_opt_loop_emit(al_cdr(Msc), "lv_su", "i64", "l.sar", [al_car(Msc), ['imm-i', 3]], Fx);
                        false -> Msc
                    end,
                    MulP = ((al_car(Expr) =:= bin) andalso (al_nth(1, Expr) =:= "v.mul")),
                    Lo = case al_truthy(MulP) of
                        true -> -32768;
                        false -> -2147483648
                    end,
                    Hi = case al_truthy(MulP) of
                        true -> 32767;
                        false -> 2147483647
                    end,
                    Cge = xa_air_opt_loop_emit(al_cdr(Su), "lv_s1", "b1", "l.ge", [al_car(Su), ['imm-i', Lo]], Fx),
                    Cle = xa_air_opt_loop_emit(al_cdr(Cge), "lv_s2", "b1", "l.le", [al_car(Su), ['imm-i', Hi]], Fx),
                    [al_car(Su), [al_car(Cge) | al_cons(al_car(Cle), Conds)], al_cdr(Cle)];
                    false -> case (Ety =:= "i8") of
                        true -> TagP_1 = al_nth(1, ScInfo),
                        Tl = case al_truthy(TagP_1) of
                            true -> xa_air_opt_loop_emit(al_cdr(Msc), "lv_tl", "i64", "l.and", [al_car(Msc), ['imm-i', 7]], Fx);
                            false -> nil
                        end,
                        Ct = case al_truthy(TagP_1) of
                            true -> xa_air_opt_loop_emit(al_cdr(Tl), "lv_tf", "b1", "l.eq", [al_car(Tl), ['imm-i', 0]], Fx);
                            false -> nil
                        end,
                        Su_1 = case al_truthy(TagP_1) of
                            true -> xa_air_opt_loop_emit(al_cdr(Ct), "lv_su", "i64", "l.sar", [al_car(Msc), ['imm-i', 3]], Fx);
                            false -> Msc
                        end,
                        Cs0 = case al_truthy(TagP_1) of
                            true -> al_cons(al_car(Ct), Conds);
                            false -> Conds
                        end,
                        WrapP = ((al_car(Expr) =:= bin) andalso (al_nth(1, Expr) =:= "v.add")),
                        case al_truthy(WrapP) of
                            true -> [al_car(Su_1), Cs0, al_cdr(Su_1)];
                            false ->
                                Cu = xa_air_opt_loop_emit(al_cdr(Su_1), "lv_s8", "b1", "l.ult", [al_car(Su_1), ['imm-i', 256]], Fx),
                                [al_car(Su_1), al_cons(al_car(Cu), Cs0), al_cdr(Cu)]
                        end;
                        false -> [al_car(Msc), Conds, al_cdr(Msc)]
                    end
                end
            end
        end
    end.

%% Returns the `i32` overflow tracking kind for a map (`'add`, `'sub`, `'mul`), or nil when no overflow check is needed.
xa_air_opt_lv_map_ovf_kind(Ety, Expr) ->
    case ((Ety =:= "i32") andalso (al_car(Expr) =:= bin)) of
        true ->
            case (al_nth(1, Expr) =:= "v.add") of
                true -> add;
                false -> case (al_nth(1, Expr) =:= "v.sub") of
                    true -> sub;
                    false -> case (al_nth(1, Expr) =:= "v.mul") of
                        true -> mul;
                        false -> nil
                    end
                end
            end;
        false -> nil
    end.

%% Builds the `v_ovf` exit check block for `i32-vec` add/sub/mul maps: jumps to scalar remainder `H(hvs)` on ok or
%% replays scalar `H(dps)` if any lane overflowed (or exceeded 16-bit safe mul range).
xa_air_opt_lv_map_ovf_exit(VeNm, Lp, Dps, OvfKind, Fx, Taken) ->
    Hps = xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))),
    R = xa_air_opt_loop_name_vals(Hps, Fx, #{}, Taken),
    Eps0 = xa_air_opt_loop_ren_params(Hps, al_car(R), nil),
    Hvs = xa_air_opt_loop_param_vars(Eps0, nil),
    VoN = xa_air_opt_licm_fresh("lv_eo", "_", 0, al_at(Fx, 2), al_cdr(R)),
    Epx = [[VoN, [vec, "i32", 4]]],
    Ms0 = xa_air_opt_loop_ms(al_put(al_cdr(R), VoN, true)),
    Oo = xa_air_opt_lv_red4_i32([var, VoN], "l.or", Ms0, Fx),
    Mask = case (OvfKind =:= mul) of
        true -> -65536;
        false -> -2147483648
    end,
    Om = xa_air_opt_loop_emit(al_cdr(Oo), "lv_om", "i64", "l.and", [al_car(Oo), ['imm-i', Mask]], Fx),
    Ok = xa_air_opt_loop_emit(al_cdr(Om), "lv_ok", "b1", "l.eq", [al_car(Om), ['imm-i', 0]], Fx),
    xa_air_mk_blk(
        -1,
        VeNm,
        (Eps0 ++ Epx),
        xa_air_list_to_vec(lists:reverse(al_at(al_cdr(Ok), 0))),
        xa_air_mk_term(
            "br",
            [al_car(Ok), ['blk-ref', al_at(Lp, 5), Hvs], ['blk-ref', al_at(Lp, 5), Dps]],
            nil,
            nil
        ),
        nil
    ).

%% Second half of xa-air-opt-lv-emit-map: a map that also runs on 256-bit vectors (xa-air-opt-lv-map-wide) goes to
%% xa-air-opt-lv-emit-map-dual; otherwise broadcasts any scalar operand and builds `vhdr`, `vbody`, optional `vexit`,
%% and `dblk`.
xa_air_opt_lv_emit_map_build(Fn, Fx, Lp, Iv, Spec, Dk, Pr, Mdst, Msrcs, Conds, Ms) ->
    case (xa_air_opt_lv_map_wide(Spec) > 0) of
        true -> xa_air_opt_lv_emit_map_dual(Fn, Fx, Lp, Iv, Spec, Dk, Pr, Mdst, Msrcs, Conds, Ms);
        false -> xa_air_opt_lv_emit_map_w2(Fn, Fx, Lp, Iv, Spec, Dk, Pr, Mdst, Msrcs, Conds, Ms)
    end.

%% Lanes of the 256-bit arm of a family 3 map, or 0 for a 128-bit-only map: every lane of the vector op must be
%% exactly the scalar op and have a register-resident AVX2 form (xa-be-x64-v-binop-opc). `f64` takes 4 lanes for an
%% add, sub, mul, div, axpy or fused FMA (`l.fmsub` and `min`/`max` keep the 2-lane form), `f32` 8 lanes for an add or
%% mul (vaddps / vmulps, each lane correctly rounded like the scalar op it replaces), `i64` 4 lanes for a wrapping
%% add, xor or or, and `i32` 8 or `i8` 32 lanes for an xor or or. An `i32` add, sub or mul, whose overflow tracking
%% needs per-lane AND and SUB forms, keeps the 128-bit loop.
xa_air_opt_lv_map_wide(Spec) ->
    Ety = al_at(Spec, 0),
    Expr = al_at(Spec, 7),
    Vop = case (al_car(Expr) =:= bin) of
        true -> al_nth(1, Expr);
        false -> ""
    end,
    BitsP = ((Vop =:= "v.xor") orelse (Vop =:= "v.or")),
    case (Ety =:= "f64") of
        true -> case ((al_car(Expr) =:= axpy) orelse
            ((al_car(Expr) =:= fused) andalso (al_nth(1, Expr) =:= "l.fma")) orelse
            (Vop =:= "v.add") orelse
            (Vop =:= "v.sub") orelse
            (Vop =:= "v.mul") orelse
            (Vop =:= "v.div")) of
            true -> 4;
            false -> 0
        end;
        false -> case (Ety =:= "f32") of
            true -> case ((Vop =:= "v.add") orelse (Vop =:= "v.mul")) of
                true -> 8;
                false -> 0
            end;
            false -> case (Ety =:= "i64") of
                true -> case (al_truthy(BitsP) orelse (Vop =:= "v.add")) of
                    true -> 4;
                    false -> 0
                end;
                false -> case (Ety =:= "i32") of
                    true -> case al_truthy(BitsP) of
                        true -> 8;
                        false -> 0
                    end;
                    false -> case (Ety =:= "i8") of
                        true -> case al_truthy(BitsP) of
                            true -> 32;
                            false -> 0
                        end;
                        false -> 0
                    end
                end
            end
        end
    end.

%% Materialize each invariant scalar leaf of a fused FMA expression once in the dispatch block.
% local
xa_air_opt_lv_fused_mat(Ls, Lp, Fx, Am, Ms, Acc) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> al_cons(lists:reverse(Acc), Ms);
        false -> case (al_car(al_car(Ls)) =:= vec) of
            true -> xa_air_opt_lv_fused_mat(al_cdr(Ls), Lp, Fx, Am, Ms, al_cons(nil, Acc));
            false -> R = xa_air_opt_loop_mat(al_nth(1, al_car(Ls)), Lp, Fx, Am, Ms, 0),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> xa_air_opt_lv_fused_mat(al_cdr(Ls), Lp, Fx, Am, al_cdr(R), al_cons(al_car(R), Acc))
            end
        end
    end.

%% Broadcast each materialized scalar of a fused FMA expression at width `vty` in an arm preheader.
% local
xa_air_opt_lv_fused_bcast(Scs, Vty, Ms, Fx, Acc) ->
    case (Scs =:= nil orelse Scs =:= []) of
        true -> al_cons(lists:reverse(Acc), Ms);
        false -> case al_null(al_car(Scs)) of
            true -> xa_air_opt_lv_fused_bcast(al_cdr(Scs), Vty, Ms, Fx, al_cons(nil, Acc));
            false -> B = xa_air_opt_loop_emit(Ms, "lv_vs", Vty, "v.broadcast", [['imm-type', Vty], al_car(Scs)], Fx),
            xa_air_opt_lv_fused_bcast(al_cdr(Scs), Vty, al_cdr(B), Fx, al_cons(al_car(B), Acc))
        end
    end.

%% One arm of a dual-width map at `w` lanes: the vector header `X <= lim` (exit redirected to the `v.zeroupper` block
%% `vz-nm` when given), a preheader `pre-nm` broadcasting the prepared scalar `msc` (nil: none, see
%% xa-air-opt-lv-map-sc-val) at that width, and the map body. Returns (list vhdr-blk pre-blk body-blk vh-name taken
%% hvars).
% -spec xa_air_opt_lv_map_arm(any(), any(), any(), any(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_map_arm(Fx, Lp, Iv, Spec, W, Lim, Msc, Mdst, Msrcs, PreNm, VbNm, VzNm, VhArgs, Taken) ->
    Vty = [vec, al_at(Spec, 0), W],
    Vh = xa_air_opt_lv_mk_vhdr(Lp, Iv, Fx, Lim, nil, VbNm, nil, Taken),
    Bc = case (al_car(al_at(Spec, 7)) =:= fused) of
        true -> xa_air_opt_lv_fused_bcast(Msc, Vty, xa_air_opt_loop_ms(al_nth(5, Vh)), Fx, nil);
        false -> case (Msc =:= nil orelse Msc =:= []) of
            true -> al_cons(nil, xa_air_opt_loop_ms(al_nth(5, Vh)));
            false -> xa_air_opt_loop_emit(
                xa_air_opt_loop_ms(al_nth(5, Vh)),
                "lv_vs",
                Vty,
                "v.broadcast",
                [['imm-type', Vty], Msc],
                Fx
            )
        end
    end,
    Spw = al_vec([
        al_at(Spec, 0),
        al_at(Spec, 1),
        al_at(Spec, 2),
        W,
        al_at(Spec, 4),
        al_at(Spec, 5),
        al_at(Spec, 6),
        al_at(Spec, 7)
    ]),
    Body = xa_air_opt_lv_map_body(
        VbNm,
        al_nth(1, Vh),
        al_nth(2, Vh),
        al_nth(3, Vh),
        al_nth(4, Vh),
        Mdst,
        Msrcs,
        al_car(Bc),
        nil,
        nil,
        Iv,
        Spw,
        Vty,
        Fx,
        al_at(al_cdr(Bc), 1)
    ),
    [
        case (VzNm =:= nil orelse VzNm =:= []) of
            true -> al_nth(0, Vh);
            false -> xa_air_opt_lv_avx2_hexit(al_nth(0, Vh), VzNm)
        end,
        xa_air_mk_blk(
            -1,
            PreNm,
            nil,
            xa_air_list_to_vec(lists:reverse(al_at(al_cdr(Bc), 0))),
            xa_air_opt_loop_jump(['blk-ref', al_nth(1, Vh), VhArgs]),
            nil
        ),
        al_car(Body),
        al_nth(1, Vh),
        al_cdr(Body),
        al_nth(2, Vh)
    ].

%% Dual-width elementwise map: the dispatch of xa-air-opt-lv-emit-map (bounds, writability and disjointness) also
%% prepares the scalar operand once (xa-air-opt-lv-map-sc-val, its guards joining the dispatch conditions) and the
%% wide limit L - W step for the W = xa-air-opt-lv-map-wide lanes (exact: the 128-bit conditions give L >= W/2 step >=
%% 0), then an `lv-avx2` select (xa-air-opt-lv-avx2-sel) picks the W-lane loop (its broadcast in its own preheader,
%% exit through `v.zeroupper`) or the 128-bit loop; both leave fewer than one vector of iterations to the original
%% scalar loop. Returns (new-fn . (vh2-name vh4-name)) or nil.
xa_air_opt_lv_emit_map_dual(Fn, Fx, Lp, Iv, Spec, Dk, Pr, Mdst, Msrcs, Conds, Ms) ->
    Expr = al_at(Spec, 7),
    Scv = case (al_car(Expr) =:= fused) of
        true ->
            Fm = xa_air_opt_lv_fused_mat(al_nth(2, Expr), Lp, Fx, al_at(Dk, 2), Ms, nil),
            case (Fm =:= nil orelse Fm =:= []) of
                true -> nil;
                false -> [al_car(Fm), Conds, al_cdr(Fm)]
            end;
        false -> xa_air_opt_lv_map_sc_val(al_at(Spec, 0), Expr, Lp, Fx, al_at(Dk, 2), Conds, Ms)
    end,
    Wide = xa_air_opt_lv_map_wide(Spec),
    case (Scv =:= nil orelse Scv =:= []) of
        true -> nil;
        false ->
            L4 = xa_air_opt_loop_emit(
                al_nth(2, Scv),
                "lv_v4",
                "i64",
                "l.sub",
                [al_at(Pr, 2), ['imm-i', al_wrap((Wide * al_at(Iv, 5)))]],
                Fx
            ),
            All = xa_air_opt_loop_all(al_nth(1, Scv), al_cdr(L4), Fx),
            Nm = xa_air_opt_lv_u_dual_names(Lp, Fx, al_at(al_cdr(All), 1)),
            Dps = xa_air_opt_loop_param_vars(al_at(Dk, 1), nil),
            PwfIdx = al_at(Spec, 6),
            VhArgs = case (PwfIdx >= 0) of
                true -> xa_air_opt_lv_set_nth(Dps, PwfIdx, ['imm-i', 1], 0, nil);
                false -> Dps
            end,
            Arm2 = xa_air_opt_lv_map_arm(
                Fx,
                Lp,
                Iv,
                Spec,
                al_at(Spec, 3),
                al_at(Pr, 1),
                al_nth(0, Scv),
                Mdst,
                Msrcs,
                al_at(Nm, 3),
                al_at(Nm, 5),
                nil,
                VhArgs,
                al_at(Nm, 7)
            ),
            Arm4 = xa_air_opt_lv_map_arm(
                Fx,
                Lp,
                Iv,
                Spec,
                Wide,
                al_car(L4),
                al_nth(0, Scv),
                Mdst,
                Msrcs,
                al_at(Nm, 2),
                al_at(Nm, 4),
                al_at(Nm, 6),
                VhArgs,
                al_nth(4, Arm2)
            ),
            Sel = xa_air_opt_lv_avx2_sel(al_at(Nm, 1), al_at(Nm, 2), al_at(Nm, 3), al_nth(4, Arm4), Fx),
            Dblk = xa_air_opt_loop_disp_blk(
                Dk,
                al_cdr(All),
                xa_air_mk_term(
                    "br",
                    [al_car(All), ['blk-ref', al_at(Nm, 1), nil], ['blk-ref', al_at(Lp, 5), Dps]],
                    nil,
                    nil
                )
            ),
            Vz = xa_air_opt_lv_avx2_vz(al_at(Nm, 6), al_at(Lp, 5), al_nth(5, Arm4)),
            [xa_air_opt_lv_avx2_eff(
    xa_air_opt_loop_assemble(
        Fn,
        Fx,
        Lp,
        #{},
        [
            Dblk,
            al_car(Sel),
            al_nth(1, Arm4),
            al_nth(0, Arm4),
            al_nth(2, Arm4),
            Vz,
            al_nth(1, Arm2),
            al_nth(0, Arm2),
            al_nth(2, Arm2)
        ],
        al_at(Dk, 0)
    )
) | [al_nth(3, Arm2), al_nth(3, Arm4)]]
    end.

%% The 2-lane (or single-width) map build of xa-air-opt-lv-emit-map-build: broadcasts any scalar operand, builds
%% `vhdr`, `vbody`, optional `vexit`, and `dblk`.
xa_air_opt_lv_emit_map_w2(Fn, Fx, Lp, Iv, Spec, Dk, Pr, Mdst, Msrcs, Conds, Ms) ->
    Ety = al_at(Spec, 0),
    Lanes = al_at(Spec, 3),
    Vty = [vec, Ety, Lanes],
    Expr = al_at(Spec, 7),
    OvfK = xa_air_opt_lv_map_ovf_kind(Ety, Expr),
    Scp = case (al_car(Expr) =:= fused) of
        true -> xa_air_opt_lv_fused_broadcasts(al_nth(2, Expr), Vty, Lp, Fx, al_at(Dk, 2), Conds, Ms, nil);
        false -> xa_air_opt_lv_map_prep_sc(Ety, Vty, Expr, Lp, Fx, al_at(Dk, 2), Conds, Ms)
    end,
    case (Scp =:= nil orelse Scp =:= []) of
        true -> nil;
        false ->
            Vsc = al_nth(0, Scp),
            Vz = case (not (OvfK =:= nil orelse OvfK =:= [])) of
                true ->
                    xa_air_opt_loop_emit(
                        al_nth(2, Scp),
                        "lv_vz",
                        Vty,
                        "v.broadcast",
                        [['imm-type', Vty], ['imm-i', 0]],
                        Fx
                    );
                false -> al_cons(nil, al_nth(2, Scp))
            end,
            Vb = case (OvfK =:= mul) of
                true ->
                    xa_air_opt_loop_emit(
                        al_cdr(Vz),
                        "lv_vm",
                        Vty,
                        "v.broadcast",
                        [['imm-type', Vty], ['imm-i', 32768]],
                        Fx
                    );
                false -> al_cons(nil, al_cdr(Vz))
            end,
            All = xa_air_opt_loop_all(al_nth(1, Scp), al_cdr(Vb), Fx),
            Tk0 = al_at(al_cdr(All), 1),
            VbNm = xa_air_opt_loop_fresh_blk(al_at(Lp, 5), "_vb", 0, al_at(Fx, 1), Tk0),
            VeNm = case (not (OvfK =:= nil orelse OvfK =:= [])) of
                true -> xa_air_opt_loop_fresh_blk(al_at(Lp, 5), "_ve", 0, al_at(Fx, 1), al_put(Tk0, VbNm, true));
                false -> nil
            end,
            Tk1 = case (not (OvfK =:= nil orelse OvfK =:= [])) of
                true -> al_put(al_put(Tk0, VbNm, true), VeNm, true);
                false -> al_put(Tk0, VbNm, true)
            end,
            VoNm = case (not (OvfK =:= nil orelse OvfK =:= [])) of
                true -> xa_air_opt_licm_fresh("lv_vo", "_", 0, al_at(Fx, 2), Tk1);
                false -> nil
            end,
            Eps = case (not (OvfK =:= nil orelse OvfK =:= [])) of
                true -> [[VoNm, Vty]];
                false -> nil
            end,
            Tk2 = case (not (OvfK =:= nil orelse OvfK =:= [])) of
                true -> al_put(Tk1, VoNm, true);
                false -> Tk1
            end,
            Vh = xa_air_opt_lv_mk_vhdr(Lp, Iv, Fx, al_at(Pr, 1), Eps, VbNm, VeNm, Tk2),
            VbodyR = xa_air_opt_lv_map_body(
                VbNm,
                al_nth(1, Vh),
                al_nth(2, Vh),
                al_nth(3, Vh),
                al_nth(4, Vh),
                Mdst,
                Msrcs,
                Vsc,
                al_car(Vb),
                OvfK,
                Iv,
                Spec,
                Vty,
                Fx,
                al_nth(5, Vh)
            ),
            Dps = xa_air_opt_loop_param_vars(al_at(Dk, 1), nil),
            PwfIdx = al_at(Spec, 6),
            VhArgs0 = case (PwfIdx >= 0) of
                true -> xa_air_opt_lv_set_nth(Dps, PwfIdx, ['imm-i', 1], 0, nil);
                false -> Dps
            end,
            VhArgs = case (not (OvfK =:= nil orelse OvfK =:= [])) of
                true -> (VhArgs0 ++ [al_car(Vz)]);
                false -> VhArgs0
            end,
            Dterm = xa_air_mk_term(
                "br",
                [al_car(All), ['blk-ref', al_nth(1, Vh), VhArgs], ['blk-ref', al_at(Lp, 5), Dps]],
                nil,
                nil
            ),
            Dblk = xa_air_opt_loop_disp_blk(Dk, al_cdr(All), Dterm),
            NewBlks = case (not (OvfK =:= nil orelse OvfK =:= [])) of
                true ->
                    [
                        Dblk,
                        al_nth(0, Vh),
                        al_car(VbodyR),
                        xa_air_opt_lv_map_ovf_exit(VeNm, Lp, Dps, OvfK, Fx, al_cdr(VbodyR))
                    ];
                false -> [Dblk, al_nth(0, Vh), al_car(VbodyR)]
            end,
            al_cons(xa_air_opt_loop_assemble(Fn, Fx, Lp, #{}, NewBlks, al_at(Dk, 0)), al_nth(1, Vh))
    end.

%% Materialize each invariant fused operand once, leaving a nil slot for each vector load.
xa_air_opt_lv_fused_broadcasts(Ls, Vty, Lp, Fx, Am, Conds, Ms, Acc) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> [lists:reverse(Acc), Conds, Ms];
        false -> case (al_car(al_car(Ls)) =:= vec) of
            true -> xa_air_opt_lv_fused_broadcasts(al_cdr(Ls), Vty, Lp, Fx, Am, Conds, Ms, al_cons(nil, Acc));
            false -> R = xa_air_opt_loop_mat(al_nth(1, al_car(Ls)), Lp, Fx, Am, Ms, 0),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false ->
                    B = xa_air_opt_loop_emit(al_cdr(R), "lv_vs", Vty, "v.broadcast", [['imm-type', Vty], al_car(R)], Fx),
                    xa_air_opt_lv_fused_broadcasts(
                        al_cdr(Ls),
                        Vty,
                        Lp,
                        Fx,
                        Am,
                        Conds,
                        al_cdr(B),
                        al_cons(al_car(B), Acc)
                    )
            end
        end
    end.

%% Multiply peeled lanes by +1 before fusion to preserve the scalar conversions' NaN quieting order.
% local
xa_air_opt_lv_fused_quiet(R, Vty, Fx) ->
    One = xa_air_opt_loop_emit(
        al_cdr(R),
        "lv_f1",
        Vty,
        "v.broadcast",
        [['imm-type', Vty], ['imm-f', "1.0"]],
        Fx
    ),
    xa_air_opt_loop_emit(al_cdr(One), "lv_fq", Vty, "v.mul", [al_car(R), al_car(One)], Fx).

%% Assemble ordered FMA operands from vector loads and preheader broadcasts.
xa_air_opt_lv_fused_loads(Srcs, Scs, Leaves, Off, Vty, Ms, Fx, Acc) ->
    case (Scs =:= nil orelse Scs =:= []) of
        true -> al_cons(lists:reverse(Acc), Ms);
        false -> case al_truthy(al_car(Scs)) of
            true -> xa_air_opt_lv_fused_loads(
                Srcs,
                al_cdr(Scs),
                al_cdr(Leaves),
                Off,
                Vty,
                Ms,
                Fx,
                al_cons(al_car(Scs), Acc)
            );
            false -> R = xa_air_opt_loop_emit(Ms, "lv_fl", Vty, "v.load", [['imm-type', Vty], al_car(Srcs), Off], Fx),
            Q = case al_truthy(al_nth(2, al_car(Leaves))) of
                true -> xa_air_opt_lv_fused_quiet(R, Vty, Fx);
                false -> R
            end,
            xa_air_opt_lv_fused_loads(
                al_cdr(Srcs),
                al_cdr(Scs),
                al_cdr(Leaves),
                Off,
                Vty,
                al_cdr(Q),
                Fx,
                al_cons(al_car(Q), Acc)
            )
        end
    end.

%% Lower a fused negative product per lane: no portable vector FMSUB, and negating a multiplicand changes NaN bits.
% -spec xa_air_opt_lv_fmsub_stores(any(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_opt_lv_fmsub_stores(Args, Dst, Off, Vty, K, Ms, Fx) ->
    case (K =:= al_nth(2, Vty)) of
        true -> Ms;
        false ->
            Ety = al_nth(1, Vty),
            Ty = ['imm-type', Ety],
            Ix = ['imm-i', K],
            A = xa_air_opt_loop_emit(Ms, "lv_fa", Ety, "v.extract", [Ty, al_nth(0, Args), Ix], Fx),
            B = xa_air_opt_loop_emit(al_cdr(A), "lv_fb", Ety, "v.extract", [Ty, al_nth(1, Args), Ix], Fx),
            C = xa_air_opt_loop_emit(al_cdr(B), "lv_fc", Ety, "v.extract", [Ty, al_nth(2, Args), Ix], Fx),
            R = xa_air_opt_loop_emit(al_cdr(C), "lv_fs", Ety, "l.fmsub", [al_car(A), al_car(B), al_car(C)], Fx),
            Delta = al_wrap((K * case (Ety =:= "f64") of
    true -> 8;
    false -> 4
end)),
            St = xa_air_mk_inst(
                nil,
                "l.storex",
                [Ty, Dst, Off, ['imm-i', 1], ['imm-i', Delta], al_car(R)],
                nil,
                nil,
                nil
            ),
            M = al_cdr(R),
            xa_air_opt_lv_fmsub_stores(
                Args,
                Dst,
                Off,
                Vty,
                al_wrap((K + 1)),
                al_vec([al_cons(St, al_at(M, 0)), al_at(M, 1), al_at(M, 2)]),
                Fx
            )
    end.

%% Emit a fused map body after alias and bounds proofs, without changing the scalar epilogue.
xa_air_opt_lv_fused_map_store(Expr, Msrcs, Vsc, Mdst, Off, Vty, Fx) ->
    R = xa_air_opt_lv_fused_loads(Msrcs, Vsc, al_nth(2, Expr), al_car(Off), Vty, al_cdr(Off), Fx, nil),
    case (al_nth(1, Expr) =:= "l.fmsub") of
        true -> xa_air_opt_lv_fmsub_stores(al_car(R), Mdst, al_car(Off), Vty, 0, al_cdr(R), Fx);
        false ->
            V = xa_air_opt_loop_emit(al_cdr(R), "lv_fm", Vty, "v.fma", al_car(R), Fx),
            St = xa_air_mk_inst(nil, "v.store", [['imm-type', Vty], Mdst, al_car(Off), al_car(V)], nil, nil, nil),
            M = al_cdr(V),
            al_vec([al_cons(St, al_at(M, 0)), al_at(M, 1), al_at(M, 2)])
    end.

%% Updates `v_ovf` in `i32-vec` add/sub/mul map bodies: returns `(vo2 . state)`.
xa_air_opt_lv_map_ovf_step(OvfK, Vo, O0, O1, Res, V32k, Vty, Ms, Fx) ->
    case (OvfK =:= add) of
        true -> X0 = xa_air_opt_loop_emit(Ms, "lv_x0", Vty, "v.xor", [O0, Res], Fx),
        X1 = xa_air_opt_loop_emit(al_cdr(X0), "lv_x1", Vty, "v.xor", [O1, Res], Fx),
        An = xa_air_opt_loop_emit(al_cdr(X1), "lv_oa", Vty, "v.and", [al_car(X0), al_car(X1)], Fx),
        xa_air_opt_loop_emit(al_cdr(An), "lv_vo", Vty, "v.or", [Vo, al_car(An)], Fx);
        false -> case (OvfK =:= sub) of
            true -> X0_1 = xa_air_opt_loop_emit(Ms, "lv_x0", Vty, "v.xor", [O0, O1], Fx),
            X1_1 = xa_air_opt_loop_emit(al_cdr(X0_1), "lv_x1", Vty, "v.xor", [O0, Res], Fx),
            An_1 = xa_air_opt_loop_emit(al_cdr(X1_1), "lv_oa", Vty, "v.and", [al_car(X0_1), al_car(X1_1)], Fx),
            xa_air_opt_loop_emit(al_cdr(An_1), "lv_vo", Vty, "v.or", [Vo, al_car(An_1)], Fx);
            false -> B0 = xa_air_opt_loop_emit(Ms, "lv_b0", Vty, "v.add", [O0, V32k], Fx),
            B1 = xa_air_opt_loop_emit(al_cdr(B0), "lv_b1", Vty, "v.add", [O1, V32k], Fx),
            Or0 = xa_air_opt_loop_emit(al_cdr(B1), "lv_or", Vty, "v.or", [al_car(B0), al_car(B1)], Fx),
            xa_air_opt_loop_emit(al_cdr(Or0), "lv_vo", Vty, "v.or", [Vo, al_car(Or0)], Fx)
        end
    end.

%% Builds the 128-bit SIMD elementwise map body block: returns `(blk . taken)`.
xa_air_opt_lv_map_body(VbNm, VhNm, Hvars, Evars, Xv, Mdst, Msrcs, Vsc, V32k, OvfK, Iv, Spec, Vty, Fx, Taken) ->
    Ms0 = xa_air_opt_loop_ms(Taken),
    Sc = al_at(Spec, 2),
    Lanes = al_at(Spec, 3),
    Off = xa_air_opt_lv_byte_off(Xv, Iv, Sc, 11, Ms0, Fx),
    Expr = al_at(Spec, 7),
    Comp = case (al_car(Expr) =:= fused) of
        true -> nil;
        false -> case (al_car(Expr) =:= axpy) of
            true -> La = xa_air_opt_loop_emit(
                al_cdr(Off),
                "lv_la",
                Vty,
                "v.load",
                [['imm-type', Vty], al_nth(0, Msrcs), al_car(Off)],
                Fx
            ),
            Lb = xa_air_opt_loop_emit(
                al_cdr(La),
                "lv_lb",
                Vty,
                "v.load",
                [['imm-type', Vty], al_nth(1, Msrcs), al_car(Off)],
                Fx
            ),
            Margs = case al_truthy(al_nth(4, Expr)) of
                true -> [Vsc, al_car(La)];
                false -> [al_car(La), Vsc]
            end,
            Mp = xa_air_opt_loop_emit(al_cdr(Lb), "lv_mp", Vty, "v.mul", Margs, Fx),
            Aargs = case al_truthy(al_nth(5, Expr)) of
                true -> [al_car(Lb), al_car(Mp)];
                false -> [al_car(Mp), al_car(Lb)]
            end,
            Ad = xa_air_opt_loop_emit(al_cdr(Mp), "lv_ad", Vty, "v.add", Aargs, Fx),
            [al_car(Ad), al_car(La), al_car(Lb), al_cdr(Ad)];
            false -> L0 = al_nth(2, Expr),
            L1 = al_nth(3, Expr),
            O0 = case (al_car(L0) =:= vec) of
                true ->
                    xa_air_opt_loop_emit(
                        al_cdr(Off),
                        "lv_la",
                        Vty,
                        "v.load",
                        [['imm-type', Vty], al_nth(0, Msrcs), al_car(Off)],
                        Fx
                    );
                false -> al_cons(Vsc, al_cdr(Off))
            end,
            S1 = case (al_car(L0) =:= vec) of
                true -> al_nth(1, Msrcs);
                false -> al_nth(0, Msrcs)
            end,
            O1 = case (al_car(L1) =:= vec) of
                true -> xa_air_opt_loop_emit(al_cdr(O0), "lv_lb", Vty, "v.load", [['imm-type', Vty], S1, al_car(Off)], Fx);
                false -> al_cons(Vsc, al_cdr(O0))
            end,
            Vr = xa_air_opt_loop_emit(al_cdr(O1), "lv_vr", Vty, al_nth(1, Expr), [al_car(O0), al_car(O1)], Fx),
            [al_car(Vr), al_car(O0), al_car(O1), al_cdr(Vr)]
        end
    end,
    Ms1 = case (Comp =:= nil orelse Comp =:= []) of
        true -> xa_air_opt_lv_fused_map_store(Expr, Msrcs, Vsc, Mdst, Off, Vty, Fx);
        false ->
            StIns = xa_air_mk_inst(
                nil,
                "v.store",
                [['imm-type', Vty], Mdst, al_car(Off), al_nth(0, Comp)],
                nil,
                nil,
                nil
            ),
            al_vec([
                al_cons(StIns, al_at(al_nth(3, Comp), 0)),
                al_at(al_nth(3, Comp), 1),
                al_at(al_nth(3, Comp), 2)
            ])
    end,
    Vo2 = case (not (OvfK =:= nil orelse OvfK =:= [])) of
        true ->
            xa_air_opt_lv_map_ovf_step(
                OvfK,
                al_nth(0, Evars),
                al_nth(1, Comp),
                al_nth(2, Comp),
                al_nth(0, Comp),
                V32k,
                Vty,
                Ms1,
                Fx
            );
        false -> al_cons(nil, Ms1)
    end,
    In = xa_air_opt_lv_step_iv(Xv, Iv, Lanes, al_cdr(Vo2), Fx),
    Args1 = xa_air_opt_lv_set_nth(Hvars, al_at(Iv, 0), al_car(In), 0, nil),
    Args2 = case (not (OvfK =:= nil orelse OvfK =:= [])) of
        true -> (Args1 ++ [al_car(Vo2)]);
        false -> Args1
    end,
    Blk = xa_air_mk_blk(
        -1,
        VbNm,
        nil,
        xa_air_list_to_vec(lists:reverse(al_at(al_cdr(In), 0))),
        xa_air_opt_loop_jump(['blk-ref', VhNm, Args2]),
        nil
    ),
    al_cons(Blk, al_at(al_cdr(In), 1)).

%% Matches an `i32-vec` sum (1 load) or dot-product (2 loads) reduction loop: returns `#(kind srcA srcB aidx aval)` or nil.
xa_air_opt_lv_match_i32_sumdot(Lp, Iv, Fx) ->
    Blocks = al_at(Fx, 0),
    Bids = al_at(Lp, 2),
    Tbid = maps:get(al_nth(1, al_at(Iv, 6)), al_at(Fx, 1), nil),
    Tblk = case is_number(Tbid) of
        true -> al_at(Blocks, Tbid);
        false -> nil
    end,
    Mc = case (Tblk =:= nil orelse Tblk =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_mem_counts(xa_air_blk_insts(Tblk), 0, al_len(xa_air_blk_insts(Tblk)), 0, 0)
    end,
    case (not ((xa_list_len(Bids) =:= 2) andalso
        is_number(Tbid) andalso
        (Tbid =:= al_at(Lp, 3)) andalso
        al_truthy(xa_air_opt_lv_pure_blk_p(Tblk)) andalso
        ((Mc =:= al_cons(1, 0)) orelse (Mc =:= al_cons(2, 0))))) of
        true -> nil;
        false ->
            xa_air_opt_lv_find_i32_sd_param(
                xa_air_blk_params(al_at(Blocks, al_at(Lp, 0))),
                0,
                al_car(Mc),
                Lp,
                Iv,
                Fx
            )
    end.

%% Finds the unique non-IV varying header parameter that accumulates an `i32-vec` sum or dot-product.
% -spec xa_air_opt_lv_find_i32_sd_param(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_lv_find_i32_sd_param(Hps, K, Nl, Lp, Iv, Fx) ->
    case (Hps =:= nil orelse Hps =:= []) of
        true -> nil;
        false ->
            P = al_car(Hps),
            Pn = al_nth(0, P),
            Pty = al_nth(1, P),
            La = al_nth(K, al_at(Lp, 6)),
            case ((K =:= al_at(Iv, 0)) orelse (La =:= [var, Pn])) of
                true -> xa_air_opt_lv_find_i32_sd_param(al_cdr(Hps), al_wrap((K + 1)), Nl, Lp, Iv, Fx);
                false ->
                    Aval = (Pty =:= "val"),
                    W = case (al_truthy(Aval) andalso (xa_air_opt_loop_def_op(La, Fx) =:= "l.fix.word")) of
                        true -> al_car(xa_air_opt_loop_def_args(La, Fx));
                        false -> case (Pty =:= "i64") of
                            true -> La;
                            false -> nil
                        end
                    end,
                    Wa = case ((not (W =:= nil orelse W =:= [])) andalso (xa_air_opt_loop_def_op(W, Fx) =:= "l.add")) of
                        true -> xa_air_opt_loop_def_args(W, Fx);
                        false -> nil
                    end,
                    Hps0 = xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))),
                    case (not ((not (Wa =:= nil orelse Wa =:= [])) andalso
                        (xa_list_len(Wa) =:= 2) andalso
                        ((not al_truthy(Aval)) orelse al_truthy(xa_air_opt_loop_fix_param_p(Pn, Lp, Fx))) andalso
                        al_truthy(xa_air_opt_lv_other_inv_p(Hps0, 0, al_at(Iv, 0), [K], Lp, Fx)))) of
                        true -> nil;
                        false ->
                            O0 = xa_air_opt_loop_x_p(al_nth(0, Wa), Pn, Aval, Fx),
                            O1 = xa_air_opt_loop_x_p(al_nth(1, Wa), Pn, Aval, Fx),
                            Eop = case al_truthy(O0) of
                                true -> al_nth(1, Wa);
                                false -> case al_truthy(O1) of
                                    true -> al_nth(0, Wa);
                                    false -> nil
                                end
                            end,
                            case (Eop =:= nil orelse Eop =:= []) of
                                true -> nil;
                                false -> case (Nl =:= 1) of
                                    true -> S = xa_air_opt_lv_i32_load(Eop, Aval, Lp, Iv, Fx),
                                    case (S =:= nil orelse S =:= []) of
                                        true -> nil;
                                        false -> al_vec([sum, S, nil, K, Aval])
                                    end;
                                    false -> case (xa_air_opt_loop_def_op(Eop, Fx) =:= "l.mul") of
                                        true -> Ma = xa_air_opt_loop_def_args(Eop, Fx),
                                        S0 = xa_air_opt_lv_i32_load(al_nth(0, Ma), nil, Lp, Iv, Fx),
                                        S1 = xa_air_opt_lv_i32_load(al_nth(1, Ma), Aval, Lp, Iv, Fx),
                                        T0 = case (al_truthy(Aval) andalso ((S0 =:= nil orelse S0 =:= []) orelse (S1 =:= nil orelse S1 =:= []))) of
                                            true -> xa_air_opt_lv_i32_load(al_nth(0, Ma), true, Lp, Iv, Fx);
                                            false -> nil
                                        end,
                                        T1 = case (not (T0 =:= nil orelse T0 =:= [])) of
                                            true -> xa_air_opt_lv_i32_load(al_nth(1, Ma), nil, Lp, Iv, Fx);
                                            false -> nil
                                        end,
                                        case ((not (S0 =:= nil orelse S0 =:= [])) andalso (not (S1 =:= nil orelse S1 =:= []))) of
                                            true -> al_vec([dot, S0, S1, K, Aval]);
                                            false -> case ((not (T0 =:= nil orelse T0 =:= [])) andalso (not (T1 =:= nil orelse T1 =:= []))) of
                                                true -> al_vec([dot, T0, T1, K, Aval]);
                                                false -> xa_air_opt_lv_match_u8_mul(Ma, K, Aval, Lp, Iv, Fx)
                                            end
                                        end;
                                        false -> nil
                                    end
                                end
                            end
                    end
            end
    end.

%% Emits the 4-wide `v4i32` sum or dot-product loop with exact signed-32 overflow fallback to scalar `H(dps)`.
xa_air_opt_lv_emit_i32_sumdot(Fn, Fx, Lp, Iv, Spec) ->
    Dk = xa_air_opt_loop_disp(Lp, Fx, #{}),
    Am = al_at(Dk, 2),
    DotP = (al_at(Spec, 0) =:= dot),
    Pr = xa_air_opt_lv_pre_range(Lp, Iv, Fx, Dk, 4),
    Msa = case (Pr =:= nil orelse Pr =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_mat(al_at(Spec, 1), Lp, Fx, Am, al_at(Pr, 4), 0)
    end,
    Msb = case (Msa =:= nil orelse Msa =:= []) of
        true -> nil;
        false -> case al_truthy(DotP) of
            true -> xa_air_opt_loop_mat(al_at(Spec, 2), Lp, Fx, Am, al_cdr(Msa), 0);
            false -> al_cons(nil, al_cdr(Msa))
        end
    end,
    case (Msb =:= nil orelse Msb =:= []) of
        true -> nil;
        false ->
            Vty = [vec, "i32", 4],
            Cla = xa_air_opt_lv_chk_len(al_car(Msa), 3, al_at(Pr, 3), al_cdr(Msb), Fx),
            Clb = case al_truthy(DotP) of
                true -> xa_air_opt_lv_chk_len(al_car(Msb), 3, al_at(Pr, 3), al_cdr(Cla), Fx);
                false ->
                    B0 = xa_air_opt_loop_b0(Iv, Dk, al_cdr(Cla), Fx),
                    Tc = xa_air_opt_loop_emit(al_cdr(B0), "lv_tc", "i64", "l.sub", [al_at(Pr, 2), al_car(B0)], Fx),
                    xa_air_opt_loop_emit(
                        al_cdr(Tc),
                        "lv_cm",
                        "b1",
                        "l.le",
                        [
                            al_car(Tc),
                            [
                                'imm-i',
                                case al_truthy(al_at(Iv, 2)) of
                                    true -> 2097152;
                                    false -> 262144
                                end
                            ]
                        ],
                        Fx
                    )
            end,
            Vz = xa_air_opt_loop_emit(
                al_cdr(Clb),
                "lv_vz",
                Vty,
                "v.broadcast",
                [['imm-type', Vty], ['imm-i', 0]],
                Fx
            ),
            Vb = xa_air_opt_loop_emit(
                al_cdr(Vz),
                "lv_vb",
                Vty,
                "v.broadcast",
                [['imm-type', Vty], ['imm-i', 32768]],
                Fx
            ),
            Vg = case al_truthy(DotP) of
                true ->
                    xa_air_opt_loop_emit(
                        al_cdr(Vb),
                        "lv_vg",
                        Vty,
                        "v.broadcast",
                        [['imm-type', Vty], ['imm-i', 1073741824]],
                        Fx
                    );
                false -> al_cons(nil, al_cdr(Vb))
            end,
            Cs = [al_car(Clb) | al_cons(al_car(Cla), al_at(Pr, 0))],
            All = xa_air_opt_loop_all(Cs, al_cdr(Vg), Fx),
            Tk0 = al_at(al_cdr(All), 1),
            VbNm = xa_air_opt_loop_fresh_blk(al_at(Lp, 5), "_vb", 0, al_at(Fx, 1), Tk0),
            VeNm = xa_air_opt_loop_fresh_blk(al_at(Lp, 5), "_ve", 0, al_at(Fx, 1), al_put(Tk0, VbNm, true)),
            Tk1 = al_put(al_put(Tk0, VbNm, true), VeNm, true),
            VaN = xa_air_opt_licm_fresh("lv_va", "_", 0, al_at(Fx, 2), Tk1),
            VoN = xa_air_opt_licm_fresh("lv_vo", "_", 0, al_at(Fx, 2), al_put(Tk1, VaN, true)),
            VrN = case al_truthy(DotP) of
                true -> xa_air_opt_licm_fresh("lv_vr", "_", 0, al_at(Fx, 2), al_put(al_put(Tk1, VaN, true), VoN, true));
                false -> nil
            end,
            Eps = case al_truthy(DotP) of
                true -> [[VaN, Vty], [VoN, Vty], [VrN, Vty]];
                false -> [[VaN, Vty], [VoN, Vty]]
            end,
            Tk2 = case al_truthy(DotP) of
                true -> al_put(al_put(al_put(Tk1, VaN, true), VoN, true), VrN, true);
                false -> al_put(al_put(Tk1, VaN, true), VoN, true)
            end,
            Vh = xa_air_opt_lv_mk_vhdr(Lp, Iv, Fx, al_at(Pr, 1), Eps, VbNm, VeNm, Tk2),
            Vbody = xa_air_opt_lv_i32_sd_body(
                VbNm,
                al_nth(1, Vh),
                al_nth(2, Vh),
                al_nth(3, Vh),
                al_nth(4, Vh),
                al_car(Msa),
                al_car(Msb),
                al_cons(al_car(Vb), al_car(Vg)),
                Iv,
                DotP,
                Fx,
                al_nth(5, Vh)
            ),
            Dps = xa_air_opt_loop_param_vars(al_at(Dk, 1), nil),
            Vexit = xa_air_opt_lv_i32_sd_exit(VeNm, Lp, Dps, Spec, Fx, al_cdr(Vbody)),
            InitE = case al_truthy(DotP) of
                true -> [al_car(Vz), al_car(Vz), al_car(Vz)];
                false -> [al_car(Vz), al_car(Vz)]
            end,
            Dterm = xa_air_mk_term(
                "br",
                [al_car(All), ['blk-ref', al_nth(1, Vh), (Dps ++ InitE)], ['blk-ref', al_at(Lp, 5), Dps]],
                nil,
                nil
            ),
            Dblk = xa_air_opt_loop_disp_blk(Dk, al_cdr(All), Dterm),
            al_cons(xa_air_opt_loop_assemble(Fn, Fx, Lp, #{}, [Dblk, al_nth(0, Vh), al_car(Vbody), Vexit], al_at(Dk, 0)), al_nth(1, Vh))
    end.

%% Builds the 4-wide `v4i32` sum/dot body block with overflow and range tracking.
xa_air_opt_lv_i32_sd_body(VbNm, VhNm, Hvars, Evars, Xv, Msa, Msb, Vk, Iv, DotP, Fx, Taken) ->
    Vty = [vec, "i32", 4],
    V32k = al_car(Vk),
    Ms0 = xa_air_opt_loop_ms(Taken),
    Off = xa_air_opt_lv_byte_off(Xv, Iv, 4, 11, Ms0, Fx),
    La = xa_air_opt_loop_emit(al_cdr(Off), "lv_la", Vty, "v.load", [['imm-type', Vty], Msa, al_car(Off)], Fx),
    Step = case al_truthy(DotP) of
        true ->
            Lb = xa_air_opt_loop_emit(al_cdr(La), "lv_lb", Vty, "v.load", [['imm-type', Vty], Msb, al_car(Off)], Fx),
            Pr = xa_air_opt_loop_emit(al_cdr(Lb), "lv_pr", Vty, "v.mul", [al_car(La), al_car(Lb)], Fx),
            Rn = xa_air_opt_lv_map_ovf_step(
                mul,
                al_nth(2, Evars),
                al_car(La),
                al_car(Lb),
                al_car(Pr),
                V32k,
                Vty,
                al_cdr(Pr),
                Fx
            ),
            Va2 = xa_air_opt_loop_emit(al_cdr(Rn), "lv_va", Vty, "v.add", [al_nth(0, Evars), al_car(Pr)], Fx),
            Ag = xa_air_opt_loop_emit(al_cdr(Va2), "lv_ag", Vty, "v.add", [al_nth(0, Evars), al_cdr(Vk)], Fx),
            Vo2 = xa_air_opt_loop_emit(al_cdr(Ag), "lv_vo", Vty, "v.or", [al_nth(1, Evars), al_car(Ag)], Fx),
            [[al_car(Va2), al_car(Vo2), al_car(Rn)], al_cdr(Vo2)];
        false ->
            Va2_1 = xa_air_opt_loop_emit(al_cdr(La), "lv_va", Vty, "v.add", [al_nth(0, Evars), al_car(La)], Fx),
            B0 = xa_air_opt_loop_emit(al_cdr(Va2_1), "lv_b0", Vty, "v.add", [al_car(La), V32k], Fx),
            Vo2_1 = xa_air_opt_loop_emit(al_cdr(B0), "lv_vo", Vty, "v.or", [al_nth(1, Evars), al_car(B0)], Fx),
            [[al_car(Va2_1), al_car(Vo2_1)], al_cdr(Vo2_1)]
    end,
    In = xa_air_opt_lv_step_iv(Xv, Iv, 4, al_nth(1, Step), Fx),
    Args1 = xa_air_opt_lv_set_nth(Hvars, al_at(Iv, 0), al_car(In), 0, nil),
    Blk = xa_air_mk_blk(
        -1,
        VbNm,
        nil,
        xa_air_list_to_vec(lists:reverse(al_at(al_cdr(In), 0))),
        xa_air_opt_loop_jump(['blk-ref', VhNm, (Args1 ++ al_nth(0, Step))]),
        nil
    ),
    al_cons(Blk, al_at(al_cdr(In), 1)).

%% Adds an untagged `i64` horizontal sum `sm` into raw or tagged-fixnum accumulator `av`.
xa_air_opt_lv_add_acc(Sm, Av, Aval, Ms, Fx) ->
    case al_truthy(Aval) of
        true ->
            R8 = xa_air_opt_loop_emit(Ms, "lv_r8", "i64", "l.shl", [Sm, ['imm-i', 3]], Fx),
            Ab = xa_air_opt_loop_emit(al_cdr(R8), "lv_ab", "i64", "l.val.bits", [Av], Fx),
            Ac = xa_air_opt_loop_emit(al_cdr(Ab), "lv_ac", "i64", "l.add", [al_car(Ab), al_car(R8)], Fx),
            xa_air_opt_loop_emit(al_cdr(Ac), "lv_af", "val", "l.fix.word", [al_car(Ac)], Fx);
        false -> xa_air_opt_loop_emit(Ms, "lv_ac", "i64", "l.add", [Av, Sm], Fx)
    end.

%% Builds the `v4i32` sum/dot horizontal reduction + overflow/range check exit block.
xa_air_opt_lv_i32_sd_exit(VeNm, Lp, Dps, Spec, Fx, Taken) ->
    Vty = [vec, "i32", 4],
    DotP = (al_at(Spec, 0) =:= dot),
    Hps = xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))),
    R = xa_air_opt_loop_name_vals(Hps, Fx, #{}, Taken),
    Eps0 = xa_air_opt_loop_ren_params(Hps, al_car(R), nil),
    Hvs = xa_air_opt_loop_param_vars(Eps0, nil),
    VaN = xa_air_opt_licm_fresh("lv_ea", "_", 0, al_at(Fx, 2), al_cdr(R)),
    VoN = xa_air_opt_licm_fresh("lv_eo", "_", 0, al_at(Fx, 2), al_put(al_cdr(R), VaN, true)),
    VrN = case al_truthy(DotP) of
        true ->
            xa_air_opt_licm_fresh(
                "lv_er",
                "_",
                0,
                al_at(Fx, 2),
                al_put(al_put(al_cdr(R), VaN, true), VoN, true)
            );
        false -> nil
    end,
    Epx = case al_truthy(DotP) of
        true -> [[VaN, Vty], [VoN, Vty], [VrN, Vty]];
        false -> [[VaN, Vty], [VoN, Vty]]
    end,
    Tk1 = case al_truthy(DotP) of
        true -> al_put(al_put(al_put(al_cdr(R), VaN, true), VoN, true), VrN, true);
        false -> al_put(al_put(al_cdr(R), VaN, true), VoN, true)
    end,
    Ms0 = xa_air_opt_loop_ms(Tk1),
    Sm = xa_air_opt_lv_red4_i32([var, VaN], "l.add", Ms0, Fx),
    Aidx = al_at(Spec, 3),
    Av = al_nth(Aidx, Hvs),
    Comb = xa_air_opt_lv_add_acc(al_car(Sm), Av, al_at(Spec, 4), al_cdr(Sm), Fx),
    RemArgs = xa_air_opt_lv_set_nth(Hvs, Aidx, al_car(Comb), 0, nil),
    Oo = xa_air_opt_lv_red4_i32([var, VoN], "l.or", al_cdr(Comb), Fx),
    Om = xa_air_opt_loop_emit(
        al_cdr(Oo),
        "lv_om",
        "i64",
        "l.and",
        [
            al_car(Oo),
            [
                'imm-i',
                case al_truthy(DotP) of
                    true -> -2147483648;
                    false -> -65536
                end
            ]
        ],
        Fx
    ),
    Chk = case al_truthy(DotP) of
        true ->
            Ro = xa_air_opt_lv_red4_i32([var, VrN], "l.or", al_cdr(Om), Fx),
            Rm = xa_air_opt_loop_emit(al_cdr(Ro), "lv_rm", "i64", "l.and", [al_car(Ro), ['imm-i', -65536]], Fx),
            xa_air_opt_loop_emit(al_cdr(Rm), "lv_ob", "i64", "l.or", [al_car(Om), al_car(Rm)], Fx);
        false -> Om
    end,
    Ok = xa_air_opt_loop_emit(al_cdr(Chk), "lv_ok", "b1", "l.eq", [al_car(Chk), ['imm-i', 0]], Fx),
    xa_air_mk_blk(
        -1,
        VeNm,
        (Eps0 ++ Epx),
        xa_air_list_to_vec(lists:reverse(al_at(al_cdr(Ok), 0))),
        xa_air_mk_term(
            "br",
            [al_car(Ok), ['blk-ref', al_at(Lp, 5), RemArgs], ['blk-ref', al_at(Lp, 5), Dps]],
            nil,
            nil
        ),
        nil
    ).

%% Classifies `(br (cmp c0 c1) (J t-arg) (J f-arg))` as `("v.min" . acc-first-p)` or `("v.max" . acc-first-p)`, or nil.
xa_air_opt_lv_mm_dir(Cop, C0, C1, XCmp, ACmp, TIsX) ->
    LtP = ((Cop =:= "l.lt") orelse (Cop =:= "l.le") orelse (Cop =:= "olt")),
    GtP = ((Cop =:= "l.gt") orelse (Cop =:= "l.ge") orelse (Cop =:= "ogt")),
    case (al_truthy(TIsX) andalso (C0 =:= XCmp) andalso (C1 =:= ACmp)) of
        true -> case al_truthy(LtP) of
            true -> ["v.min"];
            false -> case al_truthy(GtP) of
                true -> ["v.max"];
                false -> nil
            end
        end;
        false -> case (al_truthy(TIsX) andalso (C0 =:= ACmp) andalso (C1 =:= XCmp)) of
            true -> case al_truthy(GtP) of
                true -> ["v.min"];
                false -> case al_truthy(LtP) of
                    true -> ["v.max"];
                    false -> nil
                end
            end;
            false -> case ((not al_truthy(TIsX)) andalso (C0 =:= ACmp) andalso (C1 =:= XCmp)) of
                true -> case al_truthy(LtP) of
                    true -> al_cons("v.min", true);
                    false -> case al_truthy(GtP) of
                        true -> al_cons("v.max", true);
                        false -> nil
                    end
                end;
                false -> case ((not al_truthy(TIsX)) andalso (C0 =:= XCmp) andalso (C1 =:= ACmp)) of
                    true -> case al_truthy(GtP) of
                        true -> al_cons("v.min", true);
                        false -> case al_truthy(LtP) of
                            true -> al_cons("v.max", true);
                            false -> nil
                        end
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Extracts integer compare `(cop c0 c1 x-val t-is-x acc-idx aval pn)` from a `br` diamond or if-converted `l.select` latch.
xa_air_opt_lv_int_mm_br(Cblk, Lp, Iv, Fx) ->
    Blocks = al_at(Fx, 0),
    Blkidx = al_at(Fx, 1),
    Cterm = xa_air_blk_term(Cblk),
    Cargs = case (Cterm =:= nil orelse Cterm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Cterm)
    end,
    Lbid = al_at(Lp, 3),
    Lblk = al_at(Blocks, Lbid),
    Lps = xa_air_blk_params(Lblk),
    case ((not (Cterm =:= nil orelse Cterm =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Cterm)) =:= "jump")) of
        true -> xa_air_opt_lv_int_mm_sel(Cblk, Lp, Iv, Fx);
        false -> case (not ((not (Cterm =:= nil orelse Cterm =:= [])) andalso
            (xa_air_opt_licm_opstr(xa_air_term_op(Cterm)) =:= "br") andalso
            (xa_list_len(Cargs) =:= 3) andalso
            (xa_list_len(Lps) =:= 1) andalso
            (al_len(xa_air_blk_insts(Lblk)) =:= 0) andalso
            (al_nth(1, al_nth(1, Cargs)) =:= xa_air_blk_name(Lblk)) andalso
            (al_nth(1, al_nth(2, Cargs)) =:= xa_air_blk_name(Lblk)) andalso
            (xa_list_len(al_nth(2, al_nth(1, Cargs))) =:= 1) andalso
            (xa_list_len(al_nth(2, al_nth(2, Cargs))) =:= 1))) of
            true -> nil;
            false -> Cop = xa_air_opt_loop_def_op(al_nth(0, Cargs), Fx),
            Ca = xa_air_opt_loop_def_args(al_nth(0, Cargs), Fx),
            Ta = al_car(al_nth(2, al_nth(1, Cargs))),
            Fa = al_car(al_nth(2, al_nth(2, Cargs))),
            Hps = xa_air_blk_params(al_at(Blocks, al_at(Lp, 0))),
            Aidx = xa_air_opt_lv_find_latch_param(Hps, 0, al_nth(0, al_car(Lps)), Lp),
            case ((Aidx < 0) orelse
                (Aidx =:= al_at(Iv, 0)) orelse
                (not (xa_list_len(Ca) =:= 2)) orelse
                (not al_truthy(xa_air_opt_lv_other_inv_p(Hps, 0, al_at(Iv, 0), [Aidx], Lp, Fx)))) of
                true -> nil;
                false ->
                    P = al_nth(Aidx, Hps),
                    Pn = al_nth(0, P),
                    Aval = (al_nth(1, P) =:= "val"),
                    TIsA = (Ta =:= [var, Pn]),
                    FIsA = (Fa =:= [var, Pn]),
                    case (not (((al_nth(1, P) =:= "i64") orelse
                            (al_truthy(Aval) andalso al_truthy(xa_air_opt_loop_fix_param_p(Pn, Lp, Fx)))) andalso
                        ((al_truthy(TIsA) andalso (not al_truthy(FIsA))) orelse
                            (al_truthy(FIsA) andalso (not al_truthy(TIsA)))))) of
                        true -> nil;
                        false ->
                            [
                                Cop,
                                al_nth(0, Ca),
                                al_nth(1, Ca),
                                case al_truthy(FIsA) of
                                    true -> Ta;
                                    false -> Fa
                                end,
                                FIsA,
                                Aidx,
                                Aval,
                                Pn
                            ]
                    end
            end
        end
    end.

%% Finds the header parameter index whose latch arg is `(var vn)`, or -1.
% -spec xa_air_opt_lv_find_latch_param(any(), integer(), any(), any()) -> any().
xa_air_opt_lv_find_latch_param(Hps, K, Vn, Lp) ->
    case (Hps =:= nil orelse Hps =:= []) of
        true -> -1;
        false -> case (al_nth(K, al_at(Lp, 6)) =:= [var, Vn]) of
            true -> K;
            false -> xa_air_opt_lv_find_latch_param(al_cdr(Hps), al_wrap((K + 1)), Vn, Lp)
        end
    end.

%% Recognizes an `i32-vec` or `i64-vec` `min`/`max` reduction (direct 2/3-block or `i64` `chk61` 3/4/6/7-block): returns
%% `#(ety vop src aidx aval chk61)` or nil.
xa_air_opt_lv_match_int_mm(Lp, Iv, Fx) ->
    Blocks = al_at(Fx, 0),
    Blkidx = al_at(Fx, 1),
    Bids = al_at(Lp, 2),
    Nb = xa_list_len(Bids),
    Tbid = maps:get(al_nth(1, al_at(Iv, 6)), Blkidx, nil),
    Tblk = case is_number(Tbid) of
        true -> al_at(Blocks, Tbid);
        false -> nil
    end,
    Dres = case (((Nb =:= 2) orelse (Nb =:= 3)) andalso
        (not (Tblk =:= nil orelse Tblk =:= [])) andalso
        al_truthy(xa_air_opt_lv_pure_blk_p(Tblk)) andalso
        ((Nb =:= 2) =:= (Tbid =:= al_at(Lp, 3))) andalso
        (xa_air_opt_lv_mem_counts(xa_air_blk_insts(Tblk), 0, al_len(xa_air_blk_insts(Tblk)), 0, 0) =:= al_cons(1, 0))) of
        true ->
            B = xa_air_opt_lv_int_mm_br(Tblk, Lp, Iv, Fx),
            case (B =:= nil orelse B =:= []) of
                true -> nil;
                false ->
                    Xv = al_nth(3, B),
                    Aval = al_nth(6, B),
                    Pn = al_nth(7, B),
                    Xb = case al_truthy(Aval) of
                        true ->
                            case (xa_air_opt_loop_def_op(Xv, Fx) =:= "l.fix.word") of
                                true -> al_car(xa_air_opt_loop_def_args(Xv, Fx));
                                false -> nil
                            end;
                        false -> Xv
                    end,
                    ACmp = case al_truthy(xa_air_opt_loop_x_p(al_nth(1, B), Pn, Aval, Fx)) of
                        true -> al_nth(1, B);
                        false -> case al_truthy(xa_air_opt_loop_x_p(al_nth(2, B), Pn, Aval, Fx)) of
                            true -> al_nth(2, B);
                            false -> nil
                        end
                    end,
                    Dir = case ((Xb =:= nil orelse Xb =:= []) orelse (ACmp =:= nil orelse ACmp =:= [])) of
                        true -> nil;
                        false -> xa_air_opt_lv_mm_dir(al_nth(0, B), al_nth(1, B), al_nth(2, B), Xb, ACmp, al_nth(4, B))
                    end,
                    S32 = case (Dir =:= nil orelse Dir =:= []) of
                        true -> nil;
                        false -> xa_air_opt_lv_i32_load(Xb, Aval, Lp, Iv, Fx)
                    end,
                    S64 = case ((Dir =:= nil orelse Dir =:= []) orelse (not (S32 =:= nil orelse S32 =:= []))) of
                        true -> nil;
                        false ->
                            El = case al_truthy(Aval) of
                                true ->
                                    case ((xa_air_opt_loop_def_op(Xb, Fx) =:= "l.shl") andalso
                                        (al_nth(1, xa_air_opt_loop_def_args(Xb, Fx)) =:= ['imm-i', 3])) of
                                        true -> al_nth(0, xa_air_opt_loop_def_args(Xb, Fx));
                                        false -> nil
                                    end;
                                false -> Xb
                            end,
                            case (El =:= nil orelse El =:= []) of
                                true -> nil;
                                false -> xa_air_opt_lv_loadx_op(El, "i64", 8, 11, "i64-vec", Lp, Iv, Fx)
                            end
                    end,
                    case (not (S32 =:= nil orelse S32 =:= [])) of
                        true -> al_vec(["i32", al_car(Dir), S32, al_nth(5, B), Aval, nil]);
                        false -> case (not (S64 =:= nil orelse S64 =:= [])) of
                            true -> al_vec(["i64", al_car(Dir), S64, al_nth(5, B), Aval, nil]);
                            false -> nil
                        end
                    end
            end;
        false -> nil
    end,
    case (not (Dres =:= nil orelse Dres =:= [])) of
        true -> Dres;
        false -> case (((Nb =:= 3) orelse (Nb =:= 4) orelse (Nb =:= 6) orelse (Nb =:= 7)) andalso
            (not (Tblk =:= nil orelse Tblk =:= [])) andalso
            al_truthy(xa_air_opt_lv_noncold_pure_p(Bids, Blocks)) andalso
            (xa_air_opt_lv_mem_counts(xa_air_blk_insts(Tblk), 0, al_len(xa_air_blk_insts(Tblk)), 0, 0) =:= al_cons(1, 0))) of
            true -> xa_air_opt_lv_match_i64_mm_chk61(Tblk, Lp, Iv, Fx);
            false -> nil
        end
    end.

%% Recognizes the 6/7-block (or 3/4-block direct-trap) user-level `i64-vec-ref` `min`/`max` reduction with 61-bit fixnum check.
xa_air_opt_lv_match_i64_mm_chk61(Tblk, Lp, Iv, Fx) ->
    Blocks = al_at(Fx, 0),
    Blkidx = al_at(Fx, 1),
    Nb = xa_list_len(al_at(Lp, 2)),
    Tterm = xa_air_blk_term(Tblk),
    Br61 = case ((not (Tterm =:= nil orelse Tterm =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Tterm)) =:= "br")) of
        true -> xa_air_opt_lv_chk61_branch(xa_air_term_args(Tterm), Lp, Iv, Fx);
        false -> nil
    end,
    case (Br61 =:= nil orelse Br61 =:= []) of
        true -> nil;
        false ->
            Src = al_nth(0, Br61),
            ShOp = al_nth(1, Br61),
            Okb = al_nth(2, Br61),
            Slb = al_nth(3, Br61),
            case (not ((not (Src =:= nil orelse Src =:= [])) andalso
                is_number(Okb) andalso
                is_number(Slb) andalso
                al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_at(Blocks, Slb)), "cold")))) of
                true -> nil;
                false -> case (((Nb =:= 3) orelse (Nb =:= 4)) andalso
                    ((Nb =:= 3) =:= (Okb =:= al_at(Lp, 3))) andalso
                    al_truthy(xa_air_opt_lv_trap_blk_p(Slb, Blocks))) of
                    true -> B = xa_air_opt_lv_int_mm_br(al_at(Blocks, Okb), Lp, Iv, Fx),
                    case ((B =:= nil orelse B =:= []) orelse
                        (not al_truthy(al_nth(6, B))) orelse
                        (not ((xa_air_opt_loop_def_op(al_nth(3, B), Fx) =:= "l.fix.word") andalso
                            (xa_air_opt_loop_def_args(al_nth(3, B), Fx) =:= [ShOp])))) of
                        true -> nil;
                        false ->
                            ACmp = case al_truthy(xa_air_opt_loop_x_p(al_nth(1, B), al_nth(7, B), true, Fx)) of
                                true -> al_nth(1, B);
                                false -> case al_truthy(xa_air_opt_loop_x_p(al_nth(2, B), al_nth(7, B), true, Fx)) of
                                    true -> al_nth(2, B);
                                    false -> nil
                                end
                            end,
                            Dir = case (ACmp =:= nil orelse ACmp =:= []) of
                                true -> nil;
                                false -> xa_air_opt_lv_mm_dir(al_nth(0, B), al_nth(1, B), al_nth(2, B), ShOp, ACmp, al_nth(4, B))
                            end,
                            case (Dir =:= nil orelse Dir =:= []) of
                                true -> nil;
                                false -> al_vec(["i64", al_car(Dir), Src, al_nth(5, B), true, true])
                            end
                    end;
                    false -> case (not ((Nb =:= 6) orelse (Nb =:= 7))) of
                        true -> nil;
                        false -> Okt = xa_air_blk_term(al_at(Blocks, Okb)),
                        OkRef = case ((not (Okt =:= nil orelse Okt =:= [])) andalso
                            (xa_air_opt_licm_opstr(xa_air_term_op(Okt)) =:= "jump")) of
                            true -> al_car(xa_air_term_args(Okt));
                            false -> nil
                        end,
                        OkArg = case ((not (OkRef =:= nil orelse OkRef =:= [])) andalso (xa_list_len(al_nth(2, OkRef)) =:= 1)) of
                            true -> al_car(al_nth(2, OkRef));
                            false -> nil
                        end,
                        OkBox = ((not (OkArg =:= nil orelse OkArg =:= [])) andalso
                            (xa_air_opt_loop_def_op(OkArg, Fx) =:= "l.fix.word") andalso
                            (xa_air_opt_loop_def_args(OkArg, Fx) =:= [ShOp])),
                        Jbid = case al_truthy(OkBox) of
                            true -> maps:get(al_nth(1, OkRef), Blkidx, nil);
                            false -> nil
                        end,
                        Jblk = case is_number(Jbid) of
                            true -> al_at(Blocks, Jbid);
                            false -> nil
                        end,
                        Jps = case (Jblk =:= nil orelse Jblk =:= []) of
                            true -> nil;
                            false -> xa_air_blk_params(Jblk)
                        end,
                        Jterm = case (Jblk =:= nil orelse Jblk =:= []) of
                            true -> nil;
                            false -> xa_air_blk_term(Jblk)
                        end,
                        Jargs = case (Jterm =:= nil orelse Jterm =:= []) of
                            true -> nil;
                            false -> xa_air_term_args(Jterm)
                        end,
                        Cbid = case ((not (Jblk =:= nil orelse Jblk =:= [])) andalso
                            (xa_list_len(Jps) =:= 1) andalso
                            (not (Jterm =:= nil orelse Jterm =:= [])) andalso
                            (xa_air_opt_licm_opstr(xa_air_term_op(Jterm)) =:= "br") andalso
                            al_truthy(xa_air_opt_lv_trap_blk_p(maps:get(al_nth(1, al_nth(2, Jargs)), Blkidx, nil), Blocks))) of
                            true -> maps:get(al_nth(1, al_nth(1, Jargs)), Blkidx, nil);
                            false -> nil
                        end,
                        Rvar = case (is_number(Cbid) andalso ((Nb =:= 6) =:= (Cbid =:= al_at(Lp, 3)))) of
                            true ->
                                xa_air_opt_lv_find_val_bits(
                                    xa_air_blk_insts(Jblk),
                                    0,
                                    al_len(xa_air_blk_insts(Jblk)),
                                    al_nth(0, al_car(Jps))
                                );
                            false -> nil
                        end,
                        case ((Rvar =:= nil orelse Rvar =:= []) orelse
                            (not al_truthy(xa_air_opt_lv_fix_tag_cond_p(al_nth(0, Jargs), Rvar, Fx)))) of
                            true -> nil;
                            false ->
                                B_1 = xa_air_opt_lv_int_mm_br(al_at(Blocks, Cbid), Lp, Iv, Fx),
                                case ((B_1 =:= nil orelse B_1 =:= []) orelse
                                    (not al_truthy(al_nth(6, B_1))) orelse
                                    (not (al_nth(3, B_1) =:= [var, al_nth(0, al_car(Jps))]))) of
                                    true -> nil;
                                    false ->
                                        ACmp_1 = case al_truthy(xa_air_opt_loop_x_p(al_nth(1, B_1), al_nth(7, B_1), true, Fx)) of
                                            true -> al_nth(1, B_1);
                                            false -> case al_truthy(xa_air_opt_loop_x_p(al_nth(2, B_1), al_nth(7, B_1), true, Fx)) of
                                                true -> al_nth(2, B_1);
                                                false -> nil
                                            end
                                        end,
                                        Dir_1 = case (ACmp_1 =:= nil orelse ACmp_1 =:= []) of
                                            true -> nil;
                                            false -> xa_air_opt_lv_mm_dir(al_nth(0, B_1), al_nth(1, B_1), al_nth(2, B_1), Rvar, ACmp_1, al_nth(4, B_1))
                                        end,
                                        case (Dir_1 =:= nil orelse Dir_1 =:= []) of
                                            true -> nil;
                                            false -> al_vec(["i64", al_car(Dir_1), Src, al_nth(5, B_1), true, true])
                                        end
                                end
                        end
                    end
                end
            end
    end.

%% Emits the 4-wide `v4i32` or 2-wide `v2i64` `min`/`max` reduction loop: returns `(new-fn . vhdr-name)` or nil.
xa_air_opt_lv_emit_int_mm(Fn, Fx, Lp, Iv, Spec) ->
    Ety = al_at(Spec, 0),
    Vop = al_at(Spec, 1),
    I32P = (Ety =:= "i32"),
    Lanes = case al_truthy(I32P) of
        true -> 4;
        false -> 2
    end,
    Vty = [vec, Ety, Lanes],
    Chk61 = al_at(Spec, 5),
    Dk = xa_air_opt_loop_disp(Lp, Fx, #{}),
    Am = al_at(Dk, 2),
    Pr = xa_air_opt_lv_pre_range(Lp, Iv, Fx, Dk, Lanes),
    Msrc = case (Pr =:= nil orelse Pr =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_mat(al_at(Spec, 2), Lp, Fx, Am, al_at(Pr, 4), 0)
    end,
    case (Msrc =:= nil orelse Msrc =:= []) of
        true -> nil;
        false ->
            Cl = xa_air_opt_lv_chk_len(al_car(Msrc), 3, al_at(Pr, 3), al_cdr(Msrc), Fx),
            Dps = xa_air_opt_loop_param_vars(al_at(Dk, 1), nil),
            Va0 = case al_truthy(I32P) of
                true ->
                    xa_air_opt_loop_emit(
                        al_cdr(Cl),
                        "lv_vi",
                        Vty,
                        "v.broadcast",
                        [
                            ['imm-type', Vty],
                            [
                                'imm-i',
                                case (Vop =:= "v.min") of
                                    true -> 2147483647;
                                    false -> -2147483648
                                end
                            ]
                        ],
                        Fx
                    );
                false ->
                    A0 = al_nth(al_at(Spec, 3), Dps),
                    Au = case al_truthy(al_at(Spec, 4)) of
                        true ->
                            Ab = xa_air_opt_loop_emit(al_cdr(Cl), "lv_ab", "i64", "l.val.bits", [A0], Fx),
                            xa_air_opt_loop_emit(al_cdr(Ab), "lv_au", "i64", "l.sar", [al_car(Ab), ['imm-i', 3]], Fx);
                        false -> al_cons(A0, al_cdr(Cl))
                    end,
                    xa_air_opt_loop_emit(al_cdr(Au), "lv_vi", Vty, "v.broadcast", [['imm-type', Vty], al_car(Au)], Fx)
            end,
            Vb = case al_truthy(Chk61) of
                true ->
                    xa_air_opt_loop_emit(
                        al_cdr(Va0),
                        "lv_vb",
                        Vty,
                        "v.broadcast",
                        [['imm-type', Vty], ['imm-i', 1152921504606846976]],
                        Fx
                    );
                false -> al_cons(nil, al_cdr(Va0))
            end,
            Vz = case al_truthy(Chk61) of
                true -> xa_air_opt_loop_emit(al_cdr(Vb), "lv_vz", Vty, "v.broadcast", [['imm-type', Vty], ['imm-i', 0]], Fx);
                false -> al_cons(nil, al_cdr(Vb))
            end,
            All = xa_air_opt_loop_all(al_cons(al_car(Cl), al_at(Pr, 0)), al_cdr(Vz), Fx),
            Tk0 = al_at(al_cdr(All), 1),
            VbNm = xa_air_opt_loop_fresh_blk(al_at(Lp, 5), "_vb", 0, al_at(Fx, 1), Tk0),
            VeNm = xa_air_opt_loop_fresh_blk(al_at(Lp, 5), "_ve", 0, al_at(Fx, 1), al_put(Tk0, VbNm, true)),
            Tk1 = al_put(al_put(Tk0, VbNm, true), VeNm, true),
            VaN = xa_air_opt_licm_fresh("lv_va", "_", 0, al_at(Fx, 2), Tk1),
            VoN = case al_truthy(Chk61) of
                true -> xa_air_opt_licm_fresh("lv_vo", "_", 0, al_at(Fx, 2), al_put(Tk1, VaN, true));
                false -> nil
            end,
            Eps = case al_truthy(Chk61) of
                true -> [[VaN, Vty], [VoN, Vty]];
                false -> [[VaN, Vty]]
            end,
            Tk2 = case al_truthy(Chk61) of
                true -> al_put(al_put(Tk1, VaN, true), VoN, true);
                false -> al_put(Tk1, VaN, true)
            end,
            Vh = xa_air_opt_lv_mk_vhdr(Lp, Iv, Fx, al_at(Pr, 1), Eps, VbNm, VeNm, Tk2),
            Vbody = xa_air_opt_lv_int_mm_body(
                VbNm,
                al_nth(1, Vh),
                al_nth(2, Vh),
                al_nth(3, Vh),
                al_nth(4, Vh),
                al_car(Msrc),
                al_car(Vb),
                Iv,
                Spec,
                Vty,
                Lanes,
                Fx,
                al_nth(5, Vh)
            ),
            Vexit = xa_air_opt_lv_int_mm_exit(VeNm, Lp, Dps, Spec, Vty, Fx, al_cdr(Vbody)),
            InitE = case al_truthy(Chk61) of
                true -> [al_car(Va0), al_car(Vz)];
                false -> [al_car(Va0)]
            end,
            Dterm = xa_air_mk_term(
                "br",
                [al_car(All), ['blk-ref', al_nth(1, Vh), (Dps ++ InitE)], ['blk-ref', al_at(Lp, 5), Dps]],
                nil,
                nil
            ),
            Dblk = xa_air_opt_loop_disp_blk(Dk, al_cdr(All), Dterm),
            al_cons(xa_air_opt_loop_assemble(Fn, Fx, Lp, #{}, [Dblk, al_nth(0, Vh), al_car(Vbody), Vexit], al_at(Dk, 0)), al_nth(1, Vh))
    end.

%% Builds the `i32`/`i64` `min`/`max` reduction loop body: returns `(blk . taken)`.
% -spec xa_air_opt_lv_int_mm_body(any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_opt_lv_int_mm_body(VbNm, VhNm, Hvars, Evars, Xv, Msrc, Vbias, Iv, Spec, Vty, Lanes, Fx, Taken) ->
    Sc = case (Lanes =:= 4) of
        true -> 4;
        false -> 8
    end,
    Ms0 = xa_air_opt_loop_ms(Taken),
    Off = xa_air_opt_lv_byte_off(Xv, Iv, Sc, 11, Ms0, Fx),
    Ld = xa_air_opt_loop_emit(
        al_cdr(Off),
        "lv_ld",
        Vty,
        "v.load",
        [['imm-type', Vty], Msrc, al_car(Off)],
        Fx
    ),
    Va2 = xa_air_opt_loop_emit(al_cdr(Ld), "lv_va", Vty, al_at(Spec, 1), [al_nth(0, Evars), al_car(Ld)], Fx),
    Vo2 = case al_truthy(al_at(Spec, 5)) of
        true ->
            Bt = xa_air_opt_loop_emit(al_cdr(Va2), "lv_bt", Vty, "v.add", [al_car(Ld), Vbias], Fx),
            xa_air_opt_loop_emit(al_cdr(Bt), "lv_vo", Vty, "v.or", [al_nth(1, Evars), al_car(Bt)], Fx);
        false -> al_cons(nil, al_cdr(Va2))
    end,
    In = xa_air_opt_lv_step_iv(Xv, Iv, Lanes, al_cdr(Vo2), Fx),
    Args1 = xa_air_opt_lv_set_nth(Hvars, al_at(Iv, 0), al_car(In), 0, nil),
    Eargs = case al_truthy(al_at(Spec, 5)) of
        true -> [al_car(Va2), al_car(Vo2)];
        false -> [al_car(Va2)]
    end,
    Blk = xa_air_mk_blk(
        -1,
        VbNm,
        nil,
        xa_air_list_to_vec(lists:reverse(al_at(al_cdr(In), 0))),
        xa_air_opt_loop_jump(['blk-ref', VhNm, (Args1 ++ Eargs)]),
        nil
    ),
    al_cons(Blk, al_at(al_cdr(In), 1)).

%% Emits scalar `i64` min/max of `a` and `b` via `l.lt`/`l.gt` + `l.select`: returns `(res . state)`.
xa_air_opt_lv_sc_imm(MinP, A, B, Ms, Fx) ->
    C = xa_air_opt_loop_emit(
        Ms,
        "lv_mc",
        "b1",
        case al_truthy(MinP) of
            true -> "l.lt";
            false -> "l.gt"
        end,
        [A, B],
        Fx
    ),
    xa_air_opt_loop_emit(al_cdr(C), "lv_ms", "i64", "l.select", [al_car(C), A, B], Fx).

%% Builds the `i32`/`i64` `min`/`max` horizontal reduction + optional `chk61` exit block.
xa_air_opt_lv_int_mm_exit(VeNm, Lp, Dps, Spec, Vty, Fx, Taken) ->
    I32P = (al_at(Spec, 0) =:= "i32"),
    MinP = (al_at(Spec, 1) =:= "v.min"),
    Chk61 = al_at(Spec, 5),
    Hps = xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))),
    R = xa_air_opt_loop_name_vals(Hps, Fx, #{}, Taken),
    Eps0 = xa_air_opt_loop_ren_params(Hps, al_car(R), nil),
    Hvs = xa_air_opt_loop_param_vars(Eps0, nil),
    VaN = xa_air_opt_licm_fresh("lv_ea", "_", 0, al_at(Fx, 2), al_cdr(R)),
    Tk1 = al_put(al_cdr(R), VaN, true),
    VoN = case al_truthy(Chk61) of
        true -> xa_air_opt_licm_fresh("lv_eo", "_", 0, al_at(Fx, 2), Tk1);
        false -> nil
    end,
    Epx = case al_truthy(Chk61) of
        true -> [[VaN, Vty], [VoN, Vty]];
        false -> [[VaN, Vty]]
    end,
    Ms0 = xa_air_opt_loop_ms(
        case al_truthy(Chk61) of
            true -> al_put(Tk1, VoN, true);
            false -> Tk1
        end
    ),
    E0 = case al_truthy(I32P) of
        true -> xa_air_opt_lv_ext_i32([var, VaN], 0, Ms0, Fx);
        false ->
            xa_air_opt_loop_emit(
                Ms0,
                "lv_e0",
                "i64",
                "v.extract",
                [['imm-type', "i64"], [var, VaN], ['imm-i', 0]],
                Fx
            )
    end,
    E1 = case al_truthy(I32P) of
        true -> xa_air_opt_lv_ext_i32([var, VaN], 1, al_cdr(E0), Fx);
        false ->
            xa_air_opt_loop_emit(
                al_cdr(E0),
                "lv_e1",
                "i64",
                "v.extract",
                [['imm-type', "i64"], [var, VaN], ['imm-i', 1]],
                Fx
            )
    end,
    R01 = xa_air_opt_lv_sc_imm(MinP, al_car(E0), al_car(E1), al_cdr(E1), Fx),
    Rd = case al_truthy(I32P) of
        true ->
            E2 = xa_air_opt_lv_ext_i32([var, VaN], 2, al_cdr(R01), Fx),
            E3 = xa_air_opt_lv_ext_i32([var, VaN], 3, al_cdr(E2), Fx),
            R23 = xa_air_opt_lv_sc_imm(MinP, al_car(E2), al_car(E3), al_cdr(E3), Fx),
            xa_air_opt_lv_sc_imm(MinP, al_car(R01), al_car(R23), al_cdr(R23), Fx);
        false -> R01
    end,
    Aidx = al_at(Spec, 3),
    Av = al_nth(Aidx, Hvs),
    Comb = case al_truthy(al_at(Spec, 4)) of
        true ->
            R8 = xa_air_opt_loop_emit(al_cdr(Rd), "lv_r8", "i64", "l.shl", [al_car(Rd), ['imm-i', 3]], Fx),
            Ab = xa_air_opt_loop_emit(al_cdr(R8), "lv_ab", "i64", "l.val.bits", [Av], Fx),
            Ac = xa_air_opt_lv_sc_imm(MinP, al_car(R8), al_car(Ab), al_cdr(Ab), Fx),
            xa_air_opt_loop_emit(al_cdr(Ac), "lv_af", "val", "l.fix.word", [al_car(Ac)], Fx);
        false -> xa_air_opt_lv_sc_imm(MinP, al_car(Rd), Av, al_cdr(Rd), Fx)
    end,
    RemArgs = xa_air_opt_lv_set_nth(Hvs, Aidx, al_car(Comb), 0, nil),
    case (not al_truthy(Chk61)) of
        true ->
            xa_air_mk_blk(
                -1,
                VeNm,
                (Eps0 ++ Epx),
                xa_air_list_to_vec(lists:reverse(al_at(al_cdr(Comb), 0))),
                xa_air_opt_loop_jump(['blk-ref', al_at(Lp, 5), RemArgs]),
                nil
            );
        false ->
            O0 = xa_air_opt_loop_emit(
                al_cdr(Comb),
                "lv_o0",
                "i64",
                "v.extract",
                [['imm-type', "i64"], [var, VoN], ['imm-i', 0]],
                Fx
            ),
            O1 = xa_air_opt_loop_emit(
                al_cdr(O0),
                "lv_o1",
                "i64",
                "v.extract",
                [['imm-type', "i64"], [var, VoN], ['imm-i', 1]],
                Fx
            ),
            Oo = xa_air_opt_loop_emit(al_cdr(O1), "lv_oo", "i64", "l.or", [al_car(O0), al_car(O1)], Fx),
            Om = xa_air_opt_loop_emit(
                al_cdr(Oo),
                "lv_om",
                "i64",
                "l.and",
                [al_car(Oo), ['imm-i', -2305843009213693952]],
                Fx
            ),
            Ok = xa_air_opt_loop_emit(al_cdr(Om), "lv_ok", "b1", "l.eq", [al_car(Om), ['imm-i', 0]], Fx),
            xa_air_mk_blk(
                -1,
                VeNm,
                (Eps0 ++ Epx),
                xa_air_list_to_vec(lists:reverse(al_at(al_cdr(Ok), 0))),
                xa_air_mk_term(
                    "br",
                    [al_car(Ok), ['blk-ref', al_at(Lp, 5), RemArgs], ['blk-ref', al_at(Lp, 5), Dps]],
                    nil,
                    nil
                ),
                nil
            )
    end.

%% Match one element-first `f64`/`f32` `min`/`max` op on `(var pn)`: `(list vop xop)` for `l.fmin`/`l.fmax` or `l.select`.
% local
xa_air_opt_lv_fmm2_op(La, Pn, Fx) ->
    Op = xa_air_opt_loop_def_op(La, Fx),
    Args = xa_air_opt_loop_def_args(La, Fx),
    Av = [var, Pn],
    case (((Op =:= "l.fmin") orelse (Op =:= "l.fmax")) andalso
        (xa_list_len(Args) =:= 2) andalso
        (al_nth(1, Args) =:= Av)) of
        true -> [
            case (Op =:= "l.fmin") of
                true -> "v.min";
                false -> "v.max"
            end,
            al_nth(0, Args)
        ];
        false -> case ((Op =:= "l.select") andalso
            (xa_list_len(Args) =:= 3) andalso
            (xa_air_opt_loop_def_op(al_nth(0, Args), Fx) =:= "l.fcmp")) of
            true -> Fa = xa_air_opt_loop_def_args(al_nth(0, Args), Fx),
            Cc = case ((xa_list_len(Fa) =:= 3) andalso
                al_pairp(al_nth(0, Fa)) andalso
                (al_car(al_nth(0, Fa)) =:= 'imm-sym')) of
                true -> al_str(al_nth(1, al_nth(0, Fa)));
                false -> nil
            end,
            TIsA = (al_nth(1, Args) =:= Av),
            FIsA = (al_nth(2, Args) =:= Av),
            Xop = case (al_truthy(FIsA) andalso (not al_truthy(TIsA))) of
                true -> al_nth(1, Args);
                false -> case (al_truthy(TIsA) andalso (not al_truthy(FIsA))) of
                    true -> al_nth(2, Args);
                    false -> nil
                end
            end,
            Dir = case (((Cc =:= "olt") orelse (Cc =:= "ogt")) andalso (not (Xop =:= nil orelse Xop =:= []))) of
                true -> xa_air_opt_lv_mm_dir(Cc, al_nth(1, Fa), al_nth(2, Fa), Xop, Av, FIsA);
                false -> nil
            end,
            case ((not (Dir =:= nil orelse Dir =:= [])) andalso (not al_truthy(al_cdr(Dir)))) of
                true -> [al_car(Dir), Xop];
                false -> nil
            end;
            false -> nil
        end
    end.

%% Match `(l.loadx (type f64) base idx sc 11|19)` at lane `delta` (0 or 1) for unit-stride or 2x-unrolled `min`/`max`.
% local
% -spec xa_air_opt_lv_fmm2_ld(any(), integer(), any(), any(), any()) -> any().
xa_air_opt_lv_fmm2_ld(Xop, Delta, Lp, Iv, Fx) ->
    Ins = case al_truthy(xa_air_opt_licm_var_p(Xop)) of
        true -> xa_air_opt_loop_def(al_nth(1, Xop), Fx);
        false -> nil
    end,
    As = case ((not (Ins =:= nil orelse Ins =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.loadx")) of
        true -> xa_air_inst_args(Ins);
        false -> nil
    end,
    Pval = al_at(Iv, 2),
    Unit = case al_truthy(Pval) of
        true -> 8;
        false -> 1
    end,
    Sc = case (xa_list_len(As) =:= 5) of
        true -> xa_air_opt_loop_imm(al_nth(3, As));
        false -> nil
    end,
    Disp = case (xa_list_len(As) =:= 5) of
        true -> xa_air_opt_loop_imm(al_nth(4, As));
        false -> nil
    end,
    Idx = case (xa_list_len(As) =:= 5) of
        true -> al_nth(2, As);
        false -> nil
    end,
    IdxOk = case (Delta =:= 0) of
        true -> case (Disp =:= 11) of true -> xa_air_opt_lv_idx_ok_p(Idx, Sc, 8, Iv, Fx); false -> nil end;
        false -> case ((Disp =:= 19) andalso al_truthy(xa_air_opt_lv_idx_ok_p(Idx, Sc, 8, Iv, Fx))) of
            true -> true;
            false -> case ((Disp =:= 11) andalso
                (Sc =:= case al_truthy(Pval) of
                    true -> 1;
                    false -> 8
                end) andalso
                (xa_air_opt_loop_def_op(Idx, Fx) =:= "l.add")) of
                true -> Ia = xa_air_opt_loop_def_args(Idx, Fx),
                case (xa_list_len(Ia) =:= 2) of
                    true ->
                        case case (xa_air_opt_loop_imm(al_nth(1, Ia)) =:= Unit) of
                            true ->
                                xa_air_opt_lv_idx_ok_p(al_nth(0, Ia), Sc, 8, Iv, Fx);
                            false -> nil
                        end of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case (xa_air_opt_loop_imm(al_nth(0, Ia)) =:= Unit) of
                                    true ->
                                        xa_air_opt_lv_idx_ok_p(al_nth(1, Ia), Sc, 8, Iv, Fx);
                                    false -> nil
                                end
                        end;
                    false -> nil
                end;
                false -> nil
            end
        end
    end,
    case (al_truthy(IdxOk) andalso
        al_pairp(al_nth(0, As)) andalso
        (al_car(al_nth(0, As)) =:= 'imm-type') andalso
        (al_str(al_nth(1, al_nth(0, As))) =:= "f64") andalso
        al_truthy(xa_air_opt_licm_var_p(al_nth(1, As))) andalso
        al_truthy(xa_air_opt_loop_kind_p(xa_air_opt_licm_facts_of(al_nth(1, al_nth(1, As)), al_at(Fx, 2)), "f64-vec")) andalso
        al_truthy(xa_air_opt_loop_inv_p(al_nth(1, As), Lp, Fx))) of
        true -> al_nth(1, As);
        false -> nil
    end.

%% Match 2x-unrolled same-acc `min(x[i+1], min(x[i], acc))` (or `max`) returning `(list "f64" vop src)` or nil.
% local
xa_air_opt_lv_fmm2_s2(La, Pn, Lp, Iv, Fx) ->
    Op = xa_air_opt_loop_def_op(La, Fx),
    Args = xa_air_opt_loop_def_args(La, Fx),
    Vop = case (Op =:= "l.fmin") of
        true -> "v.min";
        false -> case (Op =:= "l.fmax") of
            true -> "v.max";
            false -> nil
        end
    end,
    S1 = case ((not (Vop =:= nil orelse Vop =:= [])) andalso (xa_list_len(Args) =:= 2)) of
        true -> xa_air_opt_lv_fmm2_ld(al_nth(0, Args), 1, Lp, Iv, Fx);
        false -> nil
    end,
    M0 = case (S1 =:= nil orelse S1 =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_fmm2_op(al_nth(1, Args), Pn, Fx)
    end,
    S0 = case ((not (M0 =:= nil orelse M0 =:= [])) andalso (al_car(M0) =:= Vop)) of
        true -> xa_air_opt_lv_fmm2_ld(al_nth(1, M0), 0, Lp, Iv, Fx);
        false -> nil
    end,
    case ((not (S0 =:= nil orelse S0 =:= [])) andalso (S0 =:= S1)) of
        true -> ["f64", Vop, S0];
        false -> nil
    end.

%% Scan 2-block header params for 1..4 element-first `f64`/`f32` `min`/`max` accumulators (and proven caches): spec or nil.
% local
% -spec xa_air_opt_lv_find_fmm2_all(any(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_find_fmm2_all(Hps, K, Step2P, Cmap, Lp, Iv, Fx, Ety, Items, Cidxs) ->
    case (Hps =:= nil orelse Hps =:= []) of
        true ->
            case ((is_list(Items) andalso Items =/= []) andalso
                (xa_list_len(Items) =< 4) andalso
                al_truthy(xa_air_opt_lv_fmm_cidxs_ok_p(Cidxs, Items))) of
                true ->
                    al_vec([
                        Ety,
                        lists:reverse(Items),
                        lists:reverse(Cidxs),
                        case al_truthy(Step2P) of
                            true -> 1;
                            false -> case (Ety =:= "f32") of
                                true -> 4;
                                false -> 2
                            end
                        end
                    ]);
                false -> nil
            end;
        false ->
            P = al_car(Hps),
            Pn = al_nth(0, P),
            La = al_nth(K, al_at(Lp, 6)),
            case ((K =:= al_at(Iv, 0)) orelse (La =:= [var, Pn])) of
                true -> xa_air_opt_lv_find_fmm2_all(
                    al_cdr(Hps),
                    al_wrap((K + 1)),
                    Step2P,
                    Cmap,
                    Lp,
                    Iv,
                    Fx,
                    Ety,
                    Items,
                    Cidxs
                );
                false -> case (maps:is_key(K, Cmap) andalso
                    al_truthy(xa_air_opt_lv_fmm_cache_la_ok_p(La, Pn, maps:get(K, Cmap, nil), Lp, Fx))) of
                    true -> xa_air_opt_lv_find_fmm2_all(
                        al_cdr(Hps),
                        al_wrap((K + 1)),
                        Step2P,
                        Cmap,
                        Lp,
                        Iv,
                        Fx,
                        Ety,
                        Items,
                        al_cons(al_cons(K, maps:get(K, Cmap, nil)), Cidxs)
                    );
                    false -> case (not (al_nth(1, P) =:= "f64")) of
                        true -> nil;
                        false -> case al_truthy(Step2P) of
                            true -> M2 = xa_air_opt_lv_fmm2_s2(La, Pn, Lp, Iv, Fx),
                            case ((M2 =:= nil orelse M2 =:= []) orelse
                                ((not (Ety =:= nil orelse Ety =:= [])) andalso (not (Ety =:= "f64")))) of
                                true -> nil;
                                false ->
                                    xa_air_opt_lv_find_fmm2_all(
                                        al_cdr(Hps),
                                        al_wrap((K + 1)),
                                        Step2P,
                                        Cmap,
                                        Lp,
                                        Iv,
                                        Fx,
                                        "f64",
                                        al_cons([al_nth(1, M2), al_nth(2, M2), K], Items),
                                        Cidxs
                                    )
                            end;
                            false -> M1 = xa_air_opt_lv_fmm2_op(La, Pn, Fx),
                            S64 = case (M1 =:= nil orelse M1 =:= []) of
                                true -> nil;
                                false -> xa_air_opt_lv_loadx_op(al_nth(1, M1), "f64", 8, 11, "f64-vec", Lp, Iv, Fx)
                            end,
                            S32 = case ((M1 =:= nil orelse M1 =:= []) orelse (not (S64 =:= nil orelse S64 =:= []))) of
                                true -> nil;
                                false -> xa_air_opt_lv_f32_load(al_nth(1, M1), Lp, Iv, Fx)
                            end,
                            Nt = case (not (S64 =:= nil orelse S64 =:= [])) of
                                true -> "f64";
                                false -> case (not (S32 =:= nil orelse S32 =:= [])) of
                                    true -> "f32";
                                    false -> nil
                                end
                            end,
                            Src = case (not (S64 =:= nil orelse S64 =:= [])) of
                                true -> S64;
                                false -> S32
                            end,
                            case ((Nt =:= nil orelse Nt =:= []) orelse
                                ((not (Ety =:= nil orelse Ety =:= [])) andalso (not (Ety =:= Nt)))) of
                                true -> nil;
                                false ->
                                    xa_air_opt_lv_find_fmm2_all(
                                        al_cdr(Hps),
                                        al_wrap((K + 1)),
                                        Step2P,
                                        Cmap,
                                        Lp,
                                        Iv,
                                        Fx,
                                        Nt,
                                        al_cons([al_car(M1), Src, K], Items),
                                        Cidxs
                                    )
                            end
                        end
                    end
                end
            end
    end.

%% Recognizes 1..4 element-first `f64-vec`/`f32-vec` `min`/`max` reductions (2-block `l.fmin`/`l.fmax`/`l.select`,
%% including 2x-unrolled `step=2` and multi-value `(values lo hi ...)`, or 3-block `br l.fcmp`): `#(ety items cidxs step-k)`.
xa_air_opt_lv_match_flt_mm(Lp, Iv, Fx) ->
    Blocks = al_at(Fx, 0),
    Blkidx = al_at(Fx, 1),
    Bids = al_at(Lp, 2),
    Nb = xa_list_len(Bids),
    Unit = case al_truthy(al_at(Iv, 2)) of
        true -> 8;
        false -> 1
    end,
    Step2P = (al_at(Iv, 5) =:= al_wrap((2 * Unit))),
    Tbid = maps:get(al_nth(1, al_at(Iv, 6)), Blkidx, nil),
    Tblk = case is_number(Tbid) of
        true -> al_at(Blocks, Tbid);
        false -> nil
    end,
    Mc = case ((not (Tblk =:= nil orelse Tblk =:= [])) andalso al_truthy(xa_air_opt_lv_pure_blk_p(Tblk))) of
        true -> xa_air_opt_lv_mem_counts(xa_air_blk_insts(Tblk), 0, al_len(xa_air_blk_insts(Tblk)), 0, 0);
        false -> nil
    end,
    case (not (((Nb =:= 2) orelse ((Nb =:= 3) andalso (not al_truthy(Step2P)))) andalso
        (is_list(Mc) andalso Mc =/= []) andalso
        (al_car(Mc) >= 1) andalso
        (al_cdr(Mc) =:= 0))) of
        true -> nil;
        false -> case (Nb =:= 2) of
            true -> case (al_car(Mc) > 4) of
                true -> nil;
                false ->
                    Hps = xa_air_blk_params(al_at(Blocks, al_at(Lp, 0))),
                    Cmap = xa_air_opt_lv_mv_cache_map(Lp, Iv, Fx),
                    xa_air_opt_lv_find_fmm2_all(Hps, 0, Step2P, Cmap, Lp, Iv, Fx, nil, nil, nil)
            end;
            false -> case (al_car(Mc) =:= 1) of
                true -> xa_air_opt_lv_match_flt_mm_3b(Tblk, Lp, Iv, Fx);
                false -> nil
            end
        end
    end.

%% Matches a 3-block element-first `br (l.fcmp olt/ogt ...)` float reduction loop; a second latch value `cidx` is
%% accepted only as the proven boxed-`f64` cache of the accumulator (xa-air-opt-lv-fmm-cache-p), never as an argmin
%% index, flag or other loop-carried value the vector exit would clobber.
xa_air_opt_lv_match_flt_mm_3b(Tblk, Lp, Iv, Fx) ->
    Blocks = al_at(Fx, 0),
    Lbid = al_at(Lp, 3),
    Lblk = al_at(Blocks, Lbid),
    Lps = xa_air_blk_params(Lblk),
    Nlps = xa_list_len(Lps),
    Tterm = xa_air_blk_term(Tblk),
    Targs = case (Tterm =:= nil orelse Tterm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tterm)
    end,
    case (not ((not (Tterm =:= nil orelse Tterm =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Tterm)) =:= "br") andalso
        (xa_list_len(Targs) =:= 3) andalso
        (al_len(xa_air_blk_insts(Lblk)) =:= 0) andalso
        ((Nlps =:= 1) orelse (Nlps =:= 2)) andalso
        (al_nth(1, al_nth(1, Targs)) =:= xa_air_blk_name(Lblk)) andalso
        (al_nth(1, al_nth(2, Targs)) =:= xa_air_blk_name(Lblk)) andalso
        (xa_air_opt_loop_def_op(al_nth(0, Targs), Fx) =:= "l.fcmp"))) of
        true -> nil;
        false ->
            Fa = xa_air_opt_loop_def_args(al_nth(0, Targs), Fx),
            Cc = case ((xa_list_len(Fa) =:= 3) andalso
                al_pairp(al_nth(0, Fa)) andalso
                (al_car(al_nth(0, Fa)) =:= 'imm-sym')) of
                true -> al_str(al_nth(1, al_nth(0, Fa)));
                false -> nil
            end,
            TAs = al_nth(2, al_nth(1, Targs)),
            FAs = al_nth(2, al_nth(2, Targs)),
            Hps = xa_air_blk_params(al_at(Blocks, al_at(Lp, 0))),
            Aidx = xa_air_opt_lv_find_latch_param(Hps, 0, al_nth(0, al_nth(0, Lps)), Lp),
            Cidx = case (Nlps =:= 2) of
                true -> xa_air_opt_lv_find_latch_param(Hps, 0, al_nth(0, al_nth(1, Lps)), Lp);
                false -> -1
            end,
            OkIs = case (Cidx >= 0) of
                true -> [Aidx, Cidx];
                false -> [Aidx]
            end,
            case (not (((Cc =:= "olt") orelse (Cc =:= "ogt")) andalso
                (Aidx >= 0) andalso
                (not (Aidx =:= al_at(Iv, 0))) andalso
                (al_nth(1, al_nth(Aidx, Hps)) =:= "f64") andalso
                ((Cidx < 0) orelse (al_nth(1, al_nth(Cidx, Hps)) =:= "val")) andalso
                al_truthy(xa_air_opt_lv_other_inv_p(Hps, 0, al_at(Iv, 0), OkIs, Lp, Fx)))) of
                true -> nil;
                false ->
                    Anm = al_nth(0, al_nth(Aidx, Hps)),
                    TIsA = (al_nth(0, TAs) =:= [var, Anm]),
                    FIsA = (al_nth(0, FAs) =:= [var, Anm]),
                    Xop = case (al_truthy(FIsA) andalso (not al_truthy(TIsA))) of
                        true -> al_nth(0, TAs);
                        false -> case (al_truthy(TIsA) andalso (not al_truthy(FIsA))) of
                            true -> al_nth(0, FAs);
                            false -> nil
                        end
                    end,
                    Dir = case (Xop =:= nil orelse Xop =:= []) of
                        true -> nil;
                        false -> xa_air_opt_lv_mm_dir(Cc, al_nth(1, Fa), al_nth(2, Fa), Xop, [var, Anm], FIsA)
                    end,
                    S64 = case ((Dir =:= nil orelse Dir =:= []) orelse al_truthy(al_cdr(Dir))) of
                        true -> nil;
                        false -> xa_air_opt_lv_loadx_op(Xop, "f64", 8, 11, "f64-vec", Lp, Iv, Fx)
                    end,
                    S32 = case ((Dir =:= nil orelse Dir =:= []) orelse
                        al_truthy(al_cdr(Dir)) orelse
                        (not (S64 =:= nil orelse S64 =:= []))) of
                        true -> nil;
                        false -> xa_air_opt_lv_f32_load(Xop, Lp, Iv, Fx)
                    end,
                    case ((S64 =:= nil orelse S64 =:= []) andalso (S32 =:= nil orelse S32 =:= [])) of
                        true -> nil;
                        false -> case ((Cidx >= 0) andalso
                            (not al_truthy(xa_air_opt_lv_fmm_cache_p(Cidx, Aidx, FIsA, TAs, FAs, Lp, Iv, Fx)))) of
                            true -> nil;
                            false -> case (not (S64 =:= nil orelse S64 =:= [])) of
                                true -> al_vec([
                                    "f64",
                                    [[al_car(Dir), S64, Aidx]],
                                    case (Cidx >= 0) of
                                        true -> [al_cons(Cidx, Aidx)];
                                        false -> nil
                                    end,
                                    2
                                ]);
                                false -> al_vec([
                                    "f32",
                                    [[al_car(Dir), S32, Aidx]],
                                    case (Cidx >= 0) of
                                        true -> [al_cons(Cidx, Aidx)];
                                        false -> nil
                                    end,
                                    4
                                ])
                            end
                        end
                    end
            end
    end.

%% True when the second latch value (header parameter `cidx`) is the boxed-`f64` cache h2l keeps beside the unboxed
%% accumulator `aidx`, the only value the vector exit may reset to nil: the loop enters with a box whose payload the
%% accumulator loads, the winning edge passes nil and the other edge the cache unchanged (so the cache is nil or a box
%% of the accumulator's bits), and the exit only re-boxes the accumulator when it is nil (xa-air-opt-lv-fmm-rebox-p).
% -spec xa_air_opt_lv_fmm_cache_p(integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_fmm_cache_p(Cidx, Aidx, FIsA, TAs, FAs, Lp, Iv, Fx) ->
    Hps = xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))),
    Cnm = al_nth(0, al_nth(Cidx, Hps)),
    Win = case al_truthy(FIsA) of
        true -> TAs;
        false -> FAs
    end,
    Keep = case al_truthy(FIsA) of
        true -> FAs;
        false -> TAs
    end,
    Pc = al_nth(Cidx, al_at(Lp, 7)),
    Pacc = al_nth(Aidx, al_at(Lp, 7)),
    La = xa_air_opt_loop_def_args(Pacc, Fx),
    case (xa_list_len(Win) =:= 2) of
        true ->
            case (xa_list_len(Keep) =:= 2) of
                true ->
                    case (al_nth(1, Keep) =:= [var, Cnm]) of
                        true ->
                            case (xa_air_opt_loop_def_op(al_nth(1, Win), Fx) =:= "h.const") of
                                true ->
                                    case (xa_air_opt_loop_def_args(al_nth(1, Win), Fx) =:= [['imm-nil']]) of
                                        true ->
                                            case al_truthy(xa_air_opt_licm_var_p(Pc)) of
                                                true ->
                                                    case (xa_air_opt_loop_def_op(Pacc, Fx) =:= "l.load") of
                                                        true ->
                                                            case (xa_list_len(La) =:= 3) of
                                                                true ->
                                                                    case al_pairp(al_nth(0, La)) of
                                                                        true ->
                                                                            case (al_car(al_nth(0, La)) =:= 'imm-type') of
                                                                                true ->
                                                                                    case (al_str(al_nth(1, al_nth(0, La))) =:= "f64") of
                                                                                        true ->
                                                                                            case (al_nth(1, La) =:= Pc) of
                                                                                                true ->
                                                                                                    case (xa_air_opt_loop_imm(al_nth(2, La)) =:= 3) of
                                                                                                        true ->
                                                                                                            xa_air_opt_lv_fmm_rebox_p(Cnm, al_nth(0, al_nth(Aidx, Hps)), Iv, Fx);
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
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when the loop exit E (the guard's exit edge, passing no values) is `(br (l.eq (l.val.bits C) 7) N R)` with R
%% `(ret C)` and N returning a fresh box of accumulator `anm`, and the cache C (header parameter `cnm`) has no use in
%% the function besides E, R and the keeping latch edge, so the result is the same `f64` whether C is nil or the box.
xa_air_opt_lv_fmm_rebox_p(Cnm, Anm, Iv, Fx) ->
    Blocks = al_at(Fx, 0),
    Blkidx = al_at(Fx, 1),
    Eref = al_at(Iv, 7),
    Eb = maps:get(al_nth(1, Eref), Blkidx, nil),
    Eblk = case is_number(Eb) of
        true -> al_at(Blocks, Eb);
        false -> nil
    end,
    Ins = case (Eblk =:= nil orelse Eblk =:= []) of
        true -> nil;
        false -> xa_air_blk_insts(Eblk)
    end,
    Eterm = case (Eblk =:= nil orelse Eblk =:= []) of
        true -> nil;
        false -> xa_air_blk_term(Eblk)
    end,
    Ta = case (Eterm =:= nil orelse Eterm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Eterm)
    end,
    Cv = [var, Cnm],
    case (not (Eblk =:= nil orelse Eblk =:= [])) of
        true ->
            case al_null(al_nth(2, Eref)) of
                true ->
                    case al_null(xa_air_blk_params(Eblk)) of
                        true ->
                            case (al_len(Ins) =:= 2) of
                                true ->
                                    case (xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Ins, 0))) =:= "l.val.bits") of
                                        true ->
                                            case (xa_air_inst_args(al_at(Ins, 0)) =:= [Cv]) of
                                                true ->
                                                    case (xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Ins, 1))) =:= "l.eq") of
                                                        true ->
                                                            case (xa_air_inst_args(al_at(Ins, 1)) =:= [[var, al_nth(0, al_car(xa_air_inst_dsts(al_at(Ins, 0))))], ['imm-i', 7]]) of
                                                                true ->
                                                                    case (xa_air_opt_licm_opstr(xa_air_term_op(Eterm)) =:= "br") of
                                                                        true ->
                                                                            case (xa_list_len(Ta) =:= 3) of
                                                                                true ->
                                                                                    case (al_nth(0, Ta) =:= [var, al_nth(0, al_car(xa_air_inst_dsts(al_at(Ins, 1))))]) of
                                                                                        true ->
                                                                                            case al_truthy(xa_air_opt_loop_ref_p(al_nth(1, Ta))) of
                                                                                                true ->
                                                                                                    case al_truthy(xa_air_opt_loop_ref_p(al_nth(2, Ta))) of
                                                                                                        true ->
                                                                                                            case al_null(al_nth(2, al_nth(1, Ta))) of
                                                                                                                true ->
                                                                                                                    case al_null(al_nth(2, al_nth(2, Ta))) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xa_air_opt_lv_ret_blk_p(maps:get(al_nth(1, al_nth(2, Ta)), Blkidx, nil), Cv, Blocks)) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xa_air_opt_lv_box_blk_p(maps:get(al_nth(1, al_nth(1, Ta)), Blkidx, nil), Anm, Blocks)) of
                                                                                                                                        true ->
                                                                                                                                            (xa_air_opt_lv_var_uses(Blocks, 0, al_len(Blocks), Cv, 0) =:= 3);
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
    end.

%% True when block id `bid` has no parameters or instructions and ends in `(ret v)` with `v` the operand `cv`.
xa_air_opt_lv_ret_blk_p(Bid, Cv, Blocks) ->
    Blk = case is_number(Bid) of
        true -> al_at(Blocks, Bid);
        false -> nil
    end,
    Term = case (Blk =:= nil orelse Blk =:= []) of
        true -> nil;
        false -> xa_air_blk_term(Blk)
    end,
    ((not (Term =:= nil orelse Term =:= [])) andalso
        al_null(xa_air_blk_params(Blk)) andalso
        (al_len(xa_air_blk_insts(Blk)) =:= 0) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "ret") andalso
        (xa_air_term_args(Term) =:= [Cv])).

%% True when block id `bid` has no parameters and is exactly `p = alloc; store f64 p+8 <- anm; b = tag p 5; ret b`,
%% the re-boxing of accumulator `anm`.
xa_air_opt_lv_box_blk_p(Bid, Anm, Blocks) ->
    Blk = case is_number(Bid) of
        true -> al_at(Blocks, Bid);
        false -> nil
    end,
    Ins = case (Blk =:= nil orelse Blk =:= []) of
        true -> nil;
        false -> xa_air_blk_insts(Blk)
    end,
    Term = case (Blk =:= nil orelse Blk =:= []) of
        true -> nil;
        false -> xa_air_blk_term(Blk)
    end,
    P = case ((not (Ins =:= nil orelse Ins =:= [])) andalso (al_len(Ins) =:= 3)) of
        true -> [var, al_nth(0, al_car(xa_air_inst_dsts(al_at(Ins, 0))))];
        false -> nil
    end,
    Sa = case (P =:= nil orelse P =:= []) of
        true -> nil;
        false -> xa_air_inst_args(al_at(Ins, 1))
    end,
    ((not (P =:= nil orelse P =:= [])) andalso
        (not (Term =:= nil orelse Term =:= [])) andalso
        al_null(xa_air_blk_params(Blk)) andalso
        (xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Ins, 0))) =:= "l.alloc") andalso
        (xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Ins, 1))) =:= "l.store") andalso
        (xa_list_len(Sa) =:= 4) andalso
        al_pairp(al_nth(0, Sa)) andalso
        (al_str(al_nth(1, al_nth(0, Sa))) =:= "f64") andalso
        (al_nth(1, Sa) =:= P) andalso
        (xa_air_opt_loop_imm(al_nth(2, Sa)) =:= 8) andalso
        (al_nth(3, Sa) =:= [var, Anm]) andalso
        (xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Ins, 2))) =:= "l.tag") andalso
        (xa_air_inst_args(al_at(Ins, 2)) =:= [P, ['imm-i', 5]]) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "ret") andalso
        (xa_air_term_args(Term) =:= [[var, al_nth(0, al_car(xa_air_inst_dsts(al_at(Ins, 2))))]])).

%% Number of operands equal to `cv` in the instructions and terminators (edge arguments included) of blocks b..nb-1.
% -spec xa_air_opt_lv_var_uses(any(), integer(), integer(), any(), integer()) -> any().
xa_air_opt_lv_var_uses(Blocks, B, Nb, Cv, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            xa_air_opt_lv_var_uses(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Cv,
                xa_air_opt_lv_term_uses(
                    case (Term =:= nil orelse Term =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Term)
                    end,
                    Cv,
                    xa_air_opt_lv_inst_uses(Insts, 0, al_len(Insts), Cv, Acc)
                )
            )
    end.

%% Adds the operands equal to `cv` in the arguments.
% -spec xa_air_opt_lv_inst_uses(any(), integer(), integer(), any(), integer()) -> any().
xa_air_opt_lv_inst_uses(Insts, I, N, Cv, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_opt_lv_inst_uses(
                Insts,
                al_wrap((I + 1)),
                N,
                Cv,
                xa_air_opt_lv_flat_uses(xa_air_inst_args(al_at(Insts, I)), Cv, Acc)
            )
    end.

%% Adds the terminator operands equal to `cv` to a count, edge arguments of block references and switch arms included.
% -spec xa_air_opt_lv_term_uses(any(), any(), integer()) -> any().
xa_air_opt_lv_term_uses(As, Cv, Acc) ->
    case (As =:= nil orelse As =:= []) of
        true -> Acc;
        false -> case al_truthy(xa_air_opt_loop_ref_p(al_car(As))) of
            true -> xa_air_opt_lv_term_uses(al_cdr(As), Cv, xa_air_opt_lv_flat_uses(al_nth(2, al_car(As)), Cv, Acc));
            false -> case (al_pairp(al_car(As)) andalso
                (al_car(al_car(As)) =:= 'sw-arm') andalso
                al_truthy(xa_air_opt_loop_ref_p(al_nth(2, al_car(As))))) of
                true -> xa_air_opt_lv_term_uses(
                    al_cdr(As),
                    Cv,
                    xa_air_opt_lv_flat_uses(al_nth(2, al_nth(2, al_car(As))), Cv, Acc)
                );
                false -> xa_air_opt_lv_term_uses(
                    al_cdr(As),
                    Cv,
                    case (al_car(As) =:= Cv) of
                        true -> al_wrap((Acc + 1));
                        false -> Acc
                    end
                )
            end
        end
    end.

%% Adds the elements of the flat operand list `as` equal to `cv` to a count.
% -spec xa_air_opt_lv_flat_uses(any(), any(), integer()) -> any().
xa_air_opt_lv_flat_uses(As, Cv, Acc) ->
    case (As =:= nil orelse As =:= []) of
        true -> Acc;
        false -> case (al_car(As) =:= Cv) of
            true -> xa_air_opt_lv_flat_uses(al_cdr(As), Cv, al_wrap((Acc + 1)));
            false -> xa_air_opt_lv_flat_uses(al_cdr(As), Cv, Acc)
        end
    end.

%% Materialize & length-check each unique source vector of `items` into `smap` (`(str src) -> msrc`): `(list smap conds ms)` or nil.
% local
xa_air_opt_lv_fmm_srcs(Items, Hi, Lp, Fx, Am, Smap, Conds, Ms) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> [Smap, Conds, Ms];
        false ->
            Src = al_nth(1, al_car(Items)),
            K = al_str(Src),
            case maps:is_key(K, Smap) of
                true -> xa_air_opt_lv_fmm_srcs(al_cdr(Items), Hi, Lp, Fx, Am, Smap, Conds, Ms);
                false ->
                    Msrc = xa_air_opt_loop_mat(Src, Lp, Fx, Am, Ms, 0),
                    case (Msrc =:= nil orelse Msrc =:= []) of
                        true -> nil;
                        false ->
                            Cl = xa_air_opt_lv_chk_len(al_car(Msrc), 3, Hi, al_cdr(Msrc), Fx),
                            xa_air_opt_lv_fmm_srcs(
                                al_cdr(Items),
                                Hi,
                                Lp,
                                Fx,
                                Am,
                                al_put(Smap, K, al_car(Msrc)),
                                al_cons(al_car(Cl), Conds),
                                al_cdr(Cl)
                            )
                    end
            end
    end.

%% Broadcast initial accumulators for `items` (with exact-`f32` guard when `f32-p`): `(list vinits conds ms)`.
% local
xa_air_opt_lv_fmm_inits(Items, Dps, F32P, Vty, Fx, Vinits, Conds, Ms) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> [lists:reverse(Vinits), Conds, Ms];
        false ->
            A0 = al_nth(al_nth(2, al_car(Items)), Dps),
            case al_truthy(F32P) of
                true ->
                    Sf = xa_air_opt_loop_emit(Ms, "lv_sf", "f32", "l.cvt.f32.f64", [A0], Fx),
                    Sb = xa_air_opt_loop_emit(al_cdr(Sf), "lv_sb", "f64", "l.cvt.f64.f32", [al_car(Sf)], Fx),
                    Ce = xa_air_opt_loop_emit(al_cdr(Sb), "lv_se", "b1", "l.fcmp", [['imm-sym', "oeq"], al_car(Sb), A0], Fx),
                    Va = xa_air_opt_loop_emit(al_cdr(Ce), "lv_vi", Vty, "v.broadcast", [['imm-type', Vty], al_car(Sf)], Fx),
                    xa_air_opt_lv_fmm_inits(
                        al_cdr(Items),
                        Dps,
                        F32P,
                        Vty,
                        Fx,
                        al_cons(al_car(Va), Vinits),
                        al_cons(al_car(Ce), Conds),
                        al_cdr(Va)
                    );
                false ->
                    Va_1 = xa_air_opt_loop_emit(Ms, "lv_vi", Vty, "v.broadcast", [['imm-type', Vty], A0], Fx),
                    xa_air_opt_lv_fmm_inits(
                        al_cdr(Items),
                        Dps,
                        F32P,
                        Vty,
                        Fx,
                        al_cons(al_car(Va_1), Vinits),
                        Conds,
                        al_cdr(Va_1)
                    )
            end
    end.

%% Allocate fresh `(name vty)` params for `items`: `(eps . taken)`.
% local
xa_air_opt_lv_fmm_eps(Items, Vty, Fx, Taken, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> al_cons(lists:reverse(Acc), Taken);
        false ->
            Nm = xa_air_opt_licm_fresh("lv_va", "_", 0, al_at(Fx, 2), Taken),
            xa_air_opt_lv_fmm_eps(al_cdr(Items), Vty, Fx, al_put(Taken, Nm, true), al_cons([Nm, Vty], Acc))
    end.

%% Emits the 2-wide `v2f64` or 4-wide `v4f32` `min`/`max` reduction loop for 1..4 accumulators with D1 trip filter and exact exit guard.
xa_air_opt_lv_emit_flt_mm(Fn, Fx, Lp, Iv, Spec) ->
    Ety = al_at(Spec, 0),
    Items = al_at(Spec, 1),
    StepK = al_at(Spec, 3),
    F32P = (Ety =:= "f32"),
    Lanes = case al_truthy(F32P) of
        true -> 4;
        false -> 2
    end,
    Vty = [vec, Ety, Lanes],
    Dk = xa_air_opt_loop_disp(Lp, Fx, #{}),
    Am = al_at(Dk, 2),
    Pr = xa_air_opt_lv_pre_range(Lp, Iv, Fx, Dk, StepK),
    Unit = case al_truthy(al_at(Iv, 2)) of
        true -> 8;
        false -> 1
    end,
    MinD = al_wrap((8 * Unit)),
    B0 = case (Pr =:= nil orelse Pr =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_b0(Iv, Dk, al_at(Pr, 4), Fx)
    end,
    Mt = case (B0 =:= nil orelse B0 =:= []) of
        true -> nil;
        false ->
            xa_air_opt_loop_emit2(
                al_cdr(B0),
                "lv_mt",
                "i64",
                "lv_mo",
                "b1",
                "l.sub.ovf",
                [al_at(Pr, 2), ['imm-i', MinD]],
                Fx
            )
    end,
    Mc = case (Mt =:= nil orelse Mt =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_emit(al_nth(2, Mt), "lv_mc", "b1", "l.le", [al_car(B0), al_nth(0, Mt)], Fx)
    end,
    Nf = case (Mc =:= nil orelse Mc =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_u_noflags([al_nth(1, Mt)], al_cdr(Mc), Fx, al_cons(al_car(Mc), al_at(Pr, 0)))
    end,
    Sr = case (Nf =:= nil orelse Nf =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_fmm_srcs(Items, al_at(Pr, 3), Lp, Fx, Am, #{}, al_car(Nf), al_cdr(Nf))
    end,
    case (Sr =:= nil orelse Sr =:= []) of
        true -> nil;
        false ->
            Dps = xa_air_opt_loop_param_vars(al_at(Dk, 1), nil),
            Prep = xa_air_opt_lv_fmm_inits(Items, Dps, F32P, Vty, Fx, nil, al_nth(1, Sr), al_nth(2, Sr)),
            All = xa_air_opt_loop_all(al_nth(1, Prep), al_nth(2, Prep), Fx),
            Tk0 = al_at(al_cdr(All), 1),
            VbNm = xa_air_opt_loop_fresh_blk(al_at(Lp, 5), "_vb", 0, al_at(Fx, 1), Tk0),
            VeNm = xa_air_opt_loop_fresh_blk(al_at(Lp, 5), "_ve", 0, al_at(Fx, 1), al_put(Tk0, VbNm, true)),
            Epr = xa_air_opt_lv_fmm_eps(Items, Vty, Fx, al_put(al_put(Tk0, VbNm, true), VeNm, true), nil),
            Vh = xa_air_opt_lv_mk_vhdr(Lp, Iv, Fx, al_at(Pr, 1), al_car(Epr), VbNm, VeNm, al_cdr(Epr)),
            Vbody = xa_air_opt_lv_flt_mm_body(
                VbNm,
                al_nth(1, Vh),
                al_nth(2, Vh),
                al_nth(3, Vh),
                al_nth(4, Vh),
                al_nth(0, Sr),
                Iv,
                Spec,
                Vty,
                Lanes,
                Fx,
                al_nth(5, Vh)
            ),
            Vexit = xa_air_opt_lv_flt_mm_exit(VeNm, Lp, Dps, Spec, Vty, Fx, al_cdr(Vbody)),
            Dterm = xa_air_mk_term(
                "br",
                [al_car(All), ['blk-ref', al_nth(1, Vh), (Dps ++ al_nth(0, Prep))], ['blk-ref', al_at(Lp, 5), Dps]],
                nil,
                nil
            ),
            Dblk = xa_air_opt_loop_disp_blk(Dk, al_cdr(All), Dterm),
            al_cons(xa_air_opt_loop_assemble(Fn, Fx, Lp, #{}, [Dblk, al_nth(0, Vh), al_car(Vbody), Vexit], al_at(Dk, 0)), al_nth(1, Vh))
    end.

%% Emit shared `v.load`s and element-first `v.min`/`v.max` updates for `items`: `(new-vas . ms)`.
% local
xa_air_opt_lv_fmm_steps(Items, Evars, Smap, Off, Vty, Ms, Fx, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> al_cons(lists:reverse(Acc), Ms);
        false ->
            It = al_car(Items),
            K = al_str(al_nth(1, It)),
            Ld = case maps:is_key(K, al_at(Ms, 2)) of
                true -> al_cons(maps:get(K, al_at(Ms, 2), nil), Ms);
                false ->
                    R = xa_air_opt_loop_emit(
                        Ms,
                        "lv_ld",
                        Vty,
                        "v.load",
                        [['imm-type', Vty], maps:get(K, Smap, nil), Off],
                        Fx
                    ),
                    al_cons(al_car(R), al_vec([al_at(al_cdr(R), 0), al_at(al_cdr(R), 1), al_put(al_at(al_cdr(R), 2), K, al_car(R))]))
            end,
            Va2 = xa_air_opt_loop_emit(al_cdr(Ld), "lv_va", Vty, al_nth(0, It), [al_car(Ld), al_car(Evars)], Fx),
            xa_air_opt_lv_fmm_steps(
                al_cdr(Items),
                al_cdr(Evars),
                Smap,
                Off,
                Vty,
                al_cdr(Va2),
                Fx,
                al_cons(al_car(Va2), Acc)
            )
    end.

%% Builds the element-first `f32`/`f64` `min`/`max` reduction loop body for 1..4 accumulators: returns `(blk . taken)`.
% -spec xa_air_opt_lv_flt_mm_body(any(), any(), any(), any(), any(), any(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_opt_lv_flt_mm_body(VbNm, VhNm, Hvars, Evars, Xv, Smap, Iv, Spec, Vty, Lanes, Fx, Taken) ->
    Sc = case (Lanes =:= 4) of
        true -> 4;
        false -> 8
    end,
    Ms0 = xa_air_opt_loop_ms(Taken),
    Off = xa_air_opt_lv_byte_off(Xv, Iv, Sc, 11, Ms0, Fx),
    St = xa_air_opt_lv_fmm_steps(al_at(Spec, 1), Evars, Smap, al_car(Off), Vty, al_cdr(Off), Fx, nil),
    In = xa_air_opt_lv_step_iv(Xv, Iv, al_at(Spec, 3), al_cdr(St), Fx),
    Args1 = xa_air_opt_lv_set_nth(Hvars, al_at(Iv, 0), al_car(In), 0, nil),
    Blk = xa_air_mk_blk(
        -1,
        VbNm,
        nil,
        xa_air_list_to_vec(lists:reverse(al_at(al_cdr(In), 0))),
        xa_air_opt_loop_jump(['blk-ref', VhNm, (Args1 ++ al_car(St))]),
        nil
    ),
    al_cons(Blk, al_at(al_cdr(In), 1)).

%% Extracts lane `k` of `vop` (`f64` or `f32` widened to `f64`) and combines element-first with `acc` via `l.fmin`/`l.fmax`.
% -spec xa_air_opt_lv_flt_mm_lane(any(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_flt_mm_lane(Vop, K, F32P, Sop, Acc, Ms, Fx) ->
    E0 = xa_air_opt_loop_emit(
        Ms,
        "lv_el",
        case al_truthy(F32P) of
            true -> "f32";
            false -> "f64"
        end,
        "v.extract",
        [
            [
                'imm-type',
                case al_truthy(F32P) of
                    true -> "f32";
                    false -> "f64"
                end
            ],
            Vop,
            ['imm-i', K]
        ],
        Fx
    ),
    Ef = case al_truthy(F32P) of
        true -> xa_air_opt_loop_emit(al_cdr(E0), "lv_ew", "f64", "l.cvt.f64.f32", [al_car(E0)], Fx);
        false -> E0
    end,
    xa_air_opt_loop_emit(al_cdr(Ef), "lv_rd", "f64", Sop, [al_car(Ef), Acc], Fx).

%% Horizontally reduce each accumulator in `items` and collect reduced float results `rfs`: `(list hvs rfs ms)`.
% local
xa_air_opt_lv_fmm_ex_all(Items, Evars, F32P, Hvs, Rfs, Ms, Fx) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> [Hvs, Rfs, Ms];
        false ->
            It = al_car(Items),
            Sop = case (al_nth(0, It) =:= "v.min") of
                true -> "l.fmin";
                false -> "l.fmax"
            end,
            Aidx = al_nth(2, It),
            Vop = al_car(Evars),
            R0 = xa_air_opt_lv_flt_mm_lane(Vop, 0, F32P, Sop, al_nth(Aidx, Hvs), Ms, Fx),
            R1 = xa_air_opt_lv_flt_mm_lane(Vop, 1, F32P, Sop, al_car(R0), al_cdr(R0), Fx),
            Rf = case al_truthy(F32P) of
                true ->
                    R2 = xa_air_opt_lv_flt_mm_lane(Vop, 2, true, Sop, al_car(R1), al_cdr(R1), Fx),
                    xa_air_opt_lv_flt_mm_lane(Vop, 3, true, Sop, al_car(R2), al_cdr(R2), Fx);
                false -> R1
            end,
            xa_air_opt_lv_fmm_ex_all(
                al_cdr(Items),
                al_cdr(Evars),
                F32P,
                xa_air_opt_lv_set_nth(Hvs, Aidx, al_car(Rf), 0, nil),
                al_cons(al_car(Rf), Rfs),
                al_cdr(Rf),
                Fx
            )
    end.

%% For each `(cidx . uidx)` pair in `cprs`, keep entry cache box when `uidx` is bit-identical to entry, else `nl`: `(hvs . ms)`.
% local
xa_air_opt_lv_fmm_upd_cs(Cprs, Hvs0, Hvs1, Nl, Ms, Fx) ->
    case (Cprs =:= nil orelse Cprs =:= []) of
        true -> al_cons(Hvs1, Ms);
        false ->
            Ci = al_car(al_car(Cprs)),
            Ui = al_cdr(al_car(Cprs)),
            B0 = xa_air_opt_loop_emit(Ms, "lv_c0", "i64", "l.bitcast", [['imm-type', "i64"], al_nth(Ui, Hvs0)], Fx),
            B1 = xa_air_opt_loop_emit(
                al_cdr(B0),
                "lv_c1",
                "i64",
                "l.bitcast",
                [['imm-type', "i64"], al_nth(Ui, Hvs1)],
                Fx
            ),
            Eq = xa_air_opt_loop_emit(al_cdr(B1), "lv_ce", "b1", "l.eq", [al_car(B0), al_car(B1)], Fx),
            Sv = xa_air_opt_loop_emit(al_cdr(Eq), "lv_cs", "val", "l.select", [al_car(Eq), al_nth(Ci, Hvs0), Nl], Fx),
            xa_air_opt_lv_fmm_upd_cs(
                al_cdr(Cprs),
                Hvs0,
                xa_air_opt_lv_set_nth(Hvs1, Ci, al_car(Sv), 0, nil),
                Nl,
                al_cdr(Sv),
                Fx
            )
    end.

%% Builds the `f32`/`f64` `min`/`max` horizontal reduction + signed-zero fallback exit block for 1..4 accumulators.
xa_air_opt_lv_flt_mm_exit(VeNm, Lp, Dps, Spec, Vty, Fx, Taken) ->
    F32P = (al_at(Spec, 0) =:= "f32"),
    Items = al_at(Spec, 1),
    Cprs = al_at(Spec, 2),
    Hps = xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))),
    R = xa_air_opt_loop_name_vals(Hps, Fx, #{}, Taken),
    Eps0 = xa_air_opt_loop_ren_params(Hps, al_car(R), nil),
    Hvs = xa_air_opt_loop_param_vars(Eps0, nil),
    Epr = xa_air_opt_lv_fmm_eps(Items, Vty, Fx, al_cdr(R), nil),
    Ex = xa_air_opt_lv_fmm_ex_all(
        Items,
        xa_air_opt_loop_param_vars(al_car(Epr), nil),
        F32P,
        Hvs,
        nil,
        xa_air_opt_loop_ms(al_cdr(Epr)),
        Fx
    ),
    Cnil = case (is_list(Cprs) andalso Cprs =/= []) of
        true -> xa_air_opt_loop_emit(al_nth(2, Ex), "lv_nl", "val", "h.const", [['imm-nil']], Fx);
        false -> al_cons(nil, al_nth(2, Ex))
    end,
    Cu = case (is_list(Cprs) andalso Cprs =/= []) of
        true -> xa_air_opt_lv_fmm_upd_cs(Cprs, Hvs, al_nth(0, Ex), al_car(Cnil), al_cdr(Cnil), Fx);
        false -> al_cons(al_nth(0, Ex), al_cdr(Cnil))
    end,
    Cz = case al_null(al_cdr(al_nth(1, Ex))) of
        true ->
            xa_air_opt_loop_emit(
                al_cdr(Cu),
                "lv_cz",
                "b1",
                "l.fcmp",
                [['imm-sym', "oeq"], al_car(al_nth(1, Ex)), ['imm-f', "0.0"]],
                Fx
            );
        false ->
            Zs = xa_air_opt_lv_fmm_cz_all(al_nth(1, Ex), nil, al_cdr(Cu), Fx),
            O = xa_air_opt_loop_fold("l.or", al_car(Zs), al_cdr(Zs), Fx),
            xa_air_opt_loop_emit(al_cdr(O), "lv_az", "b1", "l.ne", [al_car(O), ['imm-i', 0]], Fx)
    end,
    xa_air_mk_blk(
        -1,
        VeNm,
        (Eps0 ++ al_car(Epr)),
        xa_air_list_to_vec(lists:reverse(al_at(al_cdr(Cz), 0))),
        xa_air_mk_term(
            "br",
            [al_car(Cz), ['blk-ref', al_at(Lp, 5), Dps], ['blk-ref', al_at(Lp, 5), al_car(Cu)]],
            nil,
            nil
        ),
        nil
    ).

%% Emit `(l.fcmp (sym oeq) rf 0.0)` for every reduced float value in `rfs`: `(czs . ms)`.
% local
xa_air_opt_lv_fmm_cz_all(Rfs, Acc, Ms, Fx) ->
    case (Rfs =:= nil orelse Rfs =:= []) of
        true -> al_cons(Acc, Ms);
        false ->
            Cz = xa_air_opt_loop_emit(
                Ms,
                "lv_cz",
                "b1",
                "l.fcmp",
                [['imm-sym', "oeq"], al_car(Rfs), ['imm-f', "0.0"]],
                Fx
            ),
            xa_air_opt_lv_fmm_cz_all(al_cdr(Rfs), al_cons(al_car(Cz), Acc), al_cdr(Cz), Fx)
    end.

%% Whether operand c is the compare-side form of phi argument arg: c itself (float diamonds), `(l.val.bits arg)`, the
%% word of `(l.fix.word c)`, or the tagged immediate `8k` of a forwarded fixnum constant `('kconst k)`.
xa_air_opt_lv_mmt_same_p(Arg, C, Fx) ->
    case ((is_list(Arg) andalso Arg =/= []) andalso (al_car(Arg) =:= kconst)) of
        true -> (C =:= ['imm-i', (8 * al_nth(1, Arg))]);
        false -> case (Arg =:= C) of
            true -> true;
            false -> case ((xa_air_opt_loop_def_op(C, Fx) =:= "l.val.bits") andalso
                (al_car(xa_air_opt_loop_def_args(C, Fx)) =:= Arg)) of
                true -> true;
                false -> ((xa_air_opt_loop_def_op(Arg, Fx) =:= "l.fix.word") andalso
                    (al_car(xa_air_opt_loop_def_args(Arg, Fx)) =:= C))
            end
        end
    end.

%% The compare operand (c0 or c1) standing for phi argument arg, or nil.
xa_air_opt_lv_mmt_corr(Arg, C0, C1, Fx) ->
    case al_truthy(xa_air_opt_lv_mmt_same_p(Arg, C0, Fx)) of
        true -> C0;
        false -> case al_truthy(xa_air_opt_lv_mmt_same_p(Arg, C1, Fx)) of
            true -> C1;
            false -> nil
        end
    end.

%% Loop blocks among bids whose terminator references block name jn.
xa_air_opt_lv_mmt_preds(Bids, Blocks, Jn, Acc) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Acc;
        false ->
            Blk = al_at(Blocks, al_car(Bids)),
            xa_air_opt_lv_mmt_preds(
                al_cdr(Bids),
                Blocks,
                Jn,
                case al_truthy(xa_air_opt_lv_mmt_ref_p(xa_air_opt_loop_blk_refs(Blk), Jn)) of
                    true -> al_cons(Blk, Acc);
                    false -> Acc
                end
            )
    end.

%% Whether any block reference in refs targets block name jn.
xa_air_opt_lv_mmt_ref_p(Refs, Jn) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> nil;
        false -> case (al_nth(1, al_car(Refs)) =:= Jn) of
            true -> true;
            false -> xa_air_opt_lv_mmt_ref_p(al_cdr(Refs), Jn)
        end
    end.

%% Phi argument that branch target ref delivers to join jn: its one argument when ref targets jn, `('kconst k)` when
%% it targets a forwarding block holding only `(h.const (i k))` and a jump to jn with that value, else nil.
xa_air_opt_lv_mmt_edge_arg(Ref, Jn, Fx) ->
    case (al_nth(1, Ref) =:= Jn) of
        true ->
            case (xa_list_len(al_nth(2, Ref)) =:= 1) of
                true -> al_car(al_nth(2, Ref));
                false -> nil
            end;
        false ->
            Eb = maps:get(al_nth(1, Ref), al_at(Fx, 1), nil),
            Blk = case (is_number(Eb) andalso al_null(al_nth(2, Ref))) of
                true -> al_at(al_at(Fx, 0), Eb);
                false -> nil
            end,
            Ins = case ((not (Blk =:= nil orelse Blk =:= [])) andalso (al_len(xa_air_blk_insts(Blk)) =:= 1)) of
                true -> al_at(xa_air_blk_insts(Blk), 0);
                false -> nil
            end,
            Term = case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false -> xa_air_blk_term(Blk)
            end,
            Ja = case ((not (Term =:= nil orelse Term =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "jump")) of
                true -> al_car(xa_air_term_args(Term));
                false -> nil
            end,
            Ia = case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false -> xa_air_inst_args(Ins)
            end,
            Dn = case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false -> xa_air_inst_dsts(Ins)
            end,
            case ((not (Ja =:= nil orelse Ja =:= [])) andalso
                (al_nth(1, Ja) =:= Jn) andalso
                (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "h.const") andalso
                (xa_list_len(Dn) =:= 1) andalso
                (al_nth(2, Ja) =:= [[var, al_nth(0, al_car(Dn))]]) andalso
                (xa_list_len(Ia) =:= 1) andalso
                (al_car(al_car(Ia)) =:= 'imm-i') andalso
                is_number(al_nth(1, al_car(Ia))) andalso
                (al_nth(1, al_car(Ia)) < 1073741824) andalso
                (al_nth(1, al_car(Ia)) > -1073741824)) of
                true -> [kconst, al_nth(1, al_car(Ia))];
                false -> nil
            end
    end.

%% Compare `(cop c0 c1)` of branch condition operand c (integer compares, or `l.fcmp` with its `olt`/`ogt` predicate).
xa_air_opt_lv_mmt_cmp(C, Fx) ->
    Op = xa_air_opt_loop_def_op(C, Fx),
    Ca = xa_air_opt_loop_def_args(C, Fx),
    case ((Op =:= "l.fcmp") andalso (xa_list_len(Ca) =:= 3) andalso (al_car(al_car(Ca)) =:= 'imm-sym')) of
        true -> Pr = string:lowercase(al_str(al_nth(1, al_car(Ca)))),
        [
            case (Pr =:= "<") of
                true -> "olt";
                false -> case (Pr =:= ">") of
                    true -> "ogt";
                    false -> Pr
                end
            end,
            al_nth(1, Ca),
            al_nth(2, Ca)
        ];
        false -> case (is_list(Op) andalso (xa_list_len(Ca) =:= 2)) of
            true -> [Op, al_nth(0, Ca), al_nth(1, Ca)];
            false -> nil
        end
    end.

%% The `(cop c0 c1 t-arg f-arg)` of join block jn (one parameter) whose loop predecessors are one block ending in `(br
%% (cmp c0 c1) T F)` (T, F reaching jn directly or through a constant forwarding block), or nil.
xa_air_opt_lv_mmt_dmd(Jn, Lp, Fx) ->
    Blocks = al_at(Fx, 0),
    Jb = maps:get(Jn, al_at(Fx, 1), nil),
    Ps = xa_air_opt_lv_mmt_preds(al_at(Lp, 2), Blocks, Jn, nil),
    Br = case (not (is_number(Jb) andalso (xa_list_len(xa_air_blk_params(al_at(Blocks, Jb))) =:= 1))) of
        true -> nil;
        false -> case (xa_list_len(Ps) =:= 1) of
            true -> al_car(Ps);
            false -> case (xa_list_len(Ps) =:= 2) of
                true -> case (xa_air_opt_licm_opstr(xa_air_term_op(xa_air_blk_term(al_car(Ps)))) =:= "br") of
                    true -> al_car(Ps);
                    false -> al_nth(1, Ps)
                end;
                false -> nil
            end
        end
    end,
    Term = case (Br =:= nil orelse Br =:= []) of
        true -> nil;
        false -> xa_air_blk_term(Br)
    end,
    Ta = case ((not (Term =:= nil orelse Term =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "br")) of
        true -> xa_air_term_args(Term);
        false -> nil
    end,
    Cm = case (xa_list_len(Ta) =:= 3) of
        true -> xa_air_opt_lv_mmt_cmp(al_nth(0, Ta), Fx);
        false -> nil
    end,
    TArg = case (Cm =:= nil orelse Cm =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_mmt_edge_arg(al_nth(1, Ta), Jn, Fx)
    end,
    FArg = case (TArg =:= nil orelse TArg =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_mmt_edge_arg(al_nth(2, Ta), Jn, Fx)
    end,
    Fwd = al_wrap((2 - al_wrap((case (al_nth(1, al_nth(1, Ta)) =:= Jn) of
    true -> 1;
    false -> 0
end + case (al_nth(1, al_nth(2, Ta)) =:= Jn) of
    true -> 1;
    false -> 0
end)))),
    case ((not (FArg =:= nil orelse FArg =:= [])) andalso
        (Fwd < 2) andalso
        (xa_list_len(Ps) =:= al_wrap((1 + Fwd))) andalso
        ((Fwd =:= 0) orelse al_truthy(xa_air_opt_lv_mmt_fwd_ok_p(Ta, Jn, Lp, Fx)))) of
        true -> [al_nth(0, Cm), al_nth(1, Cm), al_nth(2, Cm), TArg, FArg];
        false -> nil
    end.

%% Whether every forwarding block of branch args ta (a target other than jn) has the branch block as its only loop
%% predecessor.
xa_air_opt_lv_mmt_fwd_ok_p(Ta, Jn, Lp, Fx) ->
    R1 = al_nth(1, Ta),
    R2 = al_nth(2, Ta),
    (((al_nth(1, R1) =:= Jn) orelse
            (xa_list_len(xa_air_opt_lv_mmt_preds(al_at(Lp, 2), al_at(Fx, 0), al_nth(1, R1), nil)) =:= 1)) andalso
        ((al_nth(1, R2) =:= Jn) orelse
            (xa_list_len(xa_air_opt_lv_mmt_preds(al_at(Lp, 2), al_at(Fx, 0), al_nth(1, R2), nil)) =:= 1))).

%% Resolves a float operand: `l.fmin`/`l.fmax`, or a diamond join on `olt`/`ogt` (`(T < F) ? T : F` is exactly `v.min
%% T F`), becomes `('mm vop A B)` (depth d left), else a float map leaf. An `f32` node needs a load or node first and
%% an (exact-f32, so non-NaN) scalar second, so no NaN lane is ever selected.
% -spec xa_air_opt_lv_mmt_flt(any(), any(), any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_lv_mmt_flt(A, Ety, Kind, Sc, D, Lp, Iv, Fx) ->
    Op = xa_air_opt_loop_def_op(A, Fx),
    MmP = ((Op =:= "l.fmin") orelse (Op =:= "l.fmax")),
    Hit = case ((D > 0) andalso (not al_truthy(MmP)) andalso al_truthy(xa_air_opt_licm_var_p(A))) of
        true -> xa_air_opt_lv_find_bparam(al_at(Lp, 2), al_at(Lp, 0), al_at(Fx, 0), al_nth(1, A));
        false -> nil
    end,
    Dm = case (Hit =:= nil orelse Hit =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_mmt_dmd(al_car(Hit), Lp, Fx)
    end,
    Dir = case ((Dm =:= nil orelse Dm =:= []) orelse
        (not al_truthy(xa_air_opt_licm_var_p(al_nth(3, Dm)))) orelse
        (al_nth(3, Dm) =:= al_nth(4, Dm))) of
        true -> nil;
        false ->
            xa_air_opt_lv_mm_dir(
                al_nth(0, Dm),
                al_nth(1, Dm),
                al_nth(2, Dm),
                al_nth(3, Dm),
                al_nth(4, Dm),
                true
            )
    end,
    Args = case ((D > 0) andalso al_truthy(MmP)) of
        true -> xa_air_opt_loop_def_args(A, Fx);
        false -> case (not (Dir =:= nil orelse Dir =:= [])) of
            true -> [al_nth(3, Dm), al_nth(4, Dm)];
            false -> nil
        end
    end,
    Vop = case (not (Dir =:= nil orelse Dir =:= [])) of
        true -> al_car(Dir);
        false -> case (Op =:= "l.fmin") of
            true -> "v.min";
            false -> "v.max"
        end
    end,
    case ((not (Hit =:= nil orelse Hit =:= [])) andalso (Dir =:= nil orelse Dir =:= [])) of
        true -> nil;
        false -> case (Args =:= nil orelse Args =:= []) of
            true -> xa_air_opt_lv_map_leaf(A, Ety, Kind, Sc, nil, Lp, Iv, Fx);
            false -> xa_air_opt_lv_mmt_flt_node(Vop, Args, Ety, Kind, Sc, D, Lp, Iv, Fx)
        end
    end.

%% `('mm vop A B)` over float operands args (resolved by xa-air-opt-lv-mmt-flt at depth d - 1, with the `f32`
%% load-or-node-first, scalar-second rule), or nil.
% -spec xa_air_opt_lv_mmt_flt_node(any(), any(), any(), any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_lv_mmt_flt_node(Vop, Args, Ety, Kind, Sc, D, Lp, Iv, Fx) ->
    Na = xa_air_opt_lv_mmt_flt(al_nth(0, Args), Ety, Kind, Sc, al_wrap((D - 1)), Lp, Iv, Fx),
    Nb = case (Na =:= nil orelse Na =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_mmt_flt(al_nth(1, Args), Ety, Kind, Sc, al_wrap((D - 1)), Lp, Iv, Fx)
    end,
    case ((Na =:= nil orelse Na =:= []) orelse (Nb =:= nil orelse Nb =:= [])) of
        true -> nil;
        false -> case ((Ety =:= "f32") andalso ((al_car(Na) =:= sc) orelse (not (al_car(Nb) =:= sc)))) of
            true -> nil;
            false -> [mm, Vop, Na, Nb]
        end
    end.

%% Leaves of min/max tree node tagged k ('vec or 'sc) in reverse left-to-right order, prepended to acc.
xa_air_opt_lv_mmt_leaves(Node, K, Acc) ->
    xa_air_opt_lv_mmt_leaves_stk([Node], K, Acc).

%% Explicit-stack walk of xa-air-opt-lv-mmt-leaves (left child popped first).
xa_air_opt_lv_mmt_leaves_stk(Stk, K, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case (al_car(al_car(Stk)) =:= mm) of
            true -> xa_air_opt_lv_mmt_leaves_stk(
                [al_nth(2, al_car(Stk)) | al_cons(al_nth(3, al_car(Stk)), al_cdr(Stk))],
                K,
                Acc
            );
            false -> case (al_car(al_car(Stk)) =:= K) of
                true -> xa_air_opt_lv_mmt_leaves_stk(al_cdr(Stk), K, al_cons(al_car(Stk), Acc));
                false -> xa_air_opt_lv_mmt_leaves_stk(al_cdr(Stk), K, Acc)
            end
        end
    end.

%% Recognizes a min/max tree map value (strips the `i32` store's `trunc`/`sar 3` and the `f32` store's conversion):
%% returns `('mmt tree)` for a depth 1..2 tree with at least one load and at most 3 scalars, or nil.
% -spec xa_air_opt_lv_mmt_expr(any(), any(), any(), integer(), any(), any(), any()) -> any().
xa_air_opt_lv_mmt_expr(Val, Ety, Kind, Sc, Lp, Iv, Fx) ->
    V1 = xa_air_opt_lv_follow_1pred(Val, Lp, Fx),
    CvP = (xa_air_opt_loop_def_op(V1, Fx) =:= "l.cvt.f32.f64"),
    V2 = case al_truthy(CvP) of
        true -> xa_air_opt_lv_follow_1pred(al_car(xa_air_opt_loop_def_args(V1, Fx)), Lp, Fx);
        false -> V1
    end,
    Tr = case (xa_air_opt_loop_def_op(V2, Fx) =:= "l.trunc") of
        true -> al_nth(1, xa_air_opt_loop_def_args(V2, Fx));
        false -> nil
    end,
    Tb = case ((not (Tr =:= nil orelse Tr =:= [])) andalso
        (xa_air_opt_loop_def_op(Tr, Fx) =:= "l.sar") andalso
        (al_nth(1, xa_air_opt_loop_def_args(Tr, Fx)) =:= ['imm-i', 3])) of
        true -> al_nth(0, xa_air_opt_loop_def_args(Tr, Fx));
        false -> nil
    end,
    Tree = case (Ety =:= "i32") of
        true -> case (not (Tb =:= nil orelse Tb =:= [])) of
            true -> xa_air_opt_lv_mmt_i32(Tb, 2, true, Lp, Iv, Fx);
            false -> case (not (Tr =:= nil orelse Tr =:= [])) of
                true -> xa_air_opt_lv_mmt_i32(Tr, 2, nil, Lp, Iv, Fx);
                false -> nil
            end
        end;
        false -> case (Ety =:= "f32") of
            true -> case al_truthy(CvP) of
                true -> xa_air_opt_lv_mmt_flt(V2, Ety, Kind, Sc, 2, Lp, Iv, Fx);
                false -> nil
            end;
            false -> case (Ety =:= "f64") of
                true -> xa_air_opt_lv_mmt_flt(V2, Ety, Kind, Sc, 2, Lp, Iv, Fx);
                false -> nil
            end
        end
    end,
    case ((is_list(Tree) andalso Tree =/= []) andalso
        (al_car(Tree) =:= mm) andalso
        al_pairp(xa_air_opt_lv_mmt_leaves(Tree, vec, nil)) andalso
        (xa_list_len(xa_air_opt_lv_mmt_leaves(Tree, sc, nil)) =< 3)) of
        true -> [mmt, Tree];
        false -> nil
    end.

%% Broadcasts the scalar leaves scs (with their `i32` range / exact-`f32` guards): returns `(vscs conds state)` or nil.
xa_air_opt_lv_mmt_bcast(Scs, Ety, Vty, Lp, Fx, Am, Conds, Ms, Acc) ->
    case (Scs =:= nil orelse Scs =:= []) of
        true -> [lists:reverse(Acc), Conds, Ms];
        false ->
            P = xa_air_opt_lv_map_prep_sc(Ety, Vty, [bin, "v.min", [vec, nil], al_car(Scs)], Lp, Fx, Am, Conds, Ms),
            case (P =:= nil orelse P =:= []) of
                true -> nil;
                false ->
                    xa_air_opt_lv_mmt_bcast(
                        al_cdr(Scs),
                        Ety,
                        Vty,
                        Lp,
                        Fx,
                        Am,
                        al_nth(1, P),
                        al_nth(2, P),
                        al_cons(al_nth(0, P), Acc)
                    )
            end
    end.

%% Emits tree node in the vector body (loads of `msrcs` and broadcasts `vscs` consumed in leaf order): returns `(list
%% vec-op msrcs vscs state)`.
xa_air_opt_lv_mmt_emit(Node, Vty, Msrcs, Vscs, Off, Ms, Fx) ->
    case (al_car(Node) =:= vec) of
        true -> L = xa_air_opt_loop_emit(Ms, "lv_la", Vty, "v.load", [['imm-type', Vty], al_car(Msrcs), Off], Fx),
        [al_car(L), al_cdr(Msrcs), Vscs, al_cdr(L)];
        false -> case (al_car(Node) =:= sc) of
            true -> [al_car(Vscs), Msrcs, al_cdr(Vscs), Ms];
            false -> xa_air_opt_lv_mmt_emit_mm(Node, Vty, Msrcs, Vscs, Off, Ms, Fx)
        end
    end.

%% Emits a `('mm vop A B)` node of xa-air-opt-lv-mmt-emit: A, then B, then `vop A B` in AIR operand order.
xa_air_opt_lv_mmt_emit_mm(Node, Vty, Msrcs, Vscs, Off, Ms, Fx) ->
    Ra = xa_air_opt_lv_mmt_emit(al_nth(2, Node), Vty, Msrcs, Vscs, Off, Ms, Fx),
    Rb = xa_air_opt_lv_mmt_emit(al_nth(3, Node), Vty, al_nth(1, Ra), al_nth(2, Ra), Off, al_nth(3, Ra), Fx),
    R = xa_air_opt_loop_emit(
        al_nth(3, Rb),
        "lv_vr",
        Vty,
        al_nth(1, Node),
        [al_nth(0, Ra), al_nth(0, Rb)],
        Fx
    ),
    [al_car(R), al_nth(1, Rb), al_nth(2, Rb), al_cdr(R)].

%% Builds the min/max tree map body block (loads, tree, `v.store`, IV step): returns `(blk . taken)`.
xa_air_opt_lv_mmt_body(VbNm, VhNm, Hvars, Xv, Mdst, Msrcs, Vscs, Iv, Spec, Vty, Fx, Taken) ->
    Ms0 = xa_air_opt_loop_ms(Taken),
    Off = xa_air_opt_lv_byte_off(Xv, Iv, al_at(Spec, 2), 11, Ms0, Fx),
    R = xa_air_opt_lv_mmt_emit(al_nth(1, al_at(Spec, 7)), Vty, Msrcs, Vscs, al_car(Off), al_cdr(Off), Fx),
    StIns = xa_air_mk_inst(nil, "v.store", [['imm-type', Vty], Mdst, al_car(Off), al_nth(0, R)], nil, nil, nil),
    Ms1 = al_vec([al_cons(StIns, al_at(al_nth(3, R), 0)), al_at(al_nth(3, R), 1), al_at(al_nth(3, R), 2)]),
    In = xa_air_opt_lv_step_iv(Xv, Iv, al_at(Spec, 3), Ms1, Fx),
    Blk = xa_air_mk_blk(
        -1,
        VbNm,
        nil,
        xa_air_list_to_vec(lists:reverse(al_at(al_cdr(In), 0))),
        xa_air_opt_loop_jump(['blk-ref', VhNm, xa_air_opt_lv_set_nth(Hvars, al_at(Iv, 0), al_car(In), 0, nil)]),
        nil
    ),
    al_cons(Blk, al_at(al_cdr(In), 1)).

%% Family 6 counterpart of xa-air-opt-lv-emit-map-build: broadcasts the tree's scalars, then builds `dblk`, `vhdr` and
%% the body (no exit block: the vector header leaves to the untouched scalar loop).
xa_air_opt_lv_emit_mmt_build(Fn, Fx, Lp, Iv, Spec, Dk, Pr, Mdst, Msrcs, Conds, Ms) ->
    Ety = al_at(Spec, 0),
    Vty = [vec, Ety, al_at(Spec, 3)],
    Bp = xa_air_opt_lv_mmt_bcast(
        lists:reverse(xa_air_opt_lv_mmt_leaves(al_nth(1, al_at(Spec, 7)), sc, nil)),
        Ety,
        Vty,
        Lp,
        Fx,
        al_at(Dk, 2),
        Conds,
        Ms,
        nil
    ),
    case (Bp =:= nil orelse Bp =:= []) of
        true -> nil;
        false ->
            All = xa_air_opt_loop_all(al_nth(1, Bp), al_nth(2, Bp), Fx),
            Tk0 = al_at(al_cdr(All), 1),
            VbNm = xa_air_opt_loop_fresh_blk(al_at(Lp, 5), "_vb", 0, al_at(Fx, 1), Tk0),
            Vh = xa_air_opt_lv_mk_vhdr(Lp, Iv, Fx, al_at(Pr, 1), nil, VbNm, nil, al_put(Tk0, VbNm, true)),
            Vbody = xa_air_opt_lv_mmt_body(
                VbNm,
                al_nth(1, Vh),
                al_nth(2, Vh),
                al_nth(4, Vh),
                Mdst,
                Msrcs,
                al_nth(0, Bp),
                Iv,
                Spec,
                Vty,
                Fx,
                al_nth(5, Vh)
            ),
            Dps = xa_air_opt_loop_param_vars(al_at(Dk, 1), nil),
            PwfIdx = al_at(Spec, 6),
            VhArgs = case (PwfIdx >= 0) of
                true -> xa_air_opt_lv_set_nth(Dps, PwfIdx, ['imm-i', 1], 0, nil);
                false -> Dps
            end,
            Dterm = xa_air_mk_term(
                "br",
                [al_car(All), ['blk-ref', al_nth(1, Vh), VhArgs], ['blk-ref', al_at(Lp, 5), Dps]],
                nil,
                nil
            ),
            al_cons(xa_air_opt_loop_assemble(
    Fn,
    Fx,
    Lp,
    #{},
    [xa_air_opt_loop_disp_blk(Dk, al_cdr(All), Dterm), al_nth(0, Vh), al_car(Vbody)],
    al_at(Dk, 0)
), al_nth(1, Vh))
    end.

%% True when every non-header successor of body blocks `bids` is either in `body` or a terminal `trap` block.
xa_air_opt_lv_closed_or_trap_p(Bids, H, Body, Blocks, Blkidx) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> true;
        false -> case (al_car(Bids) =:= H) of
            true -> xa_air_opt_lv_closed_or_trap_p(al_cdr(Bids), H, Body, Blocks, Blkidx);
            false -> case al_truthy(xa_air_opt_lv_refs_in_or_trap_p(
                xa_air_opt_loop_blk_refs(al_at(Blocks, al_car(Bids))),
                Body,
                Blocks,
                Blkidx
            )) of
                true -> xa_air_opt_lv_closed_or_trap_p(al_cdr(Bids), H, Body, Blocks, Blkidx);
                false -> nil
            end
        end
    end.

%% True when every block reference targets either a body block or a terminal `trap` block.
xa_air_opt_lv_refs_in_or_trap_p(Refs, Body, Blocks, Blkidx) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> true;
        false ->
            Tid = maps:get(al_nth(1, al_car(Refs)), Blkidx, nil),
            case (is_number(Tid) andalso
                (maps:is_key(Tid, Body) orelse al_truthy(xa_air_opt_lv_trap_blk_p(Tid, Blocks)))) of
                true -> xa_air_opt_lv_refs_in_or_trap_p(al_cdr(Refs), Body, Blocks, Blkidx);
                false -> nil
            end
    end.

%% Attempts SIMD auto-vectorization on one canonical unit-stride or 2x-unrolled loop `lp`: `(new-fn . vhdr-name)` or nil.
xa_air_opt_lv_try_loop(Fn, Fx, Lp, Iv) ->
    Step = case al_truthy(al_at(Iv, 2)) of
        true -> 8;
        false -> 1
    end,
    S1P = (al_at(Iv, 5) =:= Step),
    S2P = (al_at(Iv, 5) =:= al_wrap((2 * Step))),
    Hblk = al_at(al_at(Fx, 0), al_at(Lp, 0)),
    Closed = xa_air_opt_loop_closed_p(al_at(Lp, 2), al_at(Lp, 0), al_at(Lp, 1), al_at(Fx, 0), al_at(Fx, 1)),
    ClosedTrap = case Closed of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_opt_lv_closed_or_trap_p(al_at(Lp, 2), al_at(Lp, 0), al_at(Lp, 1), al_at(Fx, 0), al_at(Fx, 1))
    end,
    NoMap = xa_air_opt_licm_tag_p(xa_air_fn_attrs(Fn), "acr-preempt"),
    case (not ((al_at(Iv, 8) =:= add) andalso
        (al_truthy(S1P) orelse al_truthy(S2P)) andalso
        al_truthy(xa_air_opt_lv_pure_blk_p(Hblk)))) of
        true -> nil;
        false -> case al_truthy(S2P) of
            true -> Mm2 = case al_truthy(Closed) of
                true -> xa_air_opt_lv_match_flt_mm(Lp, Iv, Fx);
                false -> nil
            end,
            case (not (Mm2 =:= nil orelse Mm2 =:= [])) of
                true -> xa_air_opt_lv_emit_flt_mm(Fn, Fx, Lp, Iv, Mm2);
                false ->
                    Fr2 = case al_truthy(Closed) of
                        true -> xa_air_opt_lv_try_f64_red(Fn, Fx, Lp, Iv);
                        false -> nil
                    end,
                    case (not (Fr2 =:= nil orelse Fr2 =:= [])) of
                        true -> Fr2;
                        false -> case al_truthy(NoMap) of
                            true -> nil;
                            false -> xa_air_opt_lv_s_try(Fn, Fx, Lp, Iv)
                        end
                    end
            end;
            false -> S1 = case al_truthy(Closed) of
                true -> xa_air_opt_lv_match_beq(Lp, Iv, Fx);
                false -> nil
            end,
            case (not (S1 =:= nil orelse S1 =:= [])) of
                true -> xa_air_opt_lv_emit_beq(Fn, Fx, Lp, Iv, S1);
                false ->
                    S2 = case al_truthy(Closed) of
                        true -> xa_air_opt_lv_match_red_direct(Lp, Iv, Fx);
                        false -> nil
                    end,
                    case (not (S2 =:= nil orelse S2 =:= [])) of
                        true -> xa_air_opt_lv_emit_i64_red(Fn, Fx, Lp, Iv, S2);
                        false ->
                            S3 = case al_truthy(ClosedTrap) of
                                true -> xa_air_opt_lv_match_red_chk61(Lp, Iv, Fx);
                                false -> nil
                            end,
                            case (not (S3 =:= nil orelse S3 =:= [])) of
                                true -> xa_air_opt_lv_emit_i64_red(Fn, Fx, Lp, Iv, S3);
                                false ->
                                    S4 = case al_truthy(Closed) of
                                        true -> xa_air_opt_lv_match_i32_sumdot(Lp, Iv, Fx);
                                        false -> nil
                                    end,
                                    case (not (S4 =:= nil orelse S4 =:= [])) of
                                        true ->
                                            R4 = case (al_at(S4, 0) =:= u8sdot) of
                                                true -> xa_air_opt_lv_emit_u8_sdot(Fn, Fx, Lp, Iv, S4);
                                                false -> xa_air_opt_lv_emit_i32_sumdot(Fn, Fx, Lp, Iv, S4)
                                            end,
                                            case (not (R4 =:= nil orelse R4 =:= [])) of
                                                true -> R4;
                                                false -> case al_truthy(NoMap) of
                                                    true -> nil;
                                                    false -> xa_air_opt_lv_s_try(Fn, Fx, Lp, Iv)
                                                end
                                            end;
                                        false ->
                                            S5 = case al_truthy(ClosedTrap) of
                                                true -> xa_air_opt_lv_match_int_mm(Lp, Iv, Fx);
                                                false -> nil
                                            end,
                                            case (not (S5 =:= nil orelse S5 =:= [])) of
                                                true -> xa_air_opt_lv_emit_int_mm(Fn, Fx, Lp, Iv, S5);
                                                false ->
                                                    S6 = case al_truthy(Closed) of
                                                        true -> xa_air_opt_lv_match_flt_mm(Lp, Iv, Fx);
                                                        false -> nil
                                                    end,
                                                    case (not (S6 =:= nil orelse S6 =:= [])) of
                                                        true -> xa_air_opt_lv_emit_flt_mm(Fn, Fx, Lp, Iv, S6);
                                                        false ->
                                                            S6b = case al_truthy(Closed) of
                                                                true -> xa_air_opt_lv_try_f64_red(Fn, Fx, Lp, Iv);
                                                                false -> nil
                                                            end,
                                                            case (not (S6b =:= nil orelse S6b =:= [])) of
                                                                true -> S6b;
                                                                false ->
                                                                    S7 = case (al_truthy(Closed) andalso (not al_truthy(NoMap))) of
                                                                        true -> xa_air_opt_lv_match_map(Lp, Iv, Fx);
                                                                        false -> nil
                                                                    end,
                                                                    case (not (S7 =:= nil orelse S7 =:= [])) of
                                                                        true -> xa_air_opt_lv_emit_map(Fn, Fx, Lp, Iv, S7);
                                                                        false -> case al_truthy(NoMap) of
                                                                            true -> nil;
                                                                            false -> xa_air_opt_lv_s_try(Fn, Fx, Lp, Iv)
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

%% Tries vectorization on the headers `hdrs` (inner loops first): returns `(fn done real-p)` or nil.
xa_air_opt_lv_try_hdrs(Hdrs, Fn, Fx, Done) ->
    case (Hdrs =:= nil orelse Hdrs =:= []) of
        true -> nil;
        false ->
            H = al_car(Hdrs),
            Hn = xa_air_blk_name(al_at(al_at(Fx, 0), H)),
            Bi = al_at(Fx, 1),
            Key = ("vec:" ++ Hn),
            Skip = (maps:is_key(Key, Done) orelse
                maps:is_key((Hn ++ "_lf0"), Bi) orelse
                maps:is_key((Hn ++ "_lvd0"), Bi) orelse
                maps:is_key((Hn ++ "_lve0"), Bi) orelse
                maps:is_key((Hn ++ "_vec0"), Bi)),
            Lp = case al_truthy(Skip) of
                true -> nil;
                false -> xa_air_opt_loop_rec(H, Fx)
            end,
            Iv = case (Lp =:= nil orelse Lp =:= []) of
                true -> nil;
                false -> xa_air_opt_loop_iv(Lp, Fx)
            end,
            case al_truthy(Skip) of
                true -> xa_air_opt_lv_try_hdrs(al_cdr(Hdrs), Fn, Fx, al_put(Done, Key, true));
                false -> case ((Iv =:= nil orelse Iv =:= []) andalso (not (Lp =:= nil orelse Lp =:= []))) of
                    true -> xa_air_opt_lv_try_hdrs(al_cdr(Hdrs), Fn, Fx, al_put(Done, Key, true));
                    false -> case ((not (Lp =:= nil orelse Lp =:= [])) andalso (al_at(Lp, 4) =:= entry)) of
                        true -> [xa_air_opt_loop_canon_entry(Fn, Fx), Done, nil];
                        false -> R = case (Lp =:= nil orelse Lp =:= []) of
                            true -> xa_air_opt_lv_u_try(Fn, Fx, H);
                            false -> xa_air_opt_lv_try_loop(Fn, Fx, Lp, Iv)
                        end,
                        case (R =:= entry) of
                            true -> [xa_air_opt_loop_canon_entry(Fn, Fx), Done, nil];
                            false -> case ((R =:= nil orelse R =:= []) orelse (not al_truthy(xa_air_opt_loop_fn_ok_p(al_car(R))))) of
                                true -> xa_air_opt_lv_try_hdrs(al_cdr(Hdrs), Fn, Fx, al_put(Done, Key, true));
                                false -> [
                                    al_car(R),
                                    xa_air_opt_lv_done_vhs(
                                        al_put(Done, Key, true),
                                        case al_pairp(al_cdr(R)) of
                                            true -> al_cdr(R);
                                            false -> [al_cdr(R)]
                                        end
                                    ),
                                    true
                                ]
                            end
                        end
                    end
                end
            end
    end.

%% `done` with the vectorization, strength-reduction and unrolling keys of every new vector header name of `vhs` set,
%% so later phases leave the vector loops (both arms of a dual-width rewrite) alone.
xa_air_opt_lv_done_vhs(Done, Vhs) ->
    case (Vhs =:= nil orelse Vhs =:= []) of
        true -> Done;
        false ->
            xa_air_opt_lv_done_vhs(
                al_put(al_put(al_put(Done, ("vec:" ++ al_car(Vhs)), true), ("lsr:" ++ al_car(Vhs)), true), ("unroll:" ++ al_car(Vhs)), true),
                al_cdr(Vhs)
            )
    end.

%% Runs loop `f64` box unboxing once, then SIMD auto-vectorization until no candidate remains or `left` is spent.
% -spec xa_air_opt_loop_vec_phase(any(), any(), integer(), integer()) -> any().
xa_air_opt_loop_vec_phase(Fn0, Done0, Cnt, Left) ->
    UbP = (not maps:is_key("ubx", Done0)),
    Fn1 = case al_truthy(UbP) of
        true -> xa_air_opt_lv_unbox_f64_fn(Fn0, 8);
        false -> Fn0
    end,
    Fn = case (Fn1 =:= Fn0) of
        true -> Fn0;
        false -> xa_air_opt_l_fn_core(Fn1)
    end,
    Cnt1 = case (Fn1 =:= Fn0) of
        true -> Cnt;
        false -> al_wrap((Cnt + 1))
    end,
    Done = case al_truthy(UbP) of
        true -> al_put(Done0, "ubx", true);
        false -> Done0
    end,
    Fx = case ((Left =< 0) orelse (al_len(xa_air_fn_blocks(Fn)) > 600)) of
        true -> nil;
        false -> xa_air_opt_loop_fcx(Fn)
    end,
    case (Fx =:= nil orelse Fx =:= []) of
        true -> [Fn, Done, Cnt1];
        false ->
            R = xa_air_opt_lv_try_hdrs(xa_air_opt_licm_headers(al_at(Fx, 4), al_at(Fx, 6), nil), Fn, Fx, Done),
            case (R =:= nil orelse R =:= []) of
                true -> [Fn, Done, Cnt1];
                false ->
                    xa_air_opt_loop_vec_phase(
                        al_nth(0, R),
                        al_nth(1, R),
                        case al_truthy(al_nth(2, R)) of
                            true -> al_wrap((Cnt1 + 1));
                            false -> Cnt1
                        end,
                        al_wrap((Left - 1))
                    )
            end
    end.

%% Map fixtures over a loop-carried `dst`: `lp_fcarry` stores on every iteration (vectorized), `lp_fcond` skips the
%% store on odd `i` and `lp_fswap` hands another vector back to the header (both must stay scalar).
xa_air_opt_lv_st_src() ->
    (xa_air_opt_lv_st_fn("lp_fcarry", "      (jump st))\n", "(hdr mv i2)") ++ xa_air_opt_lv_st_fn(
    "lp_fcond",
    "      (= (bt i64) (l.and i (i 1)))\n      (= (on b1) (l.eq bt (i 0)))\n      (br on st (lat dv)))\n",
    "(hdr mv i2)"
) ++ xa_air_opt_lv_st_fn("lp_fswap", "      (jump st))\n", "(hdr a i2)") ++ xa_air_opt_lv_st_fn(
    "lp_fslow",
    ("      (= (el i64) (l.load (type i64) e (i 3)))\n      (= (ok b1) (l.ult i el))\n      (br ok st slow))\n" ++ "    (block slow () (attrs cold)\n      (= (r val) (call.rt (sym rt_b_vec_ref) e e))\n      (jump st))\n"),
    "(hdr mv i2)"
) ++ xa_air_opt_lv_st_fmm("lp_amin", "(lat x a)", "      (ret cv)))\n") ++ xa_air_opt_lv_st_fmm(
    "lp_fcache",
    "(lat x nl)",
    ("      (= (cb i64) (l.val.bits cv))\n      (= (cn b1) (l.eq cb (i 7)))\n      (br cn rebox back))\n" ++ "    (block rebox ()\n      (= (p ptr) (l.alloc (i 16) (i 4312)))\n      (l.store (type f64) p (i 8) acc)\n" ++ "      (= (bx val) (l.tag p (i 5)))\n      (ret bx))\n    (block back ()\n      (ret cv)))\n")
)).

%% One 3-block `f64` minimum fixture named `name` whose winning edge is the block reference text `win` (the other edge
%% keeps the accumulator and the second value `cv`, entered as the box `b` the accumulator loads) and whose exit block
%% `done` holds the text `exit`.
xa_air_opt_lv_st_fmm(Name, Win, Exit) ->
    ("  (func " ++ Name ++ " ((a val ((kind f64-vec))) (n i64) (b val ((kind f64)))) -> (val)\n" ++ "    (attrs (effects read write alloc move hp trap div) loop-opt)\n" ++ "    (block entry ((a val ((kind f64-vec))) (n i64) (b val ((kind f64))))\n" ++ "      (= (b0 f64) (l.load (type f64) b (i 3)))\n" ++ "      (jump (hdr (i 0) b0 b)))\n" ++ "    (block hdr ((i i64) (acc f64) (cv val)) (attrs loop-header)\n" ++ "      (= (c b1) (l.lt i n))\n" ++ "      (br c body done))\n" ++ "    (block body ()\n" ++ "      (= (x f64) (l.loadx (type f64) a i (i 8) (i 11)))\n" ++ "      (= (i2 i64) (l.add i (i 1)))\n" ++ "      (= (lt b1) (l.fcmp (sym olt) x acc))\n" ++ "      (= (nl val) (h.const nil))\n" ++ "      (br lt " ++ Win ++ " (lat acc cv)))\n" ++ "    (block lat ((m f64) (cc val))\n" ++ "      (jump (hdr i2 m cc)))\n" ++ "    (block done ()\n" ++ Exit).

%% One `dst[i] = a[i] * k` fixture named `name` (with a spare generic vector `e`): the `body` block text runs after
%% the header guard, block `st` stores and jumps to the latch `lat`, whose back edge is the block reference text
%% `back`.
xa_air_opt_lv_st_fn(Name, Body, Back) ->
    ("  (func " ++ Name ++ " ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (e val ((kind vec))) (n i64) (k f64)) -> (val)\n" ++ "    (attrs (effects read write alloc move hp trap div) loop-opt)\n" ++ "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (e val ((kind vec))) (n i64) (k f64))\n" ++ "      (jump (hdr d (i 0))))\n" ++ "    (block hdr ((dv val ((kind f64-vec))) (i i64)) (attrs loop-header)\n" ++ "      (= (c b1) (l.lt i n))\n" ++ "      (br c body done))\n" ++ "    (block body ()\n" ++ Body ++ "    (block st ()\n" ++ "      (= (xa f64) (l.loadx (type f64) a i (i 8) (i 11)))\n" ++ "      (= (xm f64) (l.fmul xa k))\n" ++ "      (l.storex (type f64) dv i (i 8) (i 11) xm)\n" ++ "      (jump (lat dv)))\n" ++ "    (block lat ((mv val ((kind f64-vec))))\n" ++ "      (= (i2 i64) (l.add i (i 1)))\n" ++ "      (jump " ++ Back ++ "))\n" ++ "    (block done ()\n" ++ "      (ret dv)))\n").

%% Carried-`dst` map (a dual-width `f64` map whose stripped form is the 2-lane loop), cold-call map, second-value
%% min/max, and soundness guard checks over the transformed loop self-test module `m`: nil when all pass, else
%% failures.
xa_air_opt_lv_st_checks(M) ->
    xa_air_opt_licm_st_fails(
        [
            xa_air_opt_licm_st_check(
                case (xa_air_opt_loop_st_n(M, "lp_fcarry", "v.mul") =:= 2) of
                    true ->
                        xa_air_opt_lv_st_dual_ok(M, "lp_fcarry", 2, 1);
                    false -> nil
                end,
                "loop-vec-carried-map"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(M, "lp_fcond", "v.mul") =:= 0),
                "loop-vec-cond-store-kept"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(M, "lp_fswap", "v.mul") =:= 0),
                "loop-vec-swapped-dst-kept"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(M, "lp_fslow", "v.mul") =:= 0),
                "loop-vec-cold-call-kept"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(M, "lp_amin", "v.min") =:= 0),
                "loop-vec-fmm-carry-kept"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(M, "lp_fcache", "v.min") =:= 1),
                "loop-vec-fmm-cache"
            ),
            xa_air_opt_licm_st_check(xa_air_opt_lv_st_sar_ovf_ok_p(), "loop-sar-u-ovf-kept"),
            xa_air_opt_licm_st_check(xa_air_opt_lv_st_vsum_dom_ok_p(), "vsum-jump-dom-kept")
        ],
        nil
    ).

%% Verify `xa-air-opt-loop-fn` does not BCE-version `(l.sub (l.sar (l.add x 80) 3) base)` where `x + 80` can wrap.
% local
xa_air_opt_lv_st_sar_ovf_ok_p() ->
    S = "(air-module m (func f ((v val ((kind u8-vec))) (i0 val (fix)) (lim val (fix)) (base i64)) -> (i64) (attrs loop-opt) (block entry ((v val ((kind u8-vec))) (i0 val (fix)) (lim val (fix)) (base i64)) (= (ln i64) (l.load (type i64) v (i 3))) (jump hdr i0 (i 0))) (block hdr ((bi val (fix)) (acc i64)) (attrs loop-header) (= (x i64) (l.val.bits bi)) (= (lm i64) (l.val.bits lim)) (= (c b1) (l.lt x lm)) (br c bd done)) (block bd () (= (x1 i64) (l.add x (i 80))) (= (u1 i64) (l.sar x1 (i 3))) (= (idx i64) (l.sub u1 base)) (= (ok b1) (l.ult idx ln)) (br ok rd oob)) (block rd () (= (b i8) (l.loadx (type i8) v idx (i 1) (i 11))) (= (bu i64) (l.zext (type i64) b)) (= (nacc i64) (l.add acc bu)) (= (nx i64) (l.add x (i 8))) (= (nbi val) (l.fix.word nx) (attr tag0 t)) (jump hdr nbi nacc)) (block oob () (attrs cold) (trap (sym bounds))) (block done () (ret acc))))",
    M0 = al_cdr(xa_air_parse_mod(al_car(xa_std_parse_lisp(S)))),
    F1 = xa_air_opt_loop_fn(al_car(xa_air_mod_funcs(M0))),
    (xa_air_opt_loop_st_count(xa_air_fn_blocks(F1), 0, al_len(xa_air_fn_blocks(F1)), 'loop-header', 0) =:= 1).

%% Verify `xa-air-opt-licm-vsum-fn` does not clone a `jump` exit block when the post-loop block uses header/exit defs.
% local
xa_air_opt_lv_st_vsum_dom_ok_p() ->
    S = "(air-module m (func f ((v val ((kind u8-vec))) (n i64) (acc0 i64)) -> (i64) (attrs (effects read write alloc move hp trap div) loop-opt) (block entry ((v val ((kind u8-vec))) (n i64) (acc0 i64)) (jump hdr (i 0) acc0)) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.ge i n)) (br c ex bd)) (block ex () (= (ev i64) (l.add acc (i 7))) (jump after)) (block after () (= (out i64) (l.add ev i)) (ret out)) (block bd () (= (s val) (call.rt (sym rt_b_u8_vec_sum) v)) (= (sw i64) (l.val.bits s)) (= (su i64) (l.sar sw (i 3))) (= (nacc i64) (l.add acc su)) (= (ni i64) (l.add i (i 1))) (jump hdr ni nacc))))",
    M0 = al_cdr(xa_air_parse_mod(al_car(xa_std_parse_lisp(S)))),
    F0 = al_car(xa_air_mod_funcs(M0)),
    F1 = xa_air_opt_licm_vsum_fn(F0),
    M1 = xa_air_mk_mod(xa_air_mod_name(M0), xa_air_mod_attrs(M0), xa_air_mod_data(M0), [F1]),
    case (F1 =:= F0) of true -> al_car(xa_air_verify_mod(M1)); false -> nil end.

%% Top-level `'u` linear form `(1 nil nil q+c)` for `(l.sar (l.add|l.sub X (8*q)) 3)` or that shift plus/minus a small
%% constant `|c| <= 2^20` (no invariant terms or negative scale, so `0 <= u + q + c < len` guarantees `X + 8*q` never
%% wraps).
xa_air_opt_loop_idx_sar_u(I, Iv, Fx) ->
    Op = xa_air_opt_loop_def_op(I, Fx),
    As = xa_air_opt_loop_def_args(I, Fx),
    case (not (xa_list_len(As) =:= 2)) of
        true -> nil;
        false -> case ((Op =:= "l.sar") andalso (xa_air_opt_loop_imm(al_nth(1, As)) =:= 3)) of
            true -> xa_air_opt_loop_lin_sar_u(al_nth(0, As), Iv, Fx);
            false -> case ((Op =:= "l.add") orelse (Op =:= "l.sub")) of
                true -> SubP = (Op =:= "l.sub"),
                A0 = al_nth(0, As),
                A1 = al_nth(1, As),
                K0 = xa_air_opt_loop_imm(A0),
                K1 = xa_air_opt_loop_imm(A1),
                Sr = case (is_number(K1) andalso (K1 >= -1048576) andalso (K1 =< 1048576)) of
                    true -> al_cons(A0, case al_truthy(SubP) of
    true -> (0 - K1);
    false -> K1
end);
                    false -> case ((not al_truthy(SubP)) andalso is_number(K0) andalso (K0 >= -1048576) andalso (K0 =< 1048576)) of
                        true -> al_cons(A1, K0);
                        false -> nil
                    end
                end,
                Base = case (Sr =:= nil orelse Sr =:= []) of
                    true -> nil;
                    false -> xa_air_opt_loop_idx_sar_u_base(al_car(Sr), Iv, Fx)
                end,
                case (Base =:= nil orelse Base =:= []) of
                    true -> nil;
                    false -> [1, nil, nil, al_wrap((al_nth(3, Base) + al_cdr(Sr)))]
                end;
                false -> nil
            end
        end
    end.

%% Unwrap `(l.sar x 3)` into `xa-air-opt-loop-lin-sar-u`, else nil.
% local
xa_air_opt_loop_idx_sar_u_base(A, Iv, Fx) ->
    As = xa_air_opt_loop_def_args(A, Fx),
    case ((xa_air_opt_loop_def_op(A, Fx) =:= "l.sar") andalso
        (xa_list_len(As) =:= 2) andalso
        (xa_air_opt_loop_imm(al_nth(1, As)) =:= 3)) of
        true -> xa_air_opt_loop_lin_sar_u(al_nth(0, As), Iv, Fx);
        false -> nil
    end.

%% Linear form `(1 nil nil q)` in `'u` for `(l.sar (l.add|l.sub X (8*q)) 3)` over a tagged IV `X` (`|q| <= 2^20`),
%% unifying multi-word byte offsets (`bytes-u32-at s (+ i 4)` first & last-byte checks) into one BCE group.
xa_air_opt_loop_lin_sar_u(X, Iv, Fx) ->
    Op = xa_air_opt_loop_def_op(X, Fx),
    As = xa_air_opt_loop_def_args(X, Fx),
    SubP = (Op =:= "l.sub"),
    case (not (((Op =:= "l.add") orelse al_truthy(SubP)) andalso (xa_list_len(As) =:= 2))) of
        true -> nil;
        false ->
            A0 = al_nth(0, As),
            A1 = al_nth(1, As),
            K0 = xa_air_opt_loop_imm(A0),
            K1 = xa_air_opt_loop_imm(A1),
            Pn = al_at(Iv, 1),
            K = case (is_number(K1) andalso al_truthy(xa_air_opt_loop_x_p(A0, Pn, true, Fx))) of
                true -> case al_truthy(SubP) of
                    true -> (0 - K1);
                    false -> K1
                end;
                false -> case ((not al_truthy(SubP)) andalso
                    is_number(K0) andalso
                    al_truthy(xa_air_opt_loop_x_p(A1, Pn, true, Fx))) of
                    true -> K0;
                    false -> nil
                end
            end,
            case (is_number(K) andalso ((K band 7) =:= 0)) of
                true ->
                    Q = (K bsr 3),
                    case ((Q >= -1048576) andalso (Q =< 1048576)) of
                        true -> [1, nil, nil, Q];
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Collect all single-result `i64` SSA instruction defs across every block in the function (excluding block params).
% -spec xa_air_s3_collect_defs(list(), integer(), integer(), any()) -> any().
xa_air_s3_collect_defs(Blocks, B, Nb, DefM) ->
    case (B >= Nb) of
        true -> DefM;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_s3_collect_defs(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_s3_collect_insts(Insts, 0, al_len(Insts), DefM)
            )
    end.

% local
% -spec xa_air_s3_collect_insts(list(), integer(), integer(), any()) -> any().
xa_air_s3_collect_insts(Insts, I, N, DefM) ->
    case (I >= N) of
        true -> DefM;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            xa_air_s3_collect_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case ((is_list(Ds) andalso Ds =/= []) andalso
                    al_null(al_cdr(Ds)) andalso
                    (al_str(xa_air_v_dst_type(al_car(Ds))) =:= "i64")) of
                    true -> al_put(DefM, xa_air_v_dst_name(al_car(Ds)), Ins);
                    false -> DefM
                end
            )
    end.

%% Bounded 3-round unsigned bit-width propagation over function-wide `def-m` (monotone, no phi cycles).
% -spec xa_air_s3_prop_uw(list(), integer(), any(), any()) -> any().
xa_air_s3_prop_uw(Blocks, Rounds, UwM, Valtbl) ->
    case (Rounds =< 0) of
        true -> UwM;
        false ->
            xa_air_s3_prop_uw(
                Blocks,
                al_wrap((Rounds - 1)),
                xa_air_s3_uw_blks(Blocks, 0, al_len(Blocks), UwM, Valtbl),
                Valtbl
            )
    end.

% local
% -spec xa_air_s3_uw_blks(list(), integer(), integer(), any(), any()) -> any().
xa_air_s3_uw_blks(Blocks, B, Nb, UwM, Valtbl) ->
    case (B >= Nb) of
        true -> UwM;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_s3_uw_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_s3_uw_insts(Insts, 0, al_len(Insts), UwM, Valtbl),
                Valtbl
            )
    end.

% local
% -spec xa_air_s3_uw_insts(list(), integer(), integer(), any(), any()) -> any().
xa_air_s3_uw_insts(Insts, I, N, UwM, Valtbl) ->
    case (I >= N) of
        true -> UwM;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (al_str(xa_air_v_dst_type(al_car(Ds))) =:= "i64")) of
                true ->
                    D0 = xa_air_v_dst_name(al_car(Ds)),
                    Nw = xa_air_s3_inst_uw(al_str(xa_air_inst_op(Ins)), xa_air_inst_args(Ins), UwM, Valtbl),
                    Cur = maps:get(D0, UwM, nil),
                    xa_air_s3_uw_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        case ((Nw >= 0) andalso (Nw < 64) andalso ((Cur =:= nil orelse Cur =:= []) orelse (Nw < Cur))) of
                            true -> al_put(UwM, D0, Nw);
                            false -> UwM
                        end,
                        Valtbl
                    );
                false -> xa_air_s3_uw_insts(Insts, al_wrap((I + 1)), N, UwM, Valtbl)
            end
    end.

%% True when `op` is a signed/equality 64-bit integer comparison safe for `shl 3` cancellation under `fits60`.
xa_air_s3_cmp_op_p(Op) ->
    ((Op =:= "l.eq") orelse
        (Op =:= "l.ne") orelse
        (Op =:= "l.lt") orelse
        (Op =:= "l.le") orelse
        (Op =:= "l.gt") orelse
        (Op =:= "l.ge")).

%% Match `(l.shl x (i 3))` with `fits60(x)` -> `x`, else nil.
xa_air_s3_shl3_fit(V, DefM, UwM, Valtbl) ->
    Ins = maps:get(V, DefM, nil),
    case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false ->
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case ((Op =:= "l.shl") andalso
                (is_list(As) andalso As =/= []) andalso
                al_pairp(al_cdr(As)) andalso
                al_null(al_cdr(al_cdr(As))) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 3) andalso
                al_truthy(xa_air_s3_fits60_p(xa_air_v_op_arg1(al_nth(0, As)), DefM, UwM, Valtbl))) of
                true -> xa_air_v_op_arg1(al_nth(0, As));
                false -> nil
            end
    end.

%% Match `(l.and (l.shl x (i 3)) (i M))` (either order) with `M >= 0` and `(M & 7) == 0` -> `(cons x (fxshr M 3))`.
xa_air_s3_and_shl3(V, DefM) ->
    Ins = maps:get(V, DefM, nil),
    case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false ->
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case (not ((Op =:= "l.and") andalso
                (is_list(As) andalso As =/= []) andalso
                al_pairp(al_cdr(As)) andalso
                al_null(al_cdr(al_cdr(As))))) of
                true -> nil;
                false ->
                    T0 = xa_air_v_op_tag(al_nth(0, As)),
                    T1 = xa_air_v_op_tag(al_nth(1, As)),
                    Vp = case ((T0 =:= var) andalso (T1 =:= 'imm-i')) of
                        true -> al_cons(xa_air_v_op_arg1(al_nth(0, As)), xa_air_v_op_arg1(al_nth(1, As)));
                        false -> case ((T1 =:= var) andalso (T0 =:= 'imm-i')) of
                            true -> al_cons(xa_air_v_op_arg1(al_nth(1, As)), xa_air_v_op_arg1(al_nth(0, As)));
                            false -> nil
                        end
                    end,
                    case (Vp =:= nil orelse Vp =:= []) of
                        true -> nil;
                        false ->
                            M = al_cdr(Vp),
                            Sins = maps:get(al_car(Vp), DefM, nil),
                            case (al_truthy(xa_air_s3_fixnum_p(M)) andalso
                                (M >= 0) andalso
                                ((M band 7) =:= 0) andalso
                                (not (Sins =:= nil orelse Sins =:= [])) andalso
                                (al_str(xa_air_inst_op(Sins)) =:= "l.shl") andalso
                                al_truthy(begin
                                    Sas = xa_air_inst_args(Sins),
                                    ((is_list(Sas) andalso Sas =/= []) andalso
                                        al_pairp(al_cdr(Sas)) andalso
                                        al_null(al_cdr(al_cdr(Sas))) andalso
                                        (xa_air_v_op_tag(al_nth(0, Sas)) =:= var) andalso
                                        (xa_air_v_op_tag(al_nth(1, Sas)) =:= 'imm-i') andalso
                                        (xa_air_v_op_arg1(al_nth(1, Sas)) =:= 3))
                                end)) of
                                true -> al_cons(xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Sins))), (M bsr 3));
                                false -> nil
                            end
                    end
            end
    end.

%% Peel up to `d` invariant `l.add` addends and optional +1 lane step from `idx` down to the IV: `(invs . delta)` or nil.
% -spec xa_air_opt_lv_fr_peel_idx(any(), any(), any(), any(), any(), integer(), integer()) -> any().
xa_air_opt_lv_fr_peel_idx(Idx, Iv, Lp, Fx, Invs, Delta, D) ->
    Pn = al_at(Iv, 1),
    Pval = al_at(Iv, 2),
    Unit = case al_truthy(Pval) of
        true -> 8;
        false -> 1
    end,
    case ((al_truthy(Pval) andalso al_truthy(xa_air_opt_loop_x_p(Idx, Pn, true, Fx))) orelse
        ((not al_truthy(Pval)) andalso al_truthy(xa_air_opt_loop_u_p(Idx, Pn, nil, Fx)))) of
        true -> case ((Delta =:= 0) orelse (Delta =:= 1)) of
            true -> al_cons(lists:reverse(Invs), Delta);
            false -> nil
        end;
        false -> case (D =< 0) of
            true -> nil;
            false -> case ((xa_air_opt_loop_def_op(Idx, Fx) =:= "l.add") andalso
                (xa_list_len(xa_air_opt_loop_def_args(Idx, Fx)) =:= 2)) of
                true -> As = xa_air_opt_loop_def_args(Idx, Fx),
                A0 = al_nth(0, As),
                A1 = al_nth(1, As),
                K0 = xa_air_opt_loop_imm(A0),
                K1 = xa_air_opt_loop_imm(A1),
                case (K1 =:= Unit) of
                    true -> xa_air_opt_lv_fr_peel_idx(A0, Iv, Lp, Fx, Invs, al_wrap((Delta + 1)), al_wrap((D - 1)));
                    false -> case (K0 =:= Unit) of
                        true -> xa_air_opt_lv_fr_peel_idx(A1, Iv, Lp, Fx, Invs, al_wrap((Delta + 1)), al_wrap((D - 1)));
                        false -> case al_truthy(xa_air_opt_loop_inv_i64_p(A1, Lp, Fx)) of
                            true -> xa_air_opt_lv_fr_peel_idx(A0, Iv, Lp, Fx, al_cons(A1, Invs), Delta, al_wrap((D - 1)));
                            false -> case al_truthy(xa_air_opt_loop_inv_i64_p(A0, Lp, Fx)) of
                                true -> xa_air_opt_lv_fr_peel_idx(A1, Iv, Lp, Fx, al_cons(A0, Invs), Delta, al_wrap((D - 1)));
                                false -> nil
                            end
                        end
                    end
                end;
                false -> nil
            end
        end
    end.

%% Match `(l.loadx (type f64) base idx sc 11|19)` from invariant `f64-vec`: `(list base invs delta)` or nil.
xa_air_opt_lv_fr_ld(Op, Lp, Iv, Fx) ->
    Ins = case al_truthy(xa_air_opt_licm_var_p(Op)) of
        true -> xa_air_opt_loop_def(al_nth(1, Op), Fx);
        false -> nil
    end,
    As = case ((not (Ins =:= nil orelse Ins =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.loadx")) of
        true -> xa_air_inst_args(Ins);
        false -> nil
    end,
    Sc = case (xa_list_len(As) =:= 5) of
        true -> xa_air_opt_loop_imm(al_nth(3, As));
        false -> nil
    end,
    Disp = case (xa_list_len(As) =:= 5) of
        true -> xa_air_opt_loop_imm(al_nth(4, As));
        false -> nil
    end,
    WantSc = case al_truthy(al_at(Iv, 2)) of
        true -> 1;
        false -> 8
    end,
    D0 = case (Disp =:= 11) of
        true -> 0;
        false -> case (Disp =:= 19) of
            true -> 1;
            false -> -1
        end
    end,
    case ((D0 >= 0) andalso
        (Sc =:= WantSc) andalso
        al_pairp(al_nth(0, As)) andalso
        (al_car(al_nth(0, As)) =:= 'imm-type') andalso
        (al_str(al_nth(1, al_nth(0, As))) =:= "f64") andalso
        al_truthy(xa_air_opt_licm_var_p(al_nth(1, As))) andalso
        al_truthy(xa_air_opt_loop_kind_p(xa_air_opt_licm_facts_of(al_nth(1, al_nth(1, As)), al_at(Fx, 2)), "f64-vec")) andalso
        al_truthy(xa_air_opt_loop_inv_p(al_nth(1, As), Lp, Fx))) of
        true ->
            P = xa_air_opt_lv_fr_peel_idx(al_nth(2, As), Iv, Lp, Fx, nil, D0, 4),
            case (P =:= nil orelse P =:= []) of
                true -> nil;
                false -> [al_nth(1, As), al_car(P), al_cdr(P)]
            end;
        false -> nil
    end.

%% Match a pure `f64` per-lane expression tree at lane `delta` (depth <= 6): `'ld`, `'sc`, `'un`, `'bin`, or `'fma`.
% -spec xa_air_opt_lv_fr_tree(any(), integer(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_fr_tree(Op, Delta, Lp, Iv, Fx, D) ->
    case ((D > 6) orelse
        (not al_truthy(xa_air_opt_licm_var_p(Op))) orelse
        (not (xa_air_opt_licm_type_of(al_nth(1, Op), al_at(Fx, 2)) =:= "f64"))) of
        true -> nil;
        false -> case al_truthy(begin
            Ld = xa_air_opt_lv_fr_ld(Op, Lp, Iv, Fx),
            ((not (Ld =:= nil orelse Ld =:= [])) andalso (al_nth(2, Ld) =:= Delta))
        end) of
            true -> Ld_1 = xa_air_opt_lv_fr_ld(Op, Lp, Iv, Fx),
            [ld, al_nth(0, Ld_1), al_nth(1, Ld_1)];
            false -> case (al_truthy(xa_air_opt_loop_inv_p(Op, Lp, Fx)) orelse
                ((xa_air_opt_loop_def_op(Op, Fx) =:= "l.bitcast") andalso
                    (xa_list_len(xa_air_opt_loop_def_args(Op, Fx)) =:= 2) andalso
                    is_number(xa_air_opt_loop_imm(al_nth(1, xa_air_opt_loop_def_args(Op, Fx)))))) of
                true -> [sc, Op];
                false -> xa_air_opt_lv_fr_tree_op(Op, Delta, Lp, Iv, Fx, D)
            end
        end
    end.

%% Arithmetic node case of `xa-air-opt-lv-fr-tree` (mutual helper, zero non-tail self-recursion).
% -spec xa_air_opt_lv_fr_tree_op(any(), integer(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_fr_tree_op(Op, Delta, Lp, Iv, Fx, D) ->
    Iop = xa_air_opt_loop_def_op(Op, Fx),
    As = xa_air_opt_loop_def_args(Op, Fx),
    Vop = xa_air_opt_lv_map_vop(Iop, "f64"),
    Site = xa_air_opt_licm_site(al_nth(1, Op), al_at(Fx, 2), al_at(Fx, 0)),
    case ((Vop =:= nil orelse Vop =:= []) orelse
        (Vop =:= "v.min") orelse
        (Vop =:= "v.max") orelse
        (Site =:= nil orelse Site =:= []) orelse
        (not maps:is_key(al_nth(0, Site), al_at(Lp, 1)))) of
        true -> nil;
        false -> case ((Vop =:= "v.sqrt") andalso (xa_list_len(As) =:= 1)) of
            true -> Tx = xa_air_opt_lv_fr_tree(al_nth(0, As), Delta, Lp, Iv, Fx, al_wrap((D + 1))),
            case al_truthy(Tx) of
                true -> [un, Vop, Tx];
                false -> nil
            end;
            false -> case ((Vop =:= "v.fma") andalso (xa_list_len(As) =:= 3)) of
                true -> Tx_1 = xa_air_opt_lv_fr_tree(al_nth(0, As), Delta, Lp, Iv, Fx, al_wrap((D + 1))),
                Ty = case al_truthy(Tx_1) of
                    true -> xa_air_opt_lv_fr_tree(al_nth(1, As), Delta, Lp, Iv, Fx, al_wrap((D + 1)));
                    false -> nil
                end,
                Tz = case al_truthy(Ty) of
                    true -> xa_air_opt_lv_fr_tree(al_nth(2, As), Delta, Lp, Iv, Fx, al_wrap((D + 1)));
                    false -> nil
                end,
                case al_truthy(Tz) of
                    true -> [fma, Tx_1, Ty, Tz];
                    false -> nil
                end;
                false -> case (xa_list_len(As) =:= 2) of
                    true -> Tx_2 = xa_air_opt_lv_fr_tree(al_nth(0, As), Delta, Lp, Iv, Fx, al_wrap((D + 1))),
                    Ty_1 = case al_truthy(Tx_2) of
                        true -> xa_air_opt_lv_fr_tree(al_nth(1, As), Delta, Lp, Iv, Fx, al_wrap((D + 1)));
                        false -> nil
                    end,
                    case al_truthy(Ty_1) of
                        true -> [bin, Vop, Tx_2, Ty_1];
                        false -> nil
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Collect `(list lds scs has-ld nops)` from tree worklist `wl` (deduplicated).
% -spec xa_air_opt_lv_fr_scan(any(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_fr_scan(Wl, Lds, Scs, HasLd, Nops) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> [Lds, Scs, HasLd, Nops];
        false ->
            Nd = al_car(Wl),
            Tg = case (is_list(Nd) andalso Nd =/= []) of
                true -> al_car(Nd);
                false -> nil
            end,
            case (Tg =:= ld) of
                true -> Lk = al_cons(al_nth(1, Nd), al_nth(2, Nd)),
                xa_air_opt_lv_fr_scan(
                    al_cdr(Wl),
                    case al_truthy(xa_air_opt_lv_mem_op_p(Lk, Lds)) of
                        true -> Lds;
                        false -> al_cons(Lk, Lds)
                    end,
                    Scs,
                    true,
                    Nops
                );
                false -> case (Tg =:= sc) of
                    true -> S = al_nth(1, Nd),
                    xa_air_opt_lv_fr_scan(
                        al_cdr(Wl),
                        Lds,
                        case al_truthy(xa_air_opt_lv_mem_op_p(S, Scs)) of
                            true -> Scs;
                            false -> al_cons(S, Scs)
                        end,
                        HasLd,
                        Nops
                    );
                    false -> case (Tg =:= un) of
                        true -> xa_air_opt_lv_fr_scan(al_cons(al_nth(2, Nd), al_cdr(Wl)), Lds, Scs, HasLd, al_wrap((Nops + 1)));
                        false -> case (Tg =:= bin) of
                            true -> xa_air_opt_lv_fr_scan(
                                [al_nth(2, Nd) | al_cons(al_nth(3, Nd), al_cdr(Wl))],
                                Lds,
                                Scs,
                                HasLd,
                                al_wrap((Nops + 1))
                            );
                            false -> case (Tg =:= fma) of
                                true -> xa_air_opt_lv_fr_scan(
                                    [al_nth(1, Nd) | [al_nth(2, Nd) | al_cons(al_nth(3, Nd), al_cdr(Wl))]],
                                    Lds,
                                    Scs,
                                    HasLd,
                                    al_wrap((Nops + 1))
                                );
                                false -> xa_air_opt_lv_fr_scan(al_cdr(Wl), Lds, Scs, HasLd, Nops)
                            end
                        end
                    end
                end
            end
    end.

%% True when latch arg `la` unconditionally resets cache param `cnm` to `nil` and `cnm` has no in-loop uses (2 exit uses).
xa_air_opt_lv_fr_cache_la_ok_p(La, Cnm, Fx) ->
    Blocks = al_at(Fx, 0),
    ((xa_air_opt_loop_def_op(La, Fx) =:= "h.const") andalso
        (xa_air_opt_loop_def_args(La, Fx) =:= [['imm-nil']]) andalso
        (xa_air_opt_lv_var_uses(Blocks, 0, al_len(Blocks), [var, Cnm], 0) =:= 2)).

%% Classify header params `hps[k..]`: returns `(accs . cidxs)` when every param is IV, invariant, proven cache, or `f64` acc.
% -spec xa_air_opt_lv_fr_params(any(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_fr_params(Hps, K, Iv, Lp, Cmap, Fx, Accs, Cidxs) ->
    case (Hps =:= nil orelse Hps =:= []) of
        true -> al_cons(lists:reverse(Accs), lists:reverse(Cidxs));
        false ->
            P = al_car(Hps),
            Pn = al_nth(0, P),
            La = al_nth(K, al_at(Lp, 6)),
            case ((K =:= al_at(Iv, 0)) orelse (La =:= [var, Pn])) of
                true -> xa_air_opt_lv_fr_params(al_cdr(Hps), al_wrap((K + 1)), Iv, Lp, Cmap, Fx, Accs, Cidxs);
                false -> case (maps:is_key(K, Cmap) andalso al_truthy(xa_air_opt_lv_fr_cache_la_ok_p(La, Pn, Fx))) of
                    true -> xa_air_opt_lv_fr_params(al_cdr(Hps), al_wrap((K + 1)), Iv, Lp, Cmap, Fx, Accs, al_cons(K, Cidxs));
                    false -> case (al_nth(1, P) =:= "f64") of
                        true -> xa_air_opt_lv_fr_params(al_cdr(Hps), al_wrap((K + 1)), Iv, Lp, Cmap, Fx, al_cons(K, Accs), Cidxs);
                        false -> nil
                    end
                end
            end
    end.

%% Match Mode A update of `f64` acc `(k, pn)` at lane `delta`: `('ufma tx ty)` or `('ubin vop af t)` or nil.
% -spec xa_air_opt_lv_fr_upd_a(any(), any(), integer(), any(), any(), any()) -> any().
xa_air_opt_lv_fr_upd_a(La, Pn, Delta, Lp, Iv, Fx) ->
    Op = xa_air_opt_loop_def_op(La, Fx),
    As = xa_air_opt_loop_def_args(La, Fx),
    Av = [var, Pn],
    case ((Op =:= "l.fma") andalso (xa_list_len(As) =:= 3) andalso (al_nth(2, As) =:= Av)) of
        true -> Tx = xa_air_opt_lv_fr_tree(al_nth(0, As), Delta, Lp, Iv, Fx, 0),
        Ty = case al_truthy(Tx) of
            true -> xa_air_opt_lv_fr_tree(al_nth(1, As), Delta, Lp, Iv, Fx, 0);
            false -> nil
        end,
        case (al_truthy(Tx) andalso
            al_truthy(Ty) andalso
            al_truthy(al_nth(2, xa_air_opt_lv_fr_scan([Tx, Ty], nil, nil, nil, 0)))) of
            true -> [ufma, Tx, Ty];
            false -> nil
        end;
        false -> case ((xa_list_len(As) =:= 2) andalso
            ((Op =:= "l.fadd") orelse (Op =:= "l.fsub") orelse (Op =:= "l.fmul"))) of
            true -> Vop = xa_air_opt_lv_map_vop(Op, "f64"),
            Af = (al_nth(0, As) =:= Av),
            Bs = (al_nth(1, As) =:= Av),
            T0 = case (al_truthy(Af) andalso (not al_truthy(Bs))) of
                true -> xa_air_opt_lv_fr_tree(al_nth(1, As), Delta, Lp, Iv, Fx, 0);
                false -> case (al_truthy(Bs) andalso (not al_truthy(Af))) of
                    true -> xa_air_opt_lv_fr_tree(al_nth(0, As), Delta, Lp, Iv, Fx, 0);
                    false -> nil
                end
            end,
            case (al_truthy(T0) andalso al_truthy(al_nth(2, xa_air_opt_lv_fr_scan([T0], nil, nil, nil, 0)))) of
                true -> [ubin, Vop, Af, T0];
                false -> nil
            end;
            false -> nil
        end
    end.

%% Partition `accs` into `(d0-list . d1-list)` of `(k . upd)` for Mode A, or nil.
xa_air_opt_lv_fr_split_a(Accs, Hps, Lp, Iv, Fx, D0, D1) ->
    case (Accs =:= nil orelse Accs =:= []) of
        true -> al_cons(lists:reverse(D0), lists:reverse(D1));
        false ->
            K = al_car(Accs),
            Pn = al_nth(0, al_nth(K, Hps)),
            La = al_nth(K, al_at(Lp, 6)),
            U0 = xa_air_opt_lv_fr_upd_a(La, Pn, 0, Lp, Iv, Fx),
            U1 = case al_truthy(U0) of
                true -> nil;
                false -> xa_air_opt_lv_fr_upd_a(La, Pn, 1, Lp, Iv, Fx)
            end,
            case (not (U0 =:= nil orelse U0 =:= [])) of
                true -> xa_air_opt_lv_fr_split_a(al_cdr(Accs), Hps, Lp, Iv, Fx, al_cons(al_cons(K, U0), D0), D1);
                false -> case (not (U1 =:= nil orelse U1 =:= [])) of
                    true -> xa_air_opt_lv_fr_split_a(al_cdr(Accs), Hps, Lp, Iv, Fx, D0, al_cons(al_cons(K, U1), D1));
                    false -> nil
                end
            end
    end.

%% Pair every `(k0 . upd)` in `d0` with an unused matching `(k1 . upd)` in `d1`: list of `(list k0 k1 upd)` or nil.
xa_air_opt_lv_fr_pair_a(D0, D1, Used, Acc) ->
    case (D0 =:= nil orelse D0 =:= []) of
        true ->
            case (al_len(Used) =:= xa_list_len(D1)) of
                true -> lists:reverse(Acc);
                false -> nil
            end;
        false ->
            M = xa_air_opt_lv_fr_find_a(al_cdr(al_car(D0)), D1, Used),
            case (M =:= nil orelse M =:= []) of
                true -> nil;
                false ->
                    xa_air_opt_lv_fr_pair_a(
                        al_cdr(D0),
                        D1,
                        al_put(Used, M, true),
                        al_cons([al_car(al_car(D0)), M, al_cdr(al_car(D0))], Acc)
                    )
            end
    end.

%% Find first unused `(k1 . u1)` in `d1` with `u1 == want`, returning `k1` or nil.
xa_air_opt_lv_fr_find_a(Want, D1, Used) ->
    case (D1 =:= nil orelse D1 =:= []) of
        true -> nil;
        false -> case ((not maps:is_key(al_car(al_car(D1)), Used)) andalso (al_cdr(al_car(D1)) =:= Want)) of
            true -> al_car(al_car(D1));
            false -> xa_air_opt_lv_fr_find_a(Want, al_cdr(D1), Used)
        end
    end.

%% Match Mode B updates for `accs` (`step = 1`, `2..4` accs): list of `(list k sop af tree)` or nil.
xa_air_opt_lv_fr_match_b(Accs, Hps, Lp, Iv, Fx, Out) ->
    case (Accs =:= nil orelse Accs =:= []) of
        true -> lists:reverse(Out);
        false ->
            K = al_car(Accs),
            Pn = al_nth(0, al_nth(K, Hps)),
            Av = [var, Pn],
            La = al_nth(K, al_at(Lp, 6)),
            Op = xa_air_opt_loop_def_op(La, Fx),
            As = xa_air_opt_loop_def_args(La, Fx),
            Ok = ((xa_list_len(As) =:= 2) andalso ((Op =:= "l.fadd") orelse (Op =:= "l.fsub"))),
            Af = case al_truthy(Ok) of true -> (al_nth(0, As) =:= Av); false -> nil end,
            Bs = case al_truthy(Ok) of
                true ->
                    ((Op =:= "l.fadd") andalso (al_nth(1, As) =:= Av));
                false -> nil
            end,
            T0 = case (al_truthy(Af) andalso (not al_truthy(Bs))) of
                true -> xa_air_opt_lv_fr_tree(al_nth(1, As), 0, Lp, Iv, Fx, 0);
                false -> case (al_truthy(Bs) andalso (not al_truthy(Af))) of
                    true -> xa_air_opt_lv_fr_tree(al_nth(0, As), 0, Lp, Iv, Fx, 0);
                    false -> nil
                end
            end,
            case (al_truthy(T0) andalso al_truthy(al_nth(2, xa_air_opt_lv_fr_scan([T0], nil, nil, nil, 0)))) of
                true -> xa_air_opt_lv_fr_match_b(al_cdr(Accs), Hps, Lp, Iv, Fx, al_cons([K, Op, Af, T0], Out));
                false -> nil
            end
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

