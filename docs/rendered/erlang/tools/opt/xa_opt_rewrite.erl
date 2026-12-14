% [Alien pure view (erlang) | 158 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xao_filter_unshadowed_laws_loop/3, xao_filter_unshadowed_laws/2, xao_expr_has_relevant_op_loop/3, xao_lambda_paths_loop/2, xao_push_path_items/3, xao_lambda_moved_p/2, xao_vec_like_head_p/1, xao_tag_lit_p/1, xao_vec_tags_loop/2, xao_count_keys/2, xao_vec_tag_created_p/2, xao_some_key_grew_p/3, xao_keep_vec_tag/3, xao_egraph_optimize_single/7, xao_egraph_optimize_single_k_ctx/9, xao_egraph_optimize_single_k/8, xao_bcerts_pcerts/2, xao_drop_setq_iv/3, xao_drop_setq_iv_list/3, xao_opt_expr_list_d/14, xao_opt_expr_list/13, xao_opt_bindings/14, xao_opt_letstar_bindings/15, xao_cond_marker_p/1, xao_when_kw_p/1, xao_guardless_body_fix/2, xao_opt_cond_clauses/14, xao_opt_case_clauses/14, xao_opt_match_clauses/16, xao_opt_recv_clauses/14, xao_classify_expr_loop/4, xao_optimize_expr_rec_d/10, xao_optimize_expr_rec/9, xao_optimize_expr_rec_k/10, xao_optimize_expr_rec_k_d/11, xao_opt_rec_let/11, xao_opt_rec_letstar/10, xao_opt_rec_lambda/10, xao_opt_rec_app/12, xao_optimize_expr/4, xao_put_sym_both/2, xao_put_sym_type/2, xao_shadow_struct_fields/3, xao_shadow_data_var_fields/3, xao_shadow_data_variants/2, xao_known_field_type_p/1, xao_tparams_set/2, xao_eparams_set/2, xao_extract_struct_fields_with/2, xao_extract_struct_fields/1, xao_trait_super_kw_p/1, xao_decl_result_taint_kind/1, xao_decl_result_taint_kind_al/2, xao_collect_taint_decls_al/3, xao_collect_taint_decls/2, xao_collect_module_taints_al/4, xao_collect_module_taints/3, xao_taints_merge/3, xao_shadow_trait_members/2, xao_collect_top_shadow/2, xao_shadow_prefix_all/4, xao_shadow_merge_op_only_loop/2, xao_shadow_merge_op_only/2, xao_shadow_merge_preserve_loop/3, xao_shadow_merge_preserve_val/2, xao_shadow_merge_loop/3, xao_shadow_merge/2, xao_defun_certifiable_p/9, xao_collect_mod_body_exps/3, xao_put_sym_both_shared/2, xao_append_syms_to_map/2, xao_export_kind/2, xao_rekind_exports_loop/3, xao_rekind_exports/2, xao_append_only_syms/3, xao_collect_mod_exports_with_imps/2, xao_has_top_module_p/2, xao_collect_ext_mod_exports/3, xao_collect_mod_exports/2, xao_mod_seg_start_p/1, xao_mod_seg_char_p/1, xao_valid_mod_seg_loop/3, xao_valid_mod_seg_p/1, xao_valid_mod_name_loop/5, xao_valid_mod_name_p/1, xao_split_mod_segs_loop/5, xao_mod_name_to_relpath/1, xao_all_syms_no_slash_p/1, xao_parse_import_opts_strict/4, xao_apply_import_shadow/3, xao_apply_imports_in_body/3, xao_any_custom_name_p/2, xao_certs_use_custom_p/2, xao_cert_shadow_keys/0, xao_narrow_cert_shadow_loop/3, xao_narrow_cert_shadow/1, xao_user_struct_base_p/1, xao_opt_one_defun_form_a/9, xao_opt_one_defun_form/8, xao_opt_impl_members_loop/14, xao_opt_one_top_form_a/11, xao_opt_one_top_form/10, xao_opt_one_form_task/8, xao_opt_program_seq_loop_m_a/16, xao_opt_program_seq_loop_m/15, xao_opt_program_seq_loop/14, xao_pair_forms_with_shadow/4, xao_opt_pforms_seq_loop_a/14, xao_opt_program_chunk_a/9, xao_opt_program_chunk/8, xao_form_opt_weight/1, xao_weigh_items_loop/4, xao_unwrap_wforms_loop/2, xao_take_weight_chunk/4, xao_split_4_chunks_by/2, xao_split_4_chunks/1, xao_pmap_chunks/2, xao_merge_chunk_results/1, xao_has_top_import_p/1, xao_opt_forms_chunk_uniform_a/10, xao_opt_forms_chunk_uniform/9, xao_split_4_chunks_plain/1, xao_opt_program_loop_ex_a/11, xao_opt_program_loop_ex/10, xao_opt_program_loop/8, xao_optimize_program_cert_with_shadow_ex_tl/9, xao_optimize_program_cert_with_shadow_ex/7, xao_optimize_program_cert_with_shadow/6, xao_optimize_program_cert_ex/5, xao_optimize_program_cert/4, xao_optimize_program/4]).

