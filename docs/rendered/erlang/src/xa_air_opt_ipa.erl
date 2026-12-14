% [Alien pure view (erlang) | 228 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_ipa_loop_opt_p/1, xa_air_ipa_has_handler_p/3, xa_air_ipa_callee_ok_p/2, xa_air_ipa_call_ok_p/2, xa_air_ipa_origin_name/1, xa_air_ipa_strip_clone_attrs/2, xa_air_ipa_twin_attrs/1, xa_air_ipa_clone_attrs/3, xa_air_ipa_drop_bmask/2, xa_air_ipa_fresh_name/3, xa_air_ipa_val_caps_ok_p/2, xa_air_ipa_ops_all_val_p/2, xa_air_ipa_ops_ref_p/2, xa_air_ipa_ops_ref_except_p/4, xa_air_ipa_repeat/3, xa_air_ipa_get_cnt/2, xa_air_ipa_clo_origin/3, xa_air_ipa_add_inc_ops/2, xa_air_ipa_collect_inc/4, xa_air_ipa_edges_all_in_p/3, xa_air_ipa_seed_bp/5, xa_air_ipa_seed_blks/5, xa_air_ipa_prune_bp/5, xa_air_ipa_alias_gfp/4, xa_air_ipa_hof_aliases/2, xa_air_ipa_hof_cls_inst/10, xa_air_ipa_hof_cls_insts/12, xa_air_ipa_hof_edge_ok_p/3, xa_air_ipa_hof_branch_ok_p/4, xa_air_ipa_hof_cls_term/12, xa_air_ipa_has_invoke_p/2, xa_air_ipa_hof_scan_blks/13, xa_air_ipa_hof_analyze/3, xa_air_ipa_drop_alias_params/3, xa_air_ipa_drop_alias_args/4, xa_air_ipa_hof_rw_blk_ref/6, xa_air_ipa_hof_rw_term_ops/7, xa_air_ipa_hof_rw_insts/10, xa_air_ipa_hof_rw_blks/14, xa_air_ipa_hof_clone/7, xa_air_ipa_pick_hof_arg/5, xa_air_ipa_get_lam_tgt/5, xa_air_ipa_get_hof_spec/8, xa_air_ipa_hof_rw_call/4, xa_air_ipa_hof_rw_tail/4, xa_air_ipa_hof_caller_insts/8, xa_air_ipa_hof_caller_blks/8, xa_air_ipa_drop_dead_clo_insts/6, xa_air_ipa_drop_dead_clo_blks/6, xa_air_ipa_top_init_p/1, xa_air_ipa_blks_clo_new_p/3, xa_air_ipa_insts_clo_new_p/3, xa_air_ipa_hof_caller/2, xa_air_ipa_spec_hof_loop/5, xa_air_ipa_spec_hof/2, xa_air_opt_h_inline_update_cands/5, xa_air_opt_h_inline_has_site_p/5, xa_air_opt_h_inline_insts_site_p/5, xa_air_sroa_bx_rt_p/1, xa_air_sroa_bx_use_class/2, xa_air_sroa_bx_def_f64_p/4, xa_air_sroa_bx_region_op_p/1, xa_air_sroa_bx_param_f64s/2, xa_air_sroa_bx_param_names/2, xa_air_sroa_bx_raw_def_p/3, xa_air_sroa_bx_scan_insts/5, xa_air_sroa_bx_scan/6, xa_air_sroa_bx_bad_ops/2, xa_air_sroa_bx_dep/3, xa_air_sroa_bx_pinned_p/1, xa_air_sroa_bx_pinned_params/2, xa_air_sroa_bx_use_insts/4, xa_air_sroa_bx_use_edge/3, xa_air_sroa_bx_use_term/3, xa_air_sroa_bx_uses/5, xa_air_sroa_bx_close/4, xa_air_sroa_bx_seeds/3, xa_air_sroa_bx_root/3, xa_air_sroa_bx_proven_p/2, xa_air_sroa_bx_raw_p/2, xa_air_sroa_bx_chase/4, xa_air_sroa_bx_plan_ub/4, xa_air_sroa_bx_plan_bx/4, xa_air_sroa_bx_flat_put/3, xa_air_sroa_bx_flat_one/5, xa_air_sroa_bx_flatten/3, xa_air_sroa_bx_loads_insts/4, xa_air_sroa_bx_loads/4, xa_air_sroa_bx_win_ok_p/2, xa_air_sroa_bx_walk/9, xa_air_sroa_bx_check_loads/6, xa_air_sroa_bx_prune_loop/4, xa_air_sroa_bx_prune_loads/4, xa_air_sroa_bx_nuse/2, xa_air_sroa_bx_count_ops/3, xa_air_sroa_bx_inst_args/3, xa_air_sroa_bx_count_insts/7, xa_air_sroa_bx_count/7, xa_air_sroa_bx_src/3, xa_air_sroa_bx_deletable_p/4, xa_air_sroa_bx_dead_seeds/6, xa_air_sroa_bx_dead/5, xa_air_sroa_bx_dels/4, xa_air_sroa_bx_rw_insts/7, xa_air_sroa_bx_rw_blocks/7, xa_air_sroa_bx_apply/4, xa_air_sroa_bx_has_box_insts/3, xa_air_sroa_bx_has_box_p/3, xa_air_sroa_bx_raw_box_op/4, xa_air_sroa_bx_canon_insts/6, xa_air_sroa_bx_canon_blks/6, xa_air_sroa_bx_canon/1, xa_air_sroa_bx_fn/2, xa_air_ipa_st_src_a/0, xa_air_ipa_st_src_b/0, xa_air_ipa_selftest/0, xa_air_opt_l_sbpos_split_cands/8, xa_air_opt_par_any_loop_opt_p/1, xa_air_opt_par_merge_runs_idx/1, xa_air_opt_par_lpt_buckets/2, xa_air_opt_par_merge_res/1, xa_air_opt_par_strip_idx/2, xa_air_opt_par_tag_all/4, xa_air_opt_par_mk_tasks/3, xa_air_opt_par_h_worker/1, xa_air_opt_par_h_fns_opts/5, xa_air_opt_par_h_fns/3, xa_air_opt_par_l_worker/1, xa_air_opt_par_l_fns_opts/3, xa_air_opt_par_l_fns/1, xa_air_opt_par_tc_devirt_fns/3, xa_air_opt_par_known_clo_fns/2, xa_air_opt_par_sroa_clo_fns/2, xa_air_opt_par_det_check_str/1, xa_air_opt_gvn_ref_root/2, xa_air_opt_gvn_key_ref/6, xa_air_opt_gvn_track_vdef/6, xa_air_opt_gvn_vpred_info/4, xa_air_opt_gvn_vpred_lookup/2, xa_air_opt_gvn_vpred_edge/3, xa_air_opt_gvn_only_vpreds/1, xa_air_opt_gvn_edge_dead_p/2, xa_air_opt_gvn_live_preds/5, xa_air_opt_gvn_in_rest/4, xa_air_opt_gvn_preds_ok_p/2, xa_air_opt_gvn_in_multi/3, xa_air_opt_l_sr_len_load_fit61_p/2, xa_air_opt_l_sr_cmp_attrs_ok_p/1, xa_air_opt_shl3_build_bad/1, xa_air_opt_l_sr_cmp_shl3/10, xa_air_opt_collapse_same_br/1, xa_air_opt_dp_srng_fit61_p/2, xa_air_opt_dp_cmp_shl3/6, xa_air_opt_dp_track_i64/6, xa_air_opt_dp_sub104_edge/2, xa_air_opt_l_can_cascade_p/3, xa_air_opt_l_post_dce_cascade/6, xa_be_x64_r11_ext_clobber_p/2, xa_be_x64_fwd_imm_ovf_stores/2, xa_be_x64_tc_ovf_leaf_fwd/1, xa_air_ipa_fix_args_ok_p/6, xa_air_ipa_fix_fresh_name/3, xa_air_ipa_fix_make_clone/3, xa_air_opt_h_inline_const_args/3, xa_air_ipa_spec_fixnum/1]).

%% True when `fn` carries the `-O2` `loop-opt` attribute.
xa_air_ipa_loop_opt_p(Fn) ->
    xa_air_opt_licm_tag_p(xa_air_fn_attrs(Fn), "loop-opt").

%% True when any block of `blocks` from `b` carries a `handler` attribute.
% -spec xa_air_ipa_has_handler_p(any(), integer(), integer()) -> any().
xa_air_ipa_has_handler_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false -> case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, B)), "handler")) of
            true -> true;
            false -> xa_air_ipa_has_handler_p(Blocks, al_wrap((B + 1)), Nb)
        end
    end.

%% True when `fn` is eligible as an IPA callee within `max-insts` total instructions.
% -spec xa_air_ipa_callee_ok_p(any(), integer()) -> any().
xa_air_ipa_callee_ok_p(Fn, MaxInsts) ->
    case ((Fn =:= nil orelse Fn =:= []) orelse al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(Fn))) of
        true -> nil;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            ((Nb > 0) andalso
                (xa_list_len(xa_air_blk_params(al_at(Blks, 0))) =:= xa_list_len(xa_air_fn_params(Fn))) andalso
                (not al_truthy(xa_air_ipa_has_handler_p(Blks, 0, Nb))) andalso
                (xa_air_opt_h_inline_count_insts_blks(Blks, 0, Nb, 0) =< MaxInsts))
    end.

