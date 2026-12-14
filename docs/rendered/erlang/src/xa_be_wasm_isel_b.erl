% [Alien pure view (erlang) | 219 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_wasm_outlined_frame_p/2, xa_be_wasm_epi/3, xa_be_wasm_nf_scan_insts/10, xa_be_wasm_nf_scan_term/10, xa_be_wasm_nf_scan_blks/13, xa_be_wasm_nf_summaries/6, xa_be_wasm_nf_all_in_p/2, xa_be_wasm_nf_tail_rev/2, xa_be_wasm_nf_outside_seeds/3, xa_be_wasm_nf_tail_close/3, xa_be_wasm_nf_keep_not_bad/3, xa_be_wasm_nf_step/4, xa_be_wasm_nf_step_raw/4, xa_be_wasm_noframe_nat_set/3, xa_be_wasm_insts_no_sp_p/4, xa_be_wasm_all_sp_cold_p/4, xa_be_wasm_pro/3, xa_be_wasm_edge_idx/2, xa_be_wasm_label_level/2, xa_be_wasm_fwd_depth/4, xa_be_wasm_edge_copy/5, xa_be_wasm_edge/6, xa_be_wasm_back_edge/5, xa_be_wasm_edge_push/5, xa_be_wasm_edge_pop/3, xa_be_wasm_brif_p/3, xa_be_wasm_brif/5, xa_be_wasm_fall_p/3, xa_be_wasm_br_arm/6, xa_be_wasm_emit_br/5, xa_be_wasm_emit_ret/4, xa_be_wasm_ret_extra/5, xa_be_wasm_ret_after_call/4, xa_be_wasm_retguard/1, xa_be_wasm_rcall/3, xa_be_wasm_ricall/3, xa_be_wasm_emit_tailcall/4, xa_be_wasm_guard_ret/5, xa_be_wasm_stage_tail/5, xa_be_wasm_emit_tailcall_clo/4, xa_be_wasm_trap_fn/1, xa_be_wasm_lower_term/5, xa_be_wasm_emit_switch/6, xa_be_wasm_switch_arms/9, xa_be_wasm_op_supported_p/1, xa_be_wasm_fn_unsup/2, xa_be_wasm_unsup_blks/4, xa_be_wasm_unsup_rt_msg/2, xa_be_wasm_unsup_insts/4, xa_be_wasm_unsup_term/2, xa_be_wasm_data_lbl_known_p/2, xa_be_wasm_assign_locals/7, xa_be_wasm_assign_params/5, xa_be_wasm_assign_dsts/7, xa_be_wasm_assign_dlist/5, xa_be_wasm_seed_params/5, xa_be_wasm_inst_stage/2, xa_be_wasm_term_stage/2, xa_be_wasm_term_calls_p/3, xa_be_wasm_scan_fn/10, xa_be_wasm_native_reserve/1, xa_be_wasm_nat_leaf_set/2, xa_be_wasm_scan_insts/9, xa_be_wasm_bparams/4, xa_be_wasm_label_targets/5, xa_be_wasm_label_marks/6, xa_be_wasm_label_levels/5, xa_be_wasm_dispatch_plan/7, xa_be_wasm_insts_has_hnd_p/3, xa_be_wasm_fn_has_hnd_p/3, xa_be_wasm_mk_fx/5, xa_be_wasm_emit_blk/5, xa_be_wasm_emit_insts/7, xa_be_wasm_emit_blks/6, xa_be_wasm_open_blocks/2, xa_be_wasm_alloc_pro/3, xa_be_wasm_emit_dispatch/2, xa_be_wasm_init_slot_params/3, xa_be_wasm_emit_body/3, xa_be_wasm_compile_fn/5, xa_be_wasm_ns_count_insts/4, xa_be_wasm_ns_count/4, xa_be_wasm_ns_p/2, xa_be_wasm_ns_split/6, xa_be_wasm_ns_insts/7, xa_be_wasm_ns_blks/6, xa_be_wasm_nosimd_fn/1, xa_be_wasm_compile_fns/6, xa_be_wasm_vinfo/1, xa_be_wasm_vop_ty/2, xa_be_wasm_vfl_p/1, xa_be_wasm_vbin_code/2, xa_be_wasm_vpush2/6, xa_be_wasm_vfmm_code/2, xa_be_wasm_emit_v_i64mm/6, xa_be_wasm_emit_v_i8mul/5, xa_be_wasm_push_vbin/5, xa_be_wasm_emit_vbin/5, xa_be_wasm_push_vsqrt/4, xa_be_wasm_emit_vsqrt/4, xa_be_wasm_vlane_f64/6, xa_be_wasm_vlane_i64/6, xa_be_wasm_vconst_rep/4, xa_be_wasm_emit_vpack/4, xa_be_wasm_emit_vbcast/4, xa_be_wasm_emit_vextract/4, xa_be_wasm_emit_vmovemask/4, xa_be_wasm_emit_vwiden/4, xa_be_wasm_vred_i/8, xa_be_wasm_vred_f/8, xa_be_wasm_vred_stack/8, xa_be_wasm_vred_stack_op/2, xa_be_wasm_emit_vreduce/4, xa_be_wasm_simd_op_p/1, xa_be_wasm_vop_p/1, xa_be_wasm_v128_ty_p/1, xa_be_wasm_v_wide_dsts_p/1, xa_be_wasm_v_wide_ty_p/1, xa_be_wasm_v_wide_p/3, xa_be_wasm_peep_dead_rw/6, xa_be_wasm_peep_and_id/4, xa_be_wasm_peep_narrow_unscale/2, xa_be_wasm_nm_map/3, xa_be_wasm_shake_compact/4, xa_be_wasm_shake_compact_dbg/4, xa_be_wasm_imm_ret_round/4, xa_be_wasm_stamp_imm_fns/4, xa_be_wasm_sync_tsb_from_fp/2, xa_be_wasm_set_tsb_opt/3, xa_be_wasm_pro_zero_slots/4, xa_be_wasm_sync_tsb_opt/3, xa_be_wasm_est_nlocals/4, xa_be_wasm_mchk_alloc_seed/1, xa_be_wasm_mvn_obs_set/5, xa_be_wasm_nat_patch_spec/2, xa_be_wasm_patch_nat/4, xa_be_wasm_edge_copy_topo/5, xa_be_wasm_inlif_all_skipped_p/4, xa_be_wasm_scfg_try_select/8, xa_be_wasm_peep_narrow_load/3, xa_be_wasm_peep_ext_dup/3, xa_be_wasm_peep_i64_const/2, xa_be_wasm_clr_ext_loops2/3, xa_be_wasm_clr_scan_aff/6, xa_be_wasm_clr_assign_aff/9, xa_be_wasm_peep_feq_eqz/3, xa_be_wasm_rskip_plan/4, xa_be_wasm_slot_res_map_opt/7, xa_be_wasm_diet_strbuf_i64_routines/0, xa_be_wasm_diet_sget_routines/0, xa_be_wasm_exps_has_ty_p/2, xa_be_wasm_exp_params_at/6, xa_be_wasm_exp_params/5, xa_be_wasm_ffi_pvts/2]).

%% True when outlined shadow-frame prologue/epilogue helpers may be emitted strictly as a matched pair.
%% Disabled for functions with catch/try handlers (`has-hnd`) so `$fp`/`tprev` always use local-based restoration.
xa_be_wasm_outlined_frame_p(Fx, Mc) ->
    Ng = maps:get("noguard", Fx, nil),
    ((not al_truthy(maps:get("has-hnd", Fx, nil))) andalso
        (not al_null(xa_be_wasm_fn_info("__wasm_epi", Mc))) andalso
        (not al_null(xa_be_wasm_fn_info("__wasm_epi1", Mc))) andalso
        (not al_null(xa_be_wasm_fn_info(
            case al_truthy(Ng) of
                true -> "__wasm_pro_ng";
                false -> "__wasm_pro"
            end,
            Mc
        ))) andalso
        (not al_null(xa_be_wasm_fn_info(
            case al_truthy(Ng) of
                true -> "__wasm_pro0_ng";
                false -> "__wasm_pro0"
            end,
            Mc
        )))).

%% Emit the frame epilogue (`$ssp += nat` for `ssp-only`, `__wasm_epi` for outlined frames, else inline restore).
xa_be_wasm_epi(Fx, Mc, Acc) ->
    case (not al_truthy(maps:get("framed", Fx, nil))) of
        true -> Acc;
        false -> case al_truthy(maps:get("ssp-only", Fx, nil)) of
            true -> Nat = maps:get("nat", Fx, nil),
            F384 = maps:get("ssp384", Fx, nil),
            Cmp = xa_be_wasm_o(Mc, "compact"),
            UseOut = case Cmp of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (maps:get("nb", Fx, nil) > 8)
            end,
            E384 = case (al_truthy(UseOut) andalso al_truthy(F384)) of
                true -> xa_be_wasm_fn_info("__wasm_epi_ssp384", Mc);
                false -> nil
            end,
            Es = case (al_truthy(Cmp) andalso (E384 =:= nil orelse E384 =:= [])) of
                true -> xa_be_wasm_fn_info("__wasm_epi_ssp", Mc);
                false -> nil
            end,
            case (not (E384 =:= nil orelse E384 =:= [])) of
                true -> xa_obj_wasm_call(al_nth(0, E384), Acc);
                false -> case (not (Es =:= nil orelse Es =:= [])) of
                    true -> xa_be_wasm_asm(Acc, i32(Nat), call(al_nth(0, Es)));
                    false -> xa_be_wasm_asm(
                        Acc,
                        gget(xa_be_wasm_g_ssp()),
                        i64(
                            case al_truthy(F384) of
                                true -> 384;
                                false -> Nat
                            end
                        ),
                        op(124),
                        gset(xa_be_wasm_g_ssp())
                    )
                end
            end;
            false -> case al_truthy(xa_be_wasm_outlined_frame_p(Fx, Mc)) of
                true -> xa_obj_wasm_call(al_nth(0, xa_be_wasm_fn_info("__wasm_epi", Mc)), Acc);
                false -> A1 = xa_be_wasm_asm(
                    Acc,
                    lget(maps:get("tprev", Fx, nil)),
                    gset(xa_be_wasm_g_fp()),
                    lget(maps:get("tsb", Fx, nil)),
                    op(173),
                    i64(al_wrap((8 * al_wrap((maps:get("N", Fx, nil) + 2))))),
                    op(124),
                    gset(xa_be_wasm_g_ssp())
                ),
                case al_truthy(xa_be_wasm_o(Mc, "compact")) of
                    true -> xa_be_wasm_sync_tsb_from_fp(maps:get("ti", Fx, nil), A1);
                    false -> A1
                end
            end
        end
    end.

%% True when runtime callee `nm` is a non-recursive fatal error leaf (bounded one-shot exit depth, safe for `noframe-nat`).
% local
xa_be_wasm_nf_fatal_rt_p(Nm) ->
    ((Nm =:= "rt_err_i64_val") orelse
        (Nm =:= "rt_err_not_num") orelse
        (Nm =:= "rt_err_type") orelse
        (Nm =:= "rt_err_pair") orelse
        (Nm =:= "rt_wasm_error_str")).

%% Scan instructions of one block for acyclic bounded-depth `noframe-nat` analysis: tracks `(all-bad all-cs hot-bad hot-cs)`.
%% Under `cold-wrap`, safepoints in `(attrs cold)` blocks push their own `__wasm_pro`, so they are excluded from `hot-cs`.
xa_be_wasm_nf_scan_insts(Insts, I, N, ColdP, Known, Nogc, Ab, Ac, Hb, Hc) ->
    case (I >= N) of
        true -> [Ab, Ac, Hb, Hc];
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            case (not al_truthy(xa_be_a64_ev_call_op_p(Op))) of
                true -> xa_be_wasm_nf_scan_insts(Insts, al_wrap((I + 1)), N, ColdP, Known, Nogc, Ab, Ac, Hb, Hc);
                false ->
                    DirP = ((Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "call.rt")),
                    Nm = case al_truthy(DirP) of
                        true -> xa_air_v_callee_name(xa_air_inst_args(Ins));
                        false -> nil
                    end,
                    RtLeaf = case (Op =:= "call.rt") of
                        true ->
                            case is_list(Nm) of
                                true ->
                                    case xa_be_wasm_rt_nogc_p(Nm) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            xa_be_wasm_nf_fatal_rt_p(Nm)
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    KnownP = case al_truthy(DirP) of
                        true ->
                            (is_list(Nm) andalso (not al_null(maps:get(Nm, Known, nil))));
                        false -> nil
                    end,
                    CwrapSp = case al_truthy(ColdP) of true -> xa_be_wasm_safepoint_p(Ins, Nogc); false -> nil end,
                    Ab1 = case Ab of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            ((not al_truthy(RtLeaf)) andalso (not al_truthy(KnownP)))
                    end,
                    Ac1 = case (al_truthy(KnownP) andalso (not al_truthy(RtLeaf))) of
                        true -> al_cons(Nm, Ac);
                        false -> Ac
                    end,
                    Hb1 = case al_truthy(CwrapSp) of
                        true -> Hb;
                        false ->
                            case Hb of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    ((not al_truthy(RtLeaf)) andalso (not al_truthy(KnownP)))
                            end
                    end,
                    Hc1 = case (al_truthy(CwrapSp) orelse al_truthy(RtLeaf) orelse (not al_truthy(KnownP))) of
                        true -> Hc;
                        false -> al_cons(Nm, Hc)
                    end,
                    xa_be_wasm_nf_scan_insts(Insts, al_wrap((I + 1)), N, ColdP, Known, Nogc, Ab1, Ac1, Hb1, Hc1)
            end
    end.

%% Scan one terminator for `xa-be-wasm-noframe-nat-set`: tracks `(all-bad all-cs hot-bad hot-cs tail-cs)`.
%% Any tailcall lowered to `call` + `return` (under `--wasm-no-tail-call`, retguard, return-valtype mismatch, or
%% variadic callee) grows the native stack and goes into `all-cs`/`hot-cs`; true `return_call` edges go into `tail-cs`.
xa_be_wasm_nf_scan_term(Tm, FnRes, NoTcP, Mc, Known, Ab, Ac, Hb, Hc, Tc) ->
    case (Tm =:= nil orelse Tm =:= []) of
        true -> [Ab, Ac, Hb, Hc, Tc];
        false ->
            Op = al_str(xa_air_term_op(Tm)),
            case ((Op =:= "tailcall") orelse (Op =:= "tailcall.u") orelse (Op =:= "tailcall.rt")) of
                true -> Nm = xa_air_v_callee_name(xa_air_term_args(Tm)),
                RtLeaf = case (Op =:= "tailcall.rt") of
                    true ->
                        case is_list(Nm) of true -> xa_be_wasm_rt_nogc_p(Nm); false -> nil end;
                    false -> nil
                end,
                KnownP = (is_list(Nm) andalso (not al_null(maps:get(Nm, Known, nil)))),
                Bad = ((not al_truthy(RtLeaf)) andalso (not al_truthy(KnownP))),
                Info = case is_list(Nm) of
                    true -> xa_be_wasm_fn_info(Nm, Mc);
                    false -> nil
                end,
                Tg = xa_be_wasm_retguard(xa_air_term_attrs(Tm)),
                RealTc = ((not al_truthy(NoTcP)) andalso
                    (not (Info =:= nil orelse Info =:= [])) andalso
                    (Tg =:= nil orelse Tg =:= []) andalso
                    (FnRes =:= xa_be_wasm_info_rvts(Info)) andalso
                    (not al_truthy(xa_be_wasm_variadic_p(Nm, Mc)))),
                case (not (Tg =:= nil orelse Tg =:= [])) of
                    true -> [
                        true,
                        case (al_truthy(KnownP) andalso (not al_truthy(RtLeaf))) of
                            true -> al_cons(Nm, Ac);
                            false -> Ac
                        end,
                        true,
                        case (al_truthy(KnownP) andalso (not al_truthy(RtLeaf))) of
                            true -> al_cons(Nm, Hc);
                            false -> Hc
                        end,
                        Tc
                    ];
                    false -> case (not al_truthy(RealTc)) of
                        true -> Ac1 = case (al_truthy(KnownP) andalso (not al_truthy(RtLeaf))) of
                            true -> al_cons(Nm, Ac);
                            false -> Ac
                        end,
                        Hc1 = case (al_truthy(KnownP) andalso (not al_truthy(RtLeaf))) of
                            true -> al_cons(Nm, Hc);
                            false -> Hc
                        end,
                        [
                            case Ab of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Bad end,
                            Ac1,
                            case Hb of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Bad end,
                            Hc1,
                            Tc
                        ];
                        false -> Tc1 = case (al_truthy(KnownP) andalso (not al_truthy(RtLeaf))) of
                            true -> al_cons(Nm, Tc);
                            false -> Tc
                        end,
                        [
                            case Ab of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> Bad end,
                            Ac,
                            case Hb of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> Bad end,
                            Hc,
                            Tc1
                        ]
                    end
                end;
                false -> case (Op =:= "tailcall.clo") of
                    true -> [true, Ac, true, Hc, Tc];
                    false -> [Ab, Ac, Hb, Hc, Tc]
                end
            end
    end.

%% Scan all blocks of one function for `xa-be-wasm-noframe-nat-set`.
xa_be_wasm_nf_scan_blks(Blks, I, N, FnRes, NoTcP, Mc, Known, Nogc, Ab, Ac, Hb, Hc, Tc) ->
    case (I >= N) of
        true -> [Ab, Ac, Hb, Hc, Tc];
        false ->
            B = xa_air_v_blk_at(Blks, I),
            ColdP = xa_air_v_has_attr_p(xa_air_blk_attrs(B), "cold"),
            Insts = xa_air_blk_insts(B),
            R1 = xa_be_wasm_nf_scan_insts(Insts, 0, xa_air_v_ninsts(Insts), ColdP, Known, Nogc, Ab, Ac, Hb, Hc),
            R2 = xa_be_wasm_nf_scan_term(
                xa_air_blk_term(B),
                FnRes,
                NoTcP,
                Mc,
                Known,
                al_nth(0, R1),
                al_nth(1, R1),
                al_nth(2, R1),
                al_nth(3, R1),
                Tc
            ),
            xa_be_wasm_nf_scan_blks(
                Blks,
                al_wrap((I + 1)),
                N,
                FnRes,
                NoTcP,
                Mc,
                Known,
                Nogc,
                al_nth(0, R2),
                al_nth(1, R2),
                al_nth(2, R2),
                al_nth(3, R2),
                al_nth(4, R2)
            )
    end.

