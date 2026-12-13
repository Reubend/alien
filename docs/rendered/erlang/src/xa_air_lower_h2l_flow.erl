% [Alien pure view (erlang) | 236 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_h2l_f64_site_p/2, xa_air_h2l_prop_param_kinds/3, xa_air_h2l_mark_inst_blkrefs/2, xa_air_h2l_mp_edges_arity_p/2, xa_air_h2l_mp_edges_vecs/2, xa_air_h2l_mp_cands/6, xa_air_h2l_mp_cset_params/3, xa_air_h2l_mp_cset/3, xa_air_h2l_mp_kind/1, xa_air_h2l_mp_int_fam_p/1, xa_air_h2l_mp_num_fam_p/1, xa_air_h2l_mp_list_fam_p/1, xa_air_h2l_mp_vec_fam_p/1, xa_air_h2l_mp_arg_kind/4, xa_air_h2l_mp_meet/2, xa_air_h2l_mp_edges_meet/6, xa_air_h2l_mp_update_params/7, xa_air_h2l_mp_pass/5, xa_air_h2l_mp_fix/5, xa_air_h2l_mp_merge/3, xa_air_h2l_prop_multi_pred/4, xa_air_h2l_is_f64_consumer_op_p/5, xa_air_h2l_is_f64_box_cand_p/8, xa_air_h2l_mark_vars_stk/3, xa_air_h2l_mark_f64_arg/10, xa_air_h2l_scan_f64_uses_insts/10, xa_air_h2l_fp_mark_edge_args/7, xa_air_h2l_fp_mark_term/7, xa_air_h2l_scan_f64_uses_blks/11, xa_air_h2l_build_elide_set/3, xa_air_h2l_localf_prune/4, xa_air_h2l_localf_prune_insts/4, xa_air_h2l_localf_prune_ops/3, xa_air_h2l_merge_maps/3, xa_air_h2l_fp_bparams/4, xa_air_h2l_fp_all_vars_p/1, xa_air_h2l_fp_args_known_p/3, xa_air_h2l_fp_cand_params/3, xa_air_h2l_fp_bad_ops/3, xa_air_h2l_fp_bin_opnd/6, xa_air_h2l_fp_scan_insts/8, xa_air_h2l_fp_edge_uses/5, xa_air_h2l_fp_scan_term/5, xa_air_h2l_fp_exit_op_p/1, xa_air_h2l_fp_term_succs/2, xa_air_h2l_fp_blk_succs/1, xa_air_h2l_fp_er_pass/5, xa_air_h2l_fp_er/4, xa_air_h2l_fp_er_reach/5, xa_air_h2l_fp_evs/3, xa_air_h2l_fp_evs_of/4, xa_air_h2l_fp_mat_bad/11, xa_air_h2l_fp_pair_bad/8, xa_air_h2l_fp_clash_all/7, xa_air_h2l_fp_clash/7, xa_air_h2l_fp_al_clash/6, xa_air_h2l_fp_al_clash1/6, xa_air_h2l_fp_resolve/4, xa_air_h2l_fp_inter/3, xa_air_h2l_fp_drop_name/3, xa_air_h2l_fp_anc_map/3, xa_air_h2l_fp_anc/3, xa_air_h2l_fp_edges/5, xa_air_h2l_fp_edges_ops/3, xa_air_h2l_fp_edge_pairs/4, xa_air_h2l_fp_rdeps/7, xa_air_h2l_fp_rdeps_pairs/4, xa_air_h2l_fp_al_get/3, xa_air_h2l_fp_al_add/4, xa_air_h2l_fp_al_pass/10, xa_air_h2l_fp_al_edge/8, xa_air_h2l_fp_al_r1/6, xa_air_h2l_fp_al_r2/9, xa_air_h2l_fp_pair_name_p/2, xa_air_h2l_fp_al_fix/9, xa_air_h2l_fp_cand_blks/7, xa_air_h2l_fp_cand_blk_ps/6, xa_air_h2l_fp_ev_bad/12, xa_air_h2l_fp_name_in_p/2, xa_air_h2l_fp_scan_blks/14, xa_air_h2l_fp_mat_cands/3, xa_air_h2l_fp_set_add/2, xa_air_h2l_fp_keep/4, xa_air_h2l_fp_prune/4, xa_air_h2l_fp_all_in_p/2, xa_air_h2l_fp_prune_fix/2, xa_air_h2l_fp_memo_fix/4, xa_air_h2l_fp_memo_pass/5, xa_air_h2l_fp_any_in_p/2, xa_air_h2l_fp_only_kept/3, xa_air_h2l_fp_names/5, xa_air_h2l_fp_block_params/4, xa_air_h2l_fp_edge_arg/4, xa_air_h2l_fp_edge_args/6, xa_air_h2l_fp_term_ops/5, xa_air_h2l_fp_close/4, xa_air_h2l_fp_mat_blk/3, xa_air_h2l_fp_mat_one/3, xa_air_h2l_insts_loop/6, xa_air_h2l_blks_loop/8, xa_air_h2l_fp_mat_vt/3, xa_air_h2l_blks_loop_term/12, xa_air_h2l_emit_shared_trap_blks/2, xa_air_h2l_vs_root/2, xa_air_h2l_vs_const_idx/3, xa_air_h2l_vs_tlen_rt_p/1, xa_air_h2l_vs_len_kt/1, xa_air_h2l_vs_tag_kt/1, xa_air_h2l_vs_kind_tags/0, xa_air_h2l_vs_tref_rt_p/1, xa_air_h2l_vs_neg_idx/3, xa_air_h2l_vs_desc/5, xa_air_h2l_vs_fbip_p/2, xa_air_h2l_vs_key/3, xa_air_h2l_vs_def_inst/3, xa_air_h2l_vs_rel/1, xa_air_h2l_vs_flip/1, xa_air_h2l_vs_raise/3, xa_air_h2l_vs_exact_key/2, xa_air_h2l_vs_set_exact/4, xa_air_h2l_vs_exact_get/3, xa_air_h2l_vs_exact_any/3, xa_air_h2l_vs_exact_any_kind/2, xa_air_h2l_vs_bound/3, xa_air_h2l_vs_cond_fact/6, xa_air_h2l_vs_edge_fact/7, xa_air_h2l_vs_cmp_truth/6, xa_air_h2l_vs_plain_cond_root/4, xa_air_h2l_vs_edge_plain/6, xa_air_h2l_vs_dyn_vec_root/2, xa_air_h2l_vs_vn_args/4, xa_air_h2l_vs_vload_slot/2, xa_air_h2l_vs_call_clobbers_p/1, xa_air_h2l_vs_vne_get/3, xa_air_h2l_vs_reuse_p/3, xa_air_h2l_vs_gen_prev/3, xa_air_h2l_vs_insts/13, xa_air_h2l_bce_mem_p/2, xa_air_h2l_bce_any_mem_p/2, xa_air_h2l_bce_union/2, xa_air_h2l_bce_class/2, xa_air_h2l_bce_put_class/3, xa_air_h2l_bce_eqlen/3, xa_air_h2l_bce_minlen_loop/3, xa_air_h2l_bce_minlen/2, xa_air_h2l_bce_add_ub/3, xa_air_h2l_bce_add_kb/3, xa_air_h2l_bce_add_ge0/2, xa_air_h2l_bce_const/3, xa_air_h2l_bce_ge0_p/5, xa_air_h2l_bce_bounded_p/2, xa_air_h2l_bce_cint/3, xa_air_h2l_bce_idx_const/5, xa_air_h2l_bce_idx_len/5, xa_air_h2l_bce_cond_fact/7, xa_air_h2l_bce_cmp_fact/10, xa_air_h2l_bce_add_fact/6, xa_air_h2l_bce_var_read/5, xa_air_h2l_bce_var_read_ops/5, xa_air_h2l_bce_inb_p/3, xa_air_h2l_bce_inst/7, xa_air_h2l_bce_induct/9, xa_air_h2l_bce_induct_params/11, xa_air_h2l_bce_induct_edges/9, xa_air_h2l_bce_induct_args/8, xa_air_h2l_bce_back_arg_p/5, xa_air_h2l_bce_obl_fail/6, xa_air_lin_ok_p/1, xa_air_lin_add_term/4, xa_air_lin_eval_stk/8, xa_air_lin_sub_ts/2, xa_air_lin_sub/3, xa_air_lin_record_ge/2, xa_air_h2l_bce_param_facts/3, xa_air_h2l_bce_param_fact_list/4, xa_air_h2l_bce_len_exact/6, xa_air_h2l_bce_kt_kind/1, xa_air_h2l_bce_kind_proven_p/4, xa_air_h2l_bce_mem_fact_p/2, xa_air_h2l_bce_deny_add/2, xa_air_h2l_vs_dom_below_p/5, xa_air_h2l_vs_fwd_edge_p/5, xa_air_h2l_vs_walk/13, xa_air_h2l_vs_fix_walk/11, xa_air_h2l_vs_analyze/5, xa_air_h2l_vs_plain_p/2, xa_air_h2l_vs_hdr_get/2, xa_air_h2l_vs_hdr/2, xa_air_h2l_vs_len_known/2, xa_air_h2l_vs_negk/2, xa_air_h2l_vs_inb_p/2, xa_air_h2l_vs_enter/2, xa_air_h2l_fuse_blocks/5, xa_air_h2l_fuse_cands/7, xa_air_h2l_fuse_cand/4, xa_air_h2l_fuse_cvars/3, xa_air_h2l_fuse_uses/5, xa_air_h2l_fuse_uses_insts/5, xa_air_h2l_fuse_count_ops/3, xa_air_h2l_fuse_keep/4, xa_air_h2l_emit_is_br/2, xa_air_h2l_emit_subtag_br/6, xa_air_h2l_vs_with/3, xa_air_h2l_vs_merge_subst/3, xa_air_h2l_vs_leave/2, xa_air_h2l_fn_with_data/2, xa_air_h2l_fn_core/3, xa_air_h2l_fn/1, xa_air_h2l_fns_loop/3, xa_air_h2l_mod/1, xa_air_lower_to_l_mod_forms/3, xa_air_lower_to_l_forms/2, xa_air_lower_to_l_text/2]).

%% Keep function-signature names reserved even in parsed AIR where only block parameters are indexed.
% local
xa_air_h2l_reserve_params(Ps, Used) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Used;
        false ->
            Name = al_car(al_car(Ps)),
            xa_air_h2l_reserve_params(
                al_cdr(Ps),
                case maps:is_key(Name, Used) of
                    true -> Used;
                    false -> xa_sb_put(Name, true, Used)
                end
            )
    end.

