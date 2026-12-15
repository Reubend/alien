% [Alien pure view (erlang) | 213 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_leaf_ub_step/2, xa_be_leaf_ub_try/2, xa_be_leaf_ub_try_each/4, xa_be_leaf_ub_try_each_capped/4, xa_be_leaf_ub_shared_cold/2, xa_be_leaf_ub_shared_cold_acc/4, xa_be_leaf_ub_blks_by_top/3, xa_be_leaf_ub_blks_by_top_acc/4, xa_be_leaf_ub_has_u64_big_p/1, xa_be_leaf_ub_has_u64_big_ks/2, xa_be_leaf_ub_defer_r8_u64_p/2, xa_be_leaf_ub_defer_is_p/3, xa_be_leaf_ub_bail_cands_tch/4, xa_be_leaf_ub_bail_cands_raw/4, xa_be_leaf_ub_bail_step/2, xa_be_leaf_ub_bail_fix/4, xa_be_leaf_ub_has_rtsym_p/3, xa_be_leaf_ub_is_rtsym_p/2, xa_be_leaf_ub_r3_cands/1, xa_be_leaf_ub_r3_cands_acc/4, xa_be_leaf_ub_r3w_cands/1, xa_be_leaf_ub_r3w_cands_acc/4, xa_be_leaf_ub_r5u_cands/3, xa_be_leaf_ub_r5u_is/2, xa_be_leaf_ub_has_bool_seed_p/1, xa_be_leaf_ub_has_bconst_ns/2, xa_be_leaf_ub_has_bconst_is/1, xa_be_leaf_ub_has_f64_box_p/1, xa_be_leaf_ub_has_fbox_ns/2, xa_be_leaf_ub_has_fbox_is/1, xa_be_leaf_ub_insts_where/5, xa_be_leaf_ub_iw/4, xa_be_leaf_ub_dead_params/3, xa_be_leaf_ub_dead_params_uc/4, xa_be_leaf_ub_dp/5, xa_be_leaf_ub_try_dps/3, xa_be_leaf_ub_dead_dsts/1, xa_be_leaf_ub_dd_blks/4, xa_be_leaf_ub_dd_is/3, xa_be_leaf_ub_dd_all_zero_p/2, xa_be_leaf_ub_dce/3, xa_be_leaf_ub_phase0/1, xa_be_leaf_ub_carriers/2, xa_be_leaf_ub_warm/1, xa_be_leaf_ub_keep_w2_map/1, xa_be_leaf_ub_kw2_blks/5, xa_be_leaf_ub_kw2_is/6, xa_be_leaf_ub_kw2_arm_ok_p/2, xa_be_leaf_ub_sp_blks/1, xa_be_leaf_ub_sp_loop/4, xa_be_leaf_ub_round/2, xa_be_leaf_ub_merge_cands/1, xa_be_leaf_ub_mc_loop/4, xa_be_leaf_ub_merge/3, xa_be_leaf_ub_count_bails/3, xa_be_leaf_ub_irred_count/1, xa_be_leaf_ub_ic_loop/5, xa_be_leaf_ub_rounds/4, xa_be_leaf_ub_finish/3, xa_be_leaf_ub_finish_loopraw/3, xa_be_leaf_ub_untag_idle_p/2, xa_be_leaf_ub_back_edge_p/1, xa_be_leaf_ub_pos_map/3, xa_be_leaf_ub_back_edge_ns/3, xa_be_leaf_ub_back_rs/3, xa_be_leaf_ub_finish_variants/4, xa_be_leaf_ub_cost/1, xa_be_leaf_ub_cost_ns/3, xa_be_leaf_ub_live_cost/1, xa_be_leaf_ub_live_cost_ns/3, xa_be_leaf_ub_live_insts/3, xa_be_leaf_ub_real_insts/2, xa_be_leaf_ub_cyclic_p/2, xa_be_leaf_ub_reach_p/4, xa_be_leaf_ub_succs/2, xa_be_leaf_ub_succ_names/2, xa_be_leaf_ub_finish_pick/4, xa_be_leaf_ub_r9g_bail_p/1, xa_be_leaf_ub_finish_better/4, xa_be_leaf_ub_finish_tail/2, xa_be_leaf_ub_finish_ok_p/2, xa_be_leaf_ub_untag/3, xa_be_leaf_ub_untag_r11p/2, xa_be_leaf_ub_untag_rest/4, xa_be_leaf_ub_try_each_w/4, xa_be_leaf_ub_r14_cands/3, xa_be_leaf_ub_r14_ps/2, xa_be_leaf_ub_ptr_params/3, xa_be_leaf_ub_iv8_cands/3, xa_be_leaf_ub_iv8_ps/3, xa_be_leaf_ub_sar3_site_p/2, xa_be_leaf_ub_r12_shr_read_p/2, xa_be_leaf_ub_r12_fix/4, xa_be_leaf_ub_r12w_pending_p/1, xa_be_leaf_ub_r12w_close/2, xa_be_leaf_ub_r12_cands/4, xa_be_leaf_ub_r12_is/4, xa_be_leaf_ub_r12_reads_p/2, xa_be_leaf_ub_op_ok_p/1, xa_be_leaf_ub_ptr_p/2, xa_be_leaf_ub_inst_ok_p/2, xa_be_leaf_ub_insts_ok_p/2, xa_be_leaf_ub_is_ok_p/2, xa_be_leaf_ub_terms_ok_p/3, xa_be_leaf_ub_vals_fx_p/3, xa_be_leaf_ub_blk_vals_fx_p/3, xa_be_leaf_ub_val_names/2, xa_be_leaf_ub_val_dsts/2, xa_be_leaf_ub_names_fx_p/3, xa_be_leaf_ub_tags_ok_p/2, xa_be_leaf_ub_has_bail_p/2, xa_be_leaf_ub_has_i2p_p/1, xa_be_leaf_ub_final_ok_p/1, xa_be_leaf_ub_used_eff/1, xa_be_leaf_ub_retreat_p/3, xa_be_leaf_ub_retreat_rs/3, xa_be_leaf_ub_mk_unpriv/1, xa_be_leaf_ub_inst_key/1, xa_be_leaf_ub_term_key/1, xa_be_leaf_ub_insts_key/4, xa_be_leaf_ub_blk_key/1, xa_be_leaf_ub_blks_key/4, xa_be_leaf_ub_fn_equal_p/2, xa_be_leaf_ub_effects/4, xa_be_leaf_ub_eff_sfx/3, xa_be_leaf_ub_eff_init/4, xa_be_leaf_ub_eff_r0/4, xa_be_leaf_ub_eff_replay/3, xa_be_leaf_ub_effects_ok_p/3, xa_be_leaf_ub_blk_index/3, xa_be_leaf_ub_effects_chk/5, xa_be_leaf_ub_eff_split/3, xa_be_leaf_ub_exit_maps/5, xa_be_leaf_ub_owner_memo/3, xa_be_leaf_ub_owner_walk/5, xa_be_leaf_ub_memo_fill/3, xa_be_leaf_ub_exits_ok_p/3, xa_be_leaf_ub_exits_blks/8, xa_be_leaf_ub_replay/2, xa_be_leaf_mod_data_pack/1, xa_be_leaf_mod_bigs/2, xa_be_leaf_md_vdm/1, xa_be_leaf_md_bigs/1, xa_be_leaf_idx_mod_data/1, xa_be_leaf_ub_verify_fn_ref_data/6, xa_be_leaf_ub_verify_fn_ref_from/7, xa_be_leaf_ub_wits/2, xa_be_leaf_ub_wits_b/4, xa_be_leaf_ub_wits_is/4, xa_be_leaf_ub_verify_air_dm_p/3, xa_be_leaf_ub_verify_air_p/2, xa_be_leaf_ub_pre_max_blks/0, xa_be_leaf_ub_pre_max_insts/0, xa_be_leaf_ub_max_blks/0, xa_be_leaf_ub_max_insts/0, xa_be_leaf_ub_ninsts/4, xa_be_leaf_ub_pre_size_ok_p/1, xa_be_leaf_ub_size_ok_p/1, xa_be_leaf_ub_sig_p/2, xa_be_leaf_ub_cps_ok_p/1, xa_be_leaf_ub_r8nc_idom_scan/6, xa_be_leaf_ub_dom_any_tch_p/6, xa_be_leaf_ub_r8nc_cands/1, xa_be_leaf_ub_r8nc_nondef/3, xa_be_leaf_ub_r8nc_scan/4, xa_be_leaf_ub_irred_bidxs/4, xa_be_leaf_ub_dom_any_p/3, xa_be_leaf_ub_r8nc_dom_scan/6, xa_be_leaf_ub_r8nc_phase/5, xa_be_leaf_ub_r8nc_profitable_p/1, xa_be_leaf_ub_has_mem_op_p/2, xa_be_leaf_ub_is_mem_p/1, xa_be_leaf_ub_has_good_ret_p/4, xa_be_leaf_ub_search_data/4, xa_be_leaf_ub_search_data_opt/5, xa_be_leaf_ub_search_out/2, xa_be_leaf_unify_data/4, xa_be_leaf_unify_data_opt/5, xa_be_leaf_ub_shared_pre/6, xa_be_leaf_ub_common_len/3, xa_be_leaf_ub_replay_n/3, xa_be_leaf_ub_drop/2, xa_be_leaf_unify_check/6, xa_be_leaf_unify/3, xa_be_leaf_ub_attrs_delta_p/2, xa_be_leaf_fn_has_bail_p/1, xa_be_leaf_fn_bail_blks/2, xa_be_leaf_ub_tag_list/2, xa_be_leaf_ub_tag_list_acc/3, xa_be_leaf_unbox_air_tags/3, xa_be_leaf_unify_mod_data/5, xa_be_leaf_unify_mod_data_opt/6, xa_be_leaf_unbox_air_wits_mod_data/5, xa_be_leaf_unbox_air_wits_mod_data_opt/6, xa_be_leaf_unbox_wits_of/2, xa_be_leaf_unbox_wits_1/2, xa_be_leaf_u_retry/1, xa_be_leaf_loopraw_retry_p/1, xa_be_leaf_pick_loopraw_td/3, xa_be_leaf_pick_loopraw/2, xa_be_leaf_mc_cost/1, xa_be_leaf_mc_lbl_p/1, xa_be_leaf_mc_loops/5, xa_be_leaf_mc_last/1, xa_be_leaf_mc_cost_at/5, xa_be_leaf_mc_in_span_p/2, xa_be_leaf_ub_rule_in_p/2, xa_be_leaf_ub_untag_script_p/1, xa_be_leaf_legacy_tags_p/1, xa_be_leaf_entry_params/2, xa_be_leaf_entry_params_acc/3, xa_be_leaf_tagged_fty_p/1, xa_be_leaf_clone_ret_ty/1]).

%% Apply one script step `(round rule a b)` to ref through its checked applier, returning the new ref or 'fail. A step
%% of a later round first discards the cached analysis, so every round re-proves on a fresh post-fixpoint.
xa_be_leaf_ub_step(Ref, Step) ->
    Rnd = al_nth(0, Step),
    Rule = al_nth(1, Step),
    A = al_nth(2, Step),
    B = al_nth(3, Step),
    Ref0 = begin
        R0 = case (Rnd > maps:get("round", Ref, nil)) of
            true -> xa_be_leaf_rw_dirty(al_put(Ref, "round", Rnd));
            false -> Ref
        end,
        case ((Rule =:= r6) orelse al_null(maps:get("r6-an", R0, nil))) of
            true -> R0;
            false -> al_put(al_put(R0, "r6-an", nil), "r6-tch", nil)
        end
    end,
    case (Rnd < maps:get("round", Ref, nil)) of
        true -> fail;
        false -> case (Rule =:= r0) of
            true -> xa_be_leaf_rw_r0(Ref0, A);
            false -> case (Rule =:= r1) of
                true -> xa_be_leaf_rw_r1(Ref0, A);
                false -> case (Rule =:= r1b) of
                    true -> xa_be_leaf_rw_r1b(Ref0, A);
                    false -> case (Rule =:= r1bt) of
                        true -> xa_be_leaf_rw_r1bt(Ref0, A);
                        false -> case (Rule =:= r2) of
                            true -> xa_be_leaf_rw_r2(Ref0, A);
                            false -> case (Rule =:= r2z) of
                                true -> xa_be_leaf_rw_r2z(Ref0, A);
                                false -> case (Rule =:= r3) of
                                    true -> xa_be_leaf_rw_r3(Ref0, A);
                                    false -> case (Rule =:= r3w) of
                                        true -> xa_be_leaf_rw_r3w(Ref0, A);
                                        false -> case (Rule =:= r5) of
                                            true -> xa_be_leaf_rw_r5(Ref0, A);
                                            false -> case (Rule =:= r5u) of
                                                true -> xa_be_leaf_rw_r5u(Ref0, A);
                                                false -> case (Rule =:= r5u64) of
                                                    true -> xa_be_leaf_rw_r5u64(Ref0);
                                                    false -> case (Rule =:= r5u64a) of
                                                        true -> xa_be_leaf_rw_r5u64a(Ref0);
                                                        false -> case (Rule =:= r5f) of
                                                            true -> xa_be_leaf_rw_r5f(Ref0);
                                                            false -> case (Rule =:= r5s) of
                                                                true -> xa_be_leaf_rw_r5s(Ref0, A);
                                                                false -> case (Rule =:= r6) of
                                                                    true -> xa_be_leaf_rw_r6(Ref0, A);
                                                                    false -> case (Rule =:= r6final) of
                                                                        true -> xa_be_leaf_rw_r6_final(Ref0);
                                                                        false -> case (Rule =:= r7) of
                                                                            true -> xa_be_leaf_rw_r7(Ref0, A);
                                                                            false -> case (Rule =:= r7b) of
                                                                                true -> xa_be_leaf_rw_r7b(Ref0);
                                                                                false -> case (Rule =:= r8) of
                                                                                    true -> xa_be_leaf_rw_r8(Ref0, A);
                                                                                    false -> case (Rule =:= r8nc) of
                                                                                        true -> xa_be_leaf_rw_r8nc(Ref0, A);
                                                                                        false -> case (Rule =:= r9g) of
                                                                                            true -> xa_be_leaf_rw_r9g(Ref0, A);
                                                                                            false -> case (Rule =:= r9) of
                                                                                                true -> xa_be_leaf_rw_r9(Ref0, A);
                                                                                                false -> case (Rule =:= r10) of
                                                                                                    true -> xa_be_leaf_rw_r10(Ref0, A);
                                                                                                    false -> case (Rule =:= r10p) of
                                                                                                        true -> xa_be_leaf_rw_r10p(Ref0, A, B);
                                                                                                        false -> case (Rule =:= r10s) of
                                                                                                            true -> xa_be_leaf_rw_r10s(Ref0, A);
                                                                                                            false -> case (Rule =:= r10m) of
                                                                                                                true -> xa_be_leaf_rw_r10m(Ref0, A);
                                                                                                                false -> case (Rule =:= r11u) of
                                                                                                                    true -> xa_be_leaf_rw_r11_u64(Ref0, A);
                                                                                                                    false -> case (Rule =:= r11b) of
                                                                                                                        true -> xa_be_leaf_rw_r11_bool(Ref0, A);
                                                                                                                        false -> case (Rule =:= r11bj) of
                                                                                                                            true -> xa_be_leaf_rw_r11_bool_joint(Ref0);
                                                                                                                            false -> case (Rule =:= r11f) of
                                                                                                                                true -> xa_be_leaf_rw_r11_f64(Ref0);
                                                                                                                                false -> case (Rule =:= r11p) of
                                                                                                                                    true -> xa_be_leaf_rw_r11_ptr(Ref0, A);
                                                                                                                                    false -> case (Rule =:= r12) of
                                                                                                                                        true -> xa_be_leaf_rw_r12_opt(Ref0, A, nil);
                                                                                                                                        false -> case (Rule =:= r12g) of
                                                                                                                                            true -> xa_be_leaf_rw_r12_opt(Ref0, A, true);
                                                                                                                                            false -> case (Rule =:= r12w) of
                                                                                                                                                true -> xa_be_leaf_rw_dirty(Ref0);
                                                                                                                                                false -> case (Rule =:= r13) of
                                                                                                                                                    true -> xa_be_leaf_rw_r13(Ref0, A);
                                                                                                                                                    false -> case (Rule =:= r14) of
                                                                                                                                                        true -> xa_be_leaf_rw_r14(Ref0, A);
                                                                                                                                                        false -> fail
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

%% Search state `(ref script-rev applied-p budget)`: try step while budget > 0; on success record it.
xa_be_leaf_ub_try(S, Step) ->
    Rem = al_nth(3, S),
    case (Rem =< 0) of
        true -> S;
        false ->
            R = xa_be_leaf_ub_step(al_nth(0, S), Step),
            case (R =:= fail) of
                true -> [al_nth(0, S), al_nth(1, S), al_nth(2, S), al_wrap((Rem - 1))];
                false -> [R, al_cons(Step, al_nth(1, S)), true, al_wrap((Rem - 1))]
            end
    end.

%% Try `(rnd rule x)` for every x of xs, stopping early if the global work budget is exhausted.
xa_be_leaf_ub_try_each(S, Rnd, Rule, Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (al_nth(3, S) =< 0)) of
        true -> S;
        false -> xa_be_leaf_ub_try_each(xa_be_leaf_ub_try(S, [Rnd, Rule, al_car(Xs)]), Rnd, Rule, al_cdr(Xs))
    end.

%% xa-be-leaf-ub-try-each that also stops once the clone exceeds the post-unbox block cap: each checked R6 return adds
%% blocks and no later finish pass removes any, so such a clone can only decline and further analysis is wasted.
xa_be_leaf_ub_try_each_capped(S, Rnd, Rule, Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse
        (al_nth(3, S) =< 0) orelse
        (xa_list_len(maps:get("order", al_nth(0, S), nil)) > xa_be_leaf_ub_max_blks())) of
        true -> S;
        false -> xa_be_leaf_ub_try_each_capped(xa_be_leaf_ub_try(S, [Rnd, Rule, al_car(Xs)]), Rnd, Rule, al_cdr(Xs))
    end.

%% Blocks of ref carrying `cold` with at least two incoming references (Step 3b candidates; O(N) via `pc`).
xa_be_leaf_ub_shared_cold(Ref, Ns) ->
    xa_be_leaf_ub_shared_cold_acc(Ref, Ns, xa_be_leaf_rw_pred_counts(Ref), nil).

xa_be_leaf_ub_shared_cold_acc(Ref, Ns, Pc, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false -> case (maps:is_key(al_car(Ns), Pc) andalso
            (maps:get(al_car(Ns), Pc, nil) >= 2) andalso
            al_truthy(xa_be_leaf_rw_cold_p(xa_be_leaf_rw_blk(Ref, al_car(Ns))))) of
            true -> xa_be_leaf_ub_shared_cold_acc(Ref, al_cdr(Ns), Pc, al_cons(al_car(Ns), Acc));
            false -> xa_be_leaf_ub_shared_cold_acc(Ref, al_cdr(Ns), Pc, Acc)
        end
    end.

%% Names of blocks of ref ending in `br` / `ret`, and of cold-or-trap blocks.
xa_be_leaf_ub_blks_by_top(Ref, Ns, Top) ->
    xa_be_leaf_ub_blks_by_top_acc(Ref, Ns, Top, nil).

xa_be_leaf_ub_blks_by_top_acc(Ref, Ns, Top, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false -> case (xa_be_leaf_rw_top(xa_be_leaf_rw_blk(Ref, al_car(Ns))) =:= Top) of
            true -> xa_be_leaf_ub_blks_by_top_acc(Ref, al_cdr(Ns), Top, al_cons(al_car(Ns), Acc));
            false -> xa_be_leaf_ub_blks_by_top_acc(Ref, al_cdr(Ns), Top, Acc)
        end
    end.

%% True when `ref` has at least one static 64-bit BigInt constant in `[-2^63, 2^64 - 1]` (candidate for `R5u64a`).
xa_be_leaf_ub_has_u64_big_p(Ref) ->
    xa_be_leaf_ub_has_u64_big_ks(maps:get("bigs", Ref, nil), maps:keys(maps:get("bigs", Ref, nil))).

xa_be_leaf_ub_has_u64_big_ks(Bm, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Bv = maps:get(al_car(Ks), Bm, nil),
            (is_number(Bv) andalso (Bv >= -9223372036854775808) andalso (Bv =< 18446744073709551615))
        end) of
            true -> true;
            false -> xa_be_leaf_ub_has_u64_big_ks(Bm, al_cdr(Ks))
        end
    end.

%% True when block `b` contains a fresh `l.alloc`, static 64-bit BigInt constant, or 64-bit arithmetic fallback on a
%% BigInt/u64 carrier that `R5s`/`R5u64a` may lower once ordinary cold fallbacks and error arms are pruned first.
xa_be_leaf_ub_defer_r8_u64_p(Ref, B) ->
    xa_be_leaf_ub_defer_is_p(Ref, xa_be_leaf_rb_insts(B), xa_be_leaf_ub_has_u64_big_p(Ref)).

xa_be_leaf_ub_defer_is_p(Ref, Is, HasBigs) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            I = al_car(Is),
            Op = xa_be_leaf_rw_op(I),
            Rs = xa_be_leaf_rw_rt_sym(I),
            A0 = case (Op =:= "h.const") of
                true -> xa_be_leaf_rw_arg(I, 0);
                false -> nil
            end,
            case (Op =:= "l.alloc") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(HasBigs) of
                        true ->
                            case case (is_list(A0) andalso A0 =/= []) of
                                true ->
                                    case (al_car(A0) =:= 'imm-data') of
                                        true ->
                                            begin
                                                Bv = maps:get(al_str(al_nth(1, A0)), maps:get("bigs", Ref, nil), nil),
                                                (is_number(Bv) andalso (Bv >= -9223372036854775808) andalso (Bv =< 18446744073709551615))
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case al_truthy(xa_be_x64_leaf_in_p(Rs, ["rt_div2", "rt_sub2", "rt_mul2", "rt_add2"])) of
                                        true ->
                                            case (xa_list_len(xa_air_inst_args(I)) =:= 3) of
                                                true ->
                                                    case xa_be_leaf_rw_r5u64a_big(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(I, 1))) of
                                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                        _ ->
                                                            xa_be_leaf_rw_r5u64a_big(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(I, 2)))
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                            end;
                        false -> nil
                    end
            end
        end) of
            true -> true;
            false -> xa_be_leaf_ub_defer_is_p(Ref, al_cdr(Is), HasBigs)
        end
    end.

