% [Alien pure view (erlang) | 202 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_opt_h_facts_disjoint_p/2, xa_air_opt_h_facts_is_nil_p/1, xa_air_opt_h_facts_non_nil_p/1, xa_air_opt_h_note_cond_src/4, xa_air_opt_h_lowtag_test/2, xa_air_opt_h_facts_inst_class/4, xa_air_opt_h_facts_test_spec/4, xa_air_opt_h_facts_test_truth/3, xa_air_opt_h_facts_test_source/5, xa_air_opt_dce_rpo_loop_u/5, xa_air_opt_dce_rpo_loop/4, xa_air_opt_dce_with_rpo/3, xa_air_opt_dce_after_prune/2, xa_air_opt_dce_core/2, xa_air_opt_dce_fn/1, xa_air_opt_l_fmm_pred/1, xa_air_opt_l_fmm_def/3, xa_air_opt_l_fmm_diff/4, xa_air_opt_l_fmm_sel/5, xa_air_opt_l_fmm_put/5, xa_air_opt_l_fmm_path/2, xa_air_opt_l_fmm_at/2, xa_air_opt_l_fmm_set/3, xa_air_opt_l_fmm_arm/3, xa_air_opt_l_fmm_shape/5, xa_air_opt_l_fmm_dest/4, xa_air_opt_l_fmm_flow_args/4, xa_air_opt_l_fmm_flow_refs/5, xa_air_opt_l_fmm_flows/6, xa_air_opt_l_fmm_carried_p/7, xa_air_opt_l_fmm_reach/5, xa_air_opt_l_fmm_def_inst/3, xa_air_opt_l_fmm_base/4, xa_air_opt_l_fmm_imm/1, xa_air_opt_l_fmm_lin/5, xa_air_opt_l_fmm_lin_m/6, xa_air_opt_l_fmm_lin_memo/6, xa_air_opt_l_fmm_lin_name/6, xa_air_opt_l_fmm_lin_bin/7, xa_air_opt_l_fmm_lin_ok/1, xa_air_opt_l_fmm_lin_arith/3, xa_air_opt_l_fmm_lin_sum/3, xa_air_opt_l_fmm_lin_param/6, xa_air_opt_l_fmm_lin_in/9, xa_air_opt_l_fmm_lin_join/6, xa_air_opt_l_fmm_param_pos/3, xa_air_opt_l_fmm_edge_args/4, xa_air_opt_l_fmm_iv_step/5, xa_air_opt_l_fmm_all_in/6, xa_air_opt_l_fmm_steps/7, xa_air_opt_l_fmm_addr/4, xa_air_opt_l_fmm_blk_stores/7, xa_air_opt_l_fmm_mem_scan/7, xa_air_opt_l_fmm_loads/7, xa_air_opt_l_fmm_var_names/2, xa_air_opt_l_fmm_lag_p/5, xa_air_opt_l_fmm_any_lag_p/6, xa_air_opt_l_fmm_mem_carried_p/6, xa_air_opt_l_fmm_match/4, xa_air_opt_l_fmm_rewrite/3, xa_air_opt_l_fmm_fresh/3, xa_air_opt_l_fmm_scan/8, xa_air_opt_l_fminmax_fn/1, xa_air_opt_l_dp_count_ops/3, xa_air_opt_l_dp_count_insts/5, xa_air_opt_l_dp_pred_counts_noh/5, xa_air_opt_l_dp_pred_counts/5, xa_air_opt_l_dp_after_p/4, xa_air_opt_l_dp_plain_i64_p/2, xa_air_opt_l_dp_eq_pair/4, xa_air_opt_l_dp_noncall_nogc_p/2, xa_air_opt_l_dp_nogc_call_p/2, xa_air_opt_l_dp_ptr_key/1, xa_air_opt_l_dp_add_key/1, xa_air_opt_l_dp_subst_inst/3, xa_air_opt_l_dp_subst_term/3, xa_air_opt_l_dp_add_meta/5, xa_air_opt_l_dp_u32_op_p/3, xa_air_opt_l_dp_i64_op_p/2, xa_air_opt_l_dp_op_srng/2, xa_air_opt_l_dp_srng_tighten/4, xa_air_opt_l_dp_srng_inst/5, xa_air_opt_l_dp_eval_srng_cmp/4, xa_air_opt_l_dp_neg_cmp/1, xa_air_opt_l_dp_srng_edge/4, xa_air_opt_l_dp_loop_entry_p/4, xa_air_opt_l_dp_insts/11, xa_air_opt_l_dp_subst_bref/3, xa_air_opt_l_dp_push_edge/5, xa_air_opt_l_dp_term/6, xa_air_opt_l_dp_rpo/9, xa_air_opt_l_dom_prop_core_rel/2, xa_air_opt_l_dom_prop_core/1, xa_air_opt_l_dom_prop_fn/1, xa_air_opt_tag0_i64_p/2, xa_air_opt_low20/1, xa_air_opt_or_disjoint_p/3, xa_air_ipa_fix_term_site_p/3, xa_air_ipa_fix_rw_term/7, xa_air_opt_h_fuse_mutual_tc_fns/2, xa_air_opt_lv_f64_search_fn/1, xa_air_opt_loop_vec_phase_all/4, xa_air_opt_l_inline_ro_loop_fns/1, xa_air_opt_l_fwd_id_names/3, xa_air_opt_l_fwd_id_cand/1, xa_air_opt_l_cbr_candidate/1, xa_air_opt_l_cbr_single_uses_p/2, xa_air_opt_licm_dconst_p/1, xa_air_opt_licm_want_p/3, xa_air_opt_licm_small_hot_p/5, xa_air_opt_licm_alias_map/5, xa_air_opt_licm_trim_opt/7, xa_air_opt_l_match_sar3_add_ext/4, xa_air_opt_sf_param_pos/3, xa_air_opt_l_shl_factor_core_ex/2, xa_air_opt_l_shl_factor_core/1, xa_air_opt_l_o2_post_pre/1, xa_air_opt_l_shl_factor_fn/1, xa_air_opt_l_lut_pick_groups/5, xa_air_opt_l_lut_all_bids/2, xa_air_opt_l_lut_emit_conds/5, xa_air_opt_gvn_lb1_next/3, xa_air_opt_gvn_branch_ex/4, xa_air_opt_gvn_branch_lb1/4, xa_air_ipa_fresh_cls/2, xa_air_opt_h_refine_prefix_ok_p/4]).

%% Checks if any fact on a value is provably disjoint from a queried kind to fold h.is to false.
xa_air_opt_h_facts_disjoint_p(Flist, Kind) ->
    case (Flist =:= nil orelse Flist =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_opt_h_fact_disjoint_p(al_car(Flist), Kind)) of
            true -> true;
            false -> xa_air_opt_h_facts_disjoint_p(al_cdr(Flist), Kind)
        end
    end.

%% Checks whether a fact list proves tag 7 (nil), allowing h.null? to fold to true.
xa_air_opt_h_facts_is_nil_p(Flist) ->
    (xa_air_opt_h_facts_known_tag(Flist) =:= 7).

%% Checks whether a fact list proves a concrete non-7 tag or internal non-nil fact, allowing h.null? to fold to false.
xa_air_opt_h_facts_non_nil_p(Flist) ->
    case xa_air_opt_list_has_eq_p(Flist, "non-nil") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                Tg = xa_air_opt_h_facts_known_tag(Flist),
                ((Tg >= 0) andalso (not (Tg =:= 7)))
            end
    end.

%% Records the branch-condition descriptors the AIR-H fact pass reads from `cond-m`, keyed by each result's SSA name:
%% `h.eq` as `('eq a b)` (its true edge shares the operands' facts), and the raw low-tag chain of the `case` type
%% dispatch, `(l.val.bits x)` as `('bits x-op)` and `(l.and bits 7)` as `('lowtag x-op)`, so a test of that tag folds.
xa_air_opt_h_note_cond_src(CondM, Opstr, D0, Args) ->
    case (not (is_list(D0) andalso (is_list(Args) andalso Args =/= []))) of
        true -> CondM;
        false ->
            N = al_len(Opstr),
            case ((N =:= 4) andalso
                (Opstr =:= "h.eq") andalso
                al_pairp(al_cdr(Args)) andalso
                ((xa_air_v_op_tag(al_nth(0, Args)) =:= var) orelse (xa_air_v_op_tag(al_nth(1, Args)) =:= var))) of
                true -> al_put(CondM, D0, [eq, al_nth(0, Args), al_nth(1, Args)]);
                false -> case ((N =:= 10) andalso (Opstr =:= "l.val.bits") andalso al_null(al_cdr(Args))) of
                    true -> al_put(CondM, D0, [bits, al_car(Args)]);
                    false -> case ((N =:= 5) andalso (Opstr =:= "l.and")) of
                        true -> Vk = xa_air_opt_l_kgf_var_imm(Args),
                        Src = case ((is_list(Vk) andalso Vk =/= []) andalso (al_cdr(Vk) =:= 7)) of
                            true -> maps:get(al_car(Vk), CondM, nil);
                            false -> nil
                        end,
                        case ((is_list(Src) andalso Src =/= []) andalso (al_car(Src) =:= bits)) of
                            true -> al_put(CondM, D0, [lowtag, al_nth(1, Src)]);
                            false -> CondM
                        end;
                        false -> CondM
                    end
                end
            end
    end.

%% `(x-op . k)` for an `l.eq` / `l.ne` comparing the low tag recorded for `x-op` with the constant `k`, else nil.
xa_air_opt_h_lowtag_test(CondM, Args) ->
    Vk = xa_air_opt_l_kgf_var_imm(Args),
    Src = case (is_list(Vk) andalso Vk =/= []) of
        true -> maps:get(al_car(Vk), CondM, nil);
        false -> nil
    end,
    case ((is_list(Src) andalso Src =/= []) andalso (al_car(Src) =:= lowtag)) of
        true -> al_cons(al_nth(1, Src), al_cdr(Vk));
        false -> nil
    end.

%% Classifies the tests the AIR-H fact pass can decide, only when their operand spines support the specialized
%% paths: `h.check`, `h.is`, `h.null?`, and a raw low-tag `l.eq` / `l.ne` (xa-air-opt-h-lowtag-test).
xa_air_opt_h_facts_inst_class(Opstr, Dsts, Args, CondM) ->
    case (not ((is_list(Dsts) andalso Dsts =/= []) andalso (is_list(Args) andalso Args =/= []))) of
        true -> nil;
        false -> case ((Opstr =:= "h.check") andalso al_pairp(al_cdr(Args))) of
            true -> check;
            false -> case ((Opstr =:= "h.is") andalso al_pairp(al_cdr(Args))) of
                true -> is;
                false -> case (Opstr =:= "h.null?") of
                    true -> null;
                    false -> case (((Opstr =:= "l.eq") orelse (Opstr =:= "l.ne")) andalso
                        al_pairp(xa_air_opt_h_lowtag_test(CondM, Args))) of
                        true -> lowtag;
                        false -> nil
                    end
                end
            end
        end
    end.

%% `(x-op . kind)` of a classified test: the tested operand with the queried kind (`h.is`), nil (`h.null?`), or for a
%% raw low-tag test the pair `(k . eq-p)` of the constant compared against and whether the test is an `l.eq`.
xa_air_opt_h_facts_test_spec(Class, Opstr, Args, CondM) ->
    case (Class =:= is) of
        true -> al_cons(al_nth(1, Args), xa_air_v_op_arg1(al_nth(0, Args)));
        false -> case (Class =:= lowtag) of
            true -> Lt = xa_air_opt_h_lowtag_test(CondM, Args),
            [al_car(Lt) | al_cons(al_cdr(Lt), (Opstr =:= "l.eq"))];
            false -> [al_nth(0, Args)]
        end
    end.

%% Returns a predicate's proven boolean result, or 'unknown when the facts cannot fold it. A raw low-tag test folds
%% either way once the facts name the operand's tag (xa-air-opt-h-facts-known-tag), as a decided `h.is` does.
xa_air_opt_h_facts_test_truth(Class, Xf, Kind) ->
    case (Class =:= is) of
        true -> case al_truthy(xa_air_opt_h_facts_satisfy_p(Xf, Kind)) of
            true -> true;
            false -> case al_truthy(xa_air_opt_h_facts_disjoint_p(Xf, Kind)) of
                true -> nil;
                false -> unknown
            end
        end;
        false -> case (Class =:= lowtag) of
            true -> Tg = xa_air_opt_h_facts_known_tag(Xf),
            case (Tg < 0) of
                true -> unknown;
                false -> case al_truthy(al_cdr(Kind)) of
                    true -> (Tg =:= al_car(Kind));
                    false -> (not (Tg =:= al_car(Kind)))
                end
            end;
            false -> case al_truthy(xa_air_opt_h_facts_is_nil_p(Xf)) of
                true -> true;
                false -> case al_truthy(xa_air_opt_h_facts_non_nil_p(Xf)) of
                    true -> nil;
                    false -> unknown
                end
            end
        end
    end.

%% Records the variable tested by an unfolded `h.is` or `h.null?` so its outgoing edges can learn different facts; an
%% unfolded raw low-tag test records nothing.
xa_air_opt_h_facts_test_source(Class, CondM, D0, XOp, Kind) ->
    case (not (xa_air_v_op_tag(XOp) =:= var)) of
        true -> CondM;
        false -> case (Class =:= is) of
            true -> al_put(CondM, D0, [is, Kind, xa_air_v_op_arg1(XOp)]);
            false -> case (Class =:= null) of
                true -> al_put(CondM, D0, [null, xa_air_v_op_arg1(XOp)]);
                false -> CondM
            end
        end
    end.

%% Single-pass reverse-RPO use-count DCE (max 2 passes if loop-carried; reuses updated uses-m)
xa_air_opt_dce_rpo_loop_u(Blocks, RevRpo, UsesM, RemIters, AnyChanged) ->
    case (RemIters =< 0) of
        true -> al_cons(Blocks, AnyChanged);
        false ->
            Nb = al_len(Blocks),
            Res = xa_air_opt_dce_rev_rpo_blks(RevRpo, Blocks, UsesM, #{}, nil),
            BlksM = al_nth(0, Res),
            Uses1 = al_nth(1, Res),
            Chg = al_nth(2, Res),
            case (Chg =:= nil orelse Chg =:= []) of
                true -> al_cons(Blocks, AnyChanged);
                false ->
                    Nblocks = xa_air_opt_h_merge_blks(Blocks, 0, Nb, BlksM, nil),
                    case ((Nb =< 1) orelse (RemIters =< 1)) of
                        true -> al_cons(Nblocks, true);
                        false -> xa_air_opt_dce_rpo_loop_u(Nblocks, RevRpo, Uses1, al_wrap((RemIters - 1)), true)
                    end
            end
    end.

%% Counts initial uses and runs the bounded reverse-RPO DCE fixpoint loop.
xa_air_opt_dce_rpo_loop(Blocks, RevRpo, RemIters, AnyChanged) ->
    case (RemIters =< 0) of
        true -> al_cons(Blocks, AnyChanged);
        false ->
            UsesM = xa_air_opt_count_uses_blks(Blocks, 0, al_len(Blocks), #{}),
            xa_air_opt_dce_rpo_loop_u(Blocks, RevRpo, UsesM, RemIters, AnyChanged)
    end.

%% Runs single-pass reverse-RPO effect-safe DCE, using `!map` `xa-air-opt-dce-live-blks` only when all blocks are
%% reachable with neither handler blocks nor `h.case` instructions (preserving exact use-count semantics on exceptional CFGs).
xa_air_opt_dce_with_rpo(Blocks, Blkidx, RpoOpt) ->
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
            RevRpo = case (Nb =:= 1) of
                true -> Rpo;
                false -> lists:reverse(Rpo)
            end,
            case ((xa_list_len(Rpo) =:= Nb) andalso
                (not al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb))) andalso
                (not al_truthy(xa_air_opt_rpo_has_hcase_p(Rpo, Blocks)))) of
                true -> xa_air_opt_dce_live_blks(RevRpo, Blocks);
                false ->
                    Dr = xa_air_opt_dce_rpo_loop(Blocks, RevRpo, 1, nil),
                    case al_null(al_cdr(Dr)) of
                        true -> [Blocks];
                        false -> al_cons(al_car(Dr), true)
                    end
            end
    end.

%% Mark operands of a retained instruction or terminator in the reverse-SSA sweep. The set is local to this sweep.
% local
% !unique: Live: !map, -> !map
% -spec xa_air_opt_dce_live_ops(any(), map()) -> map().
xa_air_opt_dce_live_ops(Wl, Live) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Live;
        false ->
            Op = al_car(Wl),
            Rem = al_cdr(Wl),
            case (not (is_list(Op) andalso Op =/= [])) of
                true -> xa_air_opt_dce_live_ops(Rem, Live);
                false ->
                    Tag = al_car(Op),
                    case (Tag =:= var) of
                        true -> xa_air_opt_dce_live_ops(Rem, al_put(Live, al_car(al_cdr(Op)), 1));
                        false -> case (Tag =:= 'blk-ref') of
                            true -> Args = al_nth(2, Op),
                            xa_air_opt_dce_live_ops(
                                case (Rem =:= nil orelse Rem =:= []) of
                                    true -> Args;
                                    false -> xa_rev_prepend(Args, Rem)
                                end,
                                Live
                            );
                            false -> case (Tag =:= 'sw-arm') of
                                true -> Bref = al_nth(2, Op),
                                case ((is_list(Bref) andalso Bref =/= []) andalso (al_car(Bref) =:= 'blk-ref')) of
                                    true ->
                                        Args_1 = al_nth(2, Bref),
                                        xa_air_opt_dce_live_ops(
                                            case (Rem =:= nil orelse Rem =:= []) of
                                                true -> Args_1;
                                                false -> xa_rev_prepend(Args_1, Rem)
                                            end,
                                            Live
                                        );
                                    false -> xa_air_opt_dce_live_ops(Rem, Live)
                                end;
                                false -> xa_air_opt_dce_live_ops(Rem, Live)
                            end
                        end
                    end
            end
    end.

%% Sweep one block backwards, retaining a unique mark set across both instructions and block boundaries.
%% In reverse RPO of reachable SSA, all uses of a result have already been seen at its def, including edge arguments.
% local
% !unique: Live: !map
% -spec xa_air_opt_dce_live_sweep(any(), any(), map(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_dce_live_sweep(Blocks, Todo, Live, Edits, B, Insts, I, Acc, Changed, DstTail) ->
    case (I >= 0) of
        true ->
            Ins = al_at(Insts, I),
            First = (DstTail =:= start),
            Dsts = case al_truthy(First) of
                true -> xa_air_inst_dsts(Ins);
                false -> DstTail
            end,
            Unused = ((is_list(Dsts) andalso Dsts =/= []) andalso (not maps:is_key(al_car(al_car(Dsts)), Live))),
            case (al_truthy(Unused) andalso al_pairp(al_cdr(Dsts))) of
                true -> xa_air_opt_dce_live_sweep(Blocks, Todo, Live, Edits, B, Insts, I, Acc, Changed, al_cdr(Dsts));
                false -> case (al_truthy(Unused) andalso al_truthy(xa_air_opt_dce_dead_effects_p(Ins, First))) of
                    true -> xa_air_opt_dce_live_sweep(
                        Blocks,
                        Todo,
                        Live,
                        Edits,
                        B,
                        Insts,
                        al_wrap((I - 1)),
                        case al_truthy(Changed) of
                            true -> Acc;
                            false -> xa_air_opt_dce_copy_suffix(Insts, al_wrap((I + 1)), al_wrap((al_len(Insts) - 1)), nil)
                        end,
                        true,
                        start
                    );
                    false -> xa_air_opt_dce_live_sweep(
                        Blocks,
                        Todo,
                        xa_air_opt_dce_live_ops(xa_air_inst_args(Ins), Live),
                        Edits,
                        B,
                        Insts,
                        al_wrap((I - 1)),
                        case al_truthy(Changed) of
                            true -> al_cons(Ins, Acc);
                            false -> nil
                        end,
                        Changed,
                        start
                    )
                end
            end;
        false ->
            NextEdits = case al_truthy(Changed) of
                true ->
                    Blk = al_at(Blocks, B),
                    al_put(Edits, B, xa_air_mk_blk(
    xa_air_blk_id(Blk),
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    xa_air_list_to_vec(Acc),
    xa_air_blk_term(Blk),
    xa_air_blk_attrs(Blk)
));
                false -> Edits
            end,
            case (Todo =:= nil orelse Todo =:= []) of
                true ->
                    case (al_len(NextEdits) =:= 0) of
                        true -> [Blocks];
                        false -> al_cons(xa_air_opt_h_merge_blks(Blocks, 0, al_len(Blocks), NextEdits, nil), true)
                    end;
                false ->
                    NextB = al_car(Todo),
                    Blk_1 = al_at(Blocks, NextB),
                    NextInsts = xa_air_blk_insts(Blk_1),
                    Term = xa_air_blk_term(Blk_1),
                    xa_air_opt_dce_live_sweep(
                        Blocks,
                        al_cdr(Todo),
                        case (Term =:= nil orelse Term =:= []) of
                            true -> Live;
                            false -> xa_air_opt_dce_live_ops(xa_air_term_args(Term), Live)
                        end,
                        NextEdits,
                        NextB,
                        NextInsts,
                        al_wrap((al_len(NextInsts) - 1)),
                        nil,
                        nil,
                        start
                    )
            end
    end.

%% Start the reverse SSA sweep with no open block and a private mark set.
% local
xa_air_opt_dce_live_blks(RevRpo, Blocks) ->
    xa_air_opt_dce_live_sweep(Blocks, RevRpo, #{}, #{}, -1, nil, -1, nil, nil, start).

%% DCE after unreachable pruning. Keep use-count semantics on exceptional CFGs, or if no full RPO is available.
xa_air_opt_dce_after_prune(Pr, Exceptional) ->
    Blocks = al_nth(0, Pr),
    Nb = al_len(Blocks),
    Rpo = al_nth(3, Pr),
    case ((not al_truthy(Exceptional)) andalso (Nb =:= 1)) of
        true -> xa_air_opt_dce_live_blks([0], Blocks);
        false -> case ((not al_truthy(Exceptional)) andalso
            (is_list(Rpo) andalso Rpo =/= []) andalso
            (xa_list_len(Rpo) =:= Nb)) of
            true -> xa_air_opt_dce_live_blks(lists:reverse(Rpo), Blocks);
            false -> xa_air_opt_dce_with_rpo(Blocks, al_nth(1, Pr), Rpo)
        end
    end.

%% Runs reverse-RPO effect-safe DCE without a cached RPO, returning `(blocks . changed-p)`.
xa_air_opt_dce_core(Blocks, Blkidx) ->
    xa_air_opt_dce_with_rpo(Blocks, Blkidx, nil).

%% Standalone reverse-RPO effect-safe DCE pass on an AIR function, rebuilding metadata if modified.
xa_air_opt_dce_fn(Fn) ->
    Dr = xa_air_opt_dce_core(xa_air_fn_blocks(Fn), xa_air_fn_blkidx(Fn)),
    case al_null(al_cdr(Dr)) of
        true -> Fn;
        false -> xa_air_opt_rebuild_fn(Fn, al_car(Dr))
    end.

%% Canonical ordered strict predicate of an `l.fcmp` operand list, "olt" or "ogt" (aliases included), else nil.
xa_air_opt_l_fmm_pred(Args) ->
    P = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
        true -> al_str(xa_air_v_op_arg1(al_car(Args)));
        false -> ""
    end,
    case ((P =:= "olt") orelse (P =:= "lt") orelse (P =:= "<")) of
        true -> "olt";
        false -> case ((P =:= "ogt") orelse (P =:= "gt") orelse (P =:= ">")) of
            true -> "ogt";
            false -> nil
        end
    end.

%% The `l.fcmp` instruction of `insts` that defines `c` (scanning back from index `i`), or nil.
% -spec xa_air_opt_l_fmm_def(any(), integer(), any()) -> any().
xa_air_opt_l_fmm_def(Insts, I, C) ->
    case (I < 0) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso (al_str(al_car(al_car(Ds))) =:= al_str(C))) of
                true ->
                    case (al_str(xa_air_inst_op(Ins)) =:= "l.fcmp") of
                        true -> Ins;
                        false -> nil
                    end;
                false -> xa_air_opt_l_fmm_def(Insts, al_wrap((I - 1)), C)
            end
    end.

%% Index of the only position where operand lists `xs` and `ys` (equal length) differ, else -1.
% -spec xa_air_opt_l_fmm_diff(any(), any(), integer(), integer()) -> integer().
xa_air_opt_l_fmm_diff(Xs, Ys, I, K) ->
    case ((Xs =:= nil orelse Xs =:= []) andalso (Ys =:= nil orelse Ys =:= [])) of
        true -> K;
        false -> case ((Xs =:= nil orelse Xs =:= []) orelse (Ys =:= nil orelse Ys =:= [])) of
            true -> -1;
            false -> case (al_car(Xs) =:= al_car(Ys)) of
                true -> xa_air_opt_l_fmm_diff(al_cdr(Xs), al_cdr(Ys), al_wrap((I + 1)), K);
                false -> case (K >= 0) of
                    true -> -1;
                    false -> xa_air_opt_l_fmm_diff(al_cdr(Xs), al_cdr(Ys), al_wrap((I + 1)), I)
                end
            end
        end
    end.

%% `(op p q)` computing what a `br` on `l.fcmp pred x y` passes (`tv` when true, `fv` when false), or nil.
xa_air_opt_l_fmm_sel(Pred, X, Y, Tv, Fv) ->
    case ((Tv =:= X) andalso (Fv =:= Y)) of
        true -> [
            case (Pred =:= "olt") of
                true -> "l.fmin";
                false -> "l.fmax"
            end,
            X,
            Y
        ];
        false -> case ((Tv =:= Y) andalso (Fv =:= X)) of
            true -> [
                case (Pred =:= "olt") of
                    true -> "l.fmax";
                    false -> "l.fmin"
                end,
                Y,
                X
            ];
            false -> nil
        end
    end.

%% Copy of operand list `xs` with position `k` replaced by `op`.
% -spec xa_air_opt_l_fmm_put(any(), integer(), any(), integer(), any()) -> any().
xa_air_opt_l_fmm_put(Xs, K, Op, I, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_l_fmm_put(
                al_cdr(Xs),
                K,
                Op,
                al_wrap((I + 1)),
                al_cons(case (I =:= K) of
                    true -> Op;
                    false -> al_car(Xs)
                end, Acc)
            )
    end.

%% `(args k1 k2)` locating the one differing operand of two operand lists: top-level position k1 (k2 = -1), or
%% position k2 inside the `blk-ref` both lists hold at k1 (same target). Nil unless exactly one operand differs.
xa_air_opt_l_fmm_path(Xs, Ys) ->
    K1 = xa_air_opt_l_fmm_diff(Xs, Ys, 0, -1),
    case (K1 < 0) of
        true -> nil;
        false ->
            A = al_nth(K1, Xs),
            B = al_nth(K1, Ys),
            case ((xa_air_v_op_tag(A) =:= 'blk-ref') andalso
                (xa_air_v_op_tag(B) =:= 'blk-ref') andalso
                (xa_air_v_op_arg1(A) =:= xa_air_v_op_arg1(B))) of
                true ->
                    K2 = xa_air_opt_l_fmm_diff(xa_air_v_op_arg2(A), xa_air_v_op_arg2(B), 0, -1),
                    case (K2 < 0) of
                        true -> nil;
                        false -> [Xs, K1, K2]
                    end;
                false -> [Xs, K1, -1]
            end
    end.

%% The operand at path `p` (xa-air-opt-l-fmm-path) of operand list `xs`.
xa_air_opt_l_fmm_at(Xs, P) ->
    case (al_nth(2, P) < 0) of
        true -> al_nth(al_nth(1, P), Xs);
        false -> al_nth(al_nth(2, P), xa_air_v_op_arg2(al_nth(al_nth(1, P), Xs)))
    end.

%% Operand list `xs` with the operand at path `p` replaced by `op`.
xa_air_opt_l_fmm_set(Xs, P, Op) ->
    K1 = al_nth(1, P),
    K2 = al_nth(2, P),
    case (K2 < 0) of
        true -> xa_air_opt_l_fmm_put(Xs, K1, Op, 0, nil);
        false ->
            R = al_nth(K1, Xs),
            xa_air_opt_l_fmm_put(
                Xs,
                K1,
                ['blk-ref', xa_air_v_op_arg1(R), xa_air_opt_l_fmm_put(xa_air_v_op_arg2(R), K2, Op, 0, nil)],
                0,
                nil
            )
    end.

%% The empty, parameterless and attribute-free block the argument-free target `r` names, or nil.
xa_air_opt_l_fmm_arm(R, Blocks, Blkidx) ->
    Bi = case al_null(xa_air_v_op_arg2(R)) of
        true -> maps:get(xa_air_v_op_arg1(R), Blkidx, nil);
        false -> nil
    end,
    case (Bi =:= nil orelse Bi =:= []) of
        true -> nil;
        false ->
            B = al_at(Blocks, Bi),
            case (al_null(xa_air_blk_params(B)) andalso
                (al_len(xa_air_blk_insts(B)) =:= 0) andalso
                al_null(xa_air_blk_attrs(B)) andalso
                (not al_null(xa_air_blk_term(B)))) of
                true -> B;
                false -> nil
            end
    end.

%% `(term-op attrs src t-args f-args path)` of the select a `br` with targets `r1` / `r2` performs (see the section
%% comment), or nil: one block J reached with different arguments, or two empty arms with matching terminators.
xa_air_opt_l_fmm_shape(R1, R2, Term, Blocks, Blkidx) ->
    case (xa_air_v_op_arg1(R1) =:= xa_air_v_op_arg1(R2)) of
        true ->
            P = xa_air_opt_l_fmm_path([R1], [R2]),
            case (P =:= nil orelse P =:= []) of
                true -> nil;
                false -> ["jump", nil, xa_air_term_src(Term), [R1], [R2], P]
            end;
        false ->
            B1 = xa_air_opt_l_fmm_arm(R1, Blocks, Blkidx),
            B2 = case (B1 =:= nil orelse B1 =:= []) of
                true -> nil;
                false -> xa_air_opt_l_fmm_arm(R2, Blocks, Blkidx)
            end,
            T1 = case (B2 =:= nil orelse B2 =:= []) of
                true -> nil;
                false -> xa_air_blk_term(B1)
            end,
            T2 = case (B2 =:= nil orelse B2 =:= []) of
                true -> nil;
                false -> xa_air_blk_term(B2)
            end,
            Op = case (B2 =:= nil orelse B2 =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(T1))
            end,
            case ((not (B2 =:= nil orelse B2 =:= [])) andalso
                (Op =:= al_str(xa_air_term_op(T2))) andalso
                ((Op =:= "ret") orelse (Op =:= "jump") orelse (Op =:= "tailcall") orelse (Op =:= "tailcall.u")) andalso
                (xa_air_term_attrs(T1) =:= xa_air_term_attrs(T2))) of
                true ->
                    P_1 = xa_air_opt_l_fmm_path(xa_air_term_args(T1), xa_air_term_args(T2)),
                    case (P_1 =:= nil orelse P_1 =:= []) of
                        true -> nil;
                        false -> [Op, xa_air_term_attrs(T1), xa_air_term_src(T1), xa_air_term_args(T1), xa_air_term_args(T2), P_1]
                    end;
                false -> nil
            end
    end.

%% Name of the block parameter receiving the selected value at path `p` of operand list `xs` (the parameter of the
%% `blk-ref` target at the inner position), or nil when the value leaves through a `ret` / `tailcall` operand.
xa_air_opt_l_fmm_dest(Xs, P, Blocks, Blkidx) ->
    case (al_nth(2, P) < 0) of
        true -> nil;
        false ->
            Bi = maps:get(xa_air_v_op_arg1(al_nth(al_nth(1, P), Xs)), Blkidx, nil),
            case (Bi =:= nil orelse Bi =:= []) of
                true -> nil;
                false -> xa_air_v_param_name(al_nth(al_nth(2, P), xa_air_blk_params(al_at(Blocks, Bi))))
            end
    end.

%% Pushes onto `acc` the names of the parameters of `tparams` that edge arguments `as` pass `(var n)` to.
xa_air_opt_l_fmm_flow_args(As, Tparams, N, Acc) ->
    case ((not (is_list(As) andalso As =/= [])) orelse (not (is_list(Tparams) andalso Tparams =/= []))) of
        true -> Acc;
        false ->
            xa_air_opt_l_fmm_flow_args(
                al_cdr(As),
                al_cdr(Tparams),
                N,
                case ((xa_air_v_op_tag(al_car(As)) =:= var) andalso (xa_air_v_op_arg1(al_car(As)) =:= N)) of
                    true -> al_cons(xa_air_v_param_name(al_car(Tparams)), Acc);
                    false -> Acc
                end
            )
    end.

%% Pushes onto `acc` the parameters that the `blk-ref` operands among `ops` pass `(var n)` to.
xa_air_opt_l_fmm_flow_refs(Ops, N, Blocks, Blkidx, Acc) ->
    case (not (is_list(Ops) andalso Ops =/= [])) of
        true -> Acc;
        false ->
            O = al_car(Ops),
            Bi = case (xa_air_v_op_tag(O) =:= 'blk-ref') of
                true -> maps:get(xa_air_v_op_arg1(O), Blkidx, nil);
                false -> nil
            end,
            xa_air_opt_l_fmm_flow_refs(
                al_cdr(Ops),
                N,
                Blocks,
                Blkidx,
                case (Bi =:= nil orelse Bi =:= []) of
                    true -> Acc;
                    false -> xa_air_opt_l_fmm_flow_args(xa_air_v_op_arg2(O), xa_air_blk_params(al_at(Blocks, Bi)), N, Acc)
                end
            )
    end.

%% Pushes onto `acc` every block parameter some terminator of blocks b..nb-1 passes `(var n)` to.
% -spec xa_air_opt_l_fmm_flows(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_l_fmm_flows(Blocks, B, Nb, N, Blkidx, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Tm = xa_air_blk_term(al_at(Blocks, B)),
            xa_air_opt_l_fmm_flows(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                N,
                Blkidx,
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> Acc;
                    false -> xa_air_opt_l_fmm_flow_refs(xa_air_term_args(Tm), N, Blocks, Blkidx, Acc)
                end
            )
    end.

%% True when a name of worklist `wl` reaches, through block-parameter edges, operand name `xn` or `yn`: the select is
%% a loop-carried reduction. A walk past `fuel` names counts as one (keeping the branch is always correct).
% -spec xa_air_opt_l_fmm_carried_p(any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_l_fmm_carried_p(Wl, Seen, Blocks, Blkidx, Xn, Yn, Fuel) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> nil;
        false -> case maps:is_key(al_car(Wl), Seen) of
            true -> xa_air_opt_l_fmm_carried_p(al_cdr(Wl), Seen, Blocks, Blkidx, Xn, Yn, Fuel);
            false -> case ((al_car(Wl) =:= Xn) orelse (al_car(Wl) =:= Yn) orelse (Fuel =< 0)) of
                true -> true;
                false -> xa_air_opt_l_fmm_carried_p(
                    xa_air_opt_l_fmm_flows(Blocks, 0, al_len(Blocks), al_car(Wl), Blkidx, al_cdr(Wl)),
                    al_put(Seen, al_car(Wl), true),
                    Blocks,
                    Blkidx,
                    Xn,
                    Yn,
                    al_wrap((Fuel - 1))
                )
            end
        end
    end.

%% Set of the names worklist `wl` reaches through block-parameter edges (at most `fuel` names): where the selected
%% value travels once its `br` becomes a select.
% -spec xa_air_opt_l_fmm_reach(any(), any(), any(), any(), integer()) -> any().
xa_air_opt_l_fmm_reach(Wl, Seen, Blocks, Blkidx, Fuel) ->
    case ((Wl =:= nil orelse Wl =:= []) orelse (Fuel =< 0)) of
        true -> Seen;
        false -> case maps:is_key(al_car(Wl), Seen) of
            true -> xa_air_opt_l_fmm_reach(al_cdr(Wl), Seen, Blocks, Blkidx, Fuel);
            false -> xa_air_opt_l_fmm_reach(
                xa_air_opt_l_fmm_flows(Blocks, 0, al_len(Blocks), al_car(Wl), Blkidx, al_cdr(Wl)),
                al_put(Seen, al_car(Wl), true),
                Blocks,
                Blkidx,
                al_wrap((Fuel - 1))
            )
        end
    end.

%% The instruction defining SSA name `n` according to `valtbl` (checked against `blocks`), or nil for a block
%% parameter, an unknown name or a stale entry.
xa_air_opt_l_fmm_def_inst(N, Blocks, Valtbl) ->
    Ve = maps:get(N, Valtbl, nil),
    Bi = case (is_list(Ve) andalso Ve =/= []) of
        true -> al_nth(3, Ve);
        false -> nil
    end,
    Ii = case (is_list(Ve) andalso Ve =/= []) of
        true -> al_nth(4, Ve);
        false -> nil
    end,
    Insts = case (is_number(Bi) andalso
        is_number(Ii) andalso
        (Bi >= 0) andalso
        (Bi < al_len(Blocks)) andalso
        (Ii >= 0)) of
        true -> xa_air_blk_insts(al_at(Blocks, Bi));
        false -> nil
    end,
    Ins = case ((not (Insts =:= nil orelse Insts =:= [])) andalso (Ii < al_len(Insts))) of
        true -> al_at(Insts, Ii);
        false -> nil
    end,
    Ds = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_inst_dsts(Ins)
    end,
    case ((is_list(Ds) andalso Ds =/= []) andalso (al_str(al_car(al_car(Ds))) =:= al_str(N))) of
        true -> Ins;
        false -> nil
    end.

%% Base name `n` with `h.refine` / `l.copy` renamings peeled (at most `k` steps), so one vector has one name.
% -spec xa_air_opt_l_fmm_base(any(), any(), any(), integer()) -> any().
xa_air_opt_l_fmm_base(N, Blocks, Valtbl, K) ->
    Ins = case (K > 0) of
        true -> xa_air_opt_l_fmm_def_inst(N, Blocks, Valtbl);
        false -> nil
    end,
    Op = case (Ins =:= nil orelse Ins =:= []) of
        true -> "";
        false -> al_str(xa_air_inst_op(Ins))
    end,
    A = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ins)
    end,
    case (((Op =:= "h.refine") orelse (Op =:= "l.copy")) andalso
        (is_list(A) andalso A =/= []) andalso
        (xa_air_v_op_tag(al_car(A)) =:= var)) of
        true -> xa_air_opt_l_fmm_base(xa_air_v_op_arg1(al_car(A)), Blocks, Valtbl, al_wrap((K - 1)));
        false -> N
    end.

%% Integer of immediate operand `op` when its magnitude is below 2^28, or nil: with every affine coefficient and
%% constant also kept below 2^28 (xa-air-opt-l-fmm-lin-ok), no product of two of them reaches the 61-bit fixnum range.
xa_air_opt_l_fmm_imm(Op) ->
    V = case ((is_list(Op) andalso Op =/= []) andalso (xa_air_v_op_tag(Op) =:= 'imm-i')) of
        true -> xa_air_v_op_arg1(Op);
        false -> nil
    end,
    case (is_number(V) andalso (V < 268435456) andalso (V > -268435456)) of
        true -> V;
        false -> nil
    end.

%% Affine form `(root k c)` of integer operand `op`: its word is `k * U(root) + c`, U(root) the integer of a fixnum val
%% root (word `8 * U`) or the word of an i64 root, through `l.val.bits`, `l.fix.word`, `h.refine`, `l.add` / `l.sub`,
%% constant `l.mul` / `l.shl`, exact `l.sar`, and join parameters (xa-air-opt-l-fmm-lin-param). `(nil 0 c)` is a
%% constant, nil unknown (past `fuel` levels or terms beyond 2^28). One query memoizes every name it reaches
%% (xa-air-opt-l-fmm-lin-m), so a shared operand DAG costs time linear in its size.
% -spec xa_air_opt_l_fmm_lin(any(), any(), any(), any(), integer()) -> any().
xa_air_opt_l_fmm_lin(Op, Blocks, Blkidx, Valtbl, Fuel) ->
    al_car(xa_air_opt_l_fmm_lin_m(Op, Blocks, Blkidx, Valtbl, Fuel, #{})).

%% xa-air-opt-l-fmm-lin as `(form . memo)`, where `memo` maps each SSA name already analyzed to its form ('none for
%% unknown).
% -spec xa_air_opt_l_fmm_lin_m(any(), any(), any(), any(), integer(), any()) -> any().
xa_air_opt_l_fmm_lin_m(Op, Blocks, Blkidx, Valtbl, Fuel, Memo) ->
    C = xa_air_opt_l_fmm_imm(Op),
    case (not (C =:= nil orelse C =:= [])) of
        true -> al_cons([nil, 0, C], Memo);
        false -> case ((Fuel =< 0) orelse
            (not (is_list(Op) andalso Op =/= [])) orelse
            (not (xa_air_v_op_tag(Op) =:= var))) of
            true -> al_cons(nil, Memo);
            false -> xa_air_opt_l_fmm_lin_memo(xa_air_v_op_arg1(Op), Blocks, Blkidx, Valtbl, Fuel, Memo)
        end
    end.

%% `(form . memo)` of SSA name `n`: its memo entry, or xa-air-opt-l-fmm-lin-name's result recorded under `n`. The name
%% is marked 'none while it is being analyzed, so a cycle through join parameters reads it as unknown.
% -spec xa_air_opt_l_fmm_lin_memo(any(), any(), any(), any(), integer(), any()) -> any().
xa_air_opt_l_fmm_lin_memo(N, Blocks, Blkidx, Valtbl, Fuel, Memo) ->
    Hit = maps:get(N, Memo, nil),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true ->
            al_cons(case (Hit =:= none) of
    true -> nil;
    false -> Hit
end, Memo);
        false ->
            R = xa_air_opt_l_fmm_lin_name(N, Blocks, Blkidx, Valtbl, al_wrap((Fuel - 1)), al_put(Memo, N, none)),
            al_cons(al_car(R), al_put(al_cdr(R), N, case al_null(al_car(R)) of
    true -> none;
    false -> al_car(R)
end))
    end.

%% `(form . memo)` of SSA name `n` from its defining instruction, or as a block parameter (xa-air-opt-l-fmm-lin-param).
% -spec xa_air_opt_l_fmm_lin_name(any(), any(), any(), any(), integer(), any()) -> any().
xa_air_opt_l_fmm_lin_name(N, Blocks, Blkidx, Valtbl, Fuel, Memo) ->
    Ins = xa_air_opt_l_fmm_def_inst(N, Blocks, Valtbl),
    O = case (Ins =:= nil orelse Ins =:= []) of
        true -> "";
        false -> al_str(xa_air_inst_op(Ins))
    end,
    A = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ins)
    end,
    case (Ins =:= nil orelse Ins =:= []) of
        true -> xa_air_opt_l_fmm_lin_param(N, Blocks, Blkidx, Valtbl, Fuel, Memo);
        false -> case ((O =:= "l.val.bits") orelse
            (O =:= "l.fix.word") orelse
            (O =:= "h.refine") orelse
            (O =:= "l.copy")) of
            true -> xa_air_opt_l_fmm_lin_m(al_car(A), Blocks, Blkidx, Valtbl, Fuel, Memo);
            false -> case (O =:= "h.const") of
                true -> K = xa_air_opt_l_fmm_imm(al_car(A)),
                al_cons(case (K =:= nil orelse K =:= []) of
    true -> nil;
    false -> xa_air_opt_l_fmm_lin_ok([nil, 0, al_wrap((8 * K))])
end, Memo);
                false -> case ((O =:= "l.add") orelse
                    (O =:= "l.sub") orelse
                    (O =:= "l.mul") orelse
                    (O =:= "l.shl") orelse
                    (O =:= "l.sar")) of
                    true -> xa_air_opt_l_fmm_lin_bin(O, A, Blocks, Blkidx, Valtbl, Fuel, Memo);
                    false -> al_cons(nil, Memo)
                end
            end
        end
    end.

%% `(form . memo)` of binary AIR-L integer op `o` on operand list `a` (xa-air-opt-l-fmm-lin-arith of both forms).
% -spec xa_air_opt_l_fmm_lin_bin(any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_opt_l_fmm_lin_bin(O, A, Blocks, Blkidx, Valtbl, Fuel, Memo) ->
    P = xa_air_opt_l_fmm_lin_m(al_car(A), Blocks, Blkidx, Valtbl, Fuel, Memo),
    Q = xa_air_opt_l_fmm_lin_m(al_nth(1, A), Blocks, Blkidx, Valtbl, Fuel, al_cdr(P)),
    al_cons(xa_air_opt_l_fmm_lin_ok(xa_air_opt_l_fmm_lin_arith(O, al_car(P), al_car(Q))), al_cdr(Q)).

%% Affine form `l` when its coefficient and constant stay below 2^28 (so a product of two terms stays below 2^56),
%% else nil.
xa_air_opt_l_fmm_lin_ok(L) ->
    case ((is_list(L) andalso L =/= []) andalso
        (al_nth(1, L) < 268435456) andalso
        (al_nth(1, L) > -268435456) andalso
        (al_nth(2, L) < 268435456) andalso
        (al_nth(2, L) > -268435456)) of
        true -> L;
        false -> nil
    end.

%% Affine form of AIR-L integer op `o` (l.add, l.sub, l.mul, l.shl, l.sar) of affine operands `p` and `q`, or nil:
%% products and shifts need a constant factor (shifts by at most 28), and a right shift only applies when it divides
%% both terms exactly.
xa_air_opt_l_fmm_lin_arith(O, P, Q) ->
    case ((P =:= nil orelse P =:= []) orelse (Q =:= nil orelse Q =:= [])) of
        true -> nil;
        false -> case (O =:= "l.add") of
            true -> xa_air_opt_l_fmm_lin_sum(P, Q, 1);
            false -> case (O =:= "l.sub") of
                true -> xa_air_opt_l_fmm_lin_sum(P, Q, -1);
                false -> case ((O =:= "l.mul") andalso al_null(al_car(Q))) of
                    true -> [al_car(P), al_wrap((al_nth(1, P) * al_nth(2, Q))), al_wrap((al_nth(2, P) * al_nth(2, Q)))];
                    false -> case ((O =:= "l.mul") andalso al_null(al_car(P))) of
                        true -> [al_car(Q), al_wrap((al_nth(1, Q) * al_nth(2, P))), al_wrap((al_nth(2, Q) * al_nth(2, P)))];
                        false -> case ((not al_null(al_car(Q))) orelse (al_nth(2, Q) < 0) orelse (al_nth(2, Q) > 28)) of
                            true -> nil;
                            false -> case (O =:= "l.shl") of
                                true -> [
                                    al_car(P),
                                    al_wrap((al_nth(1, P) * al_wrap((1 bsl (al_nth(2, Q) band 63))))),
                                    al_wrap((al_nth(2, P) * al_wrap((1 bsl (al_nth(2, Q) band 63)))))
                                ];
                                false -> case ((O =:= "l.sar") andalso
                                    (al_mod(al_nth(1, P), al_wrap((1 bsl (al_nth(2, Q) band 63)))) =:= 0) andalso
                                    (al_mod(al_nth(2, P), al_wrap((1 bsl (al_nth(2, Q) band 63)))) =:= 0)) of
                                    true -> [
                                        al_car(P),
                                        al_wrap(al_div(al_nth(1, P), al_wrap((1 bsl (al_nth(2, Q) band 63))))),
                                        al_wrap(al_div(al_nth(2, P), al_wrap((1 bsl (al_nth(2, Q) band 63)))))
                                    ];
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Affine `p + s * q` (s = 1 or -1) when the operands share their root or one is a constant, else nil.
% -spec xa_air_opt_l_fmm_lin_sum(any(), any(), integer()) -> any().
xa_air_opt_l_fmm_lin_sum(P, Q, S) ->
    case al_null(al_car(Q)) of
        true -> [al_car(P), al_nth(1, P), al_wrap((al_nth(2, P) + al_wrap((S * al_nth(2, Q)))))];
        false -> case al_null(al_car(P)) of
            true -> [al_car(Q), al_wrap((S * al_nth(1, Q))), al_wrap((al_nth(2, P) + al_wrap((S * al_nth(2, Q)))))];
            false -> case (al_car(P) =:= al_car(Q)) of
                true -> K = al_wrap((al_nth(1, P) + al_wrap((S * al_nth(1, Q))))),
                [
                    case (K =:= 0) of
                        true -> nil;
                        false -> al_car(P)
                    end,
                    K,
                    al_wrap((al_nth(2, P) + al_wrap((S * al_nth(2, Q)))))
                ];
                false -> nil
            end
        end
    end.

%% `(form . memo)` of block parameter `n`: itself as a root (`k` 8 for a val, 1 for an i64) in a loop header, an entry
%% block or when its incoming values disagree, else the common form of the values its non-cold predecessors pass.
% -spec xa_air_opt_l_fmm_lin_param(any(), any(), any(), any(), integer(), any()) -> any().
xa_air_opt_l_fmm_lin_param(N, Blocks, Blkidx, Valtbl, Fuel, Memo) ->
    Ve = maps:get(N, Valtbl, nil),
    Bi = case (is_list(Ve) andalso Ve =/= []) of
        true -> al_nth(3, Ve);
        false -> nil
    end,
    Root = [
        N,
        case ((is_list(Ve) andalso Ve =/= []) andalso al_truthy(xa_air_v_type_is_p(al_nth(1, Ve), "val"))) of
            true -> 8;
            false -> 1
        end,
        0
    ],
    Tb = case (is_number(Bi) andalso (Bi >= 0) andalso (Bi < al_len(Blocks))) of
        true -> al_at(Blocks, Bi);
        false -> nil
    end,
    case ((Tb =:= nil orelse Tb =:= []) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Tb), "loop-header"))) of
        true -> al_cons(Root, Memo);
        false ->
            U = xa_air_opt_l_fmm_lin_in(Blocks, 0, al_len(Blocks), Tb, N, Blkidx, Valtbl, Fuel, al_cons(none, Memo)),
            al_cons(case ((al_car(U) =:= none) orelse (al_car(U) =:= mixed)) of
    true -> Root;
    false -> al_car(U)
end, al_cdr(U))
    end.

%% Unifies the affine forms of the values the terminators of the non-cold blocks b..nb-1 pass to parameter `n` of
%% block `tb`, from state `st` = `(acc . memo)`: `acc` is `'none` before any value, then their common form, or `'mixed`
%% once one differs.
% -spec xa_air_opt_l_fmm_lin_in(any(), integer(), integer(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_opt_l_fmm_lin_in(Blocks, B, Nb, Tb, N, Blkidx, Valtbl, Fuel, St) ->
    case ((B >= Nb) orelse (al_car(St) =:= mixed)) of
        true -> St;
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            Ops = case ((Tm =:= nil orelse Tm =:= []) orelse
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold"))) of
                true -> nil;
                false ->
                    xa_air_opt_l_fmm_edge_args(
                        xa_air_term_args(Tm),
                        xa_air_blk_name(Tb),
                        xa_air_opt_l_fmm_param_pos(xa_air_blk_params(Tb), N, 0),
                        nil
                    )
            end,
            xa_air_opt_l_fmm_lin_in(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Tb,
                N,
                Blkidx,
                Valtbl,
                Fuel,
                xa_air_opt_l_fmm_lin_join(Ops, Blocks, Blkidx, Valtbl, Fuel, St)
            )
    end.

%% Folds the affine forms of operands `ops` into unification state `st` (see xa-air-opt-l-fmm-lin-in).
% -spec xa_air_opt_l_fmm_lin_join(any(), any(), any(), any(), integer(), any()) -> any().
xa_air_opt_l_fmm_lin_join(Ops, Blocks, Blkidx, Valtbl, Fuel, St) ->
    case ((not (is_list(Ops) andalso Ops =/= [])) orelse (al_car(St) =:= mixed)) of
        true -> St;
        false ->
            R = xa_air_opt_l_fmm_lin_m(al_car(Ops), Blocks, Blkidx, Valtbl, Fuel, al_cdr(St)),
            L = al_car(R),
            Acc = al_car(St),
            xa_air_opt_l_fmm_lin_join(
                al_cdr(Ops),
                Blocks,
                Blkidx,
                Valtbl,
                Fuel,
                al_cons(case (L =:= nil orelse L =:= []) of
                    true -> mixed;
                    false -> case (Acc =:= none) of
                        true -> L;
                        false -> case (Acc =:= L) of
                            true -> Acc;
                            false -> mixed
                        end
                    end
                end, al_cdr(R))
            )
    end.

%% Index of the parameter named `n` in block parameter list `ps` (from `i`), or -1.
% -spec xa_air_opt_l_fmm_param_pos(any(), any(), integer()) -> integer().
xa_air_opt_l_fmm_param_pos(Ps, N, I) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> -1;
        false -> case (xa_air_v_param_name(al_car(Ps)) =:= N) of
            true -> I;
            false -> xa_air_opt_l_fmm_param_pos(al_cdr(Ps), N, al_wrap((I + 1)))
        end
    end.

%% Pushes onto `acc` the operand at position `k` of every `blk-ref` to block `name` among terminator operands `ops`.
% -spec xa_air_opt_l_fmm_edge_args(any(), any(), integer(), any()) -> any().
xa_air_opt_l_fmm_edge_args(Ops, Name, K, Acc) ->
    case ((not (is_list(Ops) andalso Ops =/= [])) orelse (K < 0)) of
        true -> Acc;
        false -> case ((xa_air_v_op_tag(al_car(Ops)) =:= 'blk-ref') andalso
            (xa_air_v_op_arg1(al_car(Ops)) =:= Name) andalso
            (K < xa_list_len(xa_air_v_op_arg2(al_car(Ops))))) of
            true -> xa_air_opt_l_fmm_edge_args(
                al_cdr(Ops),
                Name,
                K,
                al_cons(al_nth(K, xa_air_v_op_arg2(al_car(Ops))), Acc)
            );
            false -> xa_air_opt_l_fmm_edge_args(al_cdr(Ops), Name, K, Acc)
        end
    end.

%% Per-iteration step of induction root `r` in U(r) units: the common `c / k0` of the incoming values of `r` affine in
%% `r` itself (`(r k0 c)`, a latch's update), or nil when there is none, they differ or the step is 0.
% -spec xa_air_opt_l_fmm_iv_step(any(), integer(), any(), any(), any()) -> any().
xa_air_opt_l_fmm_iv_step(R, K0, Blocks, Blkidx, Valtbl) ->
    Ve = maps:get(R, Valtbl, nil),
    Bi = case (is_list(Ve) andalso Ve =/= []) of
        true -> al_nth(3, Ve);
        false -> nil
    end,
    Tb = case (is_number(Bi) andalso (Bi >= 0) andalso (Bi < al_len(Blocks))) of
        true -> al_at(Blocks, Bi);
        false -> nil
    end,
    Pos = case (Tb =:= nil orelse Tb =:= []) of
        true -> -1;
        false -> xa_air_opt_l_fmm_param_pos(xa_air_blk_params(Tb), R, 0)
    end,
    Ins = case (Pos < 0) of
        true -> nil;
        false -> xa_air_opt_l_fmm_all_in(Blocks, 0, al_len(Blocks), xa_air_blk_name(Tb), Pos, nil)
    end,
    St = xa_air_opt_l_fmm_steps(Ins, R, K0, Blocks, Blkidx, Valtbl, none),
    case ((St =:= none) orelse (St =:= mixed) orelse (St =:= 0)) of
        true -> nil;
        false -> St
    end.

%% Every operand the terminators of blocks b..nb-1 pass at position `k` to block `name`.
% -spec xa_air_opt_l_fmm_all_in(any(), integer(), integer(), any(), integer(), any()) -> any().
xa_air_opt_l_fmm_all_in(Blocks, B, Nb, Name, K, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Tm = xa_air_blk_term(al_at(Blocks, B)),
            xa_air_opt_l_fmm_all_in(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Name,
                K,
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> Acc;
                    false -> xa_air_opt_l_fmm_edge_args(xa_air_term_args(Tm), Name, K, Acc)
                end
            )
    end.

%% Folds the steps of the incoming values `ops` of root `r` (xa-air-opt-l-fmm-iv-step) into `acc`.
% -spec xa_air_opt_l_fmm_steps(any(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_l_fmm_steps(Ops, R, K0, Blocks, Blkidx, Valtbl, Acc) ->
    case ((not (is_list(Ops) andalso Ops =/= [])) orelse (Acc =:= mixed)) of
        true -> Acc;
        false ->
            L = xa_air_opt_l_fmm_lin(al_car(Ops), Blocks, Blkidx, Valtbl, 24),
            xa_air_opt_l_fmm_steps(
                al_cdr(Ops),
                R,
                K0,
                Blocks,
                Blkidx,
                Valtbl,
                case ((L =:= nil orelse L =:= []) orelse (not (al_car(L) =:= R))) of
                    true -> Acc;
                    false -> case ((not (al_nth(1, L) =:= K0)) orelse (not (al_mod(al_nth(2, L), K0) =:= 0))) of
                        true -> mixed;
                        false -> case ((Acc =:= none) orelse (Acc =:= al_wrap(al_div(al_nth(2, L), K0)))) of
                            true -> al_wrap(al_div(al_nth(2, L), K0));
                            false -> mixed
                        end
                    end
                end
            )
    end.

%% Affine byte offset `(root k c)` of memory instruction `ins` (`disp` for l.load / l.store, `idx * scale + disp` for
%% l.loadx / l.storex), or nil.
xa_air_opt_l_fmm_addr(Ins, Blocks, Blkidx, Valtbl) ->
    O = al_str(xa_air_inst_op(Ins)),
    A = xa_air_inst_args(Ins),
    case (((O =:= "l.load") orelse (O =:= "l.store")) andalso
        (not al_null(xa_air_opt_l_fmm_imm(al_nth(2, A))))) of
        true -> [nil, 0, xa_air_opt_l_fmm_imm(al_nth(2, A))];
        false -> case ((O =:= "l.loadx") orelse (O =:= "l.storex")) of
            true -> L = xa_air_opt_l_fmm_lin(al_nth(2, A), Blocks, Blkidx, Valtbl, 24),
            S = xa_air_opt_l_fmm_imm(al_nth(3, A)),
            D = xa_air_opt_l_fmm_imm(al_nth(4, A)),
            case ((L =:= nil orelse L =:= []) orelse
                (S =:= nil orelse S =:= []) orelse
                (D =:= nil orelse D =:= [])) of
                true -> nil;
                false -> xa_air_opt_l_fmm_lin_ok([al_car(L), al_wrap((al_nth(1, L) * S)), al_wrap((al_wrap((al_nth(2, L) * S)) + D))])
            end;
            false -> nil
        end
    end.

%% Pushes onto `acc` `(base addr)` (canonical base, xa-air-opt-l-fmm-addr) for every `l.store` / `l.storex` of `insts`
%% from index `i` whose stored value (its last operand) is a name of set `vals`.
% -spec xa_air_opt_l_fmm_blk_stores(list(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_fmm_blk_stores(Insts, I, Blocks, Blkidx, Vals, Valtbl, Acc) ->
    case (I >= al_len(Insts)) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            A = xa_air_inst_args(Ins),
            V = case (((Op =:= "l.store") orelse (Op =:= "l.storex")) andalso
                (is_list(A) andalso A =/= []) andalso
                al_pairp(al_cdr(A))) of
                true -> al_car(lists:reverse(A));
                false -> nil
            end,
            xa_air_opt_l_fmm_blk_stores(
                Insts,
                al_wrap((I + 1)),
                Blocks,
                Blkidx,
                Vals,
                Valtbl,
                case ((not (V =:= nil orelse V =:= [])) andalso
                    (xa_air_v_op_tag(V) =:= var) andalso
                    maps:is_key(xa_air_v_op_arg1(V), Vals) andalso
                    (xa_air_v_op_tag(al_nth(1, A)) =:= var)) of
                    true ->
                        al_cons([
                    xa_air_opt_l_fmm_base(xa_air_v_op_arg1(al_nth(1, A)), Blocks, Valtbl, 8),
                    xa_air_opt_l_fmm_addr(Ins, Blocks, Blkidx, Valtbl)
                ], Acc);
                    false -> Acc
                end
            )
    end.

%% xa-air-opt-l-fmm-blk-stores over blocks b..nb-1.
% -spec xa_air_opt_l_fmm_mem_scan(any(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_l_fmm_mem_scan(Blocks, B, Nb, Blkidx, Vals, Valtbl, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            xa_air_opt_l_fmm_mem_scan(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                Vals,
                Valtbl,
                xa_air_opt_l_fmm_blk_stores(
                    xa_air_blk_insts(al_at(Blocks, B)),
                    0,
                    Blocks,
                    Blkidx,
                    Vals,
                    Valtbl,
                    Acc
                )
            )
    end.

%% `(base addr)` of every `l.load` / `l.loadx` that names of worklist `wl` are, or are computed from through
%% instruction operands (at most `fuel` names, block parameters ending a path), pushed onto `acc`.
% -spec xa_air_opt_l_fmm_loads(any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_opt_l_fmm_loads(Wl, Seen, Blocks, Blkidx, Valtbl, Fuel, Acc) ->
    case ((Wl =:= nil orelse Wl =:= []) orelse (Fuel =< 0)) of
        true -> Acc;
        false -> case (al_null(al_car(Wl)) orelse maps:is_key(al_car(Wl), Seen)) of
            true -> xa_air_opt_l_fmm_loads(al_cdr(Wl), Seen, Blocks, Blkidx, Valtbl, Fuel, Acc);
            false -> Ins = xa_air_opt_l_fmm_def_inst(al_car(Wl), Blocks, Valtbl),
            Op = case (Ins =:= nil orelse Ins =:= []) of
                true -> "";
                false -> al_str(xa_air_inst_op(Ins))
            end,
            A = case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false -> xa_air_inst_args(Ins)
            end,
            Ld = (((Op =:= "l.load") orelse (Op =:= "l.loadx")) andalso
                al_pairp(al_cdr(A)) andalso
                (xa_air_v_op_tag(al_nth(1, A)) =:= var)),
            xa_air_opt_l_fmm_loads(
                xa_air_opt_l_fmm_var_names(A, al_cdr(Wl)),
                al_put(Seen, al_car(Wl), true),
                Blocks,
                Blkidx,
                Valtbl,
                al_wrap((Fuel - 1)),
                case al_truthy(Ld) of
                    true ->
                        al_cons([
                    xa_air_opt_l_fmm_base(xa_air_v_op_arg1(al_nth(1, A)), Blocks, Valtbl, 8),
                    xa_air_opt_l_fmm_addr(Ins, Blocks, Blkidx, Valtbl)
                ], Acc);
                    false -> Acc
                end
            )
        end
    end.

%% Pushes onto `acc` the names of the `(var n)` operands of operand list `ops`.
xa_air_opt_l_fmm_var_names(Ops, Acc) ->
    case (not (is_list(Ops) andalso Ops =/= [])) of
        true -> Acc;
        false -> case (xa_air_v_op_tag(al_car(Ops)) =:= var) of
            true -> xa_air_opt_l_fmm_var_names(al_cdr(Ops), al_cons(xa_air_v_op_arg1(al_car(Ops)), Acc));
            false -> xa_air_opt_l_fmm_var_names(al_cdr(Ops), Acc)
        end
    end.

%% True when load `ld` reads, a whole positive number of iterations later, the element store `st` writes (both
%% `(base addr)`): one base and root, one nonzero coefficient `k`, and `(c_st - c_ld) / (k * step)` an integer >= 1.
xa_air_opt_l_fmm_lag_p(St, Ld, Blocks, Blkidx, Valtbl) ->
    Sa = al_nth(1, St),
    La = al_nth(1, Ld),
    R = case (is_list(Sa) andalso Sa =/= []) of
        true -> al_car(Sa);
        false -> nil
    end,
    K = case (is_list(Sa) andalso Sa =/= []) of
        true -> al_nth(1, Sa);
        false -> 0
    end,
    Ve = case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> maps:get(R, Valtbl, nil)
    end,
    Dlt = case ((not (R =:= nil orelse R =:= [])) andalso
        (al_car(St) =:= al_car(Ld)) andalso
        (is_list(La) andalso La =/= []) andalso
        (al_car(La) =:= R) andalso
        (al_nth(1, La) =:= K) andalso
        (not (K =:= 0))) of
        true ->
            xa_air_opt_l_fmm_iv_step(
                R,
                case ((is_list(Ve) andalso Ve =/= []) andalso al_truthy(xa_air_v_type_is_p(al_nth(1, Ve), "val"))) of
                    true -> 8;
                    false -> 1
                end,
                Blocks,
                Blkidx,
                Valtbl
            );
        false -> nil
    end,
    U = case (Dlt =:= nil orelse Dlt =:= []) of
        true -> 0;
        false -> al_wrap((K * Dlt))
    end,
    D = case (Dlt =:= nil orelse Dlt =:= []) of
        true -> 0;
        false -> al_wrap((al_nth(2, Sa) - al_nth(2, La)))
    end,
    ((not (U =:= 0)) andalso (al_mod(D, U) =:= 0) andalso (al_wrap(al_div(D, U)) >= 1)).

%% True when some store of `sts` and load of `lds` satisfy xa-air-opt-l-fmm-lag-p.
xa_air_opt_l_fmm_any_lag_p(Sts, Lds, AllLds, Blocks, Blkidx, Valtbl) ->
    case (not (is_list(Sts) andalso Sts =/= [])) of
        true -> nil;
        false -> case (not (is_list(Lds) andalso Lds =/= [])) of
            true -> xa_air_opt_l_fmm_any_lag_p(al_cdr(Sts), AllLds, AllLds, Blocks, Blkidx, Valtbl);
            false -> case al_truthy(xa_air_opt_l_fmm_lag_p(al_car(Sts), al_car(Lds), Blocks, Blkidx, Valtbl)) of
                true -> true;
                false -> xa_air_opt_l_fmm_any_lag_p(Sts, al_cdr(Lds), AllLds, Blocks, Blkidx, Valtbl)
            end
        end
    end.

%% True when the select is carried through memory: a value it reaches (xa-air-opt-l-fmm-reach from `dst`) is stored to
%% an element that a load feeding operand `x` or `y` reads on a later iteration of the store's induction variable
%% (xa-air-opt-l-fmm-lag-p: a projected Gauss-Seidel sweep reads v[i-1] after writing v[i] = max(...) on the iteration
%% before). A select would put its latency on that recurrence every iteration, while a predicted branch whose taken arm
%% is a fresh load breaks the chain; an in-place v[i] = min(v[i], d) or a store to other elements keeps its select.
xa_air_opt_l_fmm_mem_carried_p(Blocks, Blkidx, Valtbl, Dst, X, Y) ->
    Vals = xa_air_opt_l_fmm_reach([Dst], #{}, Blocks, Blkidx, 64),
    Sts = xa_air_opt_l_fmm_mem_scan(Blocks, 0, al_len(Blocks), Blkidx, Vals, Valtbl, nil),
    Lds = case (is_list(Sts) andalso Sts =/= []) of
        true ->
            xa_air_opt_l_fmm_loads(
                xa_air_opt_l_fmm_var_names([X, Y], nil),
                #{},
                Blocks,
                Blkidx,
                Valtbl,
                96,
                nil
            );
        false -> nil
    end,
    xa_air_opt_l_fmm_any_lag_p(Sts, Lds, Lds, Blocks, Blkidx, Valtbl).

%% `(sel shape fcmp-inst)` when block `blk` ends in a fusable min/max `br` (see the section comment), else nil.
xa_air_opt_l_fmm_match(Blk, Blocks, Blkidx, Valtbl) ->
    Term = xa_air_blk_term(Blk),
    Targs = case ((not (Term =:= nil orelse Term =:= [])) andalso (al_str(xa_air_term_op(Term)) =:= "br")) of
        true -> xa_air_term_args(Term);
        false -> nil
    end,
    Shp = case ((is_list(Targs) andalso Targs =/= []) andalso
        (xa_list_len(Targs) =:= 3) andalso
        (xa_air_v_op_tag(al_nth(0, Targs)) =:= var) andalso
        (xa_air_v_op_tag(al_nth(1, Targs)) =:= 'blk-ref') andalso
        (xa_air_v_op_tag(al_nth(2, Targs)) =:= 'blk-ref')) of
        true -> xa_air_opt_l_fmm_shape(al_nth(1, Targs), al_nth(2, Targs), Term, Blocks, Blkidx);
        false -> nil
    end,
    Insts = xa_air_blk_insts(Blk),
    Ci = case (Shp =:= nil orelse Shp =:= []) of
        true -> nil;
        false -> xa_air_opt_l_fmm_def(Insts, al_wrap((al_len(Insts) - 1)), xa_air_v_op_arg1(al_nth(0, Targs)))
    end,
    Cargs = case (Ci =:= nil orelse Ci =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ci)
    end,
    Pred = case ((Ci =:= nil orelse Ci =:= []) orelse (not (xa_list_len(Cargs) =:= 3))) of
        true -> nil;
        false -> xa_air_opt_l_fmm_pred(Cargs)
    end,
    Tv = case (Pred =:= nil orelse Pred =:= []) of
        true -> nil;
        false -> xa_air_opt_l_fmm_at(al_nth(3, Shp), al_nth(5, Shp))
    end,
    Fv = case (Pred =:= nil orelse Pred =:= []) of
        true -> nil;
        false -> xa_air_opt_l_fmm_at(al_nth(4, Shp), al_nth(5, Shp))
    end,
    case ((not (Pred =:= nil orelse Pred =:= [])) andalso
        (xa_air_v_op_tag(Tv) =:= var) andalso
        (xa_air_v_op_tag(Fv) =:= var) andalso
        al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(Tv, Valtbl), "f64")) andalso
        al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(Fv, Valtbl), "f64"))) of
        true ->
            Sel = xa_air_opt_l_fmm_sel(Pred, al_nth(1, Cargs), al_nth(2, Cargs), Tv, Fv),
            Dst = case (Sel =:= nil orelse Sel =:= []) of
                true -> nil;
                false -> xa_air_opt_l_fmm_dest(al_nth(3, Shp), al_nth(5, Shp), Blocks, Blkidx)
            end,
            case (Sel =:= nil orelse Sel =:= []) of
                true -> nil;
                false -> case ((not (Dst =:= nil orelse Dst =:= [])) andalso
                    al_truthy(xa_air_opt_l_fmm_carried_p(
                        [Dst],
                        #{},
                        Blocks,
                        Blkidx,
                        xa_air_v_op_arg1(al_nth(1, Cargs)),
                        xa_air_v_op_arg1(al_nth(2, Cargs)),
                        64
                    ))) of
                    true -> nil;
                    false -> case ((not (Dst =:= nil orelse Dst =:= [])) andalso
                        al_truthy(xa_air_opt_l_fmm_mem_carried_p(Blocks, Blkidx, Valtbl, Dst, al_nth(1, Cargs), al_nth(2, Cargs)))) of
                        true -> nil;
                        false -> [Sel, Shp, Ci]
                    end
                end
            end;
        false -> nil
    end.

%% Block `blk` rewritten for match `m` (xa-air-opt-l-fmm-match): the select appended as `(= (nm f64) (op p q))` and
%% the `br` replaced by the arms' common terminator taking `nm` at the differing operand.
xa_air_opt_l_fmm_rewrite(Blk, M, Nm) ->
    Sel = al_nth(0, M),
    Shp = al_nth(1, M),
    Insts = xa_air_blk_insts(Blk),
    Si = xa_air_mk_inst(
        [[Nm, "f64"]],
        al_nth(0, Sel),
        [al_nth(1, Sel), al_nth(2, Sel)],
        nil,
        xa_air_inst_src(al_nth(2, M)),
        nil
    ),
    xa_air_mk_blk(
        xa_air_blk_id(Blk),
        xa_air_blk_name(Blk),
        xa_air_blk_params(Blk),
        xa_air_opt_licm_vec_append(Insts, 0, al_len(Insts), [Si], nil),
        xa_air_mk_term(
            al_nth(0, Shp),
            xa_air_opt_l_fmm_set(al_nth(3, Shp), al_nth(5, Shp), [var, Nm]),
            al_nth(2, Shp),
            al_nth(1, Shp)
        ),
        xa_air_blk_attrs(Blk)
    ).

%% First `(name . n)` with name `fmm_<n>` (n counting up) unused by the value table and the block index.
% -spec xa_air_opt_l_fmm_fresh(integer(), any(), any()) -> any().
xa_air_opt_l_fmm_fresh(N, Valtbl, Blkidx) ->
    Nm = ("fmm_" ++ al_str(N)),
    case ((not al_null(maps:get(Nm, Valtbl, nil))) orelse (not al_null(maps:get(Nm, Blkidx, nil)))) of
        true -> xa_air_opt_l_fmm_fresh(al_wrap((N + 1)), Valtbl, Blkidx);
        false -> al_cons(Nm, N)
    end.

%% Rewrites every fusable block from index `b` on: `(blocks-in-order . changed)`.
% -spec xa_air_opt_l_fmm_scan(any(), integer(), integer(), any(), any(), integer(), any(), any()) -> any().
xa_air_opt_l_fmm_scan(Blocks, B, Nb, Valtbl, Blkidx, N, Acc, Changed) ->
    case (B >= Nb) of
        true -> al_cons(lists:reverse(Acc), Changed);
        false ->
            Blk = al_at(Blocks, B),
            M = xa_air_opt_l_fmm_match(Blk, Blocks, Blkidx, Valtbl),
            case (M =:= nil orelse M =:= []) of
                true -> xa_air_opt_l_fmm_scan(Blocks, al_wrap((B + 1)), Nb, Valtbl, Blkidx, N, al_cons(Blk, Acc), Changed);
                false ->
                    Nr = xa_air_opt_l_fmm_fresh(N, Valtbl, Blkidx),
                    xa_air_opt_l_fmm_scan(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Valtbl,
                        Blkidx,
                        al_wrap((al_cdr(Nr) + 1)),
                        al_cons(xa_air_opt_l_fmm_rewrite(Blk, M, al_car(Nr)), Acc),
                        true
                    )
            end
    end.

%% Fuses every branchy f64 min/max `br` of `fn` into l.fmin / l.fmax. It runs on the cleaned CFG (after
%% xa-air-opt-l-fn-core: threaded joins, no dead arm code); a rewrite only drops edges (a duplicate one, or the edges to
%% two arms the block replicates), so block ids stay valid. Arms left without a predecessor are pruned, and DCE drops
%% each `l.fcmp` the `br` was its only use of.
xa_air_opt_l_fminmax_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    case (al_len(Blocks) =< 1) of
        true -> Fn;
        false ->
            R = xa_air_opt_l_fmm_scan(
                Blocks,
                0,
                al_len(Blocks),
                xa_air_fn_valtbl(Fn),
                xa_air_fn_blkidx(Fn),
                0,
                nil,
                nil
            ),
            case al_null(al_cdr(R)) of
                true -> Fn;
                false -> xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn_bi(Fn, xa_air_list_to_vec(al_car(R)), xa_air_fn_blkidx(Fn))))
            end
    end.

%% Counts incoming edges into `!map` `pm` for every `blk-ref` operand in `args`, including the target each `sw-arm` wraps.
% !unique: Pm: !map, -> !map
% -spec xa_air_opt_l_dp_count_ops(any(), any(), map()) -> map().
xa_air_opt_l_dp_count_ops(Args, Blkidx, Pm) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> Pm;
        false ->
            O = al_car(Args),
            Tag = xa_air_v_op_tag(O),
            Bref = case (Tag =:= 'sw-arm') of
                true -> xa_air_v_op_arg2(O);
                false -> O
            end,
            Tname = case ((is_list(Bref) andalso Bref =/= []) andalso (xa_air_v_op_tag(Bref) =:= 'blk-ref')) of
                true -> xa_air_v_op_arg1(Bref);
                false -> nil
            end,
            Tid = case (Tname =:= nil orelse Tname =:= []) of
                true -> nil;
                false -> maps:get(Tname, Blkidx, nil)
            end,
            xa_air_opt_l_dp_count_ops(
                al_cdr(Args),
                Blkidx,
                case (Tid =:= nil orelse Tid =:= []) of
                    true -> Pm;
                    false ->
                        C = maps:get(Tid, Pm, nil),
                        al_put(Pm, Tid, al_wrap((case (C =:= nil orelse C =:= []) of
                    true -> 0;
                    false -> C
                end + 1)))
                end
            )
    end.

%% Scans instructions i..n-1 of a block to count abnormal edges (`h.case`/`h.catch.enter`) into `!map` `pm`.
% !unique: Pm: !map, -> !map
% -spec xa_air_opt_l_dp_count_insts(list(), integer(), integer(), any(), map()) -> map().
xa_air_opt_l_dp_count_insts(Insts, I, N, Blkidx, Pm) ->
    case (I >= N) of
        true -> Pm;
        false ->
            Ins = al_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            xa_air_opt_l_dp_count_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Blkidx,
                case ((al_len(Op) > 1) andalso
                    (al_at(Op, 0) =:= 104) andalso
                    ((Op =:= "h.case") orelse (Op =:= "h.catch.enter"))) of
                    true -> xa_air_opt_l_dp_count_ops(xa_air_inst_args(Ins), Blkidx, Pm);
                    false -> Pm
                end
            )
    end.

%% Terminator-only incoming edge counter when caller already knows no handler/`h.case` inst targets exist.
% !unique: Pm: !map, -> !map
% -spec xa_air_opt_l_dp_pred_counts_noh(list(), integer(), integer(), any(), map()) -> map().
xa_air_opt_l_dp_pred_counts_noh(Blocks, B, Nb, Blkidx, Pm) ->
    case (B >= Nb) of
        true -> Pm;
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            Pm1 = case (B =:= 0) of
                true -> al_put(Pm, 0, 2);
                false -> Pm
            end,
            xa_air_opt_l_dp_pred_counts_noh(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> Pm1;
                    false -> xa_air_opt_l_dp_count_ops(xa_air_term_args(Tm), Blkidx, Pm1)
                end
            )
    end.

%% Counts all incoming CFG edges for blocks b..nb-1 into `!map` `pm`; entry (0) and handler blocks are pinned to >= 2.
% !unique: Pm: !map, -> !map
% -spec xa_air_opt_l_dp_pred_counts(list(), integer(), integer(), any(), map()) -> map().
xa_air_opt_l_dp_pred_counts(Blocks, B, Nb, Blkidx, Pm) ->
    case (B >= Nb) of
        true -> Pm;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Pm1 = xa_air_opt_l_dp_count_insts(
                Insts,
                0,
                al_len(Insts),
                Blkidx,
                case ((B =:= 0) orelse al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(Blk), "handler"))) of
                    true -> al_put(Pm, B, 2);
                    false -> Pm
                end
            ),
            xa_air_opt_l_dp_pred_counts(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> Pm1;
                    false -> xa_air_opt_l_dp_count_ops(xa_air_term_args(Tm), Blkidx, Pm1)
                end
            )
    end.

%% True when SSA var `vx` is defined strictly after `vy` in RPO/instruction order (so `vy` dominates `vx`).
xa_air_opt_l_dp_after_p(Vx, Vy, Valtbl, RpoPos) ->
    Ex = xa_air_v_val_entry(Vx, Valtbl),
    Ey = xa_air_v_val_entry(Vy, Valtbl),
    case ((Ex =:= nil orelse Ex =:= []) orelse (Ey =:= nil orelse Ey =:= [])) of
        true -> nil;
        false ->
            Rx = xa_air_opt_rn_get(RpoPos, al_nth(3, Ex)),
            Ry = xa_air_opt_rn_get(RpoPos, al_nth(3, Ey)),
            ((not (Rx =:= nil orelse Rx =:= [])) andalso
                (not (Ry =:= nil orelse Ry =:= [])) andalso
                ((Rx > Ry) orelse ((Rx =:= Ry) andalso (al_nth(4, Ex) > al_nth(4, Ey)))))
    end.

%% True when SSA var `v` has plain `i64` type and no special refinement facts.
xa_air_opt_l_dp_plain_i64_p(V, Valtbl) ->
    E = xa_air_v_val_entry(V, Valtbl),
    case (not (E =:= nil orelse E =:= [])) of
        true ->
            case al_truthy(xa_air_v_type_is_p(al_nth(1, E), "i64")) of
                true ->
                    al_null(al_nth(2, E));
                false -> nil
            end;
        false -> nil
    end.

%% Chooses `(from-var . rep-opnd)` for an `a == b` branch predicate on plain `i64` operands, else nil.
xa_air_opt_l_dp_eq_pair(A, B, Valtbl, RpoPos) ->
    Ta = xa_air_v_op_tag(A),
    Tb = xa_air_v_op_tag(B),
    case ((Ta =:= var) andalso
        (Tb =:= 'imm-i') andalso
        al_truthy(begin
            K = xa_air_v_op_arg1(B),
            case is_number(K) of
                true ->
                    case (not is_float(K)) of true -> xa_air_l_fixnum_fits(K); false -> nil end;
                false -> nil
            end
        end) andalso
        al_truthy(xa_air_opt_l_dp_plain_i64_p(xa_air_v_op_arg1(A), Valtbl))) of
        true -> al_cons(xa_air_v_op_arg1(A), B);
        false -> case ((Tb =:= var) andalso
            (Ta =:= 'imm-i') andalso
            al_truthy(begin
                K_1 = xa_air_v_op_arg1(A),
                case is_number(K_1) of
                    true ->
                        case (not is_float(K_1)) of true -> xa_air_l_fixnum_fits(K_1); false -> nil end;
                    false -> nil
                end
            end) andalso
            al_truthy(xa_air_opt_l_dp_plain_i64_p(xa_air_v_op_arg1(B), Valtbl))) of
            true -> al_cons(xa_air_v_op_arg1(B), A);
            false -> case ((Ta =:= var) andalso
                (Tb =:= var) andalso
                al_truthy(begin
                    Va = xa_air_v_op_arg1(A),
                    Vb = xa_air_v_op_arg1(B),
                    case (not (Va =:= Vb)) of
                        true ->
                            case al_truthy(xa_air_opt_l_dp_plain_i64_p(Va, Valtbl)) of
                                true ->
                                    xa_air_opt_l_dp_plain_i64_p(Vb, Valtbl);
                                false -> nil
                            end;
                        false -> nil
                    end
                end)) of
                true -> Va_1 = xa_air_v_op_arg1(A),
                Vb_1 = xa_air_v_op_arg1(B),
                case al_truthy(xa_air_opt_l_dp_after_p(Va_1, Vb_1, Valtbl, RpoPos)) of
                    true -> al_cons(Va_1, B);
                    false -> case al_truthy(xa_air_opt_l_dp_after_p(Vb_1, Va_1, Valtbl, RpoPos)) of
                        true -> al_cons(Vb_1, A);
                        false -> nil
                    end
                end;
                false -> nil
            end
        end
    end.

%% True when instruction `(op attrs)` is an AIR-L/SIMD non-call op that cannot trigger GC (plain ALU, load, store, etc.).
xa_air_opt_l_dp_noncall_nogc_p(Op, Attrs) ->
    case (Op =:= "h.refine") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not al_truthy(xa_air_opt_gvn_special_attrs_p(Attrs))) of
                true ->
                    case (al_len(Op) >= 3) of
                        true ->
                            case ((al_at(Op, 0) =:= 108) orelse (al_at(Op, 0) =:= 118)) of
                                true ->
                                    case (al_at(Op, 1) =:= 46) of
                                        true ->
                                            begin
                                                Info = xa_air_op_info(Op),
                                                ((not (Info =:= nil orelse Info =:= [])) andalso
                                                    (al_nth(0, Info) =:= "l") andalso
                                                    ((al_nth(4, Info) band 156) =:= 0) andalso
                                                    ((al_nth(5, Info) band 193) =:= 0) andalso
                                                    (not (Op =:= "l.gc.check")) andalso
                                                    (not (Op =:= "l.store.wb")) andalso
                                                    (not (Op =:= "l.sys")))
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when `call.rt` has explicit `("nogc" t)`, zero GC/alloc/io effects, and no safepoint attribute.
xa_air_opt_l_dp_nogc_call_p(Op, Attrs) ->
    case (Op =:= "call.rt") of
        true ->
            case (is_list(Attrs) andalso Attrs =/= []) of
                true ->
                    case al_truthy(begin
                        Ng = xa_air_v_get_attr(Attrs, "nogc"),
                        ((not (Ng =:= nil orelse Ng =:= [])) andalso (not al_null(al_cdr(Ng))))
                    end) of
                        true ->
                            (((al_cdr(xa_air_v_attr_eff_mask(Attrs, 0, nil)) band 28) =:= 0) andalso
                                (not al_truthy(xa_air_v_has_attr_p(Attrs, "safepoint"))));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Key for pure `l.ptr.add` (base var + offset var/imm) or nil.
xa_air_opt_l_dp_ptr_key(Args) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args)))) of
        true -> nil;
        false ->
            A = al_car(Args),
            B = al_nth(1, Args),
            case (not (xa_air_v_op_tag(A) =:= var)) of
                true -> nil;
                false ->
                    Bn = xa_air_v_op_arg1(A),
                    Tb = xa_air_v_op_tag(B),
                    case (Tb =:= var) of
                        true -> ("v" ++ al_str(al_len(Bn)) ++ ":" ++ Bn ++ xa_air_v_op_arg1(B));
                        false -> case (Tb =:= 'imm-i') of
                            true -> ("i" ++ al_str(xa_air_v_op_arg1(B)) ++ ":" ++ Bn);
                            false -> nil
                        end
                    end
            end
    end.

%% Key for pure `l.add` of an `i64` var and a small integer immediate, else nil.
xa_air_opt_l_dp_add_key(Args) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args)))) of
        true -> nil;
        false ->
            A = al_car(Args),
            B = al_nth(1, Args),
            case ((xa_air_v_op_tag(A) =:= var) andalso
                (xa_air_v_op_tag(B) =:= 'imm-i') andalso
                is_number(xa_air_v_op_arg1(B)) andalso
                (not is_float(xa_air_v_op_arg1(B)))) of
                true -> (al_str(xa_air_v_op_arg1(B)) ++ ":" ++ xa_air_v_op_arg1(A));
                false -> case ((xa_air_v_op_tag(B) =:= var) andalso
                    (xa_air_v_op_tag(A) =:= 'imm-i') andalso
                    is_number(xa_air_v_op_arg1(A)) andalso
                    (not is_float(xa_air_v_op_arg1(A)))) of
                    true -> (al_str(xa_air_v_op_arg1(A)) ++ ":" ++ xa_air_v_op_arg1(B));
                    false -> nil
                end
            end
    end.

%% Applies both global CSE substitutions (`gsubst`) and local path-conditioned substitutions (`lsubst`) to `ins`.
xa_air_opt_l_dp_subst_inst(Ins, Gsubst, Lsubst) ->
    I1 = case (al_len(Gsubst) =:= 0) of
        true -> Ins;
        false -> xa_air_opt_subst_inst(Ins, Gsubst)
    end,
    case (al_len(Lsubst) =:= 0) of
        true -> I1;
        false -> xa_air_opt_subst_inst(I1, Lsubst)
    end.

%% Applies both `gsubst` and `lsubst` to terminator `term`.
xa_air_opt_l_dp_subst_term(Term, Gsubst, Lsubst) ->
    T1 = case (al_len(Gsubst) =:= 0) of
        true -> Term;
        false -> xa_air_opt_subst_term(Term, Gsubst)
    end,
    case (al_len(Lsubst) =:= 0) of
        true -> T1;
        false -> xa_air_opt_subst_term(T1, Lsubst)
    end.

%% Records `ubnd` and `add1-of-zext32` metadata for a kept `l.add` instruction on `i64`.
xa_air_opt_l_dp_add_meta(D0, Args, Ubnd, Zext32, Add1) ->
    A = al_car(Args),
    B = al_nth(1, Args),
    Av = case (xa_air_v_op_tag(A) =:= var) of
        true -> xa_air_v_op_arg1(A);
        false -> nil
    end,
    Bv = case (xa_air_v_op_tag(B) =:= var) of
        true -> xa_air_v_op_arg1(B);
        false -> nil
    end,
    Ai = case (xa_air_v_op_tag(A) =:= 'imm-i') of
        true -> xa_air_v_op_arg1(A);
        false -> nil
    end,
    Bi = case (xa_air_v_op_tag(B) =:= 'imm-i') of
        true -> xa_air_v_op_arg1(B);
        false -> nil
    end,
    BaseV = case ((not (Av =:= nil orelse Av =:= [])) andalso is_number(Bi) andalso (not is_float(Bi))) of
        true -> Av;
        false -> case ((not (Bv =:= nil orelse Bv =:= [])) andalso is_number(Ai) andalso (not is_float(Ai))) of
            true -> Bv;
            false -> nil
        end
    end,
    CImm = case ((not (Av =:= nil orelse Av =:= [])) andalso is_number(Bi) andalso (not is_float(Bi))) of
        true -> Bi;
        false -> case ((not (Bv =:= nil orelse Bv =:= [])) andalso is_number(Ai) andalso (not is_float(Ai))) of
            true -> Ai;
            false -> nil
        end
    end,
    Ub0 = case (BaseV =:= nil orelse BaseV =:= []) of
        true -> nil;
        false -> maps:get(BaseV, Ubnd, nil)
    end,
    Ubnd1 = case ((not (Ub0 =:= nil orelse Ub0 =:= [])) andalso (CImm >= 0) andalso ((Ub0 + CImm) =< 4294967295)) of
        true -> al_put(Ubnd, D0, (Ub0 + CImm));
        false -> Ubnd
    end,
    Add11 = case ((not (BaseV =:= nil orelse BaseV =:= [])) andalso
        (CImm == 1) andalso
        maps:is_key(BaseV, Zext32)) of
        true -> al_put(Add1, D0, BaseV);
        false -> Add1
    end,
    al_cons(Ubnd1, Add11).

%% True when `(op args)` produces a value proven in `[0, 4294967295]` (u32-bounded).
xa_air_opt_l_dp_u32_op_p(Op, Args, Valtbl) ->
    case case (Op =:= "l.zext") of
        true ->
            case (is_list(Args) andalso Args =/= []) of
                true ->
                    case al_pairp(al_cdr(Args)) of
                        true ->
                            begin
                                Sty = al_str(xa_air_v_op_type(al_nth(1, Args), Valtbl)),
                                ((Sty =:= "i32") orelse (Sty =:= "i16") orelse (Sty =:= "i8") orelse (Sty =:= "b1"))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Op =:= "l.and") of
                true ->
                    case (is_list(Args) andalso Args =/= []) of
                        true ->
                            case al_pairp(al_cdr(Args)) of
                                true ->
                                    begin
                                        B = al_nth(1, Args),
                                        ((xa_air_v_op_tag(B) =:= 'imm-i') andalso
                                            is_number(xa_air_v_op_arg1(B)) andalso
                                            (not is_float(xa_air_v_op_arg1(B))) andalso
                                            (xa_air_v_op_arg1(B) >= 0) andalso
                                            (xa_air_v_op_arg1(B) =< 4294967295))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Empty 8-slot dom-prop state `#(lsubst ubnd zext32 add1 ptr-m add-m cmp-m srng)`.
% local
xa_air_opt_l_dp_empty_st() ->
    al_vec([#{}, #{}, #{}, #{}, #{}, #{}, #{}, #{}]).

%% True when no instruction in `insts[i..n)` can trigger GC or a safepoint (allows preserving `ptr-m` across `idom`).
% local
% -spec xa_air_opt_l_dp_blk_nogc_p(list(), integer(), integer()) -> any().
xa_air_opt_l_dp_blk_nogc_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Attrs = xa_air_inst_attrs(Ins),
            case (al_truthy(xa_air_opt_l_dp_noncall_nogc_p(Op, Attrs)) orelse
                al_truthy(xa_air_opt_l_dp_nogc_call_p(Op, Attrs))) of
                true -> xa_air_opt_l_dp_blk_nogc_p(Insts, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% True when every block in `blocks[b..nb)` is completely GC-free (no safepoints, allocs, or GC calls).
% local
% -spec xa_air_opt_l_dp_fn_nogc_p(list(), integer(), integer()) -> any().
xa_air_opt_l_dp_fn_nogc_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            case al_truthy(xa_air_opt_l_dp_blk_nogc_p(Insts, 0, al_len(Insts))) of
                true -> xa_air_opt_l_dp_fn_nogc_p(Blocks, al_wrap((B + 1)), Nb);
                false -> nil
            end
    end.

%% Strips mutable CSE maps from `st`; keeps pure `ptr-m`/`add-m` across `idom`/loops in GC-free `no-tc` functions
%% and preserves immutable `s104:`/`ref:`/`vl:` facts across all dominator merges.
% local
xa_air_opt_l_dp_pure_st(St, NogcNotcP) ->
    Pm = al_at(St, 4),
    Am = al_at(St, 5),
    Pm1 = case al_truthy(NogcNotcP) of
        true -> Pm;
        false -> case (al_len(Pm) =:= 0) of
            true -> Pm;
            false -> xa_air_opt_dp_keep_ptr_inv2(Pm)
        end
    end,
    Am1 = case al_truthy(NogcNotcP) of
        true -> Am;
        false -> case (al_len(Am) =:= 0) of
            true -> Am;
            false -> xa_air_opt_dp_keep_vl(Am)
        end
    end,
    al_vec([
        al_at(St, 0),
        al_at(St, 1),
        al_at(St, 2),
        al_at(St, 3),
        Pm1,
        Am1,
        al_at(St, 6),
        al_at(St, 7)
    ]).

%% True when `opnd` is an `i64` SSA variable or signed 64-bit integer immediate.
xa_air_opt_l_dp_i64_op_p(Opnd, Valtbl) ->
    Tg = xa_air_v_op_tag(Opnd),
    case (Tg =:= 'imm-i') of
        true -> xa_air_opt_kb_word_p(xa_air_v_op_arg1(Opnd));
        false -> case (Tg =:= var) of
            true -> xa_air_v_type_is_p(xa_air_v_val_type(xa_air_v_op_arg1(Opnd), Valtbl), "i64");
            false -> nil
        end
    end.

%% Signed interval `(lo . hi)` (nil = unbounded) for an `i64` operand under `srng`, else nil.
xa_air_opt_l_dp_op_srng(Opnd, Srng) ->
    Tg = xa_air_v_op_tag(Opnd),
    case (Tg =:= 'imm-i') of
        true -> K = xa_air_v_op_arg1(Opnd),
        case al_truthy(xa_air_opt_kb_word_p(K)) of
            true -> al_cons(K, K);
            false -> nil
        end;
        false -> case (Tg =:= var) of
            true -> maps:get(xa_air_v_op_arg1(Opnd), Srng, nil);
            false -> nil
        end
    end.

%% Intersects `[nlo, nhi]` into `srng[vn]` (ignoring contradictory intervals where `lo > hi` and skipping no-op puts).
xa_air_opt_l_dp_srng_tighten(Srng, Vn, Nlo, Nhi) ->
    case ((Nlo =:= nil orelse Nlo =:= []) andalso (Nhi =:= nil orelse Nhi =:= [])) of
        true -> Srng;
        false ->
            Old = maps:get(Vn, Srng, nil),
            Olo = case (Old =:= nil orelse Old =:= []) of
                true -> nil;
                false -> al_car(Old)
            end,
            Ohi = case (Old =:= nil orelse Old =:= []) of
                true -> nil;
                false -> al_cdr(Old)
            end,
            Lo = case (Olo =:= nil orelse Olo =:= []) of
                true -> Nlo;
                false -> case (Nlo =:= nil orelse Nlo =:= []) of
                    true -> Olo;
                    false -> case (Nlo > Olo) of
                        true -> Nlo;
                        false -> Olo
                    end
                end
            end,
            Hi = case (Ohi =:= nil orelse Ohi =:= []) of
                true -> Nhi;
                false -> case (Nhi =:= nil orelse Nhi =:= []) of
                    true -> Ohi;
                    false -> case (Nhi < Ohi) of
                        true -> Nhi;
                        false -> Ohi
                    end
                end
            end,
            case ((not (Lo =:= nil orelse Lo =:= [])) andalso
                (not (Hi =:= nil orelse Hi =:= [])) andalso
                (Lo > Hi)) of
                true -> Srng;
                false -> case ((not (Old =:= nil orelse Old =:= [])) andalso (Lo =:= Olo) andalso (Hi =:= Ohi)) of
                    true -> Srng;
                    false -> al_put(Srng, Vn, al_cons(Lo, Hi))
                end
            end
    end.

%% Wrapping-safe signed interval shift by constant `delta` (`var + delta` on 64-bit signed i64).
%% Pre-checks operand bounds before adding so intermediate sums never exceed signed 64-bit range.
% local
xa_air_opt_l_dp_srng_shift(Old, Delta) ->
    case ((Old =:= nil orelse Old =:= []) orelse (not al_truthy(xa_air_opt_kb_word_p(Delta)))) of
        true -> nil;
        false ->
            Olo = al_car(Old),
            Ohi = al_cdr(Old),
            case (((not (Olo =:= nil orelse Olo =:= [])) andalso (not al_truthy(xa_air_opt_kb_word_p(Olo)))) orelse
                ((not (Ohi =:= nil orelse Ohi =:= [])) andalso (not al_truthy(xa_air_opt_kb_word_p(Ohi)))) orelse
                ((not (Olo =:= nil orelse Olo =:= [])) andalso
                    (not (Ohi =:= nil orelse Ohi =:= [])) andalso
                    (Olo > Ohi))) of
                true -> nil;
                false -> case (Delta == 0) of
                    true -> Old;
                    false -> case (Delta < 0) of
                        true -> case ((not (Olo =:= nil orelse Olo =:= [])) andalso (Olo >= (-9223372036854775808 - Delta))) of
                            true ->
                                Lo = (Olo + Delta),
                                Hi = case (Ohi =:= nil orelse Ohi =:= []) of
                                    true -> (9223372036854775807 + Delta);
                                    false -> (Ohi + Delta)
                                end,
                                case (Lo =< Hi) of
                                    true -> al_cons(Lo, Hi);
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> case ((not (Ohi =:= nil orelse Ohi =:= [])) andalso (Ohi =< (9223372036854775807 - Delta))) of
                            true ->
                                Lo_1 = case (Olo =:= nil orelse Olo =:= []) of
                                    true -> (-9223372036854775808 + Delta);
                                    false -> (Olo + Delta)
                                end,
                                Hi_1 = (Ohi + Delta),
                                case (Lo_1 =< Hi_1) of
                                    true -> al_cons(Lo_1, Hi_1);
                                    false -> nil
                                end;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Updates `srng` for one `i64`-producing instruction (`l.add`/`l.sub`/`l.and`/`l.zext`/`l.shl`/`l.shr`/`l.ctz`/`l.clz`/`l.popcnt`).
xa_air_opt_l_dp_srng_inst(D0, Op, Args, Valtbl, Srng) ->
    C2 = case ((al_len(Op) >= 5) andalso (al_at(Op, 0) =:= 108) andalso (al_at(Op, 1) =:= 46)) of
        true -> al_at(Op, 2);
        false -> 0
    end,
    case (not ((C2 =:= 97) orelse
        (C2 =:= 115) orelse
        (C2 =:= 122) orelse
        (C2 =:= 99) orelse
        (C2 =:= 112) orelse
        (C2 =:= 110) orelse
        (C2 =:= 118))) of
        true -> Srng;
        false -> case (Op =:= "l.val.bits") of
            true -> case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                true ->
                    Vn = xa_air_v_op_arg1(al_car(Args)),
                    Fs = xa_air_v_val_facts(Vn, Valtbl),
                    Rg = case al_truthy(xa_air_v_has_fact_p(Fs, "fix")) of
                        true -> xa_air_opt_kb_param_rng(Fs);
                        false -> nil
                    end,
                    case ((not (Rg =:= nil orelse Rg =:= [])) andalso
                        ((al_car(Rg) * 8) >= -9223372036854775808) andalso
                        ((al_cdr(Rg) * 8) =< 9223372036854775807)) of
                        true -> al_put(Srng, D0, al_cons((al_car(Rg) * 8), (al_cdr(Rg) * 8)));
                        false -> Srng
                    end;
                false -> Srng
            end;
            false -> case ((Op =:= "l.ctz") orelse (Op =:= "l.clz") orelse (Op =:= "l.popcnt")) of
                true -> al_put(Srng, D0, al_cons(0, 64));
                false -> case ((Op =:= "l.neg") andalso (is_list(Args) andalso Args =/= [])) of
                    true -> Old = xa_air_opt_l_dp_op_srng(al_car(Args), Srng),
                    case ((not (Old =:= nil orelse Old =:= [])) andalso
                        (not al_null(al_car(Old))) andalso
                        (not al_null(al_cdr(Old))) andalso
                        (al_car(Old) > -9223372036854775808)) of
                        true -> al_put(Srng, D0, al_cons((0 - al_cdr(Old)), (0 - al_car(Old))));
                        false -> Srng
                    end;
                    false -> case (not ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args)))) of
                        true -> Srng;
                        false -> case ((Op =:= "l.add") orelse (Op =:= "l.sub")) of
                            true -> A = al_car(Args),
                            B = al_nth(1, Args),
                            SubP = (Op =:= "l.sub"),
                            Ta = xa_air_v_op_tag(A),
                            Tb = xa_air_v_op_tag(B),
                            case ((Ta =:= 'imm-i') andalso
                                (Tb =:= 'imm-i') andalso
                                al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(A))) andalso
                                al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(B)))) of
                                true -> V = xa_air_opt_kb_wrap(
                                    case al_truthy(SubP) of
                                        true -> (xa_air_v_op_arg1(A) - xa_air_v_op_arg1(B));
                                        false -> (xa_air_v_op_arg1(A) + xa_air_v_op_arg1(B))
                                    end
                                ),
                                al_put(Srng, D0, al_cons(V, V));
                                false -> case ((Ta =:= var) andalso
                                    (Tb =:= 'imm-i') andalso
                                    al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(B)))) of
                                    true -> K = xa_air_v_op_arg1(B),
                                    R = case (al_truthy(SubP) andalso (K == -9223372036854775808)) of
                                        true -> nil;
                                        false ->
                                            xa_air_opt_l_dp_srng_shift(
                                                maps:get(xa_air_v_op_arg1(A), Srng, nil),
                                                case al_truthy(SubP) of
                                                    true -> (0 - K);
                                                    false -> K
                                                end
                                            )
                                    end,
                                    case (R =:= nil orelse R =:= []) of
                                        true -> Srng;
                                        false -> al_put(Srng, D0, R)
                                    end;
                                    false -> case ((not al_truthy(SubP)) andalso
                                        (Tb =:= var) andalso
                                        (Ta =:= 'imm-i') andalso
                                        al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(A)))) of
                                        true -> R_1 = xa_air_opt_l_dp_srng_shift(maps:get(xa_air_v_op_arg1(B), Srng, nil), xa_air_v_op_arg1(A)),
                                        case (R_1 =:= nil orelse R_1 =:= []) of
                                            true -> Srng;
                                            false -> al_put(Srng, D0, R_1)
                                        end;
                                        false -> case ((Ta =:= var) andalso (Tb =:= var)) of
                                            true -> R_2 = xa_air_opt_l_dp_srng_binop(
                                                SubP,
                                                maps:get(xa_air_v_op_arg1(A), Srng, nil),
                                                maps:get(xa_air_v_op_arg1(B), Srng, nil)
                                            ),
                                            case (R_2 =:= nil orelse R_2 =:= []) of
                                                true -> Srng;
                                                false -> al_put(Srng, D0, R_2)
                                            end;
                                            false -> Srng
                                        end
                                    end
                                end
                            end;
                            false -> case (Op =:= "l.and") of
                                true -> A_1 = al_car(Args),
                                B_1 = al_nth(1, Args),
                                K_1 = case ((xa_air_v_op_tag(B_1) =:= 'imm-i') andalso
                                    al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(B_1))) andalso
                                    (xa_air_v_op_arg1(B_1) >= 0)) of
                                    true -> xa_air_v_op_arg1(B_1);
                                    false -> case ((xa_air_v_op_tag(A_1) =:= 'imm-i') andalso
                                        al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(A_1))) andalso
                                        (xa_air_v_op_arg1(A_1) >= 0)) of
                                        true -> xa_air_v_op_arg1(A_1);
                                        false -> nil
                                    end
                                end,
                                case (K_1 =:= nil orelse K_1 =:= []) of
                                    true -> Srng;
                                    false -> al_put(Srng, D0, al_cons(0, K_1))
                                end;
                                false -> case (Op =:= "l.zext") of
                                    true -> W = xa_air_opt_kb_width(xa_air_v_op_type(al_nth(1, Args), Valtbl)),
                                    case (W > 0) of
                                        true -> al_put(Srng, D0, al_cons(0, (xa_air_opt_kb_pow2(W) - 1)));
                                        false -> Srng
                                    end;
                                    false -> case (Op =:= "l.sext") of
                                        true -> W_1 = xa_air_opt_kb_width(xa_air_v_op_type(al_nth(1, Args), Valtbl)),
                                        case (W_1 > 0) of
                                            true ->
                                                H = xa_air_opt_kb_pow2(al_wrap((W_1 - 1))),
                                                al_put(Srng, D0, al_cons((0 - H), (H - 1)));
                                            false -> Srng
                                        end;
                                        false -> case ((Op =:= "l.shl") andalso
                                            (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                                            (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                                            al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(al_nth(1, Args))))) of
                                            true -> K_2 = xa_air_opt_kb_shcount(xa_air_v_op_arg1(al_nth(1, Args))),
                                            Old_1 = maps:get(xa_air_v_op_arg1(al_car(Args)), Srng, nil),
                                            case ((not (Old_1 =:= nil orelse Old_1 =:= [])) andalso
                                                (not al_null(al_car(Old_1))) andalso
                                                (not al_null(al_cdr(Old_1))) andalso
                                                (K_2 =< 62)) of
                                                true ->
                                                    P2 = xa_air_opt_kb_pow2(K_2),
                                                    Lo = (al_car(Old_1) * P2),
                                                    Hi = (al_cdr(Old_1) * P2),
                                                    case ((Lo >= -9223372036854775808) andalso (Hi =< 9223372036854775807)) of
                                                        true -> al_put(Srng, D0, al_cons(Lo, Hi));
                                                        false -> Srng
                                                    end;
                                                false -> Srng
                                            end;
                                            false -> case ((Op =:= "l.sar") andalso
                                                (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                                                al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(al_nth(1, Args))))) of
                                                true -> K_3 = xa_air_opt_kb_shcount(xa_air_v_op_arg1(al_nth(1, Args))),
                                                Old_2 = xa_air_opt_l_dp_op_srng(al_car(Args), Srng),
                                                Lo0 = case ((not (Old_2 =:= nil orelse Old_2 =:= [])) andalso (not al_null(al_car(Old_2)))) of
                                                    true -> al_car(Old_2);
                                                    false -> -9223372036854775808
                                                end,
                                                Hi0 = case ((not (Old_2 =:= nil orelse Old_2 =:= [])) andalso (not al_null(al_cdr(Old_2)))) of
                                                    true -> al_cdr(Old_2);
                                                    false -> 9223372036854775807
                                                end,
                                                al_put(Srng, D0, al_cons(xa_air_dp_sar_exact(Lo0, K_3), xa_air_dp_sar_exact(Hi0, K_3)));
                                                false -> case ((Op =:= "l.shr") andalso
                                                    (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                                                    al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(al_nth(1, Args))))) of
                                                    true -> K_4 = xa_air_opt_kb_shcount(xa_air_v_op_arg1(al_nth(1, Args))),
                                                    case (K_4 >= 1) of
                                                        true ->
                                                            Old_3 = xa_air_opt_l_dp_op_srng(al_car(Args), Srng),
                                                            Nn = ((not (Old_3 =:= nil orelse Old_3 =:= [])) andalso
                                                                (not al_null(al_car(Old_3))) andalso
                                                                (al_car(Old_3) >= 0)),
                                                            Nlo = case al_truthy(Nn) of
                                                                true -> xa_air_opt_kb_shr(al_car(Old_3), K_4);
                                                                false -> 0
                                                            end,
                                                            Nhi = case (al_truthy(Nn) andalso (not al_null(al_cdr(Old_3)))) of
                                                                true -> xa_air_opt_kb_shr(al_cdr(Old_3), K_4);
                                                                false -> (xa_air_opt_kb_pow2(al_wrap((64 - K_4))) - 1)
                                                            end,
                                                            al_put(Srng, D0, al_cons(Nlo, Nhi));
                                                        false -> Srng
                                                    end;
                                                    false -> Srng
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

%% Evaluates an `i64` comparison `op` on intervals `ra`/`rb`; returns `'true`, `'false`, or nil.
xa_air_opt_l_dp_eval_srng_cmp(Op, A, B, Srng) ->
    Ra = xa_air_opt_l_dp_op_srng(A, Srng),
    Rb = xa_air_opt_l_dp_op_srng(B, Srng),
    case ((Ra =:= nil orelse Ra =:= []) andalso (Rb =:= nil orelse Rb =:= [])) of
        true -> nil;
        false ->
            Alo = case (Ra =:= nil orelse Ra =:= []) of
                true -> nil;
                false -> al_car(Ra)
            end,
            Ahi = case (Ra =:= nil orelse Ra =:= []) of
                true -> nil;
                false -> al_cdr(Ra)
            end,
            Blo = case (Rb =:= nil orelse Rb =:= []) of
                true -> nil;
                false -> al_car(Rb)
            end,
            Bhi = case (Rb =:= nil orelse Rb =:= []) of
                true -> nil;
                false -> al_cdr(Rb)
            end,
            Nn = ((not (Alo =:= nil orelse Alo =:= [])) andalso
                (Alo >= 0) andalso
                (not (Blo =:= nil orelse Blo =:= [])) andalso
                (Blo >= 0)),
            Sop = case (al_truthy(Nn) andalso (Op =:= "l.ult")) of
                true -> "l.lt";
                false -> case (al_truthy(Nn) andalso (Op =:= "l.ule")) of
                    true -> "l.le";
                    false -> case (al_truthy(Nn) andalso (Op =:= "l.ugt")) of
                        true -> "l.gt";
                        false -> case (al_truthy(Nn) andalso (Op =:= "l.uge")) of
                            true -> "l.ge";
                            false -> Op
                        end
                    end
                end
            end,
            case (Sop =:= "l.lt") of
                true -> case ((not (Ahi =:= nil orelse Ahi =:= [])) andalso
                    (not (Blo =:= nil orelse Blo =:= [])) andalso
                    (Ahi < Blo)) of
                    true -> '$alien:sym:true';
                    false -> case ((not (Alo =:= nil orelse Alo =:= [])) andalso
                        (not (Bhi =:= nil orelse Bhi =:= [])) andalso
                        (Alo >= Bhi)) of
                        true -> '$alien:sym:false';
                        false -> nil
                    end
                end;
                false -> case (Sop =:= "l.le") of
                    true -> case ((not (Ahi =:= nil orelse Ahi =:= [])) andalso
                        (not (Blo =:= nil orelse Blo =:= [])) andalso
                        (Ahi =< Blo)) of
                        true -> '$alien:sym:true';
                        false -> case ((not (Alo =:= nil orelse Alo =:= [])) andalso
                            (not (Bhi =:= nil orelse Bhi =:= [])) andalso
                            (Alo > Bhi)) of
                            true -> '$alien:sym:false';
                            false -> nil
                        end
                    end;
                    false -> case (Sop =:= "l.gt") of
                        true -> case ((not (Alo =:= nil orelse Alo =:= [])) andalso
                            (not (Bhi =:= nil orelse Bhi =:= [])) andalso
                            (Alo > Bhi)) of
                            true -> '$alien:sym:true';
                            false -> case ((not (Ahi =:= nil orelse Ahi =:= [])) andalso
                                (not (Blo =:= nil orelse Blo =:= [])) andalso
                                (Ahi =< Blo)) of
                                true -> '$alien:sym:false';
                                false -> nil
                            end
                        end;
                        false -> case (Sop =:= "l.ge") of
                            true -> case ((not (Alo =:= nil orelse Alo =:= [])) andalso
                                (not (Bhi =:= nil orelse Bhi =:= [])) andalso
                                (Alo >= Bhi)) of
                                true -> '$alien:sym:true';
                                false -> case ((not (Ahi =:= nil orelse Ahi =:= [])) andalso
                                    (not (Blo =:= nil orelse Blo =:= [])) andalso
                                    (Ahi < Blo)) of
                                    true -> '$alien:sym:false';
                                    false -> nil
                                end
                            end;
                            false -> case ((Sop =:= "l.eq") orelse (Sop =:= "l.ne")) of
                                true -> Eqp = (Sop =:= "l.eq"),
                                case ((not (Alo =:= nil orelse Alo =:= [])) andalso
                                    (not (Ahi =:= nil orelse Ahi =:= [])) andalso
                                    (not (Blo =:= nil orelse Blo =:= [])) andalso
                                    (not (Bhi =:= nil orelse Bhi =:= [])) andalso
                                    (Alo == Ahi) andalso
                                    (Blo == Bhi) andalso
                                    (Alo == Blo)) of
                                    true -> case al_truthy(Eqp) of
                                        true -> '$alien:sym:true';
                                        false -> '$alien:sym:false'
                                    end;
                                    false -> case (((not (Ahi =:= nil orelse Ahi =:= [])) andalso
                                            (not (Blo =:= nil orelse Blo =:= [])) andalso
                                            (Ahi < Blo)) orelse
                                        ((not (Bhi =:= nil orelse Bhi =:= [])) andalso
                                            (not (Alo =:= nil orelse Alo =:= [])) andalso
                                            (Bhi < Alo))) of
                                        true -> case al_truthy(Eqp) of
                                            true -> '$alien:sym:false';
                                            false -> '$alien:sym:true'
                                        end;
                                        false -> nil
                                    end
                                end;
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Logical negation of a comparison opcode string for false-edge refinement.
xa_air_opt_l_dp_neg_cmp(Op) ->
    case (Op =:= "l.lt") of
        true -> "l.ge";
        false -> case (Op =:= "l.ge") of
            true -> "l.lt";
            false -> case (Op =:= "l.le") of
                true -> "l.gt";
                false -> case (Op =:= "l.gt") of
                    true -> "l.le";
                    false -> case (Op =:= "l.ult") of
                        true -> "l.uge";
                        false -> case (Op =:= "l.uge") of
                            true -> "l.ult";
                            false -> case (Op =:= "l.ule") of
                                true -> "l.ugt";
                                false -> case (Op =:= "l.ugt") of
                                    true -> "l.ule";
                                    false -> case (Op =:= "l.eq") of
                                        true -> "l.ne";
                                        false -> case (Op =:= "l.ne") of
                                            true -> "l.eq";
                                            false -> ""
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

%% Refines `srng` from an `i64` comparison `(op a b)` holding with polarity `pol`.
xa_air_opt_l_dp_srng_edge(Cinfo, Pol, Valtbl, Srng) ->
    A = al_nth(1, Cinfo),
    B = al_nth(2, Cinfo),
    Ra = xa_air_opt_l_dp_op_srng(A, Srng),
    Rb = xa_air_opt_l_dp_op_srng(B, Srng),
    case (((Ra =:= nil orelse Ra =:= []) andalso (Rb =:= nil orelse Rb =:= [])) orelse
        (not (al_truthy(xa_air_opt_l_dp_i64_op_p(A, Valtbl)) andalso
            al_truthy(xa_air_opt_l_dp_i64_op_p(B, Valtbl))))) of
        true -> Srng;
        false ->
            Op0 = al_car(Cinfo),
            Op = case al_truthy(Pol) of
                true -> Op0;
                false -> xa_air_opt_l_dp_neg_cmp(Op0)
            end,
            Av = case ((xa_air_v_op_tag(A) =:= var) andalso
                al_truthy(xa_air_opt_l_dp_plain_i64_p(xa_air_v_op_arg1(A), Valtbl))) of
                true -> xa_air_v_op_arg1(A);
                false -> nil
            end,
            Bv = case ((xa_air_v_op_tag(B) =:= var) andalso
                al_truthy(xa_air_opt_l_dp_plain_i64_p(xa_air_v_op_arg1(B), Valtbl))) of
                true -> xa_air_v_op_arg1(B);
                false -> nil
            end,
            Alo = case (Ra =:= nil orelse Ra =:= []) of
                true -> nil;
                false -> al_car(Ra)
            end,
            Ahi = case (Ra =:= nil orelse Ra =:= []) of
                true -> nil;
                false -> al_cdr(Ra)
            end,
            Blo = case (Rb =:= nil orelse Rb =:= []) of
                true -> nil;
                false -> al_car(Rb)
            end,
            Bhi = case (Rb =:= nil orelse Rb =:= []) of
                true -> nil;
                false -> al_cdr(Rb)
            end,
            case (Op =:= "l.lt") of
                true -> S1 = case (al_truthy(Av) andalso
                    (not (Bhi =:= nil orelse Bhi =:= [])) andalso
                    (Bhi > -9223372036854775808)) of
                    true -> xa_air_opt_l_dp_srng_tighten(Srng, Av, nil, (Bhi - 1));
                    false -> Srng
                end,
                case (al_truthy(Bv) andalso
                    (not (Alo =:= nil orelse Alo =:= [])) andalso
                    (Alo < 9223372036854775807)) of
                    true -> xa_air_opt_l_dp_srng_tighten(S1, Bv, (Alo + 1), nil);
                    false -> S1
                end;
                false -> case (Op =:= "l.le") of
                    true -> S1_1 = case (al_truthy(Av) andalso (not (Bhi =:= nil orelse Bhi =:= []))) of
                        true -> xa_air_opt_l_dp_srng_tighten(Srng, Av, nil, Bhi);
                        false -> Srng
                    end,
                    case (al_truthy(Bv) andalso (not (Alo =:= nil orelse Alo =:= []))) of
                        true -> xa_air_opt_l_dp_srng_tighten(S1_1, Bv, Alo, nil);
                        false -> S1_1
                    end;
                    false -> case (Op =:= "l.gt") of
                        true -> xa_air_opt_l_dp_srng_edge(["l.lt", B, A], true, Valtbl, Srng);
                        false -> case (Op =:= "l.ge") of
                            true -> xa_air_opt_l_dp_srng_edge(["l.le", B, A], true, Valtbl, Srng);
                            false -> case (Op =:= "l.ult") of
                                true -> S1_2 = case (al_truthy(Av) andalso
                                    (not (Blo =:= nil orelse Blo =:= [])) andalso
                                    (Blo >= 0) andalso
                                    (not (Bhi =:= nil orelse Bhi =:= [])) andalso
                                    (Bhi >= 1) andalso
                                    (Bhi =< 9223372036854775807)) of
                                    true -> xa_air_opt_l_dp_srng_tighten(Srng, Av, 0, (Bhi - 1));
                                    false -> Srng
                                end,
                                case (al_truthy(Bv) andalso
                                    (not (Alo =:= nil orelse Alo =:= [])) andalso
                                    (Alo >= 0) andalso
                                    (not (Blo =:= nil orelse Blo =:= [])) andalso
                                    (Blo >= 0) andalso
                                    (Alo < 9223372036854775807)) of
                                    true -> xa_air_opt_l_dp_srng_tighten(S1_2, Bv, (Alo + 1), nil);
                                    false -> S1_2
                                end;
                                false -> case (Op =:= "l.ule") of
                                    true -> S1_3 = case (al_truthy(Av) andalso
                                        (not (Blo =:= nil orelse Blo =:= [])) andalso
                                        (Blo >= 0) andalso
                                        (not (Bhi =:= nil orelse Bhi =:= [])) andalso
                                        (Bhi >= 0) andalso
                                        (Bhi =< 9223372036854775807)) of
                                        true -> xa_air_opt_l_dp_srng_tighten(Srng, Av, 0, Bhi);
                                        false -> Srng
                                    end,
                                    case (al_truthy(Bv) andalso
                                        (not (Alo =:= nil orelse Alo =:= [])) andalso
                                        (Alo >= 0) andalso
                                        (not (Blo =:= nil orelse Blo =:= [])) andalso
                                        (Blo >= 0)) of
                                        true -> xa_air_opt_l_dp_srng_tighten(S1_3, Bv, Alo, nil);
                                        false -> S1_3
                                    end;
                                    false -> case (Op =:= "l.ugt") of
                                        true -> S1_4 = case (al_truthy(Bv) andalso
                                            (not (Alo =:= nil orelse Alo =:= [])) andalso
                                            (Alo >= 0) andalso
                                            (not (Ahi =:= nil orelse Ahi =:= [])) andalso
                                            (Ahi >= 1) andalso
                                            (Ahi =< 9223372036854775807)) of
                                            true -> xa_air_opt_l_dp_srng_tighten(Srng, Bv, 0, (Ahi - 1));
                                            false -> Srng
                                        end,
                                        case (al_truthy(Av) andalso
                                            (not (Alo =:= nil orelse Alo =:= [])) andalso
                                            (Alo >= 0) andalso
                                            (not (Blo =:= nil orelse Blo =:= [])) andalso
                                            (Blo >= 0) andalso
                                            (Blo < 9223372036854775807)) of
                                            true -> xa_air_opt_l_dp_srng_tighten(S1_4, Av, (Blo + 1), nil);
                                            false -> S1_4
                                        end;
                                        false -> case (Op =:= "l.uge") of
                                            true -> S1_5 = case (al_truthy(Bv) andalso
                                                (not (Alo =:= nil orelse Alo =:= [])) andalso
                                                (Alo >= 0) andalso
                                                (not (Ahi =:= nil orelse Ahi =:= [])) andalso
                                                (Ahi >= 0) andalso
                                                (Ahi =< 9223372036854775807)) of
                                                true -> xa_air_opt_l_dp_srng_tighten(Srng, Bv, 0, Ahi);
                                                false -> Srng
                                            end,
                                            case (al_truthy(Av) andalso
                                                (not (Alo =:= nil orelse Alo =:= [])) andalso
                                                (Alo >= 0) andalso
                                                (not (Blo =:= nil orelse Blo =:= [])) andalso
                                                (Blo >= 0)) of
                                                true -> xa_air_opt_l_dp_srng_tighten(S1_5, Av, Blo, nil);
                                                false -> S1_5
                                            end;
                                            false -> case (Op =:= "l.eq") of
                                                true -> S1_6 = case (al_truthy(Av) andalso (not (Rb =:= nil orelse Rb =:= []))) of
                                                    true -> xa_air_opt_l_dp_srng_tighten(Srng, Av, Blo, Bhi);
                                                    false -> Srng
                                                end,
                                                case (al_truthy(Bv) andalso (not (Ra =:= nil orelse Ra =:= []))) of
                                                    true -> xa_air_opt_l_dp_srng_tighten(S1_6, Bv, Alo, Ahi);
                                                    false -> S1_6
                                                end;
                                                false -> Srng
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

%% Key for pure `l.add`/`l.sub` of an `i64` var and an integer immediate, normalized to `delta:var`.
% local
xa_air_opt_l_dp_sub_key(Args) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
        (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i')) of
        true ->
            K = xa_air_v_op_arg1(al_nth(1, Args)),
            case (al_truthy(xa_air_opt_kb_word_p(K)) andalso (K > -9223372036854775808)) of
                true -> (al_str((0 - K)) ++ ":" ++ xa_air_v_op_arg1(al_car(Args)));
                false -> nil
            end;
        false -> nil
    end.

%% True when every predecessor of `tid` in `ps` is either `from-b` or dominated by `tid` (backedge).
% local
xa_air_opt_l_dp_all_entry_or_be_p(Ps, FromB, Tid, Idom) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case ((al_car(Ps) =:= FromB) orelse al_truthy(xa_air_v_dom_p(Tid, al_car(Ps), Idom))) of
            true -> xa_air_opt_l_dp_all_entry_or_be_p(al_cdr(Ps), FromB, Tid, Idom);
            false -> nil
        end
    end.

%% True when `from-b -> tid` is the unique non-backedge entry into natural loop header `tid`.
xa_air_opt_l_dp_loop_entry_p(FromB, Tid, PredsM, Idom) ->
    case (maps:get(Tid, Idom, nil) =:= FromB) of
        true ->
            begin
                Ps = maps:get(Tid, PredsM, nil),
                case (is_list(Ps) andalso Ps =/= []) of
                    true ->
                        case (not al_truthy(xa_air_v_dom_p(Tid, FromB, Idom))) of
                            true ->
                                xa_air_opt_l_dp_all_entry_or_be_p(Ps, FromB, Tid, Idom);
                            false -> nil
                        end;
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Walks instructions i..n-1 of one block updating local state `st = #(lsubst ubnd zext32 add1 ptr-m add-m cmp-m srng)`
%% and global CSE map `gsubst`. Returns `(new-insts st1 gsubst1 chg)`.
% -spec xa_air_opt_l_dp_insts(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_dp_insts(Insts, I, N, St, Gsubst, Valtbl, NoTcP, Blocks, Shl3Bad, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Insts
                end,
                St,
                Gsubst,
                Chg,
                Shl3Bad
            ];
        false ->
            Lsubst = al_at(St, 0),
            Ubnd = al_at(St, 1),
            Zext32 = al_at(St, 2),
            Add1 = al_at(St, 3),
            PtrM = al_at(St, 4),
            AddM = al_at(St, 5),
            CmpM = al_at(St, 6),
            Srng = al_at(St, 7),
            Orig = al_at(Insts, I),
            Ins = xa_air_opt_l_dp_subst_inst(Orig, Gsubst, Lsubst),
            SubChg = case Chg of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not (Orig =:= Ins))
            end,
            Dsts = xa_air_inst_dsts(Ins),
            One = ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))),
            D0 = case al_truthy(One) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            Dty0 = case al_truthy(One) of
                true -> xa_air_v_param_type(al_car(Dsts));
                false -> ""
            end,
            Dty = case is_list(Dty0) of
                true -> Dty0;
                false -> al_str(Dty0)
            end,
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Args = xa_air_inst_args(Ins),
            Attrs = xa_air_inst_attrs(Ins),
            Facts = xa_air_inst_facts(Ins),
            HasPtr = (al_len(PtrM) > 0),
            HasAdd = (al_len(AddM) > 0),
            KeepPtr = case (al_truthy(HasPtr) orelse al_truthy(HasAdd)) of
                true -> xa_air_opt_l_dp_noncall_nogc_p(Op, Attrs);
                false -> true
            end,
            KeepAdd = case KeepPtr of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case al_truthy(NoTcP) of true -> xa_air_opt_l_dp_nogc_call_p(Op, Attrs); false -> nil end
            end,
            PtrM0a = case ((not al_truthy(HasPtr)) orelse al_truthy(KeepPtr)) of
                true -> PtrM;
                false -> xa_air_opt_dp_keep_ptr_inv2(PtrM)
            end,
            RefSrc = case (al_truthy(One) andalso
                (Op =:= "h.refine") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                true -> xa_air_v_op_arg1(al_car(Args));
                false -> case (al_truthy(One) andalso
                    (Dty =:= "val") andalso
                    (Op =:= "call.rt") andalso
                    al_pairp(al_cdr(Args)) andalso
                    (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
                    al_truthy(begin
                        Rtn = xa_air_v_callee_name(Args),
                        case xa_air_opt_dp_len_pres_rt_p(Rtn) of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                (((Rtn =:= "rt_fbip_vec_set") orelse (Rtn =:= "rt_b_vec_set")) andalso
                                    maps:is_key(("s104:" ++ xa_air_opt_dp_ref_get(xa_air_v_op_arg1(al_nth(1, Args)), PtrM0a)), PtrM0a))
                        end
                    end)) of
                    true -> xa_air_v_op_arg1(al_nth(1, Args));
                    false -> nil
                end
            end,
            PtrM0 = case (RefSrc =:= nil orelse RefSrc =:= []) of
                true -> PtrM0a;
                false ->
                    P0 = al_put(PtrM0a, ("ref:" ++ D0), xa_air_opt_dp_ref_get(RefSrc, PtrM0a)),
                    Lb = case (Op =:= "h.refine") of
                        true -> maps:get(("lbv:" ++ RefSrc), PtrM0a, nil);
                        false -> nil
                    end,
                    case (Lb =:= nil orelse Lb =:= []) of
                        true -> P0;
                        false -> al_put(P0, ("lbv:" ++ D0), Lb)
                    end
            end,
            AddM0 = case ((not al_truthy(HasAdd)) orelse al_truthy(KeepAdd)) of
                true -> AddM;
                false -> xa_air_opt_dp_keep_vl(AddM)
            end,
            Srng1 = case (al_truthy(One) andalso (Dty =:= "i64")) of
                true -> xa_air_opt_l_dp_srng_inst(D0, Op, Args, Valtbl, Srng);
                false -> Srng
            end,
            DpEx = case (al_truthy(One) andalso (Dty =:= "i64")) of
                true -> xa_air_opt_dp_track_i64(D0, Op, Args, Valtbl, PtrM0, Srng1);
                false -> nil
            end,
            PtrM1a = case (DpEx =:= nil orelse DpEx =:= []) of
                true -> PtrM0;
                false -> al_car(DpEx)
            end,
            PtrM1 = case al_truthy(One) of
                true -> xa_air_opt_dp_track_rel(D0, Dty, Op, Args, Valtbl, PtrM1a);
                false -> PtrM1a
            end,
            Srng2 = case (DpEx =:= nil orelse DpEx =:= []) of
                true -> Srng1;
                false -> al_cdr(DpEx)
            end,
            Fsub = xa_air_opt_dp_fast_sub(One, Op, Dty, Args, Facts, Attrs, Valtbl, PtrM1, AddM0),
            KeepAcc = case al_truthy(Chg) of
                true -> al_cons(Ins, Acc);
                false -> case al_truthy(SubChg) of
                    true -> al_cons(Ins, xa_air_opt_gvn_prefix(Insts, 0, I, nil));
                    false -> nil
                end
            end,
            case (not (Fsub =:= nil orelse Fsub =:= [])) of
                true -> Ft = al_car(Fsub),
                Fv = al_cdr(Fsub),
                case (Ft =:= imm) of
                    true -> xa_air_opt_l_dp_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        al_vec([Lsubst, Ubnd, Zext32, Add1, PtrM1, AddM0, CmpM, al_put(Srng2, D0, al_cons(Fv, Fv))]),
                        al_put(Gsubst, D0, ['imm-i', Fv]),
                        Valtbl,
                        NoTcP,
                        Blocks,
                        Shl3Bad,
                        case al_truthy(Chg) of
                            true -> Acc;
                            false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                        end,
                        true
                    );
                    false -> case (Ft =:= hit) of
                        true -> xa_air_opt_l_dp_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            al_vec([Lsubst, Ubnd, Zext32, Add1, PtrM1, AddM0, CmpM, Srng2]),
                            al_put(Gsubst, D0, [var, Fv]),
                            Valtbl,
                            NoTcP,
                            Blocks,
                            Shl3Bad,
                            case al_truthy(Chg) of
                                true -> Acc;
                                false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                            end,
                            true
                        );
                        false -> xa_air_opt_l_dp_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            al_vec([Lsubst, Ubnd, Zext32, Add1, PtrM1, al_put(AddM0, Fv, D0), CmpM, Srng2]),
                            Gsubst,
                            Valtbl,
                            NoTcP,
                            Blocks,
                            Shl3Bad,
                            KeepAcc,
                            SubChg
                        )
                    end
                end;
                false -> case (al_truthy(One) andalso
                    (Op =:= "l.i64.to.ptr") andalso
                    (Dty =:= "ptr") andalso
                    (Facts =:= nil orelse Facts =:= []) andalso
                    (Attrs =:= nil orelse Attrs =:= []) andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                    true -> Pk = ("pfi:" ++ xa_air_v_op_arg1(al_car(Args))),
                    Hit = maps:get(Pk, PtrM1, nil),
                    case (not (Hit =:= nil orelse Hit =:= [])) of
                        true ->
                            xa_air_opt_l_dp_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                al_vec([Lsubst, Ubnd, Zext32, Add1, PtrM1, AddM0, CmpM, Srng]),
                                al_put(Gsubst, D0, [var, Hit]),
                                Valtbl,
                                NoTcP,
                                Blocks,
                                Shl3Bad,
                                case al_truthy(Chg) of
                                    true -> Acc;
                                    false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                                end,
                                true
                            );
                        false ->
                            xa_air_opt_l_dp_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                al_vec([Lsubst, Ubnd, Zext32, Add1, al_put(PtrM1, Pk, D0), AddM0, CmpM, Srng]),
                                Gsubst,
                                Valtbl,
                                NoTcP,
                                Blocks,
                                Shl3Bad,
                                KeepAcc,
                                SubChg
                            )
                    end;
                    false -> case (al_truthy(One) andalso
                        (Op =:= "l.ptr.add") andalso
                        (Dty =:= "ptr") andalso
                        (Facts =:= nil orelse Facts =:= []) andalso
                        (Attrs =:= nil orelse Attrs =:= [])) of
                        true -> Pk_1 = xa_air_opt_l_dp_ptr_key(Args),
                        Hit_1 = case (Pk_1 =:= nil orelse Pk_1 =:= []) of
                            true -> nil;
                            false -> maps:get(Pk_1, PtrM1, nil)
                        end,
                        case (not (Hit_1 =:= nil orelse Hit_1 =:= [])) of
                            true ->
                                xa_air_opt_l_dp_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    al_vec([Lsubst, Ubnd, Zext32, Add1, PtrM1, AddM0, CmpM, Srng]),
                                    al_put(Gsubst, D0, [var, Hit_1]),
                                    Valtbl,
                                    NoTcP,
                                    Blocks,
                                    Shl3Bad,
                                    case al_truthy(Chg) of
                                        true -> Acc;
                                        false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                                    end,
                                    true
                                );
                            false ->
                                xa_air_opt_l_dp_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    al_vec([
                                        Lsubst,
                                        Ubnd,
                                        Zext32,
                                        Add1,
                                        case (Pk_1 =:= nil orelse Pk_1 =:= []) of
                                            true -> PtrM1;
                                            false -> al_put(PtrM1, Pk_1, D0)
                                        end,
                                        AddM0,
                                        CmpM,
                                        Srng
                                    ]),
                                    Gsubst,
                                    Valtbl,
                                    NoTcP,
                                    Blocks,
                                    Shl3Bad,
                                    KeepAcc,
                                    SubChg
                                )
                        end;
                        false -> case (al_truthy(One) andalso
                            ((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
                            (Dty =:= "i64") andalso
                            (Facts =:= nil orelse Facts =:= []) andalso
                            (Attrs =:= nil orelse Attrs =:= [])) of
                            true -> Ak = case (Op =:= "l.add") of
                                true -> xa_air_opt_l_dp_add_key(Args);
                                false -> xa_air_opt_l_dp_sub_key(Args)
                            end,
                            Hit_2 = case (Ak =:= nil orelse Ak =:= []) of
                                true -> nil;
                                false -> maps:get(Ak, AddM0, nil)
                            end,
                            case (not (Hit_2 =:= nil orelse Hit_2 =:= [])) of
                                true ->
                                    xa_air_opt_l_dp_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        al_vec([Lsubst, Ubnd, Zext32, Add1, PtrM1, AddM0, CmpM, Srng2]),
                                        al_put(Gsubst, D0, [var, Hit_2]),
                                        Valtbl,
                                        NoTcP,
                                        Blocks,
                                        Shl3Bad,
                                        case al_truthy(Chg) of
                                            true -> Acc;
                                            false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                                        end,
                                        true
                                    );
                                false ->
                                    Am = case (Op =:= "l.add") of
                                        true -> xa_air_opt_l_dp_add_meta(D0, Args, Ubnd, Zext32, Add1);
                                        false -> al_cons(Ubnd, Add1)
                                    end,
                                    xa_air_opt_l_dp_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        al_vec([
                                            Lsubst,
                                            al_car(Am),
                                            Zext32,
                                            al_cdr(Am),
                                            PtrM1,
                                            case (Ak =:= nil orelse Ak =:= []) of
                                                true -> AddM0;
                                                false -> al_put(AddM0, Ak, D0)
                                            end,
                                            CmpM,
                                            Srng2
                                        ]),
                                        Gsubst,
                                        Valtbl,
                                        NoTcP,
                                        Blocks,
                                        Shl3Bad,
                                        KeepAcc,
                                        SubChg
                                    )
                            end;
                            false -> case (al_truthy(One) andalso
                                (Dty =:= "i64") andalso
                                al_truthy(xa_air_opt_l_dp_u32_op_p(Op, Args, Valtbl))) of
                                true -> xa_air_opt_l_dp_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    al_vec([Lsubst, Ubnd, al_put(Zext32, D0, true), Add1, PtrM1, AddM0, CmpM, Srng2]),
                                    Gsubst,
                                    Valtbl,
                                    NoTcP,
                                    Blocks,
                                    Shl3Bad,
                                    KeepAcc,
                                    SubChg
                                );
                                false -> case (al_truthy(One) andalso
                                    (Dty =:= "b1") andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    al_pairp(al_cdr(Args))) of
                                    true -> A0 = al_car(Args),
                                    A1 = al_nth(1, Args),
                                    UbHit = case (al_len(Ubnd) > 0) of
                                        true ->
                                            case ((Op =:= "l.ugt") orelse (Op =:= "l.ule")) of
                                                true ->
                                                    case (xa_air_v_op_tag(A0) =:= var) of
                                                        true ->
                                                            case (xa_air_v_op_tag(A1) =:= 'imm-i') of
                                                                true ->
                                                                    begin
                                                                        U = maps:get(xa_air_v_op_arg1(A0), Ubnd, nil),
                                                                        M = xa_air_v_op_arg1(A1),
                                                                        ((not (U =:= nil orelse U =:= [])) andalso
                                                                            is_number(M) andalso
                                                                            (not is_float(M)) andalso
                                                                            (M >= U))
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end,
                                    I64Cmp = case (not al_truthy(UbHit)) of
                                        true ->
                                            case al_truthy(xa_air_opt_l_sr_cmp_attrs_ok_p(Attrs)) of
                                                true ->
                                                    case al_truthy(xa_air_opt_l_cmp_op_p(Op)) of
                                                        true ->
                                                            case al_truthy(xa_air_opt_l_dp_i64_op_p(A0, Valtbl)) of
                                                                true ->
                                                                    xa_air_opt_l_dp_i64_op_p(A1, Valtbl);
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end,
                                    Sev0 = case (al_truthy(I64Cmp) andalso
                                        ((al_len(Srng) > 0) orelse
                                            ((xa_air_v_op_tag(A0) =:= 'imm-i') andalso (xa_air_v_op_tag(A1) =:= 'imm-i')))) of
                                        true -> xa_air_opt_l_dp_eval_srng_cmp(Op, A0, A1, Srng);
                                        false -> nil
                                    end,
                                    Sev = case (not (Sev0 =:= nil orelse Sev0 =:= [])) of
                                        true -> Sev0;
                                        false -> case (al_truthy(I64Cmp) andalso
                                            (Op =:= "l.ult") andalso
                                            al_truthy(xa_air_opt_dp_eval_rel_ult(A0, A1, PtrM1))) of
                                            true -> '$alien:sym:true';
                                            false -> case (al_truthy(I64Cmp) andalso
                                                (Op =:= "l.ult") andalso
                                                (al_len(Srng) > 0) andalso
                                                al_truthy(xa_air_dp_ult_nonneg_add_p(A0, A1, Srng, Blocks, Valtbl))) of
                                                true -> '$alien:sym:false';
                                                false -> nil
                                            end
                                        end
                                    end,
                                    Shl3P = case (al_truthy(UbHit) orelse (not (Sev =:= nil orelse Sev =:= []))) of
                                        true -> [Shl3Bad];
                                        false -> xa_air_opt_dp_cmp_shl3_lazy(Op, A0, A1, Attrs, PtrM1, Blocks, Shl3Bad)
                                    end,
                                    Shl3Bad1 = al_car(Shl3P),
                                    Shl3Rw = al_cdr(Shl3P),
                                    case al_truthy(UbHit) of
                                        true -> Truth = (Op =:= "l.ule"),
                                        Nins = xa_air_opt_l_b1_fold_inst(Dsts, xa_air_inst_src(Ins), Attrs, Truth),
                                        xa_air_opt_l_dp_insts(
                                            Insts,
                                            al_wrap((I + 1)),
                                            N,
                                            al_vec([Lsubst, Ubnd, Zext32, Add1, PtrM1, AddM0, al_put(CmpM, D0, al_cons(const, Truth)), Srng]),
                                            Gsubst,
                                            Valtbl,
                                            NoTcP,
                                            Blocks,
                                            Shl3Bad1,
                                            al_cons(Nins, case al_truthy(Chg) of
                                                true -> Acc;
                                                false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                                            end),
                                            true
                                        );
                                        false -> case (not (Sev =:= nil orelse Sev =:= [])) of
                                            true -> Truth_1 = (Sev =:= '$alien:sym:true'),
                                            Nins_1 = xa_air_opt_l_b1_fold_inst(Dsts, xa_air_inst_src(Ins), Attrs, Truth_1),
                                            xa_air_opt_l_dp_insts(
                                                Insts,
                                                al_wrap((I + 1)),
                                                N,
                                                al_vec([Lsubst, Ubnd, Zext32, Add1, PtrM1, AddM0, al_put(CmpM, D0, al_cons(const, Truth_1)), Srng]),
                                                Gsubst,
                                                Valtbl,
                                                NoTcP,
                                                Blocks,
                                                Shl3Bad1,
                                                al_cons(Nins_1, case al_truthy(Chg) of
                                                    true -> Acc;
                                                    false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                                                end),
                                                true
                                            );
                                            false -> case (not (Shl3Rw =:= nil orelse Shl3Rw =:= [])) of
                                                true -> Nins_2 = xa_air_mk_inst(
                                                    Dsts,
                                                    al_nth(0, Shl3Rw),
                                                    [al_nth(1, Shl3Rw), al_nth(2, Shl3Rw)],
                                                    Facts,
                                                    xa_air_inst_src(Ins),
                                                    nil
                                                ),
                                                xa_air_opt_l_dp_insts(
                                                    Insts,
                                                    al_wrap((I + 1)),
                                                    N,
                                                    al_vec([Lsubst, Ubnd, Zext32, Add1, PtrM1, AddM0, al_put(CmpM, D0, Shl3Rw), Srng]),
                                                    Gsubst,
                                                    Valtbl,
                                                    NoTcP,
                                                    Blocks,
                                                    Shl3Bad1,
                                                    al_cons(Nins_2, case al_truthy(Chg) of
                                                        true -> Acc;
                                                        false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                                                    end),
                                                    true
                                                );
                                                false -> case ((al_len(Add1) > 0) andalso
                                                    ((Op =:= "l.ge") orelse (Op =:= "l.lt")) andalso
                                                    (Attrs =:= nil orelse Attrs =:= []) andalso
                                                    (xa_air_v_op_tag(A1) =:= var) andalso
                                                    maps:is_key(xa_air_v_op_arg1(A1), Add1)) of
                                                    true -> Yv = maps:get(xa_air_v_op_arg1(A1), Add1, nil),
                                                    Nop = case (Op =:= "l.ge") of
                                                        true -> "l.gt";
                                                        false -> "l.le"
                                                    end,
                                                    Nins_3 = xa_air_mk_inst(Dsts, Nop, [A0, [var, Yv]], Facts, xa_air_inst_src(Ins), Attrs),
                                                    xa_air_opt_l_dp_insts(
                                                        Insts,
                                                        al_wrap((I + 1)),
                                                        N,
                                                        al_vec([Lsubst, Ubnd, Zext32, Add1, PtrM1, AddM0, al_put(CmpM, D0, [Nop, A0, [var, Yv]]), Srng]),
                                                        Gsubst,
                                                        Valtbl,
                                                        NoTcP,
                                                        Blocks,
                                                        Shl3Bad1,
                                                        al_cons(Nins_3, case al_truthy(Chg) of
                                                            true -> Acc;
                                                            false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                                                        end),
                                                        true
                                                    );
                                                    false -> case al_truthy(I64Cmp) of
                                                        true -> xa_air_opt_l_dp_insts(
                                                            Insts,
                                                            al_wrap((I + 1)),
                                                            N,
                                                            al_vec([Lsubst, Ubnd, Zext32, Add1, PtrM1, AddM0, al_put(CmpM, D0, [Op, A0, A1]), Srng]),
                                                            Gsubst,
                                                            Valtbl,
                                                            NoTcP,
                                                            Blocks,
                                                            Shl3Bad1,
                                                            KeepAcc,
                                                            SubChg
                                                        );
                                                        false -> St1 = case ((PtrM1 =:= PtrM) andalso (AddM0 =:= AddM) andalso (Srng2 =:= Srng)) of
                                                            true -> St;
                                                            false -> al_vec([Lsubst, Ubnd, Zext32, Add1, PtrM1, AddM0, CmpM, Srng2])
                                                        end,
                                                        xa_air_opt_l_dp_insts(
                                                            Insts,
                                                            al_wrap((I + 1)),
                                                            N,
                                                            St1,
                                                            Gsubst,
                                                            Valtbl,
                                                            NoTcP,
                                                            Blocks,
                                                            Shl3Bad1,
                                                            KeepAcc,
                                                            SubChg
                                                        )
                                                    end
                                                end
                                            end
                                        end
                                    end;
                                    false -> St1_1 = case ((PtrM1 =:= PtrM) andalso (AddM0 =:= AddM) andalso (Srng2 =:= Srng)) of
                                        true -> St;
                                        false -> al_vec([Lsubst, Ubnd, Zext32, Add1, PtrM1, AddM0, CmpM, Srng2])
                                    end,
                                    xa_air_opt_l_dp_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        St1_1,
                                        Gsubst,
                                        Valtbl,
                                        NoTcP,
                                        Blocks,
                                        Shl3Bad,
                                        KeepAcc,
                                        SubChg
                                    )
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Substitutes `(var from) -> rep` inside one `blk-ref` operand's edge arguments.
xa_air_opt_l_dp_subst_bref(Bref, From, Rep) ->
    case ((From =:= nil orelse From =:= []) orelse
        (not (xa_air_v_op_tag(Bref) =:= 'blk-ref')) orelse
        al_null(xa_air_v_op_arg2(Bref))) of
        true -> Bref;
        false ->
            Sm = al_put(#{}, From, Rep),
            Oargs = xa_air_v_op_arg2(Bref),
            Nargs = xa_air_opt_subst_ops(Oargs, Sm, nil),
            case (Nargs =:= Oargs) of
                true -> Bref;
                false -> ['blk-ref', xa_air_v_op_arg1(Bref), Nargs]
            end
    end.

%% Records edge-refined state for target `bref` when its target has 1 pred (binding param intervals from edge args),
%% or is a natural loop header whose sole non-backedge pred is `from-b` (seeding proven inductive IV intervals).
xa_air_opt_l_dp_push_edge(FromB, Bref, Cfg, St, InM) ->
    Blocks = al_at(Cfg, 0),
    Blkidx = al_at(Cfg, 1),
    PredCnt = al_at(Cfg, 2),
    PredsM = al_at(Cfg, 3),
    Idom = al_at(Cfg, 4),
    HasHnd = al_at(Cfg, 7),
    Tname = xa_air_v_op_arg1(Bref),
    Tid = maps:get(Tname, Blkidx, nil),
    Pc = case (Tid =:= nil orelse Tid =:= []) of
        true -> nil;
        false -> maps:get(Tid, PredCnt, nil)
    end,
    case ((not (Pc =:= nil orelse Pc =:= [])) andalso
        (Pc =:= 1) andalso
        (not al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(al_at(Blocks, Tid)), "handler")))) of
        true -> Ps = xa_air_blk_params(al_at(Blocks, Tid)),
        Ea = xa_air_v_op_arg2(Bref),
        St1 = case ((is_list(Ps) andalso Ps =/= []) andalso (is_list(Ea) andalso Ea =/= [])) of
            true ->
                Pm1 = xa_air_opt_dp_bind_rel(Ps, Ea, 0, nil, Tname, Blocks, al_at(St, 4), al_at(St, 4)),
                Sr1 = xa_air_opt_l_dp_bind_params(Ps, Ea, al_at(St, 7), al_at(St, 7)),
                vec_set(
                    case (Pm1 =:= al_at(St, 4)) of
                        true -> St;
                        false -> vec_set(St, 4, Pm1)
                    end,
                    7,
                    Sr1
                );
            false -> St
        end,
        al_put(InM, Tid, St1);
        false -> case ((not al_truthy(HasHnd)) andalso
            (not (Tid =:= nil orelse Tid =:= [])) andalso
            (Tid > 0) andalso
            (not al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(al_at(Blocks, Tid)), "handler"))) andalso
            al_truthy(xa_air_opt_l_dp_loop_entry_p(FromB, Tid, PredsM, Idom))) of
            true -> Pst = xa_air_opt_l_dp_pure_st(St, al_at(Cfg, 9)),
            Ps_1 = xa_air_blk_params(al_at(Blocks, Tid)),
            Ea_1 = xa_air_v_op_arg2(Bref),
            Bps = xa_air_opt_l_dp_back_preds(maps:get(Tid, PredsM, nil), FromB, nil),
            Pm1_1 = case ((is_list(Ps_1) andalso Ps_1 =/= []) andalso
                (is_list(Ea_1) andalso Ea_1 =/= []) andalso
                (is_list(Bps) andalso Bps =/= [])) of
                true -> xa_air_opt_dp_bind_rel(Ps_1, Ea_1, 0, Bps, Tname, Blocks, al_at(Pst, 4), al_at(Pst, 4));
                false -> al_at(Pst, 4)
            end,
            Lsrng = xa_air_opt_l_dp_loop_srng(FromB, Tid, Cfg, al_at(Pst, 7), al_at(Pst, 6)),
            al_put(InM, Tid, vec_set(
    case (Pm1_1 =:= al_at(Pst, 4)) of
        true -> Pst;
        false -> vec_set(Pst, 4, Pm1_1)
    end,
    7,
    Lsrng
));
            false -> InM
        end
    end.

%% O(1) pre-check: true when `xa-air-opt-l-dp-push-edge` will consume refined edge state for `from-b -> bref`.
% local
% -spec xa_air_opt_l_dp_edge_wants_p(any(), any(), any()) -> boolean().
xa_air_opt_l_dp_edge_wants_p(FromB, Bref, Cfg) ->
    Tid = maps:get(xa_air_v_op_arg1(Bref), al_at(Cfg, 1), nil),
    Pc = case (Tid =:= nil orelse Tid =:= []) of
        true -> nil;
        false -> maps:get(Tid, al_at(Cfg, 2), nil)
    end,
    ((not (Tid =:= nil orelse Tid =:= [])) andalso
        (not al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(al_at(al_at(Cfg, 0), Tid)), "handler"))) andalso
        (((not (Pc =:= nil orelse Pc =:= [])) andalso (Pc =:= 1)) orelse
            ((not al_truthy(al_at(Cfg, 7))) andalso
                (Tid > 0) andalso
                (maps:get(Tid, al_at(Cfg, 4), nil) =:= FromB)))).

%% Applies branch predicate facts to `term` (folding constant branches, substituting equalities into edge args,
%% and pushing refined states to single-entry successors). Returns `(nterm in-m1 term-chg)`.
xa_air_opt_l_dp_term(FromB, Term0, St, Gsubst, Cfg, InM) ->
    case (Term0 =:= nil orelse Term0 =:= []) of
        true -> [Term0, InM, nil];
        false ->
            Lsubst = al_at(St, 0),
            Srng = al_at(St, 7),
            Valtbl = al_at(Cfg, 5),
            RpoPos = al_at(Cfg, 6),
            Term = xa_air_opt_l_dp_subst_term(Term0, Gsubst, Lsubst),
            Op = al_str(xa_air_term_op(Term)),
            Args = xa_air_term_args(Term),
            Tchg0 = (not (Term =:= Term0)),
            case ((Op =:= "jump") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'blk-ref')) of
                true -> [Term, xa_air_opt_l_dp_push_edge(FromB, al_car(Args), Cfg, St, InM), Tchg0];
                false -> case ((Op =:= "br") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    al_pairp(al_cdr(Args)) andalso
                    al_pairp(al_cdr(al_cdr(Args))) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                    (xa_air_v_op_tag(al_nth(1, Args)) =:= 'blk-ref') andalso
                    (xa_air_v_op_tag(al_nth(2, Args)) =:= 'blk-ref')) of
                    true -> Cn = xa_air_v_op_arg1(al_car(Args)),
                    Cinfo = maps:get(Cn, al_at(St, 6), nil),
                    Tref = al_nth(1, Args),
                    Fref = al_nth(2, Args),
                    Tn = xa_air_v_op_arg1(Tref),
                    Fn = xa_air_v_op_arg1(Fref),
                    case ((is_list(Cinfo) andalso Cinfo =/= []) andalso (al_car(Cinfo) =:= const)) of
                        true -> Picked = case al_truthy(al_cdr(Cinfo)) of
                            true -> Tref;
                            false -> Fref
                        end,
                        Nt = xa_air_mk_term("jump", [Picked], xa_air_term_src(Term), xa_air_term_attrs(Term)),
                        [Nt, xa_air_opt_l_dp_push_edge(FromB, Picked, Cfg, St, InM), true];
                        false -> case (Tn =:= Fn) of
                            true -> case (xa_air_v_op_arg2(Tref) =:= xa_air_v_op_arg2(Fref)) of
                                true ->
                                    Nt_1 = xa_air_mk_term("jump", [Tref], xa_air_term_src(Term), xa_air_term_attrs(Term)),
                                    [Nt_1, xa_air_opt_l_dp_push_edge(FromB, Tref, Cfg, St, InM), true];
                                false -> [Term, xa_air_opt_l_dp_push_edge(FromB, ['blk-ref', Tn, nil], Cfg, St, InM), Tchg0]
                            end;
                            false -> case ((is_list(Cinfo) andalso Cinfo =/= []) andalso
                                ((al_car(Cinfo) =:= "l.eq") orelse (al_car(Cinfo) =:= "l.ne"))) of
                                true -> EqOnTrue = (al_car(Cinfo) =:= "l.eq"),
                                Ep = xa_air_opt_l_dp_eq_pair(al_nth(1, Cinfo), al_nth(2, Cinfo), Valtbl, RpoPos),
                                Ntref = case (al_truthy(EqOnTrue) andalso (not (Ep =:= nil orelse Ep =:= []))) of
                                    true -> xa_air_opt_l_dp_subst_bref(Tref, al_car(Ep), al_cdr(Ep));
                                    false -> Tref
                                end,
                                Nfref = case ((not al_truthy(EqOnTrue)) andalso (not (Ep =:= nil orelse Ep =:= []))) of
                                    true -> xa_air_opt_l_dp_subst_bref(Fref, al_car(Ep), al_cdr(Ep));
                                    false -> Fref
                                end,
                                Nt_2 = case ((Ntref =:= Tref) andalso (Nfref =:= Fref)) of
                                    true -> Term;
                                    false -> xa_air_mk_term("br", [al_car(Args), Ntref, Nfref], xa_air_term_src(Term), xa_air_term_attrs(Term))
                                end,
                                Wt = xa_air_opt_l_dp_edge_wants_p(FromB, Ntref, Cfg),
                                Wf = xa_air_opt_l_dp_edge_wants_p(FromB, Nfref, Cfg),
                                Pm104 = case ((al_truthy(Wt) andalso al_truthy(EqOnTrue)) orelse
                                    (al_truthy(Wf) andalso (not al_truthy(EqOnTrue)))) of
                                    true -> xa_air_opt_dp_sub104_edge(Cinfo, al_at(St, 4));
                                    false -> al_at(St, 4)
                                end,
                                In1 = case (not al_truthy(Wt)) of
                                    true -> InM;
                                    false ->
                                        SrT = xa_air_opt_l_dp_srng_edge_shl(Cinfo, true, Valtbl, al_at(St, 4), Srng),
                                        S0 = vec_set(vec_set(St, 6, al_put(al_at(St, 6), Cn, al_cons(const, true))), 7, SrT),
                                        StT0 = case (al_truthy(EqOnTrue) andalso (not (Pm104 =:= al_at(St, 4)))) of
                                            true -> vec_set(S0, 4, Pm104);
                                            false -> S0
                                        end,
                                        StT = case (al_truthy(EqOnTrue) andalso (not (Ep =:= nil orelse Ep =:= []))) of
                                            true -> vec_set(StT0, 0, al_put(Lsubst, al_car(Ep), al_cdr(Ep)));
                                            false -> StT0
                                        end,
                                        xa_air_opt_l_dp_push_edge(FromB, Ntref, Cfg, StT, InM)
                                end,
                                In2 = case (not al_truthy(Wf)) of
                                    true -> In1;
                                    false ->
                                        SrF = xa_air_opt_l_dp_srng_edge_shl(Cinfo, nil, Valtbl, al_at(St, 4), Srng),
                                        S0_1 = vec_set(vec_set(St, 6, al_put(al_at(St, 6), Cn, [const])), 7, SrF),
                                        StF0 = case ((not al_truthy(EqOnTrue)) andalso (not (Pm104 =:= al_at(St, 4)))) of
                                            true -> vec_set(S0_1, 4, Pm104);
                                            false -> S0_1
                                        end,
                                        StF = case ((not al_truthy(EqOnTrue)) andalso (not (Ep =:= nil orelse Ep =:= []))) of
                                            true -> vec_set(StF0, 0, al_put(Lsubst, al_car(Ep), al_cdr(Ep)));
                                            false -> StF0
                                        end,
                                        xa_air_opt_l_dp_push_edge(FromB, Nfref, Cfg, StF, In1)
                                end,
                                [
                                    Nt_2,
                                    In2,
                                    case Tchg0 of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            (not (Nt_2 =:= Term))
                                    end
                                ];
                                false -> case (is_list(Cinfo) andalso Cinfo =/= []) of
                                    true -> Wt_1 = xa_air_opt_l_dp_edge_wants_p(FromB, Tref, Cfg),
                                    Wf_1 = xa_air_opt_l_dp_edge_wants_p(FromB, Fref, Cfg),
                                    In1_1 = case (not al_truthy(Wt_1)) of
                                        true -> InM;
                                        false ->
                                            SrT_1 = xa_air_opt_l_dp_srng_edge_shl(Cinfo, true, Valtbl, al_at(St, 4), Srng),
                                            PmT = xa_air_opt_dp_rel_edge(Cinfo, true, al_at(St, 4), SrT_1),
                                            UbT = case (((al_car(Cinfo) =:= "l.ult") orelse (al_car(Cinfo) =:= "l.ule")) andalso
                                                (xa_air_v_op_tag(al_nth(1, Cinfo)) =:= var) andalso
                                                (xa_air_v_op_tag(al_nth(2, Cinfo)) =:= 'imm-i') andalso
                                                al_truthy(xa_air_opt_l_dp_plain_i64_p(xa_air_v_op_arg1(al_nth(1, Cinfo)), Valtbl))) of
                                                true ->
                                                    Vn = xa_air_v_op_arg1(al_nth(1, Cinfo)),
                                                    K = xa_air_v_op_arg1(al_nth(2, Cinfo)),
                                                    U = case ((al_car(Cinfo) =:= "l.ult") andalso
                                                        is_number(K) andalso
                                                        (not is_float(K)) andalso
                                                        (K >= 1) andalso
                                                        (K =< 4294967295)) of
                                                        true -> (K - 1);
                                                        false -> case ((al_car(Cinfo) =:= "l.ule") andalso
                                                            is_number(K) andalso
                                                            (not is_float(K)) andalso
                                                            (K >= 0) andalso
                                                            (K =< 4294967294)) of
                                                            true -> K;
                                                            false -> -1
                                                        end
                                                    end,
                                                    case (U >= 0) of
                                                        true -> al_put(al_at(St, 1), Vn, U);
                                                        false -> al_at(St, 1)
                                                    end;
                                                false -> al_at(St, 1)
                                            end,
                                            StT_1 = al_vec([
                                                al_at(St, 0),
                                                UbT,
                                                al_at(St, 2),
                                                al_at(St, 3),
                                                PmT,
                                                al_at(St, 5),
                                                al_put(al_at(St, 6), Cn, al_cons(const, true)),
                                                SrT_1
                                            ]),
                                            xa_air_opt_l_dp_push_edge(FromB, Tref, Cfg, StT_1, InM)
                                    end,
                                    In2_1 = case (not al_truthy(Wf_1)) of
                                        true -> In1_1;
                                        false ->
                                            SrF_1 = xa_air_opt_l_dp_srng_edge_shl(Cinfo, nil, Valtbl, al_at(St, 4), Srng),
                                            PmF = xa_air_opt_dp_rel_edge(Cinfo, nil, al_at(St, 4), SrF_1),
                                            StF_1 = al_vec([
                                                al_at(St, 0),
                                                al_at(St, 1),
                                                al_at(St, 2),
                                                al_at(St, 3),
                                                PmF,
                                                al_at(St, 5),
                                                al_put(al_at(St, 6), Cn, [const]),
                                                SrF_1
                                            ]),
                                            xa_air_opt_l_dp_push_edge(FromB, Fref, Cfg, StF_1, In1_1)
                                    end,
                                    [Term, In2_1, Tchg0];
                                    false -> In1_2 = case (not al_truthy(xa_air_opt_l_dp_edge_wants_p(FromB, Tref, Cfg))) of
                                        true -> InM;
                                        false ->
                                            xa_air_opt_l_dp_push_edge(
                                                FromB,
                                                Tref,
                                                Cfg,
                                                vec_set(St, 6, al_put(al_at(St, 6), Cn, al_cons(const, true))),
                                                InM
                                            )
                                    end,
                                    In2_2 = case (not al_truthy(xa_air_opt_l_dp_edge_wants_p(FromB, Fref, Cfg))) of
                                        true -> In1_2;
                                        false ->
                                            xa_air_opt_l_dp_push_edge(
                                                FromB,
                                                Fref,
                                                Cfg,
                                                vec_set(St, 6, al_put(al_at(St, 6), Cn, [const])),
                                                In1_2
                                            )
                                    end,
                                    [Term, In2_2, Tchg0]
                                end
                            end
                        end
                    end;
                    false -> [Term, InM, Tchg0]
                end
            end
    end.

%% RPO block walk for `xa-air-opt-l-dom-prop-fn` with dominator-tree (`idom`) pure-fact inheritance & lazy `shl3-bad`.
xa_air_opt_l_dp_rpo(Rpo, Cfg, InM, ExitM, PureM, Gsubst, Edits, CfgChg, Shl3Bad) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [Edits, CfgChg];
        false ->
            B = al_car(Rpo),
            Blocks = al_at(Cfg, 0),
            Idom = al_at(Cfg, 4),
            Valtbl = al_at(Cfg, 5),
            NoTcP = al_at(Cfg, 8),
            Blk = al_at(Blocks, B),
            St00 = maps:get(B, InM, nil),
            Id0 = case ((St00 =:= nil orelse St00 =:= []) andalso
                (B > 0) andalso
                (not al_truthy(al_at(Cfg, 7))) andalso
                (not al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(Blk), "handler")))) of
                true -> maps:get(B, Idom, nil);
                false -> nil
            end,
            Pst = case (Id0 =:= nil orelse Id0 =:= []) of
                true -> nil;
                false -> maps:get(Id0, ExitM, nil)
            end,
            StP0 = case (Pst =:= nil orelse Pst =:= []) of
                true -> nil;
                false -> maps:get(Id0, PureM, nil)
            end,
            StP = case ((Pst =:= nil orelse Pst =:= []) orelse (not (StP0 =:= nil orelse StP0 =:= []))) of
                true -> StP0;
                false -> xa_air_opt_l_dp_pure_st(Pst, al_at(Cfg, 9))
            end,
            PureM1 = case ((not (Pst =:= nil orelse Pst =:= [])) andalso (StP0 =:= nil orelse StP0 =:= [])) of
                true -> al_put(PureM, Id0, StP);
                false -> PureM
            end,
            St0 = case (not (St00 =:= nil orelse St00 =:= [])) of
                true -> St00;
                false -> case (not (StP =:= nil orelse StP =:= [])) of
                    true -> Bps = xa_air_blk_params(Blk),
                    Ps = case (Bps =:= nil orelse Bps =:= []) of
                        true -> nil;
                        false -> maps:get(B, al_at(Cfg, 3), nil)
                    end,
                    Pc = case (Ps =:= nil orelse Ps =:= []) of
                        true -> nil;
                        false -> maps:get(B, al_at(Cfg, 2), nil)
                    end,
                    Pm1 = case ((is_list(Bps) andalso Bps =/= []) andalso
                        (is_list(Ps) andalso Ps =/= []) andalso
                        (not (Pc =:= nil orelse Pc =:= [])) andalso
                        (Pc =:= xa_list_len(Ps))) of
                        true ->
                            xa_air_opt_dp_join_refs(
                                Bps,
                                0,
                                Ps,
                                xa_air_blk_name(Blk),
                                Blocks,
                                ExitM,
                                al_at(StP, 4),
                                al_at(StP, 5)
                            );
                        false -> al_at(StP, 4)
                    end,
                    case (Pm1 =:= al_at(StP, 4)) of
                        true -> StP;
                        false -> vec_set(StP, 4, Pm1)
                    end;
                    false -> xa_air_opt_l_dp_empty_st()
                end
            end,
            Insts = xa_air_blk_insts(Blk),
            Ir = xa_air_opt_l_dp_insts(
                Insts,
                0,
                al_len(Insts),
                St0,
                Gsubst,
                Valtbl,
                NoTcP,
                Blocks,
                Shl3Bad,
                nil,
                nil
            ),
            St1 = al_nth(1, Ir),
            Gsubst1 = al_nth(2, Ir),
            Tr = xa_air_opt_l_dp_term(B, xa_air_blk_term(Blk), St1, Gsubst1, Cfg, InM),
            Bchg = case al_nth(3, Ir) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    al_nth(2, Tr)
            end,
            Nt = al_nth(0, Tr),
            Fc = ((not al_null(xa_air_blk_term(Blk))) andalso
                (not (al_str(xa_air_term_op(xa_air_blk_term(Blk))) =:= al_str(xa_air_term_op(Nt))))),
            Nedits = case al_truthy(Bchg) of
                true ->
                    al_put(Edits, B, xa_air_mk_blk(
    B,
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    al_nth(0, Ir),
    Nt,
    xa_air_blk_attrs(Blk)
));
                false -> Edits
            end,
            xa_air_opt_l_dp_rpo(
                al_cdr(Rpo),
                Cfg,
                al_nth(1, Tr),
                al_put(ExitM, B, St1),
                PureM1,
                Gsubst1,
                Nedits,
                case CfgChg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Fc end,
                al_nth(4, Ir)
            )
    end.

%% AIR-L dominating predicated value propagation, signed/unsigned interval folding, and pure CSE with optional `rel-seed`.
xa_air_opt_l_dom_prop_core_rel(Fn, RelSeed) ->
    Attrs = xa_air_fn_attrs(Fn),
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    case ((Nb =:= 0) orelse
        ((Nb =:= 1) andalso (al_len(xa_air_blk_insts(al_at(Blocks, 0))) < 2)) orelse
        (not (al_truthy(xa_air_v_has_attr_p(Attrs, "loop-opt")) orelse
            al_truthy(xa_air_v_has_attr_p(Attrs, "no-tc")) orelse
            al_truthy(xa_air_v_has_attr_p(Attrs, "noguard"))))) of
        true -> Fn;
        false ->
            Blkidx = xa_air_fn_blkidx(Fn),
            Valtbl = xa_air_fn_valtbl(Fn),
            HasHnd = case (Nb =< 1) of
                true -> nil;
                false -> xa_air_opt_has_handler_p(Blocks, 0, Nb)
            end,
            Pri = case (Nb =< 1) of
                true -> [#{}, [0], al_put(#{}, 0, 0)];
                false -> xa_air_opt_blks_pri(Blocks, Blkidx)
            end,
            PredsM = al_nth(0, Pri),
            Rpo = al_nth(1, Pri),
            Idom = al_nth(2, Pri),
            RpoPos = xa_air_opt_build_rpo_num(Rpo, 0, #{}),
            PredCnt = xa_air_opt_l_dp_pred_counts(Blocks, 0, Nb, Blkidx, #{}),
            NoTcP = xa_air_v_has_attr_p(Attrs, "no-tc"),
            NogcNotcP = case al_truthy(NoTcP) of true -> xa_air_opt_l_dp_fn_nogc_p(Blocks, 0, Nb); false -> nil end,
            Cfg = al_vec([Blocks, Blkidx, PredCnt, PredsM, Idom, Valtbl, RpoPos, HasHnd, NoTcP, NogcNotcP]),
            In0 = case (RelSeed =:= nil orelse RelSeed =:= []) of
                true -> #{};
                false -> al_put(#{}, 0, vec_set(xa_air_opt_l_dp_empty_st(), 4, RelSeed))
            end,
            Res = xa_air_opt_l_dp_rpo(Rpo, Cfg, In0, #{}, #{}, #{}, #{}, nil, unset),
            Edits = al_nth(0, Res),
            case (al_len(Edits) =:= 0) of
                true -> Fn;
                false ->
                    Nfn = xa_air_opt_rebuild_fn_bi(Fn, xa_air_opt_h_merge_blks(Blocks, 0, Nb, Edits, nil), Blkidx),
                    case al_truthy(al_nth(1, Res)) of
                        true -> xa_air_opt_l_cfg_dce(Nfn);
                        false -> Nfn
                    end
            end
    end.

%% AIR-L dominating predicated value propagation, signed/unsigned interval folding, and pure CSE (`-O2`/`no-tc`/`noguard`).
xa_air_opt_l_dom_prop_core(Fn) ->
    xa_air_opt_l_dom_prop_core_rel(Fn, nil).

%% (Wrapped entry point: runs normalized-index domination right after `xa-air-opt-l-dom-prop-core`.)
xa_air_opt_l_dom_prop_fn(Fn) ->
    xa_air_opt_l_norm_idx_fn(xa_air_opt_l_dom_prop_core(Fn)).

%% True when integer operand `y` has proven 3 trailing zero bits (multiple of 8: `l.val.bits` of a proven `(fix)` val,
%% `l.shl` by >= 3, or `l.and` with a mask divisible by 8).
xa_air_opt_tag0_i64_p(Y, Fx) ->
    case (not al_truthy(xa_air_opt_licm_var_p(Y))) of
        true -> nil;
        false ->
            Op = xa_air_opt_loop_def_op(Y, Fx),
            As = xa_air_opt_loop_def_args(Y, Fx),
            N = xa_list_len(As),
            case ((Op =:= "l.val.bits") andalso
                (N =:= 1) andalso
                al_truthy(xa_air_opt_licm_var_p(al_nth(0, As)))) of
                true -> xa_air_opt_tags_has_p(xa_air_opt_licm_facts_of(al_nth(1, al_nth(0, As)), al_at(Fx, 2)), "fix");
                false -> case ((Op =:= "l.shl") andalso (N =:= 2)) of
                    true -> K = xa_air_opt_loop_imm(al_nth(1, As)),
                    (is_number(K) andalso (K >= 3) andalso (K =< 60));
                    false -> case ((Op =:= "l.and") andalso (N =:= 2)) of
                        true -> K1 = xa_air_opt_loop_imm(al_nth(1, As)),
                        K0 = xa_air_opt_loop_imm(al_nth(0, As)),
                        ((is_number(K1) andalso (al_mod(K1, 8) =:= 0)) orelse
                            (is_number(K0) andalso (al_mod(K0, 8) =:= 0)));
                        false -> nil
                    end
                end
            end
    end.

%% Exact low 20 bits of integer `m` (fixnum or BigInt) in `[0, 1048576)` for two's-complement bit-disjointness checks.
xa_air_opt_low20(M) ->
    R = al_mod(M, 1048576),
    case (R < 0) of
        true -> (R + 1048576);
        false -> R
    end.

%% True when integer operand `x` has proven 0 bits wherever non-negative constant `c` (< 2^20) has 1 bits
%% (`x = l.shl y s` with `c < 2^(s + (3 if y is multiple of 8))`, or `x = l.and _ m` with `(m & c) == 0`),
%% so `(l.or x c) === (l.add x c)` with zero carry or overflow.
xa_air_opt_or_disjoint_p(X, C, Fx) ->
    case ((not is_number(C)) orelse
        (C < 0) orelse
        (C >= 1048576) orelse
        (not al_truthy(xa_air_opt_licm_var_p(X)))) of
        true -> nil;
        false ->
            Op = xa_air_opt_loop_def_op(X, Fx),
            Args = xa_air_opt_loop_def_args(X, Fx),
            N = xa_list_len(Args),
            K1 = case (N =:= 2) of
                true -> xa_air_opt_loop_imm(al_nth(1, Args));
                false -> nil
            end,
            K0 = case (N =:= 2) of
                true -> xa_air_opt_loop_imm(al_nth(0, Args));
                false -> nil
            end,
            case ((Op =:= "l.shl") andalso is_number(K1) andalso (K1 >= 1) andalso (K1 =< 20)) of
                true -> Extra = case al_truthy(xa_air_opt_tag0_i64_p(al_nth(0, Args), Fx)) of
                    true -> 3;
                    false -> 0
                end,
                Tz = al_wrap((K1 + Extra)),
                (C < al_wrap((1 bsl (case (Tz > 20) of
    true -> 20;
    false -> Tz
end band 63))));
                false -> case ((Op =:= "l.and") andalso is_number(K1)) of
                    true -> ((xa_air_opt_low20(K1) band C) =:= 0);
                    false -> case ((Op =:= "l.and") andalso is_number(K0)) of
                        true -> ((xa_air_opt_low20(K0) band C) =:= 0);
                        false -> nil
                    end
                end
            end
    end.

%% True when terminator `term` is a direct `tailcall` targeting a candidate in `cands` other than `caller-nm`.
xa_air_ipa_fix_term_site_p(Term, Cands, CallerNm) ->
    case (not (Term =:= nil orelse Term =:= [])) of
        true ->
            case (al_str(xa_air_term_op(Term)) =:= "tailcall") of
                true ->
                    begin
                        Targs = xa_air_term_args(Term),
                        case (is_list(Targs) andalso Targs =/= []) of
                            true ->
                                case (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym') of
                                    true ->
                                        begin
                                            Cn = al_str(xa_air_v_op_arg1(al_car(Targs))),
                                            ((not (Cn =:= CallerNm)) andalso maps:is_key(Cn, Cands))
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

%% Rewrite an eligible direct `tailcall` terminator to target its `"fix"`-specialized clone; returns `(list nterm nst chg)`.
xa_air_ipa_fix_rw_term(Term, CallerNm, Blks, Vt, IncM, Cands, St) ->
    case ((Term =:= nil orelse Term =:= []) orelse (not (al_str(xa_air_term_op(Term)) =:= "tailcall"))) of
        true -> [Term, St, nil];
        false ->
            Args = xa_air_term_args(Term),
            Attrs = xa_air_term_attrs(Term),
            Cn = case ((is_list(Args) andalso Args =/= []) andalso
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
                        true -> [
                            xa_air_mk_term(
                                "tailcall",
                                al_cons(['imm-sym', Existing], al_cdr(Args)),
                                xa_air_term_src(Term),
                                Attrs
                            ),
                            St,
                            true
                        ];
                        false -> case (Cnt >= 64) of
                            true -> [Term, St, nil];
                            false -> NewNm = xa_air_ipa_fix_fresh_name(Cn, 0, Fm),
                            Cfn = xa_air_ipa_fix_make_clone(al_car(Ent), al_cdr(Ent), NewNm),
                            Nst = [al_put(ClM, Cn, NewNm), al_put(Fm, NewNm, Cfn), al_cons(Cfn, Clones), al_wrap((Cnt + 1))],
                            [
                                xa_air_mk_term("tailcall", al_cons(['imm-sym', NewNm], al_cdr(Args)), xa_air_term_src(Term), Attrs),
                                Nst,
                                true
                            ]
                        end
                    end;
                false -> [Term, St, nil]
            end
    end.

%% Validate blocks `b..nb-1` of a small acyclic mutual-tailcall trampoline `B`, collecting non-self tailcall targets.
% local
% -spec xa_air_opt_mtc_blks_ok(list(), integer(), integer(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_opt_mtc_blks_ok(Blocks, B, Nb, Valtbl, Blkidx, Dk, Cname, Ni, Tcs) ->
    case (B >= Nb) of
        true ->
            case (is_list(Tcs) andalso Tcs =/= []) of
                true -> al_cons(Ni, Tcs);
                false -> nil
            end;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            K = al_len(Insts),
            Ni1 = al_wrap((Ni + K)),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> xa_air_opt_licm_opstr(xa_air_term_op(Tm))
            end,
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            TcP = (((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) andalso
                (is_list(Tas) andalso Tas =/= []) andalso
                (xa_air_v_op_tag(al_car(Tas)) =:= 'imm-sym') andalso
                (not (al_str(xa_air_v_op_arg1(al_car(Tas))) =:= Cname))),
            TmOk = case (not (Tm =:= nil orelse Tm =:= [])) of
                true ->
                    case al_truthy(xa_air_opt_h_inline_data_ok_p(Tas, Dk)) of
                        true ->
                            case al_truthy(xa_air_opt_h_inline_term_refs_valid_p(Tas, Blkidx)) of
                                true ->
                                    case al_null(xa_air_term_attrs(Tm)) of
                                        true ->
                                            case (Top =:= "jump") of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    case (Top =:= "br") of
                                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                        _ ->
                                                            case (Top =:= "switch") of
                                                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                                _ ->
                                                                    case xa_air_opt_nonuser_trap_p(Top, Tas) of
                                                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                                        _ ->
                                                                            case TcP of
                                                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                                                _ ->
                                                                                    case (Top =:= "ret") of
                                                                                        true ->
                                                                                            case (xa_list_len(Tas) =:= 1) of true -> xa_air_opt_licm_var_p(al_car(Tas)); false -> nil end;
                                                                                        false -> nil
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
                    end;
                false -> nil
            end,
            case ((Ni1 =< 16) andalso
                al_truthy(TmOk) andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) andalso
                al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(Blk), Valtbl)) andalso
                al_truthy(xa_air_opt_ll_params_ok_p(xa_air_blk_params(Blk))) andalso
                al_truthy(xa_air_opt_ll_insts_ok_p(Insts, 0, K, Valtbl, Dk, Cname, true))) of
                true ->
                    xa_air_opt_mtc_blks_ok(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Valtbl,
                        Blkidx,
                        Dk,
                        Cname,
                        Ni1,
                        case al_truthy(TcP) of
                            true -> al_cons(al_cons(B, al_str(xa_air_v_op_arg1(al_car(Tas)))), Tcs);
                            false -> Tcs
                        end
                    );
                false -> nil
            end
    end.

%% Collect small acyclic pure mutual-tailcall trampoline candidates `B -> (fn . tc-list)` (`<= 4` blocks, `<= 16` insts).
% local
xa_air_opt_mtc_cands(Fns, Dk, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            Attrs = xa_air_fn_attrs(Fn),
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            SizeP = case xa_air_v_has_attr_p(Attrs, "opt-size") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_v_has_attr_p(Attrs, "wasm-compact")
            end,
            Ok0 = case (not al_truthy(SizeP)) of
                true ->
                    case al_truthy(xa_air_opt_licm_tag_p(Attrs, "loop-opt")) of
                        true ->
                            case (not al_truthy(xa_air_v_has_attr_p(Attrs, "wproof-body"))) of
                                true ->
                                    case (not al_truthy(xa_air_v_has_attr_p(Attrs, "entry"))) of
                                        true ->
                                            case (not al_truthy(xa_air_v_has_attr_p(Attrs, "ffi-export"))) of
                                                true ->
                                                    case (not al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(Fn))) of
                                                        true ->
                                                            case (xa_air_fn_caps(Fn) =:= 0) of
                                                                true ->
                                                                    case (Nb >= 2) of
                                                                        true ->
                                                                            case (Nb =< 4) of
                                                                                true ->
                                                                                    case (xa_list_len(xa_air_blk_params(al_at(Blocks, 0))) =:= xa_list_len(xa_air_fn_params(Fn))) of
                                                                                        true ->
                                                                                            xa_air_opt_h_inline_acyclic_p(Blocks, xa_air_fn_blkidx(Fn));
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
            end,
            R = case al_truthy(Ok0) of
                true -> xa_air_opt_mtc_blks_ok(Blocks, 0, Nb, xa_air_fn_valtbl(Fn), xa_air_fn_blkidx(Fn), Dk, Nm, 0, nil);
                false -> nil
            end,
            xa_air_opt_mtc_cands(
                al_cdr(Fns),
                Dk,
                case (R =:= nil orelse R =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, Nm, al_cons(Fn, al_cdr(R)))
                end
            )
    end.

%% True when every `tailcall (sym caller-nm)` in `bfn` covers `caller`'s entry param types/facts, and at least one exists.
% local
xa_air_opt_mtc_back_ok_p(Tcs, CallerNm, CallerParams, Bblocks, Bvt, Hit) ->
    case (Tcs =:= nil orelse Tcs =:= []) of
        true -> Hit;
        false ->
            E = al_car(Tcs),
            case (al_cdr(E) =:= CallerNm) of
                true ->
                    Tas = xa_air_term_args(xa_air_blk_term(al_at(Bblocks, al_car(E)))),
                    case al_truthy(xa_air_opt_ll_args_ok_p(al_cdr(Tas), CallerParams, Bvt, Bblocks)) of
                        true -> xa_air_opt_mtc_back_ok_p(al_cdr(Tcs), CallerNm, CallerParams, Bblocks, Bvt, true);
                        false -> nil
                    end;
                false -> xa_air_opt_mtc_back_ok_p(al_cdr(Tcs), CallerNm, CallerParams, Bblocks, Bvt, Hit)
            end
    end.

%% Clone trampoline `B`'s blocks `b..nb-1`, rewriting `tailcall (sym caller-nm)` into `jump (hdr-nm args...)`.
% local
% -spec xa_air_opt_mtc_clone_blks(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_mtc_clone_blks(Cblocks, B, Nb, Vren, Bren, CallerNm, HdrNm, CallerParams, Pfx, CallSrc, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Cblocks, B),
            Tm = xa_air_blk_term(Blk),
            Top = xa_air_opt_licm_opstr(xa_air_term_op(Tm)),
            Tas = xa_air_term_args(Tm),
            Tsrc = begin
                S = xa_air_term_src(Tm),
                case (S =:= nil orelse S =:= []) of
                    true -> CallSrc;
                    false -> S
                end
            end,
            Insts0 = xa_air_opt_bw_ren_insts(xa_air_blk_insts(Blk), 0, Vren, Bren, nil),
            BackP = (((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) andalso
                (is_list(Tas) andalso Tas =/= []) andalso
                (xa_air_v_op_tag(al_car(Tas)) =:= 'imm-sym') andalso
                (al_str(xa_air_v_op_arg1(al_car(Tas))) =:= CallerNm)),
            case al_truthy(BackP) of
                true ->
                    Rargs = xa_air_opt_bw_ren_ops(al_cdr(Tas), Vren, Bren, nil),
                    Pa = xa_air_opt_ll_prep_args(Rargs, CallerParams, (Pfx ++ ("b" ++ al_str(B))), 0, Tsrc, nil, nil),
                    Insts1 = case al_null(al_cdr(Pa)) of
                        true -> Insts0;
                        false -> xa_air_opt_licm_vec_append(Insts0, 0, al_len(Insts0), al_cdr(Pa), nil)
                    end,
                    Ntm = xa_air_mk_term("jump", [['blk-ref', HdrNm, al_car(Pa)]], Tsrc, nil),
                    Nblk = xa_air_mk_blk(
                        -1,
                        maps:get(xa_air_blk_name(Blk), Bren, nil),
                        xa_air_opt_bw_ren_defs(xa_air_blk_params(Blk), Vren, nil),
                        Insts1,
                        Ntm,
                        xa_air_blk_attrs(Blk)
                    ),
                    xa_air_opt_mtc_clone_blks(
                        Cblocks,
                        al_wrap((B + 1)),
                        Nb,
                        Vren,
                        Bren,
                        CallerNm,
                        HdrNm,
                        CallerParams,
                        Pfx,
                        CallSrc,
                        al_cons(Nblk, Acc)
                    );
                false ->
                    Ntm_1 = xa_air_opt_bw_ren_term(Tm, Vren, Bren, "", nil),
                    Nblk_1 = xa_air_mk_blk(
                        -1,
                        maps:get(xa_air_blk_name(Blk), Bren, nil),
                        xa_air_opt_bw_ren_defs(xa_air_blk_params(Blk), Vren, nil),
                        Insts0,
                        Ntm_1,
                        xa_air_blk_attrs(Blk)
                    ),
                    xa_air_opt_mtc_clone_blks(
                        Cblocks,
                        al_wrap((B + 1)),
                        Nb,
                        Vren,
                        Bren,
                        CallerNm,
                        HdrNm,
                        CallerParams,
                        Pfx,
                        CallSrc,
                        al_cons(Nblk_1, Acc)
                    )
            end
    end.

%% Find first block in `A` ending in `tailcall (sym B)` whose partner `B` in `cands` tail-calls back to `A`.
% local
% -spec xa_air_opt_mtc_find_site(integer(), integer(), any(), any(), any(), list(), any(), any()) -> any().
xa_air_opt_mtc_find_site(B, Nb, Anm, Arets, Aparams, Blocks, Vt, Cands) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            Top = case ((Tm =:= nil orelse Tm =:= []) orelse (not al_null(xa_air_term_attrs(Tm)))) of
                true -> "";
                false -> xa_air_opt_licm_opstr(xa_air_term_op(Tm))
            end,
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            case (((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) andalso
                (is_list(Tas) andalso Tas =/= []) andalso
                (xa_air_v_op_tag(al_car(Tas)) =:= 'imm-sym')) of
                true ->
                    Bnm = al_str(xa_air_v_op_arg1(al_car(Tas))),
                    Ent = case (Bnm =:= Anm) of
                        true -> nil;
                        false -> maps:get(Bnm, Cands, nil)
                    end,
                    Bfn = case (Ent =:= nil orelse Ent =:= []) of
                        true -> nil;
                        false -> al_car(Ent)
                    end,
                    case ((not (Bfn =:= nil orelse Bfn =:= [])) andalso
                        (Arets =:= xa_air_fn_rets(Bfn)) andalso
                        (al_wrap((Nb + al_len(xa_air_fn_blocks(Bfn)))) =< 160) andalso
                        al_truthy(xa_air_opt_ll_args_ok_p(al_cdr(Tas), xa_air_fn_params(Bfn), Vt, Blocks)) andalso
                        al_truthy(xa_air_opt_mtc_back_ok_p(
                            al_cdr(Ent),
                            Anm,
                            Aparams,
                            xa_air_fn_blocks(Bfn),
                            xa_air_fn_valtbl(Bfn),
                            nil
                        ))) of
                        true -> al_cons(B, Bfn);
                        false -> xa_air_opt_mtc_find_site(al_wrap((B + 1)), Nb, Anm, Arets, Aparams, Blocks, Vt, Cands)
                    end;
                false -> xa_air_opt_mtc_find_site(al_wrap((B + 1)), Nb, Anm, Arets, Aparams, Blocks, Vt, Cands)
            end
    end.

%% Fuse mutual-tailcall trampoline `bfn` into `fn` at block `b`, prepending a parameter-preserving entry preheader.
% local
% -spec xa_air_opt_mtc_apply(any(), integer(), any()) -> any().
xa_air_opt_mtc_apply(Fn, B, Bfn) ->
    Blocks0 = xa_air_fn_blocks(Fn),
    Nb0 = al_len(Blocks0),
    FnPre = xa_air_opt_rebuild_fn(
        Fn,
        xa_air_list_to_vec(
            xa_air_opt_licm_entry_pre(
                xa_air_opt_licm_vec_to_list(Blocks0, al_wrap((Nb0 - 1)), nil),
                nil,
                xa_air_fn_blkidx(Fn),
                xa_air_fn_valtbl(Fn)
            )
        )
    ),
    Blocks = xa_air_fn_blocks(FnPre),
    Nb = al_len(Blocks),
    B1 = al_wrap((B + 1)),
    HdrNm = xa_air_blk_name(al_at(Blocks, 1)),
    Pfx = xa_air_opt_ll_pick_pfx(0, xa_air_fn_blkidx(FnPre), xa_air_fn_valtbl(FnPre)),
    Blk = al_at(Blocks, B1),
    Insts = xa_air_blk_insts(Blk),
    Tm = xa_air_blk_term(Blk),
    Tsrc = xa_air_term_src(Tm),
    Cblocks = xa_air_fn_blocks(Bfn),
    Cnb = al_len(Cblocks),
    Rm = xa_air_opt_ll_ren_maps(Cblocks, 0, Cnb, Pfx, #{}, #{}),
    Vren = al_car(Rm),
    Bren = al_cdr(Rm),
    Centry = maps:get(xa_air_blk_name(al_at(Cblocks, 0)), Bren, nil),
    Pa = xa_air_opt_ll_prep_args(al_cdr(xa_air_term_args(Tm)), xa_air_fn_params(Bfn), Pfx, 0, Tsrc, nil, nil),
    Ninsts = case al_null(al_cdr(Pa)) of
        true -> Insts;
        false -> xa_air_opt_licm_vec_append(Insts, 0, al_len(Insts), al_cdr(Pa), nil)
    end,
    Ntm = xa_air_mk_term("jump", [['blk-ref', Centry, al_car(Pa)]], Tsrc, nil),
    Nblk = xa_air_mk_blk(-1, xa_air_blk_name(Blk), xa_air_blk_params(Blk), Ninsts, Ntm, xa_air_blk_attrs(Blk)),
    Cblks = xa_air_opt_mtc_clone_blks(
        Cblocks,
        0,
        Cnb,
        Vren,
        Bren,
        xa_air_fn_name(Fn),
        HdrNm,
        xa_air_fn_params(Fn),
        Pfx,
        Tsrc,
        nil
    ),
    xa_air_opt_ll_merge_eff(
        xa_air_opt_rebuild_fn(FnPre, xa_air_opt_ll_splice_blks(Blocks, 0, Nb, B1, Nblk, Cblks, nil)),
        Bfn
    ).

%% Fuse mutual-tailcall trampolines into pure `-O2` callers across `fns`.
% local
xa_air_opt_mtc_map_fns(Fns, Cands, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            Attrs = xa_air_fn_attrs(Fn),
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            SizeP = case xa_air_v_has_attr_p(Attrs, "opt-size") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_v_has_attr_p(Attrs, "wasm-compact")
            end,
            Hit = case ((not al_truthy(SizeP)) andalso
                al_truthy(xa_air_opt_licm_tag_p(Attrs, "loop-opt")) andalso
                (xa_air_fn_caps(Fn) =:= 0) andalso
                (not al_truthy(xa_air_v_has_attr_p(Attrs, "wproof-body"))) andalso
                (not al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb))) andalso
                (xa_list_len(xa_air_blk_params(al_at(Blocks, 0))) =:= xa_list_len(xa_air_fn_params(Fn)))) of
                true ->
                    xa_air_opt_mtc_find_site(
                        0,
                        Nb,
                        xa_air_fn_name(Fn),
                        xa_air_fn_rets(Fn),
                        xa_air_fn_params(Fn),
                        Blocks,
                        xa_air_fn_valtbl(Fn),
                        Cands
                    );
                false -> nil
            end,
            xa_air_opt_mtc_map_fns(
                al_cdr(Fns),
                Cands,
                al_cons(case (Hit =:= nil orelse Hit =:= []) of
                    true -> Fn;
                    false -> xa_air_opt_mtc_apply(Fn, al_car(Hit), al_cdr(Hit))
                end, Acc)
            )
    end.

%% Fuse small acyclic mutual-tailcall trampolines (`outer <-> inner`) into single nested self-loops.
xa_air_opt_h_fuse_mutual_tc_fns(Fns, DataKinds) ->
    Dk = al_put(al_put(DataKinds, 'trap-ok', true), 'rt-ok', true),
    Cands = xa_air_opt_mtc_cands(Fns, Dk, #{}),
    case (al_len(Cands) =:= 0) of
        true -> Fns;
        false -> xa_air_opt_mtc_map_fns(Fns, Cands, nil)
    end.

%% True when string `s` contains substring `"_lf"` (marking a BCE-versioned fast loop block).
% local
% -spec xa_air_lv_fs_has_lf_p(any(), integer(), integer()) -> any().
xa_air_lv_fs_has_lf_p(S, I, N) ->
    case (al_wrap((I + 3)) > N) of
        true -> nil;
        false -> case ((al_at(S, I) =:= 95) andalso
            (al_at(S, al_wrap((I + 1))) =:= 108) andalso
            (al_at(S, al_wrap((I + 2))) =:= 102)) of
            true -> true;
            false -> xa_air_lv_fs_has_lf_p(S, al_wrap((I + 1)), N)
        end
    end.

%% Map scalar `f64` AIR-L op name to its `(vec f64 2)` vector op name, or nil if unsupported.
% local
xa_air_lv_fs_vop(Op) ->
    case (Op =:= "l.fadd") of
        true -> "v.add";
        false -> case (Op =:= "l.fsub") of
            true -> "v.sub";
            false -> case (Op =:= "l.fmul") of
                true -> "v.mul";
                false -> case (Op =:= "l.fdiv") of
                    true -> "v.div";
                    false -> case (Op =:= "l.fmin") of
                        true -> "v.min";
                        false -> case (Op =:= "l.fmax") of
                            true -> "v.max";
                            false -> case (Op =:= "l.fsqrt") of
                                true -> "v.sqrt";
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Return `(idx . param-name)` if variable `vnm` is in parameter list `ps[i..]`, else nil.
% local
% -spec xa_air_lv_fs_pidx(any(), any(), integer()) -> any().
xa_air_lv_fs_pidx(Ps, Vnm, I) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case (xa_air_v_param_name(al_car(Ps)) =:= Vnm) of
            true -> I;
            false -> xa_air_lv_fs_pidx(al_cdr(Ps), Vnm, al_wrap((I + 1)))
        end
    end.

%% True when every remaining header param `ps[i..]` matches the exact var in `sargs[i..]` (loop-invariant).
% local
xa_air_lv_fs_invs_ok_p(Ps, Sargs) ->
    case ((Ps =:= nil orelse Ps =:= []) andalso (Sargs =:= nil orelse Sargs =:= [])) of
        true -> true;
        false -> case ((Ps =:= nil orelse Ps =:= []) orelse (Sargs =:= nil orelse Sargs =:= [])) of
            true -> nil;
            false -> case ((xa_air_v_op_tag(al_car(Sargs)) =:= var) andalso
                (xa_air_v_op_arg1(al_car(Sargs)) =:= xa_air_v_param_name(al_car(Ps)))) of
                true -> xa_air_lv_fs_invs_ok_p(al_cdr(Ps), al_cdr(Sargs));
                false -> nil
            end
        end
    end.

%% Record variable `vnm` in `invs` (if not in `bdefs`/`hset` and typed `f64`), returning updated `(invs . inv-ord)` or nil.
% local
xa_air_lv_fs_check_f64(Opnd, Bdefs, Hset, Vt, Invs, InvOrd) ->
    case (not (xa_air_v_op_tag(Opnd) =:= var)) of
        true -> nil;
        false ->
            Nm = xa_air_v_op_arg1(Opnd),
            case (not al_null(maps:get(Nm, Bdefs, nil))) of
                true -> al_cons(Invs, InvOrd);
                false -> case (not al_null(maps:get(Nm, Hset, nil))) of
                    true -> nil;
                    false -> case (not (al_str(xa_air_v_op_type(Opnd, Vt)) =:= "f64")) of
                        true -> nil;
                        false -> case (not al_null(maps:get(Nm, Invs, nil))) of
                            true -> al_cons(Invs, InvOrd);
                            false -> [al_put(Invs, Nm, true) | al_cons(Nm, InvOrd)]
                        end
                    end
                end
            end
    end.

%% Validate `body` instructions `i..n-1` as a pure unit-stride `f64` search DAG ending in `l.fcmp` (`olt`/`ogt`/`oeq`).
%% Returns `(list inv-ord cmp-dst cmp-pred cmp-a cmp-b)` or nil.
% local
% -spec xa_air_lv_fs_scan_body(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_lv_fs_scan_body(Insts, I, N, IvBits, Bdefs, Vt, Hset, Invs, InvOrd, Nlds) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            case ((Ds =:= nil orelse Ds =:= []) orelse al_pairp(al_cdr(Ds))) of
                true -> nil;
                false ->
                    Dn = xa_air_v_dst_name(al_car(Ds)),
                    Dt = al_str(xa_air_v_param_type(al_car(Ds))),
                    case (I =:= al_wrap((N - 1))) of
                        true -> case ((Op =:= "l.fcmp") andalso
                            (Nlds >= 1) andalso
                            (xa_list_len(As) =:= 3) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-sym')) of
                            true ->
                                Pr = al_str(xa_air_v_op_arg1(al_nth(0, As))),
                                R1 = case ((Pr =:= "olt") orelse (Pr =:= "ogt") orelse (Pr =:= "oeq")) of
                                    true -> xa_air_lv_fs_check_f64(al_nth(1, As), Bdefs, Hset, Vt, Invs, InvOrd);
                                    false -> nil
                                end,
                                R2 = case (R1 =:= nil orelse R1 =:= []) of
                                    true -> nil;
                                    false -> xa_air_lv_fs_check_f64(al_nth(2, As), Bdefs, Hset, Vt, al_car(R1), al_cdr(R1))
                                end,
                                case (R2 =:= nil orelse R2 =:= []) of
                                    true -> nil;
                                    false -> [lists:reverse(al_cdr(R2)), Dn, Pr, al_nth(1, As), al_nth(2, As)]
                                end;
                            false -> nil
                        end;
                        false -> case ((Op =:= "l.loadx") andalso
                            (Dt =:= "f64") andalso
                            (xa_list_len(As) =:= 5) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                            (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "f64") andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                            al_null(maps:get(xa_air_v_op_arg1(al_nth(1, As)), Hset, nil)) andalso
                            al_null(maps:get(xa_air_v_op_arg1(al_nth(1, As)), Bdefs, nil)) andalso
                            (xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
                            (xa_air_v_op_arg1(al_nth(2, As)) =:= IvBits) andalso
                            (xa_air_v_op_tag(al_nth(3, As)) =:= 'imm-i') andalso
                            (xa_air_v_op_arg1(al_nth(3, As)) =:= 1) andalso
                            (xa_air_v_op_tag(al_nth(4, As)) =:= 'imm-i') andalso
                            (xa_air_v_op_arg1(al_nth(4, As)) =:= 11)) of
                            true -> xa_air_lv_fs_scan_body(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                IvBits,
                                al_put(Bdefs, Dn, true),
                                Vt,
                                Hset,
                                Invs,
                                InvOrd,
                                al_wrap((Nlds + 1))
                            );
                            false -> case ((Dt =:= "f64") andalso (not al_null(xa_air_lv_fs_vop(Op)))) of
                                true -> R1_1 = case (is_list(As) andalso As =/= []) of
                                    true -> xa_air_lv_fs_check_f64(al_nth(0, As), Bdefs, Hset, Vt, Invs, InvOrd);
                                    false -> nil
                                end,
                                R2_1 = case (R1_1 =:= nil orelse R1_1 =:= []) of
                                    true -> nil;
                                    false -> case (Op =:= "l.fsqrt") of
                                        true -> case al_null(al_cdr(As)) of
                                            true -> R1_1;
                                            false -> nil
                                        end;
                                        false -> case (al_pairp(al_cdr(As)) andalso al_null(al_cdr(al_cdr(As)))) of
                                            true -> xa_air_lv_fs_check_f64(al_nth(1, As), Bdefs, Hset, Vt, al_car(R1_1), al_cdr(R1_1));
                                            false -> nil
                                        end
                                    end
                                end,
                                case (R2_1 =:= nil orelse R2_1 =:= []) of
                                    true -> nil;
                                    false ->
                                        xa_air_lv_fs_scan_body(
                                            Insts,
                                            al_wrap((I + 1)),
                                            N,
                                            IvBits,
                                            al_put(Bdefs, Dn, true),
                                            Vt,
                                            Hset,
                                            al_car(R2_1),
                                            al_cdr(R2_1),
                                            Nlds
                                        )
                                end;
                                false -> nil
                            end
                        end
                    end
            end
    end.

%% Count all blocks `b..nb-1` whose terminator references block name `tgt` (excluding `skip-bi`); return `(cnt . last-bi)`.
% local
% -spec xa_air_lv_fs_find_preds(list(), integer(), integer(), any(), integer(), integer(), integer()) -> any().
xa_air_lv_fs_find_preds(Blocks, B, Nb, Tgt, SkipBi, Cnt, Last) ->
    case (B >= Nb) of
        true -> al_cons(Cnt, Last);
        false ->
            Tm = xa_air_blk_term(al_at(Blocks, B)),
            Hit = case (not (B =:= SkipBi)) of
                true ->
                    case (not (Tm =:= nil orelse Tm =:= [])) of
                        true ->
                            xa_air_pwf_names_blk_p(xa_air_term_args(Tm), Tgt);
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_lv_fs_find_preds(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Tgt,
                SkipBi,
                case al_truthy(Hit) of
                    true -> al_wrap((Cnt + 1));
                    false -> Cnt
                end,
                case al_truthy(Hit) of
                    true -> B;
                    false -> Last
                end
            )
    end.

%% Validate step block `sblk`: `add iv-bits 8; fix.word -> jump (hdr v_next invs...)`.
% local
xa_air_lv_fs_step_ok_p(Sblk, HdrNm, Hps, IvBits) ->
    Sis = xa_air_blk_insts(Sblk),
    Stm = xa_air_blk_term(Sblk),
    case (al_pairp(xa_air_blk_params(Sblk)) orelse
        (not (al_len(Sis) =:= 2)) orelse
        (Stm =:= nil orelse Stm =:= []) orelse
        (not (al_str(xa_air_term_op(Stm)) =:= "jump"))) of
        true -> nil;
        false ->
            I0 = al_at(Sis, 0),
            I1 = al_at(Sis, 1),
            D0 = case al_pairp(xa_air_inst_dsts(I0)) of
                true -> xa_air_v_dst_name(al_car(xa_air_inst_dsts(I0)));
                false -> nil
            end,
            D1 = case al_pairp(xa_air_inst_dsts(I1)) of
                true -> xa_air_v_dst_name(al_car(xa_air_inst_dsts(I1)));
                false -> nil
            end,
            A0 = xa_air_inst_args(I0),
            A1 = xa_air_inst_args(I1),
            Bref = al_car(xa_air_term_args(Stm)),
            Bargs = xa_air_v_op_arg2(Bref),
            case (al_str(xa_air_inst_op(I0)) =:= "l.add") of
                true ->
                    case (xa_list_len(A0) =:= 2) of
                        true ->
                            case (xa_air_v_op_tag(al_nth(0, A0)) =:= var) of
                                true ->
                                    case (xa_air_v_op_arg1(al_nth(0, A0)) =:= IvBits) of
                                        true ->
                                            case (xa_air_v_op_tag(al_nth(1, A0)) =:= 'imm-i') of
                                                true ->
                                                    case (xa_air_v_op_arg1(al_nth(1, A0)) =:= 8) of
                                                        true ->
                                                            case (al_str(xa_air_inst_op(I1)) =:= "l.fix.word") of
                                                                true ->
                                                                    case (xa_list_len(A1) =:= 1) of
                                                                        true ->
                                                                            case (xa_air_v_op_tag(al_nth(0, A1)) =:= var) of
                                                                                true ->
                                                                                    case (xa_air_v_op_arg1(al_nth(0, A1)) =:= D0) of
                                                                                        true ->
                                                                                            case (xa_air_v_op_arg1(Bref) =:= HdrNm) of
                                                                                                true ->
                                                                                                    case (is_list(Bargs) andalso Bargs =/= []) of
                                                                                                        true ->
                                                                                                            case (xa_air_v_op_tag(al_car(Bargs)) =:= var) of
                                                                                                                true ->
                                                                                                                    case (xa_air_v_op_arg1(al_car(Bargs)) =:= D1) of
                                                                                                                        true ->
                                                                                                                            xa_air_lv_fs_invs_ok_p(al_cdr(Hps), al_cdr(Bargs));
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
            end
    end.

%% Match a single versioned fast loop header `hbi`; returns spec list or nil.
% local
% -spec xa_air_lv_fs_match_hdr(list(), integer(), integer(), any(), any()) -> any().
xa_air_lv_fs_match_hdr(Blocks, Hbi, Nb, Blkidx, Vt) ->
    Hblk = al_at(Blocks, Hbi),
    Hnm = xa_air_blk_name(Hblk),
    Hps = xa_air_blk_params(Hblk),
    His = xa_air_blk_insts(Hblk),
    Htm = xa_air_blk_term(Hblk),
    case ((not al_truthy(xa_air_lv_fs_has_lf_p(Hnm, 0, al_len(Hnm)))) orelse
        (Hps =:= nil orelse Hps =:= []) orelse
        (not al_truthy(xa_air_v_has_fact_p(xa_air_v_param_facts(al_car(Hps)), "fix"))) orelse
        (Htm =:= nil orelse Htm =:= []) orelse
        (not (al_str(xa_air_term_op(Htm)) =:= "br")) orelse
        (al_len(His) < 2) orelse
        (al_len(His) > 3)) of
        true -> nil;
        false ->
            IvNm = xa_air_v_param_name(al_car(Hps)),
            Hi0 = al_at(His, 0),
            HiLast = al_at(His, al_wrap((al_len(His) - 1))),
            IvBits = case ((al_str(xa_air_inst_op(Hi0)) =:= "l.val.bits") andalso
                al_pairp(xa_air_inst_dsts(Hi0)) andalso
                al_pairp(xa_air_inst_args(Hi0)) andalso
                (xa_air_v_op_tag(al_car(xa_air_inst_args(Hi0))) =:= var) andalso
                (xa_air_v_op_arg1(al_car(xa_air_inst_args(Hi0))) =:= IvNm)) of
                true -> xa_air_v_dst_name(al_car(xa_air_inst_dsts(Hi0)));
                false -> nil
            end,
            LimPair = case (al_len(His) =:= 3) of
                true ->
                    Hi1 = al_at(His, 1),
                    case ((al_str(xa_air_inst_op(Hi1)) =:= "l.val.bits") andalso
                        al_pairp(xa_air_inst_dsts(Hi1)) andalso
                        al_pairp(xa_air_inst_args(Hi1)) andalso
                        (xa_air_v_op_tag(al_car(xa_air_inst_args(Hi1))) =:= var)) of
                        true ->
                            Pidx = xa_air_lv_fs_pidx(Hps, xa_air_v_op_arg1(al_car(xa_air_inst_args(Hi1))), 0),
                            case is_number(Pidx) of
                                true -> al_cons(xa_air_v_dst_name(al_car(xa_air_inst_dsts(Hi1))), Pidx);
                                false -> al_cons(xa_air_v_dst_name(al_car(xa_air_inst_dsts(Hi1))), al_car(xa_air_inst_args(Hi1)))
                            end;
                        false -> nil
                    end;
                false -> [nil]
            end,
            La = xa_air_inst_args(HiLast),
            CNm = case al_pairp(xa_air_inst_dsts(HiLast)) of
                true -> xa_air_v_dst_name(al_car(xa_air_inst_dsts(HiLast)));
                false -> nil
            end,
            Hta = xa_air_term_args(Htm),
            LtOk = ((not (IvBits =:= nil orelse IvBits =:= [])) andalso
                (not (LimPair =:= nil orelse LimPair =:= [])) andalso
                (al_str(xa_air_inst_op(HiLast)) =:= "l.lt") andalso
                (xa_list_len(La) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, La)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, La)) =:= IvBits) andalso
                (xa_air_v_op_tag(al_nth(1, La)) =:= var) andalso
                (al_null(al_car(LimPair)) orelse (xa_air_v_op_arg1(al_nth(1, La)) =:= al_car(LimPair))) andalso
                (xa_air_v_op_tag(al_nth(0, Hta)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Hta)) =:= CNm) andalso
                al_null(xa_air_v_op_arg2(al_nth(1, Hta)))),
            case (not al_truthy(LtOk)) of
                true -> nil;
                false ->
                    Bbi = maps:get(xa_air_v_op_arg1(al_nth(1, Hta)), Blkidx, nil),
                    Bblk = case (Bbi =:= nil orelse Bbi =:= []) of
                        true -> nil;
                        false -> al_at(Blocks, Bbi)
                    end,
                    Btm = case (Bblk =:= nil orelse Bblk =:= []) of
                        true -> nil;
                        false -> xa_air_blk_term(Bblk)
                    end,
                    Hset = xa_air_opt_ll_ren_ps(Hps, "", #{}),
                    case ((Bblk =:= nil orelse Bblk =:= []) orelse
                        al_pairp(xa_air_blk_params(Bblk)) orelse
                        (Btm =:= nil orelse Btm =:= []) orelse
                        (not (al_str(xa_air_term_op(Btm)) =:= "br")) orelse
                        (al_len(xa_air_blk_insts(Bblk)) > 24)) of
                        true -> nil;
                        false ->
                            Bta = xa_air_term_args(Btm),
                            Tbi = maps:get(xa_air_v_op_arg1(al_nth(1, Bta)), Blkidx, nil),
                            Fbi = maps:get(xa_air_v_op_arg1(al_nth(2, Bta)), Blkidx, nil),
                            TStep = case (not (Tbi =:= nil orelse Tbi =:= [])) of
                                true ->
                                    case al_null(xa_air_v_op_arg2(al_nth(1, Bta))) of
                                        true ->
                                            xa_air_lv_fs_step_ok_p(al_at(Blocks, Tbi), Hnm, Hps, IvBits);
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            FStep = case (not (Fbi =:= nil orelse Fbi =:= [])) of
                                true ->
                                    case al_null(xa_air_v_op_arg2(al_nth(2, Bta))) of
                                        true ->
                                            xa_air_lv_fs_step_ok_p(al_at(Blocks, Fbi), Hnm, Hps, IvBits);
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            Sbi = case (al_truthy(FStep) andalso (not al_truthy(TStep))) of
                                true -> Fbi;
                                false -> case (al_truthy(TStep) andalso (not al_truthy(FStep))) of
                                    true -> Tbi;
                                    false -> -1
                                end
                            end,
                            ExitOnTrue = case al_truthy(FStep) of true -> (not al_truthy(TStep)); false -> nil end,
                            case (Sbi < 0) of
                                true -> nil;
                                false ->
                                    Pr = xa_air_lv_fs_find_preds(Blocks, 0, Nb, Hnm, Sbi, 0, -1),
                                    Sc = case (al_car(Pr) =:= 1) of
                                        true ->
                                            xa_air_lv_fs_scan_body(
                                                xa_air_blk_insts(Bblk),
                                                0,
                                                al_len(xa_air_blk_insts(Bblk)),
                                                IvBits,
                                                #{},
                                                Vt,
                                                Hset,
                                                #{},
                                                nil,
                                                0
                                            );
                                        false -> nil
                                    end,
                                    case ((not (Sc =:= nil orelse Sc =:= [])) andalso
                                        (xa_air_v_op_tag(al_nth(0, Bta)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(0, Bta)) =:= al_nth(1, Sc))) of
                                        true ->
                                            HitBi = case al_truthy(ExitOnTrue) of
                                                true -> Tbi;
                                                false -> Fbi
                                            end,
                                            HitBlk = case (HitBi =:= nil orelse HitBi =:= []) of
                                                true -> nil;
                                                false -> al_at(Blocks, HitBi)
                                            end,
                                            HitTm = case (HitBlk =:= nil orelse HitBlk =:= []) of
                                                true -> nil;
                                                false -> xa_air_blk_term(HitBlk)
                                            end,
                                            DirRet = ((not (HitBlk =:= nil orelse HitBlk =:= [])) andalso
                                                al_null(xa_air_blk_params(HitBlk)) andalso
                                                (al_len(xa_air_blk_insts(HitBlk)) =:= 0) andalso
                                                (not (HitTm =:= nil orelse HitTm =:= [])) andalso
                                                (al_str(xa_air_term_op(HitTm)) =:= "ret") andalso
                                                al_null(xa_air_term_attrs(HitTm)) andalso
                                                (xa_list_len(xa_air_term_args(HitTm)) =:= 1) andalso
                                                (xa_air_v_op_tag(al_car(xa_air_term_args(HitTm))) =:= var) andalso
                                                (xa_air_v_op_arg1(al_car(xa_air_term_args(HitTm))) =:= IvNm)),
                                            [Hbi, Bbi, al_cdr(Pr), al_nth(1, La), al_cdr(LimPair), ExitOnTrue, Sc, DirRet];
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

%% Emit `v.broadcast` instructions for invariant `f64` list `invs`, returning `(rev-insts . vmap)`.
% local
% -spec xa_air_lv_fs_emit_bcasts(any(), any(), integer(), any(), any()) -> any().
xa_air_lv_fs_emit_bcasts(Invs, Pfx, K, Acc, Vm) ->
    case (Invs =:= nil orelse Invs =:= []) of
        true -> al_cons(Acc, Vm);
        false ->
            Nm = al_car(Invs),
            Vn = (Pfx ++ ("bc" ++ al_str(K))),
            Vty = [vec, "f64", 2],
            Ins = xa_air_mk_inst([[Vn, Vty]], "v.broadcast", [['imm-type', Vty], [var, Nm]], nil, nil, nil),
            xa_air_lv_fs_emit_bcasts(
                al_cdr(Invs),
                Pfx,
                al_wrap((K + 1)),
                al_cons(Ins, Acc),
                al_put(Vm, Nm, [var, Vn])
            )
    end.

%% Emit vectorized `(vec f64 2)` body instructions for `binsts[i..n-1)`, returning reversed instruction list + mask var.
% local
% -spec xa_air_lv_fs_emit_vbody(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_lv_fs_emit_vbody(Binsts, I, N, Pfx, OffNm, Vm, Acc) ->
    Ins = al_at(Binsts, I),
    Op = al_str(xa_air_inst_op(Ins)),
    As = xa_air_inst_args(Ins),
    Vty = [vec, "f64", 2],
    case (I =:= al_wrap((N - 1))) of
        true ->
            Pr = al_str(xa_air_v_op_arg1(al_nth(0, As))),
            Va = maps:get(xa_air_v_op_arg1(al_nth(1, As)), Vm, nil),
            Vb = maps:get(xa_air_v_op_arg1(al_nth(2, As)), Vm, nil),
            Mnm = (Pfx ++ "vm"),
            Cmp = case (Pr =:= "olt") of
                true -> xa_air_mk_inst([[Mnm, Vty]], "v.cmpgt", [Vb, Va], nil, nil, nil);
                false -> case (Pr =:= "ogt") of
                    true -> xa_air_mk_inst([[Mnm, Vty]], "v.cmpgt", [Va, Vb], nil, nil, nil);
                    false -> xa_air_mk_inst([[Mnm, Vty]], "v.cmpeq", [Va, Vb], nil, nil, nil)
                end
            end,
            al_cons(al_cons(Cmp, Acc), Mnm);
        false ->
            Dn = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
            Vn = (Pfx ++ ("v" ++ al_str(I))),
            Nins = case (Op =:= "l.loadx") of
                true ->
                    xa_air_mk_inst(
                        [[Vn, Vty]],
                        "v.load",
                        [['imm-type', Vty], al_nth(1, As), [var, OffNm]],
                        nil,
                        nil,
                        nil
                    );
                false ->
                    Vop = xa_air_lv_fs_vop(Op),
                    Va_1 = maps:get(xa_air_v_op_arg1(al_nth(0, As)), Vm, nil),
                    xa_air_mk_inst(
                        [[Vn, Vty]],
                        Vop,
                        case (Op =:= "l.fsqrt") of
                            true -> [Va_1];
                            false -> [Va_1, maps:get(xa_air_v_op_arg1(al_nth(1, As)), Vm, nil)]
                        end,
                        nil,
                        nil,
                        nil
                    )
            end,
            xa_air_lv_fs_emit_vbody(
                Binsts,
                al_wrap((I + 1)),
                N,
                Pfx,
                OffNm,
                al_put(Vm, Dn, [var, Vn]),
                al_cons(Nins, Acc)
            )
    end.

%% Redirect `blk-ref` target `old-nm` -> `new-nm` inside terminator operand list `ops`.
% local
xa_air_lv_fs_redir_ops(Ops, OldNm, NewNm, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            O = al_car(Ops),
            xa_air_lv_fs_redir_ops(
                al_cdr(Ops),
                OldNm,
                NewNm,
                al_cons(case ((xa_air_v_op_tag(O) =:= 'blk-ref') andalso (xa_air_v_op_arg1(O) =:= OldNm)) of
                    true -> ['blk-ref', NewNm, xa_air_v_op_arg2(O)];
                    false -> O
                end, Acc)
            )
    end.

%% Build fresh renamed parameter definitions and corresponding `(var ...)` operand list from `hps`.
% local
% -spec xa_air_lv_fs_clone_ps(any(), any(), integer(), any(), any()) -> any().
xa_air_lv_fs_clone_ps(Hps, Pfx, I, Pacc, Vacc) ->
    case (Hps =:= nil orelse Hps =:= []) of
        true -> al_cons(lists:reverse(Pacc), lists:reverse(Vacc));
        false ->
            P = al_car(Hps),
            Nm = (Pfx ++ al_str(I)),
            Fs = xa_air_v_param_facts(P),
            Pd = case (Fs =:= nil orelse Fs =:= []) of
                true -> [Nm, xa_air_v_param_type(P)];
                false -> [Nm, xa_air_v_param_type(P), Fs]
            end,
            xa_air_lv_fs_clone_ps(
                al_cdr(Hps),
                Pfx,
                al_wrap((I + 1)),
                al_cons(Pd, Pacc),
                al_cons([var, Nm], Vacc)
            )
    end.

%% Check whether two AIR block-param lists share exact arity and parameter types.
% local
xa_air_lv_fs_ptys_match_p(Ps1, Ps2) ->
    case ((Ps1 =:= nil orelse Ps1 =:= []) andalso (Ps2 =:= nil orelse Ps2 =:= [])) of
        true -> true;
        false -> case ((Ps1 =:= nil orelse Ps1 =:= []) orelse (Ps2 =:= nil orelse Ps2 =:= [])) of
            true -> nil;
            false -> case (xa_air_v_param_type(al_car(Ps1)) =:= xa_air_v_param_type(al_car(Ps2))) of
                true -> xa_air_lv_fs_ptys_match_p(al_cdr(Ps1), al_cdr(Ps2));
                false -> nil
            end
        end
    end.

%% Apply 2-wide `(vec f64 2)` early-exit search vectorization to matched loop `spec` in `fn`.
% local
xa_air_lv_fs_apply(Fn, Spec) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Hbi = al_nth(0, Spec),
    Bbi = al_nth(1, Spec),
    Pbi = al_nth(2, Spec),
    LimOp = al_nth(3, Spec),
    LimPidx = al_nth(4, Spec),
    ExitOnTrue = al_nth(5, Spec),
    Sc = al_nth(6, Spec),
    DirRet = al_nth(7, Spec),
    Hblk = al_at(Blocks, Hbi),
    Hnm = xa_air_blk_name(Hblk),
    Hps = xa_air_blk_params(Hblk),
    Binsts = xa_air_blk_insts(al_at(Blocks, Bbi)),
    Pblk = al_at(Blocks, Pbi),
    Ptm = xa_air_blk_term(Pblk),
    TailNm = case (al_truthy(DirRet) andalso
        (al_str(xa_air_term_op(Ptm)) =:= "br") andalso
        (xa_list_len(xa_air_term_args(Ptm)) =:= 3)) of
        true ->
            Ta1 = al_nth(1, xa_air_term_args(Ptm)),
            Ta2 = al_nth(2, xa_air_term_args(Ptm)),
            Alt = case (xa_air_v_op_arg1(Ta1) =:= Hnm) of
                true -> Ta2;
                false -> Ta1
            end,
            Anm = case (xa_air_v_op_tag(Alt) =:= 'blk-ref') of
                true -> xa_air_v_op_arg1(Alt);
                false -> nil
            end,
            Abi = case (Anm =:= nil orelse Anm =:= []) of
                true -> nil;
                false -> maps:get(Anm, xa_air_fn_blkidx(Fn), nil)
            end,
            Ablk = case (Abi =:= nil orelse Abi =:= []) of
                true -> nil;
                false -> al_at(Blocks, Abi)
            end,
            case ((not (Ablk =:= nil orelse Ablk =:= [])) andalso
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Ablk), "loop-header")) andalso
                (xa_air_v_op_arg2(Ta1) =:= xa_air_v_op_arg2(Ta2)) andalso
                al_truthy(xa_air_lv_fs_ptys_match_p(xa_air_blk_params(Ablk), Hps))) of
                true -> Anm;
                false -> Hnm
            end;
        false -> Hnm
    end,
    Pfx = xa_air_opt_ll_pick_pfx(0, xa_air_fn_blkidx(Fn), xa_air_fn_valtbl(Fn)),
    PreNm = (Pfx ++ "pre"),
    VhNm = (Pfx ++ "vh"),
    VbNm = (Pfx ++ "vb"),
    VsNm = (Pfx ++ "vs"),
    VhitNm = (Pfx ++ "hit"),
    Pp = xa_air_lv_fs_clone_ps(Hps, (Pfx ++ "pp"), 0, nil, nil),
    Vp = xa_air_lv_fs_clone_ps(Hps, (Pfx ++ "vp"), 0, nil, nil),
    LimBNm = (Pfx ++ "lb"),
    Lim2Nm = (Pfx ++ "l2"),
    PreI0 = case is_number(LimPidx) of
        true -> [xa_air_mk_inst([[LimBNm, "i64"]], "l.val.bits", [al_nth(LimPidx, al_cdr(Pp))], nil, nil, nil)];
        false -> case (is_list(LimPidx) andalso LimPidx =/= []) of
            true -> [xa_air_mk_inst([[LimBNm, "i64"]], "l.val.bits", [LimPidx], nil, nil, nil)];
            false -> nil
        end
    end,
    LimSrc = case (not (LimPidx =:= nil orelse LimPidx =:= [])) of
        true -> [var, LimBNm];
        false -> LimOp
    end,
    PreI1 = al_cons(xa_air_mk_inst([[Lim2Nm, "i64"]], "l.sub", [LimSrc, ['imm-i', 8]], nil, nil, nil), PreI0),
    Bc = xa_air_lv_fs_emit_bcasts(al_nth(0, Sc), Pfx, 0, PreI1, #{}),
    PreBlk = xa_air_mk_blk(
        -1,
        PreNm,
        al_car(Pp),
        xa_air_list_to_vec(lists:reverse(al_car(Bc))),
        xa_air_mk_term("jump", [['blk-ref', VhNm, al_cdr(Pp)]], nil, nil),
        nil
    ),
    ViNm = (Pfx ++ "vi"),
    VcNm = (Pfx ++ "vc"),
    VhBlk = xa_air_mk_blk(
        -1,
        VhNm,
        al_car(Vp),
        xa_air_list_to_vec(
            [
                xa_air_mk_inst([[ViNm, "i64"]], "l.val.bits", [al_car(al_cdr(Vp))], nil, nil, nil),
                xa_air_mk_inst([[VcNm, "b1"]], "l.lt", [[var, ViNm], [var, Lim2Nm]], nil, nil, nil)
            ]
        ),
        xa_air_mk_term(
            "br",
            [[var, VcNm], ['blk-ref', VbNm, nil], ['blk-ref', TailNm, al_cdr(Vp)]],
            nil,
            nil
        ),
        ["loop-header"]
    ),
    OffNm = (Pfx ++ "of"),
    MskNm = (Pfx ++ "mk"),
    HitNm = (Pfx ++ "ht"),
    Vb0 = [xa_air_mk_inst([[OffNm, "i64"]], "l.add", [[var, ViNm], ['imm-i', 11]], nil, nil, nil)],
    Vbr = xa_air_lv_fs_emit_vbody(Binsts, 0, al_len(Binsts), Pfx, OffNm, al_cdr(Bc), Vb0),
    VbIs = lists:reverse([xa_air_mk_inst(
    [[HitNm, "b1"]],
    "l.ne",
    [
        [var, MskNm],
        [
            'imm-i',
            case al_truthy(ExitOnTrue) of
                true -> 0;
                false -> 3
            end
        ]
    ],
    nil,
    nil,
    nil
) | al_cons(xa_air_mk_inst(
    [[MskNm, "i64"]],
    "v.movemask",
    [['imm-type', [vec, "f64", 2]], [var, al_cdr(Vbr)]],
    nil,
    nil,
    nil
), al_car(Vbr))]),
    HitTgt = case al_truthy(DirRet) of
        true -> ['blk-ref', VhitNm, nil];
        false -> ['blk-ref', Hnm, al_cdr(Vp)]
    end,
    VbBlk = xa_air_mk_blk(
        -1,
        VbNm,
        nil,
        xa_air_list_to_vec(VbIs),
        xa_air_mk_term("br", [[var, HitNm], HitTgt, ['blk-ref', VsNm, nil]], nil, nil),
        nil
    ),
    VnNm = (Pfx ++ "vn"),
    VnvNm = (Pfx ++ "nv"),
    VsBlk = xa_air_mk_blk(
        -1,
        VsNm,
        nil,
        xa_air_list_to_vec(
            [
                xa_air_mk_inst([[VnNm, "i64"]], "l.add", [[var, ViNm], ['imm-i', 16]], nil, nil, nil),
                xa_air_mk_inst([[VnvNm, "val"]], "l.fix.word", [[var, VnNm]], ["fix"], nil, [["tag0", true]])
            ]
        ),
        xa_air_mk_term("jump", [['blk-ref', VhNm, al_cons([var, VnvNm], al_cdr(al_cdr(Vp)))]], nil, nil),
        nil
    ),
    Hl0Nm = (Pfx ++ "h0"),
    His0Nm = (Pfx ++ "hc"),
    HdNm = (Pfx ++ "hd"),
    HrNm = (Pfx ++ "hr"),
    HrvNm = (Pfx ++ "hv"),
    VhitBlk = case (not al_truthy(DirRet)) of
        true -> nil;
        false ->
            xa_air_mk_blk(
                -1,
                VhitNm,
                nil,
                xa_air_list_to_vec(
                    [
                        xa_air_mk_inst([[Hl0Nm, "i64"]], "l.and", [[var, MskNm], ['imm-i', 1]], nil, nil, nil),
                        xa_air_mk_inst(
                            [[His0Nm, "b1"]],
                            "l.ne",
                            [
                                [var, Hl0Nm],
                                [
                                    'imm-i',
                                    case al_truthy(ExitOnTrue) of
                                        true -> 0;
                                        false -> 1
                                    end
                                ]
                            ],
                            nil,
                            nil,
                            nil
                        ),
                        xa_air_mk_inst(
                            [[HdNm, "i64"]],
                            "l.select",
                            [[var, His0Nm], ['imm-i', 0], ['imm-i', 8]],
                            nil,
                            nil,
                            nil
                        ),
                        xa_air_mk_inst([[HrNm, "i64"]], "l.add", [[var, ViNm], [var, HdNm]], nil, nil, nil),
                        xa_air_mk_inst([[HrvNm, "val"]], "l.fix.word", [[var, HrNm]], ["fix"], nil, [["tag0", true]])
                    ]
                ),
                xa_air_mk_term("ret", [[var, HrvNm]], nil, nil),
                nil
            )
    end,
    Npblk = xa_air_mk_blk(
        -1,
        xa_air_blk_name(Pblk),
        xa_air_blk_params(Pblk),
        xa_air_blk_insts(Pblk),
        xa_air_mk_term(
            xa_air_term_op(Ptm),
            xa_air_lv_fs_redir_ops(xa_air_term_args(Ptm), Hnm, PreNm, nil),
            xa_air_term_src(Ptm),
            xa_air_term_attrs(Ptm)
        ),
        xa_air_blk_attrs(Pblk)
    ),
    Extra = case al_truthy(DirRet) of
        true -> [PreBlk, VhBlk, VbBlk, VsBlk, VhitBlk];
        false -> [PreBlk, VhBlk, VbBlk, VsBlk]
    end,
    Nfn = xa_air_opt_rebuild_fn(Fn, xa_air_opt_ll_splice_blks(Blocks, 0, Nb, Pbi, Npblk, Extra, nil)),
    case al_truthy(xa_air_opt_loop_fn_ok_p(Nfn)) of
        true ->
            case al_truthy(DirRet) of
                true -> xa_air_opt_l_cfg_dce(Nfn);
                false -> Nfn
            end;
        false -> Fn
    end.

%% Scan `blocks[i..nb)` for the first eligible `_lf` early-exit `f64` search loop and vectorize it.
% local
% -spec xa_air_lv_fs_scan(list(), integer(), integer(), any(), any()) -> any().
xa_air_lv_fs_scan(Blocks, I, Nb, Blkidx, Vt) ->
    case (I >= Nb) of
        true -> nil;
        false ->
            Sp = xa_air_lv_fs_match_hdr(Blocks, I, Nb, Blkidx, Vt),
            case (not (Sp =:= nil orelse Sp =:= [])) of
                true -> Sp;
                false -> xa_air_lv_fs_scan(Blocks, al_wrap((I + 1)), Nb, Blkidx, Vt)
            end
    end.

%% Public 2-wide `(vec f64 2)` early-exit search loop vectorization pass for `-O2` AIR-L functions.
xa_air_opt_lv_f64_search_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    case (Nb < 4) of
        true -> Fn;
        false ->
            Sp = xa_air_lv_fs_scan(Blocks, 0, Nb, xa_air_fn_blkidx(Fn), xa_air_fn_valtbl(Fn)),
            case (Sp =:= nil orelse Sp =:= []) of
                true -> Fn;
                false -> xa_air_lv_fs_apply(Fn, Sp)
            end
    end.

%% Combined SIMD vectorization phase: runs `xa-air-opt-loop-vec-phase` plus 2-wide `f64` early-exit search vectorization.
xa_air_opt_loop_vec_phase_all(Fn, Done, Cnt, Lim) ->
    Pv0 = xa_air_opt_loop_vec_phase(Fn, Done, Cnt, Lim),
    case al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(al_nth(0, Pv0)), "acr-preempt")) of
        true -> Pv0;
        false ->
            Fs = xa_air_opt_lv_f64_search_fn(al_nth(0, Pv0)),
            case (Fs =:= al_nth(0, Pv0)) of
                true -> Pv0;
                false -> [Fs, al_nth(1, Pv0), al_wrap((al_nth(2, Pv0) + 1))]
            end
    end.

%% True when every instruction in AIR-L block `insts[i..n)` is call-free, allocation/write-free, and scalar
%% (keeping call-free SIMD loops outlined preserves full XMM/v128 register availability in JIT callers with cold calls).
% local
% -spec xa_air_l_inl_insts_ok_p(list(), integer(), integer(), any()) -> any().
xa_air_l_inl_insts_ok_p(Insts, I, N, Vt) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Info = xa_air_op_info(Op),
            case ((not (Info =:= nil orelse Info =:= [])) andalso
                (not al_truthy(xa_air_v_any_call_op_p(Op))) andalso
                (not ((al_len(Op) >= 2) andalso (al_at(Op, 0) =:= 118) andalso (al_at(Op, 1) =:= 46))) andalso
                (not (Op =:= "l.alloca")) andalso
                (not (Op =:= "l.clo.self")) andalso
                ((al_nth(4, Info) band 158) =:= 0) andalso
                ((al_nth(5, Info) band 193) =:= 0) andalso
                (not al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(Ins), "unique"))) andalso
                (not al_truthy(xa_air_opt_h_inline_dsts_unique_p(xa_air_inst_dsts(Ins), Vt)))) of
                true -> xa_air_l_inl_insts_ok_p(Insts, al_wrap((I + 1)), N, Vt);
                false -> nil
            end
    end.

%% Validate blocks `b..nb-1` of a post-loop single-caller pure read-only AIR-L leaf loop; return total insts or -1.
% local
% -spec xa_air_l_inl_blks_ok(list(), integer(), integer(), any(), any(), integer(), integer()) -> any().
xa_air_l_inl_blks_ok(Blocks, B, Nb, Vt, Blkidx, Ni, Nret) ->
    case (B >= Nb) of
        true ->
            case (Nret >= 1) of
                true -> Ni;
                false -> -1
            end;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            K = al_len(Insts),
            Ni1 = al_wrap((Ni + K)),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            TmOk = case (not (Tm =:= nil orelse Tm =:= [])) of
                true ->
                    case al_null(xa_air_term_attrs(Tm)) of
                        true ->
                            case al_truthy(xa_air_opt_h_inline_term_refs_valid_p(Tas, Blkidx)) of
                                true ->
                                    case (Top =:= "jump") of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case (Top =:= "br") of
                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                _ ->
                                                    case (Top =:= "switch") of
                                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                        _ ->
                                                            case xa_air_opt_nonuser_trap_p(Top, Tas) of
                                                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                                _ ->
                                                                    case (Top =:= "ret") of
                                                                        true ->
                                                                            case (xa_list_len(Tas) =:= 1) of true -> xa_air_opt_licm_var_p(al_car(Tas)); false -> nil end;
                                                                        false -> nil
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
            end,
            case ((Ni1 =< 120) andalso
                al_truthy(TmOk) andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) andalso
                al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(Blk), Vt)) andalso
                al_truthy(xa_air_opt_ll_params_ok_p(xa_air_blk_params(Blk))) andalso
                al_truthy(xa_air_l_inl_insts_ok_p(Insts, 0, K, Vt))) of
                true ->
                    xa_air_l_inl_blks_ok(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Vt,
                        Blkidx,
                        Ni1,
                        case (Top =:= "ret") of
                            true -> al_wrap((Nret + 1));
                            false -> Nret
                        end
                    );
                false -> -1
            end
    end.

%% Collect eligible post-loop single-caller pure read-only AIR-L leaf-loop candidates `nm -> (fn . ninsts)`.
%% Note: relies on per-instruction `xa-air-l-inl-blks-ok` (zero calls/allocs/writes) rather than stale pre-fixpoint `effects`.
% local
xa_air_l_inl_cands(Fns, Cnts, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            Attrs = xa_air_fn_attrs(Fn),
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            Sites = begin
                C = maps:get(Nm, Cnts, nil),
                case (C =:= nil orelse C =:= []) of
                    true -> 0;
                    false -> C
                end
            end,
            Ok0 = case ((Sites =:= 1) orelse ((Sites =:= 2) andalso (Nb =< 8))) of
                true ->
                    case (xa_air_fn_caps(Fn) =:= 0) of
                        true ->
                            case al_truthy(xa_air_opt_licm_tag_p(Attrs, "loop-opt")) of
                                true ->
                                    ((not al_truthy(xa_air_v_has_attr_p(Attrs, "opt-size"))) andalso
                                        (not al_truthy(xa_air_v_has_attr_p(Attrs, "wasm-compact"))) andalso
                                        (not al_truthy(xa_air_v_has_attr_p(Attrs, "wproof-body"))) andalso
                                        (not al_truthy(xa_air_v_has_attr_p(Attrs, "entry"))) andalso
                                        (not al_truthy(xa_air_v_has_attr_p(Attrs, "ffi-export"))) andalso
                                        (not al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(Fn))) andalso
                                        (xa_list_len(xa_air_fn_rets(Fn)) =:= 1) andalso
                                        (Nb >= 2) andalso
                                        (Nb =< 24) andalso
                                        (xa_list_len(xa_air_blk_params(al_at(Blocks, 0))) =:= xa_list_len(xa_air_fn_params(Fn))) andalso
                                        (not al_truthy(xa_air_opt_h_inline_acyclic_p(Blocks, xa_air_fn_blkidx(Fn)))));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Ni = case al_truthy(Ok0) of
                true -> xa_air_l_inl_blks_ok(Blocks, 0, Nb, xa_air_fn_valtbl(Fn), xa_air_fn_blkidx(Fn), 0, 0);
                false -> -1
            end,
            xa_air_l_inl_cands(
                al_cdr(Fns),
                Cnts,
                case ((Ni >= 0) andalso ((Sites =:= 1) orelse (Ni =< 40))) of
                    true -> al_put(Acc, Nm, al_cons(Fn, Ni));
                    false -> Acc
                end
            )
    end.

%% Inline single-caller pure read-only AIR-L leaf loops into `-O2` callers right before PWF.
xa_air_opt_l_inline_ro_loop_fns(Fns) ->
    Cnts = xa_air_opt_ll_cnt_fns(Fns, #{}),
    Cands = xa_air_l_inl_cands(Fns, Cnts, #{}),
    case (al_len(Cands) =:= 0) of
        true -> Fns;
        false -> xa_air_opt_ll_map_fns(Fns, Cands, nil)
    end.

%% True when block params `ps` (all fact-free) match edge args `args` in exact 1-to-1 `(var p)` order; returns reversed param names or nil.
xa_air_opt_l_fwd_id_names(Ps, Args, Acc) ->
    case ((Ps =:= nil orelse Ps =:= []) andalso (Args =:= nil orelse Args =:= [])) of
        true -> Acc;
        false -> case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
            true -> nil;
            false -> case (al_null(xa_air_v_param_facts(al_car(Ps))) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                (xa_air_v_op_arg1(al_car(Args)) =:= xa_air_v_param_name(al_car(Ps)))) of
                true -> xa_air_opt_l_fwd_id_names(al_cdr(Ps), al_cdr(Args), al_cons(xa_air_v_param_name(al_car(Ps)), Acc));
                false -> nil
            end
        end
    end.

%% Detects an empty non-entry/non-handler/non-loop-header block forwarding its `k >= 1` fact-free params verbatim to `T`,
%% returning `(cons (cons 'fwd-id (cons k T)) param-names)` for single-use checking, else nil.
xa_air_opt_l_fwd_id_cand(Blk) ->
    Bparams = xa_air_blk_params(Blk),
    Binsts = xa_air_blk_insts(Blk),
    case ((xa_air_blk_id(Blk) =:= 0) orelse
        (Bparams =:= nil orelse Bparams =:= []) orelse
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
                al_null(xa_air_term_attrs(Term)) andalso
                al_truthy(begin
                    Top = xa_air_term_op(Term),
                    (case is_list(Top) of
                    true -> Top;
                    false -> al_str(Top)
                end =:= "jump")
                end) andalso
                (is_list(Targs) andalso Targs =/= []) andalso
                al_null(al_cdr(Targs)) andalso
                (not al_truthy(xa_air_opt_tags_has_p(Battrs, "handler"))) andalso
                (not al_truthy(xa_air_opt_tags_has_p(Battrs, "loop-header")))) of
                true ->
                    Tgt = al_car(Targs),
                    case ((xa_air_v_op_tag(Tgt) =:= 'blk-ref') andalso
                        (not (xa_air_v_op_arg1(Tgt) =:= xa_air_blk_name(Blk)))) of
                        true ->
                            Pns = xa_air_opt_l_fwd_id_names(Bparams, xa_air_v_op_arg2(Tgt), nil),
                            case (Pns =:= nil orelse Pns =:= []) of
                                true -> nil;
                                false -> al_cons(['fwd-id' | al_cons(xa_list_len(Pns), xa_air_v_op_arg1(Tgt))], Pns)
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Finds a branch-join shape and its required single-use names before scanning any uses.
xa_air_opt_l_cbr_candidate(Blk) ->
    Bparams = xa_air_blk_params(Blk),
    Insts = xa_air_blk_insts(Blk),
    case ((xa_air_blk_id(Blk) =:= 0) orelse
        (not (is_list(Bparams) andalso Bparams =/= [])) orelse
        al_pairp(al_cdr(Bparams)) orelse
        (al_len(Insts) > 2)) of
        true -> nil;
        false ->
            Bname = xa_air_blk_name(Blk),
            Battrs = xa_air_blk_attrs(Blk),
            Term = xa_air_blk_term(Blk),
            case ((not (Term =:= nil orelse Term =:= [])) andalso
                al_truthy(begin
                    Top = xa_air_term_op(Term),
                    (case is_list(Top) of
                    true -> Top;
                    false -> al_str(Top)
                end =:= "br")
                end) andalso
                al_pairp(xa_air_term_args(Term)) andalso
                al_pairp(al_cdr(xa_air_term_args(Term))) andalso
                al_pairp(al_cdr(al_cdr(xa_air_term_args(Term)))) andalso
                (not al_truthy(xa_air_opt_tags_has_p(Battrs, "handler"))) andalso
                (not al_truthy(xa_air_opt_tags_has_p(Battrs, "loop-header")))) of
                true ->
                    Targs = xa_air_term_args(Term),
                    COp = al_nth(0, Targs),
                    TRef = al_nth(1, Targs),
                    FRef = al_nth(2, Targs),
                    case ((xa_air_v_op_tag(COp) =:= var) andalso
                        (xa_air_v_op_tag(TRef) =:= 'blk-ref') andalso
                        (xa_air_v_op_tag(FRef) =:= 'blk-ref') andalso
                        (not (xa_air_v_op_arg1(TRef) =:= Bname)) andalso
                        (not (xa_air_v_op_arg1(FRef) =:= Bname))) of
                        true ->
                            P = xa_air_v_param_name(al_car(Bparams)),
                            Pty = al_str(xa_air_v_param_type(al_car(Bparams))),
                            Cname = xa_air_v_op_arg1(COp),
                            Ni = al_len(Insts),
                            case ((Ni =:= 0) andalso (Pty =:= "b1") andalso (Cname =:= P)) of
                                true -> [['b1-direct', TRef, FRef] | [P]];
                                false -> case ((Ni =:= 2) andalso (Pty =:= "val")) of
                                    true -> I0 = al_at(Insts, 0),
                                    I1 = al_at(Insts, 1),
                                    D0s = xa_air_inst_dsts(I0),
                                    D1s = xa_air_inst_dsts(I1),
                                    case ((al_str(xa_air_inst_op(I0)) =:= "l.val.bits") andalso
                                        (is_list(D0s) andalso D0s =/= []) andalso
                                        al_null(al_cdr(D0s)) andalso
                                        (al_str(xa_air_v_param_type(al_car(D0s))) =:= "i64") andalso
                                        (xa_air_inst_args(I0) =:= [[var, P]]) andalso
                                        (is_list(D1s) andalso D1s =/= []) andalso
                                        al_null(al_cdr(D1s)) andalso
                                        (xa_air_v_dst_name(al_car(D1s)) =:= Cname)) of
                                        true ->
                                            V1 = xa_air_v_dst_name(al_car(D0s)),
                                            Op1 = al_str(xa_air_inst_op(I1)),
                                            Eq7v = xa_air_opt_match_eq7_var(Op1, xa_air_inst_args(I1)),
                                            case (Eq7v =:= V1) of
                                                true ->
                                                    [[
    case (Op1 =:= "l.eq") of
        true -> 'val-is-nil';
        false -> 'val-not-nil'
    end,
    TRef,
    FRef
] | [P, V1, Cname]];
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
            end
    end.

%% Tests only the SSA names whose single-use status matters for a threading candidate.
xa_air_opt_l_cbr_single_uses_p(Names, UsesM) ->
    case (Names =:= nil orelse Names =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (maps:get(al_car(Names), UsesM, nil) =:= 1) of
                true ->
                    xa_air_opt_l_cbr_single_uses_p(al_cdr(Names), UsesM);
                false -> nil
            end
    end.

%% True when an AIR fact list proves a static vector lookup-table kind (`vec` or packed typed vector).
% local
xa_air_opt_licm_vec_kind_p(Facts) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Facts)) andalso
            (al_car(al_car(Facts)) =:= "kind") andalso
            al_pairp(al_cdr(al_car(Facts))) andalso
            (al_nth(1, al_car(Facts)) =:= "vec")) of
            true -> true;
            false -> xa_air_opt_licm_vec_kind_p(al_cdr(Facts))
        end
    end.

%% True for a static data-section string or vector LUT constant `(h.const (data sym))` (2 insns on x86-64, 3 on AArch64);
%% never matches boxed `f64` data constants so branchless `fabs` and cold-path box-sinking patterns stay intact.
xa_air_opt_licm_dconst_p(Ins) ->
    Dsts = xa_air_inst_dsts(Ins),
    Args = xa_air_inst_args(Ins),
    Facts = xa_air_inst_facts(Ins),
    case (is_list(Dsts) andalso Dsts =/= []) of
        true ->
            case (al_nth(1, al_car(Dsts)) =:= "val") of
                true ->
                    case (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "h.const") of
                        true ->
                            case (is_list(Args) andalso Args =/= []) of
                                true ->
                                    case al_null(al_cdr(Args)) of
                                        true ->
                                            case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-data') of
                                                true ->
                                                    case xa_air_opt_licm_str_kind_p(Facts) of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            case xa_air_opt_licm_vec_kind_p(Facts) of
                                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                _ ->
                                                                    xa_air_opt_licm_pvec_kind_p(Facts)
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
    end.

%% True when `ins` is a static lookup-table string (`(attr slen N)` with `N >= 128`) worth hoisting past cold safepoints.
% local
xa_air_opt_licm_lut_str_p(Ins) ->
    Sl = xa_air_opt_kb_attr_int(xa_air_inst_attrs(Ins), "slen"),
    ((not (Sl =:= nil orelse Sl =:= [])) andalso (Sl >= 128)).

%% True when candidate `c` in a non-cold block is worth hoisting on its own under the register-pressure budget.
xa_air_opt_licm_want_p(C, SkipP, Cx) ->
    case (not (C =:= nil orelse C =:= [])) of
        true ->
            case (not al_truthy(SkipP)) of
                true ->
                    case case (not al_truthy(al_at(Cx, 5))) of
                        true ->
                            case (not al_truthy(al_at(Cx, 10))) of true -> xa_air_opt_licm_fconst_p(C); false -> nil end;
                        false -> nil
                    end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(xa_air_opt_licm_dconst_p(C)) of
                                true ->
                                    case ((not al_truthy(al_at(Cx, 5))) andalso (not al_truthy(al_at(Cx, 10)))) of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            xa_air_opt_licm_lut_str_p(C)
                                    end;
                                false -> nil
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Counts non-cold blocks/insts and total blocks against LICM's small-loop pressure-measurement bound.
% -spec xa_air_opt_licm_small_hot_p(any(), any(), any(), integer(), integer()) -> any().
xa_air_opt_licm_small_hot_p(Bids, Bm, Blocks, Nb, Ni) ->
    xa_air_opt_licm_small_hot_loop(Bids, Bm, Blocks, Nb, Ni, 0).

%% Tail-recursive bound check: hot_blks <= 64, hot_insts <= 700, total_blks <= 220 (covers unrolled LUT loops like base64).
% local
% -spec xa_air_opt_licm_small_hot_loop(any(), any(), any(), integer(), integer(), integer()) -> any().
xa_air_opt_licm_small_hot_loop(Bids, Bm, Blocks, Nb, Ni, Tot) ->
    case ((Nb > 64) orelse (Ni > 700) orelse (Tot > 220)) of
        true -> nil;
        false -> case (Bids =:= nil orelse Bids =:= []) of
            true -> true;
            false -> case al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_at(Blocks, al_car(Bids))), "cold")) of
                true -> xa_air_opt_licm_small_hot_loop(al_cdr(Bids), Bm, Blocks, Nb, Ni, al_wrap((Tot + 1)));
                false -> xa_air_opt_licm_small_hot_loop(
                    al_cdr(Bids),
                    Bm,
                    Blocks,
                    al_wrap((Nb + 1)),
                    al_wrap((Ni + al_len(maps:get(al_car(Bids), Bm, nil)))),
                    al_wrap((Tot + 1))
                )
            end
        end
    end.

%% Records zero-cost `l.val.bits` and `l.fix.word` copy aliases of one block's staying instructions into `amap`.
% local
% -spec xa_air_opt_licm_alias_insts(list(), integer(), integer(), any(), any()) -> any().
xa_air_opt_licm_alias_insts(Insts, I, N, Hs, Amap) ->
    case (I >= N) of
        true -> Amap;
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            Args = xa_air_inst_args(Ins),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            Ok = case (not al_truthy(xa_air_opt_licm_moved_p(Ins, Hs))) of
                true ->
                    case (is_list(Dsts) andalso Dsts =/= []) of
                        true ->
                            case al_null(al_cdr(Dsts)) of
                                true ->
                                    case ((Op =:= "l.val.bits") orelse (Op =:= "l.fix.word")) of
                                        true ->
                                            case (is_list(Args) andalso Args =/= []) of
                                                true ->
                                                    case al_null(al_cdr(Args)) of true -> xa_air_opt_licm_var_p(al_car(Args)); false -> nil end;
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
            case (not al_truthy(Ok)) of
                true -> xa_air_opt_licm_alias_insts(Insts, al_wrap((I + 1)), N, Hs, Amap);
                false ->
                    Dn = al_nth(0, al_car(Dsts)),
                    Sn = al_nth(1, al_car(Args)),
                    xa_air_opt_licm_alias_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Hs,
                        case ((Dn =:= Sn) orelse maps:is_key(Dn, Amap)) of
                            true -> Amap;
                            false -> al_put(Amap, Dn, [var, Sn])
                        end
                    )
            end
    end.

%% Builds a pressure-estimation alias map layering zero-cost `val.bits`/`fix.word` copies onto `msub`.
xa_air_opt_licm_alias_map(Bids, Bm, Blocks, Hs, Msub) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Msub;
        false ->
            B = al_car(Bids),
            xa_air_opt_licm_alias_map(
                al_cdr(Bids),
                Bm,
                Blocks,
                Hs,
                case al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_at(Blocks, B)), "cold")) of
                    true -> Msub;
                    false ->
                        Iv = maps:get(B, Bm, nil),
                        xa_air_opt_licm_alias_insts(Iv, 0, al_len(Iv), Hs, Msub)
                end
            )
    end.

%% True when any instruction in `insts[i..n)` reads SSA variable `dn` (resolved through `msub`).
% local
% -spec xa_air_opt_licm_insts_read_p(list(), integer(), integer(), any(), any()) -> boolean().
xa_air_opt_licm_insts_read_p(Insts, I, N, Dn, Msub) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_air_opt_licm_vars_has_p(
            xa_air_opt_licm_term_vars(xa_air_inst_args(al_at(Insts, I)), nil),
            Dn,
            Msub
        )) of
            true -> true;
            false -> xa_air_opt_licm_insts_read_p(Insts, al_wrap((I + 1)), N, Dn, Msub)
        end
    end.

%% True when any name in `vs` resolves through `msub` to `dn`.
% local
% -spec xa_air_opt_licm_vars_has_p(any(), any(), any()) -> boolean().
xa_air_opt_licm_vars_has_p(Vs, Dn, Msub) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> nil;
        false -> case (xa_air_opt_licm_resolve(al_car(Vs), Msub, 0) =:= Dn) of
            true -> true;
            false -> xa_air_opt_licm_vars_has_p(al_cdr(Vs), Dn, Msub)
        end
    end.

%% Counts distinct non-cold loop blocks reading `dn` (capped at 3).
% local
% -spec xa_air_opt_licm_use_blks(any(), any(), any(), any(), any(), integer()) -> integer().
xa_air_opt_licm_use_blks(Dn, Bids, Bm, Blocks, Msub, Cnt) ->
    case ((Bids =:= nil orelse Bids =:= []) orelse (Cnt >= 3)) of
        true -> Cnt;
        false -> B = al_car(Bids),
        Blk = al_at(Blocks, B),
        case al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "cold")) of
            true -> xa_air_opt_licm_use_blks(Dn, al_cdr(Bids), Bm, Blocks, Msub, Cnt);
            false ->
                Iv = maps:get(B, Bm, nil),
                Tm = xa_air_blk_term(Blk),
                Hit = case xa_air_opt_licm_insts_read_p(Iv, 0, al_len(Iv), Dn, Msub) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case (not (Tm =:= nil orelse Tm =:= [])) of
                            true ->
                                xa_air_opt_licm_vars_has_p(xa_air_opt_licm_term_vars(xa_air_term_args(Tm), nil), Dn, Msub);
                            false -> nil
                        end
                end,
                xa_air_opt_licm_use_blks(
                    Dn,
                    al_cdr(Bids),
                    Bm,
                    Blocks,
                    Msub,
                    case al_truthy(Hit) of
                        true -> al_wrap((Cnt + 1));
                        false -> Cnt
                    end
                )
        end
    end.

%% Promotes optional length loads that either merge >= 2 duplicate loads or are already live across >= 3 non-cold blocks.
xa_air_opt_licm_trim_opt(Us, Groups, Subst, Opt, Bids, Bm, Cx) ->
    case (al_len(Opt) =:= 0) of
        true -> Opt;
        false ->
            xa_air_opt_licm_trim_opt_loop(
                Us,
                Groups,
                xa_air_opt_licm_merge_subst(Subst, al_at(Cx, 8)),
                Opt,
                Bids,
                Bm,
                al_at(Cx, 4)
            )
    end.

%% Counts total operand references to `dn` (resolved through `msub`) in `insts[i..n)` up to cap `lim`.
% local
% -spec xa_air_opt_licm_insts_rcnt(list(), integer(), integer(), any(), any(), integer(), integer()) -> integer().
xa_air_opt_licm_insts_rcnt(Insts, I, N, Dn, Msub, Cnt, Lim) ->
    case ((I >= N) orelse (Cnt >= Lim)) of
        true -> Cnt;
        false -> xa_air_opt_licm_insts_rcnt(
            Insts,
            al_wrap((I + 1)),
            N,
            Dn,
            Msub,
            xa_air_opt_licm_vars_cnt(
                xa_air_opt_licm_term_vars(xa_air_inst_args(al_at(Insts, I)), nil),
                Dn,
                Msub,
                Cnt,
                Lim
            ),
            Lim
        )
    end.

%% Counts names in `vs` resolving through `msub` to `dn`, stopping at `lim`.
% local
% -spec xa_air_opt_licm_vars_cnt(any(), any(), any(), integer(), integer()) -> integer().
xa_air_opt_licm_vars_cnt(Vs, Dn, Msub, Cnt, Lim) ->
    case ((Vs =:= nil orelse Vs =:= []) orelse (Cnt >= Lim)) of
        true -> Cnt;
        false -> case (xa_air_opt_licm_resolve(al_car(Vs), Msub, 0) =:= Dn) of
            true -> xa_air_opt_licm_vars_cnt(al_cdr(Vs), Dn, Msub, al_wrap((Cnt + 1)), Lim);
            false -> xa_air_opt_licm_vars_cnt(al_cdr(Vs), Dn, Msub, Cnt, Lim)
        end
    end.

%% Counts total non-cold loop reads of `dn` up to cap `lim`.
% local
% -spec xa_air_opt_licm_use_cnt(any(), any(), any(), any(), any(), integer(), integer()) -> integer().
xa_air_opt_licm_use_cnt(Dn, Bids, Bm, Blocks, Msub, Cnt, Lim) ->
    case ((Bids =:= nil orelse Bids =:= []) orelse (Cnt >= Lim)) of
        true -> Cnt;
        false -> B = al_car(Bids),
        Blk = al_at(Blocks, B),
        case al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "cold")) of
            true -> xa_air_opt_licm_use_cnt(Dn, al_cdr(Bids), Bm, Blocks, Msub, Cnt, Lim);
            false ->
                Iv = maps:get(B, Bm, nil),
                xa_air_opt_licm_use_cnt(
                    Dn,
                    al_cdr(Bids),
                    Bm,
                    Blocks,
                    Msub,
                    xa_air_opt_licm_insts_rcnt(Iv, 0, al_len(Iv), Dn, Msub, Cnt, Lim),
                    Lim
                )
        end
    end.

%% Tail-recursive walk backing `xa-air-opt-licm-trim-opt`.
% local
xa_air_opt_licm_trim_opt_loop(Us, Groups, Msub, Opt, Bids, Bm, Blocks) ->
    case ((Us =:= nil orelse Us =:= []) orelse (al_len(Opt) =:= 0)) of
        true -> Opt;
        false ->
            Ins = al_car(Us),
            Dn = al_nth(0, al_car(xa_air_inst_dsts(Ins))),
            InOpt = maps:is_key(Dn, Opt),
            LdP = case al_truthy(InOpt) of
                true ->
                    (xa_air_opt_licm_op_class(xa_air_opt_licm_opstr(xa_air_inst_op(Ins))) =:= load);
                false -> nil
            end,
            LutP = case al_truthy(InOpt) of
                true ->
                    case (not al_truthy(LdP)) of
                        true ->
                            case al_truthy(xa_air_opt_licm_dconst_p(Ins)) of
                                true ->
                                    xa_air_opt_licm_lut_str_p(Ins);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Promo = case case al_truthy(LdP) of
                true ->
                    (al_pairp(maps:get(Dn, Groups, nil)) orelse
                        (xa_air_opt_licm_use_blks(Dn, Bids, Bm, Blocks, Msub, 0) >= 3));
                false -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(LutP) of
                        true ->
                            (xa_air_opt_licm_use_cnt(Dn, Bids, Bm, Blocks, Msub, 0, 4) >= 4);
                        false -> nil
                    end
            end,
            xa_air_opt_licm_trim_opt_loop(
                al_cdr(Us),
                Groups,
                Msub,
                case al_truthy(Promo) of
                    true -> maps:remove(Dn, Opt);
                    false -> Opt
                end,
                Bids,
                Bm,
                Blocks
            )
    end.

%% True when `xnm` is a provably narrow `i64` (`|x| <= 2^50`) so `(x << 3) + 8*k` (|8*k| <= 2^40) never wraps `i64`.
% local
% -spec xa_air_opt_l_narrow50_p(any(), any(), any(), integer()) -> boolean().
xa_air_opt_l_narrow50_p(Xnm, Valtbl, Blocks, Depth) ->
    case (Depth >= 3) of
        true -> nil;
        false ->
            Ent = maps:get(Xnm, Valtbl, nil),
            Dty = case ((is_list(Ent) andalso Ent =/= []) andalso (not al_null(al_nth(1, Ent)))) of
                true -> al_str(al_nth(1, Ent));
                false -> ""
            end,
            Dop = case ((is_list(Ent) andalso Ent =/= []) andalso (not al_null(al_nth(5, Ent)))) of
                true -> al_str(al_nth(5, Ent));
                false -> ""
            end,
            case (not (Dty =:= "i64")) of
                true -> nil;
                false -> case ((Dop =:= "l.sext") orelse (Dop =:= "l.zext")) of
                    true -> Site = xa_air_opt_licm_site(Xnm, Valtbl, Blocks),
                    Sargs = case ((not (Site =:= nil orelse Site =:= [])) andalso (not al_null(al_nth(1, Site)))) of
                        true -> xa_air_inst_args(al_nth(1, Site));
                        false -> nil
                    end,
                    SrcOp = case ((is_list(Sargs) andalso Sargs =/= []) andalso
                        (xa_air_v_op_tag(al_car(Sargs)) =:= 'imm-type') andalso
                        al_pairp(al_cdr(Sargs))) of
                        true -> al_nth(1, Sargs);
                        false -> case (is_list(Sargs) andalso Sargs =/= []) of
                            true -> al_car(Sargs);
                            false -> nil
                        end
                    end,
                    Sw = case (SrcOp =:= nil orelse SrcOp =:= []) of
                        true -> 0;
                        false -> xa_air_opt_kb_width(xa_air_v_op_type(SrcOp, Valtbl))
                    end,
                    ((Sw > 0) andalso (Sw =< 32));
                    false -> case (Dop =:= "l.and") of
                        true -> Site_1 = xa_air_opt_licm_site(Xnm, Valtbl, Blocks),
                        Sargs_1 = case ((not (Site_1 =:= nil orelse Site_1 =:= [])) andalso (not al_null(al_nth(1, Site_1)))) of
                            true -> xa_air_inst_args(al_nth(1, Site_1));
                            false -> nil
                        end,
                        ((is_list(Sargs_1) andalso Sargs_1 =/= []) andalso
                            al_pairp(al_cdr(Sargs_1)) andalso
                            (((xa_air_v_op_tag(al_nth(0, Sargs_1)) =:= 'imm-i') andalso
                                    (xa_air_v_op_arg1(al_nth(0, Sargs_1)) >= 0) andalso
                                    (xa_air_v_op_arg1(al_nth(0, Sargs_1)) =< 1125899906842624)) orelse
                                ((xa_air_v_op_tag(al_nth(1, Sargs_1)) =:= 'imm-i') andalso
                                    (xa_air_v_op_arg1(al_nth(1, Sargs_1)) >= 0) andalso
                                    (xa_air_v_op_arg1(al_nth(1, Sargs_1)) =< 1125899906842624))));
                        false -> case (Dop =:= "l.sar") of
                            true -> Site_2 = xa_air_opt_licm_site(Xnm, Valtbl, Blocks),
                            Sargs_2 = case ((not (Site_2 =:= nil orelse Site_2 =:= [])) andalso (not al_null(al_nth(1, Site_2)))) of
                                true -> xa_air_inst_args(al_nth(1, Site_2));
                                false -> nil
                            end,
                            case (is_list(Sargs_2) andalso Sargs_2 =/= []) of
                                true ->
                                    case al_pairp(al_cdr(Sargs_2)) of
                                        true ->
                                            case case (xa_air_v_op_tag(al_nth(1, Sargs_2)) =:= 'imm-i') of
                                                true ->
                                                    case al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_nth(1, Sargs_2)))) of
                                                        true ->
                                                            ((xa_air_v_op_arg1(al_nth(1, Sargs_2)) band 63) >= 13);
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    case (xa_air_v_op_tag(al_nth(0, Sargs_2)) =:= var) of
                                                        true ->
                                                            xa_air_opt_l_narrow50_p(xa_air_v_op_arg1(al_nth(0, Sargs_2)), Valtbl, Blocks, al_wrap((Depth + 1)));
                                                        false -> nil
                                                    end
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                            false -> case (Dop =:= "l.shr") of
                                true -> Site_3 = xa_air_opt_licm_site(Xnm, Valtbl, Blocks),
                                Sargs_3 = case ((not (Site_3 =:= nil orelse Site_3 =:= [])) andalso (not al_null(al_nth(1, Site_3)))) of
                                    true -> xa_air_inst_args(al_nth(1, Site_3));
                                    false -> nil
                                end,
                                case (is_list(Sargs_3) andalso Sargs_3 =/= []) of
                                    true ->
                                        case al_pairp(al_cdr(Sargs_3)) of
                                            true ->
                                                case (xa_air_v_op_tag(al_nth(1, Sargs_3)) =:= 'imm-i') of
                                                    true ->
                                                        case al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_nth(1, Sargs_3)))) of
                                                            true ->
                                                                ((xa_air_v_op_arg1(al_nth(1, Sargs_3)) band 63) >= 14);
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

%% Extended `(l.sar (l.add (l.shl x 3) 8*k) 3)` -> `(l.add x k)` matcher for narrow50 `x` (sext/zext, masked, shifted).
xa_air_opt_l_match_sar3_add_ext(A0, DefM, Valtbl, Blocks) ->
    case (not (xa_air_v_op_tag(A0) =:= var)) of
        true -> nil;
        false ->
            Da = maps:get(xa_air_v_op_arg1(A0), DefM, nil),
            case (not ((is_list(Da) andalso Da =/= []) andalso
                (al_car(Da) =:= 'add-imm') andalso
                (xa_air_v_op_tag(al_nth(1, Da)) =:= var))) of
                true -> nil;
                false ->
                    K8 = al_nth(2, Da),
                    Ds = maps:get(xa_air_v_op_arg1(al_nth(1, Da)), DefM, nil),
                    case (is_number(K8) andalso
                        (not is_float(K8)) andalso
                        (al_mod(K8, 8) == 0) andalso
                        (K8 >= -1099511627776) andalso
                        (K8 =< 1099511627775) andalso
                        (is_list(Ds) andalso Ds =/= []) andalso
                        (al_car(Ds) =:= shl) andalso
                        (al_nth(2, Ds) == 3) andalso
                        (xa_air_v_op_tag(al_nth(1, Ds)) =:= var) andalso
                        al_truthy(xa_air_opt_l_narrow50_p(xa_air_v_op_arg1(al_nth(1, Ds)), Valtbl, Blocks, 0))) of
                        true -> al_cons(al_nth(1, Ds), al_div(K8, 8));
                        false -> nil
                    end
            end
    end.

%% True when `op` is a shift-factorable modular `i64` binary op (`l.or`/`l.and`/`l.xor`/`l.add`/`l.sub`).
% local
% -spec xa_air_opt_sf_op_p(any()) -> boolean().
xa_air_opt_sf_op_p(Op) ->
    ((Op =:= "l.or") orelse
        (Op =:= "l.and") orelse
        (Op =:= "l.xor") orelse
        (Op =:= "l.add") orelse
        (Op =:= "l.sub")).

%% Returns true when any block in `blocks[b..nb)` has an `l.shl` instruction (cross-block factoring candidate).
% local
% -spec xa_air_opt_sf_has_cand_p(list(), integer(), integer()) -> boolean().
xa_air_opt_sf_has_cand_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false -> case al_truthy(begin
            Iv = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_opt_sf_has_shl_is(Iv, 0, al_len(Iv))
        end) of
            true -> true;
            false -> xa_air_opt_sf_has_cand_p(Blocks, al_wrap((B + 1)), Nb)
        end
    end.

% local
% -spec xa_air_opt_sf_has_shl_is(list(), integer(), integer()) -> boolean().
xa_air_opt_sf_has_shl_is(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case (xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Insts, I))) =:= "l.shl") of
            true -> true;
            false -> xa_air_opt_sf_has_shl_is(Insts, al_wrap((I + 1)), N)
        end
    end.

%% Collect SSA vars that feed a `l.sar _ 3` (directly or through pure `sf-op` chains) in reverse-RPO.
% local
% -spec xa_air_opt_sf_sar3_uses(any(), list(), any()) -> any().
xa_air_opt_sf_sar3_uses(Rrpo, Blocks, Acc) ->
    case (Rrpo =:= nil orelse Rrpo =:= []) of
        true -> Acc;
        false ->
            Iv = xa_air_blk_insts(al_at(Blocks, al_car(Rrpo))),
            xa_air_opt_sf_sar3_uses(
                al_cdr(Rrpo),
                Blocks,
                xa_air_opt_sf_sar3_is(Iv, al_wrap((al_len(Iv) - 1)), Acc)
            )
    end.

%% Counts direct `(l.sar v 3)` uses and propagates transitive shift-factor demand backward over one block.
% local
% -spec xa_air_opt_sf_sar3_is(list(), integer(), any()) -> any().
xa_air_opt_sf_sar3_is(Insts, I, Acc) ->
    case (I < 0) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            D0 = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            Acc1 = case ((Op =:= "l.sar") andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)) andalso
                (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                (al_nth(1, Args) =:= ['imm-i', 3])) of
                true -> Vn = xa_air_v_op_arg1(al_nth(0, Args)),
                C = maps:get(Vn, Acc, nil),
                al_put(Acc, Vn, case is_number(C) of
    true -> al_wrap((C + 1));
    false -> 1
end);
                false -> case ((not (D0 =:= nil orelse D0 =:= [])) andalso
                    maps:is_key(D0, Acc) andalso
                    al_truthy(xa_air_opt_sf_op_p(Op)) andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    al_pairp(al_cdr(Args))) of
                    true -> A0 = al_nth(0, Args),
                    A1 = al_nth(1, Args),
                    M1 = case (xa_air_v_op_tag(A0) =:= var) of
                        true -> al_put(Acc, xa_air_v_op_arg1(A0), true);
                        false -> Acc
                    end,
                    case (xa_air_v_op_tag(A1) =:= var) of
                        true -> al_put(M1, xa_air_v_op_arg1(A1), true);
                        false -> M1
                    end;
                    false -> Acc
                end
            end,
            xa_air_opt_sf_sar3_is(Insts, al_wrap((I - 1)), Acc1)
    end.

%% Looks up an SSA variable's whole-function use count, returning 0 when absent.
% local
% -spec xa_air_opt_sf_uses(any(), any()) -> integer().
xa_air_opt_sf_uses(UsesM, Vn) ->
    C = maps:get(Vn, UsesM, nil),
    case (C =:= nil orelse C =:= []) of
        true -> 0;
        false -> C
    end.

%% Updates `fit61-m` (and `fit60-m` via 2nd map) for one `i64` instruction whose output provably fits signed 61 bits (or ±2^58).
% local
xa_air_opt_sf_track_fit61(D0, Op, Args, Valtbl, Fit61M, Fit60M, LtM, Ge0M) ->
    F61 = case ((Op =:= "l.ctz") orelse (Op =:= "l.clz") orelse (Op =:= "l.popcnt")) of
        true -> al_put(Fit61M, D0, true);
        false -> case (Op =:= "l.zext") of
            true -> S = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')) of
                true -> al_nth(1, Args);
                false -> al_car(Args)
            end,
            Sty = case (S =:= nil orelse S =:= []) of
                true -> "";
                false -> al_str(xa_air_v_op_type(S, Valtbl))
            end,
            case ((Sty =:= "b1") orelse (Sty =:= "i8") orelse (Sty =:= "i16") orelse (Sty =:= "i32")) of
                true -> al_put(Fit61M, D0, true);
                false -> Fit61M
            end;
            false -> case (Op =:= "l.sext") of
                true -> S_1 = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')) of
                    true -> al_nth(1, Args);
                    false -> al_car(Args)
                end,
                Sty_1 = case (S_1 =:= nil orelse S_1 =:= []) of
                    true -> "";
                    false -> al_str(xa_air_v_op_type(S_1, Valtbl))
                end,
                case ((Sty_1 =:= "i8") orelse (Sty_1 =:= "i16") orelse (Sty_1 =:= "i32")) of
                    true -> al_put(Fit61M, D0, true);
                    false -> Fit61M
                end;
                false -> case ((Op =:= "l.sar") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                    true -> A0 = al_nth(0, Args),
                    A1 = al_nth(1, Args),
                    case (((xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                            al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(A1))) andalso
                            ((xa_air_v_op_arg1(A1) band 63) >= 3)) orelse
                        al_truthy(xa_air_opt_l_op_fit61_p(A0, Fit61M, Valtbl))) of
                        true -> al_put(Fit61M, D0, true);
                        false -> Fit61M
                    end;
                    false -> case ((Op =:= "l.shr") andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        al_pairp(al_cdr(Args)) andalso
                        (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                        al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_nth(1, Args)))) andalso
                        ((xa_air_v_op_arg1(al_nth(1, Args)) band 63) >= 4)) of
                        true -> al_put(Fit61M, D0, true);
                        false -> case ((Op =:= "l.and") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                            true -> A0_1 = al_nth(0, Args),
                            A1_1 = al_nth(1, Args),
                            case (((xa_air_v_op_tag(A0_1) =:= 'imm-i') andalso
                                    (xa_air_v_op_arg1(A0_1) >= 0) andalso
                                    (xa_air_v_op_arg1(A0_1) =< 1152921504606846975)) orelse
                                ((xa_air_v_op_tag(A1_1) =:= 'imm-i') andalso
                                    (xa_air_v_op_arg1(A1_1) >= 0) andalso
                                    (xa_air_v_op_arg1(A1_1) =< 1152921504606846975)) orelse
                                (al_truthy(xa_air_opt_l_op_fit61_p(A0_1, Fit61M, Valtbl)) andalso
                                    al_truthy(xa_air_opt_l_op_fit61_p(A1_1, Fit61M, Valtbl)))) of
                                true -> al_put(Fit61M, D0, true);
                                false -> Fit61M
                            end;
                            false -> case (((Op =:= "l.or") orelse (Op =:= "l.xor")) andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_pairp(al_cdr(Args)) andalso
                                al_truthy(xa_air_opt_l_op_fit61_p(al_nth(0, Args), Fit61M, Valtbl)) andalso
                                al_truthy(xa_air_opt_l_op_fit61_p(al_nth(1, Args), Fit61M, Valtbl))) of
                                true -> al_put(Fit61M, D0, true);
                                false -> case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    al_pairp(al_cdr(Args))) of
                                    true -> A0_2 = al_nth(0, Args),
                                    A1_2 = al_nth(1, Args),
                                    Sp = (Op =:= "l.sub"),
                                    V = case (xa_air_v_op_tag(A0_2) =:= var) of
                                        true -> xa_air_v_op_arg1(A0_2);
                                        false -> nil
                                    end,
                                    K = case ((xa_air_v_op_tag(A1_2) =:= 'imm-i') andalso
                                        al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(A1_2)))) of
                                        true -> xa_air_v_op_arg1(A1_2);
                                        false -> nil
                                    end,
                                    case ((not (V =:= nil orelse V =:= [])) andalso
                                        (not (K =:= nil orelse K =:= [])) andalso
                                        maps:is_key(V, Fit60M) andalso
                                        (K >= -1048576) andalso
                                        (K =< 1048576)) of
                                        true -> al_put(Fit61M, D0, true);
                                        false -> case ((not al_truthy(Sp)) andalso
                                            (not (V =:= nil orelse V =:= [])) andalso
                                            (not (K =:= nil orelse K =:= [])) andalso
                                            (K >= 1) andalso
                                            al_truthy(begin
                                                Lm = maps:get(V, LtM, nil),
                                                (is_number(Lm) andalso (K =< Lm))
                                            end)) of
                                            true -> al_put(Fit61M, D0, true);
                                            false -> case (al_truthy(Sp) andalso
                                                (not (V =:= nil orelse V =:= [])) andalso
                                                (not (K =:= nil orelse K =:= [])) andalso
                                                (K >= 1) andalso
                                                (K =< 64) andalso
                                                maps:is_key(V, Ge0M)) of
                                                true -> al_put(Fit61M, D0, true);
                                                false -> Fit61M
                                            end
                                        end
                                    end;
                                    false -> Fit61M
                                end
                            end
                        end
                    end
                end
            end
        end
    end,
    F60 = case ((Op =:= "l.ctz") orelse
        (Op =:= "l.clz") orelse
        (Op =:= "l.popcnt") orelse
        (Op =:= "l.sext") orelse
        (Op =:= "l.zext")) of
        true -> case maps:is_key(D0, F61) of
            true -> al_put(Fit60M, D0, true);
            false -> Fit60M
        end;
        false -> case ((Op =:= "l.and") andalso
            (is_list(Args) andalso Args =/= []) andalso
            al_pairp(al_cdr(Args)) andalso
            (((xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_nth(0, Args)) >= 0) andalso
                    (xa_air_v_op_arg1(al_nth(0, Args)) =< 288230376151711743)) orelse
                ((xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_nth(1, Args)) >= 0) andalso
                    (xa_air_v_op_arg1(al_nth(1, Args)) =< 288230376151711743)))) of
            true -> al_put(Fit60M, D0, true);
            false -> case ((Op =:= "l.sar") andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)) andalso
                (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_nth(1, Args)))) andalso
                ((xa_air_v_op_arg1(al_nth(1, Args)) band 63) >= 6)) of
                true -> al_put(Fit60M, D0, true);
                false -> Fit60M
            end
        end
    end,
    al_cons(F61, F60).

%% True when `d0` (result of factoring an immediate across `l.shl _ k`) reaches a same-block cancellation (`l.sar 3`,
%% `l.eq`/`l.ne 0`, `l.loadx` for `k=2,3`, or a shifted binary combine), preventing no-op rewrites like `(x<<3)-8 -> (x-1)<<3`.
% local
% -spec xa_air_opt_sf_imm_pays_p(list(), integer(), integer(), any(), integer()) -> boolean().
xa_air_opt_sf_imm_pays_p(Insts, I, N, D0, K) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Attrs = xa_air_inst_attrs(Ins),
            case (not al_truthy(xa_air_opt_l_dp_noncall_nogc_p(Op, Attrs))) of
                true -> nil;
                false -> case ((Op =:= "l.sar") andalso
                    (K =:= 3) andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    al_pairp(al_cdr(Args)) andalso
                    (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                    (xa_air_v_op_arg1(al_nth(0, Args)) =:= D0) andalso
                    (al_nth(1, Args) =:= ['imm-i', 3])) of
                    true -> true;
                    false -> case (((Op =:= "l.eq") orelse (Op =:= "l.ne")) andalso
                        (K =:= 3) andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        al_pairp(al_cdr(Args)) andalso
                        (((xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(0, Args)) =:= D0) andalso
                                (al_nth(1, Args) =:= ['imm-i', 0])) orelse
                            ((xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(1, Args)) =:= D0) andalso
                                (al_nth(0, Args) =:= ['imm-i', 0])))) of
                        true -> true;
                        false -> case ((Op =:= "l.loadx") andalso
                            ((K =:= 2) orelse (K =:= 3)) andalso
                            (xa_list_len(Args) >= 4) andalso
                            (xa_air_v_op_tag(al_nth(2, Args)) =:= var) andalso
                            (xa_air_v_op_arg1(al_nth(2, Args)) =:= D0) andalso
                            (al_nth(3, Args) =:= ['imm-i', 1])) of
                            true -> true;
                            false -> case (al_truthy(xa_air_opt_sf_op_p(Op)) andalso
                                (Attrs =:= nil orelse Attrs =:= []) andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_pairp(al_cdr(Args)) andalso
                                (((xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso (xa_air_v_op_arg1(al_nth(0, Args)) =:= D0)) orelse
                                    ((xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso (xa_air_v_op_arg1(al_nth(1, Args)) =:= D0)))) of
                                true -> Dsts = xa_air_inst_dsts(Ins),
                                case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                                    true ->
                                        A0 = al_nth(0, Args),
                                        A1 = al_nth(1, Args),
                                        case ((xa_air_v_op_tag(A0) =:= var) andalso (xa_air_v_op_tag(A1) =:= var)) of
                                            true ->
                                                xa_air_opt_sf_def_shl_k_p(
                                                    Insts,
                                                    0,
                                                    N,
                                                    xa_air_v_op_arg1(
                                                        case (xa_air_v_op_arg1(A0) =:= D0) of
                                                            true -> A1;
                                                            false -> A0
                                                        end
                                                    ),
                                                    K
                                                );
                                            false -> xa_air_opt_sf_imm_pays_p(Insts, al_wrap((I + 1)), N, xa_air_v_dst_name(al_car(Dsts)), K)
                                        end;
                                    false -> nil
                                end;
                                false -> xa_air_opt_sf_imm_pays_p(Insts, al_wrap((I + 1)), N, D0, K)
                            end
                        end
                    end
                end
            end
    end.

%% True when `o` is defined in `insts[i..n)` by `(l.shl _ (i k))`: only a genuinely shifted partner makes a combine pay
%% (a combine with a tagged word would reassociate `(x<<k) - c` into a form whose tag0 result no checker can prove).
% local
% -spec xa_air_opt_sf_def_shl_k_p(list(), integer(), integer(), any(), integer()) -> boolean().
xa_air_opt_sf_def_shl_k_p(Insts, I, N, O, K) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_air_v_dst_name(al_car(Ds)) =:= O)) of
                true ->
                    ((xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.shl") andalso
                        (is_list(As) andalso As =/= []) andalso
                        al_pairp(al_cdr(As)) andalso
                        (al_nth(1, As) =:= ['imm-i', K]));
                false -> xa_air_opt_sf_def_shl_k_p(Insts, al_wrap((I + 1)), N, O, K)
            end
    end.

%% Matches `(= (d0 i64) (op a0 a1))` for shift factoring: returns `('bin x y k)` or `('imm-r x c2 k)` or `('imm-l c2 y k)` or nil.
% local
% -spec xa_air_opt_sf_match_bit(any(), any(), any(), any(), any(), any(), any(), any(), integer(), integer()) -> any().
xa_air_opt_sf_match_bit(D0, Op, A0, A1, UsesM, ShlM, Sar3M, Insts, I, N) ->
    T0 = xa_air_v_op_tag(A0),
    T1 = xa_air_v_op_tag(A1),
    V0 = case (T0 =:= var) of
        true -> xa_air_v_op_arg1(A0);
        false -> nil
    end,
    V1 = case (T1 =:= var) of
        true -> xa_air_v_op_arg1(A1);
        false -> nil
    end,
    S0 = case (V0 =:= nil orelse V0 =:= []) of
        true -> nil;
        false -> maps:get(V0, ShlM, nil)
    end,
    S1 = case (V1 =:= nil orelse V1 =:= []) of
        true -> nil;
        false -> maps:get(V1, ShlM, nil)
    end,
    Ud = xa_air_opt_sf_uses(UsesM, D0),
    Sc = maps:get(D0, Sar3M, nil),
    AllSar3 = ((Ud >= 1) andalso is_number(Sc) andalso (Sc =:= Ud)),
    case ((not (S0 =:= nil orelse S0 =:= [])) andalso
        (not (S1 =:= nil orelse S1 =:= [])) andalso
        (al_cdr(S0) =:= al_cdr(S1))) of
        true -> U0 = xa_air_opt_sf_uses(UsesM, V0),
        U1 = xa_air_opt_sf_uses(UsesM, V1),
        case (((U0 =< 1) andalso (U1 =< 1)) orelse
            (((U0 =< 1) orelse (U1 =< 1)) andalso (Ud =< 1)) orelse
            ((al_cdr(S0) =:= 3) andalso al_truthy(AllSar3))) of
            true -> [bin, al_car(S0), al_car(S1), al_cdr(S0)];
            false -> nil
        end;
        false -> case ((not (S0 =:= nil orelse S0 =:= [])) andalso
            (T1 =:= 'imm-i') andalso
            (((al_cdr(S0) =:= 3) andalso
                    (al_truthy(AllSar3) orelse ((Ud =< 1) andalso maps:is_key(D0, Sar3M)))) orelse
                ((Ud =< 1) andalso
                    (xa_air_opt_sf_uses(UsesM, V0) =< 1) andalso
                    al_truthy(xa_air_opt_sf_imm_pays_p(Insts, al_wrap((I + 1)), N, D0, al_cdr(S0)))))) of
            true -> C = xa_air_v_op_arg1(A1),
            K = al_cdr(S0),
            case (al_truthy(xa_air_opt_kb_word_p(C)) andalso (al_mod(C, xa_air_opt_kb_pow2(K)) == 0)) of
                true -> ['imm-r', al_car(S0), xa_air_dp_sar_exact(C, K), K];
                false -> nil
            end;
            false -> case ((not (S1 =:= nil orelse S1 =:= [])) andalso
                (T0 =:= 'imm-i') andalso
                (((al_cdr(S1) =:= 3) andalso
                        (al_truthy(AllSar3) orelse ((Ud =< 1) andalso maps:is_key(D0, Sar3M)))) orelse
                    ((Ud =< 1) andalso
                        (xa_air_opt_sf_uses(UsesM, V1) =< 1) andalso
                        al_truthy(xa_air_opt_sf_imm_pays_p(Insts, al_wrap((I + 1)), N, D0, al_cdr(S1)))))) of
                true -> C_1 = xa_air_v_op_arg1(A0),
                K_1 = al_cdr(S1),
                case (al_truthy(xa_air_opt_kb_word_p(C_1)) andalso (al_mod(C_1, xa_air_opt_kb_pow2(K_1)) == 0)) of
                    true -> ['imm-l', xa_air_dp_sar_exact(C_1, K_1), al_car(S1), K_1];
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% True when `l.sext`/`l.zext` extends a strictly sub-64-bit source (`i8`/`i16`/`i32`, plus `b1` for `l.zext`).
% local
xa_air_opt_sf_narrow_ext_p(Op, Args, Valtbl) ->
    S = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')) of
        true -> al_nth(1, Args);
        false -> case (is_list(Args) andalso Args =/= []) of
            true -> al_car(Args);
            false -> nil
        end
    end,
    Sty = case (S =:= nil orelse S =:= []) of
        true -> "";
        false -> al_str(xa_air_v_op_type(S, Valtbl))
    end,
    case (Op =:= "l.sext") of
        true -> ((Sty =:= "i8") orelse (Sty =:= "i16") orelse (Sty =:= "i32"));
        false -> case (Op =:= "l.zext") of
            true -> ((Sty =:= "b1") orelse (Sty =:= "i8") orelse (Sty =:= "i16") orelse (Sty =:= "i32"));
            false -> nil
        end
    end.

%% True when `i64` word `w` (shifted by 3 for `l.fix.word`) satisfies `w >> 3 in [-2^58, 2^58 - 1]`.
% local
xa_air_opt_sf_w60_p(W, Blocks, Valtbl) ->
    St = xa_air_opt_licm_site(W, Valtbl, Blocks),
    Ins = case (is_list(St) andalso St =/= []) of
        true -> al_nth(1, St);
        false -> nil
    end,
    Op = case (Ins =:= nil orelse Ins =:= []) of
        true -> "";
        false -> xa_air_opt_licm_opstr(xa_air_inst_op(Ins))
    end,
    As = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ins)
    end,
    case ((Op =:= "l.and") andalso
        (is_list(As) andalso As =/= []) andalso
        al_pairp(al_cdr(As)) andalso
        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) of
        true -> M = xa_air_v_op_arg1(al_nth(1, As)),
        case al_truthy(xa_air_opt_kb_word_p(M)) of
            true ->
                ((M >= 0) andalso (M =< 2305843009213693951));
            false -> nil
        end;
        false -> case ((Op =:= "l.shl") andalso
            (is_list(As) andalso As =/= []) andalso
            al_pairp(al_cdr(As)) andalso
            (al_nth(1, As) =:= ['imm-i', 3]) andalso
            (xa_air_v_op_tag(al_nth(0, As)) =:= var)) of
            true -> St3 = xa_air_opt_licm_site(xa_air_v_op_arg1(al_nth(0, As)), Valtbl, Blocks),
            I3 = case (is_list(St3) andalso St3 =/= []) of
                true -> al_nth(1, St3);
                false -> nil
            end,
            Op3 = case (I3 =:= nil orelse I3 =:= []) of
                true -> "";
                false -> xa_air_opt_licm_opstr(xa_air_inst_op(I3))
            end,
            A3 = case (I3 =:= nil orelse I3 =:= []) of
                true -> nil;
                false -> xa_air_inst_args(I3)
            end,
            case xa_air_opt_sf_narrow_ext_p(Op3, A3, Valtbl) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (Op3 =:= "l.ctz") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (Op3 =:= "l.clz") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (Op3 =:= "l.popcnt") of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case case (Op3 =:= "l.and") of
                                                true ->
                                                    case (is_list(A3) andalso A3 =/= []) of
                                                        true ->
                                                            case al_pairp(al_cdr(A3)) of
                                                                true ->
                                                                    case (xa_air_v_op_tag(al_nth(1, A3)) =:= 'imm-i') of
                                                                        true ->
                                                                            case al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(al_nth(1, A3)))) of
                                                                                true ->
                                                                                    ((xa_air_v_op_arg1(al_nth(1, A3)) >= 0) andalso
                                                                                        (xa_air_v_op_arg1(al_nth(1, A3)) =< 288230376151711743));
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    case (Op3 =:= "l.sar") of
                                                        true ->
                                                            case (is_list(A3) andalso A3 =/= []) of
                                                                true ->
                                                                    case al_pairp(al_cdr(A3)) of
                                                                        true ->
                                                                            case (xa_air_v_op_tag(al_nth(1, A3)) =:= 'imm-i') of
                                                                                true ->
                                                                                    case al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_nth(1, A3)))) of
                                                                                        true ->
                                                                                            ((xa_air_v_op_arg1(al_nth(1, A3)) band 63) >= 6);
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
            end;
            false -> nil
        end
    end.

%% True when `val (fix)` var `q` is provably in `[-2^58, 2^58 - 1]` (via `(range)` fact or join of `l.fix.word(w60)` edges).
% local
xa_air_opt_sf_vfix60_p(Q, Blocks, Nb, Valtbl, InstTgts, IncM) ->
    Rg = xa_air_opt_kb_param_rng(xa_air_v_val_facts(Q, Valtbl)),
    case ((is_list(Rg) andalso Rg =/= []) andalso
        (al_car(Rg) >= -288230376151711744) andalso
        (al_cdr(Rg) =< 288230376151711743)) of
        true -> true;
        false ->
            St = xa_air_opt_licm_site(Q, Valtbl, Blocks),
            case (St =:= nil orelse St =:= []) of
                true -> nil;
                false -> case (not al_null(al_nth(1, St))) of
                    true -> Ins = al_nth(1, St),
                    As = xa_air_inst_args(Ins),
                    case (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.fix.word") of
                        true ->
                            case (is_list(As) andalso As =/= []) of
                                true ->
                                    case (xa_air_v_op_tag(al_car(As)) =:= var) of
                                        true ->
                                            xa_air_opt_sf_w60_p(xa_air_v_op_arg1(al_car(As)), Blocks, Valtbl);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case (al_nth(0, St) > 0) of
                        true -> Blk = al_at(Blocks, al_nth(0, St)),
                        Bn = al_str(xa_air_blk_name(Blk)),
                        Bad = case xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler") of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                maps:is_key(Bn, InstTgts)
                        end,
                        Pos = case al_truthy(Bad) of
                            true -> -1;
                            false -> xa_air_opt_sf_param_pos(xa_air_blk_params(Blk), Q, 0)
                        end,
                        Eds = case (Pos >= 0) of
                            true -> xa_air_sroa_inc_pos(maps:get(Bn, IncM, nil), Pos, nil);
                            false -> nil
                        end,
                        case (is_list(Eds) andalso Eds =/= []) of
                            true ->
                                xa_air_opt_sf_vfix60_eds_ok(Eds, Q, Blocks, Valtbl);
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% Returns the 0-based parameter slot index of `q` in `ps`, or -1 when absent.
% -spec xa_air_opt_sf_param_pos(any(), any(), integer()) -> any().
xa_air_opt_sf_param_pos(Ps, Q, J) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> -1;
        false -> case (xa_air_v_param_name(al_car(Ps)) =:= Q) of
            true -> J;
            false -> xa_air_opt_sf_param_pos(al_cdr(Ps), Q, al_wrap((J + 1)))
        end
    end.

%% Verifies every non-self incoming edge of a `val (fix)` join param satisfies the `[-2^58, 2^58-1]` bound.
% local
xa_air_opt_sf_vfix60_eds_ok(Eds, Q, Blocks, Valtbl) ->
    case (Eds =:= nil orelse Eds =:= []) of
        true -> true;
        false ->
            A = al_cdr(al_car(Eds)),
            Av = case (xa_air_v_op_tag(A) =:= var) of
                true -> xa_air_v_op_arg1(A);
                false -> nil
            end,
            case (Av =:= nil orelse Av =:= []) of
                true -> nil;
                false -> case (Av =:= Q) of
                    true -> xa_air_opt_sf_vfix60_eds_ok(al_cdr(Eds), Q, Blocks, Valtbl);
                    false -> Rg = xa_air_opt_kb_param_rng(xa_air_v_val_facts(Av, Valtbl)),
                    Ok = case ((is_list(Rg) andalso Rg =/= []) andalso
                        (al_car(Rg) >= -288230376151711744) andalso
                        (al_cdr(Rg) =< 288230376151711743)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            begin
                                St = xa_air_opt_licm_site(Av, Valtbl, Blocks),
                                Ins = case (is_list(St) andalso St =/= []) of
                                    true -> al_nth(1, St);
                                    false -> nil
                                end,
                                As = case (Ins =:= nil orelse Ins =:= []) of
                                    true -> nil;
                                    false -> xa_air_inst_args(Ins)
                                end,
                                case (not (Ins =:= nil orelse Ins =:= [])) of
                                    true ->
                                        case (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.fix.word") of
                                            true ->
                                                case (is_list(As) andalso As =/= []) of
                                                    true ->
                                                        case (xa_air_v_op_tag(al_car(As)) =:= var) of
                                                            true ->
                                                                xa_air_opt_sf_w60_p(xa_air_v_op_arg1(al_car(As)), Blocks, Valtbl);
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end
                            end
                    end,
                    case al_truthy(Ok) of
                        true ->
                            xa_air_opt_sf_vfix60_eds_ok(al_cdr(Eds), Q, Blocks, Valtbl);
                        false -> nil
                    end
                end
            end
    end.

%% Check whether every incoming edge arg to `(bn, pos)` (ignoring self-id `pn`) is `fit61` (`mode=0`) or `fit60` (`mode=1`).
% local
% -spec xa_air_opt_sf_bp_fit_p(any(), any(), list(), integer(), any(), any(), any(), integer()) -> any().
xa_air_opt_sf_bp_fit_p(Eds, Pn, Blocks, Nb, Valtbl, InstTgts, IncM, Mode) ->
    case (is_list(Eds) andalso Eds =/= []) of
        true ->
            xa_air_opt_sf_bp_eds_ok(Eds, Pn, Blocks, Nb, Valtbl, InstTgts, IncM, Mode);
        false -> nil
    end.

%% Verifies every non-self incoming edge of an `i64` block param satisfies `fit61` (`mode=0`) or `fit60` (`mode=1`).
% local
% -spec xa_air_opt_sf_bp_eds_ok(any(), any(), any(), integer(), any(), any(), any(), integer()) -> any().
xa_air_opt_sf_bp_eds_ok(Eds, Pn, Blocks, Nb, Valtbl, InstTgts, IncM, Mode) ->
    case (Eds =:= nil orelse Eds =:= []) of
        true -> true;
        false ->
            A = al_cdr(al_car(Eds)),
            Tg = xa_air_v_op_tag(A),
            case ((Tg =:= var) andalso (xa_air_v_op_arg1(A) =:= Pn)) of
                true -> xa_air_opt_sf_bp_eds_ok(al_cdr(Eds), Pn, Blocks, Nb, Valtbl, InstTgts, IncM, Mode);
                false -> case (Tg =:= 'imm-i') of
                    true -> K = xa_air_v_op_arg1(A),
                    case al_truthy(xa_air_opt_kb_word_p(K)) of
                        true ->
                            case al_truthy(case (Mode =:= 0) of
                                true -> ((K >= -1152921504606846976) andalso (K =< 1152921504606846975));
                                false -> ((K >= -288230376151711744) andalso (K =< 288230376151711743))
                            end) of
                                true ->
                                    xa_air_opt_sf_bp_eds_ok(al_cdr(Eds), Pn, Blocks, Nb, Valtbl, InstTgts, IncM, Mode);
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case (Tg =:= var) of
                        true -> St = xa_air_opt_licm_site(xa_air_v_op_arg1(A), Valtbl, Blocks),
                        Ins = case (is_list(St) andalso St =/= []) of
                            true -> al_nth(1, St);
                            false -> nil
                        end,
                        Op = case (Ins =:= nil orelse Ins =:= []) of
                            true -> "";
                            false -> xa_air_opt_licm_opstr(xa_air_inst_op(Ins))
                        end,
                        As = case (Ins =:= nil orelse Ins =:= []) of
                            true -> nil;
                            false -> xa_air_inst_args(Ins)
                        end,
                        Ok = case ((Op =:= "l.sar") andalso
                            (is_list(As) andalso As =/= []) andalso
                            al_pairp(al_cdr(As)) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) of
                            true -> K_1 = xa_air_v_op_arg1(al_nth(1, As)),
                            case al_truthy(xa_air_l_fixnum_fits(K_1)) of
                                true ->
                                    case (Mode =:= 0) of
                                        true -> ((K_1 band 63) >= 3);
                                        false ->
                                            case ((K_1 band 63) >= 6) of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    case ((K_1 band 63) >= 3) of
                                                        true ->
                                                            case (xa_air_v_op_tag(al_nth(0, As)) =:= var) of
                                                                true ->
                                                                    begin
                                                                        Wn = xa_air_v_op_arg1(al_nth(0, As)),
                                                                        St2 = xa_air_opt_licm_site(Wn, Valtbl, Blocks),
                                                                        I2 = case (is_list(St2) andalso St2 =/= []) of
                                                                            true -> al_nth(1, St2);
                                                                            false -> nil
                                                                        end,
                                                                        Op2 = case (I2 =:= nil orelse I2 =:= []) of
                                                                            true -> "";
                                                                            false -> xa_air_opt_licm_opstr(xa_air_inst_op(I2))
                                                                        end,
                                                                        A2 = case (I2 =:= nil orelse I2 =:= []) of
                                                                            true -> nil;
                                                                            false -> xa_air_inst_args(I2)
                                                                        end,
                                                                        case xa_air_opt_sf_w60_p(Wn, Blocks, Valtbl) of
                                                                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                            _ ->
                                                                                case (Op2 =:= "l.val.bits") of
                                                                                    true ->
                                                                                        case (is_list(A2) andalso A2 =/= []) of
                                                                                            true ->
                                                                                                case (xa_air_v_op_tag(al_car(A2)) =:= var) of
                                                                                                    true ->
                                                                                                        xa_air_opt_sf_vfix60_p(xa_air_v_op_arg1(al_car(A2)), Blocks, Nb, Valtbl, InstTgts, IncM);
                                                                                                    false -> nil
                                                                                                end;
                                                                                            false -> nil
                                                                                        end;
                                                                                    false -> nil
                                                                                end
                                                                        end
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end
                                            end
                                    end;
                                false -> nil
                            end;
                            false -> case al_truthy(xa_air_opt_sf_narrow_ext_p(Op, As, Valtbl)) of
                                true -> true;
                                false -> case ((Op =:= "l.and") andalso
                                    (is_list(As) andalso As =/= []) andalso
                                    al_pairp(al_cdr(As)) andalso
                                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) of
                                    true -> M = xa_air_v_op_arg1(al_nth(1, As)),
                                    case al_truthy(xa_air_opt_kb_word_p(M)) of
                                        true ->
                                            ((M >= 0) andalso
                                                (M =< case (Mode =:= 0) of
                                                    true -> 1152921504606846975;
                                                    false -> 288230376151711743
                                                end));
                                        false -> nil
                                    end;
                                    false -> nil
                                end
                            end
                        end,
                        case al_truthy(Ok) of
                            true ->
                                xa_air_opt_sf_bp_eds_ok(al_cdr(Eds), Pn, Blocks, Nb, Valtbl, InstTgts, IncM, Mode);
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% Seed `fit61-m` and `fit60-m` for `i64` block params of block `blk`.
% local
% -spec xa_air_opt_sf_seed_bps(any(), any(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_sf_seed_bps(Bn, Bps, J, Blocks, Nb, Valtbl, InstTgts, IncM, F61, F60) ->
    case (Bps =:= nil orelse Bps =:= []) of
        true -> al_cons(F61, F60);
        false ->
            P = al_car(Bps),
            Pn = xa_air_v_param_name(P),
            Pty = al_str(xa_air_v_param_type(P)),
            Eds = case (Pty =:= "i64") of
                true -> xa_air_sroa_inc_pos(maps:get(Bn, IncM, nil), J, nil);
                false -> nil
            end,
            Ok61 = case (Pty =:= "i64") of
                true ->
                    xa_air_opt_sf_bp_fit_p(Eds, Pn, Blocks, Nb, Valtbl, InstTgts, IncM, 0);
                false -> nil
            end,
            Ok60 = case al_truthy(Ok61) of
                true ->
                    xa_air_opt_sf_bp_fit_p(Eds, Pn, Blocks, Nb, Valtbl, InstTgts, IncM, 1);
                false -> nil
            end,
            xa_air_opt_sf_seed_bps(
                Bn,
                al_cdr(Bps),
                al_wrap((J + 1)),
                Blocks,
                Nb,
                Valtbl,
                InstTgts,
                IncM,
                case al_truthy(Ok61) of
                    true -> al_put(F61, Pn, true);
                    false -> F61
                end,
                case al_truthy(Ok60) of
                    true -> al_put(F60, Pn, true);
                    false -> F60
                end
            )
    end.

%% Factors `(l.shl _ k)` through `l.or`/`l.and`/`l.xor`/`l.add`/`l.sub`, cancels `(l.sar (l.shl fit61 3) 3)`, and untags `shl3` cmps.
% local
% -spec xa_air_opt_sf_insts(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_opt_sf_insts(Insts, I, N, Valtbl, UsesM, Sar3M, ShlM, Fit61M, Fit60M, LtM, Ge0M, CmM, LenM, AkM, Subst, Tid, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Insts
                end,
                Subst,
                Tid,
                Chg,
                ShlM,
                Fit61M,
                Fit60M,
                LtM,
                Ge0M,
                CmM,
                LenM,
                AkM
            ];
        false ->
            Orig = al_at(Insts, I),
            Ins = case (al_len(Subst) =:= 0) of
                true -> Orig;
                false -> xa_air_opt_subst_inst(Orig, Subst)
            end,
            Schg = case Chg of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not (Orig =:= Ins))
            end,
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            Dsts = xa_air_inst_dsts(Ins),
            Args = xa_air_inst_args(Ins),
            Attrs = xa_air_inst_attrs(Ins),
            Facts = xa_air_inst_facts(Ins),
            One = ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))),
            D0 = case al_truthy(One) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            Dty = case al_truthy(One) of
                true -> al_str(xa_air_v_param_type(al_car(Dsts)));
                false -> ""
            end,
            Shl0 = ShlM,
            Fp = case (al_truthy(One) andalso (Dty =:= "i64")) of
                true -> xa_air_opt_sf_track_fit61(D0, Op, Args, Valtbl, Fit61M, Fit60M, LtM, Ge0M);
                false -> al_cons(Fit61M, Fit60M)
            end,
            Fit1 = al_car(Fp),
            Fit01 = al_cdr(Fp),
            Len1 = case (al_truthy(One) andalso
                (Dty =:= "i64") andalso
                (Op =:= "l.load") andalso
                al_truthy(xa_air_opt_licm_vec_len_args_p(Args, Valtbl))) of
                true -> al_put(LenM, D0, true);
                false -> LenM
            end,
            Ak1 = case (al_truthy(One) andalso
                (Dty =:= "i64") andalso
                (Op =:= "l.add") andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)) andalso
                (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(al_nth(1, Args)))) andalso
                (xa_air_v_op_arg1(al_nth(1, Args)) >= 1) andalso
                (xa_air_v_op_arg1(al_nth(1, Args)) =< 64)) of
                true -> al_put(AkM, D0, al_cons(xa_air_v_op_arg1(al_nth(0, Args)), xa_air_v_op_arg1(al_nth(1, Args))));
                false -> AkM
            end,
            Kacc = case al_truthy(Chg) of
                true -> al_cons(Ins, Acc);
                false -> case al_truthy(Schg) of
                    true -> al_cons(Ins, xa_air_opt_gvn_prefix(Insts, 0, I, nil));
                    false -> nil
                end
            end,
            case (al_truthy(One) andalso
                (Dty =:= "i64") andalso
                (Attrs =:= nil orelse Attrs =:= []) andalso
                (Facts =:= nil orelse Facts =:= []) andalso
                (Op =:= "l.shl") andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)) andalso
                (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                (al_str(xa_air_v_op_type(al_nth(0, Args), Valtbl)) =:= "i64") andalso
                al_truthy(begin
                    K = xa_air_v_op_arg1(al_nth(1, Args)),
                    (is_number(K) andalso (not is_float(K)) andalso (K >= 1) andalso (K =< 62))
                end)) of
                true -> xa_air_opt_sf_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    Valtbl,
                    UsesM,
                    Sar3M,
                    al_put(Shl0, D0, al_cons(al_nth(0, Args), xa_air_v_op_arg1(al_nth(1, Args)))),
                    Fit1,
                    Fit01,
                    LtM,
                    Ge0M,
                    CmM,
                    Len1,
                    Ak1,
                    Subst,
                    Tid,
                    Kacc,
                    Schg
                );
                false -> case (al_truthy(One) andalso
                    (Dty =:= "i64") andalso
                    (Attrs =:= nil orelse Attrs =:= []) andalso
                    (Facts =:= nil orelse Facts =:= []) andalso
                    (al_len(Shl0) > 0) andalso
                    al_truthy(xa_air_opt_sf_op_p(Op)) andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    al_pairp(al_cdr(Args))) of
                    true -> M = xa_air_opt_sf_match_bit(D0, Op, al_nth(0, Args), al_nth(1, Args), UsesM, Shl0, Sar3M, Insts, I, N),
                    case (M =:= nil orelse M =:= []) of
                        true ->
                            xa_air_opt_sf_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Valtbl,
                                UsesM,
                                Sar3M,
                                Shl0,
                                Fit1,
                                Fit01,
                                LtM,
                                Ge0M,
                                CmM,
                                Len1,
                                Ak1,
                                Subst,
                                Tid,
                                Kacc,
                                Schg
                            );
                        false ->
                            Fr = xa_air_opt_fresh_var("_sf_", Tid, Valtbl),
                            Tv = al_car(Fr),
                            Mk = al_car(M),
                            XOp = case (Mk =:= 'imm-l') of
                                true -> ['imm-i', al_nth(1, M)];
                                false -> al_nth(1, M)
                            end,
                            YOp = case (Mk =:= 'imm-r') of
                                true -> ['imm-i', al_nth(2, M)];
                                false -> al_nth(2, M)
                            end,
                            K_1 = al_nth(3, M),
                            Fp2 = xa_air_opt_sf_track_fit61(Tv, Op, [XOp, YOp], Valtbl, Fit1, Fit01, LtM, Ge0M),
                            NeedF61 = ((K_1 =:= 3) andalso ((Op =:= "l.add") orelse (Op =:= "l.sub"))),
                            case (al_truthy(NeedF61) andalso (not maps:is_key(Tv, al_car(Fp2)))) of
                                true ->
                                    xa_air_opt_sf_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        Valtbl,
                                        UsesM,
                                        Sar3M,
                                        Shl0,
                                        Fit1,
                                        Fit01,
                                        LtM,
                                        Ge0M,
                                        CmM,
                                        Len1,
                                        Ak1,
                                        Subst,
                                        Tid,
                                        Kacc,
                                        Schg
                                    );
                                false ->
                                    Src = xa_air_inst_src(Ins),
                                    I1 = xa_air_mk_inst([[Tv, "i64"]], Op, [XOp, YOp], nil, Src, nil),
                                    I2 = xa_air_mk_inst(Dsts, "l.shl", [[var, Tv], ['imm-i', K_1]], nil, Src, nil),
                                    Ak2 = case ((Op =:= "l.add") andalso
                                        (xa_air_v_op_tag(XOp) =:= var) andalso
                                        (xa_air_v_op_tag(YOp) =:= 'imm-i') andalso
                                        (xa_air_v_op_arg1(YOp) >= 1) andalso
                                        (xa_air_v_op_arg1(YOp) =< 64)) of
                                        true -> al_put(Ak1, Tv, al_cons(xa_air_v_op_arg1(XOp), xa_air_v_op_arg1(YOp)));
                                        false -> Ak1
                                    end,
                                    Acc0 = case al_truthy(Chg) of
                                        true -> Acc;
                                        false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                                    end,
                                    xa_air_opt_sf_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        Valtbl,
                                        UsesM,
                                        Sar3M,
                                        al_put(Shl0, D0, al_cons([var, Tv], K_1)),
                                        al_car(Fp2),
                                        al_cdr(Fp2),
                                        LtM,
                                        Ge0M,
                                        CmM,
                                        Len1,
                                        Ak2,
                                        Subst,
                                        al_cdr(Fr),
                                        [I2 | al_cons(I1, Acc0)],
                                        true
                                    )
                            end
                    end;
                    false -> case (al_truthy(One) andalso
                        (Dty =:= "i64") andalso
                        (Attrs =:= nil orelse Attrs =:= []) andalso
                        (Facts =:= nil orelse Facts =:= []) andalso
                        (al_len(Shl0) > 0) andalso
                        (Op =:= "l.sar") andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        al_pairp(al_cdr(Args)) andalso
                        (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                        (al_nth(1, Args) =:= ['imm-i', 3])) of
                        true -> S0 = maps:get(xa_air_v_op_arg1(al_nth(0, Args)), Shl0, nil),
                        case ((not (S0 =:= nil orelse S0 =:= [])) andalso
                            (al_cdr(S0) =:= 3) andalso
                            al_truthy(xa_air_opt_l_op_fit61_p(al_car(S0), Fit1, Valtbl))) of
                            true ->
                                xa_air_opt_sf_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    Valtbl,
                                    UsesM,
                                    Sar3M,
                                    Shl0,
                                    Fit1,
                                    Fit01,
                                    LtM,
                                    Ge0M,
                                    CmM,
                                    Len1,
                                    Ak1,
                                    al_put(Subst, D0, al_car(S0)),
                                    Tid,
                                    case al_truthy(Chg) of
                                        true -> Acc;
                                        false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                                    end,
                                    true
                                );
                            false ->
                                xa_air_opt_sf_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    Valtbl,
                                    UsesM,
                                    Sar3M,
                                    Shl0,
                                    Fit1,
                                    Fit01,
                                    LtM,
                                    Ge0M,
                                    CmM,
                                    Len1,
                                    Ak1,
                                    Subst,
                                    Tid,
                                    Kacc,
                                    Schg
                                )
                        end;
                        false -> case (al_truthy(One) andalso
                            (Dty =:= "b1") andalso
                            al_truthy(xa_air_opt_l_sr_cmp_attrs_ok_p(Attrs)) andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            al_pairp(al_cdr(Args)) andalso
                            ((Op =:= "l.eq") orelse
                                (Op =:= "l.ne") orelse
                                (Op =:= "l.lt") orelse
                                (Op =:= "l.le") orelse
                                (Op =:= "l.gt") orelse
                                (Op =:= "l.ge") orelse
                                (Op =:= "l.ult"))) of
                            true -> A0 = al_nth(0, Args),
                            A1 = al_nth(1, Args),
                            S0_1 = case ((not (Op =:= "l.ult")) andalso (xa_air_v_op_tag(A0) =:= var)) of
                                true -> maps:get(xa_air_v_op_arg1(A0), Shl0, nil);
                                false -> nil
                            end,
                            S1 = case ((not (Op =:= "l.ult")) andalso (xa_air_v_op_tag(A1) =:= var)) of
                                true -> maps:get(xa_air_v_op_arg1(A1), Shl0, nil);
                                false -> nil
                            end,
                            Ok0 = case (not (S0_1 =:= nil orelse S0_1 =:= [])) of
                                true ->
                                    case (al_cdr(S0_1) =:= 3) of
                                        true ->
                                            xa_air_opt_l_op_fit61_p(al_car(S0_1), Fit1, Valtbl);
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            Ok1 = case (not (S1 =:= nil orelse S1 =:= [])) of
                                true ->
                                    case (al_cdr(S1) =:= 3) of
                                        true ->
                                            xa_air_opt_l_op_fit61_p(al_car(S1), Fit1, Valtbl);
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            Nargs = case (al_truthy(Ok0) andalso al_truthy(Ok1)) of
                                true -> [al_car(S0_1), al_car(S1)];
                                false -> case (al_truthy(Ok0) andalso
                                    (xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                                    al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(A1))) andalso
                                    (al_mod(xa_air_v_op_arg1(A1), 8) == 0)) of
                                    true -> [al_car(S0_1), ['imm-i', xa_air_dp_sar_exact(xa_air_v_op_arg1(A1), 3)]];
                                    false -> case (al_truthy(Ok1) andalso
                                        (xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                                        al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(A0))) andalso
                                        (al_mod(xa_air_v_op_arg1(A0), 8) == 0)) of
                                        true -> [['imm-i', xa_air_dp_sar_exact(xa_air_v_op_arg1(A0), 3)], al_car(S1)];
                                        false -> nil
                                    end
                                end
                            end,
                            Cm1 = al_put(CmM, D0, [
    Op,
    case (Nargs =:= nil orelse Nargs =:= []) of
        true -> A0;
        false -> al_nth(0, Nargs)
    end,
    case (Nargs =:= nil orelse Nargs =:= []) of
        true -> A1;
        false -> al_nth(1, Nargs)
    end
]),
                            case (not (Nargs =:= nil orelse Nargs =:= [])) of
                                true ->
                                    Nins = xa_air_mk_inst(Dsts, Op, Nargs, Facts, xa_air_inst_src(Ins), nil),
                                    xa_air_opt_sf_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        Valtbl,
                                        UsesM,
                                        Sar3M,
                                        Shl0,
                                        Fit1,
                                        Fit01,
                                        LtM,
                                        Ge0M,
                                        Cm1,
                                        Len1,
                                        Ak1,
                                        Subst,
                                        Tid,
                                        al_cons(Nins, case al_truthy(Chg) of
                                            true -> Acc;
                                            false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                                        end),
                                        true
                                    );
                                false ->
                                    xa_air_opt_sf_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        Valtbl,
                                        UsesM,
                                        Sar3M,
                                        Shl0,
                                        Fit1,
                                        Fit01,
                                        LtM,
                                        Ge0M,
                                        Cm1,
                                        Len1,
                                        Ak1,
                                        Subst,
                                        Tid,
                                        Kacc,
                                        Schg
                                    )
                            end;
                            false -> xa_air_opt_sf_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Valtbl,
                                UsesM,
                                Sar3M,
                                Shl0,
                                Fit1,
                                Fit01,
                                LtM,
                                Ge0M,
                                CmM,
                                Len1,
                                Ak1,
                                Subst,
                                Tid,
                                Kacc,
                                Schg
                            )
                        end
                    end
                end
            end
    end.

%% Derive `(lt-m . ge0-m)` refinements along single-pred edge `from -> tgt` of `br c T F`.
% local
xa_air_opt_sf_edge_lt(Ci, Pol, LtM, Ge0M, F61, LenM, AkM) ->
    case (not (is_list(Ci) andalso Ci =/= [])) of
        true -> al_cons(LtM, Ge0M);
        false ->
            Op0 = al_nth(0, Ci),
            Op = case al_truthy(Pol) of
                true -> Op0;
                false -> xa_air_opt_l_dp_neg_cmp(Op0)
            end,
            A = al_nth(1, Ci),
            B = al_nth(2, Ci),
            Av = case (xa_air_v_op_tag(A) =:= var) of
                true -> xa_air_v_op_arg1(A);
                false -> nil
            end,
            Bv = case (xa_air_v_op_tag(B) =:= var) of
                true -> xa_air_v_op_arg1(B);
                false -> nil
            end,
            case ((Op =:= "l.lt") andalso
                (not (Av =:= nil orelse Av =:= [])) andalso
                (not (Bv =:= nil orelse Bv =:= [])) andalso
                maps:is_key(Av, F61) andalso
                maps:is_key(Bv, F61)) of
                true -> Lt1 = case (maps:is_key(Av, LtM) andalso (maps:get(Av, LtM, nil) >= 1)) of
                    true -> LtM;
                    false -> al_put(LtM, Av, 1)
                end,
                G1 = case maps:is_key(Av, Ge0M) of
                    true -> al_put(Ge0M, Bv, true);
                    false -> Ge0M
                end,
                al_cons(Lt1, G1);
                false -> case ((Op =:= "l.gt") andalso
                    (not (Av =:= nil orelse Av =:= [])) andalso
                    (not (Bv =:= nil orelse Bv =:= [])) andalso
                    maps:is_key(Av, F61) andalso
                    maps:is_key(Bv, F61)) of
                    true -> Lt1_1 = case (maps:is_key(Bv, LtM) andalso (maps:get(Bv, LtM, nil) >= 1)) of
                        true -> LtM;
                        false -> al_put(LtM, Bv, 1)
                    end,
                    G1_1 = case maps:is_key(Bv, Ge0M) of
                        true -> al_put(Ge0M, Av, true);
                        false -> Ge0M
                    end,
                    al_cons(Lt1_1, G1_1);
                    false -> case ((Op =:= "l.ult") andalso
                        (not (Av =:= nil orelse Av =:= [])) andalso
                        (not (Bv =:= nil orelse Bv =:= [])) andalso
                        maps:is_key(Bv, LenM)) of
                        true -> Lt1_2 = case (maps:is_key(Av, LtM) andalso (maps:get(Av, LtM, nil) >= 1)) of
                            true -> LtM;
                            false -> al_put(LtM, Av, 1)
                        end,
                        G1_2 = al_put(Ge0M, Av, true),
                        Ak = maps:get(Av, AkM, nil),
                        case ((is_list(Ak) andalso Ak =/= []) andalso maps:is_key(al_car(Ak), F61)) of
                            true ->
                                Mx = al_wrap((al_cdr(Ak) + 1)),
                                al_cons(case (maps:is_key(al_car(Ak), Lt1_2) andalso (maps:get(al_car(Ak), Lt1_2, nil) >= Mx)) of
    true -> Lt1_2;
    false -> al_put(Lt1_2, al_car(Ak), Mx)
end, G1_2);
                            false -> al_cons(Lt1_2, G1_2)
                        end;
                        false -> al_cons(LtM, Ge0M)
                    end
                end
            end
    end.

%% Dominator-tree RPO walk applying cross-block shift factoring and collecting edits + deferred substitutions.
% local
% -spec xa_air_opt_sf_rpo(any(), list(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_opt_sf_rpo(Rpo, Blocks, Blkidx, Idom, PredCnt, Valtbl, UsesM, Sar3M, F60Seed, Nomv, InstTgts, IncM, StEm, EdgeM, Subst, Tid, Edits) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [Edits, Subst];
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            Nb = al_len(Blocks),
            Bn = al_str(xa_air_blk_name(Blk)),
            Hnd = case xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    maps:is_key(Bn, InstTgts)
            end,
            D = case ((B > 0) andalso (not al_truthy(Hnd))) of
                true -> maps:get(B, Idom, nil);
                false -> nil
            end,
            Inh = case al_truthy(Hnd) of
                true -> nil;
                false -> case maps:is_key(B, EdgeM) of
                    true -> maps:get(B, EdgeM, nil);
                    false -> case (not (D =:= nil orelse D =:= [])) of
                        true -> maps:get(D, StEm, nil);
                        false -> nil
                    end
                end
            end,
            ShlOk = case Nomv of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    (maps:get(B, PredCnt, nil) =:= 1)
            end,
            Shl0 = case (al_truthy(ShlOk) andalso (is_list(Inh) andalso Inh =/= [])) of
                true -> al_nth(0, Inh);
                false -> #{}
            end,
            F61a = case (is_list(Inh) andalso Inh =/= []) of
                true -> al_nth(1, Inh);
                false -> F60Seed
            end,
            F60a = case (is_list(Inh) andalso Inh =/= []) of
                true -> al_nth(2, Inh);
                false -> F60Seed
            end,
            Lt0 = case (is_list(Inh) andalso Inh =/= []) of
                true -> al_nth(3, Inh);
                false -> #{}
            end,
            Ge0 = case (is_list(Inh) andalso Inh =/= []) of
                true -> al_nth(4, Inh);
                false -> #{}
            end,
            Len0 = case (is_list(Inh) andalso Inh =/= []) of
                true -> al_nth(5, Inh);
                false -> #{}
            end,
            Ak0 = case (is_list(Inh) andalso Inh =/= []) of
                true -> al_nth(6, Inh);
                false -> #{}
            end,
            Bf = case ((B > 0) andalso (not al_truthy(Hnd)) andalso al_pairp(xa_air_blk_params(Blk))) of
                true ->
                    xa_air_opt_sf_seed_bps(
                        Bn,
                        xa_air_blk_params(Blk),
                        0,
                        Blocks,
                        Nb,
                        Valtbl,
                        InstTgts,
                        IncM,
                        F61a,
                        F60a
                    );
                false -> al_cons(F61a, F60a)
            end,
            R = xa_air_opt_sf_insts(
                Iv,
                0,
                al_len(Iv),
                Valtbl,
                UsesM,
                Sar3M,
                Shl0,
                al_car(Bf),
                al_cdr(Bf),
                Lt0,
                Ge0,
                #{},
                Len0,
                Ak0,
                Subst,
                Tid,
                nil,
                nil
            ),
            Nsubst = al_nth(1, R),
            Tm0 = xa_air_blk_term(Blk),
            Ntm = case (al_len(Nsubst) =:= 0) of
                true -> Tm0;
                false -> xa_air_opt_subst_term(Tm0, Nsubst)
            end,
            Bchg = case al_nth(3, R) of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    (not (Ntm =:= Tm0))
            end,
            Ned = case al_truthy(Bchg) of
                true ->
                    al_put(Edits, B, xa_air_mk_blk(
    B,
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    al_nth(0, R),
    Ntm,
    xa_air_blk_attrs(Blk)
));
                false -> Edits
            end,
            Ex = [al_nth(4, R), al_nth(5, R), al_nth(6, R), al_nth(7, R), al_nth(8, R), al_nth(10, R), al_nth(11, R)],
            Em1 = case ((not (Ntm =:= nil orelse Ntm =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_term_op(Ntm)) =:= "br") andalso
                al_pairp(xa_air_term_args(Ntm)) andalso
                al_pairp(al_cdr(xa_air_term_args(Ntm))) andalso
                al_pairp(al_cdr(al_cdr(xa_air_term_args(Ntm)))) andalso
                (xa_air_v_op_tag(al_nth(0, xa_air_term_args(Ntm))) =:= var)) of
                true ->
                    Tas = xa_air_term_args(Ntm),
                    Ci = maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), al_nth(9, R), nil),
                    Tbn = case (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') of
                        true -> al_str(xa_air_v_op_arg1(al_nth(1, Tas)));
                        false -> nil
                    end,
                    Fbn = case (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref') of
                        true -> al_str(xa_air_v_op_arg1(al_nth(2, Tas)));
                        false -> nil
                    end,
                    Tbi = case (Tbn =:= nil orelse Tbn =:= []) of
                        true -> nil;
                        false -> maps:get(Tbn, Blkidx, nil)
                    end,
                    Fbi = case (Fbn =:= nil orelse Fbn =:= []) of
                        true -> nil;
                        false -> maps:get(Fbn, Blkidx, nil)
                    end,
                    Pt = xa_air_opt_sf_edge_lt(
                        Ci,
                        true,
                        al_nth(7, R),
                        al_nth(8, R),
                        al_nth(5, R),
                        al_nth(10, R),
                        al_nth(11, R)
                    ),
                    Pf = xa_air_opt_sf_edge_lt(
                        Ci,
                        nil,
                        al_nth(7, R),
                        al_nth(8, R),
                        al_nth(5, R),
                        al_nth(10, R),
                        al_nth(11, R)
                    ),
                    TNegOk = case (not (Tbi =:= nil orelse Tbi =:= [])) of
                        true ->
                            case (not (Fbi =:= nil orelse Fbi =:= [])) of
                                true ->
                                    case (maps:get(Tbi, PredCnt, nil) =:= 2) of
                                        true ->
                                            case (maps:get(Fbi, PredCnt, nil) =:= 1) of
                                                true ->
                                                    case (is_list(Ci) andalso Ci =/= []) of
                                                        true ->
                                                            case (al_nth(0, Ci) =:= "l.ult") of
                                                                true ->
                                                                    case (xa_air_v_op_tag(al_nth(1, Ci)) =:= var) of
                                                                        true ->
                                                                            case (xa_air_v_op_tag(al_nth(2, Ci)) =:= var) of
                                                                                true ->
                                                                                    xa_air_ni_neg_step_p(
                                                                                        al_at(Blocks, Fbi),
                                                                                        xa_air_v_op_arg1(al_nth(1, Ci)),
                                                                                        xa_air_v_op_arg1(al_nth(2, Ci)),
                                                                                        Tbn,
                                                                                        Valtbl,
                                                                                        Blocks
                                                                                    );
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
                    E1 = case ((not (Tbi =:= nil orelse Tbi =:= [])) andalso (maps:get(Tbi, PredCnt, nil) =:= 1)) of
                        true -> al_put(EdgeM, Tbi, [al_nth(4, R), al_nth(5, R), al_nth(6, R), al_car(Pt), al_cdr(Pt), al_nth(10, R), al_nth(11, R)]);
                        false -> case al_truthy(TNegOk) of
                            true -> al_put(EdgeM, Tbi, [al_nth(4, R), al_nth(5, R), al_nth(6, R), al_car(Pt), al_nth(8, R), al_nth(10, R), al_nth(11, R)]);
                            false -> EdgeM
                        end
                    end,
                    case ((not (Fbi =:= nil orelse Fbi =:= [])) andalso (maps:get(Fbi, PredCnt, nil) =:= 1)) of
                        true -> al_put(E1, Fbi, [al_nth(4, R), al_nth(5, R), al_nth(6, R), al_car(Pf), al_cdr(Pf), al_nth(10, R), al_nth(11, R)]);
                        false -> E1
                    end;
                false -> EdgeM
            end,
            xa_air_opt_sf_rpo(
                al_cdr(Rpo),
                Blocks,
                Blkidx,
                Idom,
                PredCnt,
                Valtbl,
                UsesM,
                Sar3M,
                F60Seed,
                Nomv,
                InstTgts,
                IncM,
                al_put(StEm, B, Ex),
                Em1,
                Nsubst,
                al_nth(2, R),
                Ned
            )
    end.

%% Core cross-block shift-factoring pass with explicit `f60-seed` map (proven `[-2^58, 2^58 - 1]` unboxed params).
xa_air_opt_l_shl_factor_core_ex(Fn, F60Seed) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    case ((Nb =:= 0) orelse
        (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        (not al_truthy(xa_air_opt_sf_has_cand_p(Blocks, 0, Nb)))) of
        true -> Fn;
        false ->
            Valtbl = xa_air_fn_valtbl(Fn),
            Blkidx = xa_air_fn_blkidx(Fn),
            Nomv = xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "sv-nomv"),
            Pri = case (Nb =< 1) of
                true -> [#{}, [0], al_put(#{}, 0, 0)];
                false -> xa_air_opt_blks_pri(Blocks, Blkidx)
            end,
            Rpo = al_nth(1, Pri),
            Idom = al_nth(2, Pri),
            PredCnt = xa_air_opt_l_dp_pred_counts(Blocks, 0, Nb, Blkidx, #{}),
            UsesM = xa_air_opt_count_uses_blks(Blocks, 0, Nb, #{}),
            Sar3M = xa_air_opt_sf_sar3_uses(lists:reverse(Rpo), Blocks, #{}),
            It = xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}),
            IncM = xa_air_sroa_inc_src(Blocks, 0, Nb, #{}),
            R = xa_air_opt_sf_rpo(
                Rpo,
                Blocks,
                Blkidx,
                Idom,
                PredCnt,
                Valtbl,
                UsesM,
                Sar3M,
                F60Seed,
                Nomv,
                It,
                IncM,
                #{},
                #{},
                #{},
                0,
                #{}
            ),
            Ed = al_nth(0, R),
            Sub = al_nth(1, R),
            case (al_len(Ed) =:= 0) of
                true -> Fn;
                false ->
                    B0 = xa_air_opt_h_merge_blks(Blocks, 0, Nb, Ed, nil),
                    B1 = case (al_len(Sub) =:= 0) of
                        true -> B0;
                        false -> xa_air_opt_apply_subst_blks(B0, 0, Nb, Sub, nil)
                    end,
                    xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(Fn, B1, Blkidx))
            end
    end.

xa_air_opt_l_shl_factor_core(Fn) ->
    xa_air_opt_l_shl_factor_core_ex(Fn, #{}).

%% Pre-PTW `-O2` post-cleanup (defers shift factoring/`uiv2`/`cold-sink` until post-PTW so IPA, PTW, and twin LSR see unfactored AIR).
xa_air_opt_l_o2_post_pre(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false -> xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_idx_disp_fn(xa_air_opt_l_ovf_cse_fn(xa_air_opt_l_norm_idx_fn(Fn))))
    end.

%% Weighted loop-body cost (`3 * tag/shift ops + total insts` in non-cold blocks with `depth > 0`) for `uiv2` rollback guard.
% local
xa_air_opt_sf_loop_cost(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    case (Nb < 3) of
        true -> 0;
        false ->
            Blkidx = xa_air_fn_blkidx(Fn),
            Pri = xa_air_opt_blks_pri(Blocks, Blkidx),
            Rpo = al_nth(1, Pri),
            Idom = al_nth(2, Pri),
            BeM = xa_air_cs_back_edges(Rpo, Blocks, Blkidx, Idom, #{}),
            Dm = xa_air_cs_loop_depths(maps:keys(BeM), BeM, al_nth(0, Pri), #{}),
            xa_air_opt_sf_lcost_blks(Rpo, Blocks, Dm, 0)
    end.

%% Accumulates depth-weighted non-cold loop-body cost across reachable blocks for the `uiv2` rollback guard.
% local
% -spec xa_air_opt_sf_lcost_blks(any(), list(), any(), integer()) -> any().
xa_air_opt_sf_lcost_blks(Rpo, Blocks, Dm, Acc) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Acc;
        false ->
            B = al_car(Rpo),
            D = begin
                V = maps:get(B, Dm, nil),
                case (V =:= nil orelse V =:= []) of
                    true -> 0;
                    false -> V
                end
            end,
            Blk = al_at(Blocks, B),
            Cold = case xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "pwf-cold")
            end,
            Mul = case (D =< 0) of
                true -> 0;
                false -> case (D =:= 1) of
                    true -> 1;
                    false -> case (D =:= 2) of
                        true -> 10;
                        false -> 50
                    end
                end
            end,
            xa_air_opt_sf_lcost_blks(
                al_cdr(Rpo),
                Blocks,
                Dm,
                case ((Mul =:= 0) orelse al_truthy(Cold)) of
                    true -> Acc;
                    false -> al_wrap((Acc + al_wrap((Mul * xa_air_opt_sf_lcost_is(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), 0)))))
                end
            )
    end.

%% Scores instructions in one hot loop block: real shifts (`l.shl`/`l.sar`) weight 64, casts (`l.fix.word`/`l.val.bits`) weight 1, others 2.
% local
% -spec xa_air_opt_sf_lcost_is(list(), integer(), integer(), integer()) -> any().
xa_air_opt_sf_lcost_is(Iv, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Iv, I))),
            W = case ((Op =:= "l.shl") orelse (Op =:= "l.sar")) of
                true -> 64;
                false -> case ((Op =:= "l.fix.word") orelse (Op =:= "l.val.bits")) of
                    true -> 1;
                    false -> 2
                end
            end,
            xa_air_opt_sf_lcost_is(Iv, al_wrap((I + 1)), N, al_wrap((Acc + W)))
    end.

%% Run round-1 `shl-factor-core-ex`, `cold-sink`, then round-2 `shl-factor-core-ex` (cancels any `shl/sar` pairs brought together by sinking).
% local
xa_air_opt_sf_clean(Fn, F60Seed) ->
    F1 = xa_air_opt_l_shl_factor_core_ex(xa_air_opt_dce_fn(Fn), F60Seed),
    F2 = xa_air_opt_l_cold_sink_fn(F1),
    case ((F1 =:= Fn) andalso (F2 =:= F1)) of
        true -> F2;
        false -> xa_air_opt_l_shl_factor_core_ex(F2, F60Seed)
    end.

%% O(nb) pre-check: true when any block has a `"val"` param at slot `p` (avoids wasted `uiv2-rounds` on empty slots).
% local
% -spec xa_air_opt_sf_has_val_slot_p(list(), integer(), integer(), integer()) -> boolean().
xa_air_opt_sf_has_val_slot_p(Blocks, B, Nb, P) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Ps = xa_air_blk_params(al_at(Blocks, B)),
            case ((P < xa_list_len(Ps)) andalso (al_str(xa_air_v_param_type(al_nth(P, Ps))) =:= "val")) of
                true -> true;
                false -> xa_air_opt_sf_has_val_slot_p(Blocks, al_wrap((B + 1)), Nb, P)
            end
    end.

%% Try unboxing single param slots `p..np-1` greedily, keeping each slot iff it strictly reduces loop-body cost.
% local
% -spec xa_air_opt_sf_uiv_greedy(any(), any(), integer(), integer(), integer()) -> any().
xa_air_opt_sf_uiv_greedy(Fn, F60M, P, Np, BestC) ->
    case (P >= Np) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            case (not al_truthy(xa_air_opt_sf_has_val_slot_p(Blks, 0, al_len(Blks), P))) of
                true -> xa_air_opt_sf_uiv_greedy(Fn, F60M, al_wrap((P + 1)), Np, BestC);
                false ->
                    Ur = xa_air_opt_uiv2_one_fn_ex(Fn, P, F60M),
                    Fu = al_car(Ur),
                    F601 = al_cdr(Ur),
                    case (Fu =:= Fn) of
                        true -> xa_air_opt_sf_uiv_greedy(Fn, F60M, al_wrap((P + 1)), Np, BestC);
                        false ->
                            Fc = xa_air_opt_sf_clean(Fu, F601),
                            Nc = xa_air_opt_sf_loop_cost(Fc),
                            case (Nc < BestC) of
                                true -> xa_air_opt_sf_uiv_greedy(Fc, F601, al_wrap((P + 1)), Np, Nc);
                                false -> xa_air_opt_sf_uiv_greedy(Fn, F60M, al_wrap((P + 1)), Np, BestC)
                            end
                    end
            end
    end.

%% `-O2` post-PTW AIR-L cost-guarded `val (fix)` loop-header unboxing + 2-round cross-block shift factoring + pure cold/exit code sinking.
xa_air_opt_l_shl_factor_fn(Fn0) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn0))) of
        true -> Fn0;
        false ->
            FBase0 = xa_air_opt_l_shl_factor_core(Fn0),
            FBase1 = xa_air_opt_l_cold_sink_fn(FBase0),
            FBase = case ((FBase0 =:= Fn0) andalso (FBase1 =:= FBase0)) of
                true -> FBase1;
                false -> xa_air_opt_l_shl_factor_core(FBase1)
            end,
            Ur = xa_air_opt_uiv2_fn_ex(FBase),
            Fu = al_car(Ur),
            F60All = al_cdr(Ur),
            case (Fu =:= FBase) of
                true -> FBase;
                false ->
                    CBase = xa_air_opt_sf_loop_cost(FBase),
                    Fc = xa_air_opt_sf_clean(Fu, F60All),
                    CAll = xa_air_opt_sf_loop_cost(Fc),
                    case (CAll < CBase) of
                        true -> Fc;
                        false -> xa_air_opt_sf_uiv_greedy(FBase, #{}, 0, 6, CBase)
                    end
            end
    end.

%% Selects up to 4 invariant LUT groups with >= 2 checks each (requiring >= 3 total checks across groups).
% -spec xa_air_opt_l_lut_pick_groups(any(), any(), any(), integer(), integer()) -> any().
xa_air_opt_l_lut_pick_groups(Ks, Grp, Acc, Ng, Tot) ->
    case ((Ks =:= nil orelse Ks =:= []) orelse (Ng >= 4)) of
        true -> case (Tot >= 3) of
            true -> lists:reverse(Acc);
            false -> nil
        end;
        false -> E = maps:get(al_car(Ks), Grp, nil),
        N = xa_list_len(al_nth(3, E)),
        case (N >= 2) of
            true ->
                xa_air_opt_l_lut_pick_groups(
                    al_cdr(Ks),
                    Grp,
                    al_cons(E, Acc),
                    al_wrap((Ng + 1)),
                    al_wrap((Tot + N))
                );
            false -> xa_air_opt_l_lut_pick_groups(al_cdr(Ks), Grp, Acc, Ng, Tot)
        end
    end.

%% Concatenates all bounds-check block IDs from selected LUT groups `gs`.
xa_air_opt_l_lut_all_bids(Gs, Acc) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> Acc;
        false -> xa_air_opt_l_lut_all_bids(al_cdr(Gs), xa_append_fast(al_nth(3, al_car(Gs)), Acc))
    end.

%% Emits combined preheader LUT guard `AND_i (umax_i <u len(v_i))`, returning `(ok-op . ms)`.
xa_air_opt_l_lut_emit_conds(Gs, Am, Ms, AccOk, Fx) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> al_cons(AccOk, Ms);
        false ->
            G = al_car(Gs),
            V = al_nth(0, G),
            Form = al_nth(1, G),
            Umax = al_nth(2, G),
            Vop = case maps:is_key(V, Am) of
                true -> maps:get(V, Am, nil);
                false -> [var, V]
            end,
            L0 = xa_air_opt_loop_emit(
                Ms,
                "lut_l",
                "i64",
                "l.load",
                [
                    ['imm-type', "i64"],
                    Vop,
                    [
                        'imm-i',
                        case (Form =:= str6) of
                            true -> 6;
                            false -> 3
                        end
                    ]
                ],
                Fx
            ),
            L1 = case (Form =:= pvec3s) of
                true -> xa_air_opt_loop_emit(al_cdr(L0), "lut_s", "i64", "l.shl", [al_car(L0), ['imm-i', 3]], Fx);
                false -> L0
            end,
            Ok = xa_air_opt_loop_emit(al_cdr(L1), "lut_ok", "b1", "l.ult", [['imm-i', Umax], al_car(L1)], Fx),
            case (AccOk =:= nil orelse AccOk =:= []) of
                true -> xa_air_opt_l_lut_emit_conds(al_cdr(Gs), Am, al_cdr(Ok), al_car(Ok), Fx);
                false ->
                    Z0 = xa_air_opt_loop_emit(al_cdr(Ok), "lut_z", "i64", "l.zext", [['imm-type', "i64"], AccOk], Fx),
                    Z1 = xa_air_opt_loop_emit(al_cdr(Z0), "lut_z", "i64", "l.zext", [['imm-type', "i64"], al_car(Ok)], Fx),
                    Ad = xa_air_opt_loop_emit(al_cdr(Z1), "lut_a", "i64", "l.and", [al_car(Z0), al_car(Z1)], Fx),
                    Cb = xa_air_opt_loop_emit(al_cdr(Ad), "lut_c", "b1", "l.ne", [al_car(Ad), ['imm-i', 0]], Fx),
                    xa_air_opt_l_lut_emit_conds(al_cdr(Gs), Am, al_cdr(Cb), al_car(Cb), Fx)
            end
    end.

%% Clears `lb1` across GC/arena barriers in `xa-air-opt-gvn-insts`, otherwise returns `lb1` unchanged.
xa_air_opt_gvn_lb1_next(Op, Attrs, Lb1) ->
    case ((al_len(Lb1) =:= 0) orelse
        ((not (Op =:= "h.arena.exit")) andalso (not al_truthy(xa_air_opt_gvn_barrier_p(Op, Attrs))))) of
        true -> Lb1;
        false -> #{}
    end.

%% Branch descriptor for GVN edge propagation: delegates to `xa-air-opt-gvn-branch` with block-local `lb1` fallback.
xa_air_opt_gvn_branch_ex(Term, Av, Tests, Lb1) ->
    B0 = xa_air_opt_gvn_branch(Term, Av, Tests),
    case (not (B0 =:= nil orelse B0 =:= [])) of
        true -> B0;
        false -> xa_air_opt_gvn_branch_lb1(Term, Av, Tests, Lb1)
    end.

%% Describes a branch on a block-local non-CSE'd AIR-L comparison whose key is still live in `av`.
xa_air_opt_gvn_branch_lb1(Term, Av, Tests, Lb1) ->
    case ((not (Term =:= nil orelse Term =:= [])) andalso
        (al_str(xa_air_term_op(Term)) =:= "br") andalso
        (al_len(Lb1) > 0) andalso
        (al_len(al_at(Av, 0)) > 0)) of
        true ->
            Args = xa_air_term_args(Term),
            C = al_car(Args),
            Name = case (xa_air_v_op_tag(C) =:= var) of
                true -> xa_air_v_op_arg1(C);
                false -> nil
            end,
            Key = case ((not (Name =:= nil orelse Name =:= [])) andalso maps:is_key(Name, Lb1)) of
                true -> maps:get(Name, Tests, nil);
                false -> nil
            end,
            Tn = xa_air_v_op_arg1(al_nth(1, Args)),
            Fn = xa_air_v_op_arg1(al_nth(2, Args)),
            case (is_list(Key) andalso (not (Tn =:= Fn)) andalso al_pairp(maps:get(Key, al_at(Av, 0), nil))) of
                true -> [Key, Tn, Fn];
                false -> nil
            end;
        false -> nil
    end.

%% True when every variable link from `op` through single-pred params / `h.check` / `h.refine` to its defining box
%% has `use-cnt == 1` and is not `rt_b_f64` (which returns an existing boxed `f64` input unchanged), ensuring no
%% sibling return slot, closure, or data structure observes the box's `eq` identity.
% local
% -spec xa_air_ipa_chain_uniq_p(any(), any(), any(), any(), any(), integer()) -> boolean().
xa_air_ipa_chain_uniq_p(Op, Vt, Blocks, Inc1, Uc, Fuel) ->
    case ((Uc =:= nil orelse Uc =:= []) orelse (Fuel =< 0) orelse (not (xa_air_v_op_tag(Op) =:= var))) of
        true -> nil;
        false -> Nm = xa_air_v_op_arg1(Op),
        Ve = maps:get(Nm, Vt, nil),
        Dop = case ((is_list(Ve) andalso Ve =/= []) andalso (not al_null(al_nth(5, Ve)))) of
            true -> al_str(al_nth(5, Ve));
            false -> ""
        end,
        case (not (xa_air_ipa_get_cnt(Uc, Nm) =:= 1)) of
            true -> nil;
            false -> case (Dop =:= "param") of
                true -> Blk = al_at(Blocks, al_nth(3, Ve)),
                Args = maps:get(xa_air_blk_name(Blk), Inc1, nil),
                J = case (Args =:= nil orelse Args =:= []) of
                    true -> -1;
                    false -> xa_air_opt_sf_param_pos(xa_air_blk_params(Blk), Nm, 0)
                end,
                case ((J < 0) orelse (J >= xa_list_len(Args))) of
                    true -> nil;
                    false -> xa_air_ipa_chain_uniq_p(al_nth(J, Args), Vt, Blocks, Inc1, Uc, al_wrap((Fuel - 1)))
                end;
                false -> case ((Dop =:= "h.check") orelse (Dop =:= "h.refine")) of
                    true -> Ins = xa_air_ipa_def_inst(Nm, Vt, Blocks),
                    Args_1 = case (Ins =:= nil orelse Ins =:= []) of
                        true -> nil;
                        false -> xa_air_inst_args(Ins)
                    end,
                    Src = case (Dop =:= "h.check") of
                        true -> al_nth(1, Args_1);
                        false -> al_car(Args_1)
                    end,
                    case (Src =:= nil orelse Src =:= []) of
                        true -> nil;
                        false -> xa_air_ipa_chain_uniq_p(Src, Vt, Blocks, Inc1, Uc, al_wrap((Fuel - 1)))
                    end;
                    false -> case (Dop =:= "call.rt") of
                        true -> Ins_1 = xa_air_ipa_def_inst(Nm, Vt, Blocks),
                        Args_2 = case (Ins_1 =:= nil orelse Ins_1 =:= []) of
                            true -> nil;
                            false -> xa_air_inst_args(Ins_1)
                        end,
                        (not ((is_list(Args_2) andalso Args_2 =/= []) andalso
    (xa_air_v_op_tag(al_car(Args_2)) =:= 'imm-sym') andalso
    ((al_str(xa_air_v_op_arg1(al_car(Args_2))) =:= "rt_b_f64") orelse
        (al_str(xa_air_v_op_arg1(al_car(Args_2))) =:= "rt_b_f64_i64"))));
                        false -> true
                    end
                end
            end
        end
    end.

%% Classifies a freshly allocated `f64` box operand as `'fresh` only when its entire use chain is single-use, else `'f64`.
xa_air_ipa_fresh_cls(Op, Ctx) ->
    Uc = al_nth(4, Ctx),
    case ((Uc =:= nil orelse Uc =:= []) orelse
        al_truthy(xa_air_ipa_chain_uniq_p(Op, al_nth(0, Ctx), al_nth(1, Ctx), al_nth(2, Ctx), Uc, 16))) of
        true -> fresh;
        false -> f64
    end.

%% True when no subsequent `h.refine` in `insts[i..n)` would remain pinned after folding an earlier `h.refine` to `h.const`.
xa_air_opt_h_refine_prefix_ok_p(Insts, I, N, CvalM) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_inst_op(Ins),
            Opstr = case is_list(Op) of
                true -> Op;
                false -> al_str(Op)
            end,
            case (not (Opstr =:= "h.refine")) of
                true -> true;
                false ->
                    Dsts = xa_air_inst_dsts(Ins),
                    D0 = case (is_list(Dsts) andalso Dsts =/= []) of
                        true -> xa_air_v_dst_name(al_car(Dsts));
                        false -> nil
                    end,
                    Args = xa_air_inst_args(Ins),
                    Cv = case (is_list(D0) andalso (is_list(Args) andalso Args =/= [])) of
                        true -> xa_air_opt_h_resolve_cval(al_car(Args), CvalM);
                        false -> nil
                    end,
                    case ((is_list(Cv) andalso Cv =/= []) andalso
                        (al_car(Cv) =:= fix) andalso
                        al_null(xa_air_inst_attrs(Ins))) of
                        true -> xa_air_opt_h_refine_prefix_ok_p(Insts, al_wrap((I + 1)), N, al_put(CvalM, D0, Cv));
                        false -> nil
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