%% Shortlist box producers before edge kind propagation. An immediate runtime callee cannot change under SSA substitution.
xa_air_h2l_f64_site_p(Op, Args) ->
    case (Op =:= "h.f64.box") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Op =:= "call.rt") of
                true ->
                    case (is_list(Args) andalso Args =/= []) of
                        true ->
                            case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') of
                                true ->
                                    begin
                                        Callee = al_str(xa_air_v_op_arg1(al_car(Args))),
                                        case (Callee =:= "rt_b_at") of
                                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                            _ ->
                                                case (Callee =:= "rt_b_f32_vec_ref") of
                                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                    _ ->
                                                        case string_eq_at(Callee, 0, "rt_b_f64") of
                                                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                            _ ->
                                                                case (Callee =:= "rt_b_bits_to_f64") of
                                                                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                                    _ ->
                                                                        case (Callee =:= "rt_ffi_read_f64") of
                                                                            AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                                            _ ->
                                                                                case (Callee =:= "rt_ffi_read_f32") of
                                                                                    AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                                    _ ->
                                                                                        case (Callee =:= "rt_ffi_f64_dot_ptr") of
                                                                                            AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                                            _ ->
                                                                                                xa_word_rt_f64_p(Callee)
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
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Propagate known kinds (fixnum immediates or typed variables) from a single predecessor's branch
%% arguments to target block parameters.
xa_air_h2l_prop_param_kinds(Params, Args, KindMap) ->
    case ((Params =:= nil orelse Params =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> KindMap;
        false ->
            Pnm = al_nth(0, al_car(Params)),
            A = al_car(Args),
            Ak = case (xa_air_v_op_tag(A) =:= 'imm-i') of
                true -> "fix";
                false -> case (xa_air_v_op_tag(A) =:= var) of
                    true -> xa_sb_get_val(xa_air_v_op_arg1(A), KindMap);
                    false -> nil
                end
            end,
            Nkm = case ((not (Ak =:= nil orelse Ak =:= [])) andalso al_null(xa_sb_has_p(Pnm, KindMap))) of
                true -> xa_sb_put(Pnm, Ak, KindMap);
                false -> KindMap
            end,
            xa_air_h2l_prop_param_kinds(al_cdr(Params), al_cdr(Args), Nkm)
    end.

%% Propagate kinds along a non-handler block's only forward edge. Instruction-level targets may have extra edges.
% local
xa_air_h2l_prop_single_pred(Blocks, B, Nb, Emap, Irefs, KindMap) ->
    case (B >= Nb) of
        true -> KindMap;
        false ->
            Blk = al_at(Blocks, B),
            Ps = xa_air_blk_params(Blk),
            Bname = xa_air_blk_name(Blk),
            Edges = case (is_list(Ps) andalso Ps =/= []) of
                true -> maps:get(Bname, Emap, nil);
                false -> nil
            end,
            Edge = case ((is_list(Edges) andalso Edges =/= []) andalso al_null(al_cdr(Edges))) of
                true -> al_car(Edges);
                false -> nil
            end,
            Nkm = case ((is_list(Edge) andalso Edge =/= []) andalso
                (al_car(Edge) < B) andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) andalso
                (not maps:is_key(Bname, Irefs)) andalso
                (xa_list_len(Ps) =:= xa_list_len(al_cdr(Edge)))) of
                true -> xa_air_h2l_prop_param_kinds(Ps, al_cdr(Edge), KindMap);
                false -> KindMap
            end,
            xa_air_h2l_prop_single_pred(Blocks, al_wrap((B + 1)), Nb, Emap, Irefs, Nkm)
    end.

%% Record terminator edges as target -> list of (source index . arguments), including repeated switch targets.
% local
xa_air_h2l_rec_edge_args(Ops, B, Emap) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Emap;
        false ->
            Opnd = al_car(Ops),
            case (xa_air_v_op_tag(Opnd) =:= 'blk-ref') of
                true -> Tname = al_nth(1, Opnd),
                xa_air_h2l_rec_edge_args(
                    al_cdr(Ops),
                    B,
                    al_put(Emap, Tname, al_cons(al_cons(B, al_nth(2, Opnd)), maps:get(Tname, Emap, nil)))
                );
                false -> case ((is_list(Opnd) andalso Opnd =/= []) andalso (al_car(Opnd) =:= 'sw-arm')) of
                    true -> xa_air_h2l_rec_edge_args(al_cons(al_nth(2, Opnd), al_cdr(Ops)), B, Emap);
                    false -> xa_air_h2l_rec_edge_args(al_cdr(Ops), B, Emap)
                end
            end
    end.

%% Add the blocks named by blk-ref operands (bare or inside sw-arm groups) of one non-terminator instruction (catch
%% handlers, h.case arms) to `acc`.
xa_air_h2l_mark_inst_blkrefs(Ops, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            O = al_car(Ops),
            Tag = case (is_list(O) andalso O =/= []) of
                true -> al_car(O);
                false -> nil
            end,
            case (Tag =:= 'blk-ref') of
                true -> xa_air_h2l_mark_inst_blkrefs(al_cdr(Ops), xa_sb_put(al_car(al_cdr(O)), true, Acc));
                false -> case (Tag =:= 'sw-arm') of
                    true -> xa_air_h2l_mark_inst_blkrefs(al_cons(al_nth(2, O), al_cdr(Ops)), Acc);
                    false -> xa_air_h2l_mark_inst_blkrefs(al_cdr(Ops), Acc)
                end
            end
    end.

%% True iff every recorded edge passes exactly np arguments.
xa_air_h2l_mp_edges_arity_p(Edges, Np) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> true;
        false -> case (xa_list_len(al_cdr(al_car(Edges))) =:= Np) of
            true -> xa_air_h2l_mp_edges_arity_p(al_cdr(Edges), Np);
            false -> nil
        end
    end.

%% Convert recorded edge list `((src . args) ...)` into a list of argument vectors for O(1) param indexing.
xa_air_h2l_mp_edges_vecs(Edges, Acc) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_h2l_mp_edges_vecs(al_cdr(Edges), al_cons(xa_air_list_to_vec(al_cdr(al_car(Edges))), Acc))
    end.

%% Param blocks eligible for edge-based kind inference: (bname params edge-vecs) in forward block order for each
%% non-entry, non-handler block that no instruction operand names and whose recorded edges all pass one arg per param.
xa_air_h2l_mp_cands(Blocks, B, Nb, Emap, Irefs, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Blocks, B),
            Bname = xa_air_blk_name(Blk),
            Ps = xa_air_blk_params(Blk),
            Edges = xa_sb_get_val(Bname, Emap),
            Ok = case (is_list(Ps) andalso Ps =/= []) of
                true ->
                    case (is_list(Edges) andalso Edges =/= []) of
                        true ->
                            case (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) of
                                true ->
                                    case al_null(xa_sb_get_val(Bname, Irefs)) of
                                        true ->
                                            xa_air_h2l_mp_edges_arity_p(Edges, xa_list_len(Ps));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_h2l_mp_cands(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Emap,
                Irefs,
                case al_truthy(Ok) of
                    true -> al_cons([Bname, Ps, xa_air_h2l_mp_edges_vecs(Edges, nil)], Acc);
                    false -> Acc
                end
            )
    end.

%% Add the val-typed params of one candidate block that have no kind yet to the candidate set.
xa_air_h2l_mp_cset_params(Ps, KindMap, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            Pnm = al_nth(0, al_car(Ps)),
            xa_air_h2l_mp_cset_params(
                al_cdr(Ps),
                KindMap,
                case (al_truthy(xa_sb_has_p(Pnm, KindMap)) orelse (not (al_str(al_nth(1, al_car(Ps))) =:= "val"))) of
                    true -> Acc;
                    false -> xa_sb_put(Pnm, true, Acc)
                end
            )
    end.

%% Set of all not-yet-kinded params of the candidate blocks.
xa_air_h2l_mp_cset(Cands, KindMap, Acc) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> Acc;
        false ->
            xa_air_h2l_mp_cset(
                al_cdr(Cands),
                KindMap,
                xa_air_h2l_mp_cset_params(al_nth(1, al_car(Cands)), KindMap, Acc)
            )
    end.

%% Canonical name of a kind that edge-based param inference propagates (fixnums, boxed `f64`, the list family, the
%% vector family, strings, symbols, maps and typed vectors; the `str`/`sym` kind aliases of `h.check` canonicalize),
%% else nil. A param every edge feeds a boxed `f64` (an `if`/`cond` join of f64 arms, a loop-carried float) becomes an
%% `f64` param: its consumers take the inline unboxed path and `xa-air-h2l-fp-select` may unbox it entirely.
xa_air_h2l_mp_kind(K) ->
    case (K =:= "str") of
        true -> "string";
        false -> case (K =:= "sym") of
            true -> "symbol";
            false -> case ((K =:= "fix") orelse
                (K =:= "bigint") orelse
                (K =:= "int") orelse
                (K =:= "number") orelse
                (K =:= "f64") orelse
                (K =:= "pair") orelse
                (K =:= "nil") orelse
                (K =:= "list") orelse
                (K =:= "vec") orelse
                (K =:= "struct") orelse
                (K =:= "raw-f64-struct") orelse
                (K =:= "raw-i64-struct") orelse
                (K =:= "string") orelse
                (K =:= "symbol") orelse
                (K =:= "map") orelse
                (K =:= "future") orelse
                (K =:= "i64-vec") orelse
                (K =:= "f64-vec") orelse
                (K =:= "f32-vec") orelse
                (K =:= "i32-vec") orelse
                (K =:= "u8-vec")) of
                true -> K;
                false -> nil
            end
        end
    end.

%% True for the members of the integer family (`fix`, `bigint`, `int`).
xa_air_h2l_mp_int_fam_p(K) ->
    ((K =:= "fix") orelse (K =:= "bigint") orelse (K =:= "int")).

%% True for the members of the numeric family (`fix`, `bigint`, `int`, `f64`, `number`).
xa_air_h2l_mp_num_fam_p(K) ->
    case xa_air_h2l_mp_int_fam_p(K) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((K =:= "f64") orelse (K =:= "number"))
    end.

%% True for the members of the list family (`pair`, `nil`, `list`).
xa_air_h2l_mp_list_fam_p(K) ->
    ((K =:= "pair") orelse (K =:= "nil") orelse (K =:= "list")).

%% True for the members of the vector family (every one a tag-5 object with subtag 104, 120 or 152).
xa_air_h2l_mp_vec_fam_p(K) ->
    ((K =:= "vec") orelse
        (K =:= "struct") orelse
        (K =:= "raw-f64-struct") orelse
        (K =:= "raw-i64-struct")).

%% Kind of one edge argument under the current assumption: a propagated kind (`xa-air-h2l-mp-kind`; fixnum literals
%% count as "fix"), 'top (undecided candidate param) or 'none.
xa_air_h2l_mp_arg_kind(A, KindMap, Cset, Pk) ->
    Tg = xa_air_v_op_tag(A),
    case (Tg =:= 'imm-i') of
        true -> case al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(A))) of
            true -> "fix";
            false -> none
        end;
        false -> case (Tg =:= 'imm-nil') of
            true -> "nil";
            false -> case (Tg =:= var) of
                true -> Vn = xa_air_v_op_arg1(A),
                K = xa_sb_get_val(Vn, KindMap),
                case (not (K =:= nil orelse K =:= [])) of
                    true ->
                        Ck = xa_air_h2l_mp_kind(K),
                        case (Ck =:= nil orelse Ck =:= []) of
                            true -> none;
                            false -> Ck
                        end;
                    false ->
                        P = xa_sb_get_val(Vn, Pk),
                        case (not (P =:= nil orelse P =:= [])) of
                            true -> P;
                            false -> case al_truthy(xa_sb_has_p(Vn, Cset)) of
                                true -> top;
                                false -> none
                            end
                        end
                end;
                false -> none
            end
        end
    end.

%% Lattice join of edge kinds: 'top is the identity, 'none absorbs, equal kinds stay, two members of the list or vector
%% family widen to `list` or `vec`, and any other pair is 'none.
xa_air_h2l_mp_meet(Acc, K) ->
    case (K =:= top) of
        true -> Acc;
        false -> case (Acc =:= top) of
            true -> K;
            false -> case ((Acc =:= none) orelse (K =:= none)) of
                true -> none;
                false -> case (Acc =:= K) of
                    true -> Acc;
                    false -> case (al_truthy(xa_air_h2l_mp_list_fam_p(Acc)) andalso al_truthy(xa_air_h2l_mp_list_fam_p(K))) of
                        true -> "list";
                        false -> case (al_truthy(xa_air_h2l_mp_vec_fam_p(Acc)) andalso al_truthy(xa_air_h2l_mp_vec_fam_p(K))) of
                            true -> "vec";
                            false -> case (al_truthy(xa_air_h2l_mp_int_fam_p(Acc)) andalso al_truthy(xa_air_h2l_mp_int_fam_p(K))) of
                                true -> "int";
                                false -> case (al_truthy(xa_air_h2l_mp_num_fam_p(Acc)) andalso al_truthy(xa_air_h2l_mp_num_fam_p(K))) of
                                    true -> "number";
                                    false -> none
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Meet of argument j over every edge argument vector.
xa_air_h2l_mp_edges_meet(Edges, J, KindMap, Cset, Pk, Acc) ->
    case ((Edges =:= nil orelse Edges =:= []) orelse (Acc =:= none)) of
        true -> Acc;
        false ->
            xa_air_h2l_mp_edges_meet(
                al_cdr(Edges),
                J,
                KindMap,
                Cset,
                Pk,
                xa_air_h2l_mp_meet(Acc, xa_air_h2l_mp_arg_kind(al_at(al_car(Edges), J), KindMap, Cset, Pk))
            )
    end.

%% Re-evaluate the candidate params of one block; returns (pk . changed). States only descend (top -> kind -> family
%% kind -> none), so params already at `'none` are skipped immediately.
xa_air_h2l_mp_update_params(Ps, J, Edges, KindMap, Cset, Pk, Changed) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(Pk, Changed);
        false ->
            Pnm = al_nth(0, al_car(Ps)),
            case (not al_truthy(xa_sb_has_p(Pnm, Cset))) of
                true -> xa_air_h2l_mp_update_params(al_cdr(Ps), al_wrap((J + 1)), Edges, KindMap, Cset, Pk, Changed);
                false ->
                    Cur0 = xa_sb_get_val(Pnm, Pk),
                    case (Cur0 =:= none) of
                        true -> xa_air_h2l_mp_update_params(al_cdr(Ps), al_wrap((J + 1)), Edges, KindMap, Cset, Pk, Changed);
                        false ->
                            Cur = case (Cur0 =:= nil orelse Cur0 =:= []) of
                                true -> top;
                                false -> Cur0
                            end,
                            Nk = xa_air_h2l_mp_edges_meet(Edges, J, KindMap, Cset, Pk, top),
                            case ((Nk =:= top) orelse (Nk =:= Cur)) of
                                true -> xa_air_h2l_mp_update_params(al_cdr(Ps), al_wrap((J + 1)), Edges, KindMap, Cset, Pk, Changed);
                                false ->
                                    xa_air_h2l_mp_update_params(
                                        al_cdr(Ps),
                                        al_wrap((J + 1)),
                                        Edges,
                                        KindMap,
                                        Cset,
                                        xa_sb_put(Pnm, Nk, Pk),
                                        true
                                    )
                            end
                    end
            end
    end.

%% One pass over all candidate blocks; returns (pk . changed).
xa_air_h2l_mp_pass(Cands, KindMap, Cset, Pk, Changed) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> al_cons(Pk, Changed);
        false ->
            C = al_car(Cands),
            R = xa_air_h2l_mp_update_params(al_nth(1, C), 0, al_nth(2, C), KindMap, Cset, Pk, Changed),
            xa_air_h2l_mp_pass(al_cdr(Cands), KindMap, Cset, al_car(R), al_cdr(R))
    end.

%% Iterate passes to the greatest fixpoint; a run that has not converged within `iters` passes infers nothing.
xa_air_h2l_mp_fix(Cands, KindMap, Cset, Pk, Iters) ->
    R = xa_air_h2l_mp_pass(Cands, KindMap, Cset, Pk, nil),
    case al_null(al_cdr(R)) of
        true -> al_car(R);
        false -> case (Iters =< 0) of
            true -> #{};
            false -> xa_air_h2l_mp_fix(Cands, KindMap, Cset, al_car(R), al_wrap((Iters - 1)))
        end
    end.

%% Copy the params that settled on a concrete kind into the kind map.
xa_air_h2l_mp_merge(Ks, Pk, KindMap) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> KindMap;
        false ->
            K = xa_sb_get_val(al_car(Ks), Pk),
            xa_air_h2l_mp_merge(
                al_cdr(Ks),
                Pk,
                case is_list(K) of
                    true -> xa_sb_put(al_car(Ks), K, KindMap);
                    false -> KindMap
                end
            )
    end.

%% Edge-based kinds for params of multi-predecessor blocks (loop headers, joins): a param gets the join of the kinds
%% every incoming terminator edge passes, with params passed around a cycle optimistically assumed to agree until some
%% edge disagrees (`sc` is the edge pair from xa-air-h2l-scan-meta). Lets h2l drop tag checks on loop-carried typed counters,
%% accumulators and lists (a `list` param tested non-nil is a pair).
xa_air_h2l_prop_multi_pred(Blocks, Nb, Sc, KindMap) ->
    Cands = xa_air_h2l_mp_cands(Blocks, 1, Nb, al_car(Sc), al_cdr(Sc), nil),
    Cset = xa_air_h2l_mp_cset(Cands, KindMap, #{}),
    case (al_len(Cset) =:= 0) of
        true -> KindMap;
        false ->
            Pk = xa_air_h2l_mp_fix(Cands, KindMap, Cset, #{}, al_wrap((al_wrap((4 * al_len(Cset))) + 4))),
            xa_air_h2l_mp_merge(maps:keys(Pk), Pk, KindMap)
    end.

%% Classify an instruction as an inline unboxed-f64 consumer (`'unbox`, `'sqrt` (one f64 operand: `f64sqrt`,
%% `f64->bits`, `f64->int` or `int`), `'f64-to-str`, `'f64-set`, `'f64-push` (an inline float append), `'bin` or the
%% `f64-vec-axpy` / `f64-vec-scale` scalar kinds of `xa-air-h2l-f64v-sc-site`) that can read `f64-unbox-map` directly.
xa_air_h2l_is_f64_consumer_op_p(Op, Args, Dsts, Attrs, Valtbl) ->
    case ((Op =:= "h.f64.unbox") andalso
        (xa_list_len(Args) =:= 1) andalso
        (is_list(Dsts) andalso Dsts =/= []) andalso
        al_null(al_cdr(Dsts)) andalso
        (xa_air_v_op_type(al_nth(0, Args), Valtbl) =:= "val") andalso
        (xa_air_v_dst_type(al_car(Dsts)) =:= "f64")) of
        true -> unbox;
        false -> case ((Op =:= "call.rt") andalso
            (is_list(Dsts) andalso Dsts =/= []) andalso
            al_null(al_cdr(Dsts)) andalso
            al_truthy(begin
                D0ty = xa_air_v_dst_type(al_car(Dsts)),
                ((D0ty =:= nil orelse D0ty =:= []) orelse (D0ty =:= "val"))
            end) andalso
            (is_list(Args) andalso Args =/= []) andalso
            (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-sym')) of
            true -> Cname = al_str(xa_air_v_op_arg1(al_nth(0, Args))),
            Ca = xa_air_v_get_attr(Attrs, "cap"),
            case (((Ca =:= nil orelse Ca =:= []) orelse (al_str(al_cdr(Ca)) =:= "ffi")) andalso
                ((Cname =:= "rt_ffi_write_f64") orelse (Cname =:= "rt_ffi_write_f32")) andalso
                (xa_list_len(Args) =:= 4) andalso
                (not al_null(al_nth(0, al_car(Dsts)))) andalso
                (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val") andalso
                (xa_air_v_op_type(al_nth(2, Args), Valtbl) =:= "val") andalso
                (xa_air_v_op_type(al_nth(3, Args), Valtbl) =:= "val")) of
                true -> 'f64-set';
                false -> case (not (Ca =:= nil orelse Ca =:= [])) of
                    true -> nil;
                    false -> case (not al_null(xa_air_h2l_f64v_sc_site(Cname, Args, al_nth(0, al_car(Dsts)), Valtbl))) of
                        true -> al_car(xa_air_h2l_f64v_sc_site(Cname, Args, al_nth(0, al_car(Dsts)), Valtbl));
                        false -> case ((not al_null(xa_air_h2l_f64_un_lop(Cname))) andalso
                            (xa_list_len(Args) =:= 2) andalso
                            (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val")) of
                            true -> sqrt;
                            false -> case ((Cname =:= "rt_b_f64_to_str") andalso
                                (xa_list_len(Args) =:= 2) andalso
                                (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val")) of
                                true -> 'f64-to-str';
                                false -> case (((Cname =:= "rt_fbip_f64_vec_set") orelse (Cname =:= "rt_fbip_f32_vec_set")) andalso
                                    (xa_list_len(Args) =:= 4) andalso
                                    (not al_null(al_nth(0, al_car(Dsts)))) andalso
                                    (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
                                    (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val") andalso
                                    (xa_air_v_op_type(al_nth(2, Args), Valtbl) =:= "val") andalso
                                    (xa_air_v_op_type(al_nth(3, Args), Valtbl) =:= "val")) of
                                    true -> 'f64-set';
                                    false -> case al_truthy(xa_air_h2l_word_pushf_p(Cname, Args, Valtbl, al_nth(0, al_car(Dsts)))) of
                                        true -> 'f64-push';
                                        false -> case al_truthy(xa_air_h2l_word_f2b_p(Cname, Args, Valtbl, al_nth(0, al_car(Dsts)))) of
                                            true -> sqrt;
                                            false -> case al_truthy(xa_air_h2l_f2i_p(Cname, Args, Valtbl, al_nth(0, al_car(Dsts)))) of
                                                true -> sqrt;
                                                false -> case (((not al_null(xa_air_h2l_f64_bin_lop(Cname))) orelse
                                                        (not al_null(xa_air_h2l_f64_cmp_pred(Cname)))) andalso
                                                    (xa_list_len(Args) =:= 3) andalso
                                                    (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val") andalso
                                                    (xa_air_v_op_type(al_nth(2, Args), Valtbl) =:= "val")) of
                                                    true -> bin;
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
            end;
            false -> nil
        end
    end.

%% Check whether an instruction produces a boxed `f64` (`h.f64.box`, known-f64 `f64` math/sqrt, `rt_b_f64`, a
%% typed `f64-vec` element read, or `f64-vec-sum` / `f64-vec-dot`) eligible for box elision.
xa_air_h2l_is_f64_box_cand_p(Op, Args, OrigArgs, Dsts, Attrs, Valtbl, Blocks, Kmap) ->
    case (not ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts)))) of
        true -> nil;
        false ->
            D0ty = xa_air_v_dst_type(al_car(Dsts)),
            case ((Op =:= "h.f64.box") andalso
                (xa_list_len(Args) =:= 1) andalso
                (xa_air_v_op_type(al_nth(0, Args), Valtbl) =:= "f64") andalso
                ((D0ty =:= nil orelse D0ty =:= []) orelse (D0ty =:= "val")) andalso
                (xa_air_v_op_tag(al_nth(0, Args)) =:= var)) of
                true -> true;
                false -> case ((Op =:= "call.rt") andalso
                    ((D0ty =:= nil orelse D0ty =:= []) orelse (D0ty =:= "val")) andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-sym')) of
                    true -> Cname = al_str(xa_air_v_op_arg1(al_nth(0, Args))),
                    Ca = xa_air_v_get_attr(Attrs, "cap"),
                    case (((Ca =:= nil orelse Ca =:= []) orelse (al_str(al_cdr(Ca)) =:= "ffi")) andalso
                        (al_truthy(xa_air_h2l_ffi_f64_read_p(Cname, Args, Valtbl)) orelse
                            al_truthy(xa_air_h2l_ffi_f64_dot_p(Cname, Args, al_nth(0, al_car(Dsts)), Valtbl)))) of
                        true -> true;
                        false -> case (not (Ca =:= nil orelse Ca =:= [])) of
                            true -> nil;
                            false -> case al_truthy(xa_air_h2l_fma_inline_p(Cname, Args, OrigArgs, Kmap)) of
                                true -> true;
                                false -> case ((not al_null(xa_air_h2l_f64_bin_lop(Cname))) andalso
                                    (xa_list_len(Args) =:= 3) andalso
                                    (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val") andalso
                                    (xa_air_v_op_type(al_nth(2, Args), Valtbl) =:= "val")) of
                                    true -> case (al_truthy(xa_air_h2l_op_is_kind_p(al_nth(1, OrigArgs), Kmap, "f64")) orelse
                                        al_truthy(xa_air_h2l_op_is_kind_p(al_nth(1, Args), Kmap, "f64"))) of
                                        true ->
                                            case xa_air_h2l_op_is_kind_p(al_nth(2, OrigArgs), Kmap, "f64") of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    xa_air_h2l_op_is_kind_p(al_nth(2, Args), Kmap, "f64")
                                            end;
                                        false -> nil
                                    end;
                                    false -> case ((not al_null(xa_air_h2l_f64_un_lop(Cname))) andalso
                                        (xa_list_len(Args) =:= 2) andalso
                                        (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val")) of
                                        true -> case xa_air_h2l_op_is_kind_p(al_nth(1, OrigArgs), Kmap, "f64") of
                                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                            _ ->
                                                xa_air_h2l_op_is_kind_p(al_nth(1, Args), Kmap, "f64")
                                        end;
                                        false -> case (((Cname =:= "rt_b_f64") orelse (Cname =:= "rt_b_f64_i64")) andalso
                                            (xa_list_len(Args) =:= 2) andalso
                                            (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val")) of
                                            true -> true;
                                            false -> case al_truthy(xa_air_h2l_tvec_float_p(xa_air_h2l_tvec_ref_kind(Cname, Args, OrigArgs, Dsts, Attrs, Kmap, Valtbl))) of
                                                true -> true;
                                                false -> case al_truthy(xa_air_h2l_f64v_red_p(Cname, Args, al_nth(0, al_car(Dsts)), Valtbl)) of
                                                    true -> true;
                                                    false -> case al_truthy(xa_air_h2l_word_f64_p(Cname, Args, Valtbl)) of
                                                        true -> true;
                                                        false -> case al_truthy(xa_air_h2l_word_b2f_p(Cname, Args, Valtbl)) of
                                                            true -> true;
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
                    end;
                    false -> nil
                end
            end
    end.

%% Boxes of raw f64 parameters may unbox from their dominating parameter in every block.
% local
xa_air_h2l_pbox_add(Op, Dst, Args, Valtbl, Pbox) ->
    case ((Op =:= "h.f64.box") andalso
        (is_list(Args) andalso Args =/= []) andalso
        al_null(al_cdr(Args)) andalso
        (xa_air_v_op_tag(al_car(Args)) =:= var)) of
        true ->
            Name = xa_air_v_op_arg1(al_car(Args)),
            Ve = xa_air_v_val_entry(Name, Valtbl),
            case ((not (Ve =:= nil orelse Ve =:= [])) andalso
                (al_str(al_nth(1, Ve)) =:= "f64") andalso
                (al_str(al_nth(5, Ve)) =:= "param")) of
                true -> al_put(Pbox, Dst, Name);
                false -> Pbox
            end;
        false -> Pbox
    end.

%% Confirm post-propagation box-elision candidates and collect raw parameter boxes from the same shortlist.
% local
xa_air_h2l_f64_sites(Sites, Valtbl, Blocks, Subst, Kmap, DefBlk, Cands, Pbox) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> [DefBlk, Cands, Pbox];
        false ->
            Site = al_car(Sites),
            Ins = al_cdr(Site),
            Dsts = xa_air_inst_dsts(Ins),
            Dst = al_car(al_car(Dsts)),
            Op = al_str(xa_air_inst_op(Ins)),
            OrigArgs = xa_air_inst_args(Ins),
            Args = xa_air_h2l_subst_ops(OrigArgs, Subst),
            Cand = xa_air_h2l_is_f64_box_cand_p(Op, Args, OrigArgs, Dsts, xa_air_inst_attrs(Ins), Valtbl, Blocks, Kmap),
            xa_air_h2l_f64_sites(
                al_cdr(Sites),
                Valtbl,
                Blocks,
                Subst,
                Kmap,
                case al_truthy(Cand) of
                    true -> al_put(DefBlk, Dst, al_car(Site));
                    false -> DefBlk
                end,
                case al_truthy(Cand) of
                    true -> al_cons(Dst, Cands);
                    false -> Cands
                end,
                xa_air_h2l_pbox_add(Op, Dst, OrigArgs, Valtbl, Pbox)
            )
    end.

%% Mark every SSA variable (and its substitution root) referenced in arbitrary operands or terminators as
%% requiring a boxed representation.
xa_air_h2l_mark_vars_stk(Stk, Subst, MustBox) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> MustBox;
        false ->
            Opnd = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(Opnd) andalso Opnd =/= [])) of
                true -> xa_air_h2l_mark_vars_stk(Rem, Subst, MustBox);
                false ->
                    Tag = al_car(Opnd),
                    case (Tag =:= var) of
                        true -> Vn = al_nth(1, Opnd),
                        Rv = xa_air_h2l_resolve_var(Vn, Subst, 0),
                        Mb1 = xa_sb_put(Vn, true, MustBox),
                        xa_air_h2l_mark_vars_stk(
                            Rem,
                            Subst,
                            case (Rv =:= Vn) of
                                true -> Mb1;
                                false -> xa_sb_put(Rv, true, Mb1)
                            end
                        );
                        false -> case (Tag =:= 'blk-ref') of
                            true -> xa_air_h2l_mark_vars_stk(xa_append_fast(al_nth(2, Opnd), Rem), Subst, MustBox);
                            false -> case (Tag =:= 'sw-arm') of
                                true -> xa_air_h2l_mark_vars_stk(al_cons(al_nth(2, Opnd), Rem), Subst, MustBox);
                                false -> xa_air_h2l_mark_vars_stk(Rem, Subst, MustBox)
                            end
                        end
                    end
            end
    end.

%% Mark an f64 consumer operand as `must-box` if it crosses a basic-block boundary, differs from its
%% substitution alias, or pairs with a non-f64 sibling.
xa_air_h2l_mark_f64_arg(Opnd, OrigOpnd, B, OtherOp, OtherOrigOp, IsBin, DefBlk, Kmap, Pbox, MustBox) ->
    Mb0 = case ((xa_air_v_op_tag(OrigOpnd) =:= var) andalso
        ((not (xa_air_v_op_tag(Opnd) =:= var)) orelse
            (not (xa_air_v_op_arg1(OrigOpnd) =:= xa_air_v_op_arg1(Opnd))))) of
        true -> xa_sb_put(xa_air_v_op_arg1(OrigOpnd), true, MustBox);
        false -> MustBox
    end,
    case (not (xa_air_v_op_tag(Opnd) =:= var)) of
        true -> Mb0;
        false ->
            Vn = xa_air_v_op_arg1(Opnd),
            Db = xa_sb_get_val(Vn, DefBlk),
            case (((Db =:= nil orelse Db =:= []) orelse (Db > B)) andalso (not al_truthy(xa_sb_has_p(Vn, Pbox)))) of
                true -> xa_sb_put(Vn, true, Mb0);
                false -> case (al_truthy(IsBin) andalso
                    (not (al_truthy(xa_air_h2l_op_is_kind_p(OtherOrigOp, Kmap, "f64")) orelse
                        al_truthy(xa_air_h2l_op_is_kind_p(OtherOp, Kmap, "f64"))))) of
                    true -> xa_sb_put(Vn, true, Mb0);
                    false -> Mb0
                end
            end
    end.

%% Scan a block's instructions to mark every SSA value that escapes an intra-block unboxed f64 consumer
%% as `must-box`.
xa_air_h2l_scan_f64_uses_insts(Insts, I, N, B, Valtbl, Subst, DefBlk, Kmap, Pbox, MustBox) ->
    case (I >= N) of
        true -> MustBox;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Dsts = xa_air_inst_dsts(Ins),
            OrigArgs = xa_air_inst_args(Ins),
            Args = xa_air_h2l_subst_ops(OrigArgs, Subst),
            Ckind = case ((Op =:= "h.check") andalso
                al_truthy(xa_air_h2l_check_known_p(xa_air_v_op_arg1(al_nth(0, Args)), al_nth(1, Args), Kmap))) of
                true -> skip;
                false -> case ((Op =:= "call.rt") andalso
                    (is_list(Dsts) andalso Dsts =/= []) andalso
                    al_null(xa_air_v_get_attr(xa_air_inst_attrs(Ins), "cap")) andalso
                    al_truthy(xa_air_h2l_fma_inline_p(xa_air_v_callee_name(Args), Args, OrigArgs, Kmap))) of
                    true -> fma;
                    false -> xa_air_h2l_is_f64_consumer_op_p(Op, Args, Dsts, xa_air_inst_attrs(Ins), Valtbl)
                end
            end,
            Nmb = case (Ckind =:= skip) of
                true -> MustBox;
                false -> case (Ckind =:= unbox) of
                    true -> xa_air_h2l_mark_f64_arg(
                        al_nth(0, Args),
                        al_nth(0, OrigArgs),
                        B,
                        nil,
                        nil,
                        nil,
                        DefBlk,
                        Kmap,
                        Pbox,
                        MustBox
                    );
                    false -> case (Ckind =:= sqrt) of
                        true -> xa_air_h2l_mark_f64_arg(
                            al_nth(1, Args),
                            al_nth(1, OrigArgs),
                            B,
                            nil,
                            nil,
                            nil,
                            DefBlk,
                            Kmap,
                            Pbox,
                            MustBox
                        );
                        false -> case (Ckind =:= 'f64-to-str') of
                            true -> xa_air_h2l_mark_f64_arg(
                                al_nth(1, Args),
                                al_nth(1, OrigArgs),
                                B,
                                nil,
                                nil,
                                nil,
                                DefBlk,
                                Kmap,
                                Pbox,
                                MustBox
                            );
                            false -> case (Ckind =:= 'f64-set') of
                                true -> Mb1 = xa_air_h2l_mark_vars_stk([al_nth(1, OrigArgs), al_nth(2, OrigArgs)], Subst, MustBox),
                                xa_air_h2l_mark_f64_arg(
                                    al_nth(3, Args),
                                    al_nth(3, OrigArgs),
                                    B,
                                    nil,
                                    nil,
                                    nil,
                                    DefBlk,
                                    Kmap,
                                    Pbox,
                                    Mb1
                                );
                                false -> case (Ckind =:= 'f64-push') of
                                    true -> Mb1_1 = xa_air_h2l_mark_vars_stk([al_nth(1, OrigArgs)], Subst, MustBox),
                                    xa_air_h2l_mark_f64_arg(
                                        al_nth(2, Args),
                                        al_nth(2, OrigArgs),
                                        B,
                                        nil,
                                        nil,
                                        nil,
                                        DefBlk,
                                        Kmap,
                                        Pbox,
                                        Mb1_1
                                    );
                                    false -> case ((Ckind =:= 'f64-sc1') orelse (Ckind =:= 'f64-sc2')) of
                                        true -> Si = xa_air_h2l_f64v_sc_idx(Ckind),
                                        xa_air_h2l_mark_f64_arg(
                                            al_nth(Si, Args),
                                            al_nth(Si, OrigArgs),
                                            B,
                                            nil,
                                            nil,
                                            nil,
                                            DefBlk,
                                            Kmap,
                                            Pbox,
                                            xa_air_h2l_mark_vars_stk(xa_air_h2l_f64v_sc_rest(Ckind, OrigArgs), Subst, MustBox)
                                        );
                                        false -> case (Ckind =:= fma) of
                                            true -> xa_air_h2l_mark_fma_args(al_cdr(Args), al_cdr(OrigArgs), B, DefBlk, Kmap, Pbox, MustBox);
                                            false -> case (Ckind =:= bin) of
                                                true -> Mb1_2 = xa_air_h2l_mark_f64_arg(
                                                    al_nth(1, Args),
                                                    al_nth(1, OrigArgs),
                                                    B,
                                                    al_nth(2, Args),
                                                    al_nth(2, OrigArgs),
                                                    true,
                                                    DefBlk,
                                                    Kmap,
                                                    Pbox,
                                                    MustBox
                                                ),
                                                xa_air_h2l_mark_f64_arg(
                                                    al_nth(2, Args),
                                                    al_nth(2, OrigArgs),
                                                    B,
                                                    al_nth(1, Args),
                                                    al_nth(1, OrigArgs),
                                                    true,
                                                    DefBlk,
                                                    Kmap,
                                                    Pbox,
                                                    Mb1_2
                                                );
                                                false -> xa_air_h2l_mark_vars_stk(OrigArgs, Subst, MustBox)
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end,
            xa_air_h2l_scan_f64_uses_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                Valtbl,
                Subst,
                DefBlk,
                Kmap,
                Pbox,
                Nmb
            )
    end.

%% Mark the edge arguments of one `blk-ref` as `must-box`, except an argument defined in this block `b` that flows into
%% an unboxed f64 parameter (`conv`): its raw value is still in the block's `f64-unbox-map` at the terminator.
xa_air_h2l_fp_mark_edge_args(Args, Qs, B, Subst, DefBlk, Conv, MustBox) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> MustBox;
        false ->
            A = al_car(Args),
            Q = case (is_list(Qs) andalso Qs =/= []) of
                true -> al_car(Qs);
                false -> nil
            end,
            Rv = case (xa_air_v_op_tag(A) =:= var) of
                true -> xa_air_h2l_resolve_var(xa_air_v_op_arg1(A), Subst, 0);
                false -> nil
            end,
            Db = case (Rv =:= nil orelse Rv =:= []) of
                true -> nil;
                false -> xa_sb_get_val(Rv, DefBlk)
            end,
            Keep = case (not (Rv =:= nil orelse Rv =:= [])) of
                true ->
                    case (is_list(Q) andalso Q =/= []) of
                        true ->
                            case al_truthy(xa_sb_has_p(al_nth(0, Q), Conv)) of
                                true ->
                                    ((not (Db =:= nil orelse Db =:= [])) andalso (Db =< B));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_h2l_fp_mark_edge_args(
                al_cdr(Args),
                case (is_list(Qs) andalso Qs =/= []) of
                    true -> al_cdr(Qs);
                    false -> nil
                end,
                B,
                Subst,
                DefBlk,
                Conv,
                case al_truthy(Keep) of
                    true -> MustBox;
                    false -> xa_air_h2l_mark_vars_stk([A], Subst, MustBox)
                end
            )
    end.

%% Mark terminator operands as `must-box` (see `xa-air-h2l-fp-mark-edge-args` for edges into unboxed f64 params).
xa_air_h2l_fp_mark_term(Ops, B, Subst, DefBlk, Conv, Bpm, MustBox) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> MustBox;
        false ->
            O = al_car(Ops),
            case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'blk-ref')) of
                true -> xa_air_h2l_fp_mark_term(
                    al_cdr(Ops),
                    B,
                    Subst,
                    DefBlk,
                    Conv,
                    Bpm,
                    xa_air_h2l_fp_mark_edge_args(
                        al_nth(2, O),
                        xa_sb_get_val(al_nth(1, O), Bpm),
                        B,
                        Subst,
                        DefBlk,
                        Conv,
                        MustBox
                    )
                );
                false -> case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'sw-arm')) of
                    true -> xa_air_h2l_fp_mark_term(al_cons(al_nth(2, O), al_cdr(Ops)), B, Subst, DefBlk, Conv, Bpm, MustBox);
                    false -> xa_air_h2l_fp_mark_term(
                        al_cdr(Ops),
                        B,
                        Subst,
                        DefBlk,
                        Conv,
                        Bpm,
                        xa_air_h2l_mark_vars_stk([O], Subst, MustBox)
                    )
                end
            end
    end.

%% Scan all instructions and terminators of a function to compute the complete `must-box` set for f64
%% box-elision analysis.
xa_air_h2l_scan_f64_uses_blks(Blocks, B, Nb, Valtbl, Subst, DefBlk, Kmap, Conv, Bpm, Pbox, MustBox) ->
    case (B >= Nb) of
        true -> MustBox;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Mb1 = xa_air_h2l_scan_f64_uses_insts(
                Insts,
                0,
                al_len(Insts),
                B,
                Valtbl,
                Subst,
                DefBlk,
                Kmap,
                Pbox,
                MustBox
            ),
            Term = xa_air_blk_term(Blk),
            Mb2 = case (Term =:= nil orelse Term =:= []) of
                true -> Mb1;
                false -> case (al_len(Conv) =:= 0) of
                    true -> xa_air_h2l_mark_vars_stk(xa_air_term_args(Term), Subst, Mb1);
                    false -> xa_air_h2l_fp_mark_term(xa_air_term_args(Term), B, Subst, DefBlk, Conv, Bpm, Mb1)
                end
            end,
            xa_air_h2l_scan_f64_uses_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Valtbl,
                Subst,
                DefBlk,
                Kmap,
                Conv,
                Bpm,
                Pbox,
                Mb2
            )
    end.

%% Subtract `must-box` variables from box-elision candidates to form the final `elide-box-set`.
% -spec xa_air_h2l_build_elide_set(xa_air_l_str_list(), xa_air_l_str_set(), xa_air_l_str_set()) -> xa_air_l_str_set().
xa_air_h2l_build_elide_set(Cands, MustBox, Acc) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> Acc;
        false ->
            V = al_car(Cands),
            xa_air_h2l_build_elide_set(
                al_cdr(Cands),
                MustBox,
                case maps:is_key(V, MustBox) of
                    true -> Acc;
                    false -> al_put(Acc, V, true)
                end
            )
    end.

%% For converted loop edges, preserve the same-block test even when substitution roots are not box candidates.
% local
xa_air_h2l_single_def_blocks(Blocks, B, Nb, Insts, I, N, Acc) ->
    case (I < N) of
        true -> Ds = xa_air_inst_dsts(al_at(Insts, I)),
        xa_air_h2l_single_def_blocks(
            Blocks,
            B,
            Nb,
            Insts,
            al_wrap((I + 1)),
            N,
            case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> al_put(Acc, al_car(al_car(Ds)), al_wrap((B - 1)));
                false -> Acc
            end
        );
        false -> case (B >= Nb) of
            true -> Acc;
            false -> V = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_h2l_single_def_blocks(Blocks, al_wrap((B + 1)), Nb, V, 0, al_len(V), Acc)
        end
    end.

%% Compute the subset of box candidates whose uses can consume their unboxed representations; `mb0` holds the box
%% producers that keep their box regardless (one value two box events could share, see `xa-air-h2l-fp-mat-bad`).
% local
xa_air_h2l_f64_elide_set(Blocks, Nb, Valtbl, Subst, Kmap, Conv, Bpm, Info, Mb0) ->
    Cands = al_nth(1, Info),
    case (Cands =:= nil orelse Cands =:= []) of
        true -> #{};
        false ->
            Defs = case (al_len(Conv) =:= 0) of
                true -> al_car(Info);
                false -> xa_air_h2l_single_def_blocks(Blocks, 0, Nb, nil, 0, 0, #{})
            end,
            Mb = xa_air_h2l_scan_f64_uses_blks(
                Blocks,
                0,
                Nb,
                Valtbl,
                Subst,
                Defs,
                Kmap,
                Conv,
                Bpm,
                al_nth(2, Info),
                Mb0
            ),
            xa_air_h2l_build_elide_set(Cands, Mb, #{})
    end.

%% Drop candidates used by an instruction or terminator of another block.
xa_air_h2l_localf_prune(Blocks, B, Nb, Cands) ->
    case (B >= Nb) of
        true -> Cands;
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            C1 = xa_air_h2l_localf_prune_insts(xa_air_blk_insts(Blk), 0, B, Cands),
            xa_air_h2l_localf_prune(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                case (Term =:= nil orelse Term =:= []) of
                    true -> C1;
                    false -> xa_air_h2l_localf_prune_ops(xa_air_term_args(Term), B, C1)
                end
            )
    end.

%% Prune over one block's instruction operands.
xa_air_h2l_localf_prune_insts(Insts, I, B, Cands) ->
    case (I >= al_len(Insts)) of
        true -> Cands;
        false ->
            xa_air_h2l_localf_prune_insts(
                Insts,
                al_wrap((I + 1)),
                B,
                xa_air_h2l_localf_prune_ops(xa_air_inst_args(al_at(Insts, I)), B, Cands)
            )
    end.

%% Prune over an operand list (nested `blk-ref`/`sw-arm` arguments included).
xa_air_h2l_localf_prune_ops(Ops, B, Cands) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Cands;
        false ->
            O = al_car(Ops),
            case (not (is_list(O) andalso O =/= [])) of
                true -> xa_air_h2l_localf_prune_ops(al_cdr(Ops), B, Cands);
                false -> case (al_car(O) =:= var) of
                    true -> Db = xa_sb_get_val(al_nth(1, O), Cands),
                    xa_air_h2l_localf_prune_ops(
                        al_cdr(Ops),
                        B,
                        case ((Db =:= nil orelse Db =:= []) orelse (Db =:= B)) of
                            true -> Cands;
                            false -> maps:remove(al_nth(1, O), Cands)
                        end
                    );
                    false -> case (al_car(O) =:= 'blk-ref') of
                        true -> xa_air_h2l_localf_prune_ops(xa_append_fast(al_nth(2, O), al_cdr(Ops)), B, Cands);
                        false -> case (al_car(O) =:= 'sw-arm') of
                            true -> xa_air_h2l_localf_prune_ops(al_cons(al_nth(2, O), al_cdr(Ops)), B, Cands);
                            false -> xa_air_h2l_localf_prune_ops(al_cdr(Ops), B, Cands)
                        end
                    end
                end
            end
    end.

%% Union of two `name -> raw` maps (entries of `b` win).
xa_air_h2l_merge_maps(Ks, B, A) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> A;
        false -> xa_air_h2l_merge_maps(al_cdr(Ks), B, xa_sb_put(al_car(Ks), xa_sb_get_val(al_car(Ks), B), A))
    end.

%% Map block names to their AIR-H parameter lists (edge positions -> target parameters).
xa_air_h2l_fp_bparams(Blocks, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Blk = al_at(Blocks, B),
            xa_air_h2l_fp_bparams(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_sb_put(xa_air_blk_name(Blk), xa_air_blk_params(Blk), Acc)
            )
    end.

%% True when an operand list holds only SSA variables.
xa_air_h2l_fp_all_vars_p(Ops) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false -> case (xa_air_v_op_tag(al_car(Ops)) =:= var) of
            true -> xa_air_h2l_fp_all_vars_p(al_cdr(Ops));
            false -> nil
        end
    end.

%% Every edge passes one variable per parameter. An edge argument is unboxed before its terminator, so a conditional
%% edge (`br`/`switch`) loads it even on the untaken path: there, every argument of an `f64` parameter must itself be a
%% known `f64` (as edge-based inference proves for a join of f64 arms); an unconditional `jump` may rely on the target
%% parameter's own fact.
% local
xa_air_h2l_fp_edges_ok_p(Edges, Ps, Blocks, Kmap) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> true;
        false ->
            Edge = al_car(Edges),
            Args = al_cdr(Edge),
            Term = xa_air_blk_term(al_at(Blocks, al_car(Edge))),
            case (xa_list_len(Args) =:= xa_list_len(Ps)) of
                true ->
                    case al_truthy(xa_air_h2l_fp_all_vars_p(Args)) of
                        true ->
                            case ((al_str(xa_air_term_op(Term)) =:= "jump") orelse
                                al_truthy(xa_air_h2l_fp_args_known_p(Args, Ps, Kmap))) of
                                true ->
                                    xa_air_h2l_fp_edges_ok_p(al_cdr(Edges), Ps, Blocks, Kmap);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when every edge argument bound to an `f64`-kind parameter is a known `f64` variable.
xa_air_h2l_fp_args_known_p(Args, Ps, Kmap) ->
    case ((Args =:= nil orelse Args =:= []) orelse (Ps =:= nil orelse Ps =:= [])) of
        true -> true;
        false -> case ((xa_sb_get_val(al_nth(0, al_car(Ps)), Kmap) =:= "f64") andalso
            (not (xa_sb_get_val(xa_air_v_op_arg1(al_car(Args)), Kmap) =:= "f64"))) of
            true -> nil;
            false -> xa_air_h2l_fp_args_known_p(al_cdr(Args), al_cdr(Ps), Kmap)
        end
    end.

%% Add a block's `val` parameters whose kind is `f64` to the candidate set.
xa_air_h2l_fp_cand_params(Ps, Kmap, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            P = al_car(Ps),
            xa_air_h2l_fp_cand_params(
                al_cdr(Ps),
                Kmap,
                case ((al_str(al_nth(1, P)) =:= "val") andalso (xa_sb_get_val(al_nth(0, P), Kmap) =:= "f64")) of
                    true -> xa_sb_put(al_nth(0, P), true, Acc);
                    false -> Acc
                end
            )
    end.

%% Candidate parameters of non-entry, non-handler blocks (loop headers, and joins of two or more edges: a block with a
%% single incoming edge only renames its argument) that no instruction operand names and whose incoming edges all
%% pass one variable per parameter (see `xa-air-h2l-fp-edges-ok-p`).
% local
xa_air_h2l_fp_cands(Blocks, B, Nb, Emap, Irefs, Kmap, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Blk = al_at(Blocks, B),
            Bname = xa_air_blk_name(Blk),
            Ps = xa_air_blk_params(Blk),
            Attrs = xa_air_blk_attrs(Blk),
            Edges = xa_sb_get_val(Bname, Emap),
            Ok = case (is_list(Ps) andalso Ps =/= []) of
                true ->
                    case (is_list(Edges) andalso Edges =/= []) of
                        true ->
                            case (al_truthy(xa_air_v_has_attr_p(Attrs, "loop-header")) orelse al_pairp(al_cdr(Edges))) of
                                true ->
                                    case (not al_truthy(xa_air_v_has_attr_p(Attrs, "handler"))) of
                                        true ->
                                            case al_null(xa_sb_get_val(Bname, Irefs)) of
                                                true ->
                                                    xa_air_h2l_fp_edges_ok_p(Edges, Ps, Blocks, Kmap);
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
            xa_air_h2l_fp_cands(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Emap,
                Irefs,
                Kmap,
                case al_truthy(Ok) of
                    true -> xa_air_h2l_fp_cand_params(Ps, Kmap, Acc);
                    false -> Acc
                end
            )
    end.

%% Mark every candidate variable occurring anywhere in an operand stack (nested `blk-ref`/`sw-arm` included) as bad.
xa_air_h2l_fp_bad_ops(Stk, Cands, Bad) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Bad;
        false ->
            O = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(O) andalso O =/= [])) of
                true -> xa_air_h2l_fp_bad_ops(Rem, Cands, Bad);
                false -> case (al_car(O) =:= var) of
                    true -> xa_air_h2l_fp_bad_ops(
                        Rem,
                        Cands,
                        case al_truthy(xa_sb_has_p(al_nth(1, O), Cands)) of
                            true -> xa_sb_put(al_nth(1, O), true, Bad);
                            false -> Bad
                        end
                    );
                    false -> case (al_car(O) =:= 'blk-ref') of
                        true -> xa_air_h2l_fp_bad_ops(xa_append_fast(al_nth(2, O), Rem), Cands, Bad);
                        false -> case (al_car(O) =:= 'sw-arm') of
                            true -> xa_air_h2l_fp_bad_ops(al_cons(al_nth(2, O), Rem), Cands, Bad);
                            false -> xa_air_h2l_fp_bad_ops(Rem, Cands, Bad)
                        end
                    end
                end
            end
    end.

%% A candidate operand of a binary f64 op stays raw only when the other operand is known f64 (else the op's cold
%% runtime fallback would need the box).
xa_air_h2l_fp_bin_opnd(Opnd, Other, OtherOrig, Cands, Kmap, Bad) ->
    case ((xa_air_v_op_tag(Opnd) =:= var) andalso
        al_truthy(xa_sb_has_p(xa_air_v_op_arg1(Opnd), Cands)) andalso
        (not (al_truthy(xa_air_h2l_op_is_kind_p(Other, Kmap, "f64")) orelse
            al_truthy(xa_air_h2l_op_is_kind_p(OtherOrig, Kmap, "f64"))))) of
        true -> xa_sb_put(xa_air_v_op_arg1(Opnd), true, Bad);
        false -> Bad
    end.

%% Scan one block's instructions: candidates are fine as inline f64 consumer operands, bad anywhere else (a refinement
%% the H->L substitution collapses is no use; a narrowing one stays an instruction reading the box).
xa_air_h2l_fp_scan_insts(Insts, I, N, Subst, Valtbl, Cands, Kmap, Bad) ->
    case (I >= N) of
        true -> Bad;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            OrigArgs = xa_air_inst_args(Ins),
            Args = xa_air_h2l_subst_ops(OrigArgs, Subst),
            Ck = case ((Op =:= "h.check") andalso
                al_truthy(xa_air_h2l_check_known_p(xa_air_v_op_arg1(al_nth(0, Args)), al_nth(1, Args), Kmap))) of
                true -> skip;
                false -> case (not (Op =:= "h.refine")) of
                    true -> xa_air_h2l_is_f64_consumer_op_p(Op, Args, xa_air_inst_dsts(Ins), xa_air_inst_attrs(Ins), Valtbl);
                    false -> case al_truthy(xa_air_h2l_refine_narrows_p(OrigArgs, Kmap)) of
                        true -> nil;
                        false -> skip
                    end
                end
            end,
            Nbad = case ((Ck =:= skip) orelse (Ck =:= unbox) orelse (Ck =:= sqrt) orelse (Ck =:= 'f64-to-str')) of
                true -> Bad;
                false -> case (Ck =:= 'f64-set') of
                    true -> xa_air_h2l_fp_bad_ops([al_nth(1, Args), al_nth(2, Args)], Cands, Bad);
                    false -> case ((Ck =:= 'f64-sc1') orelse (Ck =:= 'f64-sc2')) of
                        true -> xa_air_h2l_fp_bad_ops(xa_air_h2l_f64v_sc_rest(Ck, Args), Cands, Bad);
                        false -> case (Ck =:= bin) of
                            true -> xa_air_h2l_fp_bin_opnd(
                                al_nth(2, Args),
                                al_nth(1, Args),
                                al_nth(1, OrigArgs),
                                Cands,
                                Kmap,
                                xa_air_h2l_fp_bin_opnd(al_nth(1, Args), al_nth(2, Args), al_nth(2, OrigArgs), Cands, Kmap, Bad)
                            );
                            false -> xa_air_h2l_fp_bad_ops(Args, Cands, Bad)
                        end
                    end
                end
            end,
            xa_air_h2l_fp_scan_insts(Insts, al_wrap((I + 1)), N, Subst, Valtbl, Cands, Kmap, Nbad)
    end.

%% Record the edge uses of one `blk-ref`: a candidate passed to a candidate parameter depends on it, to anything
%% else it is bad. Returns `(bad . deps)`.
xa_air_h2l_fp_edge_uses(Args, Qs, Cands, Bad, Deps) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(Bad, Deps);
        false ->
            A = al_car(Args),
            Q = case (is_list(Qs) andalso Qs =/= []) of
                true -> al_car(Qs);
                false -> nil
            end,
            V = case (xa_air_v_op_tag(A) =:= var) of
                true -> xa_air_v_op_arg1(A);
                false -> nil
            end,
            case ((V =:= nil orelse V =:= []) orelse (not al_truthy(xa_sb_has_p(V, Cands)))) of
                true -> xa_air_h2l_fp_edge_uses(
                    al_cdr(Args),
                    case (is_list(Qs) andalso Qs =/= []) of
                        true -> al_cdr(Qs);
                        false -> nil
                    end,
                    Cands,
                    Bad,
                    Deps
                );
                false -> case ((is_list(Q) andalso Q =/= []) andalso al_truthy(xa_sb_has_p(al_nth(0, Q), Cands))) of
                    true -> xa_air_h2l_fp_edge_uses(
                        al_cdr(Args),
                        al_cdr(Qs),
                        Cands,
                        Bad,
                        xa_sb_put(V, al_cons(al_nth(0, Q), xa_sb_get_val(V, Deps)), Deps)
                    );
                    false -> xa_air_h2l_fp_edge_uses(
                        al_cdr(Args),
                        case (is_list(Qs) andalso Qs =/= []) of
                            true -> al_cdr(Qs);
                            false -> nil
                        end,
                        Cands,
                        xa_sb_put(V, true, Bad),
                        Deps
                    )
                end
            end
    end.

%% Scan terminator operands: edges via `xa-air-h2l-fp-edge-uses`, a lone candidate under `ret` is fine, anything else
%% bad. Returns `(bad . deps)`.
xa_air_h2l_fp_scan_term(Ops, Cands, Bpm, Bad, Deps) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> al_cons(Bad, Deps);
        false ->
            O = al_car(Ops),
            case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'blk-ref')) of
                true -> R = xa_air_h2l_fp_edge_uses(al_nth(2, O), xa_sb_get_val(al_nth(1, O), Bpm), Cands, Bad, Deps),
                xa_air_h2l_fp_scan_term(al_cdr(Ops), Cands, Bpm, al_car(R), al_cdr(R));
                false -> case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'sw-arm')) of
                    true -> xa_air_h2l_fp_scan_term(al_cons(al_nth(2, O), al_cdr(Ops)), Cands, Bpm, Bad, Deps);
                    false -> xa_air_h2l_fp_scan_term(al_cdr(Ops), Cands, Bpm, xa_air_h2l_fp_bad_ops([O], Cands, Bad), Deps)
                end
            end
    end.

%% True for a terminator that leaves the function (`ret`, `tailcall`, `trap`).
xa_air_h2l_fp_exit_op_p(Top) ->
    ((Top =:= "ret") orelse (Top =:= "tailcall") orelse (Top =:= "trap")).

%% Names of the blocks a terminator's operands branch to (`blk-ref`, also inside `sw-arm`).
xa_air_h2l_fp_term_succs(Ops, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false -> case (al_pairp(al_car(Ops)) andalso (al_car(al_car(Ops)) =:= 'blk-ref')) of
            true -> xa_air_h2l_fp_term_succs(al_cdr(Ops), al_cons(al_nth(1, al_car(Ops)), Acc));
            false -> case (al_pairp(al_car(Ops)) andalso (al_car(al_car(Ops)) =:= 'sw-arm')) of
                true -> xa_air_h2l_fp_term_succs(al_cons(al_nth(2, al_car(Ops)), al_cdr(Ops)), Acc);
                false -> xa_air_h2l_fp_term_succs(al_cdr(Ops), Acc)
            end
        end
    end.

%% Successor names of a block (its terminator's branch targets).
xa_air_h2l_fp_blk_succs(Blk) ->
    Term = xa_air_blk_term(Blk),
    case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_h2l_fp_term_succs(xa_air_term_args(Term), nil)
    end.

%% One backward pass adding to the final region `er` each block that leaves the function or (unless `exits-only`)
%% only branches into `er`. Returns `(er . changed)`.
xa_air_h2l_fp_er_pass(Blocks, B, ExitsOnly, Er, Changed) ->
    case (B < 0) of
        true -> al_cons(Er, Changed);
        false ->
            Blk = al_at(Blocks, B),
            Bname = xa_air_blk_name(Blk),
            Term = xa_air_blk_term(Blk),
            Top = case (Term =:= nil orelse Term =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Term))
            end,
            InP = case (not (Term =:= nil orelse Term =:= [])) of
                true ->
                    case (not al_truthy(xa_sb_has_p(Bname, Er))) of
                        true ->
                            case xa_air_h2l_fp_exit_op_p(Top) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case (not al_truthy(ExitsOnly)) of
                                        true ->
                                            case ((Top =:= "jump") orelse (Top =:= "br") orelse (Top =:= "switch")) of
                                                true ->
                                                    xa_air_h2l_fp_all_in_p(xa_air_h2l_fp_blk_succs(Blk), Er);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_h2l_fp_er_pass(
                Blocks,
                al_wrap((B - 1)),
                ExitsOnly,
                case al_truthy(InP) of
                    true -> xa_sb_put(Bname, true, Er);
                    false -> Er
                end,
                case Changed of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> InP end
            )
    end.

%% Final region: the blocks from which every path leaves the function without re-entering a cycle (least fixpoint of
%% `xa-air-h2l-fp-er-pass`), so each runs at most once per call. With instruction-level edges (`irefs`: `h.case` arms)
%% the terminators miss successors, so only the exit blocks themselves qualify.
xa_air_h2l_fp_er(Blocks, Nb, Irefs, Er) ->
    R = xa_air_h2l_fp_er_pass(Blocks, al_wrap((Nb - 1)), (al_len(Irefs) > 0), Er, nil),
    case (al_truthy(al_cdr(R)) andalso (al_len(Irefs) =:= 0)) of
        true -> xa_air_h2l_fp_er(Blocks, Nb, Irefs, al_car(R));
        false -> al_car(R)
    end.

%% The final-region blocks reachable from the names of `stk`, as a set.
xa_air_h2l_fp_er_reach(Stk, Blocks, Bidx, Er, Seen) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Seen;
        false -> case (al_truthy(xa_sb_has_p(al_car(Stk), Seen)) orelse
            (not al_truthy(xa_sb_has_p(al_car(Stk), Er))) orelse
            al_null(maps:get(al_car(Stk), Bidx, nil))) of
            true -> xa_air_h2l_fp_er_reach(al_cdr(Stk), Blocks, Bidx, Er, Seen);
            false -> xa_air_h2l_fp_er_reach(
                xa_rev_prepend(
                    xa_air_h2l_fp_blk_succs(al_at(Blocks, maps:get(al_car(Stk), Bidx, nil))),
                    al_cdr(Stk)
                ),
                Blocks,
                Bidx,
                Er,
                xa_sb_put(al_car(Stk), true, Seen)
            )
        end
    end.

%% Box events of block `b`: the candidates its top re-boxes (`mat`) and the candidate its single-value `ret` returns
%% (`r1`). Each event boxes its value afresh when the value's memo is `nil` (its box was elided).
xa_air_h2l_fp_evs(B, Mat, R1) ->
    Ms = xa_sb_get_val(B, Mat),
    Rv = xa_sb_get_val(B, R1),
    case ((Rv =:= nil orelse Rv =:= []) orelse al_truthy(xa_air_h2l_fp_name_in_p(Rv, Ms))) of
        true -> Ms;
        false -> al_cons(Rv, Ms)
    end.

%% Box events of every block of `bs`, prepended to `acc`.
xa_air_h2l_fp_evs_of(Bs, Mat, R1, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Acc;
        false ->
            xa_air_h2l_fp_evs_of(
                al_cdr(Bs),
                Mat,
                R1,
                xa_append_fast(xa_air_h2l_fp_evs(al_car(Bs), Mat, R1), Acc)
            )
    end.

%% Keep one box per value on every path: resolve each two box events of one path (two of one block, or one of block
%% `u` and one of a final-region block `u` reaches; `us` are the event blocks) that may box one elided value. `anc`
%% maps each event candidate to its final-region ancestry and `al` holds the loop-region may-alias facts. Returns
%% `acc`, `(bad . mbox)`.
xa_air_h2l_fp_mat_bad(Us, Mat, R1, Anc, Al, Cands, Ercs, Blocks, Bidx, Er, Acc) ->
    case (Us =:= nil orelse Us =:= []) of
        true -> Acc;
        false ->
            Evs = xa_air_h2l_fp_evs(al_car(Us), Mat, R1),
            Rs = maps:keys(xa_air_h2l_fp_er_reach(
    xa_air_h2l_fp_blk_succs(al_at(Blocks, maps:get(al_car(Us), Bidx, nil))),
    Blocks,
    Bidx,
    Er,
    #{}
)),
            xa_air_h2l_fp_mat_bad(
                al_cdr(Us),
                Mat,
                R1,
                Anc,
                Al,
                Cands,
                Ercs,
                Blocks,
                Bidx,
                Er,
                xa_air_h2l_fp_pair_bad(Evs, Evs, xa_air_h2l_fp_evs_of(Rs, Mat, R1, nil), Anc, Al, Cands, Ercs, Acc)
            )
    end.

%% Resolve each event of `ps` against every other event of its block (`evs`) and every event of a later block
%% (`later`, where the same candidate counts too).
xa_air_h2l_fp_pair_bad(Ps, Evs, Later, Anc, Al, Cands, Ercs, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            xa_air_h2l_fp_pair_bad(
                al_cdr(Ps),
                Evs,
                Later,
                Anc,
                Al,
                Cands,
                Ercs,
                xa_air_h2l_fp_clash_all(
                    al_car(Ps),
                    xa_air_h2l_fp_drop_name(al_car(Ps), Evs, Later),
                    Anc,
                    Al,
                    Cands,
                    Ercs,
                    Acc
                )
            )
    end.

%% Resolve the events of `p` and of each name of `qs`.
xa_air_h2l_fp_clash_all(P, Qs, Anc, Al, Cands, Ercs, Acc) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> Acc;
        false ->
            xa_air_h2l_fp_clash_all(
                P,
                al_cdr(Qs),
                Anc,
                Al,
                Cands,
                Ercs,
                xa_air_h2l_fp_clash(P, al_car(Qs), Anc, Al, Cands, Ercs, Acc)
            )
    end.

%% Resolve two box events of `p` and `q`: when `q` is `p` the candidate stays boxed (`bad`, as before), else the
%% shared final-region ancestry and the origins of each loop-region alias between an ancestor of each keep their box
%% (`xa-air-h2l-fp-resolve`).
xa_air_h2l_fp_clash(P, Q, Anc, Al, Cands, Ercs, Acc) ->
    Pm = xa_sb_get_val(P, Anc),
    Ap = case (Pm =:= nil orelse Pm =:= []) of
        true -> [P];
        false -> maps:keys(Pm)
    end,
    Aq = case al_null(xa_sb_get_val(Q, Anc)) of
        true -> xa_sb_put(Q, true, #{});
        false -> xa_sb_get_val(Q, Anc)
    end,
    case (P =:= Q) of
        true -> al_cons(xa_sb_put(P, true, al_car(Acc)), al_cdr(Acc));
        false ->
            xa_air_h2l_fp_al_clash(
                Ap,
                maps:keys(Aq),
                Al,
                Cands,
                Ercs,
                xa_air_h2l_fp_resolve(xa_air_h2l_fp_inter(Ap, Aq, nil), Cands, Ercs, Acc)
            )
    end.

%% Resolve the origins of each loop-region alias between a name of `us` and a name of `vs`.
xa_air_h2l_fp_al_clash(Us, Vs, Al, Cands, Ercs, Acc) ->
    case (Us =:= nil orelse Us =:= []) of
        true -> Acc;
        false ->
            xa_air_h2l_fp_al_clash(
                al_cdr(Us),
                Vs,
                Al,
                Cands,
                Ercs,
                xa_air_h2l_fp_al_clash1(al_car(Us), Vs, Al, Cands, Ercs, Acc)
            )
    end.

%% Resolve the origins of each loop-region alias between `u` and a name of `vs`.
xa_air_h2l_fp_al_clash1(U, Vs, Al, Cands, Ercs, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Acc;
        false ->
            Os = xa_air_h2l_fp_al_get(Al, U, al_car(Vs)),
            xa_air_h2l_fp_al_clash1(
                U,
                al_cdr(Vs),
                Al,
                Cands,
                Ercs,
                case (Os =:= nil orelse Os =:= []) of
                    true -> Acc;
                    false -> xa_air_h2l_fp_resolve(maps:keys(Os), Cands, Ercs, Acc)
                end
            )
    end.

%% Give a box to each possible origin of a shared elided value among `xs`: a box producer keeps its box (`mbox`) and
%% a candidate defined outside the final region stays boxed (`bad`); a final-region candidate needs nothing, since
%% its own origins are among `xs` and it then carries their box as its memo. `acc` is `(bad . mbox)`.
xa_air_h2l_fp_resolve(Xs, Cands, Ercs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (not al_truthy(xa_sb_has_p(al_car(Xs), Cands))) of
            true -> xa_air_h2l_fp_resolve(
                al_cdr(Xs),
                Cands,
                Ercs,
                al_cons(al_car(Acc), xa_sb_put(al_car(Xs), true, al_cdr(Acc)))
            );
            false -> case al_truthy(xa_sb_has_p(al_car(Xs), Ercs)) of
                true -> xa_air_h2l_fp_resolve(al_cdr(Xs), Cands, Ercs, Acc);
                false -> xa_air_h2l_fp_resolve(
                    al_cdr(Xs),
                    Cands,
                    Ercs,
                    al_cons(xa_sb_put(al_car(Xs), true, al_car(Acc)), al_cdr(Acc))
                )
            end
        end
    end.

%% The names of `xs` that set `m` holds, prepended to `acc`.
xa_air_h2l_fp_inter(Xs, M, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case al_truthy(xa_sb_has_p(al_car(Xs), M)) of
            true -> xa_air_h2l_fp_inter(al_cdr(Xs), M, al_cons(al_car(Xs), Acc));
            false -> xa_air_h2l_fp_inter(al_cdr(Xs), M, Acc)
        end
    end.

%% The names of `xs` other than `p`, prepended to `acc`.
xa_air_h2l_fp_drop_name(P, Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (P =:= al_car(Xs)) of
            true -> xa_air_h2l_fp_drop_name(P, al_cdr(Xs), Acc);
            false -> xa_air_h2l_fp_drop_name(P, al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Map each name of `ps` to its ancestor set along the reverse nil-flow edges `rdeps` (itself included).
xa_air_h2l_fp_anc_map(Ps, Rdeps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> case al_truthy(xa_sb_has_p(al_car(Ps), Acc)) of
            true -> xa_air_h2l_fp_anc_map(al_cdr(Ps), Rdeps, Acc);
            false -> xa_air_h2l_fp_anc_map(
                al_cdr(Ps),
                Rdeps,
                xa_sb_put(al_car(Ps), xa_air_h2l_fp_anc([al_car(Ps)], Rdeps, #{}), Acc)
            )
        end
    end.

%% The names reachable from the names of `stk` along `rdeps`, as a set.
xa_air_h2l_fp_anc(Stk, Rdeps, Seen) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Seen;
        false -> case al_truthy(xa_sb_has_p(al_car(Stk), Seen)) of
            true -> xa_air_h2l_fp_anc(al_cdr(Stk), Rdeps, Seen);
            false -> xa_air_h2l_fp_anc(
                xa_rev_prepend(xa_sb_get_val(al_car(Stk), Rdeps), al_cdr(Stk)),
                Rdeps,
                xa_sb_put(al_car(Stk), true, Seen)
            )
        end
    end.

%% Edge records `(src dst args)` of the function: source and target block names and the argument operands after
%% `subst`.
xa_air_h2l_fp_edges(Blocks, B, Nb, Subst, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            xa_air_h2l_fp_edges(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Subst,
                case (Term =:= nil orelse Term =:= []) of
                    true -> Acc;
                    false ->
                        xa_air_h2l_fp_edges_ops(
                            xa_air_h2l_subst_ops(xa_air_term_args(Term), Subst),
                            xa_air_blk_name(Blk),
                            Acc
                        )
                end
            )
    end.

%% Add the edges of a terminator's `blk-ref`/`sw-arm` operands leaving block `sn`.
xa_air_h2l_fp_edges_ops(Ops, Sn, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false -> case (al_pairp(al_car(Ops)) andalso (al_car(al_car(Ops)) =:= 'blk-ref')) of
            true -> xa_air_h2l_fp_edges_ops(
                al_cdr(Ops),
                Sn,
                al_cons([Sn, al_nth(1, al_car(Ops)), al_nth(2, al_car(Ops))], Acc)
            );
            false -> case (al_pairp(al_car(Ops)) andalso (al_car(al_car(Ops)) =:= 'sw-arm')) of
                true -> xa_air_h2l_fp_edges_ops(al_cons(al_nth(2, al_car(Ops)), al_cdr(Ops)), Sn, Acc);
                false -> xa_air_h2l_fp_edges_ops(al_cdr(Ops), Sn, Acc)
            end
        end
    end.

%% `(param . arg)` pairs of one edge for the target parameters `ps` that are candidates with a variable argument,
%% prepended to `acc`.
xa_air_h2l_fp_edge_pairs(Ps, Args, Cands, Acc) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> Acc;
        false ->
            xa_air_h2l_fp_edge_pairs(
                al_cdr(Ps),
                al_cdr(Args),
                Cands,
                case (al_truthy(xa_sb_has_p(al_nth(0, al_car(Ps)), Cands)) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                    true -> al_cons(al_cons(al_nth(0, al_car(Ps)), xa_air_v_op_arg1(al_car(Args))), Acc);
                    false -> Acc
                end
            )
    end.

%% Reverse nil-flow edges into final-region blocks, `q -> (v ...)`: a value `v` that may carry a `nil` memo (`ncap`:
%% a candidate or an elidable box producer) passed to candidate parameter `q`, unless the source block re-boxes `v`
%% first (it then passes that box as the memo). These blocks run at most once per call, so the edges are exact.
xa_air_h2l_fp_rdeps(Es, Bpm, Er, Cands, Ncap, Mat, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Acc;
        false ->
            E = al_car(Es),
            xa_air_h2l_fp_rdeps(
                al_cdr(Es),
                Bpm,
                Er,
                Cands,
                Ncap,
                Mat,
                case al_truthy(xa_sb_has_p(al_nth(1, E), Er)) of
                    true ->
                        xa_air_h2l_fp_rdeps_pairs(
                            xa_air_h2l_fp_edge_pairs(xa_sb_get_val(al_nth(1, E), Bpm), al_nth(2, E), Cands, nil),
                            Ncap,
                            xa_sb_get_val(al_nth(0, E), Mat),
                            Acc
                        );
                    false -> Acc
                end
            )
    end.

%% Add the nil-flow `(param . arg)` pairs of one edge (`rb`: the candidates its source block re-boxes).
xa_air_h2l_fp_rdeps_pairs(Prs, Ncap, Rb, Acc) ->
    case (Prs =:= nil orelse Prs =:= []) of
        true -> Acc;
        false -> case (al_truthy(xa_sb_has_p(al_cdr(al_car(Prs)), Ncap)) andalso
            (not al_truthy(xa_air_h2l_fp_name_in_p(al_cdr(al_car(Prs)), Rb)))) of
            true -> xa_air_h2l_fp_rdeps_pairs(
                al_cdr(Prs),
                Ncap,
                Rb,
                xa_sb_put(
                    al_car(al_car(Prs)),
                    al_cons(al_cdr(al_car(Prs)), xa_sb_get_val(al_car(al_car(Prs)), Acc)),
                    Acc
                )
            );
            false -> xa_air_h2l_fp_rdeps_pairs(al_cdr(Prs), Ncap, Rb, Acc)
        end
    end.

%% Origin set recorded for the may-alias fact of `x` and `y` in `al`, or nil.
xa_air_h2l_fp_al_get(Al, X, Y) ->
    xa_sb_get_val(Y, xa_sb_get_val(X, Al)).

%% Add origin set `os` to the symmetric may-alias fact of `x` and `y`; returns `(al . changed)`.
xa_air_h2l_fp_al_add(Al, X, Y, Os) ->
    Old = xa_air_h2l_fp_al_get(Al, X, Y),
    Nw = xa_air_h2l_fp_set_add(
        maps:keys(Os),
        case (Old =:= nil orelse Old =:= []) of
            true -> #{};
            false -> Old
        end
    ),
    case ((not (Old =:= nil orelse Old =:= [])) andalso (al_len(Nw) =:= al_len(Old))) of
        true -> [Al];
        false ->
            Al1 = xa_sb_put(X, xa_sb_put(Y, Nw, xa_sb_get_val(X, Al)), Al),
            al_cons(xa_sb_put(Y, xa_sb_put(X, Nw, xa_sb_get_val(Y, Al1)), Al1), true)
    end.

%% One pass of the loop-region may-alias analysis over the edges `es` into non-final blocks. Values that may carry a
%% `nil` memo alias (hold one elided box at once) as follows: two candidate parameters of the target when their edge
%% arguments are one value or alias, and a parameter and a value live at the target (defined in a strict dominator,
%% `dmap`) when its argument is or aliases that value. A fresh box producer of the loop body aliases nothing older,
%% so a parameter shifted into another one (the previous best kept as runner-up) is not an alias. Each fact records
%% the origins of the shared box. Returns `(al . changed)`.
xa_air_h2l_fp_al_pass(Es, Bpm, Er, Cands, Ncap, Dmap, Blkidx, Idom, Al, Changed) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> al_cons(Al, Changed);
        false ->
            Tn = al_nth(1, al_car(Es)),
            Prs = case al_truthy(xa_sb_has_p(Tn, Er)) of
                true -> nil;
                false -> xa_air_h2l_fp_edge_pairs(xa_sb_get_val(Tn, Bpm), al_nth(2, al_car(Es)), Cands, nil)
            end,
            R = xa_air_h2l_fp_al_edge(Prs, Prs, Ncap, Dmap, maps:get(Tn, Blkidx, nil), Idom, Al, nil),
            xa_air_h2l_fp_al_pass(
                al_cdr(Es),
                Bpm,
                Er,
                Cands,
                Ncap,
                Dmap,
                Blkidx,
                Idom,
                al_car(R),
                case Changed of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(R) end
            )
    end.

%% Apply both alias rules to each `(param . arg)` pair of `ps` (`prs`: all pairs of the edge into block index `ti`).
xa_air_h2l_fp_al_edge(Ps, Prs, Ncap, Dmap, Ti, Idom, Al, Changed) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(Al, Changed);
        false ->
            Y = al_car(al_car(Ps)),
            A = al_cdr(al_car(Ps)),
            R1 = xa_air_h2l_fp_al_r1(Y, A, Prs, Ncap, Al, Changed),
            Am = xa_sb_get_val(A, al_car(R1)),
            Zs = case (not al_truthy(xa_sb_has_p(A, Ncap))) of
                true -> nil;
                false -> case (Am =:= nil orelse Am =:= []) of
                    true -> [A];
                    false -> al_cons(A, maps:keys(Am))
                end
            end,
            R2 = xa_air_h2l_fp_al_r2(Y, A, Zs, Prs, Dmap, Ti, Idom, al_car(R1), al_cdr(R1)),
            xa_air_h2l_fp_al_edge(al_cdr(Ps), Prs, Ncap, Dmap, Ti, Idom, al_car(R2), al_cdr(R2))
    end.

%% Rule 1: parameter `y` (argument `a`) aliases each other parameter of the edge whose argument is `a` or aliases it.
xa_air_h2l_fp_al_r1(Y, A, Qs, Ncap, Al, Changed) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> al_cons(Al, Changed);
        false ->
            A2 = al_cdr(al_car(Qs)),
            Os = case (Y =:= al_car(al_car(Qs))) of
                true -> nil;
                false -> case (A =:= A2) of
                    true -> case al_truthy(xa_sb_has_p(A, Ncap)) of
                        true -> xa_sb_put(A, true, #{});
                        false -> nil
                    end;
                    false -> xa_air_h2l_fp_al_get(Al, A, A2)
                end
            end,
            R = case (Os =:= nil orelse Os =:= []) of
                true -> [Al];
                false -> xa_air_h2l_fp_al_add(Al, Y, al_car(al_car(Qs)), Os)
            end,
            xa_air_h2l_fp_al_r1(
                Y,
                A,
                al_cdr(Qs),
                Ncap,
                al_car(R),
                case Changed of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(R) end
            )
    end.

%% Rule 2: parameter `y` (argument `a`) aliases each value of `zs` (`a` itself, then the values aliasing it) that is
%% live at the target: not one of its parameters (`prs`) and defined in a strict dominator of block index `ti`.
xa_air_h2l_fp_al_r2(Y, A, Zs, Prs, Dmap, Ti, Idom, Al, Changed) ->
    case (Zs =:= nil orelse Zs =:= []) of
        true -> al_cons(Al, Changed);
        false ->
            Z = al_car(Zs),
            D = xa_sb_get_val(Z, Dmap),
            Os = case ((D =:= nil orelse D =:= []) orelse
                (Ti =:= nil orelse Ti =:= []) orelse
                (D =:= Ti) orelse
                (not al_truthy(xa_air_v_dom_p(D, Ti, Idom))) orelse
                al_truthy(xa_air_h2l_fp_pair_name_p(Z, Prs))) of
                true -> nil;
                false -> case (Z =:= A) of
                    true -> xa_sb_put(A, true, #{});
                    false -> xa_air_h2l_fp_al_get(Al, A, Z)
                end
            end,
            R = case (Os =:= nil orelse Os =:= []) of
                true -> [Al];
                false -> xa_air_h2l_fp_al_add(Al, Y, Z, Os)
            end,
            xa_air_h2l_fp_al_r2(
                Y,
                A,
                al_cdr(Zs),
                Prs,
                Dmap,
                Ti,
                Idom,
                al_car(R),
                case Changed of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(R) end
            )
    end.

%% True when `z` is the parameter of some `(param . arg)` pair of `prs`.
xa_air_h2l_fp_pair_name_p(Z, Prs) ->
    case (Prs =:= nil orelse Prs =:= []) of
        true -> nil;
        false -> case (Z =:= al_car(al_car(Prs))) of
            true -> true;
            false -> xa_air_h2l_fp_pair_name_p(Z, al_cdr(Prs))
        end
    end.

%% The loop-region may-alias facts: `xa-air-h2l-fp-al-pass` iterated to its fixpoint (facts and origins only grow).
xa_air_h2l_fp_al_fix(Es, Bpm, Er, Cands, Ncap, Dmap, Blkidx, Idom, Al) ->
    R = xa_air_h2l_fp_al_pass(Es, Bpm, Er, Cands, Ncap, Dmap, Blkidx, Idom, Al, nil),
    case al_truthy(al_cdr(R)) of
        true -> xa_air_h2l_fp_al_fix(Es, Bpm, Er, Cands, Ncap, Dmap, Blkidx, Idom, al_car(R));
        false -> al_car(R)
    end.

%% Block index of each candidate parameter, added to `dmap` (which holds the box producers' blocks), and the set of
%% candidates whose block is in the final region. Returns `(dmap . ercs)`.
xa_air_h2l_fp_cand_blks(Blocks, B, Nb, Cands, Er, Dmap, Ercs) ->
    case (B >= Nb) of
        true -> al_cons(Dmap, Ercs);
        false ->
            Blk = al_at(Blocks, B),
            R = xa_air_h2l_fp_cand_blk_ps(
                xa_air_blk_params(Blk),
                B,
                xa_sb_has_p(xa_air_blk_name(Blk), Er),
                Cands,
                Dmap,
                Ercs
            ),
            xa_air_h2l_fp_cand_blks(Blocks, al_wrap((B + 1)), Nb, Cands, Er, al_car(R), al_cdr(R))
    end.

%% Record the candidates among one block's parameters `ps` (block index `b`, final region when `in-er`).
xa_air_h2l_fp_cand_blk_ps(Ps, B, InEr, Cands, Dmap, Ercs) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(Dmap, Ercs);
        false -> case al_truthy(xa_sb_has_p(al_nth(0, al_car(Ps)), Cands)) of
            true -> xa_air_h2l_fp_cand_blk_ps(
                al_cdr(Ps),
                B,
                InEr,
                Cands,
                xa_sb_put(al_nth(0, al_car(Ps)), B, Dmap),
                case al_truthy(InEr) of
                    true -> xa_sb_put(al_nth(0, al_car(Ps)), true, Ercs);
                    false -> Ercs
                end
            );
            false -> xa_air_h2l_fp_cand_blk_ps(al_cdr(Ps), B, InEr, Cands, Dmap, Ercs)
        end
    end.

%% Resolve the box events of the event blocks `us` (`xa-air-h2l-fp-mat-bad`); `pdef` maps each elidable box producer to
%% its block. Returns `(bad . mbox)`: `bad` extended with the candidates that stay boxed, and the producers that keep
%% their box.
xa_air_h2l_fp_ev_bad(Us, Mat, R1, Blocks, Nb, Blkidx, Bpm, Er, Subst, Cands, Pdef, Bad) ->
    Es = xa_air_h2l_fp_edges(Blocks, 0, Nb, Subst, nil),
    Ncap = xa_air_h2l_fp_set_add(maps:keys(Pdef), xa_air_h2l_fp_set_add(maps:keys(Cands), #{})),
    Cb = xa_air_h2l_fp_cand_blks(
        Blocks,
        0,
        Nb,
        Cands,
        Er,
        xa_air_h2l_merge_maps(maps:keys(Pdef), Pdef, #{}),
        #{}
    ),
    Anc = xa_air_h2l_fp_anc_map(
        xa_air_h2l_fp_evs_of(Us, Mat, R1, nil),
        xa_air_h2l_fp_rdeps(Es, Bpm, Er, Cands, Ncap, Mat, #{}),
        #{}
    ),
    Al = xa_air_h2l_fp_al_fix(
        Es,
        Bpm,
        Er,
        Cands,
        Ncap,
        al_car(Cb),
        Blkidx,
        al_nth(2, xa_air_opt_blks_pri(Blocks, Blkidx)),
        #{}
    ),
    xa_air_h2l_fp_mat_bad(
        Us,
        Mat,
        R1,
        Anc,
        Al,
        Cands,
        al_cdr(Cb),
        Blocks,
        Blkidx,
        Er,
        al_cons(Bad, #{})
    ).

%% True when name `p` occurs in list `xs`.
xa_air_h2l_fp_name_in_p(P, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (P =:= al_car(Xs)) of
            true -> true;
            false -> xa_air_h2l_fp_name_in_p(P, al_cdr(Xs))
        end
    end.

%% Scan every block for candidate uses, returning `(bad deps rets mat r1)`: `rets` holds the candidates a single-value
%% `ret` returns, `r1` maps each such block to the candidate it returns, and `mat` maps each final-region (`er`) block
%% to the candidates it uses boxed. Such a block runs at most once per call, so it re-boxes the raw value there (once,
%% reusing the memo) instead of keeping the parameter boxed on every iteration.
xa_air_h2l_fp_scan_blks(Blocks, B, Nb, Subst, Valtbl, Cands, Kmap, Bpm, Er, Bad, Deps, Rets, Mat, R1) ->
    case (B >= Nb) of
        true -> [Bad, Deps, Rets, Mat, R1];
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_h2l_subst_ops(xa_air_term_args(Term), Subst)
            end,
            Top = case (Term =:= nil orelse Term =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Term))
            end,
            ExitP = xa_sb_has_p(xa_air_blk_name(Blk), Er),
            Bad1 = xa_air_h2l_fp_scan_insts(
                Insts,
                0,
                al_len(Insts),
                Subst,
                Valtbl,
                Cands,
                Kmap,
                case al_truthy(ExitP) of
                    true -> #{};
                    false -> Bad
                end
            ),
            Ret1 = ((Top =:= "ret") andalso
                (is_list(Targs) andalso Targs =/= []) andalso
                al_null(al_cdr(Targs)) andalso
                (xa_air_v_op_tag(al_car(Targs)) =:= var)),
            Rv = case al_truthy(Ret1) of
                true -> xa_air_v_op_arg1(al_car(Targs));
                false -> nil
            end,
            R = case (Term =:= nil orelse Term =:= []) of
                true -> al_cons(Bad1, Deps);
                false -> case al_truthy(Ret1) of
                    true -> al_cons(Bad1, Deps);
                    false -> case ((Top =:= "jump") orelse (Top =:= "br") orelse (Top =:= "switch")) of
                        true -> xa_air_h2l_fp_scan_term(Targs, Cands, Bpm, Bad1, Deps);
                        false -> al_cons(xa_air_h2l_fp_bad_ops(Targs, Cands, Bad1), Deps)
                    end
                end
            end,
            Bm = case al_truthy(ExitP) of
                true -> al_car(R);
                false -> nil
            end,
            xa_air_h2l_fp_scan_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Subst,
                Valtbl,
                Cands,
                Kmap,
                Bpm,
                Er,
                case al_truthy(ExitP) of
                    true -> Bad;
                    false -> al_car(R)
                end,
                al_cdr(R),
                case al_truthy(Ret1) of
                    true -> xa_sb_put(Rv, true, Rets);
                    false -> Rets
                end,
                case ((Bm =:= nil orelse Bm =:= []) orelse (al_len(Bm) =:= 0)) of
                    true -> Mat;
                    false -> xa_sb_put(xa_air_blk_name(Blk), maps:keys(Bm), Mat)
                end,
                case (al_truthy(Ret1) andalso al_truthy(xa_sb_has_p(Rv, Cands))) of
                    true -> xa_sb_put(xa_air_blk_name(Blk), Rv, R1);
                    false -> R1
                end
            )
    end.

%% Add every candidate some exit block re-boxes to the set `acc` (those parameters carry a memo).
xa_air_h2l_fp_mat_cands(Ks, Mat, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> xa_air_h2l_fp_mat_cands(al_cdr(Ks), Mat, xa_air_h2l_fp_set_add(xa_sb_get_val(al_car(Ks), Mat), Acc))
    end.

%% Add the names of a list to a set.
xa_air_h2l_fp_set_add(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_air_h2l_fp_set_add(al_cdr(Xs), xa_sb_put(al_car(Xs), true, Acc))
    end.

%% Candidates that are neither bad nor (transitively) passed to a dropped candidate parameter.
xa_air_h2l_fp_keep(Names, Bad, Deps, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            xa_air_h2l_fp_keep(
                al_cdr(Names),
                Bad,
                Deps,
                case al_truthy(xa_sb_has_p(al_car(Names), Bad)) of
                    true -> Acc;
                    false -> xa_sb_put(al_car(Names), true, Acc)
                end
            )
    end.

%% Drop every kept candidate with a dependency outside the kept set; returns `(set . changed)`.
xa_air_h2l_fp_prune(Names, Deps, Keep, Changed) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Keep, Changed);
        false ->
            V = al_car(Names),
            Ds = xa_sb_get_val(V, Deps),
            Ok = xa_air_h2l_fp_all_in_p(Ds, Keep),
            case (al_truthy(Ok) orelse (not al_truthy(xa_sb_has_p(V, Keep)))) of
                true -> xa_air_h2l_fp_prune(al_cdr(Names), Deps, Keep, Changed);
                false -> xa_air_h2l_fp_prune(al_cdr(Names), Deps, maps:remove(V, Keep), true)
            end
    end.

%% True when every name of a list is in set `m`.
xa_air_h2l_fp_all_in_p(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(xa_sb_has_p(al_car(Xs), M)) of
            true -> xa_air_h2l_fp_all_in_p(al_cdr(Xs), M);
            false -> nil
        end
    end.

%% Iterate `xa-air-h2l-fp-prune` to its fixpoint (each pass removes at least one name, so it terminates).
xa_air_h2l_fp_prune_fix(Deps, Keep) ->
    R = xa_air_h2l_fp_prune(maps:keys(Keep), Deps, Keep, nil),
    case al_truthy(al_cdr(R)) of
        true -> xa_air_h2l_fp_prune_fix(Deps, al_car(R));
        false -> al_car(R)
    end.

%% Selected parameters that need a memo: those returned by a `ret`, and (transitively) those passed to one that does.
xa_air_h2l_fp_memo_fix(Names, Deps, Keep, Memo) ->
    R = xa_air_h2l_fp_memo_pass(Names, Deps, Keep, Memo, nil),
    case al_truthy(al_cdr(R)) of
        true -> xa_air_h2l_fp_memo_fix(Names, Deps, Keep, al_car(R));
        false -> al_car(R)
    end.

%% One propagation pass of `xa-air-h2l-fp-memo-fix`; returns `(memo . changed)`.
xa_air_h2l_fp_memo_pass(Names, Deps, Keep, Memo, Changed) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Memo, Changed);
        false ->
            V = al_car(Names),
            case (al_truthy(xa_sb_has_p(V, Memo)) orelse
                (not al_truthy(xa_sb_has_p(V, Keep))) orelse
                (not al_truthy(xa_air_h2l_fp_any_in_p(xa_sb_get_val(V, Deps), Memo)))) of
                true -> xa_air_h2l_fp_memo_pass(al_cdr(Names), Deps, Keep, Memo, Changed);
                false -> xa_air_h2l_fp_memo_pass(al_cdr(Names), Deps, Keep, xa_sb_put(V, true, Memo), true)
            end
    end.

%% True when some name of a list is in set `m`.
xa_air_h2l_fp_any_in_p(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_sb_has_p(al_car(Xs), M)) of
            true -> true;
            false -> xa_air_h2l_fp_any_in_p(al_cdr(Xs), M)
        end
    end.

%% Kept members of a candidate set.
xa_air_h2l_fp_only_kept(Names, Keep, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            xa_air_h2l_fp_only_kept(
                al_cdr(Names),
                Keep,
                case al_truthy(xa_sb_has_p(al_car(Names), Keep)) of
                    true -> xa_sb_put(al_car(Names), true, Acc);
                    false -> Acc
                end
            )
    end.

%% The f64 block parameters to unbox, the subset needing a memo (returned or re-boxed by an exit block), the
%% block-parameter index, the exit-block re-box map and the box producers that must keep their box (see
%% `xa-air-h2l-fp-mat-bad`; `pdef` maps each elidable producer to its block). Build the index only when at least one
%% candidate needs edge-use analysis, and run the box-event analysis only when some block boxes a candidate (`us`).
% local
xa_air_h2l_fp_select(Blocks, Nb, Blkidx, Escan, Kmap, Subst, Valtbl, Pdef) ->
    Cands = xa_air_h2l_fp_cands(Blocks, 1, Nb, al_car(Escan), al_cdr(Escan), Kmap, #{}),
    case (al_len(Cands) =:= 0) of
        true -> [Cands, #{}, nil, #{}, #{}];
        false ->
            Bpm = xa_air_h2l_fp_bparams(Blocks, 0, Nb, #{}),
            Er = xa_air_h2l_fp_er(Blocks, Nb, al_cdr(Escan), #{}),
            R = xa_air_h2l_fp_scan_blks(Blocks, 0, Nb, Subst, Valtbl, Cands, Kmap, Bpm, Er, #{}, #{}, #{}, #{}, #{}),
            Deps = al_nth(1, R),
            Mat = al_nth(3, R),
            R1 = al_nth(4, R),
            Us = maps:keys(xa_air_h2l_fp_set_add(maps:keys(R1), xa_air_h2l_fp_set_add(maps:keys(Mat), #{}))),
            Bm = case (Us =:= nil orelse Us =:= []) of
                true -> al_cons(al_nth(0, R), #{});
                false -> xa_air_h2l_fp_ev_bad(Us, Mat, R1, Blocks, Nb, Blkidx, Bpm, Er, Subst, Cands, Pdef, al_nth(0, R))
            end,
            Keep = xa_air_h2l_fp_prune_fix(Deps, xa_air_h2l_fp_keep(maps:keys(Cands), al_car(Bm), Deps, #{})),
            Names = maps:keys(Keep),
            Need = xa_air_h2l_fp_mat_cands(maps:keys(Mat), Mat, al_nth(2, R)),
            [
                Keep,
                xa_air_h2l_fp_memo_fix(Names, Deps, Keep, xa_air_h2l_fp_only_kept(maps:keys(Need), Keep, #{})),
                Bpm,
                Mat,
                al_cdr(Bm)
            ]
    end.

%% Assign fresh raw `f64` names (and memo `val` names where `memo` asks) to each selected parameter: returns
%% `((conv . seed) . st)` with `conv`: name -> (raw . memo-or-nil) and `seed`: name -> raw (the `f64-unbox-map` every
%% block starts with).
xa_air_h2l_fp_names(Names, Memo, Conv, Seed, St) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(al_cons(Conv, Seed), St);
        false ->
            Rr = xa_air_h2l_fresh_val(St),
            Mr = case al_truthy(xa_sb_has_p(al_car(Names), Memo)) of
                true -> xa_air_h2l_fresh_val(al_cdr(Rr));
                false -> al_cons(nil, al_cdr(Rr))
            end,
            xa_air_h2l_fp_names(
                al_cdr(Names),
                Memo,
                xa_sb_put(al_car(Names), al_cons(al_car(Rr), al_car(Mr)), Conv),
                xa_sb_put(al_car(Names), al_car(Rr), Seed),
                al_cdr(Mr)
            )
    end.

%% Rewrite a block's parameters: each selected one becomes its raw `f64` parameter, and the memo `val` parameters are
%% appended in order.
xa_air_h2l_fp_block_params(Ps, Conv, Pacc, Macc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> xa_append_fast(lists:reverse(Pacc), lists:reverse(Macc));
        false ->
            P = al_car(Ps),
            C = xa_sb_get_val(al_nth(0, P), Conv),
            case (C =:= nil orelse C =:= []) of
                true -> xa_air_h2l_fp_block_params(al_cdr(Ps), Conv, al_cons(P, Pacc), Macc);
                false ->
                    xa_air_h2l_fp_block_params(
                        al_cdr(Ps),
                        Conv,
                        al_cons([al_car(C), "f64", nil], Pacc),
                        case al_null(al_cdr(C)) of
                            true -> Macc;
                            false -> al_cons([al_cdr(C), "val", nil], Macc)
                        end
                    )
            end
    end.

%% Raw f64 operand and (when `want-memo`) memo operand for edge argument `a` into a selected parameter: a selected
%% parameter forwards its own pair; a value with a live unboxed register passes it (memo `nil` when its box was elided,
%% else the box); any other (known f64) value is loaded. Returns `((raw . memo) . st)`.
xa_air_h2l_fp_edge_arg(A, Conv, WantMemo, St) ->
    V = xa_air_v_op_arg1(A),
    C = xa_sb_get_val(V, Conv),
    Uv = xa_sb_get_val(V, xa_air_h2l_st_f64map(St)),
    case (not (C =:= nil orelse C =:= [])) of
        true -> al_cons(al_cons([var, al_car(C)], case al_truthy(WantMemo) of
    true -> [var, al_cdr(C)];
    false -> nil
end), St);
        false -> case ((not (Uv =:= nil orelse Uv =:= [])) andalso
            al_truthy(xa_sb_has_p(V, xa_air_h2l_st_elidebox(St)))) of
            true -> case al_truthy(WantMemo) of
                true ->
                    Nr = xa_air_h2l_emit_fresh("val", "h.const", [['imm-nil']], St),
                    al_cons([[var, Uv] | [var, al_car(Nr)]], al_cdr(Nr));
                false -> al_cons([[var, Uv]], St)
            end;
            false -> case (not (Uv =:= nil orelse Uv =:= [])) of
                true -> al_cons(al_cons([var, Uv], A), St);
                false -> Lr = xa_air_h2l_emit_fresh("f64", "l.load", [['imm-type', "f64"], A, ['imm-i', 3]], St),
                al_cons(al_cons([var, al_car(Lr)], A), al_cdr(Lr))
            end
        end
    end.

%% Rewrite the arguments of one edge into a block with selected parameters (memo arguments appended in order).
%% Returns `(args . st)`.
xa_air_h2l_fp_edge_args(Args, Qs, Conv, Racc, Macc, St) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(xa_append_fast(lists:reverse(Racc), lists:reverse(Macc)), St);
        false ->
            A = al_car(Args),
            Q = case (is_list(Qs) andalso Qs =/= []) of
                true -> al_car(Qs);
                false -> nil
            end,
            case ((is_list(Q) andalso Q =/= []) andalso al_truthy(xa_sb_has_p(al_nth(0, Q), Conv))) of
                true ->
                    Wm = (not al_null(al_cdr(xa_sb_get_val(al_nth(0, Q), Conv)))),
                    R = xa_air_h2l_fp_edge_arg(A, Conv, Wm, St),
                    xa_air_h2l_fp_edge_args(
                        al_cdr(Args),
                        al_cdr(Qs),
                        Conv,
                        al_cons(al_car(al_car(R)), Racc),
                        case al_truthy(Wm) of
                            true -> al_cons(al_cdr(al_car(R)), Macc);
                            false -> Macc
                        end,
                        al_cdr(R)
                    );
                false ->
                    xa_air_h2l_fp_edge_args(
                        al_cdr(Args),
                        case (is_list(Qs) andalso Qs =/= []) of
                            true -> al_cdr(Qs);
                            false -> nil
                        end,
                        Conv,
                        al_cons(A, Racc),
                        Macc,
                        St
                    )
            end
    end.

%% Rewrite the `blk-ref`/`sw-arm` operands of a terminator for targets with selected parameters. Returns `(ops . st)`.
xa_air_h2l_fp_term_ops(Ops, Conv, Bpm, Acc, St) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> al_cons(lists:reverse(Acc), St);
        false ->
            O = al_car(Ops),
            case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'blk-ref')) of
                true -> R = xa_air_h2l_fp_edge_args(al_nth(2, O), xa_sb_get_val(al_nth(1, O), Bpm), Conv, nil, nil, St),
                xa_air_h2l_fp_term_ops(
                    al_cdr(Ops),
                    Conv,
                    Bpm,
                    al_cons(['blk-ref', al_nth(1, O), al_car(R)], Acc),
                    al_cdr(R)
                );
                false -> case ((is_list(O) andalso O =/= []) andalso
                    (al_car(O) =:= 'sw-arm') andalso
                    al_pairp(al_nth(2, O)) andalso
                    (al_car(al_nth(2, O)) =:= 'blk-ref')) of
                    true -> B = al_nth(2, O),
                    R_1 = xa_air_h2l_fp_edge_args(al_nth(2, B), xa_sb_get_val(al_nth(1, B), Bpm), Conv, nil, nil, St),
                    xa_air_h2l_fp_term_ops(
                        al_cdr(Ops),
                        Conv,
                        Bpm,
                        al_cons(['sw-arm', al_nth(1, O), ['blk-ref', al_nth(1, B), al_car(R_1)]], Acc),
                        al_cdr(R_1)
                    );
                    false -> xa_air_h2l_fp_term_ops(al_cdr(Ops), Conv, Bpm, al_cons(O, Acc), St)
                end
            end
    end.

%% Close the current block with a (substituted) terminator, unboxing edges into selected parameters; a `ret` of a
%% selected parameter returns its memo box when present and boxes the raw value otherwise.
xa_air_h2l_fp_close(Term, Conv, Bpm, St) ->
    Top = al_str(xa_air_term_op(Term)),
    Targs = xa_air_term_args(Term),
    Src = xa_air_term_src(Term),
    Tattrs = xa_air_term_attrs(Term),
    C = case ((Top =:= "ret") andalso
        (is_list(Targs) andalso Targs =/= []) andalso
        al_null(al_cdr(Targs)) andalso
        (xa_air_v_op_tag(al_car(Targs)) =:= var)) of
        true -> xa_sb_get_val(xa_air_v_op_arg1(al_car(Targs)), Conv);
        false -> nil
    end,
    case (not (C =:= nil orelse C =:= [])) of
        true -> Wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[var, al_cdr(C)]], St),
        Cr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Wr)], ['imm-i', 7]], al_cdr(Wr)),
        Brb = xa_air_h2l_fresh_blk(al_cdr(Cr)),
        Brr = xa_air_h2l_fresh_blk(al_cdr(Brb)),
        St1 = xa_air_h2l_close_blk(
            xa_air_h2l_br_term(al_car(Cr), al_car(Brb), nil, al_car(Brr), nil, Src),
            al_cdr(Brr)
        ),
        St2 = xa_air_h2l_close_blk(
            xa_air_mk_term("ret", [[var, al_cdr(C)]], Src, Tattrs),
            xa_air_h2l_open_blk(al_car(Brr), nil, nil, St1)
        ),
        Bxr = xa_air_h2l_box_f64_to(al_car(C), nil, nil, nil, xa_air_h2l_open_blk(al_car(Brb), nil, nil, St2)),
        xa_air_h2l_close_blk(xa_air_mk_term("ret", [[var, al_car(Bxr)]], Src, Tattrs), al_cdr(Bxr));
        false -> case ((Top =:= "jump") orelse (Top =:= "br") orelse (Top =:= "switch")) of
            true -> R = xa_air_h2l_fp_term_ops(Targs, Conv, Bpm, nil, St),
            xa_air_h2l_close_blk(xa_air_mk_term(xa_air_term_op(Term), al_car(R), Src, Tattrs), al_cdr(R));
            false -> xa_air_h2l_close_blk(Term, St)
        end
    end.

%% Re-box, at the top of an exit block, each unboxed parameter of `ps` it uses boxed (see `xa-air-h2l-fp-mat-one`).
xa_air_h2l_fp_mat_blk(Ps, Conv, St) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> St;
        false -> case al_truthy(xa_sb_has_p(al_car(Ps), Conv)) of
            true -> xa_air_h2l_fp_mat_blk(
                al_cdr(Ps),
                Conv,
                xa_air_h2l_fp_mat_one(al_car(Ps), xa_sb_get_val(al_car(Ps), Conv), St)
            );
            false -> xa_air_h2l_fp_mat_blk(al_cdr(Ps), Conv, St)
        end
    end.

%% Re-box unboxed parameter `p` (`c` = `(raw . memo-or-nil)`) once: its non-nil memo (the original box, keeping its
%% identity) or else a fresh box. The block's boxed uses of `p` read the box through the substitution map, and f64
%% consumers keep the raw register through `f64-unbox-map`.
xa_air_h2l_fp_mat_one(P, C, St) ->
    Src = xa_air_h2l_st_src(St),
    R = case al_null(al_cdr(C)) of
        true -> xa_air_h2l_box_f64_to(al_car(C), nil, nil, nil, St);
        false ->
            Wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[var, al_cdr(C)]], St),
            Cr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Wr)], ['imm-i', 7]], al_cdr(Wr)),
            Brb = xa_air_h2l_fresh_blk(al_cdr(Cr)),
            Brj = xa_air_h2l_fresh_blk(al_cdr(Brb)),
            Jv = xa_air_h2l_fresh_val(al_cdr(Brj)),
            St1 = xa_air_h2l_close_blk(
                xa_air_h2l_br_term(al_car(Cr), al_car(Brb), nil, al_car(Brj), [al_cdr(C)], Src),
                al_cdr(Jv)
            ),
            Bxr = xa_air_h2l_box_f64_to(al_car(C), nil, nil, nil, xa_air_h2l_open_blk(al_car(Brb), nil, nil, St1)),
            St2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(al_car(Brj), [al_car(Bxr)], Src), al_cdr(Bxr)),
            al_cons(al_car(Jv), xa_air_h2l_open_blk(al_car(Brj), [[al_car(Jv), "val", nil]], nil, St2))
    end,
    St3 = al_cdr(R),
    St4 = xa_air_h2l_st_set_kinds(
        St3,
        xa_sb_put(al_car(R), "f64", xa_air_h2l_st_kmap(St3)),
        xa_air_h2l_st_dkmap(St3)
    ),
    xa_air_h2l_st_set_f64map(
        xa_air_h2l_st_set_subst(St4, xa_sb_put(P, al_car(R), xa_air_h2l_st_subst(St4))),
        xa_sb_put(al_car(R), al_car(C), xa_air_h2l_st_f64map(St4))
    ).

%% Lower all AIR-H instructions in a block's instruction vector sequentially into AIR-L.
xa_air_h2l_insts_loop(Insts, I, N, Valtbl, Blocks, St) ->
    case (I >= N) of
        true -> St;
        false ->
            Ins0 = al_at(Insts, I),
            Op0 = case (is_tuple(Ins0) andalso element(1, Ins0) =:= al_vec) of
                true -> al_at(Ins0, 2);
                false -> xa_air_inst_op(Ins0)
            end,
            Ins = case ((Op0 =:= "call.rt") orelse (Op0 =:= 'call.rt')) of
                true -> xa_air_h2l_maybe_fxuse_inst(Ins0, Insts, I, N, Valtbl, Blocks, St);
                false -> Ins0
            end,
            xa_air_h2l_insts_loop(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Blocks,
                xa_air_h2l_inst(Ins, Valtbl, Blocks, St)
            )
    end.

%% Lower every basic block of a function from AIR-H to AIR-L, resetting `f64-unbox-map` per block (to the raw
%% registers of unboxed f64 parameters, `fp` = `(conv seed bpm mat)` or nil) and substituting terminator operands. An
%% exit block first re-boxes the unboxed parameters it uses boxed (`mat`, see `xa-air-h2l-fp-mat-one`).
xa_air_h2l_blks_loop(Blocks, B, Nb, Valtbl, Fp, Up, Seed, St) ->
    case (B >= Nb) of
        true -> St;
        false ->
            Blk = al_at(Blocks, B),
            Bname = xa_air_blk_name(Blk),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            Bs = xa_word_u64_blk_setup(
                Bname,
                xa_air_blk_params(Blk),
                xa_air_blk_attrs(Blk),
                B,
                Fp,
                Up,
                Seed,
                Valtbl,
                St
            ),
            St1 = al_nth(0, Bs),
            Bvt = al_nth(1, Bs),
            Vs1 = xa_air_h2l_st_vs(St1),
            Fz = case (Vs1 =:= nil orelse Vs1 =:= []) of
                true -> nil;
                false -> xa_sb_get_val(B, al_at(Vs1, 7))
            end,
            case (not (Fz =:= nil orelse Fz =:= [])) of
                true ->
                    xa_air_h2l_blks_loop(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Valtbl,
                        Fp,
                        Up,
                        Seed,
                        xa_air_h2l_st_set_subst(
                            xa_air_h2l_emit_is_br(
                                Fz,
                                xa_air_h2l_vs_leave(
                                    B,
                                    xa_air_h2l_insts_loop(Insts, 0, al_wrap((al_len(Insts) - 1)), Bvt, Blocks, St1)
                                )
                            ),
                            xa_air_h2l_st_subst(St)
                        )
                    );
                false -> xa_air_h2l_blks_loop_term(Blocks, B, Nb, Valtbl, Bvt, Fp, Up, Seed, Insts, Term, St1, St)
            end
    end.

%% Value table for one exit block's instructions: each re-boxed parameter's box (its substitute) borrows the
%% parameter's own entry (a boxed `val` with its `f64` facts), so type and fact queries on the box still answer.
xa_air_h2l_fp_mat_vt(Ps, Subst, Valtbl) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Valtbl;
        false -> case al_truthy(xa_sb_has_p(al_car(Ps), Subst)) of
            true -> xa_air_h2l_fp_mat_vt(
                al_cdr(Ps),
                Subst,
                al_put(Valtbl, xa_sb_get_val(al_car(Ps), Subst), maps:get(al_car(Ps), Valtbl, nil))
            );
            false -> xa_air_h2l_fp_mat_vt(al_cdr(Ps), Subst, Valtbl)
        end
    end.

%% Lower block `b`'s instructions and its own terminator (the unfused path of `xa-air-h2l-blks-loop`), then continue;
%% `bvt` is the value table for this block's instructions (`valtbl` plus any re-boxed parameter).
xa_air_h2l_blks_loop_term(Blocks, B, Nb, Valtbl, Bvt, Fp, Up, Seed, Insts, Term, St1, St) ->
    St2 = xa_air_h2l_vs_leave(B, xa_air_h2l_insts_loop(Insts, 0, al_len(Insts), Bvt, Blocks, St1)),
    Sub2 = xa_air_h2l_st_subst(St2),
    Nterm = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> case (al_len(Sub2) =:= 0) of
            true -> Term;
            false -> Targs = xa_air_term_args(Term),
            Ntargs = xa_air_h2l_subst_ops(Targs, Sub2),
            case (Ntargs =:= Targs) of
                true -> Term;
                false -> xa_air_mk_term(xa_air_term_op(Term), Ntargs, xa_air_term_src(Term), xa_air_term_attrs(Term))
            end
        end
    end,
    xa_air_h2l_blks_loop(
        Blocks,
        al_wrap((B + 1)),
        Nb,
        Valtbl,
        Fp,
        Up,
        Seed,
        xa_air_h2l_st_set_subst(
            xa_word_u64_close_both(Nterm, Fp, Up, Valtbl, Blocks, St2),
            xa_air_h2l_st_subst(St)
        )
    ).

%% Append all deferred per-function shared cold trap blocks at the end of the lowered function.
xa_air_h2l_emit_shared_trap_blks(Ents, St) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> St;
        false ->
            E = al_car(Ents),
            xa_air_h2l_emit_shared_trap_blks(
                al_cdr(Ents),
                xa_air_h2l_emit_trap_blk(al_car(al_cdr(E)), al_car(E), al_cdr(al_cdr(E)), St)
            )
    end.

%% Root SSA name of a `var` operand through the refine/check substitution map, else nil.
xa_air_h2l_vs_root(Op, Subst) ->
    case (xa_air_v_op_tag(Op) =:= var) of
        true -> xa_air_h2l_resolve_var(xa_air_v_op_arg1(Op), Subst, 0);
        false -> nil
    end.

%% Constant non-negative index `k` of an element-read index operand (a raw `i64` immediate or a constant fixnum).
xa_air_h2l_vs_const_idx(Io, Valtbl, Blocks) ->
    IsI64 = (xa_air_v_op_type(Io, Valtbl) =:= "i64"),
    xa_air_h2l_const_nonneg_idx(
        Io,
        IsI64,
        case al_truthy(IsI64) of
            true -> nil;
            false -> xa_air_h2l_const_fixnum(Io, Valtbl, Blocks)
        end,
        268435454
    ).

%% True for the runtime length routines of a vector family whose result is the element count the header stores at
%% +3: exactly the quantity `vec-len`/`len` return and every element bounds check compares against.
xa_air_h2l_vs_tlen_rt_p(Cn) ->
    ((Cn =:= "rt_b_vec_len") orelse
        (Cn =:= "rt_b_f64_vec_len") orelse
        (Cn =:= "rt_b_i64_vec_len") orelse
        (Cn =:= "rt_b_f32_vec_len") orelse
        (Cn =:= "rt_b_i32_vec_len") orelse
        (Cn =:= "rt_b_u8_vec_len")).

%% Kind a length routine verifies before returning the count, as the short tag the length keys carry: "gen" for
%% polymorphic `len` (which accepts strings, lists and maps and verifies no vector kind at all) and one tag per
%% vector family. Nil for anything that is not a length routine. Keys are partitioned by this tag so a length a
%% dominating read produced under one kind never stands in for a read that must still verify a different one.
xa_air_h2l_vs_len_kt(Cn) ->
    case (Cn =:= "rt_b_len") of
        true -> "gen";
        false -> case (Cn =:= "rt_b_vec_len") of
            true -> "vec";
            false -> case (Cn =:= "rt_b_f64_vec_len") of
                true -> "f64v";
                false -> case (Cn =:= "rt_b_i64_vec_len") of
                    true -> "i64v";
                    false -> case (Cn =:= "rt_b_f32_vec_len") of
                        true -> "f32v";
                        false -> case (Cn =:= "rt_b_i32_vec_len") of
                            true -> "i32v";
                            false -> case (Cn =:= "rt_b_u8_vec_len") of
                                true -> "u8v";
                                false -> case (Cn =:= "rt_b_string_length") of
                                    true -> "str";
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Verified kind of a length-read descriptor tag, else nil for the element-read and `h.vec.new` tags. `h.vec.len`
%% ("L") verifies the plain vector kind exactly as `rt_b_vec_len` ("Nvec") does, so both carry "vec".
xa_air_h2l_vs_tag_kt(Tag) ->
    case (Tag =:= "L") of
        true -> "vec";
        false -> case (Tag =:= "Ngen") of
            true -> "gen";
            false -> case (Tag =:= "Nvec") of
                true -> "vec";
                false -> case (Tag =:= "Nf64v") of
                    true -> "f64v";
                    false -> case (Tag =:= "Ni64v") of
                        true -> "i64v";
                        false -> case (Tag =:= "Nf32v") of
                            true -> "f32v";
                            false -> case (Tag =:= "Ni32v") of
                                true -> "i32v";
                                false -> case (Tag =:= "Nu8v") of
                                    true -> "u8v";
                                    false -> case (Tag =:= "Nstr") of
                                        true -> "str";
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

%% Kind tags of the typed length families, in key order: the facts a polymorphic `len` may soundly reuse, since
%% each one was established by a routine that proved its container kind before returning the element/byte count.
xa_air_h2l_vs_kind_tags() ->
    ["vec", "f64v", "i64v", "f32v", "i32v", "u8v", "str"].

%% True for the runtime element-read routines of a typed vector: a completed read proves the stored count
%% exceeds the index (unlike `rt_b_at` on a list, which yields nil past the end).
xa_air_h2l_vs_tref_rt_p(Cn) ->
    ((Cn =:= "rt_b_f64_vec_ref") orelse
        (Cn =:= "rt_b_i64_vec_ref") orelse
        (Cn =:= "rt_b_f32_vec_ref") orelse
        (Cn =:= "rt_b_i32_vec_ref") orelse
        (Cn =:= "rt_b_u8_vec_ref")).

%% Constant negative index `k` (`-1` = last element) of an element-read index operand, else nil. Only `vec-ref`
%% and the typed `*-vec-ref` routines resolve a negative index against the length, so only they use this.
xa_air_h2l_vs_neg_idx(Io, Valtbl, Blocks) ->
    IsI64 = (xa_air_v_op_type(Io, Valtbl) =:= "i64"),
    K = case (al_truthy(IsI64) andalso (xa_air_v_op_tag(Io) =:= 'imm-i')) of
        true -> xa_air_v_op_arg1(Io);
        false -> case al_truthy(IsI64) of
            true -> nil;
            false -> C = xa_air_h2l_const_fixnum(Io, Valtbl, Blocks),
            case (is_list(C) andalso C =/= []) of
                true -> al_cdr(C);
                false -> nil
            end
        end
    end,
    case (is_number(K) andalso al_null(is_float(K)) andalso (K < 0) andalso (K > -268435454)) of
        true -> K;
        false -> nil
    end.

%% Vector-read descriptor `(tag root k)` of a single-destination AIR-H instruction: "L" `h.vec.len`, "N<kind>" a
%% length routine tagged with the kind it verifies ("Ngen" polymorphic `rt_b_len`, "Nvec", "Nf64v", "Ni64v",
%% "Nf32v", "Ni32v", "Nu8v"), "R" constant-index `h.vec.ref`, "A" constant-index `rt_b_at`, "T" constant-index
%% typed `rt_b_*_vec_ref`, "G" negative constant-index `vec-ref` / typed `*-vec-ref`, "V" `h.vec.new`
%% (root = its result, k = its length).
xa_air_h2l_vs_desc(Op, Ins, Subst, Valtbl, Blocks) ->
    case (not ((Op =:= "call.rt") orelse (Op =:= "h.str.len") orelse al_truthy(string_eq_at(Op, 0, "h.vec.")))) of
        true -> nil;
        false ->
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            case ((not (is_list(Dsts) andalso Dsts =/= [])) orelse
                al_pairp(al_cdr(Dsts)) orelse
                (not (xa_air_v_dst_type(al_car(Dsts)) =:= "val"))) of
                true -> nil;
                false -> case (Op =:= "h.vec.len") of
                    true -> R = case (is_list(Args) andalso Args =/= []) of
                        true -> xa_air_h2l_vs_root(al_car(Args), Subst);
                        false -> nil
                    end,
                    case (R =:= nil orelse R =:= []) of
                        true -> nil;
                        false -> ["L", R, nil]
                    end;
                    false -> case (Op =:= "h.str.len") of
                        true -> R_1 = case (is_list(Args) andalso Args =/= []) of
                            true -> xa_air_h2l_vs_root(al_car(Args), Subst);
                            false -> nil
                        end,
                        case (R_1 =:= nil orelse R_1 =:= []) of
                            true -> nil;
                            false -> ["Nstr", R_1, nil]
                        end;
                        false -> case (Op =:= "h.vec.ref") of
                            true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                true ->
                                    R_2 = xa_air_h2l_vs_root(al_car(Args), Subst),
                                    K = xa_air_h2l_vs_const_idx(al_nth(1, Args), Valtbl, Blocks),
                                    case (R_2 =:= nil orelse R_2 =:= []) of
                                        true -> nil;
                                        false -> case (not (K =:= nil orelse K =:= [])) of
                                            true -> ["R", R_2, K];
                                            false -> Nk = xa_air_h2l_vs_neg_idx(al_nth(1, Args), Valtbl, Blocks),
                                            case (Nk =:= nil orelse Nk =:= []) of
                                                true -> nil;
                                                false -> ["G", R_2, Nk]
                                            end
                                        end
                                    end;
                                false -> nil
                            end;
                            false -> case (Op =:= "h.vec.new") of
                                true -> ["V", al_car(al_car(Dsts)), xa_list_len(Args)];
                                false -> case ((Op =:= "call.rt") andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                                    true -> Cn = al_str(xa_air_v_op_arg1(al_car(Args))),
                                    case ((not al_null(xa_air_h2l_vs_len_kt(Cn))) andalso (xa_list_len(Args) =:= 2)) of
                                        true -> R_3 = xa_air_h2l_vs_root(al_nth(1, Args), Subst),
                                        case (R_3 =:= nil orelse R_3 =:= []) of
                                            true -> nil;
                                            false -> [("N" ++ xa_air_h2l_vs_len_kt(Cn)), R_3, nil]
                                        end;
                                        false -> case ((Cn =:= "rt_b_at") andalso (xa_list_len(Args) =:= 3)) of
                                            true -> R_4 = xa_air_h2l_vs_root(al_nth(1, Args), Subst),
                                            K_1 = xa_air_h2l_vs_const_idx(al_nth(2, Args), Valtbl, Blocks),
                                            case ((R_4 =:= nil orelse R_4 =:= []) orelse (K_1 =:= nil orelse K_1 =:= [])) of
                                                true -> nil;
                                                false -> ["A", R_4, K_1]
                                            end;
                                            false -> case (al_truthy(xa_air_h2l_vs_tref_rt_p(Cn)) andalso (xa_list_len(Args) =:= 3)) of
                                                true -> R_5 = xa_air_h2l_vs_root(al_nth(1, Args), Subst),
                                                K_2 = xa_air_h2l_vs_const_idx(al_nth(2, Args), Valtbl, Blocks),
                                                case (R_5 =:= nil orelse R_5 =:= []) of
                                                    true -> nil;
                                                    false -> case (not (K_2 =:= nil orelse K_2 =:= [])) of
                                                        true -> ["T", R_5, K_2];
                                                        false -> Nk_1 = xa_air_h2l_vs_neg_idx(al_nth(2, Args), Valtbl, Blocks),
                                                        case (Nk_1 =:= nil orelse Nk_1 =:= []) of
                                                            true -> nil;
                                                            false -> ["G", R_5, Nk_1]
                                                        end
                                                    end
                                                end;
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
            end
    end.

%% In-place FBIP updates disable vector read reuse, but not length facts or header-subtag checks.
xa_air_h2l_vs_fbip_p(Op, Args) ->
    case case (al_len(Op) >= 6) of
        true ->
            string_eq_at(Op, al_wrap((al_len(Op) - 6)), ".reuse");
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Op =:= "call.rt") of
                true ->
                    case (is_list(Args) andalso Args =/= []) of
                        true ->
                            case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') of
                                true ->
                                    string_eq_at(al_str(xa_air_v_op_arg1(al_car(Args))), 0, "rt_fbip_");
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Read-key string of descriptor tag `tag` on `root` (with constant index `k` for element reads).
xa_air_h2l_vs_key(Tag, Root, K) ->
    case (K =:= nil orelse K =:= []) of
        true -> xa_cat3(Tag, "|", Root);
        false -> xa_cat5(Tag, "|", Root, "|", al_str(K))
    end.

%% Defining AIR-H instruction of SSA value `vn` (via the value table), or nil for parameters and unknown values.
xa_air_h2l_vs_def_inst(Vn, Valtbl, Blocks) ->
    Ve = xa_air_v_val_entry(Vn, Valtbl),
    case (not (is_list(Ve) andalso Ve =/= [])) of
        true -> nil;
        false ->
            T3 = al_cdr(al_cdr(al_cdr(Ve))),
            Vb = al_car(T3),
            Vi = al_car(al_cdr(T3)),
            case ((not is_number(Vb)) orelse
                (not is_number(Vi)) orelse
                (Vb < 0) orelse
                (Vi < 0) orelse
                (Vb >= al_len(Blocks))) of
                true -> nil;
                false ->
                    Insts = xa_air_blk_insts(al_at(Blocks, Vb)),
                    case (Vi >= al_len(Insts)) of
                        true -> nil;
                        false -> al_at(Insts, Vi)
                    end
            end
    end.

%% Relation of a comparison opcode on fixnums as 'ge/'gt/'le/'lt/'eq, else nil.
xa_air_h2l_vs_rel(Op) ->
    case ((Op =:= "h.fx.ge") orelse (Op =:= "h.ge")) of
        true -> ge;
        false -> case ((Op =:= "h.fx.gt") orelse (Op =:= "h.gt")) of
            true -> gt;
            false -> case ((Op =:= "h.fx.le") orelse (Op =:= "h.le")) of
                true -> le;
                false -> case ((Op =:= "h.fx.lt") orelse (Op =:= "h.lt")) of
                    true -> lt;
                    false -> case ((Op =:= "h.fx.eq") orelse (Op =:= "h.num.eq") orelse (Op =:= "h.eq")) of
                        true -> eq;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Relation with its operands swapped.
xa_air_h2l_vs_flip(Rel) ->
    case (Rel =:= ge) of
        true -> le;
        false -> case (Rel =:= gt) of
            true -> lt;
            false -> case (Rel =:= le) of
                true -> ge;
                false -> case (Rel =:= lt) of
                    true -> gt;
                    false -> Rel
                end
            end
        end
    end.

%% Raise the proven minimum length of `root` in `ml` to `n` (bounds below 1 prove nothing).
xa_air_h2l_vs_raise(Root, N, Ml) ->
    Old = xa_sb_get_val(Root, Ml),
    case ((N < 1) orelse ((not (Old =:= nil orelse Old =:= [])) andalso (Old >= N))) of
        true -> Ml;
        false -> xa_sb_put(Root, N, Ml)
    end.

%% Key of the exact-length fact of `root` under verified kind `kt` in the length-fact map (`E|<kt>|<root>`): the
%% length read of `root` on this edge is exactly `N`, not merely at least `N`, and the routine that proved it
%% verified kind `kt`. Partitioning by kind keeps a fact a polymorphic `len` (or one vector family) established
%% from folding a read that must still verify a different kind. `P|` and `A|` (`at` reads) share the same map.
xa_air_h2l_vs_exact_key(Root, Kt) ->
    xa_cat4("E|", Kt, "|", Root).

%% Record `length(root) == n` as verified under kind `kt` (a `len == N` branch edge, or the exact size of an
%% `h.vec.new`). A later contradictory fact of the same kind simply replaces this one: it dominates, and two
%% different exact lengths of one value make the code holding both unreachable.
xa_air_h2l_vs_set_exact(Root, Kt, N, Ml) ->
    case ((Root =:= nil orelse Root =:= []) orelse (Kt =:= nil orelse Kt =:= []) orelse (N < 0)) of
        true -> Ml;
        false -> xa_sb_put(xa_air_h2l_vs_exact_key(Root, Kt), N, Ml)
    end.

%% Exact length proven for `root` under verified kind `kt`, else nil.
xa_air_h2l_vs_exact_get(Root, Kt, Ml) ->
    case ((Root =:= nil orelse Root =:= []) orelse (Kt =:= nil orelse Kt =:= [])) of
        true -> nil;
        false -> xa_sb_get_val(xa_air_h2l_vs_exact_key(Root, Kt), Ml)
    end.

%% Exact length proven for `root` under any kind in `kts`, else nil. Only a read whose own verification is implied
%% by the fact's kind may use this: a fact of any vector family proves both the kind and the element count a
%% polymorphic `len` would return, and every negative constant index resolves against that same count once the
%% read's own kind check has passed.
xa_air_h2l_vs_exact_any(Root, Kts, Ml) ->
    case ((Root =:= nil orelse Root =:= []) orelse (Kts =:= nil orelse Kts =:= [])) of
        true -> nil;
        false ->
            V = xa_air_h2l_vs_exact_get(Root, al_car(Kts), Ml),
            case (V =:= nil orelse V =:= []) of
                true -> xa_air_h2l_vs_exact_any(Root, al_cdr(Kts), Ml);
                false -> V
            end
    end.

%% Exact length of `root` proven under any kind: the polymorphic fact first, then each vector family's. Only a read
%% whose own verification the fact's kind implies may use it: every family's fact proves both the kind and the
%% element count `len` returns, and a negative constant index resolves against that count once the read's own kind
%% check has passed.
xa_air_h2l_vs_exact_any_kind(Root, Ml) ->
    G = xa_air_h2l_vs_exact_get(Root, "gen", Ml),
    case (G =:= nil orelse G =:= []) of
        true -> xa_air_h2l_vs_exact_any(Root, xa_air_h2l_vs_kind_tags(), Ml);
        false -> G
    end.

%% Minimum length implied by `len REL k` having truth value `truth` (nil when it bounds nothing from below).
xa_air_h2l_vs_bound(Rel, Truth, K) ->
    case (al_truthy(Truth) andalso ((Rel =:= ge) orelse (Rel =:= eq))) of
        true -> K;
        false -> case (al_truthy(Truth) andalso (Rel =:= gt)) of
            true -> al_wrap((K + 1));
            false -> case ((not al_truthy(Truth)) andalso (Rel =:= lt)) of
                true -> K;
                false -> case ((not al_truthy(Truth)) andalso (Rel =:= le)) of
                    true -> al_wrap((K + 1));
                    false -> nil
                end
            end
        end
    end.

%% Add the length facts of branch condition `c-op` taking value `truth`: a comparison of a length read (`lenof` maps
%% length-read results to `(root . kind)`, the value read and the kind that read verified) with a fixnum constant
%% raises the minimum length, and a true `len == N` edge also pins the exact length under that kind (which folds
%% later length reads verifying the same kind, and proves constant indices in bounds).
xa_air_h2l_vs_cond_fact(COp, Truth, Valtbl, Blocks, Lenof, Ml) ->
    Ins = case (xa_air_v_op_tag(COp) =:= var) of
        true -> xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(COp), Valtbl, Blocks);
        false -> nil
    end,
    case (Ins =:= nil orelse Ins =:= []) of
        true -> Ml;
        false ->
            Rel = xa_air_h2l_vs_rel(al_str(xa_air_inst_op(Ins))),
            Args = xa_air_inst_args(Ins),
            case ((Rel =:= nil orelse Rel =:= []) orelse (not (xa_list_len(Args) =:= 2))) of
                true -> Ml;
                false ->
                    A = al_nth(0, Args),
                    B = al_nth(1, Args),
                    Ra = case (xa_air_v_op_tag(A) =:= var) of
                        true -> xa_sb_get_val(xa_air_v_op_arg1(A), Lenof);
                        false -> nil
                    end,
                    Rb = case (xa_air_v_op_tag(B) =:= var) of
                        true -> xa_sb_get_val(xa_air_v_op_arg1(B), Lenof);
                        false -> nil
                    end,
                    Kb = case (Ra =:= nil orelse Ra =:= []) of
                        true -> nil;
                        false -> xa_air_h2l_const_fixnum(B, Valtbl, Blocks)
                    end,
                    Ka = case ((not (Ra =:= nil orelse Ra =:= [])) orelse (Rb =:= nil orelse Rb =:= [])) of
                        true -> nil;
                        false -> xa_air_h2l_const_fixnum(A, Valtbl, Blocks)
                    end,
                    Rp = case (Kb =:= nil orelse Kb =:= []) of
                        true -> Rb;
                        false -> Ra
                    end,
                    Root = case (Rp =:= nil orelse Rp =:= []) of
                        true -> nil;
                        false -> al_car(Rp)
                    end,
                    Kt = case (Rp =:= nil orelse Rp =:= []) of
                        true -> nil;
                        false -> al_cdr(Rp)
                    end,
                    Rel2 = case (Kb =:= nil orelse Kb =:= []) of
                        true -> xa_air_h2l_vs_flip(Rel);
                        false -> Rel
                    end,
                    Kc = case (Kb =:= nil orelse Kb =:= []) of
                        true -> Ka;
                        false -> Kb
                    end,
                    K = case (Kc =:= nil orelse Kc =:= []) of
                        true -> nil;
                        false -> al_cdr(Kc)
                    end,
                    N = case (K =:= nil orelse K =:= []) of
                        true -> nil;
                        false -> xa_air_h2l_vs_bound(Rel2, Truth, K)
                    end,
                    Ml1 = case ((N =:= nil orelse N =:= []) orelse (Root =:= nil orelse Root =:= [])) of
                        true -> Ml;
                        false -> xa_air_h2l_vs_raise(Root, N, Ml)
                    end,
                    case (al_truthy(Truth) andalso
                        (Rel2 =:= eq) andalso
                        (not (K =:= nil orelse K =:= [])) andalso
                        (K >= 0)) of
                        true -> xa_air_h2l_vs_set_exact(Root, Kt, K, Ml1);
                        false -> Ml1
                    end
            end
    end.

%% Length facts on entry to block `b` from its single predecessor `p`'s `br` terminator: the constant length bounds of
%% `xa-air-h2l-vs-cond-fact`, then the relational facts of `xa-air-h2l-bce-cond-fact`.
xa_air_h2l_vs_edge_fact(P, B, Blocks, Subst, Valtbl, Lenof, Ml) ->
    Term = xa_air_blk_term(al_at(Blocks, P)),
    Targs = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    case ((Term =:= nil orelse Term =:= []) orelse
        (not (al_str(xa_air_term_op(Term)) =:= "br")) orelse
        (not (xa_list_len(Targs) =:= 3)) orelse
        (not (xa_air_v_op_tag(al_nth(1, Targs)) =:= 'blk-ref')) orelse
        (not (xa_air_v_op_tag(al_nth(2, Targs)) =:= 'blk-ref'))) of
        true -> Ml;
        false ->
            Bname = xa_air_blk_name(al_at(Blocks, B)),
            Tn = al_nth(1, al_nth(1, Targs)),
            Fname = al_nth(1, al_nth(2, Targs)),
            Truth = case ((Tn =:= Bname) andalso (not (Fname =:= Bname))) of
                true -> true;
                false -> case ((Fname =:= Bname) andalso (not (Tn =:= Bname))) of
                    true -> f;
                    false -> nil
                end
            end,
            case (Truth =:= nil orelse Truth =:= []) of
                true -> Ml;
                false ->
                    Tv = (Truth =:= true),
                    xa_air_h2l_bce_cond_fact(
                        al_nth(0, Targs),
                        Tv,
                        Subst,
                        Valtbl,
                        Blocks,
                        Lenof,
                        xa_air_h2l_vs_cond_fact(al_nth(0, Targs), Tv, Valtbl, Blocks, Lenof, Ml)
                    )
            end
    end.

%% Truth of comparison `ins` (a length read against a fixnum constant, either operand order) implied by the proven
%% minimum lengths `ml` (lengths are never negative): 't, 'f, or nil when undecided. Only plain `ml` keys count: the
%% `A|` keys that `at` reads raise do not bound list lengths (`at` past a list's end yields nil).
xa_air_h2l_vs_cmp_truth(Op, Ins, Valtbl, Blocks, Lenof, Ml) ->
    Rel = xa_air_h2l_vs_rel(Op),
    Args = xa_air_inst_args(Ins),
    Dsts = xa_air_inst_dsts(Ins),
    case ((Rel =:= nil orelse Rel =:= []) orelse
        (not (xa_list_len(Args) =:= 2)) orelse
        (not (is_list(Dsts) andalso Dsts =/= [])) orelse
        al_pairp(al_cdr(Dsts)) orelse
        (not (xa_air_v_dst_type(al_car(Dsts)) =:= "b1"))) of
        true -> nil;
        false ->
            A = al_nth(0, Args),
            B = al_nth(1, Args),
            Ra = case (xa_air_v_op_tag(A) =:= var) of
                true -> xa_sb_get_val(xa_air_v_op_arg1(A), Lenof);
                false -> nil
            end,
            Rb = case ((Ra =:= nil orelse Ra =:= []) andalso (xa_air_v_op_tag(B) =:= var)) of
                true -> xa_sb_get_val(xa_air_v_op_arg1(B), Lenof);
                false -> nil
            end,
            Kc = case (not (Ra =:= nil orelse Ra =:= [])) of
                true -> xa_air_h2l_const_fixnum(B, Valtbl, Blocks);
                false -> case (not (Rb =:= nil orelse Rb =:= [])) of
                    true -> xa_air_h2l_const_fixnum(A, Valtbl, Blocks);
                    false -> nil
                end
            end,
            case (Kc =:= nil orelse Kc =:= []) of
                true -> nil;
                false ->
                    R = case (Ra =:= nil orelse Ra =:= []) of
                        true -> xa_air_h2l_vs_flip(Rel);
                        false -> Rel
                    end,
                    M0 = xa_sb_get_val(
                        al_car(case (Ra =:= nil orelse Ra =:= []) of
                            true -> Rb;
                            false -> Ra
                        end),
                        Ml
                    ),
                    M = case (M0 =:= nil orelse M0 =:= []) of
                        true -> 0;
                        false -> M0
                    end,
                    K = al_cdr(Kc),
                    case ((R =:= ge) andalso (M >= K)) of
                        true -> true;
                        false -> case ((R =:= gt) andalso (M > K)) of
                            true -> true;
                            false -> case ((R =:= lt) andalso (M >= K)) of
                                true -> f;
                                false -> case ((R =:= le) andalso (M > K)) of
                                    true -> f;
                                    false -> case ((R =:= eq) andalso (M > K)) of
                                        true -> f;
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Extract the `var` operand when `c-op` is `l.eq (l.and (l.load i64 v -5) 248) 104`, proving `v` is a plain
%% tag-5 boxed vector (subtag 104); returns its resolved root name or nil.
xa_air_h2l_vs_plain_cond_root(COp, Subst, Valtbl, Blocks) ->
    Cins = case (xa_air_v_op_tag(COp) =:= var) of
        true -> xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(COp), Valtbl, Blocks);
        false -> nil
    end,
    case ((Cins =:= nil orelse Cins =:= []) orelse
        (not (al_str(xa_air_inst_op(Cins)) =:= "l.eq")) orelse
        (not (xa_list_len(xa_air_inst_args(Cins)) =:= 2))) of
        true -> nil;
        false ->
            Ca = xa_air_inst_args(Cins),
            SubOp = case ((xa_air_v_op_tag(al_nth(1, Ca)) =:= 'imm-i') andalso (xa_air_v_op_arg1(al_nth(1, Ca)) =:= 104)) of
                true -> al_nth(0, Ca);
                false -> case ((xa_air_v_op_tag(al_nth(0, Ca)) =:= 'imm-i') andalso (xa_air_v_op_arg1(al_nth(0, Ca)) =:= 104)) of
                    true -> al_nth(1, Ca);
                    false -> nil
                end
            end,
            Sins = case ((not (SubOp =:= nil orelse SubOp =:= [])) andalso (xa_air_v_op_tag(SubOp) =:= var)) of
                true -> xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(SubOp), Valtbl, Blocks);
                false -> nil
            end,
            case ((Sins =:= nil orelse Sins =:= []) orelse
                (not (al_str(xa_air_inst_op(Sins)) =:= "l.and")) orelse
                (not (xa_list_len(xa_air_inst_args(Sins)) =:= 2))) of
                true -> nil;
                false ->
                    Sa = xa_air_inst_args(Sins),
                    HdrOp = case ((xa_air_v_op_tag(al_nth(1, Sa)) =:= 'imm-i') andalso (xa_air_v_op_arg1(al_nth(1, Sa)) =:= 248)) of
                        true -> al_nth(0, Sa);
                        false -> case ((xa_air_v_op_tag(al_nth(0, Sa)) =:= 'imm-i') andalso (xa_air_v_op_arg1(al_nth(0, Sa)) =:= 248)) of
                            true -> al_nth(1, Sa);
                            false -> nil
                        end
                    end,
                    Hins = case ((not (HdrOp =:= nil orelse HdrOp =:= [])) andalso (xa_air_v_op_tag(HdrOp) =:= var)) of
                        true -> xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(HdrOp), Valtbl, Blocks);
                        false -> nil
                    end,
                    case ((not (Hins =:= nil orelse Hins =:= [])) andalso
                        (al_str(xa_air_inst_op(Hins)) =:= "l.load") andalso
                        (xa_list_len(xa_air_inst_args(Hins)) =:= 3) andalso
                        al_truthy(begin
                            Ha = xa_air_inst_args(Hins),
                            ((xa_air_v_op_tag(al_nth(0, Ha)) =:= 'imm-type') andalso
                                (al_str(xa_air_v_op_arg1(al_nth(0, Ha))) =:= "i64") andalso
                                (xa_air_v_op_tag(al_nth(2, Ha)) =:= 'imm-i') andalso
                                (xa_air_v_op_arg1(al_nth(2, Ha)) =:= -5))
                        end)) of
                        true -> xa_air_h2l_vs_root(al_nth(1, xa_air_inst_args(Hins)), Subst);
                        false -> nil
                    end
            end
    end.

%% Plain-vector (`subtag 104`) edge facts on entry to block `b` from its single predecessor `p`'s `br` terminator.
xa_air_h2l_vs_edge_plain(P, B, Blocks, Subst, Valtbl, Plain) ->
    Term = xa_air_blk_term(al_at(Blocks, P)),
    Targs = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    case ((Term =:= nil orelse Term =:= []) orelse
        (not (al_str(xa_air_term_op(Term)) =:= "br")) orelse
        (not (xa_list_len(Targs) =:= 3)) orelse
        (not (xa_air_v_op_tag(al_nth(1, Targs)) =:= 'blk-ref')) orelse
        (not (xa_air_v_op_tag(al_nth(2, Targs)) =:= 'blk-ref'))) of
        true -> Plain;
        false ->
            Bname = xa_air_blk_name(al_at(Blocks, B)),
            Tn = al_nth(1, al_nth(1, Targs)),
            Fname = al_nth(1, al_nth(2, Targs)),
            case ((Tn =:= Bname) andalso (not (Fname =:= Bname))) of
                true ->
                    Pr = xa_air_h2l_vs_plain_cond_root(al_nth(0, Targs), Subst, Valtbl, Blocks),
                    case (Pr =:= nil orelse Pr =:= []) of
                        true -> Plain;
                        false -> xa_sb_put(Pr, true, Plain)
                    end;
                false -> Plain
            end
    end.

%% Extract vector root for dynamic-index `h.vec.ref` / `rt_b_at` (for recording plain-vec reads).
xa_air_h2l_vs_dyn_vec_root(Ins, Subst) ->
    Op0 = xa_air_inst_op(Ins),
    Op = case is_list(Op0) of
        true -> Op0;
        false -> al_str(Op0)
    end,
    Args = xa_air_inst_args(Ins),
    Dsts = xa_air_inst_dsts(Ins),
    case ((not (is_list(Dsts) andalso Dsts =/= [])) orelse
        al_pairp(al_cdr(Dsts)) orelse
        (not (xa_air_v_dst_type(al_car(Dsts)) =:= "val"))) of
        true -> nil;
        false -> case ((Op =:= "h.vec.ref") andalso (is_list(Args) andalso Args =/= [])) of
            true -> xa_air_h2l_vs_root(al_car(Args), Subst);
            false -> case ((Op =:= "call.rt") andalso
                (xa_list_len(Args) =:= 3) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
                (al_str(xa_air_v_op_arg1(al_car(Args))) =:= "rt_b_at")) of
                true -> xa_air_h2l_vs_root(al_nth(1, Args), Subst);
                false -> nil
            end
        end
    end.

%% Collect resolved SSA variable names of `h.vec.new` arguments (<= 12 elements, all `'var`), or nil.
xa_air_h2l_vs_vn_args(Args, Subst, Cse, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> case (not (xa_air_v_op_tag(al_car(Args)) =:= var)) of
            true -> nil;
            false -> R0 = xa_air_h2l_resolve_var(xa_air_v_op_arg1(al_car(Args)), Subst, 0),
            R1 = xa_air_h2l_resolve_var(R0, Cse, 0),
            xa_air_h2l_vs_vn_args(al_cdr(Args), Subst, Cse, al_cons(R1, Acc))
        end
    end.

%% Recognize `(l.load (imm-type "val") v (imm-i off))` at a plain-vector element slot (`off = 11 + 8*k`, `k >= 0`),
%% returning `(root . k)` or nil.
xa_air_h2l_vs_vload_slot(Ins, Subst) ->
    Op0 = xa_air_inst_op(Ins),
    Op = case is_list(Op0) of
        true -> Op0;
        false -> al_str(Op0)
    end,
    Dsts = xa_air_inst_dsts(Ins),
    Args = xa_air_inst_args(Ins),
    case ((Op =:= "l.load") andalso
        (is_list(Dsts) andalso Dsts =/= []) andalso
        al_null(al_cdr(Dsts)) andalso
        (xa_air_v_dst_type(al_car(Dsts)) =:= "val") andalso
        (xa_list_len(Args) =:= 3) andalso
        (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-type') andalso
        (al_str(xa_air_v_op_arg1(al_nth(0, Args))) =:= "val") andalso
        (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
        (xa_air_v_op_tag(al_nth(2, Args)) =:= 'imm-i')) of
        true ->
            Off = xa_air_v_op_arg1(al_nth(2, Args)),
            case (is_number(Off) andalso
                (not is_float(Off)) andalso
                (Off >= 11) andalso
                ((al_wrap((Off - 11)) band 7) =:= 0)) of
                true -> al_cons(xa_air_h2l_vs_root(al_nth(1, Args), Subst), (al_wrap((Off - 11)) bsr 3));
                false -> nil
            end;
        false -> nil
    end.

%% True when a call, raw write, volatile read or fence invalidates heap-vector forwarding.
xa_air_h2l_vs_call_clobbers_p(Ins) ->
    Op0 = xa_air_inst_op(Ins),
    Op = case is_list(Op0) of
        true -> Op0;
        false -> al_str(Op0)
    end,
    case ((Op =:= "call") orelse
        (Op =:= "call.clo") orelse
        (Op =:= "call.u") orelse
        (Op =:= "h.mv.call") orelse
        (Op =:= "l.store") orelse
        (Op =:= "l.storex") orelse
        (Op =:= "l.store.rel") orelse
        (Op =:= "l.store.sc") orelse
        (Op =:= "l.store.wb") orelse
        (Op =:= "l.store.vol") orelse
        (Op =:= "l.load.vol") orelse
        (Op =:= "l.fence")) of
        true -> true;
        false -> case (Op =:= "call.rt") of
            true -> Args = xa_air_inst_args(Ins),
            Cn = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                false -> ""
            end,
            (not ((Cn =:= "rt_b_at") orelse
    (Cn =:= "rt_b_len") orelse
    (Cn =:= "rt_b_vec_len") orelse
    (Cn =:= "rt_b_vec_ref") orelse
    (Cn =:= "rt_b_string_length") orelse
    (Cn =:= "rt_b_char_code_at")));
            false -> nil
        end
    end.

%% Look up an intra-block forwarded element variable from `vne` (`root -> elem-vec`) for slot `k`, else nil.
xa_air_h2l_vs_vne_get(Root, K, Vne) ->
    case ((al_len(Vne) =:= 0) orelse
        (Root =:= nil orelse Root =:= []) orelse
        (K =:= nil orelse K =:= []) orelse
        (K < 0)) of
        true -> nil;
        false ->
            Ev = xa_sb_get_val(Root, Vne),
            case ((not (Ev =:= nil orelse Ev =:= [])) andalso (K < al_len(Ev))) of
                true -> al_at(Ev, K);
                false -> nil
            end
    end.

%% Walk one block's instructions with the reads available (`avail`: key -> result), length bounds (`ml`),
%% proven plain-vector (`subtag 104`) set (`plain`), and intra-block `h.vec.new` elements (`vne`).
%% `acc` is `(vec cse inb lenof cmpk plain-insts)`. Returns `((list avail ml plain) . acc)`.
%% True when element read `tag` on `root` may stand in for a dominated identical read: never for `at` ("A": each read
%% of a packed float or wide i64 element boxes afresh), and for `h.vec.ref` ("R") only on a vector this function built
%% with `h.vec.new` (marked `P|root` in `ml`: its slots hold values, whereas a raw f64 struct field boxes afresh).
xa_air_h2l_vs_reuse_p(Tag, Root, Ml) ->
    ((Tag =:= "R") andalso (not al_null(xa_sb_get_val(("P|" ++ Root), Ml)))).

%% Result of a dominating length read of `root` that a polymorphic `len` read may stand down for: any typed
%% family's read, which verified its kind and returned the same element count `len` would. The reverse never
%% holds, so a typed read only ever reuses its own kind's key.
xa_air_h2l_vs_gen_prev(Root, Kts, Avail) ->
    case (Kts =:= nil orelse Kts =:= []) of
        true -> nil;
        false ->
            V = xa_sb_get_val(xa_air_h2l_vs_key(("N" ++ al_car(Kts)), Root, nil), Avail),
            case (V =:= nil orelse V =:= []) of
                true -> xa_air_h2l_vs_gen_prev(Root, al_cdr(Kts), Avail);
                false -> V
            end
    end.

%% Walk block instructions in order, recording verified vector shapes and redundant reads.
xa_air_h2l_vs_insts(Insts, I, N, Subst, Valtbl, Blocks, DataMap, CseOk, Avail, Ml, Plain, Vne, Acc) ->
    case (I >= N) of
        true -> al_cons([Avail, Ml, Plain], Acc);
        false ->
            Ins = al_at(Insts, I),
            Isv = (is_tuple(Ins) andalso element(1, Ins) =:= al_vec),
            Op0 = case al_truthy(Isv) of
                true -> al_at(Ins, 2);
                false -> xa_air_inst_op(Ins)
            end,
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            C0 = case (al_len(Op) > 0) of
                true -> al_at(Op, 0);
                false -> 0
            end,
            D = case (((C0 =:= 99) andalso (Op =:= "call.rt")) orelse
                ((C0 =:= 104) andalso
                    (al_len(Op) >= 6) andalso
                    (al_truthy(string_eq_at(Op, 0, "h.vec.")) orelse (Op =:= "h.str.len")))) of
                true -> xa_air_h2l_vs_desc(Op, Ins, Subst, Valtbl, Blocks);
                false -> nil
            end,
            case (D =:= nil orelse D =:= []) of
                true ->
                    Vl = case (al_truthy(CseOk) andalso (al_len(Vne) > 0)) of
                        true -> xa_air_h2l_vs_vload_slot(Ins, Subst);
                        false -> nil
                    end,
                    Fwd = case (Vl =:= nil orelse Vl =:= []) of
                        true -> nil;
                        false -> xa_air_h2l_vs_vne_get(al_car(Vl), al_cdr(Vl), Vne)
                    end,
                    case (not (Fwd =:= nil orelse Fwd =:= [])) of
                        true ->
                            Dsts = case al_truthy(Isv) of
                                true -> al_at(Ins, 1);
                                false -> xa_air_inst_dsts(Ins)
                            end,
                            xa_air_h2l_vs_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Subst,
                                Valtbl,
                                Blocks,
                                DataMap,
                                CseOk,
                                Avail,
                                Ml,
                                Plain,
                                Vne,
                                al_vec([
                                    xa_sb_put(al_car(al_car(Dsts)), Fwd, al_at(Acc, 0)),
                                    al_at(Acc, 1),
                                    al_at(Acc, 2),
                                    al_at(Acc, 3),
                                    al_at(Acc, 4),
                                    al_at(Acc, 5),
                                    al_at(Acc, 6)
                                ])
                            );
                        false ->
                            Lenof = al_at(Acc, 2),
                            Ct = case (al_len(Lenof) =:= 0) of
                                true -> nil;
                                false -> xa_air_h2l_vs_cmp_truth(Op, Ins, Valtbl, Blocks, Lenof, Ml)
                            end,
                            IsHc = ((C0 =:= 104) andalso (Op =:= "h.const")),
                            IsConstVec = case al_truthy(IsHc) of
                                true ->
                                    begin
                                        Dsts_1 = case al_truthy(Isv) of
                                            true -> al_at(Ins, 1);
                                            false -> xa_air_inst_dsts(Ins)
                                        end,
                                        Args = case al_truthy(Isv) of
                                            true -> al_at(Ins, 3);
                                            false -> xa_air_inst_args(Ins)
                                        end,
                                        ((is_list(Dsts_1) andalso Dsts_1 =/= []) andalso
                                            al_null(al_cdr(Dsts_1)) andalso
                                            (is_list(Args) andalso Args =/= []) andalso
                                            (xa_air_v_op_tag(al_car(Args)) =:= 'imm-data') andalso
                                            (xa_sb_get_val(al_str(xa_air_v_op_arg1(al_car(Args))), DataMap) =:= "vec"))
                                    end;
                                false -> nil
                            end,
                            Nplain = case al_truthy(IsConstVec) of
                                true ->
                                    xa_sb_put(
                                        al_car(al_car(case al_truthy(Isv) of
                                            true -> al_at(Ins, 1);
                                            false -> xa_air_inst_dsts(Ins)
                                        end)),
                                        true,
                                        Plain
                                    );
                                false -> Plain
                            end,
                            Nvne = case ((al_len(Vne) > 0) andalso al_truthy(xa_air_h2l_vs_call_clobbers_p(Ins))) of
                                true -> #{};
                                false -> Vne
                            end,
                            Dr = case (al_len(Nplain) =:= 0) of
                                true -> nil;
                                false -> xa_air_h2l_vs_dyn_vec_root(Ins, Subst)
                            end,
                            Pi = case ((not (Dr =:= nil orelse Dr =:= [])) andalso al_truthy(xa_sb_has_p(Dr, Nplain))) of
                                true ->
                                    xa_sb_put(
                                        al_car(al_car(case al_truthy(Isv) of
                                            true -> al_at(Ins, 1);
                                            false -> xa_air_inst_dsts(Ins)
                                        end)),
                                        true,
                                        al_at(Acc, 4)
                                    );
                                false -> al_at(Acc, 4)
                            end,
                            Nacc = case ((Ct =:= nil orelse Ct =:= []) andalso (Pi =:= al_at(Acc, 4))) of
                                true -> Acc;
                                false ->
                                    al_vec([
                                        al_at(Acc, 0),
                                        al_at(Acc, 1),
                                        al_at(Acc, 2),
                                        case (Ct =:= nil orelse Ct =:= []) of
                                            true -> al_at(Acc, 3);
                                            false ->
                                                xa_sb_put(
                                                    al_car(al_car(case al_truthy(Isv) of
                                                        true -> al_at(Ins, 1);
                                                        false -> xa_air_inst_dsts(Ins)
                                                    end)),
                                                    Ct,
                                                    al_at(Acc, 3)
                                                )
                                        end,
                                        Pi,
                                        al_at(Acc, 5),
                                        al_at(Acc, 6)
                                    ])
                            end,
                            case ((C0 =:= 104) andalso ((Op =:= "h.fx.add") orelse (Op =:= "h.add"))) of
                                true -> Ml1 = xa_air_wproof_lin_add_off(
                                    Op,
                                    Ins,
                                    Subst,
                                    Valtbl,
                                    Blocks,
                                    xa_air_h2l_bce_add_fact(Op, Ins, Subst, Valtbl, Blocks, Ml)
                                ),
                                xa_air_h2l_vs_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    Subst,
                                    Valtbl,
                                    Blocks,
                                    DataMap,
                                    CseOk,
                                    Avail,
                                    Ml1,
                                    Nplain,
                                    Nvne,
                                    Nacc
                                );
                                false -> case (((C0 =:= 104) andalso ((Op =:= "h.vec.ref") orelse (Op =:= "h.str.byte"))) orelse
                                    ((C0 =:= 99) andalso (Op =:= "call.rt"))) of
                                    true -> Vr = xa_air_h2l_bce_var_read(Op, Ins, Subst, Valtbl, Blocks),
                                    Nacc2 = case ((not (Vr =:= nil orelse Vr =:= [])) andalso
                                        al_truthy(xa_air_h2l_bce_inb_p(al_car(Vr), al_cdr(Vr), Ml))) of
                                        true ->
                                            vec_set(
                                                Nacc,
                                                1,
                                                xa_sb_put(
                                                    al_car(al_car(case al_truthy(Isv) of
                                                        true -> al_at(Ins, 1);
                                                        false -> xa_air_inst_dsts(Ins)
                                                    end)),
                                                    true,
                                                    al_at(Nacc, 1)
                                                )
                                            );
                                        false -> Nacc
                                    end,
                                    xa_air_h2l_vs_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        Subst,
                                        Valtbl,
                                        Blocks,
                                        DataMap,
                                        CseOk,
                                        Avail,
                                        Ml,
                                        Nplain,
                                        Nvne,
                                        Nacc2
                                    );
                                    false -> xa_air_h2l_vs_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        Subst,
                                        Valtbl,
                                        Blocks,
                                        DataMap,
                                        CseOk,
                                        Avail,
                                        Ml,
                                        Nplain,
                                        Nvne,
                                        Nacc
                                    )
                                end
                            end
                    end;
                false ->
                    Tag = al_nth(0, D),
                    Root = al_nth(1, D),
                    K = al_nth(2, D),
                    Kt = xa_air_h2l_vs_tag_kt(Tag),
                    Dst = al_car(al_car(xa_air_inst_dsts(Ins))),
                    Key = xa_air_h2l_vs_key(Tag, Root, K),
                    Fwd_1 = case (al_truthy(CseOk) andalso ((Tag =:= "R") orelse (Tag =:= "A"))) of
                        true -> xa_air_h2l_vs_vne_get(Root, K, Vne);
                        false -> nil
                    end,
                    Prev = case (not (Fwd_1 =:= nil orelse Fwd_1 =:= [])) of
                        true -> Fwd_1;
                        false -> case ((not al_truthy(CseOk)) orelse
                            (Tag =:= "V") orelse
                            (Tag =:= "A") orelse
                            (Tag =:= "T") orelse
                            (Tag =:= "G") orelse
                            ((Tag =:= "R") andalso (not al_truthy(xa_air_h2l_vs_reuse_p(Tag, Root, Ml))))) of
                            true -> nil;
                            false -> case (not al_null(xa_sb_get_val(Key, Avail))) of
                                true -> xa_sb_get_val(Key, Avail);
                                false -> case (Tag =:= "Ngen") of
                                    true -> xa_air_h2l_vs_gen_prev(Root, xa_air_h2l_vs_kind_tags(), Avail);
                                    false -> nil
                                end
                            end
                        end
                    end,
                    Lenof_1 = case (Kt =:= nil orelse Kt =:= []) of
                        true -> al_at(Acc, 2);
                        false -> xa_sb_put(Dst, al_cons(Root, Kt), al_at(Acc, 2))
                    end,
                    Pi_1 = case ((not (Tag =:= "V")) andalso al_truthy(xa_sb_has_p(Root, Plain))) of
                        true -> xa_sb_put(Dst, true, al_at(Acc, 4));
                        false -> al_at(Acc, 4)
                    end,
                    case (Tag =:= "V") of
                        true -> Vargs = xa_air_inst_args(Ins),
                        Ev = case (al_truthy(CseOk) andalso (K =< 12)) of
                            true -> xa_air_h2l_vs_vn_args(Vargs, Subst, al_at(Acc, 0), nil);
                            false -> nil
                        end,
                        Nvne_1 = case (Ev =:= nil orelse Ev =:= []) of
                            true -> Vne;
                            false -> xa_sb_put(Root, Ev, Vne)
                        end,
                        xa_air_h2l_vs_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Subst,
                            Valtbl,
                            Blocks,
                            DataMap,
                            CseOk,
                            Avail,
                            xa_sb_put(
                                ("P|" ++ Root),
                                1,
                                xa_air_h2l_vs_set_exact(Root, "vec", K, xa_air_h2l_vs_raise(Root, K, Ml))
                            ),
                            xa_sb_put(Root, true, Plain),
                            Nvne_1,
                            Acc
                        );
                        false -> case ((not (Prev =:= nil orelse Prev =:= [])) andalso
                            ((Kt =:= nil orelse Kt =:= []) orelse
                                al_null(xa_air_h2l_bce_len_exact(Kt, Root, Ins, Valtbl, Blocks, Ml)))) of
                            true -> xa_air_h2l_vs_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Subst,
                                Valtbl,
                                Blocks,
                                DataMap,
                                CseOk,
                                Avail,
                                Ml,
                                Plain,
                                Vne,
                                al_vec([
                                    xa_sb_put(Dst, Prev, al_at(Acc, 0)),
                                    al_at(Acc, 1),
                                    Lenof_1,
                                    al_at(Acc, 3),
                                    Pi_1,
                                    al_at(Acc, 5),
                                    al_at(Acc, 6)
                                ])
                            );
                            false -> case (not (Kt =:= nil orelse Kt =:= [])) of
                                true -> Ex = xa_air_h2l_bce_len_exact(Kt, Root, Ins, Valtbl, Blocks, Ml),
                                Lenk = case (Ex =:= nil orelse Ex =:= []) of
                                    true -> al_at(Acc, 5);
                                    false -> xa_sb_put(Dst, Ex, al_at(Acc, 5))
                                end,
                                xa_air_h2l_vs_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    Subst,
                                    Valtbl,
                                    Blocks,
                                    DataMap,
                                    CseOk,
                                    case al_truthy(CseOk) of
                                        true -> xa_sb_put(Key, Dst, Avail);
                                        false -> Avail
                                    end,
                                    Ml,
                                    Plain,
                                    Vne,
                                    al_vec([al_at(Acc, 0), al_at(Acc, 1), Lenof_1, al_at(Acc, 3), Pi_1, Lenk, al_at(Acc, 6)])
                                );
                                false -> case (Tag =:= "G") of
                                    true -> Ex_1 = xa_air_h2l_vs_exact_any_kind(Root, Ml),
                                    Nk = case (Ex_1 =:= nil orelse Ex_1 =:= []) of
                                        true -> nil;
                                        false -> al_wrap((Ex_1 + K))
                                    end,
                                    Ok = ((not (Nk =:= nil orelse Nk =:= [])) andalso (Nk >= 0)),
                                    Inb = case al_truthy(Ok) of
                                        true -> xa_sb_put(Dst, true, al_at(Acc, 1));
                                        false -> al_at(Acc, 1)
                                    end,
                                    Negk = case al_truthy(Ok) of
                                        true -> xa_sb_put(Dst, Nk, al_at(Acc, 6));
                                        false -> al_at(Acc, 6)
                                    end,
                                    xa_air_h2l_vs_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        Subst,
                                        Valtbl,
                                        Blocks,
                                        DataMap,
                                        CseOk,
                                        Avail,
                                        Ml,
                                        Plain,
                                        Vne,
                                        al_vec([al_at(Acc, 0), Inb, Lenof_1, al_at(Acc, 3), Pi_1, al_at(Acc, 5), Negk])
                                    );
                                    false -> Akey = ("A|" ++ Root),
                                    H0 = xa_air_h2l_bce_minlen(Root, Ml),
                                    H1 = xa_sb_get_val(Akey, Ml),
                                    Have = case (H1 =:= nil orelse H1 =:= []) of
                                        true -> H0;
                                        false -> case (H0 =:= nil orelse H0 =:= []) of
                                            true -> H1;
                                            false -> case (H1 > H0) of
                                                true -> H1;
                                                false -> H0
                                            end
                                        end
                                    end,
                                    Inb_1 = case ((not (Have =:= nil orelse Have =:= [])) andalso (Have > K)) of
                                        true -> xa_sb_put(Dst, true, al_at(Acc, 1));
                                        false -> al_at(Acc, 1)
                                    end,
                                    xa_air_h2l_vs_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        Subst,
                                        Valtbl,
                                        Blocks,
                                        DataMap,
                                        CseOk,
                                        case (al_truthy(CseOk) andalso al_truthy(xa_air_h2l_vs_reuse_p(Tag, Root, Ml))) of
                                            true -> xa_sb_put(Key, Dst, Avail);
                                            false -> Avail
                                        end,
                                        xa_air_h2l_vs_raise(
                                            case (Tag =:= "A") of
                                                true -> Akey;
                                                false -> Root
                                            end,
                                            al_wrap((K + 1)),
                                            Ml
                                        ),
                                        Plain,
                                        Vne,
                                        al_vec([al_at(Acc, 0), Inb_1, Lenof_1, al_at(Acc, 3), Pi_1, al_at(Acc, 5), al_at(Acc, 6)])
                                    )
                                end
                            end
                        end
                    end
            end
    end.

%% Member test on a list of SSA name strings.
xa_air_h2l_bce_mem_p(S, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= S) of
            true -> true;
            false -> xa_air_h2l_bce_mem_p(S, al_cdr(Xs))
        end
    end.

%% True when some name of `xs` is a member of `ys`.
xa_air_h2l_bce_any_mem_p(Xs, Ys) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_h2l_bce_mem_p(al_car(Xs), Ys)) of
            true -> true;
            false -> xa_air_h2l_bce_any_mem_p(al_cdr(Xs), Ys)
        end
    end.

%% Union of two name lists: `xs` plus every name of `ys` it lacks.
xa_air_h2l_bce_union(Xs, Ys) ->
    case (Ys =:= nil orelse Ys =:= []) of
        true -> Xs;
        false -> case al_truthy(xa_air_h2l_bce_mem_p(al_car(Ys), Xs)) of
            true -> xa_air_h2l_bce_union(Xs, al_cdr(Ys));
            false -> xa_air_h2l_bce_union(al_cons(al_car(Ys), Xs), al_cdr(Ys))
        end
    end.

%% Equal-length class of `r`, which always contains `r` itself.
xa_air_h2l_bce_class(R, Ml) ->
    Q = xa_sb_get_val(("Q|" ++ R), Ml),
    case (Q =:= nil orelse Q =:= []) of
        true -> [R];
        false -> Q
    end.

%% Publish class `cls` under the `Q|` key of every member in `ms`, so the relation stays symmetric.
xa_air_h2l_bce_put_class(Ms, Cls, Ml) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Ml;
        false -> xa_air_h2l_bce_put_class(al_cdr(Ms), Cls, xa_sb_put(("Q|" ++ al_car(Ms)), Cls, Ml))
    end.

%% Record `len ra == len rb` by merging both classes; a class past 16 members is not grown (the fact is dropped).
xa_air_h2l_bce_eqlen(Ra, Rb, Ml) ->
    case ((Ra =:= nil orelse Ra =:= []) orelse (Rb =:= nil orelse Rb =:= []) orelse (Ra =:= Rb)) of
        true -> Ml;
        false ->
            Cls = xa_air_h2l_bce_union(xa_air_h2l_bce_class(Ra, Ml), xa_air_h2l_bce_class(Rb, Ml)),
            case (xa_list_len(Cls) > 16) of
                true -> Ml;
                false -> xa_air_h2l_bce_put_class(Cls, Cls, Ml)
            end
    end.

%% Largest positive minimum length `ml` proves for a member of `ms`, else `best`.
xa_air_h2l_bce_minlen_loop(Ms, Ml, Best) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Best;
        false ->
            V = xa_sb_get_val(al_car(Ms), Ml),
            xa_air_h2l_bce_minlen_loop(
                al_cdr(Ms),
                Ml,
                case (is_number(V) andalso (V > Best)) of
                    true -> V;
                    false -> Best
                end
            )
    end.

%% Proven minimum length of `r` through its equal-length class, or nil when none is positive.
xa_air_h2l_bce_minlen(R, Ml) ->
    M = xa_air_h2l_bce_minlen_loop(xa_air_h2l_bce_class(R, Ml), Ml, 0),
    case (M > 0) of
        true -> M;
        false -> nil
    end.

%% Record `i < len r` and propagate through dominating H2L-local ` lin:` length relations.
xa_air_h2l_bce_add_ub(I, R, Ml) ->
    Cur = xa_sb_get_val(("B|" ++ I), Ml),
    Ml1 = case al_truthy(xa_air_h2l_bce_mem_p(R, Cur)) of
        true -> Ml;
        false -> xa_sb_put(("B|" ++ I), al_cons(R, Cur), Ml)
    end,
    xa_air_lin_ub_closure(I, R, Ml1).

%% Record `i < k`, keeping the tightest bound; bounds outside `1 .. 2^28` are not recorded.
xa_air_h2l_bce_add_kb(I, K, Ml) ->
    Cur = xa_sb_get_val(("K|" ++ I), Ml),
    case ((K < 1) orelse (K > 268435454) orelse (is_number(Cur) andalso (Cur =< K))) of
        true -> Ml;
        false -> xa_sb_put(("K|" ++ I), K, Ml)
    end.

%% Record `i >= 0`.
xa_air_h2l_bce_add_ge0(I, Ml) ->
    case (I =:= nil orelse I =:= []) of
        true -> Ml;
        false -> xa_sb_put(("Z|" ++ I), true, Ml)
    end.

%% Fixnum value of an operand defined by a fixnum `h.const`, else nil (AIR-H comparisons take `val` operands only).
xa_air_h2l_bce_const(Op, Valtbl, Blocks) ->
    C = xa_air_h2l_const_fixnum(Op, Valtbl, Blocks),
    case (is_list(C) andalso C =/= []) of
        true -> al_cdr(C);
        false -> nil
    end.

%% True when operand `op` is proven non-negative: a non-negative fixnum constant, or a value with a `Z|` fact.
xa_air_h2l_bce_ge0_p(Op, Subst, Valtbl, Blocks, Ml) ->
    K = xa_air_h2l_bce_const(Op, Valtbl, Blocks),
    case (not (K =:= nil orelse K =:= [])) of
        true -> (K >= 0);
        false ->
            R = xa_air_h2l_vs_root(Op, Subst),
            ((not (R =:= nil orelse R =:= [])) andalso (not al_null(xa_sb_get_val(("Z|" ++ R), Ml))))
    end.

%% True when value `r` is bounded above by a length or a constant.
xa_air_h2l_bce_bounded_p(R, Ml) ->
    ((not al_null(xa_sb_get_val(("B|" ++ R), Ml))) orelse
        (not al_null(xa_sb_get_val(("K|" ++ R), Ml)))).

%% Interval `(lo . hi)` (inclusive lower and exclusive upper bound, nil when open) that `i REL k` having value
%% `truth` implies for `i`, or nil.
xa_air_h2l_bce_cint(Rel, Truth, K) ->
    case (al_truthy(Truth) andalso (Rel =:= lt)) of
        true -> al_cons(nil, K);
        false -> case (al_truthy(Truth) andalso (Rel =:= le)) of
            true -> al_cons(nil, al_wrap((K + 1)));
            false -> case (al_truthy(Truth) andalso (Rel =:= gt)) of
                true -> [al_wrap((K + 1))];
                false -> case (al_truthy(Truth) andalso (Rel =:= ge)) of
                    true -> [K];
                    false -> case (al_truthy(Truth) andalso (Rel =:= eq)) of
                        true -> al_cons(K, al_wrap((K + 1)));
                        false -> case al_truthy(Truth) of
                            true -> nil;
                            false -> case (Rel =:= lt) of
                                true -> [K];
                                false -> case (Rel =:= le) of
                                    true -> [al_wrap((K + 1))];
                                    false -> case (Rel =:= gt) of
                                        true -> al_cons(nil, al_wrap((K + 1)));
                                        false -> case (Rel =:= ge) of
                                            true -> al_cons(nil, K);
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

%% Facts of `i REL k` for index root `i` and fixnum constant `k`: a lower bound of at least 0 gives `Z|i`, an upper
%% bound gives `K|i`.
xa_air_h2l_bce_idx_const(I, Rel, Truth, K, Ml) ->
    Iv = xa_air_h2l_bce_cint(Rel, Truth, K),
    case ((I =:= nil orelse I =:= []) orelse (Iv =:= nil orelse Iv =:= [])) of
        true -> Ml;
        false ->
            Ml1 = case ((not al_null(al_car(Iv))) andalso (al_car(Iv) >= 0)) of
                true -> xa_air_h2l_bce_add_ge0(I, Ml);
                false -> Ml
            end,
            case al_null(al_cdr(Iv)) of
                true -> Ml1;
                false -> xa_air_h2l_bce_add_kb(I, al_cdr(Iv), Ml1)
            end
    end.

%% Facts of `i REL len r`: only `i < len r` (a true `<` or a false `>=`) bounds an index.
xa_air_h2l_bce_idx_len(I, Rel, Truth, R, Ml) ->
    case ((not (I =:= nil orelse I =:= [])) andalso
        (not (R =:= nil orelse R =:= [])) andalso
        ((al_truthy(Truth) andalso (Rel =:= lt)) orelse ((not al_truthy(Truth)) andalso (Rel =:= ge)))) of
        true -> xa_air_h2l_bce_add_ub(I, R, Ml);
        false -> Ml
    end.

%% Relational facts of branch condition `c-op` taking value `truth`: compound exact linear relations, equality of
%% two length reads, length read against index, and constant against index. `lenof` maps length reads to `(root . kind)`.
xa_air_h2l_bce_cond_fact(COp, Truth, Subst, Valtbl, Blocks, Lenof, Ml) ->
    Ins = case (xa_air_v_op_tag(COp) =:= var) of
        true -> xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(COp), Valtbl, Blocks);
        false -> nil
    end,
    case (Ins =:= nil orelse Ins =:= []) of
        true -> Ml;
        false ->
            Op = al_str(xa_air_inst_op(Ins)),
            Rel = xa_air_h2l_vs_rel(Op),
            Args = xa_air_inst_args(Ins),
            case ((Rel =:= nil orelse Rel =:= []) orelse (not (xa_list_len(Args) =:= 2))) of
                true -> Ml;
                false ->
                    xa_air_h2l_bce_cmp_fact(
                        Op,
                        Rel,
                        Truth,
                        al_nth(0, Args),
                        al_nth(1, Args),
                        Subst,
                        Valtbl,
                        Blocks,
                        Lenof,
                        Ml
                    )
            end
    end.

%% Dispatch of `xa-air-h2l-bce-cond-fact` on the shapes of the two comparison operands `a REL b`.
xa_air_h2l_bce_cmp_fact(Op, Rel, Truth, A, B, Subst, Valtbl, Blocks, Lenof, Ml) ->
    La = case (xa_air_v_op_tag(A) =:= var) of
        true -> xa_sb_get_val(xa_air_v_op_arg1(A), Lenof);
        false -> nil
    end,
    Lb = case (xa_air_v_op_tag(B) =:= var) of
        true -> xa_sb_get_val(xa_air_v_op_arg1(B), Lenof);
        false -> nil
    end,
    Ka = case (La =:= nil orelse La =:= []) of
        true -> xa_air_h2l_bce_const(A, Valtbl, Blocks);
        false -> nil
    end,
    Kb = case (Lb =:= nil orelse Lb =:= []) of
        true -> xa_air_h2l_bce_const(B, Valtbl, Blocks);
        false -> nil
    end,
    Lp = xa_air_lin_cmp_pair(Op, A, B, La, Lb, Ka, Kb, Subst, Valtbl, Blocks, Lenof),
    Ml1 = case (Lp =:= nil orelse Lp =:= []) of
        true -> Ml;
        false -> xa_air_lin_cmp_fact(Op, Rel, Truth, al_car(Lp), al_cdr(Lp), Ml)
    end,
    case ((not (La =:= nil orelse La =:= [])) andalso (not (Lb =:= nil orelse Lb =:= []))) of
        true -> case (al_truthy(Truth) andalso (Rel =:= eq)) of
            true -> xa_air_h2l_bce_eqlen(al_car(La), al_car(Lb), Ml1);
            false -> Ml1
        end;
        false -> case (not (La =:= nil orelse La =:= [])) of
            true -> case (Kb =:= nil orelse Kb =:= []) of
                true ->
                    xa_air_h2l_bce_idx_len(
                        xa_air_h2l_vs_root(B, Subst),
                        xa_air_h2l_vs_flip(Rel),
                        Truth,
                        al_car(La),
                        Ml1
                    );
                false -> Ml1
            end;
            false -> case (not (Lb =:= nil orelse Lb =:= [])) of
                true -> case (Ka =:= nil orelse Ka =:= []) of
                    true -> xa_air_h2l_bce_idx_len(xa_air_h2l_vs_root(A, Subst), Rel, Truth, al_car(Lb), Ml1);
                    false -> Ml1
                end;
                false -> case ((Ka =:= nil orelse Ka =:= []) andalso (not (Kb =:= nil orelse Kb =:= []))) of
                    true -> xa_air_h2l_bce_idx_const(xa_air_h2l_vs_root(A, Subst), Rel, Truth, Kb, Ml1);
                    false -> case ((Kb =:= nil orelse Kb =:= []) andalso (not (Ka =:= nil orelse Ka =:= []))) of
                        true -> xa_air_h2l_bce_idx_const(xa_air_h2l_vs_root(B, Subst), xa_air_h2l_vs_flip(Rel), Truth, Ka, Ml1);
                        false -> Ml1
                    end
                end
            end
        end
    end.

%% `Z|` fact for the result of `x + c` (`0 <= c <= 1024`, either operand order) when `x` is non-negative and bounded
%% above by a length or a constant, so the fixnum sum can neither wrap nor go negative.
xa_air_h2l_bce_add_fact(Op, Ins, Subst, Valtbl, Blocks, Ml) ->
    Args = xa_air_inst_args(Ins),
    Dsts = xa_air_inst_dsts(Ins),
    case (not (((Op =:= "h.fx.add") orelse (Op =:= "h.add")) andalso
        (xa_list_len(Args) =:= 2) andalso
        (is_list(Dsts) andalso Dsts =/= []) andalso
        al_null(al_cdr(Dsts)))) of
        true -> Ml;
        false ->
            Kb = xa_air_h2l_bce_const(al_nth(1, Args), Valtbl, Blocks),
            K = case (Kb =:= nil orelse Kb =:= []) of
                true -> xa_air_h2l_bce_const(al_nth(0, Args), Valtbl, Blocks);
                false -> Kb
            end,
            X = case (Kb =:= nil orelse Kb =:= []) of
                true -> al_nth(1, Args);
                false -> al_nth(0, Args)
            end,
            Xr = xa_air_h2l_vs_root(X, Subst),
            case ((not (K =:= nil orelse K =:= [])) andalso
                (K >= 0) andalso
                (K =< 1024) andalso
                (not (Xr =:= nil orelse Xr =:= [])) andalso
                al_truthy(xa_air_h2l_bce_ge0_p(X, Subst, Valtbl, Blocks, Ml)) andalso
                al_truthy(xa_air_h2l_bce_bounded_p(Xr, Ml))) of
                true -> xa_air_h2l_bce_add_ge0(al_car(al_car(Dsts)), Ml);
                false -> Ml
            end
    end.

%% `(root . index-root)` of an element read with a variable `val` index: `h.vec.ref` or a typed `rt_b_*_vec_ref`
%% reader. Constant indices take the `R`/`T` descriptor path instead, so they yield nil here.
xa_air_h2l_bce_var_read(Op, Ins, Subst, Valtbl, Blocks) ->
    Args = xa_air_inst_args(Ins),
    Dsts = xa_air_inst_dsts(Ins),
    case (not ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts)))) of
        true -> nil;
        false -> case (((Op =:= "h.vec.ref") orelse (Op =:= "h.str.byte")) andalso (xa_list_len(Args) =:= 2)) of
            true -> xa_air_h2l_bce_var_read_ops(al_nth(0, Args), al_nth(1, Args), Subst, Valtbl, Blocks);
            false -> case ((Op =:= "call.rt") andalso
                (xa_list_len(Args) =:= 3) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
                al_truthy(xa_air_h2l_vs_tref_rt_p(al_str(xa_air_v_op_arg1(al_car(Args)))))) of
                true -> xa_air_h2l_bce_var_read_ops(al_nth(1, Args), al_nth(2, Args), Subst, Valtbl, Blocks);
                false -> nil
            end
        end
    end.

%% Roots of a read's vector and `val` index operands, nil for an immediate or constant index.
xa_air_h2l_bce_var_read_ops(VOp, IOp, Subst, Valtbl, Blocks) ->
    R = xa_air_h2l_vs_root(VOp, Subst),
    Ir = xa_air_h2l_vs_root(IOp, Subst),
    case ((R =:= nil orelse R =:= []) orelse
        (Ir =:= nil orelse Ir =:= []) orelse
        (not (xa_air_v_op_type(IOp, Valtbl) =:= "val")) orelse
        (not al_null(xa_air_h2l_bce_const(IOp, Valtbl, Blocks)))) of
        true -> nil;
        false -> al_cons(R, Ir)
    end.

%% True when index root `i` is proven within `[0, len r)`: non-negative, and below the length of a member of `r`'s
%% class (directly or via ` lin:` relations) or below a constant that the class's proven minimum length reaches.
xa_air_h2l_bce_inb_p(R, I, Ml) ->
    case (not al_null(xa_sb_get_val(("Z|" ++ I), Ml))) of
        true ->
            begin
                Bi = xa_sb_get_val(("B|" ++ I), Ml),
                Cls = xa_air_h2l_bce_class(R, Ml),
                case xa_air_h2l_bce_any_mem_p(Bi, Cls) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case case (is_list(Bi) andalso Bi =/= []) of
                            true ->
                                case (not al_null(xa_sb_get_val((" lin?|" ++ R), Ml))) of
                                    true ->
                                        xa_air_lin_bfs(Bi, nil, Cls, Ml, #{}, 32);
                                    false -> nil
                                end;
                            false -> nil
                        end of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                begin
                                    K = xa_sb_get_val(("K|" ++ I), Ml),
                                    M = xa_air_h2l_bce_minlen(R, Ml),
                                    (is_number(K) andalso is_number(M) andalso (K =< M))
                                end
                        end
                end
            end;
        false -> nil
    end.

%% Relational step of one non-descriptor instruction: record a non-negative sum and mark a variable-index read proven
%% in bounds in the `inb` slot of `acc`. Returns `(ml . acc)`.
xa_air_h2l_bce_inst(Op, Ins, Subst, Valtbl, Blocks, Ml, Acc) ->
    Ml1 = xa_air_wproof_lin_add_off(
        Op,
        Ins,
        Subst,
        Valtbl,
        Blocks,
        xa_air_h2l_bce_add_fact(Op, Ins, Subst, Valtbl, Blocks, Ml)
    ),
    Vr = xa_air_h2l_bce_var_read(Op, Ins, Subst, Valtbl, Blocks),
    case ((not (Vr =:= nil orelse Vr =:= [])) andalso
        al_truthy(xa_air_h2l_bce_inb_p(al_car(Vr), al_cdr(Vr), Ml1))) of
        true -> al_cons(Ml1, vec_set(Acc, 1, xa_sb_put(al_car(al_car(xa_air_inst_dsts(Ins))), true, al_at(Acc, 1))));
        false -> al_cons(Ml1, Acc)
    end.

%% Loop-header induction for block `b`: proves `ge0` obligations `(pred param arg)` and exact-unchanged-SSA linear
%% relation obligations `('lin pred param src fwd arg)` checked by `xa-air-h2l-bce-obl-fail`; `deny` blocks retries.
xa_air_h2l_bce_induct(B, Blocks, PredsM, Subst, Valtbl, Ends, Deny, Ml, Obl) ->
    Blk = al_at(Blocks, B),
    Ps = xa_air_blk_params(Blk),
    Preds = xa_sb_get_val(B, PredsM),
    case ((Ps =:= nil orelse Ps =:= []) orelse
        (Preds =:= nil orelse Preds =:= []) orelse
        (Deny =:= true)) of
        true -> al_cons(Ml, Obl);
        false ->
            xa_air_h2l_bce_induct_params(
                Ps,
                0,
                xa_air_blk_name(Blk),
                Preds,
                Blocks,
                Subst,
                Valtbl,
                Ends,
                Deny,
                Ml,
                Obl
            )
    end.

%% Induction over block parameters `ps` (parameter index `j` onward) of the block named `bname`.
xa_air_h2l_bce_induct_params(Ps, J, Bname, Preds, Blocks, Subst, Valtbl, Ends, Deny, Ml, Obl) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(Ml, Obl);
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            Vp = ((not (Pn =:= nil orelse Pn =:= [])) andalso (al_str(xa_air_v_param_type(P)) =:= "val")),
            R = case ((not al_truthy(Vp)) orelse al_truthy(xa_sb_has_p(Pn, Deny))) of
                true -> [nil];
                false -> xa_air_h2l_bce_induct_edges(Preds, J, Pn, Bname, Blocks, Subst, Valtbl, Ends, nil)
            end,
            Ml1 = case al_truthy(al_car(R)) of
                true -> xa_air_h2l_bce_add_ge0(Pn, Ml);
                false -> Ml
            end,
            Obl1 = case al_truthy(al_car(R)) of
                true -> xa_append_fast(al_cdr(R), Obl);
                false -> Obl
            end,
            Lr = case ((not al_truthy(Vp)) orelse al_truthy(xa_sb_has_p(("L|" ++ Pn), Deny))) of
                true -> al_cons(Ml1, Obl1);
                false -> xa_air_lin_induct_param(Preds, J, Pn, Bname, Blocks, Subst, Ends, Ml1, Obl1)
            end,
            xa_air_h2l_bce_induct_params(
                al_cdr(Ps),
                al_wrap((J + 1)),
                Bname,
                Preds,
                Blocks,
                Subst,
                Valtbl,
                Ends,
                Deny,
                al_car(Lr),
                al_cdr(Lr)
            )
    end.

%% Check parameter `j` (`pn`) on every edge into `bname` from the blocks `preds`: `(ok . obligations)`.
xa_air_h2l_bce_induct_edges(Preds, J, Pn, Bname, Blocks, Subst, Valtbl, Ends, Acc) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> al_cons(true, Acc);
        false ->
            Pd = al_car(Preds),
            Term = xa_air_blk_term(al_at(Blocks, Pd)),
            Eds = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_sb_get_val(Bname, xa_air_h2l_rec_edge_args(xa_air_term_args(Term), Pd, #{}))
            end,
            R = case (Eds =:= nil orelse Eds =:= []) of
                true -> [nil];
                false -> xa_air_h2l_bce_induct_args(Eds, J, Pn, xa_sb_get_val(Pd, Ends), Subst, Valtbl, Blocks, Acc)
            end,
            case al_truthy(al_car(R)) of
                true -> xa_air_h2l_bce_induct_edges(al_cdr(Preds), J, Pn, Bname, Blocks, Subst, Valtbl, Ends, al_cdr(R));
                false -> [nil]
            end
    end.

%% Check argument `j` on each edge `(pred . args)` of `eds` from one predecessor whose end facts are `pend` (nil when
%% that block is not walked yet): `(ok . obligations)`.
xa_air_h2l_bce_induct_args(Eds, J, Pn, Pend, Subst, Valtbl, Blocks, Acc) ->
    case (Eds =:= nil orelse Eds =:= []) of
        true -> al_cons(true, Acc);
        false ->
            Ed = al_car(Eds),
            Args = al_cdr(Ed),
            A = case (J < xa_list_len(Args)) of
                true -> al_nth(J, Args);
                false -> nil
            end,
            case (A =:= nil orelse A =:= []) of
                true -> [nil];
                false -> case (not (Pend =:= nil orelse Pend =:= [])) of
                    true -> case al_truthy(xa_air_h2l_bce_ge0_p(A, Subst, Valtbl, Blocks, al_nth(1, Pend))) of
                        true -> xa_air_h2l_bce_induct_args(al_cdr(Eds), J, Pn, Pend, Subst, Valtbl, Blocks, Acc);
                        false -> [nil]
                    end;
                    false -> case al_truthy(xa_air_h2l_bce_back_arg_p(A, Pn, Subst, Valtbl, Blocks)) of
                        true -> xa_air_h2l_bce_induct_args(
                            al_cdr(Eds),
                            J,
                            Pn,
                            Pend,
                            Subst,
                            Valtbl,
                            Blocks,
                            al_cons([al_car(Ed), Pn, A], Acc)
                        );
                        false -> [nil]
                    end
                end
            end
    end.

%% Back-edge argument shape worth assuming for parameter `pn`: the parameter itself, a non-negative constant, or a
%% value an `h.fx.add`/`h.add` defines (the obligation check still proves it).
xa_air_h2l_bce_back_arg_p(A, Pn, Subst, Valtbl, Blocks) ->
    K = xa_air_h2l_bce_const(A, Valtbl, Blocks),
    R = xa_air_h2l_vs_root(A, Subst),
    case (not (K =:= nil orelse K =:= [])) of
        true -> (K >= 0);
        false -> case (R =:= nil orelse R =:= []) of
            true -> nil;
            false -> case (R =:= Pn) of
                true -> true;
                false -> Ins = xa_air_h2l_vs_def_inst(R, Valtbl, Blocks),
                case (not (Ins =:= nil orelse Ins =:= [])) of
                    true ->
                        begin
                            Op = al_str(xa_air_inst_op(Ins)),
                            ((Op =:= "h.fx.add") orelse (Op =:= "h.add"))
                        end;
                    false -> nil
                end
            end
        end
    end.

%% Parameters (as a name set extending `acc`) whose back-edge obligations the finished walk does not discharge:
%% `ge0` obligations require non-negativity, `'lin` obligations require the exact unchanged dominating SSA value.
xa_air_h2l_bce_obl_fail(Obl, Subst, Valtbl, Blocks, Ends, Acc) ->
    case (Obl =:= nil orelse Obl =:= []) of
        true -> Acc;
        false ->
            O = al_car(Obl),
            IsLin = (al_car(O) =:= lin),
            Pend = xa_sb_get_val(
                al_nth(case al_truthy(IsLin) of
                    true -> 1;
                    false -> 0
                end, O),
                Ends
            ),
            Ok = case (not (Pend =:= nil orelse Pend =:= [])) of
                true ->
                    case al_truthy(IsLin) of
                        true ->
                            (((al_nth(5, O) =:= al_nth(2, O)) orelse (al_nth(5, O) =:= al_nth(4, O))) andalso
                                (not al_null(xa_sb_get_val((" lin?|" ++ al_nth(3, O)), al_nth(1, Pend)))));
                        false -> xa_air_h2l_bce_ge0_p(al_nth(2, O), Subst, Valtbl, Blocks, al_nth(1, Pend))
                    end;
                false -> nil
            end,
            xa_air_h2l_bce_obl_fail(
                al_cdr(Obl),
                Subst,
                Valtbl,
                Blocks,
                Ends,
                case al_truthy(Ok) of
                    true -> Acc;
                    false ->
                        xa_sb_put(
                            case al_truthy(IsLin) of
                                true -> ("L|" ++ al_nth(2, O));
                                false -> al_nth(1, O)
                            end,
                            true,
                            Acc
                        )
                end
            )
    end.

%% True when `n` is an exact integer within the H2L linear arithmetic budget.
xa_air_lin_ok_p(N) ->
    (is_number(N) andalso (not is_float(N)) andalso (N >= -268435454) andalso (N =< 268435454)).

%% Add `sc * len(root)` into term alist `ts` (removing zero entries); returns `'bad` on overflow or > 16 terms.
xa_air_lin_add_term(Root, Sc, Ts, Acc) ->
    case (Sc == 0) of
        true -> xa_rev_prepend(Acc, Ts);
        false -> case (Ts =:= nil orelse Ts =:= []) of
            true -> case (xa_list_len(Acc) >= 16) of
                true -> bad;
                false -> al_cons(al_cons(Root, Sc), lists:reverse(Acc))
            end;
            false -> case (al_car(al_car(Ts)) =:= Root) of
                true -> Nc = (al_cdr(al_car(Ts)) + Sc),
                case (not al_truthy(xa_air_lin_ok_p(Nc))) of
                    true -> bad;
                    false -> case (Nc == 0) of
                        true -> xa_rev_prepend(Acc, al_cdr(Ts));
                        false -> xa_rev_prepend(Acc, al_cons(al_cons(Root, Nc), al_cdr(Ts)))
                    end
                end;
                false -> xa_air_lin_add_term(Root, Sc, al_cdr(Ts), al_cons(al_car(Ts), Acc))
            end
        end
    end.

%% Exact promoting binary arithmetic `(kind a0 a1)` of `ins` (`h.add`/`h.sub`/`h.mul` or `rt_b_add`/`sub`/`mul`), else nil.
% local
xa_air_lin_arith_op(Ins) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    N = xa_list_len(Args),
    case ((N =:= 2) andalso ((Op =:= "h.add") orelse (Op =:= "h.sub") orelse (Op =:= "h.mul"))) of
        true -> [
            case (Op =:= "h.add") of
                true -> add;
                false -> case (Op =:= "h.sub") of
                    true -> sub;
                    false -> mul
                end
            end,
            al_nth(0, Args),
            al_nth(1, Args)
        ];
        false -> case ((N =:= 3) andalso (Op =:= "call.rt") andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
            true -> Cn = al_str(xa_air_v_op_arg1(al_car(Args))),
            case (Cn =:= "rt_b_add") of
                true -> [add, al_nth(1, Args), al_nth(2, Args)];
                false -> case (Cn =:= "rt_b_sub") of
                    true -> [sub, al_nth(1, Args), al_nth(2, Args)];
                    false -> case (Cn =:= "rt_b_mul") of
                        true -> [mul, al_nth(1, Args), al_nth(2, Args)];
                        false -> nil
                    end
                end
            end;
            false -> nil
        end
    end.

%% Tail-recursively resolve worklist `stk` of `(scale operand depth)` into `(c0 . terms)` over exact promoting arithmetic.
xa_air_lin_eval_stk(Stk, C0, Ts, Steps, Subst, Valtbl, Blocks, Lenof) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(C0, Ts);
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            Sc = al_nth(0, It),
            Op = al_nth(1, It),
            Dp = al_nth(2, It),
            case ((Dp > 8) orelse (Steps >= 32)) of
                true -> nil;
                false ->
                    K = xa_air_h2l_bce_const(Op, Valtbl, Blocks),
                    case (not (K =:= nil orelse K =:= [])) of
                        true -> Nc = (C0 + (Sc * K)),
                        case (al_truthy(xa_air_lin_ok_p(K)) andalso al_truthy(xa_air_lin_ok_p(Nc))) of
                            true -> xa_air_lin_eval_stk(Rem, Nc, Ts, al_wrap((Steps + 1)), Subst, Valtbl, Blocks, Lenof);
                            false -> nil
                        end;
                        false -> case (not (xa_air_v_op_tag(Op) =:= var)) of
                            true -> nil;
                            false -> Vn = xa_air_v_op_arg1(Op),
                            Lo0 = xa_sb_get_val(Vn, Lenof),
                            Rv = case (Lo0 =:= nil orelse Lo0 =:= []) of
                                true -> xa_air_h2l_resolve_var(Vn, Subst, 0);
                                false -> Vn
                            end,
                            Lo = case (Lo0 =:= nil orelse Lo0 =:= []) of
                                true -> xa_sb_get_val(Rv, Lenof);
                                false -> Lo0
                            end,
                            case (not (Lo =:= nil orelse Lo =:= [])) of
                                true ->
                                    Nt = xa_air_lin_add_term(al_car(Lo), Sc, Ts, nil),
                                    case (Nt =:= bad) of
                                        true -> nil;
                                        false -> xa_air_lin_eval_stk(Rem, C0, Nt, al_wrap((Steps + 1)), Subst, Valtbl, Blocks, Lenof)
                                    end;
                                false ->
                                    Ins = xa_air_h2l_vs_def_inst(Rv, Valtbl, Blocks),
                                    Ao = case (Ins =:= nil orelse Ins =:= []) of
                                        true -> nil;
                                        false -> xa_air_lin_arith_op(Ins)
                                    end,
                                    Dp1 = al_wrap((Dp + 1)),
                                    case (Ao =:= nil orelse Ao =:= []) of
                                        true -> nil;
                                        false -> case (al_car(Ao) =:= add) of
                                            true -> xa_air_lin_eval_stk(
                                                [[Sc, al_nth(1, Ao), Dp1] | al_cons([Sc, al_nth(2, Ao), Dp1], Rem)],
                                                C0,
                                                Ts,
                                                al_wrap((Steps + 1)),
                                                Subst,
                                                Valtbl,
                                                Blocks,
                                                Lenof
                                            );
                                            false -> case (al_car(Ao) =:= sub) of
                                                true -> Nsc = (0 - Sc),
                                                case al_truthy(xa_air_lin_ok_p(Nsc)) of
                                                    true ->
                                                        xa_air_lin_eval_stk(
                                                            [[Sc, al_nth(1, Ao), Dp1] | al_cons([Nsc, al_nth(2, Ao), Dp1], Rem)],
                                                            C0,
                                                            Ts,
                                                            al_wrap((Steps + 1)),
                                                            Subst,
                                                            Valtbl,
                                                            Blocks,
                                                            Lenof
                                                        );
                                                    false -> nil
                                                end;
                                                false -> K0 = xa_air_h2l_bce_const(al_nth(1, Ao), Valtbl, Blocks),
                                                Mc = case (K0 =:= nil orelse K0 =:= []) of
                                                    true -> xa_air_h2l_bce_const(al_nth(2, Ao), Valtbl, Blocks);
                                                    false -> K0
                                                end,
                                                Arg = case (K0 =:= nil orelse K0 =:= []) of
                                                    true -> al_nth(1, Ao);
                                                    false -> al_nth(2, Ao)
                                                end,
                                                Nsc_1 = case ((not (Mc =:= nil orelse Mc =:= [])) andalso al_truthy(xa_air_lin_ok_p(Mc))) of
                                                    true -> (Sc * Mc);
                                                    false -> nil
                                                end,
                                                case ((not (Nsc_1 =:= nil orelse Nsc_1 =:= [])) andalso al_truthy(xa_air_lin_ok_p(Nsc_1))) of
                                                    true ->
                                                        xa_air_lin_eval_stk(
                                                            al_cons([Nsc_1, Arg, Dp1], Rem),
                                                            C0,
                                                            Ts,
                                                            al_wrap((Steps + 1)),
                                                            Subst,
                                                            Valtbl,
                                                            Blocks,
                                                            Lenof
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
    end.

%% Subtract every `(r . c)` of `bts` from `ts`; returns `'bad` on overflow or > 16 terms.
xa_air_lin_sub_ts(Bts, Ts) ->
    case ((Bts =:= nil orelse Bts =:= []) orelse (Ts =:= bad)) of
        true -> Ts;
        false ->
            Nc = (0 - al_cdr(al_car(Bts))),
            case al_truthy(xa_air_lin_ok_p(Nc)) of
                true -> xa_air_lin_sub_ts(al_cdr(Bts), xa_air_lin_add_term(al_car(al_car(Bts)), Nc, Ts, nil));
                false -> bad
            end
    end.

%% Compute `ea - eb - cshift` as `(c0 . terms)`, or nil on missing operand or budget overflow.
xa_air_lin_sub(Ea, Eb, Cshift) ->
    case ((Ea =:= nil orelse Ea =:= []) orelse (Eb =:= nil orelse Eb =:= [])) of
        true -> nil;
        false ->
            C0 = ((al_car(Ea) - al_car(Eb)) - Cshift),
            Ts = case al_truthy(xa_air_lin_ok_p(C0)) of
                true -> xa_air_lin_sub_ts(al_cdr(Eb), al_cdr(Ea));
                false -> bad
            end,
            case (Ts =:= bad) of
                true -> nil;
                false -> al_cons(C0, Ts)
            end
    end.

%% Partition term alist `ts` into `(pos . neg)` with positive magnitudes on both sides.
% local
xa_air_lin_split(Ts, Pos, Neg) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> al_cons(Pos, Neg);
        false -> case (al_cdr(al_car(Ts)) > 0) of
            true -> xa_air_lin_split(al_cdr(Ts), al_cons(al_car(Ts), Pos), Neg);
            false -> xa_air_lin_split(
                al_cdr(Ts),
                Pos,
                al_cons(al_cons(al_car(al_car(Ts)), (0 - al_cdr(al_car(Ts)))), Neg)
            )
        end
    end.

%% Record `len(p) >= len(q)` in H2L-local ` lin:` state (capped at 16 peers per key) and mark both roots.
% local
xa_air_lin_put_ge(P, Q, Ml) ->
    case ((P =:= nil orelse P =:= []) orelse (Q =:= nil orelse Q =:= []) orelse (P =:= Q)) of
        true -> Ml;
        false ->
            K = (" lin:" ++ Q),
            Cur = xa_sb_get_val(K, Ml),
            Ml1 = case (al_truthy(xa_air_h2l_bce_mem_p(P, Cur)) orelse (xa_list_len(Cur) >= 16)) of
                true -> Ml;
                false -> xa_sb_put(K, al_cons(P, Cur), Ml)
            end,
            xa_sb_put((" lin?|" ++ P), true, xa_sb_put((" lin?|" ++ Q), true, Ml1))
    end.

%% Derive `len(p) >= len(q)` (and minimum length transfer) for each `(q . dq)` in `neg` with `dq >= cp` and `c >= 0`.
% local
xa_air_lin_rec_neg(P, Cp, C, Neg, Ml) ->
    case (Neg =:= nil orelse Neg =:= []) of
        true -> Ml;
        false ->
            It = al_car(Neg),
            Q = al_car(It),
            Dq = al_cdr(It),
            Ml1 = case ((Dq >= Cp) andalso (not (P =:= Q))) of
                true ->
                    Ml0 = xa_air_wproof_lin_put_off(
                        P,
                        Q,
                        case (Cp == 1) of
                            true -> C;
                            false -> 0
                        end,
                        xa_air_lin_put_ge(P, Q, Ml)
                    ),
                    Mq = xa_air_h2l_bce_minlen(Q, Ml0),
                    Mp = case (Mq =:= nil orelse Mq =:= []) of
                        true -> nil;
                        false -> (Mq + al_wrap(al_div(C, Cp)))
                    end,
                    case ((not (Mp =:= nil orelse Mp =:= [])) andalso al_truthy(xa_air_lin_ok_p(Mp))) of
                        true -> xa_air_h2l_vs_raise(P, Mp, Ml0);
                        false -> Ml0
                    end;
                false -> Ml
            end,
            xa_air_lin_rec_neg(P, Cp, C, al_cdr(Neg), Ml1)
    end.

%% Record bounds from exact inequality `c0 + sum(ci * len(ri)) >= 0`: single positive term and non-negative offset only.
xa_air_lin_record_ge(Diff, Ml) ->
    case (Diff =:= nil orelse Diff =:= []) of
        true -> Ml;
        false ->
            C = (0 - al_car(Diff)),
            Sp = xa_air_lin_split(al_cdr(Diff), nil, nil),
            Pos = al_car(Sp),
            case ((C < 0) orelse (Pos =:= nil orelse Pos =:= []) orelse (not al_null(al_cdr(Pos)))) of
                true -> Ml;
                false ->
                    P = al_car(al_car(Pos)),
                    Cp = al_cdr(al_car(Pos)),
                    Minp = case (C > 0) of
                        true -> al_wrap(al_div((C + (Cp - 1)), Cp));
                        false -> 0
                    end,
                    Ml1 = case ((Minp > 0) andalso al_truthy(xa_air_lin_ok_p(Minp))) of
                        true -> xa_air_h2l_vs_raise(P, Minp, Ml);
                        false -> Ml
                    end,
                    xa_air_lin_rec_neg(P, Cp, C, al_cdr(Sp), Ml1)
            end
    end.

%% Evaluated pair `(ea . eb)` when `a REL b` is a qualifying exact promoting linear length comparison, else nil.
% local
xa_air_lin_cmp_pair(Op, A, B, La, Lb, Ka, Kb, Subst, Valtbl, Blocks, Lenof) ->
    case (not ((Op =:= "h.num.eq") orelse
        (Op =:= "h.ge") orelse
        (Op =:= "h.gt") orelse
        (Op =:= "h.le") orelse
        (Op =:= "h.lt"))) of
        true -> nil;
        false -> case ((Op =:= "h.num.eq") andalso
            (not (La =:= nil orelse La =:= [])) andalso
            (not (Lb =:= nil orelse Lb =:= []))) of
            true -> nil;
            false -> case (((not (La =:= nil orelse La =:= [])) andalso (not (Kb =:= nil orelse Kb =:= []))) orelse
                ((not (Lb =:= nil orelse Lb =:= [])) andalso (not (Ka =:= nil orelse Ka =:= []))) orelse
                ((not (Ka =:= nil orelse Ka =:= [])) andalso (not (Kb =:= nil orelse Kb =:= [])))) of
                true -> nil;
                false -> Ea = xa_air_lin_eval_stk([[1, A, 0]], 0, nil, 0, Subst, Valtbl, Blocks, Lenof),
                Eb = case (Ea =:= nil orelse Ea =:= []) of
                    true -> nil;
                    false -> xa_air_lin_eval_stk([[1, B, 0]], 0, nil, 0, Subst, Valtbl, Blocks, Lenof)
                end,
                case ((not (Eb =:= nil orelse Eb =:= [])) andalso (al_pairp(al_cdr(Ea)) orelse al_pairp(al_cdr(Eb)))) of
                    true -> al_cons(Ea, Eb);
                    false -> nil
                end
            end
        end
    end.

%% Record exact linear length relations on the taken edge of `op` (`ea REL eb` with truth value `truth`).
% local
xa_air_lin_cmp_fact(Op, Rel, Truth, Ea, Eb, Ml) ->
    case (Op =:= "h.num.eq") of
        true -> case al_truthy(Truth) of
            true -> xa_air_lin_record_ge(xa_air_lin_sub(Eb, Ea, 0), xa_air_lin_record_ge(xa_air_lin_sub(Ea, Eb, 0), Ml));
            false -> Ml
        end;
        false -> case ((al_truthy(Truth) andalso (Rel =:= ge)) orelse ((not al_truthy(Truth)) andalso (Rel =:= lt))) of
            true -> xa_air_lin_record_ge(xa_air_lin_sub(Ea, Eb, 0), Ml);
            false -> case ((al_truthy(Truth) andalso (Rel =:= gt)) orelse ((not al_truthy(Truth)) andalso (Rel =:= le))) of
                true -> xa_air_lin_record_ge(xa_air_lin_sub(Ea, Eb, 1), Ml);
                false -> case ((al_truthy(Truth) andalso (Rel =:= le)) orelse ((not al_truthy(Truth)) andalso (Rel =:= gt))) of
                    true -> xa_air_lin_record_ge(xa_air_lin_sub(Eb, Ea, 0), Ml);
                    false -> case ((al_truthy(Truth) andalso (Rel =:= lt)) orelse ((not al_truthy(Truth)) andalso (Rel =:= ge))) of
                        true -> xa_air_lin_record_ge(xa_air_lin_sub(Eb, Ea, 1), Ml);
                        false -> Ml
                    end
                end
            end
        end
    end.

%% Bounded BFS over `Q|` and ` lin:`: when `i` is non-nil records into `B|i` (returning `ml`), else tests `targets` hit.
% local
xa_air_lin_bfs(Stk, I, Targets, Ml, Seen, Steps) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (Steps =< 0)) of
        true ->
            case (I =:= nil orelse I =:= []) of
                true -> nil;
                false -> Ml
            end;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_truthy(xa_sb_has_p(X, Seen)) of
                true -> xa_air_lin_bfs(Rem, I, Targets, Ml, Seen, Steps);
                false -> case ((I =:= nil orelse I =:= []) andalso al_truthy(xa_air_h2l_bce_mem_p(X, Targets))) of
                    true -> true;
                    false -> Cur = case (I =:= nil orelse I =:= []) of
                        true -> nil;
                        false -> xa_sb_get_val(("B|" ++ I), Ml)
                    end,
                    Ml1 = case ((I =:= nil orelse I =:= []) orelse
                        al_truthy(xa_air_h2l_bce_mem_p(X, Cur)) orelse
                        (xa_list_len(Cur) >= 32)) of
                        true -> Ml;
                        false -> xa_sb_put(("B|" ++ I), al_cons(X, Cur), Ml)
                    end,
                    S1 = xa_append_fast(
                        xa_air_h2l_bce_class(X, Ml1),
                        xa_append_fast(xa_sb_get_val((" lin:" ++ X), Ml1), Rem)
                    ),
                    xa_air_lin_bfs(S1, I, Targets, Ml1, xa_sb_put(X, true, Seen), al_wrap((Steps - 1)))
                end
            end
    end.

%% Propagate `i < len(r)` to every `p` with `len(p) >= len(r) + C` (`C >= 0`) via H2L-local ` lin:` relations.
% local
xa_air_lin_ub_closure(I, R, Ml) ->
    case (al_null(xa_sb_get_val((" lin?|" ++ R), Ml)) andalso al_null(xa_sb_get_val(("Q|" ++ R), Ml))) of
        true -> Ml;
        false -> xa_air_lin_bfs(xa_air_h2l_bce_class(R, Ml), I, nil, Ml, #{}, 32)
    end.

%% Scan edges `eds` from one predecessor for parameter `j` (`pn`) linear invariance: returns `(ok fwd bargs)`.
% local
xa_air_lin_induct_args(Eds, J, Pn, Pend, Subst, Ml, Fwd, Bargs) ->
    case (Eds =:= nil orelse Eds =:= []) of
        true -> [true, Fwd, Bargs];
        false ->
            Ed = al_car(Eds),
            Args = al_cdr(Ed),
            A = case (J < xa_list_len(Args)) of
                true -> al_nth(J, Args);
                false -> nil
            end,
            case ((A =:= nil orelse A =:= []) orelse (not (xa_air_v_op_tag(A) =:= var))) of
                true -> [nil, nil, nil];
                false ->
                    Anm = xa_air_v_op_arg1(A),
                    case (not (Pend =:= nil orelse Pend =:= [])) of
                        true ->
                            Sk = xa_air_h2l_resolve_var(Anm, Subst, 0),
                            case ((not (Anm =:= Pn)) andalso
                                (not al_null(xa_sb_get_val((" lin?|" ++ Sk), Ml))) andalso
                                ((Fwd =:= nil orelse Fwd =:= []) orelse (Fwd =:= Anm))) of
                                true -> xa_air_lin_induct_args(al_cdr(Eds), J, Pn, Pend, Subst, Ml, Anm, Bargs);
                                false -> [nil, nil, nil]
                            end;
                        false ->
                            xa_air_lin_induct_args(
                                al_cdr(Eds),
                                J,
                                Pn,
                                Pend,
                                Subst,
                                Ml,
                                Fwd,
                                al_cons(al_cons(al_car(Ed), Anm), Bargs)
                            )
                    end
            end
    end.

%% Collect forward dominating SSA value `fwd` and unwalked back-edge args across all predecessors `preds`.
% local
xa_air_lin_induct_edges(Preds, J, Pn, Bname, Blocks, Subst, Ends, Ml, Fwd, Bargs) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> [true, Fwd, Bargs];
        false ->
            Pd = al_car(Preds),
            Term = xa_air_blk_term(al_at(Blocks, Pd)),
            Eds = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_sb_get_val(Bname, xa_air_h2l_rec_edge_args(xa_air_term_args(Term), Pd, #{}))
            end,
            R = case (Eds =:= nil orelse Eds =:= []) of
                true -> [nil, nil, nil];
                false -> xa_air_lin_induct_args(Eds, J, Pn, xa_sb_get_val(Pd, Ends), Subst, Ml, Fwd, Bargs)
            end,
            case al_truthy(al_car(R)) of
                true ->
                    xa_air_lin_induct_edges(
                        al_cdr(Preds),
                        J,
                        Pn,
                        Bname,
                        Blocks,
                        Subst,
                        Ends,
                        Ml,
                        al_nth(1, R),
                        al_nth(2, R)
                    );
                false -> [nil, nil, nil]
            end
    end.

%% Verify every back-edge arg is the exact raw SSA name `pn` or `fwd` (no alias equivalence); returns `(ok . obls)`.
% local
xa_air_lin_induct_backs(Bargs, Pn, Fwd, Src, Acc) ->
    case (Bargs =:= nil orelse Bargs =:= []) of
        true -> al_cons(true, Acc);
        false -> case ((al_cdr(al_car(Bargs)) =:= Pn) orelse (al_cdr(al_car(Bargs)) =:= Fwd)) of
            true -> xa_air_lin_induct_backs(
                al_cdr(Bargs),
                Pn,
                Fwd,
                Src,
                al_cons([lin, al_car(al_car(Bargs)), Pn, Src, Fwd, al_cdr(al_car(Bargs))], Acc)
            );
            false -> [nil]
        end
    end.

%% Carry H2L-local linear relations onto block parameter `pn` only when every back edge passes the exact unchanged SSA value.
% local
xa_air_lin_induct_param(Preds, J, Pn, Bname, Blocks, Subst, Ends, Ml, Obl) ->
    R = xa_air_lin_induct_edges(Preds, J, Pn, Bname, Blocks, Subst, Ends, Ml, nil, nil),
    Fwd = al_nth(1, R),
    case (al_null(al_car(R)) orelse (Fwd =:= nil orelse Fwd =:= [])) of
        true -> al_cons(Ml, Obl);
        false ->
            Src = xa_air_h2l_resolve_var(Fwd, Subst, 0),
            Br = xa_air_lin_induct_backs(al_nth(2, R), Pn, Fwd, Src, nil),
            case al_null(al_car(Br)) of
                true -> al_cons(Ml, Obl);
                false -> al_cons(xa_air_lin_put_ge(Src, Pn, xa_air_lin_put_ge(Pn, Src, Ml)), xa_append_fast(al_cdr(Br), Obl))
            end
    end.

%% Seed the relational facts that block parameters `ps` import from the `-O2` inter-procedural analysis
%% (`xa-o2-bce-*`, attached by `xa-air-l-bce-apply`): `(range LO HI)` with `LO >= 0` gives `Z|p`, `(len-is K)` the exact
%% length `K` (any kind, as a polymorphic `len` would return it), and parameters sharing one `(len-class ID)` merge into
%% one equal-length class; a certified `(cert FACT)` (xa-air-wproof-gate) seeds its relation. `cls` accumulates `(ID . first-param)`.
xa_air_h2l_bce_param_facts(Ps, Cls, Ml) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Ml;
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            R = case is_list(Pn) of
                true -> xa_air_h2l_bce_param_fact_list(xa_air_v_param_facts(P), Pn, Cls, Ml);
                false -> al_cons(Cls, Ml)
            end,
            xa_air_h2l_bce_param_facts(al_cdr(Ps), al_car(R), al_cdr(R))
    end.

%% Facts of one parameter `pn` (see `xa-air-h2l-bce-param-facts`). Returns `(cls . ml)`.
xa_air_h2l_bce_param_fact_list(Fs, Pn, Cls, Ml) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> al_cons(Cls, Ml);
        false ->
            F = al_car(Fs),
            Hd = case (is_list(F) andalso F =/= []) of
                true -> al_str(al_car(F));
                false -> ""
            end,
            N = case (is_list(F) andalso F =/= []) of
                true -> xa_list_len(F);
                false -> 0
            end,
            case ((Hd =:= "range") andalso (N =:= 3) andalso is_number(al_nth(1, F)) andalso (al_nth(1, F) >= 0)) of
                true -> xa_air_h2l_bce_param_fact_list(al_cdr(Fs), Pn, Cls, xa_air_h2l_bce_add_ge0(Pn, Ml));
                false -> case ((Hd =:= "len-is") andalso
                    (N =:= 2) andalso
                    is_number(al_nth(1, F)) andalso
                    (al_nth(1, F) >= 0)) of
                    true -> xa_air_h2l_bce_param_fact_list(
                        al_cdr(Fs),
                        Pn,
                        Cls,
                        xa_air_h2l_vs_set_exact(Pn, "gen", al_nth(1, F), xa_air_h2l_vs_raise(Pn, al_nth(1, F), Ml))
                    );
                    false -> case ((Hd =:= "cert") andalso (N =:= 2)) of
                        true -> xa_air_h2l_bce_param_fact_list(al_cdr(Fs), Pn, Cls, xa_air_wproof_seed_cert(Pn, al_nth(1, F), Ml));
                        false -> case ((Hd =:= "len-class") andalso (N =:= 2)) of
                            true -> Id = al_str(al_nth(1, F)),
                            Hit = xa_sb_get_val(Id, Cls),
                            case (Hit =:= nil orelse Hit =:= []) of
                                true -> xa_air_h2l_bce_param_fact_list(al_cdr(Fs), Pn, xa_sb_put(Id, Pn, Cls), Ml);
                                false -> xa_air_h2l_bce_param_fact_list(al_cdr(Fs), Pn, Cls, xa_air_h2l_bce_eqlen(Hit, Pn, Ml))
                            end;
                            false -> xa_air_h2l_bce_param_fact_list(al_cdr(Fs), Pn, Cls, Ml)
                        end
                    end
                end
            end
    end.

%% Exact length a length read verifying kind tag `kt` of `root` may fold to: any family's exact fact for a polymorphic
%% `len`; for a typed family, a fact under that family, or any family's fact when the read's operand is already proven
%% to be of that family (by an `h.refine` kind fact or a parameter kind fact), so folding drops no check that could
%% fail. Nil when nothing applies.
xa_air_h2l_bce_len_exact(Kt, Root, Ins, Valtbl, Blocks, Ml) ->
    case (Kt =:= "gen") of
        true -> xa_air_h2l_vs_exact_any_kind(Root, Ml);
        false -> case (not al_null(xa_air_h2l_vs_exact_get(Root, Kt, Ml))) of
            true -> xa_air_h2l_vs_exact_get(Root, Kt, Ml);
            false -> case al_truthy(xa_air_h2l_bce_kind_proven_p(xa_air_h2l_bce_kt_kind(Kt), Ins, Valtbl, Blocks)) of
                true -> xa_air_h2l_vs_exact_any_kind(Root, Ml);
                false -> nil
            end
        end
    end.

%% Packed vector kind a typed length tag verifies, else nil (the plain-vector tag spans several subtags).
xa_air_h2l_bce_kt_kind(Kt) ->
    case (Kt =:= "f64v") of
        true -> "f64-vec";
        false -> case (Kt =:= "i64v") of
            true -> "i64-vec";
            false -> case (Kt =:= "f32v") of
                true -> "f32-vec";
                false -> case (Kt =:= "i32v") of
                    true -> "i32-vec";
                    false -> case (Kt =:= "u8v") of
                        true -> "u8-vec";
                        false -> nil
                    end
                end
            end
        end
    end.

%% True when the operand of length routine call `ins` carries kind `k`: a parameter or value fact, or an `h.refine` of
%% that kind defining it.
xa_air_h2l_bce_kind_proven_p(K, Ins, Valtbl, Blocks) ->
    Args = xa_air_inst_args(Ins),
    Op = case (is_list(K) andalso (xa_list_len(Args) =:= 2)) of
        true -> al_nth(1, Args);
        false -> nil
    end,
    Vn = case ((not (Op =:= nil orelse Op =:= [])) andalso (xa_air_v_op_tag(Op) =:= var)) of
        true -> xa_air_v_op_arg1(Op);
        false -> nil
    end,
    Kf = ["kind", K],
    case (Vn =:= nil orelse Vn =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_h2l_bce_mem_fact_p(Kf, xa_air_v_val_facts(Vn, Valtbl))) of
            true -> true;
            false -> D = xa_air_h2l_vs_def_inst(Vn, Valtbl, Blocks),
            case (not (D =:= nil orelse D =:= [])) of
                true ->
                    case (al_str(xa_air_inst_op(D)) =:= "h.refine") of
                        true ->
                            begin
                                Ra = xa_air_inst_args(D),
                                ((xa_list_len(Ra) =:= 2) andalso
                                    (xa_air_v_op_tag(al_nth(1, Ra)) =:= 'imm-fact') andalso
                                    (xa_air_v_op_arg1(al_nth(1, Ra)) =:= Kf))
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% Member test of a fact in a fact list (`equal`).
xa_air_h2l_bce_mem_fact_p(F, Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_car(Fs) =:= F) of
            true -> true;
            false -> xa_air_h2l_bce_mem_fact_p(F, al_cdr(Fs))
        end
    end.

%% Add every key of `bad` to the name set `deny`.
xa_air_h2l_bce_deny_add(Ks, Deny) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Deny;
        false -> xa_air_h2l_bce_deny_add(al_cdr(Ks), xa_sb_put(al_car(Ks), true, Deny))
    end.

%% True when block `x`, which `d` (the immediate dominator of `b`) dominates, is dominated by `b`: `b` then lies on the
%% `idom` chain from `x` below `d`, so the walk stops at `d` instead of climbing to the entry (bounded by `n` steps).
xa_air_h2l_vs_dom_below_p(X, B, D, Idom, N) ->
    case (X =:= B) of
        true -> true;
        false -> case ((X =:= D) orelse (N =< 0)) of
            true -> nil;
            false -> I = xa_sb_get_val(X, Idom),
            case (I =:= nil orelse I =:= []) of
                true -> nil;
                false -> xa_air_h2l_vs_dom_below_p(I, B, D, Idom, al_wrap((N - 1)))
            end
        end
    end.

%% True when the predecessor list `ps` of block `b` is one edge from its immediate dominator `d` plus back edges from
%% blocks `b` dominates. Every path into `b` then crosses that edge first, and back edges change no value defined
%% before `b`, so the edge's facts (about such values) hold throughout `b`, as for a single-predecessor block. `d`
%% dominates every predecessor, so each dominance walk ends at `d` (`xa-air-h2l-vs-dom-below-p`), never at the entry.
xa_air_h2l_vs_fwd_edge_p(Ps, D, B, Idom, SeenD) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> SeenD;
        false -> case (al_car(Ps) =:= D) of
            true -> case al_truthy(SeenD) of
                true -> nil;
                false -> xa_air_h2l_vs_fwd_edge_p(al_cdr(Ps), D, B, Idom, true)
            end;
            false -> case al_truthy(xa_air_h2l_vs_dom_below_p(al_car(Ps), B, D, Idom, 100000)) of
                true -> xa_air_h2l_vs_fwd_edge_p(al_cdr(Ps), D, B, Idom, SeenD);
                false -> nil
            end
        end
    end.

%% Seed `(ml . plain)` at block 0 from certified `wproof-body` twin `shape` facts (`tag5` + `sub:104`, and `w:3:i:K` count),
%% so folding plain-struct guards never causes H2L to re-emit subtag or bounds traps in the guard-free twin.
% local
xa_air_h2l_vs_twin_seed(Efs, Ps, Ml, Plain) ->
    case (Efs =:= nil orelse Efs =:= []) of
        true -> al_cons(Ml, Plain);
        false ->
            Ef = al_car(Efs),
            Idx = case (is_list(Ef) andalso Ef =/= []) of
                true -> al_car(Ef);
                false -> -1
            end,
            Cn = case (is_list(Ef) andalso Ef =/= []) of
                true -> al_cdr(Ef);
                false -> nil
            end,
            P = case (is_number(Idx) andalso (Idx >= 0) andalso (Idx < xa_list_len(Ps))) of
                true -> al_nth(Idx, Ps);
                false -> nil
            end,
            Pn = case (P =:= nil orelse P =:= []) of
                true -> nil;
                false -> xa_air_v_param_name(P)
            end,
            As = case (is_list(Pn) andalso al_truthy(xa_air_wproof_shape_p(Cn))) of
                true -> al_cdr(al_cdr(Cn));
                false -> nil
            end,
            IsP104 = case (is_list(As) andalso As =/= []) of
                true ->
                    case al_truthy(xa_air_wproof_atom_mem_p("tag5", As)) of
                        true ->
                            xa_air_wproof_atom_mem_p("sub:104", As);
                        false -> nil
                    end;
                false -> nil
            end,
            K = case al_truthy(IsP104) of
                true -> xa_air_wproof_vec_count(As);
                false -> nil
            end,
            xa_air_h2l_vs_twin_seed(
                al_cdr(Efs),
                Ps,
                case (K =:= nil orelse K =:= []) of
                    true -> Ml;
                    false -> xa_air_h2l_vs_set_exact(Pn, "vec", K, xa_air_h2l_vs_raise(Pn, K, Ml))
                end,
                case al_truthy(IsP104) of
                    true -> xa_sb_put(Pn, true, Plain);
                    false -> Plain
                end
            )
    end.

%% Walk the reachable blocks in reverse postorder, starting each from the facts at the end of its immediate dominator
%% plus its single-predecessor edge facts and its loop-header induction facts (entry seeds any certified twin shape).
%% Returns `(acc obligations ends)`.
xa_air_h2l_vs_walk(Rpo, Blocks, Idom, PredsM, Subst, Valtbl, DataMap, CseOk, Ends, Acc, Deny, Obl, TwSeed) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [Acc, Obl, Ends];
        false ->
            B = al_car(Rpo),
            D = case (B =:= 0) of
                true -> nil;
                false -> xa_sb_get_val(B, Idom)
            end,
            Base = case (D =:= nil orelse D =:= []) of
                true -> nil;
                false -> xa_sb_get_val(D, Ends)
            end,
            Avail0 = case (Base =:= nil orelse Base =:= []) of
                true -> #{};
                false -> al_nth(0, Base)
            end,
            Ml0 = case (not (Base =:= nil orelse Base =:= [])) of
                true -> al_nth(1, Base);
                false -> case ((B =:= 0) andalso (not (TwSeed =:= nil orelse TwSeed =:= []))) of
                    true -> al_car(TwSeed);
                    false -> #{}
                end
            end,
            Plain0 = case (not (Base =:= nil orelse Base =:= [])) of
                true -> al_nth(2, Base);
                false -> case ((B =:= 0) andalso (not (TwSeed =:= nil orelse TwSeed =:= []))) of
                    true -> al_cdr(TwSeed);
                    false -> #{}
                end
            end,
            Ps = case (Base =:= nil orelse Base =:= []) of
                true -> nil;
                false -> xa_sb_get_val(B, PredsM)
            end,
            SingleP = case (is_list(Ps) andalso Ps =/= []) of
                true ->
                    xa_air_h2l_vs_fwd_edge_p(Ps, D, B, Idom, nil);
                false -> nil
            end,
            Ml1 = case al_truthy(SingleP) of
                true -> xa_air_h2l_vs_edge_fact(D, B, Blocks, Subst, Valtbl, al_at(Acc, 2), Ml0);
                false -> Ml0
            end,
            Mlp = xa_air_h2l_bce_param_facts(xa_air_blk_params(al_at(Blocks, B)), nil, Ml1),
            Ir = case (B =:= 0) of
                true -> al_cons(Mlp, Obl);
                false -> xa_air_h2l_bce_induct(B, Blocks, PredsM, Subst, Valtbl, Ends, Deny, Mlp, Obl)
            end,
            Plain1 = case al_truthy(SingleP) of
                true -> xa_air_h2l_vs_edge_plain(D, B, Blocks, Subst, Valtbl, Plain0);
                false -> Plain0
            end,
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            R = xa_air_h2l_vs_insts(
                Insts,
                0,
                al_len(Insts),
                Subst,
                Valtbl,
                Blocks,
                DataMap,
                CseOk,
                Avail0,
                al_car(Ir),
                Plain1,
                #{},
                Acc
            ),
            xa_air_h2l_vs_walk(
                al_cdr(Rpo),
                Blocks,
                Idom,
                PredsM,
                Subst,
                Valtbl,
                DataMap,
                CseOk,
                xa_sb_put(B, al_car(R), Ends),
                al_cdr(R),
                Deny,
                al_cdr(Ir),
                TwSeed
            )
    end.

%% Walk until every loop-header induction assumption is discharged: a round whose obligations fail reruns with the
%% failing parameters denied, and after 8 rounds induction is switched off altogether. Returns the walk's `acc`.
xa_air_h2l_vs_fix_walk(Rpo, Blocks, Idom, PredsM, Subst, Valtbl, DataMap, CseOk, Deny, Round, TwSeed) ->
    W = xa_air_h2l_vs_walk(
        Rpo,
        Blocks,
        Idom,
        PredsM,
        Subst,
        Valtbl,
        DataMap,
        CseOk,
        #{},
        al_vec([#{}, #{}, #{}, #{}, #{}, #{}, #{}]),
        Deny,
        nil,
        TwSeed
    ),
    Bad = case al_null(al_nth(1, W)) of
        true -> #{};
        false -> xa_air_h2l_bce_obl_fail(al_nth(1, W), Subst, Valtbl, Blocks, al_nth(2, W), #{})
    end,
    case (al_len(Bad) =:= 0) of
        true -> al_car(W);
        false -> case (Round >= 8) of
            true -> xa_air_h2l_vs_fix_walk(
                Rpo,
                Blocks,
                Idom,
                PredsM,
                Subst,
                Valtbl,
                DataMap,
                CseOk,
                true,
                Round,
                TwSeed
            );
            false -> xa_air_h2l_vs_fix_walk(
                Rpo,
                Blocks,
                Idom,
                PredsM,
                Subst,
                Valtbl,
                DataMap,
                CseOk,
                xa_air_h2l_bce_deny_add(maps:keys(Bad), Deny),
                al_wrap((Round + 1)),
                TwSeed
            )
        end
    end.

%% Vector shape facts of a region-free AIR-H function: `(cse . vs)` where `cse` maps each skipped read's result to the
%% reused one (merged into the substitution map) and `vs` is the 9-slot H->L state vector
%% `(vec skip inb hdr-cur hdr-ends idom cmpk edge-hdrs fuse plain-insts)`; nil when the function has no vector reads.
xa_air_h2l_vs_analyze(Fn, Subst, Valtbl, DataMap, Cls) ->
    case (Cls =:= none) of
        true -> nil;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Cr = xa_air_opt_blks_pri(Blocks, xa_air_fn_blkidx(Fn)),
            PredsM = al_nth(0, Cr),
            Idom = al_nth(2, Cr),
            TwEfs = xa_air_wproof_twin_facts(Fn),
            TwSeed = case (TwEfs =:= nil orelse TwEfs =:= []) of
                true -> nil;
                false -> xa_air_h2l_vs_twin_seed(TwEfs, xa_air_fn_params(Fn), #{}, #{})
            end,
            Vsubst = case (TwSeed =:= nil orelse TwSeed =:= []) of
                true -> Subst;
                false ->
                    xa_air_wproof_param_alias(
                        Blocks,
                        1,
                        al_len(Blocks),
                        xa_air_wproof_l_edges(Blocks, 0, al_len(Blocks), #{}),
                        Subst
                    )
            end,
            Acc = xa_air_h2l_vs_fix_walk(
                al_nth(1, Cr),
                Blocks,
                Idom,
                PredsM,
                Vsubst,
                Valtbl,
                DataMap,
                (Cls =:= ok),
                #{},
                0,
                TwSeed
            ),
            Cse = al_at(Acc, 0),
            al_cons(Cse, al_vec([
    Cse,
    al_at(Acc, 1),
    #{},
    #{},
    Idom,
    al_at(Acc, 3),
    #{},
    #{},
    al_at(Acc, 4),
    al_at(Acc, 5),
    al_at(Acc, 6)
]))
    end.

%% True when vector read `dst` operates on a value proven to be a plain subtag-104 boxed vector.
xa_air_h2l_vs_plain_p(Dst, St) ->
    Vs = xa_air_h2l_st_vs(St),
    case (not (Vs =:= nil orelse Vs =:= [])) of
        true ->
            case (not (Dst =:= nil orelse Dst =:= [])) of
                true ->
                    xa_sb_has_p(Dst, al_at(Vs, 8));
                false -> nil
            end;
        false -> nil
    end.

%% Published header subtag of vector root `v-op` visible in the current block, or nil.
xa_air_h2l_vs_hdr_get(VOp, St) ->
    Vs = xa_air_h2l_st_vs(St),
    case ((Vs =:= nil orelse Vs =:= []) orelse (not (xa_air_v_op_tag(VOp) =:= var))) of
        true -> nil;
        false -> xa_sb_get_val(xa_air_v_op_arg1(VOp), al_at(Vs, 2))
    end.

%% Header subtag of known vector `v-op`: the published subtag, else a fresh header load and mask whose subtag is
%% published for the reads this one dominates (only the masked subtag, so the full header word never stays live
%% across later safepoints). Returns `(sub . st)`.
xa_air_h2l_vs_hdr(VOp, St) ->
    Hit = xa_air_h2l_vs_hdr_get(VOp, St),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> al_cons(Hit, St);
        false ->
            Hdrr = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], VOp, ['imm-i', -5]], St),
            Subr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Hdrr)], ['imm-i', 248]], al_cdr(Hdrr)),
            Vs = xa_air_h2l_st_vs(al_cdr(Subr)),
            al_cons(al_car(Subr), case ((Vs =:= nil orelse Vs =:= []) orelse (not (xa_air_v_op_tag(VOp) =:= var))) of
    true -> al_cdr(Subr);
    false ->
        xa_air_h2l_st_set_vs(
            al_cdr(Subr),
            xa_air_h2l_vs_with(Vs, 2, xa_sb_put(xa_air_v_op_arg1(VOp), al_car(Subr), al_at(Vs, 2)))
        )
end)
    end.

%% Exact constant length a dominating fact proved for the vector whose length read produced `dst`, else nil:
%% the length folds to that constant instead of reloading the header count.
xa_air_h2l_vs_len_known(Dst, St) ->
    Vs = xa_air_h2l_st_vs(St),
    case ((Vs =:= nil orelse Vs =:= []) orelse (Dst =:= nil orelse Dst =:= [])) of
        true -> nil;
        false -> xa_sb_get_val(Dst, al_at(Vs, 9))
    end.

%% Non-negative index a negative constant index normalized to (`E + k` for a value of proven exact length
%% `E`), else nil: the read lowers as that constant index, with no runtime index resolution.
xa_air_h2l_vs_negk(Dst, St) ->
    Vs = xa_air_h2l_st_vs(St),
    case ((Vs =:= nil orelse Vs =:= []) orelse (Dst =:= nil orelse Dst =:= [])) of
        true -> nil;
        false -> xa_sb_get_val(Dst, al_at(Vs, 10))
    end.

%% True when element read `dst` was proven in bounds of the plain-vector length.
xa_air_h2l_vs_inb_p(Dst, St) ->
    Vs = xa_air_h2l_st_vs(St),
    case (not (Vs =:= nil orelse Vs =:= [])) of
        true ->
            case (not (Dst =:= nil orelse Dst =:= [])) of
                true ->
                    xa_sb_has_p(Dst, al_at(Vs, 1));
                false -> nil
            end;
        false -> nil
    end.

%% Start lowering block `b`: the published headers are those at the end of its immediate dominator when that block
%% was already lowered (blocks lower in index order), else none; plus the subtag a fused vector test published for its
%% true edge into `b` (`xa-air-h2l-emit-is-br`).
xa_air_h2l_vs_enter(B, St) ->
    Vs = xa_air_h2l_st_vs(St),
    case (Vs =:= nil orelse Vs =:= []) of
        true -> St;
        false ->
            D = case (B =:= 0) of
                true -> nil;
                false -> xa_sb_get_val(B, al_at(Vs, 4))
            end,
            Cur0 = case (D =:= nil orelse D =:= []) of
                true -> nil;
                false -> xa_sb_get_val(D, al_at(Vs, 3))
            end,
            Cur1 = case (Cur0 =:= nil orelse Cur0 =:= []) of
                true -> #{};
                false -> Cur0
            end,
            Eh = xa_sb_get_val(B, al_at(Vs, 6)),
            xa_air_h2l_st_set_vs(
                St,
                xa_air_h2l_vs_with(
                    Vs,
                    2,
                    case (Eh =:= nil orelse Eh =:= []) of
                        true -> Cur1;
                        false -> xa_sb_put(al_car(Eh), al_cdr(Eh), Cur1)
                    end
                )
            )
    end.

%% Blocks whose `br` terminator only tests the vector-family `h.is` the block computes last: block index ->
%% `(cvar x-op subtags t-name f-name t-idx src)`. The test result has no other use, neither target takes arguments, and the
%% true target has no other predecessor (nor an instruction operand naming it), so the subtag the fused test loads
%% dominates that target (`xa-air-h2l-emit-is-br`).
xa_air_h2l_fuse_blocks(Blocks, Nb, Blkidx, Emap, Irefs) ->
    Cands = xa_air_h2l_fuse_cands(Blocks, 0, Nb, Blkidx, Emap, Irefs, #{}),
    case (al_len(Cands) =:= 0) of
        true -> Cands;
        false ->
            Ks = maps:keys(Cands),
            Uses = xa_air_h2l_fuse_uses(Blocks, 0, Nb, xa_air_h2l_fuse_cvars(Ks, Cands, #{}), #{}),
            xa_air_h2l_fuse_keep(Ks, Cands, Uses, #{})
    end.

%% Collect `xa-air-h2l-fuse-cand` entries of blocks `b..nb-1` into `acc`.
xa_air_h2l_fuse_cands(Blocks, B, Nb, Blkidx, Emap, Irefs, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            C = xa_air_h2l_fuse_cand(al_at(Blocks, B), Blkidx, Emap, Irefs),
            xa_air_h2l_fuse_cands(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                Emap,
                Irefs,
                case (C =:= nil orelse C =:= []) of
                    true -> Acc;
                    false -> xa_sb_put(B, C, Acc)
                end
            )
    end.

%% Fusion entry of one block (see `xa-air-h2l-fuse-blocks`; the single-use check comes later), else nil.
xa_air_h2l_fuse_cand(Blk, Blkidx, Emap, Irefs) ->
    Term = xa_air_blk_term(Blk),
    Insts = xa_air_blk_insts(Blk),
    N = al_len(Insts),
    Targs = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    case ((Term =:= nil orelse Term =:= []) orelse
        (N =:= 0) orelse
        (not (al_str(xa_air_term_op(Term)) =:= "br")) orelse
        (not (xa_list_len(Targs) =:= 3))) of
        true -> nil;
        false ->
            Cop = al_nth(0, Targs),
            Tref = al_nth(1, Targs),
            Fref = al_nth(2, Targs),
            Ins = al_at(Insts, al_wrap((N - 1))),
            Dsts = xa_air_inst_dsts(Ins),
            Iargs = xa_air_inst_args(Ins),
            Kd = case ((xa_list_len(Iargs) =:= 2) andalso (xa_air_v_op_tag(al_nth(0, Iargs)) =:= 'imm-kind')) of
                true -> al_str(xa_air_v_op_arg1(al_nth(0, Iargs)));
                false -> nil
            end,
            case ((xa_air_v_op_tag(Cop) =:= var) andalso
                (xa_air_v_op_tag(Tref) =:= 'blk-ref') andalso
                (xa_air_v_op_tag(Fref) =:= 'blk-ref') andalso
                al_null(al_nth(2, Tref)) andalso
                al_null(al_nth(2, Fref)) andalso
                (not (al_nth(1, Tref) =:= al_nth(1, Fref))) andalso
                (is_list(Dsts) andalso Dsts =/= []) andalso
                al_null(al_cdr(Dsts)) andalso
                (al_car(al_car(Dsts)) =:= xa_air_v_op_arg1(Cop)) andalso
                (al_str(xa_air_inst_op(Ins)) =:= "h.is") andalso
                (not (Kd =:= nil orelse Kd =:= [])) andalso
                al_truthy(xa_air_h2l_mp_vec_fam_p(Kd)) andalso
                (xa_air_v_op_tag(al_nth(1, Iargs)) =:= var) andalso
                al_truthy(begin
                    Edges = maps:get(al_nth(1, Tref), Emap, nil),
                    ((is_list(Edges) andalso Edges =/= []) andalso al_null(al_cdr(Edges)))
                end) andalso
                al_null(xa_sb_get_val(al_nth(1, Tref), Irefs)) andalso
                al_truthy(xa_sb_has_p(al_nth(1, Tref), Blkidx))) of
                true ->
                    [
                        xa_air_v_op_arg1(Cop),
                        al_nth(1, Iargs),
                        al_cdr(xa_air_h2l_kind_spec(Kd)),
                        al_nth(1, Tref),
                        al_nth(1, Fref),
                        xa_sb_get_val(al_nth(1, Tref), Blkidx),
                        xa_air_inst_src(Ins)
                    ];
                false -> nil
            end
    end.

%% Set of the candidates' test result names.
xa_air_h2l_fuse_cvars(Ks, Cands, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xa_air_h2l_fuse_cvars(
                al_cdr(Ks),
                Cands,
                xa_sb_put(al_car(xa_sb_get_val(al_car(Ks), Cands)), true, Acc)
            )
    end.

%% Count the operand uses of the names in `cset` across every instruction and terminator of blocks `b..nb-1`.
xa_air_h2l_fuse_uses(Blocks, B, Nb, Cset, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            A1 = xa_air_h2l_fuse_uses_insts(Insts, 0, al_len(Insts), Cset, Acc),
            xa_air_h2l_fuse_uses(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Cset,
                case (Term =:= nil orelse Term =:= []) of
                    true -> A1;
                    false -> xa_air_h2l_fuse_count_ops(xa_air_term_args(Term), Cset, A1)
                end
            )
    end.

%% Count candidate uses in the operands of instructions `i..n-1`.
xa_air_h2l_fuse_uses_insts(Insts, I, N, Cset, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_h2l_fuse_uses_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Cset,
                xa_air_h2l_fuse_count_ops(xa_air_inst_args(al_at(Insts, I)), Cset, Acc)
            )
    end.

%% Count candidate `var` operands, including those inside `blk-ref` argument lists and `sw-arm` groups.
xa_air_h2l_fuse_count_ops(Ops, Cset, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            O = al_car(Ops),
            case (not (is_list(O) andalso O =/= [])) of
                true -> xa_air_h2l_fuse_count_ops(al_cdr(Ops), Cset, Acc);
                false -> case (al_car(O) =:= var) of
                    true -> Nm = al_nth(1, O),
                    xa_air_h2l_fuse_count_ops(
                        al_cdr(Ops),
                        Cset,
                        case al_truthy(xa_sb_has_p(Nm, Cset)) of
                            true ->
                                xa_sb_put(
                                    Nm,
                                    al_wrap((1 + case al_truthy(xa_sb_has_p(Nm, Acc)) of
                                        true -> xa_sb_get_val(Nm, Acc);
                                        false -> 0
                                    end)),
                                    Acc
                                );
                            false -> Acc
                        end
                    );
                    false -> case (al_car(O) =:= 'blk-ref') of
                        true -> xa_air_h2l_fuse_count_ops(xa_append_fast(al_nth(2, O), al_cdr(Ops)), Cset, Acc);
                        false -> case (al_car(O) =:= 'sw-arm') of
                            true -> xa_air_h2l_fuse_count_ops(al_cons(al_nth(2, O), al_cdr(Ops)), Cset, Acc);
                            false -> xa_air_h2l_fuse_count_ops(al_cdr(Ops), Cset, Acc)
                        end
                    end
                end
            end
    end.

%% Keep the candidates whose test result is used exactly once (by their own `br`).
xa_air_h2l_fuse_keep(Ks, Cands, Uses, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            C = xa_sb_get_val(al_car(Ks), Cands),
            xa_air_h2l_fuse_keep(
                al_cdr(Ks),
                Cands,
                Uses,
                case (xa_sb_get_val(al_car(C), Uses) =:= 1) of
                    true -> xa_sb_put(al_car(Ks), C, Acc);
                    false -> Acc
                end
            )
    end.

%% Lower a fused vector-family test and `br` (`xa-air-h2l-fuse-blocks` entry `fz`) into tag-5 and header-subtag
%% branches straight to the targets, publishing the loaded subtag for the true target, whose only predecessor this
%% test is: its first vector read reuses the subtag instead of reloading the header.
xa_air_h2l_emit_is_br(Fz, St) ->
    XOp = xa_air_h2l_subst_op(al_nth(1, Fz), xa_air_h2l_st_subst(St)),
    Subtags = al_nth(2, Fz),
    Tblk = al_nth(3, Fz),
    Fblk = al_nth(4, Fz),
    Src = al_nth(6, Fz),
    St0 = xa_air_h2l_st_set_src(St, Src),
    Wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [XOp], St0),
    Tr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Wr)], ['imm-i', 7]], al_cdr(Wr)),
    T5r = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Tr)], ['imm-i', 5]], al_cdr(Tr)),
    Brh = xa_air_h2l_fresh_blk(al_cdr(T5r)),
    Hblk = al_car(Brh),
    St1 = begin
        _Th1 = al_cdr(Brh),
        _Th2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(T5r), Hblk, nil, Fblk, nil, Src), _Th1),
        xa_air_h2l_open_blk(Hblk, nil, nil, _Th2)
    end,
    Hr = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], XOp, ['imm-i', -5]], St1),
    Sr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Hr)], ['imm-i', 248]], al_cdr(Hr)),
    St2 = xa_air_h2l_emit_subtag_br(al_car(Sr), Subtags, Tblk, Fblk, Src, al_cdr(Sr)),
    Vs = xa_air_h2l_st_vs(St2),
    case ((Vs =:= nil orelse Vs =:= []) orelse (not (xa_air_v_op_tag(XOp) =:= var))) of
        true -> St2;
        false ->
            xa_air_h2l_st_set_vs(
                St2,
                xa_air_h2l_vs_with(
                    Vs,
                    6,
                    xa_sb_put(al_nth(5, Fz), al_cons(xa_air_v_op_arg1(XOp), al_car(Sr)), al_at(Vs, 6))
                )
            )
    end.

%% Branch on masked subtag `subv`: each listed subtag jumps to `tblk`, and a mismatch of the last one to `fblk`.
xa_air_h2l_emit_subtag_br(Subv, Subtags, Tblk, Fblk, Src, St) ->
    Cr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, Subv], ['imm-i', al_car(Subtags)]], St),
    case al_null(al_cdr(Subtags)) of
        true -> xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Cr), Tblk, nil, Fblk, nil, Src), al_cdr(Cr));
        false ->
            Brn = xa_air_h2l_fresh_blk(al_cdr(Cr)),
            _Th1 = al_cdr(Brn),
            _Th2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Cr), Tblk, nil, al_car(Brn), nil, Src), _Th1),
            _Th3 = xa_air_h2l_open_blk(al_car(Brn), nil, nil, _Th2),
            xa_air_h2l_emit_subtag_br(Subv, al_cdr(Subtags), Tblk, Fblk, Src, _Th3)
    end.

%% Copy of the 9-slot vector shape state `vs` with slot `i` replaced by `v`.
xa_air_h2l_vs_with(Vs, I, V) ->
    al_vec([
        case (I =:= 0) of
            true -> V;
            false -> al_at(Vs, 0)
        end,
        case (I =:= 1) of
            true -> V;
            false -> al_at(Vs, 1)
        end,
        case (I =:= 2) of
            true -> V;
            false -> al_at(Vs, 2)
        end,
        case (I =:= 3) of
            true -> V;
            false -> al_at(Vs, 3)
        end,
        case (I =:= 4) of
            true -> V;
            false -> al_at(Vs, 4)
        end,
        case (I =:= 5) of
            true -> V;
            false -> al_at(Vs, 5)
        end,
        case (I =:= 6) of
            true -> V;
            false -> al_at(Vs, 6)
        end,
        case (I =:= 7) of
            true -> V;
            false -> al_at(Vs, 7)
        end,
        case (I =:= 8) of
            true -> V;
            false -> al_at(Vs, 8)
        end,
        case (I =:= 9) of
            true -> V;
            false -> al_at(Vs, 9)
        end,
        case (I =:= 10) of
            true -> V;
            false -> al_at(Vs, 10)
        end
    ]).

%% Add each skipped read's `result -> reused result` pair to the refine/check substitution map.
xa_air_h2l_vs_merge_subst(Ks, Cse, Subst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Subst;
        false ->
            xa_air_h2l_vs_merge_subst(
                al_cdr(Ks),
                Cse,
                xa_sb_put(al_car(Ks), xa_sb_get_val(al_car(Ks), Cse), Subst)
            )
    end.

%% Finish lowering block `b`: remember its published headers for the blocks it dominates.
xa_air_h2l_vs_leave(B, St) ->
    Vs = xa_air_h2l_st_vs(St),
    case (Vs =:= nil orelse Vs =:= []) of
        true -> St;
        false -> xa_air_h2l_st_set_vs(St, xa_air_h2l_vs_with(Vs, 3, xa_sb_put(B, al_at(Vs, 2), al_at(Vs, 3))))
    end.

%% Legalize one AIR-H function into AIR-L using module data kinds: check the consumed-builder freeze sites
%% (xa-air-sbf-fn), peel small block-0 u64 loops when Pass B unboxes at least one param, seed kinds/substs,
%% compute f64/u64 box elision, lower all blocks, and rebuild indices.
xa_air_h2l_fn_with_data(Fn0, DataMap) ->
    FnBase = xa_air_sbf_fn(xa_air_wproof_gate(Fn0, DataMap)),
    FnPeeled = xa_word_u64_peel_entry(FnBase, DataMap),
    xa_air_h2l_fn_core(FnPeeled, FnBase, DataMap).

xa_air_h2l_fn_core(Fn, FnBase, DataMap) ->
    Fparams = xa_air_fn_params(Fn),
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Valtbl = xa_air_fn_valtbl(Fn),
    Blkidx = xa_air_fn_blkidx(Fn),
    Sr = xa_air_h2l_seed_blks_u(Blocks, 0, Nb, Fparams, nil, 0, 0, #{}, #{}, nil, #{}, 0, DataMap),
    Meta = xa_air_h2l_scan_meta_u(Blocks, 0, Nb, nil, 0, 0, al_car(Sr), Valtbl, #{}, #{}, nil, none),
    Escan = al_car(Meta),
    Kmap1 = case (Nb =< 1) of
        true -> al_nth(1, Sr);
        false ->
            xa_air_h2l_prop_multi_pred(
                Blocks,
                Nb,
                Escan,
                xa_air_h2l_prop_single_pred(Blocks, 1, Nb, al_car(Escan), al_cdr(Escan), al_nth(1, Sr))
            )
    end,
    HasReg = al_nth(1, Meta),
    HasF64 = al_nth(4, Sr),
    HasClaim = case al_nth(5, Sr) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (not al_null(xa_air_wproof_tbl(DataMap)))
    end,
    Vsr = case (al_truthy(HasReg) orelse (al_len(al_cdr(Escan)) > 0)) of
        true -> nil;
        false -> xa_air_h2l_vs_analyze(Fn, al_car(Sr), Valtbl, DataMap, al_nth(2, Meta))
    end,
    Subst0 = case (Vsr =:= nil orelse Vsr =:= []) of
        true -> al_car(Sr);
        false -> xa_air_h2l_vs_merge_subst(maps:keys(al_car(Vsr)), al_car(Vsr), al_car(Sr))
    end,
    Em0 = #{},
    Finfo = case al_null(al_nth(2, Sr)) of
        true -> [Em0, nil, Em0];
        false -> xa_air_h2l_f64_sites(lists:reverse(al_nth(2, Sr)), Valtbl, Blocks, Subst0, Kmap1, #{}, nil, #{})
    end,
    Fsel = case (al_truthy(HasReg) orelse (not al_truthy(HasF64)) orelse (Nb =< 1)) of
        true -> [Em0, Em0, nil, Em0, Em0];
        false -> xa_air_h2l_fp_select(Blocks, Nb, Blkidx, Escan, Kmap1, Subst0, Valtbl, al_car(Finfo))
    end,
    Conv0 = al_car(Fsel),
    Bpm = al_nth(2, Fsel),
    Pbox = al_nth(2, Finfo),
    ElideM = case al_null(al_nth(1, Finfo)) of
        true -> Em0;
        false -> xa_air_h2l_f64_elide_set(Blocks, Nb, Valtbl, Subst0, Kmap1, Conv0, Bpm, Finfo, al_nth(4, Fsel))
    end,
    O2P = case al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "loop-opt")) of
        true ->
            (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "wasm-compact")));
        false -> nil
    end,
    Uvals0 = case al_truthy(al_nth(6, Sr)) of
        true -> xa_air_h2l_reserve_params(Fparams, Valtbl);
        false -> nil
    end,
    St0a = xa_air_h2l_st_set_o2(
        xa_air_h2l_st_set_elidebox(
            xa_air_h2l_st_set_kinds(xa_air_h2l_mk_st(Uvals0, Blkidx, Subst0), Kmap1, DataMap),
            ElideM
        ),
        O2P
    ),
    Lc = al_nth(3, Sr),
    St0l = xa_air_h2l_st_set_localf(
        St0a,
        case (al_len(Lc) =:= 0) of
            true -> Lc;
            false -> xa_air_h2l_localf_prune(Blocks, 0, Nb, Lc)
        end
    ),
    St0v = case (Vsr =:= nil orelse Vsr =:= []) of
        true -> St0l;
        false ->
            xa_air_h2l_st_set_vs(
                St0l,
                xa_air_h2l_vs_with(
                    al_cdr(Vsr),
                    7,
                    xa_air_h2l_fuse_blocks(Blocks, Nb, Blkidx, al_car(Escan), al_cdr(Escan))
                )
            )
    end,
    St0b = case al_truthy(HasReg) of
        true -> xa_air_h2l_st_set_traptype(St0v, 'no-share');
        false -> St0v
    end,
    Fpn = case (al_len(Conv0) =:= 0) of
        true -> nil;
        false -> xa_air_h2l_fp_names(maps:keys(Conv0), al_nth(1, Fsel), #{}, #{}, St0b)
    end,
    Fp = case (Fpn =:= nil orelse Fpn =:= []) of
        true -> nil;
        false -> [al_car(al_car(Fpn)), al_cdr(al_car(Fpn)), Bpm, al_nth(3, Fsel)]
    end,
    St0f = case (Fpn =:= nil orelse Fpn =:= []) of
        true -> St0b;
        false -> al_cdr(Fpn)
    end,
    Ur = xa_word_u64_init(Blocks, Nb, Blkidx, Escan, Kmap1, Subst0, Valtbl, DataMap, HasReg, Conv0, St0f),
    Up = al_car(Ur),
    St0 = al_cdr(Ur),
    case ((Up =:= nil orelse Up =:= []) andalso (not (Fn =:= FnBase))) of
        true -> xa_air_h2l_fn_core(FnBase, FnBase, DataMap);
        false ->
            Seed = case (al_len(Pbox) =:= 0) of
                true -> case (Fp =:= nil orelse Fp =:= []) of
                    true -> Em0;
                    false -> al_nth(1, Fp)
                end;
                false -> case (Fp =:= nil orelse Fp =:= []) of
                    true -> Pbox;
                    false -> xa_air_h2l_merge_maps(maps:keys(Pbox), Pbox, al_nth(1, Fp))
                end
            end,
            St1 = xa_air_h2l_blks_loop(Blocks, 0, Nb, Valtbl, Fp, Up, Seed, St0),
            Tt = xa_air_h2l_st_traptype(St1),
            St2 = case (is_list(Tt) andalso Tt =/= []) of
                true -> xa_air_h2l_emit_shared_trap_blks(Tt, St1);
                false -> St1
            end,
            Rblks0 = lists:reverse(xa_air_h2l_st_fblks(St2)),
            RawBlks = case al_truthy(HasClaim) of
                true -> xa_air_wproof_strip_raw(Rblks0);
                false -> Rblks0
            end,
            Bi = xa_air_l_build_blks_loop(RawBlks, 0, nil, nil, nil, Em0, nil, 0, Em0),
            xa_air_h2l_contract_fn(
                xa_air_mk_fn(
                    xa_air_fn_name(Fn),
                    case al_truthy(HasClaim) of
                        true -> xa_air_wproof_strip_ps(Fparams);
                        false -> Fparams
                    end,
                    xa_air_fn_rets(Fn),
                    xa_air_fn_effects(Fn),
                    xa_air_fn_caps(Fn),
                    xa_air_list_to_vec(al_nth(0, Bi)),
                    al_nth(1, Bi),
                    al_nth(2, Bi),
                    al_nth(3, Bi),
                    xa_dws_h2l_remap_locals(xa_air_fn_attrs(Fn), xa_air_h2l_st_f64map(St2))
                )
            )
    end.

%% Legalize a standalone AIR-H function into AIR-L with an empty module data-kind map.
xa_air_h2l_fn(Fn) ->
    xa_air_h2l_fn_with_data(Fn, #{}).

%% Legalize every function in a module from AIR-H to AIR-L in order.
xa_air_h2l_fns_loop(Fns, DataMap, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_h2l_fns_loop(
                al_cdr(Fns),
                DataMap,
                al_cons(xa_air_h2l_fn_with_data(al_car(Fns), DataMap), Acc)
            )
    end.

%% Legalize an entire AIR-H module into AIR-L and recompute exact interprocedural effect summaries on the
%% lowered functions.
xa_air_h2l_mod(Hmod) ->
    Wcr = xa_air_wproof_certify_fns(
        xa_air_mod_funcs(Hmod),
        xa_air_h2l_build_data_kinds(xa_air_mod_data(Hmod), #{})
    ),
    Fns1 = xa_air_h2l_fns_loop(al_car(Wcr), al_cdr(Wcr), nil),
    PrivP = xa_air_v_has_attr_p(xa_air_mod_attrs(Hmod), "privileged"),
    Fns = xa_air_l_fix_effects_opts(Fns1, PrivP),
    xa_air_ok(xa_air_mk_mod(xa_air_mod_name(Hmod), xa_air_mod_data(Hmod), Fns, xa_air_mod_attrs(Hmod))).

%% Public API: lower module forms to AIR-H, verify, legalize to AIR-L, and verify the resulting AIR-L module.
xa_air_lower_to_l_mod_forms(ModName, Forms, TopFnName) ->
    Hr = xa_air_lower_mod_forms(ModName, Forms, TopFnName),
    case al_truthy(xa_air_err_p(Hr)) of
        true -> Hr;
        false ->
            Hmod = al_cdr(Hr),
            PrivP = xa_air_v_has_attr_p(xa_air_mod_attrs(Hmod), "privileged"),
            Vr1 = xa_air_verify_mod_opts(Hmod, PrivP),
            case al_null(al_car(Vr1)) of
                true -> xa_air_err(xa_air_l_join_errs(al_nth(1, Vr1), ""));
                false ->
                    Lr = xa_air_h2l_mod(Hmod),
                    case al_truthy(xa_air_err_p(Lr)) of
                        true -> Lr;
                        false ->
                            Lmod = al_cdr(Lr),
                            Vr2 = xa_air_verify_mod_opts(Lmod, PrivP),
                            case al_null(al_car(Vr2)) of
                                true -> xa_air_err(xa_air_l_join_errs(al_nth(1, Vr2), ""));
                                false -> xa_air_ok(Lmod)
                            end
                    end
            end
    end.

%% Public API: lower module forms to verified AIR-L using the default `xa_main` entry function name.
xa_air_lower_to_l_forms(ModName, Forms) ->
    xa_air_lower_to_l_mod_forms(ModName, Forms, "xa_main").

%% Public API: parse an ALIEN source string, lower and verify to AIR-L, and pretty-print as AIR text.
xa_air_lower_to_l_text(ModName, Src) ->
    case (not is_list(Src)) of
        true -> xa_air_err("air-lower: expected string source");
        false ->
            Forms = xa_std_parse_lisp(Src),
            Lr = xa_air_lower_to_l_forms(ModName, Forms),
            case al_truthy(xa_air_err_p(Lr)) of
                true -> Lr;
                false -> xa_air_ok(xa_air_print_mod(al_cdr(Lr)))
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

