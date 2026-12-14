% [Alien pure view (erlang) | 150 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xal_vt_add_cmp_bounds/5, xal_vt_get_fix61_fns/1, xal_vt_is_fix61_call_p/2, xal_fix61_expr_list_p/2, xal_fix61_expr_p/2, xal_vt_add_nz_from_not_or/2, xal_vt_add_nz_from_preds/2, xal_vt_add_nz_from_pred/2, xal_div_divisor_safe_p/3, xal_vec_len_arg_safe_p/3, xal_i64_val_safe_p/2, xal_i32_val_safe_p/2, xal_u8_val_safe_p/2, xal_f32_args_safe_p/2, xal_f32_val_safe_p/2, xal_vec_elems_safe_p/4, xal_vec_from_list_safe_p/4, xal_t12_lt_vlen_peer_p/4, xal_vec_idx_safe_p/3, xal_vec_start_safe_p/3, xal_vec_safe_op_p/1, xal_vec_safe_p/3, xal_i64vec_safe_p/3, xal_typed_param_kinds/4, xal_make_tp_env/3, xal_field_kinds_list_in/5, xal_field_kinds_list/4, xal_unify_typelist/6, xal_unify_type_term/6, xal_resolve_targs_from_map/3, xal_typed_infer_ctor_args/8, xal_contract_infer_ctor_args/8, xal_taint_kind/1, xal_utd_p/1, xal_strip_utd/1, xal_utd_kind/1, xal_utd_int_p/1, xal_kind_boundary_ok_p/3, xal_kind_join/2, xal_int_operand_pair_ok_p/3, xal_int_arith_kind/1, xal_utd_arith_fold/3, xal_int_arith_term/3, xal_boolish_p/1, xal_real_bool_head_p/2, xal_taint_result/3, xal_kinds_all_real_p/1, xal_last_kind/1, xal_andor_kind/2, xal_typed_bool_operands/6, xal_contract_bool_operands/5, xal_typed_bind_vars/5, xal_fmt_typed_params_loop/3, xal_typed_arith_op/1, xal_typed_cmp_op/1, xal_typed_expr_list/6, xal_int_args_typed/6, xal_typed_call_args/6, xal_collect_let_bound_set/2, xal_typed_let_binds_in/9, xal_typed_let_binds/8, xal_typed_let_star_emit/3, xal_typed_progn/5, xal_typed_cond_default_p/3, xal_typed_cond/5, xal_typed_case_one_key/3, xal_typed_case_keys_cond/4, xal_typed_case_clauses/8, xal_typed_case/6, xal_pat_list_irrefutable_p/2, xal_pat_catch_all_like_p/2, xal_pat_irrefutable_p/2, xal_pat_top_ctor_covered/2, xal_all_variants_covered_p/2, xal_clauses_have_fallback_p/2, xal_clauses_collect_top_ctors/3, xal_filter_missing_unguarded/3, xal_typed_match_subpats/6, xal_typed_match_pat/6, xal_literal_pat_p/1, xal_typed_match_pat_core/7, xal_pat_bool_lit/1, xal_match_cov_complete_p/4, xal_pat_wild_or_p/2, xal_pats_any_wild_or_p/2, xal_pat_ctor_refut_p/2, xal_pats_any_ctor_refut_p/2, xal_prescan_nested_pat/3, xal_prescan_ctor_arg/4, xal_prescan_arg_or/4, xal_prescan_ctor_args/5, xal_prescan_top_pat/3, xal_prescan_top_or/3, xal_match_has_unsafe_nested_catchall_p/3, xal_eta_field_kinds/4, xal_eta_flat_binders/4, xal_typed_match_ctor_eta/6, xal_syms_to_map/2, xal_expr_mentions_any_sym_work/2, xal_match_clauses_have_guard_p/1, xal_match_clauses_bind_sym_p/3, xal_repeat_pat/3, xal_map_car_pats/2, xal_first_adt_in_pats/2, xal_any_all_irref_row_p/2, xal_spec_rows_ctor/5, xal_filter_irref_col0/3, xal_all_variants_rows_cov_p/4, xal_subpat_rows_exhaustive_p/3, xal_pats_to_rows/2, xal_adt_pats_exhaustive_p/3, xal_typed_match_wrap_acc/7, xal_typed_match_guard_alts/11, xal_typed_match_rem_expr/10, xal_typed_match_clauses_with/15, xal_typed_match/6, xal_typed_vec_len_kind_p/1, xal_opt_coerce_res/2, xal_opt_if_var/2, xal_typed_as_float/4, xal_typed_float_list/5, xal_typed_int_list/6, xal_expr_has_tsigs_call_p/2, xal_typed_and_dep/4, xal_typed_or_dep/4, xal_emit_par_let_temps/5, xal_typed_expr/6, xal_typed_expr_core/6]).

%% Refines integer intervals, vector minimum/exact lengths, and `<`/`<=`/`=` vector relations from a comparison branch.
xal_vt_add_cmp_bounds(Hd, A, B, IsFx, Vt) ->
    Al = xal_vec_len_expr_sym(A, Vt),
    Bl = xal_vec_len_expr_sym(B, Vt),
    Ba = xal_expr_ibound(A, Vt),
    Bb = xal_expr_ibound(B, Vt),
    Blo = case al_truthy(xal_safe_bound_for_cmp(al_car(Bb), IsFx)) of
        true -> al_car(Bb);
        false -> nil
    end,
    Bhi = case al_truthy(xal_safe_bound_for_cmp(al_cdr(Bb), IsFx)) of
        true -> al_cdr(Bb);
        false -> nil
    end,
    Alo = case al_truthy(xal_safe_bound_for_cmp(al_car(Ba), IsFx)) of
        true -> al_car(Ba);
        false -> nil
    end,
    Ahi = case al_truthy(xal_safe_bound_for_cmp(al_cdr(Ba), IsFx)) of
        true -> al_cdr(Ba);
        false -> nil
    end,
    case ((Hd =:= '>=') orelse (Hd =:= 'fx>=')) of
        true -> Vt1 = case (is_atom(A) andalso (not (Blo =:= nil orelse Blo =:= []))) of
            true -> xal_vt_refine_ibound(Vt, A, Blo, nil);
            false -> Vt
        end,
        Vt2 = case (is_atom(B) andalso (not (Ahi =:= nil orelse Ahi =:= []))) of
            true -> xal_vt_refine_ibound(Vt1, B, nil, Ahi);
            false -> Vt1
        end,
        Vt3 = case ((not (Al =:= nil orelse Al =:= [])) andalso
            (not (Blo =:= nil orelse Blo =:= [])) andalso
            (Blo >= 1)) of
            true -> xal_vt_mark_vlen_min(Vt2, Al, Blo);
            false -> Vt2
        end,
        Vt4 = case ((not (Al =:= nil orelse Al =:= [])) andalso is_atom(B)) of
            true -> xal_vt_mark_le_vlen(Vt3, B, Al);
            false -> Vt3
        end,
        case (is_atom(A) andalso is_atom(B)) of
            true -> xal_vt_mark_le_vlen(Vt4, B, A);
            false -> Vt4
        end;
        false -> case ((Hd =:= '>') orelse (Hd =:= 'fx>')) of
            true -> Vt1_1 = case (is_atom(A) andalso (not (Blo =:= nil orelse Blo =:= []))) of
                true -> xal_vt_refine_ibound(Vt, A, (Blo + 1), nil);
                false -> Vt
            end,
            Vt2_1 = case (is_atom(B) andalso (not (Ahi =:= nil orelse Ahi =:= []))) of
                true -> xal_vt_refine_ibound(Vt1_1, B, nil, (Ahi - 1));
                false -> Vt1_1
            end,
            Vt3_1 = case ((not (Al =:= nil orelse Al =:= [])) andalso is_atom(B)) of
                true -> xal_vt_mark_le_vlen(xal_vt_mark_lt_vlen(Vt2_1, B, Al), B, Al);
                false -> Vt2_1
            end,
            Vt4_1 = case (is_atom(A) andalso is_atom(B)) of
                true -> xal_vt_mark_le_vlen(xal_vt_mark_lt_vlen(Vt3_1, B, A), B, A);
                false -> Vt3_1
            end,
            case ((not (Al =:= nil orelse Al =:= [])) andalso
                (not (Blo =:= nil orelse Blo =:= [])) andalso
                (Blo >= 0)) of
                true -> xal_vt_mark_vlen_min(Vt4_1, Al, (Blo + 1));
                false -> Vt4_1
            end;
            false -> case ((Hd =:= '<=') orelse (Hd =:= 'fx<=')) of
                true -> xal_vt_add_cmp_bounds(
                    case al_truthy(IsFx) of
                        true -> 'fx>=';
                        false -> '>='
                    end,
                    B,
                    A,
                    IsFx,
                    Vt
                );
                false -> case ((Hd =:= '<') orelse (Hd =:= 'fx<')) of
                    true -> xal_vt_add_cmp_bounds(
                        case al_truthy(IsFx) of
                            true -> 'fx>';
                            false -> '>'
                        end,
                        B,
                        A,
                        IsFx,
                        Vt
                    );
                    false -> case ((Hd =:= '=') orelse (Hd =:= 'fx=')) of
                        true -> Vt1_2 = xal_vt_add_cmp_bounds(
                            case al_truthy(IsFx) of
                                true -> 'fx>=';
                                false -> '>='
                            end,
                            A,
                            B,
                            IsFx,
                            Vt
                        ),
                        Vt2_2 = xal_vt_add_cmp_bounds(
                            case al_truthy(IsFx) of
                                true -> 'fx>=';
                                false -> '>='
                            end,
                            B,
                            A,
                            IsFx,
                            Vt1_2
                        ),
                        Vt3_2 = case ((not (Al =:= nil orelse Al =:= [])) andalso (not (Bl =:= nil orelse Bl =:= []))) of
                            true -> xal_vt_mark_eq_vlen(Vt2_2, Al, Bl);
                            false -> Vt2_2
                        end,
                        Vt4_2 = case ((not (Al =:= nil orelse Al =:= [])) andalso is_atom(B)) of
                            true -> xal_vt_mark_vlen_sym(Vt3_2, Al, B);
                            false -> Vt3_2
                        end,
                        Vt5 = case ((not (Bl =:= nil orelse Bl =:= [])) andalso is_atom(A)) of
                            true -> xal_vt_mark_vlen_sym(Vt4_2, Bl, A);
                            false -> Vt4_2
                        end,
                        Vt6 = case ((not (Al =:= nil orelse Al =:= [])) andalso
                            (not (Blo =:= nil orelse Blo =:= [])) andalso
                            (not (Bhi =:= nil orelse Bhi =:= [])) andalso
                            (Blo == Bhi) andalso
                            (Blo >= 0)) of
                            true -> xal_vt_mark_vlen_exact(Vt5, Al, Blo);
                            false -> Vt5
                        end,
                        case ((not (Bl =:= nil orelse Bl =:= [])) andalso
                            (not (Alo =:= nil orelse Alo =:= [])) andalso
                            (not (Ahi =:= nil orelse Ahi =:= [])) andalso
                            (Alo == Ahi) andalso
                            (Alo >= 0)) of
                            true -> xal_vt_mark_vlen_exact(Vt6, Bl, Alo);
                            false -> Vt6
                        end;
                        false -> Vt
                    end
                end
            end
        end
    end.

%% Retrieves the set of typed functions whose declared return type is `i64`, from `vt`.
% -spec xal_vt_get_fix61_fns(#{any() => any()}) -> #{any() => any()}.
xal_vt_get_fix61_fns(Vt) ->
    al_map_get_or(Vt, 15, #{}).

%% A call to such a function is a valid `fx*` operand for exactly the reason a declared `i64` parameter is: the
%% runtime guards a typed `i64` return into the 61-bit fixnum range (an out-of-range result raises
%% "i64 overflow" instead of returning), so the call either fails or yields a fixnum.
% -spec xal_vt_is_fix61_call_p(#{any() => any()}, any()) -> boolean().
xal_vt_is_fix61_call_p(Vt, Hd) ->
    (is_atom(Hd) andalso maps:is_key(Hd, xal_vt_get_fix61_fns(Vt))).

%% Checks that every operand in an argument list is statically proven to stay within the 61-bit fixnum range.
xal_fix61_expr_list_p(Args, Vt) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false -> case al_truthy(xal_fix61_expr_p(al_car(Args), Vt)) of
            true -> xal_fix61_expr_list_p(al_cdr(Args), Vt);
            false -> nil
        end
    end.

%% Checks whether an expression is guaranteed to produce a 61-bit signed fixnum (preventing runtime trap mismatch).
xal_fix61_expr_p(Expr, Vt) ->
    case is_number(Expr) of
        true -> xal_safe_const_for_cmp(Expr, true);
        false -> case is_atom(Expr) of
            true -> xal_vt_is_fix_p(Vt, Expr);
            false -> case ((is_list(Expr) andalso Expr =/= []) andalso
                al_truthy(xal_proper_list_p(Expr)) andalso
                is_atom(al_car(Expr))) of
                true -> Hd = al_car(Expr),
                Args = al_cdr(Expr),
                case (not al_null(xal_fx_bin_int_fn(Hd))) of
                    true -> xal_fix61_expr_list_p(Args, Vt);
                    false -> case ((Hd =:= 'if') andalso (xal_proper_list_len(Args) =:= 3)) of
                        true -> case al_truthy(xal_fix61_expr_p(al_nth(1, Args), Vt)) of
                            true ->
                                xal_fix61_expr_p(al_nth(2, Args), Vt);
                            false -> nil
                        end;
                        false -> case al_truthy(xal_vt_is_fix61_call_p(Vt, Hd)) of
                            true -> true;
                            false -> nil
                        end
                    end
                end;
                false -> nil
            end
        end
    end.

%% Applies De Morgan's law on `(not (or a b ...))` to record negated refinement facts for every disjunct.
xal_vt_add_nz_from_not_or(Args, Vt) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Vt;
        false -> xal_vt_add_nz_from_not_or(al_cdr(Args), xal_vt_add_nz_from_pred(['not', al_car(Args)], Vt))
    end.

%% Folds a conjunction of predicate expressions into `vt` to refine nonzero, interval, and vector-length facts.
xal_vt_add_nz_from_preds(Preds, Vt) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> Vt;
        false -> xal_vt_add_nz_from_preds(al_cdr(Preds), xal_vt_add_nz_from_pred(al_car(Preds), Vt))
    end.

%% Extracts nonzero-divisor and comparison-bound refinements from a branch condition or `requires` predicate.
xal_vt_add_nz_from_pred(Pred, Vt) ->
    case (not ((is_list(Pred) andalso Pred =/= []) andalso
        al_truthy(xal_proper_list_p(Pred)) andalso
        is_atom(al_car(Pred)))) of
        true -> Vt;
        false ->
            Hd = al_car(Pred),
            Args = al_cdr(Pred),
            Len = xal_proper_list_len(Args),
            case (Hd =:= 'and') of
                true -> xal_vt_add_nz_from_preds(Args, Vt);
                false -> case ((Hd =:= 'not') andalso (Len =:= 1)) of
                    true -> Inner = al_car(Args),
                    case (not ((is_list(Inner) andalso Inner =/= []) andalso
                        al_truthy(xal_proper_list_p(Inner)) andalso
                        is_atom(al_car(Inner)))) of
                        true -> Vt;
                        false ->
                            Ihd = al_car(Inner),
                            Iargs = al_cdr(Inner),
                            Ilen = xal_proper_list_len(al_cdr(Inner)),
                            case ((Ihd =:= 'not') andalso (Ilen =:= 1)) of
                                true -> xal_vt_add_nz_from_pred(al_car(Iargs), Vt);
                                false -> case ((Ihd =:= null) andalso (Ilen =:= 1) andalso is_atom(al_car(Iargs))) of
                                    true -> xal_t18_vt_mark_nonnull(Vt, al_car(Iargs));
                                    false -> case (Ihd =:= 'or') of
                                        true -> xal_vt_add_nz_from_not_or(Iargs, Vt);
                                        false -> case (((Ihd =:= eq) orelse (Ihd =:= equal)) andalso (Ilen =:= 2)) of
                                            true -> xal_t12_vt_narrow_sym_eq(al_nth(0, Iargs), al_nth(1, Iargs), nil, Vt);
                                            false -> case (((Ihd =:= '=') orelse (Ihd =:= 'fx=')) andalso (Ilen =:= 2)) of
                                                true -> A = al_nth(0, Iargs),
                                                B = al_nth(1, Iargs),
                                                IsFx = (Ihd =:= 'fx='),
                                                case (is_atom(A) andalso al_truthy(xal_zero_lit_p(B, IsFx))) of
                                                    true -> xal_vt_mark_nz(Vt, A, IsFx);
                                                    false -> case (is_atom(B) andalso al_truthy(xal_zero_lit_p(A, IsFx))) of
                                                        true -> xal_vt_mark_nz(Vt, B, IsFx);
                                                        false -> Vt
                                                    end
                                                end;
                                                false -> case ((Ihd =:= '<=') andalso (Ilen =:= 2)) of
                                                    true -> xal_vt_add_nz_from_pred(['>', al_nth(0, Iargs), al_nth(1, Iargs)], Vt);
                                                    false -> case ((Ihd =:= 'fx<=') andalso (Ilen =:= 2)) of
                                                        true -> xal_vt_add_nz_from_pred(['fx>', al_nth(0, Iargs), al_nth(1, Iargs)], Vt);
                                                        false -> case ((Ihd =:= '>=') andalso (Ilen =:= 2)) of
                                                            true -> xal_vt_add_nz_from_pred(['<', al_nth(0, Iargs), al_nth(1, Iargs)], Vt);
                                                            false -> case ((Ihd =:= 'fx>=') andalso (Ilen =:= 2)) of
                                                                true -> xal_vt_add_nz_from_pred(['fx<', al_nth(0, Iargs), al_nth(1, Iargs)], Vt);
                                                                false -> case ((Ihd =:= '<') andalso (Ilen =:= 2)) of
                                                                    true -> xal_vt_add_nz_from_pred(['>=', al_nth(0, Iargs), al_nth(1, Iargs)], Vt);
                                                                    false -> case ((Ihd =:= 'fx<') andalso (Ilen =:= 2)) of
                                                                        true -> xal_vt_add_nz_from_pred(['fx>=', al_nth(0, Iargs), al_nth(1, Iargs)], Vt);
                                                                        false -> case ((Ihd =:= '>') andalso (Ilen =:= 2)) of
                                                                            true -> xal_vt_add_nz_from_pred(['<=', al_nth(0, Iargs), al_nth(1, Iargs)], Vt);
                                                                            false -> case ((Ihd =:= 'fx>') andalso (Ilen =:= 2)) of
                                                                                true -> xal_vt_add_nz_from_pred(['fx<=', al_nth(0, Iargs), al_nth(1, Iargs)], Vt);
                                                                                false -> Vt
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
                    false -> case (Len =:= 2) of
                        true -> A_1 = al_nth(0, Args),
                        B_1 = al_nth(1, Args),
                        IsFx_1 = xal_fx_cmp_op_p(Hd),
                        Vt1 = case ((Hd =:= '>') orelse (Hd =:= 'fx>')) of
                            true -> case (is_atom(A_1) andalso al_truthy(xal_safe_const_for_cmp(B_1, IsFx_1)) andalso (B_1 >= 0)) of
                                true -> xal_vt_mark_nz(Vt, A_1, IsFx_1);
                                false -> case (is_atom(B_1) andalso al_truthy(xal_safe_const_for_cmp(A_1, IsFx_1)) andalso (A_1 =< 0)) of
                                    true -> xal_vt_mark_nz(Vt, B_1, IsFx_1);
                                    false -> Vt
                                end
                            end;
                            false -> case ((Hd =:= '<') orelse (Hd =:= 'fx<')) of
                                true -> case (is_atom(A_1) andalso al_truthy(xal_safe_const_for_cmp(B_1, IsFx_1)) andalso (B_1 =< 0)) of
                                    true -> xal_vt_mark_nz(Vt, A_1, IsFx_1);
                                    false -> case (is_atom(B_1) andalso al_truthy(xal_safe_const_for_cmp(A_1, IsFx_1)) andalso (A_1 >= 0)) of
                                        true -> xal_vt_mark_nz(Vt, B_1, IsFx_1);
                                        false -> Vt
                                    end
                                end;
                                false -> case ((Hd =:= '>=') orelse (Hd =:= 'fx>=')) of
                                    true -> case (is_atom(A_1) andalso al_truthy(xal_safe_const_for_cmp(B_1, IsFx_1)) andalso (B_1 >= 1)) of
                                        true -> xal_vt_mark_nz(Vt, A_1, IsFx_1);
                                        false -> case (is_atom(B_1) andalso al_truthy(xal_safe_const_for_cmp(A_1, IsFx_1)) andalso (A_1 =< -1)) of
                                            true -> xal_vt_mark_nz(Vt, B_1, IsFx_1);
                                            false -> Vt
                                        end
                                    end;
                                    false -> case ((Hd =:= '<=') orelse (Hd =:= 'fx<=')) of
                                        true -> case (is_atom(A_1) andalso al_truthy(xal_safe_const_for_cmp(B_1, IsFx_1)) andalso (B_1 =< -1)) of
                                            true -> xal_vt_mark_nz(Vt, A_1, IsFx_1);
                                            false -> case (is_atom(B_1) andalso al_truthy(xal_safe_const_for_cmp(A_1, IsFx_1)) andalso (A_1 >= 1)) of
                                                true -> xal_vt_mark_nz(Vt, B_1, IsFx_1);
                                                false -> Vt
                                            end
                                        end;
                                        false -> case ((Hd =:= '=') orelse (Hd =:= 'fx=')) of
                                            true -> case (is_atom(A_1) andalso al_truthy(xal_nonzero_lit_p(B_1, IsFx_1))) of
                                                true -> xal_vt_mark_nz(Vt, A_1, IsFx_1);
                                                false -> case (is_atom(B_1) andalso al_truthy(xal_nonzero_lit_p(A_1, IsFx_1))) of
                                                    true -> xal_vt_mark_nz(Vt, B_1, IsFx_1);
                                                    false -> Vt
                                                end
                                            end;
                                            false -> case ((Hd =:= eq) orelse (Hd =:= equal)) of
                                                true -> xal_t12_vt_narrow_sym_eq(A_1, B_1, true, Vt);
                                                false -> case ((Hd =:= has) orelse (Hd =:= 'map-has')) of
                                                    true -> xal_t18_vt_mark_has(Vt, A_1, B_1);
                                                    false -> Vt
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end,
                        xal_vt_add_cmp_bounds(Hd, A_1, B_1, IsFx_1, Vt1);
                        false -> Vt
                    end
                end
            end
    end.

%% Verifies that a division/modulo divisor is statically known nonzero (unbounded or mod-2^61 for fixnum ops).
xal_div_divisor_safe_p(Dexpr, Vt, IsFx) ->
    case is_number(Dexpr) of
        true -> xal_nonzero_lit_p(Dexpr, IsFx);
        false -> case is_atom(Dexpr) of
            true -> xal_vt_is_nz_p(Vt, Dexpr, IsFx);
            false -> nil
        end
    end.

%% Checks that a `*-vec-make` length argument is statically proven to lie in `[0, maxcap]`.
xal_vec_len_arg_safe_p(Nexpr, Maxcap, Vt) ->
    B = xal_expr_ibound(Nexpr, Vt),
    ((not al_null(al_car(B))) andalso
        (al_car(B) >= 0) andalso
        (not al_null(al_cdr(B))) andalso
        (al_cdr(B) =< Maxcap)).

%% Proves a packed lane is either a fixnum or an integer within the full signed 64-bit range.
xal_i64_val_safe_p(Vexpr, Vt) ->
    case xal_fix61_expr_p(Vexpr, Vt) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                B = xal_expr_ibound(Vexpr, Vt),
                ((not al_null(al_car(B))) andalso
                    (al_car(B) >= xal_i64_min_val()) andalso
                    (not al_null(al_cdr(B))) andalso
                    (al_cdr(B) =< xal_i64_max_val()))
            end
    end.

%% Verifies that an integer expression's interval fits inside signed 32-bit `[-2^31, 2^31-1]` without wrapping mismatch.
xal_i32_val_safe_p(Vexpr, Vt) ->
    B = xal_expr_ibound(Vexpr, Vt),
    ((not al_null(al_car(B))) andalso
        (al_car(B) >= xal_i32_min_val()) andalso
        (not al_null(al_cdr(B))) andalso
        (al_cdr(B) =< xal_i32_max_val())).

%% Verifies that an integer expression's interval fits inside unsigned byte range `[0, 255]`.
xal_u8_val_safe_p(Vexpr, Vt) ->
    B = xal_expr_ibound(Vexpr, Vt),
    ((not al_null(al_car(B))) andalso
        (al_car(B) >= 0) andalso
        (not al_null(al_cdr(B))) andalso
        (al_cdr(B) =< 255)).

%% Verifies that every operand of an arithmetic expression can safely convert to a runtime float value.
xal_f32_args_safe_p(Args, Vt) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false -> case al_truthy(xal_f32_val_safe_p(al_car(Args), Vt)) of
            true -> xal_f32_args_safe_p(al_cdr(Args), Vt);
            false -> nil
        end
    end.

%% Checks that an expression is statically known numeric and trap-free so f32 conversion matches the Lean model.
xal_f32_val_safe_p(Vexpr, Vt) ->
    case is_number(Vexpr) of
        true -> true;
        false -> case is_atom(Vexpr) of
            true -> K = maps:get(Vexpr, Vt, nil),
            case (K =:= float) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case ((K =:= int) andalso (not al_truthy(xal_vt_is_exact_int_p(Vt, Vexpr)))) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xal_vt_is_fix_p(Vt, Vexpr) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    ((not al_null(al_car(xal_vt_get_ibound(Vt, Vexpr)))) orelse
                                        (not al_null(al_cdr(xal_vt_get_ibound(Vt, Vexpr)))))
                            end
                    end
            end;
            false -> case ((is_list(Vexpr) andalso Vexpr =/= []) andalso
                al_truthy(xal_proper_list_p(Vexpr)) andalso
                is_atom(al_car(Vexpr))) of
                true -> Hd = al_car(Vexpr),
                Args = al_cdr(Vexpr),
                Alen = xal_proper_list_len(Args),
                case ((Hd =:= '+') orelse (Hd =:= '*')) of
                    true -> xal_f32_args_safe_p(Args, Vt);
                    false -> case (Hd =:= '-') of
                        true -> case (Alen >= 1) of true -> xal_f32_args_safe_p(Args, Vt); false -> nil end;
                        false -> case ((Hd =:= '/') orelse (Hd =:= mod)) of
                            true -> case (Alen =:= 2) of
                                true ->
                                    case al_truthy(xal_f32_val_safe_p(al_nth(0, Args), Vt)) of
                                        true ->
                                            case al_truthy(xal_f32_val_safe_p(al_nth(1, Args), Vt)) of
                                                true ->
                                                    xal_div_divisor_safe_p(al_nth(1, Args), Vt, nil);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                            false -> case ((Hd =:= 'f32-vec-ref') orelse
                                (Hd =:= 'i32-vec-ref') orelse
                                (Hd =:= 'u8-vec-ref') orelse
                                (Hd =:= 'i64-vec-ref') orelse
                                (Hd =:= 'i32-vec-dot')) of
                                true -> xal_vec_safe_p(Hd, Args, Vt);
                                false -> case (((Hd =:= 'i32-vec-sum') orelse (Hd =:= 'i32-vec-len')) andalso (Alen =:= 1)) of
                                    true -> (is_atom(al_car(Args)) andalso (maps:get(al_car(Args), Vt, nil) =:= i32vec));
                                    false -> case (((Hd =:= 'u8-vec-sum') orelse (Hd =:= 'u8-vec-len')) andalso (Alen =:= 1)) of
                                        true -> (is_atom(al_car(Args)) andalso (maps:get(al_car(Args), Vt, nil) =:= u8vec));
                                        false -> case (((Hd =:= 'i64-vec-sum') orelse (Hd =:= 'i64-vec-len')) andalso (Alen =:= 1)) of
                                            true -> (is_atom(al_car(Args)) andalso (maps:get(al_car(Args), Vt, nil) =:= i64vec));
                                            false -> case ((Hd =:= 'f32-vec-len') andalso (Alen =:= 1)) of
                                                true -> (is_atom(al_car(Args)) andalso (maps:get(al_car(Args), Vt, nil) =:= f32vec));
                                                false -> case (((Hd =:= len) orelse (Hd =:= length)) andalso (Alen =:= 1)) of
                                                    true -> true;
                                                    false -> nil
                                                end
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

%% Validates that every element in a literal list fits the target typed vector's element domain.
%% A quoted list is data, never code: its elements must be numeric literals (`(+ 1 2)` there traps at runtime).
xal_vec_elems_safe_p(Kind, Xs, Vt, Quoted) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            X = al_car(Xs),
            LitOk = ((Quoted =:= nil orelse Quoted =:= []) orelse
                is_number(X) orelse
                ((Kind =:= f32) andalso is_float(X))),
            Ok = case al_truthy(LitOk) of
                true ->
                    case (Kind =:= i64) of
                        true -> xal_i64_val_safe_p(X, Vt);
                        false -> case (Kind =:= i32) of
                            true -> xal_i32_val_safe_p(X, Vt);
                            false -> case (Kind =:= u8) of
                                true -> xal_u8_val_safe_p(X, Vt);
                                false -> xal_f32_val_safe_p(X, Vt)
                            end
                        end
                    end;
                false -> nil
            end,
            case al_truthy(Ok) of
                true -> xal_vec_elems_safe_p(Kind, al_cdr(Xs), Vt, Quoted);
                false -> nil
            end
    end.

%% Proves a `*-vec-from-list` call uses a compile-time list within capacity whose elements cannot trap.
xal_vec_from_list_safe_p(Kind, Lexpr, Maxcap, Vt) ->
    xal_let_ok_nil(
        (elems(xal_literal_list_elems(Lexpr)))(),
        begin
            K = xal_proper_list_len(elems),
            case (K >= 0) of
                true ->
                    case (K =< Maxcap) of
                        true ->
                            xal_vec_elems_safe_p(Kind, elems, Vt, xaln_tag_p(Lexpr, quote));
                        false -> nil
                    end;
                false -> nil
            end
        end
    ).

%% Is `isym < len(w)` known for some vector `w` proven to have the same length as `vexpr`?  This is
%% what discharges a symbolic length index: the entry precondition `(= (len b) (len a))` puts `a`
%% and `b` in the equal-length graph, so a bound proved against `a` also bounds `b`.
% local
xal_vt_lt_vlen_via_eq_p(Vt, Isym, Vexpr) ->
    xal_t12_lt_vlen_peer_p(xal_vt_get_list_k(Vt, 5), Vt, Isym, Vexpr).

%% Scans the recorded `< length` facts for one whose vector shares a proven length with `vexpr`.
xal_t12_lt_vlen_peer_p(Pairs, Vt, Isym, Vexpr) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Pairs)) =:= Isym) andalso
            al_truthy(xal_vec_same_len_p(al_cdr(al_car(Pairs)), Vexpr, Vt))) of
            true -> true;
            false -> xal_t12_lt_vlen_peer_p(al_cdr(Pairs), Vt, Isym, Vexpr)
        end
    end.

