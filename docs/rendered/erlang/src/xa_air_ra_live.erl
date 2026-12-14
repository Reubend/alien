% [Alien pure view (erlang) | 234 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_ra_liv_opnds_vids/2, xa_air_ra_liv_scan_use_opnds/4, xa_air_ra_liv_scan_def_opnds/3, xa_air_ra_liv_blk_ud_insts/7, xa_air_ra_liv_small_uses/3, xa_air_ra_liv_small_ud_insts/5, xa_air_ra_liv_bs_scan_uses/5, xa_air_ra_liv_bs_scan_defs/4, xa_air_ra_liv_bs_ud_insts/8, xa_air_ra_liv_blk_ud/2, xa_air_ra_liv_ec_srcs/2, xa_air_ra_alist_get_int/2, xa_air_ra_alist_put_int/4, xa_air_ra_liv_ec_map_loop/2, xa_air_ra_lp_nsucc/4, xa_air_ra_lp_edges_succs/5, xa_air_ra_lp_edges/4, xa_air_ra_lp_dat/3, xa_air_ra_lp_ends/6, xa_air_ra_liv_preds_pv/2, xa_air_ra_lp_start/2, xa_air_ra_pa_new/1, xa_air_ra_pa_rep/3, xa_air_ra_pa_ref/2, xa_air_ra_pa_set/3, xa_air_ra_pa_to_vec/4, xa_air_ra_liv_precompute_loop/8, xa_air_ra_liv_wl_init/2, xa_air_ra_liv_q_push_pv/6, xa_air_ra_liv_compute_out/6, xa_air_ra_liv_wl_loop/13, xa_air_ra_liv_bm_scan_uses/3, xa_air_ra_liv_bm_scan_defs/2, xa_air_ra_liv_bm_blk_ud_insts/6, xa_air_ra_liv_bm_ec_srcs/2, xa_air_ra_liv_bm_ec_map_loop/2, xa_air_ra_liv_bm_precompute_loop/8, xa_air_ra_liv_st_wl/2, xa_air_ra_liv_bm_decode/5, xa_air_ra_liveness_general/3, xa_air_ra_liv_vregs_lim_ok_p/4, xa_air_ra_liv_bm2_scan_uses/5, xa_air_ra_liv_bm2_scan_defs/3, xa_air_ra_liv_bm2_blk_ud/8, xa_air_ra_bm2_from_list/3, xa_air_ra_liv_bm2_ec_srcs/3, xa_air_ra_liv_bm2_ec_map/2, xa_air_ra_liv_bm2_precompute/8, xa_air_ra_liv_bm2_decode/5, xa_air_ra_liv_bm4_scan_uses/9, xa_air_ra_liv_bm4_scan_defs/5, xa_air_ra_liv_bm4_blk_ud/12, xa_air_ra_bm4_from_list/5, xa_air_ra_liv_bm4_ec_srcs/5, xa_air_ra_liv_bm4_ec_map/2, xa_air_ra_liv_bm4_precompute/8, xa_air_ra_liv_bm4_decode/5, xa_air_ra_liveness_general_ha/4, xa_air_ra_liveness/3, xa_air_ra_iv_vid/1, xa_air_ra_iv_start/1, xa_air_ra_iv_xp/1, xa_air_ra_iv_ein/1, xa_air_ra_iv_eout/1, xa_air_ra_iv_ranges/1, xa_air_ra_iv_croot/1, xa_air_ra_iv_tied2/1, xa_air_ra_iv_class/1, xa_air_ra_ivinfo_ivs/1, xa_air_ra_ivinfo_flag_ranges/1, xa_air_ra_ivinfo_safepoints/1, xa_air_ra_ivinfo_calls/1, xa_air_ra_ivinfo_clobbers/1, xa_air_ra_ivinfo_arena_exits/1, xa_air_ra_ivinfo_blk_spans/1, xa_air_ra_ivinfo_flag_clobs/1, xa_air_ra_ivinfo_csps/1, xa_air_ra_ivinfo_soft/1, xa_air_ra_ivinfo_clob_map/1, xa_air_ra_arena_id_key/2, xa_air_ra_assign_arena_ids_insts/6, xa_air_ra_assign_arena_ids_blks/5, xa_air_ra_arena_blk_step/9, xa_air_ra_arena_prop_handlers/6, xa_air_ra_arena_prop_succs/8, xa_air_ra_arena_wl_loop/7, xa_air_ra_arena_stk_eq_p/2, xa_air_ra_arena_snap_conflict_p/4, xa_air_ra_arena_hsnap_conflict_blk/3, xa_air_ra_arena_succ_conflict_blk/4, xa_air_ra_arena_conflict_blk/6, xa_air_ra_arena_cfg_probe/1, xa_air_ra_compute_arena_cfg/2, xa_air_ra_compute_must_spill_loop/4, xa_air_ra_iv_extend_span/3, xa_air_ra_iv_note_start/3, xa_air_ra_iv_note_start_min/3, xa_air_ra_iv_note_start_vids/3, xa_air_ra_iv_extend_uses/5, xa_air_ra_iv_extend_defs/9, xa_air_ra_iv_mark_vids_arena/3, xa_air_ra_opnds_plain_p/1, xa_air_ra_walk_soft_uses/3, xa_air_ra_op_hint_kind/3, xa_air_ra_copy_op_p/1, xa_air_ra_iv_copy_hint/3, xa_air_ra_iv_walk_blks/26, xa_air_ra_iv_note_end/4, xa_air_ra_iv_note_end_vids/4, xa_air_ra_iv_note_end_uses/4, xa_air_ra_iv_note_end_max/4, xa_air_ra_iv_note_end_defs/4, xa_air_ra_iv_rev_insts/5, xa_air_ra_iv_rev_blks/7, xa_air_ra_xp_positions/3, xa_air_ra_xp_kinds/5, xa_air_ra_xp_range_scan/7, xa_air_ra_xp_ranges/6, xa_air_ra_xp_context/4, xa_air_ra_csp_positions/4, xa_air_ra_csp_insts/5, xa_air_ra_allow_gc_spill_p/3, xa_air_ra_ec_partner_pairs/3, xa_air_ra_ec_partner_ecs/3, xa_air_ra_ec_partner_maps/4, xa_air_ra_rng_add/3, xa_air_ra_rng_open/3, xa_air_ra_rng_close/4, xa_air_ra_alist_del_int/3, xa_air_ra_lm_get/2, xa_air_ra_lm_put/4, xa_air_ra_lm_del/2, xa_air_ra_lm_keys/1, xa_air_ra_rngl_params/6, xa_air_ra_rngl_transfer/3, xa_air_ra_rngl_close_ins/7, xa_air_ra_rng_open_vids/3, xa_air_ra_rngl_boundary_fast/5, xa_air_ra_rngl_close_ins_fast/3, xa_air_ra_rngl_boundary/9, xa_air_ra_rngl_leftovers/6, xa_air_ra_rng_blks/7, xa_air_ra_rng_build/5, xa_air_ra_rngd_build/6, xa_air_ra_rng_join_dense/2, xa_air_ra_rng_union/3, xa_air_ra_lseg_take/3, xa_air_ra_ranges_max_hi/2, xa_air_ra_rng_join/2, xa_air_ra_rng_final/1, xa_air_ra_ranges_across_p/2, xa_air_ra_cc_want/3, xa_air_ra_cc_count_list/2, xa_air_ra_cc_cnt/2, xa_air_ra_cc_valid_p/3, xa_air_ra_cc_follow/4, xa_air_ra_cc_roots_loop/4, xa_air_ra_ccd_ok_p/3, xa_air_ra_ccd_dense_roots/4, xa_air_ra_cc_roots/4, xa_air_ra_st_level/5, xa_air_ra_st_build_loop/3, xa_air_ra_st_build/1, xa_air_ra_ilog2/2, xa_air_ra_st_query/3, xa_air_ra_xq_packed_vals/8, xa_air_ra_xq_pos_masks/7, xa_air_ra_xq_context/4, xa_air_ra_xq_ranges_packed/4, xa_air_ra_xq_ranges/6, xa_air_ra_xq_csps/3, xa_air_ra_xq_csps_scan/4, xa_air_ra_iv_crosses_any_p/1, xa_air_ra_ev_to_map/3, xa_air_ra_build_intervals_core/5, xa_air_ra_build_intervals_tgt_opt/7, xa_air_ra_build_intervals_tgt/6, xa_air_ra_build_intervals/4, xa_air_ra_ranges_len_hot/3, xa_air_ra_lx_conflicts/4, xa_air_ra_evict_many/7, xa_air_ra_lx_evict_drop/4, xa_air_ra_lx_reloc_fixed/7, xa_air_ra_lx_recoal_only/3, xa_air_ra_lx_refill_rest/2]).

%% Extracts all vreg IDs from a MIR operand list for per-block use/def scanning.
xa_air_ra_liv_opnds_vids(Opnds, Acc) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> Acc;
        false -> xa_air_ra_liv_opnds_vids(al_cdr(Opnds), al_cons(al_at(al_car(Opnds), 1), Acc))
    end.

%% Records upward-exposed uses directly from MIR use operands without allocating an intermediate vid list.
xa_air_ra_liv_scan_use_opnds(Opnds, DefM, UseM, UseAcc) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> al_cons(UseM, UseAcc);
        false ->
            V = al_at(al_car(Opnds), 1),
            case ((not maps:is_key(V, DefM)) andalso (not maps:is_key(V, UseM))) of
                true -> xa_air_ra_liv_scan_use_opnds(al_cdr(Opnds), DefM, al_put(UseM, V, true), al_cons(V, UseAcc));
                false -> xa_air_ra_liv_scan_use_opnds(al_cdr(Opnds), DefM, UseM, UseAcc)
            end
    end.

%% Records block definitions directly from MIR def operands without allocating an intermediate vid list.
xa_air_ra_liv_scan_def_opnds(Opnds, DefM, DefAcc) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> al_cons(DefM, DefAcc);
        false ->
            V = al_at(al_car(Opnds), 1),
            case (not maps:is_key(V, DefM)) of
                true -> xa_air_ra_liv_scan_def_opnds(al_cdr(Opnds), al_put(DefM, V, true), al_cons(V, DefAcc));
                false -> xa_air_ra_liv_scan_def_opnds(al_cdr(Opnds), DefM, DefAcc)
            end
    end.

%% Computes a block's sorted `(use-set . def-set)` summary by scanning its MIR instructions forward.
xa_air_ra_liv_blk_ud_insts(Minsts, I, N, UseM, DefM, UseAcc, DefAcc) ->
    case (I >= N) of
        true -> al_cons(xa_air_ra_iset_from_list(UseAcc), xa_air_ra_iset_from_list(DefAcc));
        false ->
            Mi = al_at(Minsts, I),
            R1 = xa_air_ra_liv_scan_use_opnds(al_at(Mi, 1), DefM, UseM, UseAcc),
            R2 = xa_air_ra_liv_scan_def_opnds(al_at(Mi, 2), DefM, DefAcc),
            xa_air_ra_liv_blk_ud_insts(
                Minsts,
                al_wrap((I + 1)),
                N,
                al_car(R1),
                al_car(R2),
                al_cdr(R1),
                al_cdr(R2)
            )
    end.

%% Prepends the use operands of `opnds` not defined earlier in the block (`defs`, a plain list) to `acc`.
xa_air_ra_liv_small_uses(Opnds, Defs, Acc) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> Acc;
        false ->
            V = al_at(al_car(Opnds), 1),
            xa_air_ra_liv_small_uses(
                al_cdr(Opnds),
                Defs,
                case al_truthy(xa_air_l_dual_has_ix_p(V, Defs)) of
                    true -> Acc;
                    false -> al_cons(V, Acc)
                end
            )
    end.

%% Small-block form of xa-air-ra-liv-blk-ud-insts with plain lists for the def set (a short block's linear membership
%% test beats map updates); the final sorted sets are identical.
xa_air_ra_liv_small_ud_insts(Minsts, I, N, UseAcc, DefAcc) ->
    case (I >= N) of
        true -> al_cons(xa_air_ra_iset_from_list(UseAcc), xa_air_ra_iset_from_list(DefAcc));
        false ->
            Mi = al_at(Minsts, I),
            xa_air_ra_liv_small_ud_insts(
                Minsts,
                al_wrap((I + 1)),
                N,
                xa_air_ra_liv_small_uses(al_at(Mi, 1), DefAcc, UseAcc),
                xa_air_ra_liv_opnds_vids(al_at(Mi, 2), DefAcc)
            )
    end.

%% Bitset form of xa-air-ra-liv-scan-use-opnds over vreg ids `0..lim-1` (`use-s` / `def-s`: block sets, see
%% xa-air-ra-bset-has); returns `(use-s . use-acc)`, or nil at an operand id that is not a fixnum in range.
xa_air_ra_liv_bs_scan_uses(Opnds, Lim, DefS, UseS, UseAcc) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> al_cons(UseS, UseAcc);
        false ->
            V = al_at(al_car(Opnds), 1),
            case ((not is_number(V)) orelse (V < 0) orelse (V >= Lim)) of
                true -> nil;
                false -> case (al_truthy(xa_air_ra_bset_has(DefS, V)) orelse al_truthy(xa_air_ra_bset_has(UseS, V))) of
                    true -> xa_air_ra_liv_bs_scan_uses(al_cdr(Opnds), Lim, DefS, UseS, UseAcc);
                    false -> xa_air_ra_liv_bs_scan_uses(
                        al_cdr(Opnds),
                        Lim,
                        DefS,
                        xa_air_ra_bset_add(UseS, V),
                        al_cons(V, UseAcc)
                    )
                end
            end
    end.

%% Bitset form of xa-air-ra-liv-scan-def-opnds; returns `(def-s . def-acc)`, or nil at an out-of-range operand id.
xa_air_ra_liv_bs_scan_defs(Opnds, Lim, DefS, DefAcc) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> al_cons(DefS, DefAcc);
        false ->
            V = al_at(al_car(Opnds), 1),
            case ((not is_number(V)) orelse (V < 0) orelse (V >= Lim)) of
                true -> nil;
                false -> case al_truthy(xa_air_ra_bset_has(DefS, V)) of
                    true -> xa_air_ra_liv_bs_scan_defs(al_cdr(Opnds), Lim, DefS, DefAcc);
                    false -> xa_air_ra_liv_bs_scan_defs(al_cdr(Opnds), Lim, xa_air_ra_bset_add(DefS, V), al_cons(V, DefAcc))
                end
            end
    end.

%% Bitset form of xa-air-ra-liv-blk-ud-insts (a set update copies lim/32 words instead of a map path); nil when an
%% operand id falls outside `0..lim-1`.
xa_air_ra_liv_bs_ud_insts(Minsts, I, N, Lim, UseS, DefS, UseAcc, DefAcc) ->
    case (I >= N) of
        true -> al_cons(xa_air_ra_iset_from_list(UseAcc), xa_air_ra_iset_from_list(DefAcc));
        false ->
            Mi = al_at(Minsts, I),
            R1 = xa_air_ra_liv_bs_scan_uses(al_at(Mi, 1), Lim, DefS, UseS, UseAcc),
            case (R1 =:= nil orelse R1 =:= []) of
                true -> nil;
                false ->
                    R2 = xa_air_ra_liv_bs_scan_defs(al_at(Mi, 2), Lim, DefS, DefAcc),
                    case (R2 =:= nil orelse R2 =:= []) of
                        true -> nil;
                        false ->
                            xa_air_ra_liv_bs_ud_insts(
                                Minsts,
                                al_wrap((I + 1)),
                                N,
                                Lim,
                                al_car(R1),
                                al_car(R2),
                                al_cdr(R1),
                                al_cdr(R2)
                            )
                    end
            end
    end.

%% A block's sorted `(use-set . def-set)`: lists for blocks of at most 12 instructions, beyond them block sets over the
%% vreg ids `0..lim-1` when `lim` is positive and every operand id is in range, else maps.
xa_air_ra_liv_blk_ud(Minsts, Lim) ->
    N = al_len(Minsts),
    case (N =< 12) of
        true -> xa_air_ra_liv_small_ud_insts(Minsts, 0, N, nil, nil);
        false ->
            R = case (Lim > 0) of
                true ->
                    xa_air_ra_liv_bs_ud_insts(
                        Minsts,
                        0,
                        N,
                        Lim,
                        xa_air_ra_bset_new(Lim),
                        xa_air_ra_bset_new(Lim),
                        nil,
                        nil
                    );
                false -> nil
            end,
            case (R =:= nil orelse R =:= []) of
                true -> xa_air_ra_liv_blk_ud_insts(Minsts, 0, N, #{}, #{}, nil, nil);
                false -> R
            end
    end.

%% Collects source vreg IDs read by outgoing SSA edge copies on a single CFG edge.
xa_air_ra_liv_ec_srcs(Pairs, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Acc;
        false -> xa_air_ra_liv_ec_srcs(al_cdr(Pairs), al_cons(al_cdr(al_car(Pairs)), Acc))
    end.

%% Value of integer key `k` in association list `al`, or nil.
xa_air_ra_alist_get_int(K, Al) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Al)) =:= K) of
            true -> al_cdr(al_car(Al));
            false -> xa_air_ra_alist_get_int(K, al_cdr(Al))
        end
    end.

%% Association list `al` with integer key `k` bound to `v` (an existing binding is replaced where it stands).
xa_air_ra_alist_put_int(K, V, Al, Acc) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> al_cons(al_cons(K, V), lists:reverse(Acc));
        false -> case (al_car(al_car(Al)) =:= K) of
            true -> xa_rev_prepend(Acc, al_cons(al_cons(K, V), al_cdr(Al)));
            false -> xa_air_ra_alist_put_int(K, V, al_cdr(Al), al_cons(al_car(Al), Acc))
        end
    end.

%% Builds a per-successor association list of sorted edge-copy source vreg sets for a block (a block has few
%% successors, so a list beats a map).
xa_air_ra_liv_ec_map_loop(Ecs, EcMap) ->
    case (Ecs =:= nil orelse Ecs =:= []) of
        true -> EcMap;
        false ->
            E = al_car(Ecs),
            Sbid = al_nth(0, E),
            Srcs = xa_air_ra_iset_from_list(xa_air_ra_liv_ec_srcs(al_nth(1, E), nil)),
            Prev = xa_air_ra_alist_get_int(Sbid, EcMap),
            Merged = case (Prev =:= nil orelse Prev =:= []) of
                true -> Srcs;
                false -> xa_air_ra_iset_union(Prev, Srcs)
            end,
            xa_air_ra_liv_ec_map_loop(al_cdr(Ecs), xa_air_ra_alist_put_int(Sbid, Merged, EcMap, nil))
    end.

