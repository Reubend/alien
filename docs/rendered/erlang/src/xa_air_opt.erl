% [Alien pure view (erlang) | 229 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_opt_fx_wrap/1, xa_air_opt_pow2_exp_loop/3, xa_air_opt_pow2_exp/1, xa_air_opt_pow2_val/2, xa_air_opt_u64_lt/2, xa_air_opt_list_has_eq_p/2, xa_air_opt_facts_add/2, xa_air_opt_facts_merge/2, xa_air_opt_attrs_del_loop/3, xa_air_opt_attrs_set/3, xa_air_opt_attrs_del/2, xa_air_opt_fmap_empty/0, xa_air_opt_fmap_get/2, xa_air_opt_fmap_put/3, xa_air_opt_fmap_put_once/3, xa_air_opt_fmap_add/3, xa_air_opt_fmap_add_list/3, xa_air_opt_facts_inter_loop/3, xa_air_opt_lca_walk/7, xa_air_opt_fmap_inter_delta/6, xa_air_opt_join_limit/0, xa_air_opt_fmap_inter/2, xa_air_opt_pmap_empty/0, xa_air_opt_pmap_get/2, xa_air_opt_pmap_has_p/2, xa_air_opt_pmap_put/3, xa_air_opt_pmap_add/3, xa_air_opt_pmap_inter_delta/6, xa_air_opt_pmap_inter/2, xa_air_opt_subst_resolve/3, xa_air_opt_subst_blkref/2, xa_air_opt_subst_op/2, xa_air_opt_subst_ops/3, xa_air_opt_subst_facts_need_p/2, xa_air_opt_subst_facts/3, xa_air_opt_subst_inst/2, xa_air_opt_subst_insts_loop/5, xa_air_opt_subst_term/2, xa_air_opt_subst_insts_if_changed/4, xa_air_opt_subst_params_need_p/2, xa_air_opt_subst_params/2, xa_air_opt_subst_params_loop/3, xa_air_opt_apply_subst_blks/5, xa_air_copy_to_umap/3, xa_air_opt_rebuild_blks_loop/8, xa_air_opt_rebuild_fn/2, xa_air_opt_rebuild_vt_loop/6, xa_air_opt_rebuild_fn_bi/3, xa_air_opt_int_in_list_p/2, xa_air_opt_ints_to_map/2, xa_air_opt_blk_succs_args/5, xa_air_opt_blk_succs_insts/7, xa_air_opt_rpo_has_hcase_p/2, xa_air_opt_fset_rt_p/1, xa_air_opt_edge_fed_params/4, xa_air_opt_has_handler_p/3, xa_air_opt_blk_succs_2/4, xa_air_opt_blk_succs_opt/3, xa_air_opt_blk_succs_gen/3, xa_air_opt_blk_succs/2, xa_air_opt_build_rpo_num/3, xa_air_opt_rpo_rank/2, xa_air_opt_rn_get/2, xa_air_opt_rn_has/2, xa_air_opt_rn_count/1, xa_air_opt_rn_map/2, xa_air_opt_succs_at/5, xa_air_opt_dense_cap/0, xa_air_opt_rpo_dense/4, xa_air_opt_blks_rpo_opt/3, xa_air_opt_blks_rpo/2, xa_air_opt_fn_rpo/1, xa_air_opt_blks_cfg_rpo/2, xa_air_opt_pri_loop/6, xa_air_opt_blks_pri/2, xa_air_opt_fn_cfg_rpo/1, xa_air_opt_remap_rpo/3, xa_air_opt_idm_table/4, xa_air_opt_idm_init/1, xa_air_opt_prune_renum_loop/8, xa_air_opt_prune_unreachable_with_rpo/3, xa_air_opt_prune_unreachable_core/2, xa_air_opt_prune_unreachable/1, xa_air_opt_inst_eff_with_info/2, xa_air_opt_inst_eff_mask/1, xa_air_opt_protected_op_p/1, xa_air_opt_dce_pure_fast_p/1, xa_air_opt_dce_droppable_p/2, xa_air_opt_all_dsts_unused_p/2, xa_air_opt_count_uses_ops/2, xa_air_opt_inc_vars_uses/2, xa_air_opt_dec_vars_uses/2, xa_air_opt_count_uses_insts/4, xa_air_opt_count_uses_blks/4, xa_air_opt_dec_uses_ops/2, xa_air_opt_dce_filter_rev/5, xa_air_opt_dce_copy_suffix/4, xa_air_opt_dce_rev_rpo_blks/5, xa_air_opt_dce_rev_idx_blks/5, xa_air_opt_dce_loop_st/3, xa_air_opt_dce_loop/2, xa_air_opt_h_kind_to_fact/1, xa_air_opt_h_fact_tag/1, xa_air_opt_h_facts_known_tag/1, xa_air_opt_h_facts_known_kind/1, xa_air_opt_h_kind_norm/1, xa_air_opt_h_vec_subkind_p/1, xa_air_opt_h_kind_tag/1, xa_air_opt_h_known_kind_p/1, xa_air_opt_h_kind_satisfy_p/2, xa_air_opt_h_fact_satisfy_p/2, xa_air_opt_h_facts_satisfy_p/2, xa_air_opt_h_kind_disjoint_p/2, xa_air_opt_h_fact_disjoint_p/2, xa_air_opt_dp_vec_subtag_p/1, xa_air_opt_dp_keep_ptr_inv/3, xa_air_opt_dp_keep_vl/1, xa_air_opt_l_dp_srng_unshl3_var/3, xa_air_opt_l_dp_srng_edge_shl/5, xa_air_opt_dp_len_pres_rt_p/1, xa_air_opt_dp_ref_get/2, xa_air_opt_dp_pred_eargs/3, xa_air_opt_dp_join_param_root/6, xa_air_opt_dp_join_refs/8, xa_air_opt_dp_bind_param_refs/3, xa_air_pwf_fuse_chains/8, xa_air_opt_loop_st_bce_src/0, xa_air_opt_loop_st_chain/3, xa_air_opt_loop_st_sr_src/0, xa_air_opt_loop_st_wf_src/0, xa_air_opt_loop_st_fill/7, xa_air_opt_loop_st_scaled_src/0, xa_air_opt_loop_st_r4_src/0, xa_air_opt_loop_st_g2/5, xa_air_opt_loop_st_nop_insts/5, xa_air_opt_loop_st_count/5, xa_air_opt_loop_st_blk_count/3, xa_air_opt_loop_st_n/3, xa_air_opt_loop_st_v2_src/0, xa_air_opt_loop_st_mod/0, xa_air_opt_loop_dump/1, xa_air_opt_loop_st_noattr/1, xa_air_opt_loop_st_attr_novec/4, xa_air_opt_loop_selftest/0, xa_air_opt_loop_st_wf_checks/1, xa_air_opt_licm_cstr_ctx/5, xa_air_opt_licm_cstr_loadx_ok_p/2, xa_air_opt_sb_batch_fn/1, xa_air_pwf_ro_rt_ok_p/1, xa_air_pwf_ro_scan_insts/4, xa_air_pwf_ro_scan_blks/4, xa_air_pwf_ro_cands/2, xa_air_pwf_ro_cs_in_p/2, xa_air_pwf_ro_prune/3, xa_air_pwf_ro_fns_gfp/1, xa_air_pwf_ro_gfp_loop/2, xa_air_ptw_mark_cargs/4, xa_air_ptw_mark_vp/3, xa_air_ptw_caller_used/4, xa_air_ptw_filter_vps/3, xa_air_ptw_infer_caller_pl/6, xa_air_opt_dp_bind_rel/8]).
-export_type([xa_air_opt_int_list/0, xa_air_opt_str_list/0, xa_air_opt_use_map/0, xa_air_opt_str_set/0, xa_air_opt_int_set/0, xa_air_opt_str_map/0]).

%% List of integer basic-block IDs (e.g., RPO orderings and CFG successor lists).
-type xa_air_opt_int_list() :: list(integer()).

%% List of SSA variable names used across DCE and fact-propagation passes.
-type xa_air_opt_str_list() :: list(string()).

%% SSA variable live use-count map (`vname -> refcount`) for backward DCE.
-type xa_air_opt_use_map() :: #{string() => integer()}.

%% String/SSA-name membership set used by persistent-LCA join intersections.
-type xa_air_opt_str_set() :: #{string() => boolean()}.

%% Basic-block ID membership set used by RPO and CFG reachability traversals.
-type xa_air_opt_int_set() :: #{integer() => boolean()}.

%% String-to-string lookup map alias for optimizer metadata passes.
-type xa_air_opt_str_map() :: #{string() => string()}.

%% Wraps an integer modulo 2^61 into the signed 61-bit fixnum range [-2^60, 2^60-1].
%% Used by AIR-H constant folding to preserve wrapping h.fx.* arithmetic semantics.
% -spec xa_air_opt_fx_wrap(any()) -> integer().
xa_air_opt_fx_wrap(N) ->
    case al_truthy(xa_air_l_fixnum_fits(N)) of
        true -> N;
        false ->
            M = 2305843009213693952,
            R = al_mod(N, M),
            case (R >= 1152921504606846976) of
                true -> (R - M);
                false -> R
            end
    end.

%% Tail-recursive helper searching for an exact power-of-two exponent in 1..60, or -1.
% -spec xa_air_opt_pow2_exp_loop(any(), any(), integer()) -> integer().
xa_air_opt_pow2_exp_loop(N, P, K) ->
    case (K > 60) of
        true -> -1;
        false -> case (N == P) of
            true -> K;
            false -> case (N < P) of
                true -> -1;
                false -> xa_air_opt_pow2_exp_loop(N, (P * 2), al_wrap((K + 1)))
            end
        end
    end.

%% Returns the base-2 exponent for exact powers of two up to 2^60, or -1 otherwise.
%% Used by AIR-L strength reduction to lower constant l.mul into l.shl.
% -spec xa_air_opt_pow2_exp(any()) -> integer().
xa_air_opt_pow2_exp(N) ->
    case ((not is_number(N)) orelse (N < 2)) of
        true -> -1;
        false -> xa_air_opt_pow2_exp_loop(N, 2, 1)
    end.

%% Computes 2^k via tail-recursive doubling for AIR-L constant left-shift folding.
% -spec xa_air_opt_pow2_val(integer(), any()) -> any().
xa_air_opt_pow2_val(K, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> xa_air_opt_pow2_val(al_wrap((K - 1)), (Acc * 2))
    end.

%% Unsigned 64-bit less-than comparison on signed two's-complement integers.
%% Used to constant-fold AIR-L unsigned comparisons (l.ult/l.ule/l.ugt/l.uge).
% -spec xa_air_opt_u64_lt(any(), any()) -> boolean().
xa_air_opt_u64_lt(A, B) ->
    case ((A >= 0) andalso (B < 0)) of
        true -> true;
        false -> case ((A < 0) andalso (B >= 0)) of
            true -> nil;
            false -> (A < B)
        end
    end.

%% Structural (equal) membership check over a list for fact deduplication and CFG queries.
% -spec xa_air_opt_list_has_eq_p(list(), any()) -> boolean().
xa_air_opt_list_has_eq_p(Xs, Item) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= Item) of
            true -> true;
            false -> xa_air_opt_list_has_eq_p(al_cdr(Xs), Item)
        end
    end.

%% Inserts a non-nil fact into a deduplicated fact list, leaving duplicates unchanged.
% -spec xa_air_opt_facts_add(list(), any()) -> list().
xa_air_opt_facts_add(Facts, F) ->
    case (F =:= nil orelse F =:= []) of
        true -> Facts;
        false -> case al_truthy(xa_air_opt_list_has_eq_p(Facts, F)) of
            true -> Facts;
            false -> al_cons(F, Facts)
        end
    end.

%% Unions two fact lists into a single deduplicated fact list.
% -spec xa_air_opt_facts_merge(list(), list()) -> list().
xa_air_opt_facts_merge(Base, Extra) ->
    case (Extra =:= nil orelse Extra =:= []) of
        true -> Base;
        false -> xa_air_opt_facts_merge(xa_air_opt_facts_add(Base, al_car(Extra)), al_cdr(Extra))
    end.

%% Tail-recursive filter removing attribute or fact entries matching a key (bare or pair).
% -spec xa_air_opt_attrs_del_loop(list(), string(), list()) -> list().
xa_air_opt_attrs_del_loop(Attrs, Key, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Attrs),
            case al_truthy(case (is_list(It) andalso It =/= []) of
                true ->
                    case (al_str(al_car(It)) =:= Key) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (al_len(Key) > 0) of
                                true ->
                                    case al_truthy(begin
                                        C = al_at(Key, 0),
                                        ((C =:= 40) orelse (C =:= 39))
                                    end) of
                                        true ->
                                            (al_str(It) =:= Key);
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end;
                false -> (al_str(It) =:= Key)
            end) of
                true -> xa_air_opt_attrs_del_loop(al_cdr(Attrs), Key, Acc);
                false -> xa_air_opt_attrs_del_loop(al_cdr(Attrs), Key, al_cons(It, Acc))
            end
    end.

%% Replaces or prepends a (key val) entry in an attribute list, dropping any prior binding.
% -spec xa_air_opt_attrs_set(list(), string(), any()) -> list().
xa_air_opt_attrs_set(Attrs, Key, Val) ->
    al_cons([Key, Val], xa_air_opt_attrs_del_loop(Attrs, Key, nil)).

%% Deletes all entries matching a key from an instruction or block attribute list.
% -spec xa_air_opt_attrs_del(list(), string()) -> list().
xa_air_opt_attrs_del(Attrs, Key) ->
    xa_air_opt_attrs_del_loop(Attrs, Key, nil).

%% Persistent-LCA fact-map: (vec hamt log depth)
%% log node: (vec key hamt-at-node prev-log) or nil when depth == 0.
%% Strictly monotonic updates allow O(|delta1| + |delta2|) exact join-point intersection.
% -spec xa_air_opt_fmap_empty() -> list().
xa_air_opt_fmap_empty() ->
    al_vec([#{}, nil, 0]).

%% Looks up the proven fact list recorded for an SSA value name in a fact-map.
% -spec xa_air_opt_fmap_get(list(), string()) -> list().
xa_air_opt_fmap_get(Fm, Vn) ->
    maps:get(Vn, al_at(Fm, 0), nil).

%% Stores a non-empty fact list in a fact-map while maintaining deterministic key order.
% -spec xa_air_opt_fmap_put(list(), string(), list()) -> list().
xa_air_opt_fmap_put(Fm, Vn, Flist) ->
    case (Flist =:= nil orelse Flist =:= []) of
        true -> Fm;
        false ->
            M = al_at(Fm, 0),
            Nm = al_put(M, Vn, Flist),
            Nlog = al_vec([Vn, Nm, al_at(Fm, 1)]),
            al_vec([Nm, Nlog, al_wrap((al_at(Fm, 2) + 1))])
    end.

%% Records a non-empty fact list for an SSA value only if no entry already exists.
% -spec xa_air_opt_fmap_put_once(list(), string(), list()) -> list().
xa_air_opt_fmap_put_once(Fm, Vn, Flist) ->
    case ((Flist =:= nil orelse Flist =:= []) orelse maps:is_key(Vn, al_at(Fm, 0))) of
        true -> Fm;
        false -> xa_air_opt_fmap_put(Fm, Vn, Flist)
    end.

%% Adds a single fact to an SSA value's entry in a fact-map without introducing duplicates.
% -spec xa_air_opt_fmap_add(list(), any(), any()) -> list().
xa_air_opt_fmap_add(Fm, Vn, F) ->
    case ((Vn =:= nil orelse Vn =:= []) orelse (F =:= nil orelse F =:= [])) of
        true -> Fm;
        false ->
            Cur = xa_air_opt_fmap_get(Fm, Vn),
            Nfl = xa_air_opt_facts_add(Cur, F),
            case (Nfl =:= Cur) of
                true -> Fm;
                false -> xa_air_opt_fmap_put(Fm, Vn, Nfl)
            end
    end.

%% Merges every fact from a list into an SSA value's entry in a fact-map.
% -spec xa_air_opt_fmap_add_list(list(), any(), list()) -> list().
xa_air_opt_fmap_add_list(Fm, Vn, Flist) ->
    case (Flist =:= nil orelse Flist =:= []) of
        true -> Fm;
        false -> xa_air_opt_fmap_add_list(xa_air_opt_fmap_add(Fm, Vn, al_car(Flist)), Vn, al_cdr(Flist))
    end.

%% Computes the set intersection of two fact lists for conservative CFG join-point merging.
% -spec xa_air_opt_facts_inter_loop(list(), list(), list()) -> list().
xa_air_opt_facts_inter_loop(Fl1, Fl2, Acc) ->
    case (Fl1 =:= nil orelse Fl1 =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fl1),
            case al_truthy(xa_air_opt_list_has_eq_p(Fl2, F)) of
                true -> xa_air_opt_facts_inter_loop(al_cdr(Fl1), Fl2, al_cons(F, Acc));
                false -> xa_air_opt_facts_inter_loop(al_cdr(Fl1), Fl2, Acc)
            end
    end.

%% Walks keys in deterministic order to intersect fact lists common to both predecessor maps.
%% Intersects two fact maps via unordered `map-fold` over `m1` (key-disjoint, order-independent).
% local
% -spec xa_air_opt_fmap_inter_fold(map(), map()) -> list().
xa_air_opt_fmap_inter_fold(M1, M2) ->
    al_map_fold(fun(Acc, Vn, Fl1) -> Fl2 = maps:get(Vn, M2, nil),
    case ((Fl1 =:= nil orelse Fl1 =:= []) orelse (Fl2 =:= nil orelse Fl2 =:= [])) of
        true -> Acc;
        false ->
            Common = xa_air_opt_facts_inter_loop(Fl1, Fl2, nil),
            case (Common =:= nil orelse Common =:= []) of
                true -> Acc;
                false -> xa_air_opt_fmap_put(Acc, Vn, Common)
            end
    end end, xa_air_opt_fmap_empty(), M1).

%% Walk two persistent update logs down to their lowest common ancestor (bounded step cap), collecting `l2` keys in a
%% plain list to avoid HAMT allocations on ancestor or tiny-delta joins.
% -spec xa_air_opt_lca_walk(any(), integer(), any(), integer(), xa_air_opt_str_list(), xa_air_opt_str_list(), integer()) -> list().
xa_air_opt_lca_walk(L1, D1, L2, D2, K1s, K2s, Steps) ->
    case (L1 =:= L2) of
        true -> [true, L1, D1, K1s, K2s];
        false -> case (Steps >= 512) of
            true -> [nil, nil, 0, nil, nil];
            false -> case (D1 > D2) of
                true -> xa_air_opt_lca_walk(
                    al_at(L1, 2),
                    al_wrap((D1 - 1)),
                    L2,
                    D2,
                    al_cons(al_at(L1, 0), K1s),
                    K2s,
                    al_wrap((Steps + 1))
                );
                false -> case (D2 > D1) of
                    true -> xa_air_opt_lca_walk(
                        L1,
                        D1,
                        al_at(L2, 2),
                        al_wrap((D2 - 1)),
                        K1s,
                        al_cons(al_at(L2, 0), K2s),
                        al_wrap((Steps + 1))
                    );
                    false -> xa_air_opt_lca_walk(
                        al_at(L1, 2),
                        al_wrap((D1 - 1)),
                        al_at(L2, 2),
                        al_wrap((D2 - 1)),
                        al_cons(al_at(L1, 0), K1s),
                        al_cons(al_at(L2, 0), K2s),
                        al_wrap((Steps + 1))
                    )
                end
            end
        end
    end.

%% Linear membership test for tiny LCA delta lists (<= 4 keys), avoiding map allocation on common if/else joins.
% local
% -spec xa_air_opt_lca_mem_p(string(), any()) -> boolean().
xa_air_opt_lca_mem_p(K, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= K) of
            true -> true;
            false -> xa_air_opt_lca_mem_p(K, al_cdr(Xs))
        end
    end.

%% Builds a `!map` membership set from `xs` in place when an LCA delta list exceeds the linear scan threshold.
% local
% !unique: Acc: !map, -> !map
% -spec xa_air_opt_lca_to_set(any(), map()) -> map().
xa_air_opt_lca_to_set(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_air_opt_lca_to_set(al_cdr(Xs), al_put(Acc, al_car(Xs), true))
    end.

%% Returns `k2s` unchanged for <= 4 keys (linear scan), else a `!map` set for O(1) lookup.
% local
xa_air_opt_lca_k2(K2s) ->
    T1 = case (is_list(K2s) andalso K2s =/= []) of
        true -> al_cdr(K2s);
        false -> nil
    end,
    T2 = case (is_list(T1) andalso T1 =/= []) of
        true -> al_cdr(T1);
        false -> nil
    end,
    T3 = case (is_list(T2) andalso T2 =/= []) of
        true -> al_cdr(T2);
        false -> nil
    end,
    T4 = case (is_list(T3) andalso T3 =/= []) of
        true -> al_cdr(T3);
        false -> nil
    end,
    case (T4 =:= nil orelse T4 =:= []) of
        true -> K2s;
        false -> xa_air_opt_lca_to_set(K2s, #{})
    end.

%% Membership test against either a tiny delta list or a hash set produced by `xa-air-opt-lca-k2`.
% local
% -spec xa_air_opt_lca_has_p(string(), any()) -> boolean().
xa_air_opt_lca_has_p(K, K2) ->
    case is_map(K2) of
        true -> maps:is_key(K, K2);
        false -> xa_air_opt_lca_mem_p(K, K2)
    end.

%% Intersects only the delta keys modified since the LCA of two persistent fact-maps.
% !unique: Seen: !map
% -spec xa_air_opt_fmap_inter_delta(xa_air_opt_str_list(), any(), map(), map(), map(), list()) -> list().
xa_air_opt_fmap_inter_delta(K1s, K2, Seen, M1, M2, Acc) ->
    case (K1s =:= nil orelse K1s =:= []) of
        true -> Acc;
        false ->
            Vn = al_car(K1s),
            case ((not al_truthy(xa_air_opt_lca_has_p(Vn, K2))) orelse maps:is_key(Vn, Seen)) of
                true -> xa_air_opt_fmap_inter_delta(al_cdr(K1s), K2, Seen, M1, M2, Acc);
                false ->
                    Fl1 = maps:get(Vn, M1, nil),
                    Fl2 = maps:get(Vn, M2, nil),
                    case ((Fl1 =:= nil orelse Fl1 =:= []) orelse (Fl2 =:= nil orelse Fl2 =:= [])) of
                        true -> xa_air_opt_fmap_inter_delta(al_cdr(K1s), K2, al_put(Seen, Vn, true), M1, M2, Acc);
                        false ->
                            Common = xa_air_opt_facts_inter_loop(Fl1, Fl2, nil),
                            Cur = xa_air_opt_fmap_get(Acc, Vn),
                            case ((Common =:= nil orelse Common =:= []) orelse (Common =:= Cur)) of
                                true -> xa_air_opt_fmap_inter_delta(al_cdr(K1s), K2, al_put(Seen, Vn, true), M1, M2, Acc);
                                false ->
                                    xa_air_opt_fmap_inter_delta(
                                        al_cdr(K1s),
                                        K2,
                                        al_put(Seen, Vn, true),
                                        M1,
                                        M2,
                                        xa_air_opt_fmap_put(Acc, Vn, Common)
                                    )
                            end
                    end
            end
    end.

%% Fallback cap only when two maps share no common ancestor within 512 log steps.
% -spec xa_air_opt_join_limit() -> integer().
xa_air_opt_join_limit() ->
    1536.

%% Intersects two predecessor fact-maps at a CFG join, dropping all facts above xa-air-opt-join-limit.
% -spec xa_air_opt_fmap_inter(list(), list()) -> list().
xa_air_opt_fmap_inter(Fm1, Fm2) ->
    case (Fm1 =:= Fm2) of
        true -> Fm1;
        false ->
            D1 = al_at(Fm1, 2),
            D2 = al_at(Fm2, 2),
            case ((D1 =:= 0) orelse (D2 =:= 0)) of
                true -> xa_air_opt_fmap_empty();
                false ->
                    M1 = al_at(Fm1, 0),
                    M2 = al_at(Fm2, 0),
                    case (M1 =:= M2) of
                        true -> Fm1;
                        false ->
                            Lca = xa_air_opt_lca_walk(al_at(Fm1, 1), D1, al_at(Fm2, 1), D2, nil, nil, 0),
                            case al_truthy(al_nth(0, Lca)) of
                                true ->
                                    Blog = al_nth(1, Lca),
                                    Bd = al_nth(2, Lca),
                                    K1s = al_nth(3, Lca),
                                    K2s = al_nth(4, Lca),
                                    case ((K1s =:= nil orelse K1s =:= []) andalso (Blog =:= al_at(Fm1, 1))) of
                                        true -> Fm1;
                                        false -> case ((K2s =:= nil orelse K2s =:= []) andalso (Blog =:= al_at(Fm2, 1))) of
                                            true -> Fm2;
                                            false -> case ((K1s =:= nil orelse K1s =:= []) orelse (K2s =:= nil orelse K2s =:= [])) of
                                                true -> case (Blog =:= nil orelse Blog =:= []) of
                                                    true -> xa_air_opt_fmap_empty();
                                                    false -> al_vec([al_at(Blog, 1), Blog, Bd])
                                                end;
                                                false -> case al_null(al_cdr(K1s)) of
                                                    true -> K = al_car(K1s),
                                                    Base = case (Blog =:= nil orelse Blog =:= []) of
                                                        true -> xa_air_opt_fmap_empty();
                                                        false -> al_vec([al_at(Blog, 1), Blog, Bd])
                                                    end,
                                                    case al_truthy(xa_air_opt_lca_mem_p(K, K2s)) of
                                                        true ->
                                                            Fl1 = maps:get(K, M1, nil),
                                                            Fl2 = maps:get(K, M2, nil),
                                                            case ((Fl1 =:= nil orelse Fl1 =:= []) orelse (Fl2 =:= nil orelse Fl2 =:= [])) of
                                                                true -> Base;
                                                                false ->
                                                                    Common = xa_air_opt_facts_inter_loop(Fl1, Fl2, nil),
                                                                    case ((Common =:= nil orelse Common =:= []) orelse (Common =:= xa_air_opt_fmap_get(Base, K))) of
                                                                        true -> Base;
                                                                        false -> xa_air_opt_fmap_put(Base, K, Common)
                                                                    end
                                                            end;
                                                        false -> Base
                                                    end;
                                                    false -> xa_air_opt_fmap_inter_delta(
                                                        K1s,
                                                        xa_air_opt_lca_k2(K2s),
                                                        #{},
                                                        M1,
                                                        M2,
                                                        case (Blog =:= nil orelse Blog =:= []) of
                                                            true -> xa_air_opt_fmap_empty();
                                                            false -> al_vec([al_at(Blog, 1), Blog, Bd])
                                                        end
                                                    )
                                                end
                                            end
                                        end
                                    end;
                                false ->
                                    N1 = al_len(M1),
                                    N2 = al_len(M2),
                                    case ((N1 > xa_air_opt_join_limit()) orelse (N2 > xa_air_opt_join_limit())) of
                                        true -> xa_air_opt_fmap_empty();
                                        false -> case (N1 =< N2) of
                                            true -> xa_air_opt_fmap_inter_fold(M1, M2);
                                            false -> xa_air_opt_fmap_inter_fold(M2, M1)
                                        end
                                    end
                            end
                    end
            end
    end.

%% Persistent-LCA scalar map (for cint-m / shr1-m SSA metadata)
% -spec xa_air_opt_pmap_empty() -> list().
xa_air_opt_pmap_empty() ->
    al_vec([#{}, nil, 0]).

%% Looks up a key in a persistent-LCA scalar map, returning `(t . val)` or `nil`.
% -spec xa_air_opt_pmap_get(list(), string()) -> any().
xa_air_opt_pmap_get(Pm, K) ->
    xa_sb_get(K, al_at(Pm, 0)).

%% Tests whether a key is bound in a persistent-LCA scalar map.
% -spec xa_air_opt_pmap_has_p(list(), string()) -> boolean().
xa_air_opt_pmap_has_p(Pm, K) ->
    maps:is_key(K, al_at(Pm, 0)).

%% Inserts a key-value entry into a persistent-LCA scalar map if absent, recording a log node.
% -spec xa_air_opt_pmap_put(list(), string(), any()) -> list().
xa_air_opt_pmap_put(Pm, K, V) ->
    case maps:is_key(K, al_at(Pm, 0)) of
        true -> Pm;
        false -> xa_air_opt_pmap_add(Pm, K, V)
    end.

%% Extends a persistent scalar map when the caller already proved the key absent.
% -spec xa_air_opt_pmap_add(list(), string(), any()) -> list().
xa_air_opt_pmap_add(Pm, K, V) ->
    Nm = al_put(al_at(Pm, 0), K, V),
    Nlog = al_vec([K, Nm, al_at(Pm, 1)]),
    al_vec([Nm, Nlog, al_wrap((al_at(Pm, 2) + 1))]).

%% Intersects delta keys modified since the LCA of two persistent scalar maps.
% !unique: Seen: !map
% -spec xa_air_opt_pmap_inter_delta(xa_air_opt_str_list(), any(), map(), map(), map(), list()) -> list().
xa_air_opt_pmap_inter_delta(K1s, K2, Seen, M1, M2, Acc) ->
    case (K1s =:= nil orelse K1s =:= []) of
        true -> Acc;
        false ->
            K = al_car(K1s),
            case ((not al_truthy(xa_air_opt_lca_has_p(K, K2))) orelse maps:is_key(K, Seen)) of
                true -> xa_air_opt_pmap_inter_delta(al_cdr(K1s), K2, Seen, M1, M2, Acc);
                false ->
                    H1 = xa_sb_get(K, M1),
                    H2 = xa_sb_get(K, M2),
                    case ((not (H1 =:= nil orelse H1 =:= [])) andalso
                        (not (H2 =:= nil orelse H2 =:= [])) andalso
                        (al_cdr(H1) =:= al_cdr(H2))) of
                        true ->
                            xa_air_opt_pmap_inter_delta(
                                al_cdr(K1s),
                                K2,
                                al_put(Seen, K, true),
                                M1,
                                M2,
                                xa_air_opt_pmap_put(Acc, K, al_cdr(H1))
                            );
                        false -> xa_air_opt_pmap_inter_delta(al_cdr(K1s), K2, al_put(Seen, K, true), M1, M2, Acc)
                    end
            end
    end.

%% Intersects two scalar maps via unordered `map-fold` over `m1` when LCA fallback triggers.
% local
% -spec xa_air_opt_pmap_inter_fold(map(), map()) -> list().
xa_air_opt_pmap_inter_fold(M1, M2) ->
    al_map_fold(fun(Acc, K, V1) -> H2 = xa_sb_get(K, M2),
    case ((not (H2 =:= nil orelse H2 =:= [])) andalso (V1 =:= al_cdr(H2))) of
        true -> xa_air_opt_pmap_add(Acc, K, V1);
        false -> Acc
    end end, xa_air_opt_pmap_empty(), M1).

%% Intersects two persistent-LCA scalar maps at a CFG join point.
% -spec xa_air_opt_pmap_inter(list(), list()) -> list().
xa_air_opt_pmap_inter(Pm1, Pm2) ->
    case (Pm1 =:= Pm2) of
        true -> Pm1;
        false ->
            D1 = al_at(Pm1, 2),
            D2 = al_at(Pm2, 2),
            case ((D1 =:= 0) orelse (D2 =:= 0)) of
                true -> xa_air_opt_pmap_empty();
                false ->
                    M1 = al_at(Pm1, 0),
                    M2 = al_at(Pm2, 0),
                    case (M1 =:= M2) of
                        true -> Pm1;
                        false ->
                            Lca = xa_air_opt_lca_walk(al_at(Pm1, 1), D1, al_at(Pm2, 1), D2, nil, nil, 0),
                            case al_truthy(al_nth(0, Lca)) of
                                true ->
                                    Blog = al_nth(1, Lca),
                                    Bd = al_nth(2, Lca),
                                    K1s = al_nth(3, Lca),
                                    K2s = al_nth(4, Lca),
                                    case ((K1s =:= nil orelse K1s =:= []) andalso (Blog =:= al_at(Pm1, 1))) of
                                        true -> Pm1;
                                        false -> case ((K2s =:= nil orelse K2s =:= []) andalso (Blog =:= al_at(Pm2, 1))) of
                                            true -> Pm2;
                                            false -> case ((K1s =:= nil orelse K1s =:= []) orelse (K2s =:= nil orelse K2s =:= [])) of
                                                true -> case (Blog =:= nil orelse Blog =:= []) of
                                                    true -> xa_air_opt_pmap_empty();
                                                    false -> al_vec([al_at(Blog, 1), Blog, Bd])
                                                end;
                                                false -> case al_null(al_cdr(K1s)) of
                                                    true -> K = al_car(K1s),
                                                    Base = case (Blog =:= nil orelse Blog =:= []) of
                                                        true -> xa_air_opt_pmap_empty();
                                                        false -> al_vec([al_at(Blog, 1), Blog, Bd])
                                                    end,
                                                    case al_truthy(xa_air_opt_lca_mem_p(K, K2s)) of
                                                        true ->
                                                            V1 = maps:get(K, M1, nil),
                                                            case (V1 =:= maps:get(K, M2, nil)) of
                                                                true -> xa_air_opt_pmap_add(Base, K, V1);
                                                                false -> Base
                                                            end;
                                                        false -> Base
                                                    end;
                                                    false -> xa_air_opt_pmap_inter_delta(
                                                        K1s,
                                                        xa_air_opt_lca_k2(K2s),
                                                        #{},
                                                        M1,
                                                        M2,
                                                        case (Blog =:= nil orelse Blog =:= []) of
                                                            true -> xa_air_opt_pmap_empty();
                                                            false -> al_vec([al_at(Blog, 1), Blog, Bd])
                                                        end
                                                    )
                                                end
                                            end
                                        end
                                    end;
                                false ->
                                    N1 = al_len(M1),
                                    N2 = al_len(M2),
                                    case ((N1 > xa_air_opt_join_limit()) orelse (N2 > xa_air_opt_join_limit())) of
                                        true -> xa_air_opt_pmap_empty();
                                        false -> case (N1 =< N2) of
                                            true -> xa_air_opt_pmap_inter_fold(M1, M2);
                                            false -> xa_air_opt_pmap_inter_fold(M2, M1)
                                        end
                                    end
                            end
                    end
            end
    end.

%% Generic operand substitution (subst maps vname -> operand)
%% Transitively resolves a 'var operand through a substitution map (capped at 64 hops against cycles).
xa_air_opt_subst_resolve(Opnd, Subst, Steps) ->
    case ((Steps >= 64) orelse
        (not (is_list(Opnd) andalso Opnd =/= [])) orelse
        (not (al_car(Opnd) =:= var))) of
        true -> Opnd;
        false ->
            Rep = maps:get(al_nth(1, Opnd), Subst, nil),
            case (Rep =:= nil orelse Rep =:= []) of
                true -> Opnd;
                false -> xa_air_opt_subst_resolve(Rep, Subst, al_wrap((Steps + 1)))
            end
    end.

%% Rewrites a target's edge arguments only when an actual copy substitution is present.
xa_air_opt_subst_blkref(Opnd, Subst) ->
    case ((is_list(Opnd) andalso Opnd =/= []) andalso (al_car(Opnd) =:= 'blk-ref')) of
        true ->
            Args = al_nth(2, Opnd),
            Nargs = xa_air_opt_subst_ops_if_changed(Args, Args, Subst),
            case (Args =:= Nargs) of
                true -> Opnd;
                false -> ['blk-ref', al_nth(1, Opnd), Nargs]
            end;
        false -> Opnd
    end.

%% Rewrites a single operand ('var, 'blk-ref, or 'sw-arm) through a value-substitution map.
xa_air_opt_subst_op(Opnd, Subst) ->
    case (not (is_list(Opnd) andalso Opnd =/= [])) of
        true -> Opnd;
        false ->
            Tag = al_car(Opnd),
            case (Tag =:= var) of
                true -> xa_air_opt_subst_resolve(Opnd, Subst, 0);
                false -> case (Tag =:= 'blk-ref') of
                    true -> xa_air_opt_subst_blkref(Opnd, Subst);
                    false -> case (Tag =:= 'sw-arm') of
                        true -> R0 = xa_air_opt_subst_blkref(al_nth(2, Opnd), Subst),
                        case (R0 =:= al_nth(2, Opnd)) of
                            true -> Opnd;
                            false -> ['sw-arm', al_nth(1, Opnd), R0]
                        end;
                        false -> Opnd
                    end
                end
            end
    end.

%% Copies the known-unchanged prefix onto a reversed operand accumulator without looking up any substitutions.
% local
xa_air_opt_subst_ops_prefix_rev(Ops, Until, Acc) ->
    case (Ops =:= Until) of
        true -> Acc;
        false -> xa_air_opt_subst_ops_prefix_rev(al_cdr(Ops), Until, al_cons(al_car(Ops), Acc))
    end.

%% Reuses unchanged operands, copying the prefix only at the first replacement.
% local
xa_air_opt_subst_ops_if_changed(Ops, Orig, Subst) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Orig;
        false ->
            Op = al_car(Ops),
            Next = xa_air_opt_subst_op(Op, Subst),
            case (Op =:= Next) of
                true -> xa_air_opt_subst_ops_if_changed(al_cdr(Ops), Orig, Subst);
                false ->
                    xa_air_opt_subst_ops(
                        al_cdr(Ops),
                        Subst,
                        al_cons(Next, xa_air_opt_subst_ops_prefix_rev(Orig, Ops, nil))
                    )
            end
    end.

%% Applies operand substitution across an instruction or terminator operand list in order.
xa_air_opt_subst_ops(Ops, Subst, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_subst_ops(al_cdr(Ops), Subst, al_cons(xa_air_opt_subst_op(al_car(Ops), Subst), Acc))
    end.

%% True when any `(C P)` term of a `len-lin` fact references a variable in `subst`.
% local
xa_air_opt_subst_ll_need_p(Terms, Subst) ->
    case (Terms =:= nil orelse Terms =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Terms)) andalso
            al_pairp(al_cdr(al_car(Terms))) andalso
            maps:is_key(al_nth(1, al_car(Terms)), Subst)) of
            true -> true;
            false -> xa_air_opt_subst_ll_need_p(al_cdr(Terms), Subst)
        end
    end.

%% Rewrite `(C P)` terms of a `len-lin` fact through `subst`, returning `'drop` if any peer folds to a non-var.
% local
xa_air_opt_subst_ll_terms(Terms, Subst, Acc) ->
    case (Terms =:= nil orelse Terms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Tm = al_car(Terms),
            P = al_nth(1, Tm),
            Rep = case maps:is_key(P, Subst) of
                true -> xa_air_opt_subst_resolve([var, P], Subst, 0);
                false -> [var, P]
            end,
            case ((is_list(Rep) andalso Rep =/= []) andalso (al_car(Rep) =:= var)) of
                true -> xa_air_opt_subst_ll_terms(al_cdr(Terms), Subst, al_cons([al_nth(0, Tm), al_car(al_cdr(Rep))], Acc));
                false -> drop
            end
    end.

%% Checks whether any fact in a list is a `len-of` or `len-lin` referencing a variable in subst.
xa_air_opt_subst_facts_need_p(Facts, Subst) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Facts)) andalso
            (al_car(al_car(Facts)) =:= "len-of") andalso
            al_pairp(al_cdr(al_car(Facts))) andalso
            maps:is_key(al_nth(1, al_car(Facts)), Subst)) of
            true -> true;
            false -> case (al_pairp(al_car(Facts)) andalso
                (al_car(al_car(Facts)) =:= "len-lin") andalso
                al_pairp(al_cdr(al_car(Facts))) andalso
                al_truthy(xa_air_opt_subst_ll_need_p(al_cdr(al_cdr(al_car(Facts))), Subst))) of
                true -> true;
                false -> xa_air_opt_subst_facts_need_p(al_cdr(Facts), Subst)
            end
        end
    end.

%% Rewrites `len-of` and `len-lin` peer references inside a fact list through subst (dropping non-var rewrites).
xa_air_opt_subst_facts(Facts, Subst, Acc) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Facts),
            case ((is_list(F) andalso F =/= []) andalso
                (al_car(F) =:= "len-of") andalso
                al_pairp(al_cdr(F)) andalso
                maps:is_key(al_nth(1, F), Subst)) of
                true -> Rep = xa_air_opt_subst_resolve([var, al_nth(1, F)], Subst, 0),
                xa_air_opt_subst_facts(
                    al_cdr(Facts),
                    Subst,
                    case ((is_list(Rep) andalso Rep =/= []) andalso (al_car(Rep) =:= var)) of
                        true -> al_cons(["len-of", al_car(al_cdr(Rep))], Acc);
                        false -> Acc
                    end
                );
                false -> case ((is_list(F) andalso F =/= []) andalso
                    (al_car(F) =:= "len-lin") andalso
                    al_pairp(al_cdr(F)) andalso
                    al_truthy(xa_air_opt_subst_ll_need_p(al_cdr(al_cdr(F)), Subst))) of
                    true -> Nts = xa_air_opt_subst_ll_terms(al_cdr(al_cdr(F)), Subst, nil),
                    xa_air_opt_subst_facts(
                        al_cdr(Facts),
                        Subst,
                        case (Nts =:= drop) of
                            true -> Acc;
                            false -> al_cons(["len-lin" | al_cons(al_nth(1, F), Nts)], Acc)
                        end
                    );
                    false -> xa_air_opt_subst_facts(al_cdr(Facts), Subst, al_cons(F, Acc))
                end
            end
    end.

%% Rewrites an instruction's operands and ("len-of" v) facts via a substitution map, keeping h.refine's first arg a 'var
%% so verifier invariants hold when a refined value folds to a constant.
xa_air_opt_subst_inst(Ins, Subst) ->
    case (al_len(Subst) =:= 0) of
        true -> Ins;
        false ->
            Args = xa_air_inst_args(Ins),
            Facts = xa_air_inst_facts(Ins),
            Nargs = xa_air_opt_subst_ops_if_changed(Args, Args, Subst),
            Nfacts = case ((is_list(Facts) andalso Facts =/= []) andalso
                al_truthy(xa_air_opt_subst_facts_need_p(Facts, Subst))) of
                true -> xa_air_opt_subst_facts(Facts, Subst, nil);
                false -> Facts
            end,
            case ((Nargs =:= Args) andalso (Nfacts =:= Facts)) of
                true -> Ins;
                false ->
                    Op = xa_air_inst_op(Ins),
                    KeptArgs = case ((not (Args =:= Nargs)) andalso
                        (is_list(Nargs) andalso Nargs =/= []) andalso
                        ((Op =:= "h.refine") orelse (Op =:= 'h.refine')) andalso
                        (not (xa_air_v_op_tag(al_car(Nargs)) =:= var))) of
                        true -> al_cons(al_car(Args), al_cdr(Nargs));
                        false -> Nargs
                    end,
                    xa_air_mk_inst(
                        xa_air_inst_dsts(Ins),
                        Op,
                        KeptArgs,
                        Nfacts,
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    )
            end
    end.

%% Applies operand substitution to every instruction in a block's instruction vector.
xa_air_opt_subst_insts_loop(Insts, I, N, Subst, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_air_opt_subst_insts_loop(
                Insts,
                al_wrap((I + 1)),
                N,
                Subst,
                al_cons(xa_air_opt_subst_inst(al_at(Insts, I), Subst), Acc)
            )
    end.

%% Applies operand substitution to all operands and block-reference args of a block terminator.
xa_air_opt_subst_term(Term, Subst) ->
    case ((Term =:= nil orelse Term =:= []) orelse (al_len(Subst) =:= 0)) of
        true -> Term;
        false ->
            Args = xa_air_term_args(Term),
            Nargs = xa_air_opt_subst_ops_if_changed(Args, Args, Subst),
            case (Nargs =:= Args) of
                true -> Term;
                false -> xa_air_mk_term(xa_air_term_op(Term), Nargs, xa_air_term_src(Term), xa_air_term_attrs(Term))
            end
    end.

%% Reuses unchanged instruction vectors without re-analyzing the unchanged prefix when an edit is found.
% -spec xa_air_opt_subst_insts_if_changed(list(), integer(), integer(), any()) -> any().
xa_air_opt_subst_insts_if_changed(Insts, I, N, Subst) ->
    case (I >= N) of
        true -> Insts;
        false ->
            Ins = al_at(Insts, I),
            Next = xa_air_opt_subst_inst(Ins, Subst),
            case (Ins =:= Next) of
                true -> xa_air_opt_subst_insts_if_changed(Insts, al_wrap((I + 1)), N, Subst);
                false ->
                    xa_air_opt_subst_insts_loop(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Subst,
                        al_cons(Next, xa_air_opt_gvn_prefix(Insts, 0, I, nil))
                    )
            end
    end.

%% True when some block parameter carries a `len-of` fact naming a substituted value.
xa_air_opt_subst_params_need_p(Ps, Subst) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ps)) andalso
            al_pairp(al_cdr(al_car(Ps))) andalso
            al_pairp(al_cdr(al_cdr(al_car(Ps)))) andalso
            al_truthy(xa_air_opt_subst_facts_need_p(al_nth(2, al_car(Ps)), Subst))) of
            true -> true;
            false -> xa_air_opt_subst_params_need_p(al_cdr(Ps), Subst)
        end
    end.

%% Block parameters with their `len-of` facts rewritten through subst (the same list when none needs it), so an
%% eliminated or renamed referent never leaves a dangling parameter fact.
xa_air_opt_subst_params(Ps, Subst) ->
    case (not al_truthy(xa_air_opt_subst_params_need_p(Ps, Subst))) of
        true -> Ps;
        false -> xa_air_opt_subst_params_loop(Ps, Subst, nil)
    end.

%% Tail-recursive list loop backing xa-air-opt-subst-params.
xa_air_opt_subst_params_loop(Ps, Subst, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xa_air_opt_subst_params_loop(
                al_cdr(Ps),
                Subst,
                al_cons(case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P)) andalso al_pairp(al_cdr(al_cdr(P)))) of
                    true -> [al_nth(0, P), al_nth(1, P), xa_air_opt_subst_facts(al_nth(2, P), Subst, nil)];
                    false -> P
                end, Acc)
            )
    end.

