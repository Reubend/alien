% [Alien pure view (erlang) | 113 fns, 0 structs | 30 effectful]
-module(alien_mod).
-export([xae_depth_limit_p/2, xae_sync_depth/2, xae_unsync_depth/3, xae_eval_nt_raw_d/4, xae_eval_nt_raw/3, xae_eval_nt/3, xae_apply_nt/3, xae_apply_task/3, xae_apply_task_nt/3, xae_eval_seq_d/4, xae_eval_args_loop_d/5, xae_extract_bind_lhs/1, xae_eval_let_bnds_d/7, xae_eval_letstar_bnds_d/4, xae_bind_mv_vars/3, xae_case_match_list/2, xae_case_check_datums/1, xae_case_proper_p/1, xae_case_float_key_p/1, xae_cond_default_p/3, xae_eval_par_let_bnds_d/4, xae_eval_catch/3, xae_eval_with_arena_d/4, xae_bind_params_loop/5, xae_pack_rest_args_loop/5, xae_pack_rest_args/3, xae_large_apply_builtin_p/1, xae_callee_apply_name/1, xae_raise_apply_limit/1, xae_walk_apply_tail/3, xae_walk_apply_tail_unbounded/2, xae_flatten_apply_args/4, xae_check_contract_list/5, xae_check_decreases_list/4, xae_bind_params_fast/4, xae_apply_tail/3, xae_match_list_elems/4, xae_match_vec_elems/6, xae_match_or_pats/4, xae_struct_lookup/2, xae_dvar_lookup/2, xae_is_adt_variant_sym_p/2, xae_is_adt_match_p/2, xae_norm_top_pat/2, xae_match_pat/4, xae_pat_check_dups_list/3, xae_pat_check_dups_or/4, xae_pat_check_dups/3, xae_pat_or_vars/3, xae_pat_or_vars_list/3, xae_var_keys_in_p/2, xae_pat_check_or_alts/3, xae_pat_check_ors/2, xae_pat_check_ors_list/2, xae_split_match_clause/1, xae_validate_match_clauses/4, xae_eval_match_clauses_d/6, xae_known_type_sym_p/1, xae_atomic_type_sym_p/1, xae_user_type_name_clash_p/1, xae_type_fbip_base_p/1, xae_sym_bang_p/1, xae_type_has_top_bang_p/1, xae_fn_eff_sym_shape_p/1, xae_fn_eff_list_shape_p/1, xae_fn_eff_shape_p/1, xae_validate_fn_eff_shape/1, xae_validate_fn_eff_list/2, xae_validate_fn_eff/2, xae_check_bang_type/1, xae_validate_type_expr_list/2, xae_validate_type_expr_bangs_in/3, xae_validate_type_expr_bangs/1, xae_builtin_type_ctor_p/1, xae_vec_len_max/0, xae_vec_len_index_p/2, xae_vec_len_ok_p/1, xae_typed_vec_head_p/1, xae_typed_vec_pfx/1, xae_vec_len_form_p/3, xae_typed_vec_len_form_p/3, xae_eff_sym_shape_p/1, xae_eff_list_elems_shape_p/1, xae_eff_arg_shape_p/1, xae_eff_list_type_arg_p/2, xae_eff_list_shape_p/1, xae_tparam_is_eff_p/1, xae_eff_type_arg_p/2, xae_validate_targ_pos/7, xae_validate_targ_list_pos/7, xae_validate_targ_list_shape/1, xae_parse_tparams_loop/4, xae_parse_tcon_traits/5, xae_parse_tcon_entry/3, xae_parse_fn_tparams_loop/6, xae_parse_type_hdr/2, xae_def_hdr_name/1, xae_parse_fn_hdr/1]).

%% Skip the actor-state lookup below both non-tail stack limits.
% -spec xae_depth_limit_p(integer(), list()) -> boolean().
xae_depth_limit_p(D, Genv) ->
    case (D >= 2500) of
        true ->
            case (D >= 12000) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    al_at(Genv, 4)
            end;
        false -> nil
    end.

%% Syncs unboxed depth `d` into genv slot 8 only when crossing from the fast `-d` evaluator into a cold helper.
% -spec xae_sync_depth(list(), integer()) -> list().
xae_sync_depth(Genv, D) ->
    case (D =:= xae_genv_depth(Genv)) of
        true -> Genv;
        false -> xae_genv_with_depth(Genv, D)
    end.

%% Restores original genv slot 8 after a cold helper returns `(values v ng)` from a depth-synced call.
% -spec xae_unsync_depth(list(), list(), list()) -> list().
xae_unsync_depth(Genv, GSync, Ng) ->
    case (Ng =:= GSync) of
        true -> Genv;
        false ->
            D0 = xae_genv_depth(Genv),
            case (D0 =:= xae_genv_depth(Ng)) of
                true -> Ng;
                false -> xae_genv_with_depth(Ng, D0)
            end
    end.

%% Fast non-tail evaluation threading unboxed depth `d` without allocating a genv copy per subexpression.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_nt_raw_d(any(), any(), any(), integer()) -> any().
xae_eval_nt_raw_d(Expr, Lenv, Genv, D) ->
    case (is_list(Expr) andalso Expr =/= []) of
        true ->
            case al_truthy(xae_depth_limit_m(D, Genv)) of
                true -> xae_raise("Maximum recursion depth exceeded");
                false -> xae_eval_raw_d(Expr, Lenv, Genv, al_wrap((D + 1)))
            end;
        false -> xae_eval_raw_d(Expr, Lenv, Genv, D)
    end.

%% Non-tail evaluation: bounds native recursion depth (clean LispError instead of
%% SIGSEGV) and isolates pending typed-return checks of the enclosing tail chain.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_eval_nt_raw(Expr, Lenv, Genv) ->
    xae_eval_nt_raw_d(Expr, Lenv, Genv, xae_genv_depth(Genv)).

%% Fast single-value non-tail evaluation threading unboxed depth `d`, with inline 2-frame lexical hit fast path.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_nt_d(any(), any(), any(), integer()) -> any().
xae_eval_nt_d(Expr, Lenv, Genv, D) ->
    case is_atom(Expr) of
        true -> case ((is_list(Lenv) andalso Lenv =/= []) andalso (al_car(al_car(Lenv)) =:= Expr)) of
            true -> {values, al_cdr(al_car(Lenv)), Genv};
            false -> case ((is_list(Lenv) andalso Lenv =/= []) andalso
                al_pairp(al_cdr(Lenv)) andalso
                (al_car(al_car(al_cdr(Lenv))) =:= Expr)) of
                true -> {values, al_cdr(al_car(al_cdr(Lenv))), Genv};
                false -> V = xae_env_lookup(Expr, Lenv, Genv),
                {values, case al_truthy(functionp(V)) of
    true -> xae_chk_not_trait_value(Expr, V);
    false -> V
end, Genv}
            end
        end;
        false -> case (is_list(Expr) andalso Expr =/= []) of
            true -> case al_truthy(xae_depth_limit_m(D, Genv)) of
                true -> xae_raise("Maximum recursion depth exceeded");
                false ->
                    {values, V_1, Ng} = xae_eval_raw_d(Expr, Lenv, Genv, al_wrap((D + 1))),
                    {values, xae_single_m(V_1), Ng}
            end;
            false -> {values, Expr, Genv}
        end
    end.

%% Evaluates atoms directly and truncates any multi-value expression result to its first value.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_eval_nt(Expr, Lenv, Genv) ->
    xae_eval_nt_d(Expr, Lenv, Genv, xae_genv_depth(Genv)).

%% Non-tail closure application from a builtin (pmap, xa-try, ...).
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_apply_nt(Fn, Args, Genv) ->
    D = xae_genv_depth(Genv),
    case al_truthy(xae_depth_limit_p(D, Genv)) of
        true -> xae_raise("Maximum recursion depth exceeded");
        false ->
            {values, V, Ng} = xae_apply_tail_d(Fn, Args, Genv, al_wrap((D + 1))),
            {values, xae_single(V), Ng}
    end.

%% Task boundary (pmap, pmap-vec, pfold, force, par-let): like the compiled runtime's task barrier a (return-val ...) inside a task body
%% cannot unwind into the caller's catch-return; it raises "return-val outside catch-return" (a plain error) instead. This is a flag in
%% the evaluator state (not a native catch-return record, so deep pmap recursion does not use up the catch-return table): set while a
%% task body runs, cleared inside a catch-return of that body, checked by return-val. Like a compiled task, the body also starts with
%% a fresh with-arena budget (the 64-level limit is per task, not inherited from the caller's open scopes).
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_apply_task(Fn, Args, Genv) ->
    B0 = xae_genv_barrier(Genv),
    A0 = xae_genv_arena_depth(Genv),
    C0 = xae_genv_caps(Genv),
    {values, V, Ng} = xae_apply_tail(
        Fn,
        Args,
        xae_genv_with_caps(xae_genv_with_arena_depth(xae_genv_with_barrier(Genv, true), 0), 0)
    ),
    {values, V, xae_genv_with_caps(xae_genv_with_arena_depth(xae_genv_with_barrier(Ng, B0), A0), C0)}.

%% Applies a parallel-task body in non-tail position under both the recursion-depth cap and task barrier.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_apply_task_nt(Fn, Args, Genv) ->
    D = xae_genv_depth(Genv),
    case al_truthy(xae_depth_limit_p(D, Genv)) of
        true -> xae_raise("Maximum recursion depth exceeded");
        false ->
            {values, V, Ng} = xae_apply_task(Fn, Args, xae_genv_with_depth(Genv, al_wrap((D + 1)))),
            {values, xae_single(V), xae_genv_with_depth(Ng, D)}
    end.

%% Evaluates an implicit progn body sequentially with explicit unboxed depth `d`, preserving tail position on the last form.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_seq_d(any(), any(), any(), integer()) -> any().
xae_eval_seq_d(Forms, Lenv, Genv, D) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> {values, nil, Genv};
        false -> case al_null(al_cdr(Forms)) of
            true -> xae_eval_raw_d(al_car(Forms), Lenv, Genv, D);
            false -> {values, _V, Ng} = xae_eval_nt_raw_d(al_car(Forms), Lenv, Genv, D),
            xae_eval_seq_d(al_cdr(Forms), Lenv, Ng, D)
        end
    end.

%% Evaluates call arguments left-to-right in single-value non-tail context with unboxed depth `d`.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_args_loop_d(any(), any(), any(), integer(), any()) -> any().
xae_eval_args_loop_d(Exprs, Lenv, Genv, D, Acc) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> {values, lists:reverse(Acc), Genv};
        false -> case (is_list(Exprs) andalso Exprs =/= []) of
            true -> {values, V, Ng} = xae_eval_nt_d(al_car(Exprs), Lenv, Genv, D),
            xae_eval_args_loop_d(al_cdr(Exprs), Lenv, Ng, D, al_cons(V, Acc));
            false -> xae_raise("Malformed argument list")
        end
    end.

%% Builds short (0..3) call argument lists directly with unboxed depth `d`, preserving left-to-right effects and errors.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_args_d(any(), any(), any(), integer()) -> any().
xae_eval_args_d(Exprs, Lenv, Genv, D) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> {values, nil, Genv};
        false -> case (is_list(Exprs) andalso Exprs =/= []) of
            true -> {values, A, Ng1} = xae_eval_nt_d(al_car(Exprs), Lenv, Genv, D),
            R1 = al_cdr(Exprs),
            case (R1 =:= nil orelse R1 =:= []) of
                true -> {values, [A], Ng1};
                false -> case (is_list(R1) andalso R1 =/= []) of
                    true -> {values, B, Ng2} = xae_eval_nt_d(al_car(R1), Lenv, Ng1, D),
                    R2 = al_cdr(R1),
                    case (R2 =:= nil orelse R2 =:= []) of
                        true -> {values, [A, B], Ng2};
                        false -> case (is_list(R2) andalso R2 =/= []) of
                            true -> {values, C, Ng3} = xae_eval_nt_d(al_car(R2), Lenv, Ng2, D),
                            R3 = al_cdr(R2),
                            case (R3 =:= nil orelse R3 =:= []) of
                                true -> {values, [A, B, C], Ng3};
                                false -> xae_eval_args_loop_d(R3, Lenv, Ng3, D, [C, B, A])
                            end;
                            false -> xae_raise("Malformed argument list")
                        end
                    end;
                    false -> xae_raise("Malformed argument list")
                end
            end;
            false -> xae_raise("Malformed argument list")
        end
    end.

%% Parses a let/let* binding LHS (bare symbol or typed pair), validating any ! uniqueness annotation.
xae_extract_bind_lhs(Lhs) ->
    case is_atom(Lhs) of
        true -> Lhs;
        false -> case ((is_list(Lhs) andalso Lhs =/= []) andalso
            is_atom(al_car(Lhs)) andalso
            al_pairp(al_cdr(Lhs)) andalso
            al_null(al_cdr(al_cdr(Lhs)))) of
            true -> _Chk = xae_validate_type_expr_bangs(al_car(al_cdr(Lhs))),
            al_car(Lhs);
            false -> nil
        end
    end.

%% Bind parallel let initializers against the original lexical scope, while building
%% the body scope directly in reverse binding order. Duplicate names are case-insensitive.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_let_bnds_d(any(), any(), any(), integer(), xae_lenv(), any(), any()) -> any().
xae_eval_let_bnds_d(Bnds, Lenv, Genv, D, BodyEnv, Seen, Who) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, BodyEnv, Genv};
        false -> case (is_list(Bnds) andalso Bnds =/= []) of
            true -> B = al_car(Bnds),
            Rest = al_cdr(Bnds),
            case ((Seen =:= nil orelse Seen =:= []) andalso
                (Rest =:= nil orelse Rest =:= []) andalso
                (is_list(B) andalso B =/= []) andalso
                is_atom(al_car(B)) andalso
                (not al_null(al_car(B))) andalso
                al_pairp(al_cdr(B)) andalso
                al_null(al_cdr(al_cdr(B)))) of
                true ->
                    Vsym = al_car(B),
                    {values, V, Ng0} = xae_eval_nt_d(al_car(al_cdr(B)), Lenv, Genv, D),
                    {values, al_cons(al_cons(Vsym, V), BodyEnv), xae_genv_mark_hot_if(Vsym, Ng0)};
                false ->
                    Lhs = case (is_list(B) andalso B =/= []) of
                        true -> al_car(B);
                        false -> nil
                    end,
                    Vsym_1 = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)) andalso al_null(al_cdr(al_cdr(B)))) of
                        true ->
                            case is_atom(Lhs) of
                                true -> Lhs;
                                false -> xae_t21a_extract_bind_lhs(Lhs, xae_genv_structs(Genv))
                            end;
                        false -> nil
                    end,
                    case (not (Vsym_1 =:= nil orelse Vsym_1 =:= [])) of
                        true ->
                            Key = string:lowercase(al_str(Vsym_1)),
                            case (al_truthy(Seen) andalso maps:is_key(Key, Seen)) of
                                true -> xae_raise(("Duplicate binding " ++ al_str(Vsym_1) ++ " in " ++ Who));
                                false ->
                                    {values, V_1, Ng0_1} = xae_eval_nt_d(al_car(al_cdr(B)), Lenv, Genv, D),
                                    Ng1 = xae_genv_mark_hot_if(Vsym_1, Ng0_1),
                                    NextEnv = al_cons(al_cons(Vsym_1, V_1), BodyEnv),
                                    case is_atom(Lhs) of
                                        true ->
                                            case (Rest =:= nil orelse Rest =:= []) of
                                                true -> {values, NextEnv, Ng1};
                                                false ->
                                                    xae_eval_let_bnds_d(
                                                        Rest,
                                                        Lenv,
                                                        Ng1,
                                                        D,
                                                        NextEnv,
                                                        al_put(case Seen of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> #{} end, Key, true),
                                                        Who
                                                    )
                                            end;
                                        false ->
                                            {values, _Ok, Ng} = xae_t12_check_typed_binder(Lhs, al_cons(al_cons(Vsym_1, V_1), Lenv), Ng1, Who),
                                            case (Rest =:= nil orelse Rest =:= []) of
                                                true -> {values, NextEnv, Ng};
                                                false ->
                                                    xae_eval_let_bnds_d(
                                                        Rest,
                                                        Lenv,
                                                        Ng,
                                                        D,
                                                        NextEnv,
                                                        al_put(case Seen of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> #{} end, Key, true),
                                                        Who
                                                    )
                                            end
                                    end
                            end;
                        false -> xae_raise(("Invalid " ++ Who ++ " binding: " ++ xae_format_sexp(B)))
                    end
            end;
            false -> xae_raise(("Malformed " ++ Who ++ " bindings list"))
        end
    end.

%% Evaluates sequential let* bindings left-to-right, fast-pathing plain untyped symbol binders.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_letstar_bnds_d(any(), any(), any(), integer()) -> any().
xae_eval_letstar_bnds_d(Bnds, Lenv, Genv, D) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, Lenv, Genv};
        false -> case (is_list(Bnds) andalso Bnds =/= []) of
            true -> B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)) andalso al_null(al_cdr(al_cdr(B)))) of
                true ->
                    Lhs = al_car(B),
                    Vsym = case is_atom(Lhs) of
                        true -> Lhs;
                        false -> xae_t21a_extract_bind_lhs(Lhs, xae_genv_structs(Genv))
                    end,
                    case (not (Vsym =:= nil orelse Vsym =:= [])) of
                        true ->
                            {values, V, Ng0} = xae_eval_nt_d(al_car(al_cdr(B)), Lenv, Genv, D),
                            Nlenv = al_cons(al_cons(Vsym, V), Lenv),
                            Ng1 = xae_genv_mark_hot_if(Vsym, Ng0),
                            case is_atom(Lhs) of
                                true -> xae_eval_letstar_bnds_d(al_cdr(Bnds), Nlenv, Ng1, D);
                                false ->
                                    {values, _Ok, Ng2} = xae_t12_check_typed_binder(Lhs, Nlenv, Ng1, "let*"),
                                    xae_eval_letstar_bnds_d(al_cdr(Bnds), Nlenv, Ng2, D)
                            end;
                        false -> xae_raise(("Invalid let* binding: " ++ xae_format_sexp(B)))
                    end;
                false -> xae_raise(("Invalid let* binding: " ++ xae_format_sexp(B)))
            end;
            false -> xae_raise("Malformed let* bindings list")
        end
    end.