%% Total length of the successor lists of blocks `i..n-1`: an upper bound on the predecessor entries.
xa_air_ra_lp_nsucc(Blks, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_ra_lp_nsucc(
                Blks,
                al_wrap((I + 1)),
                N,
                al_wrap((Acc + xa_list_len(al_at(al_at(Blks, I), 5))))
            )
    end.

%% Counts block `b1 - 1` once in `pv[s]` for each in-range successor `s` of `succs`.
% local
% !unique: Pv: !i64-vec, -> !i64-vec
% -spec xa_air_ra_lp_count_succs(any(), any(), any(), list(integer())) -> list(integer()).
xa_air_ra_lp_count_succs(Succs, B1, N, Pv) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> Pv;
        false ->
            S = al_car(Succs),
            case ((S >= 0) andalso (S < N) andalso (not (al_at(Pv, al_wrap((N + S))) =:= B1))) of
                true ->
                    xa_air_ra_lp_count_succs(
                        al_cdr(Succs),
                        B1,
                        N,
                        i64_vec_set(i64_vec_set(Pv, S, al_wrap((al_at(Pv, S) + 1))), al_wrap((N + S)), B1)
                    );
                false -> xa_air_ra_lp_count_succs(al_cdr(Succs), B1, N, Pv)
            end
    end.

%% Predecessor counts from the successor lists of blocks `i..n-1`.
% local
% !unique: Pv: !i64-vec, -> !i64-vec
% -spec xa_air_ra_lp_count(any(), any(), any(), list(integer())) -> list(integer()).
xa_air_ra_lp_count(Blks, I, N, Pv) ->
    case (I >= N) of
        true -> Pv;
        false ->
            xa_air_ra_lp_count(
                Blks,
                al_wrap((I + 1)),
                N,
                xa_air_ra_lp_count_succs(al_at(al_at(Blks, I), 5), al_wrap((I + 1)), N, Pv)
            )
    end.

%% Replaces the counts of blocks `i..n-1` by their first entry index (`acc`: the running total), clearing the scratch.
% local
% !unique: Pv: !i64-vec, -> !i64-vec
% -spec xa_air_ra_lp_starts(list(integer()), any(), any(), any()) -> list(integer()).
xa_air_ra_lp_starts(Pv, I, N, Acc) ->
    case (I >= N) of
        true -> Pv;
        false ->
            C = al_at(Pv, I),
            xa_air_ra_lp_starts(
                i64_vec_set(i64_vec_set(Pv, I, Acc), al_wrap((N + I)), 0),
                al_wrap((I + 1)),
                N,
                al_wrap((Acc + C))
            )
    end.

%% Appends block `b1 - 1` to the entries of each in-range successor `s` of `succs` (`pv[s]`: its next free entry).
% local
% !unique: Pv: !i64-vec, -> !i64-vec
% -spec xa_air_ra_lp_fill_succs(any(), any(), any(), list(integer())) -> list(integer()).
xa_air_ra_lp_fill_succs(Succs, B1, N, Pv) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> Pv;
        false ->
            S = al_car(Succs),
            case ((S >= 0) andalso (S < N) andalso (not (al_at(Pv, al_wrap((N + S))) =:= B1))) of
                true ->
                    K = al_at(Pv, S),
                    xa_air_ra_lp_fill_succs(
                        al_cdr(Succs),
                        B1,
                        N,
                        i64_vec_set(
                            i64_vec_set(
                                i64_vec_set(Pv, al_wrap((al_wrap((2 * N)) + K)), al_wrap((B1 - 1))),
                                S,
                                al_wrap((K + 1))
                            ),
                            al_wrap((N + S)),
                            B1
                        )
                    );
                false -> xa_air_ra_lp_fill_succs(al_cdr(Succs), B1, N, Pv)
            end
    end.

%% Fills the predecessor entries from the successor lists of blocks `i..n-1`.
% local
% !unique: Pv: !i64-vec, -> !i64-vec
% -spec xa_air_ra_lp_fill(any(), any(), any(), list(integer())) -> list(integer()).
xa_air_ra_lp_fill(Blks, I, N, Pv) ->
    case (I >= N) of
        true -> Pv;
        false ->
            xa_air_ra_lp_fill(
                Blks,
                al_wrap((I + 1)),
                N,
                xa_air_ra_lp_fill_succs(al_at(al_at(Blks, I), 5), al_wrap((I + 1)), N, Pv)
            )
    end.

%% Prepends `(s . b)` for each in-range successor `s` of `succs` (block `b`) not already listed earlier in `succs`
%% (`seen`: the successors emitted for `b` so far).
xa_air_ra_lp_edges_succs(Succs, B, N, Seen, Acc) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> Acc;
        false ->
            S = al_car(Succs),
            case ((S >= 0) andalso (S < N) andalso (not al_truthy(xa_air_l_dual_has_ix_p(S, Seen)))) of
                true -> xa_air_ra_lp_edges_succs(al_cdr(Succs), B, N, al_cons(S, Seen), al_cons(al_cons(S, B), Acc));
                false -> xa_air_ra_lp_edges_succs(al_cdr(Succs), B, N, Seen, Acc)
            end
    end.

%% The `(succ . pred)` CFG edges of blocks `i..n-1` in ascending predecessor order (reversed in `acc` until done).
xa_air_ra_lp_edges(Blks, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_ra_lp_edges(
                Blks,
                al_wrap((I + 1)),
                N,
                xa_air_ra_lp_edges_succs(al_at(al_at(Blks, I), 5), I, N, nil, Acc)
            )
    end.

%% Predecessors of the edges `es` (sorted by successor), in order, consed onto `tail`.
xa_air_ra_lp_dat(Es, Acc, Tail) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> xa_rev_prepend(Acc, Tail);
        false -> xa_air_ra_lp_dat(al_cdr(Es), al_cons(al_cdr(al_car(Es)), Acc), Tail)
    end.

%% Entry end offsets of blocks `s..n-1` from the edges `es` sorted by successor (`k`: the running end, `acc`: the reversed
%% ends so far), consed onto `tail`.
xa_air_ra_lp_ends(Es, S, N, K, Acc, Tail) ->
    case (S >= N) of
        true -> xa_rev_prepend(Acc, Tail);
        false -> case ((is_list(Es) andalso Es =/= []) andalso (al_car(al_car(Es)) =:= S)) of
            true -> xa_air_ra_lp_ends(al_cdr(Es), S, N, al_wrap((K + 1)), Acc, Tail);
            false -> xa_air_ra_lp_ends(Es, al_wrap((S + 1)), N, K, al_cons(K, Acc), Tail)
        end
    end.

%% Predecessor table of the `n` blocks of `blks` (see the section comment).
xa_air_ra_liv_preds_pv(Blks, N) ->
    Nsucc = xa_air_ra_lp_nsucc(Blks, 0, N, 0),
    case ((Nsucc > 6) andalso (al_wrap((al_wrap((2 * N)) + Nsucc)) =< 4000)) of
        true ->
            xa_air_ra_lp_fill(
                Blks,
                0,
                N,
                xa_air_ra_lp_starts(
                    xa_air_ra_lp_count(Blks, 0, N, al_vec(lists:duplicate(al_wrap((al_wrap((2 * N)) + Nsucc)), 0))),
                    0,
                    N,
                    0
                )
            );
        false ->
            Es = xa_air_ra_sort_car(xa_air_ra_lp_edges(Blks, 0, N, nil)),
            al_vec(xa_air_ra_lp_ends(Es, 0, N, 0, nil, xa_air_ra_pa_rep(0, N, xa_air_ra_lp_dat(Es, nil, nil))))
    end.

%% Index (relative to `2 * nblks`) of the first predecessor entry of block `b` in table `pv`.
xa_air_ra_lp_start(Pv, B) ->
    case (B =:= 0) of
        true -> 0;
        false -> al_at(Pv, al_wrap((B - 1)))
    end.

%% In-place fill of a fresh block-set word vector with the blocks of `bs` (the word form of xa-air-ra-bset-add).
% local
% !unique: W: !i64-vec, -> !i64-vec
% -spec xa_air_ra_bset_fill(any(), list(integer())) -> list(integer()).
xa_air_ra_bset_fill(Bs, W) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> W;
        false ->
            B = al_car(Bs),
            K = (B bsr 5),
            xa_air_ra_bset_fill(
                al_cdr(Bs),
                i64_vec_set(W, K, (al_at(W, K) bor al_wrap((1 bsl ((B band 31) band 63)))))
            )
    end.

%% Persistent block-indexed arrays of the general liveness solver: a vector of 32-slot chunk vectors, so an update
%% copies one chunk and the chunk vector instead of a map path. `n` nil entries, all chunks sharing one empty chunk.
xa_air_ra_pa_new(N) ->
    xa_air_list_to_vec(xa_air_ra_pa_rep(xa_air_list_to_vec(xa_air_w13b_n_nils(32, nil)), (al_wrap((N + 31)) bsr 5), nil)).

%% `k` copies of `x` consed onto `acc`.
xa_air_ra_pa_rep(X, K, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> xa_air_ra_pa_rep(X, al_wrap((K - 1)), al_cons(X, Acc))
    end.

%% Entry `i` of persistent array `pa`.
xa_air_ra_pa_ref(Pa, I) ->
    al_at(al_at(Pa, (I bsr 5)), (I band 31)).

%% Persistent array `pa` with entry `i` set to `v`.
xa_air_ra_pa_set(Pa, I, V) ->
    C = (I bsr 5),
    vec_set(Pa, C, vec_set(al_at(Pa, C), (I band 31), V)).

%% Block-indexed vector of the entries `[i, n)` of persistent array `pa`.
xa_air_ra_pa_to_vec(Pa, I, N, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> xa_air_ra_pa_to_vec(Pa, al_wrap((I + 1)), N, al_cons(xa_air_ra_pa_ref(Pa, I), Acc))
    end.

%% Precomputes per-block use, def, param and edge-copy tables before the general liveness worklist (`lim`: the vreg id
%% bound of the block-set use/def scan, 0 for maps).
xa_air_ra_liv_precompute_loop(Blks, I, Nblks, Lim, UseAcc, DefAcc, ParamAcc, EcAcc) ->
    case (I >= Nblks) of
        true ->
            [
                xa_air_list_to_vec(lists:reverse(UseAcc)),
                xa_air_list_to_vec(lists:reverse(DefAcc)),
                xa_air_list_to_vec(lists:reverse(ParamAcc)),
                xa_air_list_to_vec(lists:reverse(EcAcc))
            ];
        false ->
            Blk = al_at(Blks, I),
            Minsts = al_at(Blk, 4),
            Ud = xa_air_ra_liv_blk_ud(Minsts, Lim),
            PIset = xa_air_ra_iset_from_list(al_at(Blk, 3)),
            EcMap = xa_air_ra_liv_ec_map_loop(al_at(Blk, 6), nil),
            xa_air_ra_liv_precompute_loop(
                Blks,
                al_wrap((I + 1)),
                Nblks,
                Lim,
                al_cons(al_car(Ud), UseAcc),
                al_cons(al_cdr(Ud), DefAcc),
                al_cons(PIset, ParamAcc),
                al_cons(EcMap, EcAcc)
            )
    end.

%% Initial queued-block set of the liveness worklists holding the blocks of `bs`: a fixnum bitmask for at most 60
%% blocks, else a block-set word vector (xa-air-ra-bset-has).
xa_air_ra_liv_wl_init(Bs, Nblks) ->
    case (Nblks =< 60) of
        true -> xa_air_ra_bm_from_list_loop(Bs, 0);
        false -> xa_air_ra_bset_fill(Bs, al_vec(lists:duplicate(al_wrap(((Nblks bsr 5) + 1)), 0)))
    end.

%% Enqueues the predecessor entries `pv[base + k]` (`k` in [k, e)) not already in the queued-block set `in-wl`; returns
%% `(cons q in-wl)`.
xa_air_ra_liv_q_push_pv(Pv, Base, K, E, Q, InWl) ->
    case (K >= E) of
        true -> al_cons(Q, InWl);
        false ->
            B = al_at(Pv, al_wrap((Base + K))),
            case al_truthy(xa_air_ra_bset_has(InWl, B)) of
                true -> xa_air_ra_liv_q_push_pv(Pv, Base, al_wrap((K + 1)), E, Q, InWl);
                false ->
                    xa_air_ra_liv_q_push_pv(
                        Pv,
                        Base,
                        al_wrap((K + 1)),
                        E,
                        xa_air_ra_q_push(B, Q),
                        xa_air_ra_bset_add(InWl, B)
                    )
            end
    end.

%% Evaluates `live-out(B) = U_{S in succs(B)} ((live-in(S) \ params(S)) U ec-srcs(B->S))` on sorted integer sets
%% (`live-in`: a persistent array, xa-air-ra-pa-ref).
xa_air_ra_liv_compute_out(Succs, Nblks, LiveIn, ParamVec, EcMap, Acc) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> Acc;
        false ->
            S = al_car(Succs),
            case ((S >= 0) andalso (S < Nblks)) of
                true ->
                    SIn = xa_air_ra_pa_ref(LiveIn, S),
                    EcSrcs = xa_air_ra_alist_get_int(S, EcMap),
                    Acc1 = case (SIn =:= nil orelse SIn =:= []) of
                        true -> Acc;
                        false -> xa_air_ra_iset_union_diff(Acc, SIn, al_at(ParamVec, S))
                    end,
                    xa_air_ra_liv_compute_out(
                        al_cdr(Succs),
                        Nblks,
                        LiveIn,
                        ParamVec,
                        EcMap,
                        case (EcSrcs =:= nil orelse EcSrcs =:= []) of
                            true -> Acc1;
                            false -> xa_air_ra_iset_union(Acc1, EcSrcs)
                        end
                    );
                false -> xa_air_ra_liv_compute_out(al_cdr(Succs), Nblks, LiveIn, ParamVec, EcMap, Acc)
            end
    end.

%% Backward chaotic worklist computing sorted-set `live-in`/`live-out` fixpoints (persistent arrays) with an iteration
%% cap against DoS; predecessors come from the table `pv`, queued blocks are the block set `in-wl`.
xa_air_ra_liv_wl_loop(Q, InWl, Blks, Nblks, UseVec, DefVec, ParamVec, EcVec, Pv, LiveIn, LiveOut, Iters, MaxIters) ->
    case al_truthy(xa_air_ra_q_empty_p(Q)) of
        true -> [LiveIn, LiveOut, Iters, nil];
        false -> case ((MaxIters > 0) andalso (Iters >= MaxIters)) of
            true -> [LiveIn, LiveOut, Iters, true];
            false -> Pop = xa_air_ra_q_pop(Q),
            Bid = al_car(Pop),
            Q1 = al_cdr(Pop),
            InWl1 = xa_air_ra_bset_del(InWl, Bid),
            Blk = al_at(Blks, Bid),
            NewOut = xa_air_ra_liv_compute_out(al_at(Blk, 5), Nblks, LiveIn, ParamVec, al_at(EcVec, Bid), nil),
            OldIn = xa_air_ra_pa_ref(LiveIn, Bid),
            OldOut = xa_air_ra_pa_ref(LiveOut, Bid),
            OutSame = xa_air_ra_iset_eq_p(OldOut, NewOut),
            KeepIn = case al_truthy(OutSame) of true -> (not (OldIn =:= nil orelse OldIn =:= [])); false -> nil end,
            NewIn = case al_truthy(KeepIn) of
                true -> OldIn;
                false -> xa_air_ra_iset_union_diff(al_at(UseVec, Bid), NewOut, al_at(DefVec, Bid))
            end,
            LiveOut1 = case al_truthy(OutSame) of
                true -> LiveOut;
                false -> xa_air_ra_pa_set(LiveOut, Bid, NewOut)
            end,
            case (al_truthy(KeepIn) orelse al_truthy(xa_air_ra_iset_eq_p(OldIn, NewIn))) of
                true ->
                    xa_air_ra_liv_wl_loop(
                        Q1,
                        InWl1,
                        Blks,
                        Nblks,
                        UseVec,
                        DefVec,
                        ParamVec,
                        EcVec,
                        Pv,
                        LiveIn,
                        LiveOut1,
                        al_wrap((Iters + 1)),
                        MaxIters
                    );
                false ->
                    Pr = xa_air_ra_liv_q_push_pv(
                        Pv,
                        al_wrap((2 * Nblks)),
                        xa_air_ra_lp_start(Pv, Bid),
                        al_at(Pv, Bid),
                        Q1,
                        InWl1
                    ),
                    xa_air_ra_liv_wl_loop(
                        al_car(Pr),
                        al_cdr(Pr),
                        Blks,
                        Nblks,
                        UseVec,
                        DefVec,
                        ParamVec,
                        EcVec,
                        Pv,
                        xa_air_ra_pa_set(LiveIn, Bid, NewIn),
                        LiveOut1,
                        al_wrap((Iters + 1)),
                        MaxIters
                    )
            end
        end
    end.

%% Accumulates upward-exposed uses into a 60-bit bitmask, returning `-1` on out-of-range vreg IDs.
xa_air_ra_liv_bm_scan_uses(Opnds, DefBm, UseBm) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> UseBm;
        false -> case (UseBm < 0) of
            true -> -1;
            false -> V = al_at(al_car(Opnds), 1),
            case ((not is_number(V)) orelse (V < 0) orelse (V >= 60)) of
                true -> -1;
                false ->
                    Bit = al_wrap((1 bsl (V band 63))),
                    case ((DefBm band Bit) =:= 0) of
                        true -> xa_air_ra_liv_bm_scan_uses(al_cdr(Opnds), DefBm, (UseBm bor Bit));
                        false -> xa_air_ra_liv_bm_scan_uses(al_cdr(Opnds), DefBm, UseBm)
                    end
            end
        end
    end.

%% Accumulates block definitions into a 60-bit bitmask, returning `-1` on out-of-range vreg IDs.
xa_air_ra_liv_bm_scan_defs(Opnds, DefBm) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> DefBm;
        false ->
            V = al_at(al_car(Opnds), 1),
            case ((not is_number(V)) orelse (V < 0) orelse (V >= 60)) of
                true -> -1;
                false -> xa_air_ra_liv_bm_scan_defs(al_cdr(Opnds), (DefBm bor al_wrap((1 bsl (V band 63)))))
            end
    end.

%% Scans one block's instructions into `(use-bm def-bm has-arena)` bitmasks, returning `nil` if any vreg ID >= 60.
xa_air_ra_liv_bm_blk_ud_insts(Minsts, I, N, UseBm, DefBm, HasA) ->
    case (I >= N) of
        true -> [UseBm, DefBm, HasA];
        false ->
            Mi = al_at(Minsts, I),
            Ha = case HasA of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not ((al_at(Mi, 4) band 16) =:= 0))
            end,
            Ubm = xa_air_ra_liv_bm_scan_uses(al_at(Mi, 1), DefBm, UseBm),
            case (Ubm < 0) of
                true -> nil;
                false ->
                    Dbm = xa_air_ra_liv_bm_scan_defs(al_at(Mi, 2), DefBm),
                    case (Dbm < 0) of
                        true -> nil;
                        false -> xa_air_ra_liv_bm_blk_ud_insts(Minsts, al_wrap((I + 1)), N, Ubm, Dbm, Ha)
                    end
            end
    end.

%% Encodes outgoing edge-copy source vregs into a 60-bit bitmask for the fast liveness path.
xa_air_ra_liv_bm_ec_srcs(Pairs, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Acc;
        false ->
            V = al_cdr(al_car(Pairs)),
            case ((not is_number(V)) orelse (V < 0) orelse (V >= 60)) of
                true -> -1;
                false -> xa_air_ra_liv_bm_ec_srcs(al_cdr(Pairs), (Acc bor al_wrap((1 bsl (V band 63)))))
            end
    end.

%% Builds a per-successor association list of edge-copy source bitmasks (`(vec)` when the block has no edge copies),
%% returning `nil` if fallback to general sets is needed.
xa_air_ra_liv_bm_ec_map_loop(Ecs, EcMap) ->
    case (Ecs =:= nil orelse Ecs =:= []) of
        true ->
            case (EcMap =:= nil orelse EcMap =:= []) of
                true -> al_vec([]);
                false -> EcMap
            end;
        false ->
            E = al_car(Ecs),
            Sbid = al_nth(0, E),
            Srcs = xa_air_ra_liv_bm_ec_srcs(al_nth(1, E), 0),
            case (Srcs < 0) of
                true -> nil;
                false ->
                    Prev = case (is_tuple(EcMap) andalso element(1, EcMap) =:= al_vec) of
                        true -> nil;
                        false -> xa_air_ra_alist_get_int(Sbid, EcMap)
                    end,
                    Merged = case (Prev =:= nil orelse Prev =:= []) of
                        true -> Srcs;
                        false -> (Prev bor Srcs)
                    end,
                    xa_air_ra_liv_bm_ec_map_loop(
                        al_cdr(Ecs),
                        xa_air_ra_alist_put_int(
                            Sbid,
                            Merged,
                            case (is_tuple(EcMap) andalso element(1, EcMap) =:= al_vec) of
                                true -> nil;
                                false -> EcMap
                            end,
                            nil
                        )
                    )
            end
    end.

%% Precomputes bitmask use/def/param/edge-copy tables and arena presence for small-vreg functions; returns
%% `(use-vec def-vec param-vec ec-vec has-arena)` or nil when an id needs the general solver.
xa_air_ra_liv_bm_precompute_loop(Blks, I, Nblks, UseAcc, DefAcc, ParamAcc, EcAcc, HasA) ->
    case (I >= Nblks) of
        true ->
            [
                xa_air_list_to_vec(lists:reverse(UseAcc)),
                xa_air_list_to_vec(lists:reverse(DefAcc)),
                xa_air_list_to_vec(lists:reverse(ParamAcc)),
                xa_air_list_to_vec(lists:reverse(EcAcc)),
                HasA
            ];
        false ->
            Blk = al_at(Blks, I),
            Minsts = al_at(Blk, 4),
            Ud = xa_air_ra_liv_bm_blk_ud_insts(Minsts, 0, al_len(Minsts), 0, 0, HasA),
            case (Ud =:= nil orelse Ud =:= []) of
                true -> nil;
                false ->
                    PBm = xa_air_ra_bm_from_list_loop(al_at(Blk, 3), 0),
                    case (PBm < 0) of
                        true -> nil;
                        false ->
                            EcMap = xa_air_ra_liv_bm_ec_map_loop(al_at(Blk, 6), nil),
                            case (EcMap =:= nil orelse EcMap =:= []) of
                                true -> nil;
                                false ->
                                    xa_air_ra_liv_bm_precompute_loop(
                                        Blks,
                                        al_wrap((I + 1)),
                                        Nblks,
                                        al_cons(al_nth(0, Ud), UseAcc),
                                        al_cons(al_nth(1, Ud), DefAcc),
                                        al_cons(PBm, ParamAcc),
                                        al_cons(EcMap, EcAcc),
                                        al_nth(2, Ud)
                                    )
                            end
                    end
            end
    end.

%% Initial bitmask-solver state: `2W*n + n + W` zeros with the queued flags of `bs` set when `wl` is -1.
% local
% !unique: -> !i64-vec
% -spec xa_air_ra_liv_st_new(any(), any(), any(), any()) -> list(integer()).
xa_air_ra_liv_st_new(Bs, Wl, W, N) ->
    St = al_vec(lists:duplicate(al_wrap((al_wrap((al_wrap((al_wrap((2 * W)) * N)) + N)) + W)), 0)),
    case (Wl < 0) of
        true -> xa_air_ra_liv_st_flags(Bs, al_wrap((al_wrap((2 * W)) * N)), St);
        false -> St
    end.

%% Sets the queued flags (base slot `base`) of the blocks of `bs`.
% local
% !unique: St: !i64-vec, -> !i64-vec
% -spec xa_air_ra_liv_st_flags(any(), any(), list(integer())) -> list(integer()).
xa_air_ra_liv_st_flags(Bs, Base, St) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> St;
        false -> xa_air_ra_liv_st_flags(al_cdr(Bs), Base, i64_vec_set(St, al_wrap((Base + al_car(Bs))), 1))
    end.

%% Initial queued set `wl` of a bitmask solver: the fixnum mask of `bs` for at most 60 blocks, else -1 (flags in `st`).
xa_air_ra_liv_st_wl(Bs, Nblks) ->
    case (Nblks =< 60) of
        true ->
            B0 = xa_air_ra_bm_from_list_loop(Bs, 0),
            case (B0 < 0) of
                true -> -1;
                false -> B0
            end;
        false -> -1
    end.

%% 60-bit live-out of a block: ORs `(live-in(S) & ~params(S)) | ec-srcs(B->S)` over its successors `succs` into the
%% scratch slot `st[3n]`.
% local
% !unique: St: !i64-vec, -> !i64-vec
% -spec xa_air_ra_liv_bm_out(any(), any(), any(), any(), any(), list(integer())) -> list(integer()).
xa_air_ra_liv_bm_out(Succs, N, ParamVec, EcMap, Acc, St) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> i64_vec_set(St, al_wrap((3 * N)), Acc);
        false ->
            S = al_car(Succs),
            case ((S >= 0) andalso (S < N)) of
                true ->
                    Ec0 = case (is_tuple(EcMap) andalso element(1, EcMap) =:= al_vec) of
                        true -> nil;
                        false -> xa_air_ra_alist_get_int(S, EcMap)
                    end,
                    EdgeLive = (xa_air_ra_bm_andnot(al_at(St, S), al_at(ParamVec, S)) bor case (Ec0 =:= nil orelse Ec0 =:= []) of
    true -> 0;
    false -> Ec0
end),
                    xa_air_ra_liv_bm_out(al_cdr(Succs), N, ParamVec, EcMap, (Acc bor EdgeLive), St);
                false -> xa_air_ra_liv_bm_out(al_cdr(Succs), N, ParamVec, EcMap, Acc, St)
            end
    end.

%% 60-bit worklist (see the section comment): one state read per successor and at most two writes per work item.
% local
% !unique: St: !i64-vec
% -spec xa_air_ra_liv_bm_wl_loop(any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), list(integer()), any(), any()) -> any().
xa_air_ra_liv_bm_wl_loop(Q, Wl, K, E, Blks, N, UseVec, DefVec, ParamVec, EcVec, Pv, St, Iters, MaxIters) ->
    case (K < E) of
        true -> B = al_at(Pv, al_wrap((al_wrap((2 * N)) + K))),
        case (Wl >= 0) of
            true -> Bit = al_wrap((1 bsl (B band 63))),
            case ((Wl band Bit) =:= 0) of
                true ->
                    xa_air_ra_liv_bm_wl_loop(
                        xa_air_ra_q_push(B, Q),
                        (Wl bor Bit),
                        al_wrap((K + 1)),
                        E,
                        Blks,
                        N,
                        UseVec,
                        DefVec,
                        ParamVec,
                        EcVec,
                        Pv,
                        St,
                        Iters,
                        MaxIters
                    );
                false ->
                    xa_air_ra_liv_bm_wl_loop(
                        Q,
                        Wl,
                        al_wrap((K + 1)),
                        E,
                        Blks,
                        N,
                        UseVec,
                        DefVec,
                        ParamVec,
                        EcVec,
                        Pv,
                        St,
                        Iters,
                        MaxIters
                    )
            end;
            false -> case (al_at(St, al_wrap((al_wrap((2 * N)) + B))) =:= 0) of
                true -> xa_air_ra_liv_bm_wl_loop(
                    xa_air_ra_q_push(B, Q),
                    Wl,
                    al_wrap((K + 1)),
                    E,
                    Blks,
                    N,
                    UseVec,
                    DefVec,
                    ParamVec,
                    EcVec,
                    Pv,
                    i64_vec_set(St, al_wrap((al_wrap((2 * N)) + B)), 1),
                    Iters,
                    MaxIters
                );
                false -> xa_air_ra_liv_bm_wl_loop(
                    Q,
                    Wl,
                    al_wrap((K + 1)),
                    E,
                    Blks,
                    N,
                    UseVec,
                    DefVec,
                    ParamVec,
                    EcVec,
                    Pv,
                    St,
                    Iters,
                    MaxIters
                )
            end
        end;
        false -> case al_truthy(xa_air_ra_q_empty_p(Q)) of
            true -> [St, Iters, nil];
            false -> case ((MaxIters > 0) andalso (Iters >= MaxIters)) of
                true -> [St, Iters, true];
                false -> Pop = xa_air_ra_q_pop(Q),
                Bid = al_car(Pop),
                Q1 = al_cdr(Pop),
                St1 = case (Wl < 0) of
                    true -> i64_vec_set(St, al_wrap((al_wrap((2 * N)) + Bid)), 0);
                    false -> St
                end,
                St2 = xa_air_ra_liv_bm_out(al_at(al_at(Blks, Bid), 5), N, ParamVec, al_at(EcVec, Bid), 0, St1),
                NewOut = al_at(St2, al_wrap((3 * N))),
                NewIn = (al_at(UseVec, Bid) bor xa_air_ra_bm_andnot(NewOut, al_at(DefVec, Bid))),
                SameIn = (NewIn =:= al_at(St2, Bid)),
                St3 = case (al_truthy(SameIn) andalso (NewOut =:= al_at(St2, al_wrap((N + Bid))))) of
                    true -> St2;
                    false -> i64_vec_set(i64_vec_set(St2, Bid, NewIn), al_wrap((N + Bid)), NewOut)
                end,
                Wl1 = case (Wl < 0) of
                    true -> Wl;
                    false -> xa_air_ra_bm_andnot(Wl, al_wrap((1 bsl (Bid band 63))))
                end,
                case al_truthy(SameIn) of
                    true ->
                        xa_air_ra_liv_bm_wl_loop(
                            Q1,
                            Wl1,
                            0,
                            0,
                            Blks,
                            N,
                            UseVec,
                            DefVec,
                            ParamVec,
                            EcVec,
                            Pv,
                            St3,
                            al_wrap((Iters + 1)),
                            MaxIters
                        );
                    false ->
                        xa_air_ra_liv_bm_wl_loop(
                            Q1,
                            Wl1,
                            xa_air_ra_lp_start(Pv, Bid),
                            al_at(Pv, Bid),
                            Blks,
                            N,
                            UseVec,
                            DefVec,
                            ParamVec,
                            EcVec,
                            Pv,
                            St3,
                            al_wrap((Iters + 1)),
                            MaxIters
                        )
                end
            end
        end
    end.

%% Decodes the live-in and live-out masks of blocks [i, n) of a 60-bit solver state `st` in one pass.
xa_air_ra_liv_bm_decode(I, N, St, Ins, Outs) ->
    case (I >= N) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Ins)), xa_air_list_to_vec(lists:reverse(Outs)));
        false ->
            xa_air_ra_liv_bm_decode(
                al_wrap((I + 1)),
                N,
                St,
                al_cons(xa_air_ra_bm_to_list(al_at(St, I)), Ins),
                al_cons(xa_air_ra_bm_to_list(al_at(St, al_wrap((N + I)))), Outs)
            )
    end.

%% General unbounded-vreg backward liveness solver using sorted integer sets and a bounded FIFO worklist.
xa_air_ra_liveness_general(Mfn, Order, MaxIters) ->
    Blks = al_at(Mfn, 3),
    Nblks = al_len(Blks),
    Vregs = al_at(Mfn, 2),
    Nv = al_len(Vregs),
    Lim = case ((Nv =< 1024) andalso al_truthy(xa_air_ra_liv_vregs_lim_ok_p(Vregs, 0, Nv, Nv))) of
        true -> Nv;
        false -> 0
    end,
    Pre = xa_air_ra_liv_precompute_loop(Blks, 0, Nblks, Lim, nil, nil, nil, nil),
    InitFront = lists:reverse(Order),
    EffMax = case (is_number(MaxIters) andalso (MaxIters > 0)) of
        true -> MaxIters;
        false -> al_wrap((Nblks * 32))
    end,
    Res = xa_air_ra_liv_wl_loop(
        [InitFront],
        xa_air_ra_liv_wl_init(InitFront, Nblks),
        Blks,
        Nblks,
        al_nth(0, Pre),
        al_nth(1, Pre),
        al_nth(2, Pre),
        al_nth(3, Pre),
        xa_air_ra_liv_preds_pv(Blks, Nblks),
        xa_air_ra_pa_new(Nblks),
        xa_air_ra_pa_new(Nblks),
        0,
        EffMax
    ),
    [
        xa_air_ra_pa_to_vec(al_nth(0, Res), 0, Nblks, nil),
        xa_air_ra_pa_to_vec(al_nth(1, Res), 0, Nblks, nil),
        al_nth(2, Res),
        al_nth(3, Res),
        true
    ].

%% Checks whether all vregs carry valid IDs in `0..lim-1` so a fixed-width bitmask liveness solver applies.
xa_air_ra_liv_vregs_lim_ok_p(Vregs, I, N, Lim) ->
    case (I >= N) of
        true -> true;
        false ->
            Vid = al_at(al_at(Vregs, I), 0),
            case (is_number(Vid) andalso (Vid >= 0) andalso (Vid < Lim)) of
                true -> xa_air_ra_liv_vregs_lim_ok_p(Vregs, al_wrap((I + 1)), N, Lim);
                false -> nil
            end
    end.

%% 2-word (120-bit) bitmask liveness helpers for functions with 61..120 vregs.
%% Scans instruction use operands into a 2-word `(lo . hi)` use bitmask, skipping vregs already defined in the block.
xa_air_ra_liv_bm2_scan_uses(Opnds, D0, D1, U0, U1) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> al_cons(U0, U1);
        false ->
            V = al_at(al_car(Opnds), 1),
            case ((not is_number(V)) orelse (V < 0) orelse (V >= 120)) of
                true -> nil;
                false -> case (V < 60) of
                    true -> Bit = al_wrap((1 bsl (V band 63))),
                    xa_air_ra_liv_bm2_scan_uses(
                        al_cdr(Opnds),
                        D0,
                        D1,
                        case ((D0 band Bit) =:= 0) of
                            true -> (U0 bor Bit);
                            false -> U0
                        end,
                        U1
                    );
                    false -> Bit_1 = al_wrap((1 bsl (al_wrap((V - 60)) band 63))),
                    xa_air_ra_liv_bm2_scan_uses(
                        al_cdr(Opnds),
                        D0,
                        D1,
                        U0,
                        case ((D1 band Bit_1) =:= 0) of
                            true -> (U1 bor Bit_1);
                            false -> U1
                        end
                    )
                end
            end
    end.

%% Scans instruction def operands into a 2-word `(lo . hi)` def bitmask.
xa_air_ra_liv_bm2_scan_defs(Opnds, D0, D1) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> al_cons(D0, D1);
        false ->
            V = al_at(al_car(Opnds), 1),
            case ((not is_number(V)) orelse (V < 0) orelse (V >= 120)) of
                true -> nil;
                false -> case (V < 60) of
                    true -> xa_air_ra_liv_bm2_scan_defs(al_cdr(Opnds), (D0 bor al_wrap((1 bsl (V band 63)))), D1);
                    false -> xa_air_ra_liv_bm2_scan_defs(
                        al_cdr(Opnds),
                        D0,
                        (D1 bor al_wrap((1 bsl (al_wrap((V - 60)) band 63))))
                    )
                end
            end
    end.

%% Computes 2-word `(use-pair def-pair has-arena)` for one block's instructions.
xa_air_ra_liv_bm2_blk_ud(Minsts, I, N, U0, U1, D0, D1, HasA) ->
    case (I >= N) of
        true -> [al_cons(U0, U1), al_cons(D0, D1), HasA];
        false ->
            Mi = al_at(Minsts, I),
            Ha = case HasA of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not ((al_at(Mi, 4) band 16) =:= 0))
            end,
            Ur = xa_air_ra_liv_bm2_scan_uses(al_at(Mi, 1), D0, D1, U0, U1),
            case (Ur =:= nil orelse Ur =:= []) of
                true -> nil;
                false ->
                    Dr = xa_air_ra_liv_bm2_scan_defs(al_at(Mi, 2), D0, D1),
                    case (Dr =:= nil orelse Dr =:= []) of
                        true -> nil;
                        false ->
                            xa_air_ra_liv_bm2_blk_ud(
                                Minsts,
                                al_wrap((I + 1)),
                                N,
                                al_car(Ur),
                                al_cdr(Ur),
                                al_car(Dr),
                                al_cdr(Dr),
                                Ha
                            )
                    end
            end
    end.

%% Encodes a list of vreg IDs in `0..119` into a 2-word `(lo . hi)` bitmask, or nil on out-of-range.
xa_air_ra_bm2_from_list(Xs, W0, W1) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(W0, W1);
        false ->
            V = al_car(Xs),
            case ((not is_number(V)) orelse (V < 0) orelse (V >= 120)) of
                true -> nil;
                false -> case (V < 60) of
                    true -> xa_air_ra_bm2_from_list(al_cdr(Xs), (W0 bor al_wrap((1 bsl (V band 63)))), W1);
                    false -> xa_air_ra_bm2_from_list(al_cdr(Xs), W0, (W1 bor al_wrap((1 bsl (al_wrap((V - 60)) band 63)))))
                end
            end
    end.

%% Encodes edge-copy source vreg IDs in `0..119` into a 2-word `(lo . hi)` bitmask, or nil on out-of-range.
xa_air_ra_liv_bm2_ec_srcs(Pairs, W0, W1) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> al_cons(W0, W1);
        false ->
            V = al_cdr(al_car(Pairs)),
            case ((not is_number(V)) orelse (V < 0) orelse (V >= 120)) of
                true -> nil;
                false -> case (V < 60) of
                    true -> xa_air_ra_liv_bm2_ec_srcs(al_cdr(Pairs), (W0 bor al_wrap((1 bsl (V band 63)))), W1);
                    false -> xa_air_ra_liv_bm2_ec_srcs(al_cdr(Pairs), W0, (W1 bor al_wrap((1 bsl (al_wrap((V - 60)) band 63)))))
                end
            end
    end.

%% Builds a per-successor assoc list of 2-word edge-copy source bitmasks, or nil if out-of-range.
xa_air_ra_liv_bm2_ec_map(Ecs, EcMap) ->
    case (Ecs =:= nil orelse Ecs =:= []) of
        true ->
            case (EcMap =:= nil orelse EcMap =:= []) of
                true -> al_vec([]);
                false -> EcMap
            end;
        false ->
            E = al_car(Ecs),
            Sbid = al_nth(0, E),
            Srcs = xa_air_ra_liv_bm2_ec_srcs(al_nth(1, E), 0, 0),
            case (Srcs =:= nil orelse Srcs =:= []) of
                true -> nil;
                false ->
                    Prev = case (is_tuple(EcMap) andalso element(1, EcMap) =:= al_vec) of
                        true -> nil;
                        false -> xa_air_ra_alist_get_int(Sbid, EcMap)
                    end,
                    Merged = case (Prev =:= nil orelse Prev =:= []) of
                        true -> Srcs;
                        false -> al_cons((al_car(Prev) bor al_car(Srcs)), (al_cdr(Prev) bor al_cdr(Srcs)))
                    end,
                    xa_air_ra_liv_bm2_ec_map(
                        al_cdr(Ecs),
                        xa_air_ra_alist_put_int(
                            Sbid,
                            Merged,
                            case (is_tuple(EcMap) andalso element(1, EcMap) =:= al_vec) of
                                true -> nil;
                                false -> EcMap
                            end,
                            nil
                        )
                    )
            end
    end.

%% Precomputes 2-word bitmask tables and arena presence across all blocks; returns
%% `(use-vec def-vec param-vec ec-vec has-arena)` or nil.
xa_air_ra_liv_bm2_precompute(Blks, I, Nblks, UseAcc, DefAcc, ParamAcc, EcAcc, HasA) ->
    case (I >= Nblks) of
        true ->
            [
                xa_air_list_to_vec(lists:reverse(UseAcc)),
                xa_air_list_to_vec(lists:reverse(DefAcc)),
                xa_air_list_to_vec(lists:reverse(ParamAcc)),
                xa_air_list_to_vec(lists:reverse(EcAcc)),
                HasA
            ];
        false ->
            Blk = al_at(Blks, I),
            Minsts = al_at(Blk, 4),
            Ud = xa_air_ra_liv_bm2_blk_ud(Minsts, 0, al_len(Minsts), 0, 0, 0, 0, HasA),
            case (Ud =:= nil orelse Ud =:= []) of
                true -> nil;
                false ->
                    PBm = xa_air_ra_bm2_from_list(al_at(Blk, 3), 0, 0),
                    case (PBm =:= nil orelse PBm =:= []) of
                        true -> nil;
                        false ->
                            EcMap = xa_air_ra_liv_bm2_ec_map(al_at(Blk, 6), nil),
                            case (EcMap =:= nil orelse EcMap =:= []) of
                                true -> nil;
                                false ->
                                    xa_air_ra_liv_bm2_precompute(
                                        Blks,
                                        al_wrap((I + 1)),
                                        Nblks,
                                        al_cons(al_nth(0, Ud), UseAcc),
                                        al_cons(al_nth(1, Ud), DefAcc),
                                        al_cons(PBm, ParamAcc),
                                        al_cons(EcMap, EcAcc),
                                        al_nth(2, Ud)
                                    )
                            end
                    end
            end
    end.

%% 120-bit live-out of a block over its successors `succs` (live-in words `st[2s]`, `st[2s+1]`) into the scratch
%% slots `st[5n]`, `st[5n+1]`.
% local
% !unique: St: !i64-vec, -> !i64-vec
% -spec xa_air_ra_liv_bm2_out(any(), any(), any(), any(), any(), any(), list(integer())) -> list(integer()).
xa_air_ra_liv_bm2_out(Succs, N, ParamVec, EcMap, A0, A1, St) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> i64_vec_set(i64_vec_set(St, al_wrap((5 * N)), A0), al_wrap((al_wrap((5 * N)) + 1)), A1);
        false ->
            S = al_car(Succs),
            case ((S >= 0) andalso (S < N)) of
                true ->
                    Sp = al_at(ParamVec, S),
                    Ec = case (is_tuple(EcMap) andalso element(1, EcMap) =:= al_vec) of
                        true -> nil;
                        false -> xa_air_ra_alist_get_int(S, EcMap)
                    end,
                    E0 = (xa_air_ra_bm_andnot(al_at(St, al_wrap((2 * S))), al_car(Sp)) bor case (Ec =:= nil orelse Ec =:= []) of
    true -> 0;
    false -> al_car(Ec)
end),
                    E1 = (xa_air_ra_bm_andnot(al_at(St, al_wrap((al_wrap((2 * S)) + 1))), al_cdr(Sp)) bor case (Ec =:= nil orelse Ec =:= []) of
    true -> 0;
    false -> al_cdr(Ec)
end),
                    xa_air_ra_liv_bm2_out(al_cdr(Succs), N, ParamVec, EcMap, (A0 bor E0), (A1 bor E1), St);
                false -> xa_air_ra_liv_bm2_out(al_cdr(Succs), N, ParamVec, EcMap, A0, A1, St)
            end
    end.

%% 120-bit worklist (see the bitmask solver section comment, W = 2).
% local
% !unique: St: !i64-vec
% -spec xa_air_ra_liv_bm2_wl_loop(any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), list(integer()), any(), any()) -> any().
xa_air_ra_liv_bm2_wl_loop(Q, Wl, K, E, Blks, N, UseVec, DefVec, ParamVec, EcVec, Pv, St, Iters, MaxIters) ->
    case (K < E) of
        true -> B = al_at(Pv, al_wrap((al_wrap((2 * N)) + K))),
        case (Wl >= 0) of
            true -> Bit = al_wrap((1 bsl (B band 63))),
            case ((Wl band Bit) =:= 0) of
                true ->
                    xa_air_ra_liv_bm2_wl_loop(
                        xa_air_ra_q_push(B, Q),
                        (Wl bor Bit),
                        al_wrap((K + 1)),
                        E,
                        Blks,
                        N,
                        UseVec,
                        DefVec,
                        ParamVec,
                        EcVec,
                        Pv,
                        St,
                        Iters,
                        MaxIters
                    );
                false ->
                    xa_air_ra_liv_bm2_wl_loop(
                        Q,
                        Wl,
                        al_wrap((K + 1)),
                        E,
                        Blks,
                        N,
                        UseVec,
                        DefVec,
                        ParamVec,
                        EcVec,
                        Pv,
                        St,
                        Iters,
                        MaxIters
                    )
            end;
            false -> case (al_at(St, al_wrap((al_wrap((4 * N)) + B))) =:= 0) of
                true -> xa_air_ra_liv_bm2_wl_loop(
                    xa_air_ra_q_push(B, Q),
                    Wl,
                    al_wrap((K + 1)),
                    E,
                    Blks,
                    N,
                    UseVec,
                    DefVec,
                    ParamVec,
                    EcVec,
                    Pv,
                    i64_vec_set(St, al_wrap((al_wrap((4 * N)) + B)), 1),
                    Iters,
                    MaxIters
                );
                false -> xa_air_ra_liv_bm2_wl_loop(
                    Q,
                    Wl,
                    al_wrap((K + 1)),
                    E,
                    Blks,
                    N,
                    UseVec,
                    DefVec,
                    ParamVec,
                    EcVec,
                    Pv,
                    St,
                    Iters,
                    MaxIters
                )
            end
        end;
        false -> case al_truthy(xa_air_ra_q_empty_p(Q)) of
            true -> [St, Iters, nil];
            false -> case ((MaxIters > 0) andalso (Iters >= MaxIters)) of
                true -> [St, Iters, true];
                false -> Pop = xa_air_ra_q_pop(Q),
                Bid = al_car(Pop),
                Q1 = al_cdr(Pop),
                St1 = case (Wl < 0) of
                    true -> i64_vec_set(St, al_wrap((al_wrap((4 * N)) + Bid)), 0);
                    false -> St
                end,
                St2 = xa_air_ra_liv_bm2_out(al_at(al_at(Blks, Bid), 5), N, ParamVec, al_at(EcVec, Bid), 0, 0, St1),
                No0 = al_at(St2, al_wrap((5 * N))),
                No1 = al_at(St2, al_wrap((al_wrap((5 * N)) + 1))),
                Uv = al_at(UseVec, Bid),
                Dv = al_at(DefVec, Bid),
                Ni0 = (al_car(Uv) bor xa_air_ra_bm_andnot(No0, al_car(Dv))),
                Ni1 = (al_cdr(Uv) bor xa_air_ra_bm_andnot(No1, al_cdr(Dv))),
                Ib = al_wrap((2 * Bid)),
                Ob = al_wrap((al_wrap((2 * N)) + Ib)),
                InSame = ((Ni0 =:= al_at(St2, Ib)) andalso (Ni1 =:= al_at(St2, al_wrap((Ib + 1))))),
                OutSame = ((No0 =:= al_at(St2, Ob)) andalso (No1 =:= al_at(St2, al_wrap((Ob + 1))))),
                St3 = case al_truthy(OutSame) of
                    true -> St2;
                    false -> i64_vec_set(i64_vec_set(St2, Ob, No0), al_wrap((Ob + 1)), No1)
                end,
                St4 = case al_truthy(InSame) of
                    true -> St3;
                    false -> i64_vec_set(i64_vec_set(St3, Ib, Ni0), al_wrap((Ib + 1)), Ni1)
                end,
                Wl1 = case (Wl < 0) of
                    true -> Wl;
                    false -> xa_air_ra_bm_andnot(Wl, al_wrap((1 bsl (Bid band 63))))
                end,
                case al_truthy(InSame) of
                    true ->
                        xa_air_ra_liv_bm2_wl_loop(
                            Q1,
                            Wl1,
                            0,
                            0,
                            Blks,
                            N,
                            UseVec,
                            DefVec,
                            ParamVec,
                            EcVec,
                            Pv,
                            St4,
                            al_wrap((Iters + 1)),
                            MaxIters
                        );
                    false ->
                        xa_air_ra_liv_bm2_wl_loop(
                            Q1,
                            Wl1,
                            xa_air_ra_lp_start(Pv, Bid),
                            al_at(Pv, Bid),
                            Blks,
                            N,
                            UseVec,
                            DefVec,
                            ParamVec,
                            EcVec,
                            Pv,
                            St4,
                            al_wrap((Iters + 1)),
                            MaxIters
                        )
                end
            end
        end
    end.

