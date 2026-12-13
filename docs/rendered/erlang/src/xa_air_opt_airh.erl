% [Alien pure view (erlang) | 188 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_opt_h_op_facts/2, xa_air_opt_h_seed_params/2, xa_air_opt_h_all_done_p/2, xa_air_opt_h_inter_preds_fm/3, xa_air_opt_h_inter_preds_chk/3, xa_air_opt_h_edge_param_facts/4, xa_air_opt_h_inter_param_maps/4, xa_air_opt_h_collect_in_param_facts/5, xa_air_opt_h_apply_edge_pfacts/3, xa_air_opt_h_add_carcdr_parents/4, xa_air_opt_h_branch_edge_fact/5, xa_air_opt_h_type_facts/2, xa_air_opt_h_eq_edge_facts/4, xa_air_opt_h_rt_proven_fact/1, xa_air_opt_h_def_proven_fact/2, xa_air_opt_h_chk_key/2, xa_air_opt_h_b1_fold_inst/4, xa_air_opt_h_op_int_const/2, xa_air_opt_h_op_small_const_p/2, xa_air_opt_h_op_shr1_p/2, xa_air_opt_h_inter_sb_loop/4, xa_air_opt_h_inter_sb/2, xa_air_opt_h_inter_preds_meta/3, xa_air_opt_h_fix2_op_p/1, xa_air_opt_h_enrich_consumer/4, xa_air_opt_h_filter_ir_facts/2, xa_air_opt_h_attach_param_facts/4, xa_air_opt_h_has_backedge_p/3, xa_air_opt_h_find_lh_bparams/6, xa_air_opt_h_lh_scan_insts/9, xa_air_opt_h_lh_scan_rpo/11, xa_air_opt_h_filter_pm_loop/3, xa_air_opt_h_lh_update_all/7, xa_air_opt_h_lh_fixpoint/10, xa_air_opt_h_has_handler_in_edge_p/1, xa_air_opt_h_edge_live_p/3, xa_air_opt_h_live_preds/4, xa_air_opt_h_live_in_edges/4, xa_air_opt_h_decided_succ/2, xa_air_opt_h_merge_blks/5, xa_air_opt_h_cfg_loop/8, xa_air_opt_h_any_backedge_p/3, xa_air_opt_h_facts_with_rpo_mv/3, xa_air_opt_h_facts_with_rpo/2, xa_air_opt_h_facts_core/2, xa_air_opt_h_facts/1, xa_air_opt_h_resolve_cval/2, xa_air_opt_h_eval_eq/3, xa_air_opt_h_eval_fx_bin/3, xa_air_opt_h_eval_fx_cmp/3, xa_air_opt_h_eval_gen_arith/3, xa_air_opt_h_cfold_vec_read/3, xa_air_opt_h_cfold_insts/7, xa_air_opt_facts_del_unique/1, xa_air_opt_cfold_term/2, xa_air_opt_h_cfold_rpo_loop/5, xa_air_opt_h_cfold_with_rpo/4, xa_air_opt_h_cfold_core/2, xa_air_opt_h_cfold/1, xa_air_opt_h_dce/1, xa_air_opt_h_inline_fn_forbidden_attr_p/1, xa_air_opt_h_inline_dsts_unique_p/2, xa_air_opt_h_inline_params_ok_p/2, xa_air_opt_h_inline_data_ok_p/2, xa_air_opt_h_inline_leaf_rt_p/1, xa_air_opt_h_inline_dir_call_ok_p/8, xa_air_opt_h_inline_call_rt_ok_p/7, xa_air_opt_h_inline_inst_ok_p/5, xa_air_opt_h_inline_insts_ok_p/7, xa_air_opt_h_inline_term_ok_p/5, xa_air_opt_h_inline_term_refs_valid_p/2, xa_air_opt_h_inline_entry_has_pred_p/4, xa_air_opt_h_inline_dfs_acyclic/4, xa_air_opt_h_inline_acyclic_all_p/5, xa_air_opt_h_inline_acyclic_p/2, xa_air_opt_h_inline_multi_blks_ok_p/11, xa_air_opt_h_inline_callee_ok_p/2, xa_air_opt_h_inline_build_cands_loop/4, xa_air_opt_h_inline_build_cands/3, xa_air_opt_h_inline_args_match_p/3, xa_air_opt_h_inline_dsts_match_p/2, xa_air_opt_h_inline_subst_op/2, xa_air_opt_h_inline_subst_ops/3, xa_air_opt_h_inline_rename_fact/2, xa_air_opt_h_inline_rename_facts/3, xa_air_opt_h_inline_bind_params/9, xa_air_opt_h_inline_rename_dsts/8, xa_air_opt_h_inline_clone_insts/9, xa_air_opt_h_inline_bind_rets/6, xa_air_opt_h_inline_count_insts_blks/4, xa_air_opt_h_inline_seed_bnames/4, xa_air_opt_h_inline_alloc_bnames/6, xa_air_opt_h_inline_rename_bparams/6, xa_air_opt_h_inline_rewrite_blk_ref/3, xa_air_opt_h_inline_rewrite_term_op/3, xa_air_opt_h_inline_rewrite_term_ops/4, xa_air_opt_h_inline_clone_term/5, xa_air_opt_h_inline_tc_fresh_dsts/8, xa_air_opt_h_inline_clone_term_tc/10, xa_air_opt_h_inline_clone_blks_rpo/11, xa_air_opt_h_inline_blk_tc_targets_p/2, xa_air_opt_h_inline_callee_tc_safe_p/4, xa_air_opt_h_inline_clone_blks_rpo_tc/13, xa_air_opt_h_op_proven_fix_p/2, xa_air_opt_h_mkbs/3, xa_air_opt_h_and_bools/3, xa_air_opt_h_ret_args_fix/5, xa_air_opt_h_ret_slot_fix/4, xa_air_opt_h_fn_slot_fix_visit_blks/7, xa_air_opt_h_fn_slot_fix_init/2, xa_air_opt_h_fn_slot_fix_iter/4, xa_air_opt_h_fn_slot_fix_fp/4, xa_air_opt_h_fn_slot_fix_build/1, xa_air_opt_h_inline_mv_slot_facts/3, xa_air_opt_h_inline_post_slot_facts/4, xa_air_opt_h_inline_post_params/3, xa_air_opt_h_inline_insts/24, xa_air_opt_h_inline_rpo_loop/17, xa_air_opt_vec_to_rev_list/4, xa_air_opt_h_inline_append_extra/4, xa_air_opt_h_inline_fn/3, xa_air_opt_h_inline_fns_loop/6, xa_air_opt_h_fn_insts_have_call_p/3, xa_air_opt_h_fn_blk_has_call_site_p/1, xa_air_opt_h_fn_leaf_only_blks/3, xa_air_opt_h_fn_leaf_only_p/1, xa_air_opt_h_tc_devirt_ok_p/2, xa_air_opt_h_tc_devirt_blk/7, xa_air_opt_h_tc_devirt_fn_loop/11, xa_air_opt_h_tc_devirt_fn/2, xa_air_opt_h_tc_devirt_fns_loop/5, xa_air_opt_h_inline_local_fns/2, xa_air_opt_h_known_clo_origin/2, xa_air_opt_h_known_clo_call/3, xa_air_opt_h_known_clo_attrs_p/1, xa_air_opt_h_known_clo_inst/3, xa_air_opt_h_known_clo_term/3, xa_air_opt_h_known_clo_insts/7, xa_air_opt_h_scalar_tail_target/2, xa_air_opt_h_scalar_tail_term/2, xa_air_opt_h_known_clo_blks/6, xa_air_opt_h_known_clo_dead_p/3, xa_air_opt_h_known_clo_live_insts/6, xa_air_opt_h_known_clo_live_blks/6, xa_air_opt_h_known_clo_fn/2, xa_air_opt_h_known_clo_targets/2, xa_air_opt_h_known_clo_fns/3, xa_air_opt_h_known_clo_local/1, xa_air_opt_h_inline_m4b_fns/2, xa_air_opt_h_inline_mod/1, xa_air_opt_h_build_pt_map/4, xa_air_opt_h_passthru_core/1, xa_air_opt_h_pre_blkidx/4, xa_air_opt_h_fn_with_literals/2, xa_air_opt_h_fn/1, xa_air_opt_h_refold/2, xa_air_opt_h_refold_loop/6, xa_air_opt_h_term_folded_p/4, xa_air_opt_h_fns_loop/4, xa_air_opt_h_mod_opts/2, xa_air_opt_h_mod/1]).

%% Retrieves known facts for an AIR-H operand from the fact-map or directly from immediate tags.
xa_air_opt_h_op_facts(Opnd, Fm) ->
    case (not (is_list(Opnd) andalso Opnd =/= [])) of
        true -> nil;
        false ->
            Tag = al_car(Opnd),
            case (Tag =:= var) of
                true -> xa_air_opt_fmap_get(Fm, al_nth(1, Opnd));
                false -> case (Tag =:= 'imm-nil') of
                    true -> [["tag", 7]];
                    false -> case ((Tag =:= 'imm-t') orelse (Tag =:= 'imm-sym')) of
                        true -> [["kind", "symbol"]];
                        false -> nil
                    end
                end
            end
    end.

%% Seeds a block's entry fact-map with facts already annotated on its SSA block parameters.
xa_air_opt_h_seed_params(Params, Fm) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Fm;
        false ->
            P = al_car(Params),
            Nm = xa_air_v_param_name(P),
            Pf = xa_air_v_param_facts(P),
            xa_air_opt_h_seed_params(al_cdr(Params), xa_air_opt_fmap_add_list(Fm, Nm, Pf))
    end.

%% Filter unreachable predecessors only when the rank map is supplied. The CFG already deduplicates edges.
% local
xa_air_opt_h_filter_rpreds(Preds, RpoNum, Acc) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Preds),
            xa_air_opt_h_filter_rpreds(
                al_cdr(Preds),
                RpoNum,
                case al_truthy(xa_air_opt_rn_has(RpoNum, P)) of
                    true -> al_cons(P, Acc);
                    false -> Acc
                end
            )
    end.

%% The common fully reachable CFG can share its predecessor list directly.
% local
xa_air_opt_h_rpreds(Preds, RpoNum) ->
    case ((RpoNum =:= nil orelse RpoNum =:= []) orelse (Preds =:= nil orelse Preds =:= [])) of
        true -> Preds;
        false -> case al_null(al_cdr(Preds)) of
            true -> case al_truthy(xa_air_opt_rn_has(RpoNum, al_car(Preds))) of
                true -> Preds;
                false -> nil
            end;
            false -> xa_air_opt_h_filter_rpreds(Preds, RpoNum, nil)
        end
    end.

%% Checks whether every reachable predecessor has finished single-pass RPO fact propagation.
xa_air_opt_h_all_done_p(Preds, DoneM) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> true;
        false -> case (not maps:is_key(al_car(Preds), DoneM)) of
            true -> nil;
            false -> xa_air_opt_h_all_done_p(al_cdr(Preds), DoneM)
        end
    end.

%% Read a saved block exit or pre-catch field. An unprocessed predecessor has no snapshot.
% local
xa_air_opt_h_exit_field(Exits, Block, Field) ->
    Snapshot = maps:get(Block, Exits, nil),
    case (Snapshot =:= nil orelse Snapshot =:= []) of
        true -> nil;
        false -> al_at(Snapshot, Field)
    end.

%% Intersects exit fact-maps across all reachable predecessors of a CFG merge block.
xa_air_opt_h_inter_preds_fm(Preds, ExitM, Acc) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> Acc;
        false ->
            Pf = xa_air_opt_h_exit_field(ExitM, al_car(Preds), 0),
            xa_air_opt_h_inter_preds_fm(al_cdr(Preds), ExitM, xa_air_opt_fmap_inter(Acc, Pf))
    end.

%% Intersects exit checked-value maps across all reachable predecessors so reused checks dominate the join.
xa_air_opt_h_inter_preds_chk(Preds, Exits, Acc) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> Acc;
        false ->
            Pc = xa_air_opt_h_exit_field(Exits, al_car(Preds), 1),
            xa_air_opt_h_inter_preds_chk(al_cdr(Preds), Exits, xa_air_opt_fmap_inter(Acc, Pc))
    end.

%% Projects incoming branch-argument facts from one predecessor onto the target block's parameter names.
xa_air_opt_h_edge_param_facts(ArgOps, Bparams, PredFm, AccM) ->
    case ((ArgOps =:= nil orelse ArgOps =:= []) orelse (Bparams =:= nil orelse Bparams =:= [])) of
        true -> AccM;
        false ->
            Bp = al_car(Bparams),
            Bnm = xa_air_v_param_name(Bp),
            Af = xa_air_opt_h_op_facts(al_car(ArgOps), PredFm),
            xa_air_opt_h_edge_param_facts(
                al_cdr(ArgOps),
                al_cdr(Bparams),
                PredFm,
                case (Af =:= nil orelse Af =:= []) of
                    true -> AccM;
                    false -> al_put(AccM, Bnm, Af)
                end
            )
    end.

%% Intersects incoming edge-argument fact maps across multiple predecessors for each block parameter.
xa_air_opt_h_inter_param_maps(Bparams, M1, M2, Acc) ->
    case (Bparams =:= nil orelse Bparams =:= []) of
        true -> Acc;
        false ->
            Bnm = xa_air_v_param_name(al_car(Bparams)),
            Fl1 = maps:get(Bnm, M1, nil),
            Fl2 = maps:get(Bnm, M2, nil),
            case ((Fl1 =:= nil orelse Fl1 =:= []) orelse (Fl2 =:= nil orelse Fl2 =:= [])) of
                true -> xa_air_opt_h_inter_param_maps(al_cdr(Bparams), M1, M2, Acc);
                false ->
                    Common = xa_air_opt_facts_inter_loop(Fl1, Fl2, nil),
                    xa_air_opt_h_inter_param_maps(
                        al_cdr(Bparams),
                        M1,
                        M2,
                        case (Common =:= nil orelse Common =:= []) of
                            true -> Acc;
                            false -> al_put(Acc, Bnm, Common)
                        end
                    )
            end
    end.