%% Finalizes deferred copy/elision substitutions across every instruction, terminator and block-parameter `len-of`
%% fact in a block vector.
xa_air_opt_apply_subst_blks(Blocks, B, Nb, Subst, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            Ninsts = xa_air_opt_subst_insts_if_changed(Insts, 0, al_len(Insts), Subst),
            Nterm = xa_air_opt_subst_term(Term, Subst),
            Params = xa_air_blk_params(Blk),
            Nparams = xa_air_opt_subst_params(Params, Subst),
            Nblk = case ((Ninsts =:= Insts) andalso (Nterm =:= Term) andalso (Nparams =:= Params)) of
                true -> Blk;
                false ->
                    xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        Nparams,
                        Ninsts,
                        Nterm,
                        xa_air_blk_attrs(Blk)
                    )
            end,
            xa_air_opt_apply_subst_blks(Blocks, al_wrap((B + 1)), Nb, Subst, al_cons(Nblk, Acc))
    end.

%% Copies all entries of `src` (key list `ks`) into a fresh unique `!map` `dst`.
% !unique: Dst: !map, -> !map
% -spec xa_air_copy_to_umap(any(), any(), map()) -> map().
xa_air_copy_to_umap(Ks, Src, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false -> xa_air_copy_to_umap(al_cdr(Ks), Src, al_put(Dst, al_car(Ks), maps:get(al_car(Ks), Src, nil)))
    end.

%% Unified in-place `!map` builder for `xa-air-opt-rebuild-blks-loop` and `xa-air-opt-rebuild-vt-loop` (`full-p`:
%% renumber blocks + build `blkidx`, else check `bid == b` and return `(valtbl valord)` or `nil`).
% local
% !unique: Valtbl: !map, Blkidx: !map
% -spec xa_air_opt_rebuild_u(list(), integer(), integer(), any(), any(), any(), integer(), any(), integer(), integer(), any(), any(), any(), map(), any(), integer(), map()) -> any().
xa_air_opt_rebuild_u(Blocks, B, Nb, FullP, BlkAcc, Bparams, CurB, Insts, I, Ni, Dsts, Iop, Ifacts, Valtbl, ValordRev, Vid, Blkidx) ->
    case (is_list(Dsts) andalso Dsts =/= []) of
        true -> D = al_car(Dsts),
        xa_air_opt_rebuild_u(
            Blocks,
            B,
            Nb,
            FullP,
            BlkAcc,
            nil,
            CurB,
            Insts,
            I,
            Ni,
            al_cdr(Dsts),
            Iop,
            Ifacts,
            al_put(Valtbl, al_car(D), [Vid, al_car(al_cdr(D)), Ifacts, CurB, al_wrap((I - 1)), Iop]),
            al_cons(al_car(D), ValordRev),
            al_wrap((Vid + 1)),
            Blkidx
        );
        false -> case (is_list(Bparams) andalso Bparams =/= []) of
            true -> P = al_car(Bparams),
            xa_air_opt_rebuild_u(
                Blocks,
                B,
                Nb,
                FullP,
                BlkAcc,
                al_cdr(Bparams),
                CurB,
                Insts,
                I,
                Ni,
                nil,
                nil,
                nil,
                al_put(Valtbl, al_car(P), [Vid, al_car(al_cdr(P)), al_nth(2, P), CurB, -1, "param"]),
                al_cons(al_car(P), ValordRev),
                al_wrap((Vid + 1)),
                Blkidx
            );
            false -> case (I < Ni) of
                true -> Ins = al_at(Insts, I),
                Ds = xa_air_inst_dsts(Ins),
                case (Ds =:= nil orelse Ds =:= []) of
                    true ->
                        xa_air_opt_rebuild_u(
                            Blocks,
                            B,
                            Nb,
                            FullP,
                            BlkAcc,
                            nil,
                            CurB,
                            Insts,
                            al_wrap((I + 1)),
                            Ni,
                            nil,
                            nil,
                            nil,
                            Valtbl,
                            ValordRev,
                            Vid,
                            Blkidx
                        );
                    false ->
                        Op = xa_air_inst_op(Ins),
                        Facts = xa_air_inst_facts(Ins),
                        D0 = al_car(Ds),
                        case al_null(al_cdr(Ds)) of
                            true ->
                                xa_air_opt_rebuild_u(
                                    Blocks,
                                    B,
                                    Nb,
                                    FullP,
                                    BlkAcc,
                                    nil,
                                    CurB,
                                    Insts,
                                    al_wrap((I + 1)),
                                    Ni,
                                    nil,
                                    nil,
                                    nil,
                                    al_put(Valtbl, al_car(D0), [Vid, al_car(al_cdr(D0)), Facts, CurB, I, Op]),
                                    al_cons(al_car(D0), ValordRev),
                                    al_wrap((Vid + 1)),
                                    Blkidx
                                );
                            false ->
                                xa_air_opt_rebuild_u(
                                    Blocks,
                                    B,
                                    Nb,
                                    FullP,
                                    BlkAcc,
                                    nil,
                                    CurB,
                                    Insts,
                                    al_wrap((I + 1)),
                                    Ni,
                                    Ds,
                                    Op,
                                    Facts,
                                    Valtbl,
                                    ValordRev,
                                    Vid,
                                    Blkidx
                                )
                        end
                end;
                false -> case (B >= Nb) of
                    true -> case al_truthy(FullP) of
                        true -> [xa_air_list_to_vec(lists:reverse(BlkAcc)), Valtbl, lists:reverse(ValordRev), Blkidx];
                        false -> [Valtbl, lists:reverse(ValordRev)]
                    end;
                    false -> Blk0 = al_at(Blocks, B),
                    Bid = xa_air_blk_id(Blk0),
                    case ((not al_truthy(FullP)) andalso (not (Bid =:= B))) of
                        true -> nil;
                        false ->
                            Bname = xa_air_blk_name(Blk0),
                            Bps = xa_air_blk_params(Blk0),
                            Is = xa_air_blk_insts(Blk0),
                            Nblk = case ((not al_truthy(FullP)) orelse (Bid =:= B)) of
                                true -> Blk0;
                                false -> xa_air_mk_blk(B, Bname, Bps, Is, xa_air_blk_term(Blk0), xa_air_blk_attrs(Blk0))
                            end,
                            xa_air_opt_rebuild_u(
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                FullP,
                                case al_truthy(FullP) of
                                    true -> al_cons(Nblk, BlkAcc);
                                    false -> nil
                                end,
                                Bps,
                                B,
                                Is,
                                0,
                                al_len(Is),
                                nil,
                                nil,
                                nil,
                                Valtbl,
                                ValordRev,
                                Vid,
                                case al_truthy(FullP) of
                                    true -> al_put(Blkidx, Bname, B);
                                    false -> Blkidx
                                end
                            )
                    end
                end
            end
        end
    end.

%% Renumbers blocks contiguously from 0 while rebuilding blkidx, valtbl, and valord.
xa_air_opt_rebuild_blks_loop(Blocks, B, Nb, BlkAcc, Valtbl, ValordRev, Vid, Blkidx) ->
    xa_air_opt_rebuild_u(
        Blocks,
        B,
        Nb,
        true,
        BlkAcc,
        nil,
        B,
        nil,
        0,
        0,
        nil,
        nil,
        nil,
        case (al_len(Valtbl) =:= 0) of
            true -> #{};
            false -> xa_air_copy_to_umap(maps:keys(Valtbl), Valtbl, #{})
        end,
        ValordRev,
        Vid,
        case (al_len(Blkidx) =:= 0) of
            true -> #{};
            false -> xa_air_copy_to_umap(maps:keys(Blkidx), Blkidx, #{})
        end
    ).

%% Reconstructs an AIR function record with fresh valtbl, valord, and blkidx after IR rewrites.
xa_air_opt_rebuild_fn(Fn, Blocks) ->
    Bi = xa_air_opt_rebuild_u(
        Blocks,
        0,
        al_len(Blocks),
        true,
        nil,
        nil,
        0,
        nil,
        0,
        0,
        nil,
        nil,
        nil,
        #{},
        nil,
        0,
        #{}
    ),
    xa_air_mk_fn(
        xa_air_fn_name(Fn),
        xa_air_fn_params(Fn),
        xa_air_fn_rets(Fn),
        xa_air_fn_effects(Fn),
        xa_air_fn_caps(Fn),
        al_nth(0, Bi),
        al_nth(1, Bi),
        al_nth(2, Bi),
        al_nth(3, Bi),
        xa_air_fn_attrs(Fn)
    ).

%% The valtbl and valord walk of xa-air-opt-rebuild-blks-loop for blocks already numbered by position; returns
%% `(valtbl valord)`, or nil as soon as a block's id differs from its index.
% -spec xa_air_opt_rebuild_vt_loop(any(), integer(), integer(), any(), any(), integer()) -> any().
xa_air_opt_rebuild_vt_loop(Blocks, B, Nb, Valtbl, ValordRev, Vid) ->
    xa_air_opt_rebuild_u(
        Blocks,
        B,
        Nb,
        nil,
        nil,
        nil,
        B,
        nil,
        0,
        0,
        nil,
        nil,
        nil,
        case (al_len(Valtbl) =:= 0) of
            true -> #{};
            false -> xa_air_copy_to_umap(maps:keys(Valtbl), Valtbl, #{})
        end,
        ValordRev,
        Vid,
        #{}
    ).

%% xa-air-opt-rebuild-fn for blocks whose `blkidx` (name -> index) is already known, as after pruning: rebuilds only
%% valtbl and valord, falling back to the full rebuild when a block id does not match its position.
xa_air_opt_rebuild_fn_bi(Fn, Blocks, Blkidx) ->
    Vr = xa_air_opt_rebuild_u(
        Blocks,
        0,
        al_len(Blocks),
        nil,
        nil,
        nil,
        0,
        nil,
        0,
        0,
        nil,
        nil,
        nil,
        #{},
        nil,
        0,
        #{}
    ),
    case (Vr =:= nil orelse Vr =:= []) of
        true -> xa_air_opt_rebuild_fn(Fn, Blocks);
        false ->
            xa_air_mk_fn(
                xa_air_fn_name(Fn),
                xa_air_fn_params(Fn),
                xa_air_fn_rets(Fn),
                xa_air_fn_effects(Fn),
                xa_air_fn_caps(Fn),
                Blocks,
                al_nth(0, Vr),
                al_nth(1, Vr),
                Blkidx,
                xa_air_fn_attrs(Fn)
            )
    end.

%% Fast RPO-only CFG helper (skips preds, in-edges, htargets, and idom)
%% Fast fixnum membership check over a short list of block IDs.
xa_air_opt_int_in_list_p(X, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= X) of
            true -> true;
            false -> xa_air_opt_int_in_list_p(X, al_cdr(Xs))
        end
    end.

%% Populates a hash set from a list of block IDs when a block exceeds the linear dedup threshold.
xa_air_opt_ints_to_map(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> xa_air_opt_ints_to_map(al_cdr(Xs), al_put(M, al_car(Xs), true))
    end.

%% Scans terminator or h.catch.enter operands for blk-ref and sw-arm targets, deduplicating in first-seen order.
xa_air_opt_blk_succs_args(Args, Blkidx, Acc, Seen, Cnt) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> [Acc, Seen, Cnt];
        false ->
            A = al_car(Args),
            Tag = case (is_list(A) andalso A =/= []) of
                true -> al_car(A);
                false -> nil
            end,
            Bid = case (Tag =:= 'blk-ref') of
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
            case (Bid =:= nil orelse Bid =:= []) of
                true -> xa_air_opt_blk_succs_args(al_cdr(Args), Blkidx, Acc, Seen, Cnt);
                false -> case (Seen =:= nil orelse Seen =:= []) of
                    true -> case al_truthy(xa_air_opt_int_in_list_p(Bid, Acc)) of
                        true -> xa_air_opt_blk_succs_args(al_cdr(Args), Blkidx, Acc, nil, Cnt);
                        false ->
                            Nacc = al_cons(Bid, Acc),
                            Ncnt = al_wrap((Cnt + 1)),
                            Nseen = case (Ncnt >= 8) of
                                true -> xa_air_opt_ints_to_map(Nacc, #{});
                                false -> nil
                            end,
                            xa_air_opt_blk_succs_args(al_cdr(Args), Blkidx, Nacc, Nseen, Ncnt)
                    end;
                    false -> case maps:is_key(Bid, Seen) of
                        true -> xa_air_opt_blk_succs_args(al_cdr(Args), Blkidx, Acc, Seen, Cnt);
                        false -> xa_air_opt_blk_succs_args(
                            al_cdr(Args),
                            Blkidx,
                            al_cons(Bid, Acc),
                            al_put(Seen, Bid, true),
                            al_wrap((Cnt + 1))
                        )
                    end
                end
            end
    end.

%% Scans block instructions for h.catch.enter and h.case targets without allocating per-block maps.
xa_air_opt_blk_succs_insts(Insts, I, N, Blkidx, Acc, Seen, Cnt) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_inst_op(Ins),
            case ((Op =:= "h.catch.enter") orelse
                (Op =:= 'h.catch.enter') orelse
                (Op =:= "h.case") orelse
                (Op =:= 'h.case')) of
                true ->
                    Res = xa_air_opt_blk_succs_args(xa_air_inst_args(Ins), Blkidx, Acc, Seen, Cnt),
                    xa_air_opt_blk_succs_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Blkidx,
                        al_nth(0, Res),
                        al_nth(1, Res),
                        al_nth(2, Res)
                    );
                false -> xa_air_opt_blk_succs_insts(Insts, al_wrap((I + 1)), N, Blkidx, Acc, Seen, Cnt)
            end
    end.

%% Checks whether any instruction in insts[i..n) is an h.case body-level dispatch.
% local
% -spec xa_air_opt_insts_has_hcase_p(list(), integer(), integer()) -> boolean().
xa_air_opt_insts_has_hcase_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Op = xa_air_inst_op(al_at(Insts, I)),
            case ((Op =:= "h.case") orelse (Op =:= 'h.case')) of
                true -> true;
                false -> xa_air_opt_insts_has_hcase_p(Insts, al_wrap((I + 1)), N)
            end
    end.

%% Checks whether any block in `rpo` contains an h.case instruction whose arm targets must remain live.
% -spec xa_air_opt_rpo_has_hcase_p(any(), list()) -> boolean().
xa_air_opt_rpo_has_hcase_p(Rpo, Blocks) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> nil;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, al_car(Rpo))),
            case al_truthy(xa_air_opt_insts_has_hcase_p(Insts, 0, al_len(Insts))) of
                true -> true;
                false -> xa_air_opt_rpo_has_hcase_p(al_cdr(Rpo), Blocks)
            end
    end.

%% True for a packed `f64` / `f32` vector setter routine (in place or copying): it reads only the `f64` payload of its
%% lane value (the third argument) and stores it raw.
xa_air_opt_fset_rt_p(Rtn) ->
    ((Rtn =:= "rt_fbip_f64_vec_set") orelse
        (Rtn =:= "rt_b_f64_vec_set") orelse
        (Rtn =:= "rt_fbip_f32_vec_set") orelse
        (Rtn =:= "rt_b_f32_vec_set") orelse
        (Rtn =:= "rt_ffi_write_f64") orelse
        (Rtn =:= "rt_ffi_write_f32")).

%% The set `ok` of value names plus every `val` parameter of a reachable non-entry block that each reachable incoming
%% terminator edge feeds a name of the result: the greatest fixpoint over the reachable parameter graph, so a
%% loop-carried parameter fed only by itself and `ok` names joins it while unreachable blocks and dead cycles never do.
%% `bps` maps block names to parameter lists. A function with an `h.case` or `h.catch.enter` (whose targets take values
%% outside terminator edges) or a `handler` block gets `ok` unchanged.
xa_air_opt_edge_fed_params(Blocks, Nb, Bps, Ok) ->
    case ((Nb =< 1) orelse
        al_truthy(xa_air_opt_efp_bail_p(Blocks, 0, Nb)) orelse
        al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb))) of
        true -> Ok;
        false ->
            Rpo = xa_air_opt_rpo_dense(Blocks, xa_air_opt_efp_bidx(Blocks, 0, Nb, #{}), nil, nil),
            Cs = xa_air_opt_efp_cands(Rpo, Blocks, Ok, #{}),
            case (al_len(Cs) =:= 0) of
                true -> Ok;
                false ->
                    Inc = xa_air_opt_efp_incoming(Rpo, Blocks, Bps, #{}),
                    xa_air_opt_efp_merge(maps:keys(Cs), xa_air_opt_efp_fix(maps:keys(Cs), Cs, Inc, Ok, nil), Ok)
            end
    end.

%% Block-name to index map over `blocks` from `b` to `nb`.
% local
xa_air_opt_efp_bidx(Blocks, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false -> xa_air_opt_efp_bidx(Blocks, al_wrap((B + 1)), Nb, al_put(Acc, xa_air_blk_name(al_at(Blocks, B)), B))
    end.

%% True when a block of `blocks` from `b` holds an `h.case` or `h.catch.enter`.
% local
xa_air_opt_efp_bail_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false -> case al_truthy(begin
            Ins = xa_air_blk_insts(al_at(Blocks, B)),
            case xa_air_opt_insts_has_hcase_p(Ins, 0, al_len(Ins)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_opt_efp_catch_p(Ins, 0)
            end
        end) of
            true -> true;
            false -> xa_air_opt_efp_bail_p(Blocks, al_wrap((B + 1)), Nb)
        end
    end.

%% True when an instruction of `ins` from `i` is an `h.catch.enter`.
% local
xa_air_opt_efp_catch_p(Ins, I) ->
    case (I >= al_len(Ins)) of
        true -> nil;
        false -> case (al_str(xa_air_inst_op(al_at(Ins, I))) =:= "h.catch.enter") of
            true -> true;
            false -> xa_air_opt_efp_catch_p(Ins, al_wrap((I + 1)))
        end
    end.

%% The `val` parameters of reachable non-entry blocks in `rpo` not in `ok`, as a set.
% local
xa_air_opt_efp_cands(Rpo, Blocks, Ok, Acc) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Acc;
        false -> case (al_car(Rpo) =:= 0) of
            true -> xa_air_opt_efp_cands(al_cdr(Rpo), Blocks, Ok, Acc);
            false -> xa_air_opt_efp_cands(
                al_cdr(Rpo),
                Blocks,
                Ok,
                xa_air_opt_efp_cand_ps(xa_air_blk_params(al_at(Blocks, al_car(Rpo))), Ok, Acc)
            )
        end
    end.

%% xa-air-opt-efp-cands over one parameter list.
% local
xa_air_opt_efp_cand_ps(Ps, Ok, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> case ((al_str(al_nth(1, al_car(Ps))) =:= "val") andalso (not maps:is_key(al_nth(0, al_car(Ps)), Ok))) of
            true -> xa_air_opt_efp_cand_ps(al_cdr(Ps), Ok, al_put(Acc, al_nth(0, al_car(Ps)), true));
            false -> xa_air_opt_efp_cand_ps(al_cdr(Ps), Ok, Acc)
        end
    end.

%% Map of each parameter to the operands the terminator edges of reachable blocks `rpo` pass it (`bps`: block parameters).
% local
xa_air_opt_efp_incoming(Rpo, Blocks, Bps, Acc) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Acc;
        false ->
            Term = xa_air_blk_term(al_at(Blocks, al_car(Rpo))),
            xa_air_opt_efp_incoming(
                al_cdr(Rpo),
                Blocks,
                Bps,
                case (Term =:= nil orelse Term =:= []) of
                    true -> Acc;
                    false -> xa_air_opt_efp_ops(xa_air_term_args(Term), Bps, Acc)
                end
            )
    end.

%% Adds the edges of a terminator operand list `ops` (`blk-ref`, also inside `sw-arm`) to the incoming map `acc`.
% local
xa_air_opt_efp_ops(Ops, Bps, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            O = al_car(Ops),
            case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'blk-ref')) of
                true -> xa_air_opt_efp_ops(
                    al_cdr(Ops),
                    Bps,
                    xa_air_opt_efp_edge(al_nth(2, O), maps:get(al_nth(1, O), Bps, nil), Acc)
                );
                false -> case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'sw-arm')) of
                    true -> xa_air_opt_efp_ops(al_cons(al_nth(2, O), al_cdr(Ops)), Bps, Acc);
                    false -> xa_air_opt_efp_ops(al_cdr(Ops), Bps, Acc)
                end
            end
    end.

%% Adds each edge argument of `args` to the incoming operands of its parameter in `ps`; a parameter left without an
%% argument gets a nil operand, which no name matches.
% local
xa_air_opt_efp_edge(Args, Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false ->
            P = al_nth(0, al_car(Ps)),
            xa_air_opt_efp_edge(
                case (is_list(Args) andalso Args =/= []) of
                    true -> al_cdr(Args);
                    false -> nil
                end,
                al_cdr(Ps),
                al_put(Acc, P, al_cons(case (is_list(Args) andalso Args =/= []) of
                    true -> al_car(Args);
                    false -> nil
                end, maps:get(P, Acc, nil)))
            )
    end.

%% True when every operand of `ops` is a variable named in `ok` or in the candidate set `cs`.
% local
xa_air_opt_efp_all_p(Ops, Cs, Ok) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false -> case (al_pairp(al_car(Ops)) andalso
            (al_car(al_car(Ops)) =:= var) andalso
            (maps:is_key(al_nth(1, al_car(Ops)), Ok) orelse maps:is_key(al_nth(1, al_car(Ops)), Cs))) of
            true -> xa_air_opt_efp_all_p(al_cdr(Ops), Cs, Ok);
            false -> nil
        end
    end.

%% Greatest fixpoint: drops from `cs` each candidate of `ks` without incoming edges or with an incoming operand outside
%% `ok` and `cs`, rescanning until a pass drops nothing (`chg`). Returns the final candidate set.
% local
xa_air_opt_efp_fix(Ks, Cs, Inc, Ok, Chg) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> case al_truthy(Chg) of
            true -> xa_air_opt_efp_fix(maps:keys(Cs), Cs, Inc, Ok, nil);
            false -> Cs
        end;
        false -> case al_truthy(begin
            Ops = maps:get(al_car(Ks), Inc, nil),
            case (is_list(Ops) andalso Ops =/= []) of
                true ->
                    xa_air_opt_efp_all_p(Ops, Cs, Ok);
                false -> nil
            end
        end) of
            true -> xa_air_opt_efp_fix(al_cdr(Ks), Cs, Inc, Ok, Chg);
            false -> xa_air_opt_efp_fix(al_cdr(Ks), maps:remove(al_car(Ks), Cs), Inc, Ok, true)
        end
    end.

%% `ok` plus the names of `ks` that the final candidate set `cs` holds.
% local
xa_air_opt_efp_merge(Ks, Cs, Ok) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Ok;
        false -> case maps:is_key(al_car(Ks), Cs) of
            true -> xa_air_opt_efp_merge(al_cdr(Ks), Cs, al_put(Ok, al_car(Ks), true));
            false -> xa_air_opt_efp_merge(al_cdr(Ks), Cs, Ok)
        end
    end.

%% Checks in O(B) whether any block carries the "handler" attribute (required for h.catch.enter targets).
xa_air_opt_has_handler_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false -> case al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(al_at(Blocks, B)), "handler")) of
            true -> true;
            false -> xa_air_opt_has_handler_p(Blocks, al_wrap((B + 1)), Nb)
        end
    end.

%% Successor IDs of terminator operands with at most two distinct `blk-ref` targets (the `jump` / `br` shapes),
%% exactly as xa-air-opt-blk-succs-args lists them, without its bookkeeping tuple; 'slow for a `sw-arm` or a third
%% distinct target.
xa_air_opt_blk_succs_2(Args, Blkidx, S1, S2) ->
    case (Args =:= nil orelse Args =:= []) of
        true ->
            case (S1 =:= nil orelse S1 =:= []) of
                true -> nil;
                false -> case (S2 =:= nil orelse S2 =:= []) of
                    true -> [S1];
                    false -> [S1, S2]
                end
            end;
        false ->
            A = al_car(Args),
            Tag = case (is_list(A) andalso A =/= []) of
                true -> al_car(A);
                false -> nil
            end,
            case (Tag =:= 'blk-ref') of
                true -> Bid = maps:get(al_nth(1, A), Blkidx, nil),
                case (Bid =:= nil orelse Bid =:= []) of
                    true -> xa_air_opt_blk_succs_2(al_cdr(Args), Blkidx, S1, S2);
                    false -> case (S1 =:= nil orelse S1 =:= []) of
                        true -> xa_air_opt_blk_succs_2(al_cdr(Args), Blkidx, Bid, nil);
                        false -> case (Bid =:= S1) of
                            true -> xa_air_opt_blk_succs_2(al_cdr(Args), Blkidx, S1, S2);
                            false -> case (S2 =:= nil orelse S2 =:= []) of
                                true -> xa_air_opt_blk_succs_2(al_cdr(Args), Blkidx, S1, Bid);
                                false -> case (Bid =:= S2) of
                                    true -> xa_air_opt_blk_succs_2(al_cdr(Args), Blkidx, S1, S2);
                                    false -> slow
                                end
                            end
                        end
                    end
                end;
                false -> case (Tag =:= 'sw-arm') of
                    true -> slow;
                    false -> xa_air_opt_blk_succs_2(al_cdr(Args), Blkidx, S1, S2)
                end
            end
    end.

%% Collects a block's deduplicated successor IDs from its terminator and (only when scan-insts-p) h.catch.enter ops.
xa_air_opt_blk_succs_opt(Blk, Blkidx, ScanInstsP) ->
    Term = case al_truthy(ScanInstsP) of
        true -> nil;
        false -> xa_air_blk_term(Blk)
    end,
    Fast = case (al_truthy(ScanInstsP) orelse
        (Blkidx =:= nil orelse Blkidx =:= []) orelse
        (Term =:= nil orelse Term =:= [])) of
        true -> slow;
        false -> xa_air_opt_blk_succs_2(xa_air_term_args(Term), Blkidx, nil, nil)
    end,
    case (not (Fast =:= slow)) of
        true -> Fast;
        false -> xa_air_opt_blk_succs_gen(Blk, Blkidx, ScanInstsP)
    end.

%% General case of xa-air-opt-blk-succs-opt.
xa_air_opt_blk_succs_gen(Blk, Blkidx, ScanInstsP) ->
    case (Blkidx =:= nil orelse Blkidx =:= []) of
        true -> nil;
        false ->
            Term = xa_air_blk_term(Blk),
            Tres = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_opt_blk_succs_args(xa_air_term_args(Term), Blkidx, nil, nil, 0)
            end,
            Acc0 = case (Tres =:= nil orelse Tres =:= []) of
                true -> nil;
                false -> al_nth(0, Tres)
            end,
            Seen0 = case (Tres =:= nil orelse Tres =:= []) of
                true -> nil;
                false -> al_nth(1, Tres)
            end,
            Cnt0 = case (Tres =:= nil orelse Tres =:= []) of
                true -> 0;
                false -> al_nth(2, Tres)
            end,
            Acc = case al_truthy(ScanInstsP) of
                true ->
                    Insts = xa_air_blk_insts(Blk),
                    xa_air_opt_blk_succs_insts(Insts, 0, al_len(Insts), Blkidx, Acc0, Seen0, Cnt0);
                false -> Acc0
            end,
            case ((Acc =:= nil orelse Acc =:= []) orelse al_null(al_cdr(Acc))) of
                true -> Acc;
                false -> lists:reverse(Acc)
            end
    end.

%% Collects a block's deduplicated successor IDs directly from its terminator and any h.catch.enter ops.
xa_air_opt_blk_succs(Blk, Blkidx) ->
    xa_air_opt_blk_succs_opt(Blk, Blkidx, true).

%% Maps each reachable block ID in an RPO list to its 0-based RPO rank using direct map updates.
% !unique: M: !map, -> !map
% -spec xa_air_opt_build_rpo_num(any(), any(), map()) -> map().
xa_air_opt_build_rpo_num(Rpo, Idx, M) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> M;
        false -> xa_air_opt_build_rpo_num(al_cdr(Rpo), al_wrap((Idx + 1)), al_put(M, al_car(Rpo), Idx))
    end.

%% Fills a dense RPO rank table in place: slot `b` holds block `b`'s rank (-1 when unreachable) and the last slot the
%% number of reachable blocks.
% local
% !unique: V: !i64-vec, -> !i64-vec
% -spec xa_air_opt_rn_fill(any(), integer(), list(integer())) -> list(integer()).
xa_air_opt_rn_fill(Rpo, Idx, V) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> i64_vec_set(V, al_wrap((al_len(V) - 1)), Idx);
        false -> xa_air_opt_rn_fill(al_cdr(Rpo), al_wrap((Idx + 1)), i64_vec_set(V, al_car(Rpo), Idx))
    end.

%% RPO rank table of the reachable blocks `rpo` of an `nb`-block CFG: the dense table of xa-air-opt-rn-fill up to the
%% dense cap, else the block -> rank map. Read it only through xa-air-opt-rn-get, -has and -count.
% -spec xa_air_opt_rpo_rank(any(), integer()) -> any().
xa_air_opt_rpo_rank(Rpo, Nb) ->
    case (Nb =< xa_air_opt_dense_cap()) of
        true -> xa_air_opt_rn_fill(Rpo, 0, al_vec(lists:duplicate(al_wrap((Nb + 1)), -1)));
        false -> xa_air_opt_build_rpo_num(Rpo, 0, #{})
    end.

%% RPO rank of block `b` in a rank table, or nil when `b` is unreachable or not a block of the table's CFG.
xa_air_opt_rn_get(Rn, B) ->
    case (is_tuple(Rn) andalso element(1, Rn) =:= al_vec) of
        true ->
            case (is_number(B) andalso (B >= 0) andalso (B < al_wrap((al_len(Rn) - 1)))) of
                true ->
                    R = al_at(Rn, B),
                    case (R < 0) of
                        true -> nil;
                        false -> R
                    end;
                false -> nil
            end;
        false -> maps:get(B, Rn, nil)
    end.

%% True when block `b` is reachable in a rank table.
xa_air_opt_rn_has(Rn, B) ->
    case (is_tuple(Rn) andalso element(1, Rn) =:= al_vec) of
        true -> (not al_null(xa_air_opt_rn_get(Rn, B)));
        false -> maps:is_key(B, Rn)
    end.

%% Number of reachable blocks recorded in a rank table.
xa_air_opt_rn_count(Rn) ->
    case (is_tuple(Rn) andalso element(1, Rn) =:= al_vec) of
        true -> al_at(Rn, al_wrap((al_len(Rn) - 1)));
        false -> al_len(Rn)
    end.

%% The block -> rank map of a rank table, for consumers outside this module (dominator construction).
xa_air_opt_rn_map(Rpo, Rn) ->
    case (is_tuple(Rn) andalso element(1, Rn) =:= al_vec) of
        true -> xa_air_opt_build_rpo_num(Rpo, 0, #{});
        false -> Rn
    end.

%% Successor list of block `s`: computed from the block when `succs` is nil, else read from the precomputed table (a
%% vector of successor lists indexed by block id, or a block -> successors map).
xa_air_opt_succs_at(Succs, S, Blocks, Blkidx, ScanInstsP) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> xa_air_opt_blk_succs_opt(al_at(Blocks, S), Blkidx, ScanInstsP);
        false -> case (is_tuple(Succs) andalso element(1, Succs) =:= al_vec) of
            true -> al_at(Succs, S);
            false -> maps:get(S, Succs, nil)
        end
    end.

%% Iterative postorder DFS with dense visitation marks. The current cursor stays in arguments;
%% a saved frame whose last successor is being visited needs only its block ID.
% local
% !unique: Seen: !i64-vec
% -spec xa_air_opt_rpo_dfs_dense(any(), any(), any(), list(integer()), any(), any(), any(), any(), any()) -> any().
xa_air_opt_rpo_dfs_dense(B, Edges, Parents, Seen, Post, Blocks, Blkidx, ScanInstsP, Succs) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true ->
            Next = al_cons(B, Post),
            case (Parents =:= nil orelse Parents =:= []) of
                true -> Next;
                false ->
                    Frame = al_car(Parents),
                    case (is_list(Frame) andalso Frame =/= []) of
                        true ->
                            xa_air_opt_rpo_dfs_dense(
                                al_car(Frame),
                                al_cdr(Frame),
                                al_cdr(Parents),
                                Seen,
                                Next,
                                Blocks,
                                Blkidx,
                                ScanInstsP,
                                Succs
                            );
                        false -> xa_air_opt_rpo_dfs_dense(Frame, nil, al_cdr(Parents), Seen, Next, Blocks, Blkidx, ScanInstsP, Succs)
                    end
            end;
        false ->
            S = al_car(Edges),
            More = al_cdr(Edges),
            case (al_at(Seen, S) =:= 0) of
                true ->
                    Ss = xa_air_opt_succs_at(Succs, S, Blocks, Blkidx, ScanInstsP),
                    xa_air_opt_rpo_dfs_dense(
                        S,
                        Ss,
                        al_cons(case (More =:= nil orelse More =:= []) of
                            true -> B;
                            false -> al_cons(B, More)
                        end, Parents),
                        i64_vec_set(Seen, S, 1),
                        Post,
                        Blocks,
                        Blkidx,
                        ScanInstsP,
                        Succs
                    );
                false -> xa_air_opt_rpo_dfs_dense(B, More, Parents, Seen, Post, Blocks, Blkidx, ScanInstsP, Succs)
            end
    end.

%% For large CFGs, build a sparse successor table instead of copying a large visitation vector in Stage 0.
% local
xa_air_opt_rpo_succs(Blocks, B, Nb, Blkidx, ScanInstsP, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Ss = xa_air_opt_blk_succs_opt(al_at(Blocks, B), Blkidx, ScanInstsP),
            xa_air_opt_rpo_succs(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                ScanInstsP,
                case (Ss =:= nil orelse Ss =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, B, Ss)
                end
            )
    end.

%% Largest block or value count given a dense in-place `!i64-vec` scratch table: 4000 slots (32000 bytes) stay below the
%% 32 KiB young-generation object limit, and bound the whole-vector copy each `i64-vec-set` makes in the Stage-0 VM.
% -spec xa_air_opt_dense_cap() -> integer().
xa_air_opt_dense_cap() ->
    4000.

%% Start RPO at entry, with bounded dense scratch space and a sparse fallback for larger CFGs.
xa_air_opt_rpo_dense(Blocks, Blkidx, ScanInstsP, Succs) ->
    Nb = al_len(Blocks),
    case (Nb =< 0) of
        true -> nil;
        false ->
            S0 = xa_air_opt_succs_at(Succs, 0, Blocks, Blkidx, ScanInstsP),
            case (S0 =:= nil orelse S0 =:= []) of
                true -> [0];
                false -> case (Nb =< xa_air_opt_dense_cap()) of
                    true -> xa_air_opt_rpo_dfs_dense(
                        0,
                        S0,
                        nil,
                        i64_vec_set(al_vec(lists:duplicate(Nb, 0)), 0, 1),
                        nil,
                        Blocks,
                        Blkidx,
                        ScanInstsP,
                        Succs
                    );
                    false -> Sm = case (Succs =:= nil orelse Succs =:= []) of
                        true -> xa_air_opt_rpo_succs(Blocks, 1, Nb, Blkidx, ScanInstsP, al_put(#{}, 0, S0));
                        false -> Succs
                    end,
                    xa_air_v_dfs_rpo_loop([al_cons(0, S0)], al_put(#{}, 0, true), nil, Sm)
                end
            end
    end.

%% Computes reachable RPO ordering and block-to-RPO-rank map from entry block 0, skipping instruction scans when no handler exists.
xa_air_opt_blks_rpo_opt(Blocks, Blkidx, HasHnd) ->
    Rpo = xa_air_opt_rpo_dense(Blocks, Blkidx, HasHnd, nil),
    al_cons(Rpo, xa_air_opt_rpo_rank(Rpo, al_len(Blocks))).

%% Computes reachable RPO ordering and block-to-RPO-rank map from entry block 0 without full CFG/idom.
xa_air_opt_blks_rpo(Blocks, Blkidx) ->
    HasHnd = xa_air_opt_has_handler_p(Blocks, 0, al_len(Blocks)),
    xa_air_opt_blks_rpo_opt(Blocks, Blkidx, HasHnd).

%% Returns the reachable RPO block list and RPO rank map for an AIR function.
xa_air_opt_fn_rpo(Fn) ->
    xa_air_opt_blks_rpo(xa_air_fn_blocks(Fn), xa_air_fn_blkidx(Fn)).

%% Builds full CFG tables (succs, preds, in-edges), reachable RPO order, and immediate dominators.
xa_air_opt_blks_cfg_rpo(Blocks, Blkidx) ->
    Nb = al_len(Blocks),
    Cfg = xa_air_v_build_cfg_loop(Blocks, 0, Nb, Blkidx, #{}, #{}, #{}, #{}, #{}),
    SuccsM = al_nth(1, Cfg),
    PredsM = al_nth(2, Cfg),
    S0 = maps:get(0, SuccsM, nil),
    Rpo = xa_air_v_dfs_rpo_loop([al_cons(0, S0)], al_put(#{}, 0, true), nil, SuccsM),
    RpoNum = xa_air_opt_build_rpo_num(Rpo, 0, #{}),
    Idom = xa_air_v_compute_idom_loop(Rpo, PredsM, al_put(#{}, 0, 0), RpoNum),
    [Cfg, Rpo, RpoNum, Idom].

%% Successor-list vector and predecessor map of blocks `b` down to 0 using `!map`, skipping catch scans without handlers.
% !unique: PredsM: !map
% -spec xa_air_opt_pri_loop(any(), integer(), any(), any(), any(), map()) -> any().
xa_air_opt_pri_loop(Blocks, B, Blkidx, HasHnd, SuccAcc, PredsM) ->
    case (B < 0) of
        true -> al_cons(xa_air_list_to_vec(SuccAcc), PredsM);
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
                    Cres = xa_air_v_catch_edges_insts(Insts, 0, xa_air_v_ninsts(Insts), Blkidx, nil, nil),
                    case (Cres =:= nil orelse Cres =:= []) of
                        true -> Tedges;
                        false -> xa_append_fast(Tedges, al_car(Cres))
                    end;
                false -> Tedges
            end,
            Succs = xa_air_v_edges_to_succs(Alledges, nil),
            xa_air_opt_pri_loop(
                Blocks,
                al_wrap((B - 1)),
                Blkidx,
                HasHnd,
                al_cons(Succs, SuccAcc),
                xa_air_opt_add_preds_u(B, Succs, PredsM)
            )
    end.

%% `(preds-m rpo idom)` of xa-air-opt-blks-cfg-rpo (its `(nth 2 (nth 0 r))`, `(nth 1 r)` and `(nth 3 r)`), without the
%% edge, incoming-edge and handler-target tables, and with a dense RPO walk up to the dense cap.
xa_air_opt_blks_pri(Blocks, Blkidx) ->
    Nb = al_len(Blocks),
    case (Nb > xa_air_opt_dense_cap()) of
        true ->
            Cr = xa_air_opt_blks_cfg_rpo(Blocks, Blkidx),
            [al_nth(2, al_nth(0, Cr)), al_nth(1, Cr), al_nth(3, Cr)];
        false ->
            HasHnd = xa_air_opt_has_handler_p(Blocks, 0, Nb),
            Sp = xa_air_opt_pri_loop(Blocks, al_wrap((Nb - 1)), Blkidx, HasHnd, nil, #{}),
            PredsM = al_cdr(Sp),
            Rpo = xa_air_opt_rpo_dense(Blocks, Blkidx, HasHnd, al_car(Sp)),
            Idom = xa_air_opt_idom_dense(Rpo, PredsM, Nb, xa_air_opt_rpo_rank(Rpo, Nb)),
            [PredsM, Rpo, Idom]
    end.

%% Returns full CFG, RPO, and immediate-dominator tables for an AIR function.
xa_air_opt_fn_cfg_rpo(Fn) ->
    xa_air_opt_blks_cfg_rpo(xa_air_fn_blocks(Fn), xa_air_fn_blkidx(Fn)).

%% Remaps an RPO list of old block IDs through an old-to-new ID table (a map, or the dense table of
%% xa-air-opt-idm-fill), dropping omitted blocks in O(B).
xa_air_opt_remap_rpo(Rpo, IdMap, Acc) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_tuple(IdMap) andalso element(1, IdMap) =:= al_vec) of
            true -> Nid = al_at(IdMap, al_car(Rpo)),
            xa_air_opt_remap_rpo(
                al_cdr(Rpo),
                IdMap,
                case (Nid < 0) of
                    true -> Acc;
                    false -> al_cons(Nid, Acc)
                end
            );
            false -> Nid_1 = maps:get(al_car(Rpo), IdMap, nil),
            xa_air_opt_remap_rpo(
                al_cdr(Rpo),
                IdMap,
                case (Nid_1 =:= nil orelse Nid_1 =:= []) of
                    true -> Acc;
                    false -> al_cons(Nid_1, Acc)
                end
            )
        end
    end.

%% Fills the dense old -> new block ID table of a compaction that keeps block 0 and every reachable block not in
%% `absorbed` (nil for none), numbering kept blocks contiguously in index order; -1 marks a dropped block.
% local
% !unique: V: !i64-vec, -> !i64-vec
% -spec xa_air_opt_idm_fill(integer(), integer(), any(), any(), integer(), list(integer())) -> list(integer()).
xa_air_opt_idm_fill(B, Nb, RpoNum, Absorbed, Next, V) ->
    case (B >= Nb) of
        true -> V;
        false -> case (((B =:= 0) orelse al_truthy(xa_air_opt_rn_has(RpoNum, B))) andalso
            ((Absorbed =:= nil orelse Absorbed =:= []) orelse (not maps:is_key(B, Absorbed)))) of
            true -> xa_air_opt_idm_fill(
                al_wrap((B + 1)),
                Nb,
                RpoNum,
                Absorbed,
                al_wrap((Next + 1)),
                i64_vec_set(V, B, Next)
            );
            false -> xa_air_opt_idm_fill(al_wrap((B + 1)), Nb, RpoNum, Absorbed, Next, V)
        end
    end.

%% Old -> new block ID table for a compaction (see xa-air-opt-idm-fill): dense up to the dense cap, else the map the
%% renumbering loop built.
% -spec xa_air_opt_idm_table(integer(), any(), any(), any()) -> any().
xa_air_opt_idm_table(Nb, RpoNum, Absorbed, IdMap) ->
    case (Nb =< xa_air_opt_dense_cap()) of
        true -> xa_air_opt_idm_fill(0, Nb, RpoNum, Absorbed, 0, al_vec(lists:duplicate(Nb, -1)));
        false -> IdMap
    end.

%% Initial old -> new ID map of a renumbering loop: none when xa-air-opt-idm-table rebuilds a dense table afterwards.
% -spec xa_air_opt_idm_init(integer()) -> any().
xa_air_opt_idm_init(Nb) ->
    case (Nb =< xa_air_opt_dense_cap()) of
        true -> nil;
        false -> #{}
    end.

%% Retains entry block 0 and reachable blocks while renumbering contiguously and recording old-to-new IDs in one pass
%% (only into a non-nil `id-map`).
xa_air_opt_prune_renum_loop(Blocks, B, Nb, RpoNum, NextId, BlkAcc, Blkidx, IdMap) ->
    case (B >= Nb) of
        true -> [xa_air_list_to_vec(lists:reverse(BlkAcc)), Blkidx, IdMap];
        false -> case ((B =:= 0) orelse al_truthy(xa_air_opt_rn_has(RpoNum, B))) of
            true -> Blk0 = al_at(Blocks, B),
            Bname = xa_air_blk_name(Blk0),
            Nblk = case (B =:= NextId) of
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
            xa_air_opt_prune_renum_loop(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                RpoNum,
                al_wrap((NextId + 1)),
                al_cons(Nblk, BlkAcc),
                al_put(Blkidx, Bname, NextId),
                case (IdMap =:= nil orelse IdMap =:= []) of
                    true -> nil;
                    false -> al_put(IdMap, B, NextId)
                end
            );
            false -> xa_air_opt_prune_renum_loop(Blocks, al_wrap((B + 1)), Nb, RpoNum, NextId, BlkAcc, Blkidx, IdMap)
        end
    end.

%% Drops CFG-unreachable blocks via RPO reachability and renumbers surviving blocks in-place, preserving mapped RPO.
xa_air_opt_prune_unreachable_with_rpo(Blocks, Blkidx, RrOpt) ->
    Nb = al_len(Blocks),
    case (Nb =< 1) of
        true ->
            [
                Blocks,
                Blkidx,
                nil,
                case (Nb =:= 1) of
                    true -> [0];
                    false -> nil
                end
            ];
        false ->
            Rr0 = case (RrOpt =:= nil orelse RrOpt =:= []) of
                true -> xa_air_opt_blks_rpo(Blocks, Blkidx);
                false -> RrOpt
            end,
            Rr = case ((xa_air_opt_rn_count(al_cdr(Rr0)) < Nb) andalso
                al_truthy(xa_air_opt_rpo_has_hcase_p(al_car(Rr0), Blocks))) of
                true -> xa_air_opt_blks_rpo_opt(Blocks, Blkidx, true);
                false -> Rr0
            end,
            Rpo = al_car(Rr),
            RpoNum = al_cdr(Rr),
            case (xa_air_opt_rn_count(RpoNum) =:= Nb) of
                true -> [Blocks, Blkidx, nil, Rpo];
                false ->
                    Pr = xa_air_opt_prune_renum_loop(Blocks, 0, Nb, RpoNum, 0, nil, #{}, xa_air_opt_idm_init(Nb)),
                    Nrpo = xa_air_opt_remap_rpo(Rpo, xa_air_opt_idm_table(Nb, RpoNum, nil, al_nth(2, Pr)), nil),
                    [al_nth(0, Pr), al_nth(1, Pr), true, Nrpo]
            end
    end.

%% Prunes unreachable blocks without a precomputed RPO, returning `(blocks blkidx changed-p)`.
xa_air_opt_prune_unreachable_core(Blocks, Blkidx) ->
    Pr = xa_air_opt_prune_unreachable_with_rpo(Blocks, Blkidx, nil),
    [al_nth(0, Pr), al_nth(1, Pr), al_nth(2, Pr)].

%% Prunes unreachable blocks from an AIR function and rebuilds metadata when blocks are removed.
xa_air_opt_prune_unreachable(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Pr = xa_air_opt_prune_unreachable_core(Blocks, xa_air_fn_blkidx(Fn)),
    case al_null(al_nth(2, Pr)) of
        true -> Fn;
        false -> xa_air_opt_rebuild_fn(Fn, al_nth(0, Pr))
    end.

%% Effect-safe DCE (shared between H and L)
%% Computes an instruction's effects using the descriptor already looked up by the caller.
% -spec xa_air_opt_inst_eff_with_info(any(), list()) -> integer().
xa_air_opt_inst_eff_with_info(Inst, Info) ->
    Attrs = xa_air_inst_attrs(Inst),
    OpEff = xa_air_v_op_eff(Info),
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> OpEff;
        false -> (OpEff bor al_cdr(xa_air_v_attr_eff_mask(Attrs, 0, nil)))
    end.

%% Computes base and explicit effects; unknown opcodes conservatively have every effect.
% -spec xa_air_opt_inst_eff_mask(any()) -> integer().
xa_air_opt_inst_eff_mask(Inst) ->
    Info = xa_air_op_info(xa_air_inst_op(Inst)),
    case (Info =:= nil orelse Info =:= []) of
        true -> 511;
        false -> xa_air_opt_inst_eff_with_info(Inst, Info)
    end.

%% Identifies scoping/tagging ops (l.tag, catch/arena enter/exit, h.fuel) that DCE must never remove.
% -spec xa_air_opt_protected_op_p(string()) -> boolean().
xa_air_opt_protected_op_p(Opstr) ->
    ((Opstr =:= "l.tag") orelse
        (Opstr =:= "h.catch.enter") orelse
        (Opstr =:= "h.catch.exit") orelse
        (Opstr =:= "h.arena.enter") orelse
        (Opstr =:= "h.arena.exit") orelse
        (Opstr =:= "h.fuel")).

%% Fast-path predicate for 0-effect, non-protected AIR-H/AIR-L ops that DCE may drop when unused and unattributed.
xa_air_opt_dce_pure_fast_p(Opstr) ->
    case (al_len(Opstr) < 3) of
        true -> nil;
        false ->
            C0 = al_at(Opstr, 0),
            C2 = al_at(Opstr, 2),
            case (C0 =:= 104) of
                true -> (((C2 =:= 99) andalso (Opstr =:= "h.const")) orelse
                    ((C2 =:= 105) andalso (Opstr =:= "h.is")) orelse
                    ((C2 =:= 110) andalso (Opstr =:= "h.null?")));
                false -> case (not (C0 =:= 108)) of
                    true -> nil;
                    false -> case (C2 =:= 97) of
                        true -> ((Opstr =:= "l.add") orelse (Opstr =:= "l.and"));
                        false -> case (C2 =:= 101) of
                            true -> (Opstr =:= "l.eq");
                            false -> case (C2 =:= 102) of
                                true -> (Opstr =:= "l.fix.word");
                                false -> case (C2 =:= 103) of
                                    true -> ((Opstr =:= "l.gt") orelse (Opstr =:= "l.ge"));
                                    false -> case (C2 =:= 108) of
                                        true -> ((Opstr =:= "l.lt") orelse (Opstr =:= "l.le"));
                                        false -> case (C2 =:= 109) of
                                            true -> (Opstr =:= "l.mul");
                                            false -> case (C2 =:= 110) of
                                                true -> ((Opstr =:= "l.ne") orelse (Opstr =:= "l.neg") orelse (Opstr =:= "l.not"));
                                                false -> case (C2 =:= 111) of
                                                    true -> (Opstr =:= "l.or");
                                                    false -> case (C2 =:= 115) of
                                                        true -> ((Opstr =:= "l.sub") orelse
                                                            (Opstr =:= "l.shl") orelse
                                                            (Opstr =:= "l.shr") orelse
                                                            (Opstr =:= "l.sar") orelse
                                                            (Opstr =:= "l.select") orelse
                                                            (Opstr =:= "l.sext"));
                                                        false -> case (C2 =:= 117) of
                                                            true -> ((Opstr =:= "l.ult") orelse
                                                                (Opstr =:= "l.ule") orelse
                                                                (Opstr =:= "l.ugt") orelse
                                                                (Opstr =:= "l.uge"));
                                                            false -> case (C2 =:= 118) of
                                                                true -> (Opstr =:= "l.val.bits");
                                                                false -> case (C2 =:= 120) of
                                                                    true -> (Opstr =:= "l.xor");
                                                                    false -> case (C2 =:= 122) of
                                                                        true -> (Opstr =:= "l.zext");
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
    end.

%% Tests effects only after all destinations are known dead; retain every original DCE exclusion.
% local
xa_air_opt_dce_dead_effects_p(Inst, Single) ->
    Op = xa_air_inst_op(Inst),
    Opstr = case is_list(Op) of
        true -> Op;
        false -> al_str(Op)
    end,
    case case al_truthy(Single) of
        true ->
            case al_null(xa_air_inst_attrs(Inst)) of
                true ->
                    xa_air_opt_dce_pure_fast_p(Opstr);
                false -> nil
            end;
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((not al_truthy(xa_air_opt_protected_op_p(Opstr))) andalso
                ((xa_air_opt_inst_eff_mask(Inst) band 510) =:= 0))
    end.

%% Checks whether an instruction is dead and effect-safe to drop: non-protected, no non-read
%% effects (mask & 510 == 0), at least one destination, and zero remaining destination uses.
% -spec xa_air_opt_dce_droppable_p(any(), xa_air_opt_use_map()) -> boolean().
xa_air_opt_dce_droppable_p(Inst, UsesM) ->
    Dsts = xa_air_inst_dsts(Inst),
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Dsts)) of
            true -> case (not maps:is_key(al_car(al_car(Dsts)), UsesM)) of
                true ->
                    xa_air_opt_dce_dead_effects_p(Inst, true);
                false -> nil
            end;
            false -> case al_truthy(xa_air_opt_all_dsts_unused_p(Dsts, UsesM)) of
                true ->
                    xa_air_opt_dce_dead_effects_p(Inst, nil);
                false -> nil
            end
        end
    end.

%% Verifies that none of an instruction's destination SSA names appear in the live use-count map.
% -spec xa_air_opt_all_dsts_unused_p(list(), xa_air_opt_use_map()) -> boolean().
xa_air_opt_all_dsts_unused_p(Dsts, UsesM) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> true;
        false -> case maps:is_key(xa_air_v_dst_name(al_car(Dsts)), UsesM) of
            true -> nil;
            false -> xa_air_opt_all_dsts_unused_p(al_cdr(Dsts), UsesM)
        end
    end.

%% Counts uses directly from a worklist, without projecting a second list of SSA names.
% -spec xa_air_opt_count_uses_ops(list(), xa_air_opt_use_map()) -> xa_air_opt_use_map().
xa_air_opt_count_uses_ops(Wl, UsesM) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> UsesM;
        false ->
            Op = al_car(Wl),
            Rem = al_cdr(Wl),
            case (not (is_list(Op) andalso Op =/= [])) of
                true -> xa_air_opt_count_uses_ops(Rem, UsesM);
                false ->
                    Tag = al_car(Op),
                    case (Tag =:= var) of
                        true -> V = al_car(al_cdr(Op)),
                        C0 = maps:get(V, UsesM, nil),
                        xa_air_opt_count_uses_ops(
                            Rem,
                            al_put(UsesM, V, case (C0 =:= nil orelse C0 =:= []) of
                                true -> 1;
                                false -> al_wrap((C0 + 1))
                            end)
                        );
                        false -> case (Tag =:= 'blk-ref') of
                            true -> Args = al_nth(2, Op),
                            xa_air_opt_count_uses_ops(
                                case (Rem =:= nil orelse Rem =:= []) of
                                    true -> Args;
                                    false -> xa_rev_prepend(Args, Rem)
                                end,
                                UsesM
                            );
                            false -> case (Tag =:= 'sw-arm') of
                                true -> Bref = al_nth(2, Op),
                                case ((is_list(Bref) andalso Bref =/= []) andalso (al_car(Bref) =:= 'blk-ref')) of
                                    true ->
                                        Args_1 = al_nth(2, Bref),
                                        xa_air_opt_count_uses_ops(
                                            case (Rem =:= nil orelse Rem =:= []) of
                                                true -> Args_1;
                                                false -> xa_rev_prepend(Args_1, Rem)
                                            end,
                                            UsesM
                                        );
                                    false -> xa_air_opt_count_uses_ops(Rem, UsesM)
                                end;
                                false -> xa_air_opt_count_uses_ops(Rem, UsesM)
                            end
                        end
                    end
            end
    end.

%% Increments use counts in the live use-count map for each SSA variable referenced by an op.
% -spec xa_air_opt_inc_vars_uses(xa_air_opt_str_list(), xa_air_opt_use_map()) -> xa_air_opt_use_map().
xa_air_opt_inc_vars_uses(Vars, UsesM) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> UsesM;
        false ->
            V = al_car(Vars),
            C0 = maps:get(V, UsesM, nil),
            C = case (C0 =:= nil orelse C0 =:= []) of
                true -> 1;
                false -> al_wrap((C0 + 1))
            end,
            xa_air_opt_inc_vars_uses(al_cdr(Vars), al_put(UsesM, V, C))
    end.

%% Decrements operand use counts when DCE drops an instruction, deleting entries that hit zero
%% so newly dead upstream definitions are exposed within the same backward sweep.
% -spec xa_air_opt_dec_vars_uses(xa_air_opt_str_list(), xa_air_opt_use_map()) -> xa_air_opt_use_map().
xa_air_opt_dec_vars_uses(Vars, UsesM) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> UsesM;
        false ->
            V = al_car(Vars),
            C = maps:get(V, UsesM, nil),
            case (C =:= nil orelse C =:= []) of
                true -> xa_air_opt_dec_vars_uses(al_cdr(Vars), UsesM);
                false ->
                    xa_air_opt_dec_vars_uses(
                        al_cdr(Vars),
                        case (C =< 1) of
                            true -> maps:remove(V, UsesM);
                            false -> al_put(UsesM, V, al_wrap((C - 1)))
                        end
                    )
            end
    end.

%% Accumulates SSA variable use counts across all instructions in a basic block without intermediate list allocation.
% -spec xa_air_opt_count_uses_insts(list(), integer(), integer(), xa_air_opt_use_map()) -> xa_air_opt_use_map().
xa_air_opt_count_uses_insts(Insts, I, N, UsesM) ->
    case (I >= N) of
        true -> UsesM;
        false ->
            xa_air_opt_count_uses_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_air_opt_count_uses_ops(xa_air_inst_args(al_at(Insts, I)), UsesM)
            )
    end.

%% Computes whole-function SSA variable use counts across all instructions and terminators.
% -spec xa_air_opt_count_uses_blks(list(), integer(), integer(), xa_air_opt_use_map()) -> xa_air_opt_use_map().
xa_air_opt_count_uses_blks(Blocks, B, Nb, UsesM) ->
    case (B >= Nb) of
        true -> UsesM;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            U1 = xa_air_opt_count_uses_insts(Insts, 0, al_len(Insts), UsesM),
            U2 = case (Term =:= nil orelse Term =:= []) of
                true -> U1;
                false -> xa_air_opt_count_uses_ops(xa_air_term_args(Term), U1)
            end,
            xa_air_opt_count_uses_blks(Blocks, al_wrap((B + 1)), Nb, U2)
    end.

%% Decrements SSA variable use counts directly from an operand worklist (descending into blk-ref and sw-arm args)
%% without allocating an intermediate var list, deleting entries that hit zero to expose upstream dead ops immediately.
% -spec xa_air_opt_dec_uses_ops(list(), xa_air_opt_use_map()) -> xa_air_opt_use_map().
xa_air_opt_dec_uses_ops(Wl, UsesM) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> UsesM;
        false ->
            Op = al_car(Wl),
            Rem = al_cdr(Wl),
            case (not (is_list(Op) andalso Op =/= [])) of
                true -> xa_air_opt_dec_uses_ops(Rem, UsesM);
                false ->
                    Tag = al_car(Op),
                    case (Tag =:= var) of
                        true -> V = al_car(al_cdr(Op)),
                        C = maps:get(V, UsesM, nil),
                        case (C =:= nil orelse C =:= []) of
                            true -> xa_air_opt_dec_uses_ops(Rem, UsesM);
                            false ->
                                xa_air_opt_dec_uses_ops(
                                    Rem,
                                    case (C =< 1) of
                                        true -> maps:remove(V, UsesM);
                                        false -> al_put(UsesM, V, al_wrap((C - 1)))
                                    end
                                )
                        end;
                        false -> case (Tag =:= 'blk-ref') of
                            true -> Args = al_nth(2, Op),
                            xa_air_opt_dec_uses_ops(
                                case (Rem =:= nil orelse Rem =:= []) of
                                    true -> Args;
                                    false -> xa_rev_prepend(Args, Rem)
                                end,
                                UsesM
                            );
                            false -> case (Tag =:= 'sw-arm') of
                                true -> Bref = al_nth(2, Op),
                                case ((is_list(Bref) andalso Bref =/= []) andalso (al_car(Bref) =:= 'blk-ref')) of
                                    true ->
                                        Args_1 = al_nth(2, Bref),
                                        xa_air_opt_dec_uses_ops(
                                            case (Rem =:= nil orelse Rem =:= []) of
                                                true -> Args_1;
                                                false -> xa_rev_prepend(Args_1, Rem)
                                            end,
                                            UsesM
                                        );
                                    false -> xa_air_opt_dec_uses_ops(Rem, UsesM)
                                end;
                                false -> xa_air_opt_dec_uses_ops(Rem, UsesM)
                            end
                        end
                    end
            end
    end.

%% Sweeps a block's instructions backwards, deleting dead effect-safe ops and updating use counts.
%% Skips the untouched suffix until the first deletion, then builds only the shortened vector.
% -spec xa_air_opt_dce_filter_rev(list(), integer(), xa_air_opt_use_map(), list(), boolean()) -> list().
xa_air_opt_dce_filter_rev(Insts, I, UsesM, Acc, Changed) ->
    case (I < 0) of
        true ->
            [
                case al_truthy(Changed) of
                    true -> xa_air_list_to_vec(Acc);
                    false -> Insts
                end,
                UsesM,
                Changed
            ];
        false ->
            Ins = al_at(Insts, I),
            case al_truthy(xa_air_opt_dce_droppable_p(Ins, UsesM)) of
                true ->
                    xa_air_opt_dce_filter_rev(
                        Insts,
                        al_wrap((I - 1)),
                        xa_air_opt_dec_uses_ops(xa_air_inst_args(Ins), UsesM),
                        case al_truthy(Changed) of
                            true -> Acc;
                            false -> xa_air_opt_dce_copy_suffix(Insts, al_wrap((I + 1)), al_wrap((al_len(Insts) - 1)), nil)
                        end,
                        true
                    );
                false ->
                    xa_air_opt_dce_filter_rev(
                        Insts,
                        al_wrap((I - 1)),
                        UsesM,
                        case al_truthy(Changed) of
                            true -> al_cons(Ins, Acc);
                            false -> nil
                        end,
                        Changed
                    )
            end
    end.

%% Copies the already-checked suffix only when a DCE deletion requires a new vector.
% -spec xa_air_opt_dce_copy_suffix(list(), integer(), integer(), list()) -> list().
xa_air_opt_dce_copy_suffix(Insts, Start, I, Acc) ->
    case (I < Start) of
        true -> Acc;
        false -> xa_air_opt_dce_copy_suffix(Insts, Start, al_wrap((I - 1)), al_cons(al_at(Insts, I), Acc))
    end.

%% Runs one reverse-RPO backward DCE sweep over blocks so cascading dead chains collapse in one pass.
% -spec xa_air_opt_dce_rev_rpo_blks(xa_air_opt_int_list(), list(), xa_air_opt_use_map(), map(), boolean()) -> list().
xa_air_opt_dce_rev_rpo_blks(RevRpo, Blocks, UsesM, BlksM, Changed) ->
    case (RevRpo =:= nil orelse RevRpo =:= []) of
        true -> [BlksM, UsesM, Changed];
        false ->
            B = al_car(RevRpo),
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            N = al_len(Insts),
            case (N =:= 0) of
                true -> xa_air_opt_dce_rev_rpo_blks(al_cdr(RevRpo), Blocks, UsesM, BlksM, Changed);
                false ->
                    Fr = xa_air_opt_dce_filter_rev(Insts, al_wrap((N - 1)), UsesM, nil, nil),
                    Ninsts = al_nth(0, Fr),
                    Uses1 = al_nth(1, Fr),
                    Bchg = al_nth(2, Fr),
                    NblksM = case (Bchg =:= nil orelse Bchg =:= []) of
                        true -> BlksM;
                        false ->
                            al_put(BlksM, B, xa_air_mk_blk(
    xa_air_blk_id(Blk),
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    Ninsts,
    xa_air_blk_term(Blk),
    xa_air_blk_attrs(Blk)
))
                    end,
                    xa_air_opt_dce_rev_rpo_blks(
                        al_cdr(RevRpo),
                        Blocks,
                        Uses1,
                        NblksM,
                        case Changed of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Bchg end
                    )
            end
    end.

%% Runs one backward DCE sweep in reverse block-index order, rebuilding the block vector directly.
% -spec xa_air_opt_dce_rev_idx_blks(list(), integer(), xa_air_opt_use_map(), list(), boolean()) -> {any(), any()}.
xa_air_opt_dce_rev_idx_blks(Blocks, B, UsesM, Acc, Changed) ->
    case (B < 0) of
        true -> al_cons(xa_air_list_to_vec(Acc), Changed);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            N = al_len(Insts),
            case (N =:= 0) of
                true -> xa_air_opt_dce_rev_idx_blks(Blocks, al_wrap((B - 1)), UsesM, al_cons(Blk, Acc), Changed);
                false ->
                    Fr = xa_air_opt_dce_filter_rev(Insts, al_wrap((N - 1)), UsesM, nil, nil),
                    Ninsts = al_nth(0, Fr),
                    Uses1 = al_nth(1, Fr),
                    Bchg = al_nth(2, Fr),
                    Nblk = case (Bchg =:= nil orelse Bchg =:= []) of
                        true -> Blk;
                        false ->
                            xa_air_mk_blk(
                                xa_air_blk_id(Blk),
                                xa_air_blk_name(Blk),
                                xa_air_blk_params(Blk),
                                Ninsts,
                                xa_air_blk_term(Blk),
                                xa_air_blk_attrs(Blk)
                            )
                    end,
                    xa_air_opt_dce_rev_idx_blks(
                        Blocks,
                        al_wrap((B - 1)),
                        Uses1,
                        al_cons(Nblk, Acc),
                        case Changed of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Bchg end
                    )
            end
    end.

%% Iterates reverse-index DCE up to a fixed pass limit until reaching a fixed point.
% -spec xa_air_opt_dce_loop_st(list(), integer(), boolean()) -> {any(), any()}.
xa_air_opt_dce_loop_st(Blocks, RemIters, AnyChanged) ->
    case (RemIters =< 0) of
        true -> al_cons(Blocks, AnyChanged);
        false ->
            Nb = al_len(Blocks),
            UsesM = xa_air_opt_count_uses_blks(Blocks, 0, Nb, #{}),
            Pr = xa_air_opt_dce_rev_idx_blks(Blocks, al_wrap((Nb - 1)), UsesM, nil, nil),
            case al_null(al_cdr(Pr)) of
                true -> al_cons(Blocks, AnyChanged);
                false -> xa_air_opt_dce_loop_st(al_car(Pr), al_wrap((RemIters - 1)), true)
            end
    end.

%% Runs bounded reverse-index DCE and returns only the resulting block vector.
% -spec xa_air_opt_dce_loop(list(), integer()) -> list().
xa_air_opt_dce_loop(Blocks, RemIters) ->
    al_car(xa_air_opt_dce_loop_st(Blocks, RemIters, nil)).

%% Fact matching & disjointness helpers shared by AIR-H, GVN and AIR-L.
%% Converts an AIR-H check kind name into its canonical fact form ("fix" or ("kind" k)).
xa_air_opt_h_kind_to_fact(K) ->
    case (K =:= "fix") of
        true -> "fix";
        false -> case (not al_null(xa_air_kind_info(K))) of
            true -> ["kind", K];
            false -> nil
        end
    end.

%% Extracts the low-3-bit runtime value tag (0..7) implied by a single fact, or -1 if unknown.
xa_air_opt_h_fact_tag(F) ->
    case (F =:= "fix") of
        true -> 0;
        false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= "tag")) of
            true -> al_nth(1, F);
            false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= "kind")) of
                true -> Ki = xa_air_kind_info(al_nth(1, F)),
                case (Ki =:= nil orelse Ki =:= []) of
                    true -> -1;
                    false -> al_nth(1, Ki)
                end;
                false -> -1
            end
        end
    end.

%% Returns the first concrete runtime value tag implied by a fact list, or -1 if none.
xa_air_opt_h_facts_known_tag(Flist) ->
    case (Flist =:= nil orelse Flist =:= []) of
        true -> -1;
        false ->
            Tg = xa_air_opt_h_fact_tag(al_car(Flist)),
            case (Tg >= 0) of
                true -> Tg;
                false -> xa_air_opt_h_facts_known_tag(al_cdr(Flist))
            end
    end.

%% Extracts the first explicit ("kind" k) entry from a fact list, or nil if absent.
xa_air_opt_h_facts_known_kind(Flist) ->
    case (Flist =:= nil orelse Flist =:= []) of
        true -> nil;
        false ->
            F = al_car(Flist),
            case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= "kind")) of
                true -> al_nth(1, F);
                false -> xa_air_opt_h_facts_known_kind(al_cdr(Flist))
            end
    end.

%% Normalizes shorthand AIR-H kind aliases (str/sym/clo/struct) to canonical kind names.
xa_air_opt_h_kind_norm(K) ->
    case (K =:= "str") of
        true -> "string";
        false -> case (K =:= "sym") of
            true -> "symbol";
            false -> case (K =:= "clo") of
                true -> "closure";
                false -> case (K =:= "struct") of
                    true -> "vec";
                    false -> K
                end
            end
        end
    end.

%% Checks whether a kind belongs to the vec family (vec, raw-f64-struct, or raw-i64-struct).
xa_air_opt_h_vec_subkind_p(K) ->
    Kn = xa_air_opt_h_kind_norm(K),
    ((Kn =:= "vec") orelse (Kn =:= "raw-f64-struct") orelse (Kn =:= "raw-i64-struct")).

%% Maps a normalized AIR-H kind name to its runtime 3-bit value tag, or -1 if union/unknown.
xa_air_opt_h_kind_tag(K) ->
    Kn = xa_air_opt_h_kind_norm(K),
    case (Kn =:= "fix") of
        true -> 0;
        false -> case (Kn =:= "nil") of
            true -> 7;
            false -> Ki = xa_air_kind_info(Kn),
            case (Ki =:= nil orelse Ki =:= []) of
                true -> -1;
                false -> al_nth(1, Ki)
            end
        end
    end.

%% Verifies that a kind name is recognized (concrete tag or number/list union) before claiming disjointness.
xa_air_opt_h_known_kind_p(K) ->
    Kn = xa_air_opt_h_kind_norm(K),
    ((Kn =:= "number") orelse (Kn =:= "list") orelse (xa_air_opt_h_kind_tag(Kn) >= 0)).

%% Tests whether a proven kind satisfies a target kind check, respecting vec/list/number subkinds.
xa_air_opt_h_kind_satisfy_p(Kk, Kind) ->
    K1 = xa_air_opt_h_kind_norm(Kk),
    K2 = xa_air_opt_h_kind_norm(Kind),
    case (K1 =:= K2) of
        true -> true;
        false -> case (K2 =:= "vec") of
            true -> xa_air_opt_h_vec_subkind_p(K1);
            false -> case (K2 =:= "list") of
                true -> ((K1 =:= "pair") orelse (K1 =:= "nil"));
                false -> case (K2 =:= "number") of
                    true -> ((K1 =:= "fix") orelse (K1 =:= "bigint") orelse (K1 =:= "f64"));
                    false -> nil
                end
            end
        end
    end.

%% Tests whether a single proven fact ("fix", tag, or kind) entails a target kind check.
xa_air_opt_h_fact_satisfy_p(F, Kind) ->
    K2 = xa_air_opt_h_kind_norm(Kind),
    case (F =:= "fix") of
        true -> ((K2 =:= "fix") orelse (K2 =:= "number"));
        false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= "tag")) of
            true -> Tg = al_nth(1, F),
            case (Tg =:= 0) of
                true -> ((K2 =:= "fix") orelse (K2 =:= "number"));
                false -> case (Tg =:= 1) of
                    true -> ((K2 =:= "pair") orelse (K2 =:= "list"));
                    false -> case (Tg =:= 2) of
                        true -> (K2 =:= "string");
                        false -> case (Tg =:= 3) of
                            true -> (K2 =:= "symbol");
                            false -> case (Tg =:= 4) of
                                true -> (K2 =:= "closure");
                                false -> case (Tg =:= 6) of
                                    true -> ((K2 =:= "bigint") orelse (K2 =:= "number"));
                                    false -> case (Tg =:= 7) of
                                        true -> ((K2 =:= "list") orelse (K2 =:= "nil"));
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end;
            false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= "kind")) of
                true -> xa_air_opt_h_kind_satisfy_p(al_nth(1, F), K2);
                false -> nil
            end
        end
    end.

%% Checks if any fact on a value proves a target kind, enabling h.check elision and h.is true-folding.
xa_air_opt_h_facts_satisfy_p(Flist, Kind) ->
    case (Flist =:= nil orelse Flist =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_opt_h_fact_satisfy_p(al_car(Flist), Kind)) of
            true -> true;
            false -> xa_air_opt_h_facts_satisfy_p(al_cdr(Flist), Kind)
        end
    end.

%% Tests whether two recognized AIR-H kinds are provably disjoint (handling union kinds and tag-5 subkinds)
%% so h.is can safely fold to false.
xa_air_opt_h_kind_disjoint_p(Kk, Kind) ->
    K1 = xa_air_opt_h_kind_norm(Kk),
    K2 = xa_air_opt_h_kind_norm(Kind),
    case ((not al_truthy(xa_air_opt_h_known_kind_p(K1))) orelse
        (not al_truthy(xa_air_opt_h_known_kind_p(K2)))) of
        true -> nil;
        false -> case (K1 =:= K2) of
            true -> nil;
            false -> case (K2 =:= "vec") of
                true -> (not al_truthy(xa_air_opt_h_vec_subkind_p(K1)));
                false -> case (K1 =:= "vec") of
                    true -> (not al_truthy(xa_air_opt_h_vec_subkind_p(K2)));
                    false -> case (K2 =:= "number") of
                        true -> (not ((K1 =:= "fix") orelse (K1 =:= "bigint") orelse (K1 =:= "f64")));
                        false -> case (K1 =:= "number") of
                            true -> (not ((K2 =:= "fix") orelse (K2 =:= "bigint") orelse (K2 =:= "f64")));
                            false -> case (K2 =:= "list") of
                                true -> (not ((K1 =:= "pair") orelse (K1 =:= "nil")));
                                false -> case (K1 =:= "list") of
                                    true -> (not ((K2 =:= "pair") orelse (K2 =:= "nil")));
                                    false -> Tg1 = xa_air_opt_h_kind_tag(K1),
                                    Tg2 = xa_air_opt_h_kind_tag(K2),
                                    case ((Tg1 < 0) orelse (Tg2 < 0)) of
                                        true -> nil;
                                        false -> case (not (Tg1 =:= Tg2)) of
                                            true -> true;
                                            false -> case (Tg1 =:= 5) of
                                                true -> (not (K1 =:= K2));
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
    end.

%% Tests whether a single fact rules out a queried kind while keeping generic tag-5 heap objects conservative.
xa_air_opt_h_fact_disjoint_p(F, Kind) ->
    K2 = xa_air_opt_h_kind_norm(Kind),
    case (F =:= "fix") of
        true -> xa_air_opt_h_kind_disjoint_p("fix", K2);
        false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= "kind")) of
            true -> xa_air_opt_h_kind_disjoint_p(al_nth(1, F), K2);
            false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= "tag")) of
                true -> Tg = al_nth(1, F),
                case (Tg =:= 0) of
                    true -> xa_air_opt_h_kind_disjoint_p("fix", K2);
                    false -> case (Tg =:= 1) of
                        true -> xa_air_opt_h_kind_disjoint_p("pair", K2);
                        false -> case (Tg =:= 2) of
                            true -> xa_air_opt_h_kind_disjoint_p("string", K2);
                            false -> case (Tg =:= 3) of
                                true -> xa_air_opt_h_kind_disjoint_p("symbol", K2);
                                false -> case (Tg =:= 4) of
                                    true -> xa_air_opt_h_kind_disjoint_p("closure", K2);
                                    false -> case (Tg =:= 6) of
                                        true -> xa_air_opt_h_kind_disjoint_p("bigint", K2);
                                        false -> case (Tg =:= 7) of
                                            true -> xa_air_opt_h_kind_disjoint_p("nil", K2);
                                            false -> case (Tg =:= 5) of
                                                true -> case (K2 =:= "list") of
                                                    true -> true;
                                                    false -> case (K2 =:= "number") of
                                                        true -> nil;
                                                        false -> Ktg = xa_air_opt_h_kind_tag(K2),
                                                        ((Ktg >= 0) andalso (not (Ktg =:= 5)))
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
                end;
                false -> nil
            end
        end
    end.

%% True when masked header subtag `k` denotes a fixed-length vector whose element count lives at byte offset +3.
xa_air_opt_dp_vec_subtag_p(K) ->
    ((K =:= 104) orelse
        (K =:= 248) orelse
        (K =:= 136) orelse
        (K =:= 56) orelse
        (K =:= 88) orelse
        (K =:= 184)).

%% Keep only GC-/call-invariant entries (`s104:`, `ref:`, and `shl3:`) from dom-prop `ptr-m` across merges and calls.
xa_air_opt_dp_keep_ptr_inv(Ks, PtrM, Out) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Out;
        false ->
            K = al_car(Ks),
            xa_air_opt_dp_keep_ptr_inv(
                al_cdr(Ks),
                PtrM,
                case (is_list(K) andalso
                    (((al_len(K) >= 5) andalso
                            (al_truthy(string_eq_at(K, 0, "s104:")) orelse al_truthy(string_eq_at(K, 0, "shl3:")))) orelse
                        ((al_len(K) >= 4) andalso al_truthy(string_eq_at(K, 0, "ref:"))))) of
                    true -> al_put(Out, K, maps:get(K, PtrM, nil));
                    false -> Out
                end
            )
    end.

%% Retain immutable `"vl:"` (fixed-length vector element count) keys across dominator merges without extending `"vb:"` live ranges across loops.
xa_air_opt_dp_keep_vl(AddM) ->
    al_map_fold(fun(Out, K, V) -> case (is_list(K) andalso
        (al_len(K) >= 3) andalso
        (al_truthy(string_eq_at(K, 0, "vl:")) orelse al_truthy(string_eq_at(K, 0, "vb:")))) of
        true -> al_put(Out, K, V);
        false -> Out
    end end, #{}, AddM).

%% Propagate non-negative `srng` bounds from `(l.shl base 3)` (`"shl3:<v>" -> base` in `ptr-m`) back to `base`.
%% Sound because `"shl3:"` is recorded only for fit61 `base` (`base * 8` cannot wrap signed i64).
xa_air_opt_l_dp_srng_unshl3_var(Opnd, PtrM, Srng) ->
    case ((al_len(PtrM) =:= 0) orelse (not (xa_air_v_op_tag(Opnd) =:= var))) of
        true -> Srng;
        false ->
            Vn = xa_air_v_op_arg1(Opnd),
            Base = maps:get(("shl3:" ++ Vn), PtrM, nil),
            Rv = case (Base =:= nil orelse Base =:= []) of
                true -> nil;
                false -> maps:get(Vn, Srng, nil)
            end,
            case (Rv =:= nil orelse Rv =:= []) of
                true -> Srng;
                false ->
                    Lo = al_car(Rv),
                    Hi = al_cdr(Rv),
                    Blo = case ((not (Lo =:= nil orelse Lo =:= [])) andalso (Lo >= 0) andalso (Lo =< 1152921504606846968)) of
                        true -> (al_wrap((Lo + 7)) bsr 3);
                        false -> nil
                    end,
                    Bhi = case ((not (Hi =:= nil orelse Hi =:= [])) andalso (Hi >= 0) andalso (Hi =< 1152921504606846975)) of
                        true -> (Hi bsr 3);
                        false -> nil
                    end,
                    case ((Blo =:= nil orelse Blo =:= []) andalso (Bhi =:= nil orelse Bhi =:= [])) of
                        true -> Srng;
                        false -> xa_air_opt_l_dp_srng_tighten(Srng, Base, Blo, Bhi)
                    end
            end
    end.

%% Apply `xa-air-opt-l-dp-srng-edge` and project any tightened `shl3:` bounds back to their unshifted base vars.
xa_air_opt_l_dp_srng_edge_shl(Cinfo, Pol, Valtbl, PtrM, Srng) ->
    S1 = xa_air_opt_l_dp_srng_edge(Cinfo, Pol, Valtbl, Srng),
    case ((S1 =:= Srng) orelse (al_len(PtrM) =:= 0)) of
        true -> S1;
        false ->
            xa_air_opt_l_dp_srng_unshl3_var(
                al_nth(2, Cinfo),
                PtrM,
                xa_air_opt_l_dp_srng_unshl3_var(al_nth(1, Cinfo), PtrM, S1)
            )
    end.

%% True when runtime routine `rtn` returns a packed fixed-length vector with identical subtag and element count as arg 0.
%% Plain `rt_{fbip,b}_vec_set` are excluded because `rt_vec_set_raw` converts raw structs (subtags 120/152) to subtag 104.
xa_air_opt_dp_len_pres_rt_p(Rtn) ->
    (is_list(Rtn) andalso
        ((Rtn =:= "rt_fbip_u8_vec_set") orelse
            (Rtn =:= "rt_b_u8_vec_set") orelse
            (Rtn =:= "rt_fbip_u8_vec_set_u16") orelse
            (Rtn =:= "rt_b_u8_vec_set_u16") orelse
            (Rtn =:= "rt_fbip_u8_vec_set_u32") orelse
            (Rtn =:= "rt_b_u8_vec_set_u32") orelse
            (Rtn =:= "rt_fbip_u8_vec_set_u56") orelse
            (Rtn =:= "rt_b_u8_vec_set_u56") orelse
            (Rtn =:= "rt_fbip_u8_vec_copy") orelse
            (Rtn =:= "rt_b_u8_vec_copy") orelse
            (Rtn =:= "rt_fbip_u8_vec_fill") orelse
            (Rtn =:= "rt_b_u8_vec_fill") orelse
            (Rtn =:= "rt_fbip_u8_vec_copy_str") orelse
            (Rtn =:= "rt_b_u8_vec_copy_str") orelse
            (Rtn =:= "rt_fbip_i64_vec_set") orelse
            (Rtn =:= "rt_b_i64_vec_set") orelse
            (Rtn =:= "rt_fbip_f64_vec_set") orelse
            (Rtn =:= "rt_b_f64_vec_set") orelse
            (Rtn =:= "rt_fbip_i32_vec_set") orelse
            (Rtn =:= "rt_b_i32_vec_set") orelse
            (Rtn =:= "rt_fbip_f32_vec_set") orelse
            (Rtn =:= "rt_b_f32_vec_set"))).

%% Resolve `v` through `ref:` in `pm` (returns `v` when absent).
xa_air_opt_dp_ref_get(V, Pm) ->
    R = case (al_len(Pm) > 0) of
        true -> maps:get(("ref:" ++ V), Pm, nil);
        false -> nil
    end,
    case (R =:= nil orelse R =:= []) of
        true -> V;
        false -> R
    end.

%% Sole `blk-ref` edge argument list from block `pid` to block named `tname`, else nil.
xa_air_opt_dp_pred_eargs(Pid, Tname, Blocks) ->
    Tm = xa_air_blk_term(al_at(Blocks, Pid)),
    Op = case (Tm =:= nil orelse Tm =:= []) of
        true -> "";
        false -> al_str(xa_air_term_op(Tm))
    end,
    As = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tm)
    end,
    case ((Op =:= "jump") andalso
        (is_list(As) andalso As =/= []) andalso
        (xa_air_v_op_tag(al_car(As)) =:= 'blk-ref') andalso
        (xa_air_v_op_arg1(al_car(As)) =:= Tname)) of
        true -> xa_air_v_op_arg2(al_car(As));
        false -> case ((Op =:= "br") andalso
            (is_list(As) andalso As =/= []) andalso
            al_pairp(al_cdr(As)) andalso
            al_pairp(al_cdr(al_cdr(As)))) of
            true -> T1 = al_nth(1, As),
            F1 = al_nth(2, As),
            Mt = ((xa_air_v_op_tag(T1) =:= 'blk-ref') andalso (xa_air_v_op_arg1(T1) =:= Tname)),
            Mf = ((xa_air_v_op_tag(F1) =:= 'blk-ref') andalso (xa_air_v_op_arg1(F1) =:= Tname)),
            case (al_truthy(Mt) andalso (not al_truthy(Mf))) of
                true -> xa_air_v_op_arg2(T1);
                false -> case (al_truthy(Mf) andalso (not al_truthy(Mt))) of
                    true -> xa_air_v_op_arg2(F1);
                    false -> nil
                end
            end;
            false -> nil
        end
    end.

%% Common dominating `ref:` root for parameter index `j` across all predecessors `ps` (using `exit-m`), or nil.
xa_air_opt_dp_join_param_root(Ps, J, Tname, Blocks, ExitM, Root) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Root;
        false ->
            Pid = al_car(Ps),
            Est = maps:get(Pid, ExitM, nil),
            Ea = case (Est =:= nil orelse Est =:= []) of
                true -> nil;
                false -> xa_air_opt_dp_pred_eargs(Pid, Tname, Blocks)
            end,
            Arg = case ((is_list(Ea) andalso Ea =/= []) andalso (J < xa_list_len(Ea))) of
                true -> al_nth(J, Ea);
                false -> nil
            end,
            case (not ((is_list(Arg) andalso Arg =/= []) andalso (xa_air_v_op_tag(Arg) =:= var))) of
                true -> nil;
                false ->
                    R = xa_air_opt_dp_ref_get(xa_air_v_op_arg1(Arg), al_at(Est, 4)),
                    case ((Root =:= nil orelse Root =:= []) orelse (Root =:= R)) of
                        true -> xa_air_opt_dp_join_param_root(al_cdr(Ps), J, Tname, Blocks, ExitM, R);
                        false -> nil
                    end
            end
    end.

%% Bind `ref:<param> -> root` in `pm` for `val` parameters of DAG join `blk` whose preds agree on a known `st0` root.
xa_air_opt_dp_join_refs(Params, J, Ps, Tname, Blocks, ExitM, Pm, Am) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Pm;
        false ->
            P = al_car(Params),
            Ty = al_str(xa_air_v_param_type(P)),
            R = case (Ty =:= "val") of
                true -> xa_air_opt_dp_join_param_root(Ps, J, Tname, Blocks, ExitM, nil);
                false -> nil
            end,
            Ok = ((not (R =:= nil orelse R =:= [])) andalso
                (maps:is_key(("s104:" ++ R), Pm) orelse maps:is_key(("vl:" ++ R), Am))),
            xa_air_opt_dp_join_refs(
                al_cdr(Params),
                al_wrap((J + 1)),
                Ps,
                Tname,
                Blocks,
                ExitM,
                case al_truthy(Ok) of
                    true -> al_put(Pm, ("ref:" ++ xa_air_v_param_name(P)), R);
                    false -> Pm
                end,
                Am
            )
    end.

%% Bind `ref:<param> -> root(arg)` in `pm` for single-predecessor `val` block parameters.
xa_air_opt_dp_bind_param_refs(Params, Ea, Pm) ->
    case ((Params =:= nil orelse Params =:= []) orelse (Ea =:= nil orelse Ea =:= [])) of
        true -> Pm;
        false ->
            P = al_car(Params),
            A = al_car(Ea),
            xa_air_opt_dp_bind_param_refs(
                al_cdr(Params),
                al_cdr(Ea),
                case ((al_str(xa_air_v_param_type(P)) =:= "val") andalso (xa_air_v_op_tag(A) =:= var)) of
                    true -> al_put(Pm, ("ref:" ++ xa_air_v_param_name(P)), xa_air_opt_dp_ref_get(xa_air_v_op_arg1(A), Pm));
                    false -> Pm
                end
            )
    end.

%% True when `ins` is a pure, non-trapping, non-pinned, GC-free instruction safe to clone inside a PWF store chain.
% local
xa_air_pwf_chain_inst_p(Ins) ->
    Op = xa_air_pwf_op(Ins),
    Ds = xa_air_inst_dsts(Ins),
    case al_truthy(xa_air_pwf_safe_op_p(Op)) of
        true ->
            ((not al_truthy(xa_air_r1_pinned_inst_p(Ins))) andalso
                (not ((Op =:= "l.sdiv") orelse (Op =:= "l.srem") orelse (Op =:= "l.udiv") orelse (Op =:= "l.urem"))) andalso
                ((Ds =:= nil orelse Ds =:= []) orelse al_null(al_cdr(Ds))));
        false -> nil
    end.

%% True when every instruction in `insts[i..n)` satisfies `xa-air-pwf-chain-inst-p`.
% local
xa_air_pwf_chain_insts_ok_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(xa_air_pwf_chain_inst_p(xa_air_v_inst_at(Insts, I))) of
            true -> xa_air_pwf_chain_insts_ok_p(Insts, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% Target `(tid . args)` of unconditional `(jump (blk-ref name args))` with exact arity `nargs`, else nil.
% local
xa_air_pwf_jump_tgt(Blk, Blkidx, Nargs) ->
    Tm = xa_air_blk_term(Blk),
    Ta = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tm)
    end,
    case ((not (Tm =:= nil orelse Tm =:= [])) andalso
        (al_str(xa_air_term_op(Tm)) =:= "jump") andalso
        (xa_list_len(Ta) =:= 1) andalso
        (xa_air_v_op_tag(al_car(Ta)) =:= 'blk-ref') andalso
        (xa_list_len(xa_air_v_op_arg2(al_car(Ta))) =:= Nargs)) of
        true -> al_cons(maps:get(xa_air_v_op_arg1(al_car(Ta)), Blkidx, nil), xa_air_v_op_arg2(al_car(Ta)));
        false -> nil
    end.

%% Fast-store tail `(j-id . p-extra-or-nil)` of site `s`: accepts 1-block `P -> J(v)` or 2-block `P -> P2 -> J(v)`.
% local
xa_air_pwf_p_tail(P, V, Blocks, Blkidx, Preds, Irr) ->
    Jp1 = xa_air_pwf_jump_tgt(al_at(Blocks, P), Blkidx, 1),
    case ((is_list(Jp1) andalso Jp1 =/= []) andalso
        is_number(al_car(Jp1)) andalso
        (xa_air_pwf_var(al_car(al_cdr(Jp1))) =:= V)) of
        true -> [al_car(Jp1)];
        false ->
            Jp0 = xa_air_pwf_jump_tgt(al_at(Blocks, P), Blkidx, 0),
            P2 = case ((is_list(Jp0) andalso Jp0 =/= []) andalso is_number(al_car(Jp0))) of
                true -> al_car(Jp0);
                false -> nil
            end,
            Ep = case ((P2 =:= nil orelse P2 =:= []) orelse maps:is_key(P2, Irr)) of
                true -> nil;
                false -> xa_air_pwf_sole_pred(Preds, P2)
            end,
            B2 = case ((is_list(Ep) andalso Ep =/= []) andalso (al_nth(0, Ep) =:= P)) of
                true -> al_at(Blocks, P2);
                false -> nil
            end,
            Jp2 = case (B2 =:= nil orelse B2 =:= []) of
                true -> nil;
                false -> xa_air_pwf_jump_tgt(B2, Blkidx, 1)
            end,
            case ((is_list(Jp2) andalso Jp2 =/= []) andalso
                is_number(al_car(Jp2)) andalso
                (xa_air_pwf_var(al_car(al_cdr(Jp2))) =:= V) andalso
                al_null(xa_air_blk_params(B2)) andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(B2), "handler"))) andalso
                al_truthy(xa_air_pwf_chain_insts_ok_p(xa_air_blk_insts(B2), 0, xa_air_v_ninsts(xa_air_blk_insts(B2))))) of
                true -> al_cons(al_car(Jp2), P2);
                false -> nil
            end
    end.