xa_be_leaf_ub_bail_cands_tch(Ref, Ns, Tch, Acc) ->
    All = xa_be_leaf_ub_bail_cands_raw(Ref, Ns, Tch, nil),
    NonDef = xa_be_leaf_ub_r8nc_nondef(Ref, All, nil),
    case (is_list(NonDef) andalso NonDef =/= []) of
        true -> al_cons(true, NonDef);
        false -> [nil]
    end.

xa_be_leaf_ub_bail_cands_raw(Ref, Ns, Tch, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(begin
            B = xa_be_leaf_rw_blk(Ref, al_car(Ns)),
            case (not maps:is_key(al_car(Ns), Tch)) of
                true ->
                    case (not al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(B)))) of
                        true ->
                            case (al_truthy(xa_be_leaf_rw_cold_p(B)) orelse (xa_be_leaf_rw_top(B) =:= "trap")) of
                                true ->
                                    xa_be_leaf_rw_r8_body_ok_p(Ref, B);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> xa_be_leaf_ub_bail_cands_raw(Ref, al_cdr(Ns), Tch, al_cons(al_car(Ns), Acc));
            false -> xa_be_leaf_ub_bail_cands_raw(Ref, al_cdr(Ns), Tch, Acc)
        end
    end.

%% Iterate R8 bailouts within the current round, refreshing conservative `tch` (reusing cached `an`, zero extra
%% `iv-analyze` calls) whenever bailing cold blocks remove outgoing edges that un-touch downstream cold blocks;
%% yields back to the next round once non-deferred cold blocks finish and only deferred BigInt/alloc blocks remain.
xa_be_leaf_ub_bail_step(S, R) ->
    xa_be_leaf_ub_bail_fix(S, R, 64, nil).

xa_be_leaf_ub_bail_fix(S, R, Fuel, DidNondef) ->
    case ((Fuel =< 0) orelse (al_nth(3, S) =< 0)) of
        true -> S;
        false ->
            Ref0 = case al_truthy(maps:get("tch-stale", al_nth(0, S), nil)) of
                true -> al_put(al_put(al_nth(0, S), "tch", nil), "tch-stale", nil);
                false -> al_nth(0, S)
            end,
            Rt = xa_be_leaf_rw_touched_res(Ref0),
            Ref1 = al_car(Rt),
            Tch = al_cdr(Rt),
            Cr = xa_be_leaf_ub_bail_cands_tch(Ref1, maps:get("order", Ref1, nil), Tch, nil),
            NdP = al_car(Cr),
            Cs = al_cdr(Cr),
            case ((Cs =:= nil orelse Cs =:= []) orelse (al_truthy(DidNondef) andalso (not al_truthy(NdP)))) of
                true -> [Ref1, al_nth(1, S), al_nth(2, S), al_nth(3, S)];
                false ->
                    S1 = xa_be_leaf_ub_try_each([Ref1, al_nth(1, S), nil, al_nth(3, S)], R, r8, Cs),
                    S2 = [
                        al_nth(0, S1),
                        al_nth(1, S1),
                        case al_nth(2, S) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                al_nth(2, S1)
                        end,
                        al_nth(3, S1)
                    ],
                    Over = (xa_be_leaf_ub_count_bails(al_nth(0, S2), maps:get("order", al_nth(0, S2), nil), 0) >= 96),
                    case ((not al_truthy(al_nth(2, S1))) orelse
                        al_truthy(Over) orelse
                        (not al_truthy(maps:get("tch-stale", al_nth(0, S2), nil)))) of
                        true -> S2;
                        false ->
                            xa_be_leaf_ub_bail_fix(
                                S2,
                                R,
                                al_wrap((Fuel - 1)),
                                case DidNondef of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> NdP end
                            )
                    end
            end
    end.

%% O(N) candidate pre-filters for R3, R3w, R5u, R7b, R5f (avoiding full-graph failed applier scans per round).
xa_be_leaf_ub_has_rtsym_p(Ref, Ns, Syms) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_ub_is_rtsym_p(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, al_car(Ns))), Syms)) of
            true -> true;
            false -> xa_be_leaf_ub_has_rtsym_p(Ref, al_cdr(Ns), Syms)
        end
    end.

xa_be_leaf_ub_is_rtsym_p(Is, Syms) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_leaf_in_p(xa_be_leaf_rw_rt_sym(al_car(Is)), Syms)) of
            true -> true;
            false -> xa_be_leaf_ub_is_rtsym_p(al_cdr(Is), Syms)
        end
    end.

xa_be_leaf_ub_r3_cands(Ref) ->
    case (not al_truthy(xa_be_leaf_ub_has_rtsym_p(
        Ref,
        maps:get("order", Ref, nil),
        ["rt_ffi_read_i64", "rt_ffi_read_u64_be"]
    ))) of
        true -> nil;
        false -> xa_be_leaf_ub_r3_cands_acc(Ref, maps:get("order", Ref, nil), xa_be_leaf_rw_pred_counts(Ref), nil)
    end.

xa_be_leaf_ub_r3_cands_acc(Ref, Ns, Pc, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false -> case (maps:is_key(al_car(Ns), Pc) andalso
            (maps:get(al_car(Ns), Pc, nil) =:= 2) andalso
            (xa_list_len(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(Ref, al_car(Ns)))) =:= 1)) of
            true -> xa_be_leaf_ub_r3_cands_acc(Ref, al_cdr(Ns), Pc, al_cons(al_car(Ns), Acc));
            false -> xa_be_leaf_ub_r3_cands_acc(Ref, al_cdr(Ns), Pc, Acc)
        end
    end.

xa_be_leaf_ub_r3w_cands(Ref) ->
    case (not al_truthy(xa_be_leaf_ub_has_rtsym_p(
        Ref,
        maps:get("order", Ref, nil),
        ["rt_ffi_write_i64", "rt_ffi_write_u64_be"]
    ))) of
        true -> nil;
        false -> xa_be_leaf_ub_r3w_cands_acc(Ref, maps:get("order", Ref, nil), xa_be_leaf_rw_pred_counts(Ref), nil)
    end.

xa_be_leaf_ub_r3w_cands_acc(Ref, Ns, Pc, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false -> case (maps:is_key(al_car(Ns), Pc) andalso
            ((maps:get(al_car(Ns), Pc, nil) =:= 2) orelse (maps:get(al_car(Ns), Pc, nil) =:= 3)) andalso
            (xa_list_len(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(Ref, al_car(Ns)))) =< 1)) of
            true -> xa_be_leaf_ub_r3w_cands_acc(Ref, al_cdr(Ns), Pc, al_cons(al_car(Ns), Acc));
            false -> xa_be_leaf_ub_r3w_cands_acc(Ref, al_cdr(Ns), Pc, Acc)
        end
    end.

xa_be_leaf_ub_r5u_cands(Ref, Ns, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_ub_r5u_cands(
                Ref,
                al_cdr(Ns),
                xa_be_leaf_ub_r5u_is(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, al_car(Ns))), Acc)
            )
    end.

xa_be_leaf_ub_r5u_is(Is, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Acc;
        false -> case (al_truthy(xa_be_leaf_rw_u64_box_sym_p(xa_be_leaf_rw_rt_sym(al_car(Is)))) andalso
            (xa_be_leaf_rw_dty(al_car(Is)) =:= "val")) of
            true -> xa_be_leaf_ub_r5u_is(al_cdr(Is), al_cons(xa_be_leaf_rw_d0(al_car(Is)), Acc));
            false -> xa_be_leaf_ub_r5u_is(al_cdr(Is), Acc)
        end
    end.

xa_be_leaf_ub_has_bool_seed_p(Ref) ->
    case (is_map(maps:get("vb", Ref, nil)) andalso (al_len(maps:get("vb", Ref, nil)) > 0)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_be_leaf_ub_has_bconst_ns(Ref, maps:get("order", Ref, nil))
    end.

xa_be_leaf_ub_has_bconst_ns(Ref, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_ub_has_bconst_is(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, al_car(Ns))))) of
            true -> true;
            false -> xa_be_leaf_ub_has_bconst_ns(Ref, al_cdr(Ns))
        end
    end.

xa_be_leaf_ub_has_bconst_is(Is) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case ((xa_be_leaf_rw_op(al_car(Is)) =:= "h.const") andalso
            ((xa_be_leaf_rw_arg(al_car(Is), 0) =:= ['imm-t']) orelse
                (xa_be_leaf_rw_arg(al_car(Is), 0) =:= ['imm-nil']))) of
            true -> true;
            false -> xa_be_leaf_ub_has_bconst_is(al_cdr(Is))
        end
    end.

xa_be_leaf_ub_has_f64_box_p(Ref) ->
    xa_be_leaf_ub_has_fbox_ns(Ref, maps:get("order", Ref, nil)).

xa_be_leaf_ub_has_fbox_ns(Ref, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_ub_has_fbox_is(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, al_car(Ns))))) of
            true -> true;
            false -> xa_be_leaf_ub_has_fbox_ns(Ref, al_cdr(Ns))
        end
    end.

xa_be_leaf_ub_has_fbox_is(Is) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case ((xa_be_leaf_rw_rt_sym(al_car(Is)) =:= "rt_f64_box") orelse
            ((xa_be_leaf_rw_op(al_car(Is)) =:= "l.alloc") andalso
                al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(al_car(Is), 0), 16)) andalso
                al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(al_car(Is), 1), 4312)))) of
            true -> true;
            false -> xa_be_leaf_ub_has_fbox_is(al_cdr(Is))
        end
    end.

%% Destinations of every `val` select (R7 candidates) and every division (R9 candidates).
xa_be_leaf_ub_insts_where(Ref, Ns, Ops, Ty, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_ub_insts_where(
                Ref,
                al_cdr(Ns),
                Ops,
                Ty,
                xa_be_leaf_ub_iw(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, al_car(Ns))), Ops, Ty, Acc)
            )
    end.

xa_be_leaf_ub_iw(Is, Ops, Ty, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Acc;
        false -> case (al_truthy(member(xa_be_leaf_rw_op(al_car(Is)), Ops)) andalso
            ((Ty =:= nil orelse Ty =:= []) orelse (xa_be_leaf_rw_dty(al_car(Is)) =:= Ty))) of
            true -> xa_be_leaf_ub_iw(al_cdr(Is), Ops, Ty, al_cons(xa_be_leaf_rw_d0(al_car(Is)), Acc));
            false -> xa_be_leaf_ub_iw(al_cdr(Is), Ops, Ty, Acc)
        end
    end.

%% Unused parameters `(blk . j)` of non-entry blocks (R10p all-edge prune candidates), highest index first, via O(1) `uc`.
xa_be_leaf_ub_dead_params(Ref, Ns, Acc) ->
    xa_be_leaf_ub_dead_params_uc(Ref, Ns, xa_be_leaf_rw_use_counts(Ref), Acc).

xa_be_leaf_ub_dead_params_uc(Ref, Ns, Uc, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Acc;
        false ->
            xa_be_leaf_ub_dead_params_uc(
                Ref,
                al_cdr(Ns),
                Uc,
                xa_be_leaf_ub_dp(Uc, al_car(Ns), xa_be_leaf_rb_params(xa_be_leaf_rw_blk(Ref, al_car(Ns))), 0, Acc)
            )
    end.

xa_be_leaf_ub_dp(Uc, Bn, Ps, J, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> case (not maps:is_key(al_car(al_car(Ps)), Uc)) of
            true -> xa_be_leaf_ub_dp(Uc, Bn, al_cdr(Ps), al_wrap((J + 1)), al_cons(al_cons(Bn, J), Acc));
            false -> xa_be_leaf_ub_dp(Uc, Bn, al_cdr(Ps), al_wrap((J + 1)), Acc)
        end
    end.

xa_be_leaf_ub_try_dps(S, Rnd, Dps) ->
    case ((Dps =:= nil orelse Dps =:= []) orelse (al_nth(3, S) =< 0)) of
        true -> S;
        false ->
            xa_be_leaf_ub_try_dps(
                xa_be_leaf_ub_try(S, [Rnd, r10p, al_car(al_car(Dps)), al_cdr(al_car(Dps))]),
                Rnd,
                al_cdr(Dps)
            )
    end.

%% Collect dead pure instruction destination names in reverse order using the incremental `uc` map.
xa_be_leaf_ub_dead_dsts(Ref) ->
    xa_be_leaf_ub_dd_blks(Ref, maps:get("order", Ref, nil), xa_be_leaf_rw_use_counts(Ref), nil).

xa_be_leaf_ub_dd_blks(Ref, Ns, Uc, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Acc;
        false ->
            xa_be_leaf_ub_dd_blks(
                Ref,
                al_cdr(Ns),
                Uc,
                xa_be_leaf_ub_dd_is(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, al_car(Ns))), Uc, Acc)
            )
    end.

xa_be_leaf_ub_dd_is(Is, Uc, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Acc;
        false -> case (al_truthy(xa_be_leaf_rw_pure_p(al_car(Is))) andalso
            al_truthy(xa_be_leaf_ub_dd_all_zero_p(xa_air_inst_dsts(al_car(Is)), Uc)) andalso
            al_truthy(xa_be_leaf_rw_d0(al_car(Is)))) of
            true -> xa_be_leaf_ub_dd_is(al_cdr(Is), Uc, al_cons(xa_be_leaf_rw_d0(al_car(Is)), Acc));
            false -> xa_be_leaf_ub_dd_is(al_cdr(Is), Uc, Acc)
        end
    end.

xa_be_leaf_ub_dd_all_zero_p(Ds, Uc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> true;
        false -> case maps:is_key(xa_air_v_dst_name(al_car(Ds)), Uc) of
            true -> nil;
            false -> xa_be_leaf_ub_dd_all_zero_p(al_cdr(Ds), Uc)
        end
    end.

%% R10 to a fixpoint over every dead pure instruction: index lookups (`defm`/`uc`/`useb`) are O(1), while
%% `xa-be-leaf-rw-del-def` / `xa-be-leaf-rw-rm-inst` scans and rebuilds the block's instruction-list prefix
%% (O(I) per deletion, so up to O(I^2) for I dead defs in one block).
xa_be_leaf_ub_dce(S, Rnd, Fuel) ->
    Ds = case (al_nth(3, S) =< 0) of
        true -> nil;
        false -> xa_be_leaf_ub_dead_dsts(al_nth(0, S))
    end,
    S1 = case (Ds =:= nil orelse Ds =:= []) of
        true -> [al_nth(0, S), al_nth(1, S), nil, al_nth(3, S)];
        false -> xa_be_leaf_ub_try_each([al_nth(0, S), al_nth(1, S), nil, al_nth(3, S)], Rnd, r10, Ds)
    end,
    case ((not al_truthy(al_nth(2, S1))) orelse (Fuel =< 0) orelse (al_nth(3, S1) =< 0)) of
        true ->
            [
                al_nth(0, S1),
                al_nth(1, S1),
                case al_nth(2, S) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        al_nth(2, S1)
                end,
                al_nth(3, S1)
            ];
        false -> xa_be_leaf_ub_dce([al_nth(0, S1), al_nth(1, S1), true, al_nth(3, S1)], Rnd, al_wrap((Fuel - 1)))
    end.

%% Phase 0 (Steps 3b, 3a, R11 carriers): split shared cold blocks, try each parameter carrier, the joint `raw-bool`
%% and `raw-f64` batches, the I1 sandbox folds (both `br` and loop-versioning `l.zext`), and box-only R5f.
xa_be_leaf_ub_phase0(S) ->
    Ref = al_nth(0, S),
    S1 = xa_be_leaf_ub_try_each(S, 0, r0, xa_be_leaf_ub_shared_cold(Ref, maps:get("order", Ref, nil))),
    S2 = xa_be_leaf_ub_carriers(S1, maps:get("params", al_nth(0, S1), nil)),
    S2b = case al_pairp(xa_be_leaf_rw_pending_bool(al_nth(0, S2), maps:get("params", al_nth(0, S2), nil))) of
        true -> xa_be_leaf_ub_try(S2, [0, r11bj]);
        false -> S2
    end,
    S3 = case al_pairp(xa_be_leaf_rw_pending_f64(al_nth(0, S2b), maps:get("params", al_nth(0, S2b), nil))) of
        true -> xa_be_leaf_ub_try(S2b, [0, r11f]);
        false -> S2b
    end,
    S4 = xa_be_leaf_ub_try_each(
        S3,
        0,
        r2,
        xa_be_leaf_ub_blks_by_top(al_nth(0, S3), maps:get("order", al_nth(0, S3), nil), "br")
    ),
    S4z = xa_be_leaf_ub_try_each(
        S4,
        0,
        r2z,
        xa_be_leaf_ub_insts_where(
            al_nth(0, S4),
            maps:get("order", al_nth(0, S4), nil),
            ["l.zext"],
            "i64",
            nil
        )
    ),
    case al_truthy(xa_be_leaf_ub_has_f64_box_p(al_nth(0, S4z))) of
        true -> xa_be_leaf_ub_try(S4z, [0, r5f]);
        false -> S4z
    end.

xa_be_leaf_ub_carriers(S, Ps) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (al_nth(3, S) =< 0)) of
        true -> S;
        false ->
            Pn = al_car(al_car(Ps)),
            Tg = maps:get(Pn, maps:get("tags", al_nth(0, S), nil), nil),
            xa_be_leaf_ub_carriers(
                case (Tg =:= "val-bool-pending") of
                    true -> xa_be_leaf_ub_try(S, [0, r11b, Pn]);
                    false -> case ((Tg =:= "tagged-60-unsigned") orelse (Tg =:= "tagged-61-signed")) of
                        true -> xa_be_leaf_ub_try(S, [0, r11u, Pn]);
                        false -> S
                    end
                end,
                al_cdr(Ps)
            )
    end.

%% Warm the cached analysis of search state s once (so failed `try` steps never discard `an` and re-run `iv-analyze`).
xa_be_leaf_ub_warm(S) ->
    [al_car(xa_be_leaf_rw_an(al_nth(0, S))), al_nth(1, S), al_nth(2, S), al_nth(3, S)].

%% Precompute once per round the set of `br` blocks `tn` that are the SOLE surviving W2 nonzero witness for some
%% reachable integer division in `ref` AND whose failing edge targets a cold block eligible for R8 bailout: R1 skips
%% folding `tn` in the search so the 1-cycle zero-test survives for R9 and both MIR verifiers. Cost separates into
%% `iv-analyze`, W2 index construction (`single-entry-p`/`refs-to` scans `order` on multi-pred joins), and per-division
%% classification (`alias-src`, `idom` walks in `xa-be-leaf-iv-dom-p`, and cold-arm body checks).
xa_be_leaf_ub_keep_w2_map(Ref) ->
    case (not al_truthy(xa_be_leaf_rw_has_div_p(Ref))) of
        true -> #{};
        false ->
            Ra = xa_be_leaf_rw_an(Ref),
            Ref1 = al_car(Ra),
            An = al_cdr(Ra),
            case (An =:= fail) of
                true -> #{};
                false ->
                    xa_be_leaf_ub_kw2_blks(
                        Ref1,
                        An,
                        xa_be_leaf_rw_w2_index(Ref1, An),
                        maps:get("order", Ref1, nil),
                        #{}
                    )
            end
    end.

xa_be_leaf_ub_kw2_blks(Ref, An, Wm, Ns, Km) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Km;
        false ->
            xa_be_leaf_ub_kw2_blks(
                Ref,
                An,
                Wm,
                al_cdr(Ns),
                xa_be_leaf_ub_kw2_is(
                    Ref,
                    An,
                    Wm,
                    al_car(Ns),
                    xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, al_car(Ns))),
                    Km
                )
            )
    end.

xa_be_leaf_ub_kw2_is(Ref, An, Wm, Dbn, Is, Km) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Km;
        false ->
            I = al_car(Is),
            Op = xa_be_leaf_rw_op(I),
            Dv = case (al_truthy(xa_be_x64_leaf_in_p(Op, ["l.sdiv", "l.srem", "l.udiv", "l.urem"])) andalso
                (xa_be_leaf_rw_dty(I) =:= "i64")) of
                true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(I, 1));
                false -> nil
            end,
            Dv0 = case al_truthy(Dv) of
                true -> xa_be_leaf_rw_alias_src(Ref, Dv, 8);
                false -> nil
            end,
            Sole = case al_truthy(Dv0) of
                true -> xa_be_leaf_rw_w2_sole_wm(Ref, An, Wm, Dbn, Dv0);
                false -> nil
            end,
            Km1 = case (al_truthy(Sole) andalso
                (not maps:is_key(Sole, Km)) andalso
                al_truthy(xa_be_leaf_ub_kw2_arm_ok_p(Ref, Sole))) of
                true -> al_put(Km, Sole, true);
                false -> Km
            end,
            xa_be_leaf_ub_kw2_is(Ref, An, Wm, Dbn, al_cdr(Is), Km1)
    end.