%% Collects and intersects incoming branch-argument facts across all non-handler incoming edges.
xa_air_opt_h_collect_in_param_facts(InEdges, Bparams, ExitM, Cur, HasAny) ->
    case (InEdges =:= nil orelse InEdges =:= []) of
        true ->
            case al_truthy(HasAny) of
                true -> Cur;
                false -> #{}
            end;
        false ->
            Ed = al_car(InEdges),
            Pred = al_car(Ed),
            ArgOps = al_nth(1, Ed),
            HandlerP = al_nth(2, Ed),
            Pfm = xa_air_opt_h_exit_field(ExitM, Pred, 0),
            case (al_truthy(HandlerP) orelse (ArgOps =:= nil orelse ArgOps =:= [])) of
                true -> #{};
                false -> case (Pfm =:= nil orelse Pfm =:= []) of
                    true -> xa_air_opt_h_collect_in_param_facts(al_cdr(InEdges), Bparams, ExitM, Cur, HasAny);
                    false -> Pm = xa_air_opt_h_edge_param_facts(ArgOps, Bparams, Pfm, #{}),
                    case (HasAny =:= nil orelse HasAny =:= []) of
                        true -> xa_air_opt_h_collect_in_param_facts(al_cdr(InEdges), Bparams, ExitM, Pm, true);
                        false ->
                            xa_air_opt_h_collect_in_param_facts(
                                al_cdr(InEdges),
                                Bparams,
                                ExitM,
                                xa_air_opt_h_inter_param_maps(Bparams, Cur, Pm, #{}),
                                true
                            )
                    end
                end
            end
    end.

%% Installs intersected incoming edge-argument facts for a block's parameters into its entry fact-map.
xa_air_opt_h_apply_edge_pfacts(Bparams, Pm, Fm) ->
    case (Bparams =:= nil orelse Bparams =:= []) of
        true -> Fm;
        false ->
            Bnm = xa_air_v_param_name(al_car(Bparams)),
            Fl = maps:get(Bnm, Pm, nil),
            xa_air_opt_h_apply_edge_pfacts(
                al_cdr(Bparams),
                Pm,
                case (Fl =:= nil orelse Fl =:= []) of
                    true -> Fm;
                    false -> xa_air_opt_fmap_add_list(Fm, Bnm, Fl)
                end
            )
    end.

%% Propagates (kind pair) up the h.car/h.cdr provenance chain once a child value is proven non-nil.
xa_air_opt_h_add_carcdr_parents(V, CarcdrM, Fm, Steps) ->
    case ((Steps >= 16) orelse (al_len(CarcdrM) =:= 0)) of
        true -> Fm;
        false ->
            P = maps:get(V, CarcdrM, nil),
            case (P =:= nil orelse P =:= []) of
                true -> Fm;
                false ->
                    xa_air_opt_h_add_carcdr_parents(
                        P,
                        CarcdrM,
                        xa_air_opt_fmap_add(Fm, P, ["kind", "pair"]),
                        al_wrap((Steps + 1))
                    )
            end
    end.

%% Refines a single-predecessor block's entry fact-map along the true edge of an h.is or h.null? branch,
%% records internal `non-nil` along the false edge of an h.null? branch, propagates (kind pair) up any h.car/h.cdr
%% provenance chain when a value is proven non-nil, and on the true edge of `h.eq a b` shares each operand's type
%% facts with the other.
xa_air_opt_h_branch_edge_fact(PredBlk, CurBname, CondM, CarcdrM, Fm) ->
    Term = xa_air_blk_term(PredBlk),
    case ((not (Term =:= nil orelse Term =:= [])) andalso (al_str(xa_air_term_op(Term)) =:= "br")) of
        true ->
            Targs = xa_air_term_args(Term),
            COp = al_nth(0, Targs),
            TRef = al_nth(1, Targs),
            FRef = al_nth(2, Targs),
            TName = xa_air_v_op_arg1(TRef),
            FName = xa_air_v_op_arg1(FRef),
            case ((xa_air_v_op_tag(COp) =:= var) andalso (not (TName =:= FName))) of
                true ->
                    Ci = maps:get(xa_air_v_op_arg1(COp), CondM, nil),
                    case (Ci =:= nil orelse Ci =:= []) of
                        true -> Fm;
                        false -> case (CurBname =:= TName) of
                            true -> case (al_car(Ci) =:= is) of
                                true -> Kf = xa_air_opt_h_kind_to_fact(al_nth(1, Ci)),
                                Vn = al_nth(2, Ci),
                                case (Kf =:= nil orelse Kf =:= []) of
                                    true -> Fm;
                                    false ->
                                        Fm1 = xa_air_opt_fmap_add(Fm, Vn, Kf),
                                        case al_truthy(xa_air_opt_h_facts_non_nil_p([Kf])) of
                                            true -> xa_air_opt_h_add_carcdr_parents(Vn, CarcdrM, Fm1, 0);
                                            false -> Fm1
                                        end
                                end;
                                false -> case (al_car(Ci) =:= null) of
                                    true -> xa_air_opt_fmap_add(Fm, al_nth(1, Ci), ["tag", 7]);
                                    false -> case (al_car(Ci) =:= eq) of
                                        true -> xa_air_opt_h_eq_edge_facts(Fm, CarcdrM, al_nth(1, Ci), al_nth(2, Ci));
                                        false -> Fm
                                    end
                                end
                            end;
                            false -> case ((CurBname =:= FName) andalso (al_car(Ci) =:= null)) of
                                true -> Vn_1 = al_nth(1, Ci),
                                Fm1_1 = xa_air_opt_fmap_add(Fm, Vn_1, "non-nil"),
                                xa_air_opt_h_add_carcdr_parents(Vn_1, CarcdrM, Fm1_1, 0);
                                false -> Fm
                            end
                        end
                    end;
                false -> Fm
            end;
        false -> Fm
    end.

%% Keeps only representation facts (fix, kind, tag, non-nil) that hold for every word identical to a value.
xa_air_opt_h_type_facts(Flist, Acc) ->
    case (Flist =:= nil orelse Flist =:= []) of
        true -> Acc;
        false ->
            F = al_car(Flist),
            xa_air_opt_h_type_facts(
                al_cdr(Flist),
                case ((F =:= "fix") orelse
                    (F =:= "non-nil") orelse
                    ((is_list(F) andalso F =/= []) andalso ((al_car(F) =:= "kind") orelse (al_car(F) =:= "tag")))) of
                    true -> al_cons(F, Acc);
                    false -> Acc
                end
            )
    end.

%% True edge of `h.eq a b`: both operands are the same word, so each var operand inherits the other's representation
%% facts, and a non-nil operand proves pair sources along both operands' h.car/h.cdr provenance chains.
xa_air_opt_h_eq_edge_facts(Fm, CarcdrM, AOp, BOp) ->
    Af = xa_air_opt_h_type_facts(xa_air_opt_h_op_facts(AOp, Fm), nil),
    Bf = xa_air_opt_h_type_facts(xa_air_opt_h_op_facts(BOp, Fm), nil),
    An = case (xa_air_v_op_tag(AOp) =:= var) of
        true -> xa_air_v_op_arg1(AOp);
        false -> nil
    end,
    Bn = case (xa_air_v_op_tag(BOp) =:= var) of
        true -> xa_air_v_op_arg1(BOp);
        false -> nil
    end,
    Fm1 = case (An =:= nil orelse An =:= []) of
        true -> Fm;
        false -> xa_air_opt_fmap_add_list(Fm, An, Bf)
    end,
    Fm2 = case (Bn =:= nil orelse Bn =:= []) of
        true -> Fm1;
        false -> xa_air_opt_fmap_add_list(Fm1, Bn, Af)
    end,
    case (al_truthy(xa_air_opt_h_facts_non_nil_p(Af)) orelse al_truthy(xa_air_opt_h_facts_non_nil_p(Bf))) of
        true ->
            Fm3 = case (An =:= nil orelse An =:= []) of
                true -> Fm2;
                false -> xa_air_opt_h_add_carcdr_parents(An, CarcdrM, Fm2, 0)
            end,
            case (Bn =:= nil orelse Bn =:= []) of
                true -> Fm3;
                false -> xa_air_opt_h_add_carcdr_parents(Bn, CarcdrM, Fm3, 0)
            end;
        false -> Fm2
    end.

%% Maps known call.rt runtime primitive names to their statically guaranteed return kind/fixnum fact.
xa_air_opt_h_rt_proven_fact(Rtn) ->
    case (not al_null(xa_air_rt_simd_fact(Rtn))) of
        true -> xa_air_rt_simd_fact(Rtn);
        false -> case ((Rtn =:= "rt_b_f64") orelse
            (Rtn =:= "rt_b_f64_i64") orelse
            (Rtn =:= "rt_b_f64_add") orelse
            (Rtn =:= "rt_b_f64_sub") orelse
            (Rtn =:= "rt_b_f64_mul") orelse
            (Rtn =:= "rt_b_f64_div") orelse
            (Rtn =:= "rt_b_f64_sqrt") orelse
            (Rtn =:= "rt_b_f64_floor") orelse
            (Rtn =:= "rt_b_f64_ceil") orelse
            (Rtn =:= "rt_b_f64_trunc") orelse
            (Rtn =:= "rt_f64_box") orelse
            (Rtn =:= "rt_b_f64_vec_ref") orelse
            (xa_word_rt_kind(Rtn) =:= "f64") orelse
            (Rtn =:= "rt_b_f32_vec_ref") orelse
            (Rtn =:= "rt_b_f32_vec_sum") orelse
            (Rtn =:= "rt_b_f32_vec_dot") orelse
            (Rtn =:= "rt_b_f64_vec_sum") orelse
            (Rtn =:= "rt_b_f64_vec_dot") orelse
            (Rtn =:= "rt_ffi_read_f64") orelse
            (Rtn =:= "rt_ffi_read_f32") orelse
            (Rtn =:= "rt_ffi_f64_dot_ptr")) of
            true -> ["kind", "f64"];
            false -> case ((Rtn =:= "rt_b_f64_to_str") orelse
                (Rtn =:= "rt_b_number_to_string") orelse
                (Rtn =:= "rt_b_substring") orelse
                (Rtn =:= "rt_b_str") orelse
                (Rtn =:= "rt_b_string_downcase") orelse
                (Rtn =:= "rt_b_string_append") orelse
                (xa_word_rt_kind(Rtn) =:= "string") orelse
                (Rtn =:= "rt_str_append2") orelse
                (Rtn =:= "rt_b_symbol_to_string") orelse
                (Rtn =:= "rt_b_string_ref") orelse
                (Rtn =:= "rt_b_string_join") orelse
                (Rtn =:= "rt_b_slice_to_string") orelse
                (Rtn =:= "rt_b_format_sexp") orelse
                (Rtn =:= "rt_b_sha256") orelse
                (Rtn =:= "rt_str_range_to_str") orelse
                (Rtn =:= "rt_b_mmap_file") orelse
                (Rtn =:= "rt_b_read_file") orelse
                (Rtn =:= "rt_b_bytes_concat") orelse
                (Rtn =:= "rt_b_bytes_byte") orelse
                (Rtn =:= "rt_ffi_read_str")) of
                true -> ["kind", "string"];
                false -> case ((Rtn =:= "rt_b_string_length") orelse
                    (Rtn =:= "rt_b_vec_len") orelse
                    (Rtn =:= "rt_b_char_code") orelse
                    (Rtn =:= "rt_b_char_code_at") orelse
                    (Rtn =:= "rt_b_map_len") orelse
                    (Rtn =:= "rt_b_f64_vec_len") orelse
                    (Rtn =:= "rt_b_i64_vec_len") orelse
                    (Rtn =:= "rt_b_i32_vec_len") orelse
                    (Rtn =:= "rt_b_f32_vec_len") orelse
                    (Rtn =:= "rt_b_u8_vec_len") orelse
                    (Rtn =:= "rt_b_i32_vec_ref") orelse
                    (Rtn =:= "rt_b_u8_vec_ref") orelse
                    (Rtn =:= "rt_b_len") orelse
                    (Rtn =:= "rt_b_length") orelse
                    (Rtn =:= "rt_b_string_find") orelse
                    (Rtn =:= "rt_b_bytes_skip_ws") orelse
                    (Rtn =:= "rt_b_bytes_scan_atom") orelse
                    (Rtn =:= "rt_b_bytes_find_byte") orelse
                    al_truthy(xa_word_rt_fixres_p(Rtn)) orelse
                    (Rtn =:= "rt_b_bytes_crc32c") orelse
                    (Rtn =:= "rt_b_i64_vec_count_distinct_sel") orelse
                    (Rtn =:= "rt_b_bytes_find_json_special") orelse
                    (Rtn =:= "rt_b_bytes_skip_json_ws") orelse
                    (Rtn =:= "rt_b_bytes_find_byte_in") orelse
                    (Rtn =:= "rt_b_bytes_find_non_ascii") orelse
                    (Rtn =:= "rt_b_bytes_find_html_special") orelse
                    (Rtn =:= "rt_ffi_read_u8") orelse
                    (Rtn =:= "rt_ffi_read_i64_fx") orelse
                    (Rtn =:= "rt_ffi_read_i32") orelse
                    (Rtn =:= "rt_ffi_read_u32") orelse
                    (Rtn =:= "rt_ffi_read_u32_be") orelse
                    (Rtn =:= "rt_ffi_memcpy") orelse
                    (Rtn =:= "rt_ffi_memset") orelse
                    (Rtn =:= "rt_ffi_find_json_special") orelse
                    (Rtn =:= "rt_ffi_skip_json_ws") orelse
                    (Rtn =:= "rt_ffi_copy_at") orelse
                    (Rtn =:= "rt_ffi_scan_copy_json_str") orelse
                    (Rtn =:= "rt_ffi_parse_i64_to") orelse
                    (Rtn =:= "rt_ffi_read_leb128_to") orelse
                    (Rtn =:= "rt_ffi_read_zigzag_to") orelse
                    (Rtn =:= "rt_ffi_read_zigzag_array") orelse
                    (Rtn =:= "rt_ffi_parse_f64_to") orelse
                    (Rtn =:= "rt_ffi_write_leb128") orelse
                    (Rtn =:= "rt_ffi_write_zigzag") orelse
                    (Rtn =:= "rt_ffi_write_zigzag_from") orelse
                    (Rtn =:= "rt_ffi_write_zigzag_array") orelse
                    (Rtn =:= "rt_ffi_write_bytes") orelse
                    (Rtn =:= "rt_ffi_write_i64_dec")) of
                    true -> "fix";
                    false -> case ((Rtn =:= "rt_ffi_write_i64") orelse
                        (Rtn =:= "rt_ffi_write_i32") orelse
                        (Rtn =:= "rt_ffi_write_u8") orelse
                        (Rtn =:= "rt_ffi_write_f64") orelse
                        (Rtn =:= "rt_ffi_write_f32") orelse
                        (Rtn =:= "rt_ffi_write_u32_be") orelse
                        (Rtn =:= "rt_ffi_write_u64_be")) of
                        true -> ["tag", 7];
                        false -> case ((Rtn =:= "rt_ffi_read_i64_vec") orelse
                            (Rtn =:= "rt_b_i64_vec_make") orelse
                            (Rtn =:= "rt_b_fd_mmap_read_i64_vec") orelse
                            (Rtn =:= "rt_b_i64_vec_from_list") orelse
                            (Rtn =:= "rt_b_i64_vec_set") orelse
                            (Rtn =:= "rt_b_bytes_to_i64_vec") orelse
                            (Rtn =:= "rt_fbip_i64_vec_set") orelse
                            (Rtn =:= "rt_b_i32_vec_hist") orelse
                            al_truthy(xa_word_ntt_rt_p(Rtn))) of
                            true -> ["kind", "i64-vec"];
                            false -> case ((Rtn =:= "rt_b_i32_vec_make") orelse
                                (Rtn =:= "rt_b_i32_vec_from_list") orelse
                                (Rtn =:= "rt_b_fd_mmap_read_i32_vec") orelse
                                (Rtn =:= "rt_b_bytes_to_i32_vec") orelse
                                (Rtn =:= "rt_b_i32_vec_set") orelse
                                (Rtn =:= "rt_fbip_i32_vec_set") orelse
                                (Rtn =:= "rt_b_i32_vec_filter_range") orelse
                                (Rtn =:= "rt_b_f64_vec_filter_sel") orelse
                                (Rtn =:= "rt_b_i32_vec_add") orelse
                                (Rtn =:= "rt_b_i32_vec_pack_cond") orelse
                                (Rtn =:= "rt_b_i32_vec_filter_sel")) of
                                true -> ["kind", "i32-vec"];
                                false -> case ((Rtn =:= "rt_b_f32_vec_make") orelse
                                    (Rtn =:= "rt_b_f32_vec_from_list") orelse
                                    (Rtn =:= "rt_b_fd_mmap_read_f32_vec") orelse
                                    (Rtn =:= "rt_b_f32_vec_set") orelse
                                    (Rtn =:= "rt_fbip_f32_vec_set") orelse
                                    (Rtn =:= "rt_b_bytes_to_f32_vec") orelse
                                    (Rtn =:= "rt_b_f32_vec_add") orelse
                                    (Rtn =:= "rt_b_f32_vec_scale")) of
                                    true -> ["kind", "f32-vec"];
                                    false -> case ((Rtn =:= "rt_b_u8_vec_make") orelse
                                        (Rtn =:= "rt_b_u8_vec_from_list") orelse
                                        (Rtn =:= "rt_b_fd_mmap_read_u8") orelse
                                        (Rtn =:= "rt_b_u8_vec_set") orelse
                                        (Rtn =:= "rt_fbip_u8_vec_set") orelse
                                        (Rtn =:= "rt_b_i32_vec_mask_range") orelse
                                        (Rtn =:= "rt_b_u8_vec_copy_str") orelse
                                        (Rtn =:= "rt_fbip_u8_vec_copy_str") orelse
                                        (Rtn =:= "rt_b_f64_vec_mask_filter") orelse
                                        (Rtn =:= "rt_b_u8_vec_copy_str_2d") orelse
                                        (Rtn =:= "rt_fbip_u8_vec_copy_str_2d") orelse
                                        (Rtn =:= "rt_b_u8_vec_blit_2d") orelse
                                        (Rtn =:= "rt_fbip_u8_vec_blit_2d")) of
                                        true -> ["kind", "u8-vec"];
                                        false -> case ((Rtn =:= "rt_b_make_map") orelse
                                            (Rtn =:= "rt_b_map_put") orelse
                                            (Rtn =:= "rt_fbip_map_put") orelse
                                            (Rtn =:= "rt_b_map_from_pairs") orelse
                                            (Rtn =:= "rt_b_map_merge") orelse
                                            (Rtn =:= "rt_b_map_del")) of
                                            true -> ["kind", "map"];
                                            false -> case ((Rtn =:= "rt_b_sym") orelse
                                                (Rtn =:= "rt_b_string_to_symbol") orelse
                                                (Rtn =:= "rt_str_range_to_sym") orelse
                                                (Rtn =:= "rt_intern_buf_ptr") orelse
                                                (Rtn =:= "rt_intern_buf")) of
                                                true -> ["kind", "symbol"];
                                                false -> case ((Rtn =:= "rt_b_f64_vec_from_list") orelse
                                                    (Rtn =:= "rt_b_f64_vec_set") orelse
                                                    (Rtn =:= "rt_fbip_f64_vec_set") orelse
                                                    (Rtn =:= "rt_b_f64_vec_add") orelse
                                                    (Rtn =:= "rt_b_f64_vec_mul") orelse
                                                    (Rtn =:= "rt_b_f64_vec_scale") orelse
                                                    (Rtn =:= "rt_b_f64_vec_axpy") orelse
                                                    (Rtn =:= "rt_fbip_f64_vec_axpy") orelse
                                                    (Rtn =:= "rt_b_fd_mmap_read_f64_vec") orelse
                                                    (Rtn =:= "rt_b_bytes_to_f64_vec") orelse
                                                    (Rtn =:= "rt_ffi_read_f64_vec") orelse
                                                    (Rtn =:= "rt_b_f64_vec_scatter_add") orelse
                                                    (Rtn =:= "rt_b_f64_vec_mul_add1") orelse
                                                    (Rtn =:= "rt_b_f64_vec_make")) of
                                                    true -> ["kind", "f64-vec"];
                                                    false -> xa_word_rt_kind_fact(Rtn)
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

%% Derives the proven output kind/fixnum/tag fact of an AIR-H defining instruction via prefix-char dispatch.
xa_air_opt_h_def_proven_fact(Opstr, Args) ->
    case (al_len(Opstr) < 3) of
        true -> nil;
        false ->
            C0 = al_at(Opstr, 0),
            C2 = al_at(Opstr, 2),
            case (C0 =:= 99) of
                true -> case ((Opstr =:= "call.rt") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-sym')) of
                    true -> xa_air_opt_h_rt_proven_fact(al_str(xa_air_v_op_arg1(al_nth(0, Args))));
                    false -> nil
                end;
                false -> case (not (C0 =:= 104)) of
                    true -> nil;
                    false -> case (C2 =:= 99) of
                        true -> case (Opstr =:= "h.const") of
                            true -> A0 = al_nth(0, Args),
                            case ((xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                                al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(A0)))) of
                                true -> "fix";
                                false -> case (xa_air_v_op_tag(A0) =:= 'imm-nil') of
                                    true -> ["tag", 7];
                                    false -> case ((xa_air_v_op_tag(A0) =:= 'imm-t') orelse (xa_air_v_op_tag(A0) =:= 'imm-sym')) of
                                        true -> ["kind", "symbol"];
                                        false -> nil
                                    end
                                end
                            end;
                            false -> case (Opstr =:= "h.cons") of
                                true -> ["kind", "pair"];
                                false -> case (Opstr =:= "h.clo.new") of
                                    true -> ["kind", "closure"];
                                    false -> case (Opstr =:= "h.check") of
                                        true -> xa_air_opt_h_kind_to_fact(xa_air_v_op_arg1(al_nth(0, Args)));
                                        false -> nil
                                    end
                                end
                            end
                        end;
                        false -> case (C2 =:= 102) of
                            true -> case (Opstr =:= "h.f64.box") of
                                true -> ["kind", "f64"];
                                false -> case ((Opstr =:= "h.fx.add") orelse
                                    (Opstr =:= "h.fx.sub") orelse
                                    (Opstr =:= "h.fx.mul") orelse
                                    (Opstr =:= "h.fx.div") orelse
                                    (Opstr =:= "h.fx.mod") orelse
                                    (Opstr =:= "h.fx.and") orelse
                                    (Opstr =:= "h.fx.or") orelse
                                    (Opstr =:= "h.fx.xor") orelse
                                    (Opstr =:= "h.fx.shl") orelse
                                    (Opstr =:= "h.fx.shr")) of
                                    true -> "fix";
                                    false -> nil
                                end
                            end;
                            false -> case (C2 =:= 109) of
                                true -> case ((Opstr =:= "h.map.put") orelse (Opstr =:= "h.map.put.reuse")) of
                                    true -> ["kind", "map"];
                                    false -> nil
                                end;
                                false -> case (C2 =:= 114) of
                                    true -> case (Opstr =:= "h.refine") of
                                        true -> xa_air_v_op_arg1(al_nth(1, Args));
                                        false -> nil
                                    end;
                                    false -> case (C2 =:= 115) of
                                        true -> case (Opstr =:= "h.str.cat") of
                                            true -> ["kind", "string"];
                                            false -> case ((Opstr =:= "h.str.len") orelse (Opstr =:= "h.str.byte")) of
                                                true -> "fix";
                                                false -> nil
                                            end
                                        end;
                                        false -> case (C2 =:= 118) of
                                            true -> case (Opstr =:= "h.vec.len") of
                                                true -> "fix";
                                                false -> case ((Opstr =:= "h.vec.new") orelse (Opstr =:= "h.vec.set") orelse (Opstr =:= "h.vec.set.reuse")) of
                                                    true -> ["kind", "vec"];
                                                    false -> nil
                                                end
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
    end.

%% Builds the composite "var::kind" key used to remember dominating h.check outputs for copy reuse.
xa_air_opt_h_chk_key(Vn, Kind) ->
    xa_cat3(Vn, "::", Kind).

%% Materializes a folded AIR-H b1 constant as (h.eq nil nil) for true or (h.eq nil t) for false.
xa_air_opt_h_b1_fold_inst(Dsts, Src, Attrs, TruthP) ->
    Rhs = case al_truthy(TruthP) of
        true -> [['imm-nil'], ['imm-nil']];
        false -> [['imm-nil'], ['imm-t']]
    end,
    xa_air_mk_inst(Dsts, "h.eq", Rhs, nil, Src, Attrs).

%% Extracts a known 61-bit fixnum constant from an 'imm-i operand or the propagated constant-int map.
xa_air_opt_h_op_int_const(Opnd, CintM) ->
    case (not (is_list(Opnd) andalso Opnd =/= [])) of
        true -> nil;
        false -> case (al_car(Opnd) =:= 'imm-i') of
            true -> V = al_nth(1, Opnd),
            case (is_number(V) andalso (not is_float(V)) andalso al_truthy(xa_air_l_fixnum_fits(V))) of
                true -> al_cons(true, V);
                false -> nil
            end;
            false -> case (al_car(Opnd) =:= var) of
                true -> xa_air_opt_pmap_get(CintM, al_nth(1, Opnd));
                false -> nil
            end
        end
    end.

%% Checks whether an operand is a constant integer in [-2^20, 2^20] for overflow-free shr1 addition proofs.
xa_air_opt_h_op_small_const_p(Opnd, CintM) ->
    C = xa_air_opt_h_op_int_const(Opnd, CintM),
    ((not (C =:= nil orelse C =:= [])) andalso
        (al_cdr(C) >= -1048576) andalso
        (al_cdr(C) =< 1048576)).

%% Checks whether a 'var operand is known to come from a fixnum right-shift by 1..60 bits.
xa_air_opt_h_op_shr1_p(Opnd, Shr1M) ->
    case (xa_air_v_op_tag(Opnd) =:= var) of
        true ->
            xa_air_opt_pmap_has_p(Shr1M, xa_air_v_op_arg1(Opnd));
        false -> nil
    end.

%% Intersects two string-keyed maps, retaining only keys present in both with equal values.
xa_air_opt_h_inter_sb_loop(Keys, M1, M2, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            K = al_car(Keys),
            H1 = xa_sb_get(K, M1),
            H2 = xa_sb_get(K, M2),
            case ((not (H1 =:= nil orelse H1 =:= [])) andalso
                (not (H2 =:= nil orelse H2 =:= [])) andalso
                (al_cdr(H1) =:= al_cdr(H2))) of
                true -> xa_air_opt_h_inter_sb_loop(al_cdr(Keys), M1, M2, al_put(Acc, K, al_cdr(H1)));
                false -> xa_air_opt_h_inter_sb_loop(al_cdr(Keys), M1, M2, Acc)
            end
    end.

%% Intersects two metadata maps (cint-m or shr1-m) at a CFG join, bailing out above xa-air-opt-join-limit.
xa_air_opt_h_inter_sb(M1, M2) ->
    case ((al_len(M1) =:= 0) orelse
        (al_len(M2) =:= 0) orelse
        (al_len(M1) > xa_air_opt_join_limit()) orelse
        (al_len(M2) > xa_air_opt_join_limit())) of
        true -> #{};
        false -> xa_air_opt_h_inter_sb_loop(maps:keys(M1), M1, M2, #{})
    end.

%% Intersects (cint-m . shr1-m) fixnum-range metadata pairs across all reachable predecessors.
xa_air_opt_h_inter_preds_meta(Rpreds, Exits, Cur) ->
    case (Rpreds =:= nil orelse Rpreds =:= []) of
        true -> Cur;
        false ->
            Pm = xa_air_opt_h_exit_field(Exits, al_car(Rpreds), 2),
            case (Pm =:= nil orelse Pm =:= []) of
                true -> al_cons(xa_air_opt_pmap_empty(), xa_air_opt_pmap_empty());
                false ->
                    xa_air_opt_h_inter_preds_meta(
                        al_cdr(Rpreds),
                        Exits,
                        al_cons(xa_air_opt_pmap_inter(al_car(Cur), al_car(Pm)), xa_air_opt_pmap_inter(al_cdr(Cur), al_cdr(Pm)))
                    )
            end
    end.

%% Drops a redundant variable check by redirecting its uses to the first dominating checked value, if any.
% local
xa_air_opt_h_facts_check_subst(Subst, ChkM, D0, XOp, Kind) ->
    Xnm = xa_air_v_op_arg1(XOp),
    Chkh = xa_air_opt_fmap_get(ChkM, xa_air_opt_h_chk_key(Xnm, Kind)),
    Rep = case (Chkh =:= nil orelse Chkh =:= []) of
        true -> Xnm;
        false -> al_car(Chkh)
    end,
    al_put(Subst, D0, [var, Rep]).

%% For a retained check, learns the source's kind and propagates non-nil evidence to its pair ancestors.
% local
xa_air_opt_h_facts_check_source(Xvar, Kf, CarcdrM, Fm) ->
    case (is_list(Xvar) andalso (not (Kf =:= nil orelse Kf =:= []))) of
        true ->
            Fm2a = xa_air_opt_fmap_add(Fm, Xvar, Kf),
            case al_truthy(xa_air_opt_h_facts_non_nil_p([Kf])) of
                true -> xa_air_opt_h_add_carcdr_parents(Xvar, CarcdrM, Fm2a, 0);
                false -> Fm2a
            end;
        false -> Fm
    end.

%% Infers an opcode's result fact, including fixnum add/sub when the range evidence rules out overflow.
% local
xa_air_opt_h_facts_result(SingleDst, Opstr, Args, CintM, Shr1M) ->
    Pf0 = case al_truthy(SingleDst) of
        true -> xa_air_opt_h_def_proven_fact(Opstr, Args);
        false -> nil
    end,
    case ((Pf0 =:= nil orelse Pf0 =:= []) andalso
        al_truthy(SingleDst) andalso
        ((Opstr =:= "h.add") orelse (Opstr =:= "h.sub")) andalso
        (is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args))) of
        true ->
            A0 = al_nth(0, Args),
            A1 = al_nth(1, Args),
            case ((al_truthy(xa_air_opt_h_op_small_const_p(A0, CintM)) andalso
                    al_truthy(xa_air_opt_h_op_shr1_p(A1, Shr1M))) orelse
                (al_truthy(xa_air_opt_h_op_small_const_p(A1, CintM)) andalso
                    al_truthy(xa_air_opt_h_op_shr1_p(A0, Shr1M)))) of
                true -> "fix";
                false -> nil
            end;
        false -> Pf0
    end.

%% Extends the fact map with result and successful-consumer evidence, then copies source facts through h.refine.
% local
xa_air_opt_h_facts_def_map(Opstr, D0, Args, Nfacts, PostFact, CarcdrM, Fm) ->
    Fm1 = case is_list(D0) of
        true -> xa_air_opt_fmap_add_list(Fm, D0, Nfacts);
        false -> Fm
    end,
    Fm1p = case (PostFact =:= nil orelse PostFact =:= []) of
        true -> Fm1;
        false ->
            V = al_car(PostFact),
            K = al_cdr(PostFact),
            F = xa_air_opt_fmap_add(Fm1, V, ["kind", K]),
            case (K =:= "pair") of
                true -> xa_air_opt_h_add_carcdr_parents(V, CarcdrM, F, 0);
                false -> F
            end
    end,
    case ((Opstr =:= "h.refine") andalso
        is_list(D0) andalso
        (is_list(Args) andalso Args =/= []) andalso
        (xa_air_v_op_tag(al_car(Args)) =:= var)) of
        true -> xa_air_opt_fmap_add_list(Fm1p, D0, xa_air_opt_fmap_get(Fm1p, xa_air_v_op_arg1(al_car(Args))));
        false -> Fm1p
    end.

%% Tracks pair ancestry through selectors and refinements, discarding it when the arena exits.
% local
xa_air_opt_h_facts_carcdr_map(IsAexit, SingleDst, Opstr, D0, Args, CarcdrM) ->
    case al_truthy(IsAexit) of
        true -> #{};
        false -> case (al_truthy(SingleDst) andalso
            is_list(D0) andalso
            ((Opstr =:= "h.car") orelse (Opstr =:= "h.cdr")) andalso
            (is_list(Args) andalso Args =/= []) andalso
            (xa_air_v_op_tag(al_nth(0, Args)) =:= var)) of
            true -> al_put(CarcdrM, D0, xa_air_v_op_arg1(al_nth(0, Args)));
            false -> case (al_truthy(SingleDst) andalso
                is_list(D0) andalso
                (Opstr =:= "h.refine") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                true -> P = maps:get(xa_air_v_op_arg1(al_car(Args)), CarcdrM, nil),
                case (P =:= nil orelse P =:= []) of
                    true -> CarcdrM;
                    false -> al_put(CarcdrM, D0, P)
                end;
                false -> CarcdrM
            end
        end
    end.

%% Remembers fixnum constants for later arithmetic range proofs.
% local
xa_air_opt_h_facts_cint_map(Opstr, D0, Args, CintM) ->
    case (is_list(D0) andalso (Opstr =:= "h.const") andalso (is_list(Args) andalso Args =/= [])) of
        true ->
            C0 = xa_air_opt_h_op_int_const(al_nth(0, Args), CintM),
            case (C0 =:= nil orelse C0 =:= []) of
                true -> CintM;
                false -> xa_air_opt_pmap_put(CintM, D0, al_cdr(C0))
            end;
        false -> CintM
    end.

%% Remembers right shifts that bound the result's magnitude, preserving the bound through h.refine.
% local
xa_air_opt_h_facts_shr1_map(Opstr, D0, Args, CintM, Shr1M) ->
    case (is_list(D0) andalso
        (Opstr =:= "h.fx.shr") andalso
        (is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args))) of
        true -> Sh = xa_air_opt_h_op_int_const(al_nth(1, Args), CintM),
        case ((not (Sh =:= nil orelse Sh =:= [])) andalso (al_cdr(Sh) >= 1) andalso (al_cdr(Sh) =< 60)) of
            true -> xa_air_opt_pmap_put(Shr1M, D0, true);
            false -> Shr1M
        end;
        false -> case ((Opstr =:= "h.refine") andalso
            is_list(D0) andalso
            (is_list(Args) andalso Args =/= []) andalso
            al_truthy(xa_air_opt_h_op_shr1_p(al_car(Args), Shr1M))) of
            true -> xa_air_opt_pmap_put(Shr1M, D0, true);
            false -> Shr1M
        end
    end.

%% Propagates intra-block facts and substitutions, recording predicate evidence for CFG edges.
%% Carries the pre-catch snapshot and preserves the original instruction vector until an edit.
% local
% -spec xa_air_opt_h_facts_insts(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_h_facts_insts(Insts, I, N, Fm, ChkM, CondM, CarcdrM, CintM, Shr1M, Subst, PreFm, PreChk, HasCe, Acc, Chg, MvM) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Insts
                end,
                Fm,
                ChkM,
                CondM,
                CintM,
                Shr1M,
                Subst,
                Chg,
                PreFm,
                PreChk,
                HasCe,
                CarcdrM
            ];
        false ->
            Orig = al_at(Insts, I),
            Ins0 = case (al_len(Subst) =:= 0) of
                true -> Orig;
                false -> xa_air_opt_subst_inst(Orig, Subst)
            end,
            SubChg = (not (Ins0 =:= Orig)),
            Dsts = xa_air_inst_dsts(Ins0),
            Op = xa_air_inst_op(Ins0),
            Args = xa_air_inst_args(Ins0),
            Facts0 = xa_air_inst_facts(Ins0),
            Isrc = xa_air_inst_src(Ins0),
            Attrs = xa_air_inst_attrs(Ins0),
            Opstr = case is_list(Op) of
                true -> Op;
                false -> al_str(Op)
            end,
            D0 = case (is_list(Dsts) andalso Dsts =/= []) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            IsCe = ((HasCe =:= nil orelse HasCe =:= []) andalso (Opstr =:= "h.catch.enter")),
            NpreFm = case al_truthy(IsCe) of
                true -> Fm;
                false -> PreFm
            end,
            NpreChk = case al_truthy(IsCe) of
                true -> ChkM;
                false -> PreChk
            end,
            NhasCe = case HasCe of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> IsCe end,
            Class = xa_air_opt_h_facts_inst_class(Opstr, Dsts, Args, CondM),
            case (Class =:= check) of
                true -> Kind = xa_air_v_op_arg1(al_nth(0, Args)),
                XOp = al_nth(1, Args),
                Xf = xa_air_opt_h_op_facts(XOp, Fm),
                CanElide = case al_truthy(xa_air_opt_h_facts_satisfy_p(Xf, Kind)) of
                    true ->
                        (not al_truthy(xa_air_opt_tags_has_p(Facts0, "unique")));
                    false -> nil
                end,
                case al_truthy(CanElide) of
                    true ->
                        case (xa_air_v_op_tag(XOp) =:= var) of
                            true ->
                                Nsubst = xa_air_opt_h_facts_check_subst(Subst, ChkM, D0, XOp, Kind),
                                xa_air_opt_h_facts_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    Fm,
                                    ChkM,
                                    CondM,
                                    CarcdrM,
                                    CintM,
                                    Shr1M,
                                    Nsubst,
                                    NpreFm,
                                    NpreChk,
                                    NhasCe,
                                    case al_truthy(Chg) of
                                        true -> Acc;
                                        false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                                    end,
                                    true,
                                    MvM
                                );
                            false ->
                                Kf = xa_air_opt_h_kind_to_fact(Kind),
                                Nfacts = case (Kf =:= nil orelse Kf =:= []) of
                                    true -> Facts0;
                                    false -> xa_air_opt_facts_add(Facts0, Kf)
                                end,
                                Nins = xa_air_mk_inst(Dsts, "h.const", [XOp], Nfacts, Isrc, Attrs),
                                Nfm = xa_air_opt_fmap_add_list(Fm, D0, Nfacts),
                                xa_air_opt_h_facts_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    Nfm,
                                    ChkM,
                                    CondM,
                                    CarcdrM,
                                    CintM,
                                    Shr1M,
                                    Subst,
                                    NpreFm,
                                    NpreChk,
                                    NhasCe,
                                    xa_air_opt_l_sr_acc(Insts, I, Nins, Acc, Chg, true),
                                    true,
                                    MvM
                                )
                        end;
                    false ->
                        Kf_1 = xa_air_opt_h_kind_to_fact(Kind),
                        Nfacts_1 = case (Kf_1 =:= nil orelse Kf_1 =:= []) of
                            true -> Facts0;
                            false -> xa_air_opt_facts_add(Facts0, Kf_1)
                        end,
                        Fchg = (not (Nfacts_1 =:= Facts0)),
                        Nins_1 = case al_truthy(Fchg) of
                            true -> xa_air_mk_inst(Dsts, Op, Args, Nfacts_1, Isrc, Attrs);
                            false -> Ins0
                        end,
                        Fm1 = xa_air_opt_fmap_add_list(Fm, D0, Nfacts_1),
                        Xvar = case (xa_air_v_op_tag(XOp) =:= var) of
                            true -> xa_air_v_op_arg1(XOp);
                            false -> nil
                        end,
                        Fm2 = xa_air_opt_h_facts_check_source(Xvar, Kf_1, CarcdrM, Fm1),
                        Nchk = case is_list(Xvar) of
                            true -> xa_air_opt_fmap_put_once(ChkM, xa_air_opt_h_chk_key(Xvar, Kind), [D0]);
                            false -> ChkM
                        end,
                        xa_air_opt_h_facts_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Fm2,
                            Nchk,
                            CondM,
                            CarcdrM,
                            CintM,
                            Shr1M,
                            Subst,
                            NpreFm,
                            NpreChk,
                            NhasCe,
                            xa_air_opt_l_sr_acc(
                                Insts,
                                I,
                                Nins_1,
                                Acc,
                                Chg,
                                case SubChg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Fchg end
                            ),
                            case Chg of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case SubChg of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> Fchg end
                            end,
                            MvM
                        )
                end;
                false -> case al_truthy(Class) of
                    true -> Spec = xa_air_opt_h_facts_test_spec(Class, Opstr, Args, CondM),
                    Kind_1 = al_cdr(Spec),
                    XOp_1 = al_car(Spec),
                    Xf_1 = xa_air_opt_h_op_facts(XOp_1, Fm),
                    Truth = xa_air_opt_h_facts_test_truth(Class, Xf_1, Kind_1),
                    case (Truth =:= unknown) of
                        true ->
                            Ncond = xa_air_opt_h_facts_test_source(Class, CondM, D0, XOp_1, Kind_1),
                            xa_air_opt_h_facts_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Fm,
                                ChkM,
                                Ncond,
                                CarcdrM,
                                CintM,
                                Shr1M,
                                Subst,
                                NpreFm,
                                NpreChk,
                                NhasCe,
                                xa_air_opt_l_sr_acc(Insts, I, Ins0, Acc, Chg, SubChg),
                                case Chg of AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5; _ -> SubChg end,
                                MvM
                            );
                        false ->
                            Nins_2 = xa_air_opt_h_b1_fold_inst(Dsts, Isrc, Attrs, Truth),
                            xa_air_opt_h_facts_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Fm,
                                ChkM,
                                al_put(CondM, D0, [k, Truth]),
                                CarcdrM,
                                CintM,
                                Shr1M,
                                Subst,
                                NpreFm,
                                NpreChk,
                                NhasCe,
                                xa_air_opt_l_sr_acc(Insts, I, Nins_2, Acc, Chg, true),
                                true,
                                MvM
                            )
                    end;
                    false -> SingleDst = ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))),
                    Pf = xa_air_opt_h_facts_result(SingleDst, Opstr, Args, CintM, Shr1M),
                    Nfacts_2 = case (Pf =:= nil orelse Pf =:= []) of
                        true -> Facts0;
                        false -> xa_air_opt_facts_add(Facts0, Pf)
                    end,
                    Er = xa_air_opt_h_enrich_consumer(Opstr, Args, Attrs, Fm),
                    Nattrs = case (Er =:= nil orelse Er =:= []) of
                        true -> Attrs;
                        false -> al_car(Er)
                    end,
                    PostFact = al_cdr(Er),
                    Fchg_1 = ((not (Nfacts_2 =:= Facts0)) orelse (not (Nattrs =:= Attrs))),
                    Nins_3 = case al_truthy(Fchg_1) of
                        true -> xa_air_mk_inst(Dsts, Op, Args, Nfacts_2, Isrc, Nattrs);
                        false -> Ins0
                    end,
                    Nfm_1 = xa_air_opt_h_mv_seed_fm(
                        Opstr,
                        Dsts,
                        Args,
                        Nattrs,
                        MvM,
                        xa_air_opt_h_facts_def_map(Opstr, D0, Args, Nfacts_2, PostFact, CarcdrM, Fm)
                    ),
                    IsAexit = (Opstr =:= "h.arena.exit"),
                    Nchk_1 = case al_truthy(IsAexit) of
                        true -> xa_air_opt_fmap_empty();
                        false -> ChkM
                    end,
                    NpreChk2 = case (al_truthy(IsAexit) andalso al_truthy(NhasCe)) of
                        true -> xa_air_opt_fmap_empty();
                        false -> NpreChk
                    end,
                    Ncarcdr = xa_air_opt_h_facts_carcdr_map(IsAexit, SingleDst, Opstr, D0, Args, CarcdrM),
                    Ncint = xa_air_opt_h_facts_cint_map(Opstr, D0, Args, CintM),
                    Nshr1 = xa_air_opt_h_facts_shr1_map(Opstr, D0, Args, CintM, Shr1M),
                    xa_air_opt_h_facts_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Nfm_1,
                        Nchk_1,
                        xa_air_opt_h_note_cond_src(CondM, Opstr, D0, Args),
                        Ncarcdr,
                        Ncint,
                        Nshr1,
                        Subst,
                        NpreFm,
                        NpreChk2,
                        NhasCe,
                        xa_air_opt_l_sr_acc(
                            Insts,
                            I,
                            Nins_3,
                            Acc,
                            Chg,
                            case SubChg of AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6; _ -> Fchg_1 end
                        ),
                        case Chg of
                            AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                            _ ->
                                case SubChg of AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8; _ -> Fchg_1 end
                        end,
                        MvM
                    )
                end
            end
    end.

%% Checks whether an AIR-H opcode consumes two fixnum-fast-path operands (for k0/k1 fixnum attribute hints).
xa_air_opt_h_fix2_op_p(Opstr) ->
    case ((al_len(Opstr) < 3) orelse (not (al_at(Opstr, 0) =:= 104))) of
        true -> nil;
        false ->
            C2 = al_at(Opstr, 2),
            case (C2 =:= 102) of
                true -> ((Opstr =:= "h.fx.add") orelse
                    (Opstr =:= "h.fx.sub") orelse
                    (Opstr =:= "h.fx.mul") orelse
                    (Opstr =:= "h.fx.div") orelse
                    (Opstr =:= "h.fx.mod") orelse
                    (Opstr =:= "h.fx.and") orelse
                    (Opstr =:= "h.fx.or") orelse
                    (Opstr =:= "h.fx.xor") orelse
                    (Opstr =:= "h.fx.shl") orelse
                    (Opstr =:= "h.fx.shr") orelse
                    (Opstr =:= "h.fx.eq") orelse
                    (Opstr =:= "h.fx.lt") orelse
                    (Opstr =:= "h.fx.le") orelse
                    (Opstr =:= "h.fx.gt") orelse
                    (Opstr =:= "h.fx.ge"));
                false -> case (C2 =:= 97) of
                    true -> (Opstr =:= "h.add");
                    false -> case (C2 =:= 100) of
                        true -> (Opstr =:= "h.div");
                        false -> case (C2 =:= 103) of
                            true -> ((Opstr =:= "h.gt") orelse (Opstr =:= "h.ge"));
                            false -> case (C2 =:= 108) of
                                true -> ((Opstr =:= "h.lt") orelse (Opstr =:= "h.le"));
                                false -> case (C2 =:= 109) of
                                    true -> ((Opstr =:= "h.mul") orelse (Opstr =:= "h.mod"));
                                    false -> case (C2 =:= 110) of
                                        true -> (Opstr =:= "h.num.eq");
                                        false -> case (C2 =:= 115) of
                                            true -> (Opstr =:= "h.sub");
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

%% Attaches flow-sensitive operand-kind attributes (`k0`/`k1`/`k2`/`non-nil`) from `fm` onto H-level
%% consumer instructions so H-to-L lowering elides redundant tag checks; returns `(attrs . (var . kind))`,
%% or nil to keep the existing attributes. The optional fact holds only after normal completion.
xa_air_opt_h_enrich_consumer(Opstr, Args, Attrs, Fm) ->
    case ((Args =:= nil orelse Args =:= []) orelse (al_len(Opstr) < 3)) of
        true -> nil;
        false ->
            C0 = al_at(Opstr, 0),
            C2 = al_at(Opstr, 2),
            case (C0 =:= 99) of
                true -> case ((Opstr =:= "call.rt") andalso
                    (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-sym') andalso
                    al_pairp(al_cdr(Args))) of
                    true ->
                        Rtn = al_str(xa_air_v_op_arg1(al_nth(0, Args))),
                        case ((Rtn =:= "rt_b_len") orelse (Rtn =:= "rt_b_at")) of
                            true -> F1 = xa_air_opt_h_op_facts(al_nth(1, Args), Fm),
                            A1 = case al_truthy(xa_air_opt_h_facts_satisfy_p(F1, "string")) of
                                true -> xa_air_opt_attrs_set(Attrs, "k1", "string");
                                false -> case al_truthy(xa_air_opt_h_facts_satisfy_p(F1, "vec")) of
                                    true -> xa_air_opt_attrs_set(Attrs, "k1", "vec");
                                    false -> Attrs
                                end
                            end,
                            A2 = case ((Rtn =:= "rt_b_at") andalso
                                al_pairp(al_cdr(al_cdr(Args))) andalso
                                al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(2, Args), Fm), "fix"))) of
                                true -> xa_air_opt_attrs_set(A1, "k2", "fix");
                                false -> A1
                            end,
                            [A2];
                            false -> case ((Rtn =:= "rt_b_f64") orelse (Rtn =:= "rt_b_f64_i64") orelse (Rtn =:= "rt_b_f64_to_str")) of
                                true -> case al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(1, Args), Fm), "fix")) of
                                    true -> [xa_air_opt_attrs_set(Attrs, "k1", "fix")];
                                    false -> nil
                                end;
                                false -> nil
                            end
                        end;
                    false -> nil
                end;
                false -> case (not (C0 =:= 104)) of
                    true -> nil;
                    false -> case (C2 =:= 99) of
                        true -> case ((Opstr =:= "h.car") orelse (Opstr =:= "h.cdr")) of
                            true ->
                                A0 = al_car(Args),
                                F0 = xa_air_opt_h_op_facts(A0, Fm),
                                V = case (xa_air_v_op_tag(A0) =:= var) of
                                    true -> xa_air_v_op_arg1(A0);
                                    false -> nil
                                end,
                                case (al_truthy(xa_air_opt_h_facts_satisfy_p(F0, "pair")) orelse
                                    (al_truthy(xa_air_opt_h_facts_satisfy_p(F0, "list")) andalso
                                        al_truthy(xa_air_opt_h_facts_non_nil_p(F0)))) of
                                    true -> [xa_air_opt_attrs_set(Attrs, "k0", "pair")];
                                    false -> case al_truthy(xa_air_opt_h_facts_non_nil_p(F0)) of
                                        true -> al_cons(xa_air_opt_attrs_set(Attrs, "non-nil", true), case (V =:= nil orelse V =:= []) of
    true -> nil;
    false -> al_cons(V, "pair")
end);
                                        false -> case al_truthy(xa_air_opt_h_facts_satisfy_p(F0, "list")) of
                                            true -> [xa_air_opt_attrs_set(Attrs, "k0", "list")];
                                            false -> case (V =:= nil orelse V =:= []) of
                                                true -> nil;
                                                false -> [Attrs | al_cons(V, "list")]
                                            end
                                        end
                                    end
                                end;
                            false -> nil
                        end;
                        false -> case (C2 =:= 118) of
                            true -> case (Opstr =:= "h.vec.len") of
                                true -> case al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(0, Args), Fm), "vec")) of
                                    true -> [xa_air_opt_attrs_set(Attrs, "k0", "vec")];
                                    false -> nil
                                end;
                                false -> case ((Opstr =:= "h.vec.ref") andalso al_pairp(al_cdr(Args))) of
                                    true -> A1_1 = case al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(0, Args), Fm), "vec")) of
                                        true -> xa_air_opt_attrs_set(Attrs, "k0", "vec");
                                        false -> Attrs
                                    end,
                                    A2_1 = case al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(1, Args), Fm), "fix")) of
                                        true -> xa_air_opt_attrs_set(A1_1, "k1", "fix");
                                        false -> A1_1
                                    end,
                                    [A2_1];
                                    false -> nil
                                end
                            end;
                            false -> case (C2 =:= 115) of
                                true -> case (Opstr =:= "h.str.len") of
                                    true -> case al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(0, Args), Fm), "string")) of
                                        true -> [xa_air_opt_attrs_set(Attrs, "k0", "string")];
                                        false -> nil
                                    end;
                                    false -> case ((Opstr =:= "h.str.byte") andalso al_pairp(al_cdr(Args))) of
                                        true -> A1_2 = case al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(0, Args), Fm), "string")) of
                                            true -> xa_air_opt_attrs_set(Attrs, "k0", "string");
                                            false -> Attrs
                                        end,
                                        A2_2 = case al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(1, Args), Fm), "fix")) of
                                            true -> xa_air_opt_attrs_set(A1_2, "k1", "fix");
                                            false -> A1_2
                                        end,
                                        [A2_2];
                                        false -> case ((Opstr =:= "h.sub") andalso al_pairp(al_cdr(Args))) of
                                            true -> A1_3 = case al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(0, Args), Fm), "fix")) of
                                                true -> xa_air_opt_attrs_set(Attrs, "k0", "fix");
                                                false -> Attrs
                                            end,
                                            A2_3 = case al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(1, Args), Fm), "fix")) of
                                                true -> xa_air_opt_attrs_set(A1_3, "k1", "fix");
                                                false -> A1_3
                                            end,
                                            [A2_3];
                                            false -> nil
                                        end
                                    end
                                end;
                                false -> case (C2 =:= 109) of
                                    true -> case ((Opstr =:= "h.map.get") andalso al_pairp(al_cdr(Args))) of
                                        true -> A1_4 = case al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(0, Args), Fm), "map")) of
                                            true -> xa_air_opt_attrs_set(Attrs, "k0", "map");
                                            false -> Attrs
                                        end,
                                        A2_4 = case al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(1, Args), Fm), "symbol")) of
                                            true -> xa_air_opt_attrs_set(A1_4, "k1", "symbol");
                                            false -> A1_4
                                        end,
                                        [A2_4];
                                        false -> case (((Opstr =:= "h.mul") orelse (Opstr =:= "h.mod")) andalso al_pairp(al_cdr(Args))) of
                                            true -> A1_5 = case al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(0, Args), Fm), "fix")) of
                                                true -> xa_air_opt_attrs_set(Attrs, "k0", "fix");
                                                false -> Attrs
                                            end,
                                            A2_5 = case al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(1, Args), Fm), "fix")) of
                                                true -> xa_air_opt_attrs_set(A1_5, "k1", "fix");
                                                false -> A1_5
                                            end,
                                            [A2_5];
                                            false -> nil
                                        end
                                    end;
                                    false -> case ((C2 =:= 102) andalso (Opstr =:= "h.f64.unbox")) of
                                        true -> case al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(0, Args), Fm), "f64")) of
                                            true -> [xa_air_opt_attrs_set(Attrs, "k0", "f64")];
                                            false -> nil
                                        end;
                                        false -> case (al_pairp(al_cdr(Args)) andalso al_truthy(xa_air_opt_h_fix2_op_p(Opstr))) of
                                            true -> A1_6 = case al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(0, Args), Fm), "fix")) of
                                                true -> xa_air_opt_attrs_set(Attrs, "k0", "fix");
                                                false -> Attrs
                                            end,
                                            A2_6 = case al_truthy(xa_air_opt_h_facts_satisfy_p(xa_air_opt_h_op_facts(al_nth(1, Args), Fm), "fix")) of
                                                true -> xa_air_opt_attrs_set(A1_6, "k1", "fix");
                                                false -> A1_6
                                            end,
                                            [A2_6];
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