%% Join info `(j-id j-param p-extra-or-nil)` of site `s` when `P` (1 or 2 blocks) and `F` join into 2-pred val-param `J`.
% local
xa_air_pwf_site_join(S, Blocks, Blkidx, Preds, Irr) ->
    P = al_nth(2, S),
    F = al_nth(3, S),
    V = al_nth(4, S),
    Pt = xa_air_pwf_p_tail(P, V, Blocks, Blkidx, Preds, Irr),
    Jf = xa_air_pwf_jump_tgt(al_at(Blocks, F), Blkidx, 1),
    case ((is_list(Pt) andalso Pt =/= []) andalso
        (is_list(Jf) andalso Jf =/= []) andalso
        is_number(al_car(Jf)) andalso
        (al_car(Pt) =:= al_car(Jf))) of
        true ->
            J = al_car(Pt),
            Jb = al_at(Blocks, J),
            Ps = xa_air_blk_params(Jb),
            Es = maps:get(J, Preds, nil),
            case ((xa_list_len(Ps) =:= 1) andalso
                (al_str(xa_air_v_param_type(al_car(Ps))) =:= "val") andalso
                (xa_list_len(Es) =:= 2) andalso
                (not maps:is_key(J, Irr)) andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Jb), "handler")))) of
                true -> [J, xa_air_v_param_name(al_car(Ps)), al_cdr(Pt)];
                false -> nil
            end;
        false -> nil
    end.

