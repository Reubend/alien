% [Alien pure view (erlang) | 51 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xan_t9c_gt_pmap/1, xan_t9c_put_sym_keys/3, xan_t9c_any_list_p/1, xan_t9c_dynamic_ann_p/1, xan_t9c_tvs_subset_p/2, xan_t9c_tvs_lc/2, xan_t9c_sym_mem_lc_p/2, xan_t9c_mixed_arms_p/5, xan_t9c_cond_results/2, xan_t9c_case_results/2, xan_t9c_mixed_match_p/6, xan_t9c_cond_has_def_p/1, xan_t9c_case_has_def_p/1, xan_t9c_fn_slot_p/1, xan_t9c_arg_mixed_ok_p/4, xan_t9c_gradual_p/3, xan_t9c_mixed_join_p/3, xan_t9c_operand_op_p/1, xan_t9c_pmap_params/2, xan_t9c_pmap_sfields/4, xan_t9c_pmap_vfields/4, xan_t9c_pmap_vars/3, xan_t9c_pmap/2, xan_t9c_add_locals/2, xan_t9c_add_pat_locals/2, xan_t9c_drop_pat_env/2, xan_t9c_raw_check_pargs/8, xan_t9c_raw_check_op_args/7, xan_t9c_raw_check_bind_ps/10, xan_t9c_raw_check_binds/12, xan_t9c_raw_check_items/8, xan_t9c_raw_check_match/10, xan_t9c_raw_check_case/8, xan_t9c_raw_check_cond/8, xan_t9c_raw_check_non_sym/8, xan_t9c_raw_check_expr/8, xan_t9c_body_exprs/1, xan_t9c_param_cenv/3, xan_t9c_ret_tv_kind/2, xan_t9c_conc_builtin_p/1, xan_t9c_expr_concrete_p/5, xan_t9c_ret_binds/10, xan_t9c_check_ret_list/8, xan_t9c_check_ret_match/9, xan_t9c_check_ret_tv/8, xan_t9c_ret_tvs_of/4, xan_t9c_check_generic_raw/2, xan_st_t9c_r55_launder_srcs/1, xan_st_t9c_r63_bomb_srcs/1, xan_st_t9c_r65_callsub_bomb_srcs/1, xan_st_t9c_r55_ok_srcs/1]).

%% Declared parameter-type lists of plain defs and struct/data operations, keyed by lowercase name.
xan_t9c_gt_pmap(Gt) ->
    al_at(Gt, 10).

%% Insert every symbol in `syms` (lowercased) into map `acc` mapped to `val`.
xan_t9c_put_sym_keys(Syms, Val, Acc) ->
    case (not (is_list(Syms) andalso Syms =/= [])) of
        true -> Acc;
        false -> xan_t9c_put_sym_keys(al_cdr(Syms), Val, al_put(Acc, xan_t9c_lc(al_car(Syms)), Val))
    end.

%% True when any element of `xs` satisfies `xan-t9c-dynamic-ann-p`.
xan_t9c_any_list_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xan_t9c_dynamic_ann_p(al_car(Xs))) of
            true -> true;
            false -> xan_t9c_any_list_p(al_cdr(Xs))
        end
    end.

%% Identifies dynamic slots for the tag-only fallback. xat9-audit checks structural compatibility first.
xan_t9c_dynamic_ann_p(Ann) ->
    case (is_atom(Ann) andalso (not (Ann =:= nil orelse Ann =:= [])) andalso (xan_t9c_lc(Ann) =:= "any")) of
        true -> true;
        false -> case (not ((is_list(Ann) andalso Ann =/= []) andalso
            al_truthy(xan_proper_list_p(Ann)) andalso
            is_atom(al_car(Ann)) andalso
            (not al_null(al_car(Ann))))) of
            true -> nil;
            false -> H = xan_t9c_lc(al_car(Ann)),
            N = xan_proper_list_len(Ann),
            case ((N =:= 2) andalso
                ((H =:= "list") orelse (H =:= "vec") orelse (H =:= "pvec") orelse (H =:= "?"))) of
                true -> xan_t9c_dynamic_ann_p(al_nth(1, Ann));
                false -> case ((N =:= 3) andalso (H =:= "vec") andalso is_number(al_nth(2, Ann))) of
                    true -> xan_t9c_dynamic_ann_p(al_nth(1, Ann));
                    false -> case ((N =:= 3) andalso ((H =:= "pair") orelse (H =:= "map"))) of
                        true -> case al_truthy(xan_t9c_dynamic_ann_p(al_nth(1, Ann))) of
                            true ->
                                xan_t9c_dynamic_ann_p(al_nth(2, Ann));
                            false -> nil
                        end;
                        false -> case ((N >= 3) andalso ((H =:= "fn") orelse (H =:= "function"))) of
                            true -> xan_t9c_dynamic_ann_p(al_nth(2, Ann));
                            false -> case (H =:= "or") of
                                true -> xan_t9c_any_list_p(al_cdr(Ann));
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when every caller type variable in `tvs` appears in `allowed`.
xan_t9c_tvs_subset_p(Tvs, Allowed) ->
    case (Tvs =:= nil orelse Tvs =:= []) of
        true -> true;
        false -> case (not al_truthy(xan_type_member_p(al_car(Tvs), Allowed))) of
            true -> nil;
            false -> xan_t9c_tvs_subset_p(al_cdr(Tvs), Allowed)
        end
    end.

%% Lowercase name list of type-variable symbols `gtvs`.
xan_t9c_tvs_lc(Gtvs, Acc) ->
    case (not (is_list(Gtvs) andalso Gtvs =/= [])) of
        true -> Acc;
        false -> xan_t9c_tvs_lc(al_cdr(Gtvs), al_cons(xan_t9c_lc(al_car(Gtvs)), Acc))
    end.

%% True when symbol `s` matches one of the type-variable symbols in `gtvs` (case-insensitively).
xan_t9c_sym_mem_lc_p(S, Gtvs) ->
    xan_type_member_p(xan_t9c_lc(S), xan_t9c_tvs_lc(Gtvs, nil)).

%% Checks a list of join-branch expressions `es`, returning `t` if they mix a caller-TV branch with a non-nil concrete branch.
xan_t9c_mixed_arms_p(Es, Tvenv, Gt, HasTv, HasConc) ->
    case (al_truthy(HasTv) andalso al_truthy(HasConc)) of
        true -> true;
        false -> case (not (is_list(Es) andalso Es =/= [])) of
            true -> nil;
            false -> Arm = al_car(Es),
            case al_truthy(xan_t9c_mixed_join_p(Arm, Tvenv, Gt)) of
                true -> true;
                false ->
                    Tvs = xan_t9c_tvs_of(Arm, Tvenv, Gt),
                    Nt = case HasTv of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (not (Tvs =:= nil orelse Tvs =:= []))
                    end,
                    Nc = case HasConc of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            ((Tvs =:= nil orelse Tvs =:= []) andalso (not (Arm =:= nil orelse Arm =:= [])))
                    end,
                    xan_t9c_mixed_arms_p(al_cdr(Es), Tvenv, Gt, Nt, Nc)
            end
        end
    end.

%% Extracts result expressions from `cond` clauses for gradual-join and return checks.
xan_t9c_cond_results(Cls, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Cls),
            R = case ((is_list(C) andalso C =/= []) andalso al_truthy(xan_proper_list_p(C))) of
                true -> xan_t9c_last_expr(C);
                false -> nil
            end,
            xan_t9c_cond_results(
                al_cdr(Cls),
                case (is_list(C) andalso C =/= []) of
                    true -> al_cons(R, Acc);
                    false -> Acc
                end
            )
    end.

%% Extracts body result expressions from `case` clauses for gradual-join and return checks.
xan_t9c_case_results(Cls, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Cls),
            R = case ((is_list(C) andalso C =/= []) andalso
                al_truthy(xan_proper_list_p(C)) andalso
                al_pairp(al_cdr(C))) of
                true -> xan_t9c_last_expr(al_cdr(C));
                false -> nil
            end,
            xan_t9c_case_results(
                al_cdr(Cls),
                case ((is_list(C) andalso C =/= []) andalso al_pairp(al_cdr(C))) of
                    true -> al_cons(R, Acc);
                    false -> Acc
                end
            )
    end.

%% Detects a gradual match join using each arm's own pattern bindings.
xan_t9c_mixed_match_p(Cls, Stags, Tvenv, Gt, HasTv, HasConc) ->
    case (al_truthy(HasTv) andalso al_truthy(HasConc)) of
        true -> true;
        false -> case (not (is_list(Cls) andalso Cls =/= [])) of
            true -> nil;
            false -> C = al_car(Cls),
            case (not ((is_list(C) andalso C =/= []) andalso al_pairp(al_cdr(C)))) of
                true -> xan_t9c_mixed_match_p(al_cdr(Cls), Stags, Tvenv, Gt, HasTv, HasConc);
                false ->
                    Ntv = xan_t9c_tag_pat(al_car(C), Stags, Tvenv),
                    R = xan_t9c_last_expr(al_cdr(C)),
                    Tagged = (not al_null(xan_t9c_tvs_of(R, Ntv, Gt))),
                    case xan_t9c_mixed_join_p(R, Ntv, Gt) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xan_t9c_mixed_match_p(
                                al_cdr(Cls),
                                Stags,
                                Tvenv,
                                Gt,
                                case HasTv of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Tagged end,
                                case HasConc of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        (not al_truthy(Tagged))
                                end
                            )
                    end
            end
        end
    end.

%% True when a `cond` clause list includes a `t`, `else`, or `otherwise` catch-all arm.
xan_t9c_cond_has_def_p(Cls) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> nil;
        false ->
            C = al_car(Cls),
            case ((is_list(C) andalso C =/= []) andalso
                is_atom(al_car(C)) andalso
                ((al_car(C) =:= true) orelse (al_car(C) =:= 'else') orelse (al_car(C) =:= otherwise))) of
                true -> true;
                false -> xan_t9c_cond_has_def_p(al_cdr(Cls))
            end
    end.

%% True when a `case` clause list includes an `else` or `t` default arm with a body.
xan_t9c_case_has_def_p(Cls) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> nil;
        false ->
            C = al_car(Cls),
            case ((is_list(C) andalso C =/= []) andalso
                al_pairp(al_cdr(C)) andalso
                is_atom(al_car(C)) andalso
                ((al_car(C) =:= 'else') orelse (al_car(C) =:= true))) of
                true -> true;
                false -> xan_t9c_case_has_def_p(al_cdr(Cls))
            end
    end.