%% Binds mv-let/bind target variables to positional multi-values, padding missing values with nil.
% -spec xae_bind_mv_vars(xae_sym_list(), list(any()), xae_lenv()) -> xae_lenv().
xae_bind_mv_vars(Vars, Mvals, Lenv) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> Lenv;
        false ->
            V = al_list_head_or(Mvals, nil),
            Rm = case (is_list(Mvals) andalso Mvals =/= []) of
                true -> al_cdr(Mvals);
                false -> nil
            end,
            xae_bind_mv_vars(al_cdr(Vars), Rm, al_cons(al_cons(al_car(Vars), V), Lenv))
    end.

%% Checks whether a case key equals any datum in a clause's datum list.
xae_case_match_list(Key, Datums) ->
    case (Datums =:= nil orelse Datums =:= []) of
        true -> nil;
        false -> case (is_list(Datums) andalso Datums =/= []) of
            true -> case al_truthy(xae_equal(Key, al_car(Datums))) of
                true -> true;
                false -> xae_case_match_list(Key, al_cdr(Datums))
            end;
            false -> xae_raise("Malformed case datum list")
        end
    end.

%% Validates that a case clause datum list is a proper list before matching.
xae_case_check_datums(Ds) ->
    case al_truthy(xae_case_proper_p(Ds)) of
        true -> Ds;
        false -> xae_raise("Malformed case datum list")
    end.

%% Proper-list predicate specialized for validating case clause datum lists.
xae_case_proper_p(Ds) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> true;
        false -> case (is_list(Ds) andalso Ds =/= []) of
            true -> xae_case_proper_p(al_cdr(Ds));
            false -> nil
        end
    end.

%% Detects disallowed f64 literals in a case clause head or datum list for AOT compiler parity.
xae_case_float_key_p(Chd) ->
    case is_float(Chd) of
        true -> true;
        false -> case (is_list(Chd) andalso Chd =/= []) of
            true -> case is_float(al_car(Chd)) of
                true -> true;
                false -> xae_case_float_key_p(al_cdr(Chd))
            end;
            false -> nil
        end
    end.

%% Recognizes unshadowed t, else, or otherwise cond tests so shadowed variables still evaluate normally.
xae_cond_default_p(Tst, Lenv, Genv) ->
    case (Tst =:= true) of
        true -> al_null(xae_lenv_find(true, Lenv));
        false -> case ((Tst =:= 'else') orelse (Tst =:= otherwise)) of
            true -> (al_null(xae_lenv_find(Tst, Lenv)) andalso (not maps:is_key(Tst, xae_genv_bindings(Genv))));
            false -> nil
        end
    end.

%% Preserve the task barrier for par-let and use the same parallel lexical binding rules as let; each binding runs as a
%% task with a fresh with-arena budget.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_par_let_bnds_d(any(), any(), any(), integer()) -> any().
xae_eval_par_let_bnds_d(Bnds, Lenv, Genv, D) ->
    B0 = xae_genv_barrier(Genv),
    A0 = xae_genv_arena_depth(Genv),
    C0 = xae_genv_caps(Genv),
    {values, BodyEnv, Ng} = xae_eval_let_bnds_d(
        Bnds,
        Lenv,
        xae_genv_with_caps(xae_genv_with_arena_depth(xae_genv_with_barrier(Genv, true), 0), 0),
        D,
        Lenv,
        nil,
        "par-let"
    ),
    {values, BodyEnv, xae_genv_with_caps(xae_genv_with_arena_depth(xae_genv_with_barrier(Ng, B0), A0), C0)}.

%% Evaluates a catch-return block, clearing the task barrier inside and restoring depth/type-check/barrier/arena state on exit.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_eval_catch(Body, Lenv, Genv) ->
    D0 = xae_genv_depth(Genv),
    C0 = xae_genv_chk(Genv),
    B0 = xae_genv_barrier(Genv),
    A0 = xae_genv_arena_depth(Genv),
    Caught = try
        {values, V, Ng} = xae_eval_nt_raw(al_cons(progn, Body), Lenv, xae_genv_with_barrier(Genv, nil)),
        al_vec(['xae-ok-sentinel', V, Ng])
    catch
        throw:{al_return, AlRv_1} -> AlRv_1
    end,
    case ((is_tuple(Caught) andalso element(1, Caught) =:= al_vec) andalso
        (al_len(Caught) =:= 3) andalso
        ((al_at(Caught, 0) =:= 'xae-ok-sentinel') orelse (al_at(Caught, 0) =:= 'xae-ret-sentinel'))) of
        true ->
            {values, al_at(Caught, 1), xae_genv_with_arena_depth(
    xae_genv_with_barrier(xae_genv_with_chk(xae_genv_with_depth(al_at(Caught, 2), D0), C0), B0),
    A0
)};
        false -> throw({al_return, Caught})
    end.

%% Evaluates a with-arena body non-tail with explicit depth `d`, enforcing the 64-level nesting limit and restoring depth on exit.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_with_arena_d(any(), any(), any(), integer()) -> any().
xae_eval_with_arena_d(Args, Lenv, Genv, D) ->
    Ad = xae_genv_arena_depth(Genv),
    case (Ad >= 64) of
        true -> xae_raise_nonl("with-arena nesting depth exceeded");
        false ->
            Deeper = xae_genv_with_arena_depth(Genv, al_wrap((Ad + 1))),
            {values, V, Ng} = xae_eval_seq_d(Args, Lenv, Deeper, D),
            {values, V, case (Ng =:= Deeper) of
    true -> Genv;
    false -> xae_genv_with_arena_depth(Ng, Ad)
end}
    end.

%% Binds positional call arguments to parameter names while enforcing exact arity.
% -spec xae_bind_params_loop(xae_sym_list(), list(any()), xae_lenv(), any(), integer()) -> xae_lenv().
xae_bind_params_loop(Params, Args, Lenv, FnName, NDone) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> case (Args =:= nil orelse Args =:= []) of
            true -> Lenv;
            false -> xae_raise_arity(FnName, NDone, al_wrap((NDone + xae_proper_list_len_loop(Args, 0))))
        end;
        false -> case (Args =:= nil orelse Args =:= []) of
            true -> xae_raise_arity(FnName, al_wrap((NDone + xae_proper_list_len_loop(Params, 0))), NDone);
            false -> xae_bind_params_loop(
                al_cdr(Params),
                al_cdr(Args),
                al_cons(al_cons(al_car(Params), al_car(Args)), Lenv),
                FnName,
                al_wrap((NDone + 1))
            )
        end
    end.

%% Splits call arguments at fixed-param count k, packing any trailing arguments into one final list
%% and raising a minimum-arity error when fewer than k arguments are supplied.
% -spec xae_pack_rest_args_loop(list(any()), integer(), integer(), list(any()), any()) -> list(any()).
xae_pack_rest_args_loop(Args, K, I, Acc, FnName) ->
    case (I >= K) of
        true -> xae_rev_append(Acc, [Args]);
        false -> case (Args =:= nil orelse Args =:= []) of
            true -> xae_raise_arity_min(FnName, K, I);
            false -> xae_pack_rest_args_loop(al_cdr(Args), K, al_wrap((I + 1)), al_cons(al_car(Args), Acc), FnName)
        end
    end.

%% Packs trailing arguments of a variadic &rest call into the final positional slot after k fixed args.
% -spec xae_pack_rest_args(list(any()), integer(), any()) -> list(any()).
xae_pack_rest_args(Args, K, FnName) ->
    case (K =:= 0) of
        true -> [Args];
        false -> xae_pack_rest_args_loop(Args, K, 0, nil, FnName)
    end.

%% Identifies apply targets exempt from the 1030-argument cap: the variadic builtins (+, *, list, vec,
%% append, string-append, cat) and any &rest callee, whose arguments collapse into the single packed rest
%% slot before the call, exactly as the compiled front end packs them.
% -spec xae_large_apply_builtin_p(any()) -> boolean().
xae_large_apply_builtin_p(Fn) ->
    case ((not al_truthy(functionp(Fn))) orelse al_truthy(xae_futurep(Fn))) of
        true -> nil;
        false ->
            Desc = Fn(),
            case (al_at(Desc, 0) =:= 'xae-builtin') of
                true -> Bn = al_at(Desc, 1),
                ((Bn =:= '+') orelse
                    (Bn =:= '*') orelse
                    (Bn =:= list) orelse
                    (Bn =:= vec) orelse
                    (Bn =:= append) orelse
                    (Bn =:= 'string-append') orelse
                    (Bn =:= cat));
                false -> case (al_at(Desc, 0) =:= 'xae-clo') of
                    true -> (al_vec_get_or(Desc, 12, -1) >= 0);
                    false -> nil
                end
            end
    end.

%% Extracts the display name of an apply target for argument-limit mismatch diagnostics.
% -spec xae_callee_apply_name(xae_callable()) -> string().
xae_callee_apply_name(Fn) ->
    Desc = Fn(),
    case (al_at(Desc, 0) =:= 'xae-clo') of
        true -> xae_arity_display_name(al_at(Desc, 5));
        false -> case (al_at(Desc, 0) =:= 'xae-raw-ctor') of
            true -> xae_arity_display_name(al_at(Desc, 6));
            false -> "function"
        end
    end.

%% Raises the compiled-runtime-parity error when apply exceeds 1030 arguments on a non-exempt callable.
xae_raise_apply_limit(Fn) ->
    case ((not al_truthy(functionp(Fn))) orelse al_truthy(xae_futurep(Fn))) of
        true -> xae_raise("Not callable");
        false -> xae_raise(("Arity mismatch: apply of " ++ xae_callee_apply_name(Fn) ++ " with more than 1030 arguments exceeds the apply argument limit of 1030 (only +, *, list, vec, append and string-append accept longer lists)"))
    end.

%% Validates the final apply list argument is proper, checking the 1030-arg cap lazily only if length reaches 1031.
% -spec xae_walk_apply_tail(any(), integer(), any()) -> any().
xae_walk_apply_tail(Cur, Cnt, Fn) ->
    case (Cur =:= nil orelse Cur =:= []) of
        true -> Cnt;
        false -> case (is_list(Cur) andalso Cur =/= []) of
            true -> Ncnt = al_wrap((Cnt + 1)),
            case (Ncnt =:= 1031) of
                true ->
                    case al_truthy(xae_large_apply_builtin_p(Fn)) of
                        true -> xae_walk_apply_tail_unbounded(al_cdr(Cur), Ncnt);
                        false -> xae_raise_apply_limit(Fn)
                    end;
                false -> xae_walk_apply_tail(al_cdr(Cur), Ncnt, Fn)
            end;
            false -> xae_raise(("apply expects a proper list as its last argument, got " ++ xae_type_name(Cur)))
        end
    end.

%% Validates properness of an apply tail list beyond 1030 args for exempt variadic builtins.
% -spec xae_walk_apply_tail_unbounded(any(), integer()) -> any().
xae_walk_apply_tail_unbounded(Cur, Cnt) ->
    case (Cur =:= nil orelse Cur =:= []) of
        true -> Cnt;
        false -> case (is_list(Cur) andalso Cur =/= []) of
            true -> xae_walk_apply_tail_unbounded(al_cdr(Cur), al_wrap((Cnt + 1)));
            false -> xae_raise(("apply expects a proper list as its last argument, got " ++ xae_type_name(Cur)))
        end
    end.

%% Flattens apply's prefix arguments with its validated final list, fast-pathing 0 and 1 prefix args.
% -spec xae_flatten_apply_args(any(), any(), any(), integer()) -> any().
xae_flatten_apply_args(Fn, Xs, Acc, Npfx) ->
    case al_null(al_cdr(Xs)) of
        true ->
            LastL = al_car(Xs),
            _Chk0 = case ((Npfx > 1030) andalso (not al_truthy(xae_large_apply_builtin_p(Fn)))) of
                true -> xae_raise_apply_limit(Fn);
                false -> nil
            end,
            _Tot = case (Npfx > 1030) of
                true -> xae_walk_apply_tail_unbounded(LastL, Npfx);
                false -> xae_walk_apply_tail(LastL, Npfx, Fn)
            end,
            case (Acc =:= nil orelse Acc =:= []) of
                true -> LastL;
                false -> case al_null(al_cdr(Acc)) of
                    true -> al_cons(al_car(Acc), LastL);
                    false -> xae_rev_append(Acc, LastL)
                end
            end;
        false -> xae_flatten_apply_args(Fn, al_cdr(Xs), al_cons(al_car(Xs), Acc), al_wrap((Npfx + 1)))
    end.

%% Evaluates requires or ensures contract predicates under --check-contracts, raising on any falsy clause.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_check_contract_list(Exprs, Lenv, Genv, Kind, Cname) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> {values, true, Genv};
        false ->
            E = al_car(Exprs),
            {values, V, Ng} = xae_eval_nt(E, Lenv, Genv),
            case al_truthy(V) of
                true -> xae_check_contract_list(al_cdr(Exprs), Lenv, Ng, Kind, Cname);
                false -> xae_raise(("Contract violation (" ++ Kind ++ ") in " ++ Cname ++ ": " ++ xae_format_sexp(E)))
            end
    end.

%% Evaluates decreases termination measures under --check-contracts, requiring non-negative integer values.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_check_decreases_list(Exprs, Lenv, Genv, Cname) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> {values, true, Genv};
        false ->
            E = al_car(Exprs),
            {values, V, Ng} = xae_eval_nt(E, Lenv, Genv),
            case (is_number(V) andalso (V >= 0)) of
                true -> xae_check_decreases_list(al_cdr(Exprs), Lenv, Ng, Cname);
                false -> xae_raise(("Contract violation (decreases) in " ++ Cname ++ ": " ++ xae_format_sexp(E)))
            end
    end.