%% Next site `(s2 j-in j-out p2-extra-or-nil)` linked after `s` through `J` (and optional `J -> H2`), else nil.
% local
xa_air_pwf_chain_next(S, Blocks, Blkidx, Preds, Irr, Uses, Hsite) ->
    Jn = xa_air_pwf_site_join(S, Blocks, Blkidx, Preds, Irr),
    case (Jn =:= nil orelse Jn =:= []) of
        true -> nil;
        false ->
            J = al_nth(0, Jn),
            Vj = al_nth(1, Jn),
            Jb = al_at(Blocks, J),
            Ji = xa_air_blk_insts(Jb),
            Jni = xa_air_v_ninsts(Ji),
            S2a = maps:get(J, Hsite, nil),
            H2 = case (not (S2a =:= nil orelse S2a =:= [])) of
                true -> J;
                false -> case al_truthy(xa_air_pwf_chain_insts_ok_p(Ji, 0, Jni)) of
                    true -> Jt = xa_air_pwf_jump_tgt(Jb, Blkidx, 0),
                    T0 = case (is_list(Jt) andalso Jt =/= []) of
                        true -> al_car(Jt);
                        false -> nil
                    end,
                    Ep = case (is_number(T0) andalso (not maps:is_key(T0, Irr))) of
                        true -> xa_air_pwf_sole_pred(Preds, T0);
                        false -> nil
                    end,
                    case (is_number(T0) andalso
                        (not al_null(maps:get(T0, Hsite, nil))) andalso
                        (is_list(Ep) andalso Ep =/= []) andalso
                        (al_nth(0, Ep) =:= J) andalso
                        al_null(xa_air_blk_params(al_at(Blocks, T0))) andalso
                        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, T0)), "handler")))) of
                        true -> T0;
                        false -> nil
                    end;
                    false -> nil
                end
            end,
            S2 = case (H2 =:= nil orelse H2 =:= []) of
                true -> nil;
                false -> maps:get(H2, Hsite, nil)
            end,
            case ((S2 =:= nil orelse S2 =:= []) orelse
                (H2 =:= al_nth(0, S)) orelse
                (not (al_nth(4, S2) =:= Vj)) orelse
                (not (al_nth(5, S2) =:= al_nth(5, S))) orelse
                maps:is_key(al_nth(2, S2), Irr) orelse
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(Blocks, al_nth(2, S2))), "handler"))) of
                true -> nil;
                false ->
                    Jn2 = xa_air_pwf_site_join(S2, Blocks, Blkidx, Preds, Irr),
                    Hb2 = al_at(Blocks, H2),
                    Hi2 = xa_air_blk_insts(Hb2),
                    Hn2 = xa_air_v_ninsts(Hi2),
                    K2 = xa_air_pwf_sb_tail(Hi2, xa_air_pwf_var(al_car(xa_air_term_args(xa_air_blk_term(Hb2)))), Uses),
                    Pi2 = xa_air_blk_insts(al_at(Blocks, al_nth(2, S2))),
                    case ((not (Jn2 =:= nil orelse Jn2 =:= [])) andalso
                        (not (al_nth(0, Jn2) =:= J)) andalso
                        al_truthy(xa_air_pwf_chain_insts_ok_p(Hi2, 0, al_wrap((Hn2 - K2)))) andalso
                        al_truthy(xa_air_pwf_chain_insts_ok_p(Pi2, 0, xa_air_v_ninsts(Pi2)))) of
                        true -> [S2, J, al_nth(0, Jn2), al_nth(2, Jn2)];
                        false -> nil
                    end
            end
    end.

