% [Alien pure view (erlang) | 208 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_opt_gvn_nonbarrier_fast_p/1, xa_air_opt_gvn_barrier_p/2, xa_air_opt_gvn_special_attrs_p/1, xa_air_opt_gvn_special_key_p/1, xa_air_opt_tags_has_p/2, xa_air_opt_h_fix2_cmp_p/1, xa_air_opt_h_both_fix_attrs_loop/2, xa_air_opt_h_both_fix_attrs_p/1, xa_air_opt_gvn_neg_key/1, xa_air_opt_gvn_op_p/2, xa_air_opt_gvn_arith_op_p/1, xa_air_opt_gvn_arith_opnd_key/1, xa_air_opt_gvn_arith_key/2, xa_air_opt_gvn_fxcmp_key/3, xa_air_opt_gvn_test_key/3, xa_air_opt_gvn_key/5, xa_air_opt_gvn_cands_insts/5, xa_air_opt_gvn_cands_blks_p/5, xa_air_opt_gvn_abnormal_args/3, xa_air_opt_gvn_body_preds/5, xa_air_opt_gvn_preds/4, xa_air_opt_gvn_def/2, xa_air_opt_gvn_prefix/4, xa_air_opt_gvn_key_mem_p/1, xa_air_opt_gvn_entry_safe_across_call_p/1, xa_air_opt_gvn_filter_keys/3, xa_air_opt_gvn_filter_pure/1, xa_air_opt_gvn_av_of/1, xa_air_opt_gvn_av_empty/0, xa_air_opt_gvn_safe_p/2, xa_air_opt_gvn_barrier_safe_key_p/1, xa_air_opt_gvn_arith_key_p/1, xa_air_opt_gvn_av_safe/1, xa_air_opt_gvn_av_add/3, xa_air_opt_gvn_av_put/3, xa_air_opt_gvn_av_inter/2, xa_air_opt_gvn_sandbox_key/2, xa_air_opt_gvn_in_edge/2, xa_air_opt_gvn_in/3, xa_air_opt_gvn_branch/3, xa_air_opt_gvn_term/3, xa_air_opt_gvn_no_succ_p/1, xa_air_opt_gvn_no_blkref_p/1, xa_air_opt_gvn_rpo/10, xa_air_opt_gvn_preds_opt/5, xa_air_opt_gvn_opt_aux/7, xa_air_opt_gvn_opt/7, xa_air_opt_jt_pure_insts_p/4, xa_air_opt_jt_cand/3, xa_air_opt_jt_find_cands/7, xa_air_opt_jt_low3/1, xa_air_opt_jt_imm_info/2, xa_air_opt_jt_facts_info/1, xa_air_opt_jt_def_info/1, xa_air_opt_jt_param_info/2, xa_air_opt_jt_inst_info/4, xa_air_opt_jt_scan_blk/3, xa_air_opt_jt_scan_blks/3, xa_air_opt_jt_const_scan/4, xa_air_opt_jt_info/4, xa_air_opt_jt_val_facts_info/2, xa_air_opt_jt_b1/1, xa_air_opt_jt_eq_info/5, xa_air_opt_jt_and_info/2, xa_air_opt_jt_is_info/2, xa_air_opt_jt_eval_op/6, xa_air_opt_jt_opnd_ty/2, xa_air_opt_jt_aget/2, xa_air_opt_jt_args_bound_p/2, xa_air_opt_jt_subst_args/2, xa_air_opt_jt_subst_args_loop/3, xa_air_opt_jt_key_truth/3, xa_air_opt_jt_eval_insts/10, xa_air_opt_jt_cond_truth/7, xa_air_opt_jt_edge_ref/2, xa_air_opt_jt_edge_ref_loop/4, xa_air_opt_jt_bind_params/3, xa_air_opt_jt_decide_edge/9, xa_air_opt_jt_decide_preds/10, xa_air_opt_jt_decide_cands/9, xa_air_opt_jt_blk_defs/5, xa_air_opt_jt_dsts_put/3, xa_air_opt_jt_params_put/3, xa_air_opt_jt_defs_map/3, xa_air_opt_jt_use_name/4, xa_air_opt_jt_use_args/4, xa_air_opt_jt_use_ops/4, xa_air_opt_jt_use_insts/6, xa_air_opt_jt_use_blk/4, xa_air_opt_jt_use_blocks/5, xa_air_opt_jt_use_rpo/5, xa_air_opt_jt_min_rpo/3, xa_air_opt_jt_need_dom_p/2, xa_air_opt_jt_subst_sargs/5, xa_air_opt_jt_isect/5, xa_air_opt_jt_idom_preds/5, xa_air_opt_jt_idom_pass/6, xa_air_opt_jt_idom/5, xa_air_opt_jt_dom_p/4, xa_air_opt_jt_all_dom_p/4, xa_air_opt_jt_dom_ok_p/5, xa_air_opt_jt_inst_defs_map/3, xa_air_opt_jt_rename_params/6, xa_air_opt_jt_sig_args/3, xa_air_opt_jt_lift_ok_p/11, xa_air_opt_jt_valid_loop/12, xa_air_opt_jt_subst_insts_vec/5, xa_air_opt_jt_lift_tgts_map/3, xa_air_opt_jt_rewrite_args/3, xa_air_opt_jt_rep_get/2, xa_air_opt_jt_group/2, xa_air_opt_jt_apply/7, xa_air_opt_jt/5, xa_air_opt_h_pre_op_p/1, xa_air_opt_h_pre_classify/14, xa_air_opt_h_pre_preds_ok_p/3, xa_air_opt_h_pre_mark/2, xa_air_opt_h_pre_drop0/4, xa_air_opt_h_pre_hit_reps/3, xa_air_opt_h_pre_scan/12, xa_air_opt_h_pre_apply/7, xa_air_opt_h_pre_after_jt/4, xa_air_opt_gvn_jt/7, xa_air_opt_gvn/5, xa_air_opt_l_sc_scan_rpo/8, xa_air_opt_l_sc_fact_compat_p/2, xa_air_opt_l_sc_facts_compat_p/2, xa_air_opt_l_sc_droppable_fact_p/1, xa_air_opt_l_sc_protected_fact_p/1, xa_air_opt_l_sc_bparam_set/2, xa_air_opt_l_sc_check_param/4, xa_air_opt_l_sc_params_loop/13, xa_air_opt_l_sc_find_elim/11, xa_air_opt_l_sc_filter_mask/3, xa_air_opt_l_sc_strip_blkref/2, xa_air_opt_l_sc_strip_op/2, xa_air_opt_l_sc_strip_ops/4, xa_air_opt_l_sc_strip_term/2, xa_air_opt_l_sc_apply_rpo/6, xa_air_opt_l_sc_blk_at/3, xa_air_opt_l_sc_merge_attrs_ok_p/2, xa_air_opt_l_sc_starts_pinned_p/1, xa_air_opt_l_sc_jump_target_id/2, xa_air_opt_l_sc_merge_chain/13, xa_air_opt_l_sc_merge_rpo/9, xa_air_opt_l_sc_compact_loop/11, xa_air_opt_l_simp_cfg_core/7, xa_air_opt_l_fd_br/3, xa_air_opt_l_fd_jump/2, xa_air_opt_l_fd_has_cand_p/4, xa_air_opt_l_fd_use_ops_wl/4, xa_air_opt_l_fd_use_ops/3, xa_air_opt_l_fd_scan_eq/4, xa_air_opt_l_fd_add_want/4, xa_air_opt_l_fd_incnt_ops/3, xa_air_opt_l_fd_analyze1/6, xa_air_opt_l_fd_collect_want/8, xa_air_opt_l_fd_count_want_insts/5, xa_air_opt_l_fd_count_want/5, xa_air_opt_l_fd_blk_uses/2, xa_air_opt_l_fd_split_j1/9, xa_air_opt_l_fd_subst_map/3, xa_air_opt_l_fd_append_vec/5, xa_air_opt_l_fd_append_list/3, xa_air_opt_l_fd_subst_ops/3, xa_air_opt_l_fd_same_cond_p/3, xa_air_opt_l_fd_plain_blk_p/1, xa_air_opt_l_fd_get_blk/3, xa_air_opt_l_fd_all_vars_p/1, xa_air_opt_l_fd_param_fusable_p/1, xa_air_opt_l_fd_params_fusable_p/1, xa_air_opt_l_fd_kills_carried_p/1, xa_air_opt_l_fd_kills_carried_insts_p/3, xa_air_opt_l_fd_arms_kill_p/2, xa_air_opt_l_fd_fuse_from/12, xa_air_opt_l_fd_loop/10, xa_air_opt_l_fd_rebuild/5, xa_air_opt_l_fuse_diamonds_core/4, xa_air_opt_l_kgf_def/3, xa_air_opt_l_kgf_op/1, xa_air_opt_l_kgf_var_imm/1, xa_air_opt_l_kgf_hdr_base/1, xa_air_opt_l_kgf_memq/2, xa_air_opt_l_kgf_contra_p/3, xa_air_opt_l_kgf_cond/3, xa_air_opt_l_kgf_scan/5, xa_air_opt_l_kgf_rebuild/5, xa_air_opt_l_kgf_pairs_map/2, xa_air_opt_l_kind_guard_fold/1, xa_air_opt_l_fn_pre/1, xa_air_opt_l_fn/1, xa_air_opt_l_fn_core/1, xa_air_opt_l_fns_loop/2, xa_air_opt_l_mod/1, xa_air_opt_l_fold_loadx_inst/6, xa_air_opt_l_fold_storex_inst/5, xa_air_opt_l_sr_void_inst/25]).

%% Fast-path predicate for common pure/read-only AIR-H and AIR-L ops that never act as GVN memory/GC barriers
%% when carrying no attribute overrides, dispatching by 1st and 3rd character to avoid xa-air-op-info scans.
xa_air_opt_gvn_nonbarrier_fast_p(Op) ->
    case (al_len(Op) < 3) of
        true -> nil;
        false ->
            C0 = al_at(Op, 0),
            C2 = al_at(Op, 2),
            case (C0 =:= 104) of
                true -> case (C2 =:= 99) of
                    true -> ((Op =:= "h.const") orelse (Op =:= "h.car") orelse (Op =:= "h.cdr"));
                    false -> case (C2 =:= 101) of
                        true -> (Op =:= "h.eq");
                        false -> case (C2 =:= 102) of
                            true -> ((Op =:= "h.fx.add") orelse
                                (Op =:= "h.fx.sub") orelse
                                (Op =:= "h.fx.mul") orelse
                                (Op =:= "h.fx.and") orelse
                                (Op =:= "h.fx.or") orelse
                                (Op =:= "h.fx.xor") orelse
                                (Op =:= "h.fx.shl") orelse
                                (Op =:= "h.fx.shr") orelse
                                (Op =:= "h.fx.eq") orelse
                                (Op =:= "h.fx.lt") orelse
                                (Op =:= "h.fx.gt") orelse
                                (Op =:= "h.fx.le") orelse
                                (Op =:= "h.fx.ge"));
                            false -> case (C2 =:= 105) of
                                true -> (Op =:= "h.is");
                                false -> case (C2 =:= 110) of
                                    true -> (Op =:= "h.null?");
                                    false -> case (C2 =:= 114) of
                                        true -> (Op =:= "h.refine");
                                        false -> case (C2 =:= 115) of
                                            true -> ((Op =:= "h.str.len") orelse (Op =:= "h.str.byte"));
                                            false -> case (C2 =:= 118) of
                                                true -> ((Op =:= "h.vec.len") orelse (Op =:= "h.vec.ref"));
                                                false -> nil
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> case (not (C0 =:= 108)) of
                    true -> nil;
                    false -> case (C2 =:= 97) of
                        true -> ((Op =:= "l.add") orelse (Op =:= "l.and") orelse (Op =:= "l.add.ovf"));
                        false -> case (C2 =:= 101) of
                            true -> (Op =:= "l.eq");
                            false -> case (C2 =:= 102) of
                                true -> ((Op =:= "l.fix.word") orelse
                                    (Op =:= "l.fadd") orelse
                                    (Op =:= "l.fsub") orelse
                                    (Op =:= "l.fmul") orelse
                                    (Op =:= "l.fdiv") orelse
                                    (Op =:= "l.fsqrt") orelse
                                    (Op =:= "l.ffloor") orelse
                                    (Op =:= "l.fceil") orelse
                                    (Op =:= "l.ftrunc") orelse
                                    (Op =:= "l.fma") orelse
                                    (Op =:= "l.fmsub") orelse
                                    (Op =:= "l.fcmp") orelse
                                    (Op =:= "l.fmin") orelse
                                    (Op =:= "l.fmax"));
                                false -> case (C2 =:= 103) of
                                    true -> ((Op =:= "l.gt") orelse (Op =:= "l.ge"));
                                    false -> case (C2 =:= 108) of
                                        true -> ((Op =:= "l.load") orelse
                                            (Op =:= "l.loadx") orelse
                                            (Op =:= "l.load.imm") orelse
                                            (Op =:= "l.lt") orelse
                                            (Op =:= "l.le"));
                                        false -> case (C2 =:= 109) of
                                            true -> ((Op =:= "l.mul") orelse (Op =:= "l.mul.ovf"));
                                            false -> case (C2 =:= 110) of
                                                true -> ((Op =:= "l.ne") orelse (Op =:= "l.neg") orelse (Op =:= "l.not"));
                                                false -> case (C2 =:= 111) of
                                                    true -> (Op =:= "l.or");
                                                    false -> case (C2 =:= 115) of
                                                        true -> ((Op =:= "l.sub") orelse
                                                            (Op =:= "l.sub.ovf") orelse
                                                            (Op =:= "l.shl") orelse
                                                            (Op =:= "l.shr") orelse
                                                            (Op =:= "l.sar") orelse
                                                            (Op =:= "l.select") orelse
                                                            (Op =:= "l.sext"));
                                                        false -> case (C2 =:= 116) of
                                                            true -> ((Op =:= "l.tag") orelse (Op =:= "l.tc.load"));
                                                            false -> case (C2 =:= 117) of
                                                                true -> ((Op =:= "l.ult") orelse (Op =:= "l.ule") orelse (Op =:= "l.ugt") orelse (Op =:= "l.uge"));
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
    end.

%% Reuse is bounded by calls, allocation, mutation, synchronization and GC. In particular,
%% raw l.val.bits (and raw loads from heap memory) must not be kept live across a safepoint.
xa_air_opt_gvn_barrier_p(Op, Attrs) ->
    case ((Attrs =:= nil orelse Attrs =:= []) andalso al_truthy(xa_air_opt_gvn_nonbarrier_fast_p(Op))) of
        true -> nil;
        false ->
            Info = xa_air_op_info(Op),
            case (Info =:= nil orelse Info =:= []) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (not ((al_nth(4, Info) band 158) =:= 0)) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (not ((al_nth(5, Info) band 193) =:= 0)) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (Op =:= "l.gc.check") of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case (Op =:= "h.case") of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    xa_air_opt_gvn_special_attrs_p(Attrs)
                                            end
                                    end
                            end
                    end
            end
    end.

%% Explicit effects, reuse, or safepoints must not be discarded or crossed by GVN.
xa_air_opt_gvn_special_attrs_p(Attrs) ->
    case (not (is_list(Attrs) andalso Attrs =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_air_opt_gvn_special_key_p(al_car(Attrs))) of
            true -> true;
            false -> xa_air_opt_gvn_special_attrs_p(al_cdr(Attrs))
        end
    end.

%% Tests one attribute entry (an atom, or a list headed by its key) against eff/effects/safepoint/reuse.
xa_air_opt_gvn_special_key_p(It) ->
    K = al_str(case (is_list(It) andalso It =/= []) of
    true -> al_car(It);
    false -> It
end),
    ((K =:= "eff") orelse (K =:= "effects") orelse (K =:= "safepoint") orelse (K =:= "reuse")).

%% Tests whether an attribute or fact list has an entry keyed `key` (an atom, or a list headed by it), matching
%% xa-air-v-has-tag-p without printing list entries.
xa_air_opt_tags_has_p(Items, Key) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> nil;
        false -> case (al_str(case al_pairp(al_car(Items)) of
            true -> al_car(al_car(Items));
            false -> al_car(Items)
        end) =:= Key) of
            true -> true;
            false -> xa_air_opt_tags_has_p(al_cdr(Items), Key)
        end
    end.

%% True for AIR-H numeric comparison opcodes that are total, NaN-free, and trap-free when both operands carry fix facts.
xa_air_opt_h_fix2_cmp_p(Op) ->
    case ((al_len(Op) < 4) orelse (not (al_at(Op, 0) =:= 104))) of
        true -> nil;
        false ->
            C2 = al_at(Op, 2),
            case (C2 =:= 108) of
                true -> ((Op =:= "h.lt") orelse (Op =:= "h.le"));
                false -> case (C2 =:= 103) of
                    true -> ((Op =:= "h.gt") orelse (Op =:= "h.ge"));
                    false -> case (C2 =:= 110) of
                        true -> (Op =:= "h.num.eq");
                        false -> case (C2 =:= 102) of
                            true -> ((Op =:= "h.fx.lt") orelse
                                (Op =:= "h.fx.le") orelse
                                (Op =:= "h.fx.gt") orelse
                                (Op =:= "h.fx.ge") orelse
                                (Op =:= "h.fx.eq"));
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Scans `attrs` once to confirm both `(k0 "fix")` and `(k1 "fix")` are present (`bits`: 1=k0, 2=k1).
xa_air_opt_h_both_fix_attrs_loop(Attrs, Bits) ->
    case (Bits =:= 3) of
        true -> true;
        false -> case (not (is_list(Attrs) andalso Attrs =/= [])) of
            true -> nil;
            false -> It = al_car(Attrs),
            case ((is_list(It) andalso It =/= []) andalso al_pairp(al_cdr(It)) andalso (al_nth(1, It) =:= "fix")) of
                true ->
                    K = case is_list(al_car(It)) of
                        true -> al_car(It);
                        false -> al_str(al_car(It))
                    end,
                    case (K =:= "k0") of
                        true -> xa_air_opt_h_both_fix_attrs_loop(al_cdr(Attrs), (Bits bor 1));
                        false -> case (K =:= "k1") of
                            true -> xa_air_opt_h_both_fix_attrs_loop(al_cdr(Attrs), (Bits bor 2));
                            false -> xa_air_opt_h_both_fix_attrs_loop(al_cdr(Attrs), Bits)
                        end
                    end;
                false -> xa_air_opt_h_both_fix_attrs_loop(al_cdr(Attrs), Bits)
            end
        end
    end.

%% True when `attrs` carries both `(k0 "fix")` and `(k1 "fix")` from AIR-H fact narrowing.
xa_air_opt_h_both_fix_attrs_p(Attrs) ->
    case (is_list(Attrs) andalso Attrs =/= []) of
        true ->
            xa_air_opt_h_both_fix_attrs_loop(Attrs, 0);
        false -> nil
    end.

%% Returns the logical complement predicate key for AIR-H fixnum and AIR-L integer comparisons, else nil.
xa_air_opt_gvn_neg_key(Key) ->
    case ((not is_list(Key)) orelse (al_len(Key) < 5)) of
        true -> nil;
        false -> case ((al_at(Key, 0) =:= 104) andalso (al_len(Key) >= 11) andalso (al_at(Key, 2) =:= 102)) of
            true -> P = al_sub(Key, 0, 11),
            case (P =:= "h.fxcmp.lt:") of
                true -> ("h.fxcmp.ge:" ++ al_sub(Key, 11, al_len(Key)));
                false -> case (P =:= "h.fxcmp.ge:") of
                    true -> ("h.fxcmp.lt:" ++ al_sub(Key, 11, al_len(Key)));
                    false -> case (P =:= "h.fxcmp.le:") of
                        true -> ("h.fxcmp.gt:" ++ al_sub(Key, 11, al_len(Key)));
                        false -> case (P =:= "h.fxcmp.gt:") of
                            true -> ("h.fxcmp.le:" ++ al_sub(Key, 11, al_len(Key)));
                            false -> nil
                        end
                    end
                end
            end;
            false -> case ((al_at(Key, 0) =:= 108) andalso (al_at(Key, 1) =:= 46)) of
                true -> xa_air_opt_gvn_neg_l_key(Key);
                false -> nil
            end
        end
    end.

%% Selects only single-result expressions whose reuse never creates an effect or hoists a trap,
%% dispatching by prefix character to avoid scanning all op names on every instruction.
xa_air_opt_gvn_op_p(Op, Hi) ->
    case (al_len(Op) < 3) of
        true -> nil;
        false ->
            C0 = al_at(Op, 0),
            C2 = al_at(Op, 2),
            case al_truthy(Hi) of
                true ->
                    case (C0 =:= 104) of
                        true ->
                            case (C2 =:= 99) of
                                true -> ((Op =:= "h.car") orelse (Op =:= "h.cdr"));
                                false -> case (C2 =:= 102) of
                                    true -> ((Op =:= "h.fx.lt") orelse
                                        (Op =:= "h.fx.le") orelse
                                        (Op =:= "h.fx.gt") orelse
                                        (Op =:= "h.fx.ge") orelse
                                        (Op =:= "h.fx.eq"));
                                    false -> case (C2 =:= 103) of
                                        true -> ((Op =:= "h.gt") orelse (Op =:= "h.ge"));
                                        false -> case (C2 =:= 105) of
                                            true -> (Op =:= "h.is");
                                            false -> case (C2 =:= 108) of
                                                true -> ((Op =:= "h.lt") orelse (Op =:= "h.le"));
                                                false -> case (C2 =:= 110) of
                                                    true -> ((Op =:= "h.null?") orelse (Op =:= "h.num.eq"));
                                                    false -> case (C2 =:= 115) of
                                                        true -> ((Op =:= "h.str.len") orelse (Op =:= "h.str.byte"));
                                                        false -> case (C2 =:= 118) of
                                                            true -> (Op =:= "h.vec.len");
                                                            false -> nil
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end;
                        false -> nil
                    end;
                false ->
                    case (C0 =:= 108) of
                        true ->
                            case case (C2 =:= 97) of
                                true -> (Op =:= "l.and");
                                false -> case (C2 =:= 101) of
                                    true -> (Op =:= "l.eq");
                                    false -> case (C2 =:= 102) of
                                        true -> (Op =:= "l.fix.word");
                                        false -> case (C2 =:= 103) of
                                            true -> ((Op =:= "l.gt") orelse (Op =:= "l.ge"));
                                            false -> case (C2 =:= 105) of
                                                true -> (Op =:= "l.i64.to.ptr");
                                                false -> case (C2 =:= 108) of
                                                    true -> ((Op =:= "l.load.imm") orelse (Op =:= "l.load") orelse (Op =:= "l.lt") orelse (Op =:= "l.le"));
                                                    false -> case (C2 =:= 110) of
                                                        true -> (Op =:= "l.ne");
                                                        false -> case (C2 =:= 117) of
                                                            true -> ((Op =:= "l.ult") orelse (Op =:= "l.ule") orelse (Op =:= "l.ugt") orelse (Op =:= "l.uge"));
                                                            false -> case (C2 =:= 118) of
                                                                true -> (Op =:= "l.val.bits");
                                                                false -> nil
                                                            end
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_air_opt_gvn_arith_op_p(Op)
                            end;
                        false -> nil
                    end
            end
    end.

%% Total, effect-free and trap-free AIR-L arithmetic, bitwise, shift, width-change, bitcast and float opcodes that
%% GVN keys by opcode and operands (xa-air-opt-gvn-arith-key): equal operands give equal results, so a dominating
%% computation can replace a recomputation (float ops included: IEEE results are deterministic for fixed operands).
xa_air_opt_gvn_arith_op_p(Op) ->
    C2 = case (al_len(Op) < 4) of
        true -> 0;
        false -> al_at(Op, 2)
    end,
    case (C2 =:= 97) of
        true -> ((Op =:= "l.add") orelse (Op =:= "l.and"));
        false -> case (C2 =:= 98) of
            true -> (Op =:= "l.bitcast");
            false -> case (C2 =:= 99) of
                true -> ((Op =:= "l.cvt.f64.i64") orelse (Op =:= "l.cvt.i64.f64"));
                false -> case (C2 =:= 102) of
                    true -> ((Op =:= "l.fadd") orelse
                        (Op =:= "l.fmul") orelse
                        (Op =:= "l.fsub") orelse
                        (Op =:= "l.fdiv") orelse
                        (Op =:= "l.fsqrt") orelse
                        (Op =:= "l.ffloor") orelse
                        (Op =:= "l.fceil") orelse
                        (Op =:= "l.ftrunc") orelse
                        (Op =:= "l.fma") orelse
                        (Op =:= "l.fmsub") orelse
                        (Op =:= "l.fmin") orelse
                        (Op =:= "l.fmax"));
                    false -> case (C2 =:= 109) of
                        true -> ((Op =:= "l.mul") orelse (Op =:= "l.mulh"));
                        false -> case (C2 =:= 110) of
                            true -> ((Op =:= "l.neg") orelse (Op =:= "l.not"));
                            false -> case (C2 =:= 111) of
                                true -> (Op =:= "l.or");
                                false -> case (C2 =:= 115) of
                                    true -> ((Op =:= "l.sar") orelse
                                        (Op =:= "l.shl") orelse
                                        (Op =:= "l.shr") orelse
                                        (Op =:= "l.sub") orelse
                                        (Op =:= "l.sext"));
                                    false -> case (C2 =:= 116) of
                                        true -> (Op =:= "l.trunc");
                                        false -> case (C2 =:= 117) of
                                            true -> (Op =:= "l.umulh");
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
    end.

%% Key fragment of one operand of a GVN arithmetic op: `v<len>:<name>` for a variable, `i<n>;` for an integer,
%% `f<text>;` for a float immediate and `t<type>;` for a scalar type operand; nil for any other operand (no key).
xa_air_opt_gvn_arith_opnd_key(A) ->
    Tag = xa_air_v_op_tag(A),
    X = xa_air_v_op_arg1(A),
    case ((Tag =:= var) andalso is_list(X)) of
        true -> ("v" ++ al_str(al_len(X)) ++ ":" ++ X);
        false -> case ((Tag =:= 'imm-i') andalso is_number(X)) of
            true -> ("i" ++ al_str(X) ++ ";");
            false -> case ((Tag =:= 'imm-f') andalso is_list(X)) of
                true -> ("f" ++ X ++ ";");
                false -> case ((Tag =:= 'imm-type') andalso is_list(X)) of
                    true -> ("t" ++ X ++ ";");
                    false -> nil
                end
            end
        end
    end.

%% GVN key of an arithmetic op (xa-air-opt-gvn-arith-op-p): `acc` (`#`, the opcode and `|`) followed by every
%% operand's self-delimiting fragment, so distinct operand lists never share a key; nil when an operand has no
%% fragment. The `#` prefix marks the entry barrier-sensitive (xa-air-opt-gvn-barrier-safe-key-p) whatever its type.
xa_air_opt_gvn_arith_key(Args, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false ->
            K = xa_air_opt_gvn_arith_opnd_key(al_car(Args)),
            case (K =:= nil orelse K =:= []) of
                true -> nil;
                false -> xa_air_opt_gvn_arith_key(al_cdr(Args), (Acc ++ K))
            end
    end.

%% Keys a proven-fixnum AIR-H comparison under canonical `h.fxcmp.<op>:` prefixes.
xa_air_opt_gvn_fxcmp_key(Op, A, B) ->
    Atag = xa_air_v_op_tag(A),
    Btag = xa_air_v_op_tag(B),
    Ck = case ((Op =:= "h.lt") orelse (Op =:= "h.fx.lt")) of
        true -> "h.fxcmp.lt";
        false -> case ((Op =:= "h.ge") orelse (Op =:= "h.fx.ge")) of
            true -> "h.fxcmp.ge";
            false -> case ((Op =:= "h.le") orelse (Op =:= "h.fx.le")) of
                true -> "h.fxcmp.le";
                false -> case ((Op =:= "h.gt") orelse (Op =:= "h.fx.gt")) of
                    true -> "h.fxcmp.gt";
                    false -> case ((Op =:= "h.num.eq") orelse (Op =:= "h.fx.eq")) of
                        true -> "h.fxcmp.eq";
                        false -> nil
                    end
                end
            end
        end
    end,
    case (Ck =:= nil orelse Ck =:= []) of
        true -> nil;
        false -> case ((Atag =:= var) andalso (Btag =:= var)) of
            true -> An = xa_air_v_op_arg1(A),
            (Ck ++ ":v" ++ al_str(al_len(An)) ++ ":" ++ An ++ xa_air_v_op_arg1(B));
            false -> case ((Atag =:= var) andalso (Btag =:= 'imm-i')) of
                true -> (Ck ++ ":vi:" ++ xa_air_v_op_arg1(A) ++ ":" ++ al_str(xa_air_v_op_arg1(B)));
                false -> case ((Atag =:= 'imm-i') andalso (Btag =:= var)) of
                    true -> (Ck ++ ":iv:" ++ al_str(xa_air_v_op_arg1(A)) ++ ":" ++ xa_air_v_op_arg1(B));
                    false -> nil
                end
            end
        end
    end.

%% Keys AIR-L integer comparison tests, canonicalizing only symmetric equality/inequality (`l.eq`/`l.ne`).
xa_air_opt_gvn_test_key(Op, A, B) ->
    case ((xa_air_v_op_tag(A) =:= var) andalso (xa_air_v_op_tag(B) =:= 'imm-i')) of
        true -> (Op ++ ":i" ++ al_str(xa_air_v_op_arg1(B)) ++ ":" ++ xa_air_v_op_arg1(A));
        false -> case ((xa_air_v_op_tag(B) =:= var) andalso (xa_air_v_op_tag(A) =:= 'imm-i')) of
            true -> (Op ++ case ((Op =:= "l.eq") orelse (Op =:= "l.ne")) of
    true -> ":i";
    false -> ":ri"
end ++ al_str(xa_air_v_op_arg1(A)) ++ ":" ++ xa_air_v_op_arg1(B));
            false -> case ((xa_air_v_op_tag(A) =:= var) andalso (xa_air_v_op_tag(B) =:= var)) of
                true -> An = xa_air_v_op_arg1(A),
                (Op ++ ":v" ++ al_str(al_len(An)) ++ ":" ++ An ++ xa_air_v_op_arg1(B));
                false -> nil
            end
        end
    end.

%% Keys an eligible expression; length-prefix the arbitrary part of a two-name key. AIR-L arithmetic ops
%% (xa-air-opt-gvn-arith-op-p), single-operand ones included, always take their `#` key (xa-air-opt-gvn-arith-key).
xa_air_opt_gvn_key(Op, Args, Attrs, Hi, Valtbl) ->
    A = al_car(Args),
    B = al_car(al_cdr(Args)),
    Atag = xa_air_v_op_tag(A),
    Btag = xa_air_v_op_tag(B),
    case ((not al_truthy(Hi)) andalso (Op =:= "l.i64.to.ptr")) of
        true -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args)) andalso (Atag =:= var)) of
            true ->
                case (Attrs =:= nil orelse Attrs =:= []) of
                    true -> ("#l.i64.to.ptr|0|" ++ xa_air_v_op_arg1(A));
                    false -> case (Attrs =:= [["cap", "ffi"]]) of
                        true -> ("#l.i64.to.ptr|ffi|" ++ xa_air_v_op_arg1(A));
                        false -> nil
                    end
                end;
            false -> nil
        end;
        false -> case ((is_list(Args) andalso Args =/= []) andalso
            al_null(al_cdr(Args)) andalso
            (Atag =:= var) andalso
            (al_truthy(Hi) orelse (not al_truthy(xa_air_opt_gvn_arith_op_p(Op))))) of
            true -> (Op ++ ":" ++ xa_air_v_op_arg1(A));
            false -> case (al_truthy(Hi) andalso (Op =:= "h.is") andalso (Atag =:= 'imm-kind') andalso (Btag =:= var)) of
                true -> (Op ++ ":" ++ xa_air_v_op_arg1(A) ++ ":" ++ xa_air_v_op_arg1(B));
                false -> case (al_truthy(Hi) andalso
                    (Op =:= "h.str.byte") andalso
                    (Atag =:= var) andalso
                    ((Btag =:= var) orelse (Btag =:= 'imm-i'))) of
                    true -> An = xa_air_v_op_arg1(A),
                    case (Btag =:= var) of
                        true -> ("h.str.byte:v" ++ al_str(al_len(An)) ++ ":" ++ An ++ xa_air_v_op_arg1(B));
                        false -> ("h.str.byte:i" ++ al_str(xa_air_v_op_arg1(B)) ++ ":" ++ An)
                    end;
                    false -> case (al_truthy(Hi) andalso
                        al_truthy(xa_air_opt_h_fix2_cmp_p(Op)) andalso
                        al_truthy(xa_air_opt_h_both_fix_attrs_p(Attrs))) of
                        true -> xa_air_opt_gvn_fxcmp_key(Op, A, B);
                        false -> case ((not al_truthy(Hi)) andalso (Op =:= "l.and") andalso (Atag =:= var) andalso (Btag =:= 'imm-i')) of
                            true -> K = xa_air_v_op_arg1(B),
                            case (K =:= 7) of
                                true -> ("l.and:7:" ++ xa_air_v_op_arg1(A));
                                false -> case (K =:= 248) of
                                    true -> ("l.and:248:" ++ xa_air_v_op_arg1(A));
                                    false -> xa_air_opt_gvn_arith_key(Args, "#l.and|")
                                end
                            end;
                            false -> case ((not al_truthy(Hi)) andalso
                                (Attrs =:= nil orelse Attrs =:= []) andalso
                                al_truthy(xa_air_opt_l_cmp_op_p(Op))) of
                                true -> xa_air_opt_gvn_test_key(Op, A, B);
                                false -> case ((not al_truthy(Hi)) andalso
                                    ((Op =:= "l.load.imm") orelse (Op =:= "l.load")) andalso
                                    (Atag =:= 'imm-type') andalso
                                    ((Btag =:= var) orelse (Btag =:= 'imm-data')) andalso
                                    (xa_air_v_op_tag(al_nth(2, Args)) =:= 'imm-i') andalso
                                    ((Op =:= "l.load.imm") orelse
                                        (Btag =:= 'imm-data') orelse
                                        al_truthy(xa_air_v_type_is_p(xa_air_v_val_type(xa_air_v_op_arg1(B), Valtbl), "val")) orelse
                                        al_truthy(xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(B), Valtbl), "immutable")))) of
                                    true -> Ty = xa_air_v_op_arg1(A),
                                    (Op ++ case (Btag =:= var) of
    true -> ":var:";
    false -> ":data:"
end ++ al_str(xa_air_v_op_arg1(al_nth(2, Args))) ++ ":" ++ case is_list(Ty) of
    true -> Ty;
    false -> format_sexp(Ty)
end ++ ":" ++ xa_air_v_op_arg1(B));
                                    false -> case ((not al_truthy(Hi)) andalso al_truthy(xa_air_opt_gvn_arith_op_p(Op))) of
                                        true -> xa_air_opt_gvn_arith_key(Args, ("#" ++ Op ++ "|"));
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Scans for at least two potentially reusable expressions before building predecessor maps.
xa_air_opt_gvn_cands_insts(Insts, I, N, Seen, Hi) ->
    case ((I >= N) orelse (Seen >= 2)) of
        true -> Seen;
        false ->
            Op0 = xa_air_inst_op(al_at(Insts, I)),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            xa_air_opt_gvn_cands_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case al_truthy(xa_air_opt_gvn_op_p(Op, Hi)) of
                    true -> al_wrap((Seen + 1));
                    false -> Seen
                end,
                Hi
            )
    end.