%% Fast-path parameter binder for 0, 1, 2, and 3 positional args before falling back to xae-bind-params-loop.
% -spec xae_bind_params_fast(xae_sym_list(), list(any()), xae_lenv(), any()) -> xae_lenv().
xae_bind_params_fast(Params, Args, Lenv, FnName) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> case (Args =:= nil orelse Args =:= []) of
            true -> Lenv;
            false -> xae_bind_params_loop(Params, Args, Lenv, FnName, 0)
        end;
        false -> case (Args =:= nil orelse Args =:= []) of
            true -> xae_bind_params_loop(Params, Args, Lenv, FnName, 0);
            false -> case al_null(al_cdr(Params)) of
                true -> case al_null(al_cdr(Args)) of
                    true -> al_cons(al_cons(al_car(Params), al_car(Args)), Lenv);
                    false -> xae_bind_params_loop(Params, Args, Lenv, FnName, 0)
                end;
                false -> case al_null(al_cdr(Args)) of
                    true -> xae_bind_params_loop(Params, Args, Lenv, FnName, 0);
                    false -> case al_null(al_cdr(al_cdr(Params))) of
                        true -> case al_null(al_cdr(al_cdr(Args))) of
                            true -> [al_cons(al_car(al_cdr(Params)), al_car(al_cdr(Args))) | al_cons(al_cons(al_car(Params), al_car(Args)), Lenv)];
                            false -> xae_bind_params_loop(Params, Args, Lenv, FnName, 0)
                        end;
                        false -> case al_null(al_cdr(al_cdr(Args))) of
                            true -> xae_bind_params_loop(Params, Args, Lenv, FnName, 0);
                            false -> case al_null(al_cdr(al_cdr(al_cdr(Params)))) of
                                true -> case al_null(al_cdr(al_cdr(al_cdr(Args)))) of
                                    true -> [al_cons(al_car(al_cdr(al_cdr(Params))), al_car(al_cdr(al_cdr(Args)))) | [al_cons(al_car(al_cdr(Params)), al_car(al_cdr(Args))) | al_cons(al_cons(al_car(Params), al_car(Args)), Lenv)]];
                                    false -> xae_bind_params_loop(Params, Args, Lenv, FnName, 0)
                                end;
                                false -> xae_bind_params_loop(Params, Args, Lenv, FnName, 0)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Dispatches the hottest pure builtins directly without syncing depth into genv, falling back to xae-dispatch-builtin.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_dispatch_builtin_d(atom(), any(), any(), integer()) -> any().
xae_dispatch_builtin_d(Bname, ArgVals, Genv, D) ->
    case Bname of
        '=' -> {values, xae_b_num_eq(ArgVals, Genv), Genv};
        '-' -> {values, xae_b_sub(ArgVals, Genv), Genv};
        '+' -> {values, xae_b_add(ArgVals, Genv), Genv};
        '*' -> {values, xae_b_mul(ArgVals, Genv), Genv};
        cons -> {values, xae_b_cons(ArgVals, Genv), Genv};
        car -> {values, xae_b_car(ArgVals, Genv), Genv};
        cdr -> {values, xae_b_cdr(ArgVals, Genv), Genv};
        list -> {values, xae_b_list(ArgVals, Genv), Genv};
        null -> {values, xae_b_null(ArgVals, Genv), Genv};
        'not' -> {values, xae_b_not(ArgVals, Genv), Genv};
        eq -> {values, xae_b_eq(ArgVals, Genv), Genv};
        '<' -> {values, xae_b_lt(ArgVals, Genv), Genv};
        '>' -> {values, xae_b_gt(ArgVals, Genv), Genv};
        '<=' -> {values, xae_b_le(ArgVals, Genv), Genv};
        '>=' -> {values, xae_b_ge(ArgVals, Genv), Genv};
        'fx+' -> {values, xae_b_fx_add(ArgVals, Genv), Genv};
        'fx-' -> {values, xae_b_fx_sub(ArgVals, Genv), Genv};
        'fx*' -> {values, xae_b_fx_mul(ArgVals, Genv), Genv};
        'fx=' -> {values, xae_b_fx_eq(ArgVals, Genv), Genv};
        'fx<' -> {values, xae_b_fx_lt(ArgVals, Genv), Genv};
        'fx>' -> {values, xae_b_fx_gt(ArgVals, Genv), Genv};
        'fx<=' -> {values, xae_b_fx_le(ArgVals, Genv), Genv};
        'fx>=' -> {values, xae_b_fx_ge(ArgVals, Genv), Genv};
        pairp -> {values, xae_b_pairp(ArgVals, Genv), Genv};
        equal -> {values, xae_b_equal(ArgVals, Genv), Genv};
        cadr -> {values, xae_b_cadr(ArgVals, Genv), Genv};
        cddr -> {values, xae_b_cddr(ArgVals, Genv), Genv};
        mod -> {values, xae_b_mod(ArgVals, Genv), Genv};
        AlCase_1 when AlCase_1 =:= get; AlCase_1 =:= 'map-get' -> {values, xae_b_map_get(ArgVals, Genv), Genv};
        put -> {values, xae_b_put(ArgVals, Genv), Genv};
        'map-put' -> {values, xae_b_map_put(ArgVals, Genv), Genv};
        AlCase_2 when AlCase_2 =:= numberp; AlCase_2 =:= integerp -> {values, xae_b_numberp(ArgVals, Genv), Genv};
        symbolp -> {values, xae_b_symbolp(ArgVals, Genv), Genv};
        _ -> GSync = xae_sync_depth(Genv, D),
        {values, V, Ng} = xae_dispatch_builtin(Bname, ArgVals, GSync),
        {values, V, xae_unsync_depth(Genv, GSync, Ng)}
    end.

%% Applies an interpreted closure under its narrowed capability context: when the closure's declared capabilities
%% narrow the running context, the call runs in the narrowed context and the caller's is restored on return (a
%% non-tail frame, at most one per distinct narrowing along a call chain since contexts only shrink); otherwise it
%% stays a tail call.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_apply_clo_caps_d(any(), any(), any(), integer()) -> any().
xae_apply_clo_caps_d(Desc, ArgVals, Genv, D) ->
    Dc = case (al_len(Desc) > 13) of
        true -> al_at(Desc, 13);
        false -> -1
    end,
    case (al_truthy(fixnump(Dc)) andalso (Dc < 0)) of
        true -> xae_apply_clo_d(Desc, ArgVals, Genv, D);
        false ->
            Ctx = case (al_len(Genv) > 18) of
                true -> al_at(Genv, 18);
                false -> 767
            end,
            Nctx = xae_caps_narrow(
                Ctx,
                case al_truthy(fixnump(Dc)) of
                    true -> Dc;
                    false -> xae_caps_resolve(Dc, ArgVals, Genv)
                end
            ),
            case (Nctx =:= Ctx) of
                true -> xae_apply_clo_d(Desc, ArgVals, Genv, D);
                false ->
                    {values, Res, Ng} = xae_apply_clo_d(Desc, ArgVals, al_put(Genv, 18, Nctx), D),
                    {values, Res, al_put(Ng, 18, Ctx)}
            end
    end.

%% Tail-applies a decoded callable descriptor `desc` with explicit unboxed depth `d`.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_apply_desc_d(any(), any(), any(), integer()) -> any().
xae_apply_desc_d(Desc, ArgVals, Genv, D) ->
    Kind = al_at(Desc, 0),
    case (Kind =:= 'xae-clo') of
        true -> xae_apply_clo_caps_d(Desc, ArgVals, Genv, D);
        false -> xae_apply_desc_other_d(Kind, Desc, ArgVals, Genv, D)
    end.

%% Applies an interpreted closure: fast-paths untyped and plain-typed same-env defs before general guards/contracts.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_apply_clo_d(any(), any(), any(), integer()) -> any().
xae_apply_clo_d(Desc, ArgVals, Genv, D) ->
    Params = al_at(Desc, 1),
    Body = al_at(Desc, 2),
    Clenv = al_at(Desc, 3),
    Cgenv = al_at(Desc, 4),
    Cname = al_at(Desc, 5),
    Flags = al_at(Desc, 11),
    SameEnv = (al_at(Cgenv, 7) =:= al_at(Genv, 7)),
    case ((Flags =:= 0) andalso al_truthy(SameEnv)) of
        true -> CallLenv = xae_bind_params_fast(Params, ArgVals, Clenv, Cname),
        case ((is_list(Body) andalso Body =/= []) andalso al_null(al_cdr(Body))) of
            true -> xae_eval_raw_d(al_car(Body), CallLenv, Genv, D);
            false -> xae_eval_seq_d(Body, CallLenv, Genv, D)
        end;
        false -> case (al_truthy(SameEnv) andalso ((Flags band -135) =:= 0)) of
            true -> CallLenv_1 = xae_bind_params_fast(Params, ArgVals, Clenv, Cname),
            case (not ((Flags band 2) =:= 0)) of
                true -> xae_check_ptypes(al_at(Desc, 9), ArgVals, al_at(Genv, 5), Cname);
                false -> nil
            end,
            xae_call_typed_body_d(Body, CallLenv_1, Genv, Flags, al_at(Desc, 10), Cname, D);
            false -> Reqs = al_at(Desc, 6),
            Ens = al_at(Desc, 7),
            Decs = al_at(Desc, 8),
            Ptypes = al_at(Desc, 9),
            RawRt = al_at(Desc, 10),
            UseGenv0 = case al_truthy(SameEnv) of
                true -> Genv;
                false ->
                    xae_genv_with_caps(
                        xae_genv_with_arena_depth(
                            xae_genv_with_nest_try(
                                xae_genv_with_try_depth(
                                    xae_genv_with_barrier(xae_genv_with_depth(Cgenv, D), xae_genv_barrier(Genv)),
                                    xae_genv_try_depth(Genv)
                                ),
                                xae_genv_nest_try(Genv)
                            ),
                            xae_genv_arena_depth(Genv)
                        ),
                        xae_genv_caps(Genv)
                    )
            end,
            UseGenv = case ((not ((Flags band 32) =:= 0)) andalso (al_at(UseGenv0, 16) =:= 0)) of
                true -> al_put(UseGenv0, 16, 1);
                false -> UseGenv0
            end,
            ChkCtr = xae_genv_ctr(UseGenv),
            HasRt = (not ((Flags band 4) =:= 0)),
            HasLg = (not ((Flags band 64) =:= 0)),
            EffArgs = case ((Flags band 16) =:= 0) of
                true -> ArgVals;
                false -> xae_pack_rest_args(ArgVals, al_at(Desc, 12), Cname)
            end,
            CallLenv_2 = xae_bind_params_fast(Params, EffArgs, Clenv, Cname),
            _Ptchk = case (not ((Flags band 2) =:= 0)) of
                true ->
                    case ((Flags band 8) =:= 0) of
                        true ->
                            xae_check_ptypes(Ptypes, EffArgs, al_at(UseGenv, 5), Cname),
                            case al_truthy(HasLg) of
                                true -> xae_t21_check_entry_guards(Ptypes, RawRt, EffArgs, Cname);
                                false -> true
                            end;
                        false -> xae_check_lam_ptypes(Params, Ptypes, EffArgs, al_at(UseGenv, 5))
                    end;
                false -> nil
            end,
            Rt = case (al_truthy(HasRt) andalso al_truthy(HasLg) andalso ((Flags band 8) =:= 0)) of
                true -> xae_t21_rt_lenvar(RawRt, Ptypes, EffArgs);
                false -> RawRt
            end,
            case (((ChkCtr =:= nil orelse ChkCtr =:= []) orelse ((Flags band 1) =:= 0)) andalso
                al_truthy(SameEnv)) of
                true ->
                    case al_truthy(HasRt) of
                        true -> xae_eval_seq_rt_d(Body, CallLenv_2, UseGenv, Rt, Cname, D);
                        false -> xae_eval_seq_d(Body, CallLenv_2, UseGenv, D)
                    end;
                false ->
                    GSync = xae_sync_depth(UseGenv, D),
                    {values, _Rq, Ng1} = case ((Reqs =:= nil orelse Reqs =:= []) orelse (ChkCtr =:= nil orelse ChkCtr =:= [])) of
                        true -> {values, true, GSync};
                        false -> xae_check_contract_list(Reqs, CallLenv_2, GSync, "requires", Cname)
                    end,
                    {values, _Dc, Ng2} = case ((Decs =:= nil orelse Decs =:= []) orelse (ChkCtr =:= nil orelse ChkCtr =:= [])) of
                        true -> {values, true, Ng1};
                        false -> xae_check_decreases_list(Decs, CallLenv_2, Ng1, Cname)
                    end,
                    case ((Ens =:= nil orelse Ens =:= []) orelse (ChkCtr =:= nil orelse ChkCtr =:= [])) of
                        true ->
                            case al_truthy(SameEnv) of
                                true ->
                                    Ng2u = xae_unsync_depth(UseGenv, GSync, Ng2),
                                    case al_truthy(HasRt) of
                                        true -> xae_eval_seq_rt_d(Body, CallLenv_2, Ng2u, Rt, Cname, D);
                                        false -> xae_eval_seq_d(Body, CallLenv_2, Ng2u, D)
                                    end;
                                false ->
                                    {values, Res, _Ng3} = case al_truthy(HasRt) of
                                        true -> xae_eval_seq_rt_d(Body, CallLenv_2, Ng2, Rt, Cname, D);
                                        false -> xae_eval_seq_d(Body, CallLenv_2, Ng2, D)
                                    end,
                                    {values, Res, Genv}
                            end;
                        false ->
                            {values, Res_1, Ng3} = case al_truthy(HasRt) of
                                true -> xae_eval_seq_rt_d(Body, CallLenv_2, Ng2, Rt, Cname, D);
                                false -> xae_eval_seq_d(Body, CallLenv_2, Ng2, D)
                            end,
                            EnsLenv = xae_t12_bind_ens_results(Res_1, CallLenv_2),
                            {values, _En, Ng4} = xae_check_contract_list(Ens, EnsLenv, Ng3, "ensures", Cname),
                            {values, Res_1, case al_truthy(SameEnv) of
    true -> xae_unsync_depth(UseGenv, GSync, Ng4);
    false -> Genv
end}
                    end
            end
        end
    end.

%% Tail-applies a builtin, raw constructor or trait dispatcher descriptor.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_apply_desc_other_d(any(), any(), any(), any(), integer()) -> any().
xae_apply_desc_other_d(Kind, Desc, ArgVals, Genv, D) ->
    case (Kind =:= 'xae-builtin') of
        true -> Bname = al_at(Desc, 1),
        case (Bname =:= funcall) of
            true -> case (ArgVals =:= nil orelse ArgVals =:= []) of
                true -> xae_raise_arity_min("funcall", 1, 0);
                false -> xae_apply_tail_d(al_car(ArgVals), al_cdr(ArgVals), Genv, D)
            end;
            false -> case (Bname =:= apply) of
                true -> case ((ArgVals =:= nil orelse ArgVals =:= []) orelse al_null(al_cdr(ArgVals))) of
                    true -> xae_raise_arity_min("apply", 2, xae_proper_list_len_loop(ArgVals, 0));
                    false ->
                        xae_apply_tail_d(
                            al_car(ArgVals),
                            xae_flatten_apply_args(al_car(ArgVals), al_cdr(ArgVals), nil, 0),
                            Genv,
                            D
                        )
                end;
                false -> xae_dispatch_builtin_d(Bname, ArgVals, Genv, D)
            end
        end;
        false -> case (Kind =:= 'xae-raw-ctor') of
            true -> Params = al_at(Desc, 1),
            Tag = al_at(Desc, 2),
            Rkind = al_at(Desc, 3),
            Ptypes = al_at(Desc, 4),
            Cgenv = al_at(Desc, 5),
            Cname = al_at(Desc, 6),
            Reqs = al_at(Desc, 7),
            SameEnv = (xae_genv_id(Cgenv) =:= xae_genv_id(Genv)),
            Smap = xae_genv_structs(
                case al_truthy(SameEnv) of
                    true -> Genv;
                    false -> Cgenv
                end
            ),
            Clenv = xae_bind_params_fast(Params, ArgVals, nil, Cname),
            case (not (Ptypes =:= nil orelse Ptypes =:= [])) of
                true -> xae_check_ptypes(Ptypes, ArgVals, Smap, Cname);
                false -> nil
            end,
            {values, _Rq, Ng} = case ((Reqs =:= nil orelse Reqs =:= []) orelse al_null(xae_genv_ctr(Genv))) of
                true -> {values, true, Genv};
                false -> xae_check_contract_list(Reqs, Clenv, Genv, "requires", Cname)
            end,
            {values, xae_make_raw_struct(Rkind, al_apply(vec, al_cons(Tag, ArgVals))), Ng};
            false -> case (Kind =:= 'xae-trait-disp') of
                true -> Tr = al_at(Desc, 1),
                M = al_at(Desc, 2),
                Self = al_at(Desc, 3),
                Ar = al_at(Desc, 4),
                N = xae_proper_list_len_loop(ArgVals, 0),
                case (not (N =:= Ar)) of
                    true -> xae_raise(("Type error: trait method " ++ M ++ " expects " ++ al_str(Ar) ++ " arguments"));
                    false ->
                        Smap_1 = al_at(Genv, 5),
                        Trec = maps:get(case (al_len(Desc) > 5) of
    true -> al_at(Desc, 5);
    false -> xae_trait_key(Tr)
end, Smap_1, nil),
                        case ((Self =:= 0) andalso
                            (is_list(ArgVals) andalso ArgVals =/= []) andalso
                            al_truthy(xae_t18b_dyn_val_p(al_car(ArgVals)))) of
                            true -> xae_t18b_disp_dyn(al_car(ArgVals), Tr, M, ArgVals, Smap_1, Genv, D);
                            false -> case ((not (Trec =:= nil orelse Trec =:= [])) andalso al_truthy(xae_t15_mp_trait_p(Trec))) of
                                true -> xae_t15_disp_mp(Trec, Tr, M, ArgVals, Smap_1, Genv, D);
                                false -> Sv = al_nth(Self, ArgVals),
                                Rty = xae_trait_disp_key_trec(Trec, Tr, M, Self, ArgVals, Smap_1),
                                Ty = case (Rty =:= nil orelse Rty =:= []) of
                                    true -> xae_trait_val_tyname(Sv, Smap_1);
                                    false -> Rty
                                end,
                                Impl = case (Rty =:= nil orelse Rty =:= []) of
                                    true -> nil;
                                    false -> xae_lookup_impl(Tr, Ty, Smap_1)
                                end,
                                case (Impl =:= nil orelse Impl =:= []) of
                                    true -> xae_raise(("Type error: type " ++ Ty ++ " does not implement trait " ++ Tr ++ " (calling trait method " ++ M ++ ")"));
                                    false ->
                                        Msym = case (al_len(Desc) > 6) of
                                            true -> al_at(Desc, 6);
                                            false -> al_sym(M)
                                        end,
                                        Fn = case al_null(maps:get(Msym, Impl, nil)) of
                                            true -> nil;
                                            false -> maps:get(xae_impl_fn_sym(Tr, Ty, M), al_at(Genv, 0), nil)
                                        end,
                                        case (not al_truthy(functionp(Fn))) of
                                            true -> xae_raise(("Type error: impl of trait " ++ Tr ++ " for type " ++ Ty ++ " defines no method " ++ M));
                                            false ->
                                                _At = xae_trait_chk_arg_tys_trec(Trec, Tr, M, Ty, ArgVals, Smap_1),
                                                xae_apply_tail_d(Fn, ArgVals, Genv, D)
                                        end
                                end
                            end
                        end
                end;
                false -> xae_raise("Not callable")
            end
        end
    end.

