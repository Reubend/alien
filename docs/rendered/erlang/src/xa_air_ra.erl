% [Alien pure view (erlang) | 313 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_ra_to_vec/1, xa_air_ra_in_list_p/2, xa_air_ra_add_unique/2, xa_air_ra_map_from_list_loop/3, xa_air_ra_map_from_list/1, xa_air_ra_wl_set_loop/2, xa_air_ra_align_up/2, xa_air_ra_max2/2, xa_air_ra_min2/2, xa_air_ra_q_empty_p/1, xa_air_ra_q_push/2, xa_air_ra_q_pop/1, xa_air_ra_iset_union_loop/3, xa_air_ra_iset_union/2, xa_air_ra_iset_diff_loop/3, xa_air_ra_iset_diff/2, xa_air_ra_iset_ud_loop/4, xa_air_ra_iset_union_diff/3, xa_air_ra_iset_eq_p/2, xa_air_ra_bm_andnot/2, xa_air_ra_bm_from_list_loop/2, xa_air_ra_bm_to_list_loop/3, xa_air_ra_bm_to_list_rev/3, xa_air_ra_bm_to_list/1, xa_air_ra_csort_asc/3, xa_air_ra_csort_desc/3, xa_air_ra_csort_runs/2, xa_air_ra_csort_merge/3, xa_air_ra_csort_pass/2, xa_air_ra_csort_outer/1, xa_air_ra_sort_car/1, xa_air_ra_ev_drop_eq/2, xa_air_ra_ev_first/2, xa_air_ra_ev_tied/3, xa_air_ra_ev_uniq/3, xa_air_ra_ivsort_runs/2, xa_air_ra_msort_pass/2, xa_air_ra_msort_outer/1, xa_air_ra_sort/2, xa_air_ra_dedup_sorted_int_loop/4, xa_air_ra_isort_asc/3, xa_air_ra_isort_desc/3, xa_air_ra_isort_runs/2, xa_air_ra_isort_merge/3, xa_air_ra_isort_pass/2, xa_air_ra_isort_outer/1, xa_air_ra_isort/1, xa_air_ra_iset_from_list/1, xa_air_ra_heap_lt/4, xa_air_ra_heap_up/2, xa_air_ra_heap_down/3, xa_air_ra_heap_merge/2, xa_air_ra_heap_push/3, xa_air_ra_heap_min_key/1, xa_air_ra_heap_min_val/1, xa_air_ra_heap_pop/1, xa_air_ra_vec_any_between_loop/5, xa_air_ra_vec_any_between_p/3, xa_air_ra_vec_first_gt/4, xa_air_ra_vec_has_p/2, xa_air_ra_mk_target/11, xa_air_ra_tgt_idx_pools/3, xa_air_ra_tgt_idx_list/3, xa_air_ra_tgt_idx_mask/3, xa_air_ra_tgt_pool_masks/2, xa_air_ra_idx_list_mask/2, xa_air_ra_tgt_name/1, xa_air_ra_tgt_root/1, xa_air_ra_tgt_rawsave/1, xa_air_ra_tgt_scratch/1, xa_air_ra_tgt_fp/1, xa_air_ra_tgt_fpsave/1, xa_air_ra_tgt_reserved/1, xa_air_ra_tgt_stack_align/1, xa_air_ra_tgt_args/1, xa_air_ra_tgt_rets/1, xa_air_ra_tgt_all_caller/1, xa_air_ra_tgt_reg_names/1, xa_air_ra_tgt_reg_idx_map/1, xa_air_ra_tgt_caller_mask/1, xa_air_ra_tgt_idx_pools_vec/1, xa_air_ra_tgt_pool_mask_vec/1, xa_air_ra_tgt_is_root_p/2, xa_air_ra_tgt_is_rawsave_p/2, xa_air_ra_tgt_is_scratch_p/2, xa_air_ra_tgt_is_fp_p/2, xa_air_ra_tgt_is_fpsave_p/2, xa_air_ra_tgt_is_pinned_p/2, xa_air_ra_tgt_is_reserved_p/2, xa_air_ra_tgt_reg_class/2, xa_air_ra_target_x64/0, xa_air_ra_target_x64_r15/0, xa_air_ra_target_win64/0, xa_air_ra_target_x64_nhr/0, xa_air_ra_target_x64_r15_nhr/0, xa_air_ra_target_win64_nhr/0, xa_air_ra_target_x64_for_nhr/1, xa_air_ra_target_for_x64_td/1, xa_air_ra_target_a64/0, xa_air_ra_mk_vreg/3, xa_air_ra_vreg_id/1, xa_air_ra_vreg_name/1, xa_air_ra_vreg_rep/1, xa_air_ra_mk_use/2, xa_air_ra_mk_def/2, xa_air_ra_mk_minst/5, xa_air_ra_minst_clobbers/1, xa_air_ra_minst_flags/1, xa_air_ra_mk_mblk/7, xa_air_ra_mk_mblk_h/8, xa_air_ra_mk_mblk_hc/9, xa_air_ra_mk_mblk_hn/10, xa_air_ra_mk_mblk_hca/10, xa_air_ra_mblk_name/1, xa_air_ra_mblk_params/1, xa_air_ra_mblk_minsts/1, xa_air_ra_mblk_catch_enters/1, xa_air_ra_mblk_has_norm_succs_p/1, xa_air_ra_mblk_norm_succs/1, xa_air_ra_mk_mfn/6, xa_air_ra_mfn_vregs/1, xa_air_ra_mfn_blks/1, xa_air_ra_mfn_has_safepoint/1, xa_air_ra_norm_rep/1, xa_air_ra_norm_rep_slow/1, xa_air_ra_rep_kind/1, xa_air_ra_vmap_get/2, xa_air_ra_vrep_get/2, xa_air_ra_bridge_vregs_v/2, xa_air_ra_bridge_vregs_scan/6, xa_air_ra_bridge_vmap_loop/3, xa_air_ra_bridge_vregs_loop/6, xa_air_ra_bridge_blk_map_loop/4, xa_air_ra_bridge_param_vids/3, xa_air_ra_bridge_blk_param_vids_loop/5, xa_air_ra_bridge_is_h_gc_op_p/1, xa_air_ra_bridge_is_flag_def_op_p/1, xa_air_ra_bridge_is_x64_2addr_p/1, xa_air_ra_bridge_dst_vids/3, xa_air_ra_bridge_build_uses_raw/12, xa_air_ra_bridge_build_defs/12, xa_air_ra_bridge_raw_arg0_var_p/1, xa_air_ra_bridge_inst/4, xa_air_ra_bridge_insts_loop/7, xa_air_ra_bridge_edge_pairs/4, xa_air_ra_bridge_blk_refs_loop/6, xa_air_ra_bridge_hcase_refs_insts/8, xa_air_ra_bridge_catch_step_insts/8, xa_air_ra_bridge_catch_succs/3, xa_air_ra_bridge_catch_wl_push/5, xa_air_ra_bridge_catch_prop_handlers/4, xa_air_ra_bridge_catch_wl/6, xa_air_ra_bridge_catch_enters_insts/5, xa_air_ra_bridge_any_flag_p/2, xa_air_ra_bridge_blocks_loop/12, xa_air_ra_blocks_have_handler_p/3, xa_air_ra_from_air_fn/2, xa_air_ra_str_has_p/2, xa_air_ra_all_digits_p/3, xa_air_ra_cold_name_p/1, xa_air_ra_rpo_cold_blk_p/1, xa_air_ra_rpo_cold_vec_loop/4, xa_air_ra_rpo_split_succs/4, xa_air_ra_bset_new/1, xa_air_ra_bset_has/2, xa_air_ra_bset_add/2, xa_air_ra_bset_del/2, xa_air_ra_rpo_heads_loop/6, xa_air_ra_rpo_order_succs/5, xa_air_ra_rpo_dfs_loop/7, xa_air_ra_rpo_unreached_loop/7, xa_air_ra_rpo_order/1, xa_air_ra_rpo_order_cv/2, xa_air_ra_ld_edges_succs/6, xa_air_ra_ld_edges/5, xa_air_ra_ld_preds/5, xa_air_ra_ld_latches/3, xa_air_ra_loop_depths/2, xa_air_ra_xc_refs/3, xa_air_ra_xc_call_op_p/1, xa_air_ra_xc_scan/7, xa_air_ra_xc_blocks/7, xa_air_ra_xc_add_preds/3, xa_air_ra_xc_preds/5, xa_air_ra_xc_dec/3, xa_air_ra_xc_peel/4, xa_air_ra_xc_pick/6, xa_air_ra_xc_reach/3, xa_air_ra_xc_indeg/4, xa_air_ra_xc_fpeel/4, xa_air_ra_xc_with_succs/3, xa_air_ra_xc_reach_in/4, xa_air_ra_xc_bypass/4, xa_air_ra_xc_cands/9, xa_air_ra_xc_name_set/2, xa_air_ra_xc_region_defs/5, xa_air_ra_xc_inst_defs/4, xa_air_ra_xc_any_out_p/2, xa_air_ra_xc_after_call/3, xa_air_ra_xc_blk_out_p/3, xa_air_ra_xc_insts_out_p/4, xa_air_ra_xc_reach_out_p/6, xa_air_ra_xc_gainers/8, xa_air_ra_xc_mark/5, xa_air_ra_tgt_cold_calls_p/1, xa_air_ra_xc_mark_exit_calls/2, xa_air_ra_lx_partner/8, xa_air_ra_lx_partner_idxs/4, xa_air_ra_lx_count_eq/3, xa_air_ra_lx_partner_best/8, xa_air_ra_ecw_key/2, xa_air_ra_ecw_pairs/3, xa_air_ra_ecw_ecs/3, xa_air_ra_ecw_blks/4, xa_air_ra_lx_loop_cx/7, xa_air_ra_chain_maps/3, xa_air_ra_lx_chain_partner/9, xa_air_ra_chain_walk/13, xa_air_ra_chain_fit/11, xa_air_ra_lx_partner_first_p/1, xa_air_ra_lx_partner_pre/9, xa_air_ra_pw_bump/4, xa_air_ra_pw_add/8, xa_air_ra_pw_best/6, xa_air_ra_lx_partner_w/9, xa_air_ra_lx_pick_free_cs_u/8, xa_air_ra_lx_pick_free_cs/8, xa_air_ra_remat_f64_p/4, xa_air_ra_remat_presplit_keep/3, xa_air_ra_remat_keep_val/3, xa_air_ra_a64_hint_kind/2, xa_air_ra_bs_remat_f64_src/1, xa_air_ra_bs_rf64_defs/3, xa_air_ra_bs_rf64_bits/1, xa_air_ra_bs_rf64_uses/3, xa_air_ra_bs_rf64_none_left_p/4, xa_air_ra_bs_rf64_ok_p/4, xa_air_ra_bs_remat_f64/2, xa_air_ra_bs_lc_src1/0, xa_air_ra_bs_lc_src2/0, xa_air_ra_bs_lc_same_p/3, xa_air_ra_bs_lc_ok_p/5, xa_air_ra_bs_loop_coalesce/2, xa_air_ra_ls_depth/3, xa_air_ra_ls_edge_movs/5, xa_air_ra_ls_slot_opnds/3, xa_air_ra_ls_con_movs/4, xa_air_ra_ls_copy_mov/2, xa_air_ra_ls_slot_insts/5, xa_air_ra_ls_slot_refs/5, xa_air_ra_ls_wcost/6, xa_air_ra_ls_tag0_insts/5, xa_air_ra_ls_tag0/4, xa_air_ra_ls_n_slots/5, xa_air_ra_loop_stats_res/3, xa_air_ra_loop_stats_fn/3, xa_air_ra_ls_fw/2, xa_air_ra_loop_stats_forms/4, xa_air_ra_loop_stats/1, xa_air_ra_lx_refill_occ/4, xa_air_ra_lx_refill_spills/3, xa_air_ra_remat_presplit_keep_blks/4, xa_air_ra_remat_i64_p/4, xa_air_ra_remat_filter_i64/4, xa_air_ra_remat_vb_x64/8, xa_air_ra_hot_end/4, xa_air_ra_prio_same_start/2, xa_air_ra_ranges_len_from/3, xa_air_ra_density_len/2, xa_air_ra_evict_one_w/7, xa_air_ra_weight_evict_selftest/0]).
-export_type([xa_air_ra_reg_list/0, xa_air_ra_iset/0, xa_air_ra_int_vec/0, xa_air_ra_reg_idx_map/0, xa_air_ra_int_set/0, xa_air_ra_str_set/0, xa_air_ra_int_map/0, xa_air_ra_int_pair/0, xa_air_ra_span_map/0, xa_air_ra_queue/1, xa_air_ra_cmp/1]).

%% List of physical register names for target register descriptors and ABI pools.
-type xa_air_ra_reg_list() :: list(string()).

%% Canonical sorted ascending deduplicated integer set used by liveness and CFG passes.
-type xa_air_ra_iset() :: list(integer()).

%% Sorted integer position vector used for safepoint, call, and clobber binary searches.
-type xa_air_ra_int_vec() :: list(integer()).

%% Register-name to 0-based index map used by target descriptors.
-type xa_air_ra_reg_idx_map() :: #{string() => integer()}.

%% Integer membership set used by worklists and handler must-spill maps.
-type xa_air_ra_int_set() :: #{integer() => boolean()}.

%% String/register membership set used for physical register tracking.
-type xa_air_ra_str_set() :: #{string() => boolean()}.

%% Integer-to-integer map alias (e.g. block order positions, raw slot sizes).
-type xa_air_ra_int_map() :: #{integer() => integer()}.

%% Pair of fixnum integers (e.g. `[start . end]` live spans and slot tallies).
-type xa_air_ra_int_pair() :: {integer(), integer()}.

%% Map from vreg ID to its `[start . end]` linear live-interval span pair.
-type xa_air_ra_span_map() :: #{integer() => xa_air_ra_int_pair()}.

%% Amortized-O(1) two-list FIFO queue `(cons front back)` parameterized by element type.
-type xa_air_ra_queue(A) :: {list(A), list(A)}.

%% Checked strict-less-than comparator function type for polymorphic sorting.
-type xa_air_ra_cmp(A) :: fun((A, A) -> boolean()).

%% Normalizes a list or vector into a vector for O(1) indexed access in RA passes.
% -spec xa_air_ra_to_vec(any()) -> list().
xa_air_ra_to_vec(Xs) ->
    case (is_tuple(Xs) andalso element(1, Xs) =:= al_vec) of
        true -> Xs;
        false -> xa_air_list_to_vec(Xs)
    end.

