% [Alien pure view (erlang) | 193 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xan_valid_bang_type_p/1, xan_type_is_unique_p/1, xan_collapse_opt_type/1, xan_canon_prim_sym/1, xan_canon_prim_type_list/2, xan_canon_prim_type_expr/1, xan_type_member_p/2, xan_flatten_or_types/3, xan_normalize_or_type/1, xan_or_type_args_p/6, xan_type_list_mentions_future_p/4, xan_fields_mention_future_p/4, xan_variants_mention_future_p/4, xan_type_mentions_future_p/4, xan_type_expr_list_p/7, xan_type_expr_p_in/7, xan_type_args_p/7, xan_type_expr_p/5, xan_type_expr_expanded_p/5, xan_type_kind_list_in/6, xan_flatten_union_kinds/3, xan_make_union_kind/1, xan_or_member_kinds_in/5, xan_type_kind_in/5, xan_type_kind_args_in/7, xan_packed_vec_kind/1, xan_norm_fn_eff_tok/3, xan_norm_fn_eff_bound_list/3, xan_norm_fn_eff_bound/2, xan_type_kind/4, xan_vec_kind_p/1, xan_list_kind_p/1, xan_opt_kind_p/1, xan_pid_kind_p/1, xan_union_kind_p/1, xan_kind_list_has_bool_p/1, xan_int_k_p/1, xan_num_k_p/1, xan_kind_list_has_int_p/1, xan_kind_opt_or_union_has_int_p/1, xan_tuple_kind_p/1, xan_values_kind_p/1, xan_kind_has_any_list_p/1, xan_kind_has_any_p/1, xan_kind_list_compat_p/2, xan_kind_all_compat_p/2, xan_kind_any_compat_p/2, xan_kind_compat_p/2, xan_utd_p/1, xan_strip_utd/1, xan_utd_kind/1, xan_utd_int_p/1, xan_boolish_kind_p/1, xan_bool_or_opt_bool_p/1, xan_unwrap_single_val/1, xan_multi_values_kind_p/1, xan_kind_guard_list_compat_p/3, xan_kind_guard_compat_p/3, xan_collect_type_arities/5, xan_type_node_count_loop/3, xan_type_size_ok_p/1, xan_subst_type_list/3, xan_subst_eff_list/3, xan_subst_eff/2, xan_subst_type/2, xan_norm_type_expr_list/7, xan_norm_type_expr/6, xan_norm_one_alias/5, xan_check_alias_targets/3, xan_norm_all_aliases/4, xan_validate_and_norm_aliases/3, xan_expand_type_list/4, xan_expand_type/3, xan_tylen_indexed_p/2, xan_tylen_free_loop/2, xan_tylen_unmodelled_p/2, xan_tylen_unmodelled_loop/2, xan_tylen_modelled_ok_p/2, xan_tylen_pos_ok_p/3, xan_resolve_type_expr_in/7, xan_resolve_type_expr/6, xan_resolve_param_type_expr/6, xan_resolve_ret_type_expr_in/7, xan_resolve_ret_type_expr/6, xan_resolve_def_ret_type_expr/6, xan_check_unique_syms/3, xan_parse_field_specs/7, xan_parse_data_variants/7, xan_type_struct_refs/4, xan_type_struct_refs_list/4, xan_struct_fields_refs/4, xan_check_struct_cycle_dfs/4, xan_check_struct_cycle_refs/5, xan_check_all_struct_cycles/3, xan_parse_rest_param/11, xan_parse_params/11, xan_norm_let_binds/7, xan_norm_let_list/7, xan_norm_let_cond/7, xan_norm_let_case/7, xan_norm_let_match/7, xan_norm_let_expr/6, xan_parse_clauses/4, xan_cc_ret_mentions_result_loop/1, xan_cc_ret_pred_head_p/1, xan_cc_ret_split_p/4, xan_tylen_fact/2, xan_tylen_param_facts/3, xan_tylen_ret_ens/1, xan_parse_defun/3, xan_struct_make_syms_loop/4, xan_struct_make_syms/1, xan_struct_field_op_syms/3, xan_struct_op_syms/2, xan_data_var_field_op_syms/3, xan_data_var_op_syms/2, xan_data_op_syms/2, xan_claim_op_syms/4, xan_collect_decls/13, xan_pat_collect_vars/5, xan_pat_collect_vars_list/5, xan_map_same_keys_loop/2, xan_pat_var_list/3, xan_pat_var_list_loop/3, xan_pat_check_or_alts/6, xan_pat_irrefutable_p/2, xan_pat_adt_type/2, xan_pat_top_ctor_covered/2, xan_all_irref_pats_p/2, xan_dist_pat_or/2, xan_dist_pat_or_alts/3, xan_dist_pat_args/2, xan_cart_cons_pats/4, xan_cons_each_tail/4, xan_wrap_ctor_arg_lists/3, xan_push_or_items/4, xan_expand_or_items/4, xan_expand_or_alts/3, xan_expand_match_clauses/2, xan_all_variants_cov_p/2, xan_items_has_adt_p/2, xan_pat_bool_lit/1, xan_unguarded_pats/2, xan_pat_list_exhaustive_p/4, xan_any_irref_in_pats_p/3, xan_first_adt_in_pats/2, xan_collect_ctor_subpats/4, xan_spec_rows_ctor/5, xan_filter_irref_col0/3, xan_all_variants_rows_cov_p/5, xan_subpat_rows_exhaustive_p/4, xan_map_car/2, xan_any_all_irref_row_p/2, xan_all_variants_nested_cov_p/5, xan_check_match_exhaust/14, xan_check_match_exhaust_loop/15, xan_audit_typed_specs/4, xan_audit_rest_spec/4, xan_audit_eff_let_binds/5, xan_audit_eff_match/4, xan_audit_eff_case/4, xan_audit_eff_cond/4, xan_audit_eff_expr_list/4, xan_audit_eff_expr/4, xan_audit_let_binds/11, xan_audit_expr_list/9, xan_audit_cond_clauses/9, xan_audit_case_clauses/9, xan_audit_match_clauses/9, xan_audit_expr/9, xan_collect_calls_expr/4, xan_bind_let_names/2, xan_collect_calls_binds/5, xan_collect_calls_list/4, xan_collect_calls_cond/4, xan_collect_calls_case/4, xan_collect_calls_match/4, xan_dedup_syms/3, xan_build_cg/3, xan_cg_trim_roots/2, xan_cg_close/3, xan_cg_nonterminal_edge_p/2, xan_cg_scan/6, xan_cg_scan_root/4, xan_cg_scan_typed/3]).

%% Reject invalid uniqueness prefixes like !i64 (only vec/map/typed-vecs allowed)
xan_valid_bang_type_p(Sym) ->
    S = string:lowercase(al_str(Sym)),
    case ((al_len(S) > 0) andalso (al_at(S, 0) =:= 33)) of
        true -> case (al_len(S) > 1) of true -> xan_bang_base_p(al_sub(S, 1, al_len(S))); false -> nil end;
        false -> true
    end.

%% Return true if a resolved type expression carries a top-level '!' uniqueness sigil.
xan_type_is_unique_p(Ty) ->
    case case is_atom(Ty) of true -> xan_sym_bang_p(Ty); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(Ty) andalso Ty =/= []) of
                true ->
                    case is_atom(al_car(Ty)) of true -> xan_sym_bang_p(al_car(Ty)); false -> nil end;
                false -> nil
            end
    end.

%% Construct (? inner) while collapsing nested (? (? T)) into (? T).
xan_collapse_opt_type(Inner) ->
    case ((is_list(Inner) andalso Inner =/= []) andalso
        al_truthy(xan_proper_list_p(Inner)) andalso
        (xan_proper_list_len(Inner) =:= 2) andalso
        is_atom(al_car(Inner)) andalso
        (string:lowercase(al_str(al_car(Inner))) =:= "?")) of
        true -> Inner;
        false -> ['?', Inner]
    end.

%% Canonicalize built-in primitive type synonym symbols (fixnum -> i64, integer -> int, number -> num, string -> str,
%% etc.) for structural deduplication. Wave-T11 keeps `int` apart from `i64`: `int` is the exact unbounded integer.
xan_canon_prim_sym(S) ->
    Low = string:lowercase(al_str(S)),
    case (Low =:= "fixnum") of
        true -> i64;
        false -> case (Low =:= "integer") of
            true -> int;
            false -> case (Low =:= "number") of
                true -> num;
                false -> case (Low =:= "float") of
                    true -> f64;
                    false -> case (Low =:= "boolean") of
                        true -> bool;
                        false -> case (Low =:= "string") of
                            true -> str;
                            false -> case (Low =:= "symbol") of
                                true -> sym;
                                false -> case (Low =:= "vector") of
                                    true -> vec;
                                    false -> case (Low =:= "function") of
                                        true -> fn;
                                        false -> case (Low =:= "val") of
                                            true -> any;
                                            false -> S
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

%% Recursively canonicalize primitive type synonyms across a list of type expressions.
xan_canon_prim_type_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xan_canon_prim_type_list(al_cdr(Xs), al_cons(xan_canon_prim_type_expr(al_car(Xs)), Acc))
    end.

%% Recursively canonicalize built-in primitive type synonyms inside a type expression for union member deduplication.
xan_canon_prim_type_expr(Ty) ->
    case ((Ty =:= nil orelse Ty =:= []) orelse (Ty =:= true)) of
        true -> Ty;
        false -> case is_atom(Ty) of
            true -> xan_canon_prim_sym(Ty);
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                al_truthy(xan_proper_list_p(Ty)) andalso
                is_atom(al_car(Ty))) of
                true -> Hd = al_car(Ty),
                Hs = string:lowercase(al_str(Hd)),
                N = xan_proper_list_len(Ty),
                case (Hd =:= quote) of
                    true -> Ty;
                    false -> case ((Hd =:= '__xan_nom') orelse (Hs =:= "struct")) of
                        true -> Ty;
                        false -> case ((Hs =:= "fn") andalso
                            ((N =:= 3) orelse (N =:= 4)) andalso
                            al_truthy(xan_proper_list_p(al_car(al_cdr(Ty))))) of
                            true -> Ps = xan_canon_prim_type_list(al_car(al_cdr(Ty)), nil),
                            Rt = xan_canon_prim_type_expr(al_nth(2, Ty)),
                            case (N =:= 4) of
                                true -> [fn, Ps, Rt, al_nth(3, Ty)];
                                false -> [fn, Ps, Rt]
                            end;
                            false -> al_cons(xan_canon_prim_sym(Hd), xan_canon_prim_type_list(al_cdr(Ty), nil))
                        end
                    end
                end;
                false -> Ty
            end
        end
    end.

%% Return true if a type expression equals an element already present in a list.
xan_type_member_p(Ty, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (Ty =:= al_car(Xs)) of
            true -> true;
            false -> xan_type_member_p(Ty, al_cdr(Xs))
        end
    end.

%% Flatten nested (or ...), extract nil and (? T) nullability, reject !unique members, and deduplicate union members.
xan_flatten_or_types(Xs, HasNil, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [true | al_cons(HasNil, lists:reverse(Acc))];
        false ->
            M = al_car(Xs),
            case (M =:= nil orelse M =:= []) of
                true -> xan_flatten_or_types(al_cdr(Xs), true, Acc);
                false -> case al_truthy(xan_type_is_unique_p(M)) of
                    true -> al_cons(nil, ("Unique '!' type is not allowed inside (or ...) union: " ++ al_str(M)));
                    false -> case ((is_list(M) andalso M =/= []) andalso
                        al_truthy(xan_proper_list_p(M)) andalso
                        is_atom(al_car(M)) andalso
                        (string:lowercase(al_str(al_car(M))) =:= "or")) of
                        true -> xan_flatten_or_types((al_cdr(M) ++ al_cdr(Xs)), HasNil, Acc);
                        false -> case ((is_list(M) andalso M =/= []) andalso
                            al_truthy(xan_proper_list_p(M)) andalso
                            (xan_proper_list_len(M) =:= 2) andalso
                            is_atom(al_car(M)) andalso
                            (string:lowercase(al_str(al_car(M))) =:= "?")) of
                            true -> xan_flatten_or_types(al_cons(al_car(al_cdr(M)), al_cdr(Xs)), true, Acc);
                            false -> Cm = xan_canon_prim_type_expr(M),
                            case al_truthy(xan_type_member_p(Cm, Acc)) of
                                true -> xan_flatten_or_types(al_cdr(Xs), HasNil, Acc);
                                false -> xan_flatten_or_types(al_cdr(Xs), HasNil, al_cons(Cm, Acc))
                            end
                        end
                    end
                end
            end
    end.

%% Normalize a union's member type list: flatten nested (or ...), dedupe members, collapse (or T nil) -> (? T) and (or T T) -> T.
xan_normalize_or_type(Args) ->
    xan_let_ok(
        (fr(xan_flatten_or_types(Args, nil, nil)))(),
        begin
            HasNil = al_car(fr),
            Ms = al_cdr(fr),
            case (Ms =:= nil orelse Ms =:= []) of
                true -> al_cons(nil, "Union type (or ...) must contain at least one non-nil type");
                false -> case al_null(al_cdr(Ms)) of
                    true -> case al_truthy(HasNil) of
                        true -> al_cons(true, xan_collapse_opt_type(al_car(Ms)));
                        false -> al_cons(true, al_car(Ms))
                    end;
                    false -> U = al_cons('or', Ms),
                    case al_truthy(HasNil) of
                        true -> al_cons(true, xan_collapse_opt_type(U));
                        false -> al_cons(true, U)
                    end
                end
            end
        end
    ).

%% Validate (or ...) syntactic arguments: each is either nil or a non-unique type expression, with at least one non-nil member.
xan_or_type_args_p(Xs, Tmap, Tparams, EpSet, AllowNom, SeenNonnull) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> SeenNonnull;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> A = al_car(Xs),
            case (A =:= nil orelse A =:= []) of
                true -> xan_or_type_args_p(al_cdr(Xs), Tmap, Tparams, EpSet, AllowNom, SeenNonnull);
                false -> case al_truthy(xan_type_expr_p_in(A, Tmap, Tparams, EpSet, true, AllowNom, nil)) of
                    true -> xan_or_type_args_p(al_cdr(Xs), Tmap, Tparams, EpSet, AllowNom, true);
                    false -> nil
                end
            end;
            false -> nil
        end
    end.

%% Return true if any element in a list of type expressions mentions future or (future T) directly or via struct/data fields.
xan_type_list_mentions_future_p(Xs, Smap, Dmap, Visited) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(xan_type_mentions_future_p(al_car(Xs), Smap, Dmap, Visited)) of
            true -> true;
            false -> xan_type_list_mentions_future_p(al_cdr(Xs), Smap, Dmap, Visited)
        end
    end.

%% Return true if any (field-name . field-type) spec mentions future or (future T) directly or transitively.
xan_fields_mention_future_p(Fspecs, Smap, Dmap, Visited) ->
    case (Fspecs =:= nil orelse Fspecs =:= []) of
        true -> nil;
        false -> case al_truthy(xan_type_mentions_future_p(al_cdr(al_car(Fspecs)), Smap, Dmap, Visited)) of
            true -> true;
            false -> xan_fields_mention_future_p(al_cdr(Fspecs), Smap, Dmap, Visited)
        end
    end.

%% Return true if any ADT variant field spec mentions future or (future T) directly or transitively.
xan_variants_mention_future_p(Vs, Smap, Dmap, Visited) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> nil;
        false -> case al_truthy(xan_fields_mention_future_p(al_cdr(al_car(Vs)), Smap, Dmap, Visited)) of
            true -> true;
            false -> xan_variants_mention_future_p(al_cdr(Vs), Smap, Dmap, Visited)
        end
    end.

%% Return true if a resolved type expression mentions future or (future T) directly or through referenced struct/data fields.
xan_type_mentions_future_p(Ty, Smap, Dmap, Visited) ->
    case is_atom(Ty) of
        true -> case (string:lowercase(al_str(Ty)) =:= "future") of
            true -> true;
            false -> case ((not (Smap =:= nil orelse Smap =:= [])) andalso
                maps:is_key(Ty, Smap) andalso
                (not maps:is_key(Ty, Visited))) of
                true -> xan_fields_mention_future_p(
                    al_at(maps:get(Ty, Smap, nil), 1),
                    Smap,
                    Dmap,
                    al_put(Visited, Ty, true)
                );
                false -> case ((not (Dmap =:= nil orelse Dmap =:= [])) andalso
                    maps:is_key(Ty, Dmap) andalso
                    (not maps:is_key(Ty, Visited))) of
                    true -> xan_variants_mention_future_p(
                        al_at(maps:get(Ty, Dmap, nil), 1),
                        Smap,
                        Dmap,
                        al_put(Visited, Ty, true)
                    );
                    false -> nil
                end
            end
        end;
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
            al_truthy(xan_proper_list_p(Ty)) andalso
            is_atom(al_car(Ty))) of
            true -> Hd = al_car(Ty),
            S = string:lowercase(al_str(Hd)),
            case (S =:= "future") of
                true -> true;
                false -> case ((Hd =:= '__xan_ref') andalso (xan_proper_list_len(Ty) >= 4)) of
                    true -> xan_type_mentions_future_p(al_car(al_cdr(Ty)), Smap, Dmap, Visited);
                    false -> case (((Hd =:= '__xan_nom') orelse (S =:= "struct")) andalso
                        (xan_proper_list_len(Ty) =:= 2) andalso
                        is_atom(al_car(al_cdr(Ty)))) of
                        true -> xan_type_mentions_future_p(al_car(al_cdr(Ty)), Smap, Dmap, Visited);
                        false -> case ((S =:= "fn") andalso
                            ((xan_proper_list_len(Ty) =:= 3) orelse (xan_proper_list_len(Ty) =:= 4)) andalso
                            al_truthy(xan_proper_list_p(al_car(al_cdr(Ty))))) of
                            true -> case xan_type_list_mentions_future_p(al_car(al_cdr(Ty)), Smap, Dmap, Visited) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xan_type_mentions_future_p(al_nth(2, Ty), Smap, Dmap, Visited)
                            end;
                            false -> case ((not (Smap =:= nil orelse Smap =:= [])) andalso maps:is_key(Hd, Smap)) of
                                true -> case xan_type_list_mentions_future_p(al_cdr(Ty), Smap, Dmap, Visited) of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        case (not maps:is_key(Hd, Visited)) of
                                            true ->
                                                xan_fields_mention_future_p(
                                                    al_at(maps:get(Hd, Smap, nil), 1),
                                                    Smap,
                                                    Dmap,
                                                    al_put(Visited, Hd, true)
                                                );
                                            false -> nil
                                        end
                                end;
                                false -> case ((not (Dmap =:= nil orelse Dmap =:= [])) andalso maps:is_key(Hd, Dmap)) of
                                    true -> case xan_type_list_mentions_future_p(al_cdr(Ty), Smap, Dmap, Visited) of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            case (not maps:is_key(Hd, Visited)) of
                                                true ->
                                                    xan_variants_mention_future_p(
                                                        al_at(maps:get(Hd, Dmap, nil), 1),
                                                        Smap,
                                                        Dmap,
                                                        al_put(Visited, Hd, true)
                                                    );
                                                false -> nil
                                            end
                                    end;
                                    false -> xan_type_list_mentions_future_p(al_cdr(Ty), Smap, Dmap, Visited)
                                end
                            end
                        end
                    end
                end
            end;
            false -> nil
        end
    end.

%% Validate that every type argument in a parameterized type list is a well-formed type expression.
xan_type_expr_list_p(Xs, Tmap, Tparams, EpSet, Intarg, AllowNom, AllowVal) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> case al_truthy(xan_type_expr_p_in(al_car(Xs), Tmap, Tparams, EpSet, Intarg, AllowNom, AllowVal)) of
                true ->
                    xan_type_expr_list_p(al_cdr(Xs), Tmap, Tparams, EpSet, Intarg, AllowNom, AllowVal);
                false -> nil
            end;
            false -> nil
        end
    end.

%% Check syntactic well-formedness and arity of a type expression, enforcing top-level-only '!', effect scope, and return-only (values ...).
xan_type_expr_p_in(Expr, Tmap, Tparams, EpSet, Intarg, AllowNom, AllowVal) ->
    case is_atom(Expr) of
        true -> case ((Expr =:= nil orelse Expr =:= []) orelse (Expr =:= true)) of
            true -> nil;
            false -> case al_truthy(xan_sym_bang_p(Expr)) of
                true -> case (Intarg =:= nil orelse Intarg =:= []) of
                    true ->
                        xan_valid_bang_type_p(Expr);
                    false -> nil
                end;
                false -> case ((not (Tparams =:= nil orelse Tparams =:= [])) andalso maps:is_key(Expr, Tparams)) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case xan_known_prim_type_p(Expr) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                ((not (Tmap =:= nil orelse Tmap =:= [])) andalso
                                    maps:is_key(Expr, Tmap) andalso
                                    (xan_tmap_arity(Tmap, Expr) =:= 0))
                        end
                end
            end
        end;
        false -> case ((is_list(Expr) andalso Expr =/= []) andalso
            al_truthy(xan_proper_list_p(Expr)) andalso
            is_atom(al_car(Expr)) andalso
            (not al_null(al_car(Expr))) andalso
            (not (al_car(Expr) =:= true))) of
            true -> Hd = al_car(Expr),
            Args = al_cdr(Expr),
            S = string:lowercase(al_str(Hd)),
            Bs = xan_unbang_type_str(Hd),
            N = xan_proper_list_len(Args),
            case ((Hd =:= quote) andalso (N =:= 1)) of
                true -> case (Intarg =:= nil orelse Intarg =:= []) of true -> xan_t12_symlit_p(Expr); false -> nil end;
                false -> case (Hd =:= '__xan_ref') of
                    true -> case al_truthy(AllowNom) of
                        true ->
                            case (N >= 3) of
                                true ->
                                    xan_type_expr_p_in(al_car(Args), Tmap, Tparams, EpSet, Intarg, AllowNom, nil);
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case (al_truthy(AllowNom) andalso (Hd =:= '__xan_nom')) of
                        true -> case (N =:= 1) of
                            true ->
                                case al_truthy(xan_name_sym_p(al_car(Args))) of
                                    true ->
                                        ((not (Tmap =:= nil orelse Tmap =:= [])) andalso
                                            maps:is_key(al_car(Args), Tmap) andalso
                                            (xan_tmap_arity(Tmap, al_car(Args)) =:= 0));
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> case al_truthy(xan_sym_bang_p(Hd)) of
                            true -> case (not (Intarg =:= nil orelse Intarg =:= [])) of
                                true -> nil;
                                false -> case (S =:= "!vec") of
                                    true -> case ((N =:= 1) orelse
                                        ((N =:= 2) andalso al_truthy(xan_t12_tylen_slot_p(al_car(al_cdr(Args)), Tparams)))) of
                                        true ->
                                            xan_type_expr_p_in(al_car(Args), Tmap, Tparams, EpSet, true, AllowNom, nil);
                                        false -> nil
                                    end;
                                    false -> case (S =:= "!map") of
                                        true -> case (N =:= 2) of
                                            true ->
                                                xan_type_expr_list_p(Args, Tmap, Tparams, EpSet, true, AllowNom, nil);
                                            false -> nil
                                        end;
                                        false -> case al_truthy(xan_packed_vec_base_p(Bs)) of
                                            true -> case (N =:= 1) of true -> xan_t12_tylen_slot_p(al_car(Args), Tparams); false -> nil end;
                                            false -> nil
                                        end
                                    end
                                end
                            end;
                            false -> case al_truthy(xan_packed_vec_base_p(S)) of
                                true -> case (N =:= 1) of true -> xan_t12_tylen_slot_p(al_car(Args), Tparams); false -> nil end;
                                false -> case (S =:= "vec") of
                                    true -> case ((N =:= 1) orelse
                                        ((N =:= 2) andalso al_truthy(xan_t12_tylen_slot_p(al_car(al_cdr(Args)), Tparams)))) of
                                        true ->
                                            xan_type_expr_p_in(al_car(Args), Tmap, Tparams, EpSet, true, AllowNom, nil);
                                        false -> nil
                                    end;
                                    false -> case ((S =:= "list") orelse
                                        (S =:= "pvec") orelse
                                        (S =:= "?") orelse
                                        (S =:= "future") orelse
                                        (S =:= "pid")) of
                                        true -> case (N =:= 1) of
                                            true ->
                                                xan_type_expr_p_in(al_car(Args), Tmap, Tparams, EpSet, true, AllowNom, nil);
                                            false -> nil
                                        end;
                                        false -> case (S =:= "or") of
                                            true -> case (N >= 2) of
                                                true ->
                                                    case al_truthy(xan_t12_or_symlits_ok_p(Args, (Intarg =:= nil orelse Intarg =:= []))) of
                                                        true ->
                                                            xan_or_type_args_p(
                                                                xan_t12_drop_quoted(Args, nil),
                                                                Tmap,
                                                                Tparams,
                                                                EpSet,
                                                                AllowNom,
                                                                xan_t12_any_quoted_p(Args)
                                                            );
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                            false -> case ((S =:= "map") orelse (S =:= "pair")) of
                                                true -> case (N =:= 2) of
                                                    true ->
                                                        xan_type_expr_list_p(Args, Tmap, Tparams, EpSet, true, AllowNom, nil);
                                                    false -> nil
                                                end;
                                                false -> case (S =:= "tuple") of
                                                    true -> case (N >= 1) of
                                                        true ->
                                                            xan_type_expr_list_p(Args, Tmap, Tparams, EpSet, true, AllowNom, nil);
                                                        false -> nil
                                                    end;
                                                    false -> case (S =:= "values") of
                                                        true -> case al_truthy(AllowVal) of
                                                            true ->
                                                                case (N >= 1) of
                                                                    true ->
                                                                        xan_type_expr_list_p(Args, Tmap, Tparams, EpSet, true, AllowNom, nil);
                                                                    false -> nil
                                                                end;
                                                            false -> nil
                                                        end;
                                                        false -> case (S =:= "struct") of
                                                            true -> case (N =:= 1) of
                                                                true ->
                                                                    case al_truthy(xan_name_sym_p(al_car(Args))) of
                                                                        true ->
                                                                            ((not al_truthy(xan_sym_bang_p(al_car(Args)))) andalso
                                                                                (not (Tmap =:= nil orelse Tmap =:= [])) andalso
                                                                                maps:is_key(al_car(Args), Tmap) andalso
                                                                                (xan_tmap_arity(Tmap, al_car(Args)) =:= 0));
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                            false -> case (S =:= "fn") of
                                                                true -> case ((N =:= 2) orelse (N =:= 3)) of
                                                                    true ->
                                                                        case al_truthy(xan_proper_list_p(al_car(Args))) of
                                                                            true ->
                                                                                case al_truthy(xan_type_expr_list_p(al_car(Args), Tmap, Tparams, EpSet, true, AllowNom, nil)) of
                                                                                    true ->
                                                                                        case al_truthy(xan_type_expr_p_in(al_car(al_cdr(Args)), Tmap, Tparams, EpSet, true, AllowNom, true)) of
                                                                                            true ->
                                                                                                case (N =:= 2) of
                                                                                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                                                                    _ ->
                                                                                                        xan_valid_fn_eff_p(al_nth(2, Args), EpSet)
                                                                                                end;
                                                                                            false -> nil
                                                                                        end;
                                                                                    false -> nil
                                                                                end;
                                                                            false -> nil
                                                                        end;
                                                                    false -> nil
                                                                end;
                                                                false -> case ((not (Tmap =:= nil orelse Tmap =:= [])) andalso
                                                                    maps:is_key(Hd, Tmap) andalso
                                                                    (xan_tmap_arity(Tmap, Hd) > 0)) of
                                                                    true -> case (N =:= xan_tmap_arity(Tmap, Hd)) of
                                                                        true ->
                                                                            xan_type_args_p(
                                                                                Args,
                                                                                xan_tmap_epflags(Tmap, Hd),
                                                                                Tmap,
                                                                                Tparams,
                                                                                EpSet,
                                                                                AllowNom,
                                                                                case (Intarg =:= nil orelse Intarg =:= []) of
                                                                                    true ->
                                                                                        xan_tmap_data_p(Tmap, Hd);
                                                                                    false -> nil
                                                                                end
                                                                            );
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
                                end
                            end
                        end
                    end
                end
            end;
            false -> nil
        end
    end.

%% Validate the arguments of a declared parameterized type, checking effect binder positions as effects
%% (an in-scope !e, a concrete capability, a capability list, or nil for pure), admitting closed singleton symbol
%% unions directly as top-level `data` type arguments when `allow-data-arg` is true, and all others as nested types.
xan_type_args_p(Args, Flags, Tmap, Tparams, EpSet, AllowNom, AllowDataArg) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false -> case (not (is_list(Args) andalso Args =/= [])) of
            true -> nil;
            false -> case ((is_list(Flags) andalso Flags =/= []) andalso al_truthy(al_car(Flags))) of
                true -> case al_truthy(xan_valid_fn_eff_p(al_car(Args), EpSet)) of
                    true ->
                        xan_type_args_p(al_cdr(Args), al_cdr(Flags), Tmap, Tparams, EpSet, AllowNom, AllowDataArg);
                    false -> nil
                end;
                false -> case ((al_truthy(AllowDataArg) andalso al_truthy(xan_t12_closed_symset_type_p(al_car(Args)))) orelse
                    al_truthy(xan_type_expr_p_in(al_car(Args), Tmap, Tparams, EpSet, true, AllowNom, nil))) of
                    true ->
                        xan_type_args_p(
                            al_cdr(Args),
                            case (is_list(Flags) andalso Flags =/= []) of
                                true -> al_cdr(Flags);
                                false -> nil
                            end,
                            Tmap,
                            Tparams,
                            EpSet,
                            AllowNom,
                            AllowDataArg
                        );
                    false -> nil
                end
            end
        end
    end.

%% Check whether a raw top-level syntactic type expression is well-formed (forbidding internal __xan_nom wrappers).
xan_type_expr_p(Expr, Tmap, Tparams, EpSet, AllowVal) ->
    xan_type_expr_p_in(Expr, Tmap, Tparams, EpSet, nil, nil, AllowVal).

%% Check whether an alias-expanded type expression is well-formed, permitting internal __xan_nom nominal wrappers.
xan_type_expr_expanded_p(Expr, Tmap, Tparams, EpSet, AllowVal) ->
    xan_type_expr_p_in(Expr, Tmap, Tparams, EpSet, nil, true, AllowVal).

%% Canonicalize type expression into internal kind representation:
%% 'int | 'float | 'bool | 'null | 'str | 'sym | 'slice | 'pid | (cons 'pid msg-k) | 'i64vec | 'i32vec | 'u8vec | 'f32vec | 'f64vec
%% | 'vec | (cons 'vec ek) | 'pvec | (cons 'pvec ek) | 'map | (cons 'map (cons kk vk))
%% | 'pair | (cons 'pair (cons ak bk)) | 'fn | (cons 'fn (cons aks rk))
%% | (cons 'fn-eff (cons eff-list (cons aks rk))) | (cons 'opt inner) | (cons 'union member-ks)
%% | (cons 'tuple elem-ks) | (cons 'values slot-ks)
%% | 'list | (cons 'list elem-k) | (cons 'struct (cons sname args))
%% | (cons 'data (cons dname args)) | (cons 'tparam sym) | 'any
%% Canonicalize a list of type argument expressions into internal semantic kinds with intarg context.
xan_type_kind_list_in(Xs, Smap, Dmap, TpBind, Intarg, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            K = xan_type_kind_in(al_car(Xs), Smap, Dmap, TpBind, Intarg),
            case (K =:= nil orelse K =:= []) of
                true -> [nil];
                false -> xan_type_kind_list_in(al_cdr(Xs), Smap, Dmap, TpBind, Intarg, al_cons(K, Acc))
            end
    end.

%% Flatten and deduplicate union member kinds, pulling nullability into has-nil so (? T) and (or T nil) share one canonical form.
xan_flatten_union_kinds(Ks, HasNil, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(HasNil, lists:reverse(Acc));
        false ->
            K = al_car(Ks),
            case (K =:= null) of
                true -> xan_flatten_union_kinds(al_cdr(Ks), true, Acc);
                false -> case ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= opt)) of
                    true -> xan_flatten_union_kinds(al_cons(al_cdr(K), al_cdr(Ks)), true, Acc);
                    false -> case ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= union)) of
                        true -> xan_flatten_union_kinds((al_cdr(K) ++ al_cdr(Ks)), HasNil, Acc);
                        false -> case al_truthy(xan_type_member_p(K, Acc)) of
                            true -> xan_flatten_union_kinds(al_cdr(Ks), HasNil, Acc);
                            false -> xan_flatten_union_kinds(al_cdr(Ks), HasNil, al_cons(K, Acc))
                        end
                    end
                end
            end
    end.

