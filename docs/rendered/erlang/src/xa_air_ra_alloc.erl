% [Alien pure view (erlang) | 263 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_ra_parcopy_slot_p/1, xa_air_ra_parcopy_starts_with_p/2, xa_air_ra_parcopy_digit_p/1, xa_air_ra_parcopy_simd_loc_p/1, xa_air_ra_len_le_p/2, xa_air_ra_parcopy_validate_l/3, xa_air_ra_parcopy_validate/3, xa_air_ra_parcopy_filter_self/2, xa_air_ra_parcopy_fp_simd_p/1, xa_air_ra_parcopy_has_simd_p/1, xa_air_ra_parcopy_has_ymm_p/1, xa_air_ra_parcopy_seed/4, xa_air_ra_parcopy_expand/5, xa_air_ra_parcopy_partition/1, xa_air_ra_parcopy_src_counts/2, xa_air_ra_parcopy_find_ready/3, xa_air_ra_parcopy_read_p/2, xa_air_ra_parcopy_find_ready_l/3, xa_air_ra_parcopy_find_slot_pair/1, xa_air_ra_parcopy_rewrite_src/4, xa_air_ra_parcopy_emit_mov/4, xa_air_ra_parcopy_reader/2, xa_air_ra_parcopy_cycle_m2m_p/4, xa_air_ra_parcopy_pick_rtmp/4, xa_air_ra_parcopy_touches_p/2, xa_air_ra_parcopy_loop/8, xa_air_ra_parcopy_run_part/5, xa_air_ra_resolve_parcopy/2, xa_air_ra_resolve_parcopy_fp/3, xa_air_ra_res_mode/1, xa_air_ra_res_loc_map/1, xa_air_ra_res_loc_vec/1, xa_air_ra_res_counted_p/1, xa_air_ra_res_n_gc_slots/1, xa_air_ra_res_saved_roots/1, xa_air_ra_res_saved_rawsave/1, xa_air_ra_res_saved_fpsave/1, xa_air_ra_res_raw_bytes/1, xa_air_ra_res_total_frame_bytes/1, xa_air_ra_res_scrub_plan/1, xa_air_ra_res_parcopies/1, xa_air_ra_res_moves/1, xa_air_ra_res_order/1, xa_air_ra_res_ivinfo/1, xa_air_ra_res_save_plan/1, xa_air_ra_gc_slot_p/1, xa_air_ra_raw_slot_p/1, xa_air_ra_any_slot_p/1, xa_air_ra_in_flag_pre_p/2, xa_air_ra_in_flag_post_p/2, xa_air_ra_advance_fr/2, xa_air_ra_in_flag_pre_sorted_p/2, xa_air_ra_in_flag_post_sorted_p/2, xa_air_ra_clob_add_regs/3, xa_air_ra_clob_add_explicit/6, xa_air_ra_clob_filter_sps/3, xa_air_ra_strict_asc_loop/2, xa_air_ra_ensure_iset/1, xa_air_ra_clob_finalize_regs/3, xa_air_ra_build_clob_map/4, xa_air_ra_soft_group/2, xa_air_ra_clob_map_with_soft/2, xa_air_ra_reg_clobbered_p/4, xa_air_ra_reg_clobbered_at_loop/4, xa_air_ra_reg_clobbered_at_p/3, xa_air_ra_iv_clobbered_p/3, xa_air_ra_ranges_meet_p/2, xa_air_ra_ranges_meet1_p/3, xa_air_ra_lx_fits1_p/3, xa_air_ra_lx_fits_p/3, xa_air_ra_lx_fits_class_p/4, xa_air_ra_lx_copy_fits_p/4, xa_air_ra_occ_live/3, xa_air_ra_occ_drop/3, xa_air_ra_soft_hit_p/3, xa_air_ra_lx_free_pass/7, xa_air_ra_lx_pick_free/7, xa_air_ra_pack_spill_slots/9, xa_air_ra_lx_spill_homes_opt/3, xa_air_ra_lx_spill_homes/2, xa_air_ra_spill_reuse_selftest/0, xa_air_ra_w_add/3, xa_air_ra_w_opnds/3, xa_air_ra_w_vids/3, xa_air_ra_w_ec_pairs/3, xa_air_ra_w_ecs/3, xa_air_ra_w_insts/5, xa_air_ra_w_blk_bw/3, xa_air_ra_w_blks/4, xa_air_ra_wv_blks/4, xa_air_ra_w_dense_len/4, xa_air_ra_compute_weights/3, xa_air_ra_compute_weights_tgt/4, xa_air_ra_wv_depri_pwf/4, xa_air_ra_iv_weight/2, xa_air_ra_occ_dropped_max/3, xa_air_ra_lx_fits_all_p/2, xa_air_ra_lx_reloc_pick/9, xa_air_ra_lx_find_evict/13, xa_air_ra_vid_rep/2, xa_air_ra_param_prefs/7, xa_air_ra_add_prefs/4, xa_air_ra_prefer_entry_params/3, xa_air_ra_lx_context/7, xa_air_ra_lx_raw_copied/2, xa_air_ra_lx_pos_masks/4, xa_air_ra_lx_pos_masks_v/4, xa_air_ra_lx_soft_vec/5, xa_air_ra_lx_clob_mask/2, xa_air_ra_lx_xp_mask/5, xa_air_ra_lx_span_mask/5, xa_air_ra_lx_cand_code/2, xa_air_ra_lx_cand_idx/3, xa_air_ra_ls_step/3, xa_air_ra_rp_scratch_iv_p/1, xa_air_ra_rp_max_end/2, xa_air_ra_raw_pressure/5, xa_air_ra_raw_hot_p/2, xa_air_ra_lx_raw_pressure/6, xa_air_ra_ls_loop/3, xa_air_ra_lx_init_st/2, xa_air_ra_lx_nils/2, xa_air_ra_collect_used_regs_map/5, xa_air_ra_filter_ordered_used/3, xa_air_ra_offset_gc_loc_map/7, xa_air_ra_lower_uses/5, xa_air_ra_lower_defs/7, xa_air_ra_lower_insts/7, xa_air_ra_lower_constraints_blks/6, xa_air_ra_raw_layout_stats/5, xa_air_ra_mk_saved_root_slots/3, xa_air_ra_live_across_ae_locs/4, xa_air_ra_scrub_locs_for_ae/8, xa_air_ra_build_scrub_plan/5, xa_air_ra_find_pos_blk_rest/3, xa_air_ra_ae_mark_uses/3, xa_air_ra_ae_kill_vids/2, xa_air_ra_ae_mscan/6, xa_air_ra_ae_mark_ec_pairs/3, xa_air_ra_ae_mark_ecs/3, xa_air_ra_ae_push_succs/3, xa_air_ra_ae_unseen/3, xa_air_ra_ae_seen_add/2, xa_air_ra_ae_pass_loop/7, xa_air_ra_ae_post_cstk_pre/5, xa_air_ra_ae_post_abn_suf/6, xa_air_ra_ae_post_succs/3, xa_air_ra_ae_add_live_vids/3, xa_air_ra_ae_add_ec_pairs/2, xa_air_ra_ae_add_ecs/3, xa_air_ra_ae_succs_live_out/5, xa_air_ra_ae_bwd_scan/4, xa_air_ra_ae_exact_live_locs/7, xa_air_ra_ae_any_abn_p/4, xa_air_ra_build_scrub_plan_abn/11, xa_air_ra_ae_live_pass/8, xa_air_ra_ae_span_cands/5, xa_air_ra_ae_live_locs/3, xa_air_ra_ae_count_insts/4, xa_air_ra_build_scrub_plan_fast_cs/11, xa_air_ra_build_scrub_plan_fast/10, xa_air_ra_parcopy_tag_loc/3, xa_air_ra_map_ec_pairs/4, xa_air_ra_resolve_blk_ecs/6, xa_air_ra_resolve_all_parcopies/6, xa_air_ra_offset_gc_loc_only/5, xa_air_ra_build_simd_vrep_map/4, xa_air_ra_has_any_ecs_p/2, xa_air_ra_build_vrep_map/4, xa_air_ra_span_csps_loop/4, xa_air_ra_span_csps/3, xa_air_ra_save_add/4, xa_air_ra_save_group/7, xa_air_ra_ranges_keep_across/3, xa_air_ra_save_assign/7, xa_air_ra_save_plan_loop/8, xa_air_ra_build_save_plan/7, xa_air_ra_filter_mask_used/4, xa_air_ra_finalize_frame_and_res_opts/12, xa_air_ra_finalize_frame_and_res_used/13, xa_air_ra_finalize_frame_and_res_live/14, xa_air_ra_scan_allocas_insts/5, xa_air_ra_scan_allocas_blks/5, xa_air_ra_scan_allocas/1, xa_air_ra_single_blk_p/1, xa_air_ra_uses_has_unfixed_p/1, xa_air_ra_insts_may_stage_p/3, xa_air_ra_blks_may_stage_p/3, xa_air_ra_mfn_may_stage_p/1, xa_air_ra_minsts_no_live_in_p/4, xa_air_ra_opnds_defined_p/2, xa_air_ra_opnds_add_defs/2, xa_air_ra_sinkable_exit_p/3, xa_air_ra_sink_exits_loop/5, xa_air_ra_lin_order/1, xa_air_ra_unique_preds_loop/5, xa_air_ra_unique_preds_succs/5, xa_air_ra_trap_cands/4, xa_air_ra_hoistable_trap_p/4, xa_air_ra_minsts_flag_p/4, xa_air_ra_trap_hoist_map/9, xa_air_ra_hoist_traps_loop/5, xa_air_ra_allocate_opts/3, xa_air_ra_allocate/2, xa_air_ra_remat_imm_p/2, xa_air_ra_remat_scan_insts/6, xa_air_ra_remat_fact_vars/2, xa_air_ra_remat_arg_vars/2, xa_air_ra_remat_mark_bad/3, xa_air_ra_remat_scan_blks/6, xa_air_ra_remat_spilled/7, xa_air_ra_remat_subst_vars/3, xa_air_ra_remat_subst_blkref/2, xa_air_ra_remat_subst_args/3, xa_air_ra_remat_clones/7, xa_air_ra_remat_fresh/4, xa_air_ra_remat_all_vars/2, xa_air_ra_remat_blk_insts/9, xa_air_ra_remat_blks/8, xa_air_ra_remat_fn/4, xa_air_ra_remat_vregs_per_slot/0, xa_air_ra_remat_any_val_slot_p/4, xa_air_ra_remat_better_p/2, xa_air_ra_remat_sp_op_p/1, xa_air_ra_remat_presplit/2]).

%% Returns true when a parallel-copy location is a stack/memory slot (`gc-slot`, `raw-slot`, `simd-slot`, or `scratch-slot`).
xa_air_ra_parcopy_slot_p(Loc) ->
    ((is_list(Loc) andalso Loc =/= []) andalso
        ((al_car(Loc) =:= 'gc-slot') orelse
            (al_car(Loc) =:= 'raw-slot') orelse
            (al_car(Loc) =:= 'simd-slot') orelse
            (al_car(Loc) =:= 'scratch-slot'))).

%% Prefix-matching helper used to classify FP and SIMD register names (non-allocating).
xa_air_ra_parcopy_starts_with_p(S, Pfx) ->
    string_eq_at(S, 0, Pfx).

%% Checks whether an ASCII code point is a decimal digit `'0'..'9'`.
xa_air_ra_parcopy_digit_p(Cc) ->
    ((Cc >= 48) andalso (Cc =< 57)).

%% Identifies 128-bit+ SIMD locations (tagged SIMD slots, `ymm*`/`zmm*`, or AArch64 `q*`/`v*` regs).
xa_air_ra_parcopy_simd_loc_p(Loc) ->
    case (is_list(Loc) andalso Loc =/= []) of
        true -> ((al_car(Loc) =:= 'simd-slot') orelse
            ((al_car(Loc) =:= 'raw-slot') andalso
                al_pairp(al_cdr(al_cdr(Loc))) andalso
                (al_nth(2, Loc) =:= simd)));
        false -> case is_list(Loc) of
            true -> case xa_air_ra_parcopy_starts_with_p(Loc, "ymm") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xa_air_ra_parcopy_starts_with_p(Loc, "zmm") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (al_len(Loc) >= 2) of
                                true ->
                                    case ((al_at(Loc, 0) =:= 113) orelse (al_at(Loc, 0) =:= 118)) of
                                        true ->
                                            xa_air_ra_parcopy_digit_p(al_at(Loc, 1));
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end
            end;
            false -> nil
        end
    end.

%% True when the list `xs` has at most `k` elements; walks at most k+1 cells.
xa_air_ra_len_le_p(Xs, K) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (K =< 0) of
            true -> nil;
            false -> xa_air_ra_len_le_p(al_cdr(Xs), al_wrap((K - 1)))
        end
    end.

%% xa-air-ra-parcopy-validate for a short copy list: the destinations seen so far live in a list compared with `equal`,
%% as the map keys compare, so the verdict and its order are unchanged without hashing every location.
xa_air_ra_parcopy_validate_l(Copies, TmpReg, Seen) ->
    case (Copies =:= nil orelse Copies =:= []) of
        true -> nil;
        false ->
            P = al_car(Copies),
            D = al_car(P),
            S = al_cdr(P),
            case ((D =:= TmpReg) orelse (S =:= TmpReg)) of
                true -> [err, ("parcopy tmp-reg conflict: " ++ format_sexp(TmpReg))];
                false -> case al_truthy(xa_air_ra_in_list_p(D, Seen)) of
                    true -> [err, ("parcopy duplicate destination: " ++ format_sexp(D))];
                    false -> xa_air_ra_parcopy_validate_l(al_cdr(Copies), TmpReg, al_cons(D, Seen))
                end
            end
    end.

%% Rejects parallel copies that touch the reserved cycle-break temp register or assign the same destination twice.
xa_air_ra_parcopy_validate(Copies, TmpReg, Dsts) ->
    case (Copies =:= nil orelse Copies =:= []) of
        true -> nil;
        false ->
            P = al_car(Copies),
            D = al_car(P),
            S = al_cdr(P),
            case ((D =:= TmpReg) orelse (S =:= TmpReg)) of
                true -> [err, ("parcopy tmp-reg conflict: " ++ format_sexp(TmpReg))];
                false -> case maps:is_key(D, Dsts) of
                    true -> [err, ("parcopy duplicate destination: " ++ format_sexp(D))];
                    false -> xa_air_ra_parcopy_validate(al_cdr(Copies), TmpReg, al_put(Dsts, D, true))
                end
            end
    end.

%% Drops trivial `dst == src` identity moves before parallel-copy scheduling.
xa_air_ra_parcopy_filter_self(Copies, Acc) ->
    case (Copies =:= nil orelse Copies =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Copies),
            xa_air_ra_parcopy_filter_self(
                al_cdr(Copies),
                case (al_car(P) =:= al_cdr(P)) of
                    true -> Acc;
                    false -> al_cons(P, Acc)
                end
            )
    end.

%% Classifies any location belonging to the unified FP/SIMD register-and-slot partition: SIMD slots and the register
%% names `xmm*`/`ymm*`/`zmm*` and `d`/`q`/`v` followed by a digit (`simd-loc-p` or `fp-reg-p`, dispatched on the
%% first character so general-purpose register names cost one test).
xa_air_ra_parcopy_fp_simd_p(Loc) ->
    case (is_list(Loc) andalso Loc =/= []) of
        true -> xa_air_ra_parcopy_simd_loc_p(Loc);
        false -> case is_list(Loc) of
            true -> N = al_len(Loc),
            case (N =:= 0) of
                true -> nil;
                false ->
                    C0 = al_at(Loc, 0),
                    case (C0 =:= 120) of
                        true -> xa_air_ra_parcopy_starts_with_p(Loc, "xmm");
                        false -> case (C0 =:= 121) of
                            true -> xa_air_ra_parcopy_starts_with_p(Loc, "ymm");
                            false -> case (C0 =:= 122) of
                                true -> xa_air_ra_parcopy_starts_with_p(Loc, "zmm");
                                false -> case ((C0 =:= 113) orelse (C0 =:= 118) orelse (C0 =:= 100)) of
                                    true -> case (N >= 2) of true -> xa_air_ra_parcopy_digit_p(al_at(Loc, 1)); false -> nil end;
                                    false -> nil
                                end
                            end
                        end
                    end
            end;
            false -> nil
        end
    end.

%% Checks whether an FP/SIMD copy partition touches any 16-byte SIMD location to select wide scratch temporaries.
xa_air_ra_parcopy_has_simd_p(Copies) ->
    case (Copies =:= nil orelse Copies =:= []) of
        true -> nil;
        false -> case (al_truthy(xa_air_ra_parcopy_simd_loc_p(al_car(al_car(Copies)))) orelse
            al_truthy(xa_air_ra_parcopy_simd_loc_p(al_cdr(al_car(Copies))))) of
            true -> true;
            false -> xa_air_ra_parcopy_has_simd_p(al_cdr(Copies))
        end
    end.

%% Checks whether a copy partition names a 256-bit "ymm" register (x86-64 edges carrying AVX vectors), whose cycles
%% must break through the 32-byte `ymm-tmp` rather than a 16-byte temp.
xa_air_ra_parcopy_has_ymm_p(Copies) ->
    case (Copies =:= nil orelse Copies =:= []) of
        true -> nil;
        false -> case ((is_list(al_car(al_car(Copies))) andalso
                al_truthy(xa_air_ra_parcopy_starts_with_p(al_car(al_car(Copies)), "ymm"))) orelse
            (is_list(al_cdr(al_car(Copies))) andalso
                al_truthy(xa_air_ra_parcopy_starts_with_p(al_cdr(al_car(Copies)), "ymm")))) of
            true -> true;
            false -> xa_air_ra_parcopy_has_ymm_p(al_cdr(Copies))
        end
    end.

%% Splits parallel copies into initial FP/SIMD and GPR buckets while seeding the set of FP/SIMD-touched locations.
xa_air_ra_parcopy_seed(Copies, FpLocs, FpSimdAcc, GprAcc) ->
    case (Copies =:= nil orelse Copies =:= []) of
        true -> [FpLocs, FpSimdAcc, lists:reverse(GprAcc)];
        false ->
            P = al_car(Copies),
            D = al_car(P),
            S = al_cdr(P),
            case (al_truthy(xa_air_ra_parcopy_fp_simd_p(D)) orelse al_truthy(xa_air_ra_parcopy_fp_simd_p(S))) of
                true ->
                    xa_air_ra_parcopy_seed(
                        al_cdr(Copies),
                        al_put(al_put(FpLocs, D, true), S, true),
                        al_cons(P, FpSimdAcc),
                        GprAcc
                    );
                false -> xa_air_ra_parcopy_seed(al_cdr(Copies), FpLocs, FpSimdAcc, al_cons(P, GprAcc))
            end
    end.

%% Iterates transitive closure over shared slots so any move touching an FP/SIMD-connected slot stays in the FP/SIMD partition.
xa_air_ra_parcopy_expand(Rem, FpLocs, FpSimdAcc, GprAcc, Changed) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true ->
            case al_truthy(Changed) of
                true -> xa_air_ra_parcopy_expand(lists:reverse(GprAcc), FpLocs, FpSimdAcc, nil, nil);
                false -> [lists:reverse(GprAcc), lists:reverse(FpSimdAcc)]
            end;
        false ->
            P = al_car(Rem),
            D = al_car(P),
            S = al_cdr(P),
            case (maps:is_key(D, FpLocs) orelse maps:is_key(S, FpLocs)) of
                true ->
                    xa_air_ra_parcopy_expand(
                        al_cdr(Rem),
                        al_put(al_put(FpLocs, D, true), S, true),
                        al_cons(P, FpSimdAcc),
                        GprAcc,
                        true
                    );
                false -> xa_air_ra_parcopy_expand(al_cdr(Rem), FpLocs, FpSimdAcc, al_cons(P, GprAcc), Changed)
            end
    end.

%% Partition GPR vs unified FP/SIMD moves (with transitive slot-closure so shared raw-slots stay together); without an
%% FP/SIMD move no location can join that partition, so the closure is skipped.
xa_air_ra_parcopy_partition(Copies) ->
    Seeded = xa_air_ra_parcopy_seed(Copies, #{}, nil, nil),
    case al_null(al_nth(1, Seeded)) of
        true -> [al_nth(2, Seeded), nil];
        false -> xa_air_ra_parcopy_expand(al_nth(2, Seeded), al_nth(0, Seeded), al_nth(1, Seeded), nil, nil)
    end.

%% Counts how many pending parallel copies still read each source location to find safe overwrite targets.
xa_air_ra_parcopy_src_counts(Rem, Counts) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true -> Counts;
        false ->
            S = al_cdr(al_car(Rem)),
            C0 = maps:get(S, Counts, nil),
            xa_air_ra_parcopy_src_counts(
                al_cdr(Rem),
                al_put(Counts, S, al_wrap((case (C0 =:= nil orelse C0 =:= []) of
                    true -> 0;
                    false -> C0
                end + 1)))
            )
    end.

%% Finds a pending copy whose destination has zero remaining readers so it can be emitted without clobbering live inputs.
xa_air_ra_parcopy_find_ready(Rem, Counts, PrevRev) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true -> nil;
        false ->
            P = al_car(Rem),
            C0 = maps:get(al_car(P), Counts, nil),
            case (case (C0 =:= nil orelse C0 =:= []) of
                true -> 0;
                false -> C0
            end =:= 0) of
                true -> al_cons(P, xa_rev_prepend(PrevRev, al_cdr(Rem)));
                false -> xa_air_ra_parcopy_find_ready(al_cdr(Rem), Counts, al_cons(P, PrevRev))
            end
    end.

%% True when some pending copy of `rem` reads location `d`.
xa_air_ra_parcopy_read_p(Rem, D) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true -> nil;
        false -> case (al_cdr(al_car(Rem)) =:= D) of
            true -> true;
            false -> xa_air_ra_parcopy_read_p(al_cdr(Rem), D)
        end
    end.

%% xa-air-ra-parcopy-find-ready for a short pending list `all`: a copy is ready when no pending copy reads its
%% destination (a zero source count), found by scanning instead of building the count map; same pick and order.
xa_air_ra_parcopy_find_ready_l(Rem, All, PrevRev) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true -> nil;
        false ->
            P = al_car(Rem),
            case al_truthy(xa_air_ra_parcopy_read_p(All, al_car(P))) of
                true -> xa_air_ra_parcopy_find_ready_l(al_cdr(Rem), All, al_cons(P, PrevRev));
                false -> al_cons(P, xa_rev_prepend(PrevRev, al_cdr(Rem)))
            end
    end.

%% Picks a slot-targeted copy within a cycle so x86-64 can break memory cycles via `scratch-slot` instead of starving `r11`.
xa_air_ra_parcopy_find_slot_pair(Rem) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_ra_parcopy_slot_p(al_car(al_car(Rem)))) of
            true -> al_car(Rem);
            false -> xa_air_ra_parcopy_find_slot_pair(al_cdr(Rem))
        end
    end.

%% Redirects all pending copies reading `old-src` to read from the cycle-break temporary `new-src`.
xa_air_ra_parcopy_rewrite_src(Rem, OldSrc, NewSrc, Acc) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Rem),
            xa_air_ra_parcopy_rewrite_src(
                al_cdr(Rem),
                OldSrc,
                NewSrc,
                al_cons(case (al_cdr(P) =:= OldSrc) of
                    true -> al_cons(al_car(P), NewSrc);
                    false -> P
                end, Acc)
            )
    end.

%% Emit move lowering mem-to-mem via `mem-tmp` (never emitting mem-to-mem directly!)
xa_air_ra_parcopy_emit_mov(Dst, Src, MemTmp, Acc) ->
    case (al_truthy(xa_air_ra_parcopy_slot_p(Dst)) andalso al_truthy(xa_air_ra_parcopy_slot_p(Src))) of
        true -> [[mov, Dst, MemTmp] | al_cons([mov, MemTmp, Src], Acc)];
        false -> al_cons([mov, Dst, Src], Acc)
    end.

%% The pending copy of `rem` reading location `loc`, or nil.
xa_air_ra_parcopy_reader(Rem, Loc) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true -> nil;
        false -> case (al_cdr(al_car(Rem)) =:= Loc) of
            true -> al_car(Rem);
            false -> xa_air_ra_parcopy_reader(al_cdr(Rem), Loc)
        end
    end.

%% True when the cycle from copy `p` (each destination read by the next pending copy, back to `p0`, at most `k` steps)
%% holds a slot-to-slot copy, or is no simple cycle, so the memory temp `r11` cannot hold its broken value.
xa_air_ra_parcopy_cycle_m2m_p(Rem, P0, P, K) ->
    Nx = xa_air_ra_parcopy_reader(Rem, al_car(P)),
    case ((Nx =:= nil orelse Nx =:= []) orelse (K =< 0)) of
        true -> true;
        false -> case (al_truthy(xa_air_ra_parcopy_slot_p(al_car(P))) andalso
            al_truthy(xa_air_ra_parcopy_slot_p(al_cdr(P)))) of
            true -> true;
            false -> case (al_car(Nx) =:= al_car(P0)) of
                true -> nil;
                false -> xa_air_ra_parcopy_cycle_m2m_p(Rem, P0, Nx, al_wrap((K - 1)))
            end
        end
    end.

%% The first register of `rtmps` (`(reg . free-p)`) that may break the cycle through pending copy `p0` (all pending
%% copies lie on simple cycles when none is ready): a free register (no memory move uses it) always, the memory temp
%% only for a cycle without a slot-to-slot copy, since only that cycle's copies run while it holds the broken value.
%% `m2m` is 'unknown until the cycle is walked; nil when no register may.
xa_air_ra_parcopy_pick_rtmp(Rem, P0, Rtmps, M2m) ->
    case (Rtmps =:= nil orelse Rtmps =:= []) of
        true -> nil;
        false -> case al_truthy(al_cdr(al_car(Rtmps))) of
            true -> al_car(al_car(Rtmps));
            false -> case (M2m =:= unknown) of
                true -> xa_air_ra_parcopy_pick_rtmp(
                    Rem,
                    P0,
                    Rtmps,
                    xa_air_ra_parcopy_cycle_m2m_p(Rem, P0, P0, xa_list_len(Rem))
                );
                false -> case (not al_truthy(M2m)) of
                    true -> al_car(al_car(Rtmps));
                    false -> xa_air_ra_parcopy_pick_rtmp(Rem, P0, al_cdr(Rtmps), M2m)
                end
            end
        end
    end.

%% True when a copy of `copies` reads or writes location `loc`.
xa_air_ra_parcopy_touches_p(Copies, Loc) ->
    case (Copies =:= nil orelse Copies =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Copies)) =:= Loc) orelse (al_cdr(al_car(Copies)) =:= Loc)) of
            true -> true;
            false -> xa_air_ra_parcopy_touches_p(al_cdr(Copies), Loc)
        end
    end.