%% Structural membership predicate over a list using `equal`.
% -spec xa_air_ra_in_list_p(A, list(A)) -> boolean().
xa_air_ra_in_list_p(X, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (X =:= al_car(Xs)) of
            true -> true;
            false -> xa_air_ra_in_list_p(X, al_cdr(Xs))
        end
    end.

%% Prepends an element to a list only if an `equal` entry is not already present.
% -spec xa_air_ra_add_unique(A, list(A)) -> list(A).
xa_air_ra_add_unique(X, Xs) ->
    case al_truthy(xa_air_ra_in_list_p(X, Xs)) of
        true -> Xs;
        false -> al_cons(X, Xs)
    end.

%% Accumulator loop indexing list elements to their 0-based positions for O(1) class lookup.
% -spec xa_air_ra_map_from_list_loop(list(A), integer(), #{A => integer()}) -> #{A => integer()}.
xa_air_ra_map_from_list_loop(Xs, Idx, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> xa_air_ra_map_from_list_loop(al_cdr(Xs), al_wrap((Idx + 1)), al_put(M, al_car(Xs), Idx))
    end.

%% Builds an element-to-index map from a register or symbol list for fast membership tests.
% -spec xa_air_ra_map_from_list(list(A)) -> #{A => integer()}.
xa_air_ra_map_from_list(Xs) ->
    xa_air_ra_map_from_list_loop(Xs, 0, #{}).

%% Inserts every item of a list into a boolean set map used by worklists and checks.
% -spec xa_air_ra_wl_set_loop(list(A), #{A => boolean()}) -> #{A => boolean()}.
xa_air_ra_wl_set_loop(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> xa_air_ra_wl_set_loop(al_cdr(Xs), al_put(M, al_car(Xs), true))
    end.

%% Rounds a byte size up to the next multiple of the required stack alignment boundary.
% -spec xa_air_ra_align_up(integer(), integer()) -> integer().
xa_air_ra_align_up(N, Align) ->
    case ((Align =< 1) orelse (N =< 0)) of
        true ->
            case (N < 0) of
                true -> 0;
                false -> N
            end;
        false ->
            Rem = al_mod(N, Align),
            case (Rem =:= 0) of
                true -> N;
                false -> al_wrap((N + al_wrap((Align - Rem))))
            end
    end.

%% Fixnum maximum used for extending live-interval endpoints and frame alignment.
% -spec xa_air_ra_max2(integer(), integer()) -> integer().
xa_air_ra_max2(A, B) ->
    case (A >= B) of
        true -> A;
        false -> B
    end.

%% Fixnum minimum used for tracking earliest live-interval start positions.
% -spec xa_air_ra_min2(integer(), integer()) -> integer().
xa_air_ra_min2(A, B) ->
    case (A =< B) of
        true -> A;
        false -> B
    end.

%% Two-list FIFO queue: (cons front back)
%% Returns true when both front and back stacks of the amortized-O(1) FIFO queue are empty.
% -spec xa_air_ra_q_empty_p(xa_air_ra_queue(A)) -> boolean().
xa_air_ra_q_empty_p(Q) ->
    (al_null(al_car(Q)) andalso al_null(al_cdr(Q))).

%% Enqueues an item at the back of the two-list FIFO worklist queue in O(1).
% -spec xa_air_ra_q_push(A, xa_air_ra_queue(A)) -> xa_air_ra_queue(A).
xa_air_ra_q_push(X, Q) ->
    [al_car(Q) | al_cons(X, al_cdr(Q))].

%% Dequeues the head item and returns `(cons item next-queue)`, reversing the back stack when needed.
% -spec xa_air_ra_q_pop(xa_air_ra_queue(A)) -> {A, xa_air_ra_queue(A)}.
xa_air_ra_q_pop(Q) ->
    Front = al_car(Q),
    Back = al_cdr(Q),
    case (not (Front =:= nil orelse Front =:= [])) of
        true -> [al_car(Front) | al_cons(al_cdr(Front), Back)];
        false ->
            Nf = lists:reverse(Back),
            [al_car(Nf) | al_cons(al_cdr(Nf), Front)]
    end.

%% Sorted ascending integer lists (deduplicated)
%% Two-pointer merge loop computing the deduplicated union of two sorted integer sets.
% -spec xa_air_ra_iset_union_loop(xa_air_ra_iset(), xa_air_ra_iset(), xa_air_ra_iset()) -> xa_air_ra_iset().
xa_air_ra_iset_union_loop(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_rev_prepend(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_rev_prepend(Acc, A);
            false -> X = al_car(A),
            Y = al_car(B),
            case (X < Y) of
                true -> xa_air_ra_iset_union_loop(al_cdr(A), B, al_cons(X, Acc));
                false -> case (X > Y) of
                    true -> xa_air_ra_iset_union_loop(A, al_cdr(B), al_cons(Y, Acc));
                    false -> xa_air_ra_iset_union_loop(al_cdr(A), al_cdr(B), al_cons(X, Acc))
                end
            end
        end
    end.

%% Computes the sorted set union of two deduplicated integer lists for dataflow liveness.
% -spec xa_air_ra_iset_union(xa_air_ra_iset(), xa_air_ra_iset()) -> xa_air_ra_iset().
xa_air_ra_iset_union(A, B) ->
    case (A =:= nil orelse A =:= []) of
        true -> B;
        false -> case (B =:= nil orelse B =:= []) of
            true -> A;
            false -> xa_air_ra_iset_union_loop(A, B, nil)
        end
    end.

%% Two-pointer merge loop subtracting sorted integer set `b` from `a`.
% -spec xa_air_ra_iset_diff_loop(xa_air_ra_iset(), xa_air_ra_iset(), xa_air_ra_iset()) -> xa_air_ra_iset().
xa_air_ra_iset_diff_loop(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> lists:reverse(Acc);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_rev_prepend(Acc, A);
            false -> X = al_car(A),
            Y = al_car(B),
            case (X < Y) of
                true -> xa_air_ra_iset_diff_loop(al_cdr(A), B, al_cons(X, Acc));
                false -> case (X > Y) of
                    true -> xa_air_ra_iset_diff_loop(A, al_cdr(B), Acc);
                    false -> xa_air_ra_iset_diff_loop(al_cdr(A), al_cdr(B), Acc)
                end
            end
        end
    end.

%% Computes the sorted set difference `a \ b` used for live-out minus block defs/params.
% -spec xa_air_ra_iset_diff(xa_air_ra_iset(), xa_air_ra_iset()) -> xa_air_ra_iset().
xa_air_ra_iset_diff(A, B) ->
    case (A =:= nil orelse A =:= []) of
        true -> nil;
        false -> case (B =:= nil orelse B =:= []) of
            true -> A;
            false -> xa_air_ra_iset_diff_loop(A, B, nil)
        end
    end.

%% Merge loop of xa-air-ra-iset-union-diff: `x` the remaining set to keep, `a` the remaining set to filter by the
%% sorted set `b`, `out` the reversed result.
% -spec xa_air_ra_iset_ud_loop(xa_air_ra_iset(), xa_air_ra_iset(), xa_air_ra_iset(), xa_air_ra_iset()) -> xa_air_ra_iset().
xa_air_ra_iset_ud_loop(X, A, B, Out) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_rev_prepend(Out, X);
        false ->
            V = al_car(A),
            case ((is_list(B) andalso B =/= []) andalso (al_car(B) < V)) of
                true -> xa_air_ra_iset_ud_loop(X, A, al_cdr(B), Out);
                false -> case ((is_list(B) andalso B =/= []) andalso (al_car(B) =:= V)) of
                    true -> xa_air_ra_iset_ud_loop(X, al_cdr(A), al_cdr(B), Out);
                    false -> case ((is_list(X) andalso X =/= []) andalso (al_car(X) < V)) of
                        true -> xa_air_ra_iset_ud_loop(al_cdr(X), A, B, al_cons(al_car(X), Out));
                        false -> case ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= V)) of
                            true -> xa_air_ra_iset_ud_loop(al_cdr(X), al_cdr(A), B, al_cons(V, Out));
                            false -> xa_air_ra_iset_ud_loop(X, al_cdr(A), B, al_cons(V, Out))
                        end
                    end
                end
            end
    end.

%% Computes `x U (a \ b)` on sorted deduplicated integer sets in one merge pass (the liveness transfer function
%% without the intermediate difference list).
% -spec xa_air_ra_iset_union_diff(xa_air_ra_iset(), xa_air_ra_iset(), xa_air_ra_iset()) -> xa_air_ra_iset().
xa_air_ra_iset_union_diff(X, A, B) ->
    case (A =:= nil orelse A =:= []) of
        true -> X;
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_air_ra_iset_union(X, A);
            false -> case (X =:= nil orelse X =:= []) of
                true -> xa_air_ra_iset_diff(A, B);
                false -> xa_air_ra_iset_ud_loop(X, A, B, nil)
            end
        end
    end.

%% Linear equality check on canonical sorted integer sets for liveness fixpoint detection.
% -spec xa_air_ra_iset_eq_p(xa_air_ra_iset(), xa_air_ra_iset()) -> boolean().
xa_air_ra_iset_eq_p(A, B) ->
    case ((A =:= nil orelse A =:= []) andalso (B =:= nil orelse B =:= [])) of
        true -> true;
        false -> case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
            true -> nil;
            false -> case (al_car(A) =:= al_car(B)) of
                true -> xa_air_ra_iset_eq_p(al_cdr(A), al_cdr(B));
                false -> nil
            end
        end
    end.

%% 60-bit fixnum bitmask helpers (valid for element IDs in 0..59)
%% Computes bitwise `a & ~b` on 60-bit fixnum bitmasks for fast small-CFG liveness.
% -spec xa_air_ra_bm_andnot(integer(), integer()) -> integer().
xa_air_ra_bm_andnot(A, B) ->
    (A bxor (A band B)).

%% Encodes integer IDs into a 60-bit bitmask, returning `-1` if any ID falls outside `0..59`.
% -spec xa_air_ra_bm_from_list_loop(list(), integer()) -> integer().
xa_air_ra_bm_from_list_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            X = al_car(Xs),
            case ((not is_number(X)) orelse (X < 0) orelse (X >= 60)) of
                true -> -1;
                false -> xa_air_ra_bm_from_list_loop(al_cdr(Xs), (Acc bor al_wrap((1 bsl (X band 63)))))
            end
    end.

%% Extracts set bit indices from a bitmask into an ascending integer list, skipping 8 zero bits at a time.
% -spec xa_air_ra_bm_to_list_loop(integer(), integer(), xa_air_ra_iset()) -> xa_air_ra_iset().
xa_air_ra_bm_to_list_loop(M, V, Acc) ->
    case (M =:= 0) of
        true -> lists:reverse(Acc);
        false -> case ((M band 255) =:= 0) of
            true -> xa_air_ra_bm_to_list_loop((M bsr 8), al_wrap((V + 8)), Acc);
            false -> case ((M band 15) =:= 0) of
                true -> xa_air_ra_bm_to_list_loop((M bsr 4), al_wrap((V + 4)), Acc);
                false -> xa_air_ra_bm_to_list_loop(
                    (M bsr 1),
                    al_wrap((V + 1)),
                    case (not ((M band 1) =:= 0)) of
                        true -> al_cons(V, Acc);
                        false -> Acc
                    end
                )
            end
        end
    end.

%% Conses the set bit indices of bitmask `m`, biased by the current bit offset `v`, onto `acc` and returns it
%% unreversed (descending order), for callers that already hold a reversed accumulator.
% -spec xa_air_ra_bm_to_list_rev(integer(), integer(), xa_air_ra_iset()) -> xa_air_ra_iset().
xa_air_ra_bm_to_list_rev(M, V, Acc) ->
    case (M =:= 0) of
        true -> Acc;
        false -> case ((M band 255) =:= 0) of
            true -> xa_air_ra_bm_to_list_rev((M bsr 8), al_wrap((V + 8)), Acc);
            false -> case ((M band 15) =:= 0) of
                true -> xa_air_ra_bm_to_list_rev((M bsr 4), al_wrap((V + 4)), Acc);
                false -> xa_air_ra_bm_to_list_rev(
                    (M bsr 1),
                    al_wrap((V + 1)),
                    case (not ((M band 1) =:= 0)) of
                        true -> al_cons(V, Acc);
                        false -> Acc
                    end
                )
            end
        end
    end.

%% Converts a 60-bit liveness bitmask back into the canonical sorted integer-set list.
% -spec xa_air_ra_bm_to_list(any()) -> xa_air_ra_iset().
xa_air_ra_bm_to_list(M) ->
    case ((M =:= nil orelse M =:= []) orelse (M =:= 0)) of
        true -> nil;
        false -> xa_air_ra_bm_to_list_loop(M, 0, nil)
    end.

%% Tail-recursive bottom-up natural merge sorts (specialized for pair-car and interval-start order)
%% Collects an ascending run of pairs by integer `car` from `xs` after car `prev`, reversed in `acc`;
%% returns `(reversed-run . rest)`.
xa_air_ra_csort_asc(Xs, Prev, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (al_car(al_car(Xs)) < Prev)) of
        true -> al_cons(Acc, Xs);
        false -> xa_air_ra_csort_asc(al_cdr(Xs), al_car(al_car(Xs)), al_cons(al_car(Xs), Acc))
    end.

%% Collects a strictly descending run of pairs by integer `car` (accumulated ascending); returns `(run . rest)`.
xa_air_ra_csort_desc(Xs, Prev, Acc) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso (al_car(al_car(Xs)) < Prev)) of
        true -> xa_air_ra_csort_desc(al_cdr(Xs), al_car(al_car(Xs)), al_cons(al_car(Xs), Acc));
        false -> al_cons(Acc, Xs)
    end.

%% Natural runs of a pair list by integer `car`, each ascending, in order.
xa_air_ra_csort_runs(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_cdr(Xs)) andalso (al_car(al_car(al_cdr(Xs))) < al_car(al_car(Xs)))) of
            true -> R = xa_air_ra_csort_desc(al_cdr(Xs), al_car(al_car(Xs)), [al_car(Xs)]),
            xa_air_ra_csort_runs(al_cdr(R), al_cons(al_car(R), Acc));
            false -> R_1 = xa_air_ra_csort_asc(al_cdr(Xs), al_car(al_car(Xs)), [al_car(Xs)]),
            xa_air_ra_csort_runs(al_cdr(R_1), al_cons(lists:reverse(al_car(R_1)), Acc))
        end
    end.

%% Stable merge of two pair lists ascending by integer `car` (ties keep `a` first).
xa_air_ra_csort_merge(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_rev_prepend(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_rev_prepend(Acc, A);
            false -> case (al_car(al_car(B)) < al_car(al_car(A))) of
                true -> xa_air_ra_csort_merge(A, al_cdr(B), al_cons(al_car(B), Acc));
                false -> xa_air_ra_csort_merge(al_cdr(A), B, al_cons(al_car(A), Acc))
            end
        end
    end.

%% One pairwise merge pass over the runs.
xa_air_ra_csort_pass(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Runs)) of
            true -> lists:reverse(al_cons(al_car(Runs), Acc));
            false -> xa_air_ra_csort_pass(
                al_cdr(al_cdr(Runs)),
                al_cons(xa_air_ra_csort_merge(al_car(Runs), al_car(al_cdr(Runs)), nil), Acc)
            )
        end
    end.

%% Merges the runs until one remains.
xa_air_ra_csort_outer(Runs) ->
    case al_null(al_cdr(Runs)) of
        true -> al_car(Runs);
        false -> xa_air_ra_csort_outer(xa_air_ra_csort_pass(Runs, nil))
    end.

%% Stable natural merge sort of pairs by integer `car`, specialized (no comparator call) for the interval walk's
%% vid-keyed hint events.
xa_air_ra_sort_car(Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> Xs;
        false -> xa_air_ra_csort_outer(xa_air_ra_csort_runs(Xs, nil))
    end.

%% Drops the leading events of `vid`.
xa_air_ra_ev_drop_eq(Evs, Vid) ->
    case ((is_list(Evs) andalso Evs =/= []) andalso (al_car(al_car(Evs)) =:= Vid)) of
        true -> xa_air_ra_ev_drop_eq(al_cdr(Evs), Vid);
        false -> Evs
    end.

%% Value of the first leading event of `vid`, or nil.
xa_air_ra_ev_first(Evs, Vid) ->
    case ((is_list(Evs) andalso Evs =/= []) andalso (al_car(al_car(Evs)) =:= Vid)) of
        true -> al_cdr(al_car(Evs));
        false -> nil
    end.

%% Folds the leading tied-hint events of `vid` in program order: `(vid . src)` (a tied def) sets the hint, `(vid src)`
%% (a pure copy) sets it only while unset.
xa_air_ra_ev_tied(Evs, Vid, Acc) ->
    case ((is_list(Evs) andalso Evs =/= []) andalso (al_car(al_car(Evs)) =:= Vid)) of
        true ->
            X = al_cdr(al_car(Evs)),
            xa_air_ra_ev_tied(
                al_cdr(Evs),
                Vid,
                case (is_list(X) andalso X =/= []) of
                    true ->
                        case (Acc =:= nil orelse Acc =:= []) of
                            true -> al_car(X);
                            false -> Acc
                        end;
                    false -> X
                end
            );
        false -> Acc
    end.

%% Folds the leading partner events of `vid` in program order into a list of distinct partners (newest first).
xa_air_ra_ev_uniq(Evs, Vid, Acc) ->
    case ((is_list(Evs) andalso Evs =/= []) andalso (al_car(al_car(Evs)) =:= Vid)) of
        true -> xa_air_ra_ev_uniq(al_cdr(Evs), Vid, xa_air_ra_add_unique(al_cdr(al_car(Evs)), Acc));
        false -> Acc
    end.

%% Merge intervals by (start, vreg ID), keeping the left run first on exact ties. This is the hot merge
%% path; avoid dispatching a comparator closure for each pair of interval heads.
% local
% -spec xa_air_ra_ivsort_merge(list(), list(), list()) -> list().
xa_air_ra_ivsort_merge(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_rev_prepend(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_rev_prepend(Acc, A);
            false -> Av = al_car(A),
            Bv = al_car(B),
            Ap = al_at(Av, 2),
            Bp = al_at(Bv, 2),
            case ((Bp < Ap) orelse ((Bp =:= Ap) andalso (al_at(Bv, 0) < al_at(Av, 0)))) of
                true -> xa_air_ra_ivsort_merge(A, al_cdr(B), al_cons(Bv, Acc));
                false -> xa_air_ra_ivsort_merge(al_cdr(A), B, al_cons(Av, Acc))
            end
        end
    end.

%% Collects an ascending run of intervals (none ordered before its predecessor by (start, vreg ID), the order of
%% xa-air-ra-cmp-iv-start-lt) from `xs` after `prev`, reversed in `acc`; returns `(reversed-run . rest)`.
% local
% -spec xa_air_ra_ivsort_asc(any(), any(), integer(), any()) -> any().
xa_air_ra_ivsort_asc(Xs, Prev, Sp, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Acc, Xs);
        false ->
            X = al_car(Xs),
            Sx = al_at(X, 2),
            case ((Sx < Sp) orelse ((Sx =:= Sp) andalso (al_at(X, 0) < al_at(Prev, 0)))) of
                true -> al_cons(Acc, Xs);
                false -> xa_air_ra_ivsort_asc(al_cdr(Xs), X, Sx, al_cons(X, Acc))
            end
    end.

%% Collects a strictly descending run of intervals by (start, vreg ID) (accumulated ascending); returns `(run . rest)`.
% local
% -spec xa_air_ra_ivsort_desc(any(), any(), integer(), any()) -> any().
xa_air_ra_ivsort_desc(Xs, Prev, Sp, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Acc, Xs);
        false ->
            X = al_car(Xs),
            Sx = al_at(X, 2),
            case ((Sx < Sp) orelse ((Sx =:= Sp) andalso (al_at(X, 0) < al_at(Prev, 0)))) of
                true -> xa_air_ra_ivsort_desc(al_cdr(Xs), X, Sx, al_cons(X, Acc));
                false -> al_cons(Acc, Xs)
            end
    end.

%% Natural ascending runs of an interval list by (start, vreg ID), in order: xa-air-ra-nat-runs specialized to the
%% interval order so the hot interval sort makes no comparator call per element.
xa_air_ra_ivsort_runs(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            X0 = al_car(Xs),
            Rest = al_cdr(Xs),
            S0 = al_at(X0, 2),
            case ((is_list(Rest) andalso Rest =/= []) andalso
                al_truthy(begin
                    X1 = al_car(Rest),
                    S1 = al_at(X1, 2),
                    ((S1 < S0) orelse ((S1 =:= S0) andalso (al_at(X1, 0) < al_at(X0, 0))))
                end)) of
                true ->
                    R = xa_air_ra_ivsort_desc(Rest, X0, S0, [X0]),
                    xa_air_ra_ivsort_runs(al_cdr(R), al_cons(al_car(R), Acc));
                false ->
                    R_1 = xa_air_ra_ivsort_asc(Rest, X0, S0, [X0]),
                    xa_air_ra_ivsort_runs(al_cdr(R_1), al_cons(lists:reverse(al_car(R_1)), Acc))
            end
    end.

%% Merges adjacent pairs of sorted interval runs for one bottom-up merge-sort level.
% -spec xa_air_ra_msort_pass(list(), list()) -> list().
xa_air_ra_msort_pass(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Runs)) of
            true -> lists:reverse(al_cons(al_car(Runs), Acc));
            false -> A = al_car(Runs),
            Tail = al_cdr(Runs),
            B = al_car(Tail),
            xa_air_ra_msort_pass(al_cdr(Tail), al_cons(xa_air_ra_ivsort_merge(A, B, nil), Acc))
        end
    end.

%% Repeatedly merges interval runs until a single fully sorted list remains.
% -spec xa_air_ra_msort_outer(list()) -> list().
xa_air_ra_msort_outer(Runs) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_car(Runs);
            false -> xa_air_ra_msort_outer(xa_air_ra_msort_pass(Runs, nil))
        end
    end.

%% Stable, tail-recursive bottom-up natural merge sort ordering live intervals by (start, vreg ID).
% -spec xa_air_ra_sort(list(), any()) -> list().
xa_air_ra_sort(Xs, CmpKind) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> Xs;
        false -> xa_air_ra_msort_outer(xa_air_ra_ivsort_runs(Xs, nil))
    end.

%% Collapses adjacent duplicate integers in an already-sorted list.
% -spec xa_air_ra_dedup_sorted_int_loop(xa_air_ra_iset(), integer(), boolean(), xa_air_ra_iset()) -> xa_air_ra_iset().
xa_air_ra_dedup_sorted_int_loop(Xs, Prev, HasPrev, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(Xs),
            case (al_truthy(HasPrev) andalso (X =:= Prev)) of
                true -> xa_air_ra_dedup_sorted_int_loop(al_cdr(Xs), Prev, HasPrev, Acc);
                false -> xa_air_ra_dedup_sorted_int_loop(al_cdr(Xs), X, true, al_cons(X, Acc))
            end
    end.

%% Collects an ascending (non-decreasing) integer run from `xs` after `prev`, reversed in `acc`; returns
%% `(reversed-run . rest)`.
xa_air_ra_isort_asc(Xs, Prev, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (al_car(Xs) < Prev)) of
        true -> al_cons(Acc, Xs);
        false -> xa_air_ra_isort_asc(al_cdr(Xs), al_car(Xs), al_cons(al_car(Xs), Acc))
    end.

%% Collects a strictly descending integer run (accumulated ascending); returns `(run . rest)`.
xa_air_ra_isort_desc(Xs, Prev, Acc) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso (al_car(Xs) < Prev)) of
        true -> xa_air_ra_isort_desc(al_cdr(Xs), al_car(Xs), al_cons(al_car(Xs), Acc));
        false -> al_cons(Acc, Xs)
    end.

%% Natural ascending runs of an integer list, in order.
xa_air_ra_isort_runs(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_cdr(Xs)) andalso (al_car(al_cdr(Xs)) < al_car(Xs))) of
            true -> R = xa_air_ra_isort_desc(al_cdr(Xs), al_car(Xs), [al_car(Xs)]),
            xa_air_ra_isort_runs(al_cdr(R), al_cons(al_car(R), Acc));
            false -> R_1 = xa_air_ra_isort_asc(al_cdr(Xs), al_car(Xs), [al_car(Xs)]),
            xa_air_ra_isort_runs(al_cdr(R_1), al_cons(lists:reverse(al_car(R_1)), Acc))
        end
    end.

%% Merge of two ascending integer lists.
xa_air_ra_isort_merge(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_rev_prepend(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_rev_prepend(Acc, A);
            false -> case (al_car(B) < al_car(A)) of
                true -> xa_air_ra_isort_merge(A, al_cdr(B), al_cons(al_car(B), Acc));
                false -> xa_air_ra_isort_merge(al_cdr(A), B, al_cons(al_car(A), Acc))
            end
        end
    end.

%% One pairwise merge pass over integer runs.
xa_air_ra_isort_pass(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Runs)) of
            true -> lists:reverse(al_cons(al_car(Runs), Acc));
            false -> xa_air_ra_isort_pass(
                al_cdr(al_cdr(Runs)),
                al_cons(xa_air_ra_isort_merge(al_car(Runs), al_car(al_cdr(Runs)), nil), Acc)
            )
        end
    end.

%% Merges integer runs until one remains.
xa_air_ra_isort_outer(Runs) ->
    case al_null(al_cdr(Runs)) of
        true -> al_car(Runs);
        false -> xa_air_ra_isort_outer(xa_air_ra_isort_pass(Runs, nil))
    end.

%% Ascending natural merge sort of an integer list, specialized (no comparator call) for vreg sets.
xa_air_ra_isort(Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> Xs;
        false -> xa_air_ra_isort_outer(xa_air_ra_isort_runs(Xs, nil))
    end.

%% Canonicalizes an arbitrary integer list into a sorted, deduplicated integer set.
% -spec xa_air_ra_iset_from_list(xa_air_ra_iset()) -> xa_air_ra_iset().
xa_air_ra_iset_from_list(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> xa_air_ra_dedup_sorted_int_loop(xa_air_ra_isort(Xs), 0, nil, nil)
    end.

%% Iterative tail-recursive skew min-heap: node = (vec key val left right)
%% Min-heap ordering comparator breaking key ties deterministically on numeric values.
% -spec xa_air_ra_heap_lt(integer(), any(), integer(), any()) -> boolean().
xa_air_ra_heap_lt(K1, V1, K2, V2) ->
    case (K1 =:= K2) of
        true ->
            case (is_number(V1) andalso is_number(V2)) of
                true -> (V1 < V2);
                false -> nil
            end;
        false -> (K1 < K2)
    end.

%% Rebuilds skew-heap nodes along the merge spine while swapping children to preserve amortized balance.
% -spec xa_air_ra_heap_up(any(), list()) -> any().
xa_air_ra_heap_up(Acc, Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            Fr = al_car(Stk),
            xa_air_ra_heap_up(al_vec([al_at(Fr, 0), al_at(Fr, 1), Acc, al_at(Fr, 2)]), al_cdr(Stk))
    end.

%% Iteratively descends the right spines of two skew heaps onto an explicit continuation stack.
% -spec xa_air_ra_heap_down(any(), any(), list()) -> any().
xa_air_ra_heap_down(H1, H2, Stk) ->
    case (H1 =:= nil orelse H1 =:= []) of
        true -> xa_air_ra_heap_up(H2, Stk);
        false -> case (H2 =:= nil orelse H2 =:= []) of
            true -> xa_air_ra_heap_up(H1, Stk);
            false -> case al_truthy(xa_air_ra_heap_lt(al_at(H1, 0), al_at(H1, 1), al_at(H2, 0), al_at(H2, 1))) of
                true -> xa_air_ra_heap_down(
                    al_at(H1, 3),
                    H2,
                    al_cons(al_vec([al_at(H1, 0), al_at(H1, 1), al_at(H1, 2)]), Stk)
                );
                false -> xa_air_ra_heap_down(
                    H1,
                    al_at(H2, 3),
                    al_cons(al_vec([al_at(H2, 0), al_at(H2, 1), al_at(H2, 2)]), Stk)
                )
            end
        end
    end.

%% Merges two skew min-heaps in amortized O(log n) for spill-slot expiration and recycling.
xa_air_ra_heap_merge(H1, H2) ->
    case (H1 =:= nil orelse H1 =:= []) of
        true -> H2;
        false -> case (H2 =:= nil orelse H2 =:= []) of
            true -> H1;
            false -> xa_air_ra_heap_down(H1, H2, nil)
        end
    end.

%% Inserts a `(key, val)` entry into the skew min-heap by merging a singleton node.
% -spec xa_air_ra_heap_push(any(), integer(), any()) -> list().
xa_air_ra_heap_push(H, K, V) ->
    xa_air_ra_heap_merge(H, al_vec([K, V, nil, nil])).

%% Reads the minimum key at the root of a non-empty skew min-heap.
% -spec xa_air_ra_heap_min_key(list()) -> integer().
xa_air_ra_heap_min_key(H) ->
    al_at(H, 0).

%% Reads the payload value associated with the root of a non-empty skew min-heap.
% -spec xa_air_ra_heap_min_val(list()) -> any().
xa_air_ra_heap_min_val(H) ->
    al_at(H, 1).

%% Removes the minimum root node by merging its left and right sub-heaps.
% -spec xa_air_ra_heap_pop(list()) -> any().
xa_air_ra_heap_pop(H) ->
    xa_air_ra_heap_merge(al_at(H, 2), al_at(H, 3)).

%% Binary search on sorted int vector: returns t iff any x in v satisfies lo < x < hi
% -spec xa_air_ra_vec_any_between_loop(xa_air_ra_int_vec(), integer(), integer(), integer(), integer()) -> boolean().
xa_air_ra_vec_any_between_loop(V, Lo, Hi, L, R) ->
    case (L > R) of
        true -> nil;
        false ->
            Mid = (al_wrap((L + R)) bsr 1),
            X = al_at(V, Mid),
            case (X =< Lo) of
                true -> xa_air_ra_vec_any_between_loop(V, Lo, Hi, al_wrap((Mid + 1)), R);
                false -> case (X >= Hi) of
                    true -> xa_air_ra_vec_any_between_loop(V, Lo, Hi, L, al_wrap((Mid - 1)));
                    false -> true
                end
            end
    end.

%% Entry point checking via binary search whether any sorted position lies strictly inside `(lo, hi)`.
%% Used to detect safepoint, call, and register-clobber crossings over a live interval.
% -spec xa_air_ra_vec_any_between_p(any(), integer(), integer()) -> boolean().
xa_air_ra_vec_any_between_p(V, Lo, Hi) ->
    case ((V =:= nil orelse V =:= []) orelse (al_len(V) =:= 0) orelse (al_wrap((Lo + 1)) >= Hi)) of
        true -> nil;
        false -> xa_air_ra_vec_any_between_loop(V, Lo, Hi, 0, al_wrap((al_len(V) - 1)))
    end.

%% Binary search over sorted int vector index range [l, r): index of the first element strictly greater than `x`
%% (`r` when none is).
% -spec xa_air_ra_vec_first_gt(xa_air_ra_int_vec(), integer(), integer(), integer()) -> integer().
xa_air_ra_vec_first_gt(V, X, L, R) ->
    case (L >= R) of
        true -> L;
        false ->
            Mid = (al_wrap((L + R)) bsr 1),
            case (al_at(V, Mid) =< X) of
                true -> xa_air_ra_vec_first_gt(V, X, al_wrap((Mid + 1)), R);
                false -> xa_air_ra_vec_first_gt(V, X, L, Mid)
            end
    end.

%% Membership test on a sorted int vector (nil or empty vectors contain nothing).
% -spec xa_air_ra_vec_has_p(any(), integer()) -> boolean().
xa_air_ra_vec_has_p(V, X) ->
    case ((V =:= nil orelse V =:= []) orelse (al_len(V) =:= 0)) of
        true -> nil;
        false ->
            K = xa_air_ra_vec_first_gt(V, al_wrap((X - 1)), 0, al_len(V)),
            ((K < al_len(V)) andalso (al_at(V, K) =:= X))
    end.

%% Constructs a target register descriptor with pre-indexed class maps and combined unprotected pools, plus the
%% register numbering the linear scan works in (slots 23..27: index -> name vector, name -> index map, caller-saved
%% mask, and the ten candidate pools as index lists with their masks, see xa-air-ra-lx-cand-code).
% -spec xa_air_ra_mk_target(string(), xa_air_ra_reg_list(), xa_air_ra_reg_list(), xa_air_ra_reg_list(), xa_air_ra_reg_list(), xa_air_ra_reg_list(), xa_air_ra_reg_list(), xa_air_ra_reg_list(), integer(), xa_air_ra_reg_list(), xa_air_ra_reg_list()) -> list().
xa_air_ra_mk_target(Name, Root, Rawsave, Scratch, Fp, Fpsave, Pinned, Reserved, StackAlign, Args, Rets) ->
    Names = xa_append_fast(Root, xa_append_fast(Rawsave, xa_append_fast(Scratch, xa_append_fast(Fp, Fpsave)))),
    _Lim = case (xa_list_len(Names) > 60) of
        true -> error(("air-ra: more than 60 allocatable registers on " ++ Name));
        false -> nil
    end,
    IdxM = xa_air_ra_map_from_list(Names),
    Pools = [
        Root,
        xa_append_fast(Scratch, Root),
        Rawsave,
        xa_append_fast(Rawsave, Root),
        xa_append_fast(Scratch, Rawsave),
        xa_append_fast(xa_append_fast(Scratch, Rawsave), Root),
        Fpsave,
        xa_append_fast(Fp, Fpsave),
        Fp,
        xa_append_fast(Root, Scratch)
    ],
    Ipools = xa_air_ra_tgt_idx_pools(Pools, IdxM, nil),
    al_vec([
        'ra-target',
        Name,
        Root,
        Rawsave,
        Scratch,
        Fp,
        Fpsave,
        Pinned,
        Reserved,
        StackAlign,
        Args,
        Rets,
        xa_air_ra_map_from_list(Root),
        xa_air_ra_map_from_list(Rawsave),
        xa_air_ra_map_from_list(Scratch),
        xa_air_ra_map_from_list(Fp),
        xa_air_ra_map_from_list(Fpsave),
        xa_air_ra_map_from_list(Pinned),
        xa_air_ra_map_from_list(Reserved),
        xa_append_fast(Scratch, Root),
        xa_append_fast(Scratch, Rawsave),
        xa_append_fast(Fp, Fpsave),
        xa_append_fast(Scratch, Fp),
        xa_air_list_to_vec(Names),
        IdxM,
        xa_air_ra_tgt_idx_mask(xa_append_fast(Scratch, Fp), IdxM, 0),
        xa_air_list_to_vec(Ipools),
        xa_air_list_to_vec(xa_air_ra_tgt_pool_masks(Ipools, nil))
    ]).

%% Register indices of every name list in `pools`, in order (names outside the numbering are dropped).
xa_air_ra_tgt_idx_pools(Pools, IdxM, Acc) ->
    case (Pools =:= nil orelse Pools =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_ra_tgt_idx_pools(
                al_cdr(Pools),
                IdxM,
                al_cons(xa_air_ra_tgt_idx_list(al_car(Pools), IdxM, nil), Acc)
            )
    end.

%% Register indices of a name list, in order.
xa_air_ra_tgt_idx_list(Regs, IdxM, Acc) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            I = maps:get(al_car(Regs), IdxM, nil),
            xa_air_ra_tgt_idx_list(
                al_cdr(Regs),
                IdxM,
                case (I =:= nil orelse I =:= []) of
                    true -> Acc;
                    false -> al_cons(I, Acc)
                end
            )
    end.

%% Fixnum register mask of a name list.
xa_air_ra_tgt_idx_mask(Regs, IdxM, Acc) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> Acc;
        false ->
            I = maps:get(al_car(Regs), IdxM, nil),
            xa_air_ra_tgt_idx_mask(
                al_cdr(Regs),
                IdxM,
                case (I =:= nil orelse I =:= []) of
                    true -> Acc;
                    false -> (Acc bor al_wrap((1 bsl (I band 63))))
                end
            )
    end.

%% Fixnum masks of index lists.
xa_air_ra_tgt_pool_masks(Ipools, Acc) ->
    case (Ipools =:= nil orelse Ipools =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_ra_tgt_pool_masks(al_cdr(Ipools), al_cons(xa_air_ra_idx_list_mask(al_car(Ipools), 0), Acc))
    end.

%% Fixnum mask of a register index list.
xa_air_ra_idx_list_mask(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_air_ra_idx_list_mask(al_cdr(Xs), (Acc bor al_wrap((1 bsl (al_car(Xs) band 63)))))
    end.

%% Accessor for the target architecture name (e.g. `"x86-64"` or `"aarch64"`).
% -spec xa_air_ra_tgt_name(list()) -> string().
xa_air_ra_tgt_name(Tgt) ->
    al_at(Tgt, 1).

%% Accessor for callee-saved GPRs scanned as GC roots across safepoints.
% -spec xa_air_ra_tgt_root(list()) -> xa_air_ra_reg_list().
xa_air_ra_tgt_root(Tgt) ->
    al_at(Tgt, 2).

%% Accessor for callee-saved GPRs reserved for raw non-GC integers across calls/safepoints.
% -spec xa_air_ra_tgt_rawsave(list()) -> xa_air_ra_reg_list().
xa_air_ra_tgt_rawsave(Tgt) ->
    al_at(Tgt, 3).

%% Accessor for caller-saved GPRs clobbered across calls and safepoints.
% -spec xa_air_ra_tgt_scratch(list()) -> xa_air_ra_reg_list().
xa_air_ra_tgt_scratch(Tgt) ->
    al_at(Tgt, 4).

%% Accessor for caller-saved FP/SIMD registers clobbered across calls and safepoints.
% -spec xa_air_ra_tgt_fp(list()) -> xa_air_ra_reg_list().
xa_air_ra_tgt_fp(Tgt) ->
    al_at(Tgt, 5).

%% Accessor for callee-saved FP registers preserved across calls and safepoints.
% -spec xa_air_ra_tgt_fpsave(list()) -> xa_air_ra_reg_list().
xa_air_ra_tgt_fpsave(Tgt) ->
    al_at(Tgt, 6).

%% Accessor for dedicated scratch registers reserved for parallel-copy cycle breaking and fixups.
% -spec xa_air_ra_tgt_reserved(list()) -> xa_air_ra_reg_list().
xa_air_ra_tgt_reserved(Tgt) ->
    al_at(Tgt, 8).

%% Accessor for the target's minimum stack frame alignment in bytes (8 on x86-64, 16 on AArch64).
% -spec xa_air_ra_tgt_stack_align(list()) -> integer().
xa_air_ra_tgt_stack_align(Tgt) ->
    al_at(Tgt, 9).

%% Accessor for the ordered integer ABI argument registers used when lowering call uses.
% -spec xa_air_ra_tgt_args(list()) -> xa_air_ra_reg_list().
xa_air_ra_tgt_args(Tgt) ->
    al_at(Tgt, 10).

%% Accessor for the ordered integer ABI return registers used when lowering call/ret defs.
% -spec xa_air_ra_tgt_rets(list()) -> xa_air_ra_reg_list().
xa_air_ra_tgt_rets(Tgt) ->
    al_at(Tgt, 11).

%% Accessor for the pre-concatenated `scratch + fp` caller-saved register clobber list.
% -spec xa_air_ra_tgt_all_caller(list()) -> xa_air_ra_reg_list().
xa_air_ra_tgt_all_caller(Tgt) ->
    al_at(Tgt, 22).

%% Accessor for the allocatable register names by linear-scan register index (root, rawsave, scratch, fp, fpsave).
% -spec xa_air_ra_tgt_reg_names(list()) -> list().
xa_air_ra_tgt_reg_names(Tgt) ->
    al_at(Tgt, 23).

%% Accessor for the register name -> linear-scan index map.
% -spec xa_air_ra_tgt_reg_idx_map(list()) -> any().
xa_air_ra_tgt_reg_idx_map(Tgt) ->
    al_at(Tgt, 24).

%% Accessor for the fixnum mask of the caller-saved registers (scratch and fp) a call or default safepoint clobbers.
% -spec xa_air_ra_tgt_caller_mask(list()) -> integer().
xa_air_ra_tgt_caller_mask(Tgt) ->
    al_at(Tgt, 25).

%% Accessor for the ten candidate pools as register index lists (see xa-air-ra-lx-cand-code for the numbering).
% -spec xa_air_ra_tgt_idx_pools_vec(list()) -> list().
xa_air_ra_tgt_idx_pools_vec(Tgt) ->
    al_at(Tgt, 26).

%% Accessor for the fixnum masks of the ten candidate pools.
% -spec xa_air_ra_tgt_pool_mask_vec(list()) -> list().
xa_air_ra_tgt_pool_mask_vec(Tgt) ->
    al_at(Tgt, 27).

%% O(1) predicate testing whether a physical register belongs to the target's GC root class.
% -spec xa_air_ra_tgt_is_root_p(list(), any()) -> boolean().
xa_air_ra_tgt_is_root_p(Tgt, R) ->
    maps:is_key(R, al_at(Tgt, 12)).

%% O(1) predicate testing whether a physical register belongs to the callee-saved raw GPR class.
% -spec xa_air_ra_tgt_is_rawsave_p(list(), any()) -> boolean().
xa_air_ra_tgt_is_rawsave_p(Tgt, R) ->
    maps:is_key(R, al_at(Tgt, 13)).

%% O(1) predicate testing whether a physical register belongs to the caller-saved GPR class.
% -spec xa_air_ra_tgt_is_scratch_p(list(), any()) -> boolean().
xa_air_ra_tgt_is_scratch_p(Tgt, R) ->
    maps:is_key(R, al_at(Tgt, 14)).

%% O(1) predicate testing whether a physical register belongs to the caller-saved FP/SIMD class.
% -spec xa_air_ra_tgt_is_fp_p(list(), any()) -> boolean().
xa_air_ra_tgt_is_fp_p(Tgt, R) ->
    maps:is_key(R, al_at(Tgt, 15)).

%% O(1) predicate testing whether a physical register belongs to the callee-saved FP class.
% -spec xa_air_ra_tgt_is_fpsave_p(list(), any()) -> boolean().
xa_air_ra_tgt_is_fpsave_p(Tgt, R) ->
    maps:is_key(R, al_at(Tgt, 16)).

%% O(1) predicate testing whether a physical register is runtime-pinned and forbidden to RA.
% -spec xa_air_ra_tgt_is_pinned_p(list(), any()) -> boolean().
xa_air_ra_tgt_is_pinned_p(Tgt, R) ->
    maps:is_key(R, al_at(Tgt, 17)).

%% O(1) predicate testing whether a physical register is reserved for lowering temporaries.
% -spec xa_air_ra_tgt_is_reserved_p(list(), any()) -> boolean().
xa_air_ra_tgt_is_reserved_p(Tgt, R) ->
    maps:is_key(R, al_at(Tgt, 18)).

%% Classifies a physical register name into its target register class symbol for legality checks.
% -spec xa_air_ra_tgt_reg_class(list(), any()) -> atom().
xa_air_ra_tgt_reg_class(Tgt, R) ->
    case al_truthy(xa_air_ra_tgt_is_root_p(Tgt, R)) of
        true -> root;
        false -> case al_truthy(xa_air_ra_tgt_is_rawsave_p(Tgt, R)) of
            true -> rawsave;
            false -> case al_truthy(xa_air_ra_tgt_is_scratch_p(Tgt, R)) of
                true -> scratch;
                false -> case al_truthy(xa_air_ra_tgt_is_fp_p(Tgt, R)) of
                    true -> fp;
                    false -> case al_truthy(xa_air_ra_tgt_is_fpsave_p(Tgt, R)) of
                        true -> fpsave;
                        false -> case al_truthy(xa_air_ra_tgt_is_pinned_p(Tgt, R)) of
                            true -> pinned;
                            false -> case al_truthy(xa_air_ra_tgt_is_reserved_p(Tgt, R)) of
                                true -> reserved;
                                false -> unknown
                            end
                        end
                    end
                end
            end
        end
    end.

%% Shared x86-64 target descriptor builder parameterized by root, volatile-FP, pinned and reserved register sets.
% local
xa_air_ra_mk_target_x64(Roots, Fps, Pinned, Reserved) ->
    xa_air_ra_mk_target(
        "x86-64",
        Roots,
        nil,
        ["rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10"],
        Fps,
        nil,
        Pinned,
        Reserved,
        8,
        ["rdi", "rsi", "rdx", "rcx", "r8", "r9"],
        ["rax", "rdx", "rcx", "r8"]
    ).

%% Defines the x86-64 target register descriptor (root `rbx/r14/r15`, pinned `r12/r13/rbp/rsp`, reserved `r11` and
%% the scalar FP scratch `xmm15`, which every SysV caller-saved lowering temporary may clobber without a save).
xa_air_ra_target_x64() ->
    xa_air_ra_mk_target_x64(
        ["rbx", "r14", "r15"],
        [
            "xmm0",
            "xmm1",
            "xmm2",
            "xmm3",
            "xmm4",
            "xmm5",
            "xmm6",
            "xmm7",
            "xmm8",
            "xmm9",
            "xmm10",
            "xmm11",
            "xmm12",
            "xmm13",
            "xmm14"
        ],
        ["r12", "r13", "rbp", "rsp"],
        ["r11", "xmm15"]
    ).

%% Defines the x86-64 r15-pinned-TC descriptor (x86-64 Android: root `rbx/r14`, pinned `r12/r13/r15/rbp/rsp`, reserved
%% `r11` and the FP scratch `xmm15`).
xa_air_ra_target_x64_r15() ->
    xa_air_ra_mk_target_x64(
        ["rbx", "r14"],
        [
            "xmm0",
            "xmm1",
            "xmm2",
            "xmm3",
            "xmm4",
            "xmm5",
            "xmm6",
            "xmm7",
            "xmm8",
            "xmm9",
            "xmm10",
            "xmm11",
            "xmm12",
            "xmm13",
            "xmm14"
        ],
        ["r12", "r13", "r15", "rbp", "rsp"],
        ["r11", "xmm15"]
    ).

%% Defines the Windows x64 descriptor (root `rbx/r14`, pinned `r12/r13/r15/rbp/rsp`, volatile FP `xmm0..xmm5` only;
%% `xmm15` is callee-saved there, so lowering temporaries keep saving it).
xa_air_ra_target_win64() ->
    xa_air_ra_mk_target_x64(
        ["rbx", "r14"],
        ["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"],
        ["r12", "r13", "r15", "rbp", "rsp"],
        ["r11"]
    ).

%% Defines the x86-64 no-heap-regs descriptor unlocking `r12`/`r13` as callee-saved GPRs (`rbx/r14/r15/r12/r13`;
%% reserved `r11` and the FP scratch `xmm15`, as in `xa-air-ra-target-x64`).
xa_air_ra_target_x64_nhr() ->
    xa_air_ra_mk_target_x64(
        ["rbx", "r14", "r15", "r12", "r13"],
        [
            "xmm0",
            "xmm1",
            "xmm2",
            "xmm3",
            "xmm4",
            "xmm5",
            "xmm6",
            "xmm7",
            "xmm8",
            "xmm9",
            "xmm10",
            "xmm11",
            "xmm12",
            "xmm13",
            "xmm14"
        ],
        ["rbp", "rsp"],
        ["r11", "xmm15"]
    ).

%% Defines the x86-64 r15-pinned-TC no-heap-regs descriptor (`rbx/r14/r12/r13`, pinned `r15/rbp/rsp`, reserved `r11`
%% and the FP scratch `xmm15`).
xa_air_ra_target_x64_r15_nhr() ->
    xa_air_ra_mk_target_x64(
        ["rbx", "r14", "r12", "r13"],
        [
            "xmm0",
            "xmm1",
            "xmm2",
            "xmm3",
            "xmm4",
            "xmm5",
            "xmm6",
            "xmm7",
            "xmm8",
            "xmm9",
            "xmm10",
            "xmm11",
            "xmm12",
            "xmm13",
            "xmm14"
        ],
        ["r15", "rbp", "rsp"],
        ["r11", "xmm15"]
    ).

%% Defines the Windows x64 no-heap-regs descriptor (`rbx/r14/r12/r13`, pinned `r15/rbp/rsp`, volatile FP `xmm0..xmm5`;
%% `xmm15` stays callee-saved, as in `xa-air-ra-target-win64`).
xa_air_ra_target_win64_nhr() ->
    xa_air_ra_mk_target_x64(
        ["rbx", "r14", "r12", "r13"],
        ["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"],
        ["r15", "rbp", "rsp"],
        ["r11"]
    ).

%% Map an x86-64 RA target descriptor to its matching no-heap-regs twin (unlocking `r12`/`r13`), or unchanged if already unlocked/non-x64.
xa_air_ra_target_x64_for_nhr(Tgt) ->
    case ((Tgt =:= nil orelse Tgt =:= []) orelse (not (xa_air_ra_tgt_name(Tgt) =:= "x86-64"))) of
        true -> Tgt;
        false -> case ((not al_truthy(xa_air_ra_tgt_is_pinned_p(Tgt, "r12"))) andalso
            (not al_truthy(xa_air_ra_tgt_is_pinned_p(Tgt, "r13")))) of
            true -> Tgt;
            false -> case (xa_list_len(xa_air_ra_tgt_fp(Tgt)) =< 6) of
                true -> xa_air_ra_target_win64_nhr();
                false -> case al_truthy(xa_air_ra_tgt_is_pinned_p(Tgt, "r15")) of
                    true -> xa_air_ra_target_x64_r15_nhr();
                    false -> xa_air_ra_target_x64_nhr()
                end
            end
        end
    end.

%% Select the appropriate x86-64 RA target descriptor for a canonical target descriptor (or nil for default Linux).
xa_air_ra_target_for_x64_td(Td) ->
    case ((not (Td =:= nil orelse Td =:= [])) andalso al_truthy(xa_tgt_win64_abi_p(Td))) of
        true -> xa_air_ra_target_win64();
        false -> case ((not (Td =:= nil orelse Td =:= [])) andalso al_truthy(xa_tgt_tc_r15_p(Td))) of
            true -> xa_air_ra_target_x64_r15();
            false -> xa_air_ra_target_x64()
        end
    end.

%% Defines the AArch64 target register descriptor (root `x19..x22`, rawsave `x23..x25`, fpsave `d8..d15`, reserved `x16/x17`).
xa_air_ra_target_a64() ->
    xa_air_ra_mk_target(
        "aarch64",
        ["x19", "x20", "x21", "x22"],
        ["x23", "x24", "x25"],
        [
            "x0",
            "x1",
            "x2",
            "x3",
            "x4",
            "x5",
            "x6",
            "x7",
            "x8",
            "x9",
            "x10",
            "x11",
            "x12",
            "x13",
            "x14",
            "x15"
        ],
        [
            "d0",
            "d1",
            "d2",
            "d3",
            "d4",
            "d5",
            "d6",
            "d7",
            "d16",
            "d17",
            "d18",
            "d19",
            "d20",
            "d21",
            "d22",
            "d23",
            "d24",
            "d25",
            "d26",
            "d27",
            "d28",
            "d29"
        ],
        ["d8", "d9", "d10", "d11", "d12", "d13", "d14", "d15"],
        ["x26", "x27", "x28", "x29", "x30", "sp", "x18"],
        ["x16", "x17"],
        16,
        ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"],
        ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"]
    ).

%% vreg: (vec vid name rep-type)
%% Constructs a virtual register record after normalizing its AIR representation type.
xa_air_ra_mk_vreg(Vid, Name, RepType) ->
    al_vec([Vid, Name, xa_air_ra_norm_rep(RepType)]).

%% Accessor for the dense integer virtual register ID.
xa_air_ra_vreg_id(V) ->
    al_at(V, 0).

%% Accessor for the source AIR variable name associated with a vreg.
xa_air_ra_vreg_name(V) ->
    al_at(V, 1).

%% Accessor for the normalized representation string (`"val"`, `"i64"`, `"f64"`, `"ptr"`, `"b1"`, `"simd"`).
xa_air_ra_vreg_rep(V) ->
    al_at(V, 2).

%% use / def operands
%% Constructs an instruction use operand pairing a vreg ID with its register constraint.
xa_air_ra_mk_use(Vid, Constraint) ->
    al_vec([use, Vid, Constraint]).

%% Constructs an instruction def operand pairing a vreg ID with its register/tied/early constraint.
xa_air_ra_mk_def(Vid, Constraint) ->
    al_vec([def, Vid, Constraint]).

%% minst: (vec op uses defs clobbers flags)
%% flags bitmask: 1=safepoint, 2=call, 4=flag-def, 8=flag-use,
%%                16=arena-enter, 32=arena-exit, 64=catch-enter, 128=catch-exit
xa_air_ra_mk_minst(Op, Uses, Defs, Clobbers, Flags) ->
    al_vec([Op, Uses, Defs, Clobbers, Flags]).

%% Accessor for the list of physical registers explicitly clobbered by a MIR instruction.
xa_air_ra_minst_clobbers(Mi) ->
    al_at(Mi, 3).

%% Accessor for the MIR instruction's effect/control bitmask (safepoint, call, flags, arena, catch).
xa_air_ra_minst_flags(Mi) ->
    al_at(Mi, 4).

%% mblk: (vec bid name cold-p params minsts succs edge-copies handler-p)
%% Constructs a standard (non-handler) MIR basic block with its instructions stored as a vector.
xa_air_ra_mk_mblk(Bid, Name, ColdP, Params, Minsts, Succs, EdgeCopies) ->
    al_vec([Bid, Name, ColdP, Params, xa_air_ra_to_vec(Minsts), Succs, EdgeCopies, nil]).

%% Constructs a MIR basic block with an explicit catch-handler flag for must-spill enforcement.
xa_air_ra_mk_mblk_h(Bid, Name, ColdP, HandlerP, Params, Minsts, Succs, EdgeCopies) ->
    al_vec([
        Bid,
        Name,
        ColdP,
        Params,
        xa_air_ra_to_vec(Minsts),
        Succs,
        EdgeCopies,
        (not (HandlerP =:= nil orelse HandlerP =:= []))
    ]).

%% Constructs a MIR basic block with an explicit catch-handler flag and optional `h.catch.enter` target list
%% `((inst-idx . handler-bid) ...)` so arena-CFG analysis snapshots each handler's entry stack at `h.catch.enter`.
%% Every successor of a block built here is a normal successor; one with abnormal catch edges uses
%% xa-air-ra-mk-mblk-hca.
xa_air_ra_mk_mblk_hc(Bid, Name, ColdP, HandlerP, Params, Minsts, Succs, EdgeCopies, CatchEnters) ->
    case (is_list(CatchEnters) andalso CatchEnters =/= []) of
        true ->
            al_vec([
                Bid,
                Name,
                ColdP,
                Params,
                xa_air_ra_to_vec(Minsts),
                Succs,
                EdgeCopies,
                (not (HandlerP =:= nil orelse HandlerP =:= [])),
                CatchEnters
            ]);
        false ->
            al_vec([
                Bid,
                Name,
                ColdP,
                Params,
                xa_air_ra_to_vec(Minsts),
                Succs,
                EdgeCopies,
                (not (HandlerP =:= nil orelse HandlerP =:= []))
            ])
    end.

%% Constructs a MIR basic block whose normal successors `norm-succs` (ascending, a subset of `succs`) are given
%% explicitly, for hand-built fixtures: `succs` minus `norm-succs` are abnormal catch edges, and slot 9 keeps the
%% normal successors only when some successor is reached solely by such an edge.
xa_air_ra_mk_mblk_hn(Bid, Name, ColdP, HandlerP, Params, Minsts, Succs, NormSuccs, EdgeCopies, CatchEnters) ->
    case (not ((NormSuccs =:= Succs) orelse al_truthy(xa_air_ra_iset_eq_p(NormSuccs, Succs)))) of
        true -> xa_air_ra_mk_mblk_hca(
            Bid,
            Name,
            ColdP,
            HandlerP,
            Params,
            Minsts,
            Succs,
            EdgeCopies,
            CatchEnters,
            NormSuccs
        );
        false -> xa_air_ra_mk_mblk_hc(Bid, Name, ColdP, HandlerP, Params, Minsts, Succs, EdgeCopies, CatchEnters)
    end.

%% Constructs a MIR basic block carrying both `catch-enters` and the exact normal successor list `norm-succs`
%% (excluding abnormal catch-unwind edges) whenever abnormal edges are present on the block.
xa_air_ra_mk_mblk_hca(Bid, Name, ColdP, HandlerP, Params, Minsts, Succs, EdgeCopies, CatchEnters, NormSuccs) ->
    al_vec([
        Bid,
        Name,
        ColdP,
        Params,
        xa_air_ra_to_vec(Minsts),
        Succs,
        EdgeCopies,
        (not (HandlerP =:= nil orelse HandlerP =:= [])),
        CatchEnters,
        NormSuccs
    ]).

%% Accessor for the symbolic/string block label name.
xa_air_ra_mblk_name(B) ->
    al_at(B, 1).

%% Accessor for the block's SSA parameter vreg IDs.
xa_air_ra_mblk_params(B) ->
    al_at(B, 3).

%% Accessor for the block's vector of MIR instructions (including its lowered terminator).
xa_air_ra_mblk_minsts(B) ->
    al_at(B, 4).

%% Returns the ascending `((inst-idx . handler-bid) ...)` list of `h.catch.enter` targets in `b`, or nil.
xa_air_ra_mblk_catch_enters(B) ->
    case (al_len(B) > 8) of
        true -> al_at(B, 8);
        false -> nil
    end.

%% Returns true when the block carries an explicit normal-successor list (slot 9) separate from abnormal catch edges.
xa_air_ra_mblk_has_norm_succs_p(B) ->
    (al_len(B) > 9).

%% Returns the block's normal CFG successor IDs (excluding abnormal catch-unwind edges when slot 9 is populated).
xa_air_ra_mblk_norm_succs(B) ->
    case (al_len(B) > 9) of
        true -> al_at(B, 9);
        false -> al_at(B, 5)
    end.

%% mfn: (vec 'ra-mfn name vregs blks has-safepoint has-catch attrs)
%% Constructs a MIR function record with vreg and block vectors plus safepoint/catch summary flags.
xa_air_ra_mk_mfn(Name, Vregs, Blks, HasSafepoint, HasCatch, Attrs) ->
    al_vec([
        'ra-mfn',
        Name,
        xa_air_ra_to_vec(Vregs),
        xa_air_ra_to_vec(Blks),
        HasSafepoint,
        HasCatch,
        Attrs
    ]).

%% Accessor for the MIR function's vreg descriptor vector.
xa_air_ra_mfn_vregs(F) ->
    al_at(F, 2).

%% Accessor for the MIR function's MIR basic block vector.
xa_air_ra_mfn_blks(F) ->
    al_at(F, 3).

%% Accessor for whether the function contains any safepoint (forcing a GC-counted frame).
xa_air_ra_mfn_has_safepoint(F) ->
    al_at(F, 4).

%% Canonicalizes AIR value types (including narrow ints, f32/f64, and vector forms) to allocator rep strings.
%% Already-canonical lowercase spellings (the common case) return without allocating a downcased copy.
xa_air_ra_norm_rep(Ty) ->
    case is_list(Ty) of
        true -> case (Ty =:= "val") of
            true -> "val";
            false -> case (Ty =:= "i64") of
                true -> "i64";
                false -> case (Ty =:= "ptr") of
                    true -> "ptr";
                    false -> case (Ty =:= "f64") of
                        true -> "f64";
                        false -> case (Ty =:= "b1") of
                            true -> "b1";
                            false -> xa_air_ra_norm_rep_slow(Ty)
                        end
                    end
                end
            end
        end;
        false -> case is_atom(Ty) of
            true -> xa_air_ra_norm_rep(string:lowercase(al_str(Ty)));
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso ((al_car(Ty) =:= vec) orelse (al_car(Ty) =:= v))) of
                true -> "simd";
                false -> "val"
            end
        end
    end.

%% Case-insensitive fallback of `xa-air-ra-norm-rep` for string types outside the canonical fast path.
xa_air_ra_norm_rep_slow(Ty) ->
    S = string:lowercase(Ty),
    case (S =:= "val") of
        true -> "val";
        false -> case ((S =:= "i64") orelse (S =:= "i32") orelse (S =:= "i16") orelse (S =:= "i8")) of
            true -> "i64";
            false -> case ((S =:= "f64") orelse (S =:= "f32")) of
                true -> "f64";
                false -> case (S =:= "ptr") of
                    true -> "ptr";
                    false -> case (S =:= "b1") of
                        true -> "b1";
                        false -> case (S =:= "simd") of
                            true -> "simd";
                            false -> "val"
                        end
                    end
                end
            end
        end
    end.

%% Maps a normalized rep string into the allocator's four register/spill classes: `val`, `fp`, `simd`, or `raw-int`.
xa_air_ra_rep_kind(Rep) ->
    Nr = xa_air_ra_norm_rep(Rep),
    case (Nr =:= "val") of
        true -> val;
        false -> case (Nr =:= "f64") of
            true -> fp;
            false -> case (Nr =:= "simd") of
                true -> simd;
                false -> 'raw-int'
            end
        end
    end.

%% Vreg id of AIR variable `nm` in a name table: a name -> id map, or a function value table whose `(vid ty ...)` entries
%% carry the bridge ids (see `xa-air-ra-bridge-vregs-v`); nil when absent.
xa_air_ra_vmap_get(Vmap, Nm) ->
    V = maps:get(Nm, Vmap, nil),
    case (is_list(V) andalso V =/= []) of
        true -> al_car(V);
        false -> V
    end.

%% Representation of vreg `vid` in a rep table: a vector indexed by vreg id, or a vid -> rep map; nil when absent.
xa_air_ra_vrep_get(Vrep, Vid) ->
    case (is_tuple(Vrep) andalso element(1, Vrep) =:= al_vec) of
        true ->
            case (is_number(Vid) andalso (Vid >= 0) andalso (Vid < al_len(Vrep))) of
                true -> al_at(Vrep, Vid);
                false -> nil
            end;
        false -> maps:get(Vid, Vrep, nil)
    end.

%% Bridge vregs for the ordered variables `vars` with no map insert per variable: `(list vmap vrep vregs)` with the same
%% ids as `xa-air-ra-bridge-vregs-loop`, where vrep is the rep vector indexed by vreg id and vmap is `valtbl` itself
%% when its entries already carry every variable's position as their id (a freshly rebuilt table holding exactly the
%% variables), else a name -> id map. Read both through `xa-air-ra-vmap-get` and `xa-air-ra-vrep-get`.
xa_air_ra_bridge_vregs_v(Vars, Valtbl) ->
    R = xa_air_ra_bridge_vregs_scan(Vars, Valtbl, 0, true, nil, nil),
    [
        case (al_truthy(al_at(R, 0)) andalso
            (not (Valtbl =:= nil orelse Valtbl =:= [])) andalso
            (al_len(Valtbl) =:= al_at(R, 1))) of
            true -> Valtbl;
            false -> xa_air_ra_bridge_vmap_loop(Vars, 0, #{})
        end,
        xa_air_list_to_vec(lists:reverse(al_at(R, 2))),
        xa_air_list_to_vec(lists:reverse(al_at(R, 3)))
    ].

%% One pass of `xa-air-ra-bridge-vregs-v`: `(vec ok n reps-rev vregs-rev)`, `ok` while each variable's value-table
%% entry holds its own position as the id.
xa_air_ra_bridge_vregs_scan(Vars, Valtbl, Vid, Ok, Reps, Acc) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> al_vec([Ok, Vid, Reps, Acc]);
        false ->
            Nm = al_car(Vars),
            Ent = case (Valtbl =:= nil orelse Valtbl =:= []) of
                true -> nil;
                false -> maps:get(Nm, Valtbl, nil)
            end,
            Ty = al_nth(1, Ent),
            Rep = xa_air_ra_norm_rep(
                case (Ty =:= nil orelse Ty =:= []) of
                    true -> "val";
                    false -> Ty
                end
            ),
            xa_air_ra_bridge_vregs_scan(
                al_cdr(Vars),
                Valtbl,
                al_wrap((Vid + 1)),
                case al_truthy(Ok) of
                    true ->
                        ((is_list(Ent) andalso Ent =/= []) andalso (al_car(Ent) =:= Vid));
                    false -> nil
                end,
                al_cons(Rep, Reps),
                al_cons(al_vec([Vid, Nm, Rep]), Acc)
            )
    end.

%% Name -> vreg id map of the ordered variables `vars` (a later duplicate name keeps the later id).
% !unique: Vmap: !map, -> !map
% -spec xa_air_ra_bridge_vmap_loop(any(), any(), map()) -> map().
xa_air_ra_bridge_vmap_loop(Vars, Vid, Vmap) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> Vmap;
        false -> xa_air_ra_bridge_vmap_loop(al_cdr(Vars), al_wrap((Vid + 1)), al_put(Vmap, al_car(Vars), Vid))
    end.

%% AIR -> Mock-MIR Bridge (xa-air-ra-from-air-fn)
%% Assigns dense sequential vreg IDs to ordered AIR variables and builds name-to-vid and vid-to-rep maps.
xa_air_ra_bridge_vregs_loop(Vars, Valtbl, Vid, Vmap, VrepM, Acc) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> [Vmap, VrepM, xa_air_list_to_vec(lists:reverse(Acc))];
        false ->
            Nm = al_car(Vars),
            Ty = al_nth(1, case (Valtbl =:= nil orelse Valtbl =:= []) of
    true -> nil;
    false -> maps:get(Nm, Valtbl, nil)
end),
            Rep = xa_air_ra_norm_rep(
                case (Ty =:= nil orelse Ty =:= []) of
                    true -> "val";
                    false -> Ty
                end
            ),
            xa_air_ra_bridge_vregs_loop(
                al_cdr(Vars),
                Valtbl,
                al_wrap((Vid + 1)),
                al_put(Vmap, Nm, Vid),
                al_put(VrepM, Vid, Rep),
                al_cons(al_vec([Vid, Nm, Rep]), Acc)
            )
    end.

%% Maps every AIR block label name to its dense integer block ID.
% !unique: Bmap: !map, -> !map
% -spec xa_air_ra_bridge_blk_map_loop(any(), any(), any(), map()) -> map().
xa_air_ra_bridge_blk_map_loop(Blocks, I, N, Bmap) ->
    case (I >= N) of
        true -> Bmap;
        false ->
            Blk = xa_air_v_blk_at(Blocks, I),
            Bname = xa_air_blk_name(Blk),
            xa_air_ra_bridge_blk_map_loop(Blocks, al_wrap((I + 1)), N, al_put(Bmap, Bname, I))
    end.

%% Resolves an AIR block's formal parameter names to their assigned MIR vreg IDs.
xa_air_ra_bridge_param_vids(Params, Vmap, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nm = xa_air_v_param_name(al_car(Params)),
            Vid = xa_air_ra_vmap_get(Vmap, Nm),
            xa_air_ra_bridge_param_vids(
                al_cdr(Params),
                Vmap,
                case (Vid =:= nil orelse Vid =:= []) of
                    true -> Acc;
                    false -> al_cons(Vid, Acc)
                end
            )
    end.

%% Builds a block-indexed vector of formal parameter vreg ID lists for edge-copy construction.
xa_air_ra_bridge_blk_param_vids_loop(Blocks, I, N, Vmap, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = xa_air_v_blk_at(Blocks, I),
            xa_air_ra_bridge_blk_param_vids_loop(
                Blocks,
                al_wrap((I + 1)),
                N,
                Vmap,
                al_cons(xa_air_ra_bridge_param_vids(xa_air_blk_params(Blk), Vmap, nil), Acc)
            )
    end.

%% Classifies high-level AIR heap/runtime ops that may trigger GC and therefore act as safepoints.
xa_air_ra_bridge_is_h_gc_op_p(Opstr) ->
    ((Opstr =:= "h.cons") orelse
        (Opstr =:= "h.vec.new") orelse
        (Opstr =:= "h.vec.set") orelse
        (Opstr =:= "h.vec.set.reuse") orelse
        (Opstr =:= "h.map.put") orelse
        (Opstr =:= "h.map.put.reuse") orelse
        (Opstr =:= "h.rev.reuse") orelse
        (Opstr =:= "h.str.cat") orelse
        (Opstr =:= "h.struct.new") orelse
        (Opstr =:= "h.clo.new") orelse
        (Opstr =:= "h.f64.box") orelse
        (Opstr =:= "h.add") orelse
        (Opstr =:= "h.sub") orelse
        (Opstr =:= "h.mul") orelse
        (Opstr =:= "h.div") orelse
        (Opstr =:= "h.mod") orelse
        (Opstr =:= "h.equal") orelse
        (Opstr =:= "l.alloc") orelse
        (Opstr =:= "l.alloc.fill") orelse
        (Opstr =:= "h.car") orelse
        (Opstr =:= "h.cdr") orelse
        (Opstr =:= "h.vec.ref") orelse
        (Opstr =:= "h.map.get") orelse
        (Opstr =:= "h.catch.exit")).

%% Classifies AIR comparison and overflow-arithmetic ops that define hardware condition flags.
xa_air_ra_bridge_is_flag_def_op_p(Opstr) ->
    ((Opstr =:= "l.add.ovf") orelse
        (Opstr =:= "l.sub.ovf") orelse
        (Opstr =:= "l.mul.ovf") orelse
        (Opstr =:= "l.add.c") orelse
        (Opstr =:= "l.sub.c") orelse
        (Opstr =:= "l.eq") orelse
        (Opstr =:= "l.ne") orelse
        (Opstr =:= "l.lt") orelse
        (Opstr =:= "l.le") orelse
        (Opstr =:= "l.gt") orelse
        (Opstr =:= "l.ge") orelse
        (Opstr =:= "l.ult") orelse
        (Opstr =:= "l.ule") orelse
        (Opstr =:= "l.ugt") orelse
        (Opstr =:= "l.uge") orelse
        (Opstr =:= "l.fcmp") orelse
        (Opstr =:= "h.is") orelse
        (Opstr =:= "h.null?") orelse
        (Opstr =:= "h.lt") orelse
        (Opstr =:= "h.le") orelse
        (Opstr =:= "h.gt") orelse
        (Opstr =:= "h.ge") orelse
        (Opstr =:= "h.eq") orelse
        (Opstr =:= "h.ne")).

%% Classifies AIR binary ops lowered to destructive two-address x86-64 instructions needing a tied def.
xa_air_ra_bridge_is_x64_2addr_p(Opstr) ->
    ((Opstr =:= "l.add") orelse
        (Opstr =:= "l.sub") orelse
        (Opstr =:= "l.and") orelse
        (Opstr =:= "l.or") orelse
        (Opstr =:= "l.xor") orelse
        (Opstr =:= "l.shl") orelse
        (Opstr =:= "l.shr") orelse
        (Opstr =:= "l.sar") orelse
        (Opstr =:= "l.add.ovf") orelse
        (Opstr =:= "l.sub.ovf") orelse
        (Opstr =:= "l.add.c") orelse
        (Opstr =:= "l.sub.c") orelse
        (Opstr =:= "h.fx.add") orelse
        (Opstr =:= "h.fx.sub") orelse
        (Opstr =:= "h.fx.and") orelse
        (Opstr =:= "h.fx.or") orelse
        (Opstr =:= "h.fx.xor") orelse
        (Opstr =:= "l.fadd") orelse
        (Opstr =:= "l.fsub") orelse
        (Opstr =:= "l.fmul") orelse
        (Opstr =:= "l.fdiv") orelse
        (Opstr =:= "l.fmin") orelse
        (Opstr =:= "l.fmax")).

%% Resolves an AIR instruction's destination names to their MIR vreg IDs.
xa_air_ra_bridge_dst_vids(Dsts, Vmap, Acc) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Vid = xa_air_ra_vmap_get(Vmap, xa_air_v_dst_name(al_car(Dsts))),
            xa_air_ra_bridge_dst_vids(
                al_cdr(Dsts),
                Vmap,
                case (Vid =:= nil orelse Vid =:= []) of
                    true -> Acc;
                    false -> al_cons(Vid, Acc)
                end
            )
    end.

%% Build uses preserving raw argument positions!
%% For calls: handles closure arg0 (`clo-reg`) + separate GPR vs FP arg register indices.
xa_air_ra_bridge_build_uses_raw(RawArgs, RawIdx, Vmap, VrepM, Opstr, Target, CallP, CloCallP, X64P, Gidx, Fidx, Acc) ->
    case (RawArgs =:= nil orelse RawArgs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(RawArgs),
            case (not (xa_air_v_op_tag(A) =:= var)) of
                true ->
                    xa_air_ra_bridge_build_uses_raw(
                        al_cdr(RawArgs),
                        al_wrap((RawIdx + 1)),
                        Vmap,
                        VrepM,
                        Opstr,
                        Target,
                        CallP,
                        CloCallP,
                        X64P,
                        Gidx,
                        Fidx,
                        Acc
                    );
                false ->
                    Vid = xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(A)),
                    case (Vid =:= nil orelse Vid =:= []) of
                        true ->
                            xa_air_ra_bridge_build_uses_raw(
                                al_cdr(RawArgs),
                                al_wrap((RawIdx + 1)),
                                Vmap,
                                VrepM,
                                Opstr,
                                Target,
                                CallP,
                                CloCallP,
                                X64P,
                                Gidx,
                                Fidx,
                                Acc
                            );
                        false ->
                            Rep0 = xa_air_ra_vrep_get(VrepM, Vid),
                            Rep = case (Rep0 =:= nil orelse Rep0 =:= []) of
                                true -> "val";
                                false -> Rep0
                            end,
                            Rk = xa_air_ra_rep_kind(Rep),
                            Targs = xa_air_ra_tgt_args(Target),
                            Tfp = xa_air_ra_tgt_fp(Target),
                            CloReg = case al_truthy(X64P) of
                                true -> "r10";
                                false -> "x9"
                            end,
                            SdivP = ((Opstr =:= "l.sdiv") orelse
                                (Opstr =:= "l.udiv") orelse
                                (Opstr =:= "l.srem") orelse
                                (Opstr =:= "l.urem")),
                            MulhP = ((Opstr =:= "l.mulh") orelse (Opstr =:= "l.umulh")),
                            ShiftP = ((Opstr =:= "l.shl") orelse (Opstr =:= "l.shr") orelse (Opstr =:= "l.sar")),
                            Con = case (al_truthy(CloCallP) andalso (RawIdx =:= 0)) of
                                true -> [fixed, CloReg];
                                false -> case al_truthy(CallP) of
                                    true -> case (Rk =:= fp) of
                                        true -> case ((Fidx < 8) andalso (Fidx < xa_list_len(Tfp))) of
                                            true -> [fixed, al_nth(Fidx, Tfp)];
                                            false -> fp
                                        end;
                                        false -> case (Rk =:= simd) of
                                            true -> fp;
                                            false -> case (Gidx < xa_list_len(Targs)) of
                                                true -> [fixed, al_nth(Gidx, Targs)];
                                                false -> any
                                            end
                                        end
                                    end;
                                    false -> case (al_truthy(X64P) andalso (al_truthy(SdivP) orelse al_truthy(MulhP)) andalso (RawIdx =:= 0)) of
                                        true -> [fixed, "rax"];
                                        false -> case (al_truthy(X64P) andalso al_truthy(SdivP) andalso (RawIdx =:= 1)) of
                                            true -> scratch;
                                            false -> case (al_truthy(X64P) andalso al_truthy(ShiftP) andalso (RawIdx =:= 1)) of
                                                true -> [fixed, "rcx"];
                                                false -> case ((Rk =:= fp) orelse (Rk =:= simd)) of
                                                    true -> fp;
                                                    false -> any
                                                end
                                            end
                                        end
                                    end
                                end
                            end,
                            Gidx1 = case (al_truthy(CallP) andalso
                                (not (al_truthy(CloCallP) andalso (RawIdx =:= 0))) andalso
                                (not (Rk =:= fp)) andalso
                                (not (Rk =:= simd))) of
                                true -> al_wrap((Gidx + 1));
                                false -> Gidx
                            end,
                            Fidx1 = case (al_truthy(CallP) andalso (Rk =:= fp)) of
                                true -> al_wrap((Fidx + 1));
                                false -> Fidx
                            end,
                            xa_air_ra_bridge_build_uses_raw(
                                al_cdr(RawArgs),
                                al_wrap((RawIdx + 1)),
                                Vmap,
                                VrepM,
                                Opstr,
                                Target,
                                CallP,
                                CloCallP,
                                X64P,
                                Gidx1,
                                Fidx1,
                                al_cons(xa_air_ra_mk_use(Vid, Con), Acc)
                            )
                    end
            end
    end.

%% Build defs separating GPR vs FP return regs and checking raw arg0 for tied0
xa_air_ra_bridge_build_defs(Dvids, Idx, VrepM, Opstr, Target, CallP, RetP, Tied0Ok, X64P, Gidx, Fidx, Acc) ->
    case (Dvids =:= nil orelse Dvids =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Vid = al_car(Dvids),
            Rep0 = xa_air_ra_vrep_get(VrepM, Vid),
            Rep = case (Rep0 =:= nil orelse Rep0 =:= []) of
                true -> "val";
                false -> Rep0
            end,
            Rk = xa_air_ra_rep_kind(Rep),
            Trets = xa_air_ra_tgt_rets(Target),
            Tfp = xa_air_ra_tgt_fp(Target),
            SdivP = ((Opstr =:= "l.sdiv") orelse (Opstr =:= "l.udiv")),
            SremP = ((Opstr =:= "l.srem") orelse (Opstr =:= "l.urem")),
            MulhP = ((Opstr =:= "l.mulh") orelse (Opstr =:= "l.umulh")),
            Con = case ((Idx =:= 0) andalso al_truthy(X64P) andalso al_truthy(SdivP)) of
                true -> [fixed, "rax"];
                false -> case ((Idx =:= 0) andalso al_truthy(X64P) andalso (al_truthy(SremP) orelse al_truthy(MulhP))) of
                    true -> [fixed, "rdx"];
                    false -> case ((Idx =:= 0) andalso al_truthy(Tied0Ok)) of
                        true -> [tied, 0];
                        false -> case (al_truthy(CallP) orelse al_truthy(RetP)) of
                            true -> case (Rk =:= fp) of
                                true -> case ((Fidx < 8) andalso (Fidx < xa_list_len(Tfp))) of
                                    true -> [fixed, al_nth(Fidx, Tfp)];
                                    false -> fp
                                end;
                                false -> case (Rk =:= simd) of
                                    true -> fp;
                                    false -> case (Gidx < xa_list_len(Trets)) of
                                        true -> [fixed, al_nth(Gidx, Trets)];
                                        false -> any
                                    end
                                end
                            end;
                            false -> case ((Rk =:= fp) orelse (Rk =:= simd)) of
                                true -> fp;
                                false -> any
                            end
                        end
                    end
                end
            end,
            Gidx1 = case ((al_truthy(CallP) orelse al_truthy(RetP)) andalso
                (not (Rk =:= fp)) andalso
                (not (Rk =:= simd))) of
                true -> al_wrap((Gidx + 1));
                false -> Gidx
            end,
            Fidx1 = case ((al_truthy(CallP) orelse al_truthy(RetP)) andalso (Rk =:= fp)) of
                true -> al_wrap((Fidx + 1));
                false -> Fidx
            end,
            xa_air_ra_bridge_build_defs(
                al_cdr(Dvids),
                al_wrap((Idx + 1)),
                VrepM,
                Opstr,
                Target,
                CallP,
                RetP,
                Tied0Ok,
                X64P,
                Gidx1,
                Fidx1,
                al_cons(xa_air_ra_mk_def(Vid, Con), Acc)
            )
    end.

%% Checks whether raw argument 0 is a variable operand so x86-64 two-address ops can legally tie def0 to use0.
xa_air_ra_bridge_raw_arg0_var_p(RawArgs) ->
    ((is_list(RawArgs) andalso RawArgs =/= []) andalso (xa_air_v_op_tag(al_car(RawArgs)) =:= var)).

%% Lowers one AIR instruction into a MIR instruction with ABI constraints, clobber sets, and effect flags.
xa_air_ra_bridge_inst(Ins, Vmap, VrepM, Target) ->
    Op = xa_air_inst_op(Ins),
    Opstr = al_str(Op),
    X64P = (xa_air_ra_tgt_name(Target) =:= "x86-64"),
    RawArgs = xa_air_inst_args(Ins),
    DefVids = xa_air_ra_bridge_dst_vids(xa_air_inst_dsts(Ins), Vmap, nil),
    Attrs = xa_air_inst_attrs(Ins),
    InNursP = case al_truthy(X64P) of
        true ->
            case (Opstr =:= "call.rt") of
                true ->
                    case al_truthy(begin
                        Cn = xa_air_v_callee_name(RawArgs),
                        ((Cn =:= "rt_w1d_in_nursery") orelse (Cn =:= "rt_w1d_vec_writable"))
                    end) of
                        true ->
                            ((xa_list_len(RawArgs) =:= 2) andalso (xa_list_len(DefVids) =:= 1));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    CallP = case (not al_truthy(InNursP)) of true -> xa_air_v_any_call_op_p(Opstr); false -> nil end,
    ExtCallP = (Opstr =:= "call.ext"),
    ExtRawP = (Opstr =:= "call.ext.raw"),
    CloCallP = ((Opstr =:= "call.clo") orelse (Opstr =:= "h.mv.call")),
    NgAttr = xa_air_v_get_attr(Attrs, "nogc"),
    Aeres = xa_air_v_attr_eff_mask(Attrs, 0, nil),
    NogcCallP = case ExtRawP of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Opstr =:= "call.rt") andalso
                (not (NgAttr =:= nil orelse NgAttr =:= [])) andalso
                (not al_null(al_cdr(NgAttr))) andalso
                ((al_cdr(Aeres) band 28) =:= 0) andalso
                al_null(xa_air_v_has_attr_p(Attrs, "safepoint")))
    end,
    ArenaEnterP = (Opstr =:= "h.arena.enter"),
    ArenaExitP = (Opstr =:= "h.arena.exit"),
    CatchEnterP = (Opstr =:= "h.catch.enter"),
    CatchExitP = (Opstr =:= "h.catch.exit"),
    SafepointP = case case al_truthy(CallP) of true -> (not al_truthy(NogcCallP)); false -> nil end of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            case ArenaExitP of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    case CatchEnterP of
                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                        _ ->
                            case CatchExitP of
                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                _ ->
                                    xa_air_ra_bridge_is_h_gc_op_p(Opstr)
                            end
                    end
            end
    end,
    FlagDefP = xa_air_ra_bridge_is_flag_def_op_p(Opstr),
    FlagUseP = (Opstr =:= "l.select"),
    F0 = case al_truthy(SafepointP) of
        true -> 1;
        false -> 0
    end,
    F1 = case al_truthy(CallP) of
        true -> (F0 bor 2);
        false -> F0
    end,
    F2 = case al_truthy(FlagDefP) of
        true -> (F1 bor 4);
        false -> F1
    end,
    F3 = case al_truthy(FlagUseP) of
        true -> (F2 bor 8);
        false -> F2
    end,
    F4 = case al_truthy(ArenaEnterP) of
        true -> (F3 bor 16);
        false -> F3
    end,
    F5 = case al_truthy(ArenaExitP) of
        true -> (F4 bor 32);
        false -> F4
    end,
    F6 = case al_truthy(CatchEnterP) of
        true -> (F5 bor 64);
        false -> F5
    end,
    Flags = case al_truthy(CatchExitP) of
        true -> (F6 bor 128);
        false -> F6
    end,
    SdivP = ((Opstr =:= "l.sdiv") orelse
        (Opstr =:= "l.udiv") orelse
        (Opstr =:= "l.srem") orelse
        (Opstr =:= "l.urem")),
    MulClobP = ((Opstr =:= "l.mulh") orelse
        (Opstr =:= "l.umulh") orelse
        (Opstr =:= "l.mul.ovf") orelse
        (Opstr =:= "h.fx.div") orelse
        (Opstr =:= "h.fx.mod")),
    SysP = (Opstr =:= "l.sys"),
    IsaP = (Opstr =:= "l.isa"),
    IsaKind = case al_truthy(IsaP) of
        true ->
            Ka = xa_air_v_get_attr(xa_air_inst_attrs(Ins), "isa"),
            case ((not (Ka =:= nil orelse Ka =:= [])) andalso is_list(al_cdr(Ka))) of
                true -> al_cdr(Ka);
                false -> ""
            end;
        false -> ""
    end,
    Clobbers = case al_truthy(ExtCallP) of
        true -> (xa_air_ra_tgt_all_caller(Target) ++ xa_air_ra_tgt_root(Target));
        false -> case (al_truthy(CallP) orelse
            al_truthy(ArenaExitP) orelse
            al_truthy(SafepointP) orelse
            al_truthy(ArenaEnterP)) of
            true -> xa_air_ra_tgt_all_caller(Target);
            false -> case al_truthy(InNursP) of
                true -> ["r10", "flags"];
                false -> case (al_truthy(X64P) andalso al_truthy(IsaP)) of
                    true -> ["rax", "rcx", "rdx", "flags"];
                    false -> case (al_truthy(IsaP) andalso ((IsaKind =:= "a64-hvc0") orelse (IsaKind =:= "a64-smc0"))) of
                        true -> al_cons("flags", xa_air_ra_tgt_all_caller(Target));
                        false -> case (al_truthy(IsaP) andalso ((IsaKind =:= "a64-rndr") orelse (IsaKind =:= "a64-rndrrs"))) of
                            true -> al_cons("flags", xa_air_ra_tgt_scratch(Target));
                            false -> case al_truthy(IsaP) of
                                true -> xa_air_ra_tgt_scratch(Target);
                                false -> case (al_truthy(X64P) andalso al_truthy(SysP)) of
                                    true -> ["rax", "rcx", "r11"];
                                    false -> case al_truthy(SysP) of
                                        true -> xa_air_ra_tgt_scratch(Target);
                                        false -> case (al_truthy(X64P) andalso (al_truthy(SdivP) orelse al_truthy(MulClobP))) of
                                            true -> ["rax", "rdx"];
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
    end,
    Uses = xa_air_ra_bridge_build_uses_raw(
        RawArgs,
        0,
        Vmap,
        VrepM,
        Opstr,
        Target,
        CallP,
        CloCallP,
        X64P,
        0,
        0,
        nil
    ),
    Tied0Ok = case al_truthy(X64P) of
        true ->
            case al_truthy(xa_air_ra_bridge_is_x64_2addr_p(Opstr)) of
                true ->
                    case al_truthy(xa_air_ra_bridge_raw_arg0_var_p(RawArgs)) of
                        true ->
                            ((is_list(Uses) andalso Uses =/= []) andalso (is_list(DefVids) andalso DefVids =/= []));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Defs = xa_air_ra_bridge_build_defs(DefVids, 0, VrepM, Opstr, Target, CallP, nil, Tied0Ok, X64P, 0, 0, nil),
    Mop = case ((Opstr =:= "l.fix.word") andalso
        al_truthy(begin
            Ta = xa_air_v_get_attr(xa_air_inst_attrs(Ins), "tag0"),
            ((not (Ta =:= nil orelse Ta =:= [])) andalso (not al_null(al_cdr(Ta))))
        end)) of
        true -> "l.fix.word.t0";
        false -> Opstr
    end,
    xa_air_ra_mk_minst(Mop, Uses, Defs, Clobbers, Flags).

%% Lowers all body instructions of an AIR block into an ordered list of MIR instructions.
xa_air_ra_bridge_insts_loop(Insts, I, N, Vmap, VrepM, Target, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_ra_bridge_insts_loop(
                Insts,
                al_wrap((I + 1)),
                N,
                Vmap,
                VrepM,
                Target,
                al_cons(xa_air_ra_bridge_inst(xa_air_v_inst_at(Insts, I), Vmap, VrepM, Target), Acc)
            )
    end.

%% Zips successor block parameter vregs with branch variable arguments to form `(dst . src)` edge-copy pairs.
xa_air_ra_bridge_edge_pairs(Params, Args, Vmap, Acc) ->
    case ((Params =:= nil orelse Params =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            Pvid = al_car(Params),
            Aop = al_car(Args),
            case (xa_air_v_op_tag(Aop) =:= var) of
                true ->
                    Vid = xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(Aop)),
                    case (Vid =:= nil orelse Vid =:= []) of
                        true -> xa_air_ra_bridge_edge_pairs(al_cdr(Params), al_cdr(Args), Vmap, Acc);
                        false -> xa_air_ra_bridge_edge_pairs(al_cdr(Params), al_cdr(Args), Vmap, al_cons(al_cons(Pvid, Vid), Acc))
                    end;
                false -> xa_air_ra_bridge_edge_pairs(al_cdr(Params), al_cdr(Args), Vmap, Acc)
            end
    end.

%% Extracts successor block IDs and edge-copy lists from branch/switch target operands.
xa_air_ra_bridge_blk_refs_loop(Xs, Bmap, Bpvids, Vmap, SuccsAcc, EcAcc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(SuccsAcc), lists:reverse(EcAcc));
        false ->
            It = al_car(Xs),
            Bref = case (xa_air_v_op_tag(It) =:= 'sw-arm') of
                true -> xa_air_v_op_arg2(It);
                false -> It
            end,
            case (xa_air_v_op_tag(Bref) =:= 'blk-ref') of
                true ->
                    Bname = xa_air_v_op_arg1(Bref),
                    Bargs = xa_air_v_op_arg2(Bref),
                    Sbid = maps:get(Bname, Bmap, nil),
                    case (Sbid =:= nil orelse Sbid =:= []) of
                        true -> xa_air_ra_bridge_blk_refs_loop(al_cdr(Xs), Bmap, Bpvids, Vmap, SuccsAcc, EcAcc);
                        false ->
                            Sparams = case ((is_tuple(Bpvids) andalso element(1, Bpvids) =:= al_vec) andalso (Sbid < al_len(Bpvids))) of
                                true -> al_at(Bpvids, Sbid);
                                false -> nil
                            end,
                            Pairs = xa_air_ra_bridge_edge_pairs(Sparams, Bargs, Vmap, nil),
                            xa_air_ra_bridge_blk_refs_loop(
                                al_cdr(Xs),
                                Bmap,
                                Bpvids,
                                Vmap,
                                al_cons(Sbid, SuccsAcc),
                                case (Pairs =:= nil orelse Pairs =:= []) of
                                    true -> EcAcc;
                                    false -> al_cons([Sbid, Pairs], EcAcc)
                                end
                            )
                    end;
                false -> xa_air_ra_bridge_blk_refs_loop(al_cdr(Xs), Bmap, Bpvids, Vmap, SuccsAcc, EcAcc)
            end
    end.

%% Scans block body instructions for `h.case` dispatch ops to collect their target successors and edge copies.
xa_air_ra_bridge_hcase_refs_insts(Insts, I, N, Bmap, Bpvids, Vmap, SuccsAcc, EcAcc) ->
    case (I >= N) of
        true -> al_cons(SuccsAcc, EcAcc);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Opstr = al_str(xa_air_inst_op(Ins)),
            case (Opstr =:= "h.case") of
                true ->
                    Refs = xa_air_ra_bridge_blk_refs_loop(xa_air_inst_args(Ins), Bmap, Bpvids, Vmap, nil, nil),
                    xa_air_ra_bridge_hcase_refs_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Bmap,
                        Bpvids,
                        Vmap,
                        xa_append_fast(SuccsAcc, al_car(Refs)),
                        xa_append_fast(EcAcc, al_cdr(Refs))
                    );
                false -> xa_air_ra_bridge_hcase_refs_insts(Insts, al_wrap((I + 1)), N, Bmap, Bpvids, Vmap, SuccsAcc, EcAcc)
            end
    end.

%% Compute catch handler targets & active catch stack per block on air-fn
%% Simulates `h.catch.enter`/`h.catch.exit` stack updates across a block and records abnormal edges to active handlers.
xa_air_ra_bridge_catch_step_insts(Insts, I, N, Bmap, Cstk, AbnAcc, HtargetsAcc, PushedFull) ->
    case (I >= N) of
        true -> [Cstk, AbnAcc, HtargetsAcc];
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Opstr = al_str(xa_air_inst_op(Ins)),
            case (Opstr =:= "h.catch.enter") of
                true -> Refs = xa_air_ra_bridge_blk_refs_loop(xa_air_inst_args(Ins), Bmap, al_vec([]), #{}, nil, nil),
                Hid = case al_pairp(al_car(Refs)) of
                    true -> al_car(al_car(Refs));
                    false -> nil
                end,
                case (Hid =:= nil orelse Hid =:= []) of
                    true ->
                        xa_air_ra_bridge_catch_step_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Bmap,
                            Cstk,
                            AbnAcc,
                            HtargetsAcc,
                            PushedFull
                        );
                    false ->
                        xa_air_ra_bridge_catch_step_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Bmap,
                            al_cons(Hid, Cstk),
                            al_cons(Hid, AbnAcc),
                            al_cons([Hid, Cstk], HtargetsAcc),
                            nil
                        )
                end;
                false -> case (Opstr =:= "h.catch.exit") of
                    true -> xa_air_ra_bridge_catch_step_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Bmap,
                        case (is_list(Cstk) andalso Cstk =/= []) of
                            true -> al_cdr(Cstk);
                            false -> nil
                        end,
                        AbnAcc,
                        HtargetsAcc,
                        nil
                    );
                    false -> ThrowP = case xa_air_v_any_call_op_p(Opstr) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case xa_air_ra_bridge_is_h_gc_op_p(Opstr) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    ((Opstr =:= "h.arena.enter") orelse (Opstr =:= "h.arena.exit"))
                            end
                    end,
                    case (al_truthy(ThrowP) andalso (is_list(Cstk) andalso Cstk =/= [])) of
                        true ->
                            case al_truthy(PushedFull) of
                                true -> xa_air_ra_bridge_catch_step_insts(Insts, al_wrap((I + 1)), N, Bmap, Cstk, AbnAcc, HtargetsAcc, true);
                                false ->
                                    xa_air_ra_bridge_catch_step_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        Bmap,
                                        Cstk,
                                        xa_append_fast(Cstk, AbnAcc),
                                        HtargetsAcc,
                                        true
                                    )
                            end;
                        false ->
                            xa_air_ra_bridge_catch_step_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Bmap,
                                Cstk,
                                AbnAcc,
                                HtargetsAcc,
                                PushedFull
                            )
                    end
                end
            end
    end.

%% Collects normal CFG successors of an AIR block for forward catch-stack propagation.
xa_air_ra_bridge_catch_succs(Blocks, Blk, Bmap) ->
    Insts = xa_air_blk_insts(Blk),
    Term = xa_air_blk_term(Blk),
    Hr = xa_air_ra_bridge_hcase_refs_insts(Insts, 0, xa_air_v_ninsts(Insts), Bmap, al_vec([]), #{}, nil, nil),
    Tr = case (Term =:= nil orelse Term =:= []) of
        true -> [nil];
        false -> xa_air_ra_bridge_blk_refs_loop(xa_air_term_args(Term), Bmap, al_vec([]), #{}, nil, nil)
    end,
    xa_air_ra_iset_from_list(xa_append_fast(al_car(Hr), al_car(Tr))).

%% Seeds unvisited successor blocks onto the catch-stack BFS worklist with the outgoing catch stack.
xa_air_ra_bridge_catch_wl_push(Targets, Cstk, CstkIn, Q, Vis) ->
    case (Targets =:= nil orelse Targets =:= []) of
        true -> [CstkIn, Q, Vis];
        false ->
            Tb = al_car(Targets),
            case (not maps:is_key(Tb, Vis)) of
                true ->
                    xa_air_ra_bridge_catch_wl_push(
                        al_cdr(Targets),
                        Cstk,
                        al_put(CstkIn, Tb, Cstk),
                        xa_air_ra_q_push(Tb, Q),
                        al_put(Vis, Tb, true)
                    );
                false -> xa_air_ra_bridge_catch_wl_push(al_cdr(Targets), Cstk, CstkIn, Q, Vis)
            end
    end.

%% Enqueues newly discovered catch handler blocks with the enclosing catch stack active before `h.catch.enter`.
xa_air_ra_bridge_catch_prop_handlers(Htargets, CstkIn, Q, Vis) ->
    case (Htargets =:= nil orelse Htargets =:= []) of
        true -> [CstkIn, Q, Vis];
        false ->
            H = al_car(Htargets),
            Res = xa_air_ra_bridge_catch_wl_push([al_nth(0, H)], al_nth(1, H), CstkIn, Q, Vis),
            xa_air_ra_bridge_catch_prop_handlers(
                al_cdr(Htargets),
                al_nth(0, Res),
                al_nth(1, Res),
                al_nth(2, Res)
            )
    end.

%% Runs forward BFS over the AIR CFG to compute abnormal control-flow edges from throwing blocks to active handlers.
xa_air_ra_bridge_catch_wl(Q, Vis, Blocks, Bmap, CstkIn, AbnEdgesM) ->
    case al_truthy(xa_air_ra_q_empty_p(Q)) of
        true -> AbnEdgesM;
        false ->
            Pop = xa_air_ra_q_pop(Q),
            Bid = al_car(Pop),
            Q1 = al_cdr(Pop),
            Blk = xa_air_v_blk_at(Blocks, Bid),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            TmOp = case (Term =:= nil orelse Term =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Term))
            end,
            Stk0 = maps:get(Bid, CstkIn, nil),
            Sr = xa_air_ra_bridge_catch_step_insts(Insts, 0, xa_air_v_ninsts(Insts), Bmap, Stk0, nil, nil, nil),
            Stk1 = al_nth(0, Sr),
            Abn0 = al_nth(1, Sr),
            Htargets = al_nth(2, Sr),
            Abn2 = case ((is_list(Stk1) andalso Stk1 =/= []) andalso
                ((TmOp =:= "h.catch-ret") orelse (TmOp =:= "trap"))) of
                true -> xa_append_fast(Stk1, Abn0);
                false -> Abn0
            end,
            AbnM1 = case (Abn2 =:= nil orelse Abn2 =:= []) of
                true -> AbnEdgesM;
                false -> al_put(AbnEdgesM, Bid, xa_air_ra_iset_from_list(Abn2))
            end,
            Succs = xa_air_ra_bridge_catch_succs(Blocks, Blk, Bmap),
            Pr1 = xa_air_ra_bridge_catch_wl_push(Succs, Stk1, CstkIn, Q1, Vis),
            Pr2 = xa_air_ra_bridge_catch_prop_handlers(Htargets, al_nth(0, Pr1), al_nth(1, Pr1), al_nth(2, Pr1)),
            xa_air_ra_bridge_catch_wl(al_nth(1, Pr2), al_nth(2, Pr2), Blocks, Bmap, al_nth(0, Pr2), AbnM1)
    end.

%% Scans AIR block body instructions for `h.catch.enter` sites and returns `(inst-idx . handler-bid)` pairs in order.
xa_air_ra_bridge_catch_enters_insts(Insts, I, N, Bmap, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = xa_air_inst_op(Ins),
            case ((Op =:= 'h.catch.enter') orelse (Op =:= "h.catch.enter")) of
                true ->
                    Refs = xa_air_ra_bridge_blk_refs_loop(xa_air_inst_args(Ins), Bmap, al_vec([]), #{}, nil, nil),
                    Hid = case al_pairp(al_car(Refs)) of
                        true -> al_car(al_car(Refs));
                        false -> nil
                    end,
                    xa_air_ra_bridge_catch_enters_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Bmap,
                        case (Hid =:= nil orelse Hid =:= []) of
                            true -> Acc;
                            false -> al_cons(al_cons(I, Hid), Acc)
                        end
                    );
                false -> xa_air_ra_bridge_catch_enters_insts(Insts, al_wrap((I + 1)), N, Bmap, Acc)
            end
    end.

%% Returns true if any MIR instruction in a list has at least one bit set from the given flags mask.
xa_air_ra_bridge_any_flag_p(Minsts, Mask) ->
    case (Minsts =:= nil orelse Minsts =:= []) of
        true -> nil;
        false -> case (not ((al_at(al_car(Minsts), 4) band Mask) =:= 0)) of
            true -> true;
            false -> xa_air_ra_bridge_any_flag_p(al_cdr(Minsts), Mask)
        end
    end.

%% Lowers every AIR block (body, terminator, normal/abnormal successors, edge copies) and tracks function-wide safepoint/catch flags.
xa_air_ra_bridge_blocks_loop(Blocks, I, N, Bmap, Bpvids, Vmap, VrepM, AbnEdgesM, Target, BlkAcc, SpP, CatchP) ->
    case (I >= N) of
        true -> [xa_air_list_to_vec(lists:reverse(BlkAcc)), SpP, CatchP];
        false ->
            Blk = xa_air_v_blk_at(Blocks, I),
            Bname = xa_air_blk_name(Blk),
            Battrs = xa_air_blk_attrs(Blk),
            ColdP = case xa_air_v_has_attr_p(Battrs, "cold") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_v_has_attr_p(Battrs, "pwf-cold")
            end,
            HandlerP = xa_air_v_has_attr_p(Battrs, "handler"),
            Params = al_at(Bpvids, I),
            Insts = xa_air_blk_insts(Blk),
            MinstsBody = xa_air_ra_bridge_insts_loop(Insts, 0, xa_air_v_ninsts(Insts), Vmap, VrepM, Target, nil),
            Tm = xa_air_blk_term(Blk),
            TmOp = al_str(xa_air_term_op(Tm)),
            TmArgs = xa_air_term_args(Tm),
            TcallP = xa_air_v_tailcall_op_p(TmOp),
            CloTcallP = (TmOp =:= "tailcall.clo"),
            RetP = (TmOp =:= "ret"),
            BrP = (TmOp =:= "br"),
            CretP = (TmOp =:= "h.catch-ret"),
            UserTrapP = ((TmOp =:= "trap") andalso
                (is_list(TmArgs) andalso TmArgs =/= []) andalso
                (xa_air_v_op_arg1(al_car(TmArgs)) =:= "user")),
            X64P = (xa_air_ra_tgt_name(Target) =:= "x86-64"),
            TmUses = xa_air_ra_bridge_build_uses_raw(
                TmArgs,
                0,
                Vmap,
                VrepM,
                TmOp,
                Target,
                case RetP of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> TcallP end,
                CloTcallP,
                X64P,
                0,
                0,
                nil
            ),
            TmFlags = (case al_truthy(BrP) of
    true -> 8;
    false -> 0
end bor case (al_truthy(CretP) orelse al_truthy(UserTrapP)) of
    true -> 1;
    false -> 0
end),
            TmMinst = xa_air_ra_mk_minst(TmOp, TmUses, nil, nil, TmFlags),
            Minsts = xa_append_fast(MinstsBody, [TmMinst]),
            HcaseRefs = xa_air_ra_bridge_hcase_refs_insts(Insts, 0, xa_air_v_ninsts(Insts), Bmap, Bpvids, Vmap, nil, nil),
            Trefs = xa_air_ra_bridge_blk_refs_loop(TmArgs, Bmap, Bpvids, Vmap, nil, nil),
            AbnSuccs = maps:get(I, AbnEdgesM, nil),
            NormSuccs = xa_air_ra_iset_from_list(xa_append_fast(al_car(HcaseRefs), al_car(Trefs))),
            Succs = case (AbnSuccs =:= nil orelse AbnSuccs =:= []) of
                true -> NormSuccs;
                false -> xa_air_ra_iset_union(AbnSuccs, NormSuccs)
            end,
            Ecs = xa_append_fast(al_cdr(HcaseRefs), al_cdr(Trefs)),
            HasCe = xa_air_ra_bridge_any_flag_p(MinstsBody, 64),
            CeTargets = case al_truthy(HasCe) of
                true -> xa_air_ra_bridge_catch_enters_insts(Insts, 0, xa_air_v_ninsts(Insts), Bmap, nil);
                false -> nil
            end,
            BlkCatch = case HandlerP of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    case HasCe of
                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                        _ ->
                            case xa_air_ra_bridge_any_flag_p(Minsts, 128) of
                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                _ ->
                                    CretP
                            end
                    end
            end,
            BlkSp = case BlkCatch of
                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                _ ->
                    xa_air_ra_bridge_any_flag_p(Minsts, 1)
            end,
            Mblk = case (AbnSuccs =:= nil orelse AbnSuccs =:= []) of
                true -> xa_air_ra_mk_mblk_hc(I, Bname, ColdP, HandlerP, Params, Minsts, Succs, Ecs, CeTargets);
                false -> xa_air_ra_mk_mblk_hca(I, Bname, ColdP, HandlerP, Params, Minsts, Succs, Ecs, CeTargets, NormSuccs)
            end,
            xa_air_ra_bridge_blocks_loop(
                Blocks,
                al_wrap((I + 1)),
                N,
                Bmap,
                Bpvids,
                Vmap,
                VrepM,
                AbnEdgesM,
                Target,
                al_cons(Mblk, BlkAcc),
                case SpP of AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7; _ -> BlkSp end,
                case CatchP of AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8; _ -> BlkCatch end
            )
    end.

%% Fast pre-check detecting whether any AIR block has the `handler` attribute so non-catching functions skip catch BFS.
xa_air_ra_blocks_have_handler_p(Blocks, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(Blocks, I)), "handler")) of
            true -> true;
            false -> xa_air_ra_blocks_have_handler_p(Blocks, al_wrap((I + 1)), N)
        end
    end.

%% Top-level AIR-to-MIR bridge producing a complete `ra-mfn` ready for RPO, liveness, and register allocation.
xa_air_ra_from_air_fn(AirFn, Target) ->
    Blocks = xa_air_fn_blocks(AirFn),
    Nblks = xa_air_v_nblks(Blocks),
    Valtbl = xa_air_fn_valtbl(AirFn),
    Vars = xa_air_v_ordered_vars(AirFn),
    Vr = xa_air_ra_bridge_vregs_loop(Vars, Valtbl, 0, #{}, #{}, nil),
    Vmap = al_nth(0, Vr),
    VrepM = al_nth(1, Vr),
    Vregs = al_nth(2, Vr),
    Bmap = xa_air_ra_bridge_blk_map_loop(Blocks, 0, Nblks, #{}),
    Bpvids = xa_air_ra_bridge_blk_param_vids_loop(Blocks, 0, Nblks, Vmap, nil),
    AbnEdgesM = case ((Nblks =:= 0) orelse (not al_truthy(xa_air_ra_blocks_have_handler_p(Blocks, 0, Nblks)))) of
        true -> #{};
        false ->
            xa_air_ra_bridge_catch_wl(
                xa_air_ra_q_push(0, [nil]),
                al_put(#{}, 0, true),
                Blocks,
                Bmap,
                al_put(#{}, 0, nil),
                #{}
            )
    end,
    Bres = xa_air_ra_bridge_blocks_loop(
        Blocks,
        0,
        Nblks,
        Bmap,
        Bpvids,
        Vmap,
        VrepM,
        AbnEdgesM,
        Target,
        nil,
        nil,
        nil
    ),
    xa_air_ra_mk_mfn(
        xa_air_fn_name(AirFn),
        Vregs,
        al_nth(0, Bres),
        al_nth(1, Bres),
        al_nth(2, Bres),
        xa_air_fn_attrs(AirFn)
    ).

%% Returns true if `needle` occurs anywhere inside `hay` (non-allocating native substring search).
xa_air_ra_str_has_p(Hay, Needle) ->
    (string_find(Hay, Needle, 0) >= 0).

%% True when all bytes of `s` from index `i` to `n` are ASCII digits `0..9`.
xa_air_ra_all_digits_p(S, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            C = al_at(S, I),
            case ((C >= 48) andalso (C =< 57)) of
                true -> xa_air_ra_all_digits_p(S, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% Fast negative filter for compiler-generated `<2..3 lowercase letters>_<digits>` block names (such as `lb_0`,
%% `cth_1`, `cel_2`, `thn_0`, `els_1`, `ifj_3`, `and_2`, `or_3`, `entry`) that cannot contain slow/err/trap/oob/fail.
xa_air_ra_cold_name_p(Nm) ->
    N = al_len(Nm),
    case (N < 3) of
        true -> nil;
        false -> case ((N =:= 5) andalso (Nm =:= "entry")) of
            true -> nil;
            false -> case ((N >= 4) andalso (al_at(Nm, 2) =:= 95) andalso al_truthy(xa_air_ra_all_digits_p(Nm, 3, N))) of
                true -> nil;
                false -> case ((N >= 5) andalso
                    (al_at(Nm, 3) =:= 95) andalso
                    al_truthy(xa_air_ra_all_digits_p(Nm, 4, N)) andalso
                    al_truthy(begin
                        C0 = al_at(Nm, 0),
                        ((not (C0 =:= 101)) andalso
                            (not (C0 =:= 69)) andalso
                            (not (C0 =:= 111)) andalso
                            (not (C0 =:= 79)))
                    end)) of
                    true -> nil;
                    false -> Low = string:lowercase(Nm),
                    case xa_air_ra_str_has_p(Low, "slow") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case xa_air_ra_str_has_p(Low, "err") of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case xa_air_ra_str_has_p(Low, "trap") of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            case xa_air_ra_str_has_p(Low, "oob") of
                                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                _ ->
                                                    xa_air_ra_str_has_p(Low, "fail")
                                            end
                                    end
                            end
                    end
                end
            end
        end
    end.

%% Heuristically identifies cold blocks (cold/handler attr, trap/tailcall terminator, or slow/err/oob label) to defer in layout.
xa_air_ra_rpo_cold_blk_p(Blk) ->
    case al_at(Blk, 2) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_at(Blk, 7) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    begin
                        Minsts = al_at(Blk, 4),
                        Nm = al_len(Minsts),
                        TmOp = case (Nm > 0) of
                            true -> al_at(al_at(Minsts, al_wrap((Nm - 1))), 0);
                            false -> ""
                        end,
                        case xa_air_v_tailcall_op_p(TmOp) of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                case (TmOp =:= "trap") of
                                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                    _ ->
                                        begin
                                            Bn = al_at(Blk, 1),
                                            xa_air_ra_cold_name_p(
                                                case is_list(Bn) of
                                                    true -> Bn;
                                                    false -> al_str(Bn)
                                                end
                                            )
                                        end
                                end
                        end
                    end
            end
    end.

%% Evaluates `xa-air-ra-rpo-cold-blk-p` once per block into a vector so successor ordering never re-derives it per edge.
xa_air_ra_rpo_cold_vec_loop(Blks, I, N, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_air_ra_rpo_cold_vec_loop(
                Blks,
                al_wrap((I + 1)),
                N,
                al_cons(xa_air_ra_rpo_cold_blk_p(al_at(Blks, I)), Acc)
            )
    end.

%% Orders DFS successors with cold blocks pushed first so reverse postorder places hot paths before cold paths
%% (`cold-v` holds the precomputed per-block cold predicate).
xa_air_ra_rpo_split_succs(Succs, ColdV, HotAcc, ColdAcc) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> xa_append_fast(lists:reverse(ColdAcc), lists:reverse(HotAcc));
        false ->
            S = al_car(Succs),
            ColdP = case (S >= 0) of
                true ->
                    case (S < al_len(ColdV)) of true -> al_at(ColdV, S); false -> nil end;
                false -> nil
            end,
            case al_truthy(ColdP) of
                true -> xa_air_ra_rpo_split_succs(al_cdr(Succs), ColdV, HotAcc, al_cons(S, ColdAcc));
                false -> xa_air_ra_rpo_split_succs(al_cdr(Succs), ColdV, al_cons(S, HotAcc), ColdAcc)
            end
    end.

%% Block-id sets for the DFS walks: a fixnum bitmask when the function has at most 60 blocks, else a persistent
%% i64-vec of 32-bit words (an update copies only nblks/32 words, no map node).
xa_air_ra_bset_new(Nblks) ->
    case (Nblks =< 60) of
        true -> 0;
        false -> al_vec(lists:duplicate(al_wrap(((Nblks bsr 5) + 1)), 0))
    end.

%% True when block `b` is in block set `bs`.
xa_air_ra_bset_has(Bs, B) ->
    case is_number(Bs) of
        true -> (not ((Bs band al_wrap((1 bsl (B band 63)))) =:= 0));
        false -> (not ((al_at(Bs, (B bsr 5)) band al_wrap((1 bsl ((B band 31) band 63)))) =:= 0))
    end.

%% Block set `bs` with `b` added.
xa_air_ra_bset_add(Bs, B) ->
    case is_number(Bs) of
        true -> (Bs bor al_wrap((1 bsl (B band 63))));
        false ->
            W = (B bsr 5),
            i64_vec_set(Bs, W, (al_at(Bs, W) bor al_wrap((1 bsl ((B band 31) band 63)))))
    end.

%% Block set `bs` with `b` removed.
xa_air_ra_bset_del(Bs, B) ->
    case is_number(Bs) of
        true -> xa_air_ra_bm_andnot(Bs, al_wrap((1 bsl (B band 63))));
        false ->
            W = (B bsr 5),
            i64_vec_set(Bs, W, xa_air_ra_bm_andnot(al_at(Bs, W), al_wrap((1 bsl ((B band 31) band 63)))))
    end.

%% Returns the DFS stack depth (frames at/below `hd`, higher = deeper inner loop) of loop header `hd`, or 0 if absent.
%% Higher depth identifies an inner loop header so inner-loop bodies stay contiguous in RPO layout.
% local
xa_air_ra_rpo_hd_depth(Frames, Hd) ->
    case (Frames =:= nil orelse Frames =:= []) of
        true -> 0;
        false -> case (al_car(al_car(Frames)) =:= Hd) of
            true -> xa_list_len(Frames);
            false -> xa_air_ra_rpo_hd_depth(al_cdr(Frames), Hd)
        end
    end.

%% Finds loop headers and in-loop path edges by an explicit-stack DFS from entry, recording each edge's innermost
%% enclosing header depth in `heads` (`parent -> ((child . depth) ...)`).
xa_air_ra_rpo_heads_loop(Stk, Blks, Nblks, Vis, Onstk, Heads) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Heads;
        false ->
            Top = al_car(Stk),
            RemStk = al_cdr(Stk),
            Bid = al_car(Top),
            RemSuccs = al_cdr(Top),
            case (RemSuccs =:= nil orelse RemSuccs =:= []) of
                true -> xa_air_ra_rpo_heads_loop(RemStk, Blks, Nblks, Vis, xa_air_ra_bset_del(Onstk, Bid), Heads);
                false ->
                    S = al_car(RemSuccs),
                    Nstk = al_cons(al_cons(Bid, al_cdr(RemSuccs)), RemStk),
                    case ((S < 0) orelse (S >= Nblks)) of
                        true -> xa_air_ra_rpo_heads_loop(Nstk, Blks, Nblks, Vis, Onstk, Heads);
                        false -> case al_truthy(xa_air_ra_bset_has(Onstk, S)) of
                            true -> D = xa_air_ra_rpo_hd_depth(Nstk, S),
                            Nh = xa_air_ra_rpo_mark_path(Nstk, S, D, Heads),
                            xa_air_ra_rpo_heads_loop(Nstk, Blks, Nblks, Vis, Onstk, Nh);
                            false -> case al_truthy(xa_air_ra_bset_has(Vis, S)) of
                                true -> xa_air_ra_rpo_heads_loop(Nstk, Blks, Nblks, Vis, Onstk, Heads);
                                false -> xa_air_ra_rpo_heads_loop(
                                    al_cons(al_cons(S, al_at(al_at(Blks, S), 5)), Nstk),
                                    Blks,
                                    Nblks,
                                    xa_air_ra_bset_add(Vis, S),
                                    xa_air_ra_bset_add(Onstk, S),
                                    Heads
                                )
                            end
                        end
                    end
            end
    end.

%% Recorded innermost loop depth for edge `(* -> s)` in alist `al`, or 0 when outside all loops.
% local
xa_air_ra_rpo_edge_depth(S, Al) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> 0;
        false -> case (al_car(al_car(Al)) =:= S) of
            true -> al_cdr(al_car(Al));
            false -> xa_air_ra_rpo_edge_depth(S, al_cdr(Al))
        end
    end.

%% Splits successors into `(cold-list . hot-list)` preserving original order in each partition.
% local
xa_air_ra_rpo_part_cold(Succs, ColdV, ColdAcc, HotAcc) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> al_cons(lists:reverse(ColdAcc), lists:reverse(HotAcc));
        false ->
            S = al_car(Succs),
            case ((S >= 0) andalso (S < al_len(ColdV)) andalso al_truthy(al_at(ColdV, S))) of
                true -> xa_air_ra_rpo_part_cold(al_cdr(Succs), ColdV, al_cons(S, ColdAcc), HotAcc);
                false -> xa_air_ra_rpo_part_cold(al_cdr(Succs), ColdV, ColdAcc, al_cons(S, HotAcc))
            end
    end.

%% DFS successor order of block `bid`: cold successors first, then hot ones ordered by ascending innermost loop depth
%% so reverse postorder keeps inner loop bodies contiguous right after their header and before exit/outer-loop paths.
xa_air_ra_rpo_order_succs(Bid, Blks, ColdV, Heads, Nblks) ->
    Part = xa_air_ra_rpo_part_cold(al_at(al_at(Blks, Bid), 5), ColdV, nil, nil),
    Cold = al_car(Part),
    Hot = al_cdr(Part),
    Hot1 = case ((is_list(Hot) andalso Hot =/= []) andalso
        al_pairp(al_cdr(Hot)) andalso
        maps:is_key(Bid, Heads)) of
        true -> xa_air_ra_rpo_sort_hot(Hot, maps:get(Bid, Heads, nil), nil);
        false -> Hot
    end,
    case (Cold =:= nil orelse Cold =:= []) of
        true -> Hot1;
        false -> xa_append_fast(Cold, Hot1)
    end.

%% Iterative explicit-stack DFS building reverse postorder over reachable CFG blocks.
xa_air_ra_rpo_dfs_loop(Stk, Blks, ColdV, Heads, Nblks, Vis, Rpo) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(Vis, Rpo);
        false ->
            Top = al_car(Stk),
            RemStk = al_cdr(Stk),
            Bid = al_car(Top),
            RemSuccs = al_cdr(Top),
            case (RemSuccs =:= nil orelse RemSuccs =:= []) of
                true -> xa_air_ra_rpo_dfs_loop(RemStk, Blks, ColdV, Heads, Nblks, Vis, al_cons(Bid, Rpo));
                false ->
                    S = al_car(RemSuccs),
                    Nstk = al_cons(al_cons(Bid, al_cdr(RemSuccs)), RemStk),
                    case ((S >= 0) andalso (S < Nblks) andalso (not al_truthy(xa_air_ra_bset_has(Vis, S)))) of
                        true ->
                            Ssuccs = xa_air_ra_rpo_order_succs(S, Blks, ColdV, Heads, Nblks),
                            xa_air_ra_rpo_dfs_loop(
                                al_cons(al_cons(S, Ssuccs), Nstk),
                                Blks,
                                ColdV,
                                Heads,
                                Nblks,
                                xa_air_ra_bset_add(Vis, S),
                                Rpo
                            );
                        false -> xa_air_ra_rpo_dfs_loop(Nstk, Blks, ColdV, Heads, Nblks, Vis, Rpo)
                    end
            end
    end.

%% Appends RPO traversals of any unreachable blocks after reachable blocks so every block gets a linear span.
xa_air_ra_rpo_unreached_loop(I, Nblks, Blks, ColdV, Heads, Vis, Acc) ->
    case (I >= Nblks) of
        true -> Acc;
        false -> case (not al_truthy(xa_air_ra_bset_has(Vis, I))) of
            true -> Ssuccs = xa_air_ra_rpo_order_succs(I, Blks, ColdV, Heads, Nblks),
            Res = xa_air_ra_rpo_dfs_loop(
                [al_cons(I, Ssuccs)],
                Blks,
                ColdV,
                Heads,
                Nblks,
                xa_air_ra_bset_add(Vis, I),
                nil
            ),
            xa_air_ra_rpo_unreached_loop(
                al_wrap((I + 1)),
                Nblks,
                Blks,
                ColdV,
                Heads,
                al_car(Res),
                xa_append_fast(Acc, al_cdr(Res))
            );
            false -> xa_air_ra_rpo_unreached_loop(al_wrap((I + 1)), Nblks, Blks, ColdV, Heads, Vis, Acc)
        end
    end.

%% Computes the linear block order for interval numbering with entry block 0 first and cold/unreachable blocks last.
xa_air_ra_rpo_order(Mfn) ->
    Blks = al_at(Mfn, 3),
    xa_air_ra_rpo_order_cv(Mfn, xa_air_ra_rpo_cold_vec_loop(Blks, 0, al_len(Blks), nil)).

%% In-place block set of `nblks` (more than 60) blocks holding block 0.
% local
% !unique: -> !i64-vec
% -spec xa_air_ra_bset_u0(any()) -> list(integer()).
xa_air_ra_bset_u0(Nblks) ->
    i64_vec_set(al_vec(lists:duplicate(al_wrap(((Nblks bsr 5) + 1)), 0)), 0, 1).

%% xa-air-ra-rpo-heads-loop over in-place block sets (`vis`, `onstk`: unique bsets of more than 60 blocks).
% local
% !unique: Vis: !i64-vec, Onstk: !i64-vec
% -spec xa_air_ra_rpo_heads_loop_u(any(), any(), any(), list(integer()), list(integer()), any()) -> any().
xa_air_ra_rpo_heads_loop_u(Stk, Blks, Nblks, Vis, Onstk, Heads) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Heads;
        false ->
            Top = al_car(Stk),
            RemStk = al_cdr(Stk),
            Bid = al_car(Top),
            RemSuccs = al_cdr(Top),
            case (RemSuccs =:= nil orelse RemSuccs =:= []) of
                true ->
                    xa_air_ra_rpo_heads_loop_u(
                        RemStk,
                        Blks,
                        Nblks,
                        Vis,
                        i64_vec_set(
                            Onstk,
                            (Bid bsr 5),
                            xa_air_ra_bm_andnot(al_at(Onstk, (Bid bsr 5)), al_wrap((1 bsl ((Bid band 31) band 63))))
                        ),
                        Heads
                    );
                false ->
                    S = al_car(RemSuccs),
                    Nstk = al_cons(al_cons(Bid, al_cdr(RemSuccs)), RemStk),
                    case ((S < 0) orelse (S >= Nblks)) of
                        true -> xa_air_ra_rpo_heads_loop_u(Nstk, Blks, Nblks, Vis, Onstk, Heads);
                        false -> case (not ((al_at(Onstk, (S bsr 5)) band al_wrap((1 bsl ((S band 31) band 63)))) =:= 0)) of
                            true -> D = xa_air_ra_rpo_hd_depth(Nstk, S),
                            Nh = xa_air_ra_rpo_mark_path(Nstk, S, D, Heads),
                            xa_air_ra_rpo_heads_loop_u(Nstk, Blks, Nblks, Vis, Onstk, Nh);
                            false -> case (not ((al_at(Vis, (S bsr 5)) band al_wrap((1 bsl ((S band 31) band 63)))) =:= 0)) of
                                true -> xa_air_ra_rpo_heads_loop_u(Nstk, Blks, Nblks, Vis, Onstk, Heads);
                                false -> xa_air_ra_rpo_heads_loop_u(
                                    al_cons(al_cons(S, al_at(al_at(Blks, S), 5)), Nstk),
                                    Blks,
                                    Nblks,
                                    i64_vec_set(Vis, (S bsr 5), (al_at(Vis, (S bsr 5)) bor al_wrap((1 bsl ((S band 31) band 63))))),
                                    i64_vec_set(Onstk, (S bsr 5), (al_at(Onstk, (S bsr 5)) bor al_wrap((1 bsl ((S band 31) band 63))))),
                                    Heads
                                )
                            end
                        end
                    end
            end
    end.

%% xa-air-ra-rpo-dfs-loop then xa-air-ra-rpo-unreached-loop over an in-place visited set `vis` (more than 60 blocks):
%% a finished traversal `rpo` is appended to `acc`, then the next unvisited block from `i` on starts another; returns
%% the whole order.
% local
% !unique: Vis: !i64-vec
% -spec xa_air_ra_rpo_dfs_all_u(any(), any(), any(), any(), any(), any(), list(integer()), any(), any()) -> any().
xa_air_ra_rpo_dfs_all_u(Stk, I, Blks, ColdV, Heads, Nblks, Vis, Rpo, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true ->
            Acc1 = case (Rpo =:= nil orelse Rpo =:= []) of
                true -> Acc;
                false -> xa_append_fast(Acc, Rpo)
            end,
            case (I >= Nblks) of
                true -> Acc1;
                false -> case ((al_at(Vis, (I bsr 5)) band al_wrap((1 bsl ((I band 31) band 63)))) =:= 0) of
                    true -> xa_air_ra_rpo_dfs_all_u(
                        [al_cons(I, xa_air_ra_rpo_order_succs(I, Blks, ColdV, Heads, Nblks))],
                        al_wrap((I + 1)),
                        Blks,
                        ColdV,
                        Heads,
                        Nblks,
                        i64_vec_set(Vis, (I bsr 5), (al_at(Vis, (I bsr 5)) bor al_wrap((1 bsl ((I band 31) band 63))))),
                        nil,
                        Acc1
                    );
                    false -> xa_air_ra_rpo_dfs_all_u(nil, al_wrap((I + 1)), Blks, ColdV, Heads, Nblks, Vis, nil, Acc1)
                end
            end;
        false ->
            Top = al_car(Stk),
            RemStk = al_cdr(Stk),
            Bid = al_car(Top),
            RemSuccs = al_cdr(Top),
            case (RemSuccs =:= nil orelse RemSuccs =:= []) of
                true -> xa_air_ra_rpo_dfs_all_u(RemStk, I, Blks, ColdV, Heads, Nblks, Vis, al_cons(Bid, Rpo), Acc);
                false ->
                    S = al_car(RemSuccs),
                    Nstk = al_cons(al_cons(Bid, al_cdr(RemSuccs)), RemStk),
                    case ((S >= 0) andalso
                        (S < Nblks) andalso
                        ((al_at(Vis, (S bsr 5)) band al_wrap((1 bsl ((S band 31) band 63)))) =:= 0)) of
                        true ->
                            xa_air_ra_rpo_dfs_all_u(
                                al_cons(al_cons(S, xa_air_ra_rpo_order_succs(S, Blks, ColdV, Heads, Nblks)), Nstk),
                                I,
                                Blks,
                                ColdV,
                                Heads,
                                Nblks,
                                i64_vec_set(Vis, (S bsr 5), (al_at(Vis, (S bsr 5)) bor al_wrap((1 bsl ((S band 31) band 63))))),
                                Rpo,
                                Acc
                            );
                        false -> xa_air_ra_rpo_dfs_all_u(Nstk, I, Blks, ColdV, Heads, Nblks, Vis, Rpo, Acc)
                    end
            end
    end.

%% xa-air-ra-rpo-order with the per-block cold predicates `cold-v` already computed (in-place visited and on-stack
%% sets above 60 blocks).
xa_air_ra_rpo_order_cv(Mfn, ColdV) ->
    Blks = al_at(Mfn, 3),
    Nblks = al_len(Blks),
    case (Nblks =:= 0) of
        true -> nil;
        false -> case (Nblks > 60) of
            true -> Heads = xa_air_ra_rpo_heads_loop_u(
                [al_cons(0, al_at(al_at(Blks, 0), 5))],
                Blks,
                Nblks,
                xa_air_ra_bset_u0(Nblks),
                xa_air_ra_bset_u0(Nblks),
                #{}
            ),
            S0 = xa_air_ra_rpo_order_succs(0, Blks, ColdV, Heads, Nblks),
            xa_air_ra_rpo_dfs_all_u(
                [al_cons(0, S0)],
                1,
                Blks,
                ColdV,
                Heads,
                Nblks,
                xa_air_ra_bset_u0(Nblks),
                nil,
                nil
            );
            false -> S00 = xa_air_ra_bset_add(xa_air_ra_bset_new(Nblks), 0),
            Heads_1 = xa_air_ra_rpo_heads_loop([al_cons(0, al_at(al_at(Blks, 0), 5))], Blks, Nblks, S00, S00, #{}),
            S0_1 = xa_air_ra_rpo_order_succs(0, Blks, ColdV, Heads_1, Nblks),
            Res0 = xa_air_ra_rpo_dfs_loop([al_cons(0, S0_1)], Blks, ColdV, Heads_1, Nblks, S00, nil),
            ReachRpo = al_cdr(Res0),
            AllRpo = xa_air_ra_rpo_unreached_loop(1, Nblks, Blks, ColdV, Heads_1, al_car(Res0), ReachRpo),
            AllRpo
        end
    end.

%% Fills `pv[b]` with the position of block `b` in the order `ord` (from position `k`); ids outside `pv` are skipped.
% local
% !unique: Pv: !i64-vec, -> !i64-vec
% -spec xa_air_ra_ld_pos_fill(any(), integer(), list(integer())) -> list(integer()).
xa_air_ra_ld_pos_fill(Ord, K, Pv) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> Pv;
        false ->
            B = al_car(Ord),
            xa_air_ra_ld_pos_fill(
                al_cdr(Ord),
                al_wrap((K + 1)),
                case ((B >= 0) andalso (B < al_len(Pv))) of
                    true -> i64_vec_set(Pv, B, K);
                    false -> Pv
                end
            )
    end.

%% Conses the retreating edges `(h . b)` of block `b` (position `bp`) to its successors `succs` onto `acc`.
xa_air_ra_ld_edges_succs(Succs, B, Bp, Posv, N, Acc) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> Acc;
        false ->
            S = al_car(Succs),
            xa_air_ra_ld_edges_succs(
                al_cdr(Succs),
                B,
                Bp,
                Posv,
                N,
                case ((S >= 0) andalso (S < N) andalso (al_at(Posv, S) >= 0) andalso (al_at(Posv, S) =< Bp)) of
                    true -> al_cons(al_cons(S, B), Acc);
                    false -> Acc
                end
            )
    end.

%% Retreating edges `(header . latch)` of the blocks of `ord`, consed onto `acc`.
xa_air_ra_ld_edges(Ord, Blks, Posv, N, Acc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> Acc;
        false ->
            B = al_car(Ord),
            xa_air_ra_ld_edges(
                al_cdr(Ord),
                Blks,
                Posv,
                N,
                xa_air_ra_ld_edges_succs(al_at(al_at(Blks, B), 5), B, al_at(Posv, B), Posv, N, Acc)
            )
    end.

%% Conses the predecessor entries `pv[base + k]` for `k` in [k, e) (xa-air-ra-liv-preds-pv) onto `stk`.
xa_air_ra_ld_preds(Pv, Base, K, E, Stk) ->
    case (K >= E) of
        true -> Stk;
        false -> xa_air_ra_ld_preds(Pv, Base, al_wrap((K + 1)), E, al_cons(al_at(Pv, al_wrap((Base + K))), Stk))
    end.

%% Natural-loop walk of header `h` (position `hp`) over the vector `dm` (`dm[b]`: depth, `dm[n + b]`: the last
%% header walk that reached b, plus one): pops `stk`, and a block first reached in this walk, not above h in the
%% order, gains one depth level and, unless it is h, pushes its predecessors (table `pv`).
% local
% !unique: Dm: !i64-vec, -> !i64-vec
% -spec xa_air_ra_ld_walk(any(), integer(), integer(), any(), any(), integer(), list(integer())) -> list(integer()).
xa_air_ra_ld_walk(Stk, H, Hp, Posv, Pv, N, Dm) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Dm;
        false ->
            B = al_car(Stk),
            case ((al_at(Dm, al_wrap((N + B))) =:= al_wrap((H + 1))) orelse (al_at(Posv, B) < Hp)) of
                true -> xa_air_ra_ld_walk(al_cdr(Stk), H, Hp, Posv, Pv, N, Dm);
                false ->
                    D = al_at(Dm, B),
                    xa_air_ra_ld_walk(
                        case (B =:= H) of
                            true -> al_cdr(Stk);
                            false -> xa_air_ra_ld_preds(Pv, al_wrap((2 * N)), xa_air_ra_lp_start(Pv, B), al_at(Pv, B), al_cdr(Stk))
                        end,
                        H,
                        Hp,
                        Posv,
                        Pv,
                        N,
                        i64_vec_set(i64_vec_set(Dm, al_wrap((N + B)), al_wrap((H + 1))), B, al_wrap((D + 1)))
                    )
            end
    end.

%% The leading latches of header `h` in the header-sorted edges `hl`, consed onto `acc`: `(latches . rest)`.
xa_air_ra_ld_latches(Hl, H, Acc) ->
    case ((is_list(Hl) andalso Hl =/= []) andalso (al_car(al_car(Hl)) =:= H)) of
        true -> xa_air_ra_ld_latches(al_cdr(Hl), H, al_cons(al_cdr(al_car(Hl)), Acc));
        false -> al_cons(Acc, Hl)
    end.

%% One natural-loop walk per header of the header-sorted retreating edges `hl`, started from its latches.
% local
% !unique: Dm: !i64-vec, -> !i64-vec
% -spec xa_air_ra_ld_groups(any(), any(), any(), integer(), list(integer())) -> list(integer()).
xa_air_ra_ld_groups(Hl, Posv, Pv, N, Dm) ->
    case (Hl =:= nil orelse Hl =:= []) of
        true -> Dm;
        false ->
            H = al_car(al_car(Hl)),
            G = xa_air_ra_ld_latches(Hl, H, [H]),
            xa_air_ra_ld_groups(
                al_cdr(G),
                Posv,
                Pv,
                N,
                xa_air_ra_ld_walk(al_car(G), H, al_at(Posv, H), Posv, Pv, N, Dm)
            )
    end.

%% Natural-loop nesting depth of every block of `blks` laid out in `ord`: an i64-vec whose slot b is block b's depth
%% (the slots past the block count are walk scratch), or nil when the order has no retreating edge (no loop).
xa_air_ra_loop_depths(Ord, Blks) ->
    N = al_len(Blks),
    Posv = xa_air_ra_ld_pos_fill(Ord, 0, al_vec(lists:duplicate(N, -1))),
    Hl = xa_air_ra_ld_edges(Ord, Blks, Posv, N, nil),
    case (Hl =:= nil orelse Hl =:= []) of
        true -> nil;
        false ->
            xa_air_ra_ld_groups(
                xa_air_ra_sort_car(Hl),
                Posv,
                xa_air_ra_liv_preds_pv(Blks, N),
                N,
                al_vec(lists:duplicate(al_wrap((2 * N)), 0))
            )
    end.

%% Block indices named by the `blk-ref` and `sw-arm` operands of `args` (`bm`: block name -> index), consed onto `acc`.
xa_air_ra_xc_refs(Args, Bm, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false ->
            A = al_car(Args),
            Tag = xa_air_v_op_tag(A),
            R = case (Tag =:= 'blk-ref') of
                true -> A;
                false -> case (Tag =:= 'sw-arm') of
                    true -> xa_air_v_op_arg2(A);
                    false -> nil
                end
            end,
            Id = case ((is_list(R) andalso R =/= []) andalso (xa_air_v_op_tag(R) =:= 'blk-ref')) of
                true -> maps:get(xa_air_v_op_arg1(R), Bm, nil);
                false -> nil
            end,
            xa_air_ra_xc_refs(
                al_cdr(Args),
                Bm,
                case (Id =:= nil orelse Id =:= []) of
                    true -> Acc;
                    false -> al_cons(Id, Acc)
                end
            )
    end.

%% True for the call ops x86-64 MIR turns into cold safepoints in a cold block (xa-be-x64-mir-cold-call).
xa_air_ra_xc_call_op_p(Op) ->
    ((Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "call.rt") orelse (Op =:= "call.clo")).

%% Scans instructions [i, n) of a block: `(vec refs ncalls region-p)`, the block references of their operands consed
%% onto `refs`, the number of calls added to `ncalls`, and whether a catch or arena region opens.
xa_air_ra_xc_scan(Insts, I, N, Bm, Refs, Ncalls, Region) ->
    case (I >= N) of
        true -> al_vec([Refs, Ncalls, Region]);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            CallP = xa_air_ra_xc_call_op_p(Op),
            xa_air_ra_xc_scan(
                Insts,
                al_wrap((I + 1)),
                N,
                Bm,
                xa_air_ra_xc_refs(xa_air_inst_args(Ins), Bm, Refs),
                case al_truthy(CallP) of
                    true -> al_wrap((Ncalls + 1));
                    false -> Ncalls
                end,
                case Region of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        ((Op =:= "h.catch.enter") orelse (Op =:= "h.arena.enter"))
                end
            )
    end.

%% `(vec succs calls region-p)` of AIR blocks [i, n): successor index lists (a superset of the CFG edges: every block
%% reference of the terminator and the instructions), per-block call counts (0 for a block ending in `trap` or
%% `unreachable`, whose calls never resume), and whether a region or handler exists.
xa_air_ra_xc_blocks(Blocks, I, N, Bm, Succs, Calls, Region) ->
    case (I >= N) of
        true -> al_vec([xa_air_list_to_vec(lists:reverse(Succs)), lists:reverse(Calls), Region]);
        false ->
            Blk = al_at(Blocks, I),
            Insts = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Sc = xa_air_ra_xc_scan(
                Insts,
                0,
                xa_air_v_ninsts(Insts),
                Bm,
                xa_air_ra_xc_refs(
                    case (Tm =:= nil orelse Tm =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Tm)
                    end,
                    Bm,
                    nil
                ),
                0,
                nil
            ),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "trap";
                false -> al_str(xa_air_term_op(Tm))
            end,
            TrapP = ((Top =:= "trap") orelse (Top =:= "unreachable")),
            Ba = xa_air_blk_attrs(Blk),
            xa_air_ra_xc_blocks(
                Blocks,
                al_wrap((I + 1)),
                N,
                Bm,
                al_cons(al_at(Sc, 0), Succs),
                al_cons(case al_truthy(TrapP) of
                    true -> 0;
                    false -> al_at(Sc, 1)
                end, Calls),
                case Region of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case al_at(Sc, 2) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case (is_list(Ba) andalso Ba =/= []) of
                                    true ->
                                        xa_air_v_has_attr_p(Ba, "handler");
                                    false -> nil
                                end
                        end
                end
            )
    end.

%% Adds block `b` to the predecessor list of each successor in `ss` (`preds`: index -> list, one entry per edge).
xa_air_ra_xc_add_preds(Ss, B, Preds) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Preds;
        false ->
            xa_air_ra_xc_add_preds(
                al_cdr(Ss),
                B,
                al_put(Preds, al_car(Ss), al_cons(B, maps:get(al_car(Ss), Preds, nil)))
            )
    end.

%% `(preds . degs)` of the successor vector `sv` from index i: predecessor lists and out-degrees by block index.
xa_air_ra_xc_preds(Sv, I, N, Preds, Degs) ->
    case (I >= N) of
        true -> al_cons(Preds, Degs);
        false ->
            xa_air_ra_xc_preds(
                Sv,
                al_wrap((I + 1)),
                N,
                xa_air_ra_xc_add_preds(al_at(Sv, I), I, Preds),
                al_put(Degs, I, xa_list_len(al_at(Sv, I)))
            )
    end.

%% Lowers the out-degree of every predecessor in `ps` and queues the ones left with none: `(degs . q)`.
xa_air_ra_xc_dec(Ps, Degs, Q) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(Degs, Q);
        false ->
            K = al_wrap((maps:get(al_car(Ps), Degs, nil) - 1)),
            xa_air_ra_xc_dec(
                al_cdr(Ps),
                al_put(Degs, al_car(Ps), K),
                case (K =:= 0) of
                    true -> al_cons(al_car(Ps), Q);
                    false -> Q
                end
            )
    end.

%% Peels from the successor-free blocks queued in `q` every block whose successors all peel: the result `b -> t` holds
%% exactly the blocks that reach no cycle (and so belong to no loop).
xa_air_ra_xc_peel(Q, Preds, Degs, Done) ->
    case (Q =:= nil orelse Q =:= []) of
        true -> Done;
        false -> case maps:is_key(al_car(Q), Done) of
            true -> xa_air_ra_xc_peel(al_cdr(Q), Preds, Degs, Done);
            false -> R = xa_air_ra_xc_dec(maps:get(al_car(Q), Preds, nil), Degs, al_cdr(Q)),
            xa_air_ra_xc_peel(al_cdr(R), Preds, al_car(R), al_put(Done, al_car(Q), true))
        end
    end.

%% Block indices in [i, n) whose out-degree in `degs` is 0 (`want-p`) or with no `done` entry (otherwise).
xa_air_ra_xc_pick(Degs, Done, WantP, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> case al_truthy(case al_truthy(WantP) of
            true -> (maps:get(I, Degs, nil) =:= 0);
            false -> (not maps:is_key(I, Done))
        end) of
            true -> xa_air_ra_xc_pick(Degs, Done, WantP, al_wrap((I + 1)), N, al_cons(I, Acc));
            false -> xa_air_ra_xc_pick(Degs, Done, WantP, al_wrap((I + 1)), N, Acc)
        end
    end.

%% Blocks reached from the worklist `wl` along the successor vector `sv`, added to `seen` (`b -> t`).
xa_air_ra_xc_reach(Wl, Sv, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Seen;
        false -> case maps:is_key(al_car(Wl), Seen) of
            true -> xa_air_ra_xc_reach(al_cdr(Wl), Sv, Seen);
            false -> xa_air_ra_xc_reach(
                xa_rev_prepend(al_at(Sv, al_car(Wl)), al_cdr(Wl)),
                Sv,
                al_put(Seen, al_car(Wl), true)
            )
        end
    end.

%% In-degree map `b -> k` of blocks [i, n) from the predecessor lists `preds`.
xa_air_ra_xc_indeg(Preds, I, N, M) ->
    case (I >= N) of
        true -> M;
        false -> xa_air_ra_xc_indeg(Preds, al_wrap((I + 1)), N, al_put(M, I, xa_list_len(maps:get(I, Preds, nil))))
    end.

%% Forward peel from the predecessor-free blocks queued in `q`: every block whose predecessors all peel. The result
%% `b -> t` holds exactly the blocks that no cycle reaches (the region ahead of every loop).
xa_air_ra_xc_fpeel(Q, Sv, Indeg, Acc) ->
    case (Q =:= nil orelse Q =:= []) of
        true -> Acc;
        false -> case maps:is_key(al_car(Q), Acc) of
            true -> xa_air_ra_xc_fpeel(al_cdr(Q), Sv, Indeg, Acc);
            false -> R = xa_air_ra_xc_dec(al_at(Sv, al_car(Q)), Indeg, al_cdr(Q)),
            xa_air_ra_xc_fpeel(al_cdr(R), Sv, al_car(R), al_put(Acc, al_car(Q), true))
        end
    end.

%% The worklist `ks` followed by the successors (in `sv`) of each of its blocks.
xa_air_ra_xc_with_succs(Ks, Sv, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xa_air_ra_xc_with_succs(
                al_cdr(Ks),
                Sv,
                al_cons(al_car(Ks), xa_rev_prepend(al_at(Sv, al_car(Ks)), Acc))
            )
    end.

%% Exit-region (`done`) blocks reached from the worklist `wl` along `sv` without leaving the exit region, added to `seen`.
xa_air_ra_xc_reach_in(Wl, Sv, Done, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Seen;
        false -> case (maps:is_key(al_car(Wl), Seen) orelse (not maps:is_key(al_car(Wl), Done))) of
            true -> xa_air_ra_xc_reach_in(al_cdr(Wl), Sv, Done, Seen);
            false -> xa_air_ra_xc_reach_in(
                xa_rev_prepend(al_at(Sv, al_car(Wl)), al_cdr(Wl)),
                Sv,
                Done,
                al_put(Seen, al_car(Wl), true)
            )
        end
    end.

%% Exit-region blocks some path from the entry reaches without passing a loop: those reached, inside the exit region,
%% from the blocks no cycle reaches (`preds`: predecessor lists, `sv`: successor vector).
xa_air_ra_xc_bypass(Sv, Preds, N, Done) ->
    Ahead = xa_air_ra_xc_fpeel(
        xa_air_ra_xc_pick(xa_air_ra_xc_indeg(Preds, 0, N, #{}), nil, true, 0, N, nil),
        Sv,
        xa_air_ra_xc_indeg(Preds, 0, N, #{}),
        #{}
    ),
    xa_air_ra_xc_reach_in(xa_air_ra_xc_with_succs(maps:keys(Ahead), Sv, nil), Sv, Done, #{}).

%% `(marks . ncalls)`: marks (`acc`: index -> t) each non-entry, not yet cold block of [i, n) with calls (`calls`, the
%% per-block counts from index i) that reaches no cycle (`done`) and is reached only through one (`seen` holds it,
%% `byp` does not), and their calls.
xa_air_ra_xc_cands(Blocks, I, N, Calls, Done, Seen, Byp, Acc, K) ->
    case (I >= N) of
        true -> al_cons(Acc, K);
        false ->
            Ba = xa_air_blk_attrs(al_at(Blocks, I)),
            Ok = ((I > 0) andalso
                (al_car(Calls) > 0) andalso
                maps:is_key(I, Done) andalso
                maps:is_key(I, Seen) andalso
                (not maps:is_key(I, Byp)) andalso
                (not ((is_list(Ba) andalso Ba =/= []) andalso al_truthy(xa_air_v_has_attr_p(Ba, "cold"))))),
            xa_air_ra_xc_cands(
                Blocks,
                al_wrap((I + 1)),
                N,
                al_cdr(Calls),
                Done,
                Seen,
                Byp,
                case al_truthy(Ok) of
                    true -> al_put(Acc, I, true);
                    false -> Acc
                end,
                case al_truthy(Ok) of
                    true -> al_wrap((K + al_car(Calls)));
                    false -> K
                end
            )
    end.

%% Adds the names of the (name type) entries `ps` (block parameters or instruction destinations) to the set `d`.
xa_air_ra_xc_name_set(Ps, D) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> D;
        false -> xa_air_ra_xc_name_set(al_cdr(Ps), al_put(D, xa_air_v_param_name(al_car(Ps)), true))
    end.

%% The set `d` plus every name defined in the `done` blocks of [i, n): the values the exit region computes itself.
xa_air_ra_xc_region_defs(Blocks, I, N, Done, D) ->
    case (I >= N) of
        true -> D;
        false -> case (not maps:is_key(I, Done)) of
            true -> xa_air_ra_xc_region_defs(Blocks, al_wrap((I + 1)), N, Done, D);
            false -> Insts = xa_air_blk_insts(al_at(Blocks, I)),
            xa_air_ra_xc_region_defs(
                Blocks,
                al_wrap((I + 1)),
                N,
                Done,
                xa_air_ra_xc_inst_defs(
                    Insts,
                    0,
                    xa_air_v_ninsts(Insts),
                    xa_air_ra_xc_name_set(xa_air_blk_params(al_at(Blocks, I)), D)
                )
            )
        end
    end.

%% The set `d` plus the destination names of instructions [i, n).
xa_air_ra_xc_inst_defs(Insts, I, N, D) ->
    case (I >= N) of
        true -> D;
        false ->
            xa_air_ra_xc_inst_defs(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_air_ra_xc_name_set(xa_air_inst_dsts(xa_air_v_inst_at(Insts, I)), D)
            )
    end.

%% True when a name of `vs` is a raw (neither `val` nor SIMD) value from outside the exit region; `dv` is `(defs .
%% valtbl)`, the names the region defines and the function's value table.
xa_air_ra_xc_any_out_p(Vs, Dv) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> nil;
        false -> case ((not maps:is_key(al_car(Vs), al_car(Dv))) andalso
            al_truthy(begin
                Ty = xa_air_v_val_type(al_car(Vs), al_cdr(Dv)),
                R = xa_air_ra_norm_rep(
                    case (Ty =:= nil orelse Ty =:= []) of
                        true -> "val";
                        false -> Ty
                    end
                ),
                (not ((R =:= "val") orelse (R =:= "simd")))
            end)) of
            true -> true;
            false -> xa_air_ra_xc_any_out_p(al_cdr(Vs), Dv)
        end
    end.

%% Index just past the first call among instructions [i, n), or n without one.
xa_air_ra_xc_after_call(Insts, I, N) ->
    case (I >= N) of
        true -> N;
        false -> case al_truthy(xa_air_ra_xc_call_op_p(al_str(xa_air_inst_op(xa_air_v_inst_at(Insts, I))))) of
            true -> al_wrap((I + 1));
            false -> xa_air_ra_xc_after_call(Insts, al_wrap((I + 1)), N)
        end
    end.

%% True when block `blk` reads a raw value from outside the exit region (`dv`, xa-air-ra-xc-any-out-p) from
%% instruction `i` on, or in its terminator.
xa_air_ra_xc_blk_out_p(Blk, I, Dv) ->
    Insts = xa_air_blk_insts(Blk),
    Tm = xa_air_blk_term(Blk),
    case xa_air_ra_xc_insts_out_p(Insts, I, xa_air_v_ninsts(Insts), Dv) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not (Tm =:= nil orelse Tm =:= [])) of
                true ->
                    xa_air_ra_xc_any_out_p(xa_air_v_term_vars(Tm), Dv);
                false -> nil
            end
    end.

%% True when an instruction of [i, n) reads a raw value from outside the exit region (`dv`).
xa_air_ra_xc_insts_out_p(Insts, I, N, Dv) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_air_ra_xc_any_out_p(xa_air_v_inst_vars(xa_air_v_inst_at(Insts, I)), Dv)) of
            true -> true;
            false -> xa_air_ra_xc_insts_out_p(Insts, al_wrap((I + 1)), N, Dv)
        end
    end.

%% True when an exit-region (`done`) block of the worklist `wl`, or one it reaches, reads a raw value from outside the
%% exit region (`dv`).
xa_air_ra_xc_reach_out_p(Wl, Blocks, Sv, Done, Dv, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> nil;
        false -> case (maps:is_key(al_car(Wl), Seen) orelse (not maps:is_key(al_car(Wl), Done))) of
            true -> xa_air_ra_xc_reach_out_p(al_cdr(Wl), Blocks, Sv, Done, Dv, Seen);
            false -> case al_truthy(xa_air_ra_xc_blk_out_p(al_at(Blocks, al_car(Wl)), 0, Dv)) of
                true -> true;
                false -> xa_air_ra_xc_reach_out_p(
                    xa_rev_prepend(al_at(Sv, al_car(Wl)), al_cdr(Wl)),
                    Blocks,
                    Sv,
                    Done,
                    Dv,
                    al_put(Seen, al_car(Wl), true)
                )
            end
        end
    end.

%% `(marks . ncalls)` restricted to the candidates `ks` (calls per block in the vector `cv`) after whose first call a
%% raw value from outside the exit region (`dv`) is read, in the block or in exit blocks it reaches.
xa_air_ra_xc_gainers(Ks, Blocks, Sv, Done, Dv, Cv, Acc, K) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Acc, K);
        false ->
            B = al_car(Ks),
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            G = case xa_air_ra_xc_blk_out_p(
                al_at(Blocks, B),
                xa_air_ra_xc_after_call(Insts, 0, xa_air_v_ninsts(Insts)),
                Dv
            ) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_ra_xc_reach_out_p(al_at(Sv, B), Blocks, Sv, Done, Dv, #{})
            end,
            xa_air_ra_xc_gainers(
                al_cdr(Ks),
                Blocks,
                Sv,
                Done,
                Dv,
                Cv,
                case al_truthy(G) of
                    true -> al_put(Acc, B, true);
                    false -> Acc
                end,
                case al_truthy(G) of
                    true -> al_wrap((K + al_at(Cv, B)));
                    false -> K
                end
            )
    end.

%% Blocks [i, n) as a vector, with "cold" added to the attributes of the blocks marked in `mk`.
xa_air_ra_xc_mark(Blocks, I, N, Mk, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, I),
            xa_air_ra_xc_mark(
                Blocks,
                al_wrap((I + 1)),
                N,
                Mk,
                al_cons(case maps:is_key(I, Mk) of
                    true ->
                        xa_air_mk_blk(
                            xa_air_blk_id(Blk),
                            xa_air_blk_name(Blk),
                            xa_air_blk_params(Blk),
                            xa_air_blk_insts(Blk),
                            xa_air_blk_term(Blk),
                            al_cons("cold", xa_air_blk_attrs(Blk))
                        );
                    false -> Blk
                end, Acc)
            )
    end.

%% True for the targets whose cold-block calls become cold safepoints: x86-64 when `r12` is pinned (the no-heap-regs twin
%% descriptors unpin it) and AArch64, whose no-heap-regs exclusion is per call (xa-be-a64-mir-cold-call).
xa_air_ra_tgt_cold_calls_p(Target) ->
    Nm = xa_air_ra_tgt_name(Target),
    case case (Nm =:= "x86-64") of true -> xa_air_ra_tgt_is_pinned_p(Target, "r12"); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (Nm =:= "aarch64")
    end.

%% `air-fn` with its loop-exit call blocks that gain marked `cold` (section 3c) on targets with cold-safepoint calls
%% (xa-air-ra-tgt-cold-calls-p), or `air-fn` itself when there are none, they hold more than 2 calls, or it has a
%% handler, catch or arena region.
xa_air_ra_xc_mark_exit_calls(AirFn, Target) ->
    Blocks = xa_air_fn_blocks(AirFn),
    N = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    case ((N < 2) orelse (not al_truthy(xa_air_ra_tgt_cold_calls_p(Target)))) of
        true -> AirFn;
        false ->
            Bi0 = xa_air_fn_blkidx(AirFn),
            Bmap = case (is_map(Bi0) andalso (al_len(Bi0) =:= N)) of
                true -> Bi0;
                false -> xa_air_ra_bridge_blk_map_loop(Blocks, 0, N, #{})
            end,
            case (not al_truthy(xa_air_opt_licm_has_retreat_p(Blocks, 0, N, Bmap))) of
                true -> AirFn;
                false ->
                    Bi = xa_air_ra_xc_blocks(Blocks, 0, N, Bmap, nil, nil, nil),
                    Pd = case al_truthy(al_at(Bi, 2)) of
                        true -> nil;
                        false -> xa_air_ra_xc_preds(al_at(Bi, 0), 0, N, #{}, #{})
                    end,
                    Done = case (Pd =:= nil orelse Pd =:= []) of
                        true -> nil;
                        false -> xa_air_ra_xc_peel(xa_air_ra_xc_pick(al_cdr(Pd), nil, true, 0, N, nil), al_car(Pd), al_cdr(Pd), #{})
                    end,
                    Cands = case ((Done =:= nil orelse Done =:= []) orelse (al_len(Done) =:= N)) of
                        true -> al_cons(#{}, 0);
                        false ->
                            xa_air_ra_xc_cands(
                                Blocks,
                                0,
                                N,
                                al_at(Bi, 1),
                                Done,
                                xa_air_ra_xc_reach(xa_air_ra_xc_pick(nil, Done, nil, 0, N, nil), al_at(Bi, 0), #{}),
                                xa_air_ra_xc_bypass(al_at(Bi, 0), al_car(Pd), N, Done),
                                #{},
                                0
                            )
                    end,
                    Mk = case (al_len(al_car(Cands)) =:= 0) of
                        true -> Cands;
                        false ->
                            xa_air_ra_xc_gainers(
                                maps:keys(al_car(Cands)),
                                Blocks,
                                al_at(Bi, 0),
                                Done,
                                al_cons(xa_air_ra_xc_region_defs(Blocks, 0, N, Done, #{}), xa_air_fn_valtbl(AirFn)),
                                xa_air_list_to_vec(al_at(Bi, 1)),
                                #{},
                                0
                            )
                    end,
                    case ((al_len(al_car(Mk)) =:= 0) orelse (al_cdr(Mk) > 2)) of
                        true -> AirFn;
                        false ->
                            xa_air_mk_fn(
                                xa_air_fn_name(AirFn),
                                xa_air_fn_params(AirFn),
                                xa_air_fn_rets(AirFn),
                                xa_air_fn_effects(AirFn),
                                xa_air_fn_caps(AirFn),
                                xa_air_ra_xc_mark(Blocks, 0, N, al_car(Mk), nil),
                                xa_air_fn_valtbl(AirFn),
                                xa_air_fn_valord(AirFn),
                                xa_air_fn_blkidx(AirFn),
                                xa_air_fn_attrs(AirFn)
                            )
                    end
            end
    end.

%% Copy-coalescing register hint (index) for `iv`: among the registers of its edge-copy partners (the sources copied
%% into this block parameter, then the parameters it is copied into) that `iv` fits in, the one held by the most
%% partners (each partner sharing it turns one edge copy into a self-move; a source live only up to its block's end-1
%% never meets the parameter's ranges); -1 when none qualifies.
xa_air_ra_lx_partner(Iv, Cmask, Active, Rs, S, Cm, LocMap, IdxM) ->
    Ein = xa_air_ra_iv_ein(Iv),
    Eout = xa_air_ra_iv_eout(Iv),
    case ((Ein =:= nil orelse Ein =:= []) andalso (Eout =:= nil orelse Eout =:= [])) of
        true -> -1;
        false ->
            Locs = case (Eout =:= nil orelse Eout =:= []) of
                true -> xa_air_ra_lx_partner_idxs(Ein, LocMap, IdxM, nil);
                false ->
                    xa_air_ra_lx_partner_idxs(
                        Eout,
                        LocMap,
                        IdxM,
                        case (Ein =:= nil orelse Ein =:= []) of
                            true -> nil;
                            false -> xa_air_ra_lx_partner_idxs(Ein, LocMap, IdxM, nil)
                        end
                    )
            end,
            case (Locs =:= nil orelse Locs =:= []) of
                true -> -1;
                false ->
                    Eligible = xa_air_ra_bm_andnot(Cmask, Cm),
                    case (Eligible =:= 0) of
                        true -> -1;
                        false -> case al_null(al_cdr(Locs)) of
                            true -> I = al_car(Locs),
                            case ((not ((Eligible band al_wrap((1 bsl (I band 63)))) =:= 0)) andalso
                                al_truthy(xa_air_ra_lx_fits_p(al_at(Active, I), Rs, S))) of
                                true -> I;
                                false -> -1
                            end;
                            false -> Counts = case al_null(al_nth(8, Locs)) of
                                true -> Locs;
                                false ->
                                    A = al_vec(lists:duplicate(al_len(Active), 0)),
                                    xa_air_ra_lx_partner_hist(Locs, A)
                            end,
                            xa_air_ra_lx_partner_best(lists:reverse(Locs), Counts, Eligible, Active, Rs, S, -1, 0)
                        end
                    end
            end
    end.

%% Prepends the register indices of the partners `ps` held in registers to `acc`.
xa_air_ra_lx_partner_idxs(Ps, LocMap, IdxM, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            L = maps:get(al_car(Ps), LocMap, nil),
            I = case is_list(L) of
                true -> maps:get(L, IdxM, nil);
                false -> nil
            end,
            xa_air_ra_lx_partner_idxs(
                al_cdr(Ps),
                LocMap,
                IdxM,
                case (I =:= nil orelse I =:= []) of
                    true -> Acc;
                    false -> al_cons(I, Acc)
                end
            )
    end.

%% Number of occurrences of register index `x` in a short partner list.
xa_air_ra_lx_count_eq(X, Xs, K) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> K;
        false -> case (X =:= al_car(Xs)) of
            true -> xa_air_ra_lx_count_eq(X, al_cdr(Xs), al_wrap((K + 1)));
            false -> xa_air_ra_lx_count_eq(X, al_cdr(Xs), K)
        end
    end.

%% Count a large fan-in once in a dense register-indexed histogram. The vector is unique while building it.
% local
% !unique: Counts: !i64-vec, -> !i64-vec
% -spec xa_air_ra_lx_partner_hist(any(), list(integer())) -> list(integer()).
xa_air_ra_lx_partner_hist(Ps, Counts) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Counts;
        false ->
            I = al_car(Ps),
            N = al_at(Counts, I),
            xa_air_ra_lx_partner_hist(al_cdr(Ps), i64_vec_set(Counts, I, al_wrap((N + 1))))
    end.

%% Visit only the first occurrence of each eligible register. A strict count comparison preserves
%% the original edge order as the tie breaker, including when some candidate registers do not fit.
xa_air_ra_lx_partner_best(Ps, All, Eligible, Active, Rs, S, Best, BestK) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Eligible =:= 0)) of
        true -> Best;
        false ->
            I = al_car(Ps),
            Bit = al_wrap((1 bsl (I band 63))),
            case ((Eligible band Bit) =:= 0) of
                true -> xa_air_ra_lx_partner_best(al_cdr(Ps), All, Eligible, Active, Rs, S, Best, BestK);
                false ->
                    K = case (is_list(All) andalso All =/= []) of
                        true -> xa_air_ra_lx_count_eq(I, All, 0);
                        false -> al_at(All, I)
                    end,
                    RestMask = al_wrap((Eligible - Bit)),
                    case ((K > BestK) andalso al_truthy(xa_air_ra_lx_fits_p(al_at(Active, I), Rs, S))) of
                        true -> xa_air_ra_lx_partner_best(al_cdr(Ps), All, RestMask, Active, Rs, S, I, K);
                        false -> xa_air_ra_lx_partner_best(al_cdr(Ps), All, RestMask, Active, Rs, S, Best, BestK)
                    end
            end
    end.

%% Key of the edge copy `dst <- src` in the edge-copy weight map (both vreg IDs below 2^24).
xa_air_ra_ecw_key(D, S) ->
    (al_wrap((D bsl 24)) bor S).

%% Adds weight `w` to every `(dst . src)` pair of `pairs` in the edge-copy weight map `m`.
xa_air_ra_ecw_pairs(Pairs, W, M) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> M;
        false ->
            K = xa_air_ra_ecw_key(al_car(al_car(Pairs)), al_cdr(al_car(Pairs))),
            C = maps:get(K, M, nil),
            xa_air_ra_ecw_pairs(
                al_cdr(Pairs),
                W,
                al_put(M, K, case (C =:= nil orelse C =:= []) of
                    true -> W;
                    false -> al_wrap((C + W))
                end)
            )
    end.

%% Adds the edge copies `ecs` (`(succ pairs)` entries of one block) at weight `w`.
xa_air_ra_ecw_ecs(Ecs, W, M) ->
    case (Ecs =:= nil orelse Ecs =:= []) of
        true -> M;
        false -> xa_air_ra_ecw_ecs(al_cdr(Ecs), W, xa_air_ra_ecw_pairs(al_nth(1, al_car(Ecs)), W, M))
    end.

%% Edge-copy weight map over the blocks of `ord` (loop depths `dv`): each copy weighs its source block's spill weight.
xa_air_ra_ecw_blks(Ord, Blks, Dv, M) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> M;
        false ->
            Blk = al_at(Blks, al_car(Ord)),
            xa_air_ra_ecw_blks(
                al_cdr(Ord),
                Blks,
                Dv,
                case al_null(al_at(Blk, 6)) of
                    true -> M;
                    false -> xa_air_ra_ecw_ecs(al_at(Blk, 6), xa_air_ra_w_blk_bw(Blk, al_car(Ord), Dv), M)
                end
            )
    end.

%% Extends linear-scan context `cx` with slot 14 (edge-copy weights), slot 15 (partner-before-tie flag on non-x86-64),
%% slots 16 and 17 (tie-children and edge-copy maps), and slot 18 (hot-end position excluding cold tail blocks for
%% active-range spill density).
xa_air_ra_lx_loop_cx(Cx, Target, Ord, Blks, BlkSpans, Nv, Ivs) ->
    case ((Nv >= 16777216) orelse (not al_truthy(xa_air_ra_has_any_ecs_p(Ord, Blks)))) of
        true -> Cx;
        false ->
            Ch = xa_air_ra_chain_maps(Ivs, #{}, #{}),
            al_vec([
                al_at(Cx, 0),
                al_at(Cx, 1),
                al_at(Cx, 2),
                al_at(Cx, 3),
                al_at(Cx, 4),
                al_at(Cx, 5),
                al_at(Cx, 6),
                al_at(Cx, 7),
                al_at(Cx, 8),
                al_at(Cx, 9),
                al_at(Cx, 10),
                al_at(Cx, 11),
                al_at(Cx, 12),
                al_at(Cx, 13),
                xa_air_ra_ecw_blks(Ord, Blks, xa_air_ra_loop_depths(Ord, Blks), #{}),
                (not (xa_air_ra_tgt_name(Target) =:= "x86-64")),
                al_car(Ch),
                al_cdr(Ch),
                xa_air_ra_hot_end(Ord, Blks, BlkSpans, -1)
            ])
    end.

%% `(children . eouts)` of the intervals `ivs`: vreg -> the vregs whose primary or commutative tie hint names it, and
%% vreg -> the block parameters it is edge-copied into (only for vregs with some).
xa_air_ra_chain_maps(Ivs, Ch, Eo) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> al_cons(Ch, Eo);
        false ->
            Iv = al_car(Ivs),
            Vid = al_at(Iv, 0),
            T0 = al_at(Iv, 7),
            T2 = xa_air_ra_iv_tied2(Iv),
            Ch1 = case is_number(T0) of
                true -> al_put(Ch, T0, al_cons(Vid, maps:get(T0, Ch, nil)));
                false -> Ch
            end,
            Ch2 = case (is_number(T2) andalso (not (T2 =:= T0))) of
                true -> al_put(Ch1, T2, al_cons(Vid, maps:get(T2, Ch1, nil)));
                false -> Ch1
            end,
            Out = xa_air_ra_iv_eout(Iv),
            xa_air_ra_chain_maps(
                al_cdr(Ivs),
                Ch2,
                case (Out =:= nil orelse Out =:= []) of
                    true -> Eo;
                    false -> al_put(Eo, Vid, Out)
                end
            )
    end.

%% Lookahead coalescing hint for `iv`: the register of the heaviest already-allocated block parameter reachable from `iv`
%% via tie hints and multi-hop edge-copy chains (breadth first, up to 12 visits) that `iv` fits in and is eligible; -1 if none.
xa_air_ra_lx_chain_partner(Iv, Cmask, Active, Rs, S, Cm, LocMap, IdxM, Cx) ->
    case (al_len(Cx) < 18) of
        true -> -1;
        false ->
            Eligible = xa_air_ra_bm_andnot(Cmask, Cm),
            case (Eligible =:= 0) of
                true -> -1;
                false -> xa_air_ra_lx_chain_partner_core(Iv, al_at(Iv, 0), Eligible, Active, Rs, S, LocMap, IdxM, Cx)
            end
    end.

%% Breadth-first walk of xa-air-ra-lx-chain-partner over queue `q` (then `nq`), skipping visited vregs in `seen`.
xa_air_ra_chain_walk(Q, Nq, Seen, K, Ch, Eo, Ecw, Eligible, Active, Rs, S, LocMap, IdxM) ->
    case (K =< 0) of
        true -> -1;
        false -> case (Q =:= nil orelse Q =:= []) of
            true -> case (Nq =:= nil orelse Nq =:= []) of
                true -> -1;
                false ->
                    xa_air_ra_chain_walk(
                        lists:reverse(Nq),
                        nil,
                        Seen,
                        K,
                        Ch,
                        Eo,
                        Ecw,
                        Eligible,
                        Active,
                        Rs,
                        S,
                        LocMap,
                        IdxM
                    )
            end;
            false -> case al_truthy(xa_air_ra_memq_int(al_car(Q), Seen)) of
                true -> xa_air_ra_chain_walk(al_cdr(Q), Nq, Seen, K, Ch, Eo, Ecw, Eligible, Active, Rs, S, LocMap, IdxM);
                false -> V = al_car(Q),
                Outs = maps:get(V, Eo, nil),
                R = xa_air_ra_chain_fit(Outs, V, Ecw, Eligible, Active, Rs, S, LocMap, IdxM, -1, 0),
                case (R >= 0) of
                    true -> R;
                    false ->
                        xa_air_ra_chain_walk(
                            al_cdr(Q),
                            xa_rev_prepend(maps:get(V, Ch, nil), xa_rev_prepend(Outs, Nq)),
                            al_cons(V, Seen),
                            al_wrap((K - 1)),
                            Ch,
                            Eo,
                            Ecw,
                            Eligible,
                            Active,
                            Rs,
                            S,
                            LocMap,
                            IdxM
                        )
                end
            end
        end
    end.

%% Heaviest eligible register held by an allocated parameter in `ps` (copied from `src`) that ranges `rs` fit in, or -1.
xa_air_ra_chain_fit(Ps, Src, Ecw, Eligible, Active, Rs, S, LocMap, IdxM, Best, BestW) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Best;
        false ->
            Q = al_car(Ps),
            L = maps:get(Q, LocMap, nil),
            I = case is_list(L) of
                true -> maps:get(L, IdxM, nil);
                false -> nil
            end,
            W0 = case (Ecw =:= nil orelse Ecw =:= []) of
                true -> 1;
                false -> maps:get(xa_air_ra_ecw_key(Q, Src), Ecw, nil)
            end,
            W = case (W0 =:= nil orelse W0 =:= []) of
                true -> 1;
                false -> W0
            end,
            case ((not (I =:= nil orelse I =:= [])) andalso
                (W > BestW) andalso
                (not ((Eligible band al_wrap((1 bsl (I band 63)))) =:= 0)) andalso
                al_truthy(xa_air_ra_lx_fits_p(al_at(Active, I), Rs, S))) of
                true -> xa_air_ra_chain_fit(al_cdr(Ps), Src, Ecw, Eligible, Active, Rs, S, LocMap, IdxM, I, W);
                false -> xa_air_ra_chain_fit(al_cdr(Ps), Src, Ecw, Eligible, Active, Rs, S, LocMap, IdxM, Best, BestW)
            end
    end.

%% True when the context ranks edge-copy partners above soft copy hints (xa-air-ra-lx-loop-cx slot 15).
xa_air_ra_lx_partner_first_p(Cx) ->
    case (al_len(Cx) > 15) of true -> al_at(Cx, 15); false -> nil end.

%% Edge-copy partner register (xa-air-ra-lx-partner-w) taken ahead of the tie hints, or -1: on AArch64 any partner
%% (xa-air-ra-lx-partner-first-p), elsewhere only a callee-saved one for an interval live across a call or cold
%% safepoint, which a caller-saved tie register would make the save plan store and reload around every such call.
xa_air_ra_lx_partner_pre(Iv, Cmask, Active, Rs, S, Cm, LocMap, IdxM, Cx) ->
    case al_truthy(xa_air_ra_lx_partner_first_p(Cx)) of
        true -> xa_air_ra_lx_partner_w(Iv, Cmask, Active, Rs, S, Cm, LocMap, IdxM, Cx);
        false -> case ((al_len(Cx) < 15) orelse (not al_truthy(xa_air_ra_iv_crosses_any_p(Iv)))) of
            true -> -1;
            false -> P = xa_air_ra_lx_partner_w(Iv, Cmask, Active, Rs, S, Cm, LocMap, IdxM, Cx),
            case ((P >= 0) andalso ((al_at(Cx, 10) band al_wrap((1 bsl (P band 63)))) =:= 0)) of
                true -> P;
                false -> -1
            end
        end
    end.

%% Adds weight `w` to register index `i` in the first-seen ordered `(idx . weight)` list `acc` (`out`: the entries
%% already passed, reversed), appending a new entry for an unseen index.
xa_air_ra_pw_bump(Acc, I, W, Out) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> xa_rev_prepend(Out, [al_cons(I, W)]);
        false -> case (al_car(al_car(Acc)) =:= I) of
            true -> xa_rev_prepend(Out, al_cons(al_cons(I, al_wrap((al_cdr(al_car(Acc)) + W))), al_cdr(Acc)));
            false -> xa_air_ra_pw_bump(al_cdr(Acc), I, W, al_cons(al_car(Acc), Out))
        end
    end.

%% Accumulates the eligible registers of the partners `ps` of `vid` with their edge weights (`in-p`: `ps` are the
%% sources copied into `vid`, else the parameters `vid` is copied into); a copy missing from `ecw` weighs 1.
xa_air_ra_pw_add(Ps, Vid, InP, LocMap, IdxM, Ecw, Eligible, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            Q = al_car(Ps),
            L = maps:get(Q, LocMap, nil),
            I = case is_list(L) of
                true -> maps:get(L, IdxM, nil);
                false -> nil
            end,
            xa_air_ra_pw_add(
                al_cdr(Ps),
                Vid,
                InP,
                LocMap,
                IdxM,
                Ecw,
                Eligible,
                case ((I =:= nil orelse I =:= []) orelse ((Eligible band al_wrap((1 bsl (I band 63)))) =:= 0)) of
                    true -> Acc;
                    false ->
                        W = maps:get(case al_truthy(InP) of
                    true -> xa_air_ra_ecw_key(Vid, Q);
                    false -> xa_air_ra_ecw_key(Q, Vid)
                end, Ecw, nil),
                        xa_air_ra_pw_bump(
                            Acc,
                            I,
                            case (W =:= nil orelse W =:= []) of
                                true -> 1;
                                false -> W
                            end,
                            nil
                        )
                end
            )
    end.

%% Heaviest register of the first-seen ordered `(idx . weight)` list `ws` that `rs` fits in (the earliest on ties),
%% or -1.
xa_air_ra_pw_best(Ws, Active, Rs, S, Best, BestW) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> Best;
        false -> case ((al_cdr(al_car(Ws)) > BestW) andalso
            al_truthy(xa_air_ra_lx_fits_p(al_at(Active, al_car(al_car(Ws))), Rs, S))) of
            true -> xa_air_ra_pw_best(al_cdr(Ws), Active, Rs, S, al_car(al_car(Ws)), al_cdr(al_car(Ws)));
            false -> xa_air_ra_pw_best(al_cdr(Ws), Active, Rs, S, Best, BestW)
        end
    end.

%% Edge-weighted copy-coalescing hint (register index) for `iv`: among the eligible registers of its allocated edge-copy
%% partners that it fits in, the one whose partners' copies carry the largest total edge weight (ties keep the
%% xa-air-ra-lx-partner order); xa-air-ra-lx-partner itself without a weight map; -1 when none qualifies.
xa_air_ra_lx_partner_w(Iv, Cmask, Active, Rs, S, Cm, LocMap, IdxM, Cx) ->
    Ecw = case (al_len(Cx) > 14) of
        true -> al_at(Cx, 14);
        false -> nil
    end,
    Ein = xa_air_ra_iv_ein(Iv),
    Eout = xa_air_ra_iv_eout(Iv),
    case ((Ein =:= nil orelse Ein =:= []) andalso (Eout =:= nil orelse Eout =:= [])) of
        true -> -1;
        false -> case (Ecw =:= nil orelse Ecw =:= []) of
            true -> xa_air_ra_lx_partner(Iv, Cmask, Active, Rs, S, Cm, LocMap, IdxM);
            false -> Eligible = xa_air_ra_bm_andnot(Cmask, Cm),
            Vid = al_at(Iv, 0),
            case (Eligible =:= 0) of
                true -> -1;
                false ->
                    Ws = xa_air_ra_pw_add(
                        Eout,
                        Vid,
                        nil,
                        LocMap,
                        IdxM,
                        Ecw,
                        Eligible,
                        xa_air_ra_pw_add(Ein, Vid, true, LocMap, IdxM, Ecw, Eligible, nil)
                    ),
                    xa_air_ra_pw_best(Ws, Active, Rs, S, -1, 0)
            end
        end
    end.

%% Free candidate (xa-air-ra-lx-pick-free) that avoids a fresh callee-saved register: when the first free candidate
%% is callee-saved (outside the caller mask, context slot 10) and not yet used (state slot 4), a free callee-saved
%% register already used by another interval (its prologue save is paid anyway) is taken instead. Interval candidates
%% are tried in their pool order, so caller-saved registers still come first and call-free leaf functions gain no
%% saves; -1 when no candidate is free.
%% Free candidate register index for `iv`, taking `used` mask directly (zero `st` boxing).
% -spec xa_air_ra_lx_pick_free_cs_u(any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_ra_lx_pick_free_cs_u(Cands, Active, Rs, S, Cm, Cx, Used, Vid) ->
    R = xa_air_ra_lx_pick_free(Cands, Active, Rs, S, Cm, al_at(Cx, 11), Vid),
    Bit = case (R < 0) of
        true -> 0;
        false -> al_wrap((1 bsl (R band 63)))
    end,
    case ((Bit =:= 0) orelse (not ((al_at(Cx, 10) band Bit) =:= 0)) orelse (not ((Used band Bit) =:= 0))) of
        true -> R;
        false ->
            R2 = xa_air_ra_lx_free_pass(
                Cands,
                Active,
                Rs,
                S,
                (Cm bor al_wrap((-1 - xa_air_ra_bm_andnot(Used, al_at(Cx, 10))))),
                nil,
                Vid
            ),
            case (R2 >= 0) of
                true -> R2;
                false -> R
            end
    end.

xa_air_ra_lx_pick_free_cs(Cands, Active, Rs, S, Cm, Cx, St, Vid) ->
    xa_air_ra_lx_pick_free_cs_u(Cands, Active, Rs, S, Cm, Cx, al_at(St, 4), Vid).

%% True when the AIR-L instruction `op dsts args` is an `f64` constant (`(l.bitcast (type f64) (i bits))`) that one
%% register instruction rebuilds on `tname`, cheaper than a stack reload: `+0.0` (all bits clear, never `-0.0`) on both
%% targets (x86-64 `pxor`, AArch64 `movi`) and on AArch64 every `fmov` 8-bit immediate (0.5, 1.0, -1.25, ...).
xa_air_ra_remat_f64_p(Op, Dsts, Args, Tname) ->
    case (Op =:= "l.bitcast") of
        true ->
            case (is_list(Dsts) andalso Dsts =/= []) of
                true ->
                    case al_null(al_cdr(Dsts)) of
                        true ->
                            case (al_str(al_nth(1, al_car(Dsts))) =:= "f64") of
                                true ->
                                    case (is_list(Args) andalso Args =/= []) of
                                        true ->
                                            case al_pairp(al_cdr(Args)) of
                                                true ->
                                                    case al_null(al_cdr(al_cdr(Args))) of
                                                        true ->
                                                            case al_pairp(al_car(Args)) of
                                                                true ->
                                                                    case (al_car(al_car(Args)) =:= 'imm-type') of
                                                                        true ->
                                                                            case al_pairp(al_cdr(al_car(Args))) of
                                                                                true ->
                                                                                    case (al_str(al_nth(1, al_car(Args))) =:= "f64") of
                                                                                        true ->
                                                                                            begin
                                                                                                B = al_nth(1, Args),
                                                                                                case (is_list(B) andalso B =/= []) of
                                                                                                    true ->
                                                                                                        case (al_car(B) =:= 'imm-i') of
                                                                                                            true ->
                                                                                                                case al_pairp(al_cdr(B)) of
                                                                                                                    true ->
                                                                                                                        begin
                                                                                                                            Bits = al_nth(1, B),
                                                                                                                            ((Bits =:= 0) orelse
                                                                                                                                ((Tname =:= "aarch64") andalso
                                                                                                                                    is_number(Bits) andalso
                                                                                                                                    (not is_float(Bits)) andalso
                                                                                                                                    (Bits >= 0) andalso
                                                                                                                                    (Bits < (4294967296 * 4294967296)) andalso
                                                                                                                                    (xa_be_a64_fmov_imm8(Bits) >= 0)))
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

%% The pre-allocation split set `split` (name -> t) without its `f64` constants (`defs`: name -> defining instruction)
%% unless `target` is x86-64: there an `f64` live across a call or safepoint always takes a stack slot, while AArch64
%% keeps it in a callee-saved FP register whose one save beats a rebuild at every use (a spill still triggers the
%% spill-driven retry, xa-air-ra-remat-fn).
xa_air_ra_remat_presplit_keep(Split, Defs, Target) ->
    case (xa_air_ra_tgt_name(Target) =:= "x86-64") of
        true -> Split;
        false -> xa_air_ra_remat_keep_val(maps:keys(Split), Defs, Split)
    end.

%% `split` without the names of `ks` whose definition in `defs` is not an `h.const`.
xa_air_ra_remat_keep_val(Ks, Defs, Split) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Split;
        false -> case (al_str(xa_air_inst_op(maps:get(al_car(Ks), Defs, nil))) =:= "h.const") of
            true -> xa_air_ra_remat_keep_val(al_cdr(Ks), Defs, Split);
            false -> xa_air_ra_remat_keep_val(al_cdr(Ks), Defs, maps:remove(al_car(Ks), Split))
        end
    end.

%% AArch64 coalescing preference kind of a single-def AIR-L op (first character after `l.` is `c`), in the encoding of
%% xa-air-ra-op-hint-kind: 3 (prefer the first operand's register, then the second's) for the three-address integer and
%% float ALU ops and 1 for the unary ones, so a value updated in a loop keeps its register when its old value dies at the
%% update and the backedge copy becomes a self-move; else 0. Only a preference: the operands need no tie.
xa_air_ra_a64_hint_kind(Op, C) ->
    case (C =:= 97) of
        true -> case ((Op =:= "l.add") orelse (Op =:= "l.and")) of
            true -> 3;
            false -> 0
        end;
        false -> case (C =:= 115) of
            true -> case ((Op =:= "l.sub") orelse (Op =:= "l.shl") orelse (Op =:= "l.shr") orelse (Op =:= "l.sar")) of
                true -> 3;
                false -> 0
            end;
            false -> case (C =:= 111) of
                true -> case (Op =:= "l.or") of
                    true -> 3;
                    false -> 0
                end;
                false -> case (C =:= 120) of
                    true -> case (Op =:= "l.xor") of
                        true -> 3;
                        false -> 0
                    end;
                    false -> case (C =:= 109) of
                        true -> case (Op =:= "l.mul") of
                            true -> 3;
                            false -> 0
                        end;
                        false -> case (C =:= 110) of
                            true -> case ((Op =:= "l.not") orelse (Op =:= "l.neg")) of
                                true -> 1;
                                false -> 0
                            end;
                            false -> case (C =:= 102) of
                                true -> case ((Op =:= "l.fadd") orelse
                                    (Op =:= "l.fsub") orelse
                                    (Op =:= "l.fmul") orelse
                                    (Op =:= "l.fdiv") orelse
                                    (Op =:= "l.fmin") orelse
                                    (Op =:= "l.fmax")) of
                                    true -> 3;
                                    false -> 0
                                end;
                                false -> 0
                            end
                        end
                    end
                end
            end
        end
    end.

%% AIR-L remat fixture: `+0.0` and `fmov`-immediate `f64` constants (k of them past the first two) live across two calls.
xa_air_ra_bs_remat_f64_src(K) ->
    ("(func rm_f64 ((x val) (w f64)) -> (f64) (attrs (effects read write alloc move hp trap div)) " ++ "(block entry ((x val) (w f64)) (= (z0 f64) (l.bitcast (type f64) (i 0))) " ++ "(= (z1 f64) (l.bitcast (type f64) (i 4607182418800017408))) " ++ xa_air_ra_bs_rf64_defs(0, K, "") ++ "(= (r1 val) (call g x)) (= (a0 f64) (l.fadd w z0)) (= (r2 val) (call g r1)) (= (b0 f64) (l.fmul a0 z1)) " ++ xa_air_ra_bs_rf64_uses(0, K, "") ++ "(= (c f64) (l.fadd b" ++ al_str(K) ++ " z0)) (ret c)))").

%% Definitions `q<i> = 0.5 * (i + 2)` (exact `fmov` immediates for i < 14) for i in [i, k).
xa_air_ra_bs_rf64_defs(I, K, Acc) ->
    case (I >= K) of
        true -> Acc;
        false ->
            xa_air_ra_bs_rf64_defs(
                al_wrap((I + 1)),
                K,
                (Acc ++ "(= (q" ++ al_str(I) ++ " f64) (l.bitcast (type f64) (i " ++ al_str(xa_air_ra_bs_rf64_bits(I)) ++ "))) ")
            )
    end.

%% IEEE-754 bits of `0.5 * (i + 2)` for 0 <= i < 14 (1.0 through 7.5).
xa_air_ra_bs_rf64_bits(I) ->
    al_nth(I, [
    4607182418800017408,
    4609434218613702656,
    4611686018427387904,
    4612811918334230528,
    4613937818241073152,
    4615063718147915776,
    4616189618054758400,
    4617315517961601024,
    4617878467915022336,
    4618441417868443648,
    4619004367821864960,
    4619567317775286272,
    4620130267728707584,
    4620693217682128896
]).

%% Uses `b<i+1> = b<i> + q<i>` after the calls for i in [i, k).
xa_air_ra_bs_rf64_uses(I, K, Acc) ->
    case (I >= K) of
        true -> Acc;
        false ->
            xa_air_ra_bs_rf64_uses(
                al_wrap((I + 1)),
                K,
                (Acc ++ "(= (b" ++ al_str(al_wrap((I + 1))) ++ " f64) (l.fadd b" ++ al_str(I) ++ " q" ++ al_str(I) ++ ")) ")
            )
    end.

%% True when no rematerializable `f64` constant of the final function `fn1` (allocation `ra1` of `mfn1`) lives in a
%% stack slot.
xa_air_ra_bs_rf64_none_left_p(Fn1, Mfn1, Ra1, Target) ->
    Sc = xa_air_ra_remat_scan_blks(
        xa_air_fn_blocks(Fn1),
        0,
        al_len(xa_air_fn_blocks(Fn1)),
        xa_air_ra_tgt_name(Target),
        #{},
        #{}
    ),
    (al_len(xa_air_ra_remat_spilled(
    al_at(Mfn1, 2),
    0,
    al_len(al_at(Mfn1, 2)),
    xa_air_ra_res_loc_map(Ra1),
    al_nth(0, Sc),
    #{},
    #{}
)) =:= 0).

%% One target's `f64` remat check through the backend allocation `rm` (xa-be-x64-ra-remat / xa-be-a64-ra-remat):
%% the function was split, the frame is strictly smaller than the unsplit allocation's, the post-RA checker accepts it
%% and no cheap `f64` constant is left in a stack slot.
xa_air_ra_bs_rf64_ok_p(AirFn, Mir0, Rm, Target) ->
    Ra0 = xa_air_ra_allocate(al_nth(0, Mir0), Target),
    Mfn1 = al_nth(0, al_nth(1, Rm)),
    Ra1 = al_nth(2, Rm),
    case (not (al_nth(0, Rm) =:= AirFn)) of
        true ->
            case (xa_air_ra_res_total_frame_bytes(Ra1) < xa_air_ra_res_total_frame_bytes(Ra0)) of
                true ->
                    case (not al_null(al_car(xa_air_ra_check_result(Mfn1, Target, Ra1)))) of
                        true ->
                            xa_air_ra_bs_rf64_none_left_p(al_nth(0, Rm), Mfn1, Ra1, Target);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Bench-suite group: x86-64 splits `+0.0` across calls before allocation (no callee-saved FP register), AArch64 keeps
%% the two-constant fixture in callee-saved FP registers (unsplit) and rematerializes the spilled `fmov` immediates of
%% the 12-constant fixture by the spill-driven retry, both with a clean post-RA check and a smaller frame.
xa_air_ra_bs_remat_f64(Tx64, Ta64) ->
    F0 = al_cdr(xa_air_parse_func(al_car(xa_std_parse_lisp(xa_air_ra_bs_remat_f64_src(0))))),
    F12 = al_cdr(xa_air_parse_func(al_car(xa_std_parse_lisp(xa_air_ra_bs_remat_f64_src(12))))),
    case al_truthy(xa_air_ra_bs_rf64_ok_p(
        F0,
        xa_be_x64_build_mir(F0, Tx64),
        xa_be_x64_ra_remat(F0, nil, true, Tx64, nil),
        Tx64
    )) of
        true ->
            case (xa_air_ra_remat_presplit(F0, Ta64) =:= F0) of
                true ->
                    xa_air_ra_bs_rf64_ok_p(
                        F12,
                        xa_be_a64_build_mir_with_scan(F12, Ta64, nil),
                        xa_be_a64_ra_remat(F12, nil, true, Ta64, nil),
                        Ta64
                    );
                false -> nil
            end;
        false -> nil
    end.

%% AIR-L loop-coalescing fixture 1: four `val` accumulators updated through raw arithmetic and re-tagged with
%% `l.fix.word`, so every update can stay in its loop parameter's register.
xa_air_ra_bs_lc_src1() ->
    ("(func lc ((n val) (i val) (a val) (b val) (c val)) -> (val) (attrs (effects div)) " ++ "(block entry ((n val) (i val) (a val) (b val) (c val)) (jump hd i a b c)) " ++ "(block hd ((i1 val) (a1 val) (b1 val) (c1 val)) (attrs loop-header) " ++ "(= (li i64) (l.val.bits i1)) (= (ln i64) (l.val.bits n)) (= (k b1) (l.lt li ln)) (br k body ex)) " ++ "(block body () (= (la i64) (l.val.bits a1)) (= (lb i64) (l.val.bits b1)) (= (lc i64) (l.val.bits c1)) " ++ "(= (ni i64) (l.add li (i 8))) (= (na i64) (l.add la li)) (= (nb i64) (l.xor lb (i 16))) " ++ "(= (nc i64) (l.sub lc (i 24))) (= (vc val) (l.fix.word nc) (attr tag0 t)) " ++ "(= (vb val) (l.fix.word nb) (attr tag0 t)) (= (va val) (l.fix.word na) (attr tag0 t)) " ++ "(= (vi val) (l.fix.word ni) (attr tag0 t)) (jump hd vi va vb vc)) " ++ "(block ex () (= (r1 i64) (l.val.bits a1)) (= (r2 i64) (l.val.bits b1)) (= (r3 i64) (l.add r1 r2)) " ++ "(= (r val) (l.fix.word r3)) (ret r)))").

%% AIR-L loop-coalescing fixture 2: a loop join whose parameter is fed by a hot fast path and two cold runtime calls (both
%% results in the return register), so the edge weights, not the partner count, steer the parameter to the hot value.
xa_air_ra_bs_lc_src2() ->
    ("(func lj ((n val) (i val) (a val)) -> (val) (attrs (effects read write alloc move hp trap div)) " ++ "(block entry ((n val) (i val) (a val)) (jump hd i a)) " ++ "(block hd ((i1 val) (a1 val)) (attrs loop-header) " ++ "(= (li i64) (l.val.bits i1)) (= (ln i64) (l.val.bits n)) (= (k b1) (l.lt li ln)) (br k body ex)) " ++ "(block body () (= (la i64) (l.val.bits a1)) (= (sh i64) (l.shl la (i 1))) (= (ov b1) (l.lt sh la)) " ++ "(br ov cold1 chk)) " ++ "(block chk () (= (z b1) (l.eq sh (i 0))) (br z cold2 hot)) " ++ "(block hot () (= (vf val) (l.fix.word sh) (attr tag0 t)) (jump join vf)) " ++ "(block cold1 () (attrs cold) (= (vb val) (call.rt (sym rt_i64_to_val) sh)) (jump join vb)) " ++ "(block cold2 () (attrs cold) (= (vc val) (call.rt (sym rt_i64_to_val) la)) (jump join vc)) " ++ "(block join ((p val)) (= (lp i64) (l.val.bits p)) (= (na i64) (l.and lp (i 65528))) " ++ "(= (ni i64) (l.add li (i 8))) (= (va val) (l.fix.word na) (attr tag0 t)) " ++ "(= (vi val) (l.fix.word ni) (attr tag0 t)) (jump hd vi va)) " ++ "(block ex () (ret a1)))").

%% True when the vregs named `a` and `b` share one register in the backend allocation `rm` (`(air-fn mir-res ra-res)`).
xa_air_ra_bs_lc_same_p(Rm, A, B) ->
    Vmap = al_nth(1, al_nth(1, Rm)),
    Lm = xa_air_ra_res_loc_map(al_nth(2, Rm)),
    La = maps:get(xa_air_ra_vmap_get(Vmap, A), Lm, nil),
    (is_list(La) andalso (La =:= maps:get(xa_air_ra_vmap_get(Vmap, B), Lm, nil))).

%% One target's loop-coalescing check of the backend allocation `rm` of a fixture: the post-RA checker accepts it,
%% the allocator sees the loop, the hot loop blocks need at most `max-movs` register moves and (when `a` is a name) vregs `a` and `b` share a register.
xa_air_ra_bs_lc_ok_p(Rm, Target, MaxMovs, A, B) ->
    Mfn = al_nth(0, al_nth(1, Rm)),
    Res = al_nth(2, Rm),
    case (not al_null(al_car(xa_air_ra_check_result(Mfn, Target, Res)))) of
        true ->
            case (not al_null(xa_air_ra_loop_depths(xa_air_ra_res_order(Res), al_at(Mfn, 3)))) of
                true ->
                    case (al_nth(1, xa_air_ra_loop_stats_res(Mfn, Res, xa_air_ra_ls_fw(Rm, Target))) =< MaxMovs) of
                        true ->
                            case (A =:= nil orelse A =:= []) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_air_ra_bs_lc_same_p(Rm, A, B)
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Bench-suite group: the loop accumulators of fixture 1 keep their registers across the backedge (x86-64: only the
%% induction update, whose old value is still read, moves; AArch64: one move), and the join parameter of fixture 2
%% shares the hot path's register (the moves go to the cold call edges) on both targets.
xa_air_ra_bs_loop_coalesce(Tx64, Ta64) ->
    F1 = al_cdr(xa_air_parse_func(al_car(xa_std_parse_lisp(xa_air_ra_bs_lc_src1())))),
    F2 = al_cdr(xa_air_parse_func(al_car(xa_std_parse_lisp(xa_air_ra_bs_lc_src2())))),
    case al_truthy(xa_air_ra_bs_lc_ok_p(xa_be_x64_ra_remat(F1, nil, true, Tx64, nil), Tx64, 2, nil, nil)) of
        true ->
            case al_truthy(xa_air_ra_bs_lc_ok_p(xa_be_a64_ra_remat(F1, nil, true, Ta64, nil), Ta64, 1, nil, nil)) of
                true ->
                    case al_truthy(xa_air_ra_bs_lc_ok_p(xa_be_x64_ra_remat(F2, nil, true, Tx64, nil), Tx64, 2, "p", "sh")) of
                        true ->
                            xa_air_ra_bs_lc_ok_p(xa_be_a64_ra_remat(F2, nil, true, Ta64, nil), Ta64, 4, "p", "sh");
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Loop depth of block `b` under the depth vector `dv` (nil: no loop), 0 for a cold block.
xa_air_ra_ls_depth(Blks, Dv, B) ->
    case ((Dv =:= nil orelse Dv =:= []) orelse al_truthy(al_at(al_at(Blks, B), 2))) of
        true -> 0;
        false -> al_at(Dv, B)
    end.

%% `(total . in-loop)` edge-copy moves of the resolved parallel copies `pcs` (`(bid succ movs)` entries).
xa_air_ra_ls_edge_movs(Pcs, Blks, Dv, Tot, Lp) ->
    case (Pcs =:= nil orelse Pcs =:= []) of
        true -> al_cons(Tot, Lp);
        false ->
            Pc = al_car(Pcs),
            K = xa_list_len(al_nth(2, Pc)),
            InP = ((xa_air_ra_ls_depth(Blks, Dv, al_nth(0, Pc)) > 0) andalso
                (xa_air_ra_ls_depth(Blks, Dv, al_nth(1, Pc)) > 0)),
            xa_air_ra_ls_edge_movs(
                al_cdr(Pcs),
                Blks,
                Dv,
                al_wrap((Tot + K)),
                case al_truthy(InP) of
                    true -> al_wrap((Lp + K));
                    false -> Lp
                end
            )
    end.

%% Operands of `opnds` whose vreg lives in a stack slot of `loc-map`, added to `acc`.
xa_air_ra_ls_slot_opnds(Opnds, LocMap, Acc) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> Acc;
        false ->
            xa_air_ra_ls_slot_opnds(
                al_cdr(Opnds),
                LocMap,
                case al_truthy(xa_air_ra_any_slot_p(maps:get(al_at(al_car(Opnds), 1), LocMap, nil))) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% Register moves operand constraints of `opnds` (uses, or defs with uses `uses`) need under `loc-map`: a fixed
%% register other than the location, or a tied def away from its source.
xa_air_ra_ls_con_movs(Opnds, Uses, LocMap, Acc) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> Acc;
        false ->
            O = al_car(Opnds),
            Con = al_at(O, 2),
            Loc = maps:get(al_at(O, 1), LocMap, nil),
            K = case (not (is_list(Con) andalso Con =/= [])) of
                true -> 0;
                false -> case (al_car(Con) =:= fixed) of
                    true -> case (Loc =:= al_nth(1, Con)) of
                        true -> 0;
                        false -> 1
                    end;
                    false -> case ((al_car(Con) =:= tied) andalso
                        is_number(al_nth(1, Con)) andalso
                        (al_nth(1, Con) < xa_list_len(Uses))) of
                        true -> case (Loc =:= maps:get(al_at(al_nth(al_nth(1, Con), Uses), 1), LocMap, nil)) of
                            true -> 0;
                            false -> 1
                        end;
                        false -> 0
                    end
                end
            end,
            xa_air_ra_ls_con_movs(al_cdr(Opnds), Uses, LocMap, al_wrap((Acc + K)))
    end.

%% 1 when the single-def re-typing instruction `mi` (lowered to a register move) moves between two different
%% locations under `lx` = `#(loc-map fw)`, else 0. An `l.fix.word` counts when `fw` is t (x86-64: two-address, so a
%% different destination costs a move) or holds its def (AArch64: a proven tag makes it a plain move, else one `and`).
xa_air_ra_ls_copy_mov(Mi, Lx) ->
    Op = al_at(Mi, 0),
    Uses = al_at(Mi, 1),
    Defs = al_at(Mi, 2),
    Lm = al_at(Lx, 0),
    Fw = al_at(Lx, 1),
    case ((is_list(Uses) andalso Uses =/= []) andalso
        al_null(al_cdr(Uses)) andalso
        (is_list(Defs) andalso Defs =/= []) andalso
        al_null(al_cdr(Defs)) andalso
        (al_truthy(xa_air_ra_copy_op_p(Op)) orelse
            ((Op =:= "l.fix.word") andalso
                ((Fw =:= true) orelse
                    ((not (Fw =:= nil orelse Fw =:= [])) andalso maps:is_key(al_at(al_car(Defs), 1), Fw))))) andalso
        (not (maps:get(al_at(al_car(Uses), 1), Lm, nil) =:= maps:get(al_at(al_car(Defs), 1), Lm, nil)))) of
        true -> 1;
        false -> 0
    end.

%% `(moves . slot-refs)` of the instructions `minsts[i..n)` added to `acc`: constraint and copy moves, and stack-slot
%% operand references (`lx` as in xa-air-ra-ls-copy-mov).
xa_air_ra_ls_slot_insts(Minsts, I, N, Lx, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Mi = al_at(Minsts, I),
            Uses = al_at(Mi, 1),
            Defs = al_at(Mi, 2),
            Lm = al_at(Lx, 0),
            Mv = al_wrap((xa_air_ra_ls_copy_mov(Mi, Lx) + xa_air_ra_ls_con_movs(Defs, Uses, Lm, xa_air_ra_ls_con_movs(Uses, Uses, Lm, 0)))),
            xa_air_ra_ls_slot_insts(
                Minsts,
                al_wrap((I + 1)),
                N,
                Lx,
                al_cons(al_wrap((al_car(Acc) + Mv)), xa_air_ra_ls_slot_opnds(Defs, Lm, xa_air_ra_ls_slot_opnds(Uses, Lm, al_cdr(Acc))))
            )
    end.

%% `(moves . slot-refs)` (xa-air-ra-ls-slot-insts) inside the hot loop blocks of `ord`.
xa_air_ra_ls_slot_refs(Ord, Blks, Dv, Lx, Acc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> Acc;
        false ->
            B = al_car(Ord),
            xa_air_ra_ls_slot_refs(
                al_cdr(Ord),
                Blks,
                Dv,
                Lx,
                case (xa_air_ra_ls_depth(Blks, Dv, B) > 0) of
                    true ->
                        Mis = al_at(al_at(Blks, B), 4),
                        xa_air_ra_ls_slot_insts(Mis, 0, al_len(Mis), Lx, Acc);
                    false -> Acc
                end
            )
    end.

%% Execution-weighted move cost of an allocation: every edge-copy move, constraint or copy move and stack-slot operand
%% reference of `ord`'s blocks times its block's spill weight (xa-air-ra-w-blk-bw), with edge copies `pcs`.
xa_air_ra_ls_wcost(Ord, Blks, Dv, Lx, Pcs, Acc) ->
    case (is_list(Pcs) andalso Pcs =/= []) of
        true -> Pc = al_car(Pcs),
        xa_air_ra_ls_wcost(
            Ord,
            Blks,
            Dv,
            Lx,
            al_cdr(Pcs),
            al_wrap((Acc + al_wrap((xa_list_len(al_nth(2, Pc)) * xa_air_ra_w_blk_bw(al_at(Blks, al_nth(0, Pc)), al_nth(0, Pc), Dv)))))
        );
        false -> case (Ord =:= nil orelse Ord =:= []) of
            true -> Acc;
            false -> B = al_car(Ord),
            Blk = al_at(Blks, B),
            Mis = al_at(Blk, 4),
            R = xa_air_ra_ls_slot_insts(Mis, 0, al_len(Mis), Lx, al_cons(0, 0)),
            xa_air_ra_ls_wcost(
                al_cdr(Ord),
                Blks,
                Dv,
                Lx,
                nil,
                al_wrap((Acc + al_wrap((al_wrap((al_car(R) + al_cdr(R))) * xa_air_ra_w_blk_bw(Blk, B, Dv)))))
            )
        end
    end.

%% Vreg IDs (under the MIR name map `vmap`) of the `l.fix.word` definitions of `insts[i..n)` with a proven tag
%% (`tag0`), added to `m`.
xa_air_ra_ls_tag0_insts(Insts, I, N, Vmap, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            Vid = case ((al_str(xa_air_inst_op(Ins)) =:= "l.fix.word") andalso
                (is_list(Dsts) andalso Dsts =/= []) andalso
                al_truthy(xa_be_a64_attr_flag_p(xa_air_inst_attrs(Ins), "tag0"))) of
                true -> xa_air_ra_vmap_get(Vmap, al_nth(0, al_car(Dsts)));
                false -> nil
            end,
            xa_air_ra_ls_tag0_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Vmap,
                case is_number(Vid) of
                    true -> al_put(M, Vid, true);
                    false -> M
                end
            )
    end.

%% xa-air-ra-ls-tag0-insts over every block of `blocks` from `b`.
xa_air_ra_ls_tag0(Blocks, B, Vmap, M) ->
    case (B >= al_len(Blocks)) of
        true -> M;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_ra_ls_tag0(
                Blocks,
                al_wrap((B + 1)),
                Vmap,
                xa_air_ra_ls_tag0_insts(Insts, 0, al_len(Insts), Vmap, M)
            )
    end.

%% Number of vregs `vregs[i..n)` placed in a stack slot.
xa_air_ra_ls_n_slots(Vregs, I, N, LocMap, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_ra_ls_n_slots(
                Vregs,
                al_wrap((I + 1)),
                N,
                LocMap,
                case al_truthy(xa_air_ra_any_slot_p(maps:get(al_at(al_at(Vregs, I), 0), LocMap, nil))) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% Statistics `(edge-movs loop-movs loop-slot-refs slots callee-saves frame-bytes wcost)` of allocation `res` of `mfn`
%% (MIR-level estimates: an instruction may count both a copy and a constraint move, and an operand per reference):
%% all edge-copy moves; the register moves inside hot loop blocks (their outgoing edge copies, unmet fixed and tied
%% constraints and re-typing copies between two registers); the stack-slot operand references there (reloads and spill
%% stores); the stack-slot vregs; the callee-saved registers saved; the frame size; the weighted cost xa-air-ra-ls-wcost
%% (`fw`: the `l.fix.word` move rule of xa-air-ra-ls-copy-mov).
xa_air_ra_loop_stats_res(Mfn, Res, Fw) ->
    Blks = al_at(Mfn, 3),
    Vregs = al_at(Mfn, 2),
    Ord = xa_air_ra_res_order(Res),
    Dv = xa_air_ra_loop_depths(Ord, Blks),
    Lm = xa_air_ra_res_loc_map(Res),
    Lx = al_vec([Lm, Fw]),
    Em = xa_air_ra_ls_edge_movs(xa_air_ra_res_parcopies(Res), Blks, Dv, 0, 0),
    Sr = xa_air_ra_ls_slot_refs(Ord, Blks, Dv, Lx, al_cons(0, 0)),
    [
        al_car(Em),
        al_wrap((al_cdr(Em) + al_car(Sr))),
        al_cdr(Sr),
        xa_air_ra_ls_n_slots(Vregs, 0, al_len(Vregs), Lm, 0),
        al_wrap((xa_list_len(xa_air_ra_res_saved_roots(Res)) + al_wrap((xa_list_len(xa_air_ra_res_saved_rawsave(Res)) + xa_list_len(xa_air_ra_res_saved_fpsave(Res)))))),
        xa_air_ra_res_total_frame_bytes(Res),
        xa_air_ra_ls_wcost(Ord, Blks, Dv, Lx, xa_air_ra_res_parcopies(Res), 0)
    ].

%% Per-target statistics of AIR-L function `fn` through the backend rematerializing allocations.
xa_air_ra_loop_stats_fn(Fn, Tx, Ta) ->
    Rx = xa_be_x64_ra_remat(Fn, nil, nil, Tx, nil),
    Ra = xa_be_a64_ra_remat(Fn, nil, nil, Ta, nil),
    [
        xa_air_fn_name(Fn),
        al_cons(x64, xa_air_ra_loop_stats_res(al_nth(0, al_nth(1, Rx)), al_nth(2, Rx), xa_air_ra_ls_fw(Rx, Tx))),
        al_cons(a64, xa_air_ra_loop_stats_res(al_nth(0, al_nth(1, Ra)), al_nth(2, Ra), xa_air_ra_ls_fw(Ra, Ta)))
    ].

%% The `l.fix.word` move rule (xa-air-ra-ls-copy-mov) of the backend allocation `rm` (`(air-fn mir-res ra-res)`) on
%% `target`: t on x86-64, else the proven-tag definitions of its final function.
xa_air_ra_ls_fw(Rm, Target) ->
    case (xa_air_ra_tgt_name(Target) =:= "x86-64") of
        true -> true;
        false -> xa_air_ra_ls_tag0(xa_air_fn_blocks(al_nth(0, Rm)), 0, al_nth(1, al_nth(1, Rm)), #{})
    end.

%% Statistics of the `func` forms of `forms` whose names do not start with `xa-` (the embedded standard library).
xa_air_ra_loop_stats_forms(Forms, Tx, Ta, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Forms)) andalso
            (xa_air_ident_str(al_car(al_car(Forms))) =:= "func") andalso
            (not al_truthy(xa_air_ra_parcopy_starts_with_p(xa_air_ident_str(al_nth(1, al_car(Forms))), "xa-")))) of
            true -> Pr = xa_air_parse_func(al_car(Forms)),
            xa_air_ra_loop_stats_forms(
                al_cdr(Forms),
                Tx,
                Ta,
                al_cons(case al_truthy(al_car(Pr)) of
                    true -> xa_air_ra_loop_stats_fn(al_cdr(Pr), Tx, Ta);
                    false -> [xa_air_ident_str(al_nth(1, al_car(Forms))), error, al_cdr(Pr)]
                end, Acc)
            );
            false -> xa_air_ra_loop_stats_forms(al_cdr(Forms), Tx, Ta, Acc)
        end
    end.

%% `--call xa-air-ra-loop-stats --aln-file-arg <air-l>`: per-function loop allocation statistics of an AIR-L module
%% dump (`alien --emit-air-l`, or bare `func` forms), one `(name (x64 ...) (a64 ...))` entry each (fields as
%% xa-air-ra-loop-stats-res), or `(name error msg)` for a function that does not parse.
xa_air_ra_loop_stats(Forms) ->
    Fs = case ((is_list(Forms) andalso Forms =/= []) andalso
        al_pairp(al_car(Forms)) andalso
        (xa_air_ident_str(al_car(al_car(Forms))) =:= "air-module")) of
        true -> al_cdr(al_car(Forms));
        false -> case (is_list(Forms) andalso Forms =/= []) of
            true -> Forms;
            false -> nil
        end
    end,
    xa_air_ra_loop_stats_forms(Fs, xa_air_ra_target_x64(), xa_air_ra_target_a64(), nil).

%% Updates `(child . depth)` in alist `al` to keep the maximum enclosing loop depth for `child`.
% local
xa_air_ra_rpo_alist_max(Al, Child, Depth, Acc) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> al_cons(al_cons(Child, Depth), Acc);
        false -> case (al_car(al_car(Al)) =:= Child) of
            true -> xa_rev_prepend(
                Acc,
                al_cons(al_cons(Child, case (Depth > al_cdr(al_car(Al))) of
                    true -> Depth;
                    false -> al_cdr(al_car(Al))
                end), al_cdr(Al))
            );
            false -> xa_air_ra_rpo_alist_max(al_cdr(Al), Child, Depth, al_cons(al_car(Al), Acc))
        end
    end.

%% Marks every `(parent -> child)` DFS-path edge from backedge source down to loop header `hd` with `hd`'s depth.
% local
xa_air_ra_rpo_mark_path(Frames, Hd, Depth, Heads) ->
    case ((Frames =:= nil orelse Frames =:= []) orelse
        (Depth =< 0) orelse
        (al_car(al_car(Frames)) =:= Hd) orelse
        al_null(al_cdr(Frames))) of
        true -> Heads;
        false -> Child = al_car(al_car(Frames)),
        Parent = al_car(al_car(al_cdr(Frames))),
        Cur = maps:get(Parent, Heads, nil),
        xa_air_ra_rpo_mark_path(
            al_cdr(Frames),
            Hd,
            Depth,
            al_put(Heads, Parent, xa_air_ra_rpo_alist_max(Cur, Child, Depth, nil))
        )
    end.

%% Inserts successor `s` (of loop depth `ds`) into `acc` sorted stably by ascending loop depth.
% local
xa_air_ra_rpo_ins_depth(S, Ds, Al, Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(al_cons(S, Acc));
        false -> case (Ds < xa_air_ra_rpo_edge_depth(al_car(Xs), Al)) of
            true -> xa_rev_prepend(Acc, al_cons(S, Xs));
            false -> xa_air_ra_rpo_ins_depth(S, Ds, Al, al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Sorts hot successors stably by ascending innermost loop depth (outer/exit first in DFS -> inner body first in RPO).
% local
xa_air_ra_rpo_sort_hot(Ss, Al, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Acc;
        false ->
            S = al_car(Ss),
            xa_air_ra_rpo_sort_hot(
                al_cdr(Ss),
                Al,
                xa_air_ra_rpo_ins_depth(S, xa_air_ra_rpo_edge_depth(S, Al), Al, Acc, nil)
            )
    end.

%% Builds full per-register occupancy lists `(end . (ranges . iv))` from all register-assigned intervals in `ivs`.
xa_air_ra_lx_refill_occ(Ivs, LocMap, IdxM, Occ) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> Occ;
        false ->
            Iv = al_car(Ivs),
            S = al_at(Iv, 2),
            Loc = case (S < 0) of
                true -> nil;
                false -> maps:get(al_at(Iv, 0), LocMap, nil)
            end,
            I = case is_list(Loc) of
                true -> maps:get(Loc, IdxM, nil);
                false -> nil
            end,
            xa_air_ra_lx_refill_occ(
                al_cdr(Ivs),
                LocMap,
                IdxM,
                case (I =:= nil orelse I =:= []) of
                    true -> Occ;
                    false -> vec_set(Occ, I, al_cons([al_at(Iv, 3) | al_cons(xa_air_ra_iv_ranges(Iv), Iv)], al_at(Occ, I)))
                end
            )
    end.

%% Tags each spilled interval with negated spill weight so `xa-air-ra-sort-car` orders heaviest spills first.
% local
xa_air_ra_lx_refill_tag(Spills, Wm, Acc) ->
    case (Spills =:= nil orelse Spills =:= []) of
        true -> xa_air_ra_sort_car(Acc);
        false ->
            Iv = al_car(Spills),
            xa_air_ra_lx_refill_tag(
                al_cdr(Spills),
                Wm,
                al_cons(al_cons(al_wrap((0 - xa_air_ra_iv_weight(al_at(Iv, 0), Wm))), Iv), Acc)
            )
    end.

%% Picks the first register in `cands` present in `elig` whose full occupancy list in `occ` does not meet `rs`, or -1.
% local
% -spec xa_air_ra_lx_refill_pick(any(), integer(), any(), any()) -> integer().
xa_air_ra_lx_refill_pick(Cands, Elig, Occ, Rs) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> -1;
        false ->
            R = al_car(Cands),
            case ((not ((Elig band al_wrap((1 bsl (R band 63)))) =:= 0)) andalso
                al_truthy(xa_air_ra_lx_fits_all_p(al_at(Occ, R), Rs))) of
                true -> R;
                false -> xa_air_ra_lx_refill_pick(al_cdr(Cands), Elig, Occ, Rs)
            end
    end.

%% Retries spilled intervals against full occupancy after eviction freed earlier holes (preferring zero-new-save regs).
% local
% -spec xa_air_ra_lx_refill_loop(any(), any(), any(), any(), integer(), any()) -> any().
xa_air_ra_lx_refill_loop(Pairs, Cx, LocMap, Occ, Used, Rem) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> [LocMap, Rem, Used, Occ];
        false ->
            P = al_car(Pairs),
            W = al_wrap((0 - al_car(P))),
            Iv = al_cdr(P),
            S = al_at(Iv, 2),
            Code0 = case (S < 0) of
                true -> nil;
                false -> xa_air_ra_lx_cand_code(Iv, al_at(Cx, 3))
            end,
            case (Code0 =:= nil orelse Code0 =:= []) of
                true -> xa_air_ra_lx_refill_loop(al_cdr(Pairs), Cx, LocMap, Occ, Used, al_cons(Iv, Rem));
                false ->
                    Rs = xa_air_ra_iv_ranges(Iv),
                    Rp = al_at(Cx, 12),
                    ValP = (Code0 =:= 1),
                    Hot = case al_truthy(ValP) of
                        true ->
                            case (not (Rp =:= nil orelse Rp =:= [])) of
                                true ->
                                    xa_air_ra_raw_hot_p(Rp, Rs);
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Code = case al_truthy(Hot) of
                        true -> 9;
                        false -> Code0
                    end,
                    Cands = al_at(al_at(Cx, 6), Code),
                    Pmask = al_at(Cx, 7),
                    Cmask = case al_truthy(Hot) of
                        true -> al_at(Pmask, 1);
                        false -> case (al_truthy(ValP) andalso maps:is_key(xa_air_ra_iv_class(Iv), al_at(Cx, 13))) of
                            true -> xa_air_ra_bm_andnot(al_at(Pmask, 1), al_at(Pmask, 0));
                            false -> al_at(Pmask, Code)
                        end
                    end,
                    Elig = xa_air_ra_bm_andnot(Cmask, xa_air_ra_lx_clob_mask(Iv, Cx)),
                    Elig1 = (Elig band (al_at(Cx, 10) bor Used)),
                    Fi = xa_air_ra_lx_cand_idx(al_at(Iv, 6), al_at(Cx, 5), Elig1),
                    Tl = case al_null(al_at(Iv, 7)) of
                        true -> nil;
                        false -> maps:get(al_at(Iv, 7), LocMap, nil)
                    end,
                    Ti = case is_list(Tl) of
                        true -> xa_air_ra_lx_cand_idx(Tl, al_at(Cx, 5), Elig1);
                        false -> -1
                    end,
                    Pi = case (Elig1 =:= 0) of
                        true -> -1;
                        false -> xa_air_ra_lx_partner_w(Iv, Elig1, Occ, Rs, S, 0, LocMap, al_at(Cx, 5), Cx)
                    end,
                    R0 = case ((Fi >= 0) andalso al_truthy(xa_air_ra_lx_fits_all_p(al_at(Occ, Fi), Rs))) of
                        true -> Fi;
                        false -> case ((Ti >= 0) andalso al_truthy(xa_air_ra_lx_fits_all_p(al_at(Occ, Ti), Rs))) of
                            true -> Ti;
                            false -> case (Pi >= 0) of
                                true -> Pi;
                                false -> case (not (Elig1 =:= 0)) of
                                    true -> xa_air_ra_lx_refill_pick(Cands, Elig1, Occ, Rs);
                                    false -> -1
                                end
                            end
                        end
                    end,
                    R = case ((R0 < 0) andalso (W >= 40) andalso (not (Elig =:= Elig1))) of
                        true -> xa_air_ra_lx_refill_pick(Cands, Elig, Occ, Rs);
                        false -> R0
                    end,
                    case (R < 0) of
                        true -> xa_air_ra_lx_refill_loop(al_cdr(Pairs), Cx, LocMap, Occ, Used, al_cons(Iv, Rem));
                        false ->
                            xa_air_ra_lx_refill_loop(
                                al_cdr(Pairs),
                                Cx,
                                al_put(LocMap, al_at(Iv, 0), al_at(al_at(Cx, 4), R)),
                                vec_set(Occ, R, al_cons([al_at(Iv, 3) | al_cons(Rs, Iv)], al_at(Occ, R))),
                                (Used bor al_wrap((1 bsl (R band 63)))),
                                Rem
                            )
                    end
            end
    end.

%% Post-scan spill refill and edge-copy recoalescing: refills spills freed by eviction and recoalesces edge-copy
%% intervals into already-used partner registers (running recoalesce-only when eviction did not run and edges exist).
xa_air_ra_lx_refill_spills(SortedIvs, Cx, St) ->
    Spills = al_at(St, 2),
    Wm = al_at(St, 3),
    case ((Spills =:= nil orelse Spills =:= []) orelse (is_tuple(Wm) andalso element(1, Wm) =:= al_vec)) of
        true ->
            case (al_len(Cx) > 16) of
                true -> xa_air_ra_lx_recoal_only(SortedIvs, Cx, St);
                false -> St
            end;
        false ->
            N = al_len(al_at(Cx, 4)),
            Occ = xa_air_ra_lx_refill_occ(
                SortedIvs,
                al_at(St, 0),
                al_at(Cx, 5),
                xa_air_list_to_vec(xa_air_ra_lx_nils(N, nil))
            ),
            Hk = xa_air_ra_lx_refill_split(xa_air_ra_lx_refill_tag(Spills, Wm, nil), 256, nil),
            Res0 = xa_air_ra_lx_refill_loop(al_car(Hk), Cx, al_at(St, 0), Occ, al_at(St, 4), nil),
            Res = [
                al_nth(0, Res0),
                xa_air_ra_lx_refill_rest(al_cdr(Hk), al_nth(1, Res0)),
                al_nth(2, Res0),
                al_nth(3, Res0)
            ],
            Lm1 = xa_air_ra_lx_recoal_loop(SortedIvs, Cx, al_nth(0, Res), al_nth(3, Res), al_nth(2, Res)),
            al_vec([Lm1, al_at(St, 1), al_nth(1, Res), Wm, al_nth(2, Res), al_at(St, 5)])
    end.

%% True when AIR-L instruction `ins` is an x86-64 RIP-relative global constant (`imm-t`, `imm-sym`, or empty `imm-str`).
% local
xa_air_ra_remat_rip_p(Ins) ->
    case (not (Ins =:= nil orelse Ins =:= [])) of
        true ->
            case (al_str(xa_air_inst_op(Ins)) =:= "h.const") of
                true ->
                    begin
                        Args = xa_air_inst_args(Ins),
                        case (is_list(Args) andalso Args =/= []) of
                            true ->
                                case al_pairp(al_car(Args)) of
                                    true ->
                                        begin
                                            Tag = al_car(al_car(Args)),
                                            ((Tag =:= 'imm-t') orelse (Tag =:= 'imm-sym') orelse (Tag =:= 'imm-str'))
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when any name in `ks` maps in `defs` to a RIP-relative global constant.
% local
xa_air_ra_remat_any_rip_p(Ks, Defs) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_ra_remat_rip_p(maps:get(al_car(Ks), Defs, nil))) of
            true -> true;
            false -> xa_air_ra_remat_any_rip_p(al_cdr(Ks), Defs)
        end
    end.

%% Drops all RIP-relative global constants from `split` (preserving immediates and f64 zero).
% local
xa_air_ra_remat_drop_rips(Ks, Defs, Split) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Split;
        false -> case al_truthy(xa_air_ra_remat_rip_p(maps:get(al_car(Ks), Defs, nil))) of
            true -> xa_air_ra_remat_drop_rips(al_cdr(Ks), Defs, maps:remove(al_car(Ks), Split));
            false -> xa_air_ra_remat_drop_rips(al_cdr(Ks), Defs, Split)
        end
    end.

%% Increments use counts in `cnts` for every variable in `vns` present in `rips`.
% local
xa_air_ra_remat_bump_uses(Vns, Rips, Cnts) ->
    case (Vns =:= nil orelse Vns =:= []) of
        true -> Cnts;
        false ->
            Vn = al_car(Vns),
            xa_air_ra_remat_bump_uses(
                al_cdr(Vns),
                Rips,
                case maps:is_key(Vn, Rips) of
                    true ->
                        C = maps:get(Vn, Cnts, nil),
                        al_put(Cnts, Vn, case (C =:= nil orelse C =:= []) of
                    true -> 1;
                    false -> al_wrap((C + 1))
                end);
                    false -> Cnts
                end
            )
    end.

%% Counts uses of RIP-relative candidates across instructions `i..n` of one block.
% local
% -spec xa_air_ra_remat_cnt_insts(any(), integer(), integer(), any(), any()) -> any().
xa_air_ra_remat_cnt_insts(Insts, I, N, Rips, Cnts) ->
    case (I >= N) of
        true -> Cnts;
        false ->
            xa_air_ra_remat_cnt_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Rips,
                xa_air_ra_remat_bump_uses(
                    xa_air_ra_remat_all_vars(xa_air_inst_args(al_at(Insts, I)), nil),
                    Rips,
                    Cnts
                )
            )
    end.

%% Counts uses of RIP-relative candidates across blocks `b..nb`.
% local
% -spec xa_air_ra_remat_cnt_blks(any(), integer(), integer(), any(), any()) -> any().
xa_air_ra_remat_cnt_blks(Blocks, B, Nb, Rips, Cnts) ->
    case (B >= Nb) of
        true -> Cnts;
        false ->
            Blk = al_at(Blocks, B),
            Is = xa_air_blk_insts(Blk),
            C1 = xa_air_ra_remat_cnt_insts(Is, 0, al_len(Is), Rips, Cnts),
            Tm = xa_air_blk_term(Blk),
            xa_air_ra_remat_cnt_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Rips,
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> C1;
                    false -> xa_air_ra_remat_bump_uses(xa_air_ra_remat_all_vars(xa_air_term_args(Tm), nil), Rips, C1)
                end
            )
    end.

%% Drops RIP-relative candidates from `split` whose use count in `cnts` exceeds `max-uses`.
% local
% -spec xa_air_ra_remat_prune_rip_uses(any(), any(), any(), integer(), any()) -> any().
xa_air_ra_remat_prune_rip_uses(Ks, Defs, Cnts, MaxUses, Split) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Split;
        false -> case (al_truthy(xa_air_ra_remat_rip_p(maps:get(al_car(Ks), Defs, nil))) andalso
            al_truthy(begin
                C = maps:get(al_car(Ks), Cnts, nil),
                ((not (C =:= nil orelse C =:= [])) andalso (C > MaxUses))
            end)) of
            true -> xa_air_ra_remat_prune_rip_uses(al_cdr(Ks), Defs, Cnts, MaxUses, maps:remove(al_car(Ks), Split));
            false -> xa_air_ra_remat_prune_rip_uses(al_cdr(Ks), Defs, Cnts, MaxUses, Split)
        end
    end.

%% Filters `split` for x86-64 pre-allocation splitting: keeps RIP-relative symbol/t constants only in loop-free
%% functions and with at most 3 uses (preventing loop-sinking and code bloat while freeing callee-saved roots across calls).
xa_air_ra_remat_presplit_keep_blks(Split, Defs, Target, AirFn) ->
    case (not (xa_air_ra_tgt_name(Target) =:= "x86-64")) of
        true -> xa_air_ra_remat_keep_val(maps:keys(Split), Defs, Split);
        false ->
            Ks = maps:keys(Split),
            case (not al_truthy(xa_air_ra_remat_any_rip_p(Ks, Defs))) of
                true -> Split;
                false ->
                    Blocks = xa_air_fn_blocks(AirFn),
                    Nb = al_len(Blocks),
                    Bi0 = xa_air_fn_blkidx(AirFn),
                    Bmap = case (is_map(Bi0) andalso (al_len(Bi0) =:= Nb)) of
                        true -> Bi0;
                        false -> xa_air_ra_bridge_blk_map_loop(Blocks, 0, Nb, #{})
                    end,
                    case al_truthy(xa_air_opt_licm_has_retreat_p(Blocks, 0, Nb, Bmap)) of
                        true -> xa_air_ra_remat_drop_rips(Ks, Defs, Split);
                        false ->
                            xa_air_ra_remat_prune_rip_uses(
                                Ks,
                                Defs,
                                xa_air_ra_remat_cnt_blks(Blocks, 0, Nb, Split, #{}),
                                3,
                                Split
                            )
                    end
            end
    end.

%% True when `op dsts args` is a spilled-only rematerializable `i64` constant `(l.add (i K) (i 0))` (any 64-bit `K` on
%% x86-64 via single-insn `mov`/`movabs`; 16-bit single-insn `movz`/`movn` range on AArch64).
xa_air_ra_remat_i64_p(Op, Dsts, Args, Tname) ->
    case (Op =:= "l.add") of
        true ->
            case (is_list(Dsts) andalso Dsts =/= []) of
                true ->
                    case al_null(al_cdr(Dsts)) of
                        true ->
                            case (al_str(al_nth(1, al_car(Dsts))) =:= "i64") of
                                true ->
                                    case (is_list(Args) andalso Args =/= []) of
                                        true ->
                                            case al_pairp(al_cdr(Args)) of
                                                true ->
                                                    case al_null(al_cdr(al_cdr(Args))) of
                                                        true ->
                                                            case al_pairp(al_car(Args)) of
                                                                true ->
                                                                    case (al_car(al_car(Args)) =:= 'imm-i') of
                                                                        true ->
                                                                            case al_pairp(al_cdr(al_car(Args))) of
                                                                                true ->
                                                                                    case al_pairp(al_nth(1, Args)) of
                                                                                        true ->
                                                                                            case (al_car(al_nth(1, Args)) =:= 'imm-i') of
                                                                                                true ->
                                                                                                    case al_pairp(al_cdr(al_nth(1, Args))) of
                                                                                                        true ->
                                                                                                            case (al_nth(1, al_nth(1, Args)) =:= 0) of
                                                                                                                true ->
                                                                                                                    begin
                                                                                                                        K = al_nth(1, al_car(Args)),
                                                                                                                        (is_number(K) andalso
                                                                                                                            (not is_float(K)) andalso
                                                                                                                            ((Tname =:= "x86-64") orelse ((K >= -65536) andalso (K < 65536))))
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

%% True when `ins` is a wide 64-bit `i64` constant (needs 10-byte `movabs` on x86-64).
% local
xa_air_ra_remat_wide_i64_p(Ins) ->
    case (not (Ins =:= nil orelse Ins =:= [])) of
        true ->
            case (al_str(xa_air_inst_op(Ins)) =:= "l.add") of
                true ->
                    begin
                        Args = xa_air_inst_args(Ins),
                        case (is_list(Args) andalso Args =/= []) of
                            true ->
                                case al_pairp(al_car(Args)) of
                                    true ->
                                        case (al_car(al_car(Args)) =:= 'imm-i') of
                                            true ->
                                                begin
                                                    K = al_nth(1, al_car(Args)),
                                                    ((K < -2147483648) orelse (K >= 2147483648))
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
    end.

%% Drops wide 64-bit `i64` constants with more than `max-uses` uses from `split` to avoid code bloat.
% local
% -spec xa_air_ra_remat_prune_wide_i64(any(), any(), any(), integer(), any()) -> any().
xa_air_ra_remat_prune_wide_i64(Ks, Defs, Cnts, MaxUses, Split) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Split;
        false -> case (al_truthy(xa_air_ra_remat_wide_i64_p(maps:get(al_car(Ks), Defs, nil))) andalso
            al_truthy(begin
                C = maps:get(al_car(Ks), Cnts, nil),
                ((not (C =:= nil orelse C =:= [])) andalso (C > MaxUses))
            end)) of
            true -> xa_air_ra_remat_prune_wide_i64(al_cdr(Ks), Defs, Cnts, MaxUses, maps:remove(al_car(Ks), Split));
            false -> xa_air_ra_remat_prune_wide_i64(al_cdr(Ks), Defs, Cnts, MaxUses, Split)
        end
    end.

%% True when any key of `ks` maps in `defs` to a wide 64-bit `i64` constant.
% local
xa_air_ra_remat_any_wide_i64_p(Ks, Defs) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_ra_remat_wide_i64_p(maps:get(al_car(Ks), Defs, nil))) of
            true -> true;
            false -> xa_air_ra_remat_any_wide_i64_p(al_cdr(Ks), Defs)
        end
    end.

%% Prunes high-fanout wide 64-bit `i64` constants (> 8 uses) from spill-driven rematerialization set `split`.
% -spec xa_air_ra_remat_filter_i64(any(), integer(), any(), any()) -> any().
xa_air_ra_remat_filter_i64(Blocks, Nb, Defs, Split) ->
    Ks = maps:keys(Split),
    case (not al_truthy(xa_air_ra_remat_any_wide_i64_p(Ks, Defs))) of
        true -> Split;
        false ->
            xa_air_ra_remat_prune_wide_i64(
                Ks,
                Defs,
                xa_air_ra_remat_cnt_blks(Blocks, 0, Nb, Split, #{}),
                8,
                Split
            )
    end.

%% Builds a map `vid -> t` for intervals in `ivs` that cross a call or safepoint.
% local
xa_air_ra_rvb_cross_map(Ivs, M) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> M;
        false ->
            Iv = al_car(Ivs),
            xa_air_ra_rvb_cross_map(
                al_cdr(Ivs),
                case al_truthy(xa_air_ra_iv_crosses_any_p(Iv)) of
                    true -> al_put(M, al_at(Iv, 0), true);
                    false -> M
                end
            )
    end.

%% Collects x86-64 GPR-resident `val` regs (`rm`), `i64` GPR/crossing-`'spill` locs (`vloc`), and whether any `i64` spilled.
% local
% -spec xa_air_ra_rvb_locs(any(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_ra_rvb_locs(Vregs, I, N, LocMap, Cm, Rm, Vloc, I64sp) ->
    case (I >= N) of
        true -> [Rm, Vloc, I64sp];
        false ->
            Vr = al_at(Vregs, I),
            Vid = al_at(Vr, 0),
            Rep = al_at(Vr, 2),
            Nm = al_at(Vr, 1),
            Loc = maps:get(Vid, LocMap, nil),
            Sp = case (Rep =:= "i64") of true -> xa_air_ra_any_slot_p(Loc); false -> nil end,
            xa_air_ra_rvb_locs(
                Vregs,
                al_wrap((I + 1)),
                N,
                LocMap,
                Cm,
                case ((Rep =:= "val") andalso is_list(Loc)) of
                    true -> al_put(Rm, Nm, Loc);
                    false -> Rm
                end,
                case ((Rep =:= "i64") andalso is_list(Loc)) of
                    true -> al_put(Vloc, Nm, Loc);
                    false -> case (al_truthy(Sp) andalso maps:is_key(Vid, Cm)) of
                        true -> al_put(Vloc, Nm, spill);
                        false -> Vloc
                    end
                end,
                case I64sp of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Sp end
            )
    end.

%% Scans block `b`'s instructions for `(l.val.bits fix_var)` copies (root-split GPR or spilled `i64`), nil on arena ops.
% local
% -spec xa_air_ra_rvb_scan_insts(any(), integer(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_ra_rvb_scan_insts(Insts, I, N, B, Valtbl, Rm, Vloc, Defs, Bad, Vbd, Dup) ->
    case (I >= N) of
        true -> al_cons(Vbd, Dup);
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            case ((Op =:= "h.arena.enter") orelse (Op =:= "h.arena.exit")) of
                true -> nil;
                false ->
                    Ds = xa_air_inst_dsts(Ins),
                    As = xa_air_inst_args(Ins),
                    Hit = case (Op =:= "l.val.bits") of
                        true ->
                            case (is_list(Ds) andalso Ds =/= []) of
                                true ->
                                    case al_null(al_cdr(Ds)) of
                                        true ->
                                            case (al_str(al_nth(1, al_car(Ds))) =:= "i64") of
                                                true ->
                                                    case (is_list(As) andalso As =/= []) of
                                                        true ->
                                                            case al_null(al_cdr(As)) of
                                                                true ->
                                                                    case al_pairp(al_car(As)) of
                                                                        true ->
                                                                            case (al_car(al_car(As)) =:= var) of
                                                                                true ->
                                                                                    begin
                                                                                        Y = al_nth(0, al_car(Ds)),
                                                                                        X = al_nth(1, al_car(As)),
                                                                                        Ly = maps:get(Y, Vloc, nil),
                                                                                        Rx = maps:get(X, Rm, nil),
                                                                                        Rt = ((Rx =:= "rbx") orelse (Rx =:= "r14") orelse (Rx =:= "r15")),
                                                                                        Ent = case (Rx =:= nil orelse Rx =:= []) of
                                                                                            true -> nil;
                                                                                            false -> xa_air_v_val_entry(X, Valtbl)
                                                                                        end,
                                                                                        case (not (Rx =:= nil orelse Rx =:= [])) of
                                                                                            true ->
                                                                                                case (not (Ly =:= nil orelse Ly =:= [])) of
                                                                                                    true ->
                                                                                                        case ((Ly =:= spill) orelse (al_truthy(Rt) andalso (not (Ly =:= Rx)))) of
                                                                                                            true ->
                                                                                                                case (not maps:is_key(X, Defs)) of
                                                                                                                    true ->
                                                                                                                        case (not maps:is_key(Y, Defs)) of
                                                                                                                            true ->
                                                                                                                                case (not maps:is_key(Y, Bad)) of
                                                                                                                                    true ->
                                                                                                                                        case (not (Ent =:= nil orelse Ent =:= [])) of
                                                                                                                                            true ->
                                                                                                                                                xa_air_v_has_fact_p(al_nth(2, Ent), "fix");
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
                    end,
                    case (not al_truthy(Hit)) of
                        true -> xa_air_ra_rvb_scan_insts(Insts, al_wrap((I + 1)), N, B, Valtbl, Rm, Vloc, Defs, Bad, Vbd, Dup);
                        false ->
                            Y_1 = al_nth(0, al_car(Ds)),
                            xa_air_ra_rvb_scan_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                B,
                                Valtbl,
                                Rm,
                                Vloc,
                                Defs,
                                Bad,
                                case maps:is_key(Y_1, Dup) of
                                    true -> Vbd;
                                    false -> case maps:is_key(Y_1, Vbd) of
                                        true -> maps:remove(Y_1, Vbd);
                                        false -> al_put(Vbd, Y_1, al_cons(B, Ins))
                                    end
                                end,
                                case maps:is_key(Y_1, Vbd) of
                                    true -> al_put(Dup, Y_1, true);
                                    false -> Dup
                                end
                            )
                    end
            end
    end.

%% Scans blocks `b..nb` for GPR-resident `(l.val.bits fix_var)` copies, returning nil if any block uses arenas.
% local
% -spec xa_air_ra_rvb_scan_blks(any(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_ra_rvb_scan_blks(Blocks, B, Nb, Valtbl, Rm, Vloc, Defs, Bad, Vbd, Dup) ->
    case (B >= Nb) of
        true -> Vbd;
        false ->
            Is = xa_air_blk_insts(al_at(Blocks, B)),
            R = xa_air_ra_rvb_scan_insts(Is, 0, al_len(Is), B, Valtbl, Rm, Vloc, Defs, Bad, Vbd, Dup),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false ->
                    xa_air_ra_rvb_scan_blks(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Valtbl,
                        Rm,
                        Vloc,
                        Defs,
                        Bad,
                        al_car(R),
                        al_cdr(R)
                    )
            end
    end.

%% Updates `(count . cross-blk-p)` in `uc` for uses in `vns` inside block `b`.
% local
% -spec xa_air_ra_rvb_bump(any(), integer(), any(), any()) -> any().
xa_air_ra_rvb_bump(Vns, B, Vbd, Uc) ->
    case (Vns =:= nil orelse Vns =:= []) of
        true -> Uc;
        false ->
            Vn = al_car(Vns),
            xa_air_ra_rvb_bump(
                al_cdr(Vns),
                B,
                Vbd,
                case (not maps:is_key(Vn, Vbd)) of
                    true -> Uc;
                    false ->
                        Cur = maps:get(Vn, Uc, nil),
                        Xb = (not (B =:= al_car(maps:get(Vn, Vbd, nil)))),
                        al_put(Uc, Vn, case (Cur =:= nil orelse Cur =:= []) of
                    true -> al_cons(1, Xb);
                    false -> al_cons(al_wrap((al_car(Cur) + 1)), case al_cdr(Cur) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Xb end)
                end)
                end
            )
    end.

%% Counts uses and cross-block flag for `vbd` across `insts[i..n)` of block `b`.
% local
% -spec xa_air_ra_rvb_cnt_insts(any(), integer(), integer(), integer(), any(), any()) -> any().
xa_air_ra_rvb_cnt_insts(Insts, I, N, B, Vbd, Uc) ->
    case (I >= N) of
        true -> Uc;
        false ->
            xa_air_ra_rvb_cnt_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                Vbd,
                xa_air_ra_rvb_bump(xa_air_ra_remat_all_vars(xa_air_inst_args(al_at(Insts, I)), nil), B, Vbd, Uc)
            )
    end.

%% Counts uses and cross-block flag for `vbd` across blocks `b..nb`.
% local
% -spec xa_air_ra_rvb_cnt_blks(any(), integer(), integer(), any(), any()) -> any().
xa_air_ra_rvb_cnt_blks(Blocks, B, Nb, Vbd, Uc) ->
    case (B >= Nb) of
        true -> Uc;
        false ->
            Blk = al_at(Blocks, B),
            Is = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            U1 = xa_air_ra_rvb_cnt_insts(Is, 0, al_len(Is), B, Vbd, Uc),
            xa_air_ra_rvb_cnt_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Vbd,
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> U1;
                    false -> xa_air_ra_rvb_bump(xa_air_ra_remat_all_vars(xa_air_term_args(Tm), nil), B, Vbd, U1)
                end
            )
    end.

%% Returns the list of cross-block `l.val.bits` candidate names from `ks` with 1..6 uses.
% local
xa_air_ra_rvb_pick(Ks, Vbd, Uc, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            C = maps:get(K, Uc, nil),
            xa_air_ra_rvb_pick(
                al_cdr(Ks),
                Vbd,
                Uc,
                case ((not (C =:= nil orelse C =:= [])) andalso al_truthy(al_cdr(C)) andalso (al_car(C) =< 6)) of
                    true -> al_cons(K, Acc);
                    false -> Acc
                end
            )
    end.

%% Installs picked `l.val.bits` candidates into `(defs . split)`.
% local
xa_air_ra_rvb_install(Ks, Vbd, Defs, Split) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Defs, Split);
        false ->
            K = al_car(Ks),
            xa_air_ra_rvb_install(
                al_cdr(Ks),
                Vbd,
                al_put(Defs, K, al_cdr(maps:get(K, Vbd, nil))),
                al_put(Split, K, true)
            )
    end.

%% On x86-64 `i64`-spilling arena-free loops, rematerializes cross-block `(l.val.bits fix_var)` copies that either
%% hold a duplicate scratch GPR beside a root-GPR `val` or spill across a call/safepoint while their `val` is in a GPR.
% -spec xa_air_ra_remat_vb_x64(any(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_ra_remat_vb_x64(Blocks, Nb, Valtbl, Vregs, RaRes, Defs, Bad, Split0) ->
    Ivinfo = xa_air_ra_res_ivinfo(RaRes),
    Cm = case (Ivinfo =:= nil orelse Ivinfo =:= []) of
        true -> #{};
        false -> xa_air_ra_rvb_cross_map(xa_air_ra_ivinfo_ivs(Ivinfo), #{})
    end,
    Ls = xa_air_ra_rvb_locs(Vregs, 0, al_len(Vregs), xa_air_ra_res_loc_map(RaRes), Cm, #{}, #{}, nil),
    Rm = al_nth(0, Ls),
    Vloc = al_nth(1, Ls),
    I64sp = al_nth(2, Ls),
    case ((not al_truthy(I64sp)) orelse (al_len(Rm) =:= 0)) of
        true -> al_cons(Defs, Split0);
        false ->
            Vbd = xa_air_ra_rvb_scan_blks(Blocks, 0, Nb, Valtbl, Rm, Vloc, Defs, Bad, #{}, #{}),
            case ((Vbd =:= nil orelse Vbd =:= []) orelse (al_len(Vbd) =:= 0)) of
                true -> al_cons(Defs, Split0);
                false ->
                    Uc = xa_air_ra_rvb_cnt_blks(Blocks, 0, Nb, Vbd, #{}),
                    Picked = xa_air_ra_rvb_pick(maps:keys(Vbd), Vbd, Uc, nil),
                    case (Picked =:= nil orelse Picked =:= []) of
                        true -> al_cons(Defs, Split0);
                        false -> xa_air_ra_rvb_install(Picked, Vbd, Defs, Split0)
                    end
            end
    end.

%% End position of the last non-cold block in `ord`, or -1 when `blk-spans` is nil or every block is cold.
% -spec xa_air_ra_hot_end(any(), any(), any(), integer()) -> integer().
xa_air_ra_hot_end(Ord, Blks, BlkSpans, Hi) ->
    case ((Ord =:= nil orelse Ord =:= []) orelse (BlkSpans =:= nil orelse BlkSpans =:= [])) of
        true -> Hi;
        false -> case al_truthy(al_at(al_at(Blks, al_car(Ord)), 2)) of
            true -> xa_air_ra_hot_end(al_cdr(Ord), Blks, BlkSpans, Hi);
            false -> Sp = maps:get(al_car(Ord), BlkSpans, nil),
            xa_air_ra_hot_end(
                al_cdr(Ord),
                Blks,
                BlkSpans,
                case (Sp =:= nil orelse Sp =:= []) of
                    true -> Hi;
                    false -> xa_air_ra_max2(Hi, al_cdr(Sp))
                end
            )
        end
    end.

%% Core lookahead walk for `xa-air-ra-lx-chain-partner`, restricting non-crossing multi-hop edge-copy chains to caller-saved.
% local
xa_air_ra_lx_chain_partner_core(Iv, Vid, Eligible, Active, Rs, S, LocMap, IdxM, Cx) ->
    Ch = al_at(Cx, 16),
    Eo = al_at(Cx, 17),
    QCh = maps:get(Vid, Ch, nil),
    R0 = case (QCh =:= nil orelse QCh =:= []) of
        true -> -1;
        false ->
            xa_air_ra_chain_walk(
                QCh,
                nil,
                [Vid],
                12,
                Ch,
                Eo,
                al_at(Cx, 14),
                Eligible,
                Active,
                Rs,
                S,
                LocMap,
                IdxM
            )
    end,
    case (R0 >= 0) of
        true -> R0;
        false ->
            QEo = maps:get(Vid, Eo, nil),
            EElig = case al_truthy(xa_air_ra_iv_crosses_any_p(Iv)) of
                true -> Eligible;
                false -> (Eligible band al_at(Cx, 10))
            end,
            case ((EElig =:= 0) orelse (QEo =:= nil orelse QEo =:= [])) of
                true -> -1;
                false -> xa_air_ra_chain_walk(QEo, nil, [Vid], 12, Ch, Eo, al_at(Cx, 14), EElig, Active, Rs, S, LocMap, IdxM)
            end
    end.

%% Stably partitions one contiguous same-start run (`s >= 0`) so intervals with outgoing edge-copy partners come first.
% local
% -spec xa_air_ra_prio_run(any(), integer(), any(), any()) -> any().
xa_air_ra_prio_run(Xs, S, Hi, Lo) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso (al_at(al_car(Xs), 2) =:= S)) of
        true ->
            Iv = al_car(Xs),
            case (not al_null(xa_air_ra_iv_eout(Iv))) of
                true -> xa_air_ra_prio_run(al_cdr(Xs), S, al_cons(Iv, Hi), Lo);
                false -> xa_air_ra_prio_run(al_cdr(Xs), S, Hi, al_cons(Iv, Lo))
            end;
        false -> al_cons(xa_rev_prepend(Hi, lists:reverse(Lo)), Xs)
    end.

%% Reorders ties at equal start positions (`s >= 0`) so partnered block params allocate before un-partnered siblings.
xa_air_ra_prio_same_start(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_null(al_cdr(Xs)) orelse
            (al_at(al_car(Xs), 2) < 0) orelse
            (not (al_at(al_car(Xs), 2) =:= al_at(al_car(al_cdr(Xs)), 2)))) of
            true -> xa_air_ra_prio_same_start(al_cdr(Xs), al_cons(al_car(Xs), Acc));
            false -> Pr = xa_air_ra_prio_run(Xs, al_at(al_car(Xs), 2), nil, nil),
            xa_air_ra_prio_same_start(al_cdr(Pr), xa_rev_prepend(al_car(Pr), Acc))
        end
    end.

%% Total active positions in ascending closed ranges `rs` at or after `from-s`.
% -spec xa_air_ra_ranges_len_from(any(), integer(), integer()) -> integer().
xa_air_ra_ranges_len_from(Rs, FromS, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Acc;
        false ->
            R = al_car(Rs),
            Hi = al_cdr(R),
            case (Hi < FromS) of
                true -> xa_air_ra_ranges_len_from(al_cdr(Rs), FromS, Acc);
                false ->
                    Lo = case (al_car(R) < FromS) of
                        true -> FromS;
                        false -> al_car(R)
                    end,
                    xa_air_ra_ranges_len_from(al_cdr(Rs), FromS, al_wrap((Acc + al_wrap((al_wrap((Hi - Lo)) + 1)))))
            end
    end.

%% Smoothed spill density `w * 1024 / (16 + max(0, rlen))` over active register-time `rlen`.
% -spec xa_air_ra_density_len(integer(), integer()) -> integer().
xa_air_ra_density_len(W, Rlen) ->
    case (W =< 0) of
        true -> 0;
        false ->
            al_wrap(al_div(al_wrap((W * 1024)), case (Rlen > 0) of
    true -> al_wrap((16 + Rlen));
    false -> 16
end))
    end.

%% Eviction density of lone conflict `ent` over remaining hot active time from `s` (clamped at `hot-end`), or -1 when
%% too valuable: cold non-loop raw-int non-ptr victims (`w < 100`) yield to loop-live intervals (`iv-w >= 100`) by
%% density `ow`; cheaper victims evict on lower density; heavier ones need >= 32x range & < 0.25x density.
% -spec xa_air_ra_evict_one_w(any(), integer(), integer(), integer(), integer(), integer(), any()) -> integer().
xa_air_ra_evict_one_w(Ent, S, HotEnd, IvLen, IvD, IvW, WeightM) ->
    Other = al_cdr(al_cdr(Ent)),
    W = xa_air_ra_iv_weight(al_at(Other, 0), WeightM),
    Olen = xa_air_ra_ranges_len_hot(al_car(al_cdr(Ent)), S, HotEnd),
    Ow = xa_air_ra_density_len(W, Olen),
    case ((W < 100) andalso
        (IvW >= 100) andalso
        (xa_air_ra_rep_kind(al_at(Other, 1)) =:= 'raw-int') andalso
        (not (al_at(Other, 1) =:= "ptr")) andalso
        (not ((al_len(Other) > 4) andalso al_truthy(al_at(Other, 4))))) of
        true -> Ow;
        false -> case ((W < IvW) andalso ((Ow < IvD) orelse ((Olen >= IvLen) andalso (Ow =< IvD)))) of
            true -> Ow;
            false -> case ((W =< al_wrap((IvW * 2))) andalso
                (Olen >= al_wrap((IvLen * 32))) andalso
                (al_wrap((Ow * 4)) < IvD)) of
                true -> Ow;
                false -> -1
            end
        end
    end.

%% Direct unit checks for fused-b1 zeroing, pwf_ ordering, x86-64 l.add const decay, and 32x/0.25x eviction bounds.
xa_air_ra_weight_evict_selftest() ->
    M0 = al_vec([
        al_vec(["l.add", nil, [al_vec([def, 0, any])], nil, 0]),
        al_vec(["l.ult", [al_vec([use, 0, any])], [al_vec([def, 1, any])], nil, 0]),
        al_vec(["br", [al_vec([use, 1, any])], nil, nil, 0])
    ]),
    M1 = al_vec([al_vec(["l.add", [al_vec([use, 0, any]), al_vec([use, 2, any])], [al_vec([def, 3, any])], nil, 0])]),
    M2 = al_vec([
        al_vec([
            "l.add",
            [al_vec([use, 2, any]), al_vec([use, 2, any]), al_vec([use, 2, any]), al_vec([use, 2, any])],
            nil,
            nil,
            0
        ]),
        al_vec(["l.eq", [al_vec([use, 0, any])], [al_vec([def, 2, any])], nil, 0]),
        al_vec(["br", [al_vec([use, 2, any])], nil, nil, 0])
    ]),
    Blks = al_vec([
        al_vec([0, "e", nil, nil, M0, [1], nil, nil]),
        al_vec([1, "l", nil, nil, M1, [1, 2], nil, nil]),
        al_vec([2, "x", nil, nil, M2, nil, nil, nil])
    ]),
    Vrs = al_vec([
        al_vec([0, "c0", "i64"]),
        al_vec([1, "b0", "b1"]),
        al_vec([2, "pwf_0", "b1"]),
        al_vec([3, "t", "i64"])
    ]),
    Wx = xa_air_ra_compute_weights_tgt([0, 1, 2], Blks, Vrs, al_vec(['ra-target', "x86-64"])),
    Wa = xa_air_ra_compute_weights([0, 1, 2], Blks, Vrs),
    Wm300 = al_put(#{}, 0, 300),
    Wm500 = al_put(#{}, 0, 500),
    E200 = [209 | al_cons([al_cons(10, 209)], al_vec([0, "i64", 10, 209]))],
    E400 = [409 | al_cons([al_cons(10, 409)], al_vec([0, "i64", 10, 409]))],
    [
        (al_at(Wx, 0) =:= 8),
        (al_at(Wa, 0) =:= 130),
        (al_at(Wx, 1) =:= 0),
        (al_at(Wa, 1) =:= 0),
        (al_at(Wx, 2) =:= 20),
        (xa_air_ra_evict_one_w(E200, 10, 500, 10, 7876, 200, Wm300) =:= -1),
        (xa_air_ra_evict_one_w(E400, 10, 500, 10, 7876, 200, Wm300) =:= 738),
        (xa_air_ra_evict_one_w(E400, 10, 500, 10, 7876, 200, Wm500) =:= -1),
        (xa_air_ra_evict_one_w(E400, 10, 500, 10, 2000, 200, Wm300) =:= -1)
    ].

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