%% Proves a vector index satisfies `0 <= idx < len(v)` via interval bounds or symbolic `< vlen` facts.
xal_vec_idx_safe_p(Vexpr, Iexpr, Vt) ->
    Ib = xal_expr_ibound(Iexpr, Vt),
    Rg = xal_vec_known_len_range(Vexpr, Vt),
    Ml = al_car(Rg),
    case ((not al_null(al_car(Ib))) andalso
        (al_car(Ib) >= 0) andalso
        (not al_null(al_cdr(Ib))) andalso
        (al_cdr(Ib) < Ml)) of
        true -> true;
        false -> case is_atom(Iexpr) of
            true -> Vsym = xal_vec_base_sym(Vexpr, Vt),
            Lsym = xal_vec_expr_len_sym(Vexpr, Vt),
            case (not al_null(al_car(Ib))) of
                true ->
                    case (al_car(Ib) >= 0) of
                        true ->
                            case case (not (Vsym =:= nil orelse Vsym =:= [])) of
                                true ->
                                    xal_vt_is_lt_vlen_p(Vt, Iexpr, Vsym);
                                false -> nil
                            end of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case case (not (Lsym =:= nil orelse Lsym =:= [])) of
                                        true ->
                                            xal_vt_is_lt_vlen_p(Vt, Iexpr, Lsym);
                                        false -> nil
                                    end of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            case (not (Vsym =:= nil orelse Vsym =:= [])) of
                                                true ->
                                                    xal_vt_lt_vlen_via_eq_p(Vt, Iexpr, Vsym);
                                                false -> nil
                                            end
                                    end
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Proves a `u8-vec-find` start offset satisfies `0 <= start <= len(v)` so it cannot trigger an OOB trap.
xal_vec_start_safe_p(Vexpr, Sexpr, Vt) ->
    Sb = xal_expr_ibound(Sexpr, Vt),
    Rg = xal_vec_known_len_range(Vexpr, Vt),
    Ml = al_car(Rg),
    case ((not al_null(al_car(Sb))) andalso
        (al_car(Sb) >= 0) andalso
        (not al_null(al_cdr(Sb))) andalso
        (al_cdr(Sb) =< Ml)) of
        true -> true;
        false -> case is_atom(Sexpr) of
            true -> Vsym = xal_vec_base_sym(Vexpr, Vt),
            Lsym = xal_vec_expr_len_sym(Vexpr, Vt),
            case (not al_null(al_car(Sb))) of
                true ->
                    case (al_car(Sb) >= 0) of
                        true ->
                            case case (not (Vsym =:= nil orelse Vsym =:= [])) of
                                true ->
                                    xal_vt_is_le_vlen_p(Vt, Sexpr, Vsym);
                                false -> nil
                            end of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case (not (Lsym =:= nil orelse Lsym =:= [])) of
                                        true ->
                                            xal_vt_is_le_vlen_p(Vt, Sexpr, Lsym);
                                        false -> nil
                                    end
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Lists typed-vector primitives that require static bounds, domain, or equal-length proofs before typed lowering.
xal_vec_safe_op_p(Hd) ->
    ((Hd =:= 'i64-vec-make') orelse
        (Hd =:= 'i64-vec-from-list') orelse
        (Hd =:= 'i64-vec-ref') orelse
        (Hd =:= 'i64-vec-set') orelse
        (Hd =:= 'i32-vec-make') orelse
        (Hd =:= 'i32-vec-from-list') orelse
        (Hd =:= 'i32-vec-ref') orelse
        (Hd =:= 'i32-vec-set') orelse
        (Hd =:= 'i32-vec-add') orelse
        (Hd =:= 'i32-vec-dot') orelse
        (Hd =:= 'u8-vec-make') orelse
        (Hd =:= 'u8-vec-from-list') orelse
        (Hd =:= 'u8-vec-ref') orelse
        (Hd =:= 'u8-vec-set') orelse
        (Hd =:= 'u8-vec-find') orelse
        (Hd =:= 'f32-vec-make') orelse
        (Hd =:= 'f32-vec-from-list') orelse
        (Hd =:= 'f32-vec-ref') orelse
        (Hd =:= 'f32-vec-set') orelse
        (Hd =:= 'f32-vec-add') orelse
        (Hd =:= 'f32-vec-dot') orelse
        (Hd =:= 'f32-vec-scale')).

%% Dispatches static trap-freedom proofs (capacity, bounds, element domain, equal length) for typed-vector ops.
xal_vec_safe_p(Op, Args, Vt) ->
    Alen = xal_proper_list_len(Args),
    case ((Op =:= 'i64-vec-make') andalso (Alen =:= 2)) of
        true -> case al_truthy(xal_vec_len_arg_safe_p(al_nth(0, Args), xal_i64vec_max_len(), Vt)) of
            true ->
                xal_i64_val_safe_p(al_nth(1, Args), Vt);
            false -> nil
        end;
        false -> case ((Op =:= 'i64-vec-from-list') andalso (Alen =:= 1)) of
            true -> xal_vec_from_list_safe_p(i64, al_nth(0, Args), xal_i64vec_max_len(), Vt);
            false -> case ((Op =:= 'i64-vec-ref') andalso (Alen =:= 2)) of
                true -> xal_vec_idx_safe_p(al_nth(0, Args), al_nth(1, Args), Vt);
                false -> case ((Op =:= 'i64-vec-set') andalso (Alen =:= 3)) of
                    true -> case al_truthy(xal_vec_idx_safe_p(al_nth(0, Args), al_nth(1, Args), Vt)) of
                        true ->
                            xal_i64_val_safe_p(al_nth(2, Args), Vt);
                        false -> nil
                    end;
                    false -> case ((Op =:= 'i32-vec-make') andalso (Alen =:= 2)) of
                        true -> case al_truthy(xal_vec_len_arg_safe_p(al_nth(0, Args), xal_i32vec_max_len(), Vt)) of
                            true ->
                                xal_i32_val_safe_p(al_nth(1, Args), Vt);
                            false -> nil
                        end;
                        false -> case ((Op =:= 'i32-vec-from-list') andalso (Alen =:= 1)) of
                            true -> xal_vec_from_list_safe_p(i32, al_nth(0, Args), xal_i32vec_max_len(), Vt);
                            false -> case ((Op =:= 'i32-vec-ref') andalso (Alen =:= 2)) of
                                true -> xal_vec_idx_safe_p(al_nth(0, Args), al_nth(1, Args), Vt);
                                false -> case ((Op =:= 'i32-vec-set') andalso (Alen =:= 3)) of
                                    true -> case al_truthy(xal_vec_idx_safe_p(al_nth(0, Args), al_nth(1, Args), Vt)) of
                                        true ->
                                            xal_i32_val_safe_p(al_nth(2, Args), Vt);
                                        false -> nil
                                    end;
                                    false -> case (((Op =:= 'i32-vec-add') orelse (Op =:= 'i32-vec-dot')) andalso (Alen =:= 2)) of
                                        true -> xal_vec_same_len_p(al_nth(0, Args), al_nth(1, Args), Vt);
                                        false -> case ((Op =:= 'u8-vec-make') andalso (Alen =:= 2)) of
                                            true -> case al_truthy(xal_vec_len_arg_safe_p(al_nth(0, Args), xal_u8vec_max_len(), Vt)) of
                                                true ->
                                                    xal_u8_val_safe_p(al_nth(1, Args), Vt);
                                                false -> nil
                                            end;
                                            false -> case ((Op =:= 'u8-vec-from-list') andalso (Alen =:= 1)) of
                                                true -> xal_vec_from_list_safe_p(u8, al_nth(0, Args), xal_u8vec_max_len(), Vt);
                                                false -> case ((Op =:= 'u8-vec-ref') andalso (Alen =:= 2)) of
                                                    true -> xal_vec_idx_safe_p(al_nth(0, Args), al_nth(1, Args), Vt);
                                                    false -> case ((Op =:= 'u8-vec-set') andalso (Alen =:= 3)) of
                                                        true -> case al_truthy(xal_vec_idx_safe_p(al_nth(0, Args), al_nth(1, Args), Vt)) of
                                                            true ->
                                                                xal_u8_val_safe_p(al_nth(2, Args), Vt);
                                                            false -> nil
                                                        end;
                                                        false -> case ((Op =:= 'u8-vec-find') andalso (Alen =:= 3)) of
                                                            true -> case al_truthy(xal_u8_val_safe_p(al_nth(1, Args), Vt)) of
                                                                true ->
                                                                    xal_vec_start_safe_p(al_nth(0, Args), al_nth(2, Args), Vt);
                                                                false -> nil
                                                            end;
                                                            false -> case ((Op =:= 'f32-vec-make') andalso (Alen =:= 2)) of
                                                                true -> case al_truthy(xal_vec_len_arg_safe_p(al_nth(0, Args), xal_f32vec_max_len(), Vt)) of
                                                                    true ->
                                                                        xal_f32_val_safe_p(al_nth(1, Args), Vt);
                                                                    false -> nil
                                                                end;
                                                                false -> case ((Op =:= 'f32-vec-from-list') andalso (Alen =:= 1)) of
                                                                    true -> xal_vec_from_list_safe_p(f32, al_nth(0, Args), xal_f32vec_max_len(), Vt);
                                                                    false -> case ((Op =:= 'f32-vec-ref') andalso (Alen =:= 2)) of
                                                                        true -> xal_vec_idx_safe_p(al_nth(0, Args), al_nth(1, Args), Vt);
                                                                        false -> case ((Op =:= 'f32-vec-set') andalso (Alen =:= 3)) of
                                                                            true -> case al_truthy(xal_vec_idx_safe_p(al_nth(0, Args), al_nth(1, Args), Vt)) of
                                                                                true ->
                                                                                    xal_f32_val_safe_p(al_nth(2, Args), Vt);
                                                                                false -> nil
                                                                            end;
                                                                            false -> case (((Op =:= 'f32-vec-add') orelse (Op =:= 'f32-vec-dot')) andalso (Alen =:= 2)) of
                                                                                true -> xal_vec_same_len_p(al_nth(0, Args), al_nth(1, Args), Vt);
                                                                                false -> case ((Op =:= 'f32-vec-scale') andalso (Alen =:= 2)) of
                                                                                    true -> xal_f32_val_safe_p(al_nth(1, Args), Vt);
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
                    end
                end
            end
        end
    end.

%% Alias delegating typed-vector safety checks to `xal-vec-safe-p`.
xal_i64vec_safe_p(Op, Args, Vt) ->
    xal_vec_safe_p(Op, Args, Vt).