%% Drop laws referencing any lexically shadowed symbol before proof verification.
xao_filter_unshadowed_laws_loop(Laws, Shadow, Acc) ->
    case (Laws =:= nil orelse Laws =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Law = al_car(Laws),
            case (al_truthy(xao_pat_uses_shadow_p(xao_law_lhs(Law), Shadow)) orelse
                al_truthy(xao_pat_uses_shadow_p(xao_law_rhs(Law), Shadow))) of
                true -> xao_filter_unshadowed_laws_loop(al_cdr(Laws), Shadow, Acc);
                false -> xao_filter_unshadowed_laws_loop(al_cdr(Laws), Shadow, al_cons(Law, Acc))
            end
    end.

%% Filter the law list to only unshadowed laws, short-circuiting when the shadow map is empty.
xao_filter_unshadowed_laws(Laws, Shadow) ->
    case ((Shadow =:= nil orelse Shadow =:= []) orelse (al_len(Shadow) =:= 0)) of
        true -> Laws;
        false -> xao_filter_unshadowed_laws_loop(Laws, Shadow, nil)
    end.

%% Iterative pre-scan checking whether an expression calls any unshadowed law-indexed or constant-foldable operator so irrelevant expressions bypass e-graph building.
xao_expr_has_relevant_op_loop(Stk, RelOps, Shadow) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Cur = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((not (is_list(Cur) andalso Cur =/= [])) orelse
                (not is_atom(al_car(Cur))) orelse
                (not al_truthy(xao_proper_list_p(Cur))) orelse
                al_truthy(xao_special_opaque_head_p(al_car(Cur))) orelse
                maps:is_key(al_car(Cur), Shadow)) of
                true -> xao_expr_has_relevant_op_loop(Rem, RelOps, Shadow);
                false -> case maps:is_key(al_car(Cur), RelOps) of
                    true -> true;
                    false -> xao_expr_has_relevant_op_loop(xao_rev_append(al_cdr(Cur), Rem), RelOps, Shadow)
                end
            end
    end.

%% Root-to-lambda operator paths in pre-order (quoted data skipped), one reversed head list per literal lambda.
xao_lambda_paths_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            It = al_car(Stk),
            E = al_car(It),
            Path = al_cdr(It),
            Rem = al_cdr(Stk),
            case ((not (is_list(E) andalso E =/= [])) orelse al_truthy(xao_fl_form_p(E))) of
                true -> xao_lambda_paths_loop(Rem, Acc);
                false -> case ((al_car(E) =:= quote) orelse (al_car(E) =:= quasiquote)) of
                    true -> xao_lambda_paths_loop(Rem, Acc);
                    false -> P2 = al_cons(case is_atom(al_car(E)) of
    true -> al_car(E);
    false -> 'xao-call'
end, Path),
                    xao_lambda_paths_loop(
                        xao_push_path_items(E, P2, Rem),
                        case (al_car(E) =:= lambda) of
                            true -> al_cons(Path, Acc);
                            false -> Acc
                        end
                    )
                end
            end
    end.

%% Push every element of a (possibly dotted) list with the same parent path onto the lambda-path worklist.
xao_push_path_items(Xs, Path, Stk) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xao_push_path_items(al_cdr(Xs), Path, al_cons(al_cons(al_car(Xs), Path), Stk));
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> Stk;
            false -> al_cons(al_cons(Xs, Path), Stk)
        end
    end.

%% A rewrite must not move, duplicate, drop or create a literal `(lambda ...)`: the compiler checks literal lambdas
%% statically in call heads, typed bindings and fn-typed arguments (and xa-try exempts them), so that can change compilation.
% -spec xao_lambda_moved_p(any(), any()) -> boolean().
xao_lambda_moved_p(Expr, Cand) ->
    (not (xao_lambda_paths_loop([[Expr]], nil) =:= xao_lambda_paths_loop([[Cand]], nil))).

%% Heads whose slot 0 the compiler reads as a constructor tag: a quoted '__pvec / '__struct_* symbol or an ADT tag
%% number there makes the call a pvec, struct or data value statically.
% -spec xao_vec_like_head_p(any()) -> boolean().
xao_vec_like_head_p(H) ->
    ((H =:= vec) orelse (H =:= '__xa_raw_f64_struct') orelse (H =:= '__xa_raw_i64_struct')).

%% Literal that may act as a constructor tag (number, string, float or quoted form); variables and calls never do.
% -spec xao_tag_lit_p(any()) -> boolean().
xao_tag_lit_p(X) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case (al_car(X) =:= quote) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xao_fl_form_p(X)
            end;
        false -> (not is_atom(X))
    end.

%% Printed keys of the literal slot-0 tags of every vec-like call (quoted data skipped), one per call.
xao_vec_tags_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((not (is_list(E) andalso E =/= [])) orelse al_truthy(xao_fl_form_p(E))) of
                true -> xao_vec_tags_loop(Rem, Acc);
                false -> case ((al_car(E) =:= quote) orelse (al_car(E) =:= quasiquote)) of
                    true -> xao_vec_tags_loop(Rem, Acc);
                    false -> xao_vec_tags_loop(
                        xao_push_vec_or_pair(E, Rem),
                        case (al_truthy(xao_vec_like_head_p(al_car(E))) andalso
                            al_pairp(al_cdr(E)) andalso
                            al_truthy(xao_tag_lit_p(al_car(al_cdr(E))))) of
                            true -> al_cons(format_sexp(al_car(al_cdr(E))), Acc);
                            false -> Acc
                        end
                    )
                end
            end
    end.

%% Count how many times each key occurs in a list of strings.
% -spec xao_count_keys(any(), #{string() => integer()}) -> any().
xao_count_keys(Ks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false -> xao_count_keys(al_cdr(Ks), al_put(M, al_car(Ks), al_wrap((al_map_get_or(M, al_car(Ks), 0) + 1))))
    end.

%% True when a rewrite puts a literal into the tag slot of more vec-like calls than before (F1: a folded '__pvec,
%% '__struct_* or ADT number would retype a plain (vec ...) and can break compilation).
% -spec xao_vec_tag_created_p(any(), any()) -> boolean().
xao_vec_tag_created_p(Expr, Cand) ->
    Kc = xao_vec_tags_loop([Cand], nil),
    case (not (Kc =:= nil orelse Kc =:= [])) of
        true ->
            begin
                Me = xao_count_keys(xao_vec_tags_loop([Expr], nil), #{}),
                Mc = xao_count_keys(Kc, #{}),
                xao_some_key_grew_p(maps:keys(Mc), Mc, Me)
            end;
        false -> nil
    end.

%% True when some key has a larger count in `mc` than in `me`.
% -spec xao_some_key_grew_p(any(), any(), any()) -> boolean().
xao_some_key_grew_p(Ks, Mc, Me) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case (maps:get(al_car(Ks), Mc, nil) > al_map_get_or(Me, al_car(Ks), 0)) of
            true -> true;
            false -> xao_some_key_grew_p(al_cdr(Ks), Mc, Me)
        end
    end.

%% Keep a vec-like call's original slot-0 argument when its separate optimization produced a new literal (F1).
xao_keep_vec_tag(Hd, Args, Oargs) ->
    case (al_truthy(xao_vec_like_head_p(Hd)) andalso
        (is_list(Args) andalso Args =/= []) andalso
        (is_list(Oargs) andalso Oargs =/= []) andalso
        al_truthy(xao_tag_lit_p(al_car(Oargs))) andalso
        (not (al_car(Oargs) =:= al_car(Args)))) of
        true -> al_cons(al_car(Args), al_cdr(Oargs));
        false -> Oargs
    end.

%% Return the cheapest possible root member directly: only a leaf or zero-argument shift can cost 10.
%% The smallest node ID still wins ties, exactly as in extraction. All other candidates need relaxation.
% local
% -spec xao_cost10_member(xao_int_list(), xao_raw_table(), xao_int_set(), integer()) -> integer().
xao_cost10_member(Nids, Raw, Red, Best) ->
    case (Nids =:= nil orelse Nids =:= []) of
        true -> Best;
        false ->
            Nid = al_car(Nids),
            case (((Best >= 0) andalso (Nid >= Best)) orelse maps:is_key(Nid, Red)) of
                true -> xao_cost10_member(al_cdr(Nids), Raw, Red, Best);
                false ->
                    Enode = xao_nd_enode(maps:get(Nid, Raw, nil)),
                    xao_cost10_member(
                        al_cdr(Nids),
                        Raw,
                        Red,
                        case ((al_car(Enode) =:= leaf) orelse
                            (al_null(al_car(al_cdr(al_cdr(Enode)))) andalso
                                ((al_car(al_cdr(Enode)) =:= fxshl) orelse (al_car(al_cdr(Enode)) =:= fxshr)))) of
                            true -> Nid;
                            false -> Best
                        end
                    )
            end
    end.

%% Resolve the known lower bound without a whole-graph table; otherwise use normal cycle-safe extraction.
% local
% -spec xao_extract_root(integer(), list(), any(), xao_shadow_set()) -> {integer(), list()}.
xao_extract_root(RootNid, Eg, ImpureFns, Shadow) ->
    Cid = xao_find(RootNid, xao_eg_uf(Eg)),
    Best = xao_cost10_member(maps:get(Cid, xao_eg_classes(Eg), nil), xao_eg_raw(Eg), xao_eg_reduced(Eg), -1),
    case (Best >= 0) of
        true -> {values, Best, Eg};
        false -> xao_extract_best(Cid, xao_compute_costs(Eg), Eg, #{}, ImpureFns, Shadow)
    end.

%% Run proof-carrying e-graph saturation on a single expression (with opaque subforms already optimized)
%% Returns (values opt-expr steps verified-p changed-p)
xao_egraph_optimize_single(Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars) ->
    xao_egraph_optimize_single_k(Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, nil).

%% E-graph optimization under root class `k` and effect/alias context `tctx`.
xao_egraph_optimize_single_k_ctx(Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, K, Tctx) ->
    case ((MaxIters =< 0) orelse
        (NodeCap =< 0) orelse
        (not (is_list(Expr) andalso Expr =/= [])) orelse
        (not is_atom(al_car(Expr))) orelse
        (not al_truthy(xao_proper_list_p(Expr))) orelse
        al_truthy(xao_special_opaque_head_p(al_car(Expr))) orelse
        maps:is_key(al_car(Expr), Shadow)) of
        true -> {values, Expr, nil, true, nil};
        false ->
            LawIdx = xao_ensure_law_index(Laws),
            LitRules = al_at(LawIdx, 2),
            RelOps = al_at(LawIdx, 3),
            case ((LitRules =:= nil orelse LitRules =:= []) andalso
                (not al_truthy(xao_expr_has_relevant_op_loop([Expr], RelOps, Shadow)))) of
                true -> {values, Expr, nil, true, nil};
                false ->
                    Ares = begin
                        % with-arena
                        {values, RootNid, Eg1} = xao_add_expr(Expr, xao_eg_empty(), ImpureFns, Shadow),
                        {values, _Iters, Eg2} = xao_sat_loop_ctx(
                            Eg1,
                            RootNid,
                            LawIdx,
                            0,
                            MaxIters,
                            NodeCap,
                            ImpureFns,
                            Shadow,
                            IntVars,
                            case (K =:= nil orelse K =:= []) of
                                true -> nil;
                                false -> al_cons(RootNid, K)
                            end,
                            Tctx
                        ),
                        case al_null(xao_eg_pedges(Eg2)) of
                            true -> nil;
                            false ->
                                {values, BestNid, Eg3} = xao_extract_root(RootNid, Eg2, ImpureFns, Shadow),
                                Nd = maps:get(BestNid, xao_eg_raw(Eg3), nil),
                                case (Nd =:= nil orelse Nd =:= []) of
                                    true -> nil;
                                    false ->
                                        Cand = xao_nd_expr(Nd),
                                        case ((Cand =:= Expr) orelse
                                            al_truthy(xao_lambda_moved_p(Expr, Cand)) orelse
                                            al_truthy(xao_vec_tag_created_p(Expr, Cand))) of
                                            true -> nil;
                                            false ->
                                                Steps = xao_explain(RootNid, BestNid, Eg3),
                                                Ok = case (Steps =:= nil orelse Steps =:= []) of
                                                    true -> (Expr =:= Cand);
                                                    false ->
                                                        xao_verify_chain_loop_k_ctx(
                                                            Expr,
                                                            Cand,
                                                            Steps,
                                                            al_at(LawIdx, 4),
                                                            ImpureFns,
                                                            Shadow,
                                                            IntVars,
                                                            K,
                                                            Tctx
                                                        )
                                                end,
                                                case al_truthy(Ok) of
                                                    true -> al_vec([Cand, Steps]);
                                                    false -> 0
                                                end
                                        end
                                end
                        end
                    end,
                    case (Ares =:= nil orelse Ares =:= []) of
                        true -> {values, Expr, nil, true, nil};
                        false -> case (is_tuple(Ares) andalso element(1, Ares) =:= al_vec) of
                            true -> {values, al_at(Ares, 0), al_at(Ares, 1), true, true};
                            false -> {values, Expr, nil, nil, nil}
                        end
                    end
            end
    end.

%% E-graph optimization where k (nil or the declared return class) marks expr as a def body root for the root exception.
xao_egraph_optimize_single_k(Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, K) ->
    xao_egraph_optimize_single_k_ctx(Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, K, nil).

%% Recursive bottom-up optimizer preserving quote, let/let* bindings, lambda params,
%% mv-let vars, case keys, setq target, etc., while tracking lexical shadowing, types & proof certs.
%% Extract non-nil per-binding proof certificates from a list of let/let* binding cert records.
xao_bcerts_pcerts(Bcerts, Acc) ->
    case (Bcerts =:= nil orelse Bcerts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Bc = al_car(Bcerts),
            case ((not (Bc =:= nil orelse Bc =:= [])) andalso (not al_null(al_at(Bc, 3)))) of
                true -> xao_bcerts_pcerts(al_cdr(Bcerts), al_cons(al_at(Bc, 3), Acc));
                false -> xao_bcerts_pcerts(al_cdr(Bcerts), Acc)
            end
    end.

%% Remove any variables mutated by `setq` inside `expr` from the known-integer-variable map (preserving `'non-int` guards).
xao_drop_setq_iv(Expr, HasSetq, Iv) ->
    case ((HasSetq =:= nil orelse HasSetq =:= []) orelse (al_len(Iv) =:= 0)) of
        true -> Iv;
        false -> xao_intvars_del_mut_syms(xao_collect_setq_vars(Expr, nil), Iv)
    end.

%% Remove variables mutated by `setq` across a list of expressions from the known-integer-variable map (preserving `'non-int` guards).
xao_drop_setq_iv_list(Exprs, HasSetq, Iv) ->
    case ((HasSetq =:= nil orelse HasSetq =:= []) orelse (al_len(Iv) =:= 0)) of
        true -> Iv;
        false -> xao_intvars_del_mut_syms(xao_collect_setq_vars_list(Exprs, nil), Iv)
    end.

%% Depth-bounded sequence optimizer invalidating type facts after any setq.
% -spec xao_opt_expr_list_d(any(), any(), any(), any(), any(), any(), any(), any(), any(), integer(), any(), any(), any(), any()) -> any().
xao_opt_expr_list_d(Exprs, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Depth, Acc, Certs, AllOk, AnyChg) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> {values, lists:reverse(Acc), AllOk, AnyChg, lists:reverse(Certs)};
        false ->
            {values, Oe, Steps, Ok, Chg, Pcert} = xao_optimize_expr_rec_d(
                al_car(Exprs),
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                Shadow,
                IntVars,
                HasSetq,
                Epset,
                Depth
            ),
            Iv1 = xao_drop_setq_iv(al_car(Exprs), HasSetq, IntVars),
            xao_opt_expr_list_d(
                al_cdr(Exprs),
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                Shadow,
                Iv1,
                HasSetq,
                Epset,
                Depth,
                al_cons(Oe, Acc),
                al_cons(Pcert, Certs),
                case al_truthy(AllOk) of true -> Ok; false -> nil end,
                case AnyChg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg end
            )
    end.

%% Optimize a sequence of expressions in order while invalidating type facts after any setq.
xao_opt_expr_list(Exprs, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Acc, Certs, AllOk, AnyChg) ->
    xao_opt_expr_list_d(
        Exprs,
        Laws,
        MaxIters,
        NodeCap,
        ImpureFns,
        Shadow,
        IntVars,
        HasSetq,
        Epset,
        0,
        Acc,
        Certs,
        AllOk,
        AnyChg
    ).

%% Optimize parallel let/par-let binding RHS expressions and collect per-binding proof certs.
% -spec xao_opt_bindings(any(), any(), any(), any(), any(), any(), any(), any(), any(), integer(), any(), any(), any(), any()) -> any().
xao_opt_bindings(Binds, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Depth, Acc, Bcerts, AllOk, AnyChg) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> {values, lists:reverse(Acc), AllOk, AnyChg, lists:reverse(Bcerts)};
        false ->
            B = al_car(Binds),
            case ((is_list(B) andalso B =/= []) andalso al_truthy(xao_list_len_eq_fast(B, 2))) of
                true ->
                    {values, Ov, Steps, Ok, Chg, Pcert} = xao_optimize_expr_rec_d(
                        al_car(al_cdr(B)),
                        Laws,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        Shadow,
                        IntVars,
                        HasSetq,
                        Epset,
                        Depth
                    ),
                    Iv1 = xao_drop_setq_iv(al_car(al_cdr(B)), HasSetq, IntVars),
                    Bc = al_vec([xao_bind_var_sym(B), al_car(al_cdr(B)), Ov, Pcert, al_car(B)]),
                    xao_opt_bindings(
                        al_cdr(Binds),
                        Laws,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        Shadow,
                        Iv1,
                        HasSetq,
                        Epset,
                        Depth,
                        al_cons([al_car(B), Ov], Acc),
                        al_cons(Bc, Bcerts),
                        case al_truthy(AllOk) of true -> Ok; false -> nil end,
                        case AnyChg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg end
                    );
                false ->
                    xao_opt_bindings(
                        al_cdr(Binds),
                        Laws,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        Shadow,
                        IntVars,
                        HasSetq,
                        Epset,
                        Depth,
                        al_cons(B, Acc),
                        al_cons(nil, Bcerts),
                        AllOk,
                        AnyChg
                    )
            end
    end.

%% Optimize sequential let* binding RHSes while incrementally updating lexical shadow and type maps.
% -spec xao_opt_letstar_bindings(any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), integer(), any(), any(), any(), any()) -> any().
xao_opt_letstar_bindings(Binds, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Muts, Depth, Acc, Bcerts, AllOk, AnyChg) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> {values, lists:reverse(Acc), Shadow, IntVars, al_vec([AllOk, AnyChg, lists:reverse(Bcerts)])};
        false ->
            B = al_car(Binds),
            case ((is_list(B) andalso B =/= []) andalso al_truthy(xao_list_len_eq_fast(B, 2))) of
                true ->
                    {values, Ov, Steps, Ok, Chg, Pcert} = xao_optimize_expr_rec_d(
                        al_car(al_cdr(B)),
                        Laws,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        Shadow,
                        IntVars,
                        HasSetq,
                        Epset,
                        Depth
                    ),
                    Nb = [al_car(B), Ov],
                    Vs = xao_bind_var_sym(Nb),
                    Sh1 = case (Vs =:= nil orelse Vs =:= []) of
                        true -> Shadow;
                        false -> al_put(Shadow, Vs, true)
                    end,
                    Iv0 = xao_drop_setq_iv(al_car(al_cdr(B)), HasSetq, IntVars),
                    Iv1 = case (Muts =:= nil orelse Muts =:= []) of
                        true -> xao_bind_update_intvars_ctx(Nb, Shadow, Iv0, Epset);
                        false -> xao_intvars_del_mut_syms(Muts, xao_bind_update_intvars_ctx(Nb, Shadow, Iv0, Epset))
                    end,
                    Bc = al_vec([Vs, al_car(al_cdr(B)), Ov, Pcert, al_car(B)]),
                    xao_opt_letstar_bindings(
                        al_cdr(Binds),
                        Laws,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        Sh1,
                        Iv1,
                        HasSetq,
                        Epset,
                        Muts,
                        Depth,
                        al_cons(Nb, Acc),
                        al_cons(Bc, Bcerts),
                        case al_truthy(AllOk) of true -> Ok; false -> nil end,
                        case AnyChg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg end
                    );
                false ->
                    xao_opt_letstar_bindings(
                        al_cdr(Binds),
                        Laws,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        Shadow,
                        IntVars,
                        HasSetq,
                        Epset,
                        Muts,
                        Depth,
                        al_cons(B, Acc),
                        al_cons(nil, Bcerts),
                        AllOk,
                        AnyChg
                    )
            end
    end.

%% Symbols the compiler reads as a cond catch-all test (t, else, otherwise when not bound): a rewritten test must
%% never become one, since an unbound `else` is an error as an expression but a catch-all as a test.
% -spec xao_cond_marker_p(any()) -> boolean().
xao_cond_marker_p(X) ->
    case is_atom(X) of
        true ->
            begin
                S = string:lowercase(al_str(X)),
                ((S =:= "t") orelse (S =:= "else") orelse (S =:= "otherwise"))
            end;
        false -> nil
    end.

%% The match/recv-match guard marker (`:when`, compared case-insensitively like the compiler).
% -spec xao_when_kw_p(any()) -> boolean().
xao_when_kw_p(X) ->
    (is_atom(X) andalso (string:lowercase(al_str(X)) =:= ":when")).

%% Guardless clause body after optimization: a first form rewritten into the `:when` marker would be re-read as a
%% guard, so the original first form (never `:when` in a valid guardless clause) is put back.
xao_guardless_body_fix(Body, Obody) ->
    case ((is_list(Obody) andalso Obody =/= []) andalso
        al_truthy(xao_when_kw_p(al_car(Obody))) andalso
        (not al_truthy(xao_when_kw_p(al_car(Body))))) of
        true -> al_cons(al_car(Body), al_cdr(Obody));
        false -> Obody
    end.

%% Optimize cond clause tests and bodies while preserving else/t markers and tracking setq mutations.
% -spec xao_opt_cond_clauses(any(), any(), any(), any(), any(), any(), any(), any(), any(), integer(), any(), any(), any(), any()) -> any().
xao_opt_cond_clauses(Clauses, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Depth, Acc, Certs, AllOk, AnyChg) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> {values, lists:reverse(Acc), AllOk, AnyChg, al_vec([opaque, Certs])};
        false ->
            Cl = al_car(Clauses),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xao_proper_list_p(Cl))) of
                true ->
                    Iv1 = xao_drop_setq_iv_list(Cl, HasSetq, IntVars),
                    case (al_pairp(al_cdr(Cl)) andalso ((al_car(Cl) =:= 'else') orelse (al_car(Cl) =:= true))) of
                        true ->
                            {values, Obody, Ok, Chg, Bcerts} = xao_opt_expr_list_d(
                                al_cdr(Cl),
                                Laws,
                                MaxIters,
                                NodeCap,
                                ImpureFns,
                                Shadow,
                                IntVars,
                                HasSetq,
                                Epset,
                                Depth,
                                nil,
                                nil,
                                true,
                                nil
                            ),
                            xao_opt_cond_clauses(
                                al_cdr(Clauses),
                                Laws,
                                MaxIters,
                                NodeCap,
                                ImpureFns,
                                Shadow,
                                Iv1,
                                HasSetq,
                                Epset,
                                Depth,
                                al_cons(al_cons(al_car(Cl), Obody), Acc),
                                xao_append_fast(Bcerts, Certs),
                                case al_truthy(AllOk) of true -> Ok; false -> nil end,
                                case AnyChg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg end
                            );
                        false ->
                            {values, Ocl0, Ok_1, Chg0, Ccerts} = xao_opt_expr_list_d(
                                Cl,
                                Laws,
                                MaxIters,
                                NodeCap,
                                ImpureFns,
                                Shadow,
                                IntVars,
                                HasSetq,
                                Epset,
                                Depth,
                                nil,
                                nil,
                                true,
                                nil
                            ),
                            Ocl = case ((not (al_car(Ocl0) =:= al_car(Cl))) andalso al_truthy(xao_cond_marker_p(al_car(Ocl0)))) of
                                true -> al_cons(al_car(Cl), al_cdr(Ocl0));
                                false -> Ocl0
                            end,
                            Chg_1 = case al_truthy(Chg0) of true -> ((Ocl =:= Ocl0) orelse (not (Ocl =:= Cl))); false -> nil end,
                            Ccerts1 = case (Ocl =:= Ocl0) of
                                true -> Ccerts;
                                false -> al_cons(nil, al_cdr(Ccerts))
                            end,
                            xao_opt_cond_clauses(
                                al_cdr(Clauses),
                                Laws,
                                MaxIters,
                                NodeCap,
                                ImpureFns,
                                Shadow,
                                Iv1,
                                HasSetq,
                                Epset,
                                Depth,
                                al_cons(Ocl, Acc),
                                xao_append_fast(Ccerts1, Certs),
                                case al_truthy(AllOk) of true -> Ok_1; false -> nil end,
                                case AnyChg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Chg_1 end
                            )
                    end;
                false ->
                    xao_opt_cond_clauses(
                        al_cdr(Clauses),
                        Laws,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        Shadow,
                        IntVars,
                        HasSetq,
                        Epset,
                        Depth,
                        al_cons(Cl, Acc),
                        Certs,
                        AllOk,
                        AnyChg
                    )
            end
    end.

%% Optimize case branch bodies while keeping literal dispatch keys untouched.
% -spec xao_opt_case_clauses(any(), any(), any(), any(), any(), any(), any(), any(), any(), integer(), any(), any(), any(), any()) -> any().
xao_opt_case_clauses(Clauses, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Depth, Acc, Certs, AllOk, AnyChg) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> {values, lists:reverse(Acc), AllOk, AnyChg, al_vec([opaque, Certs])};
        false ->
            Cl = al_car(Clauses),
            case ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xao_proper_list_p(Cl)) andalso
                al_pairp(al_cdr(Cl))) of
                true ->
                    {values, Obody, Ok, Chg, Bcerts} = xao_opt_expr_list_d(
                        al_cdr(Cl),
                        Laws,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        Shadow,
                        IntVars,
                        HasSetq,
                        Epset,
                        Depth,
                        nil,
                        nil,
                        true,
                        nil
                    ),
                    xao_opt_case_clauses(
                        al_cdr(Clauses),
                        Laws,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        Shadow,
                        IntVars,
                        HasSetq,
                        Epset,
                        Depth,
                        al_cons(al_cons(al_car(Cl), Obody), Acc),
                        xao_append_fast(Bcerts, Certs),
                        case al_truthy(AllOk) of true -> Ok; false -> nil end,
                        case AnyChg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg end
                    );
                false ->
                    xao_opt_case_clauses(
                        al_cdr(Clauses),
                        Laws,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        Shadow,
                        IntVars,
                        HasSetq,
                        Epset,
                        Depth,
                        al_cons(Cl, Acc),
                        Certs,
                        AllOk,
                        AnyChg
                    )
            end
    end.

%% Optimize a pattern clause without leaking pattern bindings or guard mutations into adjacent clauses; `scrut` and
%% `scrut-k` supply the scrutinee expression and kind used to taint pattern binders against declared ADT/struct fields.
% local
% -spec xao_opt_pattern_clause(any(), any(), any(), integer(), integer(), any(), any(), any(), boolean(), any(), any(), integer()) -> any().
xao_opt_pattern_clause(Cl, Scrut, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, ScrutK, Depth) ->
    {values, Pat, HasG, Guard, Body, Wkw} = xao_split_match_clause(Cl),
    {values, Opat, Ok0, ChgP, Pcerts} = xao_t18_opt_pat_d(Pat, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Depth),
    IvD = xao_drop_setq_iv_list(xao_t18_collect_pat_dflts(Pat, nil), HasSetq, IntVars),
    Pvars = xao_collect_match_pat_vars(Pat, nil),
    Csh = xao_shadow_add_syms(Pvars, Shadow),
    Civ = xao_match_clause_iv(Pat, Scrut, ScrutK, Shadow, IvD, Epset),
    case al_truthy(HasG) of
        true ->
            {values, Og, _Gs, Ok1, Chg1, Gpc} = xao_optimize_expr_rec_d(Guard, Laws, MaxIters, NodeCap, ImpureFns, Csh, Civ, HasSetq, Epset, Depth),
            Civ1 = xao_drop_setq_iv(Guard, HasSetq, Civ),
            {values, Obody, Ok2, Chg2, Bcerts} = xao_opt_expr_list_d(
                Body,
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                Csh,
                Civ1,
                HasSetq,
                Epset,
                Depth,
                nil,
                nil,
                true,
                nil
            ),
            {values, [Opat | [Wkw | al_cons(Og, Obody)]], case al_truthy(Ok0) of
    true ->
        case al_truthy(Ok1) of true -> Ok2; false -> nil end;
    false -> nil
end, case ChgP of
    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
    _ ->
        case Chg1 of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Chg2 end
end, xao_append_fast(Pcerts, al_cons(Gpc, Bcerts))};
        false ->
            {values, Obody0, Ok, Chg0, Bcerts_1} = xao_opt_expr_list_d(
                Body,
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                Csh,
                Civ,
                HasSetq,
                Epset,
                Depth,
                nil,
                nil,
                true,
                nil
            ),
            Obody_1 = xao_guardless_body_fix(Body, Obody0),
            ChgB = case al_truthy(Chg0) of
                true ->
                    ((Obody_1 =:= Obody0) orelse (not (Obody_1 =:= Body)));
                false -> nil
            end,
            Bcerts1 = case (Obody_1 =:= Obody0) of
                true -> Bcerts_1;
                false -> al_cons(nil, al_cdr(Bcerts_1))
            end,
            {values, al_cons(Opat, Obody_1), case al_truthy(Ok0) of true -> Ok; false -> nil end, case ChgP of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> ChgB end, xao_append_fast(Pcerts, Bcerts1)}
    end.

%% Optimize a receive timeout before its body so assignments in the timeout invalidate body type facts.
% local
% -spec xao_opt_timeout_clause(any(), any(), integer(), integer(), any(), any(), any(), boolean(), any(), integer()) -> any().
xao_opt_timeout_clause(Cl, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Depth) ->
    A0 = al_car(Cl),
    case al_pairp(al_cdr(A0)) of
        true ->
            {values, Oto, _Ts, Ok1, Chg1, Tpc} = xao_optimize_expr_rec_d(
                al_car(al_cdr(A0)),
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                Shadow,
                IntVars,
                HasSetq,
                Epset,
                Depth
            ),
            Iv1 = xao_drop_setq_iv(al_car(al_cdr(A0)), HasSetq, IntVars),
            {values, Obody, Ok2, Chg2, Bcerts} = xao_opt_expr_list_d(
                al_cdr(Cl),
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                Shadow,
                Iv1,
                HasSetq,
                Epset,
                Depth,
                nil,
                nil,
                true,
                nil
            ),
            {values, al_cons([al_car(A0) | al_cons(Oto, al_cdr(al_cdr(A0)))], Obody), case al_truthy(Ok1) of true -> Ok2; false -> nil end, case Chg1 of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg2 end, al_cons(Tpc, Bcerts)};
        false ->
            {values, Obody_1, Ok, Chg, Bcerts_1} = xao_opt_expr_list_d(
                al_cdr(Cl),
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                Shadow,
                IntVars,
                HasSetq,
                Epset,
                Depth,
                nil,
                nil,
                true,
                nil
            ),
            {values, al_cons(A0, Obody_1), Ok, Chg, Bcerts_1}
    end.

%% Traverse match and receive clauses in source order, keeping opaque certificate order and malformed clauses intact.
% local
% -spec xao_opt_pattern_clauses(any(), any(), any(), integer(), integer(), any(), any(), any(), boolean(), any(), boolean(), any(), integer(), any(), any(), boolean(), boolean()) -> any().
xao_opt_pattern_clauses(Clauses, Scrut, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Recv, ScrutK, Depth, Acc, Certs, AllOk, AnyChg) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> {values, lists:reverse(Acc), AllOk, AnyChg, al_vec([opaque, Certs])};
        false ->
            Cl = al_car(Clauses),
            {values, Out, Ok, Chg, LocalCerts} = case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xao_proper_list_p(Cl)))) of
                true -> {values, Cl, true, nil, nil};
                false -> case (al_truthy(Recv) andalso
                    al_pairp(al_car(Cl)) andalso
                    is_atom(al_car(al_car(Cl))) andalso
                    (string:lowercase(al_str(al_car(al_car(Cl)))) =:= ":after")) of
                    true -> xao_opt_timeout_clause(
                        Cl,
                        Laws,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        Shadow,
                        IntVars,
                        HasSetq,
                        Epset,
                        Depth
                    );
                    false -> case al_pairp(al_cdr(Cl)) of
                        true -> xao_opt_pattern_clause(
                            Cl,
                            Scrut,
                            Laws,
                            MaxIters,
                            NodeCap,
                            ImpureFns,
                            Shadow,
                            IntVars,
                            HasSetq,
                            Epset,
                            ScrutK,
                            Depth
                        );
                        false -> {values, Cl, true, nil, nil}
                    end
                end
            end,
            xao_opt_pattern_clauses(
                al_cdr(Clauses),
                Scrut,
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                Shadow,
                IntVars,
                HasSetq,
                Epset,
                Recv,
                ScrutK,
                Depth,
                al_cons(Out, Acc),
                xao_append_fast(LocalCerts, Certs),
                case al_truthy(AllOk) of true -> Ok; false -> nil end,
                case AnyChg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg end
            )
    end.

%% Match patterns inherit the caller's scrutinee expression and classification.
% -spec xao_opt_match_clauses(any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), integer(), any(), any(), any(), any()) -> any().
xao_opt_match_clauses(Clauses, Scrut, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, ScrutK, Depth, Acc, Certs, AllOk, AnyChg) ->
    xao_opt_pattern_clauses(
        Clauses,
        Scrut,
        Laws,
        MaxIters,
        NodeCap,
        ImpureFns,
        Shadow,
        IntVars,
        HasSetq,
        Epset,
        nil,
        ScrutK,
        Depth,
        Acc,
        Certs,
        AllOk,
        AnyChg
    ).

%% Actor messages may be any value including BigInts, and only receive allows an `:after` timeout clause.
% -spec xao_opt_recv_clauses(any(), any(), any(), any(), any(), any(), any(), any(), any(), integer(), any(), any(), any(), any()) -> any().
xao_opt_recv_clauses(Clauses, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Depth, Acc, Certs, AllOk, AnyChg) ->
    xao_opt_pattern_clauses(
        Clauses,
        nil,
        Laws,
        MaxIters,
        NodeCap,
        ImpureFns,
        Shadow,
        IntVars,
        HasSetq,
        Epset,
        true,
        num,
        Depth,
        Acc,
        Certs,
        AllOk,
        AnyChg
    ).

%% Single-pass classification of a regular call's subexpressions:
%%   0 = no special/shadowed descendant AND no relevant law/const-fold op (skip completely!)
%%   1 = no special/shadowed descendant, HAS relevant op (run e-graph directly)
%%   2 = HAS special/shadowed descendant (optimize children bottom-up first)
xao_classify_expr_loop(Stk, RelOps, Shadow, HasRel) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true ->
            case al_truthy(HasRel) of
                true -> 1;
                false -> 0
            end;
        false ->
            Cur = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(Cur) andalso Cur =/= [])) of
                true -> xao_classify_expr_loop(Rem, RelOps, Shadow, HasRel);
                false ->
                    Hd = al_car(Cur),
                    case (not is_atom(Hd)) of
                        true -> 2;
                        false -> case (Hd =:= quote) of
                            true -> xao_classify_expr_loop(Rem, RelOps, Shadow, HasRel);
                            false -> case (al_truthy(xao_special_opaque_head_p(Hd)) orelse maps:is_key(Hd, Shadow)) of
                                true -> 2;
                                false -> case al_truthy(xao_proper_list_p(al_cdr(Cur))) of
                                    true -> xao_classify_expr_loop(
                                        xao_rev_append(al_cdr(Cur), Rem),
                                        RelOps,
                                        Shadow,
                                        case HasRel of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                maps:is_key(Hd, RelOps)
                                        end
                                    );
                                    false -> 2
                                end
                            end
                        end
                    end
            end
    end.