%% Decodes the 2-word sets of blocks [i, n) at word base `base` of a 120-bit solver state `st` into canonical
%% ascending integer-set lists (a block vector).
xa_air_ra_liv_bm2_decode(St, Base, I, N, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            K = al_wrap((Base + al_wrap((2 * I)))),
            xa_air_ra_liv_bm2_decode(
                St,
                Base,
                al_wrap((I + 1)),
                N,
                al_cons(lists:reverse(xa_air_ra_bm_to_list_rev(
                    al_at(St, al_wrap((K + 1))),
                    60,
                    xa_air_ra_bm_to_list_rev(al_at(St, K), 0, nil)
                )), Acc)
            )
    end.

%% 4-word (240-bit) bitmask liveness helpers for functions with 121..240 vregs (zero inner loops).
%% Scans use operands into a 4-word `(vec u0 u1 u2 u3)` bitmask, skipping vregs already defined in the block.
xa_air_ra_liv_bm4_scan_uses(Opnds, D0, D1, D2, D3, U0, U1, U2, U3) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> al_vec([U0, U1, U2, U3]);
        false ->
            V = al_at(al_car(Opnds), 1),
            case ((not is_number(V)) orelse (V < 0) orelse (V >= 240)) of
                true -> nil;
                false -> case (V < 120) of
                    true -> case (V < 60) of
                        true ->
                            Bit = al_wrap((1 bsl (V band 63))),
                            xa_air_ra_liv_bm4_scan_uses(
                                al_cdr(Opnds),
                                D0,
                                D1,
                                D2,
                                D3,
                                case ((D0 band Bit) =:= 0) of
                                    true -> (U0 bor Bit);
                                    false -> U0
                                end,
                                U1,
                                U2,
                                U3
                            );
                        false ->
                            Bit_1 = al_wrap((1 bsl (al_wrap((V - 60)) band 63))),
                            xa_air_ra_liv_bm4_scan_uses(
                                al_cdr(Opnds),
                                D0,
                                D1,
                                D2,
                                D3,
                                U0,
                                case ((D1 band Bit_1) =:= 0) of
                                    true -> (U1 bor Bit_1);
                                    false -> U1
                                end,
                                U2,
                                U3
                            )
                    end;
                    false -> case (V < 180) of
                        true -> Bit_2 = al_wrap((1 bsl (al_wrap((V - 120)) band 63))),
                        xa_air_ra_liv_bm4_scan_uses(
                            al_cdr(Opnds),
                            D0,
                            D1,
                            D2,
                            D3,
                            U0,
                            U1,
                            case ((D2 band Bit_2) =:= 0) of
                                true -> (U2 bor Bit_2);
                                false -> U2
                            end,
                            U3
                        );
                        false -> Bit_3 = al_wrap((1 bsl (al_wrap((V - 180)) band 63))),
                        xa_air_ra_liv_bm4_scan_uses(
                            al_cdr(Opnds),
                            D0,
                            D1,
                            D2,
                            D3,
                            U0,
                            U1,
                            U2,
                            case ((D3 band Bit_3) =:= 0) of
                                true -> (U3 bor Bit_3);
                                false -> U3
                            end
                        )
                    end
                end
            end
    end.

%% Scans def operands into a 4-word `(vec d0 d1 d2 d3)` bitmask.
xa_air_ra_liv_bm4_scan_defs(Opnds, D0, D1, D2, D3) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> al_vec([D0, D1, D2, D3]);
        false ->
            V = al_at(al_car(Opnds), 1),
            case ((not is_number(V)) orelse (V < 0) orelse (V >= 240)) of
                true -> nil;
                false -> case (V < 120) of
                    true -> case (V < 60) of
                        true -> xa_air_ra_liv_bm4_scan_defs(al_cdr(Opnds), (D0 bor al_wrap((1 bsl (V band 63)))), D1, D2, D3);
                        false ->
                            xa_air_ra_liv_bm4_scan_defs(
                                al_cdr(Opnds),
                                D0,
                                (D1 bor al_wrap((1 bsl (al_wrap((V - 60)) band 63)))),
                                D2,
                                D3
                            )
                    end;
                    false -> case (V < 180) of
                        true -> xa_air_ra_liv_bm4_scan_defs(
                            al_cdr(Opnds),
                            D0,
                            D1,
                            (D2 bor al_wrap((1 bsl (al_wrap((V - 120)) band 63)))),
                            D3
                        );
                        false -> xa_air_ra_liv_bm4_scan_defs(
                            al_cdr(Opnds),
                            D0,
                            D1,
                            D2,
                            (D3 bor al_wrap((1 bsl (al_wrap((V - 180)) band 63))))
                        )
                    end
                end
            end
    end.

%% Computes 4-word `(use-vec def-vec has-arena)` for one block's instructions.
xa_air_ra_liv_bm4_blk_ud(Minsts, I, N, U0, U1, U2, U3, D0, D1, D2, D3, HasA) ->
    case (I >= N) of
        true -> [al_vec([U0, U1, U2, U3]), al_vec([D0, D1, D2, D3]), HasA];
        false ->
            Mi = al_at(Minsts, I),
            Ha = case HasA of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not ((al_at(Mi, 4) band 16) =:= 0))
            end,
            Ur = xa_air_ra_liv_bm4_scan_uses(al_at(Mi, 1), D0, D1, D2, D3, U0, U1, U2, U3),
            case (Ur =:= nil orelse Ur =:= []) of
                true -> nil;
                false ->
                    Dr = xa_air_ra_liv_bm4_scan_defs(al_at(Mi, 2), D0, D1, D2, D3),
                    case (Dr =:= nil orelse Dr =:= []) of
                        true -> nil;
                        false ->
                            xa_air_ra_liv_bm4_blk_ud(
                                Minsts,
                                al_wrap((I + 1)),
                                N,
                                al_at(Ur, 0),
                                al_at(Ur, 1),
                                al_at(Ur, 2),
                                al_at(Ur, 3),
                                al_at(Dr, 0),
                                al_at(Dr, 1),
                                al_at(Dr, 2),
                                al_at(Dr, 3),
                                Ha
                            )
                    end
            end
    end.

%% Encodes integer IDs in `0..239` into a 4-word vector bitmask, or nil on out-of-range.
xa_air_ra_bm4_from_list(Xs, W0, W1, W2, W3) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_vec([W0, W1, W2, W3]);
        false ->
            V = al_car(Xs),
            case ((not is_number(V)) orelse (V < 0) orelse (V >= 240)) of
                true -> nil;
                false -> case (V < 120) of
                    true -> case (V < 60) of
                        true -> xa_air_ra_bm4_from_list(al_cdr(Xs), (W0 bor al_wrap((1 bsl (V band 63)))), W1, W2, W3);
                        false ->
                            xa_air_ra_bm4_from_list(
                                al_cdr(Xs),
                                W0,
                                (W1 bor al_wrap((1 bsl (al_wrap((V - 60)) band 63)))),
                                W2,
                                W3
                            )
                    end;
                    false -> case (V < 180) of
                        true -> xa_air_ra_bm4_from_list(
                            al_cdr(Xs),
                            W0,
                            W1,
                            (W2 bor al_wrap((1 bsl (al_wrap((V - 120)) band 63)))),
                            W3
                        );
                        false -> xa_air_ra_bm4_from_list(
                            al_cdr(Xs),
                            W0,
                            W1,
                            W2,
                            (W3 bor al_wrap((1 bsl (al_wrap((V - 180)) band 63))))
                        )
                    end
                end
            end
    end.

%% Encodes edge-copy source vreg IDs in `0..239` into a 4-word vector bitmask, or nil on out-of-range.
xa_air_ra_liv_bm4_ec_srcs(Pairs, W0, W1, W2, W3) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> al_vec([W0, W1, W2, W3]);
        false ->
            V = al_cdr(al_car(Pairs)),
            case ((not is_number(V)) orelse (V < 0) orelse (V >= 240)) of
                true -> nil;
                false -> case (V < 120) of
                    true -> case (V < 60) of
                        true -> xa_air_ra_liv_bm4_ec_srcs(al_cdr(Pairs), (W0 bor al_wrap((1 bsl (V band 63)))), W1, W2, W3);
                        false ->
                            xa_air_ra_liv_bm4_ec_srcs(
                                al_cdr(Pairs),
                                W0,
                                (W1 bor al_wrap((1 bsl (al_wrap((V - 60)) band 63)))),
                                W2,
                                W3
                            )
                    end;
                    false -> case (V < 180) of
                        true -> xa_air_ra_liv_bm4_ec_srcs(
                            al_cdr(Pairs),
                            W0,
                            W1,
                            (W2 bor al_wrap((1 bsl (al_wrap((V - 120)) band 63)))),
                            W3
                        );
                        false -> xa_air_ra_liv_bm4_ec_srcs(
                            al_cdr(Pairs),
                            W0,
                            W1,
                            W2,
                            (W3 bor al_wrap((1 bsl (al_wrap((V - 180)) band 63))))
                        )
                    end
                end
            end
    end.

%% Builds a per-successor assoc list of 4-word edge-copy source bitmasks, or nil if out-of-range.
xa_air_ra_liv_bm4_ec_map(Ecs, EcMap) ->
    case (Ecs =:= nil orelse Ecs =:= []) of
        true ->
            case (EcMap =:= nil orelse EcMap =:= []) of
                true -> al_vec([]);
                false -> EcMap
            end;
        false ->
            E = al_car(Ecs),
            Sbid = al_nth(0, E),
            Srcs = xa_air_ra_liv_bm4_ec_srcs(al_nth(1, E), 0, 0, 0, 0),
            case (Srcs =:= nil orelse Srcs =:= []) of
                true -> nil;
                false ->
                    Prev = case (is_tuple(EcMap) andalso element(1, EcMap) =:= al_vec) of
                        true -> nil;
                        false -> xa_air_ra_alist_get_int(Sbid, EcMap)
                    end,
                    Merged = case (Prev =:= nil orelse Prev =:= []) of
                        true -> Srcs;
                        false ->
                            al_vec([
                                (al_at(Prev, 0) bor al_at(Srcs, 0)),
                                (al_at(Prev, 1) bor al_at(Srcs, 1)),
                                (al_at(Prev, 2) bor al_at(Srcs, 2)),
                                (al_at(Prev, 3) bor al_at(Srcs, 3))
                            ])
                    end,
                    xa_air_ra_liv_bm4_ec_map(
                        al_cdr(Ecs),
                        xa_air_ra_alist_put_int(
                            Sbid,
                            Merged,
                            case (is_tuple(EcMap) andalso element(1, EcMap) =:= al_vec) of
                                true -> nil;
                                false -> EcMap
                            end,
                            nil
                        )
                    )
            end
    end.

%% Precomputes 4-word bitmask tables and arena presence across all blocks; returns
%% `(use-vec def-vec param-vec ec-vec has-arena)` or nil.
xa_air_ra_liv_bm4_precompute(Blks, I, Nblks, UseAcc, DefAcc, ParamAcc, EcAcc, HasA) ->
    case (I >= Nblks) of
        true ->
            [
                xa_air_list_to_vec(lists:reverse(UseAcc)),
                xa_air_list_to_vec(lists:reverse(DefAcc)),
                xa_air_list_to_vec(lists:reverse(ParamAcc)),
                xa_air_list_to_vec(lists:reverse(EcAcc)),
                HasA
            ];
        false ->
            Blk = al_at(Blks, I),
            Minsts = al_at(Blk, 4),
            Ud = xa_air_ra_liv_bm4_blk_ud(Minsts, 0, al_len(Minsts), 0, 0, 0, 0, 0, 0, 0, 0, HasA),
            case (Ud =:= nil orelse Ud =:= []) of
                true -> nil;
                false ->
                    PBm = xa_air_ra_bm4_from_list(al_at(Blk, 3), 0, 0, 0, 0),
                    case (PBm =:= nil orelse PBm =:= []) of
                        true -> nil;
                        false ->
                            EcMap = xa_air_ra_liv_bm4_ec_map(al_at(Blk, 6), nil),
                            case (EcMap =:= nil orelse EcMap =:= []) of
                                true -> nil;
                                false ->
                                    xa_air_ra_liv_bm4_precompute(
                                        Blks,
                                        al_wrap((I + 1)),
                                        Nblks,
                                        al_cons(al_nth(0, Ud), UseAcc),
                                        al_cons(al_nth(1, Ud), DefAcc),
                                        al_cons(PBm, ParamAcc),
                                        al_cons(EcMap, EcAcc),
                                        al_nth(2, Ud)
                                    )
                            end
                    end
            end
    end.

%% 240-bit live-out of a block over its successors `succs` (live-in words `st[4s..4s+3]`) into the scratch slots
%% `st[9n..9n+3]`.
% local
% !unique: St: !i64-vec, -> !i64-vec
% -spec xa_air_ra_liv_bm4_out(any(), any(), any(), any(), any(), any(), any(), any(), list(integer())) -> list(integer()).
xa_air_ra_liv_bm4_out(Succs, N, ParamVec, EcMap, A0, A1, A2, A3, St) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true ->
            X = al_wrap((9 * N)),
            i64_vec_set(
                i64_vec_set(i64_vec_set(i64_vec_set(St, X, A0), al_wrap((X + 1)), A1), al_wrap((X + 2)), A2),
                al_wrap((X + 3)),
                A3
            );
        false ->
            S = al_car(Succs),
            case ((S >= 0) andalso (S < N)) of
                true ->
                    Sp = al_at(ParamVec, S),
                    Ec = case (is_tuple(EcMap) andalso element(1, EcMap) =:= al_vec) of
                        true -> nil;
                        false -> xa_air_ra_alist_get_int(S, EcMap)
                    end,
                    B = al_wrap((4 * S)),
                    E0 = (xa_air_ra_bm_andnot(al_at(St, B), al_at(Sp, 0)) bor case (Ec =:= nil orelse Ec =:= []) of
    true -> 0;
    false -> al_at(Ec, 0)
end),
                    E1 = (xa_air_ra_bm_andnot(al_at(St, al_wrap((B + 1))), al_at(Sp, 1)) bor case (Ec =:= nil orelse Ec =:= []) of
    true -> 0;
    false -> al_at(Ec, 1)
end),
                    E2 = (xa_air_ra_bm_andnot(al_at(St, al_wrap((B + 2))), al_at(Sp, 2)) bor case (Ec =:= nil orelse Ec =:= []) of
    true -> 0;
    false -> al_at(Ec, 2)
end),
                    E3 = (xa_air_ra_bm_andnot(al_at(St, al_wrap((B + 3))), al_at(Sp, 3)) bor case (Ec =:= nil orelse Ec =:= []) of
    true -> 0;
    false -> al_at(Ec, 3)
end),
                    xa_air_ra_liv_bm4_out(
                        al_cdr(Succs),
                        N,
                        ParamVec,
                        EcMap,
                        (A0 bor E0),
                        (A1 bor E1),
                        (A2 bor E2),
                        (A3 bor E3),
                        St
                    );
                false -> xa_air_ra_liv_bm4_out(al_cdr(Succs), N, ParamVec, EcMap, A0, A1, A2, A3, St)
            end
    end.

%% 240-bit worklist (see the bitmask solver section comment, W = 4).
% local
% !unique: St: !i64-vec
% -spec xa_air_ra_liv_bm4_wl_loop(any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), list(integer()), any(), any()) -> any().
xa_air_ra_liv_bm4_wl_loop(Q, Wl, K, E, Blks, N, UseVec, DefVec, ParamVec, EcVec, Pv, St, Iters, MaxIters) ->
    case (K < E) of
        true -> B = al_at(Pv, al_wrap((al_wrap((2 * N)) + K))),
        case (Wl >= 0) of
            true -> Bit = al_wrap((1 bsl (B band 63))),
            case ((Wl band Bit) =:= 0) of
                true ->
                    xa_air_ra_liv_bm4_wl_loop(
                        xa_air_ra_q_push(B, Q),
                        (Wl bor Bit),
                        al_wrap((K + 1)),
                        E,
                        Blks,
                        N,
                        UseVec,
                        DefVec,
                        ParamVec,
                        EcVec,
                        Pv,
                        St,
                        Iters,
                        MaxIters
                    );
                false ->
                    xa_air_ra_liv_bm4_wl_loop(
                        Q,
                        Wl,
                        al_wrap((K + 1)),
                        E,
                        Blks,
                        N,
                        UseVec,
                        DefVec,
                        ParamVec,
                        EcVec,
                        Pv,
                        St,
                        Iters,
                        MaxIters
                    )
            end;
            false -> case (al_at(St, al_wrap((al_wrap((8 * N)) + B))) =:= 0) of
                true -> xa_air_ra_liv_bm4_wl_loop(
                    xa_air_ra_q_push(B, Q),
                    Wl,
                    al_wrap((K + 1)),
                    E,
                    Blks,
                    N,
                    UseVec,
                    DefVec,
                    ParamVec,
                    EcVec,
                    Pv,
                    i64_vec_set(St, al_wrap((al_wrap((8 * N)) + B)), 1),
                    Iters,
                    MaxIters
                );
                false -> xa_air_ra_liv_bm4_wl_loop(
                    Q,
                    Wl,
                    al_wrap((K + 1)),
                    E,
                    Blks,
                    N,
                    UseVec,
                    DefVec,
                    ParamVec,
                    EcVec,
                    Pv,
                    St,
                    Iters,
                    MaxIters
                )
            end
        end;
        false -> case al_truthy(xa_air_ra_q_empty_p(Q)) of
            true -> [St, Iters, nil];
            false -> case ((MaxIters > 0) andalso (Iters >= MaxIters)) of
                true -> [St, Iters, true];
                false -> Pop = xa_air_ra_q_pop(Q),
                Bid = al_car(Pop),
                Q1 = al_cdr(Pop),
                St1 = case (Wl < 0) of
                    true -> i64_vec_set(St, al_wrap((al_wrap((8 * N)) + Bid)), 0);
                    false -> St
                end,
                St2 = xa_air_ra_liv_bm4_out(al_at(al_at(Blks, Bid), 5), N, ParamVec, al_at(EcVec, Bid), 0, 0, 0, 0, St1),
                X = al_wrap((9 * N)),
                No0 = al_at(St2, X),
                No1 = al_at(St2, al_wrap((X + 1))),
                No2 = al_at(St2, al_wrap((X + 2))),
                No3 = al_at(St2, al_wrap((X + 3))),
                Uv = al_at(UseVec, Bid),
                Dv = al_at(DefVec, Bid),
                Ni0 = (al_at(Uv, 0) bor xa_air_ra_bm_andnot(No0, al_at(Dv, 0))),
                Ni1 = (al_at(Uv, 1) bor xa_air_ra_bm_andnot(No1, al_at(Dv, 1))),
                Ni2 = (al_at(Uv, 2) bor xa_air_ra_bm_andnot(No2, al_at(Dv, 2))),
                Ni3 = (al_at(Uv, 3) bor xa_air_ra_bm_andnot(No3, al_at(Dv, 3))),
                Ib = al_wrap((4 * Bid)),
                Ob = al_wrap((al_wrap((4 * N)) + Ib)),
                InSame = ((Ni0 =:= al_at(St2, Ib)) andalso
                    (Ni1 =:= al_at(St2, al_wrap((Ib + 1)))) andalso
                    (Ni2 =:= al_at(St2, al_wrap((Ib + 2)))) andalso
                    (Ni3 =:= al_at(St2, al_wrap((Ib + 3))))),
                OutSame = ((No0 =:= al_at(St2, Ob)) andalso
                    (No1 =:= al_at(St2, al_wrap((Ob + 1)))) andalso
                    (No2 =:= al_at(St2, al_wrap((Ob + 2)))) andalso
                    (No3 =:= al_at(St2, al_wrap((Ob + 3))))),
                St3 = case al_truthy(OutSame) of
                    true -> St2;
                    false ->
                        i64_vec_set(
                            i64_vec_set(i64_vec_set(i64_vec_set(St2, Ob, No0), al_wrap((Ob + 1)), No1), al_wrap((Ob + 2)), No2),
                            al_wrap((Ob + 3)),
                            No3
                        )
                end,
                St4 = case al_truthy(InSame) of
                    true -> St3;
                    false ->
                        i64_vec_set(
                            i64_vec_set(i64_vec_set(i64_vec_set(St3, Ib, Ni0), al_wrap((Ib + 1)), Ni1), al_wrap((Ib + 2)), Ni2),
                            al_wrap((Ib + 3)),
                            Ni3
                        )
                end,
                Wl1 = case (Wl < 0) of
                    true -> Wl;
                    false -> xa_air_ra_bm_andnot(Wl, al_wrap((1 bsl (Bid band 63))))
                end,
                case al_truthy(InSame) of
                    true ->
                        xa_air_ra_liv_bm4_wl_loop(
                            Q1,
                            Wl1,
                            0,
                            0,
                            Blks,
                            N,
                            UseVec,
                            DefVec,
                            ParamVec,
                            EcVec,
                            Pv,
                            St4,
                            al_wrap((Iters + 1)),
                            MaxIters
                        );
                    false ->
                        xa_air_ra_liv_bm4_wl_loop(
                            Q1,
                            Wl1,
                            xa_air_ra_lp_start(Pv, Bid),
                            al_at(Pv, Bid),
                            Blks,
                            N,
                            UseVec,
                            DefVec,
                            ParamVec,
                            EcVec,
                            Pv,
                            St4,
                            al_wrap((Iters + 1)),
                            MaxIters
                        )
                end
            end
        end
    end.