xa_be_leaf_ub_kw2_arm_ok_p(Ref, Bn) ->
    B = xa_be_leaf_rw_blk(Ref, Bn),
    Ta = case (al_truthy(B) andalso (xa_be_leaf_rw_top(B) =:= "br")) of
        true -> xa_air_term_args(xa_be_leaf_rb_term(B));
        false -> nil
    end,
    Ci = case al_truthy(Ta) of
        true -> xa_be_leaf_rw_dinst(Ref, xa_be_leaf_rw_vname(al_car(Ta)));
        false -> nil
    end,
    Cm = xa_be_leaf_rw_w2_cmp(Ci),
    Fsl = case al_truthy(Cm) of
        true ->
            case (al_cdr(Cm) =:= 1) of
                true -> 2;
                false -> 1
            end;
        false -> nil
    end,
    Fb = case al_truthy(Fsl) of
        true -> xa_be_leaf_rw_blk(Ref, al_nth(1, al_nth(Fsl, Ta)));
        false -> nil
    end,
    case al_truthy(Fb) of
        true ->
            case al_truthy(xa_be_leaf_rw_cold_p(Fb)) of
                true ->
                    case xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(Fb)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_be_leaf_rw_r8_body_ok_p(Ref, Fb)
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Non-entry blocks with non-empty params and pred-count == 1 (R10s single-predecessor param elimination candidates).
xa_be_leaf_ub_sp_blks(Ref) ->
    xa_be_leaf_ub_sp_loop(Ref, al_cdr(maps:get("order", Ref, nil)), xa_be_leaf_rw_pred_counts(Ref), nil).

xa_be_leaf_ub_sp_loop(Ref, Ns, Pc, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Bn = al_car(Ns),
            B = xa_be_leaf_rw_blk(Ref, Bn),
            Hit = (al_pairp(xa_be_leaf_rb_params(B)) andalso
                maps:is_key(Bn, Pc) andalso
                (maps:get(Bn, Pc, nil) =:= 1)),
            xa_be_leaf_ub_sp_loop(
                Ref,
                al_cdr(Ns),
                Pc,
                case al_truthy(Hit) of
                    true -> al_cons(Bn, Acc);
                    false -> Acc
                end
            )
    end.

%% One Step 3e round r: fold proven-constant branches (prune), fold constant-BigInt comparisons (R1b), collapse wide
%% reads and wide writes, return boxes and fixnum-range u64/i64 boxes, booleans (single select and closed networks),
%% fresh f64 boxes, fresh non-escaping pair/struct SRA (R5s), single-pred param elim (R10s), delete dead code, then
%% rewrite every cold/trap block strictly inside PRE to `(trap "leaf_bail")`.
xa_be_leaf_ub_round(S, R) ->
    S0 = xa_be_leaf_ub_warm([xa_be_leaf_rw_dirty(al_put(al_nth(0, S), "round", R)), al_nth(1, S), nil, al_nth(3, S)]),
    Km = xa_be_leaf_ub_keep_w2_map(al_nth(0, S0)),
    S1 = xa_be_leaf_ub_try_each(
        S0,
        R,
        r1,
        xa_be_leaf_rw_unseen(
            xa_be_leaf_ub_blks_by_top(al_nth(0, S0), maps:get("order", al_nth(0, S0), nil), "br"),
            Km,
            nil
        )
    ),
    HasSa = ((al_len(maps:get("bigs", al_nth(0, S1), nil)) > 0) orelse
        al_pairp(xa_be_leaf_ub_insts_where(
            al_nth(0, S1),
            maps:get("order", al_nth(0, S1), nil),
            ["l.alloc"],
            "ptr",
            nil
        ))),
    S1s = case al_truthy(HasSa) of
        true -> xa_be_leaf_ub_try_each(S1, R, r10s, xa_be_leaf_ub_sp_blks(al_nth(0, S1)));
        false -> S1
    end,
    S1a = xa_be_leaf_ub_try_each(
        S1s,
        R,
        r5s,
        xa_be_leaf_ub_insts_where(
            al_nth(0, S1s),
            maps:get("order", al_nth(0, S1s), nil),
            ["l.alloc"],
            "ptr",
            nil
        )
    ),
    S1u = case (al_len(maps:get("bigs", al_nth(0, S1a), nil)) > 0) of
        true -> xa_be_leaf_ub_try(S1a, [R, r5u64a]);
        false -> S1a
    end,
    S1b = case (al_len(maps:get("bigs", al_nth(0, S1u), nil)) > 0) of
        true ->
            xa_be_leaf_ub_try_each(
                S1u,
                R,
                r1b,
                xa_be_leaf_ub_blks_by_top(al_nth(0, S1u), maps:get("order", al_nth(0, S1u), nil), "br")
            );
        false -> S1u
    end,
    S1bt = case ((not al_truthy(al_nth(2, S1u))) andalso (al_len(maps:get("bigs", al_nth(0, S1b), nil)) > 0)) of
        true ->
            xa_be_leaf_ub_try_each(
                S1b,
                R,
                r1bt,
                xa_be_leaf_ub_blks_by_top(al_nth(0, S1b), maps:get("order", al_nth(0, S1b), nil), "br")
            );
        false -> S1b
    end,
    S2 = xa_be_leaf_ub_try_each(S1bt, R, r3, xa_be_leaf_ub_r3_cands(al_nth(0, S1bt))),
    S2w = xa_be_leaf_ub_try_each(S2, R, r3w, xa_be_leaf_ub_r3w_cands(al_nth(0, S2))),
    S3 = case (maps:get("cret", al_nth(0, S2w), nil) =:= "u64") of
        true ->
            xa_be_leaf_ub_try_each(
                S2w,
                R,
                r5,
                xa_be_leaf_ub_blks_by_top(al_nth(0, S2w), maps:get("order", al_nth(0, S2w), nil), "ret")
            );
        false -> S2w
    end,
    S3u = xa_be_leaf_ub_try_each(
        S3,
        R,
        r5u,
        xa_be_leaf_ub_r5u_cands(al_nth(0, S3), maps:get("order", al_nth(0, S3), nil), nil)
    ),
    S3u64 = case al_pairp(xa_be_leaf_ub_r5u_cands(al_nth(0, S3u), maps:get("order", al_nth(0, S3u), nil), nil)) of
        true -> xa_be_leaf_ub_try(S3u, [R, r5u64]);
        false -> S3u
    end,
    S4 = xa_be_leaf_ub_try_each(
        S3u64,
        R,
        r7,
        xa_be_leaf_ub_insts_where(
            al_nth(0, S3u64),
            maps:get("order", al_nth(0, S3u64), nil),
            ["l.select"],
            "val",
            nil
        )
    ),
    S4b = case al_truthy(xa_be_leaf_ub_has_bool_seed_p(al_nth(0, S4))) of
        true -> xa_be_leaf_ub_try(S4, [R, r7b]);
        false -> S4
    end,
    S5 = case al_truthy(xa_be_leaf_ub_has_f64_box_p(al_nth(0, S4b))) of
        true -> xa_be_leaf_ub_try(S4b, [R, r5f]);
        false -> S4b
    end,
    S6 = xa_be_leaf_ub_dce(S5, R, 128),
    S7 = xa_be_leaf_ub_try_dps(
        S6,
        R,
        xa_be_leaf_ub_dead_params(al_nth(0, S6), al_cdr(maps:get("order", al_nth(0, S6), nil)), nil)
    ),
    S8 = case (al_truthy(HasSa) andalso al_truthy(al_nth(2, S7))) of
        true -> S7;
        false -> xa_be_leaf_ub_bail_step(S7, R)
    end,
    S8.

%% Candidate jump blocks whose target has incoming pred-count == 1 (bottom-up over block order).
xa_be_leaf_ub_merge_cands(Ref) ->
    xa_be_leaf_ub_mc_loop(Ref, maps:get("order", Ref, nil), xa_be_leaf_rw_pred_counts(Ref), nil).

xa_be_leaf_ub_mc_loop(Ref, Ns, Pc, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Acc;
        false ->
            Bn = al_car(Ns),
            B = xa_be_leaf_rw_blk(Ref, Bn),
            Ta = case ((not al_truthy(xa_be_leaf_rw_cold_p(B))) andalso (xa_be_leaf_rw_top(B) =:= "jump")) of
                true -> xa_air_term_args(xa_be_leaf_rb_term(B));
                false -> nil
            end,
            Tgt = case ((is_list(Ta) andalso Ta =/= []) andalso
                al_pairp(al_car(Ta)) andalso
                (al_car(al_car(Ta)) =:= 'blk-ref')) of
                true -> al_nth(1, al_car(Ta));
                false -> nil
            end,
            Hit = case al_truthy(Tgt) of
                true ->
                    ((not (Tgt =:= Bn)) andalso
                        (not (Tgt =:= al_car(maps:get("order", Ref, nil)))) andalso
                        maps:is_key(Tgt, Pc) andalso
                        (maps:get(Tgt, Pc, nil) =:= 1));
                false -> nil
            end,
            xa_be_leaf_ub_mc_loop(
                Ref,
                al_cdr(Ns),
                Pc,
                case al_truthy(Hit) of
                    true -> al_cons(Bn, Acc);
                    false -> Acc
                end
            )
    end.

%% Collapse single-predecessor straight-line jump chains to a fixpoint (only runs when block count > 96).
xa_be_leaf_ub_merge(S, Rnd, Fuel) ->
    Cs = case (al_nth(3, S) =< 0) of
        true -> nil;
        false -> xa_be_leaf_ub_merge_cands(al_nth(0, S))
    end,
    S1 = case (Cs =:= nil orelse Cs =:= []) of
        true -> [al_nth(0, S), al_nth(1, S), nil, al_nth(3, S)];
        false -> xa_be_leaf_ub_try_each([al_nth(0, S), al_nth(1, S), nil, al_nth(3, S)], Rnd, r10m, Cs)
    end,
    case ((not al_truthy(al_nth(2, S1))) orelse (Fuel =< 1) orelse (al_nth(3, S1) =< 0)) of
        true ->
            [
                al_nth(0, S1),
                al_nth(1, S1),
                case al_nth(2, S) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        al_nth(2, S1)
                end,
                al_nth(3, S1)
            ];
        false -> xa_be_leaf_ub_merge([al_nth(0, S1), al_nth(1, S1), true, al_nth(3, S1)], Rnd, al_wrap((Fuel - 1)))
    end.

%% Count `(trap "leaf_bail")` blocks in ref (used for the >= 96 batch-end cutoff heuristic).
xa_be_leaf_ub_count_bails(Ref, Ns, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Acc;
        false -> case al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(Ref, al_car(Ns))))) of
            true -> xa_be_leaf_ub_count_bails(Ref, al_cdr(Ns), al_wrap((Acc + 1)));
            false -> xa_be_leaf_ub_count_bails(Ref, al_cdr(Ns), Acc)
        end
    end.

%% O(N) estimate of post-R10m block count: total blocks minus non-cold non-entry non-trap single-pred jump targets.
xa_be_leaf_ub_irred_count(Ref) ->
    Ns = maps:get("order", Ref, nil),
    xa_be_leaf_ub_ic_loop(Ref, Ns, al_car(Ns), xa_be_leaf_rw_pred_counts(Ref), xa_list_len(Ns)).

xa_be_leaf_ub_ic_loop(Ref, Ns, Entry, Pc, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Acc;
        false ->
            Bn = al_car(Ns),
            B = xa_be_leaf_rw_blk(Ref, Bn),
            Ta = case ((not al_truthy(xa_be_leaf_rw_cold_p(B))) andalso (xa_be_leaf_rw_top(B) =:= "jump")) of
                true -> xa_air_term_args(xa_be_leaf_rb_term(B));
                false -> nil
            end,
            Tgt = case ((is_list(Ta) andalso Ta =/= []) andalso
                al_pairp(al_car(Ta)) andalso
                (al_car(al_car(Ta)) =:= 'blk-ref')) of
                true -> al_nth(1, al_car(Ta));
                false -> nil
            end,
            Tb = case (al_truthy(Tgt) andalso
                (not (Tgt =:= Bn)) andalso
                (not (Tgt =:= Entry)) andalso
                maps:is_key(Tgt, Pc) andalso
                (maps:get(Tgt, Pc, nil) =:= 1)) of
                true -> xa_be_leaf_rw_blk(Ref, Tgt);
                false -> nil
            end,
            MOk = case al_truthy(Tb) of
                true ->
                    ((not al_truthy(xa_be_leaf_rw_cold_p(Tb))) andalso (not (xa_be_leaf_rw_top(Tb) =:= "trap")));
                false -> nil
            end,
            xa_be_leaf_ub_ic_loop(
                Ref,
                al_cdr(Ns),
                Entry,
                Pc,
                case al_truthy(MOk) of
                    true -> al_wrap((Acc - 1));
                    false -> Acc
                end
            )
    end.

%% Iterate Step 3e rounds until fixpoint, round cap `cap`, applier-attempt budget exhaustion, >= 96 `leaf_bail`
%% batch-end cutoff heuristic (not a proof of permanence since later CFG pruning can remove a bailout), or
%% non-convergence (`r >= 3`, post-merge estimate > `max-blks`, and < 25% reduction of excess above `max-blks`).
%% Collapses straight-line jump chains via R10m after round 1 when block count > 96. The `1024 + 12 * (blks + insts)`
%% cap bounds applier attempts, not total work per attempt (R1 and R8 still prune via a CFG walk per successful step).
xa_be_leaf_ub_rounds(S, R, Cap, PrevIr) ->
    S1 = xa_be_leaf_ub_round(S, R),
    S2 = case ((R =< 8) andalso
        al_truthy(al_nth(2, S1)) andalso
        (al_nth(3, S1) > 0) andalso
        (xa_list_len(maps:get("order", al_nth(0, S1), nil)) > 96)) of
        true -> xa_be_leaf_ub_merge(S1, R, 16);
        false -> S1
    end,
    Ref2 = al_nth(0, S2),
    CurIr = xa_be_leaf_ub_irred_count(Ref2),
    Maxb = xa_be_leaf_ub_max_blks(),
    OverBail = (xa_be_leaf_ub_count_bails(Ref2, maps:get("order", Ref2, nil), 0) >= 96),
    Stalled = ((R >= 3) andalso
        (CurIr > Maxb) andalso
        (al_wrap((4 * al_wrap((PrevIr - CurIr)))) < al_wrap((PrevIr - Maxb)))),
    case (al_truthy(OverBail) orelse al_truthy(Stalled)) of
        true -> al_cons([Ref2, al_nth(1, S2), al_nth(2, S2), 0], R);
        false -> case ((not al_truthy(al_nth(2, S2))) orelse (R >= Cap) orelse (al_nth(3, S2) =< 0)) of
            true -> al_cons(S2, R);
            false -> xa_be_leaf_ub_rounds(S2, al_wrap((R + 1)), Cap, CurIr)
        end
    end.

%% Step 3d tail and Step 3e division work in the final round f: per-`ret` conversions, the uniform return type, the
%% untagging passes (R11p, R12, R13), guarded W2 injection (`R9g`) for un-witnessed divisions at `touched == false`,
%% `u32` stripping / witnessed `nz`, and dead-code removal.
xa_be_leaf_ub_finish(S, F, UsedNc) ->
    Sm = case ((al_nth(3, S) > 0) andalso
        (xa_list_len(maps:get("order", al_nth(0, S), nil)) > xa_be_leaf_ub_max_blks())) of
        true -> xa_be_leaf_ub_merge(S, F, 16);
        false -> S
    end,
    S0 = xa_be_leaf_ub_warm([xa_be_leaf_rw_dirty(al_put(al_nth(0, Sm), "round", F)), al_nth(1, Sm), nil, al_nth(3, Sm)]),
    S0r = [xa_be_leaf_rw_r6_seed(al_nth(0, S0)), al_nth(1, S0), al_nth(2, S0), al_nth(3, S0)],
    S1 = xa_be_leaf_ub_try_each_capped(
        S0r,
        F,
        r6,
        xa_be_leaf_ub_blks_by_top(al_nth(0, S0r), maps:get("order", al_nth(0, S0r), nil), "ret")
    ),
    S2 = xa_be_leaf_ub_try(S1, [F, r6final]),
    case al_truthy(maps:get("no-untag", al_nth(0, S2), nil)) of
        true -> xa_be_leaf_ub_finish_tail(S2, F);
        false -> case al_truthy(maps:get("no-loopraw", al_nth(0, S2), nil)) of
            true -> xa_be_leaf_ub_finish_pick(S2, xa_be_leaf_ub_untag(S2, F, nil), F, UsedNc);
            false -> xa_be_leaf_ub_finish_loopraw(S2, F, UsedNc)
        end
    end.

%% Final-round completion with the two untagging variants: the base variant (R11p, R12, R13) completed through
%% `xa-be-leaf-ub-finish-pick`, and the loop-raw variant (R11p, R14 raw loop carriers, R12g generalized distribution,
%% R13), carried past R14 only when R14 applied and completed only when its live cost could still win. The loop-raw
%% completion is kept only when it passes every completion check with no more bailout blocks and a loop-weighted
%% instruction cost (`xa-be-leaf-ub-cost`) lower by at least one loop instruction (16); otherwise the base result
%% stands, so code the new rules cannot clearly improve is unchanged. A kept loop-raw state carries the base state rb as
%% a fifth element, the base-variant result the drivers compare it against at machine level.
xa_be_leaf_ub_finish_loopraw(S2, F, UsedNc) ->
    S1p = xa_be_leaf_ub_untag_r11p(S2, F),
    case al_truthy(xa_be_leaf_ub_untag_idle_p(S2, S1p)) of
        true -> xa_be_leaf_ub_finish_tail(S2, F);
        false -> xa_be_leaf_ub_finish_variants(S2, S1p, F, UsedNc)
    end.

%% True when no untagging pass can fire on s2 (R11p applied nothing in s1p, and there are no R12, R13 or R14
%% candidates), so both variants would complete exactly as the tail on s2 (a search-side shortcut; the replay replays
%% the recorded steps).
xa_be_leaf_ub_untag_idle_p(S2, S1p) ->
    Ref = al_nth(0, S1p),
    ((al_nth(1, S1p) =:= al_nth(1, S2)) andalso
        al_null(xa_be_leaf_ub_r12_cands(Ref, maps:get("order", Ref, nil), nil, nil)) andalso
        al_null(xa_be_leaf_ub_iv8_cands(Ref, al_cdr(maps:get("order", Ref, nil)), nil)) andalso
        ((not al_truthy(xa_be_leaf_ub_back_edge_p(Ref))) orelse
            al_null(xa_be_leaf_ub_r14_cands(Ref, al_cdr(maps:get("order", Ref, nil)), nil)))).

%% True when some block reference targets a block at or before its source in block order (every CFG cycle has one).
xa_be_leaf_ub_back_edge_p(Ref) ->
    xa_be_leaf_ub_back_edge_ns(
        Ref,
        maps:get("order", Ref, nil),
        xa_be_leaf_ub_pos_map(maps:get("order", Ref, nil), 0, #{})
    ).

xa_be_leaf_ub_pos_map(Ns, K, M) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> M;
        false -> xa_be_leaf_ub_pos_map(al_cdr(Ns), al_wrap((K + 1)), al_put(M, al_car(Ns), K))
    end.

xa_be_leaf_ub_back_edge_ns(Ref, Ns, Pos) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_ub_back_rs(
            xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(Ref, al_car(Ns)))),
            maps:get(al_car(Ns), Pos, nil),
            Pos
        )) of
            true -> true;
            false -> xa_be_leaf_ub_back_edge_ns(Ref, al_cdr(Ns), Pos)
        end
    end.