%% Sequentializes a register-class copy partition by emitting ready moves and breaking remaining cycles with bounded
%% steps. The cycle to break is the one through a slot destination when `slot-cycle-tmp` (x64 scratch-slot) is set
%% and one exists, else the first pending copy's; its temp is a register of `rtmps` (xa-air-ra-parcopy-pick-rtmp) when
%% one may, else `slot-cycle-tmp` at that slot or `cycle-tmp` (A64 x16 while x17 moves mem-to-mem, or fp/simd temps).
xa_air_ra_parcopy_loop(Rem, CycleTmp, MemTmp, SlotCycleTmp, Rtmps, Steps, MaxSteps, Acc) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true -> lists:reverse(Acc);
        false -> case (Steps >= MaxSteps) of
            true -> [err, "parcopy iteration cap exceeded"];
            false -> Ready = case al_truthy(xa_air_ra_len_le_p(Rem, 8)) of
                true -> xa_air_ra_parcopy_find_ready_l(Rem, Rem, nil);
                false -> xa_air_ra_parcopy_find_ready(Rem, xa_air_ra_parcopy_src_counts(Rem, #{}), nil)
            end,
            case (not (Ready =:= nil orelse Ready =:= [])) of
                true ->
                    P = al_car(Ready),
                    Nrem = al_cdr(Ready),
                    xa_air_ra_parcopy_loop(
                        Nrem,
                        CycleTmp,
                        MemTmp,
                        SlotCycleTmp,
                        Rtmps,
                        al_wrap((Steps + 1)),
                        MaxSteps,
                        xa_air_ra_parcopy_emit_mov(al_car(P), al_cdr(P), MemTmp, Acc)
                    );
                false ->
                    SlotP = case (SlotCycleTmp =:= nil orelse SlotCycleTmp =:= []) of
                        true -> nil;
                        false -> xa_air_ra_parcopy_find_slot_pair(Rem)
                    end,
                    P0 = case (SlotP =:= nil orelse SlotP =:= []) of
                        true -> al_car(Rem);
                        false -> SlotP
                    end,
                    Rt = xa_air_ra_parcopy_pick_rtmp(Rem, P0, Rtmps, unknown),
                    D0 = al_car(P0),
                    Ctmp = case (not (Rt =:= nil orelse Rt =:= [])) of
                        true -> Rt;
                        false -> case (not (SlotP =:= nil orelse SlotP =:= [])) of
                            true -> SlotCycleTmp;
                            false -> CycleTmp
                        end
                    end,
                    Nrem_1 = xa_air_ra_parcopy_rewrite_src(Rem, D0, Ctmp, nil),
                    Acc1 = xa_air_ra_parcopy_emit_mov(Ctmp, D0, MemTmp, Acc),
                    xa_air_ra_parcopy_loop(
                        Nrem_1,
                        CycleTmp,
                        MemTmp,
                        SlotCycleTmp,
                        Rtmps,
                        al_wrap((Steps + 1)),
                        MaxSteps,
                        Acc1
                    )
            end
        end
    end.

%% Runs the parallel-copy scheduler on one non-empty class partition with a `4*(N+1)` step bound.
xa_air_ra_parcopy_run_part(Part, CycleTmp, MemTmp, SlotCycleTmp, Rtmps) ->
    case (Part =:= nil orelse Part =:= []) of
        true -> nil;
        false ->
            xa_air_ra_parcopy_loop(
                Part,
                CycleTmp,
                MemTmp,
                SlotCycleTmp,
                Rtmps,
                0,
                al_wrap((4 * al_wrap((1 + xa_list_len(Part))))),
                nil
            )
    end.

%% Top-level parallel-copy resolver without frame facts (xa-air-ra-resolve-parcopy-fp).
xa_air_ra_resolve_parcopy(Copies, TmpReg) ->
    xa_air_ra_resolve_parcopy_fp(Copies, TmpReg, nil).

%% Validates, partitions GPR vs FP/SIMD copies and emits mem-to-mem-free moves. x86-64 GPR cycles break through `r11`
%% unless a slot-to-slot copy needs it (never through an XMM register: a `val` would lose its GC-root provenance).
%% `fpo`, a frame fact of a function without SIMD values (nil: none), is `(list fp-reg)`: scalar FP slot-to-slot copies
%% then move through `r11` and FP cycles break through `fp-reg` (the free FP scratch `xmm15`) or `r11`, never through a
%% frame slot.
xa_air_ra_resolve_parcopy_fp(Copies, TmpReg, Fpo) ->
    Verr = case al_truthy(xa_air_ra_len_le_p(Copies, 8)) of
        true -> xa_air_ra_parcopy_validate_l(Copies, TmpReg, nil);
        false -> xa_air_ra_parcopy_validate(Copies, TmpReg, #{})
    end,
    case (not (Verr =:= nil orelse Verr =:= [])) of
        true -> Verr;
        false ->
            Filtered = xa_air_ra_parcopy_filter_self(Copies, nil),
            IsA64 = (TmpReg =:= "x16"),
            ScalP = ((is_list(Fpo) andalso Fpo =/= []) andalso (not al_truthy(IsA64))),
            Fpr = case (al_truthy(ScalP) andalso
                (not al_null(al_car(Fpo))) andalso
                (not al_truthy(xa_air_ra_parcopy_touches_p(Filtered, al_car(Fpo))))) of
                true -> al_car(Fpo);
                false -> nil
            end,
            case (Filtered =:= nil orelse Filtered =:= []) of
                true -> nil;
                false -> case al_null(al_cdr(Filtered)) of
                    true -> D = al_car(al_car(Filtered)),
                    S = al_cdr(al_car(Filtered)),
                    lists:reverse(xa_air_ra_parcopy_emit_mov(
    D,
    S,
    case (not (al_truthy(xa_air_ra_parcopy_fp_simd_p(D)) orelse al_truthy(xa_air_ra_parcopy_fp_simd_p(S)))) of
        true -> case al_truthy(IsA64) of
            true -> "x17";
            false -> TmpReg
        end;
        false -> case (al_truthy(xa_air_ra_parcopy_simd_loc_p(D)) orelse al_truthy(xa_air_ra_parcopy_simd_loc_p(S))) of
            true -> ['simd-tmp2'];
            false -> case al_truthy(ScalP) of
                true -> TmpReg;
                false -> ['fp-tmp2']
            end
        end
    end,
    nil
));
                    false -> Parts = xa_air_ra_parcopy_partition(Filtered),
                    GprPart = al_nth(0, Parts),
                    FpSimdPart = al_nth(1, Parts),
                    GprMemTmp = case al_truthy(IsA64) of
                        true -> "x17";
                        false -> TmpReg
                    end,
                    GprSlotTmp = case al_truthy(IsA64) of
                        true -> nil;
                        false -> ['scratch-slot']
                    end,
                    GprRt = case al_truthy(IsA64) of
                        true -> nil;
                        false -> [[TmpReg]]
                    end,
                    RGpr = xa_air_ra_parcopy_run_part(GprPart, TmpReg, GprMemTmp, GprSlotTmp, GprRt),
                    case ((is_list(RGpr) andalso RGpr =/= []) andalso (al_car(RGpr) =:= err)) of
                        true -> RGpr;
                        false ->
                            HasYmm = xa_air_ra_parcopy_has_ymm_p(FpSimdPart),
                            HasSimd = xa_air_ra_parcopy_has_simd_p(FpSimdPart),
                            Scal = case al_truthy(ScalP) of true -> (not al_truthy(HasSimd)); false -> nil end,
                            FpCycleTmp = case al_truthy(HasYmm) of
                                true -> ['ymm-tmp'];
                                false -> case al_truthy(HasSimd) of
                                    true -> ['simd-tmp'];
                                    false -> ['fp-tmp']
                                end
                            end,
                            FpMemTmp = case al_truthy(HasSimd) of
                                true -> ['simd-tmp2'];
                                false -> case al_truthy(Scal) of
                                    true -> TmpReg;
                                    false -> ['fp-tmp2']
                                end
                            end,
                            FpRt = case (not al_truthy(Scal)) of
                                true -> nil;
                                false -> case (Fpr =:= nil orelse Fpr =:= []) of
                                    true -> [[TmpReg]];
                                    false -> [al_cons(Fpr, true)]
                                end
                            end,
                            RFpSimd = xa_air_ra_parcopy_run_part(FpSimdPart, FpCycleTmp, FpMemTmp, nil, FpRt),
                            case ((is_list(RFpSimd) andalso RFpSimd =/= []) andalso (al_car(RFpSimd) =:= err)) of
                                true -> RFpSimd;
                                false -> xa_append_fast(RGpr, RFpSimd)
                            end
                    end
                end
            end
    end.

%% Result record:
%% (vec 'ra-result mode target-name loc-map loc-vec counted-p n-gc-slots
%%      saved-roots saved-rawsave saved-fpsave raw-bytes total-frame-bytes
%%      scrub-plan parcopies moves order ivinfo save-plan)
%% Accessor for the allocator mode (`'full` or `'fast`) recorded in an `ra-result`.
xa_air_ra_res_mode(R) ->
    al_at(R, 1).

%% Accessor for the vreg-ID-to-location map (physical register or stack slot) in an `ra-result`.
xa_air_ra_res_loc_map(R) ->
    al_at(R, 3).

%% Accessor for the dense vreg-index-ordered location vector in an `ra-result`.
xa_air_ra_res_loc_vec(R) ->
    al_at(R, 4).

%% Accessor for whether the function requires a GC-counted root frame.
xa_air_ra_res_counted_p(R) ->
    al_at(R, 5).

%% Accessor for the total number of GC root slots (saved roots plus GC spills and alignment padding).
xa_air_ra_res_n_gc_slots(R) ->
    al_at(R, 6).

%% Accessor for callee-saved root registers (paired with GC slot indices when counted, bare names otherwise).
xa_air_ra_res_saved_roots(R) ->
    al_at(R, 7).

%% Accessor for callee-saved raw GPRs that must be preserved in the raw frame area.
xa_air_ra_res_saved_rawsave(R) ->
    al_at(R, 8).

%% Accessor for callee-saved FP registers that must be preserved in the raw frame area.
xa_air_ra_res_saved_fpsave(R) ->
    al_at(R, 9).

%% Accessor for the aligned byte size of the non-GC raw spill and callee-save frame area.
xa_air_ra_res_raw_bytes(R) ->
    al_at(R, 10).

%% Accessor for the aligned total stack frame size (GC header + GC slots + raw area).
xa_air_ra_res_total_frame_bytes(R) ->
    al_at(R, 11).

%% Accessor for the per-`h.arena.exit` list of dead root locations to zero before releasing an arena.
xa_air_ra_res_scrub_plan(R) ->
    al_at(R, 12).

%% Accessor for the resolved per-edge sequentialized move lists for all CFG block arguments.
xa_air_ra_res_parcopies(R) ->
    al_at(R, 13).

%% Accessor for pre/post-instruction constraint fixup, reload, spill, and tied-copy move records.
xa_air_ra_res_moves(R) ->
    al_at(R, 14).

%% Accessor for the RPO block order used to linearize and allocate the function.
xa_air_ra_res_order(R) ->
    al_at(R, 15).

%% Accessor for the `ra-ivinfo` interval and instruction metadata bundle.
xa_air_ra_res_ivinfo(R) ->
    al_at(R, 16).

%% Accessor for the cold-safepoint save plan `((pos (reg save-loc rk) ...) ...)` (ascending positions; nil if none).
xa_air_ra_res_save_plan(R) ->
    case (al_len(R) > 17) of
        true -> al_at(R, 17);
        false -> nil
    end.

%% Returns true if a location is a GC-traced stack slot `(gc-slot idx)`.
xa_air_ra_gc_slot_p(Loc) ->
    ((is_list(Loc) andalso Loc =/= []) andalso (al_car(Loc) =:= 'gc-slot')).

%% Returns true if a location is an untraced raw stack slot `(raw-slot idx)`.
xa_air_ra_raw_slot_p(Loc) ->
    ((is_list(Loc) andalso Loc =/= []) andalso (al_car(Loc) =:= 'raw-slot')).

%% Returns true if a location is either a GC stack slot or a raw stack slot.
xa_air_ra_any_slot_p(Loc) ->
    case xa_air_ra_gc_slot_p(Loc) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_ra_raw_slot_p(Loc)
    end.

%% Flag-liveness checks:
%% pre-inst moves (reload, fixup-in, tied-copy) at ipos: fstart < ipos <= fend
%% post-inst moves (spill, fixup-out) at dpos: fstart < dpos < fend
xa_air_ra_in_flag_pre_p(Pos, FlagRanges) ->
    case (FlagRanges =:= nil orelse FlagRanges =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Fr = al_car(FlagRanges),
            ((al_car(Fr) < Pos) andalso (Pos =< al_cdr(Fr)))
        end) of
            true -> true;
            false -> xa_air_ra_in_flag_pre_p(Pos, al_cdr(FlagRanges))
        end
    end.

%% Checks via linear scan whether a post-instruction move at `pos` lies strictly inside any live condition-flag range.
xa_air_ra_in_flag_post_p(Pos, FlagRanges) ->
    case (FlagRanges =:= nil orelse FlagRanges =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Fr = al_car(FlagRanges),
            ((al_car(Fr) < Pos) andalso (Pos < al_cdr(Fr)))
        end) of
            true -> true;
            false -> xa_air_ra_in_flag_post_p(Pos, al_cdr(FlagRanges))
        end
    end.

%% Advances a sorted flag-range cursor past ranges that ended strictly before `pos` for amortized-O(1) queries.
xa_air_ra_advance_fr(Pos, Frs) ->
    case ((is_list(Frs) andalso Frs =/= []) andalso (al_cdr(al_car(Frs)) < Pos)) of
        true -> xa_air_ra_advance_fr(Pos, al_cdr(Frs));
        false -> Frs
    end.

%% Fast sorted-cursor flag-liveness test (`fstart < pos <= fend`) for pre-instruction moves.
xa_air_ra_in_flag_pre_sorted_p(Pos, Frs) ->
    case (Frs =:= nil orelse Frs =:= []) of
        true -> nil;
        false ->
            Fr = al_car(Frs),
            case (al_car(Fr) >= Pos) of
                true -> nil;
                false -> case (Pos =< al_cdr(Fr)) of
                    true -> true;
                    false -> xa_air_ra_in_flag_pre_sorted_p(Pos, al_cdr(Frs))
                end
            end
    end.

%% Fast sorted-cursor flag-liveness test (`fstart < pos < fend`) for post-instruction moves.
xa_air_ra_in_flag_post_sorted_p(Pos, Frs) ->
    case (Frs =:= nil orelse Frs =:= []) of
        true -> nil;
        false ->
            Fr = al_car(Frs),
            case (al_car(Fr) >= Pos) of
                true -> nil;
                false -> case (Pos < al_cdr(Fr)) of
                    true -> true;
                    false -> xa_air_ra_in_flag_post_sorted_p(Pos, al_cdr(Frs))
                end
            end
    end.

%% Build compact clobber structure: (vec target call-sp-vec explicit-clob-map)
%% Calls and default safepoints (safepoints without explicit clobbers) share one sorted vector
%% for all scratch+fp regs instead of duplicating & sorting 24+ times per function.
xa_air_ra_clob_add_regs(Regs, Pos, Cmap) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> Cmap;
        false ->
            R = al_car(Regs),
            Cur = maps:get(R, Cmap, nil),
            xa_air_ra_clob_add_regs(al_cdr(Regs), Pos, al_put(Cmap, R, al_cons(Pos, Cur)))
    end.

%% Records instruction-specific clobber lists and tracks which positions supplied explicit clobbers.
xa_air_ra_clob_add_explicit(ClobList, TgtAll, AllPtr, AllPos, Cmap, PosM) ->
    case (ClobList =:= nil orelse ClobList =:= []) of
        true -> [Cmap, PosM, lists:reverse(AllPos)];
        false ->
            It = al_car(ClobList),
            Pos = al_car(It),
            Regs = al_cdr(It),
            case ((not (AllPtr =:= nil orelse AllPtr =:= [])) andalso (Regs =:= AllPtr)) of
                true -> xa_air_ra_clob_add_explicit(
                    al_cdr(ClobList),
                    TgtAll,
                    AllPtr,
                    al_cons(Pos, AllPos),
                    Cmap,
                    al_put(PosM, Pos, true)
                );
                false -> case (Regs =:= TgtAll) of
                    true -> xa_air_ra_clob_add_explicit(
                        al_cdr(ClobList),
                        TgtAll,
                        Regs,
                        al_cons(Pos, AllPos),
                        Cmap,
                        al_put(PosM, Pos, true)
                    );
                    false -> xa_air_ra_clob_add_explicit(
                        al_cdr(ClobList),
                        TgtAll,
                        AllPtr,
                        AllPos,
                        xa_air_ra_clob_add_regs(Regs, Pos, Cmap),
                        al_put(PosM, Pos, true)
                    )
                end
            end
    end.

%% Applies default caller-saved clobbers at safepoints that did not declare an explicit clobber list.
xa_air_ra_clob_filter_sps(Sps, ExplicitPosM, Acc) ->
    case (Sps =:= nil orelse Sps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Sps),
            case maps:is_key(P, ExplicitPosM) of
                true -> xa_air_ra_clob_filter_sps(al_cdr(Sps), ExplicitPosM, Acc);
                false -> xa_air_ra_clob_filter_sps(al_cdr(Sps), ExplicitPosM, al_cons(P, Acc))
            end
    end.

%% Checks whether an integer list is already strictly ascending after `prev`.
xa_air_ra_strict_asc_loop(Xs, Prev) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (al_car(Xs) =< Prev) of
            true -> nil;
            false -> xa_air_ra_strict_asc_loop(al_cdr(Xs), al_car(Xs))
        end
    end.

%% Normalizes an integer list into a strictly ascending sorted set, returning it unchanged when already canonical.
xa_air_ra_ensure_iset(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Xs)) of
            true -> Xs;
            false -> case al_truthy(xa_air_ra_strict_asc_loop(al_cdr(Xs), al_car(Xs))) of
                true -> Xs;
                false -> xa_air_ra_iset_from_list(Xs)
            end
        end
    end.

%% Sorts, deduplicates, and converts each register's clobber positions into a binary-searchable vector.
xa_air_ra_clob_finalize_regs(Regs, Cmap, Out) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> Out;
        false ->
            R = al_car(Regs),
            H = maps:get(R, Cmap, nil),
            case (H =:= nil orelse H =:= []) of
                true -> xa_air_ra_clob_finalize_regs(al_cdr(Regs), Cmap, Out);
                false ->
                    Sorted = xa_air_ra_iset_from_list(H),
                    xa_air_ra_clob_finalize_regs(al_cdr(Regs), Cmap, al_put(Out, R, xa_air_list_to_vec(Sorted)))
            end
    end.

%% Builds the per-physical-register sorted clobber position table from calls, safepoints, and explicit clobbers.
xa_air_ra_build_clob_map(Target, Safepoints, Calls, ClobList) ->
    HasExp = (not (ClobList =:= nil orelse ClobList =:= [])),
    TgtAll = xa_air_ra_tgt_all_caller(Target),
    Er = case al_truthy(HasExp) of
        true -> xa_air_ra_clob_add_explicit(ClobList, TgtAll, nil, nil, #{}, #{});
        false -> [#{}, #{}, nil]
    end,
    ExpRaw = al_nth(0, Er),
    ExpPosM = al_nth(1, Er),
    AllPos = al_nth(2, Er),
    DefSps = case al_truthy(HasExp) of
        true -> xa_air_ra_clob_filter_sps(Safepoints, ExpPosM, nil);
        false -> Safepoints
    end,
    Csp0 = xa_air_ra_iset_union(xa_air_ra_ensure_iset(Calls), xa_air_ra_ensure_iset(DefSps)),
    CspList = case (AllPos =:= nil orelse AllPos =:= []) of
        true -> Csp0;
        false -> xa_air_ra_iset_union(Csp0, xa_air_ra_ensure_iset(AllPos))
    end,
    CspVec = case (CspList =:= nil orelse CspList =:= []) of
        true -> nil;
        false -> xa_air_list_to_vec(CspList)
    end,
    ExpOut = case (al_len(ExpRaw) =:= 0) of
        true -> #{};
        false -> xa_air_ra_clob_finalize_regs(maps:keys(ExpRaw), ExpRaw, #{})
    end,
    al_vec([Target, CspVec, ExpOut]).

%% Groups soft fixed-operand uses `(reg pos . vid)` (latest first) into `reg -> ((pos . vid) ...)` lists in ascending
%% position order.
xa_air_ra_soft_group(Evs, M) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> M;
        false ->
            Ev = al_car(Evs),
            R = al_car(Ev),
            xa_air_ra_soft_group(al_cdr(Evs), al_put(M, R, al_cons(al_cdr(Ev), maps:get(R, M, nil))))
    end.

%% Extends a clobber structure with the soft fixed-operand map built from the interval walk's soft uses `soft-l`
%% (element 3; unchanged when there is none).
xa_air_ra_clob_map_with_soft(ClobMap, SoftL) ->
    case (SoftL =:= nil orelse SoftL =:= []) of
        true -> ClobMap;
        false -> al_vec([al_at(ClobMap, 0), al_at(ClobMap, 1), al_at(ClobMap, 2), xa_air_ra_soft_group(SoftL, #{})])
    end.

%% Tests via binary search whether physical register `preg` is clobbered strictly inside live interval `(s, e)`.
xa_air_ra_reg_clobbered_p(Preg, S, E, ClobMap) ->
    case (S < 0) of
        true -> nil;
        false ->
            Tgt = al_at(ClobMap, 0),
            CspV = al_at(ClobMap, 1),
            ExpM = al_at(ClobMap, 2),
            case ((not (CspV =:= nil orelse CspV =:= [])) andalso
                (al_truthy(xa_air_ra_tgt_is_scratch_p(Tgt, Preg)) orelse
                    al_truthy(xa_air_ra_tgt_is_fp_p(Tgt, Preg))) andalso
                al_truthy(xa_air_ra_vec_any_between_p(CspV, S, E))) of
                true -> true;
                false -> case (al_len(ExpM) =:= 0) of
                    true -> nil;
                    false -> V = maps:get(Preg, ExpM, nil),
                    case (V =:= nil orelse V =:= []) of
                        true -> nil;
                        false -> xa_air_ra_vec_any_between_p(V, S, E)
                    end
                end
            end
    end.

%% Walks crossed positions `ps`: a call or default safepoint (in `csp-v`) clobbers every scratch/FP register (`all-p`),
%% an explicit clobber list only the registers indexed in `ev`.
xa_air_ra_reg_clobbered_at_loop(Ps, AllP, CspV, Ev) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case (al_truthy(AllP) andalso al_truthy(xa_air_ra_vec_has_p(CspV, al_car(Ps)))) of
            true -> true;
            false -> case ((not (Ev =:= nil orelse Ev =:= [])) andalso al_truthy(xa_air_ra_vec_has_p(Ev, al_car(Ps)))) of
                true -> true;
                false -> xa_air_ra_reg_clobbered_at_loop(al_cdr(Ps), AllP, CspV, Ev)
            end
        end
    end.

%% True when physical register `preg` is clobbered at any of the positions in `ps`.
xa_air_ra_reg_clobbered_at_p(Preg, Ps, ClobMap) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false ->
            Tgt = al_at(ClobMap, 0),
            CspV = al_at(ClobMap, 1),
            ExpM = al_at(ClobMap, 2),
            AllP = case (not (CspV =:= nil orelse CspV =:= [])) of
                true ->
                    case xa_air_ra_tgt_is_scratch_p(Tgt, Preg) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_air_ra_tgt_is_fp_p(Tgt, Preg)
                    end;
                false -> nil
            end,
            xa_air_ra_reg_clobbered_at_loop(
                Ps,
                AllP,
                CspV,
                case (al_len(ExpM) =:= 0) of
                    true -> nil;
                    false -> maps:get(Preg, ExpM, nil)
                end
            )
    end.

%% True when `preg` is clobbered by an instruction interval `iv` is live across: its hole-aware crossed positions when
%% known, else any clobber strictly inside its linear span.
xa_air_ra_iv_clobbered_p(Preg, Iv, ClobMap) ->
    Xp = xa_air_ra_iv_xp(Iv),
    case (Xp =:= span) of
        true -> xa_air_ra_reg_clobbered_p(Preg, al_at(Iv, 2), al_at(Iv, 3), ClobMap);
        false -> xa_air_ra_reg_clobbered_at_p(Preg, Xp, ClobMap)
    end.

%% True when two ascending closed range lists `((lo . hi) ...)` share a position.
xa_air_ra_ranges_meet_p(A, B) ->
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> nil;
        false -> case (al_cdr(al_car(A)) < al_car(al_car(B))) of
            true -> xa_air_ra_ranges_meet_p(al_cdr(A), B);
            false -> case (al_cdr(al_car(B)) < al_car(al_car(A))) of
                true -> xa_air_ra_ranges_meet_p(A, al_cdr(B));
                false -> true
            end
        end
    end.

%% True when ascending range list `a` intersects single closed range `[lo, hi]`.
xa_air_ra_ranges_meet1_p(A, Lo, Hi) ->
    case (A =:= nil orelse A =:= []) of
        true -> nil;
        false -> case (al_cdr(al_car(A)) < Lo) of
            true -> xa_air_ra_ranges_meet1_p(al_cdr(A), Lo, Hi);
            false -> case (al_car(al_car(A)) =< Hi) of
                true -> true;
                false -> nil
            end
        end
    end.

%% Fast-path occupancy fit check for a single closed range `[lo, hi]`.
xa_air_ra_lx_fits1_p(Occ, Lo, Hi) ->
    case (Occ =:= nil orelse Occ =:= []) of
        true -> true;
        false ->
            E0 = al_car(Occ),
            Oend = al_car(E0),
            case (Oend < Lo) of
                true -> xa_air_ra_lx_fits1_p(al_cdr(Occ), Lo, Hi);
                false ->
                    Ors = al_car(al_cdr(E0)),
                    case al_null(al_cdr(Ors)) of
                        true -> case (al_car(al_car(Ors)) =< Hi) of
                            true -> nil;
                            false -> xa_air_ra_lx_fits1_p(al_cdr(Occ), Lo, Hi)
                        end;
                        false -> case al_truthy(xa_air_ra_ranges_meet1_p(Ors, Lo, Hi)) of
                            true -> nil;
                            false -> xa_air_ra_lx_fits1_p(al_cdr(Occ), Lo, Hi)
                        end
                    end
            end
    end.

%% True when no unexpired occupant in `occ` has a live range meeting the ranges `rs` of an interval starting at `s`.
xa_air_ra_lx_fits_p(Occ, Rs, S) ->
    case (Occ =:= nil orelse Occ =:= []) of
        true -> true;
        false -> case ((is_list(Rs) andalso Rs =/= []) andalso al_null(al_cdr(Rs))) of
            true -> xa_air_ra_lx_fits1_p(Occ, al_car(al_car(Rs)), al_cdr(al_car(Rs)));
            false -> case ((al_car(al_car(Occ)) >= S) andalso
                al_truthy(xa_air_ra_ranges_meet_p(al_car(al_cdr(al_car(Occ))), Rs))) of
                true -> nil;
                false -> xa_air_ra_lx_fits_p(al_cdr(Occ), Rs, S)
            end
        end
    end.

%% True when every unexpired occupant of `occ` whose ranges meet `rs` belongs to copy class `cls` (it holds the same bits).
xa_air_ra_lx_fits_class_p(Occ, Rs, S, Cls) ->
    case (Occ =:= nil orelse Occ =:= []) of
        true -> true;
        false -> case ((al_car(al_car(Occ)) >= S) andalso
            (not (xa_air_ra_iv_class(al_cdr(al_cdr(al_car(Occ)))) =:= Cls)) andalso
            al_truthy(xa_air_ra_ranges_meet_p(al_car(al_cdr(al_car(Occ))), Rs))) of
            true -> nil;
            false -> xa_air_ra_lx_fits_class_p(al_cdr(Occ), Rs, S, Cls)
        end
    end.

%% True when pure copy `iv` may take its source's register (occupancy `occ`): it crosses no call, safepoint, or cold
%% safepoint (explicit arithmetic clobbers are excluded by `cm` at the caller) and conflicts only with its copy class.
xa_air_ra_lx_copy_fits_p(Occ, Iv, Rs, S) ->
    R = xa_air_ra_iv_croot(Iv),
    case (not (R =:= nil orelse R =:= [])) of
        true ->
            case al_null(al_at(Iv, 4)) of
                true ->
                    case (not (xa_air_ra_iv_xp(Iv) =:= csp)) of
                        true ->
                            xa_air_ra_lx_fits_class_p(Occ, Rs, S, R);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Unexpired occupants (span end at or after `s`) of an occupancy list (reversed).
xa_air_ra_occ_live(Occ, S, Acc) ->
    case (Occ =:= nil orelse Occ =:= []) of
        true -> Acc;
        false -> case (al_car(al_car(Occ)) < S) of
            true -> xa_air_ra_occ_live(al_cdr(Occ), S, Acc);
            false -> case ((Acc =:= nil orelse Acc =:= []) andalso al_null(al_cdr(Occ))) of
                true -> Occ;
                false -> xa_air_ra_occ_live(al_cdr(Occ), S, al_cons(al_car(Occ), Acc))
            end
        end
    end.

%% Returns nil for no conflict, the only conflicting occupancy record, or 'many. Eviction can never
%% take a second conflicting occupant, so stop there instead of materializing and traversing a list.
% local
xa_air_ra_lx_conflict(Occ, Rs, S, First) ->
    case (Occ =:= nil orelse Occ =:= []) of
        true -> First;
        false -> case ((al_car(al_car(Occ)) >= S) andalso
            al_truthy(xa_air_ra_ranges_meet_p(al_car(al_cdr(al_car(Occ))), Rs))) of
            true -> case (First =:= nil orelse First =:= []) of
                true -> xa_air_ra_lx_conflict(al_cdr(Occ), Rs, S, al_car(Occ));
                false -> many
            end;
            false -> xa_air_ra_lx_conflict(al_cdr(Occ), Rs, S, First)
        end
    end.

%% Occupancy list without the entry `ent` (identity), reversed.
xa_air_ra_occ_drop(Occ, Ent, Acc) ->
    case (Occ =:= nil orelse Occ =:= []) of
        true -> Acc;
        false -> case (al_car(Occ) =:= Ent) of
            true -> xa_air_ra_occ_drop(al_cdr(Occ), Ent, Acc);
            false -> xa_air_ra_occ_drop(al_cdr(Occ), Ent, al_cons(al_car(Occ), Acc))
        end
    end.

%% True when an ascending `(pos . vid)` list holds a position strictly inside a range of `rs` that belongs to another vreg.
xa_air_ra_soft_hit_p(Ps, Vid, Rs) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Rs =:= nil orelse Rs =:= [])) of
        true -> nil;
        false -> case (al_cdr(al_car(Rs)) =< al_car(al_car(Ps))) of
            true -> xa_air_ra_soft_hit_p(Ps, Vid, al_cdr(Rs));
            false -> case (al_car(al_car(Rs)) >= al_car(al_car(Ps))) of
                true -> xa_air_ra_soft_hit_p(al_cdr(Ps), Vid, Rs);
                false -> case (al_cdr(al_car(Ps)) =:= Vid) of
                    true -> xa_air_ra_soft_hit_p(al_cdr(Ps), Vid, Rs);
                    false -> true
                end
            end
        end
    end.

%% First register of index list `cands` that interval `vid` (ranges `rs`, start `s`, clobber mask `cm`) fits in and is
%% unclobbered at, skipping soft fixed-operand clobbers (a variable shift count in rcx: the backend saves and restores
%% that register around the instruction) when `softv` (index -> ascending `(pos . vid)` list) is given; -1 if none.
xa_air_ra_lx_free_pass(Cands, Active, Rs, S, Cm, Softv, Vid) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> -1;
        false ->
            I = al_car(Cands),
            case (((Cm band al_wrap((1 bsl (I band 63)))) =:= 0) andalso
                al_truthy(begin
                    Occ = al_at(Active, I),
                    case (Occ =:= nil orelse Occ =:= []) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_air_ra_lx_fits_p(Occ, Rs, S)
                    end
                end) andalso
                ((Softv =:= nil orelse Softv =:= []) orelse
                    al_truthy(begin
                        Ps = al_at(Softv, I),
                        ((Ps =:= nil orelse Ps =:= []) orelse (not al_truthy(xa_air_ra_soft_hit_p(Ps, Vid, Rs))))
                    end))) of
                true -> I;
                false -> xa_air_ra_lx_free_pass(al_cdr(Cands), Active, Rs, S, Cm, Softv, Vid)
            end
    end.

%% Free candidate register index for an interval, preferring one without soft fixed-operand clobbers; -1 if none.
xa_air_ra_lx_pick_free(Cands, Active, Rs, S, Cm, Softv, Vid) ->
    case (Softv =:= nil orelse Softv =:= []) of
        true -> xa_air_ra_lx_free_pass(Cands, Active, Rs, S, Cm, nil, Vid);
        false ->
            I = xa_air_ra_lx_free_pass(Cands, Active, Rs, S, Cm, Softv, Vid),
            case (I < 0) of
                true -> xa_air_ra_lx_free_pass(Cands, Active, Rs, S, Cm, nil, Vid);
                false -> I
            end
    end.

%% Lazy-deletion expiration for a hole-aware spill bank `#(act free nx end-m occ-m arid-m)`: moves slots whose
%% current `end-m` ended strictly before `s` to `free` (marking `end-m = -2` and clearing `occ-m`/`arid-m`).
% local
% -spec xa_air_ra_sb_expire(any(), any(), integer(), any(), any(), any(), integer()) -> any().
xa_air_ra_sb_expire(Act, Free, Nx, EndM, OccM, AridM, S) ->
    case ((Act =:= nil orelse Act =:= []) orelse (xa_air_ra_heap_min_key(Act) >= S)) of
        true -> al_vec([Act, Free, Nx, EndM, OccM, AridM]);
        false ->
            K = xa_air_ra_heap_min_key(Act),
            Slot = xa_air_ra_heap_min_val(Act),
            Act1 = xa_air_ra_heap_pop(Act),
            Cur = maps:get(Slot, EndM, nil),
            case (is_number(Cur) andalso (Cur =:= K)) of
                true ->
                    xa_air_ra_sb_expire(
                        Act1,
                        xa_air_ra_heap_push(Free, Slot, Slot),
                        Nx,
                        al_put(EndM, Slot, -2),
                        maps:remove(Slot, OccM),
                        maps:remove(Slot, AridM),
                        S
                    );
                false -> xa_air_ra_sb_expire(Act1, Free, Nx, EndM, OccM, AridM, S)
            end
    end.

%% Pops the lowest-index still-free (`end-m == -2`) slot from `free`, skipping entries already taken by coalescing.
% local
xa_air_ra_sb_pop_free(Free, EndM) ->
    case (Free =:= nil orelse Free =:= []) of
        true -> [-1];
        false ->
            Slot = xa_air_ra_heap_min_val(Free),
            F1 = xa_air_ra_heap_pop(Free),
            case (maps:get(Slot, EndM, nil) =:= -2) of
                true -> al_cons(Slot, F1);
                false -> xa_air_ra_sb_pop_free(F1, EndM)
            end
    end.

%% Commits spilled interval `iv` (ranges `rs`, `[s, e]`, arena-born `arid-p`) into `slot` of bank `bk`; returns `(slot . bk1)`.
% local
% -spec xa_air_ra_sb_commit(any(), integer(), any(), any(), integer(), integer(), any()) -> any().
xa_air_ra_sb_commit(Bk, Slot, Iv, Rs, S, E, AridP) ->
    Act = al_at(Bk, 0),
    Free = al_at(Bk, 1),
    Nx = al_at(Bk, 2),
    EndM = al_at(Bk, 3),
    OccM = al_at(Bk, 4),
    AridM = al_at(Bk, 5),
    Oe0 = maps:get(Slot, EndM, nil),
    Oe = case is_number(Oe0) of
        true -> Oe0;
        false -> -2
    end,
    Ne = case ((Oe =:= -2) orelse (E > Oe)) of
        true -> E;
        false -> Oe
    end,
    Act1 = case ((Oe =:= -2) orelse (Ne > Oe)) of
        true -> xa_air_ra_heap_push(Act, Ne, Slot);
        false -> Act
    end,
    Occ0 = case ((Oe =:= -2) orelse (S < 0)) of
        true -> nil;
        false -> xa_air_ra_occ_live(maps:get(Slot, OccM, nil), S, nil)
    end,
    Occ1 = case (S < 0) of
        true -> OccM;
        false -> al_put(OccM, Slot, al_cons([E | al_cons(Rs, Iv)], Occ0))
    end,
    al_cons(Slot, al_vec([
    Act1,
    Free,
    case (Slot >= Nx) of
        true -> al_wrap((Slot + 1));
        false -> Nx
    end,
    al_put(EndM, Slot, Ne),
    Occ1,
    case al_truthy(AridP) of
        true -> al_put(AridM, Slot, true);
        false -> AridM
    end
])).

%% Finds an already-assigned same-bank spill slot among edge-copy partners `ps` whose ranges do not meet `rs`, or -1.
% local
% -spec xa_air_ra_sb_partner(any(), any(), any(), any(), integer(), any(), any(), any()) -> integer().
xa_air_ra_sb_partner(Ps, Locs, GcP, Rs, S, EndM, OccM, AridM) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> -1;
        false ->
            Pl = maps:get(al_car(Ps), Locs, nil),
            Same = case al_truthy(GcP) of
                true -> xa_air_ra_gc_slot_p(Pl);
                false -> xa_air_ra_raw_slot_p(Pl)
            end,
            Slot = case al_truthy(Same) of
                true -> al_nth(1, Pl);
                false -> -1
            end,
            Oe = case (Slot >= 0) of
                true -> maps:get(Slot, EndM, nil);
                false -> nil
            end,
            Ok = case (Slot >= 0) of
                true ->
                    case (Oe =:= -2) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(GcP) of
                                true ->
                                    case (not maps:is_key(Slot, AridM)) of
                                        true ->
                                            xa_air_ra_lx_fits_p(maps:get(Slot, OccM, nil), Rs, S);
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end;
                false -> nil
            end,
            case al_truthy(Ok) of
                true -> Slot;
                false -> xa_air_ra_sb_partner(al_cdr(Ps), Locs, GcP, Rs, S, EndM, OccM, AridM)
            end
    end.

%% Scans active GC slots `[i, lim)` for a dead-interval lifetime-hole fit (disjoint ranges), or -1.
% local
% -spec xa_air_ra_sb_hole(integer(), integer(), any(), any(), integer(), any(), any()) -> integer().
xa_air_ra_sb_hole(I, Lim, GcP, Rs, S, OccM, AridM) ->
    case ((not al_truthy(GcP)) orelse (I >= Lim)) of
        true -> -1;
        false -> case ((not maps:is_key(I, AridM)) andalso
            al_truthy(xa_air_ra_lx_fits_p(maps:get(I, OccM, nil), Rs, S))) of
            true -> I;
            false -> xa_air_ra_sb_hole(al_wrap((I + 1)), Lim, GcP, Rs, S, OccM, AridM)
        end
    end.

%% Allocates a same-bank spill slot: optional partner coalescing, expired-slot reuse, optional bounded hole reuse, or fresh.
% local
% -spec xa_air_ra_sb_alloc(any(), any(), any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_ra_sb_alloc(Bk, Iv, Rs, S, E, GcP, Locs, HoleOk) ->
    AridP = case al_truthy(GcP) of
        true ->
            ((al_len(Iv) > 8) andalso (not al_null(al_at(Iv, 8))));
        false -> nil
    end,
    Bk1 = xa_air_ra_sb_expire(
        al_at(Bk, 0),
        al_at(Bk, 1),
        al_at(Bk, 2),
        al_at(Bk, 3),
        al_at(Bk, 4),
        al_at(Bk, 5),
        S
    ),
    Nx = al_at(Bk1, 2),
    EndM = al_at(Bk1, 3),
    OccM = al_at(Bk1, 4),
    AridM = al_at(Bk1, 5),
    P0 = case ((not al_truthy(HoleOk)) orelse (S < 0) orelse al_truthy(AridP)) of
        true -> -1;
        false -> xa_air_ra_sb_partner(xa_air_ra_iv_ein(Iv), Locs, GcP, Rs, S, EndM, OccM, AridM)
    end,
    Ps = case ((not al_truthy(HoleOk)) orelse (P0 >= 0) orelse (S < 0) orelse al_truthy(AridP)) of
        true -> P0;
        false -> xa_air_ra_sb_partner(xa_air_ra_iv_eout(Iv), Locs, GcP, Rs, S, EndM, OccM, AridM)
    end,
    case (Ps >= 0) of
        true -> xa_air_ra_sb_commit(Bk1, Ps, Iv, Rs, S, E, AridP);
        false ->
            Pf = xa_air_ra_sb_pop_free(al_at(Bk1, 1), EndM),
            Fs = al_car(Pf),
            Bk2 = al_vec([al_at(Bk1, 0), al_cdr(Pf), Nx, EndM, OccM, AridM]),
            case (Fs >= 0) of
                true -> xa_air_ra_sb_commit(Bk2, Fs, Iv, Rs, S, E, AridP);
                false ->
                    Hs = case ((not al_truthy(HoleOk)) orelse (S < 0) orelse al_truthy(AridP) orelse (Nx =< 0)) of
                        true -> -1;
                        false -> xa_air_ra_sb_hole(0, xa_air_ra_min2(Nx, 32), GcP, Rs, S, OccM, AridM)
                    end,
                    xa_air_ra_sb_commit(
                        Bk2,
                        case (Hs >= 0) of
                            true -> Hs;
                            false -> Nx
                        end,
                        Iv,
                        Rs,
                        S,
                        E,
                        AridP
                    )
            end
    end.

%% Copy-class spill-bank key `(cls . bank)` for non-SIMD spilled intervals that may safely share one stack slot
%% (unconditionally skips intervals crossing any safepoint or `'csp` to satisfy `xa-air-ra-chk-coloc` in both GC
%% and `nogc` functions, and separates `'gc`/`'raw` banks when `allow-gc-p` is set).
% local
xa_air_ra_spill_cc_key(Iv, AllowGcP) ->
    Rk = xa_air_ra_rep_kind(al_at(Iv, 1)),
    case ((Rk =:= simd) orelse (al_len(Iv) < 6)) of
        true -> nil;
        false -> case (al_truthy(al_at(Iv, 4)) orelse (xa_air_ra_iv_xp(Iv) =:= csp)) of
            true -> nil;
            false -> al_cons(xa_air_ra_iv_class(Iv), case (al_truthy(AllowGcP) andalso (Rk =:= val)) of
    true -> gc;
    false -> raw
end)
        end
    end.

%% Precompute `(max-end . multi-p)` per `(cls . bank)` so multi-member copy classes reserve their full `[s, e_cls]`
%% span while single-member intervals keep their exact hole-aware live ranges for dead-interval slot reuse.
% local
xa_air_ra_spill_cc_ends(Ivs, AllowGcP, Acc) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> Acc;
        false ->
            Iv = al_car(Ivs),
            K = xa_air_ra_spill_cc_key(Iv, AllowGcP),
            E = al_at(Iv, 3),
            Cur = case (K =:= nil orelse K =:= []) of
                true -> nil;
                false -> maps:get(K, Acc, nil)
            end,
            xa_air_ra_spill_cc_ends(
                al_cdr(Ivs),
                AllowGcP,
                case (K =:= nil orelse K =:= []) of
                    true -> Acc;
                    false -> case (Cur =:= nil orelse Cur =:= []) of
                        true -> al_put(Acc, K, [E]);
                        false -> al_put(Acc, K, al_cons(case (E > al_car(Cur)) of
                    true -> E;
                    false -> al_car(Cur)
                end, true))
                    end
                end
            )
    end.

%% Pack spill homes by strictly separated GC/raw banks with optional partner/hole reuse, expired reuse, and copy-class sharing.
xa_air_ra_pack_spill_slots(Ivs, AllowGcP, Locs, Gbk, Rbk, Sizes, Cends, Cslots, HoleOk) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> al_vec([Locs, al_at(Gbk, 2), al_at(Rbk, 2), Sizes]);
        false ->
            Iv = al_car(Ivs),
            Vid = al_at(Iv, 0),
            Rk = xa_air_ra_rep_kind(al_at(Iv, 1)),
            S = al_at(Iv, 2),
            Ck0 = xa_air_ra_spill_cc_key(Iv, AllowGcP),
            Ce = case (Ck0 =:= nil orelse Ck0 =:= []) of
                true -> nil;
                false -> maps:get(Ck0, Cends, nil)
            end,
            Ck = case ((is_list(Ce) andalso Ce =/= []) andalso al_truthy(al_cdr(Ce))) of
                true -> Ck0;
                false -> nil
            end,
            Hit = case (Ck =:= nil orelse Ck =:= []) of
                true -> nil;
                false -> maps:get(Ck, Cslots, nil)
            end,
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true ->
                    xa_air_ra_pack_spill_slots(
                        al_cdr(Ivs),
                        AllowGcP,
                        al_put(Locs, Vid, Hit),
                        Gbk,
                        Rbk,
                        Sizes,
                        Cends,
                        Cslots,
                        HoleOk
                    );
                false ->
                    E0 = al_at(Iv, 3),
                    E = case (Ck =:= nil orelse Ck =:= []) of
                        true -> E0;
                        false -> al_car(Ce)
                    end,
                    Rs = case (Ck =:= nil orelse Ck =:= []) of
                        true -> xa_air_ra_iv_ranges(Iv);
                        false -> [al_cons(S, E)]
                    end,
                    case (al_truthy(AllowGcP) andalso (Rk =:= val)) of
                        true ->
                            A = xa_air_ra_sb_alloc(Gbk, Iv, Rs, S, E, true, Locs, HoleOk),
                            Loc = ['gc-slot', al_car(A)],
                            xa_air_ra_pack_spill_slots(
                                al_cdr(Ivs),
                                AllowGcP,
                                al_put(Locs, Vid, Loc),
                                al_cdr(A),
                                Rbk,
                                Sizes,
                                Cends,
                                case (Ck =:= nil orelse Ck =:= []) of
                                    true -> Cslots;
                                    false -> al_put(Cslots, Ck, Loc)
                                end,
                                HoleOk
                            );
                        false ->
                            A_1 = xa_air_ra_sb_alloc(Rbk, Iv, Rs, S, E, nil, Locs, HoleOk),
                            Slot = al_car(A_1),
                            Loc_1 = ['raw-slot', Slot],
                            xa_air_ra_pack_spill_slots(
                                al_cdr(Ivs),
                                AllowGcP,
                                al_put(Locs, Vid, Loc_1),
                                Gbk,
                                al_cdr(A_1),
                                case (Rk =:= simd) of
                                    true -> al_put(Sizes, Slot, 16);
                                    false -> Sizes
                                end,
                                Cends,
                                case (Ck =:= nil orelse Ck =:= []) of
                                    true -> Cslots;
                                    false -> al_put(Cslots, Ck, Loc_1)
                                end,
                                HoleOk
                            )
                    end
            end
    end.

%% Build the final spill map with optional hole/partner reuse (`hole-ok = nil` on AArch64 to preserve `[A-CSP]` anchor proofs).
xa_air_ra_lx_spill_homes_opt(St, AllowGcP, HoleOk) ->
    Spills = al_at(St, 2),
    Locs = al_at(St, 0),
    case (Spills =:= nil orelse Spills =:= []) of
        true -> al_vec([Locs, 0, 0, #{}]);
        false ->
            Sorted = xa_air_ra_sort(Spills, 'iv-start'),
            Cends = xa_air_ra_spill_cc_ends(Sorted, AllowGcP, #{}),
            Ebk = al_vec([nil, nil, 0, #{}, #{}, #{}]),
            xa_air_ra_pack_spill_slots(Sorted, AllowGcP, Locs, Ebk, Ebk, #{}, Cends, #{}, HoleOk)
    end.

%% Build the final spill map with hole/partner reuse enabled (default x86-64/Wasm32 and selftests).
xa_air_ra_lx_spill_homes(St, AllowGcP) ->
    xa_air_ra_lx_spill_homes_opt(St, AllowGcP, true).

%% Unit selftest for hole-aware GC spill reuse, GC/raw isolation, copy-class hull guard, cold eviction, and bucket verifier.
xa_air_ra_spill_reuse_selftest() ->
    H0 = al_vec([
        0,
        "val",
        0,
        50,
        nil,
        nil,
        nil,
        nil,
        nil,
        nil,
        nil,
        nil,
        nil,
        nil,
        [al_cons(0, 10), al_cons(40, 50)],
        nil
    ]),
    H1 = al_vec([1, "val", 15, 30, nil, nil, nil, nil, nil, nil, nil, nil, nil, nil, [al_cons(15, 30)], nil]),
    H2 = al_vec([2, "i64", 15, 30, nil, nil, nil, nil, nil, nil, nil, nil, nil, nil, [al_cons(15, 30)], nil]),
    R1 = xa_air_ra_lx_spill_homes(al_vec([#{}, nil, [H0, H1, H2], nil, 0]), true),
    C1 = al_vec([1, "val", 20, 30, nil, nil, nil, nil, nil, nil, nil, nil, nil, nil, [al_cons(20, 30)], 0]),
    C2 = al_vec([2, "val", 15, 35, nil, nil, nil, nil, nil, nil, nil, nil, nil, nil, [al_cons(15, 35)], nil]),
    R2 = xa_air_ra_lx_spill_homes(al_vec([#{}, nil, [H0, C1, C2], nil, 0]), true),
    Wm90 = al_put(#{}, 0, 90),
    Wm100 = al_put(#{}, 0, 100),
    ESh = [29 | al_cons([al_cons(10, 29)], al_vec([0, "i64", 10, 29, nil]))],
    ELg = [209 | al_cons([al_cons(10, 209)], al_vec([0, "i64", 10, 209, nil]))],
    EPtr = [29 | al_cons([al_cons(10, 29)], al_vec([0, "ptr", 10, 29, nil]))],
    DSh = xa_air_ra_evict_one_w(ESh, 10, 500, 200, 1000, 200, Wm90),
    DLg = xa_air_ra_evict_one_w(ELg, 10, 500, 200, 1000, 200, Wm90),
    DNo = xa_air_ra_evict_one_w(ESh, 10, 500, 200, 1000, 200, Wm100),
    DPt = xa_air_ra_evict_one_w(EPtr, 10, 500, 200, 1000, 200, Wm90),
    Ov = al_vec([3, "i64", 35, 45, nil, nil, nil, nil, nil, nil, nil, nil, nil, nil, [al_cons(35, 45)], nil]),
    Tc = al_vec([4, "i64", 50, 60, nil, nil, nil, nil, nil, nil, nil, nil, nil, nil, [al_cons(50, 60)], nil]),
    [
        ((al_at(R1, 1) =:= 1) andalso
            (al_at(R1, 2) =:= 1) andalso
            (maps:get(0, al_at(R1, 0), nil) =:= ['gc-slot', 0]) andalso
            (maps:get(1, al_at(R1, 0), nil) =:= ['gc-slot', 0]) andalso
            (maps:get(2, al_at(R1, 0), nil) =:= ['raw-slot', 0])),
        ((al_at(R2, 1) =:= 2) andalso
            (al_at(R2, 2) =:= 0) andalso
            (maps:get(0, al_at(R2, 0), nil) =:= ['gc-slot', 0]) andalso
            (maps:get(1, al_at(R2, 0), nil) =:= ['gc-slot', 0]) andalso
            (maps:get(2, al_at(R2, 0), nil) =:= ['gc-slot', 1])),
        ((DLg > 0) andalso
            (DSh > DLg) andalso
            (DNo =:= -1) andalso
            (DPt =:= -1) andalso
            al_null(xa_air_ra_chk_bucket_sorted([H0, H1], nil, ['raw-slot', 0], #{}, nil, nil)) andalso
            al_pairp(xa_air_ra_chk_bucket_sorted([H0, Ov], nil, ['raw-slot', 0], #{}, nil, nil)) andalso
            al_pairp(xa_air_ra_chk_bucket_sorted([H0, Tc], nil, ['raw-slot', 0], #{}, nil, nil)) andalso
            al_null(xa_air_ra_chk_bucket_sorted(
                [H0, Tc],
                nil,
                ['raw-slot', 0],
                al_put(#{}, al_cons(4, 0), true),
                nil,
                nil
            )))
    ].

%% Adds `delta` to `vid`'s accumulated spill weight in `wm`.
xa_air_ra_w_add(Vid, Delta, Wm) ->
    Cur = maps:get(Vid, Wm, nil),
    al_put(Wm, Vid, case (Cur =:= nil orelse Cur =:= []) of
    true -> Delta;
    false -> al_wrap((Cur + Delta))
end).

%% Adds `delta` spill weight for every operand vreg in `opnds`.
xa_air_ra_w_opnds(Opnds, Delta, Wm) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> Wm;
        false -> xa_air_ra_w_opnds(al_cdr(Opnds), Delta, xa_air_ra_w_add(al_at(al_car(Opnds), 1), Delta, Wm))
    end.

%% Adds `delta` spill weight for every vreg ID in `vids`.
xa_air_ra_w_vids(Vids, Delta, Wm) ->
    case (Vids =:= nil orelse Vids =:= []) of
        true -> Wm;
        false -> xa_air_ra_w_vids(al_cdr(Vids), Delta, xa_air_ra_w_add(al_car(Vids), Delta, Wm))
    end.

%% Adds `delta` spill weight for source and destination vregs of edge-copy pairs; a self-copy (a loop-invariant value
%% passed back unchanged) emits no move and adds nothing.
xa_air_ra_w_ec_pairs(Pairs, Delta, Wm) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Wm;
        false ->
            P = al_car(Pairs),
            xa_air_ra_w_ec_pairs(
                al_cdr(Pairs),
                Delta,
                case (al_car(P) =:= al_cdr(P)) of
                    true -> Wm;
                    false -> xa_air_ra_w_add(al_car(P), Delta, xa_air_ra_w_add(al_cdr(P), Delta, Wm))
                end
            )
    end.

%% Adds `delta` spill weight across all outgoing edge copies of a block.
xa_air_ra_w_ecs(Ecs, Delta, Wm) ->
    case (Ecs =:= nil orelse Ecs =:= []) of
        true -> Wm;
        false -> xa_air_ra_w_ecs(al_cdr(Ecs), Delta, xa_air_ra_w_ec_pairs(al_nth(1, al_car(Ecs)), Delta, Wm))
    end.

%% Accumulates per-vreg spill weights across one block's MIR instructions.
xa_air_ra_w_insts(Minsts, I, N, Bw, Wm) ->
    case (I >= N) of
        true -> Wm;
        false ->
            Mi = al_at(Minsts, I),
            _Th1 = Wm,
            _Th2 = xa_air_ra_w_opnds(al_at(Mi, 1), Bw, _Th1),
            _Th3 = xa_air_ra_w_opnds(al_at(Mi, 2), Bw, _Th2),
            xa_air_ra_w_insts(Minsts, al_wrap((I + 1)), N, Bw, _Th3)
    end.

%% Spill weight of one operand of block `bid` (natural-loop depths `dv`, nil without loops): 1 in a cold block, else
%% 10^(min(d, 4) + 1) at depth d, so a reload or store inside a loop costs ten times one outside it.
xa_air_ra_w_blk_bw(Blk, Bid, Dv) ->
    case al_truthy(al_at(Blk, 2)) of
        true -> 1;
        false ->
            D = case (Dv =:= nil orelse Dv =:= []) of
                true -> 0;
                false -> al_at(Dv, Bid)
            end,
            case (D =< 0) of
                true -> 10;
                false -> case (D =:= 1) of
                    true -> 100;
                    false -> case (D =:= 2) of
                        true -> 1000;
                        false -> case (D =:= 3) of
                            true -> 10000;
                            false -> 100000
                        end
                    end
                end
            end
    end.

%% Accumulates loop-depth-weighted spill costs for all vregs across `order`: every operand, block parameter (its
%% incoming move) and edge-copy end costs its block's weight.
xa_air_ra_w_blks(Ord, Blks, Dv, Wm) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> Wm;
        false ->
            Bid = al_car(Ord),
            Blk = al_at(Blks, Bid),
            Bw = xa_air_ra_w_blk_bw(Blk, Bid, Dv),
            Minsts = al_at(Blk, 4),
            _Th1 = Wm,
            _Th2 = xa_air_ra_w_vids(
                al_at(Blk, 3),
                case (Bw >= 100) of
                    true -> al_wrap((Bw * 4));
                    false -> Bw
                end,
                _Th1
            ),
            _Th3 = xa_air_ra_w_insts(Minsts, 0, al_len(Minsts), Bw, _Th2),
            _Th4 = xa_air_ra_w_ecs(al_at(Blk, 6), Bw, _Th3),
            xa_air_ra_w_blks(al_cdr(Ord), Blks, Dv, _Th4)
    end.

%% Dense twin of xa-air-ra-w-add on a unique vid-indexed weight vector, updated in place.
% local
% !unique: Wm: !i64-vec, -> !i64-vec
% -spec xa_air_ra_wv_add(any(), any(), list(integer())) -> list(integer()).
xa_air_ra_wv_add(Vid, Delta, Wm) ->
    case (is_number(Vid) andalso (Vid >= 0) andalso (Vid < al_len(Wm))) of
        true -> i64_vec_set(Wm, Vid, al_wrap((al_at(Wm, Vid) + Delta)));
        false -> Wm
    end.

%% Dense twin of xa-air-ra-w-opnds (operand vids read in place, each added as xa-air-ra-wv-add does).
% local
% !unique: Wm: !i64-vec, -> !i64-vec
% -spec xa_air_ra_wv_opnds(any(), any(), list(integer())) -> list(integer()).
xa_air_ra_wv_opnds(Opnds, Delta, Wm) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> Wm;
        false ->
            Vid = al_at(al_car(Opnds), 1),
            xa_air_ra_wv_opnds(
                al_cdr(Opnds),
                Delta,
                case (is_number(Vid) andalso (Vid >= 0) andalso (Vid < al_len(Wm))) of
                    true -> i64_vec_set(Wm, Vid, al_wrap((al_at(Wm, Vid) + Delta)));
                    false -> Wm
                end
            )
    end.

%% Dense twin of xa-air-ra-w-vids.
% local
% !unique: Wm: !i64-vec, -> !i64-vec
% -spec xa_air_ra_wv_vids(any(), any(), list(integer())) -> list(integer()).
xa_air_ra_wv_vids(Vids, Delta, Wm) ->
    case (Vids =:= nil orelse Vids =:= []) of
        true -> Wm;
        false -> xa_air_ra_wv_vids(al_cdr(Vids), Delta, xa_air_ra_wv_add(al_car(Vids), Delta, Wm))
    end.

%% Dense twin of xa-air-ra-w-ec-pairs (self-copies add nothing).
% local
% !unique: Wm: !i64-vec, -> !i64-vec
% -spec xa_air_ra_wv_ec_pairs(any(), any(), list(integer())) -> list(integer()).
xa_air_ra_wv_ec_pairs(Pairs, Delta, Wm) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Wm;
        false ->
            P = al_car(Pairs),
            xa_air_ra_wv_ec_pairs(
                al_cdr(Pairs),
                Delta,
                case (al_car(P) =:= al_cdr(P)) of
                    true -> Wm;
                    false -> xa_air_ra_wv_add(al_car(P), Delta, xa_air_ra_wv_add(al_cdr(P), Delta, Wm))
                end
            )
    end.

%% Dense twin of xa-air-ra-w-ecs.
% local
% !unique: Wm: !i64-vec, -> !i64-vec
% -spec xa_air_ra_wv_ecs(any(), any(), list(integer())) -> list(integer()).
xa_air_ra_wv_ecs(Ecs, Delta, Wm) ->
    case (Ecs =:= nil orelse Ecs =:= []) of
        true -> Wm;
        false -> xa_air_ra_wv_ecs(al_cdr(Ecs), Delta, xa_air_ra_wv_ec_pairs(al_nth(1, al_car(Ecs)), Delta, Wm))
    end.

%% Dense twin of xa-air-ra-w-insts (uses and defs of each MIR instruction).
% local
% !unique: Wm: !i64-vec, -> !i64-vec
% -spec xa_air_ra_wv_insts(any(), any(), any(), any(), list(integer())) -> list(integer()).
xa_air_ra_wv_insts(Minsts, I, N, Bw, Wm) ->
    case (I >= N) of
        true -> Wm;
        false ->
            Mi = al_at(Minsts, I),
            xa_air_ra_wv_insts(
                Minsts,
                al_wrap((I + 1)),
                N,
                Bw,
                xa_air_ra_wv_opnds(al_at(Mi, 2), Bw, xa_air_ra_wv_opnds(al_at(Mi, 1), Bw, Wm))
            )
    end.

%% Dense twin of xa-air-ra-w-blks: the same sums (accumulation order is irrelevant) without a map update per operand.
% !unique: Wm: !i64-vec, -> !i64-vec
% -spec xa_air_ra_wv_blks(any(), any(), any(), list(integer())) -> list(integer()).
xa_air_ra_wv_blks(Ord, Blks, Dv, Wm) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> Wm;
        false ->
            Bid = al_car(Ord),
            Blk = al_at(Blks, Bid),
            Bw = xa_air_ra_w_blk_bw(Blk, Bid, Dv),
            Minsts = al_at(Blk, 4),
            xa_air_ra_wv_blks(
                al_cdr(Ord),
                Blks,
                Dv,
                xa_air_ra_wv_ecs(
                    al_at(Blk, 6),
                    Bw,
                    xa_air_ra_wv_insts(
                        Minsts,
                        0,
                        al_len(Minsts),
                        Bw,
                        xa_air_ra_wv_vids(
                            al_at(Blk, 3),
                            case (Bw >= 100) of
                                true -> al_wrap((Bw * 4));
                                false -> Bw
                            end,
                            Wm
                        )
                    )
                )
            )
    end.

%% Dense weight-vector length (one past the largest vreg id), or -1 when an id is not a non-negative fixnum or the ids
%% are too sparse to index densely (the map-based weights then apply).
xa_air_ra_w_dense_len(Vregs, I, N, Hi) ->
    case (I >= N) of
        true ->
            case (Hi > al_wrap((al_wrap((4 * N)) + 1024))) of
                true -> -1;
                false -> Hi
            end;
        false ->
            Vid = al_at(al_at(Vregs, I), 0),
            case (is_number(Vid) andalso (Vid >= 0)) of
                true ->
                    xa_air_ra_w_dense_len(
                        Vregs,
                        al_wrap((I + 1)),
                        N,
                        case (Vid >= Hi) of
                            true -> al_wrap((Vid + 1));
                            false -> Hi
                        end
                    );
                false -> -1
            end
    end.

%% Computes per-vreg loop-depth-weighted spill costs (dense vector when vid range allows, else map).
xa_air_ra_compute_weights(Order, Blks, Vregs) ->
    xa_air_ra_compute_weights_impl(Order, Blks, Vregs, nil).

%% Target-aware spill weights (adds x86-64 cheap pure-immediate `l.add` constant decay on x86-64).
xa_air_ra_compute_weights_tgt(Order, Blks, Vregs, Target) ->
    xa_air_ra_compute_weights_impl(Order, Blks, Vregs, Target).

%% Downweight 1-bit `pwf_` writability flags (`bw/8`, min 1) so cold-guard flags spill before hot arithmetic / LUTs.
% !unique: Wm: !i64-vec, -> !i64-vec
% -spec xa_air_ra_wv_depri_pwf(any(), integer(), integer(), list(integer())) -> list(integer()).
xa_air_ra_wv_depri_pwf(Vregs, I, N, Wm) ->
    case (I >= N) of
        true -> Wm;
        false ->
            Vr = al_at(Vregs, I),
            Vid = al_at(Vr, 0),
            Nm = al_at(Vr, 1),
            xa_air_ra_wv_depri_pwf(
                Vregs,
                al_wrap((I + 1)),
                N,
                case (is_list(Nm) andalso
                    (al_len(Nm) >= 4) andalso
                    al_truthy(string_eq_at(Nm, 0, "pwf_")) andalso
                    is_number(Vid) andalso
                    (Vid >= 0) andalso
                    (Vid < al_len(Wm))) of
                    true ->
                        Cur = al_at(Wm, Vid),
                        i64_vec_set(
                            Wm,
                            Vid,
                            case (Cur > 8) of
                                true -> (Cur bsr 3);
                                false -> case (Cur > 0) of
                                    true -> 1;
                                    false -> 0
                                end
                            end
                        );
                    false -> Wm
                end
            )
    end.

%% Reads the accumulated spill weight for `vid` from a dense weight vector or map, defaulting to 0 when no weight
%% table is active.
xa_air_ra_iv_weight(Vid, WeightM) ->
    case (WeightM =:= nil orelse WeightM =:= []) of
        true -> 0;
        false -> case (is_tuple(WeightM) andalso element(1, WeightM) =:= al_vec) of
            true -> case (is_number(Vid) andalso (Vid >= 0) andalso (Vid < al_len(WeightM))) of
                true -> al_at(WeightM, Vid);
                false -> 0
            end;
            false -> W = maps:get(Vid, WeightM, nil),
            case (W =:= nil orelse W =:= []) of
                true -> 0;
                false -> W
            end
        end
    end.

%% Latest end below `s` among the occupants of `occ` (the ones xa-air-ra-occ-live drops), at least `m`.
xa_air_ra_occ_dropped_max(Occ, S, M) ->
    case (Occ =:= nil orelse Occ =:= []) of
        true -> M;
        false -> case (al_car(al_car(Occ)) < S) of
            true -> xa_air_ra_occ_dropped_max(al_cdr(Occ), S, xa_air_ra_max2(M, al_car(al_car(Occ))));
            false -> xa_air_ra_occ_dropped_max(al_cdr(Occ), S, M)
        end
    end.

%% True when no occupant left in `occ` (expired ones included) has live ranges meeting `rs`.
xa_air_ra_lx_fits_all_p(Occ, Rs) ->
    case (Occ =:= nil orelse Occ =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_ra_ranges_meet_p(al_car(al_cdr(al_car(Occ))), Rs)) of
            true -> nil;
            false -> xa_air_ra_lx_fits_all_p(al_cdr(Occ), Rs)
        end
    end.

%% First register of index list `cands` other than `q` that occupant `v` (ranges `vrs`, clobber mask `vcm`) fits for its
%% whole life, restricted to the registers set in `used` when `used-only` (taking no new callee-saved register); -1 if
%% none.
xa_air_ra_lx_reloc_pick(Cands, Q, V, Vrs, Vcm, Active, Pm, Used, UsedOnly) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> -1;
        false ->
            R = al_car(Cands),
            case ((not (R =:= Q)) andalso
                ((Vcm band al_wrap((1 bsl (R band 63)))) =:= 0) andalso
                ((not al_truthy(UsedOnly)) orelse (not ((Used band al_wrap((1 bsl (R band 63)))) =:= 0))) andalso
                (al_at(Pm, R) < al_at(V, 2)) andalso
                al_truthy(xa_air_ra_lx_fits_all_p(al_at(Active, R), Vrs))) of
                true -> R;
                false -> xa_air_ra_lx_reloc_pick(al_cdr(Cands), Q, V, Vrs, Vcm, Active, Pm, Used, UsedOnly)
            end
    end.

%% Read-only relocation target search taking `active` and `pm` directly.
% local
% -spec xa_air_ra_lx_reloc_target_u(any(), any(), any(), any(), any(), integer()) -> integer().
xa_air_ra_lx_reloc_target_u(Ent, Q, Cx, Active, Pm, Used) ->
    V = al_cdr(al_cdr(Ent)),
    Code = xa_air_ra_lx_cand_code(V, al_at(Cx, 3)),
    case ((Code =:= nil orelse Code =:= []) orelse (al_at(V, 2) < 0)) of
        true -> -1;
        false ->
            Vc = al_at(al_at(Cx, 6), Code),
            Vrs = al_car(al_cdr(Ent)),
            Vcm = case ((Code =:= 1) andalso maps:is_key(xa_air_ra_iv_class(V), al_at(Cx, 13))) of
                true -> (xa_air_ra_lx_clob_mask(V, Cx) bor al_at(al_at(Cx, 7), 0));
                false -> xa_air_ra_lx_clob_mask(V, Cx)
            end,
            R = xa_air_ra_lx_reloc_pick(Vc, Q, V, Vrs, Vcm, Active, Pm, Used, true),
            case (R >= 0) of
                true -> R;
                false -> xa_air_ra_lx_reloc_pick(Vc, Q, V, Vrs, Vcm, Active, Pm, Used, nil)
            end
    end.

%% Read-only relocation search returning `(list q ent r)` or nil (no mutation of `active` or `loc-map`).
% local
% -spec xa_air_ra_lx_reloc_find(any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_ra_lx_reloc_find(Iv, Rs, S, Cm, Cands, Cx, Active, Pm, Used) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> nil;
        false ->
            Q = al_car(Cands),
            Ent = case ((Cm band al_wrap((1 bsl (Q band 63)))) =:= 0) of
                true -> xa_air_ra_lx_conflict(al_at(Active, Q), Rs, S, nil);
                false -> nil
            end,
            R = case (is_list(Ent) andalso Ent =/= []) of
                true -> xa_air_ra_lx_reloc_target_u(Ent, Q, Cx, Active, Pm, Used);
                false -> -1
            end,
            case (R >= 0) of
                true -> [Q, Ent, R];
                false -> xa_air_ra_lx_reloc_find(Iv, Rs, S, Cm, al_cdr(Cands), Cx, Active, Pm, Used)
            end
    end.

%% Spill-density eviction heuristic: among unclobbered candidate registers whose conflicting occupants are worth
%% evicting, picks the lowest occupant density (farthest end on ties), or -1 when none qualifies. Uses a zero-alloc
%% fast path for lone conflicts (xa-air-ra-evict-one-w) and falls back to multi-occupant eviction (xa-air-ra-evict-many)
%% when lifetime holes stack multiple cheap occupants in one register.
xa_air_ra_lx_find_evict(Cands, Active, Rs, S, Cm, HotEnd, IvLen, IvD, IvW, WeightM, Best, BestW, BestEnd) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> Best;
        false ->
            I = al_car(Cands),
            Ent = case ((Cm band al_wrap((1 bsl (I band 63)))) =:= 0) of
                true -> xa_air_ra_lx_conflict(al_at(Active, I), Rs, S, nil);
                false -> nil
            end,
            Ow = case (is_list(Ent) andalso Ent =/= []) of
                true -> xa_air_ra_evict_one_w(Ent, S, HotEnd, IvLen, IvD, IvW, WeightM);
                false -> -1
            end,
            case ((Ow >= 0) andalso
                ((Best < 0) orelse (Ow < BestW) orelse ((Ow =:= BestW) andalso (al_car(Ent) > BestEnd)))) of
                true ->
                    xa_air_ra_lx_find_evict(
                        al_cdr(Cands),
                        Active,
                        Rs,
                        S,
                        Cm,
                        HotEnd,
                        IvLen,
                        IvD,
                        IvW,
                        WeightM,
                        I,
                        Ow,
                        al_car(Ent)
                    );
                false ->
                    xa_air_ra_lx_find_evict_rest(
                        Ent,
                        I,
                        Cands,
                        Active,
                        Rs,
                        S,
                        Cm,
                        HotEnd,
                        IvLen,
                        IvD,
                        IvW,
                        WeightM,
                        Best,
                        BestW,
                        BestEnd
                    )
            end
    end.

%% Representation of vreg vid (vregs are indexed by their dense IDs), or nil when the vector disagrees.
xa_air_ra_vid_rep(Vregs, Vid) ->
    case (is_number(Vid) andalso (Vid >= 0) andalso (Vid < al_len(Vregs))) of
        true ->
            Vr = al_at(Vregs, Vid),
            case (al_at(Vr, 0) =:= Vid) of
                true -> al_at(Vr, 2);
                false -> nil
            end;
        false -> nil
    end.

%% Maps entry-block parameter vregs to their incoming registers: GPR-class params take the target's integer
%% argument registers in order, FP/SIMD params the FP registers the function's layout `lay` assigns (the backends'
%% entry ABI split). A parameter whose representation is unknown stops the mapping (no guesses past it).
xa_air_ra_param_prefs(Params, Vregs, Target, Lay, Gidx, Fidx, M) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> M;
        false ->
            Vid = al_car(Params),
            Rep = xa_air_ra_vid_rep(Vregs, Vid),
            case (Rep =:= nil orelse Rep =:= []) of
                true -> M;
                false ->
                    Rk = xa_air_ra_rep_kind(Rep),
                    FpP = ((Rk =:= fp) orelse (Rk =:= simd)),
                    Args = xa_air_ra_tgt_args(Target),
                    Reg = case al_truthy(FpP) of
                        true -> case al_truthy(xa_air_int_fp_arg_reg_p(Lay, Fidx)) of
                            true -> al_nth(Fidx, xa_air_ra_tgt_fp(Target));
                            false -> nil
                        end;
                        false -> case (Gidx < xa_list_len(Args)) of
                            true -> al_nth(Gidx, Args);
                            false -> nil
                        end
                    end,
                    xa_air_ra_param_prefs(
                        al_cdr(Params),
                        Vregs,
                        Target,
                        Lay,
                        case al_truthy(FpP) of
                            true -> Gidx;
                            false -> al_wrap((Gidx + 1))
                        end,
                        case al_truthy(FpP) of
                            true -> al_wrap((Fidx + 1));
                            false -> Fidx
                        end,
                        case (Reg =:= nil orelse Reg =:= []) of
                            true -> M;
                            false -> al_put(M, Vid, Reg)
                        end
                    )
            end
    end.

%% Stores a soft register preference in slot 10 of the intervals in pref-m, copying only the list prefix
%% up to the last annotated interval (left counts the preferences still to place).
xa_air_ra_add_prefs(Ivs, PrefM, Left, Acc) ->
    case ((Ivs =:= nil orelse Ivs =:= []) orelse (Left =< 0)) of
        true -> xa_rev_prepend(Acc, Ivs);
        false ->
            Iv = al_car(Ivs),
            P = maps:get(al_at(Iv, 0), PrefM, nil),
            case (P =:= nil orelse P =:= []) of
                true -> xa_air_ra_add_prefs(al_cdr(Ivs), PrefM, Left, al_cons(Iv, Acc));
                false -> xa_air_ra_add_prefs(al_cdr(Ivs), PrefM, al_wrap((Left - 1)), al_cons(al_put(Iv, 10, P), Acc))
            end
    end.

%% Attaches entry-parameter preferences so parameters stay in their incoming registers when those are free.
xa_air_ra_prefer_entry_params(Ivs, Mfn, Target) ->
    Blks = al_at(Mfn, 3),
    Params = case (al_len(Blks) > 0) of
        true -> al_at(al_at(Blks, 0), 3);
        false -> nil
    end,
    PrefM = case (Params =:= nil orelse Params =:= []) of
        true -> nil;
        false -> xa_air_ra_param_prefs(Params, al_at(Mfn, 2), Target, xa_air_int_fn_layout(Mfn, Target), 0, 0, #{})
    end,
    case ((PrefM =:= nil orelse PrefM =:= []) orelse (al_len(PrefM) =:= 0)) of
        true -> Ivs;
        false -> xa_air_ra_add_prefs(Ivs, PrefM, al_len(PrefM), nil)
    end.

%% Linear-scan context `(vec target clob-map allow-gc-p allow-raw-root-p names idx-map pools pool-masks csp-v pos-mask
%% caller-mask softv rp raw-copied)`: the register numbering of `target`, the clobber structure's call/default-safepoint
%% vector, its explicit clobbers as position -> register mask (nil when none, or when `masks-p`: every record carries its
%% clobber mask), its soft fixed-operand uses by register index (nil when none), the scratch-pressure prefix counts
%% `rp` (xa-air-ra-raw-pressure, nil when the scratch registers never run short inside a loop) and the copy classes of
%% `ivs` with a raw member (xa-air-ra-lx-raw-copied).
xa_air_ra_lx_context(Target, ClobMap, AllowGcP, AllowRawRootP, MasksP, Rp, Ivs) ->
    Names = xa_air_ra_tgt_reg_names(Target),
    IdxM = xa_air_ra_tgt_reg_idx_map(Target),
    ExpM = al_at(ClobMap, 2),
    SoftM = case (al_len(ClobMap) > 3) of
        true -> al_at(ClobMap, 3);
        false -> nil
    end,
    al_vec([
        Target,
        ClobMap,
        AllowGcP,
        AllowRawRootP,
        Names,
        IdxM,
        xa_air_ra_tgt_idx_pools_vec(Target),
        xa_air_ra_tgt_pool_mask_vec(Target),
        al_at(ClobMap, 1),
        case (al_truthy(MasksP) orelse (al_len(ExpM) =:= 0)) of
            true -> nil;
            false -> xa_air_ra_lx_pos_masks(maps:keys(ExpM), ExpM, IdxM, #{})
        end,
        xa_air_ra_tgt_caller_mask(Target),
        case ((SoftM =:= nil orelse SoftM =:= []) orelse (al_len(SoftM) =:= 0)) of
            true -> nil;
            false -> xa_air_ra_lx_soft_vec(0, al_len(Names), Names, SoftM, nil)
        end,
        Rp,
        case al_truthy(AllowRawRootP) of
            true -> #{};
            false -> xa_air_ra_lx_raw_copied(Ivs, #{})
        end
    ]).

%% Copy classes of the intervals `ivs` with a raw-integer member (`l.val.bits` of a `val`), as a set of class roots: such
%% a member shares its class's register only while the class stays out of the root registers, which raws never use.
xa_air_ra_lx_raw_copied(Ivs, M) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> M;
        false ->
            Iv = al_car(Ivs),
            R = xa_air_ra_iv_croot(Iv),
            xa_air_ra_lx_raw_copied(
                al_cdr(Ivs),
                case ((not (R =:= nil orelse R =:= [])) andalso (xa_air_ra_rep_kind(al_at(Iv, 1)) =:= 'raw-int')) of
                    true -> al_put(M, R, true);
                    false -> M
                end
            )
    end.

%% Adds the register bit of every numbered register in `regs` at each of its explicit clobber positions (`exp-m`:
%% register -> ascending position vector) to the position -> register mask map `m`.
xa_air_ra_lx_pos_masks(Regs, ExpM, IdxM, M) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> M;
        false ->
            I = maps:get(al_car(Regs), IdxM, nil),
            xa_air_ra_lx_pos_masks(
                al_cdr(Regs),
                ExpM,
                IdxM,
                case (I =:= nil orelse I =:= []) of
                    true -> M;
                    false -> xa_air_ra_lx_pos_masks_v(maps:get(al_car(Regs), ExpM, nil), 0, al_wrap((1 bsl (I band 63))), M)
                end
            )
    end.

%% Adds register bit `bit` at every position of vector `v` from index `k`.
xa_air_ra_lx_pos_masks_v(V, K, Bit, M) ->
    case (K >= al_len(V)) of
        true -> M;
        false ->
            P = al_at(V, K),
            C = maps:get(P, M, nil),
            xa_air_ra_lx_pos_masks_v(
                V,
                al_wrap((K + 1)),
                Bit,
                al_put(M, P, case (C =:= nil orelse C =:= []) of
                    true -> Bit;
                    false -> (C bor Bit)
                end)
            )
    end.

%% Vector of the soft fixed-operand `(pos . vid)` lists by register index (registers `names[i..n)`).
xa_air_ra_lx_soft_vec(I, N, Names, SoftM, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_air_ra_lx_soft_vec(
                al_wrap((I + 1)),
                N,
                Names,
                SoftM,
                al_cons(maps:get(al_at(Names, I), SoftM, nil), Acc)
            )
    end.

%% Fixnum mask of the registers clobbered where `iv` is live across an instruction: its hole-aware crossed positions
%% against the calls and default safepoints (every caller-saved register) and the explicit per-position clobbers; a
%% span-only record (xp = `span`) falls back to the per-register span test.
xa_air_ra_lx_clob_mask(Iv, Cx) ->
    Xp = xa_air_ra_iv_xp(Iv),
    case (al_len(Iv) > 16) of
        true -> al_at(Iv, 16);
        false -> case (Xp =:= nil orelse Xp =:= []) of
            true -> 0;
            false -> case (Xp =:= span) of
                true -> xa_air_ra_lx_span_mask(Iv, al_at(Cx, 1), al_at(Cx, 4), 0, 0);
                false -> xa_air_ra_lx_xp_mask(Xp, al_at(Cx, 8), al_at(Cx, 9), al_at(Cx, 10), 0)
            end
        end
    end.

%% Clobber mask over ascending crossed positions `xp` (`csp-v`: call/default-safepoint positions clobbering the caller
%% mask `caller`; `pos-mask`: explicit clobbers by position, or nil).
xa_air_ra_lx_xp_mask(Xp, CspV, PosMask, Caller, Acc) ->
    case (Xp =:= nil orelse Xp =:= []) of
        true -> Acc;
        false ->
            P = al_car(Xp),
            A1 = case al_truthy(xa_air_ra_vec_has_p(CspV, P)) of
                true -> (Acc bor Caller);
                false -> Acc
            end,
            Pm = case (PosMask =:= nil orelse PosMask =:= []) of
                true -> nil;
                false -> maps:get(P, PosMask, nil)
            end,
            xa_air_ra_lx_xp_mask(
                al_cdr(Xp),
                CspV,
                PosMask,
                Caller,
                case (Pm =:= nil orelse Pm =:= []) of
                    true -> A1;
                    false -> (A1 bor Pm)
                end
            )
    end.

%% Span-only clobber mask: bit i is set when xa-air-ra-reg-clobbered-p holds for register `names[i]` over the span.
xa_air_ra_lx_span_mask(Iv, ClobMap, Names, I, Acc) ->
    case (I >= al_len(Names)) of
        true -> Acc;
        false ->
            xa_air_ra_lx_span_mask(
                Iv,
                ClobMap,
                Names,
                al_wrap((I + 1)),
                case al_truthy(xa_air_ra_reg_clobbered_p(al_at(Names, I), al_at(Iv, 2), al_at(Iv, 3), ClobMap)) of
                    true -> (Acc bor al_wrap((1 bsl (I band 63))));
                    false -> Acc
                end
            )
    end.

%% Candidate pool number of an interval (nil: spill), indexing the target's pool vectors: 0 val crossing, 1 val, 2/3
%% raw crossing (without/with the root registers), 4/5 raw (without/with the root registers), 6 fp crossing, 7 fp,
%% 8 simd (pool 9, pool 1 with the root registers first, serves a `val` under scratch pressure, xa-air-ra-ls-step);
%% must-spill intervals and SIMD values crossing a call or safepoint get none. Raw values crossing a call or
%% safepoint never use scratch or fp; `allow-raw-root-p` (no safepoints, no staging) unlocks the root registers.
xa_air_ra_lx_cand_code(Iv, AllowRawRootP) ->
    case al_truthy(al_at(Iv, 9)) of
        true -> nil;
        false ->
            Rk = xa_air_ra_rep_kind(al_at(Iv, 1)),
            ProtectedP = case al_at(Iv, 4) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    al_at(Iv, 5)
            end,
            case (Rk =:= val) of
                true -> case al_truthy(ProtectedP) of
                    true -> 0;
                    false -> 1
                end;
                false -> case (Rk =:= 'raw-int') of
                    true -> case al_truthy(ProtectedP) of
                        true -> case al_truthy(AllowRawRootP) of
                            true -> 3;
                            false -> 2
                        end;
                        false -> case al_truthy(AllowRawRootP) of
                            true -> 5;
                            false -> 4
                        end
                    end;
                    false -> case (Rk =:= fp) of
                        true -> case al_truthy(ProtectedP) of
                            true -> 6;
                            false -> 7
                        end;
                        false -> case (Rk =:= simd) of
                            true -> case al_truthy(ProtectedP) of
                                true -> nil;
                                false -> 8
                            end;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Register index of name `r` when it is a candidate (mask `cmask`), else -1.
xa_air_ra_lx_cand_idx(R, IdxM, Cmask) ->
    case (R =:= nil orelse R =:= []) of
        true -> -1;
        false ->
            I = maps:get(R, IdxM, nil),
            case ((not (I =:= nil orelse I =:= [])) andalso
                (not ((Cmask band al_wrap((1 bsl (I band 63)))) =:= 0))) of
                true -> I;
                false -> -1
            end
    end.

%% Linear-scan allocation step honoring must-spill, fixed hints, tied coalescing, edge-copy partners, entry-parameter
%% preferences, free registers and density eviction, in that order. A `val` live where the integer values outnumber the
%% registers raws may use inside a loop (xa-air-ra-raw-hot-p) takes pool 9 (root registers first) and accepts only root
%% registers from its hints, leaving the caller-saved registers to the raws; any other `val` of a raw-copied class
%% (xa-air-ra-lx-raw-copied) accepts only caller-saved hints, so a root register never spreads to it along an edge copy.
%% Copies `src[i..n)` into `!vec` `dst`.
% local
% !unique: Dst: !vec, -> !vec
% -spec xa_air_ra_copy_uvec(any(), integer(), integer(), list()) -> list().
xa_air_ra_copy_uvec(Src, I, N, Dst) ->
    case (I >= N) of
        true -> Dst;
        false -> xa_air_ra_copy_uvec(Src, al_wrap((I + 1)), N, vec_set(Dst, I, al_at(Src, I)))
    end.

%% Copies `src[i..n)` (`i64-vec` or `vec`) into `!i64-vec` `dst`.
% local
% !unique: Dst: !i64-vec, -> !i64-vec
% -spec xa_air_ra_copy_ui64v(any(), integer(), integer(), list(integer())) -> list(integer()).
xa_air_ra_copy_ui64v(Src, I, N, Dst) ->
    case (I >= N) of
        true -> Dst;
        false ->
            xa_air_ra_copy_ui64v(
                Src,
                al_wrap((I + 1)),
                N,
                i64_vec_set(
                    Dst,
                    I,
                    case (is_tuple(Src) andalso element(1, Src) =:= al_vec) of
                        true -> al_at(Src, I);
                        false -> al_at(Src, I)
                    end
                )
            )
    end.

xa_air_ra_ls_step(Iv, Cx, St) ->
    P0 = al_at(St, 5),
    Pn = case (is_tuple(P0) andalso element(1, P0) =:= al_vec) of
        true -> al_len(P0);
        false -> al_len(P0)
    end,
    xa_air_ra_ls_loop_u(
        [Iv],
        Cx,
        al_at(St, 0),
        al_at(St, 1),
        al_at(St, 2),
        al_at(St, 3),
        al_at(St, 4),
        case (is_tuple(P0) andalso element(1, P0) =:= al_vec) of
            true -> P0;
            false -> xa_air_ra_copy_ui64v(P0, 0, Pn, al_vec(lists:duplicate(Pn, -1)))
        end
    ).

%% Adds 1 at the start and -1 past the end of each range of `rs` to the difference vector `dv` (ends past it dropped).
% local
% !unique: Dv: !i64-vec, -> !i64-vec
% -spec xa_air_ra_rp_diff_rs(any(), list(integer())) -> list(integer()).
xa_air_ra_rp_diff_rs(Rs, Dv) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Dv;
        false ->
            Lo = al_car(al_car(Rs)),
            Hi1 = al_wrap((al_cdr(al_car(Rs)) + 1)),
            N = al_len(Dv),
            D1 = case ((Lo >= 0) andalso (Lo < N)) of
                true -> i64_vec_set(Dv, Lo, al_wrap((al_at(Dv, Lo) + 1)));
                false -> Dv
            end,
            xa_air_ra_rp_diff_rs(
                al_cdr(Rs),
                case ((Hi1 >= 0) andalso (Hi1 < N)) of
                    true -> i64_vec_set(D1, Hi1, al_wrap((al_at(D1, Hi1) - 1)));
                    false -> D1
                end
            )
    end.

%% True when interval `iv` competes for the scratch and rawsave registers: referenced, not must-spill, not a pure copy
%% (it shares its class root's register, xa-air-ra-lx-copy-fits-p), and a raw integer or a `val` live across no call or
%% safepoint.
xa_air_ra_rp_scratch_iv_p(Iv) ->
    case (al_at(Iv, 2) >= 0) of
        true ->
            case al_null(al_at(Iv, 9)) of
                true ->
                    case al_null(xa_air_ra_iv_croot(Iv)) of
                        true ->
                            begin
                                Rk = xa_air_ra_rep_kind(al_at(Iv, 1)),
                                ((Rk =:= 'raw-int') orelse
                                    ((Rk =:= val) andalso al_null(al_at(Iv, 4)) andalso al_null(al_at(Iv, 5))))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Difference vector of the live ranges of the intervals of `ivs` competing for the scratch registers.
% local
% !unique: Dv: !i64-vec, -> !i64-vec
% -spec xa_air_ra_rp_diff(any(), list(integer())) -> list(integer()).
xa_air_ra_rp_diff(Ivs, Dv) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> Dv;
        false ->
            Iv = al_car(Ivs),
            xa_air_ra_rp_diff(
                al_cdr(Ivs),
                case al_truthy(xa_air_ra_rp_scratch_iv_p(Iv)) of
                    true -> xa_air_ra_rp_diff_rs(xa_air_ra_iv_ranges(Iv), Dv);
                    false -> Dv
                end
            )
    end.

%% Adds 1 at `lo` and -1 at `hi` of the difference vector `lm` (positions past it dropped).
% local
% !unique: Lm: !i64-vec, -> !i64-vec
% -spec xa_air_ra_rp_mark(integer(), integer(), list(integer())) -> list(integer()).
xa_air_ra_rp_mark(Lo, Hi, Lm) ->
    N = al_len(Lm),
    L1 = case ((Lo >= 0) andalso (Lo < N)) of
        true -> i64_vec_set(Lm, Lo, al_wrap((al_at(Lm, Lo) + 1)));
        false -> Lm
    end,
    case ((Hi >= 0) andalso (Hi < N)) of
        true -> i64_vec_set(L1, Hi, al_wrap((al_at(L1, Hi) - 1)));
        false -> L1
    end.

%% Difference vector of the positions of the blocks of `ord` (spans `spans`) that lie inside a loop (depths `dv`).
% local
% !unique: Lm: !i64-vec, -> !i64-vec
% -spec xa_air_ra_rp_loop_marks(any(), any(), any(), list(integer())) -> list(integer()).
xa_air_ra_rp_loop_marks(Ord, Dv, Spans, Lm) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> Lm;
        false ->
            B = al_car(Ord),
            Sp = maps:get(B, Spans, nil),
            xa_air_ra_rp_loop_marks(
                al_cdr(Ord),
                Dv,
                Spans,
                case ((Sp =:= nil orelse Sp =:= []) orelse (al_at(Dv, B) < 1)) of
                    true -> Lm;
                    false -> xa_air_ra_rp_mark(al_car(Sp), al_cdr(Sp), Lm)
                end
            )
    end.

%% Replaces the difference vector `dv` in place by the prefix counts of the positions inside a loop (difference vector
%% `lm`) where at least `thr` competing intervals are live.
% local
% !unique: Dv: !i64-vec, -> !i64-vec
% -spec xa_air_ra_rp_prefix(list(integer()), any(), integer(), integer(), integer(), integer(), integer(), integer()) -> list(integer()).
xa_air_ra_rp_prefix(Dv, Lm, P, N, Cur, Lc, Acc, Thr) ->
    case (P >= N) of
        true -> Dv;
        false ->
            C = al_wrap((Cur + al_at(Dv, P))),
            L = al_wrap((Lc + al_at(Lm, P))),
            A = case ((C >= Thr) andalso (L > 0)) of
                true -> al_wrap((Acc + 1));
                false -> Acc
            end,
            xa_air_ra_rp_prefix(i64_vec_set(Dv, P, A), Lm, al_wrap((P + 1)), N, C, L, A, Thr)
    end.

%% Largest interval end of `ivs` (at least `m`).
xa_air_ra_rp_max_end(Ivs, M) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> M;
        false -> xa_air_ra_rp_max_end(al_cdr(Ivs), xa_air_ra_max2(M, al_at(al_car(Ivs), 3)))
    end.

%% Scratch-pressure prefix counts of the intervals `ivs` (`pre[p]`: the positions up to p, inside a loop of the blocks
%% `ord` with depths `dv` and spans `spans`, where the competing intervals fill the `thr` registers raws may use), or nil
%% when no position does, `thr` is not positive or the function is empty.
xa_air_ra_raw_pressure(Ivs, Thr, Ord, Dv, Spans) ->
    Maxp = xa_air_ra_rp_max_end(Ivs, -1),
    case ((Thr =< 0) orelse (Maxp < 0)) of
        true -> nil;
        false ->
            N = al_wrap((Maxp + 1)),
            Lm = xa_air_ra_rp_loop_marks(Ord, Dv, Spans, al_vec(lists:duplicate(N, 0))),
            Pre = xa_air_ra_rp_prefix(xa_air_ra_rp_diff(Ivs, al_vec(lists:duplicate(N, 0))), Lm, 0, N, 0, 0, 0, Thr),
            case (al_at(Pre, Maxp) =:= 0) of
                true -> nil;
                false -> Pre
            end
    end.

%% True when one of the ascending ranges `rs` holds a scratch-pressure position of the prefix counts `pre`.
xa_air_ra_raw_hot_p(Pre, Rs) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            N = al_len(Pre),
            Lo = al_car(al_car(Rs)),
            Hi = xa_air_ra_min2(al_cdr(al_car(Rs)), al_wrap((N - 1))),
            ((Lo >= 0) andalso
                (Lo =< Hi) andalso
                (al_wrap((al_at(Pre, Hi) - case (Lo > 0) of
                    true -> al_at(Pre, al_wrap((Lo - 1)));
                    false -> 0
                end)) > 0))
        end) of
            true -> true;
            false -> xa_air_ra_raw_hot_p(Pre, al_cdr(Rs))
        end
    end.

%% Scratch-pressure prefix counts for the linear scan of `ivs` on `target` (blocks `blks` laid out in `order` with spans
%% `spans`): only where raws may not use the root registers (`allow-raw-root-p` nil), with the threshold the size of the
%% raw candidate pool (scratch and rawsave), and only inside loops: outside one, a root register's save and restore
%% cost more than the spill it avoids, and occupant relocation still finds a root register where one pays off.
xa_air_ra_lx_raw_pressure(Ivs, Target, AllowRawRootP, Order, Blks, Spans) ->
    case (al_truthy(AllowRawRootP) orelse (Spans =:= nil orelse Spans =:= [])) of
        true -> nil;
        false ->
            Dv = xa_air_ra_loop_depths(Order, Blks),
            case (Dv =:= nil orelse Dv =:= []) of
                true -> nil;
                false ->
                    xa_air_ra_raw_pressure(
                        Ivs,
                        xa_list_len(al_at(xa_air_ra_tgt_idx_pools_vec(Target), 4)),
                        Order,
                        Dv,
                        Spans
                    )
            end
    end.

%% Binds `iv` to register index `i` (name `nm`) in `loc-map` and updates `active` and `pm`, then resumes `ls-loop-u`.
% local
% -spec xa_air_ra_lx_assign_u(any(), any(), integer(), any(), any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_ra_lx_assign_u(Iv, Rs, I, Nm, RestIvs, Cx, LocMap, Active, Spills, Wst, Used, Pm) ->
    S = al_at(Iv, 2),
    Occ = al_at(Active, I),
    Dm = case (S < 0) of
        true -> -1;
        false -> xa_air_ra_occ_dropped_max(Occ, S, -1)
    end,
    xa_air_ra_ls_loop_u(
        RestIvs,
        Cx,
        al_put(LocMap, al_at(Iv, 0), Nm),
        case (S < 0) of
            true -> Active;
            false -> vec_set(Active, I, al_cons([al_at(Iv, 3) | al_cons(Rs, Iv)], xa_air_ra_occ_live(Occ, S, nil)))
        end,
        Spills,
        Wst,
        (Used bor al_wrap((1 bsl (I band 63)))),
        case (Dm > al_at(Pm, I)) of
            true -> i64_vec_set(Pm, I, Dm);
            false -> Pm
        end
    ).

%% Relocates occupant `ent` from `q` to `r`, then assigns `iv` to `q` and resumes `ls-loop-u`.
% local
% -spec xa_air_ra_lx_move_u(any(), any(), integer(), any(), integer(), any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_ra_lx_move_u(Iv, Rs, Q, Ent, R, RestIvs, Cx, LocMap, Active, Spills, Wst, Used, Pm) ->
    V = al_cdr(al_cdr(Ent)),
    Names = al_at(Cx, 4),
    A1 = vec_set(Active, Q, xa_air_ra_occ_drop(al_at(Active, Q), Ent, nil)),
    A2 = vec_set(A1, R, al_cons(Ent, al_at(A1, R))),
    xa_air_ra_lx_assign_u(
        Iv,
        Rs,
        Q,
        al_at(Names, Q),
        RestIvs,
        Cx,
        al_put(LocMap, al_at(V, 0), al_at(Names, R)),
        A2,
        Spills,
        Wst,
        (Used bor al_wrap((1 bsl (R band 63)))),
        Pm
    ).

%% Evicts all conflicting occupants of `ev` (or spills `iv`), then resumes `ls-loop-u`.
% local
% -spec xa_air_ra_lx_evict_u(any(), any(), integer(), any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_ra_lx_evict_u(Iv, Rs, Ev, RestIvs, Cx, LocMap, Active, Spills, Wst, Used, Pm) ->
    case (Ev < 0) of
        true -> xa_air_ra_ls_loop_u(RestIvs, Cx, LocMap, Active, al_cons(Iv, Spills), Wst, Used, Pm);
        false ->
            S = al_at(Iv, 2),
            Occ = al_at(Active, Ev),
            Confs = xa_air_ra_lx_conflicts(Occ, Rs, S, nil),
            Nm = al_at(al_at(Cx, 4), Ev),
            case (Confs =:= nil orelse Confs =:= []) of
                true -> xa_air_ra_lx_assign_u(Iv, Rs, Ev, Nm, RestIvs, Cx, LocMap, Active, Spills, Wst, Used, Pm);
                false ->
                    Dr = xa_air_ra_lx_evict_drop(Confs, LocMap, Occ, Spills),
                    xa_air_ra_lx_assign_u(
                        Iv,
                        Rs,
                        Ev,
                        Nm,
                        RestIvs,
                        Cx,
                        al_at(Dr, 0),
                        vec_set(Active, Ev, al_at(Dr, 1)),
                        al_at(Dr, 2),
                        Wst,
                        Used,
                        Pm
                    )
            end
    end.

%% Unboxed linear-scan step: honors fixed hints (with zero-save relocation), ties, edge-copy partners, free regs, relocation, and eviction.
% local
% -spec xa_air_ra_lx_step_live_u(any(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_ra_lx_step_live_u(Iv, S, Cands, Cmask, RestIvs, Cx, LocMap, Active, Spills, Wst, Used, Pm) ->
    Rs = xa_air_ra_iv_ranges(Iv),
    Cm = xa_air_ra_lx_clob_mask(Iv, Cx),
    Names = al_at(Cx, 4),
    Fi = xa_air_ra_lx_cand_idx(al_at(Iv, 6), al_at(Cx, 5), Cmask),
    case (not ((Fi >= 0) andalso ((Cm band al_wrap((1 bsl (Fi band 63)))) =:= 0))) of
        true -> xa_air_ra_lx_step_hints_u(
            Iv,
            S,
            Rs,
            Cm,
            Cands,
            Cmask,
            RestIvs,
            Cx,
            LocMap,
            Active,
            Spills,
            Wst,
            Used,
            Pm
        );
        false -> case al_truthy(xa_air_ra_lx_fits_p(al_at(Active, Fi), Rs, S)) of
            true -> xa_air_ra_lx_assign_u(
                Iv,
                Rs,
                Fi,
                al_at(Names, Fi),
                RestIvs,
                Cx,
                LocMap,
                Active,
                Spills,
                Wst,
                Used,
                Pm
            );
            false -> Frl = xa_air_ra_lx_reloc_fixed(Fi, Rs, S, Cx, Active, Pm, Used),
            case (not (Frl =:= nil orelse Frl =:= [])) of
                true ->
                    xa_air_ra_lx_move_u(
                        Iv,
                        Rs,
                        al_nth(0, Frl),
                        al_nth(1, Frl),
                        al_nth(2, Frl),
                        RestIvs,
                        Cx,
                        LocMap,
                        Active,
                        Spills,
                        Wst,
                        Used,
                        Pm
                    );
                false ->
                    Alt = xa_air_ra_lx_pick_free_cs_u(Cands, Active, Rs, S, Cm, Cx, Used, al_at(Iv, 0)),
                    Rl = case (Alt >= 0) of
                        true -> nil;
                        false -> xa_air_ra_lx_reloc_find(Iv, Rs, S, Cm, Cands, Cx, Active, Pm, Used)
                    end,
                    case (Alt >= 0) of
                        true -> xa_air_ra_lx_assign_u(
                            Iv,
                            Rs,
                            Alt,
                            al_at(Names, Alt),
                            RestIvs,
                            Cx,
                            LocMap,
                            Active,
                            Spills,
                            Wst,
                            Used,
                            Pm
                        );
                        false -> case (not (Rl =:= nil orelse Rl =:= [])) of
                            true -> xa_air_ra_lx_move_u(
                                Iv,
                                Rs,
                                al_nth(0, Rl),
                                al_nth(1, Rl),
                                al_nth(2, Rl),
                                RestIvs,
                                Cx,
                                LocMap,
                                Active,
                                Spills,
                                Wst,
                                Used,
                                Pm
                            );
                            false -> Wm = case (is_tuple(Wst) andalso element(1, Wst) =:= al_vec) of
                                true ->
                                    xa_air_ra_compute_weights_tgt(
                                        al_at(Wst, 1),
                                        al_at(Wst, 2),
                                        case (al_len(Wst) > 3) of
                                            true -> al_at(Wst, 3);
                                            false -> nil
                                        end,
                                        al_at(Cx, 0)
                                    );
                                false -> Wst
                            end,
                            IvW = xa_air_ra_iv_weight(al_at(Iv, 0), Wm),
                            He = case (al_len(Cx) > 18) of
                                true -> al_at(Cx, 18);
                                false -> -1
                            end,
                            IvLen = xa_air_ra_ranges_len_hot(Rs, S, He),
                            IvD = xa_air_ra_density_len(IvW, IvLen),
                            Fconf = xa_air_ra_lx_conflict(al_at(Active, Fi), Rs, S, nil),
                            Fok = case (is_list(Fconf) andalso Fconf =/= []) of
                                true -> (xa_air_ra_evict_one_w(Fconf, S, He, IvLen, IvD, IvW, Wm) >= 0);
                                false -> case (Fconf =:= many) of
                                    true -> (not al_null(xa_air_ra_evict_many(al_at(Active, Fi), Rs, S, He, IvD, IvW, Wm)));
                                    false -> nil
                                end
                            end,
                            Ev = case al_truthy(Fok) of
                                true -> Fi;
                                false -> xa_air_ra_lx_find_evict(Cands, Active, Rs, S, Cm, He, IvLen, IvD, IvW, Wm, -1, 0, -1)
                            end,
                            xa_air_ra_lx_evict_u(Iv, Rs, Ev, RestIvs, Cx, LocMap, Active, Spills, Wm, Used, Pm)
                        end
                    end
            end
        end
    end.

%% Unboxed hint tiers: priority partner, primary vs commutative tie (preferring a matching partner), then fallback.
% local
% -spec xa_air_ra_lx_step_hints_u(any(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_ra_lx_step_hints_u(Iv, S, Rs, Cm, Cands, Cmask, RestIvs, Cx, LocMap, Active, Spills, Wst, Used, Pm) ->
    Names = al_at(Cx, 4),
    IdxM = al_at(Cx, 5),
    Pf = xa_air_ra_lx_partner_pre(Iv, Cmask, Active, Rs, S, Cm, LocMap, IdxM, Cx),
    case (Pf >= 0) of
        true ->
            xa_air_ra_lx_assign_u(
                Iv,
                Rs,
                Pf,
                al_at(Names, Pf),
                RestIvs,
                Cx,
                LocMap,
                Active,
                Spills,
                Wst,
                Used,
                Pm
            );
        false ->
            Tied = al_at(Iv, 7),
            Tloc = case (Tied =:= nil orelse Tied =:= []) of
                true -> nil;
                false -> maps:get(Tied, LocMap, nil)
            end,
            Ti = case is_list(Tloc) of
                true -> xa_air_ra_lx_cand_idx(Tloc, IdxM, Cmask);
                false -> -1
            end,
            TiOk = case (Ti >= 0) of
                true ->
                    case ((Cm band al_wrap((1 bsl (Ti band 63)))) =:= 0) of
                        true ->
                            begin
                                Tocc = al_at(Active, Ti),
                                case xa_air_ra_lx_fits_p(Tocc, Rs, S) of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        xa_air_ra_lx_copy_fits_p(Tocc, Iv, Rs, S)
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            T2 = xa_air_ra_iv_tied2(Iv),
            T2loc = case (T2 =:= nil orelse T2 =:= []) of
                true -> nil;
                false -> maps:get(T2, LocMap, nil)
            end,
            T2i = case is_list(T2loc) of
                true -> xa_air_ra_lx_cand_idx(T2loc, IdxM, Cmask);
                false -> -1
            end,
            T2Ok = case (T2i >= 0) of
                true ->
                    case (not (T2i =:= Ti)) of
                        true ->
                            case ((Cm band al_wrap((1 bsl (T2i band 63)))) =:= 0) of
                                true ->
                                    begin
                                        T2occ = al_at(Active, T2i),
                                        case xa_air_ra_lx_fits_p(T2occ, Rs, S) of
                                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                            _ ->
                                                xa_air_ra_lx_copy_fits_p(T2occ, Iv, Rs, S)
                                        end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case (al_truthy(TiOk) andalso al_truthy(T2Ok)) of
                true -> HasLink = ((not al_null(xa_air_ra_iv_ein(Iv))) orelse
                    (not al_null(xa_air_ra_iv_eout(Iv))) orelse
                    ((al_len(Cx) > 16) andalso (not al_null(maps:get(al_at(Iv, 0), al_at(Cx, 16), nil))))),
                Pp0 = case al_truthy(HasLink) of
                    true -> xa_air_ra_lx_partner_w(Iv, Cmask, Active, Rs, S, Cm, LocMap, IdxM, Cx);
                    false -> -1
                end,
                Pp = case ((not al_truthy(HasLink)) orelse (Pp0 >= 0)) of
                    true -> Pp0;
                    false -> xa_air_ra_lx_chain_partner(Iv, Cmask, Active, Rs, S, Cm, LocMap, IdxM, Cx)
                end,
                Pick = case (Pp =:= T2i) of
                    true -> T2i;
                    false -> Ti
                end,
                xa_air_ra_lx_assign_u(
                    Iv,
                    Rs,
                    Pick,
                    al_at(Names, Pick),
                    RestIvs,
                    Cx,
                    LocMap,
                    Active,
                    Spills,
                    Wst,
                    Used,
                    Pm
                );
                false -> case al_truthy(TiOk) of
                    true -> xa_air_ra_lx_assign_u(
                        Iv,
                        Rs,
                        Ti,
                        al_at(Names, Ti),
                        RestIvs,
                        Cx,
                        LocMap,
                        Active,
                        Spills,
                        Wst,
                        Used,
                        Pm
                    );
                    false -> case al_truthy(T2Ok) of
                        true -> xa_air_ra_lx_assign_u(
                            Iv,
                            Rs,
                            T2i,
                            al_at(Names, T2i),
                            RestIvs,
                            Cx,
                            LocMap,
                            Active,
                            Spills,
                            Wst,
                            Used,
                            Pm
                        );
                        false -> xa_air_ra_lx_step_rest_u(
                            Iv,
                            S,
                            Rs,
                            Cm,
                            Cands,
                            Cmask,
                            RestIvs,
                            Cx,
                            LocMap,
                            Active,
                            Spills,
                            Wst,
                            Used,
                            Pm
                        )
                    end
                end
            end
    end.

%% Unboxed fallback tiers: edge-copy partner, chain partner, entry preference, free reg, relocation, eviction.
% local
% -spec xa_air_ra_lx_step_rest_u(any(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_ra_lx_step_rest_u(Iv, S, Rs, Cm, Cands, Cmask, RestIvs, Cx, LocMap, Active, Spills, Wst, Used, Pm) ->
    Names = al_at(Cx, 4),
    IdxM = al_at(Cx, 5),
    Pp = xa_air_ra_lx_partner_w(Iv, Cmask, Active, Rs, S, Cm, LocMap, IdxM, Cx),
    case (Pp >= 0) of
        true ->
            xa_air_ra_lx_assign_u(
                Iv,
                Rs,
                Pp,
                al_at(Names, Pp),
                RestIvs,
                Cx,
                LocMap,
                Active,
                Spills,
                Wst,
                Used,
                Pm
            );
        false ->
            Cp = xa_air_ra_lx_chain_partner(Iv, Cmask, Active, Rs, S, Cm, LocMap, IdxM, Cx),
            Pf = case (Cp >= 0) of
                true -> Cp;
                false -> xa_air_ra_lx_cand_idx(al_at(Iv, 10), IdxM, Cmask)
            end,
            case ((Pf >= 0) andalso
                ((Cm band al_wrap((1 bsl (Pf band 63)))) =:= 0) andalso
                al_truthy(xa_air_ra_lx_fits_p(al_at(Active, Pf), Rs, S))) of
                true ->
                    xa_air_ra_lx_assign_u(
                        Iv,
                        Rs,
                        Pf,
                        al_at(Names, Pf),
                        RestIvs,
                        Cx,
                        LocMap,
                        Active,
                        Spills,
                        Wst,
                        Used,
                        Pm
                    );
                false ->
                    R = xa_air_ra_lx_pick_free_cs_u(Cands, Active, Rs, S, Cm, Cx, Used, al_at(Iv, 0)),
                    Rl = case (R >= 0) of
                        true -> nil;
                        false -> xa_air_ra_lx_reloc_find(Iv, Rs, S, Cm, Cands, Cx, Active, Pm, Used)
                    end,
                    case (R >= 0) of
                        true -> xa_air_ra_lx_assign_u(
                            Iv,
                            Rs,
                            R,
                            al_at(Names, R),
                            RestIvs,
                            Cx,
                            LocMap,
                            Active,
                            Spills,
                            Wst,
                            Used,
                            Pm
                        );
                        false -> case (not (Rl =:= nil orelse Rl =:= [])) of
                            true -> xa_air_ra_lx_move_u(
                                Iv,
                                Rs,
                                al_nth(0, Rl),
                                al_nth(1, Rl),
                                al_nth(2, Rl),
                                RestIvs,
                                Cx,
                                LocMap,
                                Active,
                                Spills,
                                Wst,
                                Used,
                                Pm
                            );
                            false -> Wm = case (is_tuple(Wst) andalso element(1, Wst) =:= al_vec) of
                                true ->
                                    xa_air_ra_compute_weights_tgt(
                                        al_at(Wst, 1),
                                        al_at(Wst, 2),
                                        case (al_len(Wst) > 3) of
                                            true -> al_at(Wst, 3);
                                            false -> nil
                                        end,
                                        al_at(Cx, 0)
                                    );
                                false -> Wst
                            end,
                            IvW = xa_air_ra_iv_weight(al_at(Iv, 0), Wm),
                            He = case (al_len(Cx) > 18) of
                                true -> al_at(Cx, 18);
                                false -> -1
                            end,
                            IvLen = xa_air_ra_ranges_len_hot(Rs, S, He),
                            Ev = xa_air_ra_lx_find_evict(
                                Cands,
                                Active,
                                Rs,
                                S,
                                Cm,
                                He,
                                IvLen,
                                xa_air_ra_density_len(IvW, IvLen),
                                IvW,
                                Wm,
                                -1,
                                0,
                                -1
                            ),
                            xa_air_ra_lx_evict_u(Iv, Rs, Ev, RestIvs, Cx, LocMap, Active, Spills, Wm, Used, Pm)
                        end
                    end
            end
    end.

%% Unboxed linear-scan driver across `sorted-ivs` (zero per-vreg `st` boxing allocations).
% local
% -spec xa_air_ra_ls_loop_u(any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_ra_ls_loop_u(SortedIvs, Cx, LocMap, Active, Spills, Wst, Used, Pm) ->
    case (SortedIvs =:= nil orelse SortedIvs =:= []) of
        true -> al_vec([LocMap, Active, Spills, Wst, Used, Pm]);
        false ->
            Iv = al_car(SortedIvs),
            Rest = al_cdr(SortedIvs),
            S = al_at(Iv, 2),
            Code0 = xa_air_ra_lx_cand_code(Iv, al_at(Cx, 3)),
            Rp = al_at(Cx, 12),
            ValP = (is_number(Code0) andalso (Code0 =:= 1) andalso (S >= 0)),
            Hot = case al_truthy(ValP) of
                true ->
                    case (not (Rp =:= nil orelse Rp =:= [])) of
                        true ->
                            xa_air_ra_raw_hot_p(Rp, xa_air_ra_iv_ranges(Iv));
                        false -> nil
                    end;
                false -> nil
            end,
            Code = case al_truthy(Hot) of
                true -> 9;
                false -> Code0
            end,
            Cands = case (Code =:= nil orelse Code =:= []) of
                true -> nil;
                false -> al_at(al_at(Cx, 6), Code)
            end,
            Pmask = al_at(Cx, 7),
            case (Cands =:= nil orelse Cands =:= []) of
                true -> xa_air_ra_ls_loop_u(Rest, Cx, LocMap, Active, al_cons(Iv, Spills), Wst, Used, Pm);
                false -> case (S < 0) of
                    true -> xa_air_ra_lx_assign_u(
                        Iv,
                        nil,
                        al_car(Cands),
                        al_at(al_at(Cx, 4), al_car(Cands)),
                        Rest,
                        Cx,
                        LocMap,
                        Active,
                        Spills,
                        Wst,
                        Used,
                        Pm
                    );
                    false -> case al_truthy(Hot) of
                        true -> Rfree = xa_air_ra_lx_free_pass(
                            al_at(al_at(Cx, 6), 0),
                            Active,
                            xa_air_ra_iv_ranges(Iv),
                            S,
                            xa_air_ra_lx_clob_mask(Iv, Cx),
                            nil,
                            -1
                        ),
                        Hmask = case (Rfree >= 0) of
                            true -> al_at(Pmask, 0);
                            false -> al_at(Pmask, 1)
                        end,
                        xa_air_ra_lx_step_live_u(Iv, S, Cands, Hmask, Rest, Cx, LocMap, Active, Spills, Wst, Used, Pm);
                        false -> case (al_truthy(ValP) andalso maps:is_key(xa_air_ra_iv_class(Iv), al_at(Cx, 13))) of
                            true -> xa_air_ra_lx_step_live_u(
                                Iv,
                                S,
                                Cands,
                                xa_air_ra_bm_andnot(al_at(Pmask, 1), al_at(Pmask, 0)),
                                Rest,
                                Cx,
                                LocMap,
                                Active,
                                Spills,
                                Wst,
                                Used,
                                Pm
                            );
                            false -> xa_air_ra_lx_step_live_u(
                                Iv,
                                S,
                                Cands,
                                al_at(Pmask, Code),
                                Rest,
                                Cx,
                                LocMap,
                                Active,
                                Spills,
                                Wst,
                                Used,
                                Pm
                            )
                        end
                    end
                end
            end
    end.

%% Runs the unboxed linear-scan allocator from fresh containers for `target` and weight slot `wst`, ordering equal-start
%% partnered block params first and refilling any earlier-spilled intervals whose blocking occupant was later evicted.
% local
xa_air_ra_ls_run(SortedIvs, Cx, Target, Wst) ->
    N = al_len(xa_air_ra_tgt_reg_names(Target)),
    OrdIvs = xa_air_ra_prio_same_start(SortedIvs, nil),
    St = xa_air_ra_ls_loop_u(
        OrdIvs,
        Cx,
        #{},
        xa_air_list_to_vec(xa_air_ra_lx_nils(N, nil)),
        nil,
        Wst,
        0,
        al_vec(lists:duplicate(N, -1))
    ),
    xa_air_ra_lx_refill_spills(OrdIvs, Cx, St).

%% Drives the linear-scan allocator across all intervals sorted by start position.
xa_air_ra_ls_loop(SortedIvs, Cx, St) ->
    case (SortedIvs =:= nil orelse SortedIvs =:= []) of
        true -> St;
        false -> xa_air_ra_ls_loop(al_cdr(SortedIvs), Cx, xa_air_ra_ls_step(al_car(SortedIvs), Cx, St))
    end.

%% Initial linear-scan state for `target` (one empty occupancy list per numbered register) with weight slot `wst`.
xa_air_ra_lx_init_st(Target, Wst) ->
    N = al_len(xa_air_ra_tgt_reg_names(Target)),
    al_vec([
        #{},
        xa_air_list_to_vec(xa_air_ra_lx_nils(N, nil)),
        nil,
        Wst,
        0,
        al_vec(lists:duplicate(N, -1))
    ]).

%% A list of `n` nils.
xa_air_ra_lx_nils(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_air_ra_lx_nils(al_wrap((N - 1)), al_cons(nil, Acc))
    end.

%% Collects the set of all physical registers actually assigned to at least one vreg.
% -spec xa_air_ra_collect_used_regs_map(list(), integer(), integer(), map(), xa_air_ra_str_set()) -> xa_air_ra_str_set().
xa_air_ra_collect_used_regs_map(Vregs, I, N, LocMap, UsedM) ->
    case (I >= N) of
        true -> UsedM;
        false ->
            Vid = al_at(al_at(Vregs, I), 0),
            Loc = maps:get(Vid, LocMap, nil),
            case is_list(Loc) of
                true -> xa_air_ra_collect_used_regs_map(Vregs, al_wrap((I + 1)), N, LocMap, al_put(UsedM, Loc, true));
                false -> xa_air_ra_collect_used_regs_map(Vregs, al_wrap((I + 1)), N, LocMap, UsedM)
            end
    end.

%% Filters a target callee-saved register list down to registers used by the allocation, preserving canonical ABI order.
% -spec xa_air_ra_filter_ordered_used(xa_air_ra_reg_list(), xa_air_ra_str_set(), xa_air_ra_reg_list()) -> xa_air_ra_reg_list().
xa_air_ra_filter_ordered_used(Regs, UsedM, Acc) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            R = al_car(Regs),
            case maps:is_key(R, UsedM) of
                true -> xa_air_ra_filter_ordered_used(al_cdr(Regs), UsedM, al_cons(R, Acc));
                false -> xa_air_ra_filter_ordered_used(al_cdr(Regs), UsedM, Acc)
            end
    end.

%% Shifts spilled `(gc-slot i)` indices up by `k` to reserve low GC slots `0..k-1` for callee-saved root registers.
% !unique: AccM: !map
% -spec xa_air_ra_offset_gc_loc_map(any(), any(), any(), any(), any(), map(), any()) -> any().
xa_air_ra_offset_gc_loc_map(Vregs, I, N, K, LocMap, AccM, AccList) ->
    case (I >= N) of
        true -> al_cons(AccM, xa_air_list_to_vec(lists:reverse(AccList)));
        false ->
            Vid = al_at(al_at(Vregs, I), 0),
            Loc = maps:get(Vid, LocMap, nil),
            Nloc = case ((K > 0) andalso al_truthy(xa_air_ra_gc_slot_p(Loc))) of
                true -> ['gc-slot', al_wrap((K + al_nth(1, Loc)))];
                false -> Loc
            end,
            xa_air_ra_offset_gc_loc_map(
                Vregs,
                al_wrap((I + 1)),
                N,
                K,
                LocMap,
                al_put(AccM, Vid, Nloc),
                al_cons(Nloc, AccList)
            )
    end.

%% Post-allocation constraint-lowering pass over every minst (shared by BOTH allocate and allocate-fast!):
%% - Pre-inst: (use vid (fixed preg)) where loc != preg -> (ipos, vid, 'fixup-in, preg, loc, in-fl-pre, 'mov-noflags)
%% - Pre-inst: (use vid any/...) where loc is a slot -> (ipos, vid, 'reload, 'scratch-tmp, loc, in-fl-pre, 'mov-noflags)
%% - Pre-inst: (def dvid (tied use-idx)) where loc(dvid) != loc(uvid) -> (ipos, dvid, 'tied-copy, loc(dvid), loc(uvid), in-fl-pre, 'mov-noflags)
%% - Post-inst: (def dvid (fixed preg)) where loc != preg -> (dpos, dvid, 'fixup-out, loc, preg, in-fl-post, 'mov-noflags)
%% - Post-inst: (def dvid non-fixed) where loc is a slot -> (dpos, dvid, 'spill, loc, 'scratch-tmp, in-fl-post, 'mov-noflags)
xa_air_ra_lower_uses(Uses, Ipos, LocMap, InFlPre, Acc) ->
    case (Uses =:= nil orelse Uses =:= []) of
        true -> Acc;
        false ->
            U = al_car(Uses),
            Vid = al_at(U, 1),
            Con = al_at(U, 2),
            Loc = maps:get(Vid, LocMap, nil),
            case ((is_list(Con) andalso Con =/= []) andalso (al_car(Con) =:= fixed)) of
                true -> Preg = al_nth(1, Con),
                case (Loc =:= Preg) of
                    true -> xa_air_ra_lower_uses(al_cdr(Uses), Ipos, LocMap, InFlPre, Acc);
                    false ->
                        xa_air_ra_lower_uses(
                            al_cdr(Uses),
                            Ipos,
                            LocMap,
                            InFlPre,
                            al_cons([Ipos, Vid, 'fixup-in', Preg, Loc, InFlPre, 'mov-noflags'], Acc)
                        )
                end;
                false -> case al_truthy(xa_air_ra_any_slot_p(Loc)) of
                    true -> xa_air_ra_lower_uses(
                        al_cdr(Uses),
                        Ipos,
                        LocMap,
                        InFlPre,
                        al_cons([Ipos, Vid, reload, 'scratch-tmp', Loc, InFlPre, 'mov-noflags'], Acc)
                    );
                    false -> xa_air_ra_lower_uses(al_cdr(Uses), Ipos, LocMap, InFlPre, Acc)
                end
            end
    end.

%% Emits pre-inst `tied-copy` moves and post-inst `fixup-out`/`spill` moves for each instruction's def operands.
xa_air_ra_lower_defs(Defs, Uses, Ipos, LocMap, FrCur, InFlPre, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Acc;
        false ->
            D = al_car(Defs),
            Dvid = al_at(D, 1),
            Con = al_at(D, 2),
            Dpos = case (Con =:= early) of
                true -> Ipos;
                false -> al_wrap((Ipos + 1))
            end,
            Dloc = maps:get(Dvid, LocMap, nil),
            InFlPost = xa_air_ra_in_flag_post_sorted_p(Dpos, FrCur),
            Acc1 = case ((is_list(Con) andalso Con =/= []) andalso (al_car(Con) =:= tied) andalso al_pairp(al_cdr(Con))) of
                true ->
                    Uidx = al_nth(1, Con),
                    case (is_number(Uidx) andalso (Uidx >= 0) andalso (Uidx < xa_list_len(Uses))) of
                        true ->
                            Uvid = al_at(al_nth(Uidx, Uses), 1),
                            Uloc = maps:get(Uvid, LocMap, nil),
                            case (Dloc =:= Uloc) of
                                true -> Acc;
                                false -> al_cons([Ipos, Dvid, 'tied-copy', Dloc, Uloc, InFlPre, 'mov-noflags'], Acc)
                            end;
                        false -> Acc
                    end;
                false -> Acc
            end,
            Acc2 = case ((is_list(Con) andalso Con =/= []) andalso (al_car(Con) =:= fixed)) of
                true -> Preg = al_nth(1, Con),
                case (Dloc =:= Preg) of
                    true -> Acc1;
                    false -> al_cons([Dpos, Dvid, 'fixup-out', Dloc, Preg, InFlPost, 'mov-noflags'], Acc1)
                end;
                false -> case al_truthy(xa_air_ra_any_slot_p(Dloc)) of
                    true -> al_cons([Dpos, Dvid, spill, Dloc, 'scratch-tmp', InFlPost, 'mov-noflags'], Acc1);
                    false -> Acc1
                end
            end,
            xa_air_ra_lower_defs(al_cdr(Defs), Uses, Ipos, LocMap, FrCur, InFlPre, Acc2)
    end.

%% Walks one block's instructions in order to lower use and def operand constraints while tracking flag liveness.
xa_air_ra_lower_insts(Minsts, I, N, Bstart, LocMap, FrCur, Acc) ->
    case (I >= N) of
        true -> al_cons(Acc, FrCur);
        false ->
            Ipos = al_wrap((Bstart + al_wrap((2 * al_wrap((I + 1)))))),
            FrCur1 = xa_air_ra_advance_fr(Ipos, FrCur),
            Mi = al_at(Minsts, I),
            Uses = al_at(Mi, 1),
            Defs = al_at(Mi, 2),
            InFlPre = xa_air_ra_in_flag_pre_sorted_p(Ipos, FrCur1),
            _Th1 = Acc,
            _Th2 = xa_air_ra_lower_uses(Uses, Ipos, LocMap, InFlPre, _Th1),
            _Th3 = xa_air_ra_lower_defs(Defs, Uses, Ipos, LocMap, FrCur1, InFlPre, _Th2),
            xa_air_ra_lower_insts(Minsts, al_wrap((I + 1)), N, Bstart, LocMap, FrCur1, _Th3)
    end.

%% Runs the post-allocation constraint-lowering pass across all blocks in RPO order.
xa_air_ra_lower_constraints_blks(Blks, Ord, BlkSpans, LocMap, FrCur, Acc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Bid = al_car(Ord),
            Blk = al_at(Blks, Bid),
            Bstart = al_car(maps:get(Bid, BlkSpans, nil)),
            Minsts = al_at(Blk, 4),
            Ir = xa_air_ra_lower_insts(Minsts, 0, al_len(Minsts), Bstart, LocMap, FrCur, Acc),
            xa_air_ra_lower_constraints_blks(Blks, al_cdr(Ord), BlkSpans, LocMap, al_cdr(Ir), al_car(Ir))
    end.

%% Segregate 16-byte SIMD slots on 16-byte boundaries before 8-byte scalar slots
xa_air_ra_raw_layout_stats(I, RawNext, RawSizes, N16, N8) ->
    case (I >= RawNext) of
        true -> al_cons(N16, N8);
        false ->
            Sz0 = maps:get(I, RawSizes, nil),
            Sz = case (Sz0 =:= nil orelse Sz0 =:= []) of
                true -> 8;
                false -> Sz0
            end,
            case (Sz > 8) of
                true -> xa_air_ra_raw_layout_stats(al_wrap((I + 1)), RawNext, RawSizes, al_wrap((N16 + 1)), N8);
                false -> xa_air_ra_raw_layout_stats(al_wrap((I + 1)), RawNext, RawSizes, N16, al_wrap((N8 + 1)))
            end
    end.

%% Pairs each saved GC root register with its dedicated low GC slot index `0..k-1`.
xa_air_ra_mk_saved_root_slots(Roots, Idx, Acc) ->
    case (Roots =:= nil orelse Roots =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_ra_mk_saved_root_slots(
                al_cdr(Roots),
                al_wrap((Idx + 1)),
                al_cons(al_cons(Idx, al_car(Roots)), Acc)
            )
    end.

%% Region-based arena-exit scrub plan:
%% - live-locs: ONLY locations of vregs truly live ACROSS ae-pos (inside one of their live ranges) (NEVER res-vids!)
%% - scrub-locs: locations of ALL val vregs born in closing-rid (regardless of linear position!)
%%               not live across ae-pos.
xa_air_ra_live_across_ae_locs(Ivs, AePos, LocMap, AccM) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> AccM;
        false ->
            Iv = al_car(Ivs),
            Vid = al_at(Iv, 0),
            Rk = xa_air_ra_rep_kind(al_at(Iv, 1)),
            S = al_at(Iv, 2),
            LiveP = case (S >= 0) of
                true ->
                    case (S < AePos) of
                        true ->
                            xa_air_ra_ranges_across_p(xa_air_ra_iv_ranges(Iv), AePos);
                        false -> nil
                    end;
                false -> nil
            end,
            case (al_truthy(LiveP) andalso (Rk =:= val)) of
                true ->
                    Loc = maps:get(Vid, LocMap, nil),
                    case (not (Loc =:= nil orelse Loc =:= [])) of
                        true -> xa_air_ra_live_across_ae_locs(al_cdr(Ivs), AePos, LocMap, al_put(AccM, Loc, true));
                        false -> xa_air_ra_live_across_ae_locs(al_cdr(Ivs), AePos, LocMap, AccM)
                    end;
                false -> xa_air_ra_live_across_ae_locs(al_cdr(Ivs), AePos, LocMap, AccM)
            end
    end.

%% Collects GC slots and root registers holding dead `val` vregs born in `closing-rid` that must be zeroed at arena exit.
xa_air_ra_scrub_locs_for_ae(Ivs, ClosingRid, ResVids, LiveLocs, LocMap, Target, Seen, Acc) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Iv = al_car(Ivs),
            Vid = al_at(Iv, 0),
            Rk = xa_air_ra_rep_kind(al_at(Iv, 1)),
            AbRid = al_at(Iv, 8),
            MatchesRegion = ((not (AbRid =:= nil orelse AbRid =:= [])) andalso
                ((ClosingRid =:= nil orelse ClosingRid =:= []) orelse (AbRid =:= ClosingRid))),
            case (al_truthy(MatchesRegion) andalso
                (Rk =:= val) andalso
                (not al_truthy(xa_air_ra_in_list_p(Vid, ResVids)))) of
                true ->
                    Loc = maps:get(Vid, LocMap, nil),
                    case (Loc =:= nil orelse Loc =:= []) of
                        true -> xa_air_ra_scrub_locs_for_ae(al_cdr(Ivs), ClosingRid, ResVids, LiveLocs, LocMap, Target, Seen, Acc);
                        false ->
                            Scrubbable = case xa_air_ra_gc_slot_p(Loc) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case is_list(Loc) of true -> xa_air_ra_tgt_is_root_p(Target, Loc); false -> nil end
                            end,
                            case (al_truthy(Scrubbable) andalso
                                (not maps:is_key(Loc, LiveLocs)) andalso
                                (not maps:is_key(Loc, Seen))) of
                                true ->
                                    xa_air_ra_scrub_locs_for_ae(
                                        al_cdr(Ivs),
                                        ClosingRid,
                                        ResVids,
                                        LiveLocs,
                                        LocMap,
                                        Target,
                                        al_put(Seen, Loc, true),
                                        al_cons(Loc, Acc)
                                    );
                                false -> xa_air_ra_scrub_locs_for_ae(al_cdr(Ivs), ClosingRid, ResVids, LiveLocs, LocMap, Target, Seen, Acc)
                            end
                    end;
                false -> xa_air_ra_scrub_locs_for_ae(al_cdr(Ivs), ClosingRid, ResVids, LiveLocs, LocMap, Target, Seen, Acc)
            end
    end.

%% Builds the `(ae-pos scrub-locs)` scrub plan for every `h.arena.exit` instruction in the function.
xa_air_ra_build_scrub_plan(AeList, Ivs, LocMap, Target, Acc) ->
    case (AeList =:= nil orelse AeList =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ae = al_car(AeList),
            AePos = al_nth(0, Ae),
            ResVids = al_nth(1, Ae),
            ClosingRid = al_nth(2, Ae),
            LiveLocs = xa_air_ra_live_across_ae_locs(Ivs, AePos, LocMap, #{}),
            ScrubLocs = xa_air_ra_scrub_locs_for_ae(Ivs, ClosingRid, ResVids, LiveLocs, LocMap, Target, #{}, nil),
            xa_air_ra_build_scrub_plan(al_cdr(AeList), Ivs, LocMap, Target, al_cons([AePos, ScrubLocs], Acc))
    end.

%% Returns the suffix of `ord` whose first block's linear span `[lo, hi)` contains `pos` (nil when none does).
%% Arena exits are visited in ascending position order, so each lookup resumes from the previous suffix (O(B + E)).
xa_air_ra_find_pos_blk_rest(Ord, BlkSpans, Pos) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> nil;
        false ->
            Sp = maps:get(al_car(Ord), BlkSpans, nil),
            case ((not (Sp =:= nil orelse Sp =:= [])) andalso (Pos >= al_car(Sp)) andalso (Pos < al_cdr(Sp))) of
                true -> Ord;
                false -> xa_air_ra_find_pos_blk_rest(al_cdr(Ord), BlkSpans, Pos)
            end
    end.

%% Moves the pending arena-exit candidates read by `opnds` from `pend` into `live`; returns `(vec pend live)`.
xa_air_ra_ae_mark_uses(Opnds, Pend, Live) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> al_vec([Pend, Live]);
        false ->
            V = al_at(al_car(Opnds), 1),
            case maps:is_key(V, Pend) of
                true -> xa_air_ra_ae_mark_uses(al_cdr(Opnds), maps:remove(V, Pend), al_put(Live, V, true));
                false -> xa_air_ra_ae_mark_uses(al_cdr(Opnds), Pend, Live)
            end
    end.

%% Drops the pending candidates redefined by `opnds` (block params or defs): they are dead on this path.
xa_air_ra_ae_kill_vids(Vids, Pend) ->
    case (Vids =:= nil orelse Vids =:= []) of
        true -> Pend;
        false -> case maps:is_key(al_car(Vids), Pend) of
            true -> xa_air_ra_ae_kill_vids(al_cdr(Vids), maps:remove(al_car(Vids), Pend));
            false -> xa_air_ra_ae_kill_vids(al_cdr(Vids), Pend)
        end
    end.

%% Scans `minsts[i..n-1]` once for every pending candidate (uses before defs, like the exact checker), stopping early
%% when nothing is pending; returns `(vec pend live steps)`.
xa_air_ra_ae_mscan(Minsts, I, N, Pend, Live, Steps) ->
    case ((I >= N) orelse (al_len(Pend) =:= 0)) of
        true -> al_vec([Pend, Live, Steps]);
        false ->
            Mi = al_at(Minsts, I),
            Ul = xa_air_ra_ae_mark_uses(al_at(Mi, 1), Pend, Live),
            P1 = xa_air_ra_ae_kill_vids(xa_air_ra_liv_opnds_vids(al_at(Mi, 2), nil), al_at(Ul, 0)),
            xa_air_ra_ae_mscan(Minsts, al_wrap((I + 1)), N, P1, al_at(Ul, 1), al_wrap((Steps + 1)))
    end.

%% Moves pending candidates read as sources by the outgoing edge-copy pairs `pairs` into `live`; returns `(vec pend live)`.
xa_air_ra_ae_mark_ec_pairs(Pairs, Pend, Live) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> al_vec([Pend, Live]);
        false ->
            V = al_cdr(al_car(Pairs)),
            case maps:is_key(V, Pend) of
                true -> xa_air_ra_ae_mark_ec_pairs(al_cdr(Pairs), maps:remove(V, Pend), al_put(Live, V, true));
                false -> xa_air_ra_ae_mark_ec_pairs(al_cdr(Pairs), Pend, Live)
            end
    end.

%% Applies every outgoing edge-copy list of a block (they read at block end) to the pending set; returns `(vec pend live)`.
xa_air_ra_ae_mark_ecs(Ecs, Pend, Live) ->
    case (Ecs =:= nil orelse Ecs =:= []) of
        true -> al_vec([Pend, Live]);
        false ->
            R = xa_air_ra_ae_mark_ec_pairs(al_nth(1, al_car(Ecs)), Pend, Live),
            xa_air_ra_ae_mark_ecs(al_cdr(Ecs), al_at(R, 0), al_at(R, 1))
    end.

%% Pushes `(succ . pend)` worklist entries for every successor of a block that still has pending candidates.
xa_air_ra_ae_push_succs(Succs, Pend, Wl) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> Wl;
        false -> xa_air_ra_ae_push_succs(al_cdr(Succs), Pend, al_cons(al_cons(al_car(Succs), Pend), Wl))
    end.

%% Returns the keys `ks` of a pending set that were not yet propagated through a block entry (`seen-b` may be nil).
xa_air_ra_ae_unseen(Ks, SeenB, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> case ((not (SeenB =:= nil orelse SeenB =:= [])) andalso maps:is_key(al_car(Ks), SeenB)) of
            true -> xa_air_ra_ae_unseen(al_cdr(Ks), SeenB, Acc);
            false -> xa_air_ra_ae_unseen(al_cdr(Ks), SeenB, al_put(Acc, al_car(Ks), true))
        end
    end.

%% Adds the keys `ks` to the per-block seen set `seen-b` (nil when empty).
xa_air_ra_ae_seen_add(Ks, SeenB) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> SeenB;
        false ->
            xa_air_ra_ae_seen_add(
                al_cdr(Ks),
                al_put(case (SeenB =:= nil orelse SeenB =:= []) of
                    true -> #{};
                    false -> SeenB
                end, al_car(Ks), true)
            )
    end.

%% Forward worklist of one arena exit's liveness pass: each `(bid . pend)` entry only propagates candidates not yet seen
%% at that block entry, so every (block, candidate) pair is scanned at most once. Returns `(vec live steps)`, or nil once
%% `steps` exceeds `budget` (the caller then falls back to the linear-span check).
xa_air_ra_ae_pass_loop(Blks, Wl, Seen, Live, Ncand, Steps, Budget) ->
    case ((Wl =:= nil orelse Wl =:= []) orelse (al_len(Live) >= Ncand)) of
        true -> al_vec([Live, Steps]);
        false -> case (Steps > Budget) of
            true -> nil;
            false -> Ent = al_car(Wl),
            B = al_car(Ent),
            SeenB = maps:get(B, Seen, nil),
            New = xa_air_ra_ae_unseen(maps:keys(al_cdr(Ent)), SeenB, #{}),
            case (al_len(New) =:= 0) of
                true -> xa_air_ra_ae_pass_loop(Blks, al_cdr(Wl), Seen, Live, Ncand, al_wrap((Steps + 1)), Budget);
                false ->
                    Blk = al_at(Blks, B),
                    Seen1 = al_put(Seen, B, xa_air_ra_ae_seen_add(maps:keys(New), SeenB)),
                    P0 = xa_air_ra_ae_kill_vids(al_at(Blk, 3), New),
                    Minsts = al_at(Blk, 4),
                    Sc = xa_air_ra_ae_mscan(Minsts, 0, al_len(Minsts), P0, Live, al_wrap((Steps + 1))),
                    Ec = xa_air_ra_ae_mark_ecs(al_at(Blk, 6), al_at(Sc, 0), al_at(Sc, 1)),
                    Pend = al_at(Ec, 0),
                    xa_air_ra_ae_pass_loop(
                        Blks,
                        case (al_len(Pend) =:= 0) of
                            true -> al_cdr(Wl);
                            false -> xa_air_ra_ae_push_succs(al_at(Blk, 5), Pend, al_cdr(Wl))
                        end,
                        Seen1,
                        al_at(Ec, 1),
                        Ncand,
                        al_at(Sc, 2),
                        Budget
                    )
            end
        end
    end.

%% Steps the active catch stack through `minsts[i..lim-1]` (before an arena exit) and returns `(cstk . ce-rem)`.
xa_air_ra_ae_post_cstk_pre(Minsts, I, Lim, Cstk, CeRem) ->
    case (I >= Lim) of
        true -> al_cons(Cstk, CeRem);
        false ->
            Fl = xa_air_ra_minst_flags(al_at(Minsts, I)),
            CeHit = ((is_list(CeRem) andalso CeRem =/= []) andalso (al_car(al_car(CeRem)) =:= I)),
            CeNext = case al_truthy(CeHit) of
                true -> al_cdr(CeRem);
                false -> CeRem
            end,
            Cstk1 = case al_truthy(CeHit) of
                true -> al_cons(al_cdr(al_car(CeRem)), Cstk);
                false -> case (not ((Fl band 128) =:= 0)) of
                    true -> case (is_list(Cstk) andalso Cstk =/= []) of
                        true -> al_cdr(Cstk);
                        false -> nil
                    end;
                    false -> Cstk
                end
            end,
            xa_air_ra_ae_post_cstk_pre(Minsts, al_wrap((I + 1)), Lim, Cstk1, CeNext)
    end.

%% Collects abnormal handler targets reachable from `minsts[i..n-1]` (strictly after an arena exit).
xa_air_ra_ae_post_abn_suf(Minsts, I, N, Cstk, CeRem, AbnAcc) ->
    case (I >= N) of
        true -> AbnAcc;
        false ->
            Mi = al_at(Minsts, I),
            Fl = xa_air_ra_minst_flags(Mi),
            CeHit = ((is_list(CeRem) andalso CeRem =/= []) andalso (al_car(al_car(CeRem)) =:= I)),
            CeNext = case al_truthy(CeHit) of
                true -> al_cdr(CeRem);
                false -> CeRem
            end,
            case al_truthy(CeHit) of
                true -> Hid = al_cdr(al_car(CeRem)),
                xa_air_ra_ae_post_abn_suf(
                    Minsts,
                    al_wrap((I + 1)),
                    N,
                    al_cons(Hid, Cstk),
                    CeNext,
                    al_cons(Hid, AbnAcc)
                );
                false -> case (not ((Fl band 128) =:= 0)) of
                    true -> xa_air_ra_ae_post_abn_suf(
                        Minsts,
                        al_wrap((I + 1)),
                        N,
                        case (is_list(Cstk) andalso Cstk =/= []) of
                            true -> al_cdr(Cstk);
                            false -> nil
                        end,
                        CeNext,
                        AbnAcc
                    );
                    false -> case ((is_list(Cstk) andalso Cstk =/= []) andalso
                        ((not ((Fl band 19) =:= 0)) orelse
                            (al_at(Mi, 0) =:= "h.catch-ret") orelse
                            (al_at(Mi, 0) =:= "trap"))) of
                        true -> xa_air_ra_ae_post_abn_suf(Minsts, al_wrap((I + 1)), N, Cstk, CeNext, xa_append_fast(Cstk, AbnAcc));
                        false -> xa_air_ra_ae_post_abn_suf(Minsts, al_wrap((I + 1)), N, Cstk, CeNext, AbnAcc)
                    end
                end
            end
    end.

%% Exact successor list reachable strictly after instruction index `i0 - 1` (`h.arena.exit`) in a block carrying
%% abnormal catch edges: all normal successors plus handlers active at calls or catches in `minsts[i0..n-1]`.
xa_air_ra_ae_post_succs(Blk, InCstk, I0) ->
    Minsts = xa_air_ra_mblk_minsts(Blk),
    N = al_len(Minsts),
    ILim = case (I0 < 0) of
        true -> 0;
        false -> case (I0 > N) of
            true -> N;
            false -> I0
        end
    end,
    Pre = xa_air_ra_ae_post_cstk_pre(Minsts, 0, ILim, InCstk, xa_air_ra_mblk_catch_enters(Blk)),
    Abn = xa_air_ra_ae_post_abn_suf(Minsts, ILim, N, al_car(Pre), al_cdr(Pre), nil),
    Ns = xa_air_ra_mblk_norm_succs(Blk),
    case (Abn =:= nil orelse Abn =:= []) of
        true -> Ns;
        false -> xa_air_ra_iset_union(Ns, xa_air_ra_iset_from_list(Abn))
    end.

%% Adds every vreg in `vids` not in `excl` to live map `m`.
xa_air_ra_ae_add_live_vids(Vids, Excl, M) ->
    case (Vids =:= nil orelse Vids =:= []) of
        true -> M;
        false -> case maps:is_key(al_car(Vids), Excl) of
            true -> xa_air_ra_ae_add_live_vids(al_cdr(Vids), Excl, M);
            false -> xa_air_ra_ae_add_live_vids(al_cdr(Vids), Excl, al_put(M, al_car(Vids), true))
        end
    end.

%% Adds edge-copy source vregs from `pairs` into live map `m`.
xa_air_ra_ae_add_ec_pairs(Pairs, M) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> M;
        false -> xa_air_ra_ae_add_ec_pairs(al_cdr(Pairs), al_put(M, al_cdr(al_car(Pairs)), true))
    end.

%% Adds outgoing edge-copy sources for edges targeting any block in `ps-m` into live map `m`.
xa_air_ra_ae_add_ecs(Ecs, PsM, M) ->
    case (Ecs =:= nil orelse Ecs =:= []) of
        true -> M;
        false ->
            E = al_car(Ecs),
            xa_air_ra_ae_add_ecs(
                al_cdr(Ecs),
                PsM,
                case maps:is_key(al_nth(0, E), PsM) of
                    true -> xa_air_ra_ae_add_ec_pairs(al_nth(1, E), M);
                    false -> M
                end
            )
    end.

%% Builds the exact live-out map for successors `succs` (excluding each successor's formal block parameters).
xa_air_ra_ae_succs_live_out(Succs, Blks, Nblks, LiveIn, M) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> M;
        false ->
            S = al_car(Succs),
            case ((S >= 0) andalso (S < Nblks) andalso (S < al_len(LiveIn))) of
                true ->
                    Lin = al_at(LiveIn, S),
                    Pm = xa_air_ra_wl_set_loop(al_at(al_at(Blks, S), 3), #{}),
                    xa_air_ra_ae_succs_live_out(
                        al_cdr(Succs),
                        Blks,
                        Nblks,
                        LiveIn,
                        xa_air_ra_ae_add_live_vids(Lin, Pm, M)
                    );
                false -> xa_air_ra_ae_succs_live_out(al_cdr(Succs), Blks, Nblks, LiveIn, M)
            end
    end.

%% Backward live-set scan over `minsts[i..stop]` (from block end down to `stop = i_ae + 1`).
xa_air_ra_ae_bwd_scan(Minsts, I, Stop, Live) ->
    case (I < Stop) of
        true -> Live;
        false ->
            Mi = al_at(Minsts, I),
            _Th1 = Live,
            _Th2 = xa_air_ra_chk_live_kill(al_at(Mi, 2), _Th1),
            _Th3 = xa_air_ra_chk_live_gen(al_at(Mi, 1), _Th2),
            xa_air_ra_ae_bwd_scan(Minsts, al_wrap((I - 1)), Stop, _Th3)
    end.

%% Exact locations of `val` vregs truly live across `h.arena.exit` at index `i-ae` in a block carrying abnormal catch
%% edges, excluding handlers that are no longer reachable from the block suffix `minsts[i-ae+1..n-1]`.
xa_air_ra_ae_exact_live_locs(Blks, Bid, IAe, LiveIn, CstkIn, LocMap, VrepM) ->
    Blk = al_at(Blks, Bid),
    Minsts = al_at(Blk, 4),
    N = al_len(Minsts),
    I0 = al_wrap((IAe + 1)),
    Ps = xa_air_ra_ae_post_succs(Blk, maps:get(Bid, CstkIn, nil), I0),
    PsM = xa_air_ra_wl_set_loop(Ps, #{}),
    Lo0 = xa_air_ra_ae_succs_live_out(Ps, Blks, al_len(Blks), LiveIn, #{}),
    Lo1 = xa_air_ra_ae_add_ecs(al_at(Blk, 6), PsM, Lo0),
    LiveAfter = xa_air_ra_ae_bwd_scan(Minsts, al_wrap((N - 1)), I0, Lo1),
    Dset = case ((IAe >= 0) andalso (IAe < N)) of
        true -> xa_air_ra_chk_live_gen(al_at(al_at(Minsts, IAe), 2), #{});
        false -> #{}
    end,
    xa_air_ra_chk_ae_live_locs(maps:keys(LiveAfter), Dset, LocMap, VrepM, #{}).

%% True when any `h.arena.exit` in `ae-list` resides in a block carrying abnormal catch edges (slot 9 present).
xa_air_ra_ae_any_abn_p(AeList, Blks, OrdRem, BlkSpans) ->
    case (AeList =:= nil orelse AeList =:= []) of
        true -> nil;
        false ->
            Ord1 = xa_air_ra_find_pos_blk_rest(OrdRem, BlkSpans, al_nth(0, al_car(AeList))),
            case (Ord1 =:= nil orelse Ord1 =:= []) of
                true -> xa_air_ra_ae_any_abn_p(al_cdr(AeList), Blks, OrdRem, BlkSpans);
                false -> case al_truthy(xa_air_ra_mblk_has_norm_succs_p(al_at(Blks, al_car(Ord1)))) of
                    true -> true;
                    false -> xa_air_ra_ae_any_abn_p(al_cdr(AeList), Blks, Ord1, BlkSpans)
                end
            end
    end.

%% Builds the full-allocator scrub plan when at least one `h.arena.exit` shares a block with abnormal catch edges,
%% using exact post-exit suffix liveness there so dead arena-born roots are scrubbed after an earlier `h.catch.exit`.
xa_air_ra_build_scrub_plan_abn(AeList, Blks, OrdRem, BlkSpans, Ivs, LocMap, Target, LiveIn, CstkIn, VrepM, Acc) ->
    case (AeList =:= nil orelse AeList =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ae = al_car(AeList),
            AePos = al_nth(0, Ae),
            ResVids = al_nth(1, Ae),
            ClosingRid = al_nth(2, Ae),
            Ord1 = xa_air_ra_find_pos_blk_rest(OrdRem, BlkSpans, AePos),
            AeBid = case (Ord1 =:= nil orelse Ord1 =:= []) of
                true -> nil;
                false -> al_car(Ord1)
            end,
            LiveLocs = case ((not (AeBid =:= nil orelse AeBid =:= [])) andalso
                al_truthy(xa_air_ra_mblk_has_norm_succs_p(al_at(Blks, AeBid)))) of
                true ->
                    xa_air_ra_ae_exact_live_locs(
                        Blks,
                        AeBid,
                        al_wrap((al_wrap(al_div(al_wrap((AePos - al_car(maps:get(AeBid, BlkSpans, nil)))), 2)) - 1)),
                        LiveIn,
                        CstkIn,
                        LocMap,
                        VrepM
                    );
                false -> xa_air_ra_live_across_ae_locs(Ivs, AePos, LocMap, #{})
            end,
            ScrubLocs = xa_air_ra_scrub_locs_for_ae(Ivs, ClosingRid, ResVids, LiveLocs, LocMap, Target, #{}, nil),
            xa_air_ra_build_scrub_plan_abn(
                al_cdr(AeList),
                Blks,
                case (Ord1 =:= nil orelse Ord1 =:= []) of
                    true -> OrdRem;
                    false -> Ord1
                end,
                BlkSpans,
                Ivs,
                LocMap,
                Target,
                LiveIn,
                CstkIn,
                VrepM,
                al_cons([AePos, ScrubLocs], Acc)
            )
    end.

%% One exact forward liveness pass for ALL candidates `cands` (vid -> t) of the arena exit at `ae-pos` in block `ae-bid`:
%% scans the rest of the exit block from the instruction after the exit, then the reachable CFG (filtering abnormal
%% catch edges that are no longer reachable from the block suffix). Returns `(vec live steps)`, or nil on budget exhaust.
xa_air_ra_ae_live_pass(Blks, AeBid, AeBs, AePos, Cands, CstkIn, Steps, Budget) ->
    Blk = al_at(Blks, AeBid),
    Minsts = al_at(Blk, 4),
    N = al_len(Minsts),
    I0 = al_wrap(al_div(al_wrap((AePos - AeBs)), 2)),
    Sc = xa_air_ra_ae_mscan(
        Minsts,
        case (I0 < 0) of
            true -> 0;
            false -> I0
        end,
        N,
        Cands,
        #{},
        al_wrap((Steps + 1))
    ),
    Ec = xa_air_ra_ae_mark_ecs(al_at(Blk, 6), al_at(Sc, 0), al_at(Sc, 1)),
    Pend = al_at(Ec, 0),
    case (al_len(Pend) =:= 0) of
        true -> al_vec([al_at(Ec, 1), al_at(Sc, 2)]);
        false ->
            Ps = case al_truthy(xa_air_ra_mblk_has_norm_succs_p(Blk)) of
                true -> xa_air_ra_ae_post_succs(Blk, maps:get(AeBid, CstkIn, nil), I0);
                false -> al_at(Blk, 5)
            end,
            case (Ps =:= nil orelse Ps =:= []) of
                true -> al_vec([al_at(Ec, 1), al_at(Sc, 2)]);
                false ->
                    xa_air_ra_ae_pass_loop(
                        Blks,
                        xa_air_ra_ae_push_succs(Ps, Pend, nil),
                        #{},
                        al_at(Ec, 1),
                        al_len(Cands),
                        al_at(Sc, 2),
                        Budget
                    )
            end
    end.

%% Collects the `val` vregs whose linear span crosses `ae-pos` as `(vec cands vid->loc)` liveness candidates.
xa_air_ra_ae_span_cands(Ivs, AePos, LocMap, Cands, Locs) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> al_vec([Cands, Locs]);
        false ->
            Iv = al_car(Ivs),
            Vid = al_at(Iv, 0),
            S = al_at(Iv, 2),
            Loc = maps:get(Vid, LocMap, nil),
            case ((S >= 0) andalso
                (S < AePos) andalso
                (xa_air_ra_rep_kind(al_at(Iv, 1)) =:= val) andalso
                (not (Loc =:= nil orelse Loc =:= [])) andalso
                al_truthy(xa_air_ra_ranges_across_p(xa_air_ra_iv_ranges(Iv), AePos))) of
                true ->
                    xa_air_ra_ae_span_cands(
                        al_cdr(Ivs),
                        AePos,
                        LocMap,
                        al_put(Cands, Vid, true),
                        al_put(Locs, Vid, Loc)
                    );
                false -> xa_air_ra_ae_span_cands(al_cdr(Ivs), AePos, LocMap, Cands, Locs)
            end
    end.

%% Maps the live candidate vids `ks` to the set of their locations.
xa_air_ra_ae_live_locs(Ks, Locs, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> xa_air_ra_ae_live_locs(al_cdr(Ks), Locs, al_put(Acc, maps:get(al_car(Ks), Locs, nil), true))
    end.

%% Total MIR instruction count of `blks[i..n-1]`, sizing the fast scrub-plan step budget.
xa_air_ra_ae_count_insts(Blks, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_ra_ae_count_insts(
                Blks,
                al_wrap((I + 1)),
                N,
                al_wrap((Acc + al_wrap((1 + al_len(al_at(al_at(Blks, I), 4))))))
            )
    end.

%% Builds the `(ae-pos scrub-locs)` scrub plan for the fast allocator with exact forward liveness and catch-stack-aware
%% abnormal edge filtering (`cstk-in`), sharing one O(N) step budget across all exits.
xa_air_ra_build_scrub_plan_fast_cs(AeList, Blks, OrdRem, BlkSpans, Ivs, LocMap, Target, CstkIn, Steps, Budget, Acc) ->
    case (AeList =:= nil orelse AeList =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ae = al_car(AeList),
            AePos = al_nth(0, Ae),
            ResVids = al_nth(1, Ae),
            ClosingRid = al_nth(2, Ae),
            Ord1 = xa_air_ra_find_pos_blk_rest(OrdRem, BlkSpans, AePos),
            AeBid = case (Ord1 =:= nil orelse Ord1 =:= []) of
                true -> nil;
                false -> al_car(Ord1)
            end,
            Cl = xa_air_ra_ae_span_cands(Ivs, AePos, LocMap, #{}, #{}),
            Cands = al_at(Cl, 0),
            Pass = case ((AeBid =:= nil orelse AeBid =:= []) orelse (Steps > Budget) orelse (al_len(Cands) =:= 0)) of
                true -> nil;
                false ->
                    xa_air_ra_ae_live_pass(
                        Blks,
                        AeBid,
                        al_car(maps:get(AeBid, BlkSpans, nil)),
                        AePos,
                        Cands,
                        CstkIn,
                        Steps,
                        Budget
                    )
            end,
            LiveLocs = case (not (Pass =:= nil orelse Pass =:= [])) of
                true -> xa_air_ra_ae_live_locs(maps:keys(al_at(Pass, 0)), al_at(Cl, 1), #{});
                false -> case (al_len(Cands) =:= 0) of
                    true -> #{};
                    false -> xa_air_ra_live_across_ae_locs(Ivs, AePos, LocMap, #{})
                end
            end,
            Steps1 = case (not (Pass =:= nil orelse Pass =:= [])) of
                true -> al_at(Pass, 1);
                false -> case ((AeBid =:= nil orelse AeBid =:= []) orelse (al_len(Cands) =:= 0)) of
                    true -> Steps;
                    false -> al_wrap((Budget + 1))
                end
            end,
            ScrubLocs = xa_air_ra_scrub_locs_for_ae(Ivs, ClosingRid, ResVids, LiveLocs, LocMap, Target, #{}, nil),
            xa_air_ra_build_scrub_plan_fast_cs(
                al_cdr(AeList),
                Blks,
                case (Ord1 =:= nil orelse Ord1 =:= []) of
                    true -> OrdRem;
                    false -> Ord1
                end,
                BlkSpans,
                Ivs,
                LocMap,
                Target,
                CstkIn,
                Steps1,
                Budget,
                al_cons([AePos, ScrubLocs], Acc)
            )
    end.

%% Builds the `(ae-pos scrub-locs)` scrub plan for the fast allocator with one exact forward liveness pass per arena exit,
%% so cold/catch siblings laid out after an exit never suppress its scrubs. All passes share one step budget linear in the
%% function size (keeping the fallback allocator strictly O(N)); exits left once it runs out use the linear-span check.
xa_air_ra_build_scrub_plan_fast(AeList, Blks, OrdRem, BlkSpans, Ivs, LocMap, Target, Steps, Budget, Acc) ->
    xa_air_ra_build_scrub_plan_fast_cs(
        AeList,
        Blks,
        OrdRem,
        BlkSpans,
        Ivs,
        LocMap,
        Target,
        #{},
        Steps,
        Budget,
        Acc
    ).

%% Resolve edge-copies on all blocks using loc-map, tagging SIMD slots for class-safe cycle breaking
%% Re-tags raw stack slots belonging to `simd` vregs as `simd-slot` so parallel-copy resolution uses 16-byte temps.
xa_air_ra_parcopy_tag_loc(Vid, Loc, VrepM) ->
    case (al_truthy(xa_air_ra_raw_slot_p(Loc)) andalso (not (VrepM =:= nil orelse VrepM =:= []))) of
        true ->
            Rep = xa_air_ra_vrep_get(VrepM, Vid),
            case ((not (Rep =:= nil orelse Rep =:= [])) andalso (Rep =:= "simd")) of
                true -> ['simd-slot', al_nth(1, Loc)];
                false -> Loc
            end;
        false -> Loc
    end.

%% Maps `(dst-vid . src-vid)` edge-copy pairs into allocated physical locations with SIMD slot tagging.
xa_air_ra_map_ec_pairs(Pairs, LocMap, VrepM, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Pairs),
            Dvid = al_car(P),
            Svid = al_cdr(P),
            Dloc = maps:get(Dvid, LocMap, nil),
            Sloc = maps:get(Svid, LocMap, nil),
            case ((not (Dloc =:= nil orelse Dloc =:= [])) andalso (not (Sloc =:= nil orelse Sloc =:= []))) of
                true ->
                    xa_air_ra_map_ec_pairs(
                        al_cdr(Pairs),
                        LocMap,
                        VrepM,
                        al_cons(al_cons(xa_air_ra_parcopy_tag_loc(Dvid, Dloc, VrepM), xa_air_ra_parcopy_tag_loc(Svid, Sloc, VrepM)), Acc)
                    );
                false -> xa_air_ra_map_ec_pairs(al_cdr(Pairs), LocMap, VrepM, Acc)
            end
    end.

%% Resolves every outgoing SSA edge-copy list of one block into sequentialized move lists.
xa_air_ra_resolve_blk_ecs(Ecs, Bid, LocMap, VrepM, TmpReg, Acc) ->
    case (Ecs =:= nil orelse Ecs =:= []) of
        true -> Acc;
        false ->
            E = al_car(Ecs),
            Sbid = al_nth(0, E),
            LocPairs = xa_air_ra_map_ec_pairs(al_nth(1, E), LocMap, VrepM, nil),
            Movs = xa_air_ra_resolve_parcopy(LocPairs, TmpReg),
            xa_air_ra_resolve_blk_ecs(al_cdr(Ecs), Bid, LocMap, VrepM, TmpReg, al_cons([Bid, Sbid, Movs], Acc))
    end.

%% Resolves all CFG edge-copies across the function in RPO order using the target's reserved temp register.
xa_air_ra_resolve_all_parcopies(Ord, Blks, LocMap, VrepM, TmpReg, Acc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Bid = al_car(Ord),
            Blk = al_at(Blks, Bid),
            Acc1 = xa_air_ra_resolve_blk_ecs(al_at(Blk, 6), Bid, LocMap, VrepM, TmpReg, Acc),
            xa_air_ra_resolve_all_parcopies(al_cdr(Ord), Blks, LocMap, VrepM, TmpReg, Acc1)
    end.

%% Shifts every `gc-slot` index in `loc-map` up by `k` to make room for saved-root GC slots.
xa_air_ra_offset_gc_loc_only(Vregs, I, N, K, LocMap) ->
    case (I >= N) of
        true -> LocMap;
        false ->
            Vid = al_at(al_at(Vregs, I), 0),
            Loc = maps:get(Vid, LocMap, nil),
            case al_truthy(xa_air_ra_gc_slot_p(Loc)) of
                true ->
                    xa_air_ra_offset_gc_loc_only(
                        Vregs,
                        al_wrap((I + 1)),
                        N,
                        K,
                        al_put(LocMap, Vid, ['gc-slot', al_wrap((K + al_nth(1, Loc)))])
                    );
                false -> xa_air_ra_offset_gc_loc_only(Vregs, al_wrap((I + 1)), N, K, LocMap)
            end
    end.

%% Builds a sparse vreg-ID map containing only `"simd"` entries for fast edge-copy slot tagging.
xa_air_ra_build_simd_vrep_map(Vregs, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Vr = al_at(Vregs, I),
            Rep = al_at(Vr, 2),
            case (Rep =:= "simd") of
                true -> xa_air_ra_build_simd_vrep_map(Vregs, al_wrap((I + 1)), N, al_put(M, al_at(Vr, 0), Rep));
                false -> xa_air_ra_build_simd_vrep_map(Vregs, al_wrap((I + 1)), N, M)
            end
    end.

%% Returns true if any block in `ord` carries parallel edge copies requiring resolution.
xa_air_ra_has_any_ecs_p(Ord, Blks) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> nil;
        false -> case (not al_null(al_at(al_at(Blks, al_car(Ord)), 6))) of
            true -> true;
            false -> xa_air_ra_has_any_ecs_p(al_cdr(Ord), Blks)
        end
    end.

%% Indexes each vreg ID to its normalized rep string for SIMD slot tagging during edge-copy resolution.
xa_air_ra_build_vrep_map(Vregs, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Vr = al_at(Vregs, I),
            xa_air_ra_build_vrep_map(Vregs, al_wrap((I + 1)), N, al_put(M, al_at(Vr, 0), al_at(Vr, 2)))
    end.

%% Cold-safepoint positions strictly inside the linear span (s, e), for span-only (fast allocator) intervals.
xa_air_ra_span_csps_loop(V, K, E, Acc) ->
    case ((K >= al_len(V)) orelse (al_at(V, K) >= E)) of
        true -> lists:reverse(Acc);
        false -> xa_air_ra_span_csps_loop(V, al_wrap((K + 1)), E, al_cons(al_at(V, K), Acc))
    end.

%% Cold-safepoint positions an interval with only a linear span (s, e) may be live across.
xa_air_ra_span_csps(CspV, S, E) ->
    case (S < 0) of
        true -> nil;
        false -> xa_air_ra_span_csps_loop(CspV, xa_air_ra_vec_first_gt(CspV, S, 0, al_len(CspV)), E, nil)
    end.

%% Adds save entry `ent` under every cold-safepoint position of `ps` (`csp-m`: the cold-safepoint position set, or nil
%% when every position of `ps` is known to be one).
xa_air_ra_save_add(Ps, CspM, Ent, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false -> case ((CspM =:= nil orelse CspM =:= []) orelse maps:is_key(al_car(Ps), CspM)) of
            true -> xa_air_ra_save_add(
                al_cdr(Ps),
                CspM,
                Ent,
                al_put(M, al_car(Ps), al_cons(Ent, maps:get(al_car(Ps), M, nil)))
            );
            false -> xa_air_ra_save_add(al_cdr(Ps), CspM, Ent, M)
        end
    end.

%% Groups the intervals held in caller-saved registers (scratch or FP class) by the cold-safepoint positions they are
%% live across (hole-aware crossed positions, else the linear span, kept only inside a live range so a register shared
%% through lifetime holes is saved for the one vreg it holds there): `pos -> ((vid loc rk) ...)`. Span and compact
%% (`csp`) records draw their positions from `csp-v` itself; only an explicit crossed-position list needs the position
%% set `csp-m` of `csps`, built on first use (nil until then).
xa_air_ra_save_group(Ivs, Csps, CspM, CspV, LocMap, Target, M) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> M;
        false ->
            Iv = al_car(Ivs),
            Xp0 = xa_air_ra_iv_xp(Iv),
            Xp = case (Xp0 =:= crossed) of
                true -> nil;
                false -> Xp0
            end,
            Vid = al_at(Iv, 0),
            Loc = case (Xp =:= nil orelse Xp =:= []) of
                true -> nil;
                false -> maps:get(Vid, LocMap, nil)
            end,
            case (is_list(Loc) andalso
                (al_truthy(xa_air_ra_tgt_is_scratch_p(Target, Loc)) orelse
                    al_truthy(xa_air_ra_tgt_is_fp_p(Target, Loc)))) of
                true ->
                    ListP = ((not (Xp =:= span)) andalso (not (Xp =:= csp))),
                    Cm = case (al_truthy(ListP) andalso (CspM =:= nil orelse CspM =:= [])) of
                        true -> xa_air_ra_wl_set_loop(Csps, #{});
                        false -> CspM
                    end,
                    xa_air_ra_save_group(
                        al_cdr(Ivs),
                        Csps,
                        Cm,
                        CspV,
                        LocMap,
                        Target,
                        xa_air_ra_save_add(
                            xa_air_ra_ranges_keep_across(
                                case (Xp =:= span) of
                                    true -> xa_air_ra_span_csps(CspV, al_at(Iv, 2), al_at(Iv, 3));
                                    false -> case (Xp =:= csp) of
                                        true -> xa_air_ra_xq_csps(xa_air_ra_iv_ranges(Iv), CspV, nil);
                                        false -> Xp
                                    end
                                end,
                                xa_air_ra_iv_ranges(Iv),
                                nil
                            ),
                            case al_truthy(ListP) of
                                true -> Cm;
                                false -> nil
                            end,
                            [Vid, Loc, xa_air_ra_rep_kind(al_at(Iv, 1))],
                            M
                        )
                    );
                false -> xa_air_ra_save_group(al_cdr(Ivs), Csps, CspM, CspV, LocMap, Target, M)
            end
    end.

%% The positions of ascending `ps` lying strictly inside some range of `rs`, in order.
xa_air_ra_ranges_keep_across(Ps, Rs, Acc) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Rs =:= nil orelse Rs =:= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_cdr(al_car(Rs)) =< al_car(Ps)) of
            true -> xa_air_ra_ranges_keep_across(Ps, al_cdr(Rs), Acc);
            false -> case (al_car(al_car(Rs)) >= al_car(Ps)) of
                true -> xa_air_ra_ranges_keep_across(al_cdr(Ps), Rs, Acc);
                false -> xa_air_ra_ranges_keep_across(al_cdr(Ps), Rs, al_cons(al_car(Ps), Acc))
            end
        end
    end.

%% Assigns one position's save slots: `val` entries take GC save slots gc-base.., other scalars raw save slots
%% raw-base..; returns `(pairs kv kr)` with pairs `((loc save-loc rk) ...)`. A SIMD entry fails closed (SIMD values
%% never stay in registers across a cold safepoint).
xa_air_ra_save_assign(Ents, CountedP, GcBase, RawBase, Kv, Kr, Acc) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> [lists:reverse(Acc), Kv, Kr];
        false ->
            Ent = al_car(Ents),
            Loc = al_nth(1, Ent),
            Rk = al_nth(2, Ent),
            case ((Rk =:= val) andalso al_truthy(CountedP)) of
                true -> xa_air_ra_save_assign(
                    al_cdr(Ents),
                    CountedP,
                    GcBase,
                    RawBase,
                    al_wrap((Kv + 1)),
                    Kr,
                    al_cons([Loc, ['gc-slot', al_wrap((GcBase + Kv))], Rk], Acc)
                );
                false -> case (Rk =:= simd) of
                    true -> error(("air-ra: SIMD register live across a cold safepoint: " ++ Loc));
                    false -> xa_air_ra_save_assign(
                        al_cdr(Ents),
                        CountedP,
                        GcBase,
                        RawBase,
                        Kv,
                        al_wrap((Kr + 1)),
                        al_cons([Loc, ['raw-slot', al_wrap((RawBase + Kr))], Rk], Acc)
                    )
                end
            end
    end.

%% Builds the save plan over ascending cold-safepoint positions: `(plan k-gc k-raw)` with plan
%% `((pos (loc save-loc rk) ...) ...)` and the save slot counts (maximum over positions; slots are shared).
xa_air_ra_save_plan_loop(Poss, Grp, CountedP, GcBase, RawBase, Kg, Kr, Acc) ->
    case (Poss =:= nil orelse Poss =:= []) of
        true -> [lists:reverse(Acc), Kg, Kr];
        false ->
            Ents = maps:get(al_car(Poss), Grp, nil),
            case (Ents =:= nil orelse Ents =:= []) of
                true -> xa_air_ra_save_plan_loop(al_cdr(Poss), Grp, CountedP, GcBase, RawBase, Kg, Kr, Acc);
                false ->
                    R = xa_air_ra_save_assign(lists:reverse(Ents), CountedP, GcBase, RawBase, 0, 0, nil),
                    xa_air_ra_save_plan_loop(
                        al_cdr(Poss),
                        Grp,
                        CountedP,
                        GcBase,
                        RawBase,
                        xa_air_ra_max2(Kg, al_nth(1, R)),
                        xa_air_ra_max2(Kr, al_nth(2, R)),
                        al_cons(al_cons(al_car(Poss), al_nth(0, R)), Acc)
                    )
            end
    end.

%% Save plan of a finished allocation (`(plan k-gc k-raw)`, all empty without cold safepoints); `gc-base` is the
%% first free final GC slot index (after saved roots and GC spill slots), `raw-base` the first free raw slot.
xa_air_ra_build_save_plan(Csps, Ivs, LocMap, Target, CountedP, GcBase, RawBase) ->
    case (Csps =:= nil orelse Csps =:= []) of
        true -> [nil, 0, 0];
        false ->
            Grp = xa_air_ra_save_group(Ivs, Csps, nil, xa_air_list_to_vec(Csps), LocMap, Target, #{}),
            case (al_len(Grp) =:= 0) of
                true -> [nil, 0, 0];
                false -> xa_air_ra_save_plan_loop(Csps, Grp, CountedP, GcBase, RawBase, 0, 0, nil)
            end
    end.

%% Callee-saved registers of `regs` (canonical order kept) set in the linear scan's used-register mask.
xa_air_ra_filter_mask_used(Regs, IdxM, Mask, Acc) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            I = maps:get(al_car(Regs), IdxM, nil),
            xa_air_ra_filter_mask_used(
                al_cdr(Regs),
                IdxM,
                Mask,
                case ((not (I =:= nil orelse I =:= [])) andalso
                    (not ((Mask band al_wrap((1 bsl (I band 63)))) =:= 0))) of
                    true -> al_cons(al_car(Regs), Acc);
                    false -> Acc
                end
            )
    end.

%% Computes final GC/raw frame layout, shifts GC slots past saved roots, lowers constraints, and builds scrub/parcopy plans.
xa_air_ra_finalize_frame_and_res_opts(Mode, Mfn, Target, Order, Ivinfo, Ivs, LocMap, GcNext, RawNext, RawSizes, SkipParcopyP, NeedMovesP) ->
    xa_air_ra_finalize_frame_and_res_used(
        Mode,
        Mfn,
        Target,
        Order,
        Ivinfo,
        Ivs,
        LocMap,
        GcNext,
        RawNext,
        RawSizes,
        SkipParcopyP,
        NeedMovesP,
        nil
    ).

%% xa-air-ra-finalize-frame-and-res-opts with the linear scan's used-register mask `used-mask` (nil: derive the used
%% registers from `loc-map`).
xa_air_ra_finalize_frame_and_res_used(Mode, Mfn, Target, Order, Ivinfo, Ivs, LocMap, GcNext, RawNext, RawSizes, SkipParcopyP, NeedMovesP, UsedMask) ->
    xa_air_ra_finalize_frame_and_res_live(
        Mode,
        Mfn,
        Target,
        Order,
        Ivinfo,
        Ivs,
        LocMap,
        GcNext,
        RawNext,
        RawSizes,
        SkipParcopyP,
        NeedMovesP,
        UsedMask,
        nil
    ).

%% Frame finalizer with optional `live-in` table for exact post-`h.arena.exit` scrubbing in catch-bearing blocks.
xa_air_ra_finalize_frame_and_res_live(Mode, Mfn, Target, Order, Ivinfo, Ivs, LocMap, GcNext, RawNext, RawSizes, SkipParcopyP, NeedMovesP, UsedMask, LiveIn) ->
    Vregs = al_at(Mfn, 2),
    Nv = al_len(Vregs),
    Blks = al_at(Mfn, 3),
    HasCatch = (not al_null(al_at(Mfn, 5))),
    HasSp = case (not al_null(al_at(Mfn, 4))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not al_null(xa_air_ra_ivinfo_safepoints(Ivinfo))) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case HasCatch of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> (GcNext > 0) end
            end
    end,
    UsedM = case (al_truthy(HasCatch) orelse is_number(UsedMask)) of
        true -> nil;
        false -> xa_air_ra_collect_used_regs_map(Vregs, 0, Nv, LocMap, #{})
    end,
    IdxM = xa_air_ra_tgt_reg_idx_map(Target),
    SavedRootNames = case al_truthy(HasCatch) of
        true -> xa_air_ra_tgt_root(Target);
        false -> case is_number(UsedMask) of
            true -> xa_air_ra_filter_mask_used(xa_air_ra_tgt_root(Target), IdxM, UsedMask, nil);
            false -> xa_air_ra_filter_ordered_used(xa_air_ra_tgt_root(Target), UsedM, nil)
        end
    end,
    SavedRawsave = case al_truthy(HasCatch) of
        true -> xa_air_ra_tgt_rawsave(Target);
        false -> case is_number(UsedMask) of
            true -> xa_air_ra_filter_mask_used(xa_air_ra_tgt_rawsave(Target), IdxM, UsedMask, nil);
            false -> xa_air_ra_filter_ordered_used(xa_air_ra_tgt_rawsave(Target), UsedM, nil)
        end
    end,
    SavedFpsave = case al_truthy(HasCatch) of
        true -> xa_air_ra_tgt_fpsave(Target);
        false -> case is_number(UsedMask) of
            true -> xa_air_ra_filter_mask_used(xa_air_ra_tgt_fpsave(Target), IdxM, UsedMask, nil);
            false -> xa_air_ra_filter_ordered_used(xa_air_ra_tgt_fpsave(Target), UsedM, nil)
        end
    end,
    KRoots = xa_list_len(SavedRootNames),
    CountedP = (not (HasSp =:= nil orelse HasSp =:= [])),
    KShift = case al_truthy(CountedP) of
        true -> KRoots;
        false -> 0
    end,
    Splan = xa_air_ra_build_save_plan(
        xa_air_ra_ivinfo_csps(Ivinfo),
        Ivs,
        LocMap,
        Target,
        CountedP,
        al_wrap((KShift + GcNext)),
        RawNext
    ),
    _SplanOk = case ((not al_truthy(CountedP)) andalso (al_nth(1, Splan) > 0)) of
        true -> error("air-ra: cold-safepoint GC save slots need a counted frame");
        false -> nil
    end,
    GcNextS = al_wrap((GcNext + al_nth(1, Splan))),
    RawNextS = al_wrap((RawNext + al_nth(2, Splan))),
    LocPair = case al_truthy(NeedMovesP) of
        true -> xa_air_ra_offset_gc_loc_map(Vregs, 0, Nv, KShift, LocMap, #{}, nil);
        false ->
            [case ((KShift > 0) andalso (GcNext > 0)) of
    true -> xa_air_ra_offset_gc_loc_only(Vregs, 0, Nv, KShift, LocMap);
    false -> LocMap
end]
    end,
    FinalLocMap = al_car(LocPair),
    FinalLocVec = al_cdr(LocPair),
    Align = xa_air_ra_tgt_stack_align(Target),
    NGcRaw = case al_truthy(CountedP) of
        true -> al_wrap((KRoots + GcNextS));
        false -> 0
    end,
    NGcSlots = case (al_truthy(CountedP) andalso (Align =:= 16) andalso (al_mod(al_wrap((1 + NGcRaw)), 2) =:= 1)) of
        true -> al_wrap((NGcRaw + 1));
        false -> NGcRaw
    end,
    SavedRoots = case al_truthy(CountedP) of
        true -> xa_air_ra_mk_saved_root_slots(SavedRootNames, 0, nil);
        false -> SavedRootNames
    end,
    Rlay = xa_air_ra_raw_layout_stats(0, RawNextS, RawSizes, 0, 0),
    N16 = al_car(Rlay),
    N8 = al_cdr(Rlay),
    EffAlign = case (N16 > 0) of
        true -> xa_air_ra_max2(16, Align);
        false -> Align
    end,
    SpillRawBytes = al_wrap((al_wrap((16 * N16)) + al_wrap((8 * N8)))),
    SaveRawBytes = al_wrap((8 * al_wrap((case al_truthy(CountedP) of
    true -> 0;
    false -> KRoots
end + al_wrap((xa_list_len(SavedRawsave) + xa_list_len(SavedFpsave))))))),
    RawBytes = xa_air_ra_align_up(al_wrap((SpillRawBytes + SaveRawBytes)), EffAlign),
    HdrGcBytes = case al_truthy(CountedP) of
        true -> al_wrap((8 * al_wrap((1 + NGcSlots))));
        false -> 0
    end,
    TotalFrameBytes = xa_air_ra_align_up(al_wrap((HdrGcBytes + RawBytes)), EffAlign),
    FlagRanges = xa_air_ra_ivinfo_flag_ranges(Ivinfo),
    BlkSpans = xa_air_ra_ivinfo_blk_spans(Ivinfo),
    Moves = case al_truthy(NeedMovesP) of
        true -> xa_air_ra_lower_constraints_blks(Blks, Order, BlkSpans, FinalLocMap, FlagRanges, nil);
        false -> nil
    end,
    AeList = xa_air_ra_ivinfo_arena_exits(Ivinfo),
    ScrubPlan = case (AeList =:= nil orelse AeList =:= []) of
        true -> nil;
        false -> case (Mode =:= fast) of
            true -> CstkIn = case al_truthy(xa_air_ra_ae_any_abn_p(AeList, Blks, Order, BlkSpans)) of
                true -> al_nth(3, xa_air_ra_arena_cfg_probe(Blks));
                false -> #{}
            end,
            xa_air_ra_build_scrub_plan_fast_cs(
                AeList,
                Blks,
                Order,
                BlkSpans,
                Ivs,
                FinalLocMap,
                Target,
                CstkIn,
                0,
                al_wrap((4096 + al_wrap((64 * xa_air_ra_ae_count_insts(Blks, 0, al_len(Blks), 0))))),
                nil
            );
            false -> case ((not (LiveIn =:= nil orelse LiveIn =:= [])) andalso
                al_truthy(xa_air_ra_ae_any_abn_p(AeList, Blks, Order, BlkSpans))) of
                true -> xa_air_ra_build_scrub_plan_abn(
                    AeList,
                    Blks,
                    Order,
                    BlkSpans,
                    Ivs,
                    FinalLocMap,
                    Target,
                    LiveIn,
                    al_nth(3, xa_air_ra_arena_cfg_probe(Blks)),
                    xa_air_ra_build_vrep_map(Vregs, 0, Nv, #{}),
                    nil
                );
                false -> xa_air_ra_build_scrub_plan(AeList, Ivs, FinalLocMap, Target, nil)
            end
        end
    end,
    Parcopies = case (al_truthy(SkipParcopyP) orelse (not al_truthy(xa_air_ra_has_any_ecs_p(Order, Blks)))) of
        true -> nil;
        false ->
            Resv = xa_air_ra_tgt_reserved(Target),
            TmpReg = case (Resv =:= nil orelse Resv =:= []) of
                true -> "r11";
                false -> al_car(Resv)
            end,
            VrepM = xa_air_ra_build_simd_vrep_map(Vregs, 0, Nv, #{}),
            xa_air_ra_resolve_all_parcopies(Order, Blks, FinalLocMap, VrepM, TmpReg, nil)
    end,
    al_vec([
        'ra-result',
        Mode,
        xa_air_ra_tgt_name(Target),
        FinalLocMap,
        FinalLocVec,
        CountedP,
        NGcSlots,
        SavedRoots,
        SavedRawsave,
        SavedFpsave,
        RawBytes,
        TotalFrameBytes,
        ScrubPlan,
        Parcopies,
        Moves,
        Order,
        Ivinfo,
        al_nth(0, Splan)
    ]).

%% Accumulates 16-byte-aligned stack offsets for constant-sized `l.alloca` instructions in one AIR block.
xa_air_ra_scan_allocas_insts(Insts, I, N, Tot, OffsM) ->
    case (I >= N) of
        true -> al_cons(Tot, OffsM);
        false ->
            Inst = xa_air_v_inst_at(Insts, I),
            Opstr = al_str(xa_air_inst_op(Inst)),
            case (Opstr =:= "l.alloca") of
                true ->
                    Dsts = xa_air_inst_dsts(Inst),
                    Args = xa_air_inst_args(Inst),
                    D0 = case (is_list(Dsts) andalso Dsts =/= []) of
                        true -> xa_air_v_dst_name(al_car(Dsts));
                        false -> nil
                    end,
                    A0 = case (is_list(Args) andalso Args =/= []) of
                        true -> al_car(Args);
                        false -> nil
                    end,
                    Sz = case ((not (A0 =:= nil orelse A0 =:= [])) andalso (xa_air_v_op_tag(A0) =:= 'imm-i')) of
                        true -> xa_air_v_op_arg1(A0);
                        false -> 0
                    end,
                    Asz = case (Sz > 0) of
                        true -> xa_air_ra_align_up(Sz, 16);
                        false -> 0
                    end,
                    case ((not (D0 =:= nil orelse D0 =:= [])) andalso (Asz > 0)) of
                        true ->
                            xa_air_ra_scan_allocas_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                al_wrap((Tot + Asz)),
                                al_put(OffsM, D0, Tot)
                            );
                        false -> xa_air_ra_scan_allocas_insts(Insts, al_wrap((I + 1)), N, Tot, OffsM)
                    end;
                false -> xa_air_ra_scan_allocas_insts(Insts, al_wrap((I + 1)), N, Tot, OffsM)
            end
    end.

%% Scans all AIR blocks to compute total static `l.alloca` bytes and per-destination stack offsets.
xa_air_ra_scan_allocas_blks(Blocks, B, Nb, Tot, OffsM) ->
    case (B >= Nb) of
        true -> al_cons(Tot, OffsM);
        false ->
            Blk = xa_air_v_blk_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Res = xa_air_ra_scan_allocas_insts(Insts, 0, xa_air_v_ninsts(Insts), Tot, OffsM),
            xa_air_ra_scan_allocas_blks(Blocks, al_wrap((B + 1)), Nb, al_car(Res), al_cdr(Res))
    end.

%% Entry point computing `(total-bytes . dst-offset-map)` for fixed-size `l.alloca` buffers in an AIR function.
xa_air_ra_scan_allocas(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    xa_air_ra_scan_allocas_blks(Blocks, 0, xa_air_v_nblks(Blocks), 0, #{}).

%% Detects trivial single-block functions (no edges, edge copies, or catch) that can bypass RPO and liveness.
xa_air_ra_single_blk_p(Mfn) ->
    Blks = al_at(Mfn, 3),
    case (not (al_len(Blks) =:= 1)) of
        true -> nil;
        false ->
            Blk0 = al_at(Blks, 0),
            (al_null(al_at(Blk0, 5)) andalso
                al_null(al_at(Blk0, 6)) andalso
                al_null(al_at(Mfn, 5)) andalso
                (not al_truthy(al_at(Blk0, 7))))
    end.

%% Returns true if a call has any overflow/unfixed use operand requiring backend staging slots.
xa_air_ra_uses_has_unfixed_p(Uses) ->
    case (Uses =:= nil orelse Uses =:= []) of
        true -> nil;
        false ->
            Con = al_at(al_car(Uses), 2),
            case ((is_list(Con) andalso Con =/= []) andalso (al_car(Con) =:= fixed)) of
                true -> xa_air_ra_uses_has_unfixed_p(al_cdr(Uses));
                false -> true
            end
    end.

%% Checks whether any instruction in a block may need backend staging slots (which prevents unlocking root regs for raw ints).
xa_air_ra_insts_may_stage_p(Minsts, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Mi = al_at(Minsts, I),
            Op = al_at(Mi, 0),
            Fl = al_at(Mi, 4),
            case ((Op =:= "tailcall.clo") orelse
                ((Op =:= "tailcall.rt") andalso
                    ((not ((Fl band 1) =:= 0)) orelse al_truthy(xa_air_ra_uses_has_unfixed_p(al_at(Mi, 1))))) orelse
                ((Op =:= "trap") andalso (not ((Fl band 1) =:= 0))) orelse
                (Op =:= "call.clo") orelse
                ((Op =:= "call.rt") andalso al_truthy(xa_air_ra_uses_has_unfixed_p(al_at(Mi, 1)))) orelse
                (Op =:= "h.mv.call") orelse
                (Op =:= "h.arena.exit") orelse
                (Op =:= "h.clo.new") orelse
                (Op =:= "l.alloc") orelse
                (Op =:= "l.alloc.fill")) of
                true -> true;
                false -> xa_air_ra_insts_may_stage_p(Minsts, al_wrap((I + 1)), N)
            end
    end.

%% Scans all MIR blocks to detect whether any instruction requires backend argument/call staging.
xa_air_ra_blks_may_stage_p(Blks, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Minsts = al_at(al_at(Blks, I), 4),
            case al_truthy(xa_air_ra_insts_may_stage_p(Minsts, 0, al_len(Minsts))) of
                true -> true;
                false -> xa_air_ra_blks_may_stage_p(Blks, al_wrap((I + 1)), N)
            end
    end.

%% Returns true if the MIR function contains ops that may stage through root-reserved areas.
xa_air_ra_mfn_may_stage_p(Mfn) ->
    Blks = al_at(Mfn, 3),
    xa_air_ra_blks_may_stage_p(Blks, 0, al_len(Blks)).

%% True when no vreg used by minsts[i..n) is live into the block (each use reads a value defined earlier in it).
xa_air_ra_minsts_no_live_in_p(Minsts, I, N, Defs) ->
    case (I >= N) of
        true -> true;
        false ->
            Mi = al_at(Minsts, I),
            case al_truthy(xa_air_ra_opnds_defined_p(al_at(Mi, 1), Defs)) of
                true ->
                    xa_air_ra_minsts_no_live_in_p(
                        Minsts,
                        al_wrap((I + 1)),
                        N,
                        xa_air_ra_opnds_add_defs(al_at(Mi, 2), Defs)
                    );
                false -> nil
            end
    end.

%% True when every operand's vreg is in the `defs` set.
xa_air_ra_opnds_defined_p(Opnds, Defs) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> true;
        false -> case maps:is_key(al_at(al_car(Opnds), 1), Defs) of
            true -> xa_air_ra_opnds_defined_p(al_cdr(Opnds), Defs);
            false -> nil
        end
    end.

%% Adds every operand's vreg to the `defs` set.
xa_air_ra_opnds_add_defs(Opnds, Defs) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> Defs;
        false -> xa_air_ra_opnds_add_defs(al_cdr(Opnds), al_put(Defs, al_at(al_car(Opnds), 1), true))
    end.

%% A non-entry, non-handler cold block with no successors, parameters or live-in vregs (an error exit such as a
%% never-returning runtime call then `ret nil`, or a bare `trap`): moving it to the end lengthens no live interval.
xa_air_ra_sinkable_exit_p(Blk, Bid, ColdV) ->
    case (not (Bid =:= 0)) of
        true ->
            case al_null(al_at(Blk, 5)) of
                true ->
                    case al_null(al_at(Blk, 3)) of
                        true ->
                            case (not al_truthy(al_at(Blk, 7))) of
                                true ->
                                    case al_truthy(al_at(ColdV, Bid)) of
                                        true ->
                                            begin
                                                Minsts = al_at(Blk, 4),
                                                xa_air_ra_minsts_no_live_in_p(Minsts, 0, al_len(Minsts), #{})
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

%% Stable partition of a block order into the kept blocks followed by the sinkable exit blocks.
xa_air_ra_sink_exits_loop(Ord, Blks, ColdV, Keep, Sink) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true ->
            case (Sink =:= nil orelse Sink =:= []) of
                true -> lists:reverse(Keep);
                false -> xa_append_fast(lists:reverse(Keep), lists:reverse(Sink))
            end;
        false ->
            Bid = al_car(Ord),
            case al_truthy(xa_air_ra_sinkable_exit_p(al_at(Blks, Bid), Bid, ColdV)) of
                true -> xa_air_ra_sink_exits_loop(al_cdr(Ord), Blks, ColdV, Keep, al_cons(Bid, Sink));
                false -> xa_air_ra_sink_exits_loop(al_cdr(Ord), Blks, ColdV, al_cons(Bid, Keep), Sink)
            end
    end.

%% RA/emission block order: reverse postorder with use-free cold exits last (their calls leave hot intervals) and cold
%% traps reading live values right after their only predecessor (e.g. a failed parameter guard ends its live range).
xa_air_ra_lin_order(Mfn) ->
    Blks = al_at(Mfn, 3),
    ColdV = xa_air_ra_rpo_cold_vec_loop(Blks, 0, al_len(Blks), nil),
    Ord0 = xa_air_ra_sink_exits_loop(xa_air_ra_rpo_order_cv(Mfn, ColdV), Blks, ColdV, nil, nil),
    Cands = xa_air_ra_trap_cands(Ord0, Blks, ColdV, nil),
    case (Cands =:= nil orelse Cands =:= []) of
        true -> Ord0;
        false ->
            Nb = al_len(Blks),
            Want = xa_air_ra_liv_wl_init(Cands, Nb),
            Preds = xa_air_ra_unique_preds_loop(Blks, 0, Nb, Want, #{}),
            E0 = xa_air_ra_bset_new(Nb),
            Hm = xa_air_ra_trap_hoist_map(Ord0, Blks, Want, Preds, ColdV, E0, E0, #{}, 0),
            case (al_at(Hm, 0) =:= 0) of
                true -> Ord0;
                false -> xa_air_ra_hoist_traps_loop(Ord0, al_at(Hm, 1), al_at(Hm, 2), al_at(Hm, 3), nil)
            end
    end.

%% Maps each block id of the block set `want` (xa-air-ra-bset-new) to its only predecessor, or -1 when it has several
%% (from every block's successor list).
xa_air_ra_unique_preds_loop(Blks, I, N, Want, M) ->
    case (I >= N) of
        true -> M;
        false ->
            xa_air_ra_unique_preds_loop(
                Blks,
                al_wrap((I + 1)),
                N,
                Want,
                xa_air_ra_unique_preds_succs(al_at(al_at(Blks, I), 5), I, N, Want, M)
            )
    end.

%% Records predecessor `p` for each successor in `succs` that is a block id below `n` in the block set `want` (a second
%% distinct predecessor turns the entry into -1).
xa_air_ra_unique_preds_succs(Succs, P, N, Want, M) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> M;
        false ->
            S = al_car(Succs),
            case (not ((S >= 0) andalso (S < N) andalso al_truthy(xa_air_ra_bset_has(Want, S)))) of
                true -> xa_air_ra_unique_preds_succs(al_cdr(Succs), P, N, Want, M);
                false ->
                    Cur = maps:get(S, M, nil),
                    xa_air_ra_unique_preds_succs(
                        al_cdr(Succs),
                        P,
                        N,
                        Want,
                        case (Cur =:= nil orelse Cur =:= []) of
                            true -> al_put(M, S, P);
                            false -> case (Cur =:= P) of
                                true -> M;
                                false -> al_put(M, S, -1)
                            end
                        end
                    )
            end
    end.

%% The blocks of `ord` passing the predecessor-independent tests of xa-air-ra-hoistable-trap-p (cold `trap` exits
%% without successors, parameters or handler role), consed onto `acc`.
xa_air_ra_trap_cands(Ord, Blks, ColdV, Acc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> Acc;
        false ->
            Bid = al_car(Ord),
            Blk = al_at(Blks, Bid),
            Minsts = al_at(Blk, 4),
            Nm = al_len(Minsts),
            xa_air_ra_trap_cands(
                al_cdr(Ord),
                Blks,
                ColdV,
                case ((not (Bid =:= 0)) andalso
                    (Nm > 0) andalso
                    al_truthy(al_at(ColdV, Bid)) andalso
                    al_null(al_at(Blk, 5)) andalso
                    al_null(al_at(Blk, 3)) andalso
                    (not al_truthy(al_at(Blk, 7))) andalso
                    (al_at(al_at(Minsts, al_wrap((Nm - 1))), 0) =:= "trap")) of
                    true -> al_cons(Bid, Acc);
                    false -> Acc
                end
            )
    end.

%% A cold `trap` exit reading live-in values, with one predecessor, no successors, parameters or handler role, and
%% no call/safepoint/arena/catch op (flags 243): moving it after its predecessor makes no interval cross a call.
xa_air_ra_hoistable_trap_p(Blk, Bid, Preds, ColdV) ->
    Minsts = al_at(Blk, 4),
    Nm = al_len(Minsts),
    Tm = case (Nm > 0) of
        true -> al_at(Minsts, al_wrap((Nm - 1)));
        false -> nil
    end,
    P = maps:get(Bid, Preds, nil),
    case (not (Bid =:= 0)) of
        true ->
            case (not (Tm =:= nil orelse Tm =:= [])) of
                true ->
                    case (al_at(Tm, 0) =:= "trap") of
                        true ->
                            case al_null(al_at(Blk, 5)) of
                                true ->
                                    case al_null(al_at(Blk, 3)) of
                                        true ->
                                            case (not al_truthy(al_at(Blk, 7))) of
                                                true ->
                                                    case al_truthy(al_at(ColdV, Bid)) of
                                                        true ->
                                                            (is_number(P) andalso
                                                                (P >= 0) andalso
                                                                (not al_truthy(xa_air_ra_minsts_flag_p(Minsts, 0, Nm, 243))) andalso
                                                                (not al_truthy(xa_air_ra_minsts_no_live_in_p(Minsts, 0, Nm, #{}))));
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

%% True when some MIR instruction in minsts[i..n) has a bit of `mask` set in its flags.
xa_air_ra_minsts_flag_p(Minsts, I, N, Mask) ->
    case (I >= N) of
        true -> nil;
        false -> case (not ((al_at(al_at(Minsts, I), 4) band Mask) =:= 0)) of
            true -> true;
            false -> xa_air_ra_minsts_flag_p(Minsts, al_wrap((I + 1)), N, Mask)
        end
    end.

%% Hoisted trap blocks of `ord` as `(vec k hs ps pm)`: their count `k`, their block set `hs`, the block set `ps` of the
%% predecessors to place traps right after and, per such predecessor, the traps (`pm`); only the candidate blocks of the
%% block set `want` (xa-air-ra-trap-cands) can pass xa-air-ra-hoistable-trap-p.
xa_air_ra_trap_hoist_map(Ord, Blks, Want, Preds, ColdV, Hs, Ps, Pm, K) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> al_vec([K, Hs, Ps, Pm]);
        false ->
            Bid = al_car(Ord),
            case (al_truthy(xa_air_ra_bset_has(Want, Bid)) andalso
                al_truthy(xa_air_ra_hoistable_trap_p(al_at(Blks, Bid), Bid, Preds, ColdV))) of
                true ->
                    P = maps:get(Bid, Preds, nil),
                    xa_air_ra_trap_hoist_map(
                        al_cdr(Ord),
                        Blks,
                        Want,
                        Preds,
                        ColdV,
                        xa_air_ra_bset_add(Hs, Bid),
                        case al_truthy(xa_air_ra_bset_has(Ps, P)) of
                            true -> Ps;
                            false -> xa_air_ra_bset_add(Ps, P)
                        end,
                        al_put(Pm, P, al_cons(Bid, maps:get(P, Pm, nil))),
                        al_wrap((K + 1))
                    );
                false -> xa_air_ra_trap_hoist_map(al_cdr(Ord), Blks, Want, Preds, ColdV, Hs, Ps, Pm, K)
            end
    end.

%% Rebuilds the block order without the hoisted traps (block set `hs`), placing each predecessor's traps (`pm`, keyed
%% by the block set `ps`) right after it.
xa_air_ra_hoist_traps_loop(Ord, Hs, Ps, Pm, Acc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Bid = al_car(Ord),
            case al_truthy(xa_air_ra_bset_has(Hs, Bid)) of
                true -> xa_air_ra_hoist_traps_loop(al_cdr(Ord), Hs, Ps, Pm, Acc);
                false ->
                    Hl = case al_truthy(xa_air_ra_bset_has(Ps, Bid)) of
                        true -> maps:get(Bid, Pm, nil);
                        false -> nil
                    end,
                    xa_air_ra_hoist_traps_loop(
                        al_cdr(Ord),
                        Hs,
                        Ps,
                        Pm,
                        case (Hl =:= nil orelse Hl =:= []) of
                            true -> al_cons(Bid, Acc);
                            false -> xa_append_fast(Hl, al_cons(Bid, Acc))
                        end
                    )
            end
    end.

%% Main full linear-scan register allocator: runs RPO, liveness (with fast-mode DoS fallback), intervals, allocation, and frame finalization.
xa_air_ra_allocate_opts(Mfn, Target, NeedMovesP) ->
    case al_truthy(xa_air_ra_single_blk_p(Mfn)) of
        true ->
            Order = [0],
            EmptyV = xa_air_list_to_vec([nil]),
            Ivinfo = xa_air_ra_build_intervals_tgt(Mfn, Order, EmptyV, EmptyV, true, Target),
            Ivs = xa_air_ra_prefer_entry_params(xa_air_ra_ivinfo_ivs(Ivinfo), Mfn, Target),
            SortedIvs = xa_air_ra_sort(Ivs, 'iv-start'),
            ClobMap = xa_air_ra_clob_map_with_soft(xa_air_ra_ivinfo_clob_map(Ivinfo), xa_air_ra_ivinfo_soft(Ivinfo)),
            AllowGcP = xa_air_ra_allow_gc_spill_p(Mfn, nil, xa_air_ra_ivinfo_safepoints(Ivinfo)),
            AllowRawRootP = ((not al_truthy(AllowGcP)) andalso (not al_truthy(xa_air_ra_mfn_may_stage_p(Mfn)))),
            St = xa_air_ra_ls_run(
                SortedIvs,
                xa_air_ra_lx_context(Target, ClobMap, AllowGcP, AllowRawRootP, true, nil, SortedIvs),
                Target,
                nil
            ),
            Homes = xa_air_ra_lx_spill_homes_opt(St, AllowGcP, (not (xa_air_ra_tgt_name(Target) =:= "aarch64"))),
            xa_air_ra_finalize_frame_and_res_used(
                full,
                Mfn,
                Target,
                Order,
                Ivinfo,
                Ivs,
                al_at(Homes, 0),
                al_at(Homes, 1),
                al_at(Homes, 2),
                al_at(Homes, 3),
                true,
                NeedMovesP,
                al_at(St, 4)
            );
        false ->
            Order_1 = xa_air_ra_lin_order(Mfn),
            Liv = xa_air_ra_liveness(Mfn, Order_1, 0),
            case (not al_null(al_nth(3, Liv))) of
                true -> xa_air_ra_allocate_fast_opts(Mfn, Target, NeedMovesP);
                false ->
                    LiveIn = al_nth(0, Liv),
                    LiveOut = al_nth(1, Liv),
                    HasArenaP = case (xa_list_len(Liv) > 4) of
                        true -> al_nth(4, Liv);
                        false -> true
                    end,
                    Ivinfo_1 = xa_air_ra_build_intervals_tgt_opt(Mfn, Order_1, LiveIn, LiveOut, nil, Target, HasArenaP),
                    Ivs_1 = xa_air_ra_prefer_entry_params(xa_air_ra_ivinfo_ivs(Ivinfo_1), Mfn, Target),
                    SortedIvs_1 = xa_air_ra_sort(Ivs_1, 'iv-start'),
                    ClobMap_1 = xa_air_ra_clob_map_with_soft(xa_air_ra_ivinfo_clob_map(Ivinfo_1), xa_air_ra_ivinfo_soft(Ivinfo_1)),
                    AllowGcP_1 = xa_air_ra_allow_gc_spill_p(Mfn, true, xa_air_ra_ivinfo_safepoints(Ivinfo_1)),
                    AllowRawRootP_1 = ((not al_truthy(AllowGcP_1)) andalso (not al_truthy(xa_air_ra_mfn_may_stage_p(Mfn)))),
                    St_1 = xa_air_ra_ls_run(
                        SortedIvs_1,
                        xa_air_ra_lx_loop_cx(
                            xa_air_ra_lx_context(
                                Target,
                                ClobMap_1,
                                AllowGcP_1,
                                AllowRawRootP_1,
                                true,
                                xa_air_ra_lx_raw_pressure(
                                    SortedIvs_1,
                                    Target,
                                    AllowRawRootP_1,
                                    Order_1,
                                    al_at(Mfn, 3),
                                    xa_air_ra_ivinfo_blk_spans(Ivinfo_1)
                                ),
                                SortedIvs_1
                            ),
                            Target,
                            Order_1,
                            al_at(Mfn, 3),
                            xa_air_ra_ivinfo_blk_spans(Ivinfo_1),
                            al_len(al_at(Mfn, 2)),
                            SortedIvs_1
                        ),
                        Target,
                        al_vec([lazy, Order_1, al_at(Mfn, 3), al_at(Mfn, 2)])
                    ),
                    Homes_1 = xa_air_ra_lx_spill_homes_opt(St_1, AllowGcP_1, (not (xa_air_ra_tgt_name(Target) =:= "aarch64"))),
                    xa_air_ra_finalize_frame_and_res_live(
                        full,
                        Mfn,
                        Target,
                        Order_1,
                        Ivinfo_1,
                        Ivs_1,
                        al_at(Homes_1, 0),
                        al_at(Homes_1, 1),
                        al_at(Homes_1, 2),
                        al_at(Homes_1, 3),
                        nil,
                        NeedMovesP,
                        al_at(St_1, 4),
                        LiveIn
                    )
            end
    end.

%% Full linear-scan register allocator entry point with move-list generation enabled.
xa_air_ra_allocate(Mfn, Target) ->
    xa_air_ra_allocate_opts(Mfn, Target, true).

%% True when an `h.const` operand is a cheap immutable constant one instruction materializes on `tname`: nil, a small
%% fixnum (imm32 on x86-64, movz/movn on AArch64), or on x86-64 a 1-insn RIP-relative global (`imm-t`, `imm-sym`, `""`).
xa_air_ra_remat_imm_p(A, Tname) ->
    case (not (is_list(A) andalso A =/= [])) of
        true -> nil;
        false -> case (al_car(A) =:= 'imm-nil') of
            true -> true;
            false -> case ((Tname =:= "x86-64") andalso
                ((al_car(A) =:= 'imm-t') orelse
                    (al_car(A) =:= 'imm-sym') orelse
                    ((al_car(A) =:= 'imm-str') andalso
                        al_pairp(al_cdr(A)) andalso
                        is_list(al_nth(1, A)) andalso
                        (al_len(al_nth(1, A)) =:= 0)))) of
                true -> true;
                false -> case ((al_car(A) =:= 'imm-i') andalso al_pairp(al_cdr(A)) andalso is_number(al_nth(1, A))) of
                    true -> N = al_nth(1, A),
                    case (Tname =:= "x86-64") of
                        true -> ((N >= -268435456) andalso (N < 268435456));
                        false -> ((N >= -8192) andalso (N < 8192))
                    end;
                    false -> nil
                end
            end
        end
    end.

%% True when adjacent x86-64 AIR-L instructions `ins` and `ins2` form a fusible `l.mul`+`l.umulh`/`l.mulh` pair.
% local
xa_air_ra_remat_mul_pair_p(Op, Args, Ins2) ->
    Op2 = al_str(xa_air_inst_op(Ins2)),
    A2 = xa_air_inst_args(Ins2),
    ((((Op =:= "l.mul") andalso ((Op2 =:= "l.umulh") orelse (Op2 =:= "l.mulh"))) orelse
            (((Op =:= "l.umulh") orelse (Op =:= "l.mulh")) andalso (Op2 =:= "l.mul"))) andalso
        (is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        (is_list(A2) andalso A2 =/= []) andalso
        al_pairp(al_cdr(A2)) andalso
        (((al_car(Args) =:= al_car(A2)) andalso (al_nth(1, Args) =:= al_nth(1, A2))) orelse
            ((al_car(Args) =:= al_nth(1, A2)) andalso (al_nth(1, Args) =:= al_car(A2))))).

%% Scans one block for rematerializable constant definitions (`name -> inst`) and for names that must stay
%% unsplit (referenced by a fact, pinned `h.refine`, fusible x86-64 `l.mul`+`l.umulh`/`l.mulh` pair, or defined twice).
% -spec xa_air_ra_remat_scan_insts(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_ra_remat_scan_insts(Insts, I, N, Tname, Defs, Bad) ->
    case (I >= N) of
        true -> [Defs, Bad];
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Dsts = xa_air_inst_dsts(Ins),
            Args = xa_air_inst_args(Ins),
            Pinned = case (Op =:= "h.refine") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (Tname =:= "x86-64") of
                        true ->
                            case (al_wrap((I + 1)) < N) of
                                true ->
                                    xa_air_ra_remat_mul_pair_p(Op, Args, al_at(Insts, al_wrap((I + 1))));
                                false -> nil
                            end;
                        false -> nil
                    end
            end,
            Bad1 = xa_air_ra_remat_mark_bad(
                xa_air_ra_remat_fact_vars(xa_air_inst_facts(Ins), nil),
                case al_truthy(Pinned) of
                    true -> xa_air_ra_remat_arg_vars(Args, nil);
                    false -> nil
                end,
                Bad
            ),
            Cand = case case (Op =:= "h.const") of
                true ->
                    case (is_list(Dsts) andalso Dsts =/= []) of
                        true ->
                            case al_null(al_cdr(Dsts)) of
                                true ->
                                    case (al_str(al_nth(1, al_car(Dsts))) =:= "val") of
                                        true ->
                                            case (is_list(Args) andalso Args =/= []) of
                                                true ->
                                                    case al_null(al_cdr(Args)) of
                                                        true ->
                                                            xa_air_ra_remat_imm_p(al_car(Args), Tname);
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
            end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_air_ra_remat_f64_p(Op, Dsts, Args, Tname) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xa_air_ra_remat_i64_p(Op, Dsts, Args, Tname)
                    end
            end,
            Dn = case al_truthy(Cand) of
                true -> al_nth(0, al_car(Dsts));
                false -> nil
            end,
            xa_air_ra_remat_scan_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Tname,
                case (al_truthy(Cand) andalso (not maps:is_key(Dn, Defs))) of
                    true -> al_put(Defs, Dn, Ins);
                    false -> Defs
                end,
                case (al_truthy(Cand) andalso maps:is_key(Dn, Defs)) of
                    true -> al_put(Bad1, Dn, true);
                    false -> Bad1
                end
            )
    end.

%% Variable names mentioned by `len-of` facts.
xa_air_ra_remat_fact_vars(Facts, Acc) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> Acc;
        false -> case (al_pairp(al_car(Facts)) andalso
            al_pairp(al_cdr(al_car(Facts))) andalso
            is_list(al_nth(1, al_car(Facts)))) of
            true -> xa_air_ra_remat_fact_vars(al_cdr(Facts), al_cons(al_nth(1, al_car(Facts)), Acc));
            false -> xa_air_ra_remat_fact_vars(al_cdr(Facts), Acc)
        end
    end.

%% Variable names referenced directly by an operand list.
xa_air_ra_remat_arg_vars(Args, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false -> case (al_pairp(al_car(Args)) andalso (al_car(al_car(Args)) =:= var)) of
            true -> xa_air_ra_remat_arg_vars(al_cdr(Args), al_cons(al_nth(1, al_car(Args)), Acc));
            false -> xa_air_ra_remat_arg_vars(al_cdr(Args), Acc)
        end
    end.

%% Adds two name lists to the must-not-split set.
xa_air_ra_remat_mark_bad(Xs, Ys, Bad) ->
    case (not (Xs =:= nil orelse Xs =:= [])) of
        true -> xa_air_ra_remat_mark_bad(al_cdr(Xs), Ys, al_put(Bad, al_car(Xs), true));
        false -> case (not (Ys =:= nil orelse Ys =:= [])) of
            true -> xa_air_ra_remat_mark_bad(nil, al_cdr(Ys), al_put(Bad, al_car(Ys), true));
            false -> Bad
        end
    end.

%% Scans every block, returning `(defs bad)` as in xa-air-ra-remat-scan-insts.
% -spec xa_air_ra_remat_scan_blks(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_ra_remat_scan_blks(Blocks, B, Nb, Tname, Defs, Bad) ->
    case (B >= Nb) of
        true -> [Defs, Bad];
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            R = xa_air_ra_remat_scan_insts(Insts, 0, al_len(Insts), Tname, Defs, Bad),
            xa_air_ra_remat_scan_blks(Blocks, al_wrap((B + 1)), Nb, Tname, al_nth(0, R), al_nth(1, R))
    end.

%% Names of spilled vregs (stack-slot locations in `loc-map`) that are rematerializable constants.
% -spec xa_air_ra_remat_spilled(any(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_ra_remat_spilled(Vregs, I, N, LocMap, Defs, Bad, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Vr = al_at(Vregs, I),
            Nm = al_at(Vr, 1),
            Loc = maps:get(al_at(Vr, 0), LocMap, nil),
            xa_air_ra_remat_spilled(
                Vregs,
                al_wrap((I + 1)),
                N,
                LocMap,
                Defs,
                Bad,
                case (al_truthy(xa_air_ra_any_slot_p(Loc)) andalso
                    maps:is_key(Nm, Defs) andalso
                    (not maps:is_key(Nm, Bad))) of
                    true -> al_put(Acc, Nm, true);
                    false -> Acc
                end
            )
    end.

%% Rewrites the variables of an edge-argument list through the clone map `cm` (name -> clone name).
xa_air_ra_remat_subst_vars(Args, Cm, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Args),
            xa_air_ra_remat_subst_vars(
                al_cdr(Args),
                Cm,
                al_cons(case ((is_list(A) andalso A =/= []) andalso
                    (al_car(A) =:= var) andalso
                    maps:is_key(al_nth(1, A), Cm)) of
                    true -> [var, maps:get(al_nth(1, A), Cm, nil)];
                    false -> A
                end, Acc)
            )
    end.

%% Rewrites a `blk-ref` operand's edge arguments through the clone map.
xa_air_ra_remat_subst_blkref(R, Cm) ->
    case ((is_list(R) andalso R =/= []) andalso (al_car(R) =:= 'blk-ref')) of
        true -> ['blk-ref', al_nth(1, R), xa_air_ra_remat_subst_vars(al_nth(2, R), Cm, nil)];
        false -> R
    end.

%% Rewrites one operand list, replacing references to split names by the clone names in `cm` (name -> clone).
xa_air_ra_remat_subst_args(Args, Cm, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Args),
            Na = case (not (is_list(A) andalso A =/= [])) of
                true -> A;
                false -> case ((al_car(A) =:= var) andalso maps:is_key(al_nth(1, A), Cm)) of
                    true -> [var, maps:get(al_nth(1, A), Cm, nil)];
                    false -> case (al_car(A) =:= 'blk-ref') of
                        true -> xa_air_ra_remat_subst_blkref(A, Cm);
                        false -> case (al_car(A) =:= 'sw-arm') of
                            true -> ['sw-arm', al_nth(1, A), xa_air_ra_remat_subst_blkref(al_nth(2, A), Cm)];
                            false -> A
                        end
                    end
                end
            end,
            xa_air_ra_remat_subst_args(al_cdr(Args), Cm, al_cons(Na, Acc))
    end.

%% For the split names referenced by `args`, emits one fresh clone of each constant onto `acc` (reversed instruction
%% list) and returns `(acc clone-map taken)`.
xa_air_ra_remat_clones(Vns, Split, Defs, Valtbl, Taken, Acc, Cm) ->
    case (Vns =:= nil orelse Vns =:= []) of
        true -> [Acc, Cm, Taken];
        false -> case ((not maps:is_key(al_car(Vns), Split)) orelse maps:is_key(al_car(Vns), Cm)) of
            true -> xa_air_ra_remat_clones(al_cdr(Vns), Split, Defs, Valtbl, Taken, Acc, Cm);
            false -> Vn = al_car(Vns),
            Ci = maps:get(Vn, Defs, nil),
            Nn = xa_air_ra_remat_fresh(Vn, 0, Valtbl, Taken),
            Clone = xa_air_mk_inst(
                [[Nn, al_nth(1, al_car(xa_air_inst_dsts(Ci)))]],
                xa_air_inst_op(Ci),
                xa_air_inst_args(Ci),
                xa_air_inst_facts(Ci),
                xa_air_inst_src(Ci),
                xa_air_inst_attrs(Ci)
            ),
            xa_air_ra_remat_clones(
                al_cdr(Vns),
                Split,
                Defs,
                Valtbl,
                al_put(Taken, Nn, true),
                al_cons(Clone, Acc),
                al_put(Cm, Vn, Nn)
            )
        end
    end.

%% Fresh clone name `vn_rmK` absent from the value table and from names already taken.
% -spec xa_air_ra_remat_fresh(any(), integer(), any(), any()) -> any().
xa_air_ra_remat_fresh(Vn, K, Valtbl, Taken) ->
    Cand = (Vn ++ ("_rm" ++ al_str(K))),
    case (maps:is_key(Cand, Valtbl) orelse maps:is_key(Cand, Taken)) of
        true -> xa_air_ra_remat_fresh(Vn, al_wrap((K + 1)), Valtbl, Taken);
        false -> Cand
    end.

%% All variable names referenced by an operand list, including edge arguments and switch arms (worklist walk).
xa_air_ra_remat_all_vars(Args, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false ->
            A = al_car(Args),
            case (not (is_list(A) andalso A =/= [])) of
                true -> xa_air_ra_remat_all_vars(al_cdr(Args), Acc);
                false -> case (al_car(A) =:= var) of
                    true -> xa_air_ra_remat_all_vars(al_cdr(Args), al_cons(al_nth(1, A), Acc));
                    false -> case (al_car(A) =:= 'blk-ref') of
                        true -> xa_air_ra_remat_all_vars(xa_append_fast(al_nth(2, A), al_cdr(Args)), Acc);
                        false -> case (al_car(A) =:= 'sw-arm') of
                            true -> xa_air_ra_remat_all_vars(al_cons(al_nth(2, A), al_cdr(Args)), Acc);
                            false -> xa_air_ra_remat_all_vars(al_cdr(Args), Acc)
                        end
                    end
                end
            end
    end.

%% Splits one block: drops the split constants' original definitions and clones them before every use.
%% Returns `(new-insts-vec new-term taken)`.
% -spec xa_air_ra_remat_blk_insts(any(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_ra_remat_blk_insts(Insts, I, N, Term, Split, Defs, Valtbl, Taken, Acc) ->
    case (I >= N) of
        true ->
            R = xa_air_ra_remat_clones(
                xa_air_ra_remat_all_vars(xa_air_term_args(Term), nil),
                Split,
                Defs,
                Valtbl,
                Taken,
                Acc,
                #{}
            ),
            [
                xa_air_list_to_vec(lists:reverse(al_nth(0, R))),
                case (al_len(al_nth(1, R)) =:= 0) of
                    true -> Term;
                    false ->
                        xa_air_mk_term(
                            xa_air_term_op(Term),
                            xa_air_ra_remat_subst_args(xa_air_term_args(Term), al_nth(1, R), nil),
                            xa_air_term_src(Term),
                            xa_air_term_attrs(Term)
                        )
                end,
                al_nth(2, R)
            ];
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            Self = ((is_list(Dsts) andalso Dsts =/= []) andalso
                al_null(al_cdr(Dsts)) andalso
                maps:is_key(al_nth(0, al_car(Dsts)), Split)),
            case al_truthy(Self) of
                true -> xa_air_ra_remat_blk_insts(Insts, al_wrap((I + 1)), N, Term, Split, Defs, Valtbl, Taken, Acc);
                false ->
                    Args = xa_air_inst_args(Ins),
                    R_1 = xa_air_ra_remat_clones(xa_air_ra_remat_all_vars(Args, nil), Split, Defs, Valtbl, Taken, Acc, #{}),
                    Nins = case (al_len(al_nth(1, R_1)) =:= 0) of
                        true -> Ins;
                        false ->
                            xa_air_mk_inst(
                                Dsts,
                                xa_air_inst_op(Ins),
                                xa_air_ra_remat_subst_args(Args, al_nth(1, R_1), nil),
                                xa_air_inst_facts(Ins),
                                xa_air_inst_src(Ins),
                                xa_air_inst_attrs(Ins)
                            )
                    end,
                    xa_air_ra_remat_blk_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Term,
                        Split,
                        Defs,
                        Valtbl,
                        al_nth(2, R_1),
                        al_cons(Nins, al_nth(0, R_1))
                    )
            end
    end.

%% Splits every block of a function.
% -spec xa_air_ra_remat_blks(any(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_ra_remat_blks(Blocks, B, Nb, Split, Defs, Valtbl, Taken, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            R = xa_air_ra_remat_blk_insts(
                Insts,
                0,
                al_len(Insts),
                xa_air_blk_term(Blk),
                Split,
                Defs,
                Valtbl,
                Taken,
                nil
            ),
            xa_air_ra_remat_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Split,
                Defs,
                Valtbl,
                al_nth(2, R),
                al_cons(xa_air_mk_blk(
                    xa_air_blk_id(Blk),
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    al_nth(0, R),
                    al_nth(1, R),
                    xa_air_blk_attrs(Blk)
                ), Acc)
            )
    end.

%% Rematerialization rewrite of AIR-L function `air-fn` after allocation `ra-res` of its MIR `mfn` on `target`:
%% returns the split function when spilled remat constants (or x86-64 split-reg `(l.val.bits fix)` copies in
%% `i64`-spilling arena-free loops) fit the retry cost bound xa-air-ra-remat-vregs-per-slot, else nil.
xa_air_ra_remat_fn(AirFn, Mfn, RaRes, Target) ->
    Vregs = al_at(Mfn, 2),
    LocMap = xa_air_ra_res_loc_map(RaRes),
    case (not al_truthy(xa_air_ra_remat_any_val_slot_p(Vregs, 0, al_len(Vregs), LocMap))) of
        true -> nil;
        false ->
            Blocks = xa_air_fn_blocks(AirFn),
            Nb = al_len(Blocks),
            Tname = xa_air_ra_tgt_name(Target),
            Sc = xa_air_ra_remat_scan_blks(Blocks, 0, Nb, Tname, #{}, #{}),
            Split0 = case (al_len(al_nth(0, Sc)) =:= 0) of
                true -> #{};
                false -> xa_air_ra_remat_spilled(Vregs, 0, al_len(Vregs), LocMap, al_nth(0, Sc), al_nth(1, Sc), #{})
            end,
            Bi0 = xa_air_fn_blkidx(AirFn),
            Bmap = case (is_map(Bi0) andalso (al_len(Bi0) =:= Nb)) of
                true -> Bi0;
                false -> xa_air_ra_bridge_blk_map_loop(Blocks, 0, Nb, #{})
            end,
            HasLoop = xa_air_opt_licm_has_retreat_p(Blocks, 0, Nb, Bmap),
            Aug = case ((Tname =:= "x86-64") andalso al_truthy(HasLoop)) of
                true ->
                    xa_air_ra_remat_vb_x64(
                        Blocks,
                        Nb,
                        xa_air_fn_valtbl(AirFn),
                        Vregs,
                        LocMap,
                        al_nth(0, Sc),
                        al_nth(1, Sc),
                        Split0
                    );
                false -> al_cons(al_nth(0, Sc), Split0)
            end,
            Defs = al_car(Aug),
            Split1 = al_cdr(Aug),
            Split = case (al_len(Split1) =:= 0) of
                true -> Split1;
                false -> xa_air_ra_remat_filter_i64(Blocks, Nb, Defs, Split1)
            end,
            Ns = al_len(Split),
            Nv = al_len(Vregs),
            CapOk = case (Ns > 0) of
                true ->
                    case (Nv =< al_wrap((xa_air_ra_remat_vregs_per_slot() * Ns))) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(HasLoop) of
                                true ->
                                    ((Nv =< 2048) andalso (Nv =< al_wrap((1024 * Ns))));
                                false -> nil
                            end
                    end;
                false -> nil
            end,
            case (not al_truthy(CapOk)) of
                true -> nil;
                false ->
                    xa_air_opt_rebuild_fn(
                        AirFn,
                        xa_air_ra_remat_blks(Blocks, 0, Nb, Split, Defs, xa_air_fn_valtbl(AirFn), #{}, nil)
                    )
            end
    end.

%% Cost bound of the spill-driven retry (max vregs per remat slot so large single-spill functions skip doubling RA time).
% -spec xa_air_ra_remat_vregs_per_slot() -> integer().
xa_air_ra_remat_vregs_per_slot() ->
    48.

%% True when some `val`, `f64`, or `i64` vreg was given a stack slot (the kinds a rematerializable constant can be).
% -spec xa_air_ra_remat_any_val_slot_p(any(), integer(), integer(), any()) -> any().
xa_air_ra_remat_any_val_slot_p(Vregs, I, N, LocMap) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            Rep = al_at(al_at(Vregs, I), 2),
            case ((Rep =:= "val") orelse (Rep =:= "f64") orelse (Rep =:= "i64")) of
                true ->
                    xa_air_ra_any_slot_p(maps:get(al_at(al_at(Vregs, I), 0), LocMap, nil));
                false -> nil
            end
        end) of
            true -> true;
            false -> xa_air_ra_remat_any_val_slot_p(Vregs, al_wrap((I + 1)), N, LocMap)
        end
    end.

%% True when the rematerialized allocation `ra1` is no worse than `ra0`: a frame no larger (fewer slots).
xa_air_ra_remat_better_p(Ra0, Ra1) ->
    (xa_air_ra_res_total_frame_bytes(Ra1) =< xa_air_ra_res_total_frame_bytes(Ra0)).

%% True for AIR-L calls and the region/safepoint ops that stay `h.*` after lowering, across which a live `val` needs a
%% root register or a GC slot. A heuristic only: cloning a constant is correct wherever its uses are. The inline
%% `l.alloc` fast path keeps registers (its slow path saves them through the RA save plan).
xa_air_ra_remat_sp_op_p(Op) ->
    case (al_len(Op) < 4) of
        true -> nil;
        false -> case (al_at(Op, 0) =:= 99) of
            true -> ((al_at(Op, 1) =:= 97) andalso (al_at(Op, 2) =:= 108));
            false -> case (al_at(Op, 0) =:= 104) of
                true -> ((Op =:= "h.arena.exit") orelse (Op =:= "h.catch.exit") orelse (Op =:= "h.mv.call"));
                false -> nil
            end
        end
    end.

%% Marks a list of variable names into unique `!map` `bad`.
% local
% !unique: Bad: !map, -> !map
% -spec xa_air_ra_remat_mark_bad_u(any(), any(), map()) -> map().
xa_air_ra_remat_mark_bad_u(Xs, Ys, Bad) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_air_ra_remat_mark_bad_u(al_cdr(Xs), Ys, al_put(Bad, al_car(Xs), true));
        false -> case (is_list(Ys) andalso Ys =/= []) of
            true -> xa_air_ra_remat_mark_bad_u(nil, al_cdr(Ys), al_put(Bad, al_car(Ys), true));
            false -> Bad
        end
    end.

%% Fused single-pass pre-split scanner: collects remat `defs`, `bad`, `(b . k)` safepoint `defpos`, per-block safepoint
%% `totals` (`!i64-vec`), and `any-sp` in one pass over all blocks with zero persistent HAMT churn.
% local
% !unique: Defs: !map, Bad: !map, Defpos: !map, Totals: !i64-vec
% -spec xa_air_ra_remat_pre_scan(list(), integer(), integer(), integer(), any(), integer(), integer(), any(), map(), map(), map(), list(integer()), any()) -> any().
xa_air_ra_remat_pre_scan(Blocks, B, Nb, I, Insts, Ni, K, Tname, Defs, Bad, Defpos, Totals, AnySp) ->
    case (I < Ni) of
        true -> Ins = al_at(Insts, I),
        Op0 = xa_air_inst_op(Ins),
        Op = case is_list(Op0) of
            true -> Op0;
            false -> al_str(Op0)
        end,
        Dsts = xa_air_inst_dsts(Ins),
        Args = xa_air_inst_args(Ins),
        Pinned = (Op =:= "h.refine"),
        Fvars = xa_air_ra_remat_fact_vars(xa_air_inst_facts(Ins), nil),
        Pvars = case al_truthy(Pinned) of
            true -> xa_air_ra_remat_arg_vars(Args, nil);
            false -> nil
        end,
        Cand = case case (Op =:= "h.const") of
            true ->
                case (is_list(Dsts) andalso Dsts =/= []) of
                    true ->
                        case al_null(al_cdr(Dsts)) of
                            true ->
                                case al_truthy(begin
                                    Dt = al_nth(1, al_car(Dsts)),
                                    (case is_list(Dt) of
                                    true -> Dt;
                                    false -> al_str(Dt)
                                end =:= "val")
                                end) of
                                    true ->
                                        case (is_list(Args) andalso Args =/= []) of
                                            true ->
                                                case al_null(al_cdr(Args)) of
                                                    true ->
                                                        xa_air_ra_remat_imm_p(al_car(Args), Tname);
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
        end of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                xa_air_ra_remat_f64_p(Op, Dsts, Args, Tname)
        end,
        Dn = case al_truthy(Cand) of
            true -> al_nth(0, al_car(Dsts));
            false -> nil
        end,
        Dup = case al_truthy(Cand) of true -> maps:is_key(Dn, Defs); false -> nil end,
        Sp = xa_air_ra_remat_sp_op_p(Op),
        Nk = case al_truthy(Sp) of
            true -> al_wrap((K + 1));
            false -> K
        end,
        xa_air_ra_remat_pre_scan(
            Blocks,
            B,
            Nb,
            al_wrap((I + 1)),
            Insts,
            Ni,
            Nk,
            Tname,
            case (al_truthy(Cand) andalso (not al_truthy(Dup))) of
                true -> al_put(Defs, Dn, Ins);
                false -> Defs
            end,
            begin
                B1 = case ((Fvars =:= nil orelse Fvars =:= []) andalso (Pvars =:= nil orelse Pvars =:= [])) of
                    true -> Bad;
                    false -> xa_air_ra_remat_mark_bad_u(Fvars, Pvars, Bad)
                end,
                case al_truthy(Dup) of
                    true -> al_put(B1, Dn, true);
                    false -> B1
                end
            end,
            case (al_truthy(Cand) andalso (not al_truthy(Dup))) of
                true -> al_put(Defpos, Dn, al_cons(al_wrap((B - 1)), K));
                false -> Defpos
            end,
            Totals,
            case AnySp of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Sp end
        );
        false -> case (B >= Nb) of
            true -> [
                Defs,
                Bad,
                Defpos,
                case (B > 0) of
                    true -> i64_vec_set(Totals, al_wrap((B - 1)), K);
                    false -> Totals
                end,
                AnySp
            ];
            false -> Is = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_ra_remat_pre_scan(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                0,
                Is,
                al_len(Is),
                0,
                Tname,
                Defs,
                Bad,
                Defpos,
                case (B > 0) of
                    true -> i64_vec_set(Totals, al_wrap((B - 1)), K);
                    false -> Totals
                end,
                AnySp
            )
        end
    end.

%% Adds to unique `!map` `split` every candidate variable in a flat `blk-ref` edge argument list.
% local
% !unique: Split: !map, -> !map
% -spec xa_air_ra_remat_sp_bargs_u(any(), integer(), integer(), any(), list(integer()), any(), map()) -> map().
xa_air_ra_remat_sp_bargs_u(Args, B, K, Defpos, Totals, Bad, Split) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Split;
        false ->
            A = al_car(Args),
            case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= var)) of
                true ->
                    Vn = al_nth(1, A),
                    Dp = maps:get(Vn, Defpos, nil),
                    Cross = case (not (Dp =:= nil orelse Dp =:= [])) of
                        true ->
                            case (not maps:is_key(Vn, Bad)) of
                                true ->
                                    case (al_car(Dp) =:= B) of
                                        true -> (K > al_cdr(Dp));
                                        false -> ((K > 0) orelse (al_at(Totals, al_car(Dp)) > al_cdr(Dp)))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    xa_air_ra_remat_sp_bargs_u(
                        al_cdr(Args),
                        B,
                        K,
                        Defpos,
                        Totals,
                        Bad,
                        case al_truthy(Cross) of
                            true -> al_put(Split, Vn, true);
                            false -> Split
                        end
                    );
                false -> xa_air_ra_remat_sp_bargs_u(al_cdr(Args), B, K, Defpos, Totals, Bad, Split)
            end
    end.

%% Adds to unique `!map` `split` every candidate variable referenced in operand list `args` across a safepoint.
% local
% !unique: Split: !map, -> !map
% -spec xa_air_ra_remat_sp_args_u(any(), integer(), integer(), any(), list(integer()), any(), map()) -> map().
xa_air_ra_remat_sp_args_u(Args, B, K, Defpos, Totals, Bad, Split) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Split;
        false ->
            A = al_car(Args),
            Tag = case (is_list(A) andalso A =/= []) of
                true -> al_car(A);
                false -> nil
            end,
            case (Tag =:= var) of
                true -> Vn = al_nth(1, A),
                Dp = maps:get(Vn, Defpos, nil),
                Cross = case (not (Dp =:= nil orelse Dp =:= [])) of
                    true ->
                        case (not maps:is_key(Vn, Bad)) of
                            true ->
                                case (al_car(Dp) =:= B) of
                                    true -> (K > al_cdr(Dp));
                                    false -> ((K > 0) orelse (al_at(Totals, al_car(Dp)) > al_cdr(Dp)))
                                end;
                            false -> nil
                        end;
                    false -> nil
                end,
                xa_air_ra_remat_sp_args_u(
                    al_cdr(Args),
                    B,
                    K,
                    Defpos,
                    Totals,
                    Bad,
                    case al_truthy(Cross) of
                        true -> al_put(Split, Vn, true);
                        false -> Split
                    end
                );
                false -> case (Tag =:= 'blk-ref') of
                    true -> xa_air_ra_remat_sp_args_u(
                        al_cdr(Args),
                        B,
                        K,
                        Defpos,
                        Totals,
                        Bad,
                        xa_air_ra_remat_sp_bargs_u(al_nth(2, A), B, K, Defpos, Totals, Bad, Split)
                    );
                    false -> case ((Tag =:= 'sw-arm') andalso al_pairp(al_nth(2, A)) andalso (al_car(al_nth(2, A)) =:= 'blk-ref')) of
                        true -> xa_air_ra_remat_sp_args_u(
                            al_cdr(Args),
                            B,
                            K,
                            Defpos,
                            Totals,
                            Bad,
                            xa_air_ra_remat_sp_bargs_u(al_nth(2, al_nth(2, A)), B, K, Defpos, Totals, Bad, Split)
                        );
                        false -> xa_air_ra_remat_sp_args_u(al_cdr(Args), B, K, Defpos, Totals, Bad, Split)
                    end
                end
            end
    end.

%% Pass 2 over all blocks using `!map` `split` and O(1) `i64-vec` `totals`.
% local
% !unique: Split: !map, -> !map
% -spec xa_air_ra_remat_sp_split_u(list(), integer(), integer(), integer(), any(), integer(), any(), integer(), any(), list(integer()), any(), map()) -> map().
xa_air_ra_remat_sp_split_u(Blocks, B, Nb, I, Insts, Ni, Term, K, Defpos, Totals, Bad, Split) ->
    case (I < Ni) of
        true -> Ins = al_at(Insts, I),
        Op0 = xa_air_inst_op(Ins),
        Op = case is_list(Op0) of
            true -> Op0;
            false -> al_str(Op0)
        end,
        xa_air_ra_remat_sp_split_u(
            Blocks,
            B,
            Nb,
            al_wrap((I + 1)),
            Insts,
            Ni,
            Term,
            case al_truthy(xa_air_ra_remat_sp_op_p(Op)) of
                true -> al_wrap((K + 1));
                false -> K
            end,
            Defpos,
            Totals,
            Bad,
            xa_air_ra_remat_sp_args_u(xa_air_inst_args(Ins), al_wrap((B - 1)), K, Defpos, Totals, Bad, Split)
        );
        false -> case (not (Term =:= nil orelse Term =:= [])) of
            true -> xa_air_ra_remat_sp_split_u(
                Blocks,
                B,
                Nb,
                0,
                nil,
                0,
                nil,
                0,
                Defpos,
                Totals,
                Bad,
                xa_air_ra_remat_sp_args_u(xa_air_term_args(Term), al_wrap((B - 1)), K, Defpos, Totals, Bad, Split)
            );
            false -> case (B >= Nb) of
                true -> Split;
                false -> Blk = al_at(Blocks, B),
                Is = xa_air_blk_insts(Blk),
                xa_air_ra_remat_sp_split_u(
                    Blocks,
                    al_wrap((B + 1)),
                    Nb,
                    0,
                    Is,
                    al_len(Is),
                    xa_air_blk_term(Blk),
                    0,
                    Defpos,
                    Totals,
                    Bad,
                    Split
                )
            end
        end
    end.

%% Pre-allocation rematerialization: clones every cheap constant whose value is live across a call or safepoint at
%% its uses (where it would otherwise occupy a root register or a GC slot; for an `f64` constant only on x86-64, which
%% has no callee-saved FP register, xa-air-ra-remat-presplit-keep), so the common case needs no second
%% allocation, after marking x86-64 loop-exit call blocks cold (xa-air-ra-xc-mark-exit-calls). Returns the function
%% unchanged when neither applies.
xa_air_ra_remat_presplit(AirFn0, Target) ->
    AirFn = xa_air_ra_xc_mark_exit_calls(AirFn0, Target),
    Blocks = xa_air_fn_blocks(AirFn),
    Nb = al_len(Blocks),
    Sc = case (Nb =:= 0) of
        true -> nil;
        false ->
            xa_air_ra_remat_pre_scan(
                Blocks,
                0,
                Nb,
                0,
                nil,
                0,
                0,
                xa_air_ra_tgt_name(Target),
                #{},
                #{},
                #{},
                al_vec(lists:duplicate(Nb, 0)),
                nil
            )
    end,
    case ((Sc =:= nil orelse Sc =:= []) orelse
        (not al_truthy(al_nth(4, Sc))) orelse
        (al_len(al_nth(0, Sc)) =:= 0)) of
        true -> AirFn;
        false ->
            Split = xa_air_ra_remat_presplit_keep_blks(
                xa_air_ra_remat_sp_split_u(
                    Blocks,
                    0,
                    Nb,
                    0,
                    nil,
                    0,
                    nil,
                    0,
                    al_nth(2, Sc),
                    al_nth(3, Sc),
                    al_nth(1, Sc),
                    #{}
                ),
                al_nth(0, Sc),
                Target,
                AirFn
            ),
            case (al_len(Split) =:= 0) of
                true -> AirFn;
                false ->
                    xa_air_opt_rebuild_fn(
                        AirFn,
                        xa_air_ra_remat_blks(Blocks, 0, Nb, Split, al_nth(0, Sc), xa_air_fn_valtbl(AirFn), #{}, nil)
                    )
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

al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    M = A rem B,
    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of
        true -> M + B;
        false -> M
    end.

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