%% True when expanded parameter annotation `epty` is a function type or nullable function type.
xan_t9c_fn_slot_p(Epty) ->
    case xat9_fn_type_p(Epty) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(Epty) andalso Epty =/= []) of
                true ->
                    case (al_car(Epty) =:= '?') of
                        true ->
                            case al_pairp(al_cdr(Epty)) of true -> xat9_fn_type_p(al_car(al_cdr(Epty))); false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when `arg` is a gradual join that the compiler accepts at `epty` (never a tail-lambda join at a fn slot).
xan_t9c_arg_mixed_ok_p(Epty, Arg, Tvenv, Gt) ->
    case al_truthy(xan_t9c_mixed_join_p(Arg, Tvenv, Gt)) of
        true ->
            (not (al_truthy(xan_t9c_fn_slot_p(Epty)) andalso al_truthy(xat9_tail_lambda_p(Arg))));
        false -> nil
    end.

%% True when `xat9-type` infers a definite, caller-TV-free type for `e` under `xenv`.
xan_t9c_gradual_p(E, Xenv, Xctx) ->
    xat9_gradual_free_p(E, Xenv, al_at(Xctx, 1), al_at(Xctx, 0)).

%% True when `arg` is a gradual-join form (`if`, `cond`, `case`, `or`, nested `if`, or wrapper) mixing a caller-TV
%% branch with a non-nil concrete branch, so the compiler infers `any` at a plain callee parameter.
xan_t9c_mixed_join_p(Arg, Tvenv, Gt) ->
    case (not ((is_list(Arg) andalso Arg =/= []) andalso
        al_truthy(xan_proper_list_p(Arg)) andalso
        is_atom(al_car(Arg)) andalso
        (not al_null(al_car(Arg))))) of
        true -> nil;
        false ->
            Hn = xan_t9c_lc(al_car(Arg)),
            N = xan_proper_list_len(Arg),
            case ((Hn =:= "if") andalso (N =:= 4)) of
                true -> A = al_nth(2, Arg),
                B = al_nth(3, Arg),
                case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
                    true ->
                        (not al_null(xan_t9c_tvs_of(
    case A of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> B end,
    Tvenv,
    Gt
)));
                    false -> xan_t9c_mixed_arms_p([A, B], Tvenv, Gt, nil, nil)
                end;
                false -> case (Hn =:= "cond") of
                    true -> case (not al_truthy(xan_t9c_cond_has_def_p(al_cdr(Arg)))) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xan_t9c_mixed_arms_p(xan_t9c_cond_results(al_cdr(Arg), nil), Tvenv, Gt, nil, nil)
                    end;
                    false -> case ((Hn =:= "case") andalso (N >= 2)) of
                        true -> case (not al_truthy(xan_t9c_case_has_def_p(al_cdr(al_cdr(Arg))))) of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                xan_t9c_mixed_arms_p(xan_t9c_case_results(al_cdr(al_cdr(Arg)), nil), Tvenv, Gt, nil, nil)
                        end;
                        false -> case ((Hn =:= "match") andalso (N >= 2)) of
                            true -> xan_t9c_mixed_match_p(
                                al_cdr(al_cdr(Arg)),
                                xan_t9c_tvs_of(al_car(al_cdr(Arg)), Tvenv, Gt),
                                Tvenv,
                                Gt,
                                nil,
                                nil
                            );
                            false -> case (Hn =:= "or") of
                                true -> xan_t9c_mixed_arms_p(al_cdr(Arg), Tvenv, Gt, nil, nil);
                                false -> case (((Hn =:= "progn") orelse (Hn =:= "with-arena")) andalso al_pairp(al_cdr(Arg))) of
                                    true -> xan_t9c_mixed_join_p(xan_t9c_last_expr(al_cdr(Arg)), Tvenv, Gt);
                                    false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
                                        (N >= 3) andalso
                                        al_truthy(xan_proper_list_p(al_car(al_cdr(Arg))))) of
                                        true -> xan_t9c_mixed_join_p(
                                            xan_t9c_last_expr(al_cdr(al_cdr(Arg))),
                                            xan_t9c_tvs_binds(al_car(al_cdr(Arg)), (Hn =:= "let*"), Tvenv, Tvenv, Gt),
                                            Gt
                                        );
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Builtins whose operands require a concrete numeric or string type and reject a caller type variable.
xan_t9c_operand_op_p(Hlc) ->
    case (Hlc =:= "fx+") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Hlc =:= "fx-") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Hlc =:= "fx*") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Hlc =:= "fxand") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Hlc =:= "fxor") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (Hlc =:= "fxxor") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (Hlc =:= "fxshl") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (Hlc =:= "fxshr") of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (Hlc =:= "fx=") of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (Hlc =:= "fx<") of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case (Hlc =:= "fx>") of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case (Hlc =:= "fx<=") of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case (Hlc =:= "fx>=") of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case (Hlc =:= "+") of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    case (Hlc =:= "-") of
                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                        _ ->
                                                                                                                            case (Hlc =:= "*") of
                                                                                                                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                _ ->
                                                                                                                                    case (Hlc =:= "<") of
                                                                                                                                        AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                                                                                                                        _ ->
                                                                                                                                            case (Hlc =:= ">") of
                                                                                                                                                AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                                                                                                                                                _ ->
                                                                                                                                                    case (Hlc =:= "<=") of
                                                                                                                                                        AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                                                                                                                                                        _ ->
                                                                                                                                                            case (Hlc =:= ">=") of
                                                                                                                                                                AlOr_20 when AlOr_20 =/= nil, AlOr_20 =/= false -> AlOr_20;
                                                                                                                                                                _ ->
                                                                                                                                                                    case (Hlc =:= "cat") of
                                                                                                                                                                        AlOr_21 when AlOr_21 =/= nil, AlOr_21 =/= false -> AlOr_21;
                                                                                                                                                                        _ ->
                                                                                                                                                                            case (Hlc =:= "string-append") of
                                                                                                                                                                                AlOr_22 when AlOr_22 =/= nil, AlOr_22 =/= false -> AlOr_22;
                                                                                                                                                                                _ ->
                                                                                                                                                                                    case (Hlc =:= "string-length") of
                                                                                                                                                                                        AlOr_23 when AlOr_23 =/= nil, AlOr_23 =/= false -> AlOr_23;
                                                                                                                                                                                        _ ->
                                                                                                                                                                                            xat9_numeric_op_p(Hlc)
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