xa_be_leaf_ub_back_rs(Rs, K, Pos) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> nil;
        false -> case (maps:is_key(al_nth(1, al_car(Rs)), Pos) andalso
            (maps:get(al_nth(1, al_car(Rs)), Pos, nil) =< K)) of
            true -> true;
            false -> xa_be_leaf_ub_back_rs(al_cdr(Rs), K, Pos)
        end
    end.

%% Both untagging variants after the shared R11p state s1p (see `xa-be-leaf-ub-finish-loopraw`).
xa_be_leaf_ub_finish_variants(S2, S1p, F, UsedNc) ->
    Rb = xa_be_leaf_ub_finish_pick(S2, xa_be_leaf_ub_untag_rest(S1p, S2, F, nil), F, UsedNc),
    Sa = xa_be_leaf_ub_untag_rest(S1p, S2, F, true),
    case ((not al_truthy(xa_be_leaf_ub_rule_in_p(al_nth(1, Sa), r14))) orelse
        (al_wrap((xa_be_leaf_ub_live_cost(al_nth(0, Sa)) + 16)) > xa_be_leaf_ub_cost(al_nth(0, Rb)))) of
        true -> Rb;
        false ->
            Ra = xa_be_leaf_ub_finish_tail(Sa, F),
            case (al_truthy(xa_be_leaf_ub_finish_ok_p(Ra, UsedNc)) andalso
                (xa_be_leaf_ub_count_bails(al_nth(0, Ra), maps:get("order", al_nth(0, Ra), nil), 0) =< xa_be_leaf_ub_count_bails(al_nth(0, Rb), maps:get("order", al_nth(0, Rb), nil), 0)) andalso
                (al_wrap((xa_be_leaf_ub_cost(al_nth(0, Ra)) + 16)) =< xa_be_leaf_ub_cost(al_nth(0, Rb)))) of
                true -> [al_nth(0, Ra), al_nth(1, Ra), al_nth(2, Ra), al_nth(3, Ra), Rb];
                false -> Rb
            end
    end.

%% Loop-weighted static instruction cost of ref: every code-emitting instruction counts 1, or 16 inside a block on a
%% CFG cycle (the dynamic count a loop-carried rewrite saves dominates the entry and exit code it adds).
xa_be_leaf_ub_cost(Ref) ->
    xa_be_leaf_ub_cost_ns(Ref, maps:get("order", Ref, nil), 0).

xa_be_leaf_ub_cost_ns(Ref, Ns, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Acc;
        false ->
            K = xa_be_leaf_ub_real_insts(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, al_car(Ns))), 0),
            xa_be_leaf_ub_cost_ns(
                Ref,
                al_cdr(Ns),
                al_wrap((Acc + case al_truthy(xa_be_leaf_ub_cyclic_p(Ref, al_car(Ns))) of
                    true -> al_wrap((16 * K));
                    false -> K
                end))
            )
    end.

%% Loop-weighted cost of the instructions of ref whose results are read (or that have no result), an estimate of the
%% cost after dead-code removal used to skip completing a loop-raw variant that cannot win.
xa_be_leaf_ub_live_cost(Ref) ->
    xa_be_leaf_ub_live_cost_ns(Ref, maps:get("order", Ref, nil), 0).

xa_be_leaf_ub_live_cost_ns(Ref, Ns, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Acc;
        false ->
            K = xa_be_leaf_ub_live_insts(Ref, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, al_car(Ns))), 0),
            xa_be_leaf_ub_live_cost_ns(
                Ref,
                al_cdr(Ns),
                al_wrap((Acc + case al_truthy(xa_be_leaf_ub_cyclic_p(Ref, al_car(Ns))) of
                    true -> al_wrap((16 * K));
                    false -> K
                end))
            )
    end.

xa_be_leaf_ub_live_insts(Ref, Is, N) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> N;
        false -> case (al_truthy(xa_be_x64_leaf_in_p(
                xa_be_leaf_rw_op(al_car(Is)),
                ["l.val.bits", "l.fix.word", "l.i64.to.ptr", "h.const"]
            )) orelse
            (al_truthy(xa_be_leaf_rw_d0(al_car(Is))) andalso
                al_truthy(xa_be_leaf_rw_pure_p(al_car(Is))) andalso
                (xa_be_leaf_rw_nuses(Ref, xa_be_leaf_rw_d0(al_car(Is))) =:= 0))) of
            true -> xa_be_leaf_ub_live_insts(Ref, al_cdr(Is), N);
            false -> xa_be_leaf_ub_live_insts(Ref, al_cdr(Is), al_wrap((N + 1)))
        end
    end.

%% Number of instructions of is that emit machine code (`l.val.bits`, `l.fix.word`, `l.i64.to.ptr` and `h.const` are
%% representation views or folded immediates and cost nothing).
xa_be_leaf_ub_real_insts(Is, N) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> N;
        false -> case al_truthy(xa_be_x64_leaf_in_p(
            xa_be_leaf_rw_op(al_car(Is)),
            ["l.val.bits", "l.fix.word", "l.i64.to.ptr", "h.const"]
        )) of
            true -> xa_be_leaf_ub_real_insts(al_cdr(Is), N);
            false -> xa_be_leaf_ub_real_insts(al_cdr(Is), al_wrap((N + 1)))
        end
    end.

%% True when block bn reaches itself through CFG successors (a visited-set walk).
xa_be_leaf_ub_cyclic_p(Ref, Bn) ->
    xa_be_leaf_ub_reach_p(Ref, Bn, xa_be_leaf_ub_succs(Ref, Bn), #{}).

xa_be_leaf_ub_reach_p(Ref, Target, Work, Seen) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> nil;
        false -> case (al_car(Work) =:= Target) of
            true -> true;
            false -> case maps:is_key(al_car(Work), Seen) of
                true -> xa_be_leaf_ub_reach_p(Ref, Target, al_cdr(Work), Seen);
                false -> xa_be_leaf_ub_reach_p(
                    Ref,
                    Target,
                    xa_append_fast(xa_be_leaf_ub_succs(Ref, al_car(Work)), al_cdr(Work)),
                    al_put(Seen, al_car(Work), true)
                )
            end
        end
    end.

xa_be_leaf_ub_succs(Ref, Bn) ->
    xa_be_leaf_ub_succ_names(
        xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(Ref, Bn))),
        nil
    ).

xa_be_leaf_ub_succ_names(Rs, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Acc;
        false -> xa_be_leaf_ub_succ_names(al_cdr(Rs), al_cons(al_nth(1, al_car(Rs)), Acc))
    end.

%% Completion of the final round from the pre-untag state s2 and its untagged successor s2u: the tail on s2u when no
%% untagging step applied or its result passes every completion check, else the tail on s2 (the result without
%% untagging, so untagging never turns a qualifying clone into a decline). When the untagged result is Tier 2 through
%% an R9g bailout, the result without untagging wins if it has no bailout at all (a strictly better tier).
xa_be_leaf_ub_finish_pick(S2, S2u, F, UsedNc) ->
    R = xa_be_leaf_ub_finish_tail(S2u, F),
    case (al_nth(1, S2u) =:= al_nth(1, S2)) of
        true -> R;
        false -> case (not al_truthy(xa_be_leaf_ub_finish_ok_p(R, UsedNc))) of
            true -> xa_be_leaf_ub_finish_tail(S2, F);
            false -> case al_truthy(xa_be_leaf_ub_r9g_bail_p(R)) of
                true -> xa_be_leaf_ub_finish_better(S2, R, F, UsedNc);
                false -> R
            end
        end
    end.

%% True when finished state r holds a `(trap "leaf_bail")` block and its script an R9g step (untagging may have cost a
%% division witness, so the clone without untagging can be Tier 1 where r is Tier 2).
xa_be_leaf_ub_r9g_bail_p(R) ->
    case al_truthy(xa_be_leaf_ub_rule_in_p(al_nth(1, R), r9g)) of
        true ->
            (xa_be_leaf_ub_count_bails(al_nth(0, R), maps:get("order", al_nth(0, R), nil), 0) > 0);
        false -> nil
    end.

%% The completion without untagging when it passes every check with no bailout block (a strictly better tier than the
%% untagged r), else r.
xa_be_leaf_ub_finish_better(S2, R, F, UsedNc) ->
    R0 = xa_be_leaf_ub_finish_tail(S2, F),
    case (al_truthy(xa_be_leaf_ub_finish_ok_p(R0, UsedNc)) andalso
        (xa_be_leaf_ub_count_bails(al_nth(0, R0), maps:get("order", al_nth(0, R0), nil), 0) =:= 0)) of
        true -> R0;
        false -> R
    end.

%% Final-round tail after the untagging passes: guarded W2 injection (`R9g`) and witnessed `nz` / `u32` stripping
%% (`R9`) on the final untagged IR, then dead-code and dead-parameter removal.
xa_be_leaf_ub_finish_tail(S2, F) ->
    S2g = xa_be_leaf_ub_try_each(
        xa_be_leaf_ub_warm(S2),
        F,
        r9g,
        xa_be_leaf_ub_insts_where(
            al_nth(0, S2),
            maps:get("order", al_nth(0, S2), nil),
            ["l.sdiv", "l.srem", "l.udiv", "l.urem"],
            nil,
            nil
        )
    ),
    S2w = xa_be_leaf_ub_warm(S2g),
    S3 = xa_be_leaf_ub_try_each(
        S2w,
        F,
        r9,
        xa_be_leaf_ub_insts_where(
            al_nth(0, S2w),
            maps:get("order", al_nth(0, S2w), nil),
            ["l.sdiv", "l.srem", "l.udiv", "l.urem"],
            nil,
            nil
        )
    ),
    S4 = xa_be_leaf_ub_dce(S3, F, 128),
    xa_be_leaf_ub_try_dps(
        S4,
        F,
        xa_be_leaf_ub_dead_params(al_nth(0, S4), al_cdr(maps:get("order", al_nth(0, S4), nil)), nil)
    ).

%% True when finished search state s passes the completion checks of `xa-be-leaf-ub-search-data` (budget left, block
%% cap, R8nc profitability when used-nc, re-derived final obligations, clone size cap).
xa_be_leaf_ub_finish_ok_p(S, UsedNc) ->
    Ref = al_nth(0, S),
    case (al_nth(3, S) > 0) of
        true ->
            case (xa_list_len(maps:get("order", Ref, nil)) =< xa_be_leaf_ub_max_blks()) of
                true ->
                    case ((not al_truthy(UsedNc)) orelse al_truthy(xa_be_leaf_ub_r8nc_profitable_p(Ref))) of
                        true ->
                            case al_truthy(xa_be_leaf_ub_final_ok_p(Ref)) of
                                true ->
                                    xa_be_leaf_ub_size_ok_p(xa_be_leaf_ub_mk_unpriv(Ref));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Untagging passes of the final round f, after R6final and before R9g/R9 so division witnesses are computed on the
%% untagged IR: R11p raw `c-ptr` carriers, R12 shift-pair cancellation to a fixpoint, R13 scaled induction-variable
%% descale. They draw on their own attempt counter (the global budget is restored afterwards), and
%% `xa-be-leaf-ub-finish` falls back to the tail without them when the untagged completion fails any check, so they
%% never turn a qualifying clone into a decline.
xa_be_leaf_ub_untag(S, F, G) ->
    xa_be_leaf_ub_untag_rest(xa_be_leaf_ub_untag_r11p(S, F), S, F, G).

%% The R11p transactions of the untagging passes (shared by both variants of `xa-be-leaf-ub-finish-loopraw`).
xa_be_leaf_ub_untag_r11p(S, F) ->
    xa_be_leaf_ub_try_each(
        S,
        F,
        r11p,
        xa_be_leaf_ub_ptr_params(al_nth(0, S), maps:get("params", al_nth(0, S), nil), nil)
    ).

%% The untagging passes after R11p (state s1p) on the pre-untag state s. The loop-raw variant (g) stops right after
%% R14 when R14 applied nothing: its caller then discards it.
xa_be_leaf_ub_untag_rest(S1p, S, F, G) ->
    C14 = case (al_truthy(G) andalso al_truthy(xa_be_leaf_ub_back_edge_p(al_nth(0, S1p)))) of
        true -> xa_be_leaf_ub_r14_cands(al_nth(0, S1p), al_cdr(maps:get("order", al_nth(0, S1p), nil)), nil);
        false -> nil
    end,
    S1 = case (C14 =:= nil orelse C14 =:= []) of
        true -> S1p;
        false -> xa_be_leaf_ub_try_each(S1p, F, r14, C14)
    end,
    case (al_truthy(G) andalso (not al_truthy(xa_be_leaf_ub_rule_in_p(al_nth(1, S1), r14)))) of
        true -> [al_nth(0, S1), al_nth(1, S1), al_nth(2, S1), al_nth(3, S)];
        false ->
            S2 = xa_be_leaf_ub_r12_fix(
                S1,
                F,
                case al_truthy(G) of
                    true -> 8;
                    false -> 4
                end,
                G
            ),
            C13 = xa_be_leaf_ub_iv8_cands(al_nth(0, S2), al_cdr(maps:get("order", al_nth(0, S2), nil)), nil),
            S3 = case (C13 =:= nil orelse C13 =:= []) of
                true -> S2;
                false -> xa_be_leaf_ub_try_each_w(S2, F, r13, C13)
            end,
            [al_nth(0, S3), al_nth(1, S3), al_nth(2, S3), al_nth(3, S)]
    end.

%% `xa-be-leaf-ub-try-each` that warms the cached analysis before every attempt (a no-op unless the previous success
%% dirtied it), so a failed attempt never discards a freshly computed analysis and the next one recomputes it. The
%% analysis is computed on the same program state the validator's replay computes it on (failed attempts change
%% nothing), so search and replay decide identically.
xa_be_leaf_ub_try_each_w(S, Rnd, Rule, Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (al_nth(3, S) =< 0)) of
        true -> S;
        false ->
            xa_be_leaf_ub_try_each_w(
                xa_be_leaf_ub_try(xa_be_leaf_ub_warm(S), [Rnd, Rule, al_car(Xs)]),
                Rnd,
                Rule,
                al_cdr(Xs)
            )
    end.

%% `val` parameters of non-entry blocks (R14 seeds), block order.
xa_be_leaf_ub_r14_cands(Ref, Ns, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_ub_r14_cands(
                Ref,
                al_cdr(Ns),
                xa_be_leaf_ub_r14_ps(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(Ref, al_car(Ns))), Acc)
            )
    end.

xa_be_leaf_ub_r14_ps(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> case (al_str(xa_air_v_param_type(al_car(Ps))) =:= "val") of
            true -> xa_be_leaf_ub_r14_ps(al_cdr(Ps), al_cons(al_car(al_car(Ps)), Acc));
            false -> xa_be_leaf_ub_r14_ps(al_cdr(Ps), Acc)
        end
    end.

%% Function parameters still carrying `tagged-56-ptr` (R11p candidates), in parameter order.
xa_be_leaf_ub_ptr_params(Ref, Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case (maps:get(al_car(al_car(Ps)), maps:get("tags", Ref, nil), nil) =:= "tagged-56-ptr") of
            true -> xa_be_leaf_ub_ptr_params(Ref, al_cdr(Ps), al_cons(al_car(al_car(Ps)), Acc));
            false -> xa_be_leaf_ub_ptr_params(Ref, al_cdr(Ps), Acc)
        end
    end.

%% `i64` parameters of non-entry blocks read by some `(l.sar p (i 3))` (R13 seeds), block order.
xa_be_leaf_ub_iv8_cands(Ref, Ns, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_ub_iv8_cands(
                Ref,
                al_cdr(Ns),
                xa_be_leaf_ub_iv8_ps(Ref, xa_be_leaf_rb_params(xa_be_leaf_rw_blk(Ref, al_car(Ns))), Acc)
            )
    end.

xa_be_leaf_ub_iv8_ps(Ref, Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> case ((al_str(xa_air_v_param_type(al_car(Ps))) =:= "i64") andalso
            al_truthy(xa_be_leaf_ub_sar3_site_p(xa_be_leaf_rw_sites(Ref, al_car(al_car(Ps))), al_car(al_car(Ps))))) of
            true -> xa_be_leaf_ub_iv8_ps(Ref, al_cdr(Ps), al_cons(al_car(al_car(Ps)), Acc));
            false -> xa_be_leaf_ub_iv8_ps(Ref, al_cdr(Ps), Acc)
        end
    end.

xa_be_leaf_ub_sar3_site_p(Ss, N) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> nil;
        false -> case ((al_nth(1, al_car(Ss)) =:= inst) andalso
            (xa_be_leaf_rw_op(al_nth(2, al_car(Ss))) =:= "l.sar") andalso
            al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(al_nth(2, al_car(Ss)), 0), N)) andalso
            al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(al_nth(2, al_car(Ss)), 1), 3))) of
            true -> true;
            false -> xa_be_leaf_ub_sar3_site_p(al_cdr(Ss), N)
        end
    end.

%% True when some operand of os is an `l.sar` or `l.shr` result (an R12 mask-arm candidate).
xa_be_leaf_ub_r12_shr_read_p(Ref, Os) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Y = xa_be_leaf_rw_vname(al_car(Os)),
            case al_truthy(Y) of
                true ->
                    case xa_be_leaf_rw_dop(Ref, Y, "l.sar") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_be_leaf_rw_dop(Ref, Y, "l.shr")
                    end;
                false -> nil
            end
        end) of
            true -> true;
            false -> xa_be_leaf_ub_r12_shr_read_p(Ref, al_cdr(Os))
        end
    end.

%% R12 passes to a fixpoint (at most fuel passes), each over the candidates of the current ref; an R12g pass starts with
%% an explicit `R12w` analysis refresh (a script step, so the replay refreshes at the same point), because R12g's
%% distributions keep the cached analysis within a pass, and a g fixpoint that ends with an R12g step after its last
%% `R12w` (stopped by fuel or budget, or by a pass with no candidates) closes with one more `R12w`, budget or not, so the
%% later rules never read an analysis older than the last R12g step.
xa_be_leaf_ub_r12_fix(S, Rnd, Fuel, G) ->
    Cs = case (al_nth(3, S) =< 0) of
        true -> nil;
        false -> xa_be_leaf_ub_r12_cands(al_nth(0, S), maps:get("order", al_nth(0, S), nil), nil, G)
    end,
    S0 = case (al_truthy(G) andalso al_truthy(Cs)) of
        true -> xa_be_leaf_ub_try([al_nth(0, S), al_nth(1, S), nil, al_nth(3, S)], [Rnd, r12w]);
        false -> [al_nth(0, S), al_nth(1, S), nil, al_nth(3, S)]
    end,
    S1 = case (Cs =:= nil orelse Cs =:= []) of
        true -> S0;
        false ->
            xa_be_leaf_ub_try_each_w(
                [al_nth(0, S0), al_nth(1, S0), nil, al_nth(3, S0)],
                Rnd,
                case al_truthy(G) of
                    true -> r12g;
                    false -> r12
                end,
                Cs
            )
    end,
    case ((not al_truthy(al_nth(2, S1))) orelse (Fuel =< 1) orelse (al_nth(3, S1) =< 0)) of
        true ->
            S2 = case (al_truthy(G) andalso al_truthy(xa_be_leaf_ub_r12w_pending_p(al_nth(1, S1)))) of
                true -> xa_be_leaf_ub_r12w_close(S1, Rnd);
                false -> S1
            end,
            [
                al_nth(0, S2),
                al_nth(1, S2),
                case al_nth(2, S) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        al_nth(2, S1)
                end,
                al_nth(3, S2)
            ];
        false ->
            xa_be_leaf_ub_r12_fix(
                [al_nth(0, S1), al_nth(1, S1), true, al_nth(3, S1)],
                Rnd,
                al_wrap((Fuel - 1)),
                G
            )
    end.

%% True when script sc (newest step first) has an R12g step after its last R12w step: the cached analysis predates it.
xa_be_leaf_ub_r12w_pending_p(Sc) ->
    case (Sc =:= nil orelse Sc =:= []) of
        true -> nil;
        false -> case (al_nth(1, al_car(Sc)) =:= r12w) of
            true -> nil;
            false -> case (al_nth(1, al_car(Sc)) =:= r12g) of
                true -> true;
                false -> xa_be_leaf_ub_r12w_pending_p(al_cdr(Sc))
            end
        end
    end.

%% Close an R12g fixpoint with an `R12w` refresh step regardless of the remaining budget, through the shared step
%% dispatcher (R12w only marks the analysis dirty and cannot fail; the replay applies it at the same point).
xa_be_leaf_ub_r12w_close(S, Rnd) ->
    Step = [Rnd, r12w],
    [xa_be_leaf_ub_step(al_nth(0, S), Step), al_cons(Step, al_nth(1, S)), al_nth(2, S), al_nth(3, S)].