%% Avoids a dataflow pass on functions too small to have a redundant expression.
xa_air_opt_gvn_cands_blks_p(Blocks, B, Nb, Seen, Hi) ->
    case (Seen >= 2) of
        true -> true;
        false -> case (B >= Nb) of
            true -> nil;
            false -> Insts = xa_air_blk_insts(al_at(Blocks, B)),
            Nseen = xa_air_opt_gvn_cands_insts(Insts, 0, al_len(Insts), Seen, Hi),
            xa_air_opt_gvn_cands_blks_p(Blocks, al_wrap((B + 1)), Nb, Nseen, Hi)
        end
    end.

%% Source blocks are visited once, with all of a source's edges processed together. A duplicate can only be
%% the head of the predecessor list. Do not scan the accumulated fan-in of shared traps and switch targets.
% local
% -spec xa_air_opt_gvn_pred_add(any(), integer(), any()) -> any().
xa_air_opt_gvn_pred_add(S, B, M) ->
    Prev = maps:get(S, M, nil),
    case (Prev =:= handler) of
        true -> M;
        false -> case ((is_list(Prev) andalso Prev =/= []) andalso (al_car(Prev) =:= B)) of
            true -> M;
            false -> al_put(M, S, al_cons(B, Prev))
        end
    end.

%% Records a source block's blk-ref and sw-arm targets during the single RPO visit to that source.
% local
% -spec xa_air_opt_l_spred_args(any(), integer(), any(), any()) -> any().
xa_air_opt_l_spred_args(Args, B, Blkidx, SpredM) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> SpredM;
        false ->
            A = al_car(Args),
            Tag = case (is_list(A) andalso A =/= []) of
                true -> al_car(A);
                false -> nil
            end,
            S = case (Tag =:= 'blk-ref') of
                true -> maps:get(al_nth(1, A), Blkidx, nil);
                false -> case (Tag =:= 'sw-arm') of
                    true -> Bref = al_nth(2, A),
                    case ((is_list(Bref) andalso Bref =/= []) andalso (al_car(Bref) =:= 'blk-ref')) of
                        true -> maps:get(al_nth(1, Bref), Blkidx, nil);
                        false -> nil
                    end;
                    false -> nil
                end
            end,
            xa_air_opt_l_spred_args(
                al_cdr(Args),
                B,
                Blkidx,
                case (S =:= nil orelse S =:= []) of
                    true -> SpredM;
                    false -> xa_air_opt_gvn_pred_add(S, B, SpredM)
                end
            )
    end.

%% Marks body-level transfers because they do not execute the source block's normal exit.
xa_air_opt_gvn_abnormal_args(Args, Blkidx, Preds) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Preds;
        false ->
            A = al_car(Args),
            Ref = case (xa_air_v_op_tag(A) =:= 'sw-arm') of
                true -> al_nth(2, A);
                false -> A
            end,
            S = case (xa_air_v_op_tag(Ref) =:= 'blk-ref') of
                true -> maps:get(al_nth(1, Ref), Blkidx, nil);
                false -> nil
            end,
            xa_air_opt_gvn_abnormal_args(
                al_cdr(Args),
                Blkidx,
                case (S =:= nil orelse S =:= []) of
                    true -> Preds;
                    false -> al_put(Preds, S, handler)
                end
            )
    end.

%% Marks handler targets so they cannot inherit a source block's normal-exit state.
%% h.case is a body-level dispatch outside the optimizer's normal RPO model; skip GVN for that function.
xa_air_opt_gvn_body_preds(Insts, I, N, Blkidx, Preds) ->
    case (I >= N) of
        true -> Preds;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_inst_op(Ins),
            case ((Op =:= "h.case") orelse (Op =:= 'h.case')) of
                true -> nil;
                false -> case ((Op =:= "h.catch.enter") orelse (Op =:= 'h.catch.enter')) of
                    true -> xa_air_opt_gvn_body_preds(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Blkidx,
                        xa_air_opt_gvn_abnormal_args(xa_air_inst_args(Ins), Blkidx, Preds)
                    );
                    false -> xa_air_opt_gvn_body_preds(Insts, al_wrap((I + 1)), N, Blkidx, Preds)
                end
            end
    end.

%% Builds predecessor lists from reachable blocks, rejecting unmodelled transfers in the same scan.
xa_air_opt_gvn_preds(Rpo, Blocks, Blkidx, Preds) ->
    case ((Preds =:= nil orelse Preds =:= []) orelse (Rpo =:= nil orelse Rpo =:= [])) of
        true -> Preds;
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            P1 = case (Term =:= nil orelse Term =:= []) of
                true -> Preds;
                false -> xa_air_opt_l_spred_args(xa_air_term_args(Term), B, Blkidx, Preds)
            end,
            Insts = xa_air_blk_insts(Blk),
            xa_air_opt_gvn_preds(
                al_cdr(Rpo),
                Blocks,
                Blkidx,
                xa_air_opt_gvn_body_preds(Insts, 0, al_len(Insts), Blkidx, P1)
            )
    end.

%% Records a value and its guaranteed facts so reuse cannot discard a stronger SSA fact.
xa_air_opt_gvn_def(Dst, Facts) ->
    [xa_air_v_dst_name(Dst), xa_air_v_dst_type(Dst), Facts].

%% Copies an unchanged prefix into a reverse accumulator once GVN first edits a block.
xa_air_opt_gvn_prefix(Insts, I, End, Acc) ->
    case (I >= End) of
        true -> Acc;
        false -> xa_air_opt_gvn_prefix(Insts, al_wrap((I + 1)), End, al_cons(al_at(Insts, I), Acc))
    end.

%% True for GVN keys that depend on a load from heap, raw memory, or TLS (`l.load`, `l.loadx`, `l.tc.load`).
%% `l.load.imm` reads an immutable static and is left pure. Predicate aliases (keys prefixed with `?`) are
%% classified by their underlying expression key so complementary branch facts stay consistent.
% -spec xa_air_opt_gvn_key_mem_p(string()) -> any().
xa_air_opt_gvn_key_mem_p(Key) ->
    case (not is_list(Key)) of
        true -> nil;
        false ->
            N = al_len(Key),
            Off = case ((N > 0) andalso (al_at(Key, 0) =:= 63)) of
                true -> 1;
                false -> 0
            end,
            case (N >= al_wrap((Off + 7))) of
                true ->
                    case (al_at(Key, Off) =:= 108) of
                        true ->
                            case (al_at(Key, al_wrap((Off + 1))) =:= 46) of
                                true ->
                                    case case (al_at(Key, al_wrap((Off + 2))) =:= 108) of
                                        true ->
                                            case (al_at(Key, al_wrap((Off + 3))) =:= 111) of
                                                true ->
                                                    case (al_at(Key, al_wrap((Off + 4))) =:= 97) of
                                                        true ->
                                                            case (al_at(Key, al_wrap((Off + 5))) =:= 100) of
                                                                true ->
                                                                    begin
                                                                        C6 = al_at(Key, al_wrap((Off + 6))),
                                                                        ((C6 =:= 58) orelse
                                                                            ((C6 =:= 120) andalso (N >= al_wrap((Off + 8))) andalso (al_at(Key, al_wrap((Off + 7))) =:= 58)))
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
                                            ((N >= al_wrap((Off + 10))) andalso
                                                (al_at(Key, al_wrap((Off + 2))) =:= 116) andalso
                                                (al_at(Key, al_wrap((Off + 3))) =:= 99) andalso
                                                (al_at(Key, al_wrap((Off + 4))) =:= 46) andalso
                                                (al_at(Key, al_wrap((Off + 5))) =:= 108) andalso
                                                (al_at(Key, al_wrap((Off + 6))) =:= 111) andalso
                                                (al_at(Key, al_wrap((Off + 7))) =:= 97) andalso
                                                (al_at(Key, al_wrap((Off + 8))) =:= 100) andalso
                                                (al_at(Key, al_wrap((Off + 9))) =:= 58))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when a stored pmap entry's dst type is safe to live across a call-level barrier without triggering
%% AIR MIR rule R1 (raw unboxed values in callee-saved GC-root registers at a call). `val`-typed entries
%% are GC-rooted; `b1`-typed predicate results are never placed in GC-root registers. Raw `i64`/`f64`/`ptr`
%% dst types are rejected: extending their SSA live range across a call would be the R1 violation itself.
xa_air_opt_gvn_entry_safe_across_call_p(Ent) ->
    case (is_list(Ent) andalso Ent =/= []) of
        true ->
            case al_pairp(al_cdr(Ent)) of
                true ->
                    begin
                        Ty = al_nth(1, Ent),
                        ((Ty =:= "val") orelse (Ty =:= "b1"))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Iterator rebuilding a pmap on a GVN barrier, keeping only entries whose key is not memory-dependent and
%% whose stored dst type is safe to keep live across a call (`val`/`b1`). Raw `i64`/`f64`/`ptr` dst types
%% are dropped: extending their SSA live range across a safepoint would trigger AIR MIR rule R1.
xa_air_opt_gvn_filter_keys(Keys, Src, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            K = al_car(Keys),
            H = xa_sb_get(K, Src),
            Ent = case (H =:= nil orelse H =:= []) of
                true -> nil;
                false -> al_cdr(H)
            end,
            Keep = case (not (Ent =:= nil orelse Ent =:= [])) of
                true ->
                    case al_truthy(xa_air_opt_gvn_barrier_safe_key_p(K)) of
                        true ->
                            xa_air_opt_gvn_entry_safe_across_call_p(Ent);
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_opt_gvn_filter_keys(
                al_cdr(Keys),
                Src,
                case al_truthy(Keep) of
                    true -> xa_air_opt_pmap_put(Acc, K, Ent);
                    false -> Acc
                end
            )
    end.

%% Replaces the full wipe on a call/safepoint GVN barrier: keeps call-safe pure `val`/`b1` keys (R1-safe).
xa_air_opt_gvn_filter_pure(Pm) ->
    case (al_len(al_at(Pm, 0)) =:= 0) of
        true -> Pm;
        false -> xa_air_opt_gvn_av_of(xa_air_opt_gvn_av_safe(Pm))
    end.

%% GVN availability state: a persistent-LCA scalar map whose slot 3 carries the pmap of its barrier-safe entries
%% (xa-air-opt-gvn-safe-p), kept in step on every insert and join so a barrier swaps to it in O(1).
xa_air_opt_gvn_av_of(Spm) ->
    al_vec([al_at(Spm, 0), al_at(Spm, 1), al_at(Spm, 2), Spm]).

%% The empty GVN availability state.
xa_air_opt_gvn_av_empty() ->
    xa_air_opt_gvn_av_of(xa_air_opt_pmap_empty()).

%% True when entry `ent` under `key` survives a GVN barrier (the same test as xa-air-opt-gvn-filter-keys).
xa_air_opt_gvn_safe_p(Key, Ent) ->
    case (not (Ent =:= nil orelse Ent =:= [])) of
        true ->
            case al_truthy(xa_air_opt_gvn_barrier_safe_key_p(Key)) of
                true ->
                    xa_air_opt_gvn_entry_safe_across_call_p(Ent);
                false -> nil
            end;
        false -> nil
    end.

%% True when a GVN key may survive a barrier: not memory-dependent (xa-air-opt-gvn-key-mem-p) and not an arithmetic
%% key (`#` prefix), whose operands may be raw pointer bits that a moving GC invalidates.
xa_air_opt_gvn_barrier_safe_key_p(Key) ->
    ((not al_truthy(xa_air_opt_gvn_key_mem_p(Key))) andalso
        (not al_truthy(xa_air_opt_gvn_arith_key_p(Key)))).

%% True for an arithmetic GVN key (xa-air-opt-gvn-arith-key), which its `#` prefix marks.
xa_air_opt_gvn_arith_key_p(Key) ->
    (is_list(Key) andalso (al_len(Key) > 0) andalso (al_at(Key, 0) =:= 35)).

%% Barrier-safe pmap of a GVN state (rebuilt by filtering when the state lacks slot 3).
xa_air_opt_gvn_av_safe(Av) ->
    M = al_at(Av, 0),
    case (al_len(Av) > 3) of
        true -> al_at(Av, 3);
        false -> case (al_len(M) =:= 0) of
            true -> Av;
            false -> xa_air_opt_gvn_filter_keys(maps:keys(M), M, xa_air_opt_pmap_empty())
        end
    end.

%% Adds an entry the caller proved absent to a GVN state, mirroring it into the safe pmap when it survives barriers.
xa_air_opt_gvn_av_add(Av, Key, Ent) ->
    F = xa_air_opt_pmap_add(Av, Key, Ent),
    S = xa_air_opt_gvn_av_safe(Av),
    al_vec([
        al_at(F, 0),
        al_at(F, 1),
        al_at(F, 2),
        case (not al_truthy(xa_air_opt_gvn_safe_p(Key, Ent))) of
            true -> S;
            false -> case (al_at(S, 0) =:= al_at(Av, 0)) of
                true -> F;
                false -> xa_air_opt_pmap_add(S, Key, Ent)
            end
        end
    ]).

%% Inserts an entry into a GVN state only when its key is absent.
xa_air_opt_gvn_av_put(Av, Key, Ent) ->
    case maps:is_key(Key, al_at(Av, 0)) of
        true -> Av;
        false -> xa_air_opt_gvn_av_add(Av, Key, Ent)
    end.

%% Joins two GVN states: the full maps intersect as before and the safe pmaps intersect alongside (reusing `f` directly
%% whenever both inputs are already barrier-safe, cutting AIR-H and pure AIR-L join work in half).
xa_air_opt_gvn_av_inter(A1, A2) ->
    F = xa_air_opt_pmap_inter(A1, A2),
    case (F =:= A1) of
        true -> A1;
        false -> case (F =:= A2) of
            true -> A2;
            false -> case (al_at(F, 2) =:= 0) of
                true -> xa_air_opt_gvn_av_empty();
                false -> S1 = xa_air_opt_gvn_av_safe(A1),
                S2 = xa_air_opt_gvn_av_safe(A2),
                al_vec([
                    al_at(F, 0),
                    al_at(F, 1),
                    al_at(F, 2),
                    case ((al_at(S1, 0) =:= al_at(A1, 0)) andalso (al_at(S2, 0) =:= al_at(A2, 0))) of
                        true -> F;
                        false -> xa_air_opt_pmap_inter(S1, S2)
                    end
                ])
            end
        end
    end.

%% Give only the unindexed, plain i64 sandbox load a canonical key. Ordinary GVN barriers
%% invalidate it (including raw stores that may alias TC), and joins require a common definition.
xa_air_opt_gvn_sandbox_key(Args, Attrs) ->
    A = al_car(Args),
    B = al_car(al_cdr(Args)),
    case ((Attrs =:= nil orelse Attrs =:= []) andalso
        al_null(al_cdr(al_cdr(Args))) andalso
        (xa_air_v_op_tag(A) =:= 'imm-type') andalso
        (xa_air_v_op_arg1(A) =:= "i64") andalso
        (xa_air_v_op_tag(B) =:= 'imm-sym') andalso
        (xa_air_v_op_arg1(B) =:= "sandbox")) of
        true -> "l.tc.load:sandbox";
        false -> nil
    end.

%% Reuses an available definition or materializes a predicate whose outcome is known on this path. In a `cold`
%% block (`cold`) arithmetic entries (`#` keys) are neither reused nor recorded: reusing a hot-path value there would
%% stretch its live range over the hot path (often into a spill slot stored on every iteration) to save work that
%% rarely runs.
% local
% -spec xa_air_opt_gvn_insts(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_gvn_insts(Insts, I, N, Av, Cold, Subst, Tests, Acc, Chg, Hi, Valtbl, Vctx, Lb1) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Insts
                end,
                Av,
                Subst,
                Tests,
                Chg,
                Vctx,
                Lb1
            ];
        false ->
            Orig = al_at(Insts, I),
            Ins = case (al_len(Subst) =:= 0) of
                true -> Orig;
                false -> xa_air_opt_subst_inst(Orig, Subst)
            end,
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            SbLoad = ((not al_truthy(Hi)) andalso (Op =:= "l.tc.load")),
            Eligible = case SbLoad of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_opt_gvn_op_p(Op, Hi)
            end,
            Dsts = case al_truthy(Eligible) of
                true -> xa_air_inst_dsts(Ins);
                false -> nil
            end,
            One = ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))),
            Vctx1 = case ((not (Vctx =:= nil orelse Vctx =:= [])) andalso
                al_truthy(begin
                    N_1 = al_len(Op),
                    (((N_1 =:= 10) andalso (al_at(Op, 2) =:= 118)) orelse
                        ((N_1 =:= 8) andalso (al_at(Op, 2) =:= 114)) orelse
                        ((N_1 =:= 5) andalso
                            (al_at(Op, 2) =:= 97) andalso
                            (al_at(Op, 3) =:= 110) andalso
                            (al_len(al_nth(1, Vctx)) > 0)))
                end)) of
                true ->
                    Ds = case al_truthy(Eligible) of
                        true -> Dsts;
                        false -> xa_air_inst_dsts(Ins)
                    end,
                    case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                        true ->
                            xa_air_opt_gvn_track_vdef(
                                Op,
                                xa_air_inst_args(Ins),
                                xa_air_v_dst_name(al_car(Ds)),
                                xa_air_inst_facts(Ins),
                                Valtbl,
                                Vctx
                            );
                        false -> Vctx
                    end;
                false -> Vctx
            end,
            AvM = al_at(Av, 0),
            AvNonempty = (al_len(AvM) > 0),
            Facts = case al_truthy(One) of
                true -> xa_air_inst_facts(Ins);
                false -> nil
            end,
            Attrs = case (al_truthy(One) orelse al_truthy(AvNonempty)) of
                true -> xa_air_inst_attrs(Ins);
                false -> nil
            end,
            Iargs = case al_truthy(One) of
                true -> xa_air_inst_args(Ins);
                false -> nil
            end,
            Key0 = case (al_truthy(One) andalso
                ((Facts =:= nil orelse Facts =:= []) orelse
                    (not (al_truthy(xa_air_opt_tags_has_p(Facts, "unique")) orelse
                        al_truthy(xa_air_opt_tags_has_p(Facts, "young"))))) andalso
                (not al_truthy(xa_air_opt_gvn_special_attrs_p(Attrs)))) of
                true ->
                    case al_truthy(SbLoad) of
                        true -> xa_air_opt_gvn_sandbox_key(Iargs, Attrs);
                        false -> case ((Vctx1 =:= nil orelse Vctx1 =:= []) orelse (al_len(al_nth(0, Vctx1)) =:= 0)) of
                            true -> xa_air_opt_gvn_key(Op, Iargs, Attrs, Hi, Valtbl);
                            false -> xa_air_opt_gvn_key_ref(Op, Iargs, Attrs, Hi, Valtbl, al_nth(0, Vctx1))
                        end
                    end;
                false -> nil
            end,
            Key = case (al_truthy(Cold) andalso al_truthy(xa_air_opt_gvn_arith_key_p(Key0))) of
                true -> nil;
                false -> Key0
            end,
            SubChg = case Chg of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    (not (Orig =:= Ins))
            end,
            case (Key =:= nil orelse Key =:= []) of
                true ->
                    Next = case (not al_truthy(AvNonempty)) of
                        true -> Av;
                        false -> case (Op =:= "h.arena.exit") of
                            true -> xa_air_opt_gvn_av_empty();
                            false -> case ((not al_truthy(Hi)) andalso
                                (Attrs =:= nil orelse Attrs =:= []) andalso
                                ((Op =:= "l.store") orelse (Op =:= "l.storex"))) of
                                true -> xa_air_opt_gvn_filter_store(Av, Op, xa_air_inst_args(Ins), Valtbl);
                                false -> case al_truthy(xa_air_opt_gvn_barrier_p(Op, Attrs)) of
                                    true -> xa_air_opt_gvn_on_barrier(Op, Attrs, Av, Vctx1, Valtbl);
                                    false -> Av
                                end
                            end
                        end
                    end,
                    Nacc = case al_truthy(Chg) of
                        true -> al_cons(Ins, Acc);
                        false -> case al_truthy(SubChg) of
                            true -> al_cons(Ins, xa_air_opt_gvn_prefix(Insts, 0, I, nil));
                            false -> nil
                        end
                    end,
                    xa_air_opt_gvn_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Next,
                        Cold,
                        Subst,
                        Tests,
                        Nacc,
                        SubChg,
                        Hi,
                        Valtbl,
                        Vctx1,
                        xa_air_opt_gvn_lb1_next(Op, Attrs, Lb1)
                    );
                false ->
                    Dst = al_car(Dsts),
                    Name = xa_air_v_dst_name(Dst),
                    Hit = case al_truthy(AvNonempty) of
                        true -> maps:get(Key, AvM, nil);
                        false -> nil
                    end,
                    Pred = case al_truthy(Hi) of
                        true ->
                            case (Op =:= "h.is") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (Op =:= "h.null?") of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            xa_air_opt_h_fix2_cmp_p(Op)
                                    end
                            end;
                        false -> xa_air_opt_l_cmp_op_p(Op)
                    end,
                    Vinfo = case ((not (Vctx1 =:= nil orelse Vctx1 =:= [])) andalso
                        al_truthy(Pred) andalso
                        (Attrs =:= nil orelse Attrs =:= []) andalso
                        (al_len(Op) =:= 4) andalso
                        al_truthy(begin
                            C2 = al_at(Op, 2),
                            ((C2 =:= 101) orelse (C2 =:= 110))
                        end) andalso
                        ((al_len(al_nth(1, Vctx1)) > 0) orelse (al_len(al_nth(2, Vctx1)) > 0))) of
                        true -> xa_air_opt_gvn_vpred_info(Op, Iargs, Attrs, Vctx1);
                        false -> nil
                    end,
                    Known0 = case (al_truthy(Pred) andalso al_truthy(AvNonempty)) of
                        true -> al_nth(3, maps:get(("?" ++ Key), AvM, nil));
                        false -> nil
                    end,
                    Known = case ((Known0 =:= nil orelse Known0 =:= []) andalso
                        (not (Vinfo =:= nil orelse Vinfo =:= [])) andalso
                        al_truthy(AvNonempty)) of
                        true -> xa_air_opt_gvn_vpred_lookup(Vinfo, AvM);
                        false -> Known0
                    end,
                    case ((not (Known =:= nil orelse Known =:= [])) andalso
                        (al_truthy(Hi) orelse al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(Dst), "b1")))) of
                        true -> Src = xa_air_inst_src(Ins),
                        Truth = (Known =:= '$alien:sym:true'),
                        Prefix = case al_truthy(Chg) of
                            true -> Acc;
                            false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                        end,
                        xa_air_opt_gvn_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Av,
                            Cold,
                            Subst,
                            al_put(Tests, Name, Known),
                            al_cons(case al_truthy(Hi) of
                                true -> xa_air_opt_h_b1_fold_inst(Dsts, Src, Attrs, Truth);
                                false -> xa_air_opt_l_b1_fold_inst(Dsts, Src, Attrs, Truth)
                            end, Prefix),
                            true,
                            Hi,
                            Valtbl,
                            Vctx1,
                            Lb1
                        );
                        false -> case ((is_list(Hit) andalso Hit =/= []) andalso
                            al_truthy(xa_air_type_eq_p(xa_air_v_dst_type(Dst), al_nth(1, Hit))) andalso
                            (al_truthy(Hi) orelse (not al_truthy(Pred)) orelse maps:is_key(al_car(Hit), Lb1)) andalso
                            ((Facts =:= nil orelse Facts =:= []) orelse (Facts =:= al_nth(2, Hit)))) of
                            true -> xa_air_opt_gvn_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Av,
                                Cold,
                                al_put(Subst, Name, [var, al_car(Hit)]),
                                Tests,
                                case al_truthy(Chg) of
                                    true -> Acc;
                                    false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                                end,
                                true,
                                Hi,
                                Valtbl,
                                Vctx1,
                                Lb1
                            );
                            false -> Nacc_1 = case al_truthy(Chg) of
                                true -> al_cons(Ins, Acc);
                                false -> case al_truthy(SubChg) of
                                    true -> al_cons(Ins, xa_air_opt_gvn_prefix(Insts, 0, I, nil));
                                    false -> nil
                                end
                            end,
                            Vctx2 = case (Vinfo =:= nil orelse Vinfo =:= []) of
                                true -> Vctx1;
                                false -> [al_nth(0, Vctx1), al_nth(1, Vctx1), al_nth(2, Vctx1), al_put(al_nth(3, Vctx1), Name, Vinfo)]
                            end,
                            xa_air_opt_gvn_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                case (Hit =:= nil orelse Hit =:= []) of
                                    true -> xa_air_opt_gvn_av_add(Av, Key, xa_air_opt_gvn_def(Dst, Facts));
                                    false -> Av
                                end,
                                Cold,
                                Subst,
                                case al_truthy(Pred) of
                                    true -> al_put(Tests, Name, Key);
                                    false -> Tests
                                end,
                                Nacc_1,
                                SubChg,
                                Hi,
                                Valtbl,
                                Vctx2,
                                case ((not al_truthy(Hi)) andalso al_truthy(Pred)) of
                                    true -> al_put(Lb1, Name, true);
                                    false -> Lb1
                                end
                            )
                        end
                    end
            end
    end.

%% Applies branch outcome (and logical complement for proven-fixnum AIR-H comparisons) on just the corresponding edge.
xa_air_opt_gvn_in_edge(State, Bname) ->
    Av = al_car(State),
    Br = al_cdr(State),
    case ((not (is_list(Br) andalso Br =/= [])) orelse (al_car(Br) =:= only)) of
        true -> Av;
        false ->
            Key = al_nth(0, Br),
            Truth = case (Bname =:= al_nth(1, Br)) of
                true -> '$alien:sym:true';
                false -> case (Bname =:= al_nth(2, Br)) of
                    true -> '$alien:sym:false';
                    false -> nil
                end
            end,
            case (Truth =:= nil orelse Truth =:= []) of
                true -> Av;
                false ->
                    Def = maps:get(Key, al_at(Av, 0), nil),
                    Av1 = xa_air_opt_gvn_av_put(Av, ("?" ++ Key), [al_car(Def), al_nth(1, Def), al_nth(2, Def), Truth]),
                    Nkey = xa_air_opt_gvn_neg_key(Key),
                    Av2 = case (Nkey =:= nil orelse Nkey =:= []) of
                        true -> Av1;
                        false ->
                            Ndef = maps:get(Nkey, al_at(Av, 0), nil),
                            Origin = case (Ndef =:= nil orelse Ndef =:= []) of
                                true -> Def;
                                false -> Ndef
                            end,
                            xa_air_opt_gvn_av_put(
                                Av1,
                                ("?" ++ Nkey),
                                [
                                    al_car(Origin),
                                    al_nth(1, Origin),
                                    al_nth(2, Origin),
                                    case (Truth =:= '$alien:sym:true') of
                                        true -> '$alien:sym:false';
                                        false -> '$alien:sym:true'
                                    end
                                ]
                            )
                    end,
                    case al_pairp(al_cdr(al_cdr(al_cdr(Br)))) of
                        true -> xa_air_opt_gvn_vpred_edge(Av2, al_nth(3, Br), (Truth =:= '$alien:sym:true'));
                        false -> Av2
                    end
            end
    end.

%% Fast GVN join with dead-edge skipping enabled only after a branch fold (`has-dead-p`).
% local
xa_air_opt_gvn_in_opt(Preds, ExitM, Bname, HasDeadP) ->
    case (not (is_list(Preds) andalso Preds =/= [])) of
        true -> xa_air_opt_gvn_av_empty();
        false ->
            State = maps:get(al_car(Preds), ExitM, nil),
            case (State =:= nil orelse State =:= []) of
                true -> xa_air_opt_gvn_av_empty();
                false -> case al_null(al_cdr(Preds)) of
                    true -> case al_null(al_cdr(State)) of
                        true -> al_car(State);
                        false -> case (al_truthy(HasDeadP) andalso al_truthy(xa_air_opt_gvn_edge_dead_p(State, Bname))) of
                            true -> dead;
                            false -> xa_air_opt_gvn_in_edge(State, Bname)
                        end
                    end;
                    false -> case al_truthy(HasDeadP) of
                        true -> xa_air_opt_gvn_in_multi(Preds, ExitM, Bname);
                        false -> case ((not al_pairp(al_cdr(State))) andalso (al_at(al_car(State), 2) =:= 0)) of
                            true -> xa_air_opt_gvn_av_empty();
                            false -> case (not al_truthy(xa_air_opt_gvn_preds_ok_p(al_cdr(Preds), ExitM))) of
                                true -> xa_air_opt_gvn_av_empty();
                                false -> xa_air_opt_gvn_in_rest(al_cdr(Preds), ExitM, Bname, xa_air_opt_gvn_in_edge(State, Bname))
                            end
                        end
                    end
                end
            end
    end.

%% Starts handler or loop-entry paths without facts not proven on each incoming edge; skips dead edges folded away in RPO.
xa_air_opt_gvn_in(Preds, ExitM, Bname) ->
    xa_air_opt_gvn_in_opt(Preds, ExitM, Bname, true).

%% Describes a branch only if its defining test is still available after walking the block.
xa_air_opt_gvn_branch(Term, Av, Tests) ->
    case ((not (Term =:= nil orelse Term =:= [])) andalso
        (al_str(xa_air_term_op(Term)) =:= "br") andalso
        (al_len(al_at(Av, 0)) > 0)) of
        true ->
            Args = xa_air_term_args(Term),
            C = al_car(Args),
            Name = case (xa_air_v_op_tag(C) =:= var) of
                true -> xa_air_v_op_arg1(C);
                false -> nil
            end,
            Key = case (Name =:= nil orelse Name =:= []) of
                true -> nil;
                false -> maps:get(Name, Tests, nil)
            end,
            Tn = xa_air_v_op_arg1(al_nth(1, Args)),
            Fn = xa_air_v_op_arg1(al_nth(2, Args)),
            case (is_list(Key) andalso
                (not (Tn =:= Fn)) andalso
                (al_car(maps:get(Key, al_at(Av, 0), nil)) =:= Name)) of
                true -> [Key, Tn, Fn];
                false -> nil
            end;
        false -> nil
    end.

%% Folds a branch using its known predicate or collapses two identical edges.
xa_air_opt_gvn_term(Term, Av, Tests) ->
    case ((not (Term =:= nil orelse Term =:= [])) andalso (al_str(xa_air_term_op(Term)) =:= "br")) of
        true ->
            Args = xa_air_term_args(Term),
            C = al_car(Args),
            Name = case (xa_air_v_op_tag(C) =:= var) of
                true -> xa_air_v_op_arg1(C);
                false -> nil
            end,
            Key = case (Name =:= nil orelse Name =:= []) of
                true -> nil;
                false -> maps:get(Name, Tests, nil)
            end,
            AvM = al_at(Av, 0),
            Edge = case (is_list(Key) andalso (al_len(AvM) > 0)) of
                true -> maps:get(("?" ++ Key), AvM, nil);
                false -> nil
            end,
            Truth = case is_list(Key) of
                true ->
                    case (Name =:= al_car(Edge)) of
                        true -> al_nth(3, Edge);
                        false -> nil
                    end;
                false -> Key
            end,
            A = al_nth(1, Args),
            B = al_nth(2, Args),
            case ((Truth =:= '$alien:sym:true') orelse (A =:= B)) of
                true -> xa_air_mk_term("jump", [A], xa_air_term_src(Term), xa_air_term_attrs(Term));
                false -> case (Truth =:= '$alien:sym:false') of
                    true -> xa_air_mk_term("jump", [B], xa_air_term_src(Term), xa_air_term_attrs(Term));
                    false -> Term
                end
            end;
        false -> Term
    end.