%% Map `h -> site` for all sites.
% local
xa_air_pwf_hsite_map(Sites, M) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> M;
        false -> xa_air_pwf_hsite_map(al_cdr(Sites), al_put(M, al_nth(0, al_car(Sites)), al_car(Sites)))
    end.

%% Build edge maps `(next-m . prev-m)` over `sites` keyed by site `h`.
% local
xa_air_pwf_chain_edges(Sites, Blocks, Blkidx, Preds, Irr, Uses, Hsite, Nm, Pm) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> al_cons(Nm, Pm);
        false ->
            S = al_car(Sites),
            Nx = xa_air_pwf_chain_next(S, Blocks, Blkidx, Preds, Irr, Uses, Hsite),
            case (Nx =:= nil orelse Nx =:= []) of
                true -> xa_air_pwf_chain_edges(al_cdr(Sites), Blocks, Blkidx, Preds, Irr, Uses, Hsite, Nm, Pm);
                false ->
                    xa_air_pwf_chain_edges(
                        al_cdr(Sites),
                        Blocks,
                        Blkidx,
                        Preds,
                        Irr,
                        Uses,
                        Hsite,
                        al_put(Nm, al_nth(0, S), Nx),
                        al_put(Pm, al_nth(0, al_car(Nx)), true)
                    )
            end
    end.

%% Follow chain links from `s` into `((s j-in j-out p2-extra) ...)`, returning list in order.
% local
xa_air_pwf_chain_walk(S, Nm, Seen, Acc) ->
    Nx = maps:get(al_nth(0, S), Nm, nil),
    case ((Nx =:= nil orelse Nx =:= []) orelse maps:is_key(al_nth(0, al_car(Nx)), Seen)) of
        true -> lists:reverse(Acc);
        false -> xa_air_pwf_chain_walk(al_car(Nx), Nm, al_put(Seen, al_nth(0, al_car(Nx)), true), al_cons(Nx, Acc))
    end.

%% Block IDs belonging to tail steps `steps` (`((s_i j_prev j_out p_extra) ...)`), deduplicated for local-use counting.
% local
xa_air_pwf_chain_blks(Steps, Acc) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> Acc;
        false ->
            St = al_car(Steps),
            S = al_nth(0, St),
            Jp = al_nth(1, St),
            Px = al_nth(3, St),
            H = al_nth(0, S),
            Acc0 = case (Px =:= nil orelse Px =:= []) of
                true -> Acc;
                false -> al_cons(Px, Acc)
            end,
            Acc1 = [H | [al_nth(1, S) | [al_nth(2, S) | al_cons(al_nth(3, S), Acc0)]]],
            Acc2 = case (Jp =:= H) of
                true -> Acc1;
                false -> al_cons(Jp, Acc1)
            end,
            xa_air_pwf_chain_blks(al_cdr(Steps), xa_rev_prepend(al_nth(6, S), Acc2))
    end.

%% True when every dst defined in `insts[i..n)` has all function uses inside `lu`.
% local
xa_air_pwf_chain_noesc_insts(Insts, I, N, Uses, Lu) ->
    case (I >= N) of
        true -> true;
        false ->
            D = xa_air_pwf_dst(xa_air_v_inst_at(Insts, I)),
            case ((not (D =:= nil orelse D =:= [])) andalso
                (not (maps:get(D, Uses, nil) =:= maps:get(D, Lu, nil)))) of
                true -> nil;
                false -> xa_air_pwf_chain_noesc_insts(Insts, al_wrap((I + 1)), N, Uses, Lu)
            end
    end.

%% True when no SSA value defined in cloned `J_prev`/`H_i`/`P_i`/`P_extra` of `steps` escapes outside `lu`.
% local
xa_air_pwf_chain_noesc_p(Steps, Blocks, Uses, Lu) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> true;
        false ->
            St = al_car(Steps),
            S = al_nth(0, St),
            Jp = al_nth(1, St),
            Px = al_nth(3, St),
            H = al_nth(0, S),
            Ji = case (Jp =:= H) of
                true -> nil;
                false -> xa_air_blk_insts(al_at(Blocks, Jp))
            end,
            Hb = al_at(Blocks, H),
            Hi = xa_air_blk_insts(Hb),
            Hn = xa_air_v_ninsts(Hi),
            K = xa_air_pwf_sb_tail(Hi, xa_air_pwf_var(al_car(xa_air_term_args(xa_air_blk_term(Hb)))), Uses),
            Pi = xa_air_blk_insts(al_at(Blocks, al_nth(2, S))),
            Pxi = case (Px =:= nil orelse Px =:= []) of
                true -> nil;
                false -> xa_air_blk_insts(al_at(Blocks, Px))
            end,
            case ((maps:get(al_nth(4, S), Uses, nil) =:= maps:get(al_nth(4, S), Lu, nil)) andalso
                ((Ji =:= nil orelse Ji =:= []) orelse
                    al_truthy(xa_air_pwf_chain_noesc_insts(Ji, 0, xa_air_v_ninsts(Ji), Uses, Lu))) andalso
                al_truthy(xa_air_pwf_chain_noesc_insts(Hi, 0, al_wrap((Hn - K)), Uses, Lu)) andalso
                al_truthy(xa_air_pwf_chain_noesc_insts(Pi, 0, xa_air_v_ninsts(Pi), Uses, Lu)) andalso
                ((Pxi =:= nil orelse Pxi =:= []) orelse
                    al_truthy(xa_air_pwf_chain_noesc_insts(Pxi, 0, xa_air_v_ninsts(Pxi), Uses, Lu)))) of
                true -> xa_air_pwf_chain_noesc_p(al_cdr(Steps), Blocks, Uses, Lu);
                false -> nil
            end
    end.

%% Clone `insts[i..n)` with fresh `pfc_*` destinations, operand map `sub`, and rewritten `len-of` facts, returning `(rev-acc sub fl)`.
% local
xa_air_pwf_clone_insts(Insts, I, N, Sub, Fl, Acc) ->
    case (I >= N) of
        true -> [Acc, Sub, Fl];
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            Nargs = xa_air_opt_subst_ops(xa_air_inst_args(Ins), Sub, nil),
            Fs = xa_air_inst_facts(Ins),
            Nfs = case ((is_list(Fs) andalso Fs =/= []) andalso al_truthy(xa_air_opt_subst_facts_need_p(Fs, Sub))) of
                true -> xa_air_opt_subst_facts(Fs, Sub, nil);
                false -> Fs
            end,
            case (Ds =:= nil orelse Ds =:= []) of
                true ->
                    xa_air_pwf_clone_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Sub,
                        Fl,
                        al_cons(xa_air_mk_inst(nil, xa_air_inst_op(Ins), Nargs, Nfs, xa_air_inst_src(Ins), xa_air_inst_attrs(Ins)), Acc)
                    );
                false ->
                    D0 = al_car(Ds),
                    Old = xa_air_v_dst_name(D0),
                    Fr = xa_air_pwf_fresh("pfc_", Fl),
                    Nw = al_car(Fr),
                    Ni = xa_air_mk_inst(
                        [[Nw, xa_air_v_dst_type(D0)]],
                        xa_air_inst_op(Ins),
                        Nargs,
                        Nfs,
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    ),
                    xa_air_pwf_clone_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        al_put(Sub, Old, [var, Nw]),
                        al_cdr(Fr),
                        al_cons(Ni, Acc)
                    )
            end
    end.

%% Append cloned `J_prev`/`H_i`/`P_i`/`P_extra` instructions of `steps` onto `acc` (reversed), mapping `v_i -> v0`.
% local
xa_air_pwf_fuse_steps(Steps, Blocks, Uses, V0, Sub, Fl, Acc, LastJ) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> [Acc, Fl, LastJ];
        false ->
            St = al_car(Steps),
            S = al_nth(0, St),
            Jp = al_nth(1, St),
            Px = al_nth(3, St),
            H = al_nth(0, S),
            Sub0 = al_put(Sub, al_nth(4, S), [var, V0]),
            R0 = case (Jp =:= H) of
                true -> [Acc, Sub0, Fl];
                false ->
                    Ji = xa_air_blk_insts(al_at(Blocks, Jp)),
                    xa_air_pwf_clone_insts(Ji, 0, xa_air_v_ninsts(Ji), Sub0, Fl, Acc)
            end,
            Hb = al_at(Blocks, H),
            Hi = xa_air_blk_insts(Hb),
            Hn = xa_air_v_ninsts(Hi),
            K = xa_air_pwf_sb_tail(Hi, xa_air_pwf_var(al_car(xa_air_term_args(xa_air_blk_term(Hb)))), Uses),
            R1 = xa_air_pwf_clone_insts(Hi, 0, al_wrap((Hn - K)), al_nth(1, R0), al_nth(2, R0), al_nth(0, R0)),
            Pi = xa_air_blk_insts(al_at(Blocks, al_nth(2, S))),
            R2 = xa_air_pwf_clone_insts(Pi, 0, xa_air_v_ninsts(Pi), al_nth(1, R1), al_nth(2, R1), al_nth(0, R1)),
            R3 = case (Px =:= nil orelse Px =:= []) of
                true -> R2;
                false ->
                    Pxi = xa_air_blk_insts(al_at(Blocks, Px)),
                    xa_air_pwf_clone_insts(Pxi, 0, xa_air_v_ninsts(Pxi), al_nth(1, R2), al_nth(2, R2), al_nth(0, R2))
            end,
            xa_air_pwf_fuse_steps(
                al_cdr(Steps),
                Blocks,
                Uses,
                V0,
                al_nth(1, R3),
                al_nth(2, R3),
                al_nth(0, R3),
                al_nth(2, St)
            )
    end.