%% Build a canonical union, optional, or collapsed singleton semantic kind from a non-empty list of member kinds.
xan_make_union_kind(Ks) ->
    Fr = xan_flatten_union_kinds(Ks, nil, nil),
    HasNil = al_car(Fr),
    Ms = xan_t12_merge_symsets(al_cdr(Fr)),
    case (Ms =:= nil orelse Ms =:= []) of
        true -> case al_truthy(HasNil) of
            true -> null;
            false -> nil
        end;
        false -> case al_null(al_cdr(Ms)) of
            true -> case al_truthy(HasNil) of
                true -> al_cons(opt, al_car(Ms));
                false -> al_car(Ms)
            end;
            false -> U = al_cons(union, Ms),
            case al_truthy(HasNil) of
                true -> al_cons(opt, U);
                false -> U
            end
        end
    end.

%% Canonicalize raw (or ...) member expressions (permitting nil members) into internal kinds for union formation.
xan_or_member_kinds_in(Xs, Smap, Dmap, TpBind, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            X = al_car(Xs),
            case (X =:= nil orelse X =:= []) of
                true -> xan_or_member_kinds_in(al_cdr(Xs), Smap, Dmap, TpBind, al_cons(null, Acc));
                false -> case al_truthy(xan_t12_symlit_p(X)) of
                    true -> xan_or_member_kinds_in(
                        al_cdr(Xs),
                        Smap,
                        Dmap,
                        TpBind,
                        al_cons([symset | [xan_t12_symlit_name(X)]], Acc)
                    );
                    false -> K = xan_type_kind_in(X, Smap, Dmap, TpBind, true),
                    case (K =:= nil orelse K =:= []) of
                        true -> [nil];
                        false -> xan_or_member_kinds_in(al_cdr(Xs), Smap, Dmap, TpBind, al_cons(K, Acc))
                    end
                end
            end
    end.

%% Canonicalize a bare type NAME: a bound type parameter, a '!'-unique container, a builtin scalar or container,
%% or a 0-arity declared struct or data type. A user declaration of `num`/`number` shadows the numeric builtin.
% local
xan_type_kind_name(Expr, Smap, Dmap) ->
    S = string:lowercase(al_str(Expr)),
    case (((S =:= "num") orelse (S =:= "number")) andalso
        (not (Smap =:= nil orelse Smap =:= [])) andalso
        maps:is_key(Expr, Smap) andalso
        (xan_proper_list_len(al_at(maps:get(Expr, Smap, nil), 0)) =:= 0)) of
        true -> [struct | [Expr]];
        false -> case (((S =:= "num") orelse (S =:= "number")) andalso
            (not (Dmap =:= nil orelse Dmap =:= [])) andalso
            maps:is_key(Expr, Dmap) andalso
            (xan_proper_list_len(al_at(maps:get(Expr, Dmap, nil), 0)) =:= 0)) of
            true -> [data | [Expr]];
            false -> case ((S =:= "i64") orelse (S =:= "fixnum")) of
                true -> int;
                false -> case ((S =:= "int") orelse (S =:= "integer")) of
                    true -> exint;
                    false -> case ((S =:= "num") orelse (S =:= "number")) of
                        true -> num;
                        false -> case ((S =:= "f64") orelse (S =:= "float")) of
                            true -> float;
                            false -> case ((S =:= "bool") orelse (S =:= "boolean")) of
                                true -> bool;
                                false -> case ((S =:= "str") orelse (S =:= "string")) of
                                    true -> str;
                                    false -> case ((S =:= "sym") orelse (S =:= "symbol")) of
                                        true -> sym;
                                        false -> case (S =:= "slice") of
                                            true -> slice;
                                            false -> case (S =:= "strbuf") of
                                                true -> strbuf;
                                                false -> case (S =:= "ext-bytes") of
                                                    true -> 'ext-bytes';
                                                    false -> case (S =:= "mut-bytes") of
                                                        true -> 'mut-bytes';
                                                        false -> case (S =:= "pid") of
                                                            true -> pid;
                                                            false -> case (S =:= "i64-vec") of
                                                                true -> i64vec;
                                                                false -> case (S =:= "i32-vec") of
                                                                    true -> i32vec;
                                                                    false -> case (S =:= "u8-vec") of
                                                                        true -> u8vec;
                                                                        false -> case (S =:= "f32-vec") of
                                                                            true -> f32vec;
                                                                            false -> case (S =:= "f64-vec") of
                                                                                true -> f64vec;
                                                                                false -> case ((S =:= "vec") orelse (S =:= "vector")) of
                                                                                    true -> vec;
                                                                                    false -> case (S =:= "pvec") of
                                                                                        true -> pvec;
                                                                                        false -> case (S =:= "map") of
                                                                                            true -> map;
                                                                                            false -> case (S =:= "list") of
                                                                                                true -> list;
                                                                                                false -> case (S =:= "pair") of
                                                                                                    true -> pair;
                                                                                                    false -> case ((S =:= "fn") orelse (S =:= "function")) of
                                                                                                        true -> fn;
                                                                                                        false -> case ((S =:= "any") orelse (S =:= "val")) of
                                                                                                            true -> any;
                                                                                                            false -> case (S =:= "future") of
                                                                                                                true -> nil;
                                                                                                                false -> case ((not (Smap =:= nil orelse Smap =:= [])) andalso
                                                                                                                    maps:is_key(Expr, Smap) andalso
                                                                                                                    (xan_proper_list_len(al_at(maps:get(Expr, Smap, nil), 0)) =:= 0)) of
                                                                                                                    true -> [struct | [Expr]];
                                                                                                                    false -> case ((not (Dmap =:= nil orelse Dmap =:= [])) andalso
                                                                                                                        maps:is_key(Expr, Dmap) andalso
                                                                                                                        (xan_proper_list_len(al_at(maps:get(Expr, Dmap, nil), 0)) =:= 0)) of
                                                                                                                        true -> [data | [Expr]];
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

%% Canonicalize a symbolic type expression, resolving a bound type parameter and the top-level-only '!' sigil
%% before falling back to the ordinary type-name table. A refined or closed-symbol-union type parameter strips to
%% its runtime base at top-level field position and fails closed inside unchecked nested containers (`intarg` true).
% local
xan_type_kind_sym(Expr, Smap, Dmap, TpBind, Intarg) ->
    case ((not (TpBind =:= nil orelse TpBind =:= [])) andalso maps:is_key(Expr, TpBind)) of
        true -> K = maps:get(Expr, TpBind, nil),
        case al_truthy(xan_t12_ref_k_p(K)) of
            true -> case al_truthy(Intarg) of
                true -> nil;
                false -> xan_t12_ref_k_base(K)
            end;
            false -> case (al_truthy(Intarg) andalso al_truthy(xan_t12_symset_k_p(K))) of
                true -> nil;
                false -> K
            end
        end;
        false -> case al_truthy(xan_sym_bang_p(Expr)) of
            true -> case (al_truthy(Intarg) orelse (not al_truthy(xan_valid_bang_type_p(Expr)))) of
                true -> nil;
                false ->
                    S = xan_unbang_type_str(Expr),
                    case (S =:= "vec") of
                        true -> vec;
                        false -> case (S =:= "map") of
                            true -> map;
                            false -> case (S =:= "strbuf") of
                                true -> strbuf;
                                false -> xan_packed_vec_kind(S)
                            end
                        end
                    end
            end;
            false -> xan_type_kind_name(Expr, Smap, Dmap)
        end
    end.

%% Canonicalize a validated type expression into internal kind representation while enforcing top-level-only '!'.
xan_type_kind_in(Expr, Smap, Dmap, TpBind, Intarg) ->
    case (Expr =:= nil orelse Expr =:= []) of
        true -> nil;
        false -> case is_atom(Expr) of
            true -> xan_type_kind_sym(Expr, Smap, Dmap, TpBind, Intarg);
            false -> case ((is_list(Expr) andalso Expr =/= []) andalso
                al_truthy(xan_proper_list_p(Expr)) andalso
                is_atom(al_car(Expr))) of
                true -> Hd = al_car(Expr),
                Args = al_cdr(Expr),
                S = string:lowercase(al_str(Hd)),
                N = xan_proper_list_len(Args),
                case ((Hd =:= quote) andalso
                    (N =:= 1) andalso
                    (Intarg =:= nil orelse Intarg =:= []) andalso
                    al_truthy(xan_t12_symlit_p(Expr))) of
                    true -> [symset | [xan_t12_symlit_name(Expr)]];
                    false -> case ((Hd =:= '__xan_ref') andalso (N >= 3)) of
                        true -> case al_truthy(Intarg) of
                            true -> nil;
                            false -> xan_type_kind_in(al_car(Args), Smap, Dmap, TpBind, Intarg)
                        end;
                        false -> case ((Hd =:= '__xan_nom') andalso (N =:= 1) andalso is_atom(al_car(Args))) of
                            true -> Nm = al_car(Args),
                            case ((not (Smap =:= nil orelse Smap =:= [])) andalso
                                maps:is_key(Nm, Smap) andalso
                                (xan_proper_list_len(al_at(maps:get(Nm, Smap, nil), 0)) =:= 0)) of
                                true -> [struct | [Nm]];
                                false -> case ((not (Dmap =:= nil orelse Dmap =:= [])) andalso
                                    maps:is_key(Nm, Dmap) andalso
                                    (xan_proper_list_len(al_at(maps:get(Nm, Dmap, nil), 0)) =:= 0)) of
                                    true -> [data | [Nm]];
                                    false -> nil
                                end
                            end;
                            false -> case al_truthy(xan_sym_bang_p(Hd)) of
                                true -> case (not (Intarg =:= nil orelse Intarg =:= [])) of
                                    true -> nil;
                                    false -> case ((S =:= "!vec") andalso
                                        ((N =:= 1) orelse ((N =:= 2) andalso al_truthy(xan_t12_tylen_slot_k_p(al_car(al_cdr(Args))))))) of
                                        true -> Ek = xan_t18_type_kind_container_elem(al_car(Args), Smap, Dmap, TpBind, Intarg),
                                        case (Ek =:= nil orelse Ek =:= []) of
                                            true -> nil;
                                            false -> al_cons(vec, Ek)
                                        end;
                                        false -> case ((S =:= "!map") andalso (N =:= 2)) of
                                            true -> Kk = xan_type_kind_in(al_nth(0, Args), Smap, Dmap, TpBind, true),
                                            Vk = xan_t18_type_kind_container_elem(al_nth(1, Args), Smap, Dmap, TpBind, Intarg),
                                            case ((Kk =:= nil orelse Kk =:= []) orelse (Vk =:= nil orelse Vk =:= [])) of
                                                true -> nil;
                                                false -> [map | al_cons(Kk, Vk)]
                                            end;
                                            false -> case (al_truthy(xan_packed_vec_base_p(xan_unbang_type_str(Hd))) andalso
                                                (N =:= 1) andalso
                                                al_truthy(xan_t12_tylen_slot_k_p(al_car(Args)))) of
                                                true -> xan_packed_vec_kind(xan_unbang_type_str(Hd));
                                                false -> nil
                                            end
                                        end
                                    end
                                end;
                                false -> case (al_truthy(xan_packed_vec_base_p(S)) andalso
                                    (N =:= 1) andalso
                                    al_truthy(xan_t12_tylen_slot_k_p(al_car(Args)))) of
                                    true -> xan_packed_vec_kind(S);
                                    false -> case ((S =:= "?") andalso (N =:= 1)) of
                                        true -> Ik = xan_type_kind_in(al_car(Args), Smap, Dmap, TpBind, true),
                                        case (Ik =:= nil orelse Ik =:= []) of
                                            true -> nil;
                                            false -> case ((is_list(Ik) andalso Ik =/= []) andalso (al_car(Ik) =:= opt)) of
                                                true -> Ik;
                                                false -> al_cons(opt, Ik)
                                            end
                                        end;
                                        false -> case ((S =:= "or") andalso (N >= 2)) of
                                            true -> Kr = xan_or_member_kinds_in(Args, Smap, Dmap, TpBind, nil),
                                            case al_null(al_car(Kr)) of
                                                true -> nil;
                                                false ->
                                                    Uk = xan_make_union_kind(al_cdr(Kr)),
                                                    case (Uk =:= null) of
                                                        true -> nil;
                                                        false -> Uk
                                                    end
                                            end;
                                            false -> case ((S =:= "pid") andalso (N =:= 1)) of
                                                true -> Mk = xan_type_kind_in(al_car(Args), Smap, Dmap, TpBind, true),
                                                case (Mk =:= nil orelse Mk =:= []) of
                                                    true -> nil;
                                                    false -> al_cons(pid, Mk)
                                                end;
                                                false -> case ((S =:= "tuple") andalso (N >= 1)) of
                                                    true -> Kr_1 = xan_type_kind_list_in(Args, Smap, Dmap, TpBind, true, nil),
                                                    case al_null(al_car(Kr_1)) of
                                                        true -> nil;
                                                        false -> al_cons(tuple, al_cdr(Kr_1))
                                                    end;
                                                    false -> case ((S =:= "values") andalso (N >= 1)) of
                                                        true -> Kr_2 = xan_type_kind_list_in(Args, Smap, Dmap, TpBind, true, nil),
                                                        case al_null(al_car(Kr_2)) of
                                                            true -> nil;
                                                            false -> al_cons(values, al_cdr(Kr_2))
                                                        end;
                                                        false -> case (S =:= "future") of
                                                            true -> nil;
                                                            false -> case ((S =:= "list") andalso (N =:= 1)) of
                                                                true -> Ek_1 = xan_t18_type_kind_container_elem(al_car(Args), Smap, Dmap, TpBind, Intarg),
                                                                case (Ek_1 =:= nil orelse Ek_1 =:= []) of
                                                                    true -> nil;
                                                                    false -> al_cons(list, Ek_1)
                                                                end;
                                                                false -> case ((S =:= "vec") andalso
                                                                    ((N =:= 1) orelse ((N =:= 2) andalso al_truthy(xan_t12_tylen_slot_k_p(al_car(al_cdr(Args))))))) of
                                                                    true -> Ek_2 = xan_t18_type_kind_container_elem(al_car(Args), Smap, Dmap, TpBind, Intarg),
                                                                    case (Ek_2 =:= nil orelse Ek_2 =:= []) of
                                                                        true -> nil;
                                                                        false -> al_cons(vec, Ek_2)
                                                                    end;
                                                                    false -> case ((S =:= "pvec") andalso (N =:= 1)) of
                                                                        true -> Ek_3 = xan_t18_type_kind_container_elem(al_car(Args), Smap, Dmap, TpBind, Intarg),
                                                                        case (Ek_3 =:= nil orelse Ek_3 =:= []) of
                                                                            true -> nil;
                                                                            false -> al_cons(pvec, Ek_3)
                                                                        end;
                                                                        false -> case ((S =:= "map") andalso (N =:= 2)) of
                                                                            true -> Kk_1 = xan_type_kind_in(al_nth(0, Args), Smap, Dmap, TpBind, true),
                                                                            Vk_1 = xan_t18_type_kind_container_elem(al_nth(1, Args), Smap, Dmap, TpBind, Intarg),
                                                                            case ((Kk_1 =:= nil orelse Kk_1 =:= []) orelse (Vk_1 =:= nil orelse Vk_1 =:= [])) of
                                                                                true -> nil;
                                                                                false -> [map | al_cons(Kk_1, Vk_1)]
                                                                            end;
                                                                            false -> case ((S =:= "pair") andalso (N =:= 2)) of
                                                                                true -> Ak = xan_type_kind_in(al_nth(0, Args), Smap, Dmap, TpBind, true),
                                                                                Bk = xan_type_kind_in(al_nth(1, Args), Smap, Dmap, TpBind, true),
                                                                                case ((Ak =:= nil orelse Ak =:= []) orelse (Bk =:= nil orelse Bk =:= [])) of
                                                                                    true -> nil;
                                                                                    false -> [pair | al_cons(Ak, Bk)]
                                                                                end;
                                                                                false -> case ((S =:= "fn") andalso
                                                                                    ((N =:= 2) orelse (N =:= 3)) andalso
                                                                                    al_truthy(xan_proper_list_p(al_car(Args)))) of
                                                                                    true -> Akr = xan_type_kind_list_in(al_car(Args), Smap, Dmap, TpBind, true, nil),
                                                                                    Rk = xan_type_kind_in(al_car(al_cdr(Args)), Smap, Dmap, TpBind, true),
                                                                                    Er = case (N =:= 3) of
                                                                                        true -> xan_norm_fn_eff_bound(al_nth(2, Args), TpBind);
                                                                                        false -> [true]
                                                                                    end,
                                                                                    case (al_null(al_car(Akr)) orelse (Rk =:= nil orelse Rk =:= []) orelse al_null(al_car(Er))) of
                                                                                        true -> nil;
                                                                                        false ->
                                                                                            Enorm = al_cdr(Er),
                                                                                            case (Enorm =:= nil orelse Enorm =:= []) of
                                                                                                true -> [fn | al_cons(al_cdr(Akr), Rk)];
                                                                                                false -> ['fn-eff' | [Enorm | al_cons(al_cdr(Akr), Rk)]]
                                                                                            end
                                                                                    end;
                                                                                    false -> case ((S =:= "struct") andalso
                                                                                        (N =:= 1) andalso
                                                                                        is_atom(al_car(Args)) andalso
                                                                                        (not (Smap =:= nil orelse Smap =:= [])) andalso
                                                                                        maps:is_key(al_car(Args), Smap) andalso
                                                                                        (xan_proper_list_len(al_at(maps:get(al_car(Args), Smap, nil), 0)) =:= 0)) of
                                                                                        true -> [struct | [al_car(Args)]];
                                                                                        false -> case ((not (Smap =:= nil orelse Smap =:= [])) andalso
                                                                                            maps:is_key(Hd, Smap) andalso
                                                                                            (N > 0) andalso
                                                                                            (N =:= xan_proper_list_len(al_at(maps:get(Hd, Smap, nil), 0)))) of
                                                                                            true -> Kr_3 = xan_type_kind_args_in(
                                                                                                Args,
                                                                                                xan_tparam_epflags(al_at(maps:get(Hd, Smap, nil), 0)),
                                                                                                Smap,
                                                                                                Dmap,
                                                                                                TpBind,
                                                                                                nil,
                                                                                                nil
                                                                                            ),
                                                                                            case al_null(al_car(Kr_3)) of
                                                                                                true -> nil;
                                                                                                false -> [struct | al_cons(Hd, al_cdr(Kr_3))]
                                                                                            end;
                                                                                            false -> case ((not (Dmap =:= nil orelse Dmap =:= [])) andalso
                                                                                                maps:is_key(Hd, Dmap) andalso
                                                                                                (N > 0) andalso
                                                                                                (N =:= xan_proper_list_len(al_at(maps:get(Hd, Dmap, nil), 0)))) of
                                                                                                true -> Kr_4 = xan_type_kind_args_in(
                                                                                                    Args,
                                                                                                    xan_tparam_epflags(al_at(maps:get(Hd, Dmap, nil), 0)),
                                                                                                    Smap,
                                                                                                    Dmap,
                                                                                                    TpBind,
                                                                                                    (Intarg =:= nil orelse Intarg =:= []),
                                                                                                    nil
                                                                                                ),
                                                                                                case al_null(al_car(Kr_4)) of
                                                                                                    true -> nil;
                                                                                                    false -> [data | al_cons(Hd, al_cdr(Kr_4))]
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
                false -> nil
            end
        end
    end.

%% Canonicalize a declared type's arguments, turning effect binder positions into opaque `(eff . names)` kinds,
%% preserving refined and closed-symbol-union arguments on top-level `data` types (`allow-data-arg`), and keeping
%% ordinary value arguments as plain kinds.
xan_type_kind_args_in(Args, Flags, Smap, Dmap, TpBind, AllowDataArg, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case ((is_list(Flags) andalso Flags =/= []) andalso al_truthy(al_car(Flags))) of
            true -> Er = xan_norm_fn_eff_bound(al_car(Args), TpBind),
            case al_null(al_car(Er)) of
                true -> [nil];
                false ->
                    xan_type_kind_args_in(
                        al_cdr(Args),
                        al_cdr(Flags),
                        Smap,
                        Dmap,
                        TpBind,
                        AllowDataArg,
                        al_cons(al_cons(eff, al_cdr(Er)), Acc)
                    )
            end;
            false -> A = al_car(Args),
            K = case (al_truthy(AllowDataArg) andalso
                is_atom(A) andalso
                (not (TpBind =:= nil orelse TpBind =:= [])) andalso
                maps:is_key(A, TpBind)) of
                true -> maps:get(A, TpBind, nil);
                false -> case (al_truthy(AllowDataArg) andalso (not al_null(xan_t12_fty_ref(A)))) of
                    true -> Bk = xan_type_kind_in(al_car(al_cdr(A)), Smap, Dmap, TpBind, nil),
                    Ref = xan_t12_fty_ref(A),
                    case (Bk =:= nil orelse Bk =:= []) of
                        true -> nil;
                        false -> xan_t12_ref_k_make(Bk, al_at(Ref, 0), al_at(Ref, 1))
                    end;
                    false -> case (al_truthy(AllowDataArg) andalso al_truthy(xan_t12_closed_symset_type_p(A))) of
                        true -> xan_t12_symset_kind(xan_t12_closed_symset_names(A));
                        false -> xan_type_kind_in(A, Smap, Dmap, TpBind, true)
                    end
                end
            end,
            case (K =:= nil orelse K =:= []) of
                true -> [nil];
                false ->
                    xan_type_kind_args_in(
                        al_cdr(Args),
                        case (is_list(Flags) andalso Flags =/= []) of
                            true -> al_cdr(Flags);
                            false -> nil
                        end,
                        Smap,
                        Dmap,
                        TpBind,
                        AllowDataArg,
                        al_cons(K, Acc)
                    )
            end
        end
    end.

%% Map a packed vector base name to its internal semantic kind.
xan_packed_vec_kind(S) ->
    case (S =:= "i64-vec") of
        true -> i64vec;
        false -> case (S =:= "i32-vec") of
            true -> i32vec;
            false -> case (S =:= "u8-vec") of
                true -> u8vec;
                false -> case (S =:= "f32-vec") of
                    true -> f32vec;
                    false -> case (S =:= "f64-vec") of
                        true -> f64vec;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Normalize one effect token under the active type-parameter bindings: a bound effect parameter contributes the
%% effects it was instantiated with, an unbound one keeps its own name, and a non-effect binding fails closed.
xan_norm_fn_eff_tok(C, TpBind, Acc) ->
    case ((not (TpBind =:= nil orelse TpBind =:= [])) andalso maps:is_key(C, TpBind)) of
        true ->
            K = maps:get(C, TpBind, nil),
            case ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= eff)) of
                true -> al_cons(true, xan_norm_fn_eff_list(al_cdr(K), Acc));
                false -> [nil]
            end;
        false -> al_cons(true, xan_insert_str_sorted(string:lowercase(al_str(C)), Acc))
    end.

%% Fold a validated effect-token list into a canonical effect-name list, resolving bound effect parameters.
xan_norm_fn_eff_bound_list(Xs, TpBind, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, Acc);
        false ->
            R = xan_norm_fn_eff_tok(al_car(Xs), TpBind, Acc),
            case al_null(al_car(R)) of
                true -> [nil];
                false -> xan_norm_fn_eff_bound_list(al_cdr(Xs), TpBind, al_cdr(R))
            end
    end.

%% Canonicalize a (fn ...) effect annotation while substituting instantiated effect parameters, returning
%% (ok . effect-names) so an effect parameter bound to a non-effect kind leaves the whole type unmodelled.
xan_norm_fn_eff_bound(Eff, TpBind) ->
    case (Eff =:= nil orelse Eff =:= []) of
        true -> [true];
        false -> case is_atom(Eff) of
            true -> case (string:lowercase(al_str(Eff)) =:= "!pure") of
                true -> [true];
                false -> xan_norm_fn_eff_tok(Eff, TpBind, nil)
            end;
            false -> case (is_list(Eff) andalso Eff =/= []) of
                true -> xan_norm_fn_eff_bound_list(Eff, TpBind, nil);
                false -> [true]
            end
        end
    end.

%% Canonicalize a validated top-level syntactic type expression into the verifier's internal kind representation.
xan_type_kind(Expr, Smap, Dmap, TpBind) ->
    xan_type_kind_in(Expr, Smap, Dmap, TpBind, nil).