%% Tail-applies builtins or interpreted closures with explicit unboxed depth `d` and single descriptor lookup.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_apply_tail_d(any(), any(), any(), integer()) -> any().
xae_apply_tail_d(Fn, ArgVals, Genv, D) ->
    case (not al_truthy(functionp(Fn))) of
        true -> xae_raise("Not callable");
        false -> xae_apply_desc_d(Fn(), ArgVals, Genv, D)
    end.

%% Inlines the tail entry for a plain closure body, constructing its frame only once.
% @macro
xae_call_plain_body(Body, Frame, Genv, Depth) ->
    ['let', [['body#', Body], ['frame#', Frame]], ['if', ['and', [pairp, 'body#'], [null, [cdr, 'body#']]], ['xae-eval-raw-d', [car, 'body#'], 'frame#', Genv, Depth], ['xae-eval-seq-d', 'body#', 'frame#', Genv, Depth]]].

%% Evaluates argument expressions before applying a descriptor through the general call path.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_call_args_d(any(), any(), any(), any(), integer()) -> any().
xae_eval_call_args_d(Desc, Args, Lenv, Genv, D) ->
    {values, ArgVals, Ng} = xae_eval_args_d(Args, Lenv, Genv, D),
    xae_apply_desc_d(Desc, ArgVals, Ng, D).

%% Walks the paired formal/actual spines up to four slots before any operand is evaluated.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_call_plain_d(any(), any(), any(), any(), integer()) -> any().
xae_call_plain_d(Desc, Args, Lenv, Genv, D) ->
    Params = al_at(Desc, 1),
    Body = al_at(Desc, 2),
    Clenv = al_at(Desc, 3),
    case ((Params =:= nil orelse Params =:= []) andalso (Args =:= nil orelse Args =:= [])) of
        true -> xae_call_plain_body(Body, Clenv, Genv, D);
        false -> case (not ((is_list(Params) andalso Params =/= []) andalso (is_list(Args) andalso Args =/= []))) of
            true -> xae_eval_call_args_d(Desc, Args, Lenv, Genv, D);
            false -> P1 = al_cdr(Params),
            A1 = al_cdr(Args),
            case ((P1 =:= nil orelse P1 =:= []) andalso (A1 =:= nil orelse A1 =:= [])) of
                true -> {values, V0, Ng1} = xae_eval_nt_d(al_car(Args), Lenv, Genv, D),
                xae_call_plain_body(Body, al_cons(al_cons(al_car(Params), V0), Clenv), Ng1, D);
                false -> case (not ((is_list(P1) andalso P1 =/= []) andalso (is_list(A1) andalso A1 =/= []))) of
                    true -> xae_eval_call_args_d(Desc, Args, Lenv, Genv, D);
                    false -> P2 = al_cdr(P1),
                    A2 = al_cdr(A1),
                    case ((P2 =:= nil orelse P2 =:= []) andalso (A2 =:= nil orelse A2 =:= [])) of
                        true -> {values, V0_1, Ng1_1} = xae_eval_nt_d(al_car(Args), Lenv, Genv, D),
                        {values, V1, Ng2} = xae_eval_nt_d(al_car(A1), Lenv, Ng1_1, D),
                        xae_call_plain_body(
                            Body,
                            [al_cons(al_car(P1), V1) | al_cons(al_cons(al_car(Params), V0_1), Clenv)],
                            Ng2,
                            D
                        );
                        false -> case (not ((is_list(P2) andalso P2 =/= []) andalso (is_list(A2) andalso A2 =/= []))) of
                            true -> xae_eval_call_args_d(Desc, Args, Lenv, Genv, D);
                            false -> P3 = al_cdr(P2),
                            A3 = al_cdr(A2),
                            case ((P3 =:= nil orelse P3 =:= []) andalso (A3 =:= nil orelse A3 =:= [])) of
                                true -> {values, V0_2, Ng1_2} = xae_eval_nt_d(al_car(Args), Lenv, Genv, D),
                                {values, V1_1, Ng2_1} = xae_eval_nt_d(al_car(A1), Lenv, Ng1_2, D),
                                {values, V2, Ng3} = xae_eval_nt_d(al_car(A2), Lenv, Ng2_1, D),
                                xae_call_plain_body(
                                    Body,
                                    [al_cons(al_car(P2), V2) | [al_cons(al_car(P1), V1_1) | al_cons(al_cons(al_car(Params), V0_2), Clenv)]],
                                    Ng3,
                                    D
                                );
                                false -> case ((is_list(P3) andalso P3 =/= []) andalso
                                    al_null(al_cdr(P3)) andalso
                                    (is_list(A3) andalso A3 =/= []) andalso
                                    al_null(al_cdr(A3))) of
                                    true -> {values, V0_3, Ng1_3} = xae_eval_nt_d(al_car(Args), Lenv, Genv, D),
                                    {values, V1_2, Ng2_2} = xae_eval_nt_d(al_car(A1), Lenv, Ng1_3, D),
                                    {values, V2_1, Ng3_1} = xae_eval_nt_d(al_car(A2), Lenv, Ng2_2, D),
                                    {values, V3, Ng4} = xae_eval_nt_d(al_car(A3), Lenv, Ng3_1, D),
                                    xae_call_plain_body(
                                        Body,
                                        [al_cons(al_car(P3), V3) | [al_cons(al_car(P2), V2_1) | [al_cons(al_car(P1), V1_2) | al_cons(al_cons(al_car(Params), V0_3), Clenv)]]],
                                        Ng4,
                                        D
                                    );
                                    false -> xae_eval_call_args_d(Desc, Args, Lenv, Genv, D)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Fast typed body entry for `xae-call-typed-d` avoiding genv slot-10 copies when bit 7 (`no-tc`) is set,
%% hot builtins are unshadowed, and no enclosing tail-return check frame matches the current depth.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_call_typed_body_d(any(), any(), any(), integer(), any(), any(), integer()) -> any().
xae_call_typed_body_d(Body, Frame, Genv, Flags, Rt, Cname, D) ->
    case ((Flags band 4) =:= 0) of
        true -> xae_call_plain_body(Body, Frame, Genv, D);
        false -> case ((not ((Flags band 128) =:= 0)) andalso
            (al_at(Genv, 16) =:= 0) andalso
            al_truthy(begin
                Cur = al_at(Genv, 10),
                ((Cur =:= nil orelse Cur =:= []) orelse (not (al_car(Cur) =:= D)))
            end)) of
            true -> case al_truthy(xae_depth_limit_m(D, Genv)) of
                true -> xae_raise("Maximum recursion depth exceeded");
                false ->
                    {values, Res, Ng} = case ((is_list(Body) andalso Body =/= []) andalso al_null(al_cdr(Body))) of
                        true -> xae_eval_raw_d(al_car(Body), Frame, Genv, al_wrap((D + 1)));
                        false -> xae_eval_seq_d(Body, Frame, Genv, al_wrap((D + 1)))
                    end,
                    {values, case ((Rt =:= 1) andalso al_truthy(fixnump(Res))) of
    true -> Res;
    false -> xae_check_rets([Rt], Res, al_at(Ng, 5), Cname)
end, Ng}
            end;
            false -> xae_eval_seq_rt_d(Body, Frame, Genv, Rt, Cname, D)
        end
    end.

%% Inline scalar parameter type check (0=any, 1=i64 fixnum) falling back to `xae-check-ptypes` for compound types or errors.
% @macro
xae_pt_ok_fast(Pt, V) ->
    ['or', [eq, Pt, 0], ['and', [eq, Pt, 1], [fixnump, V]]].

%% Directly evaluates 1..3 arguments for a plain-typed same-environment closure (flags in {2,4,6,130,132,134})
%% without allocating an argument list or calling `xae-apply-clo-d`.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_call_typed_d(any(), any(), any(), any(), integer()) -> any().
xae_call_typed_d(Desc, Args, Lenv, Genv, D) ->
    Params = al_at(Desc, 1),
    Body = al_at(Desc, 2),
    Clenv = al_at(Desc, 3),
    Cname = al_at(Desc, 5),
    Pts = al_at(Desc, 9),
    Rt = al_at(Desc, 10),
    Flags = al_at(Desc, 11),
    case ((Params =:= nil orelse Params =:= []) andalso (Args =:= nil orelse Args =:= [])) of
        true -> xae_call_typed_body_d(Body, Clenv, Genv, Flags, Rt, Cname, D);
        false -> case (not ((is_list(Params) andalso Params =/= []) andalso (is_list(Args) andalso Args =/= []))) of
            true -> xae_eval_call_args_d(Desc, Args, Lenv, Genv, D);
            false -> P1 = al_cdr(Params),
            A1 = al_cdr(Args),
            case ((P1 =:= nil orelse P1 =:= []) andalso (A1 =:= nil orelse A1 =:= [])) of
                true -> {values, V0, Ng1} = xae_eval_nt_d(al_car(Args), Lenv, Genv, D),
                case ((not ((Flags band 2) =:= 0)) andalso
                    (is_list(Pts) andalso Pts =/= []) andalso
                    (not al_truthy(xae_pt_ok_fast(al_car(Pts), V0)))) of
                    true -> xae_check_ptypes(Pts, [V0], al_at(Ng1, 5), Cname);
                    false -> nil
                end,
                xae_call_typed_body_d(Body, al_cons(al_cons(al_car(Params), V0), Clenv), Ng1, Flags, Rt, Cname, D);
                false -> case (not ((is_list(P1) andalso P1 =/= []) andalso (is_list(A1) andalso A1 =/= []))) of
                    true -> xae_eval_call_args_d(Desc, Args, Lenv, Genv, D);
                    false -> P2 = al_cdr(P1),
                    A2 = al_cdr(A1),
                    case ((P2 =:= nil orelse P2 =:= []) andalso (A2 =:= nil orelse A2 =:= [])) of
                        true -> {values, V0_1, Ng1_1} = xae_eval_nt_d(al_car(Args), Lenv, Genv, D),
                        {values, V1, Ng2} = xae_eval_nt_d(al_car(A1), Lenv, Ng1_1, D),
                        case ((not ((Flags band 2) =:= 0)) andalso
                            (is_list(Pts) andalso Pts =/= []) andalso
                            ((not al_truthy(xae_pt_ok_fast(al_car(Pts), V0_1))) orelse
                                (al_pairp(al_cdr(Pts)) andalso (not al_truthy(xae_pt_ok_fast(al_car(al_cdr(Pts)), V1)))))) of
                            true -> xae_check_ptypes(Pts, [V0_1, V1], al_at(Ng2, 5), Cname);
                            false -> nil
                        end,
                        xae_call_typed_body_d(
                            Body,
                            [al_cons(al_car(P1), V1) | al_cons(al_cons(al_car(Params), V0_1), Clenv)],
                            Ng2,
                            Flags,
                            Rt,
                            Cname,
                            D
                        );
                        false -> case ((is_list(P2) andalso P2 =/= []) andalso
                            al_null(al_cdr(P2)) andalso
                            (is_list(A2) andalso A2 =/= []) andalso
                            al_null(al_cdr(A2))) of
                            true -> {values, V0_2, Ng1_2} = xae_eval_nt_d(al_car(Args), Lenv, Genv, D),
                            {values, V1_1, Ng2_1} = xae_eval_nt_d(al_car(A1), Lenv, Ng1_2, D),
                            {values, V2, Ng3} = xae_eval_nt_d(al_car(A2), Lenv, Ng2_1, D),
                            case (not ((Flags band 2) =:= 0)) of
                                true -> xae_check_ptypes(Pts, [V0_2, V1_1, V2], al_at(Ng3, 5), Cname);
                                false -> nil
                            end,
                            xae_call_typed_body_d(
                                Body,
                                [al_cons(al_car(P2), V2) | [al_cons(al_car(P1), V1_1) | al_cons(al_cons(al_car(Params), V0_2), Clenv)]],
                                Ng3,
                                Flags,
                                Rt,
                                Cname,
                                D
                            );
                            false -> xae_eval_call_args_d(Desc, Args, Lenv, Genv, D)
                        end
                    end
                end
            end
        end
    end.

%% Directly evaluates up to four arguments for a plain or simple-typed same-environment closure.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_call_fn_direct_d(any(), any(), any(), any(), integer()) -> any().
xae_call_fn_direct_d(Fn, Args, Lenv, Genv, D) ->
    case (not al_truthy(functionp(Fn))) of
        true ->
            {values, _ArgVals, _Ng} = xae_eval_args_d(Args, Lenv, Genv, D),
            xae_raise("Not callable");
        false ->
            Desc = Fn(),
            case ((al_at(Desc, 0) =:= 'xae-clo') andalso
                (al_at(al_at(Desc, 4), 7) =:= al_at(Genv, 7)) andalso
                al_truthy(begin
                    Dc = case (al_len(Desc) > 13) of
                        true -> al_at(Desc, 13);
                        false -> -1
                    end,
                    case case al_truthy(fixnump(Dc)) of true -> (Dc < 0); false -> nil end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xae_caps_keeps_p(
                                case (al_len(Genv) > 18) of
                                    true -> al_at(Genv, 18);
                                    false -> 767
                                end,
                                Dc
                            )
                    end
                end)) of
                true ->
                    Fl = al_at(Desc, 11),
                    case (Fl =:= 0) of
                        true -> xae_call_plain_d(Desc, Args, Lenv, Genv, D);
                        false -> case ((Fl band -135) =:= 0) of
                            true -> xae_call_typed_d(Desc, Args, Lenv, Genv, D);
                            false -> xae_eval_call_args_d(Desc, Args, Lenv, Genv, D)
                        end
                    end;
                false -> xae_eval_call_args_d(Desc, Args, Lenv, Genv, D)
            end
    end.

%% Tail-applies builtins or interpreted closures, enforcing arity, runtime type guards, contracts, and typed TCO.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_apply_tail(Fn, ArgVals, Genv) ->
    xae_apply_tail_d(Fn, ArgVals, Genv, xae_genv_depth(Genv)).