%% Fuse straight-line chains (`>= 3` sites) in `sites` into single check-free fast-path blocks (`(hmap . fl)`).
% local
xa_air_pwf_fuse_loop(Sites, Blocks, Blkidx, Preds, Irr, Uses, Nm, Pm, Hmap, Fl) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> al_cons(Hmap, Fl);
        false ->
            S = al_car(Sites),
            H = al_nth(0, S),
            case (maps:is_key(H, Pm) orelse (not maps:is_key(H, Nm))) of
                true -> xa_air_pwf_fuse_loop(al_cdr(Sites), Blocks, Blkidx, Preds, Irr, Uses, Nm, Pm, Hmap, Fl);
                false ->
                    Steps = xa_air_pwf_chain_walk(S, Nm, al_put(#{}, H, true), nil),
                    case (xa_list_len(Steps) < 2) of
                        true -> xa_air_pwf_fuse_loop(al_cdr(Sites), Blocks, Blkidx, Preds, Irr, Uses, Nm, Pm, Hmap, Fl);
                        false ->
                            Cbs = xa_air_pwf_chain_blks(Steps, nil),
                            Lu = xa_air_pwf_local_uses(Blocks, Cbs, #{}),
                            Jn1 = xa_air_pwf_site_join(S, Blocks, Blkidx, Preds, Irr),
                            case ((Jn1 =:= nil orelse Jn1 =:= []) orelse
                                (not al_truthy(xa_air_pwf_chain_noesc_p(Steps, Blocks, Uses, Lu)))) of
                                true -> xa_air_pwf_fuse_loop(al_cdr(Sites), Blocks, Blkidx, Preds, Irr, Uses, Nm, Pm, Hmap, Fl);
                                false ->
                                    P1 = case al_null(al_nth(2, Jn1)) of
                                        true -> al_nth(2, S);
                                        false -> al_nth(2, Jn1)
                                    end,
                                    Pb1 = al_at(Blocks, P1),
                                    Pi1 = xa_air_blk_insts(Pb1),
                                    V0 = al_nth(4, S),
                                    InitAcc = xa_air_opt_licm_vec_to_list(Pi1, al_wrap((xa_air_v_ninsts(Pi1) - 1)), nil),
                                    Fr = xa_air_pwf_fuse_steps(Steps, Blocks, Uses, V0, #{}, Fl, lists:reverse(InitAcc), -1),
                                    Jk = al_nth(2, Fr),
                                    Nterm = xa_air_mk_term(
                                        "jump",
                                        [['blk-ref', xa_air_blk_name(al_at(Blocks, Jk)), [[var, V0]]]],
                                        xa_air_term_src(xa_air_blk_term(Pb1)),
                                        nil
                                    ),
                                    Np1 = xa_air_mk_blk(
                                        P1,
                                        xa_air_blk_name(Pb1),
                                        xa_air_blk_params(Pb1),
                                        xa_air_list_to_vec(lists:reverse(al_nth(0, Fr))),
                                        Nterm,
                                        xa_air_blk_attrs(Pb1)
                                    ),
                                    Hm1 = al_put(xa_air_pwf_cold_ids(Cbs, Blocks, Hmap), P1, Np1),
                                    xa_air_pwf_fuse_loop(al_cdr(Sites), Blocks, Blkidx, Preds, Irr, Uses, Nm, Pm, Hm1, al_nth(1, Fr))
                            end
                    end
            end
    end.

%% Fuse straight-line chains of `>= 3` inline FBIP updates on one container into a single check-free fast block
%% (slow path falls through the untouched original chain, marked `"pwf-cold"`). Returns `fn` unchanged if none match.
xa_air_pwf_fuse_chains(Fn, Blocks, Nb, Blkidx, Preds, Irr, Uses, Sites) ->
    Hsite = xa_air_pwf_hsite_map(Sites, #{}),
    Ep = xa_air_pwf_chain_edges(Sites, Blocks, Blkidx, Preds, Irr, Uses, Hsite, #{}, #{}),
    case (al_len(al_car(Ep)) =:= 0) of
        true -> Fn;
        false ->
            Fr = xa_air_pwf_fuse_loop(
                Sites,
                Blocks,
                Blkidx,
                Preds,
                Irr,
                Uses,
                al_car(Ep),
                al_cdr(Ep),
                #{},
                [0, nil, xa_air_fn_valtbl(Fn), Blkidx, #{}]
            ),
            case (al_len(al_car(Fr)) =:= 0) of
                true -> Fn;
                false -> xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, xa_air_pwf_assemble(Blocks, 0, Nb, al_car(Fr), nil, nil)))
            end
    end.

%% Loop BCE fixtures: a tagged-IV vector loop (versioned), a loop-varying vector (kept), a long exit continuation
%% reading header values (exit repair), and a shared exit path (cloned with the header's dominator subtree).
xa_air_opt_loop_st_bce_src() ->
    ("  (func lp_bce ((v val ((kind i64-vec))) (i val (fix)) (n val (fix)) (acc val (fix))) -> (val)\n" ++ "    (attrs (effects read trap div noreturn) loop-opt)\n" ++ "    (block entry ((v val ((kind i64-vec))) (i val (fix)) (n val (fix)) (acc val (fix))) (jump (hdr i acc)))\n" ++ "    (block hdr ((bi val (fix)) (ba val (fix))) (attrs loop-header) (= (x i64) (l.val.bits bi))\n" ++ "      (= (lim i64) (l.val.bits n)) (= (c b1) (l.lt x lim)) (br c body done)) (block body ()\n" ++ "      (= (x8 i64) (l.add x (i 8))) (= (nx val) (l.fix.word x8) (attr tag0 t)) (= (ix i64) (l.sar x (i 3)))\n" ++ "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult ix ln)) (br ok rd oob)) (block rd ()\n" ++ "      (= (w i64) (l.loadx (type i64) v ix (i 8) (i 11))) (= (ws i64) (l.shl w (i 3)))\n" ++ "      (= (ab i64) (l.val.bits ba)) (= (s i64) (l.add ab ws)) (= (na val) (l.fix.word s) (attr tag0 t))\n" ++ "      (jump (hdr nx na))) (block oob () (attrs cold) (trap (sym bounds))) (block done () (ret ba)))\n" ++ "  (func lp_var ((v val ((kind i64-vec))) (w val ((kind i64-vec))) (n i64)) -> (i64)\n" ++ "    (attrs (effects read trap div noreturn) loop-opt)\n" ++ "    (block entry ((v val ((kind i64-vec))) (w val ((kind i64-vec))) (n i64)) (jump (hdr (i 0) (i 0) v)))\n" ++ "    (block hdr ((i i64) (acc i64) (cv val ((kind i64-vec)))) (attrs loop-header) (= (c b1) (l.lt i n))\n" ++ "      (br c body done)) (block body () (= (ln i64) (l.load (type i64) cv (i 3))) (= (ok b1) (l.ult i ln))\n" ++ "      (br ok rd oob)) (block rd () (= (e i64) (l.loadx (type i64) cv i (i 8) (i 11)))\n" ++ "      (= (a2 i64) (l.add acc e)) (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2 w))) (block oob () (attrs cold)\n" ++ "      (trap (sym bounds))) (block done () (ret acc)))\n" ++ "  (func lp_exit ((v val ((kind i64-vec))) (n i64)) -> (i64) (attrs (effects read trap div noreturn) loop-opt)\n" ++ "    (block entry ((v val ((kind i64-vec))) (n i64)) (jump (hdr (i 0) (i 0))))\n" ++ "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done)) (block body ()\n" ++ "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult i ln)) (br ok rd oob)) (block rd ()\n" ++ "      (= (e i64) (l.loadx (type i64) v i (i 8) (i 11))) (= (a2 i64) (l.add acc e))\n" ++ "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block oob () (attrs cold) (trap (sym bounds)))\n" ++ "    (block done () (= (r i64) (l.add acc i)) (jump (lc0 r)))\n" ++ xa_air_opt_loop_st_chain(0, 44, "") ++ "    (block fin ((r2 i64)) (ret r2))) (func lp_pass ((v val ((kind i64-vec))) (n i64)) -> (i64)\n" ++ "    (attrs (effects read trap div noreturn) loop-opt) (block entry ((v val ((kind i64-vec))) (n i64))\n" ++ "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n))\n" ++ "      (br c body done)) (block body () (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult i ln))\n" ++ "      (br ok rd oob)) (block rd () (= (e i64) (l.loadx (type i64) v i (i 8) (i 11))) (= (z b1) (l.eq e (i 0)))\n" ++ "      (br z pass cont)) (block pass () (jump done)) (block cont () (= (a2 i64) (l.add acc e))\n" ++ "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block oob () (attrs cold) (trap (sym bounds)))\n" ++ "    (block done ()\n" ++ "      (ret acc)))\n").

%% A chain of `n` pass-through blocks `lc<k>` forwarding one `i64` to `fin`, so the exit continuation of `lp_exit` is
%% too large to clone and the exit-parameter repair runs instead.
% -spec xa_air_opt_loop_st_chain(integer(), integer(), any()) -> any().
xa_air_opt_loop_st_chain(K, N, Acc) ->
    case (K >= N) of
        true -> Acc;
        false ->
            Nxt = case (al_wrap((K + 1)) =:= N) of
                true -> "fin";
                false -> ("lc" ++ al_str(al_wrap((K + 1))))
            end,
            xa_air_opt_loop_st_chain(
                al_wrap((K + 1)),
                N,
                (Acc ++ ("    (block lc" ++ (al_str(K) ++ (" ((x" ++ (al_str(K) ++ (" i64))\n      (jump (" ++ (Nxt ++ (" x" ++ (al_str(K) ++ ")))\n")))))))))
            )
    end.

%% Strength-reduction and unrolling fixtures: `i * 24` beside a store (reduced, not unrolled), the variant `i * i`
%% beside a store (kept), a tiny pure loop (unrolled 4x), and a zero-step loop (untouched).
xa_air_opt_loop_st_sr_src() ->
    ("  (func lp_lsr ((p ptr) (n i64)) -> (i64) (attrs (effects read write trap div noreturn) loop-opt)\n" ++ "    (block entry ((p ptr) (n i64)) (jump (hdr (i 0) (i 0))))\n" ++ "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done)) (block body ()\n" ++ "      (= (tm i64) (l.mul i (i 24))) (= (a2 i64) (l.add acc tm)) (l.store (type i64) p (i 0) a2)\n" ++ "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block done () (ret acc)))\n" ++ "  (func lp_sqr ((p ptr) (n i64)) -> (i64) (attrs (effects read write trap div noreturn) loop-opt)\n" ++ "    (block entry ((p ptr) (n i64)) (jump (hdr (i 0) (i 0))))\n" ++ "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done)) (block body ()\n" ++ "      (= (tm i64) (l.mul i i)) (= (a2 i64) (l.add acc tm)) (l.store (type i64) p (i 0) a2)\n" ++ "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block done () (ret acc)))\n" ++ "  (func lp_unroll ((n i64)) -> (i64) (attrs (effects div) loop-opt) (block entry ((n i64))\n" ++ "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n))\n" ++ "      (br c body done)) (block body () (= (sq i64) (l.mul i i)) (= (a2 i64) (l.add acc sq))\n" ++ "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block done () (ret acc)))\n" ++ "  (func lp_step0 ((n i64)) -> (i64) (attrs (effects div) loop-opt) (block entry ((n i64))\n" ++ "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n))\n" ++ "      (br c body done)) (block body () (= (sq i64) (l.mul i i)) (= (a2 i64) (l.add acc sq))\n" ++ "      (= (i2 i64) (l.add i (i 0))) (jump (hdr i2 a2))) (block done ()\n" ++ "      (ret acc)))\n").

%% Writable-versioning fixtures (inverted `l.ge` guards): an f64 fill through an inline setter site on a
%% loop-carried vector (versioned, its sandbox, ownership and bounds checks forced in the fast clone), the same fill
%% with an allocation in the body (bounds versioned, ownership checks kept), the fill over constant bounds 0..100 with
%% a loop-invariant `l.fadd` (the short-trip test folds, so LICM hoists the invariant into the dispatch's second block,
%% which ACR revocation must keep), and an i64 IV read loop with `j + 2` and `m - i` indices (both checks versioned).
xa_air_opt_loop_st_wf_src() ->
    (xa_air_opt_loop_st_fill(
    "lp_wf",
    "(v val ((kind f64-vec))) (i val (fix)) (n val (fix))",
    "(jump (hdr v i))",
    "(= (lim i64) (l.val.bits n))",
    "lim",
    "(= (fv f64) (l.cvt.f64.i64 ix))",
    ""
) ++ xa_air_opt_loop_st_fill(
    "lp_wfa",
    "(v val ((kind f64-vec))) (i val (fix)) (n val (fix))",
    "(jump (hdr v i))",
    "(= (lim i64) (l.val.bits n))",
    "lim",
    "(= (fv f64) (l.cvt.f64.i64 ix))",
    "(= (junk ptr) (l.alloc (i 16) (i 4312))) (l.store (type f64) junk (i 8) fv) (= (jv val) (l.tag junk (i 5)))"
) ++ xa_air_opt_loop_st_fill(
    "lp_const",
    "(v val ((kind f64-vec))) (scale f64)",
    "(= (z val) (l.fix.word (i 0)) (attr tag0 t)) (jump (hdr v z))",
    "",
    "(i 100)",
    "(= (fv0 f64) (l.cvt.f64.i64 ix)) (= (fv1 f64) (l.fadd scale (f 1.25))) (= (fv f64) (l.fmul fv0 fv1))",
    ""
) ++ xa_air_opt_loop_st_scaled_src() ++ xa_air_opt_loop_st_r4_src() ++ "  (func lp_off ((v val ((kind i64-vec))) (m i64) (n i64)) -> (i64)\n" ++ "    (attrs (effects read trap div noreturn) loop-opt) (block entry ((v val ((kind i64-vec))) (m i64) (n i64))\n" ++ "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.ge i n))\n" ++ "      (br c done body)) (block body () (= (j i64) (l.add i (i 2))) (= (ln i64) (l.load (type i64) v (i 3)))\n" ++ "      (= (ok b1) (l.ult j ln)) (br ok rd oob)) (block rd () (= (e i64) (l.loadx (type i64) v j (i 8) (i 11)))\n" ++ "      (= (k i64) (l.sub m i)) (= (ok2 b1) (l.ult k ln)) (br ok2 rd2 oob)) (block rd2 ()\n" ++ "      (= (e2 i64) (l.loadx (type i64) v k (i 8) (i 11))) (= (a2 i64) (l.add acc e)) (= (a3 i64) (l.add a2 e2))\n" ++ "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a3))) (block oob () (attrs cold) (trap (sym bounds)))\n" ++ "    (block done () (ret acc))) (func lp_big ((p ptr) (n i64)) -> (i64)\n" ++ "    (attrs (effects read write trap div noreturn) loop-opt) (block entry ((p ptr) (n i64))\n" ++ "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n))\n" ++ "      (br c body done)) (block body () (= (tm i64) (l.mul i (i -8116567392432202711)))\n" ++ "      (= (a2 i64) (l.add acc tm)) (l.store (type i64) p (i 0) a2) (= (i2 i64) (l.add i (i 1)))\n" ++ "      (jump (hdr i2 a2))) (block done ()\n" ++ "      (ret acc)))\n").

%% f64 fill fixture `name` (xa-air-opt-loop-st-wf-src) through an inline setter site: parameters `ps`, entry text
%% `ent`, header limit operand `lim` defined by `ld`, value text `fv` defining `fv`, and extra in-place block text `st`.
xa_air_opt_loop_st_fill(Name, Ps, Ent, Ld, Lim, Fv, St) ->
    ("  (func " ++ Name ++ " (" ++ Ps ++ ") -> (val)\n" ++ "    (attrs (effects read write alloc move hp trap div) loop-opt)\n" ++ "    (block entry (" ++ Ps ++ ")\n      " ++ Ent ++ ")\n" ++ "    (block hdr ((out val ((kind f64-vec))) (bi val (fix))) (attrs loop-header)\n" ++ "      (= (x i64) (l.val.bits bi)) " ++ Ld ++ "\n" ++ "      (= (c b1) (l.ge x " ++ Lim ++ "))\n" ++ "      (br c done body))\n" ++ "    (block body ()\n" ++ "      (= (ix i64) (l.sar x (i 3))) " ++ Fv ++ "\n" ++ "      (= (sb i64) (l.tc.load (type i64) (sym sandbox)))\n" ++ "      (= (sok b1) (l.ne sb (i 2)))\n" ++ "      (br sok probe slow))\n" ++ "    (block probe ()\n" ++ "      (= (vw i64) (l.val.bits out))\n" ++ "      (= (ob i64) (l.sub vw (i 5)))\n" ++ "      (= (own i64) (call.rt (sym rt_w1d_vec_writable) ob))\n" ++ "      (= (wok b1) (l.ne own (i 0)))\n" ++ "      (br wok bnd slow))\n" ++ "    (block bnd ()\n" ++ "      (= (ln i64) (l.load (type i64) out (i 3)))\n" ++ "      (= (inb b1) (l.ult ix ln))\n" ++ "      (br inb st slow))\n" ++ "    (block st ()\n      " ++ St ++ "\n" ++ "      (l.storex (type f64) out ix (i 8) (i 11) fv)\n" ++ "      (jump (join out)))\n" ++ "    (block slow () (attrs cold)\n" ++ "      (= (bx ptr) (l.alloc (i 16) (i 4312)))\n" ++ "      (l.store (type f64) bx (i 8) fv)\n" ++ "      (= (bv val) (l.tag bx (i 5)))\n" ++ "      (= (r val) (call.rt (sym rt_fbip_f64_vec_set) out bi bv))\n" ++ "      (jump (join r)))\n" ++ "    (block join ((o2 val))\n" ++ "      (= (x8 i64) (l.add x (i 8)))\n" ++ "      (= (nx val) (l.fix.word x8) (attr tag0 t))\n" ++ "      (jump (hdr o2 nx)))\n" ++ "    (block done ()\n" ++ "      (ret out)))\n").

%% A read checked on its raw tagged index against the length shifted left by 3, as packed reads lower: still versioned.
xa_air_opt_loop_st_scaled_src() ->
    ("  (func lp_scaled ((v val ((kind f64-vec))) (n val (fix))) -> (f64)\n" ++ "    (attrs (effects read trap div noreturn) loop-opt) (block entry ((v val ((kind f64-vec))) (n val (fix)))\n" ++ "      (= (z val) (l.fix.word (i 0)) (attr tag0 t)) (jump (hdr z (f 0.0))))\n" ++ "    (block hdr ((bi val (fix)) (acc f64)) (attrs loop-header) (= (x i64) (l.val.bits bi))\n" ++ "      (= (lim i64) (l.val.bits n)) (= (c b1) (l.ge x lim)) (br c done body)) (block body ()\n" ++ "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ln8 i64) (l.shl ln (i 3))) (= (ok b1) (l.ult x ln8))\n" ++ "      (br ok rd oob)) (block rd () (= (e f64) (l.loadx (type f64) v x (i 1) (i 11)))\n" ++ "      (= (a2 f64) (l.fadd acc e)) (= (x8 i64) (l.add x (i 8))) (= (nx val) (l.fix.word x8) (attr tag0 t))\n" ++ "      (jump (hdr nx a2))) (block oob () (attrs cold) (trap (sym bounds))) (block done ()\n" ++ "      (ret acc)))\n").

%% Guard-form fixtures: a two-latch radix-4-style loop (separated inner loop, IV guard below an invariant spine exit,
%% nested invariant offsets `b + j + q`, invariant stride `3 * j * s`), an `l.eq` guard with an invariant index, and an
%% inclusive offset guard `i + 2 <= n` over two coalesced reads: all versioned.
xa_air_opt_loop_st_r4_src() ->
    ("  (func lp_r4 ((v val ((kind i64-vec))) (w val ((kind i64-vec))) (n i64) (q i64) (s i64)) -> (i64)\n" ++ "    (attrs (effects read trap div noreturn) loop-opt)\n" ++ "    (block entry ((v val ((kind i64-vec))) (w val ((kind i64-vec))) (n i64) (q i64) (s i64))\n" ++ "      (jump (hdr (i 0) (i 0) (i 0))))\n" ++ "    (block hdr ((b i64) (j i64) (acc i64)) (attrs loop-header) (= (c0 b1) (l.ge b n)) (br c0 done sp))\n" ++ "    (block sp () (= (c1 b1) (l.lt j q)) (br c1 body nxt))\n" ++ "    (block body () (= (i0 i64) (l.add b j)) (= (i1 i64) (l.add i0 q)) (= (i2 i64) (l.add i1 q))\n" ++ "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ok0 b1) (l.ult i0 ln)) (br ok0 r0 oob))\n" ++ "    (block r0 () (= (e0 i64) (l.loadx (type i64) v i0 (i 8) (i 11))) (= (ok1 b1) (l.ult i1 ln)) (br ok1 r1 oob))\n" ++ "    (block r1 () (= (e1 i64) (l.loadx (type i64) v i1 (i 8) (i 11))) (= (ok2 b1) (l.ult i2 ln)) (br ok2 r2 oob))\n" ++ "    (block r2 () (= (e2 i64) (l.loadx (type i64) v i2 (i 8) (i 11))) (= (k i64) (l.mul j s))\n" ++ "      (= (k3 i64) (l.mul k (i 3))) (= (lw i64) (l.load (type i64) w (i 3))) (= (ok3 b1) (l.ult k3 lw)) (br ok3 r3 oob))\n" ++ "    (block r3 () (= (e3 i64) (l.loadx (type i64) w k3 (i 8) (i 11))) (= (a1 i64) (l.add acc e0))\n" ++ "      (= (a2 i64) (l.add a1 e1)) (= (a3 i64) (l.add a2 e2)) (= (a4 i64) (l.add a3 e3)) (= (j2 i64) (l.add j (i 1)))\n" ++ "      (jump (hdr b j2 a4)))\n" ++ "    (block nxt () (= (b2 i64) (l.add b q)) (jump (hdr b2 (i 0) acc)))\n" ++ "    (block oob () (attrs cold) (trap (sym bounds)))\n" ++ "    (block done () (ret acc)))\n" ++ xa_air_opt_loop_st_g2(
    "lp_eq",
    "(= (c b1) (l.eq i n)) (br c done body)",
    "m",
    "(= (i2 i64) (l.add i (i 1)))",
    "(i 0)"
) ++ xa_air_opt_loop_st_g2(
    "lp_inc",
    "(= (i2 i64) (l.add i (i 2))) (= (c b1) (l.le i2 n)) (br c body done)",
    "i",
    "",
    "(i 0)"
) ++ xa_air_opt_loop_st_g2(
    "lp_lmax",
    "(= (c b1) (l.le i (i 1152921504606846975))) (br c body done)",
    "i",
    "(= (i2 i64) (l.add i (i 1)))",
    "m"
) ++ xa_air_opt_loop_st_g2(
    "lp_lmin",
    "(= (i2 i64) (l.add i (i 1))) (= (c b1) (l.le i2 (i -1152921504606846976))) (br c body done)",
    "i",
    "",
    "m"
) ++ "  (func lp_tagent ((a val) (v val ((kind i64-vec))) (base i64) (n i64)) -> (i64)\n" ++ "    (attrs (effects read write alloc move hp trap div noreturn) loop-opt)\n" ++ "    (block entry ((a val) (v val ((kind i64-vec))) (base i64) (n i64)) (attrs loop-header)\n" ++ "      (= (ab i64) (l.val.bits a)) (= (at i64) (l.and ab (i 7))) (= (isfix b1) (l.eq at (i 0)))\n" ++ "      (br isfix (entry a v base n) (hdr (i 0) (i 0))))\n" ++ "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done))\n" ++ "    (block body () (= (bits i64) (l.val.bits a)) (= (off i64) (l.sub bits base)) (= (idx i64) (l.add i off))\n" ++ "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult idx ln)) (br ok rd oob))\n" ++ "    (block rd () (= (e i64) (l.loadx (type i64) v idx (i 8) (i 11))) (= (junk ptr) (l.alloc (i 16) (i 4312)))\n" ++ "      (l.store (type i64) junk (i 8) e) (= (jv val) (l.tag junk (i 5)))\n" ++ "      (= (a2 i64) (l.add acc e)) (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2)))\n" ++ "    (block oob () (attrs cold) (trap (sym bounds)))\n" ++ "    (block done () (ret acc)))\n").

%% i64 read loop `name` of xa-air-opt-loop-st-r4-src from IV value `i0`: header text `hd`, reads at `ia` and `ia + 1`,
%% and the latch passing `i2` (defined by `nx` unless the header defines it).
xa_air_opt_loop_st_g2(Name, Hd, Ia, Nx, I0) ->
    ("  (func " ++ Name ++ " ((v val ((kind i64-vec))) (m i64) (n i64)) -> (i64)\n" ++ "    (attrs (effects read trap div noreturn) loop-opt)\n" ++ "    (block entry ((v val ((kind i64-vec))) (m i64) (n i64)) (jump (hdr " ++ I0 ++ " (i 0))))\n" ++ "    (block hdr ((i i64) (acc i64)) (attrs loop-header) " ++ Hd ++ ")\n" ++ "    (block body () (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult " ++ Ia ++ " ln)) (br ok rd oob))\n" ++ "    (block rd () (= (e i64) (l.loadx (type i64) v " ++ Ia ++ " (i 8) (i 11))) (= (j i64) (l.add " ++ Ia ++ " (i 1)))\n" ++ "      (= (ok2 b1) (l.ult j ln)) (br ok2 rd2 oob))\n" ++ "    (block rd2 () (= (e2 i64) (l.loadx (type i64) v j (i 8) (i 11))) (= (a2 i64) (l.add acc e))\n" ++ "      (= (a3 i64) (l.add a2 e2)) " ++ Nx ++ " (jump (hdr i2 a3)))\n" ++ "    (block oob () (attrs cold) (trap (sym bounds)))\n" ++ "    (block done () (ret acc)))\n").

%% Number of instructions with opcode `op` in insts[i..n).
% -spec xa_air_opt_loop_st_nop_insts(any(), integer(), integer(), any(), integer()) -> any().
xa_air_opt_loop_st_nop_insts(Insts, I, N, Op, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> case (xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Insts, I))) =:= Op) of
            true -> xa_air_opt_loop_st_nop_insts(Insts, al_wrap((I + 1)), N, Op, al_wrap((Acc + 1)));
            false -> xa_air_opt_loop_st_nop_insts(Insts, al_wrap((I + 1)), N, Op, Acc)
        end
    end.

%% Number of instructions with opcode `op` (a string) or blocks with attribute `op` (a symbol) in blocks b..nb-1.
% -spec xa_air_opt_loop_st_count(any(), integer(), integer(), any(), integer()) -> any().
xa_air_opt_loop_st_count(Blocks, B, Nb, Op, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            xa_air_opt_loop_st_count(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Op,
                xa_air_opt_loop_st_blk_count(al_at(Blocks, B), Op, Acc)
            )
    end.

%% Adds one block's share of xa-air-opt-loop-st-count to a count.
% -spec xa_air_opt_loop_st_blk_count(any(), any(), integer()) -> any().
xa_air_opt_loop_st_blk_count(Blk, Op, Acc) ->
    case is_list(Op) of
        true -> xa_air_opt_loop_st_nop_insts(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), Op, Acc);
        false -> case al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), al_str(Op))) of
            true -> al_wrap((Acc + 1));
            false -> Acc
        end
    end.

%% Count of `op` (see xa-air-opt-loop-st-count) in function `fname` of module `m`, or -1 when it is missing.
xa_air_opt_loop_st_n(M, Fname, Op) ->
    Fn = xa_air_opt_licm_st_find_fn(M, Fname),
    case (Fn =:= nil orelse Fn =:= []) of
        true -> -1;
        false -> xa_air_opt_loop_st_count(xa_air_fn_blocks(Fn), 0, al_len(xa_air_fn_blocks(Fn)), Op, 0)
    end.

%% P9 loop-v2 fixtures: nested loop `kind`+`len-of` propagation, affine reverse scan `n-1-i`, and direct `f64-vec` sub map.
xa_air_opt_loop_st_v2_src() ->
    ("  (func lp_nested ((v val ((kind i64-vec))) (rows i64) (cols i64)) -> (i64)\n" ++ "    (attrs (effects read trap div noreturn) loop-opt)\n" ++ "    (block entry ((v val ((kind i64-vec))) (rows i64) (cols i64))\n" ++ "      (= (ln0 i64) (l.load (type i64) v (i 3)) (facts (len-of v))) (jump (ohdr (i 0) (i 0) v ln0)))\n" ++ "    (block ohdr ((r i64) (acc i64) (ov val) (oln i64)) (attrs loop-header) (= (oc b1) (l.lt r rows))\n" ++ "      (br oc op_in odone)) (block op_in () (= (base i64) (l.mul r cols)) (jump (ihdr (i 0) acc ov oln)))\n" ++ "    (block ihdr ((c i64) (iacc i64) (iv val) (iln i64)) (attrs loop-header) (= (ic b1) (l.lt c cols))\n" ++ "      (br ic ibody idon)) (block ibody () (= (idx i64) (l.add base c)) (= (ok b1) (l.ult idx iln))\n" ++ "      (br ok ird ioob)) (block ird () (= (e i64) (l.loadx (type i64) iv idx (i 8) (i 11)))\n" ++ "      (= (ia2 i64) (l.add iacc e)) (= (c2 i64) (l.add c (i 1))) (jump (ihdr c2 ia2 iv iln)))\n" ++ "    (block ioob () (attrs cold) (trap (sym bounds))) (block idon () (= (r2 i64) (l.add r (i 1)))\n" ++ "      (jump (ohdr r2 iacc ov oln))) (block odone () (ret acc)))\n" ++ "  (func lp_rev ((v val ((kind i64-vec))) (n i64)) -> (i64) (attrs (effects read trap div noreturn) loop-opt)\n" ++ "    (block entry ((v val ((kind i64-vec))) (n i64)) (= (nm1 i64) (l.sub n (i 1))) (jump (hdr (i 0) (i 0))))\n" ++ "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done)) (block body ()\n" ++ "      (= (ri i64) (l.sub nm1 i)) (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult ri ln))\n" ++ "      (br ok rd oob)) (block rd () (= (e i64) (l.loadx (type i64) v ri (i 8) (i 11)))\n" ++ "      (= (a2 i64) (l.add acc e)) (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block oob () (attrs cold)\n" ++ "      (trap (sym bounds))) (block done () (ret acc)))\n" ++ "  (func lp_fsub ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (b val ((kind f64-vec))) (n i64)) -> (val)\n" ++ "    (attrs (effects read write trap div noreturn) loop-opt)\n" ++ "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (b val ((kind f64-vec))) (n i64))\n" ++ "      (jump (hdr (i 0)))) (block hdr ((i i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done))\n" ++ "    (block body () (= (xa f64) (l.loadx (type f64) a i (i 8) (i 11)))\n" ++ "      (= (xb f64) (l.loadx (type f64) b i (i 8) (i 11))) (= (df f64) (l.fsub xa xb))\n" ++ "      (l.storex (type f64) d i (i 8) (i 11) df) (= (i2 i64) (l.add i (i 1))) (jump (hdr i2))) (block done ()\n" ++ "      (ret d)))\n").

%% Parses the fixtures, runs the loop pass and verifies both modules: returns (m0 m verify-in verify-out), or the
%% parse error message.
xa_air_opt_loop_st_mod() ->
    Src = ("(air-module loop_st (attrs privileged)\n" ++ (xa_air_opt_loop_st_bce_src() ++ (xa_air_opt_loop_st_sr_src() ++ (xa_air_opt_loop_st_v2_src() ++ (xa_air_opt_loop_st_wf_src() ++ (xa_air_opt_lv_st_src() ++ ")\n")))))),
    Pr = xa_air_parse_str(Src),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> al_cdr(Pr);
        false ->
            M = xa_air_opt_loop_mod(al_cdr(Pr)),
            V0 = xa_air_verify_mod_opts(al_cdr(Pr), true),
            V1 = xa_air_verify_mod_opts(M, true),
            [al_cdr(Pr), M, (not al_null(al_car(V0))), (not al_null(al_car(V1)))]
    end.

%% Debugging entry (`alien-compiler --call xa-air-opt-loop-dump --file-arg f.air`): the loop pass applied to an AIR
%% module text, printed back, or the parse error.
xa_air_opt_loop_dump(Src) ->
    Pr = xa_air_parse_str(Src),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> al_cdr(Pr);
        false -> xa_air_print_mod(xa_air_opt_loop_mod(al_cdr(Pr)))
    end.

%% The `lp_bce` fixture without its `loop-opt` attribute is returned unchanged.
xa_air_opt_loop_st_noattr(M0) ->
    Fn = xa_air_opt_licm_st_find_fn(M0, "lp_bce"),
    Bare = case (Fn =:= nil orelse Fn =:= []) of
        true -> nil;
        false ->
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
                nil
            )
    end,
    ((not (Bare =:= nil orelse Bare =:= [])) andalso (xa_air_opt_loop_fn(Bare) =:= Bare)).

%% True when adding `extra-attr` to fixture `fname` prevents `xa-air-opt-loop-fn` from emitting `op`.
xa_air_opt_loop_st_attr_novec(M0, Fname, ExtraAttr, Op) ->
    Fn = xa_air_opt_licm_st_find_fn(M0, Fname),
    Fn1 = case (Fn =:= nil orelse Fn =:= []) of
        true -> nil;
        false ->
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
                al_cons(ExtraAttr, xa_air_fn_attrs(Fn))
            )
    end,
    Out = case (Fn1 =:= nil orelse Fn1 =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_fn(Fn1)
    end,
    ((not (Out =:= nil orelse Out =:= [])) andalso
        (xa_air_opt_loop_st_count(xa_air_fn_blocks(Out), 0, al_len(xa_air_fn_blocks(Out)), Op, 0) =:= 0)).

%% Runs the loop-pass self-test: versioned, reduced and unrolled fixtures change as expected, the negative ones stay,
%% and the transformed module passes the privileged AIR verifier. Returns nil on success or the failing check names.
xa_air_opt_loop_selftest() ->
    R = xa_air_opt_loop_st_mod(),
    case (not (is_list(R) andalso R =/= [])) of
        true -> [("loop-parse: " ++ al_str(R))];
        false ->
            M0 = al_nth(0, R),
            M = al_nth(1, R),
            xa_air_opt_licm_st_fails(
                [
                    xa_air_opt_licm_st_check(al_nth(2, R), "loop-fixture-verify"),
                    xa_air_opt_licm_st_check(al_nth(3, R), "loop-out-verify"),
                    xa_air_opt_licm_st_check((xa_air_opt_loop_st_n(M, "lp_bce", "l.ult") =:= 1), "loop-bce-check-gone"),
                    xa_air_opt_licm_st_check(
                        (xa_air_opt_loop_st_n(M, "lp_bce", 'loop-header') =:= 3),
                        "loop-bce-versioned-unrolled"
                    ),
                    xa_air_opt_licm_st_check((xa_air_opt_loop_st_n(M, "lp_bce", "v.add") =:= 1), "loop-bce-vec-add"),
                    xa_air_opt_licm_st_check(
                        (xa_air_opt_loop_st_n(M, "lp_var", 'loop-header') =:= 1),
                        "loop-bce-variant-vec"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_opt_loop_st_n(M, "lp_exit", "l.ult") =:= 1),
                        "loop-bce-exit-repair"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_opt_loop_st_n(M, "lp_exit", 'loop-header') =:= 3),
                        "loop-bce-exit-versioned"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_opt_loop_st_n(M, "lp_exit", "v.add") =:= 1),
                        "loop-bce-exit-vec-add"
                    ),
                    xa_air_opt_licm_st_check(xa_air_opt_loop_st_noattr(M0), "loop-no-attr"),
                    xa_air_opt_licm_st_check(
                        (xa_air_opt_loop_st_n(M, "lp_pass", 'loop-header') =:= 2),
                        "loop-bce-shared-exit-cloned"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_opt_loop_st_n(M, "lp_pass", "l.ult") =:= 1),
                        "loop-bce-shared-exit-check-gone"
                    ),
                    xa_air_opt_licm_st_check((xa_air_opt_loop_st_n(M, "lp_lsr", "l.mul") =:= 0), "loop-lsr-mul-reduced"),
                    xa_air_opt_licm_st_check(
                        (xa_air_opt_loop_st_n(M, "lp_lsr", 'loop-header') =:= 1),
                        "loop-lsr-no-unroll"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_opt_loop_st_n(M, "lp_sqr", "l.mul") =:= 1),
                        "loop-lsr-variant-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_opt_loop_st_n(M, "lp_unroll", 'loop-header') =:= 5),
                        "loop-unroll-4x"
                    ),
                    xa_air_opt_licm_st_check((xa_air_opt_loop_st_n(M, "lp_unroll", "l.mul") =:= 5), "loop-unroll-body"),
                    xa_air_opt_licm_st_check(
                        (xa_air_opt_licm_st_find_fn(M, "lp_step0") =:= xa_air_opt_licm_st_find_fn(M0, "lp_step0")),
                        "loop-step0-untouched"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_opt_loop_st_n(M, "lp_nested", "l.ult") =:= 1),
                        "loop-nested-len-prop-bce"
                    ),
                    xa_air_opt_licm_st_check((xa_air_opt_loop_st_n(M, "lp_rev", "l.ult") =:= 1), "loop-affine-rev-bce"),
                    xa_air_opt_licm_st_check(
                        case (xa_air_opt_loop_st_n(M, "lp_fsub", "v.sub") =:= 2) of
                            true ->
                                xa_air_opt_lv_st_dual_ok(M, "lp_fsub", 2, 1);
                            false -> nil
                        end,
                        "loop-vec-fsub"
                    ),
                    xa_air_opt_licm_st_check(
                        xa_air_opt_loop_st_attr_novec(M0, "lp_bce", "no-loop-vec", "v.add"),
                        "loop-novec-red"
                    ),
                    xa_air_opt_licm_st_check(
                        xa_air_opt_loop_st_attr_novec(M0, "lp_fsub", "no-loop-vec", "v.sub"),
                        "loop-novec-map"
                    ),
                    xa_air_opt_licm_st_check(
                        xa_air_opt_loop_st_attr_novec(M0, "lp_fsub", "acr-preempt", "v.sub"),
                        "loop-acr-nomap"
                    ),
                    xa_air_opt_loop_st_wf_checks(M),
                    xa_air_opt_lv_st_checks(M)
                ],
                nil
            )
    end.