%% Return true if a semantic kind represents any tagged vector type ('vec or (vec . elem)), excluding pvec.
xan_vec_kind_p(K) ->
    ((K =:= vec) orelse ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= vec))).

%% Return true if a semantic kind represents any list type ('list, 'empty-list, or (list . elem)).
xan_list_kind_p(K) ->
    ((K =:= list) orelse
        (K =:= 'empty-list') orelse
        ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= list))).

%% Return true if a semantic kind represents a nullable (? T) type.
xan_opt_kind_p(K) ->
    ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= opt)).

%% Return true if a semantic kind represents a bare or parameterized pid type ('pid or (pid . M)).
xan_pid_kind_p(K) ->
    ((K =:= pid) orelse ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= pid))).

%% Return true if a semantic kind represents a normalized union (union k1 k2 ...) type.
xan_union_kind_p(K) ->
    ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= union)).

%% Return true if any member kind in a list is 'bool or recursively contains a top-level 'bool alternative.
xan_kind_list_has_bool_p(Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_truthy(xan_bool_or_opt_bool_p(al_car(Ks))) of
            true -> true;
            false -> xan_kind_list_has_bool_p(al_cdr(Ks))
        end
    end.

%% True for an exact-integer semantic kind. Wave-T11 splits the two integer kinds: `int` is the fix61-bounded
%% `i64` boundary kind and `exint` is the source type `int`, an exact unbounded mathematical integer. They
%% reason identically; they differ only at a runtime boundary, where only `int` assumes or discharges fix61.
xan_int_k_p(K) ->
    ((K =:= int) orelse (K =:= exint)).

%% True for the numeric union kind of the source type `num`, which widens from `i64`, `int` and `f64`. No
%% arithmetic is modelled over it: a `num` operand may be a float, so every numeric op on one fails closed.
xan_num_k_p(K) ->
    (K =:= num).

%% Return true if any member kind in a list is 'int or contains 'int as a union/nullable alternative.
xan_kind_list_has_int_p(Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case ((al_car(Ks) =:= int) orelse al_truthy(xan_kind_opt_or_union_has_int_p(al_car(Ks)))) of
            true -> true;
            false -> xan_kind_list_has_int_p(al_cdr(Ks))
        end
    end.

%% Return true if a nullable (? ...) or union (union ...) kind admits 'int values requiring fix61 bounds at boundaries.
xan_kind_opt_or_union_has_int_p(K) ->
    case al_truthy(xan_opt_kind_p(K)) of
        true -> case (al_cdr(K) =:= int) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                xan_kind_opt_or_union_has_int_p(al_cdr(K))
        end;
        false -> case al_truthy(xan_union_kind_p(K)) of
            true -> xan_kind_list_has_int_p(al_cdr(K));
            false -> nil
        end
    end.

%% Return true if a semantic kind represents a fixed-arity (tuple T1 ... TN) type.
xan_tuple_kind_p(K) ->
    ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= tuple)).

%% Return true if a semantic kind represents a multi-value (values T1 ... TN) return type.
xan_values_kind_p(K) ->
    ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= values)).

%% Return true if any semantic kind in a list is 'any or nests 'any inside a compound type.
xan_kind_has_any_list_p(Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_truthy(xan_kind_has_any_p(al_car(Ks))) of
            true -> true;
            false -> xan_kind_has_any_list_p(al_cdr(Ks))
        end
    end.

%% Return true if a semantic kind is 'any or nests 'any inside a container, pair, fn, opt, union, pid, tuple, values, struct, or data kind.
xan_kind_has_any_p(K) ->
    case (K =:= any) of
        true -> true;
        false -> case (not (is_list(K) andalso K =/= [])) of
            true -> nil;
            false -> Tag = al_car(K),
            case ((Tag =:= list) orelse
                (Tag =:= vec) orelse
                (Tag =:= pvec) orelse
                (Tag =:= opt) orelse
                (Tag =:= pid)) of
                true -> xan_kind_has_any_p(al_cdr(K));
                false -> case ((Tag =:= tuple) orelse (Tag =:= values) orelse (Tag =:= union)) of
                    true -> xan_kind_has_any_list_p(al_cdr(K));
                    false -> case ((Tag =:= map) orelse (Tag =:= pair)) of
                        true -> case xan_kind_has_any_p(al_car(al_cdr(K))) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xan_kind_has_any_p(al_cdr(al_cdr(K)))
                        end;
                        false -> case (Tag =:= fn) of
                            true -> case xan_kind_has_any_list_p(al_car(al_cdr(K))) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xan_kind_has_any_p(al_cdr(al_cdr(K)))
                            end;
                            false -> case (Tag =:= 'fn-eff') of
                                true -> case xan_kind_has_any_list_p(al_car(al_cdr(al_cdr(K)))) of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        xan_kind_has_any_p(al_cdr(al_cdr(al_cdr(K))))
                                end;
                                false -> case (Tag =:= ref) of
                                    true -> xan_kind_has_any_p(al_car(al_cdr(K)));
                                    false -> case ((Tag =:= struct) orelse (Tag =:= data)) of
                                        true -> xan_kind_has_any_list_p(al_cdr(al_cdr(K)));
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Pointwise strict semantic kind compatibility over two equal-length lists of kinds.
xan_kind_list_compat_p(As, Es) ->
    case ((As =:= nil orelse As =:= []) andalso (Es =:= nil orelse Es =:= [])) of
        true -> true;
        false -> case ((As =:= nil orelse As =:= []) orelse (Es =:= nil orelse Es =:= [])) of
            true -> nil;
            false -> case al_truthy(xan_kind_compat_p(al_car(As), al_car(Es))) of
                true -> xan_kind_list_compat_p(al_cdr(As), al_cdr(Es));
                false -> nil
            end
        end
    end.

%% Return true if every member kind in actual-members is compatible with expected.
xan_kind_all_compat_p(ActualMembers, Expected) ->
    case (ActualMembers =:= nil orelse ActualMembers =:= []) of
        true -> true;
        false -> case al_truthy(xan_kind_compat_p(al_car(ActualMembers), Expected)) of
            true -> xan_kind_all_compat_p(al_cdr(ActualMembers), Expected);
            false -> nil
        end
    end.

%% Return true if actual is compatible with at least one member kind in expected-members.
xan_kind_any_compat_p(Actual, ExpectedMembers) ->
    case (ExpectedMembers =:= nil orelse ExpectedMembers =:= []) of
        true -> nil;
        false -> case al_truthy(xan_kind_compat_p(Actual, al_car(ExpectedMembers))) of
            true -> true;
            false -> xan_kind_any_compat_p(Actual, al_cdr(ExpectedMembers))
        end
    end.

%% Check strict semantic kind compatibility (rejecting any/nested-any, supporting null, (? T), (or ...), (pid M), (tuple ...), (values ...), and pure->eff fn).
xan_kind_compat_p(Actual, Expected) ->
    case (al_truthy(xan_kind_has_any_p(Expected)) orelse al_truthy(xan_kind_has_any_p(Actual))) of
        true -> nil;
        false -> case (Actual =:= Expected) of
            true -> true;
            false -> case ((Actual =:= int) andalso (Expected =:= exint)) of
                true -> true;
                false -> case ((Expected =:= num) andalso (al_truthy(xan_int_k_p(Actual)) orelse (Actual =:= float))) of
                    true -> true;
                    false -> case (al_truthy(xan_t12_symset_k_p(Actual)) andalso (Expected =:= sym)) of
                        true -> true;
                        false -> case (al_truthy(xan_t12_symset_k_p(Actual)) andalso al_truthy(xan_t12_symset_k_p(Expected))) of
                            true -> xan_t12_names_subset_p(al_cdr(Actual), al_cdr(Expected));
                            false -> case al_truthy(xan_union_kind_p(Actual)) of
                                true -> xan_kind_all_compat_p(al_cdr(Actual), Expected);
                                false -> case (al_truthy(xan_opt_kind_p(Actual)) andalso al_truthy(xan_union_kind_p(Expected))) of
                                    true -> case al_truthy(xan_kind_compat_p(al_cdr(Actual), Expected)) of
                                        true ->
                                            xan_kind_compat_p(null, Expected);
                                        false -> nil
                                    end;
                                    false -> case al_truthy(xan_union_kind_p(Expected)) of
                                        true -> xan_kind_any_compat_p(Actual, al_cdr(Expected));
                                        false -> case ((is_list(Actual) andalso Actual =/= []) andalso
                                            (al_car(Actual) =:= pid) andalso
                                            (is_list(Expected) andalso Expected =/= []) andalso
                                            (al_car(Expected) =:= pid)) of
                                            true -> case al_truthy(xan_kind_compat_p(al_cdr(Actual), al_cdr(Expected))) of
                                                true ->
                                                    xan_kind_compat_p(al_cdr(Expected), al_cdr(Actual));
                                                false -> nil
                                            end;
                                            false -> case ((Actual =:= 'empty-list') andalso al_truthy(xan_list_kind_p(Expected))) of
                                                true -> true;
                                                false -> case ((Actual =:= null) andalso
                                                    ((Expected =:= bool) orelse
                                                        al_truthy(xan_list_kind_p(Expected)) orelse
                                                        al_truthy(xan_opt_kind_p(Expected)))) of
                                                    true -> true;
                                                    false -> case (al_truthy(xan_opt_kind_p(Expected)) andalso al_truthy(xan_opt_kind_p(Actual))) of
                                                        true -> xan_kind_compat_p(al_cdr(Actual), al_cdr(Expected));
                                                        false -> case (al_truthy(xan_opt_kind_p(Expected)) andalso (not al_truthy(xan_opt_kind_p(Actual)))) of
                                                            true -> xan_kind_compat_p(Actual, al_cdr(Expected));
                                                            false -> case (al_truthy(xan_tuple_kind_p(Actual)) andalso al_truthy(xan_tuple_kind_p(Expected))) of
                                                                true -> xan_kind_list_compat_p(al_cdr(Actual), al_cdr(Expected));
                                                                false -> case (al_truthy(xan_values_kind_p(Actual)) andalso al_truthy(xan_values_kind_p(Expected))) of
                                                                    true -> xan_kind_list_compat_p(al_cdr(Actual), al_cdr(Expected));
                                                                    false -> case (al_truthy(xan_values_kind_p(Actual)) andalso (xan_proper_list_len(al_cdr(Actual)) =:= 1)) of
                                                                        true -> xan_kind_compat_p(al_car(al_cdr(Actual)), Expected);
                                                                        false -> case (al_truthy(xan_values_kind_p(Expected)) andalso (xan_proper_list_len(al_cdr(Expected)) =:= 1)) of
                                                                            true -> xan_kind_compat_p(Actual, al_car(al_cdr(Expected)));
                                                                            false -> case ((is_list(Actual) andalso Actual =/= []) andalso
                                                                                (al_car(Actual) =:= fn) andalso
                                                                                (is_list(Expected) andalso Expected =/= []) andalso
                                                                                (al_car(Expected) =:= 'fn-eff')) of
                                                                                true -> (al_cdr(Actual) =:= al_cdr(al_cdr(Expected)));
                                                                                false -> case al_truthy(xan_t18_container_widen_compat_p(Actual, Expected)) of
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

%% True for an unvalidated (utd . K) kind.
xan_utd_p(K) ->
    ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= utd)).

%% Strip a top-level unvalidated wrapper, leaving validated kinds unchanged.
xan_strip_utd(K) ->
    case al_truthy(xan_utd_p(K)) of
        true -> al_cdr(K);
        false -> K
    end.

%% Kind of a value read from an unchecked position; opaque type parameters and 'any are left unchanged.
xan_utd_kind(K) ->
    case ((K =:= nil orelse K =:= []) orelse (K =:= any) orelse al_truthy(xan_utd_p(K))) of
        true -> K;
        false -> case ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= tparam)) of
            true -> K;
            false -> al_cons(utd, K)
        end
    end.

%% True for an unvalidated int, which may hold a BigInt, a float, nil or any other value at runtime.
xan_utd_int_p(K) ->
    case al_truthy(xan_utd_p(K)) of true -> xan_int_k_p(al_cdr(K)); false -> nil end.

%% True for a canonical bool, literal nil, or unvalidated bool, usable only in truthiness positions.
xan_boolish_kind_p(K) ->
    case (K =:= bool) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (K =:= null) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case al_truthy(xan_utd_p(K)) of true -> (al_cdr(K) =:= bool); false -> nil end
            end
    end.

%% True for bool, (? bool), or any union/nullable containing bool, none of which are canonicalized at runtime boundaries (V-04).
xan_bool_or_opt_bool_p(K) ->
    case (K =:= bool) of
        true -> true;
        false -> case al_truthy(xan_opt_kind_p(K)) of
            true -> xan_bool_or_opt_bool_p(al_cdr(K));
            false -> case al_truthy(xan_union_kind_p(K)) of
                true -> xan_kind_list_has_bool_p(al_cdr(K));
                false -> nil
            end
        end
    end.

%% Unwrap a 1-arg (values T) kind to T while leaving multi-value (values T1 T2 ...) and non-values kinds intact.
xan_unwrap_single_val(K) ->
    case (al_truthy(xan_values_kind_p(K)) andalso (xan_proper_list_len(al_cdr(K)) =:= 1)) of
        true -> al_car(al_cdr(K));
        false -> K
    end.

%% True for a multi-value (values T1 T2 ...) kind with 2 or more slots.
xan_multi_values_kind_p(K) ->
    case al_truthy(xan_values_kind_p(K)) of
        true ->
            (xan_proper_list_len(al_cdr(K)) >= 2);
        false -> nil
    end.

%% Pointwise runtime-guarded kind compatibility across equal-length lists of slot kinds.
xan_kind_guard_list_compat_p(As, Es, AllowBool) ->
    case ((As =:= nil orelse As =:= []) andalso (Es =:= nil orelse Es =:= [])) of
        true -> true;
        false -> case ((As =:= nil orelse As =:= []) orelse (Es =:= nil orelse Es =:= [])) of
            true -> nil;
            false -> case al_truthy(xan_kind_guard_compat_p(al_car(As), al_car(Es), AllowBool)) of
                true -> xan_kind_guard_list_compat_p(al_cdr(As), al_cdr(Es), AllowBool);
                false -> nil
            end
        end
    end.

%% Kind compatibility at a runtime-checked boundary (call arg, ctor/updater field, result): the guard re-validates
%% the top-level shape, so (utd . K) passes where K is expected; unvalidated bool/(? bool) pass only with allow-bool,
%% and unvalidated tuples or non-bool values into (? T) fail closed to prevent V-01/V-02/V-05 laundering.
xan_kind_guard_compat_p(Actual, Expected, AllowBool) ->
    case al_truthy(xan_kind_compat_p(Actual, Expected)) of
        true -> true;
        false -> case (al_truthy(xan_values_kind_p(Actual)) andalso al_truthy(xan_values_kind_p(Expected))) of
            true -> xan_kind_guard_list_compat_p(al_cdr(Actual), al_cdr(Expected), AllowBool);
            false -> case (al_truthy(xan_values_kind_p(Actual)) andalso (xan_proper_list_len(al_cdr(Actual)) =:= 1)) of
                true -> xan_kind_guard_compat_p(al_car(al_cdr(Actual)), Expected, AllowBool);
                false -> case (al_truthy(xan_values_kind_p(Expected)) andalso (xan_proper_list_len(al_cdr(Expected)) =:= 1)) of
                    true -> xan_kind_guard_compat_p(Actual, al_car(al_cdr(Expected)), AllowBool);
                    false -> case (al_truthy(xan_utd_p(Actual)) andalso (not al_truthy(xan_utd_p(Expected)))) of
                        true -> Inner = al_cdr(Actual),
                        case al_truthy(xan_t18_ref_container_kind_p(Expected)) of
                            true -> nil;
                            false -> case al_truthy(xan_tuple_kind_p(Inner)) of
                                true -> nil;
                                false -> case al_truthy(xan_opt_kind_p(Expected)) of
                                    true -> case al_truthy(AllowBool) of
                                        true ->
                                            case al_truthy(xan_bool_or_opt_bool_p(Expected)) of
                                                true ->
                                                    case ((Inner =:= bool) orelse al_truthy(xan_bool_or_opt_bool_p(Inner))) of
                                                        true ->
                                                            xan_kind_compat_p(Inner, Expected);
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                    false -> case al_truthy(xan_union_kind_p(Expected)) of
                                        true -> case al_truthy(AllowBool) of
                                            true ->
                                                case al_truthy(xan_bool_or_opt_bool_p(Expected)) of
                                                    true ->
                                                        case ((Inner =:= bool) orelse al_truthy(xan_bool_or_opt_bool_p(Inner))) of
                                                            true ->
                                                                xan_kind_compat_p(Inner, Expected);
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                        false -> case (al_truthy(AllowBool) orelse (not (Inner =:= bool))) of
                                            true ->
                                                xan_kind_compat_p(Inner, Expected);
                                            false -> nil
                                        end
                                    end
                                end
                            end
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Reject a reserved or already-declared struct/data/type name (case-insensitively), then validate its type parameters.
% local
xan_check_type_decl(Tn, Tps, Tlow, Tmap, SeenLow, Ctx) ->
    case (al_truthy(xan_sym_bang_p(Tn)) orelse
        al_truthy(xan_has_slash_p(al_str(Tn))) orelse
        al_truthy(xan_reserved_op_p(Tn)) orelse
        al_truthy(xan_decl_reserved_type_name_p(Tlow))) of
        true -> al_cons(nil, ("Cannot redefine reserved type/op '" ++ al_str(Tn) ++ "'"));
        false -> case (maps:is_key(Tn, Tmap) orelse maps:is_key(Tlow, SeenLow)) of
            true -> al_cons(nil, ("Duplicate type declaration '" ++ al_str(Tn) ++ "'"));
            false -> xan_validate_tparams(Tps, Ctx)
        end
    end.

%% First pass: collect type arities (tmap: sym -> arity) and raw type aliases (amap: sym -> (vec tparams target)),
%% rejecting case-insensitive duplicate type names across struct, data, and type declarations.
xan_collect_type_arities(Forms, Tmap, Amap, Anames, SeenLow) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(true, al_vec([Tmap, Amap, lists:reverse(Anames)]));
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                al_truthy(xan_proper_list_p(F)) andalso
                is_atom(al_car(F))) of
                true ->
                    Hd = al_car(F),
                    case ((Hd =:= struct) orelse (Hd =:= defstruct) orelse (Hd =:= data)) of
                        true -> case (xan_proper_list_len(F) < 2) of
                            true -> al_cons(nil, ("Malformed " ++ al_str(Hd) ++ " declaration"));
                            false ->
                                Hdr = xan_parse_type_header(al_car(al_cdr(F))),
                                case (Hdr =:= nil orelse Hdr =:= []) of
                                    true -> xan_err_cat("Malformed header in ", al_str(Hd));
                                    false ->
                                        Tn = al_car(Hdr),
                                        Tps = al_cdr(Hdr),
                                        Tlow = string:lowercase(al_str(Tn)),
                                        xan_let_ok(
                                            (a__tc(xan_check_type_decl(Tn, Tps, Tlow, Tmap, SeenLow, (al_str(Hd) ++ " " ++ al_str(Tn)))))(),
                                            xan_collect_type_arities(
                                                al_cdr(Forms),
                                                al_put(Tmap, Tn, case (Hd =:= data) of
                                                    true -> xan_tmap_entry_data(Tps);
                                                    false -> xan_tmap_entry(Tps)
                                                end),
                                                Amap,
                                                Anames,
                                                al_put(SeenLow, Tlow, true)
                                            )
                                        )
                                end
                        end;
                        false -> case (Hd =:= type) of
                            true -> case (not (xan_proper_list_len(F) =:= 3)) of
                                true -> al_cons(nil, "Malformed type alias declaration");
                                false ->
                                    Hdr_1 = xan_parse_type_header(al_car(al_cdr(F))),
                                    case (Hdr_1 =:= nil orelse Hdr_1 =:= []) of
                                        true -> al_cons(nil, "Malformed header in type alias");
                                        false ->
                                            Tn_1 = al_car(Hdr_1),
                                            Tps_1 = al_cdr(Hdr_1),
                                            Tlow_1 = string:lowercase(al_str(Tn_1)),
                                            xan_let_ok(
                                                (a__tc(xan_check_type_decl(Tn_1, Tps_1, Tlow_1, Tmap, SeenLow, ("type " ++ al_str(Tn_1)))))(),
                                                xan_collect_type_arities(
                                                    al_cdr(Forms),
                                                    al_put(Tmap, Tn_1, xan_tmap_entry(Tps_1)),
                                                    al_put(Amap, Tn_1, al_vec([Tps_1, al_nth(2, F)])),
                                                    al_cons(Tn_1, Anames),
                                                    al_put(SeenLow, Tlow_1, true)
                                                )
                                            )
                                    end
                            end;
                            false -> xan_collect_type_arities(al_cdr(Forms), Tmap, Amap, Anames, SeenLow)
                        end
                    end;
                false -> xan_collect_type_arities(al_cdr(Forms), Tmap, Amap, Anames, SeenLow)
            end
    end.

%% Tail-recursively count AST nodes in a type expression up to a cap to prevent exponential alias blowup.
xan_type_node_count_loop(Stk, Cnt, Cap) ->
    case (Cnt > Cap) of
        true -> Cnt;
        false -> case (Stk =:= nil orelse Stk =:= []) of
            true -> Cnt;
            false -> E = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_list(E) andalso E =/= []) of
                true -> xan_type_node_count_loop([al_car(E) | al_cons(al_cdr(E), Rem)], al_wrap((Cnt + 1)), Cap);
                false -> xan_type_node_count_loop(Rem, al_wrap((Cnt + 1)), Cap)
            end
        end
    end.

%% Return true if a type expression stays within the 2048-node expansion size bound.
xan_type_size_ok_p(Ty) ->
    (xan_type_node_count_loop([Ty], 0, 2048) =< 2048).