%% Destinations of `l.sar`/`l.shr`/`l.add`/`l.sub`/compare instructions reading a `(l.shl x (i a))` word and of `l.shl` instructions
%% reading a `(l.sar x (i a))` word, `a <= 3` (R12 candidates), block order.
xa_be_leaf_ub_r12_cands(Ref, Ns, Acc, G) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_ub_r12_cands(
                Ref,
                al_cdr(Ns),
                xa_be_leaf_ub_r12_is(Ref, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, al_car(Ns))), Acc, G),
                G
            )
    end.

xa_be_leaf_ub_r12_is(Ref, Is, Acc, G) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Acc;
        false -> case al_truthy(begin
            Op = xa_be_leaf_rw_op(al_car(Is)),
            case al_truthy(xa_be_leaf_rw_d0(al_car(Is))) of
                true ->
                    case case ((Op =:= "l.sar") orelse
                        (Op =:= "l.shr") orelse
                        (Op =:= "l.add") orelse
                        (Op =:= "l.sub") orelse
                        al_truthy(xa_be_leaf_iv_cmp_op_p(Op)) orelse
                        (al_truthy(G) andalso al_truthy(xa_be_x64_leaf_in_p(Op, ["l.and", "l.or", "l.xor"])))) of
                        true ->
                            xa_be_leaf_ub_r12_reads_p(Ref, xa_air_inst_args(al_car(Is)));
                        false -> nil
                    end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case case al_truthy(G) of
                                true ->
                                    case (Op =:= "l.and") of
                                        true ->
                                            xa_be_leaf_ub_r12_shr_read_p(Ref, xa_air_inst_args(al_car(Is)));
                                        false -> nil
                                    end;
                                false -> nil
                            end of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case (Op =:= "l.shl") of
                                        true ->
                                            xa_be_leaf_rw_sar_src(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(al_car(Is), 0)));
                                        false -> nil
                                    end
                            end
                    end;
                false -> nil
            end
        end) of
            true -> xa_be_leaf_ub_r12_is(Ref, al_cdr(Is), al_cons(xa_be_leaf_rw_d0(al_car(Is)), Acc), G);
            false -> xa_be_leaf_ub_r12_is(Ref, al_cdr(Is), Acc, G)
        end
    end.

xa_be_leaf_ub_r12_reads_p(Ref, Os) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_rw_shl_src(Ref, xa_be_leaf_rw_vname(al_car(Os)))) of
            true -> true;
            false -> xa_be_leaf_ub_r12_reads_p(Ref, al_cdr(Os))
        end
    end.

%% Audited AIR-L allowlist of unified leaf clones (Section 3.3): pure scalar ops, scalar FP, `ffi`-capable foreign
%% memory ops, carry/overflow, and division (destination `i64`). Every other opcode fails closed.
xa_be_leaf_ub_op_ok_p(Op) ->
    case xa_be_x64_leaf_air_op_ok_p(Op) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_be_x64_leaf_in_p(
                Op,
                [
                    "l.fadd",
                    "l.fsub",
                    "l.fmul",
                    "l.fdiv",
                    "l.fsqrt",
                    "l.ffloor",
                    "l.fceil",
                    "l.ftrunc",
                    "l.fmin",
                    "l.fmax",
                    "l.fcmp",
                    "l.cvt.f64.i64",
                    "l.bitcast",
                    "l.i64.to.ptr",
                    "l.load",
                    "l.loadx",
                    "l.store",
                    "l.storex",
                    "l.memcpy",
                    "l.cvt.f64.f32",
                    "l.cvt.f32.f64",
                    "l.umulh",
                    "l.mulh",
                    "l.add.c",
                    "l.sub.c",
                    "l.add.ovf",
                    "l.sub.ovf",
                    "l.mul.ovf",
                    "l.sdiv",
                    "l.srem",
                    "l.udiv",
                    "l.urem"
                ]
            )
    end.

%% True when operand o names a `ptr-raw` value (produced by `l.i64.to.ptr`).
xa_be_leaf_ub_ptr_p(Ref, O) ->
    (not al_null(xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(O), "l.i64.to.ptr"))).

%% Per-instruction obligation: allowlisted op; `h.const` only an in-range fixnum `val`; foreign memory on `ptr-raw`
%% bases with an admitted width; `l.memcpy` length `0 <= k <= 64`; `l.i64.to.ptr` carrying `("cap" "ffi")`; no residual
%% `"u32"` on a division; overflow/division destinations `i64`.
xa_be_leaf_ub_inst_ok_p(Ref, I) ->
    Op = xa_be_leaf_rw_op(I),
    A0 = xa_be_leaf_rw_arg(I, 0),
    As = xa_air_inst_args(I),
    case al_truthy(xa_be_leaf_ub_op_ok_p(Op)) of
        true ->
            case (Op =:= "h.const") of
                true -> case (xa_be_leaf_rw_dty(I) =:= "val") of
                    true ->
                        case (is_list(A0) andalso A0 =/= []) of
                            true ->
                                case (al_car(A0) =:= 'imm-i') of true -> xa_be_leaf_iv_fix_p(al_nth(1, A0)); false -> nil end;
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case ((Op =:= "l.load") orelse
                    (Op =:= "l.loadx") orelse
                    (Op =:= "l.store") orelse
                    (Op =:= "l.storex")) of
                    true -> case (is_list(A0) andalso A0 =/= []) of
                        true ->
                            case (al_car(A0) =:= 'imm-type') of
                                true ->
                                    case al_truthy(member(al_str(al_nth(1, A0)), ["i8", "i16", "i32", "i64", "f32", "f64"])) of
                                        true ->
                                            xa_be_leaf_ub_ptr_p(Ref, xa_be_leaf_rw_arg(I, 1));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case (Op =:= "l.memcpy") of
                        true -> case (xa_list_len(As) =:= 3) of
                            true ->
                                case al_truthy(xa_be_leaf_ub_ptr_p(Ref, al_nth(0, As))) of
                                    true ->
                                        case al_truthy(xa_be_leaf_ub_ptr_p(Ref, al_nth(1, As))) of
                                            true ->
                                                (al_pairp(al_nth(2, As)) andalso
                                                    (al_car(al_nth(2, As)) =:= 'imm-i') andalso
                                                    (al_nth(1, al_nth(2, As)) >= 0) andalso
                                                    (al_nth(1, al_nth(2, As)) =< 64));
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> case (Op =:= "l.i64.to.ptr") of
                            true -> C = xa_air_v_get_attr(xa_air_inst_attrs(I), "cap"),
                            case al_truthy(C) of true -> (al_str(al_cdr(C)) =:= "ffi"); false -> nil end;
                            false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ["l.sdiv", "l.srem", "l.udiv", "l.urem"])) of
                                true -> ((xa_be_leaf_rw_dty(I) =:= "i64") andalso
                                    al_null(xa_air_v_get_attr(xa_air_inst_attrs(I), "u32")));
                                false -> true
                            end
                        end
                    end
                end
            end;
        false -> nil
    end.

%% Every instruction of every block satisfies its obligation.
xa_be_leaf_ub_insts_ok_p(Ref, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_ub_is_ok_p(Ref, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, al_car(Ns))))) of
            true -> xa_be_leaf_ub_insts_ok_p(Ref, al_cdr(Ns));
            false -> nil
        end
    end.

xa_be_leaf_ub_is_ok_p(Ref, Is) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_ub_inst_ok_p(Ref, al_car(Is))) of
            true -> xa_be_leaf_ub_is_ok_p(Ref, al_cdr(Is));
            false -> nil
        end
    end.

%% Terminator obligation: `jump`, `br`, `switch`, `ret`, or `(trap "leaf_bail")` with zero extra operands at
%% `touched-effect == false` (Step 3f: no surviving `call.rt`/`tailcall`/other trap anywhere).
xa_be_leaf_ub_terms_ok_p(Ref, Ns, Tch) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> true;
        false -> case al_truthy(begin
            B = xa_be_leaf_rw_blk(Ref, al_car(Ns)),
            Op = xa_be_leaf_rw_top(B),
            case member(Op, ["jump", "br", "switch", "ret"]) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(B))) of
                        true ->
                            (not maps:is_key(al_car(Ns), Tch));
                        false -> nil
                    end
            end
        end) of
            true -> xa_be_leaf_ub_terms_ok_p(Ref, al_cdr(Ns), Tch);
            false -> nil
        end
    end.

%% Closed-sort obligation for every `val` value (instruction destinations and block/function parameters): it must be
%% `val-fx` (re-derived `Z` at its definition); any `val` with no sort (nil, BigInt, heap, boxes) declines.
xa_be_leaf_ub_vals_fx_p(Ref, An, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_ub_blk_vals_fx_p(Ref, An, al_car(Ns))) of
            true -> xa_be_leaf_ub_vals_fx_p(Ref, An, al_cdr(Ns));
            false -> nil
        end
    end.

xa_be_leaf_ub_blk_vals_fx_p(Ref, An, Bn) ->
    B = xa_be_leaf_rw_blk(Ref, Bn),
    case al_truthy(xa_be_leaf_ub_names_fx_p(An, Bn, xa_be_leaf_ub_val_names(xa_be_leaf_rb_params(B), nil))) of
        true ->
            xa_be_leaf_ub_names_fx_p(An, Bn, xa_be_leaf_ub_val_dsts(xa_be_leaf_rb_insts(B), nil));
        false -> nil
    end.

