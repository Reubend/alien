% [Alien pure view (erlang) | 253 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_l_cw_let_split/3, xa_air_l_cw_cond_default_p/3, xa_air_l_cw_fix_loop/6, xa_air_l_cwh_solve_fast/5, xa_air_l_rcc_filter_defs/3, xa_air_l_rcc_attach_direct/4, xa_air_l_dual_on_p/1, xa_air_w13b_mode_on_p/1, xa_air_l_dual_wname/1, xa_air_l_dual_target/1, xa_air_l_dual_root/2, xa_air_l_dual_cand_p/6, xa_air_l_dual_shadow_p/1, xa_air_l_dual_op_names_p/1, xa_air_l_dual_op_name_p/1, xa_air_l_dual_shadow_scan/1, xa_air_l_dual_binders_op_p/1, xa_air_l_dual_patterns_op_p/1, xa_air_l_dual_push_all/2, xa_air_l_dual_f64_p/1, xa_air_l_dual_names_p/2, xa_air_l_dual_cands/8, xa_air_l_dual_merge/3, xa_air_l_dual_filter/4, xa_air_l_dual_ctx/4, xa_air_l_dual_noraw_p/2, xa_air_l_dual_skip/1, xa_air_w13b_cw_wname/2, xa_air_w13b_cw_workers/7, xa_air_w13b_mark_worker_sig/2, xa_air_w13b_def_attrs/3, xa_air_w13b_cw_sigs/3, xa_air_w13b_n_nils/2, xa_air_w13b_cw_stub/1, xa_air_w13b_cw_rename_defs/3, xa_air_l_dual_finish/7, xa_air_l_dual_tail_callees/3, xa_air_l_dual_tail_reach/3, xa_air_l_dual_chosen/3, xa_air_l_dual_sigs_opts/3, xa_air_l_dual_split/5, xa_air_l_dual_wrapper/2, xa_air_l_dual_syms/2, xa_air_l_dual_shared_set/1, xa_air_l_dual_relevant/2, xa_air_l_dual_body_map/2, xa_air_l_dual_reach/3, xa_air_l_dual_names_in/4, xa_air_l_dual_keep_defs/3, xa_air_l_dual_def_set/2, xa_air_l_dual_class_fix/5, xa_air_l_dual_all_map/2, xa_air_l_dual_class_round/5, xa_air_l_dual_unleaked/2, xa_air_l_dual_any_ix_p/2, xa_air_l_dual_leak_map/3, xa_air_l_dual_leaky/5, xa_air_l_dual_tailargs/4, xa_air_l_dual_body_lasts/2, xa_air_l_dual_tail_items/1, xa_air_l_dual_param_guards/4, xa_air_l_dual_bind_names/2, xa_air_l_dual_bind_one/2, xa_air_l_dual_class_p/4, xa_air_l_dual_add_ix/2, xa_air_l_dual_has_ix_p/2, xa_air_l_dual_arg_items/4, xa_air_l_dual_fresh_op_p/1, xa_air_l_dual_int_p/3, xa_air_l_dual_tails/4, xa_air_l_dual_clause_tails/4, xa_air_l_dual_last/2, xa_air_l_dual_items/3, xa_air_l_dual_let_binds/6, xa_air_l_dual_binder_name/1, xa_air_l_dual_clear_p/4, xa_air_l_dual_occ/3, xa_air_l_dual_safe/4, xa_air_l_dual_occ_args/3, xa_air_l_dual_sym_is_p/2, xa_air_l_dual_tailc/3, xa_air_l_dual_clause_lasts/2, xa_air_l_dual_push_last/2, xa_air_l_dual_fp_cap/1, xa_air_l_dual_t1_cap/1, xa_air_l_cw_setq_map/3, xa_air_l_rcc_push_items/2, xa_air_l_rcc_push_last/2, xa_air_l_dual_demote_t2_tails/3, xa_air_l_dual_demote_t2_loop/4, xa_air_l_dual_has_other_key_p/2, xa_air_l_dual_count_f64/2, xa_air_dual_b3_sinks/0, xa_air_dual_b3_sink_p/1, xa_air_dual_str_mem_p/2, xa_air_int_conv_atom_p/2, xa_air_int_conv_has_p/2, xa_air_int_a64_p/1, xa_air_int_win64_p/1, xa_air_int_has_simd_p/1, xa_air_int_gpr_arg_count/1, xa_air_int_fp_arg_count/1, xa_air_int_fp_v2_count/1, xa_air_int_arg_entries/6, xa_air_int_arg_entries_v2/9, xa_air_int_ret_entries_ex/7, xa_air_int_ret_entries/5, xa_air_int_arg_layout/4, xa_air_int_arg_slot/2, xa_air_int_ret_slot/2, xa_air_int_tier2_count/1, xa_air_int_tier2_bytes/1, xa_air_int_fp_arg_reg_p/2, xa_air_int_fp_ret_reg_p/2, xa_air_int_abi_attr/1, xa_air_int_call_raw_mv_p/1, xa_air_int_fn_raw_mv_p/1, xa_air_int_fn_v2_p/1, xa_air_int_call_layout/2, xa_air_int_param_types/2, xa_air_int_mfn_param_reps/3, xa_air_int_fn_conv/1, xa_air_int_fn_layout/2, xa_air_int_term_layout/4, xa_air_dual_desc_rows/4, xa_air_dual_fnv32/4, xa_air_dual_hex8/3, xa_air_dual_dropped_guards/1, xa_air_dual_attr_wsym/1, xa_air_dual_worker_sym/5, xa_air_dual_abi_desc_records/3, xa_air_dual_abi_desc_extract/2, xa_air_dual_abi_desc/4, xa_air_w13b_mget/2, xa_air_w13b_fn_esc_attr_p/1, xa_air_w13b_dsts_match_p/2, xa_air_w13b_scan_mod/3, xa_air_w13b_param_only_unbox_p/5, xa_air_w13b_insts_only_unbox_p/5, xa_air_w13b_flat_ops_has_var_p/2, xa_air_w13b_ops_has_var_p/2, xa_air_w13b_param_f64_fact_p/1, xa_air_w13b_pick_f64_promos/7, xa_air_w13b_ret_counts/3, xa_air_w13b_ends_with_p/2, xa_air_w13b_worker_kind/1, xa_air_w13b_facts_fix_p/1, xa_air_w13b_i64_op_p/1, xa_air_w13b_proven_i64_set/1, xa_air_w13b_proven_i64_params/2, xa_air_w13b_proven_i64_blks/4, xa_air_w13b_proven_i64_insts/4, xa_air_w13b_ret_lanes_proven_p/2, xa_air_w13b_ret_blks_proven_p/5, xa_air_w13b_ret_ops_proven_p/3, xa_air_w13b_classify_fns/6, xa_air_w13b_rmv_fix/3, xa_air_w13b_rmv_pass/5, xa_air_w13b_rmv_check_edges/4, xa_air_w13b_rewrite_params/4, xa_air_w13b_subst_flat_ops/3, xa_air_w13b_subst_ops/3, xa_air_w13b_promo_name_set/3, xa_air_w13b_collect_unbox_sub/5, xa_air_w13b_collect_unbox_insts/5, xa_air_w13b_put_attr/4, xa_air_w13b_drop_attr/3, xa_air_w13b_drop_flag/3, xa_air_w13b_any_tagged_p/1, xa_air_w13b_add_flag/2, xa_air_w13b_verify_abi_mod/1, xa_air_w13b_verify_abi_fns/2, xa_air_w13b_verify_abi_blks/4, xa_air_w13b_verify_abi_insts/4, xa_air_w13b_reps_eq_p/2, xa_air_w13b_verify_abi_site/4, xa_air_w13b_fresh_unbox/2, xa_air_w13b_unbox_call_args/8, xa_air_w13b_rw_insts/10, xa_air_w13b_vec_to_list/4, xa_air_w13b_rw_blks/11, xa_air_w13b_build_abi_map/4, xa_air_w13b_rw_fns/5, xa_air_w13b_promote_mod/2, xa_air_w13b_audit_sink_fn/1, xa_air_w13b_param_name_set/2, xa_air_w13b_audit_sink_blks/4, xa_air_w13b_audit_sink_insts/4, xa_air_w13b_audit_sink_list/3, xa_air_opt_licm_facts_at_pre_p/8, xa_air_opt_licm_vsum_fn/1, xa_air_opt_loop_hoisted_len_p/5, xa_air_r2u_preds/5, xa_air_r2u_bfs/6, xa_air_r2u_add_exits/8, xa_air_r2u_check_body/9, xa_air_r2u_no_esc_ops/2, xa_air_r2u_no_esc/5, xa_air_r2u_part_preds/6, xa_air_r2u_match_iv/10, xa_air_r2u_rounds/2]).