%% Depth-bounded bottom-up AST optimizer without root return-class exception.
% -spec xao_optimize_expr_rec_d(any(), any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xao_optimize_expr_rec_d(Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Depth) ->
    xao_optimize_expr_rec_k_d(
        Expr,
        Laws,
        MaxIters,
        NodeCap,
        ImpureFns,
        Shadow,
        IntVars,
        HasSetq,
        Epset,
        nil,
        Depth
    ).

%% Bottom-up AST optimizer preserving special forms, lexical shadowing, setq invalidation, effect scope, and proof certs.
xao_optimize_expr_rec(Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset) ->
    xao_optimize_expr_rec_k_d(
        Expr,
        Laws,
        MaxIters,
        NodeCap,
        ImpureFns,
        Shadow,
        IntVars,
        HasSetq,
        Epset,
        nil,
        0
    ).

%% xao-optimize-expr-rec where root-k (nil or a declared return class) applies the root exception to expr itself only;
%% every nested call goes through xao-optimize-expr-rec-d, so no subexpression can narrow.
xao_optimize_expr_rec_k(Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, RootK) ->
    xao_optimize_expr_rec_k_d(
        Expr,
        Laws,
        MaxIters,
        NodeCap,
        ImpureFns,
        Shadow,
        IntVars,
        HasSetq,
        Epset,
        RootK,
        0
    ).

%% Depth-bounded implementation of xao-optimize-expr-rec-k (leaves expressions past depth 256 verbatim without stack overflow).
% -spec xao_optimize_expr_rec_k_d(any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xao_optimize_expr_rec_k_d(Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, RootK, Depth) ->
    case ((Depth >= 256) orelse
        (not (is_list(Expr) andalso Expr =/= [])) orelse
        (not al_truthy(xao_proper_list_p(Expr)))) of
        true -> {values, Expr, nil, true, nil, nil};
        false ->
            Hd = al_car(Expr),
            Nd = al_wrap((Depth + 1)),
            case (not is_atom(Hd)) of
                true -> Iv1 = xao_drop_setq_iv(Hd, HasSetq, IntVars),
                {values, Oargs, Ok2, Chg2, Acerts} = xao_opt_expr_list_d(
                    al_cdr(Expr),
                    Laws,
                    MaxIters,
                    NodeCap,
                    ImpureFns,
                    Shadow,
                    Iv1,
                    HasSetq,
                    Epset,
                    Nd,
                    nil,
                    nil,
                    true,
                    nil
                ),
                {values, case al_truthy(Chg2) of
    true -> al_cons(Hd, Oargs);
    false -> Expr
end, nil, Ok2, Chg2, case al_truthy(Chg2) of
    true -> al_vec([opaque, al_cons(nil, Acerts)]);
    false -> nil
end};
                false -> case ((Hd =:= quote) orelse
                    (Hd =:= quasiquote) orelse
                    (Hd =:= unquote) orelse
                    (Hd =:= 'unquote-splicing')) of
                    true -> {values, Expr, nil, true, nil, nil};
                    false -> case (((Hd =:= 'let') orelse (Hd =:= 'par-let')) andalso (xao_proper_list_len(Expr) >= 3)) of
                        true -> xao_opt_rec_let(Hd, Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Nd);
                        false -> case (Hd =:= 'pack-dyn') of
                            true -> xao_t18b_opt_pack_d(Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Nd);
                            false -> case (Hd =:= 'par-let') of
                                true -> {values, Expr, nil, true, nil, nil};
                                false -> case ((Hd =:= future) andalso al_truthy(xao_list_len_eq_fast(Expr, 2))) of
                                    true -> {values, Obody, _Fsteps, Ok, Chg, Fpc} = xao_optimize_expr_rec_d(
                                        al_car(al_cdr(Expr)),
                                        Laws,
                                        MaxIters,
                                        NodeCap,
                                        ImpureFns,
                                        Shadow,
                                        IntVars,
                                        HasSetq,
                                        Epset,
                                        Nd
                                    ),
                                    {values, case al_truthy(Chg) of
    true -> [future, Obody];
    false -> Expr
end, nil, Ok, Chg, case al_truthy(Chg) of
    true -> al_vec([opaque, [Fpc]]);
    false -> nil
end};
                                    false -> case (Hd =:= future) of
                                        true -> {values, Expr, nil, true, nil, nil};
                                        false -> case (Hd =:= '->>') of
                                            true -> {values, Expr, nil, true, nil, nil};
                                            false -> case ((Hd =:= 'let*') andalso (xao_proper_list_len(Expr) >= 3)) of
                                                true -> xao_opt_rec_letstar(Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Nd);
                                                false -> case (Hd =:= lambda) of
                                                    true -> xao_opt_rec_lambda(Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Nd);
                                                    false -> case ((Hd =:= 'mv-let') orelse (Hd =:= bind)) of
                                                        true -> case (not ((xao_proper_list_len(Expr) >= 4) andalso
                                                            al_truthy(xao_proper_list_p(al_car(al_cdr(Expr)))) andalso
                                                            al_truthy(xao_valid_typed_binders_with_p(al_car(al_cdr(Expr)), Epset)))) of
                                                            true -> {values, Expr, nil, true, nil, nil};
                                                            false ->
                                                                {values, Orhs, Rsteps, Ok1, Chg1, Rpc} = xao_optimize_expr_rec_d(
                                                                    al_nth(2, Expr),
                                                                    Laws,
                                                                    MaxIters,
                                                                    NodeCap,
                                                                    ImpureFns,
                                                                    Shadow,
                                                                    IntVars,
                                                                    HasSetq,
                                                                    Epset,
                                                                    Nd
                                                                ),
                                                                Bsh = xao_shadow_add_params(al_car(al_cdr(Expr)), Shadow),
                                                                Iv0 = xao_drop_setq_iv(al_nth(2, Expr), HasSetq, IntVars),
                                                                Biv = xao_bind_update_mv_intvars(al_car(al_cdr(Expr)), al_nth(2, Expr), Shadow, IntVars, Iv0, Epset),
                                                                {values, Obody_1, Ok2_1, Chg2_1, Bcerts} = xao_opt_expr_list_d(
                                                                    al_cdr(al_cdr(al_cdr(Expr))),
                                                                    Laws,
                                                                    MaxIters,
                                                                    NodeCap,
                                                                    ImpureFns,
                                                                    Bsh,
                                                                    Biv,
                                                                    HasSetq,
                                                                    Epset,
                                                                    Nd,
                                                                    nil,
                                                                    nil,
                                                                    true,
                                                                    nil
                                                                ),
                                                                Anyc = case Chg1 of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg2_1 end,
                                                                {values, case al_truthy(Anyc) of
    true -> [Hd | [al_car(al_cdr(Expr)) | al_cons(Orhs, Obody_1)]];
    false -> Expr
end, nil, case al_truthy(Ok1) of true -> Ok2_1; false -> nil end, Anyc, case al_truthy(Anyc) of
    true -> al_vec([opaque, al_cons(Rpc, Bcerts)]);
    false -> nil
end}
                                                        end;
                                                        false -> case (Hd =:= 'cond') of
                                                            true -> {values, Ocl, Ok_1, Chg_1, Cpc} = xao_opt_cond_clauses(
                                                                al_cdr(Expr),
                                                                Laws,
                                                                MaxIters,
                                                                NodeCap,
                                                                ImpureFns,
                                                                Shadow,
                                                                IntVars,
                                                                HasSetq,
                                                                Epset,
                                                                Nd,
                                                                nil,
                                                                nil,
                                                                true,
                                                                nil
                                                            ),
                                                            {values, case al_truthy(Chg_1) of
    true -> al_cons('cond', Ocl);
    false -> Expr
end, nil, Ok_1, Chg_1, case al_truthy(Chg_1) of
    true -> Cpc;
    false -> nil
end};
                                                            false -> case ((Hd =:= 'case') andalso (xao_proper_list_len(Expr) >= 2)) of
                                                                true -> {values, Oscrut, Ssteps, Ok1_1, Chg1_1, Spc} = xao_optimize_expr_rec_d(
                                                                    al_car(al_cdr(Expr)),
                                                                    Laws,
                                                                    MaxIters,
                                                                    NodeCap,
                                                                    ImpureFns,
                                                                    Shadow,
                                                                    IntVars,
                                                                    HasSetq,
                                                                    Epset,
                                                                    Nd
                                                                ),
                                                                Civ = xao_drop_setq_iv(al_car(al_cdr(Expr)), HasSetq, IntVars),
                                                                {values, Ocl_1, Ok2_2, Chg2_2, Cpc_1} = xao_opt_case_clauses(
                                                                    al_cdr(al_cdr(Expr)),
                                                                    Laws,
                                                                    MaxIters,
                                                                    NodeCap,
                                                                    ImpureFns,
                                                                    Shadow,
                                                                    Civ,
                                                                    HasSetq,
                                                                    Epset,
                                                                    Nd,
                                                                    nil,
                                                                    nil,
                                                                    true,
                                                                    nil
                                                                ),
                                                                Anyc_1 = case Chg1_1 of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Chg2_2 end,
                                                                {values, case al_truthy(Anyc_1) of
    true -> ['case' | al_cons(Oscrut, Ocl_1)];
    false -> Expr
end, nil, case al_truthy(Ok1_1) of true -> Ok2_2; false -> nil end, Anyc_1, case al_truthy(Anyc_1) of
    true -> al_vec([opaque, [Spc, Cpc_1]]);
    false -> nil
end};
                                                                false -> case ((Hd =:= match) andalso (xao_proper_list_len(Expr) >= 2)) of
                                                                    true -> {values, Oscrut_1, Ssteps_1, Ok1_2, Chg1_2, Spc_1} = xao_optimize_expr_rec_d(
                                                                        al_car(al_cdr(Expr)),
                                                                        Laws,
                                                                        MaxIters,
                                                                        NodeCap,
                                                                        ImpureFns,
                                                                        Shadow,
                                                                        IntVars,
                                                                        HasSetq,
                                                                        Epset,
                                                                        Nd
                                                                    ),
                                                                    ScrutK = xao_scrutinee_pvar_kind_ctx(
                                                                        al_car(al_cdr(Expr)),
                                                                        xao_expr_may_be_non_int_ctx_p(al_car(al_cdr(Expr)), Shadow, IntVars, Epset),
                                                                        Shadow,
                                                                        IntVars,
                                                                        Epset
                                                                    ),
                                                                    Iv0_1 = xao_drop_setq_iv(al_car(al_cdr(Expr)), HasSetq, IntVars),
                                                                    {values, Ocl_2, Ok2_3, Chg2_3, Cpc_2} = xao_opt_match_clauses(
                                                                        al_cdr(al_cdr(Expr)),
                                                                        al_car(al_cdr(Expr)),
                                                                        Laws,
                                                                        MaxIters,
                                                                        NodeCap,
                                                                        ImpureFns,
                                                                        Shadow,
                                                                        Iv0_1,
                                                                        HasSetq,
                                                                        Epset,
                                                                        ScrutK,
                                                                        Nd,
                                                                        nil,
                                                                        nil,
                                                                        true,
                                                                        nil
                                                                    ),
                                                                    Anyc_2 = case Chg1_2 of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> Chg2_3 end,
                                                                    {values, case al_truthy(Anyc_2) of
    true -> [match | al_cons(Oscrut_1, Ocl_2)];
    false -> Expr
end, nil, case al_truthy(Ok1_2) of true -> Ok2_3; false -> nil end, Anyc_2, case al_truthy(Anyc_2) of
    true -> al_vec([opaque, [Spc_1, Cpc_2]]);
    false -> nil
end};
                                                                    false -> case ((Hd =:= 'recv-match') andalso (xao_proper_list_len(Expr) >= 1)) of
                                                                        true -> {values, Ocl_3, Ok_2, Chg_2, Cpc_3} = xao_opt_recv_clauses(
                                                                            al_cdr(Expr),
                                                                            Laws,
                                                                            MaxIters,
                                                                            NodeCap,
                                                                            ImpureFns,
                                                                            Shadow,
                                                                            IntVars,
                                                                            HasSetq,
                                                                            Epset,
                                                                            Nd,
                                                                            nil,
                                                                            nil,
                                                                            true,
                                                                            nil
                                                                        ),
                                                                        {values, case al_truthy(Chg_2) of
    true -> al_cons('recv-match', Ocl_3);
    false -> Expr
end, nil, Ok_2, Chg_2, case al_truthy(Chg_2) of
    true -> Cpc_3;
    false -> nil
end};
                                                                        false -> case ((Hd =:= 'if-some') orelse (Hd =:= 'when-some')) of
                                                                            true -> xao_t18_opt_some(Hd, Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Nd);
                                                                            false -> case ((Hd =:= 'if-match') orelse (Hd =:= 'when-match')) of
                                                                                true -> xao_t18_opt_ifmatch(
                                                                                    Hd,
                                                                                    Expr,
                                                                                    Laws,
                                                                                    MaxIters,
                                                                                    NodeCap,
                                                                                    ImpureFns,
                                                                                    Shadow,
                                                                                    IntVars,
                                                                                    HasSetq,
                                                                                    Epset,
                                                                                    Nd
                                                                                );
                                                                                false -> case ((Hd =:= module) orelse (Hd =:= import)) of
                                                                                    true -> {values, Expr, nil, true, nil, nil};
                                                                                    false -> case (Hd =:= while) of
                                                                                        true -> IvW = xao_drop_setq_iv_list(al_cdr(Expr), HasSetq, IntVars),
                                                                                        {values, Oargs_1, Ok_3, Chg_3, Certs} = xao_opt_expr_list_d(
                                                                                            al_cdr(Expr),
                                                                                            Laws,
                                                                                            MaxIters,
                                                                                            NodeCap,
                                                                                            ImpureFns,
                                                                                            Shadow,
                                                                                            IvW,
                                                                                            HasSetq,
                                                                                            Epset,
                                                                                            Nd,
                                                                                            nil,
                                                                                            nil,
                                                                                            true,
                                                                                            nil
                                                                                        ),
                                                                                        {values, case al_truthy(Chg_3) of
    true -> al_cons(while, Oargs_1);
    false -> Expr
end, nil, Ok_3, Chg_3, case al_truthy(Chg_3) of
    true -> al_vec([opaque, Certs]);
    false -> nil
end};
                                                                                        false -> case ((Hd =:= progn) orelse
                                                                                            (Hd =:= 'with-arena') orelse
                                                                                            (Hd =:= 'catch-return') orelse
                                                                                            (Hd =:= 'return-val')) of
                                                                                            true -> {values, Oargs_2, Ok_4, Chg_4, Certs_1} = xao_opt_expr_list_d(
                                                                                                al_cdr(Expr),
                                                                                                Laws,
                                                                                                MaxIters,
                                                                                                NodeCap,
                                                                                                ImpureFns,
                                                                                                Shadow,
                                                                                                IntVars,
                                                                                                HasSetq,
                                                                                                Epset,
                                                                                                Nd,
                                                                                                nil,
                                                                                                nil,
                                                                                                true,
                                                                                                nil
                                                                                            ),
                                                                                            {values, case al_truthy(Chg_4) of
    true -> al_cons(Hd, Oargs_2);
    false -> Expr
end, nil, Ok_4, Chg_4, case al_truthy(Chg_4) of
    true -> al_vec([opaque, Certs_1]);
    false -> nil
end};
                                                                                            false -> case ((Hd =:= setq) andalso al_truthy(xao_list_len_eq_fast(Expr, 3))) of
                                                                                                true -> {values, Ov, Vsteps, Ok_5, Chg_5, Vpc} = xao_optimize_expr_rec_d(
                                                                                                    al_nth(2, Expr),
                                                                                                    Laws,
                                                                                                    MaxIters,
                                                                                                    NodeCap,
                                                                                                    ImpureFns,
                                                                                                    Shadow,
                                                                                                    IntVars,
                                                                                                    HasSetq,
                                                                                                    Epset,
                                                                                                    Nd
                                                                                                ),
                                                                                                {values, case al_truthy(Chg_5) of
    true -> [setq, al_car(al_cdr(Expr)), Ov];
    false -> Expr
end, nil, Ok_5, Chg_5, case al_truthy(Chg_5) of
    true -> al_vec([opaque, [Vpc]]);
    false -> nil
end};
                                                                                                false -> case (Hd =:= defvar) of
                                                                                                    true -> {values, Expr, nil, true, nil, nil};
                                                                                                    false -> case maps:is_key(Hd, Shadow) of
                                                                                                        true -> {values, Oargs0, Ok_6, Chg0, Certs0} = xao_opt_expr_list_d(
                                                                                                            al_cdr(Expr),
                                                                                                            Laws,
                                                                                                            MaxIters,
                                                                                                            NodeCap,
                                                                                                            ImpureFns,
                                                                                                            Shadow,
                                                                                                            IntVars,
                                                                                                            HasSetq,
                                                                                                            Epset,
                                                                                                            Nd,
                                                                                                            nil,
                                                                                                            nil,
                                                                                                            true,
                                                                                                            nil
                                                                                                        ),
                                                                                                        Oargs_3 = xao_keep_vec_tag(Hd, al_cdr(Expr), Oargs0),
                                                                                                        Chg_6 = case al_truthy(Chg0) of true -> (not (Oargs_3 =:= al_cdr(Expr))); false -> nil end,
                                                                                                        Certs_2 = case (Oargs_3 =:= Oargs0) of
                                                                                                            true -> Certs0;
                                                                                                            false -> al_cons(nil, al_cdr(Certs0))
                                                                                                        end,
                                                                                                        {values, case al_truthy(Chg_6) of
    true -> al_cons(Hd, Oargs_3);
    false -> Expr
end, nil, Ok_6, Chg_6, case al_truthy(Chg_6) of
    true -> al_vec([opaque, Certs_2]);
    false -> nil
end};
                                                                                                        false -> xao_opt_rec_app(
                                                                                                            Hd,
                                                                                                            Expr,
                                                                                                            Laws,
                                                                                                            MaxIters,
                                                                                                            NodeCap,
                                                                                                            ImpureFns,
                                                                                                            Shadow,
                                                                                                            IntVars,
                                                                                                            HasSetq,
                                                                                                            Epset,
                                                                                                            RootK,
                                                                                                            Nd
                                                                                                        )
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

%% xao-optimize-expr-rec-k-d arm for let/par-let: optimizes the bindings and then the body under the parallel
%% binding envs, returning (values expr steps ok changed cert) with a let cert when the shape allows it.
% -spec xao_opt_rec_let(any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xao_opt_rec_let(Hd, Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Depth) ->
    case (not (al_truthy(xao_proper_list_p(al_car(al_cdr(Expr)))) andalso
        al_truthy(xao_valid_let_binds_with_p(al_car(al_cdr(Expr)), nil, Epset)))) of
        true -> {values, Expr, nil, true, nil, nil};
        false ->
            Muts = case al_truthy(HasSetq) of
                true -> xao_collect_setq_vars_list(al_cdr(al_cdr(Expr)), xao_binds_rhs_setq_syms(al_car(al_cdr(Expr)), nil));
                false -> nil
            end,
            Iv0 = case (Muts =:= nil orelse Muts =:= []) of
                true -> IntVars;
                false -> xao_intvars_del_mut_syms(Muts, IntVars)
            end,
            {values, Obinds, Ok1, Chg1, Bcerts} = xao_opt_bindings(
                al_car(al_cdr(Expr)),
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                Shadow,
                Iv0,
                HasSetq,
                Epset,
                Depth,
                nil,
                nil,
                true,
                nil
            ),
            {values, Bsh, Biv0} = xao_let_update_envs_ctx(Obinds, Shadow, Iv0, Shadow, Iv0, Epset),
            Biv = case (Muts =:= nil orelse Muts =:= []) of
                true -> Biv0;
                false -> xao_intvars_del_mut_syms(Muts, Biv0)
            end,
            {values, Obody, Ok2, Chg2, BodyCerts} = xao_opt_expr_list_d(
                al_cdr(al_cdr(Expr)),
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                Bsh,
                Biv,
                HasSetq,
                Epset,
                Depth,
                nil,
                nil,
                true,
                nil
            ),
            Anyc = case Chg1 of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg2 end,
            Pc = case (not al_truthy(Anyc)) of
                true -> nil;
                false -> case ((Hd =:= 'let') andalso
                    al_truthy(xao_list_len_eq_fast(Obody, 1)) andalso
                    al_truthy(xao_valid_let_binds_with_p(al_car(al_cdr(Expr)), nil, Epset))) of
                    true -> al_vec(['let', Bcerts, al_car(BodyCerts)]);
                    false -> al_vec([opaque, xao_append_fast(xao_bcerts_pcerts(Bcerts, nil), BodyCerts)])
                end
            end,
            {values, case al_truthy(Anyc) of
    true -> [Hd | al_cons(Obinds, Obody)];
    false -> Expr
end, nil, case al_truthy(Ok1) of true -> Ok2; false -> nil end, Anyc, Pc}
    end.

%% xao-optimize-expr-rec-k-d arm for let*: optimizes the bindings sequentially and the body under the final
%% envs, returning (values expr steps ok changed cert) with a let* cert when the shape allows it.
% -spec xao_opt_rec_letstar(any(), any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xao_opt_rec_letstar(Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Depth) ->
    case (not (al_truthy(xao_proper_list_p(al_car(al_cdr(Expr)))) andalso
        al_truthy(xao_valid_let_binds_with_p(al_car(al_cdr(Expr)), nil, Epset)))) of
        true -> {values, Expr, nil, true, nil, nil};
        false ->
            Muts = case al_truthy(HasSetq) of
                true -> xao_collect_setq_vars_list(al_cdr(al_cdr(Expr)), xao_binds_rhs_setq_syms(al_car(al_cdr(Expr)), nil));
                false -> nil
            end,
            Iv0 = case (Muts =:= nil orelse Muts =:= []) of
                true -> IntVars;
                false -> xao_intvars_del_mut_syms(Muts, IntVars)
            end,
            {values, Obinds, Bsh, Biv, Binfo} = xao_opt_letstar_bindings(
                al_car(al_cdr(Expr)),
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                Shadow,
                Iv0,
                HasSetq,
                Epset,
                Muts,
                Depth,
                nil,
                nil,
                true,
                nil
            ),
            Ok1 = al_at(Binfo, 0),
            Chg1 = al_at(Binfo, 1),
            Bcerts = al_at(Binfo, 2),
            {values, Obody, Ok2, Chg2, BodyCerts} = xao_opt_expr_list_d(
                al_cdr(al_cdr(Expr)),
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                Bsh,
                Biv,
                HasSetq,
                Epset,
                Depth,
                nil,
                nil,
                true,
                nil
            ),
            Anyc = case Chg1 of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg2 end,
            Pc = case (not al_truthy(Anyc)) of
                true -> nil;
                false -> case (al_truthy(xao_list_len_eq_fast(Obody, 1)) andalso
                    al_truthy(xao_valid_let_binds_with_p(al_car(al_cdr(Expr)), nil, Epset))) of
                    true -> al_vec(['let*', Bcerts, al_car(BodyCerts)]);
                    false -> al_vec([opaque, xao_append_fast(xao_bcerts_pcerts(Bcerts, nil), BodyCerts)])
                end
            end,
            {values, case al_truthy(Anyc) of
    true -> ['let*' | al_cons(Obinds, Obody)];
    false -> Expr
end, nil, case al_truthy(Ok1) of true -> Ok2; false -> nil end, Anyc, Pc}
    end.

%% xao-optimize-expr-rec-k-d arm for lambda: optimizes the body under the param-shadowed envs and never lets a
%% rewritten first body form be re-read as a -> return annotation.
% -spec xao_opt_rec_lambda(any(), any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xao_opt_rec_lambda(Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Depth) ->
    {values, Lok, Params, Rpre, Body} = xao_split_lambda_parts_with(Expr, Epset),
    case (Lok =:= nil orelse Lok =:= []) of
        true -> {values, Expr, nil, true, nil, nil};
        false ->
            Psh = xao_shadow_add_params(Params, Shadow),
            Piv0 = xao_intvars_update_binder_params_al(Params, IntVars, xao_tctx_caller_aliases(Epset)),
            Piv = xao_drop_setq_iv_list(Body, HasSetq, Piv0),
            {values, Obody0, Ok, Chg0, Certs0} = xao_opt_expr_list_d(
                Body,
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                Psh,
                Piv,
                HasSetq,
                Epset,
                Depth,
                nil,
                nil,
                true,
                nil
            ),
            Hijack = case al_truthy(Chg0) of
                true ->
                    ((Rpre =:= nil orelse Rpre =:= []) andalso
                        (is_list(Obody0) andalso Obody0 =/= []) andalso
                        is_atom(al_car(Obody0)) andalso
                        (string:lowercase(al_str(al_car(Obody0))) =:= "->") andalso
                        (not (is_atom(al_car(Body)) andalso (string:lowercase(al_str(al_car(Body))) =:= "->"))));
                false -> nil
            end,
            Obody = case al_truthy(Hijack) of
                true -> al_cons(al_car(Body), al_cdr(Obody0));
                false -> Obody0
            end,
            Chg = case al_truthy(Chg0) of
                true ->
                    ((not al_truthy(Hijack)) orelse (not (Obody =:= Body)));
                false -> nil
            end,
            Certs = case al_truthy(Hijack) of
                true ->
                    case al_truthy(Chg) of
                        true -> al_cons(nil, al_cdr(Certs0));
                        false -> nil
                    end;
                false -> Certs0
            end,
            {values, case al_truthy(Chg) of
    true -> [lambda | al_cons(Params, xao_append_fast(Rpre, Obody))];
    false -> Expr
end, nil, Ok, Chg, case al_truthy(Chg) of
    true -> al_vec([opaque, Certs]);
    false -> nil
end}
    end.

%% True when list `xs` has strictly more than `lim` elements without computing its full length.
% local
% -spec xao_list_len_gt_p(any(), integer()) -> boolean().
xao_list_len_gt_p(Xs, Lim) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (Lim =< 0) of
            true -> true;
            false -> xao_list_len_gt_p(al_cdr(Xs), al_wrap((Lim - 1)))
        end
    end.

%% True when any directed rule in `drs` has a root pattern matching `arity` arguments.
% local
% -spec xao_dr_list_arity_p(list(list()), integer()) -> boolean().
xao_dr_list_arity_p(Drs, Arity) ->
    case (Drs =:= nil orelse Drs =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Pat = al_at(al_car(Drs), 2),
            case (is_list(Pat) andalso Pat =/= []) of
                true ->
                    case (al_car(Pat) =:= papp) of true -> xao_list_len_eq(al_nth(2, Pat), Arity); false -> nil end;
                false -> nil
            end
        end) of
            true -> true;
            false -> xao_dr_list_arity_p(al_cdr(Drs), Arity)
        end
    end.

%% True when a call `(hd a1 ... aN)` can match any directed rule or root constant-fold pass at its own head.
% local
% -spec xao_root_can_match_p(any(), integer(), any(), any()) -> boolean().
xao_root_can_match_p(Hd, Arity, LawIdx, RootK) ->
    case case (Arity =:= 2) of
        true ->
            case xao_const_fold_op_p(Hd) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((RootK =:= i64) andalso ((Hd =:= '+') orelse (Hd =:= '-') orelse (Hd =:= '*')))
            end;
        false -> nil
    end of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            xao_dr_list_arity_p(al_map_get_or(al_at(LawIdx, 1), Hd, nil), Arity)
    end.

%% xao-optimize-expr-rec-k-d arm for a regular call: classifies special descendants and relevant law ops, then
%% optimizes args and runs the e-graph on the rebuilt call (root-k applies to this root only).
% -spec xao_opt_rec_app(any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xao_opt_rec_app(Hd, Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, RootK, Depth) ->
    LawIdx = xao_ensure_law_index(Laws),
    LitRules = al_at(LawIdx, 2),
    RelOps = al_at(LawIdx, 3),
    Cls = xao_classify_expr_loop(al_cdr(Expr), RelOps, Shadow, maps:is_key(Hd, RelOps)),
    WideSplit = case (Cls =:= 1) of
        true ->
            case (LitRules =:= nil orelse LitRules =:= []) of
                true ->
                    case al_truthy(xao_list_len_gt_p(al_cdr(Expr), 8)) of
                        true ->
                            (not al_truthy(xao_root_can_match_p(Hd, xao_proper_list_len(al_cdr(Expr)), LawIdx, RootK)));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    case ((Cls =:= 0) andalso (LitRules =:= nil orelse LitRules =:= [])) of
        true -> {values, Expr, nil, true, nil, nil};
        false -> case ((Cls =:= 2) orelse al_truthy(WideSplit)) of
            true -> {values, Oargs0, Ok1, Chg10, ArgCerts0} = xao_opt_expr_list_d(
                al_cdr(Expr),
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                Shadow,
                IntVars,
                HasSetq,
                Epset,
                Depth,
                nil,
                nil,
                true,
                nil
            ),
            Oargs = xao_keep_vec_tag(Hd, al_cdr(Expr), Oargs0),
            Chg1 = case al_truthy(Chg10) of true -> (not (Oargs =:= al_cdr(Expr))); false -> nil end,
            ArgCerts = case (Oargs =:= Oargs0) of
                true -> ArgCerts0;
                false -> al_cons(nil, al_cdr(ArgCerts0))
            end,
            Rebuilt = case al_truthy(Chg1) of
                true -> al_cons(Hd, Oargs);
                false -> Expr
            end,
            IvOuter = xao_drop_setq_iv_list(Oargs, HasSetq, IntVars),
            case al_truthy(WideSplit) of
                true ->
                    {values, Rebuilt, nil, Ok1, Chg1, case al_truthy(Chg1) of
    true -> al_vec([app, Hd, al_cdr(Expr), Oargs, ArgCerts, nil]);
    false -> nil
end};
                false ->
                    {values, Opt2, Steps2, Ok2, Chg2} = xao_egraph_optimize_single_k_ctx(
                        Rebuilt,
                        LawIdx,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        Shadow,
                        IvOuter,
                        RootK,
                        Epset
                    ),
                    Anyc = case Chg1 of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg2 end,
                    {values, Opt2, Steps2, case al_truthy(Ok1) of true -> Ok2; false -> nil end, Anyc, case al_truthy(Anyc) of
    true -> al_vec([app, Hd, al_cdr(Expr), Oargs, ArgCerts, Steps2]);
    false -> nil
end}
            end;
            false -> {values, Opt1, Steps1, Ok1_1, Chg1_1} = xao_egraph_optimize_single_k_ctx(
                Expr,
                LawIdx,
                MaxIters,
                NodeCap,
                ImpureFns,
                Shadow,
                IntVars,
                RootK,
                Epset
            ),
            {values, Opt1, Steps1, Ok1_1, Chg1_1, case al_truthy(Chg1_1) of
    true -> al_vec([steps, Steps1]);
    false -> nil
end}
        end
    end.

%% Public single-expression entry returning (values opt-expr steps verified-p)
xao_optimize_expr(Expr, Laws, MaxIters, NodeCap) ->
    LawIdx = xao_ensure_law_index(Laws),
    HasSetq = (not al_null(xao_collect_setq_vars(Expr, nil))),
    {values, Opt, Steps, Ok, Chg, _Pc} = xao_optimize_expr_rec(Expr, LawIdx, MaxIters, NodeCap, nil, #{}, #{}, HasSetq, nil),
    {values, Opt, Steps, Ok}.

%% Insert both a symbol and its lowercased form into a linear top-level shadow map.
% -spec xao_put_sym_both(xao_uniq_shadow_set(), any()) -> xao_uniq_shadow_set().
xao_put_sym_both(Acc, S) ->
    case (not is_atom(S)) of
        true -> Acc;
        false ->
            St = al_str(S),
            Low = string:lowercase(St),
            al_put(al_put(Acc, S, true), al_sym(Low), true)
    end.

%% Insert a struct/ADT type name as a type-only shadow entry: it shadows the builtin op but names no runtime value,
%% so an existing value binding `t` (a def, defvar or variant of the same name) is never downgraded to `'type`.
% -spec xao_put_sym_type(xao_uniq_shadow_set(), any()) -> xao_uniq_shadow_set().
xao_put_sym_type(Acc, S) ->
    case (not is_atom(S)) of
        true -> Acc;
        false ->
            Low = al_sym(string:lowercase(al_str(S))),
            Sv = al_map_get_or(Acc, S, nil),
            M1 = case (Sv =:= true) of
                true -> Acc;
                false -> al_put(Acc, S, type)
            end,
            Lv = al_map_get_or(M1, Low, nil),
            case (Lv =:= true) of
                true -> M1;
                false -> al_put(M1, Low, type)
            end
    end.

%% Add auto-generated struct accessor (S-field) and updater (S-with-field) names to the top-level shadow map.
% -spec xao_shadow_struct_fields(string(), list(any()), xao_uniq_shadow_set()) -> xao_uniq_shadow_set().
xao_shadow_struct_fields(Sn, Fields, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Acc;
        false ->
            Fld = al_car(Fields),
            Fsym = case (is_list(Fld) andalso Fld =/= []) of
                true -> al_car(Fld);
                false -> Fld
            end,
            case (not is_atom(Fsym)) of
                true -> xao_shadow_struct_fields(Sn, al_cdr(Fields), Acc);
                false ->
                    Fstr = al_str(Fsym),
                    M1 = xao_put_sym_both(Acc, al_sym((Sn ++ "-" ++ Fstr))),
                    M2 = xao_put_sym_both(M1, al_sym((Sn ++ "-with-" ++ Fstr))),
                    xao_shadow_struct_fields(Sn, al_cdr(Fields), M2)
            end
    end.

%% A one-field struct body `(S (a b))` is ambiguous when `b` is a bare symbol that names no recognized field type
%% and no type parameter: it reads either as one typed field `a : b` or as two untyped fields `a` and `b`. Returns
%% the second reading's extra field specs, whose generated names may not exist at runtime, or nil when the parse is
%% unambiguous.
% local
% -spec xao_struct_ambiguous_extra(any(), xao_str_set()) -> any().
xao_struct_ambiguous_extra(R2, Tpset) ->
    case ((is_list(R2) andalso R2 =/= []) andalso
        al_null(al_cdr(R2)) andalso
        al_pairp(al_car(R2)) andalso
        (not al_pairp(al_car(al_car(R2))))) of
        true ->
            F0 = al_car(R2),
            case (al_truthy(xao_list_len_eq(F0, 2)) andalso
                al_truthy(xao_non_nil_sym_p(al_car(al_cdr(F0)))) andalso
                (not al_truthy(xao_known_field_type_p(al_car(al_cdr(F0))))) andalso
                (not maps:is_key(string:lowercase(al_str(al_car(al_cdr(F0)))), Tpset))) of
                true -> al_cdr(F0);
                false -> nil
            end;
        false -> nil
    end.

%% Register the accessor and updater names of an AMBIGUOUS struct field reading as shadow-only (`'type`) entries:
%% they still block a same-named builtin rewrite, but they never assert that the name is a defined total value, so
%% a reference to one is not treated as non-trapping and cannot be dropped by an `if-same` style rewrite.
% local
% -spec xao_shadow_struct_fields_uncertain(string(), list(any()), xao_uniq_shadow_set()) -> xao_uniq_shadow_set().
xao_shadow_struct_fields_uncertain(Sn, Fields, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Acc;
        false ->
            Fld = al_car(Fields),
            Fsym = case (is_list(Fld) andalso Fld =/= []) of
                true -> al_car(Fld);
                false -> Fld
            end,
            case (not is_atom(Fsym)) of
                true -> xao_shadow_struct_fields_uncertain(Sn, al_cdr(Fields), Acc);
                false ->
                    Fstr = al_str(Fsym),
                    M1 = xao_put_sym_type(Acc, al_sym((Sn ++ "-" ++ Fstr))),
                    M2 = xao_put_sym_type(M1, al_sym((Sn ++ "-with-" ++ Fstr))),
                    xao_shadow_struct_fields_uncertain(Sn, al_cdr(Fields), M2)
            end
    end.

%% Add auto-generated ADT variant field accessor (V-field) names to the top-level shadow map.
% -spec xao_shadow_data_var_fields(string(), list(any()), xao_uniq_shadow_set()) -> xao_uniq_shadow_set().
xao_shadow_data_var_fields(Vn, Fields, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Acc;
        false ->
            Fld = al_car(Fields),
            Fsym = case (is_list(Fld) andalso Fld =/= []) of
                true -> al_car(Fld);
                false -> Fld
            end,
            case (not is_atom(Fsym)) of
                true -> xao_shadow_data_var_fields(Vn, al_cdr(Fields), Acc);
                false ->
                    xao_shadow_data_var_fields(
                        Vn,
                        al_cdr(Fields),
                        xao_put_sym_both(Acc, al_sym((Vn ++ "-" ++ al_str(Fsym))))
                    )
            end
    end.

%% Add ADT variant constructors, predicates (V-p), and field accessors to the top-level shadow map.
% -spec xao_shadow_data_variants(list(any()), xao_uniq_shadow_set()) -> xao_uniq_shadow_set().
xao_shadow_data_variants(Vs, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Acc;
        false ->
            V = al_car(Vs),
            case is_atom(V) of
                true -> Vstr = al_str(V),
                M1 = xao_put_sym_both(Acc, V),
                M2 = xao_put_sym_both(M1, al_sym((Vstr ++ "-p"))),
                xao_shadow_data_variants(al_cdr(Vs), M2);
                false -> case ((is_list(V) andalso V =/= []) andalso is_atom(al_car(V))) of
                    true -> Vstr_1 = al_str(al_car(V)),
                    M1_1 = xao_put_sym_both(Acc, al_car(V)),
                    M2_1 = xao_put_sym_both(M1_1, al_sym((Vstr_1 ++ "-p"))),
                    M3 = case al_truthy(xao_proper_list_p(al_cdr(V))) of
                        true -> xao_shadow_data_var_fields(Vstr_1, al_cdr(V), M2_1);
                        false -> M2_1
                    end,
                    xao_shadow_data_variants(al_cdr(Vs), M3);
                    false -> xao_shadow_data_variants(al_cdr(Vs), Acc)
                end
            end
    end.

%% Recognize built-in field type annotations to disambiguate single-field vs parenthesized struct definitions.
% -spec xao_known_field_type_p(any()) -> boolean().
xao_known_field_type_p(X) ->
    case xao_int_type_p(X) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xao_list_type_p(X) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xao_sym_bang_p(X) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case case is_atom(X) of
                                true ->
                                    begin
                                        S = string:lowercase(al_str(X)),
                                        ((S =:= "f64") orelse
                                            (S =:= "float") orelse
                                            (S =:= "bool") orelse
                                            (S =:= "boolean") orelse
                                            (S =:= "num") orelse
                                            (S =:= "number") orelse
                                            (S =:= "str") orelse
                                            (S =:= "string") orelse
                                            (S =:= "sym") orelse
                                            (S =:= "symbol") orelse
                                            (S =:= "any") orelse
                                            (S =:= "val") orelse
                                            (S =:= "map") orelse
                                            (S =:= "vec") orelse
                                            (S =:= "vector") orelse
                                            (S =:= "pvec") orelse
                                            (S =:= "i64-vec") orelse
                                            (S =:= "f64-vec") orelse
                                            (S =:= "f32-vec") orelse
                                            (S =:= "i32-vec") orelse
                                            (S =:= "u8-vec") orelse
                                            (S =:= "pid") orelse
                                            (S =:= "slice") orelse
                                            (S =:= "pair") orelse
                                            (S =:= "future") orelse
                                            (S =:= "fn") orelse
                                            (S =:= "function"))
                                    end;
                                false -> nil
                            end of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (is_list(X) andalso X =/= []) of
                                        true ->
                                            case (not al_truthy(xao_fl_form_p(X))) of
                                                true ->
                                                    case al_truthy(xao_proper_list_p(X)) of
                                                        true ->
                                                            (is_atom(al_car(X)) andalso (not al_null(al_car(X))));
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

%% Collect generic struct and function type parameter names into a lowercase set for field-list disambiguation and
%% typing; a constrained `(tyvar TraitName)` binder registers its tyvar, so it types exactly like a plain type param.
% -spec xao_tparams_set(list(any()), xao_uniq_str_set()) -> xao_uniq_str_set().
xao_tparams_set(Tps, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> Acc;
        false -> case is_atom(al_car(Tps)) of
            true -> xao_tparams_set(al_cdr(Tps), al_put(Acc, string:lowercase(al_str(al_car(Tps))), true));
            false -> case (al_pairp(al_car(Tps)) andalso al_truthy(xao_non_nil_sym_p(al_car(al_car(Tps))))) of
                true -> xao_tparams_set(al_cdr(Tps), al_put(Acc, string:lowercase(al_str(al_car(al_car(Tps)))), true));
                false -> xao_tparams_set(al_cdr(Tps), Acc)
            end
        end
    end.

%% Collect function effect parameter names (!e) into a lowercase string set for cap and fn-effect validation.
% -spec xao_eparams_set(list(any()), xao_uniq_str_set()) -> xao_uniq_str_set().
xao_eparams_set(Eps, Acc) ->
    xao_tparams_set(Eps, Acc).

%% Extract the field specification list from either flat or parenthesized struct/defstruct syntax.
% -spec xao_extract_struct_fields_with(any(), xao_str_set()) -> any().
xao_extract_struct_fields_with(R2, Tpset) ->
    case (R2 =:= nil orelse R2 =:= []) of
        true -> nil;
        false -> case (al_null(al_cdr(R2)) andalso al_pairp(al_car(R2))) of
            true -> F0 = al_car(R2),
            case al_pairp(al_car(F0)) of
                true -> F0;
                false -> case (al_truthy(xao_list_len_eq(F0, 2)) andalso
                    (al_truthy(xao_known_field_type_p(al_car(al_cdr(F0)))) orelse
                        (is_atom(al_car(al_cdr(F0))) andalso
                            maps:is_key(string:lowercase(al_str(al_car(al_cdr(F0)))), Tpset)))) of
                    true -> R2;
                    false -> F0
                end
            end;
            false -> R2
        end
    end.

%% Extract struct field specifications with an empty generic type-parameter set.
xao_extract_struct_fields(R2) ->
    xao_extract_struct_fields_with(R2, #{}).

%% Recognize the Traits v2 `:super` header option keyword, whose following element lists supertraits rather than a
%% method spec, so neither contributes a dispatchable method name.
% -spec xao_trait_super_kw_p(any()) -> boolean().
xao_trait_super_kw_p(X) ->
    case al_truthy(xao_non_nil_sym_p(X)) of
        true ->
            (string:lowercase(al_str(X)) =:= ":super");
        false -> nil
    end.

%% Fail-closed taint kind a declared type in a result position (a return type or a field type) forces on every call
%% site that reads it: `'ret-exact-int` for `int`/`integer` and `'ret-num` for `num`/`number`, else nil. A refined
%% type such as `(int (> result 0))` is classified by its base.
xao_decl_result_taint_kind(Ty) ->
    Base = case ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xao_proper_list_p(Ty)) andalso
        al_pairp(al_cdr(Ty))) of
        true -> al_car(Ty);
        false -> Ty
    end,
    case al_truthy(xao_exact_int_type_p(Base)) of
        true -> 'ret-exact-int';
        false -> case al_truthy(xao_num_type_p(Base)) of
            true -> 'ret-num';
            false -> nil
        end
    end.

%% Alias-aware result taint: a declared `(type ...)` alias of `int` or `num`, plain, refined or generic, taints the
%% result exactly like the builtin spelling, so a call or field read through an alias can never reach a fixnum-only
%% or trusted custom rewrite as an untyped value.
xao_decl_result_taint_kind_al(Ty, Aliases) ->
    K = xao_decl_result_taint_kind(Ty),
    case (not (K =:= nil orelse K =:= [])) of
        true -> K;
        false ->
            Rk = xao_declared_type_kind_al(Ty, Aliases),
            case (Rk =:= 'exact-int') of
                true -> 'ret-exact-int';
                false -> case (Rk =:= num) of
                    true -> 'ret-num';
                    false -> nil
                end
            end
    end.

%% Record a taint kind under both the exact and the lowercased spelling of a name, matching how shadow entries are
%% keyed, so a call site spelled either way is covered.
% local
% -spec xao_taints_put_sym(xao_sym_any_map(), any(), any()) -> xao_sym_any_map().
xao_taints_put_sym(Acc, S, K) ->
    case ((not is_atom(S)) orelse (K =:= nil orelse K =:= [])) of
        true -> Acc;
        false -> al_put(al_put(Acc, S, K), al_sym(string:lowercase(al_str(S))), K)
    end.

%% Declared return type of a def form's tail, or nil: `->` is always the first prefix element (xao-prefix-ret-type).
% local
xao_defun_decl_ret_type(F) ->
    Rest = al_cdr(al_cdr(al_cdr(F))),
    case ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (not al_null(al_car(Rest))) andalso
        (string:lowercase(al_str(al_car(Rest))) =:= "->") andalso
        al_pairp(al_cdr(Rest))) of
        true -> al_car(al_cdr(Rest));
        false -> nil
    end.

%% Lowercased names of a type header's type parameters.
% local
% -spec xao_hdr_tparam_names(any()) -> list(string()).
xao_hdr_tparam_names(Hdr) ->
    xao_tparam_names_loop(xao_type_hdr_tparams(Hdr), nil).

%% Lowercases each type parameter name, reading a constrained `(tyvar Trait)` binder as its tyvar.
% local
% -spec xao_tparam_names_loop(list(any()), list(string())) -> list(string()).
xao_tparam_names_loop(Tps, Acc) ->
    case (not (is_list(Tps) andalso Tps =/= [])) of
        true -> Acc;
        false ->
            Tp = case al_pairp(al_car(Tps)) of
                true -> al_car(al_car(Tps));
                false -> al_car(Tps)
            end,
            xao_tparam_names_loop(
                al_cdr(Tps),
                case is_atom(Tp) of
                    true -> al_cons(string:lowercase(al_str(Tp)), Acc);
                    false -> Acc
                end
            )
    end.

%% Result taint of one field read: an exact `int` for a raw all-`i64` struct slot, a fail-closed `num` for a field
%% typed by a declaration type parameter (its instantiation is unknown at the call site), else the declared type's.
% local
% -spec xao_field_read_taint(any(), list(string()), boolean(), any()) -> any().
xao_field_read_taint(Fty, Tps, Raw, Aliases) ->
    case al_truthy(Raw) of
        true -> 'ret-exact-int';
        false -> case (is_atom(Fty) andalso
            (not (Fty =:= nil orelse Fty =:= [])) andalso
            (not al_null(member(string:lowercase(al_str(Fty)), Tps)))) of
            true -> 'ret-num';
            false -> xao_decl_result_taint_kind_al(Fty, Aliases)
        end
    end.

%% Record the `int`/`num` taint of every generated field accessor `<prefix>-<field>` of a struct or ADT variant.
%% The `<prefix>-with-<field>` updater returns the aggregate, not the field, so it is never tainted.
% local
% -spec xao_taints_fields(string(), list(any()), xao_sym_any_map(), any(), list(string()), boolean()) -> xao_sym_any_map().
xao_taints_fields(Pfx, Fields, Acc, Aliases, Tps, Raw) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Acc;
        false ->
            Fld = al_car(Fields),
            case (not ((is_list(Fld) andalso Fld =/= []) andalso is_atom(al_car(Fld)) andalso al_pairp(al_cdr(Fld)))) of
                true -> xao_taints_fields(Pfx, al_cdr(Fields), Acc, Aliases, Tps, Raw);
                false ->
                    xao_taints_fields(
                        Pfx,
                        al_cdr(Fields),
                        xao_taints_put_sym(
                            Acc,
                            al_sym((Pfx ++ "-" ++ al_str(al_car(Fld)))),
                            xao_field_read_taint(al_car(al_cdr(Fld)), Tps, Raw, Aliases)
                        ),
                        Aliases,
                        Tps,
                        Raw
                    )
            end
    end.

%% Record the field taints of every variant of an ADT declaration.
% local
% -spec xao_taints_data_variants(list(any()), xao_sym_any_map(), any(), list(string())) -> xao_sym_any_map().
xao_taints_data_variants(Vs, Acc, Aliases, Tps) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Acc;
        false ->
            V = al_car(Vs),
            case ((is_list(V) andalso V =/= []) andalso
                is_atom(al_car(V)) andalso
                al_truthy(xao_proper_list_p(al_cdr(V)))) of
                true ->
                    xao_taints_data_variants(
                        al_cdr(Vs),
                        xao_taints_fields(al_str(al_car(V)), al_cdr(V), Acc, Aliases, Tps, nil),
                        Aliases,
                        Tps
                    );
                false -> xao_taints_data_variants(al_cdr(Vs), Acc, Aliases, Tps)
            end
    end.

%% True for a struct the compiler stores with raw 64-bit `i64` slots (monomorphic, 1..6 fields, all `i64`).
% local
% -spec xao_raw_i64_struct_fields_p(list(string()), list(any()), any()) -> boolean().
xao_raw_i64_struct_fields_p(Tps, Fields, Aliases) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true ->
            case al_truthy(xao_proper_list_p(Fields)) of
                true ->
                    case al_truthy(xao_list_all_pairs_p(Fields)) of
                        true ->
                            xao_raw_i64_ftys_p(xao_field_types_loop(Fields, nil), Aliases);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when every element is a `(name type)` field spec.
% local
% -spec xao_list_all_pairs_p(list(any())) -> boolean().
xao_list_all_pairs_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (al_pairp(al_car(Xs)) andalso al_pairp(al_cdr(al_car(Xs)))) of
            true -> xao_list_all_pairs_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Declared types of a `(name type)` field-spec list, in order.
% local
% -spec xao_field_types_loop(list(any()), list(any())) -> list(any()).
xao_field_types_loop(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false -> xao_field_types_loop(al_cdr(Fs), al_cons(al_car(al_cdr(al_car(Fs))), Acc))
    end.

%% Record the return taint of one trait member: a Traits v2 `(def m ... -> R ...)` default or declaration, or a
%% bodyless Wave-T9C spec `(m (params) -> R ...)`.
% local
% -spec xao_taints_trait_member(any(), xao_sym_any_map(), any()) -> xao_sym_any_map().
xao_taints_trait_member(M, Acc, Aliases) ->
    case (not ((is_list(M) andalso M =/= []) andalso
        al_truthy(xao_proper_list_p(M)) andalso
        al_pairp(al_cdr(M)))) of
        true -> Acc;
        false -> case al_truthy(xao_defun_head_p(al_car(M))) of
            true -> case (xao_proper_list_len(M) >= 4) of
                true ->
                    xao_taints_put_sym(
                        Acc,
                        xao_fn_hdr_name(al_car(al_cdr(M))),
                        xao_decl_result_taint_kind_al(xao_defun_decl_ret_type(M), Aliases)
                    );
                false -> Acc
            end;
            false -> case al_truthy(xao_non_nil_sym_p(al_car(M))) of
                true -> Rest = al_cdr(al_cdr(M)),
                case ((is_list(Rest) andalso Rest =/= []) andalso
                    is_atom(al_car(Rest)) andalso
                    (not al_null(al_car(Rest))) andalso
                    (string:lowercase(al_str(al_car(Rest))) =:= "->") andalso
                    al_pairp(al_cdr(Rest))) of
                    true -> xao_taints_put_sym(Acc, al_car(M), xao_decl_result_taint_kind_al(al_car(al_cdr(Rest)), Aliases));
                    false -> Acc
                end;
                false -> Acc
            end
        end
    end.

%% Record the return taints of every member of a trait or impl block.
% local
% -spec xao_taints_members(list(any()), xao_sym_any_map(), any()) -> xao_sym_any_map().
xao_taints_members(Ms, Acc, Aliases) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Acc;
        false -> xao_taints_members(al_cdr(Ms), xao_taints_trait_member(al_car(Ms), Acc, Aliases), Aliases)
    end.

%% Add the module-qualified `m/name` spelling of every name a module body declares as tainted.
% local
% -spec xao_taints_prefix_all(list(any()), xao_sym_any_map(), string(), xao_sym_any_map()) -> xao_sym_any_map().
xao_taints_prefix_all(Ks, Sub, Mpfx, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            S = al_car(Ks),
            xao_taints_prefix_all(
                al_cdr(Ks),
                Sub,
                Mpfx,
                xao_taints_put_sym(Acc, al_sym((Mpfx ++ "/" ++ string:lowercase(al_str(S)))), maps:get(S, Sub, nil))
            )
    end.

%% Index every declared `int`/`num` result position a call site can read: def, impl and trait method return types
%% and struct/ADT field accessors, module-qualified names included. The optimizer keeps no type for a call result,
%% so without this index an `int` field or an `int`-returning callee would reach a fixnum-only or trusted custom
%% rewrite as an untyped value; with it, every such operand fails closed exactly like an `int` parameter.
% -spec xao_collect_taint_decls_al(list(any()), xao_sym_any_map(), any()) -> xao_sym_any_map().
xao_collect_taint_decls_al(Forms, Acc, Aliases) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                al_pairp(al_cdr(F)) andalso
                al_truthy(xao_proper_list_p(F)))) of
                true -> xao_collect_taint_decls_al(al_cdr(Forms), Acc, Aliases);
                false ->
                    Hd = al_car(F),
                    case (al_truthy(xao_defun_head_p(Hd)) andalso
                        (xao_proper_list_len(F) >= 4) andalso
                        al_truthy(xao_fn_hdr_valid_p(al_car(al_cdr(F))))) of
                        true -> xao_collect_taint_decls_al(
                            al_cdr(Forms),
                            xao_taints_put_sym(
                                Acc,
                                xao_fn_hdr_name(al_car(al_cdr(F))),
                                xao_decl_result_taint_kind_al(xao_defun_decl_ret_type(F), Aliases)
                            ),
                            Aliases
                        );
                        false -> case ((Hd =:= struct) orelse (Hd =:= defstruct)) of
                            true -> SnSym = xao_type_hdr_name(al_car(al_cdr(F))),
                            case (SnSym =:= nil orelse SnSym =:= []) of
                                true -> xao_collect_taint_decls_al(al_cdr(Forms), Acc, Aliases);
                                false ->
                                    Tpset = xao_tparams_set(xao_type_hdr_tparams(al_car(al_cdr(F))), #{}),
                                    Tps = xao_hdr_tparam_names(al_car(al_cdr(F))),
                                    Fields = xao_extract_struct_fields_with(al_cdr(al_cdr(F)), Tpset),
                                    Raw = xao_raw_i64_struct_fields_p(Tps, Fields, Aliases),
                                    Acc1 = case al_null(xao_struct_ambiguous_extra(al_cdr(al_cdr(F)), Tpset)) of
                                        true -> Acc;
                                        false -> xao_taints_fields(al_str(SnSym), al_cdr(al_cdr(F)), Acc, Aliases, Tps, Raw)
                                    end,
                                    xao_collect_taint_decls_al(
                                        al_cdr(Forms),
                                        xao_taints_fields(al_str(SnSym), Fields, Acc1, Aliases, Tps, Raw),
                                        Aliases
                                    )
                            end;
                            false -> case (Hd =:= newtype) of
                                true -> xao_collect_taint_decls_al(al_cdr(Forms), xao_t21a_taint_newtype(F, Acc, Aliases), Aliases);
                                false -> case (Hd =:= data) of
                                    true -> case al_truthy(xao_proper_list_p(al_cdr(al_cdr(F)))) of
                                        true ->
                                            xao_collect_taint_decls_al(
                                                al_cdr(Forms),
                                                xao_taints_data_variants(al_cdr(al_cdr(F)), Acc, Aliases, xao_hdr_tparam_names(al_car(al_cdr(F)))),
                                                Aliases
                                            );
                                        false -> xao_collect_taint_decls_al(al_cdr(Forms), Acc, Aliases)
                                    end;
                                    false -> case ((Hd =:= module) andalso is_atom(al_car(al_cdr(F)))) of
                                        true -> Mpfx = string:lowercase(al_str(al_car(al_cdr(F)))),
                                        Mal = xao_taint_module_aliases(al_cdr(al_cdr(F)), Aliases),
                                        Sub = xao_collect_taint_decls_al(al_cdr(al_cdr(F)), #{}, Mal),
                                        xao_collect_taint_decls_al(
                                            al_cdr(Forms),
                                            xao_taints_prefix_all(maps:keys(Sub), Sub, Mpfx, Acc),
                                            Aliases
                                        );
                                        false -> case al_truthy(xao_opt_trait_form_p(F)) of
                                            true -> xao_collect_taint_decls_al(
                                                al_cdr(Forms),
                                                xao_taints_members(al_cdr(al_cdr(F)), Acc, Aliases),
                                                Aliases
                                            );
                                            false -> case al_truthy(xao_opt_impl_form_p(F)) of
                                                true -> xao_collect_taint_decls_al(
                                                    al_cdr(Forms),
                                                    xao_taints_members(al_cdr(al_cdr(F)), Acc, Aliases),
                                                    Aliases
                                                );
                                                false -> case al_truthy(xao_opt_param_impl_form_p(F)) of
                                                    true -> xao_collect_taint_decls_al(
                                                        al_cdr(Forms),
                                                        xao_taints_members(al_cdr(al_cdr(al_cdr(F))), Acc, Aliases),
                                                        Aliases
                                                    );
                                                    false -> xao_collect_taint_decls_al(al_cdr(Forms), Acc, Aliases)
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

%% A module body's own `(type ...)` declarations are in scope for its taints, so collect them over the enclosing
%% scope; a malformed declaration set falls back to the enclosing aliases rather than dropping the scope.
% local
% -spec xao_taint_module_aliases(list(any()), any()) -> any().
xao_taint_module_aliases(Body, Aliases) ->
    R = xao_collect_type_aliases_loop(
        Body,
        case (Aliases =:= nil orelse Aliases =:= []) of
            true -> #{};
            false -> Aliases
        end
    ),
    case al_truthy(al_car(R)) of
        true -> al_cdr(R);
        false -> Aliases
    end.

%% Index declared `int`/`num` result positions with no alias scope.
% -spec xao_collect_taint_decls(list(any()), xao_sym_any_map()) -> xao_sym_any_map().
xao_collect_taint_decls(Forms, Acc) ->
    xao_collect_taint_decls_al(Forms, Acc, nil).

%% Index the declared `int`/`num` result positions of a module body under both their plain and module-qualified
%% spellings, so a call inside the module and a qualified call outside it fail closed alike.
% -spec xao_collect_module_taints_al(list(any()), string(), xao_sym_any_map(), any()) -> xao_sym_any_map().
xao_collect_module_taints_al(Body, Mpfx, Acc, Aliases) ->
    Sub = xao_collect_taint_decls_al(Body, #{}, Aliases),
    xao_taints_prefix_all(maps:keys(Sub), Sub, Mpfx, xao_taints_merge(maps:keys(Sub), Sub, Acc)).

%% Index a module body's declared result positions with no alias scope.
% -spec xao_collect_module_taints(list(any()), string(), xao_sym_any_map()) -> xao_sym_any_map().
xao_collect_module_taints(Body, Mpfx, Acc) ->
    xao_collect_module_taints_al(Body, Mpfx, Acc, nil).

%% Merge one taint map into another, keeping every entry of both.
% -spec xao_taints_merge(list(any()), xao_sym_any_map(), xao_sym_any_map()) -> xao_sym_any_map().
xao_taints_merge(Ks, Src, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false -> xao_taints_merge(al_cdr(Ks), Src, al_put(Dst, al_car(Ks), maps:get(al_car(Ks), Src, nil)))
    end.

%% A trait method name is callable wherever the trait is in scope and dispatches to an impl, so it shadows any
%% same-named builtin for the whole file; bodyless member specs contribute their head symbol, Traits v2 `(def m ...)`
%% default methods contribute the declared method name, and a `:super` option with its supertrait list contributes none.
% -spec xao_shadow_trait_members(list(any()), xao_uniq_shadow_set()) -> xao_uniq_shadow_set().
xao_shadow_trait_members(Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Acc;
        false ->
            M = al_car(Ms),
            case al_truthy(xao_trait_super_kw_p(M)) of
                true -> xao_shadow_trait_members(
                    case al_pairp(al_cdr(Ms)) of
                        true -> al_cdr(al_cdr(Ms));
                        false -> nil
                    end,
                    Acc
                );
                false -> case ((is_list(M) andalso M =/= []) andalso
                    al_truthy(xao_defun_head_p(al_car(M))) andalso
                    al_pairp(al_cdr(M))) of
                    true -> Mn = xao_fn_hdr_name(al_car(al_cdr(M))),
                    xao_shadow_trait_members(
                        al_cdr(Ms),
                        case al_truthy(xao_non_nil_sym_p(Mn)) of
                            true -> xao_put_sym_both(Acc, Mn);
                            false -> Acc
                        end
                    );
                    false -> case ((is_list(M) andalso M =/= []) andalso al_truthy(xao_non_nil_sym_p(al_car(M)))) of
                        true -> xao_shadow_trait_members(al_cdr(Ms), xao_put_sym_both(Acc, al_car(M)));
                        false -> xao_shadow_trait_members(al_cdr(Ms), Acc)
                    end
                end
            end
    end.

%% Collect all top-level definitions (defuns, defvars, structs, ADTs, traits, and module-qualified names) that shadow builtins.
% -spec xao_collect_top_shadow(list(any()), xao_uniq_shadow_set()) -> xao_uniq_shadow_set().
xao_collect_top_shadow(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F)))) of
                true -> xao_collect_top_shadow(al_cdr(Forms), Acc);
                false ->
                    Hd = al_car(F),
                    case (al_truthy(xao_defun_head_p(Hd)) andalso al_truthy(xao_fn_hdr_valid_p(al_car(al_cdr(F))))) of
                        true -> xao_collect_top_shadow(al_cdr(Forms), xao_put_sym_both(Acc, xao_fn_hdr_name(al_car(al_cdr(F)))));
                        false -> case (al_truthy(xao_defun_head_p(Hd)) andalso
                            al_pairp(al_car(al_cdr(F))) andalso
                            al_truthy(xao_non_nil_sym_p(al_car(al_car(al_cdr(F)))))) of
                            true -> xao_collect_top_shadow(al_cdr(Forms), xao_put_sym_both(Acc, al_car(al_car(al_cdr(F)))));
                            false -> case (al_truthy(xao_defun_head_p(Hd)) andalso al_truthy(xao_non_nil_sym_p(al_car(al_cdr(F))))) of
                                true -> xao_collect_top_shadow(al_cdr(Forms), xao_put_sym_both(Acc, al_car(al_cdr(F))));
                                false -> case ((Hd =:= defvar) andalso is_atom(al_car(al_cdr(F)))) of
                                    true -> xao_collect_top_shadow(al_cdr(Forms), xao_put_sym_both(Acc, al_car(al_cdr(F))));
                                    false -> case ((Hd =:= defstruct) orelse (Hd =:= struct)) of
                                        true -> SnSym = xao_type_hdr_name(al_car(al_cdr(F))),
                                        case (SnSym =:= nil orelse SnSym =:= []) of
                                            true -> xao_collect_top_shadow(al_cdr(Forms), Acc);
                                            false ->
                                                Sn = al_str(SnSym),
                                                Tpset = xao_tparams_set(xao_type_hdr_tparams(al_car(al_cdr(F))), #{}),
                                                Fields = xao_extract_struct_fields_with(al_cdr(al_cdr(F)), Tpset),
                                                Extra = xao_struct_ambiguous_extra(al_cdr(al_cdr(F)), Tpset),
                                                M1 = xao_put_sym_type(Acc, SnSym),
                                                M2 = xao_put_sym_both(M1, al_sym(("make-" ++ Sn))),
                                                M3 = xao_put_sym_both(M2, al_sym((Sn ++ "-p"))),
                                                M4 = case (Extra =:= nil orelse Extra =:= []) of
                                                    true -> xao_shadow_struct_fields(Sn, Fields, M3);
                                                    false -> xao_shadow_struct_fields_uncertain(Sn, Extra, xao_shadow_struct_fields(Sn, [al_car(Fields)], M3))
                                                end,
                                                xao_collect_top_shadow(al_cdr(Forms), M4)
                                        end;
                                        false -> case (Hd =:= newtype) of
                                            true -> xao_collect_top_shadow(al_cdr(Forms), xao_t21a_shadow_newtype(F, Acc));
                                            false -> case (Hd =:= data) of
                                                true -> TnSym = xao_type_hdr_name(al_car(al_cdr(F))),
                                                case (TnSym =:= nil orelse TnSym =:= []) of
                                                    true -> xao_collect_top_shadow(al_cdr(Forms), Acc);
                                                    false ->
                                                        Tn = al_str(TnSym),
                                                        M1_1 = xao_put_sym_type(Acc, TnSym),
                                                        M2_1 = xao_put_sym_both(M1_1, al_sym((Tn ++ "-p"))),
                                                        M3_1 = case al_truthy(xao_proper_list_p(al_cdr(al_cdr(F)))) of
                                                            true -> xao_shadow_data_variants(al_cdr(al_cdr(F)), M2_1);
                                                            false -> M2_1
                                                        end,
                                                        xao_collect_top_shadow(al_cdr(Forms), M3_1)
                                                end;
                                                false -> case ((Hd =:= module) andalso is_atom(al_car(al_cdr(F)))) of
                                                    true -> Mpfx = string:lowercase(al_str(al_car(al_cdr(F)))),
                                                    Sub = xao_collect_top_shadow(al_cdr(al_cdr(F)), #{}),
                                                    Acc1 = xao_shadow_prefix_all(maps:keys(Sub), Sub, Mpfx, Acc),
                                                    xao_collect_top_shadow(al_cdr(Forms), Acc1);
                                                    false -> case al_truthy(xao_opt_trait_form_p(F)) of
                                                        true -> xao_collect_top_shadow(
                                                            al_cdr(Forms),
                                                            xao_shadow_trait_members(
                                                                al_cdr(al_cdr(F)),
                                                                xao_put_sym_type(xao_t18b_shadow_trait(F, Acc), al_car(al_car(al_cdr(F))))
                                                            )
                                                        );
                                                        false -> case al_truthy(xao_opt_impl_form_p(F)) of
                                                            true -> xao_collect_top_shadow(al_cdr(Forms), xao_collect_top_shadow(al_cdr(al_cdr(F)), Acc));
                                                            false -> case al_truthy(xao_opt_param_impl_form_p(F)) of
                                                                true -> xao_collect_top_shadow(al_cdr(Forms), xao_collect_top_shadow(al_cdr(al_cdr(al_cdr(F))), Acc));
                                                                false -> xao_collect_top_shadow(al_cdr(Forms), Acc)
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

%% Add module-qualified (mod/sym) shadow-only entries for every symbol defined inside a module.
%% Marked `'type` (non-`t`) so unexported/unimported qualified names block builtin rewrites without becoming droppable total values.
% -spec xao_shadow_prefix_all(list(any()), any(), string(), xao_uniq_shadow_set()) -> xao_uniq_shadow_set().
xao_shadow_prefix_all(Ks, Sub, Mpfx, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            S = al_car(Ks),
            Q = al_sym((Mpfx ++ "/" ++ string:lowercase(al_str(S)))),
            xao_shadow_prefix_all(al_cdr(Ks), Sub, Mpfx, al_put(Acc, Q, type))
    end.

%% Insert shadow-only (`'type`) entries from `ks` into `dst` without downgrading existing proven value bindings (`t`).
% -spec xao_shadow_merge_op_only_loop(list(any()), xao_shadow_set()) -> xao_shadow_set().
xao_shadow_merge_op_only_loop(Ks, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false ->
            K = al_car(Ks),
            xao_shadow_merge_op_only_loop(
                al_cdr(Ks),
                case (al_map_get_or(Dst, K, nil) =:= true) of
                    true -> Dst;
                    false -> al_put(Dst, K, type)
                end
            )
    end.

%% Merge operator-shadowing entries from `extra` into `base` without claiming imported/external symbols are droppable values.
% -spec xao_shadow_merge_op_only(xao_shadow_set(), xao_shadow_set()) -> xao_shadow_set().
xao_shadow_merge_op_only(Base, Extra) ->
    xao_shadow_merge_op_only_loop(maps:keys(Extra), Base).

%% Insert entries from `src` into `dst`, setting `t` for value bindings and `'type` for shadow-only entries without downgrading existing `t` bindings.
% -spec xao_shadow_merge_preserve_loop(list(any()), xao_shadow_set(), xao_shadow_set()) -> xao_shadow_set().
xao_shadow_merge_preserve_loop(Ks, Src, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false ->
            K = al_car(Ks),
            V = maps:get(K, Src, nil),
            Ndst = case (V =:= true) of
                true -> al_put(Dst, K, true);
                false -> case (al_map_get_or(Dst, K, nil) =:= true) of
                    true -> Dst;
                    false -> al_put(Dst, K, type)
                end
            end,
            xao_shadow_merge_preserve_loop(al_cdr(Ks), Src, Ndst)
    end.

%% Merge shadow entries from `extra` into `base`, preserving existing `t` value bindings while keeping shadow-only `'type` entries non-`t`.
% -spec xao_shadow_merge_preserve_val(xao_shadow_set(), xao_shadow_set()) -> xao_shadow_set().
xao_shadow_merge_preserve_val(Base, Extra) ->
    xao_shadow_merge_preserve_loop(maps:keys(Extra), Extra, Base).

%% Copy all entries from one map into another over an explicit key list.
% -spec xao_shadow_merge_loop(list(K), #{K => V}, #{K => V}) -> #{K => V}.
xao_shadow_merge_loop(Ks, Src, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false -> xao_shadow_merge_loop(al_cdr(Ks), Src, al_put(Dst, al_car(Ks), maps:get(al_car(Ks), Src, nil)))
    end.

%% Merge two maps without mutating either input (entries in `b` override `a`).
% -spec xao_shadow_merge(#{K => V}, #{K => V}) -> #{K => V}.
xao_shadow_merge(A, B) ->
    xao_shadow_merge_loop(maps:keys(B), B, A).

%% Check whether a rewritten defun can emit a complete Lean 4 soundness theorem with step-replay verification under `piv`/`law-map`/`tctx`.
% local
xao_defun_certifiable_p_ctx(Params, AllowBig, OrigBody, OptBody, BodyCerts, Chg, Ok, Psh, Piv, LawMap, Bmap, Tctx) ->
    case ((Chg =:= nil orelse Chg =:= []) orelse
        (Ok =:= nil orelse Ok =:= []) orelse
        (not al_truthy(xao_list_len_eq(OrigBody, 1))) orelse
        (not al_truthy(xao_list_len_eq(OptBody, 1))) orelse
        (not al_truthy(xao_list_len_eq(BodyCerts, 1)))) of
        true -> nil;
        false ->
            {values, Pok, _Binders, Vmap, _Pmap} = xao_build_param_cert_envs(Params, AllowBig, #{}, nil, #{}, #{}),
            case (Pok =:= nil orelse Pok =:= []) of
                true -> nil;
                false ->
                    EOrig = al_car(OrigBody),
                    EOpt = al_car(OptBody),
                    Pc = al_car(BodyCerts),
                    case (not (EOrig =:= EOpt)) of
                        true ->
                            xao_cert_pcert_ok_p_ctx(EOrig, EOpt, Pc, Vmap, Psh, Piv, LawMap, Bmap, Tctx);
                        false -> nil
                    end
            end
    end.

%% Check whether a rewritten defun can emit a complete Lean 4 soundness theorem
xao_defun_certifiable_p(Params, AllowBig, OrigBody, OptBody, BodyCerts, Chg, Ok, Psh, Bmap) ->
    xao_defun_certifiable_p_ctx(
        Params,
        AllowBig,
        OrigBody,
        OptBody,
        BodyCerts,
        Chg,
        Ok,
        Psh,
        nil,
        nil,
        Bmap,
        nil
    ).

%% Gather explicitly exported symbol names from (export ...) forms inside a module body.
% -spec xao_collect_mod_body_exps(list(any()), xao_shadow_set(), boolean()) -> {boolean(), xao_shadow_set()}.
xao_collect_mod_body_exps(Body, Exps, HasExp) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> al_cons(HasExp, Exps);
        false ->
            F = al_car(Body),
            case ((is_list(F) andalso F =/= []) andalso
                (al_car(F) =:= export) andalso
                al_truthy(xao_proper_list_p(F))) of
                true -> xao_collect_mod_body_exps(al_cdr(Body), xao_append_syms_to_map(al_cdr(F), Exps), true);
                false -> xao_collect_mod_body_exps(al_cdr(Body), Exps, HasExp)
            end
    end.

%% Shared-map variant inserting both a symbol and its lowercased spelling into a shadow/export map.
% -spec xao_put_sym_both_shared(xao_shadow_set(), any()) -> xao_shadow_set().
xao_put_sym_both_shared(Acc, S) ->
    case (not is_atom(S)) of
        true -> Acc;
        false ->
            St = al_str(S),
            Low = string:lowercase(St),
            al_put(al_put(Acc, S, true), al_sym(Low), true)
    end.

%% Insert a list of symbol names (both exact and lowercased) into a shared shadow/export map.
% -spec xao_append_syms_to_map(list(any()), xao_shadow_set()) -> xao_shadow_set().
xao_append_syms_to_map(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case is_atom(al_car(Xs)) of
            true -> xao_append_syms_to_map(al_cdr(Xs), xao_put_sym_both_shared(Acc, al_car(Xs)));
            false -> xao_append_syms_to_map(al_cdr(Xs), Acc)
        end
    end.

%% Re-kind one explicit export/import name against the defining module's own shadow map, returning `t` only for
%% genuine defined value bindings and `'type` (shadow-only) for types or missing names.
xao_export_kind(S, Own) ->
    case ((al_map_get_or(Own, S, nil) =:= true) orelse
        (al_map_get_or(Own, al_sym(string:lowercase(al_str(S))), nil) =:= true)) of
        true -> true;
        false -> type
    end.

%% Carry each key of an explicit (export ...) map over at the kind the module body actually defines it with.
% -spec xao_rekind_exports_loop(list(any()), any(), xao_uniq_shadow_set()) -> xao_uniq_shadow_set().
xao_rekind_exports_loop(Ks, Own, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xao_rekind_exports_loop(al_cdr(Ks), Own, al_put(Acc, K, xao_export_kind(K, Own)))
    end.

%% Project an explicit module export map onto the module body's definition kinds: an exported struct/ADT type name
%% names no runtime value, so importers must not treat it as a bound value.
% -spec xao_rekind_exports(any(), any()) -> xao_shadow_set().
xao_rekind_exports(Exps, Own) ->
    xao_rekind_exports_loop(maps:keys(Exps), Own, #{}).

%% Insert an (import ... :only (...)) name list into a shadow map, marking a symbol as a bound value (`t`) only
%% when the module explicitly exports it as a value; otherwise adding a shadow-only `'type` entry.
% -spec xao_append_only_syms(list(any()), any(), xao_shadow_set()) -> xao_shadow_set().
xao_append_only_syms(Xs, Emap, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case is_atom(al_car(Xs)) of
            true -> S = al_car(Xs),
            Low = al_sym(string:lowercase(al_str(S))),
            IsVal = ((not (Emap =:= nil orelse Emap =:= [])) andalso (xao_export_kind(S, Emap) =:= true)),
            A1 = case al_truthy(IsVal) of
                true -> al_put(Acc, S, true);
                false -> case (al_map_get_or(Acc, S, nil) =:= true) of
                    true -> Acc;
                    false -> al_put(Acc, S, type)
                end
            end,
            A2 = case al_truthy(IsVal) of
                true -> al_put(A1, Low, true);
                false -> case (al_map_get_or(A1, Low, nil) =:= true) of
                    true -> A1;
                    false -> al_put(A1, Low, type)
                end
            end,
            xao_append_only_syms(al_cdr(Xs), Emap, A2);
            false -> xao_append_only_syms(al_cdr(Xs), Emap, Acc)
        end
    end.

%% Collect per-module exported symbol sets while keeping exportless modules shadow-only (`'type`).
% -spec xao_collect_mod_exports_with_imps(list(any()), xao_mod_exports()) -> xao_mod_exports().
xao_collect_mod_exports_with_imps(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                (al_car(F) =:= module) andalso
                (xao_proper_list_len(F) >= 2) andalso
                is_atom(al_car(al_cdr(F)))) of
                true ->
                    Mname = string:lowercase(al_str(al_car(al_cdr(F)))),
                    Er = xao_collect_mod_body_exps(al_cdr(al_cdr(F)), #{}, nil),
                    Emap = case al_truthy(al_car(Er)) of
                        true -> xao_rekind_exports(al_cdr(Er), xao_collect_top_shadow(al_cdr(al_cdr(F)), #{}));
                        false ->
                            xao_shadow_merge_op_only(
                                #{},
                                xao_apply_imports_in_body(al_cdr(al_cdr(F)), Acc, xao_collect_top_shadow(al_cdr(al_cdr(F)), #{}))
                            )
                    end,
                    xao_collect_mod_exports_with_imps(al_cdr(Forms), al_put(Acc, Mname, Emap));
                false -> xao_collect_mod_exports_with_imps(al_cdr(Forms), Acc)
            end
    end.

%% Return true if `forms` contains a top-level `(module <mname> ...)` matching `mname` case-insensitively.
% -spec xao_has_top_module_p(list(any()), string()) -> boolean().
xao_has_top_module_p(Forms, Mname) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Forms)) andalso
            (al_car(al_car(Forms)) =:= module) andalso
            (xao_proper_list_len(al_car(Forms)) >= 2) andalso
            is_atom(al_car(al_cdr(al_car(Forms)))) andalso
            (string:lowercase(al_str(al_car(al_cdr(al_car(Forms))))) =:= Mname)) of
            true -> true;
            false -> xao_has_top_module_p(al_cdr(Forms), Mname)
        end
    end.

%% Merge exported symbol tables from an externally imported module file (wrapped or bare) into `mod-exps`.
% -spec xao_collect_ext_mod_exports(list(any()), string(), xao_mod_exports()) -> xao_mod_exports().
xao_collect_ext_mod_exports(ExtForms, Mname, ModExps) ->
    Me0 = xao_collect_mod_exports(ExtForms, ModExps),
    Me1 = xao_collect_mod_exports_with_imps(ExtForms, Me0),
    case al_truthy(xao_has_top_module_p(ExtForms, Mname)) of
        true -> Me1;
        false ->
            Er = xao_collect_mod_body_exps(ExtForms, #{}, nil),
            Emap = case al_truthy(al_car(Er)) of
                true -> xao_rekind_exports(al_cdr(Er), xao_collect_top_shadow(ExtForms, #{}));
                false ->
                    xao_shadow_merge_op_only(
                        #{},
                        xao_apply_imports_in_body(ExtForms, Me1, xao_collect_top_shadow(ExtForms, #{}))
                    )
            end,
            al_put(Me1, Mname, Emap)
    end.

%% Map each in-file module name to its exported symbol table (keeping exportless modules shadow-only `'type`).
% -spec xao_collect_mod_exports(list(any()), xao_mod_exports()) -> xao_mod_exports().
xao_collect_mod_exports(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                (al_car(F) =:= module) andalso
                (xao_proper_list_len(F) >= 2) andalso
                is_atom(al_car(al_cdr(F)))) of
                true ->
                    Mname = string:lowercase(al_str(al_car(al_cdr(F)))),
                    Er = xao_collect_mod_body_exps(al_cdr(al_cdr(F)), #{}, nil),
                    Own = xao_collect_top_shadow(al_cdr(al_cdr(F)), #{}),
                    Emap = case al_truthy(al_car(Er)) of
                        true -> xao_rekind_exports(al_cdr(Er), Own);
                        false -> xao_shadow_merge_op_only(#{}, Own)
                    end,
                    xao_collect_mod_exports(al_cdr(Forms), al_put(Acc, Mname, Emap));
                false -> xao_collect_mod_exports(al_cdr(Forms), Acc)
            end
    end.

%% Check whether a byte is a valid leading character of a module or alias segment (ASCII letter or underscore).
% -spec xao_mod_seg_start_p(integer()) -> boolean().
xao_mod_seg_start_p(C) ->
    (((C >= 65) andalso (C =< 90)) orelse ((C >= 97) andalso (C =< 122)) orelse (C =:= 95)).

%% Check whether a byte is valid inside a module or alias segment (alphanumeric, underscore, or hyphen).
% -spec xao_mod_seg_char_p(integer()) -> boolean().
xao_mod_seg_char_p(C) ->
    case xao_mod_seg_start_p(C) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (((C >= 48) andalso (C =< 57)) orelse (C =:= 45))
    end.

%% Tail-recursively validate remaining bytes of a single module alias segment.
% -spec xao_valid_mod_seg_loop(string(), integer(), integer()) -> boolean().
xao_valid_mod_seg_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(xao_mod_seg_char_p(al_at(S, I))) of
            true -> xao_valid_mod_seg_loop(S, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% Validate a single module alias segment (1..64 bytes, leading letter/underscore, rest alphanumeric/_/-).
% -spec xao_valid_mod_seg_p(string()) -> boolean().
xao_valid_mod_seg_p(S) ->
    N = al_len(S),
    case (N >= 1) of
        true ->
            case (N =< 64) of
                true ->
                    case al_truthy(xao_mod_seg_start_p(al_at(S, 0))) of
                        true ->
                            xao_valid_mod_seg_loop(S, 1, N);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Tail-recursively validate 1..8 dot-separated module segments with safe identifier characters.
% -spec xao_valid_mod_name_loop(string(), integer(), integer(), integer(), integer()) -> boolean().
xao_valid_mod_name_loop(S, I, N, SegLen, SegCnt) ->
    case (I >= N) of
        true -> ((SegLen > 0) andalso (SegCnt =< 8));
        false ->
            C = al_at(S, I),
            case (C =:= 46) of
                true -> case ((SegLen =:= 0) orelse (SegCnt >= 8)) of
                    true -> nil;
                    false -> xao_valid_mod_name_loop(S, al_wrap((I + 1)), N, 0, al_wrap((SegCnt + 1)))
                end;
                false -> case (SegLen =:= 0) of
                    true -> case al_truthy(xao_mod_seg_start_p(C)) of
                        true -> xao_valid_mod_name_loop(S, al_wrap((I + 1)), N, 1, SegCnt);
                        false -> nil
                    end;
                    false -> case al_truthy(xao_mod_seg_char_p(C)) of
                        true -> xao_valid_mod_name_loop(S, al_wrap((I + 1)), N, al_wrap((SegLen + 1)), SegCnt);
                        false -> nil
                    end
                end
            end
    end.

%% Enforce Alien module name syntax (1..64 bytes, 1..8 dotted identifier segments), blocking path traversal.
% -spec xao_valid_mod_name_p(string()) -> boolean().
xao_valid_mod_name_p(S) ->
    N = al_len(S),
    case (N >= 1) of
        true ->
            case (N =< 64) of true -> xao_valid_mod_name_loop(S, 0, N, 0, 1); false -> nil end;
        false -> nil
    end.

%% Tail-recursively split a validated dotted module name on '.' into relative path segments.
% -spec xao_split_mod_segs_loop(string(), integer(), integer(), integer(), xao_str_list()) -> xao_str_list().
xao_split_mod_segs_loop(S, I, N, Start, Acc) ->
    case (I >= N) of
        true -> lists:reverse(al_cons(al_sub(S, Start, N), Acc));
        false -> case (al_at(S, I) =:= 46) of
            true -> xao_split_mod_segs_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), al_cons(al_sub(S, Start, I), Acc));
            false -> xao_split_mod_segs_loop(S, al_wrap((I + 1)), N, Start, Acc)
        end
    end.

%% Map a validated dotted module name like "sub.evil" to its relative file path "sub/evil.aln".
% -spec xao_mod_name_to_relpath(string()) -> string().
xao_mod_name_to_relpath(Name) ->
    (xao_join(xao_split_mod_segs_loop(Name, 0, al_len(Name), 0, nil), "/") ++ ".aln").

%% Return true if every element of an :only symbol list is a symbol without a '/' separator.
% -spec xao_all_syms_no_slash_p(list(any())) -> boolean().
xao_all_syms_no_slash_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_atom(al_car(Xs)) andalso (not al_truthy(xao_str_has_slash(al_str(al_car(Xs)))))) of
            true -> xao_all_syms_no_slash_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Strictly parse Alien (import mod [:as alias] [:only (...)]) options, returning #(ok-p alias has-only only-list).
% -spec xao_parse_import_opts_strict(list(any()), any(), boolean(), list(any())) -> list().
xao_parse_import_opts_strict(Opts, Alias, HasOnly, OnlyList) ->
    case (Opts =:= nil orelse Opts =:= []) of
        true -> al_vec([true, Alias, HasOnly, OnlyList]);
        false ->
            K = al_car(Opts),
            case (not is_atom(K)) of
                true -> al_vec([nil, nil, nil, nil]);
                false ->
                    Ks = string:lowercase(al_str(K)),
                    case (Ks =:= ":as") of
                        true -> case ((not (Alias =:= nil orelse Alias =:= [])) orelse
                            (not al_pairp(al_cdr(Opts))) orelse
                            (not is_atom(al_car(al_cdr(Opts))))) of
                            true -> al_vec([nil, nil, nil, nil]);
                            false ->
                                Al = string:lowercase(al_str(al_car(al_cdr(Opts)))),
                                case al_truthy(xao_valid_mod_seg_p(Al)) of
                                    true -> xao_parse_import_opts_strict(al_cdr(al_cdr(Opts)), Al, HasOnly, OnlyList);
                                    false -> al_vec([nil, nil, nil, nil])
                                end
                        end;
                        false -> case (Ks =:= ":only") of
                            true -> case (al_truthy(HasOnly) orelse
                                (not al_pairp(al_cdr(Opts))) orelse
                                (not al_truthy(xao_proper_list_p(al_car(al_cdr(Opts))))) orelse
                                (not al_truthy(xao_all_syms_no_slash_p(al_car(al_cdr(Opts)))))) of
                                true -> al_vec([nil, nil, nil, nil]);
                                false -> xao_parse_import_opts_strict(al_cdr(al_cdr(Opts)), Alias, true, al_car(al_cdr(Opts)))
                            end;
                            false -> al_vec([nil, nil, nil, nil])
                        end
                    end
            end
    end.

%% Extend the lexical shadow map with any unqualified names brought into scope by an (import ...) form.
% -spec xao_apply_import_shadow(any(), xao_mod_exports(), xao_shadow_set()) -> xao_shadow_set().
xao_apply_import_shadow(ImpForm, ModExps, Shadow) ->
    case (not ((is_list(ImpForm) andalso ImpForm =/= []) andalso
        (al_car(ImpForm) =:= import) andalso
        al_pairp(al_cdr(ImpForm)) andalso
        is_atom(al_car(al_cdr(ImpForm))))) of
        true -> Shadow;
        false ->
            Mname = string:lowercase(al_str(al_car(al_cdr(ImpForm)))),
            Opts = case al_truthy(xao_proper_list_p(al_cdr(al_cdr(ImpForm)))) of
                true -> xao_parse_import_opts_strict(al_cdr(al_cdr(ImpForm)), nil, nil, nil);
                false -> al_vec([nil, nil, nil, nil])
            end,
            OptsOk = al_at(Opts, 0),
            Alias = al_at(Opts, 1),
            HasOnly = al_at(Opts, 2),
            OnlyList = al_at(Opts, 3),
            case (OptsOk =:= nil orelse OptsOk =:= []) of
                true -> Shadow;
                false -> case (not (Alias =:= nil orelse Alias =:= [])) of
                    true -> Shadow;
                    false -> case al_truthy(HasOnly) of
                        true -> xao_append_only_syms(OnlyList, maps:get(Mname, ModExps, nil), Shadow);
                        false -> Emap = maps:get(Mname, ModExps, nil),
                        case (Emap =:= nil orelse Emap =:= []) of
                            true -> Shadow;
                            false -> xao_shadow_merge_preserve_val(Shadow, Emap)
                        end
                    end
                end
            end
    end.

%% Apply all (import ...) forms inside a module body to build its effective shadow map.
% -spec xao_apply_imports_in_body(list(any()), xao_mod_exports(), xao_shadow_set()) -> xao_shadow_set().
xao_apply_imports_in_body(Body, ModExps, Shadow) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> Shadow;
        false ->
            F = al_car(Body),
            case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= import)) of
                true -> xao_apply_imports_in_body(al_cdr(Body), ModExps, xao_apply_import_shadow(F, ModExps, Shadow));
                false -> xao_apply_imports_in_body(al_cdr(Body), ModExps, Shadow)
            end
    end.

%% True when some used step names a law that is not a built-in (user-supplied, unchecked).
%% Verified counts carry custom-law defuns as 1000000 each; decoded in xao-optimize-program-cert-ex.
% -spec xao_any_custom_name_p(xao_str_list(), xao_sym_set()) -> boolean().
xao_any_custom_name_p(Names, Bmap) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false -> case (not maps:is_key(al_sym(al_car(Names)), Bmap)) of
            true -> true;
            false -> xao_any_custom_name_p(al_cdr(Names), Bmap)
        end
    end.

%% Return true if any proof certificate in a function's body used a non-built-in custom law.
% -spec xao_certs_use_custom_p(list(any()), xao_sym_set()) -> boolean().
xao_certs_use_custom_p(Certs, Bmap) ->
    {values, Lnames, _Snames} = xao_pcert_list_collect_rules(Certs, nil, nil),
    xao_any_custom_name_p(Lnames, Bmap).

%% Filter a shadow map to ONLY symbols that Lean cert validation/proof emission can ever consult
%% (the 34 ops in xao-cert-op-info plus list/let/let*/t/__xa_nil_sym and any builtin/law ops).
%% Avoids copying O(N_defuns) top-shadow entries inside every cert record across pmap-vec workers!
% -spec xao_cert_shadow_keys() -> list(any()).
xao_cert_shadow_keys() ->
    [
        '+',
        '-',
        '*',
        'fx+',
        'fx-',
        'fx*',
        fxand,
        fxor,
        fxxor,
        fxshl,
        fxshr,
        'fx<',
        'fx>',
        'fx<=',
        'fx>=',
        'fx=',
        '<',
        '>',
        '<=',
        '>=',
        '=',
        equal,
        'not',
        null,
        pairp,
        numberp,
        car,
        cdr,
        reverse,
        cons,
        append,
        'and',
        'or',
        'if',
        list,
        'let',
        'let*',
        true,
        '__xa_nil_sym',
        '/',
        mod,
        eq,
        stringp,
        symbolp,
        vecp,
        mapp,
        pidp,
        f64p,
        'f32-vecp',
        'f64-vecp',
        'i32-vecp',
        'u8-vecp',
        len,
        length,
        'string-length',
        'vec-len',
        'map-len',
        'char-code',
        vec,
        quote,
        lambda,
        progn
    ].

%% Retain only keys from `ks` that appear in shadow map `sh` when building a minimal certificate shadow map,
%% carrying each key's kind (`t` value binding vs `'type`) across unchanged.
% -spec xao_narrow_cert_shadow_loop(list(any()), xao_shadow_set(), xao_uniq_shadow_set()) -> xao_uniq_shadow_set().
xao_narrow_cert_shadow_loop(Ks, Sh, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            case maps:is_key(K, Sh) of
                true -> xao_narrow_cert_shadow_loop(al_cdr(Ks), Sh, al_put(Acc, K, al_map_get_or(Sh, K, true)));
                false -> xao_narrow_cert_shadow_loop(al_cdr(Ks), Sh, Acc)
            end
    end.

%% Project a scope's shadow map onto the fixed set of certificate-relevant operator names so Lean proof certificates stay compact.
% -spec xao_narrow_cert_shadow(any()) -> xao_shadow_set().
xao_narrow_cert_shadow(Sh) ->
    case ((Sh =:= nil orelse Sh =:= []) orelse (al_len(Sh) =:= 0)) of
        true -> #{};
        false -> xao_narrow_cert_shadow_loop(xao_cert_shadow_keys(), Sh, #{})
    end.

%% Check whether an already-split return base type names a user-defined struct, ADT, or type parameter.
% local
% -spec xao_user_struct_base_with_p(any(), any()) -> boolean().
xao_user_struct_base_with_p(Base, _Tpset) ->
    case ((Base =:= nil orelse Base =:= []) orelse al_truthy(xao_fl_form_p(Base))) of
        true -> nil;
        false -> case al_truthy(xao_sym_bang_p(Base)) of
            true -> nil;
            false -> case is_atom(Base) of
                true -> (not al_truthy(xao_builtin_type_name_p(string:lowercase(al_str(Base)))));
                false -> case ((is_list(Base) andalso Base =/= []) andalso is_atom(al_car(Base))) of
                    true -> Hs = string:lowercase(al_str(al_car(Base))),
                    ((Hs =:= "struct") orelse (not al_truthy(xao_builtin_type_ctor_p(Hs))));
                    false -> nil
                end
            end
        end
    end.

%% Check whether an already-split return base type names a user-defined struct, ADT, or type parameter.
% -spec xao_user_struct_base_p(any()) -> boolean().
xao_user_struct_base_p(Base) ->
    xao_user_struct_base_with_p(Base, nil).

%% Pure per-defun optimizer with `(type ...)` alias map `aliases`, returning (values opt-form dcnt rcnt vcnt crecs-list).
xao_opt_one_defun_form_a(F, Laws, MaxIters, NodeCap, ImpureFns, TopShadow, RequireLeanCert, Bmap, Aliases) ->
    Kw = al_nth(0, F),
    Fhdr = al_nth(1, F),
    Fname = xao_fn_hdr_name(Fhdr),
    Tpset = xao_tparams_set(xao_fn_hdr_tparams(Fhdr), #{}),
    Epset = xao_eparams_set(xao_fn_hdr_eparams(Fhdr), #{}),
    Tctx = xao_make_tctx_full_ctors(Epset, xao_env_al(Aliases), Tpset, xao_env_ctors(Aliases)),
    Params = al_nth(2, F),
    Rest = al_cdr(al_cdr(al_cdr(F))),
    {values, Pok, _Fps, _Rp} = xao_parse_params_with(Params, true, true, Tpset, Tctx),
    case (Pok =:= nil orelse Pok =:= []) of
        true -> {values, F, 1, 0, 0, nil};
        false ->
            {values, Prefix, Body} = xao_split_def_parts_with(Rest, Epset),
            Rawret = xao_prefix_ret_type(Prefix),
            Rbase = case (Rawret =:= nil orelse Rawret =:= []) of
                true -> nil;
                false -> al_car(xao_split_ret_refinement_with_ctx(Rawret, Tpset, Tctx, TopShadow))
            end,
            Rok = case ((Rawret =:= nil orelse Rawret =:= []) orelse
                ((not al_truthy(xao_inline_refine_type_p(Rawret, Tpset, Tctx))) andalso
                    al_truthy(xao_type_expr_p_with_eff(Rbase, Tpset, Tctx, true)))) of
                true ->
                    (not al_truthy(xao_def_length_clash_p(Params, Rawret, Tpset, xao_env_al(Aliases))));
                false -> nil
            end,
            case (Rok =:= nil orelse Rok =:= []) of
                true -> {values, F, 1, 0, 0, nil};
                false ->
                    AllowBig = xao_user_struct_base_with_p(Rbase, Tpset),
                    {values, Psh, Piv0} = xao_split_param_info_al(
                        Params,
                        TopShadow,
                        xao_env_taints(Aliases),
                        AllowBig,
                        xao_aliases_without_tpset(xao_env_al(Aliases), Tpset)
                    ),
                    SetqVars = xao_collect_setq_vars_list(Body, nil),
                    HasSetq = (not (SetqVars =:= nil orelse SetqVars =:= [])),
                    Piv = case al_truthy(HasSetq) of
                        true -> xao_intvars_del_mut_syms(SetqVars, Piv0);
                        false -> Piv0
                    end,
                    Lg = case ((not al_truthy(HasSetq)) andalso al_truthy(xao_t15_litget_on_p(RequireLeanCert, Bmap))) of
                        true -> xao_t15_litget_body(Body, Psh, Piv, ImpureFns);
                        false -> al_cons(Body, 0)
                    end,
                    LgChg = case (al_cdr(Lg) > 0) of
                        true ->
                            xao_litget_verify_list(Body, al_car(Lg), Psh, Piv, ImpureFns);
                        false -> nil
                    end,
                    Body1 = case al_truthy(LgChg) of
                        true -> al_car(Lg);
                        false -> Body
                    end,
                    {values, Obody00, Ok, Chg00, BodyCerts0} = begin
                        RootK = xao_def_root_class(Fhdr, Prefix, Body1),
                        case (RootK =:= nil orelse RootK =:= []) of
                            true ->
                                xao_opt_expr_list(
                                    Body1,
                                    Laws,
                                    MaxIters,
                                    NodeCap,
                                    ImpureFns,
                                    Psh,
                                    Piv,
                                    HasSetq,
                                    Tctx,
                                    nil,
                                    nil,
                                    true,
                                    nil
                                );
                            false -> xao_opt_root_body(al_car(Body1), Laws, MaxIters, NodeCap, ImpureFns, Psh, Piv, HasSetq, Tctx, RootK)
                        end
                    end,
                    Chg0 = case Chg00 of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> LgChg end,
                    Obody0 = case al_truthy(Chg00) of
                        true -> Obody00;
                        false -> Body1
                    end,
                    Obody = case al_truthy(Chg0) of
                        true -> xao_def_body_keep_header(Prefix, Body, Obody0);
                        false -> Obody0
                    end,
                    Chg = case al_truthy(Chg0) of
                        true ->
                            ((Obody =:= Obody0) orelse (not (Obody =:= Body)));
                        false -> nil
                    end,
                    BodyCerts = case (Obody =:= Obody0) of
                        true -> BodyCerts0;
                        false -> case (Obody =:= Body) of
                            true -> nil;
                            false -> al_cons(nil, al_cdr(BodyCerts0))
                        end
                    end,
                    CertPsh = case (al_truthy(RequireLeanCert) andalso al_truthy(Chg)) of
                        true -> xao_narrow_cert_shadow(Psh);
                        false -> nil
                    end,
                    LawMap = case (al_truthy(RequireLeanCert) andalso al_truthy(Chg)) of
                        true -> al_at(xao_ensure_law_index(Laws), 4);
                        false -> nil
                    end,
                    RevertP = case al_truthy(RequireLeanCert) of
                        true ->
                            case al_truthy(Chg) of
                                true ->
                                    (not al_truthy(xao_defun_certifiable_p_ctx(
    Params,
    AllowBig,
    Body,
    Obody,
    BodyCerts,
    Chg,
    Ok,
    CertPsh,
    Piv,
    LawMap,
    Bmap,
    Tctx
)));
                                false -> nil
                            end;
                        false -> nil
                    end,
                    UseObody = case al_truthy(RevertP) of
                        true -> Body;
                        false -> Obody
                    end,
                    UseCerts = case al_truthy(RevertP) of
                        true -> nil;
                        false -> BodyCerts
                    end,
                    UseChg = case al_truthy(RevertP) of
                        true -> nil;
                        false -> Chg
                    end,
                    UseOk = case al_truthy(RevertP) of
                        true -> true;
                        false -> Ok
                    end,
                    Nf = case (al_truthy(RevertP) orelse (Chg =:= nil orelse Chg =:= [])) of
                        true -> F;
                        false -> [Kw | [Fhdr | al_cons(Params, xao_append_fast(Prefix, UseObody))]]
                    end,
                    Nrcnt = case al_truthy(UseChg) of
                        true -> 1;
                        false -> 0
                    end,
                    CustomP = case al_truthy(UseChg) of
                        true ->
                            case al_truthy(UseOk) of true -> xao_certs_use_custom_p(BodyCerts, Bmap); false -> nil end;
                        false -> nil
                    end,
                    Nvcnt = case (not (al_truthy(UseChg) andalso al_truthy(UseOk))) of
                        true -> 0;
                        false -> case al_truthy(CustomP) of
                            true -> 1000000;
                            false -> 1
                        end
                    end,
                    Crecs = case (al_truthy(RequireLeanCert) andalso al_truthy(UseChg) andalso al_truthy(UseOk)) of
                        true -> [al_vec([Fname, Params, AllowBig, Body, UseObody, UseCerts, UseChg, UseOk, CertPsh, Piv, Tctx])];
                        false -> nil
                    end,
                    {values, Nf, 1, Nrcnt, Nvcnt, Crecs}
            end
    end.

%% Pure per-defun optimizer without pre-collected aliases.
xao_opt_one_defun_form(F, Laws, MaxIters, NodeCap, ImpureFns, TopShadow, RequireLeanCert, Bmap) ->
    xao_opt_one_defun_form_a(
        F,
        Laws,
        MaxIters,
        NodeCap,
        ImpureFns,
        TopShadow,
        RequireLeanCert,
        Bmap,
        nil
    ).

%% Optimize the `def` members of an `(impl (Trait Type) ...)` block with the per-defun optimizer, keeping every
%% non-def member verbatim, and accumulate defun/rewrite/verified counts and Lean certificate records in source order.
xao_opt_impl_members_loop(Ms, Laws, MaxIters, NodeCap, ImpureFns, TopShadow, RequireLeanCert, Bmap, Aliases, Acc, Crecs, Dcnt, Rcnt, Vcnt) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> {values, lists:reverse(Acc), al_vec([Dcnt, Rcnt, Vcnt]), lists:reverse(Crecs)};
        false ->
            M = al_car(Ms),
            case al_truthy(xao_opt_defun_form_p(M)) of
                true ->
                    {values, Nm, Dd, Dr, Dv, Mcrecs} = xao_opt_one_defun_form_a(
                        M,
                        Laws,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        TopShadow,
                        RequireLeanCert,
                        Bmap,
                        Aliases
                    ),
                    xao_opt_impl_members_loop(
                        al_cdr(Ms),
                        Laws,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        TopShadow,
                        RequireLeanCert,
                        Bmap,
                        Aliases,
                        al_cons(Nm, Acc),
                        case (Mcrecs =:= nil orelse Mcrecs =:= []) of
                            true -> Crecs;
                            false -> xao_rev_append(Mcrecs, Crecs)
                        end,
                        al_wrap((Dcnt + Dd)),
                        al_wrap((Rcnt + Dr)),
                        al_wrap((Vcnt + Dv))
                    );
                false ->
                    xao_opt_impl_members_loop(
                        al_cdr(Ms),
                        Laws,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        TopShadow,
                        RequireLeanCert,
                        Bmap,
                        Aliases,
                        al_cons(M, Acc),
                        Crecs,
                        Dcnt,
                        Rcnt,
                        Vcnt
                    )
            end
    end.

%% Pure per-form optimizer with alias map `aliases`, returning (values opt-form dcnt rcnt vcnt crecs-list).
xao_opt_one_top_form_a(F, Laws, MaxIters, NodeCap, ImpureFns, TopShadow, ModExps, RequireLeanCert, Bmap, AllowPar, Aliases) ->
    case al_truthy(xao_opt_module_form_p(F)) of
        true -> Mar = xao_collect_and_validate_aliases_with(al_cdr(al_cdr(F)), xao_env_al(Aliases), xao_env_mt(Aliases)),
        case al_null(al_at(Mar, 0)) of
            true -> {values, F, xao_count_defuns(al_cdr(al_cdr(F)), 0), 0, 0, nil};
            false ->
                ModShadow = xao_shadow_merge(TopShadow, xao_collect_top_shadow(al_cdr(al_cdr(F)), #{})),
                {values, Mobody, Mcnts, Mcrecs} = xao_opt_program_loop_ex_a(
                    al_cdr(al_cdr(F)),
                    Laws,
                    MaxIters,
                    NodeCap,
                    ImpureFns,
                    ModShadow,
                    ModExps,
                    RequireLeanCert,
                    Bmap,
                    AllowPar,
                    xao_pack_tdecls(
                        al_at(Mar, 1),
                        al_at(Mar, 2),
                        xao_collect_module_taints_al(
                            al_cdr(al_cdr(F)),
                            string:lowercase(al_str(al_car(al_cdr(F)))),
                            xao_env_taints(Aliases),
                            al_at(Mar, 1)
                        )
                    )
                ),
                {values, [module | al_cons(al_car(al_cdr(F)), Mobody)], al_at(Mcnts, 0), al_at(Mcnts, 1), al_at(Mcnts, 2), Mcrecs}
        end;
        false -> case al_truthy(xao_t18b_preserve_impl_p(F, TopShadow)) of
            true -> {values, F, xao_count_defuns(xao_impl_member_forms(F), 0), 0, 0, nil};
            false -> case al_truthy(xao_opt_impl_form_p(F)) of
                true -> ImplShadow = xao_shadow_merge(TopShadow, xao_collect_top_shadow(al_cdr(al_cdr(F)), #{})),
                {values, Ibody, Icnts, Icrecs} = xao_opt_impl_members_loop(
                    al_cdr(al_cdr(F)),
                    Laws,
                    MaxIters,
                    NodeCap,
                    ImpureFns,
                    ImplShadow,
                    RequireLeanCert,
                    Bmap,
                    Aliases,
                    nil,
                    nil,
                    0,
                    0,
                    0
                ),
                {values, [impl | al_cons(al_car(al_cdr(F)), Ibody)], al_at(Icnts, 0), al_at(Icnts, 1), al_at(Icnts, 2), Icrecs};
                false -> case al_truthy(xao_opt_param_impl_form_p(F)) of
                    true -> Pms = al_cdr(al_cdr(al_cdr(F))),
                    PimplShadow = xao_shadow_merge(TopShadow, xao_collect_top_shadow(Pms, #{})),
                    {values, Pbody, Pcnts, Pcrecs} = xao_opt_impl_members_loop(
                        Pms,
                        Laws,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        PimplShadow,
                        RequireLeanCert,
                        Bmap,
                        Aliases,
                        nil,
                        nil,
                        0,
                        0,
                        0
                    ),
                    {values, [impl | [al_car(al_cdr(F)) | al_cons(al_nth(2, F), Pbody)]], al_at(Pcnts, 0), al_at(Pcnts, 1), al_at(Pcnts, 2), Pcrecs};
                    false -> case al_truthy(xao_opt_defun_form_p(F)) of
                        true -> xao_opt_one_defun_form_a(
                            F,
                            Laws,
                            MaxIters,
                            NodeCap,
                            ImpureFns,
                            TopShadow,
                            RequireLeanCert,
                            Bmap,
                            Aliases
                        );
                        false -> {values, F, 0, 0, 0, nil}
                    end
                end
            end
        end
    end.

%% Pure per-form optimizer returning (values opt-form dcnt rcnt vcnt crecs-list)
xao_opt_one_top_form(F, Laws, MaxIters, NodeCap, ImpureFns, TopShadow, ModExps, RequireLeanCert, Bmap, AllowPar) ->
    xao_opt_one_top_form_a(
        F,
        Laws,
        MaxIters,
        NodeCap,
        ImpureFns,
        TopShadow,
        ModExps,
        RequireLeanCert,
        Bmap,
        AllowPar,
        nil
    ).

%% Packed single-form task wrapper returning (vec opt-form dcnt rcnt vcnt crecs-list)
xao_opt_one_form_task(F, Laws, MaxIters, NodeCap, ImpureFns, TopShadow, RequireLeanCert, Bmap) ->
    {values, Nf, Dd, Dr, Dv, Fcrecs} = xao_opt_one_top_form_a(
        F,
        Laws,
        MaxIters,
        NodeCap,
        ImpureFns,
        TopShadow,
        #{},
        RequireLeanCert,
        Bmap,
        nil,
        nil
    ),
    al_vec([Nf, Dd, Dr, Dv, Fcrecs]).

%% Sequential program loop with alias map `aliases`, returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs).
xao_opt_program_seq_loop_m_a(Forms, Laws, MaxIters, NodeCap, ImpureFns, TopShadow, ModExps, RequireLeanCert, Bmap, AllowPar, Aliases, Acc, Crecs, Dcnt, Rcnt, Vcnt) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> {values, lists:reverse(Acc), al_vec([Dcnt, Rcnt, Vcnt]), lists:reverse(Crecs)};
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= import)) of
                true ->
                    Nshadow = xao_apply_import_shadow(F, ModExps, TopShadow),
                    xao_opt_program_seq_loop_m_a(
                        al_cdr(Forms),
                        Laws,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        Nshadow,
                        ModExps,
                        RequireLeanCert,
                        Bmap,
                        AllowPar,
                        Aliases,
                        al_cons(F, Acc),
                        Crecs,
                        Dcnt,
                        Rcnt,
                        Vcnt
                    );
                false ->
                    {values, Nf, Dd, Dr, Dv, Fcrecs} = xao_opt_one_top_form_a(
                        F,
                        Laws,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        TopShadow,
                        ModExps,
                        RequireLeanCert,
                        Bmap,
                        AllowPar,
                        Aliases
                    ),
                    xao_opt_program_seq_loop_m_a(
                        al_cdr(Forms),
                        Laws,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        TopShadow,
                        ModExps,
                        RequireLeanCert,
                        Bmap,
                        AllowPar,
                        Aliases,
                        al_cons(Nf, Acc),
                        case (Fcrecs =:= nil orelse Fcrecs =:= []) of
                            true -> Crecs;
                            false -> xao_rev_append(Fcrecs, Crecs)
                        end,
                        al_wrap((Dcnt + Dd)),
                        al_wrap((Rcnt + Dr)),
                        al_wrap((Vcnt + Dv))
                    )
            end
    end.

%% Sequential program loop returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs)
xao_opt_program_seq_loop_m(Forms, Laws, MaxIters, NodeCap, ImpureFns, TopShadow, ModExps, RequireLeanCert, Bmap, AllowPar, Acc, Crecs, Dcnt, Rcnt, Vcnt) ->
    xao_opt_program_seq_loop_m_a(
        Forms,
        Laws,
        MaxIters,
        NodeCap,
        ImpureFns,
        TopShadow,
        ModExps,
        RequireLeanCert,
        Bmap,
        AllowPar,
        nil,
        Acc,
        Crecs,
        Dcnt,
        Rcnt,
        Vcnt
    ).

%% Sequential whole-program optimization driver collecting in-file module exports and type declarations first.
xao_opt_program_seq_loop(Forms, Laws, MaxIters, NodeCap, ImpureFns, TopShadow, RequireLeanCert, Bmap, AllowPar, Acc, Crecs, Dcnt, Rcnt, Vcnt) ->
    Ar = xao_collect_and_validate_aliases_with(Forms, #{}, #{}),
    case al_null(al_at(Ar, 0)) of
        true -> {values, Forms, al_vec([xao_count_defuns(Forms, 0), 0, 0]), nil};
        false ->
            xao_opt_program_seq_loop_m_a(
                Forms,
                xao_ensure_law_index(Laws),
                MaxIters,
                NodeCap,
                ImpureFns,
                TopShadow,
                xao_collect_mod_exports(Forms, #{}),
                RequireLeanCert,
                Bmap,
                AllowPar,
                xao_pack_tdecls(al_at(Ar, 1), al_at(Ar, 2), xao_collect_taint_decls_al(Forms, #{}, al_at(Ar, 1))),
                Acc,
                Crecs,
                Dcnt,
                Rcnt,
                Vcnt
            )
    end.

%% Pre-tag each top-level form with its effective shadow map across sequential (import ...) forms
xao_pair_forms_with_shadow(Forms, Shadow, ModExps, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= import)) of
                true ->
                    Nshadow = xao_apply_import_shadow(F, ModExps, Shadow),
                    xao_pair_forms_with_shadow(al_cdr(Forms), Nshadow, ModExps, al_cons(al_cons(Shadow, F), Acc));
                false -> xao_pair_forms_with_shadow(al_cdr(Forms), Shadow, ModExps, al_cons(al_cons(Shadow, F), Acc))
            end
    end.

%% Optimize a chunk of shadow-tagged top-level forms sequentially under `aliases` and accumulate counts and proof records.
xao_opt_pforms_seq_loop_a(Pforms, Laws, MaxIters, NodeCap, ImpureFns, ModExps, RequireLeanCert, Bmap, Aliases, Acc, Crecs, Dcnt, Rcnt, Vcnt) ->
    case (Pforms =:= nil orelse Pforms =:= []) of
        true -> {values, lists:reverse(Acc), al_vec([Dcnt, Rcnt, Vcnt]), lists:reverse(Crecs)};
        false ->
            Pf = al_car(Pforms),
            Fshadow = al_car(Pf),
            F = al_cdr(Pf),
            {values, Nf, Dd, Dr, Dv, Fcrecs} = xao_opt_one_top_form_a(
                F,
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                Fshadow,
                ModExps,
                RequireLeanCert,
                Bmap,
                nil,
                Aliases
            ),
            xao_opt_pforms_seq_loop_a(
                al_cdr(Pforms),
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                ModExps,
                RequireLeanCert,
                Bmap,
                Aliases,
                al_cons(Nf, Acc),
                case (Fcrecs =:= nil orelse Fcrecs =:= []) of
                    true -> Crecs;
                    false -> xao_rev_append(Fcrecs, Crecs)
                end,
                al_wrap((Dcnt + Dd)),
                al_wrap((Rcnt + Dr)),
                al_wrap((Vcnt + Dv))
            )
    end.

%% Worker entrypoint optimizing one AST-weighted chunk of top-level forms under `aliases` for pmap-vec parallel execution.
xao_opt_program_chunk_a(Pforms, Laws, MaxIters, NodeCap, ImpureFns, ModExps, RequireLeanCert, Bmap, Aliases) ->
    {values, Oforms, Cnts, Crecs} = xao_opt_pforms_seq_loop_a(
        Pforms,
        Laws,
        MaxIters,
        NodeCap,
        ImpureFns,
        ModExps,
        RequireLeanCert,
        Bmap,
        Aliases,
        nil,
        nil,
        0,
        0,
        0
    ),
    al_vec([Oforms, Cnts, Crecs]).

%% Worker entrypoint optimizing one AST-weighted chunk of top-level forms without pre-collected aliases.
xao_opt_program_chunk(Pforms, Laws, MaxIters, NodeCap, ImpureFns, ModExps, RequireLeanCert, Bmap) ->
    xao_opt_program_chunk_a(
        Pforms,
        Laws,
        MaxIters,
        NodeCap,
        ImpureFns,
        ModExps,
        RequireLeanCert,
        Bmap,
        nil
    ).

%% AST-weighted 4-chunk deterministic splitter for balanced 4-core pmap-vec dispatch
%% Estimate optimization work weight for a top-level form using its AST size (defuns, modules and impls weighted, others 1).
% -spec xao_form_opt_weight(any()) -> integer().
xao_form_opt_weight(F) ->
    case ((is_list(F) andalso F =/= []) andalso
        (al_truthy(xao_defun_head_p(al_car(F))) orelse
            (al_car(F) =:= module) orelse
            (al_car(F) =:= impl))) of
        true -> al_wrap((xao_ast_size(F) + 1));
        false -> 1
    end.

%% Annotate each item with its integer optimization weight using a checked weight function and sum the total weight.
% -spec xao_weigh_items_loop(list(A), fun((A) -> integer()), integer(), list({integer(), A})) -> {integer(), list({integer(), A})}.
xao_weigh_items_loop(Items, WeightFn, Tot, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, Tot, lists:reverse(Acc)};
        false ->
            It = al_car(Items),
            W = WeightFn(It),
            xao_weigh_items_loop(al_cdr(Items), WeightFn, al_wrap((Tot + W)), al_cons(al_cons(W, It), Acc))
    end.

%% Strip weight prefixes from a list of weighted items.
% -spec xao_unwrap_wforms_loop(list({A, B}), list(B)) -> list(B).
xao_unwrap_wforms_loop(Wforms, Acc) ->
    case (Wforms =:= nil orelse Wforms =:= []) of
        true -> lists:reverse(Acc);
        false -> xao_unwrap_wforms_loop(al_cdr(Wforms), al_cons(al_cdr(al_car(Wforms)), Acc))
    end.

%% Greedily slice a prefix of weighted items closest to a target weight budget.
% -spec xao_take_weight_chunk(list({integer(), A}), integer(), integer(), list(A)) -> {list(A), list({integer(), A}), integer()}.
xao_take_weight_chunk(Wforms, Target, CurW, Acc) ->
    case (Wforms =:= nil orelse Wforms =:= []) of
        true -> {values, lists:reverse(Acc), nil, CurW};
        false ->
            Item = al_car(Wforms),
            W = al_car(Item),
            F = al_cdr(Item),
            Nw = al_wrap((CurW + W)),
            case ((not (Acc =:= nil orelse Acc =:= [])) andalso
                (Nw > Target) andalso
                (al_wrap((Nw - Target)) > al_wrap((Target - CurW)))) of
                true -> {values, lists:reverse(Acc), Wforms, CurW};
                false -> xao_take_weight_chunk(al_cdr(Wforms), Target, Nw, al_cons(F, Acc))
            end
    end.

%% Partition items into 4 weight-balanced deterministic chunks using a checked weight function.
% -spec xao_split_4_chunks_by(list(A), fun((A) -> integer())) -> list(list(A)).
xao_split_4_chunks_by(Items, WeightFn) ->
    {values, Tot, Wforms0} = xao_weigh_items_loop(Items, WeightFn, 0, nil),
    T0 = al_div(Tot, 4),
    {values, Ch0, Rem1, W0} = xao_take_weight_chunk(Wforms0, T0, 0, nil),
    Remw1 = al_wrap((Tot - W0)),
    T1 = al_div(Remw1, 3),
    {values, Ch1, Rem2, W1} = xao_take_weight_chunk(Rem1, T1, 0, nil),
    Remw2 = al_wrap((Remw1 - W1)),
    T2 = al_div(Remw2, 2),
    {values, Ch2, Rem3, _W2} = xao_take_weight_chunk(Rem2, T2, 0, nil),
    Ch3 = xao_unwrap_wforms_loop(Rem3, nil),
    al_vec([Ch0, Ch1, Ch2, Ch3]).

%% Partition shadow-tagged top-level forms into 4 AST-balanced deterministic chunks for 4-core pmap-vec optimization.
% -spec xao_split_4_chunks(list({xao_shadow_set(), any()})) -> list().
xao_split_4_chunks(Pforms) ->
    Result_1 = xao_split_4_chunks_by(Pforms, fun(Pf) -> xao_form_opt_weight(al_cdr(Pf)) end),
    al_assert(al_truthy([pair('xao-shadow-set', any)]), "ensures"),
    Result_1.

%% Run a checked worker function across a vector of work chunks in parallel via pmap-vec.
% -spec xao_pmap_chunks(fun((A) -> B), list(A)) -> list(B).
xao_pmap_chunks(Worker, Chunks) ->
    pmap_vec(Worker, Chunks).

%% Reassemble optimized forms, rewrite/verification counts, and Lean cert records from 4 parallel chunks in exact order.
% -spec xao_merge_chunk_results(list(list())) -> {list(any()), list(), list(list())}.
xao_merge_chunk_results(Res) ->
    R0 = al_at(Res, 0),
    R1 = al_at(Res, 1),
    R2 = al_at(Res, 2),
    R3 = al_at(Res, 3),
    C0 = al_at(R0, 1),
    C1 = al_at(R1, 1),
    C2 = al_at(R2, 1),
    C3 = al_at(R3, 1),
    Dcnt = al_wrap((al_wrap((al_at(C0, 0) + al_at(C1, 0))) + al_wrap((al_at(C2, 0) + al_at(C3, 0))))),
    Rcnt = al_wrap((al_wrap((al_at(C0, 1) + al_at(C1, 1))) + al_wrap((al_at(C2, 1) + al_at(C3, 1))))),
    Vcnt = al_wrap((al_wrap((al_at(C0, 2) + al_at(C1, 2))) + al_wrap((al_at(C2, 2) + al_at(C3, 2))))),
    Oforms = xao_append_fast(
        al_at(R0, 0),
        xao_append_fast(al_at(R1, 0), xao_append_fast(al_at(R2, 0), al_at(R3, 0)))
    ),
    Crecs = xao_append_fast(
        al_at(R0, 2),
        xao_append_fast(al_at(R1, 2), xao_append_fast(al_at(R2, 2), al_at(R3, 2)))
    ),
    {values, Oforms, al_vec([Dcnt, Rcnt, Vcnt]), Crecs}.

%% Detect whether a program contains any top-level `import` form so parallel chunking knows whether per-form import shadowing must be precomputed.
% -spec xao_has_top_import_p(list(any())) -> boolean().
xao_has_top_import_p(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Forms)) andalso (al_car(al_car(Forms)) =:= import)) of
            true -> true;
            false -> xao_has_top_import_p(al_cdr(Forms))
        end
    end.

%% Optimize one chunk of top-level forms sharing a uniform `top-shadow` map and `aliases`.
% -spec xao_opt_forms_chunk_uniform_a(list(any()), any(), integer(), integer(), any(), xao_shadow_set(), xao_mod_exports(), boolean(), xao_sym_set(), any()) -> list().
xao_opt_forms_chunk_uniform_a(Forms, Laws, MaxIters, NodeCap, ImpureFns, TopShadow, ModExps, RequireLeanCert, Bmap, Aliases) ->
    {values, Oforms, Cnts, Crecs} = xao_opt_program_seq_loop_m_a(
        Forms,
        Laws,
        MaxIters,
        NodeCap,
        ImpureFns,
        TopShadow,
        ModExps,
        RequireLeanCert,
        Bmap,
        nil,
        Aliases,
        nil,
        nil,
        0,
        0,
        0
    ),
    al_vec([Oforms, Cnts, Crecs]).

%% Optimize one chunk of top-level forms sharing a uniform `top-shadow` map without pre-collected aliases.
% -spec xao_opt_forms_chunk_uniform(list(any()), any(), integer(), integer(), any(), xao_shadow_set(), xao_mod_exports(), boolean(), xao_sym_set()) -> list().
xao_opt_forms_chunk_uniform(Forms, Laws, MaxIters, NodeCap, ImpureFns, TopShadow, ModExps, RequireLeanCert, Bmap) ->
    xao_opt_forms_chunk_uniform_a(
        Forms,
        Laws,
        MaxIters,
        NodeCap,
        ImpureFns,
        TopShadow,
        ModExps,
        RequireLeanCert,
        Bmap,
        nil
    ).

%% Partition plain top-level forms into 4 weight-balanced chunks for parallel optimization via `pmap-vec`.
% -spec xao_split_4_chunks_plain(list(any())) -> list(list(any())).
xao_split_4_chunks_plain(Forms) ->
    xao_split_4_chunks_by(Forms, fun xao_form_opt_weight/1).

%% Whole-program optimizer with alias map `aliases`, returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs).
% -spec xao_opt_program_loop_ex_a(list(any()), any(), integer(), integer(), any(), xao_shadow_set(), xao_mod_exports(), boolean(), xao_sym_set(), boolean(), any()) -> any().
xao_opt_program_loop_ex_a(Forms, Laws, MaxIters, NodeCap, ImpureFns, TopShadow, ModExps, RequireLeanCert, Bmap, AllowPar, Aliases) ->
    case ((AllowPar =:= nil orelse AllowPar =:= []) orelse (xao_proper_list_len(Forms) < 8)) of
        true -> xao_opt_program_seq_loop_m_a(
            Forms,
            Laws,
            MaxIters,
            NodeCap,
            ImpureFns,
            TopShadow,
            ModExps,
            RequireLeanCert,
            Bmap,
            AllowPar,
            Aliases,
            nil,
            nil,
            0,
            0,
            0
        );
        false -> case al_truthy(xao_has_top_import_p(Forms)) of
            true -> _Th1 = nil,
            _Th2 = xao_pair_forms_with_shadow(Forms, TopShadow, ModExps, _Th1),
            _Th3 = xao_split_4_chunks(_Th2),
            _Th4 = xao_pmap_chunks(
                fun(Ch) -> xao_opt_program_chunk_a(
                        Ch,
                        Laws,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        ModExps,
                        RequireLeanCert,
                        Bmap,
                        Aliases
                    ) end,
                _Th3
            ),
            xao_merge_chunk_results(_Th4);
            false -> _Th1_1 = Forms,
            _Th2_1 = xao_split_4_chunks_plain(_Th1_1),
            _Th3_1 = xao_pmap_chunks(
                fun(Ch_1) -> xao_opt_forms_chunk_uniform_a(
                        Ch_1,
                        Laws,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        TopShadow,
                        ModExps,
                        RequireLeanCert,
                        Bmap,
                        Aliases
                    ) end,
                _Th2_1
            ),
            xao_merge_chunk_results(_Th3_1)
        end
    end.

%% Whole-program optimizer without pre-collected aliases, returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs).
% -spec xao_opt_program_loop_ex(list(any()), any(), integer(), integer(), any(), xao_shadow_set(), xao_mod_exports(), boolean(), xao_sym_set(), boolean()) -> any().
xao_opt_program_loop_ex(Forms, Laws, MaxIters, NodeCap, ImpureFns, TopShadow, ModExps, RequireLeanCert, Bmap, AllowPar) ->
    xao_opt_program_loop_ex_a(
        Forms,
        Laws,
        MaxIters,
        NodeCap,
        ImpureFns,
        TopShadow,
        ModExps,
        RequireLeanCert,
        Bmap,
        AllowPar,
        nil
    ).

%% Top-level program optimization loop with module-export and type-declaration resolution and parallel dispatch enabled.
% -spec xao_opt_program_loop(list(any()), any(), integer(), integer(), any(), xao_shadow_set(), boolean(), xao_sym_set()) -> any().
xao_opt_program_loop(Forms, Laws, MaxIters, NodeCap, ImpureFns, TopShadow, RequireLeanCert, Bmap) ->
    Ar = xao_collect_and_validate_aliases_with(Forms, #{}, #{}),
    case al_null(al_at(Ar, 0)) of
        true -> {values, Forms, al_vec([xao_count_defuns(Forms, 0), 0, 0]), nil};
        false ->
            xao_opt_program_loop_ex_a(
                Forms,
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                TopShadow,
                xao_collect_mod_exports(Forms, #{}),
                RequireLeanCert,
                Bmap,
                true,
                xao_pack_tdecls(al_at(Ar, 1), al_at(Ar, 2), xao_collect_taint_decls_al(Forms, #{}, al_at(Ar, 1)))
            )
    end.

%% Optimize a whole program under an initial `top-shadow`, `mod-exps`, and pre-resolved external `mod-tdecls` table.
%% Wave-T15: `litget` enables the literal-get law (callers pass nil under `--equiv-orig`; it never runs under
%% `require-lean-cert` either way).
% local
% -spec xao_optimize_program_cert_with_shadow_ex_t(list(any()), any(), integer(), integer(), boolean(), xao_shadow_set(), xao_mod_exports(), any()) -> any().
xao_optimize_program_cert_with_shadow_ex_t(Forms, Laws, MaxIters, NodeCap, RequireLeanCert, TopShadow, ModExps, ModTdecls) ->
    xao_optimize_program_cert_with_shadow_ex_tl(
        Forms,
        Laws,
        MaxIters,
        NodeCap,
        RequireLeanCert,
        TopShadow,
        ModExps,
        ModTdecls,
        (not al_truthy(RequireLeanCert))
    ).

%% Optimize a whole program under an initial `top-shadow`, `mod-exps`, external `mod-tdecls` and the literal-get switch.
% -spec xao_optimize_program_cert_with_shadow_ex_tl(list(any()), any(), integer(), integer(), boolean(), xao_shadow_set(), xao_mod_exports(), any(), boolean()) -> any().
xao_optimize_program_cert_with_shadow_ex_tl(Forms, Laws, MaxIters, NodeCap, RequireLeanCert, TopShadow, ModExps, ModTdecls, Litget) ->
    OrigNodes = xao_prog_ast_size(Forms),
    Ar = xao_collect_and_validate_aliases_with(
        Forms,
        #{},
        case (ModTdecls =:= nil orelse ModTdecls =:= []) of
            true -> #{};
            false -> ModTdecls
        end
    ),
    case al_null(al_at(Ar, 0)) of
        true -> {values, Forms, al_vec([xao_count_defuns(Forms, 0), 0, 0, OrigNodes, OrigNodes, 0]), nil};
        false ->
            Aliases = xao_pack_tdecls(al_at(Ar, 1), al_at(Ar, 2), xao_collect_taint_decls_al(Forms, #{}, al_at(Ar, 1))),
            ImpureFns = xao_find_impure_defuns_with(Forms, Aliases),
            LawIdx = xao_ensure_law_index(Laws),
            Bmap0 = xao_builtin_law_names_map(),
            Bmap = case (al_truthy(Litget) andalso (not al_truthy(RequireLeanCert))) of
                true -> al_put(Bmap0, xao_t15_litget_flag(), true);
                false -> Bmap0
            end,
            {values, Oforms, Cnts, Crecs} = xao_opt_program_loop_ex_a(
                Forms,
                LawIdx,
                MaxIters,
                NodeCap,
                ImpureFns,
                TopShadow,
                ModExps,
                RequireLeanCert,
                Bmap,
                true,
                Aliases
            ),
            Rcnt = al_at(Cnts, 1),
            OptNodes = case (Rcnt =:= 0) of
                true -> OrigNodes;
                false -> xao_prog_ast_size(Oforms)
            end,
            {values, Oforms, al_vec([
    al_at(Cnts, 0),
    Rcnt,
    al_mod(al_at(Cnts, 2), 1000000),
    OrigNodes,
    OptNodes,
    al_div(al_at(Cnts, 2), 1000000)
]), Crecs}
    end.

%% Optimize a whole program under an initial `top-shadow` map and return rewritten forms, node/rewrite statistics, and Lean certificate records.
% -spec xao_optimize_program_cert_with_shadow_ex(list(any()), any(), integer(), integer(), boolean(), xao_shadow_set(), xao_mod_exports()) -> any().
xao_optimize_program_cert_with_shadow_ex(Forms, Laws, MaxIters, NodeCap, RequireLeanCert, TopShadow, ModExps) ->
    xao_optimize_program_cert_with_shadow_ex_t(
        Forms,
        Laws,
        MaxIters,
        NodeCap,
        RequireLeanCert,
        TopShadow,
        ModExps,
        #{}
    ).

%% Optimize a whole program under a given `top-shadow` map while computing in-file module exports on demand.
% -spec xao_optimize_program_cert_with_shadow(list(any()), any(), integer(), integer(), boolean(), xao_shadow_set()) -> any().
xao_optimize_program_cert_with_shadow(Forms, Laws, MaxIters, NodeCap, RequireLeanCert, TopShadow) ->
    xao_optimize_program_cert_with_shadow_ex(
        Forms,
        Laws,
        MaxIters,
        NodeCap,
        RequireLeanCert,
        TopShadow,
        xao_collect_mod_exports(Forms, #{})
    ).

%% Run whole-program optimization with impurity/shadow analysis, decoding verified vs unverified-custom rewrite counts.
xao_optimize_program_cert_ex(Forms, Laws, MaxIters, NodeCap, RequireLeanCert) ->
    xao_optimize_program_cert_with_shadow(
        Forms,
        Laws,
        MaxIters,
        NodeCap,
        RequireLeanCert,
        xao_collect_top_shadow(Forms, #{})
    ).

%% Optimize a program while enforcing Lean 4 certificateability (reverting uncertifiable rewrites).
xao_optimize_program_cert(Forms, Laws, MaxIters, NodeCap) ->
    xao_optimize_program_cert_ex(Forms, Laws, MaxIters, NodeCap, true).

%% Optimize a program without requiring Lean 4 certificate emission, returning forms and summary counts.
xao_optimize_program(Forms, Laws, MaxIters, NodeCap) ->
    {values, Oforms, Sv, _Crecs} = xao_optimize_program_cert_ex(Forms, Laws, MaxIters, NodeCap, nil),
    {values, Oforms, al_at(Sv, 0), al_at(Sv, 1), al_at(Sv, 2), al_at(Sv, 3), al_at(Sv, 4)}.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_assert(Cond, Kind) ->
    case al_truthy(Cond) of
        true -> ok;
        false -> erlang:error({contract_failed, Kind})
    end.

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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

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