xa_be_leaf_ub_val_names(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> case (al_str(xa_air_v_param_type(al_car(Ps))) =:= "val") of
            true -> xa_be_leaf_ub_val_names(al_cdr(Ps), al_cons(al_car(al_car(Ps)), Acc));
            false -> xa_be_leaf_ub_val_names(al_cdr(Ps), Acc)
        end
    end.

xa_be_leaf_ub_val_dsts(Is, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Acc;
        false -> xa_be_leaf_ub_val_dsts(al_cdr(Is), xa_be_leaf_ub_val_names(xa_air_inst_dsts(al_car(Is)), Acc))
    end.

xa_be_leaf_ub_names_fx_p(An, Bn, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_iv_z(xa_be_leaf_rw_av(An, Bn, [var, al_car(Ns)]))) of
            true -> xa_be_leaf_ub_names_fx_p(An, Bn, al_cdr(Ns));
            false -> nil
        end
    end.

%% Representation tags are final and agree with the parameter carriers: `val` for `tagged-*`/`raw-i32`/`raw-u32`,
%% `i64` for `raw-u64-mod`/`raw-bool`/`raw-ptr56`, `f64` for `raw-f64`.
xa_be_leaf_ub_tags_ok_p(Ref, Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_truthy(begin
            Tg = maps:get(al_car(al_car(Ps)), maps:get("tags", Ref, nil), nil),
            Ty = al_str(xa_air_v_param_type(al_car(Ps))),
            case al_truthy(member(Tg, ["tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-i32", "raw-u32"])) of
                true -> (Ty =:= "val");
                false -> case al_truthy(member(Tg, ["raw-u64-mod", "raw-bool", "raw-ptr56"])) of
                    true -> (Ty =:= "i64");
                    false -> case (Tg =:= "raw-f64") of
                        true -> (Ty =:= "f64");
                        false -> nil
                    end
                end
            end
        end) of
            true -> xa_be_leaf_ub_tags_ok_p(Ref, al_cdr(Ps));
            false -> nil
        end
    end.

%% True when ref contains a `(trap "leaf_bail")`.
xa_be_leaf_ub_has_bail_p(Ref, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(Ref, al_car(Ns))))) of
            true -> true;
            false -> xa_be_leaf_ub_has_bail_p(Ref, al_cdr(Ns))
        end
    end.

%% True when some instruction of ref is `l.i64.to.ptr`.
xa_be_leaf_ub_has_i2p_p(Ref) ->
    al_pairp(xa_be_leaf_ub_insts_where(Ref, maps:get("order", Ref, nil), ["l.i64.to.ptr"], nil, nil)).

%% Re-derived final obligations on ref (shared by the unboxer and the validator): the final post-fixpoint exists,
%% tags and carriers agree, every instruction and terminator is admitted (Step 3f), every `val` is `val-fx`, the
%% return type is the uniform type, and `(caps ffi)` covers every `l.i64.to.ptr`.
xa_be_leaf_ub_final_ok_p(Ref) ->
    Ra = xa_be_leaf_rw_an(Ref),
    Ref1 = al_car(Ra),
    An = al_cdr(Ra),
    Ns = maps:get("order", Ref1, nil),
    case (not (An =:= fail)) of
        true ->
            case al_truthy(xa_be_leaf_ub_tags_ok_p(Ref1, maps:get("params", Ref1, nil))) of
                true ->
                    case (maps:get("rets", Ref1, nil) =:= [xa_be_leaf_rw_uniform_ret(maps:get("cret", Ref1, nil))]) of
                        true ->
                            case al_truthy(xa_be_leaf_ub_insts_ok_p(Ref1, Ns)) of
                                true ->
                                    case al_truthy(xa_be_leaf_ub_terms_ok_p(Ref1, Ns, xa_be_leaf_rw_touched(Ref1))) of
                                        true ->
                                            case al_truthy(xa_be_leaf_ub_vals_fx_p(Ref1, An, Ns)) of
                                                true ->
                                                    case (not al_truthy(xa_be_leaf_ub_has_i2p_p(Ref1))) of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            xa_air_cap_allowed_p(
                                                                xa_air_cap_bit("ffi"),
                                                                begin
                                                                    C = maps:get("caps", Ref1, nil),
                                                                    case (C =:= nil orelse C =:= []) of
                                                                        true -> 0;
                                                                        false -> C
                                                                    end
                                                                end
                                                            )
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

%% Used effect mask of AIR function f (body ops plus the loop `div` bit, as `xa-air-v-check-caps-and-effects`).
xa_be_leaf_ub_used_eff(F) ->
    Blks = xa_air_fn_blocks(F),
    Res = xa_air_v_caps_eff_blks(
        Blks,
        0,
        xa_air_v_nblks(Blks),
        nil,
        xa_air_fn_caps(F),
        #{},
        xa_air_fn_name(F),
        0,
        nil
    ),
    Cfg = xa_be_leaf_iv_cfg(F),
    Rpo = case (Cfg =:= fail) of
        true -> nil;
        false -> xa_be_leaf_iv_rpo(Cfg)
    end,
    Pos = xa_be_leaf_iv_rpo_pos(Rpo, 0, #{}),
    LoopP = case (not (Cfg =:= fail)) of true -> xa_be_leaf_ub_retreat_p(Cfg, Rpo, Pos); false -> nil end,
    (al_car(Res) bor case (al_truthy(LoopP) andalso al_null(xa_air_v_has_attr_p(xa_air_fn_attrs(F), "total"))) of
    true -> 64;
    false -> 0
end).

xa_be_leaf_ub_retreat_p(Cfg, Rpo, Pos) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_ub_retreat_rs(xa_be_leaf_iv_succs(Cfg, al_car(Rpo)), al_car(Rpo), Pos)) of
            true -> true;
            false -> xa_be_leaf_ub_retreat_p(Cfg, al_cdr(Rpo), Pos)
        end
    end.

xa_be_leaf_ub_retreat_rs(Rs, B, Pos) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> nil;
        false -> case (maps:get(al_nth(1, al_car(Rs)), Pos, nil) =< maps:get(B, Pos, nil)) of
            true -> true;
            false -> xa_be_leaf_ub_retreat_rs(al_cdr(Rs), B, Pos)
        end
    end.

%% Build the unprivileged clone function from ref: recomputed `used-eff`, caps verbatim, fn-pre attributes, and NO
%% `"no-tc"` / `"noguard"`.
xa_be_leaf_ub_mk_unpriv(Ref) ->
    F0 = xa_be_leaf_rw_to_fn(Ref),
    Ue = xa_be_leaf_ub_used_eff(F0),
    xa_air_mk_fn(
        xa_air_fn_name(F0),
        xa_air_fn_params(F0),
        xa_air_fn_rets(F0),
        Ue,
        xa_air_fn_caps(F0),
        xa_air_fn_blocks(F0),
        xa_air_fn_valtbl(F0),
        xa_air_fn_valord(F0),
        xa_air_fn_blkidx(F0),
        xa_air_fn_attrs(F0)
    ).

%% Comparable form of an instruction: destinations, op, operands, attributes (facts and source spans excluded).
xa_be_leaf_ub_inst_key(I) ->
    [xa_air_inst_dsts(I), al_str(xa_air_inst_op(I)), xa_air_inst_args(I), xa_air_inst_attrs(I)].

xa_be_leaf_ub_term_key(Tm) ->
    [al_str(xa_air_term_op(Tm)), xa_air_term_args(Tm)].

xa_be_leaf_ub_insts_key(Is, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_ub_insts_key(
                Is,
                al_wrap((I + 1)),
                N,
                al_cons(xa_be_leaf_ub_inst_key(xa_air_v_inst_at(Is, I)), Acc)
            )
    end.

xa_be_leaf_ub_blk_key(B) ->
    [
        xa_air_blk_name(B),
        xa_air_blk_params(B),
        xa_be_leaf_ub_insts_key(xa_air_blk_insts(B), 0, xa_air_v_ninsts(xa_air_blk_insts(B)), nil),
        xa_be_leaf_ub_term_key(xa_air_blk_term(B)),
        xa_air_blk_attrs(B)
    ].

xa_be_leaf_ub_blks_key(Bs, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_ub_blks_key(
                Bs,
                al_wrap((I + 1)),
                N,
                al_cons(xa_be_leaf_ub_blk_key(xa_air_v_blk_at(Bs, I)), Acc)
            )
    end.

%% Exact equality of two AIR functions in name, parameters, return types, function attributes, `used-eff`, caps, and
%% every block (labels, block parameters, ordered instructions with operands and attributes, terminators).
xa_be_leaf_ub_fn_equal_p(A, B) ->
    case (al_str(xa_air_fn_name(A)) =:= al_str(xa_air_fn_name(B))) of
        true ->
            case (xa_air_fn_params(A) =:= xa_air_fn_params(B)) of
                true ->
                    case (xa_air_fn_rets(A) =:= xa_air_fn_rets(B)) of
                        true ->
                            case (xa_air_fn_attrs(A) =:= xa_air_fn_attrs(B)) of
                                true ->
                                    case (xa_air_fn_effects(A) =:= xa_air_fn_effects(B)) of
                                        true ->
                                            case (xa_air_fn_caps(A) =:= xa_air_fn_caps(B)) of
                                                true ->
                                                    begin
                                                        Ba = xa_air_fn_blocks(A),
                                                        Bb = xa_air_fn_blocks(B),
                                                        ((xa_air_v_nblks(Ba) =:= xa_air_v_nblks(Bb)) andalso
                                                            (xa_be_leaf_ub_blks_key(Ba, 0, xa_air_v_nblks(Ba), nil) =:= xa_be_leaf_ub_blks_key(Bb, 0, xa_air_v_nblks(Bb), nil)))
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

%% Effect trace of a block: in-order `(op . dst)` of its allocation, memory, TC, call, division, and FP instructions.
xa_be_leaf_ub_effects(Is, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Ins = xa_air_v_inst_at(Is, I),
            xa_be_leaf_ub_effects(
                Is,
                al_wrap((I + 1)),
                N,
                case al_truthy(xa_be_leaf_rw_effect_op_p(xa_be_leaf_rw_op(Ins))) of
                    true -> al_cons(al_cons(xa_be_leaf_rw_op(Ins), xa_be_leaf_rw_d0(Ins)), Acc);
                    false -> Acc
                end
            )
    end.

%% Suffix non-nil destination names of effect list es with sfx (preserving destination-less stores verbatim).
xa_be_leaf_ub_eff_sfx(Es, Sfx, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_ub_eff_sfx(
                al_cdr(Es),
                Sfx,
                al_cons(al_cons(al_car(al_car(Es)), case al_truthy(al_cdr(al_car(Es))) of
                    true -> (al_cdr(al_car(Es)) ++ Sfx);
                    false -> nil
                end), Acc)
            )
    end.

%% Seed expected effect map `bn -> effects(bn)` from fn-pre blocks.
xa_be_leaf_ub_eff_init(Bs, I, N, Em) ->
    case (I >= N) of
        true -> Em;
        false ->
            B = xa_air_v_blk_at(Bs, I),
            xa_be_leaf_ub_eff_init(
                Bs,
                al_wrap((I + 1)),
                N,
                al_put(Em, xa_air_blk_name(B), xa_be_leaf_ub_effects(xa_air_blk_insts(B), 0, xa_air_v_ninsts(xa_air_blk_insts(B)), nil))
            )
    end.

%% Duplicate origin effect trace into each R0 split copy with its suffix.
xa_be_leaf_ub_eff_r0(Orig, Copies, Base, Em) ->
    case (Copies =:= nil orelse Copies =:= []) of
        true -> Em;
        false ->
            C = al_car(Copies),
            Sfx = al_sub(C, al_len(Orig), al_len(C)),
            xa_be_leaf_ub_eff_r0(
                Orig,
                al_cdr(Copies),
                Base,
                al_put(Em, C, xa_be_leaf_ub_eff_sfx(Base, Sfx, nil))
            )
    end.

%% Replay chronological (oldest-first) log entries onto `(em . r8)` in O((|log| + total_split_copies) * max_blk_eff)
%% (plus constant work per entry/copy when traces are empty; each `R0` entry fans out across all split copies in that
%% entry, and the 4096-inst pre-unbox cap bounds input instructions rather than total copied trace volume): tracks exact
%% ordered effects per block across R0 splits, R8 bailouts, R10m merges, fresh R6 blocks, and 4-tuple deletions;
%% returns 'fail if any merge or deletion misses a block/effect.
xa_be_leaf_ub_eff_replay(Es, Em, R8) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> al_cons(Em, R8);
        false ->
            E = al_car(Es),
            Tag = case (is_list(E) andalso E =/= []) of
                true -> al_nth(0, E);
                false -> nil
            end,
            case ((Tag =:= r0) andalso al_pairp(al_nth(2, E))) of
                true -> case (not maps:is_key(al_nth(1, E), Em)) of
                    true -> fail;
                    false ->
                        xa_be_leaf_ub_eff_replay(
                            al_cdr(Es),
                            maps:remove(al_nth(1, E), xa_be_leaf_ub_eff_r0(al_nth(1, E), al_nth(2, E), maps:get(al_nth(1, E), Em, nil), Em)),
                            R8
                        )
                end;
                false -> case (((Tag =:= r0) andalso (al_nth(2, E) =:= bail)) orelse (Tag =:= r6ok)) of
                    true -> xa_be_leaf_ub_eff_replay(al_cdr(Es), al_put(Em, al_nth(1, E), nil), R8);
                    false -> case (Tag =:= r8) of
                        true -> xa_be_leaf_ub_eff_replay(al_cdr(Es), al_put(Em, al_nth(1, E), nil), al_put(R8, al_nth(1, E), true));
                        false -> case (Tag =:= r10m) of
                            true -> case ((not maps:is_key(al_nth(1, E), Em)) orelse (not maps:is_key(al_nth(2, E), Em))) of
                                true -> fail;
                                false ->
                                    xa_be_leaf_ub_eff_replay(
                                        al_cdr(Es),
                                        maps:remove(al_nth(2, E), al_put(Em, al_nth(1, E), xa_append_fast(maps:get(al_nth(1, E), Em, nil), maps:get(al_nth(2, E), Em, nil)))),
                                        R8
                                    )
                            end;
                            false -> case (Tag =:= r5u64add) of
                                true -> Bn = case al_pairp(al_cdr(E)) of
                                    true -> al_nth(1, E);
                                    false -> nil
                                end,
                                case (not ((xa_list_len(E) =:= 5) andalso
                                    ((al_nth(3, E) =:= "l.urem") orelse (al_nth(3, E) =:= "l.udiv")) andalso
                                    (al_nth(4, E) =:= add) andalso
                                    maps:is_key(Bn, Em))) of
                                    true -> fail;
                                    false ->
                                        xa_be_leaf_ub_eff_replay(
                                            al_cdr(Es),
                                            al_put(Em, Bn, xa_append_fast(maps:get(Bn, Em, nil), [al_cons(al_nth(3, E), al_nth(2, E))])),
                                            R8
                                        )
                                end;
                                false -> case (Tag =:= r9g) of
                                    true -> Dbn = al_nth(1, E),
                                    Okn = al_nth(2, E),
                                    Bln = al_nth(3, E),
                                    Dn = al_nth(4, E),
                                    Sp = case (maps:is_key(Dbn, Em) andalso (not maps:is_key(Okn, Em)) andalso (not maps:is_key(Bln, Em))) of
                                        true -> xa_be_leaf_ub_eff_split(maps:get(Dbn, Em, nil), Dn, nil);
                                        false -> nil
                                    end,
                                    case (Sp =:= nil orelse Sp =:= []) of
                                        true -> fail;
                                        false ->
                                            xa_be_leaf_ub_eff_replay(
                                                al_cdr(Es),
                                                al_put(al_put(al_put(Em, Dbn, al_car(Sp)), Okn, al_cdr(Sp)), Bln, nil),
                                                al_put(R8, Bln, true)
                                            )
                                    end;
                                    false -> case ((is_list(E) andalso E =/= []) andalso
                                        (xa_list_len(E) =:= 4) andalso
                                        al_truthy(xa_be_leaf_rw_effect_op_p(al_nth(3, E)))) of
                                        true -> Bn_1 = al_nth(1, E),
                                        It = al_cons(al_nth(3, E), al_nth(2, E)),
                                        case ((not maps:is_key(Bn_1, Em)) orelse (not al_truthy(member(It, maps:get(Bn_1, Em, nil))))) of
                                            true -> fail;
                                            false ->
                                                xa_be_leaf_ub_eff_replay(
                                                    al_cdr(Es),
                                                    al_put(Em, Bn_1, xa_be_leaf_rw_list_rm(maps:get(Bn_1, Em, nil), It)),
                                                    R8
                                                )
                                        end;
                                        false -> xa_be_leaf_ub_eff_replay(al_cdr(Es), Em, R8)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Complete, ordered effect accounting (Section 3.4 (b)), checked independently of the appliers: replays the log
%% chronologically over `fn-pre`'s per-block effect traces (handling R0 splits, R8 bailouts, R10m merges, and every
%% logged footprint deletion) and requires every surviving clone block to match its exact ordered effect list.
xa_be_leaf_ub_effects_ok_p(FnPre, Lfn, Log) ->
    Pb = xa_air_fn_blocks(FnPre),
    Em0 = xa_be_leaf_ub_eff_init(Pb, 0, xa_air_v_nblks(Pb), #{}),
    Rep = xa_be_leaf_ub_eff_replay(lists:reverse(Log), Em0, #{}),
    Lb = xa_air_fn_blocks(Lfn),
    case (Rep =:= fail) of
        true -> nil;
        false -> xa_be_leaf_ub_effects_chk(al_car(Rep), al_cdr(Rep), Lb, 0, xa_air_v_nblks(Lb))
    end.

xa_be_leaf_ub_blk_index(Bs, I, M) ->
    case (I >= xa_air_v_nblks(Bs)) of
        true -> M;
        false ->
            xa_be_leaf_ub_blk_index(
                Bs,
                al_wrap((I + 1)),
                al_put(M, xa_air_blk_name(xa_air_v_blk_at(Bs, I)), xa_air_v_blk_at(Bs, I))
            )
    end.

xa_be_leaf_ub_effects_chk(Em, R8, Lb, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            B = xa_air_v_blk_at(Lb, I),
            Bn = xa_air_blk_name(B),
            Le = xa_be_leaf_ub_effects(xa_air_blk_insts(B), 0, xa_air_v_ninsts(xa_air_blk_insts(B)), nil),
            case maps:is_key(Bn, Em) of
                true ->
                    case (maps:get(Bn, Em, nil) =:= Le) of
                        true ->
                            case ((not maps:is_key(Bn, R8)) orelse al_truthy(xa_be_leaf_rw_bail_term_p(xa_air_blk_term(B)))) of
                                true ->
                                    xa_be_leaf_ub_effects_chk(Em, R8, Lb, al_wrap((I + 1)), N);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Split effect list `es` at the first `(op . dn)` entry: returns `(pre . post)` or nil.
xa_be_leaf_ub_eff_split(Es, Dn, Pre) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> nil;
        false -> case (al_cdr(al_car(Es)) =:= Dn) of
            true -> al_cons(lists:reverse(Pre), Es);
            false -> xa_be_leaf_ub_eff_split(al_cdr(Es), Dn, al_cons(al_car(Es), Pre))
        end
    end.

%% Single O(|log|) pass building `(mm rm r0s r8m)` maps for O(N + |log|) exit accounting.
xa_be_leaf_ub_exit_maps(Es, Mm, Rm, R0s, R8m) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> [Mm, Rm, R0s, R8m];
        false ->
            E = al_car(Es),
            Tag = case (is_list(E) andalso E =/= []) of
                true -> al_nth(0, E);
                false -> nil
            end,
            case (Tag =:= r10m) of
                true -> xa_be_leaf_ub_exit_maps(al_cdr(Es), al_put(Mm, al_nth(2, E), al_nth(1, E)), Rm, R0s, R8m);
                false -> case (Tag =:= r9g) of
                    true -> xa_be_leaf_ub_exit_maps(
                        al_cdr(Es),
                        al_put(Mm, al_nth(1, E), al_nth(2, E)),
                        Rm,
                        R0s,
                        al_put(R8m, al_nth(3, E), true)
                    );
                    false -> case (Tag =:= prune) of
                        true -> xa_be_leaf_ub_exit_maps(al_cdr(Es), Mm, al_put(Rm, al_nth(1, E), true), R0s, R8m);
                        false -> case ((Tag =:= r0) andalso al_pairp(al_nth(2, E))) of
                            true -> xa_be_leaf_ub_exit_maps(
                                al_cdr(Es),
                                Mm,
                                al_put(Rm, al_nth(1, E), true),
                                al_put(R0s, al_nth(1, E), true),
                                R8m
                            );
                            false -> case (Tag =:= r8) of
                                true -> xa_be_leaf_ub_exit_maps(al_cdr(Es), Mm, Rm, R0s, al_put(R8m, al_nth(1, E), true));
                                false -> xa_be_leaf_ub_exit_maps(al_cdr(Es), Mm, Rm, R0s, R8m)
                            end
                        end
                    end
                end
            end
    end.

%% Follow R10m owner chain with path-compression memoization (`(owner . memo1)`), bounded at 1024 hops.
xa_be_leaf_ub_owner_memo(Mm, Memo, Bn) ->
    case maps:is_key(Bn, Memo) of
        true -> al_cons(maps:get(Bn, Memo, nil), Memo);
        false -> xa_be_leaf_ub_owner_walk(Mm, Memo, Bn, nil, 1024)
    end.

xa_be_leaf_ub_owner_walk(Mm, Memo, Cur, Trail, Fuel) ->
    case maps:is_key(Cur, Memo) of
        true -> al_cons(maps:get(Cur, Memo, nil), xa_be_leaf_ub_memo_fill(Memo, Trail, maps:get(Cur, Memo, nil)));
        false -> case (Fuel =< 0) of
            true -> al_cons(Cur, Memo);
            false -> case (not maps:is_key(Cur, Mm)) of
                true -> al_cons(Cur, xa_be_leaf_ub_memo_fill(Memo, al_cons(Cur, Trail), Cur));
                false -> xa_be_leaf_ub_owner_walk(Mm, Memo, maps:get(Cur, Mm, nil), al_cons(Cur, Trail), al_wrap((Fuel - 1)))
            end
        end
    end.

xa_be_leaf_ub_memo_fill(Memo, Trail, Root) ->
    case (Trail =:= nil orelse Trail =:= []) of
        true -> Memo;
        false -> xa_be_leaf_ub_memo_fill(al_put(Memo, al_car(Trail), Root), al_cdr(Trail), Root)
    end.

%% Exit accounting (Section 3.4 (b)), O(N + |log|): every `ret` / `trap` exit block of fn-pre appears in the clone
%% in the same (or R10m-merged owning) block (`ret` stays `ret` or becomes R6 `br`; `trap` becomes R8
%% `(trap "leaf_bail")`), or the log proves its block removed; non-exit blocks skip owner walks.
xa_be_leaf_ub_exits_ok_p(FnPre, Lfn, Log) ->
    Ems = xa_be_leaf_ub_exit_maps(lists:reverse(Log), #{}, #{}, #{}, #{}),
    xa_be_leaf_ub_exits_blks(
        xa_air_fn_blocks(FnPre),
        0,
        xa_be_leaf_ub_blk_index(xa_air_fn_blocks(Lfn), 0, #{}),
        al_nth(0, Ems),
        al_nth(1, Ems),
        al_nth(2, Ems),
        al_nth(3, Ems),
        #{}
    ).

xa_be_leaf_ub_exits_blks(Bs, I, Lm, Mm, Rm, R0s, R8m, Memo) ->
    case (I >= xa_air_v_nblks(Bs)) of
        true -> true;
        false ->
            B = xa_air_v_blk_at(Bs, I),
            Op = al_str(xa_air_term_op(xa_air_blk_term(B))),
            case (not ((Op =:= "ret") orelse (Op =:= "trap"))) of
                true -> xa_be_leaf_ub_exits_blks(Bs, al_wrap((I + 1)), Lm, Mm, Rm, R0s, R8m, Memo);
                false ->
                    Bn = xa_air_blk_name(B),
                    Om = xa_be_leaf_ub_owner_memo(Mm, Memo, Bn),
                    Ow = al_car(Om),
                    Memo1 = al_cdr(Om),
                    C = case maps:is_key(Ow, Lm) of
                        true -> maps:get(Ow, Lm, nil);
                        false -> nil
                    end,
                    Cop = case al_truthy(C) of
                        true -> al_str(xa_air_term_op(xa_air_blk_term(C)));
                        false -> ""
                    end,
                    case al_truthy(case (C =:= nil orelse C =:= []) of
                        true -> (maps:is_key(Bn, Rm) orelse maps:is_key(Ow, Rm) orelse maps:is_key(Bn, R0s));
                        false -> case (Op =:= "ret") of
                            true -> case (Cop =:= "ret") of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case (Cop =:= "br") of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            case al_truthy(xa_be_leaf_rw_bail_term_p(xa_air_blk_term(C))) of
                                                true ->
                                                    maps:is_key(Ow, R8m);
                                                false -> nil
                                            end
                                    end
                            end;
                            false -> case al_truthy(xa_be_leaf_rw_bail_term_p(xa_air_blk_term(C))) of
                                true ->
                                    case maps:is_key(Ow, R8m) of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            xa_be_leaf_rw_bail_term_p(xa_air_blk_term(B))
                                    end;
                                false -> nil
                            end
                        end
                    end) of
                        true ->
                            xa_be_leaf_ub_exits_blks(Bs, al_wrap((I + 1)), Lm, Mm, Rm, R0s, R8m, Memo1);
                        false -> nil
                    end
            end
    end.

%% Replay script steps from ref, returning the final ref or 'fail at the first step that fails to re-prove.
xa_be_leaf_ub_replay(Ref, Steps) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> Ref;
        false -> R = xa_be_leaf_ub_step(Ref, al_car(Steps)),
        case (R =:= fail) of
            true -> fail;
            false -> xa_be_leaf_ub_replay(R, al_cdr(Steps))
        end
    end.

%% Build packed module static-data descriptor `#(leaf-mod-data v-data-map bigs-map)` from `(xa-air-mod-data lmod)`
%% for pre-unbox AIR verification and R1b constant-BigInt folding (unprivileged only; malformed data returns nil).
xa_be_leaf_mod_data_pack(ModData) ->
    case (ModData =:= nil orelse ModData =:= []) of
        true -> nil;
        false ->
            Vr = xa_air_v_build_data_map_opts(ModData, #{}, nil, nil),
            case (not al_null(al_cdr(Vr))) of
                true -> nil;
                false -> al_vec(['leaf-mod-data', al_car(Vr), xa_be_leaf_mod_bigs(ModData, #{})])
            end
    end.

xa_be_leaf_mod_bigs(Ds, M) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> M;
        false ->
            D = al_car(Ds),
            Lbl = al_str(al_nth(0, D)),
            Kind = al_str(al_nth(1, D)),
            Pl = case (al_pairp(al_cdr(D)) andalso al_pairp(al_cdr(al_cdr(D)))) of
                true -> al_nth(2, D);
                false -> nil
            end,
            xa_be_leaf_mod_bigs(
                al_cdr(Ds),
                case ((Kind =:= "bigint") andalso
                    is_number(Pl) andalso
                    (not is_float(Pl)) andalso
                    (not al_truthy(xa_be_leaf_iv_fix_p(Pl)))) of
                    true -> al_put(M, Lbl, Pl);
                    false -> M
                end
            )
    end.

xa_be_leaf_md_vdm(Md) ->
    case ((is_tuple(Md) andalso element(1, Md) =:= al_vec) andalso
        (al_len(Md) =:= 3) andalso
        (al_at(Md, 0) =:= 'leaf-mod-data')) of
        true -> al_at(Md, 1);
        false -> #{}
    end.

xa_be_leaf_md_bigs(Md) ->
    case ((is_tuple(Md) andalso element(1, Md) =:= al_vec) andalso
        (al_len(Md) =:= 3) andalso
        (al_at(Md, 0) =:= 'leaf-mod-data')) of
        true -> al_at(Md, 2);
        false -> #{}
    end.

%% Extract packed module data from leaf index `idx` (under symbol key `'xa-leaf-mod-data`), or nil.
xa_be_leaf_idx_mod_data(Idx) ->
    case (is_map(Idx) andalso maps:is_key('xa-leaf-mod-data', Idx)) of
        true -> maps:get('xa-leaf-mod-data', Idx, nil);
        false -> nil
    end.

%% Translation validator with optional packed module data `mdata`, returning final replay state `ref` or nil.
xa_be_leaf_ub_verify_fn_ref_data(FnPre, LfnUnpriv, Cps, Cret, Script, Mdata) ->
    xa_be_leaf_ub_verify_fn_ref_from(FnPre, LfnUnpriv, Cps, Cret, Script, Mdata, nil).

%% The same, with pre `(k . ref-k)` (or nil) the replay of script's first k steps from fn-pre, computed once and shared by
%% two scripts with that common prefix (replay is a pure function of the steps, so replaying the rest from ref-k is
%% the replay of the whole script).
xa_be_leaf_ub_verify_fn_ref_from(FnPre, LfnUnpriv, Cps, Cret, Script, Mdata, Pre) ->
    Ref = case (not (al_truthy(xa_be_leaf_ub_pre_size_ok_p(FnPre)) andalso
        al_truthy(xa_be_leaf_ub_size_ok_p(LfnUnpriv)))) of
        true -> fail;
        false -> case (is_list(Pre) andalso Pre =/= []) of
            true -> case (al_cdr(Pre) =:= fail) of
                true -> fail;
                false -> xa_be_leaf_ub_replay(al_cdr(Pre), xa_be_leaf_ub_drop(Script, al_car(Pre)))
            end;
            false -> xa_be_leaf_ub_replay(xa_be_leaf_rw_of_fn_ex(FnPre, Cps, Cret, xa_be_leaf_md_bigs(Mdata)), Script)
        end
    end,
    case ((not (Ref =:= fail)) andalso
        (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(LfnUnpriv), "no-tc"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(LfnUnpriv), "noguard"))) andalso
        al_truthy(xa_be_leaf_ub_final_ok_p(Ref)) andalso
        al_truthy(begin
            Rf = xa_be_leaf_ub_mk_unpriv(Ref),
            De = begin
                E = xa_air_fn_effects(FnPre),
                case (E =:= nil orelse E =:= []) of
                    true -> 0;
                    false -> E
                end
            end,
            Allow = (De bor case al_truthy(xa_be_leaf_ub_has_bail_p(Ref, maps:get("order", Ref, nil))) of
            true -> 288;
            false -> 0
        end),
            Ue = xa_air_fn_effects(Rf),
            case ((Ue band Allow) =:= Ue) of
                true ->
                    case al_truthy(xa_be_leaf_ub_fn_equal_p(Rf, LfnUnpriv)) of
                        true ->
                            case al_truthy(xa_be_leaf_ub_effects_ok_p(FnPre, LfnUnpriv, maps:get("log", Ref, nil))) of
                                true ->
                                    xa_be_leaf_ub_exits_ok_p(FnPre, LfnUnpriv, maps:get("log", Ref, nil));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end)) of
        true -> Ref;
        false -> nil
    end.

%% Per-division witness table of clone f in AIR order (blocks, then instructions): one record `(name kind . val)` per AIR
%% division keyed by its SSA destination name (the identity the selector tags its MIR division with in a clone context),
%% with the validator's re-derived R9 witness `('w1 . u)` / `('w2 . sar-p)` from replay map nz, or `('none . nil)` for a
%% division without one (Section 3.4: the validator passes the MIR verifier, per division, the witness kind and the
%% expected copy-chain shape).
xa_be_leaf_ub_wits(F, Nz) ->
    xa_be_leaf_ub_wits_b(
        xa_air_fn_blocks(F),
        0,
        case (Nz =:= nil orelse Nz =:= []) of
            true -> #{};
            false -> Nz
        end,
        nil
    ).

xa_be_leaf_ub_wits_b(Bs, I, Nz, Acc) ->
    case (I >= xa_air_v_nblks(Bs)) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_ub_wits_b(
                Bs,
                al_wrap((I + 1)),
                Nz,
                xa_be_leaf_ub_wits_is(xa_air_blk_insts(xa_air_v_blk_at(Bs, I)), 0, Nz, Acc)
            )
    end.

xa_be_leaf_ub_wits_is(Is, K, Nz, Acc) ->
    case (K >= xa_air_v_ninsts(Is)) of
        true -> Acc;
        false ->
            Ins = xa_air_v_inst_at(Is, K),
            D = xa_be_leaf_rw_d0(Ins),
            xa_be_leaf_ub_wits_is(
                Is,
                al_wrap((K + 1)),
                Nz,
                case al_truthy(xa_be_x64_leaf_in_p(xa_be_leaf_rw_op(Ins), ["l.sdiv", "l.srem", "l.udiv", "l.urem"])) of
                    true ->
                        al_cons(al_cons(D, case (al_truthy(D) andalso maps:is_key(D, Nz) andalso al_pairp(maps:get(D, Nz, nil))) of
                    true -> maps:get(D, Nz, nil);
                    false -> [none]
                end), Acc);
                    false -> Acc
                end
            )
    end.

%% Verify an AIR function unprivileged through `xa-air-v-verify-fn-opts2` with data-map `dm` and `allow-leaf-bail-p`.
xa_be_leaf_ub_verify_air_dm_p(F, Dm, AllowLeafBailP) ->
    al_car(xa_air_v_verify_fn_opts2(
    F,
    nil,
    al_put(#{}, xa_air_fn_name(F), F),
    case is_map(Dm) of
        true -> Dm;
        false -> #{}
    end,
    nil,
    AllowLeafBailP
)).

%% Verify an AIR function unprivileged against empty data-map (soundness backstop guaranteeing zero `imm-data` survives
%% in `lfn-unpriv`; cold/dead static data in `fn-pre` pruned by R1/R8 or deleted by R10 is permitted before search).
xa_be_leaf_ub_verify_air_p(F, AllowLeafBailP) ->
    xa_be_leaf_ub_verify_air_dm_p(F, #{}, AllowLeafBailP).

%% Pre-unbox admission caps (paired with O(1) incremental def/use/pred index lookups, O(V + E) worklist touched
%% propagation after NON_PRE seed classification, indexed W2 witness lookup, and a `1024 + 12 * (blks + insts)`
%% applier-attempt cap; the cap bounds attempts, not per-attempt work such as R1/R8 CFG pruning) and tight post-unbox
%% emitted-clone caps (Section 6.3, enforced on `lfn-unpriv` after dead cold-block pruning, DCE, and R10m merging).
xa_be_leaf_ub_pre_max_blks() ->
    768.

xa_be_leaf_ub_pre_max_insts() ->
    4096.

xa_be_leaf_ub_max_blks() ->
    384.

xa_be_leaf_ub_max_insts() ->
    3072.

xa_be_leaf_ub_ninsts(Bs, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_be_leaf_ub_ninsts(
                Bs,
                al_wrap((I + 1)),
                N,
                al_wrap((Acc + xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(Bs, I)))))
            )
    end.

xa_be_leaf_ub_pre_size_ok_p(F) ->
    Bs = xa_air_fn_blocks(F),
    Nb = xa_air_v_nblks(Bs),
    ((Nb =< xa_be_leaf_ub_pre_max_blks()) andalso
        (xa_be_leaf_ub_ninsts(Bs, 0, Nb, 0) =< xa_be_leaf_ub_pre_max_insts())).

xa_be_leaf_ub_size_ok_p(F) ->
    Bs = xa_air_fn_blocks(F),
    Nb = xa_air_v_nblks(Bs),
    ((Nb =< xa_be_leaf_ub_max_blks()) andalso
        (xa_be_leaf_ub_ninsts(Bs, 0, Nb, 0) =< xa_be_leaf_ub_max_insts())).

%% True when every C parameter type and the C return type are in the unified leaf signature gate (Section 3.1).
xa_be_leaf_ub_sig_p(Cps, Cret) ->
    case al_truthy(xa_be_x64_leaf_in_p(Cret, ["i64", "int", "u64", "i32", "u32", "bool", "void", "f64"])) of
        true ->
            xa_be_leaf_ub_cps_ok_p(Cps);
        false -> nil
    end.

xa_be_leaf_ub_cps_ok_p(Cps) ->
    case (Cps =:= nil orelse Cps =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_x64_leaf_in_p(
            xa_be_x64_param_fty(al_car(Cps)),
            ["i64", "int", "u64", "c-ptr", "i32", "u32", "bool", "f64"]
        )) of
            true -> xa_be_leaf_ub_cps_ok_p(al_cdr(Cps));
            false -> nil
        end
    end.

%% Collect non-entry `touched == false` blocks still holding an irreducible instruction, non-bail trap, or a NON_PRE
%% instruction (such as an un-witnessed slow-path division) that strictly dominates a remaining irreducible block.
%% Deepest non-entry `touched == false` strict dominator of any `touched == true` irreducible block in `ibs` (avoids
%% bailing a live fast-path `l.alloc` when a sibling slow arm holds `touched == true` irreducible code).
xa_be_leaf_ub_r8nc_idom_scan(Ref, An, Ns, Tch, Ibs, Best) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true ->
            case al_truthy(Best) of
                true -> [Best];
                false -> nil
            end;
        false ->
            Bn = al_car(Ns),
            B = xa_be_leaf_rw_blk(Ref, Bn),
            Bi = xa_be_leaf_iv_bidx(An, Bn),
            Hit = case al_truthy(Bi) of
                true ->
                    case (not maps:is_key(Bn, Tch)) of
                        true ->
                            case (not al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(B)))) of
                                true ->
                                    xa_be_leaf_ub_dom_any_tch_p(Ref, An, maps:get("idom", An, nil), Bi, Tch, Ibs);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_be_leaf_ub_r8nc_idom_scan(
                Ref,
                An,
                al_cdr(Ns),
                Tch,
                Ibs,
                case al_truthy(Hit) of
                    true -> Bn;
                    false -> Best
                end
            )
    end.

xa_be_leaf_ub_dom_any_tch_p(Ref, An, Idom, Bi, Tch, Ibs) ->
    case (Ibs =:= nil orelse Ibs =:= []) of
        true -> nil;
        false ->
            Ti = al_car(Ibs),
            Tn = xa_air_blk_name(xa_air_v_blk_at(maps:get("blks", maps:get("cfg", An, nil), nil), Ti)),
            case (maps:is_key(Tn, Tch) andalso
                (not (Bi =:= Ti)) andalso
                al_truthy(xa_be_leaf_iv_dom_p(Idom, Bi, Ti))) of
                true -> true;
                false -> xa_be_leaf_ub_dom_any_tch_p(Ref, An, Idom, Bi, Tch, al_cdr(Ibs))
            end
    end.

xa_be_leaf_ub_r8nc_cands(Ref) ->
    Rt = xa_be_leaf_rw_touched_res(Ref),
    Ref1 = al_car(Rt),
    Tch = al_cdr(Rt),
    Ord = maps:get("order", Ref1, nil),
    Direct0 = case (is_list(Ord) andalso Ord =/= []) of
        true -> xa_be_leaf_ub_r8nc_scan(Ref1, al_cdr(Ord), Tch, nil);
        false -> nil
    end,
    NonDef = xa_be_leaf_ub_r8nc_nondef(Ref1, Direct0, nil),
    case (is_list(NonDef) andalso NonDef =/= []) of
        true -> al_cons(Ref1, NonDef);
        false ->
            Ra = xa_be_leaf_rw_an(Ref1),
            Ref2 = al_car(Ra),
            An = al_cdr(Ra),
            Ibs = case (An =:= fail) of
                true -> nil;
                false -> xa_be_leaf_ub_irred_bidxs(Ref2, An, al_cdr(Ord), nil)
            end,
            Doms = case (Ibs =:= nil orelse Ibs =:= []) of
                true -> nil;
                false -> xa_be_leaf_ub_r8nc_dom_scan(Ref2, An, al_cdr(Ord), Tch, Ibs, nil)
            end,
            Idoms = case ((is_list(Doms) andalso Doms =/= []) orelse (Ibs =:= nil orelse Ibs =:= [])) of
                true -> nil;
                false -> xa_be_leaf_ub_r8nc_idom_scan(Ref2, An, al_cdr(Ord), Tch, Ibs, nil)
            end,
            case (is_list(Doms) andalso Doms =/= []) of
                true -> al_cons(Ref2, Doms);
                false -> case (is_list(Idoms) andalso Idoms =/= []) of
                    true -> al_cons(Ref2, Idoms);
                    false -> case (is_list(Direct0) andalso Direct0 =/= []) of
                        true -> [Ref2 | [al_car(lists:reverse(Direct0))]];
                        false -> [Ref2]
                    end
                end
            end
    end.

xa_be_leaf_ub_r8nc_nondef(Ref, Bs, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = xa_be_leaf_rw_blk(Ref, al_car(Bs)),
            xa_be_leaf_ub_r8nc_nondef(
                Ref,
                al_cdr(Bs),
                case (al_truthy(B) andalso al_truthy(xa_be_leaf_ub_defer_r8_u64_p(Ref, B))) of
                    true -> Acc;
                    false -> al_cons(al_car(Bs), Acc)
                end
            )
    end.

xa_be_leaf_ub_r8nc_scan(Ref, Ns, Tch, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Bn = al_car(Ns),
            B = xa_be_leaf_rw_blk(Ref, Bn),
            Hit = case (not maps:is_key(Bn, Tch)) of
                true ->
                    case (not al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(B)))) of
                        true ->
                            xa_be_leaf_rw_has_irred_p(Ref, B);
                        false -> nil
                    end;
                false -> nil
            end,
            xa_be_leaf_ub_r8nc_scan(
                Ref,
                al_cdr(Ns),
                Tch,
                case al_truthy(Hit) of
                    true -> al_cons(Bn, Acc);
                    false -> Acc
                end
            )
    end.

xa_be_leaf_ub_irred_bidxs(Ref, An, Ns, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Acc;
        false ->
            Bn = al_car(Ns),
            B = xa_be_leaf_rw_blk(Ref, Bn),
            Bi = xa_be_leaf_iv_bidx(An, Bn),
            xa_be_leaf_ub_irred_bidxs(
                Ref,
                An,
                al_cdr(Ns),
                case (al_truthy(Bi) andalso al_truthy(xa_be_leaf_rw_has_irred_p(Ref, B))) of
                    true -> al_cons(Bi, Acc);
                    false -> Acc
                end
            )
    end.

xa_be_leaf_ub_dom_any_p(Idom, Bi, Ibs) ->
    case (Ibs =:= nil orelse Ibs =:= []) of
        true -> nil;
        false -> case ((not (Bi =:= al_car(Ibs))) andalso al_truthy(xa_be_leaf_iv_dom_p(Idom, Bi, al_car(Ibs)))) of
            true -> true;
            false -> xa_be_leaf_ub_dom_any_p(Idom, Bi, al_cdr(Ibs))
        end
    end.

xa_be_leaf_ub_r8nc_dom_scan(Ref, An, Ns, Tch, Ibs, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Bn = al_car(Ns),
            B = xa_be_leaf_rw_blk(Ref, Bn),
            Bi = xa_be_leaf_iv_bidx(An, Bn),
            Hit = case al_truthy(Bi) of
                true ->
                    case (not maps:is_key(Bn, Tch)) of
                        true ->
                            case (not al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(B)))) of
                                true ->
                                    case al_truthy(xa_be_leaf_rw_nonpre_blk_at_p(Ref, An, Bn, B)) of
                                        true ->
                                            xa_be_leaf_ub_dom_any_p(maps:get("idom", An, nil), Bi, Ibs);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_be_leaf_ub_r8nc_dom_scan(
                Ref,
                An,
                al_cdr(Ns),
                Tch,
                Ibs,
                case al_truthy(Hit) of
                    true -> al_cons(Bn, Acc);
                    false -> Acc
                end
            )
    end.

%% Late `R8nc` phase (up to `fuel` iterations): only runs after standard rounds stall with irreducible ops remaining;
%% bails irreducible `touched == false` slow arms and re-runs standard rounds to simplify newly single-pred joins.
xa_be_leaf_ub_r8nc_phase(S, R, Cap, Fuel, UsedP) ->
    Ref = al_nth(0, S),
    case ((Fuel =< 0) orelse
        (al_nth(3, S) =< 0) orelse
        (xa_list_len(maps:get("order", Ref, nil)) > 320) orelse
        al_truthy(xa_be_leaf_ub_insts_ok_p(Ref, maps:get("order", Ref, nil)))) of
        true -> [S, R, UsedP];
        false ->
            Rc = xa_be_leaf_ub_r8nc_cands(Ref),
            S0 = [al_car(Rc), al_nth(1, S), nil, al_nth(3, S)],
            Cs = al_cdr(Rc),
            case (Cs =:= nil orelse Cs =:= []) of
                true -> [S0, R, UsedP];
                false ->
                    R1 = al_wrap((R + 1)),
                    S1 = xa_be_leaf_ub_try_each(S0, R1, r8nc, Cs),
                    case (not al_truthy(al_nth(2, S1))) of
                        true -> [S1, R1, UsedP];
                        false ->
                            Rr = xa_be_leaf_ub_rounds(
                                S1,
                                al_wrap((R1 + 1)),
                                al_wrap((R1 + 16)),
                                xa_be_leaf_ub_irred_count(al_nth(0, S1))
                            ),
                            xa_be_leaf_ub_r8nc_phase(al_car(Rr), al_cdr(Rr), Cap, al_wrap((Fuel - 1)), true)
                    end
            end
    end.

%% Search-only profitability gate for `R8nc`-assisted clones: rejects degenerate error-only stubs that ONLY return
%% negative error constants/phis with zero foreign memory ops and zero non-negative fast-path returns.
xa_be_leaf_ub_r8nc_profitable_p(Ref) ->
    case xa_be_leaf_ub_has_mem_op_p(Ref, maps:get("order", Ref, nil)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                Ra = xa_be_leaf_rw_an(Ref),
                An = al_cdr(Ra),
                case (not (An =:= fail)) of
                    true ->
                        xa_be_leaf_ub_has_good_ret_p(al_car(Ra), An, maps:get("order", Ref, nil), nil);
                    false -> nil
                end
            end
    end.

xa_be_leaf_ub_has_mem_op_p(Ref, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_ub_is_mem_p(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, al_car(Ns))))) of
            true -> true;
            false -> xa_be_leaf_ub_has_mem_op_p(Ref, al_cdr(Ns))
        end
    end.

xa_be_leaf_ub_is_mem_p(Is) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_leaf_in_p(
            xa_be_leaf_rw_op(al_car(Is)),
            ["l.load", "l.loadx", "l.store", "l.storex", "l.memcpy"]
        )) of
            true -> true;
            false -> xa_be_leaf_ub_is_mem_p(al_cdr(Is))
        end
    end.

xa_be_leaf_ub_has_good_ret_p(Ref, An, Ns, SeenNonneg) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> (xa_list_len(SeenNonneg) >= 2);
        false ->
            Bn = al_car(Ns),
            B = xa_be_leaf_rw_blk(Ref, Bn),
            Ta = case (xa_be_leaf_rw_top(B) =:= "ret") of
                true -> xa_air_term_args(xa_be_leaf_rb_term(B));
                false -> nil
            end,
            O = case (is_list(Ta) andalso Ta =/= []) of
                true -> al_car(Ta);
                false -> nil
            end,
            case (O =:= nil orelse O =:= []) of
                true -> xa_be_leaf_ub_has_good_ret_p(Ref, An, al_cdr(Ns), SeenNonneg);
                false -> case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= var)) of
                    true -> case (xa_be_leaf_iv_hi(xa_be_leaf_rw_av(An, Bn, O)) >= 0) of
                        true -> true;
                        false -> xa_be_leaf_ub_has_good_ret_p(Ref, An, al_cdr(Ns), SeenNonneg)
                    end;
                    false -> case ((is_list(O) andalso O =/= []) andalso
                        (al_car(O) =:= 'imm-i') andalso
                        is_number(al_nth(1, O)) andalso
                        (al_nth(1, O) >= 0)) of
                        true -> xa_be_leaf_ub_has_good_ret_p(
                            Ref,
                            An,
                            al_cdr(Ns),
                            case al_truthy(member(al_nth(1, O), SeenNonneg)) of
                                true -> SeenNonneg;
                                false -> al_cons(al_nth(1, O), SeenNonneg)
                            end
                        );
                        false -> xa_be_leaf_ub_has_good_ret_p(Ref, An, al_cdr(Ns), SeenNonneg)
                    end
                end
            end
    end.

%% Run the unboxer search on fn-pre with optional packed module data `mdata`: `(lfn-unpriv script ref)` or nil.
xa_be_leaf_ub_search_data(FnPre, Cps, Cret, Mdata) ->
    xa_be_leaf_ub_search_data_opt(FnPre, Cps, Cret, Mdata, true).

%% The unboxer search with the untagging passes enabled only when untag-p: t tries both untagging variants, 'base
%% only the base variant (R11p, R12, R13, no loop-raw R14 / R12g), nil none.
xa_be_leaf_ub_search_data_opt(FnPre, Cps, Cret, Mdata, UntagP) ->
    Bs = xa_air_fn_blocks(FnPre),
    Nb0 = xa_air_v_nblks(Bs),
    Ni0 = xa_be_leaf_ub_ninsts(Bs, 0, Nb0, 0),
    Budget = al_wrap((1024 + al_wrap((12 * al_wrap((Nb0 + Ni0)))))),
    Ref0 = al_put(al_put(xa_be_leaf_rw_of_fn_ex(FnPre, Cps, Cret, xa_be_leaf_md_bigs(Mdata)), "no-untag", (not al_truthy(UntagP))), "no-loopraw", (UntagP =:= base)),
    S0 = xa_be_leaf_ub_phase0([Ref0, nil, nil, Budget]),
    Cap = xa_be_leaf_iv_min(64, al_wrap((xa_list_len(maps:get("order", al_nth(0, S0), nil)) + 8))),
    Rr0 = xa_be_leaf_ub_rounds(S0, 1, Cap, xa_be_leaf_ub_irred_count(al_nth(0, S0))),
    Nc = case ((al_nth(3, al_car(Rr0)) > 0) andalso
        (not al_truthy(xa_be_leaf_ub_insts_ok_p(al_nth(0, al_car(Rr0)), maps:get("order", al_nth(0, al_car(Rr0)), nil))))) of
        true -> xa_be_leaf_ub_r8nc_phase(al_car(Rr0), al_cdr(Rr0), Cap, 8, nil);
        false -> [al_car(Rr0), al_cdr(Rr0), nil]
    end,
    SNc = al_nth(0, Nc),
    RNc = al_nth(1, Nc),
    UsedNc = al_nth(2, Nc),
    Sm = case ((al_nth(3, SNc) > 0) andalso
        (xa_list_len(maps:get("order", al_nth(0, SNc), nil)) > xa_be_leaf_ub_max_blks())) of
        true -> xa_be_leaf_ub_merge(SNc, al_wrap((RNc + 1)), 16);
        false -> SNc
    end,
    S1 = case ((al_nth(3, Sm) =< 0) orelse
        (xa_list_len(maps:get("order", al_nth(0, Sm), nil)) > xa_be_leaf_ub_max_blks())) of
        true -> Sm;
        false -> xa_be_leaf_ub_finish(Sm, al_wrap((RNc + 2)), UsedNc)
    end,
    Out = xa_be_leaf_ub_search_out(S1, UsedNc),
    case (al_truthy(Out) andalso
        al_truthy(xa_be_leaf_ub_rule_in_p(al_nth(1, Out), r14)) andalso
        (xa_list_len(S1) > 4)) of
        true -> [al_nth(0, Out), al_nth(1, Out), al_nth(2, Out), xa_be_leaf_ub_search_out(al_nth(4, S1), UsedNc)];
        false -> Out
    end.

%% Final checks of a finished search state: `(u script ref)` or nil.
xa_be_leaf_ub_search_out(S1, UsedNc) ->
    Ref = al_nth(0, S1),
    case ((al_nth(3, S1) > 0) andalso
        (xa_list_len(maps:get("order", Ref, nil)) =< xa_be_leaf_ub_max_blks()) andalso
        ((not al_truthy(UsedNc)) orelse al_truthy(xa_be_leaf_ub_r8nc_profitable_p(Ref))) andalso
        al_truthy(xa_be_leaf_ub_final_ok_p(Ref))) of
        true ->
            U = xa_be_leaf_ub_mk_unpriv(Ref),
            case al_truthy(xa_be_leaf_ub_size_ok_p(U)) of
                true -> [U, lists:reverse(al_nth(1, S1)), Ref];
                false -> nil
            end;
        false -> nil
    end.

%% Unified AIR-L leaf pipeline (Section 3.1 Steps 2-4) with optional packed module data `mdata`:
%% returns `(lfn lfn-unpriv script tags wits)` with `lfn = lfn-unpriv + ("no-tc" "noguard")` and the tags and per-division
%% witnesses re-derived by the validator's replay, or nil to decline cleanly.
xa_be_leaf_unify_data(Fn, Cps, Cret, Mdata) ->
    xa_be_leaf_unify_data_opt(Fn, Cps, Cret, Mdata, true).

%% The unified pipeline with the untagging passes enabled only when untag-p (t, 'base or nil, as in
%% `xa-be-leaf-ub-search-data-opt`). A search whose clone the unprivileged verifier or the replay rejects is redone
%% with the base variant when it carried a loop-raw R14 step, and otherwise without untagging (the drivers likewise
%% retry when an untagged clone declines in the backend), so untagging never costs an export its leaf.
xa_be_leaf_unify_data_opt(Fn, Cps, Cret, Mdata, UntagP) ->
    case ((not al_truthy(xa_be_leaf_ub_sig_p(Cps, Cret))) orelse
        (not (xa_list_len(xa_air_fn_params(Fn)) =:= xa_list_len(Cps))) orelse
        (not al_truthy(xa_be_leaf_ub_pre_size_ok_p(Fn))) orelse
        (not al_truthy(xa_be_leaf_ub_verify_air_dm_p(Fn, xa_be_leaf_md_vdm(Mdata), nil)))) of
        true -> nil;
        false ->
            Sr = xa_be_leaf_ub_search_data_opt(Fn, Cps, Cret, Mdata, UntagP),
            Pre = case (al_truthy(Sr) andalso al_pairp(al_nth(3, Sr))) of
                true -> xa_be_leaf_ub_shared_pre(Fn, Cps, Cret, Mdata, al_nth(1, Sr), al_nth(1, al_nth(3, Sr)));
                false -> nil
            end,
            R = case al_truthy(Sr) of
                true -> xa_be_leaf_unify_check(Fn, Sr, Cps, Cret, Mdata, Pre);
                false -> nil
            end,
            case (is_list(R) andalso R =/= []) of
                true -> case al_truthy(al_nth(3, Sr)) of
                    true -> xa_append_fast(R, [xa_be_leaf_unify_check(Fn, al_nth(3, Sr), Cps, Cret, Mdata, Pre)]);
                    false -> R
                end;
                false -> case (R =:= bad) of
                    true -> nil;
                    false -> case (al_truthy(Sr) andalso
                        (UntagP =:= true) andalso
                        al_truthy(xa_be_leaf_ub_rule_in_p(al_nth(1, Sr), r14))) of
                        true -> xa_be_leaf_unify_data_opt(Fn, Cps, Cret, Mdata, base);
                        false -> case (al_truthy(Sr) andalso
                            al_truthy(UntagP) andalso
                            al_truthy(xa_be_leaf_ub_untag_script_p(al_nth(1, Sr)))) of
                            true -> xa_be_leaf_unify_data_opt(Fn, Cps, Cret, Mdata, nil);
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Shared prefix replay `(k . ref-k)` of scripts a and b: k their common prefix length and ref-k the replay of those
%% steps from fn ('fail when the prefix fails), so the loop-raw and base results each replay only their own suffix.
xa_be_leaf_ub_shared_pre(Fn, Cps, Cret, Mdata, A, B) ->
    K = xa_be_leaf_ub_common_len(A, B, 0),
    al_cons(K, xa_be_leaf_ub_replay_n(xa_be_leaf_rw_of_fn_ex(Fn, Cps, Cret, xa_be_leaf_md_bigs(Mdata)), A, K)).

%% Length of the common prefix of step lists a and b.
xa_be_leaf_ub_common_len(A, B, K) ->
    case ((is_list(A) andalso A =/= []) andalso
        (is_list(B) andalso B =/= []) andalso
        (al_car(A) =:= al_car(B))) of
        true -> xa_be_leaf_ub_common_len(al_cdr(A), al_cdr(B), al_wrap((K + 1)));
        false -> K
    end.

%% Replay the first n steps of steps on ref: the resulting ref, or 'fail.
xa_be_leaf_ub_replay_n(Ref, Steps, N) ->
    case ((N =< 0) orelse (Steps =:= nil orelse Steps =:= [])) of
        true -> Ref;
        false -> R = xa_be_leaf_ub_step(Ref, al_car(Steps)),
        case (R =:= fail) of
            true -> fail;
            false -> xa_be_leaf_ub_replay_n(R, al_cdr(Steps), al_wrap((N - 1)))
        end
    end.

%% steps without its first n elements.
xa_be_leaf_ub_drop(Steps, N) ->
    case ((N =< 0) orelse (Steps =:= nil orelse Steps =:= [])) of
        true -> Steps;
        false -> xa_be_leaf_ub_drop(al_cdr(Steps), al_wrap((N - 1)))
    end.

%% Verify and replay one search result sr `(u script ref ...)`: `(lfn u script tags wits)`, nil when the unprivileged
%% verifier or the replay rejects it, or 'bad when only the final attribute check fails. pre is the shared prefix
%% replay of `xa-be-leaf-ub-verify-fn-ref-from` (or nil).
xa_be_leaf_unify_check(Fn, Sr, Cps, Cret, Mdata, Pre) ->
    Vref = case (al_truthy(Sr) andalso al_truthy(xa_be_leaf_ub_verify_air_p(al_nth(0, Sr), true))) of
        true -> xa_be_leaf_ub_verify_fn_ref_from(Fn, al_nth(0, Sr), Cps, Cret, al_nth(1, Sr), Mdata, Pre);
        false -> nil
    end,
    case (Vref =:= nil orelse Vref =:= []) of
        true -> nil;
        false ->
            U = al_nth(0, Sr),
            Lfn = xa_air_mk_fn(
                xa_air_fn_name(U),
                xa_air_fn_params(U),
                xa_air_fn_rets(U),
                xa_air_fn_effects(U),
                xa_air_fn_caps(U),
                xa_air_fn_blocks(U),
                xa_air_fn_valtbl(U),
                xa_air_fn_valord(U),
                xa_air_fn_blkidx(U),
                xa_append_fast(xa_air_fn_attrs(U), ["no-tc", "noguard"])
            ),
            case al_truthy(xa_be_leaf_ub_attrs_delta_p(Lfn, U)) of
                true ->
                    [
                        Lfn,
                        U,
                        al_nth(1, Sr),
                        maps:get("tags", Vref, nil),
                        xa_be_leaf_ub_wits(U, maps:get("nz", Vref, nil))
                    ];
                false -> bad
            end
    end.

xa_be_leaf_unify(Fn, Cps, Cret) ->
    xa_be_leaf_unify_data(Fn, Cps, Cret, nil).

%% `lfn` differs from `lfn-unpriv` in exactly the two function attributes `"no-tc"` and `"noguard"` and nothing else.
xa_be_leaf_ub_attrs_delta_p(Lfn, U) ->
    ((xa_air_fn_attrs(Lfn) =:= xa_append_fast(xa_air_fn_attrs(U), ["no-tc", "noguard"])) andalso
        (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(U), "no-tc"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(U), "noguard"))) andalso
        (xa_air_fn_params(Lfn) =:= xa_air_fn_params(U)) andalso
        (xa_air_fn_rets(Lfn) =:= xa_air_fn_rets(U)) andalso
        (xa_air_fn_blocks(Lfn) =:= xa_air_fn_blocks(U)) andalso
        (xa_air_fn_effects(Lfn) =:= xa_air_fn_effects(U)) andalso
        (xa_air_fn_caps(Lfn) =:= xa_air_fn_caps(U))).

%% True when AIR function f contains a `(trap "leaf_bail")` terminator.
xa_be_leaf_fn_has_bail_p(F) ->
    xa_be_leaf_fn_bail_blks(xa_air_fn_blocks(F), 0).

xa_be_leaf_fn_bail_blks(Bs, I) ->
    case (I >= xa_air_v_nblks(Bs)) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_rw_bail_term_p(xa_air_blk_term(xa_air_v_blk_at(Bs, I)))) of
            true -> true;
            false -> xa_be_leaf_fn_bail_blks(Bs, al_wrap((I + 1)))
        end
    end.

%% Representation tags of the C parameters in order, from the unified result's tag map.
xa_be_leaf_ub_tag_list(Fps, M) ->
    xa_be_leaf_ub_tag_list_acc(Fps, M, nil).

xa_be_leaf_ub_tag_list_acc(Fps, M, Acc) ->
    case (Fps =:= nil orelse Fps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_ub_tag_list_acc(
                al_cdr(Fps),
                M,
                al_cons(maps:get(xa_air_v_param_name(al_car(Fps)), M, nil), Acc)
            )
    end.

%% Backend entry: the unified clone `(lfn . tags)` (tags in C parameter order) of export fn, or nil. These f64 entries
%% compile one clone with no machine-level variant choice, so they use the base untagging variant.
xa_be_leaf_unbox_air_tags(Fn, Params, RetTy) ->
    R = xa_be_leaf_unify_data_opt(Fn, Params, RetTy, nil, base),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> al_cons(al_nth(0, R), xa_be_leaf_ub_tag_list(xa_air_fn_params(Fn), al_nth(3, R)))
    end.

%% Unified AIR-L leaf pipeline with optional Wave 4A-2 helper splicing (Section 3.1 Step 2) and module static data:
%% when fn contains direct module-local calls/tailcalls, splices the acyclic helper DAG from fn-map into `fn-pre`
%% first, then runs Step 3-4.
xa_be_leaf_unify_mod_data(Fn, FnMap, Cps, Cret, Mdata) ->
    xa_be_leaf_unify_mod_data_opt(Fn, FnMap, Cps, Cret, Mdata, true).

%% The same with the untagging passes enabled only when untag-p.
xa_be_leaf_unify_mod_data_opt(Fn, FnMap, Cps, Cret, Mdata, UntagP) ->
    FnPre = xa_be_leaf_splice_helpers(Fn, FnMap),
    case (FnPre =:= nil orelse FnPre =:= []) of
        true -> nil;
        false -> xa_be_leaf_unify_data_opt(FnPre, Cps, Cret, Mdata, UntagP)
    end.

%% Backend entry of the unified clone drivers with optional helper splicing and module static data: `(lfn tags wits)` or nil.
xa_be_leaf_unbox_air_wits_mod_data(Fn, FnMap, Params, RetTy, Mdata) ->
    xa_be_leaf_unbox_air_wits_mod_data_opt(Fn, FnMap, Params, RetTy, Mdata, true).

%% The same with the untagging passes enabled only when untag-p: `(lfn tags wits retry)`, retry non-nil when the
%% replayed script applied an untagging step (R11p, R12, R13), so a backend decline of this clone is retried without
%% them (a clone that qualifies is never compiled twice); retry is 'r9g when the script also has a guarded W2 injection
%% (R9g), the one way untagging can add a bailout and so turn a Tier-1 clone into a Tier-2 one, and 'loopraw when it
%% has a loop-raw R14 step, so the driver also compiles the base variant and keeps the better machine code.
xa_be_leaf_unbox_air_wits_mod_data_opt(Fn, FnMap, Params, RetTy, Mdata, UntagP) ->
    R = xa_be_leaf_unify_mod_data_opt(Fn, FnMap, Params, RetTy, Mdata, UntagP),
    xa_be_leaf_unbox_wits_of(Fn, R).

%% Driver view `(lfn tags wits retry [base])` of a unified result r (nil passes through); base is the driver view of the
%% base-variant result r carries as its sixth element, when present.
xa_be_leaf_unbox_wits_of(Fn, R) ->
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false ->
            xa_append_fast(
                xa_be_leaf_unbox_wits_1(Fn, R),
                case al_pairp(al_nth(5, R)) of
                    true -> [xa_be_leaf_unbox_wits_1(Fn, al_nth(5, R))];
                    false -> nil
                end
            )
    end.

%% Driver view `(lfn tags wits retry)` of one unified result r.
xa_be_leaf_unbox_wits_1(Fn, R) ->
    [
        al_nth(0, R),
        xa_be_leaf_ub_tag_list(xa_air_fn_params(Fn), al_nth(3, R)),
        al_nth(4, R),
        case (not al_truthy(xa_be_leaf_ub_untag_script_p(al_nth(2, R)))) of
            true -> nil;
            false -> case al_truthy(xa_be_leaf_ub_rule_in_p(al_nth(2, R), r14)) of
                true -> loopraw;
                false -> case al_truthy(xa_be_leaf_ub_rule_in_p(al_nth(2, R), r9g)) of
                    true -> r9g;
                    false -> true
                end
            end
        end
    ].

%% Retry marker of a driver attempt on driver view u: `('loopraw . base-view)` for a loop-raw clone (base-view the
%% precomputed base-variant view, or nil to recompute it), else u's retry (nil, t or 'r9g).
xa_be_leaf_u_retry(U) ->
    case (not (is_list(U) andalso U =/= [])) of
        true -> nil;
        false -> case (al_nth(3, U) =:= loopraw) of
            true -> al_cons(loopraw, al_nth(4, U));
            false -> al_nth(3, U)
        end
    end.

%% True when retry marker m names a loop-raw clone.
xa_be_leaf_loopraw_retry_p(M) ->
    ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= loopraw)).

%% Machine-level choice between a loop-raw clone a and the base-variant clone b (each `#(leaf-clone fast desc tier
%% ...)`, or a non-vector for a decline): a only when it is a clone of no higher tier whose fast body has a strictly
%% lower loop-weighted machine cost (`xa-be-leaf-mc-cost`), so the loop-raw variant never makes an export worse.
%% Target td with the test-only `"leaf-force-loopraw"` tag keeps any loop-raw clone a (live tests of rejected clones).
xa_be_leaf_pick_loopraw_td(A, B, Td) ->
    case ((is_tuple(A) andalso element(1, A) =:= al_vec) andalso
        (is_list(Td) andalso Td =/= []) andalso
        al_truthy(xa_tgt_impl_has_p(al_nth(7, Td), "leaf-force-loopraw"))) of
        true -> A;
        false -> xa_be_leaf_pick_loopraw(A, B)
    end.

xa_be_leaf_pick_loopraw(A, B) ->
    case (not (is_tuple(A) andalso element(1, A) =:= al_vec)) of
        true -> B;
        false -> case (not (is_tuple(B) andalso element(1, B) =:= al_vec)) of
            true -> A;
            false -> case ((al_at(A, 3) =< al_at(B, 3)) andalso
                (xa_be_leaf_mc_cost(al_at(A, 1)) < xa_be_leaf_mc_cost(al_at(B, 1)))) of
                true -> A;
                false -> B
            end
        end
    end.

%% Loop-weighted machine cost of a fast body (x86-64 or AArch64 instruction list): every instruction counts 1 and 16
%% inside a loop, a span from a label to a later branch back to it (labels are `(0 name)` or `(lbl name)` items).
xa_be_leaf_mc_cost(Is) ->
    V = xa_air_list_to_vec(Is),
    xa_be_leaf_mc_cost_at(V, 0, al_len(V), xa_be_leaf_mc_loops(V, 0, al_len(V), #{}, nil), 0).

%% True when instruction x is a label item.
xa_be_leaf_mc_lbl_p(X) ->
    ((is_list(X) andalso X =/= []) andalso
        ((al_car(X) =:= 0) orelse (al_car(X) =:= lbl)) andalso
        al_pairp(al_cdr(X)) andalso
        is_list(al_nth(1, X))).

%% Loop spans `(start . end)` of v: a non-label item at i whose last operand names a label already seen at j < i.
xa_be_leaf_mc_loops(V, I, N, Seen, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            X = al_at(V, I),
            Lp = xa_be_leaf_mc_lbl_p(X),
            Tl = case ((is_list(X) andalso X =/= []) andalso (not al_truthy(Lp))) of
                true -> xa_be_leaf_mc_last(X);
                false -> nil
            end,
            J = case is_list(Tl) of
                true -> maps:get(Tl, Seen, nil);
                false -> nil
            end,
            xa_be_leaf_mc_loops(
                V,
                al_wrap((I + 1)),
                N,
                case al_truthy(Lp) of
                    true -> al_put(Seen, al_nth(1, X), I);
                    false -> Seen
                end,
                case (J =:= nil orelse J =:= []) of
                    true -> Acc;
                    false -> al_cons(al_cons(J, I), Acc)
                end
            )
    end.

%% Last element of list x.
xa_be_leaf_mc_last(X) ->
    case al_null(al_cdr(X)) of
        true -> al_car(X);
        false -> xa_be_leaf_mc_last(al_cdr(X))
    end.

%% Sum of item costs of v from i: labels 0, items inside a loop span 16, others 1.
xa_be_leaf_mc_cost_at(V, I, N, Spans, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_be_leaf_mc_cost_at(
                V,
                al_wrap((I + 1)),
                N,
                Spans,
                al_wrap((Acc + case al_truthy(xa_be_leaf_mc_lbl_p(al_at(V, I))) of
                    true -> 0;
                    false -> case al_truthy(xa_be_leaf_mc_in_span_p(I, Spans)) of
                        true -> 16;
                        false -> 1
                    end
                end))
            )
    end.

%% True when position i lies in one of spans.
xa_be_leaf_mc_in_span_p(I, Spans) ->
    case (Spans =:= nil orelse Spans =:= []) of
        true -> nil;
        false -> case ((I >= al_car(al_car(Spans))) andalso (I =< al_cdr(al_car(Spans)))) of
            true -> true;
            false -> xa_be_leaf_mc_in_span_p(I, al_cdr(Spans))
        end
    end.

%% True when script sc holds a step of rule.
xa_be_leaf_ub_rule_in_p(Sc, Rule) ->
    case (Sc =:= nil orelse Sc =:= []) of
        true -> nil;
        false -> case (al_nth(1, al_car(Sc)) =:= Rule) of
            true -> true;
            false -> xa_be_leaf_ub_rule_in_p(al_cdr(Sc), Rule)
        end
    end.

%% True when script sc holds an R11p, R12 or R13 step.
xa_be_leaf_ub_untag_script_p(Sc) ->
    case (Sc =:= nil orelse Sc =:= []) of
        true -> nil;
        false -> case al_truthy(member(al_nth(1, al_car(Sc)), [r11p, r12, r12g, r13, r14])) of
            true -> true;
            false -> xa_be_leaf_ub_untag_script_p(al_cdr(Sc))
        end
    end.

%% True when tags only use the representations the shared legacy (freestanding) leaf entries pack identically.
xa_be_leaf_legacy_tags_p(Tags) ->
    case (Tags =:= nil orelse Tags =:= []) of
        true -> true;
        false -> case al_truthy(member(al_car(Tags), ["tagged-61-signed", "tagged-60-unsigned", "raw-i32", "raw-u32", "raw-f64"])) of
            true -> xa_be_leaf_legacy_tags_p(al_cdr(Tags));
            false -> nil
        end
    end.

%% Entry-packing view of C parameters under representation tags: `raw-u64-mod` -> "leaf-raw64" (no check, raw
%% register), `raw-bool` -> "leaf-rawbool" (`zext(low8 != 0)`), `tagged-56-ptr` -> "leaf-ptr56" (`x >> 56 == 0`, `shl 3`),
%% `raw-ptr56` -> "leaf-rawptr56" (`x >> 56 == 0`, raw register); every other parameter keeps its C type.
xa_be_leaf_entry_params(Params, Tags) ->
    xa_be_leaf_entry_params_acc(Params, Tags, nil).

xa_be_leaf_entry_params_acc(Params, Tags, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Tg = case (is_list(Tags) andalso Tags =/= []) of
                true -> al_car(Tags);
                false -> nil
            end,
            Nm = case al_pairp(al_car(Params)) of
                true -> al_car(al_car(Params));
                false -> "p"
            end,
            xa_be_leaf_entry_params_acc(
                al_cdr(Params),
                case (is_list(Tags) andalso Tags =/= []) of
                    true -> al_cdr(Tags);
                    false -> nil
                end,
                al_cons(case (Tg =:= "raw-u64-mod") of
                    true -> al_cons(Nm, "leaf-raw64");
                    false -> case (Tg =:= "raw-bool") of
                        true -> al_cons(Nm, "leaf-rawbool");
                        false -> case (Tg =:= "tagged-56-ptr") of
                            true -> al_cons(Nm, "leaf-ptr56");
                            false -> case (Tg =:= "raw-ptr56") of
                                true -> al_cons(Nm, "leaf-rawptr56");
                                false -> al_car(Params)
                            end
                        end
                    end
                end, Acc)
            )
    end.

%% True when entry-packed parameter type fty holds a tagged fixnum after packing.
xa_be_leaf_tagged_fty_p(Fty) ->
    case xa_be_x64_leaf_int_fty_p(Fty) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (Fty =:= "leaf-ptr56")
    end.

%% MIR return-conversion selector of a unified clone: none (`"raw"`) for the uniform `i64`, `"f64"` for `f64`.
xa_be_leaf_clone_ret_ty(Lfn) ->
    case (xa_air_fn_rets(Lfn) =:= ["f64"]) of
        true -> "f64";
        false -> "raw"
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

