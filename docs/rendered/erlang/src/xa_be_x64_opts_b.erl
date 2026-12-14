% [Alien pure view (erlang) | 171 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_x64_mv_prescan/2, xa_be_x64_mv_user_call_p/1, xa_be_x64_mv_step/5, xa_be_x64_mv_rw_blk/6, xa_be_x64_mv_scan_live_p/2, xa_be_x64_mv_all_live_p/2, xa_be_x64_mv_any_dead_p/6, xa_be_x64_mv_dead_in_blk_p/5, xa_be_x64_dead_mv_clear/3, xa_be_x64_peephole_sv_ex/10, xa_be_x64_peephole_sv/9, xa_be_x64_peephole_ex/8, xa_be_x64_peephole/4, xa_be_x64_ins_rbp_below_p/2, xa_be_x64_ir_uses_rbp_below_p/2, xa_be_x64_patch_prologue_sub/5, xa_be_x64_trim_frame/2, xa_be_x64_rcs_build_saved/4, xa_be_x64_rcs_check/3, xa_be_x64_rcs_mask_sr/3, xa_be_x64_rcs_def_mask/2, xa_be_x64_rcs_upd_interf/5, xa_be_x64_rcs_interf_blk/8, xa_be_x64_rcs_interf_blks/9, xa_be_x64_rcs_assign/5, xa_be_x64_rcs_r/2, xa_be_x64_rcs_subst_ins/2, xa_be_x64_rcs_rewrite/4, xa_be_x64_rcs_can_strip_frame_p/2, xa_be_x64_rcs_strip_frame/3, xa_be_x64_rcs_ban_entry_live/3, xa_be_x64_remap_callee_saved_ex/6, xa_be_x64_remap_callee_saved/5, xa_be_x64_sw_pure_info/2, xa_be_x64_sw_pure_rw/2, xa_be_x64_sw_cs_reg_p/1, xa_be_x64_sw_caller_src_p/1, xa_be_x64_sw_cs_reads_ok_p/2, xa_be_x64_sw_cs_srcs_unclob_p/3, xa_be_x64_sw_subst_body/6, xa_be_x64_sw_split_pro/6, xa_be_x64_sw_parse_epi/2, xa_be_x64_sw_parse_exit_body/4, xa_be_x64_sw_parse_split_exit/4, xa_be_x64_sw_prefix_cands/5, xa_be_x64_sw_trap_body_p/3, xa_be_x64_sw_collect_exits/9, xa_be_x64_sw_build_stub/5, xa_be_x64_sw_scan_prefix/9, xa_be_x64_sw_arg_reg_idx/1, xa_be_x64_sw_val_param_map/3, xa_be_x64_sw_save_args/5, xa_be_x64_sw_args_mask/2, xa_be_x64_sw_pro_hdr/1, xa_be_x64_sw_find_lbl/3, xa_be_x64_blk_has_mv_dst_p/4, xa_be_x64_fn_has_mv_call_loop/4, xa_be_x64_ir_reads_mv_p/1, xa_be_x64_sw_fc_callee_ok_p/3, xa_be_x64_sw_fc_setup/8, xa_be_x64_sw_fc_check/5, xa_be_x64_sw_parse_fast_call/6, xa_be_x64_sw_push_args/2, xa_be_x64_sw_reload_args/3, xa_be_x64_sw_inject_lbls/4, xa_be_x64_sw_mini_save_args/5, xa_be_x64_sw_rewrite_pfx/13, xa_be_x64_lr_selftest/0, xa_be_x64_shrink_wrap_ex/8, xa_be_x64_shrink_wrap/5, xa_be_x64_cold_lbl_set/5, xa_be_x64_ext_tail_lbls/2, xa_be_x64_scan_short_ret/3, xa_be_x64_fix_ext_jcc_loop/4, xa_be_x64_ext_jcc_used/3, xa_be_x64_guard_ext_tails/3, xa_be_x64_fix_ext_jcc/4, xa_be_x64_ccw_entry_mask/1, xa_be_x64_ccw_split_cold_loop/4, xa_be_x64_ccw_split_cold/3, xa_be_x64_ccw_split_pro/6, xa_be_x64_ccw_collect_lbls/2, xa_be_x64_ccw_cs_set/2, xa_be_x64_ccw_peel_entry_copies/3, xa_be_x64_ccw_check_cold/2, xa_be_x64_ccw_match_epi/2, xa_be_x64_ccw_ins_gpr_mask/1, xa_be_x64_ccw_scan_hot/8, xa_be_x64_ccw_assign_cs/6, xa_be_x64_ccw_assign_raw/5, xa_be_x64_ccw_cold_fdead_ok_p/2, xa_be_x64_ccw_alloc_hc/3, xa_be_x64_ccw_r11_dead_p/4, xa_be_x64_ccw_cold_live_u/4, xa_be_x64_ccw_vals_mask/3, xa_be_x64_ccw_rw_hot/8, xa_be_x64_ccw_cs_mask/2, xa_be_x64_ccw_ins_cs_def/2, xa_be_x64_ccw_def_edge/7, xa_be_x64_ccw_def_seed_ch/5, xa_be_x64_ccw_def_pass/15, xa_be_x64_ccw_def_fix/12, xa_be_x64_ccw_hc_defs_ok_p/7, xa_be_x64_ccw_hc_cs_moves/5, xa_be_x64_ccw_hc_raw_moves/3, xa_be_x64_ccw_build_hc/12, xa_be_x64_ccw_rw_cold/5, xa_be_x64_ccw_ch_cs_moves/3, xa_be_x64_ccw_ch_raw_moves/3, xa_be_x64_ccw_ch_restores/2, xa_be_x64_ccw_build_ch/7, xa_be_x64_ccw_cold_gcs_ok_p/6, xa_be_x64_cold_call_wrap/9, xa_be_x64_crf_ins_cs_mask/1, xa_be_x64_pp_lbl_tails/2, xa_be_x64_lf_emit_fold4/6, xa_be_x64_lf_has_mul_p/1, xa_be_x64_lf_build_hyb64/10, xa_be_x64_lf_build_pipe64/9]).

%% Prescan `xs` for `(150 224 0)` MV-marker clears and absence of `h.catch.enter` (`(71 208 _)`) or raw TC-base
%% loads (`(70 _ 0)` which could indirectly alias `gs:[224]` through memory ops).
xa_be_x64_mv_prescan(Xs, Cnt) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> (Cnt >= 1);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (((Op =:= 71) andalso (al_nth(1, Ins) =:= 208)) orelse
                ((Op =:= 70) andalso (al_nth(2, Ins) =:= 0))) of
                true -> nil;
                false -> case ((Op =:= 150) andalso (al_nth(1, Ins) =:= 224) andalso (al_nth(2, Ins) =:= 0)) of
                    true -> xa_be_x64_mv_prescan(al_cdr(Xs), al_wrap((Cnt + 1)));
                    false -> xa_be_x64_mv_prescan(al_cdr(Xs), Cnt)
                end
            end
    end.

%% True for direct calls whose entry cannot inspect the caller's `gs:[224]` MV marker: direct user functions
%% `"xfn_*"` plus an explicit fail-closed allowlist of live non-MV arithmetic/allocation/collection `rt_*` helpers.
xa_be_x64_mv_user_call_p(Tgt) ->
    case is_list(Tgt) of
        true ->
            case string_eq_at(Tgt, 0, "xfn_") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xa_be_x64_peep_rt_sv_p(Tgt) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case Tgt of
                                AlCase_1 when AlCase_1 =:= "rt_cmp_i"; AlCase_1 =:= "rt_alloc"; AlCase_1 =:= "rt_alloc_clo"; AlCase_1 =:= "rt_f64_box"; AlCase_1 =:= "rt_f64_box_slow"; AlCase_1 =:= "rt_f64_unbox"; AlCase_1 =:= "rt_f64_from_i64_u"; AlCase_1 =:= "rt_i64_to_val"; AlCase_1 =:= "rt_u64_to_val"; AlCase_1 =:= "rt_val_to_i64"; AlCase_1 =:= "rt_rem_slot"; AlCase_1 =:= "rt_b_map_has"; AlCase_1 =:= "rt_b_lt"; AlCase_1 =:= "rt_b_gt"; AlCase_1 =:= "rt_b_le"; AlCase_1 =:= "rt_b_ge"; AlCase_1 =:= "rt_b_num_eq"; AlCase_1 =:= "rt_b_add"; AlCase_1 =:= "rt_b_sub"; AlCase_1 =:= "rt_b_mul"; AlCase_1 =:= "rt_b_vec_set"; AlCase_1 =:= "rt_b_vec_len"; AlCase_1 =:= "rt_b_append"; AlCase_1 =:= "rt_b_assoc"; AlCase_1 =:= "rt_b_member" -> true;
                                _ -> nil
                            end
                    end
            end;
        false -> nil
    end.

%% Classify a direct call as forcing the marker live, killing it, or passing through its liveness.
% local
xa_be_x64_mv_call_effect(Tgt, SvM) ->
    case (not al_truthy(xa_be_x64_mv_user_call_p(Tgt))) of
        true -> live;
        false -> case (al_truthy(xa_be_x64_peep_rt_sv_p(Tgt)) orelse
            ((not (SvM =:= nil orelse SvM =:= [])) andalso maps:is_key(Tgt, SvM))) of
            true -> dead;
            false -> pass
        end
    end.

%% Backward 1-bit `gs:[224]` MV-marker liveness transfer across one instruction (using `sv-m` so known single-value
%% calls that unconditionally clear `gs:[224]` before returning also kill earlier redundant clears).
xa_be_x64_mv_step(Ins, Live, LblToBid, LiveInM, SvM) ->
    case al_car(Ins) of
        150 -> case ((al_nth(1, Ins) =:= 224) andalso (al_nth(2, Ins) =:= 0)) of
            true -> nil;
            false -> Live
        end;
        71 -> case (al_nth(1, Ins) =:= 224) of
            true -> nil;
            false -> Live
        end;
        70 -> case (al_nth(2, Ins) =:= 224) of
            true -> true;
            false -> Live
        end;
        AlCase_1 when AlCase_1 =:= 21; AlCase_1 =:= 59; AlCase_1 =:= 60 -> true;
        9 -> case xa_be_x64_mv_call_effect(al_car(al_cdr(Ins)), SvM) of
            live -> true;
            dead -> nil;
            _ -> Live
        end;
        AlCase_2 when AlCase_2 =:= 7; AlCase_2 =:= 8 -> Tbid = maps:get(al_nth(1, Ins), LblToBid, nil),
        case (Tbid =:= nil orelse Tbid =:= []) of
            true -> true;
            false -> (not al_null(maps:get(Tbid, LiveInM, nil)))
        end;
        AlCase_3 when AlCase_3 =:= 5; AlCase_3 =:= 6 -> Tbid_1 = maps:get(al_nth(2, Ins), LblToBid, nil),
        case Live of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case (Tbid_1 =:= nil orelse Tbid_1 =:= []) of
                    true -> true;
                    false -> (not al_null(maps:get(Tbid_1, LiveInM, nil)))
                end
        end;
        _ -> Live
    end.

%% Summarize MV live-in as true or the OR of a list of successor block ids (nil means false).
%% Writes discard the downstream expression; reads and unknown exits replace it with true.
% local
xa_be_x64_mv_blk_deps(RevInsts, Deps, LblToBid, SvM) ->
    case (RevInsts =:= nil orelse RevInsts =:= []) of
        true -> Deps;
        false ->
            Ins = al_car(RevInsts),
            Deps1 = case al_car(Ins) of
                150 -> case ((al_car(al_cdr(Ins)) =:= 224) andalso (al_nth(2, Ins) =:= 0)) of
                    true -> nil;
                    false -> Deps
                end;
                71 -> case (al_car(al_cdr(Ins)) =:= 224) of
                    true -> nil;
                    false -> Deps
                end;
                70 -> case (al_nth(2, Ins) =:= 224) of
                    true -> true;
                    false -> Deps
                end;
                AlCase_1 when AlCase_1 =:= 21; AlCase_1 =:= 59; AlCase_1 =:= 60 -> true;
                9 -> case xa_be_x64_mv_call_effect(al_car(al_cdr(Ins)), SvM) of
                    live -> true;
                    dead -> nil;
                    _ -> Deps
                end;
                AlCase_2 when AlCase_2 =:= 7; AlCase_2 =:= 8 -> Bid = maps:get(al_car(al_cdr(Ins)), LblToBid, nil),
                case (Bid =:= nil orelse Bid =:= []) of
                    true -> true;
                    false -> [Bid]
                end;
                AlCase_3 when AlCase_3 =:= 5; AlCase_3 =:= 6 -> case (Deps =:= true) of
                    true -> true;
                    false ->
                        Bid_1 = maps:get(al_nth(2, Ins), LblToBid, nil),
                        case (Bid_1 =:= nil orelse Bid_1 =:= []) of
                            true -> true;
                            false -> al_cons(Bid_1, Deps)
                        end
                end;
                _ -> Deps
            end,
            xa_be_x64_mv_blk_deps(al_cdr(RevInsts), Deps1, LblToBid, SvM)
    end.

%% Decode MV block dependencies once rather than interpreting the whole IR on every sweep.
% local
xa_be_x64_mv_deps_vec(Blks, I, Nb, LblToBid, SvM, Acc) ->
    case (I < 0) of
        true -> xa_air_list_to_vec(Acc);
        false ->
            Blk = al_at(Blks, I),
            Next = al_wrap((I + 1)),
            Ft = case (al_truthy(al_at(Blk, 3)) andalso (Next < Nb)) of
                true -> [Next];
                false -> nil
            end,
            Deps = xa_be_x64_mv_blk_deps(al_at(Blk, 2), Ft, LblToBid, SvM),
            xa_be_x64_mv_deps_vec(Blks, al_wrap((I - 1)), Nb, LblToBid, SvM, al_cons(Deps, Acc))
    end.

%% Evaluate the summary on the current sweep's live-in values.
% local
xa_be_x64_mv_deps_live_p(Deps, LiveInM) ->
    case (Deps =:= true) of
        true -> true;
        false -> case (Deps =:= nil orelse Deps =:= []) of
            true -> nil;
            false -> case al_truthy(maps:get(al_car(Deps), LiveInM, nil)) of
                true -> true;
                false -> xa_be_x64_mv_deps_live_p(al_cdr(Deps), LiveInM)
            end
        end
    end.

%% Iterate MV-marker liveness backwards with the original 24-sweep fail-closed cap.
% local
xa_be_x64_mv_solve(DepVec, I, Last, LiveInM, Iter, Chg) ->
    case (I < 0) of
        true ->
            case (not al_truthy(Chg)) of
                true -> LiveInM;
                false -> case (Iter >= 23) of
                    true -> nil;
                    false -> xa_be_x64_mv_solve(DepVec, Last, Last, LiveInM, al_wrap((Iter + 1)), nil)
                end
            end;
        false ->
            OldIn = (not al_null(maps:get(I, LiveInM, nil))),
            NewIn = xa_be_x64_mv_deps_live_p(al_at(DepVec, I), LiveInM),
            case (NewIn =:= OldIn) of
                true -> xa_be_x64_mv_solve(DepVec, al_wrap((I - 1)), Last, LiveInM, Iter, Chg);
                false -> xa_be_x64_mv_solve(DepVec, al_wrap((I - 1)), Last, al_put(LiveInM, I, NewIn), Iter, true)
            end
    end.

%% Rewrite one block's reversed instructions dropping dead `(150 224 0)` clears whose `gs:[224]` is overwritten
%% before any read, non-user call, or function exit.
xa_be_x64_mv_rw_blk(RevInsts, Live, LblToBid, LiveInM, SvM, Out) ->
    case (RevInsts =:= nil orelse RevInsts =:= []) of
        true -> Out;
        false ->
            Ins = al_car(RevInsts),
            Op = al_car(Ins),
            case ((not al_truthy(Live)) andalso
                (Op =:= 150) andalso
                (al_nth(1, Ins) =:= 224) andalso
                (al_nth(2, Ins) =:= 0)) of
                true -> xa_be_x64_mv_rw_blk(al_cdr(RevInsts), Live, LblToBid, LiveInM, SvM, Out);
                false ->
                    xa_be_x64_mv_rw_blk(
                        al_cdr(RevInsts),
                        xa_be_x64_mv_step(Ins, Live, LblToBid, LiveInM, SvM),
                        LblToBid,
                        LiveInM,
                        SvM,
                        al_cons(Ins, Out)
                    )
            end
    end.

%% Prepend the rewritten reversed blocks directly onto their final suffix.
% local
xa_be_x64_mv_emit_blks(Blks, I, Nb, LblToBid, LiveInM, SvM, Out) ->
    case (I < 0) of
        true -> Out;
        false ->
            Blk = al_at(Blks, I),
            FtP = al_at(Blk, 3),
            FtIn = case al_truthy(FtP) of
                true ->
                    ((al_wrap((I + 1)) < Nb) andalso (not al_null(maps:get(al_wrap((I + 1)), LiveInM, nil))));
                false -> nil
            end,
            Rw = xa_be_x64_mv_rw_blk(al_at(Blk, 2), FtIn, LblToBid, LiveInM, SvM, Out),
            xa_be_x64_mv_emit_blks(
                Blks,
                al_wrap((I - 1)),
                Nb,
                LblToBid,
                LiveInM,
                SvM,
                xa_append_fast(al_at(Blk, 1), Rw)
            )
    end.

%% Forward straight-line scan from just after an MV-marker clear: t when `gs:[224]` is certainly read on the only path
%% (a marker load, a function exit or a live call) before any write, branch, or end of code; nil when undecided.
xa_be_x64_mv_scan_live_p(Xs, SvM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case Op of
                150 -> case ((al_nth(1, Ins) =:= 224) andalso (al_nth(2, Ins) =:= 0)) of
                    true -> nil;
                    false -> xa_be_x64_mv_scan_live_p(al_cdr(Xs), SvM)
                end;
                71 -> case (al_nth(1, Ins) =:= 224) of
                    true -> nil;
                    false -> xa_be_x64_mv_scan_live_p(al_cdr(Xs), SvM)
                end;
                70 -> case (al_nth(2, Ins) =:= 224) of
                    true -> true;
                    false -> xa_be_x64_mv_scan_live_p(al_cdr(Xs), SvM)
                end;
                AlCase_1 when AlCase_1 =:= 21; AlCase_1 =:= 59; AlCase_1 =:= 60 -> true;
                9 -> case xa_be_x64_mv_call_effect(al_car(al_cdr(Ins)), SvM) of
                    live -> true;
                    dead -> nil;
                    _ -> xa_be_x64_mv_scan_live_p(al_cdr(Xs), SvM)
                end;
                AlCase_2 when AlCase_2 =:= 5; AlCase_2 =:= 6; AlCase_2 =:= 7; AlCase_2 =:= 8 -> nil;
                _ -> xa_be_x64_mv_scan_live_p(al_cdr(Xs), SvM)
            end
    end.

%% True when every `(150 224 0)` clear of `xs` is followed on its single straight-line path by a certain marker read,
%% so `xa-be-x64-dead-mv-clear` could drop none of them and its CFG solve can be skipped.
xa_be_x64_mv_all_live_p(Xs, SvM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(begin
            Ins = al_car(Xs),
            ((al_car(Ins) =:= 150) andalso (al_nth(1, Ins) =:= 224) andalso (al_nth(2, Ins) =:= 0))
        end) of
            true -> case al_truthy(xa_be_x64_mv_scan_live_p(al_cdr(Xs), SvM)) of
                true -> xa_be_x64_mv_all_live_p(al_cdr(Xs), SvM);
                false -> nil
            end;
            false -> xa_be_x64_mv_all_live_p(al_cdr(Xs), SvM)
        end
    end.

%% True when the backward marker liveness `live-in-m` leaves some `(150 224 0)` clear of a block dead, i.e. exactly when
%% `xa-be-x64-mv-emit-blks` would drop an instruction (the same transfer as `xa-be-x64-mv-rw-blk`, without rebuilding).
xa_be_x64_mv_any_dead_p(Blks, I, Nb, LblToBid, LiveInM, SvM) ->
    case (I < 0) of
        true -> nil;
        false ->
            Blk = al_at(Blks, I),
            FtIn = case al_truthy(al_at(Blk, 3)) of
                true ->
                    ((al_wrap((I + 1)) < Nb) andalso (not al_null(maps:get(al_wrap((I + 1)), LiveInM, nil))));
                false -> nil
            end,
            case al_truthy(xa_be_x64_mv_dead_in_blk_p(al_at(Blk, 2), FtIn, LblToBid, LiveInM, SvM)) of
                true -> true;
                false -> xa_be_x64_mv_any_dead_p(Blks, al_wrap((I - 1)), Nb, LblToBid, LiveInM, SvM)
            end
    end.

%% True when walking one block's reversed instructions backwards from liveness `live` meets a clear while dead.
xa_be_x64_mv_dead_in_blk_p(RevInsts, Live, LblToBid, LiveInM, SvM) ->
    case (RevInsts =:= nil orelse RevInsts =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Ins = al_car(RevInsts),
            ((not al_truthy(Live)) andalso
                (al_car(Ins) =:= 150) andalso
                (al_nth(1, Ins) =:= 224) andalso
                (al_nth(2, Ins) =:= 0))
        end) of
            true -> true;
            false -> xa_be_x64_mv_dead_in_blk_p(
                al_cdr(RevInsts),
                xa_be_x64_mv_step(al_car(RevInsts), Live, LblToBid, LiveInM, SvM),
                LblToBid,
                LiveInM,
                SvM
            )
        end
    end.

%% Eliminate dead `(150 224 0)` (`mov gs:[224], 0`) MV-marker clears in framed, catch-free functions whenever every
%% path overwrites `gs:[224]` before any MV read, runtime/indirect call, tailcall, or return. Returns `ir` itself when no
%% clear can go (every clear provably read on its straight-line path, or none dead after the CFG solve).
xa_be_x64_dead_mv_clear(Ir, Fr, SvM) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse
        al_truthy(xa_be_x64_fr_frameless_p(Fr)) orelse
        (not al_truthy(xa_be_x64_mv_prescan(Ir, 0))) orelse
        al_truthy(xa_be_x64_mv_all_live_p(Ir, SvM))) of
        true -> Ir;
        false ->
            Sp = xa_be_x64_lv_split(Ir, nil, nil, 0, nil, nil, nil, nil, nil, #{}),
            BlksRaw = al_nth(0, Sp),
            LblToBid = al_nth(1, Sp),
            case (BlksRaw =:= nil orelse BlksRaw =:= []) of
                true -> Ir;
                false ->
                    Blks = xa_air_list_to_vec(BlksRaw),
                    Nb = al_len(Blks),
                    Last = al_wrap((Nb - 1)),
                    Deps = xa_be_x64_mv_deps_vec(Blks, Last, Nb, LblToBid, SvM, nil),
                    LiveInM = xa_be_x64_mv_solve(Deps, Last, Last, #{}, 0, nil),
                    case ((LiveInM =:= nil orelse LiveInM =:= []) orelse
                        (not al_truthy(xa_be_x64_mv_any_dead_p(Blks, Last, Nb, LblToBid, LiveInM, SvM)))) of
                        true -> Ir;
                        false -> xa_be_x64_mv_emit_blks(Blks, Last, Nb, LblToBid, LiveInM, SvM, nil)
                    end
            end
    end.

%% Run the full x86-64 peephole pipeline with explicit `mv-ret-p` multi-return liveness seeding: exact jump-table label
%% seeding, forward-edge/cold-stub merges, 17-bit GPR+flag liveness with module `sv-m`, stub hoisting, runtime tail calls,
%% dead MV-marker clear, scalar XMM peepholes and dead slot-store removal.
xa_be_x64_peephole_sv_ex(IrList, Fr, HasJtblP, HasFpGetP, CmodIn, CmodOut, ColdFirst, CallArityM, SvM, MvRetP) ->
    case (IrList =:= nil orelse IrList =:= []) of
        true -> IrList;
        false ->
            Ref0 = case (al_truthy(HasJtblP) andalso (not (CmodOut =:= nil orelse CmodOut =:= []))) of
                true ->
                    xa_be_x64_peep_collect_data_lbls(
                        xa_cmod_xcmdata(CmodOut),
                        case (CmodIn =:= nil orelse CmodIn =:= []) of
                            true -> nil;
                            false -> xa_cmod_xcmdata(CmodIn)
                        end,
                        #{}
                    );
                false -> #{}
            end,
            Li = xa_be_x64_peep_label_info_r2(IrList, Ref0, #{}, #{}, Ref0, #{}, nil),
            RefM = al_cons(al_nth(0, Li), al_nth(1, Li)),
            CfgM = al_vec([al_nth(2, Li), al_nth(3, Li), Ref0, SvM, HasJtblP]),
            SafeSlotMin = case al_truthy(HasFpGetP) of
                true -> 0;
                false -> case (xa_be_x64_fr_alloca_base(Fr) < 0) of
                    true -> xa_be_x64_fr_tmp3(Fr);
                    false -> -1000000000
                end
            end,
            Ir0 = xa_be_x64_fwd_const_slots(IrList, al_car(RefM), Fr, SafeSlotMin, HasFpGetP),
            P1 = xa_be_x64_peep_run_ex(Ir0, RefM, SafeSlotMin, nil, nil, nil, nil, nil, nil, CfgM, #{}, nil),
            Pre = xa_be_x64_ll_prescan(P1, 2, nil, #{}),
            Lc = case al_truthy(al_nth(1, Pre)) of
                true -> xa_be_x64_lea_cse(P1, al_car(RefM), nil, nil);
                false -> P1
            end,
            Rot = xa_be_x64_loop_layout(Lc, al_car(RefM), ColdFirst, al_nth(0, Pre), al_nth(2, Pre)),
            Ref2 = xa_be_x64_collect_ref_lbls(al_car(Rot), Ref0),
            P2 = xa_be_x64_liveness_opt_r3(
                al_car(Rot),
                Ref2,
                ColdFirst,
                CallArityM,
                case al_truthy(HasFpGetP) of
                    true -> nil;
                    false -> SafeSlotMin
                end,
                MvRetP
            ),
            P2o = xa_be_x64_ovf_undo(P2, CallArityM, MvRetP),
            P3 = xa_be_x64_post_lv_br_clean(P2o, Ref0, ColdFirst, xa_be_x64_fr_counted_p(Fr)),
            P3h = xa_be_x64_steady_peep(P3, Fr, HasFpGetP, CallArityM, SafeSlotMin, CmodOut),
            P4 = xa_be_x64_dead_mv_clear(P3h, Fr, SvM),
            P4x = xa_be_x64_fwd_imm_ovf_stores(xa_be_x64_xs_peep(P4, Fr, HasFpGetP, SafeSlotMin), SafeSlotMin),
            P4n = xa_be_x64_drop_noop_tmpsave(P4x, Fr, SafeSlotMin, HasFpGetP),
            xa_be_x64_dead_slot_stores(P4n, Fr, SafeSlotMin, HasFpGetP)
    end.

%% Backwards-compatible 9-argument peephole entry point (`mv-ret-p` inferred from TC ops only).
xa_be_x64_peephole_sv(IrList, Fr, HasJtblP, HasFpGetP, CmodIn, CmodOut, ColdFirst, CallArityM, SvM) ->
    xa_be_x64_peephole_sv_ex(
        IrList,
        Fr,
        HasJtblP,
        HasFpGetP,
        CmodIn,
        CmodOut,
        ColdFirst,
        CallArityM,
        SvM,
        nil
    ).

%% Backwards-compatible 8-argument peephole entry point without module-wide `sv-m`.
xa_be_x64_peephole_ex(IrList, Fr, HasJtblP, HasFpGetP, CmodIn, CmodOut, ColdFirst, CallArityM) ->
    xa_be_x64_peephole_sv(IrList, Fr, HasJtblP, HasFpGetP, CmodIn, CmodOut, ColdFirst, CallArityM, nil).

%% Run the x86 peephole with label and frame-slot facts gathered for this function.
xa_be_x64_peephole(IrList, Fr, HasJtblP, HasFpGetP) ->
    xa_be_x64_peephole_ex(IrList, Fr, HasJtblP, HasFpGetP, nil, nil, nil, nil).

%% Check whether any instruction in `ir` addresses `[rbp + disp]` with `disp < limit` (O(1) jump-table dispatch).
xa_be_x64_ins_rbp_below_p(Ins, Limit) ->
    case (not (is_list(Ins) andalso Ins =/= [])) of
        true -> nil;
        false ->
            case al_car(Ins) of
                AlCase_1 when AlCase_1 =:= 2; AlCase_1 =:= 14; AlCase_1 =:= 38; AlCase_1 =:= 81; AlCase_1 =:= 95; AlCase_1 =:= 97; AlCase_1 =:= 106; AlCase_1 =:= 111; AlCase_1 =:= 114; AlCase_1 =:= 121; AlCase_1 =:= 126; AlCase_1 =:= 127; AlCase_1 =:= 134; AlCase_1 =:= 135; AlCase_1 =:= 143; AlCase_1 =:= 245; AlCase_1 =:= 261; AlCase_1 =:= 171 -> ((al_nth(2, Ins) =:= 5) andalso is_number(al_nth(3, Ins)) andalso (al_nth(3, Ins) < Limit));
                AlCase_2 when AlCase_2 =:= 3; AlCase_2 =:= 39; AlCase_2 =:= 72; AlCase_2 =:= 73; AlCase_2 =:= 74; AlCase_2 =:= 96; AlCase_2 =:= 98; AlCase_2 =:= 107; AlCase_2 =:= 115; AlCase_2 =:= 122; AlCase_2 =:= 128; AlCase_2 =:= 136; AlCase_2 =:= 142; AlCase_2 =:= 144; AlCase_2 =:= 151 -> ((al_nth(1, Ins) =:= 5) andalso is_number(al_nth(2, Ins)) andalso (al_nth(2, Ins) < Limit));
                AlCase_3 when AlCase_3 =:= 148; AlCase_3 =:= 40; AlCase_3 =:= 42; AlCase_3 =:= 44; AlCase_3 =:= 187; AlCase_3 =:= 196; AlCase_3 =:= 197; AlCase_3 =:= 210; AlCase_3 =:= 120; AlCase_3 =:= 246; AlCase_3 =:= 247 -> ((al_nth(2, Ins) =:= 5) orelse (al_nth(3, Ins) =:= 5));
                AlCase_4 when AlCase_4 =:= 41; AlCase_4 =:= 43; AlCase_4 =:= 45; AlCase_4 =:= 188; AlCase_4 =:= 190; AlCase_4 =:= 211; AlCase_4 =:= 248 -> ((al_nth(1, Ins) =:= 5) orelse (al_nth(2, Ins) =:= 5));
                _ -> nil
            end
    end.

%% Return true if any instruction in an x86-64 IR list accesses `[rbp + disp]` below `limit`.
xa_be_x64_ir_uses_rbp_below_p(Ir, Limit) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_ins_rbp_below_p(al_car(Ir), Limit)) of
            true -> true;
            false -> xa_be_x64_ir_uses_rbp_below_p(al_cdr(Ir), Limit)
        end
    end.

%% Rewrite (or drop when 0) the prologue `sub rsp, old-sub` instruction before the first body block label.
xa_be_x64_patch_prologue_sub(Xs, OldSub, NewSub, SeenPro, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (al_truthy(SeenPro) andalso
                (Op =:= 12) andalso
                (al_nth(1, Ins) =:= 4) andalso
                (al_nth(2, Ins) =:= OldSub)) of
                true -> case (NewSub > 0) of
                    true -> xa_rev_prepend(Acc, al_cons([12, 4, NewSub], al_cdr(Xs)));
                    false -> xa_rev_prepend(Acc, al_cdr(Xs))
                end;
                false -> case (al_truthy(SeenPro) andalso (Op =:= 0)) of
                    true -> xa_rev_prepend(Acc, Xs);
                    false -> xa_be_x64_patch_prologue_sub(
                        al_cdr(Xs),
                        OldSub,
                        NewSub,
                        case SeenPro of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                ((Op =:= 1) andalso (al_nth(1, Ins) =:= 5) andalso (al_nth(2, Ins) =:= 4))
                        end,
                        al_cons(Ins, Acc)
                    )
                end
            end
    end.

%% Shrink a framed function's prologue `sub rsp` when scratch slots below `pos-after-prof` were never referenced.
xa_be_x64_trim_frame(IrList, Fr) ->
    PosProf = xa_be_x64_fr_pos_after_prof(Fr),
    TopUsed = xa_be_x64_fr_top_used(Fr),
    case (al_truthy(xa_be_x64_fr_frameless_p(Fr)) orelse
        (xa_be_x64_fr_alloca_base(Fr) < 0) orelse
        (xa_be_x64_fr_tier2_out_bytes(Fr) > 0) orelse
        (PosProf =:= nil orelse PosProf =:= []) orelse
        (TopUsed =:= nil orelse TopUsed =:= [])) of
        true -> IrList;
        false ->
            OldRawSub = xa_be_x64_fr_raw_sub(Fr),
            NewTot = xa_be_x64_align_up(PosProf, 16),
            NewRawSub = al_wrap((NewTot - TopUsed)),
            case ((NewRawSub >= 0) andalso
                (NewRawSub < OldRawSub) andalso
                (not al_truthy(xa_be_x64_ir_uses_rbp_below_p(IrList, al_wrap((0 - PosProf)))))) of
                true -> xa_be_x64_patch_prologue_sub(IrList, OldRawSub, NewRawSub, nil, nil);
                false -> IrList
            end
    end.

%% Build `(list cs-pairs cs-off-m cs-mask)` from `saved-raw-offs` (`((reg-name . off) ...)`).
xa_be_x64_rcs_build_saved(RawOffs, Pairs, OffM, Mask) ->
    case (RawOffs =:= nil orelse RawOffs =:= []) of
        true -> [lists:reverse(Pairs), OffM, Mask];
        false ->
            P = al_car(RawOffs),
            Gid = xa_be_x64_gpr_id(al_car(P)),
            Off = al_cdr(P),
            xa_be_x64_rcs_build_saved(
                al_cdr(RawOffs),
                al_cons(al_cons(Gid, Off), Pairs),
                al_put(OffM, Off, Gid),
                (Mask bor al_wrap((1 bsl (Gid band 63))))
            )
    end.

%% Verify every reference to a saved-callee slot `[rbp+off]` is strictly its canonical save/restore and check for
%% disqualifying instructions (`lea [rbp-...]`, `syscall`, `cpuid`, `xgetbv`, `jmp-r`); returns `(cons ok-p has-call-p)`.
xa_be_x64_rcs_check(Xs, CsOffM, HasCall) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, HasCall);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case Op of
                AlCase_1 when AlCase_1 =:= 53; AlCase_1 =:= 60; AlCase_1 =:= 103; AlCase_1 =:= 104; AlCase_1 =:= 227; AlCase_1 =:= 228; AlCase_1 =:= 229; AlCase_1 =:= 230; AlCase_1 =:= 231; AlCase_1 =:= 232; AlCase_1 =:= 233; AlCase_1 =:= 234; AlCase_1 =:= 235; AlCase_1 =:= 236; AlCase_1 =:= 237 -> [nil];
                AlCase_2 when AlCase_2 =:= 9; AlCase_2 =:= 59 -> xa_be_x64_rcs_check(al_cdr(Xs), CsOffM, true);
                3 -> case ((al_nth(1, Ins) =:= 5) andalso maps:is_key(al_nth(2, Ins), CsOffM)) of
                    true ->
                        case (al_nth(3, Ins) =:= maps:get(al_nth(2, Ins), CsOffM, nil)) of
                            true -> xa_be_x64_rcs_check(al_cdr(Xs), CsOffM, HasCall);
                            false -> [nil]
                        end;
                    false -> xa_be_x64_rcs_check(al_cdr(Xs), CsOffM, HasCall)
                end;
                2 -> case ((al_nth(2, Ins) =:= 5) andalso maps:is_key(al_nth(3, Ins), CsOffM)) of
                    true ->
                        case (al_nth(1, Ins) =:= maps:get(al_nth(3, Ins), CsOffM, nil)) of
                            true -> xa_be_x64_rcs_check(al_cdr(Xs), CsOffM, HasCall);
                            false -> [nil]
                        end;
                    false -> xa_be_x64_rcs_check(al_cdr(Xs), CsOffM, HasCall)
                end;
                AlCase_3 when AlCase_3 =:= 14; AlCase_3 =:= 148 -> case ((al_nth(2, Ins) =:= 5) andalso
                    (case (Op =:= 14) of
                        true -> al_nth(3, Ins);
                        false -> al_nth(5, Ins)
                    end < 0)) of
                    true -> [nil];
                    false -> xa_be_x64_rcs_check(al_cdr(Xs), CsOffM, HasCall)
                end;
                AlCase_4 when AlCase_4 =:= 38; AlCase_4 =:= 135; AlCase_4 =:= 143; AlCase_4 =:= 245; AlCase_4 =:= 261 -> case ((al_nth(2, Ins) =:= 5) andalso maps:is_key(al_nth(3, Ins), CsOffM)) of
                    true -> [nil];
                    false -> xa_be_x64_rcs_check(al_cdr(Xs), CsOffM, HasCall)
                end;
                AlCase_5 when AlCase_5 =:= 39; AlCase_5 =:= 136; AlCase_5 =:= 142; AlCase_5 =:= 144 -> case ((al_nth(1, Ins) =:= 5) andalso maps:is_key(al_nth(2, Ins), CsOffM)) of
                    true -> [nil];
                    false -> xa_be_x64_rcs_check(al_cdr(Xs), CsOffM, HasCall)
                end;
                AlCase_6 when AlCase_6 =:= 40; AlCase_6 =:= 42; AlCase_6 =:= 44; AlCase_6 =:= 187; AlCase_6 =:= 196; AlCase_6 =:= 197; AlCase_6 =:= 120; AlCase_6 =:= 246; AlCase_6 =:= 247 -> case (al_nth(2, Ins) =:= 5) of
                    true -> [nil];
                    false -> xa_be_x64_rcs_check(al_cdr(Xs), CsOffM, HasCall)
                end;
                AlCase_7 when AlCase_7 =:= 41; AlCase_7 =:= 43; AlCase_7 =:= 45; AlCase_7 =:= 188; AlCase_7 =:= 190; AlCase_7 =:= 248; AlCase_7 =:= 72; AlCase_7 =:= 73; AlCase_7 =:= 74 -> case (al_nth(1, Ins) =:= 5) of
                    true -> [nil];
                    false -> xa_be_x64_rcs_check(al_cdr(Xs), CsOffM, HasCall)
                end;
                210 -> case ((al_nth(2, Ins) =:= 5) orelse (al_nth(3, Ins) =:= 5)) of
                    true -> [nil];
                    false -> xa_be_x64_rcs_check(al_cdr(Xs), CsOffM, HasCall)
                end;
                211 -> case ((al_nth(1, Ins) =:= 5) orelse (al_nth(2, Ins) =:= 5)) of
                    true -> [nil];
                    false -> xa_be_x64_rcs_check(al_cdr(Xs), CsOffM, HasCall)
                end;
                _ -> xa_be_x64_rcs_check(al_cdr(Xs), CsOffM, HasCall)
            end
    end.

%% Strip canonical callee-saved saves/restores for slots in `off-m` from IR (used for interference analysis).
xa_be_x64_rcs_mask_sr(Xs, OffM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (((Op =:= 3) andalso (al_nth(1, Ins) =:= 5) andalso maps:is_key(al_nth(2, Ins), OffM)) orelse
                ((Op =:= 2) andalso (al_nth(2, Ins) =:= 5) andalso maps:is_key(al_nth(3, Ins), OffM))) of
                true -> xa_be_x64_rcs_mask_sr(al_cdr(Xs), OffM, Acc);
                false -> xa_be_x64_rcs_mask_sr(al_cdr(Xs), OffM, al_cons(Ins, Acc))
            end
    end.

%% Return the 16-bit mask of GPRs written or implicitly clobbered by `ins` (65535 on unmodeled ops).
%% Local jumps `(7|8 lbl)` with `lbl` in `lbl-to-bid` clobber nothing; external tailcalls clobber caller-saved regs.
xa_be_x64_rcs_def_mask(Ins, LblToBid) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 3; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 10; AlCase_1 =:= 13; AlCase_1 =:= 17; AlCase_1 =:= 18; AlCase_1 =:= 20; AlCase_1 =:= 21; AlCase_1 =:= 22; AlCase_1 =:= 28; AlCase_1 =:= 263; AlCase_1 =:= 39; AlCase_1 =:= 41; AlCase_1 =:= 43; AlCase_1 =:= 45; AlCase_1 =:= 188; AlCase_1 =:= 190; AlCase_1 =:= 248; AlCase_1 =:= 51; AlCase_1 =:= 191; AlCase_1 =:= 71; AlCase_1 =:= 75; AlCase_1 =:= 186; AlCase_1 =:= 79; AlCase_1 =:= 81; AlCase_1 =:= 82; AlCase_1 =:= 83; AlCase_1 =:= 85; AlCase_1 =:= 86; AlCase_1 =:= 87; AlCase_1 =:= 88; AlCase_1 =:= 89; AlCase_1 =:= 90; AlCase_1 =:= 91; AlCase_1 =:= 92; AlCase_1 =:= 94; AlCase_1 =:= 95; AlCase_1 =:= 96; AlCase_1 =:= 97; AlCase_1 =:= 98; AlCase_1 =:= 99; AlCase_1 =:= 100; AlCase_1 =:= 101; AlCase_1 =:= 102; AlCase_1 =:= 105; AlCase_1 =:= 106; AlCase_1 =:= 107; AlCase_1 =:= 108; AlCase_1 =:= 109; AlCase_1 =:= 110; AlCase_1 =:= 111; AlCase_1 =:= 112; AlCase_1 =:= 113; AlCase_1 =:= 114; AlCase_1 =:= 115; AlCase_1 =:= 116; AlCase_1 =:= 117; AlCase_1 =:= 118; AlCase_1 =:= 119; AlCase_1 =:= 121; AlCase_1 =:= 122; AlCase_1 =:= 123; AlCase_1 =:= 124; AlCase_1 =:= 125; AlCase_1 =:= 126; AlCase_1 =:= 127; AlCase_1 =:= 128; AlCase_1 =:= 129; AlCase_1 =:= 130; AlCase_1 =:= 131; AlCase_1 =:= 133; AlCase_1 =:= 134; AlCase_1 =:= 136; AlCase_1 =:= 142; AlCase_1 =:= 144; AlCase_1 =:= 150; AlCase_1 =:= 151; AlCase_1 =:= 152; AlCase_1 =:= 153; AlCase_1 =:= 154; AlCase_1 =:= 155; AlCase_1 =:= 156; AlCase_1 =:= 157; AlCase_1 =:= 158; AlCase_1 =:= 159; AlCase_1 =:= 160; AlCase_1 =:= 161; AlCase_1 =:= 162; AlCase_1 =:= 164; AlCase_1 =:= 165; AlCase_1 =:= 166; AlCase_1 =:= 167; AlCase_1 =:= 168; AlCase_1 =:= 169; AlCase_1 =:= 170; AlCase_1 =:= 171; AlCase_1 =:= 172; AlCase_1 =:= 173; AlCase_1 =:= 174; AlCase_1 =:= 175; AlCase_1 =:= 176; AlCase_1 =:= 179; AlCase_1 =:= 180; AlCase_1 =:= 181; AlCase_1 =:= 184; AlCase_1 =:= 185; AlCase_1 =:= 192; AlCase_1 =:= 193; AlCase_1 =:= 194; AlCase_1 =:= 195; AlCase_1 =:= 196; AlCase_1 =:= 197; AlCase_1 =:= 198; AlCase_1 =:= 199; AlCase_1 =:= 200; AlCase_1 =:= 201; AlCase_1 =:= 202; AlCase_1 =:= 203; AlCase_1 =:= 204; AlCase_1 =:= 205; AlCase_1 =:= 206; AlCase_1 =:= 208; AlCase_1 =:= 209; AlCase_1 =:= 210; AlCase_1 =:= 211; AlCase_1 =:= 212; AlCase_1 =:= 213; AlCase_1 =:= 214; AlCase_1 =:= 215; AlCase_1 =:= 216; AlCase_1 =:= 217; AlCase_1 =:= 218; AlCase_1 =:= 219; AlCase_1 =:= 220; AlCase_1 =:= 221; AlCase_1 =:= 222; AlCase_1 =:= 223; AlCase_1 =:= 224; AlCase_1 =:= 225; AlCase_1 =:= 226; AlCase_1 =:= 262; AlCase_1 =:= 264; AlCase_1 =:= 265 -> 0;
        AlCase_2 when AlCase_2 =:= 7; AlCase_2 =:= 8 -> case ((not (LblToBid =:= nil orelse LblToBid =:= [])) andalso
            (not al_null(maps:get(al_nth(1, Ins), LblToBid, nil)))) of
            true -> 0;
            false -> 4039
        end;
        AlCase_3 when AlCase_3 =:= 9; AlCase_3 =:= 59 -> 4039;
        AlCase_4 when AlCase_4 =:= 1; AlCase_4 =:= 2; AlCase_4 =:= 4; AlCase_4 =:= 11; AlCase_4 =:= 12; AlCase_4 =:= 14; AlCase_4 =:= 15; AlCase_4 =:= 16; AlCase_4 =:= 19; AlCase_4 =:= 23; AlCase_4 =:= 24; AlCase_4 =:= 25; AlCase_4 =:= 26; AlCase_4 =:= 27; AlCase_4 =:= 29; AlCase_4 =:= 30; AlCase_4 =:= 31; AlCase_4 =:= 32; AlCase_4 =:= 33; AlCase_4 =:= 34; AlCase_4 =:= 35; AlCase_4 =:= 36; AlCase_4 =:= 37; AlCase_4 =:= 38; AlCase_4 =:= 40; AlCase_4 =:= 42; AlCase_4 =:= 44; AlCase_4 =:= 187; AlCase_4 =:= 245; AlCase_4 =:= 246; AlCase_4 =:= 247; AlCase_4 =:= 56; AlCase_4 =:= 61; AlCase_4 =:= 62; AlCase_4 =:= 69; AlCase_4 =:= 70; AlCase_4 =:= 77; AlCase_4 =:= 78; AlCase_4 =:= 189; AlCase_4 =:= 80; AlCase_4 =:= 84; AlCase_4 =:= 93; AlCase_4 =:= 120; AlCase_4 =:= 132; AlCase_4 =:= 135; AlCase_4 =:= 137; AlCase_4 =:= 183; AlCase_4 =:= 138; AlCase_4 =:= 207; AlCase_4 =:= 139; AlCase_4 =:= 141; AlCase_4 =:= 143; AlCase_4 =:= 148; AlCase_4 =:= 163; AlCase_4 =:= 261 -> al_wrap((1 bsl (al_nth(1, Ins) band 63)));
        AlCase_5 when AlCase_5 =:= 76; AlCase_5 =:= 140; AlCase_5 =:= 145 -> al_wrap((1 bsl (al_nth(2, Ins) band 63)));
        AlCase_6 when AlCase_6 =:= 72; AlCase_6 =:= 73 -> al_wrap((1 bsl (al_nth(3, Ins) band 63)));
        74 -> 1;
        52 -> 4;
        AlCase_7 when AlCase_7 =:= 54; AlCase_7 =:= 55 -> 194;
        AlCase_8 when AlCase_8 =:= 243; AlCase_8 =:= 244 -> 131;
        AlCase_9 when AlCase_9 =:= 57; AlCase_9 =:= 58; AlCase_9 =:= 67 -> (2 bor al_wrap((1 bsl (al_nth(1, Ins) band 63))));
        AlCase_10 when AlCase_10 =:= 63; AlCase_10 =:= 64; AlCase_10 =:= 65; AlCase_10 =:= 66; AlCase_10 =:= 238; AlCase_10 =:= 68 -> 5;
        _ -> 65535
    end.

%% Update interference bitmasks for every callee-saved GPR in `cs-list` at one instruction with `def-m`, `live`, `nlive`.
xa_be_x64_rcs_upd_interf(CsList, DefM, Live, Nlive, Interf) ->
    case (CsList =:= nil orelse CsList =:= []) of
        true -> Interf;
        false ->
            Cs = al_car(al_car(CsList)),
            Csb = al_wrap((1 bsl (Cs band 63))),
            Touch = ((not ((DefM band Csb) =:= 0)) orelse
                (not ((Live band Csb) =:= 0)) orelse
                (not ((Nlive band Csb) =:= 0))),
            xa_be_x64_rcs_upd_interf(
                al_cdr(CsList),
                DefM,
                Live,
                Nlive,
                case al_truthy(Touch) of
                    true ->
                        Cur = maps:get(Cs, Interf, nil),
                        al_put(Interf, Cs, (case (Cur =:= nil orelse Cur =:= []) of
                    true -> 0;
                    false -> Cur
                end bor ((DefM bor (Live bor Nlive)) band 65535)));
                    false -> Interf
                end
            )
    end.

%% Walk one block's reversed instructions backward accumulating exact GPR interference for `cs-list`.
xa_be_x64_rcs_interf_blk(RevInsts, Live, CsList, LblToBid, LiveInM, CallArityM, RetMask, Interf) ->
    case (RevInsts =:= nil orelse RevInsts =:= []) of
        true -> Interf;
        false ->
            Ins = al_car(RevInsts),
            Rem = al_cdr(RevInsts),
            case ((al_car(Ins) =:= 141) andalso
                (is_list(Rem) andalso Rem =/= []) andalso
                (al_car(al_car(Rem)) =:= 140) andalso
                (al_nth(2, al_car(Rem)) =:= al_nth(1, Ins))) of
                true ->
                    R = al_nth(1, Ins),
                    Db = al_wrap((1 bsl (R band 63))),
                    Nlive = ((Live band (131071 bxor Db)) bor 65536),
                    I1 = xa_be_x64_rcs_upd_interf(CsList, Db, Live, Nlive, Interf),
                    xa_be_x64_rcs_interf_blk(al_cdr(Rem), Nlive, CsList, LblToBid, LiveInM, CallArityM, RetMask, I1);
                false ->
                    Nlive_1 = xa_be_x64_lv_step(Ins, Live, LblToBid, LiveInM, CallArityM, RetMask),
                    DefM = xa_be_x64_rcs_def_mask(Ins, LblToBid),
                    I1_1 = xa_be_x64_rcs_upd_interf(CsList, DefM, Live, Nlive_1, Interf),
                    xa_be_x64_rcs_interf_blk(Rem, Nlive_1, CsList, LblToBid, LiveInM, CallArityM, RetMask, I1_1)
            end
    end.

%% Accumulate exact GPR interference across all blocks `0..nb-1`.
xa_be_x64_rcs_interf_blks(Blks, I, Nb, CsList, LblToBid, LiveInM, CallArityM, RetMask, Interf) ->
    case (I >= Nb) of
        true -> Interf;
        false ->
            Blk = al_at(Blks, I),
            FtP = al_at(Blk, 3),
            FtRaw = case (al_truthy(FtP) andalso (al_wrap((I + 1)) < Nb)) of
                true -> xa_be_x64_lv_get(LiveInM, al_wrap((I + 1)));
                false -> nil
            end,
            LiveOut = case (FtRaw =:= nil orelse FtRaw =:= []) of
                true -> 0;
                false -> FtRaw
            end,
            I1 = xa_be_x64_rcs_interf_blk(
                al_at(Blk, 2),
                LiveOut,
                CsList,
                LblToBid,
                LiveInM,
                CallArityM,
                RetMask,
                Interf
            ),
            xa_be_x64_rcs_interf_blks(
                Blks,
                al_wrap((I + 1)),
                Nb,
                CsList,
                LblToBid,
                LiveInM,
                CallArityM,
                RetMask,
                I1
            )
    end.

%% Greedily assign free caller-saved GPRs from `(10 0 1 2 6 7 8 9)` to non-interfering callee-saved GPRs in `cs-list`.
xa_be_x64_rcs_assign(CsList, Interf, UsedT, RemapM, DropOffM) ->
    case (CsList =:= nil orelse CsList =:= []) of
        true -> al_cons(RemapM, DropOffM);
        false ->
            P = al_car(CsList),
            Cs = al_car(P),
            Off = al_cdr(P),
            Im0 = maps:get(Cs, Interf, nil),
            Im = (case (Im0 =:= nil orelse Im0 =:= []) of
    true -> 0;
    false -> Im0
end bor UsedT),
            TReg = xa_be_x64_lv_pick_free_sc(-1, Im, [10, 0, 1, 2, 6, 7, 8, 9]),
            case (TReg < 0) of
                true -> xa_be_x64_rcs_assign(al_cdr(CsList), Interf, UsedT, RemapM, DropOffM);
                false ->
                    xa_be_x64_rcs_assign(
                        al_cdr(CsList),
                        Interf,
                        (UsedT bor al_wrap((1 bsl (TReg band 63)))),
                        al_put(RemapM, Cs, TReg),
                        al_put(DropOffM, Off, Cs)
                    )
            end
    end.

%% Lookup remapped GPR id for `r` in `remap-m`, returning `r` when unmapped.
xa_be_x64_rcs_r(R, RemapM) ->
    H = maps:get(R, RemapM, nil),
    case (H =:= nil orelse H =:= []) of
        true -> R;
        false -> H
    end.

%% Substitute all GPR operands of `ins` according to `remap-m` (returns `'drop` on self-move `(1 r r)`).
xa_be_x64_rcs_subst_ins(Ins, RemapM) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 9; AlCase_1 =:= 20; AlCase_1 =:= 21; AlCase_1 =:= 46; AlCase_1 =:= 47; AlCase_1 =:= 48; AlCase_1 =:= 49; AlCase_1 =:= 50; AlCase_1 =:= 51; AlCase_1 =:= 191; AlCase_1 =:= 52; AlCase_1 =:= 53; AlCase_1 =:= 54; AlCase_1 =:= 55; AlCase_1 =:= 243; AlCase_1 =:= 244; AlCase_1 =:= 68; AlCase_1 =:= 75; AlCase_1 =:= 186; AlCase_1 =:= 82; AlCase_1 =:= 83; AlCase_1 =:= 85; AlCase_1 =:= 86; AlCase_1 =:= 87; AlCase_1 =:= 88; AlCase_1 =:= 89; AlCase_1 =:= 90; AlCase_1 =:= 91; AlCase_1 =:= 94; AlCase_1 =:= 99; AlCase_1 =:= 100; AlCase_1 =:= 101; AlCase_1 =:= 102; AlCase_1 =:= 103; AlCase_1 =:= 104; AlCase_1 =:= 105; AlCase_1 =:= 108; AlCase_1 =:= 109; AlCase_1 =:= 110; AlCase_1 =:= 112; AlCase_1 =:= 113; AlCase_1 =:= 116; AlCase_1 =:= 117; AlCase_1 =:= 118; AlCase_1 =:= 119; AlCase_1 =:= 123; AlCase_1 =:= 124; AlCase_1 =:= 125; AlCase_1 =:= 129; AlCase_1 =:= 130; AlCase_1 =:= 131; AlCase_1 =:= 133; AlCase_1 =:= 150; AlCase_1 =:= 152; AlCase_1 =:= 153; AlCase_1 =:= 154; AlCase_1 =:= 155; AlCase_1 =:= 156; AlCase_1 =:= 157; AlCase_1 =:= 158; AlCase_1 =:= 159; AlCase_1 =:= 160; AlCase_1 =:= 161; AlCase_1 =:= 162; AlCase_1 =:= 164; AlCase_1 =:= 165; AlCase_1 =:= 166; AlCase_1 =:= 167; AlCase_1 =:= 168; AlCase_1 =:= 169; AlCase_1 =:= 170; AlCase_1 =:= 172; AlCase_1 =:= 173; AlCase_1 =:= 174; AlCase_1 =:= 175; AlCase_1 =:= 176; AlCase_1 =:= 179; AlCase_1 =:= 180; AlCase_1 =:= 181; AlCase_1 =:= 184; AlCase_1 =:= 185; AlCase_1 =:= 192; AlCase_1 =:= 193; AlCase_1 =:= 194; AlCase_1 =:= 195; AlCase_1 =:= 198; AlCase_1 =:= 199; AlCase_1 =:= 200; AlCase_1 =:= 201; AlCase_1 =:= 202; AlCase_1 =:= 203; AlCase_1 =:= 204; AlCase_1 =:= 205; AlCase_1 =:= 206; AlCase_1 =:= 208; AlCase_1 =:= 209; AlCase_1 =:= 212; AlCase_1 =:= 213; AlCase_1 =:= 214; AlCase_1 =:= 215; AlCase_1 =:= 216; AlCase_1 =:= 217; AlCase_1 =:= 218; AlCase_1 =:= 219; AlCase_1 =:= 220; AlCase_1 =:= 221; AlCase_1 =:= 222; AlCase_1 =:= 223; AlCase_1 =:= 224; AlCase_1 =:= 225; AlCase_1 =:= 226; AlCase_1 =:= 262; AlCase_1 =:= 264; AlCase_1 =:= 265 -> Ins;
        1 -> D = xa_be_x64_rcs_r(al_nth(1, Ins), RemapM),
        S = xa_be_x64_rcs_r(al_nth(2, Ins), RemapM),
        case (D =:= S) of
            true -> drop;
            false -> [1, D, S]
        end;
        AlCase_2 when AlCase_2 =:= 18; AlCase_2 =:= 19; AlCase_2 =:= 57; AlCase_2 =:= 58; AlCase_2 =:= 59; AlCase_2 =:= 60; AlCase_2 =:= 61; AlCase_2 =:= 62; AlCase_2 =:= 63; AlCase_2 =:= 64; AlCase_2 =:= 65; AlCase_2 =:= 66; AlCase_2 =:= 238; AlCase_2 =:= 67; AlCase_2 =:= 138; AlCase_2 =:= 207; AlCase_2 =:= 141 -> [Op, xa_be_x64_rcs_r(al_nth(1, Ins), RemapM)];
        AlCase_3 when AlCase_3 =:= 4; AlCase_3 =:= 10; AlCase_3 =:= 11; AlCase_3 =:= 12; AlCase_3 =:= 13; AlCase_3 =:= 15; AlCase_3 =:= 16; AlCase_3 =:= 31; AlCase_3 =:= 32; AlCase_3 =:= 33; AlCase_3 =:= 34; AlCase_3 =:= 35; AlCase_3 =:= 36; AlCase_3 =:= 70; AlCase_3 =:= 80; AlCase_3 =:= 84; AlCase_3 =:= 93; AlCase_3 =:= 132; AlCase_3 =:= 137; AlCase_3 =:= 183 -> [Op, xa_be_x64_rcs_r(al_nth(1, Ins), RemapM), al_nth(2, Ins)];
        AlCase_4 when AlCase_4 =:= 17; AlCase_4 =:= 71; AlCase_4 =:= 79; AlCase_4 =:= 92 -> [Op, al_nth(1, Ins), xa_be_x64_rcs_r(al_nth(2, Ins), RemapM)];
        AlCase_5 when AlCase_5 =:= 22; AlCase_5 =:= 23; AlCase_5 =:= 24; AlCase_5 =:= 25; AlCase_5 =:= 26; AlCase_5 =:= 27; AlCase_5 =:= 28; AlCase_5 =:= 263; AlCase_5 =:= 29; AlCase_5 =:= 30; AlCase_5 =:= 37; AlCase_5 =:= 56; AlCase_5 =:= 69; AlCase_5 =:= 78; AlCase_5 =:= 189; AlCase_5 =:= 139; AlCase_5 =:= 163 -> [Op, xa_be_x64_rcs_r(al_nth(1, Ins), RemapM), xa_be_x64_rcs_r(al_nth(2, Ins), RemapM)];
        AlCase_6 when AlCase_6 =:= 2; AlCase_6 =:= 14; AlCase_6 =:= 38; AlCase_6 =:= 77; AlCase_6 =:= 135; AlCase_6 =:= 143; AlCase_6 =:= 245; AlCase_6 =:= 261 -> [
            Op,
            xa_be_x64_rcs_r(al_nth(1, Ins), RemapM),
            xa_be_x64_rcs_r(al_nth(2, Ins), RemapM),
            al_nth(3, Ins)
        ];
        AlCase_7 when AlCase_7 =:= 3; AlCase_7 =:= 39; AlCase_7 =:= 72; AlCase_7 =:= 73; AlCase_7 =:= 74; AlCase_7 =:= 136; AlCase_7 =:= 144 -> [
            Op,
            xa_be_x64_rcs_r(al_nth(1, Ins), RemapM),
            al_nth(2, Ins),
            xa_be_x64_rcs_r(al_nth(3, Ins), RemapM)
        ];
        142 -> [142, xa_be_x64_rcs_r(al_nth(1, Ins), RemapM), al_nth(2, Ins), al_nth(3, Ins)];
        76 -> [
            76,
            al_nth(1, Ins),
            xa_be_x64_rcs_r(al_nth(2, Ins), RemapM),
            xa_be_x64_rcs_r(al_nth(3, Ins), RemapM)
        ];
        140 -> [140, al_nth(1, Ins), xa_be_x64_rcs_r(al_nth(2, Ins), RemapM)];
        145 -> [
            145,
            al_nth(1, Ins),
            xa_be_x64_rcs_r(al_nth(2, Ins), RemapM),
            xa_be_x64_rcs_r(al_nth(3, Ins), RemapM)
        ];
        148 -> [
            148,
            xa_be_x64_rcs_r(al_nth(1, Ins), RemapM),
            xa_be_x64_rcs_r(al_nth(2, Ins), RemapM),
            xa_be_x64_rcs_r(al_nth(3, Ins), RemapM),
            al_nth(4, Ins),
            al_nth(5, Ins)
        ];
        AlCase_8 when AlCase_8 =:= 40; AlCase_8 =:= 42; AlCase_8 =:= 44; AlCase_8 =:= 187; AlCase_8 =:= 120; AlCase_8 =:= 246; AlCase_8 =:= 247 -> T4 = al_cdr(al_cdr(al_cdr(al_cdr(Ins)))),
        case (is_list(T4) andalso T4 =/= []) of
            true ->
                [
                    Op,
                    xa_be_x64_rcs_r(al_nth(1, Ins), RemapM),
                    xa_be_x64_rcs_r(al_nth(2, Ins), RemapM),
                    xa_be_x64_rcs_r(al_nth(3, Ins), RemapM),
                    al_car(T4)
                ];
            false ->
                [
                    Op,
                    xa_be_x64_rcs_r(al_nth(1, Ins), RemapM),
                    xa_be_x64_rcs_r(al_nth(2, Ins), RemapM),
                    xa_be_x64_rcs_r(al_nth(3, Ins), RemapM)
                ]
        end;
        AlCase_9 when AlCase_9 =:= 41; AlCase_9 =:= 43; AlCase_9 =:= 45; AlCase_9 =:= 188; AlCase_9 =:= 248 -> T4_1 = al_cdr(al_cdr(al_cdr(al_cdr(Ins)))),
        case (is_list(T4_1) andalso T4_1 =/= []) of
            true ->
                [
                    Op,
                    xa_be_x64_rcs_r(al_nth(1, Ins), RemapM),
                    xa_be_x64_rcs_r(al_nth(2, Ins), RemapM),
                    xa_be_x64_rcs_r(al_nth(3, Ins), RemapM),
                    al_car(T4_1)
                ];
            false ->
                [
                    Op,
                    xa_be_x64_rcs_r(al_nth(1, Ins), RemapM),
                    xa_be_x64_rcs_r(al_nth(2, Ins), RemapM),
                    xa_be_x64_rcs_r(al_nth(3, Ins), RemapM)
                ]
        end;
        AlCase_10 when AlCase_10 =:= 81; AlCase_10 =:= 95; AlCase_10 =:= 97; AlCase_10 =:= 106; AlCase_10 =:= 111; AlCase_10 =:= 114; AlCase_10 =:= 121; AlCase_10 =:= 126; AlCase_10 =:= 127; AlCase_10 =:= 134; AlCase_10 =:= 171 -> [Op, al_nth(1, Ins), xa_be_x64_rcs_r(al_nth(2, Ins), RemapM), al_nth(3, Ins)];
        AlCase_11 when AlCase_11 =:= 196; AlCase_11 =:= 197 -> [
            Op,
            al_nth(1, Ins),
            xa_be_x64_rcs_r(al_nth(2, Ins), RemapM),
            xa_be_x64_rcs_r(al_nth(3, Ins), RemapM),
            al_nth(4, Ins),
            al_nth(5, Ins)
        ];
        210 -> [
            Op,
            al_nth(1, Ins),
            xa_be_x64_rcs_r(al_nth(2, Ins), RemapM),
            xa_be_x64_rcs_r(al_nth(3, Ins), RemapM),
            al_nth(4, Ins),
            al_nth(5, Ins),
            al_nth(6, Ins)
        ];
        211 -> [
            Op,
            xa_be_x64_rcs_r(al_nth(1, Ins), RemapM),
            xa_be_x64_rcs_r(al_nth(2, Ins), RemapM),
            al_nth(3, Ins),
            al_nth(4, Ins),
            al_nth(5, Ins),
            al_nth(6, Ins)
        ];
        AlCase_12 when AlCase_12 =:= 96; AlCase_12 =:= 98; AlCase_12 =:= 107; AlCase_12 =:= 115; AlCase_12 =:= 122; AlCase_12 =:= 128; AlCase_12 =:= 151 -> [Op, xa_be_x64_rcs_r(al_nth(1, Ins), RemapM), al_nth(2, Ins), al_nth(3, Ins)];
        190 -> [
            190,
            xa_be_x64_rcs_r(al_nth(1, Ins), RemapM),
            xa_be_x64_rcs_r(al_nth(2, Ins), RemapM),
            xa_be_x64_rcs_r(al_nth(3, Ins), RemapM),
            al_nth(4, Ins),
            al_nth(5, Ins)
        ];
        _ -> Ins
    end.

%% Rewrite IR applying `remap-m` and dropping saves/restores for slots in `drop-off-m`.
xa_be_x64_rcs_rewrite(Xs, RemapM, DropOffM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (((Op =:= 3) andalso (al_nth(1, Ins) =:= 5) andalso maps:is_key(al_nth(2, Ins), DropOffM)) orelse
                ((Op =:= 2) andalso (al_nth(2, Ins) =:= 5) andalso maps:is_key(al_nth(3, Ins), DropOffM))) of
                true -> xa_be_x64_rcs_rewrite(al_cdr(Xs), RemapM, DropOffM, Acc);
                false ->
                    Rw = xa_be_x64_rcs_subst_ins(Ins, RemapM),
                    xa_be_x64_rcs_rewrite(
                        al_cdr(Xs),
                        RemapM,
                        DropOffM,
                        case (Rw =:= drop) of
                            true -> Acc;
                            false -> al_cons(Rw, Acc)
                        end
                    )
            end
    end.

%% Check whether an uncounted leaf IR list uses `rbp` (5) or `rsp` (4) ONLY in canonical frame setup/teardown
%% and the entry stack guard `(22 4 11)`.
xa_be_x64_rcs_can_strip_frame_p(Xs, SeenPro) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> SeenPro;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((not al_truthy(SeenPro)) andalso al_truthy(xa_be_x64_tier2_in_p(Xs))) of
                true -> nil;
                false -> case (Ins =:= [22, 4, 11]) of
                    true -> xa_be_x64_rcs_can_strip_frame_p(al_cdr(Xs), SeenPro);
                    false -> case ((not al_truthy(SeenPro)) andalso
                        (Ins =:= [18, 5]) andalso
                        al_pairp(al_cdr(Xs)) andalso
                        (al_nth(1, Xs) =:= [1, 5, 4]) andalso
                        al_pairp(al_cdr(al_cdr(Xs))) andalso
                        (al_nth(2, Xs) =:= [20, 0])) of
                        true -> After3 = al_cdr(al_cdr(al_cdr(Xs))),
                        case ((is_list(After3) andalso After3 =/= []) andalso
                            (al_car(al_car(After3)) =:= 12) andalso
                            (al_nth(1, al_car(After3)) =:= 4)) of
                            true -> xa_be_x64_rcs_can_strip_frame_p(al_cdr(After3), true);
                            false -> xa_be_x64_rcs_can_strip_frame_p(After3, true)
                        end;
                        false -> case (al_truthy(SeenPro) andalso
                            (Ins =:= [1, 4, 5]) andalso
                            al_pairp(al_cdr(Xs)) andalso
                            (al_nth(1, Xs) =:= [19, 5])) of
                            true -> xa_be_x64_rcs_can_strip_frame_p(al_cdr(al_cdr(Xs)), true);
                            false -> U = xa_be_x64_lv_sc_rw_mask(Ins, 0),
                            case ((Op =:= 0) orelse
                                (Op =:= 5) orelse
                                (Op =:= 6) orelse
                                (Op =:= 7) orelse
                                (Op =:= 8) orelse
                                (Op =:= 21) orelse
                                (Op =:= 51) orelse
                                (Op =:= 191) orelse
                                (Op =:= 52) orelse
                                (Op =:= 54) orelse
                                (Op =:= 55) orelse
                                (Op =:= 243) orelse
                                (Op =:= 244) orelse
                                (Op =:= 68) orelse
                                (Op =:= 75) orelse
                                (Op =:= 186) orelse
                                (Op =:= 82) orelse
                                (Op =:= 83) orelse
                                (Op =:= 85) orelse
                                (Op =:= 86) orelse
                                (Op =:= 87) orelse
                                (Op =:= 88) orelse
                                (Op =:= 89) orelse
                                (Op =:= 90) orelse
                                (Op =:= 91) orelse
                                (Op =:= 94) orelse
                                (Op =:= 99) orelse
                                (Op =:= 100) orelse
                                (Op =:= 101) orelse
                                (Op =:= 102) orelse
                                (Op =:= 116) orelse
                                (Op =:= 117) orelse
                                (Op =:= 118) orelse
                                (Op =:= 119) orelse
                                (Op =:= 152) orelse
                                (Op =:= 168) orelse
                                (Op =:= 179) orelse
                                (Op =:= 180) orelse
                                (Op =:= 181) orelse
                                (Op =:= 184) orelse
                                (Op =:= 185) orelse
                                (Op =:= 192) orelse
                                (Op =:= 193) orelse
                                (Op =:= 194) orelse
                                (Op =:= 195) orelse
                                ((Op >= 198) andalso (Op =< 206)) orelse
                                (Op =:= 208) orelse
                                (Op =:= 209) orelse
                                ((Op >= 212) andalso (Op =< 226)) orelse
                                (Op =:= 262) orelse
                                (Op =:= 264) orelse
                                (Op =:= 265)) of
                                true -> xa_be_x64_rcs_can_strip_frame_p(al_cdr(Xs), SeenPro);
                                false -> case ((Op =:= 57) orelse
                                    (Op =:= 58) orelse
                                    (Op =:= 63) orelse
                                    (Op =:= 64) orelse
                                    (Op =:= 65) orelse
                                    (Op =:= 66) orelse
                                    (Op =:= 238) orelse
                                    (Op =:= 67) orelse
                                    (Op =:= 80) orelse
                                    (Op =:= 84) orelse
                                    (Op =:= 93) orelse
                                    (Op =:= 96) orelse
                                    (Op =:= 98) orelse
                                    (Op =:= 115) orelse
                                    (Op =:= 137) orelse
                                    (Op =:= 183) orelse
                                    (Op =:= 138) orelse
                                    (Op =:= 207) orelse
                                    (Op =:= 151)) of
                                    true -> case ((al_nth(1, Ins) =:= 4) orelse (al_nth(1, Ins) =:= 5)) of
                                        true -> nil;
                                        false -> xa_be_x64_rcs_can_strip_frame_p(al_cdr(Xs), SeenPro)
                                    end;
                                    false -> case ((Op =:= 79) orelse
                                        (Op =:= 81) orelse
                                        (Op =:= 92) orelse
                                        (Op =:= 95) orelse
                                        (Op =:= 97) orelse
                                        (Op =:= 114)) of
                                        true -> case ((al_nth(2, Ins) =:= 4) orelse (al_nth(2, Ins) =:= 5)) of
                                            true -> nil;
                                            false -> xa_be_x64_rcs_can_strip_frame_p(al_cdr(Xs), SeenPro)
                                        end;
                                        false -> case ((Op =:= 69) orelse (Op =:= 78) orelse (Op =:= 189) orelse (Op =:= 139)) of
                                            true -> case ((al_nth(1, Ins) =:= 4) orelse
                                                (al_nth(1, Ins) =:= 5) orelse
                                                (al_nth(2, Ins) =:= 4) orelse
                                                (al_nth(2, Ins) =:= 5)) of
                                                true -> nil;
                                                false -> xa_be_x64_rcs_can_strip_frame_p(al_cdr(Xs), SeenPro)
                                            end;
                                            false -> case ((U >= 0) andalso ((U band 48) =:= 0)) of
                                                true -> xa_be_x64_rcs_can_strip_frame_p(al_cdr(Xs), SeenPro);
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
    end.

%% Strip canonical uncounted frame setup `(18 5) (1 5 4) (20 0) [(12 4 N)]` and epilogues `(1 4 5) (19 5)`.
xa_be_x64_rcs_strip_frame(Xs, SeenPro, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            case ((not al_truthy(SeenPro)) andalso
                (Ins =:= [18, 5]) andalso
                al_pairp(al_cdr(Xs)) andalso
                (al_nth(1, Xs) =:= [1, 5, 4]) andalso
                al_pairp(al_cdr(al_cdr(Xs))) andalso
                (al_nth(2, Xs) =:= [20, 0])) of
                true -> After3 = al_cdr(al_cdr(al_cdr(Xs))),
                case ((is_list(After3) andalso After3 =/= []) andalso
                    (al_car(al_car(After3)) =:= 12) andalso
                    (al_nth(1, al_car(After3)) =:= 4)) of
                    true -> xa_be_x64_rcs_strip_frame(al_cdr(After3), true, Acc);
                    false -> xa_be_x64_rcs_strip_frame(After3, true, Acc)
                end;
                false -> case (al_truthy(SeenPro) andalso
                    (Ins =:= [1, 4, 5]) andalso
                    al_pairp(al_cdr(Xs)) andalso
                    (al_nth(1, Xs) =:= [19, 5])) of
                    true -> xa_be_x64_rcs_strip_frame(al_cdr(al_cdr(Xs)), true, Acc);
                    false -> xa_be_x64_rcs_strip_frame(al_cdr(Xs), SeenPro, al_cons(Ins, Acc))
                end
            end
    end.

%% Mark any callee-saved GPR unexpectedly live at function entry as non-remappable (65535).
xa_be_x64_rcs_ban_entry_live(CsList, EntryIn, Interf) ->
    case (CsList =:= nil orelse CsList =:= []) of
        true -> Interf;
        false ->
            Cs = al_car(al_car(CsList)),
            xa_be_x64_rcs_ban_entry_live(
                al_cdr(CsList),
                EntryIn,
                case (not ((EntryIn band al_wrap((1 bsl (Cs band 63)))) =:= 0)) of
                    true -> al_put(Interf, Cs, 65535);
                    false -> Interf
                end
            )
    end.

%% Filter `saved-raw-offs` down to entries whose save slot was not dropped by `drop-off-m`.
% local
xa_be_x64_rcs_kept_raw_offs(Pairs, DropOffM, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Pairs),
            xa_be_x64_rcs_kept_raw_offs(
                al_cdr(Pairs),
                DropOffM,
                case maps:is_key(al_cdr(P), DropOffM) of
                    true -> Acc;
                    false -> al_cons(P, Acc)
                end
            )
    end.

%% Replace the uncounted prologue's `(20 old-hdr)` immediately after `(18 5) (1 5 4)` with `(20 new-hdr)`.
% local
xa_be_x64_rcs_patch_hdr(Xs, OldHdr, NewHdr, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((al_car(Xs) =:= [18, 5]) andalso
            al_pairp(al_cdr(Xs)) andalso
            (al_nth(1, Xs) =:= [1, 5, 4]) andalso
            al_pairp(al_cdr(al_cdr(Xs))) andalso
            (al_nth(2, Xs) =:= [20, OldHdr])) of
            true -> xa_rev_prepend([[20, NewHdr] | [[1, 5, 4] | al_cons([18, 5], Acc)]], al_cdr(al_cdr(al_cdr(Xs))));
            false -> xa_be_x64_rcs_patch_hdr(al_cdr(Xs), OldHdr, NewHdr, al_cons(al_car(Xs), Acc))
        end
    end.

%% Post-liveness callee-saved register remapper for uncounted framed functions: uses exact 17-bit interference (with
%% explicit `mv-ret-p` keeping `rdx`/`rcx`/`r8` live at `ret` for `raw-mv` and multi-return `no-tc` functions) to remap
%% callee-saved GPRs into free caller-saved GPRs, drops their saves/restores (updating any no-heap-regs header tag),
%% and recovers a 100% frameless leaf whenever all callee-saved regs, calls, and frame accesses vanish.
xa_be_x64_remap_callee_saved_ex(Ir0, Fr, CloSelfVids, HasFpGetP, CallArityM, MvRetP) ->
    case ((Ir0 =:= nil orelse Ir0 =:= []) orelse
        al_truthy(xa_be_x64_fr_frameless_p(Fr)) orelse
        al_truthy(xa_be_x64_fr_counted_p(Fr)) orelse
        (not al_null(xa_be_x64_fr_prof_fid(Fr))) orelse
        al_truthy(xa_be_x64_fr_has_simd(Fr)) orelse
        (xa_be_x64_fr_alloca_base(Fr) < 0) orelse
        al_truthy(HasFpGetP)) of
        true -> Ir0;
        false -> case al_null(xa_be_x64_fr_saved_raw_offs(Fr)) of
            true -> Ir = xa_be_x64_tc_ovf_leaf_fwd(Ir0),
            case al_truthy(xa_be_x64_rcs_can_strip_frame_p(Ir, nil)) of
                true -> xa_be_x64_rcs_strip_frame(Ir, nil, nil);
                false -> Ir
            end;
            false -> Ir_1 = xa_be_x64_tc_ovf_leaf_fwd(Ir0),
            Sraw = xa_be_x64_fr_saved_raw_offs(Fr),
            Sb = xa_be_x64_rcs_build_saved(Sraw, nil, #{}, 0),
            CsList = al_nth(0, Sb),
            CsOffM = al_nth(1, Sb),
            CsMask = al_nth(2, Sb),
            Chk = xa_be_x64_rcs_check(Ir_1, CsOffM, nil),
            case (not al_truthy(al_car(Chk))) of
                true -> Ir_1;
                false ->
                    HasCall = al_cdr(Chk),
                    IrM = xa_be_x64_rcs_mask_sr(Ir_1, CsOffM, nil),
                    Sp = xa_be_x64_lv_split(IrM, nil, nil, 0, nil, nil, nil, MvRetP, nil, #{}),
                    BlksRaw = al_nth(0, Sp),
                    LblToBid = al_nth(1, Sp),
                    RetMask = (case al_truthy(al_nth(2, Sp)) of
    true -> 61759;
    false -> 61497
end band (131071 bxor CsMask)),
                    case (BlksRaw =:= nil orelse BlksRaw =:= []) of
                        true -> Ir_1;
                        false ->
                            Blks = xa_be_x64_lv_prep_blks(BlksRaw, LblToBid, CallArityM, RetMask, nil),
                            Nb = al_len(Blks),
                            LiveInM = xa_be_x64_lv_solve(Blks, Nb),
                            case (LiveInM =:= nil orelse LiveInM =:= []) of
                                true -> Ir_1;
                                false ->
                                    EntryIn0 = xa_be_x64_lv_get(LiveInM, 0),
                                    EntryIn = (case (EntryIn0 =:= nil orelse EntryIn0 =:= []) of
    true -> 0;
    false -> EntryIn0
end bor case (is_list(CloSelfVids) andalso CloSelfVids =/= []) of
    true -> 1024;
    false -> 0
end),
                                    InitInterf = xa_be_x64_rcs_ban_entry_live(CsList, EntryIn, #{}),
                                    I0 = xa_be_x64_rcs_interf_blks(Blks, 0, Nb, CsList, LblToBid, LiveInM, CallArityM, RetMask, InitInterf),
                                    Asgn = xa_be_x64_rcs_assign(
                                        CsList,
                                        I0,
                                        case (is_list(CloSelfVids) andalso CloSelfVids =/= []) of
                                            true -> 1024;
                                            false -> 0
                                        end,
                                        #{},
                                        #{}
                                    ),
                                    RemapM = al_car(Asgn),
                                    DropOffM = al_cdr(Asgn),
                                    case (al_len(RemapM) =:= 0) of
                                        true -> Ir_1;
                                        false ->
                                            IrRw0 = xa_be_x64_rcs_rewrite(Ir_1, RemapM, DropOffM, nil),
                                            OldHdr = xa_be_x64_nhr_hdr_tag(Sraw),
                                            NewHdr = case (OldHdr =:= 0) of
                                                true -> 0;
                                                false -> xa_be_x64_nhr_hdr_tag(xa_be_x64_rcs_kept_raw_offs(Sraw, DropOffM, nil))
                                            end,
                                            IrRw = case (OldHdr =:= NewHdr) of
                                                true -> IrRw0;
                                                false -> xa_be_x64_rcs_patch_hdr(IrRw0, OldHdr, NewHdr, nil)
                                            end,
                                            case ((not al_truthy(HasCall)) andalso
                                                (al_len(DropOffM) =:= xa_list_len(CsList)) andalso
                                                al_truthy(xa_be_x64_rcs_can_strip_frame_p(IrRw, nil))) of
                                                true -> xa_be_x64_rcs_strip_frame(IrRw, nil, nil);
                                                false -> IrRw
                                            end
                                    end
                            end
                    end
            end
        end
    end.

%% Backwards-compatible 5-argument callee-saved remapper entry point (`mv-ret-p` inferred from TC ops only).
xa_be_x64_remap_callee_saved(Ir, Fr, CloSelfVids, HasFpGetP, CallArityM) ->
    xa_be_x64_remap_callee_saved_ex(Ir, Fr, CloSelfVids, HasFpGetP, CallArityM, nil).

%% Return `(cons rmask wmask)` of GPRs read/written by a pure/load/cmp instruction allowed in shrink-wrap hoisted
%% prefixes or clean early-exit bodies, or nil on disallowed ops (calls, stores, push/pop, branches, or unmodeled ops).
xa_be_x64_sw_pure_info(Ins, AllowGsiP) ->
    Op = al_car(Ins),
    case Op of
        1 -> al_cons(al_wrap((1 bsl (al_nth(2, Ins) band 63))), al_wrap((1 bsl (al_nth(1, Ins) band 63))));
        AlCase_1 when AlCase_1 =:= 4; AlCase_1 =:= 15; AlCase_1 =:= 16; AlCase_1 =:= 70 -> al_cons(0, al_wrap((1 bsl (al_nth(1, Ins) band 63))));
        AlCase_2 when AlCase_2 =:= 10; AlCase_2 =:= 13 -> al_cons(al_wrap((1 bsl (al_nth(1, Ins) band 63))), 0);
        AlCase_3 when AlCase_3 =:= 22; AlCase_3 =:= 28; AlCase_3 =:= 263 -> al_cons((al_wrap((1 bsl (al_nth(1, Ins) band 63))) bor al_wrap((1 bsl (al_nth(2, Ins) band 63)))), 0);
        AlCase_4 when AlCase_4 =:= 11; AlCase_4 =:= 12; AlCase_4 =:= 31; AlCase_4 =:= 32; AlCase_4 =:= 33; AlCase_4 =:= 34; AlCase_4 =:= 35; AlCase_4 =:= 36; AlCase_4 =:= 61; AlCase_4 =:= 62; AlCase_4 =:= 137; AlCase_4 =:= 183; AlCase_4 =:= 138; AlCase_4 =:= 207; AlCase_4 =:= 141 -> B = al_wrap((1 bsl (al_nth(1, Ins) band 63))),
        al_cons(B, B);
        AlCase_5 when AlCase_5 =:= 23; AlCase_5 =:= 24; AlCase_5 =:= 25; AlCase_5 =:= 26; AlCase_5 =:= 37 -> Db = al_wrap((1 bsl (al_nth(1, Ins) band 63))),
        al_cons((Db bor al_wrap((1 bsl (al_nth(2, Ins) band 63)))), Db);
        AlCase_6 when AlCase_6 =:= 27; AlCase_6 =:= 163 -> D = al_nth(1, Ins),
        S = al_nth(2, Ins),
        case (D =:= S) of
            true -> al_cons(0, al_wrap((1 bsl (D band 63))));
            false -> al_cons((al_wrap((1 bsl (D band 63))) bor al_wrap((1 bsl (S band 63)))), al_wrap((1 bsl (D band 63))))
        end;
        AlCase_7 when AlCase_7 =:= 56; AlCase_7 =:= 69; AlCase_7 =:= 77; AlCase_7 =:= 78; AlCase_7 =:= 189; AlCase_7 =:= 139 -> al_cons(al_wrap((1 bsl (al_nth(2, Ins) band 63))), al_wrap((1 bsl (al_nth(1, Ins) band 63))));
        AlCase_8 when AlCase_8 =:= 2; AlCase_8 =:= 14; AlCase_8 =:= 38; AlCase_8 =:= 135; AlCase_8 =:= 143; AlCase_8 =:= 245; AlCase_8 =:= 261 -> al_cons(al_wrap((1 bsl (al_nth(2, Ins) band 63))), al_wrap((1 bsl (al_nth(1, Ins) band 63))));
        AlCase_9 when AlCase_9 =:= 40; AlCase_9 =:= 42; AlCase_9 =:= 44; AlCase_9 =:= 187; AlCase_9 =:= 120; AlCase_9 =:= 148; AlCase_9 =:= 246; AlCase_9 =:= 247 -> al_cons((al_wrap((1 bsl (al_nth(2, Ins) band 63))) bor al_wrap((1 bsl (al_nth(3, Ins) band 63)))), al_wrap((1 bsl (al_nth(1, Ins) band 63))));
        76 -> Db_1 = al_wrap((1 bsl (al_nth(2, Ins) band 63))),
        al_cons((Db_1 bor al_wrap((1 bsl (al_nth(3, Ins) band 63)))), Db_1);
        140 -> B_1 = al_wrap((1 bsl (al_nth(2, Ins) band 63))),
        al_cons(B_1, B_1);
        145 -> al_cons(al_wrap((1 bsl (al_nth(3, Ins) band 63))), al_wrap((1 bsl (al_nth(2, Ins) band 63))));
        150 -> case al_truthy(AllowGsiP) of
            true -> al_cons(0, 0);
            false -> nil
        end;
        _ -> nil
    end.

%% Return the bitmask of GPRs read or written by a pure/load/cmp instruction allowed in shrink-wrap hoisted prefixes
%% or clean early-exit bodies (returns -1 on disallowed ops such as calls, stores, push/pop, or branches).
xa_be_x64_sw_pure_rw(Ins, AllowGsiP) ->
    Pi = xa_be_x64_sw_pure_info(Ins, AllowGsiP),
    case (Pi =:= nil orelse Pi =:= []) of
        true -> -1;
        false -> (al_car(Pi) bor al_cdr(Pi))
    end.

%% True when `r` is a callee-saved GPR (`rbx`=3, `r12`=12, `r13`=13, `r14`=14, `r15`=15) eligible for entry-copy sinking.
xa_be_x64_sw_cs_reg_p(R) ->
    ((R =:= 3) orelse (R =:= 12) orelse (R =:= 13) orelse (R =:= 14) orelse (R =:= 15)).

%% True when `r` is a caller-saved GPR (`rax,rcx,rdx,rsi,rdi,r8,r9,r10`, never `rsp`/`rbp`/`r11`/`r12`/`r13`) safe as
%% a sunk entry-copy source (none has low 3 bits == 4, so SIB substitution is always legal).
xa_be_x64_sw_caller_src_p(R) ->
    ((R =:= 0) orelse
        (R =:= 1) orelse
        (R =:= 2) orelse
        (R =:= 6) orelse
        (R =:= 7) orelse
        (R =:= 8) orelse
        (R =:= 9) orelse
        (R =:= 10)).

%% Verify every callee-saved GPR in `{3, 12, 13, 14, 15}` read by `rmask` has an active entry copy in `cs-copy-m`.
xa_be_x64_sw_cs_reads_ok_p(Rmask, CsCopyM) ->
    ((((Rmask band 8) =:= 0) orelse maps:is_key(3, CsCopyM)) andalso
        (((Rmask band 4096) =:= 0) orelse maps:is_key(12, CsCopyM)) andalso
        (((Rmask band 8192) =:= 0) orelse maps:is_key(13, CsCopyM)) andalso
        (((Rmask band 16384) =:= 0) orelse maps:is_key(14, CsCopyM)) andalso
        (((Rmask band 32768) =:= 0) orelse maps:is_key(15, CsCopyM))).

%% Verify no callee-saved GPR read by `rmask` maps via `cs-copy-m` to a source register already overwritten in `written`.
xa_be_x64_sw_cs_srcs_unclob_p(Rmask, CsCopyM, Written) ->
    ((((Rmask band 8) =:= 0) orelse
            ((Written band al_wrap((1 bsl (maps:get(3, CsCopyM, nil) band 63)))) =:= 0)) andalso
        (((Rmask band 4096) =:= 0) orelse
            ((Written band al_wrap((1 bsl (maps:get(12, CsCopyM, nil) band 63)))) =:= 0)) andalso
        (((Rmask band 8192) =:= 0) orelse
            ((Written band al_wrap((1 bsl (maps:get(13, CsCopyM, nil) band 63)))) =:= 0)) andalso
        (((Rmask band 16384) =:= 0) orelse
            ((Written band al_wrap((1 bsl (maps:get(14, CsCopyM, nil) band 63)))) =:= 0)) andalso
        (((Rmask band 32768) =:= 0) orelse
            ((Written band al_wrap((1 bsl (maps:get(15, CsCopyM, nil) band 63)))) =:= 0))).

%% Forward-substitute `cs-copy-m` into a straight-line pure body, checking `forbid-wm` and source clobbers;
%% returns `(list t rewritten-body written-mask)` or `(list nil nil 0)`.
xa_be_x64_sw_subst_body(Body, CsCopyM, Written, ForbidWm, AllowGsiP, Acc) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> [true, lists:reverse(Acc), Written];
        false ->
            Ins = al_car(Body),
            Pi = xa_be_x64_sw_pure_info(Ins, AllowGsiP),
            case (Pi =:= nil orelse Pi =:= []) of
                true -> [nil, nil, 0];
                false ->
                    Rm = al_car(Pi),
                    Wm = al_cdr(Pi),
                    case ((not ((Rm band 48) =:= 0)) orelse
                        (not ((Wm band ForbidWm) =:= 0)) orelse
                        (not al_truthy(xa_be_x64_sw_cs_reads_ok_p(Rm, CsCopyM))) orelse
                        (not al_truthy(xa_be_x64_sw_cs_srcs_unclob_p(Rm, CsCopyM, Written)))) of
                        true -> [nil, nil, 0];
                        false ->
                            Rw = case (al_len(CsCopyM) =:= 0) of
                                true -> Ins;
                                false -> xa_be_x64_rcs_subst_ins(Ins, CsCopyM)
                            end,
                            case (Rw =:= drop) of
                                true -> xa_be_x64_sw_subst_body(al_cdr(Body), CsCopyM, Written, ForbidWm, AllowGsiP, Acc);
                                false ->
                                    xa_be_x64_sw_subst_body(
                                        al_cdr(Body),
                                        CsCopyM,
                                        (Written bor Wm),
                                        ForbidWm,
                                        AllowGsiP,
                                        al_cons(Rw, Acc)
                                    )
                            end
                    end
            end
    end.

%% Index the first occurrence of each local label for split-exit checks. IR tails are shared, not copied.
% local
xa_be_x64_sw_local_tails(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            case ((al_car(Ins) =:= 0) andalso al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins)))) of
                true ->
                    Lbl = al_nth(1, Ins),
                    xa_be_x64_sw_local_tails(
                        al_cdr(Xs),
                        case maps:is_key(Lbl, M) of
                            true -> M;
                            false -> al_put(M, Lbl, al_cdr(Xs))
                        end
                    );
                false -> xa_be_x64_sw_local_tails(al_cdr(Xs), M)
            end
    end.

%% Split a framed function IR into `(list pre-pro pro-rev rest spill-reg-mask)` for early-exit shrink-wrapping,
%% absorbing up to 2 initial entry-param spills `(3 5 off caller-reg)` right after the prologue; returns nil on mismatch.
xa_be_x64_sw_split_pro(Xs, Phase, PreAcc, ProAcc, Nsp, SpillM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case Phase of
                0 -> case ((Op =:= 0) orelse
                    (Ins =:= [70, 11, 504]) orelse
                    (Ins =:= [22, 4, 11]) orelse
                    (Ins =:= [5, "be", "rt_sb_stack_err"])) of
                    true -> xa_be_x64_sw_split_pro(al_cdr(Xs), 0, al_cons(Ins, PreAcc), ProAcc, Nsp, SpillM);
                    false -> case (Ins =:= [18, 5]) of
                        true -> xa_be_x64_sw_split_pro(al_cdr(Xs), 1, PreAcc, al_cons(Ins, ProAcc), Nsp, SpillM);
                        false -> nil
                    end
                end;
                1 -> case (Ins =:= [1, 5, 4]) of
                    true -> xa_be_x64_sw_split_pro(al_cdr(Xs), 2, PreAcc, al_cons(Ins, ProAcc), Nsp, SpillM);
                    false -> nil
                end;
                2 -> case ((Op =:= 20) andalso is_number(al_nth(1, Ins))) of
                    true -> xa_be_x64_sw_split_pro(al_cdr(Xs), 3, PreAcc, al_cons(Ins, ProAcc), Nsp, SpillM);
                    false -> nil
                end;
                3 -> case (((Op =:= 18) andalso
                        al_truthy(begin
                            R = al_nth(1, Ins),
                            ((R =:= 3) orelse (R =:= 14) orelse (R =:= 15))
                        end)) orelse
                    (Ins =:= [20, 7])) of
                    true -> xa_be_x64_sw_split_pro(al_cdr(Xs), 3, PreAcc, al_cons(Ins, ProAcc), Nsp, SpillM);
                    false -> case ((Op =:= 12) andalso (al_nth(1, Ins) =:= 4)) of
                        true -> xa_be_x64_sw_split_pro(al_cdr(Xs), 4, PreAcc, al_cons(Ins, ProAcc), Nsp, SpillM);
                        false -> xa_be_x64_sw_split_pro(Xs, 4, PreAcc, ProAcc, Nsp, SpillM)
                    end
                end;
                4 -> case ((Op =:= 3) andalso
                    (al_nth(1, Ins) =:= 5) andalso
                    (al_nth(2, Ins) < -8) andalso
                    al_truthy(xa_be_x64_sw_cs_reg_p(al_nth(3, Ins)))) of
                    true -> xa_be_x64_sw_split_pro(al_cdr(Xs), 4, PreAcc, al_cons(Ins, ProAcc), Nsp, SpillM);
                    false -> case ((Op =:= 142) andalso
                        (al_nth(1, Ins) =:= 5) andalso
                        (al_nth(2, Ins) < -8) andalso
                        (al_nth(3, Ins) =:= 7)) of
                        true -> xa_be_x64_sw_split_pro(al_cdr(Xs), 4, PreAcc, al_cons(Ins, ProAcc), Nsp, SpillM);
                        false -> xa_be_x64_sw_split_pro(Xs, 5, PreAcc, ProAcc, Nsp, SpillM)
                    end
                end;
                5 -> case ((Nsp < 2) andalso
                    (Op =:= 3) andalso
                    (al_nth(1, Ins) =:= 5) andalso
                    (al_nth(2, Ins) < -8) andalso
                    al_truthy(begin
                        R_1 = al_nth(3, Ins),
                        ((R_1 =:= 0) orelse
                            (R_1 =:= 1) orelse
                            (R_1 =:= 2) orelse
                            (R_1 =:= 6) orelse
                            (R_1 =:= 7) orelse
                            (R_1 =:= 8) orelse
                            (R_1 =:= 9))
                    end)) of
                    true ->
                        xa_be_x64_sw_split_pro(
                            al_cdr(Xs),
                            5,
                            PreAcc,
                            al_cons(Ins, ProAcc),
                            al_wrap((Nsp + 1)),
                            (SpillM bor al_wrap((1 bsl (al_nth(3, Ins) band 63))))
                        );
                    false -> [lists:reverse(PreAcc), lists:reverse(ProAcc), Xs, SpillM]
                end;
                _ -> nil
            end
    end.

%% Parse a clean epilogue tail `[0..5 callee restores]; (1 4 5); (19 5); (21) | (7 ext-lbl)`, returning the terminator or nil.
xa_be_x64_sw_parse_epi(Xs, Nrest) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case ((Nrest < 5) andalso
            (al_car(al_car(Xs)) =:= 2) andalso
            (al_nth(2, al_car(Xs)) =:= 5) andalso
            (al_nth(3, al_car(Xs)) < 0) andalso
            al_truthy(xa_be_x64_sw_cs_reg_p(al_nth(1, al_car(Xs))))) of
            true -> xa_be_x64_sw_parse_epi(al_cdr(Xs), al_wrap((Nrest + 1)));
            false -> case ((al_car(Xs) =:= [1, 4, 5]) andalso
                al_pairp(al_cdr(Xs)) andalso
                (al_nth(1, Xs) =:= [19, 5]) andalso
                al_pairp(al_cdr(al_cdr(Xs)))) of
                true -> Tm = al_nth(2, Xs),
                Top = al_car(Tm),
                case (Top =:= 21) of
                    true -> Tm;
                    false -> case ((Top =:= 7) andalso (not al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Tm))))) of
                        true -> Tm;
                        false -> nil
                    end
                end;
                false -> nil
            end
        end
    end.

%% Parse a clean early-exit block body (0..6 pure ops + clean epilogue), returning `(cons body term)` or nil.
%% When `allow-empty-tail-p` is nil, reject empty-body external tailcalls `(7 ext)` so downstream `xa-peep-opt`
%% never threads `(5 cc L); L: (7 ext)` into a cross-function `jcc` disallowed by `alien-ir-verify`.
xa_be_x64_sw_parse_exit_body(Xs, K, Acc, AllowEmptyTailP) ->
    Epi = xa_be_x64_sw_parse_epi(Xs, 0),
    case (not (Epi =:= nil orelse Epi =:= [])) of
        true -> case ((Acc =:= nil orelse Acc =:= []) andalso
            (al_car(Epi) =:= 7) andalso
            (not al_truthy(AllowEmptyTailP))) of
            true -> nil;
            false -> al_cons(lists:reverse(Acc), Epi)
        end;
        false -> case ((Xs =:= nil orelse Xs =:= []) orelse (K >= 6)) of
            true -> nil;
            false -> Ins = al_car(Xs),
            Rw = xa_be_x64_sw_pure_rw(Ins, true),
            Dm = xa_be_x64_rcs_def_mask(Ins, nil),
            case ((Rw >= 0) andalso ((Rw band 48) =:= 0) andalso ((Dm band 61496) =:= 0)) of
                true -> xa_be_x64_sw_parse_exit_body(al_cdr(Xs), al_wrap((K + 1)), al_cons(Ins, Acc), AllowEmptyTailP);
                false -> nil
            end
        end
    end.

%% Parse the bounded 1-hop split shape before looking up its continuation. The caller still checks incoming RFLAGS.
%% Returns `(list 'split chk-body cc2 L_framed eb)` or nil.
xa_be_x64_sw_parse_split_exit(Xs, K, Acc, AllowEmptyTailP) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 5) andalso al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(2, Ins)))) of
                true -> Eb = xa_be_x64_sw_parse_exit_body(al_cdr(Xs), 0, nil, AllowEmptyTailP),
                case (Eb =:= nil orelse Eb =:= []) of
                    true -> nil;
                    false -> [split, lists:reverse(Acc), al_nth(1, Ins), al_nth(2, Ins), Eb]
                end;
                false -> case (K >= 3) of
                    true -> nil;
                    false -> Pi = xa_be_x64_sw_pure_info(Ins, nil),
                    case ((not (Pi =:= nil orelse Pi =:= [])) andalso
                        ((al_car(Pi) band 48) =:= 0) andalso
                        ((al_cdr(Pi) band 61496) =:= 0)) of
                        true -> xa_be_x64_sw_parse_split_exit(al_cdr(Xs), al_wrap((K + 1)), al_cons(Ins, Acc), AllowEmptyTailP);
                        false -> nil
                    end
                end
            end
    end.

%% Collect candidate local `jcc` target labels reachable in the pure straight-line entry prefix (sinking entry copies
%% `mov cs, caller` into `cs-copy-m`), as a fast O(1) filter before scanning exit blocks.
xa_be_x64_sw_prefix_cands(Xs, CsCopyM, ForbidWm, Written, CandM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> CandM;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= 5) of
                true -> Tgt = al_nth(2, Ins),
                case al_truthy(xa_be_x64_peep_local_lbl_p(Tgt)) of
                    true ->
                        xa_be_x64_sw_prefix_cands(
                            al_cdr(Xs),
                            CsCopyM,
                            ForbidWm,
                            Written,
                            al_put(case (CandM =:= nil orelse CandM =:= []) of
                                true -> #{};
                                false -> CandM
                            end, Tgt, true)
                        );
                    false -> CandM
                end;
                false -> case ((Op =:= 1) andalso
                    al_truthy(xa_be_x64_sw_cs_reg_p(al_nth(1, Ins))) andalso
                    al_truthy(xa_be_x64_sw_caller_src_p(al_nth(2, Ins))) andalso
                    (not maps:is_key(al_nth(1, Ins), CsCopyM)) andalso
                    ((Written band al_wrap((1 bsl (al_nth(2, Ins) band 63)))) =:= 0)) of
                    true -> xa_be_x64_sw_prefix_cands(
                        al_cdr(Xs),
                        al_put(CsCopyM, al_nth(1, Ins), al_nth(2, Ins)),
                        (ForbidWm bor al_wrap((1 bsl (al_nth(2, Ins) band 63)))),
                        Written,
                        CandM
                    );
                    false -> case ((Op =:= 3) andalso
                        (al_nth(1, Ins) =:= 5) andalso
                        (al_nth(2, Ins) < -8) andalso
                        al_truthy(xa_be_x64_sw_caller_src_p(al_nth(3, Ins))) andalso
                        ((Written band al_wrap((1 bsl (al_nth(3, Ins) band 63)))) =:= 0)) of
                        true -> xa_be_x64_sw_prefix_cands(
                            al_cdr(Xs),
                            CsCopyM,
                            (ForbidWm bor al_wrap((1 bsl (al_nth(3, Ins) band 63)))),
                            Written,
                            CandM
                        );
                        false -> Pi = xa_be_x64_sw_pure_info(Ins, nil),
                        case ((not (Pi =:= nil orelse Pi =:= [])) andalso
                            ((al_car(Pi) band 48) =:= 0) andalso
                            ((al_cdr(Pi) band ForbidWm) =:= 0) andalso
                            al_truthy(xa_be_x64_sw_cs_reads_ok_p(al_car(Pi), CsCopyM))) of
                            true -> xa_be_x64_sw_prefix_cands(al_cdr(Xs), CsCopyM, ForbidWm, (Written bor al_cdr(Pi)), CandM);
                            false -> CandM
                        end
                    end
                end
            end
    end.

%% True when `xs` is a cold straight-line noreturn trap body ending in `(9 noreturn-rt) (75)` within `k` ops
%% and `r11` is dead on entry (never read before overwritten, so `.Lswp_` stack-guard writes to `r11` are safe).
xa_be_x64_sw_trap_body_p(Xs, K, R11DefP) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (K < 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= 9) of
                true -> case al_truthy(xa_be_x64_gcd_noreturn_lbl_p(al_nth(1, Ins))) of
                    true ->
                        (al_pairp(al_cdr(Xs)) andalso (al_car(al_cdr(Xs)) =:= [75]));
                    false -> nil
                end;
                false -> case ((Op =:= 0) orelse
                    (Op =:= 5) orelse
                    (Op =:= 6) orelse
                    (Op =:= 7) orelse
                    (Op =:= 8) orelse
                    (Op =:= 18) orelse
                    (Op =:= 19) orelse
                    (Op =:= 20) orelse
                    (Op =:= 21) orelse
                    (Op =:= 53) orelse
                    (Op =:= 59) orelse
                    (Op =:= 60)) of
                    true -> nil;
                    false -> case al_truthy(R11DefP) of
                        true -> xa_be_x64_sw_trap_body_p(al_cdr(Xs), al_wrap((K - 1)), true);
                        false -> case ((((Op =:= 4) orelse (Op =:= 15) orelse (Op =:= 16) orelse (Op =:= 70)) andalso
                                (al_nth(1, Ins) =:= 11)) orelse
                            (((Op =:= 1) orelse
                                    (Op =:= 2) orelse
                                    (Op =:= 14) orelse
                                    (Op =:= 38) orelse
                                    (Op =:= 135) orelse
                                    (Op =:= 143) orelse
                                    (Op =:= 245) orelse
                                    (Op =:= 261)) andalso
                                (al_nth(1, Ins) =:= 11) andalso
                                (not (al_nth(2, Ins) =:= 11))) orelse
                            ((Op =:= 163) andalso (al_nth(1, Ins) =:= 11) andalso (al_nth(2, Ins) =:= 11))) of
                            true -> xa_be_x64_sw_trap_body_p(al_cdr(Xs), al_wrap((K - 1)), true);
                            false -> Gm = xa_be_x64_ccw_ins_gpr_mask(Ins),
                            case ((Gm >= 0) andalso ((Gm band 2048) =:= 0)) of
                                true -> xa_be_x64_sw_trap_body_p(al_cdr(Xs), al_wrap((K - 1)), nil);
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Collect clean direct, 1-hop split, or cold noreturn trap targets for prefix shrink-wrapping (SysV-only caller).
xa_be_x64_sw_collect_exits(Xs, FullRest, CandM, AllowEmptyTailP, AllowSplitP, ForbidM, Win64P, Tails, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            case ((al_car(Ins) =:= 0) andalso maps:is_key(al_nth(1, Ins), CandM)) of
                true ->
                    Eb = xa_be_x64_sw_parse_exit_body(al_cdr(Xs), 0, nil, AllowEmptyTailP),
                    case (not (Eb =:= nil orelse Eb =:= [])) of
                        true ->
                            xa_be_x64_sw_collect_exits(
                                al_cdr(Xs),
                                FullRest,
                                CandM,
                                AllowEmptyTailP,
                                AllowSplitP,
                                ForbidM,
                                Win64P,
                                Tails,
                                al_put(M, al_nth(1, Ins), al_cons(direct, Eb))
                            );
                        false ->
                            Split = case al_truthy(AllowSplitP) of
                                true -> xa_be_x64_sw_parse_split_exit(al_cdr(Xs), 0, nil, AllowEmptyTailP);
                                false -> nil
                            end,
                            case (Split =:= nil orelse Split =:= []) of
                                true ->
                                    Index = case (Tails =:= nil orelse Tails =:= []) of
                                        true -> xa_be_x64_sw_local_tails(FullRest, #{});
                                        false -> Tails
                                    end,
                                    Lcfg = xa_be_x64_sw_parse_leaf_cfg(al_nth(1, Ins), Index, ForbidM, Win64P),
                                    M1 = case (not (Lcfg =:= nil orelse Lcfg =:= [])) of
                                        true -> al_put(M, al_nth(1, Ins), Lcfg);
                                        false -> case (al_truthy(AllowSplitP) andalso
                                            al_truthy(xa_be_x64_sw_trap_body_p(al_cdr(Xs), 16, nil)) andalso
                                            al_truthy(xa_be_x64_peep_flags_dead_next_p(al_cdr(Xs), nil, 16))) of
                                            true -> al_put(M, al_nth(1, Ins), trap);
                                            false -> M
                                        end
                                    end,
                                    xa_be_x64_sw_collect_exits(
                                        al_cdr(Xs),
                                        FullRest,
                                        CandM,
                                        AllowEmptyTailP,
                                        AllowSplitP,
                                        ForbidM,
                                        Win64P,
                                        Index,
                                        M1
                                    );
                                false ->
                                    Index_1 = case (Tails =:= nil orelse Tails =:= []) of
                                        true -> xa_be_x64_sw_local_tails(FullRest, #{});
                                        false -> Tails
                                    end,
                                    Target = maps:get(al_nth(3, Split), Index_1, nil),
                                    M1_1 = case al_truthy(xa_be_x64_peep_flags_dead_next_p(Target, nil, 16)) of
                                        true -> al_put(M, al_nth(1, Ins), Split);
                                        false -> M
                                    end,
                                    xa_be_x64_sw_collect_exits(
                                        al_cdr(Xs),
                                        FullRest,
                                        CandM,
                                        AllowEmptyTailP,
                                        AllowSplitP,
                                        ForbidM,
                                        Win64P,
                                        Index_1,
                                        M1_1
                                    )
                            end
                    end;
                false ->
                    xa_be_x64_sw_collect_exits(
                        al_cdr(Xs),
                        FullRest,
                        CandM,
                        AllowEmptyTailP,
                        AllowSplitP,
                        ForbidM,
                        Win64P,
                        Tails,
                        M
                    )
            end
    end.

%% Build a validated frameless exit stub spec for `spec` under active `cs-copy-m`, `forbid-wm`, `sunk-movs`, and
%% `allow-empty-tail-p` (re-checking emptiness after `'drop` self-move elision so `xa-peephole-o2` never threads a
%% cross-function `jcc` disallowed by `alien-ir-verify`), or nil.
xa_be_x64_sw_build_stub(Spec, CsCopyM, ForbidWm, SunkMovs, AllowEmptyTailP) ->
    case (al_car(Spec) =:= 'leaf-cfg') of
        true -> Spec;
        false -> case (al_car(Spec) =:= direct) of
            true -> Eb = al_cdr(Spec),
            Term = al_cdr(Eb),
            Sb = xa_be_x64_sw_subst_body(al_car(Eb), CsCopyM, 0, 61496, true, nil),
            case (al_truthy(al_nth(0, Sb)) andalso
                (al_truthy(AllowEmptyTailP) orelse (not (al_car(Term) =:= 7)) orelse al_pairp(al_nth(1, Sb)))) of
                true -> [direct, al_nth(1, Sb), Term];
                false -> nil
            end;
            false -> ChkBody = al_nth(1, Spec),
            Cc2 = al_nth(2, Spec),
            Lfrm = al_nth(3, Spec),
            Eb_1 = al_nth(4, Spec),
            Term_1 = al_cdr(Eb_1),
            Sb1 = xa_be_x64_sw_subst_body(ChkBody, CsCopyM, 0, ForbidWm, nil, nil),
            case (not al_truthy(al_nth(0, Sb1))) of
                true -> nil;
                false ->
                    Sb2 = xa_be_x64_sw_subst_body(al_car(Eb_1), CsCopyM, al_nth(2, Sb1), 61496, true, nil),
                    case (al_truthy(al_nth(0, Sb2)) andalso
                        (al_truthy(AllowEmptyTailP) orelse (not (al_car(Term_1) =:= 7)) orelse al_pairp(al_nth(1, Sb2)))) of
                        true -> [split, al_nth(1, Sb1), Cc2, Lfrm, al_nth(1, Sb2), Term_1, lists:reverse(SunkMovs), CsCopyM];
                        false -> nil
                    end
            end
        end
    end.

%% Scan the straight-line entry prefix of `rest` for the longest hoistable sequence ending at a validated early-exit
%% `jcc` where RFLAGS is dead before entering the prologue; sinks `mov cs, caller` copies into `sunk-movs`.
xa_be_x64_sw_scan_prefix(Xs, CleanExits, CsCopyM, SunkMovs, ForbidWm, Written, AllowEt, PfxAcc, Best) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Best;
        false ->
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            Op = al_car(Ins),
            case (Op =:= 5) of
                true -> Lex = al_nth(2, Ins),
                Spec = case maps:is_key(Lex, CleanExits) of
                    true -> maps:get(Lex, CleanExits, nil);
                    false -> nil
                end,
                case (Spec =:= trap) of
                    true -> xa_be_x64_sw_scan_prefix(
                        R1,
                        CleanExits,
                        CsCopyM,
                        SunkMovs,
                        ForbidWm,
                        Written,
                        AllowEt,
                        al_cons(['sw-trap', al_nth(1, Ins), Lex, lists:reverse(SunkMovs)], PfxAcc),
                        Best
                    );
                    false -> case (Spec =:= nil orelse Spec =:= []) of
                        true -> Best;
                        false -> Built = xa_be_x64_sw_build_stub(Spec, CsCopyM, ForbidWm, SunkMovs, AllowEt),
                        case (Built =:= nil orelse Built =:= []) of
                            true -> Best;
                            false ->
                                Pfx1 = al_cons(['sw-br', al_nth(1, Ins), Lex, Built], PfxAcc),
                                Nbest = case al_truthy(xa_be_x64_peep_flags_dead_next_p(R1, nil, 16)) of
                                    true -> [Pfx1, R1, lists:reverse(SunkMovs)];
                                    false -> Best
                                end,
                                xa_be_x64_sw_scan_prefix(R1, CleanExits, CsCopyM, SunkMovs, ForbidWm, Written, AllowEt, Pfx1, Nbest)
                        end
                    end
                end;
                false -> case ((Op =:= 1) andalso
                    al_truthy(xa_be_x64_sw_cs_reg_p(al_nth(1, Ins))) andalso
                    al_truthy(xa_be_x64_sw_caller_src_p(al_nth(2, Ins))) andalso
                    (not maps:is_key(al_nth(1, Ins), CsCopyM)) andalso
                    ((Written band al_wrap((1 bsl (al_nth(2, Ins) band 63)))) =:= 0)) of
                    true -> xa_be_x64_sw_scan_prefix(
                        R1,
                        CleanExits,
                        al_put(CsCopyM, al_nth(1, Ins), al_nth(2, Ins)),
                        al_cons(Ins, SunkMovs),
                        (ForbidWm bor al_wrap((1 bsl (al_nth(2, Ins) band 63)))),
                        Written,
                        AllowEt,
                        PfxAcc,
                        Best
                    );
                    false -> case ((Op =:= 3) andalso
                        (al_nth(1, Ins) =:= 5) andalso
                        (al_nth(2, Ins) < -8) andalso
                        al_truthy(xa_be_x64_sw_caller_src_p(al_nth(3, Ins))) andalso
                        ((Written band al_wrap((1 bsl (al_nth(3, Ins) band 63)))) =:= 0)) of
                        true -> xa_be_x64_sw_scan_prefix(
                            R1,
                            CleanExits,
                            CsCopyM,
                            al_cons(Ins, SunkMovs),
                            (ForbidWm bor al_wrap((1 bsl (al_nth(3, Ins) band 63)))),
                            Written,
                            AllowEt,
                            PfxAcc,
                            Best
                        );
                        false -> Pi = xa_be_x64_sw_pure_info(Ins, nil),
                        case ((not (Pi =:= nil orelse Pi =:= [])) andalso
                            ((al_car(Pi) band 48) =:= 0) andalso
                            ((al_cdr(Pi) band ForbidWm) =:= 0) andalso
                            al_truthy(xa_be_x64_sw_cs_reads_ok_p(al_car(Pi), CsCopyM))) of
                            true ->
                                Rw = case (al_len(CsCopyM) =:= 0) of
                                    true -> Ins;
                                    false -> xa_be_x64_rcs_subst_ins(Ins, CsCopyM)
                                end,
                                xa_be_x64_sw_scan_prefix(
                                    R1,
                                    CleanExits,
                                    CsCopyM,
                                    SunkMovs,
                                    ForbidWm,
                                    (Written bor al_cdr(Pi)),
                                    AllowEt,
                                    case (Rw =:= drop) of
                                        true -> PfxAcc;
                                        false -> al_cons(Rw, PfxAcc)
                                    end,
                                    Best
                                );
                            false -> Best
                        end
                    end
                end
            end
    end.

%% Map a SysV GPR argument register id (`rdi=7,rsi=6,rdx=2,rcx=1,r8=8,r9=9`) to its 0..5 GPR parameter index, or -1.
xa_be_x64_sw_arg_reg_idx(R) ->
    case R of
        7 -> 0;
        6 -> 1;
        2 -> 2;
        1 -> 3;
        8 -> 4;
        9 -> 5;
        _ -> -1
    end.

%% Build map `gidx -> bool` indicating whether the `gidx`-th GPR parameter of `params` has GC-tagged AIR type `"val"`.
xa_be_x64_sw_val_param_map(Params, Gidx, M) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> M;
        false ->
            Pty = xa_air_v_param_type(al_car(Params)),
            Rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(Pty)),
            case ((Rk =:= fp) orelse (Rk =:= simd)) of
                true -> xa_be_x64_sw_val_param_map(al_cdr(Params), Gidx, M);
                false ->
                    xa_be_x64_sw_val_param_map(
                        al_cdr(Params),
                        al_wrap((Gidx + 1)),
                        al_put(M, Gidx, (al_str(Pty) =:= "val"))
                    )
            end
    end.

%% Collect distinct GC-tagged `"val"` incoming argument registers from `cs-map` (returning nil if any value is not
%% a distinct SysV GPR `"val"` parameter).
xa_be_x64_sw_save_args(Ks, CsMap, VpM, Seen, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ar = maps:get(al_car(Ks), CsMap, nil),
            Gi = xa_be_x64_sw_arg_reg_idx(Ar),
            case ((Gi >= 0) andalso (maps:get(Gi, VpM, nil) =:= true) andalso (not maps:is_key(Ar, Seen))) of
                true -> xa_be_x64_sw_save_args(al_cdr(Ks), CsMap, VpM, al_put(Seen, Ar, true), al_cons(Ar, Acc));
                false -> nil
            end
    end.

%% Compute the 16-bit register bitmask for a list of hardware GPR ids.
xa_be_x64_sw_args_mask(Rs, M) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> M;
        false -> xa_be_x64_sw_args_mask(al_cdr(Rs), (M bor al_wrap((1 bsl (al_car(Rs) band 63)))))
    end.

%% Extract the first `push-i N` (`op 20`) header value from prologue `pro`, or -1.
xa_be_x64_sw_pro_hdr(Pro) ->
    case (Pro =:= nil orelse Pro =:= []) of
        true -> -1;
        false -> case (al_car(al_car(Pro)) =:= 20) of
            true -> al_nth(1, al_car(Pro));
            false -> xa_be_x64_sw_pro_hdr(al_cdr(Pro))
        end
    end.

%% Find label `(0 lbl)` in `xs` starting at index `idx`, returning `(cons idx-after-lbl tail-after-lbl)` or nil.
xa_be_x64_sw_find_lbl(Xs, Lbl, Idx) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Xs)) =:= 0) andalso (al_nth(1, al_car(Xs)) =:= Lbl)) of
            true -> al_cons(al_wrap((Idx + 1)), al_cdr(Xs));
            false -> xa_be_x64_sw_find_lbl(al_cdr(Xs), Lbl, al_wrap((Idx + 1)))
        end
    end.

%% Return true if any call instruction in block `insts` has >1 live destination vregs (actually receiving MV lanes).
xa_be_x64_blk_has_mv_dst_p(Insts, I, N, UseCntM) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            case (al_truthy(xa_air_v_any_call_op_p(xa_air_inst_op(Ins))) andalso
                al_truthy(begin
                    Dsts = xa_air_inst_dsts(Ins),
                    (xa_list_len(
                    case (UseCntM =:= nil orelse UseCntM =:= []) of
                        true -> Dsts;
                        false -> xa_be_x64_mv_live_dsts(Dsts, UseCntM)
                    end
                ) > 1)
                end)) of
                true -> true;
                false -> xa_be_x64_blk_has_mv_dst_p(Insts, al_wrap((I + 1)), N, UseCntM)
            end
    end.

%% Return true if any block in `air-l-fn` has a call with >1 live destination vregs (multi-value receive).
xa_be_x64_fn_has_mv_call_loop(Blks, I, N, UseCntM) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, I)),
            xa_be_x64_blk_has_mv_dst_p(Insts, 0, xa_air_v_ninsts(Insts), UseCntM)
        end) of
            true -> true;
            false -> xa_be_x64_fn_has_mv_call_loop(Blks, al_wrap((I + 1)), N, UseCntM)
        end
    end.

%% Return true if IR list `xs` reads the `gs:[224]` MV marker (`(70 _ 224)`).
xa_be_x64_ir_reads_mv_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Xs)) =:= 70) andalso (al_nth(2, al_car(Xs)) =:= 224)) of
            true -> true;
            false -> xa_be_x64_ir_reads_mv_p(al_cdr(Xs))
        end
    end.

%% True for direct callees safe to outline in a `.Lswm_` mini-frame: either proven single-value via `sv-m`/`rt-sv-p`
%% (excluding `rt_cmp`), or a standard SysV non-`rt_cmp` `mv-user-call-p` callee when `no-mv-rx-p` proves the caller
%% never consumes secondary MV return lanes (`rdx`/`rcx`/`r8`/`gs:[224]`) so `.Lswp_` arg reloads cannot clobber them.
xa_be_x64_sw_fc_callee_ok_p(Tgt, SvM, NoMvRxP) ->
    case (not (Tgt =:= "rt_cmp")) of
        true ->
            case ((not (SvM =:= nil orelse SvM =:= [])) andalso maps:is_key(Tgt, SvM)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xa_be_x64_peep_rt_sv_p(Tgt) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case al_truthy(NoMvRxP) of true -> xa_be_x64_mv_user_call_p(Tgt); false -> nil end
                    end
            end;
        false -> nil
    end.

%% Parse `0..4` setup moves before `(9 callee)`, substituting `cs-map` and rejecting flag-reading ops (`76`/`140`)
%% or cross-move write-before-read hazards; returns `(list setup-rw callee idx-after-call tail-after-call)` or nil.
xa_be_x64_sw_fc_setup(Xs, Idx, K, CsMap, SvM, NoMvRxP, WrittenM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 9) andalso al_truthy(xa_be_x64_sw_fc_callee_ok_p(al_nth(1, Ins), SvM, NoMvRxP))) of
                true -> [lists:reverse(Acc), al_nth(1, Ins), al_wrap((Idx + 1)), al_cdr(Xs)];
                false -> case ((K >= 4) orelse (Op =:= 76) orelse (Op =:= 140)) of
                    true -> nil;
                    false -> Pi = xa_be_x64_sw_pure_info(Ins, nil),
                    case ((not (Pi =:= nil orelse Pi =:= [])) andalso
                        ((al_car(Pi) band 48) =:= 0) andalso
                        ((al_cdr(Pi) band 61496) =:= 0) andalso
                        al_truthy(xa_be_x64_sw_cs_reads_ok_p(al_car(Pi), CsMap))) of
                        true ->
                            Rw = xa_be_x64_rcs_subst_ins(Ins, CsMap),
                            case (Rw =:= drop) of
                                true ->
                                    xa_be_x64_sw_fc_setup(
                                        al_cdr(Xs),
                                        al_wrap((Idx + 1)),
                                        al_wrap((K + 1)),
                                        CsMap,
                                        SvM,
                                        NoMvRxP,
                                        WrittenM,
                                        Acc
                                    );
                                false ->
                                    Rpi = xa_be_x64_sw_pure_info(Rw, nil),
                                    case ((not (Rpi =:= nil orelse Rpi =:= [])) andalso ((al_car(Rpi) band WrittenM) =:= 0)) of
                                        true ->
                                            xa_be_x64_sw_fc_setup(
                                                al_cdr(Xs),
                                                al_wrap((Idx + 1)),
                                                al_wrap((K + 1)),
                                                CsMap,
                                                SvM,
                                                NoMvRxP,
                                                (WrittenM bor al_cdr(Rpi)),
                                                al_cons(Rw, Acc)
                                            );
                                        false -> nil
                                    end
                            end;
                        false -> nil
                    end
                end
            end
    end.

%% Parse `1..4` post-call check ops (touching no callee-saved/rsp/rbp regs and writing none of `save-args-m`) ending
%% at `(5 cc_ret L_ret)`, returning `(list check-ops cc-ret lret slow-idx tail-after-jcc)` or nil.
xa_be_x64_sw_fc_check(Xs, Idx, K, SaveArgsM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 5) andalso
                (K > 0) andalso
                al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(2, Ins))) andalso
                al_truthy(xa_be_x64_peep_flags_dead_next_p(al_cdr(Xs), nil, 12))) of
                true -> [lists:reverse(Acc), al_nth(1, Ins), al_nth(2, Ins), al_wrap((Idx + 1)), al_cdr(Xs)];
                false -> case (K >= 4) of
                    true -> nil;
                    false -> Pi = xa_be_x64_sw_pure_info(Ins, nil),
                    case ((not (Pi =:= nil orelse Pi =:= [])) andalso
                        (((al_car(Pi) bor al_cdr(Pi)) band 61496) =:= 0) andalso
                        ((al_cdr(Pi) band SaveArgsM) =:= 0)) of
                        true ->
                            xa_be_x64_sw_fc_check(
                                al_cdr(Xs),
                                al_wrap((Idx + 1)),
                                al_wrap((K + 1)),
                                SaveArgsM,
                                al_cons(Ins, Acc)
                            );
                        false -> nil
                    end
                end
            end
    end.

%% Detect a 1-call fast-return continuation at `lcont` in `rem`: `setup; call callee; check; jcc L_ret; L_slow`
%% where `L_ret` is a clean return epilogue touching no callee-saved regs. Returns `(list setup callee check cc-ret ret-body slow-idx)` or nil.
xa_be_x64_sw_parse_fast_call(Rem, Lcont, CsMap, SvM, NoMvRxP, SaveArgsM) ->
    Found = xa_be_x64_sw_find_lbl(Rem, Lcont, 0),
    case (Found =:= nil orelse Found =:= []) of
        true -> nil;
        false ->
            Su = xa_be_x64_sw_fc_setup(al_cdr(Found), al_car(Found), 0, CsMap, SvM, NoMvRxP, 0, nil),
            case (Su =:= nil orelse Su =:= []) of
                true -> nil;
                false ->
                    Ck = xa_be_x64_sw_fc_check(al_nth(3, Su), al_nth(2, Su), 0, SaveArgsM, nil),
                    case (Ck =:= nil orelse Ck =:= []) of
                        true -> nil;
                        false ->
                            RetFound = xa_be_x64_sw_find_lbl(Rem, al_nth(2, Ck), 0),
                            case (RetFound =:= nil orelse RetFound =:= []) of
                                true -> nil;
                                false ->
                                    Eb = xa_be_x64_sw_parse_exit_body(al_cdr(RetFound), 0, nil, nil),
                                    case ((not (Eb =:= nil orelse Eb =:= [])) andalso (al_car(al_cdr(Eb)) =:= 21)) of
                                        true ->
                                            Sb = xa_be_x64_sw_subst_body(al_car(Eb), #{}, 0, 61496, true, nil),
                                            case al_truthy(al_nth(0, Sb)) of
                                                true -> [al_nth(0, Su), al_nth(1, Su), al_nth(0, Ck), al_nth(1, Ck), al_nth(1, Sb), al_nth(3, Ck)];
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

%% Push each incoming `"val"` argument register in `args` onto the counted mini-frame stack.
xa_be_x64_sw_push_args(Args, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false -> xa_be_x64_sw_push_args(al_cdr(Args), al_cons([18, al_car(Args)], Acc))
    end.

%% Collect caller-reg bitmask spilled by sunk `(3 5 off caller)` entries in `xs` for mini-frame safety.
% local
xa_be_x64_sw_sunk_spill_m(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            X = al_car(Xs),
            xa_be_x64_sw_sunk_spill_m(
                al_cdr(Xs),
                case (al_car(X) =:= 3) of
                    true -> (M bor al_wrap((1 bsl (al_nth(3, X) band 63))));
                    false -> M
                end
            )
    end.

%% Reload each saved argument register in `args` from mini-frame slots `[rbp-16], [rbp-24], ...` on the slow path.
xa_be_x64_sw_reload_args(Args, Idx, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false ->
            xa_be_x64_sw_reload_args(
                al_cdr(Args),
                al_wrap((Idx + 1)),
                al_cons([2, al_car(Args), 5, al_wrap((-16 - al_wrap((8 * Idx))))], Acc)
            )
    end.

%% Splice injected `.Lsws_` labels from `inj-m` (`idx -> lbl`) into `xs` starting at instruction index `idx`.
xa_be_x64_sw_inject_lbls(Xs, Idx, InjM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Lbl = maps:get(Idx, InjM, nil),
            xa_be_x64_sw_inject_lbls(
                al_cdr(Xs),
                al_wrap((Idx + 1)),
                InjM,
                al_cons(al_car(Xs), case (Lbl =:= nil orelse Lbl =:= []) of
                    true -> Acc;
                    false -> al_cons([0, Lbl], Acc)
                end)
            )
    end.

%% Check mini-frame eligibility for a `'split` stub's `cs-copy-m`, returning the ordered list of `"val"` argument
%% registers to save in `.Lswm_` or nil when ineligible.
xa_be_x64_sw_mini_save_args(CsCopyM, AirLFn, Fr, Pro, SpillM) ->
    case ((not (AirLFn =:= nil orelse AirLFn =:= [])) andalso
        al_truthy(xa_be_x64_fr_counted_p(Fr)) andalso
        (al_len(CsCopyM) > 0) andalso
        (al_len(CsCopyM) =:= xa_list_len(xa_be_x64_fr_saved_roots(Fr)))) of
        true ->
            VpM = xa_be_x64_sw_val_param_map(xa_air_fn_params(AirLFn), 0, #{}),
            Sa = xa_be_x64_sw_save_args(maps:keys(CsCopyM), CsCopyM, VpM, #{}, nil),
            Ka = case (Sa =:= nil orelse Sa =:= []) of
                true -> 0;
                false -> xa_list_len(Sa)
            end,
            Nt = xa_be_x64_fr_n_tot(Fr),
            Ph = xa_be_x64_sw_pro_hdr(Pro),
            case ((Ka > 0) andalso
                ((SpillM band (65535 bxor xa_be_x64_sw_args_mask(Sa, 0))) =:= 0) andalso
                (((Ka =:= Nt) andalso (Ph =:= Nt)) orelse ((Ka < Nt) andalso (Ph >= 0) andalso (Ph < Nt)))) of
                true -> Sa;
                false -> nil
            end;
        false -> nil
    end.

%% Drop redundant `(150 224 0)` clears from a mini-frame fast return whose SV callee already zeroed `gs:[224]`.
% local
xa_be_x64_sw_drop_mvclr(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Xs) =:= [150, 224, 0]) of
            true -> xa_be_x64_sw_drop_mvclr(al_cdr(Xs), Acc);
            false -> xa_be_x64_sw_drop_mvclr(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Materialize hoisted prefix `sw-br`/`sw-trap` entries into frameless `.Lsw_` exit stubs and deduplicated `.Lswp_`
%% prologue bridges (outlining eligible single-value 1-call fast-return split continuations into `.Lswm_` mini-frames).
xa_be_x64_sw_rewrite_pfx(Xs, Pro, Rem, AirLFn, Fr, SpillM, SvM, UseCntM, StubLblM, InjM, Cmod, PfxAcc, StubsAcc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [lists:reverse(PfxAcc), lists:reverse(StubsAcc), InjM, Cmod];
        false ->
            Ins = al_car(Xs),
            case (al_car(Ins) =:= 'sw-trap') of
                true -> Cc = al_nth(1, Ins),
                Ltrap = al_nth(2, Ins),
                Smovs = al_nth(3, Ins),
                Tkey = al_cons(Ltrap, xa_list_len(Smovs)),
                case maps:is_key(Tkey, StubLblM) of
                    true ->
                        xa_be_x64_sw_rewrite_pfx(
                            al_cdr(Xs),
                            Pro,
                            Rem,
                            AirLFn,
                            Fr,
                            SpillM,
                            SvM,
                            UseCntM,
                            StubLblM,
                            InjM,
                            Cmod,
                            al_cons([5, Cc, maps:get(Tkey, StubLblM, nil)], PfxAcc),
                            StubsAcc
                        );
                    false ->
                        Lp = xa_cmod_label(".Lswp_", Cmod),
                        Plbl = al_car(Lp),
                        Cmod1 = al_cdr(Lp),
                        St1 = al_cons([7, Ltrap], xa_rev_prepend(Smovs, xa_rev_prepend(Pro, al_cons([0, Plbl], StubsAcc)))),
                        xa_be_x64_sw_rewrite_pfx(
                            al_cdr(Xs),
                            Pro,
                            Rem,
                            AirLFn,
                            Fr,
                            SpillM,
                            SvM,
                            UseCntM,
                            al_put(StubLblM, Tkey, Plbl),
                            InjM,
                            Cmod1,
                            al_cons([5, Cc, Plbl], PfxAcc),
                            St1
                        )
                end;
                false -> case (al_car(Ins) =:= 'sw-br') of
                    true -> Cc_1 = al_nth(1, Ins),
                    Lex = al_nth(2, Ins),
                    Built = al_nth(3, Ins),
                    case ((al_car(Built) =:= direct) andalso
                        maps:is_key(Lex, StubLblM) andalso
                        (al_cdr(maps:get(Lex, StubLblM, nil)) =:= Built)) of
                        true ->
                            xa_be_x64_sw_rewrite_pfx(
                                al_cdr(Xs),
                                Pro,
                                Rem,
                                AirLFn,
                                Fr,
                                SpillM,
                                SvM,
                                UseCntM,
                                StubLblM,
                                InjM,
                                Cmod,
                                al_cons([5, Cc_1, al_car(maps:get(Lex, StubLblM, nil))], PfxAcc),
                                StubsAcc
                            );
                        false ->
                            Lp_1 = xa_cmod_label(".Lsw_", Cmod),
                            Slbl = al_car(Lp_1),
                            Cmod1_1 = al_cdr(Lp_1),
                            case (al_car(Built) =:= 'leaf-cfg') of
                                true -> Er = xa_be_x64_sw_emit_leaf_cfg(Built, Slbl, Cmod1_1, StubsAcc),
                                xa_be_x64_sw_rewrite_pfx(
                                    al_cdr(Xs),
                                    Pro,
                                    Rem,
                                    AirLFn,
                                    Fr,
                                    SpillM,
                                    SvM,
                                    UseCntM,
                                    StubLblM,
                                    InjM,
                                    al_cdr(Er),
                                    al_cons([5, Cc_1, Slbl], PfxAcc),
                                    al_car(Er)
                                );
                                false -> case (al_car(Built) =:= direct) of
                                    true -> St1_1 = al_cons(al_nth(2, Built), xa_rev_prepend(al_nth(1, Built), al_cons([0, Slbl], StubsAcc))),
                                    xa_be_x64_sw_rewrite_pfx(
                                        al_cdr(Xs),
                                        Pro,
                                        Rem,
                                        AirLFn,
                                        Fr,
                                        SpillM,
                                        SvM,
                                        UseCntM,
                                        al_put(StubLblM, Lex, al_cons(Slbl, Built)),
                                        InjM,
                                        Cmod1_1,
                                        al_cons([5, Cc_1, Slbl], PfxAcc),
                                        St1_1
                                    );
                                    false -> CsCopyM = al_nth(7, Built),
                                    SaveArgs = xa_be_x64_sw_mini_save_args(
                                        CsCopyM,
                                        AirLFn,
                                        Fr,
                                        Pro,
                                        xa_be_x64_sw_sunk_spill_m(al_nth(6, Built), SpillM)
                                    ),
                                    NoMvRxP = case (is_list(SaveArgs) andalso SaveArgs =/= []) of
                                        true ->
                                            case (not (AirLFn =:= nil orelse AirLFn =:= [])) of
                                                true ->
                                                    case al_truthy(begin
                                                        Blks = xa_air_fn_blocks(AirLFn),
                                                        (not al_truthy(xa_be_x64_fn_has_mv_call_loop(Blks, 0, xa_air_v_nblks(Blks), UseCntM)))
                                                    end) of
                                                        true ->
                                                            (not al_truthy(xa_be_x64_ir_reads_mv_p(Rem)));
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end,
                                    Fc = case (is_list(SaveArgs) andalso SaveArgs =/= []) of
                                        true ->
                                            xa_be_x64_sw_parse_fast_call(
                                                Rem,
                                                al_nth(3, Built),
                                                CsCopyM,
                                                SvM,
                                                NoMvRxP,
                                                xa_be_x64_sw_args_mask(SaveArgs, 0)
                                            );
                                        false -> nil
                                    end,
                                    case (not (Fc =:= nil orelse Fc =:= [])) of
                                        true ->
                                            KArgs = xa_list_len(SaveArgs),
                                            LmP = xa_cmod_label(".Lswm_", Cmod1_1),
                                            Mlbl = al_car(LmP),
                                            Lp2 = xa_cmod_label(".Lswp_", al_cdr(LmP)),
                                            Plbl_1 = al_car(Lp2),
                                            SlowI = al_nth(5, Fc),
                                            HasSi = maps:is_key(SlowI, InjM),
                                            LsP = case al_truthy(HasSi) of
                                                true -> al_cons(maps:get(SlowI, InjM, nil), al_cdr(Lp2));
                                                false -> xa_cmod_label(".Lsws_", al_cdr(Lp2))
                                            end,
                                            Slbl2 = al_car(LsP),
                                            Cmod2 = al_cdr(LsP),
                                            Inj1 = case al_truthy(HasSi) of
                                                true -> InjM;
                                                false -> al_put(InjM, SlowI, Slbl2)
                                            end,
                                            St1_2 = al_cons(al_nth(5, Built), xa_rev_prepend(
    al_nth(4, Built),
    al_cons([5, al_nth(2, Built), Mlbl], xa_rev_prepend(al_nth(1, Built), al_cons([0, Slbl], StubsAcc)))
)),
                                            A0 = [[20, KArgs] | [[1, 5, 4] | [[18, 5] | al_cons([0, Mlbl], St1_2)]]],
                                            A1 = xa_be_x64_sw_push_args(SaveArgs, A0),
                                            A2 = case ((KArgs band 1) =:= 0) of
                                                true -> al_cons([12, 4, 8], A1);
                                                false -> A1
                                            end,
                                            A3 = al_cons([9, al_nth(1, Fc)], xa_rev_prepend(al_nth(0, Fc), A2)),
                                            A4 = al_cons([5, xa_be_x64_invert_cc(al_nth(3, Fc)), Plbl_1], xa_rev_prepend(al_nth(2, Fc), A3)),
                                            FcSvP = case xa_be_x64_peep_rt_sv_p(al_nth(1, Fc)) of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    ((not (SvM =:= nil orelse SvM =:= [])) andalso maps:is_key(al_nth(1, Fc), SvM))
                                            end,
                                            RetBody = case al_truthy(FcSvP) of
                                                true -> xa_be_x64_sw_drop_mvclr(al_nth(4, Fc), nil);
                                                false -> al_nth(4, Fc)
                                            end,
                                            A5 = [[21] | [[19, 5] | al_cons([1, 4, 5], xa_rev_prepend(RetBody, A4))]],
                                            A6 = xa_be_x64_sw_reload_args(SaveArgs, 0, al_cons([0, Plbl_1], A5)),
                                            A7 = al_cons([7, Slbl2], xa_rev_prepend(al_nth(6, Built), xa_rev_prepend(Pro, [[19, 5] | al_cons([1, 4, 5], A6)]))),
                                            xa_be_x64_sw_rewrite_pfx(
                                                al_cdr(Xs),
                                                Pro,
                                                Rem,
                                                AirLFn,
                                                Fr,
                                                SpillM,
                                                SvM,
                                                UseCntM,
                                                StubLblM,
                                                Inj1,
                                                Cmod2,
                                                al_cons([5, Cc_1, Slbl], PfxAcc),
                                                A7
                                            );
                                        false ->
                                            Lp2_1 = xa_cmod_label(".Lswp_", Cmod1_1),
                                            Plbl_2 = al_car(Lp2_1),
                                            Cmod2_1 = al_cdr(Lp2_1),
                                            St1_3 = al_cons(al_nth(5, Built), xa_rev_prepend(
    al_nth(4, Built),
    al_cons([5, al_nth(2, Built), Plbl_2], xa_rev_prepend(al_nth(1, Built), al_cons([0, Slbl], StubsAcc)))
)),
                                            St2 = al_cons([7, al_nth(3, Built)], xa_rev_prepend(al_nth(6, Built), xa_rev_prepend(Pro, al_cons([0, Plbl_2], St1_3)))),
                                            xa_be_x64_sw_rewrite_pfx(
                                                al_cdr(Xs),
                                                Pro,
                                                Rem,
                                                AirLFn,
                                                Fr,
                                                SpillM,
                                                SvM,
                                                UseCntM,
                                                StubLblM,
                                                InjM,
                                                Cmod2_1,
                                                al_cons([5, Cc_1, Slbl], PfxAcc),
                                                St2
                                            )
                                    end
                                end
                            end
                    end;
                    false -> xa_be_x64_sw_rewrite_pfx(
                        al_cdr(Xs),
                        Pro,
                        Rem,
                        AirLFn,
                        Fr,
                        SpillM,
                        SvM,
                        UseCntM,
                        StubLblM,
                        InjM,
                        Cmod,
                        al_cons(Ins, PfxAcc),
                        StubsAcc
                    )
                end
            end
    end.

%% Pure-read entry loop shrink-wrapping (`xa-be-x64-sw-readloop-ret`): clones a small caller-saved read-only entry loop
%% (like `List` `tail-tak`'s `is-shorter-than`) before `pre-pro` + `pro` so early-return calls execute 100% framelessly
%% while preserving the original framed loop for self-tail-recursion.
% local
xa_be_x64_sw_rl_peel_cs(Xs, CsM, Sunk, ForbidWm) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [CsM, lists:reverse(Sunk), ForbidWm, Xs];
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 1) andalso
                al_truthy(xa_be_x64_sw_cs_reg_p(al_nth(1, Ins))) andalso
                al_truthy(xa_be_x64_sw_caller_src_p(al_nth(2, Ins))) andalso
                (not maps:is_key(al_nth(1, Ins), CsM)) andalso
                ((ForbidWm band al_wrap((1 bsl (al_nth(2, Ins) band 63)))) =:= 0)) of
                true ->
                    xa_be_x64_sw_rl_peel_cs(
                        al_cdr(Xs),
                        al_put(CsM, al_nth(1, Ins), al_nth(2, Ins)),
                        al_cons(Ins, Sunk),
                        (ForbidWm bor al_wrap((1 bsl (al_nth(2, Ins) band 63))))
                    );
                false -> [CsM, lists:reverse(Sunk), ForbidWm, Xs]
            end
    end.

%% Scan up to `left` pure read-only instructions after `cs-m` copies until `(7 L_ret)` immediately followed by `(0 L_slow)`.
%% Returns `(list body-fwd in-lbls-map ret-lbl slow-lbl tail-from-slow)` or nil.
% local
xa_be_x64_sw_rl_scan(Xs, CsM, ForbidWm, Left, InLbls, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Left =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 7) andalso
                al_pairp(al_cdr(Xs)) andalso
                (al_car(al_car(al_cdr(Xs))) =:= 0) andalso
                al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins))) andalso
                al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(al_cdr(Xs)))))) of
                true -> [
                    lists:reverse(al_cons(Ins, Acc)),
                    InLbls,
                    al_nth(1, Ins),
                    al_nth(1, al_car(al_cdr(Xs))),
                    al_cdr(Xs)
                ];
                false -> case (Op =:= 0) of
                    true -> case (not al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins)))) of
                        true -> nil;
                        false ->
                            xa_be_x64_sw_rl_scan(
                                al_cdr(Xs),
                                CsM,
                                ForbidWm,
                                al_wrap((Left - 1)),
                                al_put(InLbls, al_nth(1, Ins), true),
                                al_cons(Ins, Acc)
                            )
                    end;
                    false -> case ((Op =:= 51) orelse (Op =:= 5) orelse (Op =:= 7)) of
                        true -> case ((not (Op =:= 51)) andalso
                            (not al_truthy(xa_be_x64_peep_local_lbl_p(
                                case (Op =:= 5) of
                                    true -> al_nth(2, Ins);
                                    false -> al_nth(1, Ins)
                                end
                            )))) of
                            true -> nil;
                            false -> xa_be_x64_sw_rl_scan(al_cdr(Xs), CsM, ForbidWm, al_wrap((Left - 1)), InLbls, al_cons(Ins, Acc))
                        end;
                        false -> Pi = xa_be_x64_sw_pure_info(Ins, nil),
                        case ((not (Pi =:= nil orelse Pi =:= [])) andalso
                            ((al_car(Pi) band 48) =:= 0) andalso
                            ((al_cdr(Pi) band ForbidWm) =:= 0) andalso
                            al_truthy(xa_be_x64_sw_cs_reads_ok_p(al_car(Pi), CsM))) of
                            true ->
                                Rw = xa_be_x64_rcs_subst_ins(Ins, CsM),
                                xa_be_x64_sw_rl_scan(
                                    al_cdr(Xs),
                                    CsM,
                                    ForbidWm,
                                    al_wrap((Left - 1)),
                                    InLbls,
                                    case (Rw =:= drop) of
                                        true -> Acc;
                                        false -> al_cons(Rw, Acc)
                                    end
                                );
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Validate branch/jump targets in `body` (every target in `in-lbls`, `ret-lbl`, or `slow-lbl`; at least 1 back-edge).
% local
xa_be_x64_sw_rl_tgts_ok(Xs, InLbls, RetLbl, SlowLbl, SeenLbls, HasBack) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> HasBack;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= 0) of
                true -> xa_be_x64_sw_rl_tgts_ok(
                    al_cdr(Xs),
                    InLbls,
                    RetLbl,
                    SlowLbl,
                    al_put(SeenLbls, al_nth(1, Ins), true),
                    HasBack
                );
                false -> case ((Op =:= 5) orelse (Op =:= 7)) of
                    true -> Tgt = case (Op =:= 5) of
                        true -> al_nth(2, Ins);
                        false -> al_nth(1, Ins)
                    end,
                    case maps:is_key(Tgt, InLbls) of
                        true -> xa_be_x64_sw_rl_tgts_ok(
                            al_cdr(Xs),
                            InLbls,
                            RetLbl,
                            SlowLbl,
                            SeenLbls,
                            case HasBack of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    maps:is_key(Tgt, SeenLbls)
                            end
                        );
                        false -> case ((Tgt =:= RetLbl) orelse (Tgt =:= SlowLbl)) of
                            true -> xa_be_x64_sw_rl_tgts_ok(al_cdr(Xs), InLbls, RetLbl, SlowLbl, SeenLbls, HasBack);
                            false -> nil
                        end
                    end;
                    false -> xa_be_x64_sw_rl_tgts_ok(al_cdr(Xs), InLbls, RetLbl, SlowLbl, SeenLbls, HasBack)
                end
            end
    end.

%% Allocate fresh `.Lswl_` clone labels for all labels in `ks`.
% local
xa_be_x64_sw_rl_fresh_lbls(Ks, M, Cmod) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(M, Cmod);
        false ->
            Lp = xa_cmod_label(".Lswl_", Cmod),
            xa_be_x64_sw_rl_fresh_lbls(al_cdr(Ks), al_put(M, al_car(Ks), al_car(Lp)), al_cdr(Lp))
    end.

%% Rename labels in cloned loop body (`in-lbls -> lmap`, `ret-lbl -> rlbl`, `slow-lbl -> slbl`).
% local
xa_be_x64_sw_rl_ren(Xs, Lmap, RetLbl, Rlbl, SlowLbl, Slbl, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            Ni = case (Op =:= 0) of
                true -> [0, maps:get(al_nth(1, Ins), Lmap, nil)];
                false -> case (Op =:= 5) of
                    true -> T0 = al_nth(2, Ins),
                    [
                        5,
                        al_nth(1, Ins),
                        case maps:is_key(T0, Lmap) of
                            true -> maps:get(T0, Lmap, nil);
                            false -> case (T0 =:= RetLbl) of
                                true -> Rlbl;
                                false -> Slbl
                            end
                        end
                    ];
                    false -> case (Op =:= 7) of
                        true -> T0_1 = al_nth(1, Ins),
                        [
                            7,
                            case maps:is_key(T0_1, Lmap) of
                                true -> maps:get(T0_1, Lmap, nil);
                                false -> case (T0_1 =:= RetLbl) of
                                    true -> Rlbl;
                                    false -> Slbl
                                end
                            end
                        ];
                        false -> Ins
                    end
                end
            end,
            xa_be_x64_sw_rl_ren(al_cdr(Xs), Lmap, RetLbl, Rlbl, SlowLbl, Slbl, al_cons(Ni, Acc))
    end.

%% True when `xs` (a cold trap block tail) consists solely of 1..2 0-arg `rt_err_*`/`rt_prim_*` calls ending in `pause` (75).
% local
xa_be_x64_sw_cold_err_trap_p(Xs, Calls) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 75) andalso (Calls >= 1)) of
                true -> true;
                false -> case ((Op =:= 9) andalso
                    (Calls < 2) andalso
                    is_list(al_nth(1, Ins)) andalso
                    (not (al_nth(1, Ins) =:= "rt_err_i64_msg")) andalso
                    (al_truthy(string_eq_at(al_nth(1, Ins), 0, "rt_err_")) orelse
                        al_truthy(string_eq_at(al_nth(1, Ins), 0, "rt_prim_")))) of
                    true -> xa_be_x64_sw_cold_err_trap_p(al_cdr(Xs), al_wrap((Calls + 1)));
                    false -> nil
                end
            end
    end.

%% Pure-read entry loop shrink-wrapping: keeps `pre-pro` (entry labels + `%gs:0x1f8` stack guard) strictly BEFORE
%% the cloned frameless loop so stack checks always execute before any load, while hoisting `pro` (frame setup +
%% callee-saved spills) off early-returning leaf calls.
% local
xa_be_x64_sw_readloop_ret(Ir, PrePro, Pro, Rest, Fr, SpillM, Cmod) ->
    case ((Cmod =:= nil orelse Cmod =:= []) orelse
        al_truthy(xa_tgt_win64_abi_p(xa_cmod_target_desc(Cmod)))) of
        true -> al_cons(Ir, Cmod);
        false ->
            Forbid0 = (61496 bor SpillM),
            Pr = xa_be_x64_sw_rl_peel_cs(Rest, #{}, nil, Forbid0),
            CsM = al_nth(0, Pr),
            Sunk = al_nth(1, Pr),
            Forbid1 = al_nth(2, Pr),
            AfterCs = al_nth(3, Pr),
            case (al_len(CsM) =:= 0) of
                true -> al_cons(Ir, Cmod);
                false ->
                    Sc = xa_be_x64_sw_rl_scan(AfterCs, CsM, Forbid1, 24, #{}, nil),
                    case (Sc =:= nil orelse Sc =:= []) of
                        true -> al_cons(Ir, Cmod);
                        false ->
                            Body = al_nth(0, Sc),
                            InLbls = al_nth(1, Sc),
                            RetLbl = al_nth(2, Sc),
                            SlowLbl = al_nth(3, Sc),
                            TailSlow = al_nth(4, Sc),
                            case (maps:is_key(RetLbl, InLbls) orelse
                                maps:is_key(SlowLbl, InLbls) orelse
                                (RetLbl =:= SlowLbl) orelse
                                (not al_truthy(xa_be_x64_sw_rl_tgts_ok(Body, InLbls, RetLbl, SlowLbl, #{}, nil))) orelse
                                (not al_truthy(xa_be_x64_peep_flags_dead_next_p(al_cdr(TailSlow), nil, 16)))) of
                                true -> al_cons(Ir, Cmod);
                                false ->
                                    CandM = al_put(#{}, RetLbl, true),
                                    Ex = xa_be_x64_sw_collect_exits(Rest, Rest, CandM, nil, nil, Forbid1, true, nil, #{}),
                                    Spec = maps:get(RetLbl, Ex, nil),
                                    Built = case ((not (Spec =:= nil orelse Spec =:= [])) andalso (al_car(Spec) =:= direct)) of
                                        true -> xa_be_x64_sw_build_stub(Spec, CsM, Forbid1, Sunk, nil);
                                        false -> nil
                                    end,
                                    case ((Built =:= nil orelse Built =:= []) orelse (not (al_car(al_nth(2, Built)) =:= 21))) of
                                        true -> al_cons(Ir, Cmod);
                                        false ->
                                            Fl = xa_be_x64_sw_rl_fresh_lbls(maps:keys(InLbls), #{}, Cmod),
                                            Lpr = xa_cmod_label(".Lswr_", al_cdr(Fl)),
                                            Rlbl = al_car(Lpr),
                                            Lps = xa_cmod_label(".Lsws_", al_cdr(Lpr)),
                                            Slbl = al_car(Lps),
                                            Cmod2 = al_cdr(Lps),
                                            Cloned = xa_be_x64_sw_rl_ren(Body, al_car(Fl), RetLbl, Rlbl, SlowLbl, Slbl, nil),
                                            Rstub = al_cons([0, Rlbl], xa_append_fast(al_nth(1, Built), [al_nth(2, Built)])),
                                            SlowEnt = al_cons([0, Slbl], xa_append_fast(Pro, xa_append_fast(Sunk, [[7, SlowLbl]]))),
                                            Ir1 = xa_append_fast(
                                                PrePro,
                                                xa_append_fast(Cloned, xa_append_fast(Rstub, xa_append_fast(SlowEnt, AfterCs)))
                                            ),
                                            al_cons(Ir1, Cmod2)
                                    end
                            end
                    end
            end
    end.

%% Collect branch target labels from `xs` (up to `left` insts) into `m`.
% local
xa_be_x64_sw_sr_cands(Xs, Left, M) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Left =< 0)) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            xa_be_x64_sw_sr_cands(
                al_cdr(Xs),
                al_wrap((Left - 1)),
                case ((Op =:= 5) andalso al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(2, Ins)))) of
                    true -> al_put(M, al_nth(2, Ins), true);
                    false -> M
                end
            )
    end.

%% Scan `xs` trying each `(5 cc L_ret)` whose `L_ret` is in `ex` as `'direct`. Cold error-trap branches `(5 cc L_trap)`
%% are allowed ONLY strictly BEFORE any `mov-mr32` store (`not seen-st`), so no observable store precedes any trap.
% local
xa_be_x64_sw_sr_find(Xs, ForbidWm, Ex, RefM, Tails, SeenSt, Left, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Left =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            Op = al_car(Ins),
            case ((Op =:= 0) andalso
                al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins))) andalso
                (not maps:is_key(al_nth(1, Ins), RefM))) of
                true -> xa_be_x64_sw_sr_find(R1, ForbidWm, Ex, RefM, Tails, SeenSt, al_wrap((Left - 1)), Acc);
                false -> case (Op =:= 5) of
                    true -> Tgt = al_nth(2, Ins),
                    Sp = maps:get(Tgt, Ex, nil),
                    case ((is_list(Sp) andalso Sp =/= []) andalso
                        (al_car(Sp) =:= direct) andalso
                        al_truthy(xa_be_x64_peep_flags_dead_next_p(R1, nil, 16))) of
                        true -> [lists:reverse(Acc), al_nth(1, Ins), Tgt, Sp, R1];
                        false -> case ((not al_truthy(SeenSt)) andalso
                            al_truthy(xa_be_x64_peep_local_lbl_p(Tgt)) andalso
                            maps:is_key(Tgt, Tails) andalso
                            al_truthy(xa_be_x64_sw_cold_err_trap_p(maps:get(Tgt, Tails, nil), 0))) of
                            true -> xa_be_x64_sw_sr_find(
                                R1,
                                ForbidWm,
                                Ex,
                                RefM,
                                Tails,
                                SeenSt,
                                al_wrap((Left - 1)),
                                al_cons(['sw-tr', al_nth(1, Ins), Tgt], Acc)
                            );
                            false -> nil
                        end
                    end;
                    false -> case ((Op =:= 136) andalso
                        (not (al_nth(1, Ins) =:= 4)) andalso
                        (not (al_nth(1, Ins) =:= 5)) andalso
                        ((al_wrap((1 bsl (al_nth(1, Ins) band 63))) band 61496) =:= 0) andalso
                        ((al_wrap((1 bsl (al_nth(3, Ins) band 63))) band 61496) =:= 0)) of
                        true -> xa_be_x64_sw_sr_find(R1, ForbidWm, Ex, RefM, Tails, true, al_wrap((Left - 1)), al_cons(Ins, Acc));
                        false -> Pi = xa_be_x64_sw_pure_info(Ins, nil),
                        case ((not (Pi =:= nil orelse Pi =:= [])) andalso
                            ((al_car(Pi) band 61496) =:= 0) andalso
                            ((al_cdr(Pi) band ForbidWm) =:= 0)) of
                            true -> xa_be_x64_sw_sr_find(R1, ForbidWm, Ex, RefM, Tails, SeenSt, al_wrap((Left - 1)), al_cons(Ins, Acc));
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Rewrite `'sw-tr` cold error-trap branches in hoisted prefix to fresh `.Lswt_` stubs running `pro + (7 L_trap)`.
% local
xa_be_x64_sw_sr_rw_traps(Xs, Pro, Cmod, PfxAcc, StAcc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [lists:reverse(PfxAcc), StAcc, Cmod];
        false ->
            Ins = al_car(Xs),
            case (al_car(Ins) =:= 'sw-tr') of
                true ->
                    Lp = xa_cmod_label(".Lswt_", Cmod),
                    Tlbl = al_car(Lp),
                    Cmod1 = al_cdr(Lp),
                    Stub = al_cons([0, Tlbl], xa_append_fast(Pro, [[7, al_nth(2, Ins)]])),
                    xa_be_x64_sw_sr_rw_traps(
                        al_cdr(Xs),
                        Pro,
                        Cmod1,
                        al_cons([5, al_nth(1, Ins), Tlbl], PfxAcc),
                        xa_append_fast(StAcc, Stub)
                    );
                false -> xa_be_x64_sw_sr_rw_traps(al_cdr(Xs), Pro, Cmod, al_cons(Ins, PfxAcc), StAcc)
            end
    end.

%% Store-prefix early-return shrink-wrapping: keeps `pre-pro` (entry labels + `%gs:0x1f8` stack guard) strictly BEFORE
%% `pfx` so no memory access or store ever executes ahead of stack checking, and allows no trap after a store.
% local
xa_be_x64_sw_store_ret(Ir, PrePro, Pro, Rest, Fr, SpillM, Cmod) ->
    case ((Cmod =:= nil orelse Cmod =:= []) orelse
        al_truthy(xa_tgt_win64_abi_p(xa_cmod_target_desc(Cmod)))) of
        true -> al_cons(Ir, Cmod);
        false ->
            Forbid = (61496 bor SpillM),
            Cands = xa_be_x64_sw_sr_cands(Rest, 16, #{}),
            case (al_len(Cands) =:= 0) of
                true -> al_cons(Ir, Cmod);
                false ->
                    RefM = xa_be_x64_collect_ref_lbls(Rest, #{}),
                    Tails = xa_be_x64_sw_local_tails(Rest, #{}),
                    Ex = xa_be_x64_sw_collect_exits(Rest, Rest, Cands, nil, nil, Forbid, true, nil, #{}),
                    Hit = xa_be_x64_sw_sr_find(Rest, Forbid, Ex, RefM, Tails, nil, 16, nil),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> al_cons(Ir, Cmod);
                        false ->
                            Built = xa_be_x64_sw_build_stub(al_nth(3, Hit), #{}, Forbid, nil, nil),
                            case ((Built =:= nil orelse Built =:= []) orelse (not (al_car(al_nth(2, Built)) =:= 21))) of
                                true -> al_cons(Ir, Cmod);
                                false ->
                                    Rw = xa_be_x64_sw_sr_rw_traps(al_nth(0, Hit), Pro, Cmod, nil, nil),
                                    Lps = xa_cmod_label(".Lsws_", al_nth(2, Rw)),
                                    Slbl = al_car(Lps),
                                    Cmod2 = al_cdr(Lps),
                                    InvCc = xa_be_x64_invert_cc(al_nth(1, Hit)),
                                    Rfall = xa_append_fast(al_nth(1, Built), [al_nth(2, Built)]),
                                    Pfx = xa_append_fast(al_nth(0, Rw), al_cons([5, InvCc, Slbl], Rfall)),
                                    Tail = al_cons([0, Slbl], xa_append_fast(Pro, xa_append_fast(al_nth(4, Hit), al_nth(1, Rw)))),
                                    Ir1 = xa_append_fast(PrePro, xa_append_fast(Pfx, Tail)),
                                    al_cons(Ir1, Cmod2)
                            end
                    end
            end
    end.

%% Fallback shrink-wrap: try fallthrough early-return, then store-prefix early-return, then pure-read entry loop shrink-wrapping.
% local
xa_be_x64_sw_fallback(Ir, PrePro, Pro, Rest, Fr, SpillM, Cmod) ->
    R1 = xa_be_x64_sw_fallthrough_ret(Ir, PrePro, Pro, Rest, Fr, SpillM, Cmod),
    case (not (al_car(R1) =:= Ir)) of
        true -> R1;
        false ->
            R2 = xa_be_x64_sw_store_ret(Ir, PrePro, Pro, Rest, Fr, SpillM, Cmod),
            case (not (al_car(R2) =:= Ir)) of
                true -> R2;
                false -> xa_be_x64_sw_readloop_ret(Ir, PrePro, Pro, Rest, Fr, SpillM, Cmod)
            end
    end.

%% Rotation pin: `(t t t t t)` for header-loaded slot kept, exit-only store sunk, and `mov`/`lea rbp` escapes fail closed.
xa_be_x64_lr_selftest() ->
    A = [
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 32],
        [3, 5, -24, 7],
        [4, 6, 10],
        [4, 0, 0],
        [0, 1],
        [2, 2, 5, -24],
        [11, 2, 1],
        [3, 5, -24, 2],
        [22, 2, 6],
        [5, "ge", 2],
        [11, 0, 1],
        [7, 1],
        [0, 2],
        [1, 4, 5],
        [19, 5],
        [21]
    ],
    B = [
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 32],
        [4, 6, 10],
        [4, 0, 0],
        [0, 1],
        [1, 2, 7],
        [11, 2, 1],
        [3, 5, -24, 2],
        [22, 2, 6],
        [5, "ge", 2],
        [11, 0, 1],
        [11, 7, 1],
        [7, 1],
        [0, 2],
        [2, 0, 5, -24],
        [1, 4, 5],
        [19, 5],
        [21]
    ],
    C = [
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 32],
        [1, 10, 5],
        [4, 6, 10],
        [4, 0, 0],
        [0, 1],
        [3, 5, -24, 7],
        [22, 7, 6],
        [5, "ge", 2],
        [2, 8, 10, -24],
        [23, 0, 8],
        [11, 7, 1],
        [7, 1],
        [0, 2],
        [1, 4, 5],
        [19, 5],
        [21]
    ],
    D = [
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 32],
        [14, 10, 5, -8],
        [4, 6, 10],
        [4, 0, 0],
        [0, 1],
        [3, 5, -24, 7],
        [22, 7, 6],
        [5, "ge", 2],
        [2, 8, 10, -16],
        [23, 0, 8],
        [11, 7, 1],
        [7, 1],
        [0, 2],
        [1, 4, 5],
        [19, 5],
        [21]
    ],
    Ra = xa_be_x64_liveness_opt_r3(A, xa_be_x64_collect_ref_lbls(A, #{}), nil, nil, -1000000000, nil),
    Rb = xa_be_x64_liveness_opt_r3(B, xa_be_x64_collect_ref_lbls(B, #{}), nil, nil, -1000000000, nil),
    Rc = xa_be_x64_liveness_opt_r3(C, xa_be_x64_collect_ref_lbls(C, #{}), nil, nil, -1000000000, nil),
    Rd = xa_be_x64_liveness_opt_r3(D, xa_be_x64_collect_ref_lbls(D, #{}), nil, nil, -1000000000, nil),
    [
        al_null(member([0, ".Llrx_1"], Ra)),
        (not al_null(member([5, "l", ".Llrb_1"], member([3, 5, -24, 2], al_cdr(member([3, 5, -24, 2], Ra)))))),
        (al_car(al_cdr(member([0, ".Llrx_1"], Rb))) =:= [3, 5, -24, 2]),
        al_null(member([0, ".Llrx_1"], Rc)),
        al_null(member([0, ".Llrx_1"], Rd))
    ].

%% Early-exit prologue shrink-wrapping with optional single-value 1-call fast-return mini-frame outlining: hoist
%% straight-line pure entry checks and direct or 1-hop split early-exit branches above `push rbp`, outlining eligible
%% single-value 1-call fast-return continuations with a minimal zero-callee-save counted GC frame.
xa_be_x64_shrink_wrap_ex(Ir, AirLFn, Fr, FnLbl, NoguardP, SvM, UseCntM, Cmod) ->
    xa_be_x64_avx2_vec_wrap(
        case ((Ir =:= nil orelse Ir =:= []) orelse
            al_truthy(xa_be_x64_fr_frameless_p(Fr)) orelse
            (not al_null(xa_be_x64_fr_prof_fid(Fr))) orelse
            (xa_be_x64_fr_alloca_base(Fr) < 0) orelse
            al_truthy(xa_cmod_sandbox_p(Cmod))) of
            true -> al_cons(Ir, Cmod);
            false ->
                Sp = xa_be_x64_sw_split_pro(Ir, 0, nil, nil, 0, 0),
                case (Sp =:= nil orelse Sp =:= []) of
                    true -> al_cons(Ir, Cmod);
                    false ->
                        PrePro = al_nth(0, Sp),
                        Pro = al_nth(1, Sp),
                        Rest = al_nth(2, Sp),
                        SpillM = al_nth(3, Sp),
                        ForbidWm = (61496 bor SpillM),
                        CandM = xa_be_x64_sw_prefix_cands(Rest, #{}, ForbidWm, 0, nil),
                        case ((CandM =:= nil orelse CandM =:= []) orelse
                            ((not (Cmod =:= nil orelse Cmod =:= [])) andalso
                                al_truthy(xa_tgt_win64_abi_p(xa_cmod_target_desc(Cmod))))) of
                            true -> xa_be_x64_sw_fallback(Ir, PrePro, Pro, Rest, Fr, SpillM, Cmod);
                            false ->
                                AllowEt = case al_truthy(NoguardP) of
                                    true ->
                                        (is_list(FnLbl) andalso
                                            (al_len(FnLbl) >= 3) andalso
                                            (al_at(FnLbl, 0) =:= 114) andalso
                                            (al_at(FnLbl, 1) =:= 116) andalso
                                            (al_at(FnLbl, 2) =:= 95));
                                    false -> nil
                                end,
                                AllowSplit = (xa_list_len(Pro) =< 16),
                                CleanExits = xa_be_x64_sw_collect_exits(Rest, Rest, CandM, AllowEt, AllowSplit, ForbidWm, nil, nil, #{}),
                                case (al_len(CleanExits) =:= 0) of
                                    true -> xa_be_x64_sw_fallback(Ir, PrePro, Pro, Rest, Fr, SpillM, Cmod);
                                    false ->
                                        Cut = xa_be_x64_sw_scan_prefix(Rest, CleanExits, #{}, nil, ForbidWm, 0, AllowEt, nil, nil),
                                        case (Cut =:= nil orelse Cut =:= []) of
                                            true -> xa_be_x64_sw_fallback(Ir, PrePro, Pro, Rest, Fr, SpillM, Cmod);
                                            false ->
                                                Rem = al_nth(1, Cut),
                                                SunkMovs = al_nth(2, Cut),
                                                Rw = xa_be_x64_sw_rewrite_pfx(
                                                    lists:reverse(al_nth(0, Cut)),
                                                    Pro,
                                                    Rem,
                                                    AirLFn,
                                                    Fr,
                                                    SpillM,
                                                    SvM,
                                                    UseCntM,
                                                    #{},
                                                    #{},
                                                    Cmod,
                                                    nil,
                                                    nil
                                                ),
                                                PfxRw = al_nth(0, Rw),
                                                Stubs = al_nth(1, Rw),
                                                InjM = al_nth(2, Rw),
                                                Cmod1 = al_nth(3, Rw),
                                                Rem1 = case (al_len(InjM) =:= 0) of
                                                    true -> Rem;
                                                    false -> xa_be_x64_sw_inject_lbls(Rem, 0, InjM, nil)
                                                end,
                                                BodyTail = case (Stubs =:= nil orelse Stubs =:= []) of
                                                    true -> Rem1;
                                                    false -> xa_append_fast(Rem1, Stubs)
                                                end,
                                                ProTail = case (SunkMovs =:= nil orelse SunkMovs =:= []) of
                                                    true -> BodyTail;
                                                    false -> xa_append_fast(SunkMovs, BodyTail)
                                                end,
                                                Ir1 = xa_append_fast(PrePro, xa_append_fast(PfxRw, xa_append_fast(Pro, ProTail))),
                                                al_cons(Ir1, Cmod1)
                                        end
                                end
                        end
                end
        end,
        AirLFn,
        Fr
    ).

%% Backwards-compatible 5-argument entry point for early-exit prologue shrink-wrapping.
xa_be_x64_shrink_wrap(Ir, Fr, FnLbl, NoguardP, Cmod) ->
    xa_be_x64_shrink_wrap_ex(Ir, nil, Fr, FnLbl, NoguardP, nil, nil, Cmod).

%% Collect the label set of the maximal trailing all-cold suffix of `ord` (non-entry `(attrs cold)` blocks only;
%% excludes `bjoin-m` boolean-join blocks so hot paths like `numberp` fixnum joins stay frameless under `cold-call-wrap`).
xa_be_x64_cold_lbl_set(Ord, Blks, BjoinM, BlkLblMap, M) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> M;
        false ->
            Bid = al_car(Ord),
            Blk = xa_air_v_blk_at(Blks, Bid),
            ColdP = case (not (Bid =:= 0)) of
                true ->
                    case al_pairp(xa_air_blk_attrs(Blk)) of
                        true ->
                            xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold");
                        false -> nil
                    end;
                false -> nil
            end,
            xa_be_x64_cold_lbl_set(
                al_cdr(Ord),
                Blks,
                BjoinM,
                BlkLblMap,
                case al_truthy(ColdP) of
                    true ->
                        al_put(case (M =:= nil orelse M =:= []) of
                    true -> #{};
                    false -> M
                end, xa_be_x64_block_label(BlkLblMap, Bid), true);
                    false -> nil
                end
            )
    end.

%% Collect local labels whose entire block is a bare external tailcall `(0 L) (7 ext)` (which `xa-peephole-o2` would
%% otherwise thread from `(5 cc L)` into an illegal cross-function `jcc`).
xa_be_x64_ext_tail_lbls(Xs, M) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> M;
        false ->
            I0 = al_car(Xs),
            I1 = al_car(al_cdr(Xs)),
            case ((al_car(I0) =:= 0) andalso
                al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, I0))) andalso
                (al_car(I1) =:= 7) andalso
                (not al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, I1)))) andalso
                (not (al_nth(1, I1) =:= "rt_tail_guard")) andalso
                (not (al_nth(1, I1) =:= "rt_tail_guard_chk"))) of
                true -> xa_be_x64_ext_tail_lbls(al_cdr(Xs), al_put(M, al_nth(1, I0), al_nth(1, I1)));
                false -> xa_be_x64_ext_tail_lbls(al_cdr(Xs), M)
            end
    end.

%% Scan up to `k` straight-line instructions ending in `(21)` (`ret`), returning `(cons body rest)` or nil.
xa_be_x64_scan_short_ret(Xs, K, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= 21) of
                true -> al_cons(lists:reverse(al_cons(Ins, Acc)), al_cdr(Xs));
                false -> case ((K =< 0) orelse
                    (Op =:= 0) orelse
                    (Op =:= 5) orelse
                    (Op =:= 6) orelse
                    (Op =:= 7) orelse
                    (Op =:= 8) orelse
                    (Op =:= 9) orelse
                    (Op =:= 59) orelse
                    (Op =:= 60) orelse
                    (Op =:= 75) orelse
                    (Op =:= 186)) of
                    true -> nil;
                    false -> xa_be_x64_scan_short_ret(al_cdr(Xs), al_wrap((K - 1)), al_cons(Ins, Acc))
                end
            end
    end.

%% Rewrite `(5 cc L_tail); <short-ret>` where `L_tail` is a bare external tailcall `(7 ext)` into
%% `(5 inv-cc L_ret); (7 ext); (0 L_ret); <short-ret>` so downstream jump threading never emits cross-function `jcc`.
xa_be_x64_fix_ext_jcc_loop(Xs, TailM, Cmod, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Acc), Cmod);
        false ->
            Ins = al_car(Xs),
            case ((al_car(Ins) =:= 5) andalso maps:is_key(al_nth(2, Ins), TailM)) of
                true ->
                    Sr = xa_be_x64_scan_short_ret(al_cdr(Xs), 6, nil),
                    case (Sr =:= nil orelse Sr =:= []) of
                        true -> xa_be_x64_fix_ext_jcc_loop(al_cdr(Xs), TailM, Cmod, al_cons(Ins, Acc));
                        false ->
                            Lp = xa_cmod_label(".Lxt_", Cmod),
                            Rlbl = al_car(Lp),
                            Cmod1 = al_cdr(Lp),
                            Ext = maps:get(al_nth(2, Ins), TailM, nil),
                            Inv = xa_be_x64_invert_cc(al_nth(1, Ins)),
                            Acc1 = xa_rev_prepend(al_car(Sr), [[0, Rlbl] | [[7, Ext] | al_cons([5, Inv, Rlbl], Acc)]]),
                            xa_be_x64_fix_ext_jcc_loop(al_cdr(Sr), TailM, Cmod1, Acc1)
                    end;
                false -> xa_be_x64_fix_ext_jcc_loop(al_cdr(Xs), TailM, Cmod, al_cons(Ins, Acc))
            end
    end.

%% Collect local labels targeted by a conditional jump `(5/6 cc L)` in `xs` that are in `tail-m`.
xa_be_x64_ext_jcc_used(Xs, TailM, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            xa_be_x64_ext_jcc_used(
                al_cdr(Xs),
                TailM,
                case (((al_car(Ins) =:= 5) orelse (al_car(Ins) =:= 6)) andalso maps:is_key(al_nth(2, Ins), TailM)) of
                    true -> al_put(M, al_nth(2, Ins), true);
                    false -> M
                end
            )
    end.

%% Insert `(163 11 11)` (`xor r11d, r11d`, zero-latency 3B scratch zero) at any remaining bare `(0 L) (7 ext)` block
%% targeted by a `jcc` so downstream `xa-peephole-o2` never threads `jcc L` into an illegal cross-function `jcc ext`.
xa_be_x64_guard_ext_tails(Xs, GuardM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            xa_be_x64_guard_ext_tails(
                al_cdr(Xs),
                GuardM,
                case ((al_car(Ins) =:= 0) andalso maps:is_key(al_nth(1, Ins), GuardM)) of
                    true -> [[163, 11, 11] | al_cons(Ins, Acc)];
                    false -> al_cons(Ins, Acc)
                end
            )
    end.

%% Eliminate `(5 cc L)` branches to empty external-tailcall labels in frameless (or remapper-stripped) functions.
xa_be_x64_fix_ext_jcc(Ir, Fr, Cmod, StrippedP) ->
    case (not (al_truthy(StrippedP) orelse al_truthy(xa_be_x64_fr_frameless_p(Fr)))) of
        true -> al_cons(Ir, Cmod);
        false ->
            Tm = xa_be_x64_ext_tail_lbls(Ir, #{}),
            case (al_len(Tm) =:= 0) of
                true -> al_cons(Ir, Cmod);
                false ->
                    R1 = xa_be_x64_fix_ext_jcc_loop(Ir, Tm, Cmod, nil),
                    Ir1 = al_car(R1),
                    Gm = xa_be_x64_ext_jcc_used(Ir1, Tm, #{}),
                    al_cons(case (al_len(Gm) =:= 0) of
    true -> Ir1;
    false -> xa_be_x64_guard_ext_tails(Ir1, Gm, nil)
end, al_cdr(R1))
            end
    end.

%% Map SysV GPR parameter count `0..6` to its 16-bit incoming argument register mask (`rdi,rsi,rdx,rcx,r8,r9`).
xa_be_x64_ccw_entry_mask(Gcnt) ->
    case Gcnt of
        0 -> 0;
        1 -> 128;
        2 -> 192;
        3 -> 196;
        4 -> 198;
        5 -> 454;
        _ -> 966
    end.

%% True when a cold-suffix block `xs` has zero calls, touches neither `rsp` nor `rbp` (except canonical epilogue
%% ops/cs-restores), and ends with an unconditional transfer before the next label (so it stays frameless in `hot-ir`).
% local
xa_be_x64_ccw_blk_callfree_p(Xs, LastOp) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= 0) of
                true -> ((LastOp =:= 7) orelse (LastOp =:= 8) orelse (LastOp =:= 21) orelse (LastOp =:= 60));
                false -> case ((Op =:= 21) orelse
                    (Ins =:= [1, 4, 5]) orelse
                    (Ins =:= [19, 5]) orelse
                    ((Op =:= 2) andalso
                        (al_nth(2, Ins) =:= 5) andalso
                        al_truthy(begin
                            D = al_nth(1, Ins),
                            ((D =:= 3) orelse (D =:= 12) orelse (D =:= 13) orelse (D =:= 14) orelse (D =:= 15))
                        end))) of
                    true -> xa_be_x64_ccw_blk_callfree_p(al_cdr(Xs), Op);
                    false -> Gm = xa_be_x64_ccw_ins_gpr_mask(Ins),
                    case ((Gm >= 0) andalso ((Gm band 48) =:= 0)) of
                        true -> xa_be_x64_ccw_blk_callfree_p(al_cdr(Xs), Op);
                        false -> nil
                    end
                end
            end
    end.

%% Split at the first frame-needing cold boundary only if the hot prefix contains no calls and cannot fall through.
xa_be_x64_ccw_split_cold_loop(Xs, ColdM, SeenCold, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case Op of
                AlCase_1 when AlCase_1 =:= 9; AlCase_1 =:= 59 -> nil;
                0 -> Sc = case SeenCold of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        maps:is_key(al_nth(1, Ins), ColdM)
                end,
                case (al_truthy(Sc) andalso (not al_truthy(xa_be_x64_ccw_blk_callfree_p(al_cdr(Xs), -1)))) of
                    true ->
                        case (is_list(Acc) andalso Acc =/= []) of
                            true ->
                                case al_car(al_car(Acc)) of
                                    AlCase_2 when AlCase_2 =:= 7; AlCase_2 =:= 8; AlCase_2 =:= 21; AlCase_2 =:= 60; AlCase_2 =:= 75 -> al_cons(lists:reverse(Acc), Xs);
                                    _ -> nil
                                end;
                            false -> nil
                        end;
                    false -> xa_be_x64_ccw_split_cold_loop(al_cdr(Xs), ColdM, Sc, al_cons(Ins, Acc))
                end;
                _ -> xa_be_x64_ccw_split_cold_loop(al_cdr(Xs), ColdM, SeenCold, al_cons(Ins, Acc))
            end
    end.

%% Backwards-compatible 3-arg wrapper for `xa-be-x64-ccw-split-cold-loop`.
xa_be_x64_ccw_split_cold(Xs, ColdM, Acc) ->
    xa_be_x64_ccw_split_cold_loop(Xs, ColdM, nil, Acc).

%% Split `hot-ir` into `(list pre-pro pro-frame hot-body cs-offs)` where `pro-frame` is strictly the stack frame
%% setup (counted with `n-tot == |cs-offs|` or uncounted with raw saves) and `cs-offs` is `((cs . rbp-off) ...)`.
xa_be_x64_ccw_split_pro(Xs, Phase, PreAcc, ProAcc, NHdr, CsOffs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case Phase of
                0 -> case ((Op =:= 0) orelse
                    (Ins =:= [70, 11, 504]) orelse
                    (Ins =:= [22, 4, 11]) orelse
                    (Ins =:= [5, "be", "rt_sb_stack_err"])) of
                    true -> xa_be_x64_ccw_split_pro(al_cdr(Xs), 0, al_cons(Ins, PreAcc), ProAcc, NHdr, CsOffs);
                    false -> case (Ins =:= [18, 5]) of
                        true -> xa_be_x64_ccw_split_pro(al_cdr(Xs), 1, PreAcc, al_cons(Ins, ProAcc), NHdr, CsOffs);
                        false -> nil
                    end
                end;
                1 -> case (Ins =:= [1, 5, 4]) of
                    true -> xa_be_x64_ccw_split_pro(al_cdr(Xs), 2, PreAcc, al_cons(Ins, ProAcc), NHdr, CsOffs);
                    false -> nil
                end;
                2 -> case ((Op =:= 20) andalso is_number(al_nth(1, Ins)) andalso (al_nth(1, Ins) >= 0)) of
                    true -> xa_be_x64_ccw_split_pro(al_cdr(Xs), 3, PreAcc, al_cons(Ins, ProAcc), al_nth(1, Ins), CsOffs);
                    false -> nil
                end;
                3 -> case ((Op =:= 18) andalso
                    al_truthy(begin
                        R = al_nth(1, Ins),
                        ((R =:= 3) orelse (R =:= 14) orelse (R =:= 15))
                    end)) of
                    true -> Off = al_wrap((-16 - al_wrap((8 * xa_list_len(CsOffs))))),
                    xa_be_x64_ccw_split_pro(
                        al_cdr(Xs),
                        3,
                        PreAcc,
                        al_cons(Ins, ProAcc),
                        NHdr,
                        al_cons(al_cons(al_nth(1, Ins), Off), CsOffs)
                    );
                    false -> case (Ins =:= [20, 7]) of
                        true -> nil;
                        false -> case ((Op =:= 12) andalso (al_nth(1, Ins) =:= 4)) of
                            true -> xa_be_x64_ccw_split_pro(al_cdr(Xs), 4, PreAcc, al_cons(Ins, ProAcc), NHdr, CsOffs);
                            false -> xa_be_x64_ccw_split_pro(Xs, 4, PreAcc, ProAcc, NHdr, CsOffs)
                        end
                    end
                end;
                4 -> case ((NHdr =:= 0) andalso
                    (Op =:= 3) andalso
                    (al_nth(1, Ins) =:= 5) andalso
                    (al_nth(2, Ins) < -8) andalso
                    al_truthy(begin
                        R_1 = al_nth(3, Ins),
                        ((R_1 =:= 3) orelse (R_1 =:= 14) orelse (R_1 =:= 15))
                    end)) of
                    true -> xa_be_x64_ccw_split_pro(
                        al_cdr(Xs),
                        4,
                        PreAcc,
                        al_cons(Ins, ProAcc),
                        NHdr,
                        al_cons(al_cons(al_nth(3, Ins), al_nth(2, Ins)), CsOffs)
                    );
                    false -> case ((Op =:= 142) andalso
                        (al_nth(1, Ins) =:= 5) andalso
                        (al_nth(2, Ins) < -8) andalso
                        (al_nth(3, Ins) =:= 7)) of
                        true -> nil;
                        false -> CsFwd = lists:reverse(CsOffs),
                        case ((NHdr =:= 0) orelse (NHdr =:= xa_list_len(CsFwd))) of
                            true -> [lists:reverse(PreAcc), lists:reverse(ProAcc), Xs, CsFwd];
                            false -> nil
                        end
                    end
                end;
                _ -> nil
            end
    end.

%% Prepend `n` nil-slot pushes `(20 7)` onto `acc`.
% local
xa_be_x64_ccw_push_nils(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_be_x64_ccw_push_nils(al_wrap((N - 1)), al_cons([20, 7], Acc))
    end.

%% Restore a `gcd`-shortened cold prologue `(20 k-cs) ... (12 4 sub)` to full `(20 n-tot) ... (20 7)*extra [(12 4 ns)]`
%% so `.Lhc_` never sets MIR running-count bit 1024 and `.Lch_` merges cleanly back into frameless hot blocks.
% local
xa_be_x64_ccw_unroll_gcd_pro(Xs, NTot, Extra, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= 20) of
                true -> xa_be_x64_ccw_unroll_gcd_pro(al_cdr(Xs), NTot, Extra, al_cons([20, NTot], Acc));
                false -> case ((Op =:= 12) andalso (al_nth(1, Ins) =:= 4) andalso al_null(al_cdr(Xs))) of
                    true -> Ns = al_wrap((al_nth(2, Ins) - al_wrap((8 * Extra)))),
                    case (Ns < 0) of
                        true -> nil;
                        false ->
                            A1 = xa_be_x64_ccw_push_nils(Extra, Acc),
                            lists:reverse(case (Ns > 0) of
    true -> al_cons([12, 4, Ns], A1);
    false -> A1
end)
                    end;
                    false -> xa_be_x64_ccw_unroll_gcd_pro(al_cdr(Xs), NTot, Extra, al_cons(Ins, Acc))
                end
            end
    end.

%% Collect all label definitions `(0 lbl)` in `xs` into map `m`.
xa_be_x64_ccw_collect_lbls(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            xa_be_x64_ccw_collect_lbls(
                al_cdr(Xs),
                case (al_car(Ins) =:= 0) of
                    true -> al_put(M, al_nth(1, Ins), true);
                    false -> M
                end
            )
    end.

%% Build a lookup map of callee-saved GPR ids present in `cs-offs`.
xa_be_x64_ccw_cs_set(CsOffs, M) ->
    case (CsOffs =:= nil orelse CsOffs =:= []) of
        true -> M;
        false -> xa_be_x64_ccw_cs_set(al_cdr(CsOffs), al_put(M, al_car(al_car(CsOffs)), true))
    end.

%% Peel leading `(1 cs arg)` entry-parameter copies from `hot-body`, returning `(cons entry-copy-m rest)`.
xa_be_x64_ccw_peel_entry_copies(Xs, CsSet, CopyM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(CopyM, Xs);
        false ->
            Ins = al_car(Xs),
            case ((al_car(Ins) =:= 1) andalso
                maps:is_key(al_nth(1, Ins), CsSet) andalso
                (not maps:is_key(al_nth(1, Ins), CopyM)) andalso
                al_truthy(begin
                    S = al_nth(2, Ins),
                    ((S =:= 0) orelse
                        (S =:= 1) orelse
                        (S =:= 2) orelse
                        (S =:= 6) orelse
                        (S =:= 7) orelse
                        (S =:= 8) orelse
                        (S =:= 9))
                end)) of
                true -> xa_be_x64_ccw_peel_entry_copies(al_cdr(Xs), CsSet, al_put(CopyM, al_nth(1, Ins), al_nth(2, Ins)));
                false -> al_cons(CopyM, Xs)
            end
    end.

%% Verify `cold-ir` contains at least one `call` and no nested frame ops, catch/MV ops, or indirect jumps.
xa_be_x64_ccw_check_cold(Xs, HasCall) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> HasCall;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= 9) of
                true -> xa_be_x64_ccw_check_cold(al_cdr(Xs), true);
                false -> case ((Op =:= 53) orelse
                    (Op =:= 59) orelse
                    (Op =:= 60) orelse
                    (Op =:= 103) orelse
                    (Op =:= 104) orelse
                    (Ins =:= [18, 5]) orelse
                    (Ins =:= [1, 5, 4]) orelse
                    ((Op =:= 71) andalso ((al_nth(1, Ins) =:= 208) orelse (al_nth(1, Ins) =:= 224))) orelse
                    ((Op =:= 70) andalso (al_nth(2, Ins) =:= 224))) of
                    true -> nil;
                    false -> xa_be_x64_ccw_check_cold(al_cdr(Xs), HasCall)
                end
            end
    end.

%% Match a canonical epilogue `[restore each (cs . off) in cs-offs]; (1 4 5); (19 5); (21)` at the head of `xs`,
%% returning `(cons t tail-after-ret)` or nil on mismatch (wrapping in a pair so an empty tail `nil` is truthy).
xa_be_x64_ccw_match_epi(Xs, CsOffs) ->
    case (is_list(CsOffs) andalso CsOffs =/= []) of
        true -> case ((is_list(Xs) andalso Xs =/= []) andalso
            (al_car(Xs) =:= [2, al_car(al_car(CsOffs)), 5, al_cdr(al_car(CsOffs))])) of
            true -> xa_be_x64_ccw_match_epi(al_cdr(Xs), al_cdr(CsOffs));
            false -> nil
        end;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            (al_car(Xs) =:= [1, 4, 5]) andalso
            al_pairp(al_cdr(Xs)) andalso
            (al_nth(1, Xs) =:= [19, 5]) andalso
            al_pairp(al_cdr(al_cdr(Xs))) andalso
            (al_nth(2, Xs) =:= [21])) of
            true -> al_cons(true, al_cdr(al_cdr(al_cdr(Xs))));
            false -> nil
        end
    end.

%% Return the 16-bit bitmask of GPRs read or written by a non-call, non-frame instruction, or -1 if disallowed.
xa_be_x64_ccw_ins_gpr_mask(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 51; AlCase_1 =:= 191; AlCase_1 =:= 150 -> 0;
        AlCase_2 when AlCase_2 =:= 4; AlCase_2 =:= 10; AlCase_2 =:= 11; AlCase_2 =:= 12; AlCase_2 =:= 13; AlCase_2 =:= 15; AlCase_2 =:= 16; AlCase_2 =:= 31; AlCase_2 =:= 32; AlCase_2 =:= 33; AlCase_2 =:= 34; AlCase_2 =:= 35; AlCase_2 =:= 36; AlCase_2 =:= 61; AlCase_2 =:= 62; AlCase_2 =:= 70; AlCase_2 =:= 137; AlCase_2 =:= 183; AlCase_2 =:= 138; AlCase_2 =:= 207; AlCase_2 =:= 141 -> al_wrap((1 bsl (al_nth(1, Ins) band 63)));
        AlCase_3 when AlCase_3 =:= 17; AlCase_3 =:= 71; AlCase_3 =:= 79; AlCase_3 =:= 92; AlCase_3 =:= 140 -> al_wrap((1 bsl (al_nth(2, Ins) band 63)));
        AlCase_4 when AlCase_4 =:= 1; AlCase_4 =:= 22; AlCase_4 =:= 23; AlCase_4 =:= 24; AlCase_4 =:= 25; AlCase_4 =:= 26; AlCase_4 =:= 27; AlCase_4 =:= 28; AlCase_4 =:= 263; AlCase_4 =:= 29; AlCase_4 =:= 30; AlCase_4 =:= 37; AlCase_4 =:= 56; AlCase_4 =:= 69; AlCase_4 =:= 77; AlCase_4 =:= 78; AlCase_4 =:= 189; AlCase_4 =:= 139; AlCase_4 =:= 163 -> (al_wrap((1 bsl (al_nth(1, Ins) band 63))) bor al_wrap((1 bsl (al_nth(2, Ins) band 63))));
        AlCase_5 when AlCase_5 =:= 2; AlCase_5 =:= 14; AlCase_5 =:= 38; AlCase_5 =:= 135; AlCase_5 =:= 143; AlCase_5 =:= 245; AlCase_5 =:= 261 -> (al_wrap((1 bsl (al_nth(1, Ins) band 63))) bor al_wrap((1 bsl (al_nth(2, Ins) band 63))));
        AlCase_6 when AlCase_6 =:= 3; AlCase_6 =:= 39; AlCase_6 =:= 136; AlCase_6 =:= 144 -> (al_wrap((1 bsl (al_nth(1, Ins) band 63))) bor al_wrap((1 bsl (al_nth(3, Ins) band 63))));
        142 -> al_wrap((1 bsl (al_nth(1, Ins) band 63)));
        AlCase_7 when AlCase_7 =:= 76; AlCase_7 =:= 145 -> (al_wrap((1 bsl (al_nth(2, Ins) band 63))) bor al_wrap((1 bsl (al_nth(3, Ins) band 63))));
        AlCase_8 when AlCase_8 =:= 40; AlCase_8 =:= 42; AlCase_8 =:= 44; AlCase_8 =:= 187; AlCase_8 =:= 120; AlCase_8 =:= 148; AlCase_8 =:= 246; AlCase_8 =:= 247 -> (al_wrap((1 bsl (al_nth(1, Ins) band 63))) bor (al_wrap((1 bsl (al_nth(2, Ins) band 63))) bor al_wrap((1 bsl (al_nth(3, Ins) band 63)))));
        AlCase_9 when AlCase_9 =:= 41; AlCase_9 =:= 43; AlCase_9 =:= 45; AlCase_9 =:= 188; AlCase_9 =:= 190; AlCase_9 =:= 248 -> (al_wrap((1 bsl (al_nth(1, Ins) band 63))) bor (al_wrap((1 bsl (al_nth(2, Ins) band 63))) bor al_wrap((1 bsl (al_nth(3, Ins) band 63)))));
        _ -> -1
    end.

%% Validate `hot-body` (after entry param copies): zero calls, only canonical epilogue `ret` exits, only aligned 8B
%% raw `[rbp-off]` slots below `gc-floor`, and collect `(list used-mask raw-slot-map hc-tgt-map)` or nil on bail.
xa_be_x64_ccw_scan_hot(Xs, CsOffs, GcFloor, ColdLbls, HotLbls, UsedM, RawM, HcM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [UsedM, RawM, HcM];
        false ->
            EpiRes = xa_be_x64_ccw_match_epi(Xs, CsOffs),
            case (not (EpiRes =:= nil orelse EpiRes =:= [])) of
                true -> xa_be_x64_ccw_scan_hot(al_cdr(EpiRes), CsOffs, GcFloor, ColdLbls, HotLbls, (UsedM bor 1), RawM, HcM);
                false ->
                    Ins = al_car(Xs),
                    Op = al_car(Ins),
                    case ((Op =:= 9) orelse
                        (Op =:= 21) orelse
                        (Op =:= 59) orelse
                        (Op =:= 60) orelse
                        (Op =:= 75) orelse
                        (Op =:= 186) orelse
                        ((Op =:= 71) andalso ((al_nth(1, Ins) =:= 208) orelse (al_nth(1, Ins) =:= 224))) orelse
                        ((Op =:= 70) andalso (al_nth(2, Ins) =:= 224))) of
                        true -> nil;
                        false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                            true -> Tgt = al_nth(2, Ins),
                            case maps:is_key(Tgt, ColdLbls) of
                                true -> xa_be_x64_ccw_scan_hot(
                                    al_cdr(Xs),
                                    CsOffs,
                                    GcFloor,
                                    ColdLbls,
                                    HotLbls,
                                    UsedM,
                                    RawM,
                                    al_put(HcM, Tgt, true)
                                );
                                false -> case maps:is_key(Tgt, HotLbls) of
                                    true -> xa_be_x64_ccw_scan_hot(al_cdr(Xs), CsOffs, GcFloor, ColdLbls, HotLbls, UsedM, RawM, HcM);
                                    false -> nil
                                end
                            end;
                            false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                                true -> Tgt_1 = al_nth(1, Ins),
                                case maps:is_key(Tgt_1, ColdLbls) of
                                    true -> xa_be_x64_ccw_scan_hot(
                                        al_cdr(Xs),
                                        CsOffs,
                                        GcFloor,
                                        ColdLbls,
                                        HotLbls,
                                        UsedM,
                                        RawM,
                                        al_put(HcM, Tgt_1, true)
                                    );
                                    false -> case maps:is_key(Tgt_1, HotLbls) of
                                        true -> xa_be_x64_ccw_scan_hot(al_cdr(Xs), CsOffs, GcFloor, ColdLbls, HotLbls, UsedM, RawM, HcM);
                                        false -> nil
                                    end
                                end;
                                false -> case ((Op =:= 2) andalso (al_nth(2, Ins) =:= 5)) of
                                    true -> R = al_nth(1, Ins),
                                    Off = al_nth(3, Ins),
                                    case ((Off < GcFloor) andalso ((Off band 7) =:= 0) andalso (not (R =:= 4)) andalso (not (R =:= 5))) of
                                        true ->
                                            xa_be_x64_ccw_scan_hot(
                                                al_cdr(Xs),
                                                CsOffs,
                                                GcFloor,
                                                ColdLbls,
                                                HotLbls,
                                                (UsedM bor al_wrap((1 bsl (R band 63)))),
                                                al_put(RawM, Off, true),
                                                HcM
                                            );
                                        false -> nil
                                    end;
                                    false -> case ((Op =:= 3) andalso (al_nth(1, Ins) =:= 5)) of
                                        true -> Off_1 = al_nth(2, Ins),
                                        R_1 = al_nth(3, Ins),
                                        case ((Off_1 < GcFloor) andalso
                                            ((Off_1 band 7) =:= 0) andalso
                                            (not (R_1 =:= 4)) andalso
                                            (not (R_1 =:= 5))) of
                                            true ->
                                                xa_be_x64_ccw_scan_hot(
                                                    al_cdr(Xs),
                                                    CsOffs,
                                                    GcFloor,
                                                    ColdLbls,
                                                    HotLbls,
                                                    (UsedM bor al_wrap((1 bsl (R_1 band 63)))),
                                                    al_put(RawM, Off_1, true),
                                                    HcM
                                                );
                                            false -> nil
                                        end;
                                        false -> case ((Op =:= 142) andalso (al_nth(1, Ins) =:= 5)) of
                                            true -> Off_2 = al_nth(2, Ins),
                                            case ((Off_2 < GcFloor) andalso ((Off_2 band 7) =:= 0)) of
                                                true ->
                                                    xa_be_x64_ccw_scan_hot(
                                                        al_cdr(Xs),
                                                        CsOffs,
                                                        GcFloor,
                                                        ColdLbls,
                                                        HotLbls,
                                                        UsedM,
                                                        al_put(RawM, Off_2, true),
                                                        HcM
                                                    );
                                                false -> nil
                                            end;
                                            false -> Gm = xa_be_x64_ccw_ins_gpr_mask(Ins),
                                            case ((Gm < 0) orelse (not ((Gm band 48) =:= 0))) of
                                                true -> nil;
                                                false -> xa_be_x64_ccw_scan_hot(al_cdr(Xs), CsOffs, GcFloor, ColdLbls, HotLbls, (UsedM bor Gm), RawM, HcM)
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Assign free caller-saved GPRs to every saved callee-saved register in `cs-offs` (reusing untouched entry-copy
%% argument registers first so entry moves disappear completely); returns `(list cs-remap taken-m)` or nil.
xa_be_x64_ccw_assign_cs(CsOffs, EntryCopyM, UsedM, EntryArgM, TakenM, CsRemap) ->
    case (CsOffs =:= nil orelse CsOffs =:= []) of
        true -> [CsRemap, TakenM];
        false ->
            Cs = al_car(al_car(CsOffs)),
            Pref = maps:get(Cs, EntryCopyM, nil),
            PrefOk = ((not (Pref =:= nil orelse Pref =:= [])) andalso
                (((UsedM bor TakenM) band al_wrap((1 bsl (Pref band 63)))) =:= 0)),
            Pick = case al_truthy(PrefOk) of
                true -> Pref;
                false -> xa_be_x64_lv_pick_free_sc(-1, (UsedM bor (EntryArgM bor TakenM)), [10, 8, 9, 7, 6, 2, 1])
            end,
            case (Pick < 0) of
                true -> nil;
                false ->
                    xa_be_x64_ccw_assign_cs(
                        al_cdr(CsOffs),
                        EntryCopyM,
                        UsedM,
                        EntryArgM,
                        (TakenM bor al_wrap((1 bsl (Pick band 63)))),
                        al_put(CsRemap, Cs, Pick)
                    )
            end
    end.

%% Assign free caller-saved GPRs to every raw `[rbp-off]` slot in `raw-offs`; returns `raw-remap` (`off -> reg`) or nil.
xa_be_x64_ccw_assign_raw(RawOffs, UsedM, EntryArgM, TakenM, RawRemap) ->
    case (RawOffs =:= nil orelse RawOffs =:= []) of
        true -> RawRemap;
        false ->
            Off = al_car(RawOffs),
            Pick = xa_be_x64_lv_pick_free_sc(-1, (UsedM bor (EntryArgM bor TakenM)), [8, 9, 10, 7, 6, 2, 1]),
            case (Pick < 0) of
                true -> nil;
                false ->
                    xa_be_x64_ccw_assign_raw(
                        al_cdr(RawOffs),
                        UsedM,
                        EntryArgM,
                        (TakenM bor al_wrap((1 bsl (Pick band 63)))),
                        al_put(RawRemap, Off, Pick)
                    )
            end
    end.

%% Check that every cold target in `hc-m` is flags-dead on entry (safe after `pro-frame`'s `sub rsp`).
xa_be_x64_ccw_cold_fdead_ok_p(Xs, HcM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((al_car(al_car(Xs)) =:= 0) andalso maps:is_key(al_nth(1, al_car(Xs)), HcM)) of
            true -> case al_truthy(xa_be_x64_peep_flags_dead_next_p(al_cdr(Xs), nil, 12)) of
                true ->
                    xa_be_x64_ccw_cold_fdead_ok_p(al_cdr(Xs), HcM);
                false -> nil
            end;
            false -> xa_be_x64_ccw_cold_fdead_ok_p(al_cdr(Xs), HcM)
        end
    end.

%% Allocate `.Lhc_` hot-to-cold bridge labels for every target label in `tgts`.
xa_be_x64_ccw_alloc_hc(Tgts, M, Cmod) ->
    case (Tgts =:= nil orelse Tgts =:= []) of
        true -> al_cons(M, Cmod);
        false ->
            Lp = xa_cmod_label(".Lhc_", Cmod),
            xa_be_x64_ccw_alloc_hc(al_cdr(Tgts), al_put(M, al_car(Tgts), al_car(Lp)), al_cdr(Lp))
    end.

%% Return true when `r11` (bit 2048) is provably dead on entry to `xs` (checked conservatively via straight-line
%% kills/exits and `lv-in` at branch/label targets).
xa_be_x64_ccw_r11_dead_p(Xs, LvL2b, LvIn, Fuel) ->
    case ((Fuel =< 0) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= 21) of
                true -> true;
                false -> case ((Op =:= 0) orelse (Op =:= 7) orelse (Op =:= 8)) of
                    true -> Bid = maps:get(al_nth(1, Ins), LvL2b, nil),
                    ((not (Bid =:= nil orelse Bid =:= [])) andalso ((xa_be_x64_lv_get(LvIn, Bid) band 2048) =:= 0));
                    false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                        true -> Bid_1 = maps:get(al_nth(2, Ins), LvL2b, nil),
                        case (not (Bid_1 =:= nil orelse Bid_1 =:= [])) of
                            true ->
                                case ((xa_be_x64_lv_get(LvIn, Bid_1) band 2048) =:= 0) of
                                    true ->
                                        xa_be_x64_ccw_r11_dead_p(al_cdr(Xs), LvL2b, LvIn, al_wrap((Fuel - 1)));
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> case (((Op =:= 4) orelse (Op =:= 15) orelse (Op =:= 16) orelse (Op =:= 70)) andalso
                            (al_nth(1, Ins) =:= 11)) of
                            true -> true;
                            false -> case (((Op =:= 1) orelse
                                    (Op =:= 2) orelse
                                    (Op =:= 14) orelse
                                    (Op =:= 38) orelse
                                    (Op =:= 135) orelse
                                    (Op =:= 143) orelse
                                    (Op =:= 245) orelse
                                    (Op =:= 261)) andalso
                                (al_nth(1, Ins) =:= 11) andalso
                                (not (al_nth(2, Ins) =:= 11))) of
                                true -> true;
                                false -> case ((Op =:= 163) andalso (al_nth(1, Ins) =:= 11) andalso (al_nth(2, Ins) =:= 11)) of
                                    true -> true;
                                    false -> Gm = xa_be_x64_ccw_ins_gpr_mask(Ins),
                                    case ((Gm >= 0) andalso ((Gm band 2048) =:= 0)) of
                                        true -> xa_be_x64_ccw_r11_dead_p(al_cdr(Xs), LvL2b, LvIn, al_wrap((Fuel - 1)));
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Compute the union of `lv-in` register bitmasks across all cold entry labels in `tgts` (65535 if any is missing).
xa_be_x64_ccw_cold_live_u(Tgts, LvL2b, LvIn, Acc) ->
    case (Tgts =:= nil orelse Tgts =:= []) of
        true -> Acc;
        false ->
            Bid = maps:get(al_car(Tgts), LvL2b, nil),
            case (Bid =:= nil orelse Bid =:= []) of
                true -> 65535;
                false -> xa_be_x64_ccw_cold_live_u(al_cdr(Tgts), LvL2b, LvIn, (Acc bor xa_be_x64_lv_get(LvIn, Bid)))
            end
    end.

%% Compute the 16-bit mask of all hot caller-saved registers assigned in map `m`.
xa_be_x64_ccw_vals_mask(Ks, M, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xa_be_x64_ccw_vals_mask(
                al_cdr(Ks),
                M,
                (Acc bor al_wrap((1 bsl (maps:get(al_car(Ks), M, nil) band 63))))
            )
    end.

%% Rewrite `hot-body` to run 100% frameless: drop canonical epilogues, remap `cs -> hot[cs]`, promote raw slots to
%% their assigned caller-saved GPRs (folding `(2 11 5 off) (10 11 imm)` into `(10 hot[off] imm)` when `r11` is dead),
%% and redirect cold branches to `.Lhc_` bridges.
xa_be_x64_ccw_rw_hot(Xs, CsOffs, CsRemap, RawRemap, HcLblM, LvL2b, LvIn, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            EpiRes = xa_be_x64_ccw_match_epi(Xs, CsOffs),
            case (not (EpiRes =:= nil orelse EpiRes =:= [])) of
                true ->
                    xa_be_x64_ccw_rw_hot(
                        al_cdr(EpiRes),
                        CsOffs,
                        CsRemap,
                        RawRemap,
                        HcLblM,
                        LvL2b,
                        LvIn,
                        al_cons([21], Acc)
                    );
                false ->
                    Ins = al_car(Xs),
                    Op = al_car(Ins),
                    case (((Op =:= 5) orelse (Op =:= 6)) andalso maps:is_key(al_nth(2, Ins), HcLblM)) of
                        true -> xa_be_x64_ccw_rw_hot(
                            al_cdr(Xs),
                            CsOffs,
                            CsRemap,
                            RawRemap,
                            HcLblM,
                            LvL2b,
                            LvIn,
                            al_cons([Op, al_nth(1, Ins), maps:get(al_nth(2, Ins), HcLblM, nil)], Acc)
                        );
                        false -> case (((Op =:= 7) orelse (Op =:= 8)) andalso maps:is_key(al_nth(1, Ins), HcLblM)) of
                            true -> xa_be_x64_ccw_rw_hot(
                                al_cdr(Xs),
                                CsOffs,
                                CsRemap,
                                RawRemap,
                                HcLblM,
                                LvL2b,
                                LvIn,
                                al_cons([Op, maps:get(al_nth(1, Ins), HcLblM, nil)], Acc)
                            );
                            false -> case ((Op =:= 3) andalso (al_nth(1, Ins) =:= 5) andalso maps:is_key(al_nth(2, Ins), RawRemap)) of
                                true -> Hr = maps:get(al_nth(2, Ins), RawRemap, nil),
                                Sr = xa_be_x64_rcs_r(al_nth(3, Ins), CsRemap),
                                xa_be_x64_ccw_rw_hot(
                                    al_cdr(Xs),
                                    CsOffs,
                                    CsRemap,
                                    RawRemap,
                                    HcLblM,
                                    LvL2b,
                                    LvIn,
                                    case (Hr =:= Sr) of
                                        true -> Acc;
                                        false -> al_cons([1, Hr, Sr], Acc)
                                    end
                                );
                                false -> case ((Op =:= 142) andalso (al_nth(1, Ins) =:= 5) andalso maps:is_key(al_nth(2, Ins), RawRemap)) of
                                    true -> xa_be_x64_ccw_rw_hot(
                                        al_cdr(Xs),
                                        CsOffs,
                                        CsRemap,
                                        RawRemap,
                                        HcLblM,
                                        LvL2b,
                                        LvIn,
                                        al_cons([4, maps:get(al_nth(2, Ins), RawRemap, nil), al_nth(3, Ins)], Acc)
                                    );
                                    false -> case ((Op =:= 2) andalso (al_nth(2, Ins) =:= 5) andalso maps:is_key(al_nth(3, Ins), RawRemap)) of
                                        true -> Dr = xa_be_x64_rcs_r(al_nth(1, Ins), CsRemap),
                                        Hr_1 = maps:get(al_nth(3, Ins), RawRemap, nil),
                                        case ((Dr =:= 11) andalso
                                            al_pairp(al_cdr(Xs)) andalso
                                            (al_car(al_car(al_cdr(Xs))) =:= 10) andalso
                                            (al_nth(1, al_car(al_cdr(Xs))) =:= 11) andalso
                                            al_truthy(xa_be_x64_ccw_r11_dead_p(al_cdr(al_cdr(Xs)), LvL2b, LvIn, 16))) of
                                            true ->
                                                xa_be_x64_ccw_rw_hot(
                                                    al_cdr(al_cdr(Xs)),
                                                    CsOffs,
                                                    CsRemap,
                                                    RawRemap,
                                                    HcLblM,
                                                    LvL2b,
                                                    LvIn,
                                                    al_cons([10, Hr_1, al_nth(2, al_car(al_cdr(Xs)))], Acc)
                                                );
                                            false ->
                                                xa_be_x64_ccw_rw_hot(
                                                    al_cdr(Xs),
                                                    CsOffs,
                                                    CsRemap,
                                                    RawRemap,
                                                    HcLblM,
                                                    LvL2b,
                                                    LvIn,
                                                    case (Dr =:= Hr_1) of
                                                        true -> Acc;
                                                        false -> al_cons([1, Dr, Hr_1], Acc)
                                                    end
                                                )
                                        end;
                                        false -> Rw = xa_be_x64_rcs_subst_ins(Ins, CsRemap),
                                        xa_be_x64_ccw_rw_hot(
                                            al_cdr(Xs),
                                            CsOffs,
                                            CsRemap,
                                            RawRemap,
                                            HcLblM,
                                            LvL2b,
                                            LvIn,
                                            case (Rw =:= drop) of
                                                true -> Acc;
                                                false -> al_cons(Rw, Acc)
                                            end
                                        )
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Compute the 16-bit mask of all callee-saved registers present in `cs-offs`.
xa_be_x64_ccw_cs_mask(CsOffs, Acc) ->
    case (CsOffs =:= nil orelse CsOffs =:= []) of
        true -> Acc;
        false -> xa_be_x64_ccw_cs_mask(al_cdr(CsOffs), (Acc bor al_wrap((1 bsl (al_car(al_car(CsOffs)) band 63)))))
    end.

%% Return `(cons must-dm may-dm)` for one instruction masked to `cs-all-m` (conditional or unmodeled ops update may-only).
xa_be_x64_ccw_ins_cs_def(Ins, CsAllM) ->
    Op = al_car(Ins),
    case ((Op =:= 76) orelse (Op =:= 140) orelse (Op =:= 145)) of
        true -> al_cons(0, (al_wrap((1 bsl (al_nth(2, Ins) band 63))) band CsAllM));
        false -> Dm = xa_be_x64_rcs_def_mask(Ins, nil),
        case (Dm =:= 65535) of
            true -> al_cons(0, CsAllM);
            false ->
                M = (Dm band CsAllM),
                al_cons(M, M)
        end
    end.

%% Propagate one `(must, may)` state into a target label map entry, returning `(list reach-m must-m may-m chg)`.
xa_be_x64_ccw_def_edge(Lbl, CurMust, CurMay, ReachM, MustM, MayM, Chg) ->
    case (not maps:is_key(Lbl, ReachM)) of
        true -> [al_put(ReachM, Lbl, true), al_put(MustM, Lbl, CurMust), al_put(MayM, Lbl, CurMay), true];
        false ->
            Om = maps:get(Lbl, MustM, nil),
            Oy = maps:get(Lbl, MayM, nil),
            Nm = (Om band CurMust),
            Ny = (Oy bor CurMay),
            case ((Nm =:= Om) andalso (Ny =:= Oy)) of
                true -> [ReachM, MustM, MayM, Chg];
                false -> [ReachM, al_put(MustM, Lbl, Nm), al_put(MayM, Lbl, Ny), true]
            end
    end.

%% Seed `reach-m`/`must-m`/`may-m` for cold-to-hot return labels in `ch-ks` (each `.Lch_` restores all GC roots).
xa_be_x64_ccw_def_seed_ch(ChKs, CsAllM, ReachM, MustM, MayM) ->
    case (ChKs =:= nil orelse ChKs =:= []) of
        true -> [ReachM, MustM, MayM];
        false ->
            Lh = al_car(ChKs),
            xa_be_x64_ccw_def_seed_ch(
                al_cdr(ChKs),
                CsAllM,
                al_put(ReachM, Lh, true),
                al_put(MustM, Lh, CsAllM),
                al_put(MayM, Lh, CsAllM)
            )
    end.

%% Run one forward pass over `hot-body` propagating must-def and may-def masks across hot labels and `.Lhc_` edges.
xa_be_x64_ccw_def_pass(Xs, CsOffs, CsAllM, ColdLbls, HotLbls, ReachM, MustM, MayM, HcR, HcM, HcY, Reached, CurM, CurY, Chg) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [ReachM, MustM, MayM, HcR, HcM, HcY, Chg];
        false ->
            EpiRes = xa_be_x64_ccw_match_epi(Xs, CsOffs),
            case (not (EpiRes =:= nil orelse EpiRes =:= [])) of
                true ->
                    xa_be_x64_ccw_def_pass(
                        al_cdr(EpiRes),
                        CsOffs,
                        CsAllM,
                        ColdLbls,
                        HotLbls,
                        ReachM,
                        MustM,
                        MayM,
                        HcR,
                        HcM,
                        HcY,
                        nil,
                        0,
                        0,
                        Chg
                    );
                false ->
                    Ins = al_car(Xs),
                    Op = al_car(Ins),
                    case (Op =:= 0) of
                        true -> Lbl = al_nth(1, Ins),
                        U = case al_truthy(Reached) of
                            true -> xa_be_x64_ccw_def_edge(Lbl, CurM, CurY, ReachM, MustM, MayM, Chg);
                            false -> [ReachM, MustM, MayM, Chg]
                        end,
                        R1 = al_nth(0, U),
                        M1 = al_nth(1, U),
                        Y1 = al_nth(2, U),
                        C1 = al_nth(3, U),
                        Nr = maps:is_key(Lbl, R1),
                        xa_be_x64_ccw_def_pass(
                            al_cdr(Xs),
                            CsOffs,
                            CsAllM,
                            ColdLbls,
                            HotLbls,
                            R1,
                            M1,
                            Y1,
                            HcR,
                            HcM,
                            HcY,
                            Nr,
                            case al_truthy(Nr) of
                                true -> maps:get(Lbl, M1, nil);
                                false -> 0
                            end,
                            case al_truthy(Nr) of
                                true -> maps:get(Lbl, Y1, nil);
                                false -> 0
                            end,
                            C1
                        );
                        false -> case (not al_truthy(Reached)) of
                            true -> xa_be_x64_ccw_def_pass(
                                al_cdr(Xs),
                                CsOffs,
                                CsAllM,
                                ColdLbls,
                                HotLbls,
                                ReachM,
                                MustM,
                                MayM,
                                HcR,
                                HcM,
                                HcY,
                                nil,
                                0,
                                0,
                                Chg
                            );
                            false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                                true -> Tgt = al_nth(2, Ins),
                                case maps:is_key(Tgt, ColdLbls) of
                                    true -> U_1 = xa_be_x64_ccw_def_edge(Tgt, CurM, CurY, HcR, HcM, HcY, Chg),
                                    xa_be_x64_ccw_def_pass(
                                        al_cdr(Xs),
                                        CsOffs,
                                        CsAllM,
                                        ColdLbls,
                                        HotLbls,
                                        ReachM,
                                        MustM,
                                        MayM,
                                        al_nth(0, U_1),
                                        al_nth(1, U_1),
                                        al_nth(2, U_1),
                                        true,
                                        CurM,
                                        CurY,
                                        al_nth(3, U_1)
                                    );
                                    false -> case maps:is_key(Tgt, HotLbls) of
                                        true -> U_2 = xa_be_x64_ccw_def_edge(Tgt, CurM, CurY, ReachM, MustM, MayM, Chg),
                                        xa_be_x64_ccw_def_pass(
                                            al_cdr(Xs),
                                            CsOffs,
                                            CsAllM,
                                            ColdLbls,
                                            HotLbls,
                                            al_nth(0, U_2),
                                            al_nth(1, U_2),
                                            al_nth(2, U_2),
                                            HcR,
                                            HcM,
                                            HcY,
                                            true,
                                            CurM,
                                            CurY,
                                            al_nth(3, U_2)
                                        );
                                        false -> xa_be_x64_ccw_def_pass(
                                            al_cdr(Xs),
                                            CsOffs,
                                            CsAllM,
                                            ColdLbls,
                                            HotLbls,
                                            ReachM,
                                            MustM,
                                            MayM,
                                            HcR,
                                            HcM,
                                            HcY,
                                            true,
                                            CurM,
                                            CurY,
                                            Chg
                                        )
                                    end
                                end;
                                false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                                    true -> Tgt_1 = al_nth(1, Ins),
                                    case maps:is_key(Tgt_1, ColdLbls) of
                                        true -> U_3 = xa_be_x64_ccw_def_edge(Tgt_1, CurM, CurY, HcR, HcM, HcY, Chg),
                                        xa_be_x64_ccw_def_pass(
                                            al_cdr(Xs),
                                            CsOffs,
                                            CsAllM,
                                            ColdLbls,
                                            HotLbls,
                                            ReachM,
                                            MustM,
                                            MayM,
                                            al_nth(0, U_3),
                                            al_nth(1, U_3),
                                            al_nth(2, U_3),
                                            nil,
                                            0,
                                            0,
                                            al_nth(3, U_3)
                                        );
                                        false -> case maps:is_key(Tgt_1, HotLbls) of
                                            true -> U_4 = xa_be_x64_ccw_def_edge(Tgt_1, CurM, CurY, ReachM, MustM, MayM, Chg),
                                            xa_be_x64_ccw_def_pass(
                                                al_cdr(Xs),
                                                CsOffs,
                                                CsAllM,
                                                ColdLbls,
                                                HotLbls,
                                                al_nth(0, U_4),
                                                al_nth(1, U_4),
                                                al_nth(2, U_4),
                                                HcR,
                                                HcM,
                                                HcY,
                                                nil,
                                                0,
                                                0,
                                                al_nth(3, U_4)
                                            );
                                            false -> xa_be_x64_ccw_def_pass(
                                                al_cdr(Xs),
                                                CsOffs,
                                                CsAllM,
                                                ColdLbls,
                                                HotLbls,
                                                ReachM,
                                                MustM,
                                                MayM,
                                                HcR,
                                                HcM,
                                                HcY,
                                                nil,
                                                0,
                                                0,
                                                Chg
                                            )
                                        end
                                    end;
                                    false -> case ((Op =:= 21) orelse (Op =:= 60) orelse (Op =:= 75)) of
                                        true -> xa_be_x64_ccw_def_pass(
                                            al_cdr(Xs),
                                            CsOffs,
                                            CsAllM,
                                            ColdLbls,
                                            HotLbls,
                                            ReachM,
                                            MustM,
                                            MayM,
                                            HcR,
                                            HcM,
                                            HcY,
                                            nil,
                                            0,
                                            0,
                                            Chg
                                        );
                                        false -> D = xa_be_x64_ccw_ins_cs_def(Ins, CsAllM),
                                        xa_be_x64_ccw_def_pass(
                                            al_cdr(Xs),
                                            CsOffs,
                                            CsAllM,
                                            ColdLbls,
                                            HotLbls,
                                            ReachM,
                                            MustM,
                                            MayM,
                                            HcR,
                                            HcM,
                                            HcY,
                                            true,
                                            (CurM bor al_car(D)),
                                            (CurY bor al_cdr(D)),
                                            Chg
                                        )
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Iterate the forward must-def/may-def pass on `hot-body` to fixpoint (bounded by `fuel`); returns `(list hc-r hc-m hc-y)` or nil.
xa_be_x64_ccw_def_fix(HotBody, CsOffs, CsAllM, ColdLbls, HotLbls, ReachM, MustM, MayM, HcR, HcM, HcY, Fuel) ->
    case (Fuel =< 0) of
        true -> nil;
        false ->
            R = xa_be_x64_ccw_def_pass(
                HotBody,
                CsOffs,
                CsAllM,
                ColdLbls,
                HotLbls,
                ReachM,
                MustM,
                MayM,
                HcR,
                HcM,
                HcY,
                true,
                0,
                0,
                nil
            ),
            case al_truthy(al_nth(6, R)) of
                true ->
                    xa_be_x64_ccw_def_fix(
                        HotBody,
                        CsOffs,
                        CsAllM,
                        ColdLbls,
                        HotLbls,
                        al_nth(0, R),
                        al_nth(1, R),
                        al_nth(2, R),
                        al_nth(3, R),
                        al_nth(4, R),
                        al_nth(5, R),
                        al_wrap((Fuel - 1))
                    );
                false -> [al_nth(3, R), al_nth(4, R), al_nth(5, R)]
            end
    end.

%% Verify no `.Lhc_` bridge has a live `cs` root that is only partially defined across incoming hot paths (`may && !must`).
xa_be_x64_ccw_hc_defs_ok_p(Tgts, CsAllM, LblToBid, LiveInM, HcR, HcM, HcY) ->
    case (Tgts =:= nil orelse Tgts =:= []) of
        true -> true;
        false ->
            Lc = al_car(Tgts),
            Bid = maps:get(Lc, LblToBid, nil),
            Lr0 = case (Bid =:= nil orelse Bid =:= []) of
                true -> nil;
                false -> xa_be_x64_lv_get(LiveInM, Bid)
            end,
            LiveLc = case (Lr0 =:= nil orelse Lr0 =:= []) of
                true -> 65535;
                false -> Lr0
            end,
            MustLc = case maps:is_key(Lc, HcR) of
                true -> maps:get(Lc, HcM, nil);
                false -> 0
            end,
            MayLc = case maps:is_key(Lc, HcR) of
                true -> maps:get(Lc, HcY, nil);
                false -> 0
            end,
            Partial = ((LiveLc band CsAllM) band (MayLc band (MustLc bxor 65535))),
            case (Partial =:= 0) of
                true -> xa_be_x64_ccw_hc_defs_ok_p(al_cdr(Tgts), CsAllM, LblToBid, LiveInM, HcR, HcM, HcY);
                false -> nil
            end
    end.

%% Emit `.Lhc_` hot-to-cold bridge stubs: run `pro-frame`, populate live and definitely-defined `cs` roots from `hot[cs]`
%% (or tagged nil 7 when dead or never written on hot paths into `Lc` for GC safety), spill promoted raw regs, and jump to `Lc`.
xa_be_x64_ccw_hc_cs_moves(CsOffs, CsRemap, LiveLc, MustLc, Acc) ->
    case (CsOffs =:= nil orelse CsOffs =:= []) of
        true -> Acc;
        false ->
            Cs = al_car(al_car(CsOffs)),
            Bit = al_wrap((1 bsl (Cs band 63))),
            CopyP = ((not ((LiveLc band Bit) =:= 0)) andalso (not ((MustLc band Bit) =:= 0))),
            xa_be_x64_ccw_hc_cs_moves(
                al_cdr(CsOffs),
                CsRemap,
                LiveLc,
                MustLc,
                al_cons(case al_truthy(CopyP) of
                    true -> [1, Cs, maps:get(Cs, CsRemap, nil)];
                    false -> [4, Cs, 7]
                end, Acc)
            )
    end.

%% Emit raw-slot spill stores `(3 5 off hot[off])` inside a `.Lhc_` bridge stub.
xa_be_x64_ccw_hc_raw_moves(RawOffs, RawRemap, Acc) ->
    case (RawOffs =:= nil orelse RawOffs =:= []) of
        true -> Acc;
        false ->
            Off = al_car(RawOffs),
            xa_be_x64_ccw_hc_raw_moves(
                al_cdr(RawOffs),
                RawRemap,
                al_cons([3, 5, Off, maps:get(Off, RawRemap, nil)], Acc)
            )
    end.

%% Build all `.Lhc_` hot-to-cold bridge stubs for targets in `tgts`.
xa_be_x64_ccw_build_hc(Tgts, ProFrame, CsOffs, CsRemap, RawOffs, RawRemap, HcLblM, LblToBid, LiveInM, HcR, HcM, Acc) ->
    case (Tgts =:= nil orelse Tgts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Lc = al_car(Tgts),
            Bid = maps:get(Lc, LblToBid, nil),
            Lr0 = case (Bid =:= nil orelse Bid =:= []) of
                true -> nil;
                false -> xa_be_x64_lv_get(LiveInM, Bid)
            end,
            A3 = xa_be_x64_ccw_hc_raw_moves(
                RawOffs,
                RawRemap,
                xa_be_x64_ccw_hc_cs_moves(
                    CsOffs,
                    CsRemap,
                    case (Lr0 =:= nil orelse Lr0 =:= []) of
                        true -> 65535;
                        false -> Lr0
                    end,
                    case maps:is_key(Lc, HcR) of
                        true -> maps:get(Lc, HcM, nil);
                        false -> 0
                    end,
                    xa_rev_prepend(ProFrame, al_cons([0, maps:get(Lc, HcLblM, nil)], Acc))
                )
            ),
            xa_be_x64_ccw_build_hc(
                al_cdr(Tgts),
                ProFrame,
                CsOffs,
                CsRemap,
                RawOffs,
                RawRemap,
                HcLblM,
                LblToBid,
                LiveInM,
                HcR,
                HcM,
                al_cons([7, Lc], A3)
            )
    end.

%% Rewrite `cold-ir` redirecting every jump/jcc targeting a hot label `Lh` to a shared `.Lch_` return-to-hot bridge.
xa_be_x64_ccw_rw_cold(Xs, HotLbls, ChM, Cmod, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [lists:reverse(Acc), ChM, Cmod];
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            JccP = ((Op =:= 5) orelse (Op =:= 6)),
            Lh = case al_truthy(JccP) of
                true -> al_nth(2, Ins);
                false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                    true -> al_nth(1, Ins);
                    false -> nil
                end
            end,
            case ((not (Lh =:= nil orelse Lh =:= [])) andalso maps:is_key(Lh, HotLbls)) of
                true ->
                    HasP = maps:is_key(Lh, ChM),
                    Lp = case al_truthy(HasP) of
                        true -> al_cons(maps:get(Lh, ChM, nil), Cmod);
                        false -> xa_cmod_label(".Lch_", Cmod)
                    end,
                    Blbl = al_car(Lp),
                    xa_be_x64_ccw_rw_cold(
                        al_cdr(Xs),
                        HotLbls,
                        case al_truthy(HasP) of
                            true -> ChM;
                            false -> al_put(ChM, Lh, Blbl)
                        end,
                        al_cdr(Lp),
                        al_cons(case al_truthy(JccP) of
                            true -> [Op, al_nth(1, Ins), Blbl];
                            false -> [Op, Blbl]
                        end, Acc)
                    );
                false -> xa_be_x64_ccw_rw_cold(al_cdr(Xs), HotLbls, ChM, Cmod, al_cons(Ins, Acc))
            end
    end.

%% Emit cold-to-hot moves `(1 hot[cs] cs)` inside a `.Lch_` bridge stub (flag-free).
xa_be_x64_ccw_ch_cs_moves(CsOffs, CsRemap, Acc) ->
    case (CsOffs =:= nil orelse CsOffs =:= []) of
        true -> Acc;
        false ->
            Cs = al_car(al_car(CsOffs)),
            xa_be_x64_ccw_ch_cs_moves(
                al_cdr(CsOffs),
                CsRemap,
                al_cons([1, maps:get(Cs, CsRemap, nil), Cs], Acc)
            )
    end.

%% Emit cold-to-hot raw slot reloads `(2 hot[off] 5 off)` inside a `.Lch_` bridge stub (flag-free).
xa_be_x64_ccw_ch_raw_moves(RawOffs, RawRemap, Acc) ->
    case (RawOffs =:= nil orelse RawOffs =:= []) of
        true -> Acc;
        false ->
            Off = al_car(RawOffs),
            xa_be_x64_ccw_ch_raw_moves(
                al_cdr(RawOffs),
                RawRemap,
                al_cons([2, maps:get(Off, RawRemap, nil), 5, Off], Acc)
            )
    end.

%% Emit canonical callee-saved restores `(2 cs 5 save-off)` inside a `.Lch_` bridge stub (flag-free).
xa_be_x64_ccw_ch_restores(CsOffs, Acc) ->
    case (CsOffs =:= nil orelse CsOffs =:= []) of
        true -> Acc;
        false ->
            P = al_car(CsOffs),
            xa_be_x64_ccw_ch_restores(al_cdr(CsOffs), al_cons([2, al_car(P), 5, al_cdr(P)], Acc))
    end.

%% Build all `.Lch_` cold-to-hot return bridge stubs (100% flag-preserving: moves + restores + mov rsp,rbp + pop rbp).
xa_be_x64_ccw_build_ch(Lhs, ChM, CsOffs, CsRemap, RawOffs, RawRemap, Acc) ->
    case (Lhs =:= nil orelse Lhs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Lh = al_car(Lhs),
            Blbl = maps:get(Lh, ChM, nil),
            A4 = xa_be_x64_ccw_ch_restores(
                CsOffs,
                xa_be_x64_ccw_ch_raw_moves(
                    RawOffs,
                    RawRemap,
                    xa_be_x64_ccw_ch_cs_moves(CsOffs, CsRemap, al_cons([0, Blbl], Acc))
                )
            ),
            xa_be_x64_ccw_build_ch(
                al_cdr(Lhs),
                ChM,
                CsOffs,
                CsRemap,
                RawOffs,
                RawRemap,
                [[7, Lh] | [[19, 5] | al_cons([1, 4, 5], A4)]]
            )
    end.

%% Drop running-count `[rbp-8]` header stores `(142 5 -8 _)` from `cold-ir` once `.Lhc_` pushes full `n-tot`.
% local
xa_be_x64_ccw_strip_hdr_st(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            xa_be_x64_ccw_strip_hdr_st(
                al_cdr(Xs),
                case ((al_car(Ins) =:= 142) andalso (al_nth(1, Ins) =:= 5) andalso (al_nth(2, Ins) =:= -8)) of
                    true -> Acc;
                    false -> al_cons(Ins, Acc)
                end
            )
    end.

%% Verify fail-closed that cold-only extra GC slots `[gc-floor .. extra-hi)` in `cold-ir` are never read before
%% being written in the same straight-line cold block and that every cold `call` has `[rbp-8]` updated to cover them.
xa_be_x64_ccw_cold_gcs_ok_p(Xs, GcFloor, ExtraHi, WrM, MaxK, CurHdr) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 0) orelse (Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 21) orelse (Op =:= 75)) of
                true -> xa_be_x64_ccw_cold_gcs_ok_p(al_cdr(Xs), GcFloor, ExtraHi, #{}, 0, 0);
                false -> case ((Op =:= 142) andalso
                    (al_nth(1, Ins) =:= 5) andalso
                    (al_nth(2, Ins) =:= -8) andalso
                    is_number(al_nth(3, Ins))) of
                    true -> xa_be_x64_ccw_cold_gcs_ok_p(al_cdr(Xs), GcFloor, ExtraHi, WrM, MaxK, al_nth(3, Ins));
                    false -> case ((Op =:= 3) andalso (al_nth(1, Ins) =:= 5) andalso (al_nth(2, Ins) =:= -8)) of
                        true -> nil;
                        false -> case (((Op =:= 3) orelse (Op =:= 142)) andalso
                            (al_nth(1, Ins) =:= 5) andalso
                            (al_nth(2, Ins) >= GcFloor) andalso
                            (al_nth(2, Ins) < ExtraHi)) of
                            true -> Off = al_nth(2, Ins),
                            K = al_wrap((al_wrap(al_div(al_wrap((0 - Off)), 8)) - 1)),
                            xa_be_x64_ccw_cold_gcs_ok_p(
                                al_cdr(Xs),
                                GcFloor,
                                ExtraHi,
                                al_put(WrM, Off, true),
                                case (K > MaxK) of
                                    true -> K;
                                    false -> MaxK
                                end,
                                CurHdr
                            );
                            false -> case (((Op =:= 2) orelse
                                    (Op =:= 38) orelse
                                    (Op =:= 135) orelse
                                    (Op =:= 143) orelse
                                    (Op =:= 245) orelse
                                    (Op =:= 261)) andalso
                                (al_nth(2, Ins) =:= 5) andalso
                                (al_nth(3, Ins) >= GcFloor) andalso
                                (al_nth(3, Ins) < ExtraHi)) of
                                true -> case maps:is_key(al_nth(3, Ins), WrM) of
                                    true -> xa_be_x64_ccw_cold_gcs_ok_p(al_cdr(Xs), GcFloor, ExtraHi, WrM, MaxK, CurHdr);
                                    false -> nil
                                end;
                                false -> case ((Op =:= 9) andalso (MaxK > 0) andalso (CurHdr < MaxK)) of
                                    true -> nil;
                                    false -> case al_truthy(case Op of
                                        14 -> ((al_nth(2, Ins) =:= 5) andalso (al_nth(3, Ins) >= GcFloor) andalso (al_nth(3, Ins) < ExtraHi));
                                        AlCase_1 when AlCase_1 =:= 39; AlCase_1 =:= 72; AlCase_1 =:= 73; AlCase_1 =:= 74; AlCase_1 =:= 96; AlCase_1 =:= 98; AlCase_1 =:= 115; AlCase_1 =:= 136; AlCase_1 =:= 144; AlCase_1 =:= 151 -> (al_nth(1, Ins) =:= 5);
                                        AlCase_2 when AlCase_2 =:= 81; AlCase_2 =:= 95; AlCase_2 =:= 97; AlCase_2 =:= 114 -> (al_nth(2, Ins) =:= 5);
                                        AlCase_3 when AlCase_3 =:= 40; AlCase_3 =:= 42; AlCase_3 =:= 44; AlCase_3 =:= 120; AlCase_3 =:= 148; AlCase_3 =:= 187; AlCase_3 =:= 196; AlCase_3 =:= 197; AlCase_3 =:= 210 -> ((al_nth(2, Ins) =:= 5) orelse (al_nth(3, Ins) =:= 5));
                                        AlCase_4 when AlCase_4 =:= 41; AlCase_4 =:= 43; AlCase_4 =:= 45; AlCase_4 =:= 188; AlCase_4 =:= 190; AlCase_4 =:= 211 -> ((al_nth(1, Ins) =:= 5) orelse (al_nth(2, Ins) =:= 5));
                                        _ -> nil
                                    end) of
                                        true -> nil;
                                        false -> xa_be_x64_ccw_cold_gcs_ok_p(al_cdr(Xs), GcFloor, ExtraHi, WrM, MaxK, CurHdr)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Cold-call frameless hot-path shrink-wrapping: for functions whose `call` instructions live exclusively in the
%% out-of-line cold suffix (`gcd-cold-m`), remap callee-saved roots and raw slots in the call-free hot path into free
%% caller-saved GPRs, run the hot path 100% frameless, and construct/tear down the canonical counted/uncounted frame
%% strictly on hot<->cold bridge edges (supporting zero-CS and cold-safepoint GC save-slot frames).
xa_be_x64_cold_call_wrap(Ir, AirLFn, Fr, GcdColdM, CloSelfVids, HasJtblP, HasFpGetP, CallArityM, Cmod) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse
        al_truthy(xa_be_x64_fr_frameless_p(Fr)) orelse
        (GcdColdM =:= nil orelse GcdColdM =:= []) orelse
        (al_len(GcdColdM) =:= 0) orelse
        al_truthy(HasJtblP) orelse
        al_truthy(HasFpGetP) orelse
        (not al_null(xa_be_x64_fr_prof_fid(Fr))) orelse
        al_truthy(xa_be_x64_fr_has_simd(Fr)) orelse
        (xa_be_x64_fr_alloca_base(Fr) < 0) orelse
        (is_list(CloSelfVids) andalso CloSelfVids =/= []) orelse
        ((not (AirLFn =:= nil orelse AirLFn =:= [])) andalso
            al_truthy(begin
                Rg = xa_be_x64_ret_gpr_count(xa_air_fn_rets(AirLFn), 0),
                ((Rg >= 2) andalso
                    (not (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(AirLFn), "raw-mv")) andalso
                        (Rg =< 4) andalso
                        al_null(xa_be_x64_fr_saved_roots(Fr)))))
            end)) orelse
        ((not (Cmod =:= nil orelse Cmod =:= [])) andalso
            al_truthy(xa_tgt_win64_abi_p(xa_cmod_target_desc(Cmod)))) orelse
        al_truthy(xa_cmod_sandbox_p(Cmod))) of
        true -> al_cons(Ir, Cmod);
        false ->
            Pk = xa_be_x64_count_params_kinds(xa_air_fn_params(AirLFn), 0, 0),
            Gcnt = al_car(Pk),
            Sc = case (Gcnt =< 6) of
                true -> xa_be_x64_ccw_split_cold(Ir, GcdColdM, nil);
                false -> nil
            end,
            case (Sc =:= nil orelse Sc =:= []) of
                true -> al_cons(Ir, Cmod);
                false ->
                    HotIr = al_car(Sc),
                    ColdIr = al_cdr(Sc),
                    case (not al_truthy(xa_be_x64_ccw_check_cold(ColdIr, nil))) of
                        true -> al_cons(Ir, Cmod);
                        false ->
                            Sp = xa_be_x64_ccw_split_pro(HotIr, 0, nil, nil, 0, nil),
                            case (Sp =:= nil orelse Sp =:= []) of
                                true -> al_cons(Ir, Cmod);
                                false ->
                                    PrePro = al_nth(0, Sp),
                                    ProFrame = al_nth(1, Sp),
                                    HotBody = al_nth(2, Sp),
                                    CsOffs = al_nth(3, Sp),
                                    KCs = xa_list_len(CsOffs),
                                    NTot = xa_be_x64_fr_n_tot(Fr),
                                    UnrollP = case al_truthy(xa_be_x64_fr_counted_p(Fr)) of true -> (NTot > KCs); false -> nil end,
                                    ProUse = case al_truthy(UnrollP) of
                                        true -> xa_be_x64_ccw_unroll_gcd_pro(ProFrame, NTot, al_wrap((NTot - KCs)), nil);
                                        false -> ProFrame
                                    end,
                                    GcFloor = case al_truthy(xa_be_x64_fr_counted_p(Fr)) of
                                        true -> al_wrap((-8 - al_wrap((8 * NTot))));
                                        false -> al_wrap((-8 - al_wrap((8 * KCs))))
                                    end,
                                    ExtraGcOk = case (not (ProUse =:= nil orelse ProUse =:= [])) of
                                        true ->
                                            case (not al_truthy(UnrollP)) of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    xa_be_x64_ccw_cold_gcs_ok_p(ColdIr, GcFloor, al_wrap((-8 - al_wrap((8 * KCs)))), #{}, 0, 0)
                                            end;
                                        false -> nil
                                    end,
                                    CsSet = xa_be_x64_ccw_cs_set(CsOffs, #{}),
                                    Ec = xa_be_x64_ccw_peel_entry_copies(HotBody, CsSet, #{}),
                                    EntryCopyM = al_car(Ec),
                                    HotAfterEc = al_cdr(Ec),
                                    HotLbls = xa_be_x64_ccw_collect_lbls(HotBody, #{}),
                                    ColdLbls = xa_be_x64_ccw_collect_lbls(ColdIr, #{}),
                                    Hs = case al_truthy(ExtraGcOk) of
                                        true -> xa_be_x64_ccw_scan_hot(HotAfterEc, CsOffs, GcFloor, ColdLbls, HotLbls, 0, #{}, #{});
                                        false -> nil
                                    end,
                                    case ((Hs =:= nil orelse Hs =:= []) orelse (al_len(al_nth(2, Hs)) =:= 0)) of
                                        true -> al_cons(Ir, Cmod);
                                        false ->
                                            UsedM0 = al_nth(0, Hs),
                                            RawM = al_nth(1, Hs),
                                            HcM = al_nth(2, Hs),
                                            Rg_1 = case (AirLFn =:= nil orelse AirLFn =:= []) of
                                                true -> 0;
                                                false -> xa_be_x64_ret_gpr_count(xa_air_fn_rets(AirLFn), 0)
                                            end,
                                            UsedM = (UsedM0 bor case (Rg_1 >= 4) of
    true -> 262;
    false -> case (Rg_1 =:= 3) of
        true -> 6;
        false -> case (Rg_1 =:= 2) of
            true -> 4;
            false -> 0
        end
    end
end),
                                            EntryArgM = xa_be_x64_ccw_entry_mask(Gcnt),
                                            Ca = xa_be_x64_ccw_assign_cs(CsOffs, EntryCopyM, UsedM, EntryArgM, 0, #{}),
                                            case (Ca =:= nil orelse Ca =:= []) of
                                                true -> al_cons(Ir, Cmod);
                                                false ->
                                                    CsRemap = al_nth(0, Ca),
                                                    TakenM = al_nth(1, Ca),
                                                    RawOffs = maps:keys(RawM),
                                                    RawRemap = xa_be_x64_ccw_assign_raw(RawOffs, UsedM, EntryArgM, TakenM, #{}),
                                                    case ((RawRemap =:= nil orelse RawRemap =:= []) orelse
                                                        (not al_truthy(xa_be_x64_ccw_cold_fdead_ok_p(ColdIr, HcM)))) of
                                                        true -> al_cons(Ir, Cmod);
                                                        false ->
                                                            LvSp = xa_be_x64_lv_split(Ir, nil, nil, 0, nil, nil, nil, nil, nil, #{}),
                                                            LvBlksRaw = al_nth(0, LvSp),
                                                            LvL2b = al_nth(1, LvSp),
                                                            LvRmask = case (al_truthy(al_nth(2, LvSp)) orelse
                                                                ((not (AirLFn =:= nil orelse AirLFn =:= [])) andalso
                                                                    (xa_be_x64_ret_gpr_count(xa_air_fn_rets(AirLFn), 0) >= 2))) of
                                                                true -> 61759;
                                                                false -> 61497
                                                            end,
                                                            LvBlks = case (LvBlksRaw =:= nil orelse LvBlksRaw =:= []) of
                                                                true -> nil;
                                                                false -> xa_be_x64_lv_prep_blks(LvBlksRaw, LvL2b, CallArityM, LvRmask, nil)
                                                            end,
                                                            LvIn = case (LvBlks =:= nil orelse LvBlks =:= []) of
                                                                true -> nil;
                                                                false -> xa_be_x64_lv_solve(LvBlks, al_len(LvBlks))
                                                            end,
                                                            case (LvIn =:= nil orelse LvIn =:= []) of
                                                                true -> al_cons(Ir, Cmod);
                                                                false ->
                                                                    HcTgts = maps:keys(HcM),
                                                                    AllHotM = (TakenM bor xa_be_x64_ccw_vals_mask(RawOffs, RawRemap, 0)),
                                                                    ColdLu = xa_be_x64_ccw_cold_live_u(HcTgts, LvL2b, LvIn, 0),
                                                                    case (not ((ColdLu band (AllHotM band EntryArgM)) =:= 0)) of
                                                                        true -> al_cons(Ir, Cmod);
                                                                        false ->
                                                                            Ha = xa_be_x64_ccw_alloc_hc(HcTgts, #{}, Cmod),
                                                                            HcLblM = al_car(Ha),
                                                                            Cmod1 = al_cdr(Ha),
                                                                            Cr = xa_be_x64_ccw_rw_cold(ColdIr, HotLbls, #{}, Cmod1, nil),
                                                                            ColdRw0 = al_nth(0, Cr),
                                                                            ChM = al_nth(1, Cr),
                                                                            Cmod2 = al_nth(2, Cr),
                                                                            ColdRw = case al_truthy(UnrollP) of
                                                                                true -> xa_be_x64_ccw_strip_hdr_st(ColdRw0, nil);
                                                                                false -> ColdRw0
                                                                            end,
                                                                            CsAllM = xa_be_x64_ccw_cs_mask(CsOffs, 0),
                                                                            SeedCh = xa_be_x64_ccw_def_seed_ch(maps:keys(ChM), CsAllM, #{}, #{}, #{}),
                                                                            Hdefs = xa_be_x64_ccw_def_fix(
                                                                                HotBody,
                                                                                CsOffs,
                                                                                CsAllM,
                                                                                ColdLbls,
                                                                                HotLbls,
                                                                                al_nth(0, SeedCh),
                                                                                al_nth(1, SeedCh),
                                                                                al_nth(2, SeedCh),
                                                                                #{},
                                                                                #{},
                                                                                #{},
                                                                                16
                                                                            ),
                                                                            case ((Hdefs =:= nil orelse Hdefs =:= []) orelse
                                                                                (not al_truthy(xa_be_x64_ccw_hc_defs_ok_p(
                                                                                    HcTgts,
                                                                                    CsAllM,
                                                                                    LvL2b,
                                                                                    LvIn,
                                                                                    al_nth(0, Hdefs),
                                                                                    al_nth(1, Hdefs),
                                                                                    al_nth(2, Hdefs)
                                                                                )))) of
                                                                                true -> al_cons(Ir, Cmod);
                                                                                false ->
                                                                                    HotRw = xa_be_x64_ccw_rw_hot(HotBody, CsOffs, CsRemap, RawRemap, HcLblM, LvL2b, LvIn, nil),
                                                                                    HcBr = xa_be_x64_ccw_build_hc(
                                                                                        HcTgts,
                                                                                        ProUse,
                                                                                        CsOffs,
                                                                                        CsRemap,
                                                                                        RawOffs,
                                                                                        RawRemap,
                                                                                        HcLblM,
                                                                                        LvL2b,
                                                                                        LvIn,
                                                                                        al_nth(0, Hdefs),
                                                                                        al_nth(1, Hdefs),
                                                                                        nil
                                                                                    ),
                                                                                    ChBr = xa_be_x64_ccw_build_ch(maps:keys(ChM), ChM, CsOffs, CsRemap, RawOffs, RawRemap, nil),
                                                                                    OutIr = xa_append_fast(PrePro, xa_append_fast(HotRw, xa_append_fast(HcBr, xa_append_fast(ColdRw, ChBr)))),
                                                                                    al_cons(OutIr, Cmod2)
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

%% True when GPR `r` is one of the five x86-64 callee-saved registers (rbx, r12..r15) in a `no-tc` function.
% local
xa_be_x64_crf_cs_p(R) ->
    ((R =:= 3) orelse (R =:= 12) orelse (R =:= 13) orelse (R =:= 14) orelse (R =:= 15)).

%% Match consecutive prologue callee-saved stores `(3 5 off r)` (distinct cs regs, off < -8); returns `(saves . rest)`.
% local
xa_be_x64_crf_match_saves(Xs, Seen, Acc) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        al_pairp(al_car(Xs)) andalso
        (al_car(al_car(Xs)) =:= 3) andalso
        (al_nth(1, al_car(Xs)) =:= 5) andalso
        (al_nth(2, al_car(Xs)) < -8) andalso
        al_truthy(xa_be_x64_crf_cs_p(al_nth(3, al_car(Xs)))) andalso
        (not maps:is_key(al_nth(3, al_car(Xs)), Seen))) of
        true ->
            Off = al_nth(2, al_car(Xs)),
            R = al_nth(3, al_car(Xs)),
            xa_be_x64_crf_match_saves(al_cdr(Xs), al_put(Seen, R, true), al_cons(al_cons(Off, R), Acc));
        false -> al_cons(lists:reverse(Acc), Xs)
    end.

%% Match canonical uncounted prologue `(18 5) (1 5 4) (20 hdr) [(12 4 sub-k)] [(3 5 off r)...]`; returns `(saves . rest)` or nil.
% local
xa_be_x64_crf_match_pro(Xs) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        (al_car(Xs) =:= [18, 5]) andalso
        al_pairp(al_cdr(Xs)) andalso
        (al_car(al_cdr(Xs)) =:= [1, 5, 4]) andalso
        al_pairp(al_cdr(al_cdr(Xs))) andalso
        al_pairp(al_car(al_cdr(al_cdr(Xs)))) andalso
        (al_car(al_car(al_cdr(al_cdr(Xs)))) =:= 20)) of
        true ->
            R0 = al_cdr(al_cdr(al_cdr(Xs))),
            R1 = case ((is_list(R0) andalso R0 =/= []) andalso
                al_pairp(al_car(R0)) andalso
                (al_car(al_car(R0)) =:= 12) andalso
                (al_nth(1, al_car(R0)) =:= 4)) of
                true -> al_cdr(R0);
                false -> R0
            end,
            xa_be_x64_crf_match_saves(R1, #{}, nil);
        false -> nil
    end.

%% Match exact epilogue restore sequence for `saves` followed by `(1 4 5) (19 5) (21)`; returns tail starting at `(21)` or nil.
% local
xa_be_x64_crf_match_epi(Xs, Saves) ->
    case (Saves =:= nil orelse Saves =:= []) of
        true ->
            case ((is_list(Xs) andalso Xs =/= []) andalso
                (al_car(Xs) =:= [1, 4, 5]) andalso
                al_pairp(al_cdr(Xs)) andalso
                (al_car(al_cdr(Xs)) =:= [19, 5]) andalso
                al_pairp(al_cdr(al_cdr(Xs))) andalso
                (al_car(al_cdr(al_cdr(Xs))) =:= [21])) of
                true -> al_cdr(al_cdr(Xs));
                false -> nil
            end;
        false ->
            Sv = al_car(Saves),
            case ((is_list(Xs) andalso Xs =/= []) andalso
                al_pairp(al_car(Xs)) andalso
                (al_car(al_car(Xs)) =:= 2) andalso
                (al_nth(1, al_car(Xs)) =:= al_cdr(Sv)) andalso
                (al_nth(2, al_car(Xs)) =:= 5) andalso
                (al_nth(3, al_car(Xs)) =:= al_car(Sv))) of
                true -> xa_be_x64_crf_match_epi(al_cdr(Xs), al_cdr(Saves));
                false -> xa_be_x64_crf_match_epi(Xs, al_cdr(Saves))
            end
    end.

%% True when any integer register operand of `ins` touches `rsp` (4) or `rbp` (5), or the op is stack/indirect/syscall
%% or an unlisted 0-operand instruction (e.g. `cpuid` 103, `rep movs` 54/55).
% local
xa_be_x64_crf_bad_ins_p(Ins) ->
    Op = al_car(Ins),
    case ((Op =:= 0) orelse
        (Op =:= 5) orelse
        (Op =:= 6) orelse
        (Op =:= 7) orelse
        (Op =:= 8) orelse
        (Op =:= 9) orelse
        (Op =:= 21) orelse
        (Op =:= 50) orelse
        (Op =:= 51) orelse
        (Op =:= 52) orelse
        (Op =:= 75) orelse
        (Op =:= 150) orelse
        (Op =:= 186) orelse
        (Op =:= 191)) of
        true -> nil;
        false -> case ((Op =:= 18) orelse
            (Op =:= 19) orelse
            (Op =:= 20) orelse
            (Op =:= 53) orelse
            (Op =:= 54) orelse
            (Op =:= 55) orelse
            (Op =:= 243) orelse
            (Op =:= 244) orelse
            (Op =:= 59) orelse
            (Op =:= 60) orelse
            (Op =:= 103) orelse
            al_null(al_cdr(Ins))) of
            true -> true;
            false -> xa_be_x64_crf_any_spbp_p(al_cdr(Ins), Op, 1)
        end
    end.

%% True when any GPR-typed operand position of `ins` (starting at 1-based position `p`) is 4 (`rsp`) or 5 (`rbp`).
% local
xa_be_x64_crf_any_spbp_p(Args, Op, P) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> nil;
        false ->
            A = al_car(Args),
            IsReg = case is_number(A) of
                true ->
                    case Op of
                        AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 22; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 28; AlCase_1 =:= 263; AlCase_1 =:= 29; AlCase_1 =:= 30; AlCase_1 =:= 37; AlCase_1 =:= 56; AlCase_1 =:= 69; AlCase_1 =:= 78; AlCase_1 =:= 139; AlCase_1 =:= 189; AlCase_1 =:= 163 -> ((P =:= 1) orelse (P =:= 2));
                        AlCase_2 when AlCase_2 =:= 2; AlCase_2 =:= 14; AlCase_2 =:= 38; AlCase_2 =:= 135; AlCase_2 =:= 143; AlCase_2 =:= 245; AlCase_2 =:= 261 -> ((P =:= 1) orelse (P =:= 2));
                        AlCase_3 when AlCase_3 =:= 3; AlCase_3 =:= 39; AlCase_3 =:= 136; AlCase_3 =:= 144; AlCase_3 =:= 72; AlCase_3 =:= 73; AlCase_3 =:= 74 -> ((P =:= 1) orelse (P =:= 3));
                        AlCase_4 when AlCase_4 =:= 4; AlCase_4 =:= 10; AlCase_4 =:= 11; AlCase_4 =:= 12; AlCase_4 =:= 13; AlCase_4 =:= 31; AlCase_4 =:= 32; AlCase_4 =:= 33; AlCase_4 =:= 34; AlCase_4 =:= 35; AlCase_4 =:= 36; AlCase_4 =:= 57; AlCase_4 =:= 58; AlCase_4 =:= 61; AlCase_4 =:= 62; AlCase_4 =:= 63; AlCase_4 =:= 64; AlCase_4 =:= 65; AlCase_4 =:= 66; AlCase_4 =:= 238; AlCase_4 =:= 67; AlCase_4 =:= 70; AlCase_4 =:= 137; AlCase_4 =:= 138; AlCase_4 =:= 207; AlCase_4 =:= 141; AlCase_4 =:= 142; AlCase_4 =:= 183 -> (P =:= 1);
                        AlCase_5 when AlCase_5 =:= 15; AlCase_5 =:= 16; AlCase_5 =:= 17 -> case (Op =:= 17) of
                            true -> (P =:= 2);
                            false -> (P =:= 1)
                        end;
                        AlCase_6 when AlCase_6 =:= 40; AlCase_6 =:= 42; AlCase_6 =:= 44; AlCase_6 =:= 120; AlCase_6 =:= 148; AlCase_6 =:= 187; AlCase_6 =:= 190; AlCase_6 =:= 246; AlCase_6 =:= 247 -> ((P =:= 1) orelse (P =:= 2) orelse (P =:= 3));
                        AlCase_7 when AlCase_7 =:= 41; AlCase_7 =:= 43; AlCase_7 =:= 45; AlCase_7 =:= 188; AlCase_7 =:= 248 -> ((P =:= 1) orelse (P =:= 2) orelse (P =:= 3));
                        AlCase_8 when AlCase_8 =:= 76; AlCase_8 =:= 145 -> ((P =:= 2) orelse (P =:= 3));
                        77 -> ((P =:= 1) orelse (P =:= 2));
                        AlCase_9 when AlCase_9 =:= 71; AlCase_9 =:= 140 -> (P =:= 2);
                        _ -> true
                    end;
                false -> nil
            end,
            case (al_truthy(IsReg) andalso ((A =:= 4) orelse (A =:= 5))) of
                true -> true;
                false -> xa_be_x64_crf_any_spbp_p(al_cdr(Args), Op, al_wrap((P + 1)))
            end
    end.

%% Collect all defined labels in `xs` into a map so non-local tail jumps can be rejected.
% local
xa_be_x64_crf_lbls(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> case (al_car(al_car(Xs)) =:= 0) of
            true -> xa_be_x64_crf_lbls(al_cdr(Xs), al_put(M, al_nth(1, al_car(Xs)), true));
            false -> xa_be_x64_crf_lbls(al_cdr(Xs), M)
        end
    end.

%% Bitmask of callee-saved GPRs (`rbx=3, r12..r15`) referenced by `ins`, or all 5 (`61448`) for unlisted ops
%% (including any unlisted 0-operand op such as `103` `cpuid`, which implicitly clobbers `rbx`).
xa_be_x64_crf_ins_cs_mask(Ins) ->
    Op = al_car(Ins),
    case ((Op =:= 0) orelse
        (Op =:= 5) orelse
        (Op =:= 6) orelse
        (Op =:= 7) orelse
        (Op =:= 8) orelse
        (Op =:= 9) orelse
        (Op =:= 21) orelse
        (Op =:= 50) orelse
        (Op =:= 51) orelse
        (Op =:= 52) orelse
        (Op =:= 75) orelse
        (Op =:= 150) orelse
        (Op =:= 186) orelse
        (Op =:= 191)) of
        true -> 0;
        false -> case al_null(al_cdr(Ins)) of
            true -> 61448;
            false -> xa_be_x64_crf_args_cs_mask(al_cdr(Ins), Op, 1, 0)
        end
    end.

%% Accumulates callee-saved GPR bits across known GPR operand positions of `op`; returns `61448` if `op` is unlisted.
% local
xa_be_x64_crf_args_cs_mask(Args, Op, P, Mask) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Mask;
        false ->
            A = al_car(Args),
            Kind = case Op of
                AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 22; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 28; AlCase_1 =:= 263; AlCase_1 =:= 29; AlCase_1 =:= 30; AlCase_1 =:= 37; AlCase_1 =:= 56; AlCase_1 =:= 69; AlCase_1 =:= 78; AlCase_1 =:= 139; AlCase_1 =:= 189; AlCase_1 =:= 163 -> case ((P =:= 1) orelse (P =:= 2)) of
                    true -> 1;
                    false -> 0
                end;
                AlCase_2 when AlCase_2 =:= 2; AlCase_2 =:= 14; AlCase_2 =:= 38; AlCase_2 =:= 135; AlCase_2 =:= 143; AlCase_2 =:= 245; AlCase_2 =:= 261 -> case ((P =:= 1) orelse (P =:= 2)) of
                    true -> 1;
                    false -> 0
                end;
                AlCase_3 when AlCase_3 =:= 3; AlCase_3 =:= 39; AlCase_3 =:= 136; AlCase_3 =:= 144; AlCase_3 =:= 72; AlCase_3 =:= 73; AlCase_3 =:= 74 -> case ((P =:= 1) orelse (P =:= 3)) of
                    true -> 1;
                    false -> 0
                end;
                AlCase_4 when AlCase_4 =:= 4; AlCase_4 =:= 10; AlCase_4 =:= 11; AlCase_4 =:= 12; AlCase_4 =:= 13; AlCase_4 =:= 31; AlCase_4 =:= 32; AlCase_4 =:= 33; AlCase_4 =:= 34; AlCase_4 =:= 35; AlCase_4 =:= 36; AlCase_4 =:= 57; AlCase_4 =:= 58; AlCase_4 =:= 61; AlCase_4 =:= 62; AlCase_4 =:= 63; AlCase_4 =:= 64; AlCase_4 =:= 65; AlCase_4 =:= 66; AlCase_4 =:= 238; AlCase_4 =:= 67; AlCase_4 =:= 70; AlCase_4 =:= 137; AlCase_4 =:= 138; AlCase_4 =:= 207; AlCase_4 =:= 141; AlCase_4 =:= 142; AlCase_4 =:= 183 -> case (P =:= 1) of
                    true -> 1;
                    false -> 0
                end;
                AlCase_5 when AlCase_5 =:= 15; AlCase_5 =:= 16; AlCase_5 =:= 17 -> case al_truthy(case (Op =:= 17) of
                    true -> (P =:= 2);
                    false -> (P =:= 1)
                end) of
                    true -> 1;
                    false -> 0
                end;
                AlCase_6 when AlCase_6 =:= 40; AlCase_6 =:= 42; AlCase_6 =:= 44; AlCase_6 =:= 120; AlCase_6 =:= 148; AlCase_6 =:= 187; AlCase_6 =:= 190; AlCase_6 =:= 246; AlCase_6 =:= 247 -> case ((P =:= 1) orelse (P =:= 2) orelse (P =:= 3)) of
                    true -> 1;
                    false -> 0
                end;
                AlCase_7 when AlCase_7 =:= 41; AlCase_7 =:= 43; AlCase_7 =:= 45; AlCase_7 =:= 188; AlCase_7 =:= 248 -> case ((P =:= 1) orelse (P =:= 2) orelse (P =:= 3)) of
                    true -> 1;
                    false -> 0
                end;
                AlCase_8 when AlCase_8 =:= 76; AlCase_8 =:= 145 -> case ((P =:= 2) orelse (P =:= 3)) of
                    true -> 1;
                    false -> 0
                end;
                77 -> case ((P =:= 1) orelse (P =:= 2)) of
                    true -> 1;
                    false -> 0
                end;
                AlCase_9 when AlCase_9 =:= 71; AlCase_9 =:= 140 -> case (P =:= 2) of
                    true -> 1;
                    false -> 0
                end;
                _ -> 2
            end,
            case (Kind =:= 2) of
                true -> 61448;
                false -> case ((Kind =:= 1) andalso is_number(A) andalso al_truthy(xa_be_x64_crf_cs_p(A))) of
                    true -> xa_be_x64_crf_args_cs_mask(
                        al_cdr(Args),
                        Op,
                        al_wrap((P + 1)),
                        (Mask bor al_wrap((1 bsl (A band 63))))
                    );
                    false -> xa_be_x64_crf_args_cs_mask(al_cdr(Args), Op, al_wrap((P + 1)), Mask)
                end
            end
    end.

%% Keeps only callee-saved entries `(off . r)` from `saves` whose bit `r` is set in `used-cs`.
% local
xa_be_x64_crf_filter_saves(Saves, UsedCs, Acc) ->
    case (Saves =:= nil orelse Saves =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Sv = al_car(Saves),
            xa_be_x64_crf_filter_saves(
                al_cdr(Saves),
                UsedCs,
                case (not ((UsedCs band al_wrap((1 bsl (al_cdr(Sv) band 63)))) =:= 0)) of
                    true -> al_cons(Sv, Acc);
                    false -> Acc
                end
            )
    end.

%% True when `saves` keeps either pinned heap register (`r12` or `r13`), which R4 requires inside a framed header.
% local
xa_be_x64_crf_has_heap_p(Saves) ->
    case (Saves =:= nil orelse Saves =:= []) of
        true -> nil;
        false -> case ((al_cdr(al_car(Saves)) =:= 12) orelse (al_cdr(al_car(Saves)) =:= 13)) of
            true -> true;
            false -> xa_be_x64_crf_has_heap_p(al_cdr(Saves))
        end
    end.

%% Scan `xs` validating single-prologue, zero spill/rbp/rsp usage, exact epilogues, and tracking calls, trap jumps
%% and actually-used callee-saved GPRs. Returns `(list saves has-ret-call has-trap-call has-trap-jmp used-cs)` or nil.
% local
xa_be_x64_crf_scan(Xs, Lbls, ProSaves, HasRetCall, HasTrapCall, HasTrapJmp, UsedCs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case (ProSaves =:= nil orelse ProSaves =:= []) of
                true -> nil;
                false -> [al_car(ProSaves), HasRetCall, HasTrapCall, HasTrapJmp, UsedCs]
            end;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((ProSaves =:= nil orelse ProSaves =:= []) andalso
                (Ins =:= [70, 11, 504]) andalso
                al_pairp(al_cdr(Xs)) andalso
                (al_car(al_cdr(Xs)) =:= [22, 4, 11]) andalso
                al_pairp(al_cdr(al_cdr(Xs))) andalso
                (al_car(al_cdr(al_cdr(Xs))) =:= [5, "be", "rt_sb_stack_err"])) of
                true -> xa_be_x64_crf_scan(
                    al_cdr(al_cdr(al_cdr(Xs))),
                    Lbls,
                    ProSaves,
                    HasRetCall,
                    HasTrapCall,
                    HasTrapJmp,
                    UsedCs
                );
                false -> case ((ProSaves =:= nil orelse ProSaves =:= []) andalso (Ins =:= [18, 5])) of
                    true -> Pm = xa_be_x64_crf_match_pro(Xs),
                    case (Pm =:= nil orelse Pm =:= []) of
                        true -> nil;
                        false -> xa_be_x64_crf_scan(al_cdr(Pm), Lbls, [al_car(Pm)], HasRetCall, HasTrapCall, HasTrapJmp, UsedCs)
                    end;
                    false -> case ((not (ProSaves =:= nil orelse ProSaves =:= [])) andalso
                        al_truthy(begin
                            Em = xa_be_x64_crf_match_epi(Xs, al_car(ProSaves)),
                            (not (Em =:= nil orelse Em =:= []))
                        end)) of
                        true -> xa_be_x64_crf_scan(
                            al_cdr(xa_be_x64_crf_match_epi(Xs, al_car(ProSaves))),
                            Lbls,
                            ProSaves,
                            HasRetCall,
                            HasTrapCall,
                            HasTrapJmp,
                            UsedCs
                        );
                        false -> case (Op =:= 9) of
                            true -> case al_truthy(xa_be_x64_noreturn_rt_p(al_nth(1, Ins))) of
                                true -> xa_be_x64_crf_scan(al_cdr(Xs), Lbls, ProSaves, HasRetCall, true, HasTrapJmp, UsedCs);
                                false -> xa_be_x64_crf_scan(al_cdr(Xs), Lbls, ProSaves, true, HasTrapCall, HasTrapJmp, UsedCs)
                            end;
                            false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                                true -> Tgt = al_nth(2, Ins),
                                case maps:is_key(Tgt, Lbls) of
                                    true -> xa_be_x64_crf_scan(al_cdr(Xs), Lbls, ProSaves, HasRetCall, HasTrapCall, HasTrapJmp, UsedCs);
                                    false -> case al_truthy(xa_be_x64_noreturn_rt_p(Tgt)) of
                                        true -> xa_be_x64_crf_scan(al_cdr(Xs), Lbls, ProSaves, HasRetCall, HasTrapCall, true, UsedCs);
                                        false -> nil
                                    end
                                end;
                                false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                                    true -> Tgt_1 = al_nth(1, Ins),
                                    case maps:is_key(Tgt_1, Lbls) of
                                        true -> xa_be_x64_crf_scan(al_cdr(Xs), Lbls, ProSaves, HasRetCall, HasTrapCall, HasTrapJmp, UsedCs);
                                        false -> case al_truthy(xa_be_x64_noreturn_rt_p(Tgt_1)) of
                                            true -> xa_be_x64_crf_scan(al_cdr(Xs), Lbls, ProSaves, HasRetCall, HasTrapCall, true, UsedCs);
                                            false -> nil
                                        end
                                    end;
                                    false -> case al_truthy(xa_be_x64_crf_bad_ins_p(Ins)) of
                                        true -> nil;
                                        false -> xa_be_x64_crf_scan(
                                            al_cdr(Xs),
                                            Lbls,
                                            ProSaves,
                                            HasRetCall,
                                            HasTrapCall,
                                            HasTrapJmp,
                                            (UsedCs bor xa_be_x64_crf_ins_cs_mask(Ins))
                                        )
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Build reversed push prologue / pop epilogue lists for `saves` and 8-byte alignment pad `pad8`.
% local
xa_be_x64_crf_push_rev(Saves, Pad8, Acc) ->
    case (Saves =:= nil orelse Saves =:= []) of
        true ->
            case al_truthy(Pad8) of
                true -> al_cons([12, 4, 8], Acc);
                false -> Acc
            end;
        false -> xa_be_x64_crf_push_rev(al_cdr(Saves), Pad8, al_cons([18, al_cdr(al_car(Saves))], Acc))
    end.

%% Build reversed pop epilogue list (in reverse LIFO order) for `saves` and 8-byte alignment pad `pad8`.
% local
xa_be_x64_crf_pop_rev(Saves, Pad8) ->
    xa_be_x64_crf_pop_loop(
        lists:reverse(Saves),
        case al_truthy(Pad8) of
            true -> [[11, 4, 8]];
            false -> nil
        end
    ).

%% Loop helper appending `(19 r)` onto reversed epilogue accumulator `acc`.
% local
xa_be_x64_crf_pop_loop(Rsaves, Acc) ->
    case (Rsaves =:= nil orelse Rsaves =:= []) of
        true -> Acc;
        false -> xa_be_x64_crf_pop_loop(al_cdr(Rsaves), al_cons([19, al_cdr(al_car(Rsaves))], Acc))
    end.

%% True when every returning call in `xs` is a direct non-runtime `(9 tgt)` tail call immediately before a matched epilogue.
%% Rejects indirect call/jump/syscall opcodes (`59`/`60`/`53`) explicitly so `tail-opt` never disagrees with `has-ret-call`.
% local
xa_be_x64_crf_all_tail_p(Xs, Saves) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            Op = al_car(al_car(Xs)),
            case ((Op =:= 59) orelse (Op =:= 60) orelse (Op =:= 53)) of
                true -> nil;
                false -> case ((Op =:= 9) andalso (not al_truthy(xa_be_x64_noreturn_rt_p(al_nth(1, al_car(Xs)))))) of
                    true -> Tgt = al_nth(1, al_car(Xs)),
                    case is_list(Tgt) of
                        true ->
                            case (not ((al_len(Tgt) >= 3) andalso al_truthy(string_eq_at(Tgt, 0, "rt_")))) of
                                true ->
                                    case (not al_null(xa_be_x64_crf_match_epi(al_cdr(Xs), Saves))) of
                                        true ->
                                            xa_be_x64_crf_all_tail_p(al_cdr(xa_be_x64_crf_match_epi(al_cdr(Xs), Saves)), Saves);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> xa_be_x64_crf_all_tail_p(al_cdr(Xs), Saves)
                end
            end
    end.

%% Rewrite the validated IR replacing the rbp prologue and every matched epilogue with push/pop / sub-rsp.
%% When `pad-traps` is true (zero returning calls, even push count), emit `(12 4 8)` immediately before each cold
%% noreturn trap `call` so SysV 16-byte stack alignment holds at every call with zero hot-path overhead.
%% When `tail-opt` is true (`kept == nil` and every returning call is a tail call), emit `(7 tgt)` with no stack pad.
% local
xa_be_x64_crf_rewrite(Xs, Saves, ProRev, EpiRev, PadTraps, TailOpt, DonePro, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((not al_truthy(DonePro)) andalso (al_car(Xs) =:= [18, 5])) of
            true -> Pm = xa_be_x64_crf_match_pro(Xs),
            xa_be_x64_crf_rewrite(al_cdr(Pm), Saves, ProRev, EpiRev, PadTraps, TailOpt, true, (ProRev ++ Acc));
            false -> case (al_truthy(TailOpt) andalso
                (al_car(al_car(Xs)) =:= 9) andalso
                (not al_truthy(xa_be_x64_noreturn_rt_p(al_nth(1, al_car(Xs)))))) of
                true -> Em = xa_be_x64_crf_match_epi(al_cdr(Xs), Saves),
                xa_be_x64_crf_rewrite(
                    al_cdr(Em),
                    Saves,
                    ProRev,
                    EpiRev,
                    PadTraps,
                    TailOpt,
                    DonePro,
                    al_cons([7, al_nth(1, al_car(Xs))], Acc)
                );
                false -> case al_truthy(begin
                    Em_1 = xa_be_x64_crf_match_epi(Xs, Saves),
                    (not (Em_1 =:= nil orelse Em_1 =:= []))
                end) of
                    true -> Em_2 = xa_be_x64_crf_match_epi(Xs, Saves),
                    xa_be_x64_crf_rewrite(
                        al_cdr(Em_2),
                        Saves,
                        ProRev,
                        EpiRev,
                        PadTraps,
                        TailOpt,
                        DonePro,
                        al_cons([21], (EpiRev ++ Acc))
                    );
                    false -> case (al_truthy(PadTraps) andalso
                        (al_car(al_car(Xs)) =:= 9) andalso
                        al_truthy(xa_be_x64_noreturn_rt_p(al_nth(1, al_car(Xs))))) of
                        true -> xa_be_x64_crf_rewrite(
                            al_cdr(Xs),
                            Saves,
                            ProRev,
                            EpiRev,
                            PadTraps,
                            TailOpt,
                            DonePro,
                            [al_car(Xs) | al_cons([12, 4, 8], Acc)]
                        );
                        false -> xa_be_x64_crf_rewrite(
                            al_cdr(Xs),
                            Saves,
                            ProRev,
                            EpiRev,
                            PadTraps,
                            TailOpt,
                            DonePro,
                            al_cons(al_car(Xs), Acc)
                        )
                    end
                end
            end
        end
    end.

%% Build a map from label -> remaining instruction tail for O(1) dead-register checks at branch targets.
xa_be_x64_pp_lbl_tails(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> case (al_car(al_car(Xs)) =:= 0) of
            true -> xa_be_x64_pp_lbl_tails(al_cdr(Xs), al_put(M, al_nth(1, al_car(Xs)), al_cdr(Xs)));
            false -> xa_be_x64_pp_lbl_tails(al_cdr(Xs), M)
        end
    end.

%% Post-liveness `tzcnt` coalescing: `(189 d s) (1 r d) ...` -> `(189 r s) ...` once `p2` drops dead shift copies.
% local
% -spec xa_be_x64_pp_tzcnt_coal(any(), any(), any(), any(), integer(), any(), any()) -> any().
xa_be_x64_pp_tzcnt_coal(D, S, R, Rest, Fuel, SingleRetP, Acc) ->
    case ((Rest =:= nil orelse Rest =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Rest),
            Op = al_car(Ins),
            case ((Op =:= 21) andalso
                (not (D =:= 0)) andalso
                (not (D =:= 3)) andalso
                (not (D =:= 4)) andalso
                (not (D =:= 5)) andalso
                (not (D =:= 12)) andalso
                (not (D =:= 13)) andalso
                (not (D =:= 14)) andalso
                (not (D =:= 15)) andalso
                (al_truthy(SingleRetP) orelse ((not (D =:= 1)) andalso (not (D =:= 2)) andalso (not (D =:= 8))))) of
                true -> xa_rev_prepend(al_cons(Ins, Acc), al_cdr(Rest));
                false -> case ((Op =:= 4) andalso (not (al_car(al_cdr(Ins)) =:= R))) of
                    true -> case (al_car(al_cdr(Ins)) =:= D) of
                        true -> xa_rev_prepend(Acc, Rest);
                        false -> xa_be_x64_pp_tzcnt_coal(D, S, R, al_cdr(Rest), al_wrap((Fuel - 1)), SingleRetP, al_cons(Ins, Acc))
                    end;
                    false -> case (((Op =:= 34) orelse (Op =:= 35) orelse (Op =:= 36)) andalso
                        (not (al_car(al_cdr(Ins)) =:= R)) andalso
                        (not (al_car(al_cdr(Ins)) =:= D))) of
                        true -> xa_be_x64_pp_tzcnt_coal(D, S, R, al_cdr(Rest), al_wrap((Fuel - 1)), SingleRetP, al_cons(Ins, Acc));
                        false -> case (((Op =:= 57) orelse (Op =:= 58) orelse (Op =:= 67)) andalso
                            (not (D =:= 1)) andalso
                            (not (R =:= 1)) andalso
                            (not (al_car(al_cdr(Ins)) =:= R)) andalso
                            (not (al_car(al_cdr(Ins)) =:= D))) of
                            true -> xa_be_x64_pp_tzcnt_coal(D, S, R, al_cdr(Rest), al_wrap((Fuel - 1)), SingleRetP, al_cons(Ins, Acc));
                            false -> case (((Op =:= 23) orelse (Op =:= 24) orelse (Op =:= 25) orelse (Op =:= 26) orelse (Op =:= 27)) andalso
                                (not (al_car(al_cdr(Ins)) =:= R)) andalso
                                (not (al_car(al_cdr(Ins)) =:= D))) of
                                true -> S2 = case (al_nth(2, Ins) =:= D) of
                                    true -> R;
                                    false -> al_nth(2, Ins)
                                end,
                                xa_be_x64_pp_tzcnt_coal(
                                    D,
                                    S,
                                    R,
                                    al_cdr(Rest),
                                    al_wrap((Fuel - 1)),
                                    SingleRetP,
                                    al_cons([Op, al_car(al_cdr(Ins)), S2], Acc)
                                );
                                false -> case (((Op =:= 188) orelse (Op =:= 45)) andalso
                                    (not (al_nth(1, Ins) =:= D)) andalso
                                    (not (al_nth(2, Ins) =:= D))) of
                                    true -> Sv = case (al_nth(3, Ins) =:= D) of
                                        true -> R;
                                        false -> al_nth(3, Ins)
                                    end,
                                    Nins = case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(Ins))))) of
                                        true -> [Op, al_nth(1, Ins), al_nth(2, Ins), Sv, al_nth(4, Ins)];
                                        false -> [Op, al_nth(1, Ins), al_nth(2, Ins), Sv]
                                    end,
                                    xa_be_x64_pp_tzcnt_coal(D, S, R, al_cdr(Rest), al_wrap((Fuel - 1)), SingleRetP, al_cons(Nins, Acc));
                                    false -> case ((Op =:= 148) andalso
                                        (not (al_car(al_cdr(Ins)) =:= R)) andalso
                                        (not (al_car(al_cdr(Ins)) =:= D))) of
                                        true -> B = case (al_nth(2, Ins) =:= D) of
                                            true -> R;
                                            false -> al_nth(2, Ins)
                                        end,
                                        Ix = case (al_nth(3, Ins) =:= D) of
                                            true -> R;
                                            false -> al_nth(3, Ins)
                                        end,
                                        case (Ix =:= 4) of
                                            true -> nil;
                                            false ->
                                                xa_be_x64_pp_tzcnt_coal(
                                                    D,
                                                    S,
                                                    R,
                                                    al_cdr(Rest),
                                                    al_wrap((Fuel - 1)),
                                                    SingleRetP,
                                                    al_cons([148, al_car(al_cdr(Ins)), B, Ix, al_nth(4, Ins), al_nth(5, Ins)], Acc)
                                                )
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

%% True when `xs` only uses `rcx` (1) as shift count in `(57/58/67 r)` before `rcx` dies (no other reads of `rcx` or flags).
% local
% -spec xa_be_x64_pp_rcx_shift_only_p(any(), any(), integer(), any()) -> any().
xa_be_x64_pp_rcx_shift_only_p(Xs, LtM, Fuel, SingleRetP) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 57) orelse (Op =:= 58) orelse (Op =:= 67)) of
                true -> case (not (al_car(al_cdr(Ins)) =:= 1)) of
                    true ->
                        xa_be_x64_pp_const_ret_p(1, al_cdr(Xs), 8, SingleRetP);
                    false -> nil
                end;
                false -> case ((Op =:= 10) orelse (Op =:= 12) orelse (Op =:= 11) orelse (Op =:= 4)) of
                    true -> case (not (al_car(al_cdr(Ins)) =:= 1)) of
                        true ->
                            xa_be_x64_pp_rcx_shift_only_p(al_cdr(Xs), LtM, al_wrap((Fuel - 1)), SingleRetP);
                        false -> nil
                    end;
                    false -> case (Op =:= 22) of
                        true -> case (not (al_car(al_cdr(Ins)) =:= 1)) of
                            true ->
                                case (not (al_nth(2, Ins) =:= 1)) of
                                    true ->
                                        xa_be_x64_pp_rcx_shift_only_p(al_cdr(Xs), LtM, al_wrap((Fuel - 1)), SingleRetP);
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                            true -> case al_truthy(xa_be_x64_pp_dead_at_lbl_p(1, al_nth(2, Ins), LtM, SingleRetP)) of
                                true ->
                                    xa_be_x64_pp_rcx_shift_only_p(al_cdr(Xs), LtM, al_wrap((Fuel - 1)), SingleRetP);
                                false -> nil
                            end;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Skip a short prefix of instructions that do not touch GPR `r` (stopping at `(0 L)` labels, indirect transfers, or returns)
%% before an equality compare on `r`. Returns `(cons rev-prefix tail)` or nil.
% local
% -spec xa_be_x64_pp_skip_indep(any(), any(), any(), integer(), any(), any()) -> any().
xa_be_x64_pp_skip_indep(R, Xs, LtM, Fuel, SingleRetP, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 10) andalso (al_car(al_cdr(Ins)) =:= R)) of
                true -> al_cons(Acc, Xs);
                false -> case ((Op =:= 51) orelse (Op =:= 191)) of
                    true -> xa_be_x64_pp_skip_indep(R, al_cdr(Xs), LtM, al_wrap((Fuel - 1)), SingleRetP, al_cons(Ins, Acc));
                    false -> case (((Op =:= 5) orelse (Op =:= 6)) andalso
                        al_truthy(xa_be_x64_pp_dead_at_tgt_p(R, al_nth(2, Ins), LtM, SingleRetP))) of
                        true -> xa_be_x64_pp_skip_indep(R, al_cdr(Xs), LtM, al_wrap((Fuel - 1)), SingleRetP, al_cons(Ins, Acc));
                        false -> case (((Op =:= 1) orelse
                                (Op =:= 2) orelse
                                (Op =:= 14) orelse
                                (Op =:= 22) orelse
                                (Op =:= 26) orelse
                                (Op =:= 28) orelse
                                (Op =:= 263) orelse
                                (Op =:= 38) orelse
                                (Op =:= 135) orelse
                                (Op =:= 143) orelse
                                (Op =:= 245) orelse
                                (Op =:= 261)) andalso
                            (not (al_car(al_cdr(Ins)) =:= R)) andalso
                            (not (al_nth(2, Ins) =:= R))) of
                            true -> xa_be_x64_pp_skip_indep(R, al_cdr(Xs), LtM, al_wrap((Fuel - 1)), SingleRetP, al_cons(Ins, Acc));
                            false -> case (((Op =:= 4) orelse (Op =:= 10) orelse (Op =:= 31) orelse (Op =:= 141)) andalso
                                (not (al_car(al_cdr(Ins)) =:= R))) of
                                true -> xa_be_x64_pp_skip_indep(R, al_cdr(Xs), LtM, al_wrap((Fuel - 1)), SingleRetP, al_cons(Ins, Acc));
                                false -> case ((Op =:= 140) andalso (not (al_nth(2, Ins) =:= R))) of
                                    true -> xa_be_x64_pp_skip_indep(R, al_cdr(Xs), LtM, al_wrap((Fuel - 1)), SingleRetP, al_cons(Ins, Acc));
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Fold `(143 r b d) (31 r 65535)` (`movswq` + `and 0xffff`) when `r` is only tested for zero (`e`/`ne` -> macro-fused
%% `test r, r`) or compared for equality against 16-bit constants (`0..65535` -> signed `sext16` compare without `and`).
%% Returns `(cons emitted-rev rest)` or nil.
% local
xa_be_x64_pp_try_u16_mask(Ins, R1, LtM, SingleRetP) ->
    R = al_car(al_cdr(Ins)),
    case ((R =:= 4) orelse
        (R =:= 5) orelse
        (R1 =:= nil orelse R1 =:= []) orelse
        (not (al_car(al_car(R1)) =:= 31)) orelse
        (not (al_car(al_cdr(al_car(R1))) =:= R)) orelse
        (not (al_nth(2, al_car(R1)) =:= 65535)) orelse
        al_null(al_cdr(R1))) of
        true -> nil;
        false ->
            R2 = al_cdr(R1),
            I2 = al_car(R2),
            Op2 = al_car(I2),
            case (((Op2 =:= 5) orelse (Op2 =:= 6)) andalso
                ((al_car(al_cdr(I2)) =:= "e") orelse (al_car(al_cdr(I2)) =:= "ne")) andalso
                al_truthy(xa_be_x64_pp_flags_dead_p(al_cdr(R2), 16)) andalso
                al_truthy(xa_be_x64_pp_flags_dead_p(maps:get(al_nth(2, I2), LtM, nil), 16)) andalso
                al_truthy(xa_be_x64_pp_dead_at_tgt_p(R, al_nth(2, I2), LtM, SingleRetP)) andalso
                al_truthy(xa_be_x64_pp_overwrites_soon_sr_p(R, al_cdr(R2), LtM, 24, SingleRetP))) of
                true -> al_cons([I2, [28, R, R], Ins], al_cdr(R2));
                false -> case (((Op2 =:= 144) orelse (Op2 =:= 39)) andalso
                    (al_nth(3, I2) =:= R) andalso
                    (not (al_nth(1, I2) =:= R)) andalso
                    al_truthy(xa_be_x64_pp_overwrites_soon_sr_p(R, al_cdr(R2), LtM, 40, SingleRetP)) andalso
                    al_truthy(xa_be_x64_pp_flags_dead_p(al_cdr(R2), 16))) of
                    true -> al_cons([I2, Ins], al_cdr(R2));
                    false -> Sk = case al_truthy(xa_be_x64_pp_flags_dead_p(R2, 16)) of
                        true -> xa_be_x64_pp_skip_indep(R, R2, LtM, 24, SingleRetP, nil);
                        false -> nil
                    end,
                    case (Sk =:= nil orelse Sk =:= []) of
                        true -> nil;
                        false ->
                            PreRev = al_car(Sk),
                            C2 = al_cdr(Sk),
                            Ci = al_car(C2),
                            case (not ((al_car(Ci) =:= 10) andalso
                                (al_car(al_cdr(Ci)) =:= R) andalso
                                is_number(al_nth(2, Ci)) andalso
                                (al_nth(2, Ci) >= 0) andalso
                                (al_nth(2, Ci) =< 65535) andalso
                                al_pairp(al_cdr(C2)) andalso
                                ((al_car(al_car(al_cdr(C2))) =:= 5) orelse (al_car(al_car(al_cdr(C2))) =:= 6)) andalso
                                ((al_car(al_cdr(al_car(al_cdr(C2)))) =:= "e") orelse
                                    (al_car(al_cdr(al_car(al_cdr(C2)))) =:= "ne")) andalso
                                al_truthy(xa_be_x64_pp_dead_at_tgt_p(R, al_nth(2, al_car(al_cdr(C2))), LtM, SingleRetP)) andalso
                                al_truthy(xa_be_x64_pp_flags_dead_p(maps:get(al_nth(2, al_car(al_cdr(C2))), LtM, nil), 16)))) of
                                true -> nil;
                                false ->
                                    K1 = al_nth(2, Ci),
                                    Sk1 = case (K1 >= 32768) of
                                        true -> (K1 - 65536);
                                        false -> K1
                                    end,
                                    J1 = al_car(al_cdr(C2)),
                                    R3 = al_cdr(al_cdr(C2)),
                                    Mid = xa_append_fast(PreRev, [Ins]),
                                    case (al_truthy(xa_be_x64_pp_overwrites_soon_sr_p(R, R3, LtM, 8, SingleRetP)) andalso
                                        al_truthy(xa_be_x64_pp_flags_dead_p(R3, 16))) of
                                        true -> al_cons([J1 | al_cons([10, R, Sk1], Mid)], R3);
                                        false -> case ((is_list(R3) andalso R3 =/= []) andalso
                                            (al_car(al_car(R3)) =:= 10) andalso
                                            (al_car(al_cdr(al_car(R3))) =:= R) andalso
                                            is_number(al_nth(2, al_car(R3))) andalso
                                            (al_nth(2, al_car(R3)) >= 0) andalso
                                            (al_nth(2, al_car(R3)) =< 65535) andalso
                                            al_pairp(al_cdr(R3)) andalso
                                            ((al_car(al_car(al_cdr(R3))) =:= 5) orelse (al_car(al_car(al_cdr(R3))) =:= 6)) andalso
                                            ((al_car(al_cdr(al_car(al_cdr(R3)))) =:= "e") orelse
                                                (al_car(al_cdr(al_car(al_cdr(R3)))) =:= "ne")) andalso
                                            al_truthy(xa_be_x64_pp_dead_at_tgt_p(R, al_nth(2, al_car(al_cdr(R3))), LtM, SingleRetP)) andalso
                                            al_truthy(xa_be_x64_pp_flags_dead_p(maps:get(al_nth(2, al_car(al_cdr(R3))), LtM, nil), 16)) andalso
                                            al_truthy(xa_be_x64_pp_flags_dead_p(al_cdr(al_cdr(R3)), 16)) andalso
                                            al_truthy(xa_be_x64_pp_overwrites_soon_sr_p(R, al_cdr(al_cdr(R3)), LtM, 16, SingleRetP))) of
                                            true -> K2 = al_nth(2, al_car(R3)),
                                            Sk2 = case (K2 >= 32768) of
                                                true -> (K2 - 65536);
                                                false -> K2
                                            end,
                                            J2 = al_car(al_cdr(R3)),
                                            al_cons([J2 | [[10, R, Sk2] | [J1 | al_cons([10, R, Sk1], Mid)]]], al_cdr(al_cdr(R3)));
                                            false -> nil
                                        end
                                    end
                            end
                    end
                end
            end
    end.

%% Post-liveness raw micro-peepholes:
%% (1) `(10 r K) (5 cc L) (12 r K)` -> `(12 r K) (5 cc L)` when `r` is dead at `L` (exact same flags on x86-64);
%% (2) `(189 d s) (1 r d)` coalesced to `(189 r s)` after `p2` removes dead shift-result copies;
%% (3) `(1 11 a) (1 a b) (24 a 11) (22 a c) (5 cc L)` -> `(1 11 b) (24 11 a) (22 11 c) (5 cc L)` when `a` dies.
% local
xa_be_x64_pp_raw_loop(Xs, LtM, Align32P, SingleRetP, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= 10) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                ((al_car(al_car(R1)) =:= 5) orelse (al_car(al_car(R1)) =:= 6)) andalso
                al_pairp(al_cdr(R1)) andalso
                (al_car(al_car(al_cdr(R1))) =:= 12) andalso
                al_truthy(begin
                    R = al_car(al_cdr(Ins)),
                    K = al_nth(2, Ins),
                    J = al_car(R1),
                    Subi = al_car(al_cdr(R1)),
                    case (al_car(al_cdr(Subi)) =:= R) of
                        true ->
                            case (al_nth(2, Subi) =:= K) of
                                true ->
                                    xa_be_x64_pp_dead_at_lbl_p(R, al_nth(2, J), LtM, SingleRetP);
                                false -> nil
                            end;
                        false -> nil
                    end
                end)) of
                true -> xa_be_x64_pp_raw_loop(
                    al_cdr(al_cdr(R1)),
                    LtM,
                    Align32P,
                    SingleRetP,
                    [al_car(R1) | al_cons(al_car(al_cdr(R1)), Acc)]
                );
                false -> case ((Op =:= 189) andalso
                    (is_list(R1) andalso R1 =/= []) andalso
                    (al_car(al_car(R1)) =:= 1) andalso
                    (al_nth(2, al_car(R1)) =:= al_car(al_cdr(Ins))) andalso
                    al_truthy(begin
                        R_1 = al_car(al_cdr(al_car(R1))),
                        D = al_car(al_cdr(Ins)),
                        ((not (R_1 =:= D)) andalso (not (R_1 =:= 4)) andalso (not (R_1 =:= 5)))
                    end)) of
                    true -> D_1 = al_car(al_cdr(Ins)),
                    S = al_nth(2, Ins),
                    R_2 = al_car(al_cdr(al_car(R1))),
                    Coal = xa_be_x64_pp_tzcnt_coal(D_1, S, R_2, al_cdr(R1), 12, SingleRetP, nil),
                    case (Coal =:= nil orelse Coal =:= []) of
                        true -> xa_be_x64_pp_raw_loop(R1, LtM, Align32P, SingleRetP, al_cons(Ins, Acc));
                        false ->
                            Acc0 = case ((not (D_1 =:= S)) andalso
                                (is_list(Acc) andalso Acc =/= []) andalso
                                (al_car(al_car(Acc)) =:= 163) andalso
                                (al_car(al_cdr(al_car(Acc))) =:= D_1) andalso
                                (al_nth(2, al_car(Acc)) =:= D_1)) of
                                true -> al_cdr(Acc);
                                false -> Acc
                            end,
                            Acc1 = case (R_2 =:= S) of
                                true -> Acc0;
                                false -> al_cons([163, R_2, R_2], Acc0)
                            end,
                            xa_be_x64_pp_raw_loop(Coal, LtM, Align32P, SingleRetP, al_cons([189, R_2, S], Acc1))
                    end;
                    false -> case ((Op =:= 1) andalso
                        (al_car(al_cdr(Ins)) =:= 11) andalso
                        (is_list(R1) andalso R1 =/= []) andalso
                        (al_car(al_car(R1)) =:= 1) andalso
                        al_pairp(al_cdr(R1)) andalso
                        (al_car(al_car(al_cdr(R1))) =:= 24) andalso
                        al_pairp(al_cdr(al_cdr(R1))) andalso
                        (al_car(al_car(al_cdr(al_cdr(R1)))) =:= 22) andalso
                        al_pairp(al_cdr(al_cdr(al_cdr(R1)))) andalso
                        ((al_car(al_car(al_cdr(al_cdr(al_cdr(R1))))) =:= 5) orelse
                            (al_car(al_car(al_cdr(al_cdr(al_cdr(R1))))) =:= 6)) andalso
                        al_truthy(begin
                            A = al_nth(2, Ins),
                            B = al_nth(2, al_car(R1)),
                            Subi_1 = al_car(al_cdr(R1)),
                            Cmpi = al_car(al_cdr(al_cdr(R1))),
                            J_1 = al_car(al_cdr(al_cdr(al_cdr(R1)))),
                            case (not (A =:= 11)) of
                                true ->
                                    case (not (B =:= 11)) of
                                        true ->
                                            case (not (A =:= B)) of
                                                true ->
                                                    case (al_car(al_cdr(al_car(R1))) =:= A) of
                                                        true ->
                                                            case (al_car(al_cdr(Subi_1)) =:= A) of
                                                                true ->
                                                                    case (al_nth(2, Subi_1) =:= 11) of
                                                                        true ->
                                                                            case (al_car(al_cdr(Cmpi)) =:= A) of
                                                                                true ->
                                                                                    case (not (al_nth(2, Cmpi) =:= 11)) of
                                                                                        true ->
                                                                                            case (not (al_nth(2, Cmpi) =:= A)) of
                                                                                                true ->
                                                                                                    case al_truthy(xa_be_x64_pp_dead_at_lbl_p(A, al_nth(2, J_1), LtM, SingleRetP)) of
                                                                                                        true ->
                                                                                                            case al_truthy(xa_be_x64_pp_dead_at_lbl_p(11, al_nth(2, J_1), LtM, SingleRetP)) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xa_be_x64_pp_overwrites_soon_sr_p(A, al_cdr(al_cdr(al_cdr(al_cdr(R1)))), LtM, 10, SingleRetP)) of
                                                                                                                        true ->
                                                                                                                            xa_be_x64_pp_overwrites_soon_sr_p(11, al_cdr(al_cdr(al_cdr(al_cdr(R1)))), LtM, 10, SingleRetP);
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
                            end
                        end)) of
                        true -> A_1 = al_nth(2, Ins),
                        B_1 = al_nth(2, al_car(R1)),
                        Cmpi_1 = al_car(al_cdr(al_cdr(R1))),
                        J_2 = al_car(al_cdr(al_cdr(al_cdr(R1)))),
                        Rest = al_cdr(al_cdr(al_cdr(al_cdr(R1)))),
                        xa_be_x64_pp_raw_loop(
                            Rest,
                            LtM,
                            Align32P,
                            SingleRetP,
                            [J_2 | [[22, 11, al_nth(2, Cmpi_1)] | [[24, 11, A_1] | al_cons([1, 11, B_1], Acc)]]]
                        );
                        false -> case ((Op =:= 31) andalso
                            (al_car(al_cdr(Ins)) =:= 1) andalso
                            (al_nth(2, Ins) =:= 63) andalso
                            (is_list(R1) andalso R1 =/= []) andalso
                            ((al_car(al_car(R1)) =:= 10) orelse
                                (al_car(al_car(R1)) =:= 12) orelse
                                (al_car(al_car(R1)) =:= 22)) andalso
                            al_truthy(xa_be_x64_pp_rcx_shift_only_p(R1, LtM, 8, SingleRetP))) of
                            true -> xa_be_x64_pp_raw_loop(R1, LtM, Align32P, SingleRetP, Acc);
                            false -> case ((Op =:= 34) andalso
                                al_truthy(begin
                                    K_1 = al_nth(2, Ins),
                                    ((K_1 >= 1) andalso (K_1 =< 3))
                                end) andalso
                                (not (al_car(al_cdr(Ins)) =:= 4)) andalso
                                (not (al_car(al_cdr(Ins)) =:= 5)) andalso
                                (is_list(R1) andalso R1 =/= []) andalso
                                (al_car(al_car(R1)) =:= 23) andalso
                                (al_car(al_cdr(al_car(R1))) =:= al_car(al_cdr(Ins))) andalso
                                (not (al_nth(2, al_car(R1)) =:= al_car(al_cdr(Ins)))) andalso
                                (not (al_nth(2, al_car(R1)) =:= 4)) andalso
                                (not (al_nth(2, al_car(R1)) =:= 5)) andalso
                                al_pairp(al_cdr(R1)) andalso
                                (al_car(al_car(al_cdr(R1))) =:= 21)) of
                                true -> xa_be_x64_pp_raw_loop(
                                    al_cdr(R1),
                                    LtM,
                                    Align32P,
                                    SingleRetP,
                                    al_cons([148, al_car(al_cdr(Ins)), al_nth(2, al_car(R1)), al_car(al_cdr(Ins)), al_nth(2, Ins), 0], Acc)
                                );
                                false -> case ((Op =:= 1) andalso
                                    (al_nth(2, Ins) =:= 11) andalso
                                    (not (al_car(al_cdr(Ins)) =:= 11)) andalso
                                    (not (al_car(al_cdr(Ins)) =:= 4)) andalso
                                    (not (al_car(al_cdr(Ins)) =:= 5)) andalso
                                    (is_list(R1) andalso R1 =/= []) andalso
                                    (al_car(al_car(R1)) =:= 33) andalso
                                    (al_car(al_cdr(al_car(R1))) =:= al_car(al_cdr(Ins))) andalso
                                    (al_nth(2, al_car(R1)) =:= -1) andalso
                                    al_pairp(al_cdr(R1)) andalso
                                    (al_car(al_car(al_cdr(R1))) =:= 190) andalso
                                    (al_nth(3, al_car(al_cdr(R1))) =:= al_car(al_cdr(Ins))) andalso
                                    (not (al_nth(1, al_car(al_cdr(R1))) =:= al_car(al_cdr(Ins)))) andalso
                                    (not (al_nth(2, al_car(al_cdr(R1))) =:= al_car(al_cdr(Ins)))) andalso
                                    (not (al_nth(1, al_car(al_cdr(R1))) =:= 11)) andalso
                                    (not (al_nth(2, al_car(al_cdr(R1))) =:= 11)) andalso
                                    al_truthy(xa_be_x64_pp_overwrites_soon_sr_p(al_car(al_cdr(Ins)), al_cdr(al_cdr(R1)), LtM, 8, SingleRetP)) andalso
                                    al_truthy(xa_be_x64_pp_overwrites_soon_sr_p(11, al_cdr(al_cdr(R1)), LtM, 8, SingleRetP))) of
                                    true -> Rmw = al_car(al_cdr(R1)),
                                    Aop = al_nth(5, Rmw),
                                    Inv = case ((Aop =:= 23) orelse (Aop =:= 24) orelse (Aop =:= 25) orelse (Aop =:= 26) orelse (Aop =:= 27)) of
                                        true -> [62, 11];
                                        false -> [33, 11, -1]
                                    end,
                                    xa_be_x64_pp_raw_loop(
                                        al_cdr(al_cdr(R1)),
                                        LtM,
                                        Align32P,
                                        SingleRetP,
                                        [[190, al_nth(1, Rmw), al_nth(2, Rmw), 11, al_nth(4, Rmw), Aop] | al_cons(Inv, Acc)]
                                    );
                                    false -> case ((Op =:= 143) andalso (not al_null(xa_be_x64_pp_try_u16_mask(Ins, R1, LtM, SingleRetP)))) of
                                        true -> M = xa_be_x64_pp_try_u16_mask(Ins, R1, LtM, SingleRetP),
                                        xa_be_x64_pp_raw_loop(al_cdr(M), LtM, Align32P, SingleRetP, (al_car(M) ++ Acc));
                                        false -> case ((Op =:= 34) andalso (not al_null(xa_be_x64_pp_try_shl_lea(Ins, R1, Acc, LtM)))) of
                                            true -> M_1 = xa_be_x64_pp_try_shl_lea(Ins, R1, Acc, LtM),
                                            xa_be_x64_pp_raw_loop(al_nth(2, M_1), LtM, Align32P, SingleRetP, (al_nth(0, M_1) ++ al_nth(1, M_1)));
                                            false -> case (al_truthy(Align32P) andalso
                                                (Op =:= 51) andalso
                                                (is_list(Acc) andalso Acc =/= []) andalso
                                                al_truthy(begin
                                                    Pop = al_car(al_car(Acc)),
                                                    ((Pop =:= 7) orelse (Pop =:= 8) orelse (Pop =:= 21) orelse (Pop =:= 75))
                                                end) andalso
                                                (is_list(R1) andalso R1 =/= []) andalso
                                                (al_car(al_car(R1)) =:= 0) andalso
                                                al_truthy(xa_be_x64_pp_tight_loop_p(al_nth(1, al_car(R1)), al_cdr(R1), 42))) of
                                                true -> xa_be_x64_pp_raw_loop(R1, LtM, Align32P, SingleRetP, al_cons([191], Acc));
                                                false -> case ((Op =:= 3) andalso
                                                    (al_nth(1, Ins) =:= 5) andalso
                                                    (al_nth(2, Ins) < -8) andalso
                                                    (not (al_nth(3, Ins) =:= 4)) andalso
                                                    (not (al_nth(3, Ins) =:= 5)) andalso
                                                    (is_list(R1) andalso R1 =/= []) andalso
                                                    (al_car(al_car(R1)) =:= 2) andalso
                                                    (al_nth(2, al_car(R1)) =:= 5) andalso
                                                    (al_nth(3, al_car(R1)) =:= al_nth(2, Ins)) andalso
                                                    (not (al_car(al_cdr(al_car(R1))) =:= 4)) andalso
                                                    (not (al_car(al_cdr(al_car(R1))) =:= 5))) of
                                                    true -> D_2 = al_car(al_cdr(al_car(R1))),
                                                    S_1 = al_nth(3, Ins),
                                                    xa_be_x64_pp_raw_loop(
                                                        al_cdr(R1),
                                                        LtM,
                                                        Align32P,
                                                        SingleRetP,
                                                        case (D_2 =:= S_1) of
                                                            true -> al_cons(Ins, Acc);
                                                            false -> [[1, D_2, S_1] | al_cons(Ins, Acc)]
                                                        end
                                                    );
                                                    false -> case ((Op =:= 142) andalso
                                                        (al_nth(1, Ins) =:= 5) andalso
                                                        (al_nth(2, Ins) < -8) andalso
                                                        (is_list(R1) andalso R1 =/= []) andalso
                                                        (al_car(al_car(R1)) =:= 2) andalso
                                                        (al_nth(2, al_car(R1)) =:= 5) andalso
                                                        (al_nth(3, al_car(R1)) =:= al_nth(2, Ins)) andalso
                                                        (not (al_car(al_cdr(al_car(R1))) =:= 4)) andalso
                                                        (not (al_car(al_cdr(al_car(R1))) =:= 5))) of
                                                        true -> D_3 = al_car(al_cdr(al_car(R1))),
                                                        K_2 = al_nth(3, Ins),
                                                        Rep = case ((K_2 =:= 0) andalso al_truthy(xa_be_x64_pp_flags_dead_p(al_cdr(R1), 16))) of
                                                            true -> [163, D_3, D_3];
                                                            false -> [4, D_3, K_2]
                                                        end,
                                                        xa_be_x64_pp_raw_loop(al_cdr(R1), LtM, Align32P, SingleRetP, [Rep | al_cons(Ins, Acc)]);
                                                        false -> case ((Op =:= 4) andalso
                                                            is_number(al_nth(2, Ins)) andalso
                                                            (al_nth(2, Ins) > 0) andalso
                                                            (al_nth(2, Ins) =< 9223372036854775807) andalso
                                                            (is_list(R1) andalso R1 =/= []) andalso
                                                            (al_car(al_car(R1)) =:= 28) andalso
                                                            (al_car(al_cdr(al_car(R1))) =:= al_car(al_cdr(Ins))) andalso
                                                            (al_nth(2, al_car(R1)) =:= al_car(al_cdr(Ins))) andalso
                                                            al_pairp(al_cdr(R1)) andalso
                                                            ((al_car(al_car(al_cdr(R1))) =:= 5) orelse (al_car(al_car(al_cdr(R1))) =:= 6)) andalso
                                                            al_truthy(begin
                                                                Cc = al_car(al_cdr(al_car(al_cdr(R1)))),
                                                                ((Cc =:= "le") orelse (Cc =:= "l") orelse (Cc =:= "e") orelse (Cc =:= "s"))
                                                            end) andalso
                                                            al_truthy(xa_be_x64_pp_flags_dead_p(al_cdr(al_cdr(R1)), 16))) of
                                                            true -> xa_be_x64_pp_raw_loop(al_cdr(al_cdr(R1)), LtM, Align32P, SingleRetP, al_cons(Ins, Acc));
                                                            false -> case ((Op =:= 2) andalso
                                                                (not (al_car(al_cdr(Ins)) =:= 4)) andalso
                                                                (not (al_car(al_cdr(Ins)) =:= 5)) andalso
                                                                (al_nth(2, Ins) =:= 5) andalso
                                                                (al_nth(3, Ins) < -8) andalso
                                                                (is_list(R1) andalso R1 =/= []) andalso
                                                                (al_car(al_car(R1)) =:= 12) andalso
                                                                (al_car(al_cdr(al_car(R1))) =:= al_car(al_cdr(Ins))) andalso
                                                                al_pairp(al_cdr(R1)) andalso
                                                                (al_car(al_car(al_cdr(R1))) =:= 3) andalso
                                                                (al_nth(1, al_car(al_cdr(R1))) =:= 5) andalso
                                                                (al_nth(3, al_car(al_cdr(R1))) =:= al_car(al_cdr(Ins))) andalso
                                                                (not (al_nth(2, al_car(al_cdr(R1))) =:= al_nth(3, Ins))) andalso
                                                                al_pairp(al_cdr(al_cdr(R1))) andalso
                                                                (al_car(al_cdr(al_cdr(R1))) =:= Ins) andalso
                                                                al_pairp(al_cdr(al_cdr(al_cdr(R1)))) andalso
                                                                (al_car(al_car(al_cdr(al_cdr(al_cdr(R1))))) =:= 12) andalso
                                                                (al_car(al_cdr(al_car(al_cdr(al_cdr(al_cdr(R1)))))) =:= al_car(al_cdr(Ins))) andalso
                                                                al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(R1))))) andalso
                                                                (al_car(al_car(al_cdr(al_cdr(al_cdr(al_cdr(R1)))))) =:= 3) andalso
                                                                (al_nth(1, al_car(al_cdr(al_cdr(al_cdr(al_cdr(R1)))))) =:= 5) andalso
                                                                (al_nth(3, al_car(al_cdr(al_cdr(al_cdr(al_cdr(R1)))))) =:= al_car(al_cdr(Ins))) andalso
                                                                (not (al_nth(2, al_car(al_cdr(al_cdr(al_cdr(al_cdr(R1)))))) =:= al_nth(3, Ins)))) of
                                                                true -> R_3 = al_car(al_cdr(Ins)),
                                                                K1 = al_nth(2, al_car(R1)),
                                                                St1 = al_car(al_cdr(R1)),
                                                                K2 = al_nth(2, al_car(al_cdr(al_cdr(al_cdr(R1))))),
                                                                St2 = al_car(al_cdr(al_cdr(al_cdr(al_cdr(R1))))),
                                                                Rest2 = al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(R1))))),
                                                                Dk12 = (K2 - K1),
                                                                Has3 = ((is_list(Rest2) andalso Rest2 =/= []) andalso
                                                                    (al_car(Rest2) =:= Ins) andalso
                                                                    al_pairp(al_cdr(Rest2)) andalso
                                                                    (al_car(al_car(al_cdr(Rest2))) =:= 12) andalso
                                                                    (al_car(al_cdr(al_car(al_cdr(Rest2)))) =:= R_3) andalso
                                                                    al_pairp(al_cdr(al_cdr(Rest2))) andalso
                                                                    (al_car(al_car(al_cdr(al_cdr(Rest2)))) =:= 3) andalso
                                                                    (al_nth(1, al_car(al_cdr(al_cdr(Rest2)))) =:= 5) andalso
                                                                    (al_nth(3, al_car(al_cdr(al_cdr(Rest2)))) =:= R_3) andalso
                                                                    (not (al_nth(2, al_car(al_cdr(al_cdr(Rest2)))) =:= al_nth(3, Ins)))),
                                                                K3 = case al_truthy(Has3) of
                                                                    true -> al_nth(2, al_car(al_cdr(Rest2)));
                                                                    false -> 0
                                                                end,
                                                                Dk23 = (K3 - K2),
                                                                case (al_truthy(Has3) andalso
                                                                    al_truthy(xa_be_x64_i32_fits(Dk12)) andalso
                                                                    al_truthy(xa_be_x64_i32_fits(Dk23)) andalso
                                                                    al_truthy(xa_be_x64_pp_flags_dead_p(al_cdr(al_cdr(al_cdr(Rest2))), 16))) of
                                                                    true -> xa_be_x64_pp_raw_loop(
                                                                        al_cdr(al_cdr(al_cdr(Rest2))),
                                                                        LtM,
                                                                        Align32P,
                                                                        SingleRetP,
                                                                        [al_car(al_cdr(al_cdr(Rest2))) | [[12, R_3, Dk23] | [St2 | [[12, R_3, Dk12] | [St1 | [al_car(R1) | al_cons(Ins, Acc)]]]]]]
                                                                    );
                                                                    false -> case (al_truthy(xa_be_x64_i32_fits(Dk12)) andalso al_truthy(xa_be_x64_pp_flags_dead_p(Rest2, 16))) of
                                                                        true -> xa_be_x64_pp_raw_loop(
                                                                            Rest2,
                                                                            LtM,
                                                                            Align32P,
                                                                            SingleRetP,
                                                                            [St2 | [[12, R_3, Dk12] | [St1 | [al_car(R1) | al_cons(Ins, Acc)]]]]
                                                                        );
                                                                        false -> xa_be_x64_pp_raw_loop(R1, LtM, Align32P, SingleRetP, al_cons(Ins, Acc))
                                                                    end
                                                                end;
                                                                false -> M_2 = xa_be_x64_pp_try_r2(Ins, R1, LtM, SingleRetP),
                                                                case (not (M_2 =:= nil orelse M_2 =:= [])) of
                                                                    true -> xa_be_x64_pp_raw_loop(al_cdr(M_2), LtM, Align32P, SingleRetP, (al_car(M_2) ++ Acc));
                                                                    false -> xa_be_x64_pp_raw_loop(R1, LtM, Align32P, SingleRetP, al_cons(Ins, Acc))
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

%% Post-liveness fold of `(34 d k)` (k in 1..3) + `(11 d imm)` / `(14 t d imm)` + optional `(2 tmp 5 off)` +
%% `(148 dst b idx 0 d2)` into one scaled `lea-sib` when `d` and flags are dead after. Also coalesces an identical
%% preceding stack reload `(2 d 5 off)` in `acc` with `(2 tmp 5 off)`. Returns `(list rev-out new-acc rest)`.
% local
xa_be_x64_pp_try_shl_lea(Ins, R1, Acc, LtM) ->
    D = al_car(al_cdr(Ins)),
    K = al_nth(2, Ins),
    case ((R1 =:= nil orelse R1 =:= []) orelse
        al_null(al_cdr(R1)) orelse
        (not is_number(K)) orelse
        (K < 1) orelse
        (K > 3) orelse
        (D =:= 4) orelse
        (D =:= 5)) of
        true -> nil;
        false ->
            Ins1 = al_car(R1),
            Op1 = al_car(Ins1),
            case (not (((Op1 =:= 11) andalso (al_car(al_cdr(Ins1)) =:= D)) orelse
                ((Op1 =:= 14) andalso
                    (al_nth(2, Ins1) =:= D) andalso
                    (not (al_car(al_cdr(Ins1)) =:= 4)) andalso
                    (not (al_car(al_cdr(Ins1)) =:= 5))))) of
                true -> nil;
                false ->
                    Treg = al_car(al_cdr(Ins1)),
                    Imm = case (Op1 =:= 11) of
                        true -> al_nth(2, Ins1);
                        false -> al_nth(3, Ins1)
                    end,
                    M1 = al_car(al_cdr(R1)),
                    SkipLd = ((al_car(M1) =:= 2) andalso
                        (al_nth(2, M1) =:= 5) andalso
                        (not (al_car(al_cdr(M1)) =:= D)) andalso
                        (not (al_car(al_cdr(M1)) =:= Treg)) andalso
                        al_pairp(al_cdr(al_cdr(R1))) andalso
                        (al_car(al_car(al_cdr(al_cdr(R1)))) =:= 148)),
                    Ins2 = case al_truthy(SkipLd) of
                        true -> al_car(al_cdr(al_cdr(R1)));
                        false -> M1
                    end,
                    R3 = case al_truthy(SkipLd) of
                        true -> al_cdr(al_cdr(al_cdr(R1)));
                        false -> al_cdr(al_cdr(R1))
                    end,
                    case (not ((al_car(Ins2) =:= 148) andalso (al_nth(4, Ins2) =:= 0))) of
                        true -> nil;
                        false ->
                            Dst = al_nth(1, Ins2),
                            B = al_nth(2, Ins2),
                            I = al_nth(3, Ins2),
                            Sum = (Imm + al_nth(5, Ins2)),
                            Other = case ((I =:= Treg) andalso (not (B =:= Treg)) andalso (not (B =:= D))) of
                                true -> B;
                                false -> case ((B =:= Treg) andalso (not (I =:= Treg)) andalso (not (I =:= D))) of
                                    true -> I;
                                    false -> -1
                                end
                            end,
                            SameSlot = case al_truthy(SkipLd) of
                                true ->
                                    ((is_list(Acc) andalso Acc =/= []) andalso
                                        (al_car(al_car(Acc)) =:= 2) andalso
                                        (al_car(al_cdr(al_car(Acc))) =:= D) andalso
                                        (al_nth(2, al_car(Acc)) =:= 5) andalso
                                        (al_nth(3, al_car(Acc)) =:= al_nth(3, M1)) andalso
                                        (not (al_car(al_cdr(M1)) =:= 4)) andalso
                                        (not (al_car(al_cdr(M1)) =:= 5)));
                                false -> nil
                            end,
                            case ((Other >= 0) andalso
                                al_truthy(xa_be_x64_i32_fits(Sum)) andalso
                                (not ((Other =:= 5) andalso (Sum < 0))) andalso
                                ((not al_truthy(SkipLd)) orelse
                                    ((not (al_car(al_cdr(M1)) =:= Other)) andalso (not (al_car(al_cdr(M1)) =:= Dst)))) andalso
                                ((Dst =:= D) orelse al_truthy(xa_be_x64_pp_overwrites_soon_p(D, R3, LtM, 8))) andalso
                                ((Treg =:= D) orelse
                                    (Dst =:= Treg) orelse
                                    al_truthy(xa_be_x64_pp_overwrites_soon_p(Treg, R3, LtM, 8))) andalso
                                al_truthy(xa_be_x64_pp_flags_dead_p(R3, 16))) of
                                true ->
                                    case al_truthy(SameSlot) of
                                        true -> [[[148, Dst, Other, al_car(al_cdr(M1)), K, Sum], M1], al_cdr(Acc), R3];
                                        false ->
                                            Nlea = [148, Dst, Other, D, K, Sum],
                                            [
                                                case al_truthy(SkipLd) of
                                                    true -> [Nlea, M1];
                                                    false -> [Nlea]
                                                end,
                                                Acc,
                                                R3
                                            ]
                                    end;
                                false -> nil
                            end
                    end
            end
    end.

%% Emit 4-lane scalar fold of already-prepped 256-bit `pipe-y` via `hi-y`/`t-y`/`k-out`, prepended onto reversed `acc`.
xa_be_x64_lf_emit_fold4(PipeY, HiY, TY, KOut, Fold, Acc) ->
    A1 = xa_rev_prepend(Fold, [[260, KOut, PipeY] | al_cons([258, HiY, PipeY, 1], Acc)]),
    A2 = xa_rev_prepend(Fold, [[260, KOut, TY] | al_cons([255, TY, PipeY, 238], A1)]),
    A3 = xa_rev_prepend(Fold, al_cons([260, KOut, HiY], A2)),
    xa_rev_prepend(Fold, [[260, KOut, TY] | al_cons([255, TY, HiY, 238], A3)]).

%% Build 4 forward scalar lane lists loading `[base + u-idx + disp + 32 + 8*j]` followed by `lane0`.
% local
% -spec xa_be_x64_lf_sc_lanes(any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_be_x64_lf_sc_lanes(Dst, Base, UIdx, Disp, Lane0, J, Acc) ->
    case (J < 0) of
        true -> Acc;
        false ->
            xa_be_x64_lf_sc_lanes(
                Dst,
                Base,
                UIdx,
                Disp,
                Lane0,
                al_wrap((J - 1)),
                al_cons(al_cons([187, Dst, Base, UIdx, (Disp + al_wrap((32 + al_wrap((8 * J)))))], Lane0), Acc)
            )
    end.

%% True when scalar fold instruction list `xs` contains an integer multiply (`op 37` or `op 77`).
xa_be_x64_lf_has_mul_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Xs)) =:= 37) orelse (al_car(al_car(Xs)) =:= 77)) of
            true -> true;
            false -> xa_be_x64_lf_has_mul_p(al_cdr(Xs))
        end
    end.

%% Build 4 forward lane extract+fold lists for prepped Mode-4 vector `py` via `hi`/`ty`/`k-out`.
% local
xa_be_x64_lf_fold_lanes(Py, Hi, Ty, KOut, Fold) ->
    [
        [[258, Hi, Py, 1] | al_cons([260, KOut, Py], Fold)],
        [[255, Ty, Py, 238] | al_cons([260, KOut, Ty], Fold)],
        al_cons([260, KOut, Hi], Fold),
        [[255, Ty, Hi, 238] | al_cons([260, KOut, Ty], Fold)]
    ].

%% Emit one pure-AVX2 Mode-4 pipeline step: load `[base+u-idx+ndisp]` and interleave `prep-fwd` (writing disjoint `pdst`)
%% with folding `psrc`.
% local
xa_be_x64_lf_pipe_step(Base, UIdx, Ndisp, PrepFwd, Psrc, Hi, Ty, KOut, Fold, Acc) ->
    xa_be_x64_avx_interleave(
        xa_be_x64_lf_fold_lanes(Psrc, Hi, Ty, KOut, Fold),
        PrepFwd,
        4,
        al_cons([210, 0, Base, UIdx, Ndisp, 0, 3], Acc)
    ).

%% Build Hybrid Mode 4 (64 B/iter: 1-stage software-pipelined 4-lane AVX2 + 4 interleaved scalar lanes), or nil.
xa_be_x64_lf_build_hyb64(Lh, Lf, UIdx, Lim2, Pins, N2, Tdag, U1, OrigRev, Cmod) ->
    Kind = al_nth(0, Lf),
    Cnt = al_nth(1, Lf),
    Lim = al_nth(2, Lf),
    IdxR = al_nth(3, Lf),
    Step = al_nth(4, Lf),
    Base = al_nth(5, Lf),
    Disp = al_nth(6, Lf),
    InvConsts = al_nth(8, Lf),
    KOut = al_nth(9, Lf),
    KTid = al_nth(10, Lf),
    Fold = al_nth(11, Lf),
    Dst = al_nth(15, Lf),
    Lane0 = al_nth(16, Lf),
    PipeY = N2,
    HiY = al_wrap((N2 + 1)),
    TY = al_wrap((N2 + 2)),
    Fys = al_cdr(xa_be_x64_avx_free_list(al_wrap((N2 + 3)), nil)),
    Loc0 = i64_vec_set(al_vec(lists:duplicate(al_len(Tdag), -1)), 0, 0),
    Dr = xa_be_x64_avx_emit_v256_loop(
        1,
        al_len(Tdag),
        Tdag,
        nil,
        U1,
        al_vec(lists:duplicate(1, 0)),
        Loc0,
        Pins,
        nil,
        nil,
        Fys,
        nil
    ),
    case (Dr =:= nil orelse Dr =:= []) of
        true -> nil;
        false ->
            PrepRev = xa_be_x64_avx_retarget_y(al_nth(4, Dr), al_at(al_nth(0, Dr), KTid), PipeY),
            Al = xa_be_x64_avx_alloc_lbls(3, Cmod, nil),
            Ls = al_car(Al),
            Cm1 = al_cdr(Al),
            LVec = al_nth(0, Ls),
            LSc = al_nth(1, Ls),
            LDone = al_nth(2, Ls),
            P0 = [[5, "ge", LSc] | [case (Kind =:= 'jl-r') of
    true -> [22, Cnt, Lim];
    false -> [10, Cnt, Lim]
end | [[0, Lh]]]],
            P1 = case (Kind =:= 'jl-r') of
                true -> [[5, "o", LSc] | [[11, UIdx, Step] | al_cons([1, UIdx, Lim], P0)]];
                false -> P0
            end,
            P2 = [[5, "l", LSc] | [[10, UIdx, al_wrap((4 * Step))] | [[5, "o", LSc] | [[24, UIdx, Cnt] | al_cons(case (Kind =:= 'jl-r') of
    true -> [1, UIdx, Lim];
    false -> [4, UIdx, Lim]
end, P1)]]]],
            P2b = case (Kind =:= 'jl-r') of
                true -> [[5, "o", LSc] | [[12, Lim2, al_wrap((2 * Step))] | al_cons([1, Lim2, Lim], P2)]];
                false -> P2
            end,
            P3 = [[5, "e", LSc] | [[28, UIdx, UIdx] | al_cons([16, UIdx, "rt_has_avx2_fma"], P2b)]],
            P4 = xa_be_x64_avx_emit_v256_masks(
                Pins,
                xa_be_x64_avx_emit_consts(InvConsts, 0, al_at(Pins, 0), al_at(Pins, 1), UIdx, P3)
            ),
            P5 = case (Step =:= 256) of
                true -> [[36, UIdx, 3] | al_cons([1, UIdx, Cnt], P4)];
                false -> al_cons([1, UIdx, Cnt], P4)
            end,
            P6 = xa_append_fast(PrepRev, al_cons([210, 0, Base, UIdx, Disp, 0, 3], P5)),
            B0 = [[210, 0, Base, UIdx, (Disp + 64), 0, 3] | [[0, LVec] | al_cons([191], P6)]],
            B1 = xa_be_x64_lf_emit_fold4(PipeY, HiY, TY, KOut, Fold, B0),
            B2 = xa_be_x64_avx_interleave(
                xa_be_x64_lf_sc_lanes(Dst, Base, UIdx, Disp, Lane0, 3, nil),
                lists:reverse(PrepRev),
                4,
                B1
            ),
            B3 = [[5, "l", LVec] | [case (Kind =:= 'jl-r') of
    true -> [22, Cnt, Lim2];
    false -> [10, Cnt, (Lim - al_wrap((2 * Step)))]
end | [[11, Cnt, al_wrap((2 * Step))] | al_cons([11, UIdx, 64], B2)]]],
            E0 = xa_be_x64_lf_emit_fold4(PipeY, HiY, TY, KOut, Fold, B3),
            E1 = [[11, Cnt, Step] | al_cons([105], E0)],
            E2 = case (IdxR >= 0) of
                true -> [[36, IdxR, 3] | al_cons([1, IdxR, Cnt], E1)];
                false -> E1
            end,
            E3 = [[5, "ge", LDone] | al_cons(case (Kind =:= 'jl-r') of
    true -> [22, Cnt, Lim];
    false -> [10, Cnt, Lim]
end, E2)],
            Sc = al_cons([0, LSc], xa_append_fast(xa_be_x64_avx_retarget_sc(OrigRev, LSc), [[0, LDone]])),
            al_cons(xa_rev_prepend(E3, Sc), Cm1)
    end.

%% Build pure-AVX2 1-stage ping-pong 64 B/iter Mode-4 loop (`pa`/`pb` disjoint ping-pong, zero extra scalar multiplies), or nil.
xa_be_x64_lf_build_pipe64(Lh, Lf, UIdx, Pins, N2, Tdag, U1, OrigRev, Cmod) ->
    Kind = al_nth(0, Lf),
    Cnt = al_nth(1, Lf),
    Lim = al_nth(2, Lf),
    IdxR = al_nth(3, Lf),
    Step = al_nth(4, Lf),
    Base = al_nth(5, Lf),
    Disp = al_nth(6, Lf),
    InvConsts = al_nth(8, Lf),
    KOut = al_nth(9, Lf),
    KTid = al_nth(10, Lf),
    Fold = al_nth(11, Lf),
    Pa = N2,
    Pb = al_wrap((N2 + 1)),
    Hi = al_wrap((N2 + 2)),
    Ty = al_wrap((N2 + 3)),
    Fys = al_cdr(xa_be_x64_avx_free_list(al_wrap((N2 + 4)), nil)),
    Loc0 = i64_vec_set(al_vec(lists:duplicate(al_len(Tdag), -1)), 0, 0),
    Dr = xa_be_x64_avx_emit_v256_loop(
        1,
        al_len(Tdag),
        Tdag,
        nil,
        U1,
        al_vec(lists:duplicate(1, 0)),
        Loc0,
        Pins,
        nil,
        nil,
        Fys,
        nil
    ),
    case (Dr =:= nil orelse Dr =:= []) of
        true -> nil;
        false ->
            ResY = al_at(al_nth(0, Dr), KTid),
            PaRev = xa_be_x64_avx_retarget_y(al_nth(4, Dr), ResY, Pa),
            PbRev = xa_be_x64_avx_retarget_y(al_nth(4, Dr), ResY, Pb),
            PaFwd = lists:reverse(PaRev),
            PbFwd = lists:reverse(PbRev),
            Al = xa_be_x64_avx_alloc_lbls(3, Cmod, nil),
            Ls = al_car(Al),
            Cm1 = al_cdr(Al),
            LVec = al_nth(0, Ls),
            LSc = al_nth(1, Ls),
            LDone = al_nth(2, Ls),
            P0 = [[5, "ge", LSc] | [case (Kind =:= 'jl-r') of
    true -> [22, Cnt, Lim];
    false -> [10, Cnt, Lim]
end | [[0, Lh]]]],
            P1 = case (Kind =:= 'jl-r') of
                true -> [[5, "o", LSc] | [[11, UIdx, al_wrap((2 * Step))] | al_cons([1, UIdx, Lim], P0)]];
                false -> P0
            end,
            P2 = [[5, "l", LSc] | [[10, UIdx, al_wrap((6 * Step))] | [[5, "o", LSc] | [[24, UIdx, Cnt] | al_cons(case (Kind =:= 'jl-r') of
    true -> [1, UIdx, Lim];
    false -> [4, UIdx, Lim]
end, P1)]]]],
            P3 = [[5, "e", LSc] | [[28, UIdx, UIdx] | al_cons([16, UIdx, "rt_has_avx2_fma"], P2)]],
            P4 = xa_be_x64_avx_emit_v256_masks(
                Pins,
                xa_be_x64_avx_emit_consts(InvConsts, 0, al_at(Pins, 0), al_at(Pins, 1), UIdx, P3)
            ),
            P5 = al_cons([11, Cnt, al_wrap((2 * Step))], case (Step =:= 256) of
    true -> [[36, UIdx, 3] | al_cons([1, UIdx, Cnt], P4)];
    false -> al_cons([1, UIdx, Cnt], P4)
end),
            P6 = xa_append_fast(PaRev, al_cons([210, 0, Base, UIdx, Disp, 0, 3], P5)),
            B0 = [[0, LVec] | al_cons([191], P6)],
            B1 = xa_be_x64_lf_pipe_step(Base, UIdx, (Disp + 32), PbFwd, Pa, Hi, Ty, KOut, Fold, B0),
            B2 = xa_be_x64_lf_pipe_step(Base, UIdx, (Disp + 64), PaFwd, Pb, Hi, Ty, KOut, Fold, B1),
            B3 = [[5, "l", LVec] | [case (Kind =:= 'jl-r') of
    true -> [22, Cnt, Lim];
    false -> [10, Cnt, Lim]
end | [[11, Cnt, al_wrap((2 * Step))] | al_cons([11, UIdx, 64], B2)]]],
            E0 = xa_be_x64_lf_emit_fold4(Pa, Hi, Ty, KOut, Fold, B3),
            E1 = [[12, Cnt, Step] | al_cons([105], E0)],
            E2 = case (IdxR >= 0) of
                true -> [[36, IdxR, 3] | al_cons([1, IdxR, Cnt], E1)];
                false -> E1
            end,
            E3 = [[5, "ge", LDone] | al_cons(case (Kind =:= 'jl-r') of
    true -> [22, Cnt, Lim];
    false -> [10, Cnt, Lim]
end, E2)],
            Sc = al_cons([0, LSc], xa_append_fast(xa_be_x64_avx_retarget_sc(OrigRev, LSc), [[0, LDone]])),
            al_cons(xa_rev_prepend(E3, Sc), Cm1)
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