%% Filters an internal fact list down to verifier-legal AIR facts (`"fix"` and `(kind K)`), dropping internal markers.
xa_air_opt_h_filter_ir_facts(Flist, Acc) ->
    case (Flist =:= nil orelse Flist =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Flist),
            case ((F =:= "fix") orelse
                ((is_list(F) andalso F =/= []) andalso
                    (al_car(F) =:= "kind") andalso
                    al_pairp(al_cdr(F)) andalso
                    is_list(al_nth(1, F)) andalso
                    (not al_null(xa_air_kind_info(al_nth(1, F)))))) of
                true -> xa_air_opt_h_filter_ir_facts(al_cdr(Flist), al_cons(F, Acc));
                false -> xa_air_opt_h_filter_ir_facts(al_cdr(Flist), Acc)
            end
    end.

%% Merges converged IR-valid facts from `pm` onto a block's formal parameter specs; returns `(new-params . changed)`.
xa_air_opt_h_attach_param_facts(Bparams, Pm, Acc, Chg) ->
    case (Bparams =:= nil orelse Bparams =:= []) of
        true -> al_cons(lists:reverse(Acc), Chg);
        false ->
            P = al_car(Bparams),
            Nm = xa_air_v_param_name(P),
            Ty = xa_air_v_param_type(P),
            Pf0 = xa_air_v_param_facts(P),
            Add0 = maps:get(Nm, Pm, nil),
            Add = case (Add0 =:= nil orelse Add0 =:= []) of
                true -> nil;
                false -> xa_air_opt_h_filter_ir_facts(Add0, nil)
            end,
            Pf1 = case (Add =:= nil orelse Add =:= []) of
                true -> Pf0;
                false -> xa_air_opt_facts_merge(Pf0, Add)
            end,
            Pchg = (not (Pf1 =:= Pf0)),
            xa_air_opt_h_attach_param_facts(
                al_cdr(Bparams),
                Pm,
                al_cons(case al_truthy(Pchg) of
                    true -> [Nm, Ty, Pf1];
                    false -> P
                end, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Pchg end
            )
    end.

%% Checks whether any reachable predecessor of block `b` has RPO rank >= `b`'s rank (indicating a back-edge).
xa_air_opt_h_has_backedge_p(Preds, Brank, RpoNum) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> nil;
        false ->
            Pr = xa_air_opt_rn_get(RpoNum, al_car(Preds)),
            case ((not (Pr =:= nil orelse Pr =:= [])) andalso (Pr >= Brank)) of
                true -> true;
                false -> xa_air_opt_h_has_backedge_p(al_cdr(Preds), Brank, RpoNum)
            end
    end.

%% Collects all non-entry, non-handler loop headers that carry block parameters eligible for fact fixpoint.
xa_air_opt_h_find_lh_bparams(Rpo, Blocks, PredsM, InEdgesM, RpoNum, Acc) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            case ((not (B =:= 0)) andalso
                al_pairp(xa_air_blk_params(Blk)) andalso
                (not al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(Blk), "handler"))) andalso
                (not al_truthy(xa_air_opt_h_has_handler_in_edge_p(maps:get(B, InEdgesM, nil)))) andalso
                al_truthy(xa_air_opt_h_has_backedge_p(maps:get(B, PredsM, nil), xa_air_opt_rn_get(RpoNum, B), RpoNum))) of
                true -> xa_air_opt_h_find_lh_bparams(al_cdr(Rpo), Blocks, PredsM, InEdgesM, RpoNum, al_cons(B, Acc));
                false -> xa_air_opt_h_find_lh_bparams(al_cdr(Rpo), Blocks, PredsM, InEdgesM, RpoNum, Acc)
            end
    end.