%% Build per-function call-depth summaries `(name all-bad all-cs hot-bad hot-cs tail-cs)` across `fns`.
xa_be_wasm_nf_summaries(Fns, Known, Nogc, NoTcP, Mc, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            F = al_car(Fns),
            Fnm = xa_air_fn_name(F),
            Info = case al_null(maps:get("fns", Mc, nil)) of
                true -> nil;
                false -> xa_be_wasm_fn_info(Fnm, Mc)
            end,
            FnRes = case (Info =:= nil orelse Info =:= []) of
                true -> xa_be_wasm_res_vts(xa_air_fn_rets(F));
                false -> xa_be_wasm_info_rvts(Info)
            end,
            Blks = xa_air_fn_blocks(F),
            R = xa_be_wasm_nf_scan_blks(
                Blks,
                0,
                xa_air_v_nblks(Blks),
                FnRes,
                NoTcP,
                Mc,
                Known,
                Nogc,
                nil,
                nil,
                nil,
                nil,
                nil
            ),
            xa_be_wasm_nf_summaries(al_cdr(Fns), Known, Nogc, NoTcP, Mc, al_cons(al_cons(Fnm, R), Acc))
    end.

%% True when every callee name in `cs` is present in set `prev`.
xa_be_wasm_nf_all_in_p(Cs, Prev) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> true;
        false -> case al_null(maps:get(al_car(Cs), Prev, nil)) of
            true -> nil;
            false -> xa_be_wasm_nf_all_in_p(al_cdr(Cs), Prev)
        end
    end.

%% Build reverse tail-call adjacency map `callee -> (callers ...)` from summaries `sums`.
xa_be_wasm_nf_tail_rev(Sums, Rev) ->
    case (Sums =:= nil orelse Sums =:= []) of
        true -> Rev;
        false ->
            S = al_car(Sums),
            xa_be_wasm_nf_tail_rev(al_cdr(Sums), xa_be_wasm_gc_add_callers(al_nth(5, S), al_nth(0, S), Rev))
    end.

%% Collect summary names absent from candidate set `cand` as worklist seeds for tail-closure pruning.
xa_be_wasm_nf_outside_seeds(Sums, Cand, Acc) ->
    case (Sums =:= nil orelse Sums =:= []) of
        true -> Acc;
        false ->
            Nm = al_nth(0, al_car(Sums)),
            xa_be_wasm_nf_outside_seeds(
                al_cdr(Sums),
                Cand,
                case al_null(maps:get(Nm, Cand, nil)) of
                    true -> al_cons(Nm, Acc);
                    false -> Acc
                end
            )
    end.

%% Greatest-fixpoint tail closure of `cand`: removes every function that can reach a node outside `cand` via
%% zero-weight tail-call edges (rejecting mixed `call` + `return_call` cycles like `F -> call G -> return_call F`).
xa_be_wasm_nf_tail_close(Sums, Cand, TailRev) ->
    Seeds = xa_be_wasm_nf_outside_seeds(Sums, Cand, nil),
    Bad = xa_be_wasm_gc_close(Seeds, TailRev, #{}),
    xa_be_wasm_nf_keep_not_bad(Sums, Bad, #{}).

%% Keep every summary name in `sums` absent from pruned set `bad`.
xa_be_wasm_nf_keep_not_bad(Sums, Bad, Acc) ->
    case (Sums =:= nil orelse Sums =:= []) of
        true -> Acc;
        false ->
            Nm = al_nth(0, al_car(Sums)),
            xa_be_wasm_nf_keep_not_bad(
                al_cdr(Sums),
                Bad,
                case al_null(maps:get(Nm, Bad, nil)) of
                    true -> al_put(Acc, Nm, true);
                    false -> Acc
                end
            )
    end.

%% One bottom-up bounded-depth step (`use-hot` selects hot-only non-tail edges for `cold-wrap`), closed under tail edges.
xa_be_wasm_nf_step(Sums, Prev, UseHot, TailRev) ->
    xa_be_wasm_nf_tail_close(Sums, xa_be_wasm_nf_step_raw(Sums, Prev, UseHot, #{}), TailRev).

%% Raw local depth check before tail-edge closure.
xa_be_wasm_nf_step_raw(Sums, Prev, UseHot, Acc) ->
    case (Sums =:= nil orelse Sums =:= []) of
        true -> Acc;
        false ->
            S = al_car(Sums),
            Nm = al_nth(0, S),
            Bad = case al_truthy(UseHot) of
                true -> al_nth(3, S);
                false -> al_nth(1, S)
            end,
            Cs = case al_truthy(UseHot) of
                true -> al_nth(4, S);
                false -> al_nth(2, S)
            end,
            xa_be_wasm_nf_step_raw(
                al_cdr(Sums),
                Prev,
                UseHot,
                case ((not al_truthy(Bad)) andalso al_truthy(xa_be_wasm_nf_all_in_p(Cs, Prev))) of
                    true -> al_put(Acc, Nm, true);
                    false -> Acc
                end
            )
    end.

%% Inter-procedural acyclic bounded-depth non-tail call sets `(hot-d0 hot-d2 all-d2)` for Wasm32 shadow-frame
%% elision (with zero-weight tail-edge closure so mixed call/tailcall cycles keep frames): `all-d2` needs zero
%% `nat` reserve when `K=S=R=0`; `hot-d0` (zero hot calls) and `hot-d2` (depth `<= 2`) enable cold-only shrink-wrap.
xa_be_wasm_noframe_nat_set(Fns, Nogc, Mc) ->
    Known = xa_be_wasm_fn_name_set(Fns, #{}),
    NoTcP = xa_be_wasm_o(Mc, "no-tail-call"),
    Sums = xa_be_wasm_nf_summaries(Fns, Known, Nogc, NoTcP, Mc, nil),
    Trev = xa_be_wasm_nf_tail_rev(Sums, #{}),
    D0 = xa_be_wasm_nf_step(Sums, #{}, nil, Trev),
    D1 = xa_be_wasm_nf_step(Sums, D0, nil, Trev),
    D2 = xa_be_wasm_nf_step(Sums, D1, nil, Trev),
    Hd0 = xa_be_wasm_nf_step(Sums, #{}, true, Trev),
    Hd2 = xa_be_wasm_nf_step(Sums, D1, true, Trev),
    [Hd0, Hd2, D2].

%% True when no instruction in `insts` is a safepoint under `nogc`.
xa_be_wasm_insts_no_sp_p(Insts, I, N, Nogc) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(xa_be_wasm_safepoint_p(xa_air_v_inst_at(Insts, I), Nogc)) of
            true -> nil;
            false -> xa_be_wasm_insts_no_sp_p(Insts, al_wrap((I + 1)), N, Nogc)
        end
    end.

%% True when every safepoint in `blks` lies inside an `(attrs cold)` block and no terminator has a ret-guard or
%% `tailcall.clo` (safe to shrink-wrap `__wasm_pro` / `__wasm_epi` strictly around cold safepoint instructions).
xa_be_wasm_all_sp_cold_p(Blks, I, N, Nogc) ->
    case (I >= N) of
        true -> true;
        false ->
            B = xa_air_v_blk_at(Blks, I),
            ColdP = xa_air_v_has_attr_p(xa_air_blk_attrs(B), "cold"),
            Tm = xa_air_blk_term(B),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            TmBad = ((not (Tm =:= nil orelse Tm =:= [])) andalso
                ((Top =:= "tailcall.clo") orelse (not al_null(xa_be_wasm_retguard(xa_air_term_attrs(Tm)))))),
            Insts = xa_air_blk_insts(B),
            case al_truthy(TmBad) of
                true -> nil;
                false -> case ((not al_truthy(ColdP)) andalso
                    (not al_truthy(xa_be_wasm_insts_no_sp_p(Insts, 0, xa_air_v_ninsts(Insts), Nogc)))) of
                    true -> nil;
                    false -> xa_be_wasm_all_sp_cold_p(Blks, al_wrap((I + 1)), N, Nogc)
                end
            end
    end.

%% Emit the frame prologue via outlined `__wasm_pro0` (strictly N=0, R=0, tot=16) or `__wasm_pro`, paired with epilogue.
xa_be_wasm_pro(Fx, Mc, Acc) ->
    case (not al_truthy(maps:get("framed", Fx, nil))) of
        true -> Acc;
        false ->
            N = maps:get("N", Fx, nil),
            Rb = maps:get("R", Fx, nil),
            Tot = al_wrap((al_wrap((8 * al_wrap((N + 2)))) + Rb)),
            Ng = maps:get("noguard", Fx, nil),
            OutP = xa_be_wasm_outlined_frame_p(Fx, Mc),
            case (al_truthy(OutP) andalso (N =:= 0) andalso (Rb =:= 0)) of
                true -> _Chk = case (Tot =:= 16) of
                    true -> true;
                    false -> error("xa-be-wasm: __wasm_pro0 requires tot == 16")
                end,
                xa_obj_wasm_call(
                    al_nth(0, xa_be_wasm_fn_info(
                        case al_truthy(Ng) of
                            true -> "__wasm_pro0_ng";
                            false -> "__wasm_pro0"
                        end,
                        Mc
                    )),
                    Acc
                );
                false -> case (al_truthy(OutP) andalso
                    al_truthy(maps:get("ssp-only", Fx, nil)) andalso
                    al_truthy(maps:get("ssp384", Fx, nil))) of
                    true -> xa_obj_wasm_call(
                        al_nth(0, xa_be_wasm_fn_info(
                            case al_truthy(Ng) of
                                true -> "__wasm_pro_ssp384_ng";
                                false -> "__wasm_pro_ssp384"
                            end,
                            Mc
                        )),
                        Acc
                    );
                    false -> case (al_truthy(OutP) andalso al_truthy(maps:get("ssp-only", Fx, nil))) of
                        true -> xa_be_wasm_asm(
                            Acc,
                            i32(maps:get("nat", Fx, nil)),
                            call(
                                al_nth(0, xa_be_wasm_fn_info(
                                    case al_truthy(Ng) of
                                        true -> "__wasm_pro_nat_ng";
                                        false -> "__wasm_pro_nat"
                                    end,
                                    Mc
                                ))
                            )
                        );
                        false -> case al_truthy(OutP) of
                            true -> Pinfo = xa_be_wasm_fn_info(
                                case al_truthy(Ng) of
                                    true -> "__wasm_pro_ng";
                                    false -> "__wasm_pro"
                                end,
                                Mc
                            ),
                            A0 = xa_be_wasm_asm(Acc, i32(Rb), i32(N), call(al_nth(0, Pinfo))),
                            case ((Rb > 0) andalso (al_len(maps:get("alloca", Fx, nil)) > 0)) of
                                true ->
                                    xa_be_wasm_asm(
                                        A0,
                                        ltee(maps:get("tsb", Fx, nil)),
                                        i32(Rb),
                                        op(107),
                                        lset(maps:get("tlow", Fx, nil))
                                    );
                                false -> xa_obj_wasm_local_set(maps:get("tsb", Fx, nil), A0)
                            end;
                            false -> Ta = maps:get("ta", Fx, nil),
                            Lim = case al_truthy(Ng) of
                                true -> xa_be_wasm_shadow_lo_mc(Mc);
                                false -> xa_be_wasm_shadow_soft_mc(Mc)
                            end,
                            Err = xa_be_wasm_fidx(
                                case al_truthy(Ng) of
                                    true -> "rt_wasm_stack_trap";
                                    false -> "rt_sb_stack_err"
                                end,
                                Mc
                            ),
                            A0_1 = xa_be_wasm_asm(
                                Acc,
                                gget(xa_be_wasm_g_ssp()),
                                i64(Tot),
                                op(125),
                                ltee(Ta),
                                i64(Lim),
                                op(83),
                                nil,
                                call(Err),
                                unreach(),
                                end_(),
                                lget(Ta),
                                op(167),
                                lset(maps:get("tlow", Fx, nil)),
                                lget(Ta),
                                i64(Rb),
                                op(124),
                                op(167),
                                lset(maps:get("tsb", Fx, nil)),
                                gget(xa_be_wasm_g_fp()),
                                lset(maps:get("tprev", Fx, nil)),
                                lget(maps:get("tsb", Fx, nil)),
                                lget(maps:get("tprev", Fx, nil)),
                                mem(55, 3, al_wrap((8 * al_wrap((N + 1))))),
                                lget(maps:get("tsb", Fx, nil)),
                                i64(N),
                                mem(55, 3, al_wrap((8 * N)))
                            ),
                            A1 = case (N > 0) of
                                true -> xa_be_wasm_asm(A0_1, lget(maps:get("tsb", Fx, nil)), i32(0), i32(al_wrap((8 * N))), mfill());
                                false -> A0_1
                            end,
                            _Th1 = A1,
                            _Th2 = xa_obj_wasm_local_get(maps:get("tsb", Fx, nil), _Th1),
                            _Th3 = xa_obj_wasm_op(173, _Th2),
                            _Th4 = xa_obj_wasm_i64_const(al_wrap((8 * al_wrap((N + 1)))), _Th3),
                            _Th5 = xa_obj_wasm_op(124, _Th4),
                            _Th6 = xa_obj_wasm_global_set(xa_be_wasm_g_fp(), _Th5),
                            _Th7 = xa_obj_wasm_local_get(Ta, _Th6),
                            xa_obj_wasm_global_set(xa_be_wasm_g_ssp(), _Th7)
                        end
                    end
                end
            end
    end.

%% Index of an edge target in the emitted block order.
xa_be_wasm_edge_idx(Bref, Fx) ->
    maps:get(xa_air_v_op_arg1(Bref), maps:get("bidx", Fx, nil), nil).

%% Number of structured labels already closed upon entering b.
xa_be_wasm_label_level(Fx, B) ->
    maps:get(B, maps:get("label-levels", Fx, nil), nil).

%% Translate a forward edge into its Wasm label depth, using `lstack` under structured CFG or failing closed.
xa_be_wasm_fwd_depth(Bi, J, D, Fx) ->
    Ls = maps:get("lstack", Fx, nil),
    case (not (Ls =:= nil orelse Ls =:= [])) of
        true -> xa_be_wasm_scfg_depth(blk, J, D, Ls);
        false ->
            Level = xa_be_wasm_label_level(Fx, J),
            case (Level =< xa_be_wasm_label_level(Fx, al_wrap((J - 1)))) of
                true -> error("xa-be-wasm: missing forward branch label");
                false -> al_wrap((al_wrap((al_wrap((Level - xa_be_wasm_label_level(Fx, Bi))) - 1)) + D))
            end
    end.

%% Emit the copy of an edge (sequential direct stores when conflict-free, else parallel stack copy).
xa_be_wasm_edge_copy(Bref, J, Fx, Mc, Acc) ->
    xa_be_wasm_edge_copy_opt(
        xa_air_v_op_arg2(Bref),
        maps:get(J, maps:get("bparams", Fx, nil), nil),
        Fx,
        Mc,
        Acc
    ).

%% Assign block-parameter locals and branch, omitting the jump on a top-level fallthrough.
xa_be_wasm_edge(Bref, Bi, D, Fx, Mc, Acc) ->
    J = xa_be_wasm_edge_idx(Bref, Fx),
    R = xa_be_wasm_edge_copy(Bref, J, Fx, Mc, Acc),
    A1 = al_car(R),
    al_cons(case ((J =:= al_wrap((Bi + 1))) andalso (D =:= 0)) of
    true -> A1;
    false -> case (J > Bi) of
        true -> xa_obj_wasm_br(xa_be_wasm_fwd_depth(Bi, J, D, Fx), A1);
        false -> xa_be_wasm_back_edge(Bi, J, D, Fx, A1)
    end
end, al_cdr(R)).

%% Jump back to the enclosing Wasm loop directly under structured CFG, or via `$tpc` dispatch for irreducible CFGs.
xa_be_wasm_back_edge(Bi, J, D, Fx, Acc) ->
    Ls = maps:get("lstack", Fx, nil),
    case (not (Ls =:= nil orelse Ls =:= [])) of
        true -> xa_obj_wasm_br(xa_be_wasm_scfg_depth(loop, J, D, Ls), Acc);
        false ->
            Route = maps:get("dispatch", Fx, nil),
            A1 = case (Route =:= nil orelse Route =:= []) of
                true -> Acc;
                false -> xa_obj_wasm_local_set(maps:get("tpc", Fx, nil), xa_obj_wasm_i32_const(maps:get(J, Route, nil), Acc))
            end,
            Depth = al_wrap((maps:get("nlabels", Fx, nil) - xa_be_wasm_label_level(Fx, Bi))),
            xa_obj_wasm_br(al_wrap((Depth + D)), A1)
    end.

%% Push edge arguments converted to the target parameters' valtypes.
xa_be_wasm_edge_push(Eargs, Params, Fx, Mc, Acc) ->
    case ((Eargs =:= nil orelse Eargs =:= []) andalso (Params =:= nil orelse Params =:= [])) of
        true -> al_cons(Acc, Mc);
        false -> case ((Eargs =:= nil orelse Eargs =:= []) orelse (Params =:= nil orelse Params =:= [])) of
            true -> error(("xa-be-wasm: block argument count mismatch in " ++ al_str(maps:get("name", Fx, nil))));
            false -> R = xa_be_wasm_op(al_car(Eargs), xa_be_wasm_lvt(al_car(Params), Fx), nil, Fx, Mc, Acc),
            xa_be_wasm_edge_push(al_cdr(Eargs), al_cdr(Params), Fx, al_cdr(R), al_car(R))
        end
    end.

%% Pop edge values into the target parameter locals or shadow slots (reverse order).
xa_be_wasm_edge_pop(Rparams, Fx, Acc) ->
    case (Rparams =:= nil orelse Rparams =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(Rparams),
            Srm = maps:get("slot-res", Fx, nil),
            Sk = case (Srm =:= nil orelse Srm =:= []) of
                true -> nil;
                false -> maps:get(Nm, Srm, nil)
            end,
            case (not (Sk =:= nil orelse Sk =:= [])) of
                true ->
                    Wm = maps:get("wslot-m", Fx, nil),
                    Wf = case (Wm =:= nil orelse Wm =:= []) of
                        true -> nil;
                        false -> maps:get(Sk, Wm, nil)
                    end,
                    xa_be_wasm_edge_pop(
                        al_cdr(Rparams),
                        Fx,
                        case (not (Wf =:= nil orelse Wf =:= [])) of
                            true -> xa_obj_wasm_call(Wf, Acc);
                            false ->
                                Ta = maps:get("ta", Fx, nil),
                                _Th1 = Acc,
                                _Th2 = xa_obj_wasm_local_set(Ta, _Th1),
                                _Th3 = xa_obj_wasm_local_get(maps:get("tsb", Fx, nil), _Th2),
                                _Th4 = xa_obj_wasm_local_get(Ta, _Th3),
                                xa_obj_wasm_mem(55, 3, al_wrap((8 * Sk)), _Th4)
                        end
                    );
                false -> xa_be_wasm_edge_pop(al_cdr(Rparams), Fx, xa_obj_wasm_local_set(xa_be_wasm_loc(Nm, Fx), Acc))
            end
    end.

%% A no-argument forward non-fallthrough edge (or structured back-edge) can branch on i32 directly via `br_if`.
xa_be_wasm_brif_p(Bref, Bi, Fx) ->
    J = xa_be_wasm_edge_idx(Bref, Fx),
    (al_null(xa_air_v_op_arg2(Bref)) andalso
        ((J > al_wrap((Bi + 1))) orelse ((not al_null(maps:get("lstack", Fx, nil))) andalso (J =< Bi)))).

%% Emit `br_if` to the compact label of a no-argument forward edge or structured loop header.
xa_be_wasm_brif(Bref, Bi, D, Fx, Acc) ->
    J = xa_be_wasm_edge_idx(Bref, Fx),
    case (J =< Bi) of
        true -> xa_obj_wasm_br_if(xa_be_wasm_scfg_depth(loop, J, D, maps:get("lstack", Fx, nil)), Acc);
        false -> xa_obj_wasm_br_if(xa_be_wasm_fwd_depth(Bi, J, D, Fx), Acc)
    end.

%% An edge to the next emitted block can fall through after assigning its arguments.
xa_be_wasm_fall_p(Bref, Bi, Fx) ->
    (xa_be_wasm_edge_idx(Bref, Fx) =:= al_wrap((Bi + 1))).

%% Emit a conditional arm, treating the immediate successor as fallthrough out of the `if`.
xa_be_wasm_br_arm(Bref, Bi, D, Fx, Mc, Acc) ->
    case al_truthy(xa_be_wasm_fall_p(Bref, Bi, Fx)) of
        true -> xa_be_wasm_edge_copy(Bref, al_wrap((Bi + 1)), Fx, Mc, Acc);
        false -> xa_be_wasm_edge(Bref, Bi, D, Fx, Mc, Acc)
    end.

%% Emit a top-level conditional terminator, folding same-target `select`, negated treed comparisons, and `br_if` polarity.
xa_be_wasm_emit_br(Args, Bi, Fx, Mc, Acc) ->
    C0 = al_nth(0, Args),
    Bt = al_nth(1, Args),
    Bf = al_nth(2, Args),
    Sel = xa_be_wasm_emit_br_select(C0, Bt, Bf, Bi, Fx, Mc, Acc),
    case (not (Sel =:= nil orelse Sel =:= [])) of
        true -> Sel;
        false ->
            Tf = xa_be_wasm_fall_p(Bt, Bi, Fx),
            Ff = xa_be_wasm_fall_p(Bf, Bi, Fx),
            BtBi = xa_be_wasm_brif_p(Bt, Bi, Fx),
            BfBi = xa_be_wasm_brif_p(Bf, Bi, Fx),
            case (al_truthy(BtBi) andalso al_truthy(BfBi) andalso al_truthy(xa_be_wasm_br_prefer_inv_p(C0, Fx))) of
                true -> R0 = xa_be_wasm_push_br_cond(C0, true, Fx, Mc, Acc),
                xa_be_wasm_edge(Bt, Bi, 0, Fx, al_cdr(R0), xa_be_wasm_brif(Bf, Bi, 0, Fx, al_car(R0)));
                false -> case al_truthy(BtBi) of
                    true -> R0_1 = xa_be_wasm_push_br_cond(C0, nil, Fx, Mc, Acc),
                    xa_be_wasm_edge(Bf, Bi, 0, Fx, al_cdr(R0_1), xa_be_wasm_brif(Bt, Bi, 0, Fx, al_car(R0_1)));
                    false -> case al_truthy(BfBi) of
                        true -> R0_2 = xa_be_wasm_push_br_cond(C0, true, Fx, Mc, Acc),
                        xa_be_wasm_edge(Bt, Bi, 0, Fx, al_cdr(R0_2), xa_be_wasm_brif(Bf, Bi, 0, Fx, al_car(R0_2)));
                        false -> case (al_truthy(Ff) andalso al_null(xa_air_v_op_arg2(Bf))) of
                            true -> R0_3 = xa_be_wasm_push_br_cond(C0, nil, Fx, Mc, Acc),
                            R1 = xa_be_wasm_br_arm(Bt, Bi, 1, Fx, al_cdr(R0_3), xa_obj_wasm_if(64, al_car(R0_3))),
                            al_cons(xa_obj_wasm_end(al_car(R1)), al_cdr(R1));
                            false -> case (al_truthy(Tf) andalso al_null(xa_air_v_op_arg2(Bt))) of
                                true -> R0_4 = xa_be_wasm_push_br_cond(C0, true, Fx, Mc, Acc),
                                R1_1 = xa_be_wasm_br_arm(Bf, Bi, 1, Fx, al_cdr(R0_4), xa_obj_wasm_if(64, al_car(R0_4))),
                                al_cons(xa_obj_wasm_end(al_car(R1_1)), al_cdr(R1_1));
                                false -> R0_5 = xa_be_wasm_push_br_cond(C0, nil, Fx, Mc, Acc),
                                R1_2 = xa_be_wasm_br_arm(Bt, Bi, 1, Fx, al_cdr(R0_5), xa_obj_wasm_if(64, al_car(R0_5))),
                                R2 = xa_be_wasm_br_arm(Bf, Bi, 1, Fx, al_cdr(R1_2), xa_obj_wasm_else(al_car(R1_2))),
                                A1 = xa_obj_wasm_end(al_car(R2)),
                                al_cons(case (al_truthy(Tf) orelse al_truthy(Ff)) of
    true -> A1;
    false -> xa_obj_wasm_unreachable(A1)
end, al_cdr(R2))
                            end
                        end
                    end
                end
            end
    end.

%% Lower `ret vals`: primary result, extra results into $mv globals, $mvn, frame pop, return.
xa_be_wasm_emit_ret(Vals, Fx, Mc, Acc) ->
    Res = maps:get("res", Fx, nil),
    R0 = case (Res =:= nil orelse Res =:= []) of
        true -> al_cons(Acc, Mc);
        false -> case (Vals =:= nil orelse Vals =:= []) of
            true -> al_cons(xa_be_wasm_conv(126, al_car(Res), xa_obj_wasm_i64_const(7, Acc)), Mc);
            false -> xa_be_wasm_op(al_car(Vals), al_car(Res), nil, Fx, Mc, Acc)
        end
    end,
    R1 = xa_be_wasm_ret_extra(
        case (Vals =:= nil orelse Vals =:= []) of
            true -> nil;
            false -> al_cdr(Vals)
        end,
        1,
        Fx,
        al_cdr(R0),
        al_car(R0)
    ),
    Cnt = case (Vals =:= nil orelse Vals =:= []) of
        true -> 1;
        false -> xa_list_len(Vals)
    end,
    SkipMvn = case (Cnt =:= 1) of
        true ->
            case (Res =:= nil orelse Res =:= []) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (al_car(Res) =:= 124) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (al_car(Res) =:= 125) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case maps:get("sv-nomv", Fx, nil) of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            (not al_truthy(maps:get("mvn-obs", Fx, nil)))
                                    end
                            end
                    end
            end;
        false -> nil
    end,
    E1 = case (al_truthy(maps:get("framed", Fx, nil)) andalso
        (not al_truthy(maps:get("ssp-only", Fx, nil))) andalso
        (Cnt =:= 1) andalso
        (not al_truthy(SkipMvn)) andalso
        al_truthy(xa_be_wasm_outlined_frame_p(Fx, al_cdr(R1)))) of
        true -> xa_be_wasm_fn_info("__wasm_epi1", al_cdr(R1));
        false -> nil
    end,
    case (not (E1 =:= nil orelse E1 =:= [])) of
        true -> al_cons(xa_obj_wasm_return(xa_obj_wasm_call(al_nth(0, E1), al_car(R1))), al_cdr(R1));
        false -> case al_truthy(SkipMvn) of
            true -> al_cons(xa_obj_wasm_return(xa_be_wasm_epi(Fx, al_cdr(R1), al_car(R1))), al_cdr(R1));
            false -> al_cons(begin
    _Th1 = al_car(R1),
    _Th2 = xa_obj_wasm_i32_const(Cnt, _Th1),
    _Th3 = xa_obj_wasm_global_set(xa_be_wasm_g_mvn(), _Th2),
    _Th4 = xa_be_wasm_epi(Fx, al_cdr(R1), _Th3),
    xa_obj_wasm_return(_Th4)
end, al_cdr(R1))
        end
    end.

%% Store extra results into $mv_k (as raw 64-bit words).
xa_be_wasm_ret_extra(Vals, K, Fx, Mc, Acc) ->
    case ((Vals =:= nil orelse Vals =:= []) orelse (K > 7)) of
        true -> al_cons(Acc, Mc);
        false ->
            Vt = xa_be_wasm_vt(xa_be_wasm_opty(al_car(Vals), Fx)),
            R = xa_be_wasm_op(
                al_car(Vals),
                case (Vt =:= 124) of
                    true -> 124;
                    false -> 126
                end,
                nil,
                Fx,
                Mc,
                Acc
            ),
            A1 = xa_obj_wasm_global_set(
                xa_be_wasm_g_mv(K),
                case (Vt =:= 124) of
                    true -> al_cons(189, al_car(R));
                    false -> al_car(R)
                end
            ),
            xa_be_wasm_ret_extra(al_cdr(Vals), al_wrap((K + 1)), Fx, al_cdr(R), A1)
    end.

%% After a non-tail call left a primary result of valtype pvt, convert it to this function's result and return.
xa_be_wasm_ret_after_call(Pvt, Fx, Mc, Acc) ->
    Res = maps:get("res", Fx, nil),
    A1 = case (Res =:= nil orelse Res =:= []) of
        true -> case (Pvt =:= nil orelse Pvt =:= []) of
            true -> Acc;
            false -> xa_obj_wasm_drop(Acc)
        end;
        false -> case (Pvt =:= nil orelse Pvt =:= []) of
            true -> xa_be_wasm_conv(126, al_car(Res), xa_obj_wasm_i64_const(7, Acc));
            false -> xa_be_wasm_conv(Pvt, al_car(Res), Acc)
        end
    end,
    _Th1 = A1,
    _Th2 = xa_be_wasm_epi(Fx, Mc, _Th1),
    xa_obj_wasm_return(_Th2).

%% Retguard code for a tailcall attribute list (0 = MV truncation only, nil = none).
xa_be_wasm_retguard(Attrs) ->
    xa_be_a64_retguard_code(Attrs).

%% Tail call f: `return_call`, or `call` + `return` under --wasm-no-tail-call (hosts without the tail-call proposal).
xa_be_wasm_rcall(F, Mc, Acc) ->
    case al_truthy(xa_be_wasm_o(Mc, "no-tail-call")) of
        true -> xa_obj_wasm_return(xa_obj_wasm_call(F, Acc));
        false -> xa_obj_wasm_return_call(F, Acc)
    end.

%% Tail call through the closure table at type ty: `return_call_indirect`, or `call_indirect` + `return`.
xa_be_wasm_ricall(Ty, Mc, Acc) ->
    case al_truthy(xa_be_wasm_o(Mc, "no-tail-call")) of
        true -> xa_obj_wasm_return(xa_obj_wasm_call_indirect(Ty, Acc));
        false -> xa_obj_wasm_return_call_indirect(Ty, Acc)
    end.

%% Lower tailcall / tailcall.u: wasm `return_call` (call + return under --wasm-no-tail-call) when result types
%% match, O(1) guarded tailcall when `tg` is set and tail calls are enabled, else call + return.
xa_be_wasm_emit_tailcall(Tm, Fx, Mc, Acc) ->
    Args = xa_air_term_args(Tm),
    Nm = xa_air_v_callee_name(Args),
    Info = xa_be_wasm_fn_info(Nm, Mc),
    _ = case (Info =:= nil orelse Info =:= []) of
        true -> error(("unsupported on wasm32: tail call to unknown function " ++ al_str(Nm)));
        false -> true
    end,
    Res = maps:get("res", Fx, nil),
    Same = (Res =:= xa_be_wasm_info_rvts(Info)),
    Tg = xa_be_wasm_retguard(xa_air_term_attrs(Tm)),
    NonVar = (not al_truthy(xa_be_wasm_variadic_p(Nm, Mc))),
    case (al_truthy(Same) andalso (Tg =:= nil orelse Tg =:= []) andalso al_truthy(NonVar)) of
        true -> R = xa_be_wasm_ops(al_cdr(Args), xa_be_wasm_info_pvts(Info), Fx, Mc, Acc),
        case al_truthy(xa_be_wasm_o(al_cdr(R), "no-tail-call")) of
            true ->
                al_cons(begin
    _Th1 = al_car(R),
    _Th2 = xa_obj_wasm_call(al_nth(0, Info), _Th1),
    _Th3 = xa_be_wasm_epi(Fx, al_cdr(R), _Th2),
    xa_obj_wasm_return(_Th3)
end, al_cdr(R));
            false -> al_cons(xa_obj_wasm_return_call(al_nth(0, Info), xa_be_wasm_epi(Fx, al_cdr(R), al_car(R))), al_cdr(R))
        end;
        false -> case (al_truthy(Same) andalso
            (not (Tg =:= nil orelse Tg =:= [])) andalso
            al_truthy(NonVar) andalso
            (not al_truthy(xa_be_wasm_o(Mc, "no-tail-call"))) andalso
            (Res =:= [126]) andalso
            al_truthy(xa_be_wasm_has_tg_p(Mc))) of
            true -> A0 = xa_be_wasm_asm(Acc, gget(xa_be_wasm_g_tg_ssp()), xa_be_wasm_tg_after_ssp(Fx), op(81), nil),
            R1 = xa_be_wasm_ops(al_cdr(Args), xa_be_wasm_info_pvts(Info), Fx, Mc, A0),
            A1 = begin
                _Th1_1 = al_car(R1),
                _Th2_1 = xa_be_wasm_epi(Fx, al_cdr(R1), _Th1_1),
                _Th3_1 = xa_be_wasm_tg_upd(Tg, _Th2_1),
                _Th4 = xa_obj_wasm_return_call(al_nth(0, Info), _Th3_1),
                xa_obj_wasm_end(_Th4)
            end,
            R2 = xa_be_wasm_ops(al_cdr(Args), xa_be_wasm_info_pvts(Info), Fx, al_cdr(R1), A1),
            A2 = begin
                _Th1_2 = al_car(R2),
                _Th2_2 = xa_be_wasm_epi(Fx, al_cdr(R2), _Th1_2),
                _Th3_2 = xa_be_wasm_tg_owner_enter(Tg, Fx, _Th2_2),
                _Th4_1 = xa_obj_wasm_call(al_nth(0, Info), _Th3_2),
                xa_be_wasm_tg_owner_exit(Fx, al_cdr(R2), _Th4_1)
            end,
            al_cons(A2, al_cdr(R2));
            false -> Cr = xa_be_wasm_emit_call_core(Nm, al_cdr(Args), Fx, Mc, Acc),
            al_cons(xa_be_wasm_guard_ret(
    Tg,
    al_nth(2, Cr),
    Fx,
    al_nth(1, Cr),
    xa_be_wasm_call_legacy(Info, al_nth(0, Cr))
), al_nth(1, Cr))
        end
    end.

%% Apply an optional return guard to the call result on the stack, then return it.
xa_be_wasm_guard_ret(Tg, Pvt, Fx, Mc, Acc) ->
    case ((Tg =:= nil orelse Tg =:= []) orelse (Pvt =:= nil orelse Pvt =:= [])) of
        true -> xa_be_wasm_ret_after_call(Pvt, Fx, Mc, Acc);
        false ->
            A1 = case (Tg =:= 0) of
                true -> Acc;
                false ->
                    _Th1 = Acc,
                    _Th2 = xa_be_wasm_conv(Pvt, 126, _Th1),
                    _Th3 = xa_obj_wasm_i64_const(Tg, _Th2),
                    xa_obj_wasm_call(al_nth(0, xa_be_wasm_fn_info("rt_wasm_retguard", Mc)), _Th3)
            end,
            _Th1_1 = A1,
            _Th2_1 = xa_obj_wasm_i32_const(1, _Th1_1),
            _Th3_1 = xa_obj_wasm_global_set(xa_be_wasm_g_mvn(), _Th2_1),
            xa_be_wasm_ret_after_call(
                case (Tg =:= 0) of
                    true -> Pvt;
                    false -> 126
                end,
                Fx,
                Mc,
                _Th3_1
            )
    end.

%% Stage a tail-call handoff. The thunk consumes this buffer before the next safepoint.
xa_be_wasm_stage_tail(Args, J, Fx, Mc, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(Acc, Mc);
        false ->
            A0 = xa_be_wasm_addr32("rt_wasm_tail_argv", (8 * J), Acc),
            R = xa_be_wasm_op(al_car(Args), 126, nil, Fx, Mc, A0),
            xa_be_wasm_stage_tail(
                al_cdr(Args),
                al_wrap((J + 1)),
                Fx,
                al_cdr(R),
                xa_obj_wasm_mem(55, 3, 0, al_car(R))
            )
    end.

%% Lower tailcall.clo: true `return_call_indirect` (including O(1) guarded chains), or guarded call + return.
xa_be_wasm_emit_tailcall_clo(Tm, Fx, Mc, Acc) ->
    Args = xa_air_term_args(Tm),
    Cargs = al_cdr(Args),
    Tg = xa_be_wasm_retguard(xa_air_term_attrs(Tm)),
    Argc = xa_list_len(Cargs),
    CanTc = ((not al_truthy(xa_be_wasm_o(Mc, "no-tail-call"))) andalso
        (Argc =< 1024) andalso
        (maps:get("res", Fx, nil) =:= [126])),
    TailP = case al_truthy(CanTc) of true -> (Tg =:= nil orelse Tg =:= []); false -> nil end,
    TgTc = case al_truthy(CanTc) of
        true ->
            case (not (Tg =:= nil orelse Tg =:= [])) of true -> xa_be_wasm_has_tg_p(Mc); false -> nil end;
        false -> nil
    end,
    R1 = case (al_truthy(TailP) orelse al_truthy(TgTc)) of
        true -> xa_be_wasm_stage_tail(Cargs, 0, Fx, Mc, Acc);
        false -> xa_be_wasm_stage(Cargs, 0, Fx, Mc, Acc)
    end,
    R2 = xa_be_wasm_clo_callee(
        al_car(Args),
        Argc,
        case TailP of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> TgTc end,
        Fx,
        al_cdr(R1),
        al_car(R1)
    ),
    case al_truthy(TailP) of
        true -> al_cons(xa_be_wasm_ricall(xa_be_wasm_clo_type(), al_cdr(R2), xa_be_wasm_epi(Fx, al_cdr(R2), al_car(R2))), al_cdr(R2));
        false -> case al_truthy(TgTc) of
            true -> Ta = maps:get("ta", Fx, nil),
            Ti2 = maps:get("ti2", Fx, nil),
            Cty = xa_be_wasm_clo_type(),
            al_cons(xa_be_wasm_asm(
    al_car(R2),
    lset(Ti2),
    op(26),
    op(26),
    op(26),
    xa_be_wasm_epi(Fx, al_cdr(R2)),
    gget(xa_be_wasm_g_tg_ssp()),
    gget(xa_be_wasm_g_ssp()),
    op(81),
    nil,
    xa_be_wasm_tg_upd(Tg),
    lget(Ta),
    xa_be_wasm_addr32("rt_wasm_tail_argv", 0),
    i32(Argc),
    lget(Ti2),
    xa_obj_wasm_return_call_indirect(Cty),
    end_(),
    xa_be_wasm_tg_owner_enter(Tg, Fx),
    lget(Ta),
    xa_be_wasm_addr32("rt_wasm_tail_argv", 0),
    i32(Argc),
    lget(Ti2),
    xa_obj_wasm_call_indirect(Cty),
    xa_be_wasm_tg_owner_exit(Fx, al_cdr(R2))
), al_cdr(R2));
            false -> al_cons(xa_be_wasm_guard_ret(
    Tg,
    126,
    Fx,
    al_cdr(R2),
    xa_obj_wasm_call_indirect(xa_be_wasm_clo_type(), al_car(R2))
), al_cdr(R2))
        end
    end.

%% Map a trap kind to its runtime error routine.
xa_be_wasm_trap_fn(Kind) ->
    case (Kind =:= "user_str") of
        true -> "rt_wasm_error_str";
        false -> xa_be_a64_trap_label(Kind)
    end.

%% Lower a block's terminator at the outer level of its structured body.
xa_be_wasm_lower_term(Tm, Bi, Fx, Mc, Acc) ->
    Op = al_str(xa_air_term_op(Tm)),
    Args = xa_air_term_args(Tm),
    case (Op =:= "jump") of
        true -> xa_be_wasm_edge(al_car(Args), Bi, 0, Fx, Mc, Acc);
        false -> case (Op =:= "br") of
            true -> xa_be_wasm_emit_br(Args, Bi, Fx, Mc, Acc);
            false -> case (Op =:= "switch") of
                true -> xa_be_wasm_emit_switch(Args, Bi, 0, Fx, Mc, Acc);
                false -> case (Op =:= "ret") of
                    true -> Res = maps:get("res", Fx, nil),
                    case (not al_pairp(al_cdr(Res))) of
                        true -> xa_be_wasm_emit_ret(Args, Fx, Mc, Acc);
                        false ->
                            R = xa_be_wasm_ops(Args, Res, Fx, Mc, Acc),
                            al_cons(xa_obj_wasm_return(xa_be_wasm_epi(Fx, al_cdr(R), al_car(R))), al_cdr(R))
                    end;
                    false -> case ((Op =:= "tailcall") orelse (Op =:= "tailcall.u")) of
                        true -> xa_be_wasm_emit_tailcall(Tm, Fx, Mc, Acc);
                        false -> case (Op =:= "tailcall.rt") of
                            true -> xa_be_wasm_emit_tailcall(Tm, Fx, Mc, Acc);
                            false -> case (Op =:= "tailcall.clo") of
                                true -> xa_be_wasm_emit_tailcall_clo(Tm, Fx, Mc, Acc);
                                false -> case (Op =:= "trap") of
                                    true -> Kind = al_str(xa_air_v_op_arg1(al_car(Args))),
                                    case (Kind =:= "user") of
                                        true -> Targs = al_cdr(Args),
                                        R_1 = xa_be_wasm_stage(Targs, 0, Fx, Mc, Acc),
                                        al_cons(begin
    _Th1 = al_car(R_1),
    _Th2 = xa_obj_wasm_i64_const(xa_list_len(Targs), _Th1),
    _Th3 = xa_be_wasm_argv32(Fx, _Th2),
    _Th4 = xa_obj_wasm_op(173, _Th3),
    _Th5 = xa_obj_wasm_call(al_nth(0, xa_be_wasm_fn_info("rt_b_error", al_cdr(R_1))), _Th4),
    xa_obj_wasm_unreachable(_Th5)
end, al_cdr(R_1));
                                        false -> Fnm = xa_be_wasm_trap_fn(Kind),
                                        Info = xa_be_wasm_fn_info(Fnm, Mc),
                                        _ = case (Info =:= nil orelse Info =:= []) of
                                            true -> error(("unsupported on wasm32: trap stub " ++ Fnm));
                                            false -> true
                                        end,
                                        Np = xa_list_len(al_nth(1, Info)),
                                        R_2 = xa_be_wasm_ops(xa_be_wasm_take_pad(al_cdr(Args), Np, nil), xa_be_wasm_info_pvts(Info), Fx, Mc, Acc),
                                        A1 = xa_obj_wasm_call(al_nth(0, Info), al_car(R_2)),
                                        A2 = case al_null(xa_be_wasm_info_rvt(Info)) of
                                            true -> A1;
                                            false -> xa_obj_wasm_drop(A1)
                                        end,
                                        al_cons(xa_obj_wasm_unreachable(A2), al_cdr(R_2))
                                    end;
                                    false -> case (Op =:= "unreachable") of
                                        true -> al_cons(xa_obj_wasm_unreachable(xa_obj_wasm_call(al_nth(0, xa_be_wasm_fn_info("rt_err_type", Mc)), Acc)), Mc);
                                        false -> error(("unsupported on wasm32: AIR terminator " ++ Op))
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when a switch edge `bref` has no edge args and a direct Wasm label depth (forward incl. `bi + 1`, or structured loop).
% local
xa_be_wasm_sw_direct_p(Bref, Bi, Fx) ->
    J = xa_be_wasm_edge_idx(Bref, Fx),
    (al_null(xa_air_v_op_arg2(Bref)) andalso
        ((J > Bi) orelse ((not al_null(maps:get("lstack", Fx, nil))) andalso (J =< Bi)))).

%% Compute the Wasm branch depth of direct switch edge `bref` from block `bi` at extra nesting `d`.
% local
xa_be_wasm_sw_depth(Bref, Bi, D, Fx) ->
    J = xa_be_wasm_edge_idx(Bref, Fx),
    case (J =< Bi) of
        true -> xa_be_wasm_scfg_depth(loop, J, D, maps:get("lstack", Fx, nil));
        false -> xa_be_wasm_fwd_depth(Bi, J, D, Fx)
    end.

%% Scan switch arms for `br_table` eligibility: returns `(list km min-k max-k)` or nil.
% local
xa_be_wasm_sw_scan(Arms, Valp, Bi, Fx, Km, Lo, Hi) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true ->
            case ((al_len(Km) >= 4) andalso
                (not (Lo =:= nil orelse Lo =:= [])) andalso
                (not (Hi =:= nil orelse Hi =:= [])) andalso
                ((Hi - Lo) =< 255) andalso
                ((Hi - Lo) =< al_wrap((3 * al_len(Km))))) of
                true -> [Km, Lo, Hi];
                false -> nil
            end;
        false ->
            Arm = al_car(Arms),
            Key = xa_air_v_op_arg1(Arm),
            Bref = xa_air_v_op_arg2(Arm),
            case (is_number(Key) andalso
                (not is_float(Key)) andalso
                ((not al_truthy(Valp)) orelse al_truthy(xa_be_a64_fixnum_fits(Key))) andalso
                al_truthy(xa_be_wasm_sw_direct_p(Bref, Bi, Fx))) of
                true ->
                    Km2 = case al_null(maps:get(Key, Km, nil)) of
                        true -> al_put(Km, Key, Bref);
                        false -> Km
                    end,
                    Lo2 = case ((Lo =:= nil orelse Lo =:= []) orelse (Key < Lo)) of
                        true -> Key;
                        false -> Lo
                    end,
                    Hi2 = case ((Hi =:= nil orelse Hi =:= []) orelse (Key > Hi)) of
                        true -> Key;
                        false -> Hi
                    end,
                    xa_be_wasm_sw_scan(al_cdr(Arms), Valp, Bi, Fx, Km2, Lo2, Hi2);
                false -> nil
            end
    end.

%% Build dense `br_table` depth list for keys `k .. hi` in order, using `def-d` for gaps.
% local
xa_be_wasm_sw_depths(K, Hi, Km, Bi, D2, DefD, Fx, Acc) ->
    case (K > Hi) of
        true -> lists:reverse(Acc);
        false ->
            Bref = maps:get(K, Km, nil),
            Dp = case (Bref =:= nil orelse Bref =:= []) of
                true -> DefD;
                false -> xa_be_wasm_sw_depth(Bref, Bi, D2, Fx)
            end,
            xa_be_wasm_sw_depths((K + 1), Hi, Km, Bi, D2, DefD, Fx, al_cons(Dp, Acc))
    end.

%% Emit O(1) `br_table` dispatch for dense integer or tagged-fixnum `switch` (using `i64.rotr 3` for `val` tags).
% local
xa_be_wasm_sw_emit_table(Scrut, Valp, Plan, Dflt, Bi, D, Fx, Mc, Acc) ->
    Km = al_nth(0, Plan),
    Lo = al_nth(1, Plan),
    Hi = al_nth(2, Plan),
    Span = (Hi - Lo),
    DirDef = xa_be_wasm_sw_direct_p(Dflt, Bi, Fx),
    D2 = case al_truthy(DirDef) of
        true -> D;
        false -> al_wrap((D + 1))
    end,
    DefD = case al_truthy(DirDef) of
        true -> xa_be_wasm_sw_depth(Dflt, Bi, D, Fx);
        false -> 0
    end,
    Depths = xa_be_wasm_sw_depths(Lo, Hi, Km, Bi, D2, DefD, Fx, nil),
    Ta = maps:get("ta", Fx, nil),
    A0 = case al_truthy(DirDef) of
        true -> Acc;
        false -> xa_obj_wasm_block(64, Acc)
    end,
    R0 = xa_be_wasm_op(Scrut, 126, nil, Fx, Mc, A0),
    Base = case al_truthy(Valp) of
        true -> (Lo * 8);
        false -> Lo
    end,
    A1 = case (Base == 0) of
        true -> al_car(R0);
        false -> al_cons(125, xa_obj_wasm_i64_const(Base, al_car(R0)))
    end,
    A2 = case al_truthy(Valp) of
        true -> al_cons(138, xa_obj_wasm_i64_const(3, A1));
        false -> A1
    end,
    A3 = xa_be_wasm_asm(
        A2,
        ltee(Ta),
        i64(Span),
        op(86),
        xa_obj_wasm_br_if(DefD),
        lget(Ta),
        op(167),
        xa_obj_wasm_br_table(Depths, DefD)
    ),
    case al_truthy(DirDef) of
        true -> al_cons(A3, al_cdr(R0));
        false -> xa_be_wasm_edge(Dflt, Bi, D, Fx, al_cdr(R0), xa_obj_wasm_end(A3))
    end.

%% Lower `switch scrut arm... default`: O(1) `br_table` for dense integer/fixnum tables, else compare chain.
xa_be_wasm_emit_switch(Args, Bi, D, Fx, Mc, Acc) ->
    Scrut = al_car(Args),
    RevRest = lists:reverse(al_cdr(Args)),
    Dflt = al_car(RevRest),
    Arms = lists:reverse(al_cdr(RevRest)),
    Valp = (xa_be_wasm_opty(Scrut, Fx) =:= "val"),
    Plan = xa_be_wasm_sw_scan(Arms, Valp, Bi, Fx, #{}, nil, nil),
    case (not (Plan =:= nil orelse Plan =:= [])) of
        true -> xa_be_wasm_sw_emit_table(Scrut, Valp, Plan, Dflt, Bi, D, Fx, Mc, Acc);
        false -> xa_be_wasm_switch_arms(Scrut, Valp, Arms, Dflt, Bi, D, Fx, Mc, Acc)
    end.

%% Emit each switch arm test (direct `br_if` when arm has no edge args), then the default edge.
xa_be_wasm_switch_arms(Scrut, Valp, Arms, Dflt, Bi, D, Fx, Mc, Acc) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> xa_be_wasm_edge(Dflt, Bi, D, Fx, Mc, Acc);
        false ->
            Arm = al_car(Arms),
            Key = xa_air_v_op_arg1(Arm),
            Bref = xa_air_v_op_arg2(Arm),
            R0 = xa_be_wasm_op(Scrut, 126, nil, Fx, Mc, Acc),
            R1 = case is_list(Key) of
                true -> xa_be_wasm_sym_const(Key, al_cdr(R0), al_car(R0));
                false -> case al_truthy(Valp) of
                    true -> xa_be_wasm_int_val(Key, al_cdr(R0), al_car(R0));
                    false -> al_cons(xa_obj_wasm_i64_const(Key, al_car(R0)), al_cdr(R0))
                end
            end,
            case al_truthy(xa_be_wasm_brif_p(Bref, Bi, Fx)) of
                true ->
                    xa_be_wasm_switch_arms(
                        Scrut,
                        Valp,
                        al_cdr(Arms),
                        Dflt,
                        Bi,
                        D,
                        Fx,
                        al_cdr(R1),
                        xa_be_wasm_brif(Bref, Bi, D, Fx, al_cons(81, al_car(R1)))
                    );
                false ->
                    R2 = xa_be_wasm_edge(
                        Bref,
                        Bi,
                        al_wrap((D + 1)),
                        Fx,
                        al_cdr(R1),
                        xa_obj_wasm_if(64, al_cons(81, al_car(R1)))
                    ),
                    xa_be_wasm_switch_arms(
                        Scrut,
                        Valp,
                        al_cdr(Arms),
                        Dflt,
                        Bi,
                        D,
                        Fx,
                        al_cdr(R2),
                        xa_obj_wasm_end(al_car(R2))
                    )
            end
    end.

%% Ops the lowering dispatcher implements (used by the fail-closed pre-scan).
xa_be_wasm_op_supported_p(Op) ->
    case (Op =:= "h.const") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Op =:= "h.refine") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Op =:= "h.clo.new") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Op =:= "h.arena.enter") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Op =:= "h.arena.exit") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (Op =:= "h.mv.call") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (Op =:= "call") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (Op =:= "call.u") of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (Op =:= "call.rt") of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (Op =:= "call.clo") of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case (Op =:= "call.ext") of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case (Op =:= "call.ext.raw") of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case (Op =:= "v.load") of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case (Op =:= "v.store") of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    case (Op =:= "v.zeroupper") of
                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                        _ ->
                                                                                                                            case xa_be_wasm_simd_op_p(Op) of
                                                                                                                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                _ ->
                                                                                                                                    ((al_len(Op) >= 2) andalso
                                                                                                                                        (al_sub(Op, 0, 2) =:= "l.") andalso
                                                                                                                                        (not al_null(xa_air_op_info(Op))) andalso
                                                                                                                                        (not (Op =:= "l.alloca.dyn")) andalso
                                                                                                                                        (not (Op =:= "l.load.vol")) andalso
                                                                                                                                        (not (Op =:= "l.store.vol")) andalso
                                                                                                                                        (not (Op =:= "l.isa")))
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

%% Return an "unsupported on wasm32" message for the first unsupported construct of a function, or nil.
xa_be_wasm_fn_unsup(Fn, Mc) ->
    Blks = xa_air_fn_blocks(Fn),
    xa_be_wasm_unsup_blks(Blks, 0, xa_air_v_nblks(Blks), Mc).

%% Scan blocks for unsupported constructs.
xa_be_wasm_unsup_blks(Blks, I, N, Mc) ->
    case (I >= N) of
        true -> nil;
        false ->
            B = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(B),
            M1 = xa_be_wasm_unsup_insts(Insts, 0, xa_air_v_ninsts(Insts), Mc),
            case (not (M1 =:= nil orelse M1 =:= [])) of
                true -> M1;
                false ->
                    M2 = xa_be_wasm_unsup_term(xa_air_blk_term(B), Mc),
                    case (not (M2 =:= nil orelse M2 =:= [])) of
                        true -> M2;
                        false -> xa_be_wasm_unsup_blks(Blks, al_wrap((I + 1)), N, Mc)
                    end
            end
    end.

%% Format a user-facing reason for calling a native-only runtime routine on wasm32.
xa_be_wasm_unsup_rt_msg(Nm, Kind) ->
    case (Nm =:= "rt_b_xa_try") of
        true -> "xa-try";
        false -> (Kind ++ " to native-only routine " ++ al_str(Nm))
    end.

%% Scan instructions for unsupported constructs.
xa_be_wasm_unsup_insts(Insts, I, N, Mc) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            M = case (not al_truthy(xa_be_wasm_op_supported_p(Op))) of
                true -> ("AIR-L op " ++ Op);
                false -> case (al_truthy(xa_be_wasm_vop_p(Op)) andalso
                    (not (Op =:= "v.zeroupper")) andalso
                    al_truthy(xa_be_wasm_o(Mc, "no-simd"))) of
                    true -> ("SIMD op " ++ Op ++ " under --wasm-no-simd");
                    false -> case (al_truthy(xa_be_wasm_vop_p(Op)) andalso
                        al_truthy(xa_be_wasm_v_wide_p(Op, Args, xa_air_inst_dsts(Ins)))) of
                        true -> (Op ++ " of a vector that is not 128 bits wide");
                        false -> case ((Op =:= "l.fence") andalso al_truthy(xa_air_v_io_fence_ord(Args, xa_air_inst_attrs(Ins)))) of
                            true -> "native hardware I/O fence";
                            false -> case (Op =:= "call.ext.raw") of
                                true -> ("native-only call.ext.raw " ++ al_str(xa_air_v_op_arg1(al_car(Args))));
                                false -> case (Op =:= "call.ext") of
                                    true -> S = al_str(xa_air_v_op_arg1(al_car(Args))),
                                    Imp = maps:get(S, maps:get("imports", Mc, nil), nil),
                                    case ((Imp =:= nil orelse Imp =:= []) orelse
                                        (not (xa_air_v_op_arg1(al_nth(1, Args)) == 0)) orelse
                                        (not (xa_list_len(al_cdr(al_cdr(Args))) == xa_list_len(al_nth(1, Imp))))) of
                                        true -> ("undeclared or mismatched host import " ++ S);
                                        false -> nil
                                    end;
                                    false -> case ((Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "call.rt")) of
                                        true -> Nm = xa_air_v_callee_name(Args),
                                        case al_null(xa_be_wasm_fn_info(Nm, Mc)) of
                                            true -> xa_be_wasm_unsup_rt_msg(Nm, "call");
                                            false -> nil
                                        end;
                                        false -> case (Op =:= "l.sym.addr") of
                                            true -> S_1 = al_str(xa_air_v_op_arg1(al_car(Args))),
                                            case (al_null(xa_be_wasm_code_lbl_name(S_1, Mc)) andalso
                                                (not al_truthy(xa_be_wasm_data_lbl_known_p(S_1, Mc)))) of
                                                true -> ("address of native-only symbol " ++ S_1);
                                                false -> nil
                                            end;
                                            false -> case ((Op =:= "h.clo.new") andalso al_null(al_cdr(Args))) of
                                                true -> case al_null(xa_be_x64_clo_lbl(xa_air_v_callee_name(Args), maps:get("flm-any", Mc, nil))) of
                                                    true -> ("closure of " ++ xa_air_v_callee_name(Args));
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
                end
            end,
            case (not (M =:= nil orelse M =:= [])) of
                true -> M;
                false -> xa_be_wasm_unsup_insts(Insts, al_wrap((I + 1)), N, Mc)
            end
    end.

%% Scan a terminator for unsupported constructs.
xa_be_wasm_unsup_term(Tm, Mc) ->
    case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false ->
            Op = al_str(xa_air_term_op(Tm)),
            Args = xa_air_term_args(Tm),
            case ((Op =:= "jump") orelse
                (Op =:= "br") orelse
                (Op =:= "switch") orelse
                (Op =:= "ret") orelse
                (Op =:= "unreachable") orelse
                (Op =:= "tailcall.clo")) of
                true -> nil;
                false -> case ((Op =:= "tailcall") orelse (Op =:= "tailcall.u") orelse (Op =:= "tailcall.rt")) of
                    true -> Nm = xa_air_v_callee_name(Args),
                    case al_null(xa_be_wasm_fn_info(Nm, Mc)) of
                        true -> xa_be_wasm_unsup_rt_msg(Nm, "tail call");
                        false -> nil
                    end;
                    false -> case (Op =:= "trap") of
                        true -> Kind = al_str(xa_air_v_op_arg1(al_car(Args))),
                        case ((Kind =:= "user") orelse (not al_null(xa_be_wasm_fn_info(xa_be_wasm_trap_fn(Kind), Mc)))) of
                            true -> nil;
                            false -> ("trap stub " ++ xa_be_wasm_trap_fn(Kind))
                        end;
                        false -> ("AIR terminator " ++ Op)
                    end
                end
            end
    end.

%% Is `s` a data label the image will define (runtime/user data, cmod-interned labels, or wasm pseudo labels)?
xa_be_wasm_data_lbl_known_p(S, Mc) ->
    (not al_null(maps:get(S, maps:get("data-lbls", Mc, nil), nil))).

%% Assign wasm locals: params first, then block params and instruction destinations, returning (loc lvt next ltypes-rev).
xa_be_wasm_assign_locals(Blks, I, N, Loc, Lvt, Next, Lts) ->
    case (I >= N) of
        true -> [Loc, Lvt, Next, Lts];
        false ->
            B = xa_air_v_blk_at(Blks, I),
            R1 = case (I =:= 0) of
                true -> [Loc, Lvt, Next, Lts];
                false -> xa_be_wasm_assign_params(xa_air_blk_params(B), Loc, Lvt, Next, Lts)
            end,
            Insts = xa_air_blk_insts(B),
            R2 = xa_be_wasm_assign_dsts(
                Insts,
                0,
                xa_air_v_ninsts(Insts),
                al_nth(0, R1),
                al_nth(1, R1),
                al_nth(2, R1),
                al_nth(3, R1)
            ),
            xa_be_wasm_assign_locals(
                Blks,
                al_wrap((I + 1)),
                N,
                al_nth(0, R2),
                al_nth(1, R2),
                al_nth(2, R2),
                al_nth(3, R2)
            )
    end.

%% Assign locals to block parameters.
xa_be_wasm_assign_params(Ps, Loc, Lvt, Next, Lts) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [Loc, Lvt, Next, Lts];
        false ->
            Nm = xa_air_v_param_name(al_car(Ps)),
            Vt = xa_be_wasm_vt(xa_air_v_param_type(al_car(Ps))),
            case (not al_null(maps:get(Nm, Loc, nil))) of
                true -> xa_be_wasm_assign_params(al_cdr(Ps), Loc, Lvt, Next, Lts);
                false ->
                    xa_be_wasm_assign_params(
                        al_cdr(Ps),
                        al_put(Loc, Nm, Next),
                        al_put(Lvt, Nm, Vt),
                        al_wrap((Next + 1)),
                        al_cons(Vt, Lts)
                    )
            end
    end.

%% Assign locals to instruction destinations of a block.
xa_be_wasm_assign_dsts(Insts, I, N, Loc, Lvt, Next, Lts) ->
    case (I >= N) of
        true -> [Loc, Lvt, Next, Lts];
        false ->
            R = xa_be_wasm_assign_dlist(xa_air_inst_dsts(xa_air_v_inst_at(Insts, I)), Loc, Lvt, Next, Lts),
            xa_be_wasm_assign_dsts(
                Insts,
                al_wrap((I + 1)),
                N,
                al_nth(0, R),
                al_nth(1, R),
                al_nth(2, R),
                al_nth(3, R)
            )
    end.

%% Assign locals to one destination list.
xa_be_wasm_assign_dlist(Ds, Loc, Lvt, Next, Lts) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> [Loc, Lvt, Next, Lts];
        false ->
            Nm = xa_air_v_dst_name(al_car(Ds)),
            Vt = xa_be_wasm_vt(xa_air_v_param_type(al_car(Ds))),
            case (not al_null(maps:get(Nm, Loc, nil))) of
                true -> xa_be_wasm_assign_dlist(al_cdr(Ds), Loc, Lvt, Next, Lts);
                false ->
                    xa_be_wasm_assign_dlist(
                        al_cdr(Ds),
                        al_put(Loc, Nm, Next),
                        al_put(Lvt, Nm, Vt),
                        al_wrap((Next + 1)),
                        al_cons(Vt, Lts)
                    )
            end
    end.

%% Seed param locals (function params, aliased by the entry block's parameter names).
xa_be_wasm_seed_params(Fps, Eps, I, Loc, Lvt) ->
    case (Fps =:= nil orelse Fps =:= []) of
        true -> al_cons(Loc, Lvt);
        false ->
            Vt = xa_be_wasm_vt(xa_air_v_param_type(al_car(Fps))),
            L1 = al_put(Loc, xa_air_v_param_name(al_car(Fps)), I),
            V1 = al_put(Lvt, xa_air_v_param_name(al_car(Fps)), Vt),
            L2 = case (is_list(Eps) andalso Eps =/= []) of
                true -> al_put(L1, xa_air_v_param_name(al_car(Eps)), I);
                false -> L1
            end,
            V2 = case (is_list(Eps) andalso Eps =/= []) of
                true -> al_put(V1, xa_air_v_param_name(al_car(Eps)), Vt);
                false -> V1
            end,
            xa_be_wasm_seed_params(
                al_cdr(Fps),
                case (is_list(Eps) andalso Eps =/= []) of
                    true -> al_cdr(Eps);
                    false -> nil
                end,
                al_wrap((I + 1)),
                L2,
                V2
            )
    end.

%% Peak stage-slot need of one instruction.
xa_be_wasm_inst_stage(Ins, Mc) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    case ((Op =:= "call.clo") orelse (Op =:= "h.mv.call")) of
        true -> al_wrap((xa_list_len(Args) - 1));
        false -> case ((Op =:= "call.rt") orelse (Op =:= "call") orelse (Op =:= "call.u")) of
            true -> case al_truthy(xa_be_wasm_variadic_p(xa_air_v_callee_name(Args), Mc)) of
                true -> al_wrap((xa_list_len(Args) - 1));
                false -> 0
            end;
            false -> case (Op =:= "h.arena.exit") of
                true -> case (xa_list_len(xa_air_inst_dsts(Ins)) > 1) of
                    true -> xa_list_len(Args);
                    false -> 0
                end;
                false -> 0
            end
        end
    end.

%% Peak stage-slot need of a terminator.
xa_be_wasm_term_stage(Tm, Mc) ->
    case (Tm =:= nil orelse Tm =:= []) of
        true -> 0;
        false ->
            Op = al_str(xa_air_term_op(Tm)),
            Args = xa_air_term_args(Tm),
            case (Op =:= "tailcall.clo") of
                true -> al_wrap((xa_list_len(Args) - 1));
                false -> case ((Op =:= "tailcall.rt") orelse (Op =:= "tailcall") orelse (Op =:= "tailcall.u")) of
                    true -> case al_truthy(xa_be_wasm_variadic_p(xa_air_v_callee_name(Args), Mc)) of
                        true -> al_wrap((xa_list_len(Args) - 1));
                        false -> 0
                    end;
                    false -> case ((Op =:= "trap") andalso (al_str(xa_air_v_op_arg1(al_car(Args))) =:= "user")) of
                        true -> al_wrap((xa_list_len(Args) - 1));
                        false -> 0
                    end
                end
            end
    end.

%% True when terminator `tm` lowers to a Wasm `call`/`call_indirect` (not `return_call*`) that keeps the caller's
%% engine frame live on the native stack (under `--wasm-no-tail-call`, retguard, return-valtype mismatch, variadic
%% callee, or `tailcall.clo` with >1024 args / non-i64 return).
xa_be_wasm_term_calls_p(Tm, FnRes, Mc) ->
    case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false ->
            Op = al_str(xa_air_term_op(Tm)),
            case ((Op =:= "tailcall") orelse (Op =:= "tailcall.u") orelse (Op =:= "tailcall.rt")) of
                true -> Nm = xa_air_v_callee_name(xa_air_term_args(Tm)),
                Info = case is_list(Nm) of
                    true -> xa_be_wasm_fn_info(Nm, Mc);
                    false -> nil
                end,
                Tg = xa_be_wasm_retguard(xa_air_term_attrs(Tm)),
                (not ((not al_truthy(xa_be_wasm_o(Mc, "no-tail-call"))) andalso
    (not (Info =:= nil orelse Info =:= [])) andalso
    (Tg =:= nil orelse Tg =:= []) andalso
    (FnRes =:= xa_be_wasm_info_rvts(Info)) andalso
    (not al_truthy(xa_be_wasm_variadic_p(Nm, Mc)))));
                false -> case (Op =:= "tailcall.clo") of
                    true -> Args = xa_air_term_args(Tm),
                    Tg_1 = xa_be_wasm_retguard(xa_air_term_attrs(Tm)),
                    Argc = al_wrap((xa_list_len(Args) - 1)),
                    case xa_be_wasm_o(Mc, "no-tail-call") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            ((not (Tg_1 =:= nil orelse Tg_1 =:= [])) orelse (Argc > 1024) orelse (not (FnRes =:= [126])))
                    end;
                    false -> nil
                end
            end
    end.

%% Scan a function for stage need, alloca offsets (16-byte aligned), fp.get use and non-tail calls:
%% (S R alloca-map fp-p calls-p).
xa_be_wasm_scan_fn(Blks, I, N, FnRes, Mc, S, R, Am, Fpp, Cp) ->
    case (I >= N) of
        true -> [S, R, Am, Fpp, Cp];
        false ->
            B = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(B),
            Tm = xa_air_blk_term(B),
            Res = xa_be_wasm_scan_insts(Insts, 0, xa_air_v_ninsts(Insts), Mc, S, R, Am, Fpp, Cp),
            S2 = begin
                Ts = xa_be_wasm_term_stage(Tm, Mc),
                case (Ts > al_nth(0, Res)) of
                    true -> Ts;
                    false -> al_nth(0, Res)
                end
            end,
            Cp2 = case al_nth(4, Res) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_be_wasm_term_calls_p(Tm, FnRes, Mc)
            end,
            xa_be_wasm_scan_fn(
                Blks,
                al_wrap((I + 1)),
                N,
                FnRes,
                Mc,
                S2,
                al_nth(1, Res),
                al_nth(2, Res),
                al_nth(3, Res),
                Cp2
            )
    end.

%% Shadow-stack bytes a function that makes calls reserves for its own engine frame: 10 bytes per wasm param or local
%% plus 128, 16-aligned. V8's baseline frames measure about 8.3 bytes per local, so the 960 KiB above the red zone
%% holds less recursion than V8's default 984 KiB stack, and deep Alien recursion raises the recoverable Stack overflow
%% error before the engine could raise an uncatchable RangeError that skips every export-c cleanup.
xa_be_wasm_native_reserve(Nvars) ->
    xa_be_wasm_align(al_wrap((al_wrap((10 * Nvars)) + 128)), 16).

%% Scan blocks `i..n-1` of a `nogc` function for bounded-depth `nat-leaf` eligibility given already-proven `ok-callees`:
%% returns `(ok-p . tail-callees)`. Every non-tail call must target a noreturn trap, `rt_wasm_*`, or `ok-callees`.
% local
xa_be_wasm_nl_blk_calls_ok_p(Insts, I, N, OkCallees) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            case (not al_truthy(xa_be_a64_ev_call_op_p(Op))) of
                true -> xa_be_wasm_nl_blk_calls_ok_p(Insts, al_wrap((I + 1)), N, OkCallees);
                false ->
                    Nm = case ((Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "call.rt")) of
                        true -> xa_air_v_callee_name(xa_air_inst_args(Ins));
                        false -> nil
                    end,
                    case (is_list(Nm) andalso
                        (((not (OkCallees =:= nil orelse OkCallees =:= [])) andalso
                                (not al_null(maps:get(Nm, OkCallees, nil)))) orelse
                            ((Op =:= "call.rt") andalso
                                (al_truthy(xa_be_a64_csp_ev_noreturn_p(Nm)) orelse
                                    ((al_len(Nm) >= 8) andalso
                                        (al_sub(Nm, 0, 8) =:= "rt_wasm_") andalso
                                        (not (Nm =:= "rt_wasm_retguard")) andalso
                                        (not (Nm =:= "rt_wasm_retguard_state"))))))) of
                        true -> xa_be_wasm_nl_blk_calls_ok_p(Insts, al_wrap((I + 1)), N, OkCallees);
                        false -> nil
                    end
            end
    end.

%% Scan blocks `i..n-1` of a `nogc` function for `nat-leaf` eligibility: returns `(ok-p . tail-callees)`.
% local
xa_be_wasm_nl_scan_blks(Blks, I, N, Known, OkCallees, Ok, Tc) ->
    case ((not al_truthy(Ok)) orelse (I >= N)) of
        true -> al_cons(Ok, Tc);
        false -> B = xa_air_v_blk_at(Blks, I),
        Insts = xa_air_blk_insts(B),
        case (not al_truthy(xa_be_wasm_nl_blk_calls_ok_p(Insts, 0, xa_air_v_ninsts(Insts), OkCallees))) of
            true -> [nil];
            false ->
                Tm = xa_air_blk_term(B),
                Top = case (Tm =:= nil orelse Tm =:= []) of
                    true -> "";
                    false -> al_str(xa_air_term_op(Tm))
                end,
                case ((Top =:= "tailcall") orelse (Top =:= "tailcall.u") orelse (Top =:= "tailcall.rt")) of
                    true -> Nm = xa_air_v_callee_name(xa_air_term_args(Tm)),
                    case (not is_list(Nm)) of
                        true -> [nil];
                        false -> case ((Top =:= "tailcall.rt") andalso al_truthy(xa_be_a64_csp_ev_noreturn_p(Nm))) of
                            true -> xa_be_wasm_nl_scan_blks(Blks, al_wrap((I + 1)), N, Known, OkCallees, Ok, Tc);
                            false -> case (not al_null(maps:get(Nm, Known, nil))) of
                                true -> xa_be_wasm_nl_scan_blks(Blks, al_wrap((I + 1)), N, Known, OkCallees, Ok, al_cons(Nm, Tc));
                                false -> [nil]
                            end
                        end
                    end;
                    false -> case ((Top =:= "jump") orelse
                        (Top =:= "br") orelse
                        (Top =:= "br.cond") orelse
                        (Top =:= "switch") orelse
                        (Top =:= "trap") orelse
                        (Top =:= "unreachable") orelse
                        (Top =:= "ret") orelse
                        (Top =:= "ret.u")) of
                        true -> xa_be_wasm_nl_scan_blks(Blks, al_wrap((I + 1)), N, Known, OkCallees, Ok, Tc);
                        false -> [nil]
                    end
                end
        end
    end.

%% Seed `nat-leaf` candidate map and reverse tail-call edges over all functions `fns` for one bounded-depth layer.
% local
xa_be_wasm_nl_seed(Fns, Nogc, OkCallees, Bad, Rev) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(Bad, Rev);
        false ->
            F = al_car(Fns),
            Nm = xa_air_fn_name(F),
            case al_null(maps:get(Nm, Nogc, nil)) of
                true -> xa_be_wasm_nl_seed(al_cdr(Fns), Nogc, OkCallees, al_cons(Nm, Bad), Rev);
                false ->
                    Blks = xa_air_fn_blocks(F),
                    R = xa_be_wasm_nl_scan_blks(Blks, 0, xa_air_v_nblks(Blks), Nogc, OkCallees, true, nil),
                    case al_truthy(al_car(R)) of
                        true -> xa_be_wasm_nl_seed(al_cdr(Fns), Nogc, OkCallees, Bad, xa_be_wasm_gc_add_callers(al_cdr(R), Nm, Rev));
                        false -> xa_be_wasm_nl_seed(al_cdr(Fns), Nogc, OkCallees, al_cons(Nm, Bad), Rev)
                    end
            end
    end.

%% Compute one bounded-depth `nat-leaf` layer from already-proven lower-layer set `ok-callees`.
% local
xa_be_wasm_nl_layer(Fns, Nogc, OkCallees) ->
    Sd = xa_be_wasm_nl_seed(Fns, Nogc, OkCallees, nil, #{}),
    BadM = xa_be_wasm_gc_close(al_car(Sd), al_cdr(Sd), #{}),
    xa_be_wasm_gc_complement(Fns, BadM, #{}).

%% Compute the inter-procedural bounded-depth `nat-leaf` set: `nogc` functions executing in O(1) engine stack depth
%% (acyclic non-tail call DAG of depth <= 2, closed under tailcalls). Callers calling only `nat-leaf` need no stack guard.
xa_be_wasm_nat_leaf_set(Fns, Nogc) ->
    _Th1 = xa_be_wasm_nl_layer(Fns, Nogc, #{}),
    _Th2 = xa_be_wasm_nl_layer(Fns, Nogc, _Th1),
    xa_be_wasm_nl_layer(Fns, Nogc, _Th2).

%% Scan instructions of one block (see xa-be-wasm-scan-fn).
xa_be_wasm_scan_insts(Insts, I, N, Mc, S, R, Am, Fpp, Cp) ->
    case (I >= N) of
        true -> [S, R, Am, Fpp, Cp];
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            St = xa_be_wasm_inst_stage(Ins, Mc),
            S1 = case (St > S) of
                true -> St;
                false -> S
            end,
            AllocaP = (Op =:= "l.alloca"),
            Asz = case al_truthy(AllocaP) of
                true ->
                    A0 = al_car(xa_air_inst_args(Ins)),
                    xa_be_wasm_align(
                        case (xa_air_v_op_tag(A0) =:= 'imm-i') of
                            true -> xa_air_v_op_arg1(A0);
                            false -> 8
                        end,
                        16
                    );
                false -> 0
            end,
            Am1 = case al_truthy(AllocaP) of
                true -> al_put(Am, xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))), R);
                false -> Am
            end,
            xa_be_wasm_scan_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Mc,
                S1,
                al_wrap((R + Asz)),
                Am1,
                case Fpp of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (Op =:= "l.fp.get") end,
                case Cp of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        xa_be_a64_ev_call_op_p(Op)
                end
            )
    end.

%% Map block index -> parameter names (entry block uses its own parameter names, aliased to function params).
xa_be_wasm_bparams(Blks, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            xa_be_wasm_bparams(
                Blks,
                al_wrap((I + 1)),
                N,
                al_put(M, I, xa_be_x64_leaf_names(xa_air_blk_params(xa_air_v_blk_at(Blks, I)), nil))
            )
    end.

%% Mark forward targets that need a label and backward targets that need a dispatcher case, excluding entry.
xa_be_wasm_label_targets(Succs, I, MinJ, Marks, Back) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> al_cons(Marks, Back);
        false ->
            J = al_car(Succs),
            case (J =< I) of
                true -> xa_be_wasm_label_targets(
                    al_cdr(Succs),
                    I,
                    MinJ,
                    case (J =:= 0) of
                        true -> Marks;
                        false -> al_put(Marks, J, true)
                    end,
                    al_put(Back, J, true)
                );
                false -> case (J >= MinJ) of
                    true -> xa_be_wasm_label_targets(al_cdr(Succs), I, MinJ, al_put(Marks, J, true), Back);
                    false -> xa_be_wasm_label_targets(al_cdr(Succs), I, MinJ, Marks, Back)
                end
            end
    end.

%% Ignore normal fallthroughs and native 2-block loop bodies. An immediate successor of a switch can still be the target of a nested arm.
xa_be_wasm_label_marks(Blks, Infos, Nlb, I, N, Layout) ->
    case (I >= N) of
        true -> Layout;
        false -> case (not al_null(maps:get(I, Nlb, nil))) of
            true -> xa_be_wasm_label_marks(Blks, Infos, Nlb, al_wrap((I + 1)), N, Layout);
            false -> Tm = xa_air_blk_term(xa_air_v_blk_at(Blks, I)),
            MinJ = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "switch")) of
                true -> al_wrap((I + 1));
                false -> al_wrap((I + 2))
            end,
            xa_be_wasm_label_marks(
                Blks,
                Infos,
                Nlb,
                al_wrap((I + 1)),
                N,
                xa_be_wasm_label_targets(
                    al_nth(0, maps:get(I, Infos, nil)),
                    I,
                    MinJ,
                    al_car(Layout),
                    al_cdr(Layout)
                )
            )
        end
    end.

%% Map each block to the prefix count of used labels through its entry.
xa_be_wasm_label_levels(Marks, I, N, Level, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Level1 = case al_null(maps:get(I, Marks, nil)) of
                true -> Level;
                false -> al_wrap((Level + 1))
            end,
            xa_be_wasm_label_levels(Marks, al_wrap((I + 1)), N, Level1, al_put(Acc, I, Level1))
    end.

%% Assign compact PCs to actual backward targets. The extra innermost block gives entry label depth 0.
xa_be_wasm_dispatch_plan(Back, Levels, I, N, Pc, Routes, Depths) ->
    case (I >= N) of
        true -> al_cons(Routes, lists:reverse(Depths));
        false -> case ((I =:= 0) orelse (not al_null(maps:get(I, Back, nil)))) of
            true -> xa_be_wasm_dispatch_plan(
                Back,
                Levels,
                al_wrap((I + 1)),
                N,
                al_wrap((Pc + 1)),
                al_put(Routes, I, Pc),
                al_cons(maps:get(I, Levels, nil), Depths)
            );
            false -> xa_be_wasm_dispatch_plan(Back, Levels, al_wrap((I + 1)), N, Pc, Routes, Depths)
        end
    end.

%% True when any instruction in block `insts` is a catch/try handler op requiring local-based frame epilogues.
xa_be_wasm_insts_has_hnd_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Op = al_str(xa_air_inst_op(xa_air_v_inst_at(Insts, I))),
            case ((Op =:= "h.catch.enter") orelse
                (Op =:= "h.catch.exit") orelse
                (Op =:= "l.catch.enter") orelse
                (Op =:= "h.try") orelse
                (Op =:= "l.try")) of
                true -> true;
                false -> xa_be_wasm_insts_has_hnd_p(Insts, al_wrap((I + 1)), N)
            end
    end.

%% True when any block in `blks` is a catch handler or contains a catch/try handler instruction.
xa_be_wasm_fn_has_hnd_p(Blks, Bi, Nb) ->
    case (Bi >= Nb) of
        true -> nil;
        false ->
            Blk = xa_air_v_blk_at(Blks, Bi),
            Insts = xa_air_blk_insts(Blk),
            case (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) orelse
                al_truthy(xa_be_wasm_insts_has_hnd_p(Insts, 0, xa_air_v_ninsts(Insts)))) of
                true -> true;
                false -> xa_be_wasm_fn_has_hnd_p(Blks, al_wrap((Bi + 1)), Nb)
            end
    end.

%% Build the function context map (locals, liveness, slots, frame layout, structured CFG, bounds plan) for an AIR fn.
xa_be_wasm_mk_fx(Fn, Dm, Flm, RtP, Mc) ->
    Blks0 = xa_air_fn_blocks(Fn),
    Nb0 = xa_air_v_nblks(Blks0),
    HasHnd = xa_be_wasm_fn_has_hnd_p(Blks0, 0, Nb0),
    Scfg = xa_be_wasm_scfg_plan(Blks0, Nb0, HasHnd),
    Blks = case (Scfg =:= nil orelse Scfg =:= []) of
        true -> Blks0;
        false -> al_nth(0, Scfg)
    end,
    Nb = xa_air_v_nblks(Blks),
    Valtbl = xa_air_fn_valtbl(Fn),
    Fps = xa_air_fn_params(Fn),
    Np = xa_list_len(Fps),
    Eps = case (Nb > 0) of
        true -> xa_air_blk_params(xa_air_v_blk_at(Blks, 0));
        false -> nil
    end,
    Sp = xa_be_wasm_seed_params(Fps, Eps, 0, #{}, #{}),
    Al = xa_be_wasm_assign_locals(Blks, 0, Nb, al_car(Sp), al_cdr(Sp), Np, nil),
    Next = al_nth(2, Al),
    Uses = xa_be_wasm_kconst_uses(Blks, 0, Nb, #{}),
    Kcs = xa_be_wasm_kconst_map(Blks, Nb, al_nth(1, Al), Dm),
    Kc = al_car(Kcs),
    Lvtbl = case (al_len(al_cdr(Kcs)) =:= 0) of
        true -> Valtbl;
        false -> xa_be_wasm_kconst_valtbl(maps:keys(al_cdr(Kcs)), Valtbl)
    end,
    Cfg = xa_be_wasm_cfg_info(Blks, Lvtbl),
    Infos = al_nth(2, Cfg),
    Nloops = case (Scfg =:= nil orelse Scfg =:= []) of
        true -> xa_be_wasm_nloops(Blks, Infos, al_nth(1, Cfg), Nb);
        false -> al_cons(#{}, #{})
    end,
    Layout = case (Scfg =:= nil orelse Scfg =:= []) of
        true -> xa_be_wasm_label_marks(Blks, Infos, al_cdr(Nloops), 0, Nb, al_cons(#{}, #{}));
        false -> al_cons(al_nth(2, Scfg), #{})
    end,
    Levels = case (Scfg =:= nil orelse Scfg =:= []) of
        true -> xa_be_wasm_label_levels(al_car(Layout), 0, Nb, 0, #{});
        false -> #{}
    end,
    Back = al_cdr(Layout),
    EntryOnly = ((not (Scfg =:= nil orelse Scfg =:= [])) orelse
        (al_len(Back) =:= case al_null(maps:get(0, Back, nil)) of
            true -> 0;
            false -> 1
        end)),
    Dispatch = case al_truthy(EntryOnly) of
        true -> nil;
        false -> xa_be_wasm_dispatch_plan(Back, Levels, 0, Nb, 0, #{}, nil)
    end,
    Livein = xa_be_wasm_live_fix(Infos, #{}, Nb),
    Across = xa_be_wasm_across_all(Blks, Infos, Livein, 0, Nb, Lvtbl, maps:get("nogc", Mc, nil), #{}),
    Sl = xa_be_wasm_assign_slots(maps:keys(Across), Across, #{}, 0),
    Bparams = xa_be_wasm_bparams(Blks, 0, Nb, #{}),
    Ssync0 = xa_be_wasm_ssync_skip(Blks, Infos, Nb, Across, Bparams, al_car(Sl)),
    Rskip0 = case al_truthy(HasHnd) of
        true -> #{};
        false -> xa_be_wasm_rskip_plan(Blks, Nb, Across, Ssync0)
    end,
    Ilb = case (Scfg =:= nil orelse Scfg =:= []) of
        true -> nil;
        false -> al_nth(4, Scfg)
    end,
    Srm = xa_be_wasm_slot_res_map_opt(
        al_car(Sl),
        Across,
        Rskip0,
        Uses,
        Blks,
        Ilb,
        xa_be_wasm_o(Mc, "compact")
    ),
    Vpair = xa_be_wasm_vpair_plan(Blks, Nb, al_nth(1, Al), Valtbl, Uses, Srm, al_car(Sl)),
    Mchk = xa_be_wasm_mchk_plan(Blks, Infos, Nb, Scfg, xa_be_wasm_mc_nogrow(Mc), Valtbl, al_car(Vpair)),
    UseTlim8 = ((not al_truthy(xa_be_wasm_o(Mc, "compact"))) andalso
        (not al_truthy(RtP)) andalso
        (not (Ilb =:= nil orelse Ilb =:= [])) andalso
        (al_len(Ilb) > 0)),
    K = al_cdr(Sl),
    FnNm = xa_air_fn_name(Fn),
    Rets = xa_air_fn_rets(Fn),
    FnRes = begin
        Info = case al_null(maps:get("fns", Mc, nil)) of
            true -> nil;
            false -> xa_be_wasm_fn_info(FnNm, Mc)
        end,
        case (Info =:= nil orelse Info =:= []) of
            true -> xa_be_wasm_res_vts(Rets);
            false -> xa_be_wasm_info_rvts(Info)
        end
    end,
    Scan = xa_be_wasm_scan_fn(Blks, 0, Nb, FnRes, Mc, 0, 0, #{}, nil, nil),
    S = al_nth(0, Scan),
    R = al_nth(1, Scan),
    HasV128 = case xa_be_wasm_has_v128_local_p(al_nth(3, Al)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_be_wasm_fn_has_sdot_p(Blks, 0, Nb) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (not al_truthy(xa_be_wasm_o(Mc, "no-simd"))) of
                        true ->
                            case (not al_truthy(xa_be_wasm_o(Mc, "compact"))) of
                                true ->
                                    case (not al_truthy(RtP)) of
                                        true ->
                                            xa_be_wasm_fn_has_f64_loadx_p(Blks, 0, Nb);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end,
    Temps = case al_truthy(HasV128) of
        true ->
            [
                126,
                126,
                126,
                124,
                124,
                125,
                125,
                127,
                127,
                127,
                127,
                127,
                126,
                126,
                127,
                127,
                127,
                123,
                123,
                123,
                123
            ];
        false -> [126, 126, 126, 124, 124, 125, 125, 127, 127, 127, 127, 127, 126, 126, 127, 127, 127]
    end,
    Trees0 = xa_be_wasm_build_trees(Blks, Nb, Kc, Srm, al_car(Sl)),
    EstLoc = xa_be_wasm_est_nlocals(xa_list_len(al_nth(3, Al)), Kc, Srm, Trees0),
    NpPad = case (Np > 4) of
        true -> al_wrap((2 * al_wrap((Np - 4))));
        false -> 0
    end,
    Nat0 = case al_truthy(al_nth(4, Scan)) of
        true -> xa_be_wasm_native_reserve(al_wrap((Np + al_wrap((NpPad + al_wrap((xa_list_len(Temps) + EstLoc)))))));
        false -> 0
    end,
    NfSets = maps:get("noframe-nat", Mc, nil),
    NoNatPure = ((al_wrap((K + S)) =:= 0) andalso
        (R =:= 0) andalso
        (not al_truthy(al_nth(3, Scan))) andalso
        (Nat0 =< 2048) andalso
        (is_list(NfSets) andalso NfSets =/= []) andalso
        (not al_null(maps:get(FnNm, al_nth(2, NfSets), nil)))),
    CwNfOk = ((is_list(NfSets) andalso NfSets =/= []) andalso
        ((not al_null(maps:get(FnNm, al_nth(0, NfSets), nil))) orelse
            ((Nat0 =< 2048) andalso (not al_null(maps:get(FnNm, al_nth(1, NfSets), nil)))))),
    ColdWrap = case (not al_truthy(NoNatPure)) of
        true ->
            case (not al_truthy(RtP)) of
                true ->
                    case (K > 0) of
                        true ->
                            case (S =:= 0) of
                                true ->
                                    case (R =:= 0) of
                                        true ->
                                            case (not al_truthy(al_nth(3, Scan))) of
                                                true ->
                                                    case (not al_truthy(HasHnd)) of
                                                        true ->
                                                            case al_truthy(CwNfOk) of
                                                                true ->
                                                                    xa_be_wasm_all_sp_cold_p(Blks, 0, Nb, maps:get("nogc", Mc, nil));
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
    end,
    Nat = case al_truthy(NoNatPure) of
        true -> 0;
        false -> Nat0
    end,
    Srm1 = case al_truthy(ColdWrap) of
        true -> #{};
        false -> Srm
    end,
    Trees = case (al_truthy(ColdWrap) andalso (al_len(Srm) > 0)) of
        true -> xa_be_wasm_build_trees(Blks, Nb, Kc, Srm1, al_car(Sl));
        false -> Trees0
    end,
    Framed = case al_truthy(ColdWrap) of
        true -> nil;
        false ->
            case (al_wrap((K + S)) > 0) of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    case (R > 0) of
                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                        _ ->
                            case al_nth(3, Scan) of
                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                _ ->
                                    (Nat > 0)
                            end
                    end
            end
    end,
    Ng = xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "noguard"),
    SspOnly = case al_truthy(Framed) of
        true ->
            ((not al_truthy(HasHnd)) andalso
                (not al_truthy(al_nth(3, Scan))) andalso
                (al_wrap((K + S)) =:= 0) andalso
                (R =:= 0) andalso
                (Nat > 0) andalso
                (not al_null(xa_be_wasm_fn_info(
                    case al_truthy(Ng) of
                        true -> "__wasm_pro_nat_ng";
                        false -> "__wasm_pro_nat"
                    end,
                    Mc
                ))) andalso
                (not al_null(xa_be_wasm_fn_info("__wasm_epi", Mc))) andalso
                (not al_null(xa_be_wasm_fn_info("__wasm_epi1", Mc))) andalso
                (not al_null(xa_be_wasm_fn_info(
                    case al_truthy(Ng) of
                        true -> "__wasm_pro_ng";
                        false -> "__wasm_pro"
                    end,
                    Mc
                ))) andalso
                (not al_null(xa_be_wasm_fn_info(
                    case al_truthy(Ng) of
                        true -> "__wasm_pro0_ng";
                        false -> "__wasm_pro0"
                    end,
                    Mc
                ))));
        false -> nil
    end,
    Ssp384 = case al_truthy(SspOnly) of
        true ->
            ((Nat =< 384) andalso
                (not al_null(xa_be_wasm_fn_info(
                    case al_truthy(Ng) of
                        true -> "__wasm_pro_ssp384_ng";
                        false -> "__wasm_pro_ssp384"
                    end,
                    Mc
                ))) andalso
                (not al_null(xa_be_wasm_fn_info("__wasm_epi_ssp384", Mc))));
        false -> nil
    end,
    MoSet = maps:get("mvn-obs", Mc, nil),
    MvnObs = case (MoSet =:= nil orelse MoSet =:= []) of
        true -> true;
        false -> (not al_null(maps:get(FnNm, MoSet, nil)))
    end,
    _Th1 = #{},
    _Th2 = xa_be_wasm_mput("name", FnNm, _Th1),
    _Th3 = xa_be_wasm_mput("valtbl", Valtbl, _Th2),
    _Th4 = xa_be_wasm_mput("kconst", Kc, _Th3),
    _Th5 = xa_be_wasm_mput("tree", Trees, _Th4),
    _Th6 = xa_be_wasm_mput("vpair-pos", al_car(Vpair), _Th5),
    _Th7 = xa_be_wasm_mput("dead-add16", al_cdr(Vpair), _Th6),
    _Th8 = xa_be_wasm_mput("nloop-hdr", al_car(Nloops), _Th7),
    _Th9 = xa_be_wasm_mput("nloop-body", al_cdr(Nloops), _Th8),
    _Th10 = xa_be_wasm_mput("scfg", Scfg, _Th9),
    _Th11 = xa_be_wasm_mput("in-loop-blks", Ilb, _Th10),
    _Th12 = xa_be_wasm_mput("use-tlim8", UseTlim8, _Th11),
    _Th13 = xa_be_wasm_mput("mchk-skip", al_car(Mchk), _Th12),
    _Th14 = xa_be_wasm_mput("mchk-span", al_cdr(Mchk), _Th13),
    _Th15 = xa_be_wasm_mput("lvtbl", Lvtbl, _Th14),
    _Th16 = xa_be_wasm_mput("loc", al_nth(0, Al), _Th15),
    _Th17 = xa_be_wasm_mput("lvt", al_nth(1, Al), _Th16),
    _Th18 = xa_be_wasm_mput("ltypes", xa_obj_wasm_bs(Temps, al_nth(3, Al)), _Th17),
    _Th19 = xa_be_wasm_mput("ta", Next, _Th18),
    _Th20 = xa_be_wasm_mput("tb", al_wrap((Next + 1)), _Th19),
    _Th21 = xa_be_wasm_mput("tc", al_wrap((Next + 2)), _Th20),
    _Th22 = xa_be_wasm_mput("tf", al_wrap((Next + 3)), _Th21),
    _Th23 = xa_be_wasm_mput("tf2", al_wrap((Next + 4)), _Th22),
    _Th24 = xa_be_wasm_mput("tg", al_wrap((Next + 5)), _Th23),
    _Th25 = xa_be_wasm_mput("tg2", al_wrap((Next + 6)), _Th24),
    _Th26 = xa_be_wasm_mput("ti", al_wrap((Next + 7)), _Th25),
    _Th27 = xa_be_wasm_mput("ti2", al_wrap((Next + 8)), _Th26),
    _Th28 = xa_be_wasm_mput("tpc", al_wrap((Next + 9)), _Th27),
    _Th29 = xa_be_wasm_mput("tsb", al_wrap((Next + 10)), _Th28),
    _Th30 = xa_be_wasm_mput("tlow", al_wrap((Next + 11)), _Th29),
    _Th31 = xa_be_wasm_mput("tprev", al_wrap((Next + 12)), _Th30),
    _Th32 = xa_be_wasm_mput("tlim8", al_wrap((Next + 13)), _Th31),
    _Th33 = xa_be_wasm_mput("tb32a", al_wrap((Next + 14)), _Th32),
    _Th34 = xa_be_wasm_mput("tb32b", al_wrap((Next + 15)), _Th33),
    _Th35 = xa_be_wasm_mput("tiv32", al_wrap((Next + 16)), _Th34),
    _Th36 = xa_be_wasm_mput(
        "tv0",
        case al_truthy(HasV128) of
            true -> al_wrap((Next + 17));
            false -> nil
        end,
        _Th35
    ),
    _Th37 = xa_be_wasm_mput(
        "tv1",
        case al_truthy(HasV128) of
            true -> al_wrap((Next + 18));
            false -> nil
        end,
        _Th36
    ),
    _Th38 = xa_be_wasm_mput(
        "tv2",
        case al_truthy(HasV128) of
            true -> al_wrap((Next + 19));
            false -> nil
        end,
        _Th37
    ),
    _Th39 = xa_be_wasm_mput(
        "tv3",
        case al_truthy(HasV128) of
            true -> al_wrap((Next + 20));
            false -> nil
        end,
        _Th38
    ),
    _Th40 = xa_be_wasm_mput("slots", al_car(Sl), _Th39),
    _Th41 = xa_be_wasm_mput("slot-res", Srm1, _Th40),
    _Th42 = xa_be_wasm_mput("K", K, _Th41),
    _Th43 = xa_be_wasm_mput("S", S, _Th42),
    _Th44 = xa_be_wasm_mput("N", al_wrap((K + S)), _Th43),
    _Th45 = xa_be_wasm_mput("R", al_wrap((xa_be_wasm_align(R, 16) + Nat)), _Th44),
    _Th46 = xa_be_wasm_mput("nat", Nat, _Th45),
    _Th47 = xa_be_wasm_mput("rb-alloca", xa_be_wasm_align(R, 16), _Th46),
    _Th48 = xa_be_wasm_mput("alloca", al_nth(2, Scan), _Th47),
    _Th49 = xa_be_wasm_mput("framed", Framed, _Th48),
    _Th50 = xa_be_wasm_mput("ssp-only", SspOnly, _Th49),
    _Th51 = xa_be_wasm_mput("ssp384", Ssp384, _Th50),
    _Th52 = xa_be_wasm_mput("mvn-obs", MvnObs, _Th51),
    _Th53 = xa_be_wasm_mput("cold-wrap", ColdWrap, _Th52),
    _Th54 = xa_be_wasm_mput("has-hnd", HasHnd, _Th53),
    _Th55 = xa_be_wasm_mput("noguard", Ng, _Th54),
    _Th56 = xa_be_wasm_mput("sv-nomv", xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "sv-nomv"), _Th55),
    _Th57 = xa_be_wasm_mput("across", Across, _Th56),
    _Th58 = xa_be_wasm_mput(
        "ssync",
        case al_truthy(ColdWrap) of
            true -> #{};
            false -> Ssync0
        end,
        _Th57
    ),
    _Th59 = xa_be_wasm_mput(
        "rskip",
        case al_truthy(ColdWrap) of
            true -> #{};
            false -> Rskip0
        end,
        _Th58
    ),
    _Th60 = xa_be_wasm_mput("bidx", al_nth(1, Cfg), _Th59),
    _Th61 = xa_be_wasm_mput("bparams", Bparams, _Th60),
    _Th62 = xa_be_wasm_mput("nb", Nb, _Th61),
    _Th63 = xa_be_wasm_mput("back", (al_len(Back) > 0), _Th62),
    _Th64 = xa_be_wasm_mput("dispatch", al_car(Dispatch), _Th63),
    _Th65 = xa_be_wasm_mput("dispatch-depths", al_cdr(Dispatch), _Th64),
    _Th66 = xa_be_wasm_mput("label-levels", Levels, _Th65),
    _Th67 = xa_be_wasm_mput("nlabels", al_len(al_car(Layout)), _Th66),
    _Th68 = xa_be_wasm_mput("res", FnRes, _Th67),
    _Th69 = xa_be_wasm_mput("rets", Rets, _Th68),
    _Th70 = xa_be_wasm_mput("dm", Dm, _Th69),
    _Th71 = xa_be_wasm_mput("flm", Flm, _Th70),
    _Th72 = xa_be_wasm_mput("rt-p", RtP, _Th71),
    _Th73 = xa_be_wasm_mput(
        "rslot-m",
        begin
            Ng_1 = xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "noguard"),
            case (al_truthy(Framed) andalso
                (not al_truthy(HasHnd)) andalso
                al_truthy(xa_be_wasm_o(Mc, "compact")) andalso
                (not al_null(xa_be_wasm_fn_info("__wasm_epi", Mc))) andalso
                (not al_null(xa_be_wasm_fn_info("__wasm_epi1", Mc))) andalso
                (not al_null(xa_be_wasm_fn_info(
                    case al_truthy(Ng_1) of
                        true -> "__wasm_pro_ng";
                        false -> "__wasm_pro"
                    end,
                    Mc
                ))) andalso
                (not al_null(xa_be_wasm_fn_info(
                    case al_truthy(Ng_1) of
                        true -> "__wasm_pro0_ng";
                        false -> "__wasm_pro0"
                    end,
                    Mc
                )))) of
                true -> xa_be_wasm_slot_fidx_map("__wasm_r", 0, 16, Mc, #{});
                false -> nil
            end
        end,
        _Th72
    ),
    xa_be_wasm_mput(
        "wslot-m",
        begin
            Ng_2 = xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "noguard"),
            case (al_truthy(Framed) andalso
                (not al_truthy(HasHnd)) andalso
                al_truthy(xa_be_wasm_o(Mc, "compact")) andalso
                (not al_null(xa_be_wasm_fn_info("__wasm_epi", Mc))) andalso
                (not al_null(xa_be_wasm_fn_info("__wasm_epi1", Mc))) andalso
                (not al_null(xa_be_wasm_fn_info(
                    case al_truthy(Ng_2) of
                        true -> "__wasm_pro_ng";
                        false -> "__wasm_pro"
                    end,
                    Mc
                ))) andalso
                (not al_null(xa_be_wasm_fn_info(
                    case al_truthy(Ng_2) of
                        true -> "__wasm_pro0_ng";
                        false -> "__wasm_pro0"
                    end,
                    Mc
                )))) of
                true -> xa_be_wasm_slot_fidx_map("__wasm_w", 0, 16, Mc, #{});
                false -> nil
            end
        end,
        _Th73
    ).

%% Emit one block's instructions and terminator, wrapping native 2-block loops in a direct Wasm `loop ... br 0 ... end`.
xa_be_wasm_emit_blk(B, Bi, Fx, Mc, Acc) ->
    Hdr = maps:get(Bi, maps:get("nloop-hdr", Fx, nil), nil),
    BodyH = maps:get(Bi, maps:get("nloop-body", Fx, nil), nil),
    A0 = case (Hdr =:= nil orelse Hdr =:= []) of
        true -> Acc;
        false -> xa_obj_wasm_loop(64, Acc)
    end,
    Insts = xa_air_blk_insts(B),
    R = xa_be_wasm_emit_insts(Insts, 0, xa_air_v_ninsts(Insts), Bi, Fx, Mc, A0),
    Tm = xa_air_blk_term(B),
    R1 = case (Tm =:= nil orelse Tm =:= []) of
        true -> al_cons(xa_obj_wasm_unreachable(al_car(R)), al_cdr(R));
        false -> case (not (Hdr =:= nil orelse Hdr =:= [])) of
            true -> xa_be_wasm_emit_nloop_br(Tm, Bi, Fx, al_cdr(R), al_car(R));
            false -> case (not (BodyH =:= nil orelse BodyH =:= [])) of
                true -> xa_be_wasm_emit_nloop_back(Tm, BodyH, Fx, al_cdr(R), al_car(R));
                false -> xa_be_wasm_lower_term(Tm, Bi, Fx, al_cdr(R), al_car(R))
            end
        end
    end,
    case (BodyH =:= nil orelse BodyH =:= []) of
        true -> R1;
        false -> al_cons(xa_obj_wasm_end(al_car(R1)), al_cdr(R1))
    end.

%% Emit a block's instructions in order (skipping treed or fused-add16 defs, and fusing paired 2x128-bit vector accesses).
xa_be_wasm_emit_insts(Insts, I, N, Bi, Fx, Mc, Acc) ->
    case (I >= N) of
        true -> al_cons(Acc, Mc);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            Dn = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            case ((not (Dn =:= nil orelse Dn =:= [])) andalso
                ((not al_null(xa_be_wasm_tree_of(Dn, Fx))) orelse
                    (not al_null(maps:get(Dn, maps:get("dead-add16", Fx, nil), nil))))) of
                true -> xa_be_wasm_emit_insts(Insts, al_wrap((I + 1)), N, Bi, Fx, Mc, Acc);
                false -> case (not al_null(maps:get(al_wrap((al_wrap((Bi * 4294967296)) + I)), maps:get("vpair-pos", Fx, nil), nil))) of
                    true -> R = xa_be_wasm_emit_vpair(Ins, xa_air_v_inst_at(Insts, al_wrap((I + 1))), Bi, I, Fx, Mc, Acc),
                    xa_be_wasm_emit_insts(Insts, al_wrap((I + 2)), N, Bi, Fx, al_cdr(R), al_car(R));
                    false -> Src = xa_air_inst_src(Ins),
                    Acc0 = case ((not (Src =:= nil orelse Src =:= [])) andalso (not al_null(xa_be_wasm_o(Mc, "dbg")))) of
                        true -> al_cons([dbg, Src], Acc);
                        false -> Acc
                    end,
                    Cw = case al_truthy(maps:get("cold-wrap", Fx, nil)) of
                        true ->
                            xa_be_wasm_safepoint_p(Ins, maps:get("nogc", Mc, nil));
                        false -> nil
                    end,
                    Acc1 = case al_truthy(Cw) of
                        true -> xa_be_wasm_pro(al_put(Fx, "framed", true), Mc, Acc0);
                        false -> Acc0
                    end,
                    R_1 = xa_be_wasm_lower_inst(Ins, Bi, I, Fx, Mc, Acc1),
                    A0 = case al_truthy(Cw) of
                        true -> xa_be_wasm_epi(al_put(Fx, "framed", true), al_cdr(R_1), al_car(R_1));
                        false -> al_car(R_1)
                    end,
                    A1 = case (al_truthy(maps:get("use-tlim8", Fx, nil)) andalso
                        al_truthy(xa_be_wasm_may_grow_p(Ins, xa_be_wasm_mc_nogrow(al_cdr(R_1))))) of
                        true -> xa_obj_wasm_local_set(maps:get("tlim8", Fx, nil), xa_obj_wasm_global_get(xa_be_wasm_g_lim(8), A0));
                        false -> A0
                    end,
                    xa_be_wasm_emit_insts(Insts, al_wrap((I + 1)), N, Bi, Fx, al_cdr(R_1), A1)
                end
            end
    end.

%% Emit all blocks in order, closing a Wasm label only when the next block has one.
xa_be_wasm_emit_blks(Blks, I, N, Fx, Mc, Acc) ->
    case (I >= N) of
        true -> al_cons(Acc, Mc);
        false ->
            R = xa_be_wasm_emit_blk(xa_air_v_blk_at(Blks, I), I, Fx, Mc, Acc),
            Close = ((I < al_wrap((N - 1))) andalso
                (xa_be_wasm_label_level(Fx, I) < xa_be_wasm_label_level(Fx, al_wrap((I + 1))))),
            A1 = case al_truthy(Close) of
                true -> xa_obj_wasm_end(al_car(R));
                false -> al_car(R)
            end,
            xa_be_wasm_emit_blks(Blks, al_wrap((I + 1)), N, Fx, al_cdr(R), A1)
    end.

%% Open k nested void blocks.
xa_be_wasm_open_blocks(K, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> xa_be_wasm_open_blocks(al_wrap((K - 1)), xa_obj_wasm_block(64, Acc))
    end.

%% Force a collection at the slow allocator boundary when the host enables the test mode.
xa_be_wasm_alloc_pro(Nm, Mc, Acc) ->
    case (Nm =:= "rt_alloc") of
        true -> _Th1 = Acc,
        _Th2 = xa_obj_wasm_global_get(xa_be_wasm_g_gc_stress(), _Th1),
        _Th3 = xa_obj_wasm_if(64, _Th2),
        _Th4 = xa_obj_wasm_local_get(0, _Th3),
        _Th5 = xa_be_wasm_rcall(xa_be_wasm_fidx("rt_alloc_slow", Mc), Mc, _Th4),
        xa_obj_wasm_end(_Th5);
        false -> case (Nm =:= "rt_b_cons") of
            true -> _Th1_1 = Acc,
            _Th2_1 = xa_obj_wasm_global_get(xa_be_wasm_g_gc_stress(), _Th1_1),
            _Th3_1 = xa_obj_wasm_if(64, _Th2_1),
            _Th4_1 = xa_obj_wasm_local_get(0, _Th3_1),
            _Th5_1 = xa_obj_wasm_local_get(1, _Th4_1),
            _Th6 = xa_be_wasm_rcall(xa_be_wasm_fidx("rt_cons_slow", Mc), Mc, _Th5_1),
            xa_obj_wasm_end(_Th6);
            false -> case (Nm =:= "rt_alloc_slow") of
                true -> _Th1_2 = Acc,
                _Th2_2 = xa_obj_wasm_global_get(xa_be_wasm_g_gc_stress(), _Th1_2),
                _Th3_2 = xa_obj_wasm_if(64, _Th2_2),
                _Th4_2 = xa_obj_wasm_call(xa_be_wasm_fidx("rt_gc_entry", Mc), _Th3_2),
                _Th5_2 = xa_obj_wasm_global_get(xa_be_wasm_g_gc_stress_count(), _Th4_2),
                _Th6_1 = xa_obj_wasm_i64_const(1, _Th5_2),
                _Th7 = xa_obj_wasm_op(124, _Th6_1),
                _Th8 = xa_obj_wasm_global_set(xa_be_wasm_g_gc_stress_count(), _Th7),
                xa_obj_wasm_end(_Th8);
                false -> Acc
            end
        end
    end.

%% Enter the loop's first block or the block selected by a previously taken backward edge.
xa_be_wasm_emit_dispatch(Fx, Acc) ->
    Depths = maps:get("dispatch-depths", Fx, nil),
    case (Depths =:= nil orelse Depths =:= []) of
        true -> Acc;
        false ->
            _Th1 = Acc,
            _Th2 = xa_obj_wasm_block(64, _Th1),
            _Th3 = xa_obj_wasm_local_get(maps:get("tpc", Fx, nil), _Th2),
            _Th4 = xa_obj_wasm_br_table(Depths, 0, _Th3),
            xa_obj_wasm_end(_Th4)
    end.

%% Emit one slot-resident entry-parameter store via outlined `__wasm_w<k>` when available, else inline `i64.store`.
% local
xa_be_wasm_init_slot_store(K, I, Tsb, Wm, Acc) ->
    Wf = case (Wm =:= nil orelse Wm =:= []) of
        true -> nil;
        false -> maps:get(K, Wm, nil)
    end,
    case (not (Wf =:= nil orelse Wf =:= [])) of
        true -> xa_obj_wasm_call(Wf, xa_obj_wasm_local_get(I, Acc));
        false ->
            _Th1 = Acc,
            _Th2 = xa_obj_wasm_local_get(Tsb, _Th1),
            _Th3 = xa_obj_wasm_local_get(I, _Th2),
            xa_obj_wasm_mem(55, 3, al_wrap((8 * K)), _Th3)
    end.

%% Tail-recursive worker of xa-be-wasm-init-slot-params.
% local
xa_be_wasm_init_slot_params_loop(Fps, Eps, I, Srm, Tsb, Wm, Acc) ->
    case (Fps =:= nil orelse Fps =:= []) of
        true -> Acc;
        false ->
            Fnm = xa_air_v_param_name(al_car(Fps)),
            Enm = case (is_list(Eps) andalso Eps =/= []) of
                true -> xa_air_v_param_name(al_car(Eps));
                false -> nil
            end,
            K1 = maps:get(Fnm, Srm, nil),
            K2 = case ((not (Enm =:= nil orelse Enm =:= [])) andalso (not (Enm =:= Fnm))) of
                true -> maps:get(Enm, Srm, nil);
                false -> nil
            end,
            A1 = case (K1 =:= nil orelse K1 =:= []) of
                true -> Acc;
                false -> xa_be_wasm_init_slot_store(K1, I, Tsb, Wm, Acc)
            end,
            A2 = case (K2 =:= nil orelse K2 =:= []) of
                true -> A1;
                false -> xa_be_wasm_init_slot_store(K2, I, Tsb, Wm, A1)
            end,
            xa_be_wasm_init_slot_params_loop(
                al_cdr(Fps),
                case (is_list(Eps) andalso Eps =/= []) of
                    true -> al_cdr(Eps);
                    false -> nil
                end,
                al_wrap((I + 1)),
                Srm,
                Tsb,
                Wm,
                A2
            )
    end.

%% Spill any slot-resident entry parameters into their shadow slots before entering the CFG loop.
xa_be_wasm_init_slot_params(Fn, Fx, Acc) ->
    Srm = maps:get("slot-res", Fx, nil),
    case ((Srm =:= nil orelse Srm =:= []) orelse (al_len(Srm) =:= 0)) of
        true -> Acc;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Eps = case (xa_air_v_nblks(Blks) > 0) of
                true -> xa_air_blk_params(xa_air_v_blk_at(Blks, 0));
                false -> nil
            end,
            xa_be_wasm_init_slot_params_loop(
                xa_air_fn_params(Fn),
                Eps,
                0,
                Srm,
                maps:get("tsb", Fx, nil),
                maps:get("wslot-m", Fx, nil),
                Acc
            )
    end.

%% Emit the whole function body (prologue + structured reducible CFG or fallback dispatcher), returning (body-rev . mc).
xa_be_wasm_emit_body(Fn, Fx, Mc) ->
    case (not al_null(maps:get("scfg", Fx, nil))) of
        true -> xa_be_wasm_scfg_emit_body(Fn, Fx, Mc);
        false ->
            Blks = xa_air_fn_blocks(Fn),
            A0 = xa_be_wasm_init_slot_params(
                Fn,
                Fx,
                xa_be_wasm_pro(Fx, Mc, xa_be_wasm_alloc_pro(xa_air_fn_name(Fn), Mc, nil))
            ),
            Back = maps:get("back", Fx, nil),
            A1 = xa_be_wasm_open_blocks(
                maps:get("nlabels", Fx, nil),
                case al_truthy(Back) of
                    true -> xa_obj_wasm_loop(64, A0);
                    false -> A0
                end
            ),
            R = xa_be_wasm_emit_blks(Blks, 0, maps:get("nb", Fx, nil), Fx, Mc, xa_be_wasm_emit_dispatch(Fx, A1)),
            A2 = case al_truthy(Back) of
                true -> xa_obj_wasm_end(al_car(R));
                false -> al_car(R)
            end,
            al_cons(xa_obj_wasm_unreachable(A2), al_cdr(R))
    end.

%% Compile one AIR function to (list name type-params type-results locals body-rev), threading mc. Dual-width AVX2
%% selects legalize to 2x128-bit SIMD128 loops (failing closed to xa-air-opt-lv-avx2-strip-fn on unsupported shapes);
%% under --wasm-no-simd they strip to 128-bit, scalarize 128-bit copies, and reject any remaining v128 value.
xa_be_wasm_compile_fn(Fn00, Dm, Flm, RtP, Mc) ->
    Ns = xa_be_wasm_o(Mc, "no-simd"),
    Leaf = case al_truthy(RtP) of
        true -> xa_be_wasm_media_leaf_rec(xa_air_fn_name(Fn00), Ns);
        false -> nil
    end,
    case (not (Leaf =:= nil orelse Leaf =:= [])) of
        true -> al_cons(Leaf, Mc);
        false ->
            Fn0 = case al_truthy(Ns) of
                true -> xa_air_opt_lv_avx2_strip_fn(Fn00);
                false -> xa_be_wasm_w256_fn(Fn00, Mc)
            end,
            Fn1 = case al_truthy(Ns) of
                true -> xa_be_wasm_nosimd_fn(Fn0);
                false -> Fn0
            end,
            Fn = xa_be_wasm_prune_fn(Fn1),
            Nm = xa_air_fn_name(Fn),
            Pv = xa_be_wasm_param_vts(xa_air_fn_params(Fn), nil),
            Msg = xa_be_wasm_fn_unsup(Fn, Mc),
            case (not (Msg =:= nil orelse Msg =:= [])) of
                true -> error(("unsupported on wasm32: " ++ Msg ++ " in " ++ al_str(Nm)));
                false -> Fx = xa_be_wasm_mk_fx(Fn, Dm, Flm, RtP, Mc),
                _ = case (al_truthy(Ns) andalso
                    (al_truthy(xa_air_v_in_list_p(123, Pv)) orelse
                        al_truthy(xa_air_v_in_list_p(123, maps:get("res", Fx, nil))) orelse
                        al_truthy(xa_air_v_in_list_p(123, maps:get("ltypes", Fx, nil))))) of
                    true -> error(("unsupported on wasm32 with --wasm-no-simd: v128 value in " ++ al_str(Nm)));
                    false -> true
                end,
                R = xa_be_wasm_emit_body(Fn, Fx, Mc),
                Mc1 = xa_obj_wasm_rec_dbg_vmap(al_cdr(R), RtP, Nm, Fn, Fx, Pv),
                Nspec = xa_be_wasm_nat_patch_spec(Fx, Mc1),
                al_cons(case (Nspec =:= nil orelse Nspec =:= []) of
    true -> [Nm, Pv, maps:get("res", Fx, nil), lists:reverse(maps:get("ltypes", Fx, nil)), al_car(R)];
    false -> [Nm, Pv, maps:get("res", Fx, nil), lists:reverse(maps:get("ltypes", Fx, nil)), al_car(R), Nspec]
end, Mc1)
            end
    end.

%% --wasm-no-simd use counts of a block's instructions, threading (all references, v.store value references, names
%% defined by 128-bit v.load).
xa_be_wasm_ns_count_insts(Insts, I, N, C) ->
    case (I >= N) of
        true -> C;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            D = al_car(xa_air_inst_dsts(Ins)),
            V = case (Op =:= "v.store") of
                true -> al_nth(3, Args);
                false -> nil
            end,
            xa_be_wasm_ns_count_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                [
                    xa_air_ra_chk_cc_count_vids(xa_be_wasm_ops_vars(Args, nil), al_nth(0, C)),
                    case (xa_air_v_op_tag(V) =:= var) of
                        true -> xa_air_ra_chk_cc_count_vids([al_nth(1, V)], al_nth(1, C));
                        false -> al_nth(1, C)
                    end,
                    case ((Op =:= "v.load") andalso al_truthy(xa_be_wasm_v128_ty_p(xa_air_v_param_type(D)))) of
                        true -> al_put(al_nth(2, C), xa_air_v_dst_name(D), true);
                        false -> al_nth(2, C)
                    end
                ]
            )
    end.

%% Use counts of all blocks, terminator operands included.
xa_be_wasm_ns_count(Blks, I, N, C) ->
    case (I >= N) of
        true -> C;
        false ->
            B = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(B),
            C1 = xa_be_wasm_ns_count_insts(Insts, 0, xa_air_v_ninsts(Insts), C),
            Tm = xa_air_blk_term(B),
            xa_be_wasm_ns_count(
                Blks,
                al_wrap((I + 1)),
                N,
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> C1;
                    false -> al_cons(xa_air_ra_chk_cc_count_vids(xa_be_wasm_ops_vars(xa_air_term_args(Tm), nil), al_car(C1)), al_cdr(C1))
                end
            )
    end.

%% Whether 128-bit value nm is scalarized: a v.load result whose every reference is a v.store value.
xa_be_wasm_ns_p(Nm, C) ->
    case (not (Nm =:= nil orelse Nm =:= [])) of
        true ->
            case al_truthy(maps:get(Nm, al_nth(2, C), nil)) of
                true ->
                    (maps:get(Nm, al_nth(0, C), nil) =:= maps:get(Nm, al_nth(1, C), nil));
                false -> nil
            end;
        false -> nil
    end.

%% Rewrite a scalarized v.load (v.store) into two i64 l.load (l.store) at off and off + 8, adding the offset in a
%% fresh i64 when it is not an immediate. Returns (insts-rev . valtbl).
xa_be_wasm_ns_split(Ins, Nm, Bi, I, Vt, Acc) ->
    Args = xa_air_inst_args(Ins),
    Ld = (al_str(xa_air_inst_op(Ins)) =:= "v.load"),
    Off = al_nth(2, Args),
    Imm = (xa_air_v_op_tag(Off) =:= 'imm-i'),
    Tmp = (al_str(Nm) ++ ("%o" ++ (al_str(Bi) ++ ("_" ++ al_str(I))))),
    Off8 = case al_truthy(Imm) of
        true -> ['imm-i', (al_nth(1, Off) + 8)];
        false -> [var, Tmp]
    end,
    Pre = case al_truthy(Imm) of
        true -> Acc;
        false -> al_cons(xa_air_mk_inst([[Tmp, "i64"]], "l.add", [Off, ['imm-i', 8]], nil, nil, nil), Acc)
    end,
    Lo = (al_str(Nm) ++ "%lo"),
    Hi = (al_str(Nm) ++ "%hi"),
    Ty = ['imm-type', "i64"],
    Base = al_nth(1, Args),
    Vt0 = case al_truthy(Imm) of
        true -> Vt;
        false -> xa_be_wasm_mput(Tmp, [Tmp, "i64", nil], Vt)
    end,
    Vt1 = begin
        _Th1 = Vt0,
        _Th2 = xa_be_wasm_mput(Lo, [Lo, "i64", nil], _Th1),
        xa_be_wasm_mput(Hi, [Hi, "i64", nil], _Th2)
    end,
    al_cons(case al_truthy(Ld) of
    true -> [xa_air_mk_inst([[Hi, "i64"]], "l.load", [Ty, Base, Off8], nil, nil, nil) | al_cons(xa_air_mk_inst([[Lo, "i64"]], "l.load", [Ty, Base, Off], nil, nil, nil), Pre)];
    false -> [xa_air_mk_inst(nil, "l.store", [Ty, Base, Off8, [var, Hi]], nil, nil, nil) | al_cons(xa_air_mk_inst(nil, "l.store", [Ty, Base, Off, [var, Lo]], nil, nil, nil), Pre)]
end, Vt1).

%% Scalarize one block's instructions. Returns (insts-rev . valtbl).
xa_be_wasm_ns_insts(Insts, I, N, Bi, C, Vt, Acc) ->
    case (I >= N) of
        true -> al_cons(Acc, Vt);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            V = al_nth(3, xa_air_inst_args(Ins)),
            Nm = case (Op =:= "v.load") of
                true -> xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins)));
                false -> case ((Op =:= "v.store") andalso (xa_air_v_op_tag(V) =:= var)) of
                    true -> al_nth(1, V);
                    false -> nil
                end
            end,
            R = case al_truthy(xa_be_wasm_ns_p(Nm, C)) of
                true -> xa_be_wasm_ns_split(Ins, Nm, Bi, I, Vt, Acc);
                false -> al_cons(al_cons(Ins, Acc), Vt)
            end,
            xa_be_wasm_ns_insts(Insts, al_wrap((I + 1)), N, Bi, C, al_cdr(R), al_car(R))
    end.

%% Scalarize every block. Returns (blocks-rev . valtbl).
xa_be_wasm_ns_blks(Blks, I, N, C, Vt, Acc) ->
    case (I >= N) of
        true -> al_cons(Acc, Vt);
        false ->
            B = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(B),
            R = xa_be_wasm_ns_insts(Insts, 0, xa_air_v_ninsts(Insts), I, C, Vt, nil),
            B1 = xa_air_mk_blk(
                xa_air_blk_id(B),
                xa_air_blk_name(B),
                xa_air_blk_params(B),
                xa_air_list_to_vec(lists:reverse(al_car(R))),
                xa_air_blk_term(B),
                xa_air_blk_attrs(B)
            ),
            xa_be_wasm_ns_blks(Blks, al_wrap((I + 1)), N, C, al_cdr(R), al_cons(B1, Acc))
    end.

%% --wasm-no-simd: lower the 128-bit copies of the runtime (a v.load feeding only v.stores, as in the GC's object
%% moves) to scalar i64 loads and stores; any other vector code is left for the fail-closed pre-scan.
xa_be_wasm_nosimd_fn(Fn) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = xa_air_v_nblks(Blks),
    C = xa_be_wasm_ns_count(Blks, 0, Nb, [#{}, #{}, #{}]),
    case (al_len(al_nth(2, C)) =:= 0) of
        true -> Fn;
        false ->
            R = xa_be_wasm_ns_blks(
                Blks,
                0,
                Nb,
                C,
                begin
                    Vt = xa_air_fn_valtbl(Fn),
                    case (Vt =:= nil orelse Vt =:= []) of
                        true -> #{};
                        false -> Vt
                    end
                end,
                nil
            ),
            xa_air_mk_fn(
                xa_air_fn_name(Fn),
                xa_air_fn_params(Fn),
                xa_air_fn_rets(Fn),
                xa_air_fn_effects(Fn),
                xa_air_fn_caps(Fn),
                xa_air_list_to_vec(lists:reverse(al_car(R))),
                al_cdr(R),
                xa_air_fn_valord(Fn),
                xa_air_fn_blkidx(Fn),
                xa_air_fn_attrs(Fn)
            )
    end.

%% Compile a list of AIR functions, accumulating compiled records (reversed).
xa_be_wasm_compile_fns(Fns, Dm, Flm, RtP, Mc, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(Acc, Mc);
        false ->
            R = xa_be_wasm_compile_fn(al_car(Fns), Dm, Flm, RtP, Mc),
            xa_be_wasm_compile_fns(al_cdr(Fns), Dm, Flm, RtP, al_cdr(R), al_cons(al_car(R), Acc))
    end.

%% (ety lanes lane-bytes bytes) of a 16-byte AIR vector type, failing closed on any other type or width: wasm32
%% SIMD128 has only 128-bit vectors (256-bit AIR vectors are x86-64 AVX only).
xa_be_wasm_vinfo(Vty) ->
    case ((is_list(Vty) andalso Vty =/= []) andalso
        (al_car(Vty) =:= vec) andalso
        (al_nth(3, xa_be_x64_vec_info(Vty)) =:= 16)) of
        true -> xa_be_x64_vec_info(Vty);
        false -> error(("unsupported on wasm32: " ++ (format_sexp(Vty) ++ " is not a 128-bit vector type")))
    end.

%% Declared AIR type of operand op (a vector variable's (vec T N) type).
xa_be_wasm_vop_ty(Op, Fx) ->
    xa_air_v_op_type(Op, maps:get("valtbl", Fx, nil)).

%% Whether a lane element type is f32 or f64.
xa_be_wasm_vfl_p(Ety) ->
    ((Ety =:= "f32") orelse (Ety =:= "f64")).

%% SIMD128 sub-opcode of a lane-wise binary AIR op on element type ety, or nil where the op needs an expansion
%% (float and i64 min/max, i8 multiply). Integer compares and min/max are signed.
xa_be_wasm_vbin_code(Op, Ety) ->
    K = case (Ety =:= "i8") of
        true -> 0;
        false -> case (Ety =:= "i16") of
            true -> 1;
            false -> case (Ety =:= "i32") of
                true -> 2;
                false -> case (Ety =:= "i64") of
                    true -> 3;
                    false -> case (Ety =:= "f32") of
                        true -> 4;
                        false -> 5
                    end
                end
            end
        end
    end,
    xa_be_wasm_str_case(
        Op,
        ("v.add")(al_nth(K, [110, 142, 174, 206, 228, 240])),
        ("v.sub")(al_nth(K, [113, 145, 177, 209, 229, 241])),
        ("v.mul")(al_nth(K, [nil, 149, 181, 213, 230, 242])),
        ("v.div")(al_nth(K, [nil, nil, nil, nil, 231, 243])),
        ("v.cmpeq")(al_nth(K, [35, 45, 55, 214, 65, 71])),
        ("v.cmpgt")(al_nth(K, [39, 49, 59, 217, 68, 74])),
        ("v.min")(al_nth(K, [118, 150, 182, nil, nil, nil])),
        ("v.max")(al_nth(K, [120, 152, 184, nil, nil, nil])),
        ("v.and")(78),
        ("v.or")(80),
        ("v.xor")(81),
        else_(nil)
    ).

%% Push vector operands x then y and apply SIMD128 sub-opcode code. Returns (acc . mc).
xa_be_wasm_vpush2(X, Y, Code, Fx, Mc, Acc) ->
    R0 = xa_be_wasm_op(X, 123, nil, Fx, Mc, Acc),
    R1 = xa_be_wasm_op(Y, 123, nil, Fx, al_cdr(R0), al_car(R0)),
    al_cons(xa_obj_wasm_simd(Code, al_car(R1)), al_cdr(R1)).

%% pmin/pmax sub-opcode for f32/f64 lanes, applied to (b, a): pmin(b, a) = (a < b) ? a : b and pmax(b, a) =
%% (a > b) ? a : b, exactly AIR float v.min/v.max (b on NaN or equal lanes, like minps/maxps with a as destination).
xa_be_wasm_vfmm_code(MinP, Ety) ->
    case (Ety =:= "f32") of
        true -> case al_truthy(MinP) of
            true -> 234;
            false -> 235
        end;
        false -> case al_truthy(MinP) of
            true -> 246;
            false -> 247
        end
    end.

%% i64x2 signed min/max: v128.bitselect(a, b, i64x2.gt_s(b, a)) for min, bitselect(a, b, gt_s(a, b)) for max.
xa_be_wasm_emit_v_i64mm(MinP, A, B, Fx, Mc, Acc) ->
    R0 = xa_be_wasm_op(A, 123, nil, Fx, Mc, Acc),
    R1 = xa_be_wasm_op(B, 123, nil, Fx, al_cdr(R0), al_car(R0)),
    R2 = case al_truthy(MinP) of
        true -> xa_be_wasm_vpush2(B, A, 217, Fx, al_cdr(R1), al_car(R1));
        false -> xa_be_wasm_vpush2(A, B, 217, Fx, al_cdr(R1), al_car(R1))
    end,
    al_cons(xa_obj_wasm_simd(82, al_car(R2)), al_cdr(R2)).

%% i8x16 wrapping multiply: the even (low) bytes of the i16x8.extmul_low/high_i8x16_s products, by one shuffle.
xa_be_wasm_emit_v_i8mul(A, B, Fx, Mc, Acc) ->
    R0 = xa_be_wasm_vpush2(A, B, 156, Fx, Mc, Acc),
    R1 = xa_be_wasm_vpush2(A, B, 157, Fx, al_cdr(R0), al_car(R0)),
    al_cons(xa_obj_wasm_simd_bytes(13, [0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30], al_car(R1)), al_cdr(R1)).

%% Push a lane-wise binary v.* op (add sub mul div min max and or xor cmpeq cmpgt) onto the Wasm stack, keeping
%% the exact AIR operand order of every float op so NaN payload selection matches the scalar -O1 code.
xa_be_wasm_push_vbin(Ins, Op, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    A = al_nth(0, Args),
    B = al_nth(1, Args),
    Ety = al_nth(0, xa_be_wasm_vinfo(xa_be_wasm_vop_ty(A, Fx))),
    Code = xa_be_wasm_vbin_code(Op, Ety),
    Mm = ((Op =:= "v.min") orelse (Op =:= "v.max")),
    case (not (Code =:= nil orelse Code =:= [])) of
        true -> xa_be_wasm_vpush2(A, B, Code, Fx, Mc, Acc);
        false -> case (al_truthy(Mm) andalso al_truthy(xa_be_wasm_vfl_p(Ety))) of
            true -> xa_be_wasm_vpush2(B, A, xa_be_wasm_vfmm_code((Op =:= "v.min"), Ety), Fx, Mc, Acc);
            false -> case (al_truthy(Mm) andalso (Ety =:= "i64")) of
                true -> xa_be_wasm_emit_v_i64mm((Op =:= "v.min"), A, B, Fx, Mc, Acc);
                false -> case ((Op =:= "v.mul") andalso (Ety =:= "i8")) of
                    true -> xa_be_wasm_emit_v_i8mul(A, B, Fx, Mc, Acc);
                    false -> error(("unsupported on wasm32: " ++ (Op ++ (" on " ++ Ety))))
                end
            end
        end
    end.

%% Lower a lane-wise binary v.* op into its v128 destination.
xa_be_wasm_emit_vbin(Ins, Op, Fx, Mc, Acc) ->
    D0 = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
    R = xa_be_wasm_push_vbin(Ins, Op, Fx, Mc, Acc),
    al_cons(xa_be_wasm_set(D0, 123, Fx, al_car(R)), al_cdr(R)).

%% Push `v.sqrt` of `(vec f32 4)` (`f32x4.sqrt`, 227) or `(vec f64 2)` (`f64x2.sqrt`, 239) onto the Wasm stack.
xa_be_wasm_push_vsqrt(Ins, Fx, Mc, Acc) ->
    Src = al_car(xa_air_inst_args(Ins)),
    Ety = al_nth(0, xa_be_wasm_vinfo(xa_be_wasm_vop_ty(Src, Fx))),
    Code = case (Ety =:= "f32") of
        true -> 227;
        false -> case (Ety =:= "f64") of
            true -> 239;
            false -> error(("unsupported on wasm32: v.sqrt on " ++ Ety))
        end
    end,
    R = xa_be_wasm_op(Src, 123, nil, Fx, Mc, Acc),
    al_cons(xa_obj_wasm_simd(Code, al_car(R)), al_cdr(R)).

%% Lower `v.sqrt` into its v128 destination, lane-wise IEEE-754 exactly like `l.fsqrt`.
xa_be_wasm_emit_vsqrt(Ins, Fx, Mc, Acc) ->
    D0 = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
    R = xa_be_wasm_push_vsqrt(Ins, Fx, Mc, Acc),
    al_cons(xa_be_wasm_set(D0, 123, Fx, al_car(R)), al_cdr(R)).

%% Push lane k of float vector op as an f64 (f32 lanes promoted exactly). Returns (acc . mc).
xa_be_wasm_vlane_f64(Op, Ety, K, Fx, Mc, Acc) ->
    R = xa_be_wasm_op(Op, 123, nil, Fx, Mc, Acc),
    al_cons(case (Ety =:= "f32") of
    true -> al_cons(187, xa_obj_wasm_simd_lane(31, K, al_car(R)));
    false -> xa_obj_wasm_simd_lane(33, K, al_car(R))
end, al_cdr(R)).

%% Push lane k of integer vector op as an i64, sign-extended from the lane width. Returns (acc . mc).
xa_be_wasm_vlane_i64(Op, Ety, K, Fx, Mc, Acc) ->
    R = xa_be_wasm_op(Op, 123, nil, Fx, Mc, Acc),
    al_cons(xa_be_wasm_str_case(
    Ety,
    ("i8")(al_cons(172, xa_obj_wasm_simd_lane(21, K, al_car(R)))),
    ("i16")(al_cons(172, xa_obj_wasm_simd_lane(24, K, al_car(R)))),
    ("i32")(al_cons(172, xa_obj_wasm_simd_lane(27, K, al_car(R)))),
    else_(xa_obj_wasm_simd_lane(29, K, al_car(R)))
), al_cdr(R)).

%% Prepend n lanes of the eb-byte little-endian two's-complement image of integer v (v128.const immediate bytes).
xa_be_wasm_vconst_rep(V, Eb, N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_be_wasm_vconst_rep(V, Eb, al_wrap((N - 1)), xa_obj_wasm_le(V, Eb, Acc))
    end.

%% Lower v.broadcast: an integer immediate on integer lanes becomes v128.const (the low lane bits of the value), any
%% other source a splat (i64 sources wrapped to i32 for i8/i16/i32 lanes, which keeps the low lane bits exactly).
xa_be_wasm_emit_vpack(Ins, Fx, Mc, Acc) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    Rem = case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type') of
        true -> al_cdr(Args);
        false -> Args
    end,
    A0 = al_nth(0, Rem),
    A1 = al_nth(1, Rem),
    D = al_car(xa_air_inst_dsts(Ins)),
    HiP = (Op =:= "v.packh"),
    VecP = case HiP of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_v_vec_type_p(xa_be_wasm_vop_ty(A0, Fx))
    end,
    case al_truthy(VecP) of
        true ->
            R0 = xa_be_wasm_op(A0, 123, nil, Fx, Mc, Acc),
            R1 = xa_be_wasm_op(A1, 123, nil, Fx, al_cdr(R0), al_car(R0)),
            Lanes = case al_truthy(HiP) of
                true -> [8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 26, 27, 28, 29, 30, 31];
                false -> [0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23]
            end,
            S1 = xa_obj_wasm_simd_bytes(13, Lanes, al_car(R1)),
            al_cons(xa_be_wasm_set(xa_air_v_dst_name(D), 123, Fx, S1), al_cdr(R1));
        false ->
            R0_1 = xa_be_wasm_op(A0, 124, nil, Fx, Mc, Acc),
            S0 = xa_obj_wasm_simd(20, al_car(R0_1)),
            R1_1 = xa_be_wasm_op(A1, 124, nil, Fx, al_cdr(R0_1), S0),
            S1_1 = xa_obj_wasm_simd_lane(34, 1, al_car(R1_1)),
            al_cons(xa_be_wasm_set(xa_air_v_dst_name(D), 123, Fx, S1_1), al_cdr(R1_1))
    end.

xa_be_wasm_emit_vbcast(Ins, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    HasTy = (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type'),
    Src = case al_truthy(HasTy) of
        true -> al_nth(1, Args);
        false -> al_car(Args)
    end,
    D = al_car(xa_air_inst_dsts(Ins)),
    Vi = xa_be_wasm_vinfo(
        case al_truthy(HasTy) of
            true -> xa_air_v_op_arg1(al_car(Args));
            false -> xa_air_v_param_type(D)
        end
    ),
    Ety = al_nth(0, Vi),
    Fl = xa_be_wasm_vfl_p(Ety),
    R = case ((xa_air_v_op_tag(Src) =:= 'imm-i') andalso (not al_truthy(Fl))) of
        true ->
            al_cons(xa_be_wasm_vconst_rep(
    xa_air_v_op_arg1(Src),
    al_nth(2, Vi),
    al_nth(1, Vi),
    xa_obj_wasm_simd(12, Acc)
), Mc);
        false ->
            R0 = xa_be_wasm_op(
                Src,
                case (Ety =:= "f64") of
                    true -> 124;
                    false -> case (Ety =:= "f32") of
                        true -> 125;
                        false -> 126
                    end
                end,
                nil,
                Fx,
                Mc,
                Acc
            ),
            A0 = case (al_truthy(Fl) orelse (Ety =:= "i64")) of
                true -> al_car(R0);
                false -> al_cons(167, al_car(R0))
            end,
            al_cons(xa_obj_wasm_simd(
    xa_be_wasm_str_case(Ety, ("i8")(15), ("i16")(16), ("i32")(17), ("i64")(18), ("f32")(19), else_(20)),
    A0
), al_cdr(R0))
    end,
    al_cons(xa_be_wasm_set(xa_air_v_dst_name(D), 123, Fx, al_car(R)), al_cdr(R)).

%% Lower v.extract of scalar lane k: integer lanes sign-extended into the i64 local (the canonical narrow form, as
%% AArch64 SMOV), float lanes into their f32/f64 local. Vector-part extraction needs a 256-bit source and fails closed.
xa_be_wasm_emit_vextract(Ins, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Rem = case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type') of
        true -> al_cdr(Args);
        false -> Args
    end,
    Src = al_nth(0, Rem),
    K = xa_air_v_op_arg1(al_nth(1, Rem)),
    D = al_car(xa_air_inst_dsts(Ins)),
    Vi = xa_be_wasm_vinfo(xa_be_wasm_vop_ty(Src, Fx)),
    Ety = al_nth(0, Vi),
    Chk = case (al_pairp(xa_air_v_param_type(D)) orelse
        (not is_number(K)) orelse
        (K < 0) orelse
        (K >= al_nth(1, Vi))) of
        true -> error(("unsupported on wasm32: v.extract lane " ++ format_sexp(al_nth(1, Rem))));
        false -> true
    end,
    R = case al_truthy(xa_be_wasm_vfl_p(Ety)) of
        true -> xa_be_wasm_op(Src, 123, nil, Fx, Mc, Acc);
        false -> xa_be_wasm_vlane_i64(Src, Ety, K, Fx, Mc, Acc)
    end,
    Pr = case (Ety =:= "f32") of
        true -> al_cons(125, xa_obj_wasm_simd_lane(31, K, al_car(R)));
        false -> case (Ety =:= "f64") of
            true -> al_cons(124, xa_obj_wasm_simd_lane(33, K, al_car(R)));
            false -> al_cons(126, al_car(R))
        end
    end,
    al_cons(xa_be_wasm_set(xa_air_v_dst_name(D), al_car(Pr), Fx, al_cdr(Pr)), al_cdr(R)).

%% Lower v.movemask: the lane sign bits in lane order (bit i from lane i, like pmovmskb / movmskps) through
%% i8x16/i16x8/i32x4/i64x2.bitmask, zero-extended to the i64 destination.
xa_be_wasm_emit_vmovemask(Ins, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Src = case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type') of
        true -> al_nth(1, Args);
        false -> al_car(Args)
    end,
    Ety = al_nth(0, xa_be_wasm_vinfo(xa_be_wasm_vop_ty(Src, Fx))),
    Code = case (Ety =:= "i8") of
        true -> 100;
        false -> case (Ety =:= "i16") of
            true -> 132;
            false -> case ((Ety =:= "i32") orelse (Ety =:= "f32")) of
                true -> 164;
                false -> 196
            end
        end
    end,
    R = xa_be_wasm_op(Src, 123, nil, Fx, Mc, Acc),
    al_cons(xa_be_wasm_set(
    xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
    126,
    Fx,
    al_cons(173, xa_obj_wasm_simd(Code, al_car(R)))
), al_cdr(R)).

%% Lower v.widen of the low lanes to double width (the verified forms): i64x2.extend_low_i32x4_s for i32 -> i64 and
%% f64x2.promote_low_f32x4 for f32 -> f64.
xa_be_wasm_emit_vwiden(Ins, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    HasTy = (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type'),
    Src = case al_truthy(HasTy) of
        true -> al_nth(1, Args);
        false -> al_car(Args)
    end,
    D = al_car(xa_air_inst_dsts(Ins)),
    Dety = al_nth(0, xa_be_wasm_vinfo(
    case al_truthy(HasTy) of
        true -> xa_air_v_op_arg1(al_car(Args));
        false -> xa_air_v_param_type(D)
    end
)),
    Sety = al_nth(0, xa_be_wasm_vinfo(xa_be_wasm_vop_ty(Src, Fx))),
    Code = case ((Dety =:= "i64") andalso (Sety =:= "i32")) of
        true -> 199;
        false -> case ((Dety =:= "f64") andalso (Sety =:= "f32")) of
            true -> 95;
            false -> error(("unsupported on wasm32: v.widen " ++ (Sety ++ (" -> " ++ Dety))))
        end
    end,
    R = xa_be_wasm_op(Src, 123, nil, Fx, Mc, Acc),
    al_cons(xa_be_wasm_set(xa_air_v_dst_name(D), 123, Fx, xa_obj_wasm_simd(Code, al_car(R))), al_cdr(R)).

%% Fold integer lanes k..n-1 of src into the i64 accumulator local tb with reduction rop (min/max select the lane
%% on lane < acc / lane > acc, as the AArch64 csel fold).
xa_be_wasm_vred_i(Rop, Src, Ety, K, N, Fx, Mc, Acc) ->
    case (K >= N) of
        true -> al_cons(Acc, Mc);
        false ->
            Tb = maps:get("tb", Fx, nil),
            Tc = maps:get("tc", Fx, nil),
            R = xa_be_wasm_vlane_i64(Src, Ety, K, Fx, Mc, Acc),
            A1 = case ((Rop =:= "min") orelse (Rop =:= "max")) of
                true ->
                    xa_be_wasm_asm(
                        al_car(R),
                        lset(Tc),
                        lget(Tc),
                        lget(Tb),
                        lget(Tc),
                        lget(Tb),
                        op(
                            case (Rop =:= "min") of
                                true -> 83;
                                false -> 85
                            end
                        ),
                        select(),
                        lset(Tb)
                    );
                false ->
                    xa_be_wasm_asm(
                        al_car(R),
                        lget(Tb),
                        op(
                            xa_be_wasm_str_case(
                                Rop,
                                ("mul")(126),
                                ("and")(131),
                                ("or")(132),
                                ("xor")(133),
                                ("add")(124),
                                else_(error(("unsupported on wasm32: v.reduce " ++ Rop)))
                            )
                        ),
                        lset(Tb)
                    )
            end,
            xa_be_wasm_vred_i(Rop, Src, Ety, al_wrap((K + 1)), N, Fx, al_cdr(R), A1)
    end.

%% Fold float lanes k..n-1 of src into the f64 accumulator local tf: add/mul in lane order, min/max keeping a NaN
%% accumulator, else taking a NaN lane, else the ordered min/max (the AArch64 kit's fold, bit for bit).
xa_be_wasm_vred_f(Rop, Src, Ety, K, N, Fx, Mc, Acc) ->
    case (K >= N) of
        true -> al_cons(Acc, Mc);
        false ->
            Tf = maps:get("tf", Fx, nil),
            Tf2 = maps:get("tf2", Fx, nil),
            R = xa_be_wasm_vlane_f64(Src, Ety, K, Fx, Mc, Acc),
            A1 = case ((Rop =:= "min") orelse (Rop =:= "max")) of
                true ->
                    xa_be_wasm_asm(
                        al_car(R),
                        lset(Tf2),
                        lget(Tf),
                        lget(Tf2),
                        lget(Tf),
                        lget(Tf),
                        op(98),
                        lget(Tf),
                        lget(Tf2),
                        op(
                            case (Rop =:= "min") of
                                true -> 101;
                                false -> 102
                            end
                        ),
                        op(114),
                        select(),
                        lset(Tf)
                    );
                false ->
                    xa_be_wasm_asm(
                        al_car(R),
                        lset(Tf2),
                        lget(Tf),
                        lget(Tf2),
                        op(
                            xa_be_wasm_str_case(
                                Rop,
                                ("mul")(162),
                                ("add")(160),
                                else_(error(("unsupported on wasm32: v.reduce " ++ Rop)))
                            )
                        ),
                        lset(Tf)
                    )
            end,
            xa_be_wasm_vred_f(Rop, Src, Ety, al_wrap((K + 1)), N, Fx, al_cdr(R), A1)
    end.

%% Keep the reduction accumulator on the stack in lane order, including f32's wide intermediate.
xa_be_wasm_vred_stack(Code, Src, Ety, K, N, Fx, Mc, Acc) ->
    case (K >= N) of
        true -> al_cons(Acc, Mc);
        false ->
            R = case al_truthy(xa_be_wasm_vfl_p(Ety)) of
                true -> xa_be_wasm_vlane_f64(Src, Ety, K, Fx, Mc, Acc);
                false -> xa_be_wasm_vlane_i64(Src, Ety, K, Fx, Mc, Acc)
            end,
            xa_be_wasm_vred_stack(
                Code,
                Src,
                Ety,
                al_wrap((K + 1)),
                N,
                Fx,
                al_cdr(R),
                case (K =:= 0) of
                    true -> al_car(R);
                    false -> al_cons(Code, al_car(R))
                end
            )
    end.

%% Select a stack-fold instruction only where the scalar lane order and operand types stay unchanged.
xa_be_wasm_vred_stack_op(Rop, Ety) ->
    case al_truthy(xa_be_wasm_vfl_p(Ety)) of
        true -> xa_be_wasm_str_case(Rop, ("add")(160), ("mul")(162), else_(nil));
        false ->
            xa_be_wasm_str_case(
                Rop,
                ("add")(124),
                ("mul")(126),
                ("and")(131),
                ("or")(132),
                ("xor")(133),
                else_(nil)
            )
    end.

%% Lower v.reduce (add mul and or xor min max, default add) of all lanes in lane order: integer lanes in i64 then
%% wrapped to the lane width, float lanes in f64 with one final rounding for f32.
xa_be_wasm_emit_vreduce(Ins, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    HasRop = (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym'),
    Rop = case al_truthy(HasRop) of
        true -> string:lowercase(al_str(xa_air_v_op_arg1(al_car(Args))));
        false -> "add"
    end,
    Rem = case al_truthy(HasRop) of
        true -> al_cdr(Args);
        false -> Args
    end,
    Src = case (xa_air_v_op_tag(al_car(Rem)) =:= 'imm-type') of
        true -> al_nth(1, Rem);
        false -> al_car(Rem)
    end,
    Vi = xa_be_wasm_vinfo(xa_be_wasm_vop_ty(Src, Fx)),
    Ety = al_nth(0, Vi),
    D0 = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
    Code = xa_be_wasm_vred_stack_op(Rop, Ety),
    case (not (Code =:= nil orelse Code =:= [])) of
        true -> R = xa_be_wasm_vred_stack(Code, Src, Ety, 0, al_nth(1, Vi), Fx, Mc, Acc),
        A = al_car(R),
        al_cons(case (Ety =:= "f32") of
    true -> xa_be_wasm_set(D0, 125, Fx, al_cons(182, A));
    false -> case (Ety =:= "f64") of
        true -> xa_be_wasm_set(D0, 124, Fx, A);
        false -> xa_be_wasm_set(D0, 126, Fx, xa_be_wasm_wrap(Ety, A))
    end
end, al_cdr(R));
        false -> case al_truthy(xa_be_wasm_vfl_p(Ety)) of
            true -> Tf = maps:get("tf", Fx, nil),
            R0 = xa_be_wasm_vlane_f64(Src, Ety, 0, Fx, Mc, Acc),
            R1 = xa_be_wasm_vred_f(
                Rop,
                Src,
                Ety,
                1,
                al_nth(1, Vi),
                Fx,
                al_cdr(R0),
                xa_obj_wasm_local_set(Tf, al_car(R0))
            ),
            A2 = xa_obj_wasm_local_get(Tf, al_car(R1)),
            al_cons(case (Ety =:= "f32") of
    true -> xa_be_wasm_set(D0, 125, Fx, al_cons(182, A2));
    false -> xa_be_wasm_set(D0, 124, Fx, A2)
end, al_cdr(R1));
            false -> Tb = maps:get("tb", Fx, nil),
            R0_1 = xa_be_wasm_vlane_i64(Src, Ety, 0, Fx, Mc, Acc),
            R1_1 = xa_be_wasm_vred_i(
                Rop,
                Src,
                Ety,
                1,
                al_nth(1, Vi),
                Fx,
                al_cdr(R0_1),
                xa_obj_wasm_local_set(Tb, al_car(R0_1))
            ),
            al_cons(xa_be_wasm_set(D0, 126, Fx, xa_be_wasm_wrap(Ety, xa_obj_wasm_local_get(Tb, al_car(R1_1)))), al_cdr(R1_1))
        end
    end.

%% SIMD128-lowered v.* ops beyond v.load / v.store / v.zeroupper (used by the fail-closed pre-scan).
xa_be_wasm_simd_op_p(Op) ->
    ((Op =:= "v.add") orelse
        (Op =:= "v.sub") orelse
        (Op =:= "v.mul") orelse
        (Op =:= "v.min") orelse
        (Op =:= "v.max") orelse
        (Op =:= "v.and") orelse
        (Op =:= "v.or") orelse
        (Op =:= "v.xor") orelse
        (Op =:= "v.cmpeq") orelse
        (Op =:= "v.cmpgt") orelse
        (Op =:= "v.fma") orelse
        (Op =:= "v.sdot") orelse
        (Op =:= "v.broadcast") orelse
        (Op =:= "v.pack") orelse
        (Op =:= "v.packh") orelse
        (Op =:= "v.extract") orelse
        (Op =:= "v.movemask") orelse
        (Op =:= "v.widen") orelse
        (Op =:= "v.reduce") orelse
        (Op =:= "v.div") orelse
        (Op =:= "v.sqrt") orelse
        (Op =:= "v.f16.widen") orelse
        (Op =:= "v.f16.narrow")).

%% Whether op is a v.* vector op (the fail-closed pre-scan width-checks every one of them).
xa_be_wasm_vop_p(Op) ->
    (is_list(Op) andalso (al_len(Op) > 2) andalso (al_sub(Op, 0, 2) =:= "v.")).

%% Whether vector type ty is a 16-byte (vec T N), the only width SIMD128 holds in one v128.
xa_be_wasm_v128_ty_p(Ty) ->
    ((is_list(Ty) andalso Ty =/= []) andalso
        (al_car(Ty) =:= vec) andalso
        (al_nth(3, xa_be_x64_vec_info(Ty)) =:= 16)).

%% Whether any vector type among the dsts types is not 16 bytes wide.
xa_be_wasm_v_wide_dsts_p(Dsts) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_wasm_v_wide_ty_p(xa_air_v_param_type(al_car(Dsts)))) of
            true -> true;
            false -> xa_be_wasm_v_wide_dsts_p(al_cdr(Dsts))
        end
    end.

%% Whether ty is a (vec T N) type that is not 16 bytes wide (scalar types are never wide).
xa_be_wasm_v_wide_ty_p(Ty) ->
    ((is_list(Ty) andalso Ty =/= []) andalso
        (al_car(Ty) =:= vec) andalso
        (not al_truthy(xa_be_wasm_v128_ty_p(Ty)))).

%% Whether v.* op names a vector type SIMD128 cannot hold: a v.load / v.store whose leading imm-type is not a 16-byte
%% vector, any other v.* op whose leading imm-type or result is a vector of another width (every vector operand is
%% some v.* op's result, so checking all of them covers every operand too).
xa_be_wasm_v_wide_p(Op, Args, Dsts) ->
    A0 = case (is_list(Args) andalso Args =/= []) of
        true -> al_car(Args);
        false -> nil
    end,
    Ty = case (xa_air_v_op_tag(A0) =:= 'imm-type') of
        true -> xa_air_v_op_arg1(A0);
        false -> nil
    end,
    case ((Op =:= "v.load") orelse (Op =:= "v.store")) of
        true -> (not al_truthy(xa_be_wasm_v128_ty_p(Ty)));
        false -> case al_truthy(xa_be_wasm_v_wide_ty_p(Ty)) of
            true -> true;
            false -> xa_be_wasm_v_wide_dsts_p(Dsts)
        end
    end.

%% Pass 1 of bytecode peephole: elide single-use `local.set L; local.get L`, self-copy `local.get L; local.set L`,
%% dead `local.tee L` (0 gets), and turn dead `local.set L` into `drop`.
xa_be_wasm_peep_dead_rw(Xs, Np, Gc, Sc, Tc, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_pairp(al_car(Xs)) of
            true -> xa_be_wasm_peep_dead_rw(al_cdr(Xs), Np, Gc, Sc, Tc, al_cons(al_car(Xs), Acc));
            false -> case (al_car(Xs) =:= 34) of
                true -> R1 = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
                Idx = al_car(R1),
                case ((Idx >= Np) andalso al_null(maps:get(Idx, Gc, nil))) of
                    true -> xa_be_wasm_peep_dead_rw(al_cdr(R1), Np, Gc, Sc, Tc, Acc);
                    false ->
                        Cp = xa_obj_wasm_pp_copy_imm(34, al_cdr(Xs), al_cons(34, Acc)),
                        xa_be_wasm_peep_dead_rw(al_car(Cp), Np, Gc, Sc, Tc, al_cdr(Cp))
                end;
                false -> case (al_car(Xs) =:= 32) of
                    true -> R1_1 = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
                    Idx_1 = al_car(R1_1),
                    Sk = xa_obj_wasm_pp_skip_dbg(al_cdr(R1_1), Acc),
                    R2 = al_car(Sk),
                    case ((is_list(R2) andalso R2 =/= []) andalso
                        (not al_pairp(al_car(R2))) andalso
                        (al_car(R2) =:= 33) andalso
                        (al_car(xa_obj_wasm_pp_uleb(al_cdr(R2), 0, 1)) =:= Idx_1)) of
                        true -> xa_be_wasm_peep_dead_rw(al_cdr(xa_obj_wasm_pp_uleb(al_cdr(R2), 0, 1)), Np, Gc, Sc, Tc, al_cdr(Sk));
                        false ->
                            Cp_1 = xa_obj_wasm_pp_copy_imm(32, al_cdr(Xs), al_cons(32, Acc)),
                            xa_be_wasm_peep_dead_rw(al_car(Cp_1), Np, Gc, Sc, Tc, al_cdr(Cp_1))
                    end;
                    false -> case (al_car(Xs) =:= 33) of
                        true -> R1_2 = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
                        Idx_2 = al_car(R1_2),
                        Rest = al_cdr(R1_2),
                        case ((Idx_2 >= Np) andalso
                            al_null(maps:get(Idx_2, Gc, nil)) andalso
                            al_null(maps:get(Idx_2, Tc, nil))) of
                            true -> xa_be_wasm_peep_dead_rw(Rest, Np, Gc, Sc, Tc, al_cons(26, Acc));
                            false -> case ((Idx_2 >= Np) andalso
                                (maps:get(Idx_2, Sc, nil) =:= 1) andalso
                                (maps:get(Idx_2, Gc, nil) =:= 1) andalso
                                al_null(maps:get(Idx_2, Tc, nil))) of
                                true -> Sk_1 = xa_obj_wasm_pp_skip_dbg(Rest, Acc),
                                Rest2 = al_car(Sk_1),
                                case ((is_list(Rest2) andalso Rest2 =/= []) andalso
                                    (not al_pairp(al_car(Rest2))) andalso
                                    (al_car(Rest2) =:= 32)) of
                                    true ->
                                        R2_1 = xa_obj_wasm_pp_uleb(al_cdr(Rest2), 0, 1),
                                        case (al_car(R2_1) =:= Idx_2) of
                                            true -> xa_be_wasm_peep_dead_rw(al_cdr(R2_1), Np, Gc, Sc, Tc, al_cdr(Sk_1));
                                            false ->
                                                Cp_2 = xa_obj_wasm_pp_copy_imm(33, al_cdr(Xs), al_cons(33, Acc)),
                                                xa_be_wasm_peep_dead_rw(al_car(Cp_2), Np, Gc, Sc, Tc, al_cdr(Cp_2))
                                        end;
                                    false ->
                                        Cp_3 = xa_obj_wasm_pp_copy_imm(33, al_cdr(Xs), al_cons(33, Acc)),
                                        xa_be_wasm_peep_dead_rw(al_car(Cp_3), Np, Gc, Sc, Tc, al_cdr(Cp_3))
                                end;
                                false -> Cp_4 = xa_obj_wasm_pp_copy_imm(33, al_cdr(Xs), al_cons(33, Acc)),
                                xa_be_wasm_peep_dead_rw(al_car(Cp_4), Np, Gc, Sc, Tc, al_cdr(Cp_4))
                            end
                        end;
                        false -> Cp_5 = xa_obj_wasm_pp_copy_imm(al_car(Xs), al_cdr(Xs), al_cons(al_car(Xs), Acc)),
                        xa_be_wasm_peep_dead_rw(al_car(Cp_5), Np, Gc, Sc, Tc, al_cdr(Cp_5))
                    end
                end
            end
        end
    end.

%% Fold identity `i32.const 1; i32.and` (after bool), `i32.const -1; i32.and`, or `i64.const -1; i64.and`.
xa_be_wasm_peep_and_id(AndOp, NextPrev, Rest, Acc) ->
    Sk = xa_obj_wasm_pp_skip_dbg(Rest, Acc),
    R = al_car(Sk),
    case ((is_list(R) andalso R =/= []) andalso (not al_pairp(al_car(R))) andalso (al_car(R) =:= AndOp)) of
        true -> [al_cdr(R), NextPrev, al_cdr(Sk)];
        false -> nil
    end.

%% Match `i64.const 3; i64.shl; [i64.const 8*K; i64.add/sub;] i64.const 3; i64.shr_s` right after a 32-bit or
%% narrower i64 producer (`i64.extend_i32_{s,u}` or `i64.load{8,16,32}_{s,u}`), unscaling `8*K -> K` (saving 6+ B).
xa_be_wasm_peep_narrow_unscale(AfterProd, AccProd) ->
    Sk1 = xa_obj_wasm_pp_skip_dbg(AfterProd, AccProd),
    R1 = al_car(Sk1),
    case (not ((is_list(R1) andalso R1 =/= []) andalso
        (not al_pairp(al_car(R1))) andalso
        (al_car(R1) =:= 66) andalso
        al_pairp(al_cdr(R1)) andalso
        (not al_pairp(al_car(al_cdr(R1)))) andalso
        (al_car(al_cdr(R1)) =:= 3))) of
        true -> nil;
        false ->
            Sk2 = xa_obj_wasm_pp_skip_dbg(al_cdr(al_cdr(R1)), al_cdr(Sk1)),
            R2 = al_car(Sk2),
            case (not ((is_list(R2) andalso R2 =/= []) andalso
                (not al_pairp(al_car(R2))) andalso
                (al_car(R2) =:= 134))) of
                true -> nil;
                false ->
                    Sk3 = xa_obj_wasm_pp_skip_dbg(al_cdr(R2), al_cdr(Sk2)),
                    R3 = al_car(Sk3),
                    case (not ((is_list(R3) andalso R3 =/= []) andalso
                        (not al_pairp(al_car(R3))) andalso
                        (al_car(R3) =:= 66) andalso
                        al_pairp(al_cdr(R3)))) of
                        true -> nil;
                        false ->
                            Sl = xa_be_wasm_peep_sleb(al_cdr(R3), 0, 1),
                            Cv = al_car(Sl),
                            Sk4 = xa_obj_wasm_pp_skip_dbg(al_cdr(Sl), al_cdr(Sk3)),
                            R4 = al_car(Sk4),
                            case ((Cv =:= 3) andalso
                                (is_list(R4) andalso R4 =/= []) andalso
                                (not al_pairp(al_car(R4))) andalso
                                (al_car(R4) =:= 135)) of
                                true -> [al_cdr(R4), nil, al_cdr(Sk4)];
                                false -> case (is_number(Cv) andalso
                                    (Cv >= -2147483648) andalso
                                    (Cv =< 2147483640) andalso
                                    ((Cv band 7) =:= 0) andalso
                                    (is_list(R4) andalso R4 =/= []) andalso
                                    (not al_pairp(al_car(R4))) andalso
                                    ((al_car(R4) =:= 124) orelse (al_car(R4) =:= 125))) of
                                    true -> Aop = al_car(R4),
                                    Sk5 = xa_obj_wasm_pp_skip_dbg(al_cdr(R4), al_cdr(Sk4)),
                                    R5 = al_car(Sk5),
                                    case (not ((is_list(R5) andalso R5 =/= []) andalso
                                        (not al_pairp(al_car(R5))) andalso
                                        (al_car(R5) =:= 66) andalso
                                        al_pairp(al_cdr(R5)) andalso
                                        (not al_pairp(al_car(al_cdr(R5)))) andalso
                                        (al_car(al_cdr(R5)) =:= 3))) of
                                        true -> nil;
                                        false ->
                                            Sk6 = xa_obj_wasm_pp_skip_dbg(al_cdr(al_cdr(R5)), al_cdr(Sk5)),
                                            R6 = al_car(Sk6),
                                            case ((is_list(R6) andalso R6 =/= []) andalso
                                                (not al_pairp(al_car(R6))) andalso
                                                (al_car(R6) =:= 135)) of
                                                true ->
                                                    K = (Cv bsr 3),
                                                    A1 = case (K =:= 0) of
                                                        true -> al_cdr(Sk6);
                                                        false -> al_cons(Aop, xa_obj_wasm_i64_const(K, al_cdr(Sk6)))
                                                    end,
                                                    [al_cdr(R6), nil, A1];
                                                false -> nil
                                            end
                                    end;
                                    false -> nil
                                end
                            end
                    end
            end
    end.

%% Classify function name `nm` + approximate token count `ntok` into a 1-char LZ77 cluster prefix:
%% "0" = runtime `rt_*`, "1" = small getters/stubs (`<= 45` tokens), "2" = `make-*` constructors, "3" = other.
% local
xa_be_wasm_kind_pfx(Nm, Ntok) ->
    N = al_len(Nm),
    case ((N >= 3) andalso (al_sub(Nm, 0, 3) =:= "rt_")) of
        true -> "0";
        false -> case (Ntok =< 45) of
            true -> "1";
            false -> case al_truthy(begin
                Sl = string_find(Nm, "/make-", 0),
                ((Sl >= 0) orelse ((N >= 5) andalso (al_sub(Nm, 0, 5) =:= "make-")))
            end) of
                true -> "2";
                false -> "3"
            end
        end
    end.

%% Build map `old-idx -> func-name` from `nms` starting at `i`.
xa_be_wasm_nm_map(Nms, I, M) ->
    case (Nms =:= nil orelse Nms =:= []) of
        true -> M;
        false -> xa_be_wasm_nm_map(al_cdr(Nms), al_wrap((I + 1)), al_put(M, I, al_car(Nms)))
    end.

%% Lexicographic byte comparison `a < b` (tail-recursive, Stage-0 safe).
% local
xa_be_wasm_str_lt(A, B, I, Na, Nb) ->
    case (I >= Na) of
        true -> (Na < Nb);
        false -> case (I >= Nb) of
            true -> nil;
            false -> Ca = al_at(A, I),
            Cb = al_at(B, I),
            case (Ca =:= Cb) of
                true -> xa_be_wasm_str_lt(A, B, al_wrap((I + 1)), Na, Nb);
                false -> (Ca < Cb)
            end
        end
    end.

%% Compare two `(name . (old-idx . fn-rec))` entries by `(name, old-idx)` ascending.
% local
xa_be_wasm_nm_lt(A, B) ->
    Sa = al_car(A),
    Sb = al_car(B),
    case (Sa =:= Sb) of
        true -> (al_car(al_cdr(A)) < al_car(al_cdr(B)));
        false -> xa_be_wasm_str_lt(Sa, Sb, 0, al_len(Sa), al_len(Sb))
    end.

%% Merge two name-sorted entry lists.
% local
xa_be_wasm_nm_merge(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_obj_wasm_bs(B, Acc);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_obj_wasm_bs(A, Acc);
            false -> case al_truthy(xa_be_wasm_nm_lt(al_car(A), al_car(B))) of
                true -> xa_be_wasm_nm_merge(al_cdr(A), B, al_cons(al_car(A), Acc));
                false -> xa_be_wasm_nm_merge(A, al_cdr(B), al_cons(al_car(B), Acc))
            end
        end
    end.

%% Merge adjacent sorted run pairs in one tail-recursive pass.
% local
xa_be_wasm_nm_pass(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> Acc;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_cons(al_car(Runs), Acc);
            false -> xa_be_wasm_nm_pass(
                al_cdr(al_cdr(Runs)),
                al_cons(lists:reverse(xa_be_wasm_nm_merge(al_car(Runs), al_car(al_cdr(Runs)), nil)), Acc)
            )
        end
    end.

%% Repeatedly merge name-sorted runs until one sorted list remains (tail-recursive, Stage-0 safe).
% local
xa_be_wasm_nm_fold(Runs) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_car(Runs);
            false -> xa_be_wasm_nm_fold(xa_be_wasm_nm_pass(Runs, nil))
        end
    end.

%% Count non-`dbg` tokens in a reversed body so `-g` DWARF markers never alter LZ77 function clustering.
% local
xa_be_wasm_nodbg_len(Xs, N) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> N;
        false -> case (al_pairp(al_car(Xs)) andalso (al_car(al_car(Xs)) =:= dbg)) of
            true -> xa_be_wasm_nodbg_len(al_cdr(Xs), N);
            false -> xa_be_wasm_nodbg_len(al_cdr(Xs), al_wrap((N + 1)))
        end
    end.

%% Re-key cold hot-entries with `((cat kind-pfx nm) . (old-idx . fn-rec))` for LZ77-friendly clustering.
% local
xa_be_wasm_rekey_nm(Es, NmM, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(Es),
            Idx = al_car(al_cdr(E)),
            RevBody = al_nth(2, al_cdr(al_cdr(E))),
            Nm = begin
                V = maps:get(Idx, NmM, nil),
                case (V =:= nil orelse V =:= []) of
                    true -> "";
                    false -> V
                end
            end,
            K = (xa_be_wasm_kind_pfx(Nm, xa_be_wasm_nodbg_len(RevBody, 0)) ++ Nm),
            xa_be_wasm_rekey_nm(al_cdr(Es), NmM, al_cons(al_cons(K, al_cdr(E)), Acc))
    end.

%% Partition hot-entries `es` into `(cons named unnamed)` using `nm-m`, keeping unnamed thunks for the contiguous tail.
% local
xa_be_wasm_split_named(Es, NmM, Named, Unnamed) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> al_cons(lists:reverse(Named), lists:reverse(Unnamed));
        false ->
            E = al_car(Es),
            Idx = al_car(al_cdr(E)),
            case al_null(xa_be_wasm_debug_name(maps:get(Idx, NmM, nil))) of
                true -> xa_be_wasm_split_named(al_cdr(Es), NmM, Named, al_cons(al_cons("", al_cdr(E)), Unnamed));
                false -> xa_be_wasm_split_named(al_cdr(Es), NmM, al_cons(E, Named), Unnamed)
            end
    end.

%% Order surviving functions for `--wasm-compact`: top `128 - nimp` hottest named callees in 1-byte ULEB128 indices,
%% remaining named functions clustered by `(kind, name)` for Gzip LZ77 matches, and unnamed thunks at the tail.
% local
xa_be_wasm_compact_order(Fs, Nimp, Seen, AllNms) ->
    Cnts = xa_obj_wasm_pp_call_counts(Fs, Nimp, Seen, #{}),
    Sorted = xa_obj_wasm_pp_sort_hot(xa_obj_wasm_pp_hot_ents(Fs, Nimp, Seen, Cnts, nil)),
    NmM = xa_be_wasm_nm_map(AllNms, 0, #{}),
    Part = xa_be_wasm_split_named(Sorted, NmM, nil, nil),
    Sp = xa_obj_wasm_pp_split(al_car(Part), al_wrap((128 - Nimp)), nil),
    Hot = al_car(Sp),
    Cold = xa_be_wasm_nm_fold(xa_obj_elf_singletons(xa_be_wasm_rekey_nm(al_cdr(Sp), NmM, nil), nil)),
    Thunks = xa_be_wasm_nm_fold(xa_obj_elf_singletons(al_cdr(Part), nil)),
    xa_append_fast(Hot, xa_append_fast(Cold, Thunks)).

%% Compact Wasm32 shaker: places the top `128 - nimp` hottest named callees in 1-byte ULEB128 indices `nimp..127`,
%% clusters remaining named functions by `(kind, name)` for Gzip LZ77 matches, and keeps unnamed thunks at the tail.
xa_be_wasm_shake_compact(Fs, Nimp, Roots, AllNms) ->
    Seen = xa_obj_wasm_pp_reach(Roots, xa_obj_wasm_pp_callmap(Fs, Nimp, #{}), #{}),
    ImpM = xa_obj_wasm_pp_imp_map(0, Nimp, #{}),
    case (al_wrap((Nimp + al_len(Seen))) =< 128) of
        true ->
            Remap = xa_obj_wasm_pp_renum(Fs, Nimp, Nimp, Seen, ImpM),
            al_cons(xa_obj_wasm_pp_keep(Fs, Nimp, Seen, Remap, nil), Remap);
        false ->
            Ordered = xa_be_wasm_compact_order(Fs, Nimp, Seen, AllNms),
            Remap_1 = xa_obj_wasm_pp_hot_renum(Ordered, Nimp, ImpM),
            al_cons(xa_obj_wasm_pp_hot_keep(Ordered, Remap_1, nil), Remap_1)
    end.

%% Like `xa-be-wasm-shake-compact`, returning `(list funcs remap exact-dbg-rows lmaps)` so `-g` preserves exact Code bytes.
xa_be_wasm_shake_compact_dbg(Fs, Nimp, Roots, AllNms) ->
    Seen = xa_obj_wasm_pp_reach(Roots, xa_obj_wasm_pp_callmap(Fs, Nimp, #{}), #{}),
    ImpM = xa_obj_wasm_pp_imp_map(0, Nimp, #{}),
    case (al_wrap((Nimp + al_len(Seen))) =< 128) of
        true ->
            Remap = xa_obj_wasm_pp_renum(Fs, Nimp, Nimp, Seen, ImpM),
            Kr = xa_obj_wasm_pp_keep_dbg(Fs, Nimp, Seen, Remap, nil, nil, nil),
            [al_nth(0, Kr), Remap, al_nth(1, Kr), al_nth(2, Kr)];
        false ->
            Ordered = xa_be_wasm_compact_order(Fs, Nimp, Seen, AllNms),
            Remap_1 = xa_obj_wasm_pp_hot_renum(Ordered, Nimp, ImpM),
            Kr_1 = xa_obj_wasm_pp_hot_keep_dbg(Ordered, Remap_1, nil, nil, nil),
            [al_nth(0, Kr_1), Remap_1, al_nth(1, Kr_1), al_nth(2, Kr_1)]
    end.

%% True when operand `opnd` is a non-heap-pointer immediate (`imm-i` within 61-bit fixnum range, or `imm-nil`/`imm-true`/`imm-bool`).
%% Rejects wide BigInt `imm-i` constants (which lower to heap BigInt objects via `xbig_*` and MUST stay GC-rooted).
% local
xa_be_wasm_imm_const_opnd_p(Opnd) ->
    Tg = xa_air_v_op_tag(Opnd),
    case ((Tg =:= 'imm-nil') orelse (Tg =:= 'imm-true') orelse (Tg =:= 'imm-bool')) of
        true -> true;
        false -> case (Tg =:= 'imm-i') of
            true -> V = xa_air_v_op_arg1(Opnd),
            (is_number(V) andalso
                (not is_float(V)) andalso
                (V >= -1152921504606846976) andalso
                (V =< 1152921504606846975));
            false -> nil
        end
    end.

%% True when any block in `blks[i..nb-1]` carries the `"handler"` attribute (in-function catch handler).
% local
% -spec xa_be_wasm_imm_has_hnd_p(any(), integer(), integer()) -> any().
xa_be_wasm_imm_has_hnd_p(Blks, I, Nb) ->
    case (I >= Nb) of
        true -> nil;
        false -> case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(Blks, I)), "handler")) of
            true -> true;
            false -> xa_be_wasm_imm_has_hnd_p(Blks, al_wrap((I + 1)), Nb)
        end
    end.

%% Scan instructions of one block to collect proven non-heap-pointer (`fix` / `nil` / `t`) `val` names.
%% In block 0 before any GC safepoint (and only when `has-hnd` is false, so failed `chk_i64` cannot jump to an
%% in-function catch handler), `call.rt rt_wasm_chk_i64(v)` proves `v` is a tagged fixnum for its lifetime.
% local
xa_be_wasm_imm_insts(Insts, I, N, ImmM, ImmFns, Blk0P, HasHnd, SafeSeen, EmptyNg) ->
    case (I >= N) of
        true -> ImmM;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Dst = xa_air_sroa_dst1(Ins),
            M1 = case (al_truthy(Dst) andalso
                (Op =:= "h.const") andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_truthy(xa_be_wasm_imm_const_opnd_p(al_car(Args)))) of
                true -> al_put(ImmM, Dst, true);
                false -> case (al_truthy(Dst) andalso (Op =:= "l.tag.fix")) of
                    true -> al_put(ImmM, Dst, true);
                    false -> case ((Op =:= "call.rt") andalso (is_list(Args) andalso Args =/= [])) of
                        true -> Cn = xa_air_v_callee_name(Args),
                        case (al_truthy(Dst) andalso (not al_truthy(HasHnd)) andalso (Cn =:= "rt_wasm_sget_i64")) of
                            true -> al_put(ImmM, Dst, true);
                            false -> case (al_truthy(Blk0P) andalso
                                (not al_truthy(HasHnd)) andalso
                                (not al_truthy(SafeSeen)) andalso
                                (Cn =:= "rt_wasm_chk_i64") andalso
                                (xa_list_len(Args) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(1, Args)) =:= var)) of
                                true -> al_put(ImmM, xa_air_v_op_arg1(al_nth(1, Args)), true);
                                false -> ImmM
                            end
                        end;
                        false -> case (al_truthy(Dst) andalso
                            ((Op =:= "call") orelse (Op =:= "call.u")) andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            (not al_null(maps:get(xa_air_v_callee_name(Args), ImmFns, nil)))) of
                            true -> al_put(ImmM, Dst, true);
                            false -> ImmM
                        end
                    end
                end
            end,
            Ss1 = case SafeSeen of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(Blk0P) of true -> xa_be_wasm_safepoint_p(Ins, EmptyNg); false -> nil end
            end,
            xa_be_wasm_imm_insts(Insts, al_wrap((I + 1)), N, M1, ImmFns, Blk0P, HasHnd, Ss1, EmptyNg)
    end.

%% Scan all blocks of `fn` to collect proven non-heap-pointer `val` names.
% local
xa_be_wasm_imm_blks(Blks, Bi, Nb, ImmM, ImmFns, HasHnd, EmptyNg) ->
    case (Bi >= Nb) of
        true -> ImmM;
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Insts = xa_air_blk_insts(B),
            M1 = xa_be_wasm_imm_insts(
                Insts,
                0,
                xa_air_v_ninsts(Insts),
                ImmM,
                ImmFns,
                (Bi =:= 0),
                HasHnd,
                nil,
                EmptyNg
            ),
            xa_be_wasm_imm_blks(Blks, al_wrap((Bi + 1)), Nb, M1, ImmFns, HasHnd, EmptyNg)
    end.

%% True when every return terminator across `blks` yields a proven non-heap-pointer immediate (rejecting unknown forms).
% local
xa_be_wasm_imm_rets_ok_p(Blks, Bi, Nb, ImmM, ImmFns) ->
    case (Bi >= Nb) of
        true -> true;
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Tm = xa_air_blk_term(B),
            Op = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Ta = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            Ok = case (Op =:= "ret") of
                true -> case (xa_list_len(Ta) =:= 1) of
                    true ->
                        case xa_be_wasm_imm_const_opnd_p(al_car(Ta)) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                ((xa_air_v_op_tag(al_car(Ta)) =:= var) andalso
                                    (not al_null(maps:get(xa_air_v_op_arg1(al_car(Ta)), ImmM, nil))))
                        end;
                    false -> nil
                end;
                false -> case (Op =:= "tailcall.rt") of
                    true -> ((is_list(Ta) andalso Ta =/= []) andalso (xa_air_v_callee_name(Ta) =:= "rt_wasm_sget_i64"));
                    false -> case ((Op =:= "tailcall") orelse (Op =:= "tailcall.u")) of
                        true -> ((is_list(Ta) andalso Ta =/= []) andalso
                            (not al_null(maps:get(xa_air_v_callee_name(Ta), ImmFns, nil))));
                        false -> case ((Op =:= "jump") orelse
                            (Op =:= "br") orelse
                            (Op =:= "switch") orelse
                            (Op =:= "trap") orelse
                            (Op =:= "unreachable") orelse
                            (Op =:= "h.case")) of
                            true -> true;
                            false -> nil
                        end
                    end
                end
            end,
            case al_truthy(Ok) of
                true -> xa_be_wasm_imm_rets_ok_p(Blks, al_wrap((Bi + 1)), Nb, ImmM, ImmFns);
                false -> nil
            end
    end.

%% Collect names of 1-val-return functions in `fns` whose return value is proven immediate (`fix`/`nil`/`t`).
xa_be_wasm_imm_ret_round(Fns, ImmFns, Acc, EmptyNg) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            Rets = xa_air_fn_rets(Fn),
            Blks = xa_air_fn_blocks(Fn),
            Nb = xa_air_v_nblks(Blks),
            Ok = case (xa_list_len(Rets) =:= 1) of
                true ->
                    case (al_car(Rets) =:= "val") of
                        true ->
                            case (Nb > 0) of
                                true ->
                                    begin
                                        Hh = xa_be_wasm_imm_has_hnd_p(Blks, 0, Nb),
                                        Im = xa_be_wasm_imm_blks(Blks, 0, Nb, #{}, ImmFns, Hh, EmptyNg),
                                        xa_be_wasm_imm_rets_ok_p(Blks, 0, Nb, Im, ImmFns)
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_be_wasm_imm_ret_round(
                al_cdr(Fns),
                ImmFns,
                case al_truthy(Ok) of
                    true -> al_put(Acc, xa_air_fn_name(Fn), true);
                    false -> Acc
                end,
                EmptyNg
            )
    end.

%% Stamp `"nogc-imm"` fact onto proven immediate `val` entries in `vt` while preserving all 6 SSA metadata fields.
% local
xa_be_wasm_stamp_vt(Ks, Vt) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Vt;
        false ->
            K = al_car(Ks),
            E = maps:get(K, Vt, nil),
            Vt1 = case ((is_list(E) andalso E =/= []) andalso
                (xa_be_wasm_tyname(al_nth(1, E)) =:= "val") andalso
                (not al_truthy(xa_air_v_has_fact_p(al_nth(2, E), "fix"))) andalso
                (not al_truthy(xa_air_v_has_fact_p(al_nth(2, E), "nogc-imm")))) of
                true -> al_put(Vt, K, [al_nth(0, E) | [al_nth(1, E) | al_cons(al_cons("nogc-imm", al_nth(2, E)), al_cdr(al_cdr(al_cdr(E))))]]);
                false -> Vt
            end,
            xa_be_wasm_stamp_vt(al_cdr(Ks), Vt1)
    end.

%% Stamp "nogc-imm" across all functions in `fns` using `imm-fns`.
xa_be_wasm_stamp_imm_fns(Fns, ImmFns, EmptyNg, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            Blks = xa_air_fn_blocks(Fn),
            Nb = xa_air_v_nblks(Blks),
            Im = case (Nb > 0) of
                true -> xa_be_wasm_imm_blks(Blks, 0, Nb, #{}, ImmFns, xa_be_wasm_imm_has_hnd_p(Blks, 0, Nb), EmptyNg);
                false -> #{}
            end,
            Fn1 = case (al_len(Im) =:= 0) of
                true -> Fn;
                false ->
                    Vt0 = xa_air_fn_valtbl(Fn),
                    Vt1 = xa_be_wasm_stamp_vt(maps:keys(Im), Vt0),
                    xa_air_mk_fn(
                        xa_air_fn_name(Fn),
                        xa_air_fn_params(Fn),
                        xa_air_fn_rets(Fn),
                        xa_air_fn_effects(Fn),
                        xa_air_fn_caps(Fn),
                        Blks,
                        Vt1,
                        xa_air_fn_valord(Fn),
                        xa_air_fn_blkidx(Fn),
                        xa_air_fn_attrs(Fn)
                    )
            end,
            xa_be_wasm_stamp_imm_fns(al_cdr(Fns), ImmFns, EmptyNg, al_cons(Fn1, Acc))
    end.

%% Recompute cached `$g_tsb` from restored `$fp` (0 when `$fp == 0`, else `(fp - 8) - 8 * load_i32(fp - 8)`),
%% using i32 scratch local `tmp` so unwind/host-return/reset paths never leave `$g_tsb` pointing at an unwound frame.
xa_be_wasm_sync_tsb_from_fp(Tmp, Acc) ->
    xa_be_wasm_asm(
        Acc,
        gget(xa_be_wasm_g_fp()),
        op(167),
        ltee(Tmp),
        nil,
        lget(Tmp),
        i32(8),
        op(107),
        ltee(Tmp),
        lget(Tmp),
        mem(40, 2, 0),
        i32(3),
        op(116),
        op(107),
        gset(xa_be_wasm_g_tsb()),
        else_(),
        i32(0),
        gset(xa_be_wasm_g_tsb()),
        end_()
    ).

%% Write `$g_tsb` from local `loc` strictly in `--wasm-compact` mode (zero readers exist in default mode).
xa_be_wasm_set_tsb_opt(Loc, Mc, Acc) ->
    case al_truthy(xa_be_wasm_o(Mc, "compact")) of
        true -> xa_be_wasm_asm(Acc, lget(Loc), gset(xa_be_wasm_g_tsb()));
        false -> Acc
    end.

%% Zero `n` 8-byte GC shadow slots at `tsb`: direct `i64.store 0` for `n <= 4` avoids V8/JSC dynamic `memory.fill` stubs.
xa_be_wasm_pro_zero_slots(Tsb, N, Nb, Acc) ->
    xa_be_wasm_asm(
        Acc,
        lget(N),
        nil,
        lget(N),
        i32(4),
        op(77),
        nil,
        lget(Tsb),
        i64(0),
        mem(55, 3, 0),
        lget(N),
        i32(2),
        op(79),
        nil,
        lget(Tsb),
        i64(0),
        mem(55, 3, 8),
        lget(N),
        i32(3),
        op(79),
        nil,
        lget(Tsb),
        i64(0),
        mem(55, 3, 16),
        lget(N),
        i32(4),
        op(70),
        nil,
        lget(Tsb),
        i64(0),
        mem(55, 3, 24),
        end_(),
        end_(),
        end_(),
        else_(),
        lget(Tsb),
        i32(0),
        lget(Nb),
        mfill(),
        end_(),
        end_()
    ).

%% Sync `$g_tsb` from restored `$fp` strictly in `--wasm-compact` mode.
xa_be_wasm_sync_tsb_opt(Tmp, Mc, Acc) ->
    case al_truthy(xa_be_wasm_o(Mc, "compact")) of
        true -> xa_be_wasm_sync_tsb_from_fp(Tmp, Acc);
        false -> Acc
    end.

%% Estimate post-treeing local count before coloring for `no-nat-pure` / `cold-wrap` eligibility.
xa_be_wasm_est_nlocals(Ntot, Kc, Srm, Trees) ->
    D = al_wrap((Ntot - al_wrap((al_len(Kc) + al_wrap((al_len(Srm) + al_len(Trees))))))),
    case (D < 0) of
        true -> 0;
        false -> D
    end.

%% Seed `mchk` with proven linear-memory span `[0, align8(N))` right after a constant-size `l.alloc`.
xa_be_wasm_mchk_alloc_seed(Ins) ->
    case (not (al_str(xa_air_inst_op(Ins)) =:= "l.alloc")) of
        true -> #{};
        false ->
            Args = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            case ((is_list(Args) andalso Args =/= []) andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_truthy(xa_be_wasm_alloc_imm_p(al_nth(0, Args)))) of
                true ->
                    Sz = xa_be_wasm_align(xa_air_v_op_arg1(al_nth(0, Args)), 8),
                    case (Sz >= 8) of
                        true -> al_put(#{}, al_str(xa_air_v_dst_name(al_car(Ds))), al_put(#{}, 0, Sz));
                        false -> #{}
                    end;
                false -> #{}
            end
    end.

%% Map both `flbl` and `clbl` entries of `fn-lbl-map` to their AIR function names in `m`.
% local
xa_be_wasm_mvn_flm_map(Ks, Flm, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            Nm = al_car(Ks),
            H = maps:get(Nm, Flm, nil),
            M1 = case ((is_list(H) andalso H =/= []) andalso is_list(al_nth(0, H))) of
                true -> al_put(M, al_nth(0, H), Nm);
                false -> M
            end,
            M2 = case ((is_list(H) andalso H =/= []) andalso al_pairp(al_cdr(H)) andalso is_list(al_nth(1, H))) of
                true -> al_put(M1, al_nth(1, H), Nm);
                false -> M1
            end,
            xa_be_wasm_mvn_flm_map(al_cdr(Ks), Flm, al_put(M2, Nm, Nm))
    end.

%% Map runtime label map `rt-name -> flbl` into `lbl->fn` map `m`.
% local
xa_be_wasm_mvn_rlm_map(Ks, Rlm, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            Nm = al_car(Ks),
            L = maps:get(Nm, Rlm, nil),
            xa_be_wasm_mvn_rlm_map(
                al_cdr(Ks),
                Rlm,
                case is_list(L) of
                    true -> al_put(al_put(M, L, Nm), Nm, Nm);
                    false -> al_put(M, Nm, Nm)
                end
            )
    end.

%% Record identity entries `name -> name` for all AIR functions in `fns`.
% local
xa_be_wasm_mvn_fn_ids(Fns, M) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> M;
        false ->
            xa_be_wasm_mvn_fn_ids(
                al_cdr(Fns),
                al_put(M, xa_air_fn_name(al_car(Fns)), xa_air_fn_name(al_car(Fns)))
            )
    end.

%% Seed any operand whose symbol/label resolves to a function in `l2n` (recursing into `blk-ref`/`sw-arm`).
% local
xa_be_wasm_mvn_seed_ops(Ops, L2n, Seeds) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Seeds;
        false ->
            O = al_car(Ops),
            Tg = xa_air_v_op_tag(O),
            case ((Tg =:= 'imm-sym') orelse
                (Tg =:= 'imm-str') orelse
                (Tg =:= sym) orelse
                (Tg =:= lbl) orelse
                (Tg =:= 'imm-s')) of
                true -> A1 = xa_air_v_op_arg1(O),
                Hit = case ((not (A1 =:= nil orelse A1 =:= [])) andalso (is_list(A1) orelse is_atom(A1))) of
                    true -> maps:get(al_str(A1), L2n, nil);
                    false -> nil
                end,
                xa_be_wasm_mvn_seed_ops(
                    al_cdr(Ops),
                    L2n,
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> Seeds;
                        false -> al_put(Seeds, Hit, true)
                    end
                );
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_be_wasm_mvn_seed_ops(xa_append_fast(xa_air_v_op_arg2(O), al_cdr(Ops)), L2n, Seeds);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_be_wasm_mvn_seed_ops(al_cons(xa_air_v_op_arg2(O), al_cdr(Ops)), L2n, Seeds);
                        false -> xa_be_wasm_mvn_seed_ops(al_cdr(Ops), L2n, Seeds)
                    end
                end
            end
    end.

%% Scan instructions of one block seeding closure-addressed functions into `seeds`.
% local
xa_be_wasm_mvn_scan_insts(Insts, I, N, L2n, Seeds) ->
    case (I >= N) of
        true -> Seeds;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            S1 = case (Op =:= "h.clo.new") of
                true -> Cn = xa_air_v_callee_name(Args),
                Hit = case is_list(Cn) of
                    true -> maps:get(Cn, L2n, nil);
                    false -> nil
                end,
                S0 = xa_be_wasm_mvn_seed_ops(al_cdr(Args), L2n, Seeds),
                case (Hit =:= nil orelse Hit =:= []) of
                    true ->
                        case is_list(Cn) of
                            true -> al_put(S0, Cn, true);
                            false -> S0
                        end;
                    false -> al_put(S0, Hit, true)
                end;
                false -> case ((Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "call.rt")) of
                    true -> Ds = xa_air_inst_dsts(Ins),
                    S0_1 = xa_be_wasm_mvn_seed_ops(al_cdr(Args), L2n, Seeds),
                    case ((is_list(Ds) andalso Ds =/= []) andalso al_pairp(al_cdr(Ds))) of
                        true ->
                            Cn_1 = xa_air_v_callee_name(Args),
                            Hit_1 = case is_list(Cn_1) of
                                true -> maps:get(Cn_1, L2n, nil);
                                false -> nil
                            end,
                            case (Hit_1 =:= nil orelse Hit_1 =:= []) of
                                true ->
                                    case is_list(Cn_1) of
                                        true -> al_put(S0_1, Cn_1, true);
                                        false -> S0_1
                                    end;
                                false -> al_put(S0_1, Hit_1, true)
                            end;
                        false -> S0_1
                    end;
                    false -> xa_be_wasm_mvn_seed_ops(Args, L2n, Seeds)
                end
            end,
            xa_be_wasm_mvn_scan_insts(Insts, al_wrap((I + 1)), N, L2n, S1)
    end.

%% Scan all blocks of function `nm` collecting `$mvn` seeds and forward tail-call adjacency `tadj`.
% local
xa_be_wasm_mvn_scan_blks(Nm, Blks, I, N, L2n, Seeds, Tadj) ->
    case (I >= N) of
        true -> al_cons(Seeds, Tadj);
        false ->
            B = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(B),
            S1 = xa_be_wasm_mvn_scan_insts(Insts, 0, xa_air_v_ninsts(Insts), L2n, Seeds),
            Tm = xa_air_blk_term(B),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            case ((Top =:= "tailcall") orelse (Top =:= "tailcall.u") orelse (Top =:= "tailcall.rt")) of
                true ->
                    Targs = xa_air_term_args(Tm),
                    Cal0 = xa_air_v_callee_name(Targs),
                    Cal = case is_list(Cal0) of
                        true ->
                            H = maps:get(Cal0, L2n, nil),
                            case (H =:= nil orelse H =:= []) of
                                true -> Cal0;
                                false -> H
                            end;
                        false -> nil
                    end,
                    S2 = xa_be_wasm_mvn_seed_ops(al_cdr(Targs), L2n, S1),
                    Ta2 = case is_list(Cal) of
                        true -> al_put(Tadj, Nm, al_cons(Cal, maps:get(Nm, Tadj, nil)));
                        false -> Tadj
                    end,
                    xa_be_wasm_mvn_scan_blks(Nm, Blks, al_wrap((I + 1)), N, L2n, S2, Ta2);
                false ->
                    S2_1 = case (Tm =:= nil orelse Tm =:= []) of
                        true -> S1;
                        false -> xa_be_wasm_mvn_seed_ops(xa_air_term_args(Tm), L2n, S1)
                    end,
                    xa_be_wasm_mvn_scan_blks(Nm, Blks, al_wrap((I + 1)), N, L2n, S2_1, Tadj)
            end
    end.

%% Scan all functions in `fns` for `var-results`/multi-result, closure address-taken seeds, and forward tail-call edges.
% local
xa_be_wasm_mvn_scan_fns(Fns, L2n, Seeds, Tadj) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(Seeds, Tadj);
        false ->
            F = al_car(Fns),
            Nm = xa_air_fn_name(F),
            S0 = case (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(F), "var-results")) orelse
                al_pairp(al_cdr(xa_air_fn_rets(F)))) of
                true -> al_put(Seeds, Nm, true);
                false -> Seeds
            end,
            Blks = xa_air_fn_blocks(F),
            R = xa_be_wasm_mvn_scan_blks(Nm, Blks, 0, xa_air_v_nblks(Blks), L2n, S0, Tadj),
            xa_be_wasm_mvn_scan_fns(al_cdr(Fns), L2n, al_car(R), al_cdr(R))
    end.

%% Seed functions whose labels appear in a list of label strings `lbls` or `(47 lbl)` data IR directives.
% local
xa_be_wasm_mvn_seed_lbls(Lbls, L2n, Seeds) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> Seeds;
        false ->
            Hit = maps:get(al_str(al_car(Lbls)), L2n, nil),
            xa_be_wasm_mvn_seed_lbls(
                al_cdr(Lbls),
                L2n,
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> Seeds;
                    false -> al_put(Seeds, Hit, true)
                end
            )
    end.

%% Seed functions referenced by `(47 lbl)` quad-label directives in normalized data IR `ins`.
% local
xa_be_wasm_mvn_seed_data(Ins, L2n, Seeds) ->
    case (Ins =:= nil orelse Ins =:= []) of
        true -> Seeds;
        false ->
            X = al_car(Ins),
            Hit = case ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= 47) andalso is_list(al_nth(1, X))) of
                true -> maps:get(al_nth(1, X), L2n, nil);
                false -> nil
            end,
            xa_be_wasm_mvn_seed_data(
                al_cdr(Ins),
                L2n,
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> Seeds;
                    false -> al_put(Seeds, Hit, true)
                end
            )
    end.

%% Compute closed-world set of AIR functions whose `$mvn` global can ever be read (`var-results`, thunks, tail-callees).
xa_be_wasm_mvn_obs_set(Fns, BcloFlbls, Cmod, Flm, Rlm) ->
    L0 = xa_be_wasm_mvn_fn_ids(Fns, #{}),
    L1 = case is_map(Flm) of
        true -> xa_be_wasm_mvn_flm_map(maps:keys(Flm), Flm, L0);
        false -> L0
    end,
    L2n = case is_map(Rlm) of
        true -> xa_be_wasm_mvn_rlm_map(maps:keys(Rlm), Rlm, L1);
        false -> L1
    end,
    Sc = xa_be_wasm_mvn_scan_fns(Fns, L2n, #{}, #{}),
    S1 = xa_be_wasm_mvn_seed_lbls(BcloFlbls, L2n, al_car(Sc)),
    S2 = case (Cmod =:= nil orelse Cmod =:= []) of
        true -> S1;
        false -> xa_be_wasm_mvn_seed_data(xa_norm_insts(xa_cmod_xcmdata(Cmod)), L2n, S1)
    end,
    xa_obj_wasm_pp_reach(maps:keys(S2), al_cdr(Sc), #{}).

%% Build optional post-coloring `nat` patch descriptor for `xa-be-wasm-finish-one`, or nil when inapplicable.
xa_be_wasm_nat_patch_spec(Fx, Mc) ->
    Nat = maps:get("nat", Fx, nil),
    Ng = maps:get("noguard", Fx, nil),
    case ((not al_truthy(maps:get("framed", Fx, nil))) orelse
        (Nat =:= nil orelse Nat =:= []) orelse
        (Nat =< 0) orelse
        al_truthy(maps:get("ssp384", Fx, nil)) orelse
        al_truthy(xa_be_wasm_o(Mc, "no-tail-call")) orelse
        (not al_truthy(xa_be_wasm_outlined_frame_p(Fx, Mc)))) of
        true -> nil;
        false -> case al_truthy(maps:get("ssp-only", Fx, nil)) of
            true -> Pf = al_nth(0, xa_be_wasm_fn_info(
    case al_truthy(Ng) of
        true -> "__wasm_pro_nat_ng";
        false -> "__wasm_pro_nat"
    end,
    Mc
)),
            Ef = case al_truthy(xa_be_wasm_o(Mc, "compact")) of
                true ->
                    Ei = xa_be_wasm_fn_info("__wasm_epi_ssp", Mc),
                    case (Ei =:= nil orelse Ei =:= []) of
                        true -> nil;
                        false -> al_nth(0, Ei)
                    end;
                false -> nil
            end,
            [ssp, Nat, 0, 0, Pf, Ef, nil];
            false -> case al_truthy(xa_be_wasm_o(Mc, "compact")) of
                true -> Rb0 = maps:get("rb-alloca", Fx, nil),
                Pf_1 = al_nth(0, xa_be_wasm_fn_info(
    case al_truthy(Ng) of
        true -> "__wasm_pro_ng";
        false -> "__wasm_pro"
    end,
    Mc
)),
                Pvi = xa_be_wasm_fn_info(
                    case al_truthy(Ng) of
                        true -> "__wasm_pro_v_ng";
                        false -> "__wasm_pro_v"
                    end,
                    Mc
                ),
                [
                    pro,
                    Nat,
                    0,
                    Rb0,
                    Pf_1,
                    case (Pvi =:= nil orelse Pvi =:= []) of
                        true -> nil;
                        false -> al_nth(0, Pvi)
                    end,
                    (al_len(maps:get("alloca", Fx, nil)) > 0)
                ];
                false -> nil
            end
        end
    end.

%% Skip `(dbg src)` markers from forward stream `xs`, prepending them onto `acc`: `(rest . acc)`.
% local
xa_be_wasm_pn_dbg(Xs, Acc) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        al_pairp(al_car(Xs)) andalso
        (al_car(al_car(Xs)) =:= dbg)) of
        true -> xa_be_wasm_pn_dbg(al_cdr(Xs), al_cons(al_car(Xs), Acc));
        false -> al_cons(Xs, Acc)
    end.

%% Match `i32.const v` (op 65) at head of `xs`, returning `(rest . dbg-acc)` if value equals `want`, else nil.
% local
xa_be_wasm_pn_i32(Xs, Want, Acc) ->
    Sk = xa_be_wasm_pn_dbg(Xs, Acc),
    R = al_car(Sk),
    case ((is_list(R) andalso R =/= []) andalso (not al_pairp(al_car(R))) andalso (al_car(R) =:= 65)) of
        true ->
            Sl = xa_be_wasm_peep_sleb(al_cdr(R), 0, 1),
            case (al_car(Sl) =:= Want) of
                true -> al_cons(al_cdr(Sl), al_cdr(Sk));
                false -> nil
            end;
        false -> nil
    end.

%% Match `(call 16 fidx)` at head of `xs`, returning `(rest . dbg-acc)` or nil.
% local
xa_be_wasm_pn_call(Xs, Fidx, Acc) ->
    Sk = xa_be_wasm_pn_dbg(Xs, Acc),
    R = al_car(Sk),
    case ((is_list(R) andalso R =/= []) andalso
        al_pairp(al_car(R)) andalso
        (al_car(al_car(R)) =:= call) andalso
        (al_nth(1, al_car(R)) =:= 16) andalso
        (al_nth(2, al_car(R)) =:= Fidx)) of
        true -> al_cons(al_cdr(R), al_cdr(Sk));
        false -> nil
    end.

%% Patch `'ssp` prologue `i32.const old; call pro` and every `$ssp` epilogue (`old -> new`) in forward stream `xs`.
% local
xa_be_wasm_pn_ssp(Xs, Old, New, Pf, Ef, Pcnt, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> case (Pcnt =:= 1) of
            true -> Acc;
            false -> nil
        end;
        false -> case al_pairp(al_car(Xs)) of
            true -> xa_be_wasm_pn_ssp(al_cdr(Xs), Old, New, Pf, Ef, Pcnt, al_cons(al_car(Xs), Acc));
            false -> case (al_car(Xs) =:= 65) of
                true -> Sl = xa_be_wasm_peep_sleb(al_cdr(Xs), 0, 1),
                case (not (al_car(Sl) =:= Old)) of
                    true ->
                        Cp = xa_obj_wasm_pp_copy_imm(65, al_cdr(Xs), al_cons(65, Acc)),
                        xa_be_wasm_pn_ssp(al_car(Cp), Old, New, Pf, Ef, Pcnt, al_cdr(Cp));
                    false ->
                        Mp = xa_be_wasm_pn_call(al_cdr(Sl), Pf, nil),
                        Me = case (Ef =:= nil orelse Ef =:= []) of
                            true -> nil;
                            false -> xa_be_wasm_pn_call(al_cdr(Sl), Ef, nil)
                        end,
                        case (not (Mp =:= nil orelse Mp =:= [])) of
                            true -> xa_be_wasm_pn_ssp(
                                al_car(Mp),
                                Old,
                                New,
                                Pf,
                                Ef,
                                al_wrap((Pcnt + 1)),
                                al_cons([call, 16, Pf], xa_obj_wasm_bs(lists:reverse(al_cdr(Mp)), xa_obj_wasm_i32_const(New, Acc)))
                            );
                            false -> case (not (Me =:= nil orelse Me =:= [])) of
                                true -> xa_be_wasm_pn_ssp(
                                    al_car(Me),
                                    Old,
                                    New,
                                    Pf,
                                    Ef,
                                    Pcnt,
                                    al_cons([call, 16, Ef], xa_obj_wasm_bs(lists:reverse(al_cdr(Me)), xa_obj_wasm_i32_const(New, Acc)))
                                );
                                false -> Cp_1 = xa_obj_wasm_pp_copy_imm(65, al_cdr(Xs), al_cons(65, Acc)),
                                xa_be_wasm_pn_ssp(al_car(Cp_1), Old, New, Pf, Ef, Pcnt, al_cdr(Cp_1))
                            end
                        end
                end;
                false -> case ((Ef =:= nil orelse Ef =:= []) andalso
                    (al_car(Xs) =:= 35) andalso
                    al_pairp(al_cdr(Xs)) andalso
                    (not al_pairp(al_car(al_cdr(Xs)))) andalso
                    (al_car(al_cdr(Xs)) =:= xa_be_wasm_g_ssp())) of
                    true -> Gs = xa_be_wasm_g_ssp(),
                    Sk1 = xa_be_wasm_pn_dbg(al_cdr(al_cdr(Xs)), nil),
                    R1 = al_car(Sk1),
                    case ((is_list(R1) andalso R1 =/= []) andalso (not al_pairp(al_car(R1))) andalso (al_car(R1) =:= 66)) of
                        true ->
                            Sl_1 = xa_be_wasm_peep_sleb(al_cdr(R1), 0, 1),
                            Sk2 = case (al_car(Sl_1) =:= Old) of
                                true -> xa_be_wasm_pn_dbg(al_cdr(Sl_1), nil);
                                false -> nil
                            end,
                            R2 = case (Sk2 =:= nil orelse Sk2 =:= []) of
                                true -> nil;
                                false -> al_car(Sk2)
                            end,
                            Sk3 = case ((is_list(R2) andalso R2 =/= []) andalso
                                (not al_pairp(al_car(R2))) andalso
                                (al_car(R2) =:= 124)) of
                                true -> xa_be_wasm_pn_dbg(al_cdr(R2), nil);
                                false -> nil
                            end,
                            R3 = case (Sk3 =:= nil orelse Sk3 =:= []) of
                                true -> nil;
                                false -> al_car(Sk3)
                            end,
                            case ((is_list(R3) andalso R3 =/= []) andalso
                                (not al_pairp(al_car(R3))) andalso
                                (al_car(R3) =:= 36) andalso
                                al_pairp(al_cdr(R3)) andalso
                                (not al_pairp(al_car(al_cdr(R3)))) andalso
                                (al_car(al_cdr(R3)) =:= Gs)) of
                                true ->
                                    A1 = xa_obj_wasm_bs(lists:reverse(al_cdr(Sk1)), [Gs | al_cons(35, Acc)]),
                                    A2 = xa_obj_wasm_bs(lists:reverse(al_cdr(Sk2)), xa_obj_wasm_i64_const(New, A1)),
                                    A3 = xa_obj_wasm_bs(lists:reverse(al_cdr(Sk3)), al_cons(124, A2)),
                                    xa_be_wasm_pn_ssp(al_cdr(al_cdr(R3)), Old, New, Pf, Ef, Pcnt, [Gs | al_cons(36, A3)]);
                                false ->
                                    Cp_2 = xa_obj_wasm_pp_copy_imm(35, al_cdr(Xs), al_cons(35, Acc)),
                                    xa_be_wasm_pn_ssp(al_car(Cp_2), Old, New, Pf, Ef, Pcnt, al_cdr(Cp_2))
                            end;
                        false ->
                            Cp_3 = xa_obj_wasm_pp_copy_imm(35, al_cdr(Xs), al_cons(35, Acc)),
                            xa_be_wasm_pn_ssp(al_car(Cp_3), Old, New, Pf, Ef, Pcnt, al_cdr(Cp_3))
                    end;
                    false -> Cp_4 = xa_obj_wasm_pp_copy_imm(al_car(Xs), al_cdr(Xs), al_cons(al_car(Xs), Acc)),
                    xa_be_wasm_pn_ssp(al_car(Cp_4), Old, New, Pf, Ef, Pcnt, al_cdr(Cp_4))
                end
            end
        end
    end.

%% Patch `'pro` prologue `i32.const old-rb; i32.const n; call (pf|pfv)` (+ alloca sub if `has-al`).
% local
xa_be_wasm_pn_pro(Xs, OldRb, NewRb, Pf, Pfv, HasAl, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_pairp(al_car(Xs)) of
            true -> xa_be_wasm_pn_pro(al_cdr(Xs), OldRb, NewRb, Pf, Pfv, HasAl, al_cons(al_car(Xs), Acc));
            false -> case (al_car(Xs) =:= 65) of
                true -> M2 = xa_be_wasm_pn_i32(Xs, OldRb, nil),
                case (M2 =:= nil orelse M2 =:= []) of
                    true ->
                        Cp = xa_obj_wasm_pp_copy_imm(65, al_cdr(Xs), al_cons(65, Acc)),
                        xa_be_wasm_pn_pro(al_car(Cp), OldRb, NewRb, Pf, Pfv, HasAl, al_cdr(Cp));
                    false ->
                        Sk3 = xa_be_wasm_pn_dbg(al_car(M2), nil),
                        R3 = al_car(Sk3),
                        Sl3 = case ((is_list(R3) andalso R3 =/= []) andalso (not al_pairp(al_car(R3))) andalso (al_car(R3) =:= 65)) of
                            true -> xa_be_wasm_peep_sleb(al_cdr(R3), 0, 1);
                            false -> nil
                        end,
                        M4a = case (Sl3 =:= nil orelse Sl3 =:= []) of
                            true -> nil;
                            false -> xa_be_wasm_pn_call(al_cdr(Sl3), Pf, nil)
                        end,
                        M4b = case ((not (M4a =:= nil orelse M4a =:= [])) orelse
                            (Sl3 =:= nil orelse Sl3 =:= []) orelse
                            (Pfv =:= nil orelse Pfv =:= [])) of
                            true -> nil;
                            false -> xa_be_wasm_pn_call(al_cdr(Sl3), Pfv, nil)
                        end,
                        M4 = case (not (M4a =:= nil orelse M4a =:= [])) of
                            true -> M4a;
                            false -> M4b
                        end,
                        Cf = case (not (M4a =:= nil orelse M4a =:= [])) of
                            true -> Pf;
                            false -> Pfv
                        end,
                        case (M4 =:= nil orelse M4 =:= []) of
                            true ->
                                Cp_1 = xa_obj_wasm_pp_copy_imm(65, al_cdr(Xs), al_cons(65, Acc)),
                                xa_be_wasm_pn_pro(al_car(Cp_1), OldRb, NewRb, Pf, Pfv, HasAl, al_cdr(Cp_1));
                            false ->
                                A2 = xa_obj_wasm_i32_const(NewRb, xa_obj_wasm_bs(lists:reverse(al_cdr(M2)), Acc)),
                                A3 = xa_obj_wasm_i32_const(al_car(Sl3), xa_obj_wasm_bs(lists:reverse(al_cdr(Sk3)), A2)),
                                A4 = al_cons([call, 16, Cf], xa_obj_wasm_bs(lists:reverse(al_cdr(M4)), A3)),
                                case (not al_truthy(HasAl)) of
                                    true -> xa_rev_prepend(al_car(M4), A4);
                                    false ->
                                        Sk5 = xa_be_wasm_pn_dbg(al_car(M4), A4),
                                        R5 = al_car(Sk5),
                                        case ((is_list(R5) andalso R5 =/= []) andalso
                                            al_pairp(al_car(R5)) andalso
                                            (al_car(al_car(R5)) =:= loc) andalso
                                            (al_nth(1, al_car(R5)) =:= 34)) of
                                            true ->
                                                M6 = xa_be_wasm_pn_i32(al_cdr(R5), OldRb, al_cons(al_car(R5), al_cdr(Sk5))),
                                                case (M6 =:= nil orelse M6 =:= []) of
                                                    true -> nil;
                                                    false -> xa_rev_prepend(al_car(M6), xa_obj_wasm_i32_const(NewRb, al_cdr(M6)))
                                                end;
                                            false -> nil
                                        end
                                end
                        end
                end;
                false -> Cp_2 = xa_obj_wasm_pp_copy_imm(al_car(Xs), al_cdr(Xs), al_cons(al_car(Xs), Acc)),
                xa_be_wasm_pn_pro(al_car(Cp_2), OldRb, NewRb, Pf, Pfv, HasAl, al_cdr(Cp_2))
            end
        end
    end.

%% Refine `nat` frame reservation in post-coloring reversed body `crev` using exact emitted Wasm var count `3*np + nloc`.
xa_be_wasm_patch_nat(Crev, Np, Nloc, Spec) ->
    case (Spec =:= nil orelse Spec =:= []) of
        true -> Crev;
        false ->
            Kind = al_nth(0, Spec),
            OldNat = al_nth(1, Spec),
            ExactNat = xa_be_wasm_native_reserve(al_wrap((al_wrap((3 * Np)) + Nloc))),
            case (ExactNat =:= OldNat) of
                true -> Crev;
                false ->
                    Patched = case (Kind =:= ssp) of
                        true -> xa_be_wasm_pn_ssp(lists:reverse(Crev), OldNat, ExactNat, al_nth(4, Spec), al_nth(5, Spec), 0, nil);
                        false ->
                            xa_be_wasm_pn_pro(
                                lists:reverse(Crev),
                                al_wrap((al_nth(3, Spec) + OldNat)),
                                al_wrap((al_nth(3, Spec) + ExactNat)),
                                al_nth(4, Spec),
                                al_nth(5, Spec),
                                al_nth(6, Spec),
                                nil
                            )
                    end,
                    case (Patched =:= nil orelse Patched =:= []) of
                        true -> Crev;
                        false -> Patched
                    end
            end
    end.

%% Filter out trivial self-moves `(var p) -> p`, returning `(arg . param)` pairs in reverse order so newest args peel first.
% local
xa_be_wasm_topo_filter(Eargs, Params, Acc) ->
    case ((Eargs =:= nil orelse Eargs =:= []) orelse (Params =:= nil orelse Params =:= [])) of
        true -> Acc;
        false ->
            A = al_car(Eargs),
            P = al_car(Params),
            xa_be_wasm_topo_filter(
                al_cdr(Eargs),
                al_cdr(Params),
                case ((xa_air_v_op_tag(A) =:= var) andalso (xa_air_v_op_arg1(A) =:= P)) of
                    true -> Acc;
                    false -> al_cons(al_cons(A, P), Acc)
                end
            )
    end.

%% True when operand list `ops` (recursively expanding `tree` defs) references variable `target`.
% local
xa_be_wasm_topo_uses_var_p(Ops, Target, Fx) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false ->
            O = al_car(Ops),
            case (xa_air_v_op_tag(O) =:= var) of
                true ->
                    Nm = xa_air_v_op_arg1(O),
                    case (Nm =:= Target) of
                        true -> true;
                        false ->
                            Tr = xa_be_wasm_tree_of(Nm, Fx),
                            xa_be_wasm_topo_uses_var_p(
                                case (Tr =:= nil orelse Tr =:= []) of
                                    true -> al_cdr(Ops);
                                    false -> xa_append_fast(xa_air_inst_args(Tr), al_cdr(Ops))
                                end,
                                Target,
                                Fx
                            )
                    end;
                false -> xa_be_wasm_topo_uses_var_p(al_cdr(Ops), Target, Fx)
            end
    end.

%% Collect all arg operands from move pairs `ps` excluding pair `skip`.
% local
xa_be_wasm_topo_other_args(Ps, Skip, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> case (al_car(Ps) =:= Skip) of
            true -> xa_be_wasm_topo_other_args(al_cdr(Ps), Skip, Acc);
            false -> xa_be_wasm_topo_other_args(al_cdr(Ps), Skip, al_cons(al_car(al_car(Ps)), Acc))
        end
    end.

%% Find a move pair `(a . p)` in `ps` whose destination `p` is unread by all other pairs in `all`, returning `(pair . rest)` or nil.
% local
xa_be_wasm_topo_pick(Ps, All, Fx, Prev) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false ->
            Pr = al_car(Ps),
            case (not al_truthy(xa_be_wasm_topo_uses_var_p(xa_be_wasm_topo_other_args(All, Pr, nil), al_cdr(Pr), Fx))) of
                true -> al_cons(Pr, xa_rev_prepend(Prev, al_cdr(Ps)));
                false -> xa_be_wasm_topo_pick(al_cdr(Ps), All, Fx, al_cons(Pr, Prev))
            end
    end.

%% Split move pairs `ps` into `(args . params)` lists for parallel stack copy of remaining cycles.
% local
xa_be_wasm_topo_unzip(Ps, Aacc, Pacc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(lists:reverse(Aacc), lists:reverse(Pacc));
        false ->
            xa_be_wasm_topo_unzip(
                al_cdr(Ps),
                al_cons(al_car(al_car(Ps)), Aacc),
                al_cons(al_cdr(al_car(Ps)), Pacc)
            )
    end.

%% Peel conflict-free sequential moves one by one, then parallel stack-copy any remaining permutation cycles.
% local
xa_be_wasm_topo_loop(Ps, Fx, Mc, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(Acc, Mc);
        false ->
            Pk = xa_be_wasm_topo_pick(Ps, Ps, Fx, nil),
            case (not (Pk =:= nil orelse Pk =:= [])) of
                true ->
                    Pr = al_car(Pk),
                    Nm = al_cdr(Pr),
                    Sk = xa_be_wasm_slot_of(Nm, Fx),
                    Vt = case (Sk =:= nil orelse Sk =:= []) of
                        true -> xa_be_wasm_lvt(Nm, Fx);
                        false -> 126
                    end,
                    R = xa_be_wasm_op(al_car(Pr), Vt, nil, Fx, Mc, xa_be_wasm_slot_pre(Sk, Fx, Acc)),
                    xa_be_wasm_topo_loop(al_cdr(Pk), Fx, al_cdr(R), xa_be_wasm_set_pre(Nm, Sk, Vt, Fx, al_car(R)));
                false ->
                    Uz = xa_be_wasm_topo_unzip(Ps, nil, nil),
                    R_1 = xa_be_wasm_edge_push(al_car(Uz), al_cdr(Uz), Fx, Mc, Acc),
                    al_cons(xa_be_wasm_edge_pop(lists:reverse(al_cdr(Uz)), Fx, al_car(R_1)), al_cdr(R_1))
            end
    end.

%% Emit edge copy dropping trivial self-copies, peeling sequential moves, and stack-copying only genuine cycles.
xa_be_wasm_edge_copy_topo(Eargs, Params, Fx, Mc, Acc) ->
    xa_be_wasm_topo_loop(xa_be_wasm_topo_filter(Eargs, Params, nil), Fx, Mc, Acc).

%% True when every instruction in `insts` is already skipped at emission (`kconst` or `tree`), so `mid` has 0 side effects.
xa_be_wasm_inlif_all_skipped_p(Insts, I, N, Fx) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            Dn = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            case ((not (Dn =:= nil orelse Dn =:= [])) andalso
                ((not al_null(maps:get(Dn, maps:get("kconst", Fx, nil), nil))) orelse
                    (not al_null(xa_be_wasm_tree_of(Dn, Fx))))) of
                true -> xa_be_wasm_inlif_all_skipped_p(Insts, al_wrap((I + 1)), N, Fx);
                false -> nil
            end
    end.

%% Emit branchless Wasm `select` for a pure 1-parameter `inlif` diamond, or return nil to fall back to `if 64`.
xa_be_wasm_scfg_try_select(Bm, Join, Ej, C0, InvP, Fx, Mc, Acc) ->
    Tm = xa_air_blk_term(Bm),
    Jparams = maps:get(Join, maps:get("bparams", Fx, nil), nil),
    case (not ((not (Tm =:= nil orelse Tm =:= [])) andalso
        (al_str(xa_air_term_op(Tm)) =:= "jump") andalso
        (is_list(Jparams) andalso Jparams =/= []) andalso
        al_null(al_cdr(Jparams)))) of
        true -> nil;
        false ->
            Im = xa_air_blk_insts(Bm),
            EjArgs = xa_air_v_op_arg2(Ej),
            EmArgs = xa_air_v_op_arg2(al_car(xa_air_term_args(Tm))),
            P = al_car(Jparams),
            Sk = xa_be_wasm_slot_of(P, Fx),
            Vt = case (Sk =:= nil orelse Sk =:= []) of
                true -> xa_be_wasm_lvt(P, Fx);
                false -> 126
            end,
            case (not ((is_list(EjArgs) andalso EjArgs =/= []) andalso
                al_null(al_cdr(EjArgs)) andalso
                (is_list(EmArgs) andalso EmArgs =/= []) andalso
                al_null(al_cdr(EmArgs)) andalso
                (not (Vt =:= 123)) andalso
                al_truthy(xa_be_wasm_inlif_all_skipped_p(Im, 0, xa_air_v_ninsts(Im), Fx)))) of
                true -> nil;
                false ->
                    Aj = al_car(EjArgs),
                    Am = al_car(EmArgs),
                    A0 = xa_be_wasm_slot_pre(Sk, Fx, Acc),
                    V1 = case al_truthy(InvP) of
                        true -> Aj;
                        false -> Am
                    end,
                    V2 = case al_truthy(InvP) of
                        true -> Am;
                        false -> Aj
                    end,
                    R1 = xa_be_wasm_op(V1, Vt, nil, Fx, Mc, A0),
                    R2 = xa_be_wasm_op(V2, Vt, nil, Fx, al_cdr(R1), al_car(R1)),
                    R3 = xa_be_wasm_push_br_cond(C0, nil, Fx, al_cdr(R2), al_car(R2)),
                    al_cons(xa_be_wasm_set_pre(P, Sk, Vt, Fx, al_cons(27, al_car(R3))), al_cdr(R3))
            end
    end.

%% Fold `i64.load{8,16,32}_s` + zero-extend mask into `i64.load{8,16,32}_u`, drop redundant `i64.extend{8,16,32}_s`,
%% and chain into `xa-be-wasm-peep-narrow-unscale`.
xa_be_wasm_peep_narrow_load(Op, Rest, Acc) ->
    Cp = xa_obj_wasm_pp_copy_imm(Op, Rest, nil),
    After = al_car(Cp),
    ImmFwd = lists:reverse(al_cdr(Cp)),
    Sk1 = xa_obj_wasm_pp_skip_dbg(After, nil),
    R1 = al_car(Sk1),
    D1 = al_cdr(Sk1),
    Hit = case ((Op =:= 48) andalso
        (is_list(R1) andalso R1 =/= []) andalso
        (not al_pairp(al_car(R1))) andalso
        (al_car(R1) =:= 66)) of
        true -> Sl = xa_be_wasm_peep_sleb(al_cdr(R1), 0, 1),
        Sk2 = case (al_car(Sl) =:= 255) of
            true -> xa_obj_wasm_pp_skip_dbg(al_cdr(Sl), D1);
            false -> nil
        end,
        R2 = case (Sk2 =:= nil orelse Sk2 =:= []) of
            true -> nil;
            false -> al_car(Sk2)
        end,
        case ((is_list(R2) andalso R2 =/= []) andalso
            (not al_pairp(al_car(R2))) andalso
            (al_car(R2) =:= 131)) of
            true -> [49, al_cdr(R2), al_cdr(Sk2)];
            false -> nil
        end;
        false -> case ((Op =:= 50) andalso
            (is_list(R1) andalso R1 =/= []) andalso
            (not al_pairp(al_car(R1))) andalso
            (al_car(R1) =:= 66)) of
            true -> Sl_1 = xa_be_wasm_peep_sleb(al_cdr(R1), 0, 1),
            Sk2_1 = case (al_car(Sl_1) =:= 65535) of
                true -> xa_obj_wasm_pp_skip_dbg(al_cdr(Sl_1), D1);
                false -> nil
            end,
            R2_1 = case (Sk2_1 =:= nil orelse Sk2_1 =:= []) of
                true -> nil;
                false -> al_car(Sk2_1)
            end,
            case ((is_list(R2_1) andalso R2_1 =/= []) andalso
                (not al_pairp(al_car(R2_1))) andalso
                (al_car(R2_1) =:= 131)) of
                true -> [51, al_cdr(R2_1), al_cdr(Sk2_1)];
                false -> nil
            end;
            false -> case ((Op =:= 52) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                (not al_pairp(al_car(R1))) andalso
                (al_car(R1) =:= 167)) of
                true -> Sk2_2 = xa_obj_wasm_pp_skip_dbg(al_cdr(R1), D1),
                R2_2 = al_car(Sk2_2),
                case ((is_list(R2_2) andalso R2_2 =/= []) andalso
                    (not al_pairp(al_car(R2_2))) andalso
                    (al_car(R2_2) =:= 173)) of
                    true -> [53, al_cdr(R2_2), al_cdr(Sk2_2)];
                    false -> nil
                end;
                false -> case ((is_list(R1) andalso R1 =/= []) andalso
                    (not al_pairp(al_car(R1))) andalso
                    (((Op =:= 48) andalso (al_car(R1) =:= 194)) orelse
                        ((Op =:= 50) andalso (al_car(R1) =:= 195)) orelse
                        ((Op =:= 52) andalso (al_car(R1) =:= 196)))) of
                    true -> [Op, al_cdr(R1), D1];
                    false -> nil
                end
            end
        end
    end,
    case (Hit =:= nil orelse Hit =:= []) of
        true -> xa_be_wasm_peep_narrow_unscale(After, xa_obj_wasm_bs(ImmFwd, al_cons(Op, Acc)));
        false ->
            A1 = xa_obj_wasm_bs(lists:reverse(al_nth(2, Hit)), xa_obj_wasm_bs(ImmFwd, al_cons(al_nth(0, Hit), Acc))),
            U = xa_be_wasm_peep_narrow_unscale(al_nth(1, Hit), A1),
            case (not (U =:= nil orelse U =:= [])) of
                true -> U;
                false -> [al_nth(1, Hit), nil, A1]
            end
    end.

%% Drop redundant `i64.extend32_s` / `i64.extend{8,16,32}_s` immediately after an identical sign-extension.
xa_be_wasm_peep_ext_dup(Op, Rest, Acc) ->
    Sk = xa_obj_wasm_pp_skip_dbg(Rest, al_cons(Op, Acc)),
    R = al_car(Sk),
    case ((is_list(R) andalso R =/= []) andalso
        (not al_pairp(al_car(R))) andalso
        ((((Op =:= 172) orelse (Op =:= 196)) andalso (al_car(R) =:= 196)) orelse
            ((Op =:= 194) andalso (al_car(R) =:= 194)) orelse
            ((Op =:= 195) andalso (al_car(R) =:= 195)))) of
        true -> [al_cdr(R), nil, al_cdr(Sk)];
        false -> nil
    end.

%% Fold `i64.const` identity ops (`+0/-0/|0/^0/<<0/>>0/*1`), chained `add/sub/and`, and constant binary ops.
xa_be_wasm_peep_i64_const(Rest, Acc) ->
    Sl1 = xa_be_wasm_peep_sleb(Rest, 0, 1),
    K1 = al_car(Sl1),
    Sk1 = xa_obj_wasm_pp_skip_dbg(al_cdr(Sl1), Acc),
    R1 = al_car(Sk1),
    case (not ((is_list(R1) andalso R1 =/= []) andalso (not al_pairp(al_car(R1))))) of
        true -> nil;
        false ->
            Op1 = al_car(R1),
            case ((K1 == 0) andalso
                ((Op1 =:= 124) orelse
                    (Op1 =:= 125) orelse
                    (Op1 =:= 132) orelse
                    (Op1 =:= 133) orelse
                    (Op1 =:= 134) orelse
                    (Op1 =:= 135) orelse
                    (Op1 =:= 136))) of
                true -> [al_cdr(R1), nil, al_cdr(Sk1)];
                false -> case ((K1 == 1) andalso (Op1 =:= 126)) of
                    true -> [al_cdr(R1), nil, al_cdr(Sk1)];
                    false -> case (((Op1 =:= 124) orelse (Op1 =:= 125)) andalso
                        (K1 >= -1125899906842624) andalso
                        (K1 =< 1125899906842624)) of
                        true -> Sk2 = xa_obj_wasm_pp_skip_dbg(al_cdr(R1), al_cdr(Sk1)),
                        R2 = al_car(Sk2),
                        case (not ((is_list(R2) andalso R2 =/= []) andalso (not al_pairp(al_car(R2))) andalso (al_car(R2) =:= 66))) of
                            true -> nil;
                            false ->
                                Sl2 = xa_be_wasm_peep_sleb(al_cdr(R2), 0, 1),
                                K2 = al_car(Sl2),
                                Sk3 = xa_obj_wasm_pp_skip_dbg(al_cdr(Sl2), al_cdr(Sk2)),
                                R3 = al_car(Sk3),
                                case ((is_list(R3) andalso R3 =/= []) andalso
                                    (not al_pairp(al_car(R3))) andalso
                                    ((al_car(R3) =:= 124) orelse (al_car(R3) =:= 125)) andalso
                                    (K2 >= -1125899906842624) andalso
                                    (K2 =< 1125899906842624)) of
                                    true ->
                                        D1 = case (Op1 =:= 124) of
                                            true -> K1;
                                            false -> (0 - K1)
                                        end,
                                        D2 = case (al_car(R3) =:= 124) of
                                            true -> K2;
                                            false -> (0 - K2)
                                        end,
                                        Sum = (D1 + D2),
                                        case (Sum == 0) of
                                            true -> [al_cdr(R3), nil, al_cdr(Sk3)];
                                            false -> case ((Sum < 0) andalso ((0 - Sum) =< 63)) of
                                                true -> [al_cdr(R3), nil, al_cons(125, xa_obj_wasm_i64_const((0 - Sum), al_cdr(Sk3)))];
                                                false -> [al_cdr(R3), nil, al_cons(124, xa_obj_wasm_i64_const(Sum, al_cdr(Sk3)))]
                                            end
                                        end;
                                    false -> nil
                                end
                        end;
                        false -> case ((Op1 =:= 131) andalso (K1 >= 0) andalso (K1 =< 1125899906842623)) of
                            true -> Sk2_1 = xa_obj_wasm_pp_skip_dbg(al_cdr(R1), al_cdr(Sk1)),
                            R2_1 = al_car(Sk2_1),
                            case (not ((is_list(R2_1) andalso R2_1 =/= []) andalso
                                (not al_pairp(al_car(R2_1))) andalso
                                (al_car(R2_1) =:= 66))) of
                                true -> nil;
                                false ->
                                    Sl2_1 = xa_be_wasm_peep_sleb(al_cdr(R2_1), 0, 1),
                                    K2_1 = al_car(Sl2_1),
                                    Sk3_1 = xa_obj_wasm_pp_skip_dbg(al_cdr(Sl2_1), al_cdr(Sk2_1)),
                                    R3_1 = al_car(Sk3_1),
                                    case ((is_list(R3_1) andalso R3_1 =/= []) andalso
                                        (not al_pairp(al_car(R3_1))) andalso
                                        (al_car(R3_1) =:= 131) andalso
                                        (K2_1 >= 0) andalso
                                        (K2_1 =< 1125899906842623)) of
                                        true -> [al_cdr(R3_1), nil, al_cons(131, xa_obj_wasm_i64_const((K1 band K2_1), al_cdr(Sk3_1)))];
                                        false -> nil
                                    end
                            end;
                            false -> case ((Op1 =:= 66) andalso (K1 >= -1073741824) andalso (K1 =< 1073741824)) of
                                true -> Sl2_2 = xa_be_wasm_peep_sleb(al_cdr(R1), 0, 1),
                                K2_2 = al_car(Sl2_2),
                                Sk2_2 = xa_obj_wasm_pp_skip_dbg(al_cdr(Sl2_2), al_cdr(Sk1)),
                                R2_2 = al_car(Sk2_2),
                                case (not ((is_list(R2_2) andalso R2_2 =/= []) andalso
                                    (not al_pairp(al_car(R2_2))) andalso
                                    (K2_2 >= -1073741824) andalso
                                    (K2_2 =< 1073741824))) of
                                    true -> nil;
                                    false ->
                                        Op2 = al_car(R2_2),
                                        case (Op2 =:= 124) of
                                            true -> [al_cdr(R2_2), nil, xa_obj_wasm_i64_const((K1 + K2_2), al_cdr(Sk2_2))];
                                            false -> case (Op2 =:= 125) of
                                                true -> [al_cdr(R2_2), nil, xa_obj_wasm_i64_const((K1 - K2_2), al_cdr(Sk2_2))];
                                                false -> case ((Op2 =:= 131) andalso (K1 >= 0) andalso (K2_2 >= 0)) of
                                                    true -> [al_cdr(R2_2), nil, xa_obj_wasm_i64_const((K1 band K2_2), al_cdr(Sk2_2))];
                                                    false -> case ((Op2 =:= 132) andalso (K1 >= 0) andalso (K2_2 >= 0)) of
                                                        true -> [al_cdr(R2_2), nil, xa_obj_wasm_i64_const((K1 bor K2_2), al_cdr(Sk2_2))];
                                                        false -> case ((Op2 =:= 133) andalso (K1 >= 0) andalso (K2_2 >= 0)) of
                                                            true -> [al_cdr(R2_2), nil, xa_obj_wasm_i64_const((K1 bxor K2_2), al_cdr(Sk2_2))];
                                                            false -> nil
                                                        end
                                                    end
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

%% Extend interval end `e` past every loop `(ls . le)` entered from before `ls`.
xa_be_wasm_clr_ext_loops2(Loops, S, E) ->
    case (Loops =:= nil orelse Loops =:= []) of
        true -> E;
        false ->
            Lp = al_car(Loops),
            Ls = al_car(Lp),
            Le = al_cdr(Lp),
            E2 = case ((S < Ls) andalso (E >= Ls) andalso (Le > E)) of
                true -> Le;
                false -> E
            end,
            xa_be_wasm_clr_ext_loops2(al_cdr(Loops), S, E2)
    end.

%% Record symmetric copy-affinity edge `a <-> b` in map `aff`.
% local
xa_be_wasm_clr_add_aff(A, B, Aff) ->
    al_put(al_put(Aff, A, al_cons(B, maps:get(A, Aff, nil))), B, al_cons(A, maps:get(B, Aff, nil))).

%% Scan forward `pp-body-rw` stream with identical `pos` steps to `xa-be-wasm-clr-scan`, returning `(pinfo . aff)`.
xa_be_wasm_clr_scan_aff(Xs, Np, Pos, Pg, Pinfo, Aff) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Pinfo, Aff);
        false ->
            X = al_car(Xs),
            case (is_list(X) andalso X =/= []) of
                true -> case (al_car(X) =:= dbg) of
                    true -> xa_be_wasm_clr_scan_aff(al_cdr(Xs), Np, Pos, Pg, Pinfo, Aff);
                    false -> case (al_car(X) =:= loc) of
                        true -> Op = al_nth(1, X),
                        V = al_nth(2, X),
                        Pi2 = case (V < Np) of
                            true -> al_put(Pinfo, V, Pos);
                            false -> Pinfo
                        end,
                        Aff2 = case ((Op =:= 33) andalso (Pg >= 0) andalso (not (Pg =:= V))) of
                            true -> xa_be_wasm_clr_add_aff(Pg, V, Aff);
                            false -> Aff
                        end,
                        Pg2 = case (Op =:= 32) of
                            true -> V;
                            false -> -1
                        end,
                        xa_be_wasm_clr_scan_aff(al_cdr(Xs), Np, al_wrap((Pos + 1)), Pg2, Pi2, Aff2);
                        false -> xa_be_wasm_clr_scan_aff(al_cdr(Xs), Np, al_wrap((Pos + 1)), -1, Pinfo, Aff)
                    end
                end;
                false -> Rest = al_car(xa_obj_wasm_pp_copy_imm(X, al_cdr(Xs), nil)),
                xa_be_wasm_clr_scan_aff(Rest, Np, al_wrap((Pos + 1)), -1, Pinfo, Aff)
            end
    end.

%% Pre-seed initial color buckets `(end . param-idx)` for function parameters of valtype `vt`.
% local
xa_be_wasm_clr_param_buckets(Pvts, Idx, Vt, Pinfo, Loops, Acc) ->
    case (Pvts =:= nil orelse Pvts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Acc2 = case (al_car(Pvts) =:= Vt) of
                true ->
                    Lp = maps:get(Idx, Pinfo, nil),
                    Pe = case (Lp =:= nil orelse Lp =:= []) of
                        true -> -1;
                        false -> xa_be_wasm_clr_ext_loops2(Loops, -1, Lp)
                    end,
                    al_cons(al_cons(Pe, Idx), Acc);
                false -> Acc
            end,
            xa_be_wasm_clr_param_buckets(al_cdr(Pvts), al_wrap((Idx + 1)), Vt, Pinfo, Loops, Acc2)
    end.

%% Try to reuse specific color bucket `want` when its `end < s`, returning `(want . new-buckets)` or nil.
% local
xa_be_wasm_clr_try_bucket(Want, S, E, Buckets, Prev) ->
    case (Buckets =:= nil orelse Buckets =:= []) of
        true -> nil;
        false ->
            B = al_car(Buckets),
            case ((al_cdr(B) =:= Want) andalso (al_car(B) < S)) of
                true -> al_cons(Want, xa_rev_prepend(Prev, al_cons(al_cons(E, Want), al_cdr(Buckets))));
                false -> xa_be_wasm_clr_try_bucket(Want, S, E, al_cdr(Buckets), al_cons(B, Prev))
            end
    end.

%% Try each copy-affinity partner `u` of `v` for an available same-type bucket (`end < s`).
% local
xa_be_wasm_clr_alloc_aff(Ps, S, E, Buckets, Cmap, Np) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false ->
            U = al_car(Ps),
            C = case (U < Np) of
                true -> U;
                false -> maps:get(U, Cmap, nil)
            end,
            Hit = case (C =:= nil orelse C =:= []) of
                true -> nil;
                false -> xa_be_wasm_clr_try_bucket(C, S, E, Buckets, nil)
            end,
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> Hit;
                false -> xa_be_wasm_clr_alloc_aff(al_cdr(Ps), S, E, Buckets, Cmap, Np)
            end
    end.

%% First-fit fallback bucket allocation (`end < s`) or new bucket for `v`.
% local
xa_be_wasm_clr_alloc_ff(S, V, E, Buckets, Prev) ->
    case (Buckets =:= nil orelse Buckets =:= []) of
        true -> al_cons(V, xa_rev_prepend(Prev, [al_cons(E, V)]));
        false ->
            B = al_car(Buckets),
            case (al_car(B) < S) of
                true -> al_cons(al_cdr(B), xa_rev_prepend(Prev, al_cons(al_cons(E, al_cdr(B)), al_cdr(Buckets))));
                false -> xa_be_wasm_clr_alloc_ff(S, V, E, al_cdr(Buckets), al_cons(B, Prev))
            end
    end.

%% Affinity-aware linear-scan coloring for one valtype's start-sorted intervals with optional dead-param buckets.
% local
xa_be_wasm_clr_assign_vt_aff(Ivs, Buckets, Aff, Np, Cmap, Changed) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> al_cons(Cmap, Changed);
        false ->
            Iv = al_cdr(al_car(Ivs)),
            S = al_nth(0, Iv),
            V = al_nth(1, Iv),
            E = al_nth(2, Iv),
            Hit = xa_be_wasm_clr_alloc_aff(maps:get(V, Aff, nil), S, E, Buckets, Cmap, Np),
            Al = case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> Hit;
                false -> xa_be_wasm_clr_alloc_ff(S, V, E, Buckets, nil)
            end,
            C = al_car(Al),
            xa_be_wasm_clr_assign_vt_aff(
                al_cdr(Ivs),
                al_cdr(Al),
                Aff,
                Np,
                al_put(Cmap, V, C),
                case Changed of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (C =:= V)) end
            )
    end.

%% Run affinity-aware linear-scan local coloring with dead-param reuse across all Wasm valtypes.
xa_be_wasm_clr_assign_aff(Vts, ByVt, Pvts, Pinfo, Aff, Loops, Np, Cmap, Changed) ->
    case (Vts =:= nil orelse Vts =:= []) of
        true -> al_cons(Cmap, Changed);
        false ->
            Vt = al_car(Vts),
            Ivs = maps:get(Vt, ByVt, nil),
            Pb = case (Pvts =:= nil orelse Pvts =:= []) of
                true -> nil;
                false -> xa_be_wasm_clr_param_buckets(Pvts, 0, Vt, Pinfo, Loops, nil)
            end,
            case ((Ivs =:= nil orelse Ivs =:= []) orelse
                (al_null(al_cdr(Ivs)) andalso (Pb =:= nil orelse Pb =:= []))) of
                true -> xa_be_wasm_clr_assign_aff(al_cdr(Vts), ByVt, Pvts, Pinfo, Aff, Loops, Np, Cmap, Changed);
                false ->
                    R = xa_be_wasm_clr_assign_vt_aff(xa_air_ra_sort_car(Ivs), Pb, Aff, Np, Cmap, Changed),
                    xa_be_wasm_clr_assign_aff(al_cdr(Vts), ByVt, Pvts, Pinfo, Aff, Loops, Np, al_car(R), al_cdr(R))
            end
    end.

%% Invert IEEE-754 float `eq`/`ne` (91<->92, 97<->98) across trailing `i32.eqz` (69), NaN-exact.
xa_be_wasm_peep_feq_eqz(Op, Rest, Acc) ->
    Sk = xa_obj_wasm_pp_skip_dbg(Rest, Acc),
    R = al_car(Sk),
    case ((is_list(R) andalso R =/= []) andalso (not al_pairp(al_car(R))) andalso (al_car(R) =:= 69)) of
        true ->
            Inv = case (Op =:= 91) of
                true -> 92;
                false -> case (Op =:= 92) of
                    true -> 91;
                    false -> case (Op =:= 97) of
                        true -> 98;
                        false -> 97
                    end
                end
            end,
            [al_cdr(R), bool, al_cons(Inv, al_cdr(Sk))];
        false -> nil
    end.

%% True when safepoint instruction `ins` unconditionally reloads `across` (excludes fast-path `l.alloc` and static `h.clo.new`).
% local
xa_be_wasm_rskip_uncond_p(Ins) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    ((not ((Op =:= "l.alloc") andalso
            (is_list(Args) andalso Args =/= []) andalso
            al_truthy(xa_be_wasm_alloc_imm_p(al_car(Args))))) andalso
        (not ((Op =:= "h.clo.new") andalso (is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))))).

%% True when safepoint `ins` reads operands AFTER its reload (`l.alloc`, `l.alloc.fill`, `h.clo.new`).
% local
xa_be_wasm_rskip_post_read_p(Op) ->
    ((Op =:= "l.alloc") orelse (Op =:= "l.alloc.fill") orelse (Op =:= "h.clo.new")).

%% Collect names in `xs` safe to skip reloading at `(bi, i)`: unread before `next-sp`, live & `ssync`ed at `next-sp`.
% local
xa_be_wasm_rskip_pick(Xs, Uread, PostM, Nxs, Nss, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            V = al_car(Xs),
            xa_be_wasm_rskip_pick(
                al_cdr(Xs),
                Uread,
                PostM,
                Nxs,
                Nss,
                case (al_null(maps:get(V, Uread, nil)) andalso
                    al_null(maps:get(V, PostM, nil)) andalso
                    (not al_null(maps:get(V, Nxs, nil))) andalso
                    (not al_null(maps:get(V, Nss, nil)))) of
                    true -> al_put(Acc, V, true);
                    false -> Acc
                end
            )
    end.

%% Backward O(N) scan of instructions `i` down to `0` of block `bi` recording dead intermediate reloads in `rskip`.
% local
xa_be_wasm_rskip_blk(Insts, I, Bi, Across, Ssync, Uread, NextSp, Rskip) ->
    case (I < 0) of
        true -> Rskip;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Avars = xa_be_wasm_ops_vars(xa_air_inst_args(Ins), nil),
            K = al_wrap((al_wrap((Bi * 100000)) + I)),
            Xs = maps:get(K, Across, nil),
            Rskip1 = case ((is_list(Xs) andalso Xs =/= []) andalso (not (NextSp =:= nil orelse NextSp =:= []))) of
                true ->
                    PostM = case al_truthy(xa_be_wasm_rskip_post_read_p(Op)) of
                        true -> xa_obj_x64_str_set(Avars, #{});
                        false -> #{}
                    end,
                    Sk = xa_be_wasm_rskip_pick(Xs, Uread, PostM, al_car(NextSp), al_cdr(NextSp), #{}),
                    case (al_len(Sk) > 0) of
                        true -> al_put(Rskip, K, Sk);
                        false -> Rskip
                    end;
                false -> Rskip
            end,
            case ((is_list(Xs) andalso Xs =/= []) andalso al_truthy(xa_be_wasm_rskip_uncond_p(Ins))) of
                true ->
                    Ss = maps:get(K, Ssync, nil),
                    Nsp = al_cons(xa_obj_x64_str_set(Xs, #{}), case (Ss =:= nil orelse Ss =:= []) of
    true -> #{};
    false -> Ss
end),
                    Ur2 = xa_obj_x64_str_set(Avars, #{}),
                    xa_be_wasm_rskip_blk(Insts, al_wrap((I - 1)), Bi, Across, Ssync, Ur2, Nsp, Rskip1);
                false ->
                    xa_be_wasm_rskip_blk(
                        Insts,
                        al_wrap((I - 1)),
                        Bi,
                        Across,
                        Ssync,
                        xa_obj_x64_str_set(Avars, Uread),
                        NextSp,
                        Rskip1
                    )
            end
    end.

%% Plan dead intra-block shadow-stack reloads across blocks `bi..nb-1` (sound for `!has-hnd && !cold-wrap`).
% local
xa_be_wasm_rskip_blks(Blks, Bi, Nb, Across, Ssync, Rskip) ->
    case (Bi >= Nb) of
        true -> Rskip;
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, Bi)),
            N = xa_air_v_ninsts(Insts),
            xa_be_wasm_rskip_blks(
                Blks,
                al_wrap((Bi + 1)),
                Nb,
                Across,
                Ssync,
                xa_be_wasm_rskip_blk(Insts, al_wrap((N - 1)), Bi, Across, Ssync, #{}, nil, Rskip)
            )
    end.

%% Build map `(bi*100000 + ii) -> skipped-reload-set` eliminating dead reloads between consecutive safepoints in a block.
xa_be_wasm_rskip_plan(Blks, Nb, Across, Ssync) ->
    case ((al_len(Across) =:= 0) orelse (al_len(Ssync) =:= 0)) of
        true -> #{};
        false -> xa_be_wasm_rskip_blks(Blks, 0, Nb, Across, Ssync, #{})
    end.

%% Collect variable names read inside any non-cold loop block `ilb` for loop-aware `slot-res` placement.
% local
xa_be_wasm_loop_use_insts(Insts, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            xa_be_wasm_loop_use_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_obj_x64_str_set(xa_be_wasm_ops_vars(xa_air_inst_args(xa_air_v_inst_at(Insts, I)), nil), M)
            )
    end.

%% Collect all variables read inside non-cold loop blocks `ilb` across `bi..nb-1`.
% local
xa_be_wasm_loop_uses(Blks, Bi, Nb, Ilb, M) ->
    case (Bi >= Nb) of
        true -> M;
        false -> case al_null(maps:get(Bi, Ilb, nil)) of
            true -> xa_be_wasm_loop_uses(Blks, al_wrap((Bi + 1)), Nb, Ilb, M);
            false -> B = xa_air_v_blk_at(Blks, Bi),
            Insts = xa_air_blk_insts(B),
            Tm = xa_air_blk_term(B),
            M1 = xa_be_wasm_loop_use_insts(Insts, 0, xa_air_v_ninsts(Insts), M),
            M2 = case (Tm =:= nil orelse Tm =:= []) of
                true -> M1;
                false -> xa_obj_x64_str_set(xa_be_wasm_ops_vars(xa_air_term_args(Tm), nil), M1)
            end,
            xa_be_wasm_loop_uses(Blks, al_wrap((Bi + 1)), Nb, Ilb, M2)
        end
    end.

%% Count effective (non-rskip) reloads per variable across all `across` keys.
% local
xa_be_wasm_eff_acnt_names(Xs, Sk, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            V = al_car(Xs),
            xa_be_wasm_eff_acnt_names(
                al_cdr(Xs),
                Sk,
                case ((not (Sk =:= nil orelse Sk =:= [])) andalso (not al_null(maps:get(V, Sk, nil)))) of
                    true -> M;
                    false ->
                        al_put(M, V, al_wrap((1 + begin
                    C = maps:get(V, M, nil),
                    case (C =:= nil orelse C =:= []) of
                        true -> 0;
                        false -> C
                    end
                end)))
                end
            )
    end.

%% Accumulate effective (non-rskip) reload counts across `ks` of `across` (skipping cold blocks).
% local
xa_be_wasm_eff_acnt(Ks, Across, Rskip, Blks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            K = al_car(Ks),
            Bi = al_wrap(al_div(K, 100000)),
            Cold = case (Bi >= 0) of
                true ->
                    case (Bi < xa_air_v_nblks(Blks)) of
                        true ->
                            xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(Blks, Bi)), "cold");
                        false -> nil
                    end;
                false -> nil
            end,
            xa_be_wasm_eff_acnt(
                al_cdr(Ks),
                Across,
                Rskip,
                Blks,
                case al_truthy(Cold) of
                    true -> M;
                    false -> xa_be_wasm_eff_acnt_names(maps:get(K, Across, nil), maps:get(K, Rskip, nil), M)
                end
            )
    end.

%% Choose exclusive shadow-slot-resident vals with `rskip`-adjusted reload counts, loop awareness, and compact stub sizing.
% local
xa_be_wasm_slot_res_opt_loop(Names, Slots, Mult, Acnt, Uses, Luses, CompactP, M) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> M;
        false ->
            Nm = al_car(Names),
            Sl = maps:get(Nm, Slots, nil),
            S = begin
                V = maps:get(Nm, Acnt, nil),
                case (V =:= nil orelse V =:= []) of
                    true -> 0;
                    false -> V
                end
            end,
            U = begin
                V_1 = maps:get(Nm, Uses, nil),
                case (V_1 =:= nil orelse V_1 =:= []) of
                    true -> 0;
                    false -> V_1
                end
            end,
            InLp = (not al_null(maps:get(Nm, Luses, nil))),
            Ok = case (maps:get(Sl, Mult, nil) =:= 1) of
                true ->
                    case (S >= 1) of
                        true ->
                            case al_truthy(CompactP) of
                                true -> ((Sl < 16) orelse (al_wrap((3 * U)) =< al_wrap((7 * S))));
                                false -> (((not al_truthy(InLp)) orelse (U =< 4)) andalso (al_wrap((3 * U)) =< al_wrap((7 * S))))
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_be_wasm_slot_res_opt_loop(
                al_cdr(Names),
                Slots,
                Mult,
                Acnt,
                Uses,
                Luses,
                CompactP,
                case al_truthy(Ok) of
                    true -> al_put(M, Nm, Sl);
                    false -> M
                end
            )
    end.

%% Build mode- and loop-aware exclusive slot-resident map (`val-name -> shadow slot index`).
xa_be_wasm_slot_res_map_opt(Slots, Across, Rskip, Uses, Blks, Ilb, CompactP) ->
    Ks = maps:keys(Slots),
    case (Ks =:= nil orelse Ks =:= []) of
        true -> #{};
        false ->
            Mult = xa_be_wasm_slot_mult(Ks, Slots, #{}),
            Acnt = xa_be_wasm_eff_acnt(maps:keys(Across), Across, Rskip, Blks, #{}),
            Luses = case ((Ilb =:= nil orelse Ilb =:= []) orelse (al_len(Ilb) =:= 0)) of
                true -> #{};
                false -> xa_be_wasm_loop_uses(Blks, 0, xa_air_v_nblks(Blks), Ilb, #{})
            end,
            xa_be_wasm_slot_res_opt_loop(Ks, Slots, Mult, Acnt, Uses, Luses, CompactP, #{})
    end.

%% Compact Wasm32 `rt_w1d_strbuf_push_i64` and `rt_fbip_strbuf_push_i64` (replaces 4 KiB unrolled SWAR8).
xa_be_wasm_diet_strbuf_i64_routines() ->
    [
        [
            routine,
            "rt_w1d_strbuf_push_i64",
            [[sb, val], [value, val], [unique, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [x, i64, [call, "rt_w1d_val_to_i64", value]],
                    [neg, i64, ['if', ['<', x, 0], 1, 0]],
                    [u, i64, ['if', ['<', x, 0], ['-', 0, x], x]],
                    [buf, ptr, [alloca, 24]],
                    [idx, i64, 24]
                ],
                [
                    'if',
                    ['==', u, 0],
                    [progn, ['set!', idx, 23], [store, i8, buf, 23, [trunc, i8, 48]]],
                    [
                        while,
                        ['!=', u, 0],
                        ['set!', idx, ['-', idx, 1]],
                        [store, i8, buf, idx, [trunc, i8, ['+', [urem, u, 10], 48]]],
                        ['set!', u, [udiv, u, 10]]
                    ]
                ],
                [
                    'if',
                    ['!=', neg, 0],
                    [progn, ['set!', idx, ['-', idx, 1]], [store, i8, buf, idx, [trunc, i8, 45]]]
                ],
                [
                    'let',
                    [[cnt, i64, ['-', 24, idx]]],
                    [
                        'let-mv',
                        [[out, val], [n, i64]],
                        [call, "rt_w1d_strbuf_reserve", sb, cnt, unique],
                        [
                            'let',
                            [[p, ptr, ['i64->ptr', ['val->i64', out]]]],
                            [memcpy, ['ptr+', p, ['+', n, 19]], ['ptr+', buf, idx], cnt],
                            [store, i64, p, 3, ['+', n, cnt]],
                            [ret, out]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_fbip_strbuf_push_i64",
            [[sb, val], [x, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_strbuf_push_i64", sb, x, 1]
        ]
    ].

%% Frameless struct-getter helpers (`rt_wasm_sget_*`) for `--wasm-compact` 1-block getter outlining.
xa_be_wasm_diet_sget_routines() ->
    [
        [
            routine,
            "rt_wasm_sget_any",
            [[v, val], [len_fx, i64], [sym, val], [off, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['call-void', "rt_wasm_chk_struct", v, len_fx, sym],
            [ret, [load, val, ['i64->ptr', ['val->i64', v]], off]]
        ],
        [
            routine,
            "rt_wasm_sget_i64",
            [[v, val], [len_fx, i64], [sym, val], [off, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['call-void', "rt_wasm_chk_struct", v, len_fx, sym],
            [
                'let',
                [[r, val, [load, val, ['i64->ptr', ['val->i64', v]], off]]],
                ['call-void', "rt_wasm_chk_i64", r],
                [ret, r]
            ]
        ],
        [
            routine,
            "rt_wasm_sget_int",
            [[v, val], [len_fx, i64], [sym, val], [off, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['call-void', "rt_wasm_chk_struct", v, len_fx, sym],
            [
                'let',
                [[r, val, [load, val, ['i64->ptr', ['val->i64', v]], off]]],
                ['call-void', "rt_wasm_chk_int", r],
                [ret, r]
            ]
        ],
        [
            routine,
            "rt_wasm_sget_tag2",
            [[v, val], [len_fx, i64], [sym, val], [off, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['call-void', "rt_wasm_chk_struct", v, len_fx, sym],
            [
                'let',
                [[r, val, [load, val, ['i64->ptr', ['val->i64', v]], off]]],
                ['call-void', "rt_wasm_chk_tag2", r],
                [ret, r]
            ]
        ],
        [
            routine,
            "rt_wasm_sget_pair",
            [[v, val], [len_fx, i64], [sym, val], [off, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['call-void', "rt_wasm_chk_struct", v, len_fx, sym],
            [
                'let',
                [[r, val, [load, val, ['i64->ptr', ['val->i64', v]], off]]],
                ['call-void', "rt_wasm_chk_pair", r],
                [ret, r]
            ]
        ],
        [
            routine,
            "rt_wasm_sget_sub",
            [[v, val], [len_fx, i64], [sym, val], [off, i64], [sub, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['call-void', "rt_wasm_chk_struct", v, len_fx, sym],
            [
                'let',
                [[r, val, [load, val, ['i64->ptr', ['val->i64', v]], off]]],
                ['call-void', "rt_wasm_chk_sub", r, sub],
                [ret, r]
            ]
        ]
    ].

%% True when any parameter `(name . ty)` in `params` has FFI type string `want`.
% local
xa_be_wasm_params_has_ty_p(Params, Want) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> nil;
        false ->
            P = al_car(Params),
            Ty = case (is_list(P) andalso P =/= []) of
                true -> al_str(al_cdr(P));
                false -> al_str(P)
            end,
            case (Ty =:= Want) of
                true -> true;
                false -> xa_be_wasm_params_has_ty_p(al_cdr(Params), Want)
            end
    end.

%% True when any `export-c` declaration in `exps` takes a parameter of FFI type `want` (e.g. `"c-bytes"`).
xa_be_wasm_exps_has_ty_p(Exps, Want) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_wasm_params_has_ty_p(xa_ffi_exp_params(al_car(Exps)), Want)) of
            true -> true;
            false -> xa_be_wasm_exps_has_ty_p(al_cdr(Exps), Want)
        end
    end.

%% Convert each export parameter into a val stored in frame slot si (consuming 2 i32 locals for `c-bytes`).
xa_be_wasm_exp_params_at(Ps, Si, Li, Fx, Mc, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            Ty = al_str(al_cdr(al_car(Ps))),
            case ((Ty =:= "c-bytes") orelse (Ty =:= "c-mut-bytes")) of
                true ->
                    Rfn = case (Ty =:= "c-mut-bytes") of
                        true -> "rt_ffi_cmutbytes_to_val";
                        false -> "rt_ffi_cbytes_to_val"
                    end,
                    Push = xa_be_wasm_asm(nil, lget(Li), op(173), lget(al_wrap((Li + 1))), op(173), call_fn(Rfn, Mc)),
                    xa_be_wasm_exp_params_at(
                        al_cdr(Ps),
                        al_wrap((Si + 1)),
                        al_wrap((Li + 2)),
                        Fx,
                        Mc,
                        xa_be_wasm_slot_put(Si, Push, Fx, Acc)
                    );
                false ->
                    xa_be_wasm_exp_params_at(
                        al_cdr(Ps),
                        al_wrap((Si + 1)),
                        al_wrap((Li + 1)),
                        Fx,
                        Mc,
                        xa_be_wasm_slot_put(Si, xa_be_wasm_ffi_in(Ty, Mc, xa_obj_wasm_local_get(Li, nil)), Fx, Acc)
                    )
            end
    end.

%% Convert each export parameter into a val stored in frame slot i.
xa_be_wasm_exp_params(Ps, I, Fx, Mc, Acc) ->
    xa_be_wasm_exp_params_at(Ps, I, I, Fx, Mc, Acc).

%% Wasm valtypes of FFI parameters (`c-bytes` expands to two `i32` params: ptr, len).
xa_be_wasm_ffi_pvts(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ty = al_str(al_cdr(al_car(Ps))),
            case ((Ty =:= "c-bytes") orelse (Ty =:= "c-mut-bytes")) of
                true -> xa_be_wasm_ffi_pvts(al_cdr(Ps), [127 | al_cons(127, Acc)]);
                false -> xa_be_wasm_ffi_pvts(al_cdr(Ps), al_cons(xa_be_wasm_ffi_vt(Ty), Acc))
            end
    end.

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