%% Parameter-type list of one plain def or struct/data field list, preserving each declared type (or nil if untyped).
xan_t9c_pmap_params(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false -> xan_t9c_pmap_params(al_cdr(Ps), al_cons(xan_t9c_param_type(al_car(Ps)), Acc))
    end.

%% Record struct constructor/accessor/updater parameter types into `acc`.
xan_t9c_pmap_sfields(Nlc, Self, Fs, Acc) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> Acc;
        false ->
            Fd = al_car(Fs),
            Ok = ((is_list(Fd) andalso Fd =/= []) andalso
                al_pairp(al_cdr(Fd)) andalso
                is_atom(al_car(Fd)) andalso
                (not al_null(al_car(Fd)))),
            Fnm = case al_truthy(Ok) of
                true -> xan_t9c_lc(al_car(Fd));
                false -> ""
            end,
            xan_t9c_pmap_sfields(
                Nlc,
                Self,
                al_cdr(Fs),
                case (not al_truthy(Ok)) of
                    true -> Acc;
                    false -> al_put(al_put(Acc, (Nlc ++ "-" ++ Fnm), [Self]), (Nlc ++ "-with-" ++ Fnm), [Self, al_nth(1, Fd)])
                end
            )
    end.

%% Record data variant constructor and field-accessor parameter types into `acc`.
xan_t9c_pmap_vfields(Vlc, Self, Fs, Acc) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> Acc;
        false ->
            Fd = al_car(Fs),
            Ok = ((is_list(Fd) andalso Fd =/= []) andalso
                al_pairp(al_cdr(Fd)) andalso
                is_atom(al_car(Fd)) andalso
                (not al_null(al_car(Fd)))),
            xan_t9c_pmap_vfields(
                Vlc,
                Self,
                al_cdr(Fs),
                case (not al_truthy(Ok)) of
                    true -> Acc;
                    false -> al_put(Acc, (Vlc ++ "-" ++ xan_t9c_lc(al_car(Fd))), [Self])
                end
            )
    end.

%% Walk all variants of a `data` declaration into the plain parameter-type table.
xan_t9c_pmap_vars(Self, Vars, Acc) ->
    case (not (is_list(Vars) andalso Vars =/= [])) of
        true -> Acc;
        false ->
            V = al_car(Vars),
            xan_t9c_pmap_vars(
                Self,
                al_cdr(Vars),
                case ((is_list(V) andalso V =/= []) andalso is_atom(al_car(V)) andalso (not al_null(al_car(V)))) of
                    true ->
                        Vlc = xan_t9c_lc(al_car(V)),
                        xan_t9c_pmap_vfields(Vlc, Self, al_cdr(V), al_put(Acc, Vlc, xan_t9c_pmap_params(al_cdr(V), nil)));
                    false -> Acc
                end
            )
    end.

%% Collect declared parameter-type lists of plain (non-parameterized) defs and struct/data operations (including
%% module-flattened `mod__make-S` constructors) so a generic body cannot pass a caller TV to a concrete parameter.
xan_t9c_pmap(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            Ok = case (is_list(F) andalso F =/= []) of
                true ->
                    case al_truthy(xan_proper_list_p(F)) of
                        true ->
                            (is_atom(al_car(F)) andalso al_pairp(al_cdr(F)));
                        false -> nil
                    end;
                false -> nil
            end,
            Hd = case al_truthy(Ok) of
                true -> al_car(F);
                false -> nil
            end,
            Hdr = case al_truthy(Ok) of
                true -> al_car(al_cdr(F));
                false -> nil
            end,
            case (not al_truthy(Ok)) of
                true -> xan_t9c_pmap(al_cdr(Forms), Acc);
                false -> case (al_truthy(xan_def_head_p(Hd)) andalso
                    is_atom(Hdr) andalso
                    (not (Hdr =:= nil orelse Hdr =:= [])) andalso
                    (not (Hdr =:= true)) andalso
                    (xan_proper_list_len(F) >= 4) andalso
                    al_truthy(xan_proper_list_p(al_nth(2, F)))) of
                    true -> xan_t9c_pmap(al_cdr(Forms), al_put(Acc, xan_t9c_lc(Hdr), xan_t9c_pmap_params(al_nth(2, F), nil)));
                    false -> case (((Hd =:= struct) orelse (Hd =:= defstruct)) andalso
                        is_atom(Hdr) andalso
                        (not (Hdr =:= nil orelse Hdr =:= [])) andalso
                        (not (Hdr =:= true))) of
                        true -> Nlc = xan_t9c_lc(Hdr),
                        Fps = xan_t9c_pmap_params(al_cdr(al_cdr(F)), nil),
                        xan_t9c_pmap(
                            al_cdr(Forms),
                            xan_t9c_pmap_sfields(
                                Nlc,
                                Hdr,
                                al_cdr(al_cdr(F)),
                                xan_t9c_put_sym_keys(xan_struct_make_syms(Hdr), Fps, Acc)
                            )
                        );
                        false -> case ((Hd =:= data) andalso
                            is_atom(Hdr) andalso
                            (not (Hdr =:= nil orelse Hdr =:= [])) andalso
                            (not (Hdr =:= true))) of
                            true -> xan_t9c_pmap(al_cdr(Forms), xan_t9c_pmap_vars(Hdr, al_cdr(al_cdr(F)), Acc));
                            false -> xan_t9c_pmap(al_cdr(Forms), Acc)
                        end
                    end
                end
            end
    end.

%% Record lowercase local binder names from parameter list `ps` into `locs`.
xan_t9c_add_locals(Ps, Locs) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Locs;
        false ->
            P = al_car(Ps),
            Nm = case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
                true -> al_car(P);
                false -> case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                    true -> P;
                    false -> nil
                end
            end,
            xan_t9c_add_locals(
                al_cdr(Ps),
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Locs;
                    false -> al_put(Locs, xan_t9c_lc(Nm), true)
                end
            )
    end.

%% Record lowercase symbol names from pattern tree `pat` into `locs`.
xan_t9c_add_pat_locals(Pat, Locs) ->
    case (is_atom(Pat) andalso (not (Pat =:= nil orelse Pat =:= [])) andalso (not (Pat =:= true))) of
        true -> al_put(Locs, xan_t9c_lc(Pat), true);
        false -> case (is_list(Pat) andalso Pat =/= []) of
            true -> xan_t9c_add_pat_locals(al_cdr(Pat), xan_t9c_add_pat_locals(al_car(Pat), Locs));
            false -> Locs
        end
    end.

%% Remove pattern variable names in `pat` from map `env`.
xan_t9c_drop_pat_env(Pat, Env) ->
    case (is_atom(Pat) andalso (not (Pat =:= nil orelse Pat =:= [])) andalso (not (Pat =:= true))) of
        true -> maps:remove(xan_t9c_lc(Pat), Env);
        false -> case (is_list(Pat) andalso Pat =/= []) of
            true -> xan_t9c_drop_pat_env(al_cdr(Pat), xan_t9c_drop_pat_env(al_car(Pat), Env));
            false -> Env
        end
    end.

%% Check arguments of a call to a plain def/lambda/struct/data op against concrete params.
xan_t9c_raw_check_pargs(Hn, Ps, Args, Tvenv, Xenv, Xctx, Gt, Ctx) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> [true];
        false -> Epty = xat9_expand_ann(al_car(Ps), al_at(Gt, 11), #{}),
        case (Epty =:= '__xat9_budget_err') of
            true -> al_cons(nil, "Type alias expansion size limit exceeded");
            false -> case ((not al_null(al_car(Ps))) andalso
                (not al_truthy(xan_t9c_dynamic_ann_p(Epty))) andalso
                (not al_null(xan_t9c_tvs_of(al_car(Args), Tvenv, Gt))) andalso
                (not (al_truthy(xat9_slot_ok_p(Epty, al_car(Args), Xenv, al_at(Xctx, 0))) andalso
                    (not (al_truthy(xan_t9c_fn_slot_p(Epty)) andalso al_truthy(xat9_tail_lambda_p(al_car(Args))))))) andalso
                (not al_truthy(xan_t9c_arg_mixed_ok_p(Epty, al_car(Args), Tvenv, Gt)))) of
                true -> al_cons(nil, ("Unconstrained caller type variable passed to concrete parameter of " ++ (Hn ++ (" in " ++ Ctx))));
                false -> xan_t9c_raw_check_pargs(Hn, al_cdr(Ps), al_cdr(Args), Tvenv, Xenv, Xctx, Gt, Ctx)
            end
        end
    end.

%% Reject any operand carrying a caller type variable at an operand-typed numeric or string builtin.
xan_t9c_raw_check_op_args(Hn, Args, Tvenv, Xenv, Xctx, Gt, Ctx) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> [true];
        false -> case ((not al_null(xan_t9c_tvs_of(al_car(Args), Tvenv, Gt))) andalso
            (not al_truthy(xan_t9c_gradual_p(al_car(Args), Xenv, Xctx)))) of
            true -> al_cons(nil, ("Unconstrained caller type variable passed to " ++ (Hn ++ (" in " ++ Ctx))));
            false -> xan_t9c_raw_check_op_args(Hn, al_cdr(Args), Tvenv, Xenv, Xctx, Gt, Ctx)
        end
    end.

%% Check typed binders of `bind` / `mv-let` against their producer values, refusing concrete relabeling.
xan_t9c_raw_check_bind_ps(Ps, Vs, Prod, Ptvs, Gtvs, Tvenv, Xenv, Xctx, Gt, Ctx) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> [true];
        false ->
            P = al_car(Ps),
            Typed = case (is_list(P) andalso P =/= []) of
                true ->
                    case al_truthy(xan_proper_list_p(P)) of
                        true ->
                            ((xan_proper_list_len(P) =:= 2) andalso is_atom(al_car(P)));
                        false -> nil
                    end;
                false -> nil
            end,
            Dty = case al_truthy(Typed) of
                true -> xat9_expand_ann(al_nth(1, P), al_at(Gt, 11), al_at(Xctx, 1));
                false -> nil
            end,
            Vexpr = case (is_list(Vs) andalso Vs =/= []) of
                true -> al_car(Vs);
                false -> Prod
            end,
            Itvs = case (Vs =:= nil orelse Vs =:= []) of
                true -> Ptvs;
                false -> case (is_list(Vs) andalso Vs =/= []) of
                    true -> xan_t9c_tvs_of(al_car(Vs), Tvenv, Gt);
                    false -> nil
                end
            end,
            case (Dty =:= '__xat9_budget_err') of
                true -> al_cons(nil, "Type alias expansion size limit exceeded");
                false -> case (al_truthy(Typed) andalso
                    (not al_truthy(xan_t9c_dynamic_ann_p(Dty))) andalso
                    (not al_truthy(xan_t9c_tvs_subset_p(Itvs, xan_t9c_ty_tvs(Dty, Gtvs, nil)))) andalso
                    (not (al_truthy(xat9_slot_ok_p(Dty, Vexpr, Xenv, al_at(Xctx, 0))) andalso
                        (not (al_truthy(xan_t9c_fn_slot_p(Dty)) andalso al_truthy(xat9_tail_lambda_p(Vexpr))))))) of
                    true -> al_cons(nil, ("Unconstrained typed bind relabels caller type variable in " ++ Ctx));
                    false -> xan_t9c_raw_check_bind_ps(
                        al_cdr(Ps),
                        case (is_list(Vs) andalso Vs =/= []) of
                            true -> al_cdr(Vs);
                            false -> nil
                        end,
                        Prod,
                        Ptvs,
                        Gtvs,
                        Tvenv,
                        Xenv,
                        Xctx,
                        Gt,
                        Ctx
                    )
                end
            end
    end.

%% Walk raw (pre-substitution) let/let*/par-let bindings inside a constrained generic body, refusing typed binders
%% that relabel a caller type variable to an incompatible type.
xan_t9c_raw_check_binds(Bs, Seq, Itv, Ctv, Iloc, Cloc, Ix, Cx, Xctx, Gtvs, Gt, Ctx) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> al_cons(true, al_vec([Ctv, Cloc, Cx]));
        false ->
            B = al_car(Bs),
            Ut = case al_truthy(Seq) of
                true -> Ctv;
                false -> Itv
            end,
            Ul = case al_truthy(Seq) of
                true -> Cloc;
                false -> Iloc
            end,
            Ux = case al_truthy(Seq) of
                true -> Cx;
                false -> Ix
            end,
            case (not ((is_list(B) andalso B =/= []) andalso
                al_truthy(xan_proper_list_p(B)) andalso
                (xan_proper_list_len(B) =:= 2))) of
                true -> xan_t9c_raw_check_binds(al_cdr(Bs), Seq, Itv, Ctv, Iloc, Cloc, Ix, Cx, Xctx, Gtvs, Gt, Ctx);
                false ->
                    Ir = xan_t9c_raw_check_expr(al_nth(1, B), Ut, Ul, Ux, Xctx, Gtvs, Gt, Ctx),
                    case al_null(al_car(Ir)) of
                        true -> Ir;
                        false ->
                            Bv = al_car(B),
                            Typed = case (is_list(Bv) andalso Bv =/= []) of
                                true ->
                                    case al_truthy(xan_proper_list_p(Bv)) of
                                        true ->
                                            ((xan_proper_list_len(Bv) =:= 2) andalso is_atom(al_car(Bv)));
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            Nm = case al_truthy(Typed) of
                                true -> al_car(Bv);
                                false -> Bv
                            end,
                            Dty = case al_truthy(Typed) of
                                true -> xat9_expand_ann(al_nth(1, Bv), al_at(Gt, 11), al_at(Xctx, 1));
                                false -> nil
                            end,
                            Itvs = xan_t9c_tvs_of(al_nth(1, B), Ut, Gt),
                            case (Dty =:= '__xat9_budget_err') of
                                true -> al_cons(nil, "Type alias expansion size limit exceeded");
                                false -> case (al_truthy(Typed) andalso
                                    (not al_truthy(xan_t9c_dynamic_ann_p(Dty))) andalso
                                    (not al_truthy(xan_t9c_tvs_subset_p(Itvs, xan_t9c_ty_tvs(Dty, Gtvs, nil)))) andalso
                                    (not (al_truthy(xat9_slot_ok_p(Dty, al_nth(1, B), Ux, al_at(Xctx, 0))) andalso
                                        (not (al_truthy(xan_t9c_fn_slot_p(Dty)) andalso al_truthy(xat9_tail_lambda_p(al_nth(1, B)))))))) of
                                    true -> al_cons(nil, ("Unconstrained typed let binding relabels caller type variable in " ++ Ctx));
                                    false -> Rty = xat9_type(al_nth(1, B), Ux, al_at(Xctx, 0)),
                                    case al_truthy(xat9_budget_err_msg(Rty)) of
                                        true -> al_cons(nil, xat9_budget_err_msg(Rty));
                                        false ->
                                            Ntv = case (not is_atom(Nm)) of
                                                true -> Ctv;
                                                false -> case (Itvs =:= nil orelse Itvs =:= []) of
                                                    true -> maps:remove(xan_t9c_lc(Nm), Ctv);
                                                    false -> al_put(Ctv, xan_t9c_lc(Nm), Itvs)
                                                end
                                            end,
                                            Nloc = case is_atom(Nm) of
                                                true -> al_put(Cloc, xan_t9c_lc(Nm), true);
                                                false -> Cloc
                                            end,
                                            Nx = xat9_let_bind_one(Bv, Rty, Cx, al_at(Xctx, 0), al_at(Xctx, 1)),
                                            xan_t9c_raw_check_binds(al_cdr(Bs), Seq, Itv, Ntv, Iloc, Nloc, Ix, Nx, Xctx, Gtvs, Gt, Ctx)
                                    end
                                end
                            end
                    end
            end
    end.

%% Walk a list of raw expressions inside a constrained generic body.
xan_t9c_raw_check_items(Es, Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> [true];
        false ->
            R = xan_t9c_raw_check_expr(al_car(Es), Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx),
            case al_null(al_car(R)) of
                true -> R;
                false -> xan_t9c_raw_check_items(al_cdr(Es), Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx)
            end
    end.

%% Walk raw match clauses inside a constrained generic body, tagging pattern binders with the scrutinee's TVs.
xan_t9c_raw_check_match(Cls, Stags, Sty, Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> [true];
        false ->
            C = al_car(Cls),
            case (not ((is_list(C) andalso C =/= []) andalso
                al_truthy(xan_proper_list_p(C)) andalso
                al_pairp(al_cdr(C)))) of
                true -> xan_t9c_raw_check_match(al_cdr(Cls), Stags, Sty, Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx);
                false ->
                    R = xan_t9c_raw_check_items(
                        al_cdr(C),
                        xan_t9c_tag_pat(al_car(C), Stags, Tvenv),
                        xan_t9c_add_pat_locals(al_car(C), Locs),
                        xat9_pattern_types(al_car(C), Sty, Xenv, al_at(Xctx, 0)),
                        Xctx,
                        Gtvs,
                        Gt,
                        Ctx
                    ),
                    case al_null(al_car(R)) of
                        true -> R;
                        false -> xan_t9c_raw_check_match(al_cdr(Cls), Stags, Sty, Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx)
                    end
            end
    end.

%% Walk raw case clauses inside a constrained generic body, skipping literal keys.
xan_t9c_raw_check_case(Cls, Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> [true];
        false ->
            C = al_car(Cls),
            case (not ((is_list(C) andalso C =/= []) andalso
                al_truthy(xan_proper_list_p(C)) andalso
                al_pairp(al_cdr(C)))) of
                true -> xan_t9c_raw_check_case(al_cdr(Cls), Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx);
                false ->
                    R = xan_t9c_raw_check_items(al_cdr(C), Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx),
                    case al_null(al_car(R)) of
                        true -> R;
                        false -> xan_t9c_raw_check_case(al_cdr(Cls), Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx)
                    end
            end
    end.

%% Walk raw cond clauses while threading flow narrowing into `xenv`.
xan_t9c_raw_check_cond(Cls, Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> [true];
        false ->
            C = al_car(Cls),
            case (not ((is_list(C) andalso C =/= []) andalso al_truthy(xan_proper_list_p(C)))) of
                true -> xan_t9c_raw_check_cond(al_cdr(Cls), Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx);
                false ->
                    Tr = xan_t9c_raw_check_expr(al_car(C), Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx),
                    case al_null(al_car(Tr)) of
                        true -> Tr;
                        false ->
                            Br = xan_t9c_raw_check_items(
                                al_cdr(C),
                                Tvenv,
                                Locs,
                                xat9_narrow(al_car(C), true, Xenv, al_at(Xctx, 0)),
                                Xctx,
                                Gtvs,
                                Gt,
                                Ctx
                            ),
                            case al_null(al_car(Br)) of
                                true -> Br;
                                false ->
                                    xan_t9c_raw_check_cond(
                                        al_cdr(Cls),
                                        Tvenv,
                                        Locs,
                                        xat9_narrow(al_car(C), nil, Xenv, al_at(Xctx, 0)),
                                        Xctx,
                                        Gtvs,
                                        Gt,
                                        Ctx
                                    )
                            end
                    end
            end
    end.

%% Check a direct lambda call `((lambda ps ...) args...)` or ordinary non-symbol-headed form.
xan_t9c_raw_check_non_sym(E, Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx) ->
    Hd = al_car(E),
    IsLam = case (is_list(Hd) andalso Hd =/= []) of
        true ->
            case al_truthy(xan_proper_list_p(Hd)) of
                true ->
                    case (xan_proper_list_len(Hd) >= 3) of
                        true ->
                            case (al_car(Hd) =:= lambda) of true -> xan_proper_list_p(al_car(al_cdr(Hd))); false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Lr = case al_truthy(IsLam) of
        true ->
            xan_t9c_raw_check_pargs(
                "lambda",
                xan_t9c_pmap_params(al_car(al_cdr(Hd)), nil),
                al_cdr(E),
                Tvenv,
                Xenv,
                Xctx,
                Gt,
                Ctx
            );
        false -> [true]
    end,
    case al_null(al_car(Lr)) of
        true -> Lr;
        false -> xan_t9c_raw_check_items(E, Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx)
    end.

%% Pre-substitution audit of one raw expression inside a constrained generic body: refuses typed let/bind
%% relabeling, operand-typed builtin misuse, and concrete-parameter calls on caller type variables.
xan_t9c_raw_check_expr(E, Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx) ->
    case (not (is_list(E) andalso E =/= [])) of
        true -> [true];
        false -> case (not al_truthy(xan_proper_list_p(E))) of
            true -> [true];
            false -> case (not is_atom(al_car(E))) of
                true -> xan_t9c_raw_check_non_sym(E, Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx);
                false -> case ((al_car(E) =:= quote) orelse
                    (al_car(E) =:= '__xa_vec_lit') orelse
                    (al_car(E) =:= '__xan_float')) of
                    true -> [true];
                    false -> case ((al_car(E) =:= 'if') andalso (xan_proper_list_len(E) >= 3)) of
                        true -> Cr = xan_t9c_raw_check_expr(al_car(al_cdr(E)), Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx),
                        case al_null(al_car(Cr)) of
                            true -> Cr;
                            false ->
                                Tr = xan_t9c_raw_check_expr(
                                    al_nth(2, E),
                                    Tvenv,
                                    Locs,
                                    xat9_narrow(al_car(al_cdr(E)), true, Xenv, al_at(Xctx, 0)),
                                    Xctx,
                                    Gtvs,
                                    Gt,
                                    Ctx
                                ),
                                case (al_null(al_car(Tr)) orelse (xan_proper_list_len(E) < 4)) of
                                    true -> Tr;
                                    false ->
                                        xan_t9c_raw_check_expr(
                                            al_nth(3, E),
                                            Tvenv,
                                            Locs,
                                            xat9_narrow(al_car(al_cdr(E)), nil, Xenv, al_at(Xctx, 0)),
                                            Xctx,
                                            Gtvs,
                                            Gt,
                                            Ctx
                                        )
                                end
                        end;
                        false -> case (((al_car(E) =:= 'when') orelse (al_car(E) =:= unless)) andalso (xan_proper_list_len(E) >= 2)) of
                            true -> Cr_1 = xan_t9c_raw_check_expr(al_car(al_cdr(E)), Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx),
                            case al_null(al_car(Cr_1)) of
                                true -> Cr_1;
                                false ->
                                    xan_t9c_raw_check_items(
                                        al_cdr(al_cdr(E)),
                                        Tvenv,
                                        Locs,
                                        xat9_narrow(al_car(al_cdr(E)), (al_car(E) =:= 'when'), Xenv, al_at(Xctx, 0)),
                                        Xctx,
                                        Gtvs,
                                        Gt,
                                        Ctx
                                    )
                            end;
                            false -> case (al_car(E) =:= 'cond') of
                                true -> xan_t9c_raw_check_cond(al_cdr(E), Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx);
                                false -> case (((al_car(E) =:= 'let') orelse (al_car(E) =:= 'let*') orelse (al_car(E) =:= 'par-let')) andalso
                                    (xan_proper_list_len(E) >= 3) andalso
                                    al_truthy(xan_proper_list_p(al_car(al_cdr(E))))) of
                                    true -> Br = xan_t9c_raw_check_binds(
                                        al_car(al_cdr(E)),
                                        (al_car(E) =:= 'let*'),
                                        Tvenv,
                                        Tvenv,
                                        Locs,
                                        Locs,
                                        Xenv,
                                        Xenv,
                                        Xctx,
                                        Gtvs,
                                        Gt,
                                        Ctx
                                    ),
                                    case al_null(al_car(Br)) of
                                        true -> Br;
                                        false ->
                                            xan_t9c_raw_check_items(
                                                al_cdr(al_cdr(E)),
                                                al_at(al_cdr(Br), 0),
                                                al_at(al_cdr(Br), 1),
                                                al_at(al_cdr(Br), 2),
                                                Xctx,
                                                Gtvs,
                                                Gt,
                                                Ctx
                                            )
                                    end;
                                    false -> case (((al_car(E) =:= bind) orelse (al_car(E) =:= 'mv-let')) andalso
                                        (xan_proper_list_len(E) >= 4) andalso
                                        al_truthy(xan_proper_list_p(al_car(al_cdr(E))))) of
                                        true -> Ps = al_car(al_cdr(E)),
                                        Prod = al_nth(2, E),
                                        Vs = case ((is_list(Prod) andalso Prod =/= []) andalso
                                            al_truthy(xan_proper_list_p(Prod)) andalso
                                            (al_car(Prod) =:= values)) of
                                            true -> al_cdr(Prod);
                                            false -> nil
                                        end,
                                        Ptvs = xan_t9c_tvs_of(Prod, Tvenv, Gt),
                                        Base = xan_t9c_drop_params(Ps, Tvenv),
                                        Ntv = case (Vs =:= nil orelse Vs =:= []) of
                                            true -> xan_t9c_tvs_bind_all(Ps, Ptvs, Base);
                                            false -> xan_t9c_tvs_bind_vals(Ps, Vs, Tvenv, Base, Gt)
                                        end,
                                        Nloc = xan_t9c_add_locals(Ps, Locs),
                                        Vts = xat9_values_types(Prod, Xenv, al_at(Xctx, 0)),
                                        Pr = case al_truthy(xat9_budget_err_msg(Vts)) of
                                            true -> al_cons(nil, xat9_budget_err_msg(Vts));
                                            false -> xan_t9c_raw_check_expr(Prod, Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx)
                                        end,
                                        case al_null(al_car(Pr)) of
                                            true -> Pr;
                                            false ->
                                                Cr_2 = xan_t9c_raw_check_bind_ps(Ps, Vs, Prod, Ptvs, Gtvs, Tvenv, Xenv, Xctx, Gt, Ctx),
                                                case al_null(al_car(Cr_2)) of
                                                    true -> Cr_2;
                                                    false ->
                                                        xan_t9c_raw_check_items(
                                                            al_cdr(al_cdr(al_cdr(E))),
                                                            Ntv,
                                                            Nloc,
                                                            xat9_bind_types(Ps, Vts, Xenv, al_at(Xctx, 0), al_at(Xctx, 1)),
                                                            Xctx,
                                                            Gtvs,
                                                            Gt,
                                                            Ctx
                                                        )
                                                end
                                        end;
                                        false -> case ((al_car(E) =:= lambda) andalso
                                            (xan_proper_list_len(E) >= 3) andalso
                                            al_truthy(xan_proper_list_p(al_car(al_cdr(E))))) of
                                            true -> xan_t9c_raw_check_items(
                                                al_cdr(al_cdr(E)),
                                                xan_t9c_drop_params(al_car(al_cdr(E)), Tvenv),
                                                xan_t9c_add_locals(al_car(al_cdr(E)), Locs),
                                                xat9_bind_types(al_car(al_cdr(E)), nil, Xenv, al_at(Xctx, 0), al_at(Xctx, 1)),
                                                Xctx,
                                                Gtvs,
                                                Gt,
                                                Ctx
                                            );
                                            false -> case (((al_car(E) =:= match) orelse (al_car(E) =:= 'recv-match')) andalso
                                                (xan_proper_list_len(E) >= 2)) of
                                                true -> Sr = xan_t9c_raw_check_expr(al_car(al_cdr(E)), Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx),
                                                case al_null(al_car(Sr)) of
                                                    true -> Sr;
                                                    false ->
                                                        Sty = case (al_car(E) =:= match) of
                                                            true -> xat9_type(al_car(al_cdr(E)), Xenv, al_at(Xctx, 0));
                                                            false -> nil
                                                        end,
                                                        case al_truthy(xat9_budget_err_msg(Sty)) of
                                                            true -> al_cons(nil, xat9_budget_err_msg(Sty));
                                                            false ->
                                                                xan_t9c_raw_check_match(
                                                                    al_cdr(al_cdr(E)),
                                                                    case (al_car(E) =:= match) of
                                                                        true -> xan_t9c_tvs_of(al_car(al_cdr(E)), Tvenv, Gt);
                                                                        false -> nil
                                                                    end,
                                                                    Sty,
                                                                    Tvenv,
                                                                    Locs,
                                                                    Xenv,
                                                                    Xctx,
                                                                    Gtvs,
                                                                    Gt,
                                                                    Ctx
                                                                )
                                                        end
                                                end;
                                                false -> case ((al_car(E) =:= 'case') andalso (xan_proper_list_len(E) >= 2)) of
                                                    true -> Sr_1 = xan_t9c_raw_check_expr(al_car(al_cdr(E)), Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx),
                                                    case al_null(al_car(Sr_1)) of
                                                        true -> Sr_1;
                                                        false -> xan_t9c_raw_check_case(al_cdr(al_cdr(E)), Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx)
                                                    end;
                                                    false -> Hlc = xan_t9c_lc(al_car(E)),
                                                    Pr_1 = case maps:is_key(Hlc, Locs) of
                                                        true -> [true];
                                                        false -> case maps:is_key(Hlc, xan_t9c_gt_pmap(Gt)) of
                                                            true -> xan_t9c_raw_check_pargs(
                                                                Hlc,
                                                                maps:get(Hlc, xan_t9c_gt_pmap(Gt), nil),
                                                                al_cdr(E),
                                                                Tvenv,
                                                                Xenv,
                                                                Xctx,
                                                                Gt,
                                                                Ctx
                                                            );
                                                            false -> case al_truthy(xan_t9c_operand_op_p(Hlc)) of
                                                                true -> xan_t9c_raw_check_op_args(Hlc, al_cdr(E), Tvenv, Xenv, Xctx, Gt, Ctx);
                                                                false -> [true]
                                                            end
                                                        end
                                                    end,
                                                    case al_null(al_car(Pr_1)) of
                                                        true -> Pr_1;
                                                        false -> xan_t9c_raw_check_items(al_cdr(E), Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx)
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

%% Skip leading capability and contract clauses in a def tail to locate the body expression forms.
xan_t9c_body_exprs(Es) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            E = al_car(Es),
            case case is_atom(E) of true -> xan_sym_bang_p(E); false -> nil end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (is_list(E) andalso E =/= []) of
                        true ->
                            case al_truthy(xan_proper_list_p(E)) of
                                true ->
                                    case is_atom(al_car(E)) of
                                        true ->
                                            case xan_sym_bang_p(al_car(E)) of
                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                _ ->
                                                    begin
                                                        H = xan_t9c_lc(al_car(E)),
                                                        ((H =:= "requires") orelse (H =:= "ensures") orelse (H =:= "decreases"))
                                                    end
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
            end
        end) of
            true -> xan_t9c_body_exprs(al_cdr(Es));
            false -> Es
        end
    end.

%% Seed known-concrete (non-TV, non-`any`) parameter names from generic parameter list `ps`.
xan_t9c_param_cenv(Ps, Gtvs, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false ->
            P = al_car(Ps),
            Nm = case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
                true -> al_car(P);
                false -> case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                    true -> P;
                    false -> nil
                end
            end,
            Pty = xan_t9c_param_type(P),
            Conc = ((not (Nm =:= nil orelse Nm =:= [])) andalso
                (not (Pty =:= nil orelse Pty =:= [])) andalso
                (not al_truthy(xan_t9c_dynamic_ann_p(Pty))) andalso
                al_null(xan_t9c_ty_tvs(Pty, Gtvs, nil))),
            xan_t9c_param_cenv(
                al_cdr(Ps),
                Gtvs,
                case al_truthy(Conc) of
                    true -> al_put(Acc, xan_t9c_lc(Nm), true);
                    false -> Acc
                end
            )
    end.

%% Classify a TV-mentioning return type as `'bare`, `'opt`, `'list`, `'vec`, or nil if concrete arms are permitted.
xan_t9c_ret_tv_kind(RawRet, Gtvs) ->
    case (is_atom(RawRet) andalso
        (not (RawRet =:= nil orelse RawRet =:= [])) andalso
        al_truthy(xan_t9c_sym_mem_lc_p(RawRet, Gtvs))) of
        true -> bare;
        false -> case (not ((is_list(RawRet) andalso RawRet =/= []) andalso
            al_truthy(xan_proper_list_p(RawRet)) andalso
            is_atom(al_car(RawRet)) andalso
            (not al_null(al_car(RawRet))))) of
            true -> nil;
            false -> H = xan_t9c_lc(al_car(RawRet)),
            N = xan_proper_list_len(RawRet),
            case ((N =:= 2) andalso (H =:= "?")) of
                true -> case (not al_null(xan_t9c_ret_tv_kind(al_nth(1, RawRet), Gtvs))) of
                    true -> opt;
                    false -> nil
                end;
                false -> case ((N =:= 2) andalso (H =:= "list")) of
                    true -> case (not al_null(xan_t9c_ret_tv_kind(al_nth(1, RawRet), Gtvs))) of
                        true -> list;
                        false -> nil
                    end;
                    false -> case (((N =:= 2) orelse (N =:= 3)) andalso ((H =:= "vec") orelse (H =:= "pvec"))) of
                        true -> case (not al_null(xan_t9c_ret_tv_kind(al_nth(1, RawRet), Gtvs))) of
                            true -> vec;
                            false -> nil
                        end;
                        false -> case ((N =:= 3) andalso (H =:= "pair")) of
                            true -> case ((not al_null(xan_t9c_ret_tv_kind(al_nth(1, RawRet), Gtvs))) orelse
                                (not al_null(xan_t9c_ret_tv_kind(al_nth(2, RawRet), Gtvs)))) of
                                true -> bare;
                                false -> nil
                            end;
                            false -> case ((N =:= 2) andalso al_pairp(al_nth(1, RawRet))) of
                                true -> xan_t9c_ret_tv_kind(al_car(RawRet), Gtvs);
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% True for builtins that always return a concrete scalar type (i64/bool/str), never `any` or a caller TV.
xan_t9c_conc_builtin_p(Hlc) ->
    case xan_t9c_poly_scalar_builtin_p(Hlc) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xan_t9c_operand_op_p(Hlc) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    ((Hlc =:= "/") orelse (Hlc =:= "mod") orelse (Hlc =:= "=") orelse (Hlc =:= "char-code"))
            end
    end.

%% True when expression `e` (with no caller TVs) definitely has a concrete non-`any` static type.
xan_t9c_expr_concrete_p(E, Tvenv, Cenv, Locs, Gt) ->
    case (E =:= nil orelse E =:= []) of
        true -> nil;
        false -> case (is_number(E) orelse is_list(E) orelse (E =:= true)) of
            true -> true;
            false -> case is_atom(E) of
                true -> al_map_get_or(Cenv, xan_t9c_lc(E), nil);
                false -> case (not ((is_list(E) andalso E =/= []) andalso
                    al_truthy(xan_proper_list_p(E)) andalso
                    is_atom(al_car(E)) andalso
                    (not al_null(al_car(E))))) of
                    true -> nil;
                    false -> Hlc = xan_t9c_lc(al_car(E)),
                    case ((Hlc =:= "quote") orelse (Hlc =:= "__xa_vec_lit") orelse (Hlc =:= "__xan_float")) of
                        true -> true;
                        false -> case ((Hlc =:= "list") orelse (Hlc =:= "vec")) of
                            true -> al_pairp(al_cdr(E));
                            false -> case ((Hlc =:= "cons") orelse (Hlc =:= "tuple") orelse (Hlc =:= "map") orelse (Hlc =:= "make-map")) of
                                true -> true;
                                false -> case (((Hlc =:= "car") orelse (Hlc =:= "cdr") orelse (Hlc =:= "at") orelse (Hlc =:= "vec-ref")) andalso
                                    al_pairp(al_cdr(E))) of
                                    true -> xan_t9c_expr_concrete_p(al_car(al_cdr(E)), Tvenv, Cenv, Locs, Gt);
                                    false -> case ((Hlc =:= "nth") andalso al_pairp(al_cdr(E)) andalso al_pairp(al_cdr(al_cdr(E)))) of
                                        true -> xan_t9c_expr_concrete_p(al_nth(2, E), Tvenv, Cenv, Locs, Gt);
                                        false -> case (((Hlc =:= "progn") orelse (Hlc =:= "with-arena")) andalso al_pairp(al_cdr(E))) of
                                            true -> xan_t9c_expr_concrete_p(xan_t9c_last_expr(al_cdr(E)), Tvenv, Cenv, Locs, Gt);
                                            false -> case maps:is_key(Hlc, Locs) of
                                                true -> nil;
                                                false -> case al_truthy(xan_t9c_conc_builtin_p(Hlc)) of
                                                    true -> true;
                                                    false -> case maps:is_key(Hlc, xan_t9c_gt_mmap(Gt)) of
                                                        true -> Trec = maps:get(maps:get(Hlc, xan_t9c_gt_mmap(Gt), nil), xan_t9c_gt_traits(Gt), nil),
                                                        Mrec = xan_t9c_find_method(al_at(Trec, 2), Hlc),
                                                        ((not (Mrec =:= nil orelse Mrec =:= [])) andalso
                                                            (not al_truthy(xan_t9c_dynamic_ann_p(al_at(Mrec, 2)))) andalso
                                                            al_null(xan_t9c_ty_tvs(al_at(Mrec, 2), [al_at(Trec, 1)], nil)));
                                                        false -> case maps:is_key(Hlc, xan_t9c_gt_gmap(Gt)) of
                                                            true -> G = maps:get(Hlc, xan_t9c_gt_gmap(Gt), nil),
                                                            Gr = xan_t9c_gret(G, xan_t9c_gt_mts(Gt)),
                                                            ((not (Gr =:= nil orelse Gr =:= [])) andalso
                                                                (not al_truthy(xan_t9c_dynamic_ann_p(Gr))) andalso
                                                                al_null(xan_t9c_ty_tvs(Gr, al_at(G, 2), nil)));
                                                            false -> case maps:is_key(Hlc, xan_t9c_gt_rmap(Gt)) of
                                                                true -> Rt = maps:get(Hlc, xan_t9c_gt_rmap(Gt), nil),
                                                                ((not (Rt =:= nil orelse Rt =:= [])) andalso (not al_truthy(xan_t9c_dynamic_ann_p(Rt))));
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
    end.

%% Thread `tvenv`, `cenv`, and `locs` through `let`/`let*`/`par-let` bindings for return-position checks.
xan_t9c_ret_binds(Bs, Seq, Itv, Ctv, Ic, Cc, Iloc, Cloc, Gtvs, Gt) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> al_vec([Ctv, Cc, Cloc]);
        false ->
            B = al_car(Bs),
            Ut = case al_truthy(Seq) of
                true -> Ctv;
                false -> Itv
            end,
            Uc = case al_truthy(Seq) of
                true -> Cc;
                false -> Ic
            end,
            Ul = case al_truthy(Seq) of
                true -> Cloc;
                false -> Iloc
            end,
            case (not ((is_list(B) andalso B =/= []) andalso
                al_truthy(xan_proper_list_p(B)) andalso
                (xan_proper_list_len(B) =:= 2))) of
                true -> xan_t9c_ret_binds(al_cdr(Bs), Seq, Itv, Ctv, Ic, Cc, Iloc, Cloc, Gtvs, Gt);
                false ->
                    Bv = al_car(B),
                    Typed = case (is_list(Bv) andalso Bv =/= []) of
                        true ->
                            case al_truthy(xan_proper_list_p(Bv)) of
                                true ->
                                    ((xan_proper_list_len(Bv) =:= 2) andalso is_atom(al_car(Bv)));
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Nm = case al_truthy(Typed) of
                        true -> al_car(Bv);
                        false -> Bv
                    end,
                    Dty = case al_truthy(Typed) of
                        true -> xat9_expand_ann(al_nth(1, Bv), al_at(Gt, 11), xat9_vars(Gtvs, #{}));
                        false -> nil
                    end,
                    Itvs = xan_t9c_tvs_of(al_nth(1, B), Ut, Gt),
                    Iconc = case (al_truthy(Typed) andalso (not (Dty =:= nil orelse Dty =:= [])) andalso (not (Dty =:= any))) of
                        true -> ((not al_truthy(xan_t9c_dynamic_ann_p(Dty))) andalso al_null(xan_t9c_ty_tvs(Dty, Gtvs, nil)));
                        false ->
                            case (Itvs =:= nil orelse Itvs =:= []) of
                                true ->
                                    xan_t9c_expr_concrete_p(al_nth(1, B), Ut, Uc, Ul, Gt);
                                false -> nil
                            end
                    end,
                    Ntv = case (not is_atom(Nm)) of
                        true -> Ctv;
                        false -> case (Itvs =:= nil orelse Itvs =:= []) of
                            true -> maps:remove(xan_t9c_lc(Nm), Ctv);
                            false -> al_put(Ctv, xan_t9c_lc(Nm), Itvs)
                        end
                    end,
                    Nc = case (not is_atom(Nm)) of
                        true -> Cc;
                        false -> case al_truthy(Iconc) of
                            true -> al_put(Cc, xan_t9c_lc(Nm), true);
                            false -> maps:remove(xan_t9c_lc(Nm), Cc)
                        end
                    end,
                    Nloc = case is_atom(Nm) of
                        true -> al_put(Cloc, xan_t9c_lc(Nm), true);
                        false -> Cloc
                    end,
                    xan_t9c_ret_binds(al_cdr(Bs), Seq, Itv, Ntv, Ic, Nc, Iloc, Nloc, Gtvs, Gt)
            end
    end.

%% Check every expression in `es` at a TV-typed return position.
xan_t9c_check_ret_list(Es, Rkind, Tvenv, Cenv, Locs, Gtvs, Gt, Ctx) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> [true];
        false ->
            R = xan_t9c_check_ret_tv(al_car(Es), Rkind, Tvenv, Cenv, Locs, Gtvs, Gt, Ctx),
            case al_null(al_car(R)) of
                true -> R;
                false -> xan_t9c_check_ret_list(al_cdr(Es), Rkind, Tvenv, Cenv, Locs, Gtvs, Gt, Ctx)
            end
    end.

%% Check every `match` clause body result at a TV-typed return position.
xan_t9c_check_ret_match(Cls, Stags, Rkind, Tvenv, Cenv, Locs, Gtvs, Gt, Ctx) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> [true];
        false ->
            C = al_car(Cls),
            case ((not ((is_list(C) andalso C =/= []) andalso
                    al_truthy(xan_proper_list_p(C)) andalso
                    al_pairp(al_cdr(C)))) orelse
                (al_car(C) =:= '__xt18a_end')) of
                true -> xan_t9c_check_ret_match(al_cdr(Cls), Stags, Rkind, Tvenv, Cenv, Locs, Gtvs, Gt, Ctx);
                false ->
                    R = xan_t9c_check_ret_tv(
                        xan_t9c_last_expr(al_cdr(C)),
                        Rkind,
                        xan_t9c_tag_pat(al_car(C), Stags, Tvenv),
                        xan_t9c_drop_pat_env(al_car(C), Cenv),
                        xan_t9c_add_pat_locals(al_car(C), Locs),
                        Gtvs,
                        Gt,
                        Ctx
                    ),
                    case al_null(al_car(R)) of
                        true -> R;
                        false -> xan_t9c_check_ret_match(al_cdr(Cls), Stags, Rkind, Tvenv, Cenv, Locs, Gtvs, Gt, Ctx)
                    end
            end
    end.

%% Walk every result position of `e` when a constrained generic declares a TV-typed return (`rkind`),
%% rejecting concrete values (and `nil` at non-nullable returns) that cannot inhabit the caller type variable.
xan_t9c_check_ret_tv(E, Rkind, Tvenv, Cenv, Locs, Gtvs, Gt, Ctx) ->
    Err = al_cons(nil, ("Unconstrained concrete return value at caller type variable in " ++ Ctx)),
    case (E =:= nil orelse E =:= []) of
        true -> case ((Rkind =:= opt) orelse (Rkind =:= list)) of
            true -> [true];
            false -> Err
        end;
        false -> case (not ((is_list(E) andalso E =/= []) andalso
            al_truthy(xan_proper_list_p(E)) andalso
            is_atom(al_car(E)) andalso
            (not al_null(al_car(E))))) of
            true -> Etvs = xan_t9c_tvs_of(E, Tvenv, Gt),
            case ((Etvs =:= nil orelse Etvs =:= []) andalso
                al_truthy(xan_t9c_expr_concrete_p(E, Tvenv, Cenv, Locs, Gt))) of
                true -> Err;
                false -> [true]
            end;
            false -> Hlc = xan_t9c_lc(al_car(E)),
            N = xan_proper_list_len(E),
            case ((Hlc =:= "list") andalso (N =:= 1)) of
                true -> case (Rkind =:= list) of
                    true -> [true];
                    false -> Err
                end;
                false -> case ((Hlc =:= "vec") andalso (N =:= 1)) of
                    true -> case (Rkind =:= vec) of
                        true -> [true];
                        false -> Err
                    end;
                    false -> case (((Hlc =:= "progn") orelse (Hlc =:= "with-arena")) andalso al_pairp(al_cdr(E))) of
                        true -> xan_t9c_check_ret_tv(xan_t9c_last_expr(al_cdr(E)), Rkind, Tvenv, Cenv, Locs, Gtvs, Gt, Ctx);
                        false -> case ((Hlc =:= "if") andalso (N =:= 4)) of
                            true -> xan_t9c_check_ret_list([al_nth(2, E), al_nth(3, E)], Rkind, Tvenv, Cenv, Locs, Gtvs, Gt, Ctx);
                            false -> case ((Hlc =:= "if") andalso (N =:= 3)) of
                                true -> xan_t9c_check_ret_list([al_nth(2, E), nil], Rkind, Tvenv, Cenv, Locs, Gtvs, Gt, Ctx);
                                false -> case (((Hlc =:= "when") orelse (Hlc =:= "unless")) andalso al_pairp(al_cdr(E))) of
                                    true -> xan_t9c_check_ret_list([xan_t9c_last_expr(al_cdr(E)), nil], Rkind, Tvenv, Cenv, Locs, Gtvs, Gt, Ctx);
                                    false -> case (Hlc =:= "cond") of
                                        true -> xan_t9c_check_ret_list(
                                            xan_t9c_cond_results(al_cdr(E), nil),
                                            Rkind,
                                            Tvenv,
                                            Cenv,
                                            Locs,
                                            Gtvs,
                                            Gt,
                                            Ctx
                                        );
                                        false -> case ((Hlc =:= "case") andalso (N >= 2)) of
                                            true -> xan_t9c_check_ret_list(
                                                xan_t9c_case_results(al_cdr(al_cdr(E)), nil),
                                                Rkind,
                                                Tvenv,
                                                Cenv,
                                                Locs,
                                                Gtvs,
                                                Gt,
                                                Ctx
                                            );
                                            false -> case (((Hlc =:= "match") orelse (Hlc =:= "recv-match")) andalso (N >= 2)) of
                                                true -> xan_t9c_check_ret_match(
                                                    al_cdr(al_cdr(E)),
                                                    case (Hlc =:= "match") of
                                                        true -> xan_t9c_tvs_of(al_car(al_cdr(E)), Tvenv, Gt);
                                                        false -> nil
                                                    end,
                                                    Rkind,
                                                    Tvenv,
                                                    Cenv,
                                                    Locs,
                                                    Gtvs,
                                                    Gt,
                                                    Ctx
                                                );
                                                false -> case (Hlc =:= "or") of
                                                    true -> case al_null(al_cdr(E)) of
                                                        true -> xan_t9c_check_ret_tv(nil, Rkind, Tvenv, Cenv, Locs, Gtvs, Gt, Ctx);
                                                        false -> case al_null(al_cdr(al_cdr(E))) of
                                                            true -> xan_t9c_check_ret_tv(al_car(al_cdr(E)), Rkind, Tvenv, Cenv, Locs, Gtvs, Gt, Ctx);
                                                            false -> Etvs_1 = xan_t9c_tvs_of(E, Tvenv, Gt),
                                                            case ((Etvs_1 =:= nil orelse Etvs_1 =:= []) andalso
                                                                al_truthy(xan_t9c_expr_concrete_p(xan_t9c_last_expr(al_cdr(E)), Tvenv, Cenv, Locs, Gt))) of
                                                                true -> Err;
                                                                false -> [true]
                                                            end
                                                        end
                                                    end;
                                                    false -> case ((Hlc =:= "and") andalso al_pairp(al_cdr(E))) of
                                                        true -> xan_t9c_check_ret_list(
                                                            case (N > 2) of
                                                                true -> [xan_t9c_last_expr(al_cdr(E)), nil];
                                                                false -> al_cdr(E)
                                                            end,
                                                            Rkind,
                                                            Tvenv,
                                                            Cenv,
                                                            Locs,
                                                            Gtvs,
                                                            Gt,
                                                            Ctx
                                                        );
                                                        false -> case (((Hlc =:= "let") orelse (Hlc =:= "let*") orelse (Hlc =:= "par-let")) andalso
                                                            (N >= 3) andalso
                                                            al_truthy(xan_proper_list_p(al_car(al_cdr(E))))) of
                                                            true -> Br = xan_t9c_ret_binds(
                                                                al_car(al_cdr(E)),
                                                                (Hlc =:= "let*"),
                                                                Tvenv,
                                                                Tvenv,
                                                                Cenv,
                                                                Cenv,
                                                                Locs,
                                                                Locs,
                                                                Gtvs,
                                                                Gt
                                                            ),
                                                            xan_t9c_check_ret_tv(
                                                                xan_t9c_last_expr(al_cdr(al_cdr(E))),
                                                                Rkind,
                                                                al_at(Br, 0),
                                                                al_at(Br, 1),
                                                                al_at(Br, 2),
                                                                Gtvs,
                                                                Gt,
                                                                Ctx
                                                            );
                                                            false -> case (((Hlc =:= "bind") orelse (Hlc =:= "mv-let")) andalso
                                                                (N >= 4) andalso
                                                                al_truthy(xan_proper_list_p(al_car(al_cdr(E))))) of
                                                                true -> Ps = al_car(al_cdr(E)),
                                                                Prod = al_nth(2, E),
                                                                Vs = case ((is_list(Prod) andalso Prod =/= []) andalso
                                                                    al_truthy(xan_proper_list_p(Prod)) andalso
                                                                    (al_car(Prod) =:= values)) of
                                                                    true -> al_cdr(Prod);
                                                                    false -> nil
                                                                end,
                                                                Base = xan_t9c_drop_params(Ps, Tvenv),
                                                                Ntv = case (Vs =:= nil orelse Vs =:= []) of
                                                                    true -> xan_t9c_tvs_bind_all(Ps, xan_t9c_tvs_of(Prod, Tvenv, Gt), Base);
                                                                    false -> xan_t9c_tvs_bind_vals(Ps, Vs, Tvenv, Base, Gt)
                                                                end,
                                                                xan_t9c_check_ret_tv(
                                                                    xan_t9c_last_expr(al_cdr(al_cdr(al_cdr(E)))),
                                                                    Rkind,
                                                                    Ntv,
                                                                    xan_t9c_drop_params(Ps, Cenv),
                                                                    xan_t9c_add_locals(Ps, Locs),
                                                                    Gtvs,
                                                                    Gt,
                                                                    Ctx
                                                                );
                                                                false -> Etvs_2 = xan_t9c_tvs_of(E, Tvenv, Gt),
                                                                case ((Etvs_2 =:= nil orelse Etvs_2 =:= []) andalso
                                                                    al_truthy(xan_t9c_expr_concrete_p(E, Tvenv, Cenv, Locs, Gt))) of
                                                                    true -> Err;
                                                                    false -> [true]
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

%% Caller TVs of a generic's return expression `e`: a call to a plain def whose declared return type in `rmap`
%% is concrete (not `any`) produces that concrete type (its arguments were already audited by `xan-t9c-raw-check-expr`).
xan_t9c_ret_tvs_of(E, Tvenv, Locs, Gt) ->
    case ((is_list(E) andalso E =/= []) andalso
        al_truthy(xan_proper_list_p(E)) andalso
        is_atom(al_car(E)) andalso
        (not al_null(al_car(E)))) of
        true ->
            Hlc = xan_t9c_lc(al_car(E)),
            Rty = al_map_get_or(xan_t9c_gt_rmap(Gt), Hlc, nil),
            case ((not maps:is_key(Hlc, Locs)) andalso
                maps:is_key(Hlc, xan_t9c_gt_pmap(Gt)) andalso
                (not (Rty =:= nil orelse Rty =:= [])) andalso
                (not al_truthy(xan_t9c_dynamic_ann_p(Rty)))) of
                true -> nil;
                false -> xan_t9c_tvs_of(E, Tvenv, Gt)
            end;
        false -> xan_t9c_tvs_of(E, Tvenv, Gt)
    end.

%% Pre-substitution type-variable check of one constrained generic before monomorphization: refuses typed let/bind
%% relabeling, concrete-parameter plain calls, and return values incompatible with declared return types.
xan_t9c_check_generic_raw(G, Gt) ->
    Gtvs = al_at(G, 2),
    Tvenv = xan_t9c_param_tvenv(al_at(G, 5), Gtvs, #{}),
    Cenv = xan_t9c_param_cenv(al_at(G, 5), Gtvs, #{}),
    Locs = xan_t9c_add_locals(al_at(G, 5), #{}),
    Tail = al_at(G, 6),
    HasRet = case (is_list(Tail) andalso Tail =/= []) of
        true ->
            case al_truthy(xan_arrow_sym_p(al_car(Tail))) of
                true ->
                    al_pairp(al_cdr(Tail));
                false -> nil
            end;
        false -> nil
    end,
    RawRet = case al_truthy(HasRet) of
        true -> al_car(al_cdr(Tail));
        false -> nil
    end,
    Rest = case al_truthy(HasRet) of
        true -> al_cdr(al_cdr(Tail));
        false -> Tail
    end,
    Bexprs = xan_t9c_body_exprs(Rest),
    Blast = xan_t9c_last_expr(Bexprs),
    Gret = xan_t9c_gret(G, xan_t9c_gt_mts(Gt)),
    RetTvs = xan_t9c_ty_tvs(
        case (Gret =:= nil orelse Gret =:= []) of
            true -> RawRet;
            false -> Gret
        end,
        Gtvs,
        nil
    ),
    Ctx = ("constrained generic " ++ al_str(al_at(G, 1))),
    Vars = xat9_vars(Gtvs, #{}),
    Esigs = al_put(al_at(Gt, 11), '__xat9_vars', Vars),
    Xctx = al_vec([Esigs, Vars]),
    Xenv = xat9_bind_types(al_at(G, 5), nil, #{}, Esigs, Vars),
    ShapeError = xat9_audit(al_str(al_at(G, 1)), Vars, al_at(G, 5), Bexprs, RawRet, al_at(Gt, 11)),
    Br = case al_truthy(ShapeError) of
        true -> al_cons(nil, ("Unconstrained caller type variable: " ++ ShapeError));
        false -> xan_t9c_raw_check_items(Bexprs, Tvenv, Locs, Xenv, Xctx, Gtvs, Gt, Ctx)
    end,
    case al_null(al_car(Br)) of
        true -> Br;
        false ->
            ExpRet = case al_truthy(HasRet) of
                true -> xat9_expand_ann(RawRet, al_at(Gt, 11), Vars);
                false -> nil
            end,
            Btvs = case (Blast =:= nil orelse Blast =:= []) of
                true -> nil;
                false -> xan_t9c_ret_tvs_of(Blast, Tvenv, Locs, Gt)
            end,
            Rkind = case (al_truthy(HasRet) andalso
                (not (RetTvs =:= nil orelse RetTvs =:= [])) andalso
                (not al_truthy(xan_t9c_dynamic_ann_p(ExpRet)))) of
                true -> xan_t9c_ret_tv_kind(ExpRet, Gtvs);
                false -> nil
            end,
            case (ExpRet =:= '__xat9_budget_err') of
                true -> al_cons(nil, "Type alias expansion size limit exceeded");
                false -> case (al_truthy(HasRet) andalso
                    (not al_truthy(xan_t9c_dynamic_ann_p(ExpRet))) andalso
                    (not (Blast =:= nil orelse Blast =:= [])) andalso
                    (not al_truthy(xan_t9c_tvs_subset_p(Btvs, RetTvs))) andalso
                    (not (al_truthy(xat9_slot_ok_p(ExpRet, Blast, Xenv, al_at(Xctx, 0))) andalso
                        (not (al_truthy(xan_t9c_fn_slot_p(ExpRet)) andalso al_truthy(xat9_tail_lambda_p(Blast))))))) of
                    true -> al_cons(nil, ("Unconstrained return value of caller type variable in " ++ Ctx));
                    false -> case ((not (Rkind =:= nil orelse Rkind =:= [])) andalso (is_list(Bexprs) andalso Bexprs =/= [])) of
                        true -> xan_t9c_check_ret_tv(Blast, Rkind, Tvenv, Cenv, Locs, Gtvs, Gt, Ctx);
                        false -> [true]
                    end
                end
            end
    end.

%% Round 53/55/57 T9C soundness negative cases for alien-verify self-test (kept in shard under file/fn ratchet caps).
xan_st_t9c_r55_launder_srcs(Sink) ->
    [
        (Sink ++ " (trait (Ord2 a) (cmp2 ((x a) (k i64)) -> i64))" ++ " (impl (Ord2 i64) (def cmp2 ((x i64) (k i64)) -> i64 k))" ++ " (def (bad (b Sh)) ((x b)) -> i64 (cmp2 1 x)) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def (gk (a Ord)) ((x a) (k i64)) -> i64 (cmp x x))" ++ " (def (bad (b Sh)) ((x b)) -> i64 (gk 1 x)) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (h x))" ++ " (def top () -> i64 (bad 5))"),
        (Sink ++ " (def (bad (b Sh)) ((x b)) -> i64 (let (((u i64) x)) u))" ++ " (def top () -> i64 (bad 5))"),
        (Sink ++ " (def (bad (b Sh)) ((x b)) -> i64 x) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def (bad (b Sh)) ((x b) (c bool)) -> i64 (if c x 0)) (def top () -> i64 (bad 5 t))"),
        (Sink ++ " (def (bad (b Sh)) ((x b)) -> b 0) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def (bad (b Sh)) ((x b)) -> i64 (if (fx< x 1) 1 0)) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def (bad (b Sh)) ((x b)) -> b (progn 0)) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def (bad (b Sh)) ((x b)) -> b (fx+ 0 0)) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def (bad (b Sh)) ((x b)) -> (list b) (list 0)) (def top () -> i64 (len (bad 5)))"),
        (Sink ++ " (def (bad (b Sh)) ((x b) (c bool)) -> b (if c x 0)) (def top () -> i64 (bad 5 t))"),
        (Sink ++ " (module mm (export h) (def h ((v i64)) -> i64 v)) (import mm)" ++ " (def (bad (b Sh)) ((x b)) -> i64 (progn (mm/h x) 0)) (def top () -> i64 (bad 5))"),
        (Sink ++ " (module mm (export Pt make-Pt Pt-x) (struct Pt (x i64))) (import mm)" ++ " (def (bad (b Sh)) ((x b)) -> i64 (progn (mm/make-Pt x) 0)) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def hf ((f (fn () i64))) -> i64 0)" ++ " (def (bad (b Sh)) ((x b) (c bool)) -> i64 (hf (if c (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5 t))"),
        (Sink ++ " (def hf ((f (fn (i64) i64))) -> i64 0)" ++ " (def (bad (b Sh)) ((x b) (c bool)) -> i64 (hf (if c (lambda ((y b)) 0) (lambda ((y i64)) 0)))) (def top () -> i64 (bad 5 t))"),
        (Sink ++ " (def (bad (b Sh)) ((x b) (c bool)) -> (fn () b) (lambda () (if c x 0)))" ++ " (def top () -> i64 (progn (bad 5 t) 0))"),
        (Sink ++ " (def (bad (b Sh)) ((x b) (k i64)) -> b (case k (1 x))) (def top () -> i64 (bad 5 1))"),
        (Sink ++ " (def (bad (b Sh)) ((x b)) -> i64 (progn (list-head-or x 0) 0)) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((u any) x)) (h u))) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((u (? any)) x)) (h u))) (def top () -> i64 (bad 5))"),
        (Sink ++ " (type AnyT any) (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((u AnyT) x)) (h u))) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def (bad (b Sh)) ((x b)) -> b (let (((u any) 0)) u)) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def hlf ((fs (list (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hlf (list (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def hvf ((fs (vec (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hvf (vec (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def htf ((p (tuple (fn () i64) (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (htf (vec (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b) (m (map str any))) -> i64 (hli (append (list x) (get m \"k\")))) (def top ((m (map str any))) -> i64 (bad 5 m))"),
        (Sink ++ " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b) (m (map str any))) -> i64 (hli (append (list 0) (get m \"k\") (list x)))) (def top ((m (map str any))) -> i64 (bad 5 m))"),
        (Sink ++ " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b) (tp (tuple i64 str))) -> i64 (hli (list x (vec-ref tp 0)))) (def top ((tp (tuple i64 str))) -> i64 (bad 5 tp))"),
        (Sink ++ " (def (bad (b Sh)) ((x b) (tp (tuple i64 str))) -> (list i64) (list x (vec-ref tp 0))) (def top ((tp (tuple i64 str))) -> i64 (len (bad 5 tp)))"),
        (Sink ++ " (def hlf ((fs (list (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b) (tp (tuple (fn () i64) str))) -> i64 (hlf (list (lambda () x) (vec-ref tp 0)))) (def top ((tp (tuple (fn () i64) str))) -> i64 (bad 5 tp))"),
        (Sink ++ " (def hvi ((xs (vec i64))) -> i64 0) (def (bad (b Sh)) ((x b) (tp (tuple i64 str))) -> i64 (hvi (vec x (vec-ref tp 0)))) (def top ((tp (tuple i64 str))) -> i64 (bad 5 tp))"),
        (Sink ++ " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hli (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (list x) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)))) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((tp (tuple b i64)) (vec x 0))) (h (vec-get-or tp 0 0)))) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hli (cons ((lambda (z) z) x) (list 0)))) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def hm ((m (map str i64))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (let* ((m (map)) (m2 (put m \"k\" x))) (hm m))) (def top () -> i64 (bad 5))")
    ].

%% Round 63 (Opus R62 LOW-1) alias-bomb DoS test source for alien-verify self-test.
xan_st_t9c_r63_bomb_srcs(Sink) ->
    [(Sink ++ " (type (D0 a) (pair a a)) (type (D1 a) (D0 (D0 a))) (type (D2 a) (D1 (D1 a)))" ++ " (type (D3 a) (D2 (D2 a))) (type (D4 a) (D3 (D3 a))) (type (D5 a) (D4 (D4 a)))" ++ " (def (bad (b Sh)) ((x b) (y (D5 i64))) -> i64 0) (def top () -> i64 0)")].

%% Round 65 (Opus R64 LOW-1) nested generic call-substitution and let*-cons bomb DoS sources for alien-verify self-test.
xan_st_t9c_r65_callsub_bomb_srcs(Sink) ->
    [
        (Sink ++ " (def (dup a) ((v a)) -> (pair a a) (cons v v)) (def h ((v i64)) -> i64 v)" ++ " (def (bad (b Sh)) ((x b)) -> i64 (h (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup 1)))))))))))))))) (def top () -> i64 0)"),
        (Sink ++ " (def (dup a) ((v a)) -> (pair a a) (cons v v)) (def h ((v i64)) -> i64 v)" ++ " (def (bad (b Sh)) ((x b)) -> i64 (h (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup x)))))))))))))))) (def top () -> i64 0)"),
        (Sink ++ " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64" ++ " (let* ((x0 x) (x1 (cons x0 x0)) (x2 (cons x1 x1)) (x3 (cons x2 x2)) (x4 (cons x3 x3))" ++ " (x5 (cons x4 x4)) (x6 (cons x5 x5)) (x7 (cons x6 x6)) (x8 (cons x7 x7)) (x9 (cons x8 x8))" ++ " (x10 (cons x9 x9)) (x11 (cons x10 x10)) (x12 (cons x11 x11))) (h x12))) (def top () -> i64 0)")
    ].

%% Round 55/57/63/65 T9C positive controls for alien-verify self-test (gradual joins, narrowing, T12 refinement alias).
xan_st_t9c_r55_ok_srcs(Sink) ->
    [
        (Sink ++ " (def h ((v i64)) -> i64 v)" ++ " (def (good (b Sh)) ((x b) (c bool)) -> i64 (h (if c x 0))) (def top () -> i64 (good 5 t))"),
        (Sink ++ " (def h ((v i64)) -> i64 v)" ++ " (def (good (b Sh)) ((x b) (c bool)) -> i64 (h (cond (c x) (t 0)))) (def top () -> i64 (good 5 t))"),
        (Sink ++ " (def h ((v i64)) -> i64 v)" ++ " (def (good (b Sh)) ((x b) (k i64)) -> i64 (h (case k (1 x) (else 0)))) (def top () -> i64 (good 5 1))"),
        (Sink ++ " (def h ((v i64)) -> i64 v)" ++ " (def (good (b Sh)) ((x b) (c bool) (d bool)) -> i64 (h (if c x (if d x 0)))) (def top () -> i64 (good 5 t t))"),
        (Sink ++ " (def hf ((f (fn () i64))) -> i64 0)" ++ " (def (good (b Sh)) ((x b) (c bool)) -> i64 (let ((f (if c (lambda () x) (lambda () 0)))) (hf f))) (def top () -> i64 (good 5 t))"),
        (Sink ++ " (def (good (b Sh)) ((x b) (c bool)) -> b (let (((u (or b str)) (if c x \"s\"))) (if (stringp u) x u)))" ++ " (def top () -> i64 (good 5 t))"),
        (Sink ++ " (type Pz (i64 b (> b 0))) (def h ((v Pz)) -> i64 v)" ++ " (def (good (b Sh)) ((x b)) -> i64 (h 1)) (def top () -> i64 (good 5))"),
        (Sink ++ " (def h ((v i64)) -> i64 v) (def (good (b Sh)) ((x b) (c bool)) -> i64 (let (((u any) (if c x 0))) (h u))) (def top () -> i64 (good 5 t))"),
        (Sink ++ " (def (good (b Sh)) ((x b)) -> (list (list i64)) (list (list x) (list 0))) (def top () -> i64 (len (good 5)))"),
        (Sink ++ " (def (good (b Sh)) ((x b) (c bool)) -> i64 (let (((f (fn () i64)) (with-arena (if c (lambda () x) (lambda () 0))))) 0)) (def top () -> i64 (good 5 t))"),
        (Sink ++ " (def hli ((xs (list i64))) -> i64 0) (def (good (b Sh)) ((x b)) -> i64 (hli (list x (mod 5 2)))) (def top () -> i64 (good 5))")
    ].

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