%% Matches a fixed-length (list ...) pattern element-by-element against a runtime list value.
xae_match_list_elems(Pats, Val, Lenv, Genv) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> case (Val =:= nil orelse Val =:= []) of
            true -> al_cons(true, Lenv);
            false -> nil
        end;
        false -> case (not (is_list(Val) andalso Val =/= [])) of
            true -> nil;
            false -> R1 = xae_match_pat(al_car(Pats), al_car(Val), Lenv, Genv),
            case (R1 =:= nil orelse R1 =:= []) of
                true -> nil;
                false -> xae_match_list_elems(al_cdr(Pats), al_cdr(Val), al_cdr(R1), Genv)
            end
        end
    end.

%% Matches positional sub-patterns against vector or struct/ADT payload slots starting at a given index.
xae_match_vec_elems(Pats, Val, Idx, N, Lenv, Genv) ->
    case (Idx >= N) of
        true -> al_cons(true, Lenv);
        false ->
            R1 = xae_match_pat(al_car(Pats), al_at(Val, Idx), Lenv, Genv),
            case (R1 =:= nil orelse R1 =:= []) of
                true -> nil;
                false -> xae_match_vec_elems(al_cdr(Pats), Val, al_wrap((Idx + 1)), N, al_cdr(R1), Genv)
            end
    end.

%% Evaluates an (or ...) pattern left-to-right, returning bindings from the first matching alternative.
xae_match_or_pats(Pats, Val, Lenv, Genv) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> nil;
        false ->
            R1 = xae_match_pat(al_car(Pats), Val, Lenv, Genv),
            case al_truthy(R1) of
                true -> R1;
                false -> xae_match_or_pats(al_cdr(Pats), Val, Lenv, Genv)
            end
    end.

%% Looks up a struct descriptor in the registry with case-insensitive symbol fallback.
% -spec xae_struct_lookup(any(), xae_sym_map()) -> any().
xae_struct_lookup(S, Smap) ->
    case maps:get(S, Smap, nil) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case is_atom(S) of
                true -> maps:get(al_sym(string:lowercase(al_str(S))), Smap, nil);
                false -> nil
            end
    end.

%% Looks up an ADT variant descriptor (vtag . arity) in the registry under its dedicated __dvar: namespace.
% -spec xae_dvar_lookup(any(), xae_sym_map()) -> any().
xae_dvar_lookup(S, Smap) ->
    case is_atom(S) of
        true -> maps:get(al_sym(("__dvar:" ++ string:lowercase(al_str(S)))), Smap, nil);
        false -> nil
    end.

%% Tests whether a symbol names a registered ADT variant (stored under __dvar: so structs and variants never collide).
% -spec xae_is_adt_variant_sym_p(any(), xae_sym_map()) -> boolean().
xae_is_adt_variant_sym_p(S, Smap) ->
    (not al_null(xae_dvar_lookup(S, Smap))).

%% Determines whether a match form targets an ADT so exhaustiveness, wildcard, and t/else rules match AOT.
% -spec xae_is_adt_match_p(any(), xae_sym_map()) -> boolean().
xae_is_adt_match_p(Cls, Smap) ->
    case ((Cls =:= nil orelse Cls =:= []) orelse (not (is_list(Cls) andalso Cls =/= []))) of
        true -> nil;
        false ->
            Cl = al_car(Cls),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xae_is_adt_match_p(al_cdr(Cls), Smap);
                false ->
                    Pat = al_car(Cl),
                    case ((is_list(Pat) andalso Pat =/= []) andalso is_atom(al_car(Pat))) of
                        true -> case al_truthy(xae_is_adt_variant_sym_p(al_car(Pat), Smap)) of
                            true -> true;
                            false -> xae_is_adt_match_p(al_cdr(Cls), Smap)
                        end;
                        false -> case is_atom(Pat) of
                            true -> Sn = string:lowercase(al_str(Pat)),
                            case ((Sn =:= "_") orelse (Sn =:= "else") orelse (Sn =:= "t") orelse (Sn =:= "nil")) of
                                true -> xae_is_adt_match_p(al_cdr(Cls), Smap);
                                false -> case al_truthy(xae_is_adt_variant_sym_p(Pat, Smap)) of
                                    true -> true;
                                    false -> xae_is_adt_match_p(al_cdr(Cls), Smap)
                                end
                            end;
                            false -> xae_is_adt_match_p(al_cdr(Cls), Smap)
                        end
                    end
            end
    end.

%% Normalizes a bare top-level else clause head to the non-binding wildcard _ in every match and recv-match
%% (top-level t only in ADT matches), like the compiler; an else nested in a pattern is an ordinary variable.
xae_norm_top_pat(Pat, IsAdt) ->
    case (is_atom(Pat) andalso
        (not (Pat =:= nil orelse Pat =:= [])) andalso
        (string:lowercase(al_str(Pat)) =:= "else")) of
        true -> '_';
        false -> case (al_truthy(IsAdt) andalso (Pat =:= true)) of
            true -> '_';
            false -> Pat
        end
    end.

%% Finds the payload matching a constructor tag, keeping raw kinds distinct from plain vectors.
% local
% -spec xae_pattern_payload(any(), any(), integer(), xae_sym_map()) -> any().
xae_pattern_payload(Val, Tag, N, Smap) ->
    case (not al_truthy(xae_vecp(Val))) of
        true -> nil;
        false -> case is_atom(Tag) of
            true -> Rk = al_map_get_or(Smap, al_sym(("__raw_tag:" ++ al_str(Tag))), nil),
            Raw = xae_raw_struct_p(Val),
            Payload = case (Rk =:= nil orelse Rk =:= []) of
                true -> case al_truthy(Raw) of
                    true -> nil;
                    false -> Val
                end;
                false -> case (al_truthy(Raw) andalso (xae_raw_struct_rkind(Val) =:= Rk)) of
                    true -> xae_raw_struct_inner(Val);
                    false -> nil
                end
            end,
            case (al_truthy(Payload) andalso (al_len(Payload) =:= N) andalso (al_at(Payload, 0) =:= Tag)) of
                true -> Payload;
                false -> nil
            end;
            false -> case ((not al_truthy(xae_raw_struct_p(Val))) andalso
                (al_len(Val) =:= N) andalso
                (al_at(Val, 0) =:= Tag)) of
                true -> Val;
                false -> nil
            end
        end
    end.

%% Resolves an ADT or struct pattern and checks its arity before inspecting the scrutinee.
% local
xae_match_constructor(Hd, Pargs, Val, Lenv, Genv) ->
    Smap = xae_genv_structs(Genv),
    St = case xae_dvar_lookup(Hd, Smap) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xae_struct_lookup(Hd, Smap)
    end,
    case (St =:= nil orelse St =:= []) of
        true -> xae_raise(("match: unknown pattern head: " ++ al_str(Hd)));
        false -> case (not (xae_proper_list_len_loop(Pargs, 0) =:= al_cdr(St))) of
            true -> xae_raise(("match: wrong arity for struct " ++ al_str(Hd)));
            false -> N = al_wrap((al_cdr(St) + 1)),
            Payload = xae_pattern_payload(Val, al_car(St), N, Smap),
            case al_truthy(Payload) of
                true -> xae_match_vec_elems(Pargs, Payload, 1, N, Lenv, Genv);
                false -> nil
            end
        end
    end.

%% Matches a single pattern (literal, variable, wildcard, list, cons, vec, or, struct, ADT variant) against a value.
xae_match_pat(Pat, Val, Lenv, Genv) ->
    case (Pat =:= nil orelse Pat =:= []) of
        true -> case (Val =:= nil orelse Val =:= []) of
            true -> al_cons(true, Lenv);
            false -> nil
        end;
        false -> case (Pat =:= true) of
            true -> case (Val =:= true) of
                true -> al_cons(true, Lenv);
                false -> nil
            end;
            false -> case (is_number(Pat) orelse is_list(Pat)) of
                true -> case (Val =:= Pat) of
                    true -> al_cons(true, Lenv);
                    false -> nil
                end;
                false -> case is_atom(Pat) of
                    true -> case (Pat =:= '_') of
                        true -> al_cons(true, Lenv);
                        false -> case (Pat =:= nil) of
                            true -> case (Val =:= nil orelse Val =:= []) of
                                true -> al_cons(true, Lenv);
                                false -> nil
                            end;
                            false -> case (Pat =:= true) of
                                true -> case (Val =:= true) of
                                    true -> al_cons(true, Lenv);
                                    false -> nil
                                end;
                                false -> St = xae_dvar_lookup(Pat, xae_genv_structs(Genv)),
                                case (not (St =:= nil orelse St =:= [])) of
                                    true ->
                                        Vtag = al_car(St),
                                        Nf = al_cdr(St),
                                        case (not (Nf =:= 0)) of
                                            true -> xae_raise(("match: wrong arity for variant " ++ al_str(Pat)));
                                            false -> case (al_truthy(xae_plain_vec_p(Val)) andalso (al_len(Val) =:= 1) andalso (al_at(Val, 0) =:= Vtag)) of
                                                true -> al_cons(true, Lenv);
                                                false -> nil
                                            end
                                        end;
                                    false -> [true | al_cons(al_cons(Pat, Val), Lenv)]
                                end
                            end
                        end
                    end;
                    false -> case (not (is_list(Pat) andalso Pat =/= [])) of
                        true -> case al_truthy(xae_equal(Val, Pat)) of
                            true -> al_cons(true, Lenv);
                            false -> nil
                        end;
                        false -> Hd = al_car(Pat),
                        Pargs = al_cdr(Pat),
                        case (not is_atom(Hd)) of
                            true -> xae_raise("match: invalid pattern");
                            false -> case (Hd =:= quote) of
                                true -> case ((is_list(Pargs) andalso Pargs =/= []) andalso al_truthy(xae_equal(Val, al_car(Pargs)))) of
                                    true -> al_cons(true, Lenv);
                                    false -> nil
                                end;
                                false -> case (Hd =:= '__xa_vec_lit') of
                                    true -> case al_truthy(xae_equal(Val, al_apply(vec, Pargs))) of
                                        true -> al_cons(true, Lenv);
                                        false -> nil
                                    end;
                                    false -> case (Hd =:= list) of
                                        true -> xae_match_list_elems(Pargs, Val, Lenv, Genv);
                                        false -> case (Hd =:= cons) of
                                            true -> case (not ((is_list(Pargs) andalso Pargs =/= []) andalso
                                                al_pairp(al_cdr(Pargs)) andalso
                                                al_null(al_cdr(al_cdr(Pargs))))) of
                                                true -> xae_raise("match: cons pattern expects 2 args");
                                                false -> case (not (is_list(Val) andalso Val =/= [])) of
                                                    true -> nil;
                                                    false -> R1 = xae_match_pat(al_car(Pargs), al_car(Val), Lenv, Genv),
                                                    case (R1 =:= nil orelse R1 =:= []) of
                                                        true -> nil;
                                                        false -> xae_match_pat(al_car(al_cdr(Pargs)), al_cdr(Val), al_cdr(R1), Genv)
                                                    end
                                                end
                                            end;
                                            false -> case (Hd =:= vec) of
                                                true -> K = xae_proper_list_len_loop(Pargs, 0),
                                                case al_truthy(xae_vecp(Val)) of
                                                    true ->
                                                        Iv = xae_vec_unwrap(Val),
                                                        case (al_len(Iv) =:= K) of
                                                            true -> xae_match_vec_elems(Pargs, Iv, 0, K, Lenv, Genv);
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                                false -> case (Hd =:= 'or') of
                                                    true -> xae_match_or_pats(Pargs, Val, Lenv, Genv);
                                                    false -> case al_truthy(xae_t18_rec_pat_p(Pat)) of
                                                        true -> xae_t18_match_record(Pat, Val, Lenv, Genv);
                                                        false -> case al_truthy(xae_t18_ty_pat_p(Pat)) of
                                                            true -> xae_t18_match_type(Pat, Val, Lenv, Genv);
                                                            false -> xae_match_constructor(Hd, Pargs, Val, Lenv, Genv)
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

%% Checks a sequence of sub-patterns for duplicate bound variable names.
xae_pat_check_dups_list(Pats, Genv, Seen) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> Seen;
        false -> case (not (is_list(Pats) andalso Pats =/= [])) of
            true -> xae_raise("match: invalid pattern list");
            false -> xae_pat_check_dups_list(al_cdr(Pats), Genv, xae_pat_check_dups(al_car(Pats), Genv, Seen))
        end
    end.

%% Checks duplicate variables within each (or ...) alternative against the shared outer seen set.
xae_pat_check_dups_or(Pats, Genv, BaseSeen, MergedSeen) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> MergedSeen;
        false -> case (not (is_list(Pats) andalso Pats =/= [])) of
            true -> xae_raise("match: invalid or pattern");
            false -> Bseen = xae_pat_check_dups(al_car(Pats), Genv, BaseSeen),
            xae_pat_check_dups_or(al_cdr(Pats), Genv, BaseSeen, map_merge(MergedSeen, Bseen))
        end
    end.

%% Rejects duplicate pattern variable bindings within a match arm for compiler parity.
xae_pat_check_dups(Pat, Genv, Seen) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_list(Pat)) of
        true -> Seen;
        false -> case is_atom(Pat) of
            true -> case ((Pat =:= '_') orelse (Pat =:= nil) orelse (Pat =:= true)) of
                true -> Seen;
                false ->
                    St = xae_dvar_lookup(Pat, xae_genv_structs(Genv)),
                    case (not (St =:= nil orelse St =:= [])) of
                        true -> Seen;
                        false -> case maps:is_key(Pat, Seen) of
                            true -> xae_raise(("Match error: duplicate pattern variable " ++ al_str(Pat)));
                            false -> al_put(Seen, Pat, true)
                        end
                    end
            end;
            false -> case (not (is_list(Pat) andalso Pat =/= [])) of
                true -> Seen;
                false -> Hd = al_car(Pat),
                Pargs = al_cdr(Pat),
                case (not is_atom(Hd)) of
                    true -> xae_raise("match: invalid pattern");
                    false -> case ((Hd =:= quote) orelse (Hd =:= '__xa_vec_lit')) of
                        true -> case al_truthy(xae_case_proper_p(Pargs)) of
                            true -> Seen;
                            false -> xae_raise("match: invalid pattern list")
                        end;
                        false -> case (Hd =:= 'or') of
                            true -> xae_pat_check_dups_or(Pargs, Genv, Seen, Seen);
                            false -> case al_truthy(xae_t18_rec_pat_p(Pat)) of
                                true -> xae_t18_pat_dups_rec(Pat, Genv, Seen);
                                false -> case al_truthy(xae_t18_ty_pat_p(Pat)) of
                                    true -> xae_pat_check_dups(al_car(xae_t18_parse_ty_pat(Pat)), Genv, Seen);
                                    false -> xae_pat_check_dups_list(Pargs, Genv, Seen)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Collects the variables one or-pattern alternative binds (a nested or-pattern contributes its first
%% alternative), mirroring the compiler's binder-consistency rule.
xae_pat_or_vars(Pat, Genv, Acc) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_list(Pat)) of
        true -> Acc;
        false -> case is_atom(Pat) of
            true -> case ((Pat =:= '_') orelse (Pat =:= nil) orelse (Pat =:= true)) of
                true -> Acc;
                false ->
                    St = xae_dvar_lookup(Pat, xae_genv_structs(Genv)),
                    case (not (St =:= nil orelse St =:= [])) of
                        true -> Acc;
                        false -> al_put(Acc, Pat, true)
                    end
            end;
            false -> case ((not (is_list(Pat) andalso Pat =/= [])) orelse (not is_atom(al_car(Pat)))) of
                true -> Acc;
                false -> case ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit')) of
                    true -> Acc;
                    false -> case al_truthy(xae_t18_rec_pat_p(Pat)) of
                        true -> xae_t18_pat_or_vars_rec(Pat, Genv, Acc);
                        false -> case al_truthy(xae_t18_ty_pat_p(Pat)) of
                            true -> case al_pairp(al_cdr(Pat)) of
                                true -> xae_pat_or_vars(al_car(al_cdr(Pat)), Genv, Acc);
                                false -> Acc
                            end;
                            false -> case (al_car(Pat) =:= 'or') of
                                true -> case al_pairp(al_cdr(Pat)) of
                                    true -> xae_pat_or_vars(al_car(al_cdr(Pat)), Genv, Acc);
                                    false -> Acc
                                end;
                                false -> xae_pat_or_vars_list(al_cdr(Pat), Genv, Acc)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Folds xae-pat-or-vars over the sub-patterns of a compound pattern.