%% True when a terminator names no successor block (`ret`, `trap`, tail calls): its block's exit state is never read.
xa_air_opt_gvn_no_succ_p(Term) ->
    case (Term =:= nil orelse Term =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_opt_gvn_no_blkref_p(xa_air_term_args(Term))
    end.

%% True when no operand is a `blk-ref` or `sw-arm` CFG edge.
xa_air_opt_gvn_no_blkref_p(Args) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false -> case (al_pairp(al_car(Args)) andalso
            ((al_car(al_car(Args)) =:= 'blk-ref') orelse (al_car(al_car(Args)) =:= 'sw-arm'))) of
            true -> nil;
            false -> xa_air_opt_gvn_no_blkref_p(al_cdr(Args))
        end
    end.

%% Visits reachable blocks in RPO, keeping separate availability, copy, and predicate tables. An instruction-free
%% terminal (a shared trap or bare `ret`) cannot introduce a normal or exceptional successor. Rewrite any operands but
%% skip its potentially quadratic predecessor intersection, instruction walk, and unused exit-state insertion.
% local
% !unique: Edits: !map
% -spec xa_air_opt_gvn_rpo_opt(any(), list(), any(), any(), any(), any(), map(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_gvn_rpo_opt(Rpo, Blocks, PredM, ExitM, Subst, Tests, Edits, CfgChg, Hi, Valtbl, HasHnd, Vctx) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [Subst, Edits, CfgChg, ExitM, Tests];
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            Bname = xa_air_blk_name(Blk),
            Bparams = xa_air_blk_params(Blk),
            Insts = xa_air_blk_insts(Blk),
            Ni = al_len(Insts),
            Term0 = xa_air_blk_term(Blk),
            Battrs = xa_air_blk_attrs(Blk),
            case ((Ni =:= 0) andalso al_truthy(xa_air_opt_gvn_no_succ_p(Term0))) of
                true ->
                    Nt = case (al_len(Subst) =:= 0) of
                        true -> Term0;
                        false -> xa_air_opt_subst_term(Term0, Subst)
                    end,
                    xa_air_opt_gvn_rpo_opt(
                        al_cdr(Rpo),
                        Blocks,
                        PredM,
                        ExitM,
                        Subst,
                        Tests,
                        case (Nt =:= Term0) of
                            true -> Edits;
                            false -> al_put(Edits, B, xa_air_mk_blk(B, Bname, Bparams, Insts, Nt, Battrs))
                        end,
                        CfgChg,
                        Hi,
                        Valtbl,
                        HasHnd,
                        Vctx
                    );
                false ->
                    Preds = case ((B =:= 0) orelse
                        (al_truthy(HasHnd) andalso al_truthy(xa_air_opt_tags_has_p(Battrs, "handler")))) of
                        true -> nil;
                        false -> maps:get(B, PredM, nil)
                    end,
                    In = xa_air_opt_gvn_in_opt(Preds, ExitM, Bname, CfgChg),
                    case (In =:= dead) of
                        true ->
                            Ni2 = case (al_len(Subst) =:= 0) of
                                true -> Insts;
                                false -> xa_air_opt_subst_insts_if_changed(Insts, 0, Ni, Subst)
                            end,
                            Nt2 = case (al_len(Subst) =:= 0) of
                                true -> Term0;
                                false -> xa_air_opt_subst_term(Term0, Subst)
                            end,
                            xa_air_opt_gvn_rpo_opt(
                                al_cdr(Rpo),
                                Blocks,
                                PredM,
                                al_put(ExitM, B, al_cons(xa_air_opt_gvn_av_empty(), dead)),
                                Subst,
                                Tests,
                                case ((Ni2 =:= Insts) andalso (Nt2 =:= Term0)) of
                                    true -> Edits;
                                    false -> al_put(Edits, B, xa_air_mk_blk(B, Bname, Bparams, Ni2, Nt2, Battrs))
                                end,
                                CfgChg,
                                Hi,
                                Valtbl,
                                HasHnd,
                                Vctx
                            );
                        false ->
                            Ir = xa_air_opt_gvn_insts(
                                Insts,
                                0,
                                Ni,
                                In,
                                case (not al_truthy(Hi)) of true -> xa_air_opt_tags_has_p(Battrs, "cold"); false -> nil end,
                                Subst,
                                Tests,
                                nil,
                                nil,
                                Hi,
                                Valtbl,
                                Vctx,
                                #{}
                            ),
                            Av = al_nth(1, Ir),
                            Nsubst = al_nth(2, Ir),
                            Ntests = al_nth(3, Ir),
                            Nvctx = al_nth(5, Ir),
                            Term = case (al_len(Nsubst) =:= 0) of
                                true -> Term0;
                                false -> xa_air_opt_subst_term(Term0, Nsubst)
                            end,
                            Nterm = xa_air_opt_gvn_term(Term, Av, Ntests),
                            EdP = case al_nth(4, Ir) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    (not (Nterm =:= Term0))
                            end,
                            NoS = xa_air_opt_gvn_no_succ_p(Nterm),
                            FoldedJ = ((not al_truthy(NoS)) andalso
                                (not (Nterm =:= Term)) andalso
                                (al_str(xa_air_term_op(Nterm)) =:= "jump")),
                            Br0 = case (al_truthy(NoS) orelse al_truthy(FoldedJ)) of
                                true -> nil;
                                false -> xa_air_opt_gvn_branch_ex(Nterm, Av, Ntests, al_nth(6, Ir))
                            end,
                            Br1 = case al_truthy(FoldedJ) of
                                true -> al_cons(only, xa_air_v_op_arg1(al_car(xa_air_term_args(Nterm))));
                                false -> case ((Br0 =:= nil orelse Br0 =:= []) orelse
                                    (Nvctx =:= nil orelse Nvctx =:= []) orelse
                                    (al_len(al_nth(3, Nvctx)) =:= 0)) of
                                    true -> Br0;
                                    false -> Vi = maps:get(xa_air_v_op_arg1(al_car(xa_air_term_args(Nterm))), al_nth(3, Nvctx), nil),
                                    case (Vi =:= nil orelse Vi =:= []) of
                                        true -> Br0;
                                        false -> [al_nth(0, Br0), al_nth(1, Br0), al_nth(2, Br0), Vi]
                                    end
                                end
                            end,
                            xa_air_opt_gvn_rpo_opt(
                                al_cdr(Rpo),
                                Blocks,
                                PredM,
                                case al_truthy(NoS) of
                                    true -> ExitM;
                                    false -> al_put(ExitM, B, al_cons(Av, Br1))
                                end,
                                Nsubst,
                                Ntests,
                                case al_truthy(EdP) of
                                    true -> al_put(Edits, B, xa_air_mk_blk(B, Bname, Bparams, al_nth(0, Ir), Nterm, Battrs));
                                    false -> Edits
                                end,
                                case CfgChg of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        (not (Nterm =:= Term))
                                end,
                                Hi,
                                Valtbl,
                                HasHnd,
                                Nvctx
                            )
                    end
            end
    end.

%% Compatibility wrapper running GVN RPO walk with handler checks enabled.
xa_air_opt_gvn_rpo(Rpo, Blocks, PredM, ExitM, Subst, Tests, Edits, CfgChg, Hi, Valtbl) ->
    xa_air_opt_gvn_rpo_opt(
        Rpo,
        Blocks,
        PredM,
        ExitM,
        Subst,
        Tests,
        case (al_len(Edits) =:= 0) of
            true -> #{};
            false -> xa_air_copy_to_umap(maps:keys(Edits), Edits, #{})
        end,
        CfgChg,
        Hi,
        Valtbl,
        true,
        case al_truthy(Hi) of
            true -> nil;
            false -> [#{}, #{}, #{}, #{}]
        end
    ).

%% In-place `!map` predecessor-edge builder for `xa-air-opt-gvn-preds-opt`; returns `nil` on `h.case`.
% local
% !unique: Preds: !map
% -spec xa_air_opt_gvn_preds_u(any(), list(), any(), any(), integer(), any(), any(), integer(), integer(), any(), map()) -> any().
xa_air_opt_gvn_preds_u(Rpo, Blocks, Blkidx, ScanInstsP, B, Targs, Insts, I, Ni, AbArgs, Preds) ->
    case (is_list(Targs) andalso Targs =/= []) of
        true -> A = al_car(Targs),
        Tag = case (is_list(A) andalso A =/= []) of
            true -> al_car(A);
            false -> nil
        end,
        S = case (Tag =:= 'blk-ref') of
            true -> maps:get(al_nth(1, A), Blkidx, nil);
            false -> case (Tag =:= 'sw-arm') of
                true -> Bref = al_nth(2, A),
                case ((is_list(Bref) andalso Bref =/= []) andalso (al_car(Bref) =:= 'blk-ref')) of
                    true -> maps:get(al_nth(1, Bref), Blkidx, nil);
                    false -> nil
                end;
                false -> nil
            end
        end,
        Prev = case (S =:= nil orelse S =:= []) of
            true -> nil;
            false -> maps:get(S, Preds, nil)
        end,
        Skip = ((S =:= nil orelse S =:= []) orelse
            (Prev =:= handler) orelse
            ((is_list(Prev) andalso Prev =/= []) andalso (al_car(Prev) =:= B))),
        xa_air_opt_gvn_preds_u(
            Rpo,
            Blocks,
            Blkidx,
            ScanInstsP,
            B,
            al_cdr(Targs),
            Insts,
            I,
            Ni,
            nil,
            case al_truthy(Skip) of
                true -> Preds;
                false -> al_put(Preds, S, al_cons(B, Prev))
            end
        );
        false -> case (is_list(AbArgs) andalso AbArgs =/= []) of
            true -> A_1 = al_car(AbArgs),
            Ref = case (xa_air_v_op_tag(A_1) =:= 'sw-arm') of
                true -> al_nth(2, A_1);
                false -> A_1
            end,
            S_1 = case (xa_air_v_op_tag(Ref) =:= 'blk-ref') of
                true -> maps:get(al_nth(1, Ref), Blkidx, nil);
                false -> nil
            end,
            xa_air_opt_gvn_preds_u(
                Rpo,
                Blocks,
                Blkidx,
                ScanInstsP,
                B,
                nil,
                Insts,
                I,
                Ni,
                al_cdr(AbArgs),
                case (S_1 =:= nil orelse S_1 =:= []) of
                    true -> Preds;
                    false -> al_put(Preds, S_1, handler)
                end
            );
            false -> case (I < Ni) of
                true -> Ins = al_at(Insts, I),
                Op = xa_air_inst_op(Ins),
                case ((Op =:= "h.case") orelse (Op =:= 'h.case')) of
                    true -> nil;
                    false -> case ((Op =:= "h.catch.enter") orelse (Op =:= 'h.catch.enter')) of
                        true -> xa_air_opt_gvn_preds_u(
                            Rpo,
                            Blocks,
                            Blkidx,
                            ScanInstsP,
                            B,
                            nil,
                            Insts,
                            al_wrap((I + 1)),
                            Ni,
                            xa_air_inst_args(Ins),
                            Preds
                        );
                        false -> xa_air_opt_gvn_preds_u(
                            Rpo,
                            Blocks,
                            Blkidx,
                            ScanInstsP,
                            B,
                            nil,
                            Insts,
                            al_wrap((I + 1)),
                            Ni,
                            nil,
                            Preds
                        )
                    end
                end;
                false -> case (Rpo =:= nil orelse Rpo =:= []) of
                    true -> Preds;
                    false -> Nb = al_car(Rpo),
                    Blk = al_at(Blocks, Nb),
                    Term = xa_air_blk_term(Blk),
                    Is = case al_truthy(ScanInstsP) of
                        true -> xa_air_blk_insts(Blk);
                        false -> nil
                    end,
                    xa_air_opt_gvn_preds_u(
                        al_cdr(Rpo),
                        Blocks,
                        Blkidx,
                        ScanInstsP,
                        Nb,
                        case (Term =:= nil orelse Term =:= []) of
                            true -> nil;
                            false -> xa_air_term_args(Term)
                        end,
                        Is,
                        0,
                        case (Is =:= nil orelse Is =:= []) of
                            true -> 0;
                            false -> al_len(Is)
                        end,
                        nil,
                        Preds
                    )
                end
            end
        end
    end.

%% Builds predecessor lists from reachable blocks, skipping instruction scans when no handler/h.case is possible.
xa_air_opt_gvn_preds_opt(Rpo, Blocks, Blkidx, Preds, ScanInstsP) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> nil;
        false ->
            xa_air_opt_gvn_preds_u(
                Rpo,
                Blocks,
                Blkidx,
                ScanInstsP,
                0,
                nil,
                nil,
                0,
                0,
                nil,
                case (al_len(Preds) =:= 0) of
                    true -> #{};
                    false -> xa_air_copy_to_umap(maps:keys(Preds), Preds, #{})
                end
            )
    end.

%% Runs availability-driven GVN and branch folding; tracks `h.refine` / `vtag` predicates only when `vtrack-p` is true.
% local
xa_air_opt_gvn_opt_aux_v(Blocks, Blkidx, RrOpt, Hi, Valtbl, HasHnd, ScanBodyP, VtrackP) ->
    Nb = al_len(Blocks),
    case (not al_truthy(xa_air_opt_gvn_cands_blks_p(Blocks, 0, Nb, 0, Hi))) of
        true -> [Blocks, nil, nil, RrOpt, nil];
        false -> case ((Nb =:= 1) andalso
            (not al_truthy(Hi)) andalso
            (not al_truthy(HasHnd)) andalso
            (not al_truthy(ScanBodyP)) andalso
            al_truthy(xa_air_opt_gvn_no_succ_p(xa_air_blk_term(al_at(Blocks, 0))))) of
            true -> Blk = al_at(Blocks, 0),
            Insts = xa_air_blk_insts(Blk),
            Term0 = xa_air_blk_term(Blk),
            Battrs = xa_air_blk_attrs(Blk),
            Ir = xa_air_opt_gvn_insts(
                Insts,
                0,
                al_len(Insts),
                xa_air_opt_gvn_av_empty(),
                xa_air_opt_tags_has_p(Battrs, "cold"),
                #{},
                #{},
                nil,
                nil,
                nil,
                Valtbl,
                case al_truthy(VtrackP) of
                    true -> [#{}, #{}, #{}, #{}];
                    false -> nil
                end,
                #{}
            ),
            Nsubst = al_nth(2, Ir),
            Term = case (al_len(Nsubst) =:= 0) of
                true -> Term0;
                false -> xa_air_opt_subst_term(Term0, Nsubst)
            end,
            case (al_truthy(al_nth(4, Ir)) orelse (not (Term =:= Term0))) of
                true ->
                    [
                        al_vec([xa_air_mk_blk(0, xa_air_blk_name(Blk), xa_air_blk_params(Blk), al_nth(0, Ir), Term, Battrs)]),
                        true,
                        nil,
                        RrOpt,
                        nil
                    ];
                false -> [Blocks, nil, nil, RrOpt, nil]
            end;
            false -> RrIn = case (RrOpt =:= nil orelse RrOpt =:= []) of
                true -> xa_air_opt_blks_rpo_opt(Blocks, Blkidx, HasHnd);
                false -> RrOpt
            end,
            Rpo = al_car(RrIn),
            PredM = xa_air_opt_gvn_preds_opt(
                Rpo,
                Blocks,
                Blkidx,
                #{},
                case Hi of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case HasHnd of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> ScanBodyP end
                end
            ),
            case (PredM =:= nil orelse PredM =:= []) of
                true -> [Blocks, nil, nil, RrIn, nil];
                false ->
                    Rr = xa_air_opt_gvn_rpo_opt(
                        Rpo,
                        Blocks,
                        PredM,
                        #{},
                        #{},
                        #{},
                        #{},
                        nil,
                        Hi,
                        Valtbl,
                        HasHnd,
                        case al_truthy(VtrackP) of
                            true -> [#{}, #{}, #{}, #{}];
                            false -> nil
                        end
                    ),
                    Subst = al_nth(0, Rr),
                    Edits = al_nth(1, Rr),
                    Aux = [al_nth(3, Rr), al_nth(4, Rr), PredM, RrIn, al_nth(2, Rr)],
                    case (al_len(Edits) =:= 0) of
                        true -> [Blocks, nil, nil, RrIn, Aux];
                        false ->
                            Merged = xa_air_opt_h_merge_blks(Blocks, 0, Nb, Edits, nil),
                            AllVis = (xa_list_len(Rpo) =:= Nb),
                            CfgChg = al_nth(2, Rr),
                            [
                                case ((al_len(Subst) =:= 0) orelse al_truthy(AllVis)) of
                                    true -> Merged;
                                    false -> xa_air_opt_apply_subst_blks(Merged, 0, Nb, Subst, nil)
                                end,
                                true,
                                CfgChg,
                                case al_truthy(CfgChg) of
                                    true -> nil;
                                    false -> RrIn
                                end,
                                Aux
                            ]
                    end
            end
        end
    end.

%% Runs availability-driven GVN and branch folding with precomputed has-hnd and scan-body-p; returns (blocks changed
%% cfg-changed rpo-pair aux), preserving any RPO rebuilt here when edges did not change.
xa_air_opt_gvn_opt_aux(Blocks, Blkidx, RrOpt, Hi, Valtbl, HasHnd, ScanBodyP) ->
    xa_air_opt_gvn_opt_aux_v(Blocks, Blkidx, RrOpt, Hi, Valtbl, HasHnd, ScanBodyP, (not al_truthy(Hi))).

%% Runs availability-driven GVN and branch folding with precomputed has-hnd and scan-body-p;
%% returns (blocks changed cfg-changed rpo-pair) preserving any RPO rebuilt here when edges did not change.
xa_air_opt_gvn_opt(Blocks, Blkidx, RrOpt, Hi, Valtbl, HasHnd, ScanBodyP) ->
    R = xa_air_opt_gvn_opt_aux(Blocks, Blkidx, RrOpt, Hi, Valtbl, HasHnd, ScanBodyP),
    [al_nth(0, R), al_nth(1, R), al_nth(2, R), al_nth(3, R)].

%% Jump threading over GVN facts (AIR-H and AIR-L)
%% A join instruction can be bypassed only when it is pure and non-trapping: zero effects, zero op flags (rejecting
%% loads, stores, volatiles, fences, calls, traps, and divs), not `l.load.imm`, not protected, no explicit effects.
xa_air_opt_jt_pure_insts_p(Insts, I, N, Hi) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Attrs = xa_air_inst_attrs(Ins),
            Info = xa_air_op_info(Op),
            case ((not (Info =:= nil orelse Info =:= [])) andalso
                (not (Op =:= "l.load.imm")) andalso
                (al_truthy(Hi) orelse ((al_nth(0, Info) =:= "l") andalso al_null(xa_air_inst_facts(Ins)))) andalso
                (((al_nth(4, Info) =:= 0) andalso (al_nth(5, Info) =:= 0)) orelse
                    (al_truthy(Hi) andalso
                        al_truthy(xa_air_opt_h_fix2_cmp_p(Op)) andalso
                        al_truthy(xa_air_opt_h_both_fix_attrs_p(Attrs)))) andalso
                (not al_truthy(xa_air_opt_protected_op_p(Op))) andalso
                (not al_truthy(xa_air_opt_gvn_special_attrs_p(Attrs)))) of
                true -> xa_air_opt_jt_pure_insts_p(Insts, al_wrap((I + 1)), N, Hi);
                false -> nil
            end
    end.

%% Returns (cond-name t-ref f-ref) when a block is a bypassable two-way join: not a handler or a loop header, at most
%% `lim` pure non-trapping instructions, and a `br` on a var between two distinct blk-refs not naming the block itself.
% -spec xa_air_opt_jt_cand(any(), integer(), any()) -> any().
xa_air_opt_jt_cand(Blk, Lim, Hi) ->
    Term = xa_air_blk_term(Blk),
    Insts = xa_air_blk_insts(Blk),
    Battrs = xa_air_blk_attrs(Blk),
    Bname = xa_air_blk_name(Blk),
    case ((not (Term =:= nil orelse Term =:= [])) andalso
        (al_str(xa_air_term_op(Term)) =:= "br") andalso
        (al_len(Insts) =< Lim) andalso
        (not al_truthy(xa_air_opt_tags_has_p(Battrs, "handler"))) andalso
        (not al_truthy(xa_air_opt_tags_has_p(Battrs, "loop-header")))) of
        true ->
            Targs = xa_air_term_args(Term),
            C = al_nth(0, Targs),
            Tr = al_nth(1, Targs),
            Fr = al_nth(2, Targs),
            case ((xa_air_v_op_tag(C) =:= var) andalso
                (xa_air_v_op_tag(Tr) =:= 'blk-ref') andalso
                (xa_air_v_op_tag(Fr) =:= 'blk-ref') andalso
                (not (xa_air_v_op_arg1(Tr) =:= xa_air_v_op_arg1(Fr))) andalso
                (not (xa_air_v_op_arg1(Tr) =:= Bname)) andalso
                (not (xa_air_v_op_arg1(Fr) =:= Bname)) andalso
                al_truthy(xa_air_opt_jt_pure_insts_p(Insts, 0, al_len(Insts), Hi))) of
                true -> [xa_air_v_op_arg1(C), Tr, Fr];
                false -> nil
            end;
        false -> nil
    end.

%% Lists non-entry candidate joins: up to eight pure instructions at AIR-H, or up to four pure instructions at AIR-L.
%% Reject CFG backedges even without a loop-header attr: incoming args and GVN facts can refer to a prior
%% execution of the join, but the edge evaluator keys both executions by the same SSA names.
xa_air_opt_jt_find_cands(Blocks, B, Nb, PredM, RpoNum, Hi, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Blk = al_at(Blocks, B),
            Lim = case al_truthy(Hi) of
                true -> 8;
                false -> 4
            end,
            Ps = case ((B > 0) andalso (al_len(xa_air_blk_insts(Blk)) =< Lim)) of
                true -> maps:get(B, PredM, nil);
                false -> nil
            end,
            Cand = case ((is_list(Ps) andalso Ps =/= []) andalso
                al_pairp(al_cdr(Ps)) andalso
                (not al_truthy(xa_air_opt_h_has_backedge_p(Ps, xa_air_opt_rn_get(RpoNum, B), RpoNum)))) of
                true -> xa_air_opt_jt_cand(Blk, Lim, Hi);
                false -> nil
            end,
            xa_air_opt_jt_find_cands(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                PredM,
                RpoNum,
                Hi,
                case (Cand =:= nil orelse Cand =:= []) of
                    true -> Acc;
                    false -> al_cons(al_cons(B, Cand), Acc)
                end
            )
    end.

%% Low three bits (the tag) of an integer word, BigInt-safe so an out-of-range constant can never reach `fxand`.
xa_air_opt_jt_low3(N) ->
    case al_truthy(xa_air_l_fixnum_fits(N)) of
        true -> (N band 7);
        false ->
            R = al_mod(N, 8),
            case (R < 0) of
                true -> (R + 8);
                false -> R
            end
    end.

%% Value info used by threading evaluation: ('b . n) exact word bits (always fixnum-sized), ('t . k) known low-3-bit
%% tag, or nil. Reads an immediate as a raw i64 (`raw`, AIR-L ops) or as a tagged fixnum (AIR-H ops and h.const);
%% a fixnum outside +-2^57 has a tagged word beyond the fixnum range, so it yields only its tag 0.
xa_air_opt_jt_imm_info(O, Raw) ->
    Tg = xa_air_v_op_tag(O),
    case (Tg =:= 'imm-i') of
        true -> N = xa_air_v_op_arg1(O),
        case (not (is_number(N) andalso (not is_float(N)) andalso al_truthy(xa_air_l_fixnum_fits(N)))) of
            true -> nil;
            false -> case al_truthy(Raw) of
                true -> al_cons(b, N);
                false -> case ((N >= -144115188075855872) andalso (N =< 144115188075855871)) of
                    true -> al_cons(b, (N * 8));
                    false -> al_cons(true, 0)
                end
            end
        end;
        false -> case (Tg =:= 'imm-nil') of
            true -> al_cons(b, 7);
            false -> case ((Tg =:= 'imm-t') orelse (Tg =:= 'imm-sym')) of
                true -> xa_air_opt_jt_facts_info([["kind", "symbol"]]);
                false -> nil
            end
        end
    end.

%% Derives value info from a fact list (fix, tag or kind facts); a tag-7 value is exactly nil.
xa_air_opt_jt_facts_info(Flist) ->
    Tg = xa_air_opt_h_facts_known_tag(Flist),
    case (Tg =:= 7) of
        true -> al_cons(b, 7);
        false -> case (Tg >= 0) of
            true -> al_cons(true, Tg);
            false -> nil
        end
    end.

%% Value info proven by a val-producing definition: constants, pointer tagging, fixnum words, or its facts.
xa_air_opt_jt_def_info(Ins) ->
    Op0 = xa_air_inst_op(Ins),
    Op = case is_list(Op0) of
        true -> Op0;
        false -> al_str(Op0)
    end,
    Args = xa_air_inst_args(Ins),
    case ((Op =:= "h.const") andalso (is_list(Args) andalso Args =/= [])) of
        true -> Ci = xa_air_opt_jt_imm_info(al_car(Args), nil),
        case (Ci =:= nil orelse Ci =:= []) of
            true -> xa_air_opt_jt_facts_info(xa_air_inst_facts(Ins));
            false -> Ci
        end;
        false -> case ((Op =:= "l.tag") andalso
            (is_list(Args) andalso Args =/= []) andalso
            al_pairp(al_cdr(Args)) andalso
            (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i')) of
            true -> Tg = xa_air_v_op_arg1(al_nth(1, Args)),
            case (not (is_number(Tg) andalso (Tg >= 0) andalso (Tg =< 6))) of
                true -> nil;
                false -> al_cons(true, Tg)
            end;
            false -> case (Op =:= "l.fix.word") of
                true -> al_cons(true, 0);
                false -> xa_air_opt_jt_facts_info(xa_air_inst_facts(Ins))
            end
        end
    end.

%% Records value info for val block parameters carrying fix/tag/kind facts.
xa_air_opt_jt_param_info(Params, Cst) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Cst;
        false ->
            P = al_car(Params),
            Inf = case (al_str(xa_air_v_param_type(P)) =:= "val") of
                true -> xa_air_opt_jt_facts_info(xa_air_v_param_facts(P));
                false -> nil
            end,
            xa_air_opt_jt_param_info(
                al_cdr(Params),
                case (Inf =:= nil orelse Inf =:= []) of
                    true -> Cst;
                    false -> al_put(Cst, xa_air_v_param_name(P), Inf)
                end
            )
    end.

%% Records value info for every single-destination val or constant i64 definition in a block's instructions.
xa_air_opt_jt_inst_info(Insts, I, N, Cst) ->
    case (I >= N) of
        true -> Cst;
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            Dty = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                true -> al_str(xa_air_v_dst_type(al_car(Dsts)));
                false -> ""
            end,
            Inf = case (Dty =:= "val") of
                true -> xa_air_opt_jt_def_info(Ins);
                false -> case ((Dty =:= "i64") andalso
                    (al_str(xa_air_inst_op(Ins)) =:= "l.add") andalso
                    al_pairp(xa_air_inst_args(Ins)) andalso
                    al_pairp(al_cdr(xa_air_inst_args(Ins))) andalso
                    (al_nth(1, xa_air_inst_args(Ins)) =:= ['imm-i', 0])) of
                    true -> xa_air_opt_jt_imm_info(al_car(xa_air_inst_args(Ins)), true);
                    false -> nil
                end
            end,
            xa_air_opt_jt_inst_info(
                Insts,
                al_wrap((I + 1)),
                N,
                case (Inf =:= nil orelse Inf =:= []) of
                    true -> Cst;
                    false -> al_put(Cst, xa_air_v_dst_name(al_car(Dsts)), Inf)
                end
            )
    end.

%% Records value info for one block's parameters and instructions unless the block was already scanned.
xa_air_opt_jt_scan_blk(Blocks, B, Cst) ->
    case (not al_null(maps:get(B, Cst, nil))) of
        true -> Cst;
        false ->
            Blk = al_at(Blocks, B),
            C1 = xa_air_opt_jt_param_info(xa_air_blk_params(Blk), al_put(Cst, B, true)),
            Insts = xa_air_blk_insts(Blk),
            xa_air_opt_jt_inst_info(Insts, 0, al_len(Insts), C1)
    end.

%% Records value info for a list of block ids.
xa_air_opt_jt_scan_blks(Blocks, Bs, Cst) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Cst;
        false -> xa_air_opt_jt_scan_blks(Blocks, al_cdr(Bs), xa_air_opt_jt_scan_blk(Blocks, al_car(Bs), Cst))
    end.

%% Builds the name -> value-info map from candidate joins and their predecessors only (where edge constants are
%% defined), keeping the threader linear in the size of the candidate neighbourhoods for both AIR-H and AIR-L.
xa_air_opt_jt_const_scan(Cands, Blocks, PredM, Cst) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> Cst;
        false ->
            B = al_car(al_car(Cands)),
            xa_air_opt_jt_const_scan(
                al_cdr(Cands),
                Blocks,
                PredM,
                xa_air_opt_jt_scan_blks(Blocks, maps:get(B, PredM, nil), xa_air_opt_jt_scan_blk(Blocks, B, Cst))
            )
    end.

%% Resolves an operand to value info: evaluated join results first, then scanned definitions, declared facts, and
%% immediates. `cst` is (info-map . valtbl).
xa_air_opt_jt_info(O, Raw, Kap, Cst) ->
    case (xa_air_v_op_tag(O) =:= var) of
        true ->
            Nm = xa_air_v_op_arg1(O),
            K = xa_air_opt_jt_aget(Kap, Nm),
            case (not (K =:= nil orelse K =:= [])) of
                true -> K;
                false -> C = maps:get(Nm, al_car(Cst), nil),
                case (C =:= nil orelse C =:= []) of
                    true -> xa_air_opt_jt_val_facts_info(Nm, al_cdr(Cst));
                    false -> C
                end
            end;
        false -> xa_air_opt_jt_imm_info(O, Raw)
    end.

%% Value info from the declared facts of a val-typed SSA name, or nil for any other type.
xa_air_opt_jt_val_facts_info(Nm, Valtbl) ->
    E = xa_air_v_val_entry(Nm, Valtbl),
    case ((is_list(E) andalso E =/= []) andalso al_truthy(xa_air_v_type_is_p(al_nth(1, E), "val"))) of
        true -> xa_air_opt_jt_facts_info(al_nth(2, E));
        false -> nil
    end.

%% Wraps a boolean as exact b1 value info.
xa_air_opt_jt_b1(V) ->
    al_cons(b, case al_truthy(V) of
    true -> 1;
    false -> 0
end).

%% Equality (`eqp`) or inequality of two operands: same var, two exact words, or a word whose tag rules out the other.
xa_air_opt_jt_eq_info(Eqp, A0, A1, A, B) ->
    Same = case ((xa_air_v_op_tag(A0) =:= var) andalso
        (xa_air_v_op_tag(A1) =:= var) andalso
        (xa_air_v_op_arg1(A0) =:= xa_air_v_op_arg1(A1))) of
        true -> yes;
        false -> case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
            true -> nil;
            false -> case ((al_car(A) =:= b) andalso (al_car(B) =:= b)) of
                true -> case (al_cdr(A) == al_cdr(B)) of
                    true -> yes;
                    false -> no
                end;
                false -> case ((al_car(A) =:= b) andalso (al_car(B) =:= true)) of
                    true -> case (xa_air_opt_jt_low3(al_cdr(A)) =:= al_cdr(B)) of
                        true -> nil;
                        false -> no
                    end;
                    false -> case ((al_car(A) =:= true) andalso (al_car(B) =:= b)) of
                        true -> case (xa_air_opt_jt_low3(al_cdr(B)) =:= al_cdr(A)) of
                            true -> nil;
                            false -> no
                        end;
                        false -> case (not (al_cdr(A) =:= al_cdr(B))) of
                            true -> no;
                            false -> nil
                        end
                    end
                end
            end
        end
    end,
    case (Same =:= nil orelse Same =:= []) of
        true -> nil;
        false -> xa_air_opt_jt_b1(
            case al_truthy(Eqp) of
                true -> (Same =:= yes);
                false -> (Same =:= no)
            end
        )
    end.

%% Bitwise and of two infos: fixnum-sized exact words fold, and masking a word with 7 yields its tag.
xa_air_opt_jt_and_info(A, B) ->
    case ((al_car(A) =:= b) andalso (al_car(B) =:= b)) of
        true -> case (al_truthy(xa_air_l_fixnum_fits(al_cdr(A))) andalso al_truthy(xa_air_l_fixnum_fits(al_cdr(B)))) of
            true -> al_cons(b, (al_cdr(A) band al_cdr(B)));
            false -> case (al_cdr(B) == 7) of
                true -> al_cons(b, xa_air_opt_jt_low3(al_cdr(A)));
                false -> case (al_cdr(A) == 7) of
                    true -> al_cons(b, xa_air_opt_jt_low3(al_cdr(B)));
                    false -> nil
                end
            end
        end;
        false -> case ((al_car(A) =:= true) andalso (al_car(B) =:= b) andalso (al_cdr(B) == 7)) of
            true -> al_cons(b, al_cdr(A));
            false -> case ((al_car(A) =:= b) andalso (al_car(B) =:= true) andalso (al_cdr(A) == 7)) of
                true -> al_cons(b, al_cdr(B));
                false -> nil
            end
        end
    end.

%% Folds `h.is kind x` from x's value info through the AIR-H fact satisfaction and disjointness rules.
xa_air_opt_jt_is_info(Kind, X) ->
    case (X =:= nil orelse X =:= []) of
        true -> nil;
        false ->
            Tg = case (al_car(X) =:= b) of
                true -> xa_air_opt_jt_low3(al_cdr(X));
                false -> al_cdr(X)
            end,
            F = case (Tg =:= 0) of
                true -> "fix";
                false -> ["tag", Tg]
            end,
            case al_truthy(xa_air_opt_h_fact_satisfy_p(F, Kind)) of
                true -> xa_air_opt_jt_b1(true);
                false -> case al_truthy(xa_air_opt_h_fact_disjoint_p(F, Kind)) of
                    true -> xa_air_opt_jt_b1(nil);
                    false -> nil
                end
            end
    end.

%% Evaluates one pure join instruction (operands already parameter-substituted) to value info, or nil when unknown.
%% `dty` is the result type and `oty` the operand type of a raw AIR-L op: arithmetic, masking and ordered comparisons
%% are evaluated only at i64, since narrower integer types wrap, and exact-word equality only on i64, val or ptr words.
%% `l.fix.word` clears the low three bits (as both backends do).
xa_air_opt_jt_eval_op(Op, Args, Kap, Cst, Dty, Oty) ->
    Raw = ((al_len(Op) > 1) andalso (al_at(Op, 0) =:= 108)),
    A0 = case (is_list(Args) andalso Args =/= []) of
        true -> al_car(Args);
        false -> nil
    end,
    A1 = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
        true -> al_nth(1, Args);
        false -> nil
    end,
    A = case (A0 =:= nil orelse A0 =:= []) of
        true -> nil;
        false -> xa_air_opt_jt_info(A0, Raw, Kap, Cst)
    end,
    B = case (A1 =:= nil orelse A1 =:= []) of
        true -> nil;
        false -> xa_air_opt_jt_info(A1, Raw, Kap, Cst)
    end,
    case (Op =:= "h.const") of
        true -> A;
        false -> case (Op =:= "l.val.bits") of
            true -> case (xa_air_v_op_tag(A0) =:= var) of
                true -> A;
                false -> nil
            end;
            false -> case (Op =:= "l.fix.word") of
                true -> case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= b)) of
                    true -> al_cons(b, (al_cdr(A) - xa_air_opt_jt_low3(al_cdr(A))));
                    false -> al_cons(true, 0)
                end;
                false -> case (Op =:= "h.null?") of
                    true -> case (A =:= nil orelse A =:= []) of
                        true -> nil;
                        false -> case (al_car(A) =:= b) of
                            true -> xa_air_opt_jt_b1((al_cdr(A) == 7));
                            false -> xa_air_opt_jt_b1((al_cdr(A) =:= 7))
                        end
                    end;
                    false -> case (Op =:= "h.is") of
                        true -> case (xa_air_v_op_tag(A0) =:= 'imm-kind') of
                            true -> xa_air_opt_jt_is_info(xa_air_v_op_arg1(A0), B);
                            false -> nil
                        end;
                        false -> case ((Op =:= "h.eq") orelse (Op =:= "h.ne")) of
                            true -> xa_air_opt_jt_eq_info((Op =:= "h.eq"), A0, A1, A, B);
                            false -> case ((Op =:= "l.eq") orelse (Op =:= "l.ne")) of
                                true -> Ok = case xa_air_v_type_is_p(Oty, "i64") of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        case xa_air_v_type_is_p(Oty, "val") of
                                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                            _ ->
                                                xa_air_v_type_is_p(Oty, "ptr")
                                        end
                                end,
                                xa_air_opt_jt_eq_info(
                                    (Op =:= "l.eq"),
                                    A0,
                                    A1,
                                    case al_truthy(Ok) of
                                        true -> A;
                                        false -> nil
                                    end,
                                    case al_truthy(Ok) of
                                        true -> B;
                                        false -> nil
                                    end
                                );
                                false -> case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
                                    true -> nil;
                                    false -> case (Op =:= "l.and") of
                                        true -> case al_truthy(xa_air_v_type_is_p(Dty, "i64")) of
                                            true -> xa_air_opt_jt_and_info(A, B);
                                            false -> nil
                                        end;
                                        false -> case (not ((al_car(A) =:= b) andalso (al_car(B) =:= b))) of
                                            true -> nil;
                                            false -> case al_truthy(xa_air_opt_l_cmp_op_p(Op)) of
                                                true -> case al_truthy(xa_air_v_type_is_p(Oty, "i64")) of
                                                    true -> xa_air_opt_jt_b1(al_cdr(xa_air_opt_l_eval_cmp(Op, al_cdr(A), al_cdr(B))));
                                                    false -> nil
                                                end;
                                                false -> case al_truthy(xa_air_opt_l_bin_op_p(Op)) of
                                                    true -> case al_truthy(xa_air_v_type_is_p(Dty, "i64")) of
                                                        true ->
                                                            R = xa_air_opt_l_eval_bin(Op, al_cdr(A), al_cdr(B)),
                                                            case ((not (R =:= nil orelse R =:= [])) andalso al_truthy(xa_air_l_fixnum_fits(al_cdr(R)))) of
                                                                true -> al_cons(b, al_cdr(R));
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
                            end
                        end
                    end
                end
            end
        end
    end.

%% Type of the first SSA var among an instruction's operands, or nil when it has none.
xa_air_opt_jt_opnd_ty(Args, Valtbl) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> nil;
        false -> case (xa_air_v_op_tag(al_car(Args)) =:= var) of
            true -> xa_air_v_val_type(xa_air_v_op_arg1(al_car(Args)), Valtbl);
            false -> xa_air_opt_jt_opnd_ty(al_cdr(Args), Valtbl)
        end
    end.

%% Looks up a name in a small association list of (name . value) bindings, or nil.
xa_air_opt_jt_aget(Al, Nm) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Al)) =:= Nm) of
            true -> al_cdr(al_car(Al));
            false -> xa_air_opt_jt_aget(al_cdr(Al), Nm)
        end
    end.

%% Tests whether an operand list mentions a var bound in `sig`.
xa_air_opt_jt_args_bound_p(Args, Sig) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(Args)) =:= var) andalso
            (not al_null(xa_air_opt_jt_aget(Sig, xa_air_v_op_arg1(al_car(Args)))))) of
            true -> true;
            false -> xa_air_opt_jt_args_bound_p(al_cdr(Args), Sig)
        end
    end.

%% Substitutes join parameters (and earlier reused join results) in an operand list, keeping it when none applies.
xa_air_opt_jt_subst_args(Args, Sig) ->
    case ((Sig =:= nil orelse Sig =:= []) orelse (not al_truthy(xa_air_opt_jt_args_bound_p(Args, Sig)))) of
        true -> Args;
        false -> xa_air_opt_jt_subst_args_loop(Args, Sig, nil)
    end.

%% Rebuilds an operand list with `sig` bindings applied.
xa_air_opt_jt_subst_args_loop(Args, Sig, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Args),
            R = case (xa_air_v_op_tag(A) =:= var) of
                true -> xa_air_opt_jt_aget(Sig, xa_air_v_op_arg1(A));
                false -> nil
            end,
            xa_air_opt_jt_subst_args_loop(
                al_cdr(Args),
                Sig,
                al_cons(case (R =:= nil orelse R =:= []) of
                    true -> A;
                    false -> R
                end, Acc)
            )
    end.

%% Truth of GVN predicate `key` (or its logical complement) on the edge from a predecessor with exit state `st` into `bname`.
xa_air_opt_jt_key_truth(St, Bname, Key) ->
    E = maps:get(("?" ++ Key), al_at(al_car(St), 0), nil),
    Tr = case (is_list(E) andalso E =/= []) of
        true -> al_nth(3, E);
        false -> nil
    end,
    Br = al_cdr(St),
    case (not (Tr =:= nil orelse Tr =:= [])) of
        true -> Tr;
        false -> case ((not (is_list(Br) andalso Br =/= [])) orelse
            (al_car(Br) =:= only) orelse
            (al_nth(1, Br) =:= al_nth(2, Br))) of
            true -> nil;
            false -> case (al_nth(0, Br) =:= Key) of
                true -> case (Bname =:= al_nth(1, Br)) of
                    true -> '$alien:sym:true';
                    false -> case (Bname =:= al_nth(2, Br)) of
                        true -> '$alien:sym:false';
                        false -> nil
                    end
                end;
                false -> Nk = xa_air_opt_gvn_neg_key(Key),
                case ((not (Nk =:= nil orelse Nk =:= [])) andalso (al_nth(0, Br) =:= Nk)) of
                    true ->
                        case (Bname =:= al_nth(1, Br)) of
                            true -> '$alien:sym:false';
                            false -> case (Bname =:= al_nth(2, Br)) of
                                true -> '$alien:sym:true';
                                false -> nil
                            end
                        end;
                    false -> nil
                end
            end
        end
    end.

%% Evaluates a join block's instructions along one edge: exact infos where computable, else GVN predicate truths and
%% available equivalent values from the predecessor's exit state `st`. `sig` and `kap` are association lists.
%% Returns (sig . kap).
xa_air_opt_jt_eval_insts(Insts, I, N, Sig, Kap, St, Bname, Hi, Valtbl, Cst) ->
    case (I >= N) of
        true -> al_cons(Sig, Kap);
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
            Args0 = xa_air_inst_args(Ins),
            Args = xa_air_opt_jt_subst_args(Args0, Sig),
            RawP = ((al_len(Op) > 1) andalso (al_at(Op, 0) =:= 108)),
            Info = case (D0 =:= nil orelse D0 =:= []) of
                true -> nil;
                false ->
                    xa_air_opt_jt_eval_op(
                        Op,
                        Args,
                        Kap,
                        Cst,
                        case al_truthy(RawP) of
                            true -> xa_air_v_dst_type(al_car(Dsts));
                            false -> nil
                        end,
                        case al_truthy(RawP) of
                            true -> xa_air_opt_jt_opnd_ty(Args0, Valtbl);
                            false -> nil
                        end
                    )
            end,
            Key = case (is_list(D0) andalso al_truthy(xa_air_opt_gvn_op_p(Op, Hi))) of
                true -> xa_air_opt_gvn_key(Op, Args, xa_air_inst_attrs(Ins), Hi, Valtbl);
                false -> nil
            end,
            Tr = case (Key =:= nil orelse Key =:= []) of
                true -> nil;
                false -> xa_air_opt_jt_key_truth(St, Bname, Key)
            end,
            Hit = case (Key =:= nil orelse Key =:= []) of
                true -> nil;
                false -> maps:get(Key, al_at(al_car(St), 0), nil)
            end,
            xa_air_opt_jt_eval_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case (is_list(Hit) andalso Hit =/= []) of
                    true -> al_cons([D0 | [var, al_car(Hit)]], Sig);
                    false -> Sig
                end,
                case ((not (Info =:= nil orelse Info =:= [])) andalso (is_list(Hit) andalso Hit =/= [])) of
                    true -> [al_cons(D0, Info) | al_cons(al_cons(al_car(Hit), Info), Kap)];
                    false -> case (not (Info =:= nil orelse Info =:= [])) of
                        true -> al_cons(al_cons(D0, Info), Kap);
                        false -> case (Tr =:= '$alien:sym:true') of
                            true -> al_cons(al_cons(D0, xa_air_opt_jt_b1(true)), Kap);
                            false -> case (Tr =:= '$alien:sym:false') of
                                true -> al_cons(al_cons(D0, xa_air_opt_jt_b1(nil)), Kap);
                                false -> Kap
                            end
                        end
                    end
                end,
                St,
                Bname,
                Hi,
                Valtbl,
                Cst
            )
    end.

%% Decides a join's branch condition on one edge: exact evaluated info, else the GVN predicate truth of the
%% (substituted) condition on the edge. Returns 'true, 'false or nil.
xa_air_opt_jt_cond_truth(C, Sig, Kap, Tests, St, Bname, Cst) ->
    R = xa_air_opt_jt_aget(Sig, C),
    Cop = case (R =:= nil orelse R =:= []) of
        true -> [var, C];
        false -> R
    end,
    Inf = xa_air_opt_jt_info(Cop, true, Kap, Cst),
    case ((is_list(Inf) andalso Inf =/= []) andalso (al_car(Inf) =:= b) andalso (al_cdr(Inf) == 0)) of
        true -> '$alien:sym:false';
        false -> case ((is_list(Inf) andalso Inf =/= []) andalso (al_car(Inf) =:= b) andalso (al_cdr(Inf) == 1)) of
            true -> '$alien:sym:true';
            false -> case (not (xa_air_v_op_tag(Cop) =:= var)) of
                true -> nil;
                false -> Tk = maps:get(xa_air_v_op_arg1(Cop), Tests, nil),
                case is_list(Tk) of
                    true -> xa_air_opt_jt_key_truth(St, Bname, Tk);
                    false -> case ((Tk =:= '$alien:sym:true') orelse (Tk =:= '$alien:sym:false')) of
                        true -> Tk;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Returns a predecessor terminator's single blk-ref to block `bname` (jump or br only), or nil.
xa_air_opt_jt_edge_ref(Pblk, Bname) ->
    Term = xa_air_blk_term(Pblk),
    case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false ->
            Top = al_str(xa_air_term_op(Term)),
            case (not ((Top =:= "jump") orelse (Top =:= "br"))) of
                true -> nil;
                false -> xa_air_opt_jt_edge_ref_loop(xa_air_term_args(Term), Bname, nil, 0)
            end
    end.

%% Scans terminator operands for blk-refs to `bname`, returning the ref only when there is exactly one.
% -spec xa_air_opt_jt_edge_ref_loop(any(), any(), any(), integer()) -> any().
xa_air_opt_jt_edge_ref_loop(Args, Bname, Found, Cnt) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> case (Cnt =:= 1) of
            true -> Found;
            false -> nil
        end;
        false -> case ((xa_air_v_op_tag(al_car(Args)) =:= 'blk-ref') andalso
            (xa_air_v_op_arg1(al_car(Args)) =:= Bname)) of
            true -> xa_air_opt_jt_edge_ref_loop(al_cdr(Args), Bname, al_car(Args), al_wrap((Cnt + 1)));
            false -> xa_air_opt_jt_edge_ref_loop(al_cdr(Args), Bname, Found, Cnt)
        end
    end.

%% Binds join parameter names to a predecessor's edge arguments as an association list.
xa_air_opt_jt_bind_params(Params, Args, Sig) ->
    case ((Params =:= nil orelse Params =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> Sig;
        false ->
            xa_air_opt_jt_bind_params(
                al_cdr(Params),
                al_cdr(Args),
                al_cons(al_cons(xa_air_v_param_name(al_car(Params)), al_car(Args)), Sig)
            )
    end.

%% Decides one predecessor edge into candidate `cand` = (b c t-ref f-ref): returns (p b s-ref o-name sig0) when the
%% branch outcome is known on that edge, else nil.
xa_air_opt_jt_decide_edge(P, Pref, Cand, Blk, St, Tests, Cst, Hi, Valtbl) ->
    Bparams = xa_air_blk_params(Blk),
    Pargs = xa_air_v_op_arg2(Pref),
    case (not (xa_list_len(Bparams) =:= xa_list_len(Pargs))) of
        true -> nil;
        false ->
            Sig0 = xa_air_opt_jt_bind_params(Bparams, Pargs, nil),
            Bname = xa_air_blk_name(Blk),
            Insts = xa_air_blk_insts(Blk),
            Ev = xa_air_opt_jt_eval_insts(Insts, 0, al_len(Insts), Sig0, nil, St, Bname, Hi, Valtbl, Cst),
            Truth = xa_air_opt_jt_cond_truth(al_nth(1, Cand), al_car(Ev), al_cdr(Ev), Tests, St, Bname, Cst),
            Tref = al_nth(2, Cand),
            Fref = al_nth(3, Cand),
            case (Truth =:= '$alien:sym:true') of
                true -> [P, al_car(Cand), Tref, xa_air_v_op_arg1(Fref), Sig0];
                false -> case (Truth =:= '$alien:sym:false') of
                    true -> [P, al_car(Cand), Fref, xa_air_v_op_arg1(Tref), Sig0];
                    false -> nil
                end
            end
    end.

%% Collects the decided predecessor edges of one candidate join.
xa_air_opt_jt_decide_preds(Preds, Cand, Blk, Blocks, ExitM, Tests, Cst, Hi, Valtbl, Acc) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> Acc;
        false ->
            P = al_car(Preds),
            St = maps:get(P, ExitM, nil),
            Pref = case ((St =:= nil orelse St =:= []) orelse
                al_truthy(xa_air_opt_gvn_edge_dead_p(St, xa_air_blk_name(Blk))) orelse
                (al_null(xa_air_blk_params(Blk)) andalso
                    ((not al_pairp(al_cdr(St))) orelse (al_car(al_cdr(St)) =:= only)) andalso
                    (al_len(al_at(al_car(St), 0)) =:= 0))) of
                true -> nil;
                false -> xa_air_opt_jt_edge_ref(al_at(Blocks, P), xa_air_blk_name(Blk))
            end,
            Dec = case (Pref =:= nil orelse Pref =:= []) of
                true -> nil;
                false -> xa_air_opt_jt_decide_edge(P, Pref, Cand, Blk, St, Tests, Cst, Hi, Valtbl)
            end,
            xa_air_opt_jt_decide_preds(
                al_cdr(Preds),
                Cand,
                Blk,
                Blocks,
                ExitM,
                Tests,
                Cst,
                Hi,
                Valtbl,
                case (Dec =:= nil orelse Dec =:= []) of
                    true -> Acc;
                    false -> al_cons(Dec, Acc)
                end
            )
    end.

%% Collects decided edges across all candidate joins.
xa_air_opt_jt_decide_cands(Cands, Blocks, ExitM, Tests, PredM, Cst, Hi, Valtbl, Acc) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> Acc;
        false ->
            Cand = al_car(Cands),
            xa_air_opt_jt_decide_cands(
                al_cdr(Cands),
                Blocks,
                ExitM,
                Tests,
                PredM,
                Cst,
                Hi,
                Valtbl,
                xa_air_opt_jt_decide_preds(
                    maps:get(al_car(Cand), PredM, nil),
                    Cand,
                    al_at(Blocks, al_car(Cand)),
                    Blocks,
                    ExitM,
                    Tests,
                    Cst,
                    Hi,
                    Valtbl,
                    Acc
                )
            )
    end.

%% Maps a block's parameter and destination names to its id.
xa_air_opt_jt_blk_defs(Insts, I, N, B, M) ->
    case (I >= N) of
        true -> M;
        false ->
            xa_air_opt_jt_blk_defs(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                xa_air_opt_jt_dsts_put(xa_air_inst_dsts(al_at(Insts, I)), B, M)
            )
    end.

%% Maps each destination name to block id `b`.
xa_air_opt_jt_dsts_put(Dsts, B, M) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> M;
        false -> xa_air_opt_jt_dsts_put(al_cdr(Dsts), B, al_put(M, xa_air_v_dst_name(al_car(Dsts)), B))
    end.

%% Maps each block parameter name to block id `b`.
xa_air_opt_jt_params_put(Params, B, M) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> M;
        false -> xa_air_opt_jt_params_put(al_cdr(Params), B, al_put(M, xa_air_v_param_name(al_car(Params)), B))
    end.

%% Maps every name defined by a decided join (parameters and instruction results) to the join's id.
xa_air_opt_jt_defs_map(Decs, Blocks, M) ->
    case (Decs =:= nil orelse Decs =:= []) of
        true -> M;
        false ->
            B = al_nth(1, al_car(Decs)),
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            xa_air_opt_jt_defs_map(
                al_cdr(Decs),
                Blocks,
                xa_air_opt_jt_blk_defs(
                    Insts,
                    0,
                    al_len(Insts),
                    B,
                    xa_air_opt_jt_params_put(xa_air_blk_params(Blk), B, M)
                )
            )
    end.

%% Records block `b` as a use site of the decided join defining SSA name `nm` (other than the join itself).
xa_air_opt_jt_use_name(Nm, B, DefsM, Acc) ->
    D = maps:get(Nm, DefsM, nil),
    case ((D =:= nil orelse D =:= []) orelse (D =:= B)) of
        true -> Acc;
        false ->
            Prev = maps:get(D, Acc, nil),
            case ((is_list(Prev) andalso Prev =/= []) andalso (al_car(Prev) =:= B)) of
                true -> Acc;
                false -> al_put(Acc, D, al_cons(B, Prev))
            end
    end.

%% Records use sites for the SSA names among a blk-ref's edge arguments.
xa_air_opt_jt_use_args(Args, B, DefsM, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false -> case (xa_air_v_op_tag(al_car(Args)) =:= var) of
            true -> xa_air_opt_jt_use_args(
                al_cdr(Args),
                B,
                DefsM,
                xa_air_opt_jt_use_name(xa_air_v_op_arg1(al_car(Args)), B, DefsM, Acc)
            );
            false -> xa_air_opt_jt_use_args(al_cdr(Args), B, DefsM, Acc)
        end
    end.

%% Records use sites for every SSA name in an operand list, including blk-ref and sw-arm edge arguments.
xa_air_opt_jt_use_ops(Ops, B, DefsM, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            Op = al_car(Ops),
            Tag = case (is_list(Op) andalso Op =/= []) of
                true -> al_car(Op);
                false -> nil
            end,
            xa_air_opt_jt_use_ops(
                al_cdr(Ops),
                B,
                DefsM,
                case (Tag =:= var) of
                    true -> xa_air_opt_jt_use_name(al_nth(1, Op), B, DefsM, Acc);
                    false -> case (Tag =:= 'blk-ref') of
                        true -> xa_air_opt_jt_use_args(al_nth(2, Op), B, DefsM, Acc);
                        false -> case ((Tag =:= 'sw-arm') andalso
                            al_pairp(al_nth(2, Op)) andalso
                            (al_car(al_nth(2, Op)) =:= 'blk-ref')) of
                            true -> xa_air_opt_jt_use_args(al_nth(2, al_nth(2, Op)), B, DefsM, Acc);
                            false -> Acc
                        end
                    end
                end
            )
    end.

%% Records the use sites in one block's instructions.
xa_air_opt_jt_use_insts(Insts, I, N, B, DefsM, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_opt_jt_use_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                DefsM,
                xa_air_opt_jt_use_ops(xa_air_inst_args(al_at(Insts, I)), B, DefsM, Acc)
            )
    end.

%% Records the use sites in one block's instructions and terminator.
xa_air_opt_jt_use_blk(Blocks, B, DefsM, Acc) ->
    Blk = al_at(Blocks, B),
    Insts = xa_air_blk_insts(Blk),
    A1 = xa_air_opt_jt_use_insts(Insts, 0, al_len(Insts), B, DefsM, Acc),
    Term = xa_air_blk_term(Blk),
    case (Term =:= nil orelse Term =:= []) of
        true -> A1;
        false -> xa_air_opt_jt_use_ops(xa_air_term_args(Term), B, DefsM, A1)
    end.

%% Maps each decided join id to the other blocks that use one of its names, scanning every block.
xa_air_opt_jt_use_blocks(Blocks, B, Nb, DefsM, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            xa_air_opt_jt_use_blocks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                DefsM,
                xa_air_opt_jt_use_blk(Blocks, B, DefsM, Acc)
            )
    end.

%% Same map, scanning only the RPO suffix after the earliest decided join: every reachable use of a join's names
%% is dominated by that join and so follows it in RPO, and unreachable blocks stay unreachable after threading.
% -spec xa_air_opt_jt_use_rpo(any(), integer(), any(), any(), any()) -> any().
xa_air_opt_jt_use_rpo(Rpo, Skip, Blocks, DefsM, Acc) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Acc;
        false -> case (Skip > 0) of
            true -> xa_air_opt_jt_use_rpo(al_cdr(Rpo), al_wrap((Skip - 1)), Blocks, DefsM, Acc);
            false -> xa_air_opt_jt_use_rpo(
                al_cdr(Rpo),
                0,
                Blocks,
                DefsM,
                xa_air_opt_jt_use_blk(Blocks, al_car(Rpo), DefsM, Acc)
            )
        end
    end.

%% Smallest RPO position among the decided joins.
% -spec xa_air_opt_jt_min_rpo(any(), any(), integer()) -> any().
xa_air_opt_jt_min_rpo(Decs, RpoNum, M) ->
    case (Decs =:= nil orelse Decs =:= []) of
        true -> M;
        false ->
            R = xa_air_opt_rn_get(RpoNum, al_nth(1, al_car(Decs))),
            xa_air_opt_jt_min_rpo(
                al_cdr(Decs),
                RpoNum,
                case ((not (R =:= nil orelse R =:= [])) andalso (R < M)) of
                    true -> R;
                    false -> M
                end
            )
    end.

%% Tests whether some decided edge bypasses a join whose names are used outside it (a dominance check is then needed).
xa_air_opt_jt_need_dom_p(Decs, UsesM) ->
    case (Decs =:= nil orelse Decs =:= []) of
        true -> nil;
        false -> case al_pairp(maps:get(al_nth(1, al_car(Decs)), UsesM, nil)) of
            true -> true;
            false -> xa_air_opt_jt_need_dom_p(al_cdr(Decs), UsesM)
        end
    end.

%% Substitutes the bypassed join's parameters in the chosen successor's edge arguments; 'bad if an argument names
%% one of the join's instruction results, which the predecessor cannot supply.
xa_air_opt_jt_subst_sargs(Args, Sig0, B, DefsM, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Args),
            Nm = case (xa_air_v_op_tag(A) =:= var) of
                true -> xa_air_v_op_arg1(A);
                false -> nil
            end,
            R = case (Nm =:= nil orelse Nm =:= []) of
                true -> nil;
                false -> xa_air_opt_jt_aget(Sig0, Nm)
            end,
            case (not (R =:= nil orelse R =:= [])) of
                true -> xa_air_opt_jt_subst_sargs(al_cdr(Args), Sig0, B, DefsM, al_cons(R, Acc));
                false -> case (is_list(Nm) andalso (maps:get(Nm, DefsM, nil) =:= B)) of
                    true -> bad;
                    false -> xa_air_opt_jt_subst_sargs(al_cdr(Args), Sig0, B, DefsM, al_cons(A, Acc))
                end
            end
    end.

%% Intersects two dominator-tree paths (Cooper-Harvey-Kennedy) by RPO number; -1 stands for the virtual root that
%% joins the entry and handler roots.
% -spec xa_air_opt_jt_isect(integer(), integer(), any(), any(), integer()) -> integer().
xa_air_opt_jt_isect(A, B, Idom, RpoNum, Fuel) ->
    case ((A < 0) orelse (B < 0) orelse (Fuel =< 0)) of
        true -> -1;
        false -> case (A =:= B) of
            true -> A;
            false -> case (xa_air_opt_rn_get(RpoNum, A) > xa_air_opt_rn_get(RpoNum, B)) of
                true -> Pa = maps:get(A, Idom, nil),
                case ((Pa =:= nil orelse Pa =:= []) orelse (Pa =:= A)) of
                    true -> -1;
                    false -> xa_air_opt_jt_isect(Pa, B, Idom, RpoNum, al_wrap((Fuel - 1)))
                end;
                false -> Pb = maps:get(B, Idom, nil),
                case ((Pb =:= nil orelse Pb =:= []) orelse (Pb =:= B)) of
                    true -> -1;
                    false -> xa_air_opt_jt_isect(A, Pb, Idom, RpoNum, al_wrap((Fuel - 1)))
                end
            end
        end
    end.

%% Folds the processed predecessors of a block into its immediate-dominator candidate.
% -spec xa_air_opt_jt_idom_preds(any(), any(), any(), any(), integer()) -> any().
xa_air_opt_jt_idom_preds(Ps, Cur, Idom, RpoNum, Fuel) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Cur;
        false -> case al_null(maps:get(al_car(Ps), Idom, nil)) of
            true -> xa_air_opt_jt_idom_preds(al_cdr(Ps), Cur, Idom, RpoNum, Fuel);
            false -> case (Cur =:= nil orelse Cur =:= []) of
                true -> xa_air_opt_jt_idom_preds(al_cdr(Ps), al_car(Ps), Idom, RpoNum, Fuel);
                false -> xa_air_opt_jt_idom_preds(
                    al_cdr(Ps),
                    xa_air_opt_jt_isect(al_car(Ps), Cur, Idom, RpoNum, Fuel),
                    Idom,
                    RpoNum,
                    Fuel
                )
            end
        end
    end.

%% One RPO pass of the iterative dominator computation; returns (idom . changed). Roots (entry, handler targets)
%% are their own immediate dominators.
% -spec xa_air_opt_jt_idom_pass(any(), any(), any(), any(), integer(), any()) -> any().
xa_air_opt_jt_idom_pass(Rpo, PredM, Idom, RpoNum, Fuel, Chg) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> al_cons(Idom, Chg);
        false ->
            B = al_car(Rpo),
            Ps = maps:get(B, PredM, nil),
            case ((B =:= 0) orelse (not (is_list(Ps) andalso Ps =/= []))) of
                true ->
                    xa_air_opt_jt_idom_pass(
                        al_cdr(Rpo),
                        PredM,
                        case al_null(maps:get(B, Idom, nil)) of
                            true -> al_put(Idom, B, B);
                            false -> Idom
                        end,
                        RpoNum,
                        Fuel,
                        Chg
                    );
                false ->
                    Nd = xa_air_opt_jt_idom_preds(Ps, nil, Idom, RpoNum, Fuel),
                    case ((Nd =:= nil orelse Nd =:= []) orelse (Nd =:= maps:get(B, Idom, nil))) of
                        true -> xa_air_opt_jt_idom_pass(al_cdr(Rpo), PredM, Idom, RpoNum, Fuel, Chg);
                        false -> xa_air_opt_jt_idom_pass(al_cdr(Rpo), PredM, al_put(Idom, B, Nd), RpoNum, Fuel, true)
                    end
            end
    end.

%% Computes immediate dominators over GVN's RPO and predecessor map, or nil if not stable within a few passes.
% -spec xa_air_opt_jt_idom(any(), any(), any(), any(), integer()) -> any().
xa_air_opt_jt_idom(Rpo, PredM, RpoNum, Idom, Rem) ->
    R = xa_air_opt_jt_idom_pass(Rpo, PredM, Idom, RpoNum, al_wrap((xa_air_opt_rn_count(RpoNum) + 2)), nil),
    case al_null(al_cdr(R)) of
        true -> al_car(R);
        false -> case (Rem =< 1) of
            true -> nil;
            false -> xa_air_opt_jt_idom(Rpo, PredM, RpoNum, al_car(R), al_wrap((Rem - 1)))
        end
    end.

%% Tests whether `o` dominates block `x` by walking x's immediate-dominator chain.
% -spec xa_air_opt_jt_dom_p(integer(), integer(), any(), integer()) -> any().
xa_air_opt_jt_dom_p(O, X, Idom, Fuel) ->
    case (O =:= X) of
        true -> true;
        false -> case (Fuel =< 0) of
            true -> nil;
            false -> P = maps:get(X, Idom, nil),
            case ((P =:= nil orelse P =:= []) orelse (P < 0) orelse (P =:= X)) of
                true -> nil;
                false -> xa_air_opt_jt_dom_p(O, P, Idom, al_wrap((Fuel - 1)))
            end
        end
    end.

%% Tests whether every block in `us` is dominated by `o`.
% -spec xa_air_opt_jt_all_dom_p(any(), any(), any(), integer()) -> any().
xa_air_opt_jt_all_dom_p(Us, O, Idom, Fuel) ->
    case (Us =:= nil orelse Us =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_opt_jt_dom_p(O, al_car(Us), Idom, Fuel)) of
            true -> xa_air_opt_jt_all_dom_p(al_cdr(Us), O, Idom, Fuel);
            false -> nil
        end
    end.

%% A bypass of join `b` toward `s` keeps every outside use of b's names fresh when those uses lie in the dominator
%% subtree of the other successor `o`, `o` is entered only from `b`, and `s` is outside that subtree: any path from
%% `s` to such a use must then pass through `b`. `dm` is (idom . pred-m) over the unthreaded CFG.
xa_air_opt_jt_dom_ok_p(B, O, S, Us, Dm) ->
    Idom = al_car(Dm),
    Ops = case (O =:= nil orelse O =:= []) of
        true -> nil;
        false -> maps:get(O, al_cdr(Dm), nil)
    end,
    Fuel = al_wrap((al_len(Idom) + 2)),
    case (not (O =:= nil orelse O =:= [])) of
        true ->
            case (not (O =:= 0)) of
                true ->
                    case (not (S =:= nil orelse S =:= [])) of
                        true ->
                            case (is_list(Ops) andalso Ops =/= []) of
                                true ->
                                    case al_null(al_cdr(Ops)) of
                                        true ->
                                            case (al_car(Ops) =:= B) of
                                                true ->
                                                    case (not al_truthy(xa_air_opt_jt_dom_p(O, S, Idom, Fuel))) of
                                                        true ->
                                                            xa_air_opt_jt_all_dom_p(Us, O, Idom, Fuel);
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

%% Maps only instruction-defined names (excluding block parameters) of decided joins to their join id.
xa_air_opt_jt_inst_defs_map(Decs, Blocks, M) ->
    case (Decs =:= nil orelse Decs =:= []) of
        true -> M;
        false ->
            B = al_nth(1, al_car(Decs)),
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_opt_jt_inst_defs_map(
                al_cdr(Decs),
                Blocks,
                xa_air_opt_jt_blk_defs(Insts, 0, al_len(Insts), B, M)
            )
    end.

%% Renames a join's block parameters with a fresh `__jt<bid>` suffix; returns `(renamed-params subst-map var-args)`
%% or nil if any renamed name collides with `valtbl`.
xa_air_opt_jt_rename_params(Params, Sfx, Valtbl, Pacc, Sm, Vacc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> [lists:reverse(Pacc), Sm, lists:reverse(Vacc)];
        false ->
            P = al_car(Params),
            Nm = xa_air_v_param_name(P),
            Nnm = (Nm ++ Sfx),
            case (not al_null(xa_air_v_val_entry(Nnm, Valtbl))) of
                true -> nil;
                false ->
                    Np = case al_null(xa_air_v_param_facts(P)) of
                        true -> [Nnm, xa_air_v_param_type(P)];
                        false -> [Nnm, xa_air_v_param_type(P), xa_air_v_param_facts(P)]
                    end,
                    xa_air_opt_jt_rename_params(
                        al_cdr(Params),
                        Sfx,
                        Valtbl,
                        al_cons(Np, Pacc),
                        al_put(Sm, Nm, [var, Nnm]),
                        al_cons([var, Nnm], Vacc)
                    )
            end
    end.

%% Reconstructs the predecessor's edge argument list in the exact order of `bparams` from `sig0`.
xa_air_opt_jt_sig_args(Bparams, Sig0, Acc) ->
    case (Bparams =:= nil orelse Bparams =:= []) of
        true -> lists:reverse(Acc);
        false ->
            V = xa_air_opt_jt_aget(Sig0, xa_air_v_param_name(al_car(Bparams))),
            case (V =:= nil orelse V =:= []) of
                true -> nil;
                false -> xa_air_opt_jt_sig_args(al_cdr(Bparams), Sig0, al_cons(V, Acc))
            end
    end.

%% Tests whether decided edge `p -> b -> s` qualifies for AIR-H single-pred parameter lifting:
%% `b` has parameters, zero instruction defs of `b` escape `b`, `s` is a non-handler/non-loop parameter-less
%% block whose sole predecessor is `b`, `s` dominates all outside uses of `b` and does not dominate `p`.
xa_air_opt_jt_lift_ok_p(P, B, S, Sref, Blocks, Us, InstUsesM, Cr, LiftsM, LiftTgtsM, Valtbl) ->
    Blk = al_at(Blocks, B),
    Bparams = xa_air_blk_params(Blk),
    Idom = al_car(Cr),
    Fuel = al_wrap((al_len(Idom) + 2)),
    Prev = maps:get(B, LiftsM, nil),
    case ((S =:= nil orelse S =:= []) orelse
        (S =:= 0) orelse
        (S =:= B) orelse
        (P =:= B) orelse
        (P =:= S)) of
        true -> nil;
        false -> case ((Bparams =:= nil orelse Bparams =:= []) orelse al_pairp(xa_air_v_op_arg2(Sref))) of
            true -> nil;
            false -> case (not al_null(maps:get(B, InstUsesM, nil))) of
                true -> nil;
                false -> case (not (Prev =:= nil orelse Prev =:= [])) of
                    true -> ((al_nth(0, Prev) =:= S) andalso (not al_truthy(xa_air_opt_jt_dom_p(S, P, Idom, Fuel))));
                    false -> case (maps:is_key(B, LiftTgtsM) orelse maps:is_key(S, LiftTgtsM) orelse maps:is_key(S, LiftsM)) of
                        true -> nil;
                        false -> Sblk = al_at(Blocks, S),
                        Sattrs = xa_air_blk_attrs(Sblk),
                        Sps = maps:get(S, al_cdr(Cr), nil),
                        case al_null(xa_air_blk_params(Sblk)) of
                            true ->
                                case (not al_truthy(xa_air_opt_tags_has_p(Sattrs, "handler"))) of
                                    true ->
                                        case (not al_truthy(xa_air_opt_tags_has_p(Sattrs, "loop-header"))) of
                                            true ->
                                                case (is_list(Sps) andalso Sps =/= []) of
                                                    true ->
                                                        case al_null(al_cdr(Sps)) of
                                                            true ->
                                                                case (al_car(Sps) =:= B) of
                                                                    true ->
                                                                        case (not al_truthy(xa_air_opt_jt_dom_p(S, P, Idom, Fuel))) of
                                                                            true ->
                                                                                case al_truthy(xa_air_opt_jt_all_dom_p(Us, S, Idom, Fuel)) of
                                                                                    true ->
                                                                                        (not al_null(xa_air_opt_jt_rename_params(Bparams, ("__jt" ++ al_str(B)), Valtbl, nil, #{}, nil)));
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
                end
            end
        end
    end.

%% Validates decided edges, returning `(oks . lifts-m)` where `oks` are `(p join-name new-ref)` rewrites and
%% `lifts-m` maps lifted join ids `b -> (list s renamed-params subst-m var-args sname orig-params)`.
xa_air_opt_jt_valid_loop(Decs, Blocks, Blkidx, DefsM, UsesM, InstUsesM, Cr, Hi, Valtbl, Oks, LiftsM, LiftTgtsM) ->
    case (Decs =:= nil orelse Decs =:= []) of
        true -> al_cons(Oks, LiftsM);
        false ->
            Dec = al_car(Decs),
            P = al_nth(0, Dec),
            B = al_nth(1, Dec),
            SRef = al_nth(2, Dec),
            SName = xa_air_v_op_arg1(SRef),
            Nargs = xa_air_opt_jt_subst_sargs(xa_air_v_op_arg2(SRef), al_nth(4, Dec), B, DefsM, nil),
            Us = maps:get(B, UsesM, nil),
            Ok = case (Nargs =:= bad) of
                true -> nil;
                false -> case (Us =:= nil orelse Us =:= []) of
                    true -> true;
                    false -> case (Cr =:= nil orelse Cr =:= []) of
                        true -> nil;
                        false -> xa_air_opt_jt_dom_ok_p(
                            B,
                            maps:get(al_nth(3, Dec), Blkidx, nil),
                            maps:get(SName, Blkidx, nil),
                            Us,
                            Cr
                        )
                    end
                end
            end,
            case al_truthy(Ok) of
                true ->
                    xa_air_opt_jt_valid_loop(
                        al_cdr(Decs),
                        Blocks,
                        Blkidx,
                        DefsM,
                        UsesM,
                        InstUsesM,
                        Cr,
                        Hi,
                        Valtbl,
                        al_cons([P, xa_air_blk_name(al_at(Blocks, B)), ['blk-ref', SName, Nargs]], Oks),
                        LiftsM,
                        LiftTgtsM
                    );
                false ->
                    S = case (al_truthy(Hi) andalso
                        (not (Cr =:= nil orelse Cr =:= [])) andalso
                        (Nargs =:= nil orelse Nargs =:= [])) of
                        true -> maps:get(SName, Blkidx, nil);
                        false -> nil
                    end,
                    case ((not (S =:= nil orelse S =:= [])) andalso
                        al_truthy(xa_air_opt_jt_lift_ok_p(P, B, S, SRef, Blocks, Us, InstUsesM, Cr, LiftsM, LiftTgtsM, Valtbl))) of
                        true ->
                            Blk = al_at(Blocks, B),
                            Bparams = xa_air_blk_params(Blk),
                            Pargs = xa_air_opt_jt_sig_args(Bparams, al_nth(4, Dec), nil),
                            case (Pargs =:= nil orelse Pargs =:= []) of
                                true ->
                                    xa_air_opt_jt_valid_loop(
                                        al_cdr(Decs),
                                        Blocks,
                                        Blkidx,
                                        DefsM,
                                        UsesM,
                                        InstUsesM,
                                        Cr,
                                        Hi,
                                        Valtbl,
                                        Oks,
                                        LiftsM,
                                        LiftTgtsM
                                    );
                                false ->
                                    Prev = maps:get(B, LiftsM, nil),
                                    Nlifts = case (not (Prev =:= nil orelse Prev =:= [])) of
                                        true -> LiftsM;
                                        false ->
                                            Rn = xa_air_opt_jt_rename_params(Bparams, ("__jt" ++ al_str(B)), Valtbl, nil, #{}, nil),
                                            al_put(LiftsM, B, [S, al_nth(0, Rn), al_nth(1, Rn), al_nth(2, Rn), SName, Bparams])
                                    end,
                                    Ntgts = case (not (Prev =:= nil orelse Prev =:= [])) of
                                        true -> LiftTgtsM;
                                        false -> al_put(LiftTgtsM, S, B)
                                    end,
                                    xa_air_opt_jt_valid_loop(
                                        al_cdr(Decs),
                                        Blocks,
                                        Blkidx,
                                        DefsM,
                                        UsesM,
                                        InstUsesM,
                                        Cr,
                                        Hi,
                                        Valtbl,
                                        al_cons([P, xa_air_blk_name(Blk), ['blk-ref', SName, Pargs]], Oks),
                                        Nlifts,
                                        Ntgts
                                    )
                            end;
                        false ->
                            xa_air_opt_jt_valid_loop(
                                al_cdr(Decs),
                                Blocks,
                                Blkidx,
                                DefsM,
                                UsesM,
                                InstUsesM,
                                Cr,
                                Hi,
                                Valtbl,
                                Oks,
                                LiftsM,
                                LiftTgtsM
                            )
                    end
            end
    end.

%% Substitutes renamed parameters across all instructions of a lifted join block.
xa_air_opt_jt_subst_insts_vec(Insts, I, N, Sm, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_air_opt_jt_subst_insts_vec(
                Insts,
                al_wrap((I + 1)),
                N,
                Sm,
                al_cons(xa_air_opt_subst_inst(al_at(Insts, I), Sm), Acc)
            )
    end.

%% Builds `target-id -> orig-params` from `lifts-m` so `xa-air-opt-jt-apply` installs lifted parameters in O(1).
xa_air_opt_jt_lift_tgts_map(Ks, LiftsM, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            Ent = maps:get(al_car(Ks), LiftsM, nil),
            xa_air_opt_jt_lift_tgts_map(al_cdr(Ks), LiftsM, al_put(M, al_nth(0, Ent), al_nth(5, Ent)))
    end.

%% Replaces terminator blk-refs to bypassed joins (assoc list name -> new ref) in one operand list.
xa_air_opt_jt_rewrite_args(Args, Reps, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Args),
            Hit = case (xa_air_v_op_tag(A) =:= 'blk-ref') of
                true -> xa_air_opt_jt_rep_get(Reps, xa_air_v_op_arg1(A));
                false -> nil
            end,
            xa_air_opt_jt_rewrite_args(
                al_cdr(Args),
                Reps,
                al_cons(case (Hit =:= nil orelse Hit =:= []) of
                    true -> A;
                    false -> Hit
                end, Acc)
            )
    end.

%% Looks up the replacement blk-ref recorded for a bypassed join name in a (name . ref) list.
xa_air_opt_jt_rep_get(Reps, Nm) ->
    case (Reps =:= nil orelse Reps =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Reps)) =:= Nm) of
            true -> al_cdr(al_car(Reps));
            false -> xa_air_opt_jt_rep_get(al_cdr(Reps), Nm)
        end
    end.

%% Groups threading rewrites by predecessor id: p -> assoc list (join-name . new-ref).
xa_air_opt_jt_group(Oks, M) ->
    case (Oks =:= nil orelse Oks =:= []) of
        true -> M;
        false ->
            Ok = al_car(Oks),
            P = al_nth(0, Ok),
            xa_air_opt_jt_group(
                al_cdr(Oks),
                al_put(M, P, al_cons(al_cons(al_nth(1, Ok), al_nth(2, Ok)), maps:get(P, M, nil)))
            )
    end.

%% Applies grouped terminator rewrites and any single-pred lifted parameters to the block vector,
%% rewriting terminator blk-refs before applying `sm` so threaded edges out of a lifted join rename cleanly.
xa_air_opt_jt_apply(Blocks, B, Nb, Grp, LiftsM, LtgtM, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Reps = maps:get(B, Grp, nil),
            Lift = case (LiftsM =:= nil orelse LiftsM =:= []) of
                true -> nil;
                false -> maps:get(B, LiftsM, nil)
            end,
            Lpar = case (LtgtM =:= nil orelse LtgtM =:= []) of
                true -> nil;
                false -> maps:get(B, LtgtM, nil)
            end,
            Nblk = case ((Reps =:= nil orelse Reps =:= []) andalso
                (Lift =:= nil orelse Lift =:= []) andalso
                (Lpar =:= nil orelse Lpar =:= [])) of
                true -> Blk;
                false -> case (not (Lift =:= nil orelse Lift =:= [])) of
                    true -> Nparams = al_nth(1, Lift),
                    Sm = al_nth(2, Lift),
                    Vargs = al_nth(3, Lift),
                    Sname = al_nth(4, Lift),
                    Insts = xa_air_blk_insts(Blk),
                    Ninsts = xa_air_opt_jt_subst_insts_vec(Insts, 0, al_len(Insts), Sm, nil),
                    Term0 = xa_air_blk_term(Blk),
                    Reps1 = al_cons([Sname | ['blk-ref', Sname, Vargs]], Reps),
                    Term1 = xa_air_opt_collapse_same_br(
                        xa_air_mk_term(
                            xa_air_term_op(Term0),
                            xa_air_opt_jt_rewrite_args(xa_air_term_args(Term0), Reps1, nil),
                            xa_air_term_src(Term0),
                            xa_air_term_attrs(Term0)
                        )
                    ),
                    Nterm = xa_air_opt_subst_term(Term1, Sm),
                    xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        Nparams,
                        Ninsts,
                        Nterm,
                        xa_air_blk_attrs(Blk)
                    );
                    false -> Term = xa_air_blk_term(Blk),
                    Nterm_1 = case (Reps =:= nil orelse Reps =:= []) of
                        true -> Term;
                        false ->
                            xa_air_opt_collapse_same_br(
                                xa_air_mk_term(
                                    xa_air_term_op(Term),
                                    xa_air_opt_jt_rewrite_args(xa_air_term_args(Term), Reps, nil),
                                    xa_air_term_src(Term),
                                    xa_air_term_attrs(Term)
                                )
                            )
                    end,
                    Nparams_1 = case (Lpar =:= nil orelse Lpar =:= []) of
                        true -> xa_air_blk_params(Blk);
                        false -> Lpar
                    end,
                    xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        Nparams_1,
                        xa_air_blk_insts(Blk),
                        Nterm_1,
                        xa_air_blk_attrs(Blk)
                    )
                end
            end,
            xa_air_opt_jt_apply(Blocks, al_wrap((B + 1)), Nb, Grp, LiftsM, LtgtM, al_cons(Nblk, Acc))
    end.

%% Threads every predecessor edge whose target join's branch the GVN dataflow state decides, sending it straight to
%% the known successor; returns the rewritten blocks, or nil when nothing was threaded. Joins whose names are used
%% later are dominance-checked on GVN's unchanged CFG (and AIR-H also lifts parameters onto a single-pred target
%% when all outside uses lie under that target).
xa_air_opt_jt(Blocks, Blkidx, Aux, Hi, Valtbl) ->
    ExitM = al_nth(0, Aux),
    Tests = al_nth(1, Aux),
    PredM = al_nth(2, Aux),
    Rr = al_nth(3, Aux),
    Nb = al_len(Blocks),
    Cands = xa_air_opt_jt_find_cands(Blocks, 0, Nb, PredM, al_cdr(Rr), Hi, nil),
    case (Cands =:= nil orelse Cands =:= []) of
        true -> nil;
        false ->
            Cst = al_cons(xa_air_opt_jt_const_scan(Cands, Blocks, PredM, #{}), Valtbl),
            Decs = xa_air_opt_jt_decide_cands(Cands, Blocks, ExitM, Tests, PredM, Cst, Hi, Valtbl, nil),
            case (Decs =:= nil orelse Decs =:= []) of
                true -> nil;
                false ->
                    DefsM = xa_air_opt_jt_defs_map(Decs, Blocks, #{}),
                    RpoOk = ((not al_truthy(al_nth(4, Aux))) andalso (is_list(Rr) andalso Rr =/= [])),
                    MinRpo = case (al_truthy(RpoOk) andalso (al_len(DefsM) > 0)) of
                        true -> al_wrap((xa_air_opt_jt_min_rpo(Decs, al_cdr(Rr), Nb) + 1));
                        false -> 0
                    end,
                    UsesM = case (al_len(DefsM) =:= 0) of
                        true -> DefsM;
                        false -> case al_truthy(RpoOk) of
                            true -> xa_air_opt_jt_use_rpo(al_car(Rr), MinRpo, Blocks, DefsM, #{});
                            false -> xa_air_opt_jt_use_blocks(Blocks, 0, Nb, DefsM, #{})
                        end
                    end,
                    NeedDom = case al_truthy(RpoOk) of true -> xa_air_opt_jt_need_dom_p(Decs, UsesM); false -> nil end,
                    Idom = case al_truthy(NeedDom) of
                        true -> xa_air_opt_jt_idom(al_car(Rr), PredM, al_cdr(Rr), #{}, 6);
                        false -> nil
                    end,
                    Cr = case (Idom =:= nil orelse Idom =:= []) of
                        true -> nil;
                        false -> al_cons(Idom, PredM)
                    end,
                    IdefsM = case (Cr =:= nil orelse Cr =:= []) of
                        true -> #{};
                        false -> xa_air_opt_jt_inst_defs_map(Decs, Blocks, #{})
                    end,
                    IusesM = case (al_len(IdefsM) =:= 0) of
                        true -> IdefsM;
                        false -> case al_truthy(RpoOk) of
                            true -> xa_air_opt_jt_use_rpo(al_car(Rr), MinRpo, Blocks, IdefsM, #{});
                            false -> xa_air_opt_jt_use_blocks(Blocks, 0, Nb, IdefsM, #{})
                        end
                    end,
                    Vr = xa_air_opt_jt_valid_loop(Decs, Blocks, Blkidx, DefsM, UsesM, IusesM, Cr, Hi, Valtbl, nil, #{}, #{}),
                    Oks = al_car(Vr),
                    LiftsM = al_cdr(Vr),
                    case (Oks =:= nil orelse Oks =:= []) of
                        true -> nil;
                        false ->
                            HasLifts = (al_len(LiftsM) > 0),
                            LtgtM = case al_truthy(HasLifts) of
                                true -> xa_air_opt_jt_lift_tgts_map(maps:keys(LiftsM), LiftsM, #{});
                                false -> nil
                            end,
                            xa_air_opt_jt_apply(
                                Blocks,
                                0,
                                Nb,
                                xa_air_opt_jt_group(Oks, #{}),
                                case al_truthy(HasLifts) of
                                    true -> LiftsM;
                                    false -> nil
                                end,
                                LtgtM,
                                nil
                            )
                    end
            end
    end.

%% Pure read-only AIR-H opcodes eligible for first-instruction Partial Redundancy Elimination across a join.
xa_air_opt_h_pre_op_p(Op) ->
    ((Op =:= "h.str.byte") orelse
        (Op =:= "h.str.len") orelse
        (Op =:= "h.vec.len") orelse
        (Op =:= "h.car") orelse
        (Op =:= "h.cdr")).

%% Classifies every predecessor of candidate join `s` into HIT `(p . (pref . vhit))` or MISS `(p . (pref . iargs))`.
%% Returns `(hits . misses)` or nil if any predecessor cannot be safely rewritten.
xa_air_opt_h_pre_classify(Preds, Sname, Sparams, Npar, Op, Iargs0, Dty, F0, Attrs, Blocks, ExitM, Valtbl, Hits, Misses) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> al_cons(Hits, Misses);
        false ->
            P = al_car(Preds),
            St = maps:get(P, ExitM, nil),
            Pref = case ((St =:= nil orelse St =:= []) orelse al_truthy(xa_air_opt_gvn_edge_dead_p(St, Sname))) of
                true -> nil;
                false -> xa_air_opt_jt_edge_ref(al_at(Blocks, P), Sname)
            end,
            case (Pref =:= nil orelse Pref =:= []) of
                true -> nil;
                false ->
                    Pargs = xa_air_v_op_arg2(Pref),
                    case (not (xa_list_len(Pargs) =:= Npar)) of
                        true -> nil;
                        false ->
                            Sig = xa_air_opt_jt_bind_params(Sparams, Pargs, nil),
                            Iargs = xa_air_opt_jt_subst_args(Iargs0, Sig),
                            Key = xa_air_opt_gvn_key(Op, Iargs, Attrs, true, Valtbl),
                            Hit = case (Key =:= nil orelse Key =:= []) of
                                true -> nil;
                                false -> maps:get(Key, al_at(al_car(St), 0), nil)
                            end,
                            case ((is_list(Hit) andalso Hit =/= []) andalso
                                al_truthy(xa_air_type_eq_p(Dty, al_nth(1, Hit))) andalso
                                ((F0 =:= nil orelse F0 =:= []) orelse (F0 =:= al_nth(2, Hit)))) of
                                true ->
                                    xa_air_opt_h_pre_classify(
                                        al_cdr(Preds),
                                        Sname,
                                        Sparams,
                                        Npar,
                                        Op,
                                        Iargs0,
                                        Dty,
                                        F0,
                                        Attrs,
                                        Blocks,
                                        ExitM,
                                        Valtbl,
                                        al_cons([P, Pref, al_car(Hit)], Hits),
                                        Misses
                                    );
                                false ->
                                    xa_air_opt_h_pre_classify(
                                        al_cdr(Preds),
                                        Sname,
                                        Sparams,
                                        Npar,
                                        Op,
                                        Iargs0,
                                        Dty,
                                        F0,
                                        Attrs,
                                        Blocks,
                                        ExitM,
                                        Valtbl,
                                        Hits,
                                        al_cons([P, Pref, Iargs], Misses)
                                    )
                            end
                    end
            end
    end.

%% Checks that no predecessor in `preds` is the PRE split block `s` itself or was already touched by an
%% earlier insertion, which is what makes inserting into every missing predecessor safe.
xa_air_opt_h_pre_preds_ok_p(Preds, S, Touched) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> true;
        false -> case ((al_car(Preds) =:= S) orelse maps:is_key(al_car(Preds), Touched)) of
            true -> nil;
            false -> xa_air_opt_h_pre_preds_ok_p(al_cdr(Preds), S, Touched)
        end
    end.

%% Marks every predecessor id in `preds` in `touched`.
xa_air_opt_h_pre_mark(Preds, Touched) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> Touched;
        false -> xa_air_opt_h_pre_mark(al_cdr(Preds), al_put(Touched, al_car(Preds), true))
    end.

%% Slices instructions `i..n` of `insts` into a fresh vector (dropping instruction 0 after PRE).
xa_air_opt_h_pre_drop0(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> xa_air_opt_h_pre_drop0(Insts, al_wrap((I + 1)), N, al_cons(al_at(Insts, I), Acc))
    end.

%% Records terminator rewrites for every HIT predecessor of a PRE join (appending `(var vhit)` to the edge args).
xa_air_opt_h_pre_hit_reps(Hits, Sname, Grp) ->
    case (Hits =:= nil orelse Hits =:= []) of
        true -> Grp;
        false ->
            H = al_car(Hits),
            Ph = al_nth(0, H),
            Nargs = xa_append_fast(xa_air_v_op_arg2(al_nth(1, H)), [[var, al_nth(2, H)]]),
            Nref = ['blk-ref', Sname, Nargs],
            xa_air_opt_h_pre_hit_reps(
                al_cdr(Hits),
                Sname,
                al_put(Grp, Ph, al_cons(al_cons(Sname, Nref), maps:get(Ph, Grp, nil)))
            )
    end.

%% Scans joins `b..nb` for first-instruction read-only PRE candidates with >= 1 HIT pred and exactly 1 MISS pred.
xa_air_opt_h_pre_scan(Blocks, B, Nb, Blkidx, Valtbl, PredM, ExitM, Touched, Grp, ModS, NewBlks, NextId) ->
    case (B >= Nb) of
        true -> [Grp, ModS, lists:reverse(NewBlks)];
        false ->
            Blk = al_at(Blocks, B),
            Sparams = xa_air_blk_params(Blk),
            Insts = xa_air_blk_insts(Blk),
            Sattrs = xa_air_blk_attrs(Blk),
            Preds = case ((B > 0) andalso
                (is_list(Sparams) andalso Sparams =/= []) andalso
                (al_len(Insts) > 0) andalso
                (not maps:is_key(B, Touched)) andalso
                (not al_truthy(xa_air_opt_tags_has_p(Sattrs, "handler"))) andalso
                (not al_truthy(xa_air_opt_tags_has_p(Sattrs, "loop-header")))) of
                true -> maps:get(B, PredM, nil);
                false -> nil
            end,
            case (not ((is_list(Preds) andalso Preds =/= []) andalso
                al_pairp(al_cdr(Preds)) andalso
                al_truthy(xa_air_opt_h_pre_preds_ok_p(Preds, B, Touched)))) of
                true ->
                    xa_air_opt_h_pre_scan(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Blkidx,
                        Valtbl,
                        PredM,
                        ExitM,
                        Touched,
                        Grp,
                        ModS,
                        NewBlks,
                        NextId
                    );
                false ->
                    Ins0 = al_at(Insts, 0),
                    Op0 = xa_air_inst_op(Ins0),
                    Op = case is_list(Op0) of
                        true -> Op0;
                        false -> al_str(Op0)
                    end,
                    Dsts = xa_air_inst_dsts(Ins0),
                    F0 = xa_air_inst_facts(Ins0),
                    Attrs = xa_air_inst_attrs(Ins0),
                    Iargs0 = xa_air_inst_args(Ins0),
                    SigChk = xa_air_opt_jt_bind_params(Sparams, Sparams, nil),
                    case (not ((is_list(Dsts) andalso Dsts =/= []) andalso
                        al_null(al_cdr(Dsts)) andalso
                        al_truthy(xa_air_opt_h_pre_op_p(Op)) andalso
                        al_truthy(xa_air_opt_jt_args_bound_p(Iargs0, SigChk)) andalso
                        ((F0 =:= nil orelse F0 =:= []) orelse
                            (not (al_truthy(xa_air_opt_tags_has_p(F0, "unique")) orelse
                                al_truthy(xa_air_opt_tags_has_p(F0, "young"))))) andalso
                        (not al_truthy(xa_air_opt_gvn_special_attrs_p(Attrs))))) of
                        true ->
                            xa_air_opt_h_pre_scan(
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                Blkidx,
                                Valtbl,
                                PredM,
                                ExitM,
                                Touched,
                                Grp,
                                ModS,
                                NewBlks,
                                NextId
                            );
                        false ->
                            Dst0 = al_car(Dsts),
                            D0 = xa_air_v_dst_name(Dst0),
                            Dty = xa_air_v_dst_type(Dst0),
                            Sname = xa_air_blk_name(Blk),
                            Cls = xa_air_opt_h_pre_classify(
                                Preds,
                                Sname,
                                Sparams,
                                xa_list_len(Sparams),
                                Op,
                                Iargs0,
                                Dty,
                                F0,
                                Attrs,
                                Blocks,
                                ExitM,
                                Valtbl,
                                nil,
                                nil
                            ),
                            case ((Cls =:= nil orelse Cls =:= []) orelse
                                al_null(al_car(Cls)) orelse
                                al_null(al_cdr(Cls)) orelse
                                (not al_null(al_cdr(al_cdr(Cls))))) of
                                true ->
                                    xa_air_opt_h_pre_scan(
                                        Blocks,
                                        al_wrap((B + 1)),
                                        Nb,
                                        Blkidx,
                                        Valtbl,
                                        PredM,
                                        ExitM,
                                        Touched,
                                        Grp,
                                        ModS,
                                        NewBlks,
                                        NextId
                                    );
                                false ->
                                    Hits = al_car(Cls),
                                    Miss = al_car(al_cdr(Cls)),
                                    Pm = al_nth(0, Miss),
                                    PmRef = al_nth(1, Miss),
                                    PmIargs = al_nth(2, Miss),
                                    PreName = ("__pre_" ++ al_str(B) ++ "_" ++ al_str(Pm)),
                                    Nd0 = (D0 ++ "__pre_" ++ al_str(Pm)),
                                    case (maps:is_key(PreName, Blkidx) orelse (not al_null(xa_air_v_val_entry(Nd0, Valtbl)))) of
                                        true ->
                                            xa_air_opt_h_pre_scan(
                                                Blocks,
                                                al_wrap((B + 1)),
                                                Nb,
                                                Blkidx,
                                                Valtbl,
                                                PredM,
                                                ExitM,
                                                Touched,
                                                Grp,
                                                ModS,
                                                NewBlks,
                                                NextId
                                            );
                                        false ->
                                            PreIns = xa_air_mk_inst([[Nd0, Dty]], Op, PmIargs, F0, xa_air_inst_src(Ins0), Attrs),
                                            PreArgs = xa_append_fast(xa_air_v_op_arg2(PmRef), [[var, Nd0]]),
                                            PreTerm = xa_air_mk_term("jump", [['blk-ref', Sname, PreArgs]], xa_air_inst_src(Ins0), nil),
                                            PreBlk = xa_air_mk_blk(NextId, PreName, nil, al_vec([PreIns]), PreTerm, nil),
                                            NewPar = case (F0 =:= nil orelse F0 =:= []) of
                                                true -> [D0, Dty];
                                                false -> [D0, Dty, F0]
                                            end,
                                            SNblk = xa_air_mk_blk(
                                                xa_air_blk_id(Blk),
                                                Sname,
                                                xa_append_fast(Sparams, [NewPar]),
                                                xa_air_opt_h_pre_drop0(Insts, 1, al_len(Insts), nil),
                                                xa_air_blk_term(Blk),
                                                Sattrs
                                            ),
                                            Grp1 = xa_air_opt_h_pre_hit_reps(Hits, Sname, Grp),
                                            Grp2 = al_put(Grp1, Pm, al_cons([Sname | ['blk-ref', PreName, nil]], maps:get(Pm, Grp1, nil))),
                                            Touched1 = xa_air_opt_h_pre_mark(Preds, al_put(Touched, B, true)),
                                            xa_air_opt_h_pre_scan(
                                                Blocks,
                                                al_wrap((B + 1)),
                                                Nb,
                                                Blkidx,
                                                Valtbl,
                                                PredM,
                                                ExitM,
                                                Touched1,
                                                Grp2,
                                                al_put(ModS, B, SNblk),
                                                al_cons(PreBlk, NewBlks),
                                                al_wrap((NextId + 1))
                                            )
                                    end
                            end
                    end
            end
    end.

%% Rebuilds the block vector with PRE terminator rewrites, updated joins, and appended edge-split blocks.
xa_air_opt_h_pre_apply(Blocks, B, Nb, Grp, ModS, NewBlks, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(xa_append_fast(lists:reverse(Acc), NewBlks));
        false ->
            Mblk = maps:get(B, ModS, nil),
            Blk = case (Mblk =:= nil orelse Mblk =:= []) of
                true -> al_at(Blocks, B);
                false -> Mblk
            end,
            Reps = maps:get(B, Grp, nil),
            Nblk = case (Reps =:= nil orelse Reps =:= []) of
                true -> Blk;
                false ->
                    Term = xa_air_blk_term(Blk),
                    xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        xa_air_blk_insts(Blk),
                        xa_air_mk_term(
                            xa_air_term_op(Term),
                            xa_air_opt_jt_rewrite_args(xa_air_term_args(Term), Reps, nil),
                            xa_air_term_src(Term),
                            xa_air_term_attrs(Term)
                        ),
                        xa_air_blk_attrs(Blk)
                    )
            end,
            xa_air_opt_h_pre_apply(Blocks, al_wrap((B + 1)), Nb, Grp, ModS, NewBlks, al_cons(Nblk, Acc))
    end.

%% Runs a fresh GVN pass after AIR-H jump threading and hoists partially redundant first-instruction
%% immutable reads (`h.str.byte`/`h.str.len`/`h.vec.len`/`h.car`/`h.cdr`) off hot paths via single-edge splits.
xa_air_opt_h_pre_after_jt(Blocks, Blkidx, Valtbl, HasHnd) ->
    G = xa_air_opt_gvn_opt_aux(Blocks, Blkidx, nil, true, Valtbl, HasHnd, true),
    Gb = al_nth(0, G),
    Aux = al_nth(4, G),
    case (Aux =:= nil orelse Aux =:= []) of
        true -> al_cons(Gb, al_nth(1, G));
        false ->
            Nb = al_len(Gb),
            Pr = xa_air_opt_h_pre_scan(
                Gb,
                0,
                Nb,
                Blkidx,
                Valtbl,
                al_nth(2, Aux),
                al_nth(0, Aux),
                #{},
                #{},
                #{},
                nil,
                Nb
            ),
            case al_null(al_nth(2, Pr)) of
                true -> al_cons(Gb, al_nth(1, G));
                false -> al_cons(xa_air_opt_h_pre_apply(Gb, 0, Nb, al_nth(0, Pr), al_nth(1, Pr), al_nth(2, Pr), nil), true)
            end
    end.

%% GVN + jump-threading with explicit `vtrack-p` control (disabled on `-O1` to keep fast-compile overhead zero).
% local
xa_air_opt_gvn_jt_v(Blocks, Blkidx, RrOpt, Hi, Valtbl, HasHnd, ScanBodyP, VtrackP) ->
    G = xa_air_opt_gvn_opt_aux_v(Blocks, Blkidx, RrOpt, Hi, Valtbl, HasHnd, ScanBodyP, VtrackP),
    Gb = al_nth(0, G),
    Aux = al_nth(4, G),
    Jb = case (Aux =:= nil orelse Aux =:= []) of
        true -> nil;
        false -> xa_air_opt_jt(Gb, Blkidx, Aux, Hi, Valtbl)
    end,
    case (Jb =:= nil orelse Jb =:= []) of
        true -> [Gb, al_nth(1, G), al_nth(2, G), al_nth(3, G)];
        false -> [Jb, true, true, nil]
    end.

%% GVN followed by one jump-threading pass over its dataflow facts; returns (blocks changed cfg-changed rpo-pair).
xa_air_opt_gvn_jt(Blocks, Blkidx, RrOpt, Hi, Valtbl, HasHnd, ScanBodyP) ->
    xa_air_opt_gvn_jt_v(Blocks, Blkidx, RrOpt, Hi, Valtbl, HasHnd, ScanBodyP, (not al_truthy(Hi))).

%% Runs availability-driven GVN and branch folding; returns (blocks changed cfg-changed rpo-pair).
xa_air_opt_gvn(Blocks, Blkidx, RrOpt, Hi, Valtbl) ->
    Nb = al_len(Blocks),
    xa_air_opt_gvn_opt(
        Blocks,
        Blkidx,
        RrOpt,
        Hi,
        Valtbl,
        case (Nb =< 1) of
            true -> nil;
            false -> xa_air_opt_has_handler_p(Blocks, 0, Nb)
        end,
        true
    ).

%% Records every incoming blk-ref edge count, and edge arguments only for blocks that declare block parameters.
%% Unified in-place `!map` scan of reachable blocks in RPO collecting incoming edge lists/counts and abnormal/catch info.
% local
% !unique: InEdgesM: !map, InCntM: !map, AbnormalM: !map, HasCeM: !map
% -spec xa_air_opt_l_sc_scan_u(any(), list(), any(), any(), integer(), any(), any(), integer(), integer(), any(), map(), map(), map(), map()) -> any().
xa_air_opt_l_sc_scan_u(Rpo, Blocks, Blkidx, ScanBodyP, B, Targs, Insts, I, Ni, AbArgs, InEdgesM, InCntM, AbnormalM, HasCeM) ->
    case (is_list(Targs) andalso Targs =/= []) of
        true -> A = al_car(Targs),
        Tag = case (is_list(A) andalso A =/= []) of
            true -> al_car(A);
            false -> nil
        end,
        Bref = case (Tag =:= 'blk-ref') of
            true -> A;
            false -> case ((Tag =:= 'sw-arm') andalso al_pairp(al_nth(2, A)) andalso (al_car(al_nth(2, A)) =:= 'blk-ref')) of
                true -> al_nth(2, A);
                false -> nil
            end
        end,
        Tid = case (Bref =:= nil orelse Bref =:= []) of
            true -> nil;
            false -> maps:get(al_nth(1, Bref), Blkidx, nil)
        end,
        case (Tid =:= nil orelse Tid =:= []) of
            true ->
                xa_air_opt_l_sc_scan_u(
                    Rpo,
                    Blocks,
                    Blkidx,
                    ScanBodyP,
                    B,
                    al_cdr(Targs),
                    Insts,
                    I,
                    Ni,
                    nil,
                    InEdgesM,
                    InCntM,
                    AbnormalM,
                    HasCeM
                );
            false ->
                PrevC = maps:get(Tid, InCntM, nil),
                Nc = case (PrevC =:= nil orelse PrevC =:= []) of
                    true -> 1;
                    false -> al_wrap((PrevC + 1))
                end,
                HasP = al_pairp(xa_air_blk_params(al_at(Blocks, Tid))),
                xa_air_opt_l_sc_scan_u(
                    Rpo,
                    Blocks,
                    Blkidx,
                    ScanBodyP,
                    B,
                    al_cdr(Targs),
                    Insts,
                    I,
                    Ni,
                    nil,
                    case al_truthy(HasP) of
                        true -> al_put(InEdgesM, Tid, al_cons(al_nth(2, Bref), maps:get(Tid, InEdgesM, nil)));
                        false -> InEdgesM
                    end,
                    al_put(InCntM, Tid, Nc),
                    AbnormalM,
                    HasCeM
                )
        end;
        false -> case (is_list(AbArgs) andalso AbArgs =/= []) of
            true -> A_1 = al_car(AbArgs),
            Ref = case (xa_air_v_op_tag(A_1) =:= 'sw-arm') of
                true -> al_nth(2, A_1);
                false -> A_1
            end,
            S = case (xa_air_v_op_tag(Ref) =:= 'blk-ref') of
                true -> maps:get(al_nth(1, Ref), Blkidx, nil);
                false -> nil
            end,
            xa_air_opt_l_sc_scan_u(
                Rpo,
                Blocks,
                Blkidx,
                ScanBodyP,
                B,
                nil,
                Insts,
                I,
                Ni,
                al_cdr(AbArgs),
                InEdgesM,
                InCntM,
                case (S =:= nil orelse S =:= []) of
                    true -> AbnormalM;
                    false -> al_put(AbnormalM, S, true)
                end,
                HasCeM
            );
            false -> case (I < Ni) of
                true -> Ins = al_at(Insts, I),
                Op = xa_air_inst_op(Ins),
                case ((Op =:= "h.catch.enter") orelse (Op =:= 'h.catch.enter')) of
                    true -> xa_air_opt_l_sc_scan_u(
                        Rpo,
                        Blocks,
                        Blkidx,
                        ScanBodyP,
                        B,
                        nil,
                        Insts,
                        al_wrap((I + 1)),
                        Ni,
                        xa_air_inst_args(Ins),
                        InEdgesM,
                        InCntM,
                        AbnormalM,
                        al_put(HasCeM, B, true)
                    );
                    false -> case ((Op =:= "h.case") orelse (Op =:= 'h.case')) of
                        true -> xa_air_opt_l_sc_scan_u(
                            Rpo,
                            Blocks,
                            Blkidx,
                            ScanBodyP,
                            B,
                            nil,
                            Insts,
                            al_wrap((I + 1)),
                            Ni,
                            xa_air_inst_args(Ins),
                            InEdgesM,
                            InCntM,
                            AbnormalM,
                            HasCeM
                        );
                        false -> xa_air_opt_l_sc_scan_u(
                            Rpo,
                            Blocks,
                            Blkidx,
                            ScanBodyP,
                            B,
                            nil,
                            Insts,
                            al_wrap((I + 1)),
                            Ni,
                            nil,
                            InEdgesM,
                            InCntM,
                            AbnormalM,
                            HasCeM
                        )
                    end
                end;
                false -> case (Rpo =:= nil orelse Rpo =:= []) of
                    true -> [InEdgesM, InCntM, AbnormalM, HasCeM];
                    false -> Nb = al_car(Rpo),
                    Blk = al_at(Blocks, Nb),
                    Term = xa_air_blk_term(Blk),
                    Is = case al_truthy(ScanBodyP) of
                        true -> xa_air_blk_insts(Blk);
                        false -> nil
                    end,
                    xa_air_opt_l_sc_scan_u(
                        al_cdr(Rpo),
                        Blocks,
                        Blkidx,
                        ScanBodyP,
                        Nb,
                        case (Term =:= nil orelse Term =:= []) of
                            true -> nil;
                            false -> xa_air_term_args(Term)
                        end,
                        Is,
                        0,
                        case (Is =:= nil orelse Is =:= []) of
                            true -> 0;
                            false -> al_len(Is)
                        end,
                        nil,
                        InEdgesM,
                        InCntM,
                        AbnormalM,
                        HasCeM
                    )
                end
            end
        end
    end.

%% Scans reachable blocks in RPO to collect exact incoming edge lists/counts and abnormal/catch metadata via `!map`.
xa_air_opt_l_sc_scan_rpo(Rpo, Blocks, Blkidx, ScanBodyP, InEdgesM, InCntM, AbnormalM, HasCeM) ->
    xa_air_opt_l_sc_scan_u(
        Rpo,
        Blocks,
        Blkidx,
        ScanBodyP,
        0,
        nil,
        nil,
        0,
        0,
        nil,
        case (al_len(InEdgesM) =:= 0) of
            true -> #{};
            false -> xa_air_copy_to_umap(maps:keys(InEdgesM), InEdgesM, #{})
        end,
        case (al_len(InCntM) =:= 0) of
            true -> #{};
            false -> xa_air_copy_to_umap(maps:keys(InCntM), InCntM, #{})
        end,
        case (al_len(AbnormalM) =:= 0) of
            true -> #{};
            false -> xa_air_copy_to_umap(maps:keys(AbnormalM), AbnormalM, #{})
        end,
        case (al_len(HasCeM) =:= 0) of
            true -> #{};
            false -> xa_air_copy_to_umap(maps:keys(HasCeM), HasCeM, #{})
        end
    ).

%% Checks whether a single fact on a block parameter is safely preserved when substituted with `rep-facts` at AIR-L:
%% `"fix"` is always safe to drop; `("kind" K)` and `("tag" T)` require the exact fact on `rep-facts` (needed by atomic
%% and offset-checked ops); all other facts (ownership, immutability, range, len-of, noescape, unknown) stay protected.
xa_air_opt_l_sc_fact_compat_p(F, RepFacts) ->
    case (F =:= "fix") of
        true -> true;
        false -> case ((is_list(F) andalso F =/= []) andalso ((al_car(F) =:= "kind") orelse (al_car(F) =:= "tag"))) of
            true -> xa_air_opt_list_has_eq_p(RepFacts, F);
            false -> nil
        end
    end.

%% Checks whether every fact in `facts` is preserved by `rep-facts` during AIR-L block-parameter elimination.
xa_air_opt_l_sc_facts_compat_p(Facts, RepFacts) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> true;
        false -> case (not al_truthy(xa_air_opt_l_sc_fact_compat_p(al_car(Facts), RepFacts))) of
            true -> nil;
            false -> xa_air_opt_l_sc_facts_compat_p(al_cdr(Facts), RepFacts)
        end
    end.

%% Checks whether a single fact is an AIR-L candidate (safe to inspect against `rep-facts`).
xa_air_opt_l_sc_droppable_fact_p(F) ->
    ((F =:= "fix") orelse
        ((is_list(F) andalso F =/= []) andalso ((al_car(F) =:= "kind") orelse (al_car(F) =:= "tag")))).

%% Checks whether a fact list carries any ownership, immutability, range, len-of, noescape, or unknown fact
%% that is not guaranteed to be preserved when replacing a block parameter at AIR-L.
xa_air_opt_l_sc_protected_fact_p(Facts) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> nil;
        false -> case (not al_truthy(xa_air_opt_l_sc_droppable_fact_p(al_car(Facts)))) of
            true -> true;
            false -> xa_air_opt_l_sc_protected_fact_p(al_cdr(Facts))
        end
    end.

%% Builds a membership set of a block's formal parameter names to prevent simultaneous-param substitution cycles.
xa_air_opt_l_sc_bparam_set(Bparams, Acc) ->
    case (Bparams =:= nil orelse Bparams =:= []) of
        true -> Acc;
        false -> xa_air_opt_l_sc_bparam_set(al_cdr(Bparams), al_put(Acc, xa_air_v_param_name(al_car(Bparams)), true))
    end.

%% Checks whether every incoming edge slot j passes either self (pname) or a single agreeing 'var name; returns rep or nil.
xa_air_opt_l_sc_check_param(Edges, J, Pname, Rep) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> Rep;
        false ->
            Arg = al_nth(J, al_car(Edges)),
            case (not (xa_air_v_op_tag(Arg) =:= var)) of
                true -> nil;
                false ->
                    Aname = xa_air_v_op_arg1(Arg),
                    case (Aname =:= Pname) of
                        true -> xa_air_opt_l_sc_check_param(al_cdr(Edges), J, Pname, Rep);
                        false -> case (Rep =:= nil orelse Rep =:= []) of
                            true -> xa_air_opt_l_sc_check_param(al_cdr(Edges), J, Pname, Aname);
                            false -> case (Rep =:= Aname) of
                                true -> xa_air_opt_l_sc_check_param(al_cdr(Edges), J, Pname, Rep);
                                false -> nil
                            end
                        end
                    end
            end
    end.

%% Inspects one block's parameters for trivial single-pred or loop-invariant SSA definitions; returns (kept mask subst any-drop).
%% Path-compresses rep through subst so long trivial chains always resolve in 1 hop, and guards immutable/unique/young reps.
xa_air_opt_l_sc_params_loop(Bparams, J, Edges, BpSet, BRpo, RpoNum, Valtbl, OrigBlocks, MutM, KeptAcc, MaskAcc, Subst, AnyDrop) ->
    case (Bparams =:= nil orelse Bparams =:= []) of
        true -> [lists:reverse(KeptAcc), lists:reverse(MaskAcc), Subst, AnyDrop];
        false ->
            P = al_car(Bparams),
            Pname = xa_air_v_param_name(P),
            Pty = xa_air_v_param_type(P),
            Pfacts = xa_air_v_param_facts(P),
            Vfacts = xa_air_v_val_facts(Pname, Valtbl),
            RootOp = xa_word_l_sc_resolve_param(
                Pname,
                Pty,
                Pfacts,
                Vfacts,
                Edges,
                J,
                BpSet,
                BRpo,
                RpoNum,
                Valtbl,
                OrigBlocks,
                MutM,
                Subst
            ),
            case (not (RootOp =:= nil orelse RootOp =:= [])) of
                true ->
                    xa_air_opt_l_sc_params_loop(
                        al_cdr(Bparams),
                        al_wrap((J + 1)),
                        Edges,
                        BpSet,
                        BRpo,
                        RpoNum,
                        Valtbl,
                        OrigBlocks,
                        MutM,
                        KeptAcc,
                        al_cons(nil, MaskAcc),
                        al_put(Subst, Pname, RootOp),
                        true
                    );
                false ->
                    xa_air_opt_l_sc_params_loop(
                        al_cdr(Bparams),
                        al_wrap((J + 1)),
                        Edges,
                        BpSet,
                        BRpo,
                        RpoNum,
                        Valtbl,
                        OrigBlocks,
                        MutM,
                        al_cons(P, KeptAcc),
                        al_cons(true, MaskAcc),
                        Subst,
                        AnyDrop
                    )
            end
    end.

%% Collects all trivial and loop-invariant block parameters across reachable non-entry, non-handler blocks.
xa_air_opt_l_sc_find_elim(Rpo, Blocks, OrigBlocks, InEdgesM, AbnormalM, RpoNum, Valtbl, MutM, DropM, NewBpM, Subst) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [DropM, NewBpM, Subst];
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            Bparams = xa_air_blk_params(Blk),
            case ((B =:= 0) orelse
                (Bparams =:= nil orelse Bparams =:= []) orelse
                maps:is_key(B, AbnormalM) orelse
                al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(Blk), "handler"))) of
                true ->
                    xa_air_opt_l_sc_find_elim(
                        al_cdr(Rpo),
                        Blocks,
                        OrigBlocks,
                        InEdgesM,
                        AbnormalM,
                        RpoNum,
                        Valtbl,
                        MutM,
                        DropM,
                        NewBpM,
                        Subst
                    );
                false ->
                    Edges = maps:get(B, InEdgesM, nil),
                    case (Edges =:= nil orelse Edges =:= []) of
                        true ->
                            xa_air_opt_l_sc_find_elim(
                                al_cdr(Rpo),
                                Blocks,
                                OrigBlocks,
                                InEdgesM,
                                AbnormalM,
                                RpoNum,
                                Valtbl,
                                MutM,
                                DropM,
                                NewBpM,
                                Subst
                            );
                        false ->
                            BpSet = xa_air_opt_l_sc_bparam_set(Bparams, #{}),
                            Pr = xa_air_opt_l_sc_params_loop(
                                Bparams,
                                0,
                                Edges,
                                BpSet,
                                xa_air_opt_rn_get(RpoNum, B),
                                RpoNum,
                                Valtbl,
                                OrigBlocks,
                                MutM,
                                nil,
                                nil,
                                Subst,
                                nil
                            ),
                            case al_null(al_nth(3, Pr)) of
                                true ->
                                    xa_air_opt_l_sc_find_elim(
                                        al_cdr(Rpo),
                                        Blocks,
                                        OrigBlocks,
                                        InEdgesM,
                                        AbnormalM,
                                        RpoNum,
                                        Valtbl,
                                        MutM,
                                        DropM,
                                        NewBpM,
                                        Subst
                                    );
                                false ->
                                    xa_air_opt_l_sc_find_elim(
                                        al_cdr(Rpo),
                                        Blocks,
                                        OrigBlocks,
                                        InEdgesM,
                                        AbnormalM,
                                        RpoNum,
                                        Valtbl,
                                        MutM,
                                        al_put(DropM, xa_air_blk_name(Blk), al_nth(1, Pr)),
                                        al_put(NewBpM, B, al_nth(0, Pr)),
                                        al_nth(2, Pr)
                                    )
                            end
                    end
            end
    end.

%% Filters a block-reference argument list according to a boolean keep-mask.
xa_air_opt_l_sc_filter_mask(Args, Mask, Acc) ->
    case ((Args =:= nil orelse Args =:= []) orelse (Mask =:= nil orelse Mask =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_l_sc_filter_mask(
                al_cdr(Args),
                al_cdr(Mask),
                case al_truthy(al_car(Mask)) of
                    true -> al_cons(al_car(Args), Acc);
                    false -> Acc
                end
            )
    end.

%% Strips eliminated parameter slots from a single 'blk-ref operand without self-recursion.
xa_air_opt_l_sc_strip_blkref(Opnd, DropM) ->
    case ((is_list(Opnd) andalso Opnd =/= []) andalso (al_car(Opnd) =:= 'blk-ref')) of
        true ->
            Mask = maps:get(al_nth(1, Opnd), DropM, nil),
            case (Mask =:= nil orelse Mask =:= []) of
                true -> Opnd;
                false -> ['blk-ref', al_nth(1, Opnd), xa_air_opt_l_sc_filter_mask(al_nth(2, Opnd), Mask, nil)]
            end;
        false -> Opnd
    end.

%% Strips eliminated parameter slots from a single 'blk-ref or 'sw-arm operand.
xa_air_opt_l_sc_strip_op(Opnd, DropM) ->
    case (not (is_list(Opnd) andalso Opnd =/= [])) of
        true -> Opnd;
        false ->
            Tag = al_car(Opnd),
            case (Tag =:= 'blk-ref') of
                true -> xa_air_opt_l_sc_strip_blkref(Opnd, DropM);
                false -> case (Tag =:= 'sw-arm') of
                    true -> Bref = al_nth(2, Opnd),
                    Nbref = xa_air_opt_l_sc_strip_blkref(Bref, DropM),
                    case (Nbref =:= Bref) of
                        true -> Opnd;
                        false -> ['sw-arm', al_nth(1, Opnd), Nbref]
                    end;
                    false -> Opnd
                end
            end
    end.

%% Strips eliminated parameter slots across a terminator's operand list, preserving identity when unchanged.
xa_air_opt_l_sc_strip_ops(Ops, DropM, Acc, Chg) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true ->
            case al_truthy(Chg) of
                true -> lists:reverse(Acc);
                false -> nil
            end;
        false ->
            O0 = al_car(Ops),
            O1 = xa_air_opt_l_sc_strip_op(O0, DropM),
            xa_air_opt_l_sc_strip_ops(
                al_cdr(Ops),
                DropM,
                al_cons(O1, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (O0 =:= O1)) end
            )
    end.

%% Rewrites a terminator's blk-ref argument lists to match stripped target block parameters.
xa_air_opt_l_sc_strip_term(Term, DropM) ->
    case ((Term =:= nil orelse Term =:= []) orelse (al_len(DropM) =:= 0)) of
        true -> Term;
        false ->
            Args = xa_air_term_args(Term),
            Nargs = xa_air_opt_l_sc_strip_ops(Args, DropM, nil, nil),
            case (Nargs =:= nil orelse Nargs =:= []) of
                true -> Term;
                false -> xa_air_mk_term(xa_air_term_op(Term), Nargs, xa_air_term_src(Term), xa_air_term_attrs(Term))
            end
    end.

%% Applies eliminated block params, stripped edge args, and transitive substitutions (parameter `len-of` facts too)
%% across reachable blocks.
xa_air_opt_l_sc_apply_rpo(Rpo, Blocks, DropM, NewBpM, Subst, BlksM) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> BlksM;
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            Bp0 = case maps:is_key(B, NewBpM) of
                true -> maps:get(B, NewBpM, nil);
                false -> xa_air_blk_params(Blk)
            end,
            Bp1 = xa_air_opt_subst_params(Bp0, Subst),
            HasNbp = (maps:is_key(B, NewBpM) orelse (not (Bp1 =:= Bp0))),
            Insts0 = xa_air_blk_insts(Blk),
            Insts1 = xa_air_opt_subst_insts_if_changed(Insts0, 0, al_len(Insts0), Subst),
            Term0 = xa_air_blk_term(Blk),
            Term1 = xa_air_opt_l_sc_strip_term(Term0, DropM),
            Term2 = xa_air_opt_subst_term(Term1, Subst),
            NblksM = case (al_truthy(HasNbp) orelse (not (Insts1 =:= Insts0)) orelse (not (Term2 =:= Term0))) of
                true -> al_put(BlksM, B, xa_air_mk_blk(B, xa_air_blk_name(Blk), Bp1, Insts1, Term2, xa_air_blk_attrs(Blk)));
                false -> BlksM
            end,
            xa_air_opt_l_sc_apply_rpo(al_cdr(Rpo), Blocks, DropM, NewBpM, Subst, NblksM)
    end.

%% Looks up a block's latest version from an edit overlay map or falls back to the original block vector.
xa_air_opt_l_sc_blk_at(B, Blocks, BlksM) ->
    Eb = maps:get(B, BlksM, nil),
    case (Eb =:= nil orelse Eb =:= []) of
        true -> al_at(Blocks, B);
        false -> Eb
    end.

%% Checks whether target block tblk has compatible attributes for merging into a predecessor with cold flag cur-cold.
xa_air_opt_l_sc_merge_attrs_ok_p(Tattrs, CurCold) ->
    case (Tattrs =:= nil orelse Tattrs =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(CurCold) of
                true ->
                    case (is_list(Tattrs) andalso Tattrs =/= []) of
                        true ->
                            case al_null(al_cdr(Tattrs)) of true -> xa_air_opt_tags_has_p(Tattrs, "cold"); false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Checks whether a block's first instruction is a pinned op (such as h.refine) that must stay in the leading prefix.
xa_air_opt_l_sc_starts_pinned_p(Insts) ->
    case (al_len(Insts) =< 0) of
        true -> nil;
        false ->
            Op = xa_air_inst_op(al_at(Insts, 0)),
            Opstr = case is_list(Op) of
                true -> Op;
                false -> al_str(Op)
            end,
            Info = xa_air_op_info(Opstr),
            ((not (Info =:= nil orelse Info =:= [])) andalso (not ((al_nth(5, Info) band 4) =:= 0)))
    end.

%% Checks if a terminator is a parameterless unconditional jump and returns its target block ID, or nil.
xa_air_opt_l_sc_jump_target_id(Term, Blkidx) ->
    case ((not (Term =:= nil orelse Term =:= [])) andalso (al_str(xa_air_term_op(Term)) =:= "jump")) of
        true ->
            Targs = xa_air_term_args(Term),
            case ((is_list(Targs) andalso Targs =/= []) andalso
                al_null(al_cdr(Targs)) andalso
                (xa_air_v_op_tag(al_car(Targs)) =:= 'blk-ref') andalso
                al_null(xa_air_v_op_arg2(al_car(Targs)))) of
                true -> maps:get(xa_air_v_op_arg1(al_car(Targs)), Blkidx, nil);
                false -> nil
            end;
        false -> nil
    end.

%% Follows a chain of single-predecessor parameterless unconditional jumps from head block b, absorbing each target.
xa_air_opt_l_sc_merge_chain(B, CurTerm, CurCold, CurHasCe, RevAcc, Blocks, BlksM, Blkidx, InCntM, AbnormalM, HasCeM, Absorbed, MergedAny) ->
    Tid = case al_truthy(CurHasCe) of
        true -> nil;
        false -> xa_air_opt_l_sc_jump_target_id(CurTerm, Blkidx)
    end,
    case ((Tid =:= nil orelse Tid =:= []) orelse
        (Tid =:= 0) orelse
        (Tid =:= B) orelse
        maps:is_key(Tid, Absorbed) orelse
        maps:is_key(Tid, AbnormalM) orelse
        (not (maps:get(Tid, InCntM, nil) =:= 1))) of
        true -> [RevAcc, CurTerm, Absorbed, MergedAny];
        false ->
            Tblk = xa_air_opt_l_sc_blk_at(Tid, Blocks, BlksM),
            Tparams = xa_air_blk_params(Tblk),
            Tattrs = xa_air_blk_attrs(Tblk),
            Ti = xa_air_blk_insts(Tblk),
            PredNonempty = case al_truthy(MergedAny) of
                true -> (is_list(RevAcc) andalso RevAcc =/= []);
                false -> (al_len(xa_air_blk_insts(xa_air_opt_l_sc_blk_at(B, Blocks, BlksM))) > 0)
            end,
            case ((not (Tparams =:= nil orelse Tparams =:= [])) orelse
                (not al_truthy(xa_air_opt_l_sc_merge_attrs_ok_p(Tattrs, CurCold))) orelse
                (al_truthy(PredNonempty) andalso al_truthy(xa_air_opt_l_sc_starts_pinned_p(Ti)))) of
                true -> [RevAcc, CurTerm, Absorbed, MergedAny];
                false ->
                    BaseRev = case al_truthy(MergedAny) of
                        true -> RevAcc;
                        false ->
                            Bi = xa_air_blk_insts(xa_air_opt_l_sc_blk_at(B, Blocks, BlksM)),
                            xa_air_opt_vec_to_rev_list(Bi, 0, al_len(Bi), nil)
                    end,
                    Nrev = xa_air_opt_vec_to_rev_list(Ti, 0, al_len(Ti), BaseRev),
                    xa_air_opt_l_sc_merge_chain(
                        B,
                        xa_air_blk_term(Tblk),
                        CurCold,
                        maps:is_key(Tid, HasCeM),
                        Nrev,
                        Blocks,
                        BlksM,
                        Blkidx,
                        InCntM,
                        AbnormalM,
                        HasCeM,
                        al_put(Absorbed, Tid, true),
                        true
                    )
            end
    end.

%% Merges single-predecessor unconditional-jump blocks in forward RPO order (always starting at chain heads).
xa_air_opt_l_sc_merge_rpo(Rpo, Blocks, BlksM, Blkidx, InCntM, AbnormalM, HasCeM, MergedM, Absorbed) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> al_cons(MergedM, Absorbed);
        false ->
            B = al_car(Rpo),
            case maps:is_key(B, Absorbed) of
                true ->
                    xa_air_opt_l_sc_merge_rpo(
                        al_cdr(Rpo),
                        Blocks,
                        BlksM,
                        Blkidx,
                        InCntM,
                        AbnormalM,
                        HasCeM,
                        MergedM,
                        Absorbed
                    );
                false ->
                    Blk = xa_air_opt_l_sc_blk_at(B, Blocks, BlksM),
                    ColdP = xa_air_opt_tags_has_p(xa_air_blk_attrs(Blk), "cold"),
                    Mc = xa_air_opt_l_sc_merge_chain(
                        B,
                        xa_air_blk_term(Blk),
                        ColdP,
                        maps:is_key(B, HasCeM),
                        nil,
                        Blocks,
                        BlksM,
                        Blkidx,
                        InCntM,
                        AbnormalM,
                        HasCeM,
                        Absorbed,
                        nil
                    ),
                    case al_null(al_nth(3, Mc)) of
                        true ->
                            xa_air_opt_l_sc_merge_rpo(
                                al_cdr(Rpo),
                                Blocks,
                                BlksM,
                                Blkidx,
                                InCntM,
                                AbnormalM,
                                HasCeM,
                                MergedM,
                                Absorbed
                            );
                        false ->
                            Nblk = xa_air_mk_blk(
                                B,
                                xa_air_blk_name(Blk),
                                xa_air_blk_params(Blk),
                                xa_air_list_to_vec(lists:reverse(al_nth(0, Mc))),
                                al_nth(1, Mc),
                                xa_air_blk_attrs(Blk)
                            ),
                            xa_air_opt_l_sc_merge_rpo(
                                al_cdr(Rpo),
                                Blocks,
                                BlksM,
                                Blkidx,
                                InCntM,
                                AbnormalM,
                                HasCeM,
                                al_put(MergedM, B, Nblk),
                                al_nth(2, Mc)
                            )
                    end
            end
    end.

%% Compacts surviving reachable, non-absorbed blocks contiguously from 0 while recording old-to-new IDs and blkidx.
xa_air_opt_l_sc_compact_loop(Blocks, B, Nb, RpoNum, BlksM, MergedM, Absorbed, NextId, Acc, Blkidx, IdMap) ->
    case (B >= Nb) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), Blkidx, IdMap];
        false -> case (((B =:= 0) orelse al_truthy(xa_air_opt_rn_has(RpoNum, B))) andalso
            (not maps:is_key(B, Absorbed))) of
            true -> Mb = maps:get(B, MergedM, nil),
            Blk0 = case (not (Mb =:= nil orelse Mb =:= [])) of
                true -> Mb;
                false -> xa_air_opt_l_sc_blk_at(B, Blocks, BlksM)
            end,
            Bname = xa_air_blk_name(Blk0),
            Nblk = case (xa_air_blk_id(Blk0) =:= NextId) of
                true -> Blk0;
                false ->
                    xa_air_mk_blk(
                        NextId,
                        Bname,
                        xa_air_blk_params(Blk0),
                        xa_air_blk_insts(Blk0),
                        xa_air_blk_term(Blk0),
                        xa_air_blk_attrs(Blk0)
                    )
            end,
            xa_air_opt_l_sc_compact_loop(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                RpoNum,
                BlksM,
                MergedM,
                Absorbed,
                al_wrap((NextId + 1)),
                al_cons(Nblk, Acc),
                al_put(Blkidx, Bname, NextId),
                case (IdMap =:= nil orelse IdMap =:= []) of
                    true -> nil;
                    false -> al_put(IdMap, B, NextId)
                end
            );
            false -> xa_air_opt_l_sc_compact_loop(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                RpoNum,
                BlksM,
                MergedM,
                Absorbed,
                NextId,
                Acc,
                Blkidx,
                IdMap
            )
        end
    end.

%% Runs AIR-L trivial/loop-invariant block-parameter elimination, single-predecessor jump block merging,
%% and unreachable-block compaction; returns (blocks blkidx changed rpo-pair).
xa_air_opt_l_simp_cfg_core(Blocks, OrigBlocks, Blkidx, Valtbl, RrOpt, HasHnd, HasHcase) ->
    Nb = al_len(Blocks),
    case (Nb =< 1) of
        true ->
            [
                Blocks,
                Blkidx,
                nil,
                case (Nb =:= 1) of
                    true -> al_cons([0], al_put(#{}, 0, 0));
                    false -> nil
                end
            ];
        false ->
            Rr = case (RrOpt =:= nil orelse RrOpt =:= []) of
                true -> xa_air_opt_blks_rpo_opt(Blocks, Blkidx, HasHnd);
                false -> RrOpt
            end,
            Rpo = al_car(Rr),
            RpoNum = al_cdr(Rr),
            Sc = xa_air_opt_l_sc_scan_rpo(
                Rpo,
                Blocks,
                Blkidx,
                case HasHnd of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> HasHcase end,
                #{},
                #{},
                #{},
                #{}
            ),
            InEdgesM = al_nth(0, Sc),
            InCntM = al_nth(1, Sc),
            AbnormalM = al_nth(2, Sc),
            HasCeM = al_nth(3, Sc),
            Rw = case (al_truthy(HasHnd) orelse al_truthy(HasHcase)) of
                true -> nil;
                false -> xa_air_opt_l_pair_first(Blocks, Blkidx, InCntM, Valtbl)
            end,
            Bs = case (Rw =:= nil orelse Rw =:= []) of
                true -> Blocks;
                false -> xa_air_opt_h_merge_blks(Blocks, 0, Nb, Rw, nil)
            end,
            Rr1 = case (Rw =:= nil orelse Rw =:= []) of
                true -> Rr;
                false -> xa_air_opt_blks_rpo_opt(Bs, Blkidx, nil)
            end,
            Rpo1 = al_car(Rr1),
            Rn1 = al_cdr(Rr1),
            MutM = xa_air_opt_l_sc_build_mut_set(OrigBlocks, InEdgesM, Valtbl),
            El = xa_air_opt_l_sc_find_elim(
                Rpo1,
                Bs,
                OrigBlocks,
                InEdgesM,
                AbnormalM,
                Rn1,
                Valtbl,
                MutM,
                #{},
                #{},
                #{}
            ),
            DropM = al_nth(0, El),
            NewBpM = al_nth(1, El),
            Subst = al_nth(2, El),
            BlksM = case (al_len(DropM) =:= 0) of
                true -> #{};
                false -> xa_air_opt_l_sc_apply_rpo(Rpo1, Bs, DropM, NewBpM, Subst, #{})
            end,
            Mr = xa_air_opt_l_sc_merge_rpo(Rpo1, Bs, BlksM, Blkidx, InCntM, AbnormalM, HasCeM, #{}, #{}),
            MergedM = al_car(Mr),
            Absorbed = al_cdr(Mr),
            HasUnreach = (xa_air_opt_rn_count(Rn1) < Nb),
            case ((al_len(DropM) =:= 0) andalso (al_len(MergedM) =:= 0) andalso (not al_truthy(HasUnreach))) of
                true -> [Bs, Blkidx, (not (Rw =:= nil orelse Rw =:= [])), Rr1];
                false ->
                    Cp = xa_air_opt_l_sc_compact_loop(
                        Bs,
                        0,
                        Nb,
                        Rn1,
                        BlksM,
                        MergedM,
                        Absorbed,
                        0,
                        nil,
                        #{},
                        xa_air_opt_idm_init(Nb)
                    ),
                    Nblks = al_nth(0, Cp),
                    Nblkidx = al_nth(1, Cp),
                    IdMap = xa_air_opt_idm_table(Nb, Rn1, Absorbed, al_nth(2, Cp)),
                    Nrpo = xa_air_opt_remap_rpo(Rpo1, IdMap, nil),
                    NrpoNum = xa_air_opt_rpo_rank(Nrpo, al_len(Nblks)),
                    [Nblks, Nblkidx, true, al_cons(Nrpo, NrpoNum)]
            end
    end.

%% Extracts `(cond-var h-id c-id)` from a 0-arg `br` terminator between two distinct non-self blocks, else nil.
xa_air_opt_l_fd_br(Blk, B, Blkidx) ->
    Term = xa_air_blk_term(Blk),
    case ((Term =:= nil orelse Term =:= []) orelse
        (not (begin
            O = xa_air_term_op(Term),
            case is_list(O) of
                true -> O;
                false -> al_str(O)
            end
        end =:= "br"))) of
        true -> nil;
        false ->
            Targs = xa_air_term_args(Term),
            C = al_nth(0, Targs),
            Tr = al_nth(1, Targs),
            Fr = al_nth(2, Targs),
            case ((xa_air_v_op_tag(C) =:= var) andalso
                (xa_air_v_op_tag(Tr) =:= 'blk-ref') andalso
                al_null(xa_air_v_op_arg2(Tr)) andalso
                (xa_air_v_op_tag(Fr) =:= 'blk-ref') andalso
                al_null(xa_air_v_op_arg2(Fr))) of
                true ->
                    Hi = maps:get(xa_air_v_op_arg1(Tr), Blkidx, nil),
                    Ci = maps:get(xa_air_v_op_arg1(Fr), Blkidx, nil),
                    case ((not (Hi =:= nil orelse Hi =:= [])) andalso
                        (not (Ci =:= nil orelse Ci =:= [])) andalso
                        (not (Hi =:= Ci)) andalso
                        (not (Hi =:= B)) andalso
                        (not (Ci =:= B)) andalso
                        (Hi > 0) andalso
                        (Ci > 0)) of
                        true -> [xa_air_v_op_arg1(C), Hi, Ci];
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Extracts `(tgt-id . edge-args)` from an unconditional `jump` terminator, else nil.
xa_air_opt_l_fd_jump(Blk, Blkidx) ->
    Term = xa_air_blk_term(Blk),
    case ((Term =:= nil orelse Term =:= []) orelse
        (not (begin
            O = xa_air_term_op(Term),
            case is_list(O) of
                true -> O;
                false -> al_str(O)
            end
        end =:= "jump"))) of
        true -> nil;
        false ->
            R = al_car(xa_air_term_args(Term)),
            case (xa_air_v_op_tag(R) =:= 'blk-ref') of
                true ->
                    Tid = maps:get(xa_air_v_op_arg1(R), Blkidx, nil),
                    case ((not (Tid =:= nil orelse Tid =:= [])) andalso (Tid > 0)) of
                        true -> al_cons(Tid, xa_air_v_op_arg2(R));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Fast zero-map probe checking whether any block in `blocks` starts two consecutive diamond shapes
%% `P->(h1,c1)->j1->(h2,c2)->j2` whose join `j1` has at most 3 instructions.
xa_air_opt_l_fd_has_cand_p(Blocks, B, Nb, Blkidx) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Br1 = xa_air_opt_l_fd_br(al_at(Blocks, B), B, Blkidx),
            case (Br1 =:= nil orelse Br1 =:= []) of
                true -> xa_air_opt_l_fd_has_cand_p(Blocks, al_wrap((B + 1)), Nb, Blkidx);
                false ->
                    J1a = xa_air_opt_l_fd_jump(al_at(Blocks, al_nth(1, Br1)), Blkidx),
                    J1b = case (J1a =:= nil orelse J1a =:= []) of
                        true -> nil;
                        false -> xa_air_opt_l_fd_jump(al_at(Blocks, al_nth(2, Br1)), Blkidx)
                    end,
                    case ((not (J1b =:= nil orelse J1b =:= [])) andalso (al_car(J1a) =:= al_car(J1b))) of
                        true ->
                            Bj1 = al_at(Blocks, al_car(J1a)),
                            Br2 = case (al_len(xa_air_blk_insts(Bj1)) =< 3) of
                                true -> xa_air_opt_l_fd_br(Bj1, al_car(J1a), Blkidx);
                                false -> nil
                            end,
                            case (Br2 =:= nil orelse Br2 =:= []) of
                                true -> xa_air_opt_l_fd_has_cand_p(Blocks, al_wrap((B + 1)), Nb, Blkidx);
                                false ->
                                    J2a = xa_air_opt_l_fd_jump(al_at(Blocks, al_nth(1, Br2)), Blkidx),
                                    J2b = case (J2a =:= nil orelse J2a =:= []) of
                                        true -> nil;
                                        false -> xa_air_opt_l_fd_jump(al_at(Blocks, al_nth(2, Br2)), Blkidx)
                                    end,
                                    case ((not (J2b =:= nil orelse J2b =:= [])) andalso (al_car(J2a) =:= al_car(J2b))) of
                                        true -> true;
                                        false -> xa_air_opt_l_fd_has_cand_p(Blocks, al_wrap((B + 1)), Nb, Blkidx)
                                    end
                            end;
                        false -> xa_air_opt_l_fd_has_cand_p(Blocks, al_wrap((B + 1)), Nb, Blkidx)
                    end
            end
    end.

%% Tail-recursive counting worklist: `ops` is the operand list being scanned and `rest` the stack of operand lists
%% suspended at a nested blk-ref or sw-arm, keeping the nested walk free of non-tail direct self-recursion.
xa_air_opt_l_fd_use_ops_wl(Ops, Rest, Want, Um) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true ->
            case (Rest =:= nil orelse Rest =:= []) of
                true -> Um;
                false -> xa_air_opt_l_fd_use_ops_wl(al_car(Rest), al_cdr(Rest), Want, Um)
            end;
        false ->
            O = al_car(Ops),
            Tg = case (is_list(O) andalso O =/= []) of
                true -> al_car(O);
                false -> nil
            end,
            case (Tg =:= var) of
                true -> Nm = al_nth(1, O),
                case ((not (Want =:= nil orelse Want =:= [])) andalso (not maps:is_key(Nm, Want))) of
                    true -> xa_air_opt_l_fd_use_ops_wl(al_cdr(Ops), Rest, Want, Um);
                    false ->
                        C = maps:get(Nm, Um, nil),
                        xa_air_opt_l_fd_use_ops_wl(
                            al_cdr(Ops),
                            Rest,
                            Want,
                            al_put(Um, Nm, case (C =:= nil orelse C =:= []) of
                                true -> 1;
                                false -> al_wrap((C + 1))
                            end)
                        )
                end;
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_opt_l_fd_use_ops_wl(al_nth(2, O), al_cons(al_cdr(Ops), Rest), Want, Um);
                    false -> case ((Tg =:= 'sw-arm') andalso al_pairp(al_nth(2, O)) andalso (al_car(al_nth(2, O)) =:= 'blk-ref')) of
                        true -> xa_air_opt_l_fd_use_ops_wl(al_nth(2, al_nth(2, O)), al_cons(al_cdr(Ops), Rest), Want, Um);
                        false -> xa_air_opt_l_fd_use_ops_wl(al_cdr(Ops), Rest, Want, Um)
                    end
                end
            end
    end.

%% Increments SSA var use counts in `um` for an operand list (only for vars in `want` when `want` is non-nil).
xa_air_opt_l_fd_use_ops(Ops, Want, Um) ->
    xa_air_opt_l_fd_use_ops_wl(Ops, nil, Want, Um).

%% Records canonical unattributed `l.eq`/`l.ne` definitions in `eq-m` across one block's instructions.
xa_air_opt_l_fd_scan_eq(Insts, I, N, EqM) ->
    case (I >= N) of
        true -> EqM;
        false ->
            Ins = al_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Dsts = xa_air_inst_dsts(Ins),
            Args = xa_air_inst_args(Ins),
            Eq1 = case ((is_list(Dsts) andalso Dsts =/= []) andalso
                al_null(al_cdr(Dsts)) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                ((Op =:= "l.eq") orelse (Op =:= "l.ne")) andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args))) of
                true ->
                    K = xa_air_opt_gvn_test_key(Op, al_nth(0, Args), al_nth(1, Args)),
                    case (K =:= nil orelse K =:= []) of
                        true -> EqM;
                        false -> al_put(EqM, xa_air_v_dst_name(al_car(Dsts)), K)
                    end;
                false -> EqM
            end,
            xa_air_opt_l_fd_scan_eq(Insts, al_wrap((I + 1)), N, Eq1)
    end.

%% Adds single-dst names of `insts` to `want` so global use counting ignores unrelated SSA variables.
xa_air_opt_l_fd_add_want(Insts, I, N, Want) ->
    case (I >= N) of
        true -> Want;
        false ->
            Dsts = xa_air_inst_dsts(al_at(Insts, I)),
            xa_air_opt_l_fd_add_want(
                Insts,
                al_wrap((I + 1)),
                N,
                case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                    true -> al_put(Want, xa_air_v_dst_name(al_car(Dsts)), true);
                    false -> Want
                end
            )
    end.

%% Counts incoming terminator edges into each block id.
xa_air_opt_l_fd_incnt_ops(Ops, Blkidx, Ic) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Ic;
        false ->
            O = al_car(Ops),
            Tg = case (is_list(O) andalso O =/= []) of
                true -> al_car(O);
                false -> nil
            end,
            Bref = case (Tg =:= 'blk-ref') of
                true -> O;
                false -> case ((Tg =:= 'sw-arm') andalso al_pairp(al_nth(2, O)) andalso (al_car(al_nth(2, O)) =:= 'blk-ref')) of
                    true -> al_nth(2, O);
                    false -> nil
                end
            end,
            Tid = case (Bref =:= nil orelse Bref =:= []) of
                true -> nil;
                false -> maps:get(al_nth(1, Bref), Blkidx, nil)
            end,
            xa_air_opt_l_fd_incnt_ops(
                al_cdr(Ops),
                Blkidx,
                case (Tid =:= nil orelse Tid =:= []) of
                    true -> Ic;
                    false ->
                        C = maps:get(Tid, Ic, nil),
                        al_put(Ic, Tid, case (C =:= nil orelse C =:= []) of
                    true -> 1;
                    false -> al_wrap((C + 1))
                end)
                end
            )
    end.

%% Pass 1: builds `in-cnt-m` and `eq-def-m` across all blocks without counting unrelated SSA variable uses.
xa_air_opt_l_fd_analyze1(Blocks, B, Nb, Blkidx, Ic, EqM) ->
    case (B >= Nb) of
        true -> al_cons(Ic, EqM);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            xa_air_opt_l_fd_analyze1(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                xa_air_opt_l_fd_incnt_ops(Targs, Blkidx, Ic),
                xa_air_opt_l_fd_scan_eq(Insts, 0, al_len(Insts), EqM)
            )
    end.

%% Collects dst names of candidate diamond joins `j1` whose branch condition matches their predecessor diamond's,
%% returning `(want . any-candidate)` so a 0-instruction `j1` still reports a candidate and fusion stays local.
xa_air_opt_l_fd_collect_want(Blocks, B, Nb, Blkidx, Ic, EqM, Want, Cand) ->
    case (B >= Nb) of
        true -> al_cons(Want, Cand);
        false ->
            Br1 = xa_air_opt_l_fd_br(al_at(Blocks, B), B, Blkidx),
            case (Br1 =:= nil orelse Br1 =:= []) of
                true -> xa_air_opt_l_fd_collect_want(Blocks, al_wrap((B + 1)), Nb, Blkidx, Ic, EqM, Want, Cand);
                false ->
                    H1 = al_nth(1, Br1),
                    C1b = al_nth(2, Br1),
                    J1a = case ((maps:get(H1, Ic, nil) =:= 1) andalso (maps:get(C1b, Ic, nil) =:= 1)) of
                        true -> xa_air_opt_l_fd_jump(al_at(Blocks, H1), Blkidx);
                        false -> nil
                    end,
                    J1b = case (J1a =:= nil orelse J1a =:= []) of
                        true -> nil;
                        false -> xa_air_opt_l_fd_jump(al_at(Blocks, C1b), Blkidx)
                    end,
                    case ((not (J1b =:= nil orelse J1b =:= [])) andalso
                        (al_car(J1a) =:= al_car(J1b)) andalso
                        (maps:get(al_car(J1a), Ic, nil) =:= 2)) of
                        true ->
                            J1 = al_car(J1a),
                            Bj1 = al_at(Blocks, J1),
                            J1i = xa_air_blk_insts(Bj1),
                            Br2 = case (al_len(J1i) =< 3) of
                                true -> xa_air_opt_l_fd_br(Bj1, J1, Blkidx);
                                false -> nil
                            end,
                            case ((not (Br2 =:= nil orelse Br2 =:= [])) andalso
                                al_truthy(xa_air_opt_l_fd_same_cond_p(al_nth(0, Br1), al_nth(0, Br2), EqM))) of
                                true ->
                                    xa_air_opt_l_fd_collect_want(
                                        Blocks,
                                        al_wrap((B + 1)),
                                        Nb,
                                        Blkidx,
                                        Ic,
                                        EqM,
                                        xa_air_opt_l_fd_add_want(J1i, 0, al_len(J1i), Want),
                                        true
                                    );
                                false -> xa_air_opt_l_fd_collect_want(Blocks, al_wrap((B + 1)), Nb, Blkidx, Ic, EqM, Want, Cand)
                            end;
                        false -> xa_air_opt_l_fd_collect_want(Blocks, al_wrap((B + 1)), Nb, Blkidx, Ic, EqM, Want, Cand)
                    end
            end
    end.

%% Counts uses inside one block's instruction range `i..n`, restricted to the tiny `want` set of
%% candidate join-block SSA values so unrelated variables never enter the count map.
xa_air_opt_l_fd_count_want_insts(Insts, I, N, Want, Um) ->
    case (I >= N) of
        true -> Um;
        false ->
            xa_air_opt_l_fd_count_want_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Want,
                xa_air_opt_l_fd_use_ops(xa_air_inst_args(al_at(Insts, I)), Want, Um)
            )
    end.

%% Counts uses across all blocks restricted to `want`.
xa_air_opt_l_fd_count_want(Blocks, B, Nb, Want, Um) ->
    case (B >= Nb) of
        true -> Um;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            U1 = xa_air_opt_l_fd_count_want_insts(Insts, 0, al_len(Insts), Want, Um),
            Term = xa_air_blk_term(Blk),
            xa_air_opt_l_fd_count_want(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Want,
                case (Term =:= nil orelse Term =:= []) of
                    true -> U1;
                    false -> xa_air_opt_l_fd_use_ops(xa_air_term_args(Term), Want, U1)
                end
            )
    end.

%% Counts only candidate join definitions used by an arm; unrelated SSA values need no counts.
xa_air_opt_l_fd_blk_uses(Blk, Want) ->
    Insts = xa_air_blk_insts(Blk),
    U1 = xa_air_opt_l_fd_count_want_insts(Insts, 0, al_len(Insts), Want, #{}),
    Term = xa_air_blk_term(Blk),
    case (Term =:= nil orelse Term =:= []) of
        true -> U1;
        false -> xa_air_opt_l_fd_use_ops(xa_air_term_args(Term), Want, U1)
    end.

%% Partitions `j1`'s instructions into `(h-insts . c-insts)` (dropping the redundant `br` condition `c2`),
%% returning nil if any instruction has effects or escapes beyond a single successor arm (`h2` or `c2b`).
xa_air_opt_l_fd_split_j1(Insts, I, N, C2, Um, Uh2, Uc2, HAcc, CAcc) ->
    case (I >= N) of
        true -> al_cons(lists:reverse(HAcc), lists:reverse(CAcc));
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            D0 = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            case (D0 =:= nil orelse D0 =:= []) of
                true -> nil;
                false -> case ((D0 =:= C2) andalso (maps:get(D0, Um, nil) =:= 1)) of
                    true -> xa_air_opt_l_fd_split_j1(Insts, al_wrap((I + 1)), N, C2, Um, Uh2, Uc2, HAcc, CAcc);
                    false -> case (not (al_null(xa_air_inst_attrs(Ins)) andalso al_truthy(xa_air_opt_dce_pure_fast_p(Op)))) of
                        true -> nil;
                        false -> Tot = maps:get(D0, Um, nil),
                        Nh = maps:get(D0, Uh2, nil),
                        Nc = maps:get(D0, Uc2, nil),
                        case ((not (Nc =:= nil orelse Nc =:= [])) andalso (Nh =:= nil orelse Nh =:= []) andalso (Tot =:= Nc)) of
                            true -> xa_air_opt_l_fd_split_j1(Insts, al_wrap((I + 1)), N, C2, Um, Uh2, Uc2, HAcc, al_cons(Ins, CAcc));
                            false -> case ((not (Nh =:= nil orelse Nh =:= [])) andalso (Nc =:= nil orelse Nc =:= []) andalso (Tot =:= Nh)) of
                                true -> xa_air_opt_l_fd_split_j1(Insts, al_wrap((I + 1)), N, C2, Um, Uh2, Uc2, al_cons(Ins, HAcc), CAcc);
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Builds substitution map `param-name -> arg-op` from block parameters and edge arguments.
xa_air_opt_l_fd_subst_map(Params, Args, Sm) ->
    case ((Params =:= nil orelse Params =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> Sm;
        false ->
            xa_air_opt_l_fd_subst_map(
                al_cdr(Params),
                al_cdr(Args),
                al_put(Sm, xa_air_v_param_name(al_car(Params)), al_car(Args))
            )
    end.

%% Appends vector `v` of instructions onto reverse accumulator `acc` (optionally substituting with `sm`).
xa_air_opt_l_fd_append_vec(V, I, N, Sm, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(V, I),
            xa_air_opt_l_fd_append_vec(
                V,
                al_wrap((I + 1)),
                N,
                Sm,
                al_cons(case (Sm =:= nil orelse Sm =:= []) of
                    true -> Ins;
                    false -> xa_air_opt_subst_inst(Ins, Sm)
                end, Acc)
            )
    end.

%% Appends list `ls` of instructions onto reverse accumulator `acc` (optionally substituting with `sm`).
xa_air_opt_l_fd_append_list(Ls, Sm, Acc) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Ls),
            xa_air_opt_l_fd_append_list(
                al_cdr(Ls),
                Sm,
                al_cons(case (Sm =:= nil orelse Sm =:= []) of
                    true -> Ins;
                    false -> xa_air_opt_subst_inst(Ins, Sm)
                end, Acc)
            )
    end.

%% Substitutes an operand list with `sm` (or returns `args` unchanged when `sm` is nil).
xa_air_opt_l_fd_subst_ops(Args, Sm, Acc) ->
    case (Sm =:= nil orelse Sm =:= []) of
        true -> Args;
        false -> case (Args =:= nil orelse Args =:= []) of
            true -> lists:reverse(Acc);
            false -> xa_air_opt_l_fd_subst_ops(al_cdr(Args), Sm, al_cons(xa_air_opt_subst_op(al_car(Args), Sm), Acc))
        end
    end.

%% True when two branch condition vars `c1` and `c2` are provably identical (`eq` or same pure `l.eq`/`l.ne` key).
xa_air_opt_l_fd_same_cond_p(C1, C2, EqM) ->
    case (C1 =:= C2) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                K1 = maps:get(C1, EqM, nil),
                ((not (K1 =:= nil orelse K1 =:= [])) andalso (K1 =:= maps:get(C2, EqM, nil)))
            end
    end.

%% True when a block has no handler or loop-header attribute.
xa_air_opt_l_fd_plain_blk_p(Blk) ->
    A = xa_air_blk_attrs(Blk),
    ((not al_truthy(xa_air_opt_tags_has_p(A, "handler"))) andalso
        (not al_truthy(xa_air_opt_tags_has_p(A, "loop-header")))).

%% Looks up current version of block `id` in `blks-m` fallback `blocks`.
xa_air_opt_l_fd_get_blk(Id, Blocks, BlksM) ->
    B = maps:get(Id, BlksM, nil),
    case (B =:= nil orelse B =:= []) of
        true -> al_at(Blocks, Id);
        false -> B
    end.

%% True when every edge argument in `args` is a `'var` operand (preserving var-only ops and `h.refine` dominance).
xa_air_opt_l_fd_all_vars_p(Args) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false -> case (xa_air_v_op_tag(al_car(Args)) =:= var) of
            true -> xa_air_opt_l_fd_all_vars_p(al_cdr(Args));
            false -> nil
        end
    end.

%% Rejects a join parameter whose value cannot be carried across the second diamond's arms once fused:
%% a `ptr` param would be re-read after an intervening safepoint (Rule P1) and any non-droppable fact
%% (`unique`, `young`, arena/immutable ownership) stops holding once the incoming value outlives the join.
xa_air_opt_l_fd_param_fusable_p(P) ->
    ((not al_truthy(xa_air_v_type_is_p(xa_air_v_param_type(P), "ptr"))) andalso
        (not al_truthy(xa_air_opt_l_sc_protected_fact_p(xa_air_v_param_facts(P))))).

%% Gates a join's whole parameter list for fusion, symmetric with `xa-air-opt-l-sc-params-loop`'s rejections.
xa_air_opt_l_fd_params_fusable_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_opt_l_fd_param_fusable_p(al_car(Ps))) of
            true -> xa_air_opt_l_fd_params_fusable_p(al_cdr(Ps));
            false -> nil
        end
    end.

%% True when an instruction ends the lifetime of a value a fused arm would carry past it: `h.arena.exit`
%% kills every val of the closing arena region and a consuming reuse op invalidates its unique operand.
xa_air_opt_l_fd_kills_carried_p(Ins) ->
    Op0 = xa_air_inst_op(Ins),
    Opstr = case is_list(Op0) of
        true -> Op0;
        false -> al_str(Op0)
    end,
    case (Opstr =:= "h.arena.exit") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not ((xa_air_v_op_flags(xa_air_op_info(Opstr)) band 64) =:= 0)) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_air_v_is_consuming_p(Ins)
            end
    end.

%% Scans `insts[i..n)` for any instruction that would kill a join-parameter value carried into the fused terminator.
xa_air_opt_l_fd_kills_carried_insts_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_air_opt_l_fd_kills_carried_p(al_at(Insts, I))) of
            true -> true;
            false -> xa_air_opt_l_fd_kills_carried_insts_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% True when either second-diamond arm kills a value that the join parameters would carry to the new terminator.
xa_air_opt_l_fd_arms_kill_p(H2i, C2i) ->
    case xa_air_opt_l_fd_kills_carried_insts_p(H2i, 0, al_len(H2i)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_opt_l_fd_kills_carried_insts_p(C2i, 0, al_len(C2i))
    end.

%% Attempts to fuse consecutive same-condition diamonds starting at header `p` (`c1`, `h1`, `c1b` -> `j1` -> ...).
%% Returns `(list blks-m dead-m fused-p)`.
xa_air_opt_l_fd_fuse_from(P, C1, H1, C1b, Blocks, Blkidx, Ic, Um, EqM, BlksM, DeadM, Fused) ->
    Bh1 = xa_air_opt_l_fd_get_blk(H1, Blocks, BlksM),
    Bc1 = xa_air_opt_l_fd_get_blk(C1b, Blocks, BlksM),
    J1a = xa_air_opt_l_fd_jump(Bh1, Blkidx),
    J1b = case (J1a =:= nil orelse J1a =:= []) of
        true -> nil;
        false -> xa_air_opt_l_fd_jump(Bc1, Blkidx)
    end,
    case ((J1b =:= nil orelse J1b =:= []) orelse (not (al_car(J1a) =:= al_car(J1b)))) of
        true -> [BlksM, DeadM, Fused];
        false ->
            J1 = al_car(J1a),
            Bj1 = xa_air_opt_l_fd_get_blk(J1, Blocks, BlksM),
            J1i = xa_air_blk_insts(Bj1),
            Br2 = case ((J1 =:= P) orelse
                (J1 =:= H1) orelse
                (J1 =:= C1b) orelse
                maps:is_key(J1, DeadM) orelse
                (al_len(J1i) > 3) orelse
                (not (maps:get(J1, Ic, nil) =:= 2)) orelse
                (not al_truthy(xa_air_opt_l_fd_plain_blk_p(Bj1)))) of
                true -> nil;
                false -> xa_air_opt_l_fd_br(Bj1, J1, Blkidx)
            end,
            case ((Br2 =:= nil orelse Br2 =:= []) orelse
                (not al_truthy(xa_air_opt_l_fd_same_cond_p(C1, al_nth(0, Br2), EqM)))) of
                true -> [BlksM, DeadM, Fused];
                false ->
                    C2 = al_nth(0, Br2),
                    H2 = al_nth(1, Br2),
                    C2b = al_nth(2, Br2),
                    Bh2 = xa_air_opt_l_fd_get_blk(H2, Blocks, BlksM),
                    Bc2 = xa_air_opt_l_fd_get_blk(C2b, Blocks, BlksM),
                    J2a = case (maps:is_key(H2, DeadM) orelse
                        maps:is_key(C2b, DeadM) orelse
                        maps:is_key(H2, BlksM) orelse
                        maps:is_key(C2b, BlksM) orelse
                        (H2 =:= P) orelse
                        (H2 =:= H1) orelse
                        (H2 =:= C1b) orelse
                        (C2b =:= P) orelse
                        (C2b =:= H1) orelse
                        (C2b =:= C1b) orelse
                        (not (maps:get(H2, Ic, nil) =:= 1)) orelse
                        (not (maps:get(C2b, Ic, nil) =:= 1)) orelse
                        al_pairp(xa_air_blk_params(Bh2)) orelse
                        al_pairp(xa_air_blk_params(Bc2)) orelse
                        (not al_truthy(xa_air_opt_l_fd_plain_blk_p(Bh2))) orelse
                        (not al_truthy(xa_air_opt_l_fd_plain_blk_p(Bc2)))) of
                        true -> nil;
                        false -> xa_air_opt_l_fd_jump(Bh2, Blkidx)
                    end,
                    J2b = case (J2a =:= nil orelse J2a =:= []) of
                        true -> nil;
                        false -> xa_air_opt_l_fd_jump(Bc2, Blkidx)
                    end,
                    case ((J2b =:= nil orelse J2b =:= []) orelse (not (al_car(J2a) =:= al_car(J2b)))) of
                        true -> [BlksM, DeadM, Fused];
                        false ->
                            J2 = al_car(J2a),
                            Bj2 = xa_air_opt_l_fd_get_blk(J2, Blocks, BlksM),
                            J1p = xa_air_blk_params(Bj1),
                            J2p = xa_air_blk_params(Bj2),
                            case (maps:is_key(J2, DeadM) orelse
                                maps:is_key(J2, BlksM) orelse
                                (J2 =:= P) orelse
                                (J2 =:= H1) orelse
                                (J2 =:= C1b) orelse
                                (J2 =:= J1) orelse
                                (J2 =:= H2) orelse
                                (J2 =:= C2b) orelse
                                (not (maps:get(J2, Ic, nil) =:= 2)) orelse
                                (not al_truthy(xa_air_opt_l_fd_plain_blk_p(Bj2))) orelse
                                (not (xa_list_len(J1p) =:= xa_list_len(al_cdr(J1a)))) orelse
                                (not (xa_list_len(J1p) =:= xa_list_len(al_cdr(J1b)))) orelse
                                (not (xa_list_len(J2p) =:= xa_list_len(al_cdr(J2a)))) orelse
                                (not (xa_list_len(J2p) =:= xa_list_len(al_cdr(J2b)))) orelse
                                al_truthy(xa_air_opt_l_sc_starts_pinned_p(xa_air_blk_insts(Bh2))) orelse
                                al_truthy(xa_air_opt_l_sc_starts_pinned_p(xa_air_blk_insts(Bc2))) orelse
                                ((is_list(J1p) andalso J1p =/= []) andalso
                                    ((not al_truthy(xa_air_opt_l_fd_params_fusable_p(J1p))) orelse
                                        al_truthy(xa_air_opt_l_fd_arms_kill_p(xa_air_blk_insts(Bh2), xa_air_blk_insts(Bc2))) orelse
                                        (not (al_truthy(xa_air_opt_l_fd_all_vars_p(al_cdr(J1a))) andalso
                                            al_truthy(xa_air_opt_l_fd_all_vars_p(al_cdr(J1b)))))))) of
                                true -> [BlksM, DeadM, Fused];
                                false ->
                                    Ni = al_len(J1i),
                                    Sp = case (Ni =:= 0) of
                                        true -> [nil];
                                        false ->
                                            xa_air_opt_l_fd_split_j1(
                                                J1i,
                                                0,
                                                Ni,
                                                C2,
                                                Um,
                                                xa_air_opt_l_fd_blk_uses(Bh2, Um),
                                                xa_air_opt_l_fd_blk_uses(Bc2, Um),
                                                nil,
                                                nil
                                            )
                                    end,
                                    case (Sp =:= nil orelse Sp =:= []) of
                                        true -> [BlksM, DeadM, Fused];
                                        false ->
                                            SmH = case (J1p =:= nil orelse J1p =:= []) of
                                                true -> nil;
                                                false -> xa_air_opt_l_fd_subst_map(J1p, al_cdr(J1a), #{})
                                            end,
                                            SmC = case (J1p =:= nil orelse J1p =:= []) of
                                                true -> nil;
                                                false -> xa_air_opt_l_fd_subst_map(J1p, al_cdr(J1b), #{})
                                            end,
                                            H1i = xa_air_blk_insts(Bh1),
                                            H2i = xa_air_blk_insts(Bh2),
                                            C1i = xa_air_blk_insts(Bc1),
                                            C2i = xa_air_blk_insts(Bc2),
                                            Nh1i = xa_air_list_to_vec(
                                                lists:reverse(xa_air_opt_l_fd_append_vec(
                                                    H2i,
                                                    0,
                                                    al_len(H2i),
                                                    SmH,
                                                    xa_air_opt_l_fd_append_list(
                                                        al_car(Sp),
                                                        SmH,
                                                        xa_air_opt_l_fd_append_vec(H1i, 0, al_len(H1i), nil, nil)
                                                    )
                                                ))
                                            ),
                                            Nc1i = xa_air_list_to_vec(
                                                lists:reverse(xa_air_opt_l_fd_append_vec(
                                                    C2i,
                                                    0,
                                                    al_len(C2i),
                                                    SmC,
                                                    xa_air_opt_l_fd_append_list(
                                                        al_cdr(Sp),
                                                        SmC,
                                                        xa_air_opt_l_fd_append_vec(C1i, 0, al_len(C1i), nil, nil)
                                                    )
                                                ))
                                            ),
                                            J2name = xa_air_blk_name(Bj2),
                                            Nh1args = xa_append_fast(al_cdr(J1a), xa_air_opt_l_fd_subst_ops(al_cdr(J2a), SmH, nil)),
                                            Nc1args = xa_append_fast(al_cdr(J1b), xa_air_opt_l_fd_subst_ops(al_cdr(J2b), SmC, nil)),
                                            Nh1 = xa_air_mk_blk(
                                                xa_air_blk_id(Bh1),
                                                xa_air_blk_name(Bh1),
                                                nil,
                                                Nh1i,
                                                xa_air_mk_term("jump", [['blk-ref', J2name, Nh1args]], xa_air_term_src(xa_air_blk_term(Bh1)), nil),
                                                xa_air_blk_attrs(Bh1)
                                            ),
                                            Nc1 = xa_air_mk_blk(
                                                xa_air_blk_id(Bc1),
                                                xa_air_blk_name(Bc1),
                                                nil,
                                                Nc1i,
                                                xa_air_mk_term("jump", [['blk-ref', J2name, Nc1args]], xa_air_term_src(xa_air_blk_term(Bc1)), nil),
                                                xa_air_blk_attrs(Bc1)
                                            ),
                                            Nj2 = xa_air_mk_blk(
                                                xa_air_blk_id(Bj2),
                                                J2name,
                                                xa_append_fast(J1p, J2p),
                                                xa_air_blk_insts(Bj2),
                                                xa_air_blk_term(Bj2),
                                                xa_air_blk_attrs(Bj2)
                                            ),
                                            Bm1 = al_put(al_put(al_put(BlksM, H1, Nh1), C1b, Nc1), J2, Nj2),
                                            Dm1 = al_put(al_put(al_put(DeadM, J1, true), H2, true), C2b, true),
                                            xa_air_opt_l_fd_fuse_from(P, C1, H1, C1b, Blocks, Blkidx, Ic, Um, EqM, Bm1, Dm1, true)
                                    end
                            end
                    end
            end
    end.

%% Drives consecutive same-condition diamond fusion across all blocks `b..nb`.
xa_air_opt_l_fd_loop(Blocks, B, Nb, Blkidx, Ic, Um, EqM, BlksM, DeadM, Chg) ->
    case (B >= Nb) of
        true -> al_cons(BlksM, Chg);
        false -> case maps:is_key(B, DeadM) of
            true -> xa_air_opt_l_fd_loop(Blocks, al_wrap((B + 1)), Nb, Blkidx, Ic, Um, EqM, BlksM, DeadM, Chg);
            false -> Blk = xa_air_opt_l_fd_get_blk(B, Blocks, BlksM),
            Br = xa_air_opt_l_fd_br(Blk, B, Blkidx),
            case (Br =:= nil orelse Br =:= []) of
                true -> xa_air_opt_l_fd_loop(Blocks, al_wrap((B + 1)), Nb, Blkidx, Ic, Um, EqM, BlksM, DeadM, Chg);
                false ->
                    H1 = al_nth(1, Br),
                    C1b = al_nth(2, Br),
                    Bh1 = xa_air_opt_l_fd_get_blk(H1, Blocks, BlksM),
                    Bc1 = xa_air_opt_l_fd_get_blk(C1b, Blocks, BlksM),
                    case (maps:is_key(H1, DeadM) orelse
                        maps:is_key(C1b, DeadM) orelse
                        (not (maps:get(H1, Ic, nil) =:= 1)) orelse
                        (not (maps:get(C1b, Ic, nil) =:= 1)) orelse
                        al_pairp(xa_air_blk_params(Bh1)) orelse
                        al_pairp(xa_air_blk_params(Bc1)) orelse
                        (not al_truthy(xa_air_opt_l_fd_plain_blk_p(Bh1))) orelse
                        (not al_truthy(xa_air_opt_l_fd_plain_blk_p(Bc1)))) of
                        true -> xa_air_opt_l_fd_loop(Blocks, al_wrap((B + 1)), Nb, Blkidx, Ic, Um, EqM, BlksM, DeadM, Chg);
                        false ->
                            Fr = xa_air_opt_l_fd_fuse_from(B, al_nth(0, Br), H1, C1b, Blocks, Blkidx, Ic, Um, EqM, BlksM, DeadM, nil),
                            xa_air_opt_l_fd_loop(
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                Blkidx,
                                Ic,
                                Um,
                                EqM,
                                al_nth(0, Fr),
                                al_nth(1, Fr),
                                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(2, Fr) end
                            )
                    end
            end
        end
    end.

%% Rebuilds the block vector applying fused diamond updates from `blks-m`.
xa_air_opt_l_fd_rebuild(Blocks, B, Nb, BlksM, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            U = maps:get(B, BlksM, nil),
            xa_air_opt_l_fd_rebuild(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                BlksM,
                al_cons(case (U =:= nil orelse U =:= []) of
                    true -> al_at(Blocks, B);
                    false -> U
                end, Acc)
            )
    end.

%% Fuses consecutive same-condition AIR-L diamonds (such as repeated `vec-ref` mutable-vs-immutable kind checks)
%% into a single branch with straight-line hot loads and a unified cold fallback; zero-map fast exit when absent.
xa_air_opt_l_fuse_diamonds_core(Blocks, Blkidx, HasHnd, HasHcase) ->
    Nb = al_len(Blocks),
    case (al_truthy(HasHnd) orelse
        al_truthy(HasHcase) orelse
        (Nb < 7) orelse
        (not al_truthy(xa_air_opt_l_fd_has_cand_p(Blocks, 0, Nb, Blkidx)))) of
        true -> [Blocks];
        false ->
            An = xa_air_opt_l_fd_analyze1(Blocks, 0, Nb, Blkidx, #{}, #{}),
            Ic = al_car(An),
            EqM = al_cdr(An),
            Wr = xa_air_opt_l_fd_collect_want(Blocks, 0, Nb, Blkidx, Ic, EqM, #{}, nil),
            Want = al_car(Wr),
            case al_null(al_cdr(Wr)) of
                true -> [Blocks];
                false ->
                    Um = case (al_len(Want) =:= 0) of
                        true -> #{};
                        false -> xa_air_opt_l_fd_count_want(Blocks, 0, Nb, Want, #{})
                    end,
                    Lr = xa_air_opt_l_fd_loop(Blocks, 0, Nb, Blkidx, Ic, Um, EqM, #{}, #{}, nil),
                    case al_null(al_cdr(Lr)) of
                        true -> [Blocks];
                        false -> al_cons(xa_air_opt_l_fd_rebuild(Blocks, 0, Nb, al_car(Lr), nil), true)
                    end
            end
    end.

%% Kind-Contradicted Guard Folding
%% Defining instruction of SSA value `vname` from its valtbl block/index, or nil for params and unknown names.
xa_air_opt_l_kgf_def(Vname, Valtbl, Blocks) ->
    Ve = xa_air_v_val_entry(Vname, Valtbl),
    case (Ve =:= nil orelse Ve =:= []) of
        true -> nil;
        false ->
            Db = al_nth(3, Ve),
            Di = al_nth(4, Ve),
            case (is_number(Db) andalso
                is_number(Di) andalso
                (Db >= 0) andalso
                (Di >= 0) andalso
                (Db < al_len(Blocks))) of
                true ->
                    Insts = xa_air_blk_insts(al_at(Blocks, Db)),
                    case (Di < xa_air_v_ninsts(Insts)) of
                        true -> xa_air_v_inst_at(Insts, Di);
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Mnemonic string of an instruction whose op may be a string or a symbol ("" for nil).
xa_air_opt_l_kgf_op(Ins) ->
    case (Ins =:= nil orelse Ins =:= []) of
        true -> "";
        false ->
            Op = xa_air_inst_op(Ins),
            case is_list(Op) of
                true -> Op;
                false -> al_str(Op)
            end
    end.

%% `(var-name . imm)` for a two-operand list holding one SSA var and one `imm-i` in either order, else nil.
xa_air_opt_l_kgf_var_imm(Args) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_null(al_cdr(al_cdr(Args)))) of
        true ->
            A = al_car(Args),
            B = al_nth(1, Args),
            case ((xa_air_v_op_tag(A) =:= var) andalso (xa_air_v_op_tag(B) =:= 'imm-i')) of
                true -> al_cons(xa_air_v_op_arg1(A), xa_air_v_op_arg1(B));
                false -> case ((xa_air_v_op_tag(B) =:= var) andalso (xa_air_v_op_tag(A) =:= 'imm-i')) of
                    true -> al_cons(xa_air_v_op_arg1(B), xa_air_v_op_arg1(A));
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Base SSA name of a raw tag-5 header read `(l.load (type i64) x (i -5))`, or nil for any other load.
xa_air_opt_l_kgf_hdr_base(Args) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_pairp(al_cdr(al_cdr(Args))) andalso
        al_null(al_cdr(al_cdr(al_cdr(Args)))) andalso
        (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type') andalso
        (al_str(xa_air_v_op_arg1(al_car(Args))) =:= "i64") andalso
        (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
        (xa_air_v_op_tag(al_nth(2, Args)) =:= 'imm-i') andalso
        (xa_air_v_op_arg1(al_nth(2, Args)) =:= -5)) of
        true -> xa_air_v_op_arg1(al_nth(1, Args));
        false -> nil
    end.

%% True when integer `x` is one of the subtag codes in `xs`.
xa_air_opt_l_kgf_memq(X, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (X =:= al_car(Xs)) of
            true -> true;
            false -> xa_air_opt_l_kgf_memq(X, al_cdr(Xs))
        end
    end.

%% True when every value admitted by kind spec `spec` (xa-air-h2l-kind-spec, the representation test `h.is`/`h.check`
%% lower to) fails a guard comparing the masked low tag (`mask` 7) or header subtag (`mask` 248) with `want`. A family
%% kind admits each of its members: "vec" and "struct" cover subtags 104, 120 and 152 (raw structs pass `vec` checks
%% and keep their raw subtag through `vec-set`), so a raw-struct predicate on a `vec` value never folds.
xa_air_opt_l_kgf_contra_p(Spec, Mask, Want) ->
    case (not (is_list(Spec) andalso Spec =/= [])) of
        true -> nil;
        false -> case (Mask =:= 7) of
            true -> case (al_car(Spec) =:= tag) of
                true -> (not (al_cdr(Spec) =:= Want));
                false -> case (al_car(Spec) =:= subtags) of
                    true -> (not (Want =:= 5));
                    false -> case (al_car(Spec) =:= word) of
                        true -> (not ((al_cdr(Spec) band 7) =:= Want));
                        false -> nil
                    end
                end
            end;
            false -> ((al_car(Spec) =:= subtags) andalso (not al_truthy(xa_air_opt_l_kgf_memq(Want, al_cdr(Spec)))))
        end
    end.

%% Static value of branch condition `cname` when it is an H-to-L fast-path guard that the tested value's `kind`
%% fact (the verifier's h.refine chain lookup) contradicts: `(l.eq (l.and (l.val.bits x) 7) tag)` or
%% `(l.eq (l.and (l.load i64 x -5) 248) subtag)` gives 'false (`l.ne` gives 'true); nil otherwise.
xa_air_opt_l_kgf_cond(Cname, Valtbl, Blocks) ->
    Ci = xa_air_opt_l_kgf_def(Cname, Valtbl, Blocks),
    Cop = xa_air_opt_l_kgf_op(Ci),
    IsEq = (Cop =:= "l.eq"),
    case (not (al_truthy(IsEq) orelse (Cop =:= "l.ne"))) of
        true -> nil;
        false ->
            Vk = xa_air_opt_l_kgf_var_imm(xa_air_inst_args(Ci)),
            case (Vk =:= nil orelse Vk =:= []) of
                true -> nil;
                false ->
                    Mi = xa_air_opt_l_kgf_def(al_car(Vk), Valtbl, Blocks),
                    Mk = case (xa_air_opt_l_kgf_op(Mi) =:= "l.and") of
                        true -> xa_air_opt_l_kgf_var_imm(xa_air_inst_args(Mi));
                        false -> nil
                    end,
                    Mask = case (Mk =:= nil orelse Mk =:= []) of
                        true -> nil;
                        false -> al_cdr(Mk)
                    end,
                    Si = case ((Mask =:= 7) orelse (Mask =:= 248)) of
                        true -> xa_air_opt_l_kgf_def(al_car(Mk), Valtbl, Blocks);
                        false -> nil
                    end,
                    Sop = xa_air_opt_l_kgf_op(Si),
                    Sargs = case (Si =:= nil orelse Si =:= []) of
                        true -> nil;
                        false -> xa_air_inst_args(Si)
                    end,
                    X = case ((Mask =:= 7) andalso
                        (Sop =:= "l.val.bits") andalso
                        (is_list(Sargs) andalso Sargs =/= []) andalso
                        al_null(al_cdr(Sargs)) andalso
                        (xa_air_v_op_tag(al_car(Sargs)) =:= var)) of
                        true -> xa_air_v_op_arg1(al_car(Sargs));
                        false -> case ((Mask =:= 248) andalso (Sop =:= "l.load")) of
                            true -> xa_air_opt_l_kgf_hdr_base(Sargs);
                            false -> nil
                        end
                    end,
                    Kf = case (X =:= nil orelse X =:= []) of
                        true -> nil;
                        false -> xa_air_v_chain_get_fact_loop(X, "kind", Valtbl, Blocks, #{}, 0)
                    end,
                    Spec = case ((Kf =:= nil orelse Kf =:= []) orelse (not is_list(al_cdr(Kf)))) of
                        true -> nil;
                        false -> xa_air_h2l_kind_spec(al_cdr(Kf))
                    end,
                    Contra = xa_air_opt_l_kgf_contra_p(Spec, Mask, al_cdr(Vk)),
                    case (not al_truthy(Contra)) of
                        true -> nil;
                        false -> case al_truthy(IsEq) of
                            true -> '$alien:sym:false';
                            false -> '$alien:sym:true'
                        end
                    end
            end
    end.

%% Collects `(block-index . folded-term)` for every `br` on a kind-contradicted guard (nil when none folds).
xa_air_opt_l_kgf_scan(Blocks, B, Nb, Valtbl, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Term = xa_air_blk_term(al_at(Blocks, B)),
            Args = case ((not (Term =:= nil orelse Term =:= [])) andalso (al_str(xa_air_term_op(Term)) =:= "br")) of
                true -> xa_air_term_args(Term);
                false -> nil
            end,
            COp = case (is_list(Args) andalso Args =/= []) of
                true -> al_car(Args);
                false -> nil
            end,
            Cv = case (xa_air_v_op_tag(COp) =:= var) of
                true -> xa_air_opt_l_kgf_cond(xa_air_v_op_arg1(COp), Valtbl, Blocks);
                false -> nil
            end,
            xa_air_opt_l_kgf_scan(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Valtbl,
                case (Cv =:= nil orelse Cv =:= []) of
                    true -> Acc;
                    false -> al_cons(al_cons(B, xa_air_opt_cfold_term(Term, al_put(#{}, xa_air_v_op_arg1(COp), Cv))), Acc)
                end
            )
    end.

%% Copies the block vector, replacing the terminator of each block listed in `fm` (a block-index -> term map).
xa_air_opt_l_kgf_rebuild(Blocks, B, Nb, Fm, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Nt = maps:get(B, Fm, nil),
            xa_air_opt_l_kgf_rebuild(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Fm,
                al_cons(case (Nt =:= nil orelse Nt =:= []) of
                    true -> Blk;
                    false ->
                        xa_air_mk_blk(
                            xa_air_blk_id(Blk),
                            xa_air_blk_name(Blk),
                            xa_air_blk_params(Blk),
                            xa_air_blk_insts(Blk),
                            Nt,
                            xa_air_blk_attrs(Blk)
                        )
                end, Acc)
            )
    end.

%% Converts a `(block-index . term)` list into a block-index -> term map.
xa_air_opt_l_kgf_pairs_map(Fl, M) ->
    case (Fl =:= nil orelse Fl =:= []) of
        true -> M;
        false -> xa_air_opt_l_kgf_pairs_map(al_cdr(Fl), al_put(M, al_car(al_car(Fl)), al_cdr(al_car(Fl))))
    end.

%% Folds fast-path guards whose tested tag or header subtag contradicts the operand's kind fact into jumps to the
%% generic path, so statically dead inline fast paths (fixed-offset loads past the known kind's bounds, e.g. `at`
%% on a map or a symbol-key `get` with an f64 key) are pruned before the AIR verifier sees them. Only contradicted
%% guards fold, never a passing one, so every surviving path keeps its dynamic checks. A folding function is cleaned
%% (xa-air-opt-l-cfg-dce) at once, so a guard block left with only its dead test empties into a pass-through the main
%% pipeline threads away; a surviving empty block would reach the backend as an orphan label after its branch
%% threading, which the ACR post-RA CFG check must treat as a possible landing-pad root.
xa_air_opt_l_kind_guard_fold(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    case (Nb =< 1) of
        true -> Fn;
        false ->
            Fl = xa_air_opt_l_kgf_scan(Blocks, 0, Nb, xa_air_fn_valtbl(Fn), nil),
            case (Fl =:= nil orelse Fl =:= []) of
                true -> Fn;
                false ->
                    xa_air_opt_l_cfg_dce(
                        xa_air_opt_rebuild_fn(
                            Fn,
                            xa_air_opt_l_kgf_rebuild(Blocks, 0, Nb, xa_air_opt_l_kgf_pairs_map(Fl, #{}), nil)
                        )
                    )
            end
    end.

%% Public AIR-L Entry Points
%% Main AIR-L pipeline: kind-contradicted guard folding, strength reduction, jump threading, sandbox/pos constant
%% folding, CFG/param simplification, availability GVN, consecutive same-condition diamond fusion, post-GVN CFG
%% merge when edges changed, pruning, DCE, and alloc coalescing, then on `-O2` (`loop-opt`) functions cold-path f64
%% box sinking (xa-air-opt-licm-sink-fn), branchless f64 min/max fusion (xa-air-opt-l-fminmax-fn), natural-loop
%% invariant code motion (xa-air-opt-licm-fn), on `loop-opt` functions the counted-loop pass (xa-air-opt-loop-fn) and
%% straight-line bounds-check window coalescing (xa-air-opt-bw-fn), writable-flag threading between chained in-place
%% FBIP updates (xa-air-opt-pwf-fn) and back-edge identity trampoline collapse (xa-air-opt-lv-id-tramp-fn, final CFG);
%% W13-C first drops stale peer facts (xa-air-wproof-peer-drop) and last revalidates (or demotes) `wproof` sites.
xa_air_opt_l_fn_pre(Fn0) ->
    WasmP = xa_air_v_has_attr_p(xa_air_fn_attrs(Fn0), "tgt-wasm"),
    F0 = xa_air_opt_l_alg_fold_fn(xa_air_opt_l_ifconv_fn(xa_air_opt_l_fminmax_fn(xa_air_opt_l_str_bypass_fn(xa_air_opt_l_unswitch_fn(xa_air_opt_licm_sink_fn(xa_air_opt_l_bswap_fn(xa_air_opt_l_fn_core(xa_air_wproof_peer_drop(Fn0))))))))),
    F1 = xa_air_opt_licm_fn(xa_air_opt_licm_vsum_fn(F0)),
    Caps1 = xa_air_fn_caps(F1),
    F2 = case ((not (F1 =:= F0)) andalso
        is_number(Caps1) andalso
        (not ((Caps1 band 512) =:= 0)) andalso
        (not (al_len(xa_air_fn_blocks(F1)) =:= al_len(xa_air_fn_blocks(F0))))) of
        true -> xa_air_opt_l_fn_core(F1);
        false -> F1
    end,
    F3 = case al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(F2), "opt-size")) of
        true -> xa_air_opt_l_o2_pre(F2);
        false -> xa_air_opt_bw_fn(xa_air_opt_loop_fn(xa_air_opt_l_o2_pre(xa_air_opt_l_unroll_scan_fn(F2))))
    end,
    xa_air_opt_l_o2_post_pre(
        case al_truthy(WasmP) of
            true -> F3;
            false -> xa_air_opt_l_cse_imm64_fn(xa_air_opt_l_hoist_imm64_fn(F3))
        end
    ).

xa_air_opt_l_fn(Fn0) ->
    xa_air_opt_l_fn_post(xa_air_opt_l_fn_pre(Fn0)).

%% The AIR-L cleanup pipeline of xa-air-opt-l-fn without loop-invariant code motion; exact f64 constant folding and
%% strength reduction (xa-air-opt-kb-f64-fn) and the known-bits pass (xa-air-opt-kb-fn) run first, so strength
%% reduction folds the branches they decide.
xa_air_opt_l_fn_core(Fn0) ->
    Fn = xa_word_l_cse_addc_fn(xa_air_opt_l_dom_prop_fn(xa_air_opt_kd_fn(xa_air_opt_kb_fn(xa_air_opt_kb_f64_fn(xa_air_opt_l_kind_guard_fold(xa_dws_airl_unbox_locals(Fn0))))))),
    Blocks0 = xa_air_fn_blocks(Fn),
    Valtbl0 = xa_air_fn_valtbl(Fn),
    Blkidx0 = xa_air_fn_blkidx(Fn),
    Nb = al_len(Blocks0),
    HasHnd = case (Nb =< 1) of
        true -> nil;
        false -> xa_air_opt_has_handler_p(Blocks0, 0, Nb)
    end,
    Sr = xa_air_opt_l_sr_with_rpo_opt(Blocks0, Valtbl0, Blkidx0, HasHnd),
    SrBlks = al_nth(0, Sr),
    SrChg = al_nth(1, Sr),
    SrRr = al_nth(2, Sr),
    HasHcase = al_nth(3, Sr),
    Tr = case (Nb =< 1) of
        true -> [SrBlks];
        false -> xa_air_opt_l_jump_thread_core_opt(SrBlks, HasHcase)
    end,
    Rr0 = case (al_truthy(al_cdr(Tr)) orelse al_truthy(HasHcase)) of
        true -> nil;
        false -> SrRr
    end,
    Sp = case (Nb =< 1) of
        true -> [al_car(Tr)];
        false -> xa_air_opt_l_sb_pos_core(al_car(Tr), Blkidx0, Rr0, HasHnd, HasHcase)
    end,
    SpBlks = al_car(Sp),
    SpNb = al_len(SpBlks),
    SpGrown = (not (SpNb =:= Nb)),
    Blkidx1 = case al_truthy(SpGrown) of
        true -> xa_air_opt_l_build_blkidx(SpBlks, 0, SpNb, #{});
        false -> Blkidx0
    end,
    Valtbl1 = case al_truthy(SpGrown) of
        true ->
            Vr1 = xa_air_opt_rebuild_vt_loop(SpBlks, 0, SpNb, #{}, nil, 0),
            case (Vr1 =:= nil orelse Vr1 =:= []) of
                true -> Valtbl0;
                false -> al_nth(0, Vr1)
            end;
        false -> Valtbl0
    end,
    Sp2 = case al_truthy(al_cdr(Sp)) of
        true -> xa_air_opt_l_sb_pos_core(SpBlks, Blkidx1, nil, HasHnd, HasHcase);
        false -> [SpBlks]
    end,
    SpBlks2a = al_car(Sp2),
    Sp2aNb = al_len(SpBlks2a),
    Sp2Grown = (not (Sp2aNb =:= SpNb)),
    Blkidx2a = case al_truthy(Sp2Grown) of
        true -> xa_air_opt_l_build_blkidx(SpBlks2a, 0, Sp2aNb, #{});
        false -> Blkidx1
    end,
    Sp3 = case al_truthy(Sp2Grown) of
        true -> xa_air_opt_l_sb_pos_core(SpBlks2a, Blkidx2a, nil, HasHnd, HasHcase);
        false -> [SpBlks2a]
    end,
    SpBlks2 = al_car(Sp3),
    Sp2Nb = al_len(SpBlks2),
    Sp3Grown = (not (Sp2Nb =:= Sp2aNb)),
    Blkidx2 = case al_truthy(Sp3Grown) of
        true -> xa_air_opt_l_build_blkidx(SpBlks2, 0, Sp2Nb, #{});
        false -> Blkidx2a
    end,
    Valtbl2 = case (al_truthy(Sp2Grown) orelse al_truthy(Sp3Grown)) of
        true ->
            Vr2 = xa_air_opt_rebuild_vt_loop(SpBlks2, 0, Sp2Nb, #{}, nil, 0),
            case (Vr2 =:= nil orelse Vr2 =:= []) of
                true -> Valtbl1;
                false -> al_nth(0, Vr2)
            end;
        false -> Valtbl1
    end,
    Tr0 = case (al_truthy(al_cdr(Sp)) orelse al_truthy(al_cdr(Sp2)) orelse al_truthy(al_cdr(Sp3))) of
        true -> xa_air_opt_l_jump_thread_core_opt(SpBlks2, HasHcase);
        false -> [SpBlks2]
    end,
    Rr1 = case (al_truthy(al_cdr(Sp)) orelse al_truthy(al_cdr(Sp2)) orelse al_truthy(al_cdr(Sp3))) of
        true -> nil;
        false -> Rr0
    end,
    Sc0 = case (Sp2Nb =< 1) of
        true ->
            [
                al_car(Tr0),
                Blkidx2,
                nil,
                case (Sp2Nb =:= 1) of
                    true -> al_cons([0], al_put(#{}, 0, 0));
                    false -> nil
                end
            ];
        false ->
            xa_air_opt_l_simp_cfg_core(
                al_car(Tr0),
                Blocks0,
                Blkidx2,
                Valtbl2,
                Rr1,
                case HasHnd of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> HasHcase end,
                HasHcase
            )
    end,
    O2P = xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "loop-opt"),
    Sc = case (al_truthy(O2P) andalso al_truthy(al_nth(2, Sc0)) andalso (al_len(al_nth(0, Sc0)) > 1)) of
        true ->
            xa_air_opt_l_sc_sr_cascade(
                al_nth(0, Sc0),
                al_nth(1, Sc0),
                Valtbl2,
                al_nth(3, Sc0),
                HasHnd,
                HasHcase,
                true,
                6
            );
        false -> Sc0
    end,
    ScBlks = al_nth(0, Sc),
    ScBlkidx = al_nth(1, Sc),
    ScChg = al_nth(2, Sc),
    ScRr = al_nth(3, Sc),
    Valtbl3 = case (Sc =:= Sc0) of
        true -> Valtbl2;
        false ->
            Vr3 = xa_air_opt_rebuild_vt_loop(ScBlks, 0, al_len(ScBlks), #{}, nil, 0),
            case (Vr3 =:= nil orelse Vr3 =:= []) of
                true -> Valtbl2;
                false -> al_nth(0, Vr3)
            end
    end,
    Gv = xa_air_opt_gvn_jt_v(ScBlks, ScBlkidx, ScRr, nil, Valtbl3, HasHnd, HasHcase, O2P),
    Tr1 = case al_truthy(al_nth(2, Gv)) of
        true -> xa_air_opt_l_jump_thread_core_opt(al_car(Gv), HasHcase);
        false -> [al_car(Gv)]
    end,
    Fd = xa_air_opt_l_fuse_diamonds_core(al_car(Tr1), ScBlkidx, HasHnd, HasHcase),
    Pr = xa_air_opt_prune_unreachable_with_rpo(
        al_car(Fd),
        ScBlkidx,
        case (al_truthy(al_cdr(Tr1)) orelse al_truthy(al_cdr(Fd))) of
            true -> nil;
            false -> al_nth(3, Gv)
        end
    ),
    Dr0 = xa_air_opt_dce_after_prune(
        Pr,
        case HasHnd of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> HasHcase end
    ),
    Tr2 = case (al_truthy(al_cdr(Dr0)) andalso
        (al_truthy(al_cdr(Tr)) orelse al_truthy(al_cdr(Tr0)) orelse al_truthy(al_cdr(Tr1)))) of
        true -> xa_air_opt_l_jump_thread_core_opt(al_car(Dr0), HasHcase);
        false -> [al_car(Dr0)]
    end,
    Pr2 = case al_truthy(al_cdr(Tr2)) of
        true -> xa_air_opt_prune_unreachable_with_rpo(al_car(Tr2), al_nth(1, Pr), nil);
        false -> [al_car(Dr0), al_nth(1, Pr), nil]
    end,
    Dr = al_cons(al_nth(0, Pr2), case al_cdr(Dr0) of
    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
    _ ->
        case al_cdr(Tr2) of
            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
            _ ->
                al_nth(2, Pr2)
        end
end),
    Pc = case (al_truthy(O2P) andalso
        al_truthy(al_nth(2, Gv)) andalso
        al_truthy(al_cdr(Dr)) andalso
        al_truthy(xa_air_opt_l_can_cascade_p(al_car(Dr), 1, al_len(al_car(Dr))))) of
        true -> xa_air_opt_l_post_dce_cascade(al_car(Dr), al_nth(1, Pr2), nil, HasHnd, HasHcase, 2);
        false -> [al_car(Dr), al_nth(1, Pr2), nil]
    end,
    Cr = xa_air_opt_l_coalesce_blks(al_nth(0, Pc), 0, al_len(al_nth(0, Pc)), nil, nil),
    case (al_truthy(SrChg) orelse
        al_truthy(al_cdr(Tr)) orelse
        al_truthy(al_cdr(Sp)) orelse
        al_truthy(al_cdr(Tr0)) orelse
        al_truthy(ScChg) orelse
        al_truthy(al_nth(1, Gv)) orelse
        al_truthy(al_cdr(Tr1)) orelse
        al_truthy(al_cdr(Fd)) orelse
        al_truthy(al_nth(2, Pr)) orelse
        al_truthy(al_cdr(Dr)) orelse
        al_truthy(al_nth(2, Pc))) of
        true -> Nfn = xa_air_opt_rebuild_fn_bi(Fn, al_car(Cr), al_nth(1, Pc)),
        case (al_truthy(O2P) andalso
            (al_truthy(SrChg) orelse al_truthy(al_nth(2, Gv)) orelse al_truthy(al_nth(2, Pc)))) of
            true ->
                Dfn = xa_air_opt_l_dom_prop_fn(Nfn),
                case (Dfn =:= Nfn) of
                    true -> Nfn;
                    false -> xa_air_opt_l_cfg_dce(Dfn)
                end;
            false -> Nfn
        end;
        false -> case al_truthy(al_cdr(Cr)) of
            true -> xa_air_mk_fn(
                xa_air_fn_name(Fn),
                xa_air_fn_params(Fn),
                xa_air_fn_rets(Fn),
                xa_air_fn_effects(Fn),
                xa_air_fn_caps(Fn),
                al_car(Cr),
                Valtbl0,
                xa_air_fn_valord(Fn),
                Blkidx0,
                xa_air_fn_attrs(Fn)
            );
            false -> Fn
        end
    end.

%% Applies the per-function AIR-L optimization pipeline across a module's function list.
xa_air_opt_l_fns_loop(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_l_fns_loop(al_cdr(Fns), al_cons(xa_air_opt_l_fn(al_car(Fns)), Acc))
    end.

%% Public AIR-L module optimizer entry point: optimizes all functions and recomputes effect fixpoints.
xa_air_opt_l_mod(Lmod) ->
    case (not ((is_list(Lmod) andalso Lmod =/= []) andalso (al_car(Lmod) =:= 'air-mod'))) of
        true -> xa_air_err("xa-air-opt-l-mod: expected air-mod record");
        false ->
            Fns0 = xa_air_opt_kd_mod_pass(xa_air_mod_funcs(Lmod), xa_air_mod_data(Lmod)),
            Fns0b = xa_air_ptw_mod_pass_safe(xa_air_opt_l_fns_pre_loop(Fns0, nil), xa_air_mod_data(Lmod)),
            Fns1 = xa_air_ptw_post_fns_data(Fns0b, xa_air_mod_data(Lmod)),
            PrivP = xa_air_v_has_attr_p(xa_air_mod_attrs(Lmod), "privileged"),
            Fns = xa_air_l_fix_effects_opts(Fns1, PrivP),
            xa_air_ok(xa_air_mk_mod(xa_air_mod_name(Lmod), xa_air_mod_data(Lmod), Fns, xa_air_mod_attrs(Lmod)))
    end.

%% Computes constant byte offset `k * sc + disp` when `idx` is a constant i64 and result fits signed 32-bit.
% local
xa_air_opt_l_idx_const_disp(IdxOp, ScOp, DispOp, Ci64M) ->
    Kc = xa_air_opt_l_op_const_i64(IdxOp, Ci64M),
    case ((Kc =:= nil orelse Kc =:= []) orelse (not (xa_air_v_op_tag(ScOp) =:= 'imm-i'))) of
        true -> nil;
        false ->
            K = al_cdr(Kc),
            Sc = xa_air_v_op_arg1(ScOp),
            D = case (DispOp =:= nil orelse DispOp =:= []) of
                true -> 0;
                false -> case (xa_air_v_op_tag(DispOp) =:= 'imm-i') of
                    true -> xa_air_v_op_arg1(DispOp);
                    false -> nil
                end
            end,
            case ((D =:= nil orelse D =:= []) orelse
                (not is_number(K)) orelse
                (not is_number(Sc)) orelse
                (not is_number(D)) orelse
                ((D > 0) andalso (K < 0)) orelse
                (K < -2147483648) orelse
                (K > 2147483647) orelse
                (Sc < 1) orelse
                (Sc > 8)) of
                true -> nil;
                false ->
                    Comb = ((K * Sc) + D),
                    case ((Comb >= -2147483648) andalso (Comb =< 2147483647)) of
                        true -> al_cons(true, Comb);
                        false -> nil
                    end
            end
    end.

%% Folds `(l.loadx (type T) base (i k) (i sc) [(i d)])` to `(l.load (type T) base (i k*sc+d))`.
xa_air_opt_l_fold_loadx_inst(Dsts, Args, Facts, Isrc, Attrs, Ci64M) ->
    N = xa_list_len(Args),
    case ((N < 4) orelse (N > 5) orelse (not (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-type'))) of
        true -> nil;
        false ->
            C = xa_air_opt_l_idx_const_disp(
                al_nth(2, Args),
                al_nth(3, Args),
                case (N =:= 5) of
                    true -> al_nth(4, Args);
                    false -> nil
                end,
                Ci64M
            ),
            case (C =:= nil orelse C =:= []) of
                true -> nil;
                false ->
                    xa_air_mk_inst(
                        Dsts,
                        "l.load",
                        [al_nth(0, Args), al_nth(1, Args), ['imm-i', al_cdr(C)]],
                        Facts,
                        Isrc,
                        Attrs
                    )
            end
    end.

%% Folds `(l.storex (type T) base (i k) (i sc) [(i d)] val)` to `(l.store (type T) base (i k*sc+d) val)`.
xa_air_opt_l_fold_storex_inst(Args, Facts, Isrc, Attrs, Ci64M) ->
    N = xa_list_len(Args),
    case ((N < 5) orelse (N > 6) orelse (not (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-type'))) of
        true -> nil;
        false ->
            C = xa_air_opt_l_idx_const_disp(
                al_nth(2, Args),
                al_nth(3, Args),
                case (N =:= 6) of
                    true -> al_nth(4, Args);
                    false -> nil
                end,
                Ci64M
            ),
            ValOp = case (N =:= 6) of
                true -> al_nth(5, Args);
                false -> al_nth(4, Args)
            end,
            case (C =:= nil orelse C =:= []) of
                true -> nil;
                false ->
                    xa_air_mk_inst(
                        nil,
                        "l.store",
                        [al_nth(0, Args), al_nth(1, Args), ['imm-i', al_cdr(C)], ValOp],
                        Facts,
                        Isrc,
                        Attrs
                    )
            end
    end.

%% Handles void instructions in `xa-air-opt-l-sr-insts`: tracks f64 box stores, folds const-idx `l.storex` -> `l.store`.
xa_air_opt_l_sr_void_inst(Insts, I, N, Valtbl, Blocks, Tag0M, Ci64M, Cb1M, NotB1M, DefM, Subst, Ext, TmpId, Acc, Chg, Iop, Iargs, Ifacts, Isrc, Iattrs, Ins, SubChg, Fit61M, AllocM, FstoreM) ->
    Opstr = case is_list(Iop) of
        true -> Iop;
        false -> al_str(Iop)
    end,
    Nalloc = case (Opstr =:= "h.case") of
        true ->
            al_put(case (AllocM =:= nil orelse AllocM =:= []) of
    true -> #{};
    false -> AllocM
end, "__hcase__", true);
        false -> AllocM
    end,
    Nfstore = case (Opstr =:= "l.store") of
        true -> xa_air_opt_l_update_fstore(Iargs, Valtbl, Nalloc);
        false -> case ((not (FstoreM =:= nil orelse FstoreM =:= [])) andalso
            al_truthy(xa_air_opt_l_sr_kills_mem_p(Ins))) of
            true -> nil;
            false -> FstoreM
        end
    end,
    Next = case ((Nfstore =:= FstoreM) andalso (Nalloc =:= AllocM)) of
        true -> Ext;
        false -> [Fit61M, Nalloc, Nfstore]
    end,
    Sxf0 = case (Opstr =:= "l.storex") of
        true -> xa_air_opt_l_fold_storex_inst(Iargs, Ifacts, Isrc, Iattrs, Ci64M);
        false -> nil
    end,
    Sxf = case ((Sxf0 =:= nil orelse Sxf0 =:= []) andalso (Opstr =:= "l.storex")) of
        true -> xa_word_l_fold_storex_add(Iargs, Ifacts, Isrc, Iattrs, DefM);
        false -> Sxf0
    end,
    Ins1 = case (Sxf =:= nil orelse Sxf =:= []) of
        true -> Ins;
        false -> Sxf
    end,
    Schg1 = case SubChg of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (not (Sxf =:= nil orelse Sxf =:= []))
    end,
    xa_air_opt_l_sr_insts(
        Insts,
        al_wrap((I + 1)),
        N,
        Valtbl,
        Blocks,
        Tag0M,
        Ci64M,
        Cb1M,
        NotB1M,
        DefM,
        Subst,
        Next,
        TmpId,
        xa_air_opt_l_sr_acc(Insts, I, Ins1, Acc, Chg, Schg1),
        case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Schg1 end
    ).

%% Returns the logical complement key for an AIR-L integer comparison predicate key (`l.eq:`..`l.ugt:`), else nil.
% local
xa_air_opt_gvn_neg_l_key(Key) ->
    N = al_len(Key),
    P5 = al_sub(Key, 0, 5),
    P6 = case (N >= 6) of
        true -> al_sub(Key, 0, 6);
        false -> ""
    end,
    case (P5 =:= "l.eq:") of
        true -> ("l.ne:" ++ al_sub(Key, 5, N));
        false -> case (P5 =:= "l.ne:") of
            true -> ("l.eq:" ++ al_sub(Key, 5, N));
            false -> case (P5 =:= "l.lt:") of
                true -> ("l.ge:" ++ al_sub(Key, 5, N));
                false -> case (P5 =:= "l.ge:") of
                    true -> ("l.lt:" ++ al_sub(Key, 5, N));
                    false -> case (P5 =:= "l.le:") of
                        true -> ("l.gt:" ++ al_sub(Key, 5, N));
                        false -> case (P5 =:= "l.gt:") of
                            true -> ("l.le:" ++ al_sub(Key, 5, N));
                            false -> case (P6 =:= "l.ult:") of
                                true -> ("l.uge:" ++ al_sub(Key, 6, N));
                                false -> case (P6 =:= "l.uge:") of
                                    true -> ("l.ult:" ++ al_sub(Key, 6, N));
                                    false -> case (P6 =:= "l.ule:") of
                                        true -> ("l.ugt:" ++ al_sub(Key, 6, N));
                                        false -> case (P6 =:= "l.ugt:") of
                                            true -> ("l.ule:" ++ al_sub(Key, 6, N));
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