%% Writable-versioning, offset-index and BigInt-immediate checks over the transformed fixtures, plus the ACR
%% revocation of the versioned fill: nil when all pass, else the failure list.
xa_air_opt_loop_st_wf_checks(M) ->
    Wf = xa_air_opt_licm_st_find_fn(M, "lp_wf"),
    Uf = case (Wf =:= nil orelse Wf =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_unforce_fn(Wf)
    end,
    Um = case (Uf =:= nil orelse Uf =:= []) of
        true -> nil;
        false -> xa_air_mk_mod(xa_air_mod_name(M), xa_air_mod_data(M), [Uf], xa_air_mod_attrs(M))
    end,
    Cf = xa_air_opt_licm_st_find_fn(M, "lp_const"),
    Ucf = case (Cf =:= nil orelse Cf =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_unforce_fn(Cf)
    end,
    Ucm = case (Ucf =:= nil orelse Ucf =:= []) of
        true -> nil;
        false -> xa_air_mk_mod(xa_air_mod_name(M), xa_air_mod_data(M), [Ucf], xa_air_mod_attrs(M))
    end,
    xa_air_opt_licm_st_fails(
        [
            xa_air_opt_licm_st_check((xa_air_opt_loop_st_n(M, "lp_wf", 'lv-wdisp') =:= 1), "loop-wf-dispatch"),
            xa_air_opt_licm_st_check((xa_air_opt_loop_st_n(M, "lp_wf", 'lv-wfh') =:= 1), "loop-wf-fast-header"),
            xa_air_opt_licm_st_check((xa_air_opt_loop_st_n(M, "lp_wf", "l.ult") =:= 1), "loop-wf-bounds-forced"),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(M, "lp_wf", "call.rt") =:= 3),
                "loop-wf-probe-forced"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(M, "lp_wfa", 'lv-wdisp') =:= 0),
                "loop-wf-alloc-kept"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(M, "lp_wfa", "l.ult") =:= 1),
                "loop-wf-alloc-bounds-forced"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(M, "lp_wfa", "call.rt") =:= 4),
                "loop-wf-alloc-probes-kept"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(M, "lp_off", "l.ult") =:= 2),
                "loop-bce-offset-forms"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(M, "lp_off", 'loop-header') >= 2),
                "loop-bce-offset-versioned"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(M, "lp_big", "l.mul") =:= 1),
                "loop-lsr-bigint-imm-kept"
            ),
            xa_air_opt_licm_st_check(
                ((xa_air_opt_loop_st_n(M, "lp_r4", "l.ult") =:= 4) andalso
                    (xa_air_opt_loop_st_n(M, "lp_r4", 'loop-header') =:= 2)),
                "loop-bce-r4-split-spine"
            ),
            xa_air_opt_licm_st_check(
                ((xa_air_opt_loop_st_n(M, "lp_eq", "l.ult") =:= 2) andalso
                    (xa_air_opt_loop_st_n(M, "lp_eq", 'loop-header') =:= 2)),
                "loop-bce-eq-guard"
            ),
            xa_air_opt_licm_st_check(
                ((xa_air_opt_loop_st_n(M, "lp_inc", "l.ult") =:= 2) andalso
                    (xa_air_opt_loop_st_n(M, "lp_inc", 'loop-header') =:= 2)),
                "loop-bce-incl-offset-guard"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(M, "lp_lmax", 'loop-header') =:= 1),
                "loop-bce-limit-max-no-wrap"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(M, "lp_lmin", 'loop-header') =:= 1),
                "loop-bce-limit-min-no-wrap"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(M, "lp_tagent", 'loop-header') =:= 2),
                "loop-entry-tag-test-not-proof"
            ),
            xa_air_opt_licm_st_check(
                ((not (Um =:= nil orelse Um =:= [])) andalso
                    (xa_air_opt_loop_st_n(Um, "lp_wf", 'lv-wfh') =:= 0) andalso
                    (xa_air_opt_loop_st_n(Um, "lp_wf", "call.rt") =:= 2) andalso
                    (not al_null(al_car(xa_air_verify_mod_opts(Um, true))))),
                "loop-wf-acr-revoked"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(M, "lp_scaled", "l.ult") =:= 1),
                "loop-bce-scaled-form"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(M, "lp_scaled", 'loop-header') >= 2),
                "loop-bce-scaled-versioned"
            ),
            xa_air_opt_licm_st_check(
                (xa_air_opt_loop_st_n(M, "lp_const", 'lv-wdisp') =:= 1),
                "loop-wf-const-dispatch"
            ),
            xa_air_opt_licm_st_check(
                ((not (Ucm =:= nil orelse Ucm =:= [])) andalso
                    (xa_air_opt_loop_st_n(Ucm, "lp_const", 'lv-wfh') =:= 0) andalso
                    (xa_air_opt_loop_st_n(Ucm, "lp_const", "l.fadd") =:= 1) andalso
                    (not al_null(al_car(xa_air_verify_mod_opts(Ucm, true))))),
                "loop-wf-const-acr-revoked"
            )
        ],
        nil
    ).

%% Build local `vname -> ins` map over instructions `insts[i..n)` of one block.
% local
% -spec xa_air_opt_licm_blk_dmap(any(), integer(), integer(), any()) -> any().
xa_air_opt_licm_blk_dmap(Insts, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            xa_air_opt_licm_blk_dmap(
                Insts,
                al_wrap((I + 1)),
                N,
                case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                    true -> al_put(M, al_nth(0, al_car(Dsts)), Ins);
                    false -> M
                end
            )
    end.

%% Worklist walk over `l.and` / `l.zext` / `l.ne 0` conjunction terms in `dmap`, returning `(ge0 . ltm)`.
% local
% -spec xa_air_opt_licm_conj_facts(any(), any(), any(), any(), integer()) -> any().
xa_air_opt_licm_conj_facts(Wl, Dmap, Ge0, Ltm, Steps) ->
    case ((Wl =:= nil orelse Wl =:= []) orelse (Steps =< 0)) of
        true -> al_cons(Ge0, Ltm);
        false ->
            Vn = al_car(Wl),
            Rest = al_cdr(Wl),
            case (not maps:is_key(Vn, Dmap)) of
                true -> xa_air_opt_licm_conj_facts(Rest, Dmap, Ge0, Ltm, al_wrap((Steps - 1)));
                false ->
                    Ins = maps:get(Vn, Dmap, nil),
                    Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    case ((Op =:= "l.ne") andalso
                        (xa_list_len(As) =:= 2) andalso
                        al_truthy(xa_air_opt_licm_var_p(al_nth(0, As))) andalso
                        (xa_air_opt_loop_imm(al_nth(1, As)) =:= 0)) of
                        true -> xa_air_opt_licm_conj_facts(
                            al_cons(al_nth(1, al_nth(0, As)), Rest),
                            Dmap,
                            Ge0,
                            Ltm,
                            al_wrap((Steps - 1))
                        );
                        false -> case ((Op =:= "l.zext") andalso
                            (xa_list_len(As) =:= 2) andalso
                            al_truthy(xa_air_opt_licm_var_p(al_nth(1, As)))) of
                            true -> xa_air_opt_licm_conj_facts(
                                al_cons(al_nth(1, al_nth(1, As)), Rest),
                                Dmap,
                                Ge0,
                                Ltm,
                                al_wrap((Steps - 1))
                            );
                            false -> case ((Op =:= "l.and") andalso
                                (xa_list_len(As) =:= 2) andalso
                                al_truthy(xa_air_opt_licm_var_p(al_nth(0, As))) andalso
                                al_truthy(xa_air_opt_licm_var_p(al_nth(1, As)))) of
                                true -> xa_air_opt_licm_conj_facts(
                                    [al_nth(1, al_nth(0, As)) | al_cons(al_nth(1, al_nth(1, As)), Rest)],
                                    Dmap,
                                    Ge0,
                                    Ltm,
                                    al_wrap((Steps - 1))
                                );
                                false -> case ((Op =:= "l.ge") andalso
                                    (xa_list_len(As) =:= 2) andalso
                                    al_truthy(xa_air_opt_licm_var_p(al_nth(0, As))) andalso
                                    al_truthy(begin
                                        K = xa_air_opt_loop_imm(al_nth(1, As)),
                                        (is_number(K) andalso (K >= 0))
                                    end)) of
                                    true -> xa_air_opt_licm_conj_facts(
                                        Rest,
                                        Dmap,
                                        al_put(Ge0, al_nth(1, al_nth(0, As)), true),
                                        Ltm,
                                        al_wrap((Steps - 1))
                                    );
                                    false -> case ((Op =:= "l.lt") andalso
                                        (xa_list_len(As) =:= 2) andalso
                                        al_truthy(xa_air_opt_licm_var_p(al_nth(0, As))) andalso
                                        al_truthy(begin
                                            K_1 = xa_air_opt_loop_imm(al_nth(1, As)),
                                            (is_number(K_1) andalso (K_1 > 0))
                                        end)) of
                                        true -> V = al_nth(1, al_nth(0, As)),
                                        K_2 = xa_air_opt_loop_imm(al_nth(1, As)),
                                        Old = maps:get(V, Ltm, nil),
                                        xa_air_opt_licm_conj_facts(
                                            Rest,
                                            Dmap,
                                            Ge0,
                                            al_put(Ltm, V, case (is_number(Old) andalso (Old < K_2)) of
                                                true -> Old;
                                                false -> K_2
                                            end),
                                            al_wrap((Steps - 1))
                                        );
                                        false -> case ((Op =:= "l.ult") andalso
                                            (xa_list_len(As) =:= 2) andalso
                                            al_truthy(xa_air_opt_licm_var_p(al_nth(0, As))) andalso
                                            al_truthy(begin
                                                K_3 = xa_air_opt_loop_imm(al_nth(1, As)),
                                                (is_number(K_3) andalso (K_3 > 0))
                                            end)) of
                                            true -> V_1 = al_nth(1, al_nth(0, As)),
                                            K_4 = xa_air_opt_loop_imm(al_nth(1, As)),
                                            Old_1 = maps:get(V_1, Ltm, nil),
                                            xa_air_opt_licm_conj_facts(
                                                Rest,
                                                Dmap,
                                                al_put(Ge0, V_1, true),
                                                al_put(Ltm, V_1, case (is_number(Old_1) andalso (Old_1 < K_4)) of
                                                    true -> Old_1;
                                                    false -> K_4
                                                end),
                                                al_wrap((Steps - 1))
                                            );
                                            false -> xa_air_opt_licm_conj_facts(Rest, Dmap, Ge0, Ltm, al_wrap((Steps - 1)))
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Intersect `ge0` and `ltm` into `v -> K` (strictly proven `0 <= v < K`).
% local
xa_air_opt_licm_ib_join(Ks, Ge0, Ltm, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            V = al_car(Ks),
            xa_air_opt_licm_ib_join(
                al_cdr(Ks),
                Ge0,
                Ltm,
                case maps:is_key(V, Ge0) of
                    true -> al_put(Acc, V, maps:get(V, Ltm, nil));
                    false -> Acc
                end
            )
    end.

%% Extract `idx-vname -> K` (`0 <= idx < K`) proven on the sole true-arm predecessor edge entering non-entry `pre`.
% local
xa_air_opt_licm_cstr_ib_pre(Pre, PredsM, Blocks, Bm) ->
    case (not (is_number(Pre) andalso (Pre > 0))) of
        true -> nil;
        false ->
            Ps = maps:get(Pre, PredsM, nil),
            case (not ((is_list(Ps) andalso Ps =/= []) andalso al_null(al_cdr(Ps)))) of
                true -> nil;
                false ->
                    Dp = al_car(Ps),
                    PreNm = xa_air_blk_name(al_at(Blocks, Pre)),
                    Dblk = al_at(Blocks, Dp),
                    Term = xa_air_blk_term(Dblk),
                    Targs = case (Term =:= nil orelse Term =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Term)
                    end,
                    case (not ((not (Dp =:= Pre)) andalso
                        (not (Term =:= nil orelse Term =:= [])) andalso
                        (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "br") andalso
                        (xa_list_len(Targs) =:= 3) andalso
                        al_truthy(xa_air_opt_licm_var_p(al_nth(0, Targs))) andalso
                        (al_nth(1, al_nth(1, Targs)) =:= PreNm) andalso
                        (not (al_nth(1, al_nth(2, Targs)) =:= PreNm)))) of
                        true -> nil;
                        false ->
                            Dins = maps:get(Dp, Bm, nil),
                            Dmap = xa_air_opt_licm_blk_dmap(Dins, 0, al_len(Dins), #{}),
                            Gl = xa_air_opt_licm_conj_facts([al_nth(1, al_nth(0, Targs))], Dmap, #{}, #{}, 64),
                            Ib = xa_air_opt_licm_ib_join(maps:keys(al_cdr(Gl)), al_car(Gl), al_cdr(Gl), #{}),
                            case (al_len(Ib) =:= 0) of
                                true -> nil;
                                false -> Ib
                            end
                    end
            end
    end.

%% Collect immutable constant string `(attr slen K)` definitions in `insts[i..n)` into `s-vname -> K`.
% local
% -spec xa_air_opt_licm_cstr_slens_insts(any(), integer(), integer(), any()) -> any().
xa_air_opt_licm_cstr_slens_insts(Insts, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Insts, I),
            Sl = case al_truthy(xa_air_opt_licm_dconst_p(Ins)) of
                true -> xa_air_opt_kb_attr_int(xa_air_inst_attrs(Ins), "slen");
                false -> nil
            end,
            xa_air_opt_licm_cstr_slens_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case (is_number(Sl) andalso (Sl > 0)) of
                    true -> al_put(M, al_nth(0, al_car(xa_air_inst_dsts(Ins))), Sl);
                    false -> M
                end
            )
    end.

%% Collect immutable constant string lengths across loop blocks `bids`.
% local
xa_air_opt_licm_cstr_slens_blks(Bids, Bm, M) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> M;
        false ->
            Insts = maps:get(al_car(Bids), Bm, nil),
            xa_air_opt_licm_cstr_slens_blks(
                al_cdr(Bids),
                Bm,
                xa_air_opt_licm_cstr_slens_insts(Insts, 0, al_len(Insts), M)
            )
    end.

%% Build `(cons ib-m slen-m)` when `pre` has proven constant-bound index guards and loop uses immutable const strings.
xa_air_opt_licm_cstr_ctx(Pre, Bids, PredsM, Blocks, Bm) ->
    Ib = xa_air_opt_licm_cstr_ib_pre(Pre, PredsM, Blocks, Bm),
    case (Ib =:= nil orelse Ib =:= []) of
        true -> nil;
        false ->
            Sl0 = xa_air_opt_licm_cstr_slens_blks(Bids, Bm, #{}),
            Sl1 = case is_number(Pre) of
                true -> xa_air_opt_licm_cstr_slens_blks([Pre], Bm, Sl0);
                false -> Sl0
            end,
            case (al_len(Sl1) =:= 0) of
                true -> nil;
                false -> al_cons(Ib, Sl1)
            end
    end.

%% True when `(l.loadx (type i8) s idx (i 1) (i 14))` reads an immutable constant string at a preheader-proven in-bounds index.
xa_air_opt_licm_cstr_loadx_ok_p(Args, Cx) ->
    Ccx = al_at(Cx, 12),
    case ((Ccx =:= nil orelse Ccx =:= []) orelse (not (xa_list_len(Args) =:= 5))) of
        true -> nil;
        false ->
            Ty = al_nth(0, Args),
            S = al_nth(1, Args),
            Ix = al_nth(2, Args),
            Sc = al_nth(3, Args),
            Off = al_nth(4, Args),
            case (not ((is_list(Ty) andalso Ty =/= []) andalso
                (al_car(Ty) =:= 'imm-type') andalso
                (al_nth(1, Ty) =:= "i8") andalso
                al_truthy(xa_air_opt_licm_var_p(S)) andalso
                al_truthy(xa_air_opt_licm_var_p(Ix)) andalso
                (xa_air_opt_loop_imm(Sc) =:= 1) andalso
                (xa_air_opt_loop_imm(Off) =:= 14))) of
                true -> nil;
                false ->
                    Slen = maps:get(xa_air_opt_licm_resolve(al_nth(1, S), al_at(Cx, 8), 0), al_cdr(Ccx), nil),
                    K = maps:get(xa_air_opt_licm_resolve(al_nth(1, Ix), al_at(Cx, 8), 0), al_car(Ccx), nil),
                    (is_number(Slen) andalso is_number(K) andalso (K > 0) andalso (K =< Slen))
            end
    end.

%% True when `v` has a `(kind strbuf)` fact in `valtbl`.
% local
xa_air_sbb_strbuf_p(V, Valtbl) ->
    xa_air_sbb_has_kind_p(xa_air_v_val_facts(V, Valtbl), "strbuf").

% local
xa_air_sbb_has_kind_p(Fs, K) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Fs)) andalso
            (al_str(al_car(al_car(Fs))) =:= "kind") andalso
            al_pairp(al_cdr(al_car(Fs))) andalso
            (al_str(al_nth(1, al_car(Fs))) =:= K)) of
            true -> true;
            false -> xa_air_sbb_has_kind_p(al_cdr(Fs), K)
        end
    end.

%% Parse cap-check block `cblk`: `(l.load i64 sb 3)`, `(l.load i64 sb 11)`, `(l.add ln A)`, `(l.ule nx cp)`, `(br ok F G)`.
%% Returns `(vec c-id sb ln cp A f-id g-nm nx ok)` or nil.
% local
xa_air_sbb_match_cap(Cblk, Blkidx, Valtbl, NeedSbP) ->
    Insts = xa_air_blk_insts(Cblk),
    Tm = xa_air_blk_term(Cblk),
    case ((not (al_len(Insts) =:= 4)) orelse
        (Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br"))) of
        true -> nil;
        false ->
            I0 = al_at(Insts, 0),
            I1 = al_at(Insts, 1),
            I2 = al_at(Insts, 2),
            I3 = al_at(Insts, 3),
            A0 = xa_air_inst_args(I0),
            A1 = xa_air_inst_args(I1),
            A2 = xa_air_inst_args(I2),
            A3 = xa_air_inst_args(I3),
            D0 = xa_air_inst_dsts(I0),
            D1 = xa_air_inst_dsts(I1),
            D2 = xa_air_inst_dsts(I2),
            D3 = xa_air_inst_dsts(I3),
            Tas = xa_air_term_args(Tm),
            case (not ((al_str(xa_air_inst_op(I0)) =:= "l.load") andalso
                (al_str(xa_air_inst_op(I1)) =:= "l.load") andalso
                (al_str(xa_air_inst_op(I2)) =:= "l.add") andalso
                (al_str(xa_air_inst_op(I3)) =:= "l.ule") andalso
                (is_list(D0) andalso D0 =/= []) andalso
                (is_list(D1) andalso D1 =/= []) andalso
                (is_list(D2) andalso D2 =/= []) andalso
                (is_list(D3) andalso D3 =/= []) andalso
                (xa_list_len(A0) =:= 3) andalso
                (xa_list_len(A1) =:= 3) andalso
                (xa_list_len(A2) =:= 2) andalso
                (xa_list_len(A3) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A0)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, A0))) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(0, A1)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, A1))) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(1, A0)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, A0)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, A0)) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(1, A1)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, A1)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, A1)) =:= 11) andalso
                (xa_air_v_op_arg1(al_nth(1, A0)) =:= xa_air_v_op_arg1(al_nth(1, A1))) andalso
                ((not al_truthy(NeedSbP)) orelse
                    al_truthy(xa_air_sbb_strbuf_p(xa_air_v_op_arg1(al_nth(1, A0)), Valtbl))) andalso
                (xa_air_v_op_tag(al_nth(0, A2)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, A2)) =:= xa_air_v_dst_name(al_car(D0))) andalso
                (xa_air_v_op_tag(al_nth(1, A2)) =:= 'imm-i') andalso
                is_number(xa_air_v_op_arg1(al_nth(1, A2))) andalso
                (xa_air_v_op_tag(al_nth(0, A3)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, A3)) =:= xa_air_v_dst_name(al_car(D2))) andalso
                (xa_air_v_op_tag(al_nth(1, A3)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, A3)) =:= xa_air_v_dst_name(al_car(D1))) andalso
                (xa_list_len(Tas) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Tas)) =:= xa_air_v_dst_name(al_car(D3))) andalso
                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                al_null(xa_air_v_op_arg2(al_nth(1, Tas))) andalso
                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref') andalso
                al_null(xa_air_v_op_arg2(al_nth(2, Tas))))) of
                true -> nil;
                false ->
                    Fid = maps:get(xa_air_v_op_arg1(al_nth(1, Tas)), Blkidx, nil),
                    A = xa_air_v_op_arg1(al_nth(1, A2)),
                    case ((not (Fid =:= nil orelse Fid =:= [])) andalso (A >= 1) andalso (A =< 8)) of
                        true ->
                            al_vec([
                                xa_air_blk_id(Cblk),
                                xa_air_v_op_arg1(al_nth(1, A0)),
                                xa_air_v_dst_name(al_car(D0)),
                                xa_air_v_dst_name(al_car(D1)),
                                A,
                                Fid,
                                xa_air_v_op_arg1(al_nth(2, Tas)),
                                xa_air_v_dst_name(al_car(D2)),
                                xa_air_v_dst_name(al_car(D3))
                            ]);
                        false -> nil
                    end
            end
    end.

%% True when `v` has an immutable `(kind string)` fact in `valtbl` (cannot alias any mutable `!strbuf`).
% local
xa_air_sbb_imm_str_p(V, Valtbl) ->
    xa_air_opt_licm_str_kind_p(xa_air_v_val_facts(V, Valtbl)).

%% True when instruction `ins` uses no variable in `forbid` (map `name -> t`).
% local
xa_air_sbb_uses_none_p(As, Forbid) ->
    case (As =:= nil orelse As =:= []) of
        true -> true;
        false -> case ((xa_air_v_op_tag(al_car(As)) =:= var) andalso
            maps:is_key(xa_air_v_op_arg1(al_car(As)), Forbid)) of
            true -> nil;
            false -> xa_air_sbb_uses_none_p(al_cdr(As), Forbid)
        end
    end.

%% Parse fast-store block `fblk` matching `cap`: pure prep insts (never reading `sb`, `cap`'s defs `{ln, cp, nx, ok}`,
%% or `extra-forb`) + `(l.storex T sb ln 1 19 val)` + `ln1 = (l.add ln W)` + `(l.store i64 sb 3 ln1)` + `(jump J sb [(i 1)])`.
% local
xa_air_sbb_match_fast(Fblk, Cap, Blkidx, Valtbl, ExtraForb) ->
    Sb = al_at(Cap, 1),
    Ln = al_at(Cap, 2),
    F0 = case (ExtraForb =:= nil orelse ExtraForb =:= []) of
        true -> #{};
        false -> ExtraForb
    end,
    Forb = al_put(al_put(al_put(al_put(al_put(F0, Sb, true), Ln, true), al_at(Cap, 3), true), al_at(Cap, 7), true), al_at(Cap, 8), true),
    Insts = xa_air_blk_insts(Fblk),
    N = al_len(Insts),
    Tm = xa_air_blk_term(Fblk),
    case ((N < 3) orelse
        (Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "jump"))) of
        true -> nil;
        false ->
            Sx = al_at(Insts, al_wrap((N - 3))),
            Ad = al_at(Insts, al_wrap((N - 2))),
            St = al_at(Insts, al_wrap((N - 1))),
            Sxa = xa_air_inst_args(Sx),
            Ada = xa_air_inst_args(Ad),
            Sta = xa_air_inst_args(St),
            Add = xa_air_inst_dsts(Ad),
            Tas = xa_air_term_args(Tm),
            Jref = case ((is_list(Tas) andalso Tas =/= []) andalso
                al_null(al_cdr(Tas)) andalso
                (xa_air_v_op_tag(al_car(Tas)) =:= 'blk-ref')) of
                true -> al_car(Tas);
                false -> nil
            end,
            Jargs = case (Jref =:= nil orelse Jref =:= []) of
                true -> nil;
                false -> xa_air_v_op_arg2(Jref)
            end,
            Jn = xa_list_len(Jargs),
            case (not ((al_str(xa_air_inst_op(Sx)) =:= "l.storex") andalso
                (xa_list_len(Sxa) =:= 6) andalso
                (xa_air_v_op_tag(al_nth(1, Sxa)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, Sxa)) =:= Sb) andalso
                (xa_air_v_op_tag(al_nth(2, Sxa)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(2, Sxa)) =:= Ln) andalso
                (xa_air_v_op_tag(al_nth(3, Sxa)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(3, Sxa)) =:= 1) andalso
                (xa_air_v_op_tag(al_nth(4, Sxa)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(4, Sxa)) =:= 19) andalso
                al_truthy(xa_air_sbb_uses_none_p([al_nth(5, Sxa)], Forb)) andalso
                (al_str(xa_air_inst_op(Ad)) =:= "l.add") andalso
                (is_list(Add) andalso Add =/= []) andalso
                (xa_list_len(Ada) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, Ada)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Ada)) =:= Ln) andalso
                (xa_air_v_op_tag(al_nth(1, Ada)) =:= 'imm-i') andalso
                is_number(xa_air_v_op_arg1(al_nth(1, Ada))) andalso
                (al_str(xa_air_inst_op(St)) =:= "l.store") andalso
                (xa_list_len(Sta) =:= 4) andalso
                (xa_air_v_op_tag(al_nth(0, Sta)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, Sta))) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(1, Sta)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, Sta)) =:= Sb) andalso
                (xa_air_v_op_tag(al_nth(2, Sta)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, Sta)) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(3, Sta)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(3, Sta)) =:= xa_air_v_dst_name(al_car(Add))) andalso
                (not (Jref =:= nil orelse Jref =:= [])) andalso
                ((Jn =:= 1) orelse (Jn =:= 2)) andalso
                (xa_air_v_op_tag(al_nth(0, Jargs)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Jargs)) =:= Sb) andalso
                ((Jn =:= 1) orelse
                    ((xa_air_v_op_tag(al_nth(1, Jargs)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, Jargs)) =:= 1))) andalso
                al_truthy(xa_air_sbb_pure_slice_p(Insts, 0, al_wrap((N - 3)), Forb, Valtbl)))) of
                true -> nil;
                false ->
                    Jid = maps:get(xa_air_v_op_arg1(Jref), Blkidx, nil),
                    W = xa_air_v_op_arg1(al_nth(1, Ada)),
                    case ((not (Jid =:= nil orelse Jid =:= [])) andalso (W >= 1) andalso (W =< 8)) of
                        true ->
                            al_vec([
                                lists:reverse(xa_air_opt_gvn_prefix(Insts, 0, al_wrap((N - 3)), nil)),
                                Sx,
                                W,
                                Jid,
                                (Jn =:= 2),
                                Tm,
                                xa_air_v_dst_name(al_car(Add))
                            ]);
                        false -> nil
                    end
            end
    end.

%% True when every instruction in `insts[i..n)` is pure (or an `l.loadx` on an immutable `(kind string)` container
%% that can never alias a mutable `!strbuf`) and never references any variable in `forbid`.
% local
% -spec xa_air_sbb_pure_slice_p(list(), integer(), integer(), any(), any()) -> any().
xa_air_sbb_pure_slice_p(Insts, I, N, Forbid, Valtbl) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            OkOp = case ((Op =:= "l.add") orelse
                (Op =:= "l.sub") orelse
                (Op =:= "l.mul") orelse
                (Op =:= "l.and") orelse
                (Op =:= "l.or") orelse
                (Op =:= "l.xor") orelse
                (Op =:= "l.shl") orelse
                (Op =:= "l.shr") orelse
                (Op =:= "l.sar") orelse
                (Op =:= "l.zext") orelse
                (Op =:= "l.sext") orelse
                (Op =:= "l.trunc") orelse
                (Op =:= "l.bswap") orelse
                (Op =:= "l.val.bits") orelse
                (Op =:= "l.fix.word") orelse
                (Op =:= "h.const")) of
                true -> true;
                false -> case ((Op =:= "l.loadx") andalso
                    (is_list(As) andalso As =/= []) andalso
                    al_pairp(al_cdr(As)) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                    (not al_truthy(xa_air_opt_licm_tag_p(xa_air_inst_attrs(Ins), "volatile"))) andalso
                    al_truthy(xa_air_sbb_imm_str_p(xa_air_v_op_arg1(al_nth(1, As)), Valtbl))) of
                    true -> true;
                    false -> nil
                end
            end,
            case (al_truthy(OkOp) andalso al_truthy(xa_air_sbb_uses_none_p(As, Forbid))) of
                true -> xa_air_sbb_pure_slice_p(Insts, al_wrap((I + 1)), N, Forbid, Valtbl);
                false -> nil
            end
    end.

%% Check if join block `jblk` (entered with `(sb [1])`) runs only pure / immutable-string work and ends by branching/jumping
%% to the next cap-check block `c2-id` on `sb-p`. Returns `(list j-id sb-p body-insts c2-id pwf-eq-or-nil)` or nil.
% local
xa_air_sbb_match_join(Jblk, PwfP, Blkidx, Valtbl, ExtraForb) ->
    Ps = xa_air_blk_params(Jblk),
    Insts = xa_air_blk_insts(Jblk),
    N = al_len(Insts),
    Tm = xa_air_blk_term(Jblk),
    case ((Tm =:= nil orelse Tm =:= []) orelse
        (not (xa_list_len(Ps) =:= case al_truthy(PwfP) of
            true -> 2;
            false -> 1
        end))) of
        true -> nil;
        false ->
            SbP = xa_air_v_dst_name(al_nth(0, Ps)),
            PwfNm = case al_truthy(PwfP) of
                true -> xa_air_v_dst_name(al_nth(1, Ps));
                false -> nil
            end,
            F0 = case (ExtraForb =:= nil orelse ExtraForb =:= []) of
                true -> #{};
                false -> ExtraForb
            end,
            Forb = case (PwfNm =:= nil orelse PwfNm =:= []) of
                true -> al_put(F0, SbP, true);
                false -> al_put(al_put(F0, SbP, true), PwfNm, true)
            end,
            Top = al_str(xa_air_term_op(Tm)),
            Tas = xa_air_term_args(Tm),
            case (al_truthy(PwfP) andalso
                (Top =:= "br") andalso
                (N >= 1) andalso
                (xa_list_len(Tas) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref') andalso
                al_null(xa_air_v_op_arg2(al_nth(2, Tas)))) of
                true -> Last = al_at(Insts, al_wrap((N - 1))),
                La = xa_air_inst_args(Last),
                Ld = xa_air_inst_dsts(Last),
                C2id = maps:get(xa_air_v_op_arg1(al_nth(2, Tas)), Blkidx, nil),
                case ((not (C2id =:= nil orelse C2id =:= [])) andalso
                    (al_str(xa_air_inst_op(Last)) =:= "l.eq") andalso
                    (is_list(Ld) andalso Ld =/= []) andalso
                    (xa_air_v_dst_name(al_car(Ld)) =:= xa_air_v_op_arg1(al_nth(0, Tas))) andalso
                    (xa_list_len(La) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, La)) =:= var) andalso
                    (xa_air_v_op_arg1(al_nth(0, La)) =:= PwfNm) andalso
                    (xa_air_v_op_tag(al_nth(1, La)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_nth(1, La)) =:= 0) andalso
                    al_truthy(xa_air_sbb_pure_slice_p(Insts, 0, al_wrap((N - 1)), Forb, Valtbl))) of
                    true ->
                        [
                            xa_air_blk_id(Jblk),
                            SbP,
                            lists:reverse(xa_air_opt_gvn_prefix(Insts, 0, al_wrap((N - 1)), nil)),
                            C2id,
                            xa_air_v_dst_name(al_car(Ld)),
                            PwfNm
                        ];
                    false -> nil
                end;
                false -> case ((Top =:= "jump") andalso
                    (xa_list_len(Tas) =:= 1) andalso
                    (xa_air_v_op_tag(al_car(Tas)) =:= 'blk-ref') andalso
                    al_null(xa_air_v_op_arg2(al_car(Tas))) andalso
                    al_truthy(xa_air_sbb_pure_slice_p(Insts, 0, N, Forb, Valtbl))) of
                    true -> C2id_1 = maps:get(xa_air_v_op_arg1(al_car(Tas)), Blkidx, nil),
                    case (C2id_1 =:= nil orelse C2id_1 =:= []) of
                        true -> nil;
                        false ->
                            [
                                xa_air_blk_id(Jblk),
                                SbP,
                                lists:reverse(xa_air_opt_gvn_prefix(Insts, 0, N, nil)),
                                C2id_1,
                                nil,
                                PwfNm
                            ]
                    end;
                    false -> nil
                end
            end
    end.