xae_pat_or_vars_list(Pats, Genv, Acc) ->
    case (is_list(Pats) andalso Pats =/= []) of
        true -> xae_pat_or_vars_list(al_cdr(Pats), Genv, xae_pat_or_vars(al_car(Pats), Genv, Acc));
        false -> Acc
    end.

%% Tests whether every key of a variable list is present in a variable map.
xae_var_keys_in_p(Ks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Ks), M) of
            true -> xae_var_keys_in_p(al_cdr(Ks), M);
            false -> nil
        end
    end.

%% Rejects an or-pattern alternative whose bound variables differ from the first alternative's.
xae_pat_check_or_alts(Alts, Genv, Ref) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> true;
        false ->
            Vs = xae_pat_or_vars(al_car(Alts), Genv, #{}),
            case ((al_len(Vs) =:= al_len(Ref)) andalso al_truthy(xae_var_keys_in_p(maps:keys(Vs), Ref))) of
                true -> xae_pat_check_or_alts(al_cdr(Alts), Genv, Ref);
                false -> xae_raise("Match error: or-pattern alternatives must bind identical variables")
            end
    end.

%% Validates every or-pattern nested anywhere in a match pattern (non-empty proper list, identical binders),
%% raising the compiler's diagnostics.
xae_pat_check_ors(Pat, Genv) ->
    case ((not (is_list(Pat) andalso Pat =/= [])) orelse (not is_atom(al_car(Pat)))) of
        true -> true;
        false -> case ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit')) of
            true -> true;
            false -> case al_truthy(xae_t18_ty_pat_p(Pat)) of
                true -> case al_pairp(al_cdr(Pat)) of
                    true -> xae_pat_check_ors(al_car(al_cdr(Pat)), Genv);
                    false -> true
                end;
                false -> case al_truthy(xae_t18_rec_pat_p(Pat)) of
                    true -> xae_pat_check_ors_list(al_cdr(xae_t18_rec_extract_items(al_cdr(Pat), nil, nil)), Genv);
                    false -> case (al_car(Pat) =:= 'or') of
                        true ->
                            case (al_null(al_cdr(Pat)) orelse (xae_proper_list_len_loop(al_cdr(Pat), 0) < 0)) of
                                true -> xae_raise("Match error: invalid or-pattern");
                                false -> xae_pat_check_or_alts(al_cdr(al_cdr(Pat)), Genv, xae_pat_or_vars(al_car(al_cdr(Pat)), Genv, #{}))
                            end;
                        false -> true
                    end,
                    xae_pat_check_ors_list(al_cdr(Pat), Genv)
                end
            end
        end
    end.

%% Applies xae-pat-check-ors to each sub-pattern of a compound pattern.
xae_pat_check_ors_list(Pats, Genv) ->
    case (is_list(Pats) andalso Pats =/= []) of
        true ->
            xae_pat_check_ors(al_car(Pats), Genv),
            xae_pat_check_ors_list(al_cdr(Pats), Genv);
        false -> true
    end.

%% Parses a match clause into #(pat has-guard guard-expr body-forms), validating optional :when guards.
xae_split_match_clause(Cl) ->
    case ((not (is_list(Cl) andalso Cl =/= [])) orelse (xae_proper_list_len_loop(Cl, 0) < 0)) of
        true -> xae_raise("Match error: invalid match clause");
        false ->
            Pat = al_car(Cl),
            Crest = al_cdr(Cl),
            case ((is_list(Crest) andalso Crest =/= []) andalso
                is_atom(al_car(Crest)) andalso
                (string:lowercase(al_str(al_car(Crest))) =:= ":when")) of
                true ->
                    case (not al_pairp(al_cdr(Crest))) of
                        true -> xae_raise("Match error: :when expects guard expression");
                        false -> case (not al_pairp(al_cdr(al_cdr(Crest)))) of
                            true -> xae_raise("Match error: missing body after :when guard");
                            false -> al_vec([Pat, true, al_car(al_cdr(Crest)), al_cdr(al_cdr(Crest))])
                        end
                    end;
                false -> al_vec([Pat, nil, true, Crest])
            end
    end.

%% Validates all match arms up front for syntax, duplicate binders, T18 patterns, and unreachable arms after ADT wildcards.
xae_validate_match_clauses(Cls, Genv, IsAdt, Tpset) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> true;
        false -> case (not (is_list(Cls) andalso Cls =/= [])) of
            true -> xae_raise("Malformed match clauses");
            false -> Sc = xae_split_match_clause(al_car(Cls)),
            Pat = al_at(Sc, 0),
            Npat = xae_norm_top_pat(Pat, (IsAdt =:= true)),
            xae_pat_check_dups(Npat, Genv, #{}),
            xae_pat_check_ors(Npat, Genv),
            xae_t18_validate_pat_rt(Npat, xae_genv_structs(Genv), Tpset, nil),
            case ((IsAdt =:= true) andalso
                (not al_truthy(al_at(Sc, 1))) andalso
                (Npat =:= '_') andalso
                al_pairp(al_cdr(Cls))) of
                true -> xae_raise("Match error: unreachable arm after wildcard");
                false -> xae_validate_match_clauses(al_cdr(Cls), Genv, IsAdt, Tpset)
            end
        end
    end.

%% Evaluates match arms in order with explicit unboxed depth `d`, preserving tail-call optimization for arm bodies.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_match_clauses_d(any(), any(), any(), any(), any(), integer()) -> any().
xae_eval_match_clauses_d(Scrut, Cls, Lenv, Genv, IsAdt, D) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> case al_truthy(IsAdt) of
            true -> xae_raise_nonl("Match failure");
            false -> {values, nil, Genv}
        end;
        false -> case (not (is_list(Cls) andalso Cls =/= [])) of
            true -> xae_raise("Malformed match clauses");
            false -> Sc = xae_split_match_clause(al_car(Cls)),
            Pat = al_at(Sc, 0),
            Hasg = al_at(Sc, 1),
            Guard = al_at(Sc, 2),
            Body = al_at(Sc, 3),
            Res = xae_match_pat(xae_norm_top_pat(Pat, (IsAdt =:= true)), Scrut, Lenv, Genv),
            case (Res =:= nil orelse Res =:= []) of
                true -> xae_eval_match_clauses_d(Scrut, al_cdr(Cls), Lenv, Genv, IsAdt, D);
                false -> {values, Alenv, Ng0} = xae_t18_finish_arm_d(al_cdr(Res), Lenv, Genv, D),
                Mg = case ((xae_genv_hot_redef(Ng0) =:= 0) andalso al_truthy(xae_lenv_has_hot_bi_p(Alenv, Lenv))) of
                    true -> al_put(Ng0, 16, 1);
                    false -> Ng0
                end,
                case (not al_truthy(Hasg)) of
                    true ->
                        case (Body =:= nil orelse Body =:= []) of
                            true -> {values, nil, Mg};
                            false -> xae_eval_seq_d(Body, Alenv, Mg, D)
                        end;
                    false ->
                        {values, Gv, Ng} = xae_eval_nt_d(Guard, Alenv, Mg, D),
                        case al_truthy(Gv) of
                            true ->
                                case (Body =:= nil orelse Body =:= []) of
                                    true -> {values, nil, Ng};
                                    false -> xae_eval_seq_d(Body, Alenv, Ng, D)
                                end;
                            false -> xae_eval_match_clauses_d(Scrut, al_cdr(Cls), Lenv, Ng, IsAdt, D)
                        end
                end
            end
        end
    end.

%% Recognizes built-in Alien type names and reserved keywords that cannot be used as generic type parameters.
xae_known_type_sym_p(Sym) ->
    case (not is_atom(Sym)) of
        true -> nil;
        false ->
            S = string:lowercase(al_str(Sym)),
            ((S =:= "i64") orelse
                (S =:= "int") orelse
                (S =:= "fixnum") orelse
                (S =:= "num") orelse
                (S =:= "number") orelse
                (S =:= "f64") orelse
                (S =:= "float") orelse
                (S =:= "bool") orelse
                (S =:= "boolean") orelse
                (S =:= "str") orelse
                (S =:= "string") orelse
                (S =:= "sym") orelse
                (S =:= "symbol") orelse
                (S =:= "slice") orelse
                (S =:= "strbuf") orelse
                (S =:= "f64-vec") orelse
                (S =:= "i64-vec") orelse
                (S =:= "f32-vec") orelse
                (S =:= "i32-vec") orelse
                (S =:= "u8-vec") orelse
                (S =:= "vec") orelse
                (S =:= "vector") orelse
                (S =:= "pvec") orelse
                (S =:= "map") orelse
                (S =:= "record") orelse
                (S =:= "pid") orelse
                (S =:= "any") orelse
                (S =:= "t") orelse
                (S =:= "nil") orelse
                (S =:= "_") orelse
                (S =:= "list") orelse
                (S =:= "pair") orelse
                (S =:= "fn") orelse
                (S =:= "function") orelse
                (S =:= "values") orelse
                (S =:= "future") orelse
                (S =:= "tuple") orelse
                (S =:= "?") orelse
                (S =:= "struct") orelse
                (S =:= "dyn") orelse
                (S =:= "data") orelse
                (S =:= "type") orelse
                (S =:= "module") orelse
                (S =:= "import"))
    end.

%% Recognizes built-in atomic type names valid bare in type positions (excluding declaration keywords and non-atomic ctors).
xae_atomic_type_sym_p(Sym) ->
    case (not is_atom(Sym)) of
        true -> nil;
        false ->
            S = string:lowercase(al_str(Sym)),
            ((S =:= "i64") orelse
                (S =:= "int") orelse
                (S =:= "fixnum") orelse
                (S =:= "num") orelse
                (S =:= "number") orelse
                (S =:= "f64") orelse
                (S =:= "float") orelse
                (S =:= "bool") orelse
                (S =:= "boolean") orelse
                (S =:= "str") orelse
                (S =:= "string") orelse
                (S =:= "sym") orelse
                (S =:= "symbol") orelse
                (S =:= "slice") orelse
                (S =:= "f64-vec") orelse
                (S =:= "i64-vec") orelse
                (S =:= "f32-vec") orelse
                (S =:= "i32-vec") orelse
                (S =:= "u8-vec") orelse
                (S =:= "vec") orelse
                (S =:= "vector") orelse
                (S =:= "pvec") orelse
                (S =:= "map") orelse
                (S =:= "pid") orelse
                (S =:= "any") orelse
                (S =:= "t") orelse
                (S =:= "nil") orelse
                (S =:= "_") orelse
                (S =:= "list") orelse
                (S =:= "pair") orelse
                (S =:= "fn") orelse
                (S =:= "function") orelse
                (S =:= "future") orelse
                (S =:= "strbuf"))
    end.

%% Built-in type names a user declaration (a trait, a trait constraint or a `(type ...)` alias) may not take.
%% `num` / `number` became builtin types in Wave-T11, but the compiler deliberately keeps them out of its reserved
%% list (`xa-numeric-type-name-p`), so any declaration may shadow them and a pre-existing `(trait (Num a) ...)` or
%% `(type num i64)` keeps working in `alien-eval` exactly as it does natively.
% -spec xae_user_type_name_clash_p(any()) -> boolean().
xae_user_type_name_clash_p(Sym) ->
    case al_truthy(xae_known_type_sym_p(Sym)) of
        true ->
            begin
                S = string:lowercase(al_str(Sym)),
                (not ((S =:= "num") orelse (S =:= "number")))
            end;
        false -> nil
    end.

%% Lists the container base types eligible for ! uniqueness/FBIP annotations.
xae_type_fbip_base_p(S) ->
    ((S =:= "vec") orelse
        (S =:= "map") orelse
        (S =:= "record") orelse
        (S =:= "strbuf") orelse
        (S =:= "i64-vec") orelse
        (S =:= "f64-vec") orelse
        (S =:= "f32-vec") orelse
        (S =:= "i32-vec") orelse
        (S =:= "u8-vec")).

%% Tests whether a symbol starts with '!' (used for capability and uniqueness type annotations).
xae_sym_bang_p(X) ->
    case is_atom(X) of
        true ->
            begin
                S = al_str(X),
                ((al_len(S) > 0) andalso (al_at(S, 0) =:= 33))
            end;
        false -> nil
    end.

%% Checks whether a surface type expression carries a top-level !-prefixed uniqueness annotation.
% -spec xae_type_has_top_bang_p(any()) -> boolean().
xae_type_has_top_bang_p(Texpr) ->
    case xae_sym_bang_p(Texpr) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(Texpr) andalso Texpr =/= []) of
                true ->
                    xae_sym_bang_p(al_car(Texpr));
                false -> nil
            end
    end.

%% Checks whether a symbol has the syntactic shape of a single !cap/!e/!pure effect atom (length >= 2).
% -spec xae_fn_eff_sym_shape_p(any()) -> boolean().
xae_fn_eff_sym_shape_p(X) ->
    case is_atom(X) of
        true ->
            begin
                S = al_str(X),
                ((al_len(S) >= 2) andalso (al_at(S, 0) =:= 33))
            end;
        false -> nil
    end.

%% Checks whether a non-empty list is a proper list of !-prefixed effect symbols.
% -spec xae_fn_eff_list_shape_p(any()) -> boolean().
xae_fn_eff_list_shape_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso al_truthy(xae_fn_eff_sym_shape_p(al_car(Xs)))) of
            true -> xae_fn_eff_list_shape_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Checks whether an optional third argument to (fn (A ...) R eff) has valid effect clause syntax.
% -spec xae_fn_eff_shape_p(any()) -> boolean().
xae_fn_eff_shape_p(Eff) ->
    case (Eff =:= nil orelse Eff =:= []) of
        true -> true;
        false -> case al_truthy(xae_fn_eff_sym_shape_p(Eff)) of
            true -> true;
            false -> case (is_list(Eff) andalso Eff =/= []) of
                true -> xae_fn_eff_list_shape_p(Eff);
                false -> nil
            end
        end
    end.

%% Raises a Type error when a (fn (A ...) R eff) effect clause fails basic syntactic shape validation.
xae_validate_fn_eff_shape(Eff) ->
    case al_truthy(xae_fn_eff_shape_p(Eff)) of
        true -> true;
        false -> xae_raise(("Type error: invalid fn effect specifier " ++ xae_format_sexp(Eff)))
    end.

%% Validates every effect symbol inside a (fn (A ...) R (!cap1 !e ...)) effect list against builtin caps and effset.
xae_validate_fn_eff_list(Xs, Effset) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> xae_raise("Type error: invalid fn effect list");
            false -> C = al_car(Xs),
            case (not al_truthy(xae_fn_eff_sym_shape_p(C))) of
                true -> xae_raise(("Type error: invalid fn effect specifier " ++ xae_format_sexp(C)));
                false ->
                    Low = string:lowercase(al_str(C)),
                    Base = al_sub(Low, 1, al_len(Low)),
                    case (al_truthy(xae_cap_name_valid_p(Base)) orelse maps:is_key(Low, Effset)) of
                        true -> xae_validate_fn_eff_list(al_cdr(Xs), Effset);
                        false -> xae_raise(("Type error: unknown effect " ++ Low))
                    end
            end
        end
    end.

%% Validates a (fn (A ...) R eff) effect clause: (), !pure, a single !cap/declared !e, or a proper list of !cap/declared !e.
xae_validate_fn_eff(Eff, Effset) ->
    case (Eff =:= nil orelse Eff =:= []) of
        true -> true;
        false -> case is_atom(Eff) of
            true -> case (not al_truthy(xae_fn_eff_sym_shape_p(Eff))) of
                true -> xae_raise(("Type error: invalid fn effect specifier " ++ xae_format_sexp(Eff)));
                false ->
                    Low = string:lowercase(al_str(Eff)),
                    Base = al_sub(Low, 1, al_len(Low)),
                    case ((Base =:= "pure") orelse al_truthy(xae_cap_name_valid_p(Base)) orelse maps:is_key(Low, Effset)) of
                        true -> true;
                        false -> xae_raise(("Type error: unknown effect " ++ Low))
                    end
            end;
            false -> case (is_list(Eff) andalso Eff =/= []) of
                true -> xae_validate_fn_eff_list(Eff, Effset);
                false -> xae_raise(("Type error: invalid fn effect specifier " ++ xae_format_sexp(Eff)))
            end
        end
    end.

%% Validates a !-prefixed uniqueness type annotation and returns its lowercase base container name.
xae_check_bang_type(Typ) ->
    S = case is_list(Typ) of
        true -> Typ;
        false -> al_str(Typ)
    end,
    Base = case (al_len(S) > 1) of
        true -> string:lowercase(al_sub(S, 1, al_len(S)));
        false -> ""
    end,
    case al_truthy(xae_type_fbip_base_p(Base)) of
        true -> Base;
        false -> xae_raise("Uniqueness annotation ! only supported on vec/map/i64-vec/f64-vec/f32-vec/i32-vec/u8-vec")
    end.

%% Validates every type expression element in a proper type argument list with the given allow-bang policy (disallowing (values ...)).
xae_validate_type_expr_list(Xs, AllowBang) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xae_validate_type_expr_bangs_in(al_car(Xs), AllowBang, nil),
            xae_validate_type_expr_list(al_cdr(Xs), AllowBang);
            false -> xae_raise("Type error: malformed type argument list")
        end
    end.

%% Validates !-uniqueness annotations (disallowing nested !), return-only (values ...), container arities, and non-type/reserved/wildcard args.
xae_validate_type_expr_bangs_in(Texpr, AllowBang, AllowVal) ->
    case (Texpr =:= nil orelse Texpr =:= []) of
        true -> case (AllowBang =:= true) of
            true -> true;
            false -> xae_raise("Type error: invalid type argument nil")
        end;
        false -> case is_atom(Texpr) of
            true -> S = string:lowercase(al_str(Texpr)),
            case al_truthy(xae_sym_bang_p(Texpr)) of
                true -> case (AllowBang =:= true) of
                    true ->
                        xae_check_bang_type(Texpr),
                        true;
                    false -> xae_raise("Type error: uniqueness annotation ! is only allowed at top level")
                end;
                false -> case ((S =:= "?") orelse (S =:= "tuple") orelse (S =:= "dyn")) of
                    true -> xae_raise(("Type error: invalid type expression " ++ S));
                    false -> case (not (AllowBang =:= true)) of
                        true -> case ((S =:= "values") orelse
                            (S =:= "struct") orelse
                            (S =:= "data") orelse
                            (S =:= "type") orelse
                            (S =:= "module") orelse
                            (S =:= "import") orelse
                            (S =:= "_") orelse
                            (S =:= "nil") orelse
                            (S =:= "t")) of
                            true -> xae_raise(("Type error: invalid type argument " ++ S));
                            false -> true
                        end;
                        false -> true
                    end
                end
            end;
            false -> case (is_list(Texpr) andalso Texpr =/= []) of
                true -> case (is_atom(al_car(Texpr)) andalso
                    (not al_null(al_car(Texpr))) andalso
                    (xae_proper_list_len_loop(Texpr, 0) >= 0)) of
                    true ->
                        Hd = al_car(Texpr),
                        Args = al_cdr(Texpr),
                        Isb = xae_sym_bang_p(Hd),
                        S_1 = case al_truthy(Isb) of
                            true -> xae_check_bang_type(Hd);
                            false -> string:lowercase(al_str(Hd))
                        end,
                        N = xae_proper_list_len_loop(Args, 0),
                        case al_truthy(xae_t12_quote_type_p(Texpr)) of
                            true -> xae_t12_chk_singleton(Texpr),
                            true;
                            false -> case al_truthy(xae_t12_refine_shape_p(Texpr)) of
                                true -> xae_validate_type_expr_bangs_in(al_car(Texpr), nil, nil);
                                false -> case (al_truthy(Isb) andalso (not (AllowBang =:= true))) of
                                    true -> xae_raise("Type error: uniqueness annotation ! is only allowed at top level");
                                    false -> case (al_truthy(Isb) andalso (S_1 =:= "vec")) of
                                        true -> case (N =:= 1) of
                                            true -> xae_validate_type_expr_list(Args, nil);
                                            false -> case al_truthy(xae_vec_len_form_p(Args, N, "!vec")) of
                                                true -> xae_validate_type_expr_bangs_in(al_car(Args), nil, nil);
                                                false -> xae_raise("Type error: !vec expects 1 type argument")
                                            end
                                        end;
                                        false -> case (al_truthy(Isb) andalso (S_1 =:= "map")) of
                                            true -> case (not (N =:= 2)) of
                                                true -> xae_raise("Type error: !map expects 2 type arguments");
                                                false -> xae_validate_type_expr_list(Args, nil)
                                            end;
                                            false -> case (al_truthy(Isb) andalso al_truthy(xae_typed_vec_head_p(S_1))) of
                                                true -> case al_truthy(xae_typed_vec_len_form_p(Args, N, ("!" ++ S_1))) of
                                                    true -> true;
                                                    false -> xae_raise(("Type error: uniqueness annotation !" ++ S_1 ++ " cannot be parameterized"))
                                                end;
                                                false -> case al_truthy(Isb) of
                                                    true -> xae_raise(("Type error: uniqueness annotation !" ++ S_1 ++ " cannot be parameterized"));
                                                    false -> case (S_1 =:= "vec") of
                                                        true -> case (N =:= 1) of
                                                            true -> xae_validate_type_expr_list(Args, nil);
                                                            false -> case al_truthy(xae_vec_len_form_p(Args, N, "vec")) of
                                                                true -> xae_validate_type_expr_bangs_in(al_car(Args), nil, nil);
                                                                false -> xae_raise("Type error: vec expects 1 type argument")
                                                            end
                                                        end;
                                                        false -> case al_truthy(xae_typed_vec_head_p(S_1)) of
                                                            true -> case al_truthy(xae_typed_vec_len_form_p(Args, N, S_1)) of
                                                                true -> true;
                                                                false -> xae_raise(("Type error: type " ++ S_1 ++ " expects 0 type arguments, got " ++ al_str(N)))
                                                            end;
                                                            false -> case ((S_1 =:= "list") orelse (S_1 =:= "pvec") orelse (S_1 =:= "?") orelse (S_1 =:= "future")) of
                                                                true -> case (not (N =:= 1)) of
                                                                    true -> xae_raise(("Type error: " ++ S_1 ++ " expects 1 type argument"));
                                                                    false -> xae_validate_type_expr_list(Args, nil)
                                                                end;
                                                                false -> case ((S_1 =:= "map") orelse (S_1 =:= "pair")) of
                                                                    true -> case (not (N =:= 2)) of
                                                                        true -> xae_raise(("Type error: " ++ S_1 ++ " expects 2 type arguments"));
                                                                        false -> xae_validate_type_expr_list(Args, nil)
                                                                    end;
                                                                    false -> case (S_1 =:= "pid") of
                                                                        true -> case (not (N =:= 1)) of
                                                                            true -> xae_raise("Type error: pid expects 1 type argument");
                                                                            false -> xae_validate_type_expr_list(Args, nil)
                                                                        end;
                                                                        false -> case (S_1 =:= "or") of
                                                                            true -> case (N < 2) of
                                                                                true -> xae_raise("Type error: or expects at least 2 type arguments");
                                                                                false -> case (not al_truthy(xae_union_has_nonnil_p(Args))) of
                                                                                    true -> xae_raise("Type error: union type or cannot contain only nil");
                                                                                    false -> xae_validate_union_members_shape(Args)
                                                                                end
                                                                            end;
                                                                            false -> case (S_1 =:= "values") of
                                                                                true -> case (not al_truthy(AllowVal)) of
                                                                                    true -> xae_raise(("Type error: (values ...) is only allowed as a return type, got " ++ xae_format_sexp(Texpr)));
                                                                                    false -> case (N < 1) of
                                                                                        true -> xae_raise("Type error: values expects at least 1 type argument");
                                                                                        false -> xae_validate_type_expr_list(Args, nil)
                                                                                    end
                                                                                end;
                                                                                false -> case (S_1 =:= "tuple") of
                                                                                    true -> case (N < 1) of
                                                                                        true -> xae_raise("Type error: tuple expects at least 1 type argument");
                                                                                        false -> xae_validate_type_expr_list(Args, nil)
                                                                                    end;
                                                                                    false -> case (S_1 =:= "struct") of
                                                                                        true -> case ((not (N =:= 1)) orelse (not is_atom(al_car(Args))) orelse al_null(al_car(Args))) of
                                                                                            true -> xae_raise("Type error: invalid struct type specifier");
                                                                                            false -> true
                                                                                        end;
                                                                                        false -> case (S_1 =:= "dyn") of
                                                                                            true -> xae_t18b_validate_dyn_bangs(Texpr, Args);
                                                                                            false -> case ((S_1 =:= "fn") orelse (S_1 =:= "function")) of
                                                                                                true -> case (((not (N =:= 2)) andalso (not (N =:= 3))) orelse
                                                                                                    (xae_proper_list_len_loop(al_car(Args), 0) < 0)) of
                                                                                                    true -> xae_raise(("Type error: invalid " ++ S_1 ++ " type specifier"));
                                                                                                    false ->
                                                                                                        xae_validate_type_expr_list(al_car(Args), nil),
                                                                                                        xae_validate_type_expr_bangs_in(al_car(al_cdr(Args)), nil, true),
                                                                                                        case (N =:= 3) of
                                                                                                            true -> xae_validate_fn_eff_shape(al_nth(2, Args));
                                                                                                            false -> true
                                                                                                        end
                                                                                                end;
                                                                                                false -> xae_validate_targ_list_shape(Args)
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
                        end;
                    false -> xae_raise(("Type error: invalid type expression " ++ xae_format_sexp(Texpr)))
                end;
                false -> case (AllowBang =:= true) of
                    true -> xae_raise(("Type error: invalid type expression " ++ xae_format_sexp(Texpr)));
                    false -> xae_raise(("Type error: invalid type argument " ++ xae_format_sexp(Texpr)))
                end
            end
        end
    end.

%% Top-level entry validating !-uniqueness annotations, non-return (values ...) bans, and container type arguments.
xae_validate_type_expr_bangs(Texpr) ->
    xae_validate_type_expr_bangs_in(Texpr, true, nil).

%% Recognizes built-in parameterized type constructors (vec, pvec, list, map, pair, values, fn, function, struct, ?, tuple, future, pid, or).
xae_builtin_type_ctor_p(S) ->
    ((S =:= "vec") orelse
        (S =:= "pvec") orelse
        (S =:= "list") orelse
        (S =:= "map") orelse
        (S =:= "pair") orelse
        (S =:= "values") orelse
        (S =:= "fn") orelse
        (S =:= "function") orelse
        (S =:= "struct") orelse
        (S =:= "dyn") orelse
        (S =:= "?") orelse
        (S =:= "tuple") orelse
        (S =:= "future") orelse
        (S =:= "pid") orelse
        (S =:= "or")).

%% Largest element count a length-indexed vector type may declare, matching the compiler's static bound.
% -spec xae_vec_len_max() -> integer().
xae_vec_len_max() ->
    1048576.

%% Classifies a length-index argument of (vec T N) / (f64-vec N): t for a usable index (an in-range integer or a
%% Wave-T12 length variable), nil when the argument is not an index at all (so the caller reports its own arity
%% error), and a range error for an out-of-bounds integer.
% -spec xae_vec_len_index_p(any(), string()) -> boolean().
xae_vec_len_index_p(X, Disp) ->
    case al_truthy(xae_t21_f64_lit_p(X)) of
        true -> nil;
        false -> case (is_list(X) andalso X =/= []) of
            true -> xae_t21_parse_data(X, nil),
            true;
            false -> case al_truthy(xae_t12_len_sym_p(X)) of
                true -> true;
                false -> case ((not is_number(X)) orelse is_float(X)) of
                    true -> nil;
                    false -> case ((X >= 0) andalso (X =< xae_vec_len_max())) of
                        true -> true;
                        false -> xae_raise(("Type error: " ++ Disp ++ " length index " ++ al_str(X) ++ " is out of range 0.." ++ al_str(xae_vec_len_max())))
                    end
                end
            end
        end
    end.

%% Non-raising length-index predicate used by the shape-only type recognizers that must never abort a disambiguation.
% -spec xae_vec_len_ok_p(any()) -> boolean().
xae_vec_len_ok_p(X) ->
    case xae_t12_len_sym_p(X) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xae_t21_len_shape_p(X) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    (is_number(X) andalso (not is_float(X)) andalso (X >= 0) andalso (X =< xae_vec_len_max()))
            end
    end.

%% Recognizes the five unboxed typed-array heads that accept a length index, e.g. (f64-vec 4).
% -spec xae_typed_vec_head_p(string()) -> boolean().
xae_typed_vec_head_p(S) ->
    ((S =:= "f64-vec") orelse
        (S =:= "i64-vec") orelse
        (S =:= "f32-vec") orelse
        (S =:= "i32-vec") orelse
        (S =:= "u8-vec")).

%% Runtime descriptor prefix of a length-indexed typed array, keyed by its unbanged head name.
% -spec xae_typed_vec_pfx(string()) -> string().
xae_typed_vec_pfx(S) ->
    case (S =:= "f64-vec") of
        true -> "f64vn:";
        false -> case (S =:= "i64-vec") of
            true -> "i64vn:";
            false -> case (S =:= "f32-vec") of
                true -> "f32vn:";
                false -> case (S =:= "i32-vec") of
                    true -> "i32vn:";
                    false -> "u8vn:"
                end
            end
        end
    end.

%% True for a (vec T N) / (!vec T N) argument list, raising on an out-of-range integer index.
% -spec xae_vec_len_form_p(any(), integer(), string()) -> boolean().
xae_vec_len_form_p(Args, N, Disp) ->
    case (N =:= 2) of true -> xae_vec_len_index_p(al_car(al_cdr(Args)), Disp); false -> nil end.

%% True for a (f64-vec N) .. (u8-vec N) argument list, raising on an out-of-range integer index.
% -spec xae_typed_vec_len_form_p(any(), integer(), string()) -> boolean().
xae_typed_vec_len_form_p(Args, N, Disp) ->
    case (N =:= 1) of true -> xae_vec_len_index_p(al_car(Args), Disp); false -> nil end.

%% Recognizes a single !-prefixed symbol that names an effect rather than a uniqueness annotation, so it can be told
%% apart from `!vec`/`!map` container sigils wherever an effect argument is legal.
% -spec xae_eff_sym_shape_p(any()) -> boolean().
xae_eff_sym_shape_p(X) ->
    case al_truthy(xae_sym_bang_p(X)) of
        true ->
            begin
                Base = xae_unbang_type_str(X),
                ((al_len(Base) > 0) andalso (not al_truthy(xae_type_fbip_base_p(Base))))
            end;
        false -> nil
    end.

%% True when every element of a proper list `xs` is a non-`!pure` effect symbol (shape of `(!io !actors)`).
% -spec xae_eff_list_elems_shape_p(any()) -> boolean().
xae_eff_list_elems_shape_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> H = al_car(Xs),
            case al_truthy(xae_eff_sym_shape_p(H)) of
                true ->
                    case (not (xae_unbang_type_str(H) =:= "pure")) of
                        true ->
                            xae_eff_list_elems_shape_p(al_cdr(Xs));
                        false -> nil
                    end;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Recognizes an effect type argument shape: a single `!`-effect symbol or a non-empty list `(!io !actors)`.
% -spec xae_eff_arg_shape_p(any()) -> boolean().
xae_eff_arg_shape_p(X) ->
    case xae_eff_sym_shape_p(X) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(X) andalso X =/= []) of true -> xae_eff_list_elems_shape_p(X); false -> nil end
    end.

%% Validates every element of an effect-list type argument against concrete capabilities and enclosing effect params.
% -spec xae_eff_list_type_arg_p(any(), any()) -> boolean().
xae_eff_list_type_arg_p(Xs, Effset) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> Low = string:lowercase(al_str(al_car(Xs))),
            Base = al_sub(Low, 1, al_len(Low)),
            case (al_truthy(xae_cap_name_valid_p(Base)) orelse maps:is_key(Low, Effset)) of
                true ->
                    xae_eff_list_type_arg_p(al_cdr(Xs), Effset);
                false -> nil
            end;
            false -> nil
        end
    end.

%% True for a non-empty proper list of effect symbols such as `(!io !fs)` or `(!io !e)` (shape only).
% -spec xae_eff_list_shape_p(any()) -> boolean().
xae_eff_list_shape_p(X) ->
    case (is_list(X) andalso X =/= []) of true -> xae_eff_list_elems_shape_p(X); false -> nil end.

%% True when a lowercased parameter string from a declaration header is an `!e` effect parameter.
% -spec xae_tparam_is_eff_p(string()) -> boolean().
xae_tparam_is_eff_p(S) ->
    ((al_len(S) > 1) andalso (al_at(S, 0) =:= 33)).

%% Accepts an effect type argument (`(Router !io)`, `(Router !pure)`, `(Router !e)`, or `(Router (!io !fs))`):
%% a concrete capability, `!pure`, a declared effect parameter, or a non-empty list of capabilities/effect vars.
% -spec xae_eff_type_arg_p(any(), any()) -> boolean().
xae_eff_type_arg_p(X, Effset) ->
    case al_truthy(xae_eff_sym_shape_p(X)) of
        true -> Low = string:lowercase(al_str(X)),
        Base = al_sub(Low, 1, al_len(Low)),
        case (Base =:= "pure") of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case xae_cap_name_valid_p(Base) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        maps:is_key(Low, Effset)
                end
        end;
        false -> case ((is_list(X) andalso X =/= []) andalso al_truthy(xae_eff_list_elems_shape_p(X))) of
            true -> xae_eff_list_type_arg_p(X, Effset);
            false -> nil
        end
    end.

%% Validates one positional argument of a user-declared parameterized type against its formal parameter kind.
%% Effect slots of a type alias are checked lazily, as the compiler's alias expander does: an argument is validated
%% only where the expanded body uses it (an unused `(Phantom i64)` is accepted, while `(Handler i64)` fails once the
%% expansion substitutes `i64` into its `fn` effect clause). Effect slots of a nominal struct/data accept one effect
%% symbol or a non-empty effect list, and value slots reject every effect argument.
% -spec xae_validate_targ_pos(any(), any(), any(), string(), any(), any(), any()) -> any().
xae_validate_targ_pos(X, Fp, IsAlias, Tname, Smap, Tpset, Effset) ->
    case (Fp =:= nil orelse Fp =:= []) of
        true -> case al_truthy(xae_eff_arg_shape_p(X)) of
            true ->
                case al_truthy(xae_eff_type_arg_p(X, Effset)) of
                    true -> true;
                    false -> xae_raise(("Type error: unknown effect " ++ string:lowercase(al_str(X))))
                end;
            false -> xae_validate_type_expr(X, Smap, Tpset, Effset, true, nil)
        end;
        false -> case al_truthy(xae_tparam_is_eff_p(Fp)) of
            true -> case al_truthy(IsAlias) of
                true -> true;
                false -> case (X =:= nil orelse X =:= []) of
                    true -> xae_raise("Type error: invalid type argument nil");
                    false -> case al_truthy(xae_eff_arg_shape_p(X)) of
                        true -> case al_truthy(xae_eff_type_arg_p(X, Effset)) of
                            true -> true;
                            false -> xae_raise(("Type error: unknown effect " ++ string:lowercase(al_str(X))))
                        end;
                        false -> xae_raise(("Type error: type " ++ Tname ++ " expects an effect argument for " ++ Fp ++ ", got " ++ xae_format_sexp(X)))
                    end
                end
            end;
            false -> xae_validate_type_expr(X, Smap, Tpset, Effset, true, nil)
        end
    end.

%% Validates every positional argument of a user-declared parameterized type against its formal parameters.
% -spec xae_validate_targ_list_pos(any(), any(), any(), string(), any(), any(), any()) -> any().
xae_validate_targ_list_pos(Xs, Dparams, IsAlias, Tname, Smap, Tpset, Effset) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xae_validate_targ_pos(
                al_car(Xs),
                case (is_list(Dparams) andalso Dparams =/= []) of
                    true -> al_car(Dparams);
                    false -> nil
                end,
                IsAlias,
                Tname,
                Smap,
                Tpset,
                Effset
            ),
            xae_validate_targ_list_pos(
                al_cdr(Xs),
                case (is_list(Dparams) andalso Dparams =/= []) of
                    true -> al_cdr(Dparams);
                    false -> nil
                end,
                IsAlias,
                Tname,
                Smap,
                Tpset,
                Effset
            );
            false -> xae_raise("Type error: malformed type argument list")
        end
    end.

%% Shape-only mirror of xae-validate-targ-list-pos for the !-annotation pass, where no declaration table is known yet.
xae_validate_targ_list_shape(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> case (al_null(al_car(Xs)) orelse
                al_truthy(xae_eff_arg_shape_p(al_car(Xs))) orelse
                al_truthy(xae_eff_list_shape_p(al_car(Xs)))) of
                true -> true;
                false -> xae_validate_type_expr_bangs_in(al_car(Xs), nil, nil)
            end,
            xae_validate_targ_list_shape(al_cdr(Xs));
            false -> xae_raise("Type error: malformed type argument list")
        end
    end.

%% Validates and lowercases generic type parameters and !-prefixed effect parameters for struct/data/type headers,
%% rejecting reserved names, slashes, concrete capability binders, and duplicates.
xae_parse_tparams_loop(Ps, Nstr, Seen, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            case (not is_atom(P)) of
                true -> xae_raise(("Type error: invalid type parameter " ++ al_str(P) ++ " in " ++ Nstr));
                false ->
                    Raw = al_str(P),
                    Low = string:lowercase(Raw),
                    case al_truthy(xae_t15_kw_sym_p(Low)) of
                        true -> xae_raise(("Type error: keyword " ++ Low ++ " is not a type parameter"));
                        false -> case ((al_len(Raw) =:= 0) orelse (string_find(Raw, "/", 0) >= 0)) of
                            true -> xae_raise(("Type error: invalid type parameter " ++ Raw ++ " in " ++ Nstr));
                            false -> case (al_at(Raw, 0) =:= 33) of
                                true -> Base = case (al_len(Low) > 1) of
                                    true -> al_sub(Low, 1, al_len(Low));
                                    false -> ""
                                end,
                                case ((al_len(Base) =:= 0) orelse
                                    (Base =:= "pure") orelse
                                    (Base =:= "unique") orelse
                                    al_truthy(xae_cap_name_valid_p(Base)) orelse
                                    al_truthy(xae_type_fbip_base_p(Base))) of
                                    true -> xae_raise(("Type error: invalid effect parameter " ++ Raw ++ " in " ++ Nstr));
                                    false -> case maps:is_key(Low, Seen) of
                                        true -> xae_raise(("Type error: duplicate effect parameter " ++ Low ++ " in " ++ Nstr));
                                        false -> xae_parse_tparams_loop(al_cdr(Ps), Nstr, al_put(Seen, Low, true), al_cons(Low, Acc))
                                    end
                                end;
                                false -> case al_truthy(xae_known_type_sym_p(P)) of
                                    true -> xae_raise(("Type error: invalid type parameter " ++ Raw ++ " in " ++ Nstr));
                                    false -> case maps:is_key(Low, Seen) of
                                        true -> xae_raise(("Type error: duplicate type parameter " ++ Low ++ " in " ++ Nstr));
                                        false -> xae_parse_tparams_loop(al_cdr(Ps), Nstr, al_put(Seen, Low, true), al_cons(Low, Acc))
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Validates the trait names of one `(tp Trait ...)` constrained type parameter, rejecting non-symbols,
%% reserved type names, and repeats.
% -spec xae_parse_tcon_traits(any(), string(), string(), any(), any()) -> any().
xae_parse_tcon_traits(Ts, Nstr, Low, Seen, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Tr = al_car(Ts),
            case ((not is_atom(Tr)) orelse
                (Tr =:= nil orelse Tr =:= []) orelse
                (Tr =:= true) orelse
                al_truthy(xae_sym_bang_p(Tr)) orelse
                al_truthy(xae_user_type_name_clash_p(Tr))) of
                true -> xae_raise(("Type error: invalid trait constraint on type parameter " ++ Low ++ " in " ++ Nstr));
                false ->
                    Tlow = string:lowercase(al_str(Tr)),
                    case maps:is_key(Tlow, Seen) of
                        true -> xae_raise(("Type error: duplicate trait constraint " ++ Tlow ++ " on type parameter " ++ Low ++ " in " ++ Nstr));
                        false -> xae_parse_tcon_traits(al_cdr(Ts), Nstr, Low, al_put(Seen, Tlow, true), al_cons(Tlow, Acc))
                    end
            end
    end.

%% Parses one `(tp Trait ...)` constrained generic type-parameter entry of a def header into (values tp traits).
% -spec xae_parse_tcon_entry(any(), string(), any()) -> any().
xae_parse_tcon_entry(P, Nstr, Seen) ->
    case ((xae_proper_list_len_loop(P, 0) < 2) orelse (not is_atom(al_car(P))) orelse al_null(al_car(P))) of
        true -> xae_raise(("Type error: malformed trait constraint in " ++ Nstr));
        false ->
            Raw = al_str(al_car(P)),
            Low = string:lowercase(Raw),
            case ((al_len(Raw) =:= 0) orelse
                (string_find(Raw, "/", 0) >= 0) orelse
                (al_at(Raw, 0) =:= 33) orelse
                al_truthy(xae_known_type_sym_p(al_car(P)))) of
                true -> xae_raise(("Type error: invalid type parameter " ++ Raw ++ " in " ++ Nstr));
                false -> case maps:is_key(Low, Seen) of
                    true -> xae_raise(("Type error: duplicate type parameter " ++ Low ++ " in " ++ Nstr));
                    false -> {values, Low, xae_parse_tcon_traits(al_cdr(P), Nstr, Low, #{}, nil)}
                end
            end
    end.

%% Validates generic type parameters, `(a Trait ...)` trait constraints, `:where` constraints, and `!`-prefixed effect
%% parameters in a def/defun header, returning (values tparams eparams constraints where-constraints).
xae_parse_fn_tparams_loop(Ps, Nstr, Seen, Tpacc, Epacc, Cacc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> {values, lists:reverse(Tpacc), lists:reverse(Epacc), lists:reverse(Cacc), nil};
        false ->
            P = al_car(Ps),
            case (is_list(P) andalso P =/= []) of
                true -> {values, Clow, Ctraits} = xae_parse_tcon_entry(P, Nstr, Seen),
                xae_parse_fn_tparams_loop(
                    al_cdr(Ps),
                    Nstr,
                    al_put(Seen, Clow, true),
                    al_cons(Clow, Tpacc),
                    Epacc,
                    al_cons(al_cons(Clow, Ctraits), Cacc)
                );
                false -> case (not is_atom(P)) of
                    true -> xae_raise(("Type error: invalid type parameter " ++ al_str(P) ++ " in " ++ Nstr));
                    false -> Raw = al_str(P),
                    Low = string:lowercase(Raw),
                    case (Low =:= ":where") of
                        true -> Wc = xae_t15_parse_where_tail(al_cdr(Ps), Nstr, Seen),
                        {values, lists:reverse(Tpacc), lists:reverse(Epacc), lists:reverse(Cacc), Wc};
                        false -> case al_truthy(xae_t15_kw_sym_p(Low)) of
                            true -> xae_raise(("Type error: keyword " ++ Low ++ " is not a type parameter"));
                            false -> case ((al_len(Raw) =:= 0) orelse (string_find(Raw, "/", 0) >= 0)) of
                                true -> xae_raise(("Type error: invalid type parameter " ++ Raw ++ " in " ++ Nstr));
                                false -> case (al_at(Raw, 0) =:= 33) of
                                    true -> Base = case (al_len(Low) > 1) of
                                        true -> al_sub(Low, 1, al_len(Low));
                                        false -> ""
                                    end,
                                    case ((al_len(Base) =:= 0) orelse
                                        (Base =:= "pure") orelse
                                        (Base =:= "unique") orelse
                                        al_truthy(xae_cap_name_valid_p(Base)) orelse
                                        al_truthy(xae_type_fbip_base_p(Base))) of
                                        true -> xae_raise(("Type error: invalid effect parameter " ++ Raw ++ " in " ++ Nstr));
                                        false -> case maps:is_key(Low, Seen) of
                                            true -> xae_raise(("Type error: duplicate effect parameter " ++ Low ++ " in " ++ Nstr));
                                            false -> xae_parse_fn_tparams_loop(
                                                al_cdr(Ps),
                                                Nstr,
                                                al_put(Seen, Low, true),
                                                Tpacc,
                                                al_cons(Low, Epacc),
                                                Cacc
                                            )
                                        end
                                    end;
                                    false -> case al_truthy(xae_known_type_sym_p(P)) of
                                        true -> xae_raise(("Type error: invalid type parameter " ++ Raw ++ " in " ++ Nstr));
                                        false -> case maps:is_key(Low, Seen) of
                                            true -> xae_raise(("Type error: duplicate type parameter " ++ Low ++ " in " ++ Nstr));
                                            false -> xae_parse_fn_tparams_loop(
                                                al_cdr(Ps),
                                                Nstr,
                                                al_put(Seen, Low, true),
                                                al_cons(Low, Tpacc),
                                                Epacc,
                                                Cacc
                                            )
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Parses a struct or data type header (bare name or generic (Name T ...)) into #(name arity tparams).
xae_parse_type_hdr(Hdr, Errpfx) ->
    case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= []))) of
        true -> Raw = al_str(Hdr),
        _Chk = xae_t15_chk_decl_type_name(Raw, Errpfx),
        al_vec([string:lowercase(Raw), 0, nil]);
        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
            (xae_proper_list_len_loop(Hdr, 0) >= 0) andalso
            is_atom(al_car(Hdr)) andalso
            (not al_null(al_car(Hdr)))) of
            true -> Raw_1 = al_str(al_car(Hdr)),
            _Chk_1 = xae_t15_chk_decl_type_name(Raw_1, Errpfx),
            Nstr = string:lowercase(Raw_1),
            case (not al_pairp(al_cdr(Hdr))) of
                true -> xae_raise(("Type error: generic " ++ Nstr ++ " expects at least 1 type parameter"));
                false ->
                    Tps = xae_parse_tparams_loop(al_cdr(Hdr), Nstr, #{}, nil),
                    al_vec([Nstr, xae_proper_list_len_loop(Tps, 0), Tps])
            end;
            false -> xae_raise((Errpfx ++ ": expected type name"))
        end
    end.

%% Extracts the function or type name symbol from a plain symbol or generic (Name T ...) header, or nil if invalid.
xae_def_hdr_name(Hdr) ->
    case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= []))) of
        true -> Hdr;
        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
            is_atom(al_car(Hdr)) andalso
            (not al_null(al_car(Hdr)))) of
            true -> al_car(Hdr);
            false -> nil
        end
    end.