%% Typed Native Emitter (<name>_typed for pure scalar, struct & ADT functions)
%% Converts all declared parameter types of a function into internal kinds, failing if any parameter is untyped/opaque.
xal_typed_param_kinds(Ptypes, Smap, Dmap, Acc) ->
    case (Ptypes =:= nil orelse Ptypes =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            K = xal_type_kind(al_car(Ptypes), Smap, Dmap),
            case (K =:= nil orelse K =:= []) of
                true -> [nil];
                false -> xal_typed_param_kinds(al_cdr(Ptypes), Smap, Dmap, al_cons(K, Acc))
            end
    end.

%% Zips generic type parameter names with instantiated kind arguments into a substitution map.
xal_make_tp_env(Tps, Ks, Acc) ->
    case ((Tps =:= nil orelse Tps =:= []) orelse (Ks =:= nil orelse Ks =:= [])) of
        true -> Acc;
        false -> xal_make_tp_env(al_cdr(Tps), al_cdr(Ks), al_put(Acc, al_car(Tps), al_car(Ks)))
    end.

%% Resolves a list of field types under a generic type-parameter map into concrete internal kinds.
xal_field_kinds_list_in(Ftypes, TpEnv, Smap, Dmap, Acc) ->
    case (Ftypes =:= nil orelse Ftypes =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xal_field_kinds_list_in(
                al_cdr(Ftypes),
                TpEnv,
                Smap,
                Dmap,
                al_cons(xal_field_type_kind_in(al_car(Ftypes), TpEnv, Smap, Dmap), Acc)
            )
    end.

%% Monomorphic wrapper resolving a struct or variant's field types into internal kinds.
xal_field_kinds_list(Ftypes, Smap, Dmap, Acc) ->
    xal_field_kinds_list_in(Ftypes, nil, Smap, Dmap, Acc).

%% Unifies parallel lists of generic field type templates and actual argument kinds to infer type parameters.
xal_unify_typelist(Fts, Aks, Tps, TpEnv, Smap, Dmap) ->
    case ((Fts =:= nil orelse Fts =:= []) andalso (Aks =:= nil orelse Aks =:= [])) of
        true -> al_cons(true, TpEnv);
        false -> case ((Fts =:= nil orelse Fts =:= []) orelse (Aks =:= nil orelse Aks =:= [])) of
            true -> [nil];
            false -> xal_let_ok(
                (r(xal_unify_type_term(al_car(Fts), al_car(Aks), Tps, TpEnv, Smap, Dmap)))(),
                xal_unify_typelist(al_cdr(Fts), al_cdr(Aks), Tps, r, Smap, Dmap)
            )
        end
    end.

%% Unifies one generic type expression against an inferred argument kind, extending or checking `tp-env`.
xal_unify_type_term(Ft, ArgK, Tps, TpEnv, Smap, Dmap) ->
    case al_truthy(xal_t14_ref_type_p(Ft)) of
        true -> Rk = xal_t14_ref_kind(Ft, TpEnv, Smap, Dmap),
        case (Rk =:= nil orelse Rk =:= []) of
            true -> xal_unify_type_term(al_car(al_cdr(Ft)), ArgK, Tps, TpEnv, Smap, Dmap);
            false -> case al_truthy(xal_kind_boundary_ok_p(ArgK, xal_t14_value_kind(Rk), true)) of
                true -> al_cons(true, TpEnv);
                false -> [nil]
            end
        end;
        false -> case (is_atom(Ft) andalso (not al_null(member(Ft, Tps)))) of
            true -> case maps:is_key(Ft, TpEnv) of
                true ->
                    case (maps:get(Ft, TpEnv, nil) =:= ArgK) of
                        true -> al_cons(true, TpEnv);
                        false -> [nil]
                    end;
                false -> al_cons(true, al_put(TpEnv, Ft, ArgK))
            end;
            false -> case ((is_list(Ft) andalso Ft =/= []) andalso
                al_truthy(xal_proper_list_p(Ft)) andalso
                is_atom(al_car(Ft))) of
                true -> Hs = string:lowercase(al_str(al_car(Ft))),
                Fargs = al_cdr(Ft),
                case ((Hs =:= "list") andalso
                    (xal_proper_list_len(Fargs) =:= 1) andalso
                    al_truthy(xal_list_kind_p(ArgK))) of
                    true -> xal_unify_type_term(al_car(Fargs), al_car(al_cdr(ArgK)), Tps, TpEnv, Smap, Dmap);
                    false -> case ((is_list(ArgK) andalso ArgK =/= []) andalso
                        (al_truthy(xaln_tag_p(ArgK, data)) orelse al_truthy(xaln_tag_p(ArgK, struct))) andalso
                        al_truthy(xaln_tag_p(Ft, al_car(al_cdr(ArgK))))) of
                        true -> Nm = al_car(al_cdr(ArgK)),
                        AllPs = case (al_truthy(xaln_tag_p(ArgK, data)) andalso
                            (not (Dmap =:= nil orelse Dmap =:= [])) andalso
                            maps:is_key(Nm, Dmap)) of
                            true -> xal_darec_all_params(maps:get(Nm, Dmap, nil));
                            false -> case (al_truthy(xaln_tag_p(ArgK, struct)) andalso
                                (not (Smap =:= nil orelse Smap =:= [])) andalso
                                maps:is_key(Nm, Smap)) of
                                true -> xal_srec_all_params(maps:get(Nm, Smap, nil));
                                false -> nil
                            end
                        end,
                        Vfargs = case ((not (AllPs =:= nil orelse AllPs =:= [])) andalso
                            (xal_proper_list_len(Fargs) =:= xal_proper_list_len(AllPs))) of
                            true -> xal_filter_type_args(Fargs, AllPs, nil);
                            false -> Fargs
                        end,
                        case (xal_proper_list_len(Vfargs) =:= xal_proper_list_len(xal_kind_targs(ArgK))) of
                            true -> xal_unify_typelist(Vfargs, xal_kind_targs(ArgK), Tps, TpEnv, Smap, Dmap);
                            false -> [nil]
                        end;
                        false -> [nil]
                    end
                end;
                false -> Fk = xal_field_type_kind_in(Ft, nil, Smap, Dmap),
                case (Fk =:= ArgK) of
                    true -> al_cons(true, TpEnv);
                    false -> [nil]
                end
            end
        end
    end.

%% Materializes the ordered list of inferred type arguments once unification has bound every type parameter.
xal_resolve_targs_from_map(Tps, TpEnv, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not maps:is_key(al_car(Tps), TpEnv)) of
            true -> [nil];
            false -> xal_resolve_targs_from_map(al_cdr(Tps), TpEnv, al_cons(maps:get(al_car(Tps), TpEnv, nil), Acc))
        end
    end.

%% Type-checks constructor arguments while unifying polymorphic type parameters left-to-right for typed emission
%% (an unvalidated argument unifies by its shape; generic payloads are read back as unvalidated).
xal_typed_infer_ctor_args(Args, Ftypes, Tps, TpEnv, Vt, Tsigs, Tenv, Astrs) ->
    case ((Args =:= nil orelse Args =:= []) andalso (Ftypes =:= nil orelse Ftypes =:= [])) of
        true -> [true | al_cons(TpEnv, lists:reverse(Astrs))];
        false -> case ((Args =:= nil orelse Args =:= []) orelse (Ftypes =:= nil orelse Ftypes =:= [])) of
            true -> [nil];
            false -> Ft = al_car(Ftypes),
            Ref = case al_truthy(xal_t14_ref_type_p(Ft)) of
                true -> xal_t14_ref_kind(Ft, TpEnv, xal_tenv_smap(Tenv), xal_tenv_dmap(Tenv));
                false -> nil
            end,
            Ek = case (is_atom(Ft) andalso al_truthy(member(Ft, Tps)) andalso maps:is_key(Ft, TpEnv)) of
                true -> maps:get(Ft, TpEnv, nil);
                false -> nil
            end,
            Ar = xal_typed_expr(al_car(Args), Vt, Tsigs, Tenv, nil, Ek),
            case (Ar =:= nil orelse Ar =:= []) of
                true -> [nil];
                false ->
                    xal_let_ok_or(
                        'xal-fail-cons',
                        (ur(
                            xal_unify_type_term(
                                Ft,
                                xal_strip_utd(al_car(Ar)),
                                Tps,
                                TpEnv,
                                xal_tenv_smap(Tenv),
                                xal_tenv_dmap(Tenv)
                            )
                        ))(),
                        xal_typed_infer_ctor_args(
                            al_cdr(Args),
                            al_cdr(Ftypes),
                            Tps,
                            ur,
                            Vt,
                            Tsigs,
                            Tenv,
                            al_cons(xal_t14_pack(Ref, al_cdr(Ar)), Astrs)
                        )
                    )
            end
        end
    end.

%% Type-checks constructor arguments inside contract terms while unifying generic type parameters (by shape).
xal_contract_infer_ctor_args(Args, Ftypes, Tps, TpEnv, Vt, Tsigs, Tenv, Astrs) ->
    case ((Args =:= nil orelse Args =:= []) andalso (Ftypes =:= nil orelse Ftypes =:= [])) of
        true -> [true | al_cons(TpEnv, lists:reverse(Astrs))];
        false -> case ((Args =:= nil orelse Args =:= []) orelse (Ftypes =:= nil orelse Ftypes =:= [])) of
            true -> [nil];
            false -> Ft = al_car(Ftypes),
            Ref = case al_truthy(xal_t14_ref_type_p(Ft)) of
                true -> xal_t14_ref_kind(Ft, TpEnv, xal_tenv_smap(Tenv), xal_tenv_dmap(Tenv));
                false -> nil
            end,
            Ek = case (is_atom(Ft) andalso al_truthy(member(Ft, Tps)) andalso maps:is_key(Ft, TpEnv)) of
                true -> maps:get(Ft, TpEnv, nil);
                false -> nil
            end,
            Ar = xal_contract_term(al_car(Args), Vt, Tsigs, Tenv, Ek),
            case (Ar =:= nil orelse Ar =:= []) of
                true -> [nil];
                false ->
                    xal_let_ok_or(
                        'xal-fail-cons',
                        (ur(
                            xal_unify_type_term(
                                Ft,
                                xal_strip_utd(al_car(Ar)),
                                Tps,
                                TpEnv,
                                xal_tenv_smap(Tenv),
                                xal_tenv_dmap(Tenv)
                            )
                        ))(),
                        xal_contract_infer_ctor_args(
                            al_cdr(Args),
                            al_cdr(Ftypes),
                            Tps,
                            ur,
                            Vt,
                            Tsigs,
                            Tenv,
                            al_cons(xal_t14_pack(Ref, al_cdr(Ar)), Astrs)
                        )
                    )
            end
        end
    end.

%% PROOF-1: the runtime never checks `bool` guards, so a bool-typed input (param, struct field,
%% data payload, list element) can hold ANY value; only its truthiness is meaningful.  Such values
%% get kind 'tbool (modelled as the Lean Bool "is truthy").  'tbool is accepted ONLY where a truth
%% test happens (if/cond/guard tests, and/or/not operands, contract props).  Every other use
%% (eq/equal, return, t/nil match patterns, stored results) fails the kind checks, i.e. fails closed.
%% Taints untrusted stored/input `bool` kinds into `'tbool` because the runtime does not enforce boolean tags.
xal_taint_kind(K) ->
    case (K =:= bool) of
        true -> tbool;
        false -> K
    end.

%% True for an unvalidated (utd . K) kind.
xal_utd_p(K) ->
    case (is_list(K) andalso K =/= []) of true -> xaln_tag_p(K, utd); false -> nil end.

%% Strip a top-level unvalidated wrapper.
xal_strip_utd(K) ->
    case al_truthy(xal_utd_p(K)) of
        true -> al_cdr(K);
        false -> K
    end.

%% Kind of a value read from an unchecked position (`bool` keeps the truthiness-only 'tbool taint).
xal_utd_kind(K) ->
    case ((K =:= bool) orelse (K =:= tbool)) of
        true -> tbool;
        false -> case ((K =:= nil orelse K =:= []) orelse (K =:= aval) orelse al_truthy(xal_utd_p(K))) of
            true -> K;
            false -> al_cons(utd, K)
        end
    end.

%% True for an unvalidated int.
xal_utd_int_p(K) ->
    case al_truthy(xal_utd_p(K)) of true -> (al_cdr(K) =:= int); false -> nil end.

%% May a value of kind `actual` flow where `expected` is required at a re-validating boundary? Exact kinds, an
%% unvalidated value of the expected (non-bool) kind, a truthiness-only bool where the receiver re-taints it, or a
%% closed symbol union into a closed symbol union, whose membership the receiver proves (xal-t12-symset-flow-ok-p).
xal_kind_boundary_ok_p(Actual, Expected, AllowTbool) ->
    case (Actual =:= Expected) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case case al_truthy(xal_utd_p(Actual)) of
                true ->
                    ((al_cdr(Actual) =:= Expected) andalso (not (Expected =:= bool)));
                false -> nil
            end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case case al_truthy(AllowTbool) of
                        true ->
                            ((Actual =:= tbool) andalso (Expected =:= bool));
                        false -> nil
                    end of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xal_t12_symset_flow_ok_p(xal_strip_utd(Actual), Expected) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xal_t18_kind_flow_ok_p(xal_strip_utd(Actual), Expected)
                            end
                    end
            end
    end.

%% Join of two branch kinds at a control-flow merge: equal kinds, K with (utd . K) -> (utd . K), the union of two
%% closed symbol unions; nil otherwise.
xal_kind_join(A, B) ->
    case (A =:= B) of
        true -> A;
        false -> case (al_truthy(xal_utd_p(A)) andalso (al_cdr(A) =:= B)) of
            true -> A;
            false -> case (al_truthy(xal_utd_p(B)) andalso (al_cdr(B) =:= A)) of
                true -> B;
                false -> case (al_truthy(xal_t12_symset_kind_p(A)) andalso al_truthy(xal_t12_symset_kind_p(B))) of
                    true -> xal_t12_symset_join(A, B);
                    false -> case al_truthy(xal_t18_kind_flow_ok_p(A, B)) of
                        true -> A;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Are two operand kinds admissible for an int arithmetic op or comparison? Both validated ints, or exactly one
%% unvalidated (non-fx only): the runtime raises "Expected integer" on a mixed int/float or non-number operand.
xal_int_operand_pair_ok_p(Ka, Kb, IsFx) ->
    case ((Ka =:= int) andalso (Kb =:= int)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not al_truthy(IsFx)) of
                true ->
                    case case (Ka =:= int) of true -> xal_utd_int_p(Kb); false -> nil end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case al_truthy(xal_utd_int_p(Ka)) of true -> (Kb =:= int); false -> nil end
                    end;
                false -> nil
            end
    end.

%% Result kind of a non-fx int arithmetic op over operand kinds: a validated int when any operand is validated
%% (mixed int/float operands trap), else an unvalidated int (float + float does not trap).
xal_int_arith_kind(Ks) ->
    case al_null(member(int, Ks)) of
        true -> al_cons(utd, int);
        false -> int
    end.

%% Left fold of the model-dependent aUtdInt over translated operands (runtime evaluation order).
xal_utd_arith_fold(Aop, Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            xal_utd_arith_fold(
                Aop,
                al_cdr(Items),
                ("(aUtdInt " ++ xal_lean_str(Aop) ++ " " ++ Acc ++ " " ++ al_car(Items) ++ ")")
            )
    end.

%% Lean term of an int arithmetic op over translated operands `rs` of kinds `ks`: exact Int arithmetic when any
%% operand is a validated int (a non-int operand traps there), else (F1) the model-dependent aUtdInt fold, since float op float
%% does not trap and an exact identity such as v - v = 0 would let a literal pattern or a proof see a wrong value.
xal_int_arith_term(Aop, Ks, Rs) ->
    case al_truthy(xal_utd_p(xal_int_arith_kind(Ks))) of
        true -> xal_utd_arith_fold(Aop, al_cdr(Rs), al_car(Rs));
        false -> case ((Aop =:= "Int.fdiv") orelse (Aop =:= "Int.fmod")) of
            true -> ("(" ++ Aop ++ " " ++ al_nth(0, Rs) ++ " " ++ al_nth(1, Rs) ++ ")");
            false -> xal_fold_infix(Aop, al_cdr(Rs), al_car(Rs))
        end
    end.

%% Checks whether a typed expression result carries either a trusted `'bool` or truthiness-only `'tbool` kind.
xal_boolish_p(R) ->
    case (not (R =:= nil orelse R =:= [])) of
        true ->
            case xaln_tag_p(R, bool) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xaln_tag_p(R, tbool)
            end;
        false -> nil
    end.

%% Lists operators and typed user functions guaranteed to return canonical runtime booleans (`t`/`nil`).
xal_real_bool_head_p(Hd, Tsigs) ->
    (((not (Tsigs =:= nil orelse Tsigs =:= [])) andalso maps:is_key(Hd, Tsigs)) orelse
        (not al_null(member(
            Hd,
            [
                eq,
                equal,
                'not',
                null,
                pairp,
                has,
                'map-has',
                'and',
                'or',
                'if',
                'cond',
                'case',
                match,
                progn,
                'with-arena',
                'let',
                'par-let',
                'let*',
                '->>',
                '<',
                '<=',
                '>',
                '>=',
                '=',
                'fx<',
                'fx<=',
                'fx>',
                'fx>=',
                'fx='
            ]
        )))).

%% A bool-kind result of a call is only trusted (t/nil) for comparison/predicate/control forms and
%% calls to typed user functions; any other producer (accessor, list/vec getter, ...) is arbitrary.
xal_taint_result(Expr, Tsigs, R) ->
    case ((not (R =:= nil orelse R =:= [])) andalso
        (al_car(R) =:= bool) andalso
        (is_list(Expr) andalso Expr =/= []) andalso
        is_atom(al_car(Expr)) andalso
        (not al_truthy(xal_real_bool_head_p(al_car(Expr), Tsigs)))) of
        true -> al_cons(tbool, al_cdr(R));
        false -> R
    end.

%% Tests whether every operand kind in a list is a trusted canonical `'bool` rather than `'tbool`.
xal_kinds_all_real_p(Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case (al_car(Ks) =:= bool) of
            true -> xal_kinds_all_real_p(al_cdr(Ks));
            false -> nil
        end
    end.

%% Returns the last element of a non-empty list of operand kinds (used for `and` result typing).
xal_last_kind(Ks) ->
    case al_null(al_cdr(Ks)) of
        true -> al_car(Ks);
        false -> xal_last_kind(al_cdr(Ks))
    end.

%% and/or VALUE kind: (and ..) yields nil or its LAST operand; (or ..) yields its first truthy operand.
xal_andor_kind(Hd, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> bool;
        false -> case (Hd =:= 'and') of
            true -> xal_last_kind(Ks);
            false -> case al_truthy(xal_kinds_all_real_p(Ks)) of
                true -> bool;
                false -> tbool
            end
        end
    end.

%% Translates operands of `and`/`or` in typed mode, requiring every operand to be `'bool` or `'tbool`.
xal_typed_bool_operands(Args, Vt, Tsigs, Tenv, Ks, Ss) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, al_vec([lists:reverse(Ks), lists:reverse(Ss)]));
        false ->
            R = xal_typed_expr(al_car(Args), Vt, Tsigs, Tenv, nil, bool),
            case al_truthy(xal_boolish_p(R)) of
                true ->
                    xal_typed_bool_operands(
                        al_cdr(Args),
                        Vt,
                        Tsigs,
                        Tenv,
                        al_cons(al_car(R), Ks),
                        al_cons(al_cdr(R), Ss)
                    );
                false -> [nil]
            end
    end.

%% Validates that every operand of a contract-level `and`/`or` is `'bool` or `'tbool`.
xal_contract_bool_operands(Args, Vt, Tsigs, Tenv, Ks) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, lists:reverse(Ks));
        false ->
            R = xal_contract_term(al_car(Args), Vt, Tsigs, Tenv, bool),
            case al_truthy(xal_boolish_p(R)) of
                true -> xal_contract_bool_operands(al_cdr(Args), Vt, Tsigs, Tenv, al_cons(al_car(R), Ks));
                false -> [nil]
            end
    end.

%% Seeds the typed companion's value tracker with parameter kinds (tainting `bool` -> `tbool`), marking a
%% 61-bit fixnum fact only for `i64`/`fixnum` parameters: an exact `int` parameter may hold a bigint, so it
%% is marked exact-int instead and never gains a wrap/trap assumption.
xal_typed_bind_vars(Params, Kinds, Ptypes, Vt, AllowBig) ->
    case ((Params =:= nil orelse Params =:= []) orelse (Kinds =:= nil orelse Kinds =:= [])) of
        true -> Vt;
        false ->
            P = al_car(Params),
            Pt = al_list_head_or(Ptypes, nil),
            K = xal_taint_kind(al_car(Kinds)),
            Vt1 = al_put(Vt, P, K),
            Vt2 = case ((K =:= int) andalso al_truthy(xal_int_exact_type_p(Pt))) of
                true -> xal_vt_mark_exact_int(Vt1, P);
                false -> case ((K =:= int) andalso
                    (AllowBig =:= nil orelse AllowBig =:= []) andalso
                    (not al_truthy(xal_int_exact_type_p(Pt)))) of
                    true -> xal_vt_mark_fix(Vt1, P);
                    false -> Vt1
                end
            end,
            xal_typed_bind_vars(
                al_cdr(Params),
                al_cdr(Kinds),
                case (is_list(Ptypes) andalso Ptypes =/= []) of
                    true -> al_cdr(Ptypes);
                    false -> nil
                end,
                Vt2,
                AllowBig
            )
    end.

%% Formats typed companion parameters as Lean `(__xal_var_x : LeanType)` binders.
xal_fmt_typed_params_loop(Params, Kinds, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> xal_join(lists:reverse(Acc), " ");
        false ->
            Tstr = xal_kind_lean_type(al_car(Kinds)),
            xal_fmt_typed_params_loop(
                al_cdr(Params),
                al_cdr(Kinds),
                al_cons(("(" ++ xal_lean_var(al_car(Params)) ++ " : " ++ Tstr ++ ")"), Acc)
            )
    end.

%% Maps integer arithmetic operators to Lean infix symbols or `Int.fdiv`/`Int.fmod` helpers.
xal_typed_arith_op(Op) ->
    case Op of
        '+' -> "+";
        '-' -> "-";
        '*' -> "*";
        '/' -> "Int.fdiv";
        mod -> "Int.fmod";
        _ -> nil
    end.

%% Maps numeric and fixnum comparison operators to Lean comparison operators.
xal_typed_cmp_op(Op) ->
    case Op of
        '<' -> "<";
        'fx<' -> "<";
        '<=' -> "<=";
        'fx<=' -> "<=";
        '>' -> ">";
        'fx>' -> ">";
        '>=' -> ">=";
        'fx>=' -> ">=";
        '=' -> "=";
        'fx=' -> "=";
        _ -> nil
    end.

%% Translates a list of expressions in typed mode, optionally enforcing a uniform expected kind.
xal_typed_expr_list(Args, Vt, Tsigs, Tenv, ExpectedK, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            R = xal_typed_expr(al_car(Args), Vt, Tsigs, Tenv, nil, ExpectedK),
            case ((R =:= nil orelse R =:= []) orelse
                ((not (ExpectedK =:= nil orelse ExpectedK =:= [])) andalso (not (al_car(R) =:= ExpectedK)))) of
                true -> [nil];
                false -> xal_typed_expr_list(al_cdr(Args), Vt, Tsigs, Tenv, ExpectedK, al_cons(al_cdr(R), Acc))
            end
    end.

%% Translates int-operator operands in typed mode: each must be an int or an unvalidated int (the result kind is
%% xal-int-arith-kind of the returned kinds) -> (cons t (cons kinds lean-strs)) | (cons nil nil).
xal_int_args_typed(Args, Vt, Tsigs, Tenv, Ks, Ss) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> [true | al_cons(lists:reverse(Ks), lists:reverse(Ss))];
        false ->
            R = xal_typed_expr(al_car(Args), Vt, Tsigs, Tenv, nil, int),
            case ((R =:= nil orelse R =:= []) orelse
                (not ((al_car(R) =:= int) orelse al_truthy(xal_utd_int_p(al_car(R)))))) of
                true -> [nil];
                false -> xal_int_args_typed(al_cdr(Args), Vt, Tsigs, Tenv, al_cons(al_car(R), Ks), al_cons(al_cdr(R), Ss))
            end
    end.

%% Translates call arguments against a typed callee's parameter kinds: exact kinds, or an unvalidated value the
%% callee's entry guard (or a constructor's field check) re-validates (xal-kind-boundary-ok-p).
xal_typed_call_args(Args, ParamKinds, Vt, Tsigs, Tenv, Acc) ->
    case ((Args =:= nil orelse Args =:= []) andalso (ParamKinds =:= nil orelse ParamKinds =:= [])) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case ((Args =:= nil orelse Args =:= []) orelse (ParamKinds =:= nil orelse ParamKinds =:= [])) of
            true -> [nil];
            false -> Storage = al_car(ParamKinds),
            Base = xal_t14_value_kind(Storage),
            R = xal_typed_expr(al_car(Args), Vt, Tsigs, Tenv, nil, Base),
            case ((R =:= nil orelse R =:= []) orelse
                (not al_truthy(xal_kind_boundary_ok_p(al_car(R), Base, true)))) of
                true -> [nil];
                false ->
                    xal_typed_call_args(
                        al_cdr(Args),
                        al_cdr(ParamKinds),
                        Vt,
                        Tsigs,
                        Tenv,
                        al_cons(xal_t14_pack(Storage, al_cdr(R)), Acc)
                    )
            end
        end
    end.

%% Collects the set of symbols bound by a parallel `let` header so aliases do not capture shadowed names.
xal_collect_let_bound_set(Binds, Acc) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> Acc;
        false ->
            B = al_car(Binds),
            case ((is_list(B) andalso B =/= []) andalso (xal_proper_list_len(B) =:= 2)) of
                true ->
                    Vs = case is_atom(al_car(B)) of
                        true -> al_car(B);
                        false -> case (al_pairp(al_car(B)) andalso is_atom(al_car(al_car(B)))) of
                            true -> al_car(al_car(B));
                            false -> nil
                        end
                    end,
                    xal_collect_let_bound_set(
                        al_cdr(Binds),
                        case (Vs =:= nil orelse Vs =:= []) of
                            true -> Acc;
                            false -> al_put(Acc, Vs, true)
                        end
                    );
                false -> xal_collect_let_bound_set(al_cdr(Binds), Acc)
            end
    end.

%% Extracts a parallel list of packed-vector exact lengths (`nil` or `N`) from a parameter type list.
% local
xal_param_vlens_list(Ptypes, Acc) ->
    case (Ptypes =:= nil orelse Ptypes =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_param_vlens_list(al_cdr(Ptypes), al_cons(xal_packed_vec_type_len(al_car(Ptypes)), Acc))
    end.

%% Collects `(param . N)` pairs for parameters annotated with length-indexed packed numeric vectors.
% local
xal_vlen_param_facts(Params, Ptypes, Acc) ->
    case ((Params =:= nil orelse Params =:= []) orelse (Ptypes =:= nil orelse Ptypes =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            Vl = xal_packed_vec_type_len(al_car(Ptypes)),
            xal_vlen_param_facts(
                al_cdr(Params),
                al_cdr(Ptypes),
                case (Vl =:= nil orelse Vl =:= []) of
                    true -> Acc;
                    false -> al_cons(al_cons(al_car(Params), Vl), Acc)
                end
            )
    end.

%% Seeds exact vector lengths for length-indexed packed-vector parameters into `vt`.
% local
xal_vt_mark_vlen_params(Vfacts, Vt) ->
    case (Vfacts =:= nil orelse Vfacts =:= []) of
        true -> Vt;
        false ->
            xal_vt_mark_vlen_params(
                al_cdr(Vfacts),
                xal_vt_mark_vlen_exact(Vt, al_car(al_car(Vfacts)), al_cdr(al_car(Vfacts)))
            )
    end.

%% Emits auto-discharged `(_h_vlenN : x.length = K := by ...)` binders on `_typed` definitions.
% local
xal_vlen_typed_binders(Vfacts, Idx, Acc) ->
    case (Vfacts =:= nil orelse Vfacts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Vf = al_car(Vfacts),
            Lv = xal_lean_var(al_car(Vf)),
            Nstr = al_str(al_cdr(Vf)),
            xal_vlen_typed_binders(
                al_cdr(Vfacts),
                al_wrap((Idx + 1)),
                al_cons(("(_h_vlen" ++ al_str(Idx) ++ " : " ++ Lv ++ ".length = " ++ Nstr ++ " := by first | rfl | decide | omega | (simp_all; done) | (simp_all; omega) | (simp_all [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega))"), Acc)
            )
    end.

%% Emits `(_h_vlenN : x.length = K)` hypothesis binders on `_spec` theorems.
% local
xal_vlen_spec_binders(Vfacts, Idx, Acc) ->
    case (Vfacts =:= nil orelse Vfacts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Vf = al_car(Vfacts),
            Lv = xal_lean_var(al_car(Vf)),
            Nstr = al_str(al_cdr(Vf)),
            xal_vlen_spec_binders(
                al_cdr(Vfacts),
                al_wrap((Idx + 1)),
                al_cons(("(_h_vlen" ++ al_str(Idx) ++ " : " ++ Lv ++ ".length = " ++ Nstr ++ ")"), Acc)
            )
    end.

%% Generates ordered `_h_vlen0`, `_h_vlen1`, ... hypothesis names passed from `_spec` to `_typed`.
% local
xal_vlen_arg_names(Vfacts, Idx, Acc) ->
    case (Vfacts =:= nil orelse Vfacts =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_vlen_arg_names(al_cdr(Vfacts), al_wrap((Idx + 1)), al_cons(("_h_vlen" ++ al_str(Idx)), Acc))
    end.

%% Threads `let`/`let*` exact vector-length facts across bindings for return-length verification.
% local
xal_exact_vlen_let_binds(Binds, Vt, VtCur, Tsigs, SeqP, BoundSet) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> VtCur;
        false ->
            B = al_car(Binds),
            Lp = case ((is_list(B) andalso B =/= []) andalso (xal_proper_list_len(B) =:= 2)) of
                true -> xal_let_lhs_parts(al_car(B));
                false -> nil
            end,
            case (Lp =:= nil orelse Lp =:= []) of
                true -> VtCur;
                false ->
                    Vsym = al_at(Lp, 0),
                    Rhs = al_car(al_cdr(B)),
                    EvVt = case al_truthy(SeqP) of
                        true -> VtCur;
                        false -> Vt
                    end,
                    Vt1 = xal_vt_clear_nz(VtCur, Vsym),
                    Vt2 = xal_vt_bind_i64vec_info_in(Vt1, Vsym, Rhs, EvVt, BoundSet),
                    Ex = xal_expr_exact_vec_len(Rhs, EvVt, Tsigs),
                    Vt3 = case (Ex =:= nil orelse Ex =:= []) of
                        true -> Vt2;
                        false -> xal_vt_mark_vlen_exact(Vt2, Vsym, Ex)
                    end,
                    xal_exact_vlen_let_binds(al_cdr(Binds), Vt, Vt3, Tsigs, SeqP, BoundSet)
            end
    end.

%% Returns the statically verified exact length of a packed-vector expression, or nil if unknown.
% local
xal_expr_exact_vec_len(Expr, Vt, Tsigs) ->
    case is_atom(Expr) of
        true -> al_cdr(xal_vec_known_len_range(Expr, Vt));
        false -> case ((is_list(Expr) andalso Expr =/= []) andalso
            al_truthy(xal_proper_list_p(Expr)) andalso
            is_atom(al_car(Expr))) of
            true -> Hd = al_car(Expr),
            Args = al_cdr(Expr),
            Alen = xal_proper_list_len(Args),
            case (((Alen =:= 2) andalso (not al_null(xal_vec_make_max(Hd)))) orelse
                ((Alen =:= 1) andalso (not al_null(xal_vec_from_list_max(Hd))))) of
                true -> al_cdr(xal_vec_known_len_range(Expr, Vt));
                false -> case ((((Hd =:= 'i64-vec-set') orelse
                            (Hd =:= 'i32-vec-set') orelse
                            (Hd =:= 'u8-vec-set') orelse
                            (Hd =:= 'f32-vec-set')) andalso
                        (Alen =:= 3)) orelse
                    ((Hd =:= 'f32-vec-scale') andalso (Alen =:= 2))) of
                    true -> xal_expr_exact_vec_len(al_car(Args), Vt, Tsigs);
                    false -> case (((Hd =:= 'i32-vec-add') orelse (Hd =:= 'f32-vec-add')) andalso (Alen =:= 2)) of
                        true -> La = xal_expr_exact_vec_len(al_nth(0, Args), Vt, Tsigs),
                        Lb = xal_expr_exact_vec_len(al_nth(1, Args), Vt, Tsigs),
                        case ((not (La =:= nil orelse La =:= [])) andalso
                            (not (Lb =:= nil orelse Lb =:= [])) andalso
                            (La == Lb)) of
                            true -> La;
                            false -> nil
                        end;
                        false -> case al_truthy(xal_t21c_vecx_op_p(Hd)) of
                            true -> xal_t21c_exact_vec_len(Hd, Args, Vt, Tsigs);
                            false -> case ((Hd =:= progn) orelse (Hd =:= 'with-arena')) of
                                true -> xal_progn_exact_vec_len(Args, Vt, Tsigs);
                                false -> case ((Hd =:= 'if') andalso (Alen =:= 3)) of
                                    true -> CondE = al_nth(0, Args),
                                    Lt = xal_expr_exact_vec_len(al_nth(1, Args), xal_vt_add_nz_from_pred(CondE, Vt), Tsigs),
                                    Lf = xal_expr_exact_vec_len(al_nth(2, Args), xal_vt_add_nz_from_pred(['not', CondE], Vt), Tsigs),
                                    case ((not (Lt =:= nil orelse Lt =:= [])) andalso
                                        (not (Lf =:= nil orelse Lf =:= [])) andalso
                                        (Lt == Lf)) of
                                        true -> Lt;
                                        false -> nil
                                    end;
                                    false -> case (((Hd =:= 'let') orelse (Hd =:= 'par-let') orelse (Hd =:= 'let*')) andalso
                                        (Alen >= 2) andalso
                                        al_truthy(xal_proper_list_p(al_car(Args)))) of
                                        true -> SeqP = (Hd =:= 'let*'),
                                        Bset = case al_truthy(SeqP) of
                                            true -> nil;
                                            false -> xal_collect_let_bound_set(al_car(Args), #{})
                                        end,
                                        Vt2 = xal_exact_vlen_let_binds(al_car(Args), Vt, Vt, Tsigs, SeqP, Bset),
                                        xal_progn_exact_vec_len(al_cdr(Args), Vt2, Tsigs);
                                        false -> case ((not (Tsigs =:= nil orelse Tsigs =:= [])) andalso maps:is_key(Hd, Tsigs)) of
                                            true -> Sig = maps:get(Hd, Tsigs, nil),
                                            Rvl = al_at(Sig, 3),
                                            Pvlens = al_at(Sig, 2),
                                            case ((not (Rvl =:= nil orelse Rvl =:= [])) andalso
                                                al_truthy(xal_call_vlens_ok_p(Args, Pvlens, Vt, Tsigs))) of
                                                true -> Rvl;
                                                false -> nil
                                            end;
                                            false -> case maps:is_key(Hd, xal_vt_get_map_k(Vt, 14)) of
                                                true -> Ent = maps:get(Hd, xal_vt_get_map_k(Vt, 14), nil),
                                                Rvl_1 = al_car(Ent),
                                                Pvlens_1 = al_cdr(Ent),
                                                case ((not (Rvl_1 =:= nil orelse Rvl_1 =:= [])) andalso
                                                    al_truthy(xal_call_vlens_ok_p(Args, Pvlens_1, Vt, Tsigs))) of
                                                    true -> Rvl_1;
                                                    false -> nil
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
            end;
            false -> nil
        end
    end.

%% Returns the statically verified exact length of the final expression in a `progn` body, or nil.
% local
xal_progn_exact_vec_len(Exprs, Vt, Tsigs) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Exprs)) of
            true -> xal_expr_exact_vec_len(al_car(Exprs), Vt, Tsigs);
            false -> xal_progn_exact_vec_len(al_cdr(Exprs), Vt, Tsigs)
        end
    end.

%% Verifies that every call argument for a length-indexed callee parameter has the exact required length.
% local
xal_call_vlens_ok_p(Args, Pvlens, Vt, Tsigs) ->
    case ((Args =:= nil orelse Args =:= []) andalso (Pvlens =:= nil orelse Pvlens =:= [])) of
        true -> true;
        false -> case ((Args =:= nil orelse Args =:= []) orelse (Pvlens =:= nil orelse Pvlens =:= [])) of
            true -> nil;
            false -> case al_null(al_car(Pvlens)) of
                true -> xal_call_vlens_ok_p(al_cdr(Args), al_cdr(Pvlens), Vt, Tsigs);
                false -> case (xal_expr_exact_vec_len(al_car(Args), Vt, Tsigs) =:= al_car(Pvlens)) of
                    true -> xal_call_vlens_ok_p(al_cdr(Args), al_cdr(Pvlens), Vt, Tsigs);
                    false -> nil
                end
            end
        end
    end.

%% Type-checks and translates `let`/`let*` bindings while propagating fix61, vector-length, and interval facts.
xal_typed_let_binds_in(Binds, Vt, Tsigs, Tenv, SeqP, BoundSet, Pnames, Vstrs, VtCur) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> al_cons(true, al_vec([lists:reverse(Pnames), lists:reverse(Vstrs), VtCur]));
        false ->
            B = al_car(Binds),
            Lp = case ((is_list(B) andalso B =/= []) andalso (xal_proper_list_len(B) =:= 2)) of
                true -> xal_let_lhs_parts(al_car(B));
                false -> nil
            end,
            case (not (Lp =:= nil orelse Lp =:= [])) of
                true ->
                    Vsym = al_at(Lp, 0),
                    HasTy = al_at(Lp, 1),
                    Vty = al_at(Lp, 2),
                    ReqVl = case al_truthy(HasTy) of
                        true -> xal_packed_vec_type_len(Vty);
                        false -> nil
                    end,
                    Ek = case (HasTy =:= nil orelse HasTy =:= []) of
                        true -> nil;
                        false -> xal_type_kind(Vty, xal_tenv_smap(Tenv), xal_tenv_dmap(Tenv))
                    end,
                    case (al_truthy(HasTy) andalso (Ek =:= nil orelse Ek =:= [])) of
                        true -> [nil];
                        false ->
                            EvVt = case al_truthy(SeqP) of
                                true -> VtCur;
                                false -> Vt
                            end,
                            R = xal_typed_expr(al_car(al_cdr(B)), EvVt, Tsigs, Tenv, nil, Ek),
                            RhsVl = xal_expr_exact_vec_len(al_car(al_cdr(B)), EvVt, Tsigs),
                            case ((R =:= nil orelse R =:= []) orelse
                                ((not (Ek =:= nil orelse Ek =:= [])) andalso (not (al_car(R) =:= Ek))) orelse
                                ((not (ReqVl =:= nil orelse ReqVl =:= [])) andalso (not (RhsVl =:= ReqVl)))) of
                                true -> [nil];
                                false ->
                                    Vt1 = xal_vt_put_var(VtCur, Vsym, al_car(R)),
                                    Vt1x = case (al_truthy(HasTy) andalso al_truthy(xal_int_exact_type_p(Vty))) of
                                        true -> xal_vt_mark_exact_int(Vt1, Vsym);
                                        false -> Vt1
                                    end,
                                    Vt2a = case (al_truthy(xaln_tag_p(R, int)) andalso al_truthy(xal_fix61_expr_p(al_car(al_cdr(B)), EvVt))) of
                                        true -> xal_vt_mark_fix(Vt1x, Vsym);
                                        false -> Vt1x
                                    end,
                                    Vt2b = xal_vt_bind_i64vec_info_in(Vt2a, Vsym, al_car(al_cdr(B)), EvVt, BoundSet),
                                    Vt2 = case (RhsVl =:= nil orelse RhsVl =:= []) of
                                        true -> Vt2b;
                                        false -> xal_vt_mark_vlen_exact(Vt2b, Vsym, RhsVl)
                                    end,
                                    xal_typed_let_binds_in(
                                        al_cdr(Binds),
                                        Vt,
                                        Tsigs,
                                        Tenv,
                                        SeqP,
                                        BoundSet,
                                        al_cons(xal_lean_var(Vsym), Pnames),
                                        al_cons(al_cdr(R), Vstrs),
                                        Vt2
                                    )
                            end
                    end;
                false -> [nil]
            end
    end.

%% Wrapper around `xal-typed-let-binds-in` computing the parallel bound-name set when not sequential.
xal_typed_let_binds(Binds, Vt, Tsigs, Tenv, SeqP, Pnames, Vstrs, VtCur) ->
    BoundSet = case al_truthy(SeqP) of
        true -> nil;
        false -> xal_collect_let_bound_set(Binds, #{})
    end,
    xal_typed_let_binds_in(Binds, Vt, Tsigs, Tenv, SeqP, BoundSet, Pnames, Vstrs, VtCur).

%% Emits sequential typed `let*` bindings as nested Lean `let` expressions.
xal_typed_let_star_emit(Pnames, Vstrs, Bstr) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> Bstr;
        false -> ("(let " ++ al_car(Pnames) ++ " := " ++ al_car(Vstrs) ++ "; " ++ xal_typed_let_star_emit(al_cdr(Pnames), al_cdr(Vstrs), Bstr) ++ ")")
    end.

%% Emits sequential typed `progn` expressions, discarding intermediate values with `let _ := ...;`.
xal_typed_progn(Exprs, Vt, Tsigs, Tenv, ExpectedK) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Exprs)) of
            true -> xal_typed_expr(al_car(Exprs), Vt, Tsigs, Tenv, nil, ExpectedK);
            false -> R1 = xal_typed_expr(al_car(Exprs), Vt, Tsigs, Tenv, nil, nil),
            R2 = xal_typed_progn(al_cdr(Exprs), Vt, Tsigs, Tenv, ExpectedK),
            case ((R1 =:= nil orelse R1 =:= []) orelse (R2 =:= nil orelse R2 =:= [])) of
                true -> nil;
                false -> al_cons(al_car(R2), ("(let _ := " ++ al_cdr(R1) ++ "; " ++ al_cdr(R2) ++ ")"))
            end
        end
    end.

%% Recognizes an unshadowed `t` branch in typed `cond` as the unconditional fallback.
xal_typed_cond_default_p(Test, Vt, Tenv) ->
    ((Test =:= true) andalso (not maps:is_key(Test, Vt))).

%% Translates typed `cond` into Lean dependent `if _h : ...` chains while propagating branch refinements.
xal_typed_cond(Clauses, Vt, Tsigs, Tenv, ExpectedK) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true ->
            case ((not (ExpectedK =:= nil orelse ExpectedK =:= [])) andalso
                al_truthy(xal_list_kind_p(ExpectedK))) of
                true -> al_cons(ExpectedK, ("([] : " ++ xal_kind_lean_type(ExpectedK) ++ ")"));
                false -> case (ExpectedK =:= bool) of
                    true -> al_cons(bool, "false");
                    false -> nil
                end
            end;
        false ->
            Cl = al_car(Clauses),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xal_proper_list_p(Cl)))) of
                true -> nil;
                false ->
                    Test = al_car(Cl),
                    Body = al_cdr(Cl),
                    IsDefault = xal_typed_cond_default_p(Test, Vt, Tenv),
                    VtThen = case al_truthy(IsDefault) of
                        true -> Vt;
                        false -> xal_vt_add_nz_from_pred(Test, Vt)
                    end,
                    Rb0 = case ((Body =:= nil orelse Body =:= []) andalso al_truthy(IsDefault)) of
                        true -> case ((ExpectedK =:= nil orelse ExpectedK =:= []) orelse (ExpectedK =:= bool)) of
                            true -> al_cons(bool, "true");
                            false -> nil
                        end;
                        false -> case (Body =:= nil orelse Body =:= []) of
                            true -> xal_typed_expr(Test, Vt, Tsigs, Tenv, nil, ExpectedK);
                            false -> xal_typed_progn(Body, VtThen, Tsigs, Tenv, ExpectedK)
                        end
                    end,
                    case al_truthy(IsDefault) of
                        true -> Rb0;
                        false ->
                            Rc = xal_typed_expr(Test, Vt, Tsigs, Tenv, true, bool),
                            VtElse = xal_vt_add_nz_from_pred(['not', Test], Vt),
                            ExpRest = case (not (ExpectedK =:= nil orelse ExpectedK =:= [])) of
                                true -> ExpectedK;
                                false -> case (Rb0 =:= nil orelse Rb0 =:= []) of
                                    true -> nil;
                                    false -> al_car(Rb0)
                                end
                            end,
                            Rr = xal_typed_cond(al_cdr(Clauses), VtElse, Tsigs, Tenv, ExpRest),
                            Rb = case ((Rb0 =:= nil orelse Rb0 =:= []) andalso
                                (not (Rr =:= nil orelse Rr =:= [])) andalso
                                (ExpectedK =:= nil orelse ExpectedK =:= [])) of
                                true ->
                                    case (Body =:= nil orelse Body =:= []) of
                                        true -> xal_typed_expr(Test, Vt, Tsigs, Tenv, nil, al_car(Rr));
                                        false -> xal_typed_progn(Body, VtThen, Tsigs, Tenv, al_car(Rr))
                                    end;
                                false -> Rb0
                            end,
                            case ((not (Rc =:= nil orelse Rc =:= [])) andalso
                                al_truthy(xal_boolish_p(Rc)) andalso
                                (not (Rb =:= nil orelse Rb =:= [])) andalso
                                (not (Rr =:= nil orelse Rr =:= [])) andalso
                                (not al_null(xal_kind_join(al_car(Rb), al_car(Rr))))) of
                                true -> al_cons(xal_kind_join(al_car(Rb), al_car(Rr)), ("(if _h : " ++ al_cdr(Rc) ++ " then " ++ al_cdr(Rb) ++ " else " ++ al_cdr(Rr) ++ ")"));
                                false -> nil
                            end
                    end
            end
    end.

%% Translates one typed `case` datum literal against validated scalar scrutinee kind `sk` (`'int`, `'str`, or `'bool`).
xal_typed_case_one_key(K, Svar, Sk) ->
    case (al_truthy(xal_t12_symish_p(Sk)) andalso al_truthy(xal_t12_sym_ok_p(K))) of
        true -> ("(" ++ Svar ++ " = (AVal.sym " ++ xal_lean_str(al_str(K)) ++ "))");
        false -> case ((Sk =:= int) andalso is_number(K) andalso al_truthy(xal_safe_const_for_cmp(K, nil))) of
            true -> ("(" ++ Svar ++ " = " ++ case (K < 0) of
    true -> ("(" ++ al_str(K) ++ " : Int)");
    false -> ("(" ++ al_str(K) ++ " : Int)")
end ++ ")");
            false -> case ((Sk =:= str) andalso is_list(K)) of
                true -> ("(" ++ Svar ++ " = " ++ xal_lean_bytes(K) ++ ")");
                false -> case ((Sk =:= bool) andalso ((K =:= nil orelse K =:= []) orelse (K =:= true))) of
                    true -> ("(" ++ Svar ++ " = " ++ case (K =:= nil orelse K =:= []) of
    true -> "false";
    false -> "true"
end ++ ")");
                    false -> nil
                end
            end
        end
    end.

%% Builds a Lean `∨`-disjunction matching `svar` against every datum in `ks` (or nil on type mismatch).
xal_typed_case_keys_cond(Ks, Svar, Sk, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true ->
            Xs = lists:reverse(Acc),
            case (Xs =:= nil orelse Xs =:= []) of
                true -> nil;
                false -> xal_fold_infix("∨", al_cdr(Xs), al_car(Xs))
            end;
        false ->
            C = xal_typed_case_one_key(al_car(Ks), Svar, Sk),
            case (C =:= nil orelse C =:= []) of
                true -> nil;
                false -> xal_typed_case_keys_cond(al_cdr(Ks), Svar, Sk, al_cons(C, Acc))
            end
    end.

%% Translates typed `case` clauses sequentially into Lean dependent `if _h : ...` chains with int refinements.
xal_typed_case_clauses(Clauses, Svar, Sref, Sk, Vt, Tsigs, Tenv, ExpectedK) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true ->
            case ((not (ExpectedK =:= nil orelse ExpectedK =:= [])) andalso
                al_truthy(xal_list_kind_p(ExpectedK))) of
                true -> al_cons(ExpectedK, ("([] : " ++ xal_kind_lean_type(ExpectedK) ++ ")"));
                false -> case (ExpectedK =:= bool) of
                    true -> al_cons(bool, "false");
                    false -> nil
                end
            end;
        false ->
            Cl = al_car(Clauses),
            Keys = al_car(Cl),
            Body = al_cdr(Cl),
            case ((Keys =:= 'else') orelse (Keys =:= true)) of
                true -> xal_typed_progn(Body, Vt, Tsigs, Tenv, ExpectedK);
                false -> case (Keys =:= nil orelse Keys =:= []) of
                    true -> xal_typed_case_clauses(al_cdr(Clauses), Svar, Sref, Sk, Vt, Tsigs, Tenv, ExpectedK);
                    false -> Klist = case ((is_list(Keys) andalso Keys =/= []) andalso al_truthy(xal_proper_list_p(Keys))) of
                        true -> Keys;
                        false -> [Keys]
                    end,
                    Cstr = xal_typed_case_keys_cond(Klist, Svar, Sk, nil),
                    case (Cstr =:= nil orelse Cstr =:= []) of
                        true -> nil;
                        false ->
                            SingleInt = ((Sk =:= int) andalso
                                is_atom(Sref) andalso
                                al_null(al_cdr(Klist)) andalso
                                is_number(al_car(Klist))),
                            VtThen = case al_truthy(SingleInt) of
                                true -> xal_vt_add_nz_from_pred(['=', Sref, al_car(Klist)], Vt);
                                false -> Vt
                            end,
                            VtElse = case al_truthy(SingleInt) of
                                true -> xal_vt_add_nz_from_pred(['not', ['=', Sref, al_car(Klist)]], Vt);
                                false -> Vt
                            end,
                            Rb0 = xal_typed_progn(Body, VtThen, Tsigs, Tenv, ExpectedK),
                            ExpRest = case (not (ExpectedK =:= nil orelse ExpectedK =:= [])) of
                                true -> ExpectedK;
                                false -> case (Rb0 =:= nil orelse Rb0 =:= []) of
                                    true -> nil;
                                    false -> al_car(Rb0)
                                end
                            end,
                            Rr = xal_typed_case_clauses(al_cdr(Clauses), Svar, Sref, Sk, VtElse, Tsigs, Tenv, ExpRest),
                            Rb = case ((Rb0 =:= nil orelse Rb0 =:= []) andalso
                                (not (Rr =:= nil orelse Rr =:= [])) andalso
                                (ExpectedK =:= nil orelse ExpectedK =:= [])) of
                                true -> xal_typed_progn(Body, VtThen, Tsigs, Tenv, al_car(Rr));
                                false -> Rb0
                            end,
                            case ((not (Rb =:= nil orelse Rb =:= [])) andalso
                                (not (Rr =:= nil orelse Rr =:= [])) andalso
                                (not al_null(xal_kind_join(al_car(Rb), al_car(Rr))))) of
                                true -> al_cons(xal_kind_join(al_car(Rb), al_car(Rr)), ("(if _h : " ++ Cstr ++ " then " ++ al_cdr(Rb) ++ " else " ++ al_cdr(Rr) ++ ")"));
                                false -> nil
                            end
                    end
                end
            end
    end.

%% Translates a typed `case` expression over a validated scalar scrutinee (`int`, `str`, or `bool`) into Lean.
xal_typed_case(Scrut, Clauses, Vt, Tsigs, Tenv, ExpectedK) ->
    case ((Clauses =:= nil orelse Clauses =:= []) orelse
        (not al_truthy(xal_valid_case_clauses_p(Clauses, nil)))) of
        true -> nil;
        false ->
            Rs = xal_typed_expr(Scrut, Vt, Tsigs, Tenv, nil, nil),
            case (Rs =:= nil orelse Rs =:= []) of
                true -> nil;
                false ->
                    Sk = al_car(Rs),
                    case (not ((Sk =:= int) orelse (Sk =:= str) orelse (Sk =:= bool) orelse al_truthy(xal_t12_symish_p(Sk)))) of
                        true -> nil;
                        false ->
                            UseLet = (not (is_atom(Scrut) andalso maps:is_key(Scrut, Vt))),
                            Svar = case al_truthy(UseLet) of
                                true -> "__xal_tc";
                                false -> al_cdr(Rs)
                            end,
                            Sref = case al_truthy(UseLet) of
                                true -> nil;
                                false -> Scrut
                            end,
                            Cls2 = case is_atom(Scrut) of
                                true -> xal_t12_case_exhaustive_else(Clauses, Sk);
                                false -> Clauses
                            end,
                            Res = xal_typed_case_clauses(Cls2, Svar, Sref, Sk, Vt, Tsigs, Tenv, ExpectedK),
                            case (Res =:= nil orelse Res =:= []) of
                                true -> nil;
                                false -> case al_truthy(UseLet) of
                                    true -> al_cons(al_car(Res), ("(let __xal_tc := " ++ al_cdr(Rs) ++ "; " ++ al_cdr(Res) ++ ")"));
                                    false -> Res
                                end
                            end
                    end
            end
    end.

%% Checks whether every sub-pattern in a struct/constructor argument list is irrefutable.
xal_pat_list_irrefutable_p(Pats, Tenv) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> true;
        false -> case al_truthy(xal_pat_irrefutable_p(al_car(Pats), Tenv)) of
            true -> xal_pat_list_irrefutable_p(al_cdr(Pats), Tenv);
            false -> nil
        end
    end.

%% Is a top-level match pattern a catch-all (`_`, `else`, `t`, or a variable binder rather than a nullary
%% constructor)? Used to fail closed on unvalidated ADT/struct scrutinees.
xal_pat_catch_all_like_p(Pat, Tenv) ->
    case ((Pat =:= '_') orelse (Pat =:= 'else') orelse (Pat =:= true)) of
        true -> true;
        false -> case (is_atom(Pat) andalso (not (Pat =:= nil orelse Pat =:= []))) of
            true -> Vmap = xal_tenv_vmap(Tenv),
            (not ((not (Vmap =:= nil orelse Vmap =:= [])) andalso
    maps:is_key(Pat, Vmap) andalso
    al_null(al_at(maps:get(Pat, Vmap, nil), 2))));
            false -> nil
        end
    end.

%% Determines whether a pattern always matches (wildcard, variable binder, or irrefutable single-ctor struct).
xal_pat_irrefutable_p(Pat, Tenv) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse (Pat =:= true)) of
        true -> nil;
        false -> case (Pat =:= '_') of
            true -> true;
            false -> case is_atom(Pat) of
                true -> Vmap = xal_tenv_vmap(Tenv),
                case ((not (Vmap =:= nil orelse Vmap =:= [])) andalso
                    maps:is_key(Pat, Vmap) andalso
                    al_null(al_at(maps:get(Pat, Vmap, nil), 2))) of
                    true -> nil;
                    false -> true
                end;
                false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                    al_truthy(xal_proper_list_p(Pat)) andalso
                    is_atom(al_car(Pat))) of
                    true -> Smap = xal_tenv_smap(Tenv),
                    case ((not (Smap =:= nil orelse Smap =:= [])) andalso
                        maps:is_key(al_car(Pat), Smap) andalso
                        al_truthy(al_at(maps:get(al_car(Pat), Smap, nil), 3))) of
                        true -> xal_pat_list_irrefutable_p(al_cdr(Pat), Tenv);
                        false -> nil
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Returns the ADT variant name exhaustively covered by a pattern whose sub-patterns are all irrefutable.
xal_pat_top_ctor_covered(Pat, Tenv) ->
    Vmap = xal_tenv_vmap(Tenv),
    case (is_atom(Pat) andalso
        (not (Vmap =:= nil orelse Vmap =:= [])) andalso
        maps:is_key(Pat, Vmap) andalso
        al_null(al_at(maps:get(Pat, Vmap, nil), 2))) of
        true -> al_at(maps:get(Pat, Vmap, nil), 1);
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso
            al_truthy(xal_proper_list_p(Pat)) andalso
            is_atom(al_car(Pat)) andalso
            (not (Vmap =:= nil orelse Vmap =:= [])) andalso
            maps:is_key(al_car(Pat), Vmap) andalso
            al_truthy(xal_pat_list_irrefutable_p(al_cdr(Pat), Tenv))) of
            true -> al_at(maps:get(al_car(Pat), Vmap, nil), 1);
            false -> nil
        end
    end.

%% Checks whether a set of covered variant names includes every constructor of an ADT.
xal_all_variants_covered_p(Vs, SeenCtors) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> true;
        false -> case maps:is_key(al_at(al_car(Vs), 0), SeenCtors) of
            true -> xal_all_variants_covered_p(al_cdr(Vs), SeenCtors);
            false -> nil
        end
    end.

%% Tests whether remaining match clauses contain an unguarded catch-all arm for exhaustiveness checking.
xal_clauses_have_fallback_p(Clauses, Tenv) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> nil;
        false ->
            Item = al_car(Clauses),
            Cl = case (is_tuple(Item) andalso element(1, Item) =:= al_vec) of
                true -> al_at(Item, 0);
                false -> Item
            end,
            FromOr = case (is_tuple(Item) andalso element(1, Item) =:= al_vec) of
                true -> al_at(Item, 1);
                false -> nil
            end,
            Sr = xal_split_match_clause(Cl),
            case ((not al_null(al_at(Sr, 0))) andalso al_null(al_at(Sr, 2))) of
                true ->
                    P = al_at(Sr, 1),
                    case ((not (al_truthy(FromOr) andalso al_truthy(xal_pat_or_lit_t_p(P)))) andalso
                        (al_truthy(xal_pat_irrefutable_p(P, Tenv)) orelse
                            ((P =:= true) andalso (is_list(Clauses) andalso Clauses =/= [])))) of
                        true -> true;
                        false -> xal_clauses_have_fallback_p(al_cdr(Clauses), Tenv)
                    end;
                false -> xal_clauses_have_fallback_p(al_cdr(Clauses), Tenv)
            end
    end.

%% Collects all ADT constructor names exhaustively matched by unguarded arms in a clause list.
xal_clauses_collect_top_ctors(Clauses, Tenv, M) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> M;
        false ->
            Item = al_car(Clauses),
            Cl = case (is_tuple(Item) andalso element(1, Item) =:= al_vec) of
                true -> al_at(Item, 0);
                false -> Item
            end,
            Sr = xal_split_match_clause(Cl),
            case ((not al_null(al_at(Sr, 0))) andalso al_null(al_at(Sr, 2))) of
                true ->
                    Vn = xal_pat_top_ctor_covered(al_at(Sr, 1), Tenv),
                    xal_clauses_collect_top_ctors(
                        al_cdr(Clauses),
                        Tenv,
                        case (Vn =:= nil orelse Vn =:= []) of
                            true -> M;
                            false -> al_put(M, Vn, true)
                        end
                    );
                false -> xal_clauses_collect_top_ctors(al_cdr(Clauses), Tenv, M)
            end
    end.

%% Filters previously seen guarded-arm constructors to those not covered by any later unguarded arm.
xal_filter_missing_unguarded(Seen, RemCtors, Acc) ->
    case (Seen =:= nil orelse Seen =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Item = al_car(Seen),
            Vn = al_car(Item),
            Cl = al_cdr(Item),
            xal_filter_missing_unguarded(
                al_cdr(Seen),
                RemCtors,
                case maps:is_key(Vn, RemCtors) of
                    true -> Acc;
                    false -> al_cons(Cl, Acc)
                end
            )
    end.

%% Lowers constructor fields, opening proof-carrying payloads and leaving ordinary fields unvalidated.
xal_typed_match_subpats(Pats, Ftypes, TpEnv, Vt, Tenv, Acc) ->
    case ((Pats =:= nil orelse Pats =:= []) andalso (Ftypes =:= nil orelse Ftypes =:= [])) of
        true -> al_cons(true, al_vec([lists:reverse(Acc), Vt]));
        false -> case ((Pats =:= nil orelse Pats =:= []) orelse (Ftypes =:= nil orelse Ftypes =:= [])) of
            true -> [nil];
            false -> Smap = xal_tenv_smap(Tenv),
            Dmap = xal_tenv_dmap(Tenv),
            Fk = xal_field_type_kind_in(al_car(Ftypes), TpEnv, Smap, Dmap),
            xal_let_ok_or(
                'xal-fail-cons',
                (pinfo(xal_t14_subpat(al_car(Pats), Fk, Vt, Tenv)))(),
                begin
                    Pstr = al_at(pinfo, 0),
                    Vt1 = al_at(pinfo, 1),
                    Seg = case al_truthy(xal_str_contains_p(Pstr, " ")) of
                        true -> ("(" ++ Pstr ++ ")");
                        false -> Pstr
                    end,
                    xal_typed_match_subpats(al_cdr(Pats), al_cdr(Ftypes), TpEnv, Vt1, Tenv, al_cons(Seg, Acc))
                end
            )
        end
    end.

%% Compiles a typed Alien `match` pattern into native Lean pattern syntax and extends `vt` with bound vars. An
%% unvalidated (utd) scrutinee is matched on its stripped kind while variable binders keep the utd kind.
xal_typed_match_pat(Pat, ExpectedK, Vt, Tenv, TopP, IsLast) ->
    xal_typed_match_pat_core(Pat, xal_strip_utd(ExpectedK), ExpectedK, Vt, Tenv, TopP, IsLast).

%% Is `pat` a literal match pattern (number, string, t/nil or a quoted datum)?
xal_literal_pat_p(Pat) ->
    case (Pat =:= nil orelse Pat =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Pat =:= true) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case is_number(Pat) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case is_list(Pat) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (is_list(Pat) andalso Pat =/= []) of true -> xaln_tag_p(Pat, quote); false -> nil end
                            end
                    end
            end
    end.

%% Pattern compiler behind xal-typed-match-pat: `expected-k` drives the structural checks, `bind-k` is the kind a
%% variable pattern binds (the possibly-unvalidated scrutinee kind).
xal_typed_match_pat_core(Pat, ExpectedK, BindK, Vt, Tenv, TopP, IsLast) ->
    case (al_truthy(TopP) andalso
        ((Pat =:= '_') orelse
            ((Pat =:= true) andalso
                (is_list(ExpectedK) andalso ExpectedK =/= []) andalso
                al_truthy(xaln_tag_p(ExpectedK, data))))) of
        true -> al_cons(true, al_vec(["_", Vt]));
        false -> case (al_truthy(xal_utd_p(BindK)) andalso al_truthy(xal_literal_pat_p(Pat))) of
            true -> [nil];
            false -> case (Pat =:= nil orelse Pat =:= []) of
                true -> case (ExpectedK =:= bool) of
                    true -> al_cons(true, al_vec(["false", Vt]));
                    false -> [nil]
                end;
                false -> case (Pat =:= true) of
                    true -> case (ExpectedK =:= bool) of
                        true -> al_cons(true, al_vec(["true", Vt]));
                        false -> [nil]
                    end;
                    false -> case is_number(Pat) of
                        true -> case (ExpectedK =:= int) of
                            true -> al_cons(true, al_vec([xal_lean_int(Pat), Vt]));
                            false -> [nil]
                        end;
                        false -> case is_list(Pat) of
                            true -> case (ExpectedK =:= str) of
                                true -> al_cons(true, al_vec([xal_lean_bytes_pat(Pat), Vt]));
                                false -> [nil]
                            end;
                            false -> case is_atom(Pat) of
                                true -> Vmap = xal_tenv_vmap(Tenv),
                                case (Pat =:= '_') of
                                    true -> al_cons(true, al_vec(["_", Vt]));
                                    false -> case ((not (Vmap =:= nil orelse Vmap =:= [])) andalso
                                        maps:is_key(Pat, Vmap) andalso
                                        al_null(al_at(maps:get(Pat, Vmap, nil), 2)) andalso
                                        (is_list(ExpectedK) andalso ExpectedK =/= []) andalso
                                        al_truthy(xaln_tag_p(ExpectedK, data)) andalso
                                        (al_car(al_cdr(ExpectedK)) =:= al_at(maps:get(Pat, Vmap, nil), 0))) of
                                        true -> Vi = maps:get(Pat, Vmap, nil),
                                        al_cons(true, al_vec([("." ++ xal_lean_variant_ident(al_at(Vi, 1))), Vt]));
                                        false -> al_cons(true, al_vec([xal_lean_var(Pat), xal_vt_put_var(Vt, Pat, BindK)]))
                                    end
                                end;
                                false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                                    al_truthy(xal_proper_list_p(Pat)) andalso
                                    is_atom(al_car(Pat))) of
                                    true -> Hd = al_car(Pat),
                                    Args = al_cdr(Pat),
                                    Vmap_1 = xal_tenv_vmap(Tenv),
                                    Smap = xal_tenv_smap(Tenv),
                                    case ((Hd =:= quote) andalso (xal_proper_list_len(Args) =:= 1)) of
                                        true -> Q = al_car(Args),
                                        case ((Q =:= nil orelse Q =:= []) andalso (ExpectedK =:= bool)) of
                                            true -> al_cons(true, al_vec(["false", Vt]));
                                            false -> case ((Q =:= true) andalso (ExpectedK =:= bool)) of
                                                true -> al_cons(true, al_vec(["true", Vt]));
                                                false -> case (is_number(Q) andalso (ExpectedK =:= int)) of
                                                    true -> al_cons(true, al_vec([xal_lean_int(Q), Vt]));
                                                    false -> case (is_list(Q) andalso (ExpectedK =:= str)) of
                                                        true -> al_cons(true, al_vec([xal_lean_bytes_pat(Q), Vt]));
                                                        false -> [nil]
                                                    end
                                                end
                                            end
                                        end;
                                        false -> case ((not (Vmap_1 =:= nil orelse Vmap_1 =:= [])) andalso maps:is_key(Hd, Vmap_1)) of
                                            true -> Vi_1 = maps:get(Hd, Vmap_1, nil),
                                            Tname = al_at(Vi_1, 0),
                                            Vname = al_at(Vi_1, 1),
                                            Fields = al_at(Vi_1, 2),
                                            Ftypes = al_at(Vi_1, 3),
                                            Tps = al_at(Vi_1, 4),
                                            case (not ((is_list(ExpectedK) andalso ExpectedK =/= []) andalso
                                                al_truthy(xaln_tag_p(ExpectedK, data)) andalso
                                                (al_car(al_cdr(ExpectedK)) =:= Tname) andalso
                                                (xal_proper_list_len(Args) =:= xal_proper_list_len(Fields)))) of
                                                true -> [nil];
                                                false ->
                                                    TpEnv = xal_make_tp_env(Tps, xal_kind_targs(ExpectedK), #{}),
                                                    xal_let_ok_or(
                                                        'xal-fail-cons',
                                                        (sinfo(xal_typed_match_subpats(Args, Ftypes, TpEnv, Vt, Tenv, nil)))(),
                                                        begin
                                                            Pstrs = al_at(sinfo, 0),
                                                            Vt1 = al_at(sinfo, 1),
                                                            Vn = xal_lean_variant_ident(Vname),
                                                            Pstr = case (Pstrs =:= nil orelse Pstrs =:= []) of
                                                                true -> ("." ++ Vn);
                                                                false -> ("." ++ Vn ++ " " ++ xal_join(Pstrs, " "))
                                                            end,
                                                            al_cons(true, al_vec([Pstr, Vt1]))
                                                        end
                                                    )
                                            end;
                                            false -> case (al_truthy(xal_utd_p(BindK)) andalso
                                                (not (Smap =:= nil orelse Smap =:= [])) andalso
                                                maps:is_key(Hd, Smap)) of
                                                true -> [nil];
                                                false -> case ((not (Smap =:= nil orelse Smap =:= [])) andalso
                                                    maps:is_key(Hd, Smap) andalso
                                                    al_truthy(al_at(maps:get(Hd, Smap, nil), 3))) of
                                                    true -> Srec = maps:get(Hd, Smap, nil),
                                                    Fields_1 = al_at(Srec, 1),
                                                    Ftypes_1 = al_at(Srec, 2),
                                                    Tps_1 = al_at(Srec, 4),
                                                    case (not ((is_list(ExpectedK) andalso ExpectedK =/= []) andalso
                                                        al_truthy(xaln_tag_p(ExpectedK, struct)) andalso
                                                        (al_car(al_cdr(ExpectedK)) =:= Hd) andalso
                                                        (xal_proper_list_len(Args) =:= xal_proper_list_len(Fields_1)))) of
                                                        true -> [nil];
                                                        false ->
                                                            TpEnv_1 = xal_make_tp_env(Tps_1, xal_kind_targs(ExpectedK), #{}),
                                                            xal_let_ok_or(
                                                                'xal-fail-cons',
                                                                (sinfo(xal_typed_match_subpats(Args, Ftypes_1, TpEnv_1, Vt, Tenv, nil)))(),
                                                                begin
                                                                    Pstrs_1 = al_at(sinfo, 0),
                                                                    Vt1_1 = al_at(sinfo, 1),
                                                                    al_cons(true, al_vec([("⟨" ++ xal_join(Pstrs_1, ", ") ++ "⟩"), Vt1_1]))
                                                                end
                                                            )
                                                    end;
                                                    false -> [nil]
                                                end
                                            end
                                        end
                                    end;
                                    false -> [nil]
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Classifies a literal boolean pattern (`t`, `nil`, `'t`, `'nil`) for match exhaustiveness tracking.
xal_pat_bool_lit(Pat) ->
    case (Pat =:= nil orelse Pat =:= []) of
        true -> bool_false;
        false -> case (Pat =:= true) of
            true -> bool_true;
            false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                al_truthy(xal_proper_list_p(Pat)) andalso
                al_truthy(xaln_tag_p(Pat, quote)) andalso
                (xal_proper_list_len(Pat) =:= 2)) of
                true -> Q = al_car(al_cdr(Pat)),
                case (Q =:= nil orelse Q =:= []) of
                    true -> bool_false;
                    false -> case (Q =:= true) of
                        true -> bool_true;
                        false -> nil
                    end
                end;
                false -> nil
            end
        end
    end.

%% Verifies that a typed `match` exhaustively covers its scrutinee (via wildcard, both bools, or all ADT variants).
xal_match_cov_complete_p(Sk, SeenCtors, CovWild, Tenv) ->
    case al_truthy(CovWild) of
        true -> true;
        false -> case (Sk =:= bool) of
            true -> (maps:is_key(bool_true, SeenCtors) andalso maps:is_key(bool_false, SeenCtors));
            false -> case ((is_list(Sk) andalso Sk =/= []) andalso al_truthy(xaln_tag_p(Sk, data))) of
                true -> Drec = maps:get(al_car(al_cdr(Sk)), xal_tenv_dmap(Tenv), nil),
                case (not (Drec =:= nil orelse Drec =:= [])) of
                    true ->
                        xal_all_variants_covered_p(al_at(Drec, 1), SeenCtors);
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% True iff pattern `p` is catch-all-like (including inside `(or ...)` alternatives) for V-05 nested-payload checks.
xal_pat_wild_or_p(P, Tenv) ->
    case al_truthy(xal_pat_catch_all_like_p(P, Tenv)) of
        true -> true;
        false -> case ((is_list(P) andalso P =/= []) andalso
            al_truthy(xal_proper_list_p(P)) andalso
            al_truthy(xaln_tag_p(P, 'or'))) of
            true -> xal_pats_any_wild_or_p(al_cdr(P), Tenv);
            false -> nil
        end
    end.

%% True iff any pattern in `ps` satisfies `xal-pat-wild-or-p`.
xal_pats_any_wild_or_p(Ps, Tenv) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case al_truthy(xal_pat_wild_or_p(al_car(Ps), Tenv)) of
            true -> true;
            false -> xal_pats_any_wild_or_p(al_cdr(Ps), Tenv)
        end
    end.

%% True iff pattern `p` is a refutable ADT/struct constructor pattern (directly or inside `(or ...)`).
xal_pat_ctor_refut_p(P, Tenv) ->
    Vmap = xal_tenv_vmap(Tenv),
    Smap = xal_tenv_smap(Tenv),
    case (is_atom(P) andalso
        (not (P =:= nil orelse P =:= [])) andalso
        (not (Vmap =:= nil orelse Vmap =:= [])) andalso
        maps:is_key(P, Vmap) andalso
        al_null(al_at(maps:get(P, Vmap, nil), 2))) of
        true -> true;
        false -> case ((is_list(P) andalso P =/= []) andalso
            al_truthy(xal_proper_list_p(P)) andalso
            al_truthy(xaln_tag_p(P, 'or'))) of
            true -> xal_pats_any_ctor_refut_p(al_cdr(P), Tenv);
            false -> case ((is_list(P) andalso P =/= []) andalso
                al_truthy(xal_proper_list_p(P)) andalso
                is_atom(al_car(P)) andalso
                (((not (Vmap =:= nil orelse Vmap =:= [])) andalso maps:is_key(al_car(P), Vmap)) orelse
                    ((not (Smap =:= nil orelse Smap =:= [])) andalso maps:is_key(al_car(P), Smap)))) of
                true -> true;
                false -> nil
            end
        end
    end.

%% True iff any pattern in `ps` is a refutable ADT/struct constructor pattern.
xal_pats_any_ctor_refut_p(Ps, Tenv) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case al_truthy(xal_pat_ctor_refut_p(al_car(Ps), Tenv)) of
            true -> true;
            false -> xal_pats_any_ctor_refut_p(al_cdr(Ps), Tenv)
        end
    end.

%% Pre-scan nested constructor sub-patterns inside `pat`, threading `marks` left-to-right across `(or ...)` alternatives.
xal_prescan_nested_pat(Pat, Tenv, Marks) ->
    Vmap = xal_tenv_vmap(Tenv),
    Smap = xal_tenv_smap(Tenv),
    case ((is_list(Pat) andalso Pat =/= []) andalso
        al_truthy(xal_proper_list_p(Pat)) andalso
        is_atom(al_car(Pat)) andalso
        (((not (Vmap =:= nil orelse Vmap =:= [])) andalso maps:is_key(al_car(Pat), Vmap)) orelse
            ((not (Smap =:= nil orelse Smap =:= [])) andalso maps:is_key(al_car(Pat), Smap)))) of
        true -> xal_prescan_ctor_args(al_str(al_car(Pat)), al_cdr(Pat), 0, Tenv, Marks);
        false -> al_cons(true, Marks)
    end.

%% Pre-scan one constructor argument at key `k = "ctor:idx"`, walking nested `(or ...)` alternatives sequentially.
xal_prescan_ctor_arg(K, A, Tenv, Marks) ->
    case ((is_list(A) andalso A =/= []) andalso
        al_truthy(xal_proper_list_p(A)) andalso
        al_truthy(xaln_tag_p(A, 'or'))) of
        true -> xal_prescan_arg_or(K, al_cdr(A), Tenv, Marks);
        false -> case (maps:is_key(K, Marks) andalso al_truthy(xal_pat_wild_or_p(A, Tenv))) of
            true -> al_cons(nil, true);
            false -> R = xal_prescan_nested_pat(A, Tenv, Marks),
            case al_null(al_car(R)) of
                true -> R;
                false ->
                    al_cons(true, case al_truthy(xal_pat_ctor_refut_p(A, Tenv)) of
    true -> al_put(al_cdr(R), K, true);
    false -> al_cdr(R)
end)
            end
        end
    end.

%% Walk alternatives of a nested `(or ...)` inside a constructor argument, updating `marks` after each alternative.
xal_prescan_arg_or(K, Alts, Tenv, Marks) ->
    case (not (is_list(Alts) andalso Alts =/= [])) of
        true -> al_cons(true, Marks);
        false ->
            R = xal_prescan_ctor_arg(K, al_car(Alts), Tenv, Marks),
            case al_null(al_car(R)) of
                true -> R;
                false -> xal_prescan_arg_or(K, al_cdr(Alts), Tenv, al_cdr(R))
            end
    end.

%% Walk constructor sub-patterns `args` left-to-right, rejecting marked catch-alls and updating `marks`.
xal_prescan_ctor_args(Cname, Args, Idx, Tenv, Marks) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> al_cons(true, Marks);
        false ->
            K = (Cname ++ (":" ++ al_str(Idx))),
            R = xal_prescan_ctor_arg(K, al_car(Args), Tenv, Marks),
            case al_null(al_car(R)) of
                true -> R;
                false -> xal_prescan_ctor_args(Cname, al_cdr(Args), al_wrap((Idx + 1)), Tenv, al_cdr(R))
            end
    end.

%% Pre-scan one top-level clause pattern, threading `marks` sequentially across top-level `(or ...)` alternatives.
xal_prescan_top_pat(Pat, Tenv, Marks) ->
    case ((is_list(Pat) andalso Pat =/= []) andalso
        al_truthy(xal_proper_list_p(Pat)) andalso
        al_truthy(xaln_tag_p(Pat, 'or'))) of
        true -> xal_prescan_top_or(al_cdr(Pat), Tenv, Marks);
        false -> case ((al_len(Marks) > 0) andalso al_truthy(xal_pat_wild_or_p(Pat, Tenv))) of
            true -> al_cons(nil, true);
            false -> xal_prescan_nested_pat(Pat, Tenv, Marks)
        end
    end.

%% Walk top-level `(or ...)` alternatives sequentially so later catch-alls after refutable patterns fail closed.
xal_prescan_top_or(Alts, Tenv, Marks) ->
    case (not (is_list(Alts) andalso Alts =/= [])) of
        true -> al_cons(true, Marks);
        false ->
            R = xal_prescan_top_pat(al_car(Alts), Tenv, Marks),
            case al_null(al_car(R)) of
                true -> R;
                false -> xal_prescan_top_or(al_cdr(Alts), Tenv, al_cdr(R))
            end
    end.

%% Return t iff a match clause list has a catch-all arm (outer, nested, or later inside an `(or ...)`) after a refutable
%% nested ADT/struct pattern over an unvalidated payload, which forged payloads can reach at runtime contrary to Lean.
xal_match_has_unsafe_nested_catchall_p(Clauses, Tenv, Marks) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> nil;
        false ->
            Item = al_car(Clauses),
            Cl = case (is_tuple(Item) andalso element(1, Item) =:= al_vec) of
                true -> al_at(Item, 0);
                false -> Item
            end,
            Sr = xal_split_match_clause(Cl),
            case (al_null(al_at(Sr, 0)) orelse al_null(al_at(Sr, 4))) of
                true -> nil;
                false ->
                    R = xal_prescan_top_pat(al_at(Sr, 1), Tenv, Marks),
                    case al_null(al_car(R)) of
                        true -> true;
                        false -> xal_match_has_unsafe_nested_catchall_p(al_cdr(Clauses), Tenv, al_cdr(R))
                    end
            end
    end.

%% Resolve each constructor field type list under `tp-env` for eta-retyping compatibility checks.
xal_eta_field_kinds(Ftypes, TpEnv, Tenv, Acc) ->
    case (Ftypes =:= nil orelse Ftypes =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Fk = xal_field_type_kind_in(al_car(Ftypes), TpEnv, xal_tenv_smap(Tenv), xal_tenv_dmap(Tenv)),
            case (Fk =:= nil orelse Fk =:= []) of
                true -> [nil];
                false -> xal_eta_field_kinds(al_cdr(Ftypes), TpEnv, Tenv, al_cons(Fk, Acc))
            end
    end.

%% Check that every constructor sub-pattern is `_` or a variable symbol (no nested constructors/literals), returning
%% Lean binder identifiers (generating `__xal_rc<idx>` for `_`).
xal_eta_flat_binders(Args, Idx, Vmap, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            A = al_car(Args),
            case (A =:= '_') of
                true -> xal_eta_flat_binders(
                    al_cdr(Args),
                    al_wrap((Idx + 1)),
                    Vmap,
                    al_cons(("__xal_rc" ++ al_str(Idx)), Acc)
                );
                false -> case (is_atom(A) andalso
                    (not (A =:= nil orelse A =:= [])) andalso
                    (not (A =:= true)) andalso
                    (not ((not (Vmap =:= nil orelse Vmap =:= [])) andalso
                        maps:is_key(A, Vmap) andalso
                        al_null(al_at(maps:get(A, Vmap, nil), 2))))) of
                    true -> xal_eta_flat_binders(al_cdr(Args), al_wrap((Idx + 1)), Vmap, al_cons(xal_lean_var(A), Acc));
                    false -> [nil]
                end
            end
    end.

%% When a type-changing ADT match arm `((C p1..pk) scrut)` returns the scrutinee directly (e.g. hygienic `let-result`
%% / `let-some`) and `C`'s field types are identical under both `bk` and `ret-k`, emit the eta-equivalent Lean
%% constructor arm `(cons pstr bstr)` (`| .C b0.. => (D.C b0.. : D T1..Tn)`) so Lean 4 typechecks the retyping.
xal_typed_match_ctor_eta(Pat, Body, OrigScrut, Bk, RetK, Tenv) ->
    case (not ((is_list(Bk) andalso Bk =/= []) andalso
        al_truthy(xaln_tag_p(Bk, data)) andalso
        (is_list(RetK) andalso RetK =/= []) andalso
        al_truthy(xaln_tag_p(RetK, data)) andalso
        (al_car(al_cdr(Bk)) =:= al_car(al_cdr(RetK))) andalso
        (not (Bk =:= RetK)) andalso
        (is_list(Body) andalso Body =/= []) andalso
        al_null(al_cdr(Body)) andalso
        is_atom(al_car(Body)) andalso
        is_atom(OrigScrut) andalso
        (al_car(Body) =:= OrigScrut) andalso
        al_null(member(OrigScrut, xal_collect_pat_vars(Pat, xal_tenv_vmap(Tenv), nil))))) of
        true -> nil;
        false ->
            Vmap = xal_tenv_vmap(Tenv),
            Hd = case ((is_list(Pat) andalso Pat =/= []) andalso
                al_truthy(xal_proper_list_p(Pat)) andalso
                is_atom(al_car(Pat))) of
                true -> al_car(Pat);
                false -> case (is_atom(Pat) andalso (not (Pat =:= nil orelse Pat =:= []))) of
                    true -> Pat;
                    false -> nil
                end
            end,
            Args = case (is_list(Pat) andalso Pat =/= []) of
                true -> al_cdr(Pat);
                false -> nil
            end,
            case ((Hd =:= nil orelse Hd =:= []) orelse
                (Vmap =:= nil orelse Vmap =:= []) orelse
                (not maps:is_key(Hd, Vmap))) of
                true -> nil;
                false ->
                    Vi = maps:get(Hd, Vmap, nil),
                    Tname = al_at(Vi, 0),
                    Vname = al_at(Vi, 1),
                    Fields = al_at(Vi, 2),
                    Ftypes = al_at(Vi, 3),
                    Tps = al_at(Vi, 4),
                    case (not ((Tname =:= al_car(al_cdr(Bk))) andalso
                        (xal_proper_list_len(Args) =:= xal_proper_list_len(Fields)))) of
                        true -> nil;
                        false ->
                            TpB = xal_make_tp_env(Tps, xal_kind_targs(Bk), #{}),
                            TpR = xal_make_tp_env(Tps, xal_kind_targs(RetK), #{}),
                            Fkb = xal_eta_field_kinds(Ftypes, TpB, Tenv, nil),
                            Fkr = xal_eta_field_kinds(Ftypes, TpR, Tenv, nil),
                            Bnds = xal_eta_flat_binders(Args, 0, Vmap, nil),
                            case (not (al_truthy(al_car(Fkb)) andalso
                                al_truthy(al_car(Fkr)) andalso
                                (al_cdr(Fkb) =:= al_cdr(Fkr)) andalso
                                al_truthy(al_car(Bnds)))) of
                                true -> nil;
                                false ->
                                    Vn = xal_lean_variant_ident(Vname),
                                    Tn = xal_lean_type_ident(Tname),
                                    Cname = (Tn ++ "." ++ Vn),
                                    Bs = al_cdr(Bnds),
                                    Pstr = case (Bs =:= nil orelse Bs =:= []) of
                                        true -> ("." ++ Vn);
                                        false -> ("." ++ Vn ++ " " ++ xal_join(Bs, " "))
                                    end,
                                    App = case (Bs =:= nil orelse Bs =:= []) of
                                        true -> Cname;
                                        false -> (Cname ++ " " ++ xal_join(Bs, " "))
                                    end,
                                    Bstr = ("(" ++ App ++ " : " ++ xal_kind_lean_type(RetK) ++ ")"),
                                    al_cons(Pstr, Bstr)
                            end
                    end
            end
    end.

%% Inserts every symbol in a list into a map for O(1) binder-shadowing checks.
xal_syms_to_map(Syms, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Acc;
        false -> xal_syms_to_map(al_cdr(Syms), al_put(Acc, al_car(Syms), true))
    end.

%% Iteratively tests whether any expression in a worklist mentions a symbol present in `sym-set`.
xal_expr_mentions_any_sym_work(Work, SymSet) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> nil;
        false ->
            Cur = al_car(Work),
            Rem = al_cdr(Work),
            case is_atom(Cur) of
                true -> case maps:is_key(Cur, SymSet) of
                    true -> true;
                    false -> xal_expr_mentions_any_sym_work(Rem, SymSet)
                end;
                false -> case (is_list(Cur) andalso Cur =/= []) of
                    true -> xal_expr_mentions_any_sym_work([al_car(Cur) | al_cons(al_cdr(Cur), Rem)], SymSet);
                    false -> xal_expr_mentions_any_sym_work(Rem, SymSet)
                end
            end
    end.

%% Tests whether any clause in a tagged `match` clause list carries a `:when` guard.
xal_match_clauses_have_guard_p(Clauses) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> nil;
        false ->
            Item = al_car(Clauses),
            Cl = case (is_tuple(Item) andalso element(1, Item) =:= al_vec) of
                true -> al_at(Item, 0);
                false -> Item
            end,
            Sr = xal_split_match_clause(Cl),
            case ((not al_null(al_at(Sr, 0))) andalso (not al_null(al_at(Sr, 2)))) of
                true -> true;
                false -> xal_match_clauses_have_guard_p(al_cdr(Clauses))
            end
    end.

%% Tests whether any clause pattern in a tagged `match` clause list binds `sym` (shadowing a symbol scrutinee).
xal_match_clauses_bind_sym_p(Clauses, Sym, Vmap) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> nil;
        false ->
            Item = al_car(Clauses),
            Cl = case (is_tuple(Item) andalso element(1, Item) =:= al_vec) of
                true -> al_at(Item, 0);
                false -> Item
            end,
            Sr = xal_split_match_clause(Cl),
            case ((not al_null(al_at(Sr, 0))) andalso
                (not al_null(member(Sym, xal_collect_pat_vars(al_at(Sr, 1), Vmap, nil))))) of
                true -> true;
                false -> xal_match_clauses_bind_sym_p(al_cdr(Clauses), Sym, Vmap)
            end
    end.

%% Repeats pattern `x` `n` times for Maranget wildcard specialization rows.
xal_repeat_pat(N, X, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xal_repeat_pat(al_wrap((N - 1)), X, al_cons(X, Acc))
    end.

%% Extracts the first pattern of every matrix row.
xal_map_car_pats(Rows, Acc) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_map_car_pats(al_cdr(Rows), al_cons(al_car(al_car(Rows)), Acc))
    end.

%% Finds the first ADT type referenced in a column of patterns.
xal_first_adt_in_pats(Pats, Vmap) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> nil;
        false ->
            A = xal_pat_adt_type(al_car(Pats), Vmap),
            case (not (A =:= nil orelse A =:= [])) of
                true -> A;
                false -> xal_first_adt_in_pats(al_cdr(Pats), Vmap)
            end
    end.

%% Checks whether any row in a pattern matrix has exclusively irrefutable field patterns.
xal_any_all_irref_row_p(Rows, Tenv) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> nil;
        false -> case al_truthy(xal_pat_list_irrefutable_p(al_car(Rows), Tenv)) of
            true -> true;
            false -> xal_any_all_irref_row_p(al_cdr(Rows), Tenv)
        end
    end.

%% Specializes a pattern matrix on column-0 ADT constructor `vn` of arity `nf`.
xal_spec_rows_ctor(Vn, Nf, Rows, Tenv, Acc) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Row = al_car(Rows),
            P0 = al_car(Row),
            Rest = al_cdr(Row),
            case ((Nf =:= 0) andalso (P0 =:= Vn)) of
                true -> xal_spec_rows_ctor(Vn, Nf, al_cdr(Rows), Tenv, al_cons(Rest, Acc));
                false -> case ((is_list(P0) andalso P0 =/= []) andalso
                    (al_car(P0) =:= Vn) andalso
                    (xal_proper_list_len(al_cdr(P0)) =:= Nf)) of
                    true -> xal_spec_rows_ctor(Vn, Nf, al_cdr(Rows), Tenv, al_cons(xal_append_fast(al_cdr(P0), Rest), Acc));
                    false -> case al_truthy(xal_pat_irrefutable_p(P0, Tenv)) of
                        true -> xal_spec_rows_ctor(
                            Vn,
                            Nf,
                            al_cdr(Rows),
                            Tenv,
                            al_cons(xal_append_fast(xal_repeat_pat(Nf, '_', nil), Rest), Acc)
                        );
                        false -> xal_spec_rows_ctor(Vn, Nf, al_cdr(Rows), Tenv, Acc)
                    end
                end
            end
    end.

%% Filters matrix rows to those with an irrefutable column-0 pattern, dropping column 0.
xal_filter_irref_col0(Rows, Tenv, Acc) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Row = al_car(Rows),
            case al_truthy(xal_pat_irrefutable_p(al_car(Row), Tenv)) of
                true -> xal_filter_irref_col0(al_cdr(Rows), Tenv, al_cons(al_cdr(Row), Acc));
                false -> xal_filter_irref_col0(al_cdr(Rows), Tenv, Acc)
            end
    end.

%% Verifies that every variant of an ADT has an exhaustive specialized pattern matrix.
xal_all_variants_rows_cov_p(Vlist, Rows, Tenv, Depth) ->
    case (Vlist =:= nil orelse Vlist =:= []) of
        true -> true;
        false ->
            V = al_car(Vlist),
            Vn = al_at(V, 0),
            Nf = xal_proper_list_len(al_at(V, 1)),
            Srows = xal_spec_rows_ctor(Vn, Nf, Rows, Tenv, nil),
            case al_truthy(xal_subpat_rows_exhaustive_p(Srows, Tenv, al_wrap((Depth + 1)))) of
                true -> xal_all_variants_rows_cov_p(al_cdr(Vlist), Rows, Tenv, Depth);
                false -> nil
            end
    end.

%% Recursively checks whether a multi-column pattern matrix is exhaustive over nested ADTs (depth capped at 12).
xal_subpat_rows_exhaustive_p(Rows, Tenv, Depth) ->
    case ((Depth > 12) orelse (Rows =:= nil orelse Rows =:= [])) of
        true -> nil;
        false -> case al_null(al_car(Rows)) of
            true -> true;
            false -> case al_truthy(xal_any_all_irref_row_p(Rows, Tenv)) of
                true -> true;
                false -> Col0 = xal_map_car_pats(Rows, nil),
                Dname = xal_first_adt_in_pats(Col0, xal_tenv_vmap(Tenv)),
                Dmap = xal_tenv_dmap(Tenv),
                case ((not (Dname =:= nil orelse Dname =:= [])) andalso
                    (not (Dmap =:= nil orelse Dmap =:= [])) andalso
                    maps:is_key(Dname, Dmap)) of
                    true -> xal_all_variants_rows_cov_p(al_at(maps:get(Dname, Dmap, nil), 1), Rows, Tenv, Depth);
                    false -> xal_subpat_rows_exhaustive_p(xal_filter_irref_col0(Rows, Tenv, nil), Tenv, al_wrap((Depth + 1)))
                end
            end
        end
    end.

%% Wraps a list of single-column patterns into 1-column matrix rows for `xal-subpat-rows-exhaustive-p`.
xal_pats_to_rows(Pats, Acc) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_pats_to_rows(al_cdr(Pats), al_cons([al_car(Pats)], Acc))
    end.

%% Returns t iff a list of unguarded patterns exhausts ADT `dname` via nested constructor specialization.
xal_adt_pats_exhaustive_p(Dname, Pats, Tenv) ->
    Dmap = xal_tenv_dmap(Tenv),
    case (not (Dname =:= nil orelse Dname =:= [])) of
        true ->
            case (not (Dmap =:= nil orelse Dmap =:= [])) of
                true ->
                    case maps:is_key(Dname, Dmap) of
                        true ->
                            xal_all_variants_rows_cov_p(
                                al_at(maps:get(Dname, Dmap, nil), 1),
                                xal_pats_to_rows(Pats, nil),
                                Tenv,
                                0
                            );
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Wraps any preceding unguarded arms `acc` around a guarded tail expression `gexpr`, omitting `| _ =>` when `acc`
%% already covers every value of `bk`.
xal_typed_match_wrap_acc(Acc, ScrutStr, Bk, SynCtors, SynWild, Tenv, Gexpr) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> Gexpr;
        false -> case al_truthy(xal_match_cov_complete_p(Bk, SynCtors, SynWild, Tenv)) of
            true -> ("(match " ++ ScrutStr ++ " with " ++ xal_join(lists:reverse(Acc), " ") ++ ")");
            false -> ("(match " ++ ScrutStr ++ " with " ++ xal_join(lists:reverse(al_cons(("| _ => " ++ Gexpr), Acc)), " ") ++ ")")
        end
    end.

%% Lowers the pattern alternatives of a guarded `(or ...)` clause into nested Lean `match` arms whose guard-failure
%% and pattern-exhaustion paths both invoke hoisted `__xal_fall ()`.
xal_typed_match_guard_alts(Alts, FromOr, Guard, Body, ScrutStr, Sk, Bk, Vt, Tsigs, Tenv, RetK) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true ->
            case (RetK =:= nil orelse RetK =:= []) of
                true -> [nil];
                false -> al_cons(RetK, "__xal_fall ()")
            end;
        false ->
            Pat = al_car(Alts),
            IsOrTElse = case al_truthy(FromOr) of true -> xal_pat_or_lit_t_p(Pat); false -> nil end,
            case ((al_truthy(IsOrTElse) andalso
                    (is_list(Bk) andalso Bk =/= []) andalso
                    al_truthy(xaln_tag_p(Bk, data))) orelse
                (al_truthy(xal_utd_p(Sk)) andalso
                    (is_list(Bk) andalso Bk =/= []) andalso
                    (al_truthy(xaln_tag_p(Bk, data)) orelse al_truthy(xaln_tag_p(Bk, struct))) andalso
                    al_truthy(xal_pat_catch_all_like_p(Pat, Tenv)))) of
                true -> [nil];
                false ->
                    xal_let_ok_or(
                        'xal-fail-cons',
                        (pinfo(xal_typed_match_pat(Pat, Sk, Vt, Tenv, (not al_truthy(FromOr)), nil)))(),
                        begin
                            Pstr = al_at(pinfo, 0),
                            Vt1 = al_at(pinfo, 1),
                            Irref = case al_truthy(IsOrTElse) of
                                true -> nil;
                                false -> xal_pat_irrefutable_p(Pat, Tenv)
                            end,
                            Gr = xal_typed_expr(Guard, Vt1, Tsigs, Tenv, true, bool),
                            VtBody = xal_vt_add_nz_from_pred(Guard, Vt1),
                            Br = xal_typed_progn(Body, VtBody, Tsigs, Tenv, RetK),
                            Jk = case (Br =:= nil orelse Br =:= []) of
                                true -> nil;
                                false -> case (RetK =:= nil orelse RetK =:= []) of
                                    true -> al_car(Br);
                                    false -> xal_kind_join(RetK, al_car(Br))
                                end
                            end,
                            case ((not al_truthy(xal_boolish_p(Gr))) orelse (Jk =:= nil orelse Jk =:= [])) of
                                true -> [nil];
                                false ->
                                    Cv = case (Bk =:= bool) of
                                        true -> xal_pat_bool_lit(Pat);
                                        false -> case ((Pat =:= true) andalso (is_list(Bk) andalso Bk =/= []) andalso (al_car(Bk) =:= data)) of
                                            true -> nil;
                                            false -> xal_pat_top_ctor_covered(Pat, Tenv)
                                        end
                                    end,
                                    IsWildSyn = case Irref of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            ((not al_truthy(FromOr)) andalso
                                                (Pat =:= true) andalso
                                                (is_list(Bk) andalso Bk =/= []) andalso
                                                (al_car(Bk) =:= data))
                                    end,
                                    SingleCov = xal_match_cov_complete_p(
                                        Bk,
                                        case (Cv =:= nil orelse Cv =:= []) of
                                            true -> #{};
                                            false -> al_put(#{}, Cv, true)
                                        end,
                                        IsWildSyn,
                                        Tenv
                                    ),
                                    Garm = ("| " ++ Pstr ++ " => (if _h_wg : " ++ al_cdr(Gr) ++ " then " ++ al_cdr(Br) ++ " else __xal_fall ())"),
                                    RestR = xal_typed_match_guard_alts(al_cdr(Alts), FromOr, Guard, Body, ScrutStr, Sk, Bk, Vt, Tsigs, Tenv, Jk),
                                    case al_null(al_car(RestR)) of
                                        true -> [nil];
                                        false -> case al_truthy(SingleCov) of
                                            true -> al_cons(al_car(RestR), ("(match " ++ ScrutStr ++ " with " ++ Garm ++ ")"));
                                            false -> al_cons(al_car(RestR), ("(match " ++ ScrutStr ++ " with " ++ Garm ++ " | _ => " ++ al_cdr(RestR) ++ ")"))
                                        end
                                    end
                            end
                        end
                    )
            end
    end.

%% Lowers the clauses a failed guarded arm continues with into an exhaustive Lean expression; for an ADT scrutinee
%% without a fallback, earlier unguarded constructor arms they miss are re-added so the nested match stays exhaustive.
xal_typed_match_rem_expr(Rem0, Bk, SeenUng, ScrutStr, OrigScrut, Sk, Vt, Tsigs, Tenv, Rk) ->
    RemCls = case ((is_list(Bk) andalso Bk =/= []) andalso
        (al_car(Bk) =:= data) andalso
        (not al_truthy(xal_clauses_have_fallback_p(Rem0, Tenv)))) of
        true ->
            Rct = xal_clauses_collect_top_ctors(Rem0, Tenv, #{}),
            xal_append_fast(xal_filter_missing_unguarded(lists:reverse(SeenUng), Rct, nil), Rem0);
        false -> Rem0
    end,
    xal_typed_match_clauses_with(
        RemCls,
        ScrutStr,
        OrigScrut,
        Sk,
        Vt,
        Tsigs,
        Tenv,
        Rk,
        nil,
        #{},
        nil,
        nil,
        #{},
        nil,
        nil
    ).

%% Track exhaustiveness and avoid emitting redundant constructors while lowering unguarded arms.
% local
xal_typed_match_unguarded_arm(Clauses, ScrutStr, OrigScrut, Sk, Vt, Tsigs, Tenv, RetK, Acc, SeenCtors, SeenUng, CovWild, SynCtors, SynWild, UngPats, Bk, Pat, Body, FromOr, IsLast, Item) ->
    IsOrTElse = case al_truthy(FromOr) of true -> xal_pat_or_lit_t_p(Pat); false -> nil end,
    case ((al_truthy(IsOrTElse) andalso
            (is_list(Bk) andalso Bk =/= []) andalso
            al_truthy(xaln_tag_p(Bk, data))) orelse
        (al_truthy(xal_utd_p(Sk)) andalso
            (is_list(Bk) andalso Bk =/= []) andalso
            (al_truthy(xaln_tag_p(Bk, data)) orelse al_truthy(xaln_tag_p(Bk, struct))) andalso
            al_truthy(xal_pat_catch_all_like_p(Pat, Tenv)))) of
        true -> [nil];
        false ->
            xal_let_ok_or(
                'xal-fail-cons',
                (pinfo(xal_typed_match_pat(Pat, Sk, Vt, Tenv, (not al_truthy(FromOr)), IsLast)))(),
                begin
                    Pstr = al_at(pinfo, 0),
                    Vt1 = al_at(pinfo, 1),
                    Irref = case al_truthy(IsOrTElse) of
                        true -> nil;
                        false -> xal_pat_irrefutable_p(Pat, Tenv)
                    end,
                    Eta = xal_typed_match_ctor_eta(Pat, Body, OrigScrut, Bk, RetK, Tenv),
                    PstrUse = case (Eta =:= nil orelse Eta =:= []) of
                        true -> Pstr;
                        false -> al_car(Eta)
                    end,
                    Br = case (Eta =:= nil orelse Eta =:= []) of
                        true -> xal_typed_progn(Body, Vt1, Tsigs, Tenv, RetK);
                        false -> al_cons(RetK, al_cdr(Eta))
                    end,
                    Jk = case (Br =:= nil orelse Br =:= []) of
                        true -> nil;
                        false -> case (RetK =:= nil orelse RetK =:= []) of
                            true -> al_car(Br);
                            false -> xal_kind_join(RetK, al_car(Br))
                        end
                    end,
                    case (Jk =:= nil orelse Jk =:= []) of
                        true -> [nil];
                        false ->
                            Rk = Jk,
                            Arm = ("| " ++ PstrUse ++ " => " ++ al_cdr(Br)),
                            IsWildCov = case Irref of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    ((not al_truthy(FromOr)) andalso
                                        (Pat =:= true) andalso
                                        (is_list(Bk) andalso Bk =/= []) andalso
                                        (al_car(Bk) =:= data))
                            end,
                            Cv = case (Bk =:= bool) of
                                true -> xal_pat_bool_lit(Pat);
                                false -> case ((Pat =:= true) andalso (is_list(Bk) andalso Bk =/= []) andalso (al_car(Bk) =:= data)) of
                                    true -> nil;
                                    false -> xal_pat_top_ctor_covered(Pat, Tenv)
                                end
                            end,
                            Sc2 = case (Cv =:= nil orelse Cv =:= []) of
                                true -> SeenCtors;
                                false -> al_put(SeenCtors, Cv, true)
                            end,
                            Syc2 = case (Cv =:= nil orelse Cv =:= []) of
                                true -> SynCtors;
                                false -> al_put(SynCtors, Cv, true)
                            end,
                            Su2 = case (Cv =:= nil orelse Cv =:= []) of
                                true -> SeenUng;
                                false -> al_cons(al_cons(Cv, Item), SeenUng)
                            end,
                            PrevAllSyn = case (not (Acc =:= nil orelse Acc =:= [])) of
                                true ->
                                    case xal_match_cov_complete_p(Bk, SynCtors, SynWild, Tenv) of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            case (is_list(Bk) andalso Bk =/= []) of
                                                true ->
                                                    case al_truthy(xaln_tag_p(Bk, data)) of
                                                        true ->
                                                            xal_adt_pats_exhaustive_p(al_car(al_cdr(Bk)), lists:reverse(UngPats), Tenv);
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end
                                    end;
                                false -> nil
                            end,
                            DupCtor = ((not (Cv =:= nil orelse Cv =:= [])) andalso maps:is_key(Cv, SynCtors)),
                            Acc2 = case (al_truthy(PrevAllSyn) orelse al_truthy(DupCtor)) of
                                true -> Acc;
                                false -> al_cons(Arm, Acc)
                            end,
                            xal_typed_match_clauses_with(
                                al_cdr(Clauses),
                                ScrutStr,
                                OrigScrut,
                                Sk,
                                Vt,
                                Tsigs,
                                Tenv,
                                Rk,
                                Acc2,
                                Sc2,
                                Su2,
                                case CovWild of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> IsWildCov end,
                                Syc2,
                                case SynWild of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> IsWildCov end,
                                al_cons(Pat, UngPats)
                            )
                    end
                end
            )
    end.

%% Lower a guarded arm, refining fallthrough only when the guard has no bound variables.
% local
xal_typed_match_guarded_arm(Clauses, ScrutStr, OrigScrut, Sk, Vt, Tsigs, Tenv, RetK, Acc, SeenUng, SynCtors, SynWild, UngPats, Bk, Pat, Guard, Body, FromOr) ->
    IsOrTElse = case al_truthy(FromOr) of true -> xal_pat_or_lit_t_p(Pat); false -> nil end,
    Rem0 = al_cdr(Clauses),
    case ((Rem0 =:= nil orelse Rem0 =:= []) orelse
        (al_truthy(IsOrTElse) andalso
            (is_list(Bk) andalso Bk =/= []) andalso
            al_truthy(xaln_tag_p(Bk, data))) orelse
        (al_truthy(xal_utd_p(Sk)) andalso
            (is_list(Bk) andalso Bk =/= []) andalso
            (al_truthy(xaln_tag_p(Bk, data)) orelse al_truthy(xaln_tag_p(Bk, struct))) andalso
            al_truthy(xal_pat_catch_all_like_p(Pat, Tenv)))) of
        true -> [nil];
        false ->
            xal_let_ok_or(
                'xal-fail-cons',
                (pinfo(xal_typed_match_pat(Pat, Sk, Vt, Tenv, (not al_truthy(FromOr)), nil)))(),
                begin
                    Pstr = al_at(pinfo, 0),
                    Vt1 = al_at(pinfo, 1),
                    Irref = case al_truthy(IsOrTElse) of
                        true -> nil;
                        false -> xal_pat_irrefutable_p(Pat, Tenv)
                    end,
                    Gr = xal_typed_expr(Guard, Vt1, Tsigs, Tenv, true, bool),
                    VtBody = xal_vt_add_nz_from_pred(Guard, Vt1),
                    Br = xal_typed_progn(Body, VtBody, Tsigs, Tenv, RetK),
                    Jk = case (Br =:= nil orelse Br =:= []) of
                        true -> nil;
                        false -> case (RetK =:= nil orelse RetK =:= []) of
                            true -> al_car(Br);
                            false -> xal_kind_join(RetK, al_car(Br))
                        end
                    end,
                    case ((not al_truthy(xal_boolish_p(Gr))) orelse (Jk =:= nil orelse Jk =:= [])) of
                        true -> [nil];
                        false ->
                            Pvars = case al_truthy(Irref) of
                                true -> xal_collect_pat_vars(Pat, xal_tenv_vmap(Tenv), nil);
                                false -> nil
                            end,
                            SafeVtRem = case al_truthy(Irref) of
                                true ->
                                    ((Pvars =:= nil orelse Pvars =:= []) orelse
                                        (not al_truthy(xal_expr_mentions_any_sym_work([Guard], xal_syms_to_map(Pvars, #{})))));
                                false -> nil
                            end,
                            VtRem = case al_truthy(SafeVtRem) of
                                true -> xal_vt_add_nz_from_pred(['not', Guard], Vt);
                                false -> Vt
                            end,
                            Rr = xal_typed_match_rem_expr(Rem0, Bk, SeenUng, ScrutStr, OrigScrut, Sk, VtRem, Tsigs, Tenv, Jk),
                            case al_null(al_car(Rr)) of
                                true -> [nil];
                                false ->
                                    Kres = xal_kind_join(Jk, al_car(Rr)),
                                    case (Kres =:= nil orelse Kres =:= []) of
                                        true -> [nil];
                                        false ->
                                            FallTy = xal_kind_lean_type(xal_strip_utd(Kres)),
                                            Garm = ("| " ++ Pstr ++ " => (if _h_wg : " ++ al_cdr(Gr) ++ " then " ++ al_cdr(Br) ++ " else __xal_fall ())"),
                                            Cv = case (Bk =:= bool) of
                                                true -> xal_pat_bool_lit(Pat);
                                                false -> case ((Pat =:= true) andalso (is_list(Bk) andalso Bk =/= []) andalso (al_car(Bk) =:= data)) of
                                                    true -> nil;
                                                    false -> xal_pat_top_ctor_covered(Pat, Tenv)
                                                end
                                            end,
                                            IsWildSyn = case Irref of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    ((not al_truthy(FromOr)) andalso
                                                        (Pat =:= true) andalso
                                                        (is_list(Bk) andalso Bk =/= []) andalso
                                                        (al_car(Bk) =:= data))
                                            end,
                                            PrevAllSyn = case (not (Acc =:= nil orelse Acc =:= [])) of
                                                true ->
                                                    case xal_match_cov_complete_p(Bk, SynCtors, SynWild, Tenv) of
                                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                        _ ->
                                                            case (is_list(Bk) andalso Bk =/= []) of
                                                                true ->
                                                                    case al_truthy(xaln_tag_p(Bk, data)) of
                                                                        true ->
                                                                            xal_adt_pats_exhaustive_p(al_car(al_cdr(Bk)), lists:reverse(UngPats), Tenv);
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end
                                                    end;
                                                false -> nil
                                            end,
                                            case al_truthy(PrevAllSyn) of
                                                true -> al_cons(Kres, ("(match " ++ ScrutStr ++ " with " ++ xal_join(lists:reverse(Acc), " ") ++ ")"));
                                                false -> case ((not (Cv =:= nil orelse Cv =:= [])) andalso maps:is_key(Cv, SynCtors)) of
                                                    true -> Inner = ("(let __xal_fall : Unit → " ++ FallTy ++ " := fun (_ : Unit) => " ++ al_cdr(Rr) ++ "; (match " ++ ScrutStr ++ " with " ++ Garm ++ " | _ => __xal_fall ()))"),
                                                    al_cons(Kres, xal_typed_match_wrap_acc(Acc, ScrutStr, Bk, SynCtors, SynWild, Tenv, Inner));
                                                    false -> Syc2 = case (Cv =:= nil orelse Cv =:= []) of
                                                        true -> SynCtors;
                                                        false -> al_put(SynCtors, Cv, true)
                                                    end,
                                                    AllSyn = xal_match_cov_complete_p(
                                                        Bk,
                                                        Syc2,
                                                        case SynWild of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> IsWildSyn end,
                                                        Tenv
                                                    ),
                                                    Arms = case al_truthy(AllSyn) of
                                                        true -> lists:reverse(al_cons(Garm, Acc));
                                                        false -> lists:reverse(["| _ => __xal_fall ()" | al_cons(Garm, Acc)])
                                                    end,
                                                    al_cons(Kres, ("(let __xal_fall : Unit → " ++ FallTy ++ " := fun (_ : Unit) => " ++ al_cdr(Rr) ++ "; (match " ++ ScrutStr ++ " with " ++ xal_join(Arms, " ") ++ "))"))
                                                end
                                            end
                                    end
                            end
                    end
                end
            )
    end.

%% Lower a guarded or-pattern and hoist its shared fallthrough outside all alternatives.
% local
xal_typed_match_guarded_or(Clauses, ScrutStr, OrigScrut, Sk, Vt, Tsigs, Tenv, RetK, Acc, SeenUng, SynCtors, SynWild, Bk, Pat, Guard, Body, TopOr) ->
    Alts = case al_truthy(TopOr) of
        true -> xal_or_pat_flat_alts(al_cdr(Pat), nil);
        false -> xal_dist_pat_or(Pat, 64)
    end,
    Rem0 = al_cdr(Clauses),
    case ((Alts =:= nil orelse Alts =:= []) orelse (Rem0 =:= nil orelse Rem0 =:= [])) of
        true -> [nil];
        false ->
            GrRes = xal_typed_match_guard_alts(Alts, true, Guard, Body, ScrutStr, Sk, Bk, Vt, Tsigs, Tenv, RetK),
            case al_null(al_car(GrRes)) of
                true -> [nil];
                false ->
                    Gk = al_car(GrRes),
                    Rr = xal_typed_match_rem_expr(Rem0, Bk, SeenUng, ScrutStr, OrigScrut, Sk, Vt, Tsigs, Tenv, Gk),
                    case al_null(al_car(Rr)) of
                        true -> [nil];
                        false ->
                            Kres = xal_kind_join(Gk, al_car(Rr)),
                            case (Kres =:= nil orelse Kres =:= []) of
                                true -> [nil];
                                false ->
                                    FallTy = xal_kind_lean_type(xal_strip_utd(Kres)),
                                    Gexpr = ("(let __xal_fall : Unit → " ++ FallTy ++ " := fun (_ : Unit) => " ++ al_cdr(Rr) ++ "; " ++ al_cdr(GrRes) ++ ")"),
                                    al_cons(Kres, xal_typed_match_wrap_acc(Acc, ScrutStr, Bk, SynCtors, SynWild, Tenv, Gexpr))
                            end
                    end
            end
    end.

%% Lowers typed `match` clauses (including `:when` guards and `or` patterns) into an exhaustive Lean expression,
%% hoisting guarded-arm continuations outside pattern binders so failed guards never read shadowed variables.
xal_typed_match_clauses_with(Clauses, ScrutStr, OrigScrut, Sk, Vt, Tsigs, Tenv, RetK, Acc, SeenCtors, SeenUng, CovWild, SynCtors, SynWild, UngPats) ->
    Bk = xal_strip_utd(Sk),
    case (Clauses =:= nil orelse Clauses =:= []) of
        true ->
            CovOk = case xal_match_cov_complete_p(Bk, SeenCtors, CovWild, Tenv) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (is_list(Bk) andalso Bk =/= []) of
                        true ->
                            case al_truthy(xaln_tag_p(Bk, data)) of
                                true ->
                                    xal_adt_pats_exhaustive_p(al_car(al_cdr(Bk)), lists:reverse(UngPats), Tenv);
                                false -> nil
                            end;
                        false -> nil
                    end
            end,
            case ((RetK =:= nil orelse RetK =:= []) orelse (not al_truthy(CovOk))) of
                true -> [nil];
                false -> al_cons(RetK, ("(match " ++ ScrutStr ++ " with " ++ xal_join(lists:reverse(Acc), " ") ++ ")"))
            end;
        false ->
            Item = al_car(Clauses),
            Cl = case (is_tuple(Item) andalso element(1, Item) =:= al_vec) of
                true -> al_at(Item, 0);
                false -> Item
            end,
            FromOr = case (is_tuple(Item) andalso element(1, Item) =:= al_vec) of
                true -> al_at(Item, 1);
                false -> nil
            end,
            IsLast = al_null(al_cdr(Clauses)),
            Sr = xal_split_match_clause(Cl),
            case (al_null(al_at(Sr, 0)) orelse al_null(al_at(Sr, 4))) of
                true -> [nil];
                false ->
                    Pat = al_at(Sr, 1),
                    Hasg = al_at(Sr, 2),
                    Guard = al_at(Sr, 3),
                    Body = al_at(Sr, 4),
                    TopOr = case (is_list(Pat) andalso Pat =/= []) of
                        true ->
                            case al_truthy(xal_proper_list_p(Pat)) of true -> xaln_tag_p(Pat, 'or'); false -> nil end;
                        false -> nil
                    end,
                    NestedOr = case (not al_truthy(TopOr)) of true -> xal_pat_has_or_p(Pat); false -> nil end,
                    IsOrPat = case TopOr of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> NestedOr end,
                    case (al_truthy(IsOrPat) andalso (Hasg =:= nil orelse Hasg =:= [])) of
                        true -> Alts = case al_truthy(TopOr) of
                            true -> al_cdr(Pat);
                            false -> xal_dist_pat_or(Pat, 64)
                        end,
                        case (Alts =:= nil orelse Alts =:= []) of
                            true -> [nil];
                            false ->
                                xal_typed_match_clauses_with(
                                    xal_match_expand_or_tagged_rev(lists:reverse(Alts), al_cdr(Cl), al_cdr(Clauses)),
                                    ScrutStr,
                                    OrigScrut,
                                    Sk,
                                    Vt,
                                    Tsigs,
                                    Tenv,
                                    RetK,
                                    Acc,
                                    SeenCtors,
                                    SeenUng,
                                    CovWild,
                                    SynCtors,
                                    SynWild,
                                    UngPats
                                )
                        end;
                        false -> case (al_truthy(IsOrPat) andalso (not (Hasg =:= nil orelse Hasg =:= []))) of
                            true -> xal_typed_match_guarded_or(
                                Clauses,
                                ScrutStr,
                                OrigScrut,
                                Sk,
                                Vt,
                                Tsigs,
                                Tenv,
                                RetK,
                                Acc,
                                SeenUng,
                                SynCtors,
                                SynWild,
                                Bk,
                                Pat,
                                Guard,
                                Body,
                                TopOr
                            );
                            false -> case (not (Hasg =:= nil orelse Hasg =:= [])) of
                                true -> xal_typed_match_guarded_arm(
                                    Clauses,
                                    ScrutStr,
                                    OrigScrut,
                                    Sk,
                                    Vt,
                                    Tsigs,
                                    Tenv,
                                    RetK,
                                    Acc,
                                    SeenUng,
                                    SynCtors,
                                    SynWild,
                                    UngPats,
                                    Bk,
                                    Pat,
                                    Guard,
                                    Body,
                                    FromOr
                                );
                                false -> xal_typed_match_unguarded_arm(
                                    Clauses,
                                    ScrutStr,
                                    OrigScrut,
                                    Sk,
                                    Vt,
                                    Tsigs,
                                    Tenv,
                                    RetK,
                                    Acc,
                                    SeenCtors,
                                    SeenUng,
                                    CovWild,
                                    SynCtors,
                                    SynWild,
                                    UngPats,
                                    Bk,
                                    Pat,
                                    Body,
                                    FromOr,
                                    IsLast,
                                    Item
                                )
                            end
                        end
                    end
            end
    end.

%% Translates a typed `match` expression into Lean `match`, binding non-symbol or shadowed guarded scrutinees in `__xal_tm`.
xal_typed_match(Scrut, Clauses, Vt, Tsigs, Tenv, ExpectedK) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> nil;
        false ->
            Rs = xal_typed_expr(Scrut, Vt, Tsigs, Tenv, nil, nil),
            case (Rs =:= nil orelse Rs =:= []) of
                true -> nil;
                false ->
                    Sstr = al_cdr(Rs),
                    Tcls = xal_tag_match_clauses(Clauses, nil, nil),
                    UseLet = case (not is_atom(Scrut)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(xal_match_clauses_have_guard_p(Tcls)) of
                                true ->
                                    xal_match_clauses_bind_sym_p(Tcls, Scrut, xal_tenv_vmap(Tenv));
                                false -> nil
                            end
                    end,
                    ScId = case al_truthy(UseLet) of
                        true -> "__xal_tm";
                        false -> Sstr
                    end,
                    Cr = case al_truthy(xal_match_has_unsafe_nested_catchall_p(Tcls, Tenv, #{})) of
                        true -> [nil];
                        false ->
                            xal_typed_match_clauses_with(
                                Tcls,
                                ScId,
                                Scrut,
                                al_car(Rs),
                                Vt,
                                Tsigs,
                                Tenv,
                                ExpectedK,
                                nil,
                                #{},
                                nil,
                                nil,
                                #{},
                                nil,
                                nil
                            )
                    end,
                    case al_null(al_car(Cr)) of
                        true -> nil;
                        false -> case al_truthy(UseLet) of
                            true -> al_cons(al_car(Cr), ("(let __xal_tm : " ++ xal_kind_lean_type(al_car(Rs)) ++ " := " ++ Sstr ++ "; " ++ al_cdr(Cr) ++ ")"));
                            false -> Cr
                        end
                    end
            end
    end.

%% Identifies typed packed-vector and length-indexed boxed-vector kinds whose `(len v)` lowers to `Int.ofNat v.length`.
xal_typed_vec_len_kind_p(K) ->
    ((K =:= i64vec) orelse
        (K =:= f64vec) orelse
        (K =:= f32vec) orelse
        (K =:= i32vec) orelse
        (K =:= u8vec) orelse
        (K =:= bvec)).

%% Wraps a translated non-optional value of kind `ik` into `(some ...)` when expected kind is `(opt ik)`.
xal_opt_coerce_res(R, ExpK) ->
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> case (al_truthy(xal_opt_kind_p(ExpK)) andalso
            (not al_truthy(xal_opt_kind_p(xal_strip_utd(al_car(R))))) andalso
            al_truthy(xal_kind_boundary_ok_p(al_car(R), al_car(al_cdr(ExpK)), nil))) of
            true -> al_cons(ExpK, ("(some " ++ al_cdr(R) ++ ")"));
            false -> R
        end
    end.

%% Recognizes an `if` condition testing nullness of an `(opt ik)` variable in `vt`, returning `(vec var ik null-is-then)` or nil.
xal_opt_if_var(CondE, Vt) ->
    case (is_atom(CondE) andalso
        (not (CondE =:= nil orelse CondE =:= [])) andalso
        maps:is_key(CondE, Vt) andalso
        al_truthy(xal_opt_kind_p(maps:get(CondE, Vt, nil)))) of
        true -> al_vec([CondE, al_car(al_cdr(maps:get(CondE, Vt, nil))), nil]);
        false -> case ((is_list(CondE) andalso CondE =/= []) andalso
            al_truthy(xal_proper_list_p(CondE)) andalso
            (xal_proper_list_len(CondE) =:= 2) andalso
            (al_car(CondE) =:= null) andalso
            is_atom(al_car(al_cdr(CondE))) andalso
            maps:is_key(al_car(al_cdr(CondE)), Vt) andalso
            al_truthy(xal_opt_kind_p(maps:get(al_car(al_cdr(CondE)), Vt, nil)))) of
            true -> al_vec([al_car(al_cdr(CondE)), al_car(al_cdr(maps:get(al_car(al_cdr(CondE)), Vt, nil))), true]);
            false -> case ((is_list(CondE) andalso CondE =/= []) andalso
                al_truthy(xal_proper_list_p(CondE)) andalso
                (xal_proper_list_len(CondE) =:= 2) andalso
                (al_car(CondE) =:= 'not')) of
                true -> In = xal_opt_if_var(al_car(al_cdr(CondE)), Vt),
                case (In =:= nil orelse In =:= []) of
                    true -> nil;
                    false -> al_vec([al_at(In, 0), al_at(In, 1), (not al_truthy(al_at(In, 2)))])
                end;
                false -> nil
            end
        end
    end.

%% Translates an f32 operation's input, rounding integers to f32 before widening for the typed model.
xal_typed_as_float(Expr, Vt, Tsigs, Tenv) ->
    R = xal_typed_expr(Expr, Vt, Tsigs, Tenv, nil, float),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> case al_truthy(xaln_tag_p(R, float)) of
            true -> al_cdr(R);
            false -> case al_truthy(xaln_tag_p(R, int)) of
                true -> ("(aIntToF32Float " ++ al_cdr(R) ++ ")");
                false -> nil
            end
        end
    end.

%% Translates literal `f32-vec-from-list` elements into Lean `Float` expressions rounded via `aF32Cast`.
xal_typed_float_list(Xs, Vt, Tsigs, Tenv, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            S = xal_typed_as_float(al_car(Xs), Vt, Tsigs, Tenv),
            case (S =:= nil orelse S =:= []) of
                true -> [nil];
                false -> xal_typed_float_list(al_cdr(Xs), Vt, Tsigs, Tenv, al_cons(("(aF32Cast " ++ S ++ ")"), Acc))
            end
    end.

%% Translates literal `i32`/`u8`-vec-from-list elements into Lean `Int` terms optionally wrapped with a range helper.
xal_typed_int_list(Xs, Vt, Tsigs, Tenv, WrapFn, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            R = xal_typed_expr(al_car(Xs), Vt, Tsigs, Tenv, nil, int),
            case ((R =:= nil orelse R =:= []) orelse (not al_truthy(xaln_tag_p(R, int)))) of
                true -> [nil];
                false ->
                    xal_typed_int_list(
                        al_cdr(Xs),
                        Vt,
                        Tsigs,
                        Tenv,
                        WrapFn,
                        al_cons(case (WrapFn =:= nil orelse WrapFn =:= []) of
                            true -> al_cdr(R);
                            false -> ("(" ++ WrapFn ++ " " ++ al_cdr(R) ++ ")")
                        end, Acc)
                    )
            end
    end.

%% Detects calls to typed user functions inside `and`/`or` tails so short-circuiting uses dependent `if _h :`.
xal_expr_has_tsigs_call_p(Work, Tsigs) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> nil;
        false ->
            E = al_car(Work),
            Rem = al_cdr(Work),
            case (is_tuple(E) andalso element(1, E) =:= al_vec) of
                true -> xal_expr_has_tsigs_call_p(Rem, Tsigs);
                false -> case (not (is_list(E) andalso E =/= [])) of
                    true -> xal_expr_has_tsigs_call_p(Rem, Tsigs);
                    false -> Hd = al_car(E),
                    case (is_atom(Hd) andalso (Hd =:= quote)) of
                        true -> xal_expr_has_tsigs_call_p(Rem, Tsigs);
                        false -> case (is_atom(Hd) andalso maps:is_key(Hd, Tsigs)) of
                            true -> true;
                            false -> Next = case al_truthy(xal_proper_list_p(E)) of
                                true -> xal_rev_append(E, Rem);
                                false -> Rem
                            end,
                            xal_expr_has_tsigs_call_p(Next, Tsigs)
                        end
                    end
                end
            end
    end.

%% Emits short-circuiting `and` via nested dependent `if _h :` expressions so later clauses receive earlier refinements.
xal_typed_and_dep(Args, Vt, Tsigs, Tenv) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(bool, "true");
        false -> case al_null(al_cdr(Args)) of
            true -> R = xal_typed_expr(al_car(Args), Vt, Tsigs, Tenv, nil, bool),
            case al_truthy(xal_boolish_p(R)) of
                true -> R;
                false -> nil
            end;
            false -> R1 = xal_typed_expr(al_car(Args), Vt, Tsigs, Tenv, true, bool),
            case (not al_truthy(xal_boolish_p(R1))) of
                true -> nil;
                false ->
                    Vt1 = xal_vt_add_nz_from_pred(al_car(Args), Vt),
                    R2 = xal_typed_and_dep(al_cdr(Args), Vt1, Tsigs, Tenv),
                    case (R2 =:= nil orelse R2 =:= []) of
                        true -> nil;
                        false -> al_cons(al_car(R2), ("(if _h : " ++ al_cdr(R1) ++ " then " ++ al_cdr(R2) ++ " else false)"))
                    end
            end
        end
    end.

%% Emits short-circuiting `or` via nested dependent `if _h :` expressions, refining later clauses with negated tests.
xal_typed_or_dep(Args, Vt, Tsigs, Tenv) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(bool, "false");
        false -> case al_null(al_cdr(Args)) of
            true -> R = xal_typed_expr(al_car(Args), Vt, Tsigs, Tenv, nil, bool),
            case al_truthy(xal_boolish_p(R)) of
                true -> R;
                false -> nil
            end;
            false -> R1 = xal_typed_expr(al_car(Args), Vt, Tsigs, Tenv, true, bool),
            case (not al_truthy(xal_boolish_p(R1))) of
                true -> nil;
                false ->
                    Vt1 = xal_vt_add_nz_from_pred(['not', al_car(Args)], Vt),
                    R2 = xal_typed_or_dep(al_cdr(Args), Vt1, Tsigs, Tenv),
                    case (R2 =:= nil orelse R2 =:= []) of
                        true -> nil;
                        false -> al_cons(xal_andor_kind('or', [al_car(R1), al_car(R2)]), ("(if _h : " ++ al_cdr(R1) ++ " then true else " ++ al_cdr(R2) ++ ")"))
                    end
            end
        end
    end.

%% Evaluates parallel `let` initializers into sequential `__xal_pb_N` temps to preserve non-recursive scoping in Lean.
xal_emit_par_let_temps(Pnames, Vstrs, Bstr, Idx, Tnames) ->
    case (Vstrs =:= nil orelse Vstrs =:= []) of
        true -> xal_typed_let_star_emit(Pnames, lists:reverse(Tnames), Bstr);
        false ->
            Tn = ("__xal_pb_" ++ al_str(Idx)),
            ("(let " ++ Tn ++ " := " ++ al_car(Vstrs) ++ "; " ++ xal_emit_par_let_temps(Pnames, al_cdr(Vstrs), Bstr, al_wrap((Idx + 1)), al_cons(Tn, Tnames)) ++ ")")
    end.

%% Translates an expression into native Lean typed syntax and taints untrusted `bool` results into `'tbool` (a newtype
%% `<n>-p` predicate is canonical t/nil and stays `'bool`).
xal_typed_expr(Expr, Vt, Tsigs, Tenv, PropCtx, ExpectedK) ->
    Ek = xal_strip_utd(ExpectedK),
    R = xal_typed_expr_core(Expr, Vt, Tsigs, Tenv, PropCtx, Ek),
    xal_opt_coerce_res(
        case ((is_list(Expr) andalso Expr =/= []) andalso
            is_atom(al_car(Expr)) andalso
            (not maps:is_key(al_car(Expr), Vt)) andalso
            (not al_null(xal_t21a_pred_nt(al_car(Expr), xal_tenv_smap(Tenv))))) of
            true -> R;
            false -> xal_taint_result(Expr, Tsigs, R)
        end,
        Ek
    ).

%% Verify argument kinds and emit the selected ADT constructor.
% local
xal_typed_expr_adt(Hd, Args, Len, Vt, Tsigs, Tenv, ExpectedK, Vmap, Smap, Dmap) ->
    Vi = maps:get(Hd, Vmap, nil),
    Tname = al_at(Vi, 0),
    Vname = al_at(Vi, 1),
    Ftypes = al_at(Vi, 3),
    Tps = al_at(Vi, 4),
    Cname = (xal_lean_type_ident(Tname) ++ "." ++ xal_lean_variant_ident(Vname)),
    case (not (Len =:= xal_proper_list_len(Ftypes))) of
        true -> nil;
        false -> case (Tps =:= nil orelse Tps =:= []) of
            true -> case al_truthy(xal_any_aval_field_guarded_p(Ftypes, nil, nil, Smap, Dmap)) of
                true -> nil;
                false ->
                    Fkinds = xal_field_kinds_list(Ftypes, Smap, Dmap, nil),
                    xal_let_ok_nil(
                        (astrs(xal_typed_call_args(Args, Fkinds, Vt, Tsigs, Tenv, nil)))(),
                        al_cons([data, Tname, nil], case (astrs =:= nil orelse astrs =:= []) of
                            true -> Cname;
                            false -> ("(" ++ Cname ++ " " ++ xal_join(astrs, " ") ++ ")")
                        end)
                    )
            end;
            false -> ExpTargs = case ((is_list(ExpectedK) andalso ExpectedK =/= []) andalso
                al_truthy(xaln_tag_p(ExpectedK, data)) andalso
                (al_car(al_cdr(ExpectedK)) =:= Tname)) of
                true -> xal_kind_targs(ExpectedK);
                false -> nil
            end,
            case (not (ExpTargs =:= nil orelse ExpTargs =:= [])) of
                true ->
                    TpEnv = xal_make_tp_env(Tps, ExpTargs, #{}),
                    case al_truthy(xal_any_aval_field_guarded_p(Ftypes, Tps, TpEnv, Smap, Dmap)) of
                        true -> nil;
                        false ->
                            Fkinds_1 = xal_field_kinds_list_in(Ftypes, TpEnv, Smap, Dmap, nil),
                            xal_let_ok_nil(
                                (astrs(xal_typed_call_args(Args, Fkinds_1, Vt, Tsigs, Tenv, nil)))(),
                                begin
                                    App = case (astrs =:= nil orelse astrs =:= []) of
                                        true -> Cname;
                                        false -> (Cname ++ " " ++ xal_join(astrs, " "))
                                    end,
                                    al_cons(ExpectedK, ("(" ++ App ++ " : " ++ xal_kind_lean_type(ExpectedK) ++ ")"))
                                end
                            )
                    end;
                false ->
                    Ir = xal_typed_infer_ctor_args(Args, Ftypes, Tps, #{}, Vt, Tsigs, Tenv, nil),
                    case al_null(al_car(Ir)) of
                        true -> nil;
                        false ->
                            TpEnv_1 = al_car(al_cdr(Ir)),
                            Astrs = al_cdr(al_cdr(Ir)),
                            case al_truthy(xal_any_aval_field_guarded_p(Ftypes, Tps, TpEnv_1, Smap, Dmap)) of
                                true -> nil;
                                false ->
                                    xal_let_ok_nil(
                                        (tr(xal_resolve_targs_from_map(Tps, TpEnv_1, nil)))(),
                                        begin
                                            Rk = [data, Tname, tr],
                                            App_1 = case (Astrs =:= nil orelse Astrs =:= []) of
                                                true -> Cname;
                                                false -> (Cname ++ " " ++ xal_join(Astrs, " "))
                                            end,
                                            al_cons(Rk, ("(" ++ App_1 ++ " : " ++ xal_kind_lean_type(Rk) ++ ")"))
                                        end
                                    )
                            end
                    end
            end
        end
    end.

%% Check and emit structure construction, field reads, and functional updates.
% local
xal_typed_expr_struct(Hd, Args, Len, Vt, Tsigs, Tenv, ExpectedK, Sop, Smap, Dmap) ->
    Opinfo = maps:get(Hd, Sop, nil),
    Okind = al_at(Opinfo, 0),
    Sn = al_at(Opinfo, 1),
    Tps = al_at(Opinfo, 4),
    case (Okind =:= make) of
        true -> Ftypes = al_at(Opinfo, 3),
        Mkname = (xal_lean_type_ident(Sn) ++ ".mk"),
        case (not (Len =:= xal_proper_list_len(Ftypes))) of
            true -> nil;
            false -> case (Tps =:= nil orelse Tps =:= []) of
                true -> case al_truthy(xal_any_aval_field_guarded_p(Ftypes, nil, nil, Smap, Dmap)) of
                    true -> nil;
                    false ->
                        Fkinds = xal_field_kinds_list(Ftypes, Smap, Dmap, nil),
                        xal_let_ok_nil(
                            (astrs(xal_typed_call_args(Args, Fkinds, Vt, Tsigs, Tenv, nil)))(),
                            al_cons([struct, Sn, nil], case (astrs =:= nil orelse astrs =:= []) of
                                true -> Mkname;
                                false -> ("(" ++ Mkname ++ " " ++ xal_join(astrs, " ") ++ ")")
                            end)
                        )
                end;
                false -> ExpTargs = case ((is_list(ExpectedK) andalso ExpectedK =/= []) andalso
                    al_truthy(xaln_tag_p(ExpectedK, struct)) andalso
                    (al_car(al_cdr(ExpectedK)) =:= Sn)) of
                    true -> xal_kind_targs(ExpectedK);
                    false -> nil
                end,
                case (not (ExpTargs =:= nil orelse ExpTargs =:= [])) of
                    true ->
                        TpEnv = xal_make_tp_env(Tps, ExpTargs, #{}),
                        case al_truthy(xal_any_aval_field_guarded_p(Ftypes, Tps, TpEnv, Smap, Dmap)) of
                            true -> nil;
                            false ->
                                Fkinds_1 = xal_field_kinds_list_in(Ftypes, TpEnv, Smap, Dmap, nil),
                                xal_let_ok_nil(
                                    (astrs(xal_typed_call_args(Args, Fkinds_1, Vt, Tsigs, Tenv, nil)))(),
                                    begin
                                        App = case (astrs =:= nil orelse astrs =:= []) of
                                            true -> Mkname;
                                            false -> (Mkname ++ " " ++ xal_join(astrs, " "))
                                        end,
                                        al_cons(ExpectedK, ("(" ++ App ++ " : " ++ xal_kind_lean_type(ExpectedK) ++ ")"))
                                    end
                                )
                        end;
                    false ->
                        Ir = xal_typed_infer_ctor_args(Args, Ftypes, Tps, #{}, Vt, Tsigs, Tenv, nil),
                        case al_null(al_car(Ir)) of
                            true -> nil;
                            false ->
                                TpEnv_1 = al_car(al_cdr(Ir)),
                                Astrs = al_cdr(al_cdr(Ir)),
                                case al_truthy(xal_any_aval_field_guarded_p(Ftypes, Tps, TpEnv_1, Smap, Dmap)) of
                                    true -> nil;
                                    false ->
                                        xal_let_ok_nil(
                                            (tr(xal_resolve_targs_from_map(Tps, TpEnv_1, nil)))(),
                                            begin
                                                Rk = [struct, Sn, tr],
                                                App_1 = case (Astrs =:= nil orelse Astrs =:= []) of
                                                    true -> Mkname;
                                                    false -> (Mkname ++ " " ++ xal_join(Astrs, " "))
                                                end,
                                                al_cons(Rk, ("(" ++ App_1 ++ " : " ++ xal_kind_lean_type(Rk) ++ ")"))
                                            end
                                        )
                                end
                        end
                end
            end
        end;
        false -> case ((Okind =:= get) andalso (Len =:= 1)) of
            true -> R0 = xal_typed_expr(al_car(Args), Vt, Tsigs, Tenv, nil, nil),
            case ((R0 =:= nil orelse R0 =:= []) orelse
                (not al_pairp(xal_strip_utd(al_car(R0)))) orelse
                (not al_truthy(xaln_tag_p(xal_strip_utd(al_car(R0)), struct))) orelse
                (not (al_car(al_cdr(xal_strip_utd(al_car(R0)))) =:= Sn))) of
                true -> nil;
                false ->
                    TpEnv_2 = xal_make_tp_env(Tps, xal_kind_targs(xal_strip_utd(al_car(R0))), #{}),
                    case al_truthy(xal_aval_field_guarded_p(al_at(Opinfo, 3), Tps, TpEnv_2, Smap, Dmap)) of
                        true -> nil;
                        false ->
                            Fk0 = xal_field_type_kind_in(al_at(Opinfo, 3), TpEnv_2, Smap, Dmap),
                            Fk = case (Tps =:= nil orelse Tps =:= []) of
                                true -> Fk0;
                                false -> xal_utd_kind(Fk0)
                            end,
                            al_cons(Fk, (al_cdr(R0) ++ "." ++ xal_lean_ident(al_at(Opinfo, 2))))
                    end
            end;
            false -> case ((Okind =:= set) andalso (Len =:= 2)) of
                true -> R0_1 = xal_typed_expr(al_nth(0, Args), Vt, Tsigs, Tenv, nil, nil),
                case ((R0_1 =:= nil orelse R0_1 =:= []) orelse
                    (not al_pairp(xal_strip_utd(al_car(R0_1)))) orelse
                    (not al_truthy(xaln_tag_p(xal_strip_utd(al_car(R0_1)), struct))) orelse
                    (not (al_car(al_cdr(xal_strip_utd(al_car(R0_1)))) =:= Sn))) of
                    true -> nil;
                    false ->
                        TpEnv_3 = xal_make_tp_env(Tps, xal_kind_targs(xal_strip_utd(al_car(R0_1))), #{}),
                        case al_truthy(xal_aval_field_guarded_p(al_at(Opinfo, 3), Tps, TpEnv_3, Smap, Dmap)) of
                            true -> nil;
                            false ->
                                Fk_1 = xal_field_type_kind_in(al_at(Opinfo, 3), TpEnv_3, Smap, Dmap),
                                R1 = xal_typed_expr(al_nth(1, Args), Vt, Tsigs, Tenv, nil, Fk_1),
                                case ((not (R1 =:= nil orelse R1 =:= [])) andalso
                                    al_truthy(xal_kind_boundary_ok_p(al_car(R1), Fk_1, true))) of
                                    true -> al_cons(xal_strip_utd(al_car(R0_1)), ("{ " ++ al_cdr(R0_1) ++ " with " ++ xal_lean_ident(al_at(Opinfo, 2)) ++ " := " ++ al_cdr(R1) ++ " }"));
                                    false -> nil
                                end
                        end
                end;
                false -> nil
            end
        end
    end.

%% Check i64-vector operations against index, length, and element facts.
% local
xal_typed_expr_i64_vectors(Hd, Args, Len, Vt, Tsigs, Tenv, PropCtx, ExpectedK, Vmap, Sop, Smap, Dmap) ->
    case al_truthy(xal_t21c_vecx_op_p(Hd)) of
        true -> xal_t21c_typed_expr(Hd, Args, Len, Vt, Tsigs, Tenv, nil);
        false -> case ((Hd =:= 'i64-vec-len') andalso (Len =:= 1)) of
            true -> R = xal_typed_expr(al_car(Args), Vt, Tsigs, Tenv, nil, i64vec),
            case ((not (R =:= nil orelse R =:= [])) andalso al_truthy(xaln_tag_p(R, i64vec))) of
                true -> al_cons(int, ("(aI64VecLenTyped " ++ al_cdr(R) ++ ")"));
                false -> nil
            end;
            false -> case ((Hd =:= 'i64-vec-make') andalso (Len =:= 2)) of
                true -> case (not al_truthy(xal_i64vec_safe_p('i64-vec-make', Args, Vt))) of
                    true -> nil;
                    false ->
                        R0 = xal_typed_expr(al_nth(0, Args), Vt, Tsigs, Tenv, nil, int),
                        R1 = xal_typed_expr(al_nth(1, Args), Vt, Tsigs, Tenv, nil, int),
                        case ((not (R0 =:= nil orelse R0 =:= [])) andalso
                            (not (R1 =:= nil orelse R1 =:= [])) andalso
                            al_truthy(xaln_tag_p(R0, int)) andalso
                            al_truthy(xaln_tag_p(R1, int))) of
                            true -> al_cons(i64vec, ("(aI64VecMakeTyped " ++ al_cdr(R0) ++ " " ++ al_cdr(R1) ++ ")"));
                            false -> nil
                        end
                end;
                false -> case ((Hd =:= 'i64-vec-ref') andalso (Len =:= 2)) of
                    true -> case (not al_truthy(xal_i64vec_safe_p('i64-vec-ref', Args, Vt))) of
                        true -> nil;
                        false ->
                            R0_1 = xal_typed_expr(al_nth(0, Args), Vt, Tsigs, Tenv, nil, i64vec),
                            R1_1 = xal_typed_expr(al_nth(1, Args), Vt, Tsigs, Tenv, nil, int),
                            case ((not (R0_1 =:= nil orelse R0_1 =:= [])) andalso
                                (not (R1_1 =:= nil orelse R1_1 =:= [])) andalso
                                al_truthy(xaln_tag_p(R0_1, i64vec)) andalso
                                al_truthy(xaln_tag_p(R1_1, int))) of
                                true -> al_cons(int, ("(aI64VecRefTyped " ++ al_cdr(R0_1) ++ " " ++ al_cdr(R1_1) ++ ")"));
                                false -> nil
                            end
                    end;
                    false -> case ((Hd =:= 'i64-vec-set') andalso (Len =:= 3)) of
                        true -> case (not al_truthy(xal_i64vec_safe_p('i64-vec-set', Args, Vt))) of
                            true -> nil;
                            false ->
                                R0_2 = xal_typed_expr(al_nth(0, Args), Vt, Tsigs, Tenv, nil, i64vec),
                                R1_2 = xal_typed_expr(al_nth(1, Args), Vt, Tsigs, Tenv, nil, int),
                                R2 = xal_typed_expr(al_nth(2, Args), Vt, Tsigs, Tenv, nil, int),
                                case ((not (R0_2 =:= nil orelse R0_2 =:= [])) andalso
                                    (not (R1_2 =:= nil orelse R1_2 =:= [])) andalso
                                    (not (R2 =:= nil orelse R2 =:= [])) andalso
                                    al_truthy(xaln_tag_p(R0_2, i64vec)) andalso
                                    al_truthy(xaln_tag_p(R1_2, int)) andalso
                                    al_truthy(xaln_tag_p(R2, int))) of
                                    true -> al_cons(i64vec, ("(aI64VecSetTyped " ++ al_cdr(R0_2) ++ " " ++ al_cdr(R1_2) ++ " " ++ al_cdr(R2) ++ ")"));
                                    false -> nil
                                end
                        end;
                        false -> case ((Hd =:= 'i64-vec-sum') andalso (Len =:= 1)) of
                            true -> R_1 = xal_typed_expr(al_car(Args), Vt, Tsigs, Tenv, nil, i64vec),
                            case ((not (R_1 =:= nil orelse R_1 =:= [])) andalso al_truthy(xaln_tag_p(R_1, i64vec))) of
                                true -> al_cons(int, ("(aSumInts " ++ al_cdr(R_1) ++ ")"));
                                false -> nil
                            end;
                            false -> xal_typed_expr_f32_vectors(
                                Hd,
                                Args,
                                Len,
                                Vt,
                                Tsigs,
                                Tenv,
                                PropCtx,
                                ExpectedK,
                                Vmap,
                                Sop,
                                Smap,
                                Dmap
                            )
                        end
                    end
                end
            end
        end
    end.

%% Lower f32-vector construction and lane operations after typed bounds checks.
% local
xal_typed_expr_f32_vectors(Hd, Args, Len, Vt, Tsigs, Tenv, PropCtx, ExpectedK, Vmap, Sop, Smap, Dmap) ->
    case ((Hd =:= 'f32-vec-len') andalso (Len =:= 1)) of
        true -> R = xal_typed_expr(al_car(Args), Vt, Tsigs, Tenv, nil, f32vec),
        case ((not (R =:= nil orelse R =:= [])) andalso al_truthy(xaln_tag_p(R, f32vec))) of
            true -> al_cons(int, ("(aF32VecLenTyped " ++ al_cdr(R) ++ ")"));
            false -> nil
        end;
        false -> case ((Hd =:= 'f32-vec-make') andalso (Len =:= 2)) of
            true -> case (not al_truthy(xal_vec_safe_p('f32-vec-make', Args, Vt))) of
                true -> nil;
                false ->
                    R0 = xal_typed_expr(al_nth(0, Args), Vt, Tsigs, Tenv, nil, int),
                    S1 = xal_typed_as_float(al_nth(1, Args), Vt, Tsigs, Tenv),
                    case ((not (R0 =:= nil orelse R0 =:= [])) andalso
                        al_truthy(xaln_tag_p(R0, int)) andalso
                        (not (S1 =:= nil orelse S1 =:= []))) of
                        true -> al_cons(f32vec, ("(aF32VecMakeTyped " ++ al_cdr(R0) ++ " " ++ S1 ++ ")"));
                        false -> nil
                    end
            end;
            false -> case ((Hd =:= 'f32-vec-from-list') andalso (Len =:= 1)) of
                true -> case (not al_truthy(xal_vec_safe_p('f32-vec-from-list', Args, Vt))) of
                    true -> nil;
                    false ->
                        xal_let_ok_nil(
                            (lr(xal_literal_list_elems(al_car(Args))))(fr(xal_typed_float_list(lr, Vt, Tsigs, Tenv, nil))),
                            al_cons(f32vec, ("[" ++ xal_join(fr, ", ") ++ "]"))
                        )
                end;
                false -> case ((Hd =:= 'f32-vec-ref') andalso (Len =:= 2)) of
                    true -> case (not al_truthy(xal_vec_safe_p('f32-vec-ref', Args, Vt))) of
                        true -> nil;
                        false ->
                            xaln_emit_binop(
                                xal_typed_expr(al_nth(0, Args), Vt, Tsigs, Tenv, nil, f32vec),
                                xal_typed_expr(al_nth(1, Args), Vt, Tsigs, Tenv, nil, int),
                                f32vec,
                                int,
                                float,
                                "(aF32VecRefTyped "
                            )
                    end;
                    false -> case ((Hd =:= 'f32-vec-set') andalso (Len =:= 3)) of
                        true -> case (not al_truthy(xal_vec_safe_p('f32-vec-set', Args, Vt))) of
                            true -> nil;
                            false ->
                                R0_1 = xal_typed_expr(al_nth(0, Args), Vt, Tsigs, Tenv, nil, f32vec),
                                R1 = xal_typed_expr(al_nth(1, Args), Vt, Tsigs, Tenv, nil, int),
                                S2 = xal_typed_as_float(al_nth(2, Args), Vt, Tsigs, Tenv),
                                case ((not (R0_1 =:= nil orelse R0_1 =:= [])) andalso
                                    (not (R1 =:= nil orelse R1 =:= [])) andalso
                                    (not (S2 =:= nil orelse S2 =:= [])) andalso
                                    al_truthy(xaln_tag_p(R0_1, f32vec)) andalso
                                    al_truthy(xaln_tag_p(R1, int))) of
                                    true -> al_cons(f32vec, ("(aF32VecSetTyped " ++ al_cdr(R0_1) ++ " " ++ al_cdr(R1) ++ " " ++ S2 ++ ")"));
                                    false -> nil
                                end
                        end;
                        false -> case ((Hd =:= 'f32-vec-add') andalso (Len =:= 2)) of
                            true -> case (not al_truthy(xal_vec_safe_p('f32-vec-add', Args, Vt))) of
                                true -> nil;
                                false ->
                                    xaln_emit_binop(
                                        xal_typed_expr(al_nth(0, Args), Vt, Tsigs, Tenv, nil, f32vec),
                                        xal_typed_expr(al_nth(1, Args), Vt, Tsigs, Tenv, nil, f32vec),
                                        f32vec,
                                        f32vec,
                                        f32vec,
                                        "(aF32VecAddTyped "
                                    )
                            end;
                            false -> case ((Hd =:= 'f32-vec-scale') andalso (Len =:= 2)) of
                                true -> case (not al_truthy(xal_vec_safe_p('f32-vec-scale', Args, Vt))) of
                                    true -> nil;
                                    false ->
                                        R0_2 = xal_typed_expr(al_nth(0, Args), Vt, Tsigs, Tenv, nil, f32vec),
                                        S1_1 = xal_typed_as_float(al_nth(1, Args), Vt, Tsigs, Tenv),
                                        case ((not (R0_2 =:= nil orelse R0_2 =:= [])) andalso
                                            al_truthy(xaln_tag_p(R0_2, f32vec)) andalso
                                            (not (S1_1 =:= nil orelse S1_1 =:= []))) of
                                            true -> al_cons(f32vec, ("(aF32VecScaleTyped " ++ al_cdr(R0_2) ++ " " ++ S1_1 ++ ")"));
                                            false -> nil
                                        end
                                end;
                                false -> case ((Hd =:= 'f32-vec-dot') andalso (Len =:= 2)) of
                                    true -> case (not al_truthy(xal_vec_safe_p('f32-vec-dot', Args, Vt))) of
                                        true -> nil;
                                        false ->
                                            xaln_emit_binop(
                                                xal_typed_expr(al_nth(0, Args), Vt, Tsigs, Tenv, nil, f32vec),
                                                xal_typed_expr(al_nth(1, Args), Vt, Tsigs, Tenv, nil, f32vec),
                                                f32vec,
                                                f32vec,
                                                float,
                                                "(aF32VecDotTyped "
                                            )
                                    end;
                                    false -> case ((Hd =:= 'f32-vec-sum') andalso (Len =:= 1)) of
                                        true -> R_1 = xal_typed_expr(al_car(Args), Vt, Tsigs, Tenv, nil, f32vec),
                                        case ((not (R_1 =:= nil orelse R_1 =:= [])) andalso al_truthy(xaln_tag_p(R_1, f32vec))) of
                                            true -> al_cons(float, ("(aF32VecSumTyped " ++ al_cdr(R_1) ++ ")"));
                                            false -> nil
                                        end;
                                        false -> xal_typed_expr_i32_vectors(
                                            Hd,
                                            Args,
                                            Len,
                                            Vt,
                                            Tsigs,
                                            Tenv,
                                            PropCtx,
                                            ExpectedK,
                                            Vmap,
                                            Sop,
                                            Smap,
                                            Dmap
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

%% Lower signed narrow-vector operations in the unboxed model.
% local
xal_typed_expr_i32_vectors(Hd, Args, Len, Vt, Tsigs, Tenv, PropCtx, ExpectedK, Vmap, Sop, Smap, Dmap) ->
    case ((Hd =:= 'i32-vec-len') andalso (Len =:= 1)) of
        true -> R = xal_typed_expr(al_car(Args), Vt, Tsigs, Tenv, nil, i32vec),
        case ((not (R =:= nil orelse R =:= [])) andalso al_truthy(xaln_tag_p(R, i32vec))) of
            true -> al_cons(int, ("(aI32VecLenTyped " ++ al_cdr(R) ++ ")"));
            false -> nil
        end;
        false -> case ((Hd =:= 'i32-vec-make') andalso (Len =:= 2)) of
            true -> case (not al_truthy(xal_vec_safe_p('i32-vec-make', Args, Vt))) of
                true -> nil;
                false ->
                    xaln_emit_binop(
                        xal_typed_expr(al_nth(0, Args), Vt, Tsigs, Tenv, nil, int),
                        xal_typed_expr(al_nth(1, Args), Vt, Tsigs, Tenv, nil, int),
                        int,
                        int,
                        i32vec,
                        "(aI32VecMakeTyped "
                    )
            end;
            false -> case ((Hd =:= 'i32-vec-from-list') andalso (Len =:= 1)) of
                true -> case (not al_truthy(xal_vec_safe_p('i32-vec-from-list', Args, Vt))) of
                    true -> nil;
                    false ->
                        xal_let_ok_nil(
                            (lr(xal_literal_list_elems(al_car(Args))))(ir(xal_typed_int_list(lr, Vt, Tsigs, Tenv, "aI32Wrap", nil))),
                            al_cons(i32vec, ("[" ++ xal_join(ir, ", ") ++ "]"))
                        )
                end;
                false -> case ((Hd =:= 'i32-vec-ref') andalso (Len =:= 2)) of
                    true -> case (not al_truthy(xal_vec_safe_p('i32-vec-ref', Args, Vt))) of
                        true -> nil;
                        false ->
                            xaln_emit_binop(
                                xal_typed_expr(al_nth(0, Args), Vt, Tsigs, Tenv, nil, i32vec),
                                xal_typed_expr(al_nth(1, Args), Vt, Tsigs, Tenv, nil, int),
                                i32vec,
                                int,
                                int,
                                "(aI32VecRefTyped "
                            )
                    end;
                    false -> case ((Hd =:= 'i32-vec-set') andalso (Len =:= 3)) of
                        true -> case (not al_truthy(xal_vec_safe_p('i32-vec-set', Args, Vt))) of
                            true -> nil;
                            false ->
                                R0 = xal_typed_expr(al_nth(0, Args), Vt, Tsigs, Tenv, nil, i32vec),
                                R1 = xal_typed_expr(al_nth(1, Args), Vt, Tsigs, Tenv, nil, int),
                                R2 = xal_typed_expr(al_nth(2, Args), Vt, Tsigs, Tenv, nil, int),
                                case ((not (R0 =:= nil orelse R0 =:= [])) andalso
                                    (not (R1 =:= nil orelse R1 =:= [])) andalso
                                    (not (R2 =:= nil orelse R2 =:= [])) andalso
                                    al_truthy(xaln_tag_p(R0, i32vec)) andalso
                                    al_truthy(xaln_tag_p(R1, int)) andalso
                                    al_truthy(xaln_tag_p(R2, int))) of
                                    true -> al_cons(i32vec, ("(aI32VecSetTyped " ++ al_cdr(R0) ++ " " ++ al_cdr(R1) ++ " " ++ al_cdr(R2) ++ ")"));
                                    false -> nil
                                end
                        end;
                        false -> case ((Hd =:= 'i32-vec-add') andalso (Len =:= 2)) of
                            true -> case (not al_truthy(xal_vec_safe_p('i32-vec-add', Args, Vt))) of
                                true -> nil;
                                false ->
                                    xaln_emit_binop(
                                        xal_typed_expr(al_nth(0, Args), Vt, Tsigs, Tenv, nil, i32vec),
                                        xal_typed_expr(al_nth(1, Args), Vt, Tsigs, Tenv, nil, i32vec),
                                        i32vec,
                                        i32vec,
                                        i32vec,
                                        "(aI32VecAddTyped "
                                    )
                            end;
                            false -> case ((Hd =:= 'i32-vec-dot') andalso (Len =:= 2)) of
                                true -> case (not al_truthy(xal_vec_safe_p('i32-vec-dot', Args, Vt))) of
                                    true -> nil;
                                    false ->
                                        xaln_emit_binop(
                                            xal_typed_expr(al_nth(0, Args), Vt, Tsigs, Tenv, nil, i32vec),
                                            xal_typed_expr(al_nth(1, Args), Vt, Tsigs, Tenv, nil, i32vec),
                                            i32vec,
                                            i32vec,
                                            int,
                                            "(aI32VecDotTyped "
                                        )
                                end;
                                false -> case ((Hd =:= 'i32-vec-sum') andalso (Len =:= 1)) of
                                    true -> R_1 = xal_typed_expr(al_car(Args), Vt, Tsigs, Tenv, nil, i32vec),
                                    case ((not (R_1 =:= nil orelse R_1 =:= [])) andalso al_truthy(xaln_tag_p(R_1, i32vec))) of
                                        true -> al_cons(int, ("(aSumInts ((" ++ al_cdr(R_1) ++ ").map aI32Wrap))"));
                                        false -> nil
                                    end;
                                    false -> xal_typed_expr_u8_vectors(Hd, Args, Len, Vt, Tsigs, Tenv, PropCtx, ExpectedK, Vmap, Sop, Smap, Dmap)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Check byte-vector operations and the bounded start index of a search.
% local
xal_typed_expr_u8_vectors(Hd, Args, Len, Vt, Tsigs, Tenv, PropCtx, ExpectedK, Vmap, Sop, Smap, Dmap) ->
    case ((Hd =:= 'u8-vec-len') andalso (Len =:= 1)) of
        true -> R = xal_typed_expr(al_car(Args), Vt, Tsigs, Tenv, nil, u8vec),
        case ((not (R =:= nil orelse R =:= [])) andalso al_truthy(xaln_tag_p(R, u8vec))) of
            true -> al_cons(int, ("(aU8VecLenTyped " ++ al_cdr(R) ++ ")"));
            false -> nil
        end;
        false -> case ((Hd =:= 'u8-vec-make') andalso (Len =:= 2)) of
            true -> case (not al_truthy(xal_vec_safe_p('u8-vec-make', Args, Vt))) of
                true -> nil;
                false ->
                    xaln_emit_binop(
                        xal_typed_expr(al_nth(0, Args), Vt, Tsigs, Tenv, nil, int),
                        xal_typed_expr(al_nth(1, Args), Vt, Tsigs, Tenv, nil, int),
                        int,
                        int,
                        u8vec,
                        "(aU8VecMakeTyped "
                    )
            end;
            false -> case ((Hd =:= 'u8-vec-from-list') andalso (Len =:= 1)) of
                true -> case (not al_truthy(xal_vec_safe_p('u8-vec-from-list', Args, Vt))) of
                    true -> nil;
                    false ->
                        xal_let_ok_nil(
                            (lr(xal_literal_list_elems(al_car(Args))))(ir(xal_typed_int_list(lr, Vt, Tsigs, Tenv, "aU8Wrap", nil))),
                            al_cons(u8vec, ("[" ++ xal_join(ir, ", ") ++ "]"))
                        )
                end;
                false -> case ((Hd =:= 'u8-vec-ref') andalso (Len =:= 2)) of
                    true -> case (not al_truthy(xal_vec_safe_p('u8-vec-ref', Args, Vt))) of
                        true -> nil;
                        false ->
                            xaln_emit_binop(
                                xal_typed_expr(al_nth(0, Args), Vt, Tsigs, Tenv, nil, u8vec),
                                xal_typed_expr(al_nth(1, Args), Vt, Tsigs, Tenv, nil, int),
                                u8vec,
                                int,
                                int,
                                "(aU8VecRefTyped "
                            )
                    end;
                    false -> case ((Hd =:= 'u8-vec-set') andalso (Len =:= 3)) of
                        true -> case (not al_truthy(xal_vec_safe_p('u8-vec-set', Args, Vt))) of
                            true -> nil;
                            false ->
                                R0 = xal_typed_expr(al_nth(0, Args), Vt, Tsigs, Tenv, nil, u8vec),
                                R1 = xal_typed_expr(al_nth(1, Args), Vt, Tsigs, Tenv, nil, int),
                                R2 = xal_typed_expr(al_nth(2, Args), Vt, Tsigs, Tenv, nil, int),
                                case ((not (R0 =:= nil orelse R0 =:= [])) andalso
                                    (not (R1 =:= nil orelse R1 =:= [])) andalso
                                    (not (R2 =:= nil orelse R2 =:= [])) andalso
                                    al_truthy(xaln_tag_p(R0, u8vec)) andalso
                                    al_truthy(xaln_tag_p(R1, int)) andalso
                                    al_truthy(xaln_tag_p(R2, int))) of
                                    true -> al_cons(u8vec, ("(aU8VecSetTyped " ++ al_cdr(R0) ++ " " ++ al_cdr(R1) ++ " " ++ al_cdr(R2) ++ ")"));
                                    false -> nil
                                end
                        end;
                        false -> case ((Hd =:= 'u8-vec-find') andalso (Len =:= 3)) of
                            true -> case (not al_truthy(xal_vec_safe_p('u8-vec-find', Args, Vt))) of
                                true -> nil;
                                false ->
                                    R0_1 = xal_typed_expr(al_nth(0, Args), Vt, Tsigs, Tenv, nil, u8vec),
                                    R1_1 = xal_typed_expr(al_nth(1, Args), Vt, Tsigs, Tenv, nil, int),
                                    R2_1 = xal_typed_expr(al_nth(2, Args), Vt, Tsigs, Tenv, nil, int),
                                    case ((not (R0_1 =:= nil orelse R0_1 =:= [])) andalso
                                        (not (R1_1 =:= nil orelse R1_1 =:= [])) andalso
                                        (not (R2_1 =:= nil orelse R2_1 =:= [])) andalso
                                        al_truthy(xaln_tag_p(R0_1, u8vec)) andalso
                                        al_truthy(xaln_tag_p(R1_1, int)) andalso
                                        al_truthy(xaln_tag_p(R2_1, int))) of
                                        true -> al_cons(int, ("(aU8VecFindTyped " ++ al_cdr(R0_1) ++ " " ++ al_cdr(R1_1) ++ " " ++ al_cdr(R2_1) ++ ")"));
                                        false -> nil
                                    end
                            end;
                            false -> case ((Hd =:= 'u8-vec-sum') andalso (Len =:= 1)) of
                                true -> R_1 = xal_typed_expr(al_car(Args), Vt, Tsigs, Tenv, nil, u8vec),
                                case ((not (R_1 =:= nil orelse R_1 =:= [])) andalso al_truthy(xaln_tag_p(R_1, u8vec))) of
                                    true -> al_cons(int, ("(aSumInts ((" ++ al_cdr(R_1) ++ ").map aU8Wrap))"));
                                    false -> nil
                                end;
                                false -> xal_typed_expr_control(Hd, Args, Len, Vt, Tsigs, Tenv, PropCtx, ExpectedK, Vmap, Sop, Smap, Dmap)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Translate length tests and control flow with typed facts and proposition context.
% local
xal_typed_expr_control(Hd, Args, Len, Vt, Tsigs, Tenv, PropCtx, ExpectedK, Vmap, Sop, Smap, Dmap) ->
    case ((Hd =:= null) andalso (Len =:= 1)) of
        true -> R = xal_typed_expr(al_car(Args), Vt, Tsigs, Tenv, nil, nil),
        case (R =:= nil orelse R =:= []) of
            true -> nil;
            false -> case al_truthy(xal_list_kind_p(al_car(R))) of
                true -> Em = ("(" ++ al_cdr(R) ++ ").isEmpty"),
                al_cons(bool, case al_truthy(PropCtx) of
    true -> (Em ++ " = true");
    false -> Em
end);
                false -> case al_truthy(xal_opt_kind_p(al_car(R))) of
                    true -> Em_1 = ("(" ++ al_cdr(R) ++ ").isNone"),
                    al_cons(bool, case al_truthy(PropCtx) of
    true -> (Em_1 ++ " = true");
    false -> Em_1
end);
                    false -> case (al_pairp(al_car(R)) andalso (al_car(al_car(R)) =:= rlist)) of
                        true -> Em_2 = ("(" ++ al_cdr(R) ++ " = AVal.nil)"),
                        al_cons(bool, case al_truthy(PropCtx) of
    true -> Em_2;
    false -> ("(decide " ++ Em_2 ++ ")")
end);
                        false -> nil
                    end
                end
            end
        end;
        false -> case (((Hd =:= length) orelse (Hd =:= len) orelse (Hd =:= 'string-length') orelse (Hd =:= 'vec-len')) andalso
            (Len =:= 1)) of
            true -> R_1 = xal_typed_expr(al_car(Args), Vt, Tsigs, Tenv, nil, nil),
            case (R_1 =:= nil orelse R_1 =:= []) of
                true -> nil;
                false -> case (al_truthy(xaln_tag_p(R_1, str)) andalso ((Hd =:= len) orelse (Hd =:= 'string-length'))) of
                    true -> al_cons(int, ("(Int.ofNat (" ++ al_cdr(R_1) ++ ").length)"));
                    false -> case ((Hd =:= 'vec-len') andalso (al_car(R_1) =:= bvec)) of
                        true -> al_cons(int, ("(Int.ofNat (" ++ al_cdr(R_1) ++ ").length)"));
                        false -> case ((((Hd =:= length) orelse (Hd =:= len)) andalso al_truthy(xal_list_kind_p(al_car(R_1)))) orelse
                            ((Hd =:= len) andalso al_truthy(xal_typed_vec_len_kind_p(al_car(R_1))))) of
                            true -> al_cons(int, ("(Int.ofNat (" ++ al_cdr(R_1) ++ ").length)"));
                            false -> case al_truthy(xal_t18_aval_kind_p(al_car(R_1))) of
                                true -> xal_t18_expr_dispatch(Hd, Args, Len, Vt, Tsigs, Tenv, PropCtx, ExpectedK, nil);
                                false -> nil
                            end
                        end
                    end
                end
            end;
            false -> case (Hd =:= 'and') of
                true -> case (Len =:= 0) of
                    true -> al_cons(bool, "true");
                    false -> case (Len =:= 1) of
                        true -> R_2 = xal_typed_expr(al_car(Args), Vt, Tsigs, Tenv, nil, bool),
                        case al_truthy(xal_boolish_p(R_2)) of
                            true -> R_2;
                            false -> nil
                        end;
                        false -> case al_truthy(xal_expr_has_tsigs_call_p(al_cdr(Args), Tsigs)) of
                            true -> xal_typed_and_dep(Args, Vt, Tsigs, Tenv);
                            false -> Ro = xal_typed_bool_operands(Args, Vt, Tsigs, Tenv, nil, nil),
                            case al_null(al_car(Ro)) of
                                true -> nil;
                                false -> al_cons(xal_andor_kind('and', al_at(al_cdr(Ro), 0)), xal_fold_infix("&&", al_cdr(al_at(al_cdr(Ro), 1)), al_car(al_at(al_cdr(Ro), 1))))
                            end
                        end
                    end
                end;
                false -> case (Hd =:= 'or') of
                    true -> case (Len =:= 0) of
                        true -> al_cons(bool, "false");
                        false -> case (Len =:= 1) of
                            true -> R_3 = xal_typed_expr(al_car(Args), Vt, Tsigs, Tenv, nil, bool),
                            case al_truthy(xal_boolish_p(R_3)) of
                                true -> R_3;
                                false -> nil
                            end;
                            false -> case al_truthy(xal_expr_has_tsigs_call_p(al_cdr(Args), Tsigs)) of
                                true -> xal_typed_or_dep(Args, Vt, Tsigs, Tenv);
                                false -> Ro_1 = xal_typed_bool_operands(Args, Vt, Tsigs, Tenv, nil, nil),
                                case al_null(al_car(Ro_1)) of
                                    true -> nil;
                                    false -> al_cons(xal_andor_kind('or', al_at(al_cdr(Ro_1), 0)), xal_fold_infix("||", al_cdr(al_at(al_cdr(Ro_1), 1)), al_car(al_at(al_cdr(Ro_1), 1))))
                                end
                            end
                        end
                    end;
                    false -> case ((Hd =:= 'if') andalso (Len =:= 3)) of
                        true -> CondE = al_nth(0, Args),
                        Ov = xal_opt_if_var(CondE, Vt),
                        case (not (Ov =:= nil orelse Ov =:= [])) of
                            true ->
                                V = al_at(Ov, 0),
                                Ik = al_at(Ov, 1),
                                NullThen = al_at(Ov, 2),
                                Lv = xal_lean_var(V),
                                ENone = case al_truthy(NullThen) of
                                    true -> al_nth(1, Args);
                                    false -> al_nth(2, Args)
                                end,
                                ESome = case al_truthy(NullThen) of
                                    true -> al_nth(2, Args);
                                    false -> al_nth(1, Args)
                                end,
                                VtSome = al_put(Vt, V, Ik),
                                Rn0 = xal_typed_expr(ENone, Vt, Tsigs, Tenv, nil, ExpectedK),
                                ExpS = case (not (ExpectedK =:= nil orelse ExpectedK =:= [])) of
                                    true -> ExpectedK;
                                    false -> case (Rn0 =:= nil orelse Rn0 =:= []) of
                                        true -> nil;
                                        false -> al_car(Rn0)
                                    end
                                end,
                                Rs = xal_typed_expr(ESome, VtSome, Tsigs, Tenv, nil, ExpS),
                                Rn = case ((Rn0 =:= nil orelse Rn0 =:= []) andalso
                                    (not (Rs =:= nil orelse Rs =:= [])) andalso
                                    (ExpectedK =:= nil orelse ExpectedK =:= [])) of
                                    true -> xal_typed_expr(ENone, Vt, Tsigs, Tenv, nil, al_car(Rs));
                                    false -> Rn0
                                end,
                                case ((not (Rn =:= nil orelse Rn =:= [])) andalso
                                    (not (Rs =:= nil orelse Rs =:= [])) andalso
                                    (not al_null(xal_kind_join(al_car(Rn), al_car(Rs))))) of
                                    true -> al_cons(xal_kind_join(al_car(Rn), al_car(Rs)), ("(match " ++ Lv ++ " with | none => " ++ al_cdr(Rn) ++ " | some " ++ Lv ++ " => " ++ al_cdr(Rs) ++ ")"));
                                    false -> nil
                                end;
                            false ->
                                Rc = xal_typed_expr(CondE, Vt, Tsigs, Tenv, true, bool),
                                VtT = xal_vt_add_nz_from_pred(CondE, Vt),
                                VtF = xal_vt_add_nz_from_pred(['not', CondE], Vt),
                                Rt0 = xal_typed_expr(al_nth(1, Args), VtT, Tsigs, Tenv, nil, ExpectedK),
                                ExpB = case (not (ExpectedK =:= nil orelse ExpectedK =:= [])) of
                                    true -> ExpectedK;
                                    false -> case (Rt0 =:= nil orelse Rt0 =:= []) of
                                        true -> nil;
                                        false -> al_car(Rt0)
                                    end
                                end,
                                Rf = xal_typed_expr(al_nth(2, Args), VtF, Tsigs, Tenv, nil, ExpB),
                                Rt = case ((Rt0 =:= nil orelse Rt0 =:= []) andalso
                                    (not (Rf =:= nil orelse Rf =:= [])) andalso
                                    (ExpectedK =:= nil orelse ExpectedK =:= [])) of
                                    true -> xal_typed_expr(al_nth(1, Args), VtT, Tsigs, Tenv, nil, al_car(Rf));
                                    false -> Rt0
                                end,
                                case ((not (Rc =:= nil orelse Rc =:= [])) andalso
                                    (not (Rt =:= nil orelse Rt =:= [])) andalso
                                    (not (Rf =:= nil orelse Rf =:= [])) andalso
                                    al_truthy(xal_boolish_p(Rc)) andalso
                                    (not al_null(xal_kind_join(al_car(Rt), al_car(Rf))))) of
                                    true -> al_cons(xal_kind_join(al_car(Rt), al_car(Rf)), ("(if _h : " ++ al_cdr(Rc) ++ " then " ++ al_cdr(Rt) ++ " else " ++ al_cdr(Rf) ++ ")"));
                                    false -> nil
                                end
                        end;
                        false -> case ((Hd =:= progn) orelse (Hd =:= 'with-arena')) of
                            true -> xal_typed_progn(Args, Vt, Tsigs, Tenv, ExpectedK);
                            false -> case (Hd =:= 'cond') of
                                true -> xal_typed_cond(Args, Vt, Tsigs, Tenv, ExpectedK);
                                false -> case ((Hd =:= 'case') andalso (Len >= 2)) of
                                    true -> xal_typed_case(al_car(Args), al_cdr(Args), Vt, Tsigs, Tenv, ExpectedK);
                                    false -> case ((Hd =:= match) andalso (Len >= 2)) of
                                        true -> xal_typed_match(al_car(Args), al_cdr(Args), Vt, Tsigs, Tenv, ExpectedK);
                                        false -> case (((Hd =:= 'let') orelse (Hd =:= 'par-let') orelse (Hd =:= 'let*')) andalso
                                            (Len >= 2) andalso
                                            al_truthy(xal_proper_list_p(al_car(Args)))) of
                                            true -> SeqP = (Hd =:= 'let*'),
                                            xal_let_ok_nil(
                                                (info(xal_typed_let_binds(al_car(Args), Vt, Tsigs, Tenv, SeqP, nil, nil, Vt)))(),
                                                begin
                                                    Pnames = al_at(info, 0),
                                                    Vstrs = al_at(info, 1),
                                                    Vt2 = al_at(info, 2),
                                                    Rbody = xal_typed_progn(al_cdr(Args), Vt2, Tsigs, Tenv, ExpectedK),
                                                    case (Rbody =:= nil orelse Rbody =:= []) of
                                                        true -> nil;
                                                        false -> case (al_truthy(SeqP) orelse (Pnames =:= nil orelse Pnames =:= []) orelse al_null(al_cdr(Pnames))) of
                                                            true -> al_cons(al_car(Rbody), xal_typed_let_star_emit(Pnames, Vstrs, al_cdr(Rbody)));
                                                            false -> al_cons(al_car(Rbody), xal_emit_par_let_temps(Pnames, Vstrs, al_cdr(Rbody), 0, nil))
                                                        end
                                                    end
                                                end
                                            );
                                            false -> xal_typed_expr_call(Hd, Args, Len, Vt, Tsigs, Tenv, PropCtx, ExpectedK, Vmap, Sop, Smap, Dmap)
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

%% Resolve a constructor, structure operation, declared function signature, or Wave-T18 container/record op.
% local
xal_typed_expr_call(Hd, Args, Len, Vt, Tsigs, Tenv, PropCtx, ExpectedK, Vmap, Sop, Smap, Dmap) ->
    case ((not (Vmap =:= nil orelse Vmap =:= [])) andalso maps:is_key(Hd, Vmap)) of
        true -> xal_typed_expr_adt(Hd, Args, Len, Vt, Tsigs, Tenv, ExpectedK, Vmap, Smap, Dmap);
        false -> case ((not (Sop =:= nil orelse Sop =:= [])) andalso maps:is_key(Hd, Sop)) of
            true -> xal_typed_expr_struct(Hd, Args, Len, Vt, Tsigs, Tenv, ExpectedK, Sop, Smap, Dmap);
            false -> case ((not maps:is_key(Hd, Vt)) andalso (not al_null(xal_t21a_pred_nt(Hd, Smap)))) of
                true -> xal_t21a_typed_pred(xal_t21a_pred_nt(Hd, Smap), Args, Vt, Tsigs, Tenv);
                false -> case maps:is_key(Hd, Tsigs) of
                    true -> Sig = maps:get(Hd, Tsigs, nil),
                    Rk = al_at(Sig, 0),
                    Pks = al_at(Sig, 1),
                    Pvlens = al_at(Sig, 2),
                    case (not al_truthy(xal_call_vlens_ok_p(Args, Pvlens, Vt, Tsigs))) of
                        true -> nil;
                        false ->
                            xal_let_ok_nil(
                                (ra(xal_typed_call_args(Args, Pks, Vt, Tsigs, Tenv, nil)))(),
                                begin
                                    Cname = (xal_lean_ident(Hd) ++ "_typed"),
                                    Astrs = ra,
                                    al_cons(Rk, case (Astrs =:= nil orelse Astrs =:= []) of
                                    true -> Cname;
                                    false -> ("(" ++ Cname ++ " " ++ xal_join(Astrs, " ") ++ ")")
                                end)
                                end
                            )
                    end;
                    false -> xal_t18_expr_dispatch(Hd, Args, Len, Vt, Tsigs, Tenv, PropCtx, ExpectedK, nil)
                end
            end
        end
    end.

%% Core native typed translator lowering scalars, structs, ADTs, typed vectors, and control flow to Lean terms.
xal_typed_expr_core(Expr, Vt, Tsigs, Tenv, PropCtx, ExpectedK) ->
    case is_number(Expr) of
        true -> al_cons(int, xal_lean_int(Expr));
        false -> case (Expr =:= true) of
            true -> al_cons(bool, "true");
            false -> case (Expr =:= nil orelse Expr =:= []) of
                true -> case al_truthy(xal_opt_kind_p(ExpectedK)) of
                    true -> al_cons(ExpectedK, ("(none : " ++ xal_kind_lean_type(ExpectedK) ++ ")"));
                    false -> case ((is_list(ExpectedK) andalso ExpectedK =/= []) andalso (al_car(ExpectedK) =:= rlist)) of
                        true -> al_cons(ExpectedK, "AVal.nil");
                        false -> al_cons(bool, "false")
                    end
                end;
                false -> case is_list(Expr) of
                    true -> al_cons(str, xal_lean_bytes(Expr));
                    false -> case (not al_null(xal_t12_symlit_name(Expr))) of
                        true -> al_cons(xal_t12_symset_kind(Expr), ("(AVal.sym " ++ xal_lean_str(xal_t12_symlit_name(Expr)) ++ ")"));
                        false -> case is_atom(Expr) of
                            true -> K = maps:get(Expr, Vt, nil),
                            case (not (K =:= nil orelse K =:= [])) of
                                true -> al_cons(K, xal_lean_var(Expr));
                                false ->
                                    Vmap = xal_tenv_vmap(Tenv),
                                    case ((not (Vmap =:= nil orelse Vmap =:= [])) andalso
                                        maps:is_key(Expr, Vmap) andalso
                                        al_null(al_at(maps:get(Expr, Vmap, nil), 2))) of
                                        true ->
                                            Vi = maps:get(Expr, Vmap, nil),
                                            Tname = al_at(Vi, 0),
                                            Vname = al_at(Vi, 1),
                                            Tps = al_at(Vi, 4),
                                            Cname = (xal_lean_type_ident(Tname) ++ "." ++ xal_lean_variant_ident(Vname)),
                                            case (Tps =:= nil orelse Tps =:= []) of
                                                true -> al_cons([data, Tname, nil], Cname);
                                                false -> case ((is_list(ExpectedK) andalso ExpectedK =/= []) andalso
                                                    al_truthy(xaln_tag_p(ExpectedK, data)) andalso
                                                    (al_car(al_cdr(ExpectedK)) =:= Tname)) of
                                                    true -> al_cons(ExpectedK, ("(" ++ Cname ++ " : " ++ xal_kind_lean_type(ExpectedK) ++ ")"));
                                                    false -> nil
                                                end
                                            end;
                                        false -> nil
                                    end
                            end;
                            false -> case (not (is_list(Expr) andalso Expr =/= [])) of
                                true -> nil;
                                false -> case (not is_atom(al_car(Expr))) of
                                    true -> nil;
                                    false -> case (not al_truthy(xal_proper_list_p(Expr))) of
                                        true -> nil;
                                        false -> Hd = al_car(Expr),
                                        Args = al_cdr(Expr),
                                        Len = xal_proper_list_len(Args),
                                        Aop = xal_typed_arith_op(Hd),
                                        Fxop = xal_fx_bin_int_fn(Hd),
                                        Cop = xal_typed_cmp_op(Hd),
                                        FxOk = (not al_null(maps:get(19, Vt, nil))),
                                        Vt_1 = case al_truthy(FxOk) of
                                            true -> maps:remove(19, Vt);
                                            false -> Vt
                                        end,
                                        Vmap_1 = xal_tenv_vmap(Tenv),
                                        Sop = xal_tenv_sop(Tenv),
                                        Smap = xal_tenv_smap(Tenv),
                                        Dmap = xal_tenv_dmap(Tenv),
                                        case (not (Aop =:= nil orelse Aop =:= [])) of
                                            true -> case ((Aop =:= "Int.fdiv") orelse (Aop =:= "Int.fmod")) of
                                                true -> case ((not (Len =:= 2)) orelse (not al_truthy(xal_div_divisor_safe_p(al_nth(1, Args), Vt_1, nil)))) of
                                                    true -> nil;
                                                    false ->
                                                        xal_let_ok_nil(
                                                            (ir(xal_int_args_typed(Args, Vt_1, Tsigs, Tenv, nil, nil)))(),
                                                            al_cons(xal_int_arith_kind(al_car(ir)), xal_int_arith_term(Aop, al_car(ir), al_cdr(ir)))
                                                        )
                                                end;
                                                false -> case (Len =:= 0) of
                                                    true -> case (Aop =:= "+") of
                                                        true -> al_cons(int, "0");
                                                        false -> case (Aop =:= "*") of
                                                            true -> al_cons(int, "1");
                                                            false -> nil
                                                        end
                                                    end;
                                                    false -> case (Len =:= 1) of
                                                        true -> R = xal_typed_expr(al_car(Args), Vt_1, Tsigs, Tenv, nil, int),
                                                        case ((R =:= nil orelse R =:= []) orelse
                                                            (not (al_truthy(xaln_tag_p(R, int)) orelse al_truthy(xal_utd_int_p(al_car(R)))))) of
                                                            true -> nil;
                                                            false -> case (Aop =:= "-") of
                                                                true -> al_cons(int, ("(0 - " ++ al_cdr(R) ++ ")"));
                                                                false -> R
                                                            end
                                                        end;
                                                        false -> xal_let_ok_nil(
                                                            (ir(xal_int_args_typed(Args, Vt_1, Tsigs, Tenv, nil, nil)))(),
                                                            al_cons(xal_int_arith_kind(al_car(ir)), xal_int_arith_term(Aop, al_car(ir), al_cdr(ir)))
                                                        )
                                                    end
                                                end
                                            end;
                                            false -> case (not (Fxop =:= nil orelse Fxop =:= [])) of
                                                true -> case ((not al_truthy(FxOk)) andalso (not al_truthy(xal_fix61_expr_list_p(Args, Vt_1)))) of
                                                    true -> nil;
                                                    false ->
                                                        VtFx = al_put(Vt_1, 19, true),
                                                        case ((Hd =:= 'fx-') andalso (Len =:= 1)) of
                                                            true -> R_1 = xal_typed_expr(al_car(Args), VtFx, Tsigs, Tenv, nil, int),
                                                            case ((R_1 =:= nil orelse R_1 =:= []) orelse (not al_truthy(xaln_tag_p(R_1, int)))) of
                                                                true -> nil;
                                                                false -> al_cons(int, ("(aFxSubInt 0 " ++ al_cdr(R_1) ++ ")"))
                                                            end;
                                                            false -> case (((Hd =:= 'fx+') orelse (Hd =:= 'fx*')) andalso (Len =:= 1)) of
                                                                true -> R_2 = xal_typed_expr(al_car(Args), VtFx, Tsigs, Tenv, nil, int),
                                                                case ((R_2 =:= nil orelse R_2 =:= []) orelse (not al_truthy(xaln_tag_p(R_2, int)))) of
                                                                    true -> nil;
                                                                    false -> al_cons(int, ("(aFxWrap " ++ al_cdr(R_2) ++ ")"))
                                                                end;
                                                                false -> case al_truthy(xal_fx_div_op_p(Hd)) of
                                                                    true -> case ((not (Len =:= 2)) orelse (not al_truthy(xal_div_divisor_safe_p(al_nth(1, Args), Vt_1, true)))) of
                                                                        true -> nil;
                                                                        false ->
                                                                            xal_let_ok_nil(
                                                                                (rs(xal_typed_expr_list(Args, VtFx, Tsigs, Tenv, int, nil)))(),
                                                                                al_cons(int, xal_fold_left(Fxop, al_cdr(rs), al_car(rs)))
                                                                            )
                                                                    end;
                                                                    false -> case al_truthy(case al_truthy(xal_int_bin_only_op_p(Hd)) of
                                                                        true -> (Len =:= 2);
                                                                        false -> (Len >= 2)
                                                                    end) of
                                                                        true -> xal_let_ok_nil(
                                                                            (rs(xal_typed_expr_list(Args, VtFx, Tsigs, Tenv, int, nil)))(),
                                                                            al_cons(int, xal_fold_left(Fxop, al_cdr(rs), al_car(rs)))
                                                                        );
                                                                        false -> nil
                                                                    end
                                                                end
                                                            end
                                                        end
                                                end;
                                                false -> case (not (Cop =:= nil orelse Cop =:= [])) of
                                                    true -> case ((not (Len =:= 2)) orelse
                                                        (al_truthy(xal_fx_cmp_op_p(Hd)) andalso (not al_truthy(xal_fix61_expr_list_p(Args, Vt_1))))) of
                                                        true -> nil;
                                                        false ->
                                                            R0 = xal_typed_expr(al_nth(0, Args), Vt_1, Tsigs, Tenv, nil, nil),
                                                            R1 = xal_typed_expr(al_nth(1, Args), Vt_1, Tsigs, Tenv, nil, nil),
                                                            case ((not (R0 =:= nil orelse R0 =:= [])) andalso
                                                                (not (R1 =:= nil orelse R1 =:= [])) andalso
                                                                (al_truthy(xal_int_operand_pair_ok_p(al_car(R0), al_car(R1), xal_fx_cmp_op_p(Hd))) orelse
                                                                    ((al_car(R0) =:= al_car(R1)) andalso al_truthy(xal_t21a_nt_cmp_kind_p(Hd, al_car(R0), Tenv))))) of
                                                                true ->
                                                                    IsFx = xal_fx_cmp_op_p(Hd),
                                                                    S0 = case al_truthy(IsFx) of
                                                                        true -> ("(aFxWrap " ++ al_cdr(R0) ++ ")");
                                                                        false -> xal_t21a_nt_cmp_term(al_car(R0), al_cdr(R0), Tenv)
                                                                    end,
                                                                    S1 = case al_truthy(IsFx) of
                                                                        true -> ("(aFxWrap " ++ al_cdr(R1) ++ ")");
                                                                        false -> xal_t21a_nt_cmp_term(al_car(R1), al_cdr(R1), Tenv)
                                                                    end,
                                                                    Cmp = (S0 ++ " " ++ Cop ++ " " ++ S1),
                                                                    al_cons(bool, case al_truthy(PropCtx) of
    true -> Cmp;
    false -> ("(decide (" ++ Cmp ++ "))")
end);
                                                                false -> nil
                                                            end
                                                    end;
                                                    false -> case ((Hd =:= eq) orelse (Hd =:= equal)) of
                                                        true -> case (not (Len =:= 2)) of
                                                            true -> nil;
                                                            false ->
                                                                R0a = xal_typed_expr(al_nth(0, Args), Vt_1, Tsigs, Tenv, nil, nil),
                                                                R1_1 = case (not (R0a =:= nil orelse R0a =:= [])) of
                                                                    true -> xal_typed_expr(al_nth(1, Args), Vt_1, Tsigs, Tenv, nil, al_car(R0a));
                                                                    false -> xal_typed_expr(al_nth(1, Args), Vt_1, Tsigs, Tenv, nil, nil)
                                                                end,
                                                                R0_1 = case ((R0a =:= nil orelse R0a =:= []) andalso (not (R1_1 =:= nil orelse R1_1 =:= []))) of
                                                                    true -> xal_typed_expr(al_nth(0, Args), Vt_1, Tsigs, Tenv, nil, al_car(R1_1));
                                                                    false -> R0a
                                                                end,
                                                                case ((not (R0_1 =:= nil orelse R0_1 =:= [])) andalso
                                                                    (not (R1_1 =:= nil orelse R1_1 =:= [])) andalso
                                                                    (al_truthy(xal_t12_sym_cmp_ok_p(al_car(R0_1), al_car(R1_1))) orelse
                                                                        ((al_car(R0_1) =:= al_car(R1_1)) andalso
                                                                            al_truthy(xal_comparison_kind_p(Hd, al_car(R0_1), Tenv))))) of
                                                                    true ->
                                                                        Cmp_1 = (xal_t21a_nt_cmp_term(al_car(R0_1), al_cdr(R0_1), Tenv) ++ " = " ++ xal_t21a_nt_cmp_term(al_car(R1_1), al_cdr(R1_1), Tenv)),
                                                                        al_cons(bool, case al_truthy(PropCtx) of
    true -> Cmp_1;
    false -> ("(decide (" ++ Cmp_1 ++ "))")
end);
                                                                    false -> nil
                                                                end
                                                        end;
                                                        false -> case (Hd =:= 'not') of
                                                            true -> case (not (Len =:= 1)) of
                                                                true -> nil;
                                                                false ->
                                                                    R_3 = xal_typed_expr(al_car(Args), Vt_1, Tsigs, Tenv, nil, bool),
                                                                    case al_truthy(xal_boolish_p(R_3)) of
                                                                        true -> al_cons(bool, ("(!" ++ al_cdr(R_3) ++ ")"));
                                                                        false -> nil
                                                                    end
                                                            end;
                                                            false -> xal_typed_expr_i64_vectors(
                                                                Hd,
                                                                Args,
                                                                Len,
                                                                Vt_1,
                                                                Tsigs,
                                                                Tenv,
                                                                PropCtx,
                                                                ExpectedK,
                                                                Vmap_1,
                                                                Sop,
                                                                Smap,
                                                                Dmap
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