%% Collect a chain of `strbuf-push-*!` sites starting at `c0-id`: list of `(list cap-v fast-v join-or-nil)` (max 16).
% local
% -spec xa_air_sbb_chain(any(), any(), any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_sbb_chain(Cid, ExpSb, Blocks, Blkidx, PredCnt, Valtbl, Cforb, Seen, Rem, Acc) ->
    case ((Rem =< 0) orelse maps:is_key(Cid, Seen)) of
        true -> lists:reverse(Acc);
        false ->
            Cap = xa_air_sbb_match_cap(al_at(Blocks, Cid), Blkidx, Valtbl, (ExpSb =:= nil orelse ExpSb =:= [])),
            case ((Cap =:= nil orelse Cap =:= []) orelse
                ((not (ExpSb =:= nil orelse ExpSb =:= [])) andalso (not (al_at(Cap, 1) =:= ExpSb)))) of
                true -> lists:reverse(Acc);
                false ->
                    Fid = al_at(Cap, 5),
                    Cf1 = al_put(al_put(case (Cforb =:= nil orelse Cforb =:= []) of
    true -> #{};
    false -> Cforb
end, al_at(Cap, 7), true), al_at(Cap, 8), true),
                    Cf2 = case (ExpSb =:= nil orelse ExpSb =:= []) of
                        true -> Cf1;
                        false -> al_put(al_put(Cf1, al_at(Cap, 2), true), al_at(Cap, 3), true)
                    end,
                    Fst = case (maps:get(Fid, PredCnt, nil) =:= 1) of
                        true -> xa_air_sbb_match_fast(al_at(Blocks, Fid), Cap, Blkidx, Valtbl, Cf2);
                        false -> nil
                    end,
                    case (Fst =:= nil orelse Fst =:= []) of
                        true -> lists:reverse(Acc);
                        false ->
                            Jid = al_at(Fst, 3),
                            Cf3 = al_put(Cf2, al_at(Fst, 6), true),
                            Jn = case (Rem > 1) of
                                true -> xa_air_sbb_match_join(al_at(Blocks, Jid), al_at(Fst, 4), Blkidx, Valtbl, Cf3);
                                false -> nil
                            end,
                            case (Jn =:= nil orelse Jn =:= []) of
                                true -> lists:reverse(al_cons([Cap, Fst, nil], Acc));
                                false ->
                                    C2 = al_nth(3, Jn),
                                    case al_null(xa_air_sbb_match_cap(al_at(Blocks, C2), Blkidx, Valtbl, nil)) of
                                        true -> lists:reverse(al_cons([Cap, Fst, nil], Acc));
                                        false ->
                                            xa_air_sbb_chain(
                                                C2,
                                                al_nth(1, Jn),
                                                Blocks,
                                                Blkidx,
                                                PredCnt,
                                                Valtbl,
                                                Cf3,
                                                al_put(Seen, Cid, true),
                                                al_wrap((Rem - 1)),
                                                al_cons([Cap, Fst, Jn], Acc)
                                            )
                                    end
                            end
                    end
            end
    end.

%% Add all defs from instruction list `is` into set `m`.
% local
xa_air_sbb_add_defs(Is, M) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> M;
        false ->
            Ds = xa_air_inst_dsts(al_car(Is)),
            xa_air_sbb_add_defs(
                al_cdr(Is),
                case (is_list(Ds) andalso Ds =/= []) of
                    true -> al_put(M, xa_air_v_dst_name(al_car(Ds)), true);
                    false -> M
                end
            )
    end.

%% Collect internal block IDs (`F_j`, intermediate `J_j`, and bypassed `C_{j+1}`/`G_{j+1}`/`pwf-cold` blocks strictly
%% before `J_k`) and internal defined SSA vars of chain `ch`.
% local
% -spec xa_air_sbb_add_cold(any(), any(), any(), integer()) -> any().
xa_air_sbb_add_cold(Blk, Blkidx, Bset, Depth) ->
    case ((Depth =< 0) orelse (Blk =:= nil orelse Blk =:= [])) of
        true -> Bset;
        false ->
            Id = xa_air_blk_id(Blk),
            case maps:is_key(Id, Bset) of
                true -> Bset;
                false ->
                    B1 = al_put(Bset, Id, true),
                    Tm = xa_air_blk_term(Blk),
                    Op = case (Tm =:= nil orelse Tm =:= []) of
                        true -> "";
                        false -> al_str(xa_air_term_op(Tm))
                    end,
                    Tas = case (Tm =:= nil orelse Tm =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Tm)
                    end,
                    case (((Op =:= "jump") orelse (Op =:= "br")) andalso (is_list(Tas) andalso Tas =/= [])) of
                        true -> xa_air_sbb_add_cold_refs(Tas, Blkidx, B1, al_wrap((Depth - 1)));
                        false -> B1
                    end
            end
    end.

% local
% -spec xa_air_sbb_add_cold_refs(any(), any(), any(), integer()) -> any().
xa_air_sbb_add_cold_refs(Tas, Blkidx, Bset, Depth) ->
    case (Tas =:= nil orelse Tas =:= []) of
        true -> Bset;
        false ->
            A = al_car(Tas),
            Tid = case (xa_air_v_op_tag(A) =:= 'blk-ref') of
                true -> maps:get(xa_air_v_op_arg1(A), Blkidx, nil);
                false -> nil
            end,
            xa_air_sbb_add_cold_refs(
                al_cdr(Tas),
                Blkidx,
                case ((Tid =:= nil orelse Tid =:= []) orelse maps:is_key(Tid, Bset)) of
                    true -> Bset;
                    false -> al_put(Bset, Tid, true)
                end,
                Depth
            )
    end.

% local
xa_air_sbb_chain_sets(Ch, Blocks, Blkidx, Bset, Dset, FirstP) ->
    case (Ch =:= nil orelse Ch =:= []) of
        true -> al_cons(Bset, Dset);
        false ->
            E = al_car(Ch),
            Cap = al_nth(0, E),
            Fst = al_nth(1, E),
            Jn = al_nth(2, E),
            B1 = al_put(Bset, al_at(Cap, 5), true),
            D0 = al_put(al_put(al_put(Dset, al_at(Fst, 6), true), al_at(Cap, 7), true), al_at(Cap, 8), true),
            D0b = case al_truthy(FirstP) of
                true -> D0;
                false -> al_put(al_put(D0, al_at(Cap, 2), true), al_at(Cap, 3), true)
            end,
            D1 = xa_air_sbb_add_defs(al_at(Fst, 0), D0b),
            case ((Jn =:= nil orelse Jn =:= []) orelse al_null(al_cdr(Ch))) of
                true -> xa_air_sbb_chain_sets(al_cdr(Ch), Blocks, Blkidx, B1, D1, nil);
                false ->
                    Jid = al_nth(0, Jn),
                    Jblk = al_at(Blocks, Jid),
                    Jtm = xa_air_blk_term(Jblk),
                    Jtas = case (Jtm =:= nil orelse Jtm =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Jtm)
                    end,
                    PwfId = case ((al_str(xa_air_term_op(Jtm)) =:= "br") andalso
                        (xa_list_len(Jtas) =:= 3) andalso
                        (xa_air_v_op_tag(al_nth(1, Jtas)) =:= 'blk-ref')) of
                        true -> maps:get(xa_air_v_op_arg1(al_nth(1, Jtas)), Blkidx, nil);
                        false -> nil
                    end,
                    C2 = al_nth(0, al_car(al_cdr(Ch))),
                    C2id = al_at(C2, 0),
                    G2id = maps:get(al_at(C2, 6), Blkidx, nil),
                    B2 = al_put(al_put(B1, Jid, true), C2id, true),
                    B3 = case (G2id =:= nil orelse G2id =:= []) of
                        true -> B2;
                        false -> al_put(B2, G2id, true)
                    end,
                    B4 = case (PwfId =:= nil orelse PwfId =:= []) of
                        true -> B3;
                        false -> xa_air_sbb_add_cold(al_at(Blocks, PwfId), Blkidx, B3, 2)
                    end,
                    Peq = al_nth(4, Jn),
                    Pnm = al_nth(5, Jn),
                    D1b = al_put(D1, al_nth(1, Jn), true),
                    D1c = case (Pnm =:= nil orelse Pnm =:= []) of
                        true -> D1b;
                        false -> al_put(D1b, Pnm, true)
                    end,
                    D2 = xa_air_sbb_add_defs(
                        al_nth(2, Jn),
                        case (Peq =:= nil orelse Peq =:= []) of
                            true -> D1c;
                            false -> al_put(D1c, Peq, true)
                        end
                    ),
                    xa_air_sbb_chain_sets(al_cdr(Ch), Blocks, Blkidx, B4, D2, nil)
            end
    end.

%% Clone instruction list `is` with fresh `valtbl`-checked destination names and operand map `vm`; returns `(list rev-insts vm1 taken1)`.
% local
xa_air_sbb_clone_insts(Is, Pfx, Vm, Valtbl, Taken, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> [Acc, Vm, Taken];
        false ->
            Ins = al_car(Is),
            Ds = xa_air_inst_dsts(Ins),
            Nargs = xa_air_opt_subst_ops(xa_air_inst_args(Ins), Vm, nil),
            HasD = ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))),
            Onm = case al_truthy(HasD) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            Nnm = case al_truthy(HasD) of
                true -> xa_air_opt_loop_fresh_blk((Pfx ++ Onm), "_", 0, Valtbl, Taken);
                false -> nil
            end,
            Tk1 = case al_truthy(HasD) of
                true -> al_put(Taken, Nnm, true);
                false -> Taken
            end,
            Nds = case al_truthy(HasD) of
                true -> [[Nnm, xa_air_v_dst_type(al_car(Ds))]];
                false -> Ds
            end,
            Nins = xa_air_mk_inst(
                Nds,
                xa_air_inst_op(Ins),
                Nargs,
                xa_air_inst_facts(Ins),
                xa_air_inst_src(Ins),
                xa_air_inst_attrs(Ins)
            ),
            xa_air_sbb_clone_insts(
                al_cdr(Is),
                Pfx,
                case al_truthy(HasD) of
                    true -> al_put(Vm, Onm, [var, Nnm]);
                    false -> Vm
                end,
                Valtbl,
                Tk1,
                al_cons(Nins, Acc)
            )
    end.

%% Build fused block instructions for chain `ch` using base `(sb, ln)` and byte offset `off`; returns `(vec rev-insts off need last-term taken)`.
% local
% -spec xa_air_sbb_build_body(any(), any(), any(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_sbb_build_body(Ch, Sb, Ln, Off, Need, Pfx, Vm, Valtbl, Taken, Acc) ->
    E = al_car(Ch),
    Cap = al_nth(0, E),
    Fst = al_nth(1, E),
    Jn = al_nth(2, E),
    Cl1 = xa_air_sbb_clone_insts(al_at(Fst, 0), Pfx, Vm, Valtbl, Taken, Acc),
    Vm1 = al_nth(1, Cl1),
    Tk1 = al_nth(2, Cl1),
    Sx = al_at(Fst, 1),
    Sxa = xa_air_inst_args(Sx),
    Vop = al_car(xa_air_opt_subst_ops([al_nth(5, Sxa)], Vm1, nil)),
    Nsx = xa_air_mk_inst(
        nil,
        "l.storex",
        [al_nth(0, Sxa), [var, Sb], [var, Ln], ['imm-i', 1], ['imm-i', al_wrap((19 + Off))], Vop],
        xa_air_inst_facts(Sx),
        xa_air_inst_src(Sx),
        xa_air_inst_attrs(Sx)
    ),
    A = al_at(Cap, 4),
    W = al_at(Fst, 2),
    Need1 = begin
        C = al_wrap((Off + A)),
        case (C > Need) of
            true -> C;
            false -> Need
        end
    end,
    Off1 = al_wrap((Off + W)),
    Acc1 = al_cons(Nsx, al_nth(0, Cl1)),
    case al_null(al_cdr(Ch)) of
        true ->
            LnEnd = xa_air_opt_loop_fresh_blk((Pfx ++ "ln_end"), "_", 0, Valtbl, Tk1),
            Tk2 = al_put(Tk1, LnEnd, true),
            Iad = xa_air_mk_inst([[LnEnd, "i64"]], "l.add", [[var, Ln], ['imm-i', Off1]], nil, nil, nil),
            Ist = xa_air_mk_inst(
                nil,
                "l.store",
                [['imm-type', "i64"], [var, Sb], ['imm-i', 3], [var, LnEnd]],
                nil,
                nil,
                nil
            ),
            Ltm = al_at(Fst, 5),
            Jref = al_car(xa_air_term_args(Ltm)),
            Njargs = xa_air_opt_subst_ops(xa_air_v_op_arg2(Jref), Vm1, nil),
            Ntm = xa_air_mk_term(
                "jump",
                [['blk-ref', xa_air_v_op_arg1(Jref), Njargs]],
                xa_air_term_src(Ltm),
                xa_air_term_attrs(Ltm)
            ),
            al_vec([[Ist | al_cons(Iad, Acc1)], Off1, Need1, Ntm, Tk2]);
        false ->
            Vm2 = al_put(Vm1, al_nth(1, Jn), [var, Sb]),
            Cl2 = xa_air_sbb_clone_insts(al_nth(2, Jn), Pfx, Vm2, Valtbl, Tk1, Acc1),
            xa_air_sbb_build_body(
                al_cdr(Ch),
                Sb,
                Ln,
                Off1,
                Need1,
                Pfx,
                al_nth(1, Cl2),
                Valtbl,
                al_nth(2, Cl2),
                al_nth(0, Cl2)
            )
    end.

%% Walk blocks `b..nb-1`, fusing every qualifying `strbuf-push-*!` chain of length >= 2.
% local
% -spec xa_air_sbb_scan(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_sbb_scan(Blocks, B, Nb, Blkidx, PredCnt, Valtbl, Taken, SkipM, Edits, Extra, Seq) ->
    case (B >= Nb) of
        true -> [Edits, lists:reverse(Extra)];
        false -> case maps:is_key(B, SkipM) of
            true -> xa_air_sbb_scan(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                PredCnt,
                Valtbl,
                Taken,
                SkipM,
                Edits,
                Extra,
                Seq
            );
            false -> Ch = xa_air_sbb_chain(B, nil, Blocks, Blkidx, PredCnt, Valtbl, nil, #{}, 16, nil),
            case (xa_list_len(Ch) < 2) of
                true ->
                    xa_air_sbb_scan(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Blkidx,
                        PredCnt,
                        Valtbl,
                        Taken,
                        SkipM,
                        Edits,
                        Extra,
                        Seq
                    );
                false ->
                    LastJid = al_at(al_nth(1, al_car(lists:reverse(Ch))), 3),
                    Sets = xa_air_sbb_chain_sets(Ch, Blocks, Blkidx, al_put(#{}, B, true), #{}, true),
                    Bset = maps:remove(LastJid, al_car(Sets)),
                    case (not al_truthy(xa_air_sbb_no_escape_p(Blocks, 0, Nb, Bset, al_cdr(Sets)))) of
                        true ->
                            xa_air_sbb_scan(
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                Blkidx,
                                PredCnt,
                                Valtbl,
                                Taken,
                                SkipM,
                                Edits,
                                Extra,
                                Seq
                            );
                        false ->
                            C0 = al_nth(0, al_car(Ch)),
                            Sb = al_at(C0, 1),
                            Ln = al_at(C0, 2),
                            Cp = al_at(C0, 3),
                            Cblk = al_at(Blocks, B),
                            Cinsts = xa_air_blk_insts(Cblk),
                            Pfx = (xa_air_opt_loop_fresh_blk("sbb", "_", Seq, Valtbl, Taken) ++ "_"),
                            BfNm = xa_air_opt_loop_fresh_blk("sbb_f", "", Seq, Blkidx, Taken),
                            BsNm = xa_air_opt_loop_fresh_blk("sbb_s", "", Seq, Blkidx, al_put(Taken, BfNm, true)),
                            Tk2 = al_put(al_put(Taken, BfNm, true), BsNm, true),
                            Bd = xa_air_sbb_build_body(Ch, Sb, Ln, 0, 0, Pfx, #{}, Valtbl, Tk2, nil),
                            Need = al_at(Bd, 2),
                            Tk3 = al_at(Bd, 4),
                            LeNm = xa_air_opt_loop_fresh_blk((Pfx ++ "le"), "_", 0, Valtbl, Tk3),
                            RmNm = xa_air_opt_loop_fresh_blk((Pfx ++ "rm"), "_", 0, Valtbl, al_put(Tk3, LeNm, true)),
                            OkNm = xa_air_opt_loop_fresh_blk(
                                (Pfx ++ "ok"),
                                "_",
                                0,
                                Valtbl,
                                al_put(al_put(Tk3, LeNm, true), RmNm, true)
                            ),
                            C1Nm = xa_air_opt_loop_fresh_blk(
                                "sbb_c",
                                "",
                                Seq,
                                Blkidx,
                                al_put(al_put(al_put(Tk3, LeNm, true), RmNm, true), OkNm, true)
                            ),
                            Tk4 = al_put(al_put(al_put(al_put(Tk3, LeNm, true), RmNm, true), OkNm, true), C1Nm, true),
                            NcInsts = xa_air_list_to_vec(
                                [
                                    al_at(Cinsts, 0),
                                    al_at(Cinsts, 1),
                                    xa_air_mk_inst([[LeNm, "b1"]], "l.ule", [[var, Ln], [var, Cp]], nil, nil, nil)
                                ]
                            ),
                            NcBlk = xa_air_mk_blk(
                                B,
                                xa_air_blk_name(Cblk),
                                xa_air_blk_params(Cblk),
                                NcInsts,
                                xa_air_mk_term("br", [[var, LeNm], ['blk-ref', C1Nm, nil], ['blk-ref', BsNm, nil]], nil, nil),
                                xa_air_blk_attrs(Cblk)
                            ),
                            C1Blk = xa_air_mk_blk(
                                -1,
                                C1Nm,
                                nil,
                                xa_air_list_to_vec(
                                    [
                                        xa_air_mk_inst([[RmNm, "i64"]], "l.sub", [[var, Cp], [var, Ln]], nil, nil, nil),
                                        xa_air_mk_inst([[OkNm, "b1"]], "l.ule", [['imm-i', Need], [var, RmNm]], nil, nil, nil)
                                    ]
                                ),
                                xa_air_mk_term("br", [[var, OkNm], ['blk-ref', BfNm, nil], ['blk-ref', BsNm, nil]], nil, nil),
                                nil
                            ),
                            BfBlk = xa_air_mk_blk(-1, BfNm, nil, xa_air_list_to_vec(lists:reverse(al_at(Bd, 0))), al_at(Bd, 3), nil),
                            BsBlk = xa_air_mk_blk(
                                -1,
                                BsNm,
                                nil,
                                xa_air_list_to_vec([al_at(Cinsts, 2), al_at(Cinsts, 3)]),
                                xa_air_blk_term(Cblk),
                                ["cold"]
                            ),
                            Skip1 = xa_air_sbb_mark_chain(Ch, SkipM),
                            xa_air_sbb_scan(
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                Blkidx,
                                PredCnt,
                                Valtbl,
                                Tk4,
                                Skip1,
                                al_put(Edits, B, NcBlk),
                                [BsBlk | [BfBlk | al_cons(C1Blk, Extra)]],
                                al_wrap((Seq + 1))
                            )
                    end
            end
        end
    end.

% local
xa_air_sbb_mark_chain(Ch, M) ->
    case (Ch =:= nil orelse Ch =:= []) of
        true -> M;
        false -> xa_air_sbb_mark_chain(al_cdr(Ch), al_put(M, al_at(al_nth(0, al_car(Ch)), 0), true))
    end.

%% Public entry: Coalesce straight-line `strbuf-push-*!` chains on `-O2` functions.
xa_air_opt_sb_batch_fn(Fn) ->
    Attrs = xa_air_fn_attrs(Fn),
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    case ((Nb < 6) orelse
        al_truthy(xa_air_v_has_attr_p(Attrs, "opt-size")) orelse
        (not al_truthy(xa_air_opt_loop_enabled_p(Fn)))) of
        true -> xa_air_opt_sar3_cancel_fn(Fn);
        false ->
            Blkidx = xa_air_fn_blkidx(Fn),
            Valtbl = xa_air_fn_valtbl(Fn),
            PredCnt = xa_air_opt_l_dp_pred_counts(Blocks, 0, Nb, Blkidx, #{}),
            Res = xa_air_sbb_scan(Blocks, 0, Nb, Blkidx, PredCnt, Valtbl, #{}, #{}, #{}, nil, 0),
            Edits = al_nth(0, Res),
            Extra = al_nth(1, Res),
            case (Extra =:= nil orelse Extra =:= []) of
                true -> xa_air_opt_sar3_cancel_fn(Fn);
                false ->
                    Merged = xa_air_opt_h_merge_blks(Blocks, 0, Nb, Edits, nil),
                    xa_air_opt_sar3_cancel_fn(xa_air_opt_dce_fn(xa_air_opt_rebuild_fn(Fn, xa_air_opt_l_append_blks(Merged, 0, Nb, Extra, nil))))
            end
    end.

%% Pure zero-alloc zero-fuel read-only runtime callees safe inside read-only PWF/PTW helpers (`ro-fns`).
xa_air_pwf_ro_rt_ok_p(Rtn) ->
    case is_list(Rtn) of
        true ->
            case string_eq_at(Rtn, 0, "rt_err_") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case string_eq_at(Rtn, 0, "rt_prim_oob") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case string_eq_at(Rtn, 0, "rt_w1d_err_") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    ((Rtn =:= "rt_sb_stack_err") orelse
                                        (Rtn =:= "rt_b_u8_vec_ref") orelse
                                        (Rtn =:= "rt_b_i32_vec_ref") orelse
                                        (Rtn =:= "rt_b_u8_vec_u16_at") orelse
                                        (Rtn =:= "rt_b_u8_vec_u32_at") orelse
                                        (Rtn =:= "rt_b_u8_vec_u56_at") orelse
                                        (Rtn =:= "rt_b_u8_vec_len") orelse
                                        (Rtn =:= "rt_b_i32_vec_len") orelse
                                        (Rtn =:= "rt_b_i64_vec_len") orelse
                                        (Rtn =:= "rt_b_f64_vec_len") orelse
                                        (Rtn =:= "rt_b_f32_vec_len"))
                            end
                    end
            end;
        false -> nil
    end.

%% Scan block instructions for strict zero-store zero-alloc read-only purity; returns `(ok . callees)`.
xa_air_pwf_ro_scan_insts(Insts, I, N, Cs) ->
    case (I >= N) of
        true -> al_cons(true, Cs);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = xa_air_pwf_op(Ins),
            Args = xa_air_inst_args(Ins),
            case al_truthy(xa_air_pwf_ro_op_p(Op)) of
                true -> xa_air_pwf_ro_scan_insts(Insts, al_wrap((I + 1)), N, Cs);
                false -> case ((Op =:= "call.rt") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    al_truthy(xa_air_pwf_ro_rt_ok_p(xa_air_v_callee_name(Args)))) of
                    true -> xa_air_pwf_ro_scan_insts(Insts, al_wrap((I + 1)), N, Cs);
                    false -> case ((Op =:= "call") andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                        true -> xa_air_pwf_ro_scan_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            al_cons(al_str(xa_air_v_op_arg1(al_car(Args))), Cs)
                        );
                        false -> [nil]
                    end
                end
            end
    end.

%% Scan all blocks of a function for zero-store zero-alloc read-only purity; returns `(ok . callees)`.
xa_air_pwf_ro_scan_blks(Blocks, B, Nb, Cs) ->
    case (B >= Nb) of
        true -> al_cons(true, Cs);
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            Top = case (Term =:= nil orelse Term =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Term))
            end,
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) of
                true -> [nil];
                false ->
                    Ir = xa_air_pwf_ro_scan_insts(xa_air_blk_insts(Blk), 0, xa_air_v_ninsts(xa_air_blk_insts(Blk)), Cs),
                    case (not al_truthy(al_car(Ir))) of
                        true -> [nil];
                        false -> case ((Top =:= "jump") orelse
                            (Top =:= "br") orelse
                            (Top =:= "switch") orelse
                            (Top =:= "ret") orelse
                            (Top =:= "trap") orelse
                            (Top =:= "unreachable")) of
                            true -> xa_air_pwf_ro_scan_blks(Blocks, al_wrap((B + 1)), Nb, al_cdr(Ir));
                            false -> case ((Top =:= "tailcall") andalso
                                (is_list(Targs) andalso Targs =/= []) andalso
                                (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym')) of
                                true -> xa_air_pwf_ro_scan_blks(
                                    Blocks,
                                    al_wrap((B + 1)),
                                    Nb,
                                    al_cons(al_str(xa_air_v_op_arg1(al_car(Targs))), al_cdr(Ir))
                                );
                                false -> [nil]
                            end
                        end
                    end
            end
    end.

%% Collect candidate read-only functions mapping `name -> callee-list` (excluding `"acr-preempt"`).
xa_air_pwf_ro_cands(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            Blks = xa_air_fn_blocks(Fn),
            Nb = case (is_tuple(Blks) andalso element(1, Blks) =:= al_vec) of
                true -> al_len(Blks);
                false -> 0
            end,
            Ok0 = ((Nb > 0) andalso (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "acr-preempt")))),
            Sr = case al_truthy(Ok0) of
                true -> xa_air_pwf_ro_scan_blks(Blks, 0, Nb, nil);
                false -> [nil]
            end,
            xa_air_pwf_ro_cands(
                al_cdr(Fns),
                case al_truthy(al_car(Sr)) of
                    true -> al_put(Acc, al_str(xa_air_fn_name(Fn)), al_cdr(Sr));
                    false -> Acc
                end
            )
    end.

%% True when every callee name in `cs` is present in candidate map `m`.
xa_air_pwf_ro_cs_in_p(Cs, M) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> true;
        false -> case (not maps:is_key(al_car(Cs), M)) of
            true -> nil;
            false -> xa_air_pwf_ro_cs_in_p(al_cdr(Cs), M)
        end
    end.

%% Single pruning round of the read-only callee greatest fixed point; returns `(m1 . changed)`.
xa_air_pwf_ro_prune(Ks, M, Chg) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(M, Chg);
        false ->
            Nm = al_car(Ks),
            case al_truthy(xa_air_pwf_ro_cs_in_p(maps:get(Nm, M, nil), M)) of
                true -> xa_air_pwf_ro_prune(al_cdr(Ks), M, Chg);
                false -> xa_air_pwf_ro_prune(al_cdr(Ks), maps:remove(Nm, M), true)
            end
    end.

%% Compute the transitive greatest fixed point of strictly read-only zero-alloc zero-store functions.
xa_air_pwf_ro_fns_gfp(Fns) ->
    xa_air_pwf_ro_gfp_loop(xa_air_pwf_ro_cands(Fns, #{}), 16).

%% Iterate read-only candidate pruning until convergence (bounded to `rounds`, dropping all if unclosed).
xa_air_pwf_ro_gfp_loop(M, Rounds) ->
    case (Rounds =< 0) of
        true -> #{};
        false ->
            Pr = xa_air_pwf_ro_prune(maps:keys(M), M, nil),
            case al_truthy(al_cdr(Pr)) of
                true -> xa_air_pwf_ro_gfp_loop(al_car(Pr), al_wrap((Rounds - 1)));
                false -> al_car(Pr)
            end
    end.

%% Record caller `vps` param indices passed into any required `cplist` slot of a single call's `cargs`.
xa_air_ptw_mark_cargs(Cplist, Cargs, Vps, Used) ->
    case (Cplist =:= nil orelse Cplist =:= []) of
        true -> Used;
        false ->
            Ca = al_nth(al_car(al_car(Cplist)), Cargs),
            Cv = case (Ca =:= nil orelse Ca =:= []) of
                true -> nil;
                false -> xa_air_pwf_var(Ca)
            end,
            xa_air_ptw_mark_cargs(al_cdr(Cplist), Cargs, Vps, xa_air_ptw_mark_vp(Vps, Cv, Used))
    end.

%% Mark matching `(pidx . pnm)` entry in `vps` when `cv` equals `pnm`.
xa_air_ptw_mark_vp(Vps, Cv, Used) ->
    case ((Vps =:= nil orelse Vps =:= []) orelse (Cv =:= nil orelse Cv =:= [])) of
        true -> Used;
        false -> case (al_cdr(al_car(Vps)) =:= Cv) of
            true -> al_put(Used, al_car(al_car(Vps)), true);
            false -> xa_air_ptw_mark_vp(al_cdr(Vps), Cv, Used)
        end
    end.

%% Collect caller `vps` param indices forwarded to any candidate callee's required `plist` slots.
xa_air_ptw_caller_used(Cs, Cands, Vps, Used) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Used;
        false ->
            C = al_car(Cs),
            Cr = maps:get(al_car(al_cdr(C)), Cands, nil),
            xa_air_ptw_caller_used(
                al_cdr(Cs),
                Cands,
                Vps,
                case (Cr =:= nil orelse Cr =:= []) of
                    true -> Used;
                    false -> xa_air_ptw_mark_cargs(al_at(Cr, 1), al_cdr(al_cdr(C)), Vps, Used)
                end
            )
    end.

%% Filter `vps` in original parameter order to entries whose index is present in `used`.
xa_air_ptw_filter_vps(Vps, Used, Acc) ->
    case (Vps =:= nil orelse Vps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_ptw_filter_vps(
                al_cdr(Vps),
                Used,
                case maps:is_key(al_car(al_car(Vps)), Used) of
                    true -> al_cons(al_car(Vps), Acc);
                    false -> Acc
                end
            )
    end.

%% Infer minimal required writable `plist` for a caller when `sites` is empty, avoiding false checks on read-only params.
xa_air_ptw_infer_caller_pl(Cs, Cands, Vps, Pl0, Sites, Nnp) ->
    case ((is_list(Sites) andalso Sites =/= []) orelse (not al_pairp(al_cdr(Vps)))) of
        true ->
            case ((Nnp > xa_list_len(Pl0)) andalso (xa_list_len(Vps) >= Nnp)) of
                true -> Vps;
                false -> Pl0
            end;
        false ->
            Sub = xa_air_ptw_filter_vps(Vps, xa_air_ptw_caller_used(Cs, Cands, Vps, #{}), nil),
            case (is_list(Sub) andalso Sub =/= []) of
                true -> Sub;
                false -> case ((Nnp > xa_list_len(Pl0)) andalso (xa_list_len(Vps) >= Nnp)) of
                    true -> Vps;
                    false -> Pl0
                end
            end
    end.

%% Propagate `ref:`/`lbv:` on single-pred params (`bps` = nil) or loop-invariant header params (`bps` = back-edge preds).
% -spec xa_air_opt_dp_bind_rel(any(), any(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_dp_bind_rel(Params, Ea, J, Bps, Tname, Blocks, Pm0, Pm) ->
    case ((Params =:= nil orelse Params =:= []) orelse (Ea =:= nil orelse Ea =:= [])) of
        true -> Pm;
        false ->
            Pn = xa_air_v_param_name(al_car(Params)),
            A = al_car(Ea),
            Ok = case (al_str(xa_air_v_param_type(al_car(Params))) =:= "val") of
                true ->
                    case (xa_air_v_op_tag(A) =:= var) of
                        true ->
                            case (Bps =:= nil orelse Bps =:= []) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_air_opt_dp_all_be_id_p(Bps, J, Pn, Tname, Blocks)
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Av = case al_truthy(Ok) of
                true -> xa_air_v_op_arg1(A);
                false -> nil
            end,
            Pm1 = case (Av =:= nil orelse Av =:= []) of
                true -> Pm;
                false -> al_put(Pm, ("ref:" ++ Pn), xa_air_opt_dp_ref_get(Av, Pm0))
            end,
            Lbv = case (Av =:= nil orelse Av =:= []) of
                true -> nil;
                false -> maps:get(("lbv:" ++ Av), Pm0, nil)
            end,
            Pm2 = case (Lbv =:= nil orelse Lbv =:= []) of
                true -> Pm1;
                false -> al_put(Pm1, ("lbv:" ++ Pn), Lbv)
            end,
            xa_air_opt_dp_bind_rel(al_cdr(Params), al_cdr(Ea), al_wrap((J + 1)), Bps, Tname, Blocks, Pm0, Pm2)
    end.

%% True when every back-edge pred in `bps` passes `(var pn)` unchanged at param index `j` of `tname`.
% local
% -spec xa_air_opt_dp_all_be_id_p(any(), integer(), any(), any(), any()) -> any().
xa_air_opt_dp_all_be_id_p(Bps, J, Pn, Tname, Blocks) ->
    case (Bps =:= nil orelse Bps =:= []) of
        true -> true;
        false ->
            Ea = xa_air_opt_dp_pred_eargs(al_car(Bps), Tname, Blocks),
            case (is_list(Ea) andalso Ea =/= []) of
                true ->
                    case (J < xa_list_len(Ea)) of
                        true ->
                            case (al_nth(J, Ea) =:= [var, Pn]) of
                                true ->
                                    xa_air_opt_dp_all_be_id_p(al_cdr(Bps), J, Pn, Tname, Blocks);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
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