%% Parses a def/def-/defun/defun-local header (name or (name tp1 (tp2 Trait ...) ... !e ... [:where ...])) into
%% #(name-sym tparams tpset eparams effset constraints where-constraints).
xae_parse_fn_hdr(Hdr) ->
    case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= []))) of
        true -> al_vec([Hdr, nil, #{}, nil, #{}, nil, nil]);
        false -> case (is_list(Hdr) andalso Hdr =/= []) of
            true -> case (xae_proper_list_len_loop(Hdr, 0) < 0) of
                true -> xae_raise("Type error: malformed generic function header");
                false -> case ((not is_atom(al_car(Hdr))) orelse al_null(al_car(Hdr))) of
                    true -> xae_raise("Type error: invalid generic function header");
                    false -> case (not al_pairp(al_cdr(Hdr))) of
                        true -> xae_raise(("Type error: generic " ++ string:lowercase(al_str(al_car(Hdr))) ++ " expects at least 1 type parameter"));
                        false -> Nstr = string:lowercase(al_str(al_car(Hdr))),
                        {values, Tps, Eps, Cns, Wcons} = xae_parse_fn_tparams_loop(al_cdr(Hdr), Nstr, #{}, nil, nil, nil),
                        Tpset = xae_tparam_set(Tps, #{}),
                        Cns2 = xae_t15_merge_unary_wcons(Wcons, Tpset, Cns),
                        al_vec([al_car(Hdr), Tps, Tpset, Eps, xae_tparam_set(Eps, #{}), Cns2, Wcons])
                    end
                end
            end;
            false -> xae_raise("defun requires name, params, and body")
        end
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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

al_vec_get_or({al_vec, L}, I, D) when is_integer(I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    case K >= 0 andalso K < Len of
        true -> lists:nth(K + 1, L);
        false -> D
    end;
al_vec_get_or(_, _, _) -> erlang:error(badarg).

al_list_head_or(nil, D) -> D;
al_list_head_or([], D) -> D;
al_list_head_or([H | _], _) -> H;
al_list_head_or(_, _) -> erlang:error(badarg).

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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