%% Single-pass `let` binding splitter for `xa-air-l-cw-ev-form`: returns `(names . rhss)` or `'bad` on malformed binding.
xa_air_l_cw_let_split(Bs, Nacc, Racc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> al_cons(lists:reverse(Nacc), lists:reverse(Racc));
        false -> case (not (is_list(Bs) andalso Bs =/= [])) of
            true -> bad;
            false -> P = xa_air_l_let_bind_name(al_car(Bs)),
            case (P =:= nil orelse P =:= []) of
                true -> bad;
                false -> xa_air_l_cw_let_split(al_cdr(Bs), al_cons(al_car(P), Nacc), al_cons(al_nth(1, P), Racc))
            end
        end
    end.

%% Recognize an unshadowed `cond` default clause test (`t`, `else`, or `otherwise`) against symbol-keyed local scope `vm`.
xa_air_l_cw_cond_default_p(Tst, Vm, FnSigs) ->
    case (Tst =:= true) of
        true -> ((not maps:is_key(true, Vm)) andalso (not al_truthy(xa_sb_has_p("t", FnSigs))));
        false -> case (Tst =:= 'else') of
            true -> ((not maps:is_key('else', Vm)) andalso (not al_truthy(xa_sb_has_p("else", FnSigs))));
            false -> case (Tst =:= otherwise) of
                true -> ((not maps:is_key(otherwise, Vm)) andalso (not al_truthy(xa_sb_has_p("otherwise", FnSigs))));
                false -> nil
            end
        end
    end.

%% Filter caller list `ks` to names present in `dm` so non-`dm` callers recorded by `xa-air-l-cwh-walk-ext` never enter `xa-air-l-cw-fix-loop`.
% local
xa_air_l_cwh_only_dm(Ks, Dm, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xa_air_l_cwh_only_dm(
                al_cdr(Ks),
                Dm,
                case al_truthy(xa_sb_has_p(al_car(Ks), Dm)) of
                    true -> al_cons(al_car(Ks), Acc);
                    false -> Acc
                end
            )
    end.

%% Worklist fixpoint body of `xa-air-l-cw-fix` after optional initial queue ordering.
xa_air_l_cw_fix_loop(Q, Qs, Dm, Ctx, Fuel, Logs) ->
    case (Q =:= nil orelse Q =:= []) of
        true -> al_cons(Ctx, Logs);
        false -> case (Fuel =< 0) of
            true -> [xa_air_l_cw_ctx_set(Ctx, 4, xa_air_l_cw_none_kinds(maps:keys(al_at(Ctx, 4)), al_at(Ctx, 4)))];
            false -> Nm = al_car(Q),
            Qs1 = maps:remove(Nm, Qs),
            De = xa_sb_get_val(Nm, Dm),
            case (De =:= nil orelse De =:= []) of
                true -> xa_air_l_cw_fix_loop(al_cdr(Q), Qs1, Dm, Ctx, Fuel, Logs);
                false ->
                    R = xa_air_l_cw_walk_def_sq(
                        al_car(De),
                        al_cdr(De),
                        xa_air_l_cw_ctx_set(xa_air_l_cw_ctx_set(Ctx, 6, Nm), 7, [log])
                    ),
                    Ctx1 = xa_air_l_cw_ctx_set(al_cdr(R), 7, nil),
                    Nlogs = xa_sb_put(Nm, al_cons(al_car(R), lists:reverse(al_cdr(al_at(al_cdr(R), 7)))), Logs),
                    Old = xa_sb_get_val(Nm, al_at(Ctx1, 4)),
                    Nk = xa_air_l_cw_join(Old, al_car(R)),
                    case (Nk =:= Old) of
                        true -> xa_air_l_cw_fix_loop(al_cdr(Q), Qs1, Dm, Ctx1, al_wrap((Fuel - 1)), Nlogs);
                        false ->
                            Ctx2 = xa_air_l_cw_ctx_set(Ctx1, 4, xa_sb_put(Nm, Nk, al_at(Ctx1, 4))),
                            Cs = xa_sb_get_val(Nm, al_at(Ctx2, 5)),
                            Ks = case (Cs =:= nil orelse Cs =:= []) of
                                true -> nil;
                                false -> xa_air_l_cwh_only_dm(maps:keys(Cs), Dm, nil)
                            end,
                            Eq1 = xa_air_l_cw_enqueue(
                                case (al_truthy(xa_sb_has_p(Nm, Cs)) andalso
                                    (not al_truthy(xa_air_l_cw_mv_p(Nk))) andalso
                                    al_truthy(xa_air_l_cw_tail_self_p(Nm, al_nth(4, al_car(De))))) of
                                    true -> xa_air_l_cw_drop_name(Ks, Nm, nil);
                                    false -> Ks
                                end,
                                al_cdr(Q),
                                Qs1
                            ),
                            xa_air_l_cw_fix_loop(al_car(Eq1), al_cdr(Eq1), Dm, Ctx2, al_wrap((Fuel - 1)), Nlogs)
                    end
            end
        end
    end.

%% Collect uniquely-named non-`dm` definitions (e.g. return-guarded defs) into `(ext-dm . ext-ord)` so `xa-air-l-cwh-solve-fast`
%% caches their call/escape event logs and `dm`-callee edges, avoiding repeated full AST walks across `iter-inc` rounds.
% local
% !unique: Em: !map, Dups: !map
% -spec xa_air_l_cwh_ext_defs(any(), any(), any(), map(), map(), any()) -> any().
xa_air_l_cwh_ext_defs(Defs, Sqs, Dm, Em, Dups, Ord) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> al_cons(Em, lists:reverse(Ord));
        false ->
            D = al_car(Defs),
            Sq = al_car(Sqs),
            Nm = al_nth(0, D),
            case ((not is_list(Nm)) orelse al_truthy(xa_sb_has_p(Nm, Dm)) orelse maps:is_key(Nm, Dups)) of
                true -> xa_air_l_cwh_ext_defs(al_cdr(Defs), al_cdr(Sqs), Dm, Em, Dups, Ord);
                false -> case maps:is_key(Nm, Em) of
                    true -> xa_air_l_cwh_ext_defs(
                        al_cdr(Defs),
                        al_cdr(Sqs),
                        Dm,
                        maps:remove(Nm, Em),
                        al_put(Dups, Nm, true),
                        Ord
                    );
                    false -> xa_air_l_cwh_ext_defs(
                        al_cdr(Defs),
                        al_cdr(Sqs),
                        Dm,
                        al_put(Em, Nm, al_cons(D, Sq)),
                        Dups,
                        al_cons(Nm, Ord)
                    )
                end
            end
    end.

%% Walk non-`dm` definitions `names` once with logging enabled (`cur-fn` set when `rec-callers` is true so `dm` callees
%% record their non-`dm` callers), returning `(ctx . ext-logs)`.
% local
xa_air_l_cwh_walk_ext(Names, ExtDm, Ctx, ExtLogs, RecCallers) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Ctx, ExtLogs);
        false ->
            Nm = al_car(Names),
            De = xa_sb_get_val(Nm, ExtDm),
            case (De =:= nil orelse De =:= []) of
                true -> xa_air_l_cwh_walk_ext(al_cdr(Names), ExtDm, Ctx, ExtLogs, RecCallers);
                false ->
                    C0 = xa_air_l_cw_ctx_set(
                        xa_air_l_cw_ctx_set(
                            Ctx,
                            6,
                            case al_truthy(RecCallers) of
                                true -> Nm;
                                false -> nil
                            end
                        ),
                        7,
                        [log]
                    ),
                    R = xa_air_l_cw_walk_def_sq(al_car(De), al_cdr(De), C0),
                    Ctx1 = xa_air_l_cw_ctx_set(xa_air_l_cw_ctx_set(al_cdr(R), 7, nil), 6, nil),
                    Nlogs = xa_sb_put(Nm, al_cons(al_car(R), lists:reverse(al_cdr(al_at(al_cdr(R), 7)))), ExtLogs),
                    xa_air_l_cwh_walk_ext(al_cdr(Names), ExtDm, Ctx1, Nlogs, RecCallers)
            end
    end.

%% Replay cached event logs from both `logs` (`dm`) and `ext-logs` (`ext-dm`) in exact definition order, falling back to
%% `xa-air-l-cw-walk-def-sq` only for uncached or duplicate-named definitions.
% local
xa_air_l_cw_scan_logged2(Defs, Sqs, Dm, ExtDm, Logs, ExtLogs, Ctx, Bks) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> al_cons(Ctx, Bks);
        false ->
            D = al_car(Defs),
            Nm = al_nth(0, D),
            Lg = case is_list(Nm) of
                true -> xa_sb_get_val(Nm, Logs);
                false -> nil
            end,
            De = case (Lg =:= nil orelse Lg =:= []) of
                true -> nil;
                false -> xa_sb_get_val(Nm, Dm)
            end,
            Elg = case ((is_list(De) andalso De =/= []) andalso (al_car(De) =:= D)) of
                true -> nil;
                false -> case is_list(Nm) of
                    true -> xa_sb_get_val(Nm, ExtLogs);
                    false -> nil
                end
            end,
            Ede = case (Elg =:= nil orelse Elg =:= []) of
                true -> nil;
                false -> xa_sb_get_val(Nm, ExtDm)
            end,
            R = case ((is_list(De) andalso De =/= []) andalso (al_car(De) =:= D)) of
                true -> al_cons(al_car(Lg), xa_air_l_cw_replay(al_cdr(Lg), Ctx));
                false -> case ((is_list(Ede) andalso Ede =/= []) andalso (al_car(Ede) =:= D)) of
                    true -> al_cons(al_car(Elg), xa_air_l_cw_replay(al_cdr(Elg), Ctx));
                    false -> xa_air_l_cw_walk_def_sq(D, al_car(Sqs), Ctx)
                end
            end,
            xa_air_l_cw_scan_logged2(
                al_cdr(Defs),
                al_cdr(Sqs),
                Dm,
                ExtDm,
                Logs,
                ExtLogs,
                al_cdr(R),
                case is_list(Nm) of
                    true -> xa_sb_put(Nm, al_car(R), Bks);
                    false -> Bks
                end
            )
    end.

%% Backward BFS over `callers0` restricted to `dm` from `hyps` keys, returning `(aff-list . aff-set)`.
% local
% !unique: Seen: !map
% -spec xa_air_l_cwh_aff_bfs(any(), any(), any(), any(), map(), any()) -> any().
xa_air_l_cwh_aff_bfs(Wl, Q, Callers, Dm, Seen, Acc) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> case (Q =:= nil orelse Q =:= []) of
            true -> al_cons(Acc, Seen);
            false -> xa_air_l_cwh_aff_bfs(lists:reverse(Q), nil, Callers, Dm, Seen, Acc)
        end;
        false -> Cs = xa_sb_get_val(al_car(Wl), Callers),
        Ks = case (Cs =:= nil orelse Cs =:= []) of
            true -> nil;
            false -> maps:keys(Cs)
        end,
        xa_air_l_cwh_aff_bfs_add(Ks, al_cdr(Wl), Q, Callers, Dm, Seen, Acc)
    end.

%% Enqueue unseen `dm` callers `ks` onto the backward BFS frontier.
% local
% !unique: Seen: !map
% -spec xa_air_l_cwh_aff_bfs_add(any(), any(), any(), any(), any(), map(), any()) -> any().
xa_air_l_cwh_aff_bfs_add(Ks, Wl, Q, Callers, Dm, Seen, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> xa_air_l_cwh_aff_bfs(Wl, Q, Callers, Dm, Seen, Acc);
        false ->
            C = al_car(Ks),
            case (al_truthy(xa_sb_has_p(C, Dm)) andalso (not maps:is_key(C, Seen))) of
                true ->
                    xa_air_l_cwh_aff_bfs_add(
                        al_cdr(Ks),
                        Wl,
                        al_cons(C, Q),
                        Callers,
                        Dm,
                        al_put(Seen, C, true),
                        al_cons(C, Acc)
                    );
                false -> xa_air_l_cwh_aff_bfs_add(al_cdr(Ks), Wl, Q, Callers, Dm, Seen, Acc)
            end
    end.

%% Seed backward BFS with hypothesis targets in `dm`.
% local
% !unique: Seen: !map
% -spec xa_air_l_cwh_aff_seed(any(), any(), any(), any(), map()) -> any().
xa_air_l_cwh_aff_seed(Ks, Callers, Dm, Wl, Seen) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> xa_air_l_cwh_aff_bfs(Wl, nil, Callers, Dm, Seen, Wl);
        false ->
            Nm = al_car(Ks),
            case (al_truthy(xa_sb_has_p(Nm, Dm)) andalso (not maps:is_key(Nm, Seen))) of
                true -> xa_air_l_cwh_aff_seed(al_cdr(Ks), Callers, Dm, al_cons(Nm, Wl), al_put(Seen, Nm, true));
                false -> xa_air_l_cwh_aff_seed(al_cdr(Ks), Callers, Dm, Wl, Seen)
            end
    end.

%% Reset return kinds of affected `dm` names `xs` to `'bot`.
% local
xa_air_l_cwh_reset_rk(Xs, Rk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Rk;
        false -> xa_air_l_cwh_reset_rk(al_cdr(Xs), xa_sb_put(al_car(Xs), bot, Rk))
    end.

%% Mark every `ext-dm` name in `ks` inside `dirty` and prepend unseen ones to `ord`.
% local
xa_air_l_cwh_mark_ext(Ks, ExtDm, Dirty, Ord) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Dirty, Ord);
        false ->
            Nm = al_car(Ks),
            case (al_truthy(xa_sb_has_p(Nm, ExtDm)) andalso (not maps:is_key(Nm, Dirty))) of
                true -> xa_air_l_cwh_mark_ext(al_cdr(Ks), ExtDm, al_put(Dirty, Nm, true), al_cons(Nm, Ord));
                false -> xa_air_l_cwh_mark_ext(al_cdr(Ks), ExtDm, Dirty, Ord)
            end
    end.

%% Mark every `ext-dm` direct caller of an `aff` function whose inferred return kind changed between `rk0` and `rk1`.
% local
xa_air_l_cwh_dirty_ext_callers(Aff, Rk0, Rk1, Callers0, ExtDm, Dirty, Ord) ->
    case (Aff =:= nil orelse Aff =:= []) of
        true -> Ord;
        false ->
            Nm = al_car(Aff),
            case (xa_sb_get_val(Nm, Rk1) =:= xa_sb_get_val(Nm, Rk0)) of
                true -> xa_air_l_cwh_dirty_ext_callers(al_cdr(Aff), Rk0, Rk1, Callers0, ExtDm, Dirty, Ord);
                false ->
                    Cs = xa_sb_get_val(Nm, Callers0),
                    R = case (Cs =:= nil orelse Cs =:= []) of
                        true -> al_cons(Dirty, Ord);
                        false -> xa_air_l_cwh_mark_ext(maps:keys(Cs), ExtDm, Dirty, Ord)
                    end,
                    xa_air_l_cwh_dirty_ext_callers(al_cdr(Aff), Rk0, Rk1, Callers0, ExtDm, al_car(R), al_cdr(R))
            end
    end.

%% Base closed-world walk caching both `dm` logs and non-`dm` (`ext-dm`) logs + callers for incremental rounds.
% local
xa_air_l_cwh_pass_raw(Defs, Sqs, Ir, Ext, Cands, FnSigs, Elig) ->
    Dm = al_car(Ir),
    Names = al_cdr(Ir),
    ExtDm = al_car(Ext),
    ExtOrd = al_cdr(Ext),
    Bottoms = xa_air_l_cw_bot_kinds(Names, #{}),
    Eh = al_cons(Elig, #{}),
    Ctx0 = al_vec([Cands, FnSigs, #{}, #{}, Bottoms, #{}, nil, nil, #{}, #{}, Eh, #{}, #{}]),
    Fx = xa_air_l_cw_fix(Names, Bottoms, Dm, Ctx0, al_wrap((al_wrap((8 * xa_list_len(Names))) + 64)), #{}),
    Ctx1 = al_car(Fx),
    Logs0 = al_cdr(Fx),
    case (Logs0 =:= nil orelse Logs0 =:= []) of
        true ->
            Sctx = al_vec([
                Cands,
                FnSigs,
                xa_air_l_cw_init_proofs(maps:keys(Cands), Cands, #{}),
                #{},
                al_at(Ctx1, 4),
                #{},
                nil,
                nil,
                al_at(Ctx1, 8),
                al_at(Ctx1, 9),
                Eh,
                #{},
                #{}
            ]),
            Sr = xa_air_l_cw_scan_defs(Defs, Sqs, Sctx, #{}),
            [Sr, Ctx1, nil, nil];
        false ->
            Er = xa_air_l_cwh_walk_ext(ExtOrd, ExtDm, Ctx1, #{}, true),
            Ctx2 = al_car(Er),
            ExtLogs0 = al_cdr(Er),
            Sctx_1 = al_vec([
                Cands,
                FnSigs,
                xa_air_l_cw_init_proofs(maps:keys(Cands), Cands, #{}),
                #{},
                al_at(Ctx2, 4),
                #{},
                nil,
                nil,
                al_at(Ctx2, 8),
                al_at(Ctx2, 9),
                Eh,
                #{},
                #{}
            ]),
            Sr_1 = xa_air_l_cw_scan_logged2(Defs, Sqs, Dm, ExtDm, Logs0, ExtLogs0, Sctx_1, #{}),
            [Sr_1, Ctx2, Logs0, ExtLogs0]
    end.

%% Incremental closed-world walk under `hyps`: re-walks only affected `dm` defs and dirty `ext-dm` defs (those in `hyps`
%% or directly calling a `dm` function whose return kind changed), replaying all other cached logs in exact `defs` order.
% local
xa_air_l_cwh_pass_inc(Defs, Sqs, Ir, Ext, Cands, FnSigs, Elig, Hyps, Base) ->
    Logs0 = al_nth(2, Base),
    case (Logs0 =:= nil orelse Logs0 =:= []) of
        true -> xa_cwh_pass(Defs, Sqs, Ir, Cands, FnSigs, Elig, Hyps);
        false ->
            Dm = al_car(Ir),
            Names = al_cdr(Ir),
            ExtDm = al_car(Ext),
            ExtLogs0 = al_nth(3, Base),
            CtxB = al_nth(1, Base),
            Rk0 = al_at(CtxB, 4),
            Callers0 = al_at(CtxB, 5),
            Bcache0 = al_at(CtxB, 8),
            Rcache0 = al_at(CtxB, 9),
            Aff = xa_air_l_cwh_aff_seed(maps:keys(Hyps), Callers0, Dm, nil, #{}),
            AffList = al_car(Aff),
            AffSet = al_cdr(Aff),
            Eh = al_cons(Elig, Hyps),
            D0 = xa_air_l_cwh_mark_ext(maps:keys(Hyps), ExtDm, #{}, nil),
            case (AffList =:= nil orelse AffList =:= []) of
                true ->
                    C0 = al_vec([Cands, FnSigs, #{}, #{}, Rk0, #{}, nil, nil, Bcache0, Rcache0, Eh, #{}, #{}]),
                    Er = case al_null(al_cdr(D0)) of
                        true -> al_cons(C0, ExtLogs0);
                        false -> xa_air_l_cwh_walk_ext(al_cdr(D0), ExtDm, C0, ExtLogs0, nil)
                    end,
                    C1 = al_car(Er),
                    Sctx = al_vec([
                        Cands,
                        FnSigs,
                        xa_air_l_cw_init_proofs(maps:keys(Cands), Cands, #{}),
                        #{},
                        Rk0,
                        #{},
                        nil,
                        nil,
                        al_at(C1, 8),
                        al_at(C1, 9),
                        Eh,
                        #{},
                        #{}
                    ]),
                    xa_air_l_cw_scan_logged2(Defs, Sqs, Dm, ExtDm, Logs0, al_cdr(Er), Sctx, #{});
                false ->
                    RkSeed = xa_air_l_cwh_reset_rk(AffList, Rk0),
                    Ctx0 = al_vec([Cands, FnSigs, #{}, #{}, RkSeed, Callers0, nil, nil, Bcache0, Rcache0, Eh, #{}, #{}]),
                    Fx = xa_air_l_cw_fix(AffList, AffSet, Dm, Ctx0, al_wrap((al_wrap((8 * xa_list_len(Names))) + 64)), Logs0),
                    Ctx1 = al_car(Fx),
                    Logs1 = al_cdr(Fx),
                    case (Logs1 =:= nil orelse Logs1 =:= []) of
                        true ->
                            Sctx_1 = al_vec([
                                Cands,
                                FnSigs,
                                xa_air_l_cw_init_proofs(maps:keys(Cands), Cands, #{}),
                                #{},
                                al_at(Ctx1, 4),
                                #{},
                                nil,
                                nil,
                                al_at(Ctx1, 8),
                                al_at(Ctx1, 9),
                                Eh,
                                #{},
                                #{}
                            ]),
                            xa_air_l_cw_scan_defs(Defs, Sqs, Sctx_1, #{});
                        false ->
                            Rk1 = al_at(Ctx1, 4),
                            Dord = xa_air_l_cwh_dirty_ext_callers(AffList, Rk0, Rk1, Callers0, ExtDm, al_car(D0), al_cdr(D0)),
                            Er_1 = case (Dord =:= nil orelse Dord =:= []) of
                                true -> al_cons(Ctx1, ExtLogs0);
                                false -> xa_air_l_cwh_walk_ext(Dord, ExtDm, Ctx1, ExtLogs0, nil)
                            end,
                            Ctx2 = al_car(Er_1),
                            Sctx_2 = al_vec([
                                Cands,
                                FnSigs,
                                xa_air_l_cw_init_proofs(maps:keys(Cands), Cands, #{}),
                                #{},
                                Rk1,
                                #{},
                                nil,
                                nil,
                                al_at(Ctx2, 8),
                                al_at(Ctx2, 9),
                                Eh,
                                #{},
                                #{}
                            ]),
                            xa_air_l_cw_scan_logged2(Defs, Sqs, Dm, ExtDm, Logs1, al_cdr(Er_1), Sctx_2, #{})
                    end
            end
    end.

%% Incremental hypothesis solver loop using cached `ext-dm` logs.
% local
xa_air_l_cwh_iter_fast(Defs, Sqs, Ir, Ext, Cands, FnSigs, Elig, Hyps, Sr0, B0, Round) ->
    Sr = xa_air_l_cwh_pass_inc(Defs, Sqs, Ir, Ext, Cands, FnSigs, Elig, Hyps, B0),
    Pr = xa_cwh_prune(maps:keys(Hyps), Hyps, al_at(al_car(Sr), 11), al_at(al_car(Sr), 3), nil),
    case (not al_truthy(al_cdr(Pr))) of
        true -> Sr;
        false -> case ((Round >= 4) orelse (al_len(al_car(Pr)) =:= 0)) of
            true -> Sr0;
            false -> xa_air_l_cwh_iter_fast(
                Defs,
                Sqs,
                Ir,
                Ext,
                Cands,
                FnSigs,
                Elig,
                al_car(Pr),
                Sr0,
                B0,
                al_wrap((Round + 1))
            )
        end
    end.

%% Fast drop-in replacement for `xa-cwh-solve` caching both `dm` and return-guarded `ext-dm` event logs.
xa_air_l_cwh_solve_fast(Defs, Sqs, Cands, FnSigs, Elig) ->
    Ir = xa_air_l_cw_infer_defs(Defs, Sqs, #{}, nil),
    Ext = xa_air_l_cwh_ext_defs(Defs, Sqs, al_car(Ir), #{}, #{}, nil),
    B0 = xa_air_l_cwh_pass_raw(Defs, Sqs, Ir, Ext, Cands, FnSigs, Elig),
    Sr0 = al_nth(0, B0),
    Seeds = xa_cwh_seeds(Defs, Sqs, Elig, al_car(Sr0), #{}),
    case (al_len(Seeds) =:= 0) of
        true -> Sr0;
        false -> xa_air_l_cwh_iter_fast(Defs, Sqs, Ir, Ext, Cands, FnSigs, Elig, Seeds, Sr0, B0, 0)
    end.

%% Filter `defs` to only definitions whose name is present in `pm`.
xa_air_l_rcc_filter_defs(Defs, Pm, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Defs),
            Nm = al_nth(0, D),
            xa_air_l_rcc_filter_defs(
                al_cdr(Defs),
                Pm,
                case (is_list(Nm) andalso al_truthy(xa_sb_has_p(Nm, Pm))) of
                    true -> al_cons(D, Acc);
                    false -> Acc
                end
            )
    end.

%% Attach `(ptys . rty)` to the signature of every function with a raw parameter or return using `fn-sigs` arities directly.
xa_air_l_rcc_attach_direct(Names, Pm, Rset, FnSigs) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> FnSigs;
        false ->
            Nm = al_car(Names),
            Sig = xa_sb_get_val(Nm, FnSigs),
            case ((not (is_list(Sig) andalso Sig =/= [])) orelse (xa_list_len(Sig) < 5)) of
                true -> xa_air_l_rcc_attach_direct(al_cdr(Names), Pm, Rset, FnSigs);
                false ->
                    Ptys0 = xa_sb_get_val(Nm, Pm),
                    Ptys = case (Ptys0 =:= nil orelse Ptys0 =:= []) of
                        true -> xa_air_l_n_vals(al_nth(0, Sig), nil);
                        false -> Ptys0
                    end,
                    Rty = case al_truthy(xa_sb_has_p(Nm, Rset)) of
                        true -> "f64";
                        false -> "val"
                    end,
                    xa_air_l_rcc_attach_direct(
                        al_cdr(Names),
                        Pm,
                        Rset,
                        xa_sb_put(
                            Nm,
                            [al_nth(0, Sig), al_nth(1, Sig), al_nth(2, Sig), al_nth(3, Sig), al_nth(4, Sig), al_cons(Ptys, Rty)],
                            FnSigs
                        )
                    )
            end
    end.

%% True when dual entries may be built: not for an `.xao` unit (other units call its names directly), `--lib`,
%% the sandbox (its step budget counts calls), `--profile` (counters are kept per name) or `--check-contracts`.
xa_air_l_dual_on_p(Cmod) ->
    Op = xa_cmod_xcmobjpfx(Cmod),
    Lp = xa_cmod_lib_prefix(Cmod),
    (((Op =:= nil orelse Op =:= []) orelse (al_len(Op) =:= 0)) andalso
        ((Lp =:= nil orelse Lp =:= []) orelse (al_len(Lp) =:= 0)) andalso
        al_null(xa_cmod_xcmprof(Cmod)) andalso
        (not al_truthy(xa_cmod_sandbox_p(Cmod))) andalso
        (not al_truthy(xa_cmod_contracts_p(Cmod)))).

%% True when W13-B closed-world `raw-mv` / `raw-f64-v2` promotion is enabled for `cmod`: off for `.xao`, `--lib`,
%% JIT host builds, `--trace`, `--no-typecheck`, `--profile*`, `--check-contracts` and sandboxed builds.
xa_air_w13b_mode_on_p(Cmod) ->
    case al_truthy(xa_air_l_dual_on_p(Cmod)) of
        true ->
            (al_null(xa_cmod_trace_fn(Cmod)) andalso
                (not al_truthy(xa_cmod_no_typecheck_p(Cmod))) andalso
                (not al_truthy(xa_air_m4b_pre_jit_p(Cmod))));
        false -> nil
    end.

%% Name of the raw worker of dual-entry function `nm`.
xa_air_l_dual_wname(Nm) ->
    ("__air_lam_" ++ (Nm ++ "_f64")).

%% Worker the signature `sig` of a dual-entry function sends direct calls to (slots 6..7 `'dual W`), else nil.
xa_air_l_dual_target(Sig) ->
    case (xa_air_l_nth_or_nil(Sig, 6) =:= dual) of
        true -> xa_air_l_nth_or_nil(Sig, 7);
        false -> nil
    end.

%% Lambda-lifting root of definition `fname`: a dual-entry worker lifts its lambdas as its wrapper's own, so they get
%% the wrapper's labels and backtrace name.
xa_air_l_dual_root(Fname, FnSigs) ->
    O = case is_list(Fname) of
        true -> xa_air_lam_owner(Fname);
        false -> nil
    end,
    case (is_list(O) andalso (xa_air_l_dual_target(xa_sb_get_val(O, FnSigs)) =:= Fname)) of
        true -> O;
        false -> Fname
    end.

%% True when definition `d` is a dual-entry candidate: visible outside its module, neither the entry, a main
%% definition nor a runtime hook, with an `f64` parameter guard or a single `f64` return guard, string parameter names,
%% a worker name free both as a definition and as a parameter (the wrapper's call of the worker would reach the
%% parameter), no local binding of an f64 builtin name (xa-air-l-dual-shadow-p), and not an -O2 inlinable struct field
%% accessor (7c inlines those instead).
xa_air_l_dual_cand_p(D, Locals, Exports, FnSigs, Cmod, Tfn) ->
    Nm = al_nth(0, D),
    Rg = al_nth(7, D),
    case is_list(Nm) of
        true ->
            case al_null(al_nth(5, D)) of
                true ->
                    case (not (Nm =:= Tfn)) of
                        true ->
                            case ((not al_truthy(xa_sb_get_val(Nm, Locals))) orelse al_truthy(xa_sb_has_p(Nm, Exports))) of
                                true ->
                                    case (not al_truthy(xa_air_l_cw_hook_name_p(Nm))) of
                                        true ->
                                            case (al_truthy(xa_air_l_dual_f64_p(al_nth(6, D))) orelse
                                                ((al_nth(2, D) =:= 1) andalso
                                                    (is_list(Rg) andalso Rg =/= []) andalso
                                                    al_null(al_cdr(Rg)) andalso
                                                    (al_car(Rg) =:= "f64"))) of
                                                true ->
                                                    case al_truthy(xa_air_l_dual_names_p(al_nth(9, D), xa_list_len(al_nth(1, D)))) of
                                                        true ->
                                                            ((not al_truthy(xa_sb_has_p(xa_air_l_dual_wname(Nm), FnSigs))) andalso
                                                                (not al_truthy(xa_sb_has_p(
                                                                    xa_air_l_dual_wname(Nm),
                                                                    xa_air_l_dual_bind_names(al_nth(9, D), xa_air_l_dual_bind_names(al_nth(1, D), #{}))
                                                                ))) andalso
                                                                (not al_truthy(xa_air_l_dual_shadow_p(D))) andalso
                                                                (not (al_truthy(xa_cmod_o2_p(Cmod)) andalso
                                                                    (not al_null(xa_cmod_typtbl(Cmod))) andalso
                                                                    (not al_null(xa_air_l_sacc_entry(D, FnSigs, Cmod))))));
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

%% True when `d` binds the name of an f64 builtin the unboxed convention reads as an unboxed use
%% (xa-air-l-rcc-f64-op-class) as a parameter, a `let`/`let*`/`bind`/`mv-let`/`lambda` binder or a `match` pattern
%% variable: a call of that local would get a raw parameter re-boxed, a new object in place of the caller's.
xa_air_l_dual_shadow_p(D) ->
    case xa_air_l_dual_binders_op_p(al_nth(9, D)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_l_dual_binders_op_p(al_nth(1, D)) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_air_l_dual_shadow_scan(
                        case al_pairp(al_nth(4, D)) of
                            true -> al_nth(4, D);
                            false -> nil
                        end
                    )
            end
    end.

%% True when a symbol or string anywhere in the worklist `stk` (a `match` pattern, deep) names an f64 builtin.
xa_air_l_dual_op_names_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_pairp(al_car(Stk)) of
            true -> xa_air_l_dual_op_names_p([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))]);
            false -> case al_truthy(xa_air_l_dual_op_name_p(al_car(Stk))) of
                true -> true;
                false -> xa_air_l_dual_op_names_p(al_cdr(Stk))
            end
        end
    end.

%% True when binder `b` (a string or symbol) names an f64 builtin the unboxed convention reads as an unboxed use.
xa_air_l_dual_op_name_p(B) ->
    H = case is_list(B) of
        true -> xa_bi_name(B);
        false -> case (is_atom(B) andalso (not (B =:= nil orelse B =:= []))) of
            true -> xa_bi_name(al_str(B));
            false -> nil
        end
    end,
    (is_list(H) andalso
        ((xa_air_l_rcc_f64_op_class(H, nil) > 0) orelse
            (H =:= "f64-vec-set") orelse
            (H =:= "f32-vec-set") orelse
            (H =:= "ffi-write-f64") orelse
            (H =:= "ffi-write-f32"))).

%% True when a form of the worklist `stk` binds an f64 builtin name (xa-air-l-dual-shadow-p).
xa_air_l_dual_shadow_scan(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (not al_pairp(al_car(Stk))) of
            true -> xa_air_l_dual_shadow_scan(al_cdr(Stk));
            false -> E = al_car(Stk),
            H = case (is_atom(al_car(E)) andalso (not al_null(al_car(E)))) of
                true -> al_str(al_car(E));
                false -> ""
            end,
            case (((H =:= "let") orelse
                    (H =:= "let*") orelse
                    (H =:= "bind") orelse
                    (H =:= "mv-let") orelse
                    (H =:= "lambda")) andalso
                al_pairp(al_cdr(E)) andalso
                al_truthy(xa_air_l_dual_binders_op_p(al_nth(1, E)))) of
                true -> true;
                false -> case ((H =:= "match") andalso
                    al_truthy(xa_air_l_dual_patterns_op_p(
                        case al_pairp(al_cdr(E)) of
                            true -> al_cdr(al_cdr(E));
                            false -> nil
                        end
                    ))) of
                    true -> true;
                    false -> xa_air_l_dual_shadow_scan(xa_air_l_dual_push_all(E, al_cdr(Stk)))
                end
            end
        end
    end.

%% True when a binder list `bs` (names, `(name init)` or `((name type) init)` forms) names an f64 builtin.
xa_air_l_dual_binders_op_p(Bs) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> xa_air_l_dual_op_name_p(Bs);
        false -> case al_truthy(xa_air_l_dual_op_name_p(
            case (not al_pairp(al_car(Bs))) of
                true -> al_car(Bs);
                false -> case al_pairp(al_car(al_car(Bs))) of
                    true -> al_car(al_car(al_car(Bs)));
                    false -> al_car(al_car(Bs))
                end
            end
        )) of
            true -> true;
            false -> xa_air_l_dual_binders_op_p(al_cdr(Bs))
        end
    end.

%% True when the pattern of a `match` clause of `cls` holds an f64 builtin name (a pattern variable).
xa_air_l_dual_patterns_op_p(Cls) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Cls)) andalso al_truthy(xa_air_l_dual_op_names_p([al_car(al_car(Cls))]))) of
            true -> true;
            false -> xa_air_l_dual_patterns_op_p(al_cdr(Cls))
        end
    end.

%% Worklist `stk` plus the elements of the (possibly improper) list `xs`.
xa_air_l_dual_push_all(Xs, Stk) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_air_l_dual_push_all(al_cdr(Xs), al_cons(al_car(Xs), Stk));
        false -> Stk
    end.

%% True when a guard list holds an `f64` scalar guard.
xa_air_l_dual_f64_p(Gs) ->
    case (not (is_list(Gs) andalso Gs =/= [])) of
        true -> nil;
        false -> case (al_car(Gs) =:= "f64") of
            true -> true;
            false -> xa_air_l_dual_f64_p(al_cdr(Gs))
        end
    end.

%% True when `names` is a list of exactly `n` strings.
xa_air_l_dual_names_p(Names, N) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> (N =:= 0);
        false -> case ((not (is_list(Names) andalso Names =/= [])) orelse (not is_list(al_car(Names)))) of
            true -> nil;
            false -> xa_air_l_dual_names_p(al_cdr(Names), al_wrap((N - 1)))
        end
    end.

%% Dual-entry candidates of `defs` (none in `cands`, the closed-world candidates), each mapped to its guard kinds as
%% xa-air-l-cw-cands maps a candidate. When W13-B closed-world promotion is active and `cands` is non-empty, records
%% a `"__w13b_cw__"` sentinel carrying `cands` so `xa-air-l-dual-finish` always runs (skipped by `xa-air-l-dual-merge`).
xa_air_l_dual_cands(Defs, Locals, Exports, FnSigs, Cmod, Tfn, Cands, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true ->
            case (al_truthy(xa_air_w13b_mode_on_p(Cmod)) andalso (al_len(Cands) > 0)) of
                true -> xa_sb_put("__w13b_cw__", Cands, Acc);
                false -> Acc
            end;
        false ->
            D = al_car(Defs),
            xa_air_l_dual_cands(
                al_cdr(Defs),
                Locals,
                Exports,
                FnSigs,
                Cmod,
                Tfn,
                Cands,
                case (is_list(al_nth(0, D)) andalso
                    (not al_truthy(xa_sb_has_p(al_nth(0, D), Cands))) andalso
                    (not al_truthy(xa_sb_has_p(al_nth(0, D), Acc))) andalso
                    al_truthy(xa_air_l_dual_cand_p(D, Locals, Exports, FnSigs, Cmod, Tfn))) of
                    true -> xa_sb_put(al_nth(0, D), xa_air_l_cw_guards(D), Acc);
                    false -> Acc
                end
            )
    end.

%% Map `m` with the entries of `src` named by `ks` added (skipping the `"__w13b_cw__"` sentinel).
xa_air_l_dual_merge(Ks, Src, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false -> case (al_car(Ks) =:= "__w13b_cw__") of
            true -> xa_air_l_dual_merge(al_cdr(Ks), Src, M);
            false -> xa_air_l_dual_merge(al_cdr(Ks), Src, xa_sb_put(al_car(Ks), xa_sb_get_val(al_car(Ks), Src), M))
        end
    end.

%% Set `acc` plus each key of `ks` that set `b` holds (`in-p` true) or lacks (`in-p` nil).
xa_air_l_dual_filter(Ks, B, InP, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xa_air_l_dual_filter(
                al_cdr(Ks),
                B,
                InP,
                case ((not al_truthy(xa_sb_has_p(al_car(Ks), B))) =:= (not al_truthy(InP))) of
                    true -> xa_sb_put(al_car(Ks), true, Acc);
                    false -> Acc
                end
            )
    end.

%% Closed-world context `ctx` with escaped set (slot 3) `esc`, boxed-return set (slot 13) `noraw` and set (slot 14)
%% `skip` of the functions only ever entered from outside (xa-air-l-rcc-tail-map).
xa_air_l_dual_ctx(Ctx, Esc, Noraw, Skip) ->
    al_vec([
        al_at(Ctx, 0),
        al_at(Ctx, 1),
        al_at(Ctx, 2),
        Esc,
        al_at(Ctx, 4),
        al_at(Ctx, 5),
        al_at(Ctx, 6),
        al_at(Ctx, 7),
        al_at(Ctx, 8),
        al_at(Ctx, 9),
        al_at(Ctx, 10),
        al_at(Ctx, 11),
        al_at(Ctx, 12),
        Noraw,
        Skip
    ]).

%% True when context `ctx` keeps dual-entry candidate `nm` boxed-return (used as a value, or not always fresh).
xa_air_l_dual_noraw_p(Nm, Ctx) ->
    case (al_len(Ctx) > 13) of true -> xa_sb_has_p(Nm, al_at(Ctx, 13)); false -> nil end.

%% The set of functions only ever entered from outside that context `ctx` carries (slot 14), else nil.
xa_air_l_dual_skip(Ctx) ->
    case (al_len(Ctx) > 14) of
        true -> al_at(Ctx, 14);
        false -> nil
    end.

%% Closed-world W13-B worker name for non-escaped `def-` function `nm` (`_rmv`, `_rmv6` on Win64, or `_cwv2`).
xa_air_w13b_cw_wname(Nm, Sfx) ->
    ("__air_lam_" ++ (Nm ++ Sfx)).

%% Collect closed-world `def-` functions in `cands0` (not in `esc`, not in `duals`, free worker name) eligible for
%% W13-B `raw-mv` (`2 <= retcnt <= 8`) or `raw-f64-v2` (`> 8` raw f64 params on non-Win64), returning `nm -> wname`.
xa_air_w13b_cw_workers(Defs, Cands0, Esc, Duals, Fs, Win64P, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Acc;
        false ->
            D = al_car(Defs),
            Nm = al_nth(0, D),
            Rc = al_nth(2, D),
            Rcc = case is_list(Nm) of
                true -> xa_air_l_rcc_of(Nm, Fs);
                false -> nil
            end,
            Nf64 = case ((is_list(Rcc) andalso Rcc =/= []) andalso al_pairp(al_car(Rcc))) of
                true -> xa_air_l_dual_count_f64(al_car(Rcc), 0);
                false -> 0
            end,
            RmvP = (is_number(Rc) andalso (Rc >= 2) andalso (Rc =< 8)),
            V2P = ((not al_truthy(Win64P)) andalso (Nf64 > 8)),
            Sfx = case (al_truthy(RmvP) andalso al_truthy(Win64P)) of
                true -> "_rmv6";
                false -> case al_truthy(RmvP) of
                    true -> "_rmv";
                    false -> case al_truthy(V2P) of
                        true -> "_cwv2";
                        false -> nil
                    end
                end
            end,
            Wn = case (Sfx =:= nil orelse Sfx =:= []) of
                true -> nil;
                false -> xa_air_w13b_cw_wname(Nm, Sfx)
            end,
            Ok = case (not (Wn =:= nil orelse Wn =:= [])) of
                true ->
                    case is_list(Nm) of
                        true ->
                            case al_truthy(xa_sb_has_p(Nm, Cands0)) of
                                true ->
                                    ((not al_truthy(xa_sb_has_p(Nm, Esc))) andalso
                                        (not al_truthy(xa_sb_has_p(Nm, Duals))) andalso
                                        (not al_truthy(xa_sb_has_p(Wn, Fs))) andalso
                                        (not al_truthy(xa_sb_has_p(Wn, xa_air_l_dual_bind_names(al_nth(9, D), xa_air_l_dual_bind_names(al_nth(1, D), #{}))))));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_w13b_cw_workers(
                al_cdr(Defs),
                Cands0,
                Esc,
                Duals,
                Fs,
                Win64P,
                case al_truthy(Ok) of
                    true -> xa_sb_put(Nm, Wn, Acc);
                    false -> Acc
                end
            )
    end.

%% Tag a worker function's `fn-sigs` entry with internal `'w13b-worker` marker and `kind` (never set on user fns).
xa_air_w13b_mark_worker_sig(Sig, Kind) ->
    [
        al_nth(0, Sig),
        al_nth(1, Sig),
        al_nth(2, Sig),
        al_nth(3, Sig),
        al_nth(4, Sig),
        al_nth(5, Sig),
        'w13b-worker',
        Kind
    ].

%% Attach `"closed-world"` attribute to a lowered AIR-H function ONLY when its `fn-sigs` entry was marked by
%% `xa-air-w13b-cw-sigs` or `xa-air-l-dual-sigs-opts` (prevents arbitrary user functions named `__air_lam_*` from promoting).
xa_air_w13b_def_attrs(Fname, Fnsigs, Attrs) ->
    Sig = xa_sb_get_val(Fname, Fnsigs),
    case ((is_list(Sig) andalso Sig =/= []) andalso
        (xa_list_len(Sig) > 7) andalso
        (al_nth(6, Sig) =:= 'w13b-worker')) of
        true -> al_cons("closed-world", Attrs);
        false -> Attrs
    end.

%% Redirect `fn-sigs` entries for closed-world `def-` workers `ks` (`nm -> wn`) via `'dual wn` (no boxed wrapper).
xa_air_w13b_cw_sigs(Ks, Cwm, Fs) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Fs;
        false ->
            Nm = al_car(Ks),
            Wn = xa_sb_get_val(Nm, Cwm),
            Sig = xa_sb_get_val(Nm, Fs),
            Kind = case al_truthy(xa_air_w13b_ends_with_p(Wn, "_rmv6")) of
                true -> rmv6;
                false -> case al_truthy(xa_air_w13b_ends_with_p(Wn, "_rmv")) of
                    true -> rmv;
                    false -> cwv2
                end
            end,
            xa_air_w13b_cw_sigs(
                al_cdr(Ks),
                Cwm,
                xa_sb_put(
                    Nm,
                    [al_nth(0, Sig), al_nth(1, Sig), al_nth(2, Sig), al_nth(3, Sig), al_nth(4, Sig), nil, dual, Wn],
                    xa_sb_put(Wn, xa_air_w13b_mark_worker_sig(Sig, Kind), Fs)
                )
            )
    end.

%% Build a list of `n` `nil` forms for an unreachable closed-world `def-` stub body.
xa_air_w13b_n_nils(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_air_w13b_n_nils(al_wrap((N - 1)), al_cons(nil, Acc))
    end.

%% Tiny unreachable stub for a closed-world `def-` redirected to its worker `wn` (keeps `xfn_<fid>` defined for
%% static `fnclos` entries without calling `wn`).
xa_air_w13b_cw_stub(D) ->
    Rc = al_nth(2, D),
    Body = case (is_number(Rc) andalso (Rc >= 2)) of
        true -> [al_cons(values, xa_air_w13b_n_nils(Rc, nil))];
        false -> [nil]
    end,
    xa_dws_def_keep(
        D,
        [al_nth(0, D), al_nth(1, D), Rc, 0, Body, nil, nil, nil, al_nth(8, D), al_nth(9, D), nil, nil]
    ).

%% Emit the unreachable stub + closed-world worker `wn` for every definition in `rdefs` whose name is in `cwm`.
xa_air_w13b_cw_rename_defs(Rdefs, Cwm, Acc) ->
    case (Rdefs =:= nil orelse Rdefs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nd = al_car(Rdefs),
            Nm = al_nth(0, Nd),
            Wn = case is_list(Nm) of
                true -> xa_sb_get_val(Nm, Cwm);
                false -> nil
            end,
            xa_air_w13b_cw_rename_defs(
                al_cdr(Rdefs),
                Cwm,
                case (Wn =:= nil orelse Wn =:= []) of
                    true -> al_cons(Nd, Acc);
                    false -> [al_cons(Wn, al_cdr(Nd)) | al_cons(xa_air_w13b_cw_stub(Nd), Acc)]
                end
            )
    end.

%% Representations and rewritten definitions for the closed-world scan result `sr` (`(ctx . body-kinds)`) with the
%% dual-entry candidates of `dset` that have a direct call live (one only ever entered from outside gains nothing and,
%% when fresh, constrains no raw return, xa-air-l-rcc-tail-map), each one given a raw position split into its wrapper
%% and worker. A possibly shared definition that a candidate reaches through tail calls (`tr`) keeps a boxed return, as
%% the boxed candidate's tail call forces without dual entries. `sqs` are the definitions' setq sets
%% (xa-cwh-apply-defs). Returns `(fn-sigs defs)`.
xa_air_l_dual_finish(Defs, Sqs, Sr, Dset, FnSigs, Cmod, Tfn) ->
    Cands0 = xa_sb_get_val("__w13b_cw__", Dset),
    Dset0 = case (Cands0 =:= nil orelse Cands0 =:= []) of
        true -> Dset;
        false -> maps:remove("__w13b_cw__", Dset)
    end,
    Ctx = al_car(Sr),
    Esc = al_at(Ctx, 3),
    Rel = xa_air_l_dual_relevant(Defs, maps:keys(Dset0)),
    Sh = xa_air_l_dual_shared_set(Rel),
    Tr = xa_air_l_dual_tail_reach(maps:keys(Dset0), xa_air_l_dual_tail_callees(Rel, FnSigs, #{}), #{}),
    Eu = xa_air_l_dual_filter(maps:keys(Dset0), Esc, nil, Esc),
    Live = xa_air_l_dual_filter(maps:keys(Dset0), al_at(Ctx, 12), true, #{}),
    Outer = xa_air_l_dual_filter(
        maps:keys(xa_air_l_dual_filter(maps:keys(Dset0), al_at(Ctx, 12), nil, #{})),
        Esc,
        nil,
        #{}
    ),
    Fs0 = xa_air_l_rcc_apply(
        Defs,
        xa_air_l_dual_ctx(
            Ctx,
            xa_air_l_dual_filter(maps:keys(Eu), Live, nil, #{}),
            xa_air_l_dual_filter(
                maps:keys(Tr),
                Sh,
                true,
                xa_air_l_dual_filter(
                    maps:keys(Live),
                    Sh,
                    true,
                    xa_air_l_dual_filter(maps:keys(Esc), Live, true, #{})
                )
            ),
            xa_air_l_dual_filter(maps:keys(Outer), Sh, nil, #{})
        ),
        xa_air_l_dual_fp_cap(Cmod),
        FnSigs
    ),
    Fs = xa_air_l_dual_demote_t2_tails(Defs, Fs0, xa_air_l_dual_t1_cap(Cmod)),
    Duals = xa_air_l_dual_chosen(maps:keys(Live), Fs, #{}),
    Wctx = xa_air_l_dual_ctx(Ctx, xa_air_l_dual_filter(maps:keys(Eu), Duals, nil, #{}), #{}, #{}),
    Rdefs = xa_cwh_apply_defs(
        xa_air_l_cw_rewrite_defs(Defs, Wctx, al_cdr(Sr), Cmod, Tfn, nil),
        Sqs,
        al_at(Ctx, 10),
        nil
    ),
    Win64P = xa_tgt_win64_abi_p(xa_cmod_target_desc(Cmod)),
    W13bP = xa_air_w13b_mode_on_p(Cmod),
    Cwm = case ((not (Cands0 =:= nil orelse Cands0 =:= [])) andalso al_truthy(W13bP)) of
        true -> xa_air_w13b_cw_workers(Defs, Cands0, Esc, Duals, Fs, Win64P, #{});
        false -> #{}
    end,
    Fs1 = case (al_len(Duals) =:= 0) of
        true -> Fs;
        false -> xa_air_l_dual_sigs_opts(maps:keys(Duals), Fs, W13bP)
    end,
    Defs1 = case (al_len(Duals) =:= 0) of
        true -> Rdefs;
        false -> xa_air_l_dual_split(Defs, Rdefs, Duals, Cmod, nil)
    end,
    Fs2 = case (al_len(Cwm) =:= 0) of
        true -> Fs1;
        false -> xa_air_w13b_cw_sigs(maps:keys(Cwm), Cwm, Fs1)
    end,
    Defs2 = case (al_len(Cwm) =:= 0) of
        true -> Defs1;
        false -> xa_air_w13b_cw_rename_defs(Defs1, Cwm, nil)
    end,
    [Fs2, Defs2].

%% Map of each string definition name of `defs` to the set of definitions its body tail-calls (xa-air-l-rcc-tails).
xa_air_l_dual_tail_callees(Defs, FnSigs, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Acc;
        false ->
            Nm = al_nth(0, al_car(Defs)),
            xa_air_l_dual_tail_callees(
                al_cdr(Defs),
                FnSigs,
                case is_list(Nm) of
                    true ->
                        xa_sb_put(
                            Nm,
                            xa_air_l_rcc_tails(xa_air_l_rcc_push_last(al_nth(4, al_car(Defs)), nil), FnSigs, #{}),
                            Acc
                        );
                    false -> Acc
                end
            )
    end.

%% Set `seen` plus the names of worklist `ks` and, transitively, the definitions they tail-call (`tm`,
%% xa-air-l-dual-tail-callees).
xa_air_l_dual_tail_reach(Ks, Tm, Seen) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Seen;
        false -> case al_truthy(xa_sb_has_p(al_car(Ks), Seen)) of
            true -> xa_air_l_dual_tail_reach(al_cdr(Ks), Tm, Seen);
            false -> Cs = xa_sb_get_val(al_car(Ks), Tm),
            xa_air_l_dual_tail_reach(
                case (Cs =:= nil orelse Cs =:= []) of
                    true -> al_cdr(Ks);
                    false -> xa_append_fast(maps:keys(Cs), al_cdr(Ks))
                end,
                Tm,
                xa_sb_put(al_car(Ks), true, Seen)
            )
        end
    end.

%% The names among `ks` that the representation table `fs` gives a raw parameter or return, as a set.
xa_air_l_dual_chosen(Ks, Fs, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xa_air_l_dual_chosen(
                al_cdr(Ks),
                Fs,
                case al_null(xa_air_l_rcc_of(al_car(Ks), Fs)) of
                    true -> Acc;
                    false -> xa_sb_put(al_car(Ks), true, Acc)
                end
            )
    end.

%% Signatures with each dual-entry function `nm` of `ks` boxed again, its slots 6..7 (`'dual W`) sending direct calls
%% to the worker `W`, which carries `nm`'s representation (marked `'w13b-worker` only when `w13b-p` is true).
xa_air_l_dual_sigs_opts(Ks, Fs, W13bP) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Fs;
        false ->
            Nm = al_car(Ks),
            Sig = xa_sb_get_val(Nm, Fs),
            W = xa_air_l_dual_wname(Nm),
            xa_air_l_dual_sigs_opts(
                al_cdr(Ks),
                xa_sb_put(
                    Nm,
                    [al_nth(0, Sig), al_nth(1, Sig), al_nth(2, Sig), al_nth(3, Sig), al_nth(4, Sig), nil, dual, W],
                    xa_sb_put(
                        W,
                        case al_truthy(W13bP) of
                            true -> xa_air_w13b_mark_worker_sig(Sig, dual);
                            false -> Sig
                        end,
                        Fs
                    )
                ),
                W13bP
            )
    end.

%% Definitions `rdefs` (rewritten from `defs`, in order) with each dual-entry function replaced by its wrapper and then
%% its worker, so the worker's code directly follows the wrapper's; the worker passes the shared W13-C guard-elision hook.
xa_air_l_dual_split(Defs, Rdefs, Duals, Cmod, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Defs),
            Nd = al_car(Rdefs),
            xa_air_l_dual_split(
                al_cdr(Defs),
                al_cdr(Rdefs),
                Duals,
                Cmod,
                case (is_list(al_nth(0, D)) andalso al_truthy(xa_sb_has_p(al_nth(0, D), Duals))) of
                    true -> [xa_air_l_worker_drop_guards(al_cons(xa_air_l_dual_wname(al_nth(0, D)), al_cdr(Nd))) | al_cons(xa_air_l_dual_wrapper(D, Cmod), Acc)];
                    false -> al_cons(Nd, Acc)
                end
            )
    end.

%% Boxed wrapper of dual-entry definition `d`: its parameters and scalar guards, its struct guards (field 12) around one
%% call of the worker, and no return guard (the worker's result is checked or proven; a raw one is boxed here).
xa_air_l_dual_wrapper(D, Cmod) ->
    Call = [al_cons(al_sym(xa_air_l_dual_wname(al_nth(0, D))), xa_air_l_dual_syms(al_nth(9, D), nil))],
    Sgi = case (xa_list_len(D) > 12) of
        true -> al_nth(12, D);
        false -> nil
    end,
    Body = case (Sgi =:= nil orelse Sgi =:= []) of
        true -> Call;
        false ->
            xa_air_l_cw_rewrap_body(
                [Call, al_nth(1, Sgi), al_nth(2, Sgi), al_nth(3, Sgi), al_nth(4, Sgi)],
                nil,
                Cmod
            )
    end,
    xa_dws_def_keep(
        D,
        [
            al_nth(0, D),
            al_nth(1, D),
            al_nth(2, D),
            al_nth(3, D),
            Body,
            nil,
            al_nth(6, D),
            nil,
            al_nth(8, D),
            al_nth(9, D),
            nil,
            nil
        ]
    ).

%% Symbols of parameter names, in order.
xa_air_l_dual_syms(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_l_dual_syms(al_cdr(Names), al_cons(al_sym(al_car(Names)), Acc))
    end.

%% Set of the definitions of `defs` whose result may be an existing object (class not empty): the least fixpoint of the
%% classes, so a cycle of definitions with fresh leaves stays fresh. When the fuel runs out every definition counts.
xa_air_l_dual_shared_set(Defs) ->
    Dn = xa_air_l_dual_def_set(Defs, #{}),
    Lk = xa_air_l_dual_leak_map(Defs, Dn, #{}),
    Cls = xa_air_l_dual_class_fix(Defs, Dn, Lk, #{}, al_wrap((al_wrap((2 * xa_list_len(Defs))) + 4))),
    xa_air_l_dual_filter(maps:keys(Cls), Cls, true, #{}).

%% The definitions of `defs` whose classes those of the definitions named `ks` can depend on: those and, transitively,
%% every definition whose name occurs in their bodies.
xa_air_l_dual_relevant(Defs, Ks) ->
    Dm = xa_air_l_dual_body_map(Defs, #{}),
    xa_air_l_dual_keep_defs(Defs, xa_air_l_dual_reach(Ks, Dm, #{}), nil).

%% Map of each string definition name of `defs` to the list of its bodies (a name may be defined twice).
xa_air_l_dual_body_map(Defs, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Acc;
        false -> case is_list(al_nth(0, al_car(Defs))) of
            true -> xa_air_l_dual_body_map(
                al_cdr(Defs),
                xa_sb_put(
                    al_nth(0, al_car(Defs)),
                    al_cons(al_nth(4, al_car(Defs)), xa_sb_get_val(al_nth(0, al_car(Defs)), Acc)),
                    Acc
                )
            );
            false -> xa_air_l_dual_body_map(al_cdr(Defs), Acc)
        end
    end.

%% Set `seen` plus the names of worklist `ks` and, transitively, every definition name of `dm` in their bodies.
xa_air_l_dual_reach(Ks, Dm, Seen) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Seen;
        false -> case (al_truthy(xa_sb_has_p(al_car(Ks), Seen)) orelse (not al_truthy(xa_sb_has_p(al_car(Ks), Dm)))) of
            true -> xa_air_l_dual_reach(al_cdr(Ks), Dm, Seen);
            false -> xa_air_l_dual_reach(
                xa_air_l_dual_names_in(xa_sb_get_val(al_car(Ks), Dm), Dm, Seen, al_cdr(Ks)),
                Dm,
                xa_sb_put(al_car(Ks), true, Seen)
            )
        end
    end.

%% Worklist `ks` plus each definition name of `dm` not yet `seen` that occurs anywhere in the forms of worklist `stk`.
xa_air_l_dual_names_in(Stk, Dm, Seen, Ks) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Ks;
        false -> case al_pairp(al_car(Stk)) of
            true -> xa_air_l_dual_names_in(xa_air_l_dual_push_all(al_car(Stk), al_cdr(Stk)), Dm, Seen, Ks);
            false -> case (is_atom(al_car(Stk)) andalso (not al_null(al_car(Stk)))) of
                true -> N = al_str(al_car(Stk)),
                xa_air_l_dual_names_in(
                    al_cdr(Stk),
                    Dm,
                    Seen,
                    case (al_truthy(xa_sb_has_p(N, Dm)) andalso (not al_truthy(xa_sb_has_p(N, Seen)))) of
                        true -> al_cons(N, Ks);
                        false -> Ks
                    end
                );
                false -> xa_air_l_dual_names_in(al_cdr(Stk), Dm, Seen, Ks)
            end
        end
    end.

%% The definitions of `defs` named in set `keep`, in order.
xa_air_l_dual_keep_defs(Defs, Keep, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_list(al_nth(0, al_car(Defs))) andalso al_truthy(xa_sb_has_p(al_nth(0, al_car(Defs)), Keep))) of
            true -> xa_air_l_dual_keep_defs(al_cdr(Defs), Keep, al_cons(al_car(Defs), Acc));
            false -> xa_air_l_dual_keep_defs(al_cdr(Defs), Keep, Acc)
        end
    end.

%% Set of the string names of `defs`.
xa_air_l_dual_def_set(Defs, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Acc;
        false -> case is_list(al_nth(0, al_car(Defs))) of
            true -> xa_air_l_dual_def_set(al_cdr(Defs), xa_sb_put(al_nth(0, al_car(Defs)), true, Acc));
            false -> xa_air_l_dual_def_set(al_cdr(Defs), Acc)
        end
    end.

%% Iterate xa-air-l-dual-class-round over `defs` (names `dn`, leaky parameters `lk`) until no class `cls` (name ->
%% non-empty index list or `'all`) grows.
xa_air_l_dual_class_fix(Defs, Dn, Lk, Cls, Fuel) ->
    R = xa_air_l_dual_class_round(Defs, Dn, Lk, Cls, nil),
    case al_null(al_cdr(R)) of
        true -> al_car(R);
        false -> case (Fuel =< 0) of
            true -> xa_air_l_dual_all_map(maps:keys(Dn), #{});
            false -> xa_air_l_dual_class_fix(Defs, Dn, Lk, al_car(R), al_wrap((Fuel - 1)))
        end
    end.

%% Map of every name of `ks` to `'all`.
xa_air_l_dual_all_map(Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> xa_air_l_dual_all_map(al_cdr(Ks), xa_sb_put(al_car(Ks), all, Acc))
    end.

%% One round: reclass each definition of `defs` from the classes `cls` (`'all` for one that binds an f64 builtin name,
%% which the use counts of xa-air-l-dual-clear-p would misread). Returns `(cls . changed)`.
xa_air_l_dual_class_round(Defs, Dn, Lk, Cls, Changed) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> al_cons(Cls, Changed);
        false ->
            D = al_car(Defs),
            Nm = al_nth(0, D),
            Old = case is_list(Nm) of
                true -> xa_sb_get_val(Nm, Cls);
                false -> nil
            end,
            New = case ((not is_list(Nm)) orelse (Old =:= all)) of
                true -> Old;
                false -> case ((not (al_nth(3, D) =:= 0)) orelse al_truthy(xa_air_l_dual_shadow_p(D))) of
                    true -> all;
                    false -> xa_air_l_dual_unleaked(
                        xa_air_l_dual_class_p(xa_air_l_dual_tail_items(D), Dn, Cls, Old),
                        xa_sb_get_val(Nm, Lk)
                    )
                end
            end,
            Grew = (not (New =:= Old)),
            xa_air_l_dual_class_round(
                al_cdr(Defs),
                Dn,
                Lk,
                case al_truthy(Grew) of
                    true -> xa_sb_put(Nm, New, Cls);
                    false -> Cls
                end,
                case Changed of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Grew end
            )
    end.

%% Class `c`, or `'all` when it may hand back a parameter of `leaky` (indices, xa-air-l-dual-leak-map).
xa_air_l_dual_unleaked(C, Leaky) ->
    case ((is_list(C) andalso C =/= []) andalso al_truthy(xa_air_l_dual_any_ix_p(C, Leaky))) of
        true -> all;
        false -> C
    end.

%% True when an index of list `xs` is in list `ys`.
xa_air_l_dual_any_ix_p(Xs, Ys) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_l_dual_has_ix_p(al_car(Xs), Ys)) of
            true -> true;
            false -> xa_air_l_dual_any_ix_p(al_cdr(Xs), Ys)
        end
    end.

%% Map of each string definition name of `defs` to the indices of the parameters its body may keep or pass on (a use
%% that is neither a tail result, an unboxed f64 operand nor an argument of a tail call of a definition of `dn`).
xa_air_l_dual_leak_map(Defs, Dn, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Acc;
        false ->
            D = al_car(Defs),
            Nm = al_nth(0, D),
            xa_air_l_dual_leak_map(
                al_cdr(Defs),
                Dn,
                case is_list(Nm) of
                    true ->
                        xa_sb_put(
                            Nm,
                            xa_air_l_dual_leaky(
                                al_nth(9, D),
                                case al_pairp(al_nth(4, D)) of
                                    true -> al_nth(4, D);
                                    false -> nil
                                end,
                                Dn,
                                0,
                                xa_sb_get_val(Nm, Acc)
                            ),
                            Acc
                        );
                    false -> Acc
                end
            )
    end.

%% Indices from `i` of the names of `names` with another use in the forms `body` (xa-air-l-dual-leak-map), onto `acc`.
xa_air_l_dual_leaky(Names, Body, Dn, I, Acc) ->
    case (not (is_list(Names) andalso Names =/= [])) of
        true -> Acc;
        false ->
            xa_air_l_dual_leaky(
                al_cdr(Names),
                Body,
                Dn,
                al_wrap((I + 1)),
                case (is_list(al_car(Names)) andalso
                    (not (xa_air_l_dual_occ(Body, al_car(Names), 0) =:= al_wrap((xa_air_l_dual_safe(Body, al_car(Names), Dn, 0) + al_wrap((xa_air_l_dual_tailc(xa_air_l_dual_push_last(Body, nil), al_car(Names), 0) + xa_air_l_dual_tailargs(xa_air_l_dual_push_last(Body, nil), al_car(Names), Dn, 0)))))))) of
                    true -> al_cons(I, Acc);
                    false -> Acc
                end
            )
    end.

%% Arguments that are the symbol named `n` of the calls of definitions of `dn` in the tail positions of worklist `stk`
%% that end the function (not a `cond` test or an `and`/`or` operand before the last), onto `acc`: such a call hands
%% the argument back only as its callee's class says.
xa_air_l_dual_tailargs(Stk, N, Dn, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            H = case ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E)) andalso (not al_null(al_car(E)))) of
                true -> al_str(al_car(E));
                false -> ""
            end,
            Args = case (is_list(E) andalso E =/= []) of
                true -> al_cdr(E);
                false -> nil
            end,
            case (not (is_list(E) andalso E =/= [])) of
                true -> xa_air_l_dual_tailargs(Rem, N, Dn, Acc);
                false -> case (H =:= "if") of
                    true -> xa_air_l_dual_tailargs(
                        xa_air_l_dual_push_all(
                            case (is_list(Args) andalso Args =/= []) of
                                true -> al_cdr(Args);
                                false -> nil
                            end,
                            Rem
                        ),
                        N,
                        Dn,
                        Acc
                    );
                    false -> case (H =:= "cond") of
                        true -> xa_air_l_dual_tailargs(xa_air_l_dual_body_lasts(Args, Rem), N, Dn, Acc);
                        false -> case (H =:= "case") of
                            true -> xa_air_l_dual_tailargs(
                                xa_air_l_dual_body_lasts(
                                    case (is_list(Args) andalso Args =/= []) of
                                        true -> al_cdr(Args);
                                        false -> nil
                                    end,
                                    Rem
                                ),
                                N,
                                Dn,
                                Acc
                            );
                            false -> case ((H =:= "progn") orelse (H =:= "and") orelse (H =:= "or")) of
                                true -> xa_air_l_dual_tailargs(xa_air_l_dual_push_last(Args, Rem), N, Dn, Acc);
                                false -> case ((H =:= "when") orelse (H =:= "unless") orelse (H =:= "let") orelse (H =:= "let*")) of
                                    true -> xa_air_l_dual_tailargs(
                                        xa_air_l_dual_push_last(
                                            case (is_list(Args) andalso Args =/= []) of
                                                true -> al_cdr(Args);
                                                false -> nil
                                            end,
                                            Rem
                                        ),
                                        N,
                                        Dn,
                                        Acc
                                    );
                                    false -> case ((H =:= "mv-let") orelse (H =:= "bind")) of
                                        true -> xa_air_l_dual_tailargs(
                                            xa_air_l_dual_push_last(
                                                case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                    true -> al_cdr(al_cdr(Args));
                                                    false -> nil
                                                end,
                                                Rem
                                            ),
                                            N,
                                            Dn,
                                            Acc
                                        );
                                        false -> case al_truthy(xa_sb_has_p(H, Dn)) of
                                            true -> xa_air_l_dual_tailargs(Rem, N, Dn, xa_air_l_dual_occ_args(Args, N, Acc));
                                            false -> xa_air_l_dual_tailargs(Rem, N, Dn, Acc)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Worklist `stk` plus the last form of each clause of `cls` that has a body (a test-only `cond` clause has none).
xa_air_l_dual_body_lasts(Cls, Stk) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false -> case (al_pairp(al_car(Cls)) andalso al_pairp(al_cdr(al_car(Cls)))) of
            true -> xa_air_l_dual_body_lasts(al_cdr(Cls), al_cons(al_car(lists:reverse(al_car(Cls))), Stk));
            false -> xa_air_l_dual_body_lasts(al_cdr(Cls), Stk)
        end
    end.

%% Worklist `((form . bound))` of definition `d`: its last body form, with each parameter bound to `(index . guard)`.
xa_air_l_dual_tail_items(D) ->
    case al_pairp(al_nth(4, D)) of
        true ->
            [
                al_cons(al_car(lists:reverse(al_nth(4, D))), xa_air_l_dual_param_guards(
                    al_nth(9, D),
                    al_nth(6, D),
                    0,
                    xa_air_l_dual_bind_names(al_nth(1, D), #{})
                ))
            ];
        false -> nil
    end.

%% Map `acc` plus each parameter name of `names` (from index `i`) bound to `(i . guard)` (guard `t` when it has none).
xa_air_l_dual_param_guards(Names, Gs, I, Acc) ->
    case (not (is_list(Names) andalso Names =/= [])) of
        true -> Acc;
        false ->
            xa_air_l_dual_param_guards(
                al_cdr(Names),
                case (is_list(Gs) andalso Gs =/= []) of
                    true -> al_cdr(Gs);
                    false -> nil
                end,
                al_wrap((I + 1)),
                case is_list(al_car(Names)) of
                    true ->
                        xa_sb_put(
                            al_car(Names),
                            al_cons(I, case ((is_list(Gs) andalso Gs =/= []) andalso is_list(al_car(Gs))) of
                                true -> al_car(Gs);
                                false -> true
                            end),
                            Acc
                        );
                    false -> Acc
                end
            )
    end.

%% Map `acc` plus the binder names of `xs` (strings, symbols, `(name init)` or `((name type) init)` forms) bound to `t`.
xa_air_l_dual_bind_names(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> xa_air_l_dual_bind_names(al_cdr(Xs), xa_air_l_dual_bind_one(al_car(Xs), Acc))
    end.

%% Map `acc` plus the name binder `b` introduces.
xa_air_l_dual_bind_one(B, Acc) ->
    case is_list(B) of
        true -> xa_sb_put(B, true, Acc);
        false -> case (is_atom(B) andalso (not (B =:= nil orelse B =:= []))) of
            true -> xa_sb_put(al_str(B), true, Acc);
            false -> case (is_list(B) andalso B =/= []) of
                true -> xa_air_l_dual_bind_one(al_car(B), Acc);
                false -> Acc
            end
        end
    end.

%% Class of the values the worklist `stk` of `(form . bound)` items may return, joined onto `acc` (an index list, or
%% `'all`), given the definition names `dn` and the classes `cls`; `bound` maps the names in scope (a parameter to
%% `(index . guard)`, a clear `let` local to `('let init . bound)` (xa-air-l-dual-let-binds), any other binder to `t`),
%% which also shadow call heads.
xa_air_l_dual_class_p(Stk, Dn, Cls, Acc) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (Acc =:= all)) of
        true -> Acc;
        false ->
            E = al_car(al_car(Stk)),
            Bd = al_cdr(al_car(Stk)),
            Hd = case ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E)) andalso (not al_null(al_car(E)))) of
                true -> al_str(al_car(E));
                false -> nil
            end,
            Bn = case (Hd =:= nil orelse Hd =:= []) of
                true -> nil;
                false -> xa_bi_name(Hd)
            end,
            case (is_number(E) orelse is_float(E)) of
                true -> all;
                false -> case is_atom(E) of
                    true -> V = case (E =:= nil orelse E =:= []) of
                        true -> nil;
                        false -> xa_sb_get_val(al_str(E), Bd)
                    end,
                    case ((is_list(V) andalso V =/= []) andalso is_number(al_car(V))) of
                        true -> xa_air_l_dual_class_p(al_cdr(Stk), Dn, Cls, xa_air_l_dual_add_ix(al_car(V), Acc));
                        false -> case ((is_list(V) andalso V =/= []) andalso (al_car(V) =:= 'let')) of
                            true -> xa_air_l_dual_class_p(al_cons(al_cdr(V), al_cdr(Stk)), Dn, Cls, Acc);
                            false -> all
                        end
                    end;
                    false -> case ((Hd =:= nil orelse Hd =:= []) orelse al_truthy(xa_sb_has_p(Hd, Bd))) of
                        true -> all;
                        false -> case al_truthy(xa_sb_has_p(Hd, Dn)) of
                            true -> C = xa_sb_get_val(Hd, Cls),
                            case (C =:= all) of
                                true -> all;
                                false -> xa_air_l_dual_class_p(xa_air_l_dual_arg_items(C, al_cdr(E), Bd, al_cdr(Stk)), Dn, Cls, Acc)
                            end;
                            false -> case al_truthy(xa_air_l_dual_fresh_op_p(Bn)) of
                                true -> xa_air_l_dual_class_p(al_cdr(Stk), Dn, Cls, Acc);
                                false -> case (Bn =:= "f64") of
                                    true -> xa_air_l_dual_class_p(
                                        case al_truthy(xa_air_l_dual_int_p(xa_air_l_nth_or_nil(E, 1), Bd, Dn)) of
                                            true -> al_cdr(Stk);
                                            false -> al_cons(al_cons(xa_air_l_nth_or_nil(E, 1), Bd), al_cdr(Stk))
                                        end,
                                        Dn,
                                        Cls,
                                        Acc
                                    );
                                    false -> Ks = xa_air_l_dual_tails(E, Bn, Bd, Dn),
                                    case (Ks =:= bad) of
                                        true -> all;
                                        false -> xa_air_l_dual_class_p(xa_append_fast(Ks, al_cdr(Stk)), Dn, Cls, Acc)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Index list `acc` with `i` added.
xa_air_l_dual_add_ix(I, Acc) ->
    case al_truthy(xa_air_l_dual_has_ix_p(I, Acc)) of
        true -> Acc;
        false -> al_cons(I, Acc)
    end.

%% True when index `i` is in list `xs`.
xa_air_l_dual_has_ix_p(I, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= I) of
            true -> true;
            false -> xa_air_l_dual_has_ix_p(I, al_cdr(Xs))
        end
    end.

%% Worklist `stk` plus an item for each argument of `args` at an index of `ix` (a callee may hand those back).
xa_air_l_dual_arg_items(Ix, Args, Bd, Stk) ->
    case (Ix =:= nil orelse Ix =:= []) of
        true -> Stk;
        false ->
            xa_air_l_dual_arg_items(
                al_cdr(Ix),
                Args,
                Bd,
                al_cons(al_cons(xa_air_l_nth_or_nil(Args, al_car(Ix)), Bd), Stk)
            )
    end.

%% True for a builtin whose every result is a newly boxed float, or that never returns (`error`).
xa_air_l_dual_fresh_op_p(Bn) ->
    (is_list(Bn) andalso
        ((Bn =:= "f64+") orelse
            (Bn =:= "f64-") orelse
            (Bn =:= "f64*") orelse
            (Bn =:= "f64/") orelse
            (Bn =:= "f64sqrt") orelse
            (Bn =:= "f64-floor") orelse
            (Bn =:= "f64-ceil") orelse
            (Bn =:= "f64-trunc") orelse
            (Bn =:= "f64-vec-ref") orelse
            (Bn =:= "f32-vec-ref") orelse
            (Bn =:= "f64-vec-dot") orelse
            (Bn =:= "f32-vec-dot") orelse
            (Bn =:= "f32-vec-dot-at") orelse
            (Bn =:= "f64-vec-sum") orelse
            (Bn =:= "f32-vec-sum") orelse
            (Bn =:= "ext-bytes-f32-dot-at") orelse
            (Bn =:= "ext-bytes-f32-l2-at") orelse
            (Bn =:= "__xa_raw_f64_ref") orelse
            (Bn =:= "bits->f64") orelse
            (Bn =:= "bytes-f64-at") orelse
            (Bn =:= "ffi-read-f64") orelse
            (Bn =:= "ffi-read-f32") orelse
            (Bn =:= "ffi-f64-dot-ptr") orelse
            (Bn =:= "error"))).

%% True when `x` is never a float (so `(f64 x)` boxes a new one rather than returning `x`): an integer literal, a
%% parameter guarded as an integer, or a fixnum builtin call (no local or user definition `dn` of that name).
xa_air_l_dual_int_p(X, Bd, Dn) ->
    case is_number(X) of
        true -> true;
        false -> case is_atom(X) of
            true -> V = case (X =:= nil orelse X =:= []) of
                true -> nil;
                false -> xa_sb_get_val(al_str(X), Bd)
            end,
            ((is_list(V) andalso V =/= []) andalso
                is_number(al_car(V)) andalso
                ((al_cdr(V) =:= "i64") orelse (al_cdr(V) =:= "fix") orelse (al_cdr(V) =:= "int")));
            false -> case ((is_list(X) andalso X =/= []) andalso
                is_atom(al_car(X)) andalso
                (not al_null(al_car(X))) andalso
                (not al_truthy(xa_sb_has_p(al_str(al_car(X)), Bd))) andalso
                (al_truthy(xa_bi_alias_p(al_str(al_car(X)))) orelse
                    (not al_truthy(xa_sb_has_p(al_str(al_car(X)), Dn))))) of
                true -> H = xa_bi_name(al_str(al_car(X))),
                ((H =:= "fx+") orelse
                    (H =:= "fx-") orelse
                    (H =:= "fx*") orelse
                    (H =:= "fx/") orelse
                    (H =:= "fxmod") orelse
                    (H =:= "len"));
                false -> nil
            end
        end
    end.

%% Worklist items for the values form `e` (builtin head name `bn`, bound names `bd`, definition names `dn`) may return,
%% or `'bad` for a form this walk does not follow.
xa_air_l_dual_tails(E, Bn, Bd, Dn) ->
    case (Bn =:= "if") of
        true -> case (xa_list_len(E) =:= 4) of
            true -> [al_cons(al_nth(2, E), Bd), al_cons(al_nth(3, E), Bd)];
            false -> bad
        end;
        false -> case (Bn =:= "cond") of
            true -> xa_air_l_dual_clause_tails(al_cdr(E), Bd, true, nil);
            false -> case (Bn =:= "case") of
                true -> xa_air_l_dual_clause_tails(
                    case al_pairp(al_cdr(E)) of
                        true -> al_cdr(al_cdr(E));
                        false -> nil
                    end,
                    Bd,
                    nil,
                    nil
                );
                false -> case (Bn =:= "progn") of
                    true -> xa_air_l_dual_last(al_cdr(E), Bd);
                    false -> case ((Bn =:= "when") orelse (Bn =:= "unless")) of
                        true -> xa_air_l_dual_last(
                            case al_pairp(al_cdr(E)) of
                                true -> al_cdr(al_cdr(E));
                                false -> nil
                            end,
                            Bd
                        );
                        false -> case ((Bn =:= "let") orelse (Bn =:= "let*")) of
                            true -> Body = case al_pairp(al_cdr(E)) of
                                true -> al_cdr(al_cdr(E));
                                false -> nil
                            end,
                            xa_air_l_dual_last(Body, xa_air_l_dual_let_binds(al_nth(1, E), Body, (Bn =:= "let*"), Bd, Bd, Dn));
                            false -> case ((Bn =:= "mv-let") orelse (Bn =:= "bind")) of
                                true -> xa_air_l_dual_last(
                                    case (xa_list_len(E) >= 3) of
                                        true -> al_cdr(al_cdr(al_cdr(E)));
                                        false -> nil
                                    end,
                                    xa_air_l_dual_bind_names(al_nth(1, E), Bd)
                                );
                                false -> case ((Bn =:= "and") orelse (Bn =:= "or")) of
                                    true -> xa_air_l_dual_items(al_cdr(E), Bd, nil);
                                    false -> case (Bn =:= "->>") of
                                        true -> case (not al_pairp(al_cdr(E))) of
                                            true -> bad;
                                            false -> case al_null(al_cdr(al_cdr(E))) of
                                                true -> [al_cons(al_nth(1, E), Bd)];
                                                false -> S = al_car(lists:reverse(E)),
                                                [
                                                    al_cons(case is_atom(S) of
                                                        true -> [S];
                                                        false -> S
                                                    end, Bd)
                                                ]
                                            end
                                        end;
                                        false -> bad
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Items for the last forms of `cond` (`test-p`: a clause without a body yields its test) or `case` clauses `cls`.
xa_air_l_dual_clause_tails(Cls, Bd, TestP, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Acc;
        false -> case ((not al_pairp(al_car(Cls))) orelse
            ((not al_truthy(TestP)) andalso (not al_pairp(al_cdr(al_car(Cls)))))) of
            true -> bad;
            false -> xa_air_l_dual_clause_tails(
                al_cdr(Cls),
                Bd,
                TestP,
                al_cons(al_cons(al_car(lists:reverse(al_car(Cls))), Bd), Acc)
            )
        end
    end.

%% One item for the last form of body `forms`, or `'bad` when it is empty.
xa_air_l_dual_last(Forms, Bd) ->
    case (is_list(Forms) andalso Forms =/= []) of
        true -> [al_cons(al_car(lists:reverse(Forms)), Bd)];
        false -> bad
    end.

%% Items for every form of `xs` (each operand of `and`/`or` may be its value).
xa_air_l_dual_items(Xs, Bd, Acc) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_air_l_dual_items(al_cdr(Xs), Bd, al_cons(al_cons(al_car(Xs), Bd), Acc));
        false -> Acc
    end.

%% Bound map for the body `body` of a `let` (or, with `star`, a `let*`) with binders `bs`, extending `bd` (`bd0` is the
%% map outside the form): a binder clear in its scope (xa-air-l-dual-clear-p) maps to `('let init . bound)`, so a
%% result through it is its initial form's, any other to `t`.
xa_air_l_dual_let_binds(Bs, Body, Star, Bd0, Bd, Dn) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Bd;
        false ->
            B = al_car(Bs),
            N = xa_air_l_dual_binder_name(B),
            V = case (is_list(N) andalso
                (is_list(B) andalso B =/= []) andalso
                al_pairp(al_cdr(B)) andalso
                al_null(al_cdr(al_cdr(B))) andalso
                al_truthy(xa_air_l_dual_clear_p(N, xa_append_fast(al_cdr(Bs), Body), Body, Dn))) of
                true ->
                    ['let' | al_cons(al_nth(1, B), case al_truthy(Star) of
    true -> Bd;
    false -> Bd0
end)];
                false -> true
            end,
            xa_air_l_dual_let_binds(
                al_cdr(Bs),
                Body,
                Star,
                Bd0,
                case is_list(N) of
                    true -> xa_sb_put(N, V, Bd);
                    false -> Bd
                end,
                Dn
            )
    end.

%% Name a binder (`name`, `(name init)` or `((name type) init)`) introduces, or nil.
xa_air_l_dual_binder_name(B) ->
    case is_list(B) of
        true -> B;
        false -> case (is_atom(B) andalso (not (B =:= nil orelse B =:= []))) of
            true -> al_str(B);
            false -> case (is_list(B) andalso B =/= []) of
                true -> xa_air_l_dual_binder_name(al_car(B));
                false -> nil
            end
        end
    end.

%% True when every occurrence of the variable named `n` in the forms `scope` (the later binders and the body) is a
%% tail result of `body` or a direct operand of an unboxed f64 builtin, so its object can leave only as the result. Any
%% other use, a rebinding included, counts against it.
xa_air_l_dual_clear_p(N, Scope, Body, Dn) ->
    (xa_air_l_dual_occ(Scope, N, 0) =:= al_wrap((xa_air_l_dual_safe(Scope, N, Dn, 0) + xa_air_l_dual_tailc(xa_air_l_dual_push_last(Body, nil), N, 0)))).

%% Occurrences of the symbol named `n` anywhere in the forms of worklist `stk`, onto `acc`.
xa_air_l_dual_occ(Stk, N, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case al_pairp(al_car(Stk)) of
            true -> xa_air_l_dual_occ(xa_air_l_dual_push_all(al_car(Stk), al_cdr(Stk)), N, Acc);
            false -> case al_truthy(xa_air_l_dual_sym_is_p(al_car(Stk), N)) of
                true -> xa_air_l_dual_occ(al_cdr(Stk), N, al_wrap((Acc + 1)));
                false -> xa_air_l_dual_occ(al_cdr(Stk), N, Acc)
            end
        end
    end.

%% Occurrences of the symbol named `n` in the forms of worklist `stk` as a direct operand of an f64 builtin that the
%% unboxed convention consumes unboxed (xa-air-l-rcc-f64-op-class) and that neither keeps nor returns it.
xa_air_l_dual_safe(Stk, N, Dn, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case (not al_pairp(al_car(Stk))) of
            true -> xa_air_l_dual_safe(al_cdr(Stk), N, Dn, Acc);
            false -> E = al_car(Stk),
            Hd = case (is_atom(al_car(E)) andalso (not al_null(al_car(E)))) of
                true -> al_str(al_car(E));
                false -> nil
            end,
            K = case (is_list(Hd) andalso
                (not al_truthy(xa_sb_has_p(Hd, Dn))) andalso
                (xa_air_l_rcc_f64_op_class(xa_bi_name(Hd), nil) > 0)) of
                true -> xa_air_l_dual_occ_args(al_cdr(E), N, 0);
                false -> 0
            end,
            xa_air_l_dual_safe(xa_air_l_dual_push_all(E, al_cdr(Stk)), N, Dn, al_wrap((Acc + K)))
        end
    end.

%% Elements of `xs` that are the symbol named `n`, onto `acc`.
xa_air_l_dual_occ_args(Xs, N, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false ->
            xa_air_l_dual_occ_args(
                al_cdr(Xs),
                N,
                case al_truthy(xa_air_l_dual_sym_is_p(al_car(Xs), N)) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% True when `x` is the symbol named `n`.
xa_air_l_dual_sym_is_p(X, N) ->
    (is_atom(X) andalso (not (X =:= nil orelse X =:= [])) andalso (al_str(X) =:= N)).

%% Tail results of the forms of worklist `stk` that are the symbol named `n`, onto `acc` (the tail positions of
%% xa-air-l-dual-tails).
xa_air_l_dual_tailc(Stk, N, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            H = case ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E)) andalso (not al_null(al_car(E)))) of
                true -> al_str(al_car(E));
                false -> ""
            end,
            Args = case (is_list(E) andalso E =/= []) of
                true -> al_cdr(E);
                false -> nil
            end,
            case (not (is_list(E) andalso E =/= [])) of
                true -> xa_air_l_dual_tailc(
                    Rem,
                    N,
                    case al_truthy(xa_air_l_dual_sym_is_p(E, N)) of
                        true -> al_wrap((Acc + 1));
                        false -> Acc
                    end
                );
                false -> case (H =:= "if") of
                    true -> xa_air_l_dual_tailc(
                        xa_air_l_dual_push_all(
                            case (is_list(Args) andalso Args =/= []) of
                                true -> al_cdr(Args);
                                false -> nil
                            end,
                            Rem
                        ),
                        N,
                        Acc
                    );
                    false -> case (H =:= "cond") of
                        true -> xa_air_l_dual_tailc(xa_air_l_dual_clause_lasts(Args, Rem), N, Acc);
                        false -> case (H =:= "case") of
                            true -> xa_air_l_dual_tailc(
                                xa_air_l_dual_clause_lasts(
                                    case (is_list(Args) andalso Args =/= []) of
                                        true -> al_cdr(Args);
                                        false -> nil
                                    end,
                                    Rem
                                ),
                                N,
                                Acc
                            );
                            false -> case (H =:= "progn") of
                                true -> xa_air_l_dual_tailc(xa_air_l_dual_push_last(Args, Rem), N, Acc);
                                false -> case ((H =:= "when") orelse (H =:= "unless") orelse (H =:= "let") orelse (H =:= "let*")) of
                                    true -> xa_air_l_dual_tailc(
                                        xa_air_l_dual_push_last(
                                            case (is_list(Args) andalso Args =/= []) of
                                                true -> al_cdr(Args);
                                                false -> nil
                                            end,
                                            Rem
                                        ),
                                        N,
                                        Acc
                                    );
                                    false -> case ((H =:= "mv-let") orelse (H =:= "bind")) of
                                        true -> xa_air_l_dual_tailc(
                                            xa_air_l_dual_push_last(
                                                case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                    true -> al_cdr(al_cdr(Args));
                                                    false -> nil
                                                end,
                                                Rem
                                            ),
                                            N,
                                            Acc
                                        );
                                        false -> case ((H =:= "and") orelse (H =:= "or")) of
                                            true -> xa_air_l_dual_tailc(xa_air_l_dual_push_all(Args, Rem), N, Acc);
                                            false -> case ((H =:= "->>") andalso (is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                                                true -> xa_air_l_dual_tailc(al_cons(al_car(Args), Rem), N, Acc);
                                                false -> xa_air_l_dual_tailc(Rem, N, Acc)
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

%% Worklist `stk` plus the last form of each clause of `cls` (its test when it has no body).
xa_air_l_dual_clause_lasts(Cls, Stk) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false -> case al_pairp(al_car(Cls)) of
            true -> xa_air_l_dual_clause_lasts(al_cdr(Cls), al_cons(al_car(lists:reverse(al_car(Cls))), Stk));
            false -> xa_air_l_dual_clause_lasts(al_cdr(Cls), Stk)
        end
    end.

%% Worklist `stk` plus the last form of `forms`.
xa_air_l_dual_push_last(Forms, Stk) ->
    case (is_list(Forms) andalso Forms =/= []) of
        true -> al_cons(al_car(lists:reverse(Forms)), Stk);
        false -> Stk
    end.

%% Raw `f64` parameter budget for dual-entry analysis: 6 on Win64, 32 (Tier 1 + Tier 2) when W13-B is active, else 8.
xa_air_l_dual_fp_cap(Cmod) ->
    case al_truthy(xa_tgt_win64_abi_p(xa_cmod_target_desc(Cmod))) of
        true -> 6;
        false -> case al_truthy(xa_air_w13b_mode_on_p(Cmod)) of
            true -> 32;
            false -> 8
        end
    end.

%% Tier-1 FP register ceiling (non-self tailcalls demote Tier-2 callees to this limit): 6 Win64, 16 AArch64, 15 SysV.
xa_air_l_dual_t1_cap(Cmod) ->
    Td = xa_cmod_target_desc(Cmod),
    case al_truthy(xa_tgt_win64_abi_p(Td)) of
        true -> 6;
        false -> case ((not (Td =:= nil orelse Td =:= [])) andalso al_truthy(xa_tgt_a64_p(Td))) of
            true -> 16;
            false -> 15
        end
    end.

%% Collect `!map` of definitions whose `rcc` carries more than `t1-cap` raw `f64` parameters.
% local
% !unique: Acc: !map, -> !map
% -spec xa_air_l_dual_t2_cands(any(), any(), integer(), map()) -> map().
xa_air_l_dual_t2_cands(Defs, Fs, T1Cap, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Acc;
        false ->
            Nm = al_nth(0, al_car(Defs)),
            Rcc = case is_list(Nm) of
                true -> xa_air_l_rcc_of(Nm, Fs);
                false -> nil
            end,
            xa_air_l_dual_t2_cands(
                al_cdr(Defs),
                Fs,
                T1Cap,
                case ((is_list(Rcc) andalso Rcc =/= []) andalso
                    al_pairp(al_car(Rcc)) andalso
                    (xa_air_l_dual_count_f64(al_car(Rcc), 0) > T1Cap)) of
                    true -> al_put(Acc, Nm, true);
                    false -> Acc
                end
            )
    end.

%% Build per-function `!map` from `defs` and `sqs` (`fname -> (or sq t)`) so `xa-air-l-lower-def` skips re-scanning `body`.
% !unique: Acc: !map, -> !map
% -spec xa_air_l_cw_setq_map(any(), any(), map()) -> map().
xa_air_l_cw_setq_map(Defs, Sqs, Acc) ->
    case ((Defs =:= nil orelse Defs =:= []) orelse (Sqs =:= nil orelse Sqs =:= [])) of
        true -> Acc;
        false ->
            Nm = al_nth(0, al_car(Defs)),
            Sq = al_car(Sqs),
            xa_air_l_cw_setq_map(
                al_cdr(Defs),
                al_cdr(Sqs),
                case is_list(Nm) of
                    true ->
                        al_put(Acc, Nm, case (Sq =:= nil orelse Sq =:= []) of
                    true -> true;
                    false -> Sq
                end);
                    false -> Acc
                end
            )
    end.

%% Push pair elements of a (possibly improper) list onto a worklist, skipping atoms with zero allocation.
xa_air_l_rcc_push_items(E, Stk) ->
    case (is_list(E) andalso E =/= []) of
        true ->
            xa_air_l_rcc_push_items(
                al_cdr(E),
                case al_pairp(al_car(E)) of
                    true -> al_cons(al_car(E), Stk);
                    false -> Stk
                end
            );
        false -> Stk
    end.

%% Possibly-tail positions of an expression list body: push its last proper element without reversing.
xa_air_l_rcc_push_last(Body, Stk) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> Stk;
        false -> case al_pairp(al_cdr(Body)) of
            true -> xa_air_l_rcc_push_last(al_cdr(Body), Stk);
            false -> al_cons(al_car(Body), Stk)
        end
    end.

%% Demote Tier-2 (`> t1-cap`) raw `f64` parameters on any callee reached by a non-self tail call in `defs`.
xa_air_l_dual_demote_t2_tails(Defs, Fs, T1Cap) ->
    Cands = xa_air_l_dual_t2_cands(Defs, Fs, T1Cap, #{}),
    case (al_len(Cands) =:= 0) of
        true -> Fs;
        false ->
            Tmap = xa_air_l_rcc_tail_map(Defs, Cands, nil, #{}),
            Ks = maps:keys(Tmap),
            xa_air_l_dual_demote_t2_loop(Ks, Tmap, T1Cap, Fs)
    end.

%% Helper loop for xa-air-l-dual-demote-t2-tails: cap raw `f64` params of non-self tail-called callees at `t1-cap`.
xa_air_l_dual_demote_t2_loop(Ks, Tmap, T1Cap, Fs) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Fs;
        false ->
            Nm = al_car(Ks),
            Callers = xa_sb_get_val(Nm, Tmap),
            NonSelf = case (not (Callers =:= nil orelse Callers =:= [])) of
                true ->
                    xa_air_l_dual_has_other_key_p(maps:keys(Callers), Nm);
                false -> nil
            end,
            Rcc = case al_truthy(NonSelf) of
                true -> xa_air_l_rcc_of(Nm, Fs);
                false -> nil
            end,
            case ((is_list(Rcc) andalso Rcc =/= []) andalso
                al_pairp(al_car(Rcc)) andalso
                (xa_air_l_dual_count_f64(al_car(Rcc), 0) > T1Cap)) of
                true ->
                    Sig = xa_sb_get_val(Nm, Fs),
                    Nptys = xa_air_l_rcc_cap_ptys(al_car(Rcc), T1Cap, nil),
                    Nrcc = al_cons(Nptys, al_cdr(Rcc)),
                    Nsig = [al_nth(0, Sig), al_nth(1, Sig), al_nth(2, Sig), al_nth(3, Sig), al_nth(4, Sig), Nrcc],
                    xa_air_l_dual_demote_t2_loop(al_cdr(Ks), Tmap, T1Cap, xa_sb_put(Nm, Nsig, Fs));
                false -> xa_air_l_dual_demote_t2_loop(al_cdr(Ks), Tmap, T1Cap, Fs)
            end
    end.

%% True when list `ks` contains a name other than `self`.
xa_air_l_dual_has_other_key_p(Ks, Self) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case (not (al_car(Ks) =:= Self)) of
            true -> true;
            false -> xa_air_l_dual_has_other_key_p(al_cdr(Ks), Self)
        end
    end.

%% Count `"f64"` entries in representation list `ptys`.
xa_air_l_dual_count_f64(Ptys, Acc) ->
    case (Ptys =:= nil orelse Ptys =:= []) of
        true -> Acc;
        false -> case (al_car(Ptys) =:= "f64") of
            true -> xa_air_l_dual_count_f64(al_cdr(Ptys), al_wrap((Acc + 1)));
            false -> xa_air_l_dual_count_f64(al_cdr(Ptys), Acc)
        end
    end.

%% Audited cold-block noreturn error routines eligible for B3 box-at-sink (never store or return their argument).
xa_air_dual_b3_sinks() ->
    [
        "rt_err_expects",
        "rt_err_len_type",
        "rt_err_i64_val",
        "rt_err_type",
        "rt_err_not_num",
        "rt_err_not_str",
        "rt_err_not_vec",
        "rt_err_pair",
        "rt_err_arity",
        "rt_err_notfn",
        "rt_err_i64raw_ovf"
    ].

%% True when `name` is in the audited B3 cold-sink table.
xa_air_dual_b3_sink_p(Name) ->
    xa_air_dual_str_mem_p(Name, xa_air_dual_b3_sinks()).

%% True when string `s` appears in string list `xs`.
xa_air_dual_str_mem_p(S, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (S =:= al_car(Xs)) of
            true -> true;
            false -> xa_air_dual_str_mem_p(S, al_cdr(Xs))
        end
    end.

%% True when single convention atom `x` (symbol or string) equals `tag`.
xa_air_int_conv_atom_p(X, Tag) ->
    case is_atom(X) of
        true -> (al_str(X) =:= Tag);
        false -> case is_list(X) of
            true -> (X =:= Tag);
            false -> nil
        end
    end.

%% True when convention descriptor `conv` (symbol, string, or list of them) includes `tag`.
xa_air_int_conv_has_p(Conv, Tag) ->
    case (Conv =:= nil orelse Conv =:= []) of
        true -> nil;
        false -> case (is_list(Conv) andalso Conv =/= []) of
            true -> case al_truthy(xa_air_int_conv_atom_p(al_car(Conv), Tag)) of
                true -> true;
                false -> xa_air_int_conv_has_p(al_cdr(Conv), Tag)
            end;
            false -> xa_air_int_conv_atom_p(Conv, Tag)
        end
    end.

%% True when RA target `target` is AArch64.
xa_air_int_a64_p(Target) ->
    ((is_tuple(Target) andalso element(1, Target) =:= al_vec) andalso
        (xa_air_ra_tgt_name(Target) =:= "aarch64")).

%% True when RA target `target` is Windows x64 (`xmm0..xmm5` only).
xa_air_int_win64_p(Target) ->
    ((is_tuple(Target) andalso element(1, Target) =:= al_vec) andalso
        (xa_air_ra_tgt_name(Target) =:= "x86-64") andalso
        (xa_list_len(xa_air_ra_tgt_fp(Target)) =< 6)).

%% True when any representation in `reps` is SIMD (disqualifies scalar `raw-f64-v2` layout).
xa_air_int_has_simd_p(Reps) ->
    case (Reps =:= nil orelse Reps =:= []) of
        true -> nil;
        false -> case (xa_air_ra_rep_kind(xa_air_ra_norm_rep(al_car(Reps))) =:= simd) of
            true -> true;
            false -> xa_air_int_has_simd_p(al_cdr(Reps))
        end
    end.

%% GPR argument registers the direct conventions fill before TC `extra-args` (8 on AArch64, 6 on x86-64).
xa_air_int_gpr_arg_count(Target) ->
    case al_truthy(xa_air_int_a64_p(Target)) of
        true -> 8;
        false -> 6
    end.

%% FP argument registers the legacy conventions fill before TC `extra-args`: the first 8 FP registers of `target`, or
%% all of them when it has fewer (6 on Win64).
xa_air_int_fp_arg_count(Target) ->
    N = xa_list_len(xa_air_ra_tgt_fp(Target)),
    case (N < 8) of
        true -> N;
        false -> 8
    end.

%% FP argument register count under `raw-f64-v2`: 16 on AArch64 (`d0..d7, d16..d23`), 15 on x86-64 SysV
%% (`xmm0..xmm14`), 6 on Win64.
xa_air_int_fp_v2_count(Target) ->
    case al_truthy(xa_air_int_win64_p(Target)) of
        true -> 6;
        false -> case al_truthy(xa_air_int_a64_p(Target)) of
            true -> 16;
            false -> N = xa_list_len(xa_air_ra_tgt_fp(Target)),
            case (N < 15) of
                true -> N;
                false -> 15
            end
        end
    end.

%% Argument entries `(gpr I)`, `(fp REG)` or `(extra E RK)` of the ordered reps `reps` under legacy conventions.
xa_air_int_arg_entries(Reps, Target, Gidx, Fidx, Eidx, Acc) ->
    case (Reps =:= nil orelse Reps =:= []) of
        true -> Acc;
        false ->
            Rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(al_car(Reps))),
            FpP = ((Rk =:= fp) orelse (Rk =:= simd)),
            case (al_truthy(FpP) andalso (Fidx < xa_air_int_fp_arg_count(Target))) of
                true -> xa_air_int_arg_entries(
                    al_cdr(Reps),
                    Target,
                    Gidx,
                    al_wrap((Fidx + 1)),
                    Eidx,
                    al_cons([fp, al_nth(Fidx, xa_air_ra_tgt_fp(Target))], Acc)
                );
                false -> case al_truthy(FpP) of
                    true -> xa_air_int_arg_entries(
                        al_cdr(Reps),
                        Target,
                        Gidx,
                        al_wrap((Fidx + 1)),
                        al_wrap((Eidx + case (Rk =:= simd) of
                            true -> 2;
                            false -> 1
                        end)),
                        al_cons([extra, Eidx, Rk], Acc)
                    );
                    false -> case (Gidx < xa_air_int_gpr_arg_count(Target)) of
                        true -> xa_air_int_arg_entries(
                            al_cdr(Reps),
                            Target,
                            al_wrap((Gidx + 1)),
                            Fidx,
                            Eidx,
                            al_cons([gpr, Gidx], Acc)
                        );
                        false -> xa_air_int_arg_entries(
                            al_cdr(Reps),
                            Target,
                            al_wrap((Gidx + 1)),
                            Fidx,
                            al_wrap((Eidx + 1)),
                            al_cons([extra, Eidx, gpr], Acc)
                        )
                    end
                end
            end
    end.

%% Argument entries under `raw-f64-v2`: Tier-1 FP regs up to `fcap`, Tier-2 `(tier2 J)` for `fcap..31`, `(boxed)` >= 32.
xa_air_int_arg_entries_v2(Reps, Target, Fcap, Gcap, Gidx, Fidx, T2idx, Eidx, Acc) ->
    case (Reps =:= nil orelse Reps =:= []) of
        true -> al_cons(Acc, T2idx);
        false ->
            Rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(al_car(Reps))),
            FpP = (Rk =:= fp),
            case (al_truthy(FpP) andalso (Fidx < Fcap)) of
                true -> xa_air_int_arg_entries_v2(
                    al_cdr(Reps),
                    Target,
                    Fcap,
                    Gcap,
                    Gidx,
                    al_wrap((Fidx + 1)),
                    T2idx,
                    Eidx,
                    al_cons([fp, al_nth(Fidx, xa_air_ra_tgt_fp(Target))], Acc)
                );
                false -> case (al_truthy(FpP) andalso (Fidx < 32)) of
                    true -> xa_air_int_arg_entries_v2(
                        al_cdr(Reps),
                        Target,
                        Fcap,
                        Gcap,
                        Gidx,
                        al_wrap((Fidx + 1)),
                        al_wrap((T2idx + 1)),
                        Eidx,
                        al_cons([tier2, T2idx], Acc)
                    );
                    false -> case al_truthy(FpP) of
                        true -> xa_air_int_arg_entries_v2(
                            al_cdr(Reps),
                            Target,
                            Fcap,
                            Gcap,
                            Gidx,
                            al_wrap((Fidx + 1)),
                            T2idx,
                            Eidx,
                            al_cons([boxed], Acc)
                        );
                        false -> case (Gidx < Gcap) of
                            true -> xa_air_int_arg_entries_v2(
                                al_cdr(Reps),
                                Target,
                                Fcap,
                                Gcap,
                                al_wrap((Gidx + 1)),
                                Fidx,
                                T2idx,
                                Eidx,
                                al_cons([gpr, Gidx], Acc)
                            );
                            false -> xa_air_int_arg_entries_v2(
                                al_cdr(Reps),
                                Target,
                                Fcap,
                                Gcap,
                                al_wrap((Gidx + 1)),
                                Fidx,
                                T2idx,
                                al_wrap((Eidx + 1)),
                                al_cons([extra, Eidx, gpr], Acc)
                            )
                        end
                    end
                end
            end
    end.

%% Result entries `(gpr R)`, `(fp REG)`, `(mv-root K)` or overflow markers of ordered result reps `reps`.
xa_air_int_ret_entries_ex(Reps, Target, RawMvP, FretCap, Gidx, Fidx, Acc) ->
    case (Reps =:= nil orelse Reps =:= []) of
        true -> Acc;
        false ->
            Rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(al_car(Reps))),
            FpP = ((Rk =:= fp) orelse (Rk =:= simd)),
            Trets = xa_air_ra_tgt_rets(Target),
            case al_truthy(FpP) of
                true -> xa_air_int_ret_entries_ex(
                    al_cdr(Reps),
                    Target,
                    RawMvP,
                    FretCap,
                    Gidx,
                    al_wrap((Fidx + 1)),
                    al_cons(case (Fidx < FretCap) of
                        true -> [fp, al_nth(Fidx, xa_air_ra_tgt_fp(Target))];
                        false -> ['fp-overflow', Fidx]
                    end, Acc)
                );
                false -> case (Gidx < xa_list_len(Trets)) of
                    true -> xa_air_int_ret_entries_ex(
                        al_cdr(Reps),
                        Target,
                        RawMvP,
                        FretCap,
                        al_wrap((Gidx + 1)),
                        Fidx,
                        al_cons([gpr, al_nth(Gidx, Trets)], Acc)
                    );
                    false -> case al_truthy(RawMvP) of
                        true -> xa_air_int_ret_entries_ex(
                            al_cdr(Reps),
                            Target,
                            RawMvP,
                            FretCap,
                            al_wrap((Gidx + 1)),
                            Fidx,
                            al_cons(['gpr-overflow', Gidx], Acc)
                        );
                        false -> xa_air_int_ret_entries_ex(
                            al_cdr(Reps),
                            Target,
                            RawMvP,
                            FretCap,
                            al_wrap((Gidx + 1)),
                            Fidx,
                            al_cons(['mv-root', al_wrap((Gidx - xa_list_len(Trets)))], Acc)
                        )
                    end
                end
            end
    end.

%% Legacy wrapper for xa-air-int-ret-entries-ex.
xa_air_int_ret_entries(Reps, Target, Gidx, Fidx, Acc) ->
    xa_air_int_ret_entries_ex(Reps, Target, nil, xa_air_int_fp_arg_count(Target), Gidx, Fidx, Acc).

%% Layout `(args-vec rets-vec (n-fp-reg m-tier2 n-fp-ret))` of a signature under convention `conv` (`legacy`,
%% `raw-f64-v2`, `raw-mv`, or a list of conventions). SIMD params or Win64 keep legacy argument layout.
xa_air_int_arg_layout(Target, Conv, Preps, Rreps) ->
    V2Req = xa_air_int_conv_has_p(Conv, "raw-f64-v2"),
    V2P = case al_truthy(V2Req) of
        true ->
            ((not al_truthy(xa_air_int_win64_p(Target))) andalso
                (not al_truthy(xa_air_int_has_simd_p(Preps))));
        false -> nil
    end,
    RmvP = xa_air_int_conv_has_p(Conv, "raw-mv"),
    Fcap = case al_truthy(V2P) of
        true -> xa_air_int_fp_v2_count(Target);
        false -> xa_air_int_fp_arg_count(Target)
    end,
    FretCap = xa_air_int_fp_arg_count(Target),
    Ares = case al_truthy(V2P) of
        true -> xa_air_int_arg_entries_v2(Preps, Target, Fcap, xa_air_int_gpr_arg_count(Target), 0, 0, 0, 0, nil);
        false -> al_cons(xa_air_int_arg_entries(Preps, Target, 0, 0, 0, nil), 0)
    end,
    Arents = xa_air_list_to_vec(lists:reverse(al_car(Ares))),
    MT2 = al_cdr(Ares),
    Rrents = xa_air_list_to_vec(lists:reverse(xa_air_int_ret_entries_ex(Rreps, Target, RmvP, FretCap, 0, 0, nil))),
    [Arents, Rrents, [Fcap, MT2, FretCap]].

%% Argument entry of position `pos` in layout `lay`.
xa_air_int_arg_slot(Lay, Pos) ->
    al_at(al_nth(0, Lay), Pos).

%% Result entry of position `pos` in layout `lay`.
xa_air_int_ret_slot(Lay, Pos) ->
    al_at(al_nth(1, Lay), Pos).

%% Number of Tier-2 outgoing/incoming stack slots in layout `lay` (0 when nil or legacy).
xa_air_int_tier2_count(Lay) ->
    case (Lay =:= nil orelse Lay =:= []) of
        true -> 0;
        false -> al_nth(1, al_nth(2, Lay))
    end.

%% 16-byte aligned stack area in bytes for `m` Tier-2 8-byte slots (0 when `m <= 0`).
xa_air_int_tier2_bytes(M) ->
    case (M =< 0) of
        true -> 0;
        false -> al_wrap((al_wrap(al_div(al_wrap((al_wrap((M * 8)) + 15)), 16)) * 16))
    end.

%% True when the `fidx`-th FP/SIMD-class argument travels in an FP register under layout `lay` (nil: today's rule).
% -spec xa_air_int_fp_arg_reg_p(any(), any()) -> boolean().
xa_air_int_fp_arg_reg_p(Lay, Fidx) ->
    (Fidx < case (Lay =:= nil orelse Lay =:= []) of
    true -> 8;
    false -> al_nth(0, al_nth(2, Lay))
end).

%% True when the `fidx`-th FP/SIMD-class result returns in an FP register under layout `lay` (nil: today's rule).
% -spec xa_air_int_fp_ret_reg_p(any(), any()) -> boolean().
xa_air_int_fp_ret_reg_p(Lay, Fidx) ->
    (Fidx < case (Lay =:= nil orelse Lay =:= []) of
    true -> 8;
    false -> al_nth(2, al_nth(2, Lay))
end).

%% Extract the `(convs (params ...) (rets ...))` payload of an instruction or terminator's `(attr abi ...)` clause.
xa_air_int_abi_attr(Ins) ->
    Tag = case (is_tuple(Ins) andalso element(1, Ins) =:= al_vec) of
        true -> al_at(Ins, 0);
        false -> case (is_list(Ins) andalso Ins =/= []) of
            true -> al_car(Ins);
            false -> nil
        end
    end,
    case (Tag =:= nil orelse Tag =:= []) of
        true -> nil;
        false ->
            Attrs = case (Tag =:= 'air-inst') of
                true -> xa_air_inst_attrs(Ins);
                false -> case (Tag =:= 'air-term') of
                    true -> xa_air_term_attrs(Ins);
                    false -> nil
                end
            end,
            Av = case (Attrs =:= nil orelse Attrs =:= []) of
                true -> nil;
                false -> xa_air_v_get_attr(Attrs, "abi")
            end,
            case ((is_list(Av) andalso Av =/= []) andalso al_pairp(al_cdr(Av))) of
                true -> al_cdr(Av);
                false -> nil
            end
    end.

%% True when call instruction `ins` carries a `raw-mv` ABI clause.
xa_air_int_call_raw_mv_p(Ins) ->
    Abi = xa_air_int_abi_attr(Ins),
    case (is_list(Abi) andalso Abi =/= []) of
        true ->
            xa_air_int_conv_has_p(al_nth(0, Abi), "raw-mv");
        false -> nil
    end.

%% True when AIR function `air-fn` carries the `raw-mv` attribute.
xa_air_int_fn_raw_mv_p(AirFn) ->
    case (is_list(AirFn) andalso AirFn =/= []) of
        true ->
            case (al_car(AirFn) =:= 'air-fn') of
                true ->
                    xa_air_v_has_attr_p(xa_air_fn_attrs(AirFn), "raw-mv");
                false -> nil
            end;
        false -> nil
    end.

%% True when AIR function `air-fn` carries the `raw-f64-v2` attribute.
xa_air_int_fn_v2_p(AirFn) ->
    case (is_list(AirFn) andalso AirFn =/= []) of
        true ->
            case (al_car(AirFn) =:= 'air-fn') of
                true ->
                    xa_air_v_has_attr_p(xa_air_fn_attrs(AirFn), "raw-f64-v2");
                false -> nil
            end;
        false -> nil
    end.

%% Layout a call-side consumer derives from the call instruction `ins` alone (its `(attr abi ...)` clause), or nil
%% for today's legacy convention.
xa_air_int_call_layout(Ins, Target) ->
    Abi = xa_air_int_abi_attr(Ins),
    case ((Abi =:= nil orelse Abi =:= []) orelse
        (not (is_tuple(Target) andalso element(1, Target) =:= al_vec))) of
        true -> nil;
        false ->
            Convs = al_nth(0, Abi),
            Preps = case (al_pairp(al_nth(1, Abi)) andalso (al_car(al_nth(1, Abi)) =:= params)) of
                true -> al_cdr(al_nth(1, Abi));
                false -> nil
            end,
            Rreps = case (al_pairp(al_nth(2, Abi)) andalso (al_car(al_nth(2, Abi)) =:= rets)) of
                true -> al_cdr(al_nth(2, Abi));
                false -> nil
            end,
            xa_air_int_arg_layout(Target, Convs, Preps, Rreps)
    end.

%% Declared types of the AIR parameters `params` (untyped ones as "val"), onto `acc` (reversed).
xa_air_int_param_types(Params, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            Pty = xa_air_v_param_type(al_car(Params)),
            xa_air_int_param_types(
                al_cdr(Params),
                al_cons(case (Pty =:= nil orelse Pty =:= []) of
                    true -> "val";
                    false -> Pty
                end, Acc)
            )
    end.

%% Representations of the entry-block parameter vreg ids `params` in `vregs` (unknown ones as "val"), onto `acc`.
xa_air_int_mfn_param_reps(Vregs, Params, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            Rep = xa_air_ra_vid_rep(Vregs, al_car(Params)),
            xa_air_int_mfn_param_reps(
                Vregs,
                al_cdr(Params),
                al_cons(case (Rep =:= nil orelse Rep =:= []) of
                    true -> "val";
                    false -> Rep
                end, Acc)
            )
    end.

%% Convention list derived from an AIR function's attributes (`raw-f64-v2` and/or `raw-mv`, or `'legacy`).
xa_air_int_fn_conv(Attrs) ->
    C0 = case al_truthy(xa_air_v_has_attr_p(Attrs, "raw-mv")) of
        true -> ['raw-mv'];
        false -> nil
    end,
    C1 = case al_truthy(xa_air_v_has_attr_p(Attrs, "raw-f64-v2")) of
        true -> al_cons('raw-f64-v2', C0);
        false -> C0
    end,
    case (C1 =:= nil orelse C1 =:= []) of
        true -> legacy;
        false -> C1
    end.

%% Layout of the own signature of `fn` (an AIR function: parameters and results; an RA `ra-mfn`: its entry-block
%% parameters and function attributes from slot 6) under `target`, read by entry, return and RA-preference consumers;
%% nil without a function or target.
xa_air_int_fn_layout(Fn, Target) ->
    case (not (is_tuple(Target) andalso element(1, Target) =:= al_vec)) of
        true -> nil;
        false -> case ((is_list(Fn) andalso Fn =/= []) andalso (al_car(Fn) =:= 'air-fn')) of
            true -> xa_air_int_arg_layout(
                Target,
                xa_air_int_fn_conv(xa_air_fn_attrs(Fn)),
                lists:reverse(xa_air_int_param_types(xa_air_fn_params(Fn), nil)),
                xa_air_fn_rets(Fn)
            );
            false -> case ((is_tuple(Fn) andalso element(1, Fn) =:= al_vec) andalso
                (al_len(Fn) > 3) andalso
                (al_at(Fn, 0) =:= 'ra-mfn')) of
                true -> Blks = al_at(Fn, 3),
                Preps = case (al_len(Blks) > 0) of
                    true -> lists:reverse(xa_air_int_mfn_param_reps(al_at(Fn, 2), al_at(al_at(Blks, 0), 3), nil));
                    false -> nil
                end,
                Attrs = case (al_len(Fn) > 6) of
                    true -> al_at(Fn, 6);
                    false -> nil
                end,
                Conv = xa_air_int_fn_conv(Attrs),
                xa_air_int_arg_layout(Target, Conv, Preps, nil);
                false -> nil
            end
        end
    end.

%% Layout a block terminator `tm` (op `tm-op`) passes its operands under: the function's own layout `fn-lay` for `ret`,
%% the call layout for `tailcall` / `tailcall.u`, else nil (today's convention).
xa_air_int_term_layout(Tm, TmOp, FnLay, Target) ->
    case (TmOp =:= "ret") of
        true -> FnLay;
        false -> case ((TmOp =:= "tailcall") orelse (TmOp =:= "tailcall.u")) of
            true -> xa_air_int_call_layout(Tm, Target);
            false -> nil
        end
    end.

%% Format ordered `(POS REP CLASS LOC)` rows for parameter or result vector `svec` and rep list `reps`.
xa_air_dual_desc_rows(Reps, Svec, Pos, Acc) ->
    case ((Reps =:= nil orelse Reps =:= []) orelse (Pos >= al_len(Svec))) of
        true -> lists:reverse(Acc);
        false ->
            Slot = al_at(Svec, Pos),
            Cls = al_car(Slot),
            Loc = case (Cls =:= extra) of
                true -> [al_nth(1, Slot), al_nth(2, Slot)];
                false -> case al_pairp(al_cdr(Slot)) of
                    true -> al_nth(1, Slot);
                    false -> nil
                end
            end,
            xa_air_dual_desc_rows(
                al_cdr(Reps),
                Svec,
                al_wrap((Pos + 1)),
                al_cons([Pos, al_str(al_car(Reps)), Cls, Loc], Acc)
            )
    end.

%% Stage-0 32-bit FNV-1a hash of string `s` starting from seed `h` (used for deterministic 16-hex worker-sym aliases).
xa_air_dual_fnv32(S, I, N, H) ->
    case (I >= N) of
        true -> H;
        false -> xa_air_dual_fnv32(S, al_wrap((I + 1)), N, (((H bxor al_at(S, I)) * 16777619) band 4294967295))
    end.

%% Format unsigned 32-bit integer `v` as 8 lowercase hex characters.
xa_air_dual_hex8(V, I, Acc) ->
    case (I >= 8) of
        true -> Acc;
        false ->
            D = ((V bsr (al_wrap((al_wrap((7 - I)) * 4)) band 63)) band 15),
            Ch = al_sub("0123456789abcdef", D, al_wrap((D + 1))),
            xa_air_dual_hex8(V, al_wrap((I + 1)), (Acc ++ Ch))
    end.

%% Extract `(dropped-guards ...)` list recorded by `xa-air-l-worker-drop-guards` on `attrs`, or nil if none.
xa_air_dual_dropped_guards(Attrs) ->
    case (not (is_list(Attrs) andalso Attrs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Attrs)) andalso (al_str(al_car(al_car(Attrs))) =:= "dropped-guards")) of
            true -> al_cdr(al_car(Attrs));
            false -> xa_air_dual_dropped_guards(al_cdr(Attrs))
        end
    end.

%% Extract explicit `(worker-sym "...")` attribute from `attrs`, or nil.
xa_air_dual_attr_wsym(Attrs) ->
    case (not (is_list(Attrs) andalso Attrs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Attrs)) andalso
            al_pairp(al_cdr(al_car(Attrs))) andalso
            (al_str(al_car(al_car(Attrs))) =:= "worker-sym") andalso
            is_list(al_nth(1, al_car(Attrs)))) of
            true -> al_nth(1, al_car(Attrs));
            false -> xa_air_dual_attr_wsym(al_cdr(Attrs))
        end
    end.

%% Derive hidden global worker alias `__air_w_<h16>_<name>` from worker function `fn`, target `tgt`, reps and dropped
%% guard set (uses explicit `(worker-sym ...)` attr when already attached).
xa_air_dual_worker_sym(Fn, Target, Preps, Rreps, Dropped) ->
    Ex = xa_air_dual_attr_wsym(xa_air_fn_attrs(Fn)),
    case is_list(Ex) of
        true -> Ex;
        false ->
            Nm = xa_air_fn_name(Fn),
            Base = case ((al_len(Nm) >= 14) andalso
                al_truthy(string_eq_at(Nm, 0, "__air_lam_")) andalso
                al_truthy(string_eq_at(Nm, al_wrap((al_len(Nm) - 4)), "_f64"))) of
                true -> al_sub(Nm, 10, al_wrap((al_len(Nm) - 4)));
                false -> Nm
            end,
            Tstr = case ((is_list(Target) andalso Target =/= []) andalso (xa_list_len(Target) > 0)) of
                true -> al_str(al_car(Target));
                false -> "x64"
            end,
            Canon = xa_std_format_sexp([Tstr, Base, Preps, Rreps, Dropped]),
            N = al_len(Canon),
            H1 = xa_air_dual_fnv32(Canon, 0, N, 2166136261),
            H2 = xa_air_dual_fnv32(Canon, 0, N, 3735928559),
            H16 = (xa_air_dual_hex8(H1, 0, "") ++ xa_air_dual_hex8(H2, 0, "")),
            ("__air_w_" ++ (H16 ++ ("_" ++ Base)))
    end.

%% Build exact Section 7.4 emitter-produced `(abi-desc "<worker-sym>" (params (POS REP CLASS LOC) ...) (rets ...)
%% (dropped-guards (I FACT) ...))` records for finalized internal `"closed-world"` workers of verified `lmod`.
xa_air_dual_abi_desc_records(Fns, Target, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            IsW = case (is_list(Fn) andalso Fn =/= []) of
                true ->
                    case (al_car(Fn) =:= 'air-fn') of
                        true ->
                            case al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "closed-world")) of
                                true ->
                                    (al_len(xa_air_fn_blocks(Fn)) > 0);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case (not al_truthy(IsW)) of
                true -> xa_air_dual_abi_desc_records(al_cdr(Fns), Target, Acc);
                false ->
                    Lay = xa_air_int_fn_layout(Fn, Target),
                    Preps = lists:reverse(xa_air_int_param_types(xa_air_fn_params(Fn), nil)),
                    Rreps = xa_air_fn_rets(Fn),
                    Prows = xa_air_dual_desc_rows(Preps, al_nth(0, Lay), 0, nil),
                    Rrows = xa_air_dual_desc_rows(Rreps, al_nth(1, Lay), 0, nil),
                    Dropped = xa_air_dual_dropped_guards(xa_air_fn_attrs(Fn)),
                    Wsym = xa_air_dual_worker_sym(Fn, Target, Preps, Rreps, Dropped),
                    Rec = ['abi-desc', Wsym, al_cons(params, Prows), al_cons(rets, Rrows), al_cons('dropped-guards', Dropped)],
                    xa_air_dual_abi_desc_records(al_cdr(Fns), Target, al_cons(Rec, Acc))
            end
    end.

%% Extract the serialized `abi-desc` payload string from an XAO1 text object (XAO7 stays unmodified until W13-Z), or nil.
xa_air_dual_abi_desc_extract(Xao7P, Obj) ->
    case ((not is_list(Obj)) orelse al_truthy(Xao7P)) of
        true -> nil;
        false -> P = string_find(Obj, "\n;; ABI-DESC ", 0),
        case ((P =:= nil orelse P =:= []) orelse (P < 0)) of
            true -> nil;
            false ->
                S = al_wrap((P + 13)),
                E = string_find(Obj, "\n", S),
                case ((E =:= nil orelse E =:= []) orelse (E < 0)) of
                    true -> al_sub(Obj, S, al_len(Obj));
                    false -> al_sub(Obj, S, E)
                end
        end
    end.

%% XAO object `obj` (XAO1 text or XAO7 bytes per `xao7-p`) of module `cmod` extended with one `(abi-desc ...)` record per
%% finalized, verified `"closed-world"` worker of AIR-L module `lmod`; XAO7 is left unmodified until W13-Z adds the named
%% section to `xal-xao7-sec-names` so `xal-decode-xao2` / `alien-link` always see valid XAO7 headers.
xa_air_dual_abi_desc(Cmod, Lmod, Xao7P, Obj) ->
    case (al_truthy(Xao7P) orelse
        (Lmod =:= nil orelse Lmod =:= []) orelse
        (not ((is_list(Lmod) andalso Lmod =/= []) andalso (al_car(Lmod) =:= 'air-mod'))) orelse
        (not is_list(Obj))) of
        true -> Obj;
        false ->
            Td = case (Cmod =:= nil orelse Cmod =:= []) of
                true -> nil;
                false -> xa_cmod_target_desc(Cmod)
            end,
            Tgt = case ((not (Td =:= nil orelse Td =:= [])) andalso al_truthy(xa_tgt_a64_p(Td))) of
                true -> xa_air_ra_target_a64();
                false -> xa_air_ra_target_for_x64_td(Td)
            end,
            Recs = xa_air_dual_abi_desc_records(xa_air_mod_funcs(Lmod), Tgt, nil),
            case (Recs =:= nil orelse Recs =:= []) of
                true -> Obj;
                false ->
                    Vok = ((not al_truthy(xa_air_err_p(xa_air_verify_mod(Lmod)))) andalso
                        al_null(xa_air_w13b_verify_abi_mod(Lmod))),
                    case (not al_truthy(Vok)) of
                        true -> Obj;
                        false -> (Obj ++ ("\n;; ABI-DESC " ++ (xa_std_format_sexp(Recs) ++ "\n")))
                    end
            end
    end.

%% Safe map lookup returning nil when key `k` is absent from map `m`.
xa_air_w13b_mget(M, K) ->
    case ((not (M =:= nil orelse M =:= [])) andalso maps:is_key(K, M)) of
        true -> maps:get(K, M, nil);
        false -> nil
    end.

%% True when function `fn` has an attribute that disqualifies closed-world `raw-mv` / `raw-f64-v2` promotion.
xa_air_w13b_fn_esc_attr_p(Fn) ->
    Attrs = xa_air_fn_attrs(Fn),
    case xa_air_v_has_attr_p(Attrs, "entry") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_v_has_attr_p(Attrs, "ffi-export") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_air_v_has_attr_p(Attrs, "prof") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xa_air_v_has_attr_p(Attrs, "prof-id") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xa_air_v_has_attr_p(Attrs, "no-tc") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case xa_air_v_has_attr_p(Attrs, "isr") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    xa_air_v_has_attr_p(Attrs, "abi-entry")
                                            end
                                    end
                            end
                    end
            end
    end.

%% Record any symbol operands referencing module functions in a flat operand list `ops` into `!map` `esc`.
% local
% !unique: Esc: !map, -> !map
% -spec xa_air_w13b_esc_flat_u(any(), any(), map()) -> map().
xa_air_w13b_esc_flat_u(Ops, Fm, Esc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Esc;
        false ->
            Op = al_car(Ops),
            case (xa_air_v_op_tag(Op) =:= 'imm-sym') of
                true ->
                    S = al_str(xa_air_v_op_arg1(Op)),
                    xa_air_w13b_esc_flat_u(
                        al_cdr(Ops),
                        Fm,
                        case maps:is_key(S, Fm) of
                            true -> al_put(Esc, S, true);
                            false -> Esc
                        end
                    );
                false -> xa_air_w13b_esc_flat_u(al_cdr(Ops), Fm, Esc)
            end
    end.

%% Record any symbol operands referencing module functions in `ops` (including `blk-ref`/`sw-arm` args) into `!map` `esc`.
% local
% !unique: Esc: !map, -> !map
% -spec xa_air_w13b_esc_ops_u(any(), any(), map()) -> map().
xa_air_w13b_esc_ops_u(Ops, Fm, Esc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Esc;
        false ->
            Op = al_car(Ops),
            Tag = xa_air_v_op_tag(Op),
            case (Tag =:= 'imm-sym') of
                true -> S = al_str(xa_air_v_op_arg1(Op)),
                xa_air_w13b_esc_ops_u(
                    al_cdr(Ops),
                    Fm,
                    case maps:is_key(S, Fm) of
                        true -> al_put(Esc, S, true);
                        false -> Esc
                    end
                );
                false -> case (Tag =:= 'blk-ref') of
                    true -> xa_air_w13b_esc_ops_u(al_cdr(Ops), Fm, xa_air_w13b_esc_flat_u(xa_air_v_op_arg2(Op), Fm, Esc));
                    false -> case ((Tag =:= 'sw-arm') andalso (xa_air_v_op_tag(xa_air_v_op_arg2(Op)) =:= 'blk-ref')) of
                        true -> xa_air_w13b_esc_ops_u(
                            al_cdr(Ops),
                            Fm,
                            xa_air_w13b_esc_flat_u(xa_air_v_op_arg2(xa_air_v_op_arg2(Op)), Fm, Esc)
                        );
                        false -> xa_air_w13b_esc_ops_u(al_cdr(Ops), Fm, Esc)
                    end
                end
            end
    end.

%% Fused in-place `!map` module/block/instruction scanner for W13-B (zero per-instruction state-list allocations).
% local
% !unique: Esc: !map, Nstail: !map, Tedges: !map, BadMv: !map
% -spec xa_air_w13b_scan_u(any(), any(), integer(), integer(), any(), integer(), integer(), any(), any(), map(), map(), map(), map()) -> any().
xa_air_w13b_scan_u(Funcs, Blks, B, Nb, Insts, I, Ni, Fname, Fm, Esc, Nstail, Tedges, BadMv) ->
    case (I < Ni) of
        true -> Ins = al_at(Insts, I),
        Isv = (is_tuple(Ins) andalso element(1, Ins) =:= al_vec),
        Op0 = case al_truthy(Isv) of
            true -> al_at(Ins, 2);
            false -> xa_air_inst_op(Ins)
        end,
        Op = case is_list(Op0) of
            true -> Op0;
            false -> al_str(Op0)
        end,
        Args = case al_truthy(Isv) of
            true -> al_at(Ins, 3);
            false -> xa_air_inst_args(Ins)
        end,
        IsDir = ((Op =:= "call") orelse (Op =:= "call.u")),
        Cname = case (al_truthy(IsDir) andalso
            (is_list(Args) andalso Args =/= []) andalso
            (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
            true -> al_str(xa_air_v_op_arg1(al_car(Args)));
            false -> nil
        end,
        Esc1 = xa_air_w13b_esc_ops_u(
            case al_truthy(IsDir) of
                true ->
                    case (is_list(Args) andalso Args =/= []) of
                        true -> al_cdr(Args);
                        false -> nil
                    end;
                false -> Args
            end,
            Fm,
            Esc
        ),
        Callee = case (Cname =:= nil orelse Cname =:= []) of
            true -> nil;
            false -> maps:get(Cname, Fm, nil)
        end,
        Esc2 = case ((not (Callee =:= nil orelse Callee =:= [])) andalso
            (not (xa_list_len(al_cdr(Args)) =:= xa_list_len(xa_air_fn_params(Callee))))) of
            true -> al_put(Esc1, Cname, true);
            false -> Esc1
        end,
        Bad1 = case (not (Callee =:= nil orelse Callee =:= [])) of
            true ->
                Crets = xa_air_fn_rets(Callee),
                case ((is_list(Crets) andalso Crets =/= []) andalso
                    al_pairp(al_cdr(Crets)) andalso
                    (not al_truthy(xa_air_w13b_dsts_match_p(
                        case al_truthy(Isv) of
                            true -> al_at(Ins, 1);
                            false -> xa_air_inst_dsts(Ins)
                        end,
                        Crets
                    )))) of
                    true -> al_put(BadMv, Cname, true);
                    false -> BadMv
                end;
            false -> BadMv
        end,
        xa_air_w13b_scan_u(
            Funcs,
            Blks,
            B,
            Nb,
            Insts,
            al_wrap((I + 1)),
            Ni,
            Fname,
            Fm,
            Esc2,
            Nstail,
            Tedges,
            Bad1
        );
        false -> case (B < Nb) of
            true -> Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            Top0 = xa_air_term_op(Tm),
            Top = case is_list(Top0) of
                true -> Top0;
                false -> al_str(Top0)
            end,
            Targs = xa_air_term_args(Tm),
            IsTc = ((Top =:= "tailcall") orelse (Top =:= "tailcall.u")),
            Cname_1 = case (al_truthy(IsTc) andalso
                (is_list(Targs) andalso Targs =/= []) andalso
                (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym')) of
                true -> al_str(xa_air_v_op_arg1(al_car(Targs)));
                false -> nil
            end,
            Esc1_1 = xa_air_w13b_esc_ops_u(
                case al_truthy(IsTc) of
                    true ->
                        case (is_list(Targs) andalso Targs =/= []) of
                            true -> al_cdr(Targs);
                            false -> nil
                        end;
                    false -> Targs
                end,
                Fm,
                Esc
            ),
            Callee_1 = case (Cname_1 =:= nil orelse Cname_1 =:= []) of
                true -> nil;
                false -> maps:get(Cname_1, Fm, nil)
            end,
            Esc2_1 = case ((not (Callee_1 =:= nil orelse Callee_1 =:= [])) andalso
                (not (xa_list_len(al_cdr(Targs)) =:= xa_list_len(xa_air_fn_params(Callee_1))))) of
                true -> al_put(Esc1_1, Cname_1, true);
                false -> Esc1_1
            end,
            NsP = ((not (Cname_1 =:= nil orelse Cname_1 =:= [])) andalso (not (Cname_1 =:= Fname))),
            Nst1 = case al_truthy(NsP) of
                true -> al_put(Nstail, Cname_1, true);
                false -> Nstail
            end,
            Ted1 = case al_truthy(NsP) of
                true -> al_put(Tedges, Fname, al_cons(Cname_1, maps:get(Fname, Tedges, nil)));
                false -> case ((Top =:= "tailcall.clo") orelse (Top =:= "tailcall.rt")) of
                    true -> al_put(Tedges, Fname, al_cons('non-direct', maps:get(Fname, Tedges, nil)));
                    false -> Tedges
                end
            end,
            HasCatch = case xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((Top =:= "h.catch.enter") orelse (Top =:= "h.catch-ret"))
            end,
            Bad1_1 = case al_truthy(HasCatch) of
                true -> al_put(BadMv, Fname, true);
                false -> BadMv
            end,
            Nb1 = al_wrap((B + 1)),
            case (Nb1 < Nb) of
                true ->
                    Iv = xa_air_blk_insts(al_at(Blks, Nb1)),
                    xa_air_w13b_scan_u(Funcs, Blks, Nb1, Nb, Iv, 0, al_len(Iv), Fname, Fm, Esc2_1, Nst1, Ted1, Bad1_1);
                false -> xa_air_w13b_scan_u(Funcs, Blks, Nb1, Nb, nil, 0, 0, Fname, Fm, Esc2_1, Nst1, Ted1, Bad1_1)
            end;
            false -> case (Funcs =:= nil orelse Funcs =:= []) of
                true -> [Esc, Nstail, Tedges, BadMv];
                false -> Fn = al_car(Funcs),
                Nm = xa_air_fn_name(Fn),
                Esc0 = case al_truthy(xa_air_w13b_fn_esc_attr_p(Fn)) of
                    true -> al_put(Esc, Nm, true);
                    false -> Esc
                end,
                Nblks = xa_air_fn_blocks(Fn),
                Nnb = al_len(Nblks),
                case (Nnb > 0) of
                    true ->
                        Iv_1 = xa_air_blk_insts(al_at(Nblks, 0)),
                        xa_air_w13b_scan_u(
                            al_cdr(Funcs),
                            Nblks,
                            0,
                            Nnb,
                            Iv_1,
                            0,
                            al_len(Iv_1),
                            Nm,
                            Fm,
                            Esc0,
                            Nstail,
                            Tedges,
                            BadMv
                        );
                    false -> xa_air_w13b_scan_u(al_cdr(Funcs), Nblks, 0, 0, nil, 0, 0, Nm, Fm, Esc0, Nstail, Tedges, BadMv)
                end
            end
        end
    end.

%% True when destination bindings `dsts` match return rep list `crets` in exact length and type order.
xa_air_w13b_dsts_match_p(Dsts, Crets) ->
    case ((Dsts =:= nil orelse Dsts =:= []) andalso (Crets =:= nil orelse Crets =:= [])) of
        true -> true;
        false -> case ((Dsts =:= nil orelse Dsts =:= []) orelse (Crets =:= nil orelse Crets =:= [])) of
            true -> nil;
            false -> case (al_str(xa_air_v_dst_type(al_car(Dsts))) =:= al_str(al_car(Crets))) of
                true -> xa_air_w13b_dsts_match_p(al_cdr(Dsts), al_cdr(Crets));
                false -> nil
            end
        end
    end.

%% Scan all functions of module `funcs` into `(esc nstail tedges bad-mv)`.
xa_air_w13b_scan_mod(Funcs, Fm, St) ->
    E0 = al_nth(0, St),
    N0 = al_nth(1, St),
    T0 = al_nth(2, St),
    B0 = al_nth(3, St),
    Esc = case (al_len(E0) =:= 0) of
        true -> #{};
        false -> xa_air_copy_to_umap(maps:keys(E0), E0, #{})
    end,
    Nst = case (al_len(N0) =:= 0) of
        true -> #{};
        false -> xa_air_copy_to_umap(maps:keys(N0), N0, #{})
    end,
    Ted = case (al_len(T0) =:= 0) of
        true -> #{};
        false -> xa_air_copy_to_umap(maps:keys(T0), T0, #{})
    end,
    Bad = case (al_len(B0) =:= 0) of
        true -> #{};
        false -> xa_air_copy_to_umap(maps:keys(B0), B0, #{})
    end,
    xa_air_w13b_scan_u(Funcs, nil, 0, 0, nil, 0, 0, "", Fm, Esc, Nst, Ted, Bad).

%% True when `pname` is used ONLY as the operand of `h.f64.unbox` across all blocks of `fn` (and has >= 1 such use).
xa_air_w13b_param_only_unbox_p(Blks, B, Nb, Pname, Seen) ->
    case (B >= Nb) of
        true -> Seen;
        false ->
            Blk = al_at(Blks, B),
            Insts = xa_air_blk_insts(Blk),
            R = xa_air_w13b_insts_only_unbox_p(Insts, 0, al_len(Insts), Pname, Seen),
            case (R =:= bad) of
                true -> nil;
                false -> case al_truthy(xa_air_w13b_ops_has_var_p(xa_air_term_args(xa_air_blk_term(Blk)), Pname)) of
                    true -> nil;
                    false -> xa_air_w13b_param_only_unbox_p(Blks, al_wrap((B + 1)), Nb, Pname, R)
                end
            end
    end.

%% Helper for xa-air-w13b-param-only-unbox-p over one block's instructions; returns `'bad`, `t`, or `nil`.
xa_air_w13b_insts_only_unbox_p(Insts, I, N, Pname, Seen) ->
    case (I >= N) of
        true -> Seen;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            case (not al_truthy(xa_air_w13b_ops_has_var_p(Args, Pname))) of
                true -> xa_air_w13b_insts_only_unbox_p(Insts, al_wrap((I + 1)), N, Pname, Seen);
                false -> case ((Op =:= "h.f64.unbox") andalso
                    (xa_list_len(Args) =:= 1) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                    (xa_air_v_op_arg1(al_car(Args)) =:= Pname)) of
                    true -> xa_air_w13b_insts_only_unbox_p(Insts, al_wrap((I + 1)), N, Pname, true);
                    false -> bad
                end
            end
    end.

%% True when any flat operand in `ops` references SSA variable `vname`.
xa_air_w13b_flat_ops_has_var_p(Ops, Vname) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(Ops)) =:= var) andalso (xa_air_v_op_arg1(al_car(Ops)) =:= Vname)) of
            true -> true;
            false -> xa_air_w13b_flat_ops_has_var_p(al_cdr(Ops), Vname)
        end
    end.

%% True when any operand (including `blk-ref` and `sw-arm` arg lists) in `ops` references SSA variable `vname`.
xa_air_w13b_ops_has_var_p(Ops, Vname) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false ->
            Op = al_car(Ops),
            Tag = xa_air_v_op_tag(Op),
            case ((Tag =:= var) andalso (xa_air_v_op_arg1(Op) =:= Vname)) of
                true -> true;
                false -> case ((Tag =:= 'blk-ref') andalso
                    al_truthy(xa_air_w13b_flat_ops_has_var_p(xa_air_v_op_arg2(Op), Vname))) of
                    true -> true;
                    false -> case ((Tag =:= 'sw-arm') andalso
                        (xa_air_v_op_tag(xa_air_v_op_arg2(Op)) =:= 'blk-ref') andalso
                        al_truthy(xa_air_w13b_flat_ops_has_var_p(xa_air_v_op_arg2(xa_air_v_op_arg2(Op)), Vname))) of
                        true -> true;
                        false -> xa_air_w13b_ops_has_var_p(al_cdr(Ops), Vname)
                    end
                end
            end
    end.

%% True when entry parameter `p` carries a proven `(kind f64)` fact (so unboxing at callers never traps speculatively).
xa_air_w13b_param_f64_fact_p(P) ->
    Kf = xa_air_v_get_fact(xa_air_v_param_facts(P), "kind"),
    ((is_list(Kf) andalso Kf =/= []) andalso (al_str(al_cdr(Kf)) =:= "f64")).

%% Select parameter indices of `fn` to promote from `"val"` to `"f64"` (up to `budget` new f64 params), returning
%% `(idx-map . total-f64)` where `idx-map` maps promoted param index -> param name.
xa_air_w13b_pick_f64_promos(Params, Idx, Blks, Nb, Budget, Acc, Cnt) ->
    case ((Params =:= nil orelse Params =:= []) orelse (Budget =< 0)) of
        true -> al_cons(Acc, Cnt);
        false ->
            P = al_car(Params),
            Pnm = xa_air_v_param_name(P),
            Pty = al_str(xa_air_v_param_type(P)),
            case ((Pty =:= "val") andalso
                al_truthy(xa_air_w13b_param_f64_fact_p(P)) andalso
                al_truthy(xa_air_w13b_param_only_unbox_p(Blks, 0, Nb, Pnm, nil))) of
                true ->
                    xa_air_w13b_pick_f64_promos(
                        al_cdr(Params),
                        al_wrap((Idx + 1)),
                        Blks,
                        Nb,
                        al_wrap((Budget - 1)),
                        al_put(Acc, Idx, Pnm),
                        al_wrap((Cnt + 1))
                    );
                false -> xa_air_w13b_pick_f64_promos(al_cdr(Params), al_wrap((Idx + 1)), Blks, Nb, Budget, Acc, Cnt)
            end
    end.

%% Count GPR (`val`/`i64`) and FP (`f64`) return lanes of `rreps`, returning `(ok ng nf)`.
xa_air_w13b_ret_counts(Rreps, Ng, Nf) ->
    case (Rreps =:= nil orelse Rreps =:= []) of
        true -> [true, Ng, Nf];
        false ->
            R = al_str(al_car(Rreps)),
            case ((R =:= "val") orelse (R =:= "i64")) of
                true -> xa_air_w13b_ret_counts(al_cdr(Rreps), al_wrap((Ng + 1)), Nf);
                false -> case (R =:= "f64") of
                    true -> xa_air_w13b_ret_counts(al_cdr(Rreps), Ng, al_wrap((Nf + 1)));
                    false -> [nil, 0, 0]
                end
            end
    end.

%% True when string `nm` ends with suffix `sfx`.
xa_air_w13b_ends_with_p(Nm, Sfx) ->
    case is_list(Nm) of
        true ->
            case (al_len(Nm) >= al_len(Sfx)) of
                true ->
                    string_eq_at(Nm, al_wrap((al_len(Nm) - al_len(Sfx))), Sfx);
                false -> nil
            end;
        false -> nil
    end.

%% Closed-world worker kind of `fn`: accepts internal `"closed-world"` workers (set ONLY by `xa-air-w13b-cw-sigs` /
%% `xa-air-l-dual-sigs-opts`) and module-internal IPA clones (`ipa-owner`), classifying `'rmv6`/`'rmv`/`'cwv2`/`'dual`/`'ipa`.
xa_air_w13b_worker_kind(Fn) ->
    Attrs = xa_air_fn_attrs(Fn),
    Ioa = xa_air_v_get_attr(Attrs, "ipa-owner"),
    Io = case ((is_list(Ioa) andalso Ioa =/= []) andalso is_list(al_cdr(Ioa))) of
        true -> al_cdr(Ioa);
        false -> nil
    end,
    case al_truthy(xa_air_v_has_attr_p(Attrs, "closed-world")) of
        true -> Nm = xa_air_fn_name(Fn),
        case al_truthy(xa_air_w13b_ends_with_p(Nm, "_rmv6")) of
            true -> rmv6;
            false -> case al_truthy(xa_air_w13b_ends_with_p(Nm, "_rmv")) of
                true -> rmv;
                false -> case al_truthy(xa_air_w13b_ends_with_p(Nm, "_cwv2")) of
                    true -> cwv2;
                    false -> case al_truthy(xa_air_w13b_ends_with_p(Nm, "_f64")) of
                        true -> dual;
                        false -> rmv
                    end
                end
            end
        end;
        false -> case is_list(Io) of
            true -> case al_truthy(xa_air_w13b_ends_with_p(Io, "_rmv6")) of
                true -> rmv6;
                false -> case al_truthy(xa_air_w13b_ends_with_p(Io, "_rmv")) of
                    true -> rmv;
                    false -> ipa
                end
            end;
            false -> nil
        end
    end.

%% True when fact list `facts` contains a `(fix)` or fixnum-range `(range lo hi)` proof.
xa_air_w13b_facts_fix_p(Facts) ->
    case (not (is_list(Facts) andalso Facts =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Facts)) andalso
            ((al_str(al_car(al_car(Facts))) =:= "fix") orelse
                ((al_str(al_car(al_car(Facts))) =:= "range") andalso
                    al_pairp(al_cdr(al_car(Facts))) andalso
                    al_pairp(al_cdr(al_cdr(al_car(Facts)))) andalso
                    is_number(al_nth(1, al_car(Facts))) andalso
                    is_number(al_nth(2, al_car(Facts))) andalso
                    (al_nth(1, al_car(Facts)) >= -1152921504606846976) andalso
                    (al_nth(2, al_car(Facts)) =< 1152921504606846975)))) of
            true -> true;
            false -> xa_air_w13b_facts_fix_p(al_cdr(Facts))
        end
    end.

%% True when AIR op `op` produces a proven fixed-width `i64` representation.
xa_air_w13b_i64_op_p(Op) ->
    case case (al_len(Op) >= 2) of true -> string_eq_at(Op, 0, "l."); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Op =:= "h.fix.unbox") orelse (Op =:= "h.i64.unbox"))
    end.

%% Collect proven `i64` SSA variable names across function `fn` (typed `i64` params, `fix`/`range` facts, or `l.*` ops).
xa_air_w13b_proven_i64_set(Fn) ->
    M0 = xa_air_w13b_proven_i64_params(xa_air_fn_params(Fn), #{}),
    Blks = xa_air_fn_blocks(Fn),
    xa_air_w13b_proven_i64_blks(Blks, 0, al_len(Blks), M0).

%% Seed proven `i64` set from typed `i64` function parameters.
xa_air_w13b_proven_i64_params(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            P = al_car(Ps),
            Ty = al_str(xa_air_v_param_type(P)),
            xa_air_w13b_proven_i64_params(
                al_cdr(Ps),
                case (Ty =:= "i64") of
                    true -> al_put(Acc, xa_air_v_param_name(P), true);
                    false -> Acc
                end
            )
    end.

%% Scan blocks of `fn` to record proven `i64` SSA defs.
xa_air_w13b_proven_i64_blks(Blks, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Blk = al_at(Blks, B),
            Acc1 = xa_air_w13b_proven_i64_params(xa_air_blk_params(Blk), Acc),
            Insts = xa_air_blk_insts(Blk),
            xa_air_w13b_proven_i64_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                xa_air_w13b_proven_i64_insts(Insts, 0, al_len(Insts), Acc1)
            )
    end.

%% Scan one block's instructions for proven `i64` defs (`fix`/`range` fact or fixed-width `l.*` op).
xa_air_w13b_proven_i64_insts(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Dsts = xa_air_inst_dsts(Ins),
            Ok = case xa_air_w13b_i64_op_p(Op) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_w13b_facts_fix_p(xa_air_inst_facts(Ins))
            end,
            xa_air_w13b_proven_i64_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case (al_truthy(Ok) andalso
                    (is_list(Dsts) andalso Dsts =/= []) andalso
                    (al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "i64")) of
                    true -> al_put(Acc, xa_air_v_dst_name(al_car(Dsts)), true);
                    false -> Acc
                end
            )
    end.

%% True when every `ret` in `fn` has proven representations for all `"i64"` lanes (Section 6.1).
xa_air_w13b_ret_lanes_proven_p(Fn, Rreps) ->
    Pi64 = xa_air_w13b_proven_i64_set(Fn),
    Blks = xa_air_fn_blocks(Fn),
    xa_air_w13b_ret_blks_proven_p(Blks, 0, al_len(Blks), Rreps, Pi64).

%% Check every `ret` terminator in `blks` against `rreps` and proven-`i64` set `pi64`.
xa_air_w13b_ret_blks_proven_p(Blks, B, Nb, Rreps, Pi64) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Tm = xa_air_blk_term(al_at(Blks, B)),
            Top = al_str(xa_air_term_op(Tm)),
            case ((Top =:= "ret") andalso
                (not al_truthy(xa_air_w13b_ret_ops_proven_p(xa_air_term_args(Tm), Rreps, Pi64)))) of
                true -> nil;
                false -> xa_air_w13b_ret_blks_proven_p(Blks, al_wrap((B + 1)), Nb, Rreps, Pi64)
            end
    end.

%% Check that each `"i64"` operand in `ops` is an integer immediate or in `pi64`.
xa_air_w13b_ret_ops_proven_p(Ops, Rreps, Pi64) ->
    case ((Ops =:= nil orelse Ops =:= []) andalso (Rreps =:= nil orelse Rreps =:= [])) of
        true -> true;
        false -> case ((Ops =:= nil orelse Ops =:= []) orelse (Rreps =:= nil orelse Rreps =:= [])) of
            true -> nil;
            false -> case (al_str(al_car(Rreps)) =:= "i64") of
                true -> Op = al_car(Ops),
                Tag = xa_air_v_op_tag(Op),
                case ((Tag =:= 'imm-i') orelse ((Tag =:= var) andalso maps:is_key(xa_air_v_op_arg1(Op), Pi64))) of
                    true -> xa_air_w13b_ret_ops_proven_p(al_cdr(Ops), al_cdr(Rreps), Pi64);
                    false -> nil
                end;
                false -> xa_air_w13b_ret_ops_proven_p(al_cdr(Ops), al_cdr(Rreps), Pi64)
            end
        end
    end.

%% Build initial `v2-set` (`nm -> promo-idx-map` or `t`) and `rmv-set` (`nm -> rreps`) across `funcs`.
%% Strictly enforces Section 6.1: only closed-world `def-` workers (`_rmv`, `_rmv6`, `_cwv2`) and dual-entry `_f64`
%% workers (for `raw-f64-v2` only) are eligible; `closed` is required for `nf64 > 8`; `i64` lanes require proof;
%% `fp-lim` is target-aware via `xa-be-x64-raw-mv-fp-limit`.
xa_air_w13b_classify_fns(Funcs, Esc, Nstail, BadMv, V2m, Rmvm) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> al_cons(V2m, Rmvm);
        false ->
            Fn = al_car(Funcs),
            Nm = xa_air_fn_name(Fn),
            Wk = xa_air_w13b_worker_kind(Fn),
            Params = xa_air_fn_params(Fn),
            Preps = lists:reverse(xa_air_int_param_types(Params, nil)),
            Rreps = xa_air_fn_rets(Fn),
            Nf64 = xa_air_l_dual_count_f64(Preps, 0),
            NoSimd = (not al_truthy(xa_air_int_has_simd_p(Preps))),
            Closed = ((not (Wk =:= nil orelse Wk =:= [])) andalso (not maps:is_key(Nm, Esc))),
            Win64P = (Wk =:= rmv6),
            V2Entry = case ((not al_truthy(Closed)) orelse al_truthy(Win64P) orelse (not al_truthy(NoSimd))) of
                true -> nil;
                false -> case (Nf64 > 8) of
                    true -> true;
                    false -> case ((Nf64 =:= 8) andalso (not (Wk =:= ipa))) of
                        true -> Blks = xa_air_fn_blocks(Fn),
                        Cap = case maps:is_key(Nm, Nstail) of
                            true -> 15;
                            false -> 32
                        end,
                        Pr = xa_air_w13b_pick_f64_promos(Params, 0, Blks, al_len(Blks), al_wrap((Cap - 8)), #{}, 0),
                        case (al_cdr(Pr) > 0) of
                            true -> al_car(Pr);
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end,
            Rc = xa_air_w13b_ret_counts(Rreps, 0, 0),
            K = xa_list_len(Rreps),
            FpLim = xa_be_x64_raw_mv_fp_limit(Win64P),
            RmvOk = case al_truthy(Closed) of
                true ->
                    case ((Wk =:= rmv) orelse (Wk =:= rmv6)) of
                        true ->
                            case (not maps:is_key(Nm, BadMv)) of
                                true ->
                                    case (K >= 2) of
                                        true ->
                                            case (K =< 8) of
                                                true ->
                                                    case al_truthy(al_nth(0, Rc)) of
                                                        true ->
                                                            case (al_nth(1, Rc) =< 4) of
                                                                true ->
                                                                    case (al_nth(2, Rc) =< FpLim) of
                                                                        true ->
                                                                            xa_air_w13b_ret_lanes_proven_p(Fn, Rreps);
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
            xa_air_w13b_classify_fns(
                al_cdr(Funcs),
                Esc,
                Nstail,
                BadMv,
                case (V2Entry =:= nil orelse V2Entry =:= []) of
                    true -> V2m;
                    false -> al_put(V2m, Nm, V2Entry)
                end,
                case al_truthy(RmvOk) of
                    true -> al_put(Rmvm, Nm, Rreps);
                    false -> Rmvm
                end
            )
    end.

%% Greatest fixpoint for `raw-mv` tail-edge consistency: demote any function whose tail callee or tail caller is not
%% `raw-mv` with the exact same return rep vector.
xa_air_w13b_rmv_fix(Rmvm, Tedges, Fuel) ->
    case ((Fuel =< 0) orelse (al_len(Rmvm) =:= 0)) of
        true -> Rmvm;
        false ->
            R = xa_air_w13b_rmv_pass(maps:keys(Tedges), Rmvm, Tedges, Rmvm, nil),
            case al_truthy(al_cdr(R)) of
                true -> xa_air_w13b_rmv_fix(al_car(R), Tedges, al_wrap((Fuel - 1)));
                false -> al_car(R)
            end
    end.

%% One pass of xa-air-w13b-rmv-fix over tail-edge callers `ks`.
xa_air_w13b_rmv_pass(Ks, Rmv0, Tedges, Rmvm, Chg) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Rmvm, Chg);
        false ->
            Caller = al_car(Ks),
            Callees = maps:get(Caller, Tedges, nil),
            R = xa_air_w13b_rmv_check_edges(Caller, Callees, Rmvm, Chg),
            xa_air_w13b_rmv_pass(al_cdr(Ks), Rmv0, Tedges, al_car(R), al_cdr(R))
    end.

%% Check all tailcall callees of `caller` against `rmvm`, demoting mismatched caller or callee.
xa_air_w13b_rmv_check_edges(Caller, Callees, Rmvm, Chg) ->
    case (Callees =:= nil orelse Callees =:= []) of
        true -> al_cons(Rmvm, Chg);
        false ->
            Callee = al_car(Callees),
            CIn = maps:is_key(Caller, Rmvm),
            GIn = (is_list(Callee) andalso maps:is_key(Callee, Rmvm)),
            MatchP = case al_truthy(CIn) of
                true ->
                    case al_truthy(GIn) of
                        true ->
                            (maps:get(Caller, Rmvm, nil) =:= maps:get(Callee, Rmvm, nil));
                        false -> nil
                    end;
                false -> nil
            end,
            case ((not al_truthy(CIn)) andalso (not al_truthy(GIn))) of
                true -> xa_air_w13b_rmv_check_edges(Caller, al_cdr(Callees), Rmvm, Chg);
                false -> case al_truthy(MatchP) of
                    true -> xa_air_w13b_rmv_check_edges(Caller, al_cdr(Callees), Rmvm, Chg);
                    false -> M1 = case al_truthy(CIn) of
                        true -> maps:remove(Caller, Rmvm);
                        false -> Rmvm
                    end,
                    M2 = case al_truthy(GIn) of
                        true -> maps:remove(Callee, M1);
                        false -> M1
                    end,
                    xa_air_w13b_rmv_check_edges(Caller, al_cdr(Callees), M2, true)
                end
            end
    end.

%% Replace promoted `"val"` param types with `"f64"` in param list `params` according to index map `pm`.
xa_air_w13b_rewrite_params(Params, Idx, Pm, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Params),
            xa_air_w13b_rewrite_params(
                al_cdr(Params),
                al_wrap((Idx + 1)),
                Pm,
                al_cons(case maps:is_key(Idx, Pm) of
                    true -> [xa_air_v_param_name(P), "f64"];
                    false -> P
                end, Acc)
            )
    end.

%% Substitute SSA var names in a flat operand list `ops` using string map `sub`.
xa_air_w13b_subst_flat_ops(Ops, Sub, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Op = al_car(Ops),
            xa_air_w13b_subst_flat_ops(
                al_cdr(Ops),
                Sub,
                al_cons(case ((xa_air_v_op_tag(Op) =:= var) andalso maps:is_key(xa_air_v_op_arg1(Op), Sub)) of
                    true -> [var, maps:get(xa_air_v_op_arg1(Op), Sub, nil)];
                    false -> Op
                end, Acc)
            )
    end.

%% Substitute SSA var names in operand list `ops` (including `blk-ref` and `sw-arm` arg lists) using string map `sub`.
xa_air_w13b_subst_ops(Ops, Sub, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Op = al_car(Ops),
            Tag = xa_air_v_op_tag(Op),
            case ((Tag =:= var) andalso maps:is_key(xa_air_v_op_arg1(Op), Sub)) of
                true -> xa_air_w13b_subst_ops(
                    al_cdr(Ops),
                    Sub,
                    al_cons([var, maps:get(xa_air_v_op_arg1(Op), Sub, nil)], Acc)
                );
                false -> case (Tag =:= 'blk-ref') of
                    true -> xa_air_w13b_subst_ops(
                        al_cdr(Ops),
                        Sub,
                        al_cons(['blk-ref', xa_air_v_op_arg1(Op), xa_air_w13b_subst_flat_ops(xa_air_v_op_arg2(Op), Sub, nil)], Acc)
                    );
                    false -> case ((Tag =:= 'sw-arm') andalso (xa_air_v_op_tag(xa_air_v_op_arg2(Op)) =:= 'blk-ref')) of
                        true -> Br = xa_air_v_op_arg2(Op),
                        xa_air_w13b_subst_ops(
                            al_cdr(Ops),
                            Sub,
                            al_cons([
                                'sw-arm',
                                xa_air_v_op_arg1(Op),
                                ['blk-ref', xa_air_v_op_arg1(Br), xa_air_w13b_subst_flat_ops(xa_air_v_op_arg2(Br), Sub, nil)]
                            ], Acc)
                        );
                        false -> xa_air_w13b_subst_ops(al_cdr(Ops), Sub, al_cons(Op, Acc))
                    end
                end
            end
    end.

%% Build a name set of promoted parameters from index map `pm` (`idx -> pnm`).
xa_air_w13b_promo_name_set(Ks, Pm, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> xa_air_w13b_promo_name_set(al_cdr(Ks), Pm, al_put(Acc, maps:get(al_car(Ks), Pm, nil), true))
    end.

%% Collect `unbox-dst -> param-name` substitution map for promoted parameters in `blks`.
xa_air_w13b_collect_unbox_sub(Blks, B, Nb, Pset, Sub) ->
    case (B >= Nb) of
        true -> Sub;
        false ->
            Insts = xa_air_blk_insts(al_at(Blks, B)),
            xa_air_w13b_collect_unbox_sub(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Pset,
                xa_air_w13b_collect_unbox_insts(Insts, 0, al_len(Insts), Pset, Sub)
            )
    end.

%% Helper for xa-air-w13b-collect-unbox-sub over one block's instructions.
xa_air_w13b_collect_unbox_insts(Insts, I, N, Pset, Sub) ->
    case (I >= N) of
        true -> Sub;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            case ((Op =:= "h.f64.unbox") andalso
                (xa_list_len(Args) =:= 1) andalso
                (is_list(Dsts) andalso Dsts =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_car(Args)), Pset)) of
                true ->
                    xa_air_w13b_collect_unbox_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Pset,
                        al_put(Sub, xa_air_v_dst_name(al_car(Dsts)), xa_air_v_op_arg1(al_car(Args)))
                    );
                false -> xa_air_w13b_collect_unbox_insts(Insts, al_wrap((I + 1)), N, Pset, Sub)
            end
    end.

%% Update or add an attribute `(k v)` in attribute list `attrs`.
xa_air_w13b_put_attr(Attrs, K, V, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> lists:reverse(al_cons([K, V], Acc));
        false -> case (al_pairp(al_car(Attrs)) andalso (al_str(al_car(al_car(Attrs))) =:= K)) of
            true -> xa_append_fast(lists:reverse(Acc), al_cons([K, V], al_cdr(Attrs)));
            false -> xa_air_w13b_put_attr(al_cdr(Attrs), K, V, al_cons(al_car(Attrs), Acc))
        end
    end.

%% Drop any attribute `(k ...)` from attribute list `attrs`.
xa_air_w13b_drop_attr(Attrs, K, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Attrs)) andalso (al_str(al_car(al_car(Attrs))) =:= K)) of
            true -> xa_air_w13b_drop_attr(al_cdr(Attrs), K, Acc);
            false -> xa_air_w13b_drop_attr(al_cdr(Attrs), K, al_cons(al_car(Attrs), Acc))
        end
    end.

%% Drop bare symbol/string flag `flag` from function attributes `attrs`.
xa_air_w13b_drop_flag(Attrs, Flag, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((not al_pairp(al_car(Attrs))) andalso (al_str(al_car(Attrs)) =:= Flag)) of
            true -> xa_air_w13b_drop_flag(al_cdr(Attrs), Flag, Acc);
            false -> xa_air_w13b_drop_flag(al_cdr(Attrs), Flag, al_cons(al_car(Attrs), Acc))
        end
    end.

%% True when any function in `funcs` already carries `raw-f64-v2` or `raw-mv` (so a demotion round must strip stale tags).
xa_air_w13b_any_tagged_p(Funcs) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Attrs = xa_air_fn_attrs(al_car(Funcs)),
            case xa_air_v_has_attr_p(Attrs, "raw-f64-v2") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_v_has_attr_p(Attrs, "raw-mv")
            end
        end) of
            true -> true;
            false -> xa_air_w13b_any_tagged_p(al_cdr(Funcs))
        end
    end.

%% Add bare symbol/string flag `flag` to function attributes `attrs` if not already present.
xa_air_w13b_add_flag(Attrs, Flag) ->
    case al_truthy(xa_air_v_has_attr_p(Attrs, Flag)) of
        true -> Attrs;
        false -> al_cons(Flag, Attrs)
    end.

%% Verify call-vs-callee `(attr abi ...)` consistency across an AIR-L module `lmod`, returning nil or an error string.
xa_air_w13b_verify_abi_mod(Lmod) ->
    case (not ((is_list(Lmod) andalso Lmod =/= []) andalso (al_car(Lmod) =:= 'air-mod'))) of
        true -> nil;
        false ->
            Fns = xa_air_mod_funcs(Lmod),
            Fm = xa_air_sroa_fn_map(Fns, #{}),
            xa_air_w13b_verify_abi_fns(Fns, Fm)
    end.

%% Check every function in `fns` for call-vs-callee `(attr abi ...)` agreement against `fm`.
xa_air_w13b_verify_abi_fns(Fns, Fm) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false ->
            Fn = al_car(Fns),
            Blks0 = xa_air_fn_blocks(Fn),
            Blks = case (is_tuple(Blks0) andalso element(1, Blks0) =:= al_vec) of
                true -> Blks0;
                false -> case (is_list(Blks0) andalso Blks0 =/= []) of
                    true -> xa_air_list_to_vec(Blks0);
                    false -> al_vec([])
                end
            end,
            Err = xa_air_w13b_verify_abi_blks(Blks, 0, al_len(Blks), Fm),
            case (not (Err =:= nil orelse Err =:= [])) of
                true -> Err;
                false -> xa_air_w13b_verify_abi_fns(al_cdr(Fns), Fm)
            end
    end.

%% Check all blocks of one function for `(attr abi ...)` agreement.
xa_air_w13b_verify_abi_blks(Blks, B, Nb, Fm) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blks, B),
            Insts0 = xa_air_blk_insts(Blk),
            Insts = case (is_tuple(Insts0) andalso element(1, Insts0) =:= al_vec) of
                true -> Insts0;
                false -> case (is_list(Insts0) andalso Insts0 =/= []) of
                    true -> xa_air_list_to_vec(Insts0);
                    false -> al_vec([])
                end
            end,
            E1 = xa_air_w13b_verify_abi_insts(Insts, 0, al_len(Insts), Fm),
            case (not (E1 =:= nil orelse E1 =:= [])) of
                true -> E1;
                false ->
                    Tm = xa_air_blk_term(Blk),
                    Top = case (not (Tm =:= nil orelse Tm =:= [])) of
                        true -> al_str(xa_air_term_op(Tm));
                        false -> ""
                    end,
                    E2 = case ((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) of
                        true -> xa_air_w13b_verify_abi_site(Tm, xa_air_term_args(Tm), nil, Fm);
                        false -> nil
                    end,
                    case (not (E2 =:= nil orelse E2 =:= [])) of
                        true -> E2;
                        false -> xa_air_w13b_verify_abi_blks(Blks, al_wrap((B + 1)), Nb, Fm)
                    end
            end
    end.

%% Check all instructions of one block for `(attr abi ...)` agreement.
xa_air_w13b_verify_abi_insts(Insts, I, N, Fm) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            E = case ((Op =:= "call") orelse (Op =:= "call.u")) of
                true -> xa_air_w13b_verify_abi_site(Ins, xa_air_inst_args(Ins), xa_air_inst_dsts(Ins), Fm);
                false -> nil
            end,
            case (not (E =:= nil orelse E =:= [])) of
                true -> E;
                false -> xa_air_w13b_verify_abi_insts(Insts, al_wrap((I + 1)), N, Fm)
            end
    end.

%% True when string/symbol rep lists `a` and `b` have identical lengths and element names.
xa_air_w13b_reps_eq_p(A, B) ->
    case ((A =:= nil orelse A =:= []) andalso (B =:= nil orelse B =:= [])) of
        true -> true;
        false -> case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
            true -> nil;
            false -> case (al_str(al_car(A)) =:= al_str(al_car(B))) of
                true -> xa_air_w13b_reps_eq_p(al_cdr(A), al_cdr(B));
                false -> nil
            end
        end
    end.

%% Verify one call or tailcall site `site` against its in-module callee's header in `fm`.
xa_air_w13b_verify_abi_site(Site, Args, Dsts, Fm) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym'))) of
        true -> nil;
        false ->
            Cname = al_str(xa_air_v_op_arg1(al_car(Args))),
            case (not maps:is_key(Cname, Fm)) of
                true -> nil;
                false ->
                    Callee = maps:get(Cname, Fm, nil),
                    Fconv = xa_air_int_fn_conv(xa_air_fn_attrs(Callee)),
                    NeedP = (not (Fconv =:= legacy)),
                    Abi = xa_air_int_abi_attr(Site),
                    case (al_truthy(NeedP) andalso (Abi =:= nil orelse Abi =:= [])) of
                        true -> ("missing (abi ...) clause on call to " ++ Cname);
                        false -> case ((not al_truthy(NeedP)) andalso (not (Abi =:= nil orelse Abi =:= []))) of
                            true -> ("unexpected (abi ...) clause on call to legacy callee " ++ Cname);
                            false -> case (Abi =:= nil orelse Abi =:= []) of
                                true -> nil;
                                false -> case (not ((is_list(Abi) andalso Abi =/= []) andalso
                                    al_pairp(al_cdr(Abi)) andalso
                                    al_pairp(al_cdr(al_cdr(Abi))) andalso
                                    al_null(al_cdr(al_cdr(al_cdr(Abi)))) andalso
                                    al_pairp(al_nth(1, Abi)) andalso
                                    (al_car(al_nth(1, Abi)) =:= params) andalso
                                    al_pairp(al_nth(2, Abi)) andalso
                                    (al_car(al_nth(2, Abi)) =:= rets))) of
                                    true -> ("malformed (abi ...) clause on call to " ++ Cname);
                                    false -> CV2 = xa_air_int_conv_has_p(al_nth(0, Abi), "raw-f64-v2"),
                                    CRmv = xa_air_int_conv_has_p(al_nth(0, Abi), "raw-mv"),
                                    FV2 = xa_air_int_conv_has_p(Fconv, "raw-f64-v2"),
                                    FRmv = xa_air_int_conv_has_p(Fconv, "raw-mv"),
                                    Cpreps = lists:reverse(xa_air_int_param_types(xa_air_fn_params(Callee), nil)),
                                    Crreps = xa_air_fn_rets(Callee),
                                    case ((not (CV2 =:= FV2)) orelse (not (CRmv =:= FRmv))) of
                                        true -> ("CONVS mismatch on call to " ++ Cname);
                                        false -> case (not al_truthy(xa_air_w13b_reps_eq_p(al_cdr(al_nth(1, Abi)), Cpreps))) of
                                            true -> ("(abi ...) param reps mismatch on call to " ++ Cname);
                                            false -> case (not al_truthy(xa_air_w13b_reps_eq_p(al_cdr(al_nth(2, Abi)), Crreps))) of
                                                true -> ("(abi ...) ret reps mismatch on call to " ++ Cname);
                                                false -> case (al_truthy(FRmv) andalso
                                                    (not (Dsts =:= nil orelse Dsts =:= [])) andalso
                                                    (not al_truthy(xa_air_w13b_dsts_match_p(Dsts, Crreps)))) of
                                                    true -> ("raw-mv destination reps mismatch on call to " ++ Cname);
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

%% Allocate a fresh `__w13b_u_<n>` SSA name absent from `vt`, returning `(name . next-uid)`.
xa_air_w13b_fresh_unbox(Vt, Uid) ->
    Nm = ("__w13b_u_" ++ al_str(Uid)),
    case ((not (Vt =:= nil orelse Vt =:= [])) andalso maps:is_key(Nm, Vt)) of
        true -> xa_air_w13b_fresh_unbox(Vt, al_wrap((Uid + 1)));
        false -> al_cons(Nm, al_wrap((Uid + 1)))
    end.

%% Unbox promoted call arguments `cargs` at positions in index map `pm`, returning `(pre-insts-rev new-cargs next-uid)`.
%% Variables in `pset` were promoted to `"f64"` in this pass and are already unboxed even though `vt` predates promotion.
xa_air_w13b_unbox_call_args(Cargs, Idx, Pm, Pset, Vt, Uid, Pre, Acc) ->
    case (Cargs =:= nil orelse Cargs =:= []) of
        true -> [Pre, lists:reverse(Acc), Uid];
        false ->
            Arg = al_car(Cargs),
            case (not maps:is_key(Idx, Pm)) of
                true ->
                    xa_air_w13b_unbox_call_args(
                        al_cdr(Cargs),
                        al_wrap((Idx + 1)),
                        Pm,
                        Pset,
                        Vt,
                        Uid,
                        Pre,
                        al_cons(Arg, Acc)
                    );
                false ->
                    AlreadyF64 = ((al_str(xa_air_v_op_type(Arg, Vt)) =:= "f64") orelse
                        ((xa_air_v_op_tag(Arg) =:= var) andalso maps:is_key(xa_air_v_op_arg1(Arg), Pset))),
                    case al_truthy(AlreadyF64) of
                        true ->
                            xa_air_w13b_unbox_call_args(
                                al_cdr(Cargs),
                                al_wrap((Idx + 1)),
                                Pm,
                                Pset,
                                Vt,
                                Uid,
                                Pre,
                                al_cons(Arg, Acc)
                            );
                        false ->
                            Fr = xa_air_w13b_fresh_unbox(Vt, Uid),
                            Unm = al_car(Fr),
                            Uins = xa_air_mk_inst([[Unm, "f64"]], "h.f64.unbox", [Arg], nil, nil, nil),
                            xa_air_w13b_unbox_call_args(
                                al_cdr(Cargs),
                                al_wrap((Idx + 1)),
                                Pm,
                                Pset,
                                Vt,
                                al_cdr(Fr),
                                al_cons(Uins, Pre),
                                al_cons([var, Unm], Acc)
                            )
                    end
            end
    end.

%% Rewrite one block's instructions: drop promoted-param unboxes, substitute `sub`, unbox promoted call args, and
%% attach (or clear stale) `(attr abi ...)` on direct calls targeting `abi-m` callees.
xa_air_w13b_rw_insts(Insts, I, N, Pset, Sub, PromoM, AbiM, Vt, Uid, Acc) ->
    case (I >= N) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), Uid);
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args0 = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            case ((Op =:= "h.f64.unbox") andalso
                (xa_list_len(Args0) =:= 1) andalso
                (xa_air_v_op_tag(al_car(Args0)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_car(Args0)), Pset)) of
                true -> xa_air_w13b_rw_insts(Insts, al_wrap((I + 1)), N, Pset, Sub, PromoM, AbiM, Vt, Uid, Acc);
                false ->
                    Args1 = case (al_len(Sub) =:= 0) of
                        true -> Args0;
                        false -> xa_air_w13b_subst_ops(Args0, Sub, nil)
                    end,
                    IsCall = ((Op =:= "call") orelse (Op =:= "call.u")),
                    Cname = case (al_truthy(IsCall) andalso
                        (is_list(Args1) andalso Args1 =/= []) andalso
                        (xa_air_v_op_tag(al_car(Args1)) =:= 'imm-sym')) of
                        true -> al_str(xa_air_v_op_arg1(al_car(Args1)));
                        false -> nil
                    end,
                    Pm = case (Cname =:= nil orelse Cname =:= []) of
                        true -> nil;
                        false -> xa_air_w13b_mget(PromoM, Cname)
                    end,
                    Abiv = case (Cname =:= nil orelse Cname =:= []) of
                        true -> nil;
                        false -> xa_air_w13b_mget(AbiM, Cname)
                    end,
                    Ur = case ((not (Pm =:= nil orelse Pm =:= [])) andalso (not (Pm =:= true))) of
                        true -> xa_air_w13b_unbox_call_args(al_cdr(Args1), 0, Pm, Pset, Vt, Uid, nil, nil);
                        false ->
                            [
                                nil,
                                case (is_list(Args1) andalso Args1 =/= []) of
                                    true -> al_cdr(Args1);
                                    false -> nil
                                end,
                                Uid
                            ]
                    end,
                    Args2 = case ((not (Pm =:= nil orelse Pm =:= [])) andalso (not (Pm =:= true))) of
                        true -> al_cons(al_car(Args1), al_nth(1, Ur));
                        false -> Args1
                    end,
                    Attrs0 = xa_air_inst_attrs(Ins),
                    Attrs1 = case (not (Abiv =:= nil orelse Abiv =:= [])) of
                        true -> xa_air_w13b_put_attr(Attrs0, "abi", Abiv, nil);
                        false -> case (al_truthy(IsCall) andalso (not al_null(xa_air_v_get_attr(Attrs0, "abi")))) of
                            true -> xa_air_w13b_drop_attr(Attrs0, "abi", nil);
                            false -> Attrs0
                        end
                    end,
                    Nins = xa_air_mk_inst(
                        Dsts,
                        xa_air_inst_op(Ins),
                        Args2,
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        Attrs1
                    ),
                    Acc1 = case al_null(al_nth(0, Ur)) of
                        true -> Acc;
                        false -> xa_append_fast(al_nth(0, Ur), Acc)
                    end,
                    xa_air_w13b_rw_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Pset,
                        Sub,
                        PromoM,
                        AbiM,
                        Vt,
                        al_nth(2, Ur),
                        al_cons(Nins, Acc1)
                    )
            end
    end.

%% Convert vector `v` from index `i` to `n` into a list.
xa_air_w13b_vec_to_list(V, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> xa_air_w13b_vec_to_list(V, al_wrap((I + 1)), N, al_cons(al_at(V, I), Acc))
    end.

%% Rewrite all blocks of function `fn` for W13-B promotion and `(attr abi ...)` call tagging.
xa_air_w13b_rw_blks(Blks, B, Nb, Pset, Sub, PmSelf, PromoM, AbiM, Vt, Uid, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blks, B),
            Insts = xa_air_blk_insts(Blk),
            Bparams = case ((B =:= 0) andalso (not (PmSelf =:= nil orelse PmSelf =:= [])) andalso (not (PmSelf =:= true))) of
                true -> xa_air_w13b_rewrite_params(xa_air_blk_params(Blk), 0, PmSelf, nil);
                false -> xa_air_blk_params(Blk)
            end,
            Ir = xa_air_w13b_rw_insts(Insts, 0, al_len(Insts), Pset, Sub, PromoM, AbiM, Vt, Uid, nil),
            Tm = xa_air_blk_term(Blk),
            Top = al_str(xa_air_term_op(Tm)),
            Targs0 = xa_air_term_args(Tm),
            Targs1 = case (al_len(Sub) =:= 0) of
                true -> Targs0;
                false -> xa_air_w13b_subst_ops(Targs0, Sub, nil)
            end,
            IsTc = ((Top =:= "tailcall") orelse (Top =:= "tailcall.u")),
            Cname = case (al_truthy(IsTc) andalso
                (is_list(Targs1) andalso Targs1 =/= []) andalso
                (xa_air_v_op_tag(al_car(Targs1)) =:= 'imm-sym')) of
                true -> al_str(xa_air_v_op_arg1(al_car(Targs1)));
                false -> nil
            end,
            Pm = case (Cname =:= nil orelse Cname =:= []) of
                true -> nil;
                false -> xa_air_w13b_mget(PromoM, Cname)
            end,
            Abiv = case (Cname =:= nil orelse Cname =:= []) of
                true -> nil;
                false -> xa_air_w13b_mget(AbiM, Cname)
            end,
            Ur = case ((not (Pm =:= nil orelse Pm =:= [])) andalso (not (Pm =:= true))) of
                true -> xa_air_w13b_unbox_call_args(al_cdr(Targs1), 0, Pm, Pset, Vt, al_cdr(Ir), nil, nil);
                false ->
                    [
                        nil,
                        case (is_list(Targs1) andalso Targs1 =/= []) of
                            true -> al_cdr(Targs1);
                            false -> nil
                        end,
                        al_cdr(Ir)
                    ]
            end,
            Targs2 = case ((not (Pm =:= nil orelse Pm =:= [])) andalso (not (Pm =:= true))) of
                true -> al_cons(al_car(Targs1), al_nth(1, Ur));
                false -> Targs1
            end,
            Tattrs0 = xa_air_term_attrs(Tm),
            Tattrs1 = case (not (Abiv =:= nil orelse Abiv =:= [])) of
                true -> xa_air_w13b_put_attr(Tattrs0, "abi", Abiv, nil);
                false -> case (al_truthy(IsTc) andalso (not al_null(xa_air_v_get_attr(Tattrs0, "abi")))) of
                    true -> xa_air_w13b_drop_attr(Tattrs0, "abi", nil);
                    false -> Tattrs0
                end
            end,
            Ntm = xa_air_mk_term(xa_air_term_op(Tm), Targs2, xa_air_term_src(Tm), Tattrs1),
            Ninsts = case al_null(al_nth(0, Ur)) of
                true -> al_car(Ir);
                false ->
                    xa_air_list_to_vec(
                        xa_append_fast(
                            xa_air_w13b_vec_to_list(al_car(Ir), 0, al_len(al_car(Ir)), nil),
                            lists:reverse(al_nth(0, Ur))
                        )
                    )
            end,
            Nblk = xa_air_mk_blk(xa_air_blk_id(Blk), xa_air_blk_name(Blk), Bparams, Ninsts, Ntm, xa_air_blk_attrs(Blk)),
            xa_air_w13b_rw_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Pset,
                Sub,
                PmSelf,
                PromoM,
                AbiM,
                Vt,
                al_nth(2, Ur),
                al_cons(Nblk, Acc)
            )
    end.

%% Build `abi-m` (`callee-name -> (convs (params ...) (rets ...))`) from finalized `v2m` and `rmvm`.
xa_air_w13b_build_abi_map(Funcs, V2m, Rmvm, Acc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Funcs),
            Nm = xa_air_fn_name(Fn),
            V2e = xa_air_w13b_mget(V2m, Nm),
            Rmve = xa_air_w13b_mget(Rmvm, Nm),
            case ((V2e =:= nil orelse V2e =:= []) andalso (Rmve =:= nil orelse Rmve =:= [])) of
                true -> xa_air_w13b_build_abi_map(al_cdr(Funcs), V2m, Rmvm, Acc);
                false ->
                    Params = case ((not (V2e =:= nil orelse V2e =:= [])) andalso (not (V2e =:= true))) of
                        true -> xa_air_w13b_rewrite_params(xa_air_fn_params(Fn), 0, V2e, nil);
                        false -> xa_air_fn_params(Fn)
                    end,
                    Preps = lists:reverse(xa_air_int_param_types(Params, nil)),
                    Rreps = xa_air_fn_rets(Fn),
                    C0 = case (Rmve =:= nil orelse Rmve =:= []) of
                        true -> nil;
                        false -> ['raw-mv']
                    end,
                    Convs = case (V2e =:= nil orelse V2e =:= []) of
                        true -> C0;
                        false -> al_cons('raw-f64-v2', C0)
                    end,
                    Abiv = [Convs, al_cons(params, Preps), al_cons(rets, Rreps)],
                    xa_air_w13b_build_abi_map(al_cdr(Funcs), V2m, Rmvm, al_put(Acc, Nm, Abiv))
            end
    end.

%% Rewrite every function in `funcs` with W13-B attributes, promoted f64 params, and call-site `(attr abi ...)` clauses.
xa_air_w13b_rw_fns(Funcs, V2m, Rmvm, AbiM, Acc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Funcs),
            Nm = xa_air_fn_name(Fn),
            V2e = xa_air_w13b_mget(V2m, Nm),
            Rmve = xa_air_w13b_mget(Rmvm, Nm),
            Blks = xa_air_fn_blocks(Fn),
            Pset = case ((not (V2e =:= nil orelse V2e =:= [])) andalso (not (V2e =:= true))) of
                true -> xa_air_w13b_promo_name_set(maps:keys(V2e), V2e, #{});
                false -> #{}
            end,
            Sub = case (al_len(Pset) =:= 0) of
                true -> #{};
                false -> xa_air_w13b_collect_unbox_sub(Blks, 0, al_len(Blks), Pset, #{})
            end,
            Nblks = xa_air_w13b_rw_blks(Blks, 0, al_len(Blks), Pset, Sub, V2e, V2m, AbiM, xa_air_fn_valtbl(Fn), 0, nil),
            Nparams = case ((not (V2e =:= nil orelse V2e =:= [])) andalso (not (V2e =:= true))) of
                true -> xa_air_w13b_rewrite_params(xa_air_fn_params(Fn), 0, V2e, nil);
                false -> xa_air_fn_params(Fn)
            end,
            A0 = xa_air_fn_attrs(Fn),
            A1 = case (not (V2e =:= nil orelse V2e =:= [])) of
                true -> xa_air_w13b_add_flag(A0, "raw-f64-v2");
                false -> case al_truthy(xa_air_v_has_attr_p(A0, "raw-f64-v2")) of
                    true -> xa_air_w13b_drop_flag(A0, "raw-f64-v2", nil);
                    false -> A0
                end
            end,
            A2 = case (not (Rmve =:= nil orelse Rmve =:= [])) of
                true -> xa_air_w13b_add_flag(xa_air_w13b_add_flag(A1, "closed-world"), "raw-mv");
                false -> case al_truthy(xa_air_v_has_attr_p(A1, "raw-mv")) of
                    true -> xa_air_w13b_drop_flag(A1, "raw-mv", nil);
                    false -> A1
                end
            end,
            Fn1 = xa_air_mk_fn(
                Nm,
                Nparams,
                xa_air_fn_rets(Fn),
                xa_air_fn_effects(Fn),
                xa_air_fn_caps(Fn),
                Nblks,
                xa_air_fn_valtbl(Fn),
                xa_air_fn_valord(Fn),
                xa_air_fn_blkidx(Fn),
                A2
            ),
            Fn2 = xa_air_opt_rebuild_fn(Fn1, Nblks),
            xa_air_w13b_rw_fns(al_cdr(Funcs), V2m, Rmvm, AbiM, al_cons(Fn2, Acc))
    end.

%% Module-wide AIR-H W13-B promotion pass: promotes closed-world `>8 f64` (`raw-f64-v2`, Tier 1/Tier 2) and
%% direct-only multi-value (`raw-mv`) functions, and attaches `(attr abi ...)` to every direct call targeting them.
xa_air_w13b_promote_mod(Funcs, DataKinds) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> Funcs;
        false ->
            Fm = xa_air_sroa_fn_map(Funcs, #{}),
            Sc = xa_air_w13b_scan_mod(Funcs, Fm, [#{}, #{}, #{}, #{}]),
            Cl = xa_air_w13b_classify_fns(Funcs, al_nth(0, Sc), al_nth(1, Sc), al_nth(3, Sc), #{}, #{}),
            V2m = al_car(Cl),
            Rmvm = xa_air_w13b_rmv_fix(al_cdr(Cl), al_nth(2, Sc), al_wrap((al_len(al_cdr(Cl)) + 2))),
            case ((al_len(V2m) =:= 0) andalso
                (al_len(Rmvm) =:= 0) andalso
                (not al_truthy(xa_air_w13b_any_tagged_p(Funcs)))) of
                true -> Funcs;
                false ->
                    AbiM = xa_air_w13b_build_abi_map(Funcs, V2m, Rmvm, #{}),
                    xa_air_w13b_rw_fns(Funcs, V2m, Rmvm, AbiM, nil)
            end
    end.

%% Audit one runtime AIR function `fn` for B3 cold-sink eligibility from its actual AIR-L body:
%% (1) returns `()` (noreturn error routine), (2) never stores any parameter (or alias) into heap memory via
%% `l.store` / `l.store.wb`, (3) never returns a parameter via `ret`.
xa_air_w13b_audit_sink_fn(Fn) ->
    case (not ((is_list(Fn) andalso Fn =/= []) andalso
        (al_car(Fn) =:= 'air-fn') andalso
        al_null(xa_air_fn_rets(Fn)))) of
        true -> nil;
        false ->
            Pnames = xa_air_w13b_param_name_set(xa_air_fn_params(Fn), #{}),
            Blks = xa_air_fn_blocks(Fn),
            xa_air_w13b_audit_sink_blks(Blks, 0, al_len(Blks), Pnames)
    end.

%% Collect parameter names of `params` into a map.
xa_air_w13b_param_name_set(Params, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            xa_air_w13b_param_name_set(
                al_cdr(Params),
                al_put(Acc, al_str(xa_air_v_param_name(al_car(Params))), true)
            )
    end.

%% Check all blocks of a candidate B3 sink AIR function: no heap store of a param/alias, no non-empty `ret`.
xa_air_w13b_audit_sink_blks(Blks, B, Nb, Pset) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = al_at(Blks, B),
            Insts = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Top = al_str(xa_air_term_op(Tm)),
            case ((Top =:= "ret") andalso al_pairp(xa_air_term_args(Tm))) of
                true -> nil;
                false -> case (not al_truthy(xa_air_w13b_audit_sink_insts(Insts, 0, al_len(Insts), Pset))) of
                    true -> nil;
                    false -> xa_air_w13b_audit_sink_blks(Blks, al_wrap((B + 1)), Nb, Pset)
                end
            end
    end.

%% Check one block's instructions for heap stores of any variable in `pset` (propagating aliases).
xa_air_w13b_audit_sink_insts(Insts, I, N, Pset) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            IsStore = ((Op =:= "l.store") orelse (Op =:= "l.store.wb")),
            ValOp = case (al_truthy(IsStore) andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)) andalso
                al_pairp(al_cdr(al_cdr(Args)))) of
                true -> al_nth(al_wrap((xa_list_len(Args) - 1)), Args);
                false -> nil
            end,
            BadStore = ((not (ValOp =:= nil orelse ValOp =:= [])) andalso
                (xa_air_v_op_tag(ValOp) =:= var) andalso
                maps:is_key(al_str(xa_air_v_op_arg1(ValOp)), Pset)),
            IsAlias = (((Op =:= "l.bitcast") orelse (Op =:= "l.val.bits") orelse (Op =:= "h.refine")) andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                maps:is_key(al_str(xa_air_v_op_arg1(al_car(Args))), Pset)),
            Pset1 = case (al_truthy(IsAlias) andalso (is_list(Dsts) andalso Dsts =/= [])) of
                true -> al_put(Pset, al_str(xa_air_v_dst_name(al_car(Dsts))), true);
                false -> Pset
            end,
            case al_truthy(BadStore) of
                true -> nil;
                false -> xa_air_w13b_audit_sink_insts(Insts, al_wrap((I + 1)), N, Pset1)
            end
    end.

%% Audit every routine in `sinks` against its real AIR-L body in `rt-fm`, returning list of failing names.
xa_air_w13b_audit_sink_list(Sinks, RtFm, Errs) ->
    case (Sinks =:= nil orelse Sinks =:= []) of
        true -> Errs;
        false ->
            S = al_car(Sinks),
            Fn = case maps:is_key(S, RtFm) of
                true -> maps:get(S, RtFm, nil);
                false -> nil
            end,
            xa_air_w13b_audit_sink_list(
                al_cdr(Sinks),
                RtFm,
                case ((not (Fn =:= nil orelse Fn =:= [])) andalso al_truthy(xa_air_w13b_audit_sink_fn(Fn))) of
                    true -> Errs;
                    false -> al_cons(("b3-sink-air-audit-failed:" ++ S), Errs)
                end
            )
    end.

%% SSA variable name of operand `o`, or nil.
% local
xa_air_vsum_var(O) ->
    case ((is_list(O) andalso O =/= []) andalso (xa_air_v_op_tag(O) =:= var)) of
        true -> xa_air_v_op_arg1(O);
        false -> nil
    end.

%% Integer immediate value of operand `o` (non-f64), or nil.
% local
xa_air_vsum_imm(O) ->
    case ((is_list(O) andalso O =/= []) andalso
        (xa_air_v_op_tag(O) =:= 'imm-i') andalso
        is_number(xa_air_v_op_arg1(O)) andalso
        (not is_float(xa_air_v_op_arg1(O)))) of
        true -> xa_air_v_op_arg1(O);
        false -> nil
    end.

%% `(var . imm)` for commutative `(l.and v k)` / `(l.and k v)` instruction `ins`, else nil.
% local
xa_air_vsum_and_vk(Ins) ->
    case (not (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.and")) of
        true -> nil;
        false ->
            As = xa_air_inst_args(Ins),
            V0 = case (xa_list_len(As) =:= 2) of
                true -> xa_air_vsum_var(al_nth(0, As));
                false -> nil
            end,
            V1 = case (xa_list_len(As) =:= 2) of
                true -> xa_air_vsum_var(al_nth(1, As));
                false -> nil
            end,
            K0 = case (xa_list_len(As) =:= 2) of
                true -> xa_air_vsum_imm(al_nth(0, As));
                false -> nil
            end,
            K1 = case (xa_list_len(As) =:= 2) of
                true -> xa_air_vsum_imm(al_nth(1, As));
                false -> nil
            end,
            case ((not (V0 =:= nil orelse V0 =:= [])) andalso (not (K1 =:= nil orelse K1 =:= []))) of
                true -> al_cons(V0, K1);
                false -> case ((not (V1 =:= nil orelse V1 =:= [])) andalso (not (K0 =:= nil orelse K0 =:= []))) of
                    true -> al_cons(V1, K0);
                    false -> nil
                end
            end
    end.

%% Header subtag (`hdr & 248`) of a heap-object kind string, or -1 for tag-only/unknown kinds.
% local
xa_air_licm_kind_subtag(K) ->
    case (K =:= "f64-vec") of
        true -> 56;
        false -> case (K =:= "f32-vec") of
            true -> 88;
            false -> case (K =:= "i64-vec") of
                true -> 136;
                false -> case (K =:= "i32-vec") of
                    true -> 184;
                    false -> case (K =:= "u8-vec") of
                        true -> 248;
                        false -> case (K =:= "map") of
                            true -> 168;
                            false -> case (K =:= "strbuf") of
                                true -> 208;
                                false -> -1
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when `c` tests `(l.eq (l.and (l.val.bits vn) 7) want-tag)` (or subtag `(l.load i64 vn' -5) & 248 == want-sub`).
% local
xa_air_licm_guard_proves_p(C, Vn, WantTag, WantSub, Blocks, Valtbl) ->
    Site = case al_truthy(xa_air_opt_licm_var_p(C)) of
        true -> xa_air_opt_licm_site(al_nth(1, C), Valtbl, Blocks);
        false -> nil
    end,
    Ins = case (is_list(Site) andalso Site =/= []) of
        true -> al_nth(1, Site);
        false -> nil
    end,
    As = case ((not (Ins =:= nil orelse Ins =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.eq")) of
        true -> xa_air_inst_args(Ins);
        false -> nil
    end,
    Want = case (WantSub >= 0) of
        true -> WantSub;
        false -> WantTag
    end,
    X = case (not (xa_list_len(As) =:= 2)) of
        true -> nil;
        false -> case (xa_air_vsum_imm(al_nth(1, As)) =:= Want) of
            true -> al_nth(0, As);
            false -> case (xa_air_vsum_imm(al_nth(0, As)) =:= Want) of
                true -> al_nth(1, As);
                false -> nil
            end
        end
    end,
    Asite = case al_truthy(xa_air_opt_licm_var_p(X)) of
        true -> xa_air_opt_licm_site(al_nth(1, X), Valtbl, Blocks);
        false -> nil
    end,
    Ains = case (is_list(Asite) andalso Asite =/= []) of
        true -> al_nth(1, Asite);
        false -> nil
    end,
    Avk = case (Ains =:= nil orelse Ains =:= []) of
        true -> nil;
        false -> xa_air_vsum_and_vk(Ains)
    end,
    Ssite = case ((not (Avk =:= nil orelse Avk =:= [])) andalso
        (al_cdr(Avk) =:= case (WantSub >= 0) of
            true -> 248;
            false -> 7
        end)) of
        true -> xa_air_opt_licm_site(al_car(Avk), Valtbl, Blocks);
        false -> nil
    end,
    Sins = case (is_list(Ssite) andalso Ssite =/= []) of
        true -> al_nth(1, Ssite);
        false -> nil
    end,
    Sop = case (Sins =:= nil orelse Sins =:= []) of
        true -> "";
        false -> xa_air_opt_licm_opstr(xa_air_inst_op(Sins))
    end,
    Sas = case (Sins =:= nil orelse Sins =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Sins)
    end,
    case (Sins =:= nil orelse Sins =:= []) of
        true -> nil;
        false -> case (WantSub < 0) of
            true -> ((Sop =:= "l.val.bits") andalso (xa_air_vsum_var(al_car(Sas)) =:= Vn));
            false -> case ((Sop =:= "l.load") andalso
                (xa_list_len(Sas) =:= 3) andalso
                (xa_air_vsum_imm(al_nth(2, Sas)) =:= -5) andalso
                (not al_null(xa_air_vsum_var(al_nth(1, Sas))))) of
                true -> Lv = xa_air_vsum_var(al_nth(1, Sas)),
                Rs = case (Lv =:= Vn) of
                    true -> nil;
                    false -> xa_air_opt_licm_site(Lv, Valtbl, Blocks)
                end,
                Ri = case (is_list(Rs) andalso Rs =/= []) of
                    true -> al_nth(1, Rs);
                    false -> nil
                end,
                ((Lv =:= Vn) orelse
                    ((not (Ri =:= nil orelse Ri =:= [])) andalso
                        (xa_air_opt_licm_opstr(xa_air_inst_op(Ri)) =:= "h.refine") andalso
                        (xa_air_vsum_var(al_car(xa_air_inst_args(Ri))) =:= Vn)));
                false -> nil
            end
        end
    end.

%% True when a strict dominator of block `b` proved tag/subtag fact `(want-tag, want-sub)` on `vn` along a sole-pred chain.
% local
% -spec xa_air_licm_dom_guard_p(any(), integer(), integer(), integer(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_licm_dom_guard_p(Vn, WantTag, WantSub, B, Blocks, Blkidx, PredsM, Idom, Valtbl, N) ->
    P = case (Idom =:= nil orelse Idom =:= []) of
        true -> nil;
        false -> maps:get(B, Idom, nil)
    end,
    Tm = case ((P =:= nil orelse P =:= []) orelse (P =:= B) orelse (N =< 0)) of
        true -> nil;
        false -> xa_air_blk_term(al_at(Blocks, P))
    end,
    As = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tm)
    end,
    case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> case ((xa_air_opt_licm_opstr(xa_air_term_op(Tm)) =:= "br") andalso
            (xa_list_len(As) =:= 3) andalso
            al_pairp(al_nth(1, As)) andalso
            (al_car(al_nth(1, As)) =:= 'blk-ref') andalso
            (maps:get(al_nth(1, al_nth(1, As)), Blkidx, nil) =:= B) andalso
            (not (maps:get(al_nth(1, al_nth(2, As)), Blkidx, nil) =:= B)) andalso
            (maps:get(B, PredsM, nil) =:= [P]) andalso
            al_truthy(xa_air_licm_guard_proves_p(al_nth(0, As), Vn, WantTag, WantSub, Blocks, Valtbl))) of
            true -> true;
            false -> xa_air_licm_dom_guard_p(
                Vn,
                WantTag,
                WantSub,
                P,
                Blocks,
                Blkidx,
                PredsM,
                Idom,
                Valtbl,
                al_wrap((N - 1))
            )
        end
    end.

%% True when every fact in `need` is proven for preheader variable `vn` at `pre` by its own facts or a strict
%% dominating tag/subtag guard (never uses the header-parameter `pre-jump` shortcut).
% local
xa_air_opt_licm_facts_proved_at_pre_p(Need, Vn, Pre, Blocks, Blkidx, PredsM, Idom, Valtbl) ->
    Have = xa_air_opt_licm_facts_of(Vn, Valtbl),
    case al_truthy(xa_air_opt_licm_facts_sub_p(Need, Have)) of
        true -> true;
        false -> case ((Idom =:= nil orelse Idom =:= []) orelse (not is_number(Pre))) of
            true -> nil;
            false -> xa_air_licm_facts_dom_all_p(Need, Have, Vn, Pre, Blocks, Blkidx, PredsM, Idom, Valtbl)
        end
    end.

%% True when every fact in `need` holds for a loop-invariant header parameter's preheader value `vn` at `pre`.
xa_air_opt_licm_facts_at_pre_p(Need, Vn, Pre, Blocks, Blkidx, PredsM, Idom, Valtbl) ->
    case al_truthy(xa_air_opt_licm_facts_proved_at_pre_p(Need, Vn, Pre, Blocks, Blkidx, PredsM, Idom, Valtbl)) of
        true -> true;
        false -> case ((not (Idom =:= nil orelse Idom =:= [])) andalso
            is_number(Pre) andalso
            al_truthy(xa_air_opt_licm_pre_jump_p(Pre, Blocks)) andalso
            (not al_truthy(xa_air_opt_licm_tag_p(Need, "len-of")))) of
            true -> true;
            false -> nil
        end
    end.

%% Check each fact of `need` against `have` or a strict dominating guard above `pre`.
% local
% -spec xa_air_licm_facts_dom_all_p(any(), any(), any(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_licm_facts_dom_all_p(Need, Have, Vn, Pre, Blocks, Blkidx, PredsM, Idom, Valtbl) ->
    case (Need =:= nil orelse Need =:= []) of
        true -> true;
        false ->
            F = al_car(Need),
            Ok = case al_truthy(xa_air_opt_list_has_eq_p(Have, F)) of
                true -> true;
                false -> case ((F =:= "fix") orelse (F =:= ["tag", 0])) of
                    true -> xa_air_licm_dom_guard_p(Vn, 0, -1, Pre, Blocks, Blkidx, PredsM, Idom, Valtbl, 32);
                    false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= "kind") andalso al_pairp(al_cdr(F))) of
                        true -> K = al_nth(1, F),
                        case (K =:= "string") of
                            true -> xa_air_licm_dom_guard_p(Vn, 2, -1, Pre, Blocks, Blkidx, PredsM, Idom, Valtbl, 32);
                            false ->
                                St = xa_air_licm_kind_subtag(K),
                                case (St >= 0) of
                                    true ->
                                        xa_air_licm_dom_guard_p(Vn, -1, St, Pre, Blocks, Blkidx, PredsM, Idom, Valtbl, 32);
                                    false -> nil
                                end
                        end;
                        false -> nil
                    end
                end
            end,
            case al_truthy(Ok) of
                true -> xa_air_licm_facts_dom_all_p(al_cdr(Need), Have, Vn, Pre, Blocks, Blkidx, PredsM, Idom, Valtbl);
                false -> nil
            end
    end.

%% Proven container kind required by pure read-only vector-sum runtime callee `rtn`, else nil.
% local
xa_air_vsum_rt_kind(Rtn) ->
    case (Rtn =:= "rt_b_i64_vec_sum") of
        true -> "i64-vec";
        false -> case (Rtn =:= "rt_b_i32_vec_sum") of
            true -> "i32-vec";
            false -> case ((Rtn =:= "rt_b_f64_vec_sum") orelse (Rtn =:= "rt_b_f64_vec_sum_u")) of
                true -> "f64-vec";
                false -> case (Rtn =:= "rt_b_f32_vec_sum") of
                    true -> "f32-vec";
                    false -> case (Rtn =:= "rt_b_u8_vec_sum") of
                        true -> "u8-vec";
                        false -> nil
                    end
                end
            end
        end
    end.

%% True when instruction `ins` is a 1-arg pure vector-sum `call.rt` returning a single value.
% local
xa_air_vsum_inst_p(Ins) ->
    Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
    As = xa_air_inst_args(Ins),
    Ds = xa_air_inst_dsts(Ins),
    case (Op =:= "call.rt") of
        true ->
            case (xa_list_len(As) =:= 2) of
                true ->
                    case (is_list(Ds) andalso Ds =/= []) of
                        true ->
                            case al_null(al_cdr(Ds)) of
                                true ->
                                    case al_truthy(xa_air_opt_licm_var_p(al_nth(1, As))) of
                                        true ->
                                            (not al_null(xa_air_vsum_rt_kind(xa_air_v_callee_name(As))));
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

%% Cheap pre-screen: true when any block of `blocks[b..nb)` contains a pure vector-sum `call.rt`.
% local
% -spec xa_air_vsum_any_p(list(), integer(), integer(), integer()) -> any().
xa_air_vsum_any_p(Blocks, B, Nb, I) ->
    case (B >= Nb) of
        true -> nil;
        false -> case (I >= al_len(xa_air_blk_insts(al_at(Blocks, B)))) of
            true -> xa_air_vsum_any_p(Blocks, al_wrap((B + 1)), Nb, 0);
            false -> case al_truthy(xa_air_vsum_inst_p(al_at(xa_air_blk_insts(al_at(Blocks, B)), I))) of
                true -> true;
                false -> xa_air_vsum_any_p(Blocks, B, Nb, al_wrap((I + 1)))
            end
        end
    end.

%% True when every instruction in `bids` is read-only (no store/alloc/barrier/write-call; allows `vsum` & `hash_seed`).
% local
% -spec xa_air_vsum_ro_loop_p(any(), list()) -> any().
xa_air_vsum_ro_loop_p(Bids, Blocks) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> true;
        false ->
            Blk = al_at(Blocks, al_car(Bids)),
            Is = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Ti = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_op_info(xa_air_opt_licm_opstr(xa_air_term_op(Tm)))
            end,
            case (not (Ti =:= nil orelse Ti =:= [])) of
                true ->
                    case (al_nth(4, Ti) =:= 0) of
                        true ->
                            case al_truthy(xa_air_vsum_ro_insts_p(Is, 0, al_len(Is))) of
                                true ->
                                    xa_air_vsum_ro_loop_p(al_cdr(Bids), Blocks);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Instruction loop backing `xa-air-vsum-ro-loop-p`.
% local
% -spec xa_air_vsum_ro_insts_p(list(), integer(), integer()) -> any().
xa_air_vsum_ro_insts_p(Is, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Is, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            Info = xa_air_op_info(Op),
            Ok = case al_truthy(xa_air_vsum_inst_p(Ins)) of
                true -> true;
                false -> case ((Op =:= "call.rt") andalso
                    (xa_air_v_callee_name(xa_air_inst_args(Ins)) =:= "rt_w1d_hash_seed")) of
                    true -> true;
                    false -> case ((Info =:= nil orelse Info =:= []) orelse
                        al_truthy(string_eq_at(Op, 0, "call")) orelse
                        (not ((al_nth(5, Info) band 1022) =:= 0))) of
                        true -> nil;
                        false -> ((al_nth(4, Info) band 478) =:= 0)
                    end
                end
            end,
            case al_truthy(Ok) of
                true -> xa_air_vsum_ro_insts_p(Is, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% True when every instruction in `is[i..n)` is pure and non-trapping (effect mask 0).
% local
% -spec xa_air_vsum_pure_insts_p(list(), integer(), integer()) -> any().
xa_air_vsum_pure_insts_p(Is, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(begin
            Inf = xa_air_op_info(xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Is, I)))),
            ((not (Inf =:= nil orelse Inf =:= [])) andalso
                (al_nth(4, Inf) =:= 0) andalso
                (al_nth(5, Inf) =:= 0))
        end) of
            true -> xa_air_vsum_pure_insts_p(Is, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% First hoistable `vsum` instruction index in `is[i..n)` ahead of any effectful op, else -1.
% local
% -spec xa_air_vsum_find_idx(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> integer().
xa_air_vsum_find_idx(Is, I, N, Ps, Body, EntryP, Pre, Blocks, Blkidx, PredsM, Idom, Valtbl) ->
    case (I >= N) of
        true -> -1;
        false ->
            Ins = al_at(Is, I),
            Inf = xa_air_op_info(xa_air_opt_licm_opstr(xa_air_inst_op(Ins))),
            case al_truthy(xa_air_vsum_inst_p(Ins)) of
                true -> Vn = al_nth(1, al_nth(1, xa_air_inst_args(Ins))),
                Knd = xa_air_vsum_rt_kind(xa_air_v_callee_name(xa_air_inst_args(Ins))),
                Mo = case maps:is_key(Vn, Ps) of
                    true -> maps:get(Vn, Ps, nil);
                    false -> [var, Vn]
                end,
                Mv = case al_truthy(xa_air_opt_licm_var_p(Mo)) of
                    true -> al_nth(1, Mo);
                    false -> nil
                end,
                Db = case (Mv =:= nil orelse Mv =:= []) of
                    true -> nil;
                    false ->
                        S = xa_air_opt_licm_site(Mv, Valtbl, Blocks),
                        case (is_list(S) andalso S =/= []) of
                            true -> al_nth(0, S);
                            false -> nil
                        end
                end,
                Ok = case al_truthy(EntryP) of
                    true ->
                        case (not (Mv =:= nil orelse Mv =:= [])) of
                            true ->
                                case maps:is_key(Vn, Ps) of
                                    true ->
                                        xa_air_opt_licm_facts_sub_p([["kind", Knd]], xa_air_opt_licm_facts_of(Mv, Valtbl));
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false ->
                        case (not (Mv =:= nil orelse Mv =:= [])) of
                            true ->
                                case is_number(Db) of
                                    true ->
                                        case (not maps:is_key(Db, Body)) of
                                            true ->
                                                xa_air_opt_licm_facts_proved_at_pre_p(
                                                    [["kind", Knd]],
                                                    Mv,
                                                    Pre,
                                                    Blocks,
                                                    Blkidx,
                                                    PredsM,
                                                    Idom,
                                                    Valtbl
                                                );
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end
                end,
                case al_truthy(Ok) of
                    true -> I;
                    false -> -1
                end;
                false -> case ((not (Inf =:= nil orelse Inf =:= [])) andalso
                    (al_nth(4, Inf) =:= 0) andalso
                    (al_nth(5, Inf) =:= 0)) of
                    true -> xa_air_vsum_find_idx(
                        Is,
                        al_wrap((I + 1)),
                        N,
                        Ps,
                        Body,
                        EntryP,
                        Pre,
                        Blocks,
                        Blkidx,
                        PredsM,
                        Idom,
                        Valtbl
                    );
                    false -> -1
                end
            end
    end.

%% Clone pure instructions `is[i..n)` with fresh names (`pfx`), updating substitution `sm`: `(rev-insts . sm)`.
% local
% -spec xa_air_vsum_clone_insts(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_vsum_clone_insts(Is, I, N, Pfx, Valtbl, Sm, Acc) ->
    case (I >= N) of
        true -> al_cons(lists:reverse(Acc), Sm);
        false ->
            Ins = xa_air_opt_subst_inst(al_at(Is, I), Sm),
            Ds = xa_air_inst_dsts(Ins),
            D0 = case (is_list(Ds) andalso Ds =/= []) of
                true -> al_car(Ds);
                false -> nil
            end,
            Nn = case (D0 =:= nil orelse D0 =:= []) of
                true -> nil;
                false -> xa_air_opt_licm_fresh(al_nth(0, D0), Pfx, 0, Valtbl, Sm)
            end,
            Nins = case (D0 =:= nil orelse D0 =:= []) of
                true -> Ins;
                false ->
                    xa_air_mk_inst(
                        [[Nn, al_nth(1, D0)]],
                        xa_air_inst_op(Ins),
                        xa_air_inst_args(Ins),
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    )
            end,
            xa_air_vsum_clone_insts(
                Is,
                al_wrap((I + 1)),
                N,
                Pfx,
                Valtbl,
                case (D0 =:= nil orelse D0 =:= []) of
                    true -> Sm;
                    false -> al_put(Sm, al_nth(0, D0), [var, Nn])
                end,
                al_cons(Nins, Acc)
            )
    end.

%% Parameter substitution map binding header `params` to `eargs`.
% local
xa_air_vsum_bind_map(Params, Eargs, Sm) ->
    case ((Params =:= nil orelse Params =:= []) orelse (Eargs =:= nil orelse Eargs =:= [])) of
        true -> Sm;
        false ->
            xa_air_vsum_bind_map(
                al_cdr(Params),
                al_cdr(Eargs),
                al_put(Sm, al_nth(0, al_car(Params)), al_car(Eargs))
            )
    end.

%% Rewrite terminator `tm` replacing target block name `old-nm` with `(blk-ref new-nm nil)`.
% local
xa_air_vsum_retarget_term(Tm, OldNm, NewNm) ->
    xa_air_mk_term(
        xa_air_term_op(Tm),
        xa_air_vsum_retarget_ops(xa_air_term_args(Tm), OldNm, NewNm, nil),
        xa_air_term_src(Tm),
        xa_air_term_attrs(Tm)
    ).

%% Operand list helper for `xa-air-vsum-retarget-term` (retargets both direct `blk-ref` and `sw-arm` targets).
% local
xa_air_vsum_retarget_ops(Ops, OldNm, NewNm, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            O = al_car(Ops),
            O2 = case ((is_list(O) andalso O =/= []) andalso
                (al_car(O) =:= 'blk-ref') andalso
                (al_nth(1, O) =:= OldNm)) of
                true -> ['blk-ref', NewNm, nil];
                false -> case ((is_list(O) andalso O =/= []) andalso
                    (al_car(O) =:= 'sw-arm') andalso
                    al_pairp(al_nth(2, O)) andalso
                    (al_car(al_nth(2, O)) =:= 'blk-ref') andalso
                    (al_nth(1, al_nth(2, O)) =:= OldNm)) of
                    true -> ['sw-arm', al_nth(1, O), ['blk-ref', NewNm, nil]];
                    false -> O
                end
            end,
            xa_air_vsum_retarget_ops(al_cdr(Ops), OldNm, NewNm, al_cons(O2, Acc))
    end.

%% Attempt zero-speculation guarded preheader hoisting of one pure `*_vec_sum` call in natural loop `h`.
% local
xa_air_vsum_try_loop(Fn, H, Hm, PredsM, Rn, Rpo, Idom, Blocks, Blkidx, Valtbl) ->
    Body = xa_air_opt_licm_body_wl(maps:get(H, Hm, nil), al_put(#{}, H, true), PredsM, Rn),
    Bids = xa_air_opt_licm_body_order(Rpo, Body, nil),
    Outs = xa_air_opt_licm_outside_preds(maps:get(H, PredsM, nil), Body, nil),
    EntryP = ((H =:= 0) andalso (Outs =:= nil orelse Outs =:= [])),
    Pre = case al_truthy(EntryP) of
        true -> entry;
        false -> case ((not (H =:= 0)) andalso (is_list(Outs) andalso Outs =/= []) andalso al_null(al_cdr(Outs))) of
            true -> al_car(Outs);
            false -> nil
        end
    end,
    Hblk = al_at(Blocks, H),
    Hnm = xa_air_blk_name(Hblk),
    Htm = xa_air_blk_term(Hblk),
    Htas = case (Htm =:= nil orelse Htm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Htm)
    end,
    PreArgs = case is_number(Pre) of
        true -> xa_air_opt_licm_edge_args([Pre], Blocks, Hnm, nil);
        false -> nil
    end,
    BrOk = case (al_truthy(EntryP) orelse (is_number(Pre) andalso (xa_list_len(PreArgs) =:= 1))) of
        true ->
            case (not (Htm =:= nil orelse Htm =:= [])) of
                true ->
                    case (xa_air_opt_licm_opstr(xa_air_term_op(Htm)) =:= "br") of
                        true ->
                            case (xa_list_len(Htas) =:= 3) of
                                true ->
                                    case al_null(al_nth(2, al_nth(1, Htas))) of
                                        true ->
                                            case al_null(al_nth(2, al_nth(2, Htas))) of
                                                true ->
                                                    case al_truthy(xa_air_vsum_pure_insts_p(xa_air_blk_insts(Hblk), 0, al_len(xa_air_blk_insts(Hblk)))) of
                                                        true ->
                                                            xa_air_vsum_ro_loop_p(Bids, Blocks);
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
    T1 = case al_truthy(BrOk) of
        true -> maps:get(al_nth(1, al_nth(1, Htas)), Blkidx, nil);
        false -> nil
    end,
    T2 = case al_truthy(BrOk) of
        true -> maps:get(al_nth(1, al_nth(2, Htas)), Blkidx, nil);
        false -> nil
    end,
    T1Exit = (is_number(T1) andalso
        (not maps:is_key(T1, Body)) andalso
        is_number(T2) andalso
        maps:is_key(T2, Body)),
    T2Exit = (is_number(T2) andalso
        (not maps:is_key(T2, Body)) andalso
        is_number(T1) andalso
        maps:is_key(T1, Body)),
    Eid = case al_truthy(T1Exit) of
        true -> T1;
        false -> case al_truthy(T2Exit) of
            true -> T2;
            false -> nil
        end
    end,
    Bid = case al_truthy(T1Exit) of
        true -> T2;
        false -> case al_truthy(T2Exit) of
            true -> T1;
            false -> nil
        end
    end,
    case ((Eid =:= nil orelse Eid =:= []) orelse
        (Bid =:= nil orelse Bid =:= []) orelse
        (not (maps:get(Bid, PredsM, nil) =:= [H])) orelse
        al_pairp(xa_air_blk_params(al_at(Blocks, Bid))) orelse
        al_pairp(xa_air_blk_params(al_at(Blocks, Eid)))) of
        true -> nil;
        false ->
            Eblk = al_at(Blocks, Eid),
            Etm = xa_air_blk_term(Eblk),
            Eop = case (Etm =:= nil orelse Etm =:= []) of
                true -> "";
                false -> xa_air_opt_licm_opstr(xa_air_term_op(Etm))
            end,
            Bblk = al_at(Blocks, Bid),
            Bis = xa_air_blk_insts(Bblk),
            Ps = xa_air_opt_licm_inv_params(
                xa_air_blk_params(Hblk),
                0,
                xa_air_opt_licm_edge_args(maps:get(H, Hm, nil), Blocks, Hnm, nil),
                PreArgs,
                EntryP,
                Pre,
                Blocks,
                Blkidx,
                PredsM,
                Idom,
                Valtbl,
                #{}
            ),
            ExitOk = ((Eop =:= "ret") orelse
                ((Eop =:= "jump") andalso
                    (al_len(xa_air_opt_loop_out_uses(
                        Blocks,
                        0,
                        al_len(Blocks),
                        al_put(Body, Eid, true),
                        xa_air_opt_loop_defs([H, Eid], Blocks, #{}),
                        #{}
                    )) =:= 0))),
            Vidx = case (al_truthy(ExitOk) andalso
                (al_len(xa_air_blk_insts(Eblk)) =< 4) andalso
                al_truthy(xa_air_vsum_pure_insts_p(xa_air_blk_insts(Eblk), 0, al_len(xa_air_blk_insts(Eblk))))) of
                true ->
                    xa_air_vsum_find_idx(
                        Bis,
                        0,
                        al_len(Bis),
                        Ps,
                        Body,
                        EntryP,
                        Pre,
                        Blocks,
                        Blkidx,
                        PredsM,
                        Idom,
                        Valtbl
                    );
                false -> -1
            end,
            case (Vidx < 0) of
                true -> nil;
                false ->
                    Vins = al_at(Bis, Vidx),
                    Rdst = al_nth(0, al_car(xa_air_inst_dsts(Vins))),
                    Vn = al_nth(1, al_nth(1, xa_air_inst_args(Vins))),
                    Vpre = case maps:is_key(Vn, Ps) of
                        true -> maps:get(Vn, Ps, nil);
                        false -> [var, Vn]
                    end,
                    case (al_len(xa_air_opt_loop_out_uses(Blocks, 0, al_len(Blocks), Body, al_put(#{}, Rdst, true), #{})) > 0) of
                        true -> nil;
                        false -> case al_truthy(EntryP) of
                            true -> xa_air_opt_licm_vsum_fn(
                                xa_air_opt_rebuild_fn(
                                    Fn,
                                    xa_air_list_to_vec(
                                        xa_air_opt_licm_entry_pre(
                                            xa_air_opt_licm_vec_to_list(Blocks, al_wrap((al_len(Blocks) - 1)), nil),
                                            nil,
                                            Blkidx,
                                            Valtbl
                                        )
                                    )
                                )
                            );
                            false -> PgNm = xa_air_opt_licm_fresh_blk("vsum_g", 0, Blkidx),
                            PeNm = xa_air_opt_licm_fresh_blk("vsum_e", 0, al_put(Blkidx, PgNm, -1)),
                            PhNm = xa_air_opt_licm_fresh_blk("vsum_h", 0, al_put(al_put(Blkidx, PgNm, -1), PeNm, -1)),
                            Sm0 = xa_air_vsum_bind_map(xa_air_blk_params(Hblk), al_car(PreArgs), #{}),
                            Ch = xa_air_vsum_clone_insts(
                                xa_air_blk_insts(Hblk),
                                0,
                                al_len(xa_air_blk_insts(Hblk)),
                                "_vg",
                                Valtbl,
                                Sm0,
                                nil
                            ),
                            Ce = xa_air_vsum_clone_insts(
                                xa_air_blk_insts(Eblk),
                                0,
                                al_len(xa_air_blk_insts(Eblk)),
                                "_ve",
                                Valtbl,
                                al_cdr(Ch),
                                nil
                            ),
                            Cg = xa_air_opt_subst_op(al_nth(0, Htas), al_cdr(Ch)),
                            PgBlk = xa_air_mk_blk(
                                -1,
                                PgNm,
                                nil,
                                xa_air_list_to_vec(al_car(Ch)),
                                xa_air_mk_term(
                                    "br",
                                    [
                                        Cg,
                                        [
                                            'blk-ref',
                                            case al_truthy(T1Exit) of
                                                true -> PeNm;
                                                false -> PhNm
                                            end,
                                            nil
                                        ],
                                        [
                                            'blk-ref',
                                            case al_truthy(T1Exit) of
                                                true -> PhNm;
                                                false -> PeNm
                                            end,
                                            nil
                                        ]
                                    ],
                                    nil,
                                    nil
                                ),
                                nil
                            ),
                            PeBlk = xa_air_mk_blk(
                                -1,
                                PeNm,
                                nil,
                                xa_air_list_to_vec(al_car(Ce)),
                                xa_air_opt_subst_term(Etm, al_cdr(Ce)),
                                nil
                            ),
                            Hvins = xa_air_mk_inst(
                                xa_air_inst_dsts(Vins),
                                "call.rt",
                                [al_nth(0, xa_air_inst_args(Vins)), Vpre],
                                xa_air_inst_facts(Vins),
                                xa_air_inst_src(Vins),
                                xa_air_inst_attrs(Vins)
                            ),
                            PhBlk = xa_air_mk_blk(
                                -1,
                                PhNm,
                                nil,
                                xa_air_list_to_vec([Hvins]),
                                xa_air_mk_term("jump", [['blk-ref', Hnm, al_car(PreArgs)]], nil, nil),
                                nil
                            ),
                            Pblk = al_at(Blocks, Pre),
                            Pblk2 = xa_air_mk_blk(
                                xa_air_blk_id(Pblk),
                                xa_air_blk_name(Pblk),
                                xa_air_blk_params(Pblk),
                                xa_air_blk_insts(Pblk),
                                xa_air_vsum_retarget_term(xa_air_blk_term(Pblk), Hnm, PgNm),
                                xa_air_blk_attrs(Pblk)
                            ),
                            Bblk2 = xa_air_mk_blk(
                                xa_air_blk_id(Bblk),
                                xa_air_blk_name(Bblk),
                                nil,
                                xa_air_opt_licm_drop_insts(Bis, 0, al_len(Bis), al_put(#{}, Rdst, true), nil, nil),
                                xa_air_blk_term(Bblk),
                                xa_air_blk_attrs(Bblk)
                            ),
                            Rm = al_put(al_put(#{}, Pre, Pblk2), Bid, Bblk2),
                            xa_air_opt_rebuild_fn(
                                Fn,
                                xa_air_list_to_vec(xa_air_opt_loop_blk_list(Blocks, 0, al_len(Blocks), Rm, [PgBlk, PeBlk, PhBlk], nil))
                            )
                        end
                    end
            end
    end.

%% Hoist pure loop-invariant `*_vec_sum` calls out of read-only counted loops via zero-speculation guarded preheaders.
xa_air_opt_licm_vsum_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    Blkidx = xa_air_fn_blkidx(Fn),
    case ((Nb =< 2) orelse
        (Blkidx =:= nil orelse Blkidx =:= []) orelse
        (not al_truthy(xa_air_opt_licm_has_retreat_p(Blocks, 0, Nb, Blkidx))) orelse
        al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb)) orelse
        (not al_truthy(xa_air_vsum_any_p(Blocks, 0, Nb, 0)))) of
        true -> Fn;
        false ->
            Pri = xa_air_opt_blks_pri(Blocks, Blkidx),
            PredsM = al_nth(0, Pri),
            Rpo = al_nth(1, Pri),
            Idom = al_nth(2, Pri),
            Hm = xa_air_opt_licm_backedges(Rpo, Blocks, Blkidx, Idom, #{}),
            case (al_len(Hm) =:= 0) of
                true -> Fn;
                false ->
                    xa_air_vsum_try_hdrs(
                        xa_air_opt_licm_headers(Rpo, Hm, nil),
                        Fn,
                        Hm,
                        PredsM,
                        xa_air_opt_build_rpo_num(Rpo, 0, #{}),
                        Rpo,
                        Idom,
                        Blocks,
                        Blkidx,
                        xa_air_fn_valtbl(Fn)
                    )
            end
    end.

%% Try each natural loop header for `xa-air-opt-licm-vsum-fn`, returning after the first hoist (or original `fn`).
% local
xa_air_vsum_try_hdrs(Hdrs, Fn, Hm, PredsM, Rn, Rpo, Idom, Blocks, Blkidx, Valtbl) ->
    case (Hdrs =:= nil orelse Hdrs =:= []) of
        true -> Fn;
        false ->
            R = xa_air_vsum_try_loop(Fn, al_car(Hdrs), Hm, PredsM, Rn, Rpo, Idom, Blocks, Blkidx, Valtbl),
            case (not (R =:= nil orelse R =:= [])) of
                true -> R;
                false -> xa_air_vsum_try_hdrs(al_cdr(Hdrs), Fn, Hm, PredsM, Rn, Rpo, Idom, Blocks, Blkidx, Valtbl)
            end
    end.

%% True when `vname` is passed on `lp`'s preheader edge into a header param whose facts prove packed-vector (`off=3`)
%% or string (`off=6`).
% local
% -spec xa_air_opt_loop_pre_kind_p(any(), integer(), any(), any(), any()) -> any().
xa_air_opt_loop_pre_kind_p(Vname, Off, Hps, Pas, Valtbl) ->
    case ((Hps =:= nil orelse Hps =:= []) orelse (Pas =:= nil orelse Pas =:= [])) of
        true -> nil;
        false -> case ((al_car(Pas) =:= [var, Vname]) andalso
            al_truthy(begin
                F = xa_air_opt_licm_facts_of(al_nth(0, al_car(Hps)), Valtbl),
                case (Off =:= 3) of
                    true -> xa_air_opt_licm_pvec_kind_p(F);
                    false -> xa_air_opt_loop_kind_p(F, "string")
                end
            end)) of
            true -> true;
            false -> xa_air_opt_loop_pre_kind_p(Vname, Off, al_cdr(Hps), al_cdr(Pas), Valtbl)
        end
    end.

%% True when a strict dominator of block `db` proves any packed-vector subtag (56/88/136/184/248) on `vname`.
% local
% -spec xa_air_licm_dom_pvec_p(any(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_licm_dom_pvec_p(Vname, Db, Blocks, Blkidx, PredsM, Idom, Valtbl) ->
    case xa_air_licm_dom_guard_p(Vname, -1, 248, Db, Blocks, Blkidx, PredsM, Idom, Valtbl, 32) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_licm_dom_guard_p(Vname, -1, 136, Db, Blocks, Blkidx, PredsM, Idom, Valtbl, 32) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_air_licm_dom_guard_p(Vname, -1, 56, Db, Blocks, Blkidx, PredsM, Idom, Valtbl, 32) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xa_air_licm_dom_guard_p(Vname, -1, 184, Db, Blocks, Blkidx, PredsM, Idom, Valtbl, 32) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xa_air_licm_dom_guard_p(Vname, -1, 88, Db, Blocks, Blkidx, PredsM, Idom, Valtbl, 32)
                            end
                    end
            end
    end.

%% True when `(l.load (type i64) V (i off))` defining `vn` reads a packed-vector (`off=3`) or string (`off=6`) length
%% hoisted out of `lp` onto a preheader value whose kind is proved by a dominating guard or `lp`'s header param facts.
xa_air_opt_loop_hoisted_len_p(Vn, Op, Args, Lp, Fx) ->
    case (not ((Op =:= "l.load") andalso
        (xa_list_len(Args) =:= 3) andalso
        al_pairp(al_nth(0, Args)) andalso
        (al_car(al_nth(0, Args)) =:= 'imm-type') andalso
        (al_str(al_nth(1, al_nth(0, Args))) =:= "i64") andalso
        al_truthy(xa_air_opt_licm_var_p(al_nth(1, Args))))) of
        true -> nil;
        false ->
            Off = xa_air_opt_loop_imm(al_nth(2, Args)),
            Vname = al_nth(1, al_nth(1, Args)),
            Db = xa_air_opt_loop_dblk(Vn, Fx),
            case (not (is_number(Db) andalso ((Off =:= 3) orelse (Off =:= 6)))) of
                true -> nil;
                false ->
                    Blocks = al_at(Fx, 0),
                    Blkidx = al_at(Fx, 1),
                    Valtbl = al_at(Fx, 2),
                    PredsM = al_at(Fx, 3),
                    Idom = al_at(Fx, 5),
                    Hps = xa_air_blk_params(al_at(Blocks, al_at(Lp, 0))),
                    Pas = al_at(Lp, 7),
                    case case (is_list(Pas) andalso Pas =/= []) of
                        true ->
                            xa_air_opt_loop_pre_kind_p(Vname, Off, Hps, Pas, Valtbl);
                        false -> nil
                    end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (Off =:= 3) of
                                true -> xa_air_licm_dom_pvec_p(Vname, Db, Blocks, Blkidx, PredsM, Idom, Valtbl);
                                false -> xa_air_licm_dom_guard_p(Vname, 2, -1, Db, Blocks, Blkidx, PredsM, Idom, Valtbl, 32)
                            end
                    end
            end
    end.

%% Collect reverse CFG adjacency `preds-m` (`tid -> list of pred bids`).
% local
% -spec xa_air_r2u_add_preds(any(), integer(), any(), any()) -> any().
xa_air_r2u_add_preds(Ops, B, Blkidx, Pm) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Pm;
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case (Tg =:= 'blk-ref') of
                true -> Tid = maps:get(xa_air_v_op_arg1(A), Blkidx, nil),
                xa_air_r2u_add_preds(
                    al_cdr(Ops),
                    B,
                    Blkidx,
                    case (Tid =:= nil orelse Tid =:= []) of
                        true -> Pm;
                        false -> al_put(Pm, Tid, al_cons(B, maps:get(Tid, Pm, nil)))
                    end
                );
                false -> case (Tg =:= 'sw-arm') of
                    true -> Br = xa_air_v_op_arg2(A),
                    Tid_1 = case (xa_air_v_op_tag(Br) =:= 'blk-ref') of
                        true -> maps:get(xa_air_v_op_arg1(Br), Blkidx, nil);
                        false -> nil
                    end,
                    xa_air_r2u_add_preds(
                        al_cdr(Ops),
                        B,
                        Blkidx,
                        case (Tid_1 =:= nil orelse Tid_1 =:= []) of
                            true -> Pm;
                            false -> al_put(Pm, Tid_1, al_cons(B, maps:get(Tid_1, Pm, nil)))
                        end
                    );
                    false -> xa_air_r2u_add_preds(al_cdr(Ops), B, Blkidx, Pm)
                end
            end
    end.

% -spec xa_air_r2u_preds(list(), integer(), integer(), any(), any()) -> any().
xa_air_r2u_preds(Blocks, B, Nb, Blkidx, Pm) ->
    case (B >= Nb) of
        true -> Pm;
        false ->
            Tm = xa_air_blk_term(al_at(Blocks, B)),
            xa_air_r2u_preds(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> Pm;
                    false -> xa_air_r2u_add_preds(xa_air_term_args(Tm), B, Blkidx, Pm)
                end
            )
    end.

%% Backward BFS from `wl` (latches) stopping at `hbid` to collect natural loop body `lset`.
% -spec xa_air_r2u_bfs(any(), integer(), any(), any(), integer(), any()) -> any().
xa_air_r2u_bfs(Wl, Hbid, PredsM, Idom, Nb, Lset) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Lset;
        false ->
            X = al_car(Wl),
            case ((X =:= Hbid) orelse maps:is_key(X, Lset)) of
                true -> xa_air_r2u_bfs(al_cdr(Wl), Hbid, PredsM, Idom, Nb, Lset);
                false -> case (not al_truthy(xa_air_r1_dom_p(Hbid, X, Idom, Nb))) of
                    true -> nil;
                    false -> xa_air_r2u_bfs(
                        xa_rev_prepend(maps:get(X, PredsM, nil), al_cdr(Wl)),
                        Hbid,
                        PredsM,
                        Idom,
                        Nb,
                        al_put(Lset, X, true)
                    )
                end
            end
    end.

%% Verify loop body `lset` blocks are clean (`nogc`, no handlers/regions/switches/inst-tgts), count insts & nested headers.
% local
% -spec xa_air_r2u_body_ok_insts(list(), integer(), integer(), any(), any()) -> any().
xa_air_r2u_body_ok_insts(Insts, I, N, ColdTrapP, Defset) ->
    case (I >= N) of
        true -> Defset;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            case ((Op =:= "l.alloc") orelse
                (Op =:= "l.alloc.clo") orelse
                (Op =:= "call.ind") orelse
                ((Op =:= "call.rt") andalso (not al_truthy(ColdTrapP))) orelse
                (Op =:= "h.case") orelse
                (Op =:= "h.arena.enter") orelse
                (Op =:= "h.arena.exit") orelse
                (Op =:= "h.catch.enter") orelse
                (Op =:= "h.catch.exit")) of
                true -> nil;
                false ->
                    xa_air_r2u_body_ok_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        ColdTrapP,
                        xa_air_opt_loop_dset(xa_air_inst_dsts(Ins), Defset)
                    )
            end
    end.

%% Include dominated non-loop `ret`/`trap`/`unreachable` leaf exit blocks (whose preds are all in `lset` and not header-exit `hexit`) in `lset`.
% -spec xa_air_r2u_add_exits(list(), integer(), integer(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r2u_add_exits(Blocks, B, Nb, Hbid, Hexit, PredsM, Idom, Lset) ->
    case (B >= Nb) of
        true -> Lset;
        false ->
            case (maps:is_key(B, Lset) orelse
                (B =:= Hexit) orelse
                (not al_truthy(xa_air_r1_dom_p(Hbid, B, Idom, Nb)))) of
                true -> xa_air_r2u_add_exits(Blocks, al_wrap((B + 1)), Nb, Hbid, Hexit, PredsM, Idom, Lset);
                false ->
                    Blk = al_at(Blocks, B),
                    Tm = xa_air_blk_term(Blk),
                    Top = case (Tm =:= nil orelse Tm =:= []) of
                        true -> "";
                        false -> al_str(xa_air_term_op(Tm))
                    end,
                    Ps = maps:get(B, PredsM, nil),
                    Ok = ((is_list(Ps) andalso Ps =/= []) andalso
                        (not al_truthy(xa_air_r2u_has_ext_p(Ps, Lset))) andalso
                        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) andalso
                        (al_len(xa_air_blk_insts(Blk)) =< 6) andalso
                        ((Top =:= "ret") orelse (Top =:= "trap") orelse (Top =:= "unreachable"))),
                    xa_air_r2u_add_exits(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Hbid,
                        Hexit,
                        PredsM,
                        Idom,
                        case al_truthy(Ok) of
                            true -> al_put(Lset, B, true);
                            false -> Lset
                        end
                    )
            end
    end.

% -spec xa_air_r2u_check_body(any(), integer(), any(), any(), any(), any(), integer(), integer(), any()) -> any().
xa_air_r2u_check_body(Bids, Hbid, Blocks, PredsM, Lset, InstTgts, Nins, Ninner, Defset) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> [Nins, Ninner, Defset];
        false ->
            B = al_car(Bids),
            Blk = al_at(Blocks, B),
            At = xa_air_blk_attrs(Blk),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            PsIn = case (B =:= Hbid) of
                true -> nil;
                false -> maps:get(B, PredsM, nil)
            end,
            ExtIn = xa_air_r2u_has_ext_p(PsIn, Lset),
            ColdTrapP = ((Top =:= "trap") orelse (Top =:= "unreachable")),
            case (al_truthy(ExtIn) orelse
                al_truthy(xa_air_v_has_attr_p(At, "handler")) orelse
                maps:is_key(al_str(xa_air_blk_name(Blk)), InstTgts) orelse
                (Top =:= "switch") orelse
                (Top =:= "tailcall.ind") orelse
                (Top =:= "tailcall.rt")) of
                true -> nil;
                false ->
                    Iv = xa_air_blk_insts(Blk),
                    Ni = al_len(Iv),
                    Ds1 = xa_air_r2u_body_ok_insts(Iv, 0, Ni, ColdTrapP, xa_air_opt_loop_dset(xa_air_blk_params(Blk), Defset)),
                    case (Ds1 =:= nil orelse Ds1 =:= []) of
                        true -> nil;
                        false ->
                            xa_air_r2u_check_body(
                                al_cdr(Bids),
                                Hbid,
                                Blocks,
                                PredsM,
                                Lset,
                                InstTgts,
                                al_wrap((Nins + Ni)),
                                case ((not (B =:= Hbid)) andalso al_truthy(xa_air_v_has_attr_p(At, "loop-header"))) of
                                    true -> al_wrap((Ninner + 1));
                                    false -> Ninner
                                end,
                                Ds1
                            )
                    end
            end
    end.

% local
xa_air_r2u_has_ext_p(Ps, Lset) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case (not maps:is_key(al_car(Ps), Lset)) of
            true -> true;
            false -> xa_air_r2u_has_ext_p(al_cdr(Ps), Lset)
        end
    end.

%% True when no block outside `lset` uses any SSA variable in `defset`.
% local
xa_air_r2u_no_esc_bargs(Ops, Defset) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false -> case ((xa_air_v_op_tag(al_car(Ops)) =:= var) andalso
            maps:is_key(xa_air_v_op_arg1(al_car(Ops)), Defset)) of
            true -> nil;
            false -> xa_air_r2u_no_esc_bargs(al_cdr(Ops), Defset)
        end
    end.

xa_air_r2u_no_esc_ops(Ops, Defset) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false ->
            A = al_car(Ops),
            Tg = xa_air_v_op_tag(A),
            case (Tg =:= var) of
                true -> case maps:is_key(xa_air_v_op_arg1(A), Defset) of
                    true -> nil;
                    false -> xa_air_r2u_no_esc_ops(al_cdr(Ops), Defset)
                end;
                false -> case (Tg =:= 'blk-ref') of
                    true -> case al_truthy(xa_air_r2u_no_esc_bargs(xa_air_v_op_arg2(A), Defset)) of
                        true -> xa_air_r2u_no_esc_ops(al_cdr(Ops), Defset);
                        false -> nil
                    end;
                    false -> case (Tg =:= 'sw-arm') of
                        true -> Br = xa_air_v_op_arg2(A),
                        case ((xa_air_v_op_tag(Br) =:= 'blk-ref') andalso
                            (not al_truthy(xa_air_r2u_no_esc_bargs(xa_air_v_op_arg2(Br), Defset)))) of
                            true -> nil;
                            false -> xa_air_r2u_no_esc_ops(al_cdr(Ops), Defset)
                        end;
                        false -> xa_air_r2u_no_esc_ops(al_cdr(Ops), Defset)
                    end
                end
            end
    end.

% local
% -spec xa_air_r2u_no_esc_insts(list(), integer(), integer(), any()) -> any().
xa_air_r2u_no_esc_insts(Insts, I, N, Defset) ->
    case (I >= N) of
        true -> true;
        false -> case (not al_truthy(xa_air_r2u_no_esc_ops(xa_air_inst_args(al_at(Insts, I)), Defset))) of
            true -> nil;
            false -> xa_air_r2u_no_esc_insts(Insts, al_wrap((I + 1)), N, Defset)
        end
    end.

% -spec xa_air_r2u_no_esc(list(), integer(), integer(), any(), any()) -> any().
xa_air_r2u_no_esc(Blocks, B, Nb, Lset, Defset) ->
    case (B >= Nb) of
        true -> true;
        false ->
            case maps:is_key(B, Lset) of
                true -> xa_air_r2u_no_esc(Blocks, al_wrap((B + 1)), Nb, Lset, Defset);
                false ->
                    Blk = al_at(Blocks, B),
                    Iv = xa_air_blk_insts(Blk),
                    Tm = xa_air_blk_term(Blk),
                    case (al_truthy(xa_air_r2u_no_esc_insts(Iv, 0, al_len(Iv), Defset)) andalso
                        ((Tm =:= nil orelse Tm =:= []) orelse
                            al_truthy(xa_air_r2u_no_esc_ops(xa_air_term_args(Tm), Defset)))) of
                        true -> xa_air_r2u_no_esc(Blocks, al_wrap((B + 1)), Nb, Lset, Defset);
                        false -> nil
                    end
            end
    end.

%% Resolve constant initial `i64` (raw) or tagged `val` (`* 8`) value for `opnd`, returning `(cons is-val val-bits)` or nil.
% local
xa_air_r2u_init_const(Opnd, IsVal, DefM, Vt) ->
    case ((not al_truthy(IsVal)) andalso
        (xa_air_v_op_tag(Opnd) =:= 'imm-i') andalso
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(Opnd))) andalso
        (xa_air_v_op_arg1(Opnd) >= -1000000000000) andalso
        (xa_air_v_op_arg1(Opnd) =< 1000000000000)) of
        true -> al_cons(nil, xa_air_v_op_arg1(Opnd));
        false -> case ((not al_truthy(IsVal)) andalso (xa_air_v_op_tag(Opnd) =:= var)) of
            true -> Ins = maps:get(xa_air_v_op_arg1(Opnd), DefM, nil),
            case ((not (Ins =:= nil orelse Ins =:= [])) andalso
                (al_str(xa_air_inst_op(Ins)) =:= "l.sar") andalso
                (xa_list_len(xa_air_inst_args(Ins)) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(Ins))) =:= 'imm-i') andalso
                (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Ins))) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Ins))))) andalso
                (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Ins))) >= -1000000000000) andalso
                (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Ins))) =< 1000000000000) andalso
                (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Ins))) =:= 3)) of
                true -> al_cons(nil, (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Ins))) bsr 3));
                false -> nil
            end;
            false -> case (al_truthy(IsVal) andalso (xa_air_v_op_tag(Opnd) =:= var)) of
                true -> Vn = xa_air_v_op_arg1(Opnd),
                Ins_1 = maps:get(Vn, DefM, nil),
                Fs = xa_air_v_val_facts(Vn, Vt),
                Rg = case al_truthy(xa_air_opt_tags_has_p(Fs, "fix")) of
                    true -> xa_air_opt_bw_range_fact(Fs);
                    false -> nil
                end,
                case ((not (Ins_1 =:= nil orelse Ins_1 =:= [])) andalso
                    (al_str(xa_air_inst_op(Ins_1)) =:= "h.const") andalso
                    al_pairp(xa_air_inst_args(Ins_1)) andalso
                    (xa_air_v_op_tag(al_car(xa_air_inst_args(Ins_1))) =:= 'imm-i') andalso
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_car(xa_air_inst_args(Ins_1))))) andalso
                    (xa_air_v_op_arg1(al_car(xa_air_inst_args(Ins_1))) >= -100000000000) andalso
                    (xa_air_v_op_arg1(al_car(xa_air_inst_args(Ins_1))) =< 100000000000)) of
                    true -> al_cons(true, (xa_air_v_op_arg1(al_car(xa_air_inst_args(Ins_1))) * 8));
                    false -> case ((not (Ins_1 =:= nil orelse Ins_1 =:= [])) andalso
                        (al_str(xa_air_inst_op(Ins_1)) =:= "l.fix.word") andalso
                        al_pairp(xa_air_inst_args(Ins_1)) andalso
                        (xa_air_v_op_tag(al_car(xa_air_inst_args(Ins_1))) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_car(xa_air_inst_args(Ins_1))))) andalso
                        (xa_air_v_op_arg1(al_car(xa_air_inst_args(Ins_1))) >= -1000000000000) andalso
                        (xa_air_v_op_arg1(al_car(xa_air_inst_args(Ins_1))) =< 1000000000000)) of
                        true -> al_cons(true, xa_air_v_op_arg1(al_car(xa_air_inst_args(Ins_1))));
                        false -> case ((not (Rg =:= nil orelse Rg =:= [])) andalso
                            (al_car(Rg) =:= al_cdr(Rg)) andalso
                            al_truthy(xa_air_s3_fixnum_p(al_car(Rg))) andalso
                            (al_car(Rg) >= -1000000000) andalso
                            (al_car(Rg) =< 1000000000)) of
                            true -> al_cons(range, (al_car(Rg) * 8));
                            false -> nil
                        end
                    end
                end;
                false -> nil
            end
        end
    end.

%% Match step `arg = iv-bits + K` (raw, wrapped in `l.fix.word`, or `(l.sar (l.add/l.sub (l.shl iv-bits 3) 8*K) 3)`).
% local
xa_air_r2u_step_of(Arg, IsVal, IvBits, DefM) ->
    case (not (xa_air_v_op_tag(Arg) =:= var)) of
        true -> nil;
        false ->
            V0 = xa_air_v_op_arg1(Arg),
            Ins0 = maps:get(V0, DefM, nil),
            V1 = case (al_truthy(IsVal) andalso
                (not (Ins0 =:= nil orelse Ins0 =:= [])) andalso
                (al_str(xa_air_inst_op(Ins0)) =:= "l.fix.word") andalso
                al_pairp(xa_air_inst_args(Ins0)) andalso
                (xa_air_v_op_tag(al_car(xa_air_inst_args(Ins0))) =:= var)) of
                true -> xa_air_v_op_arg1(al_car(xa_air_inst_args(Ins0)));
                false ->
                    case al_truthy(IsVal) of
                        true -> nil;
                        false -> V0
                    end
            end,
            Ins1 = case (V1 =:= nil orelse V1 =:= []) of
                true -> nil;
                false -> maps:get(V1, DefM, nil)
            end,
            case (Ins1 =:= nil orelse Ins1 =:= []) of
                true -> nil;
                false -> case ((al_str(xa_air_inst_op(Ins1)) =:= "l.add") orelse (al_str(xa_air_inst_op(Ins1)) =:= "l.sub")) of
                    true -> As = xa_air_inst_args(Ins1),
                    IsSub = (al_str(xa_air_inst_op(Ins1)) =:= "l.sub"),
                    case ((xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, As)) =:= IvBits) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As))))) of
                        true ->
                            K = xa_air_v_op_arg1(al_nth(1, As)),
                            case al_truthy(IsSub) of
                                true -> al_wrap((0 - K));
                                false -> K
                            end;
                        false -> nil
                    end;
                    false -> case ((not al_truthy(IsVal)) andalso
                        (al_str(xa_air_inst_op(Ins1)) =:= "l.sar") andalso
                        (xa_list_len(xa_air_inst_args(Ins1)) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(Ins1))) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Ins1))) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Ins1))) =:= 3)) of
                        true -> A0 = maps:get(xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Ins1))), DefM, nil),
                        Aop = case (A0 =:= nil orelse A0 =:= []) of
                            true -> "";
                            false -> al_str(xa_air_inst_op(A0))
                        end,
                        Aas = case (A0 =:= nil orelse A0 =:= []) of
                            true -> nil;
                            false -> xa_air_inst_args(A0)
                        end,
                        case (((Aop =:= "l.add") orelse (Aop =:= "l.sub")) andalso
                            (xa_list_len(Aas) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(0, Aas)) =:= var) andalso
                            (xa_air_v_op_tag(al_nth(1, Aas)) =:= 'imm-i') andalso
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Aas)))) andalso
                            ((xa_air_v_op_arg1(al_nth(1, Aas)) band 7) =:= 0)) of
                            true ->
                                Sh = maps:get(xa_air_v_op_arg1(al_nth(0, Aas)), DefM, nil),
                                Shas = case ((not (Sh =:= nil orelse Sh =:= [])) andalso (al_str(xa_air_inst_op(Sh)) =:= "l.shl")) of
                                    true -> xa_air_inst_args(Sh);
                                    false -> nil
                                end,
                                case ((xa_list_len(Shas) =:= 2) andalso
                                    (xa_air_v_op_tag(al_nth(0, Shas)) =:= var) andalso
                                    (xa_air_v_op_arg1(al_nth(0, Shas)) =:= IvBits) andalso
                                    (xa_air_v_op_tag(al_nth(1, Shas)) =:= 'imm-i') andalso
                                    (xa_air_v_op_arg1(al_nth(1, Shas)) =:= 3)) of
                                    true ->
                                        K_1 = (xa_air_v_op_arg1(al_nth(1, Aas)) bsr 3),
                                        case (Aop =:= "l.sub") of
                                            true -> al_wrap((0 - K_1));
                                            false -> K_1
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% Verify every back-edge to `hname` passes the exact same constant step `K != 0` at param `pos`.
% local
% -spec xa_air_r2u_all_steps(any(), integer(), any(), any(), any(), any()) -> any().
xa_air_r2u_all_steps(Eds, PreBid, IsVal, IvBits, DefM, Stp) ->
    case (Eds =:= nil orelse Eds =:= []) of
        true -> Stp;
        false ->
            Eb = al_car(al_car(Eds)),
            Ea = al_cdr(al_car(Eds)),
            case (Eb =:= PreBid) of
                true -> xa_air_r2u_all_steps(al_cdr(Eds), PreBid, IsVal, IvBits, DefM, Stp);
                false ->
                    K = xa_air_r2u_step_of(Ea, IsVal, IvBits, DefM),
                    case ((K =:= nil orelse K =:= []) orelse (K =:= 0)) of
                        true -> nil;
                        false -> case (Stp =:= nil orelse Stp =:= []) of
                            true -> xa_air_r2u_all_steps(al_cdr(Eds), PreBid, IsVal, IvBits, DefM, K);
                            false -> case (K =:= Stp) of
                                true -> xa_air_r2u_all_steps(al_cdr(Eds), PreBid, IsVal, IvBits, DefM, Stp);
                                false -> nil
                            end
                        end
                    end
            end
    end.

%% Evaluate exact trip count `T` (`2 <= T <= max-t`) by direct bounded simulation (100% immune to off-by-one/overflow).
% local
% -spec xa_air_r2u_sim_trip(integer(), integer(), any(), integer(), any(), integer(), integer()) -> integer().
xa_air_r2u_sim_trip(Cur, Step, Op, Lim, ExitOnTrue, K, MaxT) ->
    Cmp = case (Op =:= "l.ge") of
        true -> (Cur >= Lim);
        false -> case (Op =:= "l.gt") of
            true -> (Cur > Lim);
            false -> case (Op =:= "l.le") of
                true -> (Cur =< Lim);
                false -> case (Op =:= "l.lt") of
                    true -> (Cur < Lim);
                    false -> nil
                end
            end
        end
    end,
    Exits = case al_truthy(ExitOnTrue) of
        true -> Cmp;
        false -> (not al_truthy(Cmp))
    end,
    case al_truthy(Exits) of
        true -> case (K >= 1) of
            true -> K;
            false -> -1
        end;
        false -> case (K >= MaxT) of
            true -> -1;
            false -> case ((Cur < -1000000000000) orelse
                (Cur > 1000000000000) orelse
                (Step < -1000000000000) orelse
                (Step > 1000000000000)) of
                true -> -1;
                false -> xa_air_r2u_sim_trip((Cur + Step), Step, Op, Lim, ExitOnTrue, al_wrap((K + 1)), MaxT)
            end
        end
    end.

% -spec xa_air_r2u_part_preds(any(), integer(), any(), integer(), any(), any()) -> any().
xa_air_r2u_part_preds(Ps, Hbid, Idom, Nb, Exts, Lats) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(Exts, Lats);
        false ->
            P = al_car(Ps),
            case al_truthy(xa_air_r1_dom_p(Hbid, P, Idom, Nb)) of
                true -> xa_air_r2u_part_preds(al_cdr(Ps), Hbid, Idom, Nb, Exts, al_cons(P, Lats));
                false -> xa_air_r2u_part_preds(al_cdr(Ps), Hbid, Idom, Nb, al_cons(P, Exts), Lats)
            end
    end.

% -spec xa_air_r2u_match_iv(any(), any(), integer(), integer(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_r2u_match_iv(Fn, Blocks, Hbid, PreBid, Lbids, Lset, Defset, MaxT, DefM, Vt) ->
    Hblk = al_at(Blocks, Hbid),
    Hname = al_str(xa_air_blk_name(Hblk)),
    Htm = xa_air_blk_term(Hblk),
    Htas = case (Htm =:= nil orelse Htm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Htm)
    end,
    Blkidx = xa_air_fn_blkidx(Fn),
    case ((Htm =:= nil orelse Htm =:= []) orelse
        (not (al_str(xa_air_term_op(Htm)) =:= "br")) orelse
        (xa_list_len(Htas) < 3) orelse
        (not (xa_air_v_op_tag(al_nth(0, Htas)) =:= var)) orelse
        (not (xa_air_v_op_tag(al_nth(1, Htas)) =:= 'blk-ref')) orelse
        (not (xa_air_v_op_tag(al_nth(2, Htas)) =:= 'blk-ref'))) of
        true -> nil;
        false ->
            Tbid = maps:get(xa_air_v_op_arg1(al_nth(1, Htas)), Blkidx, nil),
            Fbid = maps:get(xa_air_v_op_arg1(al_nth(2, Htas)), Blkidx, nil),
            TIn = ((not (Tbid =:= nil orelse Tbid =:= [])) andalso maps:is_key(Tbid, Lset)),
            FIn = ((not (Fbid =:= nil orelse Fbid =:= [])) andalso maps:is_key(Fbid, Lset)),
            Cins = maps:get(xa_air_v_op_arg1(al_nth(0, Htas)), DefM, nil),
            Cop = case (Cins =:= nil orelse Cins =:= []) of
                true -> "";
                false -> al_str(xa_air_inst_op(Cins))
            end,
            Cas = case (Cins =:= nil orelse Cins =:= []) of
                true -> nil;
                false -> xa_air_inst_args(Cins)
            end,
            case ((TIn =:= FIn) orelse
                (not ((Cop =:= "l.ge") orelse (Cop =:= "l.gt") orelse (Cop =:= "l.le") orelse (Cop =:= "l.lt"))) orelse
                (not (xa_list_len(Cas) =:= 2)) orelse
                (not (xa_air_v_op_tag(al_nth(0, Cas)) =:= var)) orelse
                (not (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i')) orelse
                (not al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Cas)))))) of
                true -> nil;
                false ->
                    IvBits = xa_air_v_op_arg1(al_nth(0, Cas)),
                    Lim = xa_air_v_op_arg1(al_nth(1, Cas)),
                    ExitOnTrue = (not al_truthy(TIn)),
                    Hps = xa_air_blk_params(Hblk),
                    PosIv = xa_air_r2u_find_iv_param(Hps, 0, IvBits, xa_air_blk_insts(Hblk)),
                    case (PosIv =:= nil orelse PosIv =:= []) of
                        true -> nil;
                        false ->
                            Pos = al_car(PosIv),
                            IsVal = al_cdr(PosIv),
                            Eds = xa_air_uiv_in_edges(Blocks, 0, al_len(Blocks), Hname, Pos, nil),
                            POp = xa_air_r2u_edge_for(Eds, PreBid),
                            Ic = case (POp =:= nil orelse POp =:= []) of
                                true -> nil;
                                false -> xa_air_r2u_init_const(POp, IsVal, DefM, Vt)
                            end,
                            Stp = case (Ic =:= nil orelse Ic =:= []) of
                                true -> nil;
                                false -> xa_air_r2u_all_steps(Eds, PreBid, IsVal, IvBits, DefM, nil)
                            end,
                            Trip = case (Stp =:= nil orelse Stp =:= []) of
                                true -> -1;
                                false -> xa_air_r2u_sim_trip(al_cdr(Ic), Stp, Cop, Lim, ExitOnTrue, 0, MaxT)
                            end,
                            case (Trip < 1) of
                                true -> nil;
                                false ->
                                    xa_air_r2u_emit(
                                        Fn,
                                        Blocks,
                                        Hbid,
                                        PreBid,
                                        Lbids,
                                        Lset,
                                        Defset,
                                        Trip,
                                        Pos,
                                        Ic,
                                        Stp,
                                        IvBits,
                                        ExitOnTrue,
                                        case al_truthy(ExitOnTrue) of
                                            true -> Tbid;
                                            false -> Fbid
                                        end,
                                        Vt
                                    )
                            end
                    end
            end
    end.

% local
% -spec xa_air_r2u_edge_for(any(), integer()) -> any().
xa_air_r2u_edge_for(Eds, Bid) ->
    case (Eds =:= nil orelse Eds =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Eds)) =:= Bid) of
            true -> al_cdr(al_car(Eds));
            false -> xa_air_r2u_edge_for(al_cdr(Eds), Bid)
        end
    end.

% local
% -spec xa_air_r2u_find_iv_param(any(), integer(), any(), any()) -> any().
xa_air_r2u_find_iv_param(Ps, I, IvBits, Hinsts) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            Pt = al_str(xa_air_v_param_type(P)),
            case ((Pt =:= "i64") andalso (Pn =:= IvBits)) of
                true -> [I];
                false -> case ((Pt =:= "val") andalso (xa_air_uiv_find_vbits(Hinsts, 0, al_len(Hinsts), Pn) =:= IvBits)) of
                    true -> al_cons(I, true);
                    false -> xa_air_r2u_find_iv_param(al_cdr(Ps), al_wrap((I + 1)), IvBits, Hinsts)
                end
            end
    end.

% local
% -spec xa_air_r2u_scan_fn(any(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r2u_scan_fn(Fn, B, Nb, PredsM, Idom, InstTgts, DefM, Vt) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            R = xa_air_r2u_try_header(Fn, xa_air_fn_blocks(Fn), B, PredsM, Idom, InstTgts, DefM, Vt),
            case (R =:= nil orelse R =:= []) of
                true -> xa_air_r2u_scan_fn(Fn, al_wrap((B + 1)), Nb, PredsM, Idom, InstTgts, DefM, Vt);
                false -> R
            end
    end.

% -spec xa_air_r2u_rounds(any(), integer()) -> any().
xa_air_r2u_rounds(Fn, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            case (Nb < 3) of
                true -> Fn;
                false ->
                    Blkidx = xa_air_fn_blkidx(Fn),
                    Vt = xa_air_fn_valtbl(Fn),
                    Idom = al_nth(2, xa_air_opt_blks_pri(Blocks, Blkidx)),
                    PredsM = xa_air_r2u_preds(Blocks, 0, Nb, Blkidx, #{}),
                    InstTgts = xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}),
                    DefM = al_nth(0, xa_air_r1_scan_blks(Blocks, 0, Nb, #{}, #{}, #{}, #{})),
                    R = xa_air_r2u_scan_fn(Fn, 1, Nb, PredsM, Idom, InstTgts, DefM, Vt),
                    case (R =:= nil orelse R =:= []) of
                        true -> Fn;
                        false -> xa_air_r2u_rounds(R, al_wrap((Rem - 1)))
                    end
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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

