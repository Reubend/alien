% [Alien pure view (erlang) | 206 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_opt_l_const_alloc_size/1, xa_air_opt_l_coalesce_barrier_p/1, xa_air_opt_l_strip_batch_attrs/1, xa_air_opt_l_clear_batch_inst/1, xa_air_opt_l_mark_batch_insts/5, xa_air_opt_l_flush_batch/4, xa_air_opt_l_flush_members/2, xa_air_opt_l_scan_coalesce/7, xa_air_opt_l_has_batch_attr_p/3, xa_air_opt_l_coalesce_blk/1, xa_air_opt_l_coalesce_blks/5, xa_air_opt_l_passthru_target/1, xa_air_opt_l_build_pt_cbr_maps/6, xa_air_opt_l_pt_cbr_scan/7, xa_air_opt_l_cbr_want_names/3, xa_air_opt_l_cbr_single_slots_p/3, xa_air_opt_l_cbr_collect_ex/5, xa_air_opt_l_pt_cbr_maps/2, xa_air_opt_l_scan_pred_selects/6, xa_air_opt_l_resolve_blkref/4, xa_air_opt_l_thread_op/2, xa_air_opt_l_thread_ops/4, xa_air_opt_l_thread_br_arm/5, xa_air_opt_l_thread_cbr_term/4, xa_air_opt_l_thread_term/4, xa_air_opt_l_thread_insts/6, xa_air_opt_l_thread_blks_opt/8, xa_air_opt_l_jump_thread_core_opt/2, xa_air_opt_l_jump_thread_core/1, xa_air_opt_l_cfg_dce/1, xa_air_opt_l_sbpos_rt_gated_p/1, xa_air_opt_l_sbpos_rt_pure_p/1, xa_air_opt_l_sbpos_safe_op_p/1, xa_air_opt_l_sbpos_tc_sb_p/3, xa_air_opt_l_sbpos_var_imm/2, xa_air_opt_l_sbpos_gt0_var/2, xa_air_opt_l_sbpos_nth_var_name/2, xa_air_opt_l_sbpos_maybe_put/2, xa_air_opt_l_sbpos_rt_nz_args/4, xa_air_opt_l_sbpos_rt_fix_ret_p/1, xa_air_opt_l_sbpos_op_is_fix_p/3, xa_air_opt_l_sbpos_def_adds_fix_p/3, xa_air_opt_l_sbpos_init_fix_v_params/2, xa_air_opt_l_sbpos_prescan_rpo/9, xa_air_opt_l_sbpos_map_inter/2, xa_air_opt_l_sbpos_map_eq_p/2, xa_air_opt_l_sbpos_meet/2, xa_air_opt_l_sbpos_state_eq_p/2, xa_air_opt_l_sbpos_xfer_insts/11, xa_air_opt_l_sbpos_del_params/2, xa_air_opt_l_sbpos_bind_params_loop/4, xa_air_opt_l_sbpos_with_edge_params/3, xa_air_opt_l_sbpos_clear_edge_params/2, xa_air_opt_l_sbpos_br_arm_state/6, xa_air_opt_l_sbpos_meet_sw_edges/7, xa_air_opt_l_sbpos_meet_pred_edges/7, xa_air_opt_l_sbpos_meet_preds/8, xa_air_opt_l_sbpos_bot_init/1, xa_air_opt_l_sbpos_fixpoint/10, xa_air_opt_l_sbpos_pos_proven_p/6, xa_air_opt_l_sbpos_rw_insts/13, xa_air_opt_l_sbpos_rw_rpo/6, xa_air_opt_l_append_blks/5, xa_air_opt_l_sbpos_ops_use2_p/3, xa_air_opt_l_sbpos_ssa_clash_p/7, xa_air_opt_l_sbpos_used_other_p/6, xa_air_opt_l_sbpos_is_sbtrap_blk_p/2, xa_air_opt_l_sbpos_pred_sb_mix/8, xa_air_opt_l_sbpos_mk_pre_params/5, xa_air_opt_l_sbpos_redir_preds/8, xa_air_opt_l_sb_pos_core/5, xa_air_opt_l_sc_build_mut_set/3, xa_air_opt_l_sc_imm_ok_p/6, xa_word_l_fold_storex_add/5, xa_air_opt_kb_low_step/2, xa_air_opt_kb_align_lo/2, xa_air_opt_kb_align_hi/2, xa_air_opt_dp_fast_sub/9, xa_air_ipa2_scan_data/2, xa_air_ipa_plist_mod/2, xa_air_ipa_lr_rng_join/3, xa_air_ipa_lr_rng_ok_p/2, xa_air_ipa_lr_val_rng/2, xa_air_ipa_lr_edge_rm/4, xa_air_ipa_lr_load_entry/8, xa_air_ipa_lr_load_bp/8, xa_air_ipa_lr_merge_call/11, xa_air_ipa_lr_merge_site/9, xa_air_ipa_lr_pris/2, xa_air_ipa_lr_round/18, xa_air_ipa_lr_narrow/11, xa_air_ipa_lr_drop_rng/2, xa_air_ipa_lr_stamp_ps/7, xa_air_ipa_lr_stamp_blks/11, xa_air_ipa_len_range_l_mod/2, xa_air_ipa_svnm_x64_rt_map/0, xa_air_ipa_svnm_x64_clean/3, xa_air_ipa_svnm_x64_clean_map/1, xa_air_ipa_svnm_promote_x64/1, xa_air_opt_l_sc_sr_cascade/8, xa_air_r2u64_tq_blks/5, xa_air_r2u64_gd_bad/8, xa_air_r2u64_eqb/9, xa_air_r2u64_ucnt_ops/2, xa_air_r2u64_ucnt_blks/5, xa_air_r2u64_gvc/4, xa_air_r2u64_gplan/11]).

%% src/xa_air_opt_airl_a2.aln -- AIR-L Allocation Coalescing and Jump Threading (companion shard of src/xa_air_opt_airl_a.aln)
%% Allocation Coalescing (straight-line barrier-free runs, total <= YOUNG_MAX=32768)
%% Extracts the constant 8-byte-aligned size (8..YOUNG_MAX) of an l.alloc eligible for coalescing, or -1.
xa_air_opt_l_const_alloc_size(Ins) ->
    Op = xa_air_inst_op(Ins),
    case (case is_list(Op) of
        true -> Op;
        false -> al_str(Op)
    end =:= "l.alloc") of
        true ->
            Args = xa_air_inst_args(Ins),
            case ((is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)) andalso
                (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-i') andalso
                (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i')) of
                true ->
                    Sz = xa_air_v_op_arg1(al_nth(0, Args)),
                    case ((Sz >= 8) andalso (Sz =< xa_air_young_max()) andalso (al_mod(Sz, 8) == 0)) of
                        true -> Sz;
                        false -> -1
                    end;
                false -> -1
            end;
        false -> -1
    end.

%% Identifies instructions that may GC, trap, call, or write-barrier, terminating an allocation-coalescing run.
xa_air_opt_l_coalesce_barrier_p(Ins) ->
    Op = xa_air_inst_op(Ins),
    Opstr = al_str(Op),
    Info = xa_air_op_info(Op),
    case (Info =:= nil orelse Info =:= []) of
        true -> true;
        false ->
            Flags = xa_air_v_op_flags(Info),
            Eff = xa_air_opt_inst_eff_with_info(Ins, Info),
            case (not ((Eff band 508) =:= 0)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (not ((Flags band 1001) =:= 0)) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xa_air_v_any_call_op_p(Opstr) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    ((Opstr =:= "h.mv.call") orelse
                                        (Opstr =:= "l.alloc") orelse
                                        (Opstr =:= "l.alloc.fill") orelse
                                        (Opstr =:= "l.store.wb") orelse
                                        (Opstr =:= "l.memcpy") orelse
                                        (Opstr =:= "l.memset") orelse
                                        (Opstr =:= "l.tc.store") orelse
                                        (Opstr =:= "l.sys") orelse
                                        (Opstr =:= "h.arena.enter") orelse
                                        (Opstr =:= "h.arena.exit") orelse
                                        (Opstr =:= "h.catch.enter") orelse
                                        (Opstr =:= "h.catch.exit") orelse
                                        (Opstr =:= "h.fuel"))
                            end
                    end
            end
    end.

%% Strips prior alloc-batch-total and alloc-batch-member attributes so coalescing annotation stays idempotent.
xa_air_opt_l_strip_batch_attrs(Attrs) ->
    xa_air_opt_attrs_del(xa_air_opt_attrs_del(Attrs, "alloc-batch-total"), "alloc-batch-member").

%% Clears stale allocation-coalescing attributes from an l.alloc instruction before re-marking.
xa_air_opt_l_clear_batch_inst(Ins) ->
    case (al_str(xa_air_inst_op(Ins)) =:= "l.alloc") of
        true ->
            xa_air_mk_inst(
                xa_air_inst_dsts(Ins),
                xa_air_inst_op(Ins),
                xa_air_inst_args(Ins),
                xa_air_inst_facts(Ins),
                xa_air_inst_src(Ins),
                xa_air_opt_l_strip_batch_attrs(xa_air_inst_attrs(Ins))
            );
        false -> Ins
    end.

%% Rewrites a block's instructions to stamp coalesced l.alloc leaders with alloc-batch-total and followers with alloc-batch-member.
xa_air_opt_l_mark_batch_insts(Insts, I, N, BatchMap, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = xa_air_opt_l_clear_batch_inst(al_at(Insts, I)),
            Bval = case (BatchMap =:= nil orelse BatchMap =:= []) of
                true -> nil;
                false -> maps:get(I, BatchMap, nil)
            end,
            Nins = case (Bval =:= nil orelse Bval =:= []) of
                true -> Ins;
                false ->
                    Nattrs = case (Bval =:= member) of
                        true -> xa_air_opt_attrs_set(xa_air_inst_attrs(Ins), "alloc-batch-member", true);
                        false -> xa_air_opt_attrs_set(xa_air_inst_attrs(Ins), "alloc-batch-total", Bval)
                    end,
                    xa_air_mk_inst(
                        xa_air_inst_dsts(Ins),
                        xa_air_inst_op(Ins),
                        xa_air_inst_args(Ins),
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        Nattrs
                    )
            end,
            xa_air_opt_l_mark_batch_insts(Insts, al_wrap((I + 1)), N, BatchMap, al_cons(Nins, Acc))
    end.

%% Records a completed run of 2+ barrier-free l.alloc instructions into the batch-annotation map.
xa_air_opt_l_flush_batch(LeaderIdx, Members, Total, BatchMap) ->
    case ((LeaderIdx < 0) orelse (Members =:= nil orelse Members =:= [])) of
        true -> BatchMap;
        false ->
            xa_air_opt_l_flush_members(
                Members,
                al_put(case (BatchMap =:= nil orelse BatchMap =:= []) of
                    true -> #{};
                    false -> BatchMap
                end, LeaderIdx, Total)
            )
    end.

%% Marks every follower instruction index of a coalesced allocation batch as 'member.
xa_air_opt_l_flush_members(Members, BatchMap) ->
    case (Members =:= nil orelse Members =:= []) of
        true -> BatchMap;
        false -> xa_air_opt_l_flush_members(al_cdr(Members), al_put(BatchMap, al_car(Members), member))
    end.

%% Scans a block linearly to partition barrier-free constant l.alloc runs whose total size fits in YOUNG_MAX.
xa_air_opt_l_scan_coalesce(Insts, I, N, LeaderIdx, Members, Total, BatchMap) ->
    case (I >= N) of
        true -> xa_air_opt_l_flush_batch(LeaderIdx, Members, Total, BatchMap);
        false ->
            Ins = al_at(Insts, I),
            Sz = xa_air_opt_l_const_alloc_size(Ins),
            case (Sz > 0) of
                true -> case ((LeaderIdx >= 0) andalso ((Total + Sz) =< xa_air_young_max())) of
                    true ->
                        xa_air_opt_l_scan_coalesce(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            LeaderIdx,
                            al_cons(I, Members),
                            (Total + Sz),
                            BatchMap
                        );
                    false ->
                        Bm1 = xa_air_opt_l_flush_batch(LeaderIdx, Members, Total, BatchMap),
                        xa_air_opt_l_scan_coalesce(Insts, al_wrap((I + 1)), N, I, nil, Sz, Bm1)
                end;
                false -> case ((LeaderIdx >= 0) andalso al_truthy(xa_air_opt_l_coalesce_barrier_p(Ins))) of
                    true -> Bm1_1 = xa_air_opt_l_flush_batch(LeaderIdx, Members, Total, BatchMap),
                    xa_air_opt_l_scan_coalesce(Insts, al_wrap((I + 1)), N, -1, nil, 0, Bm1_1);
                    false -> xa_air_opt_l_scan_coalesce(Insts, al_wrap((I + 1)), N, LeaderIdx, Members, Total, BatchMap)
                end
            end
    end.

%% True when any l.alloc in insts[i..n) carries a prior alloc-batch-total or alloc-batch-member attribute.
xa_air_opt_l_has_batch_attr_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            case ((al_str(xa_air_inst_op(Ins)) =:= "l.alloc") andalso
                al_truthy(begin
                    At = xa_air_inst_attrs(Ins),
                    case (is_list(At) andalso At =/= []) of
                        true ->
                            case xa_air_v_has_attr_p(At, "alloc-batch-total") of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_air_v_has_attr_p(At, "alloc-batch-member")
                            end;
                        false -> nil
                    end
                end)) of
                true -> true;
                false -> xa_air_opt_l_has_batch_attr_p(Insts, al_wrap((I + 1)), N)
            end
    end.

%% Annotates coalesced allocation batches within a single basic block, stripping any stale batch attributes.
xa_air_opt_l_coalesce_blk(Blk) ->
    Insts = xa_air_blk_insts(Blk),
    N = al_len(Insts),
    Bm = case (N < 2) of
        true -> nil;
        false -> xa_air_opt_l_scan_coalesce(Insts, 0, N, -1, nil, 0, nil)
    end,
    case ((Bm =:= nil orelse Bm =:= []) andalso
        (not al_truthy(xa_air_opt_l_has_batch_attr_p(Insts, 0, N)))) of
        true -> [Blk];
        false ->
            Ninsts = xa_air_opt_l_mark_batch_insts(Insts, 0, N, Bm, nil),
            al_cons(xa_air_mk_blk(
    xa_air_blk_id(Blk),
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    Ninsts,
    xa_air_blk_term(Blk),
    xa_air_blk_attrs(Blk)
), true)
    end.

%% Runs allocation-coalescing batch annotation across every block in a block vector.
xa_air_opt_l_coalesce_blks(Blocks, B, Nb, Acc, Changed) ->
    case (B >= Nb) of
        true ->
            case (Changed =:= nil orelse Changed =:= []) of
                true -> [Blocks];
                false -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), true)
            end;
        false ->
            Br = xa_air_opt_l_coalesce_blk(al_at(Blocks, B)),
            xa_air_opt_l_coalesce_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                al_cons(al_car(Br), Acc),
                case Changed of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(Br) end
            )
    end.

%% L-level Jump Threading, Unreachable Block Pruning & Effect-Safe DCE
%% Detects an empty, parameterless, non-entry/non-handler/non-loop-header jump-only block and returns its target 'blk-ref.
xa_air_opt_l_passthru_target(Blk) ->
    Bparams = xa_air_blk_params(Blk),
    Binsts = xa_air_blk_insts(Blk),
    case ((xa_air_blk_id(Blk) =:= 0) orelse
        (is_list(Bparams) andalso Bparams =/= []) orelse
        (not (al_len(Binsts) =:= 0))) of
        true -> nil;
        false ->
            Term = xa_air_blk_term(Blk),
            Battrs = xa_air_blk_attrs(Blk),
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            case ((not (Term =:= nil orelse Term =:= [])) andalso
                al_truthy(begin
                    Top = xa_air_term_op(Term),
                    (case is_list(Top) of
                    true -> Top;
                    false -> al_str(Top)
                end =:= "jump")
                end) andalso
                (is_list(Targs) andalso Targs =/= []) andalso
                (not al_truthy(xa_air_opt_tags_has_p(Battrs, "handler"))) andalso
                (not al_truthy(xa_air_opt_tags_has_p(Battrs, "loop-header")))) of
                true ->
                    Tgt = al_car(Targs),
                    case ((xa_air_v_op_tag(Tgt) =:= 'blk-ref') andalso
                        (not (xa_air_v_op_arg1(Tgt) =:= xa_air_blk_name(Blk)))) of
                        true -> Tgt;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Shares a whole-function use count lazily across the structurally eligible branch joins and identity forwarders.
xa_air_opt_l_build_pt_cbr_maps(Blocks, B, Nb, UsesM, PtM, CbrM) ->
    case (B >= Nb) of
        true -> al_cons(PtM, CbrM);
        false ->
            Blk = al_at(Blocks, B),
            Bname = xa_air_blk_name(Blk),
            Pt = xa_air_opt_l_passthru_target(Blk),
            Fwd = case (Pt =:= nil orelse Pt =:= []) of
                true -> xa_air_opt_l_fwd_id_cand(Blk);
                false -> nil
            end,
            Cand = case ((Pt =:= nil orelse Pt =:= []) andalso (Fwd =:= nil orelse Fwd =:= [])) of
                true -> xa_air_opt_l_cbr_candidate(Blk);
                false -> nil
            end,
            Nu = case (((not (Fwd =:= nil orelse Fwd =:= [])) orelse (not (Cand =:= nil orelse Cand =:= []))) andalso
                (UsesM =:= nil orelse UsesM =:= [])) of
                true -> xa_air_opt_count_uses_blks(Blocks, 0, Nb, #{});
                false -> UsesM
            end,
            Npt = case (not (Pt =:= nil orelse Pt =:= [])) of
                true -> al_put(PtM, Bname, Pt);
                false -> case ((not (Fwd =:= nil orelse Fwd =:= [])) andalso
                    al_truthy(xa_air_opt_l_cbr_single_uses_p(al_cdr(Fwd), Nu))) of
                    true -> al_put(PtM, Bname, al_car(Fwd));
                    false -> PtM
                end
            end,
            Ncbr = case ((not (Cand =:= nil orelse Cand =:= [])) andalso
                al_truthy(xa_air_opt_l_cbr_single_uses_p(al_cdr(Cand), Nu))) of
                true -> al_put(CbrM, Bname, al_car(Cand));
                false -> CbrM
            end,
            xa_air_opt_l_build_pt_cbr_maps(Blocks, al_wrap((B + 1)), Nb, Nu, Npt, Ncbr)
    end.

%% First pass of xa-air-opt-l-pt-cbr-maps: the passthrough map plus the threading/forwarder candidates in block order.
%% Returns `(pt-m cands-rev want nw)`.
% -spec xa_air_opt_l_pt_cbr_scan(any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_l_pt_cbr_scan(Blocks, B, Nb, PtM, Cands, Want, Nw) ->
    case (B >= Nb) of
        true -> [PtM, Cands, Want, Nw];
        false ->
            Blk = al_at(Blocks, B),
            Bname = xa_air_blk_name(Blk),
            Pt = xa_air_opt_l_passthru_target(Blk),
            Fwd = case (Pt =:= nil orelse Pt =:= []) of
                true -> xa_air_opt_l_fwd_id_cand(Blk);
                false -> nil
            end,
            Cand = case ((Pt =:= nil orelse Pt =:= []) andalso (Fwd =:= nil orelse Fwd =:= [])) of
                true -> xa_air_opt_l_cbr_candidate(Blk);
                false -> nil
            end,
            case (not (Pt =:= nil orelse Pt =:= [])) of
                true -> xa_air_opt_l_pt_cbr_scan(Blocks, al_wrap((B + 1)), Nb, al_put(PtM, Bname, Pt), Cands, Want, Nw);
                false -> case (not (Fwd =:= nil orelse Fwd =:= [])) of
                    true -> Wr = xa_air_opt_l_cbr_want_names(al_cdr(Fwd), Want, Nw),
                    xa_air_opt_l_pt_cbr_scan(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        PtM,
                        al_cons([Bname | al_cons('fwd-cand', Fwd)], Cands),
                        al_car(Wr),
                        al_cdr(Wr)
                    );
                    false -> case (Cand =:= nil orelse Cand =:= []) of
                        true -> xa_air_opt_l_pt_cbr_scan(Blocks, al_wrap((B + 1)), Nb, PtM, Cands, Want, Nw);
                        false -> Wr_1 = xa_air_opt_l_cbr_want_names(al_cdr(Cand), Want, Nw),
                        xa_air_opt_l_pt_cbr_scan(
                            Blocks,
                            al_wrap((B + 1)),
                            Nb,
                            PtM,
                            al_cons(al_cons(Bname, Cand), Cands),
                            al_car(Wr_1),
                            al_cdr(Wr_1)
                        )
                    end
                end
            end
    end.

%% Gives each not yet wanted name a fresh counter slot; returns `(want . nw)`.
% -spec xa_air_opt_l_cbr_want_names(any(), any(), integer()) -> any().
xa_air_opt_l_cbr_want_names(Names, Want, Nw) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Want, Nw);
        false -> case maps:is_key(al_car(Names), Want) of
            true -> xa_air_opt_l_cbr_want_names(al_cdr(Names), Want, Nw);
            false -> xa_air_opt_l_cbr_want_names(al_cdr(Names), al_put(Want, al_car(Names), Nw), al_wrap((Nw + 1)))
        end
    end.

%% Counts the uses of wanted names into their slots of `cnt` in place, walking operands exactly like
%% xa-air-opt-count-uses-ops (edge arguments of `blk-ref` and `sw-arm` operands included).
% local
% !unique: Cnt: !i64-vec, -> !i64-vec
% -spec xa_air_opt_l_cbr_count_ops(any(), any(), list(integer())) -> list(integer()).
xa_air_opt_l_cbr_count_ops(Wl, Want, Cnt) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Cnt;
        false ->
            Op = al_car(Wl),
            Rem = al_cdr(Wl),
            case (not (is_list(Op) andalso Op =/= [])) of
                true -> xa_air_opt_l_cbr_count_ops(Rem, Want, Cnt);
                false ->
                    Tag = al_car(Op),
                    case (Tag =:= var) of
                        true -> K = maps:get(al_car(al_cdr(Op)), Want, nil),
                        case (K =:= nil orelse K =:= []) of
                            true -> xa_air_opt_l_cbr_count_ops(Rem, Want, Cnt);
                            false -> xa_air_opt_l_cbr_count_ops(Rem, Want, i64_vec_set(Cnt, K, al_wrap((al_at(Cnt, K) + 1))))
                        end;
                        false -> case (Tag =:= 'blk-ref') of
                            true -> Args = al_nth(2, Op),
                            xa_air_opt_l_cbr_count_ops(
                                case (Rem =:= nil orelse Rem =:= []) of
                                    true -> Args;
                                    false -> xa_rev_prepend(Args, Rem)
                                end,
                                Want,
                                Cnt
                            );
                            false -> case (Tag =:= 'sw-arm') of
                                true -> Bref = al_nth(2, Op),
                                case ((is_list(Bref) andalso Bref =/= []) andalso (al_car(Bref) =:= 'blk-ref')) of
                                    true ->
                                        Args_1 = al_nth(2, Bref),
                                        xa_air_opt_l_cbr_count_ops(
                                            case (Rem =:= nil orelse Rem =:= []) of
                                                true -> Args_1;
                                                false -> xa_rev_prepend(Args_1, Rem)
                                            end,
                                            Want,
                                            Cnt
                                        );
                                    false -> xa_air_opt_l_cbr_count_ops(Rem, Want, Cnt)
                                end;
                                false -> xa_air_opt_l_cbr_count_ops(Rem, Want, Cnt)
                            end
                        end
                    end
            end
    end.

%% Counts wanted-name uses over one block's instruction arguments.
% local
% !unique: Cnt: !i64-vec, -> !i64-vec
% -spec xa_air_opt_l_cbr_count_insts(any(), integer(), integer(), any(), list(integer())) -> list(integer()).
xa_air_opt_l_cbr_count_insts(Insts, I, N, Want, Cnt) ->
    case (I >= N) of
        true -> Cnt;
        false ->
            xa_air_opt_l_cbr_count_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Want,
                xa_air_opt_l_cbr_count_ops(xa_air_inst_args(al_at(Insts, I)), Want, Cnt)
            )
    end.

%% Counts wanted-name uses over every block's instructions and terminator, like xa-air-opt-count-uses-blks.
% local
% !unique: Cnt: !i64-vec, -> !i64-vec
% -spec xa_air_opt_l_cbr_count_blks(any(), integer(), integer(), any(), list(integer())) -> list(integer()).
xa_air_opt_l_cbr_count_blks(Blocks, B, Nb, Want, Cnt) ->
    case (B >= Nb) of
        true -> Cnt;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            xa_air_opt_l_cbr_count_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Want,
                xa_air_opt_l_cbr_count_ops(
                    case (Term =:= nil orelse Term =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Term)
                    end,
                    Want,
                    xa_air_opt_l_cbr_count_insts(Insts, 0, al_len(Insts), Want, Cnt)
                )
            )
    end.

%% True when every name of a candidate has exactly one use in the counter slots.
xa_air_opt_l_cbr_single_slots_p(Names, Want, Cnt) ->
    case (Names =:= nil orelse Names =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (al_at(Cnt, maps:get(al_car(Names), Want, nil)) =:= 1) of
                true ->
                    xa_air_opt_l_cbr_single_slots_p(al_cdr(Names), Want, Cnt);
                false -> nil
            end
    end.

%% Records each candidate whose names are all single-use into `(pt-m . cbr-m)`.
xa_air_opt_l_cbr_collect_ex(CandsRev, Want, Cnt, PtM, CbrM) ->
    case (CandsRev =:= nil orelse CandsRev =:= []) of
        true -> al_cons(PtM, CbrM);
        false ->
            C = al_car(CandsRev),
            case (al_car(al_cdr(C)) =:= 'fwd-cand') of
                true ->
                    Fc = al_cdr(al_cdr(C)),
                    xa_air_opt_l_cbr_collect_ex(
                        al_cdr(CandsRev),
                        Want,
                        Cnt,
                        case al_truthy(xa_air_opt_l_cbr_single_slots_p(al_cdr(Fc), Want, Cnt)) of
                            true -> al_put(PtM, al_car(C), al_car(Fc));
                            false -> PtM
                        end,
                        CbrM
                    );
                false ->
                    xa_air_opt_l_cbr_collect_ex(
                        al_cdr(CandsRev),
                        Want,
                        Cnt,
                        PtM,
                        case al_truthy(xa_air_opt_l_cbr_single_slots_p(al_cdr(al_cdr(C)), Want, Cnt)) of
                            true -> al_put(CbrM, al_car(C), al_car(al_cdr(C)));
                            false -> CbrM
                        end
                    )
            end
    end.

%% Passthrough and boolean-select threading maps `(pt-m . cbr-m)`, equal to xa-air-opt-l-build-pt-cbr-maps' but counting
%% only the uses of the candidates' single-use names (in a dense counter vector) instead of every SSA name.
% -spec xa_air_opt_l_pt_cbr_maps(any(), integer()) -> any().
xa_air_opt_l_pt_cbr_maps(Blocks, Nb) ->
    Sc = xa_air_opt_l_pt_cbr_scan(Blocks, 0, Nb, #{}, nil, #{}, 0),
    Cands = al_nth(1, Sc),
    Nw = al_nth(3, Sc),
    case (Cands =:= nil orelse Cands =:= []) of
        true -> al_cons(al_nth(0, Sc), #{});
        false -> case (Nw > xa_air_opt_dense_cap()) of
            true -> xa_air_opt_l_build_pt_cbr_maps(Blocks, 0, Nb, nil, #{}, #{});
            false -> Cnt = xa_air_opt_l_cbr_count_blks(
                Blocks,
                0,
                Nb,
                al_nth(2, Sc),
                al_vec(lists:duplicate(case (Nw =:= 0) of
                    true -> 1;
                    false -> Nw
                end, 0))
            ),
            xa_air_opt_l_cbr_collect_ex(Cands, al_nth(2, Sc), Cnt, al_nth(0, Sc), #{})
        end
    end.

%% Scans a predecessor for selected booleans and local constants; resolves the truth of the given edge argument.
xa_air_opt_l_scan_pred_selects(Insts, I, N, DefM, SelM, ArgOp) ->
    case (I >= N) of
        true ->
            Kind = xa_air_opt_val_kind(ArgOp, DefM),
            case (Kind =:= 'k-nil') of
                true -> 'nil-val';
                false -> case (Kind =:= 'k-non-nil') of
                    true -> 'non-nil-val';
                    false -> maps:get(xa_air_v_op_arg1(ArgOp), SelM, nil)
                end
            end;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_inst_op(Ins),
            Opstr = case is_list(Op) of
                true -> Op;
                false -> al_str(Op)
            end,
            Dsts = xa_air_inst_dsts(Ins),
            Args = xa_air_inst_args(Ins),
            D0 = case (is_list(Dsts) andalso Dsts =/= []) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            case (not is_list(D0)) of
                true -> xa_air_opt_l_scan_pred_selects(Insts, al_wrap((I + 1)), N, DefM, SelM, ArgOp);
                false -> case ((Opstr =:= "h.const") andalso (is_list(Args) andalso Args =/= [])) of
                    true -> Atag = xa_air_v_op_tag(al_nth(0, Args)),
                    case (Atag =:= 'imm-nil') of
                        true -> xa_air_opt_l_scan_pred_selects(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            al_put(DefM, D0, ['const-nil']),
                            SelM,
                            ArgOp
                        );
                        false -> case ((Atag =:= 'imm-t') orelse
                            (Atag =:= 'imm-sym') orelse
                            (Atag =:= 'imm-i') orelse
                            (Atag =:= 'imm-f') orelse
                            (Atag =:= 'imm-str') orelse
                            (Atag =:= 'imm-data')) of
                            true -> xa_air_opt_l_scan_pred_selects(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                al_put(DefM, D0, ['const-non-nil']),
                                SelM,
                                ArgOp
                            );
                            false -> xa_air_opt_l_scan_pred_selects(Insts, al_wrap((I + 1)), N, DefM, SelM, ArgOp)
                        end
                    end;
                    false -> case (Opstr =:= "l.tag") of
                        true -> xa_air_opt_l_scan_pred_selects(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            al_put(DefM, D0, ['const-non-nil']),
                            SelM,
                            ArgOp
                        );
                        false -> case ((Opstr =:= "l.select") andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            al_pairp(al_cdr(Args)) andalso
                            al_pairp(al_cdr(al_cdr(Args)))) of
                            true -> COp = al_nth(0, Args),
                            Tk = xa_air_opt_val_kind(al_nth(1, Args), DefM),
                            Fk = xa_air_opt_val_kind(al_nth(2, Args), DefM),
                            Nsel = case ((xa_air_v_op_tag(COp) =:= var) andalso
                                (not (Tk =:= nil orelse Tk =:= [])) andalso
                                (not (Fk =:= nil orelse Fk =:= [])) andalso
                                (not (Tk =:= Fk))) of
                                true -> al_put(SelM, D0, [COp, (Tk =:= 'k-non-nil')]);
                                false -> SelM
                            end,
                            xa_air_opt_l_scan_pred_selects(Insts, al_wrap((I + 1)), N, DefM, Nsel, ArgOp);
                            false -> xa_air_opt_l_scan_pred_selects(Insts, al_wrap((I + 1)), N, DefM, SelM, ArgOp)
                        end
                    end
                end
            end
    end.

%% Follows chains of parameterless and identity-forwarding passthrough-jump blocks (up to 32 hops, cycle-guarded).
xa_air_opt_l_resolve_blkref(Bref, PtM, Visited, Steps) ->
    case ((Steps >= 32) orelse
        (not ((is_list(Bref) andalso Bref =/= []) andalso (al_car(Bref) =:= 'blk-ref')))) of
        true -> Bref;
        false ->
            Bname = al_nth(1, Bref),
            Bargs = al_nth(2, Bref),
            case maps:is_key(Bname, Visited) of
                true -> Bref;
                false ->
                    Tgt = maps:get(Bname, PtM, nil),
                    case (Tgt =:= nil orelse Tgt =:= []) of
                        true -> Bref;
                        false -> case ((Bargs =:= nil orelse Bargs =:= []) andalso
                            (is_list(Tgt) andalso Tgt =/= []) andalso
                            (al_car(Tgt) =:= 'blk-ref')) of
                            true -> xa_air_opt_l_resolve_blkref(Tgt, PtM, al_put(Visited, Bname, true), al_wrap((Steps + 1)));
                            false -> case ((is_list(Bargs) andalso Bargs =/= []) andalso
                                (is_list(Tgt) andalso Tgt =/= []) andalso
                                (al_car(Tgt) =:= 'fwd-id') andalso
                                (xa_list_len(Bargs) =:= al_car(al_cdr(Tgt)))) of
                                true -> xa_air_opt_l_resolve_blkref(
                                    ['blk-ref', al_cdr(al_cdr(Tgt)), Bargs],
                                    PtM,
                                    al_put(Visited, Bname, true),
                                    al_wrap((Steps + 1))
                                );
                                false -> Bref
                            end
                        end
                    end
            end
    end.

%% Threads passthrough targets inside a single 'blk-ref or 'sw-arm operand.
xa_air_opt_l_thread_op(Opnd, PtM) ->
    case (not (is_list(Opnd) andalso Opnd =/= [])) of
        true -> [Opnd];
        false ->
            Tag = al_car(Opnd),
            case (Tag =:= 'blk-ref') of
                true -> Res = xa_air_opt_l_resolve_blkref(Opnd, PtM, #{}, 0),
                al_cons(Res, (not (Res =:= Opnd)));
                false -> case (Tag =:= 'sw-arm') of
                    true -> Bref = al_nth(2, Opnd),
                    Res_1 = xa_air_opt_l_resolve_blkref(Bref, PtM, #{}, 0),
                    case (Res_1 =:= Bref) of
                        true -> [Opnd];
                        false -> al_cons(['sw-arm', al_nth(1, Opnd), Res_1], true)
                    end;
                    false -> [Opnd]
                end
            end
    end.

%% Threads passthrough targets across an operand list for terminators or h.case instructions.
xa_air_opt_l_thread_ops(Ops, PtM, Acc, Chg) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> al_cons(lists:reverse(Acc), Chg);
        false ->
            R = xa_air_opt_l_thread_op(al_car(Ops), PtM),
            xa_air_opt_l_thread_ops(
                al_cdr(Ops),
                PtM,
                al_cons(al_car(R), Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(R) end
            )
    end.

%% Threads one `br` arm passing branch condition `cname` (known `truth-p` on this arm) into a `b1-direct` cbr block.
xa_air_opt_l_thread_br_arm(Bref, Cname, TruthP, PtM, CbrM) ->
    case (not (xa_air_v_op_tag(Bref) =:= 'blk-ref')) of
        true -> [Bref];
        false ->
            Bname = xa_air_v_op_arg1(Bref),
            Bargs = xa_air_v_op_arg2(Bref),
            case ((is_list(Bargs) andalso Bargs =/= []) andalso
                al_null(al_cdr(Bargs)) andalso
                (xa_air_v_op_tag(al_car(Bargs)) =:= var) andalso
                (xa_air_v_op_arg1(al_car(Bargs)) =:= Cname)) of
                true ->
                    Cbr = maps:get(Bname, CbrM, nil),
                    case ((not (Cbr =:= nil orelse Cbr =:= [])) andalso (al_nth(0, Cbr) =:= 'b1-direct')) of
                        true ->
                            Raw = case al_truthy(TruthP) of
                                true -> al_nth(1, Cbr);
                                false -> al_nth(2, Cbr)
                            end,
                            Res = case (al_len(PtM) =:= 0) of
                                true -> Raw;
                                false -> xa_air_opt_l_resolve_blkref(Raw, PtM, #{}, 0)
                            end,
                            al_cons(Res, true);
                        false -> [Bref]
                    end;
                false -> [Bref]
            end
    end.

%% Rewrites a jump passing a b1 or boolean-selected val, or a br arm passing its own condition, into a cbr-m join block.
xa_air_opt_l_thread_cbr_term(Term, Insts, PtM, CbrM) ->
    case ((Term =:= nil orelse Term =:= []) orelse (al_len(CbrM) =:= 0)) of
        true -> [Term];
        false ->
            Top = al_str(xa_air_term_op(Term)),
            Targs = xa_air_term_args(Term),
            case ((Top =:= "br") andalso
                (is_list(Targs) andalso Targs =/= []) andalso
                al_pairp(al_cdr(Targs)) andalso
                al_pairp(al_cdr(al_cdr(Targs))) andalso
                (xa_air_v_op_tag(al_nth(0, Targs)) =:= var)) of
                true -> Cname = xa_air_v_op_arg1(al_nth(0, Targs)),
                Tr = xa_air_opt_l_thread_br_arm(al_nth(1, Targs), Cname, true, PtM, CbrM),
                Fr = xa_air_opt_l_thread_br_arm(al_nth(2, Targs), Cname, nil, PtM, CbrM),
                case (al_truthy(al_cdr(Tr)) orelse al_truthy(al_cdr(Fr))) of
                    true ->
                        al_cons(xa_air_mk_term(
    "br",
    [al_nth(0, Targs), al_car(Tr), al_car(Fr)],
    xa_air_term_src(Term),
    xa_air_term_attrs(Term)
), true);
                    false -> [Term]
                end;
                false -> case (not ((Top =:= "jump") andalso
                    (is_list(Targs) andalso Targs =/= []) andalso
                    al_null(al_cdr(Targs)) andalso
                    (xa_air_v_op_tag(al_car(Targs)) =:= 'blk-ref'))) of
                    true -> [Term];
                    false -> Bref0 = al_car(Targs),
                    Bref = case (al_len(PtM) =:= 0) of
                        true -> Bref0;
                        false -> xa_air_opt_l_resolve_blkref(Bref0, PtM, #{}, 0)
                    end,
                    Bname = xa_air_v_op_arg1(Bref),
                    Bargs = xa_air_v_op_arg2(Bref),
                    Cbr = case ((is_list(Bargs) andalso Bargs =/= []) andalso al_null(al_cdr(Bargs))) of
                        true -> maps:get(Bname, CbrM, nil);
                        false -> nil
                    end,
                    case (Cbr =:= nil orelse Cbr =:= []) of
                        true -> [Term];
                        false ->
                            ArgOp = al_car(Bargs),
                            Ckind = al_nth(0, Cbr),
                            TRef0 = al_nth(1, Cbr),
                            FRef0 = al_nth(2, Cbr),
                            TRef = case (al_len(PtM) =:= 0) of
                                true -> TRef0;
                                false -> xa_air_opt_l_resolve_blkref(TRef0, PtM, #{}, 0)
                            end,
                            FRef = case (al_len(PtM) =:= 0) of
                                true -> FRef0;
                                false -> xa_air_opt_l_resolve_blkref(FRef0, PtM, #{}, 0)
                            end,
                            case (not (xa_air_v_op_tag(ArgOp) =:= var)) of
                                true -> [Term];
                                false -> case (Ckind =:= 'b1-direct') of
                                    true -> al_cons(xa_air_mk_term("br", [ArgOp, TRef, FRef], xa_air_term_src(Term), xa_air_term_attrs(Term)), true);
                                    false -> Si = xa_air_opt_l_scan_pred_selects(Insts, 0, al_len(Insts), #{}, #{}, ArgOp),
                                    WantNonNilForT = (Ckind =:= 'val-not-nil'),
                                    case (Si =:= nil orelse Si =:= []) of
                                        true -> [Term];
                                        false -> case ((Si =:= 'nil-val') orelse (Si =:= 'non-nil-val')) of
                                            true -> Target = case ((Si =:= 'non-nil-val') =:= WantNonNilForT) of
                                                true -> TRef;
                                                false -> FRef
                                            end,
                                            al_cons(xa_air_mk_term("jump", [Target], xa_air_term_src(Term), xa_air_term_attrs(Term)), true);
                                            false -> FlagOp = al_nth(0, Si),
                                            FlagToT = (al_nth(1, Si) =:= WantNonNilForT),
                                            al_cons(xa_air_mk_term(
    "br",
    [
        FlagOp,
        case al_truthy(FlagToT) of
            true -> TRef;
            false -> FRef
        end,
        case al_truthy(FlagToT) of
            true -> FRef;
            false -> TRef
        end
    ],
    xa_air_term_src(Term),
    xa_air_term_attrs(Term)
), true)
                                        end
                                    end
                                end
                            end
                    end
                end
            end
    end.

%% Applies conditional-branch threading first and falls back to passthrough threading on jump/br/switch terminators.
xa_air_opt_l_thread_term(Term, Insts, PtM, CbrM) ->
    case (Term =:= nil orelse Term =:= []) of
        true -> [nil];
        false ->
            Cr = xa_air_opt_l_thread_cbr_term(Term, Insts, PtM, CbrM),
            T1 = al_car(Cr),
            Cchg = al_cdr(Cr),
            case (not (Cchg =:= nil orelse Cchg =:= [])) of
                true -> al_cons(xa_air_opt_collapse_same_br(T1), true);
                false ->
                    Opstr = al_str(xa_air_term_op(T1)),
                    case ((al_len(PtM) > 0) andalso
                        ((Opstr =:= "jump") orelse (Opstr =:= "br") orelse (Opstr =:= "switch"))) of
                        true ->
                            R = xa_air_opt_l_thread_ops(xa_air_term_args(T1), PtM, nil, nil),
                            case al_null(al_cdr(R)) of
                                true -> [T1];
                                false ->
                                    Nt = xa_air_mk_term(xa_air_term_op(T1), al_car(R), xa_air_term_src(T1), xa_air_term_attrs(T1)),
                                    al_cons(case (Opstr =:= "br") of
    true -> xa_air_opt_collapse_same_br(Nt);
    false -> Nt
end, true)
                            end;
                        false -> [T1]
                    end
            end
    end.

%% Threads passthrough block references embedded inside h.case instructions within a block.
xa_air_opt_l_thread_insts(Insts, I, N, PtM, Acc, Chg) ->
    case ((I >= N) orelse (al_len(PtM) =:= 0)) of
        true ->
            case ((Chg =:= nil orelse Chg =:= []) orelse (al_len(PtM) =:= 0)) of
                true -> [Insts];
                false -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), Chg)
            end;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_inst_op(Ins),
            Ir = case ((Op =:= "h.case") orelse (Op =:= 'h.case')) of
                true ->
                    R = xa_air_opt_l_thread_ops(xa_air_inst_args(Ins), PtM, nil, nil),
                    case al_null(al_cdr(R)) of
                        true -> [Ins];
                        false ->
                            al_cons(xa_air_mk_inst(
    xa_air_inst_dsts(Ins),
    Op,
    al_car(R),
    xa_air_inst_facts(Ins),
    xa_air_inst_src(Ins),
    xa_air_inst_attrs(Ins)
), true)
                    end;
                false -> [Ins]
            end,
            xa_air_opt_l_thread_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                PtM,
                al_cons(al_car(Ir), Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(Ir) end
            )
    end.

%% Applies instruction (optional h.case scan) and terminator jump threading across every block in a function.
xa_air_opt_l_thread_blks_opt(Blocks, B, Nb, PtM, CbrM, ScanInstsP, Acc, Chg) ->
    case (B >= Nb) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), Chg);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Ir = case al_truthy(ScanInstsP) of
                true -> xa_air_opt_l_thread_insts(Insts, 0, al_len(Insts), PtM, nil, nil);
                false -> [Insts]
            end,
            Tr = xa_air_opt_l_thread_term(xa_air_blk_term(Blk), Insts, PtM, CbrM),
            Bchg = case al_cdr(Ir) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(Tr) end,
            Nblk = case (Bchg =:= nil orelse Bchg =:= []) of
                true -> Blk;
                false ->
                    xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        al_car(Ir),
                        al_car(Tr),
                        xa_air_blk_attrs(Blk)
                    )
            end,
            xa_air_opt_l_thread_blks_opt(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                PtM,
                CbrM,
                ScanInstsP,
                al_cons(Nblk, Acc),
                case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Bchg end
            )
    end.

%% Orchestrates AIR-L passthrough and boolean-select conditional jump threading, optionally skipping h.case scans.
xa_air_opt_l_jump_thread_core_opt(Blocks, ScanInstsP) ->
    Nb = al_len(Blocks),
    Maps = xa_air_opt_l_pt_cbr_maps(Blocks, Nb),
    PtM = al_car(Maps),
    CbrM = al_cdr(Maps),
    case ((al_len(PtM) =:= 0) andalso (al_len(CbrM) =:= 0)) of
        true -> [Blocks];
        false -> xa_air_opt_l_thread_blks_opt(Blocks, 0, Nb, PtM, CbrM, ScanInstsP, nil, nil)
    end.

%% Orchestrates AIR-L passthrough and boolean-select conditional jump threading over a block vector.
xa_air_opt_l_jump_thread_core(Blocks) ->
    xa_air_opt_l_jump_thread_core_opt(Blocks, true).

%% Combined AIR-L CFG cleanup pass: jump threading -> unreachable block pruning -> `!map` reverse-RPO DCE (reusing RPO & `blkidx`,
%% falling back to use-count DCE whenever handler blocks or `h.case` instructions exist).
xa_air_opt_l_cfg_dce(Fn) ->
    Blocks0 = xa_air_fn_blocks(Fn),
    Blkidx0 = xa_air_fn_blkidx(Fn),
    Tr = xa_air_opt_l_jump_thread_core(Blocks0),
    Pr = xa_air_opt_prune_unreachable_with_rpo(al_car(Tr), Blkidx0, nil),
    Pblks = al_nth(0, Pr),
    Exc = case xa_air_opt_has_handler_p(Pblks, 0, al_len(Pblks)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_opt_rpo_has_hcase_p(al_nth(3, Pr), Pblks)
    end,
    Dr = xa_air_opt_dce_after_prune(Pr, Exc),
    case (al_truthy(al_cdr(Tr)) orelse al_truthy(al_nth(2, Pr)) orelse al_truthy(al_cdr(Dr))) of
        true -> xa_air_opt_rebuild_fn_bi(Fn, al_car(Dr), al_nth(1, Pr));
        false -> Fn
    end.

%% Zero-live-range boolean constant folding for dominated `sandbox != 2` and `wp > 0` guards in AIR-L.
%% Every folded predicate becomes a compile-time b1 constant without extending any SSA live range (MIR Rule R1).
%% True for FFI runtime calls that enforce the Tier-1 `sandbox == 2` trap on entry and never mutate TC[sandbox].
xa_air_opt_l_sbpos_rt_gated_p(Rtn) ->
    ((Rtn =:= "rt_ffi_find_json_special") orelse
        (Rtn =:= "rt_ffi_skip_json_ws") orelse
        (Rtn =:= "rt_ffi_span_eq") orelse
        (Rtn =:= "rt_ffi_memeq") orelse
        (Rtn =:= "rt_ffi_copy_at") orelse
        (Rtn =:= "rt_ffi_memcpy") orelse
        (Rtn =:= "rt_ffi_memset") orelse
        (Rtn =:= "rt_ffi_read_u8") orelse
        (Rtn =:= "rt_ffi_write_u8") orelse
        (Rtn =:= "rt_ffi_read_i64") orelse
        (Rtn =:= "rt_ffi_read_i64_fx") orelse
        (Rtn =:= "rt_ffi_write_i64") orelse
        (Rtn =:= "rt_ffi_read_i32") orelse
        (Rtn =:= "rt_ffi_read_u32") orelse
        (Rtn =:= "rt_ffi_write_i32") orelse
        (Rtn =:= "rt_ffi_read_u32_be") orelse
        (Rtn =:= "rt_ffi_write_u32_be") orelse
        (Rtn =:= "rt_ffi_read_u64_be") orelse
        (Rtn =:= "rt_ffi_write_u64_be") orelse
        (Rtn =:= "rt_ffi_read_f64") orelse
        (Rtn =:= "rt_ffi_write_f64") orelse
        (Rtn =:= "rt_ffi_read_f32") orelse
        (Rtn =:= "rt_ffi_write_f32") orelse
        (Rtn =:= "rt_ffi_f64_dot_ptr_u") orelse
        (Rtn =:= "rt_ffi_parse_f64_to") orelse
        (Rtn =:= "rt_ffi_scan_copy_json_str") orelse
        (Rtn =:= "rt_ffi_parse_i64_to") orelse
        (Rtn =:= "rt_ffi_read_leb128_to") orelse
        (Rtn =:= "rt_ffi_read_zigzag_to") orelse
        (Rtn =:= "rt_ffi_read_zigzag_array") orelse
        (Rtn =:= "rt_ffi_write_leb128") orelse
        (Rtn =:= "rt_ffi_write_zigzag") orelse
        (Rtn =:= "rt_ffi_write_zigzag_from") orelse
        (Rtn =:= "rt_ffi_write_zigzag_array") orelse
        (Rtn =:= "rt_ffi_write_bytes") orelse
        (Rtn =:= "rt_ffi_write_i64_dec")).

%% True for verified call.rt targets that cannot mutate TC[sandbox] (Tier-1 FFI, read-only scan/string, pure numeric).
xa_air_opt_l_sbpos_rt_pure_p(Rtn) ->
    case xa_air_opt_l_sbpos_rt_gated_p(Rtn) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Rtn =:= "rt_b_bytes_find_json_special") orelse
                (Rtn =:= "rt_b_bytes_skip_json_ws") orelse
                (Rtn =:= "rt_b_bytes_find_byte") orelse
                (Rtn =:= "rt_b_bytes_find_byte_in") orelse
                (Rtn =:= "rt_b_bytes_find_html_special") orelse
                (Rtn =:= "rt_b_bytes_u32_at") orelse
                (Rtn =:= "rt_b_string_eq_at") orelse
                (Rtn =:= "rt_b_char_code_at") orelse
                (Rtn =:= "rt_add2") orelse
                (Rtn =:= "rt_sub2") orelse
                (Rtn =:= "rt_mul2") orelse
                (Rtn =:= "rt_add2_fold") orelse
                (Rtn =:= "rt_sub2_fold") orelse
                (Rtn =:= "rt_mul2_fold") orelse
                (Rtn =:= "rt_b_lt") orelse
                (Rtn =:= "rt_b_le") orelse
                (Rtn =:= "rt_b_gt") orelse
                (Rtn =:= "rt_b_ge") orelse
                (Rtn =:= "rt_b_eq") orelse
                (Rtn =:= "rt_f64_unbox"))
    end.

%% Allowlist of non-call AIR-L/AIR-H instructions that cannot mutate TC[sandbox] (all stores/calls clear by default).
xa_air_opt_l_sbpos_safe_op_p(Op) ->
    case (al_len(Op) < 3) of
        true -> nil;
        false ->
            C0 = al_at(Op, 0),
            C2 = al_at(Op, 2),
            case (C0 =:= 104) of
                true -> ((Op =:= "h.const") orelse
                    (Op =:= "h.refine") orelse
                    (Op =:= "h.check") orelse
                    (Op =:= "h.is") orelse
                    (Op =:= "h.copy"));
                false -> case (not (C0 =:= 108)) of
                    true -> nil;
                    false -> case (C2 =:= 97) of
                        true -> ((Op =:= "l.add") orelse (Op =:= "l.add.ovf") orelse (Op =:= "l.and"));
                        false -> case (C2 =:= 98) of
                            true -> ((Op =:= "l.bits.f64") orelse (Op =:= "l.bitcast") orelse (Op =:= "l.bswap"));
                            false -> case (C2 =:= 99) of
                                true -> ((Op =:= "l.copy") orelse
                                    (Op =:= "l.clz") orelse
                                    (Op =:= "l.ctz") orelse
                                    (Op =:= "l.cvt.f64.f32") orelse
                                    (Op =:= "l.cvt.f32.f64") orelse
                                    (Op =:= "l.cvt.f64.i64") orelse
                                    (Op =:= "l.cvt.i64.f64"));
                                false -> case (C2 =:= 101) of
                                    true -> (Op =:= "l.eq");
                                    false -> case (C2 =:= 102) of
                                        true -> ((Op =:= "l.fix.word") orelse
                                            (Op =:= "l.fadd") orelse
                                            (Op =:= "l.fsub") orelse
                                            (Op =:= "l.fmul") orelse
                                            (Op =:= "l.fdiv") orelse
                                            (Op =:= "l.feq") orelse
                                            (Op =:= "l.flt") orelse
                                            (Op =:= "l.fle") orelse
                                            (Op =:= "l.fgt") orelse
                                            (Op =:= "l.fge") orelse
                                            (Op =:= "l.fne") orelse
                                            (Op =:= "l.f64.to.i64") orelse
                                            (Op =:= "l.f64.bits") orelse
                                            (Op =:= "l.fmin") orelse
                                            (Op =:= "l.fmax") orelse
                                            (Op =:= "l.fcmp") orelse
                                            (Op =:= "l.fsqrt") orelse
                                            (Op =:= "l.ffloor") orelse
                                            (Op =:= "l.fceil") orelse
                                            (Op =:= "l.ftrunc") orelse
                                            (Op =:= "l.fma") orelse
                                            (Op =:= "l.fmsub"));
                                        false -> case (C2 =:= 103) of
                                            true -> ((Op =:= "l.gt") orelse (Op =:= "l.ge"));
                                            false -> case (C2 =:= 105) of
                                                true -> ((Op =:= "l.i64.to.ptr") orelse (Op =:= "l.i64.to.f64"));
                                                false -> case (C2 =:= 108) of
                                                    true -> ((Op =:= "l.load") orelse
                                                        (Op =:= "l.loadx") orelse
                                                        (Op =:= "l.load.imm") orelse
                                                        (Op =:= "l.lt") orelse
                                                        (Op =:= "l.le"));
                                                    false -> case (C2 =:= 109) of
                                                        true -> ((Op =:= "l.mul") orelse (Op =:= "l.mul.ovf") orelse (Op =:= "l.memcpy"));
                                                        false -> case (C2 =:= 110) of
                                                            true -> ((Op =:= "l.ne") orelse (Op =:= "l.neg") orelse (Op =:= "l.not") orelse (Op =:= "l.nop"));
                                                            false -> case (C2 =:= 111) of
                                                                true -> (Op =:= "l.or");
                                                                false -> case (C2 =:= 112) of
                                                                    true -> ((Op =:= "l.ptr.to.i64") orelse (Op =:= "l.popcnt"));
                                                                    false -> case (C2 =:= 115) of
                                                                        true -> ((Op =:= "l.sub") orelse
                                                                            (Op =:= "l.sub.ovf") orelse
                                                                            (Op =:= "l.shl") orelse
                                                                            (Op =:= "l.shr") orelse
                                                                            (Op =:= "l.sar") orelse
                                                                            (Op =:= "l.select") orelse
                                                                            (Op =:= "l.sext") orelse
                                                                            (Op =:= "l.store") orelse
                                                                            (Op =:= "l.storex"));
                                                                        false -> case (C2 =:= 116) of
                                                                            true -> ((Op =:= "l.tag") orelse (Op =:= "l.tc.load") orelse (Op =:= "l.trunc"));
                                                                            false -> case (C2 =:= 117) of
                                                                                true -> ((Op =:= "l.untag") orelse
                                                                                    (Op =:= "l.ult") orelse
                                                                                    (Op =:= "l.ule") orelse
                                                                                    (Op =:= "l.ugt") orelse
                                                                                    (Op =:= "l.uge"));
                                                                                false -> case (C2 =:= 118) of
                                                                                    true -> (Op =:= "l.val.bits");
                                                                                    false -> case (C2 =:= 120) of
                                                                                        true -> (Op =:= "l.xor");
                                                                                        false -> case (C2 =:= 122) of
                                                                                            true -> (Op =:= "l.zext");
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
    end.

%% True when an instruction is a canonical unindexed `(l.tc.load (type i64) (sym sandbox))` with no special attrs.
xa_air_opt_l_sbpos_tc_sb_p(Op, Args, Attrs) ->
    ((Op =:= "l.tc.load") andalso
        (Attrs =:= nil orelse Attrs =:= []) andalso
        (is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_null(al_cdr(al_cdr(Args))) andalso
        (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type') andalso
        (al_str(xa_air_v_op_arg1(al_car(Args))) =:= "i64") andalso
        (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-sym') andalso
        (al_str(xa_air_v_op_arg1(al_nth(1, Args))) =:= "sandbox")).

%% Returns the SSA var name when `args` holds one `'var` and one `(imm-i want)` in either order, else nil.
xa_air_opt_l_sbpos_var_imm(Args, Want) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_null(al_cdr(al_cdr(Args)))) of
        true ->
            A = al_car(Args),
            B = al_nth(1, Args),
            case ((xa_air_v_op_tag(A) =:= var) andalso
                (xa_air_v_op_tag(B) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(B) =:= Want)) of
                true -> xa_air_v_op_arg1(A);
                false -> case ((xa_air_v_op_tag(B) =:= var) andalso
                    (xa_air_v_op_tag(A) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(A) =:= Want)) of
                    true -> xa_air_v_op_arg1(B);
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Returns the SSA var name `v` for `(l.gt v (i 0))` or `(l.lt (i 0) v)`, else nil.
xa_air_opt_l_sbpos_gt0_var(Op, Args) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_null(al_cdr(al_cdr(Args)))) of
        true ->
            A = al_car(Args),
            B = al_nth(1, Args),
            case ((Op =:= "l.gt") andalso
                (xa_air_v_op_tag(A) =:= var) andalso
                (xa_air_v_op_tag(B) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(B) =:= 0)) of
                true -> xa_air_v_op_arg1(A);
                false -> case ((Op =:= "l.lt") andalso
                    (xa_air_v_op_tag(A) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(A) =:= 0) andalso
                    (xa_air_v_op_tag(B) =:= var)) of
                    true -> xa_air_v_op_arg1(B);
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Extracts an SSA var name from `(nth k args)` when the operand is `'var`, else nil. Used to record proven
%% non-null pointer slots on return from verified FFI runtime calls.
xa_air_opt_l_sbpos_nth_var_name(Args, K) ->
    N = xa_list_len(Args),
    case (K < N) of
        true ->
            A = al_nth(K, Args),
            case ((not (A =:= nil orelse A =:= [])) andalso (xa_air_v_op_tag(A) =:= var)) of
                true -> xa_air_v_op_arg1(A);
                false -> nil
            end;
        false -> nil
    end.

%% Puts `v` into `m` when `v` is non-nil; returns `m` unchanged otherwise.
xa_air_opt_l_sbpos_maybe_put(M, V) ->
    case (V =:= nil orelse V =:= []) of
        true -> M;
        false -> al_put(M, V, true)
    end.

%% Records proven (val.bits p) > 0 on canonical user-space platforms (< 2^63); never populate with weaker !=0 facts pointer arguments guaranteed on normal return from verified FFI runtime calls.
xa_air_opt_l_sbpos_rt_nz_args(Rtn, Args, ZeroM, NzM) ->
    A1 = case al_pairp(al_cdr(Args)) of
        true -> al_nth(1, Args);
        false -> nil
    end,
    P1 = case ((not (A1 =:= nil orelse A1 =:= [])) andalso (xa_air_v_op_tag(A1) =:= var)) of
        true -> xa_air_v_op_arg1(A1);
        false -> nil
    end,
    case (P1 =:= nil orelse P1 =:= []) of
        true -> NzM;
        false -> case ((Rtn =:= "rt_ffi_find_json_special") orelse
            (Rtn =:= "rt_ffi_skip_json_ws") orelse
            (Rtn =:= "rt_ffi_span_eq") orelse
            (Rtn =:= "rt_ffi_memset")) of
            true -> al_put(NzM, P1, true);
            false -> case (Rtn =:= "rt_ffi_memcpy") of
                true -> M1 = al_put(NzM, P1, true),
                A2 = case al_pairp(al_cdr(al_cdr(Args))) of
                    true -> al_nth(2, Args);
                    false -> nil
                end,
                case ((not (A2 =:= nil orelse A2 =:= [])) andalso (xa_air_v_op_tag(A2) =:= var)) of
                    true -> al_put(M1, xa_air_v_op_arg1(A2), true);
                    false -> M1
                end;
                false -> case ((Rtn =:= "rt_ffi_copy_at") orelse
                    (Rtn =:= "rt_ffi_memeq") orelse
                    (Rtn =:= "rt_ffi_write_zigzag_from") orelse
                    (Rtn =:= "rt_ffi_write_zigzag_array")) of
                    true -> M1_1 = al_put(NzM, P1, true),
                    A3 = case (al_pairp(al_cdr(al_cdr(Args))) andalso al_pairp(al_cdr(al_cdr(al_cdr(Args))))) of
                        true -> al_nth(3, Args);
                        false -> nil
                    end,
                    case ((not (A3 =:= nil orelse A3 =:= [])) andalso (xa_air_v_op_tag(A3) =:= var)) of
                        true -> al_put(M1_1, xa_air_v_op_arg1(A3), true);
                        false -> M1_1
                    end;
                    false -> case ((Rtn =:= "rt_ffi_scan_copy_json_str") orelse
                        (Rtn =:= "rt_ffi_parse_i64_to") orelse
                        (Rtn =:= "rt_ffi_parse_f64_to") orelse
                        (Rtn =:= "rt_ffi_read_leb128_to") orelse
                        (Rtn =:= "rt_ffi_read_zigzag_to") orelse
                        (Rtn =:= "rt_ffi_read_zigzag_array")) of
                        true -> M1_2 = al_put(NzM, P1, true),
                        xa_air_opt_l_sbpos_maybe_put(M1_2, xa_air_opt_l_sbpos_nth_var_name(Args, 4));
                        false -> case ((Rtn =:= "rt_ffi_read_u8") orelse
                            (Rtn =:= "rt_ffi_write_u8") orelse
                            (Rtn =:= "rt_ffi_read_i64") orelse
                            (Rtn =:= "rt_ffi_read_i64_fx") orelse
                            (Rtn =:= "rt_ffi_write_i64") orelse
                            (Rtn =:= "rt_ffi_read_i32") orelse
                            (Rtn =:= "rt_ffi_read_u32") orelse
                            (Rtn =:= "rt_ffi_write_i32") orelse
                            (Rtn =:= "rt_ffi_read_u32_be") orelse
                            (Rtn =:= "rt_ffi_write_u32_be") orelse
                            (Rtn =:= "rt_ffi_read_u64_be") orelse
                            (Rtn =:= "rt_ffi_write_u64_be") orelse
                            (Rtn =:= "rt_ffi_read_f64") orelse
                            (Rtn =:= "rt_ffi_write_f64") orelse
                            (Rtn =:= "rt_ffi_read_f32") orelse
                            (Rtn =:= "rt_ffi_write_f32") orelse
                            (Rtn =:= "rt_ffi_write_leb128") orelse
                            (Rtn =:= "rt_ffi_write_zigzag") orelse
                            (Rtn =:= "rt_ffi_write_bytes") orelse
                            (Rtn =:= "rt_ffi_write_i64_dec") orelse
                            (Rtn =:= "rt_ffi_ptr_add")) of
                            true -> al_put(NzM, P1, true);
                            false -> NzM
                        end
                    end
                end
            end
        end
    end.

%% True when a `call.rt` target is verified to return a tagged fixnum on every normal-return path.
xa_air_opt_l_sbpos_rt_fix_ret_p(Rtn) ->
    ((Rtn =:= "rt_ffi_read_u8") orelse
        (Rtn =:= "rt_ffi_read_i64_fx") orelse
        (Rtn =:= "rt_ffi_read_i32") orelse
        (Rtn =:= "rt_ffi_read_u32") orelse
        (Rtn =:= "rt_ffi_read_u32_be") orelse
        (Rtn =:= "rt_ffi_scan_copy_json_str") orelse
        (Rtn =:= "rt_ffi_parse_i64_to") orelse
        (Rtn =:= "rt_ffi_parse_f64_to") orelse
        (Rtn =:= "rt_ffi_read_leb128_to") orelse
        (Rtn =:= "rt_ffi_read_zigzag_to") orelse
        (Rtn =:= "rt_ffi_read_zigzag_array") orelse
        (Rtn =:= "rt_ffi_write_leb128") orelse
        (Rtn =:= "rt_ffi_write_zigzag") orelse
        (Rtn =:= "rt_ffi_write_zigzag_from") orelse
        (Rtn =:= "rt_ffi_write_zigzag_array") orelse
        (Rtn =:= "rt_ffi_write_bytes") orelse
        (Rtn =:= "rt_ffi_write_i64_dec") orelse
        (Rtn =:= "rt_ffi_find_json_special") orelse
        (Rtn =:= "rt_ffi_skip_json_ws")).

%% True when operand `opnd` is a proven fixnum SSA variable under `fix-v` (raw `'imm-i` immediates are never
%% treated as tagged `val` fixnums, preventing any unboxed-immediate confusion on `l.select` or block edges).
xa_air_opt_l_sbpos_op_is_fix_p(Opnd, Ptype, FixV) ->
    ((xa_air_v_op_tag(Opnd) =:= var) andalso maps:is_key(xa_air_v_op_arg1(Opnd), FixV)).

%% True for instruction forms that introduce a fresh provably-fix-tagged value: `l.fix.word`, any
%% instruction whose refinement facts already carry the "fix" bit, fixnum `h.const` / copy / refine / select,
%% or single-dst `call.rt` to a runtime routine proven to always return a tagged fixnum on normal return.
xa_air_opt_l_sbpos_def_adds_fix_p(Op, Ins, FixV) ->
    case (Op =:= "l.fix.word") of
        true -> true;
        false -> case al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(Ins), "fix")) of
            true -> true;
            false -> case (Op =:= "h.const") of
                true -> Dsts = xa_air_inst_dsts(Ins),
                Args = xa_air_inst_args(Ins),
                case (is_list(Dsts) andalso Dsts =/= []) of
                    true ->
                        case al_null(al_cdr(Dsts)) of
                            true ->
                                case (is_list(Args) andalso Args =/= []) of
                                    true ->
                                        case al_null(al_cdr(Args)) of
                                            true ->
                                                case (al_str(xa_air_v_param_type(al_car(Dsts))) =:= "val") of
                                                    true ->
                                                        case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-i') of
                                                            true ->
                                                                xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_car(Args)));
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
                false -> case ((Op =:= "h.refine") orelse (Op =:= "h.copy") orelse (Op =:= "l.copy")) of
                    true -> Args_1 = xa_air_inst_args(Ins),
                    ((is_list(Args_1) andalso Args_1 =/= []) andalso
                        (xa_air_v_op_tag(al_car(Args_1)) =:= var) andalso
                        maps:is_key(xa_air_v_op_arg1(al_car(Args_1)), FixV));
                    false -> case (Op =:= "l.select") of
                        true -> Dsts_1 = xa_air_inst_dsts(Ins),
                        Args_2 = xa_air_inst_args(Ins),
                        case (is_list(Dsts_1) andalso Dsts_1 =/= []) of
                            true ->
                                case al_null(al_cdr(Dsts_1)) of
                                    true ->
                                        case (is_list(Args_2) andalso Args_2 =/= []) of
                                            true ->
                                                case al_pairp(al_cdr(Args_2)) of
                                                    true ->
                                                        case al_pairp(al_cdr(al_cdr(Args_2))) of
                                                            true ->
                                                                begin
                                                                    Dty = xa_air_v_param_type(al_car(Dsts_1)),
                                                                    case (al_str(Dty) =:= "val") of
                                                                        true ->
                                                                            case al_truthy(xa_air_opt_l_sbpos_op_is_fix_p(al_nth(1, Args_2), Dty, FixV)) of
                                                                                true ->
                                                                                    xa_air_opt_l_sbpos_op_is_fix_p(al_nth(2, Args_2), Dty, FixV);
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
                        false -> case (Op =:= "call.rt") of
                            true -> Args_3 = xa_air_inst_args(Ins),
                            A0 = case (is_list(Args_3) andalso Args_3 =/= []) of
                                true -> al_car(Args_3);
                                false -> nil
                            end,
                            case (not (A0 =:= nil orelse A0 =:= [])) of
                                true ->
                                    case (xa_air_v_op_tag(A0) =:= 'imm-sym') of
                                        true ->
                                            xa_air_opt_l_sbpos_rt_fix_ret_p(al_str(xa_air_v_op_arg1(A0)));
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

%% Seeds the entry fix-v set from function parameters (block 0's params) that carry the "fix" refinement fact,
%% so closed-world guard-elided `i64`/fixnum params participate in the `(l.gt (l.val.bits p) 0)` fold.
xa_air_opt_l_sbpos_init_fix_v_params(Params, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            P = al_car(Params),
            xa_air_opt_l_sbpos_init_fix_v_params(
                al_cdr(Params),
                case al_truthy(xa_air_v_has_fact_p(xa_air_v_param_facts(P), "fix")) of
                    true -> al_put(Acc, xa_air_v_param_name(P), true);
                    false -> Acc
                end
            )
    end.

%% Unified in-place `!map` prescan over reachable blocks in RPO order, tracking `has-cand` and `has-sb` (`l.tc.load sandbox`).
% local
% !unique: ZeroM: !map, VbM: !map, A7M: !map, FixM: !map, NfixM: !map, Gt0M: !map
% -spec xa_air_opt_l_sbpos_prescan_u(any(), list(), any(), integer(), integer(), any(), any(), map(), map(), map(), map(), map(), map()) -> any().
xa_air_opt_l_sbpos_prescan_u(Rpo, Blocks, Insts, I, Ni, HasCand, HasSb, ZeroM, VbM, A7M, FixM, NfixM, Gt0M) ->
    case (I < Ni) of
        true -> Ins = al_at(Insts, I),
        Op0 = xa_air_inst_op(Ins),
        Op = case is_list(Op0) of
            true -> Op0;
            false -> al_str(Op0)
        end,
        C0 = case (al_len(Op) > 2) of
            true -> al_at(Op, 0);
            false -> 0
        end,
        C2 = case (al_len(Op) > 2) of
            true -> al_at(Op, 2);
            false -> 0
        end,
        case (not (((C0 =:= 104) andalso (C2 =:= 99)) orelse
            ((C0 =:= 108) andalso
                ((C2 =:= 118) orelse
                    (C2 =:= 97) orelse
                    (C2 =:= 101) orelse
                    (C2 =:= 110) orelse
                    (C2 =:= 103) orelse
                    (C2 =:= 108) orelse
                    (C2 =:= 116))))) of
            true ->
                xa_air_opt_l_sbpos_prescan_u(
                    Rpo,
                    Blocks,
                    Insts,
                    al_wrap((I + 1)),
                    Ni,
                    HasCand,
                    HasSb,
                    ZeroM,
                    VbM,
                    A7M,
                    FixM,
                    NfixM,
                    Gt0M
                );
            false ->
                Dsts = xa_air_inst_dsts(Ins),
                D0 = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                    true -> xa_air_v_dst_name(al_car(Dsts));
                    false -> nil
                end,
                Args = xa_air_inst_args(Ins),
                ZHit = ((not (D0 =:= nil orelse D0 =:= [])) andalso
                    (C0 =:= 104) andalso
                    (Op =:= "h.const") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    al_null(al_cdr(Args)) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_car(Args)) =:= 0)),
                VbHit = ((not (D0 =:= nil orelse D0 =:= [])) andalso
                    (C2 =:= 118) andalso
                    (Op =:= "l.val.bits") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    al_null(al_cdr(Args)) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= var)),
                Vb1 = case al_truthy(VbHit) of
                    true -> al_put(VbM, D0, xa_air_v_op_arg1(al_car(Args)));
                    false -> VbM
                end,
                A7v = case ((not (D0 =:= nil orelse D0 =:= [])) andalso (C2 =:= 97) andalso (Op =:= "l.and")) of
                    true -> xa_air_opt_l_sbpos_var_imm(Args, 7);
                    false -> nil
                end,
                A71 = case ((not (A7v =:= nil orelse A7v =:= [])) andalso maps:is_key(A7v, Vb1)) of
                    true -> al_put(A7M, D0, maps:get(A7v, Vb1, nil));
                    false -> A7M
                end,
                Eq0v = case ((not (D0 =:= nil orelse D0 =:= [])) andalso (C2 =:= 101) andalso (Op =:= "l.eq")) of
                    true -> xa_air_opt_l_sbpos_var_imm(Args, 0);
                    false -> nil
                end,
                FixVal = case (not (Eq0v =:= nil orelse Eq0v =:= [])) of
                    true -> maps:get(Eq0v, A71, nil);
                    false -> nil
                end,
                FixHit = (not (FixVal =:= nil orelse FixVal =:= [])),
                Ne0v = case ((not (D0 =:= nil orelse D0 =:= [])) andalso (C2 =:= 110) andalso (Op =:= "l.ne")) of
                    true -> xa_air_opt_l_sbpos_var_imm(Args, 0);
                    false -> nil
                end,
                NfixVal = case (not (Ne0v =:= nil orelse Ne0v =:= [])) of
                    true -> maps:get(Ne0v, A71, nil);
                    false -> nil
                end,
                NfixHit = (not (NfixVal =:= nil orelse NfixVal =:= [])),
                Gtv = case (((C2 =:= 103) orelse (C2 =:= 108)) andalso (not (D0 =:= nil orelse D0 =:= []))) of
                    true -> xa_air_opt_l_sbpos_gt0_var(Op, Args);
                    false -> nil
                end,
                SbHit = case (C2 =:= 116) of
                    true ->
                        xa_air_opt_l_sbpos_tc_sb_p(Op, Args, xa_air_inst_attrs(Ins));
                    false -> nil
                end,
                xa_air_opt_l_sbpos_prescan_u(
                    Rpo,
                    Blocks,
                    Insts,
                    al_wrap((I + 1)),
                    Ni,
                    case HasCand of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case SbHit of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case (not (Gtv =:= nil orelse Gtv =:= [])) of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            case FixHit of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> NfixHit end
                                    end
                            end
                    end,
                    case HasSb of AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5; _ -> SbHit end,
                    case al_truthy(ZHit) of
                        true -> al_put(ZeroM, D0, true);
                        false -> ZeroM
                    end,
                    Vb1,
                    A71,
                    case al_truthy(FixHit) of
                        true -> al_put(FixM, D0, FixVal);
                        false -> FixM
                    end,
                    case al_truthy(NfixHit) of
                        true -> al_put(NfixM, D0, NfixVal);
                        false -> NfixM
                    end,
                    case (not (Gtv =:= nil orelse Gtv =:= [])) of
                        true -> al_put(Gt0M, D0, Gtv);
                        false -> Gt0M
                    end
                )
        end;
        false -> case (Rpo =:= nil orelse Rpo =:= []) of
            true -> [HasCand, ZeroM, VbM, FixM, NfixM, Gt0M, HasSb];
            false -> Nis = xa_air_blk_insts(al_at(Blocks, al_car(Rpo))),
            xa_air_opt_l_sbpos_prescan_u(
                al_cdr(Rpo),
                Blocks,
                Nis,
                0,
                al_len(Nis),
                HasCand,
                HasSb,
                ZeroM,
                VbM,
                A7M,
                FixM,
                NfixM,
                Gt0M
            )
        end
    end.

%% Prescans all reachable blocks in RPO order using in-place `!map`s so every SSA def is seen before its uses.
xa_air_opt_l_sbpos_prescan_rpo(Rpo, Blocks, HasCand, ZeroM, VbM, A7M, FixM, NfixM, Gt0M) ->
    xa_air_opt_l_sbpos_prescan_u(Rpo, Blocks, nil, 0, 0, HasCand, nil, #{}, #{}, #{}, #{}, #{}, #{}).

%% Intersects keys of `ks` against `other`, accumulating matching entries into `acc`.
%% Unordered `map-fold` intersection of two boolean fact maps (order-independent, zero `map-keys` sort).
% local
xa_air_opt_l_sbpos_map_inter_fold(M1, Other) ->
    al_map_fold(fun(Acc, K, _V) -> case maps:is_key(K, Other) of
        true -> al_put(Acc, K, true);
        false -> Acc
    end end, #{}, M1).

%% Computes the key intersection of two boolean fact maps (every value is `t`): an operand contained in the other is
%% the result as is; otherwise the smaller map's keys are folded.
xa_air_opt_l_sbpos_map_inter(M1, M2) ->
    N1 = al_len(M1),
    N2 = al_len(M2),
    case (M1 =:= M2) of
        true -> M1;
        false -> case ((N1 =:= 0) orelse (N2 =:= 0)) of
            true -> #{};
            false -> case (N1 =< N2) of
                true -> case al_truthy(xa_air_v_set_keys_sub_p(M1, M2)) of
                    true -> M1;
                    false -> xa_air_opt_l_sbpos_map_inter_fold(M1, M2)
                end;
                false -> case al_truthy(xa_air_v_set_keys_sub_p(M2, M1)) of
                    true -> M2;
                    false -> xa_air_opt_l_sbpos_map_inter_fold(M2, M1)
                end
            end
        end
    end.

%% True when two boolean fact maps contain the exact same key set.
xa_air_opt_l_sbpos_map_eq_p(M1, M2) ->
    case (al_len(M1) =:= al_len(M2)) of true -> xa_air_v_set_keys_sub_p(M1, M2); false -> nil end.

%% Lattice meet of two dataflow states (`'top` is the identity element).
xa_air_opt_l_sbpos_meet(S1, S2) ->
    case ((S1 =:= top) orelse (S1 =:= S2)) of
        true -> S2;
        false -> case (S2 =:= top) of
            true -> S1;
            false -> [
                case al_truthy(al_nth(0, S1)) of true -> al_nth(0, S2); false -> nil end,
                xa_air_opt_l_sbpos_map_inter(al_nth(1, S1), al_nth(1, S2)),
                xa_air_opt_l_sbpos_map_inter(al_nth(2, S1), al_nth(2, S2)),
                xa_air_opt_l_sbpos_map_inter(al_nth(3, S1), al_nth(3, S2)),
                xa_air_opt_l_sbpos_map_inter(al_nth(4, S1), al_nth(4, S2))
            ]
        end
    end.

%% Exact structural equality on two concrete dataflow states (for fixpoint convergence).
xa_air_opt_l_sbpos_state_eq_p(S1, S2) ->
    case (S1 =:= S2) of
        true -> true;
        false -> case ((S1 =:= top) orelse (S2 =:= top)) of
            true -> nil;
            false -> case (al_nth(0, S1) =:= al_nth(0, S2)) of
                true ->
                    case al_truthy(xa_air_opt_l_sbpos_map_eq_p(al_nth(1, S1), al_nth(1, S2))) of
                        true ->
                            case al_truthy(xa_air_opt_l_sbpos_map_eq_p(al_nth(2, S1), al_nth(2, S2))) of
                                true ->
                                    case al_truthy(xa_air_opt_l_sbpos_map_eq_p(al_nth(3, S1), al_nth(3, S2))) of
                                        true ->
                                            xa_air_opt_l_sbpos_map_eq_p(al_nth(4, S1), al_nth(4, S2));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% Transfers `(sb-not2 pos-m pos-v nz-v fix-v)` plus intra-block `sb-loads`/`sb-eq2s` across one block's instructions.
xa_air_opt_l_sbpos_xfer_insts(Insts, I, N, Sb, PosM, PosV, NzV, FixV, SbLoads, SbEq2s, ZeroM) ->
    case (I >= N) of
        true -> al_cons([Sb, PosM, PosV, NzV, FixV], SbEq2s);
        false ->
            Ins = al_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Dsts = xa_air_inst_dsts(Ins),
            D0 = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            Args = xa_air_inst_args(Ins),
            Attrs = xa_air_inst_attrs(Ins),
            FixV_1 = case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                al_truthy(xa_air_opt_l_sbpos_def_adds_fix_p(Op, Ins, FixV))) of
                true -> al_put(FixV, D0, true);
                false -> FixV
            end,
            case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                (Op =:= "call.rt") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                true -> Rtn = al_str(xa_air_v_op_arg1(al_car(Args))),
                Nz1 = xa_air_opt_l_sbpos_rt_nz_args(Rtn, Args, ZeroM, NzV),
                case al_truthy(xa_air_opt_l_sbpos_rt_gated_p(Rtn)) of
                    true -> xa_air_opt_l_sbpos_xfer_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        true,
                        PosM,
                        PosV,
                        Nz1,
                        FixV_1,
                        SbLoads,
                        SbEq2s,
                        ZeroM
                    );
                    false -> case al_truthy(xa_air_opt_l_sbpos_rt_pure_p(Rtn)) of
                        true -> xa_air_opt_l_sbpos_xfer_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Sb,
                            PosM,
                            PosV,
                            Nz1,
                            FixV_1,
                            SbLoads,
                            SbEq2s,
                            ZeroM
                        );
                        false -> xa_air_opt_l_sbpos_xfer_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            nil,
                            PosM,
                            PosV,
                            Nz1,
                            FixV_1,
                            #{},
                            #{},
                            ZeroM
                        )
                    end
                end;
                false -> case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                    al_truthy(xa_air_opt_l_sbpos_tc_sb_p(Op, Args, Attrs))) of
                    true -> xa_air_opt_l_sbpos_xfer_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Sb,
                        PosM,
                        PosV,
                        NzV,
                        FixV_1,
                        al_put(SbLoads, D0, true),
                        SbEq2s,
                        ZeroM
                    );
                    false -> case ((not (D0 =:= nil orelse D0 =:= [])) andalso (Op =:= "l.eq")) of
                        true -> Sbm = xa_air_opt_l_sbpos_var_imm(Args, 2),
                        Eq1 = case ((not (Sbm =:= nil orelse Sbm =:= [])) andalso maps:is_key(Sbm, SbLoads)) of
                            true -> al_put(SbEq2s, D0, true);
                            false -> SbEq2s
                        end,
                        xa_air_opt_l_sbpos_xfer_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Sb,
                            PosM,
                            PosV,
                            NzV,
                            FixV_1,
                            SbLoads,
                            Eq1,
                            ZeroM
                        );
                        false -> case al_truthy(xa_air_opt_l_sbpos_safe_op_p(Op)) of
                            true -> xa_air_opt_l_sbpos_xfer_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Sb,
                                PosM,
                                PosV,
                                NzV,
                                FixV_1,
                                SbLoads,
                                SbEq2s,
                                ZeroM
                            );
                            false -> xa_air_opt_l_sbpos_xfer_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                nil,
                                PosM,
                                PosV,
                                NzV,
                                FixV_1,
                                #{},
                                #{},
                                ZeroM
                            )
                        end
                    end
                end
            end
    end.

%% Removes all block-parameter names in `params` from `fix-v` (conservative fallback for unmatched/mismatched edges).
xa_air_opt_l_sbpos_del_params(Params, FixV) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> FixV;
        false ->
            Pn = xa_air_v_param_name(al_car(Params)),
            xa_air_opt_l_sbpos_del_params(
                al_cdr(Params),
                case maps:is_key(Pn, FixV) of
                    true -> maps:remove(Pn, FixV);
                    false -> FixV
                end
            )
    end.

%% Simultaneously binds `params` from incoming `eargs` against snapshot `old-fix`, setting proven-fix params and
%% clearing non-fix params so backedges cannot retain stale loop-header facts from prior fixpoint iterations.
xa_air_opt_l_sbpos_bind_params_loop(Params, Eargs, OldFix, CurFix) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> CurFix;
        false ->
            P = al_car(Params),
            Pn = xa_air_v_param_name(P),
            Pt = xa_air_v_param_type(P),
            Ok = case xa_air_v_has_fact_p(xa_air_v_param_facts(P), "fix") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_opt_l_sbpos_op_is_fix_p(al_car(Eargs), Pt, OldFix)
            end,
            Nf = case al_truthy(Ok) of
                true -> al_put(CurFix, Pn, true);
                false -> case maps:is_key(Pn, CurFix) of
                    true -> maps:remove(Pn, CurFix);
                    false -> CurFix
                end
            end,
            xa_air_opt_l_sbpos_bind_params_loop(al_cdr(Params), al_cdr(Eargs), OldFix, Nf)
    end.

%% Applies incoming edge argument list `eargs` to target block parameters `bparams` on state `st`.
xa_air_opt_l_sbpos_with_edge_params(St, Bparams, Eargs) ->
    case (Bparams =:= nil orelse Bparams =:= []) of
        true -> St;
        false ->
            OldFx = al_nth(4, St),
            NewFx = case (xa_list_len(Bparams) =:= xa_list_len(Eargs)) of
                true -> xa_air_opt_l_sbpos_bind_params_loop(Bparams, Eargs, OldFx, OldFx);
                false -> xa_air_opt_l_sbpos_del_params(Bparams, OldFx)
            end,
            [al_nth(0, St), al_nth(1, St), al_nth(2, St), al_nth(3, St), NewFx]
    end.

%% Conservatively clears all `bparams` from `st`'s `fix-v` when no matching edge-argument list is available.
xa_air_opt_l_sbpos_clear_edge_params(St, Bparams) ->
    case (Bparams =:= nil orelse Bparams =:= []) of
        true -> St;
        false ->
            [
                al_nth(0, St),
                al_nth(1, St),
                al_nth(2, St),
                al_nth(3, St),
                xa_air_opt_l_sbpos_del_params(Bparams, al_nth(4, St))
            ]
    end.

%% Refines a `br` predecessor's exit state for its true (`is-true-p=t`) or false arm when `bt != bf`.
xa_air_opt_l_sbpos_br_arm_state(OutPair, COp, IsTrueP, Bt, Bf, Info) ->
    St = al_car(OutPair),
    SbEq2s = al_cdr(OutPair),
    case ((not (xa_air_v_op_tag(COp) =:= var)) orelse
        (Bt =:= nil orelse Bt =:= []) orelse
        (Bf =:= nil orelse Bf =:= []) orelse
        (Bt =:= Bf)) of
        true -> St;
        false ->
            Cn = xa_air_v_op_arg1(COp),
            Sb = al_nth(0, St),
            PosM = al_nth(1, St),
            PosV = al_nth(2, St),
            NzV = al_nth(3, St),
            FixV = al_nth(4, St),
            VbM = al_nth(2, Info),
            FixM = al_nth(3, Info),
            Gt0M = al_nth(5, Info),
            case (not al_truthy(IsTrueP)) of
                true ->
                    case maps:is_key(Cn, SbEq2s) of
                        true -> [true, PosM, PosV, NzV, FixV];
                        false -> St
                    end;
                false ->
                    Gv = maps:get(Cn, Gt0M, nil),
                    Gp = case (Gv =:= nil orelse Gv =:= []) of
                        true -> nil;
                        false -> maps:get(Gv, VbM, nil)
                    end,
                    Pos1 = case (Gv =:= nil orelse Gv =:= []) of
                        true -> PosM;
                        false -> al_put(PosM, Gv, true)
                    end,
                    Pv1 = case (Gp =:= nil orelse Gp =:= []) of
                        true -> PosV;
                        false -> al_put(PosV, Gp, true)
                    end,
                    Nz1 = case (Gp =:= nil orelse Gp =:= []) of
                        true -> NzV;
                        false -> al_put(NzV, Gp, true)
                    end,
                    Fp = maps:get(Cn, FixM, nil),
                    Fx1 = case (Fp =:= nil orelse Fp =:= []) of
                        true -> FixV;
                        false -> al_put(FixV, Fp, true)
                    end,
                    [Sb, Pos1, Pv1, Nz1, Fx1]
            end
    end.

%% Meets all `switch` outgoing arms targeting `dst-b` (with their edge argument lists) into `acc`, returning `(cons acc hit-p)`.
xa_air_opt_l_sbpos_meet_sw_edges(Sargs, St, Blkidx, DstB, Bparams, Acc, HitP) ->
    case (Sargs =:= nil orelse Sargs =:= []) of
        true -> al_cons(Acc, HitP);
        false ->
            A = al_car(Sargs),
            Tag = xa_air_v_op_tag(A),
            Bref = case (Tag =:= 'blk-ref') of
                true -> A;
                false -> case (Tag =:= 'sw-arm') of
                    true -> xa_air_v_op_arg2(A);
                    false -> nil
                end
            end,
            case ((not (Bref =:= nil orelse Bref =:= [])) andalso
                (xa_air_v_op_tag(Bref) =:= 'blk-ref') andalso
                (maps:get(xa_air_v_op_arg1(Bref), Blkidx, nil) =:= DstB)) of
                true ->
                    xa_air_opt_l_sbpos_meet_sw_edges(
                        al_cdr(Sargs),
                        St,
                        Blkidx,
                        DstB,
                        Bparams,
                        xa_air_opt_l_sbpos_meet(
                            Acc,
                            xa_air_opt_l_sbpos_with_edge_params(St, Bparams, xa_air_v_op_arg2(Bref))
                        ),
                        true
                    );
                false -> xa_air_opt_l_sbpos_meet_sw_edges(al_cdr(Sargs), St, Blkidx, DstB, Bparams, Acc, HitP)
            end
    end.

%% Meets every outgoing CFG edge from one predecessor `term` targeting `dst-b`, refining branch guards before
%% binding `bparams` from each edge's argument list (handling multi-edge `br`/`switch` joins soundly).
xa_air_opt_l_sbpos_meet_pred_edges(OutPair, Term, Blkidx, Info, DstB, Bparams, Acc) ->
    St = al_car(OutPair),
    Top = case (Term =:= nil orelse Term =:= []) of
        true -> "";
        false -> al_str(xa_air_term_op(Term))
    end,
    Targs = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    case ((Top =:= "jump") andalso
        (is_list(Targs) andalso Targs =/= []) andalso
        (xa_air_v_op_tag(al_car(Targs)) =:= 'blk-ref') andalso
        (maps:get(xa_air_v_op_arg1(al_car(Targs)), Blkidx, nil) =:= DstB)) of
        true -> xa_air_opt_l_sbpos_meet(
            Acc,
            xa_air_opt_l_sbpos_with_edge_params(St, Bparams, xa_air_v_op_arg2(al_car(Targs)))
        );
        false -> case ((Top =:= "br") andalso
            (is_list(Targs) andalso Targs =/= []) andalso
            al_pairp(al_cdr(Targs)) andalso
            al_pairp(al_cdr(al_cdr(Targs)))) of
            true -> COp = al_nth(0, Targs),
            BtOp = al_nth(1, Targs),
            BfOp = al_nth(2, Targs),
            Bt = case (xa_air_v_op_tag(BtOp) =:= 'blk-ref') of
                true -> maps:get(xa_air_v_op_arg1(BtOp), Blkidx, nil);
                false -> nil
            end,
            Bf = case (xa_air_v_op_tag(BfOp) =:= 'blk-ref') of
                true -> maps:get(xa_air_v_op_arg1(BfOp), Blkidx, nil);
                false -> nil
            end,
            HitT = (Bt =:= DstB),
            HitF = (Bf =:= DstB),
            Acc1 = case al_truthy(HitT) of
                true ->
                    xa_air_opt_l_sbpos_meet(
                        Acc,
                        xa_air_opt_l_sbpos_with_edge_params(
                            xa_air_opt_l_sbpos_br_arm_state(OutPair, COp, true, Bt, Bf, Info),
                            Bparams,
                            xa_air_v_op_arg2(BtOp)
                        )
                    );
                false -> Acc
            end,
            Acc2 = case al_truthy(HitF) of
                true ->
                    xa_air_opt_l_sbpos_meet(
                        Acc1,
                        xa_air_opt_l_sbpos_with_edge_params(
                            xa_air_opt_l_sbpos_br_arm_state(OutPair, COp, nil, Bt, Bf, Info),
                            Bparams,
                            xa_air_v_op_arg2(BfOp)
                        )
                    );
                false -> Acc1
            end,
            case (al_truthy(HitT) orelse al_truthy(HitF)) of
                true -> Acc2;
                false -> xa_air_opt_l_sbpos_meet(Acc, xa_air_opt_l_sbpos_clear_edge_params(St, Bparams))
            end;
            false -> case ((Top =:= "switch") andalso (is_list(Targs) andalso Targs =/= [])) of
                true -> R = xa_air_opt_l_sbpos_meet_sw_edges(al_cdr(Targs), St, Blkidx, DstB, Bparams, Acc, nil),
                case al_truthy(al_cdr(R)) of
                    true -> al_car(R);
                    false -> xa_air_opt_l_sbpos_meet(Acc, xa_air_opt_l_sbpos_clear_edge_params(St, Bparams))
                end;
                false -> xa_air_opt_l_sbpos_meet(Acc, xa_air_opt_l_sbpos_clear_edge_params(St, Bparams))
            end
        end
    end.

%% Meets incoming edge states from predecessor list `ps` into accumulator `acc` (`'top` until a visited pred is seen).
xa_air_opt_l_sbpos_meet_preds(Ps, DstB, Bparams, Blocks, OutM, Blkidx, Info, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            P = al_car(Ps),
            Op = maps:get(P, OutM, nil),
            case (Op =:= nil orelse Op =:= []) of
                true -> xa_air_opt_l_sbpos_meet_preds(al_cdr(Ps), DstB, Bparams, Blocks, OutM, Blkidx, Info, Acc);
                false ->
                    xa_air_opt_l_sbpos_meet_preds(
                        al_cdr(Ps),
                        DstB,
                        Bparams,
                        Blocks,
                        OutM,
                        Blkidx,
                        Info,
                        xa_air_opt_l_sbpos_meet_pred_edges(
                            Op,
                            xa_air_blk_term(al_at(Blocks, P)),
                            Blkidx,
                            Info,
                            DstB,
                            Bparams,
                            Acc
                        )
                    )
            end
    end.

%% Entry/handler/unreachable fallback: carries the per-fn `init-fix-v` seeded from (facts fix) params so
%% immutable parameter facts hold on every reachable block including handlers.
xa_air_opt_l_sbpos_bot_init(InitFixV) ->
    [nil, #{}, #{}, #{}, InitFixV].

%% Fast transfer over one block when `has-sb == nil` and `gt0-m` is empty: only tracks `fix-v` additions (zero map allocs).
% local
% -spec xa_air_opt_l_sbpos_xfer_fix_only(any(), integer(), integer(), any()) -> any().
xa_air_opt_l_sbpos_xfer_fix_only(Insts, I, N, FixV) ->
    case (I >= N) of
        true -> FixV;
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            D0 = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            case (D0 =:= nil orelse D0 =:= []) of
                true -> xa_air_opt_l_sbpos_xfer_fix_only(Insts, al_wrap((I + 1)), N, FixV);
                false ->
                    Op0 = xa_air_inst_op(Ins),
                    Op = case is_list(Op0) of
                        true -> Op0;
                        false -> al_str(Op0)
                    end,
                    xa_air_opt_l_sbpos_xfer_fix_only(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        case al_truthy(xa_air_opt_l_sbpos_def_adds_fix_p(Op, Ins, FixV)) of
                            true -> al_put(FixV, D0, true);
                            false -> FixV
                        end
                    )
            end
    end.

%% Fused `!map` (`in-m`) bounded optimistic fixpoint solver (up to `max-iter` RPO sweeps).
% local
% !unique: InM: !map
% -spec xa_air_opt_l_sbpos_fix_u(any(), any(), any(), any(), any(), any(), any(), any(), any(), map(), any(), any()) -> any().
xa_air_opt_l_sbpos_fix_u(Iter, MaxIter, FullRpo, Rpo, Blocks, Preds, Blkidx, Info, InitBot, InM, OutM, Chg) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> case (not al_truthy(Chg)) of
            true -> al_cons(InM, OutM);
            false -> case (al_wrap((Iter + 1)) >= MaxIter) of
                true -> nil;
                false -> xa_air_opt_l_sbpos_fix_u(
                    al_wrap((Iter + 1)),
                    MaxIter,
                    FullRpo,
                    FullRpo,
                    Blocks,
                    Preds,
                    Blkidx,
                    Info,
                    InitBot,
                    InM,
                    OutM,
                    nil
                )
            end
        end;
        false -> B = al_car(Rpo),
        Ps = maps:get(B, Preds, nil),
        Bparams = case (B =:= 0) of
            true -> nil;
            false -> xa_air_blk_params(al_at(Blocks, B))
        end,
        StIn0 = case ((B =:= 0) orelse (Ps =:= handler) orelse (Ps =:= nil orelse Ps =:= [])) of
            true -> InitBot;
            false -> M = xa_air_opt_l_sbpos_meet_preds(Ps, B, Bparams, Blocks, OutM, Blkidx, Info, top),
            case (M =:= top) of
                true -> InitBot;
                false -> M
            end
        end,
        StIn = case (Bparams =:= nil orelse Bparams =:= []) of
            true -> StIn0;
            false ->
                [
                    al_nth(0, StIn0),
                    al_nth(1, StIn0),
                    al_nth(2, StIn0),
                    al_nth(3, StIn0),
                    xa_air_opt_l_sbpos_init_fix_v_params(Bparams, al_nth(4, StIn0))
                ]
        end,
        PrevIn = maps:get(B, InM, nil),
        Bchg = ((PrevIn =:= nil orelse PrevIn =:= []) orelse
            (not al_truthy(xa_air_opt_l_sbpos_state_eq_p(PrevIn, StIn)))),
        Insts = xa_air_blk_insts(al_at(Blocks, B)),
        FixOnly = ((not al_truthy(al_nth(6, Info))) andalso (al_len(al_nth(5, Info)) =:= 0)),
        OutPair = case (al_truthy(Bchg) orelse al_null(maps:get(B, OutM, nil))) of
            true ->
                case al_truthy(FixOnly) of
                    true ->
                        Fx1 = xa_air_opt_l_sbpos_xfer_fix_only(Insts, 0, al_len(Insts), al_nth(4, StIn)),
                        al_cons(case (Fx1 =:= al_nth(4, StIn)) of
    true -> StIn;
    false -> [nil, al_nth(1, StIn), al_nth(2, StIn), al_nth(3, StIn), Fx1]
end, #{});
                    false ->
                        xa_air_opt_l_sbpos_xfer_insts(
                            Insts,
                            0,
                            al_len(Insts),
                            al_nth(0, StIn),
                            al_nth(1, StIn),
                            al_nth(2, StIn),
                            al_nth(3, StIn),
                            al_nth(4, StIn),
                            #{},
                            #{},
                            al_nth(1, Info)
                        )
                end;
            false -> maps:get(B, OutM, nil)
        end,
        xa_air_opt_l_sbpos_fix_u(
            Iter,
            MaxIter,
            FullRpo,
            al_cdr(Rpo),
            Blocks,
            Preds,
            Blkidx,
            Info,
            InitBot,
            case al_truthy(Bchg) of
                true -> al_put(InM, B, StIn);
                false -> InM
            end,
            case al_truthy(Bchg) of
                true -> al_put(OutM, B, OutPair);
                false -> OutM
            end,
            case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Bchg end
        )
    end.

%% Bounded optimistic fixpoint solver (up to `max-iter` RPO sweeps); returns `(cons in-m out-m)` or nil.
xa_air_opt_l_sbpos_fixpoint(Iter, MaxIter, Rpo, Blocks, Preds, Blkidx, Info, InitBot, InM, OutM) ->
    case (Iter >= MaxIter) of
        true -> nil;
        false ->
            xa_air_opt_l_sbpos_fix_u(
                Iter,
                MaxIter,
                Rpo,
                Rpo,
                Blocks,
                Preds,
                Blkidx,
                Info,
                InitBot,
                case (al_len(InM) =:= 0) of
                    true -> #{};
                    false -> xa_air_copy_to_umap(maps:keys(InM), InM, #{})
                end,
                OutM,
                nil
            )
    end.

%% True when `(signed-i64 v) > 0` is guaranteed by `pos-m`, `pos-v`, or `nz-v` + `fix-v`.
xa_air_opt_l_sbpos_pos_proven_p(V, PosM, PosV, NzV, FixV, VbM) ->
    case maps:is_key(V, PosM) of
        true -> true;
        false ->
            P = maps:get(V, VbM, nil),
            case (P =:= nil orelse P =:= []) of
                true -> nil;
                false -> (maps:is_key(P, PosV) orelse (maps:is_key(P, NzV) andalso maps:is_key(P, FixV)))
            end
    end.

%% Rewrites one block's instructions using the converged entry state, folding proven `sandbox == 2` and `v > 0` tests.
xa_air_opt_l_sbpos_rw_insts(Insts, I, N, Sb, PosM, PosV, NzV, FixV, SbLoads, Info, FoldedB1, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Insts
                end,
                FoldedB1,
                Chg
            ];
        false ->
            Ins = al_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Dsts = xa_air_inst_dsts(Ins),
            D0 = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            Args = xa_air_inst_args(Ins),
            Attrs = xa_air_inst_attrs(Ins),
            ZeroM = al_nth(1, Info),
            VbM = al_nth(2, Info),
            FixV_1 = case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                al_truthy(xa_air_opt_l_sbpos_def_adds_fix_p(Op, Ins, FixV))) of
                true -> al_put(FixV, D0, true);
                false -> FixV
            end,
            case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                al_truthy(Sb) andalso
                (Op =:= "l.eq") andalso
                al_truthy(begin
                    Sbm = xa_air_opt_l_sbpos_var_imm(Args, 2),
                    ((not (Sbm =:= nil orelse Sbm =:= [])) andalso maps:is_key(Sbm, SbLoads))
                end)) of
                true -> Acc0 = case al_truthy(Chg) of
                    true -> Acc;
                    false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                end,
                Nins = xa_air_opt_l_b1_fold_inst(Dsts, xa_air_inst_src(Ins), Attrs, nil),
                xa_air_opt_l_sbpos_rw_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    Sb,
                    PosM,
                    PosV,
                    NzV,
                    FixV_1,
                    SbLoads,
                    Info,
                    al_put(FoldedB1, D0, '$alien:sym:false'),
                    al_cons(Nins, Acc0),
                    true
                );
                false -> case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                    al_truthy(begin
                        Gv = xa_air_opt_l_sbpos_gt0_var(Op, Args),
                        case (not (Gv =:= nil orelse Gv =:= [])) of
                            true ->
                                xa_air_opt_l_sbpos_pos_proven_p(Gv, PosM, PosV, NzV, FixV_1, VbM);
                            false -> nil
                        end
                    end)) of
                    true -> Acc0_1 = case al_truthy(Chg) of
                        true -> Acc;
                        false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                    end,
                    Nins_1 = xa_air_opt_l_b1_fold_inst(Dsts, xa_air_inst_src(Ins), Attrs, true),
                    xa_air_opt_l_sbpos_rw_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Sb,
                        PosM,
                        PosV,
                        NzV,
                        FixV_1,
                        SbLoads,
                        Info,
                        al_put(FoldedB1, D0, '$alien:sym:true'),
                        al_cons(Nins_1, Acc0_1),
                        true
                    );
                    false -> case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                        al_truthy(begin
                            FixM = al_nth(3, Info),
                            Fv = maps:get(D0, FixM, nil),
                            ((not (Fv =:= nil orelse Fv =:= [])) andalso maps:is_key(Fv, FixV_1))
                        end)) of
                        true -> Acc0_2 = case al_truthy(Chg) of
                            true -> Acc;
                            false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                        end,
                        Nins_2 = xa_air_opt_l_b1_fold_inst(Dsts, xa_air_inst_src(Ins), Attrs, true),
                        xa_air_opt_l_sbpos_rw_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Sb,
                            PosM,
                            PosV,
                            NzV,
                            FixV_1,
                            SbLoads,
                            Info,
                            al_put(FoldedB1, D0, '$alien:sym:true'),
                            al_cons(Nins_2, Acc0_2),
                            true
                        );
                        false -> case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                            al_truthy(begin
                                NfixM = al_nth(4, Info),
                                Nfv = maps:get(D0, NfixM, nil),
                                ((not (Nfv =:= nil orelse Nfv =:= [])) andalso maps:is_key(Nfv, FixV_1))
                            end)) of
                            true -> Acc0_3 = case al_truthy(Chg) of
                                true -> Acc;
                                false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                            end,
                            Nins_3 = xa_air_opt_l_b1_fold_inst(Dsts, xa_air_inst_src(Ins), Attrs, nil),
                            xa_air_opt_l_sbpos_rw_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Sb,
                                PosM,
                                PosV,
                                NzV,
                                FixV_1,
                                SbLoads,
                                Info,
                                al_put(FoldedB1, D0, '$alien:sym:false'),
                                al_cons(Nins_3, Acc0_3),
                                true
                            );
                            false -> case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                                (Op =:= "call.rt") andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                                true -> Rtn = al_str(xa_air_v_op_arg1(al_car(Args))),
                                Nz1 = xa_air_opt_l_sbpos_rt_nz_args(Rtn, Args, ZeroM, NzV),
                                Sb1 = case al_truthy(xa_air_opt_l_sbpos_rt_gated_p(Rtn)) of
                                    true -> true;
                                    false -> case al_truthy(xa_air_opt_l_sbpos_rt_pure_p(Rtn)) of
                                        true -> Sb;
                                        false -> nil
                                    end
                                end,
                                Sl1 = case al_truthy(xa_air_opt_l_sbpos_rt_pure_p(Rtn)) of
                                    true -> SbLoads;
                                    false -> #{}
                                end,
                                xa_air_opt_l_sbpos_rw_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    Sb1,
                                    PosM,
                                    PosV,
                                    Nz1,
                                    FixV_1,
                                    Sl1,
                                    Info,
                                    FoldedB1,
                                    case al_truthy(Chg) of
                                        true -> al_cons(Ins, Acc);
                                        false -> Acc
                                    end,
                                    Chg
                                );
                                false -> case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                                    al_truthy(xa_air_opt_l_sbpos_tc_sb_p(Op, Args, Attrs))) of
                                    true -> xa_air_opt_l_sbpos_rw_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        Sb,
                                        PosM,
                                        PosV,
                                        NzV,
                                        FixV_1,
                                        al_put(SbLoads, D0, true),
                                        Info,
                                        FoldedB1,
                                        case al_truthy(Chg) of
                                            true -> al_cons(Ins, Acc);
                                            false -> Acc
                                        end,
                                        Chg
                                    );
                                    false -> case al_truthy(xa_air_opt_l_sbpos_safe_op_p(Op)) of
                                        true -> xa_air_opt_l_sbpos_rw_insts(
                                            Insts,
                                            al_wrap((I + 1)),
                                            N,
                                            Sb,
                                            PosM,
                                            PosV,
                                            NzV,
                                            FixV_1,
                                            SbLoads,
                                            Info,
                                            FoldedB1,
                                            case al_truthy(Chg) of
                                                true -> al_cons(Ins, Acc);
                                                false -> Acc
                                            end,
                                            Chg
                                        );
                                        false -> xa_air_opt_l_sbpos_rw_insts(
                                            Insts,
                                            al_wrap((I + 1)),
                                            N,
                                            nil,
                                            PosM,
                                            PosV,
                                            NzV,
                                            FixV_1,
                                            #{},
                                            Info,
                                            FoldedB1,
                                            case al_truthy(Chg) of
                                                true -> al_cons(Ins, Acc);
                                                false -> Acc
                                            end,
                                            Chg
                                        )
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Rewrites all reachable blocks in RPO order using the converged dataflow states and folds `br` on folded b1s.
xa_air_opt_l_sbpos_rw_rpo(Rpo, Blocks, InM, Info, FoldedB1, BlksM) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> BlksM;
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            St = maps:get(B, InM, nil),
            Insts = xa_air_blk_insts(Blk),
            Rr = xa_air_opt_l_sbpos_rw_insts(
                Insts,
                0,
                al_len(Insts),
                al_nth(0, St),
                al_nth(1, St),
                al_nth(2, St),
                al_nth(3, St),
                al_nth(4, St),
                #{},
                Info,
                FoldedB1,
                nil,
                nil
            ),
            Ninsts = al_nth(0, Rr),
            Fb1 = al_nth(1, Rr),
            Ichg = al_nth(2, Rr),
            Term = xa_air_blk_term(Blk),
            Nterm = case (al_len(Fb1) =:= 0) of
                true -> Term;
                false -> xa_air_opt_cfold_term(Term, Fb1)
            end,
            Tchg = (not (Nterm =:= Term)),
            Bm1 = case (al_truthy(Ichg) orelse al_truthy(Tchg)) of
                true ->
                    al_put(BlksM, B, xa_air_mk_blk(
    xa_air_blk_id(Blk),
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    Ninsts,
    Nterm,
    xa_air_blk_attrs(Blk)
));
                false -> BlksM
            end,
            xa_air_opt_l_sbpos_rw_rpo(al_cdr(Rpo), Blocks, InM, Info, Fb1, Bm1)
    end.

%% Copies `blocks[0..nb)` into a list with `extra` appended.
xa_air_opt_l_append_blks(Blocks, I, Nb, Extra, Acc) ->
    case (I >= Nb) of
        true -> xa_air_list_to_vec(xa_append_fast(lists:reverse(Acc), Extra));
        false -> xa_air_opt_l_append_blks(Blocks, al_wrap((I + 1)), Nb, Extra, al_cons(al_at(Blocks, I), Acc))
    end.

%% True when operand list `ops` references SSA name `v1` or `v2` (strictly tail-recursive worklist).
xa_air_opt_l_sbpos_ops_use2_p(Ops, V1, V2) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false ->
            O = al_car(Ops),
            Tg = xa_air_v_op_tag(O),
            case ((Tg =:= var) andalso
                al_truthy(begin
                    Nm = xa_air_v_op_arg1(O),
                    ((Nm =:= V1) orelse (Nm =:= V2))
                end)) of
                true -> true;
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_opt_l_sbpos_ops_use2_p(xa_append_fast(xa_air_v_op_arg2(O), al_cdr(Ops)), V1, V2);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_opt_l_sbpos_ops_use2_p(al_cons(xa_air_v_op_arg2(O), al_cdr(Ops)), V1, V2);
                        false -> xa_air_opt_l_sbpos_ops_use2_p(al_cdr(Ops), V1, V2)
                    end
                end
            end
    end.

%% True when any instruction in `insts[i..n)` references SSA name `v1` or `v2`.
% local
xa_air_opt_l_sbpos_insts_use2_p(Insts, I, N, V1, V2) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_air_opt_l_sbpos_ops_use2_p(xa_air_inst_args(al_at(Insts, I)), V1, V2)) of
            true -> true;
            false -> xa_air_opt_l_sbpos_insts_use2_p(Insts, al_wrap((I + 1)), N, V1, V2)
        end
    end.

%% True when any name in `(name ...)` entry list `es` starts with `pfx` or equals `v1` or `v2` (allocation-free prefix
%% test: this scan runs over every SSA definition once per sandbox-peeling candidate header).
% local
xa_air_opt_l_sbpos_entries_hit_p(Es, Pfx, Pn, V1, V2) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> nil;
        false ->
            Nm = al_car(al_car(Es)),
            case ((Nm =:= V1) orelse
                (Nm =:= V2) orelse
                (is_list(Nm) andalso (al_len(Nm) >= Pn) andalso al_truthy(string_eq_at(Nm, 0, Pfx)))) of
                true -> true;
                false -> xa_air_opt_l_sbpos_entries_hit_p(al_cdr(Es), Pfx, Pn, V1, V2)
            end
    end.

%% True when any instruction in `insts[i..n)` defines a name hitting `pfx`/`v1`/`v2`.
% local
xa_air_opt_l_sbpos_insts_def_hit_p(Insts, I, N, Pfx, Pn, V1, V2) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_air_opt_l_sbpos_entries_hit_p(xa_air_inst_dsts(al_at(Insts, I)), Pfx, Pn, V1, V2)) of
            true -> true;
            false -> xa_air_opt_l_sbpos_insts_def_hit_p(Insts, al_wrap((I + 1)), N, Pfx, Pn, V1, V2)
        end
    end.

%% True when any block in `blocks[i..nb)` defines an SSA param/dst colliding with `pfx`/`v1`/`v2`.
xa_air_opt_l_sbpos_ssa_clash_p(Blocks, I, Nb, Pfx, Pn, V1, V2) ->
    case (I >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, I),
            Insts = xa_air_blk_insts(Blk),
            case (al_truthy(xa_air_opt_l_sbpos_entries_hit_p(xa_air_blk_params(Blk), Pfx, Pn, V1, V2)) orelse
                al_truthy(xa_air_opt_l_sbpos_insts_def_hit_p(Insts, 0, al_len(Insts), Pfx, Pn, V1, V2))) of
                true -> true;
                false -> xa_air_opt_l_sbpos_ssa_clash_p(Blocks, al_wrap((I + 1)), Nb, Pfx, Pn, V1, V2)
            end
    end.

%% True when any block other than `skip-b` references `v1` or `v2`.
xa_air_opt_l_sbpos_used_other_p(Blocks, I, Nb, SkipB, V1, V2) ->
    case (I >= Nb) of
        true -> nil;
        false -> case (I =:= SkipB) of
            true -> xa_air_opt_l_sbpos_used_other_p(Blocks, al_wrap((I + 1)), Nb, SkipB, V1, V2);
            false -> Blk = al_at(Blocks, I),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            case (al_truthy(xa_air_opt_l_sbpos_insts_use2_p(Insts, 0, al_len(Insts), V1, V2)) orelse
                ((not (Term =:= nil orelse Term =:= [])) andalso
                    al_truthy(xa_air_opt_l_sbpos_ops_use2_p(xa_air_term_args(Term), V1, V2)))) of
                true -> true;
                false -> xa_air_opt_l_sbpos_used_other_p(Blocks, al_wrap((I + 1)), Nb, SkipB, V1, V2)
            end
        end
    end.

%% Scans `insts[i..n)` skipping pure ops (`xa-air-opt-l-sbpos-safe-op-p`) for a leading sandbox-gated `call.rt`.
% local
xa_air_opt_l_sbpos_lead_gated_call_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            case (((Op =:= "call.rt") orelse (Op =:= "tailcall.rt")) andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                true -> xa_air_opt_l_sbpos_rt_gated_p(al_str(xa_air_v_op_arg1(al_car(Args))));
                false -> case al_truthy(xa_air_opt_l_sbpos_safe_op_p(Op)) of
                    true -> xa_air_opt_l_sbpos_lead_gated_call_p(Insts, al_wrap((I + 1)), N);
                    false -> nil
                end
            end
    end.

%% True when block `lt-idx` unconditionally raises a Tier-1 sandbox capability trap when `sandbox == 2`.
xa_air_opt_l_sbpos_is_sbtrap_blk_p(Blocks, LtIdx) ->
    case (LtIdx =:= nil orelse LtIdx =:= []) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, LtIdx),
            Insts = xa_air_blk_insts(Blk),
            N = al_len(Insts),
            Term = xa_air_blk_term(Blk),
            case ((N =:= 0) andalso
                (not (Term =:= nil orelse Term =:= [])) andalso
                (al_str(xa_air_term_op(Term)) =:= "trap") andalso
                al_pairp(xa_air_term_args(Term)) andalso
                (xa_air_v_op_tag(al_car(xa_air_term_args(Term))) =:= 'imm-sym') andalso
                (al_str(xa_air_v_op_arg1(al_car(xa_air_term_args(Term)))) =:= "cap")) of
                true -> true;
                false -> case (N >= 1) of
                    true -> xa_air_opt_l_sbpos_lead_gated_call_p(Insts, 0, N);
                    false -> nil
                end
            end
    end.

%% Inspects all incoming edges from `ps` into `dst-b`: returns `(cons has-t has-nil)` if every edge is `jump`/`br`
%% with computed exit state, else `nil`.
xa_air_opt_l_sbpos_pred_sb_mix(Ps, DstB, Blocks, OutM, Blkidx, Info, HasT, HasNil) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true ->
            case (al_truthy(HasT) andalso al_truthy(HasNil)) of
                true -> al_cons(HasT, HasNil);
                false -> nil
            end;
        false ->
            P = al_car(Ps),
            Op = maps:get(P, OutM, nil),
            Term = xa_air_blk_term(al_at(Blocks, P)),
            Top = case (Term =:= nil orelse Term =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Term))
            end,
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            case (Op =:= nil orelse Op =:= []) of
                true -> nil;
                false -> case ((Top =:= "jump") andalso
                    (is_list(Targs) andalso Targs =/= []) andalso
                    (xa_air_v_op_tag(al_car(Targs)) =:= 'blk-ref') andalso
                    (maps:get(xa_air_v_op_arg1(al_car(Targs)), Blkidx, nil) =:= DstB)) of
                    true -> Sb = al_nth(0, al_car(Op)),
                    xa_air_opt_l_sbpos_pred_sb_mix(
                        al_cdr(Ps),
                        DstB,
                        Blocks,
                        OutM,
                        Blkidx,
                        Info,
                        case HasT of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Sb end,
                        case HasNil of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                (not al_truthy(Sb))
                        end
                    );
                    false -> case ((Top =:= "br") andalso
                        (is_list(Targs) andalso Targs =/= []) andalso
                        al_pairp(al_cdr(Targs)) andalso
                        al_pairp(al_cdr(al_cdr(Targs)))) of
                        true -> COp = al_nth(0, Targs),
                        Bt = case (xa_air_v_op_tag(al_nth(1, Targs)) =:= 'blk-ref') of
                            true -> maps:get(xa_air_v_op_arg1(al_nth(1, Targs)), Blkidx, nil);
                            false -> nil
                        end,
                        Bf = case (xa_air_v_op_tag(al_nth(2, Targs)) =:= 'blk-ref') of
                            true -> maps:get(xa_air_v_op_arg1(al_nth(2, Targs)), Blkidx, nil);
                            false -> nil
                        end,
                        Ht = (Bt =:= DstB),
                        Hf = (Bf =:= DstB),
                        Sbt = case al_truthy(Ht) of
                            true -> al_nth(0, xa_air_opt_l_sbpos_br_arm_state(Op, COp, true, Bt, Bf, Info));
                            false -> nil
                        end,
                        Sbf = case al_truthy(Hf) of
                            true -> al_nth(0, xa_air_opt_l_sbpos_br_arm_state(Op, COp, nil, Bt, Bf, Info));
                            false -> nil
                        end,
                        case (not (al_truthy(Ht) orelse al_truthy(Hf))) of
                            true -> nil;
                            false ->
                                xa_air_opt_l_sbpos_pred_sb_mix(
                                    al_cdr(Ps),
                                    DstB,
                                    Blocks,
                                    OutM,
                                    Blkidx,
                                    Info,
                                    case HasT of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            case case al_truthy(Ht) of true -> Sbt; false -> nil end of
                                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                _ ->
                                                    case al_truthy(Hf) of true -> Sbf; false -> nil end
                                            end
                                    end,
                                    case HasNil of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case case al_truthy(Ht) of true -> (not al_truthy(Sbt)); false -> nil end of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case al_truthy(Hf) of true -> (not al_truthy(Sbf)); false -> nil end
                                            end
                                    end
                                )
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% Builds fresh pre-check block params and forwarding var args mirroring `bparams`.
xa_air_opt_l_sbpos_mk_pre_params(Bparams, Pfx, K, Pacc, Aacc) ->
    case (Bparams =:= nil orelse Bparams =:= []) of
        true -> al_cons(lists:reverse(Pacc), lists:reverse(Aacc));
        false ->
            P = al_car(Bparams),
            Qnm = (Pfx ++ al_str(K)),
            Pt = xa_air_v_param_type(P),
            Pf = xa_air_v_param_facts(P),
            Qp = case (Pf =:= nil orelse Pf =:= []) of
                true -> [Qnm, Pt];
                false -> [Qnm, Pt, Pf]
            end,
            xa_air_opt_l_sbpos_mk_pre_params(
                al_cdr(Bparams),
                Pfx,
                al_wrap((K + 1)),
                al_cons(Qp, Pacc),
                al_cons([var, Qnm], Aacc)
            )
    end.

%% Redirects `sb == nil` edges targeting `dst-b` inside predecessor `p` to `pre-name`.
xa_air_opt_l_sbpos_redir_preds(Ps, DstB, PreName, Blocks, OutM, Blkidx, Info, BlksM) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> BlksM;
        false ->
            P = al_car(Ps),
            Blk = begin
                M = maps:get(P, BlksM, nil),
                case (M =:= nil orelse M =:= []) of
                    true -> al_at(Blocks, P);
                    false -> M
                end
            end,
            Op = maps:get(P, OutM, nil),
            Term = xa_air_blk_term(Blk),
            Top = al_str(xa_air_term_op(Term)),
            Targs = xa_air_term_args(Term),
            Nterm = case (Top =:= "jump") of
                true -> case (al_truthy(al_nth(0, al_car(Op))) orelse
                    (not ((is_list(Targs) andalso Targs =/= []) andalso
                        (xa_air_v_op_tag(al_car(Targs)) =:= 'blk-ref') andalso
                        (maps:get(xa_air_v_op_arg1(al_car(Targs)), Blkidx, nil) =:= DstB)))) of
                    true -> Term;
                    false ->
                        xa_air_mk_term(
                            "jump",
                            [['blk-ref', PreName, xa_air_v_op_arg2(al_car(Targs))]],
                            xa_air_term_src(Term),
                            xa_air_term_attrs(Term)
                        )
                end;
                false -> case (Top =:= "br") of
                    true -> COp = al_nth(0, Targs),
                    BtOp = al_nth(1, Targs),
                    BfOp = al_nth(2, Targs),
                    Bt = maps:get(xa_air_v_op_arg1(BtOp), Blkidx, nil),
                    Bf = maps:get(xa_air_v_op_arg1(BfOp), Blkidx, nil),
                    Rt = ((Bt =:= DstB) andalso
                        (not al_truthy(al_nth(0, xa_air_opt_l_sbpos_br_arm_state(Op, COp, true, Bt, Bf, Info))))),
                    Rf = ((Bf =:= DstB) andalso
                        (not al_truthy(al_nth(0, xa_air_opt_l_sbpos_br_arm_state(Op, COp, nil, Bt, Bf, Info))))),
                    case (al_truthy(Rt) orelse al_truthy(Rf)) of
                        true ->
                            xa_air_mk_term(
                                "br",
                                [
                                    COp,
                                    case al_truthy(Rt) of
                                        true -> ['blk-ref', PreName, xa_air_v_op_arg2(BtOp)];
                                        false -> BtOp
                                    end,
                                    case al_truthy(Rf) of
                                        true -> ['blk-ref', PreName, xa_air_v_op_arg2(BfOp)];
                                        false -> BfOp
                                    end
                                ],
                                xa_air_term_src(Term),
                                xa_air_term_attrs(Term)
                            );
                        false -> Term
                    end;
                    false -> Term
                end
            end,
            xa_air_opt_l_sbpos_redir_preds(
                al_cdr(Ps),
                DstB,
                PreName,
                Blocks,
                OutM,
                Blkidx,
                Info,
                case (Nterm =:= Term) of
                    true -> BlksM;
                    false ->
                        al_put(BlksM, P, xa_air_mk_blk(
                    xa_air_blk_id(Blk),
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    xa_air_blk_insts(Blk),
                    Nterm,
                    xa_air_blk_attrs(Blk)
                ))
                end
            )
    end.

%% Finds the first loop-header sandbox-check block with mixed `sb == nil` (entry) and `sb == t` (back-edge)
%% predecessors and peels a pre-check block on entry edges so back-edges skip `tc.load sandbox` (W12C).
% local
xa_air_opt_l_sbpos_try_split_loop(Rpo, Blocks, Preds, InM, OutM, Blkidx, Info, Nb) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> nil;
        false ->
            B = al_car(Rpo),
            St = maps:get(B, InM, nil),
            Ps = maps:get(B, Preds, nil),
            case ((B =:= 0) orelse
                (St =:= nil orelse St =:= []) orelse
                al_truthy(al_nth(0, St)) orelse
                (Ps =:= handler) orelse
                (not (is_list(Ps) andalso Ps =/= [])) orelse
                (not al_pairp(al_cdr(Ps)))) of
                true -> xa_air_opt_l_sbpos_try_split_loop(al_cdr(Rpo), Blocks, Preds, InM, OutM, Blkidx, Info, Nb);
                false ->
                    Blk = al_at(Blocks, B),
                    Bn = xa_air_blk_name(Blk),
                    Insts = xa_air_blk_insts(Blk),
                    Term = xa_air_blk_term(Blk),
                    PreName = ("__sbpre_" ++ al_str(Nb)),
                    TrpName = ("__sbtrp_" ++ al_str(Nb)),
                    Ppfx = ("__sbp_" ++ al_str(Nb) ++ "_"),
                    VSb2 = ("__sbv_" ++ al_str(Nb)),
                    VEq2 = ("__sbe_" ++ al_str(Nb)),
                    case ((not (al_len(Insts) =:= 2)) orelse
                        (Term =:= nil orelse Term =:= []) orelse
                        (not (al_str(xa_air_term_op(Term)) =:= "br")) orelse
                        maps:is_key(PreName, Blkidx) orelse
                        maps:is_key(TrpName, Blkidx)) of
                        true -> xa_air_opt_l_sbpos_try_split_loop(al_cdr(Rpo), Blocks, Preds, InM, OutM, Blkidx, Info, Nb);
                        false ->
                            I0 = al_at(Insts, 0),
                            I1 = al_at(Insts, 1),
                            D0s = xa_air_inst_dsts(I0),
                            D1s = xa_air_inst_dsts(I1),
                            Vsb = case ((is_list(D0s) andalso D0s =/= []) andalso al_null(al_cdr(D0s))) of
                                true -> xa_air_v_dst_name(al_car(D0s));
                                false -> nil
                            end,
                            Veq = case ((is_list(D1s) andalso D1s =/= []) andalso al_null(al_cdr(D1s))) of
                                true -> xa_air_v_dst_name(al_car(D1s));
                                false -> nil
                            end,
                            Targs = xa_air_term_args(Term),
                            COp = al_nth(0, Targs),
                            BtOp = al_nth(1, Targs),
                            BfOp = al_nth(2, Targs),
                            case ((not (Vsb =:= nil orelse Vsb =:= [])) andalso
                                (not (Veq =:= nil orelse Veq =:= [])) andalso
                                al_truthy(xa_air_opt_l_sbpos_tc_sb_p(al_str(xa_air_inst_op(I0)), xa_air_inst_args(I0), xa_air_inst_attrs(I0))) andalso
                                (al_str(xa_air_inst_op(I1)) =:= "l.eq") andalso
                                (xa_air_opt_l_sbpos_var_imm(xa_air_inst_args(I1), 2) =:= Vsb) andalso
                                (xa_air_v_op_tag(COp) =:= var) andalso
                                (xa_air_v_op_arg1(COp) =:= Veq) andalso
                                (xa_air_v_op_tag(BtOp) =:= 'blk-ref') andalso
                                (xa_air_v_op_tag(BfOp) =:= 'blk-ref') andalso
                                (not (xa_air_v_op_arg1(BtOp) =:= Bn)) andalso
                                (not (xa_air_v_op_arg1(BfOp) =:= Bn)) andalso
                                (not (xa_air_v_op_arg1(BtOp) =:= xa_air_v_op_arg1(BfOp))) andalso
                                al_truthy(xa_air_opt_l_sbpos_is_sbtrap_blk_p(Blocks, maps:get(xa_air_v_op_arg1(BtOp), Blkidx, nil))) andalso
                                (not al_truthy(xa_air_opt_l_sbpos_ops_use2_p(xa_air_v_op_arg2(BtOp), Vsb, Veq))) andalso
                                (not al_truthy(xa_air_opt_l_sbpos_ops_use2_p(xa_air_v_op_arg2(BfOp), Vsb, Veq))) andalso
                                (not al_truthy(xa_air_opt_l_sbpos_used_other_p(Blocks, 0, Nb, B, Vsb, Veq))) andalso
                                (not al_null(xa_air_opt_l_sbpos_pred_sb_mix(Ps, B, Blocks, OutM, Blkidx, Info, nil, nil))) andalso
                                (not al_truthy(xa_air_opt_l_sbpos_ssa_clash_p(Blocks, 0, Nb, Ppfx, al_len(Ppfx), VSb2, VEq2)))) of
                                true ->
                                    Pp = xa_air_opt_l_sbpos_mk_pre_params(xa_air_blk_params(Blk), Ppfx, 0, nil, nil),
                                    Pi0 = xa_air_mk_inst(
                                        [[VSb2, "i64"]],
                                        "l.tc.load",
                                        [['imm-type', "i64"], ['imm-sym', "sandbox"]],
                                        nil,
                                        nil,
                                        nil
                                    ),
                                    Pi1 = xa_air_mk_inst([[VEq2, "b1"]], "l.eq", [[var, VSb2], ['imm-i', 2]], nil, nil, nil),
                                    Pterm = xa_air_mk_term(
                                        "br",
                                        [[var, VEq2], ['blk-ref', TrpName, nil], ['blk-ref', Bn, al_cdr(Pp)]],
                                        nil,
                                        nil
                                    ),
                                    BPre = xa_air_mk_blk(Nb, PreName, al_car(Pp), xa_air_list_to_vec([Pi0, Pi1]), Pterm, nil),
                                    BTrp = xa_air_mk_blk(
                                        al_wrap((Nb + 1)),
                                        TrpName,
                                        nil,
                                        xa_air_list_to_vec(nil),
                                        xa_air_mk_term("trap", [['imm-sym', "cap"]], nil, nil),
                                        ["cold"]
                                    ),
                                    BNew = xa_air_mk_blk(
                                        xa_air_blk_id(Blk),
                                        Bn,
                                        xa_air_blk_params(Blk),
                                        xa_air_list_to_vec(nil),
                                        xa_air_mk_term("jump", [BfOp], xa_air_term_src(Term), xa_air_term_attrs(Term)),
                                        xa_air_blk_attrs(Blk)
                                    ),
                                    Bm0 = xa_air_opt_l_sbpos_redir_preds(Ps, B, PreName, Blocks, OutM, Blkidx, Info, al_put(#{}, B, BNew)),
                                    Merged = xa_air_opt_h_merge_blks(Blocks, 0, Nb, Bm0, nil),
                                    xa_air_opt_l_append_blks(Merged, 0, Nb, [BPre, BTrp], nil);
                                false -> xa_air_opt_l_sbpos_try_split_loop(al_cdr(Rpo), Blocks, Preds, InM, OutM, Blkidx, Info, Nb)
                            end
                    end
            end
    end.

%% Forward dataflow pass folding dominated `sandbox == 2` and `wp > 0` guards to compile-time b1 constants,
%% plus W12C loop-header sandbox pre-check peeling when entry has `sb=nil` and back-edges prove `sb=t`.
xa_air_opt_l_sb_pos_core(Blocks, Blkidx, RrOpt, HasHnd, HasHcase) ->
    Nb = al_len(Blocks),
    case ((Nb =< 1) orelse al_truthy(HasHcase)) of
        true -> [Blocks];
        false ->
            Rr = case (RrOpt =:= nil orelse RrOpt =:= []) of
                true -> xa_air_opt_blks_rpo_opt(Blocks, Blkidx, HasHnd);
                false -> RrOpt
            end,
            Rpo = al_car(Rr),
            Info = xa_air_opt_l_sbpos_prescan_rpo(Rpo, Blocks, nil, #{}, #{}, #{}, #{}, #{}, #{}),
            case (not al_truthy(al_nth(0, Info))) of
                true -> [Blocks];
                false ->
                    Preds = xa_air_opt_gvn_preds_opt(
                        Rpo,
                        Blocks,
                        Blkidx,
                        #{},
                        case HasHnd of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> HasHcase end
                    ),
                    case (Preds =:= nil orelse Preds =:= []) of
                        true -> [Blocks];
                        false ->
                            InitFixV = xa_air_opt_l_sbpos_init_fix_v_params(xa_air_blk_params(al_at(Blocks, 0)), #{}),
                            InitBot = xa_air_opt_l_sbpos_bot_init(InitFixV),
                            Fxp = xa_air_opt_l_sbpos_fixpoint(0, 12, Rpo, Blocks, Preds, Blkidx, Info, InitBot, #{}, #{}),
                            case (Fxp =:= nil orelse Fxp =:= []) of
                                true -> [Blocks];
                                false ->
                                    InM = al_car(Fxp),
                                    OutM = al_cdr(Fxp),
                                    BlksM = xa_air_opt_l_sbpos_rw_rpo(Rpo, Blocks, InM, Info, #{}, #{}),
                                    case (al_len(BlksM) > 0) of
                                        true -> al_cons(xa_air_opt_h_merge_blks(Blocks, 0, Nb, BlksM, nil), true);
                                        false -> case (not al_truthy(al_nth(6, Info))) of
                                            true -> [Blocks];
                                            false -> Cands = xa_air_opt_l_sbpos_split_cands(Rpo, Blocks, Preds, InM, OutM, Blkidx, Info, nil),
                                            S1 = case (Cands =:= nil orelse Cands =:= []) of
                                                true -> nil;
                                                false -> xa_air_opt_l_sbpos_try_split_loop(Cands, Blocks, Preds, InM, OutM, Blkidx, Info, Nb)
                                            end,
                                            Sblks = case (al_truthy(S1) orelse (Cands =:= nil orelse Cands =:= [])) of
                                                true -> S1;
                                                false -> xa_air_opt_l_sbpos_try_split_hdr(Cands, Blocks, Preds, InM, OutM, Blkidx, Info, Nb)
                                            end,
                                            case (Sblks =:= nil orelse Sblks =:= []) of
                                                true -> [Blocks];
                                                false -> al_cons(Sblks, true)
                                            end
                                        end
                                    end
                            end
                    end
            end
    end.

%% Push every incoming `'var` argument at slot `j` across `edges` onto `(wl . m)` when not yet visited.
% local
xa_air_opt_l_sc_push_edges(Edges, J, Wl, M) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> al_cons(Wl, M);
        false ->
            Ea = al_car(Edges),
            Arg = case (J < xa_list_len(Ea)) of
                true -> al_nth(J, Ea);
                false -> nil
            end,
            case ((not (Arg =:= nil orelse Arg =:= [])) andalso (xa_air_v_op_tag(Arg) =:= var)) of
                true ->
                    An = xa_air_v_op_arg1(Arg),
                    case maps:is_key(An, M) of
                        true -> xa_air_opt_l_sc_push_edges(al_cdr(Edges), J, Wl, M);
                        false -> xa_air_opt_l_sc_push_edges(al_cdr(Edges), J, al_cons(An, Wl), al_put(M, An, true))
                    end;
                false -> xa_air_opt_l_sc_push_edges(al_cdr(Edges), J, Wl, M)
            end
    end.

%% Full O(V+E) backward worklist closure from mutating base vars across both `h.refine` origins and CFG block-param
%% edges (`in-edges-m`), guaranteeing no single or composed substitution can feed an immutable value to `l.store.wb`,
%% `l.memcpy`, or `l.memset`.
% local
xa_air_opt_l_sc_mut_wl(Wl, M, Valtbl, OrigBlocks, InEdgesM) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> M;
        false ->
            Vn = al_car(Wl),
            Rest = al_cdr(Wl),
            Ri = xa_air_v_refine_info(Vn, Valtbl, OrigBlocks),
            P1 = case ((not (Ri =:= nil orelse Ri =:= [])) andalso
                (not al_null(al_car(Ri))) andalso
                (not maps:is_key(al_car(Ri), M))) of
                true -> al_cons(al_cons(al_car(Ri), Rest), al_put(M, al_car(Ri), true));
                false -> al_cons(Rest, M)
            end,
            Ve = maps:get(Vn, Valtbl, nil),
            case ((not (Ve =:= nil orelse Ve =:= [])) andalso (al_str(al_nth(5, Ve)) =:= "param")) of
                true ->
                    B = al_nth(3, Ve),
                    Edges = maps:get(B, InEdgesM, nil),
                    J = case (Edges =:= nil orelse Edges =:= []) of
                        true -> -1;
                        false -> xa_air_h2l_bparam_pos(xa_air_blk_params(al_at(OrigBlocks, B)), Vn, 0)
                    end,
                    P2 = case (J >= 0) of
                        true -> xa_air_opt_l_sc_push_edges(Edges, J, al_car(P1), al_cdr(P1));
                        false -> P1
                    end,
                    xa_air_opt_l_sc_mut_wl(al_car(P2), al_cdr(P2), Valtbl, OrigBlocks, InEdgesM);
                false -> xa_air_opt_l_sc_mut_wl(al_car(P1), al_cdr(P1), Valtbl, OrigBlocks, InEdgesM)
            end
    end.

%% Collect direct `'var` base operands of `l.store.wb`/`l.memcpy`/`l.memset` in instructions `[i, ni)` onto `(wl . m)`.
% local
xa_air_opt_l_sc_seed_insts(Insts, I, Ni, Wl, M) ->
    case (I >= Ni) of
        true -> al_cons(Wl, M);
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Base = case (Op =:= "l.store.wb") of
                true -> al_nth(1, xa_air_v_mem_operands(Args));
                false -> case ((Op =:= "l.memcpy") orelse (Op =:= "l.memset")) of
                    true -> case (is_list(Args) andalso Args =/= []) of
                        true -> al_car(Args);
                        false -> nil
                    end;
                    false -> nil
                end
            end,
            case ((not (Base =:= nil orelse Base =:= [])) andalso (xa_air_v_op_tag(Base) =:= var)) of
                true ->
                    Bn = xa_air_v_op_arg1(Base),
                    case maps:is_key(Bn, M) of
                        true -> xa_air_opt_l_sc_seed_insts(Insts, al_wrap((I + 1)), Ni, Wl, M);
                        false -> xa_air_opt_l_sc_seed_insts(Insts, al_wrap((I + 1)), Ni, al_cons(Bn, Wl), al_put(M, Bn, true))
                    end;
                false -> xa_air_opt_l_sc_seed_insts(Insts, al_wrap((I + 1)), Ni, Wl, M)
            end
    end.

%% Scan all blocks `[b, nb)` once to collect initial mutating base seeds.
% local
xa_air_opt_l_sc_seed_blks(Blocks, B, Nb, Wl, M) ->
    case (B >= Nb) of
        true -> al_cons(Wl, M);
        false ->
            Is = xa_air_blk_insts(al_at(Blocks, B)),
            P = xa_air_opt_l_sc_seed_insts(Is, 0, al_len(Is), Wl, M),
            xa_air_opt_l_sc_seed_blks(Blocks, al_wrap((B + 1)), Nb, al_car(P), al_cdr(P))
    end.

%% Compute once per function the backward closure of all SSA vars that can reach `l.store.wb`/`l.memcpy`/`l.memset`.
xa_air_opt_l_sc_build_mut_set(OrigBlocks, InEdgesM, Valtbl) ->
    Seeds = xa_air_opt_l_sc_seed_blks(OrigBlocks, 0, al_len(OrigBlocks), nil, #{}),
    case al_null(al_car(Seeds)) of
        true -> al_cdr(Seeds);
        false -> xa_air_opt_l_sc_mut_wl(al_car(Seeds), al_cdr(Seeds), Valtbl, OrigBlocks, InEdgesM)
    end.

%% True when substituting `pname` with `root-nm` preserves AIR verifier immutability rules: always true for non-immutable
%% values, and also true for immediate scalar constants (`fix`, `nil` tag 7, or `symbol` such as `t`) provided `pname`
%% is not in `mut-m`.
xa_air_opt_l_sc_imm_ok_p(Pname, RootNm, Ve, Valtbl, OrigBlocks, MutM) ->
    case (not al_truthy(xa_air_v_val_immutable_p(RootNm, Valtbl, OrigBlocks))) of
        true -> true;
        false ->
            case (not maps:is_key(Pname, MutM)) of
                true ->
                    begin
                        Vf = al_nth(2, Ve),
                        case xa_air_opt_tags_has_p(Vf, "fix") of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case begin
                                    Tf = xa_air_v_get_fact(Vf, "tag"),
                                    ((is_list(Tf) andalso Tf =/= []) andalso (al_cdr(Tf) =:= 7))
                                end of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        begin
                                            Kf = xa_air_v_get_fact(Vf, "kind"),
                                            ((is_list(Kf) andalso Kf =/= []) andalso (al_str(al_cdr(Kf)) =:= "symbol"))
                                        end
                                end
                        end
                    end;
                false -> nil
            end
    end.

%% Fold `(l.storex (type T) base (l.add idx (i k)) (i sc) [(i d)] val)` to `(l.storex (type T) base idx (i sc) (i k*sc+d) val)`.
%% Requires null `facts`/`attrs` so no index-dependent attribute can become stale.
xa_word_l_fold_storex_add(Args, Facts, Isrc, Attrs, DefM) ->
    N = xa_list_len(Args),
    case ((not (Facts =:= nil orelse Facts =:= [])) orelse
        (not (Attrs =:= nil orelse Attrs =:= [])) orelse
        (N < 5) orelse
        (N > 6) orelse
        (not (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-type')) orelse
        (not (xa_air_v_op_tag(al_nth(2, Args)) =:= var)) orelse
        (not (xa_air_v_op_tag(al_nth(3, Args)) =:= 'imm-i'))) of
        true -> nil;
        false ->
            Di = maps:get(xa_air_v_op_arg1(al_nth(2, Args)), DefM, nil),
            case ((Di =:= nil orelse Di =:= []) orelse
                (not (al_car(Di) =:= 'add-imm')) orelse
                (not (xa_air_v_op_tag(al_nth(1, Di)) =:= var))) of
                true -> nil;
                false ->
                    K = al_nth(2, Di),
                    Sc = xa_air_v_op_arg1(al_nth(3, Args)),
                    D = case (N =:= 6) of
                        true ->
                            case (xa_air_v_op_tag(al_nth(4, Args)) =:= 'imm-i') of
                                true -> xa_air_v_op_arg1(al_nth(4, Args));
                                false -> nil
                            end;
                        false -> 0
                    end,
                    ValOp = case (N =:= 6) of
                        true -> al_nth(5, Args);
                        false -> al_nth(4, Args)
                    end,
                    case ((D =:= nil orelse D =:= []) orelse
                        (not is_number(K)) orelse
                        is_float(K) orelse
                        (not al_truthy(xa_air_s3_fixnum_p(Sc))) orelse
                        (Sc < 1) orelse
                        (Sc > 8) orelse
                        (K < -268435456) orelse
                        (K > 268435456)) of
                        true -> nil;
                        false ->
                            Comb = ((K * Sc) + D),
                            case ((Comb >= 0) andalso (Comb =< 2147483647)) of
                                true ->
                                    xa_air_mk_inst(
                                        nil,
                                        "l.storex",
                                        [al_nth(0, Args), al_nth(1, Args), al_nth(1, Di), al_nth(3, Args), ['imm-i', Comb], ValOp],
                                        Facts,
                                        Isrc,
                                        Attrs
                                    );
                                false -> nil
                            end
                    end
            end
    end.

%% Extract exact non-negative `(len-is K)` constant from a fact list, or nil.
% local
xa_air_dp_len_is_fact(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Fs)) andalso
            (al_str(al_car(al_car(Fs))) =:= "len-is") andalso
            al_pairp(al_cdr(al_car(Fs))) andalso
            is_number(al_nth(1, al_car(Fs))) andalso
            (not is_float(al_nth(1, al_car(Fs)))) andalso
            (al_nth(1, al_car(Fs)) >= 0) andalso
            (al_nth(1, al_car(Fs)) =< 1125899906842623)) of
            true -> al_nth(1, al_car(Fs));
            false -> xa_air_dp_len_is_fact(al_cdr(Fs))
        end
    end.

%% True when `fs` proves a vector kind whose element count lives at tagged offset `+3`.
% local
xa_air_dp_vec_kind_p(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Fs)) andalso
            (al_str(al_car(al_car(Fs))) =:= "kind") andalso
            al_pairp(al_cdr(al_car(Fs))) andalso
            al_truthy(begin
                K = al_str(al_nth(1, al_car(Fs))),
                ((K =:= "vec") orelse
                    (K =:= "i64-vec") orelse
                    (K =:= "i32-vec") orelse
                    (K =:= "f64-vec") orelse
                    (K =:= "f32-vec") orelse
                    (K =:= "u8-vec"))
            end)) of
            true -> true;
            false -> xa_air_dp_vec_kind_p(al_cdr(Fs))
        end
    end.

%% True when `fs` proves a packed vector kind (excluding plain `vec` which admits raw structs 120/152) whose element count always lives at `+3`.
% local
xa_air_dp_packed_vec_kind_p(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Fs)) andalso
            (al_str(al_car(al_car(Fs))) =:= "kind") andalso
            al_pairp(al_cdr(al_car(Fs))) andalso
            al_truthy(begin
                K = al_str(al_nth(1, al_car(Fs))),
                ((K =:= "i64-vec") orelse
                    (K =:= "i32-vec") orelse
                    (K =:= "f64-vec") orelse
                    (K =:= "f32-vec") orelse
                    (K =:= "u8-vec"))
            end)) of
            true -> true;
            false -> xa_air_dp_packed_vec_kind_p(al_cdr(Fs))
        end
    end.

%% Largest power-of-two factor <= 2^16 dividing nonzero mask `m` (so every value matching `m` is a multiple of it).
% -spec xa_air_opt_kb_low_step(any(), integer()) -> any().
xa_air_opt_kb_low_step(M, Step) ->
    case ((Step >= 65536) orelse (not (al_mod(M, al_wrap((Step * 2))) == 0))) of
        true -> Step;
        false -> xa_air_opt_kb_low_step(M, al_wrap((Step * 2)))
    end.

%% Align non-negative `lo` up to the next multiple of `step` (`2^k >= 2`, dividing mask `m`).
xa_air_opt_kb_align_lo(Lo, Step) ->
    case ((Lo =:= nil orelse Lo =:= []) orelse (Lo < 0) orelse (Step =< 1)) of
        true -> Lo;
        false ->
            R = al_mod(Lo, Step),
            case (R == 0) of
                true -> Lo;
                false -> (Lo + (Step - R))
            end
    end.

%% Align non-negative `hi` down to the previous multiple of `step` (`2^k >= 2`, dividing mask `m`).
xa_air_opt_kb_align_hi(Hi, Step) ->
    case ((Hi =:= nil orelse Hi =:= []) orelse (Hi < 0) orelse (Step =< 1)) of
        true -> Hi;
        false -> (Hi - al_mod(Hi, Step))
    end.

%% Fast-path dom-prop hook: folds fact-free `(l.load (type i64) vec 3)` -> `(imm . K)` for `(len-is K)` vectors,
%% CSEs immutable fixed-length vector length loads via `"vl:"`, scaled length shifts `(l.shl lv 3)` via `"s3:"`, and
%% pure `(l.val.bits fix_v)` within call-free regions via `"vb:"` (`(hit . prev)` / `(rec . key)`).
xa_air_opt_dp_fast_sub(One, Op, Dty, Args, Facts, Attrs, Valtbl, PtrM, AddM0) ->
    case (not (al_truthy(One) andalso
        (Dty =:= "i64") andalso
        (Facts =:= nil orelse Facts =:= []) andalso
        (Attrs =:= nil orelse Attrs =:= []))) of
        true -> nil;
        false -> case ((Op =:= "l.load") andalso
            (is_list(Args) andalso Args =/= []) andalso
            al_pairp(al_cdr(Args)) andalso
            al_pairp(al_cdr(al_cdr(Args))) andalso
            (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-type') andalso
            (al_str(xa_air_v_op_arg1(al_nth(0, Args))) =:= "i64") andalso
            (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
            (xa_air_v_op_tag(al_nth(2, Args)) =:= 'imm-i') andalso
            (xa_air_v_op_arg1(al_nth(2, Args)) == 3)) of
            true -> Vn = xa_air_v_op_arg1(al_nth(1, Args)),
            Rv = begin
                R = case (al_len(PtrM) > 0) of
                    true -> maps:get(("ref:" ++ Vn), PtrM, nil);
                    false -> nil
                end,
                case (R =:= nil orelse R =:= []) of
                    true -> Vn;
                    false -> R
                end
            end,
            Fs = xa_air_v_val_facts(Vn, Valtbl),
            Rfs = case (Rv =:= Vn) of
                true -> Fs;
                false -> xa_air_v_val_facts(Rv, Valtbl)
            end,
            K0 = case al_truthy(xa_air_dp_vec_kind_p(Fs)) of
                true -> xa_air_dp_len_is_fact(Fs);
                false -> nil
            end,
            K = case (not (K0 =:= nil orelse K0 =:= [])) of
                true -> K0;
                false -> case al_truthy(xa_air_dp_vec_kind_p(Rfs)) of
                    true -> xa_air_dp_len_is_fact(Rfs);
                    false -> nil
                end
            end,
            case (not (K =:= nil orelse K =:= [])) of
                true -> al_cons(imm, K);
                false -> case (al_truthy(xa_air_dp_packed_vec_kind_p(Fs)) orelse
                    al_truthy(xa_air_dp_packed_vec_kind_p(Rfs)) orelse
                    ((al_len(PtrM) > 0) andalso
                        (maps:is_key(("pv:" ++ Vn), PtrM) orelse
                            maps:is_key(("pv:" ++ Rv), PtrM) orelse
                            maps:is_key(("s104:" ++ Vn), PtrM) orelse
                            maps:is_key(("s104:" ++ Rv), PtrM)))) of
                    true -> Ck = ("vl:" ++ Rv),
                    Hit = maps:get(Ck, AddM0, nil),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> al_cons(rec, Ck);
                        false -> al_cons(hit, Hit)
                    end;
                    false -> nil
                end
            end;
            false -> case ((Op =:= "l.shl") andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                (al_nth(1, Args) =:= ['imm-i', 3]) andalso
                (al_len(PtrM) > 0) andalso
                maps:is_key(("lv:" ++ xa_air_v_op_arg1(al_car(Args))), PtrM)) of
                true -> K_1 = ("s3:" ++ xa_air_v_op_arg1(al_car(Args))),
                Hit_1 = maps:get(K_1, AddM0, nil),
                case (Hit_1 =:= nil orelse Hit_1 =:= []) of
                    true -> al_cons(rec, K_1);
                    false -> al_cons(hit, Hit_1)
                end;
                false -> case ((Op =:= "l.val.bits") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                    true -> Vn_1 = xa_air_v_op_arg1(al_car(Args)),
                    Fs_1 = xa_air_v_val_facts(Vn_1, Valtbl),
                    case (not al_truthy(xa_air_v_has_fact_p(Fs_1, "fix"))) of
                        true -> nil;
                        false ->
                            K_2 = ("vb:" ++ Vn_1),
                            Hit_2 = maps:get(K_2, AddM0, nil),
                            case (Hit_2 =:= nil orelse Hit_2 =:= []) of
                                true -> al_cons(rec, K_2);
                                false -> al_cons(hit, Hit_2)
                            end
                    end;
                    false -> xa_air_opt_r2_dp_bw_mul_sub(Op, Args, Valtbl, AddM0)
                end
            end
        end
    end.

%% ---- Shared Closed-World Candidate & Escape Scanner (AIR-H and AIR-L) ----
%% Mark any `(sym name)` / `(imm-sym name)` / `(sym-addr name)` or closure/raw data payload name in `stk` as escaped.
xa_air_ipa2_scan_data(Stk, EscM) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> EscM;
        false ->
            X = al_car(Stk),
            R = al_cdr(Stk),
            case (not (is_list(X) andalso X =/= [])) of
                true -> xa_air_ipa2_scan_data(R, EscM);
                false -> case (((al_car(X) =:= sym) orelse (al_car(X) =:= 'imm-sym') orelse (al_car(X) =:= 'sym-addr')) andalso
                    al_pairp(al_cdr(X))) of
                    true -> xa_air_ipa2_scan_data(R, al_put(EscM, al_str(al_car(al_cdr(X))), true));
                    false -> case (al_pairp(al_cdr(X)) andalso
                        al_pairp(al_cdr(al_cdr(X))) andalso
                        al_truthy(begin
                            K = al_str(al_nth(1, X)),
                            ((K =:= "closure") orelse (K =:= "raw"))
                        end)) of
                        true -> xa_air_ipa2_scan_data(R, xa_air_dbp_mark_facts([al_nth(2, X)], EscM));
                        false -> xa_air_ipa2_scan_data([al_car(X) | al_cons(al_cdr(X), R)], EscM)
                    end
                end
            end
    end.

%% Mark any `imm-sym` (and its checked wproof partner, if a worker symbol) inside operand list `ops` as escaped.
% local
xa_air_ipa2_esc_ops(Ops, EscM) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> EscM;
        false ->
            Op = al_car(Ops),
            Tg = case (is_list(Op) andalso Op =/= []) of
                true -> al_car(Op);
                false -> nil
            end,
            case (Tg =:= 'imm-sym') of
                true -> S = al_str(al_nth(1, Op)),
                Pt = xa_air_wproof_partner(S),
                E1 = al_put(EscM, S, true),
                xa_air_ipa2_esc_ops(
                    al_cdr(Ops),
                    case (Pt =:= nil orelse Pt =:= []) of
                        true -> E1;
                        false -> al_put(E1, Pt, true)
                    end
                );
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_ipa2_esc_ops(xa_append_fast(al_nth(2, Op), al_cdr(Ops)), EscM);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_ipa2_esc_ops(al_cons(al_nth(2, Op), al_cdr(Ops)), EscM);
                        false -> xa_air_ipa2_esc_ops(al_cdr(Ops), EscM)
                    end
                end
            end
    end.

%% Scan instructions of one block for symbol escapes and direct call targets.
% local
% -spec xa_air_ipa2_scan_insts(any(), integer(), integer(), any(), any()) -> any().
xa_air_ipa2_scan_insts(Insts, I, N, EscM, CalledM) ->
    case (I >= N) of
        true -> al_cons(EscM, CalledM);
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            case (((Op =:= "call") orelse (Op =:= "call.u")) andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                true ->
                    Tgt = al_str(xa_air_v_op_arg1(al_car(Args))),
                    xa_air_ipa2_scan_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        xa_air_ipa2_esc_ops(al_cdr(Args), EscM),
                        al_put(CalledM, Tgt, true)
                    );
                false -> xa_air_ipa2_scan_insts(Insts, al_wrap((I + 1)), N, xa_air_ipa2_esc_ops(Args, EscM), CalledM)
            end
    end.

%% Scan all blocks of one function for symbol escapes and direct call/tailcall targets.
% local
% -spec xa_air_ipa2_scan_blks(any(), integer(), integer(), any(), any()) -> any().
xa_air_ipa2_scan_blks(Blks, B, Nb, EscM, CalledM) ->
    case (B >= Nb) of
        true -> al_cons(EscM, CalledM);
        false ->
            Blk = al_at(Blks, B),
            Insts = xa_air_blk_insts(Blk),
            Ir = xa_air_ipa2_scan_insts(Insts, 0, al_len(Insts), EscM, CalledM),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Targs = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            case (((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) andalso
                (is_list(Targs) andalso Targs =/= []) andalso
                (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym')) of
                true ->
                    Tgt = al_str(xa_air_v_op_arg1(al_car(Targs))),
                    xa_air_ipa2_scan_blks(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        xa_air_ipa2_esc_ops(al_cdr(Targs), al_car(Ir)),
                        al_put(al_cdr(Ir), Tgt, true)
                    );
                false ->
                    xa_air_ipa2_scan_blks(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        xa_air_ipa2_esc_ops(Targs, al_car(Ir)),
                        al_cdr(Ir)
                    )
            end
    end.

%% Scan all functions for escapes and direct call targets.
% local
xa_air_ipa2_scan_fns(Fns, EscM, CalledM) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(EscM, CalledM);
        false ->
            Blks = xa_air_fn_blocks(al_car(Fns)),
            R = xa_air_ipa2_scan_blks(Blks, 0, al_len(Blks), EscM, CalledM),
            xa_air_ipa2_scan_fns(al_cdr(Fns), al_car(R), al_cdr(R))
    end.

%% True when `fn` is a non-escaping `mod-local` (or `ipa-owner` / PTW twin) candidate called directly.
% local
xa_air_ipa2_cand_p(Fn, EscM, CalledM) ->
    Nm = al_str(xa_air_fn_name(Fn)),
    Attrs = xa_air_fn_attrs(Fn),
    Blks = xa_air_fn_blocks(Fn),
    case (al_len(Blks) > 0) of
        true ->
            case (al_truthy(xa_air_v_has_attr_p(Attrs, "mod-local")) orelse
                (not al_null(xa_air_v_get_attr(Attrs, "ipa-owner")))) of
                true ->
                    ((not al_truthy(xa_air_v_has_attr_p(Attrs, "entry"))) andalso
                        (not al_truthy(xa_air_v_has_attr_p(Attrs, "ffi-export"))) andalso
                        (not al_truthy(xa_air_v_has_attr_p(Attrs, "isr"))) andalso
                        (not al_truthy(xa_air_v_has_attr_p(Attrs, "no-tc"))) andalso
                        (not al_truthy(xa_air_v_has_attr_p(Attrs, "noguard"))) andalso
                        (not maps:is_key(Nm, EscM)) andalso
                        maps:is_key(Nm, CalledM));
                false -> nil
            end;
        false -> nil
    end.

%% Build map of eligible candidate function names -> fn.
% local
xa_air_ipa2_build_cands(Fns, EscM, CalledM, Cands) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Cands;
        false ->
            Fn = al_car(Fns),
            xa_air_ipa2_build_cands(
                al_cdr(Fns),
                EscM,
                CalledM,
                case al_truthy(xa_air_ipa2_cand_p(Fn, EscM, CalledM)) of
                    true -> al_put(Cands, al_str(xa_air_fn_name(Fn)), Fn);
                    false -> Cands
                end
            )
    end.

%% ---- 1. Closed-World AIR-H Proper-List (`plist`) GFP ----
%% Seed optimistic `t` for candidate val params, candidate returns, and non-handler val block params.
% local
% -spec xa_air_ipa_pl_seed_params(any(), any(), integer(), any()) -> any().
xa_air_ipa_pl_seed_params(Ps, KeyPfx, Idx, Pm) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Pm;
        false ->
            P = al_car(Ps),
            xa_air_ipa_pl_seed_params(
                al_cdr(Ps),
                KeyPfx,
                al_wrap((Idx + 1)),
                case (al_str(xa_air_v_param_type(P)) =:= "val") of
                    true -> al_put(Pm, (KeyPfx ++ al_str(Idx)), true);
                    false -> Pm
                end
            )
    end.

%% Seed optimistic `bpl` entries for blocks `b..nb-1` of function `nm` (never handler or `h.case`/`inst-tgts` blocks).
% local
% -spec xa_air_ipa_pl_seed_blks(any(), any(), integer(), integer(), any(), any()) -> any().
xa_air_ipa_pl_seed_blks(Nm, Blks, B, Nb, InstTgts, Bpl) ->
    case (B >= Nb) of
        true -> Bpl;
        false ->
            Blk = al_at(Blks, B),
            Bn = al_str(xa_air_blk_name(Blk)),
            Nbpl = case ((B =:= 0) orelse
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) orelse
                maps:is_key(Bn, InstTgts)) of
                true -> Bpl;
                false -> xa_air_ipa_pl_seed_params(xa_air_blk_params(Blk), (Nm ++ ":" ++ (Bn ++ ":")), 0, Bpl)
            end,
            xa_air_ipa_pl_seed_blks(Nm, Blks, al_wrap((B + 1)), Nb, InstTgts, Nbpl)
    end.

%% Seed initial optimistic `(param-pl ret-pl bpl)` across all functions, honoring `rpos` `(rpo . inst-tgts)` maps.
% local
xa_air_ipa_pl_seed_fns(Fns, Rpos, Cands, Ppl, Rpl, Bpl) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> [Ppl, Rpl, Bpl];
        false ->
            Fn = al_car(Fns),
            Nm = al_str(xa_air_fn_name(Fn)),
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            Ri = maps:get(Nm, Rpos, nil),
            It = case (is_list(Ri) andalso Ri =/= []) of
                true -> al_cdr(Ri);
                false -> #{}
            end,
            B0It = ((Nb > 0) andalso maps:is_key(al_str(xa_air_blk_name(al_at(Blks, 0))), It)),
            IsC = (maps:is_key(Nm, Cands) andalso (not al_truthy(B0It))),
            Ppl1 = case al_truthy(IsC) of
                true -> xa_air_ipa_pl_seed_params(xa_air_fn_params(Fn), (Nm ++ ":"), 0, Ppl);
                false -> Ppl
            end,
            Rpl1 = case (al_truthy(IsC) andalso
                (xa_list_len(xa_air_fn_rets(Fn)) =:= 1) andalso
                (al_str(al_car(xa_air_fn_rets(Fn))) =:= "val")) of
                true -> al_put(Rpl, Nm, true);
                false -> Rpl
            end,
            Bpl1 = xa_air_ipa_pl_seed_blks(Nm, Blks, 0, Nb, It, Bpl),
            xa_air_ipa_pl_seed_fns(al_cdr(Fns), Rpos, Cands, Ppl1, Rpl1, Bpl1)
    end.

%% True when operand `op` is proven proper-list under local `lm`.
% local
xa_air_ipa_pl_op_p(Op, Lm) ->
    Tg = xa_air_v_op_tag(Op),
    case (Tg =:= 'imm-nil') of
        true -> true;
        false -> case (Tg =:= var) of
            true -> (not al_null(maps:get(xa_air_v_op_arg1(Op), Lm, nil)));
            false -> nil
        end
    end.

%% Load block `b`'s entry params into local `lm` from frozen `ppl`/`bpl`.
% local
% -spec xa_air_ipa_pl_load_bp(any(), any(), integer(), any(), any()) -> any().
xa_air_ipa_pl_load_bp(Ps, KeyPfx, Idx, SrcM, Lm) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Lm;
        false ->
            P = al_car(Ps),
            xa_air_ipa_pl_load_bp(
                al_cdr(Ps),
                KeyPfx,
                al_wrap((Idx + 1)),
                SrcM,
                case (not al_null(maps:get((KeyPfx ++ al_str(Idx)), SrcM, nil))) of
                    true -> al_put(Lm, xa_air_v_param_name(P), true);
                    false -> Lm
                end
            )
    end.

%% Prune target key-prefix entries for any arg in `args` not proven `plist` in `lm`.
% local
% -spec xa_air_ipa_pl_check_args(any(), any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_ipa_pl_check_args(Args, KeyPfx, Idx, Arity, Lm, M, Chg) ->
    case (Idx >= Arity) of
        true -> al_cons(M, Chg);
        false ->
            K = (KeyPfx ++ al_str(Idx)),
            Ok = case (is_list(Args) andalso Args =/= []) of
                true ->
                    xa_air_ipa_pl_op_p(al_car(Args), Lm);
                false -> nil
            end,
            Was = (not al_null(maps:get(K, M, nil))),
            xa_air_ipa_pl_check_args(
                case (is_list(Args) andalso Args =/= []) of
                    true -> al_cdr(Args);
                    false -> nil
                end,
                KeyPfx,
                al_wrap((Idx + 1)),
                Arity,
                Lm,
                case (al_truthy(Was) andalso (not al_truthy(Ok))) of
                    true -> maps:remove(K, M);
                    false -> M
                end,
                case Chg of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case al_truthy(Was) of true -> (not al_truthy(Ok)); false -> nil end
                end
            )
    end.

%% Prune `plist` param facts on candidate `tgt` and, for a W13-C worker symbol, its checked fallback partner.
% local
xa_air_ipa_pl_check_site(Tgt, Args, Cands, Lm, Nppl, Chg) ->
    Cfn = maps:get(Tgt, Cands, nil),
    Pr1 = case (Cfn =:= nil orelse Cfn =:= []) of
        true -> al_cons(Nppl, Chg);
        false -> xa_air_ipa_pl_check_args(Args, (Tgt ++ ":"), 0, xa_list_len(xa_air_fn_params(Cfn)), Lm, Nppl, Chg)
    end,
    Pt = xa_air_wproof_partner(Tgt),
    Pfn = case (Pt =:= nil orelse Pt =:= []) of
        true -> nil;
        false -> maps:get(Pt, Cands, nil)
    end,
    case (Pfn =:= nil orelse Pfn =:= []) of
        true -> Pr1;
        false ->
            xa_air_ipa_pl_check_args(
                Args,
                (Pt ++ ":"),
                0,
                xa_list_len(xa_air_fn_params(Pfn)),
                Lm,
                al_car(Pr1),
                al_cdr(Pr1)
            )
    end.

%% Transfer one block's instructions for `plist` GFP, pruning callee params in `nppl`.
% local
% -spec xa_air_ipa_pl_insts(any(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_ipa_pl_insts(Insts, I, N, Cands, Rpl, Lm, Nppl, Chg) ->
    case (I >= N) of
        true -> [Lm, Nppl, Chg];
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            One = ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))),
            D0 = case al_truthy(One) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            IsCall = (((Op =:= "call") orelse (Op =:= "call.u")) andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')),
            Tgt = case al_truthy(IsCall) of
                true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                false -> nil
            end,
            Cfn = case (Tgt =:= nil orelse Tgt =:= []) of
                true -> nil;
                false -> maps:get(Tgt, Cands, nil)
            end,
            Pr = case (Tgt =:= nil orelse Tgt =:= []) of
                true -> al_cons(Nppl, Chg);
                false -> xa_air_ipa_pl_check_site(Tgt, al_cdr(Args), Cands, Lm, Nppl, Chg)
            end,
            IsPl = case (not al_truthy(One)) of
                true -> nil;
                false -> case ((Op =:= "h.const") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= 'imm-nil')) of
                    true -> true;
                    false -> case ((Op =:= "h.cons") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                        true -> xa_air_ipa_pl_op_p(al_nth(1, Args), Lm);
                        false -> case (((Op =:= "h.cdr") orelse (Op =:= "h.refine")) andalso (is_list(Args) andalso Args =/= [])) of
                            true -> xa_air_ipa_pl_op_p(al_car(Args), Lm);
                            false -> case (not (Cfn =:= nil orelse Cfn =:= [])) of
                                true -> (not al_null(maps:get(Tgt, Rpl, nil)));
                                false -> nil
                            end
                        end
                    end
                end
            end,
            xa_air_ipa_pl_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Cands,
                Rpl,
                case al_truthy(IsPl) of
                    true -> al_put(Lm, D0, true);
                    false -> Lm
                end,
                al_car(Pr),
                al_cdr(Pr)
            )
    end.

%% Prune `nppl` (for block-0 back-edges!) and `nbpl` across all `blk-ref`/`sw-arm` outgoing edges in `ops`.
% local
xa_air_ipa_pl_term_edges(Nm, Ops, Blkidx, Blks, Lm, Nppl, Nbpl, Chg) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> [Nppl, Nbpl, Chg];
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            case (Tg =:= 'blk-ref') of
                true -> Tbn = al_str(xa_air_v_op_arg1(Op)),
                Tbi = maps:get(Tbn, Blkidx, nil),
                Targs = al_nth(2, Op),
                case (Tbi =:= nil orelse Tbi =:= []) of
                    true -> xa_air_ipa_pl_term_edges(Nm, al_cdr(Ops), Blkidx, Blks, Lm, Nppl, Nbpl, Chg);
                    false -> case (Tbi =:= 0) of
                        true -> Pr = xa_air_ipa_pl_check_args(
                            Targs,
                            (Nm ++ ":"),
                            0,
                            xa_list_len(xa_air_blk_params(al_at(Blks, 0))),
                            Lm,
                            Nppl,
                            Chg
                        ),
                        xa_air_ipa_pl_term_edges(Nm, al_cdr(Ops), Blkidx, Blks, Lm, al_car(Pr), Nbpl, al_cdr(Pr));
                        false -> Pr_1 = xa_air_ipa_pl_check_args(
                            Targs,
                            (Nm ++ ":" ++ (Tbn ++ ":")),
                            0,
                            xa_list_len(xa_air_blk_params(al_at(Blks, Tbi))),
                            Lm,
                            Nbpl,
                            Chg
                        ),
                        xa_air_ipa_pl_term_edges(Nm, al_cdr(Ops), Blkidx, Blks, Lm, Nppl, al_car(Pr_1), al_cdr(Pr_1))
                    end
                end;
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_ipa_pl_term_edges(Nm, al_cons(al_nth(2, Op), al_cdr(Ops)), Blkidx, Blks, Lm, Nppl, Nbpl, Chg);
                    false -> xa_air_ipa_pl_term_edges(Nm, al_cdr(Ops), Blkidx, Blks, Lm, Nppl, Nbpl, Chg)
                end
            end
    end.

%% Transfer one block (and its terminator) during one `plist` GFP round.
% local
xa_air_ipa_pl_blk(Fn, B, Cands, Ppl, Rpl, Bpl, Nppl, Nrpl, Nbpl, Chg, Lm) ->
    Nm = al_str(xa_air_fn_name(Fn)),
    Blks = xa_air_fn_blocks(Fn),
    Blk = al_at(Blks, B),
    Bp = xa_air_blk_params(Blk),
    Pfx = case (B =:= 0) of
        true -> (Nm ++ ":");
        false -> (Nm ++ ":" ++ (al_str(xa_air_blk_name(Blk)) ++ ":"))
    end,
    Lm0 = xa_air_ipa_pl_load_bp(
        Bp,
        Pfx,
        0,
        case (B =:= 0) of
            true -> Ppl;
            false -> Bpl
        end,
        Lm
    ),
    Insts = xa_air_blk_insts(Blk),
    Ir = xa_air_ipa_pl_insts(Insts, 0, al_len(Insts), Cands, Rpl, Lm0, Nppl, Chg),
    Lm1 = al_nth(0, Ir),
    Np1 = al_nth(1, Ir),
    Ch1 = al_nth(2, Ir),
    Tm = xa_air_blk_term(Blk),
    Top = case (Tm =:= nil orelse Tm =:= []) of
        true -> "";
        false -> al_str(xa_air_term_op(Tm))
    end,
    Targs = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tm)
    end,
    Er = xa_air_ipa_pl_term_edges(Nm, Targs, xa_air_fn_blkidx(Fn), Blks, Lm1, Np1, Nbpl, Ch1),
    Np2 = al_nth(0, Er),
    Nb1 = al_nth(1, Er),
    Ch2 = al_nth(2, Er),
    IsTc = (((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) andalso
        (is_list(Targs) andalso Targs =/= []) andalso
        (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym')),
    Tgt = case al_truthy(IsTc) of
        true -> al_str(xa_air_v_op_arg1(al_car(Targs)));
        false -> nil
    end,
    Cfn = case (Tgt =:= nil orelse Tgt =:= []) of
        true -> nil;
        false -> maps:get(Tgt, Cands, nil)
    end,
    TcPr = case (Tgt =:= nil orelse Tgt =:= []) of
        true -> al_cons(Np2, Ch2);
        false -> xa_air_ipa_pl_check_site(Tgt, al_cdr(Targs), Cands, Lm1, Np2, Ch2)
    end,
    WasR = (not al_null(maps:get(Nm, Nrpl, nil))),
    BadR = case al_truthy(WasR) of
        true ->
            case (Top =:= "ret") of
                true -> (not ((is_list(Targs) andalso Targs =/= []) andalso
    al_null(al_cdr(Targs)) andalso
    al_truthy(xa_air_ipa_pl_op_p(al_car(Targs), Lm1))));
                false -> case al_truthy(IsTc) of
                    true -> ((Cfn =:= nil orelse Cfn =:= []) orelse al_null(maps:get(Tgt, Rpl, nil)));
                    false -> case ((Top =:= "jump") orelse
                        (Top =:= "br") orelse
                        (Top =:= "switch") orelse
                        (Top =:= "trap") orelse
                        (Top =:= "unreachable") orelse
                        (Top =:= "")) of
                        true -> nil;
                        false -> true
                    end
                end
            end;
        false -> nil
    end,
    [
        Lm1,
        al_car(TcPr),
        case al_truthy(BadR) of
            true -> maps:remove(Nm, Nrpl);
            false -> Nrpl
        end,
        Nb1,
        case al_cdr(TcPr) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> BadR end
    ].

%% Transfer all blocks of one function in RPO order for one `plist` GFP round.
% local
xa_air_ipa_pl_fn_rpo(Fn, Rpo, Cands, Ppl, Rpl, Bpl, Nppl, Nrpl, Nbpl, Chg, Lm) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [Nppl, Nrpl, Nbpl, Chg];
        false ->
            R = xa_air_ipa_pl_blk(Fn, al_car(Rpo), Cands, Ppl, Rpl, Bpl, Nppl, Nrpl, Nbpl, Chg, Lm),
            xa_air_ipa_pl_fn_rpo(
                Fn,
                al_cdr(Rpo),
                Cands,
                Ppl,
                Rpl,
                Bpl,
                al_nth(1, R),
                al_nth(2, R),
                al_nth(3, R),
                al_nth(4, R),
                al_nth(0, R)
            )
    end.

%% One synchronous GFP round over all module functions.
% local
xa_air_ipa_pl_round(Fns, Rpos, Cands, Ppl, Rpl, Bpl, Nppl, Nrpl, Nbpl, Chg) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> [Nppl, Nrpl, Nbpl, Chg];
        false ->
            Fn = al_car(Fns),
            Nm = al_str(xa_air_fn_name(Fn)),
            Ri = maps:get(Nm, Rpos, nil),
            Rpo = case (is_list(Ri) andalso Ri =/= []) of
                true -> al_car(Ri);
                false -> nil
            end,
            R = case (Rpo =:= nil orelse Rpo =:= []) of
                true -> [Nppl, Nrpl, Nbpl, Chg];
                false -> xa_air_ipa_pl_fn_rpo(Fn, Rpo, Cands, Ppl, Rpl, Bpl, Nppl, Nrpl, Nbpl, Chg, #{})
            end,
            xa_air_ipa_pl_round(
                al_cdr(Fns),
                Rpos,
                Cands,
                Ppl,
                Rpl,
                Bpl,
                al_nth(0, R),
                al_nth(1, R),
                al_nth(2, R),
                al_nth(3, R)
            )
    end.

%% Build map `fn-name -> (rpo . inst-tgts)` (including handler AND `h.case`-reachable blocks!) once before the GFP loop.
% local
xa_air_ipa_pl_rpos(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            xa_air_ipa_pl_rpos(
                al_cdr(Fns),
                case (Nb =:= 0) of
                    true -> Acc;
                    false ->
                        It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
                        ScanI = case xa_air_opt_has_handler_p(Blks, 0, Nb) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                (al_len(It) > 0)
                        end,
                        al_put(Acc, al_str(xa_air_fn_name(Fn)), al_cons(al_car(xa_air_opt_blks_rpo_opt(Blks, xa_air_fn_blkidx(Fn), ScanI)), It))
                end
            )
    end.

%% Run synchronous `plist` GFP up to 12 rounds; fail-closed returning nil if unconverged.
% local
% -spec xa_air_ipa_pl_gfp(any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_ipa_pl_gfp(Fns, Rpos, Cands, Ppl, Rpl, Bpl, Rem) ->
    case (Rem =< 0) of
        true -> nil;
        false ->
            R = xa_air_ipa_pl_round(Fns, Rpos, Cands, Ppl, Rpl, Bpl, Ppl, Rpl, Bpl, nil),
            case al_truthy(al_nth(3, R)) of
                true -> xa_air_ipa_pl_gfp(Fns, Rpos, Cands, al_nth(0, R), al_nth(1, R), al_nth(2, R), al_wrap((Rem - 1)));
                false -> [al_nth(0, R), al_nth(1, R), al_nth(2, R)]
            end
    end.

%% Add `(kind list)` fact to param list `ps` for indices marked in `src-m` under `key-pfx`.
% local
% -spec xa_air_ipa_pl_stamp_ps(any(), any(), integer(), any(), any(), any()) -> any().
xa_air_ipa_pl_stamp_ps(Ps, KeyPfx, Idx, SrcM, Acc, Chg) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(lists:reverse(Acc), Chg);
        false ->
            P = al_car(Ps),
            K = (KeyPfx ++ al_str(Idx)),
            Fs = xa_air_v_param_facts(P),
            AddP = ((not al_null(maps:get(K, SrcM, nil))) andalso
                (not al_truthy(xa_air_sbb_has_kind_p(Fs, "list"))) andalso
                (not al_truthy(xa_air_sbb_has_kind_p(Fs, "pair")))),
            xa_air_ipa_pl_stamp_ps(
                al_cdr(Ps),
                KeyPfx,
                al_wrap((Idx + 1)),
                SrcM,
                al_cons(case al_truthy(AddP) of
                    true -> [xa_air_v_param_name(P), xa_air_v_param_type(P), al_cons(["kind", "list"], Fs)];
                    false -> P
                end, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> AddP end
            )
    end.

%% Stamp `(kind list)` on proven-`plist` `h.cdr` instructions in one block.
% local
% -spec xa_air_ipa_pl_rw_insts(any(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_ipa_pl_rw_insts(Insts, I, N, Cands, Rpl, Lm, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                Lm,
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Insts
                end,
                Chg
            ];
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            One = ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))),
            D0 = case al_truthy(One) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            IsCall = (((Op =:= "call") orelse (Op =:= "call.u")) andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')),
            Tgt = case al_truthy(IsCall) of
                true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                false -> nil
            end,
            IsPl = case (not al_truthy(One)) of
                true -> nil;
                false -> case ((Op =:= "h.const") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= 'imm-nil')) of
                    true -> true;
                    false -> case ((Op =:= "h.cons") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                        true -> xa_air_ipa_pl_op_p(al_nth(1, Args), Lm);
                        false -> case (((Op =:= "h.cdr") orelse (Op =:= "h.refine")) andalso (is_list(Args) andalso Args =/= [])) of
                            true -> xa_air_ipa_pl_op_p(al_car(Args), Lm);
                            false -> case ((not (Tgt =:= nil orelse Tgt =:= [])) andalso maps:is_key(Tgt, Cands)) of
                                true -> (not al_null(maps:get(Tgt, Rpl, nil)));
                                false -> nil
                            end
                        end
                    end
                end
            end,
            Fs = xa_air_inst_facts(Ins),
            StampP = case al_truthy(IsPl) of
                true ->
                    ((Op =:= "h.cdr") andalso
                        (not al_truthy(xa_air_sbb_has_kind_p(Fs, "list"))) andalso
                        (not al_truthy(xa_air_sbb_has_kind_p(Fs, "pair"))));
                false -> nil
            end,
            Nins = case al_truthy(StampP) of
                true ->
                    xa_air_mk_inst(
                        Dsts,
                        xa_air_inst_op(Ins),
                        Args,
                        al_cons(["kind", "list"], Fs),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    );
                false -> Ins
            end,
            Nacc = case al_truthy(Chg) of
                true -> al_cons(Nins, Acc);
                false -> case al_truthy(StampP) of
                    true -> al_cons(Nins, xa_air_opt_gvn_prefix(Insts, 0, I, nil));
                    false -> nil
                end
            end,
            xa_air_ipa_pl_rw_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Cands,
                Rpl,
                case al_truthy(IsPl) of
                    true -> al_put(Lm, D0, true);
                    false -> Lm
                end,
                Nacc,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> StampP end
            )
    end.

%% Rewrite all blocks of one function with converged `plist` facts.
% local
xa_air_ipa_pl_rw_fn(Fn, Rpo, Cands, Ppl, Rpl, Bpl) ->
    Nm = al_str(xa_air_fn_name(Fn)),
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    FpR = case maps:is_key(Nm, Cands) of
        true -> xa_air_ipa_pl_stamp_ps(xa_air_fn_params(Fn), (Nm ++ ":"), 0, Ppl, nil, nil);
        false -> [xa_air_fn_params(Fn)]
    end,
    Edits = xa_air_ipa_pl_rw_blks(Nm, Blks, Rpo, Cands, Ppl, Rpl, Bpl, #{}, #{}, nil),
    case ((not al_truthy(al_cdr(FpR))) andalso (al_len(al_car(Edits)) =:= 0)) of
        true -> Fn;
        false ->
            Nblks = case (al_len(al_car(Edits)) =:= 0) of
                true -> Blks;
                false -> xa_air_opt_h_merge_blks(Blks, 0, Nb, al_car(Edits), nil)
            end,
            Fn1 = xa_air_mk_fn(
                xa_air_fn_name(Fn),
                al_car(FpR),
                xa_air_fn_rets(Fn),
                xa_air_fn_effects(Fn),
                xa_air_fn_caps(Fn),
                Nblks,
                #{},
                nil,
                #{},
                xa_air_fn_attrs(Fn)
            ),
            xa_air_opt_rebuild_fn(Fn1, Nblks)
    end.

%% RPO rewrite loop over blocks of `nm`.
% local
xa_air_ipa_pl_rw_blks(Nm, Blks, Rpo, Cands, Ppl, Rpl, Bpl, Lm, Edits, Chg) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> al_cons(Edits, Chg);
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blks, B),
            Pfx = case (B =:= 0) of
                true -> (Nm ++ ":");
                false -> (Nm ++ ":" ++ (al_str(xa_air_blk_name(Blk)) ++ ":"))
            end,
            SrcM = case (B =:= 0) of
                true -> Ppl;
                false -> Bpl
            end,
            BpR = xa_air_ipa_pl_stamp_ps(xa_air_blk_params(Blk), Pfx, 0, SrcM, nil, nil),
            Lm0 = xa_air_ipa_pl_load_bp(xa_air_blk_params(Blk), Pfx, 0, SrcM, Lm),
            Insts = xa_air_blk_insts(Blk),
            Ir = xa_air_ipa_pl_rw_insts(Insts, 0, al_len(Insts), Cands, Rpl, Lm0, nil, nil),
            Bchg = case al_cdr(BpR) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    al_nth(2, Ir)
            end,
            Ned = case al_truthy(Bchg) of
                true ->
                    al_put(Edits, B, xa_air_mk_blk(
    B,
    xa_air_blk_name(Blk),
    al_car(BpR),
    al_nth(1, Ir),
    xa_air_blk_term(Blk),
    xa_air_blk_attrs(Blk)
));
                false -> Edits
            end,
            xa_air_ipa_pl_rw_blks(
                Nm,
                Blks,
                al_cdr(Rpo),
                Cands,
                Ppl,
                Rpl,
                Bpl,
                al_nth(0, Ir),
                Ned,
                case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Bchg end
            )
    end.

%% Apply `xa-air-ipa-pl-rw-fn` over all module functions.
% local
xa_air_ipa_pl_apply_fns(Fns, Rpos, Cands, Ppl, Rpl, Bpl, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            Ri = maps:get(al_str(xa_air_fn_name(Fn)), Rpos, nil),
            Rpo = case (is_list(Ri) andalso Ri =/= []) of
                true -> al_car(Ri);
                false -> nil
            end,
            xa_air_ipa_pl_apply_fns(
                al_cdr(Fns),
                Rpos,
                Cands,
                Ppl,
                Rpl,
                Bpl,
                al_cons(case (Rpo =:= nil orelse Rpo =:= []) of
                    true -> Fn;
                    false -> xa_air_ipa_pl_rw_fn(Fn, Rpo, Cands, Ppl, Rpl, Bpl)
                end, Acc)
            )
    end.

%% Whole-module AIR-H proper-list GFP pass: stamps `(kind list)` onto proven proper-list params and `h.cdr` results,
%% honoring module-data symbol escapes from `data-kinds` and abnormal `h.case`/handler control flow.
xa_air_ipa_plist_mod(Funcs, DataKinds) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> Funcs;
        false ->
            Esc0 = case (DataKinds =:= nil orelse DataKinds =:= []) of
                true -> #{};
                false ->
                    De = maps:get('data-esc', DataKinds, nil),
                    case (De =:= nil orelse De =:= []) of
                        true -> #{};
                        false -> De
                    end
            end,
            Sc = xa_air_ipa2_scan_fns(Funcs, Esc0, #{}),
            Cands = xa_air_ipa2_build_cands(Funcs, al_car(Sc), al_cdr(Sc), #{}),
            case (al_len(Cands) =:= 0) of
                true -> Funcs;
                false ->
                    Rpos = xa_air_ipa_pl_rpos(Funcs, #{}),
                    Sd = xa_air_ipa_pl_seed_fns(Funcs, Rpos, Cands, #{}, #{}, #{}),
                    Fxp = xa_air_ipa_pl_gfp(Funcs, Rpos, Cands, al_nth(0, Sd), al_nth(1, Sd), al_nth(2, Sd), 12),
                    case (Fxp =:= nil orelse Fxp =:= []) of
                        true -> Funcs;
                        false -> xa_air_ipa_pl_apply_fns(Funcs, Rpos, Cands, al_nth(0, Fxp), al_nth(1, Fxp), al_nth(2, Fxp), nil)
                    end
            end
    end.

%% ---- 2. Closed-World AIR-L Exact Vector Length `(len-is K)` + Interval `(range lo hi)` IPA ----
%% True when `rtn` is a runtime vector constructor taking length `n` as arg1.
% local
xa_air_ipa_lr_make_rt_p(Rtn) ->
    ((Rtn =:= "rt_b_vec_make") orelse
        (Rtn =:= "rt_b_i64_vec_make") orelse
        (Rtn =:= "rt_b_i32_vec_make") orelse
        (Rtn =:= "rt_b_f64_vec_make") orelse
        (Rtn =:= "rt_b_f32_vec_make") orelse
        (Rtn =:= "rt_b_u8_vec_make")).

%% True when `rtn` is a runtime vector element setter/mutator preserving arg0's exact length.
% local
xa_air_ipa_lr_set_rt_p(Rtn) ->
    case (Rtn =:= "rt_b_vec_set") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Rtn =:= "rt_fbip_vec_set") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_air_opt_dp_len_pres_rt_p(Rtn)
            end
    end.

%% Meet two exact-length lattice values (`'top`, `(len . K)`, `'bot`).
% local
xa_air_ipa_lr_len_meet(A, B) ->
    case ((A =:= nil orelse A =:= []) orelse (A =:= top)) of
        true -> B;
        false -> case ((B =:= nil orelse B =:= []) orelse (B =:= top)) of
            true -> A;
            false -> case ((A =:= bot) orelse (B =:= bot)) of
                true -> bot;
                false -> case ((is_list(A) andalso A =/= []) andalso
                    (is_list(B) andalso B =/= []) andalso
                    (al_cdr(A) == al_cdr(B))) of
                    true -> A;
                    false -> bot
                end
            end
        end
    end.

%% Join two half-bounded signed intervals (`'bot` = unseen, `(lo . hi)` where `nil` = `±∞`, `'top` = `(-∞, +∞)`).
%% Sound directional widening sends any moving bound directly to `nil` (`±∞`), never a fake finite cap.
% -spec xa_air_ipa_lr_rng_join(any(), any(), boolean()) -> any().
xa_air_ipa_lr_rng_join(A, B, WidenP) ->
    case ((A =:= nil orelse A =:= []) orelse (A =:= bot)) of
        true -> B;
        false -> case ((B =:= nil orelse B =:= []) orelse (B =:= bot)) of
            true -> A;
            false -> case ((A =:= top) orelse (B =:= top)) of
                true -> top;
                false -> Lo1 = al_car(A),
                Hi1 = al_cdr(A),
                Lo2 = al_car(B),
                Hi2 = al_cdr(B),
                LoMoved = case (Lo1 =:= nil orelse Lo1 =:= []) of
                    true -> nil;
                    false -> case (Lo2 =:= nil orelse Lo2 =:= []) of
                        true -> true;
                        false -> (Lo2 < Lo1)
                    end
                end,
                HiMoved = case (Hi1 =:= nil orelse Hi1 =:= []) of
                    true -> nil;
                    false -> case (Hi2 =:= nil orelse Hi2 =:= []) of
                        true -> true;
                        false -> (Hi2 > Hi1)
                    end
                end,
                case ((not al_truthy(LoMoved)) andalso (not al_truthy(HiMoved))) of
                    true -> A;
                    false ->
                        Nlo = case ((Lo1 =:= nil orelse Lo1 =:= []) orelse (Lo2 =:= nil orelse Lo2 =:= [])) of
                            true -> nil;
                            false -> case al_truthy(LoMoved) of
                                true -> case al_truthy(WidenP) of
                                    true ->
                                        case (Lo2 >= -1048576) of
                                            true -> -1048576;
                                            false -> case (Lo2 >= -2147483648) of
                                                true -> -2147483648;
                                                false -> case (Lo2 >= -1152921504606846976) of
                                                    true -> -1152921504606846976;
                                                    false -> nil
                                                end
                                            end
                                        end;
                                    false -> Lo2
                                end;
                                false -> Lo1
                            end
                        end,
                        Nhi = case ((Hi1 =:= nil orelse Hi1 =:= []) orelse (Hi2 =:= nil orelse Hi2 =:= [])) of
                            true -> nil;
                            false -> case al_truthy(HiMoved) of
                                true -> case al_truthy(WidenP) of
                                    true ->
                                        case (Hi2 =< 1048576) of
                                            true -> 1048576;
                                            false -> case (Hi2 =< 2147483647) of
                                                true -> 2147483647;
                                                false -> case (Hi2 =< 1152921504606846975) of
                                                    true -> 1152921504606846975;
                                                    false -> nil
                                                end
                                            end
                                        end;
                                    false -> Hi2
                                end;
                                false -> Hi1
                            end
                        end,
                        case ((Nlo =:= nil orelse Nlo =:= []) andalso (Nhi =:= nil orelse Nhi =:= [])) of
                            true -> top;
                            false -> al_cons(Nlo, Nhi)
                        end
                end
            end
        end
    end.

%% True when half-bounded interval `v` has finite `lo <= hi` (or at least one side unbounded).
xa_air_ipa_lr_rng_ok_p(Lo, Hi) ->
    ((not ((Lo =:= nil orelse Lo =:= []) andalso (Hi =:= nil orelse Hi =:= []))) andalso
        ((Lo =:= nil orelse Lo =:= []) orelse (Hi =:= nil orelse Hi =:= []) orelse (Lo =< Hi))).

%% Shift a bounded interval `(lo . hi)` by constant `k`; returns nil (`'top`) if either input bound is `nil`
%% (unbounded) or either shifted bound leaves `±2^62`, preventing 64-bit wraparound from leaving a false half-bound.
% local
xa_air_ipa_lr_shift_rng(R, K) ->
    case (al_null(al_car(R)) orelse al_null(al_cdr(R))) of
        true -> nil;
        false ->
            Lo0 = (al_car(R) + K),
            Hi0 = (al_cdr(R) + K),
            case ((Lo0 >= -4611686018427387904) andalso (Hi0 =< 4611686018427387903)) of
                true -> al_cons(Lo0, Hi0);
                false -> nil
            end
    end.

%% Intersect two half-bounded intervals `(lo0 . hi0)` and `(lo1 . hi1)`.
% local
xa_air_ipa_lr_inter_rng(V0, V1) ->
    Lo = case al_null(al_car(V0)) of
        true -> al_car(V1);
        false -> case al_null(al_car(V1)) of
            true -> al_car(V0);
            false -> case (al_car(V0) > al_car(V1)) of
                true -> al_car(V0);
                false -> al_car(V1)
            end
        end
    end,
    Hi = case al_null(al_cdr(V0)) of
        true -> al_cdr(V1);
        false -> case al_null(al_cdr(V1)) of
            true -> al_cdr(V0);
            false -> case (al_cdr(V0) < al_cdr(V1)) of
                true -> al_cdr(V0);
                false -> al_cdr(V1)
            end
        end
    end,
    case al_truthy(xa_air_ipa_lr_rng_ok_p(Lo, Hi)) of
        true -> al_cons(Lo, Hi);
        false -> V0
    end.

%% Evaluate an `i64` operand's half-bounded signed interval under `rm` and `addk-m` (`'bot`, `(lo . hi)`, or `'top`).
% local
xa_air_ipa_lr_i64_rng(Op, Rm, AddkM) ->
    Tg = xa_air_v_op_tag(Op),
    case (Tg =:= 'imm-i') of
        true -> K = xa_air_v_op_arg1(Op),
        case (is_number(K) andalso (not is_float(K))) of
            true -> al_cons(K, K);
            false -> top
        end;
        false -> case (Tg =:= var) of
            true -> Vn = xa_air_v_op_arg1(Op),
            V0 = maps:get(Vn, Rm, nil),
            Ak = case (AddkM =:= nil orelse AddkM =:= []) of
                true -> nil;
                false -> maps:get(Vn, AddkM, nil)
            end,
            V1 = case (Ak =:= nil orelse Ak =:= []) of
                true -> nil;
                false ->
                    Br = maps:get(al_car(Ak), Rm, nil),
                    case (Br =:= bot) of
                        true -> bot;
                        false -> case (is_list(Br) andalso Br =/= []) of
                            true -> xa_air_ipa_lr_shift_rng(Br, al_cdr(Ak));
                            false -> nil
                        end
                    end
            end,
            case ((V0 =:= bot) orelse (V1 =:= bot)) of
                true -> bot;
                false -> case ((is_list(V0) andalso V0 =/= []) andalso (is_list(V1) andalso V1 =/= [])) of
                    true -> xa_air_ipa_lr_inter_rng(V0, V1);
                    false -> case (is_list(V1) andalso V1 =/= []) of
                        true -> V1;
                        false -> case (is_list(V0) andalso V0 =/= []) of
                            true -> V0;
                            false -> top
                        end
                    end
                end
            end;
            false -> top
        end
    end.

%% Evaluate a `val` fixnum operand's half-bounded untagged integer interval (`'bot`, `(lo . hi)`, or `'top`) under `vrm`.
xa_air_ipa_lr_val_rng(Op, Vrm) ->
    case (xa_air_v_op_tag(Op) =:= var) of
        true ->
            V = maps:get(xa_air_v_op_arg1(Op), Vrm, nil),
            case (V =:= bot) of
                true -> bot;
                false -> case (is_list(V) andalso V =/= []) of
                    true -> V;
                    false -> top
                end
            end;
        false -> top
    end.

%% Evaluate a `val` vector operand's exact length lattice value under `lm`.
% local
xa_air_ipa_lr_val_len(Op, Lm) ->
    case (xa_air_v_op_tag(Op) =:= var) of
        true ->
            V = maps:get(xa_air_v_op_arg1(Op), Lm, nil),
            case (V =:= nil orelse V =:= []) of
                true -> bot;
                false -> V
            end;
        false -> bot
    end.

%% Refine half-bounded interval `rm` along true (`pol=t`) or false (`pol=nil`) branch edge of `(op a b)`.
%% Never fabricates a finite bound on an unbounded (`nil`) side except from an explicit comparison bound.
xa_air_ipa_lr_edge_rm(Ci, Pol, Rm, AddkM) ->
    case (not (is_list(Ci) andalso Ci =/= [])) of
        true -> Rm;
        false ->
            Op0 = al_nth(0, Ci),
            Op = case al_truthy(Pol) of
                true -> Op0;
                false -> case (Op0 =:= "l.lt") of
                    true -> "l.ge";
                    false -> case (Op0 =:= "l.ge") of
                        true -> "l.lt";
                        false -> case (Op0 =:= "l.le") of
                            true -> "l.gt";
                            false -> case (Op0 =:= "l.gt") of
                                true -> "l.le";
                                false -> case (Op0 =:= "l.eq") of
                                    true -> "l.ne";
                                    false -> case (Op0 =:= "l.ne") of
                                        true -> "l.eq";
                                        false -> ""
                                    end
                                end
                            end
                        end
                    end
                end
            end,
            A = al_nth(1, Ci),
            B = al_nth(2, Ci),
            Ra = xa_air_ipa_lr_i64_rng(A, Rm, AddkM),
            Rb = xa_air_ipa_lr_i64_rng(B, Rm, AddkM),
            Av = case (xa_air_v_op_tag(A) =:= var) of
                true -> xa_air_v_op_arg1(A);
                false -> nil
            end,
            Bv = case (xa_air_v_op_tag(B) =:= var) of
                true -> xa_air_v_op_arg1(B);
                false -> nil
            end,
            case ((Op =:= "") orelse
                (Ra =:= bot) orelse
                (Rb =:= bot) orelse
                ((Av =:= nil orelse Av =:= []) andalso (Bv =:= nil orelse Bv =:= []))) of
                true -> Rm;
                false -> case ((not (Av =:= nil orelse Av =:= [])) andalso (is_list(Rb) andalso Rb =/= [])) of
                    true -> Lo0 = case (is_list(Ra) andalso Ra =/= []) of
                        true -> al_car(Ra);
                        false -> nil
                    end,
                    Hi0 = case (is_list(Ra) andalso Ra =/= []) of
                        true -> al_cdr(Ra);
                        false -> nil
                    end,
                    Blo = al_car(Rb),
                    Bhi = al_cdr(Rb),
                    Nlo = case (((Op =:= "l.ge") orelse (Op =:= "l.eq")) andalso (not (Blo =:= nil orelse Blo =:= []))) of
                        true -> case ((Lo0 =:= nil orelse Lo0 =:= []) orelse (Blo > Lo0)) of
                            true -> Blo;
                            false -> Lo0
                        end;
                        false -> case ((Op =:= "l.gt") andalso
                            (not (Blo =:= nil orelse Blo =:= [])) andalso
                            (Blo < 4611686018427387903)) of
                            true -> Tlo = (Blo + 1),
                            case ((Lo0 =:= nil orelse Lo0 =:= []) orelse (Tlo > Lo0)) of
                                true -> Tlo;
                                false -> Lo0
                            end;
                            false -> case ((Op =:= "l.ne") andalso
                                (not (Blo =:= nil orelse Blo =:= [])) andalso
                                (not (Bhi =:= nil orelse Bhi =:= [])) andalso
                                (Blo == Bhi) andalso
                                (not (Lo0 =:= nil orelse Lo0 =:= [])) andalso
                                (Lo0 == Blo)) of
                                true -> (Lo0 + 1);
                                false -> Lo0
                            end
                        end
                    end,
                    Nhi = case (((Op =:= "l.le") orelse (Op =:= "l.eq")) andalso (not (Bhi =:= nil orelse Bhi =:= []))) of
                        true -> case ((Hi0 =:= nil orelse Hi0 =:= []) orelse (Bhi < Hi0)) of
                            true -> Bhi;
                            false -> Hi0
                        end;
                        false -> case ((Op =:= "l.lt") andalso
                            (not (Bhi =:= nil orelse Bhi =:= [])) andalso
                            (Bhi > -4611686018427387904)) of
                            true -> Thi = (Bhi - 1),
                            case ((Hi0 =:= nil orelse Hi0 =:= []) orelse (Thi < Hi0)) of
                                true -> Thi;
                                false -> Hi0
                            end;
                            false -> case ((Op =:= "l.ne") andalso
                                (not (Blo =:= nil orelse Blo =:= [])) andalso
                                (not (Bhi =:= nil orelse Bhi =:= [])) andalso
                                (Blo == Bhi) andalso
                                (not (Hi0 =:= nil orelse Hi0 =:= [])) andalso
                                (Hi0 == Bhi)) of
                                true -> (Hi0 - 1);
                                false -> Hi0
                            end
                        end
                    end,
                    case al_truthy(xa_air_ipa_lr_rng_ok_p(Nlo, Nhi)) of
                        true -> al_put(Rm, Av, al_cons(Nlo, Nhi));
                        false -> Rm
                    end;
                    false -> case ((not (Bv =:= nil orelse Bv =:= [])) andalso (is_list(Ra) andalso Ra =/= [])) of
                        true -> xa_air_ipa_lr_edge_rm(
                            [
                                case (Op =:= "l.lt") of
                                    true -> "l.gt";
                                    false -> case (Op =:= "l.le") of
                                        true -> "l.ge";
                                        false -> case (Op =:= "l.gt") of
                                            true -> "l.lt";
                                            false -> case (Op =:= "l.ge") of
                                                true -> "l.le";
                                                false -> Op
                                            end
                                        end
                                    end
                                end,
                                B,
                                A
                            ],
                            true,
                            Rm,
                            AddkM
                        );
                        false -> Rm
                    end
                end
            end
    end.

%% Align finite endpoints of `l.val.bits(fix)` bounds in `rm` to multiples of 8 and propagate back to `vrm`.
% local
xa_air_ipa_lr_sync_one(An, Rm, VbitsM, Vrm) ->
    V1 = case (An =:= nil orelse An =:= []) of
        true -> nil;
        false -> maps:get(An, VbitsM, nil)
    end,
    R1 = case (V1 =:= nil orelse V1 =:= []) of
        true -> nil;
        false -> maps:get(An, Rm, nil)
    end,
    case (not ((not (V1 =:= nil orelse V1 =:= [])) andalso (is_list(R1) andalso R1 =/= []))) of
        true -> al_cons(Rm, Vrm);
        false ->
            Lo = case al_null(al_car(R1)) of
                true -> nil;
                false -> xa_air_dp_sar_exact((al_car(R1) + 7), 3)
            end,
            Hi = case al_null(al_cdr(R1)) of
                true -> nil;
                false -> xa_air_dp_sar_exact(al_cdr(R1), 3)
            end,
            case al_truthy(xa_air_ipa_lr_rng_ok_p(Lo, Hi)) of
                true ->
                    al_cons(al_put(Rm, An, al_cons(case (Lo =:= nil orelse Lo =:= []) of
    true -> nil;
    false -> (Lo * 8)
end, case (Hi =:= nil orelse Hi =:= []) of
    true -> nil;
    false -> (Hi * 8)
end)), al_put(Vrm, V1, al_cons(Lo, Hi)));
                false -> al_cons(Rm, Vrm)
            end
    end.

%% Sync both operands of comparison `ci` between `rm` and `vrm`, returning `(rm . vrm)`.
% local
xa_air_ipa_lr_sync_vrm(Ci, Rm, VbitsM, Vrm) ->
    case (not (is_list(Ci) andalso Ci =/= [])) of
        true -> al_cons(Rm, Vrm);
        false ->
            A = al_nth(1, Ci),
            B = al_nth(2, Ci),
            An = case (xa_air_v_op_tag(A) =:= var) of
                true -> xa_air_v_op_arg1(A);
                false -> nil
            end,
            Bn = case (xa_air_v_op_tag(B) =:= var) of
                true -> xa_air_v_op_arg1(B);
                false -> nil
            end,
            P1 = xa_air_ipa_lr_sync_one(An, Rm, VbitsM, Vrm),
            xa_air_ipa_lr_sync_one(Bn, al_car(P1), VbitsM, al_cdr(P1))
    end.

%% Load block 0 entry params from frozen `(plen-m prng-m)` into `(lm vrm)`; unseen candidate params stay `'top`/`'bot`.
% -spec xa_air_ipa_lr_load_entry(any(), any(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_ipa_lr_load_entry(Nm, IsCand, Ps, Idx, PlenM, PrngM, Lm, Vrm) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(Lm, Vrm);
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            Pfs = xa_air_v_param_facts(P),
            K = (Nm ++ ":" ++ al_str(Idx)),
            Lv = case al_truthy(IsCand) of
                true -> maps:get(K, PlenM, nil);
                false -> nil
            end,
            Rv = case al_truthy(IsCand) of
                true -> maps:get(K, PrngM, nil);
                false -> nil
            end,
            Lm1 = case ((is_list(Lv) andalso Lv =/= []) andalso (al_car(Lv) =:= len)) of
                true -> al_put(Lm, Pn, Lv);
                false -> case (al_truthy(IsCand) andalso
                    ((Lv =:= nil orelse Lv =:= []) orelse (Lv =:= top)) andalso
                    al_truthy(xa_air_dp_vec_kind_p(Pfs))) of
                    true -> al_put(Lm, Pn, top);
                    false -> case (not al_null(xa_air_dp_len_is_fact(Pfs))) of
                        true -> al_put(Lm, Pn, al_cons(len, xa_air_dp_len_is_fact(Pfs)));
                        false -> Lm
                    end
                end
            end,
            Vrm1 = case (is_list(Rv) andalso Rv =/= []) of
                true -> al_put(Vrm, Pn, Rv);
                false -> case (al_truthy(IsCand) andalso
                    ((Rv =:= nil orelse Rv =:= []) orelse (Rv =:= bot)) andalso
                    al_truthy(xa_air_v_has_fact_p(Pfs, "fix"))) of
                    true -> al_put(Vrm, Pn, bot);
                    false -> case ((not al_truthy(IsCand)) andalso
                        al_truthy(xa_air_v_has_fact_p(Pfs, "fix")) andalso
                        al_pairp(xa_air_opt_kb_param_rng(Pfs))) of
                        true -> al_put(Vrm, Pn, xa_air_opt_kb_param_rng(Pfs));
                        false -> Vrm
                    end
                end
            end,
            xa_air_ipa_lr_load_entry(Nm, IsCand, al_cdr(Ps), al_wrap((Idx + 1)), PlenM, PrngM, Lm1, Vrm1)
    end.

%% Load non-entry block params from `(blen-m brng-m)`; handler blocks ALWAYS load conservative `'bot`-len / `'top`-range!
% -spec xa_air_ipa_lr_load_bp(any(), any(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_ipa_lr_load_bp(Pfx, IsHandler, Ps, Idx, BlenM, BrngM, Lm, Vrm) ->
    case (al_truthy(IsHandler) orelse (Ps =:= nil orelse Ps =:= [])) of
        true -> al_cons(Lm, Vrm);
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            Pty = al_str(xa_air_v_param_type(P)),
            Pfs = xa_air_v_param_facts(P),
            K = (Pfx ++ al_str(Idx)),
            Lv = maps:get(K, BlenM, nil),
            Rv = maps:get(K, BrngM, nil),
            Lm1 = case ((is_list(Lv) andalso Lv =/= []) andalso (al_car(Lv) =:= len)) of
                true -> al_put(Lm, Pn, Lv);
                false -> case (((Lv =:= nil orelse Lv =:= []) orelse (Lv =:= top)) andalso (Pty =:= "val")) of
                    true -> al_put(Lm, Pn, top);
                    false -> Lm
                end
            end,
            Vrm1 = case (is_list(Rv) andalso Rv =/= []) of
                true -> al_put(Vrm, Pn, Rv);
                false -> case (((Rv =:= nil orelse Rv =:= []) orelse (Rv =:= bot)) andalso (Pty =:= "val")) of
                    true -> al_put(Vrm, Pn, bot);
                    false -> Vrm
                end
            end,
            xa_air_ipa_lr_load_bp(Pfx, nil, al_cdr(Ps), al_wrap((Idx + 1)), BlenM, BrngM, Lm1, Vrm1)
    end.

%% Merge one call (`blk-edge-p = nil`) or intra-function block edge (`blk-edge-p = t`) into `(nplen nprng chg)`.
%% `self-id` (`x := x`) is ONLY permitted on intra-function block edges (never across distinct functions!).
% -spec xa_air_ipa_lr_merge_call(any(), any(), any(), any(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_ipa_lr_merge_call(Tgt, BlkEdgeP, Args, Ps, Idx, Lm, Vrm, Nplen, Nprng, WidenP, Chg) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [Nplen, Nprng, Chg];
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            Pty = al_str(xa_air_v_param_type(P)),
            Pfs = xa_air_v_param_facts(P),
            K = (Tgt ++ ":" ++ al_str(Idx)),
            HasA = (is_list(Args) andalso Args =/= []),
            A = case al_truthy(HasA) of
                true -> al_car(Args);
                false -> nil
            end,
            SelfId = case al_truthy(BlkEdgeP) of
                true ->
                    case al_truthy(HasA) of
                        true ->
                            ((xa_air_v_op_tag(A) =:= var) andalso (xa_air_v_op_arg1(A) =:= Pn));
                        false -> nil
                    end;
                false -> nil
            end,
            OldL = maps:get(K, Nplen, nil),
            NewL = case al_truthy(SelfId) of
                true -> OldL;
                false -> case (Pty =:= "val") of
                    true -> xa_air_ipa_lr_len_meet(
                        OldL,
                        case al_truthy(HasA) of
                            true -> xa_air_ipa_lr_val_len(A, Lm);
                            false -> bot
                        end
                    );
                    false -> bot
                end
            end,
            LChg = (not (OldL =:= NewL)),
            OldR = maps:get(K, Nprng, nil),
            NewR = case al_truthy(SelfId) of
                true -> OldR;
                false -> case ((Pty =:= "val") andalso
                    (al_truthy(BlkEdgeP) orelse al_truthy(xa_air_v_has_fact_p(Pfs, "fix")))) of
                    true -> xa_air_ipa_lr_rng_join(
                        OldR,
                        case al_truthy(HasA) of
                            true -> xa_air_ipa_lr_val_rng(A, Vrm);
                            false -> top
                        end,
                        WidenP
                    );
                    false -> top
                end
            end,
            RChg = (not (OldR =:= NewR)),
            xa_air_ipa_lr_merge_call(
                Tgt,
                BlkEdgeP,
                case al_truthy(HasA) of
                    true -> al_cdr(Args);
                    false -> nil
                end,
                al_cdr(Ps),
                al_wrap((Idx + 1)),
                Lm,
                Vrm,
                case al_truthy(LChg) of
                    true -> al_put(Nplen, K, NewL);
                    false -> Nplen
                end,
                case al_truthy(RChg) of
                    true -> al_put(Nprng, K, NewR);
                    false -> Nprng
                end,
                WidenP,
                case Chg of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case LChg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> RChg end
                end
            )
    end.

%% Merge call arguments into candidate `tgt` and, for a W13-C worker symbol, its checked fallback partner so any
%% later `xa-air-wproof-l-check` demotion cannot invalidate inferred `(len-is K)` or `(range lo hi)` facts.
xa_air_ipa_lr_merge_site(Tgt, Args, Cands, Lm, Vrm, Nplen, Nprng, WidenP, Chg) ->
    Cfn = maps:get(Tgt, Cands, nil),
    Mr1 = case (Cfn =:= nil orelse Cfn =:= []) of
        true -> [Nplen, Nprng, Chg];
        false ->
            xa_air_ipa_lr_merge_call(
                Tgt,
                nil,
                Args,
                xa_air_fn_params(Cfn),
                0,
                Lm,
                Vrm,
                Nplen,
                Nprng,
                WidenP,
                Chg
            )
    end,
    Pt = xa_air_wproof_partner(Tgt),
    Pfn = case (Pt =:= nil orelse Pt =:= []) of
        true -> nil;
        false -> maps:get(Pt, Cands, nil)
    end,
    case (Pfn =:= nil orelse Pfn =:= []) of
        true -> Mr1;
        false ->
            xa_air_ipa_lr_merge_call(
                Pt,
                nil,
                Args,
                xa_air_fn_params(Pfn),
                0,
                Lm,
                Vrm,
                al_nth(0, Mr1),
                al_nth(1, Mr1),
                WidenP,
                al_nth(2, Mr1)
            )
    end.

%% Transfer instructions in one AIR-L block for `(len-is K)` + `(range lo hi)` IPA.
% local
% -spec xa_air_ipa_lr_insts(any(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_ipa_lr_insts(Insts, I, N, Valtbl, Cands, Lpres, RlenM, RrngM, Lm, Rm, Vrm, VbitsM, AddkM, CmpM, Nplen, Nprng, WidenP, Chg) ->
    case (I >= N) of
        true -> [Lm, Rm, Vrm, VbitsM, AddkM, CmpM, Nplen, Nprng, Chg];
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            One = ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))),
            D0 = case al_truthy(One) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            IsCall = (((Op =:= "call") orelse (Op =:= "call.u")) andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')),
            Tgt = case al_truthy(IsCall) of
                true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                false -> nil
            end,
            Cfn = case (Tgt =:= nil orelse Tgt =:= []) of
                true -> nil;
                false -> maps:get(Tgt, Cands, nil)
            end,
            Mr = case (Tgt =:= nil orelse Tgt =:= []) of
                true -> [Nplen, Nprng, Chg];
                false -> xa_air_ipa_lr_merge_site(Tgt, al_cdr(Args), Cands, Lm, Vrm, Nplen, Nprng, WidenP, Chg)
            end,
            Lm1 = case (not al_truthy(One)) of
                true -> Lm;
                false -> case ((Op =:= "call.rt") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                    true -> Rtn = al_str(xa_air_v_op_arg1(al_car(Args))),
                    case (al_truthy(xa_air_ipa_lr_make_rt_p(Rtn)) andalso al_pairp(al_cdr(Args))) of
                        true -> Nr = xa_air_ipa_lr_val_rng(al_nth(1, Args), Vrm),
                        case ((is_list(Nr) andalso Nr =/= []) andalso
                            (not al_null(al_car(Nr))) andalso
                            (not al_null(al_cdr(Nr))) andalso
                            (al_car(Nr) == al_cdr(Nr)) andalso
                            (al_car(Nr) >= 0) andalso
                            (al_car(Nr) =< 1048576)) of
                            true -> al_put(Lm, D0, al_cons(len, al_car(Nr)));
                            false -> Lm
                        end;
                        false -> case (al_truthy(xa_air_ipa_lr_set_rt_p(Rtn)) andalso al_pairp(al_cdr(Args))) of
                            true -> Lv = xa_air_ipa_lr_val_len(al_nth(1, Args), Lm),
                            case ((Lv =:= top) orelse ((is_list(Lv) andalso Lv =/= []) andalso (al_car(Lv) =:= len))) of
                                true -> al_put(Lm, D0, Lv);
                                false -> Lm
                            end;
                            false -> Lm
                        end
                    end;
                    false -> case ((Op =:= "h.refine") andalso (is_list(Args) andalso Args =/= [])) of
                        true -> Lv_1 = xa_air_ipa_lr_val_len(al_car(Args), Lm),
                        case ((Lv_1 =:= top) orelse ((is_list(Lv_1) andalso Lv_1 =/= []) andalso (al_car(Lv_1) =:= len))) of
                            true -> al_put(Lm, D0, Lv_1);
                            false -> Lm
                        end;
                        false -> case ((not (Tgt =:= nil orelse Tgt =:= [])) andalso
                            maps:is_key(Tgt, Lpres) andalso
                            al_pairp(al_cdr(Args))) of
                            true -> Lv_2 = xa_air_ipa_lr_val_len(al_nth(1, Args), Lm),
                            case ((Lv_2 =:= top) orelse ((is_list(Lv_2) andalso Lv_2 =/= []) andalso (al_car(Lv_2) =:= len))) of
                                true -> al_put(Lm, D0, Lv_2);
                                false -> Lm
                            end;
                            false -> case (not (Cfn =:= nil orelse Cfn =:= [])) of
                                true -> Rl = maps:get(Tgt, RlenM, nil),
                                case ((Rl =:= nil orelse Rl =:= []) orelse (Rl =:= top)) of
                                    true -> al_put(Lm, D0, top);
                                    false -> case ((is_list(Rl) andalso Rl =/= []) andalso (al_car(Rl) =:= len)) of
                                        true -> al_put(Lm, D0, Rl);
                                        false -> Lm
                                    end
                                end;
                                false -> Lm
                            end
                        end
                    end
                end
            end,
            Vrm1 = case (not al_truthy(One)) of
                true -> Vrm;
                false -> case ((Op =:= "h.const") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= 'imm-i')) of
                    true -> K = xa_air_v_op_arg1(al_car(Args)),
                    case (is_number(K) andalso
                        (not is_float(K)) andalso
                        (K >= -1152921504606846976) andalso
                        (K =< 1152921504606846975)) of
                        true -> al_put(Vrm, D0, al_cons(K, K));
                        false -> Vrm
                    end;
                    false -> case ((Op =:= "l.fix.word") andalso (is_list(Args) andalso Args =/= [])) of
                        true -> Ir = xa_air_ipa_lr_i64_rng(al_car(Args), Rm, AddkM),
                        case (Ir =:= bot) of
                            true -> al_put(Vrm, D0, bot);
                            false -> case (is_list(Ir) andalso Ir =/= []) of
                                true -> Lo = case al_null(al_car(Ir)) of
                                    true -> nil;
                                    false -> xa_air_dp_sar_exact(al_car(Ir), 3)
                                end,
                                Hi = case al_null(al_cdr(Ir)) of
                                    true -> nil;
                                    false -> xa_air_dp_sar_exact(al_cdr(Ir), 3)
                                end,
                                Lo1 = case ((not (Lo =:= nil orelse Lo =:= [])) andalso
                                    (Lo >= -1152921504606846976) andalso
                                    (Lo =< 1152921504606846975)) of
                                    true -> Lo;
                                    false -> nil
                                end,
                                Hi1 = case ((not (Hi =:= nil orelse Hi =:= [])) andalso
                                    (Hi >= -1152921504606846976) andalso
                                    (Hi =< 1152921504606846975)) of
                                    true -> Hi;
                                    false -> nil
                                end,
                                case al_truthy(xa_air_ipa_lr_rng_ok_p(Lo1, Hi1)) of
                                    true -> al_put(Vrm, D0, al_cons(Lo1, Hi1));
                                    false -> Vrm
                                end;
                                false -> Vrm
                            end
                        end;
                        false -> case ((Op =:= "h.refine") andalso (is_list(Args) andalso Args =/= [])) of
                            true -> Vr = xa_air_ipa_lr_val_rng(al_car(Args), Vrm),
                            case ((Vr =:= bot) orelse (is_list(Vr) andalso Vr =/= [])) of
                                true -> al_put(Vrm, D0, Vr);
                                false -> Vrm
                            end;
                            false -> case ((Op =:= "l.select") andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_pairp(al_cdr(Args)) andalso
                                al_pairp(al_cdr(al_cdr(Args)))) of
                                true -> Vr_1 = xa_air_ipa_lr_rng_join(
                                    xa_air_ipa_lr_val_rng(al_nth(1, Args), Vrm),
                                    xa_air_ipa_lr_val_rng(al_nth(2, Args), Vrm),
                                    nil
                                ),
                                case ((Vr_1 =:= bot) orelse (is_list(Vr_1) andalso Vr_1 =/= [])) of
                                    true -> al_put(Vrm, D0, Vr_1);
                                    false -> Vrm
                                end;
                                false -> case (not (Cfn =:= nil orelse Cfn =:= [])) of
                                    true -> Rr = maps:get(Tgt, RrngM, nil),
                                    case ((Rr =:= nil orelse Rr =:= []) orelse (Rr =:= bot)) of
                                        true -> al_put(Vrm, D0, bot);
                                        false -> case (is_list(Rr) andalso Rr =/= []) of
                                            true -> al_put(Vrm, D0, Rr);
                                            false -> Vrm
                                        end
                                    end;
                                    false -> Vrm
                                end
                            end
                        end
                    end
                end
            end,
            Vbits1 = case (al_truthy(One) andalso
                (Op =:= "l.val.bits") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                al_truthy(xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_car(Args)), Valtbl), "fix"))) of
                true -> al_put(VbitsM, D0, xa_air_v_op_arg1(al_car(Args)));
                false -> VbitsM
            end,
            Addk1 = case (al_truthy(One) andalso
                ((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args))) of
                true ->
                    A0 = al_nth(0, Args),
                    A1 = al_nth(1, Args),
                    case ((xa_air_v_op_tag(A0) =:= var) andalso
                        (xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                        is_number(xa_air_v_op_arg1(A1)) andalso
                        (not is_float(xa_air_v_op_arg1(A1)))) of
                        true -> K_1 = xa_air_v_op_arg1(A1),
                        al_put(AddkM, D0, al_cons(xa_air_v_op_arg1(A0), case (Op =:= "l.add") of
    true -> K_1;
    false -> (0 - K_1)
end));
                        false -> case ((Op =:= "l.add") andalso
                            (xa_air_v_op_tag(A1) =:= var) andalso
                            (xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                            is_number(xa_air_v_op_arg1(A0)) andalso
                            (not is_float(xa_air_v_op_arg1(A0)))) of
                            true -> al_put(AddkM, D0, al_cons(xa_air_v_op_arg1(A1), xa_air_v_op_arg1(A0)));
                            false -> AddkM
                        end
                    end;
                false -> AddkM
            end,
            Rm1 = case (not al_truthy(One)) of
                true -> Rm;
                false -> case ((Op =:= "l.val.bits") andalso (is_list(Args) andalso Args =/= [])) of
                    true -> Vr_2 = xa_air_ipa_lr_val_rng(al_car(Args), Vrm1),
                    case (Vr_2 =:= bot) of
                        true -> al_put(Rm, D0, bot);
                        false -> case (is_list(Vr_2) andalso Vr_2 =/= []) of
                            true -> Lo_1 = case al_null(al_car(Vr_2)) of
                                true -> nil;
                                false -> (al_car(Vr_2) * 8)
                            end,
                            Hi_1 = case al_null(al_cdr(Vr_2)) of
                                true -> nil;
                                false -> (al_cdr(Vr_2) * 8)
                            end,
                            case al_truthy(xa_air_ipa_lr_rng_ok_p(Lo_1, Hi_1)) of
                                true -> al_put(Rm, D0, al_cons(Lo_1, Hi_1));
                                false -> Rm
                            end;
                            false -> Rm
                        end
                    end;
                    false -> xa_air_ipa_lr_i64_op(D0, Op, Args, Valtbl, Lm1, Rm, AddkM)
                end
            end,
            Cmp1 = case (al_truthy(One) andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)) andalso
                ((Op =:= "l.lt") orelse
                    (Op =:= "l.le") orelse
                    (Op =:= "l.gt") orelse
                    (Op =:= "l.ge") orelse
                    (Op =:= "l.eq") orelse
                    (Op =:= "l.ne"))) of
                true -> al_put(CmpM, D0, [Op, al_nth(0, Args), al_nth(1, Args)]);
                false -> CmpM
            end,
            xa_air_ipa_lr_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Cands,
                Lpres,
                RlenM,
                RrngM,
                Lm1,
                Rm1,
                Vrm1,
                Vbits1,
                Addk1,
                Cmp1,
                al_nth(0, Mr),
                al_nth(1, Mr),
                WidenP,
                al_nth(2, Mr)
            )
    end.

%% Interval transfer for one `i64`-producing AIR-L instruction (load len, bitops, shifts, add/sub, sext/zext, select).
% local
xa_air_ipa_lr_i64_op(D0, Op, Args, Valtbl, Lm1, Rm, AddkM) ->
    case ((Op =:= "l.load") andalso
        (xa_list_len(Args) =:= 3) andalso
        (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-type') andalso
        (al_str(xa_air_v_op_arg1(al_nth(0, Args))) =:= "i64") andalso
        (xa_air_v_op_tag(al_nth(2, Args)) =:= 'imm-i')) of
        true -> Off = xa_air_v_op_arg1(al_nth(2, Args)),
        case (Off == 3) of
            true -> Lv = xa_air_ipa_lr_val_len(al_nth(1, Args), Lm1),
            case (Lv =:= top) of
                true -> al_put(Rm, D0, bot);
                false -> case ((is_list(Lv) andalso Lv =/= []) andalso (al_car(Lv) =:= len)) of
                    true -> al_put(Rm, D0, al_cons(al_cdr(Lv), al_cdr(Lv)));
                    false -> case al_truthy(xa_air_opt_licm_vec_len_args_p(Args, Valtbl)) of
                        true -> al_put(Rm, D0, al_cons(0, 1152921504606846975));
                        false -> Rm
                    end
                end
            end;
            false -> case ((Off == 6) andalso al_truthy(xa_air_opt_licm_vec_len_args_p(Args, Valtbl))) of
                true -> al_put(Rm, D0, al_cons(0, 1152921504606846975));
                false -> Rm
            end
        end;
        false -> case ((Op =:= "l.ctz") orelse (Op =:= "l.clz") orelse (Op =:= "l.popcnt")) of
            true -> al_put(Rm, D0, al_cons(0, 64));
            false -> case ((Op =:= "l.sext") orelse (Op =:= "l.zext")) of
                true -> S = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')) of
                    true -> al_nth(1, Args);
                    false -> al_car(Args)
                end,
                Sty = case (S =:= nil orelse S =:= []) of
                    true -> "";
                    false -> al_str(xa_air_v_op_type(S, Valtbl))
                end,
                Sp = (Op =:= "l.sext"),
                case ((not al_truthy(Sp)) andalso (Sty =:= "b1")) of
                    true -> al_put(Rm, D0, al_cons(0, 1));
                    false -> case (Sty =:= "i8") of
                        true -> al_put(Rm, D0, case al_truthy(Sp) of
    true -> al_cons(-128, 127);
    false -> al_cons(0, 255)
end);
                        false -> case (Sty =:= "i16") of
                            true -> al_put(Rm, D0, case al_truthy(Sp) of
    true -> al_cons(-32768, 32767);
    false -> al_cons(0, 65535)
end);
                            false -> case (Sty =:= "i32") of
                                true -> al_put(Rm, D0, case al_truthy(Sp) of
    true -> al_cons(-2147483648, 2147483647);
    false -> al_cons(0, 4294967295)
end);
                                false -> Rm
                            end
                        end
                    end
                end;
                false -> case ((Op =:= "l.and") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                    true -> A0 = al_nth(0, Args),
                    A1 = al_nth(1, Args),
                    R0 = xa_air_ipa_lr_i64_rng(A0, Rm, AddkM),
                    R1 = xa_air_ipa_lr_i64_rng(A1, Rm, AddkM),
                    K = case ((xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                        al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(A1))) andalso
                        (xa_air_v_op_arg1(A1) >= 0)) of
                        true -> xa_air_v_op_arg1(A1);
                        false -> case ((xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                            al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(A0))) andalso
                            (xa_air_v_op_arg1(A0) >= 0)) of
                            true -> xa_air_v_op_arg1(A0);
                            false -> nil
                        end
                    end,
                    Nn0 = ((is_list(R0) andalso R0 =/= []) andalso (not al_null(al_car(R0))) andalso (al_car(R0) >= 0)),
                    Nn1 = ((is_list(R1) andalso R1 =/= []) andalso (not al_null(al_car(R1))) andalso (al_car(R1) >= 0)),
                    Nhi = case ((not (K =:= nil orelse K =:= [])) andalso al_truthy(Nn0) andalso (not al_null(al_cdr(R0)))) of
                        true -> case (al_cdr(R0) < K) of
                            true -> al_cdr(R0);
                            false -> K
                        end;
                        false -> case ((not (K =:= nil orelse K =:= [])) andalso al_truthy(Nn1) andalso (not al_null(al_cdr(R1)))) of
                            true -> case (al_cdr(R1) < K) of
                                true -> al_cdr(R1);
                                false -> K
                            end;
                            false -> case (not (K =:= nil orelse K =:= [])) of
                                true -> K;
                                false -> case (al_truthy(Nn0) andalso (not al_null(al_cdr(R0)))) of
                                    true -> al_cdr(R0);
                                    false -> case (al_truthy(Nn1) andalso (not al_null(al_cdr(R1)))) of
                                        true -> al_cdr(R1);
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end,
                    case ((not (Nhi =:= nil orelse Nhi =:= [])) orelse al_truthy(Nn0) orelse al_truthy(Nn1)) of
                        true -> al_put(Rm, D0, al_cons(0, Nhi));
                        false -> Rm
                    end;
                    false -> case ((Op =:= "l.sar") andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        al_pairp(al_cdr(Args)) andalso
                        (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                        al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(al_nth(1, Args))))) of
                        true -> Ra = xa_air_ipa_lr_i64_rng(al_nth(0, Args), Rm, AddkM),
                        K_1 = xa_air_opt_kb_shcount(xa_air_v_op_arg1(al_nth(1, Args))),
                        case (Ra =:= bot) of
                            true -> al_put(Rm, D0, bot);
                            false -> case (is_list(Ra) andalso Ra =/= []) of
                                true -> Lo0 = case al_null(al_car(Ra)) of
                                    true -> nil;
                                    false -> xa_air_dp_sar_exact(al_car(Ra), K_1)
                                end,
                                Hi0 = case al_null(al_cdr(Ra)) of
                                    true -> nil;
                                    false -> xa_air_dp_sar_exact(al_cdr(Ra), K_1)
                                end,
                                case al_truthy(xa_air_ipa_lr_rng_ok_p(Lo0, Hi0)) of
                                    true -> al_put(Rm, D0, al_cons(Lo0, Hi0));
                                    false -> Rm
                                end;
                                false -> Rm
                            end
                        end;
                        false -> case ((Op =:= "l.shl") andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            al_pairp(al_cdr(Args)) andalso
                            (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                            (xa_air_v_op_arg1(al_nth(1, Args)) == 3)) of
                            true -> Ra_1 = xa_air_ipa_lr_i64_rng(al_nth(0, Args), Rm, AddkM),
                            case (Ra_1 =:= bot) of
                                true -> al_put(Rm, D0, bot);
                                false -> case ((is_list(Ra_1) andalso Ra_1 =/= []) andalso
                                    (not al_null(al_car(Ra_1))) andalso
                                    (not al_null(al_cdr(Ra_1)))) of
                                    true -> Lo0_1 = (al_car(Ra_1) * 8),
                                    Hi0_1 = (al_cdr(Ra_1) * 8),
                                    case ((Lo0_1 >= -9223372036854775808) andalso (Hi0_1 =< 9223372036854775807)) of
                                        true -> al_put(Rm, D0, al_cons(Lo0_1, Hi0_1));
                                        false -> Rm
                                    end;
                                    false -> Rm
                                end
                            end;
                            false -> case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_pairp(al_cdr(Args))) of
                                true -> Ra_2 = xa_air_ipa_lr_i64_rng(al_nth(0, Args), Rm, AddkM),
                                Rb = xa_air_ipa_lr_i64_rng(al_nth(1, Args), Rm, AddkM),
                                case ((Ra_2 =:= bot) orelse (Rb =:= bot)) of
                                    true -> al_put(Rm, D0, bot);
                                    false -> case ((is_list(Ra_2) andalso Ra_2 =/= []) andalso
                                        (is_list(Rb) andalso Rb =/= []) andalso
                                        (not al_null(al_car(Ra_2))) andalso
                                        (not al_null(al_cdr(Ra_2))) andalso
                                        (not al_null(al_car(Rb))) andalso
                                        (not al_null(al_cdr(Rb)))) of
                                        true -> SubP = (Op =:= "l.sub"),
                                        Lo0_2 = case al_truthy(SubP) of
                                            true -> (al_car(Ra_2) - al_cdr(Rb));
                                            false -> (al_car(Ra_2) + al_car(Rb))
                                        end,
                                        Hi0_2 = case al_truthy(SubP) of
                                            true -> (al_cdr(Ra_2) - al_car(Rb));
                                            false -> (al_cdr(Ra_2) + al_cdr(Rb))
                                        end,
                                        case ((Lo0_2 >= -9223372036854775808) andalso (Hi0_2 =< 9223372036854775807)) of
                                            true -> al_put(Rm, D0, al_cons(Lo0_2, Hi0_2));
                                            false -> Rm
                                        end;
                                        false -> Rm
                                    end
                                end;
                                false -> case ((Op =:= "l.select") andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    al_pairp(al_cdr(Args)) andalso
                                    al_pairp(al_cdr(al_cdr(Args)))) of
                                    true -> R = xa_air_ipa_lr_rng_join(
                                        xa_air_ipa_lr_i64_rng(al_nth(1, Args), Rm, AddkM),
                                        xa_air_ipa_lr_i64_rng(al_nth(2, Args), Rm, AddkM),
                                        nil
                                    ),
                                    case ((R =:= bot) orelse (is_list(R) andalso R =/= [])) of
                                        true -> al_put(Rm, D0, R);
                                        false -> Rm
                                    end;
                                    false -> Rm
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Merge outgoing edge args into block-entry maps `(nplen nprng blen brng)` and per-block predecessor state `pred-st`.
%% Back-edges to block 0 (entry-block loop headers!) merge into `nplen`/`nprng` so entry params soundly include loop values.
% local
xa_air_ipa_lr_push_edge(Nm, Tref, Blkidx, Blks, Lm, Rm, Vrm, VbitsM, AddkM, Nplen, Nprng, Blen, Brng, PredSt, WidenP, Chg) ->
    Tbn = al_str(xa_air_v_op_arg1(Tref)),
    Tbi = maps:get(Tbn, Blkidx, nil),
    Targs = al_nth(2, Tref),
    case (Tbi =:= nil orelse Tbi =:= []) of
        true -> [Nplen, Nprng, Blen, Brng, PredSt, Chg];
        false -> case (Tbi =:= 0) of
            true -> Bps = xa_air_blk_params(al_at(Blks, 0)),
            Mr = xa_air_ipa_lr_merge_call(Nm, true, Targs, Bps, 0, Lm, Vrm, Nplen, Nprng, WidenP, Chg),
            [al_nth(0, Mr), al_nth(1, Mr), Blen, Brng, al_put(PredSt, 0, multi), al_nth(2, Mr)];
            false -> Tblk = al_at(Blks, Tbi),
            Bps_1 = xa_air_blk_params(Tblk),
            Mr_1 = case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Tblk), "handler")) of
                true -> [Blen, Brng, Chg];
                false ->
                    xa_air_ipa_lr_merge_call(
                        (Nm ++ ":" ++ Tbn),
                        true,
                        Targs,
                        Bps_1,
                        0,
                        Lm,
                        Vrm,
                        Blen,
                        Brng,
                        WidenP,
                        Chg
                    )
            end,
            Ps1 = begin
                Old = maps:get(Tbi, PredSt, nil),
                case (Old =:= nil orelse Old =:= []) of
                    true -> al_put(PredSt, Tbi, [Lm, Rm, Vrm, VbitsM, AddkM]);
                    false -> al_put(PredSt, Tbi, multi)
                end
            end,
            [Nplen, Nprng, al_nth(0, Mr_1), al_nth(1, Mr_1), Ps1, al_nth(2, Mr_1)]
        end
    end.

%% Push all switch target edges in `ops` into `(nplen nprng blen brng pred-st chg)`.
% local
xa_air_ipa_lr_push_sw(Nm, Ops, Blkidx, Blks, Lm, Rm, Vrm, VbitsM, AddkM, Nplen, Nprng, Blen, Brng, PredSt, WidenP, Chg) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> [Nplen, Nprng, Blen, Brng, PredSt, Chg];
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            case (Tg =:= 'blk-ref') of
                true -> E = xa_air_ipa_lr_push_edge(
                    Nm,
                    Op,
                    Blkidx,
                    Blks,
                    Lm,
                    Rm,
                    Vrm,
                    VbitsM,
                    AddkM,
                    Nplen,
                    Nprng,
                    Blen,
                    Brng,
                    PredSt,
                    WidenP,
                    Chg
                ),
                xa_air_ipa_lr_push_sw(
                    Nm,
                    al_cdr(Ops),
                    Blkidx,
                    Blks,
                    Lm,
                    Rm,
                    Vrm,
                    VbitsM,
                    AddkM,
                    al_nth(0, E),
                    al_nth(1, E),
                    al_nth(2, E),
                    al_nth(3, E),
                    al_nth(4, E),
                    WidenP,
                    al_nth(5, E)
                );
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_ipa_lr_push_sw(
                        Nm,
                        al_cons(al_nth(2, Op), al_cdr(Ops)),
                        Blkidx,
                        Blks,
                        Lm,
                        Rm,
                        Vrm,
                        VbitsM,
                        AddkM,
                        Nplen,
                        Nprng,
                        Blen,
                        Brng,
                        PredSt,
                        WidenP,
                        Chg
                    );
                    false -> xa_air_ipa_lr_push_sw(
                        Nm,
                        al_cdr(Ops),
                        Blkidx,
                        Blks,
                        Lm,
                        Rm,
                        Vrm,
                        VbitsM,
                        AddkM,
                        Nplen,
                        Nprng,
                        Blen,
                        Brng,
                        PredSt,
                        WidenP,
                        Chg
                    )
                end
            end
    end.

%% Mark any target block `tbi` with `rpo-pos(b) >= rpo-pos(tbi)` as a back-edge target in `be-m`.
% local
% -spec xa_air_ipa_lr_be_ops(any(), integer(), any(), any(), any()) -> any().
xa_air_ipa_lr_be_ops(Ops, BPos, Blkidx, RpoPos, BeM) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> BeM;
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            case (Tg =:= 'blk-ref') of
                true -> Tbi = maps:get(al_str(xa_air_v_op_arg1(Op)), Blkidx, nil),
                Tpos = case (Tbi =:= nil orelse Tbi =:= []) of
                    true -> nil;
                    false -> maps:get(Tbi, RpoPos, nil)
                end,
                xa_air_ipa_lr_be_ops(
                    al_cdr(Ops),
                    BPos,
                    Blkidx,
                    RpoPos,
                    case ((not (Tpos =:= nil orelse Tpos =:= [])) andalso (BPos >= Tpos)) of
                        true -> al_put(BeM, Tbi, true);
                        false -> BeM
                    end
                );
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_ipa_lr_be_ops(al_cons(al_nth(2, Op), al_cdr(Ops)), BPos, Blkidx, RpoPos, BeM);
                    false -> xa_air_ipa_lr_be_ops(al_cdr(Ops), BPos, Blkidx, RpoPos, BeM)
                end
            end
    end.

%% Collect exact set of back-edge target block IDs in `blks` from RPO numbering (never trusting `loop-header` attrs).
% local
xa_air_ipa_lr_be_scan(Rpo, Blks, Blkidx, RpoPos, BeM) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> BeM;
        false ->
            B = al_car(Rpo),
            Tm = xa_air_blk_term(al_at(Blks, B)),
            Bpos = maps:get(B, RpoPos, nil),
            xa_air_ipa_lr_be_scan(
                al_cdr(Rpo),
                Blks,
                Blkidx,
                RpoPos,
                case ((Tm =:= nil orelse Tm =:= []) orelse (Bpos =:= nil orelse Bpos =:= [])) of
                    true -> BeM;
                    false -> xa_air_ipa_lr_be_ops(xa_air_term_args(Tm), Bpos, Blkidx, RpoPos, BeM)
                end
            )
    end.

%% Transfer one AIR-L function in RPO during one IPA round (inheriting strict-dominator exit state at joins).
%% `pi = (rpo idom be-m inst-tgts)`; back-edge targets load frozen `blen`/`brng`, and handler/`inst-tgts` blocks stay top/bot.
% local
xa_air_ipa_lr_fn_rpo(Fn, Rpo, Pi, Cands, Lpres, Plen, Rlen, Blen, Prng, Brng, Rrng, PredSt, ExitSt, Nplen, Nrlen, Nblen, Nprng, Nbrng, Nrrng, WidenP, Chg) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [Nplen, Nrlen, Nblen, Nprng, Nbrng, Nrrng, Chg];
        false ->
            B = al_car(Rpo),
            Nm = al_str(xa_air_fn_name(Fn)),
            Blks = xa_air_fn_blocks(Fn),
            Blk = al_at(Blks, B),
            Blkidx = xa_air_fn_blkidx(Fn),
            Idom = al_nth(1, Pi),
            BeM = al_nth(2, Pi),
            InstTgts = al_nth(3, Pi),
            Bn = al_str(xa_air_blk_name(Blk)),
            Pst0 = maps:get(B, PredSt, nil),
            IsBe = maps:is_key(B, BeM),
            IsHnd = case xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    maps:is_key(Bn, InstTgts)
            end,
            Pst = case al_truthy(IsHnd) of
                true -> nil;
                false -> case ((not al_truthy(IsBe)) andalso (is_list(Pst0) andalso Pst0 =/= [])) of
                    true -> Pst0;
                    false -> case (B > 0) of
                        true -> D = maps:get(B, Idom, nil),
                        case (D =:= nil orelse D =:= []) of
                            true -> nil;
                            false -> maps:get(D, ExitSt, nil)
                        end;
                        false -> nil
                    end
                end
            end,
            Lm0 = case (is_list(Pst) andalso Pst =/= []) of
                true -> al_nth(0, Pst);
                false -> #{}
            end,
            Rm0 = case (is_list(Pst) andalso Pst =/= []) of
                true -> al_nth(1, Pst);
                false -> #{}
            end,
            Vrm0 = case (is_list(Pst) andalso Pst =/= []) of
                true -> al_nth(2, Pst);
                false -> #{}
            end,
            Vb0 = case (is_list(Pst) andalso Pst =/= []) of
                true -> al_nth(3, Pst);
                false -> #{}
            end,
            Ak0 = case (is_list(Pst) andalso Pst =/= []) of
                true -> al_nth(4, Pst);
                false -> #{}
            end,
            Bpr = case (B =:= 0) of
                true -> xa_air_ipa_lr_load_entry(
                    Nm,
                    (maps:is_key(Nm, Cands) andalso (not al_truthy(IsHnd))),
                    xa_air_blk_params(Blk),
                    0,
                    Plen,
                    Prng,
                    Lm0,
                    Vrm0
                );
                false -> case al_truthy(IsBe) of
                    true -> xa_air_ipa_lr_load_bp(
                        (Nm ++ ":" ++ (Bn ++ ":")),
                        IsHnd,
                        xa_air_blk_params(Blk),
                        0,
                        Blen,
                        Brng,
                        Lm0,
                        Vrm0
                    );
                    false -> xa_air_ipa_lr_load_bp(
                        (Nm ++ ":" ++ (Bn ++ ":")),
                        IsHnd,
                        xa_air_blk_params(Blk),
                        0,
                        Nblen,
                        Nbrng,
                        Lm0,
                        Vrm0
                    )
                end
            end,
            Insts = xa_air_blk_insts(Blk),
            Ir = xa_air_ipa_lr_insts(
                Insts,
                0,
                al_len(Insts),
                xa_air_fn_valtbl(Fn),
                Cands,
                Lpres,
                Rlen,
                Rrng,
                al_car(Bpr),
                Rm0,
                al_cdr(Bpr),
                Vb0,
                Ak0,
                #{},
                Nplen,
                Nprng,
                WidenP,
                Chg
            ),
            Lm1 = al_nth(0, Ir),
            Rm1 = al_nth(1, Ir),
            Vrm1 = al_nth(2, Ir),
            Vb1 = al_nth(3, Ir),
            Ak1 = al_nth(4, Ir),
            Cm1 = al_nth(5, Ir),
            Np1 = al_nth(6, Ir),
            Npr1 = al_nth(7, Ir),
            Ch1 = al_nth(8, Ir),
            Ex1 = al_put(ExitSt, B, [Lm1, Rm1, Vrm1, Vb1, Ak1]),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Targs = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            case ((Top =:= "br") andalso
                (is_list(Targs) andalso Targs =/= []) andalso
                al_pairp(al_cdr(Targs)) andalso
                al_pairp(al_cdr(al_cdr(Targs)))) of
                true -> Cop = al_nth(0, Targs),
                Ci = case (xa_air_v_op_tag(Cop) =:= var) of
                    true -> maps:get(xa_air_v_op_arg1(Cop), Cm1, nil);
                    false -> nil
                end,
                Pt = xa_air_ipa_lr_sync_vrm(Ci, xa_air_ipa_lr_edge_rm(Ci, true, Rm1, Ak1), Vb1, Vrm1),
                Pf = xa_air_ipa_lr_sync_vrm(Ci, xa_air_ipa_lr_edge_rm(Ci, nil, Rm1, Ak1), Vb1, Vrm1),
                E1 = xa_air_ipa_lr_push_edge(
                    Nm,
                    al_nth(1, Targs),
                    Blkidx,
                    Blks,
                    Lm1,
                    al_car(Pt),
                    al_cdr(Pt),
                    Vb1,
                    Ak1,
                    Np1,
                    Npr1,
                    Nblen,
                    Nbrng,
                    PredSt,
                    WidenP,
                    Ch1
                ),
                E2 = xa_air_ipa_lr_push_edge(
                    Nm,
                    al_nth(2, Targs),
                    Blkidx,
                    Blks,
                    Lm1,
                    al_car(Pf),
                    al_cdr(Pf),
                    Vb1,
                    Ak1,
                    al_nth(0, E1),
                    al_nth(1, E1),
                    al_nth(2, E1),
                    al_nth(3, E1),
                    al_nth(4, E1),
                    WidenP,
                    al_nth(5, E1)
                ),
                xa_air_ipa_lr_fn_rpo(
                    Fn,
                    al_cdr(Rpo),
                    Pi,
                    Cands,
                    Lpres,
                    Plen,
                    Rlen,
                    Blen,
                    Prng,
                    Brng,
                    Rrng,
                    al_nth(4, E2),
                    Ex1,
                    al_nth(0, E2),
                    Nrlen,
                    al_nth(2, E2),
                    al_nth(1, E2),
                    al_nth(3, E2),
                    Nrrng,
                    WidenP,
                    al_nth(5, E2)
                );
                false -> case ((Top =:= "jump") andalso (is_list(Targs) andalso Targs =/= [])) of
                    true -> E1_1 = xa_air_ipa_lr_push_edge(
                        Nm,
                        al_car(Targs),
                        Blkidx,
                        Blks,
                        Lm1,
                        Rm1,
                        Vrm1,
                        Vb1,
                        Ak1,
                        Np1,
                        Npr1,
                        Nblen,
                        Nbrng,
                        PredSt,
                        WidenP,
                        Ch1
                    ),
                    xa_air_ipa_lr_fn_rpo(
                        Fn,
                        al_cdr(Rpo),
                        Pi,
                        Cands,
                        Lpres,
                        Plen,
                        Rlen,
                        Blen,
                        Prng,
                        Brng,
                        Rrng,
                        al_nth(4, E1_1),
                        Ex1,
                        al_nth(0, E1_1),
                        Nrlen,
                        al_nth(2, E1_1),
                        al_nth(1, E1_1),
                        al_nth(3, E1_1),
                        Nrrng,
                        WidenP,
                        al_nth(5, E1_1)
                    );
                    false -> case (Top =:= "switch") of
                        true -> E1_2 = xa_air_ipa_lr_push_sw(
                            Nm,
                            Targs,
                            Blkidx,
                            Blks,
                            Lm1,
                            Rm1,
                            Vrm1,
                            Vb1,
                            Ak1,
                            Np1,
                            Npr1,
                            Nblen,
                            Nbrng,
                            PredSt,
                            WidenP,
                            Ch1
                        ),
                        xa_air_ipa_lr_fn_rpo(
                            Fn,
                            al_cdr(Rpo),
                            Pi,
                            Cands,
                            Lpres,
                            Plen,
                            Rlen,
                            Blen,
                            Prng,
                            Brng,
                            Rrng,
                            al_nth(4, E1_2),
                            Ex1,
                            al_nth(0, E1_2),
                            Nrlen,
                            al_nth(2, E1_2),
                            al_nth(1, E1_2),
                            al_nth(3, E1_2),
                            Nrrng,
                            WidenP,
                            al_nth(5, E1_2)
                        );
                        false -> case (((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) andalso
                            (is_list(Targs) andalso Targs =/= []) andalso
                            (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym')) of
                            true -> Tgt = al_str(xa_air_v_op_arg1(al_car(Targs))),
                            Cfn = maps:get(Tgt, Cands, nil),
                            Mr = xa_air_ipa_lr_merge_site(Tgt, al_cdr(Targs), Cands, Lm1, Vrm1, Np1, Npr1, WidenP, Ch1),
                            OldRl = maps:get(Nm, Nrlen, nil),
                            NewRl = case maps:is_key(Nm, Cands) of
                                true ->
                                    xa_air_ipa_lr_len_meet(
                                        OldRl,
                                        case (Cfn =:= nil orelse Cfn =:= []) of
                                            true -> bot;
                                            false -> maps:get(Tgt, Rlen, nil)
                                        end
                                    );
                                false -> bot
                            end,
                            RlChg = (maps:is_key(Nm, Cands) andalso (not (OldRl =:= NewRl))),
                            OldRr = maps:get(Nm, Nrrng, nil),
                            Trr = case (Cfn =:= nil orelse Cfn =:= []) of
                                true -> top;
                                false ->
                                    V = maps:get(Tgt, Rrng, nil),
                                    case (V =:= nil orelse V =:= []) of
                                        true -> bot;
                                        false -> V
                                    end
                            end,
                            NewRr = case maps:is_key(Nm, Cands) of
                                true -> xa_air_ipa_lr_rng_join(OldRr, Trr, WidenP);
                                false -> top
                            end,
                            RrChg = (maps:is_key(Nm, Cands) andalso (not (OldRr =:= NewRr))),
                            xa_air_ipa_lr_fn_rpo(
                                Fn,
                                al_cdr(Rpo),
                                Pi,
                                Cands,
                                Lpres,
                                Plen,
                                Rlen,
                                Blen,
                                Prng,
                                Brng,
                                Rrng,
                                PredSt,
                                Ex1,
                                al_nth(0, Mr),
                                case al_truthy(RlChg) of
                                    true -> al_put(Nrlen, Nm, NewRl);
                                    false -> Nrlen
                                end,
                                Nblen,
                                al_nth(1, Mr),
                                Nbrng,
                                case al_truthy(RrChg) of
                                    true -> al_put(Nrrng, Nm, NewRr);
                                    false -> Nrrng
                                end,
                                WidenP,
                                case al_nth(2, Mr) of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        case RlChg of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> RrChg end
                                end
                            );
                            false -> case (Top =:= "ret") of
                                true -> OldRl_1 = maps:get(Nm, Nrlen, nil),
                                RetL = case ((is_list(Targs) andalso Targs =/= []) andalso al_null(al_cdr(Targs))) of
                                    true -> xa_air_ipa_lr_val_len(al_car(Targs), Lm1);
                                    false -> bot
                                end,
                                NewRl_1 = case maps:is_key(Nm, Cands) of
                                    true -> xa_air_ipa_lr_len_meet(OldRl_1, RetL);
                                    false -> bot
                                end,
                                RlChg_1 = (maps:is_key(Nm, Cands) andalso (not (OldRl_1 =:= NewRl_1))),
                                OldRr_1 = maps:get(Nm, Nrrng, nil),
                                RetR = case ((is_list(Targs) andalso Targs =/= []) andalso al_null(al_cdr(Targs))) of
                                    true -> xa_air_ipa_lr_val_rng(al_car(Targs), Vrm1);
                                    false -> top
                                end,
                                NewRr_1 = case maps:is_key(Nm, Cands) of
                                    true -> xa_air_ipa_lr_rng_join(OldRr_1, RetR, WidenP);
                                    false -> top
                                end,
                                RrChg_1 = (maps:is_key(Nm, Cands) andalso (not (OldRr_1 =:= NewRr_1))),
                                xa_air_ipa_lr_fn_rpo(
                                    Fn,
                                    al_cdr(Rpo),
                                    Pi,
                                    Cands,
                                    Lpres,
                                    Plen,
                                    Rlen,
                                    Blen,
                                    Prng,
                                    Brng,
                                    Rrng,
                                    PredSt,
                                    Ex1,
                                    Np1,
                                    case al_truthy(RlChg_1) of
                                        true -> al_put(Nrlen, Nm, NewRl_1);
                                        false -> Nrlen
                                    end,
                                    Nblen,
                                    Npr1,
                                    Nbrng,
                                    case al_truthy(RrChg_1) of
                                        true -> al_put(Nrrng, Nm, NewRr_1);
                                        false -> Nrrng
                                    end,
                                    WidenP,
                                    case Ch1 of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case RlChg_1 of AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5; _ -> RrChg_1 end
                                    end
                                );
                                false -> OldRl_2 = maps:get(Nm, Nrlen, nil),
                                BadR = (maps:is_key(Nm, Cands) andalso
                                    (not ((Top =:= "trap") orelse (Top =:= "unreachable") orelse (Top =:= "")))),
                                RlChg_2 = case al_truthy(BadR) of true -> (not (OldRl_2 =:= bot)); false -> nil end,
                                OldRr_2 = maps:get(Nm, Nrrng, nil),
                                RrChg_2 = case al_truthy(BadR) of true -> (not (OldRr_2 =:= top)); false -> nil end,
                                xa_air_ipa_lr_fn_rpo(
                                    Fn,
                                    al_cdr(Rpo),
                                    Pi,
                                    Cands,
                                    Lpres,
                                    Plen,
                                    Rlen,
                                    Blen,
                                    Prng,
                                    Brng,
                                    Rrng,
                                    PredSt,
                                    Ex1,
                                    Np1,
                                    case al_truthy(RlChg_2) of
                                        true -> al_put(Nrlen, Nm, bot);
                                        false -> Nrlen
                                    end,
                                    Nblen,
                                    Npr1,
                                    Nbrng,
                                    case al_truthy(RrChg_2) of
                                        true -> al_put(Nrrng, Nm, top);
                                        false -> Nrrng
                                    end,
                                    WidenP,
                                    case Ch1 of
                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                        _ ->
                                            case RlChg_2 of AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7; _ -> RrChg_2 end
                                    end
                                )
                            end
                        end
                    end
                end
            end
    end.

%% Build map `fn-name -> (list rpo idom be-m inst-tgts)` once before the AIR-L IPA fixpoint loop.
%% Functions with non-handler `h.case` targets include all body-referenced blocks in `rpo` with empty conservative `idom`.
%% Compute `(fn-name . (list rpo idom be-m inst-tgts))` for one function (pure, order-independent).
% local
xa_air_ipa_lr_pri_one(Fn) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    Blkidx = xa_air_fn_blkidx(Fn),
    case (Nb =:= 0) of
        true -> nil;
        false ->
            It = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
            HasIt = (al_len(It) > 0),
            Nm = al_str(xa_air_fn_name(Fn)),
            case (Nb =:= 1) of
                true -> Rpo = [0],
                Rpos = al_put(#{}, 0, 0),
                [Nm | [Rpo, al_put(#{}, 0, 0), xa_air_ipa_lr_be_scan(Rpo, Blks, Blkidx, Rpos, #{}), It]];
                false -> case (al_truthy(HasIt) andalso (not al_truthy(xa_air_opt_has_handler_p(Blks, 0, Nb)))) of
                    true -> Rpo_1 = al_car(xa_air_opt_blks_rpo_opt(Blks, Blkidx, true)),
                    Rpos_1 = xa_air_opt_build_rpo_num(Rpo_1, 0, #{}),
                    [Nm | [Rpo_1, #{}, xa_air_ipa_lr_be_scan(Rpo_1, Blks, Blkidx, Rpos_1, #{}), It]];
                    false -> Pri = xa_air_opt_blks_pri(Blks, Blkidx),
                    Rpo_2 = al_nth(1, Pri),
                    Rpos_2 = xa_air_opt_build_rpo_num(Rpo_2, 0, #{}),
                    [Nm | [Rpo_2, al_nth(2, Pri), xa_air_ipa_lr_be_scan(Rpo_2, Blks, Blkidx, Rpos_2, #{}), It]]
                end
            end
    end.

% local
% -spec xa_air_ipa_lr_pris_put(list(), integer(), integer(), any()) -> any().
xa_air_ipa_lr_pris_put(V, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            P = al_at(V, I),
            xa_air_ipa_lr_pris_put(
                V,
                al_wrap((I + 1)),
                N,
                case (P =:= nil orelse P =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, al_car(P), al_cdr(P))
                end
            )
    end.

xa_air_ipa_lr_pris(Fns, Acc) ->
    case ((al_len(Acc) =:= 0) andalso (xa_list_len(Fns) >= 8)) of
        true -> Rv = pmap_vec(fun xa_air_ipa_lr_pri_one/1, xa_air_list_to_vec(Fns)),
        xa_air_ipa_lr_pris_put(Rv, 0, al_len(Rv), #{});
        false -> case (Fns =:= nil orelse Fns =:= []) of
            true -> Acc;
            false -> P = xa_air_ipa_lr_pri_one(al_car(Fns)),
            xa_air_ipa_lr_pris(
                al_cdr(Fns),
                case (P =:= nil orelse P =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, al_car(P), al_cdr(P))
                end
            )
        end
    end.

%% True when no function name in `fns` contains `:` (guarantees first-`:` prefix slicing in `xa-air-ipa-lr-slice-by-fn` is injective).
% local
% -spec xa_air_ipa_lr_no_colon_fns_p(any()) -> boolean().
xa_air_ipa_lr_no_colon_fns_p(Fns) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> true;
        false -> case (string_find(al_str(xa_air_fn_name(al_car(Fns))), ":", 0) >= 0) of
            true -> nil;
            false -> xa_air_ipa_lr_no_colon_fns_p(al_cdr(Fns))
        end
    end.

%% Group `nm:bn:idx -> v` entries of `bm` by function-name prefix `nm` (before first `:`) in O(|bm|) once per round,
%% so each parallel `xa-air-ipa-lr-round-one` worker receives its exact seeded `nblen`/`nbrng` slice (100% sequential parity).
% local
xa_air_ipa_lr_slice_by_fn(Bm) ->
    case (al_len(Bm) =:= 0) of
        true -> #{};
        false ->
            al_map_fold(fun(Acc, K, V) -> S = case is_list(K) of
        true -> K;
        false -> al_str(K)
    end,
    P = string_find(S, ":", 0),
    case (P < 0) of
        true -> Acc;
        false ->
            Fnm = al_sub(S, 0, P),
            Old = maps:get(Fnm, Acc, nil),
            al_put(Acc, Fnm, al_put(case (Old =:= nil orelse Old =:= []) of
    true -> #{};
    false -> Old
end, K, V))
    end end, #{}, Bm)
    end.

%% Merge one worker's delta length/range maps into `(nplen nrlen nblen nprng nbrng nrrng chg)` deterministically.
% local
xa_air_ipa_lr_merge_len_m(Dm, Acc, Chg) ->
    al_map_fold(fun(St, K, V) -> M = al_car(St),
    Old = maps:get(K, M, nil),
    Nv = xa_air_ipa_lr_len_meet(Old, V),
    case (Old =:= Nv) of
        true -> St;
        false -> al_cons(al_put(M, K, Nv), true)
    end end, al_cons(Acc, Chg), Dm).

% local
xa_air_ipa_lr_merge_rng_m(Dm, Acc, WidenP, Chg) ->
    al_map_fold(fun(St, K, V) -> M = al_car(St),
    Old = maps:get(K, M, nil),
    Nv = xa_air_ipa_lr_rng_join(Old, V, WidenP),
    case (Old =:= Nv) of
        true -> St;
        false -> al_cons(al_put(M, K, Nv), true)
    end end, al_cons(Acc, Chg), Dm).

% local
xa_air_ipa_lr_round_one(T0) ->
    Fn = al_nth(0, T0),
    Sh = al_nth(1, T0),
    Nm = al_str(xa_air_fn_name(Fn)),
    Pi = maps:get(Nm, al_nth(0, Sh), nil),
    case (Pi =:= nil orelse Pi =:= []) of
        true -> nil;
        false ->
            Bl0 = begin
                M = maps:get(Nm, al_nth(10, Sh), nil),
                case (M =:= nil orelse M =:= []) of
                    true -> #{};
                    false -> M
                end
            end,
            Br0 = begin
                M_1 = maps:get(Nm, al_nth(11, Sh), nil),
                case (M_1 =:= nil orelse M_1 =:= []) of
                    true -> #{};
                    false -> M_1
                end
            end,
            xa_air_ipa_lr_fn_rpo(
                Fn,
                al_nth(0, Pi),
                Pi,
                al_nth(1, Sh),
                al_nth(2, Sh),
                al_nth(3, Sh),
                al_nth(4, Sh),
                al_nth(5, Sh),
                al_nth(6, Sh),
                al_nth(7, Sh),
                al_nth(8, Sh),
                #{},
                #{},
                #{},
                #{},
                Bl0,
                #{},
                Br0,
                #{},
                al_nth(9, Sh),
                nil
            )
    end.

% local
xa_air_ipa_lr_round_mk(Fns, Sh, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> xa_air_ipa_lr_round_mk(al_cdr(Fns), Sh, al_cons([al_car(Fns), Sh], Acc))
    end.

% local
% -spec xa_air_ipa_lr_round_merge(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_ipa_lr_round_merge(Rv, I, N, Nplen, Nrlen, Nblen, Nprng, Nbrng, Nrrng, WidenP, Chg) ->
    case (I >= N) of
        true -> [Nplen, Nrlen, Nblen, Nprng, Nbrng, Nrrng, Chg];
        false ->
            R = al_at(Rv, I),
            case (R =:= nil orelse R =:= []) of
                true ->
                    xa_air_ipa_lr_round_merge(
                        Rv,
                        al_wrap((I + 1)),
                        N,
                        Nplen,
                        Nrlen,
                        Nblen,
                        Nprng,
                        Nbrng,
                        Nrrng,
                        WidenP,
                        Chg
                    );
                false ->
                    P1 = xa_air_ipa_lr_merge_len_m(al_nth(0, R), Nplen, Chg),
                    P2 = xa_air_ipa_lr_merge_len_m(al_nth(1, R), Nrlen, al_cdr(P1)),
                    P3 = xa_air_ipa_lr_merge_len_m(al_nth(2, R), Nblen, al_cdr(P2)),
                    P4 = xa_air_ipa_lr_merge_rng_m(al_nth(3, R), Nprng, WidenP, al_cdr(P3)),
                    P5 = xa_air_ipa_lr_merge_rng_m(al_nth(4, R), Nbrng, WidenP, al_cdr(P4)),
                    P6 = xa_air_ipa_lr_merge_rng_m(al_nth(5, R), Nrrng, WidenP, al_cdr(P5)),
                    xa_air_ipa_lr_round_merge(
                        Rv,
                        al_wrap((I + 1)),
                        N,
                        al_car(P1),
                        al_car(P2),
                        al_car(P3),
                        al_car(P4),
                        al_car(P5),
                        al_car(P6),
                        WidenP,
                        al_cdr(P6)
                    )
            end
    end.

%% Sequential fallback loop for `xa-air-ipa-lr-round` (used on widening rounds, < 8 fns, or colon-bearing fn names).
% local
xa_air_ipa_lr_round_seq(Fns, Pris, Cands, Lpres, Plen, Rlen, Blen, Prng, Brng, Rrng, Nplen, Nrlen, Nblen, Nprng, Nbrng, Nrrng, WidenP, Chg) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> [Nplen, Nrlen, Nblen, Nprng, Nbrng, Nrrng, Chg];
        false ->
            Fn = al_car(Fns),
            Nm = al_str(xa_air_fn_name(Fn)),
            Pi = maps:get(Nm, Pris, nil),
            R = case (Pi =:= nil orelse Pi =:= []) of
                true -> [Nplen, Nrlen, Nblen, Nprng, Nbrng, Nrrng, Chg];
                false ->
                    xa_air_ipa_lr_fn_rpo(
                        Fn,
                        al_nth(0, Pi),
                        Pi,
                        Cands,
                        Lpres,
                        Plen,
                        Rlen,
                        Blen,
                        Prng,
                        Brng,
                        Rrng,
                        #{},
                        #{},
                        Nplen,
                        Nrlen,
                        Nblen,
                        Nprng,
                        Nbrng,
                        Nrrng,
                        WidenP,
                        Chg
                    )
            end,
            xa_air_ipa_lr_round_seq(
                al_cdr(Fns),
                Pris,
                Cands,
                Lpres,
                Plen,
                Rlen,
                Blen,
                Prng,
                Brng,
                Rrng,
                al_nth(0, R),
                al_nth(1, R),
                al_nth(2, R),
                al_nth(3, R),
                al_nth(4, R),
                al_nth(5, R),
                WidenP,
                al_nth(6, R)
            )
    end.

%% One synchronous IPA round over all module functions (exact parallel `pmap-vec` for `not widen-p` rounds >= 8 fns
%% with colon-free function names, pre-slicing `nblen`/`nbrng` per function for 100% sequential parity).
xa_air_ipa_lr_round(Fns, Pris, Cands, Lpres, Plen, Rlen, Blen, Prng, Brng, Rrng, Nplen, Nrlen, Nblen, Nprng, Nbrng, Nrrng, WidenP, Chg) ->
    case ((not al_truthy(WidenP)) andalso
        (xa_list_len(Fns) >= 8) andalso
        al_truthy(xa_air_ipa_lr_no_colon_fns_p(Fns))) of
        true ->
            BlBy = xa_air_ipa_lr_slice_by_fn(Nblen),
            BrBy = xa_air_ipa_lr_slice_by_fn(Nbrng),
            Sh = [Pris, Cands, Lpres, Plen, Rlen, Blen, Prng, Brng, Rrng, nil, BlBy, BrBy],
            Rv = pmap_vec(fun xa_air_ipa_lr_round_one/1, xa_air_ipa_lr_round_mk(Fns, Sh, nil)),
            xa_air_ipa_lr_round_merge(Rv, 0, al_len(Rv), Nplen, Nrlen, Nblen, Nprng, Nbrng, Nrrng, nil, Chg);
        false ->
            xa_air_ipa_lr_round_seq(
                Fns,
                Pris,
                Cands,
                Lpres,
                Plen,
                Rlen,
                Blen,
                Prng,
                Brng,
                Rrng,
                Nplen,
                Nrlen,
                Nblen,
                Nprng,
                Nbrng,
                Nrrng,
                WidenP,
                Chg
            )
    end.

%% Unordered `map-fold` Cousot narrowing intersection (exact equivalent of `xa-air-ipa-lr-narrow-inter`, zero `map-keys`).
% local
xa_air_ipa_lr_narrow_inter_fold(MOld, MNew) ->
    al_map_fold(fun(Out, K, Ov) -> case (Out =:= nil orelse Out =:= []) of
        true -> nil;
        false ->
            Nv = maps:get(K, MNew, nil),
            case ((Ov =:= nil orelse Ov =:= []) orelse (Ov =:= bot)) of
                true -> Out;
                false -> case ((Nv =:= nil orelse Nv =:= []) orelse (Nv =:= bot) orelse (Nv =:= top)) of
                    true -> al_put(Out, K, Ov);
                    false -> case (Ov =:= top) of
                        true -> al_put(Out, K, Nv);
                        false -> case ((is_list(Ov) andalso Ov =/= []) andalso (is_list(Nv) andalso Nv =/= [])) of
                            true -> Lo = case al_null(al_car(Ov)) of
                                true -> al_car(Nv);
                                false -> case al_null(al_car(Nv)) of
                                    true -> al_car(Ov);
                                    false -> case (al_car(Nv) > al_car(Ov)) of
                                        true -> al_car(Nv);
                                        false -> al_car(Ov)
                                    end
                                end
                            end,
                            Hi = case al_null(al_cdr(Ov)) of
                                true -> al_cdr(Nv);
                                false -> case al_null(al_cdr(Nv)) of
                                    true -> al_cdr(Ov);
                                    false -> case (al_cdr(Nv) < al_cdr(Ov)) of
                                        true -> al_cdr(Nv);
                                        false -> al_cdr(Ov)
                                    end
                                end
                            end,
                            case al_truthy(xa_air_ipa_lr_rng_ok_p(Lo, Hi)) of
                                true -> al_put(Out, K, al_cons(Lo, Hi));
                                false -> nil
                            end;
                            false -> nil
                        end
                    end
                end
            end
    end end, #{}, MOld).

%% Sound Cousot narrowing loop (`rem` steps) `X_{k+1} = X_k ∩ F(X_k)` from verified post-fixpoint `X_0`.
% -spec xa_air_ipa_lr_narrow(any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_ipa_lr_narrow(Fns, Pris, Cands, Lpres, Plen, Rlen, Blen, Prng, Brng, Rrng, Rem) ->
    case (Rem =< 0) of
        true -> [Plen, Rlen, Blen, Prng, Brng, Rrng];
        false ->
            Nr = xa_air_ipa_lr_round(
                Fns,
                Pris,
                Cands,
                Lpres,
                Plen,
                Rlen,
                Blen,
                Prng,
                Brng,
                Rrng,
                Plen,
                Rlen,
                Blen,
                #{},
                #{},
                #{},
                nil,
                nil
            ),
            Pr1 = xa_air_ipa_lr_narrow_inter_fold(Prng, al_nth(3, Nr)),
            Br1 = case (Pr1 =:= nil orelse Pr1 =:= []) of
                true -> nil;
                false -> xa_air_ipa_lr_narrow_inter_fold(Brng, al_nth(4, Nr))
            end,
            Rr1 = case (Br1 =:= nil orelse Br1 =:= []) of
                true -> nil;
                false -> xa_air_ipa_lr_narrow_inter_fold(Rrng, al_nth(5, Nr))
            end,
            case ((Pr1 =:= nil orelse Pr1 =:= []) orelse
                (Br1 =:= nil orelse Br1 =:= []) orelse
                (Rr1 =:= nil orelse Rr1 =:= [])) of
                true -> [Plen, Rlen, Blen, #{}, #{}, #{}];
                false -> case ((Pr1 =:= Prng) andalso (Br1 =:= Brng) andalso (Rr1 =:= Rrng)) of
                    true -> [Plen, Rlen, Blen, Pr1, Br1, Rr1];
                    false -> xa_air_ipa_lr_narrow(Fns, Pris, Cands, Lpres, Plen, Rlen, Blen, Pr1, Br1, Rr1, al_wrap((Rem - 1)))
                end
            end
    end.

%% Iterate AIR-L IPA fixpoint (exact rounds 0..11, directional widening 12..35, then 8 Cousot narrowing steps).
% local
% -spec xa_air_ipa_lr_fixpoint(any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_ipa_lr_fixpoint(Fns, Pris, Cands, Lpres, Plen, Rlen, Blen, Prng, Brng, Rrng, Rnd) ->
    case (Rnd >= 36) of
        true -> nil;
        false ->
            WidenP = (Rnd >= 12),
            R = xa_air_ipa_lr_round(
                Fns,
                Pris,
                Cands,
                Lpres,
                Plen,
                Rlen,
                Blen,
                Prng,
                Brng,
                Rrng,
                Plen,
                Rlen,
                Blen,
                Prng,
                Brng,
                Rrng,
                WidenP,
                nil
            ),
            case al_truthy(al_nth(6, R)) of
                true ->
                    xa_air_ipa_lr_fixpoint(
                        Fns,
                        Pris,
                        Cands,
                        Lpres,
                        al_nth(0, R),
                        al_nth(1, R),
                        al_nth(2, R),
                        al_nth(3, R),
                        al_nth(4, R),
                        al_nth(5, R),
                        al_wrap((Rnd + 1))
                    );
                false ->
                    xa_air_ipa_lr_narrow(
                        Fns,
                        Pris,
                        Cands,
                        Lpres,
                        al_nth(0, R),
                        al_nth(1, R),
                        al_nth(2, R),
                        al_nth(3, R),
                        al_nth(4, R),
                        al_nth(5, R),
                        8
                    )
            end
    end.

%% Check whether length maps `(plen rlen blen)` stabilized between two rounds.
% local
% -spec xa_air_ipa_lr_len_only_fp(any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_ipa_lr_len_only_fp(Fns, Pris, Cands, Lpres, Plen, Rlen, Blen, Rnd) ->
    case (Rnd >= 18) of
        true -> nil;
        false ->
            R = xa_air_ipa_lr_round(
                Fns,
                Pris,
                Cands,
                Lpres,
                Plen,
                Rlen,
                Blen,
                #{},
                #{},
                #{},
                Plen,
                Rlen,
                Blen,
                #{},
                #{},
                #{},
                true,
                nil
            ),
            case ((Plen =:= al_nth(0, R)) andalso (Rlen =:= al_nth(1, R)) andalso (Blen =:= al_nth(2, R))) of
                true -> [al_nth(0, R), al_nth(1, R), al_nth(2, R), #{}, #{}, #{}];
                false ->
                    xa_air_ipa_lr_len_only_fp(
                        Fns,
                        Pris,
                        Cands,
                        Lpres,
                        al_nth(0, R),
                        al_nth(1, R),
                        al_nth(2, R),
                        al_wrap((Rnd + 1))
                    )
            end
    end.

%% Replace or insert `(range lo hi)` in fact list `fs`, returning `(fs1 . chg)` only if strictly tighter.
% local
xa_air_ipa_lr_add_rng(Fs, Lo, Hi) ->
    Old = xa_air_opt_kb_param_rng(Fs),
    case ((is_list(Old) andalso Old =/= []) andalso (al_car(Old) >= Lo) andalso (al_cdr(Old) =< Hi)) of
        true -> [Fs];
        false ->
            Nlo = case (is_list(Old) andalso Old =/= []) of
                true ->
                    case (Lo > al_car(Old)) of
                        true -> Lo;
                        false -> al_car(Old)
                    end;
                false -> Lo
            end,
            Nhi = case (is_list(Old) andalso Old =/= []) of
                true ->
                    case (Hi < al_cdr(Old)) of
                        true -> Hi;
                        false -> al_cdr(Old)
                    end;
                false -> Hi
            end,
            case (Nlo > Nhi) of
                true -> [Fs];
                false -> al_cons(al_cons(["range", Nlo, Nhi], xa_air_ipa_lr_drop_rng(Fs, nil)), true)
            end
    end.

%% Remove existing `(range ...)` facts from `fs`.
xa_air_ipa_lr_drop_rng(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Fs)) andalso (al_str(al_car(al_car(Fs))) =:= "range")) of
            true -> xa_air_ipa_lr_drop_rng(al_cdr(Fs), Acc);
            false -> xa_air_ipa_lr_drop_rng(al_cdr(Fs), al_cons(al_car(Fs), Acc))
        end
    end.

%% Stamp converged `(len-is K)` and `(range lo hi)` onto param list `ps` under `key-pfx`.
% -spec xa_air_ipa_lr_stamp_ps(any(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_ipa_lr_stamp_ps(Ps, KeyPfx, Idx, LenM, RngM, Acc, Chg) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(lists:reverse(Acc), Chg);
        false ->
            P = al_car(Ps),
            K = (KeyPfx ++ ":" ++ al_str(Idx)),
            Fs0 = xa_air_v_param_facts(P),
            Lv = maps:get(K, LenM, nil),
            AddL = case (is_list(Lv) andalso Lv =/= []) of
                true ->
                    case (al_car(Lv) =:= len) of
                        true ->
                            case al_truthy(xa_air_dp_vec_kind_p(Fs0)) of
                                true ->
                                    al_null(xa_air_dp_len_is_fact(Fs0));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Fs1 = case al_truthy(AddL) of
                true -> al_cons(["len-is", al_cdr(Lv)], Fs0);
                false -> Fs0
            end,
            Rv = maps:get(K, RngM, nil),
            Rr = case ((is_list(Rv) andalso Rv =/= []) andalso al_truthy(xa_air_v_has_fact_p(Fs1, "fix"))) of
                true ->
                    Rlo = case al_null(al_car(Rv)) of
                        true -> -1152921504606846976;
                        false -> al_car(Rv)
                    end,
                    Rhi = case al_null(al_cdr(Rv)) of
                        true -> 1152921504606846975;
                        false -> al_cdr(Rv)
                    end,
                    case ((Rlo =< Rhi) andalso ((Rlo > -1152921504606846976) orelse (Rhi < 1152921504606846975))) of
                        true -> xa_air_ipa_lr_add_rng(Fs1, Rlo, Rhi);
                        false -> [Fs1]
                    end;
                false -> [Fs1]
            end,
            Pchg = case AddL of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(Rr) end,
            xa_air_ipa_lr_stamp_ps(
                al_cdr(Ps),
                KeyPfx,
                al_wrap((Idx + 1)),
                LenM,
                RngM,
                al_cons(case al_truthy(Pchg) of
                    true -> [xa_air_v_param_name(P), xa_air_v_param_type(P), al_car(Rr)];
                    false -> P
                end, Acc),
                case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Pchg end
            )
    end.

%% Stamp converged facts onto non-entry, non-handler, non-`inst-tgts` blocks (params + call-result lengths/ranges) of `fn`.
% -spec xa_air_ipa_lr_stamp_blks(any(), any(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_ipa_lr_stamp_blks(Nm, Blks, B, Nb, IsCand, InstTgts, Rlen, Rrng, Blen, Brng, Edits) ->
    case (B >= Nb) of
        true -> Edits;
        false ->
            Blk = al_at(Blks, B),
            Bn = al_str(xa_air_blk_name(Blk)),
            Bps = xa_air_blk_params(Blk),
            BpR = case ((not al_truthy(IsCand)) orelse
                (Bps =:= nil orelse Bps =:= []) orelse
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) orelse
                maps:is_key(Bn, InstTgts)) of
                true -> [Bps];
                false -> xa_air_ipa_lr_stamp_ps(Bps, (Nm ++ ":" ++ Bn), 0, Blen, Brng, nil, nil)
            end,
            Insts = xa_air_blk_insts(Blk),
            Ir = xa_air_ipa_lr_stamp_insts(Insts, 0, al_len(Insts), Rlen, Rrng, nil, nil),
            xa_air_ipa_lr_stamp_blks(
                Nm,
                Blks,
                al_wrap((B + 1)),
                Nb,
                IsCand,
                InstTgts,
                Rlen,
                Rrng,
                Blen,
                Brng,
                case (al_truthy(al_cdr(BpR)) orelse al_truthy(al_cdr(Ir))) of
                    true ->
                        al_put(Edits, B, xa_air_mk_blk(
                    B,
                    xa_air_blk_name(Blk),
                    al_car(BpR),
                    al_car(Ir),
                    xa_air_blk_term(Blk),
                    xa_air_blk_attrs(Blk)
                ));
                    false -> Edits
                end
            )
    end.

%% Stamp converged facts onto entry/loop params and call-result lengths/ranges, applying `rel-m` `len-sub` seeds via `dom-prop`.
%% Apply inferred IPA facts to one function (pure, order-preserving `pmap-vec` worker for >= 8 fns).
% local
xa_air_ipa_lr_apply_one(T0) ->
    Fn = al_car(T0),
    Sh = al_cdr(T0),
    Pris = al_nth(0, Sh),
    Cands = al_nth(1, Sh),
    Plen = al_nth(2, Sh),
    Rlen = al_nth(3, Sh),
    Blen = al_nth(4, Sh),
    Prng = al_nth(5, Sh),
    Brng = al_nth(6, Sh),
    Rrng = al_nth(7, Sh),
    RelM = al_nth(8, Sh),
    Nm = al_str(xa_air_fn_name(Fn)),
    IsCand = maps:is_key(Nm, Cands),
    Pi = maps:get(Nm, Pris, nil),
    InstTgts = case (is_list(Pi) andalso Pi =/= []) of
        true -> al_nth(3, Pi);
        false -> #{}
    end,
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    case (Nb =:= 0) of
        true -> Fn;
        false ->
            B0 = al_at(Blks, 0),
            B0Ok = case al_truthy(IsCand) of
                true ->
                    (not maps:is_key(al_str(xa_air_blk_name(B0)), InstTgts));
                false -> nil
            end,
            Rseed = case al_truthy(B0Ok) of
                true -> xa_air_ipa_lsub_seed_ps(Nm, xa_air_blk_params(B0), 0, xa_air_blk_params(B0), RelM, nil, #{});
                false -> #{}
            end,
            HasRel = (al_len(Rseed) > 0),
            FpR = case al_truthy(B0Ok) of
                true -> xa_air_ipa_lr_stamp_ps(xa_air_fn_params(Fn), Nm, 0, Plen, Prng, nil, nil);
                false -> [xa_air_fn_params(Fn)]
            end,
            BpR = case al_truthy(B0Ok) of
                true -> xa_air_ipa_lr_stamp_ps(xa_air_blk_params(B0), Nm, 0, Plen, Prng, nil, nil);
                false -> [xa_air_blk_params(B0)]
            end,
            I0 = xa_air_blk_insts(B0),
            Ir0 = xa_air_ipa_lr_stamp_insts(I0, 0, al_len(I0), Rlen, Rrng, nil, nil),
            Ed0 = case (al_truthy(al_cdr(BpR)) orelse al_truthy(al_cdr(Ir0))) of
                true ->
                    al_put(#{}, 0, xa_air_mk_blk(
    0,
    xa_air_blk_name(B0),
    al_car(BpR),
    al_car(Ir0),
    xa_air_blk_term(B0),
    xa_air_blk_attrs(B0)
));
                false -> #{}
            end,
            Edits = xa_air_ipa_lr_stamp_blks(Nm, Blks, 1, Nb, IsCand, InstTgts, Rlen, Rrng, Blen, Brng, Ed0),
            case ((not al_truthy(al_cdr(FpR))) andalso (al_len(Edits) =:= 0) andalso (not al_truthy(HasRel))) of
                true -> Fn;
                false ->
                    Nblks = case (al_len(Edits) =:= 0) of
                        true -> Blks;
                        false -> xa_air_opt_h_merge_blks(Blks, 0, Nb, Edits, nil)
                    end,
                    Fn1 = case ((not al_truthy(al_cdr(FpR))) andalso (al_len(Edits) =:= 0)) of
                        true -> Fn;
                        false ->
                            xa_air_opt_rebuild_fn(
                                xa_air_mk_fn(
                                    xa_air_fn_name(Fn),
                                    al_car(FpR),
                                    xa_air_fn_rets(Fn),
                                    xa_air_fn_effects(Fn),
                                    xa_air_fn_caps(Fn),
                                    Nblks,
                                    #{},
                                    nil,
                                    #{},
                                    xa_air_fn_attrs(Fn)
                                ),
                                Nblks
                            )
                    end,
                    Fn1r = case al_truthy(HasRel) of
                        true -> xa_air_opt_l_dom_prop_core_rel(Fn1, Rseed);
                        false -> Fn1
                    end,
                    case ((Fn1r =:= Fn) andalso (not al_truthy(al_cdr(FpR))) andalso (al_len(Edits) =:= 0)) of
                        true -> Fn;
                        false -> xa_air_opt_unbox_tag_iv_fn(xa_air_opt_drop_dead_bp_fn(xa_air_opt_licm_fn(xa_air_opt_l_fn_pre(Fn1r))))
                    end
            end
    end.

% local
xa_air_ipa_lr_apply_fns(Fns, Pris, Cands, Plen, Rlen, Blen, Prng, Brng, Rrng, RelM, Acc) ->
    Sh = [Pris, Cands, Plen, Rlen, Blen, Prng, Brng, Rrng, RelM],
    case ((Acc =:= nil orelse Acc =:= []) andalso (xa_list_len(Fns) >= 8)) of
        true -> xa_be_x64_vec_to_list(pmap_vec(fun xa_air_ipa_lr_apply_one/1, xa_air_opt_par_mk_tasks(Fns, Sh, nil)));
        false -> case (Fns =:= nil orelse Fns =:= []) of
            true -> lists:reverse(Acc);
            false -> xa_air_ipa_lr_apply_fns(
                al_cdr(Fns),
                Pris,
                Cands,
                Plen,
                Rlen,
                Blen,
                Prng,
                Brng,
                Rrng,
                RelM,
                al_cons(xa_air_ipa_lr_apply_one(al_cons(al_car(Fns), Sh)), Acc)
            )
        end
    end.

%% Whole-module AIR-L IPA pass inferring exact `(len-is K)`, `(range lo hi)`, and relational `len(s) - K` bounds.
xa_air_ipa_len_range_l_mod(Fns, ModData) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Fns;
        false ->
            Sc = xa_air_ipa2_scan_fns(Fns, xa_air_ipa2_scan_data(ModData, #{}), #{}),
            Cands = xa_air_ipa2_build_cands(Fns, al_car(Sc), al_cdr(Sc), #{}),
            case (al_len(Cands) =:= 0) of
                true -> Fns;
                false ->
                    Pris = xa_air_ipa_lr_pris(Fns, #{}),
                    Lpres = xa_air_ipa_lr_lpres(Fns, Pris, #{}),
                    Fxp0 = xa_air_ipa_lr_fixpoint(Fns, Pris, Cands, Lpres, #{}, #{}, #{}, #{}, #{}, #{}, 0),
                    Fxp = case (Fxp0 =:= nil orelse Fxp0 =:= []) of
                        true -> xa_air_ipa_lr_len_only_fp(Fns, Pris, Cands, Lpres, #{}, #{}, #{}, 0);
                        false -> Fxp0
                    end,
                    RelM = xa_air_ipa_lsub_mod(Fns, Pris, Cands),
                    case ((Fxp =:= nil orelse Fxp =:= []) andalso (al_len(RelM) =:= 0)) of
                        true -> Fns;
                        false ->
                            xa_air_ipa_lr_apply_fns(
                                Fns,
                                Pris,
                                Cands,
                                case (Fxp =:= nil orelse Fxp =:= []) of
                                    true -> #{};
                                    false -> al_nth(0, Fxp)
                                end,
                                case (Fxp =:= nil orelse Fxp =:= []) of
                                    true -> #{};
                                    false -> al_nth(1, Fxp)
                                end,
                                case (Fxp =:= nil orelse Fxp =:= []) of
                                    true -> #{};
                                    false -> al_nth(2, Fxp)
                                end,
                                case (Fxp =:= nil orelse Fxp =:= []) of
                                    true -> #{};
                                    false -> al_nth(3, Fxp)
                                end,
                                case (Fxp =:= nil orelse Fxp =:= []) of
                                    true -> #{};
                                    false -> al_nth(4, Fxp)
                                end,
                                case (Fxp =:= nil orelse Fxp =:= []) of
                                    true -> #{};
                                    false -> al_nth(5, Fxp)
                                end,
                                RelM,
                                nil
                            )
                    end
            end
    end.

%% ---- 5. Callee-Clean x86-64 `"sv-nomv"` Promotion ----
%% Audited single-value, non-closure runtime entries guaranteed never to write a non-zero `gs:[224]` MV marker.
%% Excludes all closure/HOF/JIT/try/parallel/unwind/MV entries (`rt_call_clo*`, `rt_apply*`, `rt_b_apply`,
%% `rt_b_funcall`, `rt_b_xa_*`, `rt_b_map_fold`, `rt_b_pvec_fold`, `rt_b_pmap*`, `rt_b_pfold*`, `rt_ffi_f64_dot_norm_ptr`,
%% `rt_unwind_return`, `rt_tail_guard`, `rt_w2s_*`, `rt_w2p_*`, `rt_pool_*`, `rt_acr_*`).
% local
xa_air_ipa_svnm_rt_set(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> xa_air_ipa_svnm_rt_set(al_cdr(Xs), al_put(M, al_car(Xs), true))
    end.

%% O(1) membership map of audited single-value non-closure runtime entries (built once per module pass).
xa_air_ipa_svnm_x64_rt_map() ->
    xa_air_ipa_svnm_rt_set(
        [
            "rt_prim_oob",
            "rt_prim_oob_val",
            "rt_err_i32_rng",
            "rt_err_u8_rng",
            "rt_err_type",
            "rt_err_type_val",
            "rt_err_pair",
            "rt_err_pair_val",
            "rt_err_not_num",
            "rt_err_not_num_val",
            "rt_err_not_str",
            "rt_err_not_str_val",
            "rt_err_not_vec",
            "rt_err_arity",
            "rt_err_notfn",
            "rt_err_i64_val",
            "rt_err_len_type",
            "rt_err_str_big",
            "rt_div_zero",
            "rt_sb_stack_err",
            "rt_sb_cap_err",
            "rt_b_error",
            "rt_fatal_str",
            "rt_rem_slot",
            "rt_alloc",
            "rt_alloc_slow",
            "rt_alloc_clo",
            "rt_cons_slow",
            "rt_str_alloc",
            "rt_str_alloc_slow",
            "rt_vec_slow",
            "rt_f64_box",
            "rt_i64_to_val",
            "rt_val_to_i64",
            "rt_val_to_raw_i64",
            "rt_try_unbox_i64",
            "rt_w1d_vec_writable",
            "rt_w1d_in_nursery",
            "rt_arena_enter",
            "rt_arena_exit",
            "rt_b_car",
            "rt_b_cdr",
            "rt_b_list",
            "rt_b_length",
            "rt_b_len",
            "rt_b_nth",
            "rt_b_elt",
            "rt_b_append",
            "rt_b_member",
            "rt_b_assoc",
            "rt_b_vec",
            "rt_b_vec_len",
            "rt_b_vec_set",
            "rt_fbip_vec_set",
            "rt_b_list_to_vec",
            "rt_b_put",
            "rt_b_make_map",
            "rt_b_map_has",
            "rt_b_map_del",
            "rt_b_map_keys",
            "rt_b_map_len",
            "rt_fbip_map_put",
            "rt_b_string_length",
            "rt_b_string_append",
            "rt_b_string_join",
            "rt_b_string_ref",
            "rt_b_char_code",
            "rt_b_char_code_at",
            "rt_b_string_downcase",
            "rt_b_string_eq_at",
            "rt_b_string_find",
            "rt_b_symbol_to_string",
            "rt_b_string_to_symbol",
            "rt_b_number_to_string",
            "rt_b_string_to_number",
            "rt_b_int",
            "rt_b_str",
            "rt_b_sym",
            "rt_b_f64",
            "rt_b_format_sexp",
            "rt_b_format_program",
            "rt_b_parse_lisp",
            "rt_b_print",
            "rt_b_print_str",
            "rt_b_print_err",
            "rt_b_print_err_str",
            "rt_b_write_stdout",
            "rt_b_read_file",
            "rt_b_write_file",
            "rt_b_read_line",
            "rt_b_bytes_write_file",
            "rt_b_write_elf_raw",
            "rt_b_sys_time_ns",
            "rt_b_sys_wall_seconds",
            "rt_b_sys_argv",
            "rt_b_cli_args",
            "rt_b_sys_stat",
            "rt_b_sys_exec",
            "rt_b_add",
            "rt_b_sub",
            "rt_b_mul",
            "rt_b_lt",
            "rt_b_gt",
            "rt_b_le",
            "rt_b_ge",
            "rt_b_num_eq",
            "rt_b_numberp",
            "rt_b_null",
            "rt_b_not",
            "rt_b_pairp",
            "rt_b_symbolp",
            "rt_b_stringp",
            "rt_b_functionp",
            "rt_b_vecp",
            "rt_b_eq",
            "rt_b_fx_add",
            "rt_b_fx_sub",
            "rt_b_fx_mul",
            "rt_b_fx_div",
            "rt_b_fx_mod",
            "rt_b_fx_lt",
            "rt_b_fx_gt",
            "rt_b_fx_le",
            "rt_b_fx_ge",
            "rt_b_fx_eq",
            "rt_b_fxand",
            "rt_b_fxor",
            "rt_b_fxxor",
            "rt_b_fxshl",
            "rt_b_fxshr",
            "rt_b_fxmulhi",
            "rt_b_i64_vec_make",
            "rt_b_i64_vec_len",
            "rt_b_i64_vec_ref",
            "rt_b_i64_vec_set",
            "rt_fbip_i64_vec_set",
            "rt_b_i32_vec_make",
            "rt_b_i32_vec_len",
            "rt_b_i32_vec_ref",
            "rt_b_i32_vec_set",
            "rt_fbip_i32_vec_set",
            "rt_b_u8_vec_make",
            "rt_b_u8_vec_len",
            "rt_b_u8_vec_ref",
            "rt_b_u8_vec_set",
            "rt_fbip_u8_vec_set",
            "rt_b_u8_vec_copy",
            "rt_fbip_u8_vec_copy",
            "rt_b_f64_vec_make",
            "rt_b_f64_vec_len",
            "rt_b_f64_vec_ref",
            "rt_b_f64_vec_set",
            "rt_fbip_f64_vec_set",
            "rt_b_f32_vec_make",
            "rt_b_f32_vec_len",
            "rt_b_f32_vec_ref",
            "rt_b_f32_vec_set",
            "rt_fbip_f32_vec_set",
            "rt_b_strbuf_make",
            "rt_b_strbuf_push",
            "rt_b_strbuf_push_byte",
            "rt_b_strbuf_finish",
            "rt_fbip_strbuf_push",
            "rt_fbip_strbuf_push_byte",
            "rt_b_bytes_len",
            "rt_b_bytes_byte",
            "rt_b_bytes_concat",
            "rt_b_bytes_u32",
            "rt_b_bytes_u64",
            "rt_b_bytes_from_str",
            "rt_b_bytes_to_str",
            "rt_b_bytes_sub",
            "rt_b_pvec_make",
            "rt_b_pvec_len",
            "rt_b_pvec_get",
            "rt_b_pvec_set",
            "rt_b_pvec_push",
            "rt_b_slice_len",
            "rt_b_slice_ref",
            "rt_b_slice_to_string"
        ],
        #{}
    ).

%% Strict O(1) allowlist check for runtime entries proven single-value and `gs:[224]`-neutral.
% local
xa_air_ipa_svnm_x64_rt_ok_p(Rtn, RtM) ->
    case xa_be_x64_peep_rt_sv_p(Rtn) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            maps:is_key(Rtn, RtM)
    end.

%% Record callee `tgt` and, for a W13-C worker symbol, its checked fallback partner in `deps`.
% local
xa_air_ipa_svnm_add_dep(Tgt, Deps) ->
    Pt = xa_air_wproof_partner(Tgt),
    case (Pt =:= nil orelse Pt =:= []) of
        true -> al_cons(Tgt, Deps);
        false -> [Pt | al_cons(Tgt, Deps)]
    end.

%% Strict positive allowlist for instructions guaranteed never to dirty `gs:[224]`:
%% non-TLS/non-syscall `l.*`, SIMD `v.*`, `h.const`, `h.refine`, direct `call`/`call.u`, and audited `call.rt`.
% local
% -spec xa_air_ipa_svnm_x64_insts(any(), integer(), integer(), any(), any()) -> any().
xa_air_ipa_svnm_x64_insts(Insts, I, N, RtM, Deps) ->
    case ((Deps =:= bad) orelse (I >= N)) of
        true -> Deps;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            case ((Op =:= "call") orelse (Op =:= "call.u")) of
                true -> case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                    true ->
                        xa_air_ipa_svnm_x64_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            RtM,
                            xa_air_ipa_svnm_add_dep(al_str(xa_air_v_op_arg1(al_car(Args))), Deps)
                        );
                    false -> bad
                end;
                false -> case (Op =:= "call.rt") of
                    true -> Rtn = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                        true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                        false -> nil
                    end,
                    case ((not (Rtn =:= nil orelse Rtn =:= [])) andalso al_truthy(xa_air_ipa_svnm_x64_rt_ok_p(Rtn, RtM))) of
                        true -> xa_air_ipa_svnm_x64_insts(Insts, al_wrap((I + 1)), N, RtM, Deps);
                        false -> bad
                    end;
                    false -> case ((Op =:= "h.const") orelse
                        (Op =:= "h.refine") orelse
                        al_truthy(string_eq_at(Op, 0, "v.")) orelse
                        al_truthy(begin
                            Info = xa_air_op_info(Op),
                            ((not (Info =:= nil orelse Info =:= [])) andalso
                                (al_nth(0, Info) =:= "l") andalso
                                (not (Op =:= "l.tc.store")) andalso
                                (not (Op =:= "l.sys")) andalso
                                (not (Op =:= "l.arena.exit")))
                        end)) of
                        true -> xa_air_ipa_svnm_x64_insts(Insts, al_wrap((I + 1)), N, RtM, Deps);
                        false -> bad
                    end
                end
            end
    end.

%% Strict positive allowlist for blocks/terminators guaranteed never to dirty `gs:[224]`.
% local
% -spec xa_air_ipa_svnm_x64_blks(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_ipa_svnm_x64_blks(Blks, B, Nb, RawMvP, RtM, Deps) ->
    case ((Deps =:= bad) orelse (B >= Nb)) of
        true -> Deps;
        false ->
            Blk = al_at(Blks, B),
            Insts = xa_air_blk_insts(Blk),
            D1 = case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) of
                true -> bad;
                false -> xa_air_ipa_svnm_x64_insts(Insts, 0, al_len(Insts), RtM, Deps)
            end,
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Targs = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            D2 = case (D1 =:= bad) of
                true -> bad;
                false -> case ((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) of
                    true -> case ((is_list(Targs) andalso Targs =/= []) andalso (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym')) of
                        true -> xa_air_ipa_svnm_add_dep(al_str(xa_air_v_op_arg1(al_car(Targs))), D1);
                        false -> bad
                    end;
                    false -> case ((Top =:= "ret") andalso
                        (xa_list_len(Targs) =< case al_truthy(RawMvP) of
                            true -> 4;
                            false -> 1
                        end)) of
                        true -> D1;
                        false -> case ((Top =:= "jump") orelse
                            (Top =:= "br") orelse
                            (Top =:= "switch") orelse
                            (Top =:= "trap") orelse
                            (Top =:= "unreachable")) of
                            true -> D1;
                            false -> bad
                        end
                    end
                end
            end,
            xa_air_ipa_svnm_x64_blks(Blks, al_wrap((B + 1)), Nb, RawMvP, RtM, D2)
    end.

%% Seed `(clean-m deps-al)` for all non-empty single-value (or `raw-mv` `<= 4` ret) functions whose direct body cannot dirty `gs:[224]`.
% local
xa_air_ipa_svnm_x64_seed(Fns, RtM, CleanM, DepsAl) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(CleanM, DepsAl);
        false ->
            Fn = al_car(Fns),
            Nm = al_str(xa_air_fn_name(Fn)),
            Attrs = xa_air_fn_attrs(Fn),
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            RawMvP = xa_air_v_has_attr_p(Attrs, "raw-mv"),
            SvP = case (Nb > 0) of
                true ->
                    case (not al_truthy(xa_air_v_has_attr_p(Attrs, "var-results"))) of
                        true ->
                            case al_truthy(RawMvP) of
                                true -> (xa_list_len(xa_air_fn_rets(Fn)) =< 4);
                                false -> (xa_list_len(xa_air_fn_rets(Fn)) =< 1)
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Ds = case al_truthy(SvP) of
                true -> xa_air_ipa_svnm_x64_blks(Blks, 0, Nb, RawMvP, RtM, nil);
                false -> bad
            end,
            case (Ds =:= bad) of
                true -> xa_air_ipa_svnm_x64_seed(al_cdr(Fns), RtM, CleanM, DepsAl);
                false ->
                    xa_air_ipa_svnm_x64_seed(
                        al_cdr(Fns),
                        RtM,
                        al_put(CleanM, Nm, true),
                        case (Ds =:= nil orelse Ds =:= []) of
                            true -> DepsAl;
                            false -> al_cons(al_cons(Nm, Ds), DepsAl)
                        end
                    )
            end
    end.

%% GFP prune of callee-clean functions that cannot leave a non-zero `gs:[224]` MV marker.
% local
xa_air_ipa_svnm_x64_prune(Al, CleanM, Keep, Chg) ->
    case (Al =:= nil orelse Al =:= []) of
        true ->
            case al_truthy(Chg) of
                true -> xa_air_ipa_svnm_x64_prune(Keep, CleanM, nil, nil);
                false -> CleanM
            end;
        false ->
            Nm = al_car(al_car(Al)),
            Ds = al_cdr(al_car(Al)),
            case (not maps:is_key(Nm, CleanM)) of
                true -> xa_air_ipa_svnm_x64_prune(al_cdr(Al), CleanM, Keep, Chg);
                false -> case al_truthy(xa_air_pwf_ro_cs_in_p(Ds, CleanM)) of
                    true -> xa_air_ipa_svnm_x64_prune(al_cdr(Al), CleanM, al_cons(al_car(Al), Keep), Chg);
                    false -> xa_air_ipa_svnm_x64_prune(al_cdr(Al), maps:remove(Nm, CleanM), Keep, true)
                end
            end
    end.

%% Promote `"sv-nomv-a64"` functions into x86-64 `"sv-nomv"` `ok-m` when every transitive callee is single-value
%% clean (so the function can never leave a non-zero `gs:[224]` marker and has zero MV callers).
xa_air_ipa_svnm_x64_clean(Fns, A64M, OkM) ->
    xa_air_ipa_svnm_x64_merge(maps:keys(A64M), xa_air_ipa_svnm_x64_clean_map(Fns), OkM).

%% Add every key of `a64-m` present in `clean-m` into `ok-m`.
% local
xa_air_ipa_svnm_x64_merge(Ks, CleanM, OkM) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> OkM;
        false ->
            K = al_car(Ks),
            xa_air_ipa_svnm_x64_merge(
                al_cdr(Ks),
                CleanM,
                case maps:is_key(K, CleanM) of
                    true -> al_put(OkM, K, true);
                    false -> OkM
                end
            )
    end.

%% Replace `"sv-nomv-a64"` with `"sv-nomv"` in `attrs`.
% local
xa_air_ipa_svnm_upgrade_attrs(Attrs, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> al_cons("sv-nomv", lists:reverse(Acc));
        false -> case (al_car(Attrs) =:= "sv-nomv-a64") of
            true -> xa_air_ipa_svnm_upgrade_attrs(al_cdr(Attrs), Acc);
            false -> xa_air_ipa_svnm_upgrade_attrs(al_cdr(Attrs), al_cons(al_car(Attrs), Acc))
        end
    end.

%% Compute the greatest-fixpoint map of functions whose transitive call graph never writes a non-zero `gs:[224]`.
xa_air_ipa_svnm_x64_clean_map(Fns) ->
    Sd = xa_air_ipa_svnm_x64_seed(Fns, xa_air_ipa_svnm_x64_rt_map(), #{}, nil),
    xa_air_ipa_svnm_x64_prune(al_cdr(Sd), al_car(Sd), nil, nil).

%% Post-PTW pass upgrading `"sv-nomv-a64"` functions (incl. freshly expanded `nogc` `__pwf` twins) to `"sv-nomv"`
%% once their transitive call graph is proven single-value clean.
xa_air_ipa_svnm_promote_x64(Fns) ->
    xa_air_ipa_svnm_promote_loop(Fns, xa_air_ipa_svnm_x64_clean_map(Fns), nil).

%% Upgrade each `"sv-nomv-a64"` function proven single-value clean in `clean-m` to `"sv-nomv"`.
% local
xa_air_ipa_svnm_promote_loop(Fns, CleanM, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            Nm = al_str(xa_air_fn_name(Fn)),
            Attrs = xa_air_fn_attrs(Fn),
            UpP = case maps:is_key(Nm, CleanM) of
                true ->
                    case al_truthy(xa_air_v_has_attr_p(Attrs, "sv-nomv-a64")) of
                        true ->
                            (not al_truthy(xa_air_v_has_attr_p(Attrs, "sv-nomv")));
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_ipa_svnm_promote_loop(
                al_cdr(Fns),
                CleanM,
                al_cons(case al_truthy(UpP) of
                    true ->
                        xa_air_mk_fn(
                            xa_air_fn_name(Fn),
                            xa_air_fn_params(Fn),
                            xa_air_fn_rets(Fn),
                            xa_air_fn_effects(Fn),
                            xa_air_fn_caps(Fn),
                            xa_air_fn_blocks(Fn),
                            xa_air_fn_valtbl(Fn),
                            xa_air_fn_valord(Fn),
                            xa_air_fn_blkidx(Fn),
                            xa_air_ipa_svnm_upgrade_attrs(Attrs, nil)
                        );
                    false -> Fn
                end, Acc)
            )
    end.

%% Re-runs strength reduction, jump threading, and CFG/param simplification up to `rem` rounds on `-O2` functions
%% after `sc` merges single-pred blocks and exposes new local constant folds (such as `l.val.bits (h.const ...)`).
xa_air_opt_l_sc_sr_cascade(Blks, Blkidx, Valtbl, Rr, HasHnd, HasHcase, Chg, Rem) ->
    case ((Rem =< 0) orelse (al_len(Blks) =< 1)) of
        true -> [Blks, Blkidx, Chg, Rr];
        false ->
            Vr0 = xa_air_opt_rebuild_vt_loop(Blks, 0, al_len(Blks), #{}, nil, 0),
            Vt0 = case (Vr0 =:= nil orelse Vr0 =:= []) of
                true -> Valtbl;
                false -> al_nth(0, Vr0)
            end,
            Sr = xa_air_opt_l_sr_with_rpo_opt(Blks, Vt0, Blkidx, HasHnd),
            SrBlks = al_nth(0, Sr),
            SrChg = al_nth(1, Sr),
            case (not al_truthy(SrChg)) of
                true -> [Blks, Blkidx, Chg, Rr];
                false ->
                    Tr = xa_air_opt_l_jump_thread_core_opt(SrBlks, HasHcase),
                    Sc = xa_air_opt_l_simp_cfg_core(
                        al_car(Tr),
                        Blks,
                        Blkidx,
                        Vt0,
                        nil,
                        case HasHnd of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> HasHcase end,
                        HasHcase
                    ),
                    ScBlks = al_nth(0, Sc),
                    ScBi = al_nth(1, Sc),
                    ScChg = al_nth(2, Sc),
                    ScRr = al_nth(3, Sc),
                    case (al_truthy(al_cdr(Tr)) orelse al_truthy(ScChg)) of
                        true -> xa_air_opt_l_sc_sr_cascade(ScBlks, ScBi, Vt0, ScRr, HasHnd, HasHcase, true, al_wrap((Rem - 1)));
                        false -> [ScBlks, ScBi, true, ScRr]
                    end
            end
    end.

%% Collects vars consumed outside `(l.eq|l.ne X 0)` (car) and outside `(l.and X 7)` (cdr) across all blocks.
% -spec xa_air_r2u64_tq_blks(list(), integer(), integer(), any(), any()) -> any().
xa_air_r2u64_tq_blks(Blocks, B, Nb, Zq, Aq) ->
    case (B >= Nb) of
        true -> al_cons(Zq, Aq);
        false ->
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            R = xa_air_r2u64_tq_is(Iv, 0, al_len(Iv), Zq, Aq),
            Ta = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            xa_air_r2u64_tq_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_dbp_mark_ops(Ta, al_car(R)),
                xa_air_dbp_mark_ops(Ta, al_cdr(R))
            )
    end.

%% Instruction loop for `xa-air-r2u64-tq-blks`.
% local
% -spec xa_air_r2u64_tq_is(list(), integer(), integer(), any(), any()) -> any().
xa_air_r2u64_tq_is(Iv, I, N, Zq, Aq) ->
    case (I >= N) of
        true -> al_cons(Zq, Aq);
        false ->
            Ins = al_at(Iv, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Two = (xa_list_len(As) =:= 2),
            Zt = case al_truthy(Two) of
                true ->
                    (((Op =:= "l.eq") orelse (Op =:= "l.ne")) andalso
                        ((al_nth(0, As) =:= ['imm-i', 0]) orelse (al_nth(1, As) =:= ['imm-i', 0])));
                false -> nil
            end,
            At = case al_truthy(Two) of
                true ->
                    ((Op =:= "l.and") andalso
                        ((al_nth(0, As) =:= ['imm-i', 7]) orelse (al_nth(1, As) =:= ['imm-i', 7])));
                false -> nil
            end,
            xa_air_r2u64_tq_is(
                Iv,
                al_wrap((I + 1)),
                N,
                case al_truthy(Zt) of
                    true -> Zq;
                    false -> xa_air_dbp_mark_ops(As, Zq)
                end,
                case al_truthy(At) of
                    true -> Aq;
                    false -> xa_air_dbp_mark_ops(As, Aq)
                end
            )
    end.

%% Marks web operands bad when a guard's tag word (or two-var `l.or`) feeds anything but a fixnum test.
% -spec xa_air_r2u64_gd_bad(any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_r2u64_gd_bad(Ks, M, DefM, VbM, WM, Tq, Two, BadM) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> BadM;
        false ->
            G = maps:get(al_car(Ks), M, nil),
            Andv = xa_air_r2u64_def_bin(DefM, al_nth(0, G), "l.eq", ['imm-i', 0]),
            Orv = case (Two =:= 1) of
                true -> al_nth(1, G);
                false -> nil
            end,
            Ok = ((not (Andv =:= nil orelse Andv =:= [])) andalso
                (not maps:is_key(Andv, al_car(Tq))) andalso
                ((Orv =:= nil orelse Orv =:= []) orelse (not maps:is_key(Orv, al_cdr(Tq))))),
            Vs = case (Two =:= 1) of
                true -> [al_nth(4, G), al_nth(5, G)];
                false -> [maps:get(al_nth(5, G), VbM, nil)]
            end,
            xa_air_r2u64_gd_bad(
                al_cdr(Ks),
                M,
                DefM,
                VbM,
                WM,
                Tq,
                Two,
                case al_truthy(Ok) of
                    true -> BadM;
                    false -> xa_air_r2u64_gd_mark(Vs, WM, BadM)
                end
            )
    end.

%% Puts every web member name of `vs` into `bad-m`.
% local
xa_air_r2u64_gd_mark(Vs, WM, BadM) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> BadM;
        false -> case ((not al_pairp(al_car(Vs))) andalso
            (not al_null(al_car(Vs))) andalso
            maps:is_key(al_car(Vs), WM)) of
            true -> xa_air_r2u64_gd_mark(al_cdr(Vs), WM, al_put(BadM, al_car(Vs), true));
            false -> xa_air_r2u64_gd_mark(al_cdr(Vs), WM, BadM)
        end
    end.

%% Canonical operand for arm equivalence: an `h.const` fixnum var becomes its immediate.
% local
xa_air_r2u64_cq(Op, HcM) ->
    case ((xa_air_v_op_tag(Op) =:= var) andalso maps:is_key(xa_air_v_op_arg1(Op), HcM)) of
        true -> ['imm-i', maps:get(xa_air_v_op_arg1(Op), HcM, nil)];
        false -> Op
    end.

%% True when operand `op` is `(var vn)`.
% local
xa_air_r2u64_isv(Op, Vn) ->
    ((not (Vn =:= nil orelse Vn =:= [])) andalso
        (xa_air_v_op_tag(Op) =:= var) andalso
        (xa_air_v_op_arg1(Op) =:= Vn)).

%% Reversed `(dst a b)` selects of arm `iv` on condition `cv`, or 'bad when the arm holds unexpected ops or >1 store/call
%% (`mode`: 0=fast cmp, 1=slow cmp, 2=fast vec-set, 3=slow vec-set).
% local
% -spec xa_air_r2u64_arm_sels(list(), integer(), integer(), any(), any(), integer(), any(), any(), any()) -> any().
xa_air_r2u64_arm_sels(Iv, I, N, Cv, Stv, Mode, Seen, HcM, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Iv, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            D0 = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            Na = xa_list_len(As),
            Rn = case ((is_list(As) andalso As =/= []) andalso (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym')) of
                true -> al_str(xa_air_v_op_arg1(al_car(As)));
                false -> ""
            end,
            case ((Mode < 2) andalso
                (not (D0 =:= nil orelse D0 =:= [])) andalso
                (Op =:= "l.select") andalso
                (Na =:= 3) andalso
                al_truthy(xa_air_r2u64_isv(al_nth(0, As), Cv))) of
                true -> xa_air_r2u64_arm_sels(
                    Iv,
                    al_wrap((I + 1)),
                    N,
                    Cv,
                    Stv,
                    Mode,
                    Seen,
                    HcM,
                    al_cons([D0, xa_air_r2u64_cq(al_nth(1, As), HcM), xa_air_r2u64_cq(al_nth(2, As), HcM)], Acc)
                );
                false -> case ((not (D0 =:= nil orelse D0 =:= [])) andalso al_truthy(xa_air_r2u64_pure_op_p(Op))) of
                    true -> xa_air_r2u64_arm_sels(Iv, al_wrap((I + 1)), N, Cv, Stv, Mode, Seen, HcM, Acc);
                    false -> case ((Mode =:= 2) andalso
                        (not al_truthy(Seen)) andalso
                        ((Op =:= "l.storex") orelse (Op =:= "l.store")) andalso
                        (Na > 0) andalso
                        al_truthy(xa_air_r2u64_isv(al_nth(al_wrap((Na - 1)), As), Stv))) of
                        true -> xa_air_r2u64_arm_sels(Iv, al_wrap((I + 1)), N, Cv, Stv, Mode, true, HcM, Acc);
                        false -> case ((not al_truthy(Seen)) andalso
                            (not (D0 =:= nil orelse D0 =:= [])) andalso
                            (Op =:= "call.rt") andalso
                            (((Mode =:= 1) andalso (not al_null(xa_air_r2u64_gen_cmp_op(Rn)))) orelse
                                ((Mode =:= 3) andalso ((Rn =:= "rt_fbip_i64_vec_set") orelse (Rn =:= "rt_b_i64_vec_set"))))) of
                            true -> xa_air_r2u64_arm_sels(Iv, al_wrap((I + 1)), N, Cv, Stv, Mode, true, HcM, Acc);
                            false -> bad
                        end
                    end
                end
            end
    end.

%% Slow-arm boolean: dst of `(l.ne (l.val.bits r) (i 7))` over a generic-compare result `r`, else nil.
% local
% -spec xa_air_r2u64_slow_bool(list(), integer(), integer(), any(), any()) -> any().
xa_air_r2u64_slow_bool(Iv, I, N, R, B) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            D0 = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                (R =:= nil orelse R =:= []) andalso
                (Op =:= "call.rt") andalso
                (is_list(As) andalso As =/= []) andalso
                (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                (not al_null(xa_air_r2u64_gen_cmp_op(al_str(xa_air_v_op_arg1(al_car(As))))))) of
                true -> xa_air_r2u64_slow_bool(Iv, al_wrap((I + 1)), N, D0, B);
                false -> case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                    (B =:= nil orelse B =:= []) andalso
                    (Op =:= "l.val.bits") andalso
                    (is_list(As) andalso As =/= []) andalso
                    al_truthy(xa_air_r2u64_isv(al_car(As), R))) of
                    true -> xa_air_r2u64_slow_bool(Iv, al_wrap((I + 1)), N, R, D0);
                    false -> case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                        (Op =:= "l.ne") andalso
                        (xa_list_len(As) =:= 2) andalso
                        al_truthy(xa_air_r2u64_isv(al_nth(0, As), B)) andalso
                        (al_nth(1, As) =:= ['imm-i', 7])) of
                        true -> D0;
                        false -> xa_air_r2u64_slow_bool(Iv, al_wrap((I + 1)), N, R, B)
                    end
                end
            end
    end.

%% `(list dst vec idx)` of the first `rt_fbip_i64_vec_set` / `rt_b_i64_vec_set` call in `iv`, else nil.
% local
% -spec xa_air_r2u64_vset_call(list(), integer(), integer()) -> any().
xa_air_r2u64_vset_call(Iv, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            case ((xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "call.rt") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_list_len(As) =:= 4) andalso
                (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
                al_truthy(begin
                    Rn = al_str(xa_air_v_op_arg1(al_car(As))),
                    ((Rn =:= "rt_fbip_i64_vec_set") orelse (Rn =:= "rt_b_i64_vec_set"))
                end)) of
                true -> [xa_air_v_dst_name(al_car(Ds)), xa_air_v_op_arg1(al_nth(1, As)), xa_air_v_op_arg1(al_nth(2, As))];
                false -> xa_air_r2u64_vset_call(Iv, al_wrap((I + 1)), N)
            end
    end.

%% Pairs fast/slow selects position-wise (equal canonical arms) into `sp` (fast dst -> slow dst), or nil.
% local
xa_air_r2u64_pair_sels(Fs, Ss, Sp) ->
    case ((Fs =:= nil orelse Fs =:= []) andalso (Ss =:= nil orelse Ss =:= [])) of
        true -> Sp;
        false -> case ((Fs =:= nil orelse Fs =:= []) orelse (Ss =:= nil orelse Ss =:= [])) of
            true -> nil;
            false -> case ((al_nth(1, al_car(Fs)) =:= al_nth(1, al_car(Ss))) andalso
                (al_nth(2, al_car(Fs)) =:= al_nth(2, al_car(Ss)))) of
                true -> xa_air_r2u64_pair_sels(
                    al_cdr(Fs),
                    al_cdr(Ss),
                    al_put(Sp, al_nth(0, al_car(Fs)), al_nth(0, al_car(Ss)))
                );
                false -> nil
            end
        end
    end.

%% Operand equality across arms: canonical equality, the arm conditions, paired selects, or vec-set result vs vector.
% local
xa_air_r2u64_op_eq(F, S, Fc, Sc, Sp, Vs) ->
    Fv = case (xa_air_v_op_tag(F) =:= var) of
        true -> xa_air_v_op_arg1(F);
        false -> nil
    end,
    Sv = case (xa_air_v_op_tag(S) =:= var) of
        true -> xa_air_v_op_arg1(S);
        false -> nil
    end,
    ((F =:= S) orelse
        ((not (Fv =:= nil orelse Fv =:= [])) andalso
            (not (Sv =:= nil orelse Sv =:= [])) andalso
            (((not (Fc =:= nil orelse Fc =:= [])) andalso (Fv =:= Fc) andalso (Sv =:= Sc)) orelse
                (maps:is_key(Fv, Sp) andalso (maps:get(Fv, Sp, nil) =:= Sv)) orelse
                ((not (Vs =:= nil orelse Vs =:= [])) andalso (Sv =:= al_car(Vs)) andalso (Fv =:= al_nth(1, Vs)))))).

%% Edge args equal across arms; a slow `(i 0)` may feed a `pwf_` writable-flag param (a conservative flag).
% local
xa_air_r2u64_eargs_eq(Fa, Sa, Ps, Fc, Sc, Sp, Vs, HcM) ->
    case ((Fa =:= nil orelse Fa =:= []) andalso (Sa =:= nil orelse Sa =:= [])) of
        true -> true;
        false -> case ((Fa =:= nil orelse Fa =:= []) orelse (Sa =:= nil orelse Sa =:= [])) of
            true -> nil;
            false -> case (al_truthy(xa_air_r2u64_op_eq(
                    xa_air_r2u64_cq(al_car(Fa), HcM),
                    xa_air_r2u64_cq(al_car(Sa), HcM),
                    Fc,
                    Sc,
                    Sp,
                    Vs
                )) orelse
                ((al_car(Sa) =:= ['imm-i', 0]) andalso
                    (is_list(Ps) andalso Ps =/= []) andalso
                    al_truthy(begin
                        Pn = al_str(xa_air_v_param_name(al_car(Ps))),
                        ((al_len(Pn) > 4) andalso (al_sub(Pn, 0, 4) =:= "pwf_"))
                    end))) of
                true -> xa_air_r2u64_eargs_eq(
                    al_cdr(Fa),
                    al_cdr(Sa),
                    case (is_list(Ps) andalso Ps =/= []) of
                        true -> al_cdr(Ps);
                        false -> nil
                    end,
                    Fc,
                    Sc,
                    Sp,
                    Vs,
                    HcM
                );
                false -> nil
            end
        end
    end.

%% Terminator operands equal across arms (same targets; see `xa-air-r2u64-eargs-eq` / `xa-air-r2u64-op-eq`).
% local
% -spec xa_air_r2u64_tm_eq(any(), any(), any(), any(), any(), any(), any(), any(), list()) -> any().
xa_air_r2u64_tm_eq(Fo, So, Fc, Sc, Sp, Vs, HcM, Blkidx, Blocks) ->
    case ((Fo =:= nil orelse Fo =:= []) andalso (So =:= nil orelse So =:= [])) of
        true -> true;
        false -> case ((Fo =:= nil orelse Fo =:= []) orelse (So =:= nil orelse So =:= [])) of
            true -> nil;
            false -> case (xa_air_v_op_tag(al_car(Fo)) =:= 'blk-ref') of
                true -> Tb = maps:get(al_str(xa_air_v_op_arg1(al_car(Fo))), Blkidx, nil),
                case (not (Tb =:= nil orelse Tb =:= [])) of
                    true ->
                        case (xa_air_v_op_tag(al_car(So)) =:= 'blk-ref') of
                            true ->
                                case (al_str(xa_air_v_op_arg1(al_car(Fo))) =:= al_str(xa_air_v_op_arg1(al_car(So)))) of
                                    true ->
                                        case al_truthy(xa_air_r2u64_eargs_eq(
                                            xa_air_v_op_arg2(al_car(Fo)),
                                            xa_air_v_op_arg2(al_car(So)),
                                            xa_air_blk_params(al_at(Blocks, Tb)),
                                            Fc,
                                            Sc,
                                            Sp,
                                            Vs,
                                            HcM
                                        )) of
                                            true ->
                                                xa_air_r2u64_tm_eq(al_cdr(Fo), al_cdr(So), Fc, Sc, Sp, Vs, HcM, Blkidx, Blocks);
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case al_truthy(xa_air_r2u64_op_eq(
                    xa_air_r2u64_cq(al_car(Fo), HcM),
                    xa_air_r2u64_cq(al_car(So), HcM),
                    Fc,
                    Sc,
                    Sp,
                    Vs
                )) of
                    true -> xa_air_r2u64_tm_eq(al_cdr(Fo), al_cdr(So), Fc, Sc, Sp, Vs, HcM, Blkidx, Blocks);
                    false -> nil
                end
            end
        end
    end.

%% True when guard arms `fb` (fast compare `fc` / store of `stv`) and `sb` (runtime slow path) reach the same
%% continuation once the compare/store is exact, so the guard may fold to `jump fb` (path-specialized arms keep guard).
% local
% -spec xa_air_r2u64_arms_eq_p(list(), any(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r2u64_arms_eq_p(Blocks, Blkidx, Fb, Sb, Fc, Stv, DefM, VbM, HcM) ->
    Fbk = al_at(Blocks, Fb),
    Sbk = al_at(Blocks, Sb),
    Fiv = xa_air_blk_insts(Fbk),
    Siv = xa_air_blk_insts(Sbk),
    Sc = xa_air_r2u64_slow_bool(Siv, 0, al_len(Siv), nil, nil),
    Vs = case (Stv =:= nil orelse Stv =:= []) of
        true -> nil;
        false -> xa_air_r2u64_vset_call(Siv, 0, al_len(Siv))
    end,
    Fm = case (Stv =:= nil orelse Stv =:= []) of
        true -> 0;
        false -> 2
    end,
    Sm = case (Stv =:= nil orelse Stv =:= []) of
        true -> 1;
        false -> 3
    end,
    Fs = xa_air_r2u64_arm_sels(Fiv, 0, al_len(Fiv), Fc, Stv, Fm, nil, HcM, nil),
    Ss = xa_air_r2u64_arm_sels(Siv, 0, al_len(Siv), Sc, nil, Sm, nil, HcM, nil),
    Ft = xa_air_blk_term(Fbk),
    St = xa_air_blk_term(Sbk),
    Sp = case ((Fs =:= bad) orelse (Ss =:= bad)) of
        true -> nil;
        false -> xa_air_r2u64_pair_sels(Fs, Ss, #{})
    end,
    case (not (Sp =:= nil orelse Sp =:= [])) of
        true ->
            case (not (Ft =:= nil orelse Ft =:= [])) of
                true ->
                    case (not (St =:= nil orelse St =:= [])) of
                        true ->
                            case (al_str(xa_air_term_op(Ft)) =:= al_str(xa_air_term_op(St))) of
                                true ->
                                    case ((Fc =:= nil orelse Fc =:= []) orelse (not (Sc =:= nil orelse Sc =:= []))) of
                                        true ->
                                            case ((Stv =:= nil orelse Stv =:= []) orelse
                                                ((not (Vs =:= nil orelse Vs =:= [])) andalso
                                                    al_truthy(xa_air_r2u64_store_match_p(Fiv, 0, al_len(Fiv), Stv, al_nth(1, Vs), al_nth(2, Vs), DefM, VbM, HcM)))) of
                                                true ->
                                                    xa_air_r2u64_tm_eq(xa_air_term_args(Ft), xa_air_term_args(St), Fc, Sc, Sp, Vs, HcM, Blkidx, Blocks);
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

%% Guard blocks whose arms are equivalent: `b -> fb name` over `m` entries (`iset` 1 = vec-set entries).
% -spec xa_air_r2u64_eqb(any(), any(), integer(), list(), any(), any(), any(), any(), any()) -> any().
xa_air_r2u64_eqb(Ks, M, Iset, Blocks, Blkidx, DefM, VbM, HcM, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            E = maps:get(al_car(Ks), M, nil),
            Bo = case (Iset =:= 1) of
                true -> 2;
                false -> 9
            end,
            B = al_nth(Bo, E),
            Fb = al_nth(al_wrap((Bo + 1)), E),
            Sb = al_nth(al_wrap((Bo + 2)), E),
            Ok = xa_air_r2u64_arms_eq_p(
                Blocks,
                Blkidx,
                Fb,
                Sb,
                case (Iset =:= 1) of
                    true -> nil;
                    false -> al_nth(6, E)
                end,
                case (Iset =:= 1) of
                    true -> al_nth(1, E);
                    false -> nil
                end,
                DefM,
                VbM,
                HcM
            ),
            xa_air_r2u64_eqb(
                al_cdr(Ks),
                M,
                Iset,
                Blocks,
                Blkidx,
                DefM,
                VbM,
                HcM,
                case al_truthy(Ok) of
                    true -> al_put(Acc, B, al_str(xa_air_blk_name(al_at(Blocks, Fb))));
                    false -> Acc
                end
            )
    end.

%% True when generic-compare operand `v` is a raw web member or a proven fixnum.
% local
xa_air_r2u64_fxop_p(V, Rmap, Valtbl, HcM) ->
    case (not (V =:= nil orelse V =:= [])) of
        true ->
            case (not (is_list(V) andalso V =/= [])) of
                true ->
                    case maps:is_key(V, Rmap) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_air_r2u64_val_fix_p([var, V], Valtbl, HcM)
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Counts `(var x)` operand uses in `ops` (edge args and switch arms included) into `m`.
xa_air_r2u64_ucnt_ops(Ops, M) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> M;
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            case (Tg =:= var) of
                true -> Vn = xa_air_v_op_arg1(Op),
                C = maps:get(Vn, M, nil),
                xa_air_r2u64_ucnt_ops(
                    al_cdr(Ops),
                    al_put(M, Vn, case (C =:= nil orelse C =:= []) of
                        true -> 1;
                        false -> al_wrap((C + 1))
                    end)
                );
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_r2u64_ucnt_ops(xa_append_fast(al_nth(2, Op), al_cdr(Ops)), M);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_r2u64_ucnt_ops(al_cons(al_nth(2, Op), al_cdr(Ops)), M);
                        false -> xa_air_r2u64_ucnt_ops(al_cdr(Ops), M)
                    end
                end
            end
    end.

%% Operand use counts over all instructions and terminators of `blocks[b..nb)`.
% -spec xa_air_r2u64_ucnt_blks(list(), integer(), integer(), integer(), any()) -> any().
xa_air_r2u64_ucnt_blks(Blocks, B, Nb, I, M) ->
    case (B >= Nb) of
        true -> M;
        false -> case (I >= al_len(xa_air_blk_insts(al_at(Blocks, B)))) of
            true -> Tm = xa_air_blk_term(al_at(Blocks, B)),
            xa_air_r2u64_ucnt_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                0,
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> M;
                    false -> xa_air_r2u64_ucnt_ops(xa_air_term_args(Tm), M)
                end
            );
            false -> xa_air_r2u64_ucnt_blks(
                Blocks,
                B,
                Nb,
                al_wrap((I + 1)),
                xa_air_r2u64_ucnt_ops(xa_air_inst_args(al_at(xa_air_blk_insts(al_at(Blocks, B)), I)), M)
            )
        end
    end.

%% Equivalent-arm generic-compare sites per guard `eqv`.
xa_air_r2u64_gvc(Ks, GcM, Eqb, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            E = al_nth(0, maps:get(al_car(Ks), GcM, nil)),
            C = maps:get(E, Acc, nil),
            xa_air_r2u64_gvc(
                al_cdr(Ks),
                GcM,
                Eqb,
                case maps:is_key(al_car(Ks), Eqb) of
                    true ->
                        al_put(Acc, E, case (C =:= nil orelse C =:= []) of
                    true -> 1;
                    false -> al_wrap((C + 1))
                end);
                    false -> Acc
                end
            )
    end.

%% Guard plan over equivalent-arm compare guards: fold (`jf`: `b -> fb name`) when both operands are exact; else drop
%% the exact operand's tag from a two-var guard (`go`: orv -> kept bits var) when its chain feeds only such branches.
xa_air_r2u64_gplan(Ks, GcM, Eqb, Rmap, Valtbl, HcM, DefM, Ucnt, Vc, Jf, Go) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Jf, Go);
        false ->
            B = al_car(Ks),
            E = maps:get(B, GcM, nil),
            Eqv = al_nth(0, E),
            Orv = al_nth(1, E),
            F0 = xa_air_r2u64_fxop_p(al_nth(4, E), Rmap, Valtbl, HcM),
            F1 = case al_null(al_nth(3, E)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_r2u64_fxop_p(al_nth(5, E), Rmap, Valtbl, HcM)
            end,
            Andv = xa_air_r2u64_def_bin(DefM, Eqv, "l.eq", ['imm-i', 0]),
            Solo = ((not (Andv =:= nil orelse Andv =:= [])) andalso
                (not (Orv =:= nil orelse Orv =:= [])) andalso
                (maps:get(Eqv, Ucnt, nil) =:= maps:get(Eqv, Vc, nil)) andalso
                (maps:get(Andv, Ucnt, nil) =:= 1) andalso
                (maps:get(Orv, Ucnt, nil) =:= 1)),
            xa_air_r2u64_gplan(
                al_cdr(Ks),
                GcM,
                Eqb,
                Rmap,
                Valtbl,
                HcM,
                DefM,
                Ucnt,
                Vc,
                case (maps:is_key(B, Eqb) andalso al_truthy(F0) andalso al_truthy(F1)) of
                    true -> al_put(Jf, B, maps:get(B, Eqb, nil));
                    false -> Jf
                end,
                case ((not maps:is_key(B, Eqb)) orelse
                    (al_truthy(F0) andalso al_truthy(F1)) orelse
                    (not al_truthy(Solo))) of
                    true -> Go;
                    false -> case maps:is_key(al_nth(4, E), Rmap) of
                        true -> al_put(Go, Orv, al_nth(3, E));
                        false -> case maps:is_key(al_nth(5, E), Rmap) of
                            true -> al_put(Go, Orv, al_nth(2, E));
                            false -> Go
                        end
                    end
                end
            )
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

al_map_fold(Fn, Init, M) when is_function(Fn, 3), is_map(M) ->
    maps:fold(fun(K, V, Acc) -> Fn(Acc, K, V) end, Init, M);
al_map_fold(_, _, _) -> erlang:error(badarg).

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