%% True when a `call` instruction has no attributes or facts blocking IPA specialization.
xa_air_ipa_call_ok_p(Ins, Vt) ->
    Attrs = xa_air_inst_attrs(Ins),
    Facts = xa_air_inst_facts(Ins),
    ((not al_truthy(xa_air_v_has_attr_p(Attrs, "noinline"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(Attrs, "ret-guard"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(Attrs, "cap"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(Attrs, "caps"))) andalso
        (not al_truthy(xa_air_v_has_fact_p(Facts, "unique"))) andalso
        (not al_truthy(xa_air_v_has_fact_p(Facts, "consuming"))) andalso
        (not al_truthy(xa_air_opt_h_inline_dsts_unique_p(xa_air_inst_dsts(Ins), Vt)))).

%% Returns the originating source function name of `fn`, preserving any existing `ipa-owner` attribute.
xa_air_ipa_origin_name(Fn) ->
    A = xa_air_v_get_attr(xa_air_fn_attrs(Fn), "ipa-owner"),
    case ((is_list(A) andalso A =/= []) andalso is_list(al_cdr(A))) of
        true -> al_cdr(A);
        false -> xa_air_fn_name(Fn)
    end.

%% Strips `entry`, `ffi-export`, `ipa-owner`, `raw-mv`, `raw-f64-v2`, `closed-world`, and `sv-nomv` attributes from `attrs`
%% for a specialized clone (IPA clones emit plain calls without `(attr abi ...)`).
xa_air_ipa_strip_clone_attrs(Attrs, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(begin
            A = al_car(Attrs),
            case (A =:= "entry") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (A =:= "ffi-export") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (A =:= "sv-nomv") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (A =:= "sv-nomv-a64") of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case (A =:= "raw-mv") of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    case (A =:= "raw-f64-v2") of
                                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                        _ ->
                                                            case (A =:= "closed-world") of
                                                                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                _ ->
                                                                    case case is_atom(A) of
                                                                        true ->
                                                                            begin
                                                                                S = al_str(A),
                                                                                ((S =:= "raw-mv") orelse
                                                                                    (S =:= "raw-f64-v2") orelse
                                                                                    (S =:= "closed-world") orelse
                                                                                    (S =:= "sv-nomv") orelse
                                                                                    (S =:= "sv-nomv-a64"))
                                                                            end;
                                                                        false -> nil
                                                                    end of
                                                                        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                        _ ->
                                                                            case (is_list(A) andalso A =/= []) of
                                                                                true ->
                                                                                    begin
                                                                                        K = al_str(al_car(A)),
                                                                                        ((K =:= "entry") orelse
                                                                                            (K =:= "ffi-export") orelse
                                                                                            (K =:= "ipa-owner") orelse
                                                                                            (K =:= "sv-nomv") orelse
                                                                                            (K =:= "sv-nomv-a64") orelse
                                                                                            (K =:= "raw-mv") orelse
                                                                                            (K =:= "raw-f64-v2") orelse
                                                                                            (K =:= "closed-world"))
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
        end) of
            true -> xa_air_ipa_strip_clone_attrs(al_cdr(Attrs), Acc);
            false -> xa_air_ipa_strip_clone_attrs(al_cdr(Attrs), al_cons(al_car(Attrs), Acc))
        end
    end.

%% Attributes of a W13-C twin of a function with attributes `attrs`: the clone strip, but keeping the W13-B convention
%% flags (`raw-mv`, `raw-f64-v2`, `closed-world`), since a twin has the same parameters and reps and its redirected call
%% sites keep their `(attr abi ...)` clause.
xa_air_ipa_twin_attrs(Attrs) ->
    A0 = xa_air_ipa_strip_clone_attrs(Attrs, nil),
    A1 = case al_truthy(xa_air_v_has_attr_p(Attrs, "closed-world")) of
        true -> al_cons("closed-world", A0);
        false -> A0
    end,
    A2 = case al_truthy(xa_air_v_has_attr_p(Attrs, "raw-mv")) of
        true -> al_cons("raw-mv", A1);
        false -> A1
    end,
    case al_truthy(xa_air_v_has_attr_p(Attrs, "raw-f64-v2")) of
        true -> al_cons("raw-f64-v2", A2);
        false -> A2
    end.

%% Builds clone function attributes from `attrs`, `caller-attrs`, and originating source name `own`:
%% strips `entry`/`ffi-export`, copies `loop-opt`/`no-loop-vec`/`acr-preempt` from `caller-attrs`, and attaches `ipa-owner`.
xa_air_ipa_clone_attrs(Attrs, CallerAttrs, Own) ->
    Base = xa_air_ipa_strip_clone_attrs(Attrs, nil),
    A1 = case al_truthy(xa_air_opt_licm_tag_p(Base, "loop-opt")) of
        true -> Base;
        false -> al_cons("loop-opt", Base)
    end,
    A2 = case (al_truthy(xa_air_opt_licm_tag_p(CallerAttrs, "no-loop-vec")) andalso
        (not al_truthy(xa_air_opt_licm_tag_p(A1, "no-loop-vec")))) of
        true -> al_cons("no-loop-vec", A1);
        false -> A1
    end,
    A3 = case (al_truthy(xa_air_opt_licm_tag_p(CallerAttrs, "acr-preempt")) andalso
        (not al_truthy(xa_air_opt_licm_tag_p(A2, "acr-preempt")))) of
        true -> al_cons("acr-preempt", A2);
        false -> A2
    end,
    al_cons(['ipa-owner', Own], A3).

%% Drops any `(bmask ...)` attribute from `attrs` (argument positions change when HOF calls are specialized).
xa_air_ipa_drop_bmask(Attrs, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Attrs)) andalso (al_str(al_car(al_car(Attrs))) =:= "bmask")) of
            true -> xa_air_ipa_drop_bmask(al_cdr(Attrs), Acc);
            false -> xa_air_ipa_drop_bmask(al_cdr(Attrs), al_cons(al_car(Attrs), Acc))
        end
    end.

%% Allocates a fresh ASCII-safe module-private function name `__ipa_<pfx>_<id>` not in `fm`.
% -spec xa_air_ipa_fresh_name(any(), integer(), any()) -> any().
xa_air_ipa_fresh_name(Pfx, Id, Fm) ->
    Cand = ("__ipa_" ++ (Pfx ++ ("_" ++ al_str(Id)))),
    case maps:is_key(Cand, Fm) of
        true -> xa_air_ipa_fresh_name(Pfx, al_wrap((Id + 1)), Fm);
        false -> al_cons(Cand, al_wrap((Id + 1)))
    end.

%% True when every operand of `ops` has type `val` in `vt` and carries neither `unique` nor `consuming`.
xa_air_ipa_val_caps_ok_p(Ops, Vt) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false -> case (not (xa_air_v_op_tag(al_car(Ops)) =:= var)) of
            true -> nil;
            false -> Nm = xa_air_v_op_arg1(al_car(Ops)),
            Ty = xa_air_v_op_type(al_car(Ops), Vt),
            Fs = xa_air_v_val_facts(Nm, Vt),
            case ((not (Ty =:= nil orelse Ty =:= [])) andalso
                (al_str(Ty) =:= "val") andalso
                (not al_truthy(xa_air_v_has_fact_p(Fs, "unique"))) andalso
                (not al_truthy(xa_air_v_has_fact_p(Fs, "consuming")))) of
                true -> xa_air_ipa_val_caps_ok_p(al_cdr(Ops), Vt);
                false -> nil
            end
        end
    end.

%% True when every operand of `ops` has type `val` in `vt`.
xa_air_ipa_ops_all_val_p(Ops, Vt) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false -> Ty = xa_air_v_op_type(al_car(Ops), Vt),
        case ((not (Ty =:= nil orelse Ty =:= [])) andalso (al_str(Ty) =:= "val")) of
            true -> xa_air_ipa_ops_all_val_p(al_cdr(Ops), Vt);
            false -> nil
        end
    end.

%% True when any operand of `ops` references a variable in `vset` (recursing into blk-ref/sw-arm).
xa_air_ipa_ops_ref_p(Ops, Vset) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> Op = al_car(Ops),
        Tag = case (is_list(Op) andalso Op =/= []) of
            true -> al_car(Op);
            false -> nil
        end,
        case (Tag =:= var) of
            true -> case maps:is_key(al_nth(1, Op), Vset) of
                true -> true;
                false -> xa_air_ipa_ops_ref_p(al_cdr(Ops), Vset)
            end;
            false -> case (Tag =:= 'blk-ref') of
                true -> xa_air_ipa_ops_ref_p(xa_append_fast(al_nth(2, Op), al_cdr(Ops)), Vset);
                false -> case (Tag =:= 'sw-arm') of
                    true -> xa_air_ipa_ops_ref_p(al_cons(al_nth(2, Op), al_cdr(Ops)), Vset);
                    false -> xa_air_ipa_ops_ref_p(al_cdr(Ops), Vset)
                end
            end
        end
    end.

%% True when any operand of `ops` except index `skip` references a variable in `vset`.
% -spec xa_air_ipa_ops_ref_except_p(any(), integer(), integer(), any()) -> any().
xa_air_ipa_ops_ref_except_p(Ops, I, Skip, Vset) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> case (I =:= Skip) of
            true -> xa_air_ipa_ops_ref_except_p(al_cdr(Ops), al_wrap((I + 1)), Skip, Vset);
            false -> case ((xa_air_v_op_tag(al_car(Ops)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_car(Ops)), Vset)) of
                true -> true;
                false -> xa_air_ipa_ops_ref_except_p(al_cdr(Ops), al_wrap((I + 1)), Skip, Vset)
            end
        end
    end.

%% Builds a list of `n` copies of `v`.
% -spec xa_air_ipa_repeat(integer(), any(), any()) -> any().
xa_air_ipa_repeat(N, V, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_air_ipa_repeat(al_wrap((N - 1)), V, al_cons(V, Acc))
    end.

%% Gets the integer count for `k` in map `m`, defaulting to 0.
xa_air_ipa_get_cnt(M, K) ->
    V = maps:get(K, M, nil),
    case (V =:= nil orelse V =:= []) of
        true -> 0;
        false -> V
    end.

%% Resolves `opnd` to a known local `h.clo.new` closure `(lam-name lam-fn caps k)` in `caller`, or nil.
xa_air_ipa_clo_origin(Opnd, Caller, Fm) ->
    case (not (xa_air_v_op_tag(Opnd) =:= var)) of
        true -> nil;
        false ->
            Vt = xa_air_fn_valtbl(Caller),
            Ve = maps:get(xa_air_v_op_arg1(Opnd), Vt, nil),
            case ((Ve =:= nil orelse Ve =:= []) orelse (not (al_nth(5, Ve) =:= "h.clo.new"))) of
                true -> nil;
                false ->
                    Ins = al_at(xa_air_blk_insts(al_at(xa_air_fn_blocks(Caller), al_nth(3, Ve))), al_nth(4, Ve)),
                    Args = xa_air_inst_args(Ins),
                    Lname = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                        true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                        false -> nil
                    end,
                    Lfn = case (Lname =:= nil orelse Lname =:= []) of
                        true -> nil;
                        false -> maps:get(Lname, Fm, nil)
                    end,
                    Caps = case (is_list(Args) andalso Args =/= []) of
                        true -> al_cdr(Args);
                        false -> nil
                    end,
                    Nc = xa_list_len(Caps),
                    case ((Lfn =:= nil orelse Lfn =:= []) orelse
                        (Nc > 4) orelse
                        (not al_truthy(xa_air_sroa_lam_ok_p(Lfn))) orelse
                        (not al_truthy(xa_air_ipa_val_caps_ok_p(Caps, Vt)))) of
                        true -> nil;
                        false ->
                            Lblks = xa_air_fn_blocks(Lfn),
                            Lnb = al_len(Lblks),
                            Ok = case (Nc =:= 0) of
                                true -> (al_len(xa_air_sroa_self_scan(Lblks, 0, Lnb, #{})) =:= 0);
                                false -> (not al_truthy(xa_air_opt_h_inline_entry_has_pred_p(Lblks, 0, Lnb, xa_air_fn_blkidx(Lfn))))
                            end,
                            case al_truthy(Ok) of
                                true -> [Lname, Lfn, Caps, Nc];
                                false -> nil
                            end
                    end
            end
    end.

%% Records incoming block-reference argument lists for each target block name into `inc`.
xa_air_ipa_add_inc_ops(Ops, Inc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Inc;
        false -> Op = al_car(Ops),
        Tag = case (is_list(Op) andalso Op =/= []) of
            true -> al_car(Op);
            false -> nil
        end,
        case (Tag =:= 'blk-ref') of
            true -> Bn = al_nth(1, Op),
            xa_air_ipa_add_inc_ops(al_cdr(Ops), al_put(Inc, Bn, al_cons(al_nth(2, Op), maps:get(Bn, Inc, nil))));
            false -> case (Tag =:= 'sw-arm') of
                true -> xa_air_ipa_add_inc_ops(al_cons(al_nth(2, Op), al_cdr(Ops)), Inc);
                false -> xa_air_ipa_add_inc_ops(al_cdr(Ops), Inc)
            end
        end
    end.

%% Collects all incoming edge argument lists per block name across `blocks`.
% -spec xa_air_ipa_collect_inc(any(), integer(), integer(), any()) -> any().
xa_air_ipa_collect_inc(Blocks, B, Nb, Inc) ->
    case (B >= Nb) of
        true -> Inc;
        false ->
            Term = xa_air_blk_term(al_at(Blocks, B)),
            xa_air_ipa_collect_inc(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                case (Term =:= nil orelse Term =:= []) of
                    true -> Inc;
                    false -> xa_air_ipa_add_inc_ops(xa_air_term_args(Term), Inc)
                end
            )
    end.

%% True when every incoming edge list in `edges` passes a variable in `aset` at index `pos`.
% -spec xa_air_ipa_edges_all_in_p(any(), integer(), any()) -> any().
xa_air_ipa_edges_all_in_p(Edges, Pos, Aset) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> true;
        false -> A = al_nth(Pos, al_car(Edges)),
        case ((not (A =:= nil orelse A =:= [])) andalso
            (xa_air_v_op_tag(A) =:= var) andalso
            maps:is_key(xa_air_v_op_arg1(A), Aset)) of
            true -> xa_air_ipa_edges_all_in_p(al_cdr(Edges), Pos, Aset);
            false -> nil
        end
    end.

%% Seeds candidate alias set with `root` and every non-entry block parameter of type `val`.
% -spec xa_air_ipa_seed_bp(any(), integer(), any(), any(), any()) -> any().
xa_air_ipa_seed_bp(Params, J, Bname, Pinfo, Aset) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> al_cons(Pinfo, Aset);
        false ->
            P = al_car(Params),
            Nm = xa_air_v_param_name(P),
            Ty = al_str(xa_air_v_param_type(P)),
            case (Ty =:= "val") of
                true ->
                    xa_air_ipa_seed_bp(
                        al_cdr(Params),
                        al_wrap((J + 1)),
                        Bname,
                        al_put(Pinfo, Nm, al_cons(Bname, J)),
                        al_put(Aset, Nm, true)
                    );
                false -> xa_air_ipa_seed_bp(al_cdr(Params), al_wrap((J + 1)), Bname, Pinfo, Aset)
            end
    end.

%% Seeds candidate alias block parameters across blocks `1..nb-1`.
% -spec xa_air_ipa_seed_blks(any(), integer(), integer(), any(), any()) -> any().
xa_air_ipa_seed_blks(Blocks, B, Nb, Pinfo, Aset) ->
    case (B >= Nb) of
        true -> al_cons(Pinfo, Aset);
        false ->
            Blk = al_at(Blocks, B),
            R = xa_air_ipa_seed_bp(xa_air_blk_params(Blk), 0, xa_air_blk_name(Blk), Pinfo, Aset),
            xa_air_ipa_seed_blks(Blocks, al_wrap((B + 1)), Nb, al_car(R), al_cdr(R))
    end.

%% Prunes one round of candidate block parameters whose incoming edges are not all in `aset`.
xa_air_ipa_prune_bp(Ks, Pinfo, Inc, Aset, Chg) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Aset, Chg);
        false ->
            Nm = al_car(Ks),
            Pj = maps:get(Nm, Pinfo, nil),
            Edges = maps:get(al_car(Pj), Inc, nil),
            Ok = case (is_list(Edges) andalso Edges =/= []) of
                true ->
                    xa_air_ipa_edges_all_in_p(Edges, al_cdr(Pj), Aset);
                false -> nil
            end,
            case al_truthy(Ok) of
                true -> xa_air_ipa_prune_bp(al_cdr(Ks), Pinfo, Inc, Aset, Chg);
                false -> xa_air_ipa_prune_bp(al_cdr(Ks), Pinfo, Inc, maps:remove(Nm, Aset), true)
            end
    end.

%% Greatest-fixed-point computation of block-parameter aliases of entry parameter `root`.
% -spec xa_air_ipa_alias_gfp(any(), any(), any(), integer()) -> any().
xa_air_ipa_alias_gfp(Pinfo, Inc, Aset, Fuel) ->
    case (Fuel =< 0) of
        true -> Aset;
        false ->
            R = xa_air_ipa_prune_bp(maps:keys(Pinfo), Pinfo, Inc, Aset, nil),
            case al_truthy(al_cdr(R)) of
                true -> xa_air_ipa_alias_gfp(Pinfo, Inc, al_car(R), al_wrap((Fuel - 1)));
                false -> al_car(R)
            end
    end.

%% Computes the alias set of entry parameter `idx` in `hof`, or nil if entry back-edges break it.
% -spec xa_air_ipa_hof_aliases(any(), integer()) -> any().
xa_air_ipa_hof_aliases(Hof, Idx) ->
    Blocks = xa_air_fn_blocks(Hof),
    Nb = al_len(Blocks),
    E = al_at(Blocks, 0),
    P = al_nth(Idx, xa_air_blk_params(E)),
    case ((P =:= nil orelse P =:= []) orelse (not (al_str(xa_air_v_param_type(P)) =:= "val"))) of
        true -> nil;
        false ->
            Root = xa_air_v_param_name(P),
            Inc = xa_air_ipa_collect_inc(Blocks, 0, Nb, #{}),
            Sd = xa_air_ipa_seed_blks(Blocks, 1, Nb, #{}, al_put(#{}, Root, true)),
            Aset = xa_air_ipa_alias_gfp(al_car(Sd), Inc, al_cdr(Sd), al_wrap((al_len(al_car(Sd)) + 2))),
            EEdges = maps:get(xa_air_blk_name(E), Inc, nil),
            case ((EEdges =:= nil orelse EEdges =:= []) orelse
                al_truthy(xa_air_ipa_edges_all_in_p(EEdges, Idx, Aset))) of
                true -> Aset;
                false -> nil
            end
    end.

%% Classifies one instruction's uses of `aset` inside `hof`; returns updated `sites` or nil on escape.
% -spec xa_air_ipa_hof_cls_inst(any(), any(), any(), any(), any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_ipa_hof_cls_inst(Ins, Key, HofName, HofParams, HofRets, Idx, Larity, Vt, Aset, Sites) ->
    Args = xa_air_inst_args(Ins),
    case (not al_truthy(xa_air_ipa_ops_ref_p(Args, Aset))) of
        true -> Sites;
        false ->
            Op = al_str(xa_air_inst_op(Ins)),
            Dsts = xa_air_inst_dsts(Ins),
            case ((Op =:= "call.clo") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_car(Args)), Aset) andalso
                (not al_truthy(xa_air_ipa_ops_ref_p(al_cdr(Args), Aset))) andalso
                (is_list(Dsts) andalso Dsts =/= []) andalso
                al_null(al_cdr(Dsts)) andalso
                (al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "val") andalso
                al_truthy(xa_air_sroa_clo_attrs_ok(xa_air_inst_attrs(Ins))) andalso
                (xa_list_len(al_cdr(Args)) =:= Larity) andalso
                al_truthy(xa_air_ipa_ops_all_val_p(al_cdr(Args), Vt))) of
                true -> al_put(Sites, Key, clo);
                false -> case ((Op =:= "call.rt") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    al_pairp(al_cdr(Args)) andalso
                    (xa_air_v_callee_name(Args) =:= "rt_b_funcall") andalso
                    (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
                    maps:is_key(xa_air_v_op_arg1(al_nth(1, Args)), Aset) andalso
                    (not al_truthy(xa_air_ipa_ops_ref_p(al_cdr(al_cdr(Args)), Aset))) andalso
                    (is_list(Dsts) andalso Dsts =/= []) andalso
                    al_null(al_cdr(Dsts)) andalso
                    (al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "val") andalso
                    al_truthy(xa_air_sroa_clo_attrs_ok(xa_air_inst_attrs(Ins))) andalso
                    (xa_list_len(al_cdr(al_cdr(Args))) =:= Larity) andalso
                    al_truthy(xa_air_ipa_ops_all_val_p(al_cdr(al_cdr(Args)), Vt))) of
                    true -> al_put(Sites, Key, fc);
                    false -> case ((Op =:= "call") andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        (xa_air_v_callee_name(Args) =:= HofName) andalso
                        al_truthy(xa_air_ipa_call_ok_p(Ins, Vt)) andalso
                        al_truthy(xa_air_opt_h_inline_args_match_p(al_cdr(Args), HofParams, Vt)) andalso
                        al_truthy(xa_air_opt_h_inline_dsts_match_p(Dsts, HofRets)) andalso
                        al_truthy(begin
                            A = al_nth(Idx, al_cdr(Args)),
                            ((not (A =:= nil orelse A =:= [])) andalso
                                (xa_air_v_op_tag(A) =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(A), Aset))
                        end) andalso
                        (not al_truthy(xa_air_ipa_ops_ref_except_p(al_cdr(Args), 0, Idx, Aset)))) of
                        true -> al_put(Sites, Key, self);
                        false -> nil
                    end
                end
            end
    end.

%% Classifies all instructions of block `b` inside `hof`.
% -spec xa_air_ipa_hof_cls_insts(any(), integer(), integer(), integer(), any(), any(), any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_ipa_hof_cls_insts(Insts, I, N, B, HofName, HofParams, HofRets, Idx, Larity, Vt, Aset, Sites) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> nil;
        false -> case (I >= N) of
            true -> Sites;
            false -> Ns = xa_air_ipa_hof_cls_inst(
                al_at(Insts, I),
                xa_air_sroa_key(B, I),
                HofName,
                HofParams,
                HofRets,
                Idx,
                Larity,
                Vt,
                Aset,
                Sites
            ),
            xa_air_ipa_hof_cls_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                HofName,
                HofParams,
                HofRets,
                Idx,
                Larity,
                Vt,
                Aset,
                Ns
            )
        end
    end.

%% Checks that every edge argument in `bargs` that belongs to `aset` lands on a target param in `aset`.
xa_air_ipa_hof_edge_ok_p(Bargs, Tparams, Aset) ->
    case ((Bargs =:= nil orelse Bargs =:= []) andalso (Tparams =:= nil orelse Tparams =:= [])) of
        true -> true;
        false -> case ((Bargs =:= nil orelse Bargs =:= []) orelse (Tparams =:= nil orelse Tparams =:= [])) of
            true -> nil;
            false -> A = al_car(Bargs),
            Tp = al_car(Tparams),
            case ((xa_air_v_op_tag(A) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(A), Aset) andalso
                (not maps:is_key(xa_air_v_param_name(Tp), Aset))) of
                true -> nil;
                false -> xa_air_ipa_hof_edge_ok_p(al_cdr(Bargs), al_cdr(Tparams), Aset)
            end
        end
    end.

%% Checks all `blk-ref` targets of a jump/br/switch terminator for `aset` escapes.
xa_air_ipa_hof_branch_ok_p(Ops, Blocks, Blkidx, Aset) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false -> Op = al_car(Ops),
        Tag = case (is_list(Op) andalso Op =/= []) of
            true -> al_car(Op);
            false -> nil
        end,
        case (Tag =:= var) of
            true -> case maps:is_key(al_nth(1, Op), Aset) of
                true -> nil;
                false -> xa_air_ipa_hof_branch_ok_p(al_cdr(Ops), Blocks, Blkidx, Aset)
            end;
            false -> case (Tag =:= 'blk-ref') of
                true -> Bi = maps:get(al_nth(1, Op), Blkidx, nil),
                case ((Bi =:= nil orelse Bi =:= []) orelse
                    (not al_truthy(xa_air_ipa_hof_edge_ok_p(al_nth(2, Op), xa_air_blk_params(al_at(Blocks, Bi)), Aset)))) of
                    true -> nil;
                    false -> xa_air_ipa_hof_branch_ok_p(al_cdr(Ops), Blocks, Blkidx, Aset)
                end;
                false -> case (Tag =:= 'sw-arm') of
                    true -> xa_air_ipa_hof_branch_ok_p(al_cons(al_nth(2, Op), al_cdr(Ops)), Blocks, Blkidx, Aset);
                    false -> xa_air_ipa_hof_branch_ok_p(al_cdr(Ops), Blocks, Blkidx, Aset)
                end
            end
        end
    end.

%% Classifies one block's terminator for `aset`; returns updated `tsites` or nil on escape.
% -spec xa_air_ipa_hof_cls_term(any(), integer(), any(), any(), any(), any(), any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_ipa_hof_cls_term(Term, B, Blocks, Blkidx, HofName, HofParams, HofRets, Idx, Larity, Vt, Aset, Tsites) ->
    case (Term =:= nil orelse Term =:= []) of
        true -> Tsites;
        false ->
            Args = xa_air_term_args(Term),
            case (not al_truthy(xa_air_ipa_ops_ref_p(Args, Aset))) of
                true -> Tsites;
                false ->
                    Op = al_str(xa_air_term_op(Term)),
                    case ((Op =:= "jump") orelse (Op =:= "br") orelse (Op =:= "switch")) of
                        true -> case al_truthy(xa_air_ipa_hof_branch_ok_p(Args, Blocks, Blkidx, Aset)) of
                            true -> Tsites;
                            false -> nil
                        end;
                        false -> case ((Op =:= "tailcall.clo") andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                            maps:is_key(xa_air_v_op_arg1(al_car(Args)), Aset) andalso
                            (not al_truthy(xa_air_ipa_ops_ref_p(al_cdr(Args), Aset))) andalso
                            (HofRets =:= ["val"]) andalso
                            al_truthy(xa_air_sroa_clo_attrs_ok(xa_air_term_attrs(Term))) andalso
                            (xa_list_len(al_cdr(Args)) =:= Larity) andalso
                            al_truthy(xa_air_ipa_ops_all_val_p(al_cdr(Args), Vt))) of
                            true -> al_put(Tsites, B, 'tail-clo');
                            false -> case ((Op =:= "tailcall") andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                (xa_air_v_callee_name(Args) =:= HofName) andalso
                                al_null(xa_air_term_attrs(Term)) andalso
                                al_truthy(xa_air_opt_h_inline_args_match_p(al_cdr(Args), HofParams, Vt)) andalso
                                al_truthy(begin
                                    A = al_nth(Idx, al_cdr(Args)),
                                    ((not (A =:= nil orelse A =:= [])) andalso
                                        (xa_air_v_op_tag(A) =:= var) andalso
                                        maps:is_key(xa_air_v_op_arg1(A), Aset))
                                end) andalso
                                (not al_truthy(xa_air_ipa_ops_ref_except_p(al_cdr(Args), 0, Idx, Aset)))) of
                                true -> al_put(Tsites, B, 'tail-self');
                                false -> nil
                            end
                        end
                    end
            end
    end.

%% True when `sites` or `tsites` contains at least one actual closure invocation (`clo`/`fc`/`tail-clo`).
xa_air_ipa_has_invoke_p(Ks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            V = maps:get(al_car(Ks), M, nil),
            ((V =:= clo) orelse (V =:= fc) orelse (V =:= 'tail-clo'))
        end) of
            true -> true;
            false -> xa_air_ipa_has_invoke_p(al_cdr(Ks), M)
        end
    end.

%% Walks all blocks of `hof` classifying uses of `aset`; returns `(aset sites tsites)` or nil.
% -spec xa_air_ipa_hof_scan_blks(any(), integer(), integer(), any(), any(), any(), any(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_ipa_hof_scan_blks(Blocks, B, Nb, Blkidx, HofName, HofParams, HofRets, Idx, Larity, Vt, Aset, Sites, Tsites) ->
    case (B >= Nb) of
        true ->
            case (al_truthy(xa_air_ipa_has_invoke_p(maps:keys(Sites), Sites)) orelse
                al_truthy(xa_air_ipa_has_invoke_p(maps:keys(Tsites), Tsites))) of
                true -> [Aset, Sites, Tsites];
                false -> nil
            end;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            S1 = xa_air_ipa_hof_cls_insts(
                Insts,
                0,
                al_len(Insts),
                B,
                HofName,
                HofParams,
                HofRets,
                Idx,
                Larity,
                Vt,
                Aset,
                Sites
            ),
            case (S1 =:= nil orelse S1 =:= []) of
                true -> nil;
                false ->
                    T1 = xa_air_ipa_hof_cls_term(
                        xa_air_blk_term(Blk),
                        B,
                        Blocks,
                        Blkidx,
                        HofName,
                        HofParams,
                        HofRets,
                        Idx,
                        Larity,
                        Vt,
                        Aset,
                        Tsites
                    ),
                    case (T1 =:= nil orelse T1 =:= []) of
                        true -> nil;
                        false ->
                            xa_air_ipa_hof_scan_blks(
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                Blkidx,
                                HofName,
                                HofParams,
                                HofRets,
                                Idx,
                                Larity,
                                Vt,
                                Aset,
                                S1,
                                T1
                            )
                    end
            end
    end.

%% Analyzes whether `hof` can be specialized for parameter `idx` with a lambda of arity `larity`.
% -spec xa_air_ipa_hof_analyze(any(), integer(), integer()) -> any().
xa_air_ipa_hof_analyze(Hof, Idx, Larity) ->
    Aset = xa_air_ipa_hof_aliases(Hof, Idx),
    case (Aset =:= nil orelse Aset =:= []) of
        true -> nil;
        false ->
            Blocks = xa_air_fn_blocks(Hof),
            xa_air_ipa_hof_scan_blks(
                Blocks,
                0,
                al_len(Blocks),
                xa_air_fn_blkidx(Hof),
                xa_air_fn_name(Hof),
                xa_air_fn_params(Hof),
                xa_air_fn_rets(Hof),
                Idx,
                Larity,
                xa_air_fn_valtbl(Hof),
                Aset,
                #{},
                #{}
            )
    end.

%% Drops parameters whose names belong to `aset` from `params`.
xa_air_ipa_drop_alias_params(Params, Aset, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Params),
            xa_air_ipa_drop_alias_params(
                al_cdr(Params),
                Aset,
                case maps:is_key(xa_air_v_param_name(P), Aset) of
                    true -> Acc;
                    false -> al_cons(P, Acc)
                end
            )
    end.

%% Drops edge arguments corresponding to target block parameters in `aset`.
xa_air_ipa_drop_alias_args(Bargs, Tparams, Aset, Acc) ->
    case ((Bargs =:= nil orelse Bargs =:= []) orelse (Tparams =:= nil orelse Tparams =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_ipa_drop_alias_args(
                al_cdr(Bargs),
                al_cdr(Tparams),
                Aset,
                case maps:is_key(xa_air_v_param_name(al_car(Tparams)), Aset) of
                    true -> Acc;
                    false -> al_cons(al_car(Bargs), Acc)
                end
            )
    end.

%% Rewrites one `blk-ref` operand for a cloned HOF terminator: drops alias args and prepends `cap-vars` on entry edges.
xa_air_ipa_hof_rw_blk_ref(Op, Blocks, Blkidx, EntryName, CapVars, Aset) ->
    Bn = al_nth(1, Op),
    Bi = maps:get(Bn, Blkidx, nil),
    Tparams = xa_air_blk_params(al_at(Blocks, Bi)),
    Kept = xa_air_ipa_drop_alias_args(al_nth(2, Op), Tparams, Aset, nil),
    Nargs = case (Bn =:= EntryName) of
        true -> xa_append_fast(CapVars, Kept);
        false -> Kept
    end,
    ['blk-ref', Bn, Nargs].

%% Rewrites `blk-ref` / `sw-arm` operands in a cloned HOF terminator: drops alias args and prepends `cap-vars` on entry edges.
xa_air_ipa_hof_rw_term_ops(Ops, Blocks, Blkidx, EntryName, CapVars, Aset, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Op = al_car(Ops),
            Tag = case (is_list(Op) andalso Op =/= []) of
                true -> al_car(Op);
                false -> nil
            end,
            case (Tag =:= 'blk-ref') of
                true -> xa_air_ipa_hof_rw_term_ops(
                    al_cdr(Ops),
                    Blocks,
                    Blkidx,
                    EntryName,
                    CapVars,
                    Aset,
                    al_cons(xa_air_ipa_hof_rw_blk_ref(Op, Blocks, Blkidx, EntryName, CapVars, Aset), Acc)
                );
                false -> case (Tag =:= 'sw-arm') of
                    true -> Tgt = al_nth(2, Op),
                    Nr = case ((is_list(Tgt) andalso Tgt =/= []) andalso (al_car(Tgt) =:= 'blk-ref')) of
                        true -> xa_air_ipa_hof_rw_blk_ref(Tgt, Blocks, Blkidx, EntryName, CapVars, Aset);
                        false -> Tgt
                    end,
                    xa_air_ipa_hof_rw_term_ops(
                        al_cdr(Ops),
                        Blocks,
                        Blkidx,
                        EntryName,
                        CapVars,
                        Aset,
                        al_cons(['sw-arm', al_nth(1, Op), Nr], Acc)
                    );
                    false -> xa_air_ipa_hof_rw_term_ops(al_cdr(Ops), Blocks, Blkidx, EntryName, CapVars, Aset, al_cons(Op, Acc))
                end
            end
    end.

%% Rewrites one block's instructions for a specialized HOF clone.
% -spec xa_air_ipa_hof_rw_insts(any(), integer(), integer(), integer(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_ipa_hof_rw_insts(Insts, I, N, B, Sites, LamTgt, NewName, CapVars, Idx, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Insts, I),
            S = maps:get(xa_air_sroa_key(B, I), Sites, nil),
            Args = xa_air_inst_args(Ins),
            Nins = case (S =:= clo) of
                true -> xa_air_mk_inst(
                    xa_air_inst_dsts(Ins),
                    "call",
                    al_cons(['imm-sym', LamTgt], xa_append_fast(CapVars, al_cdr(Args))),
                    xa_air_inst_facts(Ins),
                    xa_air_inst_src(Ins),
                    nil
                );
                false -> case (S =:= fc) of
                    true -> xa_air_mk_inst(
                        xa_air_inst_dsts(Ins),
                        "call",
                        al_cons(['imm-sym', LamTgt], xa_append_fast(CapVars, al_cdr(al_cdr(Args)))),
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        nil
                    );
                    false -> case (S =:= self) of
                        true -> xa_air_mk_inst(
                            xa_air_inst_dsts(Ins),
                            "call",
                            al_cons(['imm-sym', NewName], xa_append_fast(CapVars, xa_air_sroa_drop_nth(al_cdr(Args), Idx, nil))),
                            xa_air_inst_facts(Ins),
                            xa_air_inst_src(Ins),
                            xa_air_ipa_drop_bmask(xa_air_inst_attrs(Ins), nil)
                        );
                        false -> Ins
                    end
                end
            end,
            xa_air_ipa_hof_rw_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                Sites,
                LamTgt,
                NewName,
                CapVars,
                Idx,
                al_cons(Nins, Acc)
            )
    end.

%% Rewrites all blocks of `hof` into its specialized clone body.
% -spec xa_air_ipa_hof_rw_blks(any(), integer(), integer(), any(), any(), any(), any(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_ipa_hof_rw_blks(Blocks, B, Nb, Blkidx, EntryName, Pre, CapVars, Idx, LamTgt, NewName, Aset, Sites, Tsites, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Ninsts = xa_air_ipa_hof_rw_insts(Insts, 0, al_len(Insts), B, Sites, LamTgt, NewName, CapVars, Idx, nil),
            Bparams0 = xa_air_ipa_drop_alias_params(xa_air_blk_params(Blk), Aset, nil),
            Nbparams = case (B =:= 0) of
                true -> xa_append_fast(Pre, Bparams0);
                false -> Bparams0
            end,
            T0 = xa_air_blk_term(Blk),
            Ts = maps:get(B, Tsites, nil),
            Nterm = case (Ts =:= 'tail-clo') of
                true -> xa_air_mk_term(
                    "tailcall",
                    al_cons(['imm-sym', LamTgt], xa_append_fast(CapVars, al_cdr(xa_air_term_args(T0)))),
                    xa_air_term_src(T0),
                    nil
                );
                false -> case (Ts =:= 'tail-self') of
                    true -> xa_air_mk_term(
                        "tailcall",
                        al_cons(['imm-sym', NewName], xa_append_fast(CapVars, xa_air_sroa_drop_nth(al_cdr(xa_air_term_args(T0)), Idx, nil))),
                        xa_air_term_src(T0),
                        nil
                    );
                    false -> case (T0 =:= nil orelse T0 =:= []) of
                        true -> T0;
                        false -> xa_air_mk_term(
                            xa_air_term_op(T0),
                            xa_air_ipa_hof_rw_term_ops(xa_air_term_args(T0), Blocks, Blkidx, EntryName, CapVars, Aset, nil),
                            xa_air_term_src(T0),
                            xa_air_term_attrs(T0)
                        )
                    end
                end
            end,
            xa_air_ipa_hof_rw_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                EntryName,
                Pre,
                CapVars,
                Idx,
                LamTgt,
                NewName,
                Aset,
                Sites,
                Tsites,
                al_cons(xa_air_mk_blk(
                    xa_air_blk_id(Blk),
                    xa_air_blk_name(Blk),
                    Nbparams,
                    Ninsts,
                    Nterm,
                    xa_air_blk_attrs(Blk)
                ), Acc)
            )
    end.

%% Clones `hof` specialized for parameter `idx` -> direct calls to `lam-tgt` with `ncaps` leading capture params.
% -spec xa_air_ipa_hof_clone(any(), integer(), any(), any(), integer(), any(), any()) -> any().
xa_air_ipa_hof_clone(Hof, Idx, NewName, LamTgt, Ncaps, An, CallerAttrs) ->
    Blocks = xa_air_fn_blocks(Hof),
    Nb = al_len(Blocks),
    Blkidx = xa_air_fn_blkidx(Hof),
    EntryName = xa_air_blk_name(al_at(Blocks, 0)),
    Pre = xa_air_sroa_cap_params(Ncaps, 0, xa_air_sroa_defnames(Blocks, 0, Nb, #{}), #{}, nil),
    CapVars = xa_air_sroa_param_vars(Pre, nil),
    Nblks = xa_air_ipa_hof_rw_blks(
        Blocks,
        0,
        Nb,
        Blkidx,
        EntryName,
        Pre,
        CapVars,
        Idx,
        LamTgt,
        NewName,
        al_nth(0, An),
        al_nth(1, An),
        al_nth(2, An),
        nil
    ),
    Nparams = xa_append_fast(Pre, xa_air_sroa_drop_nth(xa_air_fn_params(Hof), Idx, nil)),
    Nattrs = xa_air_ipa_clone_attrs(xa_air_fn_attrs(Hof), CallerAttrs, xa_air_ipa_origin_name(Hof)),
    xa_air_opt_rebuild_fn(
        xa_air_mk_fn(
            NewName,
            Nparams,
            xa_air_fn_rets(Hof),
            xa_air_fn_effects(Hof),
            xa_air_fn_caps(Hof),
            Nblks,
            #{},
            nil,
            #{},
            Nattrs
        ),
        Nblks
    ).

%% Finds the first argument index `idx` of `cargs` backed by a known local closure whose HOF parameter is specializable.
%% Returns `(idx lam-name lam-fn caps nc an)` or nil.
% -spec xa_air_ipa_pick_hof_arg(any(), integer(), any(), any(), any()) -> any().
xa_air_ipa_pick_hof_arg(Cargs, Idx, Caller, Hof, Fm) ->
    case (Cargs =:= nil orelse Cargs =:= []) of
        true -> nil;
        false ->
            Orig = xa_air_ipa_clo_origin(al_car(Cargs), Caller, Fm),
            case (Orig =:= nil orelse Orig =:= []) of
                true -> xa_air_ipa_pick_hof_arg(al_cdr(Cargs), al_wrap((Idx + 1)), Caller, Hof, Fm);
                false ->
                    Lfn = al_nth(1, Orig),
                    Hcaps = begin
                        C = xa_air_fn_caps(Hof),
                        case is_number(C) of
                            true -> C;
                            false -> 0
                        end
                    end,
                    Lcaps = begin
                        C_1 = xa_air_fn_caps(Lfn),
                        case is_number(C_1) of
                            true -> C_1;
                            false -> 0
                        end
                    end,
                    An = case al_truthy(xa_air_cap_allowed_p(Lcaps, Hcaps)) of
                        true -> xa_air_ipa_hof_analyze(Hof, Idx, xa_list_len(xa_air_fn_params(Lfn)));
                        false -> nil
                    end,
                    case (not (An =:= nil orelse An =:= [])) of
                        true -> [Idx, al_nth(0, Orig), Lfn, al_nth(2, Orig), al_nth(3, Orig), An];
                        false -> xa_air_ipa_pick_hof_arg(al_cdr(Cargs), al_wrap((Idx + 1)), Caller, Hof, Fm)
                    end
            end
    end.

%% Obtains or builds the unpacked lambda target for `(lam-name lfn nc)` in HOF pass state `st`.
%% State `st` is `(fm lam-cache hof-cache per-cnt tot-cnt next-id new-fns)`. Returns `(tgt-name . st2)` or nil.
% -spec xa_air_ipa_get_lam_tgt(any(), any(), integer(), any(), any()) -> any().
xa_air_ipa_get_lam_tgt(Lname, Lfn, Nc, CallerAttrs, St) ->
    case (Nc =:= 0) of
        true -> al_cons(Lname, St);
        false ->
            Lcache = al_nth(1, St),
            Lkey = (Lname ++ (":" ++ al_str(Nc))),
            Hit = maps:get(Lkey, Lcache, nil),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> al_cons(Hit, St);
                false ->
                    Fr = xa_air_ipa_fresh_name("lam", al_nth(5, St), al_nth(0, St)),
                    Enm = al_car(Fr),
                    Nid = al_cdr(Fr),
                    Ef0 = xa_air_sroa_env_fn(Lfn, Nc, Enm),
                    case (Ef0 =:= nil orelse Ef0 =:= []) of
                        true -> nil;
                        false ->
                            Ef = xa_air_mk_fn(
                                xa_air_fn_name(Ef0),
                                xa_air_fn_params(Ef0),
                                xa_air_fn_rets(Ef0),
                                xa_air_fn_effects(Ef0),
                                xa_air_fn_caps(Ef0),
                                xa_air_fn_blocks(Ef0),
                                xa_air_fn_valtbl(Ef0),
                                xa_air_fn_valord(Ef0),
                                xa_air_fn_blkidx(Ef0),
                                xa_air_ipa_clone_attrs(xa_air_fn_attrs(Ef0), CallerAttrs, xa_air_ipa_origin_name(Lfn))
                            ),
                            St2 = [
                                al_put(al_nth(0, St), Enm, Ef),
                                al_put(Lcache, Lkey, Enm),
                                al_nth(2, St),
                                al_nth(3, St),
                                al_nth(4, St),
                                Nid,
                                al_cons(Ef, al_nth(6, St))
                            ],
                            al_cons(Enm, St2)
                    end
            end
    end.

%% Obtains or builds the specialized HOF clone for `(hof idx lname lfn nc an)` within clone budgets (<=4/callee, <=24/mod).
%% Returns `(spec-name . st2)` or nil. The cache key `<idx>:<nc>:<len hname>:<hname><lname>` is injective (decimal
%% integers, length-prefixed `hname`), so no function-name text can make two specializations share one clone.
% -spec xa_air_ipa_get_hof_spec(any(), integer(), any(), any(), integer(), any(), any(), any()) -> any().
xa_air_ipa_get_hof_spec(Hof, Idx, Lname, Lfn, Nc, An, CallerAttrs, St) ->
    Hname = xa_air_fn_name(Hof),
    Hcache = al_nth(2, St),
    Hkey = (al_str(Idx) ++ (":" ++ (al_str(Nc) ++ (":" ++ (al_str(al_len(Hname)) ++ (":" ++ (Hname ++ Lname))))))),
    Hit = maps:get(Hkey, Hcache, nil),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> al_cons(Hit, St);
        false ->
            Pc = xa_air_ipa_get_cnt(al_nth(3, St), Hname),
            Tc = al_nth(4, St),
            case ((Pc >= 4) orelse (Tc >= 24)) of
                true -> nil;
                false ->
                    Lr = xa_air_ipa_get_lam_tgt(Lname, Lfn, Nc, CallerAttrs, St),
                    case (Lr =:= nil orelse Lr =:= []) of
                        true -> nil;
                        false ->
                            Ltgt = al_car(Lr),
                            St1 = al_cdr(Lr),
                            Fr = xa_air_ipa_fresh_name("hof", al_nth(5, St1), al_nth(0, St1)),
                            Snm = al_car(Fr),
                            Nid = al_cdr(Fr),
                            Sfn = xa_air_ipa_hof_clone(Hof, Idx, Snm, Ltgt, Nc, An, CallerAttrs),
                            St2 = [
                                al_put(al_nth(0, St1), Snm, Sfn),
                                al_nth(1, St1),
                                al_put(al_nth(2, St1), Hkey, Snm),
                                al_put(al_nth(3, St1), Hname, al_wrap((Pc + 1))),
                                al_wrap((Tc + 1)),
                                Nid,
                                al_cons(Sfn, al_nth(6, St1))
                            ],
                            al_cons(Snm, St2)
                    end
            end
    end.

%% Attempts to specialize one `call` instruction in `caller`; returns `(new-inst st2 changed)`.
xa_air_ipa_hof_rw_call(Ins, Caller, CallerCaps, St) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    Vt = xa_air_fn_valtbl(Caller),
    case (not ((Op =:= "call") andalso
        (is_list(Args) andalso Args =/= []) andalso
        (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
        al_truthy(xa_air_ipa_call_ok_p(Ins, Vt)))) of
        true -> [Ins, St, nil];
        false ->
            Hname = al_str(xa_air_v_op_arg1(al_car(Args))),
            Hof = case (Hname =:= xa_air_fn_name(Caller)) of
                true -> nil;
                false -> maps:get(Hname, al_nth(0, St), nil)
            end,
            case ((Hof =:= nil orelse Hof =:= []) orelse
                (not al_truthy(xa_air_ipa_callee_ok_p(Hof, 180))) orelse
                (not al_truthy(xa_air_cap_allowed_p(
                    begin
                        C = xa_air_fn_caps(Hof),
                        case is_number(C) of
                            true -> C;
                            false -> 0
                        end
                    end,
                    CallerCaps
                ))) orelse
                (not al_truthy(xa_air_opt_h_inline_args_match_p(al_cdr(Args), xa_air_fn_params(Hof), Vt))) orelse
                (not al_truthy(xa_air_opt_h_inline_dsts_match_p(xa_air_inst_dsts(Ins), xa_air_fn_rets(Hof))))) of
                true -> [Ins, St, nil];
                false ->
                    Pick = xa_air_ipa_pick_hof_arg(al_cdr(Args), 0, Caller, Hof, al_nth(0, St)),
                    case (Pick =:= nil orelse Pick =:= []) of
                        true -> [Ins, St, nil];
                        false ->
                            Sr = xa_air_ipa_get_hof_spec(
                                Hof,
                                al_nth(0, Pick),
                                al_nth(1, Pick),
                                al_nth(2, Pick),
                                al_nth(4, Pick),
                                al_nth(5, Pick),
                                xa_air_fn_attrs(Caller),
                                St
                            ),
                            case (Sr =:= nil orelse Sr =:= []) of
                                true -> [Ins, St, nil];
                                false ->
                                    Snm = al_car(Sr),
                                    Nargs = al_cons(['imm-sym', Snm], xa_append_fast(al_nth(3, Pick), xa_air_sroa_drop_nth(al_cdr(Args), al_nth(0, Pick), nil))),
                                    Nins = xa_air_mk_inst(
                                        xa_air_inst_dsts(Ins),
                                        "call",
                                        Nargs,
                                        xa_air_inst_facts(Ins),
                                        xa_air_inst_src(Ins),
                                        xa_air_ipa_drop_bmask(xa_air_inst_attrs(Ins), nil)
                                    ),
                                    [Nins, al_cdr(Sr), true]
                            end
                    end
            end
    end.

%% Attempts to specialize one `tailcall` terminator in `caller`; returns `(new-term st2 changed)`.
xa_air_ipa_hof_rw_tail(Term, Caller, CallerCaps, St) ->
    case ((Term =:= nil orelse Term =:= []) orelse
        (not (al_str(xa_air_term_op(Term)) =:= "tailcall")) orelse
        (not al_null(xa_air_term_attrs(Term)))) of
        true -> [Term, St, nil];
        false ->
            Args = xa_air_term_args(Term),
            Vt = xa_air_fn_valtbl(Caller),
            case (not ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym'))) of
                true -> [Term, St, nil];
                false ->
                    Hname = al_str(xa_air_v_op_arg1(al_car(Args))),
                    Hof = case (Hname =:= xa_air_fn_name(Caller)) of
                        true -> nil;
                        false -> maps:get(Hname, al_nth(0, St), nil)
                    end,
                    case ((Hof =:= nil orelse Hof =:= []) orelse
                        (not al_truthy(xa_air_ipa_callee_ok_p(Hof, 180))) orelse
                        (not al_truthy(xa_air_cap_allowed_p(
                            begin
                                C = xa_air_fn_caps(Hof),
                                case is_number(C) of
                                    true -> C;
                                    false -> 0
                                end
                            end,
                            CallerCaps
                        ))) orelse
                        (not al_truthy(xa_air_opt_h_inline_args_match_p(al_cdr(Args), xa_air_fn_params(Hof), Vt))) orelse
                        (not (xa_air_fn_rets(Hof) =:= xa_air_fn_rets(Caller)))) of
                        true -> [Term, St, nil];
                        false ->
                            Pick = xa_air_ipa_pick_hof_arg(al_cdr(Args), 0, Caller, Hof, al_nth(0, St)),
                            case (Pick =:= nil orelse Pick =:= []) of
                                true -> [Term, St, nil];
                                false ->
                                    Sr = xa_air_ipa_get_hof_spec(
                                        Hof,
                                        al_nth(0, Pick),
                                        al_nth(1, Pick),
                                        al_nth(2, Pick),
                                        al_nth(4, Pick),
                                        al_nth(5, Pick),
                                        xa_air_fn_attrs(Caller),
                                        St
                                    ),
                                    case (Sr =:= nil orelse Sr =:= []) of
                                        true -> [Term, St, nil];
                                        false ->
                                            Snm = al_car(Sr),
                                            Nargs = al_cons(['imm-sym', Snm], xa_append_fast(al_nth(3, Pick), xa_air_sroa_drop_nth(al_cdr(Args), al_nth(0, Pick), nil))),
                                            Nterm = xa_air_mk_term("tailcall", Nargs, xa_air_term_src(Term), nil),
                                            [Nterm, al_cdr(Sr), true]
                                    end
                            end
                    end
            end
    end.

%% Rewrites instructions of one caller block for HOF specialization.
% -spec xa_air_ipa_hof_caller_insts(any(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_ipa_hof_caller_insts(Insts, I, N, Caller, CallerCaps, St, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Insts
                end,
                St,
                Chg
            ];
        false ->
            R = xa_air_ipa_hof_rw_call(al_at(Insts, I), Caller, CallerCaps, St),
            xa_air_ipa_hof_caller_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Caller,
                CallerCaps,
                al_nth(1, R),
                al_cons(al_nth(0, R), Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(2, R) end
            )
    end.

%% Rewrites all blocks of `caller` for HOF specialization.
% -spec xa_air_ipa_hof_caller_blks(any(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_ipa_hof_caller_blks(Blocks, B, Nb, Caller, CallerCaps, St, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Blocks
                end,
                St,
                Chg
            ];
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Ir = xa_air_ipa_hof_caller_insts(Insts, 0, al_len(Insts), Caller, CallerCaps, St, nil, nil),
            Tr = xa_air_ipa_hof_rw_tail(xa_air_blk_term(Blk), Caller, CallerCaps, al_nth(1, Ir)),
            Bchg = case al_nth(2, Ir) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    al_nth(2, Tr)
            end,
            Nblk = case al_truthy(Bchg) of
                true ->
                    xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        al_nth(0, Ir),
                        al_nth(0, Tr),
                        xa_air_blk_attrs(Blk)
                    );
                false -> Blk
            end,
            xa_air_ipa_hof_caller_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Caller,
                CallerCaps,
                al_nth(1, Tr),
                al_cons(Nblk, Acc),
                case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Bchg end
            )
    end.

%% Drops unused `h.clo.new` instructions in one block after HOF specialization.
% -spec xa_air_ipa_drop_dead_clo_insts(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_ipa_drop_dead_clo_insts(Insts, I, N, Uses, Acc, Chg) ->
    case (I >= N) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Insts
end, Chg);
        false ->
            Ins = al_at(Insts, I),
            D0 = xa_air_sroa_dst1(Ins),
            Dead = ((not (D0 =:= nil orelse D0 =:= [])) andalso
                (al_str(xa_air_inst_op(Ins)) =:= "h.clo.new") andalso
                (not maps:is_key(D0, Uses))),
            xa_air_ipa_drop_dead_clo_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Uses,
                case al_truthy(Dead) of
                    true -> Acc;
                    false -> al_cons(Ins, Acc)
                end,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Dead end
            )
    end.

%% Drops unused `h.clo.new` instructions across all blocks of a rewritten caller.
% -spec xa_air_ipa_drop_dead_clo_blks(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_ipa_drop_dead_clo_blks(Blocks, B, Nb, Uses, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            case al_truthy(Chg) of
                true -> xa_air_list_to_vec(lists:reverse(Acc));
                false -> Blocks
            end;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            R = xa_air_ipa_drop_dead_clo_insts(Insts, 0, al_len(Insts), Uses, nil, nil),
            Nblk = case al_truthy(al_cdr(R)) of
                true ->
                    xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        al_car(R),
                        xa_air_blk_term(Blk),
                        xa_air_blk_attrs(Blk)
                    );
                false -> Blk
            end,
            xa_air_ipa_drop_dead_clo_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Uses,
                al_cons(Nblk, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(R) end
            )
    end.

%% True when `fn` is a synthetic one-shot top-level init function (`__air_top_init` or `__air_top_init_<N>`).
xa_air_ipa_top_init_p(Fn) ->
    Nm = xa_air_fn_name(Fn),
    N = al_len(Nm),
    case (Nm =:= "__air_top_init") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (N > 15) of true -> string_eq_at(Nm, 0, "__air_top_init_"); false -> nil end
    end.

%% True when a block of `blocks` from `b` makes a closure (`h.clo.new`): every HOF specialization needs a known local
%% closure argument (xa-air-ipa-clo-origin), so a caller without one is skipped before any call site is screened.
% -spec xa_air_ipa_blks_clo_new_p(any(), integer(), integer()) -> any().
xa_air_ipa_blks_clo_new_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false -> case al_truthy(begin
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_ipa_insts_clo_new_p(Insts, 0, al_len(Insts))
        end) of
            true -> true;
            false -> xa_air_ipa_blks_clo_new_p(Blocks, al_wrap((B + 1)), Nb)
        end
    end.

%% True when an instruction of `insts` from `i` is an `h.clo.new`.
% -spec xa_air_ipa_insts_clo_new_p(any(), integer(), integer()) -> any().
xa_air_ipa_insts_clo_new_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case (al_str(xa_air_inst_op(al_at(Insts, I))) =:= "h.clo.new") of
            true -> true;
            false -> xa_air_ipa_insts_clo_new_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% Specializes HOF call sites inside one `-O2` (`loop-opt`) caller function, skipping one-shot `__air_top_init`.
xa_air_ipa_hof_caller(Fn, St) ->
    case ((not al_truthy(xa_air_ipa_loop_opt_p(Fn))) orelse
        al_truthy(xa_air_ipa_top_init_p(Fn)) orelse
        (not al_truthy(xa_air_ipa_blks_clo_new_p(xa_air_fn_blocks(Fn), 0, al_len(xa_air_fn_blocks(Fn)))))) of
        true -> al_cons(Fn, St);
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            Ccaps = begin
                C = xa_air_fn_caps(Fn),
                case is_number(C) of
                    true -> C;
                    false -> 0
                end
            end,
            R = xa_air_ipa_hof_caller_blks(Blocks, 0, Nb, Fn, Ccaps, St, nil, nil),
            case (not al_truthy(al_nth(2, R))) of
                true -> al_cons(Fn, al_nth(1, R));
                false ->
                    B1 = al_nth(0, R),
                    Uses = xa_air_opt_count_uses_blks(B1, 0, Nb, #{}),
                    B2 = xa_air_ipa_drop_dead_clo_blks(B1, 0, Nb, Uses, nil, nil),
                    al_cons(xa_air_opt_rebuild_fn(Fn, B2), al_nth(1, R))
            end
    end.

%% Iterates Pass A across all module functions, returning `(funcs . final-st)`.
xa_air_ipa_spec_hof_loop(Fs, Orig, St, Acc, Chg) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true ->
            case (not al_truthy(Chg)) of
                true -> al_cons(Orig, St);
                false -> al_cons(xa_append_fast(lists:reverse(Acc), lists:reverse(al_nth(6, St))), St)
            end;
        false ->
            Fn = al_car(Fs),
            R = xa_air_ipa_hof_caller(Fn, St),
            Nfn = al_car(R),
            xa_air_ipa_spec_hof_loop(
                al_cdr(Fs),
                Orig,
                al_cdr(R),
                al_cons(Nfn, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (Nfn =:= Fn)) end
            )
    end.

%% Pass A entry point: specializes HOF call sites in `-O2` (`loop-opt`) callers (up to 2 rounds, <= 24 HOF clones total).
xa_air_ipa_spec_hof(Funcs, DataKinds) ->
    case ((not al_truthy(xa_air_opt_par_any_loop_opt_p(Funcs))) orelse
        ((is_list(Funcs) andalso Funcs =/= []) andalso
            (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(al_car(Funcs)), "opt-size")) orelse
                al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(al_car(Funcs)), "wasm-compact"))))) of
        true -> Funcs;
        false ->
            Fm = xa_air_sroa_fn_map(Funcs, #{}),
            St = [Fm, #{}, #{}, #{}, 0, 0, nil],
            P1 = xa_air_ipa_spec_hof_loop(Funcs, Funcs, St, nil, nil),
            R1 = al_car(P1),
            St1 = al_cdr(P1),
            Out = case (R1 =:= Funcs) of
                true -> Funcs;
                false ->
                    Fm2 = xa_air_sroa_fn_map(R1, #{}),
                    St2 = [Fm2, al_nth(1, St1), al_nth(2, St1), al_nth(3, St1), al_nth(4, St1), al_nth(5, St1), nil],
                    al_car(xa_air_ipa_spec_hof_loop(R1, R1, St2, nil, nil))
            end,
            xa_air_ipa_mark_sv_nomv(Out)
    end.

%% The callee map of xa-air-opt-h-inline-build-cands over `new`, given the map `cands` it returned for the same-length,
%% same-order `old` list: a pass that keeps a function `eq` keeps its candidacy (callee-ok-p reads only the function and
%% `data-kinds`, and no pass changes a signature, so the return map is the same), so only rewritten functions are
%% screened again. Returns `cands` itself when no function changed.
xa_air_opt_h_inline_update_cands(Old, New, DataKinds, RetsMap, Cands) ->
    case ((Old =:= nil orelse Old =:= []) orelse (New =:= nil orelse New =:= [])) of
        true -> Cands;
        false -> case (al_car(Old) =:= al_car(New)) of
            true -> xa_air_opt_h_inline_update_cands(al_cdr(Old), al_cdr(New), DataKinds, RetsMap, Cands);
            false -> Fn = al_car(New),
            Nm = xa_air_fn_name(Fn),
            R = xa_air_opt_h_inline_build_cands_loop([Fn], DataKinds, RetsMap, #{}),
            Nc = case maps:is_key(Nm, R) of
                true -> al_put(Cands, Nm, maps:get(Nm, R, nil));
                false -> case maps:is_key(Nm, Cands) of
                    true -> maps:remove(Nm, Cands);
                    false -> Cands
                end
            end,
            xa_air_opt_h_inline_update_cands(al_cdr(Old), al_cdr(New), DataKinds, RetsMap, Nc)
        end
    end.

%% True when a block of `blocks` from `b` holds a direct `call` to a `cand-map` name other than `self`: the only sites
%% xa-air-opt-h-inline-insts can splice, so a caller without one skips the RPO walk and name seeding.
% -spec xa_air_opt_h_inline_has_site_p(any(), integer(), integer(), any(), any()) -> any().
xa_air_opt_h_inline_has_site_p(Blocks, B, Nb, CandMap, Self) ->
    case (B >= Nb) of
        true -> nil;
        false -> case al_truthy(begin
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_opt_h_inline_insts_site_p(Insts, 0, al_len(Insts), CandMap, Self)
        end) of
            true -> true;
            false -> xa_air_opt_h_inline_has_site_p(Blocks, al_wrap((B + 1)), Nb, CandMap, Self)
        end
    end.

%% True when an instruction of `insts` from `i` is a direct `call` to a `cand-map` name other than `self`.
% -spec xa_air_opt_h_inline_insts_site_p(any(), integer(), integer(), any(), any()) -> any().
xa_air_opt_h_inline_insts_site_p(Insts, I, N, CandMap, Self) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Cn = case (al_str(xa_air_inst_op(Ins)) =:= "call") of
                true -> xa_air_v_callee_name(xa_air_inst_args(Ins));
                false -> nil
            end,
            case (is_list(Cn) andalso maps:is_key(Cn, CandMap) andalso (not (Cn =:= Self))) of
                true -> true;
                false -> xa_air_opt_h_inline_insts_site_p(Insts, al_wrap((I + 1)), N, CandMap, Self)
            end
    end.

%% Runtime routines that read only the `f64` payload of their `val` arguments, never their identity.
xa_air_sroa_bx_rt_p(Rtn) ->
    ((Rtn =:= "rt_b_f64_add") orelse
        (Rtn =:= "rt_b_f64_sub") orelse
        (Rtn =:= "rt_b_f64_mul") orelse
        (Rtn =:= "rt_b_f64_div") orelse
        (Rtn =:= "rt_b_f64_lt") orelse
        (Rtn =:= "rt_b_f64_gt") orelse
        (Rtn =:= "rt_b_f64_eq") orelse
        (Rtn =:= "rt_b_f64_sqrt") orelse
        (Rtn =:= "rt_b_f64_floor") orelse
        (Rtn =:= "rt_b_f64_ceil") orelse
        (Rtn =:= "rt_b_f64_trunc") orelse
        (Rtn =:= "rt_b_f64_to_bits") orelse
        (Rtn =:= "rt_b_f64_to_int") orelse
        (Rtn =:= "rt_b_f64_to_str")).

%% Identity class of an instruction's variable operands: 'value when each is read only for its numeric value or kind,
%% 'alias for `h.check` / `h.refine` (whose result is the operand itself), 'load for an `f64` payload read at tagged
%% offset 3, 'lane for a packed f64/f32 setter (its lane value stored raw), or nil when an operand may escape.
xa_air_sroa_bx_use_class(Opstr, Args) ->
    case ((Opstr =:= "h.f64.unbox") orelse
        (Opstr =:= "h.is") orelse
        (Opstr =:= "h.null?") orelse
        (Opstr =:= "h.add") orelse
        (Opstr =:= "h.sub") orelse
        (Opstr =:= "h.mul") orelse
        (Opstr =:= "h.div") orelse
        (Opstr =:= "h.lt") orelse
        (Opstr =:= "h.le") orelse
        (Opstr =:= "h.gt") orelse
        (Opstr =:= "h.ge")) of
        true -> value;
        false -> case ((Opstr =:= "call.rt") andalso
            (is_list(Args) andalso Args =/= []) andalso
            (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
            al_truthy(xa_air_sroa_bx_rt_p(al_str(xa_air_v_op_arg1(al_car(Args)))))) of
            true -> value;
            false -> case ((Opstr =:= "call.rt") andalso
                (xa_list_len(Args) =:= 4) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
                al_truthy(xa_air_opt_fset_rt_p(al_str(xa_air_v_op_arg1(al_car(Args)))))) of
                true -> lane;
                false -> case ((Opstr =:= "h.check") orelse (Opstr =:= "h.refine")) of
                    true -> alias;
                    false -> case ((Opstr =:= "l.load") andalso
                        (xa_list_len(Args) =:= 3) andalso
                        (xa_air_sroa_imm_type(al_nth(0, Args)) =:= "f64") andalso
                        (xa_air_sroa_imm_int(al_nth(2, Args)) =:= 3)) of
                        true -> load;
                        false -> nil
                    end
                end
            end
        end
    end.

%% True when an instruction's single result is a proven `f64`: by its facts, by its defining operation, or as an
%% `h.const` of a datum that the module data kinds `dk` (label -> kind, or nil) declare `f64`.
xa_air_sroa_bx_def_f64_p(Ins, Opstr, Args, Dk) ->
    case xa_air_opt_h_facts_satisfy_p(xa_air_inst_facts(Ins), "f64") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case begin
                Pf = xa_air_opt_h_def_proven_fact(Opstr, Args),
                case (not (Pf =:= nil orelse Pf =:= [])) of
                    true ->
                        xa_air_opt_h_fact_satisfy_p(Pf, "f64");
                    false -> nil
                end
            end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    ((Opstr =:= "h.const") andalso
                        is_map(Dk) andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        (xa_air_v_op_tag(al_car(Args)) =:= 'imm-data') andalso
                        (maps:get(al_str(xa_air_v_op_arg1(al_car(Args))), Dk, nil) =:= "f64"))
            end
    end.

%% True for an op that opens or closes a catch or arena region (the pass leaves such functions alone: values live into a
%% handler or across an arena exit keep the representation the region lowering expects).
xa_air_sroa_bx_region_op_p(Opstr) ->
    ((Opstr =:= "h.catch.enter") orelse
        (Opstr =:= "h.catch.exit") orelse
        (Opstr =:= "h.arena.enter") orelse
        (Opstr =:= "h.arena.exit")).

%% Adds the parameters whose facts prove `f64` to the set `fs`.
xa_air_sroa_bx_param_f64s(Ps, Fs) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Fs;
        false -> case (al_pairp(al_cdr(al_car(Ps))) andalso
            al_pairp(al_cdr(al_cdr(al_car(Ps)))) andalso
            al_truthy(xa_air_opt_h_facts_satisfy_p(al_nth(2, al_car(Ps)), "f64"))) of
            true -> xa_air_sroa_bx_param_f64s(al_cdr(Ps), al_put(Fs, al_nth(0, al_car(Ps)), true));
            false -> xa_air_sroa_bx_param_f64s(al_cdr(Ps), Fs)
        end
    end.

%% Adds every parameter of `ps` (a non-entry block's: H-to-L keeps an `f64` join or loop parameter unboxed, while a
%% boxed function argument is reloaded) to the raw-available set `ra`.
xa_air_sroa_bx_param_names(Ps, Ra) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Ra;
        false -> xa_air_sroa_bx_param_names(al_cdr(Ps), al_put(Ra, al_nth(0, al_car(Ps)), true))
    end.

%% True when an instruction's result is a value whose raw payload H-to-L keeps in a register wherever it is used: an
%% `h.const`, an `h.f64.box`, or a proven `f64` result of an `f64` arithmetic or `f64` / `f32` vector read routine
%% (the box producers H-to-L may elide).
xa_air_sroa_bx_raw_def_p(Opstr, Args, F64P) ->
    case (Opstr =:= "h.const") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Opstr =:= "h.f64.box") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case al_truthy(F64P) of
                        true ->
                            case (Opstr =:= "call.rt") of
                                true ->
                                    case (is_list(Args) andalso Args =/= []) of
                                        true ->
                                            case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') of
                                                true ->
                                                    begin
                                                        Rtn = al_str(xa_air_v_op_arg1(al_car(Args))),
                                                        case string_eq_at(Rtn, 0, "rt_b_f64") of
                                                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                            _ ->
                                                                string_eq_at(Rtn, 0, "rt_b_f32_vec")
                                                        end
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
    end.

%% Scan over one block's instructions: `h.f64.box` operands `bx` (box -> raw operand), `h.f64.unbox` operands `ub`, alias
%% sources `al` (`h.check` / `h.refine` result -> operand), proven `f64` results `fs`, whether a region op occurs, and
%% the raw-available results `ra`. Returns `(bx ub al fs region ra)`.
xa_air_sroa_bx_scan_insts(Insts, I, N, Dk, St) ->
    case (I >= N) of
        true -> St;
        false ->
            Ins = al_at(Insts, I),
            D0 = xa_air_sroa_dst1(Ins),
            Opstr = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            A0 = case (is_list(Args) andalso Args =/= []) of
                true -> xa_air_sroa_vname(al_car(Args));
                false -> nil
            end,
            A1 = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                true -> xa_air_sroa_vname(al_nth(1, Args));
                false -> nil
            end,
            One = ((not (A0 =:= nil orelse A0 =:= [])) andalso al_null(al_cdr(Args))),
            Rg = case al_nth(4, St) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_sroa_bx_region_op_p(Opstr)
            end,
            F64P = case (not (D0 =:= nil orelse D0 =:= [])) of
                true ->
                    xa_air_sroa_bx_def_f64_p(Ins, Opstr, Args, Dk);
                false -> nil
            end,
            xa_air_sroa_bx_scan_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Dk,
                case (D0 =:= nil orelse D0 =:= []) of
                    true -> [al_nth(0, St), al_nth(1, St), al_nth(2, St), al_nth(3, St), Rg, al_nth(5, St)];
                    false ->
                        [
                            case (al_truthy(One) andalso (Opstr =:= "h.f64.box")) of
                                true -> al_put(al_nth(0, St), D0, A0);
                                false -> al_nth(0, St)
                            end,
                            case (al_truthy(One) andalso (Opstr =:= "h.f64.unbox")) of
                                true -> al_put(al_nth(1, St), D0, A0);
                                false -> al_nth(1, St)
                            end,
                            case ((Opstr =:= "h.refine") andalso (not (A0 =:= nil orelse A0 =:= []))) of
                                true -> al_put(al_nth(2, St), D0, A0);
                                false -> case ((Opstr =:= "h.check") andalso (not (A1 =:= nil orelse A1 =:= []))) of
                                    true -> al_put(al_nth(2, St), D0, A1);
                                    false -> al_nth(2, St)
                                end
                            end,
                            case al_truthy(F64P) of
                                true -> al_put(al_nth(3, St), D0, true);
                                false -> al_nth(3, St)
                            end,
                            Rg,
                            case al_truthy(xa_air_sroa_bx_raw_def_p(Opstr, Args, F64P)) of
                                true -> al_put(al_nth(5, St), D0, true);
                                false -> al_nth(5, St)
                            end
                        ]
                end
            )
    end.

%% Scan over all blocks (a handler block counts as a region). Returns `(bx ub al fs region bps ra)`, `bps` mapping each
%% block name to its parameter list.
xa_air_sroa_bx_scan(Blocks, B, Nb, Dk, St, Bps) ->
    case (B >= Nb) of
        true -> [al_nth(0, St), al_nth(1, St), al_nth(2, St), al_nth(3, St), al_nth(4, St), Bps, al_nth(5, St)];
        false ->
            Blk = al_at(Blocks, B),
            Ps = xa_air_blk_params(Blk),
            Insts = xa_air_blk_insts(Blk),
            St1 = [
                al_nth(0, St),
                al_nth(1, St),
                al_nth(2, St),
                xa_air_sroa_bx_param_f64s(Ps, al_nth(3, St)),
                case al_nth(4, St) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")
                end,
                case (B =:= 0) of
                    true -> al_nth(5, St);
                    false -> xa_air_sroa_bx_param_names(Ps, al_nth(5, St))
                end
            ],
            xa_air_sroa_bx_scan(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Dk,
                xa_air_sroa_bx_scan_insts(Insts, 0, al_len(Insts), Dk, St1),
                al_put(Bps, xa_air_blk_name(Blk), Ps)
            )
    end.

%% Marks every variable of `ops` (block-reference arguments included) in the set `bad`.
xa_air_sroa_bx_bad_ops(Ops, Bad) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Bad;
        false ->
            Op = al_car(Ops),
            Tag = case (is_list(Op) andalso Op =/= []) of
                true -> al_car(Op);
                false -> nil
            end,
            case (Tag =:= var) of
                true -> xa_air_sroa_bx_bad_ops(al_cdr(Ops), al_put(Bad, al_nth(1, Op), true));
                false -> case (Tag =:= 'blk-ref') of
                    true -> xa_air_sroa_bx_bad_ops(xa_append_fast(al_nth(2, Op), al_cdr(Ops)), Bad);
                    false -> case (Tag =:= 'sw-arm') of
                        true -> xa_air_sroa_bx_bad_ops(al_cons(al_nth(2, Op), al_cdr(Ops)), Bad);
                        false -> xa_air_sroa_bx_bad_ops(al_cdr(Ops), Bad)
                    end
                end
            end
    end.

%% Adds `n` to the dependents of `m` in `deps` (`n` stays value-only only while `m` does).
xa_air_sroa_bx_dep(Deps, M, N) ->
    al_put(Deps, M, al_cons(N, maps:get(M, Deps, nil))).

%% True when `facts` pin the identity of their value (`unique` or `young`): the verifier requires every edge into such a
%% parameter to pass a matching value, so neither the value nor what flows into it may be replaced.
xa_air_sroa_bx_pinned_p(Facts) ->
    case xa_air_v_has_fact_p(Facts, "unique") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_v_has_fact_p(Facts, "young")
    end.

%% Marks the parameters of `ps` with pinned facts in the set `bad`.
xa_air_sroa_bx_pinned_params(Ps, Bad) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Bad;
        false -> case (al_pairp(al_cdr(al_car(Ps))) andalso
            al_pairp(al_cdr(al_cdr(al_car(Ps)))) andalso
            al_truthy(xa_air_sroa_bx_pinned_p(al_nth(2, al_car(Ps))))) of
            true -> xa_air_sroa_bx_pinned_params(al_cdr(Ps), al_put(Bad, al_nth(0, al_car(Ps)), true));
            false -> xa_air_sroa_bx_pinned_params(al_cdr(Ps), Bad)
        end
    end.

%% Use scan over one block's instructions. `st` is `(bad . deps)`: `bad` holds the names some use may observe by
%% identity (and results with pinned facts), `deps` maps a name to the names that depend on it (alias sources on their
%% results).
xa_air_sroa_bx_use_insts(Insts, I, N, St) ->
    case (I >= N) of
        true -> St;
        false ->
            Ins = al_at(Insts, I),
            Opstr = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Cls = xa_air_sroa_bx_use_class(Opstr, Args),
            D0 = xa_air_sroa_dst1(Ins),
            W = case (not (Cls =:= alias)) of
                true -> nil;
                false -> case (Opstr =:= "h.refine") of
                    true -> xa_air_sroa_vname(al_car(Args));
                    false -> xa_air_sroa_vname(al_nth(1, Args))
                end
            end,
            St1 = case ((Cls =:= value) orelse (Cls =:= load)) of
                true -> St;
                false -> case (Cls =:= lane) of
                    true -> al_cons(xa_air_sroa_bx_bad_ops([al_nth(1, Args), al_nth(2, Args)], al_car(St)), al_cdr(St));
                    false -> case ((Cls =:= alias) andalso
                        (not (D0 =:= nil orelse D0 =:= [])) andalso
                        (not (W =:= nil orelse W =:= []))) of
                        true -> al_cons(al_car(St), xa_air_sroa_bx_dep(al_cdr(St), D0, W));
                        false -> al_cons(xa_air_sroa_bx_bad_ops(Args, al_car(St)), al_cdr(St))
                    end
                end
            end,
            xa_air_sroa_bx_use_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                    al_truthy(xa_air_sroa_bx_pinned_p(xa_air_inst_facts(Ins)))) of
                    true -> al_cons(al_put(al_car(St1), D0, true), al_cdr(St1));
                    false -> St1
                end
            )
    end.

%% One edge's arguments against its target's parameters `ps`: a variable argument depends on its parameter, and one
%% without a parameter is marked in `bad`.
xa_air_sroa_bx_use_edge(Args, Ps, St) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> St;
        false ->
            An = xa_air_sroa_vname(al_car(Args)),
            Rest = case (is_list(Ps) andalso Ps =/= []) of
                true -> al_cdr(Ps);
                false -> nil
            end,
            case (An =:= nil orelse An =:= []) of
                true -> xa_air_sroa_bx_use_edge(al_cdr(Args), Rest, St);
                false -> case (not (is_list(Ps) andalso Ps =/= [])) of
                    true -> xa_air_sroa_bx_use_edge(al_cdr(Args), nil, al_cons(al_put(al_car(St), An, true), al_cdr(St)));
                    false -> xa_air_sroa_bx_use_edge(
                        al_cdr(Args),
                        Rest,
                        al_cons(al_car(St), xa_air_sroa_bx_dep(al_cdr(St), al_nth(0, al_car(Ps)), An))
                    )
                end
            end
    end.

%% Use scan over a terminator's operands: edge arguments depend on the target parameters (`bps`), every other variable
%% operand (a `ret` or tail-call value, a branch condition) is marked in `bad`.
xa_air_sroa_bx_use_term(Ops, Bps, St) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> St;
        false ->
            Op = al_car(Ops),
            Tag = case (is_list(Op) andalso Op =/= []) of
                true -> al_car(Op);
                false -> nil
            end,
            case (Tag =:= var) of
                true -> xa_air_sroa_bx_use_term(
                    al_cdr(Ops),
                    Bps,
                    al_cons(al_put(al_car(St), al_nth(1, Op), true), al_cdr(St))
                );
                false -> case (Tag =:= 'blk-ref') of
                    true -> xa_air_sroa_bx_use_term(
                        al_cdr(Ops),
                        Bps,
                        xa_air_sroa_bx_use_edge(al_nth(2, Op), maps:get(al_nth(1, Op), Bps, nil), St)
                    );
                    false -> case (Tag =:= 'sw-arm') of
                        true -> xa_air_sroa_bx_use_term(al_cons(al_nth(2, Op), al_cdr(Ops)), Bps, St);
                        false -> xa_air_sroa_bx_use_term(al_cdr(Ops), Bps, St)
                    end
                end
            end
    end.

%% Use scan over all blocks (parameters with pinned facts are bad). Returns `(bad . deps)`.
xa_air_sroa_bx_uses(Blocks, B, Nb, Bps, St) ->
    case (B >= Nb) of
        true -> St;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            St0 = al_cons(xa_air_sroa_bx_pinned_params(xa_air_blk_params(Blk), al_car(St)), al_cdr(St)),
            St1 = xa_air_sroa_bx_use_insts(Insts, 0, al_len(Insts), St0),
            Term = xa_air_blk_term(Blk),
            xa_air_sroa_bx_uses(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Bps,
                case (Term =:= nil orelse Term =:= []) of
                    true -> St1;
                    false -> xa_air_sroa_bx_use_term(xa_air_term_args(Term), Bps, St1)
                end
            )
    end.

%% Closes `bad` under the dependencies: every dependent of a bad name is bad. `work` queues bad names whose dependents
%% are still to visit and `ns` holds the dependents of the name being visited. Linear in the dependency edges.
xa_air_sroa_bx_close(Work, Ns, Bad, Deps) ->
    case (is_list(Ns) andalso Ns =/= []) of
        true -> case maps:is_key(al_car(Ns), Bad) of
            true -> xa_air_sroa_bx_close(Work, al_cdr(Ns), Bad, Deps);
            false -> xa_air_sroa_bx_close(al_cons(al_car(Ns), Work), al_cdr(Ns), al_put(Bad, al_car(Ns), true), Deps)
        end;
        false -> case (Work =:= nil orelse Work =:= []) of
            true -> Bad;
            false -> xa_air_sroa_bx_close(al_cdr(Work), maps:get(al_car(Work), Deps, nil), Bad, Deps)
        end
    end.

%% The names among `ks` that `bad` holds (the seeds of the closure).
xa_air_sroa_bx_seeds(Ks, Bad, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> case maps:is_key(al_car(Ks), Bad) of
            true -> xa_air_sroa_bx_seeds(al_cdr(Ks), Bad, al_cons(al_car(Ks), Acc));
            false -> xa_air_sroa_bx_seeds(al_cdr(Ks), Bad, Acc)
        end
    end.

%% Source of `w` through `h.check` / `h.refine` aliases (bounded walk).
% -spec xa_air_sroa_bx_root(any(), any(), integer()) -> any().
xa_air_sroa_bx_root(W, Al, Fuel) ->
    S = maps:get(W, Al, nil),
    case ((S =:= nil orelse S =:= []) orelse (Fuel =< 0)) of
        true -> W;
        false -> xa_air_sroa_bx_root(S, Al, al_wrap((Fuel - 1)))
    end.

%% True when `w` (or the source it aliases) is a proven `f64`.
xa_air_sroa_bx_proven_p(W, Ctx) ->
    ((not (W =:= nil orelse W =:= [])) andalso
        (maps:is_key(W, al_nth(3, Ctx)) orelse
            maps:is_key(xa_air_sroa_bx_root(W, al_nth(2, Ctx), 16), al_nth(3, Ctx)))).

%% True when the source of `w` is raw-available (`ra`, ctx index 6): reading it in any block costs no reload.
xa_air_sroa_bx_raw_p(W, Ctx) ->
    ((not (W =:= nil orelse W =:= [])) andalso
        maps:is_key(xa_air_sroa_bx_root(W, al_nth(2, Ctx), 16), al_nth(6, Ctx))).

%% Forwarding target of an unbox of `b`: `(raw . x)` when `b` resolves through aliases to a box of a raw value `x` that is
%% not itself an unbox result, `(op . w)` when that chain of boxes of unboxes ends at a value `w` the unbox can read
%% instead, or nil when `b` is no box. `hit` says a box was already passed.
% -spec xa_air_sroa_bx_chase(any(), any(), any(), integer()) -> any().
xa_air_sroa_bx_chase(B, Ctx, Hit, Fuel) ->
    X = maps:get(xa_air_sroa_bx_root(B, al_nth(2, Ctx), 16), al_nth(0, Ctx), nil),
    case (X =:= nil orelse X =:= []) of
        true -> case al_truthy(Hit) of
            true -> al_cons(op, B);
            false -> nil
        end;
        false -> case ((Fuel =< 0) orelse (not maps:is_key(X, al_nth(1, Ctx)))) of
            true -> al_cons(raw, X);
            false -> xa_air_sroa_bx_chase(maps:get(X, al_nth(1, Ctx), nil), Ctx, true, al_wrap((Fuel - 1)))
        end
    end.

%% Plans the unboxes `us`: one whose box chain ends at a raw value is replaced by that value (`subst`), one whose chain
%% ends at a raw-available boxed value reads that value instead (`uop`, unbox -> new operand name). Returns
%% `(subst . uop)`.
xa_air_sroa_bx_plan_ub(Us, Ctx, Subst, Uop) ->
    case (Us =:= nil orelse Us =:= []) of
        true -> al_cons(Subst, Uop);
        false ->
            F = xa_air_sroa_bx_chase(maps:get(al_car(Us), al_nth(1, Ctx), nil), Ctx, nil, 16),
            xa_air_sroa_bx_plan_ub(
                al_cdr(Us),
                Ctx,
                case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= raw)) of
                    true -> al_put(Subst, al_car(Us), [var, al_cdr(F)]);
                    false -> Subst
                end,
                case ((is_list(F) andalso F =/= []) andalso
                    (al_car(F) =:= op) andalso
                    al_truthy(xa_air_sroa_bx_raw_p(al_cdr(F), Ctx))) of
                    true -> al_put(Uop, al_car(Us), al_cdr(F));
                    false -> Uop
                end
            )
    end.

%% Replaces each value-only box of `bs` that re-boxes the unbox of a proven, raw-available `f64` value by that value.
xa_air_sroa_bx_plan_bx(Bs, Ctx, Bad, Subst) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Subst;
        false ->
            W = maps:get(maps:get(al_car(Bs), al_nth(0, Ctx), nil), al_nth(1, Ctx), nil),
            xa_air_sroa_bx_plan_bx(
                al_cdr(Bs),
                Ctx,
                Bad,
                case ((not (W =:= nil orelse W =:= [])) andalso
                    (not maps:is_key(al_car(Bs), Bad)) andalso
                    al_truthy(xa_air_sroa_bx_proven_p(W, Ctx)) andalso
                    al_truthy(xa_air_sroa_bx_raw_p(W, Ctx))) of
                    true -> al_put(Subst, al_car(Bs), [var, W]);
                    false -> Subst
                end
            )
    end.

%% Maps every name of `path` to the operand `op` in `out`.
xa_air_sroa_bx_flat_put(Path, Op, Out) ->
    case (Path =:= nil orelse Path =:= []) of
        true -> Out;
        false -> xa_air_sroa_bx_flat_put(al_cdr(Path), Op, al_put(Out, al_car(Path), Op))
    end.

%% Follows the substitution chain from name `k` (`path` holds the names walked) to its first operand that is not
%% substituted, or to a name `out` already resolved, and maps the whole path there (`fuel` bounds the walk).
% -spec xa_air_sroa_bx_flat_one(any(), any(), any(), any(), integer()) -> any().
xa_air_sroa_bx_flat_one(K, Subst, Out, Path, Fuel) ->
    Op = maps:get(K, Subst, nil),
    Nm = xa_air_sroa_vname(Op),
    case maps:is_key(K, Out) of
        true -> xa_air_sroa_bx_flat_put(Path, maps:get(K, Out, nil), Out);
        false -> case ((Nm =:= nil orelse Nm =:= []) orelse (not maps:is_key(Nm, Subst)) orelse (Fuel =< 0)) of
            true -> xa_air_sroa_bx_flat_put(al_cons(K, Path), Op, Out);
            false -> xa_air_sroa_bx_flat_one(Nm, Subst, Out, al_cons(K, Path), al_wrap((Fuel - 1)))
        end
    end.

%% `subst` with every chain resolved to its final operand (SSA keeps the chains acyclic), so each rewrite and use count
%% reads one step however long a chain of re-boxes is. Linear in the substituted names.
xa_air_sroa_bx_flatten(Ks, Subst, Out) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Out;
        false ->
            xa_air_sroa_bx_flatten(
                al_cdr(Ks),
                Subst,
                xa_air_sroa_bx_flat_one(al_car(Ks), Subst, Out, nil, al_len(Subst))
            )
    end.

%% Collects base variable names of `f64` payload loads (`l.load (type f64) base (i 3)`) in `insts` from `i`.
xa_air_sroa_bx_loads_insts(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            Args = xa_air_inst_args(Ins),
            Bn = case (xa_air_sroa_bx_use_class(al_str(xa_air_inst_op(Ins)), Args) =:= load) of
                true -> xa_air_sroa_vname(al_nth(1, Args));
                false -> nil
            end,
            xa_air_sroa_bx_loads_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case (Bn =:= nil orelse Bn =:= []) of
                    true -> Acc;
                    false -> al_cons(Bn, Acc)
                end
            )
    end.

%% Collects base variable names of all `f64` payload loads across `blocks` from `b` to `nb`.
xa_air_sroa_bx_loads(Blocks, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_sroa_bx_loads(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_sroa_bx_loads_insts(Insts, 0, al_len(Insts), Acc)
            )
    end.

%% True when verifier kind/tag facts `(kf, tf)` permit an 8-byte `f64` payload load at tagged offset 3 on a `val` base,
%% matching `xa-air-v-offset-window` and `xa-air-v-check-const-offset`.
xa_air_sroa_bx_win_ok_p(Kf, Tf) ->
    case (Kf =:= nil orelse Kf =:= []) of
        true -> true;
        false ->
            Ki = xa_air_kind_info(al_cdr(Kf)),
            case (Ki =:= nil orelse Ki =:= []) of
                true -> true;
                false ->
                    Tg = case (Tf =:= nil orelse Tf =:= []) of
                        true -> nil;
                        false -> al_cdr(Tf)
                    end,
                    (((not is_number(Tg)) orelse (Tg == al_nth(1, Ki))) andalso
                        (al_nth(2, Ki) =< 3) andalso
                        ((not al_null(al_nth(4, Ki))) orelse (11 =< al_wrap((al_nth(3, Ki) + 8)))))
            end
    end.

%% Walks `cur`'s `h.refine` chain under flattened substitution `subst` (up to 64 steps, cycle-guarded), matching
%% `xa-air-v-chain-get-fact-loop` for both `"kind"` (`kf`) and `"tag"` (`tf`), and recording every substituted box name
%% crossed in `crossed` (deepest first). Returns `(kf tf crossed)`.
xa_air_sroa_bx_walk(Cur, Vt, Blocks, Subst, Kf, Tf, Crossed, Vis, Steps) ->
    case ((Cur =:= nil orelse Cur =:= []) orelse (Steps >= 64) orelse al_truthy(xa_sb_has_p(Cur, Vis))) of
        true -> [Kf, Tf, Crossed];
        false ->
            Vf = xa_air_v_val_facts(Cur, Vt),
            Kf1 = case (Kf =:= nil orelse Kf =:= []) of
                true -> xa_air_v_get_fact(Vf, "kind");
                false -> Kf
            end,
            Tf1 = case (Tf =:= nil orelse Tf =:= []) of
                true -> xa_air_v_get_fact(Vf, "tag");
                false -> Tf
            end,
            case ((not (Kf1 =:= nil orelse Kf1 =:= [])) andalso (not (Tf1 =:= nil orelse Tf1 =:= []))) of
                true -> [Kf1, Tf1, Crossed];
                false ->
                    Ri = xa_air_v_refine_info(Cur, Vt, Blocks),
                    case (Ri =:= nil orelse Ri =:= []) of
                        true ->
                            Ve = case (Kf1 =:= nil orelse Kf1 =:= []) of
                                true -> xa_air_v_val_entry(Cur, Vt);
                                false -> nil
                            end,
                            [
                                case ((not (Ve =:= nil orelse Ve =:= [])) andalso (al_str(al_nth(5, Ve)) =:= "h.f64.box")) of
                                    true -> al_cons(true, "f64");
                                    false -> Kf1
                                end,
                                Tf1,
                                Crossed
                            ];
                        false ->
                            Rf = al_cdr(Ri),
                            Rfs = case (Rf =:= nil orelse Rf =:= []) of
                                true -> nil;
                                false -> [Rf]
                            end,
                            Kf2 = case ((Kf1 =:= nil orelse Kf1 =:= []) andalso (not (Rfs =:= nil orelse Rfs =:= []))) of
                                true -> xa_air_v_get_fact(Rfs, "kind");
                                false -> Kf1
                            end,
                            Tf2 = case ((Tf1 =:= nil orelse Tf1 =:= []) andalso (not (Rfs =:= nil orelse Rfs =:= []))) of
                                true -> xa_air_v_get_fact(Rfs, "tag");
                                false -> Tf1
                            end,
                            case ((not (Kf2 =:= nil orelse Kf2 =:= [])) andalso (not (Tf2 =:= nil orelse Tf2 =:= []))) of
                                true -> [Kf2, Tf2, Crossed];
                                false ->
                                    P = al_car(Ri),
                                    Hit = ((not (P =:= nil orelse P =:= [])) andalso maps:is_key(P, Subst)),
                                    Nxt = case al_truthy(Hit) of
                                        true -> xa_air_sroa_vname(maps:get(P, Subst, nil));
                                        false -> P
                                    end,
                                    Cr1 = case al_truthy(Hit) of
                                        true -> al_cons(P, Crossed);
                                        false -> Crossed
                                    end,
                                    xa_air_sroa_bx_walk(
                                        Nxt,
                                        Vt,
                                        Blocks,
                                        Subst,
                                        Kf2,
                                        Tf2,
                                        Cr1,
                                        xa_sb_put(Cur, true, Vis),
                                        al_wrap((Steps + 1))
                                    )
                            end
                    end
            end
    end.

%% Checks every payload load base in `lds` under flattened `subst`; drops the deepest crossed box from `subst0` for each
%% load whose rewritten offset window fails. Returns `(subst0 . changed-p)`.
xa_air_sroa_bx_check_loads(Lds, Vt, Blocks, Subst, Subst0, Chg) ->
    case (Lds =:= nil orelse Lds =:= []) of
        true -> al_cons(Subst0, Chg);
        false ->
            Bn = al_car(Lds),
            Hit = maps:is_key(Bn, Subst),
            Cur = case al_truthy(Hit) of
                true -> xa_air_sroa_vname(maps:get(Bn, Subst, nil));
                false -> Bn
            end,
            Cr0 = case al_truthy(Hit) of
                true -> [Bn];
                false -> nil
            end,
            Res = xa_air_sroa_bx_walk(Cur, Vt, Blocks, Subst, nil, nil, Cr0, #{}, 0),
            Cr = al_nth(2, Res),
            case ((is_list(Cr) andalso Cr =/= []) andalso
                (not al_truthy(xa_air_sroa_bx_win_ok_p(al_nth(0, Res), al_nth(1, Res))))) of
                true -> xa_air_sroa_bx_check_loads(al_cdr(Lds), Vt, Blocks, Subst, maps:remove(al_car(Cr), Subst0), true);
                false -> xa_air_sroa_bx_check_loads(al_cdr(Lds), Vt, Blocks, Subst, Subst0, Chg)
            end
    end.

%% Iteratively flattens `subst0` and drops any box forwarding whose rewritten payload-load offset window breaks
%% `xa-air-v-check-const-offset`, until every payload load verifies or no offending box substitution remains.
xa_air_sroa_bx_prune_loop(Lds, Vt, Blocks, Subst0) ->
    Subst = xa_air_sroa_bx_flatten(maps:keys(Subst0), Subst0, #{}),
    Chk = xa_air_sroa_bx_check_loads(Lds, Vt, Blocks, Subst, Subst0, nil),
    case al_truthy(al_cdr(Chk)) of
        true -> xa_air_sroa_bx_prune_loop(Lds, Vt, Blocks, al_car(Chk));
        false -> Subst
    end.

%% Flattens `subst0` and prunes box forwardings that would violate a payload load's verifier offset window (including
%% through `h.refine` chains). Functions without `f64` payload loads skip the walk and return the flattened plan directly.
xa_air_sroa_bx_prune_loads(Blocks, Nb, Vt, Subst0) ->
    case ((al_len(Subst0) =:= 0) orelse (not is_map(Vt))) of
        true -> xa_air_sroa_bx_flatten(maps:keys(Subst0), Subst0, #{});
        false ->
            Lds = xa_air_sroa_bx_loads(Blocks, 0, Nb, nil),
            case (Lds =:= nil orelse Lds =:= []) of
                true -> xa_air_sroa_bx_flatten(maps:keys(Subst0), Subst0, #{});
                false -> xa_air_sroa_bx_prune_loop(Lds, Vt, Blocks, Subst0)
            end
    end.

%% Remaining use count of `nm` in `cnt` (0 when absent).
xa_air_sroa_bx_nuse(Nm, Cnt) ->
    C = maps:get(Nm, Cnt, nil),
    case (C =:= nil orelse C =:= []) of
        true -> 0;
        false -> C
    end.

%% Adds one use to `cnt` for the substituted name of each variable of `ops` (block-reference arguments included).
xa_air_sroa_bx_count_ops(Ops, Subst, Cnt) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Cnt;
        false ->
            Op = al_car(Ops),
            Tag = case (is_list(Op) andalso Op =/= []) of
                true -> al_car(Op);
                false -> nil
            end,
            case (Tag =:= var) of
                true -> Nm = xa_air_sroa_vname(xa_air_sroa_resolve(Op, Subst, 64)),
                xa_air_sroa_bx_count_ops(
                    al_cdr(Ops),
                    Subst,
                    case (Nm =:= nil orelse Nm =:= []) of
                        true -> Cnt;
                        false -> al_put(Cnt, Nm, al_wrap((xa_air_sroa_bx_nuse(Nm, Cnt) + 1)))
                    end
                );
                false -> case (Tag =:= 'blk-ref') of
                    true -> xa_air_sroa_bx_count_ops(xa_append_fast(al_nth(2, Op), al_cdr(Ops)), Subst, Cnt);
                    false -> case (Tag =:= 'sw-arm') of
                        true -> xa_air_sroa_bx_count_ops(al_cons(al_nth(2, Op), al_cdr(Ops)), Subst, Cnt);
                        false -> xa_air_sroa_bx_count_ops(al_cdr(Ops), Subst, Cnt)
                    end
                end
            end
    end.

%% Operands an instruction reads after the rewrite (before substitution): a re-targeted unbox (`uop`, ctx index 5)
%% reads its new operand.
xa_air_sroa_bx_inst_args(Ins, D0, Ctx) ->
    W = case (D0 =:= nil orelse D0 =:= []) of
        true -> nil;
        false -> maps:get(D0, al_nth(5, Ctx), nil)
    end,
    case (W =:= nil orelse W =:= []) of
        true -> xa_air_inst_args(Ins);
        false -> [[var, W]]
    end.

%% Use counts after substitution over one block's surviving instructions (`dd` holds the deleted results).
xa_air_sroa_bx_count_insts(Insts, I, N, Ctx, Subst, Dd, Cnt) ->
    case (I >= N) of
        true -> Cnt;
        false ->
            Ins = al_at(Insts, I),
            D0 = xa_air_sroa_dst1(Ins),
            xa_air_sroa_bx_count_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Ctx,
                Subst,
                Dd,
                case ((not (D0 =:= nil orelse D0 =:= [])) andalso maps:is_key(D0, Dd)) of
                    true -> Cnt;
                    false -> xa_air_sroa_bx_count_ops(xa_air_sroa_bx_inst_args(Ins, D0, Ctx), Subst, Cnt)
                end
            )
    end.

%% Use counts after substitution over all blocks, terminators included.
xa_air_sroa_bx_count(Blocks, B, Nb, Ctx, Subst, Dd, Cnt) ->
    case (B >= Nb) of
        true -> Cnt;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            C1 = xa_air_sroa_bx_count_insts(Insts, 0, al_len(Insts), Ctx, Subst, Dd, Cnt),
            Term = xa_air_blk_term(Blk),
            xa_air_sroa_bx_count(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Ctx,
                Subst,
                Dd,
                case (Term =:= nil orelse Term =:= []) of
                    true -> C1;
                    false -> xa_air_sroa_bx_count_ops(xa_air_term_args(Term), Subst, C1)
                end
            )
    end.

%% Substituted operand name of a box or unbox `nm` after the rewrite.
xa_air_sroa_bx_src(Nm, Ctx, Subst) ->
    S = case maps:is_key(Nm, al_nth(0, Ctx)) of
        true -> maps:get(Nm, al_nth(0, Ctx), nil);
        false -> case maps:is_key(Nm, al_nth(5, Ctx)) of
            true -> maps:get(Nm, al_nth(5, Ctx), nil);
            false -> maps:get(Nm, al_nth(1, Ctx), nil)
        end
    end,
    case (S =:= nil orelse S =:= []) of
        true -> nil;
        false -> xa_air_sroa_vname(xa_air_sroa_resolve([var, S], Subst, 64))
    end.

%% True when `nm` is a box, or an unbox of a proven `f64` value (it cannot trap), that is not yet deleted.
xa_air_sroa_bx_deletable_p(Nm, Ctx, Subst, Dd) ->
    case (not (Nm =:= nil orelse Nm =:= [])) of
        true ->
            case (not maps:is_key(Nm, Dd)) of
                true ->
                    case maps:is_key(Nm, al_nth(0, Ctx)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case maps:is_key(Nm, al_nth(1, Ctx)) of
                                true ->
                                    xa_air_sroa_bx_proven_p(xa_air_sroa_bx_src(Nm, Ctx, Subst), Ctx);
                                false -> nil
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% The names among `ks` that are deletable and have no uses left in `cnt`.
xa_air_sroa_bx_dead_seeds(Ks, Ctx, Subst, Dd, Cnt, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> case ((xa_air_sroa_bx_nuse(al_car(Ks), Cnt) =:= 0) andalso
            al_truthy(xa_air_sroa_bx_deletable_p(al_car(Ks), Ctx, Subst, Dd))) of
            true -> xa_air_sroa_bx_dead_seeds(al_cdr(Ks), Ctx, Subst, Dd, Cnt, al_cons(al_car(Ks), Acc));
            false -> xa_air_sroa_bx_dead_seeds(al_cdr(Ks), Ctx, Subst, Dd, Cnt, Acc)
        end
    end.

%% Deletes the dead boxes and unboxes queued in `work`, releasing one use of each operand and queueing an operand that
%% is left deletable and unused. Returns the deleted set.
xa_air_sroa_bx_dead(Work, Ctx, Subst, Dd, Cnt) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> Dd;
        false -> case maps:is_key(al_car(Work), Dd) of
            true -> xa_air_sroa_bx_dead(al_cdr(Work), Ctx, Subst, Dd, Cnt);
            false -> Nm = al_car(Work),
            Dd1 = al_put(Dd, Nm, true),
            S = xa_air_sroa_bx_src(Nm, Ctx, Subst),
            C1 = case (S =:= nil orelse S =:= []) of
                true -> 0;
                false -> al_wrap((xa_air_sroa_bx_nuse(S, Cnt) - 1))
            end,
            xa_air_sroa_bx_dead(
                case ((C1 =:= 0) andalso
                    (not (S =:= nil orelse S =:= [])) andalso
                    al_truthy(xa_air_sroa_bx_deletable_p(S, Ctx, Subst, Dd1))) of
                    true -> al_cons(S, al_cdr(Work));
                    false -> al_cdr(Work)
                end,
                Ctx,
                Subst,
                Dd1,
                case (S =:= nil orelse S =:= []) of
                    true -> Cnt;
                    false ->
                        al_put(Cnt, S, case (C1 < 0) of
                    true -> 0;
                    false -> C1
                end)
                end
            )
        end
    end.

%% The deleted set: every substituted name, then the boxes and unboxes left without uses.
xa_air_sroa_bx_dels(Blocks, Nb, Ctx, Subst) ->
    Del0 = xa_air_sroa_bx_flat_put(maps:keys(Subst), true, #{}),
    Cnt = xa_air_sroa_bx_count(Blocks, 0, Nb, Ctx, Subst, Del0, #{}),
    Ks = xa_append_fast(maps:keys(al_nth(0, Ctx)), maps:keys(al_nth(1, Ctx))),
    xa_air_sroa_bx_dead(
        xa_air_sroa_bx_dead_seeds(Ks, Ctx, Subst, Del0, Cnt, nil),
        Ctx,
        Subst,
        Del0,
        Cnt
    ).

%% Rewrites one block's instructions: deleted results are dropped, every operand is substituted under the plan `tb`
%% (`xa-air-sroa-subst-ops`), and a re-targeted unbox reads its new operand without the `k0` attribute of the old one.
xa_air_sroa_bx_rw_insts(Insts, I, N, Ctx, Tb, Dd, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Insts, I),
            D0 = xa_air_sroa_dst1(Ins),
            Re = ((not (D0 =:= nil orelse D0 =:= [])) andalso maps:is_key(D0, al_nth(5, Ctx))),
            xa_air_sroa_bx_rw_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Ctx,
                Tb,
                Dd,
                case ((not (D0 =:= nil orelse D0 =:= [])) andalso maps:is_key(D0, Dd)) of
                    true -> Acc;
                    false ->
                        al_cons(xa_air_mk_inst(
                    xa_air_inst_dsts(Ins),
                    xa_air_inst_op(Ins),
                    xa_air_sroa_subst_ops(xa_air_sroa_bx_inst_args(Ins, D0, Ctx), Tb, nil),
                    xa_air_inst_facts(Ins),
                    xa_air_inst_src(Ins),
                    case al_truthy(Re) of
                        true -> xa_air_opt_attrs_del(xa_air_inst_attrs(Ins), "k0");
                        false -> xa_air_inst_attrs(Ins)
                    end
                ), Acc)
                end
            )
    end.

%% Rewrites every block under the plan `tb`.
xa_air_sroa_bx_rw_blocks(Blocks, B, Nb, Ctx, Tb, Dd, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            Nterm = case (Term =:= nil orelse Term =:= []) of
                true -> Term;
                false ->
                    xa_air_mk_term(
                        xa_air_term_op(Term),
                        xa_air_sroa_subst_ops(xa_air_term_args(Term), Tb, nil),
                        xa_air_term_src(Term),
                        xa_air_term_attrs(Term)
                    )
            end,
            xa_air_sroa_bx_rw_blocks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Ctx,
                Tb,
                Dd,
                al_cons(xa_air_mk_blk(
                    xa_air_blk_id(Blk),
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    xa_air_sroa_bx_rw_insts(Insts, 0, al_len(Insts), Ctx, Tb, Dd, nil),
                    Nterm,
                    xa_air_blk_attrs(Blk)
                ), Acc)
            )
    end.

%% Plans and applies the forwarding to a function whose scan `sc` found boxes and no region; `ctx` is
%% `(bx ub al fs bps uop ra)`, `fs` also holding each reachable join or loop parameter every reachable edge feeds a
%% proven `f64` (xa-air-opt-edge-fed-params). Prunes any box forwarding whose rewritten `f64` payload load (including
%% through `h.refine` chains) would break `xa-air-v-check-const-offset`. Returns `fn` itself when nothing changes.
xa_air_sroa_bx_apply(Fn, Blocks, Nb, Sc) ->
    Us = xa_air_sroa_bx_uses(Blocks, 0, Nb, al_nth(5, Sc), al_cons(#{}, #{})),
    Bad = xa_air_sroa_bx_close(
        xa_air_sroa_bx_seeds(maps:keys(al_cdr(Us)), al_car(Us), nil),
        nil,
        al_car(Us),
        al_cdr(Us)
    ),
    Fs = xa_air_opt_edge_fed_params(Blocks, Nb, al_nth(5, Sc), al_nth(3, Sc)),
    Ctx0 = [al_nth(0, Sc), al_nth(1, Sc), al_nth(2, Sc), Fs, al_nth(5, Sc), #{}, al_nth(6, Sc)],
    Pu = xa_air_sroa_bx_plan_ub(maps:keys(al_nth(1, Sc)), Ctx0, #{}, #{}),
    Ctx = [al_nth(0, Sc), al_nth(1, Sc), al_nth(2, Sc), Fs, al_nth(5, Sc), al_cdr(Pu), al_nth(6, Sc)],
    Subst0 = xa_air_sroa_bx_plan_bx(maps:keys(al_nth(0, Sc)), Ctx, Bad, al_car(Pu)),
    Subst = xa_air_sroa_bx_prune_loads(Blocks, Nb, xa_air_fn_valtbl(Fn), Subst0),
    Dd = xa_air_sroa_bx_dels(Blocks, Nb, Ctx, Subst),
    case ((al_len(Dd) =:= 0) andalso (al_len(al_cdr(Pu)) =:= 0)) of
        true -> Fn;
        false ->
            xa_air_opt_rebuild_fn(
                Fn,
                xa_air_sroa_bx_rw_blocks(Blocks, 0, Nb, Ctx, [#{}, Subst, #{}, #{}, #{}, nil], Dd, nil)
            )
    end.

%% True when an instruction of `insts` from `i` is an `h.f64.box`.
xa_air_sroa_bx_has_box_insts(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case (al_str(xa_air_inst_op(al_at(Insts, I))) =:= "h.f64.box") of
            true -> true;
            false -> xa_air_sroa_bx_has_box_insts(Insts, al_wrap((I + 1)), N)
        end
    end.

%% True when a block of `blocks` from `b` holds an `h.f64.box` (the allocation-free gate in front of the scan).
xa_air_sroa_bx_has_box_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false -> case al_truthy(begin
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_sroa_bx_has_box_insts(Insts, 0, al_len(Insts))
        end) of
            true -> true;
            false -> xa_air_sroa_bx_has_box_p(Blocks, al_wrap((B + 1)), Nb)
        end
    end.

%% Raw `f64` operand an instruction triple from `i` boxes with H-to-L's own inline sequence (`l.alloc (i 16) (i 4312)`,
%% the payload stored at offset 8, `l.tag` 5, as a raw-struct field read emits it) when the pointer has no other use,
%% or nil.
% -spec xa_air_sroa_bx_raw_box_op(any(), integer(), integer(), any()) -> any().
xa_air_sroa_bx_raw_box_op(Insts, I, N, Uses) ->
    case (al_wrap((I + 2)) >= N) of
        true -> nil;
        false ->
            A = al_at(Insts, I),
            S = al_at(Insts, al_wrap((I + 1))),
            T2 = al_at(Insts, al_wrap((I + 2))),
            Aa = xa_air_inst_args(A),
            Sa = xa_air_inst_args(S),
            Ta = xa_air_inst_args(T2),
            P = xa_air_sroa_dst1(A),
            case ((not (P =:= nil orelse P =:= [])) andalso
                (al_str(xa_air_inst_op(A)) =:= "l.alloc") andalso
                (xa_air_sroa_imm_int(al_nth(0, Aa)) =:= 16) andalso
                (xa_air_sroa_imm_int(al_nth(1, Aa)) =:= 4312) andalso
                (xa_air_ipa_get_cnt(Uses, P) =:= 2) andalso
                (al_str(xa_air_inst_op(S)) =:= "l.store") andalso
                (xa_list_len(Sa) =:= 4) andalso
                (xa_air_sroa_imm_type(al_nth(0, Sa)) =:= "f64") andalso
                (xa_air_sroa_vname(al_nth(1, Sa)) =:= P) andalso
                (xa_air_sroa_imm_int(al_nth(2, Sa)) =:= 8) andalso
                (al_str(xa_air_inst_op(T2)) =:= "l.tag") andalso
                (not al_null(xa_air_sroa_dst1(T2))) andalso
                (xa_list_len(Ta) =:= 2) andalso
                (xa_air_sroa_vname(al_nth(0, Ta)) =:= P) andalso
                (xa_air_sroa_imm_int(al_nth(1, Ta)) =:= 5)) of
                true -> al_nth(3, Sa);
                false -> nil
            end
    end.

%% Instructions of one block from `i` with every inline raw box triple folded into one `h.f64.box`. Returns
%% `(insts-rev . changed)`.
% -spec xa_air_sroa_bx_canon_insts(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_sroa_bx_canon_insts(Insts, I, N, Uses, Acc, Chg) ->
    case (I >= N) of
        true -> al_cons(Acc, Chg);
        false ->
            X = xa_air_sroa_bx_raw_box_op(Insts, I, N, Uses),
            case (X =:= nil orelse X =:= []) of
                true -> xa_air_sroa_bx_canon_insts(Insts, al_wrap((I + 1)), N, Uses, al_cons(al_at(Insts, I), Acc), Chg);
                false ->
                    T2 = al_at(Insts, al_wrap((I + 2))),
                    xa_air_sroa_bx_canon_insts(
                        Insts,
                        al_wrap((I + 3)),
                        N,
                        Uses,
                        al_cons(xa_air_mk_inst(xa_air_inst_dsts(T2), "h.f64.box", [X], [["kind", "f64"]], xa_air_inst_src(T2), nil), Acc),
                        true
                    )
            end
    end.

%% Blocks from `b` with their inline raw `f64` boxes folded (`xa-air-sroa-bx-canon-insts`), or nil when none folds.
% -spec xa_air_sroa_bx_canon_blks(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_sroa_bx_canon_blks(Blocks, B, Nb, Uses, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            case al_truthy(Chg) of
                true -> xa_air_list_to_vec(lists:reverse(Acc));
                false -> nil
            end;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            R = xa_air_sroa_bx_canon_insts(Insts, 0, al_len(Insts), Uses, nil, nil),
            xa_air_sroa_bx_canon_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Uses,
                al_cons(case al_truthy(al_cdr(R)) of
                    true ->
                        xa_air_mk_blk(
                            xa_air_blk_id(Blk),
                            xa_air_blk_name(Blk),
                            xa_air_blk_params(Blk),
                            xa_air_list_to_vec(lists:reverse(al_car(R))),
                            xa_air_blk_term(Blk),
                            xa_air_blk_attrs(Blk)
                        );
                    false -> Blk
                end, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(R) end
            )
    end.

%% `fn` with the inline raw `f64` boxes of its field reads written as `h.f64.box`, so forwarding can drop them.
xa_air_sroa_bx_canon(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    R = xa_air_sroa_bx_canon_blks(Blocks, 0, Nb, xa_air_opt_count_uses_blks(Blocks, 0, Nb, #{}), nil, nil),
    case (R =:= nil orelse R =:= []) of
        true -> Fn;
        false -> xa_air_opt_rebuild_fn(Fn, R)
    end.

%% f64 box forwarding over one function, with module data kinds `dk` (label -> kind, or nil), after folding its inline
%% raw `f64` boxes into `h.f64.box` (`xa-air-sroa-bx-canon`). Returns `fn0` itself when it has no box, has a catch or
%% arena region or a handler block, or nothing changes.
xa_air_sroa_bx_fn(Fn0, Dk) ->
    Fn = xa_air_sroa_bx_canon(Fn0),
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    case (not al_truthy(xa_air_sroa_bx_has_box_p(Blocks, 0, Nb))) of
        true -> Fn0;
        false ->
            Sc = xa_air_sroa_bx_scan(Blocks, 0, Nb, Dk, [#{}, #{}, #{}, #{}, nil, #{}], #{}),
            case ((al_len(al_nth(0, Sc)) =:= 0) orelse al_truthy(al_nth(4, Sc))) of
                true -> Fn0;
                false -> xa_air_sroa_bx_apply(Fn, Blocks, Nb, Sc)
            end
    end.

%% Self-test IR fixture part 1: looping HOF called with a capturing lambda (specialized), a zero-capture
%% function (specialized), a non-`loop-opt` caller (untouched), and a wrong-arity HOF (untouched).
xa_air_ipa_st_src_a() ->
    Lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n",
    Nolo = "    (attrs (effects read write alloc move hp trap div))\n",
    ("  (func hof_loop ((f val) (n i64) (acc val)) -> (val)\n" ++ Lo ++ "    (block entry ((f val) (n i64) (acc val))\n      (jump hd f (i 0) acc))\n" ++ "    (block hd ((fp val) (i i64) (a val))\n      (attrs loop-header)\n" ++ "      (= (c b1) (l.lt i n))\n      (br c bd ex))\n" ++ "    (block bd ()\n      (= (iv val) (l.fix.word i))\n" ++ "      (= (r val) (call.rt (sym rt_b_funcall) fp a iv))\n" ++ "      (= (i1 i64) (l.add i (i 1)))\n      (jump hd fp i1 r))\n" ++ "    (block ex ()\n      (ret a)))\n" ++ "  (func hof_bad_arity ((f val) (a val)) -> (val)\n" ++ Lo ++ "    (block entry ((f val) (a val))\n      (= (r val) (call.rt (sym rt_b_funcall) f a a))\n      (ret r)))\n" ++ "  (func lam_cap ((a val) (x val)) -> (val)\n    (attrs (effects read trap))\n" ++ "    (block entry ((a val) (x val))\n      (= (s val) (l.clo.self))\n" ++ "      (= (k val) (l.load (type val) s (i 36)))\n      (= (m val) (h.fx.mul x k))\n" ++ "      (= (y val) (h.fx.add a m))\n      (ret y)))\n" ++ "  (func fn_add ((a val) (x val)) -> (val)\n    (attrs (effects trap))\n" ++ "    (block entry ((a val) (x val))\n      (= (y val) (h.fx.add a x))\n      (ret y)))\n" ++ "  (func fn_one ((a val)) -> (val)\n    (attrs (effects trap))\n" ++ "    (block entry ((a val))\n      (ret a)))\n" ++ "  (func call_hof_cap ((n i64) (k val)) -> (val)\n" ++ Lo ++ "    (block entry ((n i64) (k val))\n      (= (c val) (h.clo.new (sym lam_cap) k))\n" ++ "      (= (z val) (h.const (i 0)))\n      (tailcall (sym hof_loop) c n z)))\n" ++ "  (func call_hof_fn ((n i64)) -> (val)\n" ++ Lo ++ "    (block entry ((n i64))\n      (= (c val) (h.clo.new (sym fn_add)))\n" ++ "      (= (z val) (h.const (i 0)))\n      (= (r val) (call (sym hof_loop) c n z))\n      (ret r)))\n" ++ "  (func call_hof_noattr ((n i64)) -> (val)\n" ++ Nolo ++ "    (block entry ((n i64))\n      (= (c val) (h.clo.new (sym fn_add)))\n" ++ "      (= (z val) (h.const (i 0)))\n      (= (r val) (call (sym hof_loop) c n z))\n      (ret r)))\n" ++ "  (func call_hof_arity ((a val)) -> (val)\n" ++ Lo ++ "    (block entry ((a val))\n      (= (c val) (h.clo.new (sym fn_one)))\n" ++ "      (= (r val) (call (sym hof_bad_arity) c a))\n      (ret r)))\n").

%% Self-test IR fixture part 2: cyclic fresh-aggregate returners (raw-i64-struct and pair), a mixed-shape
%% returner (kept), a `-O2` loop consumer (0 alloc after SROA), an escaping caller (kept), and non-`loop-opt` (kept).
xa_air_ipa_st_src_b() ->
    Lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n",
    Nolo = "    (attrs (effects read write alloc move hp trap div))\n",
    ("  (func mk_pt_loop ((a i64) (b i64)) -> (val)\n" ++ Lo ++ "    (block entry ((a i64) (b i64))\n      (jump lp a b (i 2)))\n" ++ "    (block lp ((x i64) (y i64) (k i64))\n      (attrs loop-header)\n" ++ "      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n" ++ "    (block bd ()\n      (= (x1 i64) (l.add x (i 1)))\n      (= (y1 i64) (l.add y (i 2)))\n" ++ "      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y1 k1))\n" ++ "    (block dn ()\n      (= (s val) (h.const (sym __struct_pt)))\n" ++ "      (= (p ptr) (l.alloc (i 32) (i 8344)))\n      (l.store (type val) p (i 8) s)\n" ++ "      (l.store (type i64) p (i 16) x)\n      (l.store (type i64) p (i 24) y)\n" ++ "      (= (r val) (l.tag p (i 5)))\n      (ret r)))\n" ++ "  (func mk_pair_loop ((a val) (b val)) -> (val)\n" ++ Lo ++ "    (block entry ((a val) (b val))\n      (jump lp a b (i 1)))\n" ++ "    (block lp ((x val) (y val) (k i64))\n      (attrs loop-header)\n" ++ "      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n" ++ "    (block bd ()\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp y x k1))\n" ++ "    (block dn ()\n      (= (c val) (h.cons x y))\n      (ret c)))\n" ++ "  (func mk_mixed ((f b1) (a val) (b val)) -> (val)\n" ++ Lo ++ "    (block entry ((f b1) (a val) (b val))\n      (br f t1 t2))\n" ++ "    (block t1 ()\n      (= (c val) (h.cons a b))\n      (ret c))\n" ++ "    (block t2 ()\n      (= (v val) (h.vec.new a b))\n      (ret v)))\n" ++ "  (func use_pt ((a i64) (b i64)) -> (val)\n" ++ Lo ++ "    (block entry ((a i64) (b i64))\n      (= (r val) (call (sym mk_pt_loop) a b))\n" ++ "      (= (x i64) (l.load (type i64) r (i 11)))\n      (= (y i64) (l.load (type i64) r (i 19)))\n" ++ "      (= (z i64) (l.add x y))\n      (= (zv val) (l.fix.word z))\n      (ret zv)))\n" ++ "  (func use_pair ((a val) (b val)) -> (val)\n" ++ Lo ++ "    (block entry ((a val) (b val))\n      (= (r val) (call (sym mk_pair_loop) a b))\n" ++ "      (= (x val) (h.car r))\n      (ret x)))\n" ++ "  (func use_pt_esc ((a i64) (b i64)) -> (val)\n" ++ Lo ++ "    (block entry ((a i64) (b i64))\n      (= (r val) (call (sym mk_pt_loop) a b))\n      (ret r)))\n" ++ "  (func use_pt_noattr ((a i64) (b i64)) -> (val)\n" ++ Nolo ++ "    (block entry ((a i64) (b i64))\n      (= (r val) (call (sym mk_pt_loop) a b))\n" ++ "      (= (x i64) (l.load (type i64) r (i 11)))\n      (= (xv val) (l.fix.word x))\n      (ret xv)))\n" ++ "  (func use_mixed ((f b1) (a val) (b val)) -> (val)\n" ++ Lo ++ "    (block entry ((f b1) (a val) (b val))\n      (= (r val) (call (sym mk_mixed) f a b))\n      (ret r))))\n").

%% Runs the IPA self-test: checks HOF specialization, return-value SROA, gating, arity safety, `ipa-owner`,
%% mode-attr propagation (`no-loop-vec`, `acr-preempt`), `bmask` stripping, and AIR verifier, then the return-slot
%% fixtures (`xa-air-ipa-ret-selftest`). Returns nil on success or a list of failing check names.
xa_air_ipa_selftest() ->
    Pr = xa_air_parse_str(("(air-module st_ipa\n" ++ (xa_air_ipa_st_src_a() ++ xa_air_ipa_st_src_b()))),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> [("ipa-parse: " ++ al_str(al_cdr(Pr)))];
        false ->
            M0 = al_cdr(Pr),
            F1 = xa_air_ipa_spec_hof(xa_air_mod_funcs(M0), #{}),
            F2 = xa_air_ipa_ret_sroa(F1, #{}),
            F3 = xa_air_sroa_st_map(F2, nil),
            M = xa_air_mk_mod(xa_air_mod_name(M0), xa_air_mod_data(M0), F3, xa_air_mod_attrs(M0)),
            V0 = xa_air_verify_mod(M0),
            V1 = xa_air_verify_mod(M),
            H1 = xa_air_opt_licm_st_find_fn(M, "__ipa_hof_1"),
            L0 = xa_air_opt_licm_st_find_fn(M, "__ipa_lam_0"),
            R0 = xa_air_opt_licm_st_find_fn(M, "__ipa_ret_0"),
            Ma = xa_air_ipa_clone_attrs(["entry"], ["loop-opt", "no-loop-vec", "acr-preempt"], "orig_fn"),
            Bm = xa_air_ipa_drop_bmask([["bmask", 3], ["pure", true]], nil),
            xa_air_opt_licm_st_fails(
                [
                    xa_air_opt_licm_st_check((not al_null(al_car(V0))), "ipa-fixture-verify"),
                    xa_air_opt_licm_st_check((not al_null(al_car(V1))), "ipa-out-verify"),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "call_hof_cap", "h.clo.new") =:= 0),
                        "ipa-hof-cap-clo-gone"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "call_hof_fn", "h.clo.new") =:= 0),
                        "ipa-hof-fn-clo-gone"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "__ipa_hof_1", "call.rt") =:= 0),
                        "ipa-hof-spec1-direct"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "__ipa_hof_2", "call.rt") =:= 0),
                        "ipa-hof-spec2-direct"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "call_hof_noattr", "h.clo.new") =:= 1),
                        "ipa-hof-noattr-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "call_hof_arity", "h.clo.new") =:= 1),
                        "ipa-hof-wrong-arity-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        ((xa_air_sroa_st_n(M, "use_pt", "l.alloc") =:= 0) andalso
                            (xa_air_sroa_st_n(M, "__ipa_ret_0", "l.alloc") =:= 0)),
                        "ipa-ret-pt-zero-alloc"
                    ),
                    xa_air_opt_licm_st_check(
                        ((xa_air_sroa_st_n(M, "use_pair", "h.cons") =:= 0) andalso
                            (xa_air_sroa_st_n(M, "__ipa_ret_1", "h.cons") =:= 0)),
                        "ipa-ret-pair-zero-alloc"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "use_pt_esc", "l.alloc") =:= 0),
                        "ipa-ret-esc-not-rewritten"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_opt_licm_st_find_fn(M, "use_pt_noattr") =:= xa_air_opt_licm_st_find_fn(M0, "use_pt_noattr")),
                        "ipa-ret-noattr-untouched"
                    ),
                    xa_air_opt_licm_st_check(
                        al_null(xa_air_opt_licm_st_find_fn(M, "__ipa_ret_2")),
                        "ipa-ret-mixed-not-cloned"
                    ),
                    xa_air_opt_licm_st_check(
                        ((not (H1 =:= nil orelse H1 =:= [])) andalso
                            (xa_air_v_get_attr(xa_air_fn_attrs(H1), "ipa-owner") =:= al_cons(true, "hof_loop")) andalso
                            (not (L0 =:= nil orelse L0 =:= [])) andalso
                            (xa_air_v_get_attr(xa_air_fn_attrs(L0), "ipa-owner") =:= al_cons(true, "lam_cap")) andalso
                            (not (R0 =:= nil orelse R0 =:= [])) andalso
                            (xa_air_v_get_attr(xa_air_fn_attrs(R0), "ipa-owner") =:= al_cons(true, "mk_pt_loop"))),
                        "ipa-owner-attrs"
                    ),
                    xa_air_opt_licm_st_check(
                        case al_truthy(xa_air_opt_licm_tag_p(Ma, "loop-opt")) of
                            true ->
                                case al_truthy(xa_air_opt_licm_tag_p(Ma, "no-loop-vec")) of
                                    true ->
                                        case al_truthy(xa_air_opt_licm_tag_p(Ma, "acr-preempt")) of
                                            true ->
                                                ((not al_truthy(xa_air_opt_licm_tag_p(Ma, "entry"))) andalso
                                                    (xa_air_v_get_attr(Ma, "ipa-owner") =:= al_cons(true, "orig_fn")));
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        "ipa-clone-mode-attrs"
                    ),
                    xa_air_opt_licm_st_check(
                        (al_null(xa_air_v_get_attr(Bm, "bmask")) andalso (not al_null(xa_air_v_get_attr(Bm, "pure")))),
                        "ipa-drop-bmask"
                    )
                ],
                xa_air_ipa_ret_selftest()
            )
    end.

%% Blocks of `rpo` (in order) passing the cheap tests both sandbox peelings (try-split-loop / -hdr) require: non-entry,
%% `sb == nil` entry state, >= 2 non-handler preds mixing `sb` states (pred-sb-mix), <= 8 insts ending in `br`. Both
%% skip every other block, so walking only these finds the same first match without per-block name-clash scans.
xa_air_opt_l_sbpos_split_cands(Rpo, Blocks, Preds, InM, OutM, Blkidx, Info, Acc) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Rpo),
            St = maps:get(B, InM, nil),
            Ps = maps:get(B, Preds, nil),
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            Ok = ((not (B =:= 0)) andalso
                (not (St =:= nil orelse St =:= [])) andalso
                (not al_truthy(al_nth(0, St))) andalso
                (not (Ps =:= handler)) andalso
                (is_list(Ps) andalso Ps =/= []) andalso
                al_pairp(al_cdr(Ps)) andalso
                (al_len(xa_air_blk_insts(Blk)) =< 8) andalso
                (not (Term =:= nil orelse Term =:= [])) andalso
                (al_str(xa_air_term_op(Term)) =:= "br") andalso
                (not al_null(xa_air_opt_l_sbpos_pred_sb_mix(Ps, B, Blocks, OutM, Blkidx, Info, nil, nil)))),
            xa_air_opt_l_sbpos_split_cands(
                al_cdr(Rpo),
                Blocks,
                Preds,
                InM,
                OutM,
                Blkidx,
                Info,
                case al_truthy(Ok) of
                    true -> al_cons(B, Acc);
                    false -> Acc
                end
            )
    end.

%% Fast check whether any function carries `loop-opt` (avoids building whole-module maps on `-O1` modules).
xa_air_opt_par_any_loop_opt_p(Fns) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_ipa_loop_opt_p(al_car(Fns))) of
            true -> true;
            false -> xa_air_opt_par_any_loop_opt_p(al_cdr(Fns))
        end
    end.

%% Merge two `(idx . val)` lists sorted strictly ascending by fixnum `car`.
% local
xa_air_opt_par_merge_idx2(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_rev_prepend(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_rev_prepend(Acc, A);
            false -> case (al_car(al_car(A)) =< al_car(al_car(B))) of
                true -> xa_air_opt_par_merge_idx2(al_cdr(A), B, al_cons(al_car(A), Acc));
                false -> xa_air_opt_par_merge_idx2(A, al_cdr(B), al_cons(al_car(B), Acc))
            end
        end
    end.

%% Pairwise merge pass for bottom-up `idx`-ascending merge sort and k-way merge.
% local
xa_air_opt_par_pass_idx(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Runs)) of
            true -> lists:reverse(al_cons(al_car(Runs), Acc));
            false -> xa_air_opt_par_pass_idx(
                al_cdr(al_cdr(Runs)),
                al_cons(xa_air_opt_par_merge_idx2(al_car(Runs), al_car(al_cdr(Runs)), nil), Acc)
            )
        end
    end.

%% Reduce `idx`-ascending lists into one `idx`-ascending list in O(n log k).
xa_air_opt_par_merge_runs_idx(Runs) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_car(Runs);
            false -> xa_air_opt_par_merge_runs_idx(xa_air_opt_par_pass_idx(Runs, nil))
        end
    end.

%% Split list into singleton runs for bottom-up `idx`-ascending merge sort.
% local
xa_air_opt_par_singletons(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_par_singletons(al_cdr(Xs), al_cons([al_car(Xs)], Acc))
    end.

%% Stable deterministic sort of `(idx . payload)` pairs ascending by `idx`.
% local
xa_air_opt_par_isort_asc(Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> Xs;
        false -> xa_air_opt_par_merge_runs_idx(xa_air_opt_par_singletons(Xs, nil))
    end.

%% Sort each LPT bucket of `(idx . item)` pairs ascending by `idx` for O(n log k) ordered merge.
% local
xa_air_opt_par_sort_buckets(Buckets, Acc) ->
    case (Buckets =:= nil orelse Buckets =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_par_sort_buckets(
                al_cdr(Buckets),
                al_cons(xa_air_opt_par_isort_asc(al_car(Buckets)), Acc)
            )
    end.

%% Partition `(weight . (idx . item))` into up to `nchunks` heaviest-first LPT buckets via `xa-air-lpt-partition`,
%% with each bucket internally sorted ascending by `idx` for O(n log k) order restoration.
% -spec xa_air_opt_par_lpt_buckets(any(), integer()) -> any().
xa_air_opt_par_lpt_buckets(Witems, Nchunks) ->
    xa_air_opt_par_sort_buckets(xa_air_lpt_partition(Witems, Nchunks), nil).

%% Collect `(chg . idx-sorted-pairs)` results from `pmap-vec` vector `res-vec` and return `(any-chg . runs)`.
% local
% -spec xa_air_opt_par_collect_res(any(), integer(), integer(), any(), any()) -> any().
xa_air_opt_par_collect_res(ResVec, I, N, Chg, Runs) ->
    case (I >= N) of
        true -> al_cons(Chg, lists:reverse(Runs));
        false ->
            R = al_at(ResVec, I),
            Ps = al_cdr(R),
            xa_air_opt_par_collect_res(
                ResVec,
                al_wrap((I + 1)),
                N,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_car(R) end,
                case (Ps =:= nil orelse Ps =:= []) of
                    true -> Runs;
                    false -> al_cons(Ps, Runs)
                end
            )
    end.

%% Merge `pmap-vec` results `res-vec` of `(chg . idx-sorted-pairs)` into `(any-chg . all-sorted-pairs)`.
xa_air_opt_par_merge_res(ResVec) ->
    C = xa_air_opt_par_collect_res(ResVec, 0, al_len(ResVec), nil, nil),
    al_cons(al_car(C), xa_air_opt_par_merge_runs_idx(al_cdr(C))).

%% Strip `(idx . fn)` indices from a full `0..n-1` sorted list to recover module function order.
xa_air_opt_par_strip_idx(Pairs, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_par_strip_idx(al_cdr(Pairs), al_cons(al_cdr(al_car(Pairs)), Acc))
    end.

%% Tag every function in `fns` as `(weight . (idx . fn))` using `xa-air-hfn-weight` and return `(witems count total-weight)`.
% -spec xa_air_opt_par_tag_all(any(), integer(), any(), integer()) -> any().
xa_air_opt_par_tag_all(Fns, Idx, Acc, Tw) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> [lists:reverse(Acc), Idx, Tw];
        false ->
            Fn = al_car(Fns),
            W = xa_air_hfn_weight(Fn),
            xa_air_opt_par_tag_all(
                al_cdr(Fns),
                al_wrap((Idx + 1)),
                al_cons([W | al_cons(Idx, Fn)], Acc),
                al_wrap((Tw + W))
            )
    end.

%% Pack buckets with shared payload `sh` into a vector of `(bucket . sh)` tasks for `pmap-vec`.
xa_air_opt_par_mk_tasks(Buckets, Sh, Acc) ->
    case (Buckets =:= nil orelse Buckets =:= []) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> xa_air_opt_par_mk_tasks(al_cdr(Buckets), Sh, al_cons(al_cons(al_car(Buckets), Sh), Acc))
    end.

%% Worker inner loop running `xa-air-opt-h-fn-dk-lit` on one LPT bucket of `(idx . fn)` pairs.
% local
xa_air_opt_par_h_loop(Items, Dk, Literals, Acc, Chg) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> al_cons(Chg, lists:reverse(Acc));
        false ->
            It = al_car(Items),
            Fn = al_cdr(It),
            Nfn = xa_air_opt_h_fn_dk_lit(Fn, Dk, Literals),
            xa_air_opt_par_h_loop(
                al_cdr(Items),
                Dk,
                Literals,
                al_cons(al_cons(al_car(It), Nfn), Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (Nfn =:= Fn)) end
            )
    end.

%% `pmap-vec` worker for per-function AIR-H optimization.
xa_air_opt_par_h_worker(Task) ->
    Sh = al_cdr(Task),
    xa_air_opt_par_h_loop(al_car(Task), al_car(Sh), al_cdr(Sh), nil, nil).

%% Deterministic LPT parallel AIR-H function optimization with configurable threshold (`min-n`, `min-w`).
% -spec xa_air_opt_par_h_fns_opts(any(), any(), any(), integer(), integer()) -> any().
xa_air_opt_par_h_fns_opts(Fns, Literals, Dk, MinN, MinW) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false ->
            Tg = xa_air_opt_par_tag_all(Fns, 0, nil, 0),
            N = al_nth(1, Tg),
            Tw = al_nth(2, Tg),
            case ((N < MinN) orelse (Tw < MinW)) of
                true -> xa_air_opt_h_fns_loop(Fns, Literals, Dk, nil);
                false ->
                    Buckets = xa_air_opt_par_lpt_buckets(al_nth(0, Tg), xa_air_choose_nchunks(N, nil)),
                    Tasks = xa_air_opt_par_mk_tasks(Buckets, al_cons(Dk, Literals), nil),
                    M = xa_air_opt_par_merge_res(pmap_vec(fun xa_air_opt_par_h_worker/1, Tasks)),
                    case al_truthy(al_car(M)) of
                        true -> xa_air_opt_par_strip_idx(al_cdr(M), nil);
                        false -> Fns
                    end
            end
    end.

%% Deterministic LPT parallel AIR-H per-function pass (sequential below 24 functions or 200 inst weight).
xa_air_opt_par_h_fns(Fns, Literals, Dk) ->
    xa_air_opt_par_h_fns_opts(Fns, Literals, Dk, 24, 200).

%% Worker inner loop running `xa-air-opt-l-fn` on one LPT bucket of `(idx . fn)` pairs.
% local
xa_air_opt_par_l_loop(Items, Acc, Chg) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> al_cons(Chg, lists:reverse(Acc));
        false ->
            It = al_car(Items),
            Fn = al_cdr(It),
            Nfn = xa_air_opt_l_fn(Fn),
            xa_air_opt_par_l_loop(
                al_cdr(Items),
                al_cons(al_cons(al_car(It), Nfn), Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (Nfn =:= Fn)) end
            )
    end.

%% `pmap-vec` worker for per-function AIR-L optimization (zero shared IPC payload).
xa_air_opt_par_l_worker(Bucket) ->
    xa_air_opt_par_l_loop(Bucket, nil, nil).

%% Deterministic LPT parallel AIR-L function optimization with configurable threshold (`min-n`, `min-w`).
% -spec xa_air_opt_par_l_fns_opts(any(), integer(), integer()) -> any().
xa_air_opt_par_l_fns_opts(Fns, MinN, MinW) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false ->
            Tg = xa_air_opt_par_tag_all(Fns, 0, nil, 0),
            N = al_nth(1, Tg),
            Tw = al_nth(2, Tg),
            case ((N < MinN) orelse (Tw < MinW)) of
                true -> xa_air_opt_l_fns_loop(Fns, nil);
                false ->
                    Buckets = xa_air_opt_par_lpt_buckets(al_nth(0, Tg), xa_air_choose_nchunks(N, nil)),
                    M = xa_air_opt_par_merge_res(pmap_vec(fun xa_air_opt_par_l_worker/1, xa_air_list_to_vec(Buckets))),
                    case al_truthy(al_car(M)) of
                        true -> xa_air_opt_par_strip_idx(al_cdr(M), nil);
                        false -> Fns
                    end
            end
    end.

%% Deterministic LPT parallel AIR-L per-function pass (sequential below 24 functions or 200 inst weight).
xa_air_opt_par_l_fns(Fns) ->
    xa_air_opt_par_l_fns_opts(Fns, 24, 200).

%% Zero-alloc check whether `blocks[b..nb-1]` has any `tailcall`/`tailcall.u` into `cand-map` (excluding `self`).
% local
% -spec xa_air_opt_par_has_tc_site_p(any(), integer(), integer(), any(), any()) -> any().
xa_air_opt_par_has_tc_site_p(Blocks, B, Nb, CandMap, Self) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Term = xa_air_blk_term(al_at(Blocks, B)),
            Cn = case ((not (Term =:= nil orelse Term =:= [])) andalso
                al_truthy(begin
                    Op = al_str(xa_air_term_op(Term)),
                    ((Op =:= "tailcall") orelse (Op =:= "tailcall.u"))
                end)) of
                true -> xa_air_v_callee_name(xa_air_term_args(Term));
                false -> nil
            end,
            case (is_list(Cn) andalso (not (Cn =:= Self)) andalso maps:is_key(Cn, CandMap)) of
                true -> true;
                false -> xa_air_opt_par_has_tc_site_p(Blocks, al_wrap((B + 1)), Nb, CandMap, Self)
            end
    end.

%% Tailcall devirtualization across `fns` skipping functions with no eligible tailcall (zero alloc on misses).
% local
xa_air_opt_par_tcd_fast_loop(Fns, Orig, CandMap, Acc, Chg) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true ->
            case al_truthy(Chg) of
                true -> lists:reverse(Acc);
                false -> Orig
            end;
        false ->
            Fn = al_car(Fns),
            Blks = xa_air_fn_blocks(Fn),
            Nfn = case al_truthy(xa_air_opt_par_has_tc_site_p(Blks, 0, al_len(Blks), CandMap, xa_air_fn_name(Fn))) of
                true -> xa_air_opt_h_tc_devirt_fn(Fn, CandMap);
                false -> Fn
            end,
            xa_air_opt_par_tcd_fast_loop(
                al_cdr(Fns),
                Orig,
                CandMap,
                al_cons(Nfn, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (Nfn =:= Fn)) end
            )
    end.

%% Fast sparse tailcall-devirt driver preserving list identity when unchanged.
xa_air_opt_par_tc_devirt_fns(Fns, Orig, CandMap) ->
    xa_air_opt_par_tcd_fast_loop(Fns, Orig, CandMap, nil, nil).

%% Zero-alloc check whether `insts[i..n-1]` has any `call.clo` or `rt_b_funcall` site.
% local
% -spec xa_air_opt_par_has_kclo_insts_p(any(), integer(), integer()) -> any().
xa_air_opt_par_has_kclo_insts_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_inst_op(Ins),
            case ((Op =:= "call.clo") orelse
                ((Op =:= "call.rt") andalso (xa_air_v_callee_name(xa_air_inst_args(Ins)) =:= "rt_b_funcall"))) of
                true -> true;
                false -> xa_air_opt_par_has_kclo_insts_p(Insts, al_wrap((I + 1)), N)
            end
    end.

%% Zero-alloc check whether `blocks[b..nb-1]` has any known-closure or guarded scalar-tail site.
% local
% -spec xa_air_opt_par_has_kclo_blks_p(any(), integer(), integer()) -> any().
xa_air_opt_par_has_kclo_blks_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            Top = case (Term =:= nil orelse Term =:= []) of
                true -> "";
                false -> xa_air_term_op(Term)
            end,
            case ((Top =:= "tailcall.clo") orelse
                (((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) andalso
                    (xa_air_term_attrs(Term) =:= [["ret-guard", "any"]])) orelse
                al_truthy(xa_air_opt_par_has_kclo_insts_p(Insts, 0, al_len(Insts)))) of
                true -> true;
                false -> xa_air_opt_par_has_kclo_blks_p(Blocks, al_wrap((B + 1)), Nb)
            end
    end.

%% Known-closure specialization across `funcs` skipping functions with no closure or guarded-tail site.
% local
xa_air_opt_par_kclo_fast_loop(Funcs, Orig, Targets, Acc, Chg) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true ->
            case al_truthy(Chg) of
                true -> lists:reverse(Acc);
                false -> Orig
            end;
        false ->
            Fn = al_car(Funcs),
            Blks = xa_air_fn_blocks(Fn),
            Nfn = case al_truthy(xa_air_opt_par_has_kclo_blks_p(Blks, 0, al_len(Blks))) of
                true -> xa_air_opt_h_known_clo_fn(Fn, Targets);
                false -> Fn
            end,
            xa_air_opt_par_kclo_fast_loop(
                al_cdr(Funcs),
                Orig,
                Targets,
                al_cons(Nfn, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (Nfn =:= Fn)) end
            )
    end.

%% Fast sparse known-closure driver preserving list identity when unchanged.
xa_air_opt_par_known_clo_fns(Funcs, Targets) ->
    xa_air_opt_par_kclo_fast_loop(Funcs, Funcs, Targets, nil, nil).

%% Fast-skip check whether any function has both `loop-opt` and at least one `h.clo.new` instruction.
% local
xa_air_opt_par_any_sroa_clo_p(Fns) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Fn = al_car(Fns),
            case al_truthy(xa_air_ipa_loop_opt_p(Fn)) of
                true ->
                    xa_air_ipa_blks_clo_new_p(xa_air_fn_blocks(Fn), 0, al_len(xa_air_fn_blocks(Fn)));
                false -> nil
            end
        end) of
            true -> true;
            false -> xa_air_opt_par_any_sroa_clo_p(al_cdr(Fns))
        end
    end.

%% Closure-devirtualization module driver that skips building `fn-map` when no `loop-opt` function allocates a closure.
xa_air_opt_par_sroa_clo_fns(Fns, Dk) ->
    case (not al_truthy(xa_air_opt_par_any_sroa_clo_p(Fns))) of
        true -> Fns;
        false ->
            xa_air_sroa_clo_fns_loop(
                Fns,
                Fns,
                xa_air_sroa_fn_map(Fns, #{}),
                case (Dk =:= nil orelse Dk =:= []) of
                    true -> #{};
                    false -> Dk
                end,
                nil,
                nil
            )
    end.

%% Determinism self-check entry: compare sequential vs forced-parallel AIR-H, fused H->L, and AIR-L passes.
xa_air_opt_par_det_check_str(Src) ->
    Pr = xa_air_parse_str(Src),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> ("ERR:parse:" ++ al_str(al_cdr(Pr)));
        false ->
            Hmod = al_cdr(Pr),
            Mname = xa_air_mod_name(Hmod),
            Mdata = xa_air_mod_data(Hmod),
            Mattrs = xa_air_mod_attrs(Hmod),
            Dk = xa_air_h2l_build_data_kinds(Mdata, #{}),
            Kinds = xa_air_opt_h_inline_build_data_kinds(Mdata, #{}),
            Lits = maps:get('literal-vecs', Kinds, nil),
            Hfns = xa_air_mod_funcs(Hmod),
            HsS = xa_air_print_mod(xa_air_mk_mod(Mname, Mdata, xa_air_opt_h_fns_loop(Hfns, Lits, Dk, nil), Mattrs)),
            Hp = xa_air_opt_par_h_fns_opts(Hfns, Lits, Dk, 2, 1),
            HpS = xa_air_print_mod(xa_air_mk_mod(Mname, Mdata, Hp, Mattrs)),
            HlsS = xa_air_print_mod(xa_air_mk_mod(Mname, Mdata, xa_air_opt_hl_fns_opts(Hfns, Dk, Mdata, 999999, 999999), Mattrs)),
            HlpS = xa_air_print_mod(xa_air_mk_mod(Mname, Mdata, xa_air_opt_hl_fns_opts(Hfns, Dk, Mdata, 2, 1), Mattrs)),
            Hlr = xa_air_h2l_mod(xa_air_mk_mod(Mname, Mdata, Hp, Mattrs)),
            case (not (HsS =:= HpS)) of
                true -> "ERR:airh-mismatch";
                false -> case (not (HlsS =:= HlpS)) of
                    true -> "ERR:hl-mismatch";
                    false -> case al_truthy(xa_air_err_p(Hlr)) of
                        true -> ("ERR:h2l:" ++ al_str(al_cdr(Hlr)));
                        false -> Lmod = al_cdr(Hlr),
                        Lfns = xa_air_mod_funcs(Lmod),
                        LsS = xa_air_print_mod(
                            xa_air_mk_mod(
                                xa_air_mod_name(Lmod),
                                xa_air_mod_data(Lmod),
                                xa_air_opt_l_fns_loop(Lfns, nil),
                                xa_air_mod_attrs(Lmod)
                            )
                        ),
                        LpS = xa_air_print_mod(
                            xa_air_mk_mod(
                                xa_air_mod_name(Lmod),
                                xa_air_mod_data(Lmod),
                                xa_air_opt_par_l_fns_opts(Lfns, 2, 1),
                                xa_air_mod_attrs(Lmod)
                            )
                        ),
                        case (LsS =:= LpS) of
                            true -> "OK";
                            false -> "ERR:airl-mismatch"
                        end
                    end
                end
            end
    end.

%% Resolves an SSA `val` name through `ref-m` (`h.refine` alias root map) to its underlying root name.
xa_air_opt_gvn_ref_root(V, RefM) ->
    R = case (al_len(RefM) =:= 0) of
        true -> nil;
        false -> maps:get(V, RefM, nil)
    end,
    case (R =:= nil orelse R =:= []) of
        true -> V;
        false -> R
    end.

%% Rewrites a `'var` operand through `ref-m` for GVN key lookup without altering emitted instruction operands.
% local
xa_air_opt_gvn_ref_op(A, RefM) ->
    case ((xa_air_v_op_tag(A) =:= var) andalso (al_len(RefM) > 0)) of
        true ->
            R = maps:get(xa_air_v_op_arg1(A), RefM, nil),
            case (R =:= nil orelse R =:= []) of
                true -> A;
                false -> [var, R]
            end;
        false -> A
    end.

%% Computes the GVN key of an instruction while canonicalizing `h.refine`-aliased `val` bases in AIR-L.
xa_air_opt_gvn_key_ref(Op, Args, Attrs, Hi, Valtbl, RefM) ->
    case (al_truthy(Hi) orelse (al_len(RefM) =:= 0)) of
        true -> xa_air_opt_gvn_key(Op, Args, Attrs, Hi, Valtbl);
        false -> case ((Op =:= "l.val.bits") andalso (is_list(Args) andalso Args =/= [])) of
            true -> A0 = al_car(Args),
            Na0 = xa_air_opt_gvn_ref_op(al_car(Args), RefM),
            xa_air_opt_gvn_key(
                Op,
                case (Na0 =:= A0) of
                    true -> Args;
                    false -> al_cons(Na0, al_cdr(Args))
                end,
                Attrs,
                Hi,
                Valtbl
            );
            false -> case (((Op =:= "l.load") orelse (Op =:= "l.load.imm")) andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args))) of
                true -> B0 = al_car(al_cdr(Args)),
                Nb0 = xa_air_opt_gvn_ref_op(al_car(al_cdr(Args)), RefM),
                xa_air_opt_gvn_key(
                    Op,
                    case (Nb0 =:= B0) of
                        true -> Args;
                        false -> [al_car(Args) | al_cons(Nb0, al_cdr(al_cdr(Args)))]
                    end,
                    Attrs,
                    Hi,
                    Valtbl
                );
                false -> xa_air_opt_gvn_key(Op, Args, Attrs, Hi, Valtbl)
            end
        end
    end.

%% Updates `(list ref-m vb-m vt-m vtests)` from an AIR-L instruction defining `d0` (`h.refine`, `l.val.bits`, or `l.and _ 7`).
xa_air_opt_gvn_track_vdef(Op, Args, D0, Facts, Valtbl, Vstate) ->
    RefM = al_nth(0, Vstate),
    VbM = al_nth(1, Vstate),
    VtM = al_nth(2, Vstate),
    Vtst = al_nth(3, Vstate),
    case ((Op =:= "h.refine") andalso
        (is_list(Args) andalso Args =/= []) andalso
        (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
        ((Facts =:= nil orelse Facts =:= []) orelse
            ((not al_truthy(xa_air_opt_tags_has_p(Facts, "unique"))) andalso
                (not al_truthy(xa_air_opt_tags_has_p(Facts, "young"))))) andalso
        al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(al_car(Args), Valtbl), "val"))) of
        true -> [al_put(RefM, D0, xa_air_opt_gvn_ref_root(xa_air_v_op_arg1(al_car(Args)), RefM)), VbM, VtM, Vtst];
        false -> case ((Op =:= "l.val.bits") andalso
            (is_list(Args) andalso Args =/= []) andalso
            (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
            al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(al_car(Args), Valtbl), "val"))) of
            true -> [RefM, al_put(VbM, D0, xa_air_opt_gvn_ref_root(xa_air_v_op_arg1(al_car(Args)), RefM)), VtM, Vtst];
            false -> case ((Op =:= "l.and") andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)) andalso
                (al_len(VbM) > 0)) of
                true -> A = al_car(Args),
                B = al_car(al_cdr(Args)),
                Ta = xa_air_v_op_tag(A),
                Tb = xa_air_v_op_tag(B),
                Vn = case ((Ta =:= var) andalso (Tb =:= 'imm-i') andalso (xa_air_v_op_arg1(B) =:= 7)) of
                    true -> xa_air_v_op_arg1(A);
                    false -> case ((Tb =:= var) andalso (Ta =:= 'imm-i') andalso (xa_air_v_op_arg1(A) =:= 7)) of
                        true -> xa_air_v_op_arg1(B);
                        false -> nil
                    end
                end,
                Vr = case (Vn =:= nil orelse Vn =:= []) of
                    true -> nil;
                    false -> maps:get(Vn, VbM, nil)
                end,
                case (Vr =:= nil orelse Vr =:= []) of
                    true -> Vstate;
                    false -> [RefM, VbM, al_put(VtM, D0, Vr), Vtst]
                end;
                false -> Vstate
            end
        end
    end.

%% Classifies an unattributed AIR-L `l.eq`/`l.ne` on a tracked `val` tag or nil test as `(vtag v k eq-p)` or `(vnil v eq-p)`.
xa_air_opt_gvn_vpred_info(Op, Args, Attrs, Vstate) ->
    case ((not (Attrs =:= nil orelse Attrs =:= [])) orelse
        (not ((Op =:= "l.eq") orelse (Op =:= "l.ne"))) orelse
        (not ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))))) of
        true -> nil;
        false ->
            VbM = al_nth(1, Vstate),
            VtM = al_nth(2, Vstate),
            A = al_car(Args),
            B = al_car(al_cdr(Args)),
            Ta = xa_air_v_op_tag(A),
            Tb = xa_air_v_op_tag(B),
            Vn = case ((Ta =:= var) andalso (Tb =:= 'imm-i')) of
                true -> xa_air_v_op_arg1(A);
                false -> case ((Tb =:= var) andalso (Ta =:= 'imm-i')) of
                    true -> xa_air_v_op_arg1(B);
                    false -> nil
                end
            end,
            Kv = case ((Ta =:= var) andalso (Tb =:= 'imm-i')) of
                true -> xa_air_v_op_arg1(B);
                false -> case ((Tb =:= var) andalso (Ta =:= 'imm-i')) of
                    true -> xa_air_v_op_arg1(A);
                    false -> nil
                end
            end,
            EqP = (Op =:= "l.eq"),
            case ((Vn =:= nil orelse Vn =:= []) orelse (not is_number(Kv)) orelse is_float(Kv)) of
                true -> nil;
                false ->
                    Tv = case ((al_len(VtM) > 0) andalso (Kv >= 0) andalso (Kv =< 7)) of
                        true -> maps:get(Vn, VtM, nil);
                        false -> nil
                    end,
                    case (not (Tv =:= nil orelse Tv =:= [])) of
                        true -> [vtag, Tv, Kv, EqP];
                        false -> case ((Kv == 7) andalso (al_len(VbM) > 0)) of
                            true -> Bv = maps:get(Vn, VbM, nil),
                            case (Bv =:= nil orelse Bv =:= []) of
                                true -> nil;
                                false -> [vnil, Bv, EqP]
                            end;
                            false -> nil
                        end
                    end
            end
    end.

%% Resolves a `vtag`/`vnil` predicate against barrier-safe `av-m` facts, returning `'true`, `'false`, or `nil`.
xa_air_opt_gvn_vpred_lookup(Vinfo, AvM) ->
    case ((Vinfo =:= nil orelse Vinfo =:= []) orelse (al_len(AvM) =:= 0)) of
        true -> nil;
        false ->
            Kind = al_car(Vinfo),
            V = al_nth(1, Vinfo),
            case (Kind =:= vtag) of
                true ->
                    K = al_nth(2, Vinfo),
                    EqP = al_nth(3, Vinfo),
                    Tk = maps:get(("?vtagk:" ++ V), AvM, nil),
                    case (is_list(Tk) andalso Tk =/= []) of
                        true ->
                            case ((al_nth(3, Tk) =:= K) =:= EqP) of
                                true -> '$alien:sym:true';
                                false -> '$alien:sym:false'
                            end;
                        false ->
                            Tf = maps:get(("?vtag:" ++ al_str(K) ++ ":" ++ V), AvM, nil),
                            case ((is_list(Tf) andalso Tf =/= []) andalso (al_nth(3, Tf) =:= '$alien:sym:false')) of
                                true ->
                                    case al_truthy(EqP) of
                                        true -> '$alien:sym:false';
                                        false -> '$alien:sym:true'
                                    end;
                                false -> nil
                            end
                    end;
                false ->
                    EqP_1 = al_nth(2, Vinfo),
                    Tn = maps:get(("?vnil:" ++ V), AvM, nil),
                    case (is_list(Tn) andalso Tn =/= []) of
                        true ->
                            case ((al_nth(3, Tn) =:= '$alien:sym:true') =:= EqP_1) of
                                true -> '$alien:sym:true';
                                false -> '$alien:sym:false'
                            end;
                        false ->
                            Tk_1 = maps:get(("?vtagk:" ++ V), AvM, nil),
                            case ((is_list(Tk_1) andalso Tk_1 =/= []) andalso (not (al_nth(3, Tk_1) =:= 7))) of
                                true ->
                                    case al_truthy(EqP_1) of
                                        true -> '$alien:sym:false';
                                        false -> '$alien:sym:true'
                                    end;
                                false -> nil
                            end
                    end
            end
    end.

%% Records barrier-safe immutable `val` tag/nil edge facts into GVN state `av` for a branch edge.
xa_air_opt_gvn_vpred_edge(Av, Vinfo, EdgeTrue) ->
    case (Vinfo =:= nil orelse Vinfo =:= []) of
        true -> Av;
        false ->
            Kind = al_car(Vinfo),
            V = al_nth(1, Vinfo),
            case (Kind =:= vtag) of
                true ->
                    K = al_nth(2, Vinfo),
                    IsK = (EdgeTrue =:= al_nth(3, Vinfo)),
                    case al_truthy(IsK) of
                        true -> xa_air_opt_gvn_av_put(Av, ("?vtagk:" ++ V), ["", "b1", nil, K]);
                        false -> xa_air_opt_gvn_av_put(Av, ("?vtag:" ++ al_str(K) ++ ":" ++ V), ["", "b1", nil, '$alien:sym:false'])
                    end;
                false ->
                    IsNil = (EdgeTrue =:= al_nth(2, Vinfo)),
                    Av1 = xa_air_opt_gvn_av_put(
                        Av,
                        ("?vnil:" ++ V),
                        [
                            "",
                            "b1",
                            nil,
                            case al_truthy(IsNil) of
                                true -> '$alien:sym:true';
                                false -> '$alien:sym:false'
                            end
                        ]
                    ),
                    case al_truthy(IsNil) of
                        true -> xa_air_opt_gvn_av_put(Av1, ("?vtagk:" ++ V), ["", "b1", nil, 7]);
                        false -> Av1
                    end
            end
    end.

%% True when GVN key `k` is a dominance-free immutable `val` predicate (`?vtagk:`, `?vtag:`, or `?vnil:`).
% local
% -spec xa_air_opt_gvn_vpred_key_p(string()) -> any().
xa_air_opt_gvn_vpred_key_p(K) ->
    (is_list(K) andalso
        (al_len(K) >= 6) andalso
        (al_at(K, 0) =:= 63) andalso
        (al_at(K, 1) =:= 118) andalso
        (((al_at(K, 2) =:= 116) andalso (al_at(K, 3) =:= 97) andalso (al_at(K, 4) =:= 103)) orelse
            ((al_at(K, 2) =:= 110) andalso
                (al_at(K, 3) =:= 105) andalso
                (al_at(K, 4) =:= 108) andalso
                (al_at(K, 5) =:= 58)))).

%% Copies only `?vtag*:`/`?vnil:` keys from `m` into `acc` (dominance-free constant-folding facts across pruned edges).
% local
xa_air_opt_gvn_keep_vpreds_loop(Ks, M, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xa_air_opt_gvn_keep_vpreds_loop(
                al_cdr(Ks),
                M,
                case al_truthy(xa_air_opt_gvn_vpred_key_p(K)) of
                    true -> xa_air_opt_gvn_av_put(Acc, K, maps:get(K, M, nil));
                    false -> Acc
                end
            )
    end.

%% Retains only dominance-free `?vtag*:`/`?vnil:` facts from GVN state `av` (used when dead preds were skipped).
xa_air_opt_gvn_only_vpreds(Av) ->
    M = al_at(Av, 0),
    case (al_len(M) =:= 0) of
        true -> Av;
        false -> xa_air_opt_gvn_keep_vpreds_loop(maps:keys(M), M, xa_air_opt_gvn_av_empty())
    end.

%% True when predecessor exit state `st` represents a dead edge into block `bname`.
xa_air_opt_gvn_edge_dead_p(St, Bname) ->
    ((is_list(St) andalso St =/= []) andalso
        ((al_cdr(St) =:= dead) orelse
            (al_pairp(al_cdr(St)) andalso
                (al_car(al_cdr(St)) =:= only) andalso
                (not (al_cdr(al_cdr(St)) =:= Bname))))).

%% Partitions `preds` relative to `bname`: returns `'unknown` if any pred is unvisited, else `(live-preds . had-dead)`.
xa_air_opt_gvn_live_preds(Preds, ExitM, Bname, Live, HadDead) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> al_cons(Live, HadDead);
        false ->
            St = maps:get(al_car(Preds), ExitM, nil),
            case (St =:= nil orelse St =:= []) of
                true -> unknown;
                false -> case al_truthy(xa_air_opt_gvn_edge_dead_p(St, Bname)) of
                    true -> xa_air_opt_gvn_live_preds(al_cdr(Preds), ExitM, Bname, Live, true);
                    false -> xa_air_opt_gvn_live_preds(al_cdr(Preds), ExitM, Bname, al_cons(al_car(Preds), Live), HadDead)
                end
            end
    end.

%% Intersects available definitions at a CFG join. An unvisited predecessor (including a backedge)
%% supplies no facts. Equality of the defining SSA name ensures every retained value dominates.
xa_air_opt_gvn_in_rest(Preds, ExitM, Bname, Av) ->
    case ((Preds =:= nil orelse Preds =:= []) orelse (al_len(al_at(Av, 0)) =:= 0)) of
        true -> Av;
        false ->
            State = maps:get(al_car(Preds), ExitM, nil),
            case (State =:= nil orelse State =:= []) of
                true -> xa_air_opt_gvn_av_empty();
                false ->
                    xa_air_opt_gvn_in_rest(
                        al_cdr(Preds),
                        ExitM,
                        Bname,
                        xa_air_opt_gvn_av_inter(Av, xa_air_opt_gvn_in_edge(State, Bname))
                    )
            end
    end.

%% Fast zero-alloc pre-check for multi-predecessor GVN joins: nil if any predecessor is unvisited or carries an empty
%% exit state with no branch-edge fact (in which case the join is guaranteed empty, skipping all LCA/HAMT intersections).
% -spec xa_air_opt_gvn_preds_ok_p(any(), any()) -> boolean().
xa_air_opt_gvn_preds_ok_p(Preds, ExitM) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> true;
        false ->
            St = maps:get(al_car(Preds), ExitM, nil),
            case ((St =:= nil orelse St =:= []) orelse
                (((not al_pairp(al_cdr(St))) orelse (al_car(al_cdr(St)) =:= only)) andalso
                    (al_at(al_car(St), 2) =:= 0))) of
                true -> nil;
                false -> xa_air_opt_gvn_preds_ok_p(al_cdr(Preds), ExitM)
            end
    end.

%% Zero-alloc check: true if any predecessor in `preds` is folded-dead or an `'only` jump to another block.
% local
% -spec xa_air_opt_gvn_any_dead_p(any(), any(), any()) -> boolean().
xa_air_opt_gvn_any_dead_p(Preds, ExitM, Bname) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> nil;
        false ->
            St = maps:get(al_car(Preds), ExitM, nil),
            case ((not (St =:= nil orelse St =:= [])) andalso al_truthy(xa_air_opt_gvn_edge_dead_p(St, Bname))) of
                true -> true;
                false -> xa_air_opt_gvn_any_dead_p(al_cdr(Preds), ExitM, Bname)
            end
    end.

%% Resolves multi-predecessor GVN join in `xa-air-opt-gvn-in`, using zero-alloc fast path when no predecessor is folded-dead.
xa_air_opt_gvn_in_multi(Preds, ExitM, Bname) ->
    case (not al_truthy(xa_air_opt_gvn_any_dead_p(Preds, ExitM, Bname))) of
        true ->
            S0 = maps:get(al_car(Preds), ExitM, nil),
            case (S0 =:= nil orelse S0 =:= []) of
                true -> xa_air_opt_gvn_av_empty();
                false -> case (((not al_pairp(al_cdr(S0))) orelse (al_car(al_cdr(S0)) =:= only)) andalso
                    (al_at(al_car(S0), 2) =:= 0)) of
                    true -> xa_air_opt_gvn_av_empty();
                    false -> case (not al_truthy(xa_air_opt_gvn_preds_ok_p(al_cdr(Preds), ExitM))) of
                        true -> xa_air_opt_gvn_av_empty();
                        false -> xa_air_opt_gvn_in_rest(al_cdr(Preds), ExitM, Bname, xa_air_opt_gvn_in_edge(S0, Bname))
                    end
                end
            end;
        false ->
            Lp = xa_air_opt_gvn_live_preds(Preds, ExitM, Bname, nil, nil),
            case (Lp =:= unknown) of
                true -> xa_air_opt_gvn_av_empty();
                false -> case al_null(al_car(Lp)) of
                    true -> dead;
                    false -> Lps = al_car(Lp),
                    S0_1 = maps:get(al_car(Lps), ExitM, nil),
                    Av0 = case al_null(al_cdr(Lps)) of
                        true -> xa_air_opt_gvn_in_edge(S0_1, Bname);
                        false -> case (((not al_pairp(al_cdr(S0_1))) orelse (al_car(al_cdr(S0_1)) =:= only)) andalso
                            (al_at(al_car(S0_1), 2) =:= 0)) of
                            true -> xa_air_opt_gvn_av_empty();
                            false -> case (not al_truthy(xa_air_opt_gvn_preds_ok_p(al_cdr(Lps), ExitM))) of
                                true -> xa_air_opt_gvn_av_empty();
                                false -> xa_air_opt_gvn_in_rest(al_cdr(Lps), ExitM, Bname, xa_air_opt_gvn_in_edge(S0_1, Bname))
                            end
                        end
                    end,
                    case al_truthy(al_cdr(Lp)) of
                        true -> xa_air_opt_gvn_only_vpreds(Av0);
                        false -> Av0
                    end
                end
            end
    end.

%% True when `facts` carries `(kind <str>)` with `<str>` matching `k` or any typed-vec/strbuf kind (`k` = nil).
% local
xa_air_opt_sr_kind_match_p(Facts, WantStr) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Facts)) andalso
            (al_car(al_car(Facts)) =:= "kind") andalso
            al_pairp(al_cdr(al_car(Facts)))) of
            true -> K = al_nth(1, al_car(Facts)),
            case al_truthy(case al_truthy(WantStr) of
                true -> (K =:= "string");
                false ->
                    ((K =:= "i64-vec") orelse
                        (K =:= "f64-vec") orelse
                        (K =:= "i32-vec") orelse
                        (K =:= "f32-vec") orelse
                        (K =:= "u8-vec") orelse
                        (K =:= "strbuf"))
            end) of
                true -> true;
                false -> xa_air_opt_sr_kind_match_p(al_cdr(Facts), WantStr)
            end;
            false -> xa_air_opt_sr_kind_match_p(al_cdr(Facts), WantStr)
        end
    end.

%% True when an `l.load` reads a `val`-typed string byte length (offset 6) or packed-vec/strbuf length (offset 3), proving fit61.
xa_air_opt_l_sr_len_load_fit61_p(Args, Valtbl) ->
    case (is_list(Args) andalso Args =/= []) of
        true ->
            case al_pairp(al_cdr(Args)) of
                true ->
                    case al_pairp(al_cdr(al_cdr(Args))) of
                        true ->
                            case (xa_air_v_op_tag(al_nth(2, Args)) =:= 'imm-i') of
                                true ->
                                    begin
                                        Off = xa_air_v_op_arg1(al_nth(2, Args)),
                                        case ((Off =:= 6) orelse (Off =:= 3)) of
                                            true ->
                                                case (xa_air_v_op_tag(al_car(al_cdr(Args))) =:= var) of
                                                    true ->
                                                        case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type') of
                                                            true ->
                                                                case al_truthy(xa_air_v_type_is_p(xa_air_v_op_arg1(al_car(Args)), "i64")) of
                                                                    true ->
                                                                        begin
                                                                            Ve = xa_air_v_val_entry(xa_air_v_op_arg1(al_car(al_cdr(Args))), Valtbl),
                                                                            case (not (Ve =:= nil orelse Ve =:= [])) of
                                                                                true ->
                                                                                    case al_truthy(xa_air_v_type_is_p(al_nth(1, Ve), "val")) of
                                                                                        true ->
                                                                                            xa_air_opt_sr_kind_match_p(al_nth(2, Ve), (Off =:= 6));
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

%% True when comparison `attrs` contains only nil or `(k0/k1 ...)` hint pairs (excluding CT-taint or special attrs).
xa_air_opt_l_sr_cmp_attrs_ok_p(Attrs) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> true;
        false -> case (not (is_list(Attrs) andalso Attrs =/= [])) of
            true -> nil;
            false -> case (al_pairp(al_car(Attrs)) andalso
                al_truthy(begin
                    K = al_str(al_car(al_car(Attrs))),
                    ((K =:= "k0") orelse (K =:= "k1"))
                end)) of
                true -> xa_air_opt_l_sr_cmp_attrs_ok_p(al_cdr(Attrs));
                false -> nil
            end
        end
    end.

%% Collects single-result `(l.shl _ (i 3))` dst vars in `insts[i..n)` into `shl-m` (tests `(i 3)` before `str`).
% local
% -spec xa_air_opt_shl3_defs_insts(list(), integer(), integer(), any()) -> any().
xa_air_opt_shl3_defs_insts(Insts, I, N, ShlM) ->
    case (I >= N) of
        true -> ShlM;
        false ->
            Ins = al_at(Insts, I),
            Args = xa_air_inst_args(Ins),
            xa_air_opt_shl3_defs_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case ((is_list(Args) andalso Args =/= []) andalso
                    al_pairp(al_cdr(Args)) andalso
                    al_null(al_cdr(al_cdr(Args))) andalso
                    (xa_air_v_op_tag(al_car(al_cdr(Args))) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_car(al_cdr(Args))) == 3) andalso
                    al_truthy(begin
                        Op0 = xa_air_inst_op(Ins),
                        (case is_list(Op0) of
                        true -> Op0;
                        false -> al_str(Op0)
                    end =:= "l.shl")
                    end) andalso
                    al_pairp(xa_air_inst_dsts(Ins)) andalso
                    al_null(al_cdr(xa_air_inst_dsts(Ins)))) of
                    true ->
                        D = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
                        al_put(ShlM, D, D);
                    false -> ShlM
                end
            )
    end.

%% Collects all `(l.shl _ (i 3))` dst vars across `blocks[b..nb)` into `shl-m` (empty map => zero further work).
% local
% -spec xa_air_opt_shl3_defs_blks(list(), integer(), integer(), any()) -> any().
xa_air_opt_shl3_defs_blks(Blocks, B, Nb, ShlM) ->
    case (B >= Nb) of
        true -> ShlM;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_opt_shl3_defs_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_opt_shl3_defs_insts(Insts, 0, al_len(Insts), ShlM)
            )
    end.

%% Collects `(l.fix.word (var s))` dsts where `s` is in `shl-m` into `fw-m` (`fw -> s`).
% local
% -spec xa_air_opt_shl3_fw_insts(list(), integer(), integer(), any(), any()) -> any().
xa_air_opt_shl3_fw_insts(Insts, I, N, ShlM, FwM) ->
    case (I >= N) of
        true -> FwM;
        false ->
            Ins = al_at(Insts, I),
            Args = xa_air_inst_args(Ins),
            xa_air_opt_shl3_fw_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                ShlM,
                case ((is_list(Args) andalso Args =/= []) andalso
                    al_null(al_cdr(Args)) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                    maps:is_key(xa_air_v_op_arg1(al_car(Args)), ShlM) andalso
                    al_truthy(begin
                        Op0 = xa_air_inst_op(Ins),
                        (case is_list(Op0) of
                        true -> Op0;
                        false -> al_str(Op0)
                    end =:= "l.fix.word")
                    end) andalso
                    al_pairp(xa_air_inst_dsts(Ins)) andalso
                    al_null(al_cdr(xa_air_inst_dsts(Ins)))) of
                    true -> al_put(FwM, xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))), xa_air_v_op_arg1(al_car(Args)));
                    false -> FwM
                end
            )
    end.

%% Walks `blocks[b..nb)` collecting `l.fix.word` wrappers of watched `l.shl _ 3` vars.
% local
% -spec xa_air_opt_shl3_fw_blks(list(), integer(), integer(), any(), any()) -> any().
xa_air_opt_shl3_fw_blks(Blocks, B, Nb, ShlM, FwM) ->
    case (B >= Nb) of
        true -> FwM;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_opt_shl3_fw_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                ShlM,
                xa_air_opt_shl3_fw_insts(Insts, 0, al_len(Insts), ShlM, FwM)
            )
    end.

%% Collects `(l.val.bits (var fw))` dsts where `fw` is in `fw-m` into `watch-m` (`vb -> shl-root`).
% local
% -spec xa_air_opt_shl3_vb_insts(list(), integer(), integer(), any(), any()) -> any().
xa_air_opt_shl3_vb_insts(Insts, I, N, FwM, WatchM) ->
    case (I >= N) of
        true -> WatchM;
        false ->
            Ins = al_at(Insts, I),
            Args = xa_air_inst_args(Ins),
            xa_air_opt_shl3_vb_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                FwM,
                case ((is_list(Args) andalso Args =/= []) andalso
                    al_null(al_cdr(Args)) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                    maps:is_key(xa_air_v_op_arg1(al_car(Args)), FwM) andalso
                    al_truthy(begin
                        Op0 = xa_air_inst_op(Ins),
                        (case is_list(Op0) of
                        true -> Op0;
                        false -> al_str(Op0)
                    end =:= "l.val.bits")
                    end) andalso
                    al_pairp(xa_air_inst_dsts(Ins)) andalso
                    al_null(al_cdr(xa_air_inst_dsts(Ins)))) of
                    true -> al_put(WatchM, xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))), maps:get(xa_air_v_op_arg1(al_car(Args)), FwM, nil));
                    false -> WatchM
                end
            )
    end.

%% Walks `blocks[b..nb)` adding `l.val.bits` results of `fw-m` into `watch-m`.
% local
% -spec xa_air_opt_shl3_vb_blks(list(), integer(), integer(), any(), any()) -> any().
xa_air_opt_shl3_vb_blks(Blocks, B, Nb, FwM, WatchM) ->
    case (B >= Nb) of
        true -> WatchM;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_opt_shl3_vb_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                FwM,
                xa_air_opt_shl3_vb_insts(Insts, 0, al_len(Insts), FwM, WatchM)
            )
    end.

%% Merges `ks` from `src-m` into `dst-m`.
% local
xa_air_opt_shl3_merge_m(Ks, SrcM, DstM) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> DstM;
        false -> xa_air_opt_shl3_merge_m(al_cdr(Ks), SrcM, al_put(DstM, al_car(Ks), maps:get(al_car(Ks), SrcM, nil)))
    end.

%% Marks `bad[watch[v]] = t` for any watched `(var v)` in flat operand list `ops`.
% local
xa_air_opt_shl3_taint_flat(Ops, WatchM, Bad) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Bad;
        false ->
            A = al_car(Ops),
            xa_air_opt_shl3_taint_flat(
                al_cdr(Ops),
                WatchM,
                case (xa_air_v_op_tag(A) =:= var) of
                    true ->
                        Root = maps:get(xa_air_v_op_arg1(A), WatchM, nil),
                        case (Root =:= nil orelse Root =:= []) of
                            true -> Bad;
                            false -> al_put(Bad, Root, true)
                        end;
                    false -> Bad
                end
            )
    end.

%% Marks `bad[watch[v]] = t` for any watched variable in `ops` (including `blk-ref`/`sw-arm` args).
% local
xa_air_opt_shl3_taint_ops(Ops, WatchM, Bad) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Bad;
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            xa_air_opt_shl3_taint_ops(
                al_cdr(Ops),
                WatchM,
                case (Tg =:= var) of
                    true -> Root = maps:get(xa_air_v_op_arg1(A), WatchM, nil),
                    case (Root =:= nil orelse Root =:= []) of
                        true -> Bad;
                        false -> al_put(Bad, Root, true)
                    end;
                    false -> case (Tg =:= 'blk-ref') of
                        true -> xa_air_opt_shl3_taint_flat(xa_air_v_op_arg2(A), WatchM, Bad);
                        false -> case ((Tg =:= 'sw-arm') andalso al_pairp(xa_air_v_op_arg2(A))) of
                            true -> xa_air_opt_shl3_taint_flat(xa_air_v_op_arg2(xa_air_v_op_arg2(A)), WatchM, Bad);
                            false -> Bad
                        end
                    end
                end
            )
    end.

%% True when operand list `ops` (including nested `blk-ref`/`sw-arm` args) mentions any key of `watch-m`.
% local
xa_air_opt_shl3_any_watched_flat_p(Ops, WatchM) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(Ops)) =:= var) andalso
            maps:is_key(xa_air_v_op_arg1(al_car(Ops)), WatchM)) of
            true -> true;
            false -> xa_air_opt_shl3_any_watched_flat_p(al_cdr(Ops), WatchM)
        end
    end.

%% Checks flat and `blk-ref`/`sw-arm` instruction operands against `watch-m`.
% local
xa_air_opt_shl3_any_watched_p(Ops, WatchM) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case ((Tg =:= var) andalso maps:is_key(xa_air_v_op_arg1(A), WatchM)) of
                true -> true;
                false -> case ((Tg =:= 'blk-ref') andalso
                    al_truthy(xa_air_opt_shl3_any_watched_flat_p(xa_air_v_op_arg2(A), WatchM))) of
                    true -> true;
                    false -> case ((Tg =:= 'sw-arm') andalso
                        al_pairp(xa_air_v_op_arg2(A)) andalso
                        al_truthy(xa_air_opt_shl3_any_watched_flat_p(xa_air_v_op_arg2(xa_air_v_op_arg2(A)), WatchM))) of
                        true -> true;
                        false -> xa_air_opt_shl3_any_watched_p(al_cdr(Ops), WatchM)
                    end
                end
            end
    end.

%% Taints any watched `shl3` root that has a live non-comparison use in `insts[i..n)` (fast-skips unwatched insts).
% local
% -spec xa_air_opt_shl3_bad_insts(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_shl3_bad_insts(Insts, I, N, ShlM, WatchM, FwM, Bad) ->
    case (I >= N) of
        true -> Bad;
        false ->
            Ins = al_at(Insts, I),
            Args = xa_air_inst_args(Ins),
            case (not al_truthy(xa_air_opt_shl3_any_watched_p(Args, WatchM))) of
                true -> xa_air_opt_shl3_bad_insts(Insts, al_wrap((I + 1)), N, ShlM, WatchM, FwM, Bad);
                false ->
                    Op0 = xa_air_inst_op(Ins),
                    Op = case is_list(Op0) of
                        true -> Op0;
                        false -> al_str(Op0)
                    end,
                    Ds = xa_air_inst_dsts(Ins),
                    case (((Op =:= "l.eq") orelse
                            (Op =:= "l.ne") orelse
                            (Op =:= "l.lt") orelse
                            (Op =:= "l.le") orelse
                            (Op =:= "l.gt") orelse
                            (Op =:= "l.ge")) andalso
                        al_truthy(xa_air_opt_l_sr_cmp_attrs_ok_p(xa_air_inst_attrs(Ins)))) of
                        true -> xa_air_opt_shl3_bad_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            ShlM,
                            WatchM,
                            FwM,
                            case (al_len(FwM) =:= 0) of
                                true -> Bad;
                                false -> xa_air_opt_shl3_taint_flat(Args, FwM, Bad)
                            end
                        );
                        false -> case ((Op =:= "l.fix.word") andalso
                            (is_list(Ds) andalso Ds =/= []) andalso
                            al_null(al_cdr(Ds)) andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            al_null(al_cdr(Args)) andalso
                            (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                            maps:is_key(xa_air_v_op_arg1(al_car(Args)), ShlM)) of
                            true -> xa_air_opt_shl3_bad_insts(Insts, al_wrap((I + 1)), N, ShlM, WatchM, FwM, Bad);
                            false -> case ((Op =:= "l.val.bits") andalso
                                (is_list(Ds) andalso Ds =/= []) andalso
                                al_null(al_cdr(Ds)) andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_null(al_cdr(Args)) andalso
                                (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(al_car(Args)), FwM)) of
                                true -> xa_air_opt_shl3_bad_insts(Insts, al_wrap((I + 1)), N, ShlM, WatchM, FwM, Bad);
                                false -> xa_air_opt_shl3_bad_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    ShlM,
                                    WatchM,
                                    FwM,
                                    xa_air_opt_shl3_taint_ops(Args, WatchM, Bad)
                                )
                            end
                        end
                    end
            end
    end.

%% Walks `blocks[b..nb)` tainting watched `shl3` roots that have any non-comparison live use.
% local
% -spec xa_air_opt_shl3_bad_blks(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_shl3_bad_blks(Blocks, B, Nb, ShlM, WatchM, FwM, Bad) ->
    case (B >= Nb) of
        true -> Bad;
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            B1 = case (Tm =:= nil orelse Tm =:= []) of
                true -> Bad;
                false -> xa_air_opt_shl3_taint_ops(xa_air_term_args(Tm), WatchM, Bad)
            end,
            Insts = xa_air_blk_insts(Blk),
            xa_air_opt_shl3_bad_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                ShlM,
                WatchM,
                FwM,
                xa_air_opt_shl3_bad_insts(Insts, 0, al_len(Insts), ShlM, WatchM, FwM, B1)
            )
    end.

%% Builds the compact O(1) `shl3` bad-use map once per function (returns `(cons t bad-m)` or nil when no `l.shl _ 3`).
% -spec xa_air_opt_shl3_build_bad(list()) -> any().
xa_air_opt_shl3_build_bad(Blocks) ->
    Nb = al_len(Blocks),
    ShlM = xa_air_opt_shl3_defs_blks(Blocks, 0, Nb, #{}),
    case (al_len(ShlM) =:= 0) of
        true -> nil;
        false ->
            FwM = xa_air_opt_shl3_fw_blks(Blocks, 0, Nb, ShlM, #{}),
            W0 = case (al_len(FwM) =:= 0) of
                true -> ShlM;
                false -> xa_air_opt_shl3_merge_m(maps:keys(FwM), FwM, ShlM)
            end,
            WatchM = case (al_len(FwM) =:= 0) of
                true -> W0;
                false -> xa_air_opt_shl3_vb_blks(Blocks, 0, Nb, FwM, W0)
            end,
            al_cons(true, xa_air_opt_shl3_bad_blks(Blocks, 0, Nb, ShlM, WatchM, FwM, #{}))
    end.

%% O(1) check: true when `vn` has zero live non-comparison uses in `bad` (`(cons t bad-m)`).
% local
xa_air_opt_shl3_ok_p(Bad, Vn) ->
    ((is_list(Bad) andalso Bad =/= []) andalso (not maps:is_key(Vn, al_cdr(Bad)))).

%% Checks whether an operand is `(l.shl x 3)` in `def-m` (returns `(list vn x)` or nil; zero block scans).
% local
xa_air_opt_l_sr_shl3_cand(Opnd, DefM, Valtbl) ->
    case (not (xa_air_v_op_tag(Opnd) =:= var)) of
        true -> nil;
        false ->
            Vn = xa_air_v_op_arg1(Opnd),
            D = maps:get(Vn, DefM, nil),
            case ((is_list(D) andalso D =/= []) andalso
                (al_car(D) =:= shl) andalso
                (al_nth(2, D) == 3) andalso
                al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(al_nth(1, D), Valtbl), "i64"))) of
                true -> [Vn, al_nth(1, D)];
                false -> nil
            end
    end.

%% Exact mathematical `floor(c / 8)` for any 64-bit signed integer `c`, independent of `/` truncation direction.
% local
xa_air_opt_floor_div8(C) ->
    Q = al_div(C, 8),
    case ((Q * 8) > C) of
        true -> (Q - 1);
        false -> Q
    end.

%% Evaluates `(l.cmp (l.shl x 3) C)` or `(l.cmp (l.shl x 3) (l.shl y 3))` once `bad` is resolved.
% local
xa_air_opt_l_sr_cmp_shl3_eval(Opstr, C0, C1, Ca, Cb, Fit61M, Valtbl, Bad) ->
    S0 = case ((not (C0 =:= nil orelse C0 =:= [])) andalso al_truthy(xa_air_opt_shl3_ok_p(Bad, al_car(C0)))) of
        true -> al_cons(al_car(al_cdr(C0)), xa_air_opt_l_op_fit61_p(al_car(al_cdr(C0)), Fit61M, Valtbl));
        false -> nil
    end,
    S1 = case ((not (C1 =:= nil orelse C1 =:= [])) andalso al_truthy(xa_air_opt_shl3_ok_p(Bad, al_car(C1)))) of
        true -> al_cons(al_car(al_cdr(C1)), xa_air_opt_l_op_fit61_p(al_car(al_cdr(C1)), Fit61M, Valtbl));
        false -> nil
    end,
    case ((not (S0 =:= nil orelse S0 =:= [])) andalso
        (not (Cb =:= nil orelse Cb =:= [])) andalso
        is_number(al_cdr(Cb)) andalso
        (not is_float(al_cdr(Cb))) andalso
        al_truthy(xa_air_opt_kb_word_p(al_cdr(Cb)))) of
        true -> C = al_cdr(Cb),
        case (not (al_mod(C, 8) == 0)) of
            true -> Q = xa_air_opt_floor_div8(C),
            case (Opstr =:= "l.eq") of
                true -> [const];
                false -> case (Opstr =:= "l.ne") of
                    true -> al_cons(const, true);
                    false -> case (not al_truthy(al_cdr(S0))) of
                        true -> nil;
                        false -> case ((Opstr =:= "l.lt") orelse (Opstr =:= "l.le")) of
                            true -> [cmp, "l.le", al_car(S0), ['imm-i', Q]];
                            false -> [cmp, "l.gt", al_car(S0), ['imm-i', Q]]
                        end
                    end
                end
            end;
            false -> case al_truthy(al_cdr(S0)) of
                true -> [cmp, Opstr, al_car(S0), ['imm-i', al_div(C, 8)]];
                false -> nil
            end
        end;
        false -> case ((not (S1 =:= nil orelse S1 =:= [])) andalso
            (not (Ca =:= nil orelse Ca =:= [])) andalso
            is_number(al_cdr(Ca)) andalso
            (not is_float(al_cdr(Ca))) andalso
            al_truthy(xa_air_opt_kb_word_p(al_cdr(Ca)))) of
            true -> C_1 = al_cdr(Ca),
            case (not (al_mod(C_1, 8) == 0)) of
                true -> Q_1 = xa_air_opt_floor_div8(C_1),
                case (Opstr =:= "l.eq") of
                    true -> [const];
                    false -> case (Opstr =:= "l.ne") of
                        true -> al_cons(const, true);
                        false -> case (not al_truthy(al_cdr(S1))) of
                            true -> nil;
                            false -> case ((Opstr =:= "l.lt") orelse (Opstr =:= "l.le")) of
                                true -> [cmp, "l.lt", ['imm-i', Q_1], al_car(S1)];
                                false -> [cmp, "l.ge", ['imm-i', Q_1], al_car(S1)]
                            end
                        end
                    end
                end;
                false -> case al_truthy(al_cdr(S1)) of
                    true -> [cmp, Opstr, ['imm-i', al_div(C_1, 8)], al_car(S1)];
                    false -> nil
                end
            end;
            false -> case ((not (S0 =:= nil orelse S0 =:= [])) andalso
                al_truthy(al_cdr(S0)) andalso
                (not (S1 =:= nil orelse S1 =:= [])) andalso
                al_truthy(al_cdr(S1))) of
                true -> [cmp, Opstr, al_car(S0), al_car(S1)];
                false -> nil
            end
        end
    end.

%% Lazily builds `shl3` bad-use table ONLY when a signed/equality compare actually has an `(l.shl x 3)` operand,
%% returning `nil` (no hit, zero scans) or `(cons ndef res)` with `"!shl3!"` cached in `ndef`.
xa_air_opt_l_sr_cmp_shl3(Opstr, A0, A1, Ca, Cb, Attrs, DefM, Fit61M, Valtbl, Blocks) ->
    C0 = xa_air_opt_l_sr_shl3_cand(A0, DefM, Valtbl),
    C1 = xa_air_opt_l_sr_shl3_cand(A1, DefM, Valtbl),
    case (((C0 =:= nil orelse C0 =:= []) andalso (C1 =:= nil orelse C1 =:= [])) orelse
        ((Cb =:= nil orelse Cb =:= []) andalso
            (Ca =:= nil orelse Ca =:= []) andalso
            ((C0 =:= nil orelse C0 =:= []) orelse (C1 =:= nil orelse C1 =:= []))) orelse
        (not al_truthy(xa_air_opt_l_sr_cmp_attrs_ok_p(Attrs))) orelse
        (not ((Opstr =:= "l.eq") orelse
            (Opstr =:= "l.ne") orelse
            (Opstr =:= "l.lt") orelse
            (Opstr =:= "l.le") orelse
            (Opstr =:= "l.gt") orelse
            (Opstr =:= "l.ge")))) of
        true -> nil;
        false ->
            Bad0 = maps:get("!shl3!", DefM, nil),
            Bad = case (Bad0 =:= nil orelse Bad0 =:= []) of
                true -> xa_air_opt_shl3_build_bad(Blocks);
                false -> Bad0
            end,
            Ndef = case ((Bad0 =:= nil orelse Bad0 =:= []) andalso (not (Bad =:= nil orelse Bad =:= []))) of
                true -> al_put(DefM, "!shl3!", Bad);
                false -> DefM
            end,
            Res = case (Bad =:= nil orelse Bad =:= []) of
                true -> nil;
                false -> xa_air_opt_l_sr_cmp_shl3_eval(Opstr, C0, C1, Ca, Cb, Fit61M, Valtbl, Bad)
            end,
            case ((Res =:= nil orelse Res =:= []) andalso (Ndef =:= DefM)) of
                true -> nil;
                false -> al_cons(Ndef, Res)
            end
    end.

%% Collapses a `br` terminator whose true and false `blk-ref` targets are identical into `(jump target)`.
xa_air_opt_collapse_same_br(Term) ->
    case ((not (Term =:= nil orelse Term =:= [])) andalso (al_str(xa_air_term_op(Term)) =:= "br")) of
        true ->
            Args = xa_air_term_args(Term),
            case ((is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)) andalso
                al_pairp(al_cdr(al_cdr(Args))) andalso
                (al_nth(1, Args) =:= al_nth(2, Args))) of
                true -> xa_air_mk_term("jump", [al_nth(1, Args)], xa_air_term_src(Term), xa_air_term_attrs(Term));
                false -> Term
            end;
        false -> Term
    end.

%% True when `srng` proves `i64` variable `vn` lies within signed 61-bit range `[-2^60, 2^60 - 1]`.
xa_air_opt_dp_srng_fit61_p(Vn, Srng) ->
    R = maps:get(Vn, Srng, nil),
    ((is_list(R) andalso R =/= []) andalso
        (not al_null(al_car(R))) andalso
        (not al_null(al_cdr(R))) andalso
        (al_car(R) >= -1152921504606846976) andalso
        (al_cdr(R) =< 1152921504606846975)).

%% Matches `shl3` comparison rewrite inside dom-prop using `ptr-m` (`shl3:` entries), lazily building `bad` on first hit.
xa_air_opt_dp_cmp_shl3(Op, A0, A1, Attrs, PtrM, Blocks) ->
    case ((al_len(PtrM) =:= 0) orelse
        (not (al_len(Op) =:= 4)) orelse
        (not al_truthy(xa_air_opt_l_sr_cmp_attrs_ok_p(Attrs))) orelse
        (not ((Op =:= "l.eq") orelse
            (Op =:= "l.ne") orelse
            (Op =:= "l.lt") orelse
            (Op =:= "l.le") orelse
            (Op =:= "l.gt") orelse
            (Op =:= "l.ge")))) of
        true -> nil;
        false ->
            V0 = case (xa_air_v_op_tag(A0) =:= var) of
                true -> xa_air_v_op_arg1(A0);
                false -> nil
            end,
            V1 = case (xa_air_v_op_tag(A1) =:= var) of
                true -> xa_air_v_op_arg1(A1);
                false -> nil
            end,
            X0 = case (V0 =:= nil orelse V0 =:= []) of
                true -> nil;
                false -> maps:get(("shl3:" ++ V0), PtrM, nil)
            end,
            X1 = case (V1 =:= nil orelse V1 =:= []) of
                true -> nil;
                false -> maps:get(("shl3:" ++ V1), PtrM, nil)
            end,
            case ((X0 =:= nil orelse X0 =:= []) andalso (X1 =:= nil orelse X1 =:= [])) of
                true -> nil;
                false ->
                    Bad0 = maps:get("!shl3!", PtrM, nil),
                    Bad = case (Bad0 =:= nil orelse Bad0 =:= []) of
                        true -> xa_air_opt_shl3_build_bad(Blocks);
                        false -> Bad0
                    end,
                    case ((not (X0 =:= nil orelse X0 =:= [])) andalso
                        (xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                        al_truthy(begin
                            C = xa_air_v_op_arg1(A1),
                            case is_number(C) of
                                true ->
                                    case (not is_float(C)) of
                                        true ->
                                            case al_truthy(xa_air_opt_kb_word_p(C)) of true -> (al_mod(C, 8) == 0); false -> nil end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                        end) andalso
                        al_truthy(xa_air_opt_shl3_ok_p(Bad, V0))) of
                        true -> [Op, [var, X0], ['imm-i', al_div(xa_air_v_op_arg1(A1), 8)]];
                        false -> case ((not (X1 =:= nil orelse X1 =:= [])) andalso
                            (xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                            al_truthy(begin
                                C_1 = xa_air_v_op_arg1(A0),
                                case is_number(C_1) of
                                    true ->
                                        case (not is_float(C_1)) of
                                            true ->
                                                case al_truthy(xa_air_opt_kb_word_p(C_1)) of true -> (al_mod(C_1, 8) == 0); false -> nil end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end
                            end) andalso
                            al_truthy(xa_air_opt_shl3_ok_p(Bad, V1))) of
                            true -> [Op, ['imm-i', al_div(xa_air_v_op_arg1(A0), 8)], [var, X1]];
                            false -> case ((not (X0 =:= nil orelse X0 =:= [])) andalso
                                (not (X1 =:= nil orelse X1 =:= [])) andalso
                                al_truthy(xa_air_opt_shl3_ok_p(Bad, V0)) andalso
                                al_truthy(xa_air_opt_shl3_ok_p(Bad, V1))) of
                                true -> [Op, [var, X0], [var, X1]];
                                false -> nil
                            end
                        end
                    end
            end
    end.

%% Tracks `hdr:`, `sub:`, `shl3:` keys in dom-prop `ptr-m` and `val`-typed length-load `[0, 2^60-1]` intervals in `srng`.
xa_air_opt_dp_track_i64(D0, Op, Args, Valtbl, PtrM, Srng) ->
    case ((Op =:= "l.load") andalso
        (is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_pairp(al_cdr(al_cdr(Args))) andalso
        (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type') andalso
        (al_str(xa_air_v_op_arg1(al_car(Args))) =:= "i64") andalso
        (xa_air_v_op_tag(al_car(al_cdr(Args))) =:= var) andalso
        (xa_air_v_op_tag(al_nth(2, Args)) =:= 'imm-i')) of
        true -> V = xa_air_v_op_arg1(al_car(al_cdr(Args))),
        Rv = xa_air_opt_dp_ref_get(V, PtrM),
        Off = xa_air_v_op_arg1(al_nth(2, Args)),
        case (not al_truthy(xa_air_v_type_is_p(xa_air_v_val_type(V, Valtbl), "val"))) of
            true -> nil;
            false -> case (Off =:= -5) of
                true -> al_cons(al_put(PtrM, ("hdr:" ++ D0), Rv), Srng);
                false -> case ((Off =:= 3) andalso
                    (((al_len(PtrM) > 0) andalso
                            (maps:is_key(("s104:" ++ V), PtrM) orelse maps:is_key(("s104:" ++ Rv), PtrM))) orelse
                        al_truthy(xa_air_opt_l_sr_len_load_fit61_p(Args, Valtbl)))) of
                    true -> al_cons(PtrM, al_put(Srng, D0, al_cons(0, 1152921504606846975)));
                    false -> case ((Off =:= 6) andalso al_truthy(xa_air_opt_l_sr_len_load_fit61_p(Args, Valtbl))) of
                        true -> al_cons(PtrM, al_put(Srng, D0, al_cons(0, 1152921504606846975)));
                        false -> nil
                    end
                end
            end
        end;
        false -> case ((Op =:= "l.and") andalso
            (al_len(PtrM) > 0) andalso
            (is_list(Args) andalso Args =/= []) andalso
            al_pairp(al_cdr(Args))) of
            true -> A = al_car(Args),
            B = al_car(al_cdr(Args)),
            Ta = xa_air_v_op_tag(A),
            Tb = xa_air_v_op_tag(B),
            Hn = case ((Ta =:= var) andalso (Tb =:= 'imm-i') andalso (xa_air_v_op_arg1(B) =:= 248)) of
                true -> xa_air_v_op_arg1(A);
                false -> case ((Tb =:= var) andalso (Ta =:= 'imm-i') andalso (xa_air_v_op_arg1(A) =:= 248)) of
                    true -> xa_air_v_op_arg1(B);
                    false -> nil
                end
            end,
            V_1 = case (Hn =:= nil orelse Hn =:= []) of
                true -> nil;
                false -> maps:get(("hdr:" ++ Hn), PtrM, nil)
            end,
            case (V_1 =:= nil orelse V_1 =:= []) of
                true -> nil;
                false -> al_cons(al_put(PtrM, ("sub:" ++ D0), V_1), Srng)
            end;
            false -> case ((Op =:= "l.shl") andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                (xa_air_v_op_tag(al_car(al_cdr(Args))) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_car(al_cdr(Args))) =:= 3) andalso
                al_truthy(xa_air_opt_dp_srng_fit61_p(xa_air_v_op_arg1(al_car(Args)), Srng))) of
                true -> al_cons(al_put(PtrM, ("shl3:" ++ D0), xa_air_v_op_arg1(al_car(Args))), Srng);
                false -> nil
            end
        end
    end.

%% Records `s104:<v>` in dom-prop `ptr-m` along the edge where `(hdr & 248)` equals a fixed-length vector subtag.
xa_air_opt_dp_sub104_edge(Cinfo, PtrM) ->
    case ((al_len(PtrM) =:= 0) orelse (not (is_list(Cinfo) andalso Cinfo =/= []))) of
        true -> PtrM;
        false ->
            A = al_nth(1, Cinfo),
            B = al_nth(2, Cinfo),
            Ta = xa_air_v_op_tag(A),
            Tb = xa_air_v_op_tag(B),
            Sn = case ((Ta =:= var) andalso
                (Tb =:= 'imm-i') andalso
                al_truthy(xa_air_opt_dp_vec_subtag_p(xa_air_v_op_arg1(B)))) of
                true -> xa_air_v_op_arg1(A);
                false -> case ((Tb =:= var) andalso
                    (Ta =:= 'imm-i') andalso
                    al_truthy(xa_air_opt_dp_vec_subtag_p(xa_air_v_op_arg1(A)))) of
                    true -> xa_air_v_op_arg1(B);
                    false -> nil
                end
            end,
            V = case (Sn =:= nil orelse Sn =:= []) of
                true -> nil;
                false -> maps:get(("sub:" ++ Sn), PtrM, nil)
            end,
            case (V =:= nil orelse V =:= []) of
                true -> PtrM;
                false -> al_put(PtrM, ("s104:" ++ V), true)
            end
    end.

%% True when `blks[b..nb)` has a post-DCE empty `(jump _)` passthrough or same-target `(br _ T T)` worth cascading.
% -spec xa_air_opt_l_can_cascade_p(list(), integer(), integer()) -> any().
xa_air_opt_l_can_cascade_p(Blks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                al_truthy(begin
                    Top = al_str(xa_air_term_op(Tm)),
                    case ((al_len(xa_air_blk_insts(Blk)) =:= 0) andalso (Top =:= "jump")) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (Top =:= "br") of
                                true ->
                                    begin
                                        As = xa_air_term_args(Tm),
                                        ((is_list(As) andalso As =/= []) andalso
                                            al_pairp(al_cdr(As)) andalso
                                            al_pairp(al_cdr(al_cdr(As))) andalso
                                            (al_nth(1, As) =:= al_nth(2, As)))
                                    end;
                                false -> nil
                            end
                    end
                end)) of
                true -> true;
                false -> xa_air_opt_l_can_cascade_p(Blks, al_wrap((B + 1)), Nb)
            end
    end.

%% Runs up to `rem` quick post-DCE jump-thread/prune/DCE cleanup rounds to cascade collapsed dead-branch blocks.
% -spec xa_air_opt_l_post_dce_cascade(any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_l_post_dce_cascade(Blks, Blkidx, Chg, HasHnd, HasHcase, Rem) ->
    case (Rem =< 0) of
        true -> [Blks, Blkidx, Chg];
        false ->
            Tr = xa_air_opt_l_jump_thread_core_opt(Blks, HasHcase),
            case al_null(al_cdr(Tr)) of
                true -> [Blks, Blkidx, Chg];
                false ->
                    Pr = xa_air_opt_prune_unreachable_with_rpo(al_car(Tr), Blkidx, nil),
                    Dr = xa_air_opt_dce_after_prune(
                        Pr,
                        case HasHnd of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> HasHcase end
                    ),
                    xa_air_opt_l_post_dce_cascade(al_car(Dr), al_nth(1, Pr), true, HasHnd, HasHcase, al_wrap((Rem - 1)))
            end
    end.

%% True when `v` is an exact signed 32-bit integer immediate encodable in x86-64 `tc_store_imm` (op 150).
% local
xa_be_x64_ovf_i32_p(V) ->
    (is_number(V) andalso (not is_float(V)) andalso (V >= -2147483648) andalso (V =< 2147483647)).

%% Delete any `[rbp+k]` entry in `m` whose 8-byte range overlaps `[off, off+8)`.
% local
xa_be_x64_ovf_del_overlap(Keys, Off, M) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> M;
        false ->
            K = al_car(Keys),
            D = al_wrap((K - Off)),
            xa_be_x64_ovf_del_overlap(
                al_cdr(Keys),
                Off,
                case ((D > -8) andalso (D < 8)) of
                    true -> maps:remove(K, M);
                    false -> M
                end
            )
    end.

%% Collect all local label definitions `(0 lbl)` in `xs` into map `defs`.
% local
xa_be_x64_ovf_collect_defs(Xs, Defs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Defs;
        false ->
            Ins = al_car(Xs),
            xa_be_x64_ovf_collect_defs(
                al_cdr(Xs),
                case (al_car(Ins) =:= 0) of
                    true -> al_put(Defs, al_nth(1, Ins), true);
                    false -> Defs
                end
            )
    end.

%% True when `(7 tgt)` or `(9 tgt)` targets an external symbol that never reads `r11` as a live input.
xa_be_x64_r11_ext_clobber_p(Tgt, Defs) ->
    (is_list(Tgt) andalso
        (not maps:is_key(Tgt, Defs)) andalso
        (not (Tgt =:= "rt_tail_guard")) andalso
        (not (Tgt =:= "rt_tail_guard_chk")) andalso
        (string_find(Tgt, "_r11", 0) < 0)).

%% True when `r11` (scratch reg 11) is provably dead at the head of `xs` (overwritten or clobbered before any read).
% local
xa_be_x64_r11_dead_at_p(Xs, Defs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 2) andalso (al_nth(1, Ins) =:= 11) andalso (not (al_nth(2, Ins) =:= 11))) of
                true -> true;
                false -> case ((Op =:= 1) andalso (al_nth(1, Ins) =:= 11) andalso (not (al_nth(2, Ins) =:= 11))) of
                    true -> true;
                    false -> case (((Op =:= 4) orelse (Op =:= 70)) andalso (al_nth(1, Ins) =:= 11)) of
                        true -> true;
                        false -> case (Op =:= 21) of
                            true -> true;
                            false -> case ((Op =:= 9) orelse (Op =:= 7)) of
                                true -> xa_be_x64_r11_ext_clobber_p(al_nth(1, Ins), Defs);
                                false -> case ((Op =:= 150) orelse
                                    ((Op =:= 1) andalso (not (al_nth(2, Ins) =:= 11))) orelse
                                    ((Op =:= 2) andalso (not (al_nth(1, Ins) =:= 11)) andalso (not (al_nth(2, Ins) =:= 11))) orelse
                                    ((Op =:= 4) andalso (not (al_nth(1, Ins) =:= 11))) orelse
                                    ((Op =:= 70) andalso (not (al_nth(1, Ins) =:= 11))) orelse
                                    ((Op =:= 71) andalso (not (al_nth(2, Ins) =:= 11))) orelse
                                    ((Op =:= 3) andalso (not (al_nth(1, Ins) =:= 11)) andalso (not (al_nth(3, Ins) =:= 11))) orelse
                                    ((Op =:= 137) andalso (not (al_nth(1, Ins) =:= 11))) orelse
                                    ((Op =:= 31) andalso (not (al_nth(1, Ins) =:= 11))) orelse
                                    ((Op =:= 10) andalso (not (al_nth(1, Ins) =:= 11)))) of
                                    true -> xa_be_x64_r11_dead_at_p(al_cdr(Xs), Defs);
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Collect consecutive `(71 tc-off 11)` stores into `tc[512..]` at the head of `xs`, returning `(rev-offs . rest)`.
% local
xa_be_x64_ovf_take_r11_tcstores(Xs, Acc) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        al_truthy(begin
            Ins = al_car(Xs),
            ((al_car(Ins) =:= 71) andalso (al_nth(1, Ins) >= 512) andalso (al_nth(2, Ins) =:= 11))
        end)) of
        true -> xa_be_x64_ovf_take_r11_tcstores(al_cdr(Xs), al_cons(al_nth(1, al_car(Xs)), Acc));
        false -> al_cons(Acc, Xs)
    end.

%% Emit `(150 tc-off imm)` for each offset in reversed `offs`, prepending onto `acc`.
% local
xa_be_x64_ovf_emit_imm150s(Offs, Imm, Acc) ->
    case (Offs =:= nil orelse Offs =:= []) of
        true -> Acc;
        false -> xa_be_x64_ovf_emit_imm150s(al_cdr(Offs), Imm, al_cons([150, al_car(Offs), Imm], Acc))
    end.

%% Fail-closed check: true only when `ins` cannot modify `rbp` (reg 5), escape a frame address, or store into `[rbp-k]`.
% local
xa_be_x64_ovf_slot_safe_p(Op, Ins) ->
    U = xa_be_x64_lv_sc_rw_mask(Ins, 0),
    case ((Op =:= 2) andalso (al_nth(2, Ins) =:= 5)) of
        true -> (not (al_nth(1, Ins) =:= 5));
        false -> case ((U >= 0) andalso ((U band 32) =:= 0)) of
            true -> true;
            false -> case ((Op =:= 75) orelse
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
                (Op =:= 186) orelse
                (Op =:= 191) orelse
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
                true -> true;
                false -> case ((Op =:= 79) orelse
                    (Op =:= 81) orelse
                    (Op =:= 92) orelse
                    (Op =:= 95) orelse
                    (Op =:= 97) orelse
                    (Op =:= 114)) of
                    true -> (not (al_nth(2, Ins) =:= 5));
                    false -> case ((Op =:= 57) orelse
                        (Op =:= 58) orelse
                        (Op =:= 63) orelse
                        (Op =:= 64) orelse
                        (Op =:= 65) orelse
                        (Op =:= 66) orelse
                        (Op =:= 67) orelse
                        (Op =:= 80) orelse
                        (Op =:= 84) orelse
                        (Op =:= 93) orelse
                        (Op =:= 137) orelse
                        (Op =:= 138) orelse
                        (Op =:= 183) orelse
                        (Op =:= 207) orelse
                        (Op =:= 238)) of
                        true -> (not (al_nth(1, Ins) =:= 5));
                        false -> nil
                    end
                end
            end
        end
    end.

%% Straight-line scan folding caller `(2 11 5 off); (71 tc-off 11)+` directly into `(150 tc-off imm)+` when `[rbp+off]` holds `imm`.
% local
xa_be_x64_fwd_imm_ovf_loop(Xs, SafeSlotMin, Defs, RegM, SlotM, Acc, Chg) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> lists:reverse(Acc);
    false -> nil
end, Chg);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= 2) andalso
                (al_nth(1, Ins) =:= 11) andalso
                (al_nth(2, Ins) =:= 5) andalso
                maps:is_key(al_nth(3, Ins), SlotM)) of
                true -> Imm = maps:get(al_nth(3, Ins), SlotM, nil),
                Tk = xa_be_x64_ovf_take_r11_tcstores(R1, nil),
                Offs = al_car(Tk),
                Rest = al_cdr(Tk),
                case ((is_list(Offs) andalso Offs =/= []) andalso al_truthy(xa_be_x64_r11_dead_at_p(Rest, Defs))) of
                    true ->
                        xa_be_x64_fwd_imm_ovf_loop(
                            Rest,
                            SafeSlotMin,
                            Defs,
                            maps:remove(11, RegM),
                            SlotM,
                            xa_be_x64_ovf_emit_imm150s(lists:reverse(Offs), Imm, Acc),
                            true
                        );
                    false ->
                        xa_be_x64_fwd_imm_ovf_loop(
                            R1,
                            SafeSlotMin,
                            Defs,
                            al_put(RegM, 11, Imm),
                            SlotM,
                            al_cons(Ins, Acc),
                            Chg
                        )
                end;
                false -> case ((Op =:= 142) andalso
                    (al_nth(1, Ins) =:= 5) andalso
                    (al_nth(2, Ins) < 0) andalso
                    (al_nth(2, Ins) >= SafeSlotMin)) of
                    true -> Off = al_nth(2, Ins),
                    Imm_1 = al_nth(3, Ins),
                    Sm0 = xa_be_x64_ovf_del_overlap(maps:keys(SlotM), Off, SlotM),
                    Sm1 = case al_truthy(xa_be_x64_ovf_i32_p(Imm_1)) of
                        true -> al_put(Sm0, Off, Imm_1);
                        false -> Sm0
                    end,
                    xa_be_x64_fwd_imm_ovf_loop(R1, SafeSlotMin, Defs, RegM, Sm1, al_cons(Ins, Acc), Chg);
                    false -> case ((Op =:= 3) andalso
                        (al_nth(1, Ins) =:= 5) andalso
                        (al_nth(2, Ins) < 0) andalso
                        (al_nth(2, Ins) >= SafeSlotMin)) of
                        true -> Off_1 = al_nth(2, Ins),
                        Src = al_nth(3, Ins),
                        Sm0_1 = xa_be_x64_ovf_del_overlap(maps:keys(SlotM), Off_1, SlotM),
                        Sm1_1 = case maps:is_key(Src, RegM) of
                            true -> al_put(Sm0_1, Off_1, maps:get(Src, RegM, nil));
                            false -> Sm0_1
                        end,
                        xa_be_x64_fwd_imm_ovf_loop(R1, SafeSlotMin, Defs, RegM, Sm1_1, al_cons(Ins, Acc), Chg);
                        false -> case ((Op =:= 4) andalso (not (al_nth(1, Ins) =:= 4)) andalso (not (al_nth(1, Ins) =:= 5))) of
                            true -> R = al_nth(1, Ins),
                            Imm_2 = al_nth(2, Ins),
                            Rm1 = case al_truthy(xa_be_x64_ovf_i32_p(Imm_2)) of
                                true -> al_put(RegM, R, Imm_2);
                                false -> maps:remove(R, RegM)
                            end,
                            xa_be_x64_fwd_imm_ovf_loop(R1, SafeSlotMin, Defs, Rm1, SlotM, al_cons(Ins, Acc), Chg);
                            false -> case ((Op =:= 163) andalso
                                (al_nth(1, Ins) =:= al_nth(2, Ins)) andalso
                                (not (al_nth(1, Ins) =:= 4)) andalso
                                (not (al_nth(1, Ins) =:= 5))) of
                                true -> xa_be_x64_fwd_imm_ovf_loop(
                                    R1,
                                    SafeSlotMin,
                                    Defs,
                                    al_put(RegM, al_nth(1, Ins), 0),
                                    SlotM,
                                    al_cons(Ins, Acc),
                                    Chg
                                );
                                false -> case ((Op =:= 71) orelse
                                    (Op =:= 150) orelse
                                    (((Op =:= 3) orelse (Op =:= 142)) andalso (not (al_nth(1, Ins) =:= 5)))) of
                                    true -> xa_be_x64_fwd_imm_ovf_loop(R1, SafeSlotMin, Defs, RegM, SlotM, al_cons(Ins, Acc), Chg);
                                    false -> case al_truthy(xa_be_x64_ovf_slot_safe_p(Op, Ins)) of
                                        true -> xa_be_x64_fwd_imm_ovf_loop(R1, SafeSlotMin, Defs, #{}, SlotM, al_cons(Ins, Acc), Chg);
                                        false -> xa_be_x64_fwd_imm_ovf_loop(R1, SafeSlotMin, Defs, #{}, #{}, al_cons(Ins, Acc), Chg)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Fold caller spilled-immediate overflow-arg loads directly into `(150 tc-off imm)` before dead-slot-stores runs.
xa_be_x64_fwd_imm_ovf_stores(Ir, SafeSlotMin) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse (SafeSlotMin >= 0)) of
        true -> Ir;
        false ->
            Defs = xa_be_x64_ovf_collect_defs(Ir, #{}),
            R = xa_be_x64_fwd_imm_ovf_loop(Ir, SafeSlotMin, Defs, #{}, #{}, nil, nil),
            case al_truthy(al_cdr(R)) of
                true -> al_car(R);
                false -> Ir
            end
    end.

%% True when `lbl` is a known noreturn runtime error/trap target that never returns to clobber `tc[512..]`.
% local
xa_be_x64_tc_ovf_noreturn_p(Lbl) ->
    (is_list(Lbl) andalso
        (not (Lbl =:= "rt_err_i64_msg")) andalso
        (((al_len(Lbl) > 7) andalso (al_sub(Lbl, 0, 7) =:= "rt_err_")) orelse
            (Lbl =:= "rt_prim_oob") orelse
            (Lbl =:= "rt_prim_oob_val") orelse
            (Lbl =:= "rt_div_zero") orelse
            (Lbl =:= "rt_sb_cap_err") orelse
            (Lbl =:= "rt_sb_stack_err") orelse
            (Lbl =:= "rt_sandbox_fuel_err") orelse
            (Lbl =:= "rt_gc_oom") orelse
            (Lbl =:= "rt_fatal_str") orelse
            (Lbl =:= "rt_b_error"))).

%% Fail-closed allowlist: returns nil only when `ins` either leaves `rbp` (reg 5) untouched or accesses it via
%% canonical prologue/epilogue (`push`/`pop`/`mov rbp,rsp`/`mov rsp,rbp`) or aligned 64-bit `[rbp-k]` load/store.
% local
xa_be_x64_tc_ovf_bad_rbp_op_p(Op, Ins) ->
    U = xa_be_x64_lv_sc_rw_mask(Ins, 0),
    (not al_truthy(case ((Ins =:= [18, 5]) orelse
    (Ins =:= [19, 5]) orelse
    (Ins =:= [1, 5, 4]) orelse
    (Ins =:= [1, 4, 5])) of
    true -> true;
    false -> case ((Op =:= 2) andalso (al_nth(2, Ins) =:= 5)) of
        true -> ((not (al_nth(1, Ins) =:= 5)) andalso
            (al_nth(3, Ins) < 0) andalso
            ((al_nth(3, Ins) band 7) =:= 0));
        false -> case ((Op =:= 3) andalso (al_nth(1, Ins) =:= 5)) of
            true -> ((not (al_nth(3, Ins) =:= 5)) andalso
                (al_nth(2, Ins) < 0) andalso
                ((al_nth(2, Ins) band 7) =:= 0));
            false -> case ((Op =:= 142) andalso (al_nth(1, Ins) =:= 5)) of
                true -> ((al_nth(2, Ins) < 0) andalso ((al_nth(2, Ins) band 7) =:= 0));
                false -> case ((U >= 0) andalso ((U band 32) =:= 0)) of
                    true -> true;
                    false -> case ((Op =:= 0) orelse
                        (Op =:= 5) orelse
                        (Op =:= 6) orelse
                        (Op =:= 7) orelse
                        (Op =:= 8) orelse
                        (Op =:= 9) orelse
                        (Op =:= 20) orelse
                        (Op =:= 21) orelse
                        (Op =:= 51) orelse
                        (Op =:= 52) orelse
                        (Op =:= 54) orelse
                        (Op =:= 55) orelse
                        (Op =:= 68) orelse
                        (Op =:= 75) orelse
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
                        (Op =:= 186) orelse
                        (Op =:= 191) orelse
                        (Op =:= 192) orelse
                        (Op =:= 193) orelse
                        (Op =:= 194) orelse
                        (Op =:= 195) orelse
                        ((Op >= 198) andalso (Op =< 206)) orelse
                        (Op =:= 208) orelse
                        (Op =:= 209) orelse
                        ((Op >= 212) andalso (Op =< 226)) orelse
                        (Op =:= 243) orelse
                        (Op =:= 244) orelse
                        (Op =:= 262) orelse
                        (Op =:= 264) orelse
                        (Op =:= 265)) of
                        true -> true;
                        false -> case ((Op =:= 18) orelse
                            (Op =:= 19) orelse
                            (Op =:= 57) orelse
                            (Op =:= 58) orelse
                            (Op =:= 63) orelse
                            (Op =:= 64) orelse
                            (Op =:= 65) orelse
                            (Op =:= 66) orelse
                            (Op =:= 67) orelse
                            (Op =:= 80) orelse
                            (Op =:= 84) orelse
                            (Op =:= 93) orelse
                            (Op =:= 96) orelse
                            (Op =:= 98) orelse
                            (Op =:= 115) orelse
                            (Op =:= 137) orelse
                            (Op =:= 138) orelse
                            (Op =:= 151) orelse
                            (Op =:= 183) orelse
                            (Op =:= 207) orelse
                            (Op =:= 238)) of
                            true -> (not (al_nth(1, Ins) =:= 5));
                            false -> case ((Op =:= 17) orelse
                                (Op =:= 79) orelse
                                (Op =:= 81) orelse
                                (Op =:= 92) orelse
                                (Op =:= 95) orelse
                                (Op =:= 97) orelse
                                (Op =:= 114)) of
                                true -> (not (al_nth(2, Ins) =:= 5));
                                false -> case ((Op =:= 29) orelse
                                    (Op =:= 30) orelse
                                    (Op =:= 69) orelse
                                    (Op =:= 78) orelse
                                    (Op =:= 139) orelse
                                    (Op =:= 189)) of
                                    true -> ((not (al_nth(1, Ins) =:= 5)) andalso (not (al_nth(2, Ins) =:= 5)));
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end
end)).

%% Build CFG adjacency map `lbl -> succ-lbls` for local labels in `ir` to prove true acyclicity (cold-to-epilogue jumps ok).
% local
xa_be_x64_tc_ovf_cfg_build(Xs, CurLbl, Defs, SuccsM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> SuccsM;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case (Op =:= 0) of
                true -> Nlbl = al_nth(1, Ins),
                Sm1 = case (CurLbl =:= nil orelse CurLbl =:= []) of
                    true -> SuccsM;
                    false -> al_put(SuccsM, CurLbl, al_cons(Nlbl, maps:get(CurLbl, SuccsM, nil)))
                end,
                xa_be_x64_tc_ovf_cfg_build(R1, Nlbl, Defs, Sm1);
                false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                    true -> Tgt = al_nth(2, Ins),
                    Sm1_1 = case ((not (CurLbl =:= nil orelse CurLbl =:= [])) andalso maps:is_key(Tgt, Defs)) of
                        true -> al_put(SuccsM, CurLbl, al_cons(Tgt, maps:get(CurLbl, SuccsM, nil)));
                        false -> SuccsM
                    end,
                    xa_be_x64_tc_ovf_cfg_build(R1, CurLbl, Defs, Sm1_1);
                    false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                        true -> Tgt_1 = al_nth(1, Ins),
                        Sm1_2 = case ((not (CurLbl =:= nil orelse CurLbl =:= [])) andalso maps:is_key(Tgt_1, Defs)) of
                            true -> al_put(SuccsM, CurLbl, al_cons(Tgt_1, maps:get(CurLbl, SuccsM, nil)));
                            false -> SuccsM
                        end,
                        xa_be_x64_tc_ovf_cfg_build(R1, nil, Defs, Sm1_2);
                        false -> case ((Op =:= 21) orelse (Op =:= 9)) of
                            true -> xa_be_x64_tc_ovf_cfg_build(R1, nil, Defs, SuccsM);
                            false -> xa_be_x64_tc_ovf_cfg_build(R1, CurLbl, Defs, SuccsM)
                        end
                    end
                end
            end
    end.

%% Iterative three-color DFS (1=gray, 2=black) verifying a local IR CFG has zero cycles.
% local
xa_be_x64_tc_ovf_dfs(Stk, Color, SuccsM) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(true, Color);
        false ->
            Top = al_car(Stk),
            U = al_car(Top),
            Rem = al_cdr(Top),
            case (Rem =:= nil orelse Rem =:= []) of
                true -> xa_be_x64_tc_ovf_dfs(al_cdr(Stk), al_put(Color, U, 2), SuccsM);
                false ->
                    V = al_car(Rem),
                    Nstk = al_cons(al_cons(U, al_cdr(Rem)), al_cdr(Stk)),
                    Vc = maps:get(V, Color, nil),
                    case (Vc =:= 1) of
                        true -> al_cons(nil, Color);
                        false -> case (Vc =:= 2) of
                            true -> xa_be_x64_tc_ovf_dfs(Nstk, Color, SuccsM);
                            false -> xa_be_x64_tc_ovf_dfs(
                                al_cons(al_cons(V, maps:get(V, SuccsM, nil)), Nstk),
                                al_put(Color, V, 1),
                                SuccsM
                            )
                        end
                    end
            end
    end.

%% Run three-color cycle detection across all local labels in `ks`.
% local
xa_be_x64_tc_ovf_acyclic_p(Ks, Color, SuccsM) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case (not al_null(maps:get(al_car(Ks), Color, nil))) of
            true -> xa_be_x64_tc_ovf_acyclic_p(al_cdr(Ks), Color, SuccsM);
            false -> U = al_car(Ks),
            R = xa_be_x64_tc_ovf_dfs([al_cons(U, maps:get(U, SuccsM, nil))], al_put(Color, U, 1), SuccsM),
            case al_null(al_car(R)) of
                true -> nil;
                false -> xa_be_x64_tc_ovf_acyclic_p(al_cdr(Ks), al_cdr(R), SuccsM)
            end
        end
    end.

%% Whole-function safety scan for acyclic call-free uncounted direct-TC overflow-arg reads; returns `(defs ref-lbls wr-cnt bad-slot)` or nil.
% local
xa_be_x64_tc_ovf_scan(Xs, SeenLbls, RefLbls, WrCnt, BadSlot, HasOvf) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case al_truthy(HasOvf) of
                true -> [SeenLbls, RefLbls, WrCnt, BadSlot];
                false -> nil
            end;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 53) orelse (Op =:= 59) orelse (Op =:= 60) orelse (Op =:= 177) orelse (Op =:= 178)) of
                true -> nil;
                false -> case ((Op =:= 9) andalso (not al_truthy(xa_be_x64_tc_ovf_noreturn_p(al_nth(1, Ins))))) of
                    true -> nil;
                    false -> case (((Op =:= 71) orelse (Op =:= 150)) andalso (al_nth(1, Ins) >= 512)) of
                        true -> nil;
                        false -> case ((Op =:= 70) andalso (al_nth(2, Ins) =:= 0)) of
                            true -> nil;
                            false -> case al_truthy(xa_be_x64_tc_ovf_bad_rbp_op_p(Op, Ins)) of
                                true -> nil;
                                false -> case (Op =:= 0) of
                                    true -> xa_be_x64_tc_ovf_scan(
                                        al_cdr(Xs),
                                        al_put(SeenLbls, al_nth(1, Ins), true),
                                        RefLbls,
                                        WrCnt,
                                        BadSlot,
                                        HasOvf
                                    );
                                    false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                                        true -> xa_be_x64_tc_ovf_scan(
                                            al_cdr(Xs),
                                            SeenLbls,
                                            al_put(RefLbls, al_nth(2, Ins), true),
                                            WrCnt,
                                            BadSlot,
                                            HasOvf
                                        );
                                        false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                                            true -> xa_be_x64_tc_ovf_scan(
                                                al_cdr(Xs),
                                                SeenLbls,
                                                al_put(RefLbls, al_nth(1, Ins), true),
                                                WrCnt,
                                                BadSlot,
                                                HasOvf
                                            );
                                            false -> case ((Op =:= 70) andalso (al_nth(2, Ins) >= 512)) of
                                                true -> xa_be_x64_tc_ovf_scan(al_cdr(Xs), SeenLbls, RefLbls, WrCnt, BadSlot, true);
                                                false -> case ((Op =:= 3) andalso (al_nth(1, Ins) =:= 5) andalso (al_nth(2, Ins) < 0)) of
                                                    true -> Disp = al_nth(2, Ins),
                                                    case (not ((Disp band 7) =:= 0)) of
                                                        true -> nil;
                                                        false ->
                                                            Prev = maps:get(Disp, WrCnt, nil),
                                                            xa_be_x64_tc_ovf_scan(
                                                                al_cdr(Xs),
                                                                SeenLbls,
                                                                RefLbls,
                                                                al_put(WrCnt, Disp, case (Prev =:= nil orelse Prev =:= []) of
                                                                    true -> 1;
                                                                    false -> al_wrap((Prev + 1))
                                                                end),
                                                                BadSlot,
                                                                HasOvf
                                                            )
                                                    end;
                                                    false -> case ((Op =:= 2) andalso (al_nth(2, Ins) =:= 5) andalso (al_nth(3, Ins) < 0)) of
                                                        true -> case (not ((al_nth(3, Ins) band 7) =:= 0)) of
                                                            true -> nil;
                                                            false -> xa_be_x64_tc_ovf_scan(al_cdr(Xs), SeenLbls, RefLbls, WrCnt, BadSlot, HasOvf)
                                                        end;
                                                        false -> case ((Op =:= 142) andalso (al_nth(1, Ins) =:= 5) andalso (al_nth(2, Ins) < 0)) of
                                                            true -> xa_be_x64_tc_ovf_scan(
                                                                al_cdr(Xs),
                                                                SeenLbls,
                                                                RefLbls,
                                                                WrCnt,
                                                                al_put(BadSlot, al_nth(2, Ins), true),
                                                                HasOvf
                                                            );
                                                            false -> xa_be_x64_tc_ovf_scan(al_cdr(Xs), SeenLbls, RefLbls, WrCnt, BadSlot, HasOvf)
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

%% Walk the straight-line entry dominator prefix to map single-write `[rbp+disp]` overflow-arg spill slots to `tc[off]`.
% local
xa_be_x64_tc_ovf_find_slots(Xs, RefLbls, WrCnt, BadSlot, RegM, SlotM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> SlotM;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 9) orelse (Op =:= 21)) of
                true -> SlotM;
                false -> case ((Op =:= 0) andalso maps:is_key(al_nth(1, Ins), RefLbls)) of
                    true -> SlotM;
                    false -> case ((Op =:= 70) andalso (al_nth(2, Ins) >= 512)) of
                        true -> xa_be_x64_tc_ovf_find_slots(
                            al_cdr(Xs),
                            RefLbls,
                            WrCnt,
                            BadSlot,
                            al_put(RegM, al_nth(1, Ins), al_nth(2, Ins)),
                            SlotM
                        );
                        false -> case ((Op =:= 2) andalso (al_nth(2, Ins) =:= 5) andalso maps:is_key(al_nth(3, Ins), SlotM)) of
                            true -> xa_be_x64_tc_ovf_find_slots(
                                al_cdr(Xs),
                                RefLbls,
                                WrCnt,
                                BadSlot,
                                al_put(RegM, al_nth(1, Ins), maps:get(al_nth(3, Ins), SlotM, nil)),
                                SlotM
                            );
                            false -> case (Op =:= 1) of
                                true -> Dst = al_nth(1, Ins),
                                Src = al_nth(2, Ins),
                                Rm1 = case maps:is_key(Src, RegM) of
                                    true -> al_put(RegM, Dst, maps:get(Src, RegM, nil));
                                    false -> maps:remove(Dst, RegM)
                                end,
                                xa_be_x64_tc_ovf_find_slots(al_cdr(Xs), RefLbls, WrCnt, BadSlot, Rm1, SlotM);
                                false -> case ((Op =:= 3) andalso (al_nth(1, Ins) =:= 5) andalso (al_nth(2, Ins) < 0)) of
                                    true -> Disp = al_nth(2, Ins),
                                    Src_1 = al_nth(3, Ins),
                                    Sm1 = case ((not maps:is_key(Disp, BadSlot)) andalso
                                        (maps:get(Disp, WrCnt, nil) =:= 1) andalso
                                        maps:is_key(Src_1, RegM)) of
                                        true -> al_put(SlotM, Disp, maps:get(Src_1, RegM, nil));
                                        false -> SlotM
                                    end,
                                    xa_be_x64_tc_ovf_find_slots(al_cdr(Xs), RefLbls, WrCnt, BadSlot, RegM, Sm1);
                                    false -> case ((Op =:= 0) orelse
                                        (Op =:= 5) orelse
                                        (Op =:= 6) orelse
                                        (Op =:= 10) orelse
                                        (Op =:= 22) orelse
                                        (Op =:= 28) orelse
                                        (Op =:= 150) orelse
                                        (Op =:= 71) orelse
                                        (Op =:= 18) orelse
                                        (Op =:= 20) orelse
                                        (Op =:= 142) orelse
                                        (Op =:= 3)) of
                                        true -> xa_be_x64_tc_ovf_find_slots(al_cdr(Xs), RefLbls, WrCnt, BadSlot, RegM, SlotM);
                                        false -> case ((Op =:= 2) orelse
                                            (Op =:= 4) orelse
                                            (Op =:= 11) orelse
                                            (Op =:= 12) orelse
                                            (Op =:= 16) orelse
                                            (Op =:= 70) orelse
                                            ((Op >= 23) andalso (Op =< 27)) orelse
                                            ((Op >= 31) andalso (Op =< 36)) orelse
                                            (Op =:= 137) orelse
                                            (Op =:= 163)) of
                                            true -> xa_be_x64_tc_ovf_find_slots(
                                                al_cdr(Xs),
                                                RefLbls,
                                                WrCnt,
                                                BadSlot,
                                                maps:remove(al_nth(1, Ins), RegM),
                                                SlotM
                                            );
                                            false -> xa_be_x64_tc_ovf_find_slots(al_cdr(Xs), RefLbls, WrCnt, BadSlot, #{}, SlotM)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Drop single-write entry copies into `slot-m` and rewrite every `[rbp+disp]` read directly to `(70 dst off)`.
% local
xa_be_x64_tc_ovf_rewrite(Xs, SlotM, LblM, Defs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= 70) andalso
                (al_nth(1, Ins) =:= 11) andalso
                (al_nth(2, Ins) >= 512) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                al_truthy(begin
                    N1 = al_car(R1),
                    ((al_car(N1) =:= 3) andalso
                        (al_nth(1, N1) =:= 5) andalso
                        (al_nth(3, N1) =:= 11) andalso
                        maps:is_key(al_nth(2, N1), SlotM))
                end) andalso
                (al_truthy(xa_be_x64_r11_dead_at_p(al_cdr(R1), Defs)) orelse
                    al_truthy(xa_be_x64_r11_dead_cfg_p(al_cdr(R1), LblM, Defs)))) of
                true -> xa_be_x64_tc_ovf_rewrite(al_cdr(R1), SlotM, LblM, Defs, Acc);
                false -> case ((Op =:= 3) andalso (al_nth(1, Ins) =:= 5) andalso maps:is_key(al_nth(2, Ins), SlotM)) of
                    true -> xa_be_x64_tc_ovf_rewrite(R1, SlotM, LblM, Defs, Acc);
                    false -> case ((Op =:= 2) andalso (al_nth(2, Ins) =:= 5) andalso maps:is_key(al_nth(3, Ins), SlotM)) of
                        true -> xa_be_x64_tc_ovf_rewrite(
                            R1,
                            SlotM,
                            LblM,
                            Defs,
                            al_cons([70, al_nth(1, Ins), maps:get(al_nth(3, Ins), SlotM, nil)], Acc)
                        );
                        false -> xa_be_x64_tc_ovf_rewrite(R1, SlotM, LblM, Defs, al_cons(Ins, Acc))
                    end
                end
            end
    end.

%% Eliminate eager `tc[512..] -> [rbp-k]` prologue/entry copies in acyclic call-free uncounted functions via direct `tc_load` (op 70).
xa_be_x64_tc_ovf_leaf_fwd(Ir) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> Ir;
        false ->
            Sc = xa_be_x64_tc_ovf_scan(Ir, #{}, #{}, #{}, #{}, nil),
            case (Sc =:= nil orelse Sc =:= []) of
                true -> Ir;
                false ->
                    Defs = al_nth(0, Sc),
                    SuccsM = xa_be_x64_tc_ovf_cfg_build(Ir, nil, Defs, #{}),
                    case (not al_truthy(xa_be_x64_tc_ovf_acyclic_p(maps:keys(Defs), #{}, SuccsM))) of
                        true -> Ir;
                        false ->
                            SlotM = xa_be_x64_tc_ovf_find_slots(Ir, al_nth(1, Sc), al_nth(2, Sc), al_nth(3, Sc), #{}, #{}),
                            case (al_len(SlotM) =:= 0) of
                                true -> Ir;
                                false -> xa_be_x64_tc_ovf_rewrite(Ir, SlotM, xa_be_x64_tc_ovf_lbl_tails(Ir), Defs, nil)
                            end
                    end
            end
    end.

%% Map each entry parameter name of `params` to its 0-based index (excluding params already annotated `"fix"`).
% local
% -spec xa_air_ipa_fix_pidx_map(any(), integer(), any()) -> any().
xa_air_ipa_fix_pidx_map(Params, Idx, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            P = al_car(Params),
            Nm = xa_air_v_param_name(P),
            Ty = al_str(xa_air_v_param_type(P)),
            Pf = xa_air_v_param_facts(P),
            xa_air_ipa_fix_pidx_map(
                al_cdr(Params),
                al_wrap((Idx + 1)),
                case ((Ty =:= "val") andalso (not al_truthy(xa_air_v_has_fact_p(Pf, "fix")))) of
                    true -> al_put(Acc, Nm, Idx);
                    false -> Acc
                end
            )
    end.

%% Scan entry block instructions for `(h.check (kind fix) (var p))` guards, returning map `param-idx -> t`.
% local
% -spec xa_air_ipa_fix_scan_entry(any(), integer(), integer(), any(), any()) -> any().
xa_air_ipa_fix_scan_entry(Insts, I, N, PidxM, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Nacc = case ((Op =:= "h.check") andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-kind') andalso
                (xa_air_v_op_arg1(al_car(Args)) =:= "fix") andalso
                (xa_air_v_op_tag(al_car(al_cdr(Args))) =:= var)) of
                true ->
                    Idx = maps:get(xa_air_v_op_arg1(al_car(al_cdr(Args))), PidxM, nil),
                    case (Idx =:= nil orelse Idx =:= []) of
                        true -> Acc;
                        false -> al_put(Acc, Idx, true)
                    end;
                false -> Acc
            end,
            xa_air_ipa_fix_scan_entry(Insts, al_wrap((I + 1)), N, PidxM, Nacc)
    end.

%% Collect pure single-return candidates with `>= 2` entry `h.check fix` param guards and zero entry predecessors into `fn-name -> (fn . fix-idx-m)`.
% local
xa_air_ipa_fix_cands(Funcs, Acc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Funcs),
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            Blkidx = xa_air_fn_blkidx(Fn),
            Nacc = case (al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(Fn), "loop-opt")) andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "opt-size"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "wasm-compact"))) andalso
                (xa_list_len(xa_air_fn_rets(Fn)) =:= 1) andalso
                (Nb >= 1) andalso
                (not (Blkidx =:= nil orelse Blkidx =:= [])) andalso
                (not al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(Fn))) andalso
                (not al_truthy(xa_air_ipa_has_handler_p(Blks, 0, Nb))) andalso
                (not al_truthy(xa_air_opt_h_inline_entry_has_pred_p(Blks, 0, Nb, Blkidx)))) of
                true ->
                    Blk0 = al_at(Blks, 0),
                    PidxM = xa_air_ipa_fix_pidx_map(xa_air_blk_params(Blk0), 0, #{}),
                    MinFix = case (al_len(PidxM) > 6) of
                        true -> 1;
                        false -> 2
                    end,
                    Insts = xa_air_blk_insts(Blk0),
                    Fm = case (al_len(PidxM) < MinFix) of
                        true -> #{};
                        false -> xa_air_ipa_fix_scan_entry(Insts, 0, al_len(Insts), PidxM, #{})
                    end,
                    case (al_len(Fm) >= MinFix) of
                        true -> al_put(Acc, xa_air_fn_name(Fn), al_cons(Fn, Fm));
                        false -> Acc
                    end;
                false -> Acc
            end,
            xa_air_ipa_fix_cands(al_cdr(Funcs), Nacc)
    end.

%% Check whether every incoming edge operand in `edges` at param slot `pos` satisfies `xa-air-ipa-fix-op-p`.
% local
% -spec xa_air_ipa_fix_edges_ok_p(any(), integer(), any(), any(), any(), integer()) -> any().
xa_air_ipa_fix_edges_ok_p(Edges, Pos, Blks, Vt, IncM, Fuel) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> true;
        false -> case al_truthy(begin
            Args = al_car(Edges),
            case (Pos < xa_list_len(Args)) of
                true ->
                    xa_air_ipa_fix_op_p(al_nth(Pos, Args), Blks, Vt, IncM, Fuel);
                false -> nil
            end
        end) of
            true -> xa_air_ipa_fix_edges_ok_p(al_cdr(Edges), Pos, Blks, Vt, IncM, Fuel);
            false -> nil
        end
    end.

%% Find 0-based index of `nm` in block parameter list `bparams`, or -1 if absent.
% local
% -spec xa_air_ipa_fix_bp_pos(any(), any(), integer()) -> any().
xa_air_ipa_fix_bp_pos(Bparams, Nm, I) ->
    case (Bparams =:= nil orelse Bparams =:= []) of
        true -> -1;
        false -> case (xa_air_v_param_name(al_car(Bparams)) =:= Nm) of
            true -> I;
            false -> xa_air_ipa_fix_bp_pos(al_cdr(Bparams), Nm, al_wrap((I + 1)))
        end
    end.

%% True when `opnd` is provably `"fix"` in `caller` (fixnum immediate, `"fix"` fact, fix-producing op, or all-fix phi).
% local
% -spec xa_air_ipa_fix_op_p(any(), any(), any(), any(), integer()) -> any().
xa_air_ipa_fix_op_p(Opnd, Blks, Vt, IncM, Fuel) ->
    Tag = xa_air_v_op_tag(Opnd),
    case (Tag =:= 'imm-i') of
        true -> V = xa_air_v_op_arg1(Opnd),
        case is_number(V) of
            true ->
                case (not is_float(V)) of true -> xa_air_l_fixnum_fits(V); false -> nil end;
            false -> nil
        end;
        false -> case (Tag =:= var) of
            true -> Vn = xa_air_v_op_arg1(Opnd),
            Ve = maps:get(Vn, Vt, nil),
            case (Ve =:= nil orelse Ve =:= []) of
                true -> nil;
                false -> case al_truthy(xa_air_v_has_fact_p(al_nth(2, Ve), "fix")) of
                    true -> true;
                    false -> case ((al_nth(3, Ve) >= 0) andalso (al_nth(4, Ve) >= 0)) of
                        true -> Ins = al_at(xa_air_blk_insts(al_at(Blks, al_nth(3, Ve))), al_nth(4, Ve)),
                        Op = al_str(xa_air_inst_op(Ins)),
                        Args = xa_air_inst_args(Ins),
                        ((xa_air_opt_h_def_proven_fact(Op, Args) =:= "fix") orelse
                            ((Op =:= "h.check") andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-kind') andalso
                                (xa_air_v_op_arg1(al_car(Args)) =:= "fix")));
                        false -> case ((Fuel > 0) andalso (al_nth(3, Ve) > 0) andalso (al_nth(4, Ve) < 0)) of
                            true -> Blk = al_at(Blks, al_nth(3, Ve)),
                            Pos = xa_air_ipa_fix_bp_pos(xa_air_blk_params(Blk), Vn, 0),
                            Eds = maps:get(xa_air_blk_name(Blk), IncM, nil),
                            case (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) of
                                true ->
                                    case (Pos >= 0) of
                                        true ->
                                            case (is_list(Eds) andalso Eds =/= []) of
                                                true ->
                                                    xa_air_ipa_fix_edges_ok_p(Eds, Pos, Blks, Vt, IncM, al_wrap((Fuel - 1)));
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
            end;
            false -> nil
        end
    end.

%% True when every argument index in `fix-idx-m` of `cargs` is provably `"fix"` in `caller`.
% -spec xa_air_ipa_fix_args_ok_p(any(), integer(), any(), any(), any(), any()) -> any().
xa_air_ipa_fix_args_ok_p(Cargs, Idx, FixIdxM, Blks, Vt, IncM) ->
    case (Cargs =:= nil orelse Cargs =:= []) of
        true -> true;
        false -> case (maps:is_key(Idx, FixIdxM) andalso
            (not al_truthy(xa_air_ipa_fix_op_p(al_car(Cargs), Blks, Vt, IncM, 2)))) of
            true -> nil;
            false -> xa_air_ipa_fix_args_ok_p(al_cdr(Cargs), al_wrap((Idx + 1)), FixIdxM, Blks, Vt, IncM)
        end
    end.

%% Annotate entry parameters whose index is in `fix-idx-m` with `"fix"` fact.
% local
% -spec xa_air_ipa_fix_add_pfacts(any(), integer(), any(), any()) -> any().
xa_air_ipa_fix_add_pfacts(Params, Idx, FixIdxM, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Params),
            Nm = xa_air_v_param_name(P),
            Ty = xa_air_v_param_type(P),
            Pf = xa_air_v_param_facts(P),
            Np = case (maps:is_key(Idx, FixIdxM) andalso (not al_truthy(xa_air_v_has_fact_p(Pf, "fix")))) of
                true -> [Nm, Ty, al_cons("fix", Pf)];
                false -> P
            end,
            xa_air_ipa_fix_add_pfacts(al_cdr(Params), al_wrap((Idx + 1)), FixIdxM, al_cons(Np, Acc))
    end.

%% Allocate a readable fixnum-specialized worker name `<base>__fx` (or `<base>__fx_<id>` on collision in `fm`).
% -spec xa_air_ipa_fix_fresh_name(any(), integer(), any()) -> any().
xa_air_ipa_fix_fresh_name(Base, Id, Fm) ->
    Cand = case (Id =:= 0) of
        true -> (Base ++ "__fx");
        false -> (Base ++ ("__fx_" ++ al_str(Id)))
    end,
    case maps:is_key(Cand, Fm) of
        true -> xa_air_ipa_fix_fresh_name(Base, al_wrap((Id + 1)), Fm);
        false -> Cand
    end.

%% Clone `fn` into a private specialized worker `new-name` with `"fix"` facts on all checked entry parameters.
xa_air_ipa_fix_make_clone(Fn, FixIdxM, NewName) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    Blk0 = al_at(Blks, 0),
    Nparams = xa_air_ipa_fix_add_pfacts(xa_air_blk_params(Blk0), 0, FixIdxM, nil),
    Nblk0 = xa_air_mk_blk(
        0,
        xa_air_blk_name(Blk0),
        Nparams,
        xa_air_blk_insts(Blk0),
        xa_air_blk_term(Blk0),
        xa_air_blk_attrs(Blk0)
    ),
    Nblks = xa_air_opt_h_merge_blks(Blks, 0, Nb, al_put(#{}, 0, Nblk0), nil),
    Nattrs = al_cons(['ipa-owner', xa_air_ipa_origin_name(Fn)], xa_air_ipa_strip_clone_attrs(xa_air_fn_attrs(Fn), nil)),
    Cfn = xa_air_mk_fn(
        NewName,
        Nparams,
        xa_air_fn_rets(Fn),
        xa_air_fn_effects(Fn),
        xa_air_fn_caps(Fn),
        Nblks,
        xa_air_fn_valtbl(Fn),
        xa_air_fn_valord(Fn),
        xa_air_fn_blkidx(Fn),
        Nattrs
    ),
    xa_air_opt_rebuild_fn(Cfn, Nblks).

%% Rewrite eligible direct `call` instructions in one block to target `"fix"`-specialized clones (cap 64 clones/module).
% local
% -spec xa_air_ipa_fix_rw_insts(any(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_ipa_fix_rw_insts(Insts, I, N, CallerNm, Blks, Vt, IncM, Cands, St, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Insts
                end,
                St,
                Chg
            ];
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Attrs = xa_air_inst_attrs(Ins),
            Cn = case ((Op =:= "call") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
                (not al_truthy(xa_air_v_has_attr_p(Attrs, "noinline"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(Attrs, "ret-guard"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(Attrs, "unique")))) of
                true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                false -> nil
            end,
            Ent = case ((Cn =:= nil orelse Cn =:= []) orelse (Cn =:= CallerNm)) of
                true -> nil;
                false -> maps:get(Cn, Cands, nil)
            end,
            case ((not (Ent =:= nil orelse Ent =:= [])) andalso
                (xa_list_len(al_cdr(Args)) =:= xa_list_len(xa_air_fn_params(al_car(Ent)))) andalso
                al_truthy(xa_air_ipa_fix_args_ok_p(al_cdr(Args), 0, al_cdr(Ent), Blks, Vt, IncM))) of
                true ->
                    ClM = al_nth(0, St),
                    Fm = al_nth(1, St),
                    Clones = al_nth(2, St),
                    Cnt = al_nth(3, St),
                    Existing = maps:get(Cn, ClM, nil),
                    case (not (Existing =:= nil orelse Existing =:= [])) of
                        true -> Nins = xa_air_mk_inst(
                            xa_air_inst_dsts(Ins),
                            Op,
                            al_cons(['imm-sym', Existing], al_cdr(Args)),
                            xa_air_inst_facts(Ins),
                            xa_air_inst_src(Ins),
                            Attrs
                        ),
                        xa_air_ipa_fix_rw_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            CallerNm,
                            Blks,
                            Vt,
                            IncM,
                            Cands,
                            St,
                            al_cons(Nins, Acc),
                            true
                        );
                        false -> case (Cnt >= 64) of
                            true -> xa_air_ipa_fix_rw_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                CallerNm,
                                Blks,
                                Vt,
                                IncM,
                                Cands,
                                St,
                                al_cons(Ins, Acc),
                                Chg
                            );
                            false -> NewNm = xa_air_ipa_fix_fresh_name(Cn, 0, Fm),
                            Cfn = xa_air_ipa_fix_make_clone(al_car(Ent), al_cdr(Ent), NewNm),
                            Nst = [al_put(ClM, Cn, NewNm), al_put(Fm, NewNm, Cfn), al_cons(Cfn, Clones), al_wrap((Cnt + 1))],
                            Nins_1 = xa_air_mk_inst(
                                xa_air_inst_dsts(Ins),
                                Op,
                                al_cons(['imm-sym', NewNm], al_cdr(Args)),
                                xa_air_inst_facts(Ins),
                                xa_air_inst_src(Ins),
                                Attrs
                            ),
                            xa_air_ipa_fix_rw_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                CallerNm,
                                Blks,
                                Vt,
                                IncM,
                                Cands,
                                Nst,
                                al_cons(Nins_1, Acc),
                                true
                            )
                        end
                    end;
                false ->
                    xa_air_ipa_fix_rw_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        CallerNm,
                        Blks,
                        Vt,
                        IncM,
                        Cands,
                        St,
                        al_cons(Ins, Acc),
                        Chg
                    )
            end
    end.

%% Rewrite all blocks of one caller function for `xa-air-ipa-spec-fixnum`.
% local
% -spec xa_air_ipa_fix_rw_blks(any(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_ipa_fix_rw_blks(Blks, B, Nb, CallerNm, Vt, IncM, Cands, St, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Blks
                end,
                St,
                Chg
            ];
        false ->
            Blk = al_at(Blks, B),
            Insts = xa_air_blk_insts(Blk),
            R = xa_air_ipa_fix_rw_insts(Insts, 0, al_len(Insts), CallerNm, Blks, Vt, IncM, Cands, St, nil, nil),
            Rt = xa_air_ipa_fix_rw_term(xa_air_blk_term(Blk), CallerNm, Blks, Vt, IncM, Cands, al_nth(1, R)),
            Bchg = case al_nth(2, R) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    al_nth(2, Rt)
            end,
            Nblk = case al_truthy(Bchg) of
                true ->
                    xa_air_mk_blk(
                        B,
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        al_nth(0, R),
                        al_nth(0, Rt),
                        xa_air_blk_attrs(Blk)
                    );
                false -> Blk
            end,
            xa_air_ipa_fix_rw_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                CallerNm,
                Vt,
                IncM,
                Cands,
                al_nth(1, Rt),
                al_cons(Nblk, Acc),
                case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Bchg end
            )
    end.

%% True when `blks[b..nb)` contains any direct `call` or `tailcall` targeting a candidate in `cands`.
% local
% -spec xa_air_ipa_fix_has_site_p(any(), integer(), integer(), any(), any()) -> any().
xa_air_ipa_fix_has_site_p(Blks, B, Nb, CallerNm, Cands) ->
    case (B >= Nb) of
        true -> nil;
        false -> case (al_truthy(xa_air_opt_h_inline_insts_site_p(
                xa_air_blk_insts(al_at(Blks, B)),
                0,
                al_len(xa_air_blk_insts(al_at(Blks, B))),
                Cands,
                CallerNm
            )) orelse
            al_truthy(xa_air_ipa_fix_term_site_p(xa_air_blk_term(al_at(Blks, B)), Cands, CallerNm))) of
            true -> true;
            false -> xa_air_ipa_fix_has_site_p(Blks, al_wrap((B + 1)), Nb, CallerNm, Cands)
        end
    end.

%% Loop over all module functions rewriting provably-`"fix"` calls to specialized clones.
% local
xa_air_ipa_fix_fns_loop(Fns, Cands, St, Acc, Chg) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> [lists:reverse(Acc), St, Chg];
        false ->
            Fn = al_car(Fns),
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            Nm = xa_air_fn_name(Fn),
            case (not al_truthy(xa_air_ipa_fix_has_site_p(Blks, 0, Nb, Nm, Cands))) of
                true -> xa_air_ipa_fix_fns_loop(al_cdr(Fns), Cands, St, al_cons(Fn, Acc), Chg);
                false ->
                    IncM = xa_air_ipa_collect_inc(Blks, 0, Nb, #{}),
                    R = xa_air_ipa_fix_rw_blks(Blks, 0, Nb, Nm, xa_air_fn_valtbl(Fn), IncM, Cands, St, nil, nil),
                    Nfn = case al_truthy(al_nth(2, R)) of
                        true -> xa_air_opt_rebuild_fn(Fn, al_nth(0, R));
                        false -> Fn
                    end,
                    xa_air_ipa_fix_fns_loop(
                        al_cdr(Fns),
                        Cands,
                        al_nth(1, R),
                        al_cons(Nfn, Acc),
                        case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(2, R) end
                    )
            end
    end.

%% Count how many call-site operands in `cargs` are compile-time constants (`h.const` / imm) in `vt`.
% -spec xa_air_opt_h_inline_const_args(any(), any(), integer()) -> any().
xa_air_opt_h_inline_const_args(Cargs, Vt, Acc) ->
    case (Cargs =:= nil orelse Cargs =:= []) of
        true -> Acc;
        false ->
            Op = al_car(Cargs),
            Tag = xa_air_v_op_tag(Op),
            IsC = case ((Tag =:= 'imm-i') orelse (Tag =:= 'imm-nil') orelse (Tag =:= 'imm-t')) of
                true -> true;
                false -> case (Tag =:= var) of
                    true -> Ve = maps:get(xa_air_v_op_arg1(Op), Vt, nil),
                    ((not (Ve =:= nil orelse Ve =:= [])) andalso (al_nth(5, Ve) =:= "h.const"));
                    false -> nil
                end
            end,
            xa_air_opt_h_inline_const_args(
                al_cdr(Cargs),
                Vt,
                case al_truthy(IsC) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% Whole-program `-O2` IPA specialization: clones pure functions with `>= 2` entry `h.check fix` param guards into
%% private `<orig>__fx` workers with `"fix"` param facts for direct call sites passing provably-`"fix"` arguments.
xa_air_ipa_spec_fixnum(Funcs) ->
    Cands = xa_air_ipa_fix_cands(Funcs, #{}),
    case (al_len(Cands) =:= 0) of
        true -> xa_air_ipa_mark_sv_nomv(Funcs);
        false ->
            Fm = xa_air_sroa_fn_map(Funcs, #{}),
            R = xa_air_ipa_fix_fns_loop(Funcs, Cands, [#{}, Fm, nil, 0], nil, nil),
            Out = case (not al_truthy(al_nth(2, R))) of
                true -> Funcs;
                false -> xa_append_fast(al_nth(0, R), lists:reverse(al_nth(2, al_nth(1, R))))
            end,
            xa_air_ipa_mark_sv_nomv(Out)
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