%% Fast fact-only instruction scan (no IR mutation) used inside the loop-header parameter fact fixpoint.
xa_air_opt_h_lh_scan_insts(Insts, I, N, Fm, CondM, CarcdrM, PreFm, HasCe, MvM) ->
    case (I >= N) of
        true -> [Fm, CondM, PreFm, HasCe, CarcdrM];
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_inst_op(Ins),
            Opstr = case is_list(Op) of
                true -> Op;
                false -> al_str(Op)
            end,
            Dsts = xa_air_inst_dsts(Ins),
            Args = xa_air_inst_args(Ins),
            Facts0 = xa_air_inst_facts(Ins),
            D0 = case (is_list(Dsts) andalso Dsts =/= []) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            IsCe = ((HasCe =:= nil orelse HasCe =:= []) andalso (Opstr =:= "h.catch.enter")),
            Npre = case al_truthy(IsCe) of
                true -> Fm;
                false -> PreFm
            end,
            Nce = case HasCe of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> IsCe end,
            case ((Opstr =:= "h.check") andalso
                (is_list(Dsts) andalso Dsts =/= []) andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args))) of
                true -> Kf = xa_air_opt_h_kind_to_fact(xa_air_v_op_arg1(al_nth(0, Args))),
                Nf = case (Kf =:= nil orelse Kf =:= []) of
                    true -> Facts0;
                    false -> xa_air_opt_facts_add(Facts0, Kf)
                end,
                Fm1 = xa_air_opt_fmap_add_list(Fm, D0, Nf),
                Xop = al_nth(1, Args),
                Fm2 = case ((xa_air_v_op_tag(Xop) =:= var) andalso (not (Kf =:= nil orelse Kf =:= []))) of
                    true ->
                        Xv = xa_air_v_op_arg1(Xop),
                        Fm2a = xa_air_opt_fmap_add(Fm1, Xv, Kf),
                        case al_truthy(xa_air_opt_h_facts_non_nil_p([Kf])) of
                            true -> xa_air_opt_h_add_carcdr_parents(Xv, CarcdrM, Fm2a, 0);
                            false -> Fm2a
                        end;
                    false -> Fm1
                end,
                xa_air_opt_h_lh_scan_insts(Insts, al_wrap((I + 1)), N, Fm2, CondM, CarcdrM, Npre, Nce, MvM);
                false -> case ((Opstr =:= "h.is") andalso
                    (is_list(Dsts) andalso Dsts =/= []) andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    al_pairp(al_cdr(Args))) of
                    true -> Xop_1 = al_nth(1, Args),
                    Nc = case (xa_air_v_op_tag(Xop_1) =:= var) of
                        true -> al_put(CondM, D0, [is, xa_air_v_op_arg1(al_nth(0, Args)), xa_air_v_op_arg1(Xop_1)]);
                        false -> CondM
                    end,
                    xa_air_opt_h_lh_scan_insts(Insts, al_wrap((I + 1)), N, Fm, Nc, CarcdrM, Npre, Nce, MvM);
                    false -> case ((Opstr =:= "h.null?") andalso
                        (is_list(Dsts) andalso Dsts =/= []) andalso
                        (is_list(Args) andalso Args =/= [])) of
                        true -> Xop_2 = al_nth(0, Args),
                        Nc_1 = case (xa_air_v_op_tag(Xop_2) =:= var) of
                            true -> al_put(CondM, D0, [null, xa_air_v_op_arg1(Xop_2)]);
                            false -> CondM
                        end,
                        xa_air_opt_h_lh_scan_insts(Insts, al_wrap((I + 1)), N, Fm, Nc_1, CarcdrM, Npre, Nce, MvM);
                        false -> SingleDst = ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))),
                        Pf = case al_truthy(SingleDst) of
                            true -> xa_air_opt_h_def_proven_fact(Opstr, Args);
                            false -> nil
                        end,
                        Nf_1 = case (Pf =:= nil orelse Pf =:= []) of
                            true -> Facts0;
                            false -> xa_air_opt_facts_add(Facts0, Pf)
                        end,
                        Fm1_1 = xa_air_opt_h_mv_seed_fm(
                            Opstr,
                            Dsts,
                            Args,
                            xa_air_inst_attrs(Ins),
                            MvM,
                            case is_list(D0) of
                                true -> xa_air_opt_fmap_add_list(Fm, D0, Nf_1);
                                false -> Fm
                            end
                        ),
                        Fm2_1 = case ((Opstr =:= "h.refine") andalso
                            is_list(D0) andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                            true -> xa_air_opt_fmap_add_list(Fm1_1, D0, xa_air_opt_fmap_get(Fm1_1, xa_air_v_op_arg1(al_car(Args))));
                            false -> Fm1_1
                        end,
                        Fm3 = case (((Opstr =:= "h.car") orelse (Opstr =:= "h.cdr")) andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                            al_truthy(xa_air_opt_h_facts_non_nil_p(xa_air_opt_h_op_facts(al_nth(0, Args), Fm2_1)))) of
                            true ->
                                Xv_1 = xa_air_v_op_arg1(al_nth(0, Args)),
                                xa_air_opt_h_add_carcdr_parents(
                                    Xv_1,
                                    CarcdrM,
                                    xa_air_opt_fmap_add(Fm2_1, Xv_1, ["kind", "pair"]),
                                    0
                                );
                            false -> Fm2_1
                        end,
                        Ncarcdr = case (al_truthy(SingleDst) andalso
                            is_list(D0) andalso
                            ((Opstr =:= "h.car") orelse (Opstr =:= "h.cdr")) andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            (xa_air_v_op_tag(al_nth(0, Args)) =:= var)) of
                            true -> al_put(CarcdrM, D0, xa_air_v_op_arg1(al_nth(0, Args)));
                            false -> case (al_truthy(SingleDst) andalso
                                is_list(D0) andalso
                                (Opstr =:= "h.refine") andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                                true -> P = maps:get(xa_air_v_op_arg1(al_car(Args)), CarcdrM, nil),
                                case (P =:= nil orelse P =:= []) of
                                    true -> CarcdrM;
                                    false -> al_put(CarcdrM, D0, P)
                                end;
                                false -> CarcdrM
                            end
                        end,
                        xa_air_opt_h_lh_scan_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Fm3,
                            xa_air_opt_h_note_cond_src(CondM, Opstr, D0, Args),
                            Ncarcdr,
                            Npre,
                            Nce,
                            MvM
                        )
                    end
                end
            end
    end.

%% Single RPO pass of the loop-header fact-only fixpoint computing block exit fact maps.
xa_air_opt_h_lh_scan_rpo(Rpo, Blocks, PredsM, InEdgesM, RpoNum, Idom, LhPfacts, ExitM, CondM, CarcdrM, MvM) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> ExitM;
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            Bname = xa_air_blk_name(Blk),
            Bparams = xa_air_blk_params(Blk),
            Insts = xa_air_blk_insts(Blk),
            InEdges = maps:get(B, InEdgesM, nil),
            IsHandler = case xa_air_opt_h_has_handler_in_edge_p(InEdges) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_opt_tags_has_p(xa_air_blk_attrs(Blk), "handler")
            end,
            Rpreds = case ((B =:= 0) orelse al_truthy(IsHandler)) of
                true -> nil;
                false -> xa_air_opt_h_rpreds(maps:get(B, PredsM, nil), RpoNum)
            end,
            AllDone = case (Rpreds =:= nil orelse Rpreds =:= []) of
                true -> nil;
                false -> xa_air_opt_h_all_done_p(Rpreds, ExitM)
            end,
            InFm = case (B =:= 0) of
                true -> xa_air_opt_h_seed_params(Bparams, xa_air_opt_fmap_empty());
                false -> case al_truthy(IsHandler) of
                    true -> Epf = xa_air_opt_h_collect_in_param_facts(InEdges, Bparams, ExitM, #{}, nil),
                    Pfm = xa_air_opt_h_apply_edge_pfacts(Bparams, Epf, xa_air_opt_fmap_empty()),
                    xa_air_opt_h_seed_params(Bparams, Pfm);
                    false -> case ((is_list(Rpreds) andalso Rpreds =/= []) andalso
                        al_null(al_cdr(Rpreds)) andalso
                        al_truthy(AllDone)) of
                        true -> P = al_car(Rpreds),
                        Pfm_1 = xa_air_opt_h_exit_field(ExitM, P, 0),
                        Pfm1 = xa_air_opt_h_branch_edge_fact(al_at(Blocks, P), Bname, CondM, CarcdrM, Pfm_1),
                        Epf_1 = case (Bparams =:= nil orelse Bparams =:= []) of
                            true -> #{};
                            false -> xa_air_opt_h_collect_in_param_facts(InEdges, Bparams, ExitM, #{}, nil)
                        end,
                        Pfm2 = case (Bparams =:= nil orelse Bparams =:= []) of
                            true -> Pfm1;
                            false -> xa_air_opt_h_apply_edge_pfacts(Bparams, Epf_1, Pfm1)
                        end,
                        case (Bparams =:= nil orelse Bparams =:= []) of
                            true -> Pfm2;
                            false -> xa_air_opt_h_seed_params(Bparams, Pfm2)
                        end;
                        false -> case ((is_list(Rpreds) andalso Rpreds =/= []) andalso al_truthy(AllDone)) of
                            true -> P0 = al_car(Rpreds),
                            Fm0 = xa_air_opt_h_exit_field(ExitM, P0, 0),
                            Fm1 = xa_air_opt_h_inter_preds_fm(al_cdr(Rpreds), ExitM, Fm0),
                            Epf_2 = case (Bparams =:= nil orelse Bparams =:= []) of
                                true -> #{};
                                false -> xa_air_opt_h_collect_in_param_facts(InEdges, Bparams, ExitM, #{}, nil)
                            end,
                            Fm2 = case (Bparams =:= nil orelse Bparams =:= []) of
                                true -> Fm1;
                                false -> xa_air_opt_h_apply_edge_pfacts(Bparams, Epf_2, Fm1)
                            end,
                            case (Bparams =:= nil orelse Bparams =:= []) of
                                true -> Fm2;
                                false -> xa_air_opt_h_seed_params(Bparams, Fm2)
                            end;
                            false -> Dh = xa_sb_get(B, Idom),
                            Dom = case (Dh =:= nil orelse Dh =:= []) of
                                true -> 0;
                                false -> al_cdr(Dh)
                            end,
                            Pfm_2 = xa_air_opt_h_exit_field(ExitM, Dom, 3),
                            Fm1_1 = case (not (Pfm_2 =:= nil orelse Pfm_2 =:= [])) of
                                true -> Pfm_2;
                                false -> xa_air_opt_h_exit_field(ExitM, Dom, 0)
                            end,
                            Fm0_1 = case (Fm1_1 =:= nil orelse Fm1_1 =:= []) of
                                true -> xa_air_opt_fmap_empty();
                                false -> Fm1_1
                            end,
                            Lpm = maps:get(B, LhPfacts, nil),
                            Epf_3 = case (not (Lpm =:= nil orelse Lpm =:= [])) of
                                true -> Lpm;
                                false -> case (Bparams =:= nil orelse Bparams =:= []) of
                                    true -> #{};
                                    false -> xa_air_opt_h_collect_in_param_facts(InEdges, Bparams, ExitM, #{}, nil)
                                end
                            end,
                            Fm2_1 = case (Bparams =:= nil orelse Bparams =:= []) of
                                true -> Fm0_1;
                                false -> xa_air_opt_h_apply_edge_pfacts(Bparams, Epf_3, Fm0_1)
                            end,
                            case (Bparams =:= nil orelse Bparams =:= []) of
                                true -> Fm2_1;
                                false -> xa_air_opt_h_seed_params(Bparams, Fm2_1)
                            end
                        end
                    end
                end
            end,
            Sr = xa_air_opt_h_lh_scan_insts(Insts, 0, al_len(Insts), InFm, CondM, CarcdrM, nil, nil, MvM),
            Efm = al_nth(0, Sr),
            Ncond = al_nth(1, Sr),
            Ncarcdr = al_nth(4, Sr),
            Pre = case al_truthy(al_nth(3, Sr)) of
                true -> al_nth(2, Sr);
                false -> nil
            end,
            xa_air_opt_h_lh_scan_rpo(
                al_cdr(Rpo),
                Blocks,
                PredsM,
                InEdgesM,
                RpoNum,
                Idom,
                LhPfacts,
                al_put(ExitM, B, al_vec([Efm, nil, nil, Pre])),
                Ncond,
                Ncarcdr,
                MvM
            )
    end.

%% Filters a block-param fact map down to verifier-valid IR facts for each parameter.
xa_air_opt_h_filter_pm_loop(Bparams, Pm, Acc) ->
    case (Bparams =:= nil orelse Bparams =:= []) of
        true -> Acc;
        false ->
            Nm = xa_air_v_param_name(al_car(Bparams)),
            Fl = maps:get(Nm, Pm, nil),
            Vfl = case (Fl =:= nil orelse Fl =:= []) of
                true -> nil;
                false -> xa_air_opt_h_filter_ir_facts(Fl, nil)
            end,
            xa_air_opt_h_filter_pm_loop(
                al_cdr(Bparams),
                Pm,
                case (Vfl =:= nil orelse Vfl =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, Nm, Vfl)
                end
            )
    end.

%% Updates candidate loop-header parameter fact maps from all incoming edges (forward + back-edges).
xa_air_opt_h_lh_update_all(Lhs, Blocks, InEdgesM, ExitM, PrevM, OutM, Chg) ->
    case (Lhs =:= nil orelse Lhs =:= []) of
        true -> al_cons(OutM, Chg);
        false ->
            B = al_car(Lhs),
            Bparams = xa_air_blk_params(al_at(Blocks, B)),
            Epf0 = xa_air_opt_h_collect_in_param_facts(maps:get(B, InEdgesM, nil), Bparams, ExitM, #{}, nil),
            Epf = xa_air_opt_h_filter_pm_loop(Bparams, Epf0, #{}),
            Prev = maps:get(B, PrevM, nil),
            Same = ((not (Prev =:= nil orelse Prev =:= [])) andalso (Epf =:= Prev)),
            xa_air_opt_h_lh_update_all(
                al_cdr(Lhs),
                Blocks,
                InEdgesM,
                ExitM,
                PrevM,
                al_put(OutM, B, Epf),
                case Chg of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (not al_truthy(Same))
                end
            )
    end.

%% Bounded monotonically-shrinking fixpoint proving inductive loop-header block-parameter facts.
xa_air_opt_h_lh_fixpoint(Lhs, Rpo, Blocks, PredsM, InEdgesM, RpoNum, Idom, CurM, Rem, MvM) ->
    case (Rem =< 0) of
        true -> #{};
        false ->
            ExitM = xa_air_opt_h_lh_scan_rpo(Rpo, Blocks, PredsM, InEdgesM, RpoNum, Idom, CurM, #{}, #{}, #{}, MvM),
            Ur = xa_air_opt_h_lh_update_all(Lhs, Blocks, InEdgesM, ExitM, CurM, #{}, nil),
            case al_null(al_cdr(Ur)) of
                true -> al_car(Ur);
                false ->
                    xa_air_opt_h_lh_fixpoint(
                        Lhs,
                        Rpo,
                        Blocks,
                        PredsM,
                        InEdgesM,
                        RpoNum,
                        Idom,
                        al_car(Ur),
                        al_wrap((Rem - 1)),
                        MvM
                    )
            end
    end.

%% Checks whether any incoming CFG edge to a block is an exception-handler edge.
xa_air_opt_h_has_handler_in_edge_p(InEdges) ->
    case (InEdges =:= nil orelse InEdges =:= []) of
        true -> nil;
        false -> case al_truthy(al_nth(2, al_car(InEdges))) of
            true -> true;
            false -> xa_air_opt_h_has_handler_in_edge_p(al_cdr(InEdges))
        end
    end.

%% Tests whether the edge from processed predecessor `p` into block `bname` can be taken: `live-m` maps a block whose
%% `br` condition this fact pass folded to its only live successor's name, and a block entered only over dead edges to
%% 'none (all its out-edges are dead).
xa_air_opt_h_edge_live_p(P, LiveM, Bname) ->
    Lv = maps:get(P, LiveM, nil),
    ((Lv =:= nil orelse Lv =:= []) orelse (is_list(Lv) andalso (Lv =:= Bname))).

%% Keeps the predecessors in `ps` whose edge into block `bname` can still be taken (xa-air-opt-h-edge-live-p).
xa_air_opt_h_live_preds(Ps, LiveM, Bname, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_h_live_preds(
                al_cdr(Ps),
                LiveM,
                Bname,
                case al_truthy(xa_air_opt_h_edge_live_p(al_car(Ps), LiveM, Bname)) of
                    true -> al_cons(al_car(Ps), Acc);
                    false -> Acc
                end
            )
    end.

%% Keeps the incoming edges `(pred args handler-p)` of block `bname` that can still be taken.
xa_air_opt_h_live_in_edges(Eds, LiveM, Bname, Acc) ->
    case (Eds =:= nil orelse Eds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_h_live_in_edges(
                al_cdr(Eds),
                LiveM,
                Bname,
                case al_truthy(xa_air_opt_h_edge_live_p(al_car(al_car(Eds)), LiveM, Bname)) of
                    true -> al_cons(al_car(Eds), Acc);
                    false -> Acc
                end
            )
    end.

%% Name of the only successor a two-way `br` can take once the fact pass folded its condition (('k truth) in
%% cond-m), or nil while both edges stay live.
xa_air_opt_h_decided_succ(Term, CondM) ->
    case ((not (Term =:= nil orelse Term =:= [])) andalso (al_str(xa_air_term_op(Term)) =:= "br")) of
        true ->
            Targs = xa_air_term_args(Term),
            COp = al_nth(0, Targs),
            TRef = al_nth(1, Targs),
            FRef = al_nth(2, Targs),
            case ((xa_air_v_op_tag(COp) =:= var) andalso
                (xa_air_v_op_tag(TRef) =:= 'blk-ref') andalso
                (xa_air_v_op_tag(FRef) =:= 'blk-ref') andalso
                (not (xa_air_v_op_arg1(TRef) =:= xa_air_v_op_arg1(FRef)))) of
                true ->
                    Ci = maps:get(xa_air_v_op_arg1(COp), CondM, nil),
                    case (not ((is_list(Ci) andalso Ci =/= []) andalso (al_car(Ci) =:= k))) of
                        true -> nil;
                        false -> case al_truthy(al_nth(1, Ci)) of
                            true -> xa_air_v_op_arg1(TRef);
                            false -> xa_air_v_op_arg1(FRef)
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Drives AIR-H forward fact propagation in RPO order, joining predecessors, isolating catch handlers,
%% and falling back to pre-catch immediate-dominator facts at loop headers. Value, parameter and fixnum facts join
%% only predecessors whose edge is live (`live-m`), so a cascade of joins left with one live edge folds in one walk;
%% reusable check results still intersect every CFG predecessor, as they must dominate until cfold drops dead edges.
%% A single snapshot per block contains exit facts, checks, integer metadata and the optional pre-catch state.
% local
% !unique: BlksM: !map
% -spec xa_air_opt_h_facts_rpo_loop(any(), list(), any(), any(), any(), any(), any(), any(), any(), any(), any(), map(), any(), any()) -> any().
xa_air_opt_h_facts_rpo_loop(Rpo, Blocks, PredsM, InEdgesM, RpoNum, Idom, LhPfacts, ExitM, CondM, CarcdrM, Subst, BlksM, LiveM, MvM) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [Subst, BlksM];
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            Bname = xa_air_blk_name(Blk),
            Bparams0 = xa_air_blk_params(Blk),
            Insts = xa_air_blk_insts(Blk),
            Term0 = xa_air_blk_term(Blk),
            Battrs = xa_air_blk_attrs(Blk),
            Lpm = case (LhPfacts =:= nil orelse LhPfacts =:= []) of
                true -> nil;
                false -> maps:get(B, LhPfacts, nil)
            end,
            Ap = case ((Lpm =:= nil orelse Lpm =:= []) orelse (Bparams0 =:= nil orelse Bparams0 =:= [])) of
                true -> [Bparams0];
                false -> xa_air_opt_h_attach_param_facts(Bparams0, Lpm, nil, nil)
            end,
            Bparams = al_car(Ap),
            Pchg = al_cdr(Ap),
            InEdges0 = maps:get(B, InEdgesM, nil),
            IsHandler = case xa_air_opt_h_has_handler_in_edge_p(InEdges0) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_opt_tags_has_p(Battrs, "handler")
            end,
            Rpreds = case ((B =:= 0) orelse al_truthy(IsHandler)) of
                true -> nil;
                false -> xa_air_opt_h_rpreds(maps:get(B, PredsM, nil), RpoNum)
            end,
            AllDone = case (Rpreds =:= nil orelse Rpreds =:= []) of
                true -> nil;
                false -> xa_air_opt_h_all_done_p(Rpreds, ExitM)
            end,
            Lpreds = case (al_truthy(AllDone) andalso (al_len(LiveM) > 0)) of
                true -> xa_air_opt_h_live_preds(Rpreds, LiveM, Bname, nil);
                false -> Rpreds
            end,
            DeadP = case al_truthy(AllDone) of true -> (Lpreds =:= nil orelse Lpreds =:= []); false -> nil end,
            Fpreds = case (al_truthy(DeadP) orelse (Lpreds =:= Rpreds)) of
                true -> Rpreds;
                false -> case (xa_list_len(Lpreds) =:= xa_list_len(Rpreds)) of
                    true -> Rpreds;
                    false -> Lpreds
                end
            end,
            InEdges = case (Fpreds =:= Rpreds) of
                true -> InEdges0;
                false -> xa_air_opt_h_live_in_edges(InEdges0, LiveM, Bname, nil)
            end,
            InMeta = case ((B =:= 0) orelse al_truthy(IsHandler)) of
                true -> al_cons(xa_air_opt_pmap_empty(), xa_air_opt_pmap_empty());
                false -> case ((is_list(Fpreds) andalso Fpreds =/= []) andalso
                    al_null(al_cdr(Fpreds)) andalso
                    al_truthy(AllDone)) of
                    true -> Pm = xa_air_opt_h_exit_field(ExitM, al_car(Fpreds), 2),
                    case (Pm =:= nil orelse Pm =:= []) of
                        true -> al_cons(xa_air_opt_pmap_empty(), xa_air_opt_pmap_empty());
                        false -> Pm
                    end;
                    false -> case ((is_list(Fpreds) andalso Fpreds =/= []) andalso al_truthy(AllDone)) of
                        true -> Pm0 = xa_air_opt_h_exit_field(ExitM, al_car(Fpreds), 2),
                        case (Pm0 =:= nil orelse Pm0 =:= []) of
                            true -> al_cons(xa_air_opt_pmap_empty(), xa_air_opt_pmap_empty());
                            false -> xa_air_opt_h_inter_preds_meta(al_cdr(Fpreds), ExitM, Pm0)
                        end;
                        false -> al_cons(xa_air_opt_pmap_empty(), xa_air_opt_pmap_empty())
                    end
                end
            end,
            InRes = case (B =:= 0) of
                true -> al_cons(xa_air_opt_h_seed_params(Bparams, xa_air_opt_fmap_empty()), xa_air_opt_fmap_empty());
                false -> case al_truthy(IsHandler) of
                    true -> Epf = xa_air_opt_h_collect_in_param_facts(InEdges, Bparams, ExitM, #{}, nil),
                    Pfm = xa_air_opt_h_apply_edge_pfacts(Bparams, Epf, xa_air_opt_fmap_empty()),
                    al_cons(xa_air_opt_h_seed_params(Bparams, Pfm), xa_air_opt_fmap_empty());
                    false -> case ((is_list(Fpreds) andalso Fpreds =/= []) andalso
                        al_null(al_cdr(Fpreds)) andalso
                        al_truthy(AllDone)) of
                        true -> P = al_car(Fpreds),
                        Pfm_1 = xa_air_opt_h_exit_field(ExitM, P, 0),
                        Pchk = case al_null(al_cdr(Rpreds)) of
                            true -> xa_air_opt_h_exit_field(ExitM, P, 1);
                            false ->
                                xa_air_opt_h_inter_preds_chk(
                                    al_cdr(Rpreds),
                                    ExitM,
                                    xa_air_opt_h_exit_field(ExitM, al_car(Rpreds), 1)
                                )
                        end,
                        Pfm1 = xa_air_opt_h_branch_edge_fact(al_at(Blocks, P), Bname, CondM, CarcdrM, Pfm_1),
                        Epf_1 = case (Bparams =:= nil orelse Bparams =:= []) of
                            true -> #{};
                            false -> xa_air_opt_h_collect_in_param_facts(InEdges, Bparams, ExitM, #{}, nil)
                        end,
                        Pfm2 = case (Bparams =:= nil orelse Bparams =:= []) of
                            true -> Pfm1;
                            false -> xa_air_opt_h_apply_edge_pfacts(Bparams, Epf_1, Pfm1)
                        end,
                        al_cons(case (Bparams =:= nil orelse Bparams =:= []) of
    true -> Pfm2;
    false -> xa_air_opt_h_seed_params(Bparams, Pfm2)
end, Pchk);
                        false -> case ((is_list(Fpreds) andalso Fpreds =/= []) andalso al_truthy(AllDone)) of
                            true -> P0 = al_car(Fpreds),
                            Fm0 = xa_air_opt_h_exit_field(ExitM, P0, 0),
                            Fm1 = xa_air_opt_h_inter_preds_fm(al_cdr(Fpreds), ExitM, Fm0),
                            Ck1 = xa_air_opt_h_inter_preds_chk(
                                al_cdr(Rpreds),
                                ExitM,
                                xa_air_opt_h_exit_field(ExitM, al_car(Rpreds), 1)
                            ),
                            Epf_2 = case (Bparams =:= nil orelse Bparams =:= []) of
                                true -> #{};
                                false -> xa_air_opt_h_collect_in_param_facts(InEdges, Bparams, ExitM, #{}, nil)
                            end,
                            Fm2 = case (Bparams =:= nil orelse Bparams =:= []) of
                                true -> Fm1;
                                false -> xa_air_opt_h_apply_edge_pfacts(Bparams, Epf_2, Fm1)
                            end,
                            al_cons(case (Bparams =:= nil orelse Bparams =:= []) of
    true -> Fm2;
    false -> xa_air_opt_h_seed_params(Bparams, Fm2)
end, Ck1);
                            false -> Dh = xa_sb_get(B, Idom),
                            Dom = case (Dh =:= nil orelse Dh =:= []) of
                                true -> 0;
                                false -> al_cdr(Dh)
                            end,
                            Snapshot = maps:get(Dom, ExitM, nil),
                            Fm1_1 = case (Snapshot =:= nil orelse Snapshot =:= []) of
                                true -> nil;
                                false ->
                                    case al_at(Snapshot, 3) of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            al_at(Snapshot, 0)
                                    end
                            end,
                            Ck1_1 = case (Snapshot =:= nil orelse Snapshot =:= []) of
                                true -> nil;
                                false ->
                                    case al_at(Snapshot, 4) of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            al_at(Snapshot, 1)
                                    end
                            end,
                            Fm0_1 = case (Fm1_1 =:= nil orelse Fm1_1 =:= []) of
                                true -> xa_air_opt_fmap_empty();
                                false -> Fm1_1
                            end,
                            Ck0 = case (Ck1_1 =:= nil orelse Ck1_1 =:= []) of
                                true -> xa_air_opt_fmap_empty();
                                false -> Ck1_1
                            end,
                            al_cons(case (Bparams =:= nil orelse Bparams =:= []) of
    true -> Fm0_1;
    false -> xa_air_opt_h_seed_params(Bparams, Fm0_1)
end, Ck0)
                        end
                    end
                end
            end,
            Ir = xa_air_opt_h_facts_insts(
                Insts,
                0,
                al_len(Insts),
                al_car(InRes),
                al_cdr(InRes),
                CondM,
                CarcdrM,
                al_car(InMeta),
                al_cdr(InMeta),
                Subst,
                nil,
                nil,
                nil,
                nil,
                nil,
                MvM
            ),
            Ninsts = al_car(Ir),
            Ir1 = al_cdr(Ir),
            Efm = al_car(Ir1),
            Ir2 = al_cdr(Ir1),
            Echk = al_car(Ir2),
            Ir3 = al_cdr(Ir2),
            Ncond = al_car(Ir3),
            Ir4 = al_cdr(Ir3),
            Ecint = al_car(Ir4),
            Ir5 = al_cdr(Ir4),
            Eshr1 = al_car(Ir5),
            Ir6 = al_cdr(Ir5),
            Nsubst = al_car(Ir6),
            Ir7 = al_cdr(Ir6),
            Ichg = al_car(Ir7),
            Ir8 = al_cdr(Ir7),
            Ir9 = al_cdr(Ir8),
            Ir10 = al_cdr(Ir9),
            HasCe = al_car(Ir10),
            Ncarcdr = al_car(al_cdr(Ir10)),
            Nterm = xa_air_opt_subst_term(Term0, Nsubst),
            Bchg = case Pchg of
                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                _ ->
                    case Ichg of
                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                        _ ->
                            (not (Nterm =:= Term0))
                    end
            end,
            Nlive = case al_truthy(DeadP) of
                true -> al_put(LiveM, B, none);
                false ->
                    Ls = xa_air_opt_h_decided_succ(Nterm, Ncond),
                    case (Ls =:= nil orelse Ls =:= []) of
                        true -> LiveM;
                        false -> al_put(LiveM, B, Ls)
                    end
            end,
            xa_air_opt_h_facts_rpo_loop(
                al_cdr(Rpo),
                Blocks,
                PredsM,
                InEdgesM,
                RpoNum,
                Idom,
                LhPfacts,
                al_put(ExitM, B, al_vec([
                    Efm,
                    Echk,
                    al_cons(Ecint, Eshr1),
                    case al_truthy(HasCe) of
                        true -> al_car(Ir8);
                        false -> nil
                    end,
                    case al_truthy(HasCe) of
                        true -> al_car(Ir9);
                        false -> nil
                    end
                ])),
                Ncond,
                Ncarcdr,
                Nsubst,
                case al_truthy(Bchg) of
                    true -> al_put(BlksM, B, xa_air_mk_blk(B, Bname, Bparams, Ninsts, Nterm, Battrs));
                    false -> BlksM
                end,
                Nlive,
                MvM
            )
    end.

%% Overlays a sparse map of modified blocks onto the original block vector to build the updated vector.
xa_air_opt_h_merge_blks(Blocks, B, Nb, BlksM, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Nb1 = maps:get(B, BlksM, nil),
            xa_air_opt_h_merge_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                BlksM,
                al_cons(case (Nb1 =:= nil orelse Nb1 =:= []) of
                    true -> al_at(Blocks, B);
                    false -> Nb1
                end, Acc)
            )
    end.

%% Builds succs, preds, and in-edges for AIR-H facts using in-place `!map`s, skipping instruction scans without handlers.
% !unique: SuccsM: !map, PredsM: !map, InEdgesM: !map
% -spec xa_air_opt_h_cfg_loop(any(), any(), any(), any(), any(), map(), map(), map()) -> any().
xa_air_opt_h_cfg_loop(Blocks, B, Nb, Blkidx, HasHnd, SuccsM, PredsM, InEdgesM) ->
    case (B >= Nb) of
        true -> [SuccsM, PredsM, InEdgesM];
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            Tedges = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_v_term_edges_loop(xa_air_term_args(Term), Blkidx, nil)
            end,
            Alledges = case al_truthy(HasHnd) of
                true ->
                    Insts = xa_air_blk_insts(Blk),
                    Cres = xa_air_v_catch_edges_insts(Insts, 0, al_len(Insts), Blkidx, nil, #{}),
                    xa_append_fast(Tedges, al_car(Cres));
                false -> Tedges
            end,
            Succs = xa_air_v_edges_to_succs(Alledges, nil),
            xa_air_opt_h_cfg_loop(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                HasHnd,
                al_put(SuccsM, B, Succs),
                xa_air_opt_add_preds_u(B, Succs, PredsM),
                xa_air_opt_add_in_edges_u(B, Alledges, InEdgesM)
            )
    end.

%% Checks in O(B) whether any reachable block has a backedge (predecessor with RPO rank >= block's rank).
xa_air_opt_h_any_backedge_p(Rpo, PredsM, RpoNum) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> nil;
        false ->
            B = al_car(Rpo),
            case al_truthy(xa_air_opt_h_has_backedge_p(maps:get(B, PredsM, nil), xa_air_opt_rn_get(RpoNum, B), RpoNum)) of
                true -> true;
                false -> xa_air_opt_h_any_backedge_p(al_cdr(Rpo), PredsM, RpoNum)
            end
    end.

%% Single-block AIR-H needs intra-block facts and substitutions but no predecessor or exit-state tables.
% local
xa_air_opt_h_facts_one(Blocks, MvM) ->
    Blk = al_at(Blocks, 0),
    Params = xa_air_blk_params(Blk),
    Insts = xa_air_blk_insts(Blk),
    Term = xa_air_blk_term(Blk),
    Rr = al_cons([0], al_put(#{}, 0, 0)),
    Ir = xa_air_opt_h_facts_insts(
        Insts,
        0,
        al_len(Insts),
        xa_air_opt_h_seed_params(Params, xa_air_opt_fmap_empty()),
        xa_air_opt_fmap_empty(),
        #{},
        #{},
        xa_air_opt_pmap_empty(),
        xa_air_opt_pmap_empty(),
        #{},
        nil,
        nil,
        nil,
        nil,
        nil,
        MvM
    ),
    Nt = xa_air_opt_subst_term(Term, al_nth(6, Ir)),
    case (al_truthy(al_nth(7, Ir)) orelse (not (Term =:= Nt))) of
        true ->
            [
                al_vec([xa_air_mk_blk(0, xa_air_blk_name(Blk), Params, al_car(Ir), Nt, xa_air_blk_attrs(Blk))]),
                true,
                Rr
            ];
        false -> [Blocks, nil, Rr]
    end.

%% Executes AIR-H fact propagation and guard elimination with optional multi-value return-slot facts `mv-m`.
xa_air_opt_h_facts_with_rpo_mv(Blocks, Blkidx, MvM) ->
    Nb = al_len(Blocks),
    case (Nb =< 0) of
        true -> [Blocks, nil, nil];
        false -> case (Nb =:= 1) of
            true -> xa_air_opt_h_facts_one(Blocks, MvM);
            false -> xa_air_opt_h_facts_multi(Blocks, Blkidx, Nb, MvM)
        end
    end.

%% Executes AIR-H fact propagation and guard elimination over a block vector and applies deferred substs.
xa_air_opt_h_facts_with_rpo(Blocks, Blkidx) ->
    xa_air_opt_h_facts_with_rpo_mv(Blocks, Blkidx, nil).

%% Propagate facts where multiple blocks can contribute incoming facts or exceptional edges.
% local
% -spec xa_air_opt_h_facts_multi(any(), any(), integer(), any()) -> any().
xa_air_opt_h_facts_multi(Blocks, Blkidx, Nb, MvM) ->
    HasHnd = xa_air_opt_has_handler_p(Blocks, 0, Nb),
    Hcfg = xa_air_opt_h_cfg_loop(Blocks, 0, Nb, Blkidx, HasHnd, #{}, #{}, #{}),
    Rpo = xa_air_opt_rpo_dense(Blocks, Blkidx, HasHnd, al_nth(0, Hcfg)),
    RpoNum = xa_air_opt_rpo_rank(Rpo, Nb),
    RpoPair = al_cons(Rpo, RpoNum),
    PredsM = al_nth(1, Hcfg),
    InEdgesM = al_nth(2, Hcfg),
    HasLoop = xa_air_opt_h_any_backedge_p(Rpo, PredsM, RpoNum),
    Idom = case al_truthy(HasLoop) of
        true ->
            case (is_tuple(RpoNum) andalso element(1, RpoNum) =:= al_vec) of
                true -> xa_air_opt_idom_dense(Rpo, PredsM, Nb, RpoNum);
                false -> xa_air_v_compute_idom_loop(Rpo, PredsM, al_put(#{}, 0, 0), xa_air_opt_rn_map(Rpo, RpoNum))
            end;
        false -> #{}
    end,
    Lhs = case al_truthy(HasLoop) of
        true -> xa_air_opt_h_find_lh_bparams(Rpo, Blocks, PredsM, InEdgesM, RpoNum, nil);
        false -> nil
    end,
    LhPfacts = case (Lhs =:= nil orelse Lhs =:= []) of
        true -> nil;
        false -> xa_air_opt_h_lh_fixpoint(Lhs, Rpo, Blocks, PredsM, InEdgesM, RpoNum, Idom, #{}, 3, MvM)
    end,
    AllVis = (xa_air_opt_rn_count(RpoNum) =:= Nb),
    Res = xa_air_opt_h_facts_rpo_loop(
        Rpo,
        Blocks,
        PredsM,
        InEdgesM,
        case al_truthy(AllVis) of
            true -> nil;
            false -> RpoNum
        end,
        Idom,
        LhPfacts,
        #{},
        #{},
        #{},
        #{},
        #{},
        #{},
        MvM
    ),
    Subst = al_nth(0, Res),
    BlksM = al_nth(1, Res),
    Changed = (al_len(BlksM) > 0),
    HasSubst = (al_len(Subst) > 0),
    case (al_truthy(Changed) orelse al_truthy(HasSubst)) of
        true ->
            Next = case al_truthy(Changed) of
                true -> xa_air_opt_h_merge_blks(Blocks, 0, Nb, BlksM, nil);
                false -> Blocks
            end,
            [
                case ((not al_truthy(HasSubst)) orelse al_truthy(AllVis)) of
                    true -> Next;
                    false -> xa_air_opt_apply_subst_blks(Next, 0, Nb, Subst, nil)
                end,
                true,
                RpoPair
            ];
        false -> [Blocks, nil, RpoPair]
    end.

%% Runs AIR-H fact propagation over raw block arrays and returns `(blocks . changed-p)`.
xa_air_opt_h_facts_core(Blocks, Blkidx) ->
    R = xa_air_opt_h_facts_with_rpo(Blocks, Blkidx),
    al_cons(al_nth(0, R), al_nth(1, R)).

%% Standalone AIR-H fact-propagation and redundant-check elimination pass on a function.
xa_air_opt_h_facts(Fn) ->
    R = xa_air_opt_h_facts_core(xa_air_fn_blocks(Fn), xa_air_fn_blkidx(Fn)),
    case al_null(al_cdr(R)) of
        true -> Fn;
        false -> xa_air_opt_rebuild_fn(Fn, al_car(R))
    end.

%% H-level Constant Folding & Branch Simplification
%% Resolves an AIR-H operand to a tagged constant (nil, case-folded sym, or 61-bit fix) from immediates or cval-m.
xa_air_opt_h_resolve_cval(Opnd, CvalM) ->
    case (not (is_list(Opnd) andalso Opnd =/= [])) of
        true -> nil;
        false ->
            Tag = al_car(Opnd),
            case (Tag =:= 'imm-nil') of
                true -> [nil];
                false -> case (Tag =:= 'imm-t') of
                    true -> al_cons(sym, "t");
                    false -> case (Tag =:= 'imm-sym') of
                        true -> al_cons(sym, string:lowercase(al_str(al_nth(1, Opnd))));
                        false -> case (Tag =:= 'imm-i') of
                            true -> N = al_nth(1, Opnd),
                            case al_truthy(xa_air_l_fixnum_fits(N)) of
                                true -> al_cons(fix, N);
                                false -> nil
                            end;
                            false -> case (Tag =:= var) of
                                true -> maps:get(al_nth(1, Opnd), CvalM, nil);
                                false -> case (Tag =:= 'imm-data') of
                                    true -> Literals = maps:get('literal-vecs', CvalM, nil),
                                    V = case (Literals =:= nil orelse Literals =:= []) of
                                        true -> nil;
                                        false -> maps:get(al_str(al_nth(1, Opnd)), Literals, nil)
                                    end,
                                    case (V =:= nil orelse V =:= []) of
                                        true -> nil;
                                        false -> al_cons(vec, V)
                                    end;
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Evaluates h.eq statically for identical SSA vars or resolved constants (folding t with sym t, case-insensitive).
xa_air_opt_h_eval_eq(AOp, BOp, CvalM) ->
    case ((xa_air_v_op_tag(AOp) =:= var) andalso
        (xa_air_v_op_tag(BOp) =:= var) andalso
        (xa_air_v_op_arg1(AOp) =:= xa_air_v_op_arg1(BOp))) of
        true -> al_cons(true, true);
        false ->
            Ca = xa_air_opt_h_resolve_cval(AOp, CvalM),
            Cb = xa_air_opt_h_resolve_cval(BOp, CvalM),
            case ((Ca =:= nil orelse Ca =:= []) orelse (Cb =:= nil orelse Cb =:= [])) of
                true -> nil;
                false ->
                    Ta = al_car(Ca),
                    Tb = al_car(Cb),
                    case (not (Ta =:= Tb)) of
                        true -> [true];
                        false -> case ((Ta =:= nil) orelse (Ta =:= true)) of
                            true -> al_cons(true, true);
                            false -> case (Ta =:= sym) of
                                true -> al_cons(true, (al_cdr(Ca) =:= al_cdr(Cb)));
                                false -> case (Ta =:= fix) of
                                    true -> al_cons(true, (al_cdr(Ca) == al_cdr(Cb)));
                                    false -> nil
                                end
                            end
                        end
                    end
            end
    end.

%% Constant-folds wrapping fixnum binary ops (h.fx.*), leaving division or modulo by zero unfolded.
xa_air_opt_h_eval_fx_bin(Opstr, A, B) ->
    case (Opstr =:= "h.fx.add") of
        true -> al_cons(true, al_wrap((A + B)));
        false -> case (Opstr =:= "h.fx.sub") of
            true -> al_cons(true, al_wrap((A - B)));
            false -> case (Opstr =:= "h.fx.mul") of
                true -> al_cons(true, al_wrap((A * B)));
                false -> case (Opstr =:= "h.fx.and") of
                    true -> al_cons(true, (A band B));
                    false -> case (Opstr =:= "h.fx.or") of
                        true -> al_cons(true, (A bor B));
                        false -> case (Opstr =:= "h.fx.xor") of
                            true -> al_cons(true, (A bxor B));
                            false -> case (Opstr =:= "h.fx.shl") of
                                true -> al_cons(true, al_wrap((A bsl (B band 63))));
                                false -> case (Opstr =:= "h.fx.shr") of
                                    true -> al_cons(true, (A bsr (B band 63)));
                                    false -> case ((Opstr =:= "h.fx.div") andalso (not (B == 0))) of
                                        true -> al_cons(true, al_wrap(al_div(A, B)));
                                        false -> case ((Opstr =:= "h.fx.mod") andalso (not (B == 0))) of
                                            true -> al_cons(true, al_mod(A, B));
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

%% Constant-folds fixnum and generic numeric comparisons on two known fixnums.
xa_air_opt_h_eval_fx_cmp(Opstr, A, B) ->
    case ((Opstr =:= "h.fx.eq") orelse (Opstr =:= "h.num.eq")) of
        true -> al_cons(true, (A == B));
        false -> case ((Opstr =:= "h.fx.lt") orelse (Opstr =:= "h.lt")) of
            true -> al_cons(true, (A < B));
            false -> case ((Opstr =:= "h.fx.le") orelse (Opstr =:= "h.le")) of
                true -> al_cons(true, (A =< B));
                false -> case ((Opstr =:= "h.fx.gt") orelse (Opstr =:= "h.gt")) of
                    true -> al_cons(true, (A > B));
                    false -> case ((Opstr =:= "h.fx.ge") orelse (Opstr =:= "h.ge")) of
                        true -> al_cons(true, (A >= B));
                        false -> nil
                    end
                end
            end
        end
    end.

%% Constant-folds generic h.add/h.sub/h.mul on two fixnums only when the exact result fits in 61 bits
%% so BigInt-promoting arithmetic is never mis-folded.
xa_air_opt_h_eval_gen_arith(Opstr, A, B) ->
    R = case (Opstr =:= "h.add") of
        true -> (A + B);
        false -> case (Opstr =:= "h.sub") of
            true -> (A - B);
            false -> case (Opstr =:= "h.mul") of
                true -> (A * B);
                false -> nil
            end
        end
    end,
    case (is_number(R) andalso al_truthy(xa_air_l_fixnum_fits(R))) of
        true -> al_cons(true, R);
        false -> nil
    end.

%% Evaluates safe scalar projections of a boxed static vector, preserving errors on other operands.
xa_air_opt_h_cfold_vec_read(Op, Args, CvalM) ->
    A = xa_air_opt_h_resolve_cval(al_car(Args), CvalM),
    case (not (al_car(A) =:= vec)) of
        true -> nil;
        false ->
            V = al_cdr(A),
            N = al_len(V),
            case (Op =:= "h.vec.len") of
                true -> al_cons(fix, N);
                false ->
                    Idx = xa_air_opt_h_resolve_cval(al_nth(1, Args), CvalM),
                    I = al_cdr(Idx),
                    case ((al_car(Idx) =:= fix) andalso (I >= 0) andalso (I < N)) of
                        true ->
                            E = al_at(V, I),
                            case (is_number(E) andalso (not is_float(E)) andalso al_truthy(xa_air_l_fixnum_fits(E))) of
                                true -> al_cons(fix, E);
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Intra-block AIR-H constant folding for immutable vector reads, predicates, and scalar arithmetic.
xa_air_opt_h_cfold_insts(Insts, I, N, CvalM, Cb1M, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Insts
                end,
                CvalM,
                Cb1M,
                Chg
            ];
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            Op = xa_air_inst_op(Ins),
            Args = xa_air_inst_args(Ins),
            Facts = xa_air_inst_facts(Ins),
            Src = xa_air_inst_src(Ins),
            Attrs = xa_air_inst_attrs(Ins),
            Opstr = case is_list(Op) of
                true -> Op;
                false -> al_str(Op)
            end,
            D0 = case (is_list(Dsts) andalso Dsts =/= []) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            case ((Opstr =:= "h.const") andalso is_list(D0) andalso (is_list(Args) andalso Args =/= [])) of
                true -> Cv = xa_air_opt_h_resolve_cval(al_nth(0, Args), CvalM),
                xa_air_opt_h_cfold_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    case (Cv =:= nil orelse Cv =:= []) of
                        true -> CvalM;
                        false -> al_put(CvalM, D0, Cv)
                    end,
                    Cb1M,
                    al_cons(Ins, Acc),
                    Chg
                );
                false -> case ((Opstr =:= "h.refine") andalso is_list(D0) andalso (is_list(Args) andalso Args =/= [])) of
                    true -> Cv_1 = xa_air_opt_h_resolve_cval(al_car(Args), CvalM),
                    case ((is_list(Cv_1) andalso Cv_1 =/= []) andalso
                        (al_car(Cv_1) =:= fix) andalso
                        (Attrs =:= nil orelse Attrs =:= []) andalso
                        al_truthy(xa_air_opt_h_refine_prefix_ok_p(Insts, al_wrap((I + 1)), N, al_put(CvalM, D0, Cv_1)))) of
                        true ->
                            xa_air_opt_h_cfold_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                al_put(CvalM, D0, Cv_1),
                                Cb1M,
                                al_cons(xa_air_mk_inst(Dsts, "h.const", [['imm-i', al_cdr(Cv_1)]], ["fix"], Src, nil), Acc),
                                true
                            );
                        false ->
                            xa_air_opt_h_cfold_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                case (not (Cv_1 =:= nil orelse Cv_1 =:= [])) of
                                    true -> al_put(CvalM, D0, Cv_1);
                                    false -> CvalM
                                end,
                                Cb1M,
                                al_cons(Ins, Acc),
                                Chg
                            )
                    end;
                    false -> case (is_list(D0) andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        ((Opstr =:= "h.vec.len") orelse (Opstr =:= "h.vec.ref"))) of
                        true -> Cv_2 = xa_air_opt_h_cfold_vec_read(Opstr, Args, CvalM),
                        case (Cv_2 =:= nil orelse Cv_2 =:= []) of
                            true -> xa_air_opt_h_cfold_insts(Insts, al_wrap((I + 1)), N, CvalM, Cb1M, al_cons(Ins, Acc), Chg);
                            false ->
                                Ni = xa_air_mk_inst(Dsts, "h.const", [['imm-i', al_cdr(Cv_2)]], ["fix"], Src, nil),
                                xa_air_opt_h_cfold_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    al_put(CvalM, D0, Cv_2),
                                    Cb1M,
                                    al_cons(Ni, Acc),
                                    true
                                )
                        end;
                        false -> case ((Opstr =:= "h.is") andalso
                            is_list(D0) andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            (xa_air_v_op_tag(al_car(Args)) =:= 'imm-kind') andalso
                            (xa_air_v_op_arg1(al_car(Args)) =:= "vec") andalso
                            (al_car(xa_air_opt_h_resolve_cval(al_nth(1, Args), CvalM)) =:= vec)) of
                            true -> Ni_1 = xa_air_opt_h_b1_fold_inst(Dsts, Src, Attrs, true),
                            xa_air_opt_h_cfold_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                CvalM,
                                al_put(Cb1M, D0, '$alien:sym:true'),
                                al_cons(Ni_1, Acc),
                                true
                            );
                            false -> case ((Opstr =:= "h.null?") andalso is_list(D0) andalso (is_list(Args) andalso Args =/= [])) of
                                true -> Ca = xa_air_opt_h_resolve_cval(al_nth(0, Args), CvalM),
                                case (Ca =:= nil orelse Ca =:= []) of
                                    true -> xa_air_opt_h_cfold_insts(Insts, al_wrap((I + 1)), N, CvalM, Cb1M, al_cons(Ins, Acc), Chg);
                                    false ->
                                        Truth = (al_car(Ca) =:= nil),
                                        Nins = xa_air_opt_h_b1_fold_inst(Dsts, Src, Attrs, Truth),
                                        xa_air_opt_h_cfold_insts(
                                            Insts,
                                            al_wrap((I + 1)),
                                            N,
                                            CvalM,
                                            al_put(Cb1M, D0, case al_truthy(Truth) of
                                                true -> '$alien:sym:true';
                                                false -> '$alien:sym:false'
                                            end),
                                            al_cons(Nins, Acc),
                                            true
                                        )
                                end;
                                false -> case (((Opstr =:= "h.eq") orelse (Opstr =:= "h.ne")) andalso
                                    is_list(D0) andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    al_pairp(al_cdr(Args))) of
                                    true -> Er = xa_air_opt_h_eval_eq(al_nth(0, Args), al_nth(1, Args), CvalM),
                                    case (Er =:= nil orelse Er =:= []) of
                                        true -> xa_air_opt_h_cfold_insts(Insts, al_wrap((I + 1)), N, CvalM, Cb1M, al_cons(Ins, Acc), Chg);
                                        false ->
                                            Truth_1 = case (Opstr =:= "h.eq") of
                                                true -> al_cdr(Er);
                                                false -> (not al_truthy(al_cdr(Er)))
                                            end,
                                            Nins_1 = xa_air_opt_h_b1_fold_inst(Dsts, Src, Attrs, Truth_1),
                                            xa_air_opt_h_cfold_insts(
                                                Insts,
                                                al_wrap((I + 1)),
                                                N,
                                                CvalM,
                                                al_put(Cb1M, D0, case al_truthy(Truth_1) of
                                                    true -> '$alien:sym:true';
                                                    false -> '$alien:sym:false'
                                                end),
                                                al_cons(Nins_1, Acc),
                                                true
                                            )
                                    end;
                                    false -> case (is_list(D0) andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                        true -> Ca_1 = xa_air_opt_h_resolve_cval(al_nth(0, Args), CvalM),
                                        case ((not (Ca_1 =:= nil orelse Ca_1 =:= [])) andalso (al_car(Ca_1) =:= fix)) of
                                            true ->
                                                Cb = xa_air_opt_h_resolve_cval(al_nth(1, Args), CvalM),
                                                case ((not (Cb =:= nil orelse Cb =:= [])) andalso (al_car(Cb) =:= fix)) of
                                                    true ->
                                                        Av = al_cdr(Ca_1),
                                                        Bv = al_cdr(Cb),
                                                        Fxr = xa_air_opt_h_eval_fx_bin(Opstr, Av, Bv),
                                                        Gar = case (Fxr =:= nil orelse Fxr =:= []) of
                                                            true -> xa_air_opt_h_eval_gen_arith(Opstr, Av, Bv);
                                                            false -> Fxr
                                                        end,
                                                        case (not (Gar =:= nil orelse Gar =:= [])) of
                                                            true ->
                                                                Rv = xa_air_opt_fx_wrap(al_cdr(Gar)),
                                                                Nf = xa_air_opt_facts_add(xa_air_opt_facts_del_unique(Facts), "fix"),
                                                                Nins_2 = xa_air_mk_inst(Dsts, "h.const", [['imm-i', Rv]], Nf, Src, Attrs),
                                                                xa_air_opt_h_cfold_insts(
                                                                    Insts,
                                                                    al_wrap((I + 1)),
                                                                    N,
                                                                    al_put(CvalM, D0, al_cons(fix, Rv)),
                                                                    Cb1M,
                                                                    al_cons(Nins_2, Acc),
                                                                    true
                                                                );
                                                            false ->
                                                                Cmpr = xa_air_opt_h_eval_fx_cmp(Opstr, Av, Bv),
                                                                case (Cmpr =:= nil orelse Cmpr =:= []) of
                                                                    true -> xa_air_opt_h_cfold_insts(Insts, al_wrap((I + 1)), N, CvalM, Cb1M, al_cons(Ins, Acc), Chg);
                                                                    false ->
                                                                        Truth_2 = al_cdr(Cmpr),
                                                                        Nins_3 = xa_air_opt_h_b1_fold_inst(Dsts, Src, Attrs, Truth_2),
                                                                        xa_air_opt_h_cfold_insts(
                                                                            Insts,
                                                                            al_wrap((I + 1)),
                                                                            N,
                                                                            CvalM,
                                                                            al_put(Cb1M, D0, case al_truthy(Truth_2) of
                                                                                true -> '$alien:sym:true';
                                                                                false -> '$alien:sym:false'
                                                                            end),
                                                                            al_cons(Nins_3, Acc),
                                                                            true
                                                                        )
                                                                end
                                                        end;
                                                    false -> xa_air_opt_h_cfold_insts(Insts, al_wrap((I + 1)), N, CvalM, Cb1M, al_cons(Ins, Acc), Chg)
                                                end;
                                            false -> xa_air_opt_h_cfold_insts(Insts, al_wrap((I + 1)), N, CvalM, Cb1M, al_cons(Ins, Acc), Chg)
                                        end;
                                        false -> xa_air_opt_h_cfold_insts(Insts, al_wrap((I + 1)), N, CvalM, Cb1M, al_cons(Ins, Acc), Chg)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Strips "unique" and "young" ownership facts when folding a defining instruction into a constant.
xa_air_opt_facts_del_unique(Facts) ->
    xa_air_opt_attrs_del_loop(xa_air_opt_attrs_del_loop(Facts, "unique", nil), "young", nil).

%% Rewrites a conditional br terminator into an unconditional jump when its b1 condition is statically known.
xa_air_opt_cfold_term(Term, Cb1M) ->
    case ((not (Term =:= nil orelse Term =:= [])) andalso (al_str(xa_air_term_op(Term)) =:= "br")) of
        true ->
            Args = xa_air_term_args(Term),
            COp = al_nth(0, Args),
            case (xa_air_v_op_tag(COp) =:= var) of
                true ->
                    Cv = maps:get(xa_air_v_op_arg1(COp), Cb1M, nil),
                    case (Cv =:= nil orelse Cv =:= []) of
                        true -> Term;
                        false ->
                            Tgt = case (Cv =:= '$alien:sym:true') of
                                true -> al_nth(1, Args);
                                false -> al_nth(2, Args)
                            end,
                            xa_air_mk_term("jump", [Tgt], xa_air_term_src(Term), xa_air_term_attrs(Term))
                    end;
                false -> Term
            end;
        false -> Term
    end.

%% Runs AIR-H constant folding and branch simplification across blocks in RPO order.
xa_air_opt_h_cfold_rpo_loop(Rpo, Blocks, CvalM, Cb1M, BlksM) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> BlksM;
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Ir = xa_air_opt_h_cfold_insts(Insts, 0, al_len(Insts), CvalM, Cb1M, nil, nil),
            Ncval = al_nth(1, Ir),
            Ncb1 = al_nth(2, Ir),
            Ichg = al_nth(3, Ir),
            Term0 = xa_air_blk_term(Blk),
            Nterm = xa_air_opt_cfold_term(Term0, Ncb1),
            Bchg = case Ichg of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not (Nterm =:= Term0))
            end,
            NblksM = case al_truthy(Bchg) of
                true ->
                    al_put(BlksM, B, xa_air_mk_blk(
    B,
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    al_nth(0, Ir),
    Nterm,
    xa_air_blk_attrs(Blk)
));
                false -> BlksM
            end,
            xa_air_opt_h_cfold_rpo_loop(al_cdr(Rpo), Blocks, Ncval, Ncb1, NblksM)
    end.

%% Executes AIR-H constant folding and branch simplification on a block vector and merges modified blocks.
xa_air_opt_h_cfold_with_rpo(Blocks, Blkidx, RpoOpt, Literals) ->
    Nb = al_len(Blocks),
    case (Nb =< 0) of
        true -> [Blocks];
        false ->
            Rpo = case (Nb =:= 1) of
                true -> [0];
                false -> case (not (RpoOpt =:= nil orelse RpoOpt =:= [])) of
                    true -> RpoOpt;
                    false -> al_car(xa_air_opt_blks_rpo(Blocks, Blkidx))
                end
            end,
            Cvals = case (Literals =:= nil orelse Literals =:= []) of
                true -> #{};
                false -> al_put(#{}, 'literal-vecs', Literals)
            end,
            BlksM = xa_air_opt_h_cfold_rpo_loop(Rpo, Blocks, Cvals, #{}, #{}),
            case (al_len(BlksM) =:= 0) of
                true -> [Blocks];
                false -> al_cons(xa_air_opt_h_merge_blks(Blocks, 0, Nb, BlksM, nil), true)
            end
    end.

%% Runs AIR-H constant folding and branch simplification without a cached RPO, returning `(blocks . changed-p)`.
xa_air_opt_h_cfold_core(Blocks, Blkidx) ->
    xa_air_opt_h_cfold_with_rpo(Blocks, Blkidx, nil, nil).

%% Standalone AIR-H constant-folding and branch-simplification pass on a function.
xa_air_opt_h_cfold(Fn) ->
    R = xa_air_opt_h_cfold_core(xa_air_fn_blocks(Fn), xa_air_fn_blkidx(Fn)),
    case al_null(al_cdr(R)) of
        true -> Fn;
        false -> xa_air_opt_rebuild_fn(Fn, al_car(R))
    end.

%% H-level DCE & unreachable block pruning
%% Prunes CFG-unreachable blocks and runs reverse-RPO effect-safe DCE on an AIR-H function.
xa_air_opt_h_dce(Fn) ->
    xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(Fn)).

%% Bounded Leaf Inliner at AIR-H
%% True when `fn` carries a wproof-pinned or finalized attribute that inlining must never inline or mutate.
% local
xa_air_opt_h_inline_pinned_p(Fn) ->
    Attrs = xa_air_fn_attrs(Fn),
    case xa_air_v_has_attr_p(Attrs, "wproof") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_v_has_attr_p(Attrs, "wproof-body") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_air_v_has_attr_p(Attrs, "wproof-calls") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xa_air_v_has_attr_p(Attrs, "h-final")
                    end
            end
    end.

%% Rejects AIR-H candidates with instrumentation, special entry/wproof ABI, or dynamic return arity.
xa_air_opt_h_inline_fn_forbidden_attr_p(Fn) ->
    Attrs = xa_air_fn_attrs(Fn),
    case xa_air_v_has_attr_p(Attrs, "noinline") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_v_has_attr_p(Attrs, "entry") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_air_v_has_attr_p(Attrs, "noguard") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xa_air_v_has_attr_p(Attrs, "prof-fid") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xa_air_v_has_attr_p(Attrs, "trace") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case xa_air_v_has_attr_p(Attrs, "noreturn") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case xa_air_v_has_attr_p(Attrs, "var-results") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            xa_air_opt_h_inline_pinned_p(Fn)
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Checks whether any destination SSA value carries the "unique" FBIP ownership fact (blocking inlining).
xa_air_opt_h_inline_dsts_unique_p(Dsts, Valtbl) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_dst_name(al_car(Dsts)), Valtbl), "unique")) of
            true -> true;
            false -> xa_air_opt_h_inline_dsts_unique_p(al_cdr(Dsts), Valtbl)
        end
    end.

%% Verifies that none of a candidate callee's parameters carry "unique" ownership facts.
xa_air_opt_h_inline_params_ok_p(Params, Valtbl) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> true;
        false ->
            P = al_car(Params),
            Nm = xa_air_v_param_name(P),
            case (al_truthy(xa_air_v_has_fact_p(xa_air_v_param_facts(P), "unique")) orelse
                al_truthy(xa_air_v_has_fact_p(xa_air_v_val_facts(Nm, Valtbl), "unique"))) of
                true -> nil;
                false -> xa_air_opt_h_inline_params_ok_p(al_cdr(Params), Valtbl)
            end
    end.

%% Ensures every imm-data operand in a candidate callee references immutable data (vector literals; boxed f64 if `rt-ok`).
xa_air_opt_h_inline_data_ok_p(Args, DataKinds) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false ->
            A = al_car(Args),
            case (xa_air_v_op_tag(A) =:= 'imm-data') of
                true ->
                    Dk = maps:get(al_str(xa_air_v_op_arg1(A)), DataKinds, nil),
                    case ((Dk =:= "string") orelse
                        (Dk =:= "symbol") orelse
                        (Dk =:= "bigint") orelse
                        (Dk =:= "vec") orelse
                        ((Dk =:= "f64") andalso al_truthy(maps:get('rt-ok', DataKinds, nil)))) of
                        true -> xa_air_opt_h_inline_data_ok_p(al_cdr(Args), DataKinds);
                        false -> nil
                    end;
                false -> xa_air_opt_h_inline_data_ok_p(al_cdr(Args), DataKinds)
            end
    end.

%% Whitelist of non-reentrant, non-allocating leaf runtime routines that only read or write foreign/ffi
%% memory and never capture continuations, inspect caller frames, mutate the sandbox TLS slot or invoke
%% closures. Added so small `!ffi` helpers (streaming parsers, scanners) that call just one of these
%% leaves can be inlined at AIR-H, letting GVN eliminate repeated `rdi` / `sandbox` checks across calls.
xa_air_opt_h_inline_leaf_rt_p(RtName) ->
    case (not is_list(RtName)) of
        true -> nil;
        false ->
            ((RtName =:= "rt_ffi_find_json_special") orelse
                (RtName =:= "rt_ffi_skip_json_ws") orelse
                (RtName =:= "rt_ffi_span_eq") orelse
                (RtName =:= "rt_ffi_memeq") orelse
                (RtName =:= "rt_ffi_copy_at") orelse
                (RtName =:= "rt_ffi_memcpy") orelse
                (RtName =:= "rt_ffi_memset") orelse
                (RtName =:= "rt_ffi_read_u8") orelse
                (RtName =:= "rt_ffi_write_u8") orelse
                (RtName =:= "rt_ffi_read_i64_fx") orelse
                (RtName =:= "rt_ffi_read_i32") orelse
                (RtName =:= "rt_ffi_read_u32") orelse
                (RtName =:= "rt_ffi_write_i32") orelse
                (RtName =:= "rt_ffi_read_u32_be") orelse
                (RtName =:= "rt_ffi_write_u32_be") orelse
                (RtName =:= "rt_ffi_read_u64_be") orelse
                (RtName =:= "rt_ffi_write_u64_be") orelse
                (RtName =:= "rt_ffi_write_i64") orelse
                (RtName =:= "rt_ffi_read_f64") orelse
                (RtName =:= "rt_ffi_write_f64") orelse
                (RtName =:= "rt_ffi_read_f32") orelse
                (RtName =:= "rt_ffi_write_f32") orelse
                (RtName =:= "rt_ffi_f64_dot_ptr") orelse
                (RtName =:= "rt_ffi_scan_copy_json_str") orelse
                (RtName =:= "rt_ffi_parse_i64_to") orelse
                (RtName =:= "rt_ffi_read_leb128_to") orelse
                (RtName =:= "rt_ffi_read_zigzag_to") orelse
                (RtName =:= "rt_ffi_read_zigzag_array") orelse
                (RtName =:= "rt_ffi_parse_f64_to") orelse
                (RtName =:= "rt_ffi_write_leb128") orelse
                (RtName =:= "rt_ffi_write_zigzag") orelse
                (RtName =:= "rt_ffi_write_zigzag_from") orelse
                (RtName =:= "rt_ffi_write_zigzag_array") orelse
                (RtName =:= "rt_ffi_write_bytes") orelse
                (RtName =:= "rt_ffi_write_i64_dec"))
    end.

%% True when a direct `call`/`call.u` inside a candidate acyclic callee is safe to clone during AIR-H inlining.
%% Accepts only a static `imm-sym` target distinct from the enclosing callee name (blocking direct self-recursion
%% expansion; caller-name indirect recursion is already bounded by the 360/200-inst caller growth budget and the
%% 2-pass cap in `xa-air-opt-h-inline-local-fns`). Rejects `ret-guard`/`handler`/`noinline`/`unique`/`caps`/
%% `safepoint` attrs (accepting only absent or `(cap ffi)` matching `xa-air-opt-h-inline-call-rt-ok-p`), `unique`
%% facts, `unique` dsts, and enforces immutable-data args. Enables fast-path / cold-slow-path helper inlining.
%% Under the `keep-frames` data-kinds flag (`xa-air-opt-h-inline-mod`) it accepts none: the callee's frame is live
%% across such a non-tail call, so cloning it would drop that frame from runtime backtraces.
xa_air_opt_h_inline_dir_call_ok_p(Opstr, CalleeName, Valtbl, DataKinds, Args, Attrs, Facts, Dsts) ->
    case al_null(maps:get('keep-frames', DataKinds, nil)) of
        true ->
            case ((Opstr =:= "call") orelse (Opstr =:= "call.u")) of
                true ->
                    case (is_list(Args) andalso Args =/= []) of
                        true ->
                            case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') of
                                true ->
                                    case (not (al_str(xa_air_v_op_arg1(al_car(Args))) =:= CalleeName)) of
                                        true ->
                                            case (not al_truthy(xa_air_v_has_attr_p(Attrs, "ret-guard"))) of
                                                true ->
                                                    case (not al_truthy(xa_air_v_has_attr_p(Attrs, "handler"))) of
                                                        true ->
                                                            case (not al_truthy(xa_air_v_has_attr_p(Attrs, "noinline"))) of
                                                                true ->
                                                                    case al_truthy(begin
                                                                        Ca = xa_air_v_get_attr(Attrs, "cap"),
                                                                        ((Ca =:= nil orelse Ca =:= []) orelse (al_str(al_cdr(Ca)) =:= "ffi"))
                                                                    end) of
                                                                        true ->
                                                                            case (not al_truthy(xa_air_v_has_attr_p(Attrs, "caps"))) of
                                                                                true ->
                                                                                    case (not al_truthy(xa_air_v_has_attr_p(Attrs, "safepoint"))) of
                                                                                        true ->
                                                                                            case (not al_truthy(xa_air_v_has_attr_p(Attrs, "unique"))) of
                                                                                                true ->
                                                                                                    case (not al_truthy(xa_air_v_has_fact_p(Facts, "unique"))) of
                                                                                                        true ->
                                                                                                            case (not al_truthy(xa_air_opt_h_inline_dsts_unique_p(Dsts, Valtbl))) of
                                                                                                                true ->
                                                                                                                    xa_air_opt_h_inline_data_ok_p(Args, DataKinds);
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

%% Zero-alloc pure non-reentrant string/bytes/len runtime leaves safe to clone inside `-O2` multi-value (`mv-rt`) callees.
% local
xa_air_opt_h_inline_o2_rt_p(RtName, DataKinds) ->
    ((not al_null(maps:get('rt-ok', DataKinds, nil))) andalso
        (not al_null(maps:get('mv-rt', DataKinds, nil))) andalso
        ((RtName =:= "rt_b_len") orelse
            (RtName =:= "rt_b_string_length") orelse
            (RtName =:= "rt_b_vec_len") orelse
            (RtName =:= "rt_b_i64_vec_len") orelse
            (RtName =:= "rt_b_i32_vec_len") orelse
            (RtName =:= "rt_b_u8_vec_len") orelse
            (RtName =:= "rt_b_f64_vec_len") orelse
            (RtName =:= "rt_b_f32_vec_len") orelse
            (RtName =:= "rt_b_bytes_find_byte") orelse
            (RtName =:= "rt_b_bytes_find_byte_in") orelse
            (RtName =:= "rt_b_bytes_skip_ws") orelse
            (RtName =:= "rt_b_bytes_find_json_special") orelse
            (RtName =:= "rt_b_bytes_byte") orelse
            (RtName =:= "rt_b_bytes_scan_atom") orelse
            (RtName =:= "rt_b_char_code_at") orelse
            (RtName =:= "rt_b_string_eq_at") orelse
            (RtName =:= "rt_b_string_find"))).

%% True when a `call.rt` is to a whitelisted leaf runtime safe to clone in an inline (no `unique`/`ret-guard`/
%% `handler`/`caps`/`noinline` attrs, only absent or `(cap ffi)`, no `unique` facts or dsts, immutable data args).
xa_air_opt_h_inline_call_rt_ok_p(Ins, Valtbl, DataKinds, Args, Attrs, Facts, Dsts) ->
    case (is_list(Args) andalso Args =/= []) of
        true ->
            case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') of
                true ->
                    case al_truthy(begin
                        Rtn = al_str(xa_air_v_op_arg1(al_car(Args))),
                        case xa_air_opt_sroa_inl_rt_p(Rtn, DataKinds) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xa_air_opt_h_inline_o2_rt_p(Rtn, DataKinds)
                        end
                    end) of
                        true ->
                            case (not al_truthy(xa_air_v_has_attr_p(Attrs, "ret-guard"))) of
                                true ->
                                    case (not al_truthy(xa_air_v_has_attr_p(Attrs, "handler"))) of
                                        true ->
                                            case (not al_truthy(xa_air_v_has_attr_p(Attrs, "noinline"))) of
                                                true ->
                                                    case al_truthy(begin
                                                        Ca = xa_air_v_get_attr(Attrs, "cap"),
                                                        ((Ca =:= nil orelse Ca =:= []) orelse (al_str(al_cdr(Ca)) =:= "ffi"))
                                                    end) of
                                                        true ->
                                                            case (not al_truthy(xa_air_v_has_attr_p(Attrs, "caps"))) of
                                                                true ->
                                                                    case (not al_truthy(xa_air_v_has_attr_p(Attrs, "safepoint"))) of
                                                                        true ->
                                                                            case (not al_truthy(xa_air_v_has_fact_p(Facts, "unique"))) of
                                                                                true ->
                                                                                    case (not al_truthy(xa_air_opt_h_inline_dsts_unique_p(Dsts, Valtbl))) of
                                                                                        true ->
                                                                                            xa_air_opt_h_inline_data_ok_p(Args, DataKinds);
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

%% Checks whether an instruction is safe to clone during AIR-H inlining. In addition to `h.refine` (allowed
%% only in multi-block DAG callees), `call.rt` to a whitelisted leaf runtime and the canonical
%% `l.tc.load sandbox` / `l.i64.to.ptr` ops emitted inline by `xa-air-l-emit-ffi-scalar` are allowed so
%% small `!ffi` helpers whose body is just `(ffi-* ...)` + `(call.rt rt_ffi_*)` can be inlined under the
%% existing cap-subset, data-immutability, unique-ownership and attribute safety checks.
xa_air_opt_h_inline_inst_ok_p(Ins, Valtbl, DataKinds, AllowRefineP, CalleeName) ->
    Op = xa_air_inst_op(Ins),
    Opstr = al_str(Op),
    Info = xa_air_op_info(Op),
    case (Info =:= nil orelse Info =:= []) of
        true -> nil;
        false ->
            Flags = xa_air_v_op_flags(Info),
            Attrs = xa_air_inst_attrs(Ins),
            Facts = xa_air_inst_facts(Ins),
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            case (Opstr =:= "call.rt") of
                true -> xa_air_opt_h_inline_call_rt_ok_p(Ins, Valtbl, DataKinds, Args, Attrs, Facts, Dsts);
                false -> case ((Opstr =:= "call") orelse (Opstr =:= "call.u")) of
                    true -> xa_air_opt_h_inline_dir_call_ok_p(Opstr, CalleeName, Valtbl, DataKinds, Args, Attrs, Facts, Dsts);
                    false -> case al_truthy(xa_air_v_any_call_op_p(Opstr)) of
                        true -> nil;
                        false -> case (Opstr =:= "h.refine") of
                            true -> A0 = case (is_list(Args) andalso Args =/= []) of
                                true -> al_car(Args);
                                false -> nil
                            end,
                            Ty0 = case ((not (A0 =:= nil orelse A0 =:= [])) andalso (xa_air_v_op_tag(A0) =:= var)) of
                                true -> xa_air_v_op_type(A0, Valtbl);
                                false -> nil
                            end,
                            case al_truthy(AllowRefineP) of
                                true ->
                                    ((not (Ty0 =:= nil orelse Ty0 =:= [])) andalso
                                        (al_str(Ty0) =:= "val") andalso
                                        (not al_truthy(xa_air_v_has_fact_p(Facts, "unique"))) andalso
                                        (not al_truthy(xa_air_opt_h_inline_dsts_unique_p(Dsts, Valtbl))));
                                false -> nil
                            end;
                            false -> case ((Opstr =:= "h.catch.enter") orelse
                                (Opstr =:= "h.catch.exit") orelse
                                (Opstr =:= "h.arena.enter") orelse
                                (Opstr =:= "h.arena.exit") orelse
                                (Opstr =:= "h.clo.new") orelse
                                (Opstr =:= "h.case") orelse
                                (Opstr =:= "l.alloca") orelse
                                (Opstr =:= "l.clo.self") orelse
                                (Opstr =:= "l.sys") orelse
                                (Opstr =:= "l.tc.store")) of
                                true -> nil;
                                false -> case (Opstr =:= "l.tc.load") of
                                    true -> ((is_list(Args) andalso Args =/= []) andalso
                                        al_pairp(al_cdr(Args)) andalso
                                        al_null(al_cdr(al_cdr(Args))) andalso
                                        (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type') andalso
                                        (xa_air_v_op_arg1(al_car(Args)) =:= "i64") andalso
                                        (xa_air_v_op_tag(al_car(al_cdr(Args))) =:= 'imm-sym') andalso
                                        (xa_air_v_op_arg1(al_car(al_cdr(Args))) =:= "sandbox") andalso
                                        (not al_truthy(xa_air_v_has_fact_p(Facts, "unique"))) andalso
                                        (not al_truthy(xa_air_opt_h_inline_dsts_unique_p(Dsts, Valtbl))));
                                    false -> case (Opstr =:= "l.i64.to.ptr") of
                                        true -> Ca = xa_air_v_get_attr(Attrs, "cap"),
                                        ((not (Ca =:= nil orelse Ca =:= [])) andalso
                                            (al_str(al_cdr(Ca)) =:= "ffi") andalso
                                            (not al_truthy(xa_air_v_has_fact_p(Facts, "unique"))) andalso
                                            (not al_truthy(xa_air_opt_h_inline_dsts_unique_p(Dsts, Valtbl))));
                                        false -> case (not ((Flags band 1510) =:= 0)) of
                                            true -> nil;
                                            false -> case al_truthy(xa_air_v_is_consuming_p(Ins)) of
                                                true -> nil;
                                                false -> case al_truthy(xa_air_v_has_fact_p(Facts, "unique")) of
                                                    true -> nil;
                                                    false -> case al_truthy(xa_air_opt_h_inline_dsts_unique_p(Dsts, Valtbl)) of
                                                        true -> nil;
                                                        false -> case (not al_truthy(xa_air_opt_h_inline_data_ok_p(Args, DataKinds))) of
                                                            true -> nil;
                                                            false -> true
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

%% Verifies that every instruction in a candidate callee block passes AIR-H inline safety checks.
xa_air_opt_h_inline_insts_ok_p(Insts, I, N, Valtbl, DataKinds, AllowRefineP, CalleeName) ->
    case (I >= N) of
        true -> true;
        false -> case (not al_truthy(xa_air_opt_h_inline_inst_ok_p(al_at(Insts, I), Valtbl, DataKinds, AllowRefineP, CalleeName))) of
            true -> nil;
            false -> xa_air_opt_h_inline_insts_ok_p(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                DataKinds,
                AllowRefineP,
                CalleeName
            )
        end
    end.

%% Validates a candidate callee terminator: arity-matching ret, or jump/br/switch (and `trap` for a callee marked
%% `trap-ok` by `xa-air-opt-sroa-inl-kinds`) when multi-block inlining is enabled. Also accepts a direct `tailcall` /
%% `tailcall.u` to a non-self `imm-sym` target in multi-block (allow-ctrl-p) mode: `xa-air-opt-h-inline-clone-term-tc`
%% rewrites it into a `(call g ...)` plus a `(jump post-bname ...)` so fast-path / cold-slow-path helpers inline.
xa_air_opt_h_inline_term_ok_p(Term, Nrets, DataKinds, AllowCtrlP, CalleeName) ->
    case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false ->
            Opstr = al_str(xa_air_term_op(Term)),
            Targs = xa_air_term_args(Term),
            Tattrs = xa_air_term_attrs(Term),
            case al_truthy(xa_air_opt_h_inline_data_ok_p(Targs, DataKinds)) of
                true ->
                    case (Opstr =:= "ret") of
                        true -> (xa_list_len(Targs) =:= Nrets);
                        false -> case (al_truthy(AllowCtrlP) andalso
                            ((Opstr =:= "jump") orelse
                                (Opstr =:= "br") orelse
                                (Opstr =:= "switch") orelse
                                ((Opstr =:= "trap") andalso al_truthy(maps:get('trap-ok', DataKinds, nil))))) of
                            true -> true;
                            false -> case (al_truthy(AllowCtrlP) andalso ((Opstr =:= "tailcall") orelse (Opstr =:= "tailcall.u"))) of
                                true -> case (is_list(Targs) andalso Targs =/= []) of
                                    true ->
                                        case (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym') of
                                            true ->
                                                case (not (al_str(xa_air_v_op_arg1(al_car(Targs))) =:= CalleeName)) of
                                                    true ->
                                                        case (not al_truthy(xa_air_v_has_attr_p(Tattrs, "ret-guard"))) of
                                                            true ->
                                                                case (not al_truthy(xa_air_v_has_attr_p(Tattrs, "handler"))) of
                                                                    true ->
                                                                        case (not al_truthy(xa_air_v_has_attr_p(Tattrs, "noinline"))) of
                                                                            true ->
                                                                                case al_truthy(begin
                                                                                    Ca = xa_air_v_get_attr(Tattrs, "cap"),
                                                                                    ((Ca =:= nil orelse Ca =:= []) orelse (al_str(al_cdr(Ca)) =:= "ffi"))
                                                                                end) of
                                                                                    true ->
                                                                                        ((not al_truthy(xa_air_v_has_attr_p(Tattrs, "caps"))) andalso
                                                                                            (not al_truthy(xa_air_v_has_attr_p(Tattrs, "safepoint"))) andalso
                                                                                            (not al_truthy(xa_air_v_has_attr_p(Tattrs, "unique"))));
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
            end
    end.

%% Verifies that every 'blk-ref and 'sw-arm target in a candidate terminator resolves in the callee's blkidx.
xa_air_opt_h_inline_term_refs_valid_p(Ops, Blkidx) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false ->
            Op = al_car(Ops),
            Tag = xa_air_v_op_tag(Op),
            case (Tag =:= 'blk-ref') of
                true -> case al_null(maps:get(xa_air_v_op_arg1(Op), Blkidx, nil)) of
                    true -> nil;
                    false -> xa_air_opt_h_inline_term_refs_valid_p(al_cdr(Ops), Blkidx)
                end;
                false -> case (Tag =:= 'sw-arm') of
                    true -> Bref = xa_air_v_op_arg2(Op),
                    case ((not (xa_air_v_op_tag(Bref) =:= 'blk-ref')) orelse
                        al_null(maps:get(xa_air_v_op_arg1(Bref), Blkidx, nil))) of
                        true -> nil;
                        false -> xa_air_opt_h_inline_term_refs_valid_p(al_cdr(Ops), Blkidx)
                    end;
                    false -> xa_air_opt_h_inline_term_refs_valid_p(al_cdr(Ops), Blkidx)
                end
            end
    end.

%% Checks whether block 0 has any incoming CFG edge, which disqualifies entry-block splicing during multi-block inlining.
xa_air_opt_h_inline_entry_has_pred_p(Blocks, B, Nb, Blkidx) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Succs = xa_air_opt_blk_succs(al_at(Blocks, B), Blkidx),
            case al_truthy(xa_air_opt_list_has_eq_p(Succs, 0)) of
                true -> true;
                false -> xa_air_opt_h_inline_entry_has_pred_p(Blocks, al_wrap((B + 1)), Nb, Blkidx)
            end
    end.

%% Iterative three-color DFS (gray=1, black=2) detecting back-edges from one starting block in a callee CFG.
xa_air_opt_h_inline_dfs_acyclic(Stk, Color, Blocks, Blkidx) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(true, Color);
        false ->
            Top = al_car(Stk),
            B = al_car(Top),
            Rem = al_cdr(Top),
            case (Rem =:= nil orelse Rem =:= []) of
                true -> xa_air_opt_h_inline_dfs_acyclic(al_cdr(Stk), al_put(Color, B, 2), Blocks, Blkidx);
                false ->
                    S = al_car(Rem),
                    Nstk = al_cons(al_cons(B, al_cdr(Rem)), al_cdr(Stk)),
                    Sc = maps:get(S, Color, nil),
                    case ((not (Sc =:= nil orelse Sc =:= [])) andalso (Sc =:= 1)) of
                        true -> al_cons(nil, Color);
                        false -> case ((not (Sc =:= nil orelse Sc =:= [])) andalso (Sc =:= 2)) of
                            true -> xa_air_opt_h_inline_dfs_acyclic(Nstk, Color, Blocks, Blkidx);
                            false -> Ss = xa_air_opt_blk_succs(al_at(Blocks, S), Blkidx),
                            xa_air_opt_h_inline_dfs_acyclic(al_cons(al_cons(S, Ss), Nstk), al_put(Color, S, 1), Blocks, Blkidx)
                        end
                    end
            end
    end.

%% Runs three-color cycle detection across all blocks of a callee to prove its CFG is a DAG.
xa_air_opt_h_inline_acyclic_all_p(B, Nb, Color, Blocks, Blkidx) ->
    case (B >= Nb) of
        true -> true;
        false -> case (not al_null(maps:get(B, Color, nil))) of
            true -> xa_air_opt_h_inline_acyclic_all_p(al_wrap((B + 1)), Nb, Color, Blocks, Blkidx);
            false -> Ss = xa_air_opt_blk_succs(al_at(Blocks, B), Blkidx),
            Dr = xa_air_opt_h_inline_dfs_acyclic([al_cons(B, Ss)], al_put(Color, B, 1), Blocks, Blkidx),
            case al_null(al_car(Dr)) of
                true -> nil;
                false -> xa_air_opt_h_inline_acyclic_all_p(al_wrap((B + 1)), Nb, al_cdr(Dr), Blocks, Blkidx)
            end
        end
    end.

%% Proves a multi-block callee is acyclic and has an entry block with no predecessors before splicing.
xa_air_opt_h_inline_acyclic_p(Blocks, Blkidx) ->
    Nb = al_len(Blocks),
    case (not al_truthy(xa_air_opt_h_inline_entry_has_pred_p(Blocks, 0, Nb, Blkidx))) of
        true ->
            xa_air_opt_h_inline_acyclic_all_p(0, Nb, #{}, Blocks, Blkidx);
        false -> nil
    end.

%% Validates the instruction budget (`max-insts` whole-callee cap), presence of at least one return, and clone
%% safety of a DAG candidate. Multiple `ret` blocks are allowed: `xa-air-opt-h-inline-clone-term` converts each
%% into a jump passing all return values to the caller's split continuation block.
xa_air_opt_h_inline_multi_blks_ok_p(Blocks, B, Nb, Nrets, Valtbl, Blkidx, DataKinds, TotInsts, RetCount, MaxInsts, CalleeName) ->
    case (B >= Nb) of
        true -> (RetCount >= 1);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Ni = al_len(Insts),
            Ntot = al_wrap((TotInsts + Ni)),
            Term = xa_air_blk_term(Blk),
            Nret = case (al_str(xa_air_term_op(Term)) =:= "ret") of
                true -> al_wrap((RetCount + 1));
                false -> RetCount
            end,
            case ((al_wrap((Ntot + Nb)) =< MaxInsts) andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) andalso
                al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(Blk), Valtbl)) andalso
                al_truthy(xa_air_opt_h_inline_insts_ok_p(Insts, 0, Ni, Valtbl, DataKinds, true, CalleeName)) andalso
                al_truthy(xa_air_opt_h_inline_term_ok_p(Term, Nrets, DataKinds, true, CalleeName)) andalso
                al_truthy(xa_air_opt_h_inline_term_refs_valid_p(xa_air_term_args(Term), Blkidx))) of
                true ->
                    xa_air_opt_h_inline_multi_blks_ok_p(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Nrets,
                        Valtbl,
                        Blkidx,
                        DataKinds,
                        Ntot,
                        Nret,
                        MaxInsts,
                        CalleeName
                    );
                false -> nil
            end
    end.

%% True when `insts[i..n)` has no heavy generic BigInt/box op (`h.div`, `h.mod`, `h.f64.box`).
% local
% -spec xa_air_opt_h_mv_no_heavy_insts_p(any(), integer(), integer()) -> boolean().
xa_air_opt_h_mv_no_heavy_insts_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Op = al_str(xa_air_inst_op(al_at(Insts, I))),
            case ((Op =:= "h.div") orelse (Op =:= "h.mod") orelse (Op =:= "h.f64.box")) of
                true -> nil;
                false -> xa_air_opt_h_mv_no_heavy_insts_p(Insts, al_wrap((I + 1)), N)
            end
    end.

%% True when `blocks[b..nb)` has no heavy generic BigInt/box op (admits >12-block pure multi-value DAGs).
% local
% -spec xa_air_opt_h_mv_no_heavy_p(any(), integer(), integer()) -> boolean().
xa_air_opt_h_mv_no_heavy_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Is = xa_air_blk_insts(al_at(Blocks, B)),
            case al_truthy(xa_air_opt_h_mv_no_heavy_insts_p(Is, 0, al_len(Is))) of
                true ->
                    xa_air_opt_h_mv_no_heavy_p(Blocks, al_wrap((B + 1)), Nb);
                false -> nil
            end
    end.

%% Classifies a small leaf or bounded acyclic decision tree for inlining under the caller's growth budget. Pure
%% (`caps == 0`) fast multi-value (`2..4` returns) DAGs get `<= 96` insts / `<= 28` blocks (other pure MV: `64` / `12`;
%% impure MV: `160` / `28`), keeping `--opt-size`, `--wasm-compact`, and code size tightly bounded.
xa_air_opt_h_inline_callee_ok_p(Fn, DataKinds) ->
    case al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(Fn)) of
        true -> nil;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            Valtbl = xa_air_fn_valtbl(Fn),
            Nrets = xa_list_len(xa_air_fn_rets(Fn)),
            PureP = (xa_air_fn_caps(Fn) =:= 0),
            CompactP = xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "wasm-compact"),
            SizeP = case CompactP of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "opt-size")
            end,
            MvFast = case al_truthy(PureP) of
                true ->
                    case (Nrets > 1) of true -> xa_air_opt_h_mv_no_heavy_p(Blocks, 0, Nb); false -> nil end;
                false -> nil
            end,
            MaxInsts = case al_truthy(CompactP) of
                true -> 10;
                false -> case al_truthy(SizeP) of
                    true -> 12;
                    false -> case al_truthy(PureP) of
                        true -> case (Nrets > 1) of
                            true ->
                                case al_truthy(MvFast) of
                                    true -> 96;
                                    false -> 64
                                end;
                            false -> 720
                        end;
                        false -> case (Nrets > 1) of
                            true -> 160;
                            false -> 180
                        end
                    end
                end
            end,
            DkFn = begin
                D0 = xa_air_opt_sroa_inl_kinds(Fn, DataKinds),
                case (Nrets > 1) of
                    true -> al_put(D0, 'mv-rt', true);
                    false -> D0
                end
            end,
            case (Nb =:= 1) of
                true -> Blk0 = al_at(Blocks, 0),
                Insts = xa_air_blk_insts(Blk0),
                Term = xa_air_blk_term(Blk0),
                case (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk0), "handler"))) of
                    true ->
                        case (al_len(Insts) =< case al_truthy(CompactP) of
                            true -> 10;
                            false -> case al_truthy(SizeP) of
                                true -> 12;
                                false -> case al_truthy(PureP) of
                                    true -> 120;
                                    false -> 40
                                end
                            end
                        end) of
                            true ->
                                case al_truthy(xa_air_opt_h_inline_term_ok_p(Term, Nrets, DkFn, nil, xa_air_fn_name(Fn))) of
                                    true ->
                                        case (xa_list_len(xa_air_blk_params(Blk0)) =:= xa_list_len(xa_air_fn_params(Fn))) of
                                            true ->
                                                case al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_fn_params(Fn), Valtbl)) of
                                                    true ->
                                                        xa_air_opt_h_inline_insts_ok_p(Insts, 0, al_len(Insts), Valtbl, DkFn, nil, xa_air_fn_name(Fn));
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
                false -> case ((not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "opt-size"))) andalso
                    (Nb >= 2) andalso
                    (Nrets =< 4) andalso
                    al_truthy(case al_truthy(CompactP) of
                        true -> (Nb =< 3);
                        false -> case al_truthy(PureP) of
                            true -> (Nb =< case (Nrets > 1) of
                        true ->
                            case al_truthy(MvFast) of
                                true -> 28;
                                false -> 12
                            end;
                        false -> 360
                    end);
                            false -> (Nb =< case (Nrets > 1) of
                        true -> 28;
                        false -> 36
                    end)
                        end
                    end)) of
                    true -> Blk0_1 = al_at(Blocks, 0),
                    Blkidx = xa_air_fn_blkidx(Fn),
                    case (xa_list_len(xa_air_blk_params(Blk0_1)) =:= xa_list_len(xa_air_fn_params(Fn))) of
                        true ->
                            case al_truthy(xa_air_opt_h_inline_multi_blks_ok_p(
                                Blocks,
                                0,
                                Nb,
                                Nrets,
                                Valtbl,
                                Blkidx,
                                DkFn,
                                0,
                                0,
                                MaxInsts,
                                xa_air_fn_name(Fn)
                            )) of
                                true ->
                                    xa_air_opt_h_inline_acyclic_p(Blocks, Blkidx);
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> nil
                end
            end
    end.

%% Indexes each module function name to its declared AIR return-type list.
% local
xa_air_opt_h_inline_build_rets_map(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            xa_air_opt_h_inline_build_rets_map(al_cdr(Fns), al_put(Acc, xa_air_fn_name(Fn), xa_air_fn_rets(Fn)))
    end.

%% True when every `tailcall` / `tailcall.u` terminator in `blocks` targets a known function whose return
%% signature exactly matches `fn-rets` (required because rewriting `tailcall g` to non-tail `(call g ...)`
%% enforces exact call return-arity match, unlike shorter-returning `val` tailcalls).
% local
xa_air_opt_h_inline_tc_rets_match_p(Blocks, B, Nb, FnRets, RetsMap) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Term = xa_air_blk_term(al_at(Blocks, B)),
            case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false ->
                    Opstr = al_str(xa_air_term_op(Term)),
                    Targs = xa_air_term_args(Term),
                    case ((Opstr =:= "tailcall") orelse (Opstr =:= "tailcall.u")) of
                        true ->
                            Tgt = case ((is_list(Targs) andalso Targs =/= []) andalso (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym')) of
                                true -> al_str(xa_air_v_op_arg1(al_car(Targs)));
                                false -> nil
                            end,
                            case ((not (Tgt =:= nil orelse Tgt =:= [])) andalso
                                maps:is_key(Tgt, RetsMap) andalso
                                (maps:get(Tgt, RetsMap, nil) =:= FnRets)) of
                                true -> xa_air_opt_h_inline_tc_rets_match_p(Blocks, al_wrap((B + 1)), Nb, FnRets, RetsMap);
                                false -> nil
                            end;
                        false -> xa_air_opt_h_inline_tc_rets_match_p(Blocks, al_wrap((B + 1)), Nb, FnRets, RetsMap)
                    end
            end
    end.

%% Accumulates inline-eligible module callees whose tailcalls match their own return signature.
xa_air_opt_h_inline_build_cands_loop(Fns, DataKinds, RetsMap, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            Blks = xa_air_fn_blocks(Fn),
            Ok = case al_truthy(xa_air_opt_h_inline_callee_ok_p(Fn, DataKinds)) of
                true ->
                    xa_air_opt_h_inline_tc_rets_match_p(Blks, 0, al_len(Blks), xa_air_fn_rets(Fn), RetsMap);
                false -> nil
            end,
            Nacc = case al_truthy(Ok) of
                true -> al_put(Acc, xa_air_fn_name(Fn), Fn);
                false -> Acc
            end,
            xa_air_opt_h_inline_build_cands_loop(al_cdr(Fns), DataKinds, RetsMap, Nacc)
    end.

%% Collects all module functions passing xa-air-opt-h-inline-callee-ok-p and tailcall return parity into a callee map.
xa_air_opt_h_inline_build_cands(Fns, DataKinds, Acc) ->
    xa_air_opt_h_inline_build_cands_loop(
        Fns,
        DataKinds,
        xa_air_opt_h_inline_build_rets_map(Fns, #{}),
        Acc
    ).

%% Verifies that call-site argument count and SSA types exactly match the callee's entry parameters.
xa_air_opt_h_inline_args_match_p(Cargs, Cparams, Valtbl) ->
    case ((Cargs =:= nil orelse Cargs =:= []) andalso (Cparams =:= nil orelse Cparams =:= [])) of
        true -> true;
        false -> case ((Cargs =:= nil orelse Cargs =:= []) orelse (Cparams =:= nil orelse Cparams =:= [])) of
            true -> nil;
            false -> Aty = xa_air_v_op_type(al_car(Cargs), Valtbl),
            Pty = xa_air_v_param_type(al_car(Cparams)),
            case ((not (Aty =:= nil orelse Aty =:= [])) andalso al_truthy(xa_air_type_eq_p(Aty, Pty))) of
                true -> xa_air_opt_h_inline_args_match_p(al_cdr(Cargs), al_cdr(Cparams), Valtbl);
                false -> nil
            end
        end
    end.

%% Verifies that call-site destination count and SSA types exactly match the callee's return signature.
xa_air_opt_h_inline_dsts_match_p(Dsts, Frets) ->
    case ((Dsts =:= nil orelse Dsts =:= []) andalso (Frets =:= nil orelse Frets =:= [])) of
        true -> true;
        false -> case ((Dsts =:= nil orelse Dsts =:= []) orelse (Frets =:= nil orelse Frets =:= [])) of
            true -> nil;
            false -> case al_truthy(xa_air_type_eq_p(xa_air_v_dst_type(al_car(Dsts)), al_car(Frets))) of
                true -> xa_air_opt_h_inline_dsts_match_p(al_cdr(Dsts), al_cdr(Frets));
                false -> nil
            end
        end
    end.

%% Substitutes a cloned callee 'var operand through the inliner's fresh-name/argument map.
xa_air_opt_h_inline_subst_op(Opnd, Subst) ->
    case ((is_list(Opnd) andalso Opnd =/= []) andalso (al_car(Opnd) =:= var)) of
        true ->
            Rep = maps:get(al_nth(1, Opnd), Subst, nil),
            case (Rep =:= nil orelse Rep =:= []) of
                true -> Opnd;
                false -> Rep
            end;
        false -> Opnd
    end.

%% Applies the inliner's variable-renaming map across a list of cloned callee operands.
xa_air_opt_h_inline_subst_ops(Ops, Subst, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_h_inline_subst_ops(
                al_cdr(Ops),
                Subst,
                al_cons(xa_air_opt_h_inline_subst_op(al_car(Ops), Subst), Acc)
            )
    end.

%% Rewrites variable names inside ("len-of" v) facts on cloned instructions, dropping the fact if replaced by a non-var.
xa_air_opt_h_inline_rename_fact(F, Subst) ->
    case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= "len-of") andalso al_pairp(al_cdr(F))) of
        true ->
            Rep = xa_air_opt_h_inline_subst_op([var, al_nth(1, F)], Subst),
            case (xa_air_v_op_tag(Rep) =:= var) of
                true -> ["len-of", xa_air_v_op_arg1(Rep)];
                false -> nil
            end;
        false -> F
    end.

%% Renames all variable-bearing facts on a cloned callee instruction.
xa_air_opt_h_inline_rename_facts(Facts, Subst, Acc) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nf = xa_air_opt_h_inline_rename_fact(al_car(Facts), Subst),
            xa_air_opt_h_inline_rename_facts(
                al_cdr(Facts),
                Subst,
                case (Nf =:= nil orelse Nf =:= []) of
                    true -> Acc;
                    false -> al_cons(Nf, Acc)
                end
            )
    end.

%% Binds callee parameters to call-site args, materializing h.const temps for non-var val args to keep 'var invariants.
xa_air_opt_h_inline_bind_params(Cparams, Cargs, Src, UsedNames, CurVt, Cnt, InlSubst, Acc, Emitted) ->
    case (Cparams =:= nil orelse Cparams =:= []) of
        true -> [UsedNames, CurVt, Cnt, InlSubst, Acc, Emitted];
        false ->
            P = al_car(Cparams),
            Pname = xa_air_v_param_name(P),
            Pty = xa_air_v_param_type(P),
            Carg = al_car(Cargs),
            case (xa_air_v_op_tag(Carg) =:= var) of
                true -> xa_air_opt_h_inline_bind_params(
                    al_cdr(Cparams),
                    al_cdr(Cargs),
                    Src,
                    UsedNames,
                    CurVt,
                    Cnt,
                    al_put(InlSubst, Pname, Carg),
                    Acc,
                    Emitted
                );
                false -> case (al_str(Pty) =:= "val") of
                    true -> Fr = xa_air_opt_fresh_var((Pname ++ "_i"), Cnt, UsedNames),
                    Tname = al_car(Fr),
                    Pf = xa_air_opt_h_def_proven_fact("h.const", [Carg]),
                    Nfacts = case (Pf =:= nil orelse Pf =:= []) of
                        true -> nil;
                        false -> [Pf]
                    end,
                    Cins = xa_air_mk_inst([[Tname, "val"]], "h.const", [Carg], Nfacts, Src, nil),
                    xa_air_opt_h_inline_bind_params(
                        al_cdr(Cparams),
                        al_cdr(Cargs),
                        Src,
                        al_put(UsedNames, Tname, true),
                        al_put(CurVt, Tname, [-1, "val", Nfacts, -1, -1, "h.const"]),
                        al_cdr(Fr),
                        al_put(InlSubst, Pname, [var, Tname]),
                        al_cons(Cins, Acc),
                        al_wrap((Emitted + 1))
                    );
                    false -> xa_air_opt_h_inline_bind_params(
                        al_cdr(Cparams),
                        al_cdr(Cargs),
                        Src,
                        UsedNames,
                        CurVt,
                        Cnt,
                        al_put(InlSubst, Pname, Carg),
                        Acc,
                        Emitted
                    )
                end
            end
    end.

%% Allocates caller-unique SSA names for a cloned instruction's destinations and records them in inl-subst and valtbl.
xa_air_opt_h_inline_rename_dsts(Cdsts, InstFacts, Op, UsedNames, CurVt, Cnt, InlSubst, Acc) ->
    case (Cdsts =:= nil orelse Cdsts =:= []) of
        true -> [lists:reverse(Acc), UsedNames, CurVt, Cnt, InlSubst];
        false ->
            D = al_car(Cdsts),
            Dname = xa_air_v_dst_name(D),
            Dty = xa_air_v_dst_type(D),
            Fr = xa_air_opt_fresh_var((Dname ++ "_i"), Cnt, UsedNames),
            Ndname = al_car(Fr),
            Ncnt = al_cdr(Fr),
            Nused = al_put(UsedNames, Ndname, true),
            NcurVt = al_put(CurVt, Ndname, [-1, Dty, InstFacts, -1, -1, Op]),
            Nsubst = al_put(InlSubst, Dname, [var, Ndname]),
            xa_air_opt_h_inline_rename_dsts(
                al_cdr(Cdsts),
                InstFacts,
                Op,
                Nused,
                NcurVt,
                Ncnt,
                Nsubst,
                al_cons([Ndname, Dty], Acc)
            )
    end.

%% Clones a callee block's instructions into the caller with fresh destinations, substituted args, renamed facts, and source spans.
xa_air_opt_h_inline_clone_insts(Cinsts, I, N, CallSrc, UsedNames, CurVt, Cnt, InlSubst, Acc) ->
    case (I >= N) of
        true -> [UsedNames, CurVt, Cnt, InlSubst, Acc];
        false ->
            Cins = al_at(Cinsts, I),
            Op = xa_air_inst_op(Cins),
            Cfacts = xa_air_inst_facts(Cins),
            Nargs = xa_air_opt_h_inline_subst_ops(xa_air_inst_args(Cins), InlSubst, nil),
            Dr = xa_air_opt_h_inline_rename_dsts(
                xa_air_inst_dsts(Cins),
                Cfacts,
                Op,
                UsedNames,
                CurVt,
                Cnt,
                InlSubst,
                nil
            ),
            Ndsts = al_nth(0, Dr),
            U1 = al_nth(1, Dr),
            Vt1 = al_nth(2, Dr),
            Cnt1 = al_nth(3, Dr),
            Sub1 = al_nth(4, Dr),
            Nfacts = xa_air_opt_h_inline_rename_facts(Cfacts, Sub1, nil),
            Csrc = xa_dws_inl_merge(xa_air_inst_src(Cins), CallSrc),
            Nins = xa_air_mk_inst(Ndsts, Op, Nargs, Nfacts, Csrc, xa_air_inst_attrs(Cins)),
            xa_air_opt_h_inline_clone_insts(
                Cinsts,
                al_wrap((I + 1)),
                N,
                CallSrc,
                U1,
                Vt1,
                Cnt1,
                Sub1,
                al_cons(Nins, Acc)
            )
    end.

%% Wires single-block callee return values to call destinations via ret-subst (for vars) or materialized const ops (for immediates).
xa_air_opt_h_inline_bind_rets(Dsts, Srets, Src, RetSubst, Acc, Emitted) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> [RetSubst, Acc, Emitted];
        false ->
            D = al_car(Dsts),
            Dname = xa_air_v_dst_name(D),
            Dty = xa_air_v_dst_type(D),
            R = al_car(Srets),
            case (xa_air_v_op_tag(R) =:= var) of
                true -> xa_air_opt_h_inline_bind_rets(
                    al_cdr(Dsts),
                    al_cdr(Srets),
                    Src,
                    al_put(RetSubst, Dname, R),
                    Acc,
                    Emitted
                );
                false -> case (al_str(Dty) =:= "val") of
                    true -> Pf = xa_air_opt_h_def_proven_fact("h.const", [R]),
                    Nfacts = case (Pf =:= nil orelse Pf =:= []) of
                        true -> nil;
                        false -> [Pf]
                    end,
                    Cins = xa_air_mk_inst([D], "h.const", [R], Nfacts, Src, nil),
                    xa_air_opt_h_inline_bind_rets(
                        al_cdr(Dsts),
                        al_cdr(Srets),
                        Src,
                        RetSubst,
                        al_cons(Cins, Acc),
                        al_wrap((Emitted + 1))
                    );
                    false -> case ((al_str(Dty) =:= "i64") andalso (xa_air_v_op_tag(R) =:= 'imm-i')) of
                        true -> Cins_1 = xa_air_mk_inst([D], "l.add", [R, ['imm-i', 0]], nil, Src, nil),
                        xa_air_opt_h_inline_bind_rets(
                            al_cdr(Dsts),
                            al_cdr(Srets),
                            Src,
                            RetSubst,
                            al_cons(Cins_1, Acc),
                            al_wrap((Emitted + 1))
                        );
                        false -> xa_air_opt_h_inline_bind_rets(
                            al_cdr(Dsts),
                            al_cdr(Srets),
                            Src,
                            al_put(RetSubst, Dname, R),
                            Acc,
                            Emitted
                        )
                    end
                end
            end
    end.

%% Sums instruction counts across a callee's blocks to enforce the per-caller 200-inst inlining budget.
xa_air_opt_h_inline_count_insts_blks(Blocks, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            xa_air_opt_h_inline_count_insts_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                al_wrap((Acc + al_len(xa_air_blk_insts(al_at(Blocks, B)))))
            )
    end.

%% Seeds the caller's used-block-name set so cloned callee blocks and split continuations never collide.
xa_air_opt_h_inline_seed_bnames(Blocks, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            xa_air_opt_h_inline_seed_bnames(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                al_put(Acc, xa_air_blk_name(al_at(Blocks, B)), true)
            )
    end.

%% Allocates fresh caller-unique block names for every block of a multi-block callee.
xa_air_opt_h_inline_alloc_bnames(Blocks, B, Nb, UsedBnames, BCnt, BnameMap) ->
    case (B >= Nb) of
        true -> [UsedBnames, BCnt, BnameMap];
        false ->
            OldBn = xa_air_blk_name(al_at(Blocks, B)),
            Fr = xa_air_opt_fresh_var((OldBn ++ "_ib"), BCnt, UsedBnames),
            NewBn = al_car(Fr),
            Ncnt = al_cdr(Fr),
            xa_air_opt_h_inline_alloc_bnames(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                al_put(UsedBnames, NewBn, true),
                Ncnt,
                al_put(BnameMap, OldBn, NewBn)
            )
    end.

%% Allocates fresh SSA names for a cloned non-entry callee block's parameters and updates inl-subst and valtbl.
xa_air_opt_h_inline_rename_bparams(Bparams, UsedNames, CurVt, Cnt, InlSubst, Acc) ->
    case (Bparams =:= nil orelse Bparams =:= []) of
        true -> [lists:reverse(Acc), UsedNames, CurVt, Cnt, InlSubst];
        false ->
            P = al_car(Bparams),
            Pname = xa_air_v_param_name(P),
            Pty = xa_air_v_param_type(P),
            Pfacts = xa_air_v_param_facts(P),
            Fr = xa_air_opt_fresh_var((Pname ++ "_i"), Cnt, UsedNames),
            Npname = al_car(Fr),
            Ncnt = al_cdr(Fr),
            Nused = al_put(UsedNames, Npname, true),
            NcurVt = al_put(CurVt, Npname, [-1, Pty, Pfacts, -1, -1, "param"]),
            Nsubst = al_put(InlSubst, Pname, [var, Npname]),
            xa_air_opt_h_inline_rename_bparams(
                al_cdr(Bparams),
                Nused,
                NcurVt,
                Ncnt,
                Nsubst,
                al_cons([Npname, Pty, Pfacts], Acc)
            )
    end.

%% Remaps a cloned 'blk-ref target label through bname-map and substitutes its block-argument operands.
xa_air_opt_h_inline_rewrite_blk_ref(Opnd, InlSubst, BnameMap) ->
    OldBn = al_nth(1, Opnd),
    NewBn = maps:get(OldBn, BnameMap, nil),
    [
        'blk-ref',
        case (NewBn =:= nil orelse NewBn =:= []) of
            true -> OldBn;
            false -> NewBn
        end,
        xa_air_opt_h_inline_subst_ops(al_nth(2, Opnd), InlSubst, nil)
    ].

%% Rewrites a single terminator operand ('var, 'blk-ref, or 'sw-arm) for a cloned callee block.
xa_air_opt_h_inline_rewrite_term_op(Opnd, InlSubst, BnameMap) ->
    case (not (is_list(Opnd) andalso Opnd =/= [])) of
        true -> Opnd;
        false ->
            Tag = al_car(Opnd),
            case (Tag =:= var) of
                true -> xa_air_opt_h_inline_subst_op(Opnd, InlSubst);
                false -> case (Tag =:= 'blk-ref') of
                    true -> xa_air_opt_h_inline_rewrite_blk_ref(Opnd, InlSubst, BnameMap);
                    false -> case (Tag =:= 'sw-arm') of
                        true -> Tgt = al_nth(2, Opnd),
                        [
                            'sw-arm',
                            al_nth(1, Opnd),
                            case ((is_list(Tgt) andalso Tgt =/= []) andalso (al_car(Tgt) =:= 'blk-ref')) of
                                true -> xa_air_opt_h_inline_rewrite_blk_ref(Tgt, InlSubst, BnameMap);
                                false -> Tgt
                            end
                        ];
                        false -> Opnd
                    end
                end
            end
    end.

%% Rewrites all operands of a cloned callee block's non-return terminator.
xa_air_opt_h_inline_rewrite_term_ops(Ops, InlSubst, BnameMap, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_h_inline_rewrite_term_ops(
                al_cdr(Ops),
                InlSubst,
                BnameMap,
                al_cons(xa_air_opt_h_inline_rewrite_term_op(al_car(Ops), InlSubst, BnameMap), Acc)
            )
    end.

%% Clones a multi-block callee terminator, lowering ret into a jump to the caller's split continuation block.
xa_air_opt_h_inline_clone_term(Term, PostBname, CallSrc, InlSubst, BnameMap) ->
    Opstr = al_str(xa_air_term_op(Term)),
    Targs = xa_air_term_args(Term),
    Tsrc = xa_dws_inl_merge(xa_air_term_src(Term), CallSrc),
    case (Opstr =:= "ret") of
        true ->
            Srets = xa_air_opt_h_inline_subst_ops(Targs, InlSubst, nil),
            xa_air_mk_term("jump", [['blk-ref', PostBname, Srets]], Tsrc, nil);
        false ->
            xa_air_mk_term(
                xa_air_term_op(Term),
                xa_air_opt_h_inline_rewrite_term_ops(Targs, InlSubst, BnameMap, nil),
                Tsrc,
                xa_air_term_attrs(Term)
            )
    end.

%% Allocates fresh caller-unique SSA dsts (names `_tc_r0`..`_tc_r{k-1}`) of types `frets` for a tailcall rewrite,
%% registering each in `cur-vt`. Returns (list dsts var-ops used-names cur-vt cnt) with var-ops as the `(var name)`
%% operand list the follow-on `jump` will carry as continuation-block arguments.
xa_air_opt_h_inline_tc_fresh_dsts(Frets, I, N, UsedNames, CurVt, Cnt, DstsAcc, VarsAcc) ->
    case (I >= N) of
        true -> [lists:reverse(DstsAcc), lists:reverse(VarsAcc), UsedNames, CurVt, Cnt];
        false ->
            Ty = al_car(Frets),
            Fr = xa_air_opt_fresh_var("_tc_r", Cnt, UsedNames),
            Nm = al_car(Fr),
            Ncnt = al_cdr(Fr),
            xa_air_opt_h_inline_tc_fresh_dsts(
                al_cdr(Frets),
                al_wrap((I + 1)),
                N,
                al_put(UsedNames, Nm, true),
                al_put(CurVt, Nm, [-1, Ty, nil, -1, -1, "call"]),
                Ncnt,
                al_cons([Nm, Ty], DstsAcc),
                al_cons([var, Nm], VarsAcc)
            )
    end.

%% Tailcall-aware variant of `xa-air-opt-h-inline-clone-term` used by `xa-air-opt-h-inline-clone-blks-rpo-tc`.
%% Lowers `ret` into a jump to the caller's split continuation block, and lowers a non-self direct `tailcall` /
%% `tailcall.u` (as pre-validated by `xa-air-opt-h-inline-term-ok-p`) into a `(call g ...)` + `(jump post-bname ...)`
%% pair so fast-path / cold-slow-path helpers inline end-to-end. Returns (list new-term extra-insts used cur-vt cnt);
%% extra-insts is nil for non-tailcall terminators.
xa_air_opt_h_inline_clone_term_tc(Term, PostBname, CallSrc, InlSubst, BnameMap, Frets, MvExactP, UsedNames, CurVt, Cnt) ->
    Opstr = al_str(xa_air_term_op(Term)),
    Targs = xa_air_term_args(Term),
    Tsrc = xa_dws_inl_merge(xa_air_term_src(Term), CallSrc),
    case (Opstr =:= "ret") of
        true -> Srets = xa_air_opt_h_inline_subst_ops(Targs, InlSubst, nil),
        [xa_air_mk_term("jump", [['blk-ref', PostBname, Srets]], Tsrc, nil), nil, UsedNames, CurVt, Cnt];
        false -> case ((Opstr =:= "tailcall") orelse (Opstr =:= "tailcall.u")) of
            true -> Nargs = xa_air_opt_h_inline_subst_ops(Targs, InlSubst, nil),
            Tattrs0 = xa_air_term_attrs(Term),
            Nrets = xa_list_len(Frets),
            Tattrs = case (al_truthy(MvExactP) andalso
                (Nrets >= 2) andalso
                al_null(xa_air_v_get_attr(Tattrs0, "mv-exact")) andalso
                (not al_truthy(xa_air_v_has_attr_p(Tattrs0, "ret-guard")))) of
                true -> al_cons(["mv-exact", true], Tattrs0);
                false -> Tattrs0
            end,
            Fr = xa_air_opt_h_inline_tc_fresh_dsts(Frets, 0, Nrets, UsedNames, CurVt, Cnt, nil, nil),
            Ndsts = al_nth(0, Fr),
            Nvars = al_nth(1, Fr),
            U1 = al_nth(2, Fr),
            Vt1 = al_nth(3, Fr),
            Cnt1 = al_nth(4, Fr),
            CallOp = case (Opstr =:= "tailcall.u") of
                true -> "call.u";
                false -> "call"
            end,
            CallIns = xa_air_mk_inst(Ndsts, CallOp, Nargs, nil, Tsrc, Tattrs),
            JumpTerm = xa_air_mk_term("jump", [['blk-ref', PostBname, Nvars]], Tsrc, nil),
            [JumpTerm, [CallIns], U1, Vt1, Cnt1];
            false -> [
                xa_air_mk_term(
                    xa_air_term_op(Term),
                    xa_air_opt_h_inline_rewrite_term_ops(Targs, InlSubst, BnameMap, nil),
                    Tsrc,
                    xa_air_term_attrs(Term)
                ),
                nil,
                UsedNames,
                CurVt,
                Cnt
            ]
        end
    end.

%% Clones a multi-block callee's blocks in RPO order into extra-blks-m so value renamings dominate all cloned uses.
xa_air_opt_h_inline_clone_blks_rpo(Crpo, Cblocks, BnameMap, PostBname, CallSrc, UsedNames, CurVt, Cnt, InlSubst, NextBid, ExtraBlksM) ->
    case (Crpo =:= nil orelse Crpo =:= []) of
        true -> [UsedNames, CurVt, Cnt, InlSubst, NextBid, ExtraBlksM];
        false ->
            Cb = al_car(Crpo),
            Cblk = al_at(Cblocks, Cb),
            NewBn = maps:get(xa_air_blk_name(Cblk), BnameMap, nil),
            Pr = case (Cb =:= 0) of
                true -> [nil, UsedNames, CurVt, Cnt, InlSubst];
                false -> xa_air_opt_h_inline_rename_bparams(xa_air_blk_params(Cblk), UsedNames, CurVt, Cnt, InlSubst, nil)
            end,
            Nbparams = al_nth(0, Pr),
            Cinsts = xa_air_blk_insts(Cblk),
            Cl = xa_air_opt_h_inline_clone_insts(
                Cinsts,
                0,
                al_len(Cinsts),
                CallSrc,
                al_nth(1, Pr),
                al_nth(2, Pr),
                al_nth(3, Pr),
                al_nth(4, Pr),
                nil
            ),
            Ninsts = xa_air_list_to_vec(lists:reverse(al_nth(4, Cl))),
            Nterm = xa_air_opt_h_inline_clone_term(xa_air_blk_term(Cblk), PostBname, CallSrc, al_nth(3, Cl), BnameMap),
            _Th1 = Cblk,
            _Th2 = xa_air_blk_attrs(_Th1),
            _Th3 = xa_air_mk_blk(NextBid, NewBn, Nbparams, Ninsts, Nterm, _Th2),
            _Th4 = al_put(ExtraBlksM, NextBid, _Th3),
            xa_air_opt_h_inline_clone_blks_rpo(
                al_cdr(Crpo),
                Cblocks,
                BnameMap,
                PostBname,
                CallSrc,
                al_nth(0, Cl),
                al_nth(1, Cl),
                al_nth(2, Cl),
                al_nth(3, Cl),
                al_wrap((NextBid + 1)),
                _Th4
            )
    end.

%% True when a candidate acyclic callee contains any `tailcall` / `tailcall.u` terminator that would, after
%% cloning via `xa-air-opt-h-inline-clone-term-tc`, lower to `(call caller-name ...) + (jump post ...)` inside
%% the caller: a non-tail self-recursion that the compiler can never prove bounded. Rejecting such inlinings
%% preserves mutual tail recursion (e.g. the classic `even-p` <-> `odd-p` pair) under our fast-path cold-call
%% inlining extension.
xa_air_opt_h_inline_blk_tc_targets_p(Blk, CallerName) ->
    Term = xa_air_blk_term(Blk),
    case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false ->
            Opstr = al_str(xa_air_term_op(Term)),
            Targs = xa_air_term_args(Term),
            (((Opstr =:= "tailcall") orelse (Opstr =:= "tailcall.u")) andalso
                (is_list(Targs) andalso Targs =/= []) andalso
                (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym') andalso
                (al_str(xa_air_v_op_arg1(al_car(Targs))) =:= CallerName))
    end.

%% Walks every block of a candidate callee rejecting it when any tailcall terminator targets caller-name.
xa_air_opt_h_inline_callee_tc_safe_p(Blocks, B, Nb, CallerName) ->
    case (B >= Nb) of
        true -> true;
        false -> case al_truthy(xa_air_opt_h_inline_blk_tc_targets_p(al_at(Blocks, B), CallerName)) of
            true -> nil;
            false -> xa_air_opt_h_inline_callee_tc_safe_p(Blocks, al_wrap((B + 1)), Nb, CallerName)
        end
    end.

%% Tailcall-aware RPO clone used by the fast-path / cold-slow-path AIR-H inliner: identical to
%% `xa-air-opt-h-inline-clone-blks-rpo` but threads `callee-frets` through `xa-air-opt-h-inline-clone-term-tc`
%% so block-ending `tailcall` / `tailcall.u` terminators are lowered into `(call g ...)` + `(jump post-bname ...)`.
xa_air_opt_h_inline_clone_blks_rpo_tc(Crpo, Cblocks, BnameMap, PostBname, CallSrc, CalleeFrets, MvExactP, UsedNames, CurVt, Cnt, InlSubst, NextBid, ExtraBlksM) ->
    case (Crpo =:= nil orelse Crpo =:= []) of
        true -> [UsedNames, CurVt, Cnt, InlSubst, NextBid, ExtraBlksM];
        false ->
            Cb = al_car(Crpo),
            Cblk = al_at(Cblocks, Cb),
            NewBn = maps:get(xa_air_blk_name(Cblk), BnameMap, nil),
            Pr = case (Cb =:= 0) of
                true -> [nil, UsedNames, CurVt, Cnt, InlSubst];
                false -> xa_air_opt_h_inline_rename_bparams(xa_air_blk_params(Cblk), UsedNames, CurVt, Cnt, InlSubst, nil)
            end,
            Nbparams = al_nth(0, Pr),
            Cinsts = xa_air_blk_insts(Cblk),
            Cl = xa_air_opt_h_inline_clone_insts(
                Cinsts,
                0,
                al_len(Cinsts),
                CallSrc,
                al_nth(1, Pr),
                al_nth(2, Pr),
                al_nth(3, Pr),
                al_nth(4, Pr),
                nil
            ),
            Tr = xa_air_opt_h_inline_clone_term_tc(
                xa_air_blk_term(Cblk),
                PostBname,
                CallSrc,
                al_nth(3, Cl),
                BnameMap,
                CalleeFrets,
                MvExactP,
                al_nth(0, Cl),
                al_nth(1, Cl),
                al_nth(2, Cl)
            ),
            Nterm = al_nth(0, Tr),
            TcExtra = al_nth(1, Tr),
            U2 = al_nth(2, Tr),
            Vt2 = al_nth(3, Tr),
            Cnt2 = al_nth(4, Tr),
            Ninsts = xa_air_list_to_vec(
                lists:reverse(case (TcExtra =:= nil orelse TcExtra =:= []) of
                    true -> al_nth(4, Cl);
                    false -> al_cons(al_car(TcExtra), al_nth(4, Cl))
                end)
            ),
            xa_air_opt_h_inline_clone_blks_rpo_tc(
                al_cdr(Crpo),
                Cblocks,
                BnameMap,
                PostBname,
                CallSrc,
                CalleeFrets,
                MvExactP,
                U2,
                Vt2,
                Cnt2,
                al_nth(3, Cl),
                al_wrap((NextBid + 1)),
                al_put(ExtraBlksM, NextBid, xa_air_mk_blk(NextBid, NewBn, Nbparams, Ninsts, Nterm, xa_air_blk_attrs(Cblk)))
            )
    end.

%% Operand is provably "fix"-tagged: fixnum-fitting `imm-i`, or SSA `var` whose valtbl facts carry "fix".
xa_air_opt_h_op_proven_fix_p(Opnd, Valtbl) ->
    Tag = xa_air_v_op_tag(Opnd),
    case (Tag =:= 'imm-i') of
        true -> V = xa_air_v_op_arg1(Opnd),
        case is_number(V) of
            true ->
                case (not is_float(V)) of true -> xa_air_l_fixnum_fits(V); false -> nil end;
            false -> nil
        end;
        false -> case (Tag =:= var) of
            true -> xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(Opnd), Valtbl), "fix");
            false -> nil
        end
    end.

%% Builds a list of n booleans, all `v` (v=t seeds GFP all-true, v=nil marks unprovable exits).
xa_air_opt_h_mkbs(N, V, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_air_opt_h_mkbs(al_wrap((N - 1)), V, al_cons(V, Acc))
    end.

%% Pairwise-AND of two equal-length boolean lists.
xa_air_opt_h_and_bools(Xs, Ys, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Ys =:= nil orelse Ys =:= [])) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_h_and_bools(
            al_cdr(Xs),
            al_cdr(Ys),
            al_cons(case al_truthy(al_car(Xs)) of true -> al_car(Ys); false -> nil end, Acc)
        )
    end.

%% Per-slot fix booleans for a `ret` operand list; args shorter than nrets fill with nil.
xa_air_opt_h_ret_args_fix(Args, Valtbl, I, Nrets, Acc) ->
    case (I >= Nrets) of
        true -> lists:reverse(Acc);
        false ->
            A = case (I < xa_list_len(Args)) of
                true -> al_nth(I, Args);
                false -> nil
            end,
            xa_air_opt_h_ret_args_fix(
                Args,
                Valtbl,
                al_wrap((I + 1)),
                Nrets,
                al_cons(case (not (A =:= nil orelse A =:= [])) of
                    true ->
                        xa_air_opt_h_op_proven_fix_p(A, Valtbl);
                    false -> nil
                end, Acc)
            )
    end.

%% Per-slot fix booleans for one exit (`ret` or direct `tailcall`/`tailcall.u`); nil if target unprovable.
xa_air_opt_h_ret_slot_fix(Term, Valtbl, FnFixMap, Nrets) ->
    Op = al_str(xa_air_term_op(Term)),
    Args = xa_air_term_args(Term),
    case (Op =:= "ret") of
        true -> xa_air_opt_h_ret_args_fix(Args, Valtbl, 0, Nrets, nil);
        false -> case ((Op =:= "tailcall") orelse (Op =:= "tailcall.u")) of
            true -> Cn = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                false -> nil
            end,
            Entry = case (Cn =:= nil orelse Cn =:= []) of
                true -> nil;
                false -> maps:get(Cn, FnFixMap, nil)
            end,
            case ((not (Entry =:= nil orelse Entry =:= [])) andalso (xa_list_len(Entry) =:= Nrets)) of
                true -> Entry;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Visits every block of one function AND-ing per-slot fix contributions across all exits. Internal
%% terminators (jump/br/switch/null) contribute nothing; unknown exits (tailcall.clo etc.) force all-false.
xa_air_opt_h_fn_slot_fix_visit_blks(Blocks, B, Nb, Valtbl, FnFixMap, Nrets, Acc) ->
    case (B >= Nb) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> xa_air_opt_h_mkbs(Nrets, nil, nil);
                false -> Acc
            end;
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            Op = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> al_str(xa_air_term_op(Term))
            end,
            case ((Op =:= nil orelse Op =:= []) orelse
                (Op =:= "jump") orelse
                (Op =:= "br") orelse
                (Op =:= "switch") orelse
                (Op =:= "trap")) of
                true -> xa_air_opt_h_fn_slot_fix_visit_blks(Blocks, al_wrap((B + 1)), Nb, Valtbl, FnFixMap, Nrets, Acc);
                false -> case ((Op =:= "ret") orelse (Op =:= "tailcall") orelse (Op =:= "tailcall.u")) of
                    true -> This = xa_air_opt_h_ret_slot_fix(Term, Valtbl, FnFixMap, Nrets),
                    This2 = case (This =:= nil orelse This =:= []) of
                        true -> xa_air_opt_h_mkbs(Nrets, nil, nil);
                        false -> This
                    end,
                    Nacc = case (Acc =:= nil orelse Acc =:= []) of
                        true -> This2;
                        false -> xa_air_opt_h_and_bools(Acc, This2, nil)
                    end,
                    xa_air_opt_h_fn_slot_fix_visit_blks(Blocks, al_wrap((B + 1)), Nb, Valtbl, FnFixMap, Nrets, Nacc);
                    false -> xa_air_opt_h_mkbs(Nrets, nil, nil)
                end
            end
    end.

%% Seeds GFP with all-true booleans for every local fn with at least one return.
% !unique: Acc: !map, -> !map
% -spec xa_air_opt_h_fn_slot_fix_init(any(), map()) -> map().
xa_air_opt_h_fn_slot_fix_init(Funcs, Acc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Funcs),
            Nrets = xa_list_len(xa_air_fn_rets(Fn)),
            xa_air_opt_h_fn_slot_fix_init(
                al_cdr(Funcs),
                case (Nrets =< 0) of
                    true -> Acc;
                    false -> al_put(Acc, xa_air_fn_name(Fn), xa_air_opt_h_mkbs(Nrets, true, nil))
                end
            )
    end.

%% One GFP sweep: recomputes every fn's per-slot fix bool list using `prev-map` for tailcall lookups.
% !unique: Acc: !map
% -spec xa_air_opt_h_fn_slot_fix_iter(any(), map(), any(), any()) -> any().
xa_air_opt_h_fn_slot_fix_iter(Funcs, Acc, Chg, PrevMap) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> al_cons(Acc, Chg);
        false ->
            Fn = al_car(Funcs),
            Nrets = xa_list_len(xa_air_fn_rets(Fn)),
            case (Nrets =< 0) of
                true -> xa_air_opt_h_fn_slot_fix_iter(al_cdr(Funcs), Acc, Chg, PrevMap);
                false ->
                    Bs = xa_air_opt_h_fn_slot_fix_visit_blks(
                        xa_air_fn_blocks(Fn),
                        0,
                        al_len(xa_air_fn_blocks(Fn)),
                        xa_air_fn_valtbl(Fn),
                        PrevMap,
                        Nrets,
                        nil
                    ),
                    Name = xa_air_fn_name(Fn),
                    Diff = (not (maps:get(Name, PrevMap, nil) =:= Bs)),
                    xa_air_opt_h_fn_slot_fix_iter(
                        al_cdr(Funcs),
                        al_put(Acc, Name, Bs),
                        case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Diff end,
                        PrevMap
                    )
            end
    end.

%% Bounded (<=8 sweeps) GFP of `fn-name -> (list bool_0 ...)`; AND across every returning exit so a slot's
%% bool goes from t to nil as soon as any ret returns a non-proven-fix value or any tailcall targets a
%% function whose matching slot is not proven fix.
xa_air_opt_h_fn_slot_fix_fp(Funcs, Prev, Iter, Maxi) ->
    case (Iter >= Maxi) of
        true -> #{};
        false ->
            R = xa_air_opt_h_fn_slot_fix_iter(Funcs, #{}, nil, Prev),
            case (not al_truthy(al_cdr(R))) of
                true -> al_car(R);
                false -> xa_air_opt_h_fn_slot_fix_fp(Funcs, al_car(R), al_wrap((Iter + 1)), Maxi)
            end
    end.

%% Public builder: returns the converged fn-slot-fix-map keyed by local fn name.
xa_air_opt_h_fn_slot_fix_build(Funcs) ->
    xa_air_opt_h_fn_slot_fix_fp(Funcs, xa_air_opt_h_fn_slot_fix_init(Funcs, #{}), 0, 8).

%% Translates per-slot fix booleans into a list of facts lists; only `val`-typed slots get `("fix")` when proven.
xa_air_opt_h_inline_mv_slot_facts(FixBs, Dsts, Acc) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_h_inline_mv_slot_facts(
                case (is_list(FixBs) andalso FixBs =/= []) of
                    true -> al_cdr(FixBs);
                    false -> nil
                end,
                al_cdr(Dsts),
                al_cons(case ((is_list(FixBs) andalso FixBs =/= []) andalso
                    al_truthy(al_car(FixBs)) andalso
                    (al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "val")) of
                    true -> ["fix"];
                    false -> nil
                end, Acc)
            )
    end.

%% Per-slot facts list for continuation params: scalar calls keep instr facts on the single dst;
%% multi-value calls consult `fn-fix-m` so proven-fix return slots retain their refinement across inlining.
xa_air_opt_h_inline_post_slot_facts(Dsts, CalleeName, FnFixM, ScalarFacts) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Dsts)) of
            true -> [ScalarFacts];
            false -> xa_air_opt_h_inline_mv_slot_facts(maps:get(CalleeName, FnFixM, nil), Dsts, nil)
        end
    end.

%% Makes one continuation parameter per call result; `per-slot-facts` lists the facts attached to each dst in
%% order. Scalar calls use the instruction's full fact list; multi-value calls use per-slot fix bits from
%% `fn-fix-m` so proven-fix return slots retain their refinement across the inlined boundary.
xa_air_opt_h_inline_post_params(Dsts, PerSlotFacts, Acc) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D0 = al_car(Dsts),
            Sf = case (is_list(PerSlotFacts) andalso PerSlotFacts =/= []) of
                true -> al_car(PerSlotFacts);
                false -> nil
            end,
            xa_air_opt_h_inline_post_params(
                al_cdr(Dsts),
                case (is_list(PerSlotFacts) andalso PerSlotFacts =/= []) of
                    true -> al_cdr(PerSlotFacts);
                    false -> nil
                end,
                al_cons([xa_air_v_dst_name(D0), xa_air_v_dst_type(D0), Sf], Acc)
            )
    end.

%% Splices eligible direct calls or splits the caller block around a cloned DAG, enforcing call guards,
%% types and a caller growth budget of 360 for pure callees or 200 for impure ones.
xa_air_opt_h_inline_insts(Insts, I, N, CallerName, CallerCaps, CandMap, FnFixM, CurBid, CurBname, CurBparams, CurBattrs, OrigNb, UsedNames, CurVt, Cnt, UsedBnames, BCnt, NextBid, RetSubst, Added, BlksM, ExtraBlksM, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                xa_air_list_to_vec(lists:reverse(Acc)),
                CurBid,
                CurBname,
                CurBparams,
                CurBattrs,
                UsedNames,
                CurVt,
                Cnt,
                UsedBnames,
                BCnt,
                NextBid,
                RetSubst,
                Added,
                BlksM,
                ExtraBlksM,
                Chg
            ];
        false ->
            Orig = al_at(Insts, I),
            Ins = case (al_len(RetSubst) =:= 0) of
                true -> Orig;
                false -> xa_air_opt_subst_inst(Orig, RetSubst)
            end,
            SubChg = (not (Ins =:= Orig)),
            Op = xa_air_inst_op(Ins),
            Opstr = case is_list(Op) of
                true -> Op;
                false -> al_str(Op)
            end,
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            Attrs = xa_air_inst_attrs(Ins),
            Callee = case ((Opstr =:= "call") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
                (not al_truthy(xa_air_v_has_attr_p(Attrs, "noinline"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(Attrs, "ret-guard"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(Attrs, "cap"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(Attrs, "caps"))) andalso
                (not al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(Ins), "unique"))) andalso
                (not al_truthy(xa_air_opt_h_inline_dsts_unique_p(Dsts, CurVt)))) of
                true ->
                    Cn = al_str(xa_air_v_op_arg1(al_car(Args))),
                    case (Cn =:= CallerName) of
                        true -> nil;
                        false -> maps:get(Cn, CandMap, nil)
                    end;
                false -> nil
            end,
            case (Callee =:= nil orelse Callee =:= []) of
                true ->
                    xa_air_opt_h_inline_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        CallerName,
                        CallerCaps,
                        CandMap,
                        FnFixM,
                        CurBid,
                        CurBname,
                        CurBparams,
                        CurBattrs,
                        OrigNb,
                        UsedNames,
                        CurVt,
                        Cnt,
                        UsedBnames,
                        BCnt,
                        NextBid,
                        RetSubst,
                        Added,
                        BlksM,
                        ExtraBlksM,
                        al_cons(Ins, Acc),
                        case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> SubChg end
                    );
                false ->
                    CalleeCaps = begin
                        C = xa_air_fn_caps(Callee),
                        case is_number(C) of
                            true -> C;
                            false -> 0
                        end
                    end,
                    Cargs = al_cdr(Args),
                    Cblocks = xa_air_fn_blocks(Callee),
                    Cnb = al_len(Cblocks),
                    Cblk0 = al_at(Cblocks, 0),
                    Cparams = xa_air_blk_params(Cblk0),
                    TotCni = case (Cnb =:= 1) of
                        true -> al_len(xa_air_blk_insts(Cblk0));
                        false -> xa_air_opt_h_inline_count_insts_blks(Cblocks, 0, Cnb, 0)
                    end,
                    Nargs = xa_list_len(Cargs),
                    EstRaw = al_wrap((TotCni + al_wrap((Nargs + al_wrap((xa_list_len(Dsts) + Cnb)))))),
                    TinyLeaf = case (CalleeCaps =:= 0) of
                        true ->
                            case (TotCni =< 20) of true -> xa_air_opt_h_fn_leaf_only_p(Callee); false -> nil end;
                        false -> nil
                    end,
                    ConstBonus = case (CalleeCaps =:= 0) of
                        true ->
                            case (Nargs >= 4) of
                                true ->
                                    begin
                                        Nc = xa_air_opt_h_inline_const_args(Cargs, CurVt, 0),
                                        ((Nc >= 4) andalso (al_wrap((Nc * 2)) >= Nargs))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    EstMax = case (al_truthy(TinyLeaf) orelse al_truthy(ConstBonus)) of
                        true -> (EstRaw bsr 2);
                        false -> EstRaw
                    end,
                    CallerBudget = case al_truthy(TinyLeaf) of
                        true -> 1600;
                        false -> case al_truthy(ConstBonus) of
                            true -> 1200;
                            false -> case (CalleeCaps =:= 0) of
                                true -> 400;
                                false -> 300
                            end
                        end
                    end,
                    CanInline = case al_truthy(xa_air_cap_allowed_p(CalleeCaps, CallerCaps)) of
                        true ->
                            case (al_wrap((Added + EstMax)) =< CallerBudget) of
                                true ->
                                    case al_truthy(xa_air_opt_h_inline_args_match_p(Cargs, Cparams, CurVt)) of
                                        true ->
                                            case al_truthy(xa_air_opt_h_inline_dsts_match_p(Dsts, xa_air_fn_rets(Callee))) of
                                                true ->
                                                    xa_air_opt_h_inline_callee_tc_safe_p(Cblocks, 0, Cnb, CallerName);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    case (CanInline =:= nil orelse CanInline =:= []) of
                        true -> xa_air_opt_h_inline_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            CallerName,
                            CallerCaps,
                            CandMap,
                            FnFixM,
                            CurBid,
                            CurBname,
                            CurBparams,
                            CurBattrs,
                            OrigNb,
                            UsedNames,
                            CurVt,
                            Cnt,
                            UsedBnames,
                            BCnt,
                            NextBid,
                            RetSubst,
                            Added,
                            BlksM,
                            ExtraBlksM,
                            al_cons(Ins, Acc),
                            case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> SubChg end
                        );
                        false -> case (Cnb =:= 1) of
                            true -> Cinsts = xa_air_blk_insts(Cblk0),
                            Cni = al_len(Cinsts),
                            RetArgs = xa_air_term_args(xa_air_blk_term(Cblk0)),
                            Csrc = xa_air_inst_src(Ins),
                            Isrc = xa_dws_inl_ctx(Csrc, xa_air_fn_name(Callee), [CurBid, I, Cnt]),
                            Bp = xa_air_opt_h_inline_bind_params(Cparams, Cargs, Csrc, UsedNames, CurVt, Cnt, #{}, Acc, 0),
                            Cl = xa_air_opt_h_inline_clone_insts(
                                Cinsts,
                                0,
                                Cni,
                                Isrc,
                                al_nth(0, Bp),
                                al_nth(1, Bp),
                                al_nth(2, Bp),
                                al_nth(3, Bp),
                                al_nth(4, Bp)
                            ),
                            Srets = xa_air_opt_h_inline_subst_ops(RetArgs, al_nth(3, Cl), nil),
                            Br = xa_air_opt_h_inline_bind_rets(Dsts, Srets, Csrc, RetSubst, al_nth(4, Cl), 0),
                            NetAdded = al_wrap((al_wrap((Cni + al_wrap((al_nth(5, Bp) + al_nth(2, Br))))) - 1)),
                            xa_air_opt_h_inline_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                CallerName,
                                CallerCaps,
                                CandMap,
                                FnFixM,
                                CurBid,
                                CurBname,
                                CurBparams,
                                CurBattrs,
                                OrigNb,
                                al_nth(0, Cl),
                                al_nth(1, Cl),
                                al_nth(2, Cl),
                                UsedBnames,
                                BCnt,
                                NextBid,
                                al_nth(0, Br),
                                al_wrap((Added + NetAdded)),
                                BlksM,
                                ExtraBlksM,
                                al_nth(1, Br),
                                true
                            );
                            false -> Csrc_1 = xa_air_inst_src(Ins),
                            Bp_1 = xa_air_opt_h_inline_bind_params(Cparams, Cargs, Csrc_1, UsedNames, CurVt, Cnt, #{}, Acc, 0),
                            U1 = al_nth(0, Bp_1),
                            Vt1 = al_nth(1, Bp_1),
                            Cnt1 = al_nth(2, Bp_1),
                            InlSub1 = al_nth(3, Bp_1),
                            PreAcc = al_nth(4, Bp_1),
                            BpEmit = al_nth(5, Bp_1),
                            Abn = xa_air_opt_h_inline_alloc_bnames(Cblocks, 0, Cnb, UsedBnames, BCnt, #{}),
                            Ub1 = al_nth(0, Abn),
                            Bc1 = al_nth(1, Abn),
                            BnameMap = al_nth(2, Abn),
                            PostFr = xa_air_opt_fresh_var((CurBname ++ "_post"), Bc1, Ub1),
                            PostBn = al_car(PostFr),
                            Bc2 = al_cdr(PostFr),
                            Ub2 = al_put(Ub1, PostBn, true),
                            Cb0Bn = maps:get(xa_air_blk_name(Cblk0), BnameMap, nil),
                            PreTerm = xa_air_mk_term("jump", [['blk-ref', Cb0Bn, nil]], Csrc_1, nil),
                            PreBlk = xa_air_mk_blk(
                                CurBid,
                                CurBname,
                                CurBparams,
                                xa_air_list_to_vec(lists:reverse(PreAcc)),
                                PreTerm,
                                CurBattrs
                            ),
                            BlksM1 = case (CurBid < OrigNb) of
                                true -> al_put(BlksM, CurBid, PreBlk);
                                false -> BlksM
                            end,
                            Ex1 = case (CurBid >= OrigNb) of
                                true -> al_put(ExtraBlksM, CurBid, PreBlk);
                                false -> ExtraBlksM
                            end,
                            Crpo = al_car(xa_air_opt_blks_rpo(Cblocks, xa_air_fn_blkidx(Callee))),
                            Clb = xa_air_opt_h_inline_clone_blks_rpo_tc(
                                Crpo,
                                Cblocks,
                                BnameMap,
                                PostBn,
                                xa_dws_inl_ctx(Csrc_1, xa_air_fn_name(Callee), [CurBid, I, Cnt]),
                                xa_air_fn_rets(Callee),
                                ((not al_null(xa_air_v_get_attr(xa_air_inst_attrs(Ins), "mv-exact"))) andalso
                                    (xa_list_len(Dsts) =:= xa_list_len(xa_air_fn_rets(Callee)))),
                                U1,
                                Vt1,
                                Cnt1,
                                InlSub1,
                                NextBid,
                                Ex1
                            ),
                            U2 = al_nth(0, Clb),
                            Vt2 = al_nth(1, Clb),
                            Cnt2 = al_nth(2, Clb),
                            NextBid1 = al_nth(4, Clb),
                            Ex2 = al_nth(5, Clb),
                            PostBid = NextBid1,
                            NextBid2 = al_wrap((PostBid + 1)),
                            PostParams = xa_air_opt_h_inline_post_params(
                                Dsts,
                                xa_air_opt_h_inline_post_slot_facts(Dsts, xa_air_fn_name(Callee), FnFixM, xa_air_inst_facts(Ins)),
                                nil
                            ),
                            NetAdded_1 = begin
                                Raw = al_wrap((TotCni + al_wrap((BpEmit + Cnb)))),
                                case (al_truthy(TinyLeaf) orelse al_truthy(ConstBonus)) of
                                    true -> (Raw bsr 2);
                                    false -> Raw
                                end
                            end,
                            xa_air_opt_h_inline_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                CallerName,
                                CallerCaps,
                                CandMap,
                                FnFixM,
                                PostBid,
                                PostBn,
                                PostParams,
                                nil,
                                OrigNb,
                                U2,
                                Vt2,
                                Cnt2,
                                Ub2,
                                Bc2,
                                NextBid2,
                                RetSubst,
                                al_wrap((Added + NetAdded_1)),
                                BlksM1,
                                Ex2,
                                nil,
                                true
                            )
                        end
                    end
            end
    end.

%% Walks caller blocks in RPO order to inline calls, rewrite terminators with ret-subst, and collect split blocks.
xa_air_opt_h_inline_rpo_loop(Rpo, Blocks, OrigNb, CallerName, CallerCaps, CandMap, FnFixM, UsedNames, CurVt, Cnt, UsedBnames, BCnt, NextBid, RetSubst, Added, BlksM, ExtraBlksM) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [RetSubst, BlksM, ExtraBlksM, NextBid];
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Ir = xa_air_opt_h_inline_insts(
                Insts,
                0,
                al_len(Insts),
                CallerName,
                CallerCaps,
                CandMap,
                FnFixM,
                B,
                xa_air_blk_name(Blk),
                xa_air_blk_params(Blk),
                xa_air_blk_attrs(Blk),
                OrigNb,
                UsedNames,
                CurVt,
                Cnt,
                UsedBnames,
                BCnt,
                NextBid,
                RetSubst,
                Added,
                BlksM,
                ExtraBlksM,
                nil,
                nil
            ),
            Ninsts = al_nth(0, Ir),
            FinBid = al_nth(1, Ir),
            FinBn = al_nth(2, Ir),
            FinBp = al_nth(3, Ir),
            FinBa = al_nth(4, Ir),
            U1 = al_nth(5, Ir),
            Vt1 = al_nth(6, Ir),
            Cnt1 = al_nth(7, Ir),
            Ub1 = al_nth(8, Ir),
            Bc1 = al_nth(9, Ir),
            Nbid1 = al_nth(10, Ir),
            Rsub1 = al_nth(11, Ir),
            Add1 = al_nth(12, Ir),
            BlksM1 = al_nth(13, Ir),
            Ex1 = al_nth(14, Ir),
            Ichg = al_nth(15, Ir),
            Term0 = xa_air_blk_term(Blk),
            Nterm = xa_air_opt_subst_term(Term0, Rsub1),
            Bchg = case Ichg of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not (Nterm =:= Term0))
            end,
            FinBlk = case (al_truthy(Bchg) orelse (FinBid >= OrigNb)) of
                true -> xa_air_mk_blk(FinBid, FinBn, FinBp, Ninsts, Nterm, FinBa);
                false -> nil
            end,
            NblksM = case ((FinBid < OrigNb) andalso (not (FinBlk =:= nil orelse FinBlk =:= []))) of
                true -> al_put(BlksM1, FinBid, FinBlk);
                false -> BlksM1
            end,
            Nex = case (FinBid >= OrigNb) of
                true -> al_put(Ex1, FinBid, FinBlk);
                false -> Ex1
            end,
            xa_air_opt_h_inline_rpo_loop(
                al_cdr(Rpo),
                Blocks,
                OrigNb,
                CallerName,
                CallerCaps,
                CandMap,
                FnFixM,
                U1,
                Vt1,
                Cnt1,
                Ub1,
                Bc1,
                Nbid1,
                Rsub1,
                Add1,
                NblksM,
                Nex
            )
    end.

%% Converts a block vector into a reversed list for O(N) appending of newly cloned inline blocks.
xa_air_opt_vec_to_rev_list(V, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> xa_air_opt_vec_to_rev_list(V, al_wrap((I + 1)), N, al_cons(al_at(V, I), Acc))
    end.

%% Appends newly cloned callee and continuation blocks in ID order onto the caller's block vector.
xa_air_opt_h_inline_append_extra(B, EndB, ExtraBlksM, Acc) ->
    case (B >= EndB) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_air_opt_h_inline_append_extra(
                al_wrap((B + 1)),
                EndB,
                ExtraBlksM,
                al_cons(maps:get(B, ExtraBlksM, nil), Acc)
            )
    end.

%% Runs bounded leaf and small-DAG AIR-H inlining on one caller function and rebuilds metadata if modified.
xa_air_opt_h_inline_fn(Fn, CandMap, FnFixM) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    case ((Nb =< 0) orelse
        al_truthy(xa_air_opt_h_inline_pinned_p(Fn)) orelse
        (not al_truthy(xa_air_opt_h_inline_has_site_p(Blocks, 0, Nb, CandMap, xa_air_fn_name(Fn))))) of
        true -> Fn;
        false ->
            Valtbl = begin
                V = xa_air_fn_valtbl(Fn),
                case is_map(V) of
                    true -> V;
                    false -> #{}
                end
            end,
            UsedNames = Valtbl,
            UsedBnames = xa_air_opt_h_inline_seed_bnames(Blocks, 0, Nb, #{}),
            CallerCaps = begin
                C = xa_air_fn_caps(Fn),
                case is_number(C) of
                    true -> C;
                    false -> 0
                end
            end,
            Rpo = case (Nb =:= 1) of
                true -> [0];
                false -> al_car(xa_air_opt_blks_rpo(Blocks, xa_air_fn_blkidx(Fn)))
            end,
            Rr = xa_air_opt_h_inline_rpo_loop(
                Rpo,
                Blocks,
                Nb,
                xa_air_fn_name(Fn),
                CallerCaps,
                CandMap,
                FnFixM,
                UsedNames,
                Valtbl,
                0,
                UsedBnames,
                0,
                Nb,
                #{},
                0,
                #{},
                #{}
            ),
            RetSubst = al_nth(0, Rr),
            BlksM = al_nth(1, Rr),
            ExtraBlksM = al_nth(2, Rr),
            EndBid = al_nth(3, Rr),
            case ((al_len(BlksM) =:= 0) andalso (al_len(ExtraBlksM) =:= 0) andalso (al_len(RetSubst) =:= 0)) of
                true -> Fn;
                false ->
                    Blks0 = case (al_len(BlksM) =:= 0) of
                        true -> Blocks;
                        false -> xa_air_opt_h_merge_blks(Blocks, 0, Nb, BlksM, nil)
                    end,
                    Blks1 = case (al_len(ExtraBlksM) =:= 0) of
                        true -> Blks0;
                        false ->
                            xa_air_opt_h_inline_append_extra(
                                Nb,
                                EndBid,
                                ExtraBlksM,
                                xa_air_opt_vec_to_rev_list(Blks0, 0, al_len(Blks0), nil)
                            )
                    end,
                    Blks2 = case (al_len(RetSubst) =:= 0) of
                        true -> Blks1;
                        false -> xa_air_opt_apply_subst_blks(Blks1, 0, al_len(Blks1), RetSubst, nil)
                    end,
                    xa_air_opt_rebuild_fn(
                        case (al_len(RetSubst) =:= 0) of
                            true -> Fn;
                            false -> xa_dws_h_subst_locals(Fn, RetSubst)
                        end,
                        Blks2
                    )
            end
    end.

%% Applies AIR-H inlining to every function in a module's function list, preserving list identity when unchanged.
xa_air_opt_h_inline_fns_loop(Fns, Orig, CandMap, FnFixM, Acc, Chg) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true ->
            case al_truthy(Chg) of
                true -> lists:reverse(Acc);
                false -> Orig
            end;
        false ->
            Fn = al_car(Fns),
            Nfn = xa_air_opt_h_inline_fn(Fn, CandMap, FnFixM),
            xa_air_opt_h_inline_fns_loop(
                al_cdr(Fns),
                Orig,
                CandMap,
                FnFixM,
                al_cons(Nfn, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (Nfn =:= Fn)) end
            )
    end.

%% Linear scan over one block's instructions for a direct `call` or `call.u` opcode.
xa_air_opt_h_fn_insts_have_call_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            Op = al_str(xa_air_inst_op(al_at(Insts, I))),
            ((Op =:= "call") orelse (Op =:= "call.u"))
        end) of
            true -> true;
            false -> xa_air_opt_h_fn_insts_have_call_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% True when one block's instruction stream or terminator contains a `call`/`call.u`/`tailcall`/`tailcall.u` site.
xa_air_opt_h_fn_blk_has_call_site_p(Blk) ->
    Term = xa_air_blk_term(Blk),
    case ((not (Term =:= nil orelse Term =:= [])) andalso
        al_truthy(begin
            Top = al_str(xa_air_term_op(Term)),
            ((Top =:= "tailcall") orelse (Top =:= "tailcall.u"))
        end)) of
        true -> true;
        false ->
            Insts = xa_air_blk_insts(Blk),
            xa_air_opt_h_fn_insts_have_call_p(Insts, 0, al_len(Insts))
    end.

%% Tail-recursive block loop backing `xa-air-opt-h-fn-leaf-only-p`.
xa_air_opt_h_fn_leaf_only_blks(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> true;
        false -> case al_truthy(xa_air_opt_h_fn_blk_has_call_site_p(al_at(Blocks, B))) of
            true -> nil;
            false -> xa_air_opt_h_fn_leaf_only_blks(Blocks, al_wrap((B + 1)), Nb)
        end
    end.

%% True when a callee is a leaf: no `call`/`call.u` insts and no `tailcall`/`tailcall.u` terminators.
%% Required by `xa-air-opt-h-tc-devirt-ok-p`: rewriting a caller's `(tailcall callee ...)` into
%% `(call callee ...) + (ret result)` is only sound when callee cannot reach back into the caller
%% (preserving mutual tail recursion such as `even-p` <-> `odd-p` after the W6A fast-path / cold
%% -slow-path extension relaxed `xa-air-opt-h-inline-term-ok-p` to accept non-self tailcalls).
xa_air_opt_h_fn_leaf_only_p(Fn) ->
    xa_air_opt_h_fn_leaf_only_blks(xa_air_fn_blocks(Fn), 0, al_len(xa_air_fn_blocks(Fn))).

%% True when `callee` is a pure/ffi, non-forbidden acyclic LEAF callee (1..4 returns) whose tailcall may be
%% devirtualized into `call` + `ret` so the inliner can splice it. Callsite still requires `(null attrs)` for guards.
xa_air_opt_h_tc_devirt_ok_p(Callee, CallerCaps) ->
    case (not (Callee =:= nil orelse Callee =:= [])) of
        true ->
            case (not al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(Callee))) of
                true ->
                    case al_truthy(begin
                        Cc = begin
                            C = xa_air_fn_caps(Callee),
                            case is_number(C) of
                                true -> C;
                                false -> 0
                            end
                        end,
                        case ((Cc =:= 0) orelse (Cc =:= 512)) of
                            true ->
                                xa_air_cap_allowed_p(Cc, CallerCaps);
                            false -> nil
                        end
                    end) of
                        true ->
                            case al_truthy(begin
                                Nr = xa_list_len(xa_air_fn_rets(Callee)),
                                ((Nr >= 1) andalso (Nr =< 4))
                            end) of
                                true ->
                                    xa_air_opt_h_fn_leaf_only_p(Callee);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Allocates fresh `tcd_N` destinations and `(var tcd_N)` operands matching `rets` for tailcall devirtualization.
% local
xa_air_opt_h_tc_devirt_dsts(Rets, UsedNames, Cnt, DstsAcc, VarsAcc) ->
    case (Rets =:= nil orelse Rets =:= []) of
        true -> [lists:reverse(DstsAcc), lists:reverse(VarsAcc), UsedNames, Cnt];
        false ->
            Fr = xa_air_opt_fresh_var("tcd_", Cnt, UsedNames),
            Nm = al_car(Fr),
            xa_air_opt_h_tc_devirt_dsts(
                al_cdr(Rets),
                al_put(UsedNames, Nm, true),
                al_cdr(Fr),
                al_cons([Nm, al_car(Rets), nil], DstsAcc),
                al_cons([var, Nm], VarsAcc)
            )
    end.

%% Rewrites one eligible `(tailcall (sym <leaf>) args...)` (1..4 exact-matching returns) into a trailing `call`
%% (carrying `(attr mv-exact t)` for 2..4 returns) plus `(ret tcd_0 ...)`. Returns `(blk used-names cnt)`.
xa_air_opt_h_tc_devirt_blk(Blk, CallerName, CallerCaps, CallerRets, CandMap, UsedNames, Cnt) ->
    Term = xa_air_blk_term(Blk),
    case (Term =:= nil orelse Term =:= []) of
        true -> [Blk, UsedNames, Cnt];
        false ->
            Opstr = al_str(xa_air_term_op(Term)),
            IsTc = ((Opstr =:= "tailcall") orelse (Opstr =:= "tailcall.u")),
            Targs = case al_truthy(IsTc) of
                true -> xa_air_term_args(Term);
                false -> nil
            end,
            First = case (is_list(Targs) andalso Targs =/= []) of
                true -> al_car(Targs);
                false -> nil
            end,
            Cnm = case (al_truthy(IsTc) andalso
                (not (First =:= nil orelse First =:= [])) andalso
                (xa_air_v_op_tag(First) =:= 'imm-sym')) of
                true -> al_str(xa_air_v_op_arg1(First));
                false -> nil
            end,
            Callee = case ((Cnm =:= nil orelse Cnm =:= []) orelse (Cnm =:= CallerName)) of
                true -> nil;
                false -> maps:get(Cnm, CandMap, nil)
            end,
            Nr = xa_list_len(CallerRets),
            Ok = case (not (Callee =:= nil orelse Callee =:= [])) of
                true ->
                    case al_null(xa_air_term_attrs(Term)) of
                        true ->
                            case al_truthy(xa_air_opt_h_tc_devirt_ok_p(Callee, CallerCaps)) of
                                true ->
                                    ((Nr >= 1) andalso (Nr =< 4) andalso (CallerRets =:= xa_air_fn_rets(Callee)));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case (not al_truthy(Ok)) of
                true -> [Blk, UsedNames, Cnt];
                false ->
                    Tsrc = xa_air_term_src(Term),
                    Dr = xa_air_opt_h_tc_devirt_dsts(CallerRets, UsedNames, Cnt, nil, nil),
                    Cattrs = case (Nr >= 2) of
                        true -> [["mv-exact", true]];
                        false -> nil
                    end,
                    CallIns = xa_air_mk_inst(al_nth(0, Dr), "call", Targs, nil, Tsrc, Cattrs),
                    OldInsts = xa_air_blk_insts(Blk),
                    NewInsts = xa_air_list_to_vec(lists:reverse(al_cons(CallIns, xa_air_opt_vec_to_rev_list(OldInsts, 0, al_len(OldInsts), nil)))),
                    NewTerm = xa_air_mk_term("ret", al_nth(1, Dr), Tsrc, nil),
                    NewBlk = xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        NewInsts,
                        NewTerm,
                        xa_air_blk_attrs(Blk)
                    ),
                    [NewBlk, al_nth(2, Dr), al_nth(3, Dr)]
            end
    end.

%% Walk every block of `fn` running `xa-air-opt-h-tc-devirt-blk`; if any changed, rebuild the function.
xa_air_opt_h_tc_devirt_fn_loop(Blocks, I, N, CallerName, CallerCaps, CallerRets, CandMap, UsedNames, Cnt, Acc, Chg) ->
    case (I >= N) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), Chg];
        false ->
            Blk = al_at(Blocks, I),
            Dr = xa_air_opt_h_tc_devirt_blk(Blk, CallerName, CallerCaps, CallerRets, CandMap, UsedNames, Cnt),
            Nb = al_nth(0, Dr),
            xa_air_opt_h_tc_devirt_fn_loop(
                Blocks,
                al_wrap((I + 1)),
                N,
                CallerName,
                CallerCaps,
                CallerRets,
                CandMap,
                al_nth(1, Dr),
                al_nth(2, Dr),
                al_cons(Nb, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (Nb =:= Blk)) end
            )
    end.

%% Apply the tailcall-to-call+ret devirtualization across one caller's blocks and rebuild metadata if changed.
xa_air_opt_h_tc_devirt_fn(Fn, CandMap) ->
    case (al_truthy(xa_air_opt_h_inline_pinned_p(Fn)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "var-results"))) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            Cc = begin
                C = xa_air_fn_caps(Fn),
                case is_number(C) of
                    true -> C;
                    false -> 0
                end
            end,
            Used = begin
                V = xa_air_fn_valtbl(Fn),
                case is_map(V) of
                    true -> V;
                    false -> #{}
                end
            end,
            Dr = xa_air_opt_h_tc_devirt_fn_loop(
                Blocks,
                0,
                Nb,
                xa_air_fn_name(Fn),
                Cc,
                xa_air_fn_rets(Fn),
                CandMap,
                Used,
                0,
                nil,
                nil
            ),
            case al_null(al_nth(1, Dr)) of
                true -> Fn;
                false -> xa_air_opt_rebuild_fn(Fn, al_nth(0, Dr))
            end
    end.

%% Devirt every function in the module list before the main inliner runs, preserving list identity when unchanged.
xa_air_opt_h_tc_devirt_fns_loop(Fns, Orig, CandMap, Acc, Chg) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true ->
            case al_truthy(Chg) of
                true -> lists:reverse(Acc);
                false -> Orig
            end;
        false ->
            Fn = al_car(Fns),
            Nfn = xa_air_opt_h_tc_devirt_fn(Fn, CandMap),
            xa_air_opt_h_tc_devirt_fns_loop(
                al_cdr(Fns),
                Orig,
                CandMap,
                al_cons(Nfn, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (Nfn =:= Fn)) end
            )
    end.

%% At -O2 (`loop-opt`), fold + simplify single-pred block params/merges on changed functions.
% local
xa_air_opt_h_inline_fold_one(Fn) ->
    F1 = xa_air_opt_h_fn_with_literals(Fn, nil),
    Bs = xa_air_fn_blocks(F1),
    Nb = al_len(Bs),
    case ((Nb =< 1) orelse al_truthy(xa_air_opt_has_handler_p(Bs, 0, Nb))) of
        true -> F1;
        false ->
            Sc = xa_air_opt_l_simp_cfg_core(Bs, Bs, xa_air_fn_blkidx(F1), xa_air_fn_valtbl(F1), nil, nil, true),
            case al_null(al_nth(2, Sc)) of
                true -> F1;
                false -> xa_air_opt_h_fn_with_literals(xa_air_opt_rebuild_fn_bi(F1, al_nth(0, Sc), al_nth(1, Sc)), nil)
            end
    end.

% local
xa_air_opt_h_inline_fold_o2(Old, New, Acc, Chg) ->
    case ((Old =:= nil orelse Old =:= []) orelse (New =:= nil orelse New =:= [])) of
        true ->
            case al_truthy(Chg) of
                true -> lists:reverse(Acc);
                false -> nil
            end;
        false ->
            F0 = al_car(Old),
            F1 = al_car(New),
            Nf = case ((not (F0 =:= F1)) andalso al_truthy(xa_air_ipa_loop_opt_p(F1))) of
                true -> xa_air_opt_h_inline_fold_one(F1);
                false -> F1
            end,
            xa_air_opt_h_inline_fold_o2(
                al_cdr(Old),
                al_cdr(New),
                al_cons(Nf, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (Nf =:= F1)) end
            )
    end.

%% Bounded multi-pass AIR-H local inlining loop (2 passes at -O1, up to 4 with inter-pass fold at -O2).
% local
xa_air_opt_h_inline_pass_loop(Funcs, DataKinds, RetsMap, CandMap, Rem) ->
    case ((Rem =< 0) orelse (al_len(CandMap) =:= 0)) of
        true -> Funcs;
        false ->
            DevirtFns = xa_air_opt_par_tc_devirt_fns(Funcs, Funcs, CandMap),
            CandMap2 = case (DevirtFns =:= Funcs) of
                true -> CandMap;
                false -> xa_air_opt_h_inline_update_cands(Funcs, DevirtFns, DataKinds, RetsMap, CandMap)
            end,
            FixM = case al_truthy(xa_air_opt_h_mv_cands_p(maps:keys(CandMap2), CandMap2)) of
                true -> xa_air_opt_h_fn_slot_fix_build(xa_air_opt_h_filter_mv_fns(DevirtFns, nil));
                false -> #{}
            end,
            Pass1 = xa_air_opt_h_inline_fns_loop(DevirtFns, DevirtFns, CandMap2, FixM, nil, nil),
            case ((Pass1 =:= DevirtFns) orelse (Rem =< 1)) of
                true -> Pass1;
                false ->
                    P1f0 = xa_air_opt_h_inline_fold_o2(DevirtFns, Pass1, nil, nil),
                    Pass1b = case (P1f0 =:= nil orelse P1f0 =:= []) of
                        true -> Pass1;
                        false -> P1f0
                    end,
                    CandNext = xa_air_opt_h_inline_update_cands(DevirtFns, Pass1b, DataKinds, RetsMap, CandMap2),
                    xa_air_opt_h_inline_pass_loop(Pass1b, DataKinds, RetsMap, CandNext, al_wrap((Rem - 1)))
            end
    end.

xa_air_opt_h_inline_local_fns(Funcs, DataKinds) ->
    RetsMap = xa_air_opt_h_inline_build_rets_map(Funcs, #{}),
    CandMap = xa_air_opt_h_inline_build_cands_loop(Funcs, DataKinds, RetsMap, #{}),
    xa_air_opt_h_inline_pass_loop(
        Funcs,
        DataKinds,
        RetsMap,
        CandMap,
        case al_truthy(xa_air_opt_par_any_loop_opt_p(Funcs)) of
            true -> 4;
            false -> 2
        end
    ).

%% Resolve a statically made closure through the caller's SSA table, without following phi or mutable loads.
xa_air_opt_h_known_clo_origin(Opnd, Caller) ->
    case (not (xa_air_v_op_tag(Opnd) =:= var)) of
        true -> nil;
        false ->
            Ve = maps:get(xa_air_v_op_arg1(Opnd), xa_air_fn_valtbl(Caller), nil),
            case ((Ve =:= nil orelse Ve =:= []) orelse (not (al_nth(5, Ve) =:= "h.clo.new"))) of
                true -> nil;
                false -> al_at(xa_air_blk_insts(al_at(xa_air_fn_blocks(Caller), al_nth(3, Ve))), al_nth(4, Ve))
            end
    end.

%% Recognize the fixed-arity, capture-free, scalar closure ABI that is interchangeable with a direct call.
xa_air_opt_h_known_clo_call(Args, Caller, Targets) ->
    Origin = xa_air_opt_h_known_clo_origin(al_car(Args), Caller),
    Ca = case (Origin =:= nil orelse Origin =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Origin)
    end,
    case ((Ca =:= nil orelse Ca =:= []) orelse al_pairp(al_cdr(Ca))) of
        true -> nil;
        false ->
            Callee = maps:get(xa_air_v_callee_name(Ca), Targets, nil),
            case ((not (Callee =:= nil orelse Callee =:= [])) andalso
                al_truthy(xa_air_opt_h_inline_args_match_p(al_cdr(Args), xa_air_fn_params(Callee), xa_air_fn_valtbl(Caller)))) of
                true -> al_cons(al_car(Ca), al_cdr(Args));
                false -> nil
            end
    end.

%% Keep only semantic-free dynamic call attributes; never bypass an explicit noinline or effect override.
xa_air_opt_h_known_clo_attrs_p(Attrs) ->
    ((Attrs =:= nil orelse Attrs =:= []) orelse
        (al_null(al_cdr(Attrs)) andalso
            al_pairp(al_car(Attrs)) andalso
            ((al_car(al_car(Attrs)) =:= "pure") orelse (al_car(Attrs) =:= ["cap", "dyn"])))).

%% Scan only instructions which might call a closure, avoiding operand/destination loads on other ops.
xa_air_opt_h_known_clo_inst(Ins, Caller, Targets) ->
    Op = xa_air_inst_op(Ins),
    case ((Op =:= "call.clo") orelse
        ((Op =:= "call.rt") andalso (xa_air_v_callee_name(xa_air_inst_args(Ins)) =:= "rt_b_funcall"))) of
        true ->
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            Cargs = case (Op =:= "call.clo") of
                true -> Args;
                false -> al_cdr(Args)
            end,
            case ((is_list(Cargs) andalso Cargs =/= []) andalso
                (is_list(Dsts) andalso Dsts =/= []) andalso
                al_null(al_cdr(Dsts)) andalso
                (xa_air_v_dst_type(al_car(Dsts)) =:= "val") andalso
                al_truthy(xa_air_opt_h_known_clo_attrs_p(xa_air_inst_attrs(Ins)))) of
                true ->
                    Direct = xa_air_opt_h_known_clo_call(Cargs, Caller, Targets),
                    case (Direct =:= nil orelse Direct =:= []) of
                        true -> Ins;
                        false -> xa_air_mk_inst(Dsts, "call", Direct, xa_air_inst_facts(Ins), xa_air_inst_src(Ins), nil)
                    end;
                false -> Ins
            end;
        false -> Ins
    end.

%% A scalar closure target already clears the MV marker. Keep actual type guards and their error order.
xa_air_opt_h_known_clo_term(Term, Caller, Targets) ->
    case ((not (Term =:= nil orelse Term =:= [])) andalso (xa_air_term_op(Term) =:= "tailcall.clo")) of
        true ->
            Attrs = xa_air_term_attrs(Term),
            Guard = xa_air_v_get_attr(Attrs, "ret-guard"),
            Rest = case (al_pairp(al_car(Attrs)) andalso (al_car(al_car(Attrs)) =:= "ret-guard")) of
                true -> al_cdr(Attrs);
                false -> Attrs
            end,
            Direct = case al_truthy(xa_air_opt_h_known_clo_attrs_p(Rest)) of
                true -> xa_air_opt_h_known_clo_call(xa_air_term_args(Term), Caller, Targets);
                false -> nil
            end,
            case (Direct =:= nil orelse Direct =:= []) of
                true -> Term;
                false ->
                    xa_air_mk_term(
                        "tailcall",
                        Direct,
                        xa_air_term_src(Term),
                        case ((Guard =:= nil orelse Guard =:= []) orelse (al_cdr(Guard) =:= "any")) of
                            true -> nil;
                            false -> [["ret-guard", al_cdr(Guard)]]
                        end
                    )
            end;
        false -> Term
    end.

%% Rewrite known closure dispatches in one block; preserve the original vector on no change.
xa_air_opt_h_known_clo_insts(Insts, I, N, Caller, Targets, Acc, Changed) ->
    case (I >= N) of
        true ->
            case al_truthy(Changed) of
                true -> xa_air_list_to_vec(lists:reverse(Acc));
                false -> Insts
            end;
        false ->
            Ins = al_at(Insts, I),
            Next = xa_air_opt_h_known_clo_inst(Ins, Caller, Targets),
            xa_air_opt_h_known_clo_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Caller,
                Targets,
                al_cons(Next, Acc),
                case Changed of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (not (Ins =:= Next))
                end
            )
    end.

%% Find a local scalar tail target whose ABI already clears the multiple-value marker.
xa_air_opt_h_scalar_tail_target(Term, Targets) ->
    Op = xa_air_term_op(Term),
    case ((Op =:= "tailcall") orelse (Op =:= "tailcall.u")) of
        true -> maps:get(xa_air_v_callee_name(xa_air_term_args(Term)), Targets, nil);
        false -> nil
    end.

%% Drop only the truncation-only guard on a fixed scalar target; preserve all real type guards.
xa_air_opt_h_scalar_tail_term(Term, Targets) ->
    case ((not (Term =:= nil orelse Term =:= [])) andalso
        (xa_air_term_attrs(Term) =:= [["ret-guard", "any"]]) andalso
        al_truthy(xa_air_opt_h_scalar_tail_target(Term, Targets))) of
        true -> xa_air_mk_term(xa_air_term_op(Term), xa_air_term_args(Term), xa_air_term_src(Term), nil);
        false -> Term
    end.

%% Collect only changed blocks so a function with no specialized calls needs no metadata rebuild.
xa_air_opt_h_known_clo_blks(Blocks, B, Nb, Caller, Targets, Changes) ->
    case (B >= Nb) of
        true -> Changes;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            I1 = xa_air_opt_h_known_clo_insts(Insts, 0, al_len(Insts), Caller, Targets, nil, nil),
            T1 = xa_air_opt_h_scalar_tail_term(xa_air_opt_h_known_clo_term(Term, Caller, Targets), Targets),
            xa_air_opt_h_known_clo_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Caller,
                Targets,
                case ((Insts =:= I1) andalso (Term =:= T1)) of
                    true -> Changes;
                    false -> al_put(Changes, B, xa_air_mk_blk(B, xa_air_blk_name(Blk), xa_air_blk_params(Blk), I1, T1, xa_air_blk_attrs(Blk)))
                end
            )
    end.

%% Drop an unused known static closure. M4b materializes it as an address, not a heap allocation.
xa_air_opt_h_known_clo_dead_p(Ins, Uses, Targets) ->
    case (xa_air_inst_op(Ins) =:= "h.clo.new") of
        true ->
            case al_null(al_cdr(xa_air_inst_args(Ins))) of
                true ->
                    case maps:is_key(xa_air_v_callee_name(xa_air_inst_args(Ins)), Targets) of
                        true ->
                            xa_air_opt_all_dsts_unused_p(xa_air_inst_dsts(Ins), Uses);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Keep every live closure and all potentially allocating captured closures in the rebuilt block.
xa_air_opt_h_known_clo_live_insts(Insts, I, N, Uses, Targets, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Insts, I),
            xa_air_opt_h_known_clo_live_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Uses,
                Targets,
                case al_truthy(xa_air_opt_h_known_clo_dead_p(Ins, Uses, Targets)) of
                    true -> Acc;
                    false -> al_cons(Ins, Acc)
                end
            )
    end.

%% Remove now-unused static closure materializations only after counting uses across the whole rewritten CFG.
xa_air_opt_h_known_clo_live_blks(Blocks, B, Nb, Uses, Targets, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Next = xa_air_opt_h_known_clo_live_insts(Insts, 0, al_len(Insts), Uses, Targets, nil),
            xa_air_opt_h_known_clo_live_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Uses,
                Targets,
                al_cons(xa_air_mk_blk(
                    B,
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    Next,
                    xa_air_blk_term(Blk),
                    xa_air_blk_attrs(Blk)
                ), Acc)
            )
    end.

%% Keep the original function when dispatch cannot be made direct.
xa_air_opt_h_known_clo_fn(Fn, Targets) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Changes = xa_air_opt_h_known_clo_blks(Blocks, 0, Nb, Fn, Targets, #{}),
    case (al_len(Changes) =:= 0) of
        true -> Fn;
        false ->
            Rewritten = xa_air_opt_h_merge_blks(Blocks, 0, Nb, Changes, nil),
            Uses = xa_air_opt_count_uses_blks(Rewritten, 0, Nb, #{}),
            xa_air_opt_rebuild_fn(Fn, xa_air_opt_h_known_clo_live_blks(Rewritten, 0, Nb, Uses, Targets, nil))
    end.

%% Index closure targets as well as non-variadic scalar direct callees in the current namespace.
xa_air_opt_h_known_clo_targets(Funcs, Targets) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> Targets;
        false ->
            Fn = al_car(Funcs),
            Rets = xa_air_fn_rets(Fn),
            xa_air_opt_h_known_clo_targets(
                al_cdr(Funcs),
                case ((Rets =:= ["val"]) andalso
                    (xa_air_fn_caps(Fn) =:= 0) andalso
                    (not al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(Fn)))) of
                    true -> al_put(Targets, xa_air_fn_name(Fn), Fn);
                    false -> Targets
                end
            )
    end.

%% Apply static dispatch before inlining so newly direct calls can also be spliced.
xa_air_opt_h_known_clo_fns(Funcs, Targets, Acc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_h_known_clo_fns(
                al_cdr(Funcs),
                Targets,
                al_cons(xa_air_opt_h_known_clo_fn(al_car(Funcs), Targets), Acc)
            )
    end.

%% Specialize static closures among local AIR-H definitions.
xa_air_opt_h_known_clo_local(Funcs) ->
    Targets = xa_air_opt_h_known_clo_targets(Funcs, #{}),
    case (al_len(Targets) =:= 0) of
        true -> Funcs;
        false -> xa_air_opt_par_known_clo_fns(Funcs, Targets)
    end.

%% Collects 2..4-return multi-value inline candidates for the post-IPA-ret-SROA inlining round.
% local
xa_air_opt_h_inline_mv_cands(Fns, DataKinds, RetsMap, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            Nr = xa_list_len(xa_air_fn_rets(Fn)),
            Blks = xa_air_fn_blocks(Fn),
            Ok = case (Nr >= 2) of
                true ->
                    case (Nr =< 4) of
                        true ->
                            case al_truthy(xa_air_opt_h_inline_callee_ok_p(Fn, DataKinds)) of
                                true ->
                                    xa_air_opt_h_inline_tc_rets_match_p(Blks, 0, al_len(Blks), xa_air_fn_rets(Fn), RetsMap);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_opt_h_inline_mv_cands(
                al_cdr(Fns),
                DataKinds,
                RetsMap,
                case al_truthy(Ok) of
                    true -> al_put(Acc, xa_air_fn_name(Fn), Fn);
                    false -> Acc
                end
            )
    end.

%% Post-IPA-ret-SROA `-O2` pass: inlines newly created/eligible 2..4-return multi-value helpers before ABI promotion,
%% under `keep-frames` (a ret-SROA clone calling its recursive owner must keep that frame in runtime backtraces).
% local
xa_air_opt_h_inline_mv_post_fns(Funcs, DataKinds) ->
    case (not al_truthy(xa_air_opt_par_any_loop_opt_p(Funcs))) of
        true -> Funcs;
        false ->
            Dk = al_put(DataKinds, 'keep-frames', true),
            RetsMap = xa_air_opt_h_inline_build_rets_map(Funcs, #{}),
            CandMap = xa_air_opt_h_inline_mv_cands(Funcs, Dk, RetsMap, #{}),
            case (al_len(CandMap) =:= 0) of
                true -> Funcs;
                false -> xa_air_opt_h_inline_pass_loop(Funcs, Dk, RetsMap, CandMap, 2)
            end
    end.

%% Specialize known scalar calls, local closures, IPA HOFs, inlining, IPA return-value SROA, post-SROA MV inlining,
%% and W13-B ABI promotion (x86-64 `-O2` M4b path; may clone non-tail direct calls).
xa_air_opt_h_inline_m4b_fns(Funcs, DataKinds) ->
    xa_air_ipa_plist_mod(
        xa_air_opt_h_mv_stamp_fns_dk(
            xa_air_w13b_promote_mod(
                xa_air_opt_h_inline_mv_post_fns(
                    xa_air_ipa_ret_sroa(
                        xa_air_opt_h_inline_leaf_loops_fns(
                            xa_air_ipa_spec_fixnum(
                                xa_air_opt_h_inline_local_fns(
                                    xa_air_ipa_spec_hof(xa_air_sroa_clo_fns(xa_air_opt_h_known_clo_local(Funcs), DataKinds), DataKinds),
                                    DataKinds
                                )
                            ),
                            DataKinds
                        ),
                        DataKinds
                    ),
                    DataKinds
                ),
                DataKinds
            ),
            DataKinds
        ),
        DataKinds
    ).

%% True when any function in `fns` carries the `wasm-compact` attribute.
% local
xa_air_opt_h_any_compact_p(Fns) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(al_car(Fns)), "wasm-compact")) of
            true -> true;
            false -> xa_air_opt_h_any_compact_p(al_cdr(Fns))
        end
    end.

%% Public AIR-H module inline entry (`keep-frames` preserves non-tail backtrace frames; `--wasm-compact` skips bloat).
xa_air_opt_h_inline_mod(Hmod) ->
    case (not ((is_list(Hmod) andalso Hmod =/= []) andalso (al_car(Hmod) =:= 'air-mod'))) of
        true -> Hmod;
        false ->
            Funcs = xa_air_mod_funcs(Hmod),
            CompactP = xa_air_opt_h_any_compact_p(Funcs),
            DataKinds = al_put(xa_air_opt_h_inline_build_data_kinds(xa_air_mod_data(Hmod), #{}), 'keep-frames', true),
            Nfuns = case al_truthy(CompactP) of
                true -> xa_air_opt_h_mv_stamp_fns_dk(xa_air_sroa_clo_fns(Funcs, DataKinds), DataKinds);
                false ->
                    xa_air_ipa_plist_mod(
                        xa_air_opt_h_mv_stamp_fns_dk(
                            xa_air_w13b_promote_mod(
                                xa_air_opt_h_inline_mv_post_fns(
                                    xa_air_ipa_ret_sroa(
                                        xa_air_opt_h_inline_leaf_loops_fns(
                                            xa_air_ipa_spec_fixnum(
                                                xa_air_opt_h_inline_local_fns(
                                                    xa_air_ipa_spec_hof(xa_air_sroa_clo_fns(Funcs, DataKinds), DataKinds),
                                                    DataKinds
                                                )
                                            ),
                                            DataKinds
                                        ),
                                        DataKinds
                                    ),
                                    DataKinds
                                ),
                                DataKinds
                            ),
                            DataKinds
                        ),
                        DataKinds
                    )
            end,
            case (Nfuns =:= Funcs) of
                true -> Hmod;
                false -> xa_air_mk_mod(xa_air_mod_name(Hmod), xa_air_mod_data(Hmod), Nfuns, xa_air_mod_attrs(Hmod))
            end
    end.

%% Public AIR-H Entry Points
%% Maps each non-entry empty passthrough block's name to its jump target, the index that drives
%% passthrough-only threading of empty join wrappers (such as `els_1 -> jump ifj_3`).
xa_air_opt_h_build_pt_map(Blocks, B, Nb, PtM) ->
    case (B >= Nb) of
        true -> PtM;
        false ->
            Blk = al_at(Blocks, B),
            Pt = case (B =:= 0) of
                true -> nil;
                false -> xa_air_opt_l_passthru_target(Blk)
            end,
            xa_air_opt_h_build_pt_map(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                case (Pt =:= nil orelse Pt =:= []) of
                    true -> PtM;
                    false -> al_put(PtM, xa_air_blk_name(Blk), Pt)
                end
            )
    end.

%% Eliminates trivial empty passthrough blocks in AIR-H before fact narrowing and GVN, so empty join
%% wrappers do not destroy branch facts or GVN availability across short-circuit `(and ...)` / `(or ...)` paths.
xa_air_opt_h_passthru_core(Blocks) ->
    Nb = al_len(Blocks),
    PtM = xa_air_opt_h_build_pt_map(Blocks, 0, Nb, #{}),
    case (al_len(PtM) =:= 0) of
        true -> [Blocks];
        false -> xa_air_opt_l_thread_blks_opt(Blocks, 0, Nb, PtM, #{}, true, nil, nil)
    end.

%% Registers newly appended PRE edge-split blocks into `blkidx` without scanning unchanged blocks.
xa_air_opt_h_pre_blkidx(Blocks, I, Nb, Blkidx) ->
    case (I >= Nb) of
        true -> Blkidx;
        false ->
            xa_air_opt_h_pre_blkidx(
                Blocks,
                al_wrap((I + 1)),
                Nb,
                al_put(Blkidx, xa_air_blk_name(al_at(Blocks, I)), I)
            )
    end.

%% Runs the full AIR-H optimization pipeline on a single function (passthrough cleanup, fact narrowing,
%% GVN + jump threading, read-only PRE on threaded joins, constant folding, pruning, DCE, and iterative
%% refolding over any CFG whose joins lost predecessors until no further branch folds).
xa_air_opt_h_fn_with_literals(Fn, Literals) ->
    Blocks0 = xa_air_fn_blocks(Fn),
    Blkidx0 = xa_air_fn_blkidx(Fn),
    Valtbl0 = xa_air_fn_valtbl(Fn),
    MvM = xa_air_opt_h_mv_map_of(Fn, Literals),
    Pt = xa_air_opt_h_passthru_core(Blocks0),
    Fr = xa_air_opt_h_facts_with_rpo_mv(al_car(Pt), Blkidx0, MvM),
    Rr0 = al_nth(2, Fr),
    Nbh = al_len(al_nth(0, Fr)),
    HasHnd = case (Nbh =< 1) of
        true -> nil;
        false -> xa_air_opt_has_handler_p(al_nth(0, Fr), 0, Nbh)
    end,
    Gv = xa_air_opt_gvn_jt(al_nth(0, Fr), Blkidx0, Rr0, true, Valtbl0, HasHnd, true),
    Pre = case al_truthy(al_nth(2, Gv)) of
        true -> xa_air_opt_h_pre_after_jt(al_nth(0, Gv), Blkidx0, Valtbl0, HasHnd);
        false -> [al_nth(0, Gv)]
    end,
    PreChg = al_cdr(Pre),
    PreBlks = al_car(Pre),
    Blkidx1 = case (al_truthy(PreChg) andalso (al_len(PreBlks) > Nbh)) of
        true -> xa_air_opt_h_pre_blkidx(PreBlks, Nbh, al_len(PreBlks), Blkidx0);
        false -> Blkidx0
    end,
    GvRr = case al_truthy(PreChg) of
        true -> nil;
        false -> al_nth(3, Gv)
    end,
    Cr = xa_air_opt_h_cfold_with_rpo(
        PreBlks,
        Blkidx1,
        case (GvRr =:= nil orelse GvRr =:= []) of
            true -> nil;
            false -> al_car(GvRr)
        end,
        Literals
    ),
    Pr = xa_air_opt_prune_unreachable_with_rpo(
        al_car(Cr),
        Blkidx1,
        case (al_truthy(PreChg) orelse al_truthy(al_cdr(Cr))) of
            true -> nil;
            false -> GvRr
        end
    ),
    HasHcase = case (not al_truthy(HasHnd)) of
        true ->
            case (al_len(al_nth(0, Pr)) > 1) of
                true ->
                    case (not (al_nth(3, Pr) =:= case (GvRr =:= nil orelse GvRr =:= []) of
                        true -> nil;
                        false -> al_car(GvRr)
                    end)) of
                        true ->
                            xa_air_opt_rpo_has_hcase_p(al_nth(3, Pr), al_nth(0, Pr));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Dr = xa_air_opt_dce_after_prune(
        Pr,
        case HasHnd of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> HasHcase end
    ),
    Rf = case (al_truthy(al_cdr(Pt)) orelse
        al_truthy(al_nth(2, Gv)) orelse
        al_truthy(PreChg) orelse
        al_truthy(al_cdr(Cr)) orelse
        al_truthy(al_nth(2, Pr))) of
        true ->
            xa_air_opt_h_refold_loop(
                al_car(Dr),
                al_nth(1, Pr),
                al_wrap((al_len(al_car(Dr)) + 2)),
                nil,
                Literals,
                MvM
            );
        false -> nil
    end,
    case ((is_list(Rf) andalso Rf =/= []) andalso al_truthy(al_nth(1, Rf))) of
        true -> xa_air_opt_rebuild_fn_bi(Fn, al_nth(0, Rf), al_nth(2, Rf));
        false -> case (al_truthy(al_cdr(Pt)) orelse
            al_truthy(al_nth(1, Fr)) orelse
            al_truthy(al_nth(1, Gv)) orelse
            al_truthy(PreChg) orelse
            al_truthy(al_cdr(Cr)) orelse
            al_truthy(al_nth(2, Pr)) orelse
            al_truthy(al_cdr(Dr))) of
            true -> xa_air_opt_rebuild_fn_bi(Fn, al_car(Dr), al_nth(1, Pr));
            false -> Fn
        end
    end.

%% Optimizes an isolated function (after `-O2` SROA) without information about the module's data declarations.
xa_air_opt_h_fn(Fn) ->
    xa_air_opt_h_fn_with_literals(xa_air_opt_sroa_fn(Fn), nil).

%% Further AIR-H fact rounds over a CFG that the first round threaded, folded or pruned: a join that lost predecessors
%% gives its parameters the facts of the remaining edge arguments, so type tests that only now became decidable fold,
%% and cfold, pruning and DCE drop their dead tag-dispatch blocks (whose header or field loads on a now statically known
%% kind the AIR verifier rejects). Returns (blocks . changed).
xa_air_opt_h_refold(Blocks, Blkidx) ->
    R = xa_air_opt_h_refold_loop(Blocks, Blkidx, al_wrap((al_len(Blocks) + 2)), nil, nil, nil),
    al_cons(al_nth(0, R), al_nth(1, R)).

%% One refold round (facts, cfold, pruning, DCE), repeated while its cfold turns a `br` into a `jump` (pruning only
%% follows such a fold): a join that fold strips of a predecessor gets its new facts from the next round's fact pass.
%% Each repeat removes a `br`, so the rounds stay below the block count `fuel` starts from and reach the fixed point.
%% Returns (blocks changed blkidx), `chg` saying an earlier round changed them and `blkidx` indexing the result.
% -spec xa_air_opt_h_refold_loop(any(), any(), integer(), any(), any(), any()) -> any().
xa_air_opt_h_refold_loop(Blocks, Blkidx, Fuel, Chg, Literals, MvM) ->
    Fr = xa_air_opt_h_facts_with_rpo_mv(Blocks, Blkidx, MvM),
    Rr = al_nth(2, Fr),
    case al_null(al_nth(1, Fr)) of
        true -> [Blocks, Chg, Blkidx];
        false ->
            Fb = al_nth(0, Fr),
            Cr = xa_air_opt_h_cfold_with_rpo(
                Fb,
                Blkidx,
                case (Rr =:= nil orelse Rr =:= []) of
                    true -> nil;
                    false -> al_car(Rr)
                end,
                Literals
            ),
            Pr = xa_air_opt_prune_unreachable_with_rpo(
                al_car(Cr),
                Blkidx,
                case al_truthy(al_cdr(Cr)) of
                    true -> nil;
                    false -> Rr
                end
            ),
            Dr = xa_air_opt_dce_with_rpo(al_nth(0, Pr), al_nth(1, Pr), al_nth(3, Pr)),
            case ((Fuel > 0) andalso
                (al_truthy(al_nth(2, Pr)) orelse
                    (al_truthy(al_cdr(Cr)) andalso
                        al_truthy(xa_air_opt_h_term_folded_p(Fb, al_car(Cr), 0, al_len(Fb)))))) of
                true -> xa_air_opt_h_refold_loop(al_car(Dr), al_nth(1, Pr), al_wrap((Fuel - 1)), true, Literals, MvM);
                false -> [al_car(Dr), true, al_nth(1, Pr)]
            end
    end.

%% Tests whether AIR-H constant folding turned a terminator of blocks `b`..`nb`-1 into a jump: cfold keeps every
%% terminator it does not fold `eq` to the one it read, so an identity change marks a removed CFG edge.
% -spec xa_air_opt_h_term_folded_p(any(), any(), integer(), integer()) -> any().
xa_air_opt_h_term_folded_p(Old, New, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false -> case (not (xa_air_blk_term(al_at(Old, B)) =:= xa_air_blk_term(al_at(New, B)))) of
            true -> true;
            false -> xa_air_opt_h_term_folded_p(Old, New, al_wrap((B + 1)), Nb)
        end
    end.

%% Applies the per-function AIR-H optimization pipeline across a module's function list: the same SROA, box
%% forwarding (with the H-to-L data kinds `dk`) and tag threading as native lowering (`xa-air-opt-h-fn-dk`).
xa_air_opt_h_fns_loop(Fns, Literals, Dk, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_h_fns_loop(
                al_cdr(Fns),
                Literals,
                Dk,
                al_cons(xa_air_opt_h_fn_dk_lit(al_car(Fns), Dk, Literals), Acc)
            )
    end.

%% Runs the AIR-H module optimization pipeline: optional inlining, per-function passes, a second inline+cfold
%% round so freshly-folded constants (such as devirted tailcalls now returning a `h.const (data vec_N)` leaf
%% through a 1-block pure ADT constructor) can further propagate, and an effect fixpoint.
xa_air_opt_h_mod_opts(Hmod, NoInlineP) ->
    case (not ((is_list(Hmod) andalso Hmod =/= []) andalso (al_car(Hmod) =:= 'air-mod'))) of
        true -> xa_air_err("xa-air-opt-h-mod: expected air-mod record");
        false ->
            Kinds = xa_air_opt_h_inline_build_data_kinds(xa_air_mod_data(Hmod), #{}),
            Literals = maps:get('literal-vecs', Kinds, nil),
            Dk = xa_air_h2l_build_data_kinds(xa_air_mod_data(Hmod), #{}),
            Hmod1 = case al_truthy(NoInlineP) of
                true -> Hmod;
                false -> xa_air_opt_h_inline_mod(Hmod)
            end,
            Lit1 = xa_air_opt_h_mv_attach_literals(Literals, xa_air_mod_funcs(Hmod1)),
            Fns1 = xa_air_opt_par_h_fns(xa_air_mod_funcs(Hmod1), Lit1, Dk),
            Hmod2 = case al_truthy(NoInlineP) of
                true -> Hmod1;
                false -> xa_air_opt_h_inline_mod(xa_air_mk_mod(xa_air_mod_name(Hmod1), xa_air_mod_data(Hmod1), Fns1, xa_air_mod_attrs(Hmod1)))
            end,
            Lit2 = case al_truthy(NoInlineP) of
                true -> Lit1;
                false -> xa_air_opt_h_mv_attach_literals(Literals, xa_air_mod_funcs(Hmod2))
            end,
            Fns2 = case al_truthy(NoInlineP) of
                true -> Fns1;
                false -> xa_air_opt_par_h_fns(xa_air_mod_funcs(Hmod2), Lit2, Dk)
            end,
            PrivP = xa_air_v_has_attr_p(xa_air_mod_attrs(Hmod2), "privileged"),
            Fns = xa_air_l_fix_effects_opts(Fns2, PrivP),
            xa_air_ok(xa_air_mk_mod(xa_air_mod_name(Hmod2), xa_air_mod_data(Hmod2), Fns, xa_air_mod_attrs(Hmod2)))
    end.

%% Public AIR-H module optimizer entry point with bounded inlining enabled.
xa_air_opt_h_mod(Hmod) ->
    xa_air_opt_h_mod_opts(Hmod, nil).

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

al_eq(A, B) -> A =:= B.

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