%% Substitute formal type parameters across a list of type expressions.
xan_subst_type_list(Xs, Subst, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xan_subst_type_list(al_cdr(Xs), Subst, al_cons(xan_subst_type(al_car(Xs), Subst), Acc))
    end.

%% Substitute effect parameters inside a (fn ... eff) annotation, splicing a capability list and dropping a pure
%% argument (`()` or `!pure`), so instantiating an effect-parameterized alias rewrites !e to its actual effects.
xan_subst_eff_list(Xs, Subst, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(Xs),
            R = case is_atom(E) of
                true -> al_map_get_or(Subst, E, E);
                false -> E
            end,
            case ((R =:= nil orelse R =:= []) orelse
                (is_atom(R) andalso (string:lowercase(al_str(R)) =:= "!pure"))) of
                true -> xan_subst_eff_list(al_cdr(Xs), Subst, Acc);
                false -> case ((is_list(R) andalso R =/= []) andalso al_truthy(xan_proper_list_p(R))) of
                    true -> xan_subst_eff_list(al_cdr(Xs), Subst, xan_rev_append(R, Acc));
                    false -> xan_subst_eff_list(al_cdr(Xs), Subst, al_cons(R, Acc))
                end
            end
    end.

%% Substitute effect parameters in a function type's effect annotation (a bare token or a capability list).
xan_subst_eff(Eff, Subst) ->
    case (Eff =:= nil orelse Eff =:= []) of
        true -> nil;
        false -> case is_atom(Eff) of
            true -> al_map_get_or(Subst, Eff, Eff);
            false -> case ((is_list(Eff) andalso Eff =/= []) andalso al_truthy(xan_proper_list_p(Eff))) of
                true -> xan_subst_eff_list(Eff, Subst, nil);
                false -> Eff
            end
        end
    end.

%% Capture-avoiding substitution of type parameter bindings into a normalized alias target expression.
xan_subst_type(Ty, Subst) ->
    case is_atom(Ty) of
        true -> al_map_get_or(Subst, Ty, Ty);
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
            al_truthy(xan_proper_list_p(Ty)) andalso
            is_atom(al_car(Ty))) of
            true -> Hd = al_car(Ty),
            Hs = string:lowercase(al_str(Hd)),
            N = xan_proper_list_len(Ty),
            case (Hd =:= quote) of
                true -> Ty;
                false -> case ((Hd =:= '__xan_nom') orelse (Hs =:= "struct")) of
                    true -> Ty;
                    false -> case (al_truthy(xan_sym_bang_p(Hd)) andalso
                        (not (Hs =:= "!vec")) andalso
                        (not (Hs =:= "!map")) andalso
                        (not al_truthy(xan_packed_vec_base_p(xan_unbang_type_str(Hd))))) of
                        true -> xan_subst_eff(Ty, Subst);
                        false -> case ((Hs =:= "?") andalso (N =:= 2)) of
                            true -> xan_collapse_opt_type(xan_subst_type(al_car(al_cdr(Ty)), Subst));
                            false -> case ((Hs =:= "or") andalso (N >= 3)) of
                                true -> Sargs = xan_subst_type_list(al_cdr(Ty), Subst, nil),
                                Nr = xan_normalize_or_type(Sargs),
                                case al_truthy(al_car(Nr)) of
                                    true -> al_cdr(Nr);
                                    false -> al_cons('or', Sargs)
                                end;
                                false -> case ((Hs =:= "fn") andalso
                                    ((N =:= 3) orelse (N =:= 4)) andalso
                                    al_truthy(xan_proper_list_p(al_car(al_cdr(Ty))))) of
                                    true -> Ps = xan_subst_type_list(al_car(al_cdr(Ty)), Subst, nil),
                                    Rt = xan_subst_type(al_nth(2, Ty), Subst),
                                    case (N =:= 4) of
                                        true -> [fn, Ps, Rt, xan_subst_eff(al_nth(3, Ty), Subst)];
                                        false -> [fn, Ps, Rt]
                                    end;
                                    false -> al_cons(Hd, xan_subst_type_list(al_cdr(Ty), Subst, nil))
                                end
                            end
                        end
                    end
                end
            end;
            false -> Ty
        end
    end.

%% Normalize a list of type argument expressions against the alias DAG during cycle detection.
xan_norm_type_expr_list(Xs, Tmap, Amap, TpSet, Visiting, NormMap, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [true | al_cons(lists:reverse(Acc), NormMap)];
        false ->
            xan_let_ok(
                (r(xan_norm_type_expr(al_car(Xs), Tmap, Amap, TpSet, Visiting, NormMap)))(),
                xan_norm_type_expr_list(al_cdr(Xs), Tmap, Amap, TpSet, Visiting, al_cdr(r), al_cons(al_car(r), Acc))
            )
    end.

%% Expand a nullary use of a normalized alias record (vec tparams target), rejecting a missing type argument list.
% local
xan_alias_nullary(An, Narec) ->
    Atps = al_at(Narec, 0),
    case (not (Atps =:= nil orelse Atps =:= [])) of
        true -> al_cons(nil, ("Type alias '" ++ al_str(An) ++ "' expects " ++ al_str(xan_proper_list_len(Atps)) ++ " type argument(s)"));
        false -> al_cons(true, al_at(Narec, 1))
    end.

%% Instantiate a normalized parameterized alias record with expanded arguments, enforcing arity and the size cap.
% local
xan_alias_instantiate(An, Narec, ExpArgs) ->
    Atps = al_at(Narec, 0),
    case (not (xan_proper_list_len(ExpArgs) =:= xan_proper_list_len(Atps))) of
        true -> al_cons(nil, ("Type alias '" ++ al_str(An) ++ "' arity mismatch"));
        false ->
            Inst = xan_subst_type(al_at(Narec, 1), xan_bind_tparams(Atps, ExpArgs, #{})),
            case (not al_truthy(xan_type_size_ok_p(Inst))) of
                true -> al_cons(nil, ("Type alias expansion size limit exceeded for '" ++ al_str(An) ++ "'"));
                false -> al_cons(true, Inst)
            end
    end.

%% Unwrap a (__xan_nom T) nominal marker to T so (struct T) names the struct itself; other types pass through.
% local
xan_strip_nom(Ty) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        (xan_proper_list_len(Ty) =:= 2) andalso
        (al_car(Ty) =:= '__xan_nom')) of
        true -> al_car(al_cdr(Ty));
        false -> Ty
    end.

%% Expand all type alias references within a type expression while detecting alias cycles via DFS,
%% wrapping 0-arity nominal struct/data references in (__xan_nom S) so outer type parameters never capture them.
xan_norm_type_expr(Ty, Tmap, Amap, TpSet, Visiting, NormMap) ->
    case is_atom(Ty) of
        true -> case ((not (TpSet =:= nil orelse TpSet =:= [])) andalso maps:is_key(Ty, TpSet)) of
            true -> [true | al_cons(Ty, NormMap)];
            false -> case maps:is_key(Ty, Amap) of
                true -> xan_let_ok(
                    (nm1(xan_norm_one_alias(Ty, Tmap, Amap, Visiting, NormMap)))(anorm(xan_alias_nullary(Ty, maps:get(Ty, nm1, nil)))),
                    [true | al_cons(anorm, nm1)]
                );
                false -> case ((not (Tmap =:= nil orelse Tmap =:= [])) andalso
                    maps:is_key(Ty, Tmap) andalso
                    (xan_tmap_arity(Tmap, Ty) =:= 0)) of
                    true -> [true | al_cons(['__xan_nom', Ty], NormMap)];
                    false -> [true | al_cons(Ty, NormMap)]
                end
            end
        end;
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
            al_truthy(xan_proper_list_p(Ty)) andalso
            is_atom(al_car(Ty))) of
            true -> Hd = al_car(Ty),
            Hs = string:lowercase(al_str(Hd)),
            Args = al_cdr(Ty),
            N = xan_proper_list_len(Ty),
            case (Hd =:= quote) of
                true -> [true | al_cons(Ty, NormMap)];
                false -> case ((Hs =:= "?") andalso (N =:= 2)) of
                    true -> xan_let_ok(
                        (ir(xan_norm_type_expr(al_car(Args), Tmap, Amap, TpSet, Visiting, NormMap)))(),
                        [true | al_cons(xan_collapse_opt_type(al_car(ir)), al_cdr(ir))]
                    );
                    false -> case ((Hs =:= "or") andalso (N >= 3)) of
                        true -> xan_let_ok(
                            (ar(xan_norm_type_expr_list(Args, Tmap, Amap, TpSet, Visiting, NormMap, nil)))(nr(xan_normalize_or_type(al_car(ar)))),
                            [true | al_cons(nr, al_cdr(ar))]
                        );
                        false -> case ((Hs =:= "fn") andalso
                            ((N =:= 3) orelse (N =:= 4)) andalso
                            al_truthy(xan_proper_list_p(al_car(Args)))) of
                            true -> xan_let_ok(
                                (pr(xan_norm_type_expr_list(al_car(Args), Tmap, Amap, TpSet, Visiting, NormMap, nil)))(rr(xan_norm_type_expr(al_car(al_cdr(Args)), Tmap, Amap, TpSet, Visiting, al_cdr(pr)))),
                                [true | al_cons(case (N =:= 4) of
                                    true -> [fn, al_car(pr), al_car(rr), al_nth(3, Ty)];
                                    false -> [fn, al_car(pr), al_car(rr)]
                                end, al_cdr(rr))]
                            );
                            false -> case ((Hs =:= "struct") andalso (N =:= 2) andalso is_atom(al_car(Args))) of
                                true -> xan_let_ok(
                                    (sr(xan_norm_type_expr(al_car(Args), Tmap, Amap, nil, Visiting, NormMap)))(),
                                    [true | al_cons([struct, xan_strip_nom(al_car(sr))], al_cdr(sr))]
                                );
                                false -> case maps:is_key(Hd, Amap) of
                                    true -> xan_let_ok(
                                        (nm1(xan_norm_one_alias(Hd, Tmap, Amap, Visiting, NormMap)))(ar(xan_norm_type_expr_list(Args, Tmap, Amap, TpSet, Visiting, nm1, nil)), inst(xan_alias_instantiate(Hd, maps:get(Hd, al_cdr(ar), nil), al_car(ar)))),
                                        [true | al_cons(inst, al_cdr(ar))]
                                    );
                                    false -> xan_let_ok(
                                        (ar(xan_norm_type_expr_list(Args, Tmap, Amap, TpSet, Visiting, NormMap, nil)))(),
                                        [true | al_cons(al_cons(Hd, al_car(ar)), al_cdr(ar))]
                                    )
                                end
                            end
                        end
                    end
                end
            end;
            false -> [true | al_cons(Ty, NormMap)]
        end
    end.

%% Normalize one type alias via memoized DFS, rejecting direct, mutual, parameterized, and nested cycles.
xan_norm_one_alias(An, Tmap, Amap, Visiting, NormMap) ->
    case maps:is_key(An, Visiting) of
        true -> al_cons(nil, ("Cyclic type alias involving '" ++ al_str(An) ++ "'"));
        false -> case maps:is_key(An, NormMap) of
            true -> al_cons(true, NormMap);
            false -> Arec = maps:get(An, Amap, nil),
            Tps = al_at(Arec, 0),
            Target = al_at(Arec, 1),
            TpSet = xan_mod_bind_syms(Tps, #{}),
            xan_let_ok(
                (er(xan_norm_type_expr(Target, Tmap, Amap, TpSet, al_put(Visiting, An, true), NormMap)))(),
                begin
                    Ntgt = al_car(er),
                    Nm1 = al_cdr(er),
                    case (not al_truthy(xan_type_size_ok_p(Ntgt))) of
                        true -> al_cons(nil, ("Type alias expansion size limit exceeded for '" ++ al_str(An) ++ "'"));
                        false -> case (not al_truthy(xan_type_expr_expanded_p(Ntgt, Tmap, TpSet, TpSet, true))) of
                            true -> al_cons(nil, ("Invalid expanded target type in type alias '" ++ al_str(An) ++ "': " ++ al_str(Ntgt)));
                            false -> al_cons(true, al_put(Nm1, An, al_vec([Tps, Ntgt])))
                        end
                    end
                end
            )
        end
    end.

%% Verify syntactic well-formedness and arity of every declared type alias target before DAG normalization.
xan_check_alias_targets(Anames, Tmap, Amap) ->
    case (Anames =:= nil orelse Anames =:= []) of
        true -> [true];
        false ->
            An = al_car(Anames),
            Arec = maps:get(An, Amap, nil),
            Tps = al_at(Arec, 0),
            Target = al_at(Arec, 1),
            TpSet = xan_mod_bind_syms(Tps, #{}),
            case (not al_truthy(xan_type_expr_p(Target, Tmap, TpSet, TpSet, true))) of
                true -> al_cons(nil, ("Invalid target type in type alias '" ++ al_str(An) ++ "': " ++ al_str(Target)));
                false -> xan_check_alias_targets(al_cdr(Anames), Tmap, Amap)
            end
    end.

%% Normalize all declared type aliases into an alias-free DAG map, rejecting any cycle.
xan_norm_all_aliases(Anames, Tmap, Amap, NormMap) ->
    case (Anames =:= nil orelse Anames =:= []) of
        true -> al_cons(true, NormMap);
        false ->
            xan_let_ok(
                (nm1(xan_norm_one_alias(al_car(Anames), Tmap, Amap, #{}, NormMap)))(),
                xan_norm_all_aliases(al_cdr(Anames), Tmap, Amap, nm1)
            )
    end.

%% Validate all type alias targets, reject all cycles, and return the normalized alias-expansion map.
xan_validate_and_norm_aliases(Anames, Tmap, Amap) ->
    case (Anames =:= nil orelse Anames =:= []) of
        true -> al_cons(true, #{});
        false ->
            xan_let_ok(
                (a__chk(xan_check_alias_targets(Anames, Tmap, Amap)))(),
                xan_norm_all_aliases(Anames, Tmap, Amap, #{})
            )
    end.

%% Expand normalized type aliases across a list of type expressions.
xan_expand_type_list(Xs, NormAmap, TpSet, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xan_let_ok(
                (r(xan_expand_type(al_car(Xs), NormAmap, TpSet)))(),
                xan_expand_type_list(al_cdr(Xs), NormAmap, TpSet, al_cons(r, Acc))
            )
    end.

%% Expand all normalized type aliases in a type expression with capture-avoiding substitution and size cap.
xan_expand_type(Ty, NormAmap, TpSet) ->
    case is_atom(Ty) of
        true -> case ((not (TpSet =:= nil orelse TpSet =:= [])) andalso maps:is_key(Ty, TpSet)) of
            true -> al_cons(true, Ty);
            false -> case maps:is_key(Ty, NormAmap) of
                true -> xan_alias_nullary(Ty, maps:get(Ty, NormAmap, nil));
                false -> al_cons(true, Ty)
            end
        end;
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
            al_truthy(xan_proper_list_p(Ty)) andalso
            is_atom(al_car(Ty))) of
            true -> Hd = al_car(Ty),
            Hs = string:lowercase(al_str(Hd)),
            Args = al_cdr(Ty),
            N = xan_proper_list_len(Ty),
            case (Hd =:= '__xan_nom') of
                true -> al_cons(true, Ty);
                false -> case (Hd =:= quote) of
                    true -> al_cons(true, Ty);
                    false -> case ((Hs =:= "?") andalso (N =:= 2)) of
                        true -> xan_let_ok(
                            (ir(xan_expand_type(al_car(Args), NormAmap, TpSet)))(),
                            al_cons(true, xan_collapse_opt_type(ir))
                        );
                        false -> case ((Hs =:= "or") andalso (N >= 3)) of
                            true -> xan_let_ok(
                                (eargs(xan_expand_type_list(Args, NormAmap, TpSet, nil)))(nr(xan_normalize_or_type(eargs))),
                                al_cons(true, nr)
                            );
                            false -> case ((Hs =:= "fn") andalso
                                ((N =:= 3) orelse (N =:= 4)) andalso
                                al_truthy(xan_proper_list_p(al_car(Args)))) of
                                true -> xan_let_ok(
                                    (pr(xan_expand_type_list(al_car(Args), NormAmap, TpSet, nil)))(rr(xan_expand_type(al_car(al_cdr(Args)), NormAmap, TpSet))),
                                    al_cons(true, case (N =:= 4) of
                                        true -> [fn, pr, rr, al_nth(3, Ty)];
                                        false -> [fn, pr, rr]
                                    end)
                                );
                                false -> case ((Hs =:= "struct") andalso (N =:= 2) andalso is_atom(al_car(Args))) of
                                    true -> xan_let_ok(
                                        (sr(xan_expand_type(al_car(Args), NormAmap, nil)))(),
                                        [true | [struct, xan_strip_nom(sr)]]
                                    );
                                    false -> case maps:is_key(Hd, NormAmap) of
                                        true -> xan_let_ok(
                                            (exp_args(xan_expand_type_list(Args, NormAmap, TpSet, nil)))(),
                                            xan_alias_instantiate(Hd, maps:get(Hd, NormAmap, nil), 'exp-args')
                                        );
                                        false -> xan_let_ok(
                                            (exp_args(xan_expand_type_list(Args, NormAmap, TpSet, nil)))(),
                                            [true | al_cons(Hd, 'exp-args')]
                                        )
                                    end
                                end
                            end
                        end
                    end
                end
            end;
            false -> al_cons(true, Ty)
        end
    end.

%% Return true if a type expression is a length-indexed vector form such as (i64-vec N), (!u8-vec N) or (vec T N).
%% The index is today's literal or, since Wave-T12, a length VARIABLE bound by the enclosing generic header.
xan_tylen_indexed_p(Ty, TpSet) ->
    case (is_list(Ty) andalso Ty =/= []) of
        true ->
            case al_truthy(xan_proper_list_p(Ty)) of
                true ->
                    case is_atom(al_car(Ty)) of
                        true ->
                            begin
                                Bs = xan_unbang_type_str(al_car(Ty)),
                                N = xan_proper_list_len(al_cdr(Ty)),
                                case case (Bs =:= "vec") of
                                    true ->
                                        case (N =:= 2) of true -> xan_t12_tylen_slot_p(al_nth(2, Ty), TpSet); false -> nil end;
                                    false -> nil
                                end of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        case al_truthy(xan_packed_vec_base_p(Bs)) of
                                            true ->
                                                case (N =:= 1) of true -> xan_t12_tylen_slot_p(al_car(al_cdr(Ty)), TpSet); false -> nil end;
                                            false -> nil
                                        end
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Walk every cons cell of a type expression looking for a length index the verifier would not discharge.
xan_tylen_free_loop(Stk, TpSet) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(E) andalso E =/= [])) of
                true -> xan_tylen_free_loop(Rem, TpSet);
                false -> case ((al_car(E) =:= '__xan_ref') andalso al_pairp(al_cdr(E))) of
                    true -> xan_tylen_free_loop(al_cons(al_car(al_cdr(E)), Rem), TpSet);
                    false -> case al_truthy(xan_tylen_indexed_p(E, TpSet)) of
                        true -> nil;
                        false -> xan_tylen_free_loop([al_car(E) | al_cons(al_cdr(E), Rem)], TpSet)
                    end
                end
            end
    end.

%% Recognize a length index whose base carries no modelled length builtin, which today is exactly the float-lane
%% packed vectors (`(f64-vec N)`, `(f32-vec N)`, and their `!`-unique spellings). The verifier models no float lanes,
%% so such an index can never become a checked obligation and must fail closed instead of passing vacuously.
%% A SYMBOLIC index on a float lane is a well-formed annotation that simply contributes nothing (Wave-T12 #5),
%% so only a LITERAL index on an unmodelled lane keeps today's hard rejection and its exact message.
xan_tylen_unmodelled_p(Ty, TpSet) ->
    case al_truthy(xan_tylen_indexed_p(Ty, TpSet)) of
        true ->
            case al_truthy(xan_t12_tylen_literal_index_p(Ty)) of
                true ->
                    al_null(xan_tylen_len_op(xan_unbang_type_str(al_car(Ty))));
                false -> nil
            end;
        false -> nil
    end.

%% Walk every cons cell of a type expression looking for a length index on unmodelled float lanes, so the rejection
%% names its real cause instead of the generic unchecked-index message.
xan_tylen_unmodelled_loop(Stk, TpSet) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(E) andalso E =/= [])) of
                true -> xan_tylen_unmodelled_loop(Rem, TpSet);
                false -> case ((al_car(E) =:= '__xan_ref') andalso al_pairp(al_cdr(E))) of
                    true -> xan_tylen_unmodelled_loop(al_cons(al_car(al_cdr(E)), Rem), TpSet);
                    false -> case al_truthy(xan_tylen_unmodelled_p(E, TpSet)) of
                        true -> true;
                        false -> xan_tylen_unmodelled_loop([al_car(E) | al_cons(al_cdr(E), Rem)], TpSet)
                    end
                end
            end
    end.

%% True when a type expression nowhere carries a length index the verifier cannot model.
xan_tylen_modelled_ok_p(Ty, TpSet) ->
    al_null(xan_tylen_unmodelled_loop([Ty], TpSet)).

%% Enforce that a length index appears only where the verifier turns it into a checked obligation: the top level of
%% a parameter type (implicit requires) or of a def return type (implicit ensures), and only on a base whose length
%% the verifier models. Everywhere else it fails closed, so no field, variant, binder, nested annotation or
%% unmodelled float lane can assert a length nothing proves. In an effectful signature the index is inert:
%% effectful bodies raise no VCs and pure code cannot call them, so nothing assumes it.
xan_tylen_pos_ok_p(Ty, AllowTop, TpSet) ->
    case (al_truthy(AllowTop) andalso
        al_truthy(xan_tylen_indexed_p(Ty, TpSet)) andalso
        (not al_truthy(xan_tylen_unmodelled_p(Ty, TpSet)))) of
        true -> xan_tylen_free_loop([al_cdr(Ty)], TpSet);
        false -> xan_tylen_free_loop([Ty], TpSet)
    end.

%% Admit an expanded type only if every length index is on a modelled base and sits where the caller discharges it.
% local
xan_check_tylen_exp(Exp, Ctx, AllowLen, TpSet) ->
    case (not al_truthy(xan_tylen_modelled_ok_p(Exp, TpSet))) of
        true -> al_cons(nil, ("Unmodelled float-lane length index in " ++ Ctx ++ ": " ++ al_str(Exp)));
        false -> case (not al_truthy(xan_tylen_pos_ok_p(Exp, AllowLen, TpSet))) of
            true -> al_cons(nil, ("Unchecked vector length index in " ++ Ctx ++ ": " ++ al_str(Exp)));
            false -> al_cons(true, Exp)
        end
    end.

%% Validate a raw value-position type expression (forbidding top-level (values ...)), expand aliases, and re-validate,
%% admitting a top-level length index only where the caller discharges it.
xan_resolve_type_expr_in(Ty, Tmap, NormAmap, TpSet, EpSet, Ctx, AllowLen) ->
    case (not al_truthy(xan_type_expr_p(Ty, Tmap, TpSet, EpSet, nil))) of
        true ->
            Diag = xan_t21c_diagnose_bad_vec_len(Ty, TpSet),
            al_cons(nil, case (not (Diag =:= nil orelse Diag =:= [])) of
    true -> Diag;
    false -> ("Invalid type in " ++ Ctx ++ ": " ++ al_str(Ty))
end);
        false ->
            xan_let_ok(
                (a__rf(xan_t12_check_refine_pos_in(Ty, Tmap, NormAmap, TpSet, Ctx, AllowLen)))(exp(xan_t12_expand_type(Ty, Tmap, NormAmap, TpSet, AllowLen))),
                case (not al_truthy(xan_type_expr_expanded_p(exp, Tmap, TpSet, EpSet, nil))) of
                    true -> al_cons(nil, ("Invalid expanded type in " ++ Ctx ++ ": " ++ al_str(exp)));
                    false -> xan_check_tylen_exp(exp, Ctx, AllowLen, TpSet)
                end
            )
    end.

%% Validate a value-position type expression, rejecting every length index because nothing discharges it here.
xan_resolve_type_expr(Ty, Tmap, NormAmap, TpSet, EpSet, Ctx) ->
    xan_resolve_type_expr_in(Ty, Tmap, NormAmap, TpSet, EpSet, Ctx, nil).

%% Validate a function parameter type, where a top-level length index becomes an implicit requires.
xan_resolve_param_type_expr(Ty, Tmap, NormAmap, TpSet, EpSet, Ctx) ->
    xan_resolve_type_expr_in(Ty, Tmap, NormAmap, TpSet, EpSet, Ctx, true).

%% Validate a raw return-position type expression (permitting top-level (values ...)), expand aliases, and re-validate,
%% admitting a top-level length index only where the caller discharges it.
xan_resolve_ret_type_expr_in(Ty, Tmap, NormAmap, TpSet, EpSet, Ctx, AllowLen) ->
    case (not al_truthy(xan_type_expr_p(Ty, Tmap, TpSet, EpSet, true))) of
        true ->
            Diag = xan_t21c_diagnose_bad_vec_len(Ty, TpSet),
            al_cons(nil, case (not (Diag =:= nil orelse Diag =:= [])) of
    true -> Diag;
    false -> ("Invalid return type in " ++ Ctx ++ ": " ++ al_str(Ty))
end);
        false ->
            xan_let_ok(
                (a__rf(xan_t12_check_refine_pos_in(Ty, Tmap, NormAmap, TpSet, Ctx, AllowLen)))(exp(xan_t12_expand_type(Ty, Tmap, NormAmap, TpSet, AllowLen))),
                case (not al_truthy(xan_type_expr_expanded_p(exp, Tmap, TpSet, EpSet, true))) of
                    true -> al_cons(nil, ("Invalid expanded return type in " ++ Ctx ++ ": " ++ al_str(exp)));
                    false -> xan_check_tylen_exp(exp, Ctx, AllowLen, TpSet)
                end
            )
    end.

%% Validate a return-position type expression, rejecting every length index because nothing discharges it here.
xan_resolve_ret_type_expr(Ty, Tmap, NormAmap, TpSet, EpSet, Ctx) ->
    xan_resolve_ret_type_expr_in(Ty, Tmap, NormAmap, TpSet, EpSet, Ctx, nil).

%% Validate a def/defun return type, where a top-level length index becomes an implicit ensures on result.
xan_resolve_def_ret_type_expr(Ty, Tmap, NormAmap, TpSet, EpSet, Ctx) ->
    xan_resolve_ret_type_expr_in(Ty, Tmap, NormAmap, TpSet, EpSet, Ctx, true).

%% Verify that a list of binder/parameter/type-param symbols contains only valid, non-duplicate identifiers.
xan_check_unique_syms(Syms, Seen, Ctx) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> [true];
        false ->
            S = al_car(Syms),
            case ((not is_atom(S)) orelse (S =:= nil orelse S =:= []) orelse (S =:= true)) of
                true -> al_cons(nil, ("Invalid binder in " ++ Ctx ++ ": " ++ al_str(S)));
                false -> case maps:is_key(S, Seen) of
                    true -> al_cons(nil, ("Duplicate binder '" ++ al_str(S) ++ "' in " ++ Ctx));
                    false -> xan_check_unique_syms(al_cdr(Syms), al_put(Seen, S, true), Ctx)
                end
            end
    end.

%% Parse and validate (name type) field specifications for a struct or ADT variant, expanding type aliases.
xan_parse_field_specs(Fs, Tmap, NormAmap, TpSet, Ctx, Seen, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            F = al_car(Fs),
            case (not ((is_list(F) andalso F =/= []) andalso
                (xan_proper_list_len(F) =:= 2) andalso
                al_truthy(xan_name_sym_p(al_car(F))))) of
                true -> xan_err_cat("Malformed field spec in ", Ctx);
                false ->
                    Fnm = al_car(F),
                    Fty = al_car(al_cdr(F)),
                    case maps:is_key(Fnm, Seen) of
                        true -> al_cons(nil, ("Duplicate field '" ++ al_str(Fnm) ++ "' in " ++ Ctx));
                        false ->
                            xan_let_ok(
                                (ef(xan_t12_resolve_field_type(Fty, Tmap, NormAmap, TpSet, Ctx)))(),
                                xan_parse_field_specs(
                                    al_cdr(Fs),
                                    Tmap,
                                    NormAmap,
                                    TpSet,
                                    Ctx,
                                    al_put(Seen, Fnm, true),
                                    al_cons(al_cons(Fnm, ef), Acc)
                                )
                            )
                    end
            end
    end.

%% Parse ADT variant declarations, checking uniqueness, builtin shadowing, and alias-expanded field types.
xan_parse_data_variants(Dname, Vs, Tmap, NormAmap, TpSet, Vmap, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> [true | al_cons(lists:reverse(Acc), Vmap)];
        false ->
            V = al_car(Vs),
            case al_truthy(xan_name_sym_p(V)) of
                true -> case al_truthy(xan_reserved_op_p(V)) of
                    true -> al_cons(nil, ("Data variant cannot shadow builtin '" ++ al_str(V) ++ "'"));
                    false -> case maps:is_key(V, Vmap) of
                        true -> al_cons(nil, ("Duplicate data variant '" ++ al_str(V) ++ "'"));
                        false -> Vrec = al_vec([Dname, V, nil]),
                        xan_parse_data_variants(
                            Dname,
                            al_cdr(Vs),
                            Tmap,
                            NormAmap,
                            TpSet,
                            al_put(Vmap, V, Vrec),
                            al_cons([V], Acc)
                        )
                    end
                end;
                false -> case ((is_list(V) andalso V =/= []) andalso
                    al_truthy(xan_proper_list_p(V)) andalso
                    is_atom(al_car(V)) andalso
                    (not al_null(al_car(V))) andalso
                    (not (al_car(V) =:= true))) of
                    true -> Vn = al_car(V),
                    case al_truthy(xan_reserved_op_p(Vn)) of
                        true -> al_cons(nil, ("Data variant cannot shadow builtin '" ++ al_str(Vn) ++ "'"));
                        false -> case maps:is_key(Vn, Vmap) of
                            true -> al_cons(nil, ("Duplicate data variant '" ++ al_str(Vn) ++ "'"));
                            false -> xan_let_ok(
                                (fr(xan_parse_field_specs(al_cdr(V), Tmap, NormAmap, TpSet, ("variant " ++ al_str(Vn)), #{}, nil)))(),
                                begin
                                    Vrec_1 = al_vec([Dname, Vn, fr]),
                                    xan_parse_data_variants(
                                        Dname,
                                        al_cdr(Vs),
                                        Tmap,
                                        NormAmap,
                                        TpSet,
                                        al_put(Vmap, Vn, Vrec_1),
                                        al_cons(al_cons(Vn, fr), Acc)
                                    )
                                end
                            )
                        end
                    end;
                    false -> xan_err_cat("Malformed variant in data ", al_str(Dname))
                end
            end
    end.

%% Detect cyclic struct definitions (struct A -> struct B -> struct A), respecting bound type parameters and __xan_nom refs.
xan_type_struct_refs(Ty, Smap, TpSet, Acc) ->
    case is_atom(Ty) of
        true -> case (((TpSet =:= nil orelse TpSet =:= []) orelse (not maps:is_key(Ty, TpSet))) andalso
            maps:is_key(Ty, Smap)) of
            true -> al_cons(Ty, Acc);
            false -> Acc
        end;
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso al_truthy(xan_proper_list_p(Ty))) of
            true -> Hd = al_car(Ty),
            case (Hd =:= '__xan_ref') of
                true -> xan_type_struct_refs(xan_t12_fty_base(Ty), Smap, TpSet, Acc);
                false -> case (is_atom(Hd) andalso ((Hd =:= '__xan_nom') orelse (string:lowercase(al_str(Hd)) =:= "struct"))) of
                    true -> xan_type_struct_refs_list(al_cdr(Ty), Smap, nil, Acc);
                    false -> case (is_atom(Hd) andalso
                        (string:lowercase(al_str(Hd)) =:= "fn") andalso
                        ((xan_proper_list_len(Ty) =:= 3) orelse (xan_proper_list_len(Ty) =:= 4)) andalso
                        al_truthy(xan_proper_list_p(al_car(al_cdr(Ty))))) of
                        true -> xan_type_struct_refs(
                            al_nth(2, Ty),
                            Smap,
                            TpSet,
                            xan_type_struct_refs_list(al_car(al_cdr(Ty)), Smap, TpSet, Acc)
                        );
                        false -> Acc1 = case (is_atom(Hd) andalso maps:is_key(Hd, Smap)) of
                            true -> al_cons(Hd, Acc);
                            false -> Acc
                        end,
                        xan_type_struct_refs_list(al_cdr(Ty), Smap, TpSet, Acc1)
                    end
                end
            end;
            false -> Acc
        end
    end.

%% Collect struct names referenced across a list of type expressions for cycle detection.
xan_type_struct_refs_list(Xs, Smap, TpSet, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            xan_type_struct_refs_list(
                al_cdr(Xs),
                Smap,
                TpSet,
                xan_type_struct_refs(al_car(Xs), Smap, TpSet, Acc)
            )
    end.

%% Collect all struct names referenced in a struct's field types.
xan_struct_fields_refs(Fields, Smap, TpSet, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Acc;
        false ->
            xan_struct_fields_refs(
                al_cdr(Fields),
                Smap,
                TpSet,
                xan_type_struct_refs(al_cdr(al_car(Fields)), Smap, TpSet, Acc)
            )
    end.

%% DFS cycle detector rejecting mutually recursive or self-referential struct definitions.
xan_check_struct_cycle_dfs(Sn, Smap, Visiting, Visited) ->
    case maps:is_key(Sn, Visiting) of
        true -> al_cons(nil, ("Cyclic struct definition involving '" ++ al_str(Sn) ++ "'"));
        false -> case maps:is_key(Sn, Visited) of
            true -> al_cons(true, Visited);
            false -> Srec = maps:get(Sn, Smap, nil),
            TpSet = xan_mod_bind_syms(al_at(Srec, 0), #{}),
            Refs = xan_struct_fields_refs(al_at(Srec, 1), Smap, TpSet, nil),
            xan_check_struct_cycle_refs(Refs, Smap, al_put(Visiting, Sn, true), Visited, Sn)
        end
    end.

%% Traverse outgoing struct-type reference edges during struct cycle DFS.
xan_check_struct_cycle_refs(Refs, Smap, Visiting, Visited, Cur) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> al_cons(true, al_put(Visited, Cur, true));
        false ->
            xan_let_ok(
                (r(xan_check_struct_cycle_dfs(al_car(Refs), Smap, Visiting, Visited)))(),
                xan_check_struct_cycle_refs(al_cdr(Refs), Smap, Visiting, r, Cur)
            )
    end.

%% Verify that no struct definition in the program participates in a value-type cycle.
xan_check_all_struct_cycles(Snames, Smap, Visited) ->
    case (Snames =:= nil orelse Snames =:= []) of
        true -> [true];
        false ->
            xan_let_ok(
                (r(xan_check_struct_cycle_dfs(al_car(Snames), Smap, #{}, Visited)))(),
                xan_check_all_struct_cycles(al_cdr(Snames), Smap, r)
            )
    end.

%% Parse a single trailing &rest parameter (bare xs, typed (xs (list T)), or refined (xs (list T) pred)) for def/defun.
xan_parse_rest_param(Tail, Tmap, NormAmap, TpSet, EpSet, Ctx, Seen, Names, Types, HasT, Reqs) ->
    case ((Tail =:= nil orelse Tail =:= []) orelse
        (not (is_list(Tail) andalso Tail =/= [])) orelse
        (not al_null(al_cdr(Tail)))) of
        true -> al_cons(nil, ("Malformed &rest parameter in " ++ Ctx ++ ": expected exactly one trailing parameter"));
        false ->
            P = al_car(Tail),
            case is_atom(P) of
                true -> case ((P =:= nil orelse P =:= []) orelse (P =:= true) orelse al_truthy(xan_rest_kw_p(P))) of
                    true -> xan_err_cat("Invalid &rest parameter name in ", Ctx);
                    false -> case maps:is_key(P, Seen) of
                        true -> al_cons(nil, ("Duplicate parameter '" ++ al_str(P) ++ "' in " ++ Ctx));
                        false -> al_cons(true, al_vec([
    lists:reverse(al_cons(P, Names)),
    lists:reverse(al_cons(nil, Types)),
    HasT,
    lists:reverse(Reqs),
    true
]))
                    end
                end;
                false -> case ((is_list(P) andalso P =/= []) andalso
                    ((xan_proper_list_len(P) =:= 2) orelse (xan_proper_list_len(P) =:= 3)) andalso
                    al_truthy(xan_name_sym_p(al_car(P))) andalso
                    (not al_truthy(xan_rest_kw_p(al_car(P))))) of
                    true -> Pn = al_car(P),
                    Pt = al_car(al_cdr(P)),
                    case maps:is_key(Pn, Seen) of
                        true -> al_cons(nil, ("Duplicate parameter '" ++ al_str(Pn) ++ "' in " ++ Ctx));
                        false ->
                            xan_let_ok(
                                (ept(xan_resolve_type_expr(Pt, Tmap, NormAmap, TpSet, EpSet, Ctx)))(),
                                case (not al_truthy(xan_rest_type_valid_p(ept))) of
                                    true -> al_cons(nil, ("Invalid &rest parameter type for '" ++ al_str(Pn) ++ "' in " ++ Ctx ++ ": expected list or (list T), got " ++ al_str(ept)));
                                    false ->
                                        Nreqs = case (xan_proper_list_len(P) =:= 3) of
                                            true -> al_cons(al_nth(2, P), Reqs);
                                            false -> Reqs
                                        end,
                                        al_cons(true, al_vec([
                                    lists:reverse(al_cons(Pn, Names)),
                                    lists:reverse(al_cons(ept, Types)),
                                    true,
                                    lists:reverse(Nreqs),
                                    true
                                ]))
                                end
                            )
                    end;
                    false -> xan_err_cat("Malformed &rest parameter spec in ", Ctx)
                end
            end
    end.

%% Parse parameters (with optional inline type, inline refinement, and trailing &rest), expanding type aliases.
%% Returns (cons t (vec pnames ptypes has-typed inline-reqs has-rest))
xan_parse_params(Ps, Tmap, NormAmap, TpSet, EpSet, Ctx, Seen, Names, Types, HasT, Reqs) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(true, al_vec([lists:reverse(Names), lists:reverse(Types), HasT, lists:reverse(Reqs), nil]));
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> xan_err_cat("Malformed parameter list in ", Ctx);
            false -> P = al_car(Ps),
            case al_truthy(xan_rest_kw_p(P)) of
                true -> xan_parse_rest_param(al_cdr(Ps), Tmap, NormAmap, TpSet, EpSet, Ctx, Seen, Names, Types, HasT, Reqs);
                false -> case is_atom(P) of
                    true -> case ((P =:= nil orelse P =:= []) orelse (P =:= true)) of
                        true -> xan_err_cat("Invalid parameter name in ", Ctx);
                        false -> case maps:is_key(P, Seen) of
                            true -> al_cons(nil, ("Duplicate parameter '" ++ al_str(P) ++ "' in " ++ Ctx));
                            false -> xan_parse_params(
                                al_cdr(Ps),
                                Tmap,
                                NormAmap,
                                TpSet,
                                EpSet,
                                Ctx,
                                al_put(Seen, P, true),
                                al_cons(P, Names),
                                al_cons(nil, Types),
                                HasT,
                                Reqs
                            )
                        end
                    end;
                    false -> case ((is_list(P) andalso P =/= []) andalso
                        ((xan_proper_list_len(P) =:= 2) orelse (xan_proper_list_len(P) =:= 3)) andalso
                        al_truthy(xan_name_sym_p(al_car(P))) andalso
                        (not al_truthy(xan_rest_kw_p(al_car(P))))) of
                        true -> Pn = al_car(P),
                        Pt = al_car(al_cdr(P)),
                        case maps:is_key(Pn, Seen) of
                            true -> al_cons(nil, ("Duplicate parameter '" ++ al_str(Pn) ++ "' in " ++ Ctx));
                            false ->
                                xan_let_ok(
                                    (ept(xan_resolve_param_type_expr(Pt, Tmap, NormAmap, TpSet, EpSet, Ctx)))(),
                                    begin
                                        Nreqs = case (xan_proper_list_len(P) =:= 3) of
                                            true -> al_cons(al_nth(2, P), Reqs);
                                            false -> Reqs
                                        end,
                                        xan_parse_params(
                                            al_cdr(Ps),
                                            Tmap,
                                            NormAmap,
                                            TpSet,
                                            EpSet,
                                            Ctx,
                                            al_put(Seen, Pn, true),
                                            al_cons(Pn, Names),
                                            al_cons(ept, Types),
                                            true,
                                            Nreqs
                                        )
                                    end
                                )
                        end;
                        false -> xan_err_cat("Malformed parameter spec in ", Ctx)
                    end
                end
            end
        end
    end.

%% Resolve annotations now, retaining them on binders for the symbolic RHS check.
xan_norm_let_binds(Binds, Tmap, NormAmap, TpSet, EpSet, Ctx, Acc) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not (is_list(Binds) andalso Binds =/= [])) of
            true -> xan_err_cat("Malformed let bindings in ", Ctx);
            false -> B = al_car(Binds),
            Lp = case ((is_list(B) andalso B =/= []) andalso (xan_proper_list_len(B) =:= 2)) of
                true -> xan_let_lhs_parts(al_car(B));
                false -> nil
            end,
            case (Lp =:= nil orelse Lp =:= []) of
                true -> xan_err_cat("Malformed let binding in ", Ctx);
                false ->
                    xan_let_ok(
                        (nlhs(
                            case is_atom(al_car(B)) of
                                true -> al_cons(true, al_car(Lp));
                                false ->
                                    xan_let_ok(
                                        (ty(xan_resolve_type_expr(al_cdr(Lp), Tmap, NormAmap, TpSet, EpSet, Ctx)))(),
                                        [true | [al_car(Lp), ty]]
                                    )
                            end
                        ))(nrhs(xan_norm_let_expr(al_car(al_cdr(B)), Tmap, NormAmap, TpSet, EpSet, Ctx))),
                        xan_norm_let_binds(al_cdr(Binds), Tmap, NormAmap, TpSet, EpSet, Ctx, al_cons([nlhs, nrhs], Acc))
                    )
            end
        end
    end.

%% Resolve annotations on typed let/let*/par-let bindings across a list of expressions.
xan_norm_let_list(Xs, Tmap, NormAmap, TpSet, EpSet, Ctx, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xan_let_ok(
                (r(xan_norm_let_expr(al_car(Xs), Tmap, NormAmap, TpSet, EpSet, Ctx)))(),
                xan_norm_let_list(al_cdr(Xs), Tmap, NormAmap, TpSet, EpSet, Ctx, al_cons(r, Acc))
            )
    end.

%% Resolve annotations on typed let bindings inside cond clauses.
xan_norm_let_cond(Cls, Tmap, NormAmap, TpSet, EpSet, Ctx, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xan_proper_list_p(Cl))) of
                true ->
                    xan_let_ok(
                        (r(xan_norm_let_list(Cl, Tmap, NormAmap, TpSet, EpSet, Ctx, nil)))(),
                        xan_norm_let_cond(al_cdr(Cls), Tmap, NormAmap, TpSet, EpSet, Ctx, al_cons(r, Acc))
                    );
                false -> xan_norm_let_cond(al_cdr(Cls), Tmap, NormAmap, TpSet, EpSet, Ctx, al_cons(Cl, Acc))
            end
    end.

%% Resolve annotations on typed let bindings inside case clause bodies while preserving literal keys.
xan_norm_let_case(Cls, Tmap, NormAmap, TpSet, EpSet, Ctx, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xan_proper_list_p(Cl)) andalso
                al_pairp(al_cdr(Cl))) of
                true ->
                    xan_let_ok(
                        (r(xan_norm_let_list(al_cdr(Cl), Tmap, NormAmap, TpSet, EpSet, Ctx, nil)))(),
                        xan_norm_let_case(
                            al_cdr(Cls),
                            Tmap,
                            NormAmap,
                            TpSet,
                            EpSet,
                            Ctx,
                            al_cons(al_cons(al_car(Cl), r), Acc)
                        )
                    );
                false -> xan_norm_let_case(al_cdr(Cls), Tmap, NormAmap, TpSet, EpSet, Ctx, al_cons(Cl, Acc))
            end
    end.

%% Resolve annotations on typed let bindings inside match :when guards and clause bodies while preserving patterns.
xan_norm_let_match(Cls, Tmap, NormAmap, TpSet, EpSet, Ctx, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Cl = al_car(Cls),
            Sr = xan_split_match_clause(Cl),
            case al_null(al_at(Sr, 0)) of
                true -> xan_norm_let_match(al_cdr(Cls), Tmap, NormAmap, TpSet, EpSet, Ctx, al_cons(Cl, Acc));
                false ->
                    xan_let_ok(
                        (ng(
                            case al_truthy(al_at(Sr, 2)) of
                                true -> xan_norm_let_expr(al_at(Sr, 3), Tmap, NormAmap, TpSet, EpSet, Ctx);
                                false -> [true]
                            end
                        ))(nb(xan_norm_let_list(al_at(Sr, 4), Tmap, NormAmap, TpSet, EpSet, Ctx, nil))),
                        begin
                            Ncl = case al_truthy(al_at(Sr, 2)) of
                                true -> [al_at(Sr, 1) | [':when' | al_cons(ng, nb)]];
                                false -> al_cons(al_at(Sr, 1), nb)
                            end,
                            xan_norm_let_match(al_cdr(Cls), Tmap, NormAmap, TpSet, EpSet, Ctx, al_cons(Ncl, Acc))
                        end
                    )
            end
    end.

%% Recursively resolve typed let/let*/par-let binding annotations in an expression, skipping quotes/patterns.
xan_norm_let_expr(Expr, Tmap, NormAmap, TpSet, EpSet, Ctx) ->
    case (not ((is_list(Expr) andalso Expr =/= []) andalso al_truthy(xan_proper_list_p(Expr)))) of
        true -> al_cons(true, Expr);
        false ->
            Hd = al_car(Expr),
            Args = al_cdr(Expr),
            case (not is_atom(Hd)) of
                true -> xan_norm_let_list(Expr, Tmap, NormAmap, TpSet, EpSet, Ctx, nil);
                false -> case ((Hd =:= quote) orelse (Hd =:= '__xa_vec_lit') orelse (Hd =:= '__xan_float')) of
                    true -> al_cons(true, Expr);
                    false -> case (((Hd =:= 'let') orelse (Hd =:= 'par-let') orelse (Hd =:= 'let*')) andalso
                        (is_list(Args) andalso Args =/= [])) of
                        true -> xan_let_ok(
                            (nb(xan_norm_let_binds(al_car(Args), Tmap, NormAmap, TpSet, EpSet, Ctx, nil)))(nbody(xan_norm_let_list(al_cdr(Args), Tmap, NormAmap, TpSet, EpSet, Ctx, nil))),
                            [true | [Hd | al_cons(nb, nbody)]]
                        );
                        false -> case (((Hd =:= bind) orelse (Hd =:= 'mv-let')) andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            al_pairp(al_cdr(Args))) of
                            true -> xan_let_ok(
                                (np(xan_norm_let_expr(al_car(al_cdr(Args)), Tmap, NormAmap, TpSet, EpSet, Ctx)))(nbody(xan_norm_let_list(al_cdr(al_cdr(Args)), Tmap, NormAmap, TpSet, EpSet, Ctx, nil))),
                                [true | [Hd | [al_car(Args) | al_cons(np, nbody)]]]
                            );
                            false -> case ((Hd =:= 'cond') andalso (is_list(Args) andalso Args =/= [])) of
                                true -> xan_let_ok(
                                    (nc(xan_norm_let_cond(Args, Tmap, NormAmap, TpSet, EpSet, Ctx, nil)))(),
                                    [true | al_cons(Hd, nc)]
                                );
                                false -> case ((Hd =:= 'case') andalso (is_list(Args) andalso Args =/= [])) of
                                    true -> xan_let_ok(
                                        (ns(xan_norm_let_expr(al_car(Args), Tmap, NormAmap, TpSet, EpSet, Ctx)))(nc(xan_norm_let_case(al_cdr(Args), Tmap, NormAmap, TpSet, EpSet, Ctx, nil))),
                                        [true | [Hd | al_cons(ns, nc)]]
                                    );
                                    false -> case ((Hd =:= match) andalso (is_list(Args) andalso Args =/= [])) of
                                        true -> xan_let_ok(
                                            (ns(xan_norm_let_expr(al_car(Args), Tmap, NormAmap, TpSet, EpSet, Ctx)))(nc(xan_norm_let_match(al_cdr(Args), Tmap, NormAmap, TpSet, EpSet, Ctx, nil))),
                                            [true | [Hd | al_cons(ns, nc)]]
                                        );
                                        false -> case ((Hd =:= lambda) andalso (is_list(Args) andalso Args =/= [])) of
                                            true -> case (al_pairp(al_cdr(Args)) andalso
                                                al_truthy(xan_arrow_sym_p(al_car(al_cdr(Args)))) andalso
                                                al_pairp(al_cdr(al_cdr(Args)))) of
                                                true ->
                                                    xan_let_ok(
                                                        (nbody(xan_norm_let_list(al_cdr(al_cdr(al_cdr(Args))), Tmap, NormAmap, TpSet, EpSet, Ctx, nil)))(),
                                                        [true | [Hd | [al_car(Args) | [al_car(al_cdr(Args)) | al_cons(al_nth(2, Args), nbody)]]]]
                                                    );
                                                false ->
                                                    xan_let_ok(
                                                        (nbody(xan_norm_let_list(al_cdr(Args), Tmap, NormAmap, TpSet, EpSet, Ctx, nil)))(),
                                                        [true | [Hd | al_cons(al_car(Args), nbody)]]
                                                    )
                                            end;
                                            false -> xan_let_ok(
                                                (na(xan_norm_let_list(Args, Tmap, NormAmap, TpSet, EpSet, Ctx, nil)))(),
                                                [true | al_cons(Hd, na)]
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

%% Parse contract clauses (requires / ensures / decreases) before function body
xan_parse_clauses(Rest, Reqs, Ens, Decs) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_vec([lists:reverse(Reqs), lists:reverse(Ens), lists:reverse(Decs), nil]);
        false ->
            F = al_car(Rest),
            case ((is_list(F) andalso F =/= []) andalso
                al_truthy(xan_proper_list_p(F)) andalso
                is_atom(al_car(F))) of
                true ->
                    case (al_car(F) =:= requires) of
                        true -> xan_parse_clauses(al_cdr(Rest), xan_rev_append(al_cdr(F), Reqs), Ens, Decs);
                        false -> case (al_car(F) =:= ensures) of
                            true -> xan_parse_clauses(al_cdr(Rest), Reqs, xan_rev_append(al_cdr(F), Ens), Decs);
                            false -> case (al_car(F) =:= decreases) of
                                true -> xan_parse_clauses(al_cdr(Rest), Reqs, Ens, xan_rev_append(al_cdr(F), Decs));
                                false -> al_vec([lists:reverse(Reqs), lists:reverse(Ens), lists:reverse(Decs), Rest])
                            end
                        end
                    end;
                false -> al_vec([lists:reverse(Reqs), lists:reverse(Ens), lists:reverse(Decs), Rest])
            end
    end.

%% Explicit-stack mirror of the compiler's xa-ret-mentions-result-loop: does an unquoted `result` symbol occur
%% anywhere in a form, call heads included (quote and __xa_vec_lit subforms skipped)?
xan_cc_ret_mentions_result_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(E) of
                true -> case (string:lowercase(al_str(E)) =:= "result") of
                    true -> true;
                    false -> xan_cc_ret_mentions_result_loop(Rem)
                end;
                false -> case (is_list(E) andalso E =/= []) of
                    true -> Hd = al_car(E),
                    case (is_atom(Hd) andalso
                        ((string:lowercase(al_str(Hd)) =:= "quote") orelse (al_str(Hd) =:= "__xa_vec_lit"))) of
                        true -> xan_cc_ret_mentions_result_loop(Rem);
                        false -> xan_cc_ret_mentions_result_loop([al_car(E) | al_cons(al_cdr(E), Rem)])
                    end;
                    false -> xan_cc_ret_mentions_result_loop(Rem)
                end
            end
    end.

%% Mirror of the compiler's xa-ret-pred-head-p (second return-spec item starts with a refinement predicate).
xan_cc_ret_pred_head_p(P0) ->
    case (is_list(P0) andalso P0 =/= []) of
        true ->
            case is_atom(al_car(P0)) of
                true ->
                    begin
                        S = string:lowercase(al_str(al_car(P0))),
                        ((S =:= "=") orelse
                            (S =:= "<") orelse
                            (S =:= ">") orelse
                            (S =:= "<=") orelse
                            (S =:= ">=") orelse
                            (S =:= "fx=") orelse
                            (S =:= "fx<") orelse
                            (S =:= "fx>") orelse
                            (S =:= "fx<=") orelse
                            (S =:= "fx>=") orelse
                            (S =:= "f64=") orelse
                            (S =:= "f64<") orelse
                            (S =:= "f64>") orelse
                            (S =:= "and") orelse
                            (S =:= "or") orelse
                            (S =:= "not") orelse
                            (S =:= "eq") orelse
                            (S =:= "equal") orelse
                            (S =:= "null") orelse
                            (S =:= "pairp") orelse
                            (S =:= "vecp") orelse
                            (S =:= "pvecp") orelse
                            (S =:= "mapp") orelse
                            (S =:= "numberp") orelse
                            (S =:= "stringp") orelse
                            (S =:= "symbolp"))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Decide exactly like the compiler's return splitter whether `(T0 P0)` is a refinement (type T0 plus runtime
%% ensures P0), so no contract the compiler emits is dropped (e.g. `(list (fail result))`, V-03).
xan_cc_ret_split_p(Rawret, Tmap, TpSet, EpSet) ->
    case (not ((is_list(Rawret) andalso Rawret =/= []) andalso
        (xan_proper_list_len(Rawret) =:= 2) andalso
        al_pairp(al_car(al_cdr(Rawret))))) of
        true -> nil;
        false ->
            T0 = al_car(Rawret),
            P0 = al_car(al_cdr(Rawret)),
            Ment = case (not maps:is_key(result, TpSet)) of
                true ->
                    xan_cc_ret_mentions_result_loop([P0]);
                false -> nil
            end,
            case (not is_atom(T0)) of
                true -> true;
                false ->
                    Ts = string:lowercase(al_str(T0)),
                    case ((Ts =:= "values") orelse
                        (Ts =:= "fn") orelse
                        (Ts =:= "struct") orelse
                        (Ts =:= "?") orelse
                        (Ts =:= "or") orelse
                        (Ts =:= "tuple")) of
                        true -> nil;
                        false -> case ((not (Tmap =:= nil orelse Tmap =:= [])) andalso maps:is_key(T0, Tmap)) of
                            true -> case (xan_tmap_arity(Tmap, T0) > 0) of
                                true -> Ment;
                                false -> true
                            end;
                            false -> case ((Ts =:= "list") orelse
                                (Ts =:= "vec") orelse
                                (Ts =:= "pvec") orelse
                                (Ts =:= "!vec") orelse
                                (Ts =:= "future") orelse
                                (Ts =:= "pid")) of
                                true -> case ((not al_truthy(Ment)) andalso
                                    is_atom(al_car(P0)) andalso
                                    (string:lowercase(al_str(al_car(P0))) =:= "or") andalso
                                    al_truthy(xan_type_expr_p(P0, Tmap, TpSet, EpSet, nil))) of
                                    true -> nil;
                                    false ->
                                        case Ment of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                xan_cc_ret_pred_head_p(P0)
                                        end
                                end;
                                false -> case al_truthy(xan_packed_vec_base_p(xan_unbang_type_str(T0))) of
                                    true -> case Ment of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            xan_cc_ret_pred_head_p(P0)
                                    end;
                                    false -> true
                                end
                            end
                        end
                    end
            end
    end.

%% Build the implicit length invariant contributed by a length-indexed vector type, or nil when the type carries
%% no length or its element lanes are unmodelled floats (f32-vec/f64-vec stay fail-closed).
xan_tylen_fact(Ty, Subj) ->
    case (not ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xan_proper_list_p(Ty)) andalso
        is_atom(al_car(Ty)))) of
        true -> nil;
        false ->
            Hd = al_car(Ty),
            Bs = xan_unbang_type_str(Hd),
            N = xan_proper_list_len(al_cdr(Ty)),
            case ((Bs =:= "vec") andalso (N =:= 2) andalso al_truthy(xan_tylen_lit_p(al_nth(2, Ty)))) of
                true -> ['=', ['vec-len', Subj], al_nth(2, Ty)];
                false -> case (al_truthy(xan_packed_vec_base_p(Bs)) andalso
                    (N =:= 1) andalso
                    al_truthy(xan_tylen_lit_p(al_car(al_cdr(Ty))))) of
                    true -> Op = xan_tylen_len_op(Bs),
                    case (Op =:= nil orelse Op =:= []) of
                        true -> nil;
                        false -> ['=', [Op, Subj], al_car(al_cdr(Ty))]
                    end;
                    false -> nil
                end
            end
    end.

%% Collect, in parameter order, the implicit length invariants a function's length-indexed parameter types assume.
xan_tylen_param_facts(Names, Types, Acc) ->
    case ((Names =:= nil orelse Names =:= []) orelse (Types =:= nil orelse Types =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            F = xan_tylen_fact(al_car(Types), al_car(Names)),
            xan_tylen_param_facts(
                al_cdr(Names),
                al_cdr(Types),
                case (F =:= nil orelse F =:= []) of
                    true -> Acc;
                    false -> al_cons(F, Acc)
                end
            )
    end.

%% Build the proof obligation a length-indexed return type adds, so the length is checked rather than assumed.
xan_tylen_ret_ens(Ty) ->
    F = xan_tylen_fact(Ty, result),
    case (F =:= nil orelse F =:= []) of
        true -> nil;
        false -> [F]
    end.

%% Parse a plain or polymorphic def/defun/def-/defun-local form ->
%% (cons t (vec nm pnames ptypes ret-ty cap-mode cap-spec reqs ens decs body fn-tparams fn-eparams has-rest))
xan_parse_defun(F, Tmap, NormAmap) ->
    case (xan_proper_list_len(F) < 4) of
        true -> al_cons(nil, "Malformed def/defun form");
        false ->
            Hdr = xan_parse_def_header(al_car(al_cdr(F))),
            Ps = al_nth(2, F),
            case (Hdr =:= nil orelse Hdr =:= []) of
                true -> al_cons(nil, "Invalid function header");
                false -> case al_truthy(xan_reserved_op_p(al_car(Hdr))) of
                    true -> al_cons(nil, ("Cannot redefine builtin/special op '" ++ al_str(al_car(Hdr)) ++ "'"));
                    false -> case (not al_truthy(xan_proper_list_p(Ps))) of
                        true -> xan_err_cat("Malformed parameter list in ", al_str(al_car(Hdr)));
                        false -> Nm = al_car(Hdr),
                        RawPs = al_cdr(Hdr),
                        xan_let_ok(
                            (sp(xan_split_def_params(RawPs, ("function " ++ al_str(Nm)))))(),
                            begin
                                Tps = al_car(sp),
                                Eps = al_cdr(sp),
                                TpSet = xan_mod_bind_syms(Tps, #{}),
                                EpSet = xan_mod_bind_syms(Eps, #{}),
                                xan_let_ok(
                                    (pv(xan_parse_params(Ps, Tmap, NormAmap, TpSet, EpSet, al_str(Nm), #{}, nil, nil, nil, nil)))(),
                                    begin
                                        Pnames = al_at(pv, 0),
                                        Ptypes = al_at(pv, 1),
                                        Ireqs = al_at(pv, 3),
                                        HasRest = al_at(pv, 4),
                                        Rest0 = al_cdr(al_cdr(al_cdr(F))),
                                        HasRet = case (is_list(Rest0) andalso Rest0 =/= []) of
                                            true ->
                                                case al_truthy(xan_arrow_sym_p(al_car(Rest0))) of
                                                    true ->
                                                        al_pairp(al_cdr(Rest0));
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end,
                                        RetSpec = case al_truthy(HasRet) of
                                            true -> al_car(al_cdr(Rest0));
                                            false -> nil
                                        end,
                                        RetIsRef = case al_truthy(HasRet) of
                                            true ->
                                                xan_cc_ret_split_p(RetSpec, Tmap, TpSet, EpSet);
                                            false -> nil
                                        end,
                                        RawRetTy = case al_truthy(HasRet) of
                                            true ->
                                                case al_truthy(RetIsRef) of
                                                    true -> al_car(RetSpec);
                                                    false -> RetSpec
                                                end;
                                            false -> nil
                                        end,
                                        Iens = case al_truthy(RetIsRef) of
                                            true -> [al_car(al_cdr(RetSpec))];
                                            false -> nil
                                        end,
                                        xan_let_ok(
                                            (a__amb(
                                                case (al_truthy(RetIsRef) andalso al_truthy(xan_type_expr_p(RetSpec, Tmap, TpSet, EpSet, true))) of
                                                    true -> al_cons(nil, ("Ambiguous return spec in " ++ al_str(Nm) ++ ": the compiler treats it as a refinement because it mentions `result`" ++ " (rename the `result`/`Result` type or alias)"));
                                                    false -> [true]
                                                end
                                            ))(ret_ty(
                                                case al_truthy(HasRet) of
                                                    true ->
                                                        xan_resolve_def_ret_type_expr(
                                                            RawRetTy,
                                                            Tmap,
                                                            NormAmap,
                                                            TpSet,
                                                            EpSet,
                                                            ("return type of " ++ al_str(Nm))
                                                        );
                                                    false -> [true]
                                                end
                                            )),
                                            begin
                                                Rest1 = case al_truthy(HasRet) of
                                                    true -> al_cdr(al_cdr(Rest0));
                                                    false -> Rest0
                                                end,
                                                HasCap = case (is_list(Rest1) andalso Rest1 =/= []) of
                                                    true ->
                                                        case al_truthy(xan_cap_form_p(al_car(Rest1))) of
                                                            true ->
                                                                al_pairp(al_cdr(Rest1));
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end,
                                                Cinfo = case al_truthy(HasCap) of
                                                    true -> xan_parse_fn_cap_spec(al_car(Rest1), EpSet);
                                                    false -> al_vec([pure, nil, ""])
                                                end,
                                                case (not al_null(al_at(Cinfo, 1))) of
                                                    true -> al_cons(nil, al_at(Cinfo, 1));
                                                    false ->
                                                        xan_let_ok(
                                                            (vlr(xan_t12_vlen_sig_facts(Pnames, Ptypes, 'ret-ty', Tps, al_str(Nm))))(rfp(xan_t12_refine_param_facts_in(Ps, NormAmap, TpSet, al_str(Nm), nil)), rfr(xan_t12_refine_ret_ens_in(RawRetTy, NormAmap, TpSet, al_str(Nm)))),
                                                            begin
                                                                Rest2 = case al_truthy(HasCap) of
                                                                    true -> al_cdr(Rest1);
                                                                    false -> Rest1
                                                                end,
                                                                PureP = (al_at(Cinfo, 0) =:= pure),
                                                                Lreqs = case al_truthy(PureP) of
                                                                    true -> xan_append_fast(xan_t12_implicit_param_facts(Pnames, Ptypes), xan_append_fast(al_car(vlr), rfp));
                                                                    false -> nil
                                                                end,
                                                                Lens = xan_append_fast(
                                                                    case al_truthy(PureP) of
                                                                        true -> xan_append_fast(xan_t12_implicit_ret_ens('ret-ty'), al_cdr(vlr));
                                                                        false -> nil
                                                                    end,
                                                                    rfr
                                                                ),
                                                                Clv = xan_parse_clauses(
                                                                    Rest2,
                                                                    lists:reverse(xan_append_fast(Lreqs, Ireqs)),
                                                                    lists:reverse(xan_append_fast(Iens, Lens)),
                                                                    nil
                                                                ),
                                                                Reqs = al_at(Clv, 0),
                                                                Ens = al_at(Clv, 1),
                                                                Decs = al_at(Clv, 2),
                                                                Body = al_at(Clv, 3),
                                                                case (Body =:= nil orelse Body =:= []) of
                                                                    true -> al_cons(nil, ("Empty function body in " ++ al_str(Nm)));
                                                                    false ->
                                                                        xan_let_ok(
                                                                            (reqs1(xan_norm_let_list(Reqs, Tmap, NormAmap, TpSet, EpSet, al_str(Nm), nil)))(ens1(xan_norm_let_list(Ens, Tmap, NormAmap, TpSet, EpSet, al_str(Nm), nil)), decs1(xan_norm_let_list(Decs, Tmap, NormAmap, TpSet, EpSet, al_str(Nm), nil)), body1(xan_norm_let_list(Body, Tmap, NormAmap, TpSet, EpSet, al_str(Nm), nil))),
                                                                            al_cons(true, al_vec([
                                                                                Nm,
                                                                                Pnames,
                                                                                Ptypes,
                                                                                'ret-ty',
                                                                                al_at(Cinfo, 0),
                                                                                al_at(Cinfo, 2),
                                                                                reqs1,
                                                                                ens1,
                                                                                decs1,
                                                                                body1,
                                                                                Tps,
                                                                                Eps,
                                                                                HasRest
                                                                            ]))
                                                                        )
                                                                end
                                                            end
                                                        )
                                                end
                                            end
                                        )
                                    end
                                )
                            end
                        )
                    end
                end
            end
    end.

%% Collect all declarations: structs, datas, defuns, laws
%% Returns (cons t (vec smap snames dmap vmap defuns dmap-fns laws effects allowed))
%% Generate module-flattened constructor aliases (mod__make-S) when a struct name contains '__'.
xan_struct_make_syms_loop(Nstr, I, N, Acc) ->
    case (al_wrap((I + 1)) >= N) of
        true -> Acc;
        false -> case ((al_at(Nstr, I) =:= 95) andalso (al_at(Nstr, al_wrap((I + 1))) =:= 95)) of
            true -> Cand = al_sym((al_sub(Nstr, 0, I) ++ "__make-" ++ al_sub(Nstr, al_wrap((I + 2)), N))),
            xan_struct_make_syms_loop(Nstr, al_wrap((I + 1)), N, al_cons(Cand, Acc));
            false -> xan_struct_make_syms_loop(Nstr, al_wrap((I + 1)), N, Acc)
        end
    end.

%% Return all valid make-S constructor symbol spellings for a struct (plain and module-flattened).
xan_struct_make_syms(Sn) ->
    Nstr = string:lowercase(al_str(Sn)),
    Mk1 = al_sym(("make-" ++ Nstr)),
    al_cons(Mk1, xan_struct_make_syms_loop(Nstr, 0, al_len(Nstr), nil)).

%% Collect generated accessor (S-f) and functional updater (S-with-f) symbols for a struct's fields.
xan_struct_field_op_syms(Nstr, Fields, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = string:lowercase(al_str(al_car(al_car(Fields)))),
            xan_struct_field_op_syms(
                Nstr,
                al_cdr(Fields),
                [al_sym((Nstr ++ "-with-" ++ Fn)) | al_cons(al_sym((Nstr ++ "-" ++ Fn)), Acc)]
            )
    end.

%% Collect all auto-generated predicate, constructor, accessor, and updater symbols for a struct.
xan_struct_op_syms(Sn, Fields) ->
    Nstr = string:lowercase(al_str(Sn)),
    Mks = xan_struct_make_syms(Sn),
    Pr = al_sym((Nstr ++ "-p")),
    xan_append_fast(al_cons(Pr, Mks), xan_struct_field_op_syms(Nstr, Fields, nil)).

%% Collect generated field accessor (V-f) symbols for one ADT variant.
xan_data_var_field_op_syms(Vstr, Fspecs, Acc) ->
    case (Fspecs =:= nil orelse Fspecs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = string:lowercase(al_str(al_car(al_car(Fspecs)))),
            xan_data_var_field_op_syms(Vstr, al_cdr(Fspecs), al_cons(al_sym((Vstr ++ "-" ++ Fn)), Acc))
    end.

%% Collect constructor, predicate, and field-accessor symbols for all variants of an ADT.
xan_data_var_op_syms(Vars, Acc) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> Acc;
        false ->
            V = al_car(Vars),
            Vn = al_car(V),
            Vstr = string:lowercase(al_str(Vn)),
            Fops = xan_data_var_field_op_syms(Vstr, al_cdr(V), nil),
            xan_data_var_op_syms(
                al_cdr(Vars),
                xan_append_fast(Acc, [Vn | al_cons(al_sym((Vstr ++ "-p")), Fops)])
            )
    end.

%% Collect all auto-generated predicate, constructor, and accessor symbols for a data declaration.
xan_data_op_syms(Dname, Vars) ->
    al_cons(al_sym((string:lowercase(al_str(Dname)) ++ "-p")), xan_data_var_op_syms(Vars, nil)).

%% Reserve generated struct/ADT operator symbols, failing closed on builtin or user-definition collisions.
xan_claim_op_syms(Ops, Used, Allowed, Ctx) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> [true | al_cons(Used, Allowed)];
        false ->
            Op = al_car(Ops),
            case al_truthy(xan_reserved_op_p(Op)) of
                true -> al_cons(nil, ("Name collision in " ++ Ctx ++ ": generated op '" ++ al_str(Op) ++ "' collides with reserved/builtin op"));
                false -> case maps:is_key(Op, Used) of
                    true -> al_cons(nil, ("Name collision in " ++ Ctx ++ ": generated op '" ++ al_str(Op) ++ "' collides with existing definition"));
                    false -> xan_claim_op_syms(al_cdr(Ops), al_put(Used, Op, true), al_put(Allowed, Op, true), Ctx)
                end
            end
    end.

%% Collect and validate all top-level struct, data, type, defun, and law declarations and check struct acyclicity.
xan_collect_decls(Forms, Tmap, NormAmap, Smap, Snames, Dmap, Vmap, Defuns, Fnmap, Laws, Effects, Allowed, Used) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true ->
            xan_let_ok(
                (cr(xan_check_all_struct_cycles(lists:reverse(Snames), Smap, #{})))(),
                al_cons(true, al_vec([
                    Smap,
                    lists:reverse(Snames),
                    Dmap,
                    Vmap,
                    lists:reverse(Defuns),
                    Fnmap,
                    lists:reverse(Laws),
                    Effects,
                    Allowed
                ]))
            );
        false ->
            F = al_car(Forms),
            case ((not (is_list(F) andalso F =/= [])) orelse
                (not al_truthy(xan_proper_list_p(F))) orelse
                (not is_atom(al_car(F)))) of
                true -> al_cons(nil, "Unsupported non-list top-level form in verified program");
                false ->
                    Hd = al_car(F),
                    case ((Hd =:= struct) orelse (Hd =:= defstruct)) of
                        true -> Hdr = xan_parse_type_header(al_car(al_cdr(F))),
                        Sn = al_car(Hdr),
                        Tps = al_cdr(Hdr),
                        Tchk = xan_validate_tparams(Tps, ("struct " ++ al_str(Sn))),
                        case (maps:is_key(Sn, Smap) orelse maps:is_key(Sn, Dmap)) of
                            true -> al_cons(nil, ("Duplicate type definition '" ++ al_str(Sn) ++ "'"));
                            false -> case al_null(al_car(Tchk)) of
                                true -> Tchk;
                                false -> TpSet = xan_mod_bind_syms(Tps, #{}),
                                xan_let_ok(
                                    (fr(xan_parse_field_specs(al_cdr(al_cdr(F)), Tmap, NormAmap, TpSet, ("struct " ++ al_str(Sn)), #{}, nil)))(cl(xan_claim_op_syms(xan_struct_op_syms(Sn, fr), Used, Allowed, ("struct " ++ al_str(Sn))))),
                                    begin
                                        Srec = al_vec([Tps, fr]),
                                        xan_collect_decls(
                                            al_cdr(Forms),
                                            Tmap,
                                            NormAmap,
                                            al_put(Smap, Sn, Srec),
                                            al_cons(Sn, Snames),
                                            Dmap,
                                            Vmap,
                                            Defuns,
                                            Fnmap,
                                            Laws,
                                            Effects,
                                            al_cdr(cl),
                                            al_car(cl)
                                        )
                                    end
                                )
                            end
                        end;
                        false -> case (Hd =:= data) of
                            true -> Hdr_1 = xan_parse_type_header(al_car(al_cdr(F))),
                            Dn = al_car(Hdr_1),
                            Tps_1 = al_cdr(Hdr_1),
                            Tchk_1 = xan_validate_tparams(Tps_1, ("data " ++ al_str(Dn))),
                            case (maps:is_key(Dn, Smap) orelse maps:is_key(Dn, Dmap)) of
                                true -> al_cons(nil, ("Duplicate type definition '" ++ al_str(Dn) ++ "'"));
                                false -> case al_null(al_car(Tchk_1)) of
                                    true -> Tchk_1;
                                    false -> TpSet_1 = xan_mod_bind_syms(Tps_1, #{}),
                                    xan_let_ok(
                                        (vr(xan_parse_data_variants(Dn, al_cdr(al_cdr(F)), Tmap, NormAmap, TpSet_1, Vmap, nil)))(),
                                        begin
                                            Vlist = al_car(vr),
                                            Vmap1 = al_cdr(vr),
                                            Drec = al_vec([Tps_1, Vlist]),
                                            case (Vlist =:= nil orelse Vlist =:= []) of
                                                true -> al_cons(nil, ("Data type '" ++ al_str(Dn) ++ "' must have at least one variant"));
                                                false ->
                                                    xan_let_ok(
                                                        (cl(xan_claim_op_syms(xan_data_op_syms(Dn, Vlist), Used, Allowed, ("data " ++ al_str(Dn)))))(),
                                                        xan_collect_decls(
                                                            al_cdr(Forms),
                                                            Tmap,
                                                            NormAmap,
                                                            Smap,
                                                            Snames,
                                                            al_put(Dmap, Dn, Drec),
                                                            Vmap1,
                                                            Defuns,
                                                            Fnmap,
                                                            Laws,
                                                            Effects,
                                                            al_cdr(cl),
                                                            al_car(cl)
                                                        )
                                                    )
                                            end
                                        end
                                    )
                                end
                            end;
                            false -> case (Hd =:= type) of
                                true -> xan_collect_decls(
                                    al_cdr(Forms),
                                    Tmap,
                                    NormAmap,
                                    Smap,
                                    Snames,
                                    Dmap,
                                    Vmap,
                                    Defuns,
                                    Fnmap,
                                    Laws,
                                    Effects,
                                    Allowed,
                                    Used
                                );
                                false -> case al_truthy(xan_def_head_p(Hd)) of
                                    true -> xan_let_ok(
                                        (d(xan_parse_defun(F, Tmap, NormAmap)))(),
                                        begin
                                            Nm = al_at(d, 0),
                                            CapMode = al_at(d, 4),
                                            case (maps:is_key(Nm, Fnmap) orelse maps:is_key(Nm, Used)) of
                                                true -> al_cons(nil, ("Name collision: function '" ++ al_str(Nm) ++ "' collides with existing function or struct/data op"));
                                                false -> case ((CapMode =:= effect) andalso
                                                    ((not al_null(al_at(d, 6))) orelse (not al_null(al_at(d, 7))) orelse (not al_null(al_at(d, 8))))) of
                                                    true -> al_cons(nil, ("Verification error in " ++ al_str(Nm) ++ ": effectful function cannot have requires/ensures/decreases contracts"));
                                                    false -> Eff1 = case (CapMode =:= effect) of
                                                        true -> al_put(Effects, Nm, al_at(d, 5));
                                                        false -> Effects
                                                    end,
                                                    All1 = case (CapMode =:= pure) of
                                                        true -> al_put(Allowed, Nm, true);
                                                        false -> Allowed
                                                    end,
                                                    xan_collect_decls(
                                                        al_cdr(Forms),
                                                        Tmap,
                                                        NormAmap,
                                                        Smap,
                                                        Snames,
                                                        Dmap,
                                                        Vmap,
                                                        al_cons(d, Defuns),
                                                        al_put(Fnmap, Nm, d),
                                                        Laws,
                                                        Eff1,
                                                        All1,
                                                        al_put(Used, Nm, true)
                                                    )
                                                end
                                            end
                                        end
                                    );
                                    false -> case ((Hd =:= law) orelse (Hd =:= 'bidi-law') orelse (Hd =:= 'verify-theorem')) of
                                        true -> case (not al_truthy(xan_law_form_valid_p(F))) of
                                            true -> al_cons(nil, "Malformed law/verify-theorem form");
                                            false ->
                                                Lctx = ("law " ++ al_str(al_car(al_cdr(F)))),
                                                xan_let_ok(
                                                    (vchk(xan_check_unique_syms(al_nth(2, F), #{}, Lctx)))(nlhs(xan_norm_let_expr(al_nth(3, F), Tmap, NormAmap, #{}, #{}, Lctx)), nrhs(xan_norm_let_expr(al_nth(4, F), Tmap, NormAmap, #{}, #{}, Lctx))),
                                                    begin
                                                        Nf = [al_car(F), al_car(al_cdr(F)), al_nth(2, F), nlhs, nrhs],
                                                        xan_collect_decls(
                                                            al_cdr(Forms),
                                                            Tmap,
                                                            NormAmap,
                                                            Smap,
                                                            Snames,
                                                            Dmap,
                                                            Vmap,
                                                            Defuns,
                                                            Fnmap,
                                                            al_cons(Nf, Laws),
                                                            Effects,
                                                            Allowed,
                                                            Used
                                                        )
                                                    end
                                                )
                                        end;
                                        false -> case ((Hd =:= export) orelse (Hd =:= 'export-c')) of
                                            true -> xan_collect_decls(
                                                al_cdr(Forms),
                                                Tmap,
                                                NormAmap,
                                                Smap,
                                                Snames,
                                                Dmap,
                                                Vmap,
                                                Defuns,
                                                Fnmap,
                                                Laws,
                                                Effects,
                                                Allowed,
                                                Used
                                            );
                                            false -> case (Hd =:= 'extern-c') of
                                                true -> Eff1_1 = case (al_pairp(al_cdr(F)) andalso is_atom(al_car(al_cdr(F)))) of
                                                    true -> al_put(Effects, al_car(al_cdr(F)), "!ffi");
                                                    false -> Effects
                                                end,
                                                xan_collect_decls(
                                                    al_cdr(Forms),
                                                    Tmap,
                                                    NormAmap,
                                                    Smap,
                                                    Snames,
                                                    Dmap,
                                                    Vmap,
                                                    Defuns,
                                                    Fnmap,
                                                    Laws,
                                                    Eff1_1,
                                                    Allowed,
                                                    Used
                                                );
                                                false -> al_cons(nil, ("Unsupported top-level form (" ++ al_str(Hd) ++ ") in verified program"))
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Static Purity + Lexical Shadowing + Duplicate Binder + Match Exhaustiveness Auditor
%% Validate match pattern structure, arities, and (or ...) branch consistency while detecting duplicate binders.
xan_pat_collect_vars(Pat, Vmap, Smap, Seen, Ctx) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_list(Pat)) of
        true -> al_cons(true, Seen);
        false -> case is_atom(Pat) of
            true -> case ((Pat =:= '_') orelse
                (maps:is_key(Pat, Vmap) andalso al_null(al_at(maps:get(Pat, Vmap, nil), 2)))) of
                true -> al_cons(true, Seen);
                false -> case maps:is_key(Pat, Seen) of
                    true -> al_cons(nil, ("Match error: duplicate pattern variable '" ++ al_str(Pat) ++ "' in " ++ Ctx));
                    false -> al_cons(true, al_put(Seen, Pat, true))
                end
            end;
            false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                al_truthy(xan_proper_list_p(Pat)) andalso
                is_atom(al_car(Pat))) of
                true -> Hd = al_car(Pat),
                case ((Hd =:= quote) orelse (Hd =:= '__xa_vec_lit') orelse (Hd =:= '__xan_float')) of
                    true -> al_cons(true, Seen);
                    false -> case al_truthy(xan_t18a_pat_head_p(Hd)) of
                        true -> xan_pat_collect_vars_list(al_cdr(Pat), Vmap, Smap, Seen, Ctx);
                        false -> case (Hd =:= 'or') of
                            true -> case al_null(al_cdr(Pat)) of
                                true -> xan_err_cat("Match error: empty (or) pattern in ", Ctx);
                                false -> xan_pat_check_or_alts(al_cdr(Pat), Vmap, Smap, Seen, Ctx, nil)
                            end;
                            false -> case (Hd =:= cons) of
                                true -> case (not (xan_proper_list_len(al_cdr(Pat)) =:= 2)) of
                                    true -> xan_err_cat("Match error: cons pattern expects 2 args in ", Ctx);
                                    false -> xan_pat_collect_vars_list(al_cdr(Pat), Vmap, Smap, Seen, Ctx)
                                end;
                                false -> case maps:is_key(Hd, Vmap) of
                                    true -> Nf = xan_proper_list_len(al_at(maps:get(Hd, Vmap, nil), 2)),
                                    case (not (xan_proper_list_len(al_cdr(Pat)) =:= Nf)) of
                                        true -> al_cons(nil, ("Match error: variant '" ++ al_str(Hd) ++ "' expects " ++ al_str(Nf) ++ " fields in " ++ Ctx));
                                        false -> xan_pat_collect_vars_list(al_cdr(Pat), Vmap, Smap, Seen, Ctx)
                                    end;
                                    false -> case maps:is_key(Hd, Smap) of
                                        true -> Nf_1 = xan_proper_list_len(al_at(maps:get(Hd, Smap, nil), 1)),
                                        case (not (xan_proper_list_len(al_cdr(Pat)) =:= Nf_1)) of
                                            true -> al_cons(nil, ("Match error: struct '" ++ al_str(Hd) ++ "' expects " ++ al_str(Nf_1) ++ " fields in " ++ Ctx));
                                            false -> xan_pat_collect_vars_list(al_cdr(Pat), Vmap, Smap, Seen, Ctx)
                                        end;
                                        false -> al_cons(nil, ("Match error: unknown pattern constructor '" ++ al_str(Hd) ++ "' in " ++ Ctx))
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> xan_err_cat("Match error: invalid pattern in ", Ctx)
            end
        end
    end.

%% Validate a sequence of nested match sub-patterns while accumulating bound variables.
xan_pat_collect_vars_list(Ps, Vmap, Smap, Seen, Ctx) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(true, Seen);
        false ->
            xan_let_ok(
                (r(xan_pat_collect_vars(al_car(Ps), Vmap, Smap, Seen, Ctx)))(),
                xan_pat_collect_vars_list(al_cdr(Ps), Vmap, Smap, r, Ctx)
            )
    end.

%% Check that every key in a list is present in a comparison map.
% -spec xan_map_same_keys_loop(list(K), #{K => V}) -> boolean().
xan_map_same_keys_loop(Ks, M2) ->
    xan_list_all_p(fun(X) -> maps:is_key(X, M2) end, Ks).

%% Extract the list of variables bound by a match pattern (excluding wildcards, literals, and nullary ADTs).
xan_pat_var_list(Pat, Vmap, Acc) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_list(Pat)) of
        true -> Acc;
        false -> case is_atom(Pat) of
            true -> case ((Pat =:= '_') orelse
                (maps:is_key(Pat, Vmap) andalso al_null(al_at(maps:get(Pat, Vmap, nil), 2)))) of
                true -> Acc;
                false -> al_cons(Pat, Acc)
            end;
            false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                al_truthy(xan_proper_list_p(Pat)) andalso
                is_atom(al_car(Pat))) of
                true -> case ((al_car(Pat) =:= quote) orelse
                    (al_car(Pat) =:= '__xa_vec_lit') orelse
                    (al_car(Pat) =:= '__xan_float')) of
                    true -> Acc;
                    false -> case (al_car(Pat) =:= 'or') of
                        true -> case al_pairp(al_cdr(Pat)) of
                            true -> xan_pat_var_list(al_car(al_cdr(Pat)), Vmap, Acc);
                            false -> Acc
                        end;
                        false -> xan_pat_var_list_loop(al_cdr(Pat), Vmap, Acc)
                    end
                end;
                false -> Acc
            end
        end
    end.

%% Collect pattern-bound variables across a list of sub-patterns.
xan_pat_var_list_loop(Ps, Vmap, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> xan_pat_var_list_loop(al_cdr(Ps), Vmap, xan_pat_var_list(al_car(Ps), Vmap, Acc))
    end.

%% Verify that every branch of an (or ...) pattern binds the exact same set of pattern variables.
xan_pat_check_or_alts(Alts, Vmap, Smap, OuterSeen, Ctx, RefInfo) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true ->
            al_cons(true, case (RefInfo =:= nil orelse RefInfo =:= []) of
    true -> OuterSeen;
    false -> al_cdr(RefInfo)
end);
        false ->
            xan_let_ok(
                (r(xan_pat_collect_vars(al_car(Alts), Vmap, Smap, OuterSeen, Ctx)))(),
                begin
                    AltVars = xan_pat_var_list(al_car(Alts), Vmap, nil),
                    AltMap = r,
                    case (RefInfo =:= nil orelse RefInfo =:= []) of
                        true -> xan_pat_check_or_alts(al_cdr(Alts), Vmap, Smap, OuterSeen, Ctx, al_cons(AltVars, AltMap));
                        false ->
                            RefVars = al_car(RefInfo),
                            RefMap = al_cdr(RefInfo),
                            case (al_truthy(xan_map_same_keys_loop(RefVars, AltMap)) andalso
                                al_truthy(xan_map_same_keys_loop(AltVars, RefMap))) of
                                true -> xan_pat_check_or_alts(al_cdr(Alts), Vmap, Smap, OuterSeen, Ctx, RefInfo);
                                false -> al_cons(nil, ("Match error: (or ...) alternatives bind different variables in " ++ Ctx))
                            end
                    end
                end
            )
    end.

%% Return true if a match pattern always succeeds (wildcard or a variable that is not a nullary ADT constructor).
xan_pat_irrefutable_p(Pat, Vmap) ->
    case (Pat =:= '_') of
        true -> true;
        false -> case (Pat =:= '__xt18a_end') of
            true -> nil;
            false -> case al_truthy(xan_name_sym_p(Pat)) of
                true -> (not (maps:is_key(Pat, Vmap) andalso al_null(al_at(maps:get(Pat, Vmap, nil), 2))));
                false -> nil
            end
        end
    end.

%% Return the owning ADT name if a pattern matches a declared ADT constructor, else nil.
xan_pat_adt_type(Pat, Vmap) ->
    case (is_atom(Pat) andalso
        maps:is_key(Pat, Vmap) andalso
        al_null(al_at(maps:get(Pat, Vmap, nil), 2))) of
        true -> al_at(maps:get(Pat, Vmap, nil), 0);
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso
            al_truthy(xan_proper_list_p(Pat)) andalso
            is_atom(al_car(Pat)) andalso
            maps:is_key(al_car(Pat), Vmap)) of
            true -> al_at(maps:get(al_car(Pat), Vmap, nil), 0);
            false -> nil
        end
    end.

%% Return the constructor name if a pattern unconditionally covers that variant (nullary or all-irrefutable subpats).
xan_pat_top_ctor_covered(Pat, Vmap) ->
    case (is_atom(Pat) andalso
        maps:is_key(Pat, Vmap) andalso
        al_null(al_at(maps:get(Pat, Vmap, nil), 2))) of
        true -> Pat;
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso
            al_truthy(xan_proper_list_p(Pat)) andalso
            is_atom(al_car(Pat)) andalso
            maps:is_key(al_car(Pat), Vmap)) of
            true -> case al_truthy(xan_all_irref_pats_p(al_cdr(Pat), Vmap)) of
                true -> al_car(Pat);
                false -> nil
            end;
            false -> nil
        end
    end.

%% Check that every sub-pattern in a constructor pattern is irrefutable.
xan_all_irref_pats_p(Ps, Vmap) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false ->
            case al_truthy(xan_pat_irrefutable_p(al_car(Ps), Vmap)) of
                true ->
                    xan_all_irref_pats_p(al_cdr(Ps), Vmap);
                false -> nil
            end
    end.

%% Distribute nested `(or ...)` patterns inside constructor arguments into a list of flat patterns (bounded by cap).
xan_dist_pat_or(Pat, Cap) ->
    case (Cap =< 0) of
        true -> [Pat];
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso
            al_truthy(xan_proper_list_p(Pat)) andalso
            (al_car(Pat) =:= 'or')) of
            true -> xan_dist_pat_or_alts(al_cdr(Pat), Cap, nil);
            false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                al_truthy(xan_proper_list_p(Pat)) andalso
                is_atom(al_car(Pat)) andalso
                (not (al_car(Pat) =:= quote))) of
                true -> ArgLists = xan_dist_pat_args(al_cdr(Pat), Cap),
                xan_wrap_ctor_arg_lists(al_car(Pat), ArgLists, nil);
                false -> [Pat]
            end
        end
    end.

%% Flatten alternatives of an `(or ...)` pattern for nested exhaustiveness distribution.
xan_dist_pat_or_alts(Alts, Cap, Acc) ->
    case ((Alts =:= nil orelse Alts =:= []) orelse (Cap =< 0)) of
        true -> lists:reverse(Acc);
        false ->
            Xs = xan_dist_pat_or(al_car(Alts), Cap),
            N = xan_proper_list_len(Xs),
            xan_dist_pat_or_alts(al_cdr(Alts), al_wrap((Cap - N)), xan_rev_append(Xs, Acc))
    end.

%% Cartesian-expand constructor argument lists that may contain nested `(or ...)` patterns, bounded by cap.
xan_dist_pat_args(Args, Cap) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> [nil];
        false ->
            Heads = xan_dist_pat_or(al_car(Args), Cap),
            Tails = xan_dist_pat_args(al_cdr(Args), Cap),
            xan_cart_cons_pats(Heads, Tails, Cap, nil)
    end.

%% Prepend each head pattern onto every tail pattern list up to cap total combinations.
xan_cart_cons_pats(Heads, Tails, Cap, Acc) ->
    case ((Heads =:= nil orelse Heads =:= []) orelse (Cap =< 0)) of
        true -> lists:reverse(Acc);
        false ->
            Row = xan_cons_each_tail(al_car(Heads), Tails, Cap, nil),
            N = xan_proper_list_len(Row),
            xan_cart_cons_pats(al_cdr(Heads), Tails, al_wrap((Cap - N)), xan_rev_append(Row, Acc))
    end.

%% Prepend one head pattern onto each tail list up to cap entries.
xan_cons_each_tail(H, Tails, Cap, Acc) ->
    case ((Tails =:= nil orelse Tails =:= []) orelse (Cap =< 0)) of
        true -> lists:reverse(Acc);
        false -> xan_cons_each_tail(H, al_cdr(Tails), al_wrap((Cap - 1)), al_cons(al_cons(H, al_car(Tails)), Acc))
    end.

%% Wrap each expanded constructor argument list back with its constructor head symbol.
xan_wrap_ctor_arg_lists(Hd, ArgLists, Acc) ->
    case (ArgLists =:= nil orelse ArgLists =:= []) of
        true -> lists:reverse(Acc);
        false -> xan_wrap_ctor_arg_lists(Hd, al_cdr(ArgLists), al_cons(al_cons(Hd, al_car(ArgLists)), Acc))
    end.

%% Push each distributed pattern as a coverage item into acc.
xan_push_or_items(Pats, Hasg, FromOr, Acc) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> Acc;
        false -> xan_push_or_items(al_cdr(Pats), Hasg, FromOr, al_cons(al_vec([al_car(Pats), Hasg, FromOr]), Acc))
    end.

%% Flatten top-level and nested (or ...) match patterns into individual (pat has-guard from-or) coverage items.
xan_expand_or_items(Pat, Hasg, FromOr, Acc) ->
    case ((is_list(Pat) andalso Pat =/= []) andalso
        al_truthy(xan_proper_list_p(Pat)) andalso
        (al_car(Pat) =:= 'or')) of
        true -> xan_expand_or_alts(al_cdr(Pat), Hasg, Acc);
        false ->
            Dpats = xan_dist_pat_or(Pat, 64),
            xan_push_or_items(
                Dpats,
                Hasg,
                case FromOr of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (not al_null(al_cdr(Dpats)))
                end,
                Acc
            )
    end.

%% Flatten each alternative of an (or ...) pattern into the coverage item list.
xan_expand_or_alts(Alts, Hasg, Acc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> Acc;
        false -> xan_expand_or_alts(al_cdr(Alts), Hasg, xan_expand_or_items(al_car(Alts), Hasg, true, Acc))
    end.

%% Expand all clauses of a match expression into a flat list of coverage items for exhaustiveness checking.
xan_expand_match_clauses(Cls, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Sr = xan_split_match_clause(al_car(Cls)),
            case al_null(al_at(Sr, 0)) of
                true -> al_cons(nil, "Match error: malformed match clause");
                false ->
                    xan_expand_match_clauses(
                        al_cdr(Cls),
                        xan_expand_or_items(al_at(Sr, 1), xan_t18a_real_guard_p(al_at(Sr, 2), al_at(Sr, 3)), nil, Acc)
                    )
            end
    end.

%% Return true if every variant of an ADT is present in the covered-variant map.
xan_all_variants_cov_p(Vlist, CovMap) ->
    case (Vlist =:= nil orelse Vlist =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(al_car(Vlist)), CovMap) of
            true -> xan_all_variants_cov_p(al_cdr(Vlist), CovMap);
            false -> nil
        end
    end.

%% Return true if any pattern item in a match expression references an ADT constructor.
xan_items_has_adt_p(Items, Vmap) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> nil;
        false -> case (not al_null(xan_pat_adt_type(al_at(al_car(Items), 0), Vmap))) of
            true -> true;
            false -> xan_items_has_adt_p(al_cdr(Items), Vmap)
        end
    end.

%% Classify a literal match pattern as 'bool_true (t/'t), 'bool_false (nil/'nil), or nil.
xan_pat_bool_lit(Pat) ->
    case (Pat =:= true) of
        true -> bool_true;
        false -> case (Pat =:= nil orelse Pat =:= []) of
            true -> bool_false;
            false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                (xan_proper_list_len(Pat) =:= 2) andalso
                (al_car(Pat) =:= quote)) of
                true -> case (al_car(al_cdr(Pat)) =:= true) of
                    true -> bool_true;
                    false -> case al_null(al_car(al_cdr(Pat))) of
                        true -> bool_false;
                        false -> nil
                    end
                end;
                false -> nil
            end
        end
    end.

%% Recursive nested-ADT exhaustiveness checker over unguarded pattern matrix
%% Filter expanded match coverage items down to unguarded patterns for nested-ADT exhaustiveness analysis.
xan_unguarded_pats(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Items),
            case al_truthy(al_at(It, 1)) of
                true -> xan_unguarded_pats(al_cdr(Items), Acc);
                false -> xan_unguarded_pats(al_cdr(Items), al_cons(al_at(It, 0), Acc))
            end
    end.

%% Recursively verify whether a column of unguarded patterns exhausts an ADT (up to nesting depth 12).
xan_pat_list_exhaustive_p(Pats, Dmap, Vmap, Depth) ->
    case ((Depth > 12) orelse (Pats =:= nil orelse Pats =:= [])) of
        true -> nil;
        false -> case al_truthy(xan_any_irref_in_pats_p(Pats, Vmap, (Depth =:= 0))) of
            true -> true;
            false -> Dname = xan_first_adt_in_pats(Pats, Vmap),
            case ((Dname =:= nil orelse Dname =:= []) orelse (not maps:is_key(Dname, Dmap))) of
                true -> nil;
                false -> xan_all_variants_nested_cov_p(al_at(maps:get(Dname, Dmap, nil), 1), Pats, Dmap, Vmap, Depth)
            end
        end
    end.

%% Return true if any pattern in a column is irrefutable (or top-level t wildcard).
xan_any_irref_in_pats_p(Pats, Vmap, AllowTWild) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> nil;
        false ->
            P = al_car(Pats),
            case (al_truthy(xan_pat_irrefutable_p(P, Vmap)) orelse (al_truthy(AllowTWild) andalso (P =:= true))) of
                true -> true;
                false -> xan_any_irref_in_pats_p(al_cdr(Pats), Vmap, AllowTWild)
            end
    end.

%% Find the first ADT type referenced in a pattern column to split nested exhaustiveness by constructor.
xan_first_adt_in_pats(Pats, Vmap) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> nil;
        false ->
            A = xan_pat_adt_type(al_car(Pats), Vmap),
            case (not (A =:= nil orelse A =:= [])) of
                true -> A;
                false -> xan_first_adt_in_pats(al_cdr(Pats), Vmap)
            end
    end.

%% Specialize a pattern column to the sub-pattern rows matching one ADT variant constructor.
xan_collect_ctor_subpats(Vn, Nf, Pats, Acc) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Pats),
            case ((Nf =:= 0) andalso (P =:= Vn)) of
                true -> xan_collect_ctor_subpats(Vn, Nf, al_cdr(Pats), al_cons(nil, Acc));
                false -> case ((is_list(P) andalso P =/= []) andalso
                    (al_car(P) =:= Vn) andalso
                    (xan_proper_list_len(al_cdr(P)) =:= Nf)) of
                    true -> xan_collect_ctor_subpats(Vn, Nf, al_cdr(Pats), al_cons(al_cdr(P), Acc));
                    false -> xan_collect_ctor_subpats(Vn, Nf, al_cdr(Pats), Acc)
                end
            end
    end.

%% Specialize a multi-column pattern matrix on column-0 ADT constructor `vn` (arity `nf`).
xan_spec_rows_ctor(Vn, Nf, Rows, Vmap, Acc) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Row = al_car(Rows),
            P0 = al_car(Row),
            Rest = al_cdr(Row),
            case ((Nf =:= 0) andalso (P0 =:= Vn)) of
                true -> xan_spec_rows_ctor(Vn, Nf, al_cdr(Rows), Vmap, al_cons(Rest, Acc));
                false -> case ((is_list(P0) andalso P0 =/= []) andalso
                    (al_car(P0) =:= Vn) andalso
                    (xan_proper_list_len(al_cdr(P0)) =:= Nf)) of
                    true -> xan_spec_rows_ctor(Vn, Nf, al_cdr(Rows), Vmap, al_cons(xan_append_fast(al_cdr(P0), Rest), Acc));
                    false -> case al_truthy(xan_pat_irrefutable_p(P0, Vmap)) of
                        true -> xan_spec_rows_ctor(
                            Vn,
                            Nf,
                            al_cdr(Rows),
                            Vmap,
                            al_cons(xan_append_fast(xan_repeat_kind(Nf, '_', nil), Rest), Acc)
                        );
                        false -> xan_spec_rows_ctor(Vn, Nf, al_cdr(Rows), Vmap, Acc)
                    end
                end
            end
    end.

%% Keep only matrix rows whose column-0 pattern is irrefutable, dropping column 0.
xan_filter_irref_col0(Rows, Vmap, Acc) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Row = al_car(Rows),
            case al_truthy(xan_pat_irrefutable_p(al_car(Row), Vmap)) of
                true -> xan_filter_irref_col0(al_cdr(Rows), Vmap, al_cons(al_cdr(Row), Acc));
                false -> xan_filter_irref_col0(al_cdr(Rows), Vmap, Acc)
            end
    end.

%% Verify that every variant of an ADT has an exhaustive specialized sub-pattern matrix.
xan_all_variants_rows_cov_p(Vlist, Rows, Dmap, Vmap, Depth) ->
    case (Vlist =:= nil orelse Vlist =:= []) of
        true -> true;
        false ->
            V = al_car(Vlist),
            Vn = al_car(V),
            Nf = xan_proper_list_len(al_cdr(V)),
            Srows = xan_spec_rows_ctor(Vn, Nf, Rows, Vmap, nil),
            case al_truthy(xan_subpat_rows_exhaustive_p(Srows, Dmap, Vmap, al_wrap((Depth + 1)))) of
                true -> xan_all_variants_rows_cov_p(al_cdr(Vlist), Rows, Dmap, Vmap, Depth);
                false -> nil
            end
    end.

%% Check whether specialized sub-pattern rows for one ADT constructor are exhaustive (supports multi-column nested ADTs).
xan_subpat_rows_exhaustive_p(Rows, Dmap, Vmap, Depth) ->
    case ((Depth > 12) orelse (Rows =:= nil orelse Rows =:= [])) of
        true -> nil;
        false -> case al_null(al_car(Rows)) of
            true -> true;
            false -> case al_null(al_cdr(al_car(Rows))) of
                true -> xan_pat_list_exhaustive_p(xan_map_car(Rows, nil), Dmap, Vmap, al_wrap((Depth + 1)));
                false -> case al_truthy(xan_any_all_irref_row_p(Rows, Vmap)) of
                    true -> true;
                    false -> Col0 = xan_map_car(Rows, nil),
                    Dname = xan_first_adt_in_pats(Col0, Vmap),
                    case ((not (Dname =:= nil orelse Dname =:= [])) andalso maps:is_key(Dname, Dmap)) of
                        true -> xan_all_variants_rows_cov_p(al_at(maps:get(Dname, Dmap, nil), 1), Rows, Dmap, Vmap, Depth);
                        false ->
                            xan_subpat_rows_exhaustive_p(
                                xan_filter_irref_col0(Rows, Vmap, nil),
                                Dmap,
                                Vmap,
                                al_wrap((Depth + 1))
                            )
                    end
                end
            end
        end
    end.

%% Extract the first element from each sub-pattern row for single-field nested ADT recursion.
xan_map_car(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xan_map_car(al_cdr(Xs), al_cons(al_car(al_car(Xs)), Acc))
    end.

%% Check whether at least one multi-field constructor row has exclusively irrefutable field patterns.
xan_any_all_irref_row_p(Rows, Vmap) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> nil;
        false -> case al_truthy(xan_all_irref_pats_p(al_car(Rows), Vmap)) of
            true -> true;
            false -> xan_any_all_irref_row_p(al_cdr(Rows), Vmap)
        end
    end.

%% Verify that every variant of an ADT has exhaustive specialized sub-pattern rows.
xan_all_variants_nested_cov_p(Vlist, Pats, Dmap, Vmap, Depth) ->
    case (Vlist =:= nil orelse Vlist =:= []) of
        true -> true;
        false ->
            V = al_car(Vlist),
            Vn = al_car(V),
            Nf = xan_proper_list_len(al_cdr(V)),
            Rows = xan_collect_ctor_subpats(Vn, Nf, Pats, nil),
            case al_truthy(xan_subpat_rows_exhaustive_p(Rows, Dmap, Vmap, Depth)) of
                true -> xan_all_variants_nested_cov_p(al_cdr(Vlist), Pats, Dmap, Vmap, Depth);
                false -> nil
            end
    end.

%% Entrypoint for static match exhaustiveness auditing over ADT, Bool, and guarded match arms.
xan_check_match_exhaust(Items, HasAdt, CovWild, UngBt, UngBf, SawGuard, PrevCov, AdtTy, MixedAdt, UngAdts, OnlyBool, Dmap, Vmap, Ctx) ->
    xan_check_match_exhaust_loop(
        Items,
        Items,
        HasAdt,
        CovWild,
        UngBt,
        UngBf,
        SawGuard,
        PrevCov,
        AdtTy,
        MixedAdt,
        UngAdts,
        OnlyBool,
        Dmap,
        Vmap,
        Ctx
    ).

%% Walk expanded match items enforcing guard fallbacks, forbidding t in (or ...), and checking ADT/Bool coverage.
xan_check_match_exhaust_loop(AllItems, Items, HasAdt, CovWild, UngBt, UngBf, SawGuard, PrevCov, AdtTy, MixedAdt, UngAdts, OnlyBool, Dmap, Vmap, Ctx) ->
    case (Items =:= nil orelse Items =:= []) of
        true ->
            AdtCov = case (not (AdtTy =:= nil orelse AdtTy =:= [])) of
                true ->
                    case (not al_truthy(MixedAdt)) of
                        true ->
                            case maps:is_key(AdtTy, Dmap) of
                                true ->
                                    case xan_all_variants_cov_p(al_at(maps:get(AdtTy, Dmap, nil), 1), UngAdts) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            xan_pat_list_exhaustive_p(xan_unguarded_pats(AllItems, nil), Dmap, Vmap, 0)
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            BoolCov = case al_truthy(OnlyBool) of
                true ->
                    case al_truthy(UngBt) of true -> UngBf; false -> nil end;
                false -> nil
            end,
            case (al_truthy(SawGuard) andalso
                (not al_truthy(CovWild)) andalso
                (not al_truthy(AdtCov)) andalso
                (not al_truthy(BoolCov))) of
                true -> al_cons(nil, ("Match error in " ++ Ctx ++ ": non-exhaustive match (guarded arm requires unguarded fallback)"));
                false -> case (al_truthy(HasAdt) andalso (not al_truthy(CovWild)) andalso (not al_truthy(AdtCov))) of
                    true -> al_cons(nil, ("Match error in " ++ Ctx ++ ": non-exhaustive ADT match"));
                    false -> case (al_truthy(OnlyBool) andalso
                        (al_truthy(UngBt) orelse al_truthy(UngBf)) andalso
                        (not al_truthy(CovWild)) andalso
                        (not al_truthy(BoolCov))) of
                        true -> al_cons(nil, ("Match error in " ++ Ctx ++ ": non-exhaustive Bool match"));
                        false -> [true]
                    end
                end
            end;
        false ->
            It = al_car(Items),
            Pat = al_at(It, 0),
            Hasg = al_at(It, 1),
            FromOr = al_at(It, 2),
            IsOrTe = case al_truthy(FromOr) of true -> (Pat =:= true); false -> nil end,
            case (al_truthy(HasAdt) andalso al_truthy(IsOrTe)) of
                true -> al_cons(nil, ("Match error in " ++ Ctx ++ ": t inside (or ...) is not an ADT wildcard"));
                false ->
                    IsLast = al_null(al_cdr(Items)),
                    Irref = case al_truthy(IsOrTe) of
                        true -> nil;
                        false -> xan_pat_irrefutable_p(Pat, Vmap)
                    end,
                    Atp = xan_pat_adt_type(Pat, Vmap),
                    Nadt = case (AdtTy =:= nil orelse AdtTy =:= []) of
                        true -> Atp;
                        false -> AdtTy
                    end,
                    Nmixed = case MixedAdt of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            ((not (AdtTy =:= nil orelse AdtTy =:= [])) andalso
                                (not (Atp =:= nil orelse Atp =:= [])) andalso
                                (not (AdtTy =:= Atp)))
                    end,
                    AdtDone = case (not (Nadt =:= nil orelse Nadt =:= [])) of
                        true ->
                            case (not al_truthy(Nmixed)) of
                                true ->
                                    case maps:is_key(Nadt, Dmap) of
                                        true ->
                                            xan_all_variants_cov_p(al_at(maps:get(Nadt, Dmap, nil), 1), UngAdts);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    NowPrev = case PrevCov of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case CovWild of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case AdtDone of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case al_truthy(OnlyBool) of
                                                true ->
                                                    case al_truthy(UngBt) of true -> UngBf; false -> nil end;
                                                false -> nil
                                            end
                                    end
                            end
                    end,
                    case al_truthy(Hasg) of
                        true ->
                            case (al_truthy(IsLast) andalso (not al_truthy(NowPrev))) of
                                true -> al_cons(nil, ("Match error in " ++ Ctx ++ ": non-exhaustive match (guarded arm requires unguarded fallback)"));
                                false ->
                                    Nb = case al_truthy(OnlyBool) of
                                        true ->
                                            case Irref of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    (not al_null(xan_pat_bool_lit(Pat)))
                                            end;
                                        false -> nil
                                    end,
                                    xan_check_match_exhaust_loop(
                                        AllItems,
                                        al_cdr(Items),
                                        HasAdt,
                                        CovWild,
                                        UngBt,
                                        UngBf,
                                        true,
                                        NowPrev,
                                        Nadt,
                                        Nmixed,
                                        UngAdts,
                                        Nb,
                                        Dmap,
                                        Vmap,
                                        Ctx
                                    )
                            end;
                        false ->
                            IsWc = case Irref of
                                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                _ ->
                                    case al_truthy(HasAdt) of
                                        true ->
                                            ((not al_truthy(FromOr)) andalso (Pat =:= true));
                                        false -> nil
                                    end
                            end,
                            Bl = xan_pat_bool_lit(Pat),
                            Nbt = case UngBt of
                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                _ ->
                                    (Bl =:= bool_true)
                            end,
                            Nbf = case UngBf of
                                AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                _ ->
                                    (Bl =:= bool_false)
                            end,
                            Cv = xan_pat_top_ctor_covered(Pat, Vmap),
                            Nuadts = case (Cv =:= nil orelse Cv =:= []) of
                                true -> UngAdts;
                                false -> al_put(UngAdts, Cv, true)
                            end,
                            Nb_1 = case al_truthy(OnlyBool) of
                                true ->
                                    case IsWc of
                                        AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                        _ ->
                                            (not (Bl =:= nil orelse Bl =:= []))
                                    end;
                                false -> nil
                            end,
                            xan_check_match_exhaust_loop(
                                AllItems,
                                al_cdr(Items),
                                HasAdt,
                                case CovWild of AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11; _ -> IsWc end,
                                Nbt,
                                Nbf,
                                SawGuard,
                                NowPrev,
                                Nadt,
                                Nmixed,
                                Nuadts,
                                Nb_1,
                                Dmap,
                                Vmap,
                                Ctx
                            )
                    end
            end
    end.

%% Pure expression auditor: purity, value leaks, binder uniqueness, typed bind/lambda validation, builtin shadow, match exhaustiveness
%% Validate typed binder/lambda parameter specs against tmap/norm-amap/tp-set/ep-set, rejecting unique '!' types (even via aliases).
xan_audit_typed_specs(Pspecs, Tctx, Role, Ctx) ->
    case (Pspecs =:= nil orelse Pspecs =:= []) of
        true -> [true];
        false ->
            Sp = al_car(Pspecs),
            case (not al_truthy(al_at(Sp, 1))) of
                true -> xan_audit_typed_specs(al_cdr(Pspecs), Tctx, Role, Ctx);
                false ->
                    xan_let_ok(
                        (exp(
                            xan_resolve_type_expr(
                                al_at(Sp, 2),
                                al_at(Tctx, 0),
                                al_at(Tctx, 1),
                                al_at(Tctx, 2),
                                al_at(Tctx, 3),
                                (Role ++ " '" ++ al_str(al_at(Sp, 0)) ++ "' in " ++ Ctx)
                            )
                        ))(),
                        case al_truthy(xan_type_is_unique_p(exp)) of
                            true -> al_cons(nil, ("Unique '!' type is forbidden in " ++ Role ++ " '" ++ al_str(al_at(Sp, 0)) ++ "' in " ++ Ctx ++ ": " ++ al_str(exp)));
                            false -> xan_audit_typed_specs(al_cdr(Pspecs), Tctx, Role, Ctx)
                        end
                    )
            end
    end.

%% Validate a typed &rest lambda parameter spec against tctx, enforcing list / (list T) shape and non-unique elements.
xan_audit_rest_spec(HasRest, Rsp, Tctx, Ctx) ->
    case ((not al_truthy(HasRest)) orelse
        (Rsp =:= nil orelse Rsp =:= []) orelse
        (not al_truthy(al_at(Rsp, 1)))) of
        true -> [true];
        false ->
            xan_let_ok(
                (exp(
                    xan_resolve_type_expr(
                        al_at(Rsp, 2),
                        al_at(Tctx, 0),
                        al_at(Tctx, 1),
                        al_at(Tctx, 2),
                        al_at(Tctx, 3),
                        ("&rest lambda parameter '" ++ al_str(al_at(Rsp, 0)) ++ "' in " ++ Ctx)
                    )
                ))(),
                case al_truthy(xan_type_is_unique_p(exp)) of
                    true -> al_cons(nil, ("Unique '!' type is forbidden in &rest lambda parameter '" ++ al_str(al_at(Rsp, 0)) ++ "' in " ++ Ctx ++ ": " ++ al_str(exp)));
                    false -> case (not al_truthy(xan_rest_type_valid_p(exp))) of
                        true -> al_cons(nil, ("Invalid &rest lambda parameter type for '" ++ al_str(al_at(Rsp, 0)) ++ "' in " ++ Ctx ++ ": expected list or (list T), got " ++ al_str(exp)));
                        false -> [true]
                    end
                end
            )
    end.

%% Split a lambda and audit its parameter, &rest, and return annotations (no unique '!' return), yielding the split vec.
% local
xan_audit_lambda_sig(Expr, Tctx, Ctx) ->
    xan_let_ok(
        (lv(xan_split_lambda(Expr, Ctx)))(a__pt(xan_audit_typed_specs(al_at(lv, 1), Tctx, "lambda parameter", Ctx)), a__rst(xan_audit_rest_spec(al_at(lv, 6), al_at(lv, 7), Tctx, Ctx)), a__rt(
            case al_truthy(al_at(lv, 3)) of
                true ->
                    xan_let_ok(
                        (rexp(
                            xan_resolve_ret_type_expr(
                                al_at(lv, 4),
                                al_at(Tctx, 0),
                                al_at(Tctx, 1),
                                al_at(Tctx, 2),
                                al_at(Tctx, 3),
                                ("lambda return type in " ++ Ctx)
                            )
                        ))(),
                        case al_truthy(xan_type_is_unique_p(rexp)) of
                            true -> al_cons(nil, ("Unique '!' type is forbidden in lambda return type in " ++ Ctx ++ ": " ++ al_str(rexp)));
                            false -> al_cons(true, rexp)
                        end
                    );
                false -> [true]
            end
        )),
        al_cons(true, lv)
    ).

%% Validate embedded typed bind/mv-let, let annotations, and lambda annotations inside let/let*/par-let bindings of effectful bodies.
xan_audit_eff_let_binds(Binds, Bnd, SeqP, Tctx, Ctx) ->
    case (not (is_list(Binds) andalso Binds =/= [])) of
        true -> al_cons(true, Bnd);
        false ->
            B = al_car(Binds),
            Lp = case ((is_list(B) andalso B =/= []) andalso (xan_proper_list_len(B) =:= 2)) of
                true -> xan_let_lhs_parts(al_car(B));
                false -> nil
            end,
            case (not (Lp =:= nil orelse Lp =:= [])) of
                true ->
                    Nm = al_car(Lp),
                    xan_let_ok(
                        (a__t(
                            case al_null(al_cdr(Lp)) of
                                true -> [true];
                                false ->
                                    xan_resolve_type_expr(
                                        al_cdr(Lp),
                                        al_at(Tctx, 0),
                                        al_at(Tctx, 1),
                                        al_at(Tctx, 2),
                                        al_at(Tctx, 3),
                                        ("let binder '" ++ al_str(Nm) ++ "' in " ++ Ctx)
                                    )
                            end
                        ))(a__r(xan_audit_eff_expr(al_car(al_cdr(B)), Bnd, Tctx, Ctx))),
                        begin
                            Nbnd = al_put(Bnd, Nm, true),
                            case al_truthy(SeqP) of
                                true -> xan_audit_eff_let_binds(al_cdr(Binds), Nbnd, true, Tctx, Ctx);
                                false ->
                                    xan_let_ok(
                                        (rr(xan_audit_eff_let_binds(al_cdr(Binds), Bnd, nil, Tctx, Ctx)))(),
                                        al_cons(true, al_put(rr, Nm, true))
                                    )
                            end
                        end
                    );
                false -> xan_audit_eff_let_binds(al_cdr(Binds), Bnd, SeqP, Tctx, Ctx)
            end
    end.

%% Validate embedded typed bind/mv-let and lambda annotations across match clauses of effectful bodies.
xan_audit_eff_match(Cls, Bnd, Tctx, Ctx) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> [true];
        false ->
            Sr = xan_split_match_clause(al_car(Cls)),
            case al_null(al_at(Sr, 0)) of
                true -> xan_audit_eff_match(al_cdr(Cls), Bnd, Tctx, Ctx);
                false ->
                    Abnd = xan_thread_pat_bind(al_at(Sr, 1), Bnd),
                    xan_let_ok(
                        (a__gr(
                            case al_truthy(al_at(Sr, 2)) of
                                true -> xan_audit_eff_expr(al_at(Sr, 3), Abnd, Tctx, Ctx);
                                false -> [true]
                            end
                        ))(a__br(xan_audit_eff_expr_list(al_at(Sr, 4), Abnd, Tctx, Ctx))),
                        xan_audit_eff_match(al_cdr(Cls), Bnd, Tctx, Ctx)
                    )
            end
    end.

%% Validate embedded typed bind/mv-let and lambda annotations across case branch bodies of effectful functions.
xan_audit_eff_case(Cls, Bnd, Tctx, Ctx) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> [true];
        false ->
            Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xan_proper_list_p(Cl)) andalso
                al_pairp(al_cdr(Cl))) of
                true ->
                    xan_let_ok(
                        (a__r(xan_audit_eff_expr_list(al_cdr(Cl), Bnd, Tctx, Ctx)))(),
                        xan_audit_eff_case(al_cdr(Cls), Bnd, Tctx, Ctx)
                    );
                false -> xan_audit_eff_case(al_cdr(Cls), Bnd, Tctx, Ctx)
            end
    end.

%% Validate embedded typed bind/mv-let and lambda annotations across cond clauses of effectful functions.
xan_audit_eff_cond(Cls, Bnd, Tctx, Ctx) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> [true];
        false ->
            Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xan_proper_list_p(Cl))) of
                true ->
                    xan_let_ok(
                        (a__r(xan_audit_eff_expr_list(Cl, Bnd, Tctx, Ctx)))(),
                        xan_audit_eff_cond(al_cdr(Cls), Bnd, Tctx, Ctx)
                    );
                false -> xan_audit_eff_cond(al_cdr(Cls), Bnd, Tctx, Ctx)
            end
    end.

%% Validate type annotations inside bind/mv-let and lambda forms within effectful function bodies without restricting effects.
xan_audit_eff_expr_list(Xs, Bnd, Tctx, Ctx) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [true];
        false ->
            xan_let_ok(
                (a__r(xan_audit_eff_expr(al_car(Xs), Bnd, Tctx, Ctx)))(),
                xan_audit_eff_expr_list(al_cdr(Xs), Bnd, Tctx, Ctx)
            )
    end.

%% Walk an effectful expression solely to validate embedded typed bind/mv-let and lambda annotations.
xan_audit_eff_expr(Expr, Bnd, Tctx, Ctx) ->
    case ((not (is_list(Expr) andalso Expr =/= [])) orelse (not al_truthy(xan_proper_list_p(Expr)))) of
        true -> [true];
        false ->
            Hd = al_car(Expr),
            case (not is_atom(Hd)) of
                true -> xan_audit_eff_expr_list(Expr, Bnd, Tctx, Ctx);
                false -> case ((Hd =:= quote) orelse
                    (Hd =:= '__xa_vec_lit') orelse
                    (Hd =:= '__xan_float') orelse
                    maps:is_key(Hd, Bnd)) of
                    true -> case maps:is_key(Hd, Bnd) of
                        true -> xan_audit_eff_expr_list(al_cdr(Expr), Bnd, Tctx, Ctx);
                        false -> [true]
                    end;
                    false -> case (((Hd =:= 'let') orelse (Hd =:= 'par-let') orelse (Hd =:= 'let*')) andalso
                        (xan_proper_list_len(Expr) >= 3)) of
                        true -> xan_let_ok(
                            (nbnd(xan_audit_eff_let_binds(al_car(al_cdr(Expr)), Bnd, (Hd =:= 'let*'), Tctx, Ctx)))(),
                            xan_audit_eff_expr_list(al_cdr(al_cdr(Expr)), nbnd, Tctx, Ctx)
                        );
                        false -> case (Hd =:= 'cond') of
                            true -> xan_audit_eff_cond(al_cdr(Expr), Bnd, Tctx, Ctx);
                            false -> case ((Hd =:= 'case') andalso (xan_proper_list_len(Expr) >= 2)) of
                                true -> xan_let_ok(
                                    (a__dk(xan_case_validate_clauses(al_cdr(al_cdr(Expr)), nil, nil)))(a__sr(xan_audit_eff_expr(al_car(al_cdr(Expr)), Bnd, Tctx, Ctx))),
                                    xan_audit_eff_case(al_cdr(al_cdr(Expr)), Bnd, Tctx, Ctx)
                                );
                                false -> case ((Hd =:= match) andalso (xan_proper_list_len(Expr) >= 2)) of
                                    true -> xan_let_ok(
                                        (a__sr(xan_audit_eff_expr(al_car(al_cdr(Expr)), Bnd, Tctx, Ctx)))(),
                                        xan_audit_eff_match(al_cdr(al_cdr(Expr)), Bnd, Tctx, Ctx)
                                    );
                                    false -> case ((Hd =:= bind) orelse (Hd =:= 'mv-let')) of
                                        true -> case (xan_proper_list_len(Expr) < 4) of
                                            true -> al_cons(nil, ("Malformed " ++ al_str(Hd) ++ " in " ++ Ctx));
                                            false ->
                                                xan_let_ok(
                                                    (bv(xan_parse_bind_specs(al_car(al_cdr(Expr)), (al_str(Hd) ++ " in " ++ Ctx))))(a__bt(xan_audit_typed_specs(al_at(bv, 1), Tctx, (al_str(Hd) ++ " binder"), Ctx)), a__pr(xan_audit_eff_expr(al_nth(2, Expr), Bnd, Tctx, Ctx))),
                                                    xan_audit_eff_expr_list(
                                                        al_cdr(al_cdr(al_cdr(Expr))),
                                                        xan_mod_bind_syms(al_at(bv, 0), Bnd),
                                                        Tctx,
                                                        Ctx
                                                    )
                                                )
                                        end;
                                        false -> case (Hd =:= lambda) of
                                            true -> xan_let_ok(
                                                (lv(xan_audit_lambda_sig(Expr, Tctx, Ctx)))(),
                                                xan_audit_eff_expr_list(al_at(lv, 5), xan_mod_bind_syms(al_at(lv, 0), Bnd), Tctx, Ctx)
                                            );
                                            false -> xan_audit_eff_expr_list(al_cdr(Expr), Bnd, Tctx, Ctx)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Audit let/par-let/let* bindings for purity, well-formedness, and duplicate parallel binders.
xan_audit_let_binds(Binds, Bnd, SeqP, Seen, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> al_cons(true, Bnd);
        false -> case (not (is_list(Binds) andalso Binds =/= [])) of
            true -> xan_err_cat("Malformed let bindings in ", Ctx);
            false -> B = al_car(Binds),
            Lp = case ((is_list(B) andalso B =/= []) andalso (xan_proper_list_len(B) =:= 2)) of
                true -> xan_let_lhs_parts(al_car(B));
                false -> nil
            end,
            case (Lp =:= nil orelse Lp =:= []) of
                true -> xan_err_cat("Malformed let binding in ", Ctx);
                false ->
                    Nm = al_car(Lp),
                    case ((not al_truthy(SeqP)) andalso maps:is_key(Nm, Seen)) of
                        true -> al_cons(nil, ("Duplicate binder '" ++ al_str(Nm) ++ "' in parallel let/par-let in " ++ Ctx));
                        false ->
                            xan_let_ok(
                                (vr(
                                    xan_audit_expr(
                                        al_car(al_cdr(B)),
                                        case al_truthy(SeqP) of
                                            true -> Bnd;
                                            false -> Bnd
                                        end,
                                        Ctx,
                                        Allowed,
                                        Effects,
                                        Dmap,
                                        Smap,
                                        Vmap,
                                        Tctx
                                    )
                                ))(),
                                begin
                                    Nbnd = al_put(Bnd, Nm, true),
                                    case al_truthy(SeqP) of
                                        true -> xan_audit_let_binds(al_cdr(Binds), Nbnd, true, Seen, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx);
                                        false ->
                                            xan_let_ok(
                                                (rr(
                                                    xan_audit_let_binds(
                                                        al_cdr(Binds),
                                                        Bnd,
                                                        nil,
                                                        al_put(Seen, Nm, true),
                                                        Ctx,
                                                        Allowed,
                                                        Effects,
                                                        Dmap,
                                                        Smap,
                                                        Vmap,
                                                        Tctx
                                                    )
                                                ))(),
                                                al_cons(true, al_put(rr, Nm, true))
                                            )
                                    end
                                end
                            )
                    end
            end
        end
    end.

%% Run the static purity, hygiene, and exhaustiveness audit over every expression in a list.
xan_audit_expr_list(Xs, Bnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [true];
        false ->
            xan_let_ok(
                (r(xan_audit_expr(al_car(Xs), Bnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx)))(),
                xan_audit_expr_list(al_cdr(Xs), Bnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx)
            )
    end.

%% Audit cond clauses, rejecting unbound 'else (Alien cond uses t) and auditing tests/bodies.
xan_audit_cond_clauses(Cls, Bnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> [true];
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xan_proper_list_p(Cl)) andalso
                (xan_proper_list_len(Cl) >= 2))) of
                true -> xan_err_cat("Malformed cond clause in ", Ctx);
                false -> case ((al_car(Cl) =:= 'else') andalso (not maps:is_key('else', Bnd))) of
                    true -> al_cons(nil, ("Invalid cond clause in " ++ Ctx ++ ": cond uses t, not unbound else"));
                    false -> xan_let_ok(
                        (r(xan_audit_expr_list(Cl, Bnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx)))(),
                        xan_audit_cond_clauses(al_cdr(Cls), Bnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx)
                    )
                end
            end
    end.

%% Audit case branch bodies for purity and hygiene.
xan_audit_case_clauses(Cls, Bnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> [true];
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xan_proper_list_p(Cl)) andalso
                (xan_proper_list_len(Cl) >= 2))) of
                true -> xan_err_cat("Malformed case clause in ", Ctx);
                false ->
                    xan_let_ok(
                        (r(xan_audit_expr_list(al_cdr(Cl), Bnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx)))(),
                        xan_audit_case_clauses(al_cdr(Cls), Bnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx)
                    )
            end
    end.

%% Audit match clause patterns, :when guards, and bodies with pattern variables in scope.
xan_audit_match_clauses(Cls, Bnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> [true];
        false ->
            Sr = xan_split_match_clause(al_car(Cls)),
            case al_null(al_at(Sr, 0)) of
                true -> xan_err_cat("Match error: malformed match clause in ", Ctx);
                false ->
                    xan_let_ok(
                        (pr(xan_pat_collect_vars(al_at(Sr, 1), Vmap, Smap, #{}, Ctx)))(),
                        begin
                            Pvars = xan_pat_var_list(al_at(Sr, 1), Vmap, nil),
                            Abnd = xan_mod_bind_syms(Pvars, Bnd),
                            xan_let_ok(
                                (gr(
                                    case al_truthy(al_at(Sr, 2)) of
                                        true -> xan_audit_expr(al_at(Sr, 3), Abnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx);
                                        false -> [true]
                                    end
                                ))(br(xan_audit_expr_list(al_at(Sr, 4), Abnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx))),
                                xan_audit_match_clauses(al_cdr(Cls), Bnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx)
                            )
                        end
                    )
            end
    end.

%% Static purity and hygiene auditor rejecting impure ops, effectful/special value leaks, local-var calls, and non-exhaustive matches.
xan_audit_expr(Expr, Bnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx) ->
    case (is_tuple(Expr) andalso element(1, Expr) =:= al_vec) of
        true -> [true];
        false -> case (not (is_list(Expr) andalso Expr =/= [])) of
            true -> case (al_truthy(xan_name_sym_p(Expr)) andalso (not maps:is_key(Expr, Bnd))) of
                true ->
                    case (al_truthy(xan_impure_op_p(Expr)) orelse maps:is_key(Expr, Effects)) of
                        true -> al_cons(nil, ("Purity violation in " ++ Ctx ++ ": effectful op/function cannot be used as value: " ++ al_str(Expr)));
                        false -> case al_truthy(xan_special_head_p(Expr)) of
                            true -> al_cons(nil, ("Purity violation in " ++ Ctx ++ ": special form cannot be used as bare value: " ++ al_str(Expr)));
                            false -> case (maps:is_key(Expr, Vmap) orelse maps:is_key(Expr, Allowed)) of
                                true -> [true];
                                false -> [true]
                            end
                        end
                    end;
                false -> [true]
            end;
            false -> case (not al_truthy(xan_proper_list_p(Expr))) of
                true -> xan_err_cat("Improper call form in ", Ctx);
                false -> Hd = al_car(Expr),
                case (not is_atom(Hd)) of
                    true -> al_cons(nil, ("Purity violation in " ++ Ctx ++ ": non-symbol call head"));
                    false -> case ((Hd =:= quote) orelse (Hd =:= '__xa_vec_lit') orelse (Hd =:= '__xan_float')) of
                        true -> [true];
                        false -> case al_truthy(xan_t18a_expr_head_p(Hd)) of
                            true -> xan_audit_expr_list(al_cdr(Expr), Bnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx);
                            false -> case al_truthy(xan_impure_op_p(Hd)) of
                                true -> al_cons(nil, ("Purity violation in " ++ Ctx ++ ": forbidden impure form (" ++ al_str(Hd) ++ " ...)"));
                                false -> case maps:is_key(Hd, Bnd) of
                                    true -> al_cons(nil, ("Hygiene violation in " ++ Ctx ++ ": cannot call local variable '" ++ al_str(Hd) ++ "' in call-head position"));
                                    false -> case ((Hd =:= 'let') orelse (Hd =:= 'par-let') orelse (Hd =:= 'let*')) of
                                        true -> case (xan_proper_list_len(Expr) < 3) of
                                            true -> al_cons(nil, ("Malformed " ++ al_str(Hd) ++ " in " ++ Ctx));
                                            false ->
                                                xan_let_ok(
                                                    (br(
                                                        xan_audit_let_binds(
                                                            al_car(al_cdr(Expr)),
                                                            Bnd,
                                                            (Hd =:= 'let*'),
                                                            #{},
                                                            Ctx,
                                                            Allowed,
                                                            Effects,
                                                            Dmap,
                                                            Smap,
                                                            Vmap,
                                                            Tctx
                                                        )
                                                    ))(),
                                                    xan_audit_expr_list(al_cdr(al_cdr(Expr)), br, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx)
                                                )
                                        end;
                                        false -> case ((Hd =:= bind) orelse (Hd =:= 'mv-let')) of
                                            true -> case (xan_proper_list_len(Expr) < 4) of
                                                true -> al_cons(nil, ("Malformed " ++ al_str(Hd) ++ " in " ++ Ctx));
                                                false ->
                                                    xan_let_ok(
                                                        (bv(xan_parse_bind_specs(al_car(al_cdr(Expr)), (al_str(Hd) ++ " in " ++ Ctx))))(a__bt(xan_audit_typed_specs(al_at(bv, 1), Tctx, (al_str(Hd) ++ " binder"), Ctx))),
                                                        begin
                                                            Prod = al_nth(2, Expr),
                                                            xan_let_ok(
                                                                (pr(
                                                                    case ((is_list(Prod) andalso Prod =/= []) andalso
                                                                        (al_car(Prod) =:= values) andalso
                                                                        al_truthy(xan_proper_list_p(Prod))) of
                                                                        true ->
                                                                            case al_null(al_cdr(Prod)) of
                                                                                true -> al_cons(nil, ("Malformed (values) in " ++ Ctx ++ ": requires at least 1 argument"));
                                                                                false -> xan_audit_expr_list(al_cdr(Prod), Bnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx)
                                                                            end;
                                                                        false -> xan_audit_expr(Prod, Bnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx)
                                                                    end
                                                                ))(),
                                                                begin
                                                                    Nbnd = xan_mod_bind_syms(al_at(bv, 0), Bnd),
                                                                    xan_audit_expr_list(
                                                                        al_cdr(al_cdr(al_cdr(Expr))),
                                                                        Nbnd,
                                                                        Ctx,
                                                                        Allowed,
                                                                        Effects,
                                                                        Dmap,
                                                                        Smap,
                                                                        Vmap,
                                                                        Tctx
                                                                    )
                                                                end
                                                            )
                                                        end
                                                    )
                                            end;
                                            false -> case (Hd =:= lambda) of
                                                true -> xan_let_ok(
                                                    (lv(xan_audit_lambda_sig(Expr, Tctx, Ctx)))(),
                                                    case al_truthy(al_at(lv, 6)) of
                                                        true -> al_cons(nil, ("Verification error in " ++ Ctx ++ ": variadic &rest lambda is not modeled in pure verification (fails closed)"));
                                                        false ->
                                                            Nbnd_1 = xan_mod_bind_syms(al_at(lv, 0), Bnd),
                                                            xan_audit_expr_list(al_at(lv, 5), Nbnd_1, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx)
                                                    end
                                                );
                                                false -> case (Hd =:= values) of
                                                    true -> case (xan_proper_list_len(al_cdr(Expr)) < 1) of
                                                        true -> al_cons(nil, ("Malformed (values) in " ++ Ctx ++ ": requires at least 1 argument"));
                                                        false -> xan_audit_expr_list(al_cdr(Expr), Bnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx)
                                                    end;
                                                    false -> case (Hd =:= 'cond') of
                                                        true -> xan_audit_cond_clauses(al_cdr(Expr), Bnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx);
                                                        false -> case (Hd =:= 'case') of
                                                            true -> case (xan_proper_list_len(Expr) < 2) of
                                                                true -> xan_err_cat("Malformed case in ", Ctx);
                                                                false ->
                                                                    xan_let_ok(
                                                                        (dk(xan_case_validate_clauses(al_cdr(al_cdr(Expr)), nil, nil)))(sr(xan_audit_expr(al_car(al_cdr(Expr)), Bnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx))),
                                                                        xan_audit_case_clauses(al_cdr(al_cdr(Expr)), Bnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx)
                                                                    )
                                                            end;
                                                            false -> case (Hd =:= match) of
                                                                true -> case (xan_proper_list_len(Expr) < 2) of
                                                                    true -> xan_err_cat("Malformed match in ", Ctx);
                                                                    false ->
                                                                        xan_let_ok(
                                                                            (sr(xan_audit_expr(al_car(al_cdr(Expr)), Bnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx)))(items(xan_expand_match_clauses(al_cdr(al_cdr(Expr)), nil))),
                                                                            begin
                                                                                HasAdt = xan_items_has_adt_p(items, Vmap),
                                                                                xan_let_ok(
                                                                                    (exr(
                                                                                        case al_truthy(xan_t18a_typed_cls_p(al_cdr(al_cdr(Expr)))) of
                                                                                            true -> [true];
                                                                                            false ->
                                                                                                xan_check_match_exhaust(
                                                                                                    items,
                                                                                                    HasAdt,
                                                                                                    nil,
                                                                                                    nil,
                                                                                                    nil,
                                                                                                    nil,
                                                                                                    nil,
                                                                                                    nil,
                                                                                                    nil,
                                                                                                    #{},
                                                                                                    true,
                                                                                                    Dmap,
                                                                                                    Vmap,
                                                                                                    Ctx
                                                                                                )
                                                                                        end
                                                                                    ))(),
                                                                                    xan_audit_match_clauses(al_cdr(al_cdr(Expr)), Bnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx)
                                                                                )
                                                                            end
                                                                        )
                                                                end;
                                                                false -> case maps:is_key(Hd, Effects) of
                                                                    true -> al_cons(nil, ("Purity violation in " ++ Ctx ++ ": pure code cannot call effectful function " ++ al_str(Hd)));
                                                                    false -> case ((Hd =:= 'ffi-callback') andalso (not maps:is_key(Hd, Bnd))) of
                                                                        true -> al_cons(nil, ("Purity violation in " ++ Ctx ++ ": ffi-callback is an opaque !ffi effect (static C callback address) and is not modeled in pure verification; annotate the function !ffi"));
                                                                        false -> case ((Hd =:= '__xan_nt_bool_id') orelse
                                                                            al_truthy(xan_pure_special_p(Hd)) orelse
                                                                            al_truthy(xan_pure_builtin_p(Hd)) orelse
                                                                            maps:is_key(Hd, Allowed)) of
                                                                            true -> xan_audit_expr_list(al_cdr(Expr), Bnd, Ctx, Allowed, Effects, Dmap, Smap, Vmap, Tctx);
                                                                            false -> al_cons(nil, ("Purity/verification error in " ++ Ctx ++ ": disallowed or unknown op (" ++ al_str(Hd) ++ " ...)"))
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

%% Call Graph & Recursion / Mutual-Cycle Analysis
%% Collect user-defined function calls within an expression for call-graph and recursion analysis.
xan_collect_calls_expr(Expr, Fnmap, Bnd, Acc) ->
    case (not (is_list(Expr) andalso Expr =/= [])) of
        true -> Acc;
        false -> case (not al_truthy(xan_proper_list_p(Expr))) of
            true -> Acc;
            false -> Hd = al_car(Expr),
            case ((Hd =:= quote) orelse (Hd =:= '__xa_vec_lit') orelse (Hd =:= '__xan_float')) of
                true -> Acc;
                false -> case ((Hd =:= 'let') orelse (Hd =:= 'par-let') orelse (Hd =:= 'let*')) of
                    true -> Bs = al_car(al_cdr(Expr)),
                    A1 = xan_collect_calls_binds(Bs, Fnmap, Bnd, (Hd =:= 'let*'), Acc),
                    Nb = xan_bind_let_names(Bs, Bnd),
                    xan_collect_calls_list(al_cdr(al_cdr(Expr)), Fnmap, Nb, A1);
                    false -> case ((Hd =:= bind) orelse (Hd =:= 'mv-let')) of
                        true -> A1_1 = xan_collect_calls_expr(al_nth(2, Expr), Fnmap, Bnd, Acc),
                        Nb_1 = xan_mod_bind_syms(xan_extract_binder_names(al_car(al_cdr(Expr)), nil), Bnd),
                        xan_collect_calls_list(al_cdr(al_cdr(al_cdr(Expr))), Fnmap, Nb_1, A1_1);
                        false -> case (Hd =:= lambda) of
                            true -> Nb_2 = xan_mod_bind_syms(xan_extract_binder_names(al_car(al_cdr(Expr)), nil), Bnd),
                            Lrest = al_cdr(al_cdr(Expr)),
                            Lbody = case ((is_list(Lrest) andalso Lrest =/= []) andalso
                                al_truthy(xan_arrow_sym_p(al_car(Lrest))) andalso
                                al_pairp(al_cdr(Lrest))) of
                                true -> al_cdr(al_cdr(Lrest));
                                false -> Lrest
                            end,
                            xan_collect_calls_list(Lbody, Fnmap, Nb_2, Acc);
                            false -> case (Hd =:= 'cond') of
                                true -> xan_collect_calls_cond(al_cdr(Expr), Fnmap, Bnd, Acc);
                                false -> case (Hd =:= 'case') of
                                    true -> xan_collect_calls_case(
                                        al_cdr(al_cdr(Expr)),
                                        Fnmap,
                                        Bnd,
                                        xan_collect_calls_expr(al_car(al_cdr(Expr)), Fnmap, Bnd, Acc)
                                    );
                                    false -> case (Hd =:= match) of
                                        true -> xan_collect_calls_match(
                                            al_cdr(al_cdr(Expr)),
                                            Fnmap,
                                            Bnd,
                                            xan_collect_calls_expr(al_car(al_cdr(Expr)), Fnmap, Bnd, Acc)
                                        );
                                        false -> A1_2 = case (is_atom(Hd) andalso (not maps:is_key(Hd, Bnd)) andalso maps:is_key(Hd, Fnmap)) of
                                            true -> al_cons(Hd, Acc);
                                            false -> Acc
                                        end,
                                        xan_collect_calls_list(al_cdr(Expr), Fnmap, Bnd, A1_2)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Add all variable names from a let binding list into the lexical shadow map during call collection.
xan_bind_let_names(Bs, Bnd) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Bnd;
        false -> xan_bind_let_names(al_cdr(Bs), al_put(Bnd, al_car(xan_let_lhs_parts(al_car(al_car(Bs)))), true))
    end.

%% Collect user function calls inside let/let*/par-let binding RHS expressions.
xan_collect_calls_binds(Bs, Fnmap, Bnd, SeqP, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Acc;
        false ->
            B = al_car(Bs),
            A1 = xan_collect_calls_expr(al_car(al_cdr(B)), Fnmap, Bnd, Acc),
            Nb = case al_truthy(SeqP) of
                true -> al_put(Bnd, al_car(xan_let_lhs_parts(al_car(B))), true);
                false -> Bnd
            end,
            xan_collect_calls_binds(al_cdr(Bs), Fnmap, Nb, SeqP, A1)
    end.

%% Collect user function calls across a list of expressions.
xan_collect_calls_list(Xs, Fnmap, Bnd, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xan_collect_calls_list(al_cdr(Xs), Fnmap, Bnd, xan_collect_calls_expr(al_car(Xs), Fnmap, Bnd, Acc))
    end.

%% Collect user function calls across all cond clause tests and bodies.
xan_collect_calls_cond(Cls, Fnmap, Bnd, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Acc;
        false ->
            xan_collect_calls_cond(
                al_cdr(Cls),
                Fnmap,
                Bnd,
                xan_collect_calls_list(al_car(Cls), Fnmap, Bnd, Acc)
            )
    end.

%% Collect user function calls across all case branch bodies.
xan_collect_calls_case(Cls, Fnmap, Bnd, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Acc;
        false ->
            xan_collect_calls_case(
                al_cdr(Cls),
                Fnmap,
                Bnd,
                xan_collect_calls_list(al_cdr(al_car(Cls)), Fnmap, Bnd, Acc)
            )
    end.

%% Collect user function calls across match :when guards and bodies.
xan_collect_calls_match(Cls, Fnmap, Bnd, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Acc;
        false ->
            Sr = xan_split_match_clause(al_car(Cls)),
            _Th1 = case al_truthy(al_at(Sr, 2)) of
                true -> xan_collect_calls_expr(al_at(Sr, 3), Fnmap, Bnd, Acc);
                false -> Acc
            end,
            _Th2 = xan_collect_calls_list(al_at(Sr, 4), Fnmap, Bnd, _Th1),
            xan_collect_calls_match(al_cdr(Cls), Fnmap, Bnd, _Th2)
    end.

%% Deduplicate a list of callee symbols while preserving order.
xan_dedup_syms(Xs, Seen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case maps:is_key(al_car(Xs), Seen) of
            true -> xan_dedup_syms(al_cdr(Xs), Seen, Acc);
            false -> xan_dedup_syms(al_cdr(Xs), al_put(Seen, al_car(Xs), true), al_cons(al_car(Xs), Acc))
        end
    end.

%% The purity audit already rejected calls from pure functions into effectful
%% functions. Verification also skips effectful bodies, so their edges cannot
%% affect pure recursion or contract checks.
xan_build_cg(Defuns, Fnmap, Cg) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> Cg;
        false ->
            D = al_car(Defuns),
            case (al_at(D, 4) =:= effect) of
                true -> xan_build_cg(al_cdr(Defuns), Fnmap, Cg);
                false ->
                    Nm = al_at(D, 0),
                    Bnd = xan_mod_bind_syms(al_at(D, 1), #{}),
                    Reqs = al_at(D, 6),
                    Ens = al_at(D, 7),
                    Decs = al_at(D, 8),
                    C0 = xan_collect_calls_list(al_at(D, 9), Fnmap, Bnd, nil),
                    C1 = case (Reqs =:= nil orelse Reqs =:= []) of
                        true -> C0;
                        false -> xan_collect_calls_list(Reqs, Fnmap, Bnd, C0)
                    end,
                    C2 = case (Ens =:= nil orelse Ens =:= []) of
                        true -> C1;
                        false -> xan_collect_calls_list(Ens, Fnmap, al_put(Bnd, result, true), C1)
                    end,
                    C3 = case (Decs =:= nil orelse Decs =:= []) of
                        true -> C2;
                        false -> xan_collect_calls_list(Decs, Fnmap, Bnd, C2)
                    end,
                    Cs = case al_null(al_cdr(C3)) of
                        true -> C3;
                        false -> xan_dedup_syms(C3, #{}, nil)
                    end,
                    xan_build_cg(
                        al_cdr(Defuns),
                        Fnmap,
                        case (Cs =:= nil orelse Cs =:= []) of
                            true -> Cg;
                            false -> al_put(Cg, Nm, Cs)
                        end
                    )
            end
    end.

%% Gabow's path-based SCC pass uses an explicit DFS stack with pending
%% edge lists and function-name finish markers. The active path holds vertices
%% awaiting a component and candidates holds possible component roots.
xan_cg_trim_roots(Candidates, Preorder) ->
    case (cdar(Candidates) > Preorder) of
        true -> xan_cg_trim_roots(al_cdr(Candidates), Preorder);
        false -> Candidates
    end.

%% Pop an entire multi-node SCC off Gabow's active stack and classify every member as 'mutual.
xan_cg_close(Active, Root, Seen) ->
    Fn = caar(Active),
    Rest = al_cdr(Active),
    NewSeen = al_put(Seen, Fn, mutual),
    case (Fn =:= Root) of
        true -> al_cons(Rest, NewSeen);
        false -> xan_cg_close(Rest, Root, NewSeen)
    end.

%% Skip Gabow DFS when a function's outgoing edges all point to leaf functions with no outgoing edges.
xan_cg_nonterminal_edge_p(Edges, Cg) ->
    case (not (Edges =:= nil orelse Edges =:= [])) of
        true ->
            case maps:is_key(al_car(Edges), Cg) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xan_cg_nonterminal_edge_p(al_cdr(Edges), Cg)
            end;
        false -> nil
    end.

%% A positive preorder is live only within this scan. Finished vertices
%% remain memoized as 'acyclic, 'self, or 'mutual for subsequent roots.
xan_cg_scan(Stack, Cg, Seen, Active, Candidates, Preorder) ->
    case (Stack =:= nil orelse Stack =:= []) of
        true -> Seen;
        false -> case al_null(al_car(Stack)) of
            true -> xan_cg_scan(al_cdr(Stack), Cg, Seen, Active, Candidates, Preorder);
            false -> case is_atom(al_car(Stack)) of
                true -> Fn = al_car(Stack),
                case (not (Fn =:= caar(Candidates))) of
                    true -> xan_cg_scan(al_cdr(Stack), Cg, Seen, Active, Candidates, Preorder);
                    false -> case (Fn =:= caar(Active)) of
                        true -> xan_cg_scan(
                            al_cdr(Stack),
                            Cg,
                            al_put(Seen, Fn, case al_truthy(member(Fn, maps:get(Fn, Cg, nil))) of
                                true -> self;
                                false -> acyclic
                            end),
                            al_cdr(Active),
                            al_cdr(Candidates),
                            Preorder
                        );
                        false -> Closed = xan_cg_close(Active, Fn, Seen),
                        xan_cg_scan(al_cdr(Stack), Cg, al_cdr(Closed), al_car(Closed), al_cdr(Candidates), Preorder)
                    end
                end;
                false -> Edges = al_car(Stack),
                Fn_1 = al_car(Edges),
                Rest = al_cons(al_cdr(Edges), al_cdr(Stack)),
                Index = maps:get(Fn_1, Seen, nil),
                case is_number(Index) of
                    true -> xan_cg_scan(Rest, Cg, Seen, Active, xan_cg_trim_roots(Candidates, Index), Preorder);
                    false -> case (Index =:= nil orelse Index =:= []) of
                        true -> Outgoing = maps:get(Fn_1, Cg, nil),
                        case (Outgoing =:= nil orelse Outgoing =:= []) of
                            true -> xan_cg_scan(Rest, Cg, Seen, Active, Candidates, Preorder);
                            false ->
                                Entry = al_cons(Fn_1, Preorder),
                                xan_cg_scan(
                                    [Outgoing | al_cons(Fn_1, Rest)],
                                    Cg,
                                    al_put(Seen, Fn_1, Preorder),
                                    al_cons(Entry, Active),
                                    al_cons(Entry, Candidates),
                                    al_wrap((Preorder + 1))
                                )
                        end;
                        false -> xan_cg_scan(Rest, Cg, Seen, Active, Candidates, Preorder)
                    end
                end
            end
        end
    end.

%% Launch Gabow's path-based SCC scan from one unvisited call-graph root function.
xan_cg_scan_root(Fn, Outgoing, Cg, Seen) ->
    case (not al_truthy(xan_cg_nonterminal_edge_p(Outgoing, Cg))) of
        true -> Seen;
        false ->
            Entry = al_cons(Fn, 1),
            xan_cg_scan([Outgoing, Fn], Cg, al_put(Seen, Fn, 1), [Entry], [Entry], 2)
    end.

%% Valid typed signatures always have a return annotation. Untyped functions
%% are classified on demand when verification reaches them in source order.
xan_cg_scan_typed(Defuns, Cg, Seen) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> Seen;
        false ->
            D = al_car(Defuns),
            Fn = al_at(D, 0),
            Next = case ((al_at(D, 4) =:= effect) orelse al_null(al_at(D, 3)) orelse maps:is_key(Fn, Seen)) of
                true -> Seen;
                false -> xan_cg_scan_root(Fn, maps:get(Fn, Cg, nil), Cg, Seen)
            end,
            xan_cg_scan_typed(al_cdr(Defuns), Cg, Next)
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