%% Decodes the 4-word sets of blocks [i, n) at word base `base` of a 240-bit solver state `st` into canonical
%% ascending integer-set lists (a block vector).
xa_air_ra_liv_bm4_decode(St, Base, I, N, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            K = al_wrap((Base + al_wrap((4 * I)))),
            xa_air_ra_liv_bm4_decode(
                St,
                Base,
                al_wrap((I + 1)),
                N,
                al_cons(lists:reverse(xa_air_ra_bm_to_list_rev(
                    al_at(St, al_wrap((K + 3))),
                    180,
                    xa_air_ra_bm_to_list_rev(
                        al_at(St, al_wrap((K + 2))),
                        120,
                        xa_air_ra_bm_to_list_rev(
                            al_at(St, al_wrap((K + 1))),
                            60,
                            xa_air_ra_bm_to_list_rev(al_at(St, K), 0, nil)
                        )
                    )
                )), Acc)
            )
    end.

%% General-solver liveness of `mfn` reporting the arena presence `has-a` found by a bitmask precompute (the fallback of
%% the bitmask solvers for functions whose state vector would exceed the in-place size cap).
xa_air_ra_liveness_general_ha(Mfn, Order, MaxIters, HasA) ->
    G = xa_air_ra_liveness_general(Mfn, Order, MaxIters),
    [al_nth(0, G), al_nth(1, G), al_nth(2, G), al_nth(3, G), HasA].

%% Stage-0 macro expanding one fixed-width (W = 2/4 words) bitmask liveness branch with zero indirection.
% @macro
xa_air_ra_liv_bm_dispatch(W, MaxBlks, PreFn, WlFn, DecFn) ->
    Pre = 'pre#',
    Front = 'front#',
    Wl = 'wl#',
    Eff = 'eff#',
    Res = 'res#',
    St = 'st#',
    ['let', [[Pre, [PreFn, blks, 0, nblks, nil, nil, nil, nil, nil]]], ['cond', [[null, Pre], ['xa-air-ra-liveness-general', mfn, order, 'max-iters']], [['fx>', nblks, MaxBlks], ['xa-air-ra-liveness-general-ha', mfn, order, 'max-iters', [nth, 4, Pre]]], [true, ['let*', [[Front, [reverse, order]], [Wl, ['xa-air-ra-liv-st-wl', Front, nblks]], [Eff, ['if', ['and', [numberp, 'max-iters'], ['fx>', 'max-iters', 0]], 'max-iters', ['fx*', nblks, 32]]], [Res, [WlFn, [cons, Front, nil], Wl, 0, 0, blks, nblks, [nth, 0, Pre], [nth, 1, Pre], [nth, 2, Pre], [nth, 3, Pre], ['xa-air-ra-liv-preds-pv', blks, nblks], ['xa-air-ra-liv-st-new', Front, Wl, W, nblks], 0, Eff]], [St, [nth, 0, Res]]], [list, [DecFn, St, 0, 0, nblks, nil], [DecFn, St, ['fx*', W, nblks], 0, nblks, nil], [nth, 1, Res], [nth, 2, Res], [nth, 4, Pre]]]]]].

%% Sets bit `v` in `(nw+1)`-word `!i64-vec` `bv` (slot `nw` marks out-of-range); returns updated `bv`.
% local
% !unique: Bv: !i64-vec, -> !i64-vec
% -spec xa_air_ra_bmn_set(list(integer()), any(), integer(), integer()) -> list(integer()).
xa_air_ra_bmn_set(Bv, V, Nw, Lim) ->
    case ((not is_number(V)) orelse (V < 0) orelse (V >= Lim)) of
        true -> i64_vec_set(Bv, Nw, 1);
        false ->
            W = al_wrap(al_div(V, 60)),
            B = al_wrap((V - al_wrap((W * 60)))),
            i64_vec_set(Bv, W, (al_at(Bv, W) bor al_wrap((1 bsl (B band 63)))))
    end.

%% Fused single-function `!i64-vec` block use/def scanner (keeps both `uv` and `dv` uniquely owned without borrows).
% local
% !unique: Uv: !i64-vec, Dv: !i64-vec
% -spec xa_air_ra_liv_bmn_blk_ud(any(), integer(), integer(), integer(), integer(), any(), any(), list(integer()), list(integer()), any()) -> any().
xa_air_ra_liv_bmn_blk_ud(Minsts, I, N, Nw, Lim, Uops, Dops, Uv, Dv, HasA) ->
    case (is_list(Uops) andalso Uops =/= []) of
        true -> V = al_at(al_car(Uops), 1),
        case ((not is_number(V)) orelse (V < 0) orelse (V >= Lim)) of
            true -> xa_air_ra_liv_bmn_blk_ud(
                Minsts,
                I,
                N,
                Nw,
                Lim,
                al_cdr(Uops),
                Dops,
                i64_vec_set(Uv, Nw, 1),
                Dv,
                HasA
            );
            false -> W = al_wrap(al_div(V, 60)),
            Bit = al_wrap((1 bsl (al_wrap((V - al_wrap((W * 60)))) band 63))),
            xa_air_ra_liv_bmn_blk_ud(
                Minsts,
                I,
                N,
                Nw,
                Lim,
                al_cdr(Uops),
                Dops,
                case ((al_at(Dv, W) band Bit) =:= 0) of
                    true -> i64_vec_set(Uv, W, (al_at(Uv, W) bor Bit));
                    false -> Uv
                end,
                Dv,
                HasA
            )
        end;
        false -> case (is_list(Dops) andalso Dops =/= []) of
            true -> xa_air_ra_liv_bmn_blk_ud(
                Minsts,
                I,
                N,
                Nw,
                Lim,
                nil,
                al_cdr(Dops),
                Uv,
                xa_air_ra_bmn_set(Dv, al_at(al_car(Dops), 1), Nw, Lim),
                HasA
            );
            false -> case (I >= N) of
                true -> case ((al_at(Uv, Nw) =:= 0) andalso (al_at(Dv, Nw) =:= 0)) of
                    true -> [Uv, Dv, HasA];
                    false -> nil
                end;
                false -> Mi = al_at(Minsts, I),
                xa_air_ra_liv_bmn_blk_ud(
                    Minsts,
                    al_wrap((I + 1)),
                    N,
                    Nw,
                    Lim,
                    al_at(Mi, 1),
                    al_at(Mi, 2),
                    Uv,
                    Dv,
                    case HasA of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (not ((al_at(Mi, 4) band 16) =:= 0))
                    end
                )
            end
        end
    end.

%% Encodes vreg list `xs` into an `(nw+1)`-word `!i64-vec` (slot `nw` flags OOB).
% local
% !unique: Bv: !i64-vec, -> !i64-vec
% -spec xa_air_ra_bmn_from_list(any(), integer(), integer(), list(integer())) -> list(integer()).
xa_air_ra_bmn_from_list(Xs, Nw, Lim, Bv) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Bv;
        false -> xa_air_ra_bmn_from_list(al_cdr(Xs), Nw, Lim, xa_air_ra_bmn_set(Bv, al_car(Xs), Nw, Lim))
    end.

%% Encodes edge-copy source vreg IDs into `(nw+1)`-word `!i64-vec` `bv` (slot `nw` flags OOB).
% local
% !unique: Bv: !i64-vec, -> !i64-vec
% -spec xa_air_ra_liv_bmn_ec_srcs(any(), integer(), integer(), list(integer())) -> list(integer()).
xa_air_ra_liv_bmn_ec_srcs(Pairs, Nw, Lim, Bv) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Bv;
        false ->
            xa_air_ra_liv_bmn_ec_srcs(
                al_cdr(Pairs),
                Nw,
                Lim,
                xa_air_ra_bmn_set(Bv, al_cdr(al_car(Pairs)), Nw, Lim)
            )
    end.

%% Bitwise-ORs `nw` words of `b` into `!i64-vec` `a`.
% local
% !unique: A: !i64-vec, -> !i64-vec
% -spec xa_air_ra_bmn_or_into(integer(), integer(), list(integer()), any()) -> list(integer()).
xa_air_ra_bmn_or_into(W, Nw, A, B) ->
    case (W >= Nw) of
        true -> A;
        false -> xa_air_ra_bmn_or_into(al_wrap((W + 1)), Nw, i64_vec_set(A, W, (al_at(A, W) bor al_at(B, W))), B)
    end.

%% Builds a per-successor assoc list of `nw`-word edge-copy source `i64-vec`s, or nil on out-of-range.
% local
% -spec xa_air_ra_liv_bmn_ec_map(any(), integer(), integer(), any()) -> any().
xa_air_ra_liv_bmn_ec_map(Ecs, Nw, Lim, EcMap) ->
    case (Ecs =:= nil orelse Ecs =:= []) of
        true ->
            case (EcMap =:= nil orelse EcMap =:= []) of
                true -> al_vec([]);
                false -> EcMap
            end;
        false ->
            E = al_car(Ecs),
            Sbid = al_nth(0, E),
            Srcs = xa_air_ra_liv_bmn_ec_srcs(al_nth(1, E), Nw, Lim, al_vec(lists:duplicate(al_wrap((Nw + 1)), 0))),
            case (not (al_at(Srcs, Nw) =:= 0)) of
                true -> nil;
                false ->
                    Prev = case (is_tuple(EcMap) andalso element(1, EcMap) =:= al_vec) of
                        true -> nil;
                        false -> xa_air_ra_alist_get_int(Sbid, EcMap)
                    end,
                    Merged = case (Prev =:= nil orelse Prev =:= []) of
                        true -> Srcs;
                        false -> xa_air_ra_bmn_or_into(0, Nw, Srcs, Prev)
                    end,
                    xa_air_ra_liv_bmn_ec_map(
                        al_cdr(Ecs),
                        Nw,
                        Lim,
                        xa_air_ra_alist_put_int(
                            Sbid,
                            Merged,
                            case (is_tuple(EcMap) andalso element(1, EcMap) =:= al_vec) of
                                true -> nil;
                                false -> EcMap
                            end,
                            nil
                        )
                    )
            end
    end.

%% Precomputes `nw`-word bitmask tables and arena presence across all blocks.
% local
% -spec xa_air_ra_liv_bmn_pre(any(), integer(), integer(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_ra_liv_bmn_pre(Blks, I, Nblks, Nw, Lim, UseAcc, DefAcc, ParamAcc, EcAcc, HasA) ->
    case (I >= Nblks) of
        true ->
            [
                xa_air_list_to_vec(lists:reverse(UseAcc)),
                xa_air_list_to_vec(lists:reverse(DefAcc)),
                xa_air_list_to_vec(lists:reverse(ParamAcc)),
                xa_air_list_to_vec(lists:reverse(EcAcc)),
                HasA
            ];
        false ->
            Blk = al_at(Blks, I),
            Minsts = al_at(Blk, 4),
            Ud = xa_air_ra_liv_bmn_blk_ud(
                Minsts,
                0,
                al_len(Minsts),
                Nw,
                Lim,
                nil,
                nil,
                al_vec(lists:duplicate(al_wrap((Nw + 1)), 0)),
                al_vec(lists:duplicate(al_wrap((Nw + 1)), 0)),
                HasA
            ),
            case (Ud =:= nil orelse Ud =:= []) of
                true -> nil;
                false ->
                    PBm = xa_air_ra_bmn_from_list(al_at(Blk, 3), Nw, Lim, al_vec(lists:duplicate(al_wrap((Nw + 1)), 0))),
                    case (not (al_at(PBm, Nw) =:= 0)) of
                        true -> nil;
                        false ->
                            EcMap = xa_air_ra_liv_bmn_ec_map(al_at(Blk, 6), Nw, Lim, nil),
                            case (EcMap =:= nil orelse EcMap =:= []) of
                                true -> nil;
                                false ->
                                    xa_air_ra_liv_bmn_pre(
                                        Blks,
                                        al_wrap((I + 1)),
                                        Nblks,
                                        Nw,
                                        Lim,
                                        al_cons(al_nth(0, Ud), UseAcc),
                                        al_cons(al_nth(1, Ud), DefAcc),
                                        al_cons(PBm, ParamAcc),
                                        al_cons(EcMap, EcAcc),
                                        al_nth(2, Ud)
                                    )
                            end
                    end
            end
    end.

%% Zeros `nw` scratch words starting at `scr` in `!i64-vec` `st`.
% local
% !unique: St: !i64-vec, -> !i64-vec
% -spec xa_air_ra_liv_bmn_zero(integer(), integer(), integer(), list(integer())) -> list(integer()).
xa_air_ra_liv_bmn_zero(J, Nw, Scr, St) ->
    case (J >= Nw) of
        true -> St;
        false -> xa_air_ra_liv_bmn_zero(al_wrap((J + 1)), Nw, Scr, i64_vec_set(St, al_wrap((Scr + J)), 0))
    end.

%% ORs one successor's `(live-in(s) & ~param(s)) | ec(b->s)` into scratch `[scr, scr + nw)`.
% local
% !unique: St: !i64-vec, -> !i64-vec
% -spec xa_air_ra_liv_bmn_or_succ(integer(), integer(), integer(), integer(), any(), any(), list(integer())) -> list(integer()).
xa_air_ra_liv_bmn_or_succ(J, Nw, Sbase, Scr, Sp, Ec, St) ->
    case (J >= Nw) of
        true -> St;
        false ->
            E = (xa_air_ra_bm_andnot(al_at(St, al_wrap((Sbase + J))), al_at(Sp, J)) bor case (Ec =:= nil orelse Ec =:= []) of
    true -> 0;
    false -> al_at(Ec, J)
end),
            Cur = al_at(St, al_wrap((Scr + J))),
            Nv = (Cur bor E),
            xa_air_ra_liv_bmn_or_succ(
                al_wrap((J + 1)),
                Nw,
                Sbase,
                Scr,
                Sp,
                Ec,
                case (Nv =:= Cur) of
                    true -> St;
                    false -> i64_vec_set(St, al_wrap((Scr + J)), Nv)
                end
            )
    end.

%% Accumulates `nw`-word live-out over successors `succs` into scratch `[scr, scr + nw)`.
% local
% !unique: St: !i64-vec, -> !i64-vec
% -spec xa_air_ra_liv_bmn_out(any(), integer(), integer(), integer(), any(), any(), list(integer())) -> list(integer()).
xa_air_ra_liv_bmn_out(Succs, N, Nw, Scr, ParamVec, EcMap, St) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> St;
        false ->
            S = al_car(Succs),
            case ((S >= 0) andalso (S < N)) of
                true ->
                    Sp = al_at(ParamVec, S),
                    Ec = case (is_tuple(EcMap) andalso element(1, EcMap) =:= al_vec) of
                        true -> nil;
                        false -> xa_air_ra_alist_get_int(S, EcMap)
                    end,
                    xa_air_ra_liv_bmn_out(
                        al_cdr(Succs),
                        N,
                        Nw,
                        Scr,
                        ParamVec,
                        EcMap,
                        xa_air_ra_liv_bmn_or_succ(0, Nw, al_wrap((Nw * S)), Scr, Sp, Ec, St)
                    );
                false -> xa_air_ra_liv_bmn_out(al_cdr(Succs), N, Nw, Scr, ParamVec, EcMap, St)
            end
    end.

%% Commits scratch live-out and recomputes live-in for block `bid`, setting `st[scr]` to 1 iff live-in changed.
% local
% !unique: St: !i64-vec, -> !i64-vec
% -spec xa_air_ra_liv_bmn_commit(integer(), integer(), integer(), integer(), integer(), any(), any(), integer(), list(integer())) -> list(integer()).
xa_air_ra_liv_bmn_commit(J, Nw, Ib, Ob, Scr, Uv, Dv, Chg, St) ->
    case (J >= Nw) of
        true -> i64_vec_set(St, Scr, Chg);
        false ->
            No = al_at(St, al_wrap((Scr + J))),
            Ni = (al_at(Uv, J) bor xa_air_ra_bm_andnot(No, al_at(Dv, J))),
            Oi = al_at(St, al_wrap((Ib + J))),
            Oo = al_at(St, al_wrap((Ob + J))),
            St1 = case (No =:= Oo) of
                true -> St;
                false -> i64_vec_set(St, al_wrap((Ob + J)), No)
            end,
            St2 = case (Ni =:= Oi) of
                true -> St1;
                false -> i64_vec_set(St1, al_wrap((Ib + J)), Ni)
            end,
            xa_air_ra_liv_bmn_commit(
                al_wrap((J + 1)),
                Nw,
                Ib,
                Ob,
                Scr,
                Uv,
                Dv,
                case (Ni =:= Oi) of
                    true -> Chg;
                    false -> 1
                end,
                St2
            )
    end.

%% General `nw`-word FIFO worklist liveness solver (same termination/truncation contract as 60/120/240-bit solvers).
% local
% !unique: St: !i64-vec
% -spec xa_air_ra_liv_bmn_wl(any(), any(), integer(), integer(), any(), list(integer()), integer()) -> any().
xa_air_ra_liv_bmn_wl(Q, Wl, K, E, Cx, St, Iters) ->
    Blks = al_at(Cx, 0),
    N = al_at(Cx, 1),
    Nw = al_at(Cx, 2),
    Fbase = al_at(Cx, 3),
    Scr = al_at(Cx, 4),
    Pv = al_at(Cx, 9),
    MaxIters = al_at(Cx, 10),
    case (K < E) of
        true -> B = al_at(Pv, al_wrap((al_wrap((2 * N)) + K))),
        case (Wl >= 0) of
            true -> Bit = al_wrap((1 bsl (B band 63))),
            case ((Wl band Bit) =:= 0) of
                true -> xa_air_ra_liv_bmn_wl(xa_air_ra_q_push(B, Q), (Wl bor Bit), al_wrap((K + 1)), E, Cx, St, Iters);
                false -> xa_air_ra_liv_bmn_wl(Q, Wl, al_wrap((K + 1)), E, Cx, St, Iters)
            end;
            false -> case (al_at(St, al_wrap((Fbase + B))) =:= 0) of
                true -> xa_air_ra_liv_bmn_wl(
                    xa_air_ra_q_push(B, Q),
                    Wl,
                    al_wrap((K + 1)),
                    E,
                    Cx,
                    i64_vec_set(St, al_wrap((Fbase + B)), 1),
                    Iters
                );
                false -> xa_air_ra_liv_bmn_wl(Q, Wl, al_wrap((K + 1)), E, Cx, St, Iters)
            end
        end;
        false -> case al_truthy(xa_air_ra_q_empty_p(Q)) of
            true -> [St, Iters, nil];
            false -> case ((MaxIters > 0) andalso (Iters >= MaxIters)) of
                true -> [St, Iters, true];
                false -> Pop = xa_air_ra_q_pop(Q),
                Bid = al_car(Pop),
                Q1 = al_cdr(Pop),
                St1 = case (Wl < 0) of
                    true -> i64_vec_set(St, al_wrap((Fbase + Bid)), 0);
                    false -> St
                end,
                St2 = xa_air_ra_liv_bmn_out(
                    al_at(al_at(Blks, Bid), 5),
                    N,
                    Nw,
                    Scr,
                    al_at(Cx, 7),
                    al_at(al_at(Cx, 8), Bid),
                    xa_air_ra_liv_bmn_zero(0, Nw, Scr, St1)
                ),
                Ib = al_wrap((Nw * Bid)),
                Ob = al_wrap((al_wrap((Nw * N)) + Ib)),
                St3 = xa_air_ra_liv_bmn_commit(
                    0,
                    Nw,
                    Ib,
                    Ob,
                    Scr,
                    al_at(al_at(Cx, 5), Bid),
                    al_at(al_at(Cx, 6), Bid),
                    0,
                    St2
                ),
                Chg = al_at(St3, Scr),
                Wl1 = case (Wl < 0) of
                    true -> Wl;
                    false -> xa_air_ra_bm_andnot(Wl, al_wrap((1 bsl (Bid band 63))))
                end,
                case (Chg =:= 0) of
                    true -> xa_air_ra_liv_bmn_wl(Q1, Wl1, 0, 0, Cx, St3, al_wrap((Iters + 1)));
                    false ->
                        xa_air_ra_liv_bmn_wl(
                            Q1,
                            Wl1,
                            xa_air_ra_lp_start(Pv, Bid),
                            al_at(Pv, Bid),
                            Cx,
                            St3,
                            al_wrap((Iters + 1))
                        )
                end
            end
        end
    end.

%% Decodes `nw` words at `[k, k + nw)` into a reversed ascending integer list.
% local
% -spec xa_air_ra_liv_bmn_dec_words(any(), integer(), integer(), integer(), any()) -> any().
xa_air_ra_liv_bmn_dec_words(St, K, W, Nw, Acc) ->
    case (W >= Nw) of
        true -> Acc;
        false ->
            xa_air_ra_liv_bmn_dec_words(
                St,
                K,
                al_wrap((W + 1)),
                Nw,
                xa_air_ra_bm_to_list_rev(al_at(St, al_wrap((K + W))), al_wrap((60 * W)), Acc)
            )
    end.

%% Decodes `nw`-word sets of blocks `[i, n)` at word base `base` into canonical ascending integer-set lists.
% local
% -spec xa_air_ra_liv_bmn_decode(any(), integer(), integer(), integer(), integer(), any()) -> any().
xa_air_ra_liv_bmn_decode(St, Base, Nw, I, N, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_air_ra_liv_bmn_decode(
                St,
                Base,
                Nw,
                al_wrap((I + 1)),
                N,
                al_cons(lists:reverse(xa_air_ra_liv_bmn_dec_words(St, al_wrap((Base + al_wrap((Nw * I)))), 0, Nw, nil)), Acc)
            )
    end.

%% General `nw`-word bitmask liveness driver for `240 < nv <= 2400` when state size fits within 4000 slots.
% local
% -spec xa_air_ra_liveness_bmn(any(), any(), integer(), integer(), any(), any()) -> any().
xa_air_ra_liveness_bmn(Mfn, Blks, Nblks, Nw, Order, MaxIters) ->
    Lim = al_wrap((60 * Nw)),
    Pre = xa_air_ra_liv_bmn_pre(Blks, 0, Nblks, Nw, Lim, nil, nil, nil, nil, nil),
    case (Pre =:= nil orelse Pre =:= []) of
        true -> xa_air_ra_liveness_general(Mfn, Order, MaxIters);
        false ->
            Front = lists:reverse(Order),
            Wl = xa_air_ra_liv_st_wl(Front, Nblks),
            Eff = case (is_number(MaxIters) andalso (MaxIters > 0)) of
                true -> MaxIters;
                false -> al_wrap((Nblks * 32))
            end,
            Fbase = al_wrap((al_wrap((2 * Nw)) * Nblks)),
            Cx = al_vec([
                Blks,
                Nblks,
                Nw,
                Fbase,
                al_wrap((Fbase + Nblks)),
                al_nth(0, Pre),
                al_nth(1, Pre),
                al_nth(2, Pre),
                al_nth(3, Pre),
                xa_air_ra_liv_preds_pv(Blks, Nblks),
                Eff
            ]),
            Res = xa_air_ra_liv_bmn_wl([Front], Wl, 0, 0, Cx, xa_air_ra_liv_st_new(Front, Wl, Nw, Nblks), 0),
            St = al_nth(0, Res),
            [
                xa_air_ra_liv_bmn_decode(St, 0, Nw, 0, Nblks, nil),
                xa_air_ra_liv_bmn_decode(St, al_wrap((Nw * Nblks)), Nw, 0, Nblks, nil),
                al_nth(1, Res),
                al_nth(2, Res),
                al_nth(4, Pre)
            ]
    end.

%% Top-level liveness entry point dispatching to 60-bit, 120-bit, 240-bit, or general W-word bitmask solvers before
%% falling back to sorted integer sets; returns `(live-in live-out iters truncated-p has-arena-p)`.
xa_air_ra_liveness(Mfn, Order, MaxIters) ->
    Blks = al_at(Mfn, 3),
    Nblks = al_len(Blks),
    Vregs = al_at(Mfn, 2),
    Nv = al_len(Vregs),
    case (Nblks =:= 0) of
        true -> [al_vec([]), al_vec([]), 0, nil, nil];
        false -> case ((Nv =< 60) andalso al_truthy(xa_air_ra_liv_vregs_lim_ok_p(Vregs, 0, Nv, 60))) of
            true -> Pre = xa_air_ra_liv_bm_precompute_loop(Blks, 0, Nblks, nil, nil, nil, nil, nil),
            case (Pre =:= nil orelse Pre =:= []) of
                true -> xa_air_ra_liveness_general(Mfn, Order, MaxIters);
                false -> case (Nblks > 1333) of
                    true -> xa_air_ra_liveness_general_ha(Mfn, Order, MaxIters, al_nth(4, Pre));
                    false -> InitFront = lists:reverse(Order),
                    Wl = xa_air_ra_liv_st_wl(InitFront, Nblks),
                    EffMax = case (is_number(MaxIters) andalso (MaxIters > 0)) of
                        true -> MaxIters;
                        false -> al_wrap((Nblks * 32))
                    end,
                    Res = xa_air_ra_liv_bm_wl_loop(
                        [InitFront],
                        Wl,
                        0,
                        0,
                        Blks,
                        Nblks,
                        al_nth(0, Pre),
                        al_nth(1, Pre),
                        al_nth(2, Pre),
                        al_nth(3, Pre),
                        xa_air_ra_liv_preds_pv(Blks, Nblks),
                        xa_air_ra_liv_st_new(InitFront, Wl, 1, Nblks),
                        0,
                        EffMax
                    ),
                    Sets = xa_air_ra_liv_bm_decode(0, Nblks, al_nth(0, Res), nil, nil),
                    [al_car(Sets), al_cdr(Sets), al_nth(1, Res), al_nth(2, Res), al_nth(4, Pre)]
                end
            end;
            false -> case ((Nv =< 120) andalso al_truthy(xa_air_ra_liv_vregs_lim_ok_p(Vregs, 0, Nv, 120))) of
                true -> xa_air_ra_liv_bm_dispatch(
                    2,
                    799,
                    fun xa_air_ra_liv_bm2_precompute/8,
                    fun xa_air_ra_liv_bm2_wl_loop/14,
                    fun xa_air_ra_liv_bm2_decode/5
                );
                false -> case ((Nv =< 240) andalso al_truthy(xa_air_ra_liv_vregs_lim_ok_p(Vregs, 0, Nv, 240))) of
                    true -> xa_air_ra_liv_bm_dispatch(
                        4,
                        443,
                        fun xa_air_ra_liv_bm4_precompute/8,
                        fun xa_air_ra_liv_bm4_wl_loop/14,
                        fun xa_air_ra_liv_bm4_decode/5
                    );
                    false -> case ((Nv =< 2400) andalso
                        al_truthy(begin
                            Nw = al_wrap(al_div(al_wrap((Nv + 59)), 60)),
                            case (al_wrap((al_wrap((al_wrap((al_wrap((2 * Nw)) * Nblks)) + Nblks)) + Nw)) =< 4000) of
                                true ->
                                    xa_air_ra_liv_vregs_lim_ok_p(Vregs, 0, Nv, al_wrap((60 * Nw)));
                                false -> nil
                            end
                        end)) of
                        true -> xa_air_ra_liveness_bmn(Mfn, Blks, Nblks, al_wrap(al_div(al_wrap((Nv + 59)), 60)), Order, MaxIters);
                        false -> xa_air_ra_liveness_general(Mfn, Order, MaxIters)
                    end
                end
            end
        end
    end.

%% Accessor for the virtual register ID of a live interval.
xa_air_ra_iv_vid(Iv) ->
    al_at(Iv, 0).

%% Accessor for the first linear program position where the interval is live (`-1` if unreferenced).
xa_air_ra_iv_start(Iv) ->
    al_at(Iv, 2).

%% Accessor for crossed call, safepoint and clobber positions. Checked intervals carry a list; allocator records
%% carry nil, `crossed` or `csp` (includes a cold safepoint); `span` means only the linear span is known.
xa_air_ra_iv_xp(Iv) ->
    case (al_len(Iv) > 11) of
        true -> al_at(Iv, 11);
        false -> span
    end.

%% Accessor for the vregs edge-copied into this interval's block parameter (its copy sources), or nil.
xa_air_ra_iv_ein(Iv) ->
    case (al_len(Iv) > 12) of
        true -> al_at(Iv, 12);
        false -> nil
    end.

%% Accessor for the block parameters this interval's vreg is edge-copied into, or nil.
xa_air_ra_iv_eout(Iv) ->
    case (al_len(Iv) > 13) of
        true -> al_at(Iv, 13);
        false -> nil
    end.

%% Accessor for the exact live ranges `((lo . hi) ...)` (ascending, disjoint, closed), or the single span range when the
%% record carries none (single-block and fast-allocator intervals).
xa_air_ra_iv_ranges(Iv) ->
    Rs = case (al_len(Iv) > 14) of
        true -> al_at(Iv, 14);
        false -> nil
    end,
    case (Rs =:= nil orelse Rs =:= []) of
        true -> [al_cons(al_at(Iv, 2), al_at(Iv, 3))];
        false -> Rs
    end.

%% Accessor for the copy-class root: the single-def vreg whose bits this pure re-typing copy holds, or nil.
xa_air_ra_iv_croot(Iv) ->
    case (al_len(Iv) > 15) of
        true -> al_at(Iv, 15);
        false -> nil
    end.

%% Secondary tie of an interval (x86-64 commutative ops): the second operand, whose register the destination takes
%% when the first operand's is busy (the backend then operates on it in place), or nil.
xa_air_ra_iv_tied2(Iv) ->
    case (al_len(Iv) > 17) of
        true -> al_at(Iv, 17);
        false -> nil
    end.

%% Copy-class identity of an interval: its class root when it is a pure copy, else its own vreg ID.
xa_air_ra_iv_class(Iv) ->
    R = xa_air_ra_iv_croot(Iv),
    case (R =:= nil orelse R =:= []) of
        true -> al_at(Iv, 0);
        false -> R
    end.

%% Accessor for the list of all built live intervals inside an `ra-ivinfo` bundle.
xa_air_ra_ivinfo_ivs(Info) ->
    al_at(Info, 1).

%% Accessor for the list of `(start . end)` hardware condition-flag live ranges.
xa_air_ra_ivinfo_flag_ranges(Info) ->
    al_at(Info, 2).

%% Accessor for the ordered list of linear safepoint instruction positions.
xa_air_ra_ivinfo_safepoints(Info) ->
    al_at(Info, 3).

%% Accessor for the ordered list of linear non-tail call instruction positions.
xa_air_ra_ivinfo_calls(Info) ->
    al_at(Info, 4).

%% Accessor for explicit `(pos . reg-list)` clobber records collected during interval numbering.
xa_air_ra_ivinfo_clobbers(Info) ->
    al_at(Info, 5).

%% Accessor for `(ae-pos res-vids closing-rid)` descriptors driving arena-exit root scrubbing.
xa_air_ra_ivinfo_arena_exits(Info) ->
    al_at(Info, 6).

%% Accessor for the map from block ID to `(blk-start . blk-end)` linear position bounds.
xa_air_ra_ivinfo_blk_spans(Info) ->
    al_at(Info, 7).

%% Accessor for linear positions where a MIR op illegally clobbers live hardware flags.
xa_air_ra_ivinfo_flag_clobs(Info) ->
    al_at(Info, 9).

%% Accessor for the ascending cold-safepoint positions (nil for bundles built before the full interval walk).
xa_air_ra_ivinfo_csps(Info) ->
    case (al_len(Info) > 10) of
        true -> al_at(Info, 10);
        false -> nil
    end.

%% Accessor for the soft fixed-operand uses `(reg pos . vid)` of non-call instructions, latest first (nil for bundles
%% built without the interval walk).
xa_air_ra_ivinfo_soft(Info) ->
    case (al_len(Info) > 11) of
        true -> al_at(Info, 11);
        false -> nil
    end.

%% Accessor for the clobber structure built with the intervals for a target (records in compact crossing form with
%% clobber masks), or nil for the checker's bundles.
xa_air_ra_ivinfo_clob_map(Info) ->
    case (al_len(Info) > 12) of
        true -> al_at(Info, 12);
        false -> nil
    end.

%% Assign unique deterministic integer region IDs (1, 2, ...) to each arena-enter site (bid . idx)
%% Packs a `(bid, inst-idx)` arena-enter coordinate into a unique integer map key.
xa_air_ra_arena_id_key(Bid, Idx) ->
    al_wrap((al_wrap((Bid * 65536)) + Idx)).

%% Scans one block's instructions and assigns sequential positive region IDs to each `h.arena.enter` site.
xa_air_ra_assign_arena_ids_insts(Minsts, I, N, Bid, NextRid, IdMap) ->
    case (I >= N) of
        true -> al_cons(NextRid, IdMap);
        false ->
            Fl = al_at(al_at(Minsts, I), 4),
            case (not ((Fl band 16) =:= 0)) of
                true ->
                    xa_air_ra_assign_arena_ids_insts(
                        Minsts,
                        al_wrap((I + 1)),
                        N,
                        Bid,
                        al_wrap((NextRid + 1)),
                        al_put(IdMap, xa_air_ra_arena_id_key(Bid, I), NextRid)
                    );
                false -> xa_air_ra_assign_arena_ids_insts(Minsts, al_wrap((I + 1)), N, Bid, NextRid, IdMap)
            end
    end.

%% Assigns deterministic integer arena region IDs across all blocks of a MIR function.
xa_air_ra_assign_arena_ids_blks(Blks, I, N, NextRid, IdMap) ->
    case (I >= N) of
        true -> IdMap;
        false ->
            Blk = al_at(Blks, I),
            Minsts = al_at(Blk, 4),
            R = xa_air_ra_assign_arena_ids_insts(Minsts, 0, al_len(Minsts), I, NextRid, IdMap),
            xa_air_ra_assign_arena_ids_blks(Blks, al_wrap((I + 1)), N, al_car(R), al_cdr(R))
    end.

%% Forward CFG propagation of explicit arena region stack (list of enclosing rid ints, innermost at car).
%% Steps enclosing arena and catch stacks through a block's instructions, snapshotting `(hid astk cstk)` at each
%% `h.catch.enter` site (`ce-rem`: ascending `(inst-idx . handler-bid)`); returns `(vec astk cstk snapshots)`.
xa_air_ra_arena_blk_step(Minsts, I, N, Bid, IdMap, Astk, Cstk, CeRem, HAcc) ->
    case (I >= N) of
        true -> al_vec([Astk, Cstk, lists:reverse(HAcc)]);
        false ->
            Fl = xa_air_ra_minst_flags(al_at(Minsts, I)),
            CeHit = ((is_list(CeRem) andalso CeRem =/= []) andalso (al_car(al_car(CeRem)) =:= I)),
            CeNext = case al_truthy(CeHit) of
                true -> al_cdr(CeRem);
                false -> CeRem
            end,
            HAcc1 = case al_truthy(CeHit) of
                true -> al_cons([al_cdr(al_car(CeRem)), Astk, Cstk], HAcc);
                false -> HAcc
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
            Astk1 = case (not ((Fl band 16) =:= 0)) of
                true -> Rid0 = maps:get(xa_air_ra_arena_id_key(Bid, I), IdMap, nil),
                Rid = case (Rid0 =:= nil orelse Rid0 =:= []) of
                    true -> 1;
                    false -> Rid0
                end,
                al_cons(Rid, Astk);
                false -> case (not ((Fl band 32) =:= 0)) of
                    true -> case (is_list(Astk) andalso Astk =/= []) of
                        true -> al_cdr(Astk);
                        false -> nil
                    end;
                    false -> Astk
                end
            end,
            xa_air_ra_arena_blk_step(Minsts, al_wrap((I + 1)), N, Bid, IdMap, Astk1, Cstk1, CeNext, HAcc1)
    end.

%% Propagates handler entry arena and catch stacks captured at `h.catch.enter` sites to unvisited handlers.
xa_air_ra_arena_prop_handlers(HEdges, Nblks, ArenaIn, CstkIn, Q, Vis) ->
    case (HEdges =:= nil orelse HEdges =:= []) of
        true -> al_vec([ArenaIn, CstkIn, Q, Vis]);
        false ->
            He = al_car(HEdges),
            S = al_nth(0, He),
            HAstk = al_nth(1, He),
            HCstk = al_nth(2, He),
            case ((S >= 0) andalso (S < Nblks) andalso (not maps:is_key(S, Vis))) of
                true ->
                    xa_air_ra_arena_prop_handlers(
                        al_cdr(HEdges),
                        Nblks,
                        al_put(ArenaIn, S, HAstk),
                        al_put(CstkIn, S, HCstk),
                        xa_air_ra_q_push(S, Q),
                        al_put(Vis, S, true)
                    );
                false -> xa_air_ra_arena_prop_handlers(al_cdr(HEdges), Nblks, ArenaIn, CstkIn, Q, Vis)
            end
    end.

%% Propagates a block's exit arena and catch stacks to unvisited normal CFG successors on the BFS queue. Its
%% abnormal catch edges are not among them: their handlers enter with the snapshot of their own `h.catch.enter`.
xa_air_ra_arena_prop_succs(Succs, OutAstk, OutCstk, Nblks, ArenaIn, CstkIn, Q, Vis) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> al_vec([ArenaIn, CstkIn, Q, Vis]);
        false ->
            S = al_car(Succs),
            case ((S >= 0) andalso (S < Nblks) andalso (not maps:is_key(S, Vis))) of
                true ->
                    xa_air_ra_arena_prop_succs(
                        al_cdr(Succs),
                        OutAstk,
                        OutCstk,
                        Nblks,
                        al_put(ArenaIn, S, OutAstk),
                        al_put(CstkIn, S, OutCstk),
                        xa_air_ra_q_push(S, Q),
                        al_put(Vis, S, true)
                    );
                false -> xa_air_ra_arena_prop_succs(al_cdr(Succs), OutAstk, OutCstk, Nblks, ArenaIn, CstkIn, Q, Vis)
            end
    end.

%% Forward CFG BFS computing each reachable block's entry arena region stack and active catch stack.
xa_air_ra_arena_wl_loop(Q, Vis, Blks, Nblks, IdMap, ArenaIn, CstkIn) ->
    case al_truthy(xa_air_ra_q_empty_p(Q)) of
        true -> al_cons(ArenaIn, CstkIn);
        false ->
            Pop = xa_air_ra_q_pop(Q),
            Bid = al_car(Pop),
            Q1 = al_cdr(Pop),
            Blk = al_at(Blks, Bid),
            InAstk = maps:get(Bid, ArenaIn, nil),
            InCstk = maps:get(Bid, CstkIn, nil),
            Minsts = xa_air_ra_mblk_minsts(Blk),
            Step = xa_air_ra_arena_blk_step(
                Minsts,
                0,
                al_len(Minsts),
                Bid,
                IdMap,
                InAstk,
                InCstk,
                xa_air_ra_mblk_catch_enters(Blk),
                nil
            ),
            R1 = xa_air_ra_arena_prop_handlers(al_at(Step, 2), Nblks, ArenaIn, CstkIn, Q1, Vis),
            Res = xa_air_ra_arena_prop_succs(
                xa_air_ra_mblk_norm_succs(Blk),
                al_at(Step, 0),
                al_at(Step, 1),
                Nblks,
                al_at(R1, 0),
                al_at(R1, 1),
                al_at(R1, 2),
                al_at(R1, 3)
            ),
            xa_air_ra_arena_wl_loop(
                al_at(Res, 2),
                al_at(Res, 3),
                Blks,
                Nblks,
                IdMap,
                al_at(Res, 0),
                al_at(Res, 1)
            )
    end.

%% True when two arena region stacks are the same list of region ids.
xa_air_ra_arena_stk_eq_p(A, B) ->
    case (A =:= nil orelse A =:= []) of
        true -> (B =:= nil orelse B =:= []);
        false -> case (B =:= nil orelse B =:= []) of
            true -> nil;
            false -> case (not (al_car(A) =:= al_car(B))) of
                true -> nil;
                false -> xa_air_ra_arena_stk_eq_p(al_cdr(A), al_cdr(B))
            end
        end
    end.

%% True when target block `s` is in range and was either never reached by the forward pass or reached with a
%% different region stack than `stk`, leaving its entry region undetermined.
xa_air_ra_arena_snap_conflict_p(S, Stk, Nblks, ArenaIn) ->
    ((S >= 0) andalso
        (S < Nblks) andalso
        ((not maps:is_key(S, ArenaIn)) orelse
            (not al_truthy(xa_air_ra_arena_stk_eq_p(maps:get(S, ArenaIn, nil), Stk))))).

%% Returns the first handler block id whose `h.catch.enter` snapshot disagrees with its recorded entry stack, or nil.
xa_air_ra_arena_hsnap_conflict_blk(Hsnaps, Nblks, ArenaIn) ->
    case (Hsnaps =:= nil orelse Hsnaps =:= []) of
        true -> nil;
        false ->
            He = al_car(Hsnaps),
            S = al_nth(0, He),
            case al_truthy(xa_air_ra_arena_snap_conflict_p(S, al_nth(1, He), Nblks, ArenaIn)) of
                true -> S;
                false -> xa_air_ra_arena_hsnap_conflict_blk(al_cdr(Hsnaps), Nblks, ArenaIn)
            end
    end.

%% Returns the first normal successor block id whose recorded entry stack is missing or disagrees with `stk`, or nil.
%% A jump, branch or back edge into a handler is checked like any other edge; an abnormal catch edge is not in the
%% list, since its unwind leaves from inside the block and xa-air-ra-arena-hsnap-conflict-blk settles its snapshot.
xa_air_ra_arena_succ_conflict_blk(Succs, Stk, Nblks, ArenaIn) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> nil;
        false ->
            S = al_car(Succs),
            case ((S < 0) orelse (S >= Nblks)) of
                true -> xa_air_ra_arena_succ_conflict_blk(al_cdr(Succs), Stk, Nblks, ArenaIn);
                false -> case ((not maps:is_key(S, ArenaIn)) orelse
                    (not al_truthy(xa_air_ra_arena_stk_eq_p(maps:get(S, ArenaIn, nil), Stk)))) of
                    true -> S;
                    false -> xa_air_ra_arena_succ_conflict_blk(al_cdr(Succs), Stk, Nblks, ArenaIn)
                end
            end
    end.

%% Returns the target block id of the first merge reached with two different arena region stacks, else nil.
%% Checks `h.catch.enter` snapshots and normal edges (xa-air-ra-mblk-norm-succs) strictly over reached blocks, so an
%% unreachable `h.catch.enter` exempts nothing and no normal edge into a handler is skipped.
xa_air_ra_arena_conflict_blk(Blks, I, Nblks, IdMap, ArenaIn, CstkIn) ->
    case (I >= Nblks) of
        true -> nil;
        false -> case (not maps:is_key(I, ArenaIn)) of
            true -> xa_air_ra_arena_conflict_blk(Blks, al_wrap((I + 1)), Nblks, IdMap, ArenaIn, CstkIn);
            false -> Blk = al_at(Blks, I),
            Minsts = xa_air_ra_mblk_minsts(Blk),
            Step = xa_air_ra_arena_blk_step(
                Minsts,
                0,
                al_len(Minsts),
                I,
                IdMap,
                maps:get(I, ArenaIn, nil),
                maps:get(I, CstkIn, nil),
                xa_air_ra_mblk_catch_enters(Blk),
                nil
            ),
            Hc = xa_air_ra_arena_hsnap_conflict_blk(al_at(Step, 2), Nblks, ArenaIn),
            case (not (Hc =:= nil orelse Hc =:= [])) of
                true -> Hc;
                false ->
                    Sc = xa_air_ra_arena_succ_conflict_blk(xa_air_ra_mblk_norm_succs(Blk), al_at(Step, 0), Nblks, ArenaIn),
                    case (not (Sc =:= nil orelse Sc =:= [])) of
                        true -> Sc;
                        false -> xa_air_ra_arena_conflict_blk(Blks, al_wrap((I + 1)), Nblks, IdMap, ArenaIn, CstkIn)
                    end
            end
        end
    end.

%% Runs the forward region pass over a MIR block vector and returns `(id-map arena-in conflict-bid cstk-in)` without
%% refusing anything, so the allocator can raise the refusal while self-tests and checkers inspect conflicts cleanly.
xa_air_ra_arena_cfg_probe(Blks) ->
    Nblks = al_len(Blks),
    case (Nblks =:= 0) of
        true -> [#{}, #{}, nil, #{}];
        false ->
            IdMap = xa_air_ra_assign_arena_ids_blks(Blks, 0, Nblks, 1, #{}),
            case (al_len(IdMap) =:= 0) of
                true -> [IdMap, #{}, nil, #{}];
                false ->
                    InitQ = xa_air_ra_q_push(0, [nil]),
                    InitVis = al_put(#{}, 0, true),
                    Wl = xa_air_ra_arena_wl_loop(
                        InitQ,
                        InitVis,
                        Blks,
                        Nblks,
                        IdMap,
                        al_put(#{}, 0, nil),
                        al_put(#{}, 0, nil)
                    ),
                    ArenaIn = al_car(Wl),
                    CstkIn = al_cdr(Wl),
                    [IdMap, ArenaIn, xa_air_ra_arena_conflict_blk(Blks, 0, Nblks, IdMap, ArenaIn, CstkIn), CstkIn]
            end
    end.

%% Builds the `(id-map . arena-in)` arena region context needed to tag arena-born vregs and exit sites, raising
%% when an edge disagrees about its target's stack. Guessing the first stack seen leaves dead roots of the other
%% region rooted into rewound memory, and widening every region into one lets the fast allocator zero live values.
xa_air_ra_compute_arena_cfg(Blks, Order) ->
    Pr = xa_air_ra_arena_cfg_probe(Blks),
    Bid = al_nth(2, Pr),
    case (Bid =:= nil orelse Bid =:= []) of
        true -> al_cons(al_nth(0, Pr), al_nth(1, Pr));
        false -> error(("air-ra: ambiguous arena region stack at block " ++ (al_str(Bid) ++ (" (" ++ (al_str(xa_air_ra_mblk_name(al_at(Blks, Bid))) ++ "): it is reached with two different enclosing with-arena regions")))))
    end.

%% Marks non-parameter vregs live-in to any catch handler block as must-spill so unwinding restores them safely.
xa_air_ra_compute_must_spill_loop(Blks, Ord, LiveIn, M) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> M;
        false ->
            Bid = al_car(Ord),
            Blk = al_at(Blks, Bid),
            case al_truthy(al_at(Blk, 7)) of
                true ->
                    Lin = al_at(LiveIn, Bid),
                    Ps = xa_air_ra_iset_from_list(al_at(Blk, 3)),
                    Nonp = xa_air_ra_iset_diff(Lin, Ps),
                    xa_air_ra_compute_must_spill_loop(Blks, al_cdr(Ord), LiveIn, xa_air_ra_wl_set_loop(Nonp, M));
                false -> xa_air_ra_compute_must_spill_loop(Blks, al_cdr(Ord), LiveIn, M)
            end
    end.

%% Widens a vreg's `[start, end]` linear span to include `pos`, initializing it if first seen.
% -spec xa_air_ra_iv_extend_span(integer(), integer(), xa_air_ra_span_map()) -> xa_air_ra_span_map().
xa_air_ra_iv_extend_span(Vid, Pos, Spans) ->
    Sp = maps:get(Vid, Spans, nil),
    case (Sp =:= nil orelse Sp =:= []) of
        true -> al_put(Spans, Vid, al_cons(Pos, Pos));
        false ->
            S0 = al_car(Sp),
            E0 = al_cdr(Sp),
            case ((Pos >= S0) andalso (Pos =< E0)) of
                true -> Spans;
                false -> al_put(Spans, Vid, al_cons(xa_air_ra_min2(S0, Pos), xa_air_ra_max2(E0, Pos)))
            end
    end.

%% Records a vreg's span start at its first sighting; the forward interval walk visits positions in non-decreasing
%% order, so the first sighting is the minimum (span ends are found by the reverse pass `xa-air-ra-iv-rev-blks`).
% -spec xa_air_ra_iv_note_start(integer(), integer(), xa_air_ra_int_map()) -> xa_air_ra_int_map().
xa_air_ra_iv_note_start(Vid, Pos, Starts) ->
    case maps:is_key(Vid, Starts) of
        true -> Starts;
        false -> al_put(Starts, Vid, Pos)
    end.

%% Start update for an early-clobber def at `ipos`: the only event that can sit below an already-recorded start,
%% namely a normal def (`ipos+1`) of the same vreg listed earlier in the same instruction; keeps the minimum.
xa_air_ra_iv_note_start_min(Vid, Pos, Starts) ->
    Cur = maps:get(Vid, Starts, nil),
    case ((Cur =:= nil orelse Cur =:= []) orelse (Pos < Cur)) of
        true -> al_put(Starts, Vid, Pos);
        false -> Starts
    end.

%% Records span starts for every vreg ID in a list (such as block live-in or live-out sets) at `pos`.
% -spec xa_air_ra_iv_note_start_vids(xa_air_ra_iset(), integer(), xa_air_ra_int_map()) -> xa_air_ra_int_map().
xa_air_ra_iv_note_start_vids(Vids, Pos, Starts) ->
    case (Vids =:= nil orelse Vids =:= []) of
        true -> Starts;
        false -> xa_air_ra_iv_note_start_vids(al_cdr(Vids), Pos, xa_air_ra_iv_note_start(al_car(Vids), Pos, Starts))
    end.

%% Records span starts (when `st-p`) for an instruction's use operands at `ipos` and prepends a `(vid . reg)` event
%% to `fixed-ev` per fixed-register use (the first one per vreg in program order becomes its preference).
xa_air_ra_iv_extend_uses(Uses, Ipos, StP, Spans, FixedEv) ->
    case (Uses =:= nil orelse Uses =:= []) of
        true -> al_cons(Spans, FixedEv);
        false ->
            U = al_car(Uses),
            Vid = al_at(U, 1),
            Con = al_at(U, 2),
            Sp1 = case al_truthy(StP) of
                true -> xa_air_ra_iv_note_start(Vid, Ipos, Spans);
                false -> Spans
            end,
            Fe1 = case ((is_list(Con) andalso Con =/= []) andalso (al_car(Con) =:= fixed)) of
                true -> al_cons(al_cons(Vid, al_nth(1, Con)), FixedEv);
                false -> FixedEv
            end,
            xa_air_ra_iv_extend_uses(al_cdr(Uses), Ipos, StP, Sp1, Fe1)
    end.

%% Records span starts (when `st-p`) for def operands (at `ipos` for early-clobber, `ipos+1` otherwise), fixed and
%% tied hint events (`(vid . reg)`, `(vid . src)`), and arena metadata.
xa_air_ra_iv_extend_defs(Defs, Uses, Ipos, CurRid, StP, Spans, FixedEv, TiedEv, ArenaM) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> al_vec([Spans, FixedEv, TiedEv, ArenaM]);
        false ->
            D = al_car(Defs),
            Vid = al_at(D, 1),
            Con = al_at(D, 2),
            Dpos = case (Con =:= early) of
                true -> Ipos;
                false -> al_wrap((Ipos + 1))
            end,
            Sp1 = case (not al_truthy(StP)) of
                true -> Spans;
                false -> case (Con =:= early) of
                    true -> xa_air_ra_iv_note_start_min(Vid, Dpos, Spans);
                    false -> xa_air_ra_iv_note_start(Vid, Dpos, Spans)
                end
            end,
            Fm1 = case ((is_list(Con) andalso Con =/= []) andalso (al_car(Con) =:= fixed)) of
                true -> al_cons(al_cons(Vid, al_nth(1, Con)), FixedEv);
                false -> FixedEv
            end,
            Tm1 = case ((is_list(Con) andalso Con =/= []) andalso (al_car(Con) =:= tied) andalso al_pairp(al_cdr(Con))) of
                true ->
                    Uidx = al_nth(1, Con),
                    case (is_number(Uidx) andalso (Uidx >= 0) andalso (Uidx < xa_list_len(Uses))) of
                        true -> al_cons(al_cons(Vid, al_at(al_nth(Uidx, Uses), 1)), TiedEv);
                        false -> TiedEv
                    end;
                false -> TiedEv
            end,
            Am1 = case (not (CurRid =:= nil orelse CurRid =:= [])) of
                true -> al_put(ArenaM, Vid, CurRid);
                false -> ArenaM
            end,
            xa_air_ra_iv_extend_defs(al_cdr(Defs), Uses, Ipos, CurRid, StP, Sp1, Fm1, Tm1, Am1)
    end.

%% Tags a block's formal parameter vregs with the innermost enclosing arena region ID active on block entry.
xa_air_ra_iv_mark_vids_arena(Vids, Rid, ArenaM) ->
    case ((Vids =:= nil orelse Vids =:= []) orelse (Rid =:= nil orelse Rid =:= [])) of
        true -> ArenaM;
        false -> xa_air_ra_iv_mark_vids_arena(al_cdr(Vids), Rid, al_put(ArenaM, al_car(Vids), Rid))
    end.

%% True when no operand of `opnds` carries a pair constraint (`(fixed r)` / `(tied k)`), so the interval walk has no
%% hint to record for them.
xa_air_ra_opnds_plain_p(Opnds) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> true;
        false -> case al_pairp(al_at(al_car(Opnds), 2)) of
            true -> nil;
            false -> xa_air_ra_opnds_plain_p(al_cdr(Opnds))
        end
    end.

%% Prepends `(reg pos . vid)` for every fixed-register use among `uses` at `ipos` (soft fixed-operand clobbers of a
%% non-call instruction, see xa-air-ra-clob-map-with-soft).
xa_air_ra_walk_soft_uses(Uses, Ipos, Acc) ->
    case (Uses =:= nil orelse Uses =:= []) of
        true -> Acc;
        false ->
            U = al_car(Uses),
            Con = al_at(U, 2),
            xa_air_ra_walk_soft_uses(
                al_cdr(Uses),
                Ipos,
                case ((is_list(Con) andalso Con =/= []) andalso (al_car(Con) =:= fixed)) of
                    true -> al_cons([al_nth(1, Con) | al_cons(Ipos, al_at(U, 1))], Acc);
                    false -> Acc
                end
            )
    end.

%% Linearly numbers one block's instructions (2 slots per inst) while tracking spans, fixed/tied hint events (newest
%% first), flag ranges/clobbers, safepoints, calls, arena exits, and (fused into the same pass) cold-safepoint positions
%% `csp-acc`, soft fixed-operand uses `soft-acc`, defined vregs `dlist` and the candidate pure copies `cand-l`.
% local
% -spec xa_air_ra_iv_walk_insts(list(), integer(), integer(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_ra_iv_walk_insts(Minsts, I, N, BlkStart, Bid, IdMap, Astk, StP, Spans, FixedEv, TiedEv, ArenaM, Cand, FlagOpen, FrAcc, SpAcc, CallAcc, ClobAcc, AeAcc, FclobAcc, CspAcc, SoftAcc, Dlist, CandL, X64P, ColdP, Tied2Ev) ->
    case (I >= N) of
        true ->
            BlkEnd = al_wrap((BlkStart + al_wrap((2 * al_wrap((N + 1)))))),
            FrAcc1 = case (FlagOpen =:= nil orelse FlagOpen =:= []) of
                true -> FrAcc;
                false -> al_cons(al_cons(FlagOpen, BlkEnd), FrAcc)
            end,
            al_vec([
                BlkEnd,
                Spans,
                FixedEv,
                TiedEv,
                ArenaM,
                FrAcc1,
                SpAcc,
                CallAcc,
                ClobAcc,
                AeAcc,
                FclobAcc,
                Cand,
                CspAcc,
                SoftAcc,
                Dlist,
                CandL,
                Tied2Ev
            ]);
        false ->
            Mi = al_at(Minsts, I),
            Clobs = al_at(Mi, 3),
            Fl = al_at(Mi, 4),
            case ((Fl =:= 0) andalso
                (Clobs =:= nil orelse Clobs =:= []) andalso
                (Astk =:= nil orelse Astk =:= [])) of
                true ->
                    Ipos = al_wrap((BlkStart + al_wrap((2 * al_wrap((I + 1)))))),
                    Uses = al_at(Mi, 1),
                    Defs = al_at(Mi, 2),
                    Ur = case ((Uses =:= nil orelse Uses =:= []) orelse
                        ((not al_truthy(StP)) andalso
                            al_truthy(case al_null(al_cdr(Uses)) of
                                true -> (not al_pairp(al_at(al_car(Uses), 2)));
                                false -> xa_air_ra_opnds_plain_p(Uses)
                            end))) of
                        true -> nil;
                        false -> xa_air_ra_iv_extend_uses(Uses, Ipos, StP, Spans, FixedEv)
                    end,
                    Sp1 = case (Ur =:= nil orelse Ur =:= []) of
                        true -> Spans;
                        false -> al_car(Ur)
                    end,
                    Fm1 = case ((Ur =:= nil orelse Ur =:= []) orelse al_truthy(ColdP)) of
                        true -> FixedEv;
                        false -> al_cdr(Ur)
                    end,
                    Dr = case ((Defs =:= nil orelse Defs =:= []) orelse
                        ((not al_truthy(StP)) andalso
                            al_truthy(case al_null(al_cdr(Defs)) of
                                true -> (not al_pairp(al_at(al_car(Defs), 2)));
                                false -> xa_air_ra_opnds_plain_p(Defs)
                            end))) of
                        true -> nil;
                        false -> xa_air_ra_iv_extend_defs(Defs, Uses, Ipos, nil, StP, Sp1, Fm1, TiedEv, ArenaM)
                    end,
                    OneDef = ((is_list(Defs) andalso Defs =/= []) andalso al_null(al_cdr(Defs))),
                    Ohk = case (al_truthy(OneDef) andalso (is_list(Uses) andalso Uses =/= [])) of
                        true -> xa_air_ra_op_hint_kind(al_at(Mi, 0), X64P, al_null(al_cdr(Uses)));
                        false -> 0
                    end,
                    CopyP = (Ohk =:= 4),
                    Hk0 = case al_truthy(CopyP) of
                        true -> 0;
                        false -> Ohk
                    end,
                    Hk = case (Hk0 =:= 0) of
                        true -> 0;
                        false -> case (not al_pairp(al_at(al_car(Defs), 2))) of
                            true -> Hk0;
                            false -> case ((Hk0 =:= 2) andalso al_pairp(al_cdr(Uses))) of
                                true -> 2;
                                false -> 0
                            end
                        end
                    end,
                    Tm1 = case (Dr =:= nil orelse Dr =:= []) of
                        true -> TiedEv;
                        false -> al_at(Dr, 2)
                    end,
                    Tm2 = case (al_truthy(CopyP) orelse (Hk =:= 1) orelse (Hk =:= 3)) of
                        true -> xa_air_ra_iv_copy_hint(Uses, Defs, Tm1);
                        false -> Tm1
                    end,
                    T2e = case ((Hk >= 2) andalso
                        al_pairp(al_cdr(Uses)) andalso
                        (not (al_at(al_car(Uses), 1) =:= al_at(al_car(al_cdr(Uses)), 1)))) of
                        true -> al_cons(al_cons(al_at(al_car(Defs), 1), al_at(al_car(al_cdr(Uses)), 1)), Tied2Ev);
                        false -> Tied2Ev
                    end,
                    CandNewP = case al_truthy(CopyP) of
                        true ->
                            (not (al_at(al_car(Defs), 1) =:= al_at(al_car(Uses), 1)));
                        false -> nil
                    end,
                    xa_air_ra_iv_walk_insts(
                        Minsts,
                        al_wrap((I + 1)),
                        N,
                        BlkStart,
                        Bid,
                        IdMap,
                        Astk,
                        StP,
                        case (Dr =:= nil orelse Dr =:= []) of
                            true -> Sp1;
                            false -> al_at(Dr, 0)
                        end,
                        case (Dr =:= nil orelse Dr =:= []) of
                            true -> Fm1;
                            false -> al_at(Dr, 1)
                        end,
                        Tm2,
                        case (Dr =:= nil orelse Dr =:= []) of
                            true -> ArenaM;
                            false -> al_at(Dr, 3)
                        end,
                        case al_truthy(CandNewP) of
                            true -> al_put(Cand, al_at(al_car(Defs), 1), al_at(al_car(Uses), 1));
                            false -> Cand
                        end,
                        FlagOpen,
                        FrAcc,
                        SpAcc,
                        CallAcc,
                        ClobAcc,
                        AeAcc,
                        FclobAcc,
                        CspAcc,
                        case (Ur =:= nil orelse Ur =:= []) of
                            true -> SoftAcc;
                            false -> xa_air_ra_walk_soft_uses(Uses, Ipos, SoftAcc)
                        end,
                        case (Defs =:= nil orelse Defs =:= []) of
                            true -> Dlist;
                            false -> case al_truthy(OneDef) of
                                true -> al_cons(al_at(al_car(Defs), 1), Dlist);
                                false -> xa_air_ra_liv_opnds_vids(Defs, Dlist)
                            end
                        end,
                        case al_truthy(CandNewP) of
                            true -> al_cons(al_at(al_car(Defs), 1), CandL);
                            false -> CandL
                        end,
                        X64P,
                        ColdP,
                        T2e
                    );
                false ->
                    xa_air_ra_iv_walk_inst_full(
                        Minsts,
                        I,
                        N,
                        BlkStart,
                        Bid,
                        IdMap,
                        Astk,
                        StP,
                        Spans,
                        FixedEv,
                        TiedEv,
                        ArenaM,
                        Cand,
                        FlagOpen,
                        FrAcc,
                        SpAcc,
                        CallAcc,
                        ClobAcc,
                        AeAcc,
                        FclobAcc,
                        CspAcc,
                        SoftAcc,
                        Dlist,
                        CandL,
                        X64P,
                        ColdP,
                        Tied2Ev
                    )
            end
    end.

%% Slow path of xa-air-ra-iv-walk-insts for an instruction with flags, clobbers or an open arena: also tracks calls,
%% safepoints, flag ranges, flag clobbers, arena regions and arena exits, then continues the walk at the next instruction.
% local
% -spec xa_air_ra_iv_walk_inst_full(list(), integer(), integer(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_ra_iv_walk_inst_full(Minsts, I, N, BlkStart, Bid, IdMap, Astk, StP, Spans, FixedEv, TiedEv, ArenaM, Cand, FlagOpen, FrAcc, SpAcc, CallAcc, ClobAcc, AeAcc, FclobAcc, CspAcc, SoftAcc, Dlist, CandL, X64P, ColdP, Tied2Ev) ->
    Mi = al_at(Minsts, I),
    Clobs = al_at(Mi, 3),
    Fl = al_at(Mi, 4),
    Ipos = al_wrap((BlkStart + al_wrap((2 * al_wrap((I + 1)))))),
    Uses = al_at(Mi, 1),
    Defs = al_at(Mi, 2),
    TcallP = case ((Fl band 3) =:= 0) of
        true -> nil;
        false -> xa_air_v_tailcall_op_p(al_at(Mi, 0))
    end,
    SpP = ((not al_truthy(TcallP)) andalso (not ((Fl band 1) =:= 0)) andalso ((Fl band 256) =:= 0)),
    RcallP = ((not al_truthy(TcallP)) andalso (not ((Fl band 2) =:= 0))),
    CallP = case al_truthy(RcallP) of true -> ((Fl band 256) =:= 0); false -> nil end,
    FdefP = (not ((Fl band 4) =:= 0)),
    FuseP = (not ((Fl band 8) =:= 0)),
    AenterP = (not ((Fl band 16) =:= 0)),
    AexitP = (not ((Fl band 32) =:= 0)),
    FclobAcc1 = case ((not (FlagOpen =:= nil orelse FlagOpen =:= [])) andalso
        (not al_truthy(FuseP)) andalso
        (al_truthy(FdefP) orelse
            al_truthy(RcallP) orelse
            ((is_list(Clobs) andalso Clobs =/= []) andalso al_truthy(xa_air_ra_in_list_p("flags", Clobs))))) of
        true -> al_cons(Ipos, FclobAcc);
        false -> FclobAcc
    end,
    FrAcc1 = case (al_truthy(FuseP) andalso (not (FlagOpen =:= nil orelse FlagOpen =:= []))) of
        true -> al_cons(al_cons(FlagOpen, Ipos), FrAcc);
        false -> FrAcc
    end,
    FlagOpen1 = case al_truthy(FdefP) of
        true -> Ipos;
        false -> case al_truthy(FuseP) of
            true -> nil;
            false -> FlagOpen
        end
    end,
    ClosingRid = case (al_truthy(AexitP) andalso (is_list(Astk) andalso Astk =/= [])) of
        true -> al_car(Astk);
        false -> nil
    end,
    AstkAfterExit = case (al_truthy(AexitP) andalso (is_list(Astk) andalso Astk =/= [])) of
        true -> al_cdr(Astk);
        false -> Astk
    end,
    DefRid = case (is_list(AstkAfterExit) andalso AstkAfterExit =/= []) of
        true -> al_car(AstkAfterExit);
        false -> nil
    end,
    Ur = case ((Uses =:= nil orelse Uses =:= []) orelse
        ((not al_truthy(StP)) andalso
            ((al_truthy(ColdP) andalso (not ((Fl band 2) =:= 0))) orelse
                al_truthy(case al_null(al_cdr(Uses)) of
                    true -> (not al_pairp(al_at(al_car(Uses), 2)));
                    false -> xa_air_ra_opnds_plain_p(Uses)
                end)))) of
        true -> nil;
        false -> xa_air_ra_iv_extend_uses(Uses, Ipos, StP, Spans, FixedEv)
    end,
    Sp1 = case (Ur =:= nil orelse Ur =:= []) of
        true -> Spans;
        false -> al_car(Ur)
    end,
    Fm1 = case ((Ur =:= nil orelse Ur =:= []) orelse al_truthy(ColdP)) of
        true -> FixedEv;
        false -> al_cdr(Ur)
    end,
    Dr = case ((Defs =:= nil orelse Defs =:= []) orelse
        ((not al_truthy(StP)) andalso
            (DefRid =:= nil orelse DefRid =:= []) andalso
            al_truthy(case al_null(al_cdr(Defs)) of
                true -> (not al_pairp(al_at(al_car(Defs), 2)));
                false -> xa_air_ra_opnds_plain_p(Defs)
            end))) of
        true -> nil;
        false -> xa_air_ra_iv_extend_defs(Defs, Uses, Ipos, DefRid, StP, Sp1, Fm1, TiedEv, ArenaM)
    end,
    OneDef = ((is_list(Defs) andalso Defs =/= []) andalso al_null(al_cdr(Defs))),
    Ohk = case (al_truthy(OneDef) andalso (is_list(Uses) andalso Uses =/= [])) of
        true -> xa_air_ra_op_hint_kind(al_at(Mi, 0), X64P, al_null(al_cdr(Uses)));
        false -> 0
    end,
    CopyP = (Ohk =:= 4),
    Hk0 = case al_truthy(CopyP) of
        true -> 0;
        false -> Ohk
    end,
    Hk = case (Hk0 =:= 0) of
        true -> 0;
        false -> case (not al_pairp(al_at(al_car(Defs), 2))) of
            true -> Hk0;
            false -> case ((Hk0 =:= 2) andalso al_pairp(al_cdr(Uses))) of
                true -> 2;
                false -> 0
            end
        end
    end,
    Sp2 = case (Dr =:= nil orelse Dr =:= []) of
        true -> Sp1;
        false -> al_at(Dr, 0)
    end,
    Fm2 = case (Dr =:= nil orelse Dr =:= []) of
        true -> Fm1;
        false -> al_at(Dr, 1)
    end,
    Tm1 = case (Dr =:= nil orelse Dr =:= []) of
        true -> TiedEv;
        false -> al_at(Dr, 2)
    end,
    Tm2 = case (al_truthy(CopyP) orelse (Hk =:= 1) orelse (Hk =:= 3)) of
        true -> xa_air_ra_iv_copy_hint(Uses, Defs, Tm1);
        false -> Tm1
    end,
    T2e = case ((Hk >= 2) andalso
        al_pairp(al_cdr(Uses)) andalso
        (not (al_at(al_car(Uses), 1) =:= al_at(al_car(al_cdr(Uses)), 1)))) of
        true -> al_cons(al_cons(al_at(al_car(Defs), 1), al_at(al_car(al_cdr(Uses)), 1)), Tied2Ev);
        false -> Tied2Ev
    end,
    CandNewP = case al_truthy(CopyP) of
        true ->
            (not (al_at(al_car(Defs), 1) =:= al_at(al_car(Uses), 1)));
        false -> nil
    end,
    Cand1 = case al_truthy(CandNewP) of
        true -> al_put(Cand, al_at(al_car(Defs), 1), al_at(al_car(Uses), 1));
        false -> Cand
    end,
    Am2 = case (Dr =:= nil orelse Dr =:= []) of
        true -> ArenaM;
        false -> al_at(Dr, 3)
    end,
    AstkNext = case al_truthy(AenterP) of
        true ->
            Rid0 = maps:get(xa_air_ra_arena_id_key(Bid, I), IdMap, nil),
            Rid = case (Rid0 =:= nil orelse Rid0 =:= []) of
                true -> 1;
                false -> Rid0
            end,
            al_cons(Rid, AstkAfterExit);
        false -> AstkAfterExit
    end,
    SpAcc1 = case al_truthy(SpP) of
        true -> al_cons(Ipos, SpAcc);
        false -> SpAcc
    end,
    CallAcc1 = case al_truthy(CallP) of
        true -> al_cons(Ipos, CallAcc);
        false -> CallAcc
    end,
    ClobAcc1 = case (Clobs =:= nil orelse Clobs =:= []) of
        true -> ClobAcc;
        false -> al_cons(al_cons(Ipos, Clobs), ClobAcc)
    end,
    AeAcc1 = case al_truthy(AexitP) of
        true -> al_cons([Ipos, xa_air_ra_liv_opnds_vids(Defs, nil), ClosingRid], AeAcc);
        false -> AeAcc
    end,
    CspAcc1 = case ((Fl band 256) =:= 0) of
        true -> CspAcc;
        false -> al_cons(Ipos, CspAcc)
    end,
    SoftAcc1 = case ((not ((Fl band 2) =:= 0)) orelse (Ur =:= nil orelse Ur =:= [])) of
        true -> SoftAcc;
        false -> xa_air_ra_walk_soft_uses(Uses, Ipos, SoftAcc)
    end,
    Dlist1 = case (Defs =:= nil orelse Defs =:= []) of
        true -> Dlist;
        false -> case al_truthy(OneDef) of
            true -> al_cons(al_at(al_car(Defs), 1), Dlist);
            false -> xa_air_ra_liv_opnds_vids(Defs, Dlist)
        end
    end,
    xa_air_ra_iv_walk_insts(
        Minsts,
        al_wrap((I + 1)),
        N,
        BlkStart,
        Bid,
        IdMap,
        AstkNext,
        StP,
        Sp2,
        Fm2,
        Tm2,
        Am2,
        Cand1,
        FlagOpen1,
        FrAcc1,
        SpAcc1,
        CallAcc1,
        ClobAcc1,
        AeAcc1,
        FclobAcc1,
        CspAcc1,
        SoftAcc1,
        Dlist1,
        case al_truthy(CandNewP) of
            true -> al_cons(al_at(al_car(Defs), 1), CandL);
            false -> CandL
        end,
        X64P,
        ColdP,
        T2e
    ).

%% Fused single-dispatch hint classification for a single-def instruction: 4 for pure re-typing copies (when 1 use),
%% 1 for `l.fix.word` (a move or an in-place tag mask on both targets) and x86-64 unary in-place ops, the AArch64
%% preferences of xa-air-ra-a64-hint-kind, 2 for x86-64 commutative ALU ops, 3 for x86-64 l.mul, else 0.
xa_air_ra_op_hint_kind(Op, X64P, OneUseP) ->
    N = al_len(Op),
    case ((N < 4) orelse (not (al_at(Op, 0) =:= 108)) orelse (not (al_at(Op, 1) =:= 46))) of
        true -> 0;
        false ->
            C = al_at(Op, 2),
            case (al_truthy(OneUseP) andalso
                (N >= 10) andalso
                (((C =:= 118) andalso ((Op =:= "l.val.bits") orelse (Op =:= "l.val.from.i64"))) orelse
                    ((C =:= 102) andalso (Op =:= "l.fix.word.t0")) orelse
                    ((C =:= 105) andalso (Op =:= "l.i64.to.ptr")) orelse
                    ((C =:= 112) andalso (Op =:= "l.ptr.to.i64")))) of
                true -> 4;
                false -> case (al_truthy(OneUseP) andalso (C =:= 102) andalso (Op =:= "l.fix.word")) of
                    true -> 1;
                    false -> case (not al_truthy(X64P)) of
                        true -> xa_air_ra_a64_hint_kind(Op, C);
                        false -> case (C =:= 97) of
                            true -> case ((Op =:= "l.add") orelse (Op =:= "l.and")) of
                                true -> 2;
                                false -> 0
                            end;
                            false -> case (C =:= 111) of
                                true -> case (Op =:= "l.or") of
                                    true -> 2;
                                    false -> 0
                                end;
                                false -> case (C =:= 120) of
                                    true -> case (Op =:= "l.xor") of
                                        true -> 2;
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
                                            false -> case (C =:= 98) of
                                                true -> case (Op =:= "l.bswap") of
                                                    true -> 1;
                                                    false -> 0
                                                end;
                                                false -> 0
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

%% Returns true for AIR-L ops that only re-type a register (the backend lowers them to a move or nothing).
xa_air_ra_copy_op_p(Op) ->
    ((al_len(Op) >= 10) andalso
        (al_at(Op, 0) =:= 108) andalso
        ((Op =:= "l.i64.to.ptr") orelse
            (Op =:= "l.ptr.to.i64") orelse
            (Op =:= "l.val.bits") orelse
            (Op =:= "l.val.from.i64") orelse
            (Op =:= "l.fix.word.t0"))).

%% Records a coalescing preference for a re-typing op with one def and one use: the def prefers the source's
%% register, which linear scan can reuse when the source's interval ends at this instruction (no move). Prepends a
%% `(dv uv)` event, which applies only while the def has no tied hint yet (see xa-air-ra-ev-tied).
xa_air_ra_iv_copy_hint(Uses, Defs, TiedEv) ->
    Dv = al_at(al_car(Defs), 1),
    Uv = al_at(al_car(Uses), 1),
    case (is_number(Dv) andalso is_number(Uv) andalso (Uv >= 0)) of
        true -> al_cons([Dv | [Uv]], TiedEv);
        false -> TiedEv
    end.

%% Walks blocks in RPO order to assign linear positions and accumulate span starts (when `st-p`), instruction
%% metadata, the candidate pure copies `cand` (`d -> u`, see xa-air-ra-cc-roots; `cand-l` lists their defs), cold
%% safepoints, soft fixed-operand uses, the defined vregs (parameters included) for copy-class def counting and, for
%% x86-64 (`x64-p`), two-address hints (secondary ties in `tied2-ev`).
xa_air_ra_iv_walk_blks(Ord, Blks, LiveIn, LiveOut, IdMap, ArenaIn, CurPos, StP, Spans, FixedEv, TiedEv, ArenaM, Cand, FrAcc, SpAcc, CallAcc, ClobAcc, AeAcc, FclobAcc, BlkSpans, CspAcc, SoftAcc, Dlist, CandL, X64P, Tied2Ev) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true ->
            al_vec([
                Spans,
                FixedEv,
                TiedEv,
                ArenaM,
                lists:reverse(FrAcc),
                lists:reverse(SpAcc),
                lists:reverse(CallAcc),
                lists:reverse(ClobAcc),
                lists:reverse(AeAcc),
                lists:reverse(FclobAcc),
                BlkSpans,
                Cand,
                lists:reverse(CspAcc),
                SoftAcc,
                Dlist,
                CandL,
                CurPos,
                Tied2Ev
            ]);
        false ->
            Bid = al_car(Ord),
            Blk = al_at(Blks, Bid),
            BlkStart = CurPos,
            Params = al_at(Blk, 3),
            Minsts = al_at(Blk, 4),
            Astk = case (al_len(ArenaIn) =:= 0) of
                true -> nil;
                false -> maps:get(Bid, ArenaIn, nil)
            end,
            InRid = case (is_list(Astk) andalso Astk =/= []) of
                true -> al_car(Astk);
                false -> nil
            end,
            Sp1 = case al_truthy(StP) of
                true ->
                    xa_air_ra_iv_note_start_vids(
                        Params,
                        BlkStart,
                        xa_air_ra_iv_note_start_vids(al_at(LiveIn, Bid), BlkStart, Spans)
                    );
                false -> Spans
            end,
            Am0 = xa_air_ra_iv_mark_vids_arena(Params, InRid, ArenaM),
            Wres = xa_air_ra_iv_walk_insts(
                Minsts,
                0,
                al_len(Minsts),
                BlkStart,
                Bid,
                IdMap,
                Astk,
                StP,
                Sp1,
                FixedEv,
                TiedEv,
                Am0,
                Cand,
                nil,
                FrAcc,
                SpAcc,
                CallAcc,
                ClobAcc,
                AeAcc,
                FclobAcc,
                CspAcc,
                SoftAcc,
                xa_rev_prepend(Params, Dlist),
                CandL,
                X64P,
                al_at(Blk, 2),
                Tied2Ev
            ),
            BlkEnd = al_at(Wres, 0),
            Sp2 = case al_truthy(StP) of
                true -> xa_air_ra_iv_note_start_vids(al_at(LiveOut, Bid), BlkEnd, al_at(Wres, 1));
                false -> al_at(Wres, 1)
            end,
            Bs1 = al_put(BlkSpans, Bid, al_cons(BlkStart, BlkEnd)),
            xa_air_ra_iv_walk_blks(
                al_cdr(Ord),
                Blks,
                LiveIn,
                LiveOut,
                IdMap,
                ArenaIn,
                BlkEnd,
                StP,
                Sp2,
                al_at(Wres, 2),
                al_at(Wres, 3),
                al_at(Wres, 4),
                al_at(Wres, 11),
                al_at(Wres, 5),
                al_at(Wres, 6),
                al_at(Wres, 7),
                al_at(Wres, 8),
                al_at(Wres, 9),
                al_at(Wres, 10),
                Bs1,
                al_at(Wres, 12),
                al_at(Wres, 13),
                al_at(Wres, 14),
                al_at(Wres, 15),
                X64P,
                al_at(Wres, 16)
            )
    end.

%% Records a vreg's final `(start . end)` span at its first sighting in the reverse walk (= its last forward position).
xa_air_ra_iv_note_end(Vid, Pos, Starts, Spans) ->
    case maps:is_key(Vid, Spans) of
        true -> Spans;
        false -> al_put(Spans, Vid, al_cons(maps:get(Vid, Starts, nil), Pos))
    end.

%% Reverse-walk span ends for every vreg ID in a list at `pos`.
xa_air_ra_iv_note_end_vids(Vids, Pos, Starts, Spans) ->
    case (Vids =:= nil orelse Vids =:= []) of
        true -> Spans;
        false ->
            xa_air_ra_iv_note_end_vids(
                al_cdr(Vids),
                Pos,
                Starts,
                xa_air_ra_iv_note_end(al_car(Vids), Pos, Starts, Spans)
            )
    end.

%% Reverse-walk span ends for MIR operands sitting at `pos` (instruction uses).
xa_air_ra_iv_note_end_uses(Uses, Pos, Starts, Spans) ->
    case (Uses =:= nil orelse Uses =:= []) of
        true -> Spans;
        false ->
            xa_air_ra_iv_note_end_uses(
                al_cdr(Uses),
                Pos,
                Starts,
                xa_air_ra_iv_note_end(al_at(al_car(Uses), 1), Pos, Starts, Spans)
            )
    end.

%% Reverse-walk end update for a normal def at `ipos+1`: the only event that can sit above an already-recorded end,
%% namely an early-clobber def (`ipos`) of the same vreg listed earlier in the same instruction; keeps the maximum.
xa_air_ra_iv_note_end_max(Vid, Pos, Starts, Spans) ->
    Cur = maps:get(Vid, Spans, nil),
    case (Cur =:= nil orelse Cur =:= []) of
        true -> al_put(Spans, Vid, al_cons(maps:get(Vid, Starts, nil), Pos));
        false -> case (al_cdr(Cur) < Pos) of
            true -> al_put(Spans, Vid, al_cons(al_car(Cur), Pos));
            false -> Spans
        end
    end.

%% Reverse-walk span ends for def operands (`ipos` for early-clobber, `ipos+1` otherwise).
xa_air_ra_iv_note_end_defs(Defs, Ipos, Starts, Spans) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Spans;
        false ->
            D = al_car(Defs),
            xa_air_ra_iv_note_end_defs(
                al_cdr(Defs),
                Ipos,
                Starts,
                case (al_at(D, 2) =:= early) of
                    true -> xa_air_ra_iv_note_end(al_at(D, 1), Ipos, Starts, Spans);
                    false -> xa_air_ra_iv_note_end_max(al_at(D, 1), al_wrap((Ipos + 1)), Starts, Spans)
                end
            )
    end.

%% Visits one block's instructions last-to-first (defs before uses) recording span ends.
xa_air_ra_iv_rev_insts(Minsts, I, BlkStart, Starts, Spans) ->
    case (I < 0) of
        true -> Spans;
        false ->
            Ipos = al_wrap((BlkStart + al_wrap((2 * al_wrap((I + 1)))))),
            Mi = al_at(Minsts, I),
            S1 = xa_air_ra_iv_note_end_defs(al_at(Mi, 2), Ipos, Starts, Spans),
            xa_air_ra_iv_rev_insts(
                Minsts,
                al_wrap((I - 1)),
                BlkStart,
                Starts,
                xa_air_ra_iv_note_end_uses(al_at(Mi, 1), Ipos, Starts, S1)
            )
    end.

%% Reverse of the forward interval walk over `rord` (reversed block order): live-out, instructions, params
%% (`blk-start+1`), live-in; yields each vreg's `(min . max)` position span with one map insert per vreg.
xa_air_ra_iv_rev_blks(Rord, Blks, LiveIn, LiveOut, BlkSpans, Starts, Spans) ->
    case (Rord =:= nil orelse Rord =:= []) of
        true -> Spans;
        false ->
            Bid = al_car(Rord),
            Blk = al_at(Blks, Bid),
            Bs = maps:get(Bid, BlkSpans, nil),
            BlkStart = al_car(Bs),
            Minsts = al_at(Blk, 4),
            S1 = xa_air_ra_iv_note_end_vids(al_at(LiveOut, Bid), al_cdr(Bs), Starts, Spans),
            S2 = xa_air_ra_iv_rev_insts(Minsts, al_wrap((al_len(Minsts) - 1)), BlkStart, Starts, S1),
            S3 = xa_air_ra_iv_note_end_vids(al_at(Blk, 3), al_wrap((BlkStart + 1)), Starts, S2),
            xa_air_ra_iv_rev_blks(
                al_cdr(Rord),
                Blks,
                LiveIn,
                LiveOut,
                BlkSpans,
                Starts,
                xa_air_ra_iv_note_end_vids(al_at(LiveIn, Bid), BlkStart, Starts, S3)
            )
    end.

%% Sorted, deduplicated positions of every instruction that is a call, a safepoint or declares register clobbers.
xa_air_ra_xp_positions(SpList, CallList, ClobList) ->
    xa_air_ra_iset_union(
        xa_air_ra_iset_union(xa_air_ra_ensure_iset(SpList), xa_air_ra_ensure_iset(CallList)),
        xa_air_ra_ensure_iset(xa_air_wproof_term_idxs(ClobList, nil))
    ).

%% Merges position kinds: bit 0 is a safepoint, bit 1 a call, bit 2 a cold safepoint, and bit 3 any crossing.
%% The last bit preserves explicit-clobber-only positions in the compact interval record.
xa_air_ra_xp_kinds(Ips, Sps, Calls, Csps, Acc) ->
    case (Ips =:= nil orelse Ips =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ips),
            S1 = xa_macho_adv_ints(Sps, P),
            C1 = xa_macho_adv_ints(Calls, P),
            K1 = xa_macho_adv_ints(Csps, P),
            xa_air_ra_xp_kinds(
                al_cdr(Ips),
                S1,
                C1,
                K1,
                al_cons(((case ((is_list(S1) andalso S1 =/= []) andalso (al_car(S1) =:= P)) of
                    true -> 9;
                    false -> 8
                end bor case ((is_list(C1) andalso C1 =/= []) andalso (al_car(C1) =:= P)) of
                    true -> 2;
                    false -> 0
                end) bor case ((is_list(K1) andalso K1 =/= []) andalso (al_car(K1) =:= P)) of
                    true -> 4;
                    false -> 0
                end), Acc)
            )
    end.

%% Collects the positions ipv[k..] below `hi`, OR-ing their kind bits; returns `(bits . positions-reversed)`.
xa_air_ra_xp_range_scan(Hi, Ipv, Kv, K, N, Bits, Acc) ->
    case ((K >= N) orelse (al_at(Ipv, K) >= Hi)) of
        true -> al_cons(Bits, Acc);
        false ->
            xa_air_ra_xp_range_scan(
                Hi,
                Ipv,
                Kv,
                al_wrap((K + 1)),
                N,
                (Bits bor al_at(Kv, K)),
                al_cons(al_at(Ipv, K), Acc)
            )
    end.

%% Crossing scan of one vreg over its ascending live ranges `rs`: the interesting positions strictly inside a range.
%% Returns `(kind-bits . positions)`, positions ascending.
xa_air_ra_xp_ranges(Rs, Ipv, Kv, N, Bits, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> al_cons(Bits, lists:reverse(Acc));
        false ->
            R = xa_air_ra_xp_range_scan(
                al_cdr(al_car(Rs)),
                Ipv,
                Kv,
                xa_air_ra_vec_first_gt(Ipv, al_car(al_car(Rs)), 0, N),
                N,
                Bits,
                Acc
            ),
            xa_air_ra_xp_ranges(al_cdr(Rs), Ipv, Kv, N, al_car(R), al_cdr(R))
    end.

%% Builds the crossing context `(vec ipv kv)` (interesting positions and their kind bits) from the interval walk
%% results, or nil when the function has no call, safepoint or clobbering instruction. Cold-safepoint positions
%% (`csp-list`) get kind bit 4.
xa_air_ra_xp_context(SpList, CallList, ClobList, CspList) ->
    Sps = xa_air_ra_ensure_iset(SpList),
    Calls = xa_air_ra_ensure_iset(CallList),
    Csps = xa_air_ra_ensure_iset(CspList),
    Ips = xa_air_ra_iset_union(xa_air_ra_xp_positions(Sps, Calls, ClobList), Csps),
    case (Ips =:= nil orelse Ips =:= []) of
        true -> nil;
        false ->
            al_vec([
                xa_air_list_to_vec(Ips),
                xa_air_list_to_vec(xa_air_ra_xp_kinds(Ips, Sps, Calls, Csps, nil))
            ])
    end.

%% Linear positions of the cold-safepoint instructions (MIR flag 256: GC and caller-saved clobbers only on an
%% out-of-line slow path whose live caller-saved registers the backend saves per the RA save plan), ascending.
xa_air_ra_csp_positions(Ord, Blks, BlkSpans, Acc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Bid = al_car(Ord),
            Bs = maps:get(Bid, BlkSpans, nil),
            Minsts = al_at(al_at(Blks, Bid), 4),
            xa_air_ra_csp_positions(
                al_cdr(Ord),
                Blks,
                BlkSpans,
                case (Bs =:= nil orelse Bs =:= []) of
                    true -> Acc;
                    false -> xa_air_ra_csp_insts(Minsts, 0, al_len(Minsts), al_car(Bs), Acc)
                end
            )
    end.

%% Prepends the positions of one block's cold-safepoint instructions (reversed accumulation).
xa_air_ra_csp_insts(Minsts, I, N, BlkStart, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_ra_csp_insts(
                Minsts,
                al_wrap((I + 1)),
                N,
                BlkStart,
                case ((al_at(al_at(Minsts, I), 4) band 256) =:= 0) of
                    true -> Acc;
                    false -> al_cons(al_wrap((BlkStart + al_wrap((2 * al_wrap((I + 1)))))), Acc)
                end
            )
    end.

%% Whether `val` spills may take GC slots: only when the frame is counted anyway, exactly the frame finalizer's test
%% minus its own GC-slot term. Cold safepoints are left out: a GC-capable one already sets the MIR has-safepoint flag,
%% and a nogc one keeps the frame uncounted, so a GC-slot spill there would force a counted frame on an `r12`/`r13`
%% unlocked no-heap-regs function.
xa_air_ra_allow_gc_spill_p(Mfn, CatchP, Sps) ->
    case (not al_null(al_at(Mfn, 4))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case case al_truthy(CatchP) of true -> (not al_null(al_at(Mfn, 5))); false -> nil end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    (not (Sps =:= nil orelse Sps =:= []))
            end
    end.

%% Prepends the partner events of one edge-copy list (`(dst . src)` to `ein`, `(src . dst)` to `eout`; self-copies
%% skipped).
xa_air_ra_ec_partner_pairs(Pairs, Ein, Eout) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> al_cons(Ein, Eout);
        false ->
            D = al_car(al_car(Pairs)),
            Sv = al_cdr(al_car(Pairs)),
            case (D =:= Sv) of
                true -> xa_air_ra_ec_partner_pairs(al_cdr(Pairs), Ein, Eout);
                false ->
                    xa_air_ra_ec_partner_pairs(
                        al_cdr(Pairs),
                        al_cons(al_cons(D, Sv), Ein),
                        al_cons(al_cons(Sv, D), Eout)
                    )
            end
    end.

%% Prepends the partner events of every pair of one block's outgoing edge-copy lists.
xa_air_ra_ec_partner_ecs(Ecs, Ein, Eout) ->
    case (Ecs =:= nil orelse Ecs =:= []) of
        true -> al_cons(Ein, Eout);
        false ->
            R = xa_air_ra_ec_partner_pairs(al_nth(1, al_car(Ecs)), Ein, Eout),
            xa_air_ra_ec_partner_ecs(al_cdr(Ecs), al_car(R), al_cdr(R))
    end.

%% Edge-copy partner events over the block order, each list sorted by vid (program order kept per vid): `(ein . eout)`
%% with `(param . vreg copied into it)` and `(vreg . param it is copied into)` events (copy-coalescing hints for linear
%% scan, folded per vreg by xa-air-ra-ev-uniq).
xa_air_ra_ec_partner_maps(Ord, Blks, Ein, Eout) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> al_cons(xa_air_ra_sort_car(lists:reverse(Ein)), xa_air_ra_sort_car(lists:reverse(Eout)));
        false ->
            R = xa_air_ra_ec_partner_ecs(al_at(al_at(Blks, al_car(Ord)), 6), Ein, Eout),
            xa_air_ra_ec_partner_maps(al_cdr(Ord), Blks, al_car(R), al_cdr(R))
    end.

%% Prepends range [lo, hi] to the ascending ranges `rest` (all after it), merging when the first one starts at hi+1.
xa_air_ra_rng_add(Lo, Hi, Rest) ->
    case ((is_list(Rest) andalso Rest =/= []) andalso (al_wrap((Hi + 1)) >= al_car(al_car(Rest)))) of
        true -> al_cons(al_cons(Lo, xa_air_ra_max2(Hi, al_cdr(al_car(Rest)))), al_cdr(Rest));
        false -> al_cons(al_cons(Lo, Hi), Rest)
    end.

%% Opens a run of `vid` ending at `hi` (its last position in the current block).
xa_air_ra_rng_open(Vid, Hi, Rng) ->
    Ent = maps:get(Vid, Rng, nil),
    case (Ent =:= nil orelse Ent =:= []) of
        true -> al_put(Rng, Vid, al_vec([true, Hi, nil, Hi]));
        false -> case al_truthy(al_at(Ent, 0)) of
            true -> Rng;
            false -> al_put(Rng, Vid, al_vec([true, Hi, al_at(Ent, 2), al_at(Ent, 3)]))
        end
    end.

%% Closes `vid`'s open run at `lo`; with no open run, adds [lo, hi0] (a dead def or parameter) unless already covered.
xa_air_ra_rng_close(Vid, Lo, Hi0, Rng) ->
    Ent = maps:get(Vid, Rng, nil),
    case (Ent =:= nil orelse Ent =:= []) of
        true -> al_put(Rng, Vid, al_vec([nil, 0, [al_cons(Lo, Hi0)], Hi0]));
        false -> case al_truthy(al_at(Ent, 0)) of
            true -> al_put(Rng, Vid, al_vec([nil, 0, xa_air_ra_rng_add(Lo, al_at(Ent, 1), al_at(Ent, 2)), al_at(Ent, 3)]));
            false -> case (al_pairp(al_at(Ent, 2)) andalso
                (al_car(al_car(al_at(Ent, 2))) =< Lo) andalso
                (Hi0 =< al_cdr(al_car(al_at(Ent, 2))))) of
                true -> Rng;
                false -> al_put(Rng, Vid, al_vec([nil, 0, xa_air_ra_rng_add(Lo, Hi0, al_at(Ent, 2)), al_at(Ent, 3)]))
            end
        end
    end.

%% Removes key `k` from a small association list `al` (preserving order of remaining entries).
xa_air_ra_alist_del_int(K, Al, Acc) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(al_car(Al)) =:= K) of
            true -> xa_rev_prepend(Acc, al_cdr(Al));
            false -> xa_air_ra_alist_del_int(K, al_cdr(Al), al_cons(al_car(Al), Acc))
        end
    end.

%% Looks up `vid` in hybrid block-local map `lm` (nil, small assoc list, or map).
xa_air_ra_lm_get(Lm, Vid) ->
    case (Lm =:= nil orelse Lm =:= []) of
        true -> nil;
        false -> case (is_list(Lm) andalso Lm =/= []) of
            true -> xa_air_ra_alist_get_int(Vid, Lm);
            false -> maps:get(Vid, Lm, nil)
        end
    end.

%% Inserts absent `vid -> pos` into hybrid block-local map `lm` (promoting to map past 16 entries).
xa_air_ra_lm_put(Lm, Nlm, Vid, Pos) ->
    case ((Lm =:= nil orelse Lm =:= []) orelse (is_list(Lm) andalso Lm =/= [])) of
        true -> case (Nlm < 16) of
            true -> al_cons(al_cons(Vid, Pos), Lm);
            false -> al_put(xa_be_leaf_ut_al_map(Lm, #{}), Vid, Pos)
        end;
        false -> al_put(Lm, Vid, Pos)
    end.

%% Deletes `vid` from hybrid block-local map `lm`.
xa_air_ra_lm_del(Lm, Vid) ->
    case (Lm =:= nil orelse Lm =:= []) of
        true -> nil;
        false -> case (is_list(Lm) andalso Lm =/= []) of
            true -> xa_air_ra_alist_del_int(Vid, Lm, nil);
            false -> maps:remove(Vid, Lm)
        end
    end.

%% Returns all keys currently held in hybrid block-local map `lm`.
xa_air_ra_lm_keys(Lm) ->
    case (Lm =:= nil orelse Lm =:= []) of
        true -> nil;
        false -> case (is_list(Lm) andalso Lm =/= []) of
            true -> xa_ffi_cstr_saved_regs(Lm, nil);
            false -> maps:keys(Lm)
        end
    end.

%% Backward walk over one block, closing defs before opening uses at each instruction. Keep both
%% operand cursors to load each MIR instruction once. `i` counts instructions not yet loaded.
% local
% -spec xa_air_ra_rngl_insts(list(), integer(), any(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_ra_rngl_insts(Minsts, I, Defs, Uses, Ipos, Rng, Lm, Nlm, Lout) ->
    case (is_list(Defs) andalso Defs =/= []) of
        true -> D = al_car(Defs),
        Vid = al_at(D, 1),
        P = case (al_at(D, 2) =:= early) of
            true -> Ipos;
            false -> al_wrap((Ipos + 1))
        end,
        H = case (Nlm =:= 0) of
            true -> nil;
            false -> xa_air_ra_lm_get(Lm, Vid)
        end,
        case (H =:= nil orelse H =:= []) of
            true ->
                xa_air_ra_rngl_insts(
                    Minsts,
                    I,
                    al_cdr(Defs),
                    Uses,
                    Ipos,
                    xa_air_ra_rng_close(Vid, P, P, Rng),
                    Lm,
                    Nlm,
                    Lout
                );
            false ->
                xa_air_ra_rngl_insts(
                    Minsts,
                    I,
                    al_cdr(Defs),
                    Uses,
                    Ipos,
                    Rng,
                    xa_air_ra_lm_del(Lm, Vid),
                    al_wrap((Nlm - 1)),
                    al_cons([Vid | al_cons(P, H)], Lout)
                )
        end;
        false -> case (is_list(Uses) andalso Uses =/= []) of
            true -> Vid_1 = al_at(al_car(Uses), 1),
            case ((Nlm > 0) andalso (not al_null(xa_air_ra_lm_get(Lm, Vid_1)))) of
                true -> xa_air_ra_rngl_insts(Minsts, I, nil, al_cdr(Uses), Ipos, Rng, Lm, Nlm, Lout);
                false ->
                    Ent = maps:get(Vid_1, Rng, nil),
                    case ((not (Ent =:= nil orelse Ent =:= [])) andalso al_truthy(al_at(Ent, 0))) of
                        true -> xa_air_ra_rngl_insts(Minsts, I, nil, al_cdr(Uses), Ipos, Rng, Lm, Nlm, Lout);
                        false ->
                            xa_air_ra_rngl_insts(
                                Minsts,
                                I,
                                nil,
                                al_cdr(Uses),
                                Ipos,
                                Rng,
                                xa_air_ra_lm_put(Lm, Nlm, Vid_1, Ipos),
                                al_wrap((Nlm + 1)),
                                Lout
                            )
                    end
            end;
            false -> case (I =< 0) of
                true -> al_vec([Rng, Lm, Nlm, Lout]);
                false -> J = al_wrap((I - 1)),
                Mi = al_at(Minsts, J),
                xa_air_ra_rngl_insts(Minsts, J, al_at(Mi, 2), al_at(Mi, 1), al_wrap((Ipos - 2)), Rng, Lm, Nlm, Lout)
            end
        end
    end.

%% Closes the runs of the block parameters `ps` at block start `bs` (a never-sighted one covers [bs, bs+1]); returns
%% `(vec rng lm nlm lout)`.
xa_air_ra_rngl_params(Ps, Bs, Rng, Lm, Nlm, Lout) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_vec([Rng, Lm, Nlm, Lout]);
        false ->
            V = al_car(Ps),
            H = case (Nlm =:= 0) of
                true -> nil;
                false -> xa_air_ra_lm_get(Lm, V)
            end,
            case (H =:= nil orelse H =:= []) of
                true ->
                    xa_air_ra_rngl_params(
                        al_cdr(Ps),
                        Bs,
                        xa_air_ra_rng_close(V, Bs, al_wrap((Bs + 1)), Rng),
                        Lm,
                        Nlm,
                        Lout
                    );
                false ->
                    xa_air_ra_rngl_params(
                        al_cdr(Ps),
                        Bs,
                        Rng,
                        xa_air_ra_lm_del(Lm, V),
                        al_wrap((Nlm - 1)),
                        al_cons([V | al_cons(Bs, H)], Lout)
                    )
            end
    end.

%% Moves the local run of `vid` opened at `h` into `rng` (it continues into the previous block).
xa_air_ra_rngl_transfer(Vid, H, Rng) ->
    Ent = maps:get(Vid, Rng, nil),
    case (Ent =:= nil orelse Ent =:= []) of
        true -> al_put(Rng, Vid, al_vec([true, H, nil, H]));
        false -> al_put(Rng, Vid, al_vec([true, H, al_at(Ent, 2), xa_air_ra_max2(H, al_at(Ent, 3))]))
    end.

%% Closes at `bs` the runs of the live-in vregs `a` that are not live out of the previous block (local runs emit a
%% segment; parameters are already closed); returns `(vec rng lout nloc)`, `nloc` counting the local runs closed.
xa_air_ra_rngl_close_ins(A, Bs, Params, Rng, Lm, Lout, Nloc) ->
    case (A =:= nil orelse A =:= []) of
        true -> al_vec([Rng, Lout, Nloc]);
        false ->
            V = al_car(A),
            H = case (Lm =:= nil orelse Lm =:= []) of
                true -> nil;
                false -> xa_air_ra_lm_get(Lm, V)
            end,
            case (not (H =:= nil orelse H =:= [])) of
                true -> xa_air_ra_rngl_close_ins(
                    al_cdr(A),
                    Bs,
                    Params,
                    Rng,
                    Lm,
                    al_cons([V | al_cons(Bs, H)], Lout),
                    al_wrap((Nloc + 1))
                );
                false -> case ((not (Params =:= nil orelse Params =:= [])) andalso
                    al_truthy(xa_air_l_dual_has_ix_p(V, Params))) of
                    true -> xa_air_ra_rngl_close_ins(al_cdr(A), Bs, Params, Rng, Lm, Lout, Nloc);
                    false -> xa_air_ra_rngl_close_ins(al_cdr(A), Bs, Params, xa_air_ra_rng_close(V, Bs, Bs, Rng), Lm, Lout, Nloc)
                end
            end
    end.

%% Opens runs for every vreg of `vids` at `hi`.
xa_air_ra_rng_open_vids(Vids, Hi, Rng) ->
    case (Vids =:= nil orelse Vids =:= []) of
        true -> Rng;
        false -> xa_air_ra_rng_open_vids(al_cdr(Vids), Hi, xa_air_ra_rng_open(al_car(Vids), Hi, Rng))
    end.

%% Fast-path block boundary when `lm` is empty and the block has no parameters (zero `lm` or `params` checks).
xa_air_ra_rngl_boundary_fast(A, B, Bs, Hi, Rng) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_air_ra_rng_open_vids(B, Hi, Rng);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_air_ra_rngl_close_ins_fast(A, Bs, Rng);
            false -> case (al_car(A) =:= al_car(B)) of
                true -> xa_air_ra_rngl_boundary_fast(al_cdr(A), al_cdr(B), Bs, Hi, Rng);
                false -> case (al_car(A) < al_car(B)) of
                    true -> xa_air_ra_rngl_boundary_fast(al_cdr(A), B, Bs, Hi, xa_air_ra_rng_close(al_car(A), Bs, Bs, Rng));
                    false -> xa_air_ra_rngl_boundary_fast(A, al_cdr(B), Bs, Hi, xa_air_ra_rng_open(al_car(B), Hi, Rng))
                end
            end
        end
    end.

%% Fast-path close of live-in vregs `a` at `bs` when `lm` and `params` are both empty.
xa_air_ra_rngl_close_ins_fast(A, Bs, Rng) ->
    case (A =:= nil orelse A =:= []) of
        true -> Rng;
        false -> xa_air_ra_rngl_close_ins_fast(al_cdr(A), Bs, xa_air_ra_rng_close(al_car(A), Bs, Bs, Rng))
    end.

%% Block boundary at `bs`: merges the sorted live-in set `a` of the block starting there (local runs `lm`) with the
%% sorted live-out set `b` of the block before it (ending at `hi` + 1). A run in both stays open (a local one moves into
%% `rng`), one only live-in closes at `bs`, a vreg only live-out opens a run at `hi`. Returns `(vec rng lout nloc)`.
xa_air_ra_rngl_boundary(A, B, Bs, Hi, Params, Rng, Lm, Lout, Nloc) ->
    case (A =:= nil orelse A =:= []) of
        true -> al_vec([xa_air_ra_rng_open_vids(B, Hi, Rng), Lout, Nloc]);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_air_ra_rngl_close_ins(A, Bs, Params, Rng, Lm, Lout, Nloc);
            false -> case (al_car(A) =:= al_car(B)) of
                true -> V = al_car(A),
                H = case (Lm =:= nil orelse Lm =:= []) of
                    true -> nil;
                    false -> xa_air_ra_lm_get(Lm, V)
                end,
                case (not (H =:= nil orelse H =:= [])) of
                    true -> xa_air_ra_rngl_boundary(
                        al_cdr(A),
                        al_cdr(B),
                        Bs,
                        Hi,
                        Params,
                        xa_air_ra_rngl_transfer(V, H, Rng),
                        Lm,
                        Lout,
                        al_wrap((Nloc + 1))
                    );
                    false -> case ((not (Params =:= nil orelse Params =:= [])) andalso
                        al_truthy(xa_air_l_dual_has_ix_p(V, Params))) of
                        true -> xa_air_ra_rngl_boundary(
                            al_cdr(A),
                            al_cdr(B),
                            Bs,
                            Hi,
                            Params,
                            xa_air_ra_rng_open(V, Hi, Rng),
                            Lm,
                            Lout,
                            Nloc
                        );
                        false -> xa_air_ra_rngl_boundary(al_cdr(A), al_cdr(B), Bs, Hi, Params, Rng, Lm, Lout, Nloc)
                    end
                end;
                false -> case (al_car(A) < al_car(B)) of
                    true -> V_1 = al_car(A),
                    H_1 = case (Lm =:= nil orelse Lm =:= []) of
                        true -> nil;
                        false -> xa_air_ra_lm_get(Lm, V_1)
                    end,
                    case (not (H_1 =:= nil orelse H_1 =:= [])) of
                        true -> xa_air_ra_rngl_boundary(
                            al_cdr(A),
                            B,
                            Bs,
                            Hi,
                            Params,
                            Rng,
                            Lm,
                            al_cons([V_1 | al_cons(Bs, H_1)], Lout),
                            al_wrap((Nloc + 1))
                        );
                        false -> case ((not (Params =:= nil orelse Params =:= [])) andalso
                            al_truthy(xa_air_l_dual_has_ix_p(V_1, Params))) of
                            true -> xa_air_ra_rngl_boundary(al_cdr(A), B, Bs, Hi, Params, Rng, Lm, Lout, Nloc);
                            false -> xa_air_ra_rngl_boundary(
                                al_cdr(A),
                                B,
                                Bs,
                                Hi,
                                Params,
                                xa_air_ra_rng_close(V_1, Bs, Bs, Rng),
                                Lm,
                                Lout,
                                Nloc
                            )
                        end
                    end;
                    false -> xa_air_ra_rngl_boundary(
                        A,
                        al_cdr(B),
                        Bs,
                        Hi,
                        Params,
                        xa_air_ra_rng_open(al_car(B), Hi, Rng),
                        Lm,
                        Lout,
                        Nloc
                    )
                end
            end
        end
    end.

%% Local runs of `ks` (keys of `lm`) not in the sorted live-in set `ins` (only with inconsistent liveness): they stay
%% open into the previous block (moved into `rng`), or close at position 0 after the entry block (`entry-p`, segments).
xa_air_ra_rngl_leftovers(Ks, Ins, Lm, EntryP, Rng, Lout) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Rng, Lout);
        false -> case al_truthy(xa_air_l_dual_has_ix_p(al_car(Ks), Ins)) of
            true -> xa_air_ra_rngl_leftovers(al_cdr(Ks), Ins, Lm, EntryP, Rng, Lout);
            false -> case al_truthy(EntryP) of
                true -> xa_air_ra_rngl_leftovers(
                    al_cdr(Ks),
                    Ins,
                    Lm,
                    EntryP,
                    Rng,
                    al_cons([al_car(Ks) | al_cons(0, xa_air_ra_lm_get(Lm, al_car(Ks)))], Lout)
                );
                false -> xa_air_ra_rngl_leftovers(
                    al_cdr(Ks),
                    Ins,
                    Lm,
                    EntryP,
                    xa_air_ra_rngl_transfer(al_car(Ks), xa_air_ra_lm_get(Lm, al_car(Ks)), Rng),
                    Lout
                )
            end
        end
    end.

%% Walks `rord`, the reversed linear block order (instructions, parameters, then the boundary with the block before),
%% threading the range map `rng` and the local segments `lout`; returns `(rng . lout)`.
xa_air_ra_rng_blks(Rord, Blks, LiveIn, LiveOut, BlkSpans, Rng, Lout) ->
    case (Rord =:= nil orelse Rord =:= []) of
        true -> al_cons(Rng, Lout);
        false ->
            Bid = al_car(Rord),
            Bs = al_car(maps:get(Bid, BlkSpans, nil)),
            Blk = al_at(Blks, Bid),
            Minsts = al_at(Blk, 4),
            N = al_len(Minsts),
            Params = al_at(Blk, 3),
            R1 = case (N =:= 0) of
                true -> al_vec([Rng, nil, 0, Lout]);
                false ->
                    xa_air_ra_rngl_insts(
                        Minsts,
                        N,
                        nil,
                        nil,
                        al_wrap((Bs + al_wrap((2 * al_wrap((N + 1)))))),
                        Rng,
                        nil,
                        0,
                        Lout
                    )
            end,
            R2 = case (Params =:= nil orelse Params =:= []) of
                true -> R1;
                false -> xa_air_ra_rngl_params(Params, Bs, al_at(R1, 0), al_at(R1, 1), al_at(R1, 2), al_at(R1, 3))
            end,
            Rng2 = al_at(R2, 0),
            Lm = al_at(R2, 1),
            Nlm = al_at(R2, 2),
            Lout2 = al_at(R2, 3),
            Ins = al_at(LiveIn, Bid),
            Nxt = al_cdr(Rord),
            case ((Nlm =:= 0) andalso (Params =:= nil orelse Params =:= [])) of
                true ->
                    Rng3 = case (Nxt =:= nil orelse Nxt =:= []) of
                        true -> xa_air_ra_rngl_close_ins_fast(Ins, Bs, Rng2);
                        false -> xa_air_ra_rngl_boundary_fast(Ins, al_at(LiveOut, al_car(Nxt)), Bs, al_wrap((Bs - 1)), Rng2)
                    end,
                    xa_air_ra_rng_blks(Nxt, Blks, LiveIn, LiveOut, BlkSpans, Rng3, Lout2);
                false ->
                    R3 = case (Nxt =:= nil orelse Nxt =:= []) of
                        true -> xa_air_ra_rngl_close_ins(Ins, Bs, Params, Rng2, Lm, Lout2, 0);
                        false ->
                            xa_air_ra_rngl_boundary(
                                Ins,
                                al_at(LiveOut, al_car(Nxt)),
                                Bs,
                                al_wrap((Bs - 1)),
                                Params,
                                Rng2,
                                Lm,
                                Lout2,
                                0
                            )
                    end,
                    R4 = case (al_at(R3, 2) < Nlm) of
                        true ->
                            xa_air_ra_rngl_leftovers(
                                xa_air_ra_lm_keys(Lm),
                                Ins,
                                Lm,
                                (Nxt =:= nil orelse Nxt =:= []),
                                al_at(R3, 0),
                                al_at(R3, 1)
                            );
                        false -> al_cons(al_at(R3, 0), al_at(R3, 1))
                    end,
                    xa_air_ra_rng_blks(Nxt, Blks, LiveIn, LiveOut, BlkSpans, al_car(R4), al_cdr(R4))
            end
    end.

%% Live ranges of a multi-block function (see the section comment): `(rng . segs)`, the range map of the runs crossing
%% a block boundary and the block-local segments `(vid lo . hi)` sorted by vid (ascending positions per vid).
xa_air_ra_rng_build(Rord, Blks, LiveIn, LiveOut, BlkSpans) ->
    B0 = al_car(Rord),
    R = xa_air_ra_rng_blks(
        Rord,
        Blks,
        LiveIn,
        LiveOut,
        BlkSpans,
        xa_air_ra_rng_open_vids(al_at(LiveOut, B0), al_wrap((al_cdr(maps:get(B0, BlkSpans, nil)) - 1)), #{}),
        nil
    ),
    al_cons(al_car(R), xa_air_ra_sort_car(al_cdr(R))).

%% Opens runs in `rh` for every vreg of `vids` at `hi`, initializing `emax` (`rh[nv+v]`) if not yet higher.
% local
% !unique: Rh: !i64-vec, -> !i64-vec
% -spec xa_air_ra_rngd_open_vids(any(), integer(), integer(), list(integer())) -> list(integer()).
xa_air_ra_rngd_open_vids(Vids, Hi, Nv, Rh) ->
    case (Vids =:= nil orelse Vids =:= []) of
        true -> Rh;
        false ->
            V = al_car(Vids),
            case (al_at(Rh, V) >= 0) of
                true -> xa_air_ra_rngd_open_vids(al_cdr(Vids), Hi, Nv, Rh);
                false ->
                    Rh1 = i64_vec_set(Rh, V, Hi),
                    Ek = al_wrap((Nv + V)),
                    xa_air_ra_rngd_open_vids(
                        al_cdr(Vids),
                        Hi,
                        Nv,
                        case (al_at(Rh1, Ek) < Hi) of
                            true -> i64_vec_set(Rh1, Ek, Hi);
                            false -> Rh1
                        end
                    )
            end
    end.

%% Closes live-in vregs `a` at `bs` (entry boundary, skipping `params` already closed by `xa-air-ra-rngd-params`).
% local
% !unique: Rh: !i64-vec, Rr: !vec
% -spec xa_air_ra_rngd_close_ins(any(), integer(), any(), integer(), any(), any(), list(integer()), list()) -> any().
xa_air_ra_rngd_close_ins(A, Bs, Params, Nv, Nxt, Ctx, Rh, Rr) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_air_ra_rngd_blks(Nxt, Nv, Ctx, Rh, Rr);
        false ->
            V = al_car(A),
            case ((not (Params =:= nil orelse Params =:= [])) andalso
                al_truthy(xa_air_l_dual_has_ix_p(V, Params))) of
                true -> xa_air_ra_rngd_close_ins(al_cdr(A), Bs, Params, Nv, Nxt, Ctx, Rh, Rr);
                false ->
                    Oh = al_at(Rh, V),
                    case (Oh >= 0) of
                        true ->
                            xa_air_ra_rngd_close_ins(
                                al_cdr(A),
                                Bs,
                                Params,
                                Nv,
                                Nxt,
                                Ctx,
                                i64_vec_set(Rh, V, -1),
                                vec_set(Rr, V, xa_air_ra_rng_add(Bs, Oh, al_at(Rr, V)))
                            );
                        false ->
                            Rs = al_at(Rr, V),
                            case ((is_list(Rs) andalso Rs =/= []) andalso
                                (al_car(al_car(Rs)) =< Bs) andalso
                                (Bs =< al_cdr(al_car(Rs)))) of
                                true -> xa_air_ra_rngd_close_ins(al_cdr(A), Bs, Params, Nv, Nxt, Ctx, Rh, Rr);
                                false ->
                                    Ek = al_wrap((Nv + V)),
                                    xa_air_ra_rngd_close_ins(
                                        al_cdr(A),
                                        Bs,
                                        Params,
                                        Nv,
                                        Nxt,
                                        Ctx,
                                        case (al_at(Rh, Ek) < Bs) of
                                            true -> i64_vec_set(Rh, Ek, Bs);
                                            false -> Rh
                                        end,
                                        vec_set(Rr, V, xa_air_ra_rng_add(Bs, Bs, Rs))
                                    )
                            end
                    end
            end
    end.

%% Merges sorted live-in `a` and predecessor live-out `b` at block boundary `bs` (previous block ends at `hi = bs - 1`).
% local
% !unique: Rh: !i64-vec, Rr: !vec
% -spec xa_air_ra_rngd_boundary(any(), any(), integer(), integer(), any(), integer(), any(), any(), list(integer()), list()) -> any().
xa_air_ra_rngd_boundary(A, B, Bs, Hi, Params, Nv, Nxt, Ctx, Rh, Rr) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_air_ra_rngd_blks(Nxt, Nv, Ctx, xa_air_ra_rngd_open_vids(B, Hi, Nv, Rh), Rr);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_air_ra_rngd_close_ins(A, Bs, Params, Nv, Nxt, Ctx, Rh, Rr);
            false -> case (al_car(A) =:= al_car(B)) of
                true -> V = al_car(A),
                case ((not (Params =:= nil orelse Params =:= [])) andalso
                    al_truthy(xa_air_l_dual_has_ix_p(V, Params)) andalso
                    (al_at(Rh, V) < 0)) of
                    true ->
                        Rh1 = i64_vec_set(Rh, V, Hi),
                        Ek = al_wrap((Nv + V)),
                        xa_air_ra_rngd_boundary(
                            al_cdr(A),
                            al_cdr(B),
                            Bs,
                            Hi,
                            Params,
                            Nv,
                            Nxt,
                            Ctx,
                            case (al_at(Rh1, Ek) < Hi) of
                                true -> i64_vec_set(Rh1, Ek, Hi);
                                false -> Rh1
                            end,
                            Rr
                        );
                    false -> xa_air_ra_rngd_boundary(al_cdr(A), al_cdr(B), Bs, Hi, Params, Nv, Nxt, Ctx, Rh, Rr)
                end;
                false -> case (al_car(A) < al_car(B)) of
                    true -> V_1 = al_car(A),
                    case ((not (Params =:= nil orelse Params =:= [])) andalso
                        al_truthy(xa_air_l_dual_has_ix_p(V_1, Params))) of
                        true -> xa_air_ra_rngd_boundary(al_cdr(A), B, Bs, Hi, Params, Nv, Nxt, Ctx, Rh, Rr);
                        false ->
                            Oh = al_at(Rh, V_1),
                            case (Oh >= 0) of
                                true ->
                                    xa_air_ra_rngd_boundary(
                                        al_cdr(A),
                                        B,
                                        Bs,
                                        Hi,
                                        Params,
                                        Nv,
                                        Nxt,
                                        Ctx,
                                        i64_vec_set(Rh, V_1, -1),
                                        vec_set(Rr, V_1, xa_air_ra_rng_add(Bs, Oh, al_at(Rr, V_1)))
                                    );
                                false ->
                                    Rs = al_at(Rr, V_1),
                                    case ((is_list(Rs) andalso Rs =/= []) andalso
                                        (al_car(al_car(Rs)) =< Bs) andalso
                                        (Bs =< al_cdr(al_car(Rs)))) of
                                        true -> xa_air_ra_rngd_boundary(al_cdr(A), B, Bs, Hi, Params, Nv, Nxt, Ctx, Rh, Rr);
                                        false ->
                                            Ek_1 = al_wrap((Nv + V_1)),
                                            xa_air_ra_rngd_boundary(
                                                al_cdr(A),
                                                B,
                                                Bs,
                                                Hi,
                                                Params,
                                                Nv,
                                                Nxt,
                                                Ctx,
                                                case (al_at(Rh, Ek_1) < Bs) of
                                                    true -> i64_vec_set(Rh, Ek_1, Bs);
                                                    false -> Rh
                                                end,
                                                vec_set(Rr, V_1, xa_air_ra_rng_add(Bs, Bs, Rs))
                                            )
                                    end
                            end
                    end;
                    false -> V_2 = al_car(B),
                    case (al_at(Rh, V_2) >= 0) of
                        true -> xa_air_ra_rngd_boundary(A, al_cdr(B), Bs, Hi, Params, Nv, Nxt, Ctx, Rh, Rr);
                        false ->
                            Rh1_1 = i64_vec_set(Rh, V_2, Hi),
                            Ek_2 = al_wrap((Nv + V_2)),
                            xa_air_ra_rngd_boundary(
                                A,
                                al_cdr(B),
                                Bs,
                                Hi,
                                Params,
                                Nv,
                                Nxt,
                                Ctx,
                                case (al_at(Rh1_1, Ek_2) < Hi) of
                                    true -> i64_vec_set(Rh1_1, Ek_2, Hi);
                                    false -> Rh1_1
                                end,
                                Rr
                            )
                    end
                end
            end
        end
    end.

%% Dispatches to entry close-ins or inter-block boundary after closing block parameters.
% local
% !unique: Rh: !i64-vec, Rr: !vec
% -spec xa_air_ra_rngd_after_params(integer(), any(), any(), list(integer()), list()) -> any().
xa_air_ra_rngd_after_params(Nv, Bctx, Ctx, Rh, Rr) ->
    Bs = al_at(Bctx, 0),
    Params = al_at(Bctx, 1),
    Nxt = al_at(Bctx, 2),
    Ins = al_at(al_at(Ctx, 1), al_at(Bctx, 3)),
    case (Nxt =:= nil orelse Nxt =:= []) of
        true -> xa_air_ra_rngd_close_ins(Ins, Bs, Params, Nv, Nxt, Ctx, Rh, Rr);
        false ->
            xa_air_ra_rngd_boundary(
                Ins,
                al_at(al_at(Ctx, 2), al_car(Nxt)),
                Bs,
                al_wrap((Bs - 1)),
                Params,
                Nv,
                Nxt,
                Ctx,
                Rh,
                Rr
            )
    end.

%% Closes block parameters `ps` at `[bs, bs+1]` in `rh`/`rr` and continues to the block boundary.
% local
% !unique: Rh: !i64-vec, Rr: !vec
% -spec xa_air_ra_rngd_params(any(), integer(), integer(), any(), any(), list(integer()), list()) -> any().
xa_air_ra_rngd_params(Ps, Bs, Nv, Bctx, Ctx, Rh, Rr) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> xa_air_ra_rngd_after_params(Nv, Bctx, Ctx, Rh, Rr);
        false ->
            V = al_car(Ps),
            Oh = al_at(Rh, V),
            case (Oh >= 0) of
                true ->
                    xa_air_ra_rngd_params(
                        al_cdr(Ps),
                        Bs,
                        Nv,
                        Bctx,
                        Ctx,
                        i64_vec_set(Rh, V, -1),
                        vec_set(Rr, V, xa_air_ra_rng_add(Bs, Oh, al_at(Rr, V)))
                    );
                false ->
                    Rs = al_at(Rr, V),
                    Hi0 = al_wrap((Bs + 1)),
                    case ((is_list(Rs) andalso Rs =/= []) andalso
                        (al_car(al_car(Rs)) =< Bs) andalso
                        (Hi0 =< al_cdr(al_car(Rs)))) of
                        true -> xa_air_ra_rngd_params(al_cdr(Ps), Bs, Nv, Bctx, Ctx, Rh, Rr);
                        false ->
                            Ek = al_wrap((Nv + V)),
                            xa_air_ra_rngd_params(
                                al_cdr(Ps),
                                Bs,
                                Nv,
                                Bctx,
                                Ctx,
                                case (al_at(Rh, Ek) < Hi0) of
                                    true -> i64_vec_set(Rh, Ek, Hi0);
                                    false -> Rh
                                end,
                                vec_set(Rr, V, xa_air_ra_rng_add(Bs, Hi0, Rs))
                            )
                    end
            end
    end.

%% Walks one block's instructions backward, updating `rh` and `rr` directly in place (zero HAMT or local-map churn).
% local
% !unique: Rh: !i64-vec, Rr: !vec
% -spec xa_air_ra_rngd_insts(list(), integer(), any(), any(), integer(), integer(), any(), any(), list(integer()), list()) -> any().
xa_air_ra_rngd_insts(Minsts, I, Defs, Uses, Ipos, Nv, Bctx, Ctx, Rh, Rr) ->
    case (is_list(Defs) andalso Defs =/= []) of
        true -> D = al_car(Defs),
        Vid = al_at(D, 1),
        P = case (al_at(D, 2) =:= early) of
            true -> Ipos;
            false -> al_wrap((Ipos + 1))
        end,
        Oh = al_at(Rh, Vid),
        case (Oh >= 0) of
            true ->
                xa_air_ra_rngd_insts(
                    Minsts,
                    I,
                    al_cdr(Defs),
                    Uses,
                    Ipos,
                    Nv,
                    Bctx,
                    Ctx,
                    i64_vec_set(Rh, Vid, -1),
                    vec_set(Rr, Vid, xa_air_ra_rng_add(P, Oh, al_at(Rr, Vid)))
                );
            false ->
                Rs = al_at(Rr, Vid),
                case ((is_list(Rs) andalso Rs =/= []) andalso
                    (al_car(al_car(Rs)) =< P) andalso
                    (P =< al_cdr(al_car(Rs)))) of
                    true -> xa_air_ra_rngd_insts(Minsts, I, al_cdr(Defs), Uses, Ipos, Nv, Bctx, Ctx, Rh, Rr);
                    false ->
                        Ek = al_wrap((Nv + Vid)),
                        xa_air_ra_rngd_insts(
                            Minsts,
                            I,
                            al_cdr(Defs),
                            Uses,
                            Ipos,
                            Nv,
                            Bctx,
                            Ctx,
                            case (al_at(Rh, Ek) < P) of
                                true -> i64_vec_set(Rh, Ek, P);
                                false -> Rh
                            end,
                            vec_set(Rr, Vid, xa_air_ra_rng_add(P, P, Rs))
                        )
                end
        end;
        false -> case (is_list(Uses) andalso Uses =/= []) of
            true -> Vid_1 = al_at(al_car(Uses), 1),
            case (al_at(Rh, Vid_1) >= 0) of
                true -> xa_air_ra_rngd_insts(Minsts, I, nil, al_cdr(Uses), Ipos, Nv, Bctx, Ctx, Rh, Rr);
                false ->
                    Rh1 = i64_vec_set(Rh, Vid_1, Ipos),
                    Ek_1 = al_wrap((Nv + Vid_1)),
                    xa_air_ra_rngd_insts(
                        Minsts,
                        I,
                        nil,
                        al_cdr(Uses),
                        Ipos,
                        Nv,
                        Bctx,
                        Ctx,
                        case (al_at(Rh1, Ek_1) < Ipos) of
                            true -> i64_vec_set(Rh1, Ek_1, Ipos);
                            false -> Rh1
                        end,
                        Rr
                    )
            end;
            false -> case (I =< 0) of
                true -> Params = al_at(Bctx, 1),
                case (Params =:= nil orelse Params =:= []) of
                    true -> xa_air_ra_rngd_after_params(Nv, Bctx, Ctx, Rh, Rr);
                    false -> xa_air_ra_rngd_params(Params, al_at(Bctx, 0), Nv, Bctx, Ctx, Rh, Rr)
                end;
                false -> J = al_wrap((I - 1)),
                Mi = al_at(Minsts, J),
                xa_air_ra_rngd_insts(
                    Minsts,
                    J,
                    al_at(Mi, 2),
                    al_at(Mi, 1),
                    al_wrap((Ipos - 2)),
                    Nv,
                    Bctx,
                    Ctx,
                    Rh,
                    Rr
                )
            end
        end
    end.

%% Walks reversed block order `rord` threading in-place `rh` (`!i64-vec`) and `rr` (`!vec`); returns `(vec 'dense nv rh rr)`.
% local
% !unique: Rh: !i64-vec, Rr: !vec
% -spec xa_air_ra_rngd_blks(any(), integer(), any(), list(integer()), list()) -> any().
xa_air_ra_rngd_blks(Rord, Nv, Ctx, Rh, Rr) ->
    case (Rord =:= nil orelse Rord =:= []) of
        true -> al_vec([dense, Nv, Rh, Rr]);
        false ->
            Bid = al_car(Rord),
            Nxt = al_cdr(Rord),
            Bs = al_car(maps:get(Bid, al_at(Ctx, 3), nil)),
            Blk = al_at(al_at(Ctx, 0), Bid),
            Minsts = al_at(Blk, 4),
            N = al_len(Minsts),
            Params = al_at(Blk, 3),
            Bctx = al_vec([Bs, Params, Nxt, Bid]),
            case (N > 0) of
                true -> xa_air_ra_rngd_insts(
                    Minsts,
                    N,
                    nil,
                    nil,
                    al_wrap((Bs + al_wrap((2 * al_wrap((N + 1)))))),
                    Nv,
                    Bctx,
                    Ctx,
                    Rh,
                    Rr
                );
                false -> case (Params =:= nil orelse Params =:= []) of
                    true -> xa_air_ra_rngd_after_params(Nv, Bctx, Ctx, Rh, Rr);
                    false -> xa_air_ra_rngd_params(Params, Bs, Nv, Bctx, Ctx, Rh, Rr)
                end
            end
    end.

%% Dense live-range builder for functions with `nv <= 4000` dense vreg IDs: returns `((vec 'dense nv rh rr) . nil)`.
xa_air_ra_rngd_build(Rord, Blks, LiveIn, LiveOut, BlkSpans, Nv) ->
    B0 = al_car(Rord),
    Ctx = al_vec([Blks, LiveIn, LiveOut, BlkSpans]),
    Rh0 = xa_air_ra_rngd_open_vids(
        al_at(LiveOut, B0),
        al_wrap((al_cdr(maps:get(B0, BlkSpans, nil)) - 1)),
        Nv,
        al_vec(lists:duplicate(al_wrap((2 * Nv)), -1))
    ),
    [xa_air_ra_rngd_blks(Rord, Nv, Ctx, Rh0, al_apply(vec, xa_air_w13b_n_nils(Nv, nil)))].

%% Dense equivalent of `xa-air-ra-rng-join` reading directly from `(vec 'dense nv rh rr)` in O(1).
xa_air_ra_rng_join_dense(Dr, Vid) ->
    Nv = al_at(Dr, 1),
    Rh = al_at(Dr, 2),
    Em = al_at(Rh, al_wrap((Nv + Vid))),
    case (Em < 0) of
        true -> nil;
        false ->
            Oh = al_at(Rh, Vid),
            Rs = al_at(al_at(Dr, 3), Vid),
            al_cons(case (Oh >= 0) of
    true -> xa_air_ra_rng_add(0, Oh, Rs);
    false -> Rs
end, Em)
    end.

%% Union of two ascending range lists, merging overlapping or adjacent (hi + 1 >= lo) ranges.
xa_air_ra_rng_union(A, B, Acc) ->
    case ((A =:= nil orelse A =:= []) andalso (B =:= nil orelse B =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            TakeA = ((B =:= nil orelse B =:= []) orelse
                ((is_list(A) andalso A =/= []) andalso (al_car(al_car(A)) =< al_car(al_car(B))))),
            R = case al_truthy(TakeA) of
                true -> al_car(A);
                false -> al_car(B)
            end,
            xa_air_ra_rng_union(
                case al_truthy(TakeA) of
                    true -> al_cdr(A);
                    false -> A
                end,
                case al_truthy(TakeA) of
                    true -> B;
                    false -> al_cdr(B)
                end,
                case ((is_list(Acc) andalso Acc =/= []) andalso (al_wrap((al_cdr(al_car(Acc)) + 1)) >= al_car(R))) of
                    true -> al_cons(al_cons(al_car(al_car(Acc)), xa_air_ra_max2(al_cdr(al_car(Acc)), al_cdr(R))), al_cdr(Acc));
                    false -> al_cons(R, Acc)
                end
            )
    end.

%% The leading local segments of `vid` in `segs` as an ascending range list (in reverse in `acc` until done).
xa_air_ra_lseg_take(Segs, Vid, Acc) ->
    case ((is_list(Segs) andalso Segs =/= []) andalso (al_car(al_car(Segs)) =:= Vid)) of
        true -> xa_air_ra_lseg_take(al_cdr(Segs), Vid, al_cons(al_cdr(al_car(Segs)), Acc));
        false -> lists:reverse(Acc)
    end.

%% Largest end of the ranges `rs`, at least `m`.
xa_air_ra_ranges_max_hi(Rs, M) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> M;
        false -> xa_air_ra_ranges_max_hi(al_cdr(Rs), xa_air_ra_max2(M, al_cdr(al_car(Rs))))
    end.

%% Ranges and last position `(rs . emax)` of a vreg from its range map entry `rent` (or nil) and its block-local
%% segments `locs` (an ascending range list, or nil).
xa_air_ra_rng_join(Rent, Locs) ->
    case (Locs =:= nil orelse Locs =:= []) of
        true -> case (Rent =:= nil orelse Rent =:= []) of
            true -> nil;
            false -> al_cons(xa_air_ra_rng_final(Rent), al_at(Rent, 3))
        end;
        false -> case (Rent =:= nil orelse Rent =:= []) of
            true -> case al_null(al_cdr(Locs)) of
                true -> al_cons(Locs, al_cdr(al_car(Locs)));
                false ->
                    U = xa_air_ra_rng_union(Locs, nil, nil),
                    al_cons(U, xa_air_ra_ranges_max_hi(U, -1))
            end;
            false -> al_cons(xa_air_ra_rng_union(xa_air_ra_rng_final(Rent), Locs, nil), xa_air_ra_ranges_max_hi(Locs, al_at(Rent, 3)))
        end
    end.

%% Final ascending ranges of a range map entry (a still-open run closes at position 0).
xa_air_ra_rng_final(Ent) ->
    case al_truthy(al_at(Ent, 0)) of
        true -> xa_air_ra_rng_add(0, al_at(Ent, 1), al_at(Ent, 2));
        false -> al_at(Ent, 2)
    end.

%% True when some range of `rs` holds position `p` strictly inside it (the vreg is live across an instruction at `p`).
xa_air_ra_ranges_across_p(Rs, P) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Rs)) >= P) of
            true -> nil;
            false -> case (al_cdr(al_car(Rs)) > P) of
                true -> true;
                false -> xa_air_ra_ranges_across_p(al_cdr(Rs), P)
            end
        end
    end.

%% Initializes zero counts for both ends of every candidate copy in `ds` so `cc-count-list` uses one lookup per def.
xa_air_ra_cc_want(Ds, Cand, M) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> M;
        false ->
            xa_air_ra_cc_want(
                al_cdr(Ds),
                Cand,
                al_put(al_put(M, al_car(Ds), 0), maps:get(al_car(Ds), Cand, nil), 0)
            )
    end.

%% Definition counts of the tracked vregs (pre-seeded to 0 in `cnt`) among the defined vregs `dlist`.
xa_air_ra_cc_count_list(Dlist, Cnt) ->
    case (Dlist =:= nil orelse Dlist =:= []) of
        true -> Cnt;
        false ->
            V = al_car(Dlist),
            C = maps:get(V, Cnt, nil),
            xa_air_ra_cc_count_list(
                al_cdr(Dlist),
                case (C =:= nil orelse C =:= []) of
                    true -> Cnt;
                    false -> al_put(Cnt, V, al_wrap((C + 1)))
                end
            )
    end.

%% Definition count of tracked vreg `v` in `cnt`, a map or a dense i64-vec (-1 for an untracked id); nil if untracked.
xa_air_ra_cc_cnt(Cnt, V) ->
    case (is_tuple(Cnt) andalso element(1, Cnt) =:= al_vec) of
        true ->
            C = al_at(Cnt, V),
            case (C < 0) of
                true -> nil;
                false -> C
            end;
        false -> maps:get(V, Cnt, nil)
    end.

%% True when candidate `d` is a qualifying pure copy: it and its source are each defined exactly once.
xa_air_ra_cc_valid_p(D, Cand, Cnt) ->
    U = maps:get(D, Cand, nil),
    ((not (U =:= nil orelse U =:= [])) andalso
        (xa_air_ra_cc_cnt(Cnt, D) =:= 1) andalso
        (xa_air_ra_cc_cnt(Cnt, U) =:= 1)).

%% Class root of qualifying copy `v`: follows copy sources while they qualify, at most `k` hops (the checker's
%% xa-air-ra-chk-cc-follow bound); nil when the chain is longer, which leaves the copy a class of its own.
xa_air_ra_cc_follow(V, Cand, Cnt, K) ->
    case (not al_truthy(xa_air_ra_cc_valid_p(V, Cand, Cnt))) of
        true -> V;
        false -> case (K =< 0) of
            true -> nil;
            false -> xa_air_ra_cc_follow(maps:get(V, Cand, nil), Cand, Cnt, al_wrap((K - 1)))
        end
    end.

%% Prepends root events `(d . root)` for the qualifying copies among `ds` (copies whose root lies more than 64 hops away
%% get none).
xa_air_ra_cc_roots_loop(Ds, Cand, Cnt, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Acc;
        false -> case al_truthy(xa_air_ra_cc_valid_p(al_car(Ds), Cand, Cnt)) of
            true -> R = xa_air_ra_cc_follow(al_car(Ds), Cand, Cnt, 64),
            xa_air_ra_cc_roots_loop(
                al_cdr(Ds),
                Cand,
                Cnt,
                case (R =:= nil orelse R =:= []) of
                    true -> Acc;
                    false -> al_cons(al_cons(al_car(Ds), R), Acc)
                end
            );
            false -> xa_air_ra_cc_roots_loop(al_cdr(Ds), Cand, Cnt, Acc)
        end
    end.

%% True when every candidate copy def of `ds` and its source (`cand`) is a fixnum vreg id in `0..n-1`, so the
%% definition counts fit a dense vector.
xa_air_ra_ccd_ok_p(Ds, Cand, N) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> true;
        false ->
            D = al_car(Ds),
            U = maps:get(al_car(Ds), Cand, nil),
            case (is_number(D) andalso
                (D >= 0) andalso
                (D < N) andalso
                is_number(U) andalso
                (U >= 0) andalso
                (U < N)) of
                true -> xa_air_ra_ccd_ok_p(al_cdr(Ds), Cand, N);
                false -> nil
            end
    end.

%% Dense xa-air-ra-cc-want: seeds the counts of both ends of every candidate copy of `ds` to 0 (untracked ids hold -1).
% local
% !unique: Cnt: !i64-vec, -> !i64-vec
% -spec xa_air_ra_ccd_want(any(), any(), list(integer())) -> list(integer()).
xa_air_ra_ccd_want(Ds, Cand, Cnt) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Cnt;
        false ->
            xa_air_ra_ccd_want(
                al_cdr(Ds),
                Cand,
                i64_vec_set(i64_vec_set(Cnt, al_car(Ds), 0), maps:get(al_car(Ds), Cand, nil), 0)
            )
    end.

%% Dense xa-air-ra-cc-count-list: counts the definitions in `dlist` of the tracked vreg ids below `n`, in place.
% local
% !unique: Cnt: !i64-vec, -> !i64-vec
% -spec xa_air_ra_ccd_count(any(), any(), list(integer())) -> list(integer()).
xa_air_ra_ccd_count(Dlist, N, Cnt) ->
    case (Dlist =:= nil orelse Dlist =:= []) of
        true -> Cnt;
        false ->
            V = al_car(Dlist),
            case (is_number(V) andalso (V >= 0) andalso (V < N) andalso (al_at(Cnt, V) >= 0)) of
                true -> xa_air_ra_ccd_count(al_cdr(Dlist), N, i64_vec_set(Cnt, V, al_wrap((al_at(Cnt, V) + 1))));
                false -> xa_air_ra_ccd_count(al_cdr(Dlist), N, Cnt)
            end
    end.

%% Materializes only the single-definition copy links. Subsequent walks need no map lookups or count checks.
% local
% !unique: Links: !i64-vec, -> !i64-vec
% -spec xa_air_ra_ccd_links(any(), any(), list(integer()), list(integer())) -> list(integer()).
xa_air_ra_ccd_links(Ds, Cand, Cnt, Links) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Links;
        false ->
            D = al_car(Ds),
            U = maps:get(D, Cand, nil),
            xa_air_ra_ccd_links(
                al_cdr(Ds),
                Cand,
                Cnt,
                case ((al_at(Cnt, D) =:= 1) andalso (al_at(Cnt, U) =:= 1)) of
                    true -> i64_vec_set(Links, D, U);
                    false -> Links
                end
            )
    end.

%% Same 64-hop cutoff as the checker, including cycles and exactly-64-hop paths to a terminal root.
% local
% -spec xa_air_ra_ccd_follow(integer(), list(integer()), integer()) -> integer().
xa_air_ra_ccd_follow(V, Links, K) ->
    U = al_at(Links, V),
    case (U < 0) of
        true -> V;
        false -> case (K =< 0) of
            true -> -1;
            false -> xa_air_ra_ccd_follow(U, Links, al_wrap((K - 1)))
        end
    end.

%% Looks up qualifying copy roots in the dense link table; emits events in the same order as the sparse walk.
% local
% -spec xa_air_ra_ccd_roots(any(), list(integer()), any()) -> any().
xa_air_ra_ccd_roots(Ds, Links, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Acc;
        false ->
            D = al_car(Ds),
            U = al_at(Links, D),
            R = case (U < 0) of
                true -> -1;
                false -> xa_air_ra_ccd_follow(U, Links, 63)
            end,
            xa_air_ra_ccd_roots(
                al_cdr(Ds),
                Links,
                case (R < 0) of
                    true -> Acc;
                    false -> al_cons(al_cons(D, R), Acc)
                end
            )
    end.

%% Unsorted dense copy-class root events of the candidate copies `ds` (sources in `cand`, defined vregs `defs`, ids
%% below `n`); the entry point the dense-vs-sparse parity self-test uses to reach the private dense walkers.
xa_air_ra_ccd_dense_roots(Cand, Ds, Defs, N) ->
    Cnt = xa_air_ra_ccd_count(Defs, N, xa_air_ra_ccd_want(Ds, Cand, al_vec(lists:duplicate(N, -1)))),
    xa_air_ra_ccd_roots(Ds, xa_air_ra_ccd_links(Ds, Cand, Cnt, al_vec(lists:duplicate(N, -1))), nil).

%% Copy-class roots as vid-sorted `(vid . root)` events from the candidate copies `cand` (`d -> u`: a copy op with one
%% def and one use, collected by the interval walk with their defs in `cand-l`). Use dense tables only for in-range IDs
%% and sufficiently many candidates to amortize initialization; preserve the sparse walk for all other cases.
xa_air_ra_cc_roots(Cand, CandL, Dlist, N) ->
    case (CandL =:= nil orelse CandL =:= []) of
        true -> nil;
        false ->
            xa_air_ra_sort_car(
                case ((N =< 4000) andalso al_truthy(xa_air_ra_ccd_ok_p(CandL, Cand, N))) of
                    true ->
                        Cnt = xa_air_ra_ccd_count(Dlist, N, xa_air_ra_ccd_want(CandL, Cand, al_vec(lists:duplicate(N, -1)))),
                        case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(CandL))))) of
                            true ->
                                xa_air_ra_ccd_roots(
                                    CandL,
                                    xa_air_ra_ccd_links(CandL, Cand, Cnt, al_vec(lists:duplicate(N, -1))),
                                    nil
                                );
                            false -> xa_air_ra_cc_roots_loop(CandL, Cand, Cnt, nil)
                        end;
                    false ->
                        xa_air_ra_cc_roots_loop(
                            CandL,
                            Cand,
                            xa_air_ra_cc_count_list(Dlist, xa_air_ra_cc_want(CandL, Cand, #{})),
                            nil
                        )
                end
            )
    end.

%% Next sparse-table level from `v`: `w[i] = v[i] | v[i + half]` for i in [0, n - half).
xa_air_ra_st_level(V, Half, I, N, Acc) ->
    case (al_wrap((I + Half)) >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_air_ra_st_level(
                V,
                Half,
                al_wrap((I + 1)),
                N,
                al_cons((al_at(V, I) bor al_at(V, al_wrap((I + Half)))), Acc)
            )
    end.

%% Remaining levels from `prev` (level j-1, `half` = 2^(j-1)) while the next one is non-empty.
xa_air_ra_st_build_loop(Prev, Half, Acc) ->
    case (Half >= al_len(Prev)) of
        true -> lists:reverse(Acc);
        false ->
            W = xa_air_ra_st_level(Prev, Half, 0, al_len(Prev), nil),
            xa_air_ra_st_build_loop(W, al_wrap((Half * 2)), al_cons(W, Acc))
    end.

%% Range-OR sparse table of fixnum vector `v`: a vector of levels, level j holding the OR of each window of 2^j elements.
xa_air_ra_st_build(V) ->
    xa_air_list_to_vec(xa_air_ra_st_build_loop(V, 1, [V])).

%% floor(log2 n) for n >= 1.
xa_air_ra_ilog2(N, Acc) ->
    case (N =< 1) of
        true -> Acc;
        false -> xa_air_ra_ilog2((N bsr 1), al_wrap((Acc + 1)))
    end.

%% OR of the table's base elements [lo, hi) (lo < hi) from two overlapping power-of-two windows,
%% fast-pathing lengths 1 and 2 without computing ilog2.
xa_air_ra_st_query(St, Lo, Hi) ->
    D = al_wrap((Hi - Lo)),
    case (D =:= 1) of
        true -> al_at(al_at(St, 0), Lo);
        false -> case (D =:= 2) of
            true -> Lv0 = al_at(St, 0),
            (al_at(Lv0, Lo) bor al_at(Lv0, al_wrap((Lo + 1))));
            false -> J = xa_air_ra_ilog2(D, 0),
            Lv = al_at(St, J),
            (al_at(Lv, Lo) bor al_at(Lv, al_wrap((Hi - al_wrap((1 bsl (J band 63)))))))
        end
    end.

%% Packs kind bits (low 4 bits) and clobber register mask (bits 4..) per interesting position into one 61-bit fixnum.
xa_air_ra_xq_packed_vals(Ipv, Kv, K, N, CspV, PosMask, Caller, Acc) ->
    case (K >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            P = al_at(Ipv, K),
            M0 = case al_truthy(xa_air_ra_vec_has_p(CspV, P)) of
                true -> Caller;
                false -> 0
            end,
            Pm = case (PosMask =:= nil orelse PosMask =:= []) of
                true -> nil;
                false -> maps:get(P, PosMask, nil)
            end,
            Mk = case (Pm =:= nil orelse Pm =:= []) of
                true -> M0;
                false -> (M0 bor Pm)
            end,
            xa_air_ra_xq_packed_vals(
                Ipv,
                Kv,
                al_wrap((K + 1)),
                N,
                CspV,
                PosMask,
                Caller,
                al_cons((al_wrap((Mk bsl 4)) bor al_at(Kv, K)), Acc)
            )
    end.

%% Clobber masks of the interesting positions `ipv[k..n)`: every caller-saved register at a call or default safepoint
%% (`csp-v`), plus the registers explicitly clobbered there (`pos-mask`, nil when none).
xa_air_ra_xq_pos_masks(Ipv, K, N, CspV, PosMask, Caller, Acc) ->
    case (K >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            P = al_at(Ipv, K),
            M0 = case al_truthy(xa_air_ra_vec_has_p(CspV, P)) of
                true -> Caller;
                false -> 0
            end,
            Pm = case (PosMask =:= nil orelse PosMask =:= []) of
                true -> nil;
                false -> maps:get(P, PosMask, nil)
            end,
            xa_air_ra_xq_pos_masks(
                Ipv,
                al_wrap((K + 1)),
                N,
                CspV,
                PosMask,
                Caller,
                al_cons(case (Pm =:= nil orelse Pm =:= []) of
                    true -> M0;
                    false -> (M0 bor Pm)
                end, Acc)
            )
    end.

%% Fills the next-position table in place for positions `p..maxp`: `nv[p]` is the index of the first interesting
%% position of `ipv` above `p`.
% local
% !unique: Nv: !i64-vec, -> !i64-vec
% -spec xa_air_ra_xq_next_fill(list(integer()), any(), any(), any(), any(), any()) -> list(integer()).
xa_air_ra_xq_next_fill(Nv, Ipv, N, K, P, Maxp) ->
    case (P > Maxp) of
        true -> Nv;
        false -> case ((K < N) andalso (al_at(Ipv, K) =< P)) of
            true -> xa_air_ra_xq_next_fill(Nv, Ipv, N, al_wrap((K + 1)), P, Maxp);
            false -> xa_air_ra_xq_next_fill(i64_vec_set(Nv, P, K), Ipv, N, K, al_wrap((P + 1)), Maxp)
        end
    end.

%% Compact crossing context `(vec ipv n table-a table-b nil next-v)`, `next-v` an i64-vec: when the target has <= 56
%% numbered registers (both x86-64 and AArch64), packs `(mask << 4) | kind` into one sparse table (`table-b = nil`) to
%% halve build/query work.
xa_air_ra_xq_context(Xpc, ClobMap, Target, Maxp) ->
    Ipv = al_at(Xpc, 0),
    Kv = al_at(Xpc, 1),
    N = al_len(Ipv),
    ExpM = al_at(ClobMap, 2),
    PosMask = case (al_len(ExpM) =:= 0) of
        true -> nil;
        false -> xa_air_ra_lx_pos_masks(maps:keys(ExpM), ExpM, xa_air_ra_tgt_reg_idx_map(Target), #{})
    end,
    CspV = al_at(ClobMap, 1),
    Caller = xa_air_ra_tgt_caller_mask(Target),
    NextV = xa_air_ra_xq_next_fill(
        al_vec(lists:duplicate(case (Maxp < 0) of
            true -> 0;
            false -> al_wrap((Maxp + 1))
        end, 0)),
        Ipv,
        N,
        0,
        0,
        Maxp
    ),
    case (al_len(xa_air_ra_tgt_reg_names(Target)) =< 56) of
        true ->
            al_vec([
                Ipv,
                N,
                xa_air_ra_st_build(xa_air_ra_xq_packed_vals(Ipv, Kv, 0, N, CspV, PosMask, Caller, nil)),
                nil,
                nil,
                NextV
            ]);
        false ->
            al_vec([
                Ipv,
                N,
                xa_air_ra_st_build(Kv),
                xa_air_ra_st_build(xa_air_ra_xq_pos_masks(Ipv, 0, N, CspV, PosMask, Caller, nil)),
                nil,
                NextV
            ])
    end.

%% Queries the packed `(mask << 4) | kind` sparse table over ascending live ranges, accumulating OR in `acc`.
xa_air_ra_xq_ranges_packed(Rs, Nv, Pt, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true ->
            case (Acc =:= 0) of
                true -> nil;
                false -> al_cons((Acc band 15), (Acc bsr 4))
            end;
        false ->
            R0 = al_car(Rs),
            Lo = al_car(R0),
            Hi = al_cdr(R0),
            case (al_wrap((Hi - Lo)) < 2) of
                true -> xa_air_ra_xq_ranges_packed(al_cdr(Rs), Nv, Pt, Acc);
                false ->
                    K0 = al_at(Nv, Lo),
                    K1 = al_at(Nv, al_wrap((Hi - 1))),
                    xa_air_ra_xq_ranges_packed(
                        al_cdr(Rs),
                        Nv,
                        Pt,
                        case (K0 < K1) of
                            true -> (Acc bor xa_air_ra_st_query(Pt, K0, K1));
                            false -> Acc
                        end
                    )
            end
    end.

%% Queries the kinds and clobber mask strictly inside the live ranges; returns `(bits . mask)` or nil.
%% When `mt` is nil, `kt` is a single packed `(mask << 4) | kind` sparse table.
xa_air_ra_xq_ranges(Rs, Nv, Kt, Mt, Bits, Mask) ->
    case (Mt =:= nil orelse Mt =:= []) of
        true -> case ((is_list(Rs) andalso Rs =/= []) andalso al_null(al_cdr(Rs))) of
            true ->
                R0 = al_car(Rs),
                Lo = al_car(R0),
                Hi = al_cdr(R0),
                case (al_wrap((Hi - Lo)) < 2) of
                    true -> nil;
                    false ->
                        K0 = al_at(Nv, Lo),
                        K1 = al_at(Nv, al_wrap((Hi - 1))),
                        case (K0 < K1) of
                            true ->
                                Pv = xa_air_ra_st_query(Kt, K0, K1),
                                case (Pv =:= 0) of
                                    true -> nil;
                                    false -> al_cons((Pv band 15), (Pv bsr 4))
                                end;
                            false -> nil
                        end
                end;
            false -> xa_air_ra_xq_ranges_packed(Rs, Nv, Kt, 0)
        end;
        false -> case (Rs =:= nil orelse Rs =:= []) of
            true -> case (Bits =:= 0) of
                true -> nil;
                false -> al_cons(Bits, Mask)
            end;
            false -> Lo_1 = al_car(al_car(Rs)),
            Hi_1 = al_cdr(al_car(Rs)),
            case (al_wrap((Hi_1 - Lo_1)) < 2) of
                true -> xa_air_ra_xq_ranges(al_cdr(Rs), Nv, Kt, Mt, Bits, Mask);
                false ->
                    K0_1 = al_at(Nv, Lo_1),
                    K1_1 = al_at(Nv, al_wrap((Hi_1 - 1))),
                    case (K0_1 < K1_1) of
                        true ->
                            xa_air_ra_xq_ranges(
                                al_cdr(Rs),
                                Nv,
                                Kt,
                                Mt,
                                (Bits bor xa_air_ra_st_query(Kt, K0_1, K1_1)),
                                (Mask bor xa_air_ra_st_query(Mt, K0_1, K1_1))
                            );
                        false -> xa_air_ra_xq_ranges(al_cdr(Rs), Nv, Kt, Mt, Bits, Mask)
                    end
            end
        end
    end.

%% Cold-safepoint positions of the sorted vector `cv` strictly inside the ascending ranges `rs`, ascending.
xa_air_ra_xq_csps(Rs, Cv, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_ra_xq_csps(
                al_cdr(Rs),
                Cv,
                xa_air_ra_xq_csps_scan(
                    Cv,
                    xa_air_ra_vec_first_gt(Cv, al_car(al_car(Rs)), 0, al_len(Cv)),
                    al_cdr(al_car(Rs)),
                    Acc
                )
            )
    end.

%% Prepends the positions `cv[k..]` below `hi`.
xa_air_ra_xq_csps_scan(Cv, K, Hi, Acc) ->
    case ((K >= al_len(Cv)) orelse (al_at(Cv, K) >= Hi)) of
        true -> Acc;
        false -> xa_air_ra_xq_csps_scan(Cv, al_wrap((K + 1)), Hi, al_cons(al_at(Cv, K), Acc))
    end.

%% True when the interval is live across some call, safepoint or clobbering instruction (compact, list or span form).
xa_air_ra_iv_crosses_any_p(Iv) ->
    (not al_null(xa_air_ra_iv_xp(Iv))).

%% Folds vid-sorted hint events into a map `vid -> hint` (`kind`: 'first, 'tied, 'uniq or 'segs; the fallback for vregs
%% whose ids are not their indices).
xa_air_ra_ev_to_map(Evs, Kind, M) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> M;
        false ->
            Vid = al_car(al_car(Evs)),
            V = case (Kind =:= tied) of
                true -> xa_air_ra_ev_tied(Evs, Vid, nil);
                false -> case (Kind =:= uniq) of
                    true -> xa_air_ra_ev_uniq(Evs, Vid, nil);
                    false -> case (Kind =:= segs) of
                        true -> xa_air_ra_lseg_take(Evs, Vid, nil);
                        false -> xa_air_ra_ev_first(Evs, Vid)
                    end
                end
            end,
            xa_air_ra_ev_to_map(
                xa_air_ra_ev_drop_eq(Evs, Vid),
                Kind,
                case (V =:= nil orelse V =:= []) of
                    true -> M;
                    false -> al_put(M, Vid, V)
                end
            )
    end.

%% Materializes the final list of interval records with hole-aware safepoint/call crossing flags and crossed positions
%% (compact form with a clobber mask when `xq-mode` is set: `xq` the compact context, or nil without interesting
%% positions; such records also carry the secondary tie in slot 17). The fixed/tied/edge-copy/copy-root/secondary-tie
%% hints `fe te ie oe ce t2e` and the local range segments `le` are vid-sorted event lists zipped in vreg order while
%% `zip-p` (returning 'restart at the first vreg whose id is not its index), else maps of the folded hints.
% local
% -spec xa_air_ra_iv_build_list_loop(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_ra_iv_build_list_loop(Vregs, I, N, Spans, ArenaM, MustSpillM, Xpc, Rng, HasArena, HasMs, XqMode, Xq, ZipP, Fe, Te, Ie, Oe, Ce, Le, T2e, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Vr = al_at(Vregs, I),
            Vid = al_at(Vr, 0),
            Rep = al_at(Vr, 2),
            LP = case al_truthy(ZipP) of
                true ->
                    ((is_list(Le) andalso Le =/= []) andalso (al_car(al_car(Le)) =:= Vid));
                false -> nil
            end,
            Locs = case al_truthy(LP) of
                true -> xa_air_ra_lseg_take(Le, Vid, nil);
                false -> case al_truthy(ZipP) of
                    true -> nil;
                    false -> maps:get(Vid, Le, nil)
                end
            end,
            Rj = case (Rng =:= nil orelse Rng =:= []) of
                true -> nil;
                false -> case (is_tuple(Rng) andalso element(1, Rng) =:= al_vec) of
                    true -> xa_air_ra_rng_join_dense(Rng, Vid);
                    false -> xa_air_ra_rng_join(maps:get(Vid, Rng, nil), Locs)
                end
            end,
            Rr = case (Rj =:= nil orelse Rj =:= []) of
                true -> nil;
                false -> al_car(Rj)
            end,
            Sph = case (Rng =:= nil orelse Rng =:= []) of
                true -> maps:get(Vid, Spans, nil);
                false -> nil
            end,
            S = case (is_list(Rr) andalso Rr =/= []) of
                true -> al_car(al_car(Rr));
                false -> case (Sph =:= nil orelse Sph =:= []) of
                    true -> -1;
                    false -> al_car(Sph)
                end
            end,
            E = case (is_list(Rr) andalso Rr =/= []) of
                true -> al_cdr(Rj);
                false -> case (Sph =:= nil orelse Sph =:= []) of
                    true -> -1;
                    false -> al_cdr(Sph)
                end
            end,
            Rs = case (is_list(Rr) andalso Rr =/= []) of
                true -> Rr;
                false -> case (S < 0) of
                    true -> nil;
                    false -> [al_cons(S, E)]
                end
            end,
            Xr = case al_truthy(XqMode) of
                true -> case ((Xq =:= nil orelse Xq =:= []) orelse (S < 0)) of
                    true -> nil;
                    false -> xa_air_ra_xq_ranges(Rs, al_at(Xq, 5), al_at(Xq, 2), al_at(Xq, 3), 0, 0)
                end;
                false -> case ((Xpc =:= nil orelse Xpc =:= []) orelse (S < 0)) of
                    true -> [0];
                    false -> Ipv = al_at(Xpc, 0),
                    xa_air_ra_xp_ranges(Rs, Ipv, al_at(Xpc, 1), al_len(Ipv), 0, nil)
                end
            end,
            Kbits = case (Xr =:= nil orelse Xr =:= []) of
                true -> 0;
                false -> al_car(Xr)
            end,
            CrossSp = (not ((Kbits band 1) =:= 0)),
            CrossCall = ((not ((Kbits band 2) =:= 0)) orelse
                ((not ((Kbits band 4) =:= 0)) andalso (xa_air_ra_rep_kind(Rep) =:= simd))),
            Xp = case al_truthy(XqMode) of
                true ->
                    case (Xr =:= nil orelse Xr =:= []) of
                        true -> nil;
                        false -> case ((Kbits band 4) =:= 0) of
                            true -> crossed;
                            false -> csp
                        end
                    end;
                false -> al_cdr(Xr)
            end,
            FP = case al_truthy(ZipP) of
                true ->
                    ((is_list(Fe) andalso Fe =/= []) andalso (al_car(al_car(Fe)) =:= Vid));
                false -> nil
            end,
            TP = case al_truthy(ZipP) of
                true ->
                    ((is_list(Te) andalso Te =/= []) andalso (al_car(al_car(Te)) =:= Vid));
                false -> nil
            end,
            IP = case al_truthy(ZipP) of
                true ->
                    ((is_list(Ie) andalso Ie =/= []) andalso (al_car(al_car(Ie)) =:= Vid));
                false -> nil
            end,
            OP = case al_truthy(ZipP) of
                true ->
                    ((is_list(Oe) andalso Oe =/= []) andalso (al_car(al_car(Oe)) =:= Vid));
                false -> nil
            end,
            CP = case al_truthy(ZipP) of
                true ->
                    ((is_list(Ce) andalso Ce =/= []) andalso (al_car(al_car(Ce)) =:= Vid));
                false -> nil
            end,
            Fh = case al_truthy(FP) of
                true -> al_cdr(al_car(Fe));
                false -> case al_truthy(ZipP) of
                    true -> nil;
                    false -> maps:get(Vid, Fe, nil)
                end
            end,
            Th = case al_truthy(TP) of
                true -> xa_air_ra_ev_tied(Te, Vid, nil);
                false -> case al_truthy(ZipP) of
                    true -> nil;
                    false -> maps:get(Vid, Te, nil)
                end
            end,
            Ah = case al_truthy(HasArena) of
                true -> maps:get(Vid, ArenaM, nil);
                false -> nil
            end,
            Msh = case al_truthy(HasMs) of
                true -> maps:is_key(Vid, MustSpillM);
                false -> nil
            end,
            Ein = case al_truthy(IP) of
                true -> xa_air_ra_ev_uniq(Ie, Vid, nil);
                false -> case al_truthy(ZipP) of
                    true -> nil;
                    false -> maps:get(Vid, Ie, nil)
                end
            end,
            Eout = case al_truthy(OP) of
                true -> xa_air_ra_ev_uniq(Oe, Vid, nil);
                false -> case al_truthy(ZipP) of
                    true -> nil;
                    false -> maps:get(Vid, Oe, nil)
                end
            end,
            Cr = case al_truthy(CP) of
                true -> al_cdr(al_car(Ce));
                false -> case al_truthy(ZipP) of
                    true -> nil;
                    false -> maps:get(Vid, Ce, nil)
                end
            end,
            T2P = case al_truthy(ZipP) of
                true ->
                    ((is_list(T2e) andalso T2e =/= []) andalso (al_car(al_car(T2e)) =:= Vid));
                false -> nil
            end,
            T2 = case al_truthy(T2P) of
                true -> al_cdr(al_car(T2e));
                false -> case al_truthy(ZipP) of
                    true -> nil;
                    false -> maps:get(Vid, T2e, nil)
                end
            end,
            case (al_truthy(ZipP) andalso (not (Vid =:= I))) of
                true -> restart;
                false ->
                    xa_air_ra_iv_build_list_loop(
                        Vregs,
                        al_wrap((I + 1)),
                        N,
                        Spans,
                        ArenaM,
                        MustSpillM,
                        Xpc,
                        Rng,
                        HasArena,
                        HasMs,
                        XqMode,
                        Xq,
                        ZipP,
                        case al_truthy(FP) of
                            true -> xa_air_ra_ev_drop_eq(al_cdr(Fe), Vid);
                            false -> Fe
                        end,
                        case al_truthy(TP) of
                            true -> xa_air_ra_ev_drop_eq(al_cdr(Te), Vid);
                            false -> Te
                        end,
                        case al_truthy(IP) of
                            true -> xa_air_ra_ev_drop_eq(al_cdr(Ie), Vid);
                            false -> Ie
                        end,
                        case al_truthy(OP) of
                            true -> xa_air_ra_ev_drop_eq(al_cdr(Oe), Vid);
                            false -> Oe
                        end,
                        case al_truthy(CP) of
                            true -> xa_air_ra_ev_drop_eq(al_cdr(Ce), Vid);
                            false -> Ce
                        end,
                        case al_truthy(LP) of
                            true -> xa_air_ra_ev_drop_eq(al_cdr(Le), Vid);
                            false -> Le
                        end,
                        case al_truthy(T2P) of
                            true -> xa_air_ra_ev_drop_eq(al_cdr(T2e), Vid);
                            false -> T2e
                        end,
                        al_cons(case al_truthy(XqMode) of
                            true ->
                                al_vec([
                                    Vid,
                                    Rep,
                                    S,
                                    E,
                                    CrossSp,
                                    CrossCall,
                                    Fh,
                                    Th,
                                    Ah,
                                    Msh,
                                    nil,
                                    Xp,
                                    Ein,
                                    Eout,
                                    Rs,
                                    Cr,
                                    case (Xr =:= nil orelse Xr =:= []) of
                                        true -> 0;
                                        false -> al_cdr(Xr)
                                    end,
                                    T2
                                ]);
                            false -> al_vec([Vid, Rep, S, E, CrossSp, CrossCall, Fh, Th, Ah, Msh, nil, Xp, Ein, Eout, Rs, Cr])
                        end, Acc)
                    )
            end
    end.

%% Builds full `ra-ivinfo` (intervals, flag ranges, safepoints, calls, clobbers, arena exits), with a fast single-block bypass.
xa_air_ra_build_intervals_core(Mfn, Order, LiveIn, LiveOut, SingleBlkP) ->
    xa_air_ra_build_intervals_tgt(Mfn, Order, LiveIn, LiveOut, SingleBlkP, nil).

%% xa-air-ra-build-intervals-core for the allocator of `target` (nil: the checker's explicit records): the records get
%% the compact crossing form with clobber masks and the bundle carries the clobber structure (slot 12).
%% When `has-arena-p` is nil, skips the whole-function arena-CFG scan.
xa_air_ra_build_intervals_tgt_opt(Mfn, Order, LiveIn, LiveOut, SingleBlkP, Target, HasArenaP) ->
    Vregs = al_at(Mfn, 2),
    Nv = al_len(Vregs),
    Blks = al_at(Mfn, 3),
    Acfg = case (not al_truthy(HasArenaP)) of
        true -> al_cons(#{}, #{});
        false -> case al_truthy(SingleBlkP) of
            true -> Minsts0 = al_at(al_at(Blks, 0), 4),
            al_cons(al_cdr(xa_air_ra_assign_arena_ids_insts(Minsts0, 0, al_len(Minsts0), 0, 1, #{})), #{});
            false -> xa_air_ra_compute_arena_cfg(Blks, Order)
        end
    end,
    IdMap = al_car(Acfg),
    ArenaIn = al_cdr(Acfg),
    MustSpillM = case (al_truthy(SingleBlkP) orelse al_null(al_at(Mfn, 5))) of
        true -> #{};
        false -> xa_air_ra_compute_must_spill_loop(Blks, Order, LiveIn, #{})
    end,
    X64P = ((not (Target =:= nil orelse Target =:= [])) andalso (xa_air_ra_tgt_name(Target) =:= "x86-64")),
    Wres = xa_air_ra_iv_walk_blks(
        Order,
        Blks,
        LiveIn,
        LiveOut,
        IdMap,
        ArenaIn,
        0,
        SingleBlkP,
        #{},
        nil,
        nil,
        #{},
        #{},
        nil,
        nil,
        nil,
        nil,
        nil,
        nil,
        #{},
        nil,
        nil,
        nil,
        nil,
        X64P,
        nil
    ),
    ArenaM = al_at(Wres, 3),
    FrList = al_at(Wres, 4),
    SpList = al_at(Wres, 5),
    CallList = al_at(Wres, 6),
    ClobList = al_at(Wres, 7),
    AeList = al_at(Wres, 8),
    FclobList = al_at(Wres, 9),
    BlkSpans = al_at(Wres, 10),
    Rngs = case al_truthy(SingleBlkP) of
        true -> nil;
        false -> case ((not (Target =:= nil orelse Target =:= [])) andalso
            (Nv > 0) andalso
            (Nv =< 4000) andalso
            al_truthy(xa_air_ra_liv_vregs_lim_ok_p(Vregs, 0, Nv, Nv))) of
            true -> xa_air_ra_rngd_build(lists:reverse(Order), Blks, LiveIn, LiveOut, BlkSpans, Nv);
            false -> xa_air_ra_rng_build(lists:reverse(Order), Blks, LiveIn, LiveOut, BlkSpans)
        end
    end,
    Rng = case al_truthy(SingleBlkP) of
        true -> nil;
        false -> al_car(Rngs)
    end,
    Segs = case al_truthy(SingleBlkP) of
        true -> nil;
        false -> al_cdr(Rngs)
    end,
    Spans1 = case al_truthy(SingleBlkP) of
        true -> xa_air_ra_iv_rev_blks(lists:reverse(Order), Blks, LiveIn, LiveOut, BlkSpans, al_at(Wres, 0), #{});
        false -> nil
    end,
    CspList = al_at(Wres, 12),
    Xpc = xa_air_ra_xp_context(SpList, CallList, ClobList, CspList),
    ClobMap = case (Target =:= nil orelse Target =:= []) of
        true -> nil;
        false -> xa_air_ra_build_clob_map(Target, SpList, CallList, ClobList)
    end,
    Xq = case ((Target =:= nil orelse Target =:= []) orelse (Xpc =:= nil orelse Xpc =:= [])) of
        true -> nil;
        false -> xa_air_ra_xq_context(Xpc, ClobMap, Target, al_at(Wres, 16))
    end,
    Ecp = case al_truthy(SingleBlkP) of
        true -> [nil];
        false -> xa_air_ra_ec_partner_maps(Order, Blks, nil, nil)
    end,
    FixedEv = xa_air_ra_sort_car(lists:reverse(al_at(Wres, 1))),
    TiedEv = xa_air_ra_sort_car(lists:reverse(al_at(Wres, 2))),
    Tied2Ev = xa_air_ra_sort_car(lists:reverse(al_at(Wres, 17))),
    Croots = xa_air_ra_cc_roots(al_at(Wres, 11), al_at(Wres, 15), al_at(Wres, 14), Nv),
    HasArena = (al_len(ArenaM) > 0),
    HasMs = (al_len(MustSpillM) > 0),
    Ivs0 = xa_air_ra_iv_build_list_loop(
        Vregs,
        0,
        Nv,
        Spans1,
        ArenaM,
        MustSpillM,
        Xpc,
        Rng,
        HasArena,
        HasMs,
        (not (Target =:= nil orelse Target =:= [])),
        Xq,
        true,
        FixedEv,
        TiedEv,
        al_car(Ecp),
        al_cdr(Ecp),
        Croots,
        Segs,
        Tied2Ev,
        nil
    ),
    Ivs = case (Ivs0 =:= restart) of
        true ->
            xa_air_ra_iv_build_list_loop(
                Vregs,
                0,
                Nv,
                Spans1,
                ArenaM,
                MustSpillM,
                Xpc,
                Rng,
                HasArena,
                HasMs,
                (not (Target =:= nil orelse Target =:= [])),
                Xq,
                nil,
                xa_air_ra_ev_to_map(FixedEv, first, #{}),
                xa_air_ra_ev_to_map(TiedEv, tied, #{}),
                xa_air_ra_ev_to_map(al_car(Ecp), uniq, #{}),
                xa_air_ra_ev_to_map(al_cdr(Ecp), uniq, #{}),
                xa_air_ra_ev_to_map(Croots, first, #{}),
                xa_air_ra_ev_to_map(Segs, segs, #{}),
                xa_air_ra_ev_to_map(Tied2Ev, first, #{}),
                nil
            );
        false -> Ivs0
    end,
    al_vec([
        'ra-ivinfo',
        Ivs,
        FrList,
        SpList,
        CallList,
        ClobList,
        AeList,
        BlkSpans,
        MustSpillM,
        FclobList,
        CspList,
        al_at(Wres, 13),
        ClobMap
    ]).

%% Compatibility wrapper for `xa-air-ra-build-intervals-tgt-opt` with arena scanning enabled.
xa_air_ra_build_intervals_tgt(Mfn, Order, LiveIn, LiveOut, SingleBlkP, Target) ->
    xa_air_ra_build_intervals_tgt_opt(Mfn, Order, LiveIn, LiveOut, SingleBlkP, Target, true).

%% Multi-block interval-construction entry point wrapping `xa-air-ra-build-intervals-core`.
xa_air_ra_build_intervals(Mfn, Order, LiveIn, LiveOut) ->
    xa_air_ra_build_intervals_core(Mfn, Order, LiveIn, LiveOut, nil).

%% Active positions of ascending ranges `rs` within [from-s, lim], ignoring cold-tail positions past `lim` for hot values.
% local
% -spec xa_air_ra_ranges_len_lim(any(), integer(), integer(), integer()) -> integer().
xa_air_ra_ranges_len_lim(Rs, FromS, Lim, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Acc;
        false ->
            R = al_car(Rs),
            Lo0 = al_car(R),
            Hi0 = al_cdr(R),
            case (Lo0 > Lim) of
                true -> Acc;
                false -> case (Hi0 < FromS) of
                    true -> xa_air_ra_ranges_len_lim(al_cdr(Rs), FromS, Lim, Acc);
                    false -> Lo = case (Lo0 < FromS) of
                        true -> FromS;
                        false -> Lo0
                    end,
                    Hi = case (Hi0 > Lim) of
                        true -> Lim;
                        false -> Hi0
                    end,
                    xa_air_ra_ranges_len_lim(al_cdr(Rs), FromS, Lim, al_wrap((Acc + al_wrap((al_wrap((Hi - Lo)) + 1)))))
                end
            end
    end.

%% Hot active register-time of `rs` from `from-s` onward: clamps at `hot-end` for hot intervals, full length for cold ones.
% -spec xa_air_ra_ranges_len_hot(any(), integer(), integer()) -> integer().
xa_air_ra_ranges_len_hot(Rs, FromS, HotEnd) ->
    case ((HotEnd >= 0) andalso (FromS =< HotEnd)) of
        true -> xa_air_ra_ranges_len_lim(Rs, FromS, HotEnd, 0);
        false -> xa_air_ra_ranges_len_from(Rs, FromS, 0)
    end.

%% Collects all unexpired occupancy records in `occ` whose live ranges intersect `rs`.
% -spec xa_air_ra_lx_conflicts(any(), any(), integer(), any()) -> any().
xa_air_ra_lx_conflicts(Occ, Rs, S, Acc) ->
    case (Occ =:= nil orelse Occ =:= []) of
        true -> Acc;
        false -> case ((al_car(al_car(Occ)) >= S) andalso
            al_truthy(xa_air_ra_ranges_meet_p(al_car(al_cdr(al_car(Occ))), Rs))) of
            true -> xa_air_ra_lx_conflicts(al_cdr(Occ), Rs, S, al_cons(al_car(Occ), Acc));
            false -> xa_air_ra_lx_conflicts(al_cdr(Occ), Rs, S, Acc)
        end
    end.

%% Sums weight, hot active length from `s`, max span end, and `ptr`/safepoint-crossing flag across conflicts in `occ`.
% local
% -spec xa_air_ra_evict_many_loop(any(), any(), integer(), integer(), any(), integer(), integer(), integer(), any()) -> any().
xa_air_ra_evict_many_loop(Occ, Rs, S, HotEnd, WeightM, Wsum, Lsum, Mend, Keep) ->
    case (Occ =:= nil orelse Occ =:= []) of
        true -> al_vec([Wsum, Lsum, Mend, Keep]);
        false -> case ((al_car(al_car(Occ)) >= S) andalso
            al_truthy(xa_air_ra_ranges_meet_p(al_car(al_cdr(al_car(Occ))), Rs))) of
            true -> Ent = al_car(Occ),
            Other = al_cdr(al_cdr(Ent)),
            W = xa_air_ra_iv_weight(al_at(Other, 0), WeightM),
            Rl = xa_air_ra_ranges_len_hot(al_car(al_cdr(Ent)), S, HotEnd),
            K1 = case Keep of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case case (al_len(Other) > 4) of true -> al_at(Other, 4); false -> nil end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            ((al_at(Other, 1) =:= "ptr") orelse (not (xa_air_ra_rep_kind(al_at(Other, 1)) =:= 'raw-int')))
                    end
            end,
            xa_air_ra_evict_many_loop(
                al_cdr(Occ),
                Rs,
                S,
                HotEnd,
                WeightM,
                al_wrap((Wsum + W)),
                al_wrap((Lsum + Rl)),
                xa_air_ra_max2(Mend, al_car(Ent)),
                K1
            );
            false -> xa_air_ra_evict_many_loop(al_cdr(Occ), Rs, S, HotEnd, WeightM, Wsum, Lsum, Mend, Keep)
        end
    end.

%% Multi-occupant eviction score for `occ` (only called on `'many` conflicts); returns `(density . max-end)` or nil.
% -spec xa_air_ra_evict_many(any(), any(), integer(), integer(), integer(), integer(), any()) -> any().
xa_air_ra_evict_many(Occ, Rs, S, HotEnd, IvD, IvW, WeightM) ->
    Sm = xa_air_ra_evict_many_loop(Occ, Rs, S, HotEnd, WeightM, 0, 0, -1, nil),
    Ws = al_at(Sm, 0),
    Ow = xa_air_ra_density_len(Ws, al_at(Sm, 1)),
    case (((Ws < 100) andalso (IvW >= 100) andalso (not al_truthy(al_at(Sm, 3)))) orelse
        ((Ws < IvW) andalso (Ow < IvD))) of
        true -> al_cons(Ow, al_at(Sm, 2));
        false -> nil
    end.

%% Fallback step of `xa-air-ra-lx-find-evict` checking `'many` conflicts before advancing to `(cdr cands)`.
% local
xa_air_ra_lx_find_evict_rest(Ent, I, Cands, Active, Rs, S, Cm, HotEnd, IvLen, IvD, IvW, WeightM, Best, BestW, BestEnd) ->
    Sc = case (Ent =:= many) of
        true -> xa_air_ra_evict_many(al_at(Active, I), Rs, S, HotEnd, IvD, IvW, WeightM);
        false -> nil
    end,
    case ((not (Sc =:= nil orelse Sc =:= [])) andalso
        ((Best < 0) orelse
            (al_car(Sc) < BestW) orelse
            ((al_car(Sc) =:= BestW) andalso (al_cdr(Sc) > BestEnd)))) of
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
                al_car(Sc),
                al_cdr(Sc)
            );
        false ->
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
                Best,
                BestW,
                BestEnd
            )
    end.

%% Removes all conflicting occupancy records `confs` from `loc-map` and `occ` and prepends their intervals to `spills`.
xa_air_ra_lx_evict_drop(Confs, LocMap, Occ, Spills) ->
    case (Confs =:= nil orelse Confs =:= []) of
        true -> al_vec([LocMap, Occ, Spills]);
        false ->
            Ent = al_car(Confs),
            Other = al_cdr(al_cdr(Ent)),
            xa_air_ra_lx_evict_drop(
                al_cdr(Confs),
                maps:remove(al_at(Other, 0), LocMap),
                xa_air_ra_occ_drop(Occ, Ent, nil),
                al_cons(Other, Spills)
            )
    end.

%% Attempts to relocate an un-coalesced lone occupant of fixed register `fi` into a free caller-saved or already-used
%% register (zero new callee saves); returns `(list fi ent r)` or nil.
% -spec xa_air_ra_lx_reloc_fixed(integer(), any(), integer(), any(), any(), any(), integer()) -> any().
xa_air_ra_lx_reloc_fixed(Fi, Rs, S, Cx, Active, Pm, Used) ->
    Ent = xa_air_ra_lx_conflict(al_at(Active, Fi), Rs, S, nil),
    case (not (is_list(Ent) andalso Ent =/= [])) of
        true -> nil;
        false ->
            V = al_cdr(al_cdr(Ent)),
            case ((al_at(V, 2) =< 0) orelse
                (not al_null(al_at(V, 6))) orelse
                (not al_null(xa_air_ra_iv_ein(V))) orelse
                (not al_null(xa_air_ra_iv_eout(V))) orelse
                (not al_null(xa_air_ra_iv_croot(V)))) of
                true -> nil;
                false ->
                    Code = xa_air_ra_lx_cand_code(V, al_at(Cx, 3)),
                    case (Code =:= nil orelse Code =:= []) of
                        true -> nil;
                        false ->
                            Vc = al_at(al_at(Cx, 6), Code),
                            Vrs = al_car(al_cdr(Ent)),
                            Vcm = case ((Code =:= 1) andalso maps:is_key(xa_air_ra_iv_class(V), al_at(Cx, 13))) of
                                true -> (xa_air_ra_lx_clob_mask(V, Cx) bor al_at(al_at(Cx, 7), 0));
                                false -> xa_air_ra_lx_clob_mask(V, Cx)
                            end,
                            R = xa_air_ra_lx_reloc_pick(Vc, Fi, V, Vrs, Vcm, Active, Pm, (Used bor al_at(Cx, 10)), true),
                            case (R >= 0) of
                                true -> [Fi, Ent, R];
                                false -> nil
                            end
                    end
            end
    end.

%% Runs post-scan edge-copy recoalescing when eviction did not run, using only already-used registers.
xa_air_ra_lx_recoal_only(SortedIvs, Cx, St) ->
    N = al_len(al_at(Cx, 4)),
    Occ = xa_air_ra_lx_refill_occ(
        SortedIvs,
        al_at(St, 0),
        al_at(Cx, 5),
        xa_air_list_to_vec(xa_air_w13b_n_nils(N, nil))
    ),
    Lm1 = xa_air_ra_lx_recoal_loop(SortedIvs, Cx, al_at(St, 0), Occ, al_at(St, 4)),
    al_vec([Lm1, al_at(St, 1), al_at(St, 2), al_at(St, 3), al_at(St, 4), al_at(St, 5)]).

%% Prepends the intervals of untried refill pairs to the remaining-spill list `rem`.
xa_air_ra_lx_refill_rest(Pairs, Rem) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Rem;
        false -> xa_air_ra_lx_refill_rest(al_cdr(Pairs), al_cons(al_cdr(al_car(Pairs)), Rem))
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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

